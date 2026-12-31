// An actor that puts another object in front of itself, see births.cpp. The code of sine and cosine depends on -g. Names are guesses.
// flags: -g
// build: lto ../lib/types.cpp spots.cpp
#include "actor/Birth.h"
#include "actor/Angles.h"
#include "util/Random.h"
#pragma GCC visibility pop
#include <functional>
#include <math.h>
#include <list>
#include <array>
#include <vector>
#pragma GCC visibility push(hidden)
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
const float kTurnToRadians50 = 1.462918119976564e-09f;              // a whole turn is 2^32
struct Child50 : Object { V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37)
    virtual void place(const Vector3f& at, const Quaternion& turn); };
struct Mother50 : Mother<50> { USED void bearInFront(); char _290[0x430 - 0x290]; unsigned mTurn; char _434[8]; float mWait; bool mIsWaiting; };
}
namespace nn { namespace util { namespace detail { extern const __attribute__((visibility("default"))) struct SinCosSample { float cos, sin, cosStep, sinStep; } SinCosSampleTable[256]; } } }
namespace birth {
inline Vector3f operator*(const Vector3f& a, float by) { Vector3f r; r.mValue = a.mValue * by; return r; }
inline Vector3f towards(unsigned turn) {                            // level
    const nn::util::detail::SinCosSample& sample = nn::util::detail::SinCosSampleTable[turn >> 24];
    float rest = float(turn & 0xffffff) * 5.960464477539063e-08f;
    float sin = sample.sin + sample.sinStep * rest, cos = sample.cos + sample.cosStep * rest;
    return Vector3f(sin, 0, cos);
}
// family 0x0a7dd80 _ZN5birth8Mother5011bearInFrontEv
void Mother50::bearInFront() {
    mWait = 0.5f;
    mIsWaiting = true;
    Birth<50> birth(0x1ec, mNumber);
    birth.mOptions.mAt[0] = mId;
    auto child = childOf<Child50>(bear(mLevel.lock(), birth));
    Vector3f at = towards(mTurn) * 0.6f + Vector3f(0, 0.5f, 0) + position();
    child->place(at, aroundAxis(Vector3f::ConstantUnitY, mTurn * kTurnToRadians50));
}
}
