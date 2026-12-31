// A walker that needs a way to its goal starts the search for one, and goes on when it is over. Names are guesses.
// build: lto ../lib/types.cpp
#include <arm_neon.h>
#include <vector>
#include "actor/std.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace paths {
template <int N> struct Tag {};
struct Object56 { virtual ~Object56(); };
struct Walker56;
struct Step { float32x4_t mPlace; bool _10; char _11[15]; };
struct Search56 : After<Tag<56>>::Ending {                          // 0x160 bytes
    Search56(const float32x4_t& from, const float32x4_t& to, std::function<bool(const float32x4_t&)> isFree, float width, bool a, bool b) noexcept;      // 0x916c80
    char _008[0xd4 - 0x08];
    int mSteps;                                                     // 0x0d4
    char _0d8[0x160 - 0x0d8];
};
struct IsFree56 { Walker56* mSelf; bool operator()(const float32x4_t&) const; };
struct Found56 { std::shared_ptr<Walker56> mSelf; void operator()(Tag<56>) const; };
void selfInto(NOESCAPE std::shared_ptr<Walker56>* out, Object56* self, std::__shared_weak_count* counts);
MAKER std::shared_ptr<Walker56> self56(Object56* self, std::__shared_weak_count* counts) { std::shared_ptr<Walker56> made; selfInto(&made, self, counts); return made; }     // 0x91acc0
struct Walker56 {
    void* _00;
    Object56* mMe; std::__shared_weak_count* mMyCounts;             // 0x08
    char _18[0x60 - 0x18];
    std::shared_ptr<Search56> mSearch;                              // 0x60
    float32x4_t mGoal;                                              // 0x70
    bool mHasGoal;                                                  // 0x80
    char _81[0x94 - 0x81];
    float mWidth;                                                   // 0x94
    int _98;
    bool m9c, m9d;                                                  // 0x9c
    char _9e[0x160 - 0x9e];
    bool mIsWalking, mIsSearching;                                  // 0x160
    std::vector<Step> mWay;                                         // 0x168
    float mLength;                                                  // 0x180
    unsigned char mState;                                           // 0x184
    size_t mNext;                                                   // 0x188
    float32x4_t place() const noexcept;                             // 0x91aba0
    void search() noexcept;
};
// family 0x091a600 _ZN5paths8Walker566searchEv
void Walker56::search() noexcept {
    std::shared_ptr<Walker56> self = self56(mMe, mMyCounts);
    mWay.clear();
    bool was = mIsWalking;
    mLength = 0;
    mNext = 0;
    if (was) mIsWalking = false;
    const float32x4_t from = place();
    std::shared_ptr<Search56> made(new Search56(from, mGoal, IsFree56{this}, mWidth, m9c, m9d));
    made->mSteps = 8;
    mSearch = made;
    mState = 3;
    mIsSearching = true;
    mHasGoal = false;
    After<Tag<56>>::end(made, Found56{self});
}
USED void other56(Walker56* a) { a->search(); a->search(); self56(a->mMe, a->mMyCounts); }
}
