// Things that turn around an upright or a lying axis. All names are guesses.
// flags: -g
#include "actor/Angles.h"
#include "util/Random.h"

const float kTurnToRadians = 1.4629181e-09f;  // a full turn is 2^32

struct SidePlace {
    Place choose(float height) const;

    char _0[0x1130];
    nn::util::Vector3f mCenter;  // 0x1130
};

// Eight steps to the left or to the right, turned towards the middle.
// family 0x019f1c0 _ZNK9SidePlace6chooseEf
Place SidePlace::choose(float height) const {
    const int side = (gRandom.next() & 2) - 1;
    Place place;
    place.mPosition.mValue = mCenter.mValue + nn::util::Vector3f(side * -8.0f, 0.0f, 0.0f).mValue;
    place.mPosition.mValue[1] = height;
    place.mRotation = aroundAxis(nn::util::Vector3f::ConstantUnitY, unsigned(side << 30) * kTurnToRadians);
    place.mScale = nn::util::Vector3f::ConstantOne;
    return place;
}
