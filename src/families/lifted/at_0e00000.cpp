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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_e000b0 {
struct C_e000b0;
struct C_e000b0_2;
struct C_e000b0_1;
struct C_e000b0 {
    void f_e000b0(void* x1);
    void* m0;
    C_e000b0_1* m8;
};
struct C_e000b0_2 {
    void sub_0e001b0(void*);
    void* m0;
};
struct C_e000b0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e000b0_2 m18;
    char _20[0x20];
    void* m40;
    void* m48;
    void* m50;
};
extern char data_1c21300;
extern char data_1c21380;
extern char data_1c21638;
void C_e000b0::f_e000b0(void* x1) {
    C_e000b0_1* x0_2 = (C_e000b0_1*)::operator new(88);
    x0_2->m0 = &data_1c21300;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m40 = &data_1c21380;
    x0_2->m18.m0 = ((char*)&data_1c21380 + 80);
    x0_2->m48 = ((char*)&data_1c21380 + 168);
    x0_2->m50 = ((char*)&data_1c21380 + 240);
    x0_2->m18.sub_0e001b0(x1);
    m0 = &x0_2->m18;
    m8 = x0_2;
    x0_2->m18.m0 = &data_1c21638;
    x0_2->m40 = ((char*)&data_1c21638 + 144);
    x0_2->m48 = ((char*)&data_1c21638 + 240);
    x0_2->m50 = ((char*)&data_1c21638 + 312);
}
}

namespace at_e00200 {
struct C_e00200 {
    void sub_0e00340(void*);
    void f_e00200();
};
extern char data_1c21498;
void C_e00200::f_e00200() {
    sub_0e00340(&data_1c21498);
}
}

namespace at_e00210 {
struct C_e00210 {
    void sub_0e00340(void*);
    void f_e00210();
};
extern char data_1c21498;
void C_e00210::f_e00210() {
    sub_0e00340(&data_1c21498);
    ::operator delete(this);
}
}

namespace at_e002a0 {
struct C_e002a0_0 {
    void* m0;
};
void sub_0e00340(unsigned long, void*);
extern char data_1c21498;
void f_e002a0(C_e002a0_0* x0) {
    sub_0e00340((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c21498);
}
}

namespace at_e002c0 {
struct C_e002c0_0 {
    void* m0;
};
void sub_0e00340(unsigned long, void*);
extern char data_1c21498;
void f_e002c0(C_e002c0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0e00340(x19_1, &data_1c21498);
    ::operator delete((void*)x19_1);
}
}

namespace at_e00470 {
struct C_e00470 {
    void sub_0e00340(void*);
    void f_e00470();
};
extern char data_1c21dd0;
void C_e00470::f_e00470() {
    sub_0e00340(&data_1c21dd0);
}
}

namespace at_e00480 {
struct C_e00480 {
    void sub_0e00340(void*);
    void f_e00480();
};
extern char data_1c21dd0;
void C_e00480::f_e00480() {
    sub_0e00340(&data_1c21dd0);
    ::operator delete(this);
}
}

namespace at_e004b0 {
struct C_e004b0_0 {
    void* m0;
};
void sub_0e00340(unsigned long, void*);
extern char data_1c21dd0;
void f_e004b0(C_e004b0_0* x0) {
    sub_0e00340((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c21dd0);
}
}

namespace at_e004d0 {
struct C_e004d0_0 {
    void* m0;
};
void sub_0e00340(unsigned long, void*);
extern char data_1c21dd0;
void f_e004d0(C_e004d0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0e00340(x19_1, &data_1c21dd0);
    ::operator delete((void*)x19_1);
}
}

namespace at_e00550 {
struct C_e00550_1;
struct C_e00550;
struct C_e00550_1 {
    void sub_0e00340(void*);
};
struct C_e00550 {
    void f_e00550();
    void* m0;
    char _8[0x10];
    C_e00550_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c21300;
extern char data_1c21498;
void C_e00550::f_e00550() {
    m0 = &data_1c21300;
    m18.sub_0e00340(&data_1c21498);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e00590 {
struct C_e00590_1;
struct C_e00590;
struct C_e00590_1 {
    void sub_0e00340(void*);
};
struct C_e00590 {
    void f_e00590();
    void* m0;
    char _8[0x10];
    C_e00590_1 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c21300;
extern char data_1c21498;
void C_e00590::f_e00590() {
    m0 = &data_1c21300;
    m18.sub_0e00340(&data_1c21498);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_e01010 {
struct C_e01010;
struct C_e01010_1;
struct C_e01010 {
    unsigned long f_e01010();
    char _0[0x8];
    C_e01010_1* m8;
};
struct C_e01010_1 {
    unsigned char m0;
};
unsigned long C_e01010::f_e01010() {
    return (unsigned long)m8->m0;
}
}

namespace at_e013f0 {
struct C_e013f0;
struct C_e013f0_4;
struct C_e013f0_1;
struct C_e013f0_2;
struct C_e013f0_3;
struct C_e013f0_5;
struct C_e013f0 {
    void f_e013f0();
    C_e013f0_1* m0;
    void* m8;
    char _10[0x8];
    C_e013f0_3* m18;
    char _20[0x8];
    signed char m28;
    char _29[0x3];
    unsigned m2c;
};
struct C_e013f0_4 {
    bool sub_0dfadc0(void*, void*);
};
struct C_e013f0_1 {
    char _0[0x20];
    C_e013f0_4 m20;
    char _21[0x6627];
    C_e013f0_5* m6648;
    char _6650[0x60];
    unsigned m66b0;
};
struct C_e013f0_2 {
    char _0[0x8];
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_e013f0_3 {
    unsigned char m0;
};
struct C_e013f0_5 {
    bool sub_0dfadc0(void*, void*);
};
void lib_placedv_4(void*, void*) __asm__("placedv:4");
void C_e013f0::f_e013f0() {
    bool x0_3;
    bool x0_5;
    Owner* x19_2;
    Owner* x20_1;
    C_e013f0_1* x21_1;
    void* x22_1;
    unsigned x8_9;
    C_e013f0_2 fr0;
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    x21_1 = m0;
    put<4>(&fr0, m8);
    Guard<decltype(cw_)> cw{cw_, false};
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_shared();
        x22_1 = fr0.m10;
        x20_1->__add_shared();
        x20_1->__release_shared();
        x20_1->__release_shared();
        if (x22_1) {
Le0147c:;
            x8_9 = m2c;
            if (x8_9 != 1) {
                if (x8_9 == 0) {
                    cw.on = true;
                    x0_3 = x21_1->m20.sub_0dfadc0(fr0.m10, fr0.m18);
                    cw.on = false;
                    if (x0_3) {
Le014bc:;
                        m18->m0 = 3;
                    }
                }
            } else {
                cw.on = true;
                x0_5 = x21_1->m6648->sub_0dfadc0(fr0.m10, fr0.m18);
                cw.on = false;
                if (x0_5) {
                    x21_1->m66b0 = (unsigned)m28;
                    goto Le014bc;
                }
            }
        }
    } else {
        if (fr0.m10) {
            goto Le0147c;
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e01df0 {
struct C_e01df0;
struct C_e01df0_1;
struct C_e01df0_2;
struct C_e01df0 {
    void f_e01df0(C_e01df0_2* x1);
    char _0[0x20];
    C_e01df0_1* m20;
};
struct C_e01df0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_e01df0_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c227c0;
void C_e01df0::f_e01df0(C_e01df0_2* x1) {
    m20 = nullptr;
    C_e01df0_1* x0_2 = (C_e01df0_1*)::operator new(40);
    x0_2->m0 = &data_1c227c0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_e01f30 {
struct C_e01f30;
struct C_e01f30_1;
struct C_e01f30 {
    void f_e01f30(C_e01f30_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_e01f30_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c227c0;
void C_e01f30::f_e01f30(C_e01f30_1* x1) {
    x1->m0 = &data_1c227c0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_e020e0 {
struct C_e020e0;
struct C_e020e0_1;
struct C_e020e0 {
    void f_e020e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_e020e0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x137];
    Owner* m178;
};
struct C_e020e0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c22820;
void C_e020e0::f_e020e0() {
    Owner* x20_1 = m178;
    m0 = &data_1c22820;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_e02240 {
struct C_e02240;
struct C_e02240_1;
struct C_e02240 {
    C_e02240_1 f_e02240();
    char _0[0x170];
    void* m170;
    Owner* m178;
    void* m180;
    void* m188;
};
struct C_e02240_1 {
    C_e02240_1() {}
    C_e02240_1(const C_e02240_1&);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
C_e02240_1 C_e02240::f_e02240() {
    C_e02240_1 result;
    result.m0 = m170;
    Owner* x9_2 = m178;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    result.m10 = m180;
    result.m18 = m188;
    return result;
}
}

namespace at_e02280 {
struct C_e02280;
struct C_e02280_1;
struct C_e02280 {
    void f_e02280();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_e02280_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x137];
    Owner* m190;
};
struct C_e02280_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c22740;
extern char data_1c22820;
void C_e02280::f_e02280() {
    m0 = &data_1c22740;
    m18 = &data_1c22820;
    Owner* x20_1 = m190;
    if (x20_1) {
        x20_1->__release_shared();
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

namespace at_e02330 {
struct C_e02330;
struct C_e02330_1;
struct C_e02330 {
    void f_e02330();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_e02330_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x137];
    Owner* m190;
};
struct C_e02330_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c22740;
extern char data_1c22820;
void C_e02330::f_e02330() {
    m0 = &data_1c22740;
    m18 = &data_1c22820;
    Owner* x20_1 = m190;
    if (x20_1) {
        x20_1->__release_shared();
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

namespace at_e02bf0 {
struct C_e02bf0;
struct C_e02bf0_1;
struct C_e02bf0 {
    unsigned f_e02bf0();
    char _0[0x8];
    C_e02bf0_1* m8;
};
struct C_e02bf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
unsigned C_e02bf0::f_e02bf0() {
    return ((m8->v4() & 1) == 0 ? 6 : 5);
}
}

namespace at_e02cb0 {
struct C_e02cb0;
struct C_e02cb0_1;
struct C_e02cb0_2;
struct C_e02cb0_3;
struct C_e02cb0 {
    C_e02cb0_1 f_e02cb0();
    char _0[0x8];
    void* m8;
    unsigned char m10;
};
struct C_e02cb0_1 {
    C_e02cb0_1() {}
    C_e02cb0_1(const C_e02cb0_1&);
    C_e02cb0_3* m0;
    void* m8;
};
struct C_e02cb0_2 {
    void sub_0e02d00(void*, unsigned);
    C_e02cb0_3* m0;
    void* m8;
};
struct C_e02cb0_3 {
    void* m0;
};
C_e02cb0_1 C_e02cb0::f_e02cb0() {
    C_e02cb0_1 result;
    C_e02cb0_2 fr0;
    fr0.sub_0e02d00(m8, m10);
    C_e02cb0_3* x8_1 = fr0.m0;
    if (x8_1) {
        x8_1 = (C_e02cb0_3*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 48));
    }
    void* x9_3 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_3;
    return result;
}
}

namespace at_e035d0 {
struct C_e035d0;
struct C_e035d0_1;
struct C_e035d0_2;
struct C_e035d0 {
    void f_e035d0(C_e035d0_2* x1);
    char _0[0x20];
    C_e035d0_1* m20;
};
struct C_e035d0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_e035d0_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c22930;
void C_e035d0::f_e035d0(C_e035d0_2* x1) {
    m20 = nullptr;
    C_e035d0_1* x0_2 = (C_e035d0_1*)::operator new(40);
    x0_2->m0 = &data_1c22930;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_e03690 {
struct C_e03690;
struct C_e03690_1;
struct C_e03690 {
    void f_e03690(C_e03690_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_e03690_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c22930;
void C_e03690::f_e03690(C_e03690_1* x1) {
    x1->m0 = &data_1c22930;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_e039c0 {
struct C_e039c0;
struct C_e039c0_1;
struct C_e039c0 {
    void f_e039c0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_e039c0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_e039c0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c229c8;
void C_e039c0::f_e039c0() {
    m0 = &data_1c229c8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_e040e0 {
struct C_e040e0;
struct C_e040e0_1;
struct C_e040e0_2;
struct C_e040e0 {
    void f_e040e0(C_e040e0_2* x1);
    char _0[0x20];
    C_e040e0_1* m20;
};
struct C_e040e0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_e040e0_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c22a48;
void C_e040e0::f_e040e0(C_e040e0_2* x1) {
    m20 = nullptr;
    C_e040e0_1* x0_2 = (C_e040e0_1*)::operator new(40);
    x0_2->m0 = &data_1c22a48;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_e041a0 {
struct C_e041a0;
struct C_e041a0_1;
struct C_e041a0 {
    void f_e041a0(C_e041a0_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_e041a0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c22a48;
void C_e041a0::f_e041a0(C_e041a0_1* x1) {
    x1->m0 = &data_1c22a48;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_e04b20 {
struct C_e04b20;
struct C_e04b20_1;
struct C_e04b20 {
    unsigned f_e04b20();
    char _0[0x8];
    C_e04b20_1* m8;
};
struct C_e04b20_1 {
    char _0[0x66b6];
    unsigned char m66b6;
};
unsigned C_e04b20::f_e04b20() {
    return (m8->m66b6 == 0 ? 4 : 3);
}
}

namespace at_e05ee0 {
struct C_e05ee0;
struct C_e05ee0_1;
struct C_e05ee0 {
    void f_e05ee0(C_e05ee0_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_e05ee0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c22be0;
void C_e05ee0::f_e05ee0(C_e05ee0_1* x1) {
    x1->m0 = &data_1c22be0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_e063b0 {
struct C_e063b0;
struct C_e063b0_2;
struct C_e063b0_1;
struct C_e063b0 {
    void f_e063b0();
    void* m0;
    C_e063b0_1* m8;
};
struct C_e063b0_2 {
    void sub_0e06e20();
};
struct C_e063b0_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e063b0_2 m20;
    char _21[0x7];
    void* m28;
    C_e063b0_1* m30;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c22cf0;
void C_e063b0::f_e063b0() {
    C_e063b0_1* x0_2;
    C_e063b0_1* x0_4;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e063b0_1*)::operator new(1312);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c22cf0;
    cw.on = true;
    x0_2->m20.sub_0e06e20();
    cw.on = false;
    x0_4 = x0_2->m30;
    m0 = &x0_2->m20;
    m8 = x0_2;
    if (x0_4) {
        goto Le06454;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
Le0642c:;
    ((Owner*)x0_2)->__release_shared();
Le06440:;
    return;
Le06454:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Le06440;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Le0642c;
}
}

namespace at_e06b30 {
struct C_e06b30;
struct C_e06b30_1;
struct C_e06b30_2;
struct C_e06b30 {
    void f_e06b30(C_e06b30_2* x1);
    char _0[0x20];
    C_e06b30_1* m20;
};
struct C_e06b30_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_e06b30_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1c22cb0;
void C_e06b30::f_e06b30(C_e06b30_2* x1) {
    m20 = nullptr;
    C_e06b30_1* x0_2 = (C_e06b30_1*)::operator new(40);
    x0_2->m0 = &data_1c22cb0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    m20 = x0_2;
}
}

namespace at_e06c70 {
struct C_e06c70;
struct C_e06c70_1;
struct C_e06c70 {
    void f_e06c70(C_e06c70_1* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    void* m18;
};
struct C_e06c70_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
extern char data_1c22cb0;
void C_e06c70::f_e06c70(C_e06c70_1* x1) {
    x1->m0 = &data_1c22cb0;
    x1->m8 = m8;
    x1->m10 = m10;
    x1->m18 = m18;
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_e070e0 {
struct C_e070e0 {
    unsigned long f_e070e0();
    char _0[0x48];
    unsigned m48;
};
unsigned long C_e070e0::f_e070e0() {
    return (unsigned long)(__atomic_load_n(&m48, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_e07100 {
struct C_e07100_5;
struct C_e07100_4;
struct C_e07100;
struct C_e07100_1;
struct C_e07100_2;
struct C_e07100_3;
struct C_e07100_5 {
};
struct C_e07100_4 {
};
struct C_e07100 {
    C_e07100_1 f_e07100();
    char _0[0x8];
    C_e07100_4 m8;
    char _9[0x77];
    C_e07100_5 m80;
};
struct C_e07100_1 {
    C_e07100_1() {}
    C_e07100_1(const C_e07100_1&);
    void* m0;
    C_e07100_3* m8;
    void* m10;
};
struct C_e07100_2 {
    void sub_0e071b0(void*);
    void* m0;
    C_e07100_3* m8;
};
struct C_e07100_3 {
    void sub_0e07220();
};
C_e07100_1 C_e07100::f_e07100() {
    C_e07100_1 result;
    C_e07100_2 fr0;
    fr0.sub_0e071b0(&m8);
    void* x9_1 = fr0.m0;
    C_e07100_3* x19_1 = fr0.m8;
    void* x8_1 = &m80;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    result.m0 = x9_1;
    result.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        result.m10 = x8_1;
        ((Owner*)x19_1)->__release_shared();
    } else {
        result.m10 = x8_1;
    }
    fr0.m8->sub_0e07220();
    return result;
}
}

namespace at_e07280 {
struct C_e07280;
struct C_e07280_1;
struct C_e07280 {
    void f_e07280();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    void* m20;
    void* m28;
    char _30[0x8];
    C_e07280_1* m38;
    char _40[0x10];
    std::__1::recursive_mutex m50;
};
struct C_e07280_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c22d48;
void C_e07280::f_e07280() {
    m0 = &data_1c22d48;
    m18 = &data_1b59608;
    m50.~recursive_mutex();
    m38->sub_00b0b60();
    Owner* x0_3 = m10;
    m18 = &data_1b59650;
    m20 = &data_1b59698;
    m28 = nullptr;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_e08190 {
struct C_e08190_0;
struct C_e08190_1;
struct C_e08190_2;
struct C_e08190_3;
struct C_e08190_7;
struct C_e08190_4;
struct C_e08190_5;
struct C_e08190_6;
struct C_e08190_8;
struct C_e08190_9;
struct C_e08190_0 {
    void* m0;
    void* m8;
};
struct C_e08190_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_e08190_2 {
    char _0[0xb0];
    C_e08190_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_e08190_3 {
    char _0[0x18];
};
struct C_e08190_7 {
};
struct C_e08190_4 {
    unsigned char m0;
    char _1[0x1];
    C_e08190_7 m2;
    char _3[0x9];
    unsigned mc;
    unsigned char m10;
    unsigned char m11;
    char _12[0xe];
    void* m20;
    void* m28;
};
struct C_e08190_5 {
    C_e08190_8* m0;
};
struct C_e08190_6 {
    C_e08190_9* m0;
};
struct C_e08190_8 {
    char _0[0x80];
    C_e08190_2* m80;
    char _88[0x28];
    unsigned mb0;
};
struct C_e08190_9 {
    char _0[0xc2];
    unsigned char mc2;
    unsigned char mc3;
};
[[noreturn]] void sub_0005350(void*);
void sub_0fb63e0(void*) noexcept;
void* lib__ZN2nn4diag6detail9AbortImplEPKcS3_S3_iPKNS_6ResultES3_z(void*, void*, void*, unsigned, void*, void*) noexcept __asm__("_ZN2nn4diag6detail9AbortImplEPKcS3_S3_iPKNS_6ResultES3_z");
unsigned lib__ZN2nn4time14ToCalendarTimeEPNS0_12CalendarTimeEPNS0_22CalendarAdditionalInfoERKNS0_9PosixTimeE(void*, void*, void*, unsigned) noexcept __asm__("_ZN2nn4time14ToCalendarTimeEPNS0_12CalendarTimeEPNS0_22CalendarAdditionalInfoERKNS0_9PosixTimeE");
extern char data_1703a6c;
extern C_e08190_0 data_1cc6e10;
void f_e08190(C_e08190_4* x0, unsigned p1, C_e08190_5* x2, C_e08190_6* x3, void* x4) {
    C_e08190_0* x8_5;
    C_e08190_3 fr8;
    C_e08190_1 fr0;
    unsigned x0_2 = lib__ZN2nn4time14ToCalendarTimeEPNS0_12CalendarTimeEPNS0_22CalendarAdditionalInfoERKNS0_9PosixTimeE(&x0->m2, &fr8, x4, (unsigned)(unsigned long)x3);
    fr0.m0 = x0_2;
    if (x0_2 == 0) {
        x0->m0 = p1;
        x0->mc = x2->m0->mb0;
        C_e08190_2* x21_2 = x2->m0->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                sub_0fb63e0(x21_2);
            }
            x8_5 = &x21_2->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        x0->m28 = x8_5->m8;
        x0->m20 = x8_5->m0;
        x0->m10 = x3->m0->mc2;
        x0->m11 = x3->m0->mc3;
        return;
    }
    sub_0005350(lib__ZN2nn4diag6detail9AbortImplEPKcS3_S3_iPKNS_6ResultES3_z(&data_1703a6c, &data_1703a6c, &data_1703a6c, 0, &fr0, &data_1703a6c));
}
}

namespace at_e086f0 {
struct C_e086f0;
struct C_e086f0_2;
struct C_e086f0_1;
struct C_e086f0_3;
struct C_e086f0_4;
struct C_e086f0 {
    void f_e086f0();
    char _0[0x168];
    C_e086f0_1* m168;
    C_e086f0_2* m170;
};
struct C_e086f0_2 {
    C_e086f0_3* m0;
};
struct C_e086f0_1 {
    C_e086f0_4* m0;
    C_e086f0_2 m8;
};
struct C_e086f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};
struct C_e086f0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};
void C_e086f0::f_e086f0() {
    C_e086f0_1* x19_1 = m168;
    C_e086f0_2* x20_1 = m170;
    if ((void*)x19_1 != (void*)x20_1) {
        C_e086f0_2* x19_2 = &x19_1->m8;
        x19_1->m0->v8();
        if (x19_2 != x20_1) {
            do {
                C_e086f0_3* x0_2 = x19_2->m0;
                x19_2 = x19_2 + 1;
                x0_2->v8();
            } while (x20_1 != x19_2);
        }
    }
}
}

namespace at_e093b0 {
struct C_e093b0_3;
struct C_e093b0;
struct C_e093b0_1;
struct C_e093b0_2;
struct C_e093b0_3 {
    void* sub_0e099b0(unsigned);
};
struct C_e093b0 {
    void* f_e093b0();
    char _0[0x10];
    C_e093b0_3 m10;
    char _11[0x464];
    unsigned char m475;
};
struct C_e093b0_1 {
    unsigned short m0;
    unsigned char m2;
    char _3[0x5];
    void* m8;
};
struct C_e093b0_2 {
    C_e093b0_1* m0;
};
extern __attribute__((aligned(8))) C_e093b0_2 data_1cc2c48;
void* C_e093b0::f_e093b0() {
    if (m475 == 0) {
        C_e093b0_1* x0_1 = data_1cc2c48.m0;
        if (!x0_1) {
            x0_1 = (C_e093b0_1*)::operator new(88);
            x0_1[5].m2 = 0;
            x0_1[5].m0 = 0;
            data_1cc2c48.m0 = x0_1;
            C_e093b0_1* ar0 = x0_1;
            C_e093b0_1* el0 = ar0 + 5;
            do {
                el0 = el0 - 1;
                *(void**)el0 = nullptr;
                el0->m8 = nullptr;
            } while (el0 != ar0);
        }
        if (*(unsigned char*)((char*)x0_1 + 81) != 0) {
            return x0_1;
        }
        return m10.sub_0e099b0(3);
    }
    return m10.sub_0e099b0(3);
}
}

namespace at_e09430 {
struct C_e09430;
struct C_e09430_1;
struct C_e09430_2;
struct C_e09430_3;
struct C_e09430_4;
struct C_e09430 {
    void f_e09430();
    char _0[0x150];
    void* m150;
    Owner* m158;
    char _160[0x314];
    unsigned char m474;
    unsigned char m475;
};
struct C_e09430_1 {
    void* m0;
    Owner* m8;
};
struct C_e09430_2 {
    void sub_0dfcdc0(unsigned, unsigned);
    void* m0;
    Owner* m8;
};
struct C_e09430_3 {
    C_e09430_4* m0;
};
struct C_e09430_4 {
    void sub_0dfad00();
};
void sub_0e07520(unsigned, void*);
void sub_0f89690(unsigned);
extern __attribute__((aligned(8))) C_e09430_3 data_1cc1828;
extern Single<88>* data_1cc2c48;
void C_e09430::f_e09430() {
    C_e09430_1* x0_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    void* x8_5;
    Owner* x9_4;
    C_e09430_2 fr0;
    m474 = 0;
    x0_1 = (C_e09430_1*)fresh<88,83>(data_1cc2c48);
    x20_2 = x0_1->m8;
    fr0.m0 = x0_1->m0;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0e07520(3, &fr0);
    c4.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    data_1cc1828.m0->sub_0dfad00();
    fr0.sub_0dfcdc0(3, 1);
    x8_5 = fr0.m0;
    x9_4 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x20_3 = m158;
    m150 = x8_5;
    m158 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr0.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_0f89690(1);
    m475 = 0;
}
}

namespace at_e09890 {
struct C_e09890_0 {
    void sub_0e56780();
    char _0[0x8];
    Owner* m8;
};
extern Single<88>* data_1cc2c48;
void f_e09890() {
    C_e09890_0 fr0;
    (void*)fresh<88,83>(data_1cc2c48);
    fr0.sub_0e56780();
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e09930 {
struct C_e09930_3;
struct C_e09930;
struct C_e09930_1;
struct C_e09930_2;
struct C_e09930_3 {
    void* sub_0e099b0(unsigned);
};
struct C_e09930 {
    void* f_e09930();
    char _0[0x10];
    C_e09930_3 m10;
    char _11[0x464];
    unsigned char m475;
};
struct C_e09930_1 {
    unsigned short m0;
    unsigned char m2;
    char _3[0x5];
    void* m8;
};
struct C_e09930_2 {
    C_e09930_1* m0;
};
extern __attribute__((aligned(8))) C_e09930_2 data_1cc2c48;
void* C_e09930::f_e09930() {
    C_e09930_1* x0_1 = data_1cc2c48.m0;
    if (!x0_1) {
        x0_1 = (C_e09930_1*)::operator new(88);
        x0_1[5].m2 = 0;
        x0_1[5].m0 = 0;
        data_1cc2c48.m0 = x0_1;
        C_e09930_1* ar0 = x0_1;
        C_e09930_1* el0 = ar0 + 5;
        do {
            el0 = el0 - 1;
            *(void**)el0 = nullptr;
            el0->m8 = nullptr;
        } while (el0 != ar0);
    }
    if (*(unsigned char*)((char*)x0_1 + 81) != 0) {
        return x0_1;
    }
    m475 = 1;
    return m10.sub_0e099b0(0);
}
}

namespace at_e0a700 {
struct C_e0a700;
struct C_e0a700_1;
struct C_e0a700_2;
struct C_e0a700 {
    void f_e0a700(C_e0a700_2* x1);
    C_e0a700_1* m0;
    C_e0a700_1* m8;
    void* m10;
};
struct C_e0a700_1 {
    void* m0;
};
struct C_e0a700_2 {
    C_e0a700_1* m0;
    C_e0a700_1* m8;
    C_e0a700_1* m10;
    void* m18;
};
void C_e0a700::f_e0a700(C_e0a700_2* x1) {
    C_e0a700_1* x10_1;
    C_e0a700_1* x8_1 = m0;
    C_e0a700_1* x9_1 = m8;
    if (x9_1 == (__typeof__(x9_1))x8_1) {
        x10_1 = x1->m8;
    } else {
        C_e0a700_1* x10_2 = x1->m8;
        C_e0a700_1* x9_4 = (C_e0a700_1*)((char*)x9_1 - 8);
        void* x11_1 = x9_4->m0;
        x9_4->m0 = nullptr;
        *(void**)((char*)x10_2 - 8) = x11_1;
        C_e0a700_1* x11_2 = x1->m8;
        x10_1 = (C_e0a700_1*)((char*)x11_2 - 8);
        x1->m8 = x10_1;
        while (x9_4 != x8_1) {
            x9_4 = (C_e0a700_1*)((char*)x9_4 - 8);
            void* x10_3 = x9_4->m0;
            x9_4->m0 = nullptr;
            *(void**)((char*)x11_2 - 16) = x10_3;
            x11_2 = x1->m8;
            x10_1 = (C_e0a700_1*)((char*)x11_2 - 8);
            x1->m8 = x10_1;
        }
        x8_1 = m0;
    }
    m0 = x10_1;
    x1->m8 = x8_1;
    C_e0a700_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_e0a790 {
struct C_e0a790;
struct C_e0a790_1;
struct C_e0a790 {
    void f_e0a790();
    void* m0;
    void* m8;
    void* m10;
};
struct C_e0a790_1 {
    virtual void v0();
    virtual void v1();
};
void C_e0a790::f_e0a790() {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_e0a790_1* x0_2 = *(C_e0a790_1**)((char*)x8_1 - 8);
        *(C_e0a790_1**)((char*)x8_1 - 8) = nullptr;
        if (x0_2) {
            x0_2->v1();
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_e0aba0 {
struct C_e0aba0 {
    void f_e0aba0();
    char _0[0x8];
    unsigned m8;
    char _c[0x1];
    unsigned char md;
};
void C_e0aba0::f_e0aba0() {
    m8 = 0;
    md = 0;
}
}

namespace at_e0afc0 {
struct C_e0afc0_2;
struct C_e0afc0;
struct C_e0afc0_1;
struct C_e0afc0_2 {
    void sub_0e0b220();
};
struct C_e0afc0 {
    void f_e0afc0();
    void* m0;
    char _8[0x8];
    C_e0afc0_2 m10;
    char _11[0x7];
    C_e0afc0_1* m18;
};
struct C_e0afc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern char data_1c22f90;
void C_e0afc0::f_e0afc0() {
    m0 = &data_1c22f90;
    m10.sub_0e0b220();
    C_e0afc0_1* x19_2 = m18;
    if (!x19_2 || __atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
}
}

namespace at_e0b0a0 {
struct C_e0b0a0;
struct C_e0b0a0_1;
struct C_e0b0a0_2;
struct C_e0b0a0_3;
struct C_e0b0a0_4;
struct C_e0b0a0 {
    void f_e0b0a0() noexcept;
    char _0[0x9];
    unsigned char m9;
    char _a[0x16];
    C_e0b0a0_2* m20;
};
struct C_e0b0a0_1 {
    void* m0;
};
struct C_e0b0a0_2 {
    char _0[0x10];
    unsigned m10;
};
struct C_e0b0a0_3 {
    unsigned long m0;
};
struct C_e0b0a0_4 {
    unsigned m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_e0b0a0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_e0b0a0_3 data_1cc1388;
extern C_e0b0a0_4 data_1cc1390;
void C_e0b0a0::f_e0b0a0() noexcept {
    C_e0b0a0_1* x0_2;
    unsigned long x10_1;
    unsigned long x11_4;
    C_e0b0a0_2* x9_1;
    unsigned long x9_2;
    x9_1 = m20;
    m9 = 1;
    x10_1 = x9_1->m10;
    x9_2 = x10_1 >> 3;
    if ((int)x9_2 < (int)data_1cc1390.m0) {
        x11_4 = data_1cc1388.m0;
        *(unsigned char*)((char*)x11_4 + x9_2) = 1 << ((unsigned)x10_1 & 7) | *(unsigned char*)((char*)x11_4 + x9_2);
        return;
    }
    x0_2 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16d2cb5);
    cw.on = false;
    x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_e0b690 {
struct C_e0b690_0;
struct C_e0b690_1;
struct C_e0b690_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_e0b690_1 {
    C_e0b690_0* m0;
};
extern C_e0b690_1 data_1cc19f0;
void f_e0b690() {
    C_e0b690_0* x19_1 = data_1cc19f0.m0;
    data_1cc19f0.m0 = nullptr;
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

namespace at_e0bf20 {
struct C_e0bf20 {
    void f_e0bf20();
    char _0[0xbc];
    unsigned mbc;
    char _c0[0xc];
    unsigned mcc;
    char _d0[0x4];
    unsigned md4;
    char _d8[0x4];
    unsigned mdc;
    char _e0[0x244];
    unsigned short m324;
    char _326[0x1];
    unsigned char m327;
    unsigned char m328;
    unsigned char m329;
};
void C_e0bf20::f_e0bf20() {
    unsigned x8_1 = mbc;
    unsigned x9_1 = mdc;
    m327 = x8_1;
    unsigned x10_1 = md4;
    unsigned x8_2 = mcc;
    m328 = x9_1;
    m324 = x10_1;
    m329 = x8_2;
}
}

namespace at_e0c4c0 {
struct C_e0c4c0 {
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
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    void sub_0e0c510();
    void f_e0c4c0(void* x1);
};
void C_e0c4c0::f_e0c4c0(void* x1) {
    if (x1) {
        sub_0e0c510();
    }
    v32();
}
}

}
// family 0x0e000b0 _ZN3per9at_e000b08C_e000b08f_e000b0EPv
// family 0x0e00200 _ZN3per9at_e002008C_e002008f_e00200Ev
// family 0x0e00210 _ZN3per9at_e002108C_e002108f_e00210Ev
// family 0x0e002a0 _ZN3per9at_e002a08f_e002a0EPNS0_10C_e002a0_0E
// family 0x0e002c0 _ZN3per9at_e002c08f_e002c0EPNS0_10C_e002c0_0E
// family 0x0e00470 _ZN3per9at_e004708C_e004708f_e00470Ev
// family 0x0e00480 _ZN3per9at_e004808C_e004808f_e00480Ev
// family 0x0e004b0 _ZN3per9at_e004b08f_e004b0EPNS0_10C_e004b0_0E
// family 0x0e004d0 _ZN3per9at_e004d08f_e004d0EPNS0_10C_e004d0_0E
// family 0x0e00550 _ZN3per9at_e005508C_e005508f_e00550Ev
// family 0x0e00590 _ZN3per9at_e005908C_e005908f_e00590Ev
// family 0x0e01010 _ZN3per9at_e010108C_e010108f_e01010Ev
// family 0x0e013f0 _ZN3per9at_e013f08C_e013f08f_e013f0Ev
// family 0x0e01df0 _ZN3per9at_e01df08C_e01df08f_e01df0EPNS0_10C_e01df0_2E
// family 0x0e01f30 _ZN3per9at_e01f308C_e01f308f_e01f30EPNS0_10C_e01f30_1E
// family 0x0e020e0 _ZN3per9at_e020e08C_e020e08f_e020e0Ev
// family 0x0e02240 _ZN3per9at_e022408C_e022408f_e02240Ev
// family 0x0e02280 _ZN3per9at_e022808C_e022808f_e02280Ev
// family 0x0e02330 _ZN3per9at_e023308C_e023308f_e02330Ev
// family 0x0e02bf0 _ZN3per9at_e02bf08C_e02bf08f_e02bf0Ev
// family 0x0e02cb0 _ZN3per9at_e02cb08C_e02cb08f_e02cb0Ev
// family 0x0e035d0 _ZN3per9at_e035d08C_e035d08f_e035d0EPNS0_10C_e035d0_2E
// family 0x0e03690 _ZN3per9at_e036908C_e036908f_e03690EPNS0_10C_e03690_1E
// family 0x0e039c0 _ZN3per9at_e039c08C_e039c08f_e039c0Ev
// family 0x0e040e0 _ZN3per9at_e040e08C_e040e08f_e040e0EPNS0_10C_e040e0_2E
// family 0x0e041a0 _ZN3per9at_e041a08C_e041a08f_e041a0EPNS0_10C_e041a0_1E
// family 0x0e04b20 _ZN3per9at_e04b208C_e04b208f_e04b20Ev
// family 0x0e05ee0 _ZN3per9at_e05ee08C_e05ee08f_e05ee0EPNS0_10C_e05ee0_1E
// family 0x0e063b0 _ZN3per9at_e063b08C_e063b08f_e063b0Ev
// family 0x0e06b30 _ZN3per9at_e06b308C_e06b308f_e06b30EPNS0_10C_e06b30_2E
// family 0x0e06c70 _ZN3per9at_e06c708C_e06c708f_e06c70EPNS0_10C_e06c70_1E
// family 0x0e070e0 _ZN3per9at_e070e08C_e070e08f_e070e0Ev
// family 0x0e07100 _ZN3per9at_e071008C_e071008f_e07100Ev
// family 0x0e07280 _ZN3per9at_e072808C_e072808f_e07280Ev
// family 0x0e08190 _ZN3per9at_e081908f_e08190EPNS0_10C_e08190_4EjPNS0_10C_e08190_5EPNS0_10C_e08190_6EPv
// family 0x0e086f0 _ZN3per9at_e086f08C_e086f08f_e086f0Ev
// family 0x0e093b0 _ZN3per9at_e093b08C_e093b08f_e093b0Ev
// family 0x0e09430 _ZN3per9at_e094308C_e094308f_e09430Ev
// family 0x0e09890 _ZN3per9at_e098908f_e09890Ev
// family 0x0e09930 _ZN3per9at_e099308C_e099308f_e09930Ev
// family 0x0e0a700 _ZN3per9at_e0a7008C_e0a7008f_e0a700EPNS0_10C_e0a700_2E
// family 0x0e0a790 _ZN3per9at_e0a7908C_e0a7908f_e0a790Ev
// family 0x0e0aba0 _ZN3per9at_e0aba08C_e0aba08f_e0aba0Ev
// family 0x0e0afc0 _ZN3per9at_e0afc08C_e0afc08f_e0afc0Ev
// family 0x0e0b0a0 _ZN3per9at_e0b0a08C_e0b0a08f_e0b0a0Ev
// family 0x0e0b690 _ZN3per9at_e0b6908f_e0b690Ev
// family 0x0e0bf20 _ZN3per9at_e0bf208C_e0bf208f_e0bf20Ev
// family 0x0e0c4c0 _ZN3per9at_e0c4c08C_e0c4c08f_e0c4c0EPv
