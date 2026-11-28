#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  reductionDb = 0,
  sensitivity = 1,
  artifactControl = 2,
  noiseProfile = 3,
  monitor = 4,
  mix = 5,
  outputDb = 6,
  bypass = 7,
  paramCount = 8
};
inline constexpr std::array<const char*, paramCount> paramIds{"reductionDb", "sensitivity", "artifactControl", "noiseProfile", "monitor", "mix", "outputDb", "bypass"};
}
