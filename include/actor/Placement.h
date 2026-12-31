#pragma once
#include "actor/Matrix.h"

// Position, rotation and scale of a thing, and how two of them are combined. From an engine header; names are ours.
#ifndef HAS_QUATERNION                                              // actor/Birth.h has its own
namespace nn { namespace util {
struct __attribute__((visibility("default"))) Quaternion {
    Vector3f::Lanes mValue;
    static const Quaternion ConstantIdentity;
};
}}
#endif
struct Place {
    nn::util::Vector3f mPosition;
    nn::util::Quaternion mRotation;
    nn::util::Vector3f mScale;
};
Place combineSlowly(const Place& own, const Place& parent);                               // 0x002fbc0, by way of matrices
inline bool isNegative(const nn::util::Vector3f& v) { return v.GetX() < 0.0f || v.GetY() < 0.0f || v.GetZ() < 0.0f; }
inline nn::util::Vector3f scaled(const nn::util::Vector3f& a, const nn::util::Vector3f& b) {
    return nn::util::Vector3f(a.GetX() * b.GetX(), a.GetY() * b.GetY(), a.GetZ() * b.GetZ());
}
// `own` seen from where `parent` is given.
__attribute__((always_inline)) inline Place combine(const Place& own, const Place& parent) {
    if (isNegative(own.mScale) || isNegative(parent.mScale)) return combineSlowly(own, parent);
    Place r;
    r.mRotation.mValue = product(parent.mRotation.mValue, own.mRotation.mValue);
    nn::util::Vector3f offset = scaled(parent.mScale, own.mPosition);
    r.mScale = scaled(own.mScale, parent.mScale);
    r.mPosition.mValue = rotate(parent.mRotation.mValue, offset.mValue) + parent.mPosition.mValue;
    return r;
}
