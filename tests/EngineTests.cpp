#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main(){
 g3x::Engine e;e.prepare(48000,512,1);
 std::array<float,g3x::paramCount> p{};p[g3x::mix]=1;e.setParameters(p);
 std::vector<float>a(4096,0);a[0]=0.5F;float* ch[]{a.data()};
 e.process(ch,1,4096);
 if(a[0]!=0.0F||a[256]!=0.5F)return 1;
 e.reset();p[g3x::reductionDb]=24;p[g3x::sensitivity]=1;e.setParameters(p);
 a.assign(48000,0.01F);ch[0]=a.data();e.process(ch,1,48000);
 for(auto x:a)if(!std::isfinite(x))return 2;
 return std::abs(a.back())<0.01F?0:3;
}
