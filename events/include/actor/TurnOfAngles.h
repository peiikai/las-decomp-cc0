#pragma once
#include "actor/Angles.h"

// The same as fromAngles in the main tree's families/actor/angles.cpp, for sources that are linked without it.
__attribute__((always_inline)) inline nn::util::Quaternion turnOfAnglesHere(const nn::util::Vector3f& angles) {
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    nn::util::sinCos(&sinZ, &cosZ, angles.GetZ() * 0.5f);
    nn::util::sinCos(&sinX, &cosX, angles.GetX() * 0.5f);
    nn::util::sinCos(&sinY, &cosY, angles.GetY() * 0.5f);
    nn::util::Quaternion turn;
    turn.mValue = Lanes{cosZ * (sinX * cosY) + sinZ * (cosX * sinY), cosZ * (cosX * sinY) - sinZ * (sinX * cosY),
                        sinZ * (cosX * cosY) - cosZ * (sinX * sinY), cosZ * (cosX * cosY) + sinZ * (sinX * sinY)};
    return turn;
}
