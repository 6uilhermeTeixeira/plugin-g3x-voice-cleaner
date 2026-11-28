#pragma once
#include <array>
#include <complex>
#include <cstddef>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
 void prepare(double sampleRate,int maxBlockSize,int channels) noexcept;
 void reset() noexcept;
 void setParameters(const std::array<float,paramCount>& v) noexcept { params_=v; }
 void process(float* const* channels,int count,int samples) noexcept;
 int latencySamples() const noexcept { return 256; }
private:
 static constexpr std::size_t fftSize=256,hop=128,outSize=1024;
 void transform(bool inverse) noexcept;
 void renderFrame(int channel,std::size_t outCursor) noexcept;
 std::array<float,paramCount> params_{};
 std::array<std::array<float,fftSize>,2> input_{},dry_{};
 std::array<std::array<float,outSize>,2> output_{};
 std::array<std::array<float,fftSize/2+1>,2> noise_{},previousGain_{};
 std::array<float,fftSize> window_{};
 std::array<std::complex<float>,fftSize> spectrum_{};
 std::size_t total_{};
 bool noiseReady_[2]{};
};
}
