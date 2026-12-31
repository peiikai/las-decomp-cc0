// Sine and cosine of the SDK's nn::util as the game has them inline: the angle is brought to -90 to 90 degrees, then two polynomials. The five constants of each polynomial and the names in detail are the SDK's own.
#pragma once

namespace nn { namespace util {
namespace detail {
extern const __attribute__((visibility("default"))) float Float1Divided2Pi, Float2Pi, FloatPiDivided2, FloatPi;
extern const __attribute__((visibility("default"))) float CosCoefficients[5], SinCoefficients[5];
}  // namespace detail

inline void sinCos(float* sin, float* cos, float x) {
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = float(int(half + x * detail::Float1Divided2Pi));
    x = x - detail::Float2Pi * turns;
    float sign;
    if (x > detail::FloatPiDivided2) {
        x = detail::FloatPi - x;
        sign = -1.0f;
    } else if (x < -detail::FloatPiDivided2) {
        x = -detail::FloatPi - x;
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    const float square = x * x;
    const float* s = detail::SinCoefficients;
    const float* c = detail::CosCoefficients;
    *sin = x * (((((-s[0] * square + s[1]) * square - s[2]) * square + s[3]) * square - s[4]) * square + 1.0f);
    *cos = sign * (((((-c[0] * square + c[1]) * square - c[2]) * square + c[3]) * square - c[4]) * square + 1.0f);
}
}}  // namespace nn::util
