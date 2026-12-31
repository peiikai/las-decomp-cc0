#pragma once

// From the SDK: a vector kept in one SIMD register.
namespace nn { namespace util {

struct __attribute__((visibility("default"))) Vector3f {
    typedef float Lanes __attribute__((neon_vector_type(4)));
    typedef float HalfLanes __attribute__((neon_vector_type(2)));

    Vector3f() {}
    Vector3f(float x, float y, float z) {
        HalfLanes xy = {x, y}, zw = {z, 0.0f};
        mValue = __builtin_shufflevector(xy, zw, 0, 1, 2, 3);
    }

    float GetX() const { return mValue[0]; }
    float GetY() const { return mValue[1]; }
    float GetZ() const { return mValue[2]; }

    float lengthSquared() const {
        typedef signed char Bytes __attribute__((neon_vector_type(8)));
        Lanes square = mValue * mValue;
        HalfLanes sum = __builtin_shufflevector(square, square, 2, 3) + __builtin_shufflevector(square, square, 0, 1);
        return HalfLanes(__builtin_neon_vpadd_v(Bytes(sum), Bytes(sum), 9))[0];
    }

    Lanes mValue;
    static const Vector3f ConstantZero, ConstantUnitX, ConstantUnitY, ConstantUnitZ, ConstantOne;
};

}}  // namespace nn::util
