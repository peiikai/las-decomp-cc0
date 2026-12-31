// An object that spits others while it turns, see births.cpp. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp
#include "actor/Birth.h"
#include "actor/Angles.h"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
#define SIGN73 const Lanes sign = {1, 1, 1, -1};
inline Lanes productOfHalves73(Lanes a, Lanes b) { SIGN73 Lanes r = pick<3, 3, 3, 3>(a) * b; const Lanes p2 = pick<0, 1, 2, 0>(a); const Lanes q2 = pick<3, 3, 3, 0>(b); r = vfmaq_f32(r, sign, p2 * q2); const Lanes q3 = pick<2, 0, 1, 1>(b); const Lanes p3 = pick<1, 2, 0, 1>(a); r = vfmaq_f32(r, sign, p3 * q3); const Lanes p4 = pick<2, 0, 1, 2>(a); const Lanes q4 = pick<1, 2, 0, 2>(b); return vfmsq_f32(r, p4, q4); }
// The turn is given back in two forms: the game puts it together a second time from its two halves.
struct Turn73 { Lanes whole, joined; };
__attribute__((always_inline)) inline Turn73 turnOf73(const nn::util::Vector3f& angles) {
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    nn::util::sinCos(&sinZ, &cosZ, angles.GetZ() * 0.5f);
    nn::util::sinCos(&sinX, &cosX, angles.GetX() * 0.5f);
    nn::util::sinCos(&sinY, &cosY, angles.GetY() * 0.5f);
    const float x = cosZ * (sinX * cosY) + sinZ * (cosX * sinY), y = cosZ * (cosX * sinY) - sinZ * (sinX * cosY), z = sinZ * (cosX * cosY) - cosZ * (sinX * sinY), w = cosZ * (cosX * cosY) + sinZ * (sinX * sinY);
    Turn73 turn;
    turn.joined = Lanes(vcombine_s8(int8x8_t(HalfLanes{x, y}), int8x8_t(HalfLanes{z, w}))); turn.whole = Lanes{x, y, z, w};
    return turn;
}
const float kTurnToRadians73 = 1.462918119976564e-09f;              // a whole turn is 2^32
inline Vector3f turned73(const Turn73& turn, const Vector3f& v) { Vector3f r; typedef unsigned Mask __attribute__((neon_vector_type(4))); const Lanes conjugate = {-1, -1, -1, 1}; const Mask xyz = {~0u, ~0u, ~0u, 0}; r.mValue = Lanes(Mask(productOfHalves73(turn.joined, product(v.mValue, turn.whole * conjugate))) & xyz); return r; }
const Vector3f cMouth73 = {0, 0.5f, 2};
extern float sFrameTime73;                                          // 0x1cc6e88
struct Clip73 : Object {};
struct Child73 : Object { void launch(const Vector3f& at); };       // 0x0b998f0
struct Motion73 { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
    virtual void play(std::shared_ptr<Clip73> clip, float blend, float start); V(18) virtual bool isPlaying(const Clip73* clip); V(20) V(21) V(22) virtual bool isOver(int layer); };
struct States73 { void change(int state) noexcept; };               // 0x06810e0
struct Timer73 {
    void start(float seconds) { mLeft = seconds; mIsRunning = true; }
    bool isOver() { if (mIsRunning) { const float left = mLeft - sFrameTime73; mLeft = left < 0 ? 0 : left; } return mLeft <= 0; }
    float mLeft; bool mIsRunning;
};
struct Mother73 : Mother<73> {
    USED void spitting();
    char _290[0xff0 - 0x290];
    States73 mStates;                                               // 0x0ff0
    char _ff1[0x1250 - 0xff1];
    Motion73* mMotion;                                              // 0x1250
    char _1258[0x12d0 - 0x1258];
    std::shared_ptr<Clip73> mClip;                                  // 0x12d0
    char _12e0[0xf0];
    Timer73 mWait;                                                  // 0x13d0
    unsigned mTurn;                                                 // 0x13d8
    char _13dc[8];
    int mCount;                                                     // 0x13e4
};
// family 0x06888e0 _ZN5birth8Mother738spittingEv
void Mother73::spitting() {
    const auto clip = mClip;
    if (!mMotion->isPlaying(clip.get()) && mMotion->isOver(0)) mMotion->play(clip, 0, 0);
    if (!mWait.isOver()) return;
    const Vector3f at = position() + turned73(turnOf73(Vector3f(0, mTurn * kTurnToRadians73, 0)), cMouth73);
    Birth<73> birth(0x1f4, mNumber);
    birth.mOptions.mAt[0] = mId;
    auto child = childOf<Child73>(bear(mLevel.lock(), birth));
    child->launch(at);
    mWait.start(1);
    mTurn -= 0x2aaaaac0;                                            // 60 degrees
    if (++mCount > 5) mStates.change(4);
}
}
