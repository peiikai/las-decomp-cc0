// Functions lifted from machine code. Written by tools/lift.py; see there what is known about names (nothing) and layouts (what is used).
// flags: -g
#include <memory>
#include <math.h>
extern "C" { int __cxa_guard_acquire(void*) noexcept; void __cxa_guard_release(void*) noexcept; void __cxa_guard_abort(void*) noexcept; }
#define unset(guard) __builtin_expect(!(__atomic_load_n(guard, __ATOMIC_ACQUIRE) & 1), 0)         // a local static that has no value yet
template <class T> inline T& itself(T& x) { return x; }     // an object by reference: its virtual functions are looked up
struct Pair { unsigned long a, b; };          // a result in two registers
// An object made on first use, with a function that destroys it: Class::instance() in the game, see PlayerManager.h. N is its size.
template<int N> struct Single { char _[N]; Single(void* make) { ((void (*)(void*))make)(this); } };
template<int N> inline Single<N>* single(void* at, void* make, void* end) {
    auto& p = *(std::unique_ptr<Single<N>, void (*)(Single<N>*)>*)at;
    if (!p) { p.reset(new Single<N>(make)); p.get_deleter() = (void (*)(Single<N>*))end; }
    return p.get();
}
#define pairA(p) (p).a
#define pairB(p) (p).b
struct Ret { unsigned long a[4]; Ret(const Ret&); };          // a result that is handed on in memory
typedef float V4 __attribute__((vector_size(16)));
using Owner = std::__shared_weak_count;          // the counts of an object that is shared
// What has to be undone when a call throws; stands for local objects with destructors that are not known yet.
#define INLINE __attribute__((always_inline))
#define ELSEWHERE __attribute__((weak))          // stands for a function of another source file: put in only at link time
#define HIDDEN __attribute__((nodebug))      // the compiler's own flag of a `new T(...)`: it has no name in the debug info, which decides where it is set
template<int N, class... A> inline INLINE void put(void* to, void* self, A... a) { new (to) Ret(((Ret (*)(void*, A...))(*(void***)self)[N])(self, a...)); }          // the same for a virtual function
// The function has a local object that leaves no code but keeps its last call from becoming a jump (see docs/MATCHING.md, "Helpers in another file").
#define LOCAL __attribute__((disable_tail_calls))
template<class T, class U> static inline INLINE T bits(U u) { T t; __builtin_memcpy(&t, &u, sizeof t); return t; }
inline bool isAlive(const void* object) { return object && !(((const unsigned*)object)[16] & 0x40000000); }      // see lib/states.h
inline bool isActive(const void* object) { return (((const unsigned*)object)[16] & 0x40000017) == 0x17; }
// a shared_ptr made for one call; see lib/states.h
struct Two { unsigned char a, b; };      // two small numbers given back together
struct Made : Two { inline Made(int x, int y) { a = x; b = y; } };
struct Thing { char _0[0x40]; unsigned flags; };
struct Copy {
    alignas(8) char raw[16];
    inline INLINE Copy(const void* object, Owner* owner) { __builtin_memcpy(raw, &object, 8); __builtin_memcpy(raw + 8, &owner, 8); }
    inline INLINE operator const std::shared_ptr<Thing>&() const { return *reinterpret_cast<const std::shared_ptr<Thing>*>(raw); }
};
inline bool isAlive(std::shared_ptr<Thing> p) { return p && !(p->flags & 0x40000000); }
struct Rare { char _0[0x40]; unsigned flags; };          // the same for a kind of object that is mostly not there
struct RareCopy {
    alignas(8) char raw[16];
    inline INLINE RareCopy(const void* object, Owner* owner) { __builtin_memcpy(raw, &object, 8); __builtin_memcpy(raw + 8, &owner, 8); }
    inline INLINE operator const std::shared_ptr<Rare>&() const { return *reinterpret_cast<const std::shared_ptr<Rare>*>(raw); }
};
inline bool isAlive(std::shared_ptr<Rare> p) { return p && !(p->flags & 0x40000000); }
template<class S, int K> struct Item { char _0[0x40]; unsigned flags; };          // the same with a class for each place, so that each has counts of its own (style 'own')
template<class S, int K> struct ItemCopy {
    alignas(8) char raw[16];
    inline INLINE ItemCopy(const void* object, Owner* owner) { __builtin_memcpy(raw, &object, 8); __builtin_memcpy(raw + 8, &owner, 8); }
    inline INLINE operator const std::shared_ptr<Item<S, K>>&() const { return *reinterpret_cast<const std::shared_ptr<Item<S, K>>*>(raw); }
};
template<class S, int K> union Held {          // what weak_ptr::lock() gives, when it is let go of by a function that was not put in place
    std::shared_ptr<Item<S, K>> p; Owner* raw[2];
    inline INLINE Held(void* weak) : p(reinterpret_cast<std::weak_ptr<Item<S, K>>*>(weak)->lock()) {}
    inline INLINE ~Held() {}
    inline INLINE operator const std::shared_ptr<Item<S, K>>&() const { return p; }
};
template<class S, int K> inline bool isAlive(std::shared_ptr<Item<S, K>> p) { return p && !(p->flags & 0x40000000); }
struct Any; typedef void (Any::*Method)();
inline INLINE float notSet() { float f; return f; }
#define fundef notSet()          // a decimal argument the caller does not set
template<class F> struct Guard { F f; bool on; inline INLINE ~Guard() { if (on) f(); } };
#include "lib/vec.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_821470 {
struct C_821470;
struct C_821470_2;
struct C_821470_1;
struct C_821470 {
    void f_821470();
    char _0[0x8];
    C_821470_1* m8;
};
struct C_821470_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_821470_1 {
    char _0[0x8];
    C_821470_2 m8;
};
void C_821470::f_821470() {
    itself(m8->m8).v6();
}
}

namespace at_821520 {
struct C_821520;
struct C_821520_3;
struct C_821520_4;
struct C_821520_1;
struct C_821520_2;
struct C_821520 {
    void f_821520();
    C_821520_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_821520_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_821520_3 {
};
struct C_821520_4 {
};
struct C_821520_1 {
    char _0[0x70];
    C_821520_3 m70;
    char _71[0x47];
    C_821520_4 mb8;
};
struct C_821520_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_821520_1 data_1bc20f8;
void C_821520::f_821520() {
    m68 = &data_1bc20f8.m70;
    m70 = &data_1bc20f8.mb8;
    m0 = &data_1bc20f8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_821580 {
struct C_821580;
struct C_821580_3;
struct C_821580_4;
struct C_821580_1;
struct C_821580_2;
struct C_821580 {
    void f_821580();
    C_821580_1* m0;
    void* m8;
    char _10[0x18];
    C_821580_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_821580_3 {
};
struct C_821580_4 {
};
struct C_821580_1 {
    char _0[0x70];
    C_821580_3 m70;
    char _71[0x47];
    C_821580_4 mb8;
};
struct C_821580_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern C_821580_1 data_1bc20f8;
void C_821580::f_821580() {
    m68 = &data_1bc20f8.m70;
    m70 = &data_1bc20f8.mb8;
    m0 = &data_1bc20f8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_821950 {
struct C_821950 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void f_821950();
    char _8[0x5c];
    unsigned char m64;
};
void C_821950::f_821950() {
    if (!(v3() >> 0 & 1) && !(v6() >> 0 & 1)) {
        m64 = 1;
    }
}
}

namespace at_8219b0 {
struct C_8219b0_0;
struct C_8219b0_1;
struct C_8219b0_2;
struct C_8219b0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_8219b0_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_8219b0_1 {
    void* m0;
};
struct C_8219b0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc20f8;
void f_8219b0(C_8219b0_1* x0) {
    C_8219b0_0* x19_1 = (C_8219b0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m68 = ((char*)&data_1bc20f8 + 112);
    x19_1->m70 = ((char*)&data_1bc20f8 + 184);
    x19_1->m0 = &data_1bc20f8;
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    x19_1->m8 = &data_1b59650;
    x19_1->m10 = &data_1b59698;
    x19_1->m18 = nullptr;
}
}

namespace at_821a20 {
struct C_821a20_0;
struct C_821a20_1;
struct C_821a20_2;
struct C_821a20_0 {
    void* m0;
    void* m8;
    char _10[0x18];
    C_821a20_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_821a20_1 {
    void* m0;
};
struct C_821a20_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bc20f8;
void f_821a20(C_821a20_1* x0) {
    C_821a20_0* x19_1 = (C_821a20_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m68 = ((char*)&data_1bc20f8 + 112);
    x19_1->m70 = ((char*)&data_1bc20f8 + 184);
    x19_1->m0 = &data_1bc20f8;
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    ::operator delete(x19_1);
}
}

namespace at_821a80 {
struct C_821a80_0;
struct C_821a80_1;
struct C_821a80_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    char _8[0x5c];
    unsigned char m64;
};
struct C_821a80_1 {
    void* m0;
};
void f_821a80(C_821a80_1* x0) {
    C_821a80_0* x19_1 = (C_821a80_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (!(x19_1->v3() >> 0 & 1) && !(x19_1->v6() >> 0 & 1)) {
        x19_1->m64 = 1;
    }
}
}

namespace at_821b00 {
struct C_821b00;
struct C_821b00_1;
struct C_821b00 {
    void f_821b00();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_821b00_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    void* m80;
    void* m88;
};
struct C_821b00_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2080;
extern char data_1bc20f8;
void C_821b00::f_821b00() {
    m0 = &data_1bc2080;
    m80 = ((char*)&data_1bc20f8 + 112);
    m88 = ((char*)&data_1bc20f8 + 184);
    m18 = &data_1bc20f8;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_821b80 {
struct C_821b80;
struct C_821b80_1;
struct C_821b80 {
    void f_821b80();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_821b80_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    void* m80;
    void* m88;
};
struct C_821b80_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2080;
extern char data_1bc20f8;
void C_821b80::f_821b80() {
    m0 = &data_1bc2080;
    m80 = ((char*)&data_1bc20f8 + 112);
    m88 = ((char*)&data_1bc20f8 + 184);
    m18 = &data_1bc20f8;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_822550 {
struct C_822550;
struct C_822550_3;
struct C_822550_1;
struct C_822550_2;
struct C_822550 {
    void f_822550();
    C_822550_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_822550_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    Owner* m78;
    char _80[0x8];
    void* m88;
};
struct C_822550_3 {
};
struct C_822550_1 {
    char _0[0x58];
    C_822550_3 m58;
};
struct C_822550_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_822550_1 data_1bc2240;
void C_822550::f_822550() {
    Owner* x20_1 = m78;
    m0 = &data_1bc2240;
    m88 = &data_1bc2240.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_822630 {
struct C_822630;
struct C_822630_3;
struct C_822630_1;
struct C_822630_2;
struct C_822630 {
    void f_822630();
    C_822630_1* m0;
    void* m8;
    char _10[0x18];
    C_822630_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    Owner* m78;
    char _80[0x8];
    void* m88;
};
struct C_822630_3 {
};
struct C_822630_1 {
    char _0[0x58];
    C_822630_3 m58;
};
struct C_822630_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern C_822630_1 data_1bc2240;
void C_822630::f_822630() {
    Owner* x20_1 = m78;
    m0 = &data_1bc2240;
    m88 = &data_1bc2240.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_822740 {
struct C_822740_0;
struct C_822740_1;
struct C_822740_2;
struct C_822740_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_822740_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    Owner* m78;
    char _80[0x8];
    void* m88;
};
struct C_822740_1 {
    void* m0;
};
struct C_822740_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2240;
void f_822740(C_822740_1* x0) {
    C_822740_0* x20_1 = (C_822740_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x19_1 = x20_1->m78;
    x20_1->m0 = &data_1bc2240;
    x20_1->m88 = ((char*)&data_1bc2240 + 88);
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = x20_1->m68;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x20_1->m8 = &data_1b59608;
    x20_1->m40.~recursive_mutex();
    x20_1->m28->sub_00b0b60();
    x20_1->m8 = &data_1b59650;
    x20_1->m10 = &data_1b59698;
    x20_1->m18 = nullptr;
}
}

namespace at_822830 {
struct C_822830_0;
struct C_822830_1;
struct C_822830_2;
struct C_822830_0 {
    void* m0;
    void* m8;
    char _10[0x18];
    C_822830_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    Owner* m78;
    char _80[0x8];
    void* m88;
};
struct C_822830_1 {
    void* m0;
};
struct C_822830_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bc2240;
void f_822830(C_822830_1* x0) {
    C_822830_0* x19_1 = (C_822830_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x20_1 = x19_1->m78;
    x19_1->m0 = &data_1bc2240;
    x19_1->m88 = ((char*)&data_1bc2240 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    ::operator delete(x19_1);
}
}

namespace at_822920 {
struct C_822920_0 {
    void* m0;
};
unsigned long f_822920(C_822920_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 128);
}
}

namespace at_822940 {
struct C_822940;
struct C_822940_1;
struct C_822940 {
    void f_822940();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_822940_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    Owner* m90;
    char _98[0x8];
    void* ma0;
};
struct C_822940_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc21e0;
extern char data_1bc2240;
void C_822940::f_822940() {
    Owner* x20_1 = m90;
    m0 = &data_1bc21e0;
    m18 = &data_1bc2240;
    ma0 = ((char*)&data_1bc2240 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m80;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_822a30 {
struct C_822a30;
struct C_822a30_1;
struct C_822a30 {
    void f_822a30();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_822a30_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    Owner* m90;
    char _98[0x8];
    void* ma0;
};
struct C_822a30_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc21e0;
extern char data_1bc2240;
void C_822a30::f_822a30() {
    Owner* x20_1 = m90;
    m0 = &data_1bc21e0;
    m18 = &data_1bc2240;
    ma0 = ((char*)&data_1bc2240 + 88);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m80;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_822b30 {
struct C_822b30;
struct C_822b30_3;
struct C_822b30_1;
struct C_822b30_2;
struct C_822b30 {
    void f_822b30();
    char _0[0x18];
    C_822b30_1* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_822b30_2* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    Owner* m90;
    char _98[0x8];
    void* ma0;
};
struct C_822b30_3 {
};
struct C_822b30_1 {
    char _0[0x58];
    C_822b30_3 m58;
};
struct C_822b30_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_822b30_1 data_1bc2240;
void C_822b30::f_822b30() {
    Owner* x20_1 = m90;
    m18 = &data_1bc2240;
    ma0 = &data_1bc2240.m58;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m80;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
}
}

namespace at_8231d0 {
struct C_8231d0_0;
struct C_8231d0_1;
struct C_8231d0_2;
struct C_8231d0_0 {
    void* m0;
};
struct C_8231d0_1 {
    char _0[0x80];
    unsigned long m80;
};
struct C_8231d0_2 {
    void* m0;
    unsigned long m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(unsigned long, void*, unsigned long) __asm__("__builtin_memcpy");
C_8231d0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void* f_8231d0(C_8231d0_1* x0, C_8231d0_2* x1) {
    C_8231d0_0* x0_4;
    unsigned long x2_1;
    unsigned long x8_1;
    unsigned long x8_2;
    unsigned long x9_2;
    x8_1 = x0->m80;
    x2_1 = x1->m8;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 + x8_1 >= 128) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy((void*)((char*)x0 + x8_1), x1->m0, x2_1);
        x9_2 = x1->m8;
        x8_1 = x0->m80;
    } else {
        x9_2 = 0;
    }
    x8_2 = x8_1 + x9_2;
    x0->m80 = x8_2;
    *(unsigned char*)((char*)x0 + x8_2) = 0;
    return x0;
}
}

namespace at_823d60 {
struct C_823d60;
struct C_823d60_4;
struct C_823d60_1;
struct C_823d60_2;
struct C_823d60_3;
struct C_823d60 {
    void sub_0823e10(void*, void*);
    void f_823d60(void* x1, C_823d60_2* x2, C_823d60_3* x3);
};
struct C_823d60_4 {
    void sub_0031100(void*);
};
struct C_823d60_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_823d60_4 m30;
    char _31[0x1bf];
};
struct C_823d60_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_823d60_3 {
    void* m0;
};
void C_823d60::f_823d60(void* x1, C_823d60_2* x2, C_823d60_3* x3) {
    Owner* x8_5;
    C_823d60_1 fr0;
    fr0.m0 = x2->m0;
    fr0.m8 = x2->m8;
    fr0.m10 = x2->m10;
    fr0.m18 = x2->m18;
    x8_5 = x2->m20;
    fr0.m20 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    fr0.m30.sub_0031100(x1);
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0823e10(&fr0, x3->m0);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

namespace at_824180 {
struct C_824180_3;
struct C_824180_4;
struct C_824180_2;
struct C_824180;
struct C_824180_1;
struct C_824180_3 {
};
struct C_824180_4 {
    void sub_00b9bb0();
};
struct C_824180_2 {
    void sub_001da50();
    void* m0;
};
struct C_824180 {
    void f_824180();
    char _0[0x20];
    C_824180_2 m20;
    char _28[0x2a8];
    Owner* m2d0;
    char _2d8[0x8];
    Owner* m2e0;
    char _2e8[0x8];
    C_824180_3 m2f0;
    char _2f1[0x1f];
    C_824180_1* m310;
    char _318[0x18];
    C_824180_4 m330;
};
struct C_824180_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bbbce8;
void C_824180::f_824180() {
    m20.m0 = &data_1bbbce8;
    void* x21_1 = &m2f0;
    m330.sub_00b9bb0();
    C_824180_1* x0_2p = m310;
    if ((void*)x21_1 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    Owner* x21_2 = m2e0;
    if (x21_2) {
        x21_2->__release_shared();
    }
    Owner* x20_2 = m2d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m20.sub_001da50();
}
}

namespace at_824290 {
struct C_824290_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_824290_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e1caa;
extern char data_1b50ee0;
void f_824290(unsigned long x0) {
    C_824290_0* x0_2;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 <= 15) {
        x0_2 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16e1caa);
        cw.on = false;
        x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
}
}

namespace at_825100 {
struct C_825100_0;
struct C_825100_1;
struct C_825100_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_825100_1 {
    C_825100_0* m0;
};
extern C_825100_1 data_1cb24e8;
void f_825100() {
    C_825100_0* x19_1 = data_1cb24e8.m0;
    data_1cb24e8.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_825270 {
struct C_825270_0;
struct C_825270_1;
struct C_825270_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_825270_1 {
    C_825270_0* m0;
};
extern C_825270_1 data_1cb24f0;
void f_825270() {
    C_825270_0* x19_1 = data_1cb24f0.m0;
    data_1cb24f0.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_825490 {
struct C_825490 {
    unsigned long sub_0fa6440(void*, unsigned);
    unsigned long f_825490(void* x1);
    char _0[0x68];
    Owner* m68;
};
unsigned long C_825490::f_825490(void* x1) {
    unsigned long x0_1 = sub_0fa6440(x1, 24);
    if (x0_1 != 0) {
        Owner* x19_2 = m68;
        if (x19_2) {
            x19_2->__add_shared();
            x19_2->__add_shared();
            x19_2->__release_shared();
            x19_2->__release_shared();
        }
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_825670 {
struct C_825670_0;
struct C_825670_1;
struct C_825670_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_825670_1 {
    C_825670_0* m0;
};
extern C_825670_1 data_1cb24f8;
void f_825670() {
    C_825670_0* x19_1 = data_1cb24f8.m0;
    data_1cb24f8.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_8258b0 {
struct C_8258b0;
struct C_8258b0_1;
struct C_8258b0_2;
struct C_8258b0 {
    void f_8258b0(C_8258b0_2* x1, void* x2);
    void* m0;
    C_8258b0_1* m8;
    void* m10;
};
struct C_8258b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_8258b0_2 {
    void* sub_0fa6440(void*, unsigned);
    char _0[0x60];
    void* m60;
    C_8258b0_1* m68;
};
void C_8258b0::f_8258b0(C_8258b0_2* x1, void* x2) {
    void* x0_2 = x1->sub_0fa6440(x2, 80);
    if (x0_2) {
        void* x9_1 = x1->m60;
        C_8258b0_1* x20_2 = x1->m68;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
            m0 = x9_1;
            m8 = x20_2;
            ((Owner*)x20_2)->__add_shared();
            m10 = x0_2;
            if (__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            return;
        }
        m0 = x9_1;
        m8 = nullptr;
        m10 = x0_2;
        return;
    }
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
}
}

namespace at_8260a0 {
struct C_8260a0;
struct C_8260a0_7;
struct C_8260a0_1;
struct C_8260a0_2;
struct C_8260a0_3;
struct C_8260a0_4;
struct C_8260a0_5;
struct C_8260a0_6;
struct C_8260a0 {
    void f_8260a0(void* x1);
    C_8260a0_3* m0;
    C_8260a0_1* m8;
};
struct C_8260a0_7 {
};
struct C_8260a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    C_8260a0_7 m8;
};
struct C_8260a0_2 {
    char _0[0x48];
    C_8260a0_3* m48;
    Owner* m50;
};
struct C_8260a0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool v13(void*);
};
struct C_8260a0_4 {
    void sub_003ee40(void*);
    C_8260a0_2* m0;
    Owner* m8;
};
struct C_8260a0_5 {
    unsigned char m0;
};
struct C_8260a0_6 {
    void* m0;
};
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b513c8;
extern C_8260a0_5 data_1cab3e0;
extern __attribute__((aligned(8))) C_8260a0_6 data_1cab3e8;
void C_8260a0::f_8260a0(void* x1) {
    Owner* x0_2;
    C_8260a0_1* x0_3;
    bool x0_5;
    C_8260a0_1* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    C_8260a0_2* x21_1;
    C_8260a0_3* x21_2;
    void* x8_6;
    C_8260a0_4 fr0;
    if (x1) {
        fr0.sub_003ee40(x1);
        x21_1 = fr0.m0;
        if (x21_1) {
            x0_2 = x21_1->m50;
            if (x0_2) {
                x0_3 = (C_8260a0_1*)x0_2->lock();
                x19_1 = x0_3;
                if (x0_3) {
                    x21_2 = x21_1->m48;
                } else {
                    x21_2 = nullptr;
                }
            } else {
                x19_1 = nullptr;
                x21_2 = nullptr;
            }
            if (!((unsigned long)__atomic_load_n(&data_1cab3e0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3e0) != 0) {
                data_1cab3e8.m0 = &data_1b513c8;
                __cxa_guard_release(&data_1cab3e0);
            }
            if (x21_2) {
                {
                auto c4_ = [&]() INLINE {
                    if (x19_1) {
                        ((Owner*)x19_1)->__release_shared();
                    }
                    Owner* x19_4e = fr0.m8;
                    if (x19_4e) {
                        x19_4e->__release_shared();
                    }
                };
                Guard<decltype(c4_)> c4{c4_, true};
                x0_5 = x21_2->v13(&data_1cab3e8);
                c4.on = false;
                }
                if (x0_5) {
                    m0 = x21_2;
                    m8 = x19_1;
                    if (x19_1) {
                        x8_6 = &x19_1->m8;
                        __atomic_fetch_add((unsigned long*)x8_6, 1, __ATOMIC_RELAXED);
L8261a4:;
                        if (!__atomic_fetch_sub((unsigned long*)x8_6, 1, __ATOMIC_ACQ_REL)) {
                            x19_1->v2();
                            ((Owner*)x19_1)->__release_weak();
                        }
                    }
                } else {
L826198:;
                    m0 = nullptr;
                    m8 = nullptr;
                    if (x19_1) {
                        x8_6 = &x19_1->m8;
                        goto L8261a4;
                    }
                }
            } else {
                goto L826198;
            }
            x19_3 = fr0.m8;
            if (x19_3) {
                x19_3->__release_shared();
            }
        } else {
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
L826154:;
            m0 = nullptr;
            m8 = nullptr;
        }
    } else {
        goto L826154;
    }
}
}

namespace at_828500 {
struct C_828500;
struct C_828500_1;
struct C_828500_2;
struct C_828500 {
    unsigned long f_828500(C_828500_2* x1);
    char _0[0x8];
    C_828500_1* m8;
};
struct C_828500_1 {
    unsigned m0;
};
struct C_828500_2 {
    char _0[0x8];
    Owner* m8;
};
unsigned long C_828500::f_828500(C_828500_2* x1) {
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_shared();
        C_828500_1* x9_3 = m8;
        x9_3->m0 = x9_3->m0 + 1;
        x19_1->__release_shared();
    } else {
        C_828500_1* x8_2 = m8;
        x8_2->m0 = x8_2->m0 + 1;
    }
    return 1;
}
}

namespace at_829bb0 {
struct C_829bb0;
struct C_829bb0_1;
struct C_829bb0_2;
struct C_829bb0 {
    unsigned f_829bb0(C_829bb0_1* x1, C_829bb0_2* x2);
    char _0[0x8];
    unsigned m8;
};
struct C_829bb0_1 {
    unsigned m0;
    unsigned m4;
    char _8[0x4];
    unsigned mc;
};
struct C_829bb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual Pair v23(void*, void*);
};
unsigned C_829bb0::f_829bb0(C_829bb0_1* x1, C_829bb0_2* x2) {
    Pair pr1;
    unsigned long x0_2;
    unsigned x0_3;
    unsigned x8_6;
    unsigned x8_7;
    pr1 = x2->v23(x1, x2);
    x0_2 = pairA(pr1);
    if ((x1->mc & 2147483647) == 1 || (pairB(pr1) & 0x7fffffff00000000ul) == 0x100000000ul) {
        goto L829c38;
    }
n2:;
    x8_6 = x1->m0;
    if ((1 << x8_6 & (unsigned)x0_2 >> 5) == 0 || (1 << (unsigned)x0_2 & x8_6 >> 5) == 0) {
        goto L829c38;
    }
n4:;
    x8_7 = x1->m4;
    if (x8_7 != 0 && x8_7 == (unsigned)(x0_2 >> 32)) {
        goto L829c38;
    }
L829c28:;
    x0_3 = m8;
L829c2c:;
    return x0_3;
L829c38:;
    x0_3 = 0;
    goto L829c2c;
}
}

namespace at_829df0 {
struct C_829df0;
struct C_829df0_1;
struct C_829df0_2;
struct C_829df0 {
    void f_829df0(unsigned p1);
    C_829df0_2* m0;
};
struct C_829df0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_829df0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(void*);
};
unsigned sub_0829c60(unsigned);
void C_829df0::f_829df0(unsigned p1) {
    C_829df0_1 fr0;
    if (m0) {
        unsigned x0_2 = sub_0829c60(p1);
        C_829df0_2* x8_2 = m0;
        fr0.m0 = x0_2;
        fr0.m4 = 0;
        fr0.m8 = 0;
        fr0.mc = 0;
        x8_2->v18(&fr0);
    }
}
}

namespace at_82a290 {
struct C_82a290;
struct C_82a290_1;
struct C_82a290_2;
struct C_82a290_3;
struct C_82a290_4;
struct C_82a290 {
    void f_82a290();
    C_82a290_2* m0;
    C_82a290_1* m8;
    void* m10;
};
struct C_82a290_1 {
    C_82a290_4* m0;
    C_82a290_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_82a290_2 {
    char _0[0x8];
    C_82a290_3* m8;
};
struct C_82a290_3 {
    C_82a290_4* m0;
};
struct C_82a290_4 {
    char _0[0x8];
    C_82a290_3* m8;
};
void C_82a290::f_82a290() {
    C_82a290_1* x22_1;
    if (m10) {
        C_82a290_2* x8_2 = m0;
        C_82a290_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                x22_1 = x20_1->m8;
                Owner* x21_1 = x20_1->m18;
                if (x21_1) {
                    x21_1->__release_shared();
                }
                ::operator delete(x20_1);
                x20_1 = x22_1;
            } while ((void*)x22_1 != (void*)this);
        }
    }
}
}

namespace at_82ae90 {
struct C_82ae90_3;
struct C_82ae90_0;
struct C_82ae90_1;
struct C_82ae90_2;
struct C_82ae90_3 {
};
struct C_82ae90_0 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    unsigned long m58;
    C_82ae90_3 m60;
    char _61[0x1f];
    unsigned char m80;
};
struct C_82ae90_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_82ae90_2 {
    void* m0;
    Owner* m8;
};
void sub_00b0b60(void*) noexcept;
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
void f_82ae90(C_82ae90_0* x0, C_82ae90_1* x1, C_82ae90_2* x2) {
    void* x8_1;
    void* x8_3;
    Owner* x8_6;
    x0->m8 = nullptr;
    x0->m10 = nullptr;
    x8_1 = x1->m8;
    x0->m0 = x8_1;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_1 - 48)) = x1->m10;
    x8_3 = x1->m0;
    x0->m0 = x8_3;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_3 - 48)) = x1->m18;
    x0->m18 = x2->m0;
    x8_6 = x2->m8;
    x0->m20 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0->m28 = &data_1b59608;
    x0->m30 = &data_1b59698;
    x0->m38 = &x0->m28;
    x0->m48 = nullptr;
    x0->m50 = nullptr;
    x0->m40 = &x0->m48;
    x0->m58 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        sub_00b0b60(x0->m48);
        x0->m30 = &data_1b59698;
        x0->m28 = &data_1b59650;
        x0->m38 = nullptr;
        Owner* x21_3e = x0->m20;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
        Owner* x0_6e = x0->m10;
        if (x0_6e) {
            x0_6e->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&x0->m60);
    cw.on = false;
    x0->m28 = &data_1b596b0;
    x0->m80 = 0;
}
}

namespace at_82afc0 {
struct C_82afc0;
struct C_82afc0_1;
struct C_82afc0 {
    void f_82afc0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_82afc0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_82afc0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2620;
void C_82afc0::f_82afc0() {
    m0 = &data_1bc2620;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_82b070 {
struct C_82b070;
struct C_82b070_1;
struct C_82b070 {
    void f_82b070();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_82b070_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_82b070_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2620;
void C_82b070::f_82b070() {
    m0 = &data_1bc2620;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_82ba10 {
struct C_82ba10_0 {
    C_82ba10_0() {}
    C_82ba10_0(const C_82ba10_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16daef1;
C_82ba10_0 f_82ba10() {
    C_82ba10_0 result;
    result.m0 = &data_16daef1;
    result.m8 = 6;
    return result;
}
}

namespace at_82c3b0 {
struct C_82c3b0_0;
struct C_82c3b0_1;
struct C_82c3b0_2;
struct C_82c3b0_0 {
    void sub_0914070();
    void* m0;
    unsigned long m8;
};
struct C_82c3b0_1 {
    void sub_0913510();
};
struct C_82c3b0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0913890();
extern char data_16ddfd7;
extern char data_1b50000;
extern C_82c3b0_1 data_1cb26d8;
extern C_82c3b0_2 data_1cb2778;
void f_82c3b0() {
    C_82c3b0_0 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cb2778.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2778) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2778);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1cb26d8.sub_0913510();
        c5.on = false;
        }
        sub_00001c0((void*)sub_0913890, &data_1cb26d8, &data_1b50000);
        __cxa_guard_release(&data_1cb2778);
    }
    fr0.m0 = &data_16ddfd7;
    fr0.m8 = 36;
    fr0.sub_0914070();
}
}

namespace at_82d830 {
struct C_82d830;
struct C_82d830_1;
struct C_82d830 {
    void f_82d830();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_82d830_1* m20;
};
struct C_82d830_1 {
    void sub_082d7d0();
};
extern char data_1bc25d8;
void C_82d830::f_82d830() {
    m0 = &data_1bc25d8;
    m20->sub_082d7d0();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_82d880 {
struct C_82d880;
struct C_82d880_1;
struct C_82d880 {
    void f_82d880();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_82d880_1* m20;
};
struct C_82d880_1 {
    void sub_082d7d0();
};
extern char data_1bc25d8;
void C_82d880::f_82d880() {
    m0 = &data_1bc25d8;
    m20->sub_082d7d0();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_82dd00 {
struct C_82dd00;
struct C_82dd00_1;
struct C_82dd00_2;
struct C_82dd00_3;
struct C_82dd00_4;
struct C_82dd00_5;
struct C_82dd00_6;
struct C_82dd00 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    void f_82dd00();
};
struct C_82dd00_1 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_82dd00_2 {
    unsigned char m0;
};
struct C_82dd00_3 {
    void sub_0913510();
};
struct C_82dd00_4 {
    unsigned char m0;
};
struct C_82dd00_5 {
    unsigned char m0;
};
struct C_82dd00_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0913890();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_82dd00_1 data_1c971c0;
extern C_82dd00_2 data_1cab1d8;
extern C_82dd00_3 data_1cb26d8;
extern C_82dd00_4 data_1cb2770;
extern C_82dd00_5 data_1cb2772;
extern C_82dd00_6 data_1cb2778;
void C_82dd00::f_82dd00() {
    if (!((unsigned long)__atomic_load_n(&data_1cb2778.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2778) != 0) {
        {
        auto c22_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2778);
        };
        Guard<decltype(c22_)> c22{c22_, true};
        data_1cb26d8.sub_0913510();
        c22.on = false;
        }
        sub_00001c0((void*)sub_0913890, &data_1cb26d8, &data_1b50000);
        __cxa_guard_release(&data_1cb2778);
    }
    if (data_1cb2770.m0 != 3) {
        data_1cb2772.m0 = 0;
    }
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c23_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c23_)> c23{c23_, true};
        data_1c971c0.sub_0ecc6e0();
        c23.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(30);
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c24_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c24_)> c24{c24_, true};
        data_1c971c0.sub_0ecc6e0();
        c24.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(35);
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c25_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c25_)> c25{c25_, true};
        data_1c971c0.sub_0ecc6e0();
        c25.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(43);
    v10();
}
}

namespace at_82def0 {
struct C_82def0;
struct C_82def0_1;
struct C_82def0 {
    void f_82def0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_82def0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_82def0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc27d0;
void C_82def0::f_82def0() {
    m0 = &data_1bc27d0;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_82dfa0 {
struct C_82dfa0;
struct C_82dfa0_1;
struct C_82dfa0 {
    void f_82dfa0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_82dfa0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_82dfa0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc27d0;
void C_82dfa0::f_82dfa0() {
    m0 = &data_1bc27d0;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_82e950 {
struct C_82e950_0 {
    C_82e950_0() {}
    C_82e950_0(const C_82e950_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c7cbb;
C_82e950_0 f_82e950() {
    C_82e950_0 result;
    result.m0 = &data_16c7cbb;
    result.m8 = 12;
    return result;
}
}

namespace at_82e970 {
struct C_82e970;
struct C_82e970_1;
struct C_82e970_2;
struct C_82e970_3;
struct C_82e970_4;
struct C_82e970_5;
struct C_82e970 {
    void f_82e970();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x69];
    unsigned char m81;
};
struct C_82e970_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_82e970_2 {
    void sub_082ed80(void*, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_82e970_3 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    C_82e970_1* m8;
};
struct C_82e970_4 {
    void sub_0ecc6e0();
};
struct C_82e970_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_82e970_4 data_1c971c0;
extern C_82e970_5 data_1cab1d8;
void C_82e970::f_82e970() {
    Owner* x19_1;
    void* x1_1;
    C_82e970_1* x21_1;
    void* x2_1;
    C_82e970_2 fr10;
    C_82e970_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_082ed80(x1_1, x2_1);
    x19_1 = fr10.m8;
    if (!x19_1) {
        goto L82e9c8;
    }
n1:;
    x19_1->__add_weak();
    x19_1->__release_shared();
L82e9c8:;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L82e9d8:;
    {
    auto c11_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr0.sub_0ed9c00(&data_1c971c0, 12);
    c11.on = false;
    }
    x21_1 = fr0.m8;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L82ea30;
    }
L82ea0c:;
    m81 = 0;
    if (!x19_1) {
        goto L82ea1c;
    }
L82ea14:;
    x19_1->__release_weak();
L82ea1c:;
    return;
L82ea30:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    m81 = 0;
    if (x19_1) {
        goto L82ea14;
    }
    goto L82ea1c;
n8:;
    {
    auto c12_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(c12_)> c12{c12_, true};
    data_1c971c0.sub_0ecc6e0();
    c12.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L82e9d8;
}
}

namespace at_82eee0 {
struct Own;
struct C_82eee0;
struct C_82eee0_1;
struct C_82eee0_2;
struct C_82eee0_4;
struct C_82eee0_3;
struct C_82eee0 {
    void sub_082f140(unsigned);
    void sub_08529b0();
    void f_82eee0();
    char _0[0x3f8];
    unsigned char m3f8;
};
struct C_82eee0_1 {
    char _0[0x4b8];
    C_82eee0_2* m4b8;
    Owner* m4c0;
};
struct C_82eee0_2 {
    char _0[0x80];
    C_82eee0_3* m80;
};
struct C_82eee0_4 {
    V4 m0;
};
struct C_82eee0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_82eee0_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_82eee0_4 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_82eee0::f_82eee0() {
    V4 q1_1;
    float s0_1;
    C_82eee0_1* x20_1;
    Owner* x20_2;
    C_82eee0_2* x21_2;
    C_82eee0_3* x21_3;
    bool x22_1;
    C_82eee0_4* x8_6;
    sub_08529b0();
    if (m3f8 == 1) {
        x20_1 = (C_82eee0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x21_2 = x20_1->m4b8;
        x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
        }
        x22_1 = isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2));
        if (x22_1) {
            x21_3 = x21_2->m80;
            if (x21_3) {
                if (x21_3->me0 != 0) {
                    [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
                }
                x8_6 = &x21_3->mb0;
            } else {
                x8_6 = &data_1cc6e10;
            }
            q1_1 = x8_6->m0;
            s0_1 = vGet(q1_1, 2);
            if (s0_1 >= 108.0f) {
                auto cw_ = [&]() INLINE {
                    if (x20_2) {
                        x20_2->__release_shared();
                    }
                };
                Guard<decltype(cw_)> cw{cw_, false};
                if (vGet(q1_1, 0) < 15.75f) {
                    cw.on = true;
                    sub_082f140(3);
                    cw.on = false;
                } else {
                    if (!(vGet(q1_1, 0) >= 1499.25f)) {
                        if (s0_1 < 120.75f) {
                            cw.on = true;
                            sub_082f140(2);
                            cw.on = false;
                        }
                    } else {
                        cw.on = true;
                        sub_082f140(1);
                        cw.on = false;
                    }
                }
            }
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
}
}

namespace at_82f690 {
struct C_82f690;
struct C_82f690_1;
struct C_82f690_2;
struct C_82f690 {
    void f_82f690(C_82f690_2* x1, Owner* x2);
    C_82f690_2* m0;
    Owner* m8;
};
struct C_82f690_1 {
    void* m0;
};
struct C_82f690_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
};
void sub_07eadf0();
C_82f690_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
extern char data_1cb2298;
void C_82f690::f_82f690(C_82f690_2* x1, Owner* x2) {
    Owner* x0_2;
    unsigned x0_4;
    C_82f690_1* x0_8;
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x2) {
        goto L82f74c;
    }
n1:;
    x0_2 = x2->lock();
    if (!x0_2) {
        goto L82f74c;
    }
n2:;
    sub_07eadf0();
    if (!x1) {
        goto L82f6fc;
    }
n3:;
    cw.on = true;
    x0_4 = x1->v5(&data_1cb2298);
    cw.on = false;
    if (!(x0_4 >> 0 & 1)) {
        goto L82f6fc;
    }
n4:;
    m0 = x1;
    m8 = x0_2;
    x0_2->__add_shared();
    goto L82f704;
L82f6fc:;
    m0 = nullptr;
    m8 = nullptr;
L82f704:;
    x0_2->__release_shared();
    return;
L82f74c:;
    x0_8 = lib___cxa_allocate_exception(8);
    x0_8->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    lib___cxa_throw((unsigned)(unsigned long)x0_8, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
}
}

namespace at_82f910 {
struct C_82f910;
struct C_82f910_1;
struct C_82f910_2;
struct C_82f910_3;
struct C_82f910 {
    void f_82f910();
    C_82f910_2* m0;
    C_82f910_1* m8;
};
struct C_82f910_1 {
    void sub_07eae40();
};
struct C_82f910_2 {
    char _0[0x208];
    C_82f910_3* m208;
};
struct C_82f910_3 {
    char _0[0x2e8];
    unsigned char m2e8;
};
LOCAL void C_82f910::f_82f910() {
    C_82f910_1* x0_1 = m8;
    if (x0_1) {
        x0_1 = (C_82f910_1*)((Owner*)x0_1)->lock();
        if (x0_1) {
            C_82f910_2* x8_1 = m0;
            if (x8_1) {
                x8_1->m208->m2e8 = 1;
            }
        }
    }
    x0_1->sub_07eae40();
}
}

namespace at_82f960 {
struct C_82f960_0 {
    C_82f960_0() {}
    C_82f960_0(const C_82f960_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16da84d;
C_82f960_0 f_82f960() {
    C_82f960_0 result;
    result.m0 = &data_16da84d;
    result.m8 = 7;
    return result;
}
}

}
// family 0x0821470 _ZN3per9at_8214708C_8214708f_821470Ev
// family 0x0821520 _ZN3per9at_8215208C_8215208f_821520Ev
// family 0x0821580 _ZN3per9at_8215808C_8215808f_821580Ev
// family 0x0821950 _ZN3per9at_8219508C_8219508f_821950Ev
// family 0x08219b0 _ZN3per9at_8219b08f_8219b0EPNS0_10C_8219b0_1E
// family 0x0821a20 _ZN3per9at_821a208f_821a20EPNS0_10C_821a20_1E
// family 0x0821a80 _ZN3per9at_821a808f_821a80EPNS0_10C_821a80_1E
// family 0x0821b00 _ZN3per9at_821b008C_821b008f_821b00Ev
// family 0x0821b80 _ZN3per9at_821b808C_821b808f_821b80Ev
// family 0x0822550 _ZN3per9at_8225508C_8225508f_822550Ev
// family 0x0822630 _ZN3per9at_8226308C_8226308f_822630Ev
// family 0x0822740 _ZN3per9at_8227408f_822740EPNS0_10C_822740_1E
// family 0x0822830 _ZN3per9at_8228308f_822830EPNS0_10C_822830_1E
// family 0x0822920 _ZN3per9at_8229208f_822920EPNS0_10C_822920_0E
// family 0x0822940 _ZN3per9at_8229408C_8229408f_822940Ev
// family 0x0822a30 _ZN3per9at_822a308C_822a308f_822a30Ev
// family 0x0822b30 _ZN3per9at_822b308C_822b308f_822b30Ev
// family 0x08231d0 _ZN3per9at_8231d08f_8231d0EPNS0_10C_8231d0_1EPNS0_10C_8231d0_2E
// family 0x0823d60 _ZN3per9at_823d608C_823d608f_823d60EPvPNS0_10C_823d60_2EPNS0_10C_823d60_3E
// family 0x0824180 _ZN3per9at_8241808C_8241808f_824180Ev
// family 0x0824290 _ZN3per9at_8242908f_824290Em
// family 0x0825100 _ZN3per9at_8251008f_825100Ev
// family 0x0825270 _ZN3per9at_8252708f_825270Ev
// family 0x0825490 _ZN3per9at_8254908C_8254908f_825490EPv
// family 0x0825670 _ZN3per9at_8256708f_825670Ev
// family 0x08258b0 _ZN3per9at_8258b08C_8258b08f_8258b0EPNS0_10C_8258b0_2EPv
// family 0x08260a0 _ZN3per9at_8260a08C_8260a08f_8260a0EPv
// family 0x0828500 _ZN3per9at_8285008C_8285008f_828500EPNS0_10C_828500_2E
// family 0x0829bb0 _ZN3per9at_829bb08C_829bb08f_829bb0EPNS0_10C_829bb0_1EPNS0_10C_829bb0_2E
// family 0x0829df0 _ZN3per9at_829df08C_829df08f_829df0Ej
// family 0x082a290 _ZN3per9at_82a2908C_82a2908f_82a290Ev
// family 0x082ae90 _ZN3per9at_82ae908f_82ae90EPNS0_10C_82ae90_0EPNS0_10C_82ae90_1EPNS0_10C_82ae90_2E
// family 0x082afc0 _ZN3per9at_82afc08C_82afc08f_82afc0Ev
// family 0x082b070 _ZN3per9at_82b0708C_82b0708f_82b070Ev
// family 0x082ba10 _ZN3per9at_82ba108f_82ba10Ev
// family 0x082c3b0 _ZN3per9at_82c3b08f_82c3b0Ev
// family 0x082d830 _ZN3per9at_82d8308C_82d8308f_82d830Ev
// family 0x082d880 _ZN3per9at_82d8808C_82d8808f_82d880Ev
// family 0x082dd00 _ZN3per9at_82dd008C_82dd008f_82dd00Ev
// family 0x082def0 _ZN3per9at_82def08C_82def08f_82def0Ev
// family 0x082dfa0 _ZN3per9at_82dfa08C_82dfa08f_82dfa0Ev
// family 0x082e950 _ZN3per9at_82e9508f_82e950Ev
// family 0x082e970 _ZN3per9at_82e9708C_82e9708f_82e970Ev
// family 0x082eee0 _ZN3per9at_82eee08C_82eee08f_82eee0Ev
// family 0x082f690 _ZN3per9at_82f6908C_82f6908f_82f690EPNS0_10C_82f690_2EPNSt3__119__shared_weak_countE
// family 0x082f910 _ZN3per9at_82f9108C_82f9108f_82f910Ev
// family 0x082f960 _ZN3per9at_82f9608f_82f960Ev
