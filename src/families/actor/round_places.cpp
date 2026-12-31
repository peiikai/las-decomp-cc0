// Points on a circle. All names are guesses.
// flags: -g
#include "actor/Angles.h"

struct Circling {
    __attribute__((used)) nn::util::Vector3f offset() const;

    char _0[0xf0];
    float mRadius;  // 0xf0
    float mAngle;   // 0xf4
};

// family 0x00c89d0 _ZNK8Circling6offsetEv
nn::util::Vector3f Circling::offset() const {
    float sin, cos;
    nn::util::sinCos(&sin, &cos, mAngle);
    return nn::util::Vector3f(0.0f, -(mRadius * sin), mRadius * cos);
}


// Place number `index` of `count` on a circle of one step, four steps up.
// family 0x089a190 _Z11placeOnRingPKvS0_ii
__attribute__((used)) nn::util::Vector3f placeOnRing(const void*, const void*, int index, int count) {
    if (count < 2) return nn::util::Vector3f(0.0f, 4.0f, 0.0f);
    const float number = float(index);
    float sin, cos;
    nn::util::sinCos(&sin, &cos, radians(360.0f / float(count) * number));
    nn::util::Vector3f place;
    place.mValue = nn::util::Vector3f(sin, 0.0f, cos).mValue + nn::util::Vector3f(0.0f, 4.0f, 0.0f).mValue;
    return place;
}
