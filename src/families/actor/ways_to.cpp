// The way a thing should go: flat towards its goal while it may, else where it looks. Names are guesses.
#include "actor/Matrix.h"

namespace per {
struct Goal {
    bool isReachable(const Lanes& from, const Lanes& rotation);                            // 0x0765020
    Lanes wayFrom(const Lanes& from, const Lanes& rotation);
    char _0[0x10];
    Lanes mPosition;                                                                      // 0x10
};
Lanes Goal::wayFrom(const Lanes& from, const Lanes& rotation) {
    if (!isReachable(from, rotation)) return rotate(rotation, nn::util::Vector3f::ConstantUnitZ.mValue);
    Lanes way = mPosition - from;
    way[1] = 0.0f;
    Lanes n = normalized(way);
    if (dot(way, way) != 0.0f) return n;
    return rotate(rotation, nn::util::Vector3f::ConstantUnitZ.mValue);
}
}
// family 0x07c55c0 _ZN3per4Goal7wayFromERK13__Float32x4_tS3_
