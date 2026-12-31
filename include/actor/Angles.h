// Turns made of angles.
#pragma once
#include "actor/Matrix.h"
#include "actor/Placement.h"
#include "actor/sin_cos.h"

inline float radians(float degrees) { return degrees * 0.01745329238474369f; }

// A turn of `angle` around an axis.
inline nn::util::Quaternion aroundAxis(const nn::util::Vector3f& axis, float angle) {
    Lanes unit = normalized(axis.mValue);
    float sin, cos;
    nn::util::sinCos(&sin, &cos, angle * 0.5f);
    nn::util::Quaternion turn;
    turn.mValue = unit * sin;
    turn.mValue[3] = cos;
    return turn;
}

// The turn made of one around z, then x, then y; the angles are in radians (angles.cpp).
nn::util::Quaternion fromAngles(const nn::util::Vector3f& angles);
Lanes turnOfAngles(const Lanes& angles);          // the same on plain vectors, for lifted functions
