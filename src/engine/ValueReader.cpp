// build: lto
// A stretch of time that somebody else keeps: where it starts and when it is over. Names are ours.
#include <cmath>
#include <cstdint>
#include <memory>

#define USED __attribute__((used))

namespace engine {
static const float cSmall = 0.00001f;
struct Stretch { uint32_t mStart, mLength; };
struct KeptNumber {                     // the stretch and what keeps it alive
    std::shared_ptr<void> mKeeper;
    const Stretch* mNumber;             // +0x10
};
class ValueReader {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void onStart(float now, float before);      // 0x30
    float getValue() const;
    bool update(float now, float before) noexcept;
    enum { cLooped = 1, cEnded = 2, cStarted = 4, cStops = 8 };
    char _8[0x18];
    uint32_t mFlags;                    // +0x20
};
void findNumber(KeptNumber* __restrict place, const ValueReader* reader);       // 0x10ceb30
struct NumberHandle {
    explicit NumberHandle(const ValueReader* reader) { findNumber(&mKept, reader); }
    ~NumberHandle() { mKept.~KeptNumber(); }
    union { KeptNumber mKept; };
};
// 0x10ceeb0 _ZNK6engine11ValueReader8getValueEv
USED float ValueReader::getValue() const {
    NumberHandle number(this);
    return number.mKept.mNumber ? float(number.mKept.mNumber->mStart) : 0.0f;
}
// OPEN 0x10ce970 _ZN6engine11ValueReader6updateEff: same instructions, blocks in another order
USED bool ValueReader::update(float now, float before) noexcept {
    mFlags &= ~(cEnded | cStarted);
    NumberHandle number(this);
    if (const Stretch* stretch = number.mKept.mNumber) {
        if (float(stretch->mStart + stretch->mLength) <= now) {
            bool stops = mFlags & cStops;
            mFlags |= cEnded;
            if (stops) return true;
        }
        if (mFlags & cLooped) {
            float start = stretch->mStart;
            if (now < before) {
                if (std::fabs(start - now) < cSmall) {
                    mFlags |= cStarted;
                    onStart(now, before);
                }
            } else if (start <= now && start > before) {
                mFlags |= cStarted;
                onStart(now, before);
            }
        } else if (before > now) {
            mFlags |= cLooped;
            if (std::fabs(float(stretch->mStart) - now) < cSmall) {
                mFlags |= cStarted;
                onStart(now, before);
            }
        }
    }
    return false;
}
}  // namespace engine
