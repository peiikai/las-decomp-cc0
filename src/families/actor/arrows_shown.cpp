// Starts the animation of the arrows on the left, on the right or on both sides and tells the window about it. Names are guesses.
// build: lto
#include "actor/Factory.h"

namespace per {
struct Playing {};
struct Animator {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21();
    virtual ~Animator();
    virtual std::shared_ptr<Playing> play(const Name& name, bool restart, float frame);        // 0xc0
};
struct Shown {
    char _0[0x40];
    unsigned mFlags;                             // 0x40: bit 30 when it is gone
};
struct Window : Shown {
    char _44[0x43d - 0x44];
    bool mLeft, mRight;                          // 0x43d
};
inline bool isAlive(std::shared_ptr<Shown> p) { return p && !(p->mFlags & 0x40000000); }

struct Arrows {
    char _0[0x2b0];
    Animator* mAnimator;                         // 0x2b0
    char _2b8[0x6e8 - 0x2b8];
    std::weak_ptr<Window> mWindow;               // 0x6e8
    __attribute__((used)) void playBoth();
    __attribute__((used)) void playRight();
    __attribute__((used)) void playLeft();
    __attribute__((used)) std::shared_ptr<Window> window() { return mWindow.lock(); }
};
// family 0x09f58d0 _ZN3per6Arrows8playBothEv
void Arrows::playBoth() {
    mAnimator->play(Name("operation_lp_c", 14), true, -1.0f);
    std::shared_ptr<Window> window = mWindow.lock();
    if (isAlive(window)) { window->mLeft = true; window->mRight = true; }
}
// family 0x09f5b90 _ZN3per6Arrows9playRightEv
void Arrows::playRight() {
    mAnimator->play(Name("operation_lp_r", 14), true, -1.0f);
    std::shared_ptr<Window> window = mWindow.lock();
    if (isAlive(window)) { window->mLeft = true; window->mRight = false; }
}
// family 0x09f5e50 _ZN3per6Arrows8playLeftEv
void Arrows::playLeft() {
    mAnimator->play(Name("operation_lp_l", 14), true, -1.0f);
    std::shared_ptr<Window> window = mWindow.lock();
    if (isAlive(window)) { window->mLeft = false; window->mRight = true; }
}
}
