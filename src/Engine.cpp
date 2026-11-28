#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
namespace { constexpr float pi=3.14159265358979323846F; }
void Engine::prepare(double,int,int) noexcept {
 for(std::size_t i=0;i<fftSize;++i)
  window_[i]=std::sqrt(0.5F-0.5F*std::cos(2*pi*static_cast<float>(i)/fftSize));
 reset();
}
void Engine::reset() noexcept {
 for(auto& a:input_)a.fill(0);
 for(auto& a:dry_)a.fill(0);
 for(auto& a:output_)a.fill(0);
 for(auto& a:noise_)a.fill(0);
 for(auto& a:previousGain_)a.fill(1);
 noiseReady_[0]=noiseReady_[1]=false;total_=0;
}
void Engine::transform(bool inverse) noexcept {
 for(std::size_t i=1,j=0;i<fftSize;++i){
  std::size_t bit=fftSize>>1;
  for(;j&bit;bit>>=1)j^=bit;
  j^=bit;
  if(i<j)std::swap(spectrum_[i],spectrum_[j]);
 }
 for(std::size_t length=2;length<=fftSize;length<<=1){
  const float angle=(inverse?2.0F:-2.0F)*pi/static_cast<float>(length);
  const std::complex<float> root{std::cos(angle),std::sin(angle)};
  for(std::size_t base=0;base<fftSize;base+=length){
   std::complex<float> factor{1,0};
   for(std::size_t k=0;k<length/2;++k){
    const auto even=spectrum_[base+k];
    const auto odd=spectrum_[base+k+length/2]*factor;
    spectrum_[base+k]=even+odd;
    spectrum_[base+k+length/2]=even-odd;
    factor*=root;
   }
  }
 }
 if(inverse)for(auto& x:spectrum_)x/=static_cast<float>(fftSize);
}
void Engine::renderFrame(int channel,std::size_t outCursor) noexcept {
 const auto start=total_%fftSize;
 for(std::size_t i=0;i<fftSize;++i)
  spectrum_[i]={input_[channel][(start+i)%fftSize]*window_[i],0};
 transform(false);
 const float reduction=std::clamp(params_[reductionDb],0.0F,24.0F);
 const float floor=std::pow(10.0F,-reduction/20.0F);
 const float sensitivity=std::clamp(params_[g3x::sensitivity],0.0F,1.0F);
 const float smooth=std::clamp(params_[artifactControl],0.0F,1.0F);
 for(std::size_t k=0;k<=fftSize/2;++k){
  const float magnitude=std::abs(spectrum_[k]);
  auto& estimate=noise_[channel][k];
  if(!noiseReady_[channel])estimate=magnitude;
  else{
   const float adaptation=params_[noiseProfile]>0.5F?0.02F:(magnitude<estimate?0.02F:0.0002F);
   estimate+=adaptation*(magnitude-estimate);
  }
  const float raw=std::clamp(1.0F-sensitivity*estimate/(magnitude+1.0e-8F),floor,1.0F);
  auto& previous=previousGain_[channel][k];
  previous+= (0.7F-0.6F*smooth)*(raw-previous);
  const float gain=std::clamp(previous,floor,1.0F);
  spectrum_[k]*=gain;
  if(k>0&&k<fftSize/2)spectrum_[fftSize-k]*=gain;
 }
 noiseReady_[channel]=true;
 transform(true);
 for(std::size_t i=0;i<fftSize;++i){
  const float value=spectrum_[i].real()*window_[i];
  output_[channel][(outCursor+1+i)%outSize]+=std::isfinite(value)?value:0.0F;
 }
}
void Engine::process(float* const* ch,int count,int samples) noexcept {
 if(!ch||samples<=0)return;
 count=std::clamp(count,0,2);
 const float reduction=std::clamp(params_[reductionDb],0.0F,24.0F);
 const float mix=std::clamp(params_[g3x::mix],0.0F,1.0F);
 const float gain=std::pow(10.0F,std::clamp(params_[outputDb],-12.0F,12.0F)/20.0F);
 for(int i=0;i<samples;++i){
  const auto inputPos=total_%fftSize;
  const auto outPos=total_%outSize;
  for(int c=0;c<count;++c){
   if(!ch[c])continue;
   const float current=std::isfinite(ch[c][i])?ch[c][i]:0.0F;
   const float delayed=dry_[c][inputPos];
   dry_[c][inputPos]=current;
   input_[c][inputPos]=current;
   const float cleaned=output_[c][outPos];
   output_[c][outPos]=0;
   const float processed=reduction<=0.0F?delayed:cleaned;
   const float wet=params_[monitor]>0.5F?delayed-processed:processed;
   const float result=params_[bypass]>0.5F?delayed:
     (delayed*(1.0F-mix)+wet*mix)*gain;
   ch[c][i]=std::isfinite(result)?result:0.0F;
  }
  ++total_;
  if(total_>=fftSize&&(total_-fftSize)%hop==0)
   for(int c=0;c<count;++c)renderFrame(c,outPos);
 }
}
}
