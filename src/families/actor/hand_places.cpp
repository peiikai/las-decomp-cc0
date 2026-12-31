// Fixed places: a position, a turn of nothing around an axis, and the plain scale. What they are for is a guess.
// build: lto hand_angles.cpp
#include "actor/Angles.h"

#define KEEP __attribute__((used))

using nn::util::Vector3f;

extern const float gNoTurn, gNoTurnBack;  // hand_angles.cpp

inline Place placeAt(const Vector3f& position, const Vector3f& axis, float angle) {
    Place place;
    place.mPosition = position;
    place.mRotation = aroundAxis(axis, angle);
    place.mScale = Vector3f::ConstantOne;
    return place;
}

// family 0x0c149a0 _Z10rightPlacev
KEEP Place rightPlace() { return placeAt(Vector3f(0.7f, 0.11f, 0.0f), Vector3f::ConstantUnitZ, gNoTurnBack); }
// family 0x0c14b20 _Z9leftPlacev
KEEP Place leftPlace() { return placeAt(Vector3f(-0.7f, 0.11f, 0.0f), Vector3f::ConstantUnitZ, gNoTurn); }
// family 0x0c14ca0 _Z9backPlacev
KEEP Place backPlace() { return placeAt(Vector3f(0.0f, 0.11f, -0.475f), Vector3f::ConstantUnitX, gNoTurnBack); }
// family 0x0c14e20 _Z10frontPlacev
KEEP Place frontPlace() { return placeAt(Vector3f(0.0f, 0.11f, 0.475f), Vector3f::ConstantUnitX, gNoTurn); }
