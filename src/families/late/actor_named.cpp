// Set-up of the characters that have the name of their model with them. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
struct Buffer { char mText[0x20]; size_t mLength; operator Name() const { return Name(mText, mLength); } };
// The component itself, not a class made from it. Here the empty third argument is something that has to be released, in the other
// classes not; which type the constructor really takes is not known.
template <> struct Entered<68> : Node {};
template <> struct Any<68> : Entered<68> {};
struct Motion68 {                                                   // guess: the two words of a shared pointer. The game releases it on the way out, but not when something is thrown, so it has no destructor
    void* mObject; std::__shared_weak_count* mCount;
    const Motion68& clear() { mObject = nullptr; mCount = nullptr; return *this; }
    void release() { if (mCount) mCount->__release_shared(); }
};
struct Shape68 : Any<68> {
    Shape68(const void* node, const Name& model, const Motion68& motion);        // 0x0943e90 as well
    virtual ~Shape68();                                             // 0x0944b50
    char _88[0x1d8 - 0x88];
    std::shared_ptr<void> mLoading;                                 // 0x1d8
    char _1e8[0x2e0 - 0x1e8];
};
inline std::shared_ptr<Shape68> newShape68(const void* node, const Buffer& name, Motion68& motion) { return std::shared_ptr<Shape68>(new Shape68(node, name, motion.clear())); }
template <> inline std::shared_ptr<Shape68> makeHere<68, Shape68, Buffer>(const NodeArg<Owner<68>>& node, const Buffer& name) {
    Motion68 none;
    std::shared_ptr<Shape68> made = newShape68(&node, name, none);
    none.release();
    return made;
}
struct Named68 : Self<68> {
    Buffer mModel;                                                  // 0x2a8
    std::shared_ptr<Shape68> mPart;                                 // 0x2d0
    void setUp();
};
// family 0x09feff0 _ZN5field7Named685setUpEv
USED void Named68::setUp() {
    std::shared_ptr<Init<68>> init = addDeferredInit<68>(this, Name("DeferredInit", 12));
    mPart = addHere<68, Shape68>(this, Name("Npc", 3), mModel);
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<68>>::end(Place<68>::loading(mPart.get()), Ready<68>{init});
}
}
