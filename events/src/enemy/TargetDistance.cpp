// The distance to what an enemy is after. In a file of its own: the call of isAlive() is not inlined.
#include "enemy/Target.h"

// 0x07c5810 _ZNK6Target6isNearERKN2nn4util8Vector3fEf
bool Target::isNear(const nn::util::Vector3f& position, float radius) const {
    if (!isAlive()) return false;
    nn::util::Vector3f offset(mPosition.mValue - position.mValue);
    offset.SetY(0.0f);
    return offset.lengthSquared() < radius * radius;
}
