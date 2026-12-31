// Shows a text at an object and goes on when it has been read. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/Messages.h"
#define USED __attribute__((used))
#define KEPT(...) namespace std { inline namespace __1 { template <> __attribute__((noinline)) inline shared_ptr<__VA_ARGS__>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } } }
// ---- one number for each function
namespace talk { struct Person30; }
KEPT(talk::Person30)
namespace talk {
struct Place { float mData[12]; };
extern Place gDefaultPlace;                                         // 0x1cc6e10
struct Body {
    void updateWorld();                                             // 0x0fb63e0
    const Place& world() noexcept {
        if (mChanged) updateWorld();
        return mWorld;
    }
    char _0[0xb0];
    Place mWorld;                                                   // 0xb0
    bool mChanged;                                                  // 0xe0
};
}
// ---- one number for each function
namespace talk {
void showInto(NOESCAPE std::shared_ptr<Wait<30>>* out, Window* window, const Text<30>& text, const Place& place);
MAKER std::shared_ptr<Wait<30>> show(Window* window, const Text<30>& text, const Place& place) { std::shared_ptr<Wait<30>> made; showInto(&made, window, text, place); return made; }       // 0x0ef7a60
struct Person30 : Owner<30> {
    char _8[0x4a0 - 0x8];
    bool mTalking;                                                  // 0x4a0
};
inline Locked<30> window30() { AllTexts<30>::instance(); return lockWindow<30>(Screens<30>::instance()); }
struct Speaker30 {
    void talk();
    std::shared_ptr<Wait<30>> showText(Locked<30>& window, const Text<30>& text) {       // in line; as part of talk() two landing pads fall together
        return show(window.get().get(), text, *(mBody ? &mBody->world() : &gDefaultPlace));
    }
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
    char _18[0x80 - 0x18];
    Body* mBody;                                                    // 0x80
    char _88[0x3d8 - 0x88];
    char mText[0x40];                                               // 0x3d8
    size_t mTextLength;                                             // 0x418
};
void personInto30(NOESCAPE std::shared_ptr<Person30>* out, Object* p, void* counts);
MAKER std::shared_ptr<Person30> personOf30(Object* p, void* counts) { std::shared_ptr<Person30> made; personInto30(&made, p, counts); return made; }              // 0x0c5f9f0
struct Then30 { std::shared_ptr<Person30> mSelf; void operator()(Tag<30>) const; };
// family 0x0c60340 _ZN4talk9Speaker304talkEv
USED void Speaker30::talk() {
    std::shared_ptr<Person30> self = personOf30(mOwner, mOwnerCounts);
    Text<30> text = AllTexts<30>::instance().find(Name(mText, mTextLength));
    Locked<30> window = window30();
    std::shared_ptr<Wait<30>> wait = showText(window, text);
    if (wait) {
        After<Tag<30>>::end(wait, Then30{self});
        self->mTalking = true;
    }
}
}
