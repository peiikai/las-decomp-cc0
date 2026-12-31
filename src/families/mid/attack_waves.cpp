// build: lto
// flags: -g
// An attack that switches itself on and off after random times, and where its place is worked out anew each time it starts. Names are guesses.
#include <math.h>
#include "actor/std.h"
#include "actor/Matrix.h"
#include "util/Random.h"
#define KEEP __attribute__((used))

extern float gFrameTime;                         // 0x1cc6e88
namespace per {
using nn::util::Vector3f;
struct Placed { Lanes mPosition, mRotation, mScale; };
extern const Placed cStanding;                   // 0x1cc6e10
struct Item { char _0[0xb0]; Placed mWorld; bool mIsMoved; void updateWorld(); };         // 0x0fb63e0
struct Carrier { char _0[0x80]; Item* mItem; };
template <int N> struct FileOf;
struct WaveSettings { char _0[0x58]; float mPause, mPauseSpread, mTime, mTimeSpread; };
template <class T, int N> struct Loaded {        // a part of a file, with the file
    const T* operator->() const { return mPart; }
    std::shared_ptr<FileOf<N>> mFile;
    const T* mPart;
};
template <class T, int N> inline Loaded<T, N> held(const Loaded<T, N>& part) { return part; }
struct Push { int m_0, m_4, mCount; };

inline float between(float middle, float spread) { float low = middle - spread, high = middle + spread; return low + (high - low) * gRandom.nextFloat(); }

inline float atLeast(float f) { return f < 0.0f ? 0.0f : f; }

struct WaveAttack {
    void push(const Push& push) noexcept;
    void updateOff() noexcept;
    void updateOn() noexcept;
    __attribute__((always_inline)) void placeAhead() noexcept {
        auto carrier = mCarrier.lock();
        Item* item = carrier->mItem;
        const Placed& at = place(item);
        // The z axis times the scale, turned. Written out here: with debug info the named values keep the order in which the game loads them.
        const Lanes &scale = at.mScale, &unit = Vector3f::ConstantUnitZ.mValue;
        float x = scale[0] * unit[0], y = scale[1] * unit[1], z = scale[2] * unit[2];
        HalfLanes xy = {x, y}, zw = {z, 0};
        Lanes q = at.mRotation;
        const Lanes sign = {-1, -1, -1, 1};
        Lanes conjugate = q * sign;
        Vector3f ahead;
        ahead.mValue = Lanes(vcombine_u8(uint8x8_t(xy), uint8x8_t(zw)));
        const Lanes& v = ahead.mValue;
        Lanes turned = product(q, product(v, conjugate));
        mAhead = at.mPosition + Lanes(uint32x4_t(turned) & uint32x4_t{~0u, ~0u, ~0u, 0});
    }
    static const Placed& place(Item* item) noexcept { if (!item) return cStanding; return world(item); }
    static const Placed& world(Item* item) noexcept { if (item->mIsMoved) item->updateWorld(); return item->mWorld; }
    __attribute__((always_inline)) void start() noexcept {
        mIsOn = true;
        if (mPushes) { mLeft = mPush.mCount; placeAhead(); }
    }
    bool wait() {
        float passed = gFrameTime, left = mWait - passed;
        bool goesOn = !(left <= 0.0f);
        mWait = goesOn ? left : 0.0f;
        return goesOn;
    }
    char _0[0x48];
    std::weak_ptr<Carrier> mCarrier;             // 0x48
    char _58[0x30];
    Loaded<WaveSettings, 1> mSettings;           // 0x88
    char _a0[0x50];
    float mWait;                                 // 0xf0
    char _f4;
    bool mIsOn, mIsAsked;                        // 0xf5
    char _f7[9];
    bool mPushes;                                // 0x100
    Push mPush;                                  // 0x104
    int mLeft;                                   // 0x110
    Lanes mAhead;                                // 0x120
};
KEEP void WaveAttack::push(const Push& push) noexcept { mPushes = true; mPush = push; mLeft = 0; placeAhead(); }
KEEP void WaveAttack::updateOff() noexcept {
    if (mIsOn) {
        if (mIsAsked) return;
        if (!wait()) mIsOn = false;
    } else if (mIsAsked) start();
    else {
        float middle = held(mSettings)->mPause, spread = held(mSettings)->mPauseSpread;
        mWait = atLeast(between(middle, spread));
    }
}
KEEP void WaveAttack::updateOn() noexcept {
    if (mIsOn) {
        float middle = held(mSettings)->mTime, spread = held(mSettings)->mTimeSpread;
        mWait = atLeast(between(middle, spread));
    } else if (!wait() || mIsAsked) start();
}
// family 0x00cd0c0 _ZN3per10WaveAttack4pushERKNS_4PushE
// family 0x00cb650 _ZN3per10WaveAttack9updateOffEv
// family 0x00cb9e0 _ZN3per10WaveAttack8updateOnEv
}
