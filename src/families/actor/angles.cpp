// The turn made of three angles. The game has it in a file of its own: it was put into its callers only at link time.
#include "actor/Angles.h"

__attribute__((always_inline)) nn::util::Quaternion fromAngles(const nn::util::Vector3f& angles) {
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    nn::util::sinCos(&sinZ, &cosZ, angles.GetZ() * 0.5f);
    nn::util::sinCos(&sinX, &cosX, angles.GetX() * 0.5f);
    nn::util::sinCos(&sinY, &cosY, angles.GetY() * 0.5f);
    nn::util::Quaternion turn;
    turn.mValue = Lanes{cosZ * (sinX * cosY) + sinZ * (cosX * sinY), cosZ * (cosX * sinY) - sinZ * (sinX * cosY),
                        sinZ * (cosX * cosY) - cosZ * (sinX * sinY), cosZ * (cosX * cosY) + sinZ * (sinX * sinY)};
    return turn;
}
__attribute__((always_inline)) Lanes turnOfAngles(const Lanes& angles) { return fromAngles(reinterpret_cast<const nn::util::Vector3f&>(angles)).mValue; }
