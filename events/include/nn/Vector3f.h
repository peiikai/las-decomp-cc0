#pragma once

// From the SDK: a vector kept in one SIMD register.
namespace nn { namespace util {

struct __attribute__((visibility("default"))) Vector3f {
    typedef float Lanes __attribute__((neon_vector_type(4)));
    typedef float HalfLanes __attribute__((neon_vector_type(2)));

    Vector3f() {}
    explicit Vector3f(Lanes value) : mValue(value) {}
    Vector3f(float x, float y, float z) {
        HalfLanes xy = {x, y}, zw = {z, 0.0f};
        mValue = __builtin_shufflevector(xy, zw, 0, 1, 2, 3);
    }

    float GetX() const { return mValue[0]; }
    float GetY() const { return mValue[1]; }
    float GetZ() const { return mValue[2]; }

    void SetX(float x) { mValue[0] = x; }
    void SetY(float y) { mValue[1] = y; }

    float lengthSquared() const {
        typedef signed char Bytes __attribute__((neon_vector_type(8)));
        Lanes square = mValue * mValue;
        HalfLanes sum = __builtin_shufflevector(square, square, 2, 3) + __builtin_shufflevector(square, square, 0, 1);
        return HalfLanes(__builtin_neon_vpadd_v(Bytes(sum), Bytes(sum), 9))[0];
    }

    Vector3f operator*(float factor) const { return Vector3f(mValue * Lanes{factor, factor, factor, factor}); }
    Vector3f operator+(const Vector3f& other) const { return Vector3f(mValue + other.mValue); }

    Lanes mValue;
    static const Vector3f ConstantZero, ConstantUnitY;
    static const Vector3f ConstantOne;
};

}}  // namespace nn::util
