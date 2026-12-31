// Set-up of the tag where the player starts: a plain model, then the prepared part. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <> struct Entered<74> : Node {};
template <> struct Any<74> : Entered<74> {};
struct Motion74 {                                                   // see Motion68 in actor_named.cpp
    void* mObject; std::__shared_weak_count* mCount;
    const Motion74& clear() { mObject = nullptr; mCount = nullptr; return *this; }
    void release() { if (mCount) mCount->__release_shared(); }
};
struct Shape74 : Any<74> {                                          // see Shape68 in actor_named.cpp
    Shape74(const void* node, const Name& model, const Motion74& motion);        // 0x0943e90 as well
    virtual ~Shape74();                                             // 0x0944b50
    char _88[0x1d8 - 0x88];
    std::shared_ptr<void> mLoading;                                 // 0x1d8
    char _1e8[0x2e0 - 0x1e8];
};
inline std::shared_ptr<Shape74> newShape74(const void* node, Motion74& motion) { return std::shared_ptr<Shape74>(new Shape74(node, Name("TagPlayerStart", 14), motion.clear())); }
template <> inline std::shared_ptr<Shape74> makeHere<74, Shape74>(const NodeArg<Owner<74>>& node) {
    Motion74 none;
    std::shared_ptr<Shape74> made = newShape74(&node, none);
    none.release();
    return made;
}
struct PlayerStart : Self<74> {
    std::shared_ptr<Shape74> mPart;                                 // 0x2a8
    void setUp();
};
// family 0x0e25a50 _ZN5field11PlayerStart5setUpEv
USED void PlayerStart::setUp() {
    std::shared_ptr<Self<74>> self = selfOf<Self<74>>(weak_from());
    mPart = addHere<74, Shape74>(this, Name("Npc", 3));
    if (mPart) {
        std::shared_ptr<Init<74>> init = addDeferredInit<74>(this, Name("DeferredInit", 12));
        After<Loaded<74>>::end(Place<74>::loading(mPart.get()), Start<74>{self, init});
    }
}
}
