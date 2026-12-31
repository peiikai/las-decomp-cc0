// build: lto
// An object that is given six callbacks, one set for each group of kinds. Each callback is a lambda that keeps the object.
// Names and signatures are guesses.
#include "lib/captures.h"
namespace per {
template <int N> struct Param5 { int id; };
struct Mode { char _00[0x58]; unsigned char mKind; };
extern Mode cMode;                                              // 0x1cc1370
struct ModeLock {                                               // moved by 0x0edc2a0
    ModeLock(Mode* p) : mPointer(p) {}
    __attribute__((noinline)) ModeLock& operator=(ModeLock&& o) { mKeep = std::move(o.mKeep); mPointer = o.mPointer; o.mPointer = nullptr; return *this; }
    std::shared_ptr<Mode> mKeep;
    Mode* mPointer;                                             // 0x10
};
template <class T> struct Hook {
    template <class F> __attribute__((noinline)) void operator=(F&& f) { mCall = std::forward<F>(f); }
    std::function<void(T&)> mCall;
};
struct Hooks {
    template <int N> struct Call { Hooks* mOwner; template <class T> void operator()(T&) const; };
    template <int N> struct Empty { template <class T> void operator()(T&) const; };
    KEEP void start();
    ModeLock mLock;
    unsigned char mKind;                                        // 0x18
    char _19[0xd0 - 0x19];
    Hook<Param5<0>> md0;
    Hook<Param5<1>> m100;
    Hook<Param5<2>> m130;
    Hook<Param5<3>> m160;
    Hook<Param5<4>> m190;
    Hook<Param5<4>> m1c0;
};
void Hooks::start() {
    mKind = cMode.mKind;
    mLock = ModeLock(&cMode);
    if (mKind == 0xff) {
        md0 = Call<0>{this};
        m100 = Call<1>{this};
        m130 = Call<2>{this};
        m160 = Call<3>{this};
        m190 = Call<4>{this};
        m1c0.mCall = Empty<5>();
    } else if (mKind < 10 && mKind != 8) {
        md0 = Call<6>{this};
        m100 = Call<7>{this};
        m130 = Call<8>{this};
        m160 = Call<9>{this};
        m190 = Call<10>{this};
        m1c0.mCall = Empty<11>();
    } else {
        md0 = Call<12>{this};
        m100 = Call<13>{this};
        m130 = Call<14>{this};
        m160 = Call<15>{this};
        m190 = Call<16>{this};
        m1c0.mCall = Empty<17>();
    }
}
// The setters are assignments: there the right side is worked out before the left one.
// Second users, so that the functions stay functions.
KEEP void keepLock(Hooks* h, Mode* p) { h->mLock = ModeLock(p); }
KEEP void keepSets(Hooks* h) {
    h->md0 = Hooks::Call<0>{h};
    h->m100 = Hooks::Call<1>{h};
    h->m130 = Hooks::Call<2>{h};
    h->m160 = Hooks::Call<3>{h};
    h->m190 = Hooks::Call<4>{h};
    h->md0 = Hooks::Call<6>{h};
    h->m100 = Hooks::Call<7>{h};
    h->m130 = Hooks::Call<8>{h};
    h->m160 = Hooks::Call<9>{h};
    h->m190 = Hooks::Call<10>{h};
    h->md0 = Hooks::Call<12>{h};
    h->m100 = Hooks::Call<13>{h};
    h->m130 = Hooks::Call<14>{h};
    h->m160 = Hooks::Call<15>{h};
    h->m190 = Hooks::Call<16>{h};
}
}
// family 0x0edc0a0 _ZN3per5Hooks5startEv
// family 0x0edc2a0 _ZN3per8ModeLockaSEOS0_
// family 0x0edc320 _ZN3per4HookINS_6Param5ILi0EEEEaSINS_5Hooks4CallILi0EEEEEvOT_
// family 0x0edc390 _ZN3per4HookINS_6Param5ILi1EEEEaSINS_5Hooks4CallILi1EEEEEvOT_
// family 0x0edc400 _ZN3per4HookINS_6Param5ILi2EEEEaSINS_5Hooks4CallILi2EEEEEvOT_
// family 0x0edc470 _ZN3per4HookINS_6Param5ILi3EEEEaSINS_5Hooks4CallILi3EEEEEvOT_
// family 0x0edc4e0 _ZN3per4HookINS_6Param5ILi4EEEEaSINS_5Hooks4CallILi4EEEEEvOT_
// family 0x0edc690 _ZN3per4HookINS_6Param5ILi0EEEEaSINS_5Hooks4CallILi6EEEEEvOT_
// family 0x0edc700 _ZN3per4HookINS_6Param5ILi1EEEEaSINS_5Hooks4CallILi7EEEEEvOT_
// family 0x0edc770 _ZN3per4HookINS_6Param5ILi2EEEEaSINS_5Hooks4CallILi8EEEEEvOT_
// family 0x0edc7e0 _ZN3per4HookINS_6Param5ILi3EEEEaSINS_5Hooks4CallILi9EEEEEvOT_
// family 0x0edc850 _ZN3per4HookINS_6Param5ILi4EEEEaSINS_5Hooks4CallILi10EEEEEvOT_
// family 0x0edc8c0 _ZN3per4HookINS_6Param5ILi0EEEEaSINS_5Hooks4CallILi12EEEEEvOT_
// family 0x0edc930 _ZN3per4HookINS_6Param5ILi1EEEEaSINS_5Hooks4CallILi13EEEEEvOT_
// family 0x0edc9a0 _ZN3per4HookINS_6Param5ILi2EEEEaSINS_5Hooks4CallILi14EEEEEvOT_
// family 0x0edca10 _ZN3per4HookINS_6Param5ILi3EEEEaSINS_5Hooks4CallILi15EEEEEvOT_
// family 0x0edca80 _ZN3per4HookINS_6Param5ILi4EEEEaSINS_5Hooks4CallILi16EEEEEvOT_
