#pragma once

// From the SDK: sine and cosine from a table with 256 steps per turn.
namespace nn { namespace util {

namespace detail {
struct SinCosSample { float cosValue, sinValue, cosDelta, sinDelta; };
extern const __attribute__((visibility("default"))) SinCosSample SinCosSampleTable[257];
}  // namespace detail

// A full turn is 2^32.
inline float SinTable(unsigned angle) {
    const detail::SinCosSample& sample = detail::SinCosSampleTable[angle >> 24];
    float rest = float(angle & 0xffffff) * 5.9604645e-08f;
    return sample.sinValue + sample.sinDelta * rest;
}

}}  // namespace nn::util
