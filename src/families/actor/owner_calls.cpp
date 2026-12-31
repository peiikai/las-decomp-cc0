// build: lto
// Small functions that act on an object through a pointer that may be gone. Names are guesses.
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
struct Part {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3)
    virtual void setOn(bool on);                                         // 0x80
};
struct StateMachine { void change(unsigned char state) noexcept; };         // lib/actor_small.cpp
struct Watched : Object {
    template <int AT> Part* partAt() { return *(Part**)((char*)this + AT); }
    template <int AT> void setAt(unsigned char value) { ((unsigned char*)this)[AT] = value; }
};
struct Watcher {
    std::weak_ptr<Watched> mOwner;
    __attribute__((used)) void setState(unsigned char state) const {
        auto owner = mOwner.lock();
        if (isAlive(owner)) ((StateMachine*)((char*)owner.get() + 0xff0))->change(state);
    }
    template <int AT> __attribute__((used)) void setValue(unsigned char value) const {
        auto owner = mOwner.lock();
        if (isAlive(owner)) owner->setAt<AT>(value);
    }
    template <int AT> __attribute__((used)) void setPart(bool on) const {
        auto owner = mOwner.lock();
        if (isAlive(owner)) owner->partAt<AT>()->setOn(on);
    }
};
#define SETTER(at) template void Watcher::setValue<at>(unsigned char) const;
SETTER(0x14a0) SETTER(0x1530) SETTER(0x14a1) SETTER(0x13c0) SETTER(0x1120) SETTER(0x1450) SETTER(0x1490) SETTER(0x1560) SETTER(0x14c0)

template void Watcher::setPart<0xff0>(bool) const;
template void Watcher::setPart<0x1410>(bool) const;
template void Watcher::setPart<0x10f0>(bool) const;

// Shows or hides the object that a source gives out (0x990970; the caller asks for the argument "visible").
struct Displayed : Object {
    static bool isActive(unsigned f) { return (f & 0x40000017) == 0x17; }
    void setVisible(bool on) noexcept {
        bool was = isActive(mFlags);
        mFlags = !on ? mFlags & ~1u : mFlags | 1;
        if (was != isActive(mFlags)) v10();                              // 0x50: active or not has changed
    }
};
inline bool isGone(std::shared_ptr<Object> p) { return !p || p->mFlags & Object::cDead; }
struct Base1 { virtual ~Base1(); };                                      // guess: two other virtual bases, as in enemy_play.cpp
struct Base2 { virtual ~Base2(); };
struct Checked { virtual void s0(); virtual void s1(); virtual void s2(); virtual bool isValid() const; };    // 0x18
struct Source : virtual Base1, virtual Base2, virtual Checked {
    virtual void t2(); virtual void t3();
    virtual std::shared_ptr<Displayed> get() const;                      // 0x20
};
struct Display {
    char _0[0x2e0];
    Source* mSource;                                                     // 0x2e0
    __attribute__((used)) void setVisible(bool on);
};
void Display::setVisible(bool on) {
    if (!mSource->isValid()) return;
    if (isGone(mSource->get())) return;
    mSource->get()->setVisible(on);
}
}
// family 0x0990970 _ZN3per7Display10setVisibleEb
// family 0x0169ab0 _ZNK3per7Watcher8setValueILi5280EEEvh
// family 0x0194b70 _ZNK3per7Watcher8setValueILi5424EEEvh
// family 0x031f310 _ZNK3per7Watcher8setValueILi5281EEEvh
// family 0x035d730 _ZNK3per7Watcher8setValueILi5056EEEvh
// family 0x0373310 _ZNK3per7Watcher8setValueILi4384EEEvh
// family 0x046a040 _ZNK3per7Watcher8setValueILi5200EEEvh
// family 0x0562600 _ZNK3per7Watcher8setValueILi5264EEEvh
// family 0x0604ec0 _ZNK3per7Watcher8setValueILi5472EEEvh
// family 0x070e6d0 _ZNK3per7Watcher8setValueILi5312EEEvh
// family 0x0159170 _ZNSt3__110shared_ptrIN3per7WatchedEED2Ev
// family 0x0393810 _ZNK3per7Watcher7setPartILi4080EEEvb
// family 0x04864e0 _ZNK3per7Watcher7setPartILi5136EEEvb
// family 0x0672780 _ZNK3per7Watcher7setPartILi4336EEEvb
// family 0x040c780 _ZNK3per7Watcher8setStateEh
