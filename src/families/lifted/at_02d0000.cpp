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
#include "actor/copies.h"
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_2d54c0 {
struct C_2d54c0;
struct C_2d54c0_1;
struct C_2d54c0 {
    void sub_001de40() noexcept;
    void f_2d54c0() noexcept;
    char _0[0x1800];
    C_2d54c0_1* m1800;
};
struct C_2d54c0_1 {
    void sub_02dc730();
};
void C_2d54c0::f_2d54c0() noexcept {
    C_2d54c0_1* x0_1 = m1800;
    if (x0_1) {
        x0_1->sub_02dc730();
    }
    sub_001de40();
}
}

namespace at_2d59d0 {
struct C_2d59d0_4;
struct C_2d59d0_3;
struct C_2d59d0;
struct C_2d59d0_1;
struct C_2d59d0_2;
struct C_2d59d0_4 {
    void sub_02d7140(unsigned);
};
struct C_2d59d0_3 {
};
struct C_2d59d0 {
    void f_2d59d0();
    char _0[0x80];
    C_2d59d0_1* m80;
    C_2d59d0_2* m88;
    char _90[0x1d0];
    C_2d59d0_3 m260;
    char _261[0xd8f];
    C_2d59d0_4 mff0;
    char _ff1[0x933];
    unsigned m1924;
    unsigned m1928;
    char _192c[0x34];
    void* m1960;
    void* m1968;
    void* m1970;
    unsigned m1978;
    char _197c[0x4];
    unsigned m1980;
    char _1984[0x4];
    unsigned char m1988;
};
struct C_2d59d0_1 {
    void sub_0fb68e0(void*);
};
struct C_2d59d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_2d59d0::f_2d59d0() {
    C_2d59d0_1* x0_1;
    C_2d59d0_2* x20_1;
    C_2d59d0_1* x21_1;
    m1924 = 0;
    m1928 = 0;
    m1980 = 0;
    m1988 = 0;
    m1978 = 0;
    x21_1 = m80;
    x20_1 = m88;
    m1970 = nullptr;
    m1968 = nullptr;
    m1960 = nullptr;
    if (!x20_1) {
        goto L2d5a38;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L2d5a64;
    }
L2d5a38:;
    if (!x21_1) {
        goto L2d5a4c;
    }
L2d5a3c:;
    x0_1 = m80;
    if (!x0_1) {
        goto L2d5a4c;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L2d5a4c:;
    mff0.sub_02d7140(1);
    return;
L2d5a64:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L2d5a3c;
    }
    goto L2d5a4c;
}
}

namespace at_2d6990 {
struct C_2d6990_2;
struct C_2d6990;
struct C_2d6990_3;
struct C_2d6990_1;
struct C_2d6990_2 {
    void sub_02d7140(unsigned);
};
struct C_2d6990 {
    void f_2d6990(void* x1, C_2d6990_1* x2);
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0xf4e];
    C_2d6990_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x96e];
    float m196c;
    float m1970;
    float m1974;
    float m1978;
    unsigned m197c;
    unsigned m1980;
    char _1984[0x8];
    float m198c;
    signed char m1990;
    signed char m1991;
};
struct C_2d6990_3 {
    void sub_0154460(unsigned);
};
struct C_2d6990_1 {
    char _0[0x20];
    C_2d6990_3 m20;
};
void C_2d6990::f_2d6990(void* x1, C_2d6990_1* x2) {
    if ((int)m1990 < (int)m1991) {
        goto L2d69e8;
    }
n1:;
    x2->m20.sub_0154460(ma0);
    m1991 = 10;
    m198c = 0.1f;
    m1990 = 0;
L2d69e8:;
    switch (mffd) {
    case 10: case 11: goto n2;
    case 15: goto L2d6a18;
    default: goto L2d6a28;
    }
n2:;
    mff0.sub_02d7140(15);
    return;
L2d6a18:;
    return;
L2d6a28:;
    switch ((unsigned long)m197c) {
    case 0: goto L2d6a88;
    case 1: case 2: goto L2d6a48;
    case 3: goto L2d6a98;
    case 4: case 5: goto L2d6a68;
    default: goto L2d6a18;
    }
L2d6a48:;
    m1974 = (m1980 == 1 ? 0.800000011920929f : 1.0f);
    goto L2d6a18;
L2d6a68:;
    m1978 = (m1980 == 1 ? 0.800000011920929f : 1.0f);
    goto L2d6a18;
L2d6a88:;
    m196c = 0.8f;
    goto L2d6a18;
L2d6a98:;
    m1970 = (m1980 == 1 ? 0.800000011920929f : 1.0f);
    goto L2d6a18;
}
}

namespace at_2d7700 {
struct C_2d7700_2;
struct C_2d7700;
struct C_2d7700_1;
struct C_2d7700_3;
struct C_2d7700_2 {
};
struct C_2d7700 {
    void f_2d7700();
    void* m0;
    char _8[0x8];
    C_2d7700_2 m10;
    char _11[0x1f];
    C_2d7700_1* m30;
    char _38[0x8];
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_2d7700_3* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
};
struct C_2d7700_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2d7700_3 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b74a10;
void C_2d7700::f_2d7700() {
    m0 = &data_1b74a10;
    m40 = &data_1b59608;
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    C_2d7700_1* x0_3p = m30;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if ((void*)&m10 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    ::operator delete(this);
}
}

namespace at_2d77a0 {
struct C_2d77a0 {
    unsigned long f_2d77a0();
    char _0[0x70];
    unsigned m70;
};
unsigned long C_2d77a0::f_2d77a0() {
    return (unsigned long)(__atomic_load_n(&m70, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_2d77c0 {
struct C_2d77c0_0;
struct C_2d77c0_1;
struct C_2d77c0_5;
struct C_2d77c0_4;
struct C_2d77c0_2;
struct C_2d77c0_3;
struct C_2d77c0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_2d77c0_1 {
    void* m0;
};
struct C_2d77c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_2d77c0_4 {
};
struct C_2d77c0_2 {
    C_2d77c0_3* m0;
    char _8[0x8];
    C_2d77c0_4 m10;
    char _11[0x1f];
    C_2d77c0_0* m30;
    char _38[0x8];
    C_2d77c0_5 m40;
};
struct C_2d77c0_3 {
    char _0[0x18];
    void* m18;
};
C_2d77c0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_2d77c0(C_2d77c0_2* x0) {
    if (!(((unsigned (*)(unsigned))x0->m0->m18)((unsigned)(unsigned long)x0) >> 0 & 1)) {
        C_2d77c0_0* x0_2 = x0->m30;
        if (x0_2) {
            if (!(x0_2->v6() >> 0 & 1)) {
                return;
            }
            C_2d77c0_0* x0_4p = x0->m30;
            x0->m30 = nullptr;
            if ((void*)&x0->m10 != (void*)x0_4p) {
                if (x0_4p) {
                    x0_4p->v5();
                }
            } else {
                x0_4p->v4();
            }
            itself(x0->m40).v6();
            return;
        }
        C_2d77c0_1* x0_7 = lib___cxa_allocate_exception(8);
        x0_7->m0 = &data_1b50240;
        lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        return;
    }
}
}

namespace at_2d7910 {
struct C_2d7910_2;
struct C_2d7910;
struct C_2d7910_1;
struct C_2d7910_3;
struct C_2d7910_2 {
};
struct C_2d7910 {
    void f_2d7910();
    void* m0;
    char _8[0x8];
    C_2d7910_2 m10;
    char _11[0x1f];
    C_2d7910_1* m30;
    char _38[0x8];
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_2d7910_3* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
};
struct C_2d7910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2d7910_3 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b74a68;
void C_2d7910::f_2d7910() {
    m0 = &data_1b74a68;
    m40 = &data_1b59608;
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    C_2d7910_1* x0_3p = m30;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if ((void*)&m10 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    ::operator delete(this);
}
}

namespace at_2d79c0 {
struct C_2d79c0_2;
struct C_2d79c0;
struct C_2d79c0_1;
struct C_2d79c0_3;
struct C_2d79c0_2 {
};
struct C_2d79c0 {
    void f_2d79c0();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    C_2d79c0_2 m30;
    char _31[0x1f];
    C_2d79c0_1* m50;
    char _58[0x8];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_2d79c0_3* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_2d79c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2d79c0_3 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b74930;
extern char data_1b74a10;
void C_2d79c0::f_2d79c0() {
    m0 = &data_1b74930;
    m20 = &data_1b74a10;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    C_2d79c0_1* x0_3p = m50;
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    if ((void*)&m30 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_2d7a60 {
struct C_2d7a60_2;
struct C_2d7a60;
struct C_2d7a60_1;
struct C_2d7a60_3;
struct C_2d7a60_2 {
};
struct C_2d7a60 {
    void f_2d7a60();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    C_2d7a60_2 m30;
    char _31[0x1f];
    C_2d7a60_1* m50;
    char _58[0x8];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_2d7a60_3* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_2d7a60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2d7a60_3 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b74930;
extern char data_1b74a10;
void C_2d7a60::f_2d7a60() {
    m0 = &data_1b74930;
    m20 = &data_1b74a10;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    C_2d7a60_1* x0_3p = m50;
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    if ((void*)&m30 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_2d8060 {
struct C_2d8060;
struct C_2d8060_1;
struct C_2d8060_2;
struct C_2d8060_3;
struct C_2d8060_4;
struct C_2d8060 {
    unsigned f_2d8060();
    char _0[0xd];
    unsigned char md;
};
struct C_2d8060_1 {
    void* m0;
};
struct C_2d8060_2 {
    char _0[0x4b8];
    C_2d8060_3* m4b8;
    Owner* m4c0;
};
struct C_2d8060_3 {
    char _0[0x4ed];
    unsigned char m4ed;
};
struct C_2d8060_4 {
    char _0[0x28];
    unsigned char m28;
};
void sub_0007370();
void sub_001bcf0();
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_2d8060_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_2d8060::f_2d8060() {
    C_2d8060_1* x0_10;
    C_2d8060_2* x19_1;
    Owner* x19_2;
    unsigned x20_2;
    C_2d8060_3* x21_2;
    bool x22_1;
    unsigned long x8_4;
    x19_1 = (C_2d8060_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (!x19_2) {
        goto L2d80b0;
    }
n2:;
    x19_2->__add_shared();
    x19_2->__add_shared();
L2d80b0:;
    x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        goto L2d8120;
    }
L2d80dc:;
    if (!x22_1) {
        goto L2d813c;
    }
L2d80e0:;
    x8_4 = x21_2->m4ed;
    if (x8_4 < 64) {
        goto n6;
    }
L2d81d0:;
    x0_10 = lib___cxa_allocate_exception(16);
    {
    auto c01_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    {
    auto c19_ = [&]() INLINE {
        lib___cxa_free_exception(x0_10);
    };
    Guard<decltype(c19_)> c19{c19_, true};
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_10, &data_16e02e0);
    c19.on = false;
    }
    x0_10->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_10, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    c01.on = false;
    }
    __builtin_unreachable();
n6:;
    if ((*(C_2d8060_4**)((char*)((char*)x21_2 + (x8_4 << 3)) + 4928))->m28 != 9) {
        goto L2d813c;
    }
n7:;
    x20_2 = md == 5;
    if (x19_2) {
        goto L2d8144;
    }
    goto L2d815c;
L2d8120:;
    x19_2->__release_shared();
    goto L2d80dc;
L2d813c:;
    x20_2 = 0;
    if (!x19_2) {
        goto L2d815c;
    }
L2d8144:;
    x19_2->__release_shared();
L2d815c:;
    return x20_2;
}
}

namespace at_2d8510 {
struct C_2d8510_6;
struct C_2d8510;
struct C_2d8510_1;
struct C_2d8510_2;
struct C_2d8510_3;
struct C_2d8510_4;
struct C_2d8510_5;
struct C_2d8510_6 {
    void sub_02d7140(unsigned);
    void sub_02d8790();
};
struct C_2d8510 {
    void sub_02d8700();
    void sub_02d87e0();
    void sub_02d95a0();
    void sub_02da070();
    void sub_02da530();
    void sub_02db680();
    void sub_02dbb00();
    void sub_02dbe50();
    void sub_02dbf60();
    void f_2d8510();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_2d8510_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x402];
    C_2d8510_2* m1400;
    char _1408[0x3e8];
    C_2d8510_1* m17f0;
    char _17f8[0x12c];
    float m1924;
    char _1928[0x28];
    Wide m1950;
    char _1960[0x20];
    unsigned m1980;
    char _1984[0x6];
    unsigned short m198a;
    char _198c[0x4];
    signed char m1990;
    signed char m1991;
};
struct C_2d8510_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_2d8510_2 {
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
    virtual bool v22();
    void sub_0fb6b70();
    char _8[0x88];
    Wide m90;
};
struct C_2d8510_3 {
    char _0[0x8];
};
struct C_2d8510_4 {
    float m0;
};
struct C_2d8510_5 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_2d8510_4 data_1cc6e80;
extern C_2d8510_5 data_1cc6e88;
void C_2d8510::f_2d8510() {
    C_2d8510_3 frh;
    C_2d8510_1* x0_1 = m17f0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_02d7140(x0_2);
        }
    }
    if (m1980 - 1 <= 3) {
        m1924 = data_1cc6e88.m0 + m1924;
    } else {
        m1924 = 0;
    }
    sub_02d8700();
    put16(m1950, *(Wide*)&nn::util::Vector3f::ConstantZero);
    mff0.sub_02d8790();
    unsigned x9_3 = (unsigned)m1990;
    if ((int)x9_3 < (int)m1991) {
        m1990 = x9_3 + 1;
    }
    if (!(m40 >> 31 & 1)) {
        sub_02d87e0();
        sub_02d95a0();
        C_2d8510_2* x0_8 = m1400;
        if (x0_8->v22()) {
            C_2d8510_2* x0_10 = m1400;
            float s1_2 = data_1cc6e80.m0;
            put<26, unsigned long, float, float>(&frh, x0_10, (unsigned long)&m1950, 0.0f, s1_2);
            C_2d8510_2* x0_11 = m1400;
            put16(x0_11->m90, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
            x0_11->sub_0fb6b70();
        }
        sub_02da070();
        sub_02da530();
        sub_02db680();
        sub_02dbb00();
        sub_02dbe50();
        sub_02dbf60();
    }
    m198a = 0;
}
}

namespace at_2dbe50 {
struct C_2dbe50;
struct C_2dbe50_1;
struct C_2dbe50_2;
struct C_2dbe50_3;
struct C_2dbe50_4;
struct C_2dbe50_5;
struct C_2dbe50 {
    void f_2dbe50() noexcept;
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x5f2];
    C_2dbe50_3* m15f0;
    char _15f8[0x18];
    void* m1610;
    char _1618[0x8];
    void* m1620;
    char _1628[0x338];
    float m1960;
    float m1964;
    float m1968;
};
struct C_2dbe50_1 {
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
    virtual unsigned v17();
    virtual void v18();
    virtual void v19();
    virtual unsigned v20(void*);
};
struct C_2dbe50_2 {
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
    virtual unsigned v17();
    virtual void v18();
    virtual void v19();
    virtual unsigned v20(void*);
};
struct C_2dbe50_3 {
    char _0[0xa0];
    C_2dbe50_5* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_2dbe50_4 {
    float m0;
};
struct C_2dbe50_5 {
    char _0[0x8];
    C_2dbe50_1* m8;
    C_2dbe50_2* m10;
};
extern C_2dbe50_4 data_1cc6e88;
void C_2dbe50::f_2dbe50() noexcept {
    float s0_1;
    float s1_1;
    float s2_1;
    float s3_1;
    unsigned t1;
    C_2dbe50_1* x0_1;
    C_2dbe50_1* x0_3;
    C_2dbe50_2* x0_5;
    C_2dbe50_2* x0_7;
    void* x1_1;
    void* x1_2;
    C_2dbe50_3* x8_15;
    C_2dbe50_3* x8_7;
    s0_1 = data_1cc6e88.m0;
    s1_1 = m1960;
    s2_1 = m1964;
    s3_1 = m1968;
    m1960 = __builtin_fminf(s0_1 + s1_1, 1.0f);
    m1964 = __builtin_fminf(s0_1 + s2_1, 1.0f);
    m1968 = __builtin_fminf(s0_1 + s3_1, 1.0f);
    t1 = mffd;
    if (t1 != 5) {
        goto L2dbeac;
    }
n1:;
    m1960 = 0;
L2dbeac:;
    x0_1 = m15f0->ma0->m8;
    x1_1 = m1610;
    if (!(x0_1->v20(x1_1) >> 0 & 1)) {
        goto L2dbefc;
    }
n2:;
    x8_7 = m15f0;
    if ((int)x8_7->mb8 < 2) {
        goto L2dbef8;
    }
n3:;
    x0_3 = x8_7->ma0->m8;
    if (x0_3 && x0_3->v17() >> 0 & 1) {
        goto L2dbefc;
    }
L2dbef8:;
    m1964 = 0;
L2dbefc:;
    x0_5 = m15f0->ma0->m10;
    x1_2 = m1620;
    if (!(x0_5->v20(x1_2) >> 0 & 1)) {
        goto L2dbf4c;
    }
n6:;
    x8_15 = m15f0;
    if ((int)x8_15->mb8 < 3) {
        goto L2dbf48;
    }
n7:;
    x0_7 = x8_15->ma0->m10;
    if (x0_7 && x0_7->v17() >> 0 & 1) {
        goto L2dbf4c;
    }
L2dbf48:;
    m1968 = 0;
L2dbf4c:;
}
}

namespace at_2dede0 {
struct C_2dede0;
struct C_2dede0_1;
struct C_2dede0_2;
struct C_2dede0_3;
struct C_2dede0_4;
struct C_2dede0_5;
struct C_2dede0_6;
struct C_2dede0_7;
struct C_2dede0_8;
struct C_2dede0_9;
struct C_2dede0_10;
struct C_2dede0_11;
struct C_2dede0_12;
struct C_2dede0_13;
struct C_2dede0_14;
struct C_2dede0_15;
struct C_2dede0_16;
struct C_2dede0_17;
struct C_2dede0_18;
struct C_2dede0_19;
struct C_2dede0_20;
struct C_2dede0 {
    void f_2dede0();
    char _0[0x1400];
    C_2dede0_2* m1400;
    char _1408[0x8];
    C_2dede0_1* m1410;
    char _1418[0x268];
    C_2dede0_3* m1680;
    char _1688[0x8];
    C_2dede0_6* m1690;
    char _1698[0x8];
    C_2dede0_9* m16a0;
    char _16a8[0x8];
    C_2dede0_12* m16b0;
    char _16b8[0x8];
    C_2dede0_15* m16c0;
    char _16c8[0x8];
    C_2dede0_18* m16d0;
    char _16d8[0x8];
    C_2dede0_4* m16e0;
    char _16e8[0x8];
    C_2dede0_7* m16f0;
    char _16f8[0x8];
    C_2dede0_10* m1700;
    char _1708[0x8];
    C_2dede0_13* m1710;
    char _1718[0x8];
    C_2dede0_16* m1720;
    char _1728[0x8];
    C_2dede0_19* m1730;
    char _1738[0x8];
    C_2dede0_5* m1740;
    char _1748[0x8];
    C_2dede0_8* m1750;
    char _1758[0x8];
    C_2dede0_11* m1760;
    char _1768[0x8];
    C_2dede0_14* m1770;
    char _1778[0x8];
    C_2dede0_17* m1780;
    char _1788[0x8];
    C_2dede0_20* m1790;
};
struct C_2dede0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_2dede0_2 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_3 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_4 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_5 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_6 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_7 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_8 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_9 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_10 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_11 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_12 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_13 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_14 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_15 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_16 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_17 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_18 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_19 {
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
    virtual void v21(unsigned);
};
struct C_2dede0_20 {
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
    virtual void v21(unsigned);
};
void C_2dede0::f_2dede0() {
    C_2dede0_1* x0_1 = m1410;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_2dede0_2* x0_2 = m1400;
    x0_2->v21(0);
    C_2dede0_3* x0_3 = m1680;
    x0_3->v21(0);
    C_2dede0_4* x0_4 = m16e0;
    x0_4->v21(0);
    C_2dede0_5* x0_5 = m1740;
    x0_5->v21(0);
    C_2dede0_6* x0_6 = m1690;
    x0_6->v21(0);
    C_2dede0_7* x0_7 = m16f0;
    x0_7->v21(0);
    C_2dede0_8* x0_8 = m1750;
    x0_8->v21(0);
    C_2dede0_9* x0_9 = m16a0;
    x0_9->v21(0);
    C_2dede0_10* x0_10 = m1700;
    x0_10->v21(0);
    C_2dede0_11* x0_11 = m1760;
    x0_11->v21(0);
    C_2dede0_12* x0_12 = m16b0;
    x0_12->v21(0);
    C_2dede0_13* x0_13 = m1710;
    x0_13->v21(0);
    C_2dede0_14* x0_14 = m1770;
    x0_14->v21(0);
    C_2dede0_15* x0_15 = m16c0;
    x0_15->v21(0);
    C_2dede0_16* x0_16 = m1720;
    x0_16->v21(0);
    C_2dede0_17* x0_17 = m1780;
    x0_17->v21(0);
    C_2dede0_18* x0_18 = m16d0;
    x0_18->v21(0);
    C_2dede0_19* x0_19 = m1730;
    x0_19->v21(0);
    m1790->v21(0);
}
}

namespace at_2defb0 {
struct C_2defb0 {
    void f_2defb0();
    char _0[0x1928];
    unsigned m1928;
    char _192c[0x34];
    void* m1960;
    void* m1968;
    void* m1970;
    unsigned m1978;
    char _197c[0x4];
    unsigned m1980;
};
void C_2defb0::f_2defb0() {
    m1928 = 0;
    m1980 = 0;
    m1978 = 0;
    m1970 = nullptr;
    m1968 = nullptr;
    m1960 = nullptr;
}
}

namespace at_2defd0 {
struct C_2defd0;
struct C_2defd0_1;
struct C_2defd0_2;
struct C_2defd0_3;
struct C_2defd0_4;
struct C_2defd0_5;
struct C_2defd0_6;
struct C_2defd0_7;
struct C_2defd0_8;
struct C_2defd0_9;
struct C_2defd0_10;
struct C_2defd0_11;
struct C_2defd0_12;
struct C_2defd0_13;
struct C_2defd0_14;
struct C_2defd0_15;
struct C_2defd0_16;
struct C_2defd0_17;
struct C_2defd0_18;
struct C_2defd0_19;
struct C_2defd0_20;
struct C_2defd0_21;
struct C_2defd0_22;
struct C_2defd0 {
    void f_2defd0();
    char _0[0x1400];
    C_2defd0_12* m1400;
    char _1408[0x8];
    C_2defd0_1* m1410;
    char _1418[0x8];
    C_2defd0_14* m1420;
    char _1428[0x8];
    void* m1430;
    Owner* m1438;
    char _1440[0x240];
    C_2defd0_15* m1680;
    char _1688[0x8];
    C_2defd0_18* m1690;
    char _1698[0x8];
    C_2defd0_21* m16a0;
    char _16a8[0x8];
    C_2defd0_4* m16b0;
    char _16b8[0x8];
    C_2defd0_7* m16c0;
    char _16c8[0x8];
    C_2defd0_10* m16d0;
    char _16d8[0x8];
    C_2defd0_16* m16e0;
    char _16e8[0x8];
    C_2defd0_19* m16f0;
    char _16f8[0x8];
    C_2defd0_2* m1700;
    char _1708[0x8];
    C_2defd0_5* m1710;
    char _1718[0x8];
    C_2defd0_8* m1720;
    char _1728[0x8];
    C_2defd0_11* m1730;
    char _1738[0x8];
    C_2defd0_17* m1740;
    char _1748[0x8];
    C_2defd0_20* m1750;
    char _1758[0x8];
    C_2defd0_3* m1760;
    char _1768[0x8];
    C_2defd0_6* m1770;
    char _1778[0x8];
    C_2defd0_9* m1780;
    char _1788[0x8];
    C_2defd0_13* m1790;
};
struct C_2defd0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_2defd0_2 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_3 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_4 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_5 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_6 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_7 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_8 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_9 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_10 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_11 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_12 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_13 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_14 {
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
    virtual void v17(void*, float, float);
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
};
struct C_2defd0_15 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_16 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_17 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_18 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_19 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_20 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_21 {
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
    virtual void v21(unsigned);
};
struct C_2defd0_22 {
    void* m0;
    Owner* m8;
};
void C_2defd0::f_2defd0() {
    C_2defd0_1* x0_1;
    C_2defd0_2* x0_10;
    C_2defd0_3* x0_11;
    C_2defd0_4* x0_12;
    C_2defd0_5* x0_13;
    C_2defd0_6* x0_14;
    C_2defd0_7* x0_15;
    C_2defd0_8* x0_16;
    C_2defd0_9* x0_17;
    C_2defd0_10* x0_18;
    C_2defd0_11* x0_19;
    C_2defd0_12* x0_2;
    C_2defd0_13* x0_20;
    C_2defd0_14* x0_21;
    C_2defd0_14* x0_22;
    C_2defd0_15* x0_3;
    C_2defd0_16* x0_4;
    C_2defd0_17* x0_5;
    C_2defd0_18* x0_6;
    C_2defd0_19* x0_7;
    C_2defd0_20* x0_8;
    C_2defd0_21* x0_9;
    Owner* x20_1;
    bool x8_1;
    Owner* x8_42;
    C_2defd0_22 fr0;
    x0_1 = m1410;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m1400;
    x0_2->v21(0);
    x0_3 = m1680;
    x0_3->v21(0);
    x0_4 = m16e0;
    x0_4->v21(0);
    x0_5 = m1740;
    x0_5->v21(0);
    x0_6 = m1690;
    x0_6->v21(0);
    x0_7 = m16f0;
    x0_7->v21(0);
    x0_8 = m1750;
    x0_8->v21(0);
    x0_9 = m16a0;
    x0_9->v21(0);
    x0_10 = m1700;
    x0_10->v21(0);
    x0_11 = m1760;
    x0_11->v21(0);
    x0_12 = m16b0;
    x0_12->v21(0);
    x0_13 = m1710;
    x0_13->v21(0);
    x0_14 = m1770;
    x0_14->v21(0);
    x0_15 = m16c0;
    x0_15->v21(0);
    x0_16 = m1720;
    x0_16->v21(0);
    x0_17 = m1780;
    x0_17->v21(0);
    x0_18 = m16d0;
    x0_18->v21(0);
    x0_19 = m1730;
    x0_19->v21(0);
    x0_20 = m1790;
    x0_20->v21(0);
    x0_21 = m1420;
    fr0.m0 = m1430;
    x8_42 = m1438;
    fr0.m8 = x8_42;
    if (x8_42) {
        x8_42->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_21->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_22 = m1420;
    x0_22->v29();
}
}

namespace at_2df2a0 {
struct C_2df2a0;
struct C_2df2a0_1;
struct C_2df2a0_2;
struct C_2df2a0_3;
struct C_2df2a0_4;
struct C_2df2a0_5;
struct C_2df2a0_6;
struct C_2df2a0_7;
struct C_2df2a0_8;
struct C_2df2a0_9;
struct C_2df2a0_10;
struct C_2df2a0_11;
struct C_2df2a0_12;
struct C_2df2a0_13;
struct C_2df2a0_14;
struct C_2df2a0_15;
struct C_2df2a0_16;
struct C_2df2a0_17;
struct C_2df2a0_18;
struct C_2df2a0_19;
struct C_2df2a0_20;
struct C_2df2a0_21;
struct C_2df2a0_22;
struct C_2df2a0 {
    void f_2df2a0();
    char _0[0x1400];
    C_2df2a0_4* m1400;
    char _1408[0x8];
    C_2df2a0_1* m1410;
    char _1418[0x8];
    C_2df2a0_2* m1420;
    char _1428[0x8];
    void* m1430;
    Owner* m1438;
    char _1440[0x240];
    C_2df2a0_5* m1680;
    char _1688[0x8];
    C_2df2a0_6* m1690;
    char _1698[0x8];
    C_2df2a0_7* m16a0;
    char _16a8[0x8];
    C_2df2a0_8* m16b0;
    char _16b8[0x8];
    C_2df2a0_9* m16c0;
    char _16c8[0x8];
    C_2df2a0_10* m16d0;
    char _16d8[0x8];
    C_2df2a0_11* m16e0;
    char _16e8[0x8];
    C_2df2a0_12* m16f0;
    char _16f8[0x8];
    C_2df2a0_13* m1700;
    char _1708[0x8];
    C_2df2a0_14* m1710;
    char _1718[0x8];
    C_2df2a0_15* m1720;
    char _1728[0x8];
    C_2df2a0_16* m1730;
    char _1738[0x8];
    C_2df2a0_17* m1740;
    char _1748[0x8];
    C_2df2a0_18* m1750;
    char _1758[0x8];
    C_2df2a0_19* m1760;
    char _1768[0x8];
    C_2df2a0_20* m1770;
    char _1778[0x8];
    C_2df2a0_21* m1780;
    char _1788[0x8];
    C_2df2a0_22* m1790;
    char _1798[0x188];
    float m1920;
};
struct C_2df2a0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_2df2a0_2 {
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
    virtual void v17(void*, float, float);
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
};
struct C_2df2a0_3 {
    void* m0;
    Owner* m8;
};
struct C_2df2a0_4 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_5 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_6 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_7 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_8 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_9 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_10 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_11 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_12 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_13 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_14 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_15 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_16 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_17 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_18 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_19 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_20 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_21 {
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
    virtual void v21(unsigned);
};
struct C_2df2a0_22 {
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
    virtual void v21(unsigned);
};
void C_2df2a0::f_2df2a0() {
    C_2df2a0_1* x0_1;
    C_2df2a0_2* x0_21;
    Owner* x20_1;
    bool x8_1;
    Owner* x8_42;
    C_2df2a0_3 fr0;
    x0_1 = m1410;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    m1400->v21(0);
    m1680->v21(0);
    m16e0->v21(0);
    m1740->v21(0);
    m1690->v21(0);
    m16f0->v21(0);
    m1750->v21(0);
    m16a0->v21(0);
    m1700->v21(0);
    m1760->v21(0);
    m16b0->v21(0);
    m1710->v21(0);
    m1770->v21(0);
    m16c0->v21(0);
    m1720->v21(0);
    m1780->v21(0);
    m16d0->v21(0);
    m1730->v21(0);
    m1790->v21(0);
    x0_21 = m1420;
    fr0.m0 = m1430;
    x8_42 = m1438;
    fr0.m8 = x8_42;
    if (x8_42) {
        x8_42->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_21->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1420->v29();
    m1920 = 3.0f;
}
}

namespace at_2df560 {
struct C_2df560_3;
struct C_2df560;
struct C_2df560_1;
struct C_2df560_2;
struct C_2df560_3 {
    void sub_02d7140(unsigned);
};
struct C_2df560 {
    void f_2df560();
    char _0[0xff0];
    C_2df560_3 mff0;
    char _ff1[0x92f];
    float m1920;
};
struct C_2df560_1 {
    float m0;
};
struct C_2df560_2 {
    float m0;
};
extern C_2df560_1 data_16af8d4;
extern C_2df560_2 data_1cc6e88;
void C_2df560::f_2df560() {
    float s0_2 = data_1cc6e88.m0 + m1920;
    float t2 = data_16af8d4.m0;
    m1920 = s0_2;
    if (!(s0_2 >= t2)) {
        return;
    }
    mff0.sub_02d7140(1);
}
}

namespace at_2df5b0 {
struct C_2df5b0;
struct C_2df5b0_1;
struct C_2df5b0_2;
struct C_2df5b0_3;
struct C_2df5b0_4;
struct C_2df5b0_5;
struct C_2df5b0_6;
struct C_2df5b0_7;
struct C_2df5b0_8;
struct C_2df5b0_9;
struct C_2df5b0_10;
struct C_2df5b0_11;
struct C_2df5b0_12;
struct C_2df5b0_13;
struct C_2df5b0_14;
struct C_2df5b0_15;
struct C_2df5b0_16;
struct C_2df5b0_17;
struct C_2df5b0_18;
struct C_2df5b0_19;
struct C_2df5b0_20;
struct C_2df5b0_21;
struct C_2df5b0_22;
struct C_2df5b0 {
    void f_2df5b0();
    char _0[0x1400];
    C_2df5b0_4* m1400;
    char _1408[0x8];
    C_2df5b0_1* m1410;
    char _1418[0x8];
    C_2df5b0_2* m1420;
    char _1428[0x8];
    void* m1430;
    Owner* m1438;
    char _1440[0x240];
    C_2df5b0_5* m1680;
    char _1688[0x8];
    C_2df5b0_6* m1690;
    char _1698[0x8];
    C_2df5b0_7* m16a0;
    char _16a8[0x8];
    C_2df5b0_8* m16b0;
    char _16b8[0x8];
    C_2df5b0_9* m16c0;
    char _16c8[0x8];
    C_2df5b0_10* m16d0;
    char _16d8[0x8];
    C_2df5b0_11* m16e0;
    char _16e8[0x8];
    C_2df5b0_12* m16f0;
    char _16f8[0x8];
    C_2df5b0_13* m1700;
    char _1708[0x8];
    C_2df5b0_14* m1710;
    char _1718[0x8];
    C_2df5b0_15* m1720;
    char _1728[0x8];
    C_2df5b0_16* m1730;
    char _1738[0x8];
    C_2df5b0_17* m1740;
    char _1748[0x8];
    C_2df5b0_18* m1750;
    char _1758[0x8];
    C_2df5b0_19* m1760;
    char _1768[0x8];
    C_2df5b0_20* m1770;
    char _1778[0x8];
    C_2df5b0_21* m1780;
    char _1788[0x8];
    C_2df5b0_22* m1790;
    char _1798[0x188];
    unsigned m1920;
};
struct C_2df5b0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_2df5b0_2 {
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
    virtual void v17(void*, float, float);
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
};
struct C_2df5b0_3 {
    void* m0;
    Owner* m8;
};
struct C_2df5b0_4 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_5 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_6 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_7 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_8 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_9 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_10 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_11 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_12 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_13 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_14 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_15 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_16 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_17 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_18 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_19 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_20 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_21 {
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
    virtual void v21(unsigned);
};
struct C_2df5b0_22 {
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
    virtual void v21(unsigned);
};
void C_2df5b0::f_2df5b0() {
    C_2df5b0_1* x0_1;
    C_2df5b0_2* x0_21;
    Owner* x20_1;
    bool x8_1;
    Owner* x8_42;
    C_2df5b0_3 fr0;
    x0_1 = m1410;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    m1400->v21(0);
    m1680->v21(0);
    m16e0->v21(0);
    m1740->v21(0);
    m1690->v21(0);
    m16f0->v21(0);
    m1750->v21(0);
    m16a0->v21(0);
    m1700->v21(0);
    m1760->v21(0);
    m16b0->v21(0);
    m1710->v21(0);
    m1770->v21(0);
    m16c0->v21(0);
    m1720->v21(0);
    m1780->v21(0);
    m16d0->v21(0);
    m1730->v21(0);
    m1790->v21(0);
    x0_21 = m1420;
    fr0.m0 = m1430;
    x8_42 = m1438;
    fr0.m8 = x8_42;
    if (x8_42) {
        x8_42->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_21->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1420->v29();
    m1920 = 0;
}
}

namespace at_2dfac0 {
struct C_2dfac0;
struct C_2dfac0_1;
struct C_2dfac0 {
    void f_2dfac0() noexcept;
    char _0[0x1410];
    C_2dfac0_1* m1410;
    char _1418[0x508];
    unsigned m1920;
};
struct C_2dfac0_1 {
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
    char _8[0x38];
    unsigned m40;
};
void C_2dfac0::f_2dfac0() noexcept {
    C_2dfac0_1* x0_1 = m1410;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m1920 = 0;
}
}

namespace at_2dfb20 {
struct C_2dfb20_3;
struct C_2dfb20;
struct C_2dfb20_1;
struct C_2dfb20_2;
struct C_2dfb20_3 {
    void sub_02d7140(unsigned);
};
struct C_2dfb20 {
    void f_2dfb20();
    char _0[0xff0];
    C_2dfb20_3 mff0;
    char _ff1[0x92f];
    float m1920;
};
struct C_2dfb20_1 {
    float m0;
};
struct C_2dfb20_2 {
    float m0;
};
extern C_2dfb20_1 data_16af7e8;
extern C_2dfb20_2 data_1cc6e88;
void C_2dfb20::f_2dfb20() {
    float s0_2 = data_1cc6e88.m0 + m1920;
    float t2 = data_16af7e8.m0;
    m1920 = s0_2;
    if (!(s0_2 >= t2)) {
        return;
    }
    mff0.sub_02d7140(5);
}
}

namespace at_2dfb60 {
struct C_2dfb60_11;
struct C_2dfb60;
struct C_2dfb60_1;
struct C_2dfb60_2;
struct C_2dfb60_3;
struct C_2dfb60_4;
struct C_2dfb60_5;
struct C_2dfb60_6;
struct C_2dfb60_7;
struct C_2dfb60_8;
struct C_2dfb60_9;
struct C_2dfb60_10;
struct C_2dfb60_11 {
};
struct C_2dfb60 {
    void f_2dfb60();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x68];
    C_2dfb60_5* m80;
    Owner* m88;
    char _90[0x1d0];
    C_2dfb60_11 m260;
    char _261[0x119f];
    C_2dfb60_1* m1400;
    char _1408[0x278];
    C_2dfb60_2* m1680;
    char _1688[0x58];
    C_2dfb60_3* m16e0;
    char _16e8[0x58];
    C_2dfb60_4* m1740;
    char _1748[0xb8];
    C_2dfb60_6* m1800;
};
struct C_2dfb60_1 {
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
    virtual void v21(unsigned);
};
struct C_2dfb60_2 {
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
    virtual void v21(unsigned);
};
struct C_2dfb60_3 {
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
    virtual void v21(unsigned);
};
struct C_2dfb60_4 {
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
    virtual void v21(unsigned);
};
struct C_2dfb60_5 {
    void sub_0fb68e0(void*);
};
struct C_2dfb60_6 {
    void sub_02eaf60(void*, void*);
};
struct C_2dfb60_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2dfb60_8 {
    void sub_02bbca0();
};
struct C_2dfb60_9 {
    void sub_02d7300(void*, void*);
    void* m0;
    C_2dfb60_8* m8;
};
struct C_2dfb60_10 {
    void* m0;
    C_2dfb60* m8;
    void* m10;
    C_2dfb60_8* m18;
    C_2dfb60_7* m20;
    char _28[0x8];
};
void sub_02bbca0(void*);
extern char data_16d546d;
extern char data_1b76198;
void C_2dfb60::f_2dfb60() {
    C_2dfb60_1* x0_1;
    C_2dfb60_2* x0_2;
    C_2dfb60_3* x0_3;
    C_2dfb60_4* x0_4;
    C_2dfb60_5* x0_5;
    C_2dfb60_6* x0_8;
    C_2dfb60_7* x0_9p;
    void* x1_6;
    Owner* x20_1;
    C_2dfb60_8* x20_2;
    C_2dfb60_5* x21_1;
    void* x21_2;
    void* x2_1;
    C_2dfb60_9 fr30;
    C_2dfb60_10 fr0;
    x0_1 = m1400;
    x0_1->v21(1);
    x0_2 = m1680;
    x0_2->v21(1);
    x0_3 = m16e0;
    x0_3->v21(1);
    x0_4 = m1740;
    x0_4->v21(1);
    x21_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
L2dfbf8:;
        if (x21_1) {
L2dfbfc:;
            x0_5 = m80;
            if (x0_5) {
                x0_5->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto L2dfbf8;
    }
    x1_6 = m8;
    x2_1 = m10;
    fr30.sub_02d7300(x1_6, x2_1);
    x21_2 = fr30.m0;
    x20_2 = fr30.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
    }
    sub_02bbca0(x20_2);
    x0_8 = m1800;
    fr30.m0 = &data_16d546d;
    fr30.m8 = (C_2dfb60_8*)10;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
    }
    fr0.m0 = &data_1b76198;
    fr0.m8 = this;
    fr0.m10 = x21_2;
    fr0.m18 = x20_2;
    fr0.m20 = (C_2dfb60_7*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_2dfb60_7* x0_14e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_14e) {
            x0_14e->v4();
        } else {
            if (x0_14e) {
                x0_14e->v5();
            }
        }
        if (!x20_2) {
            return;
        }
        ((Owner*)x20_2)->__release_weak();
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_8->sub_02eaf60(&fr30, &fr0);
    c4.on = false;
    }
    x0_9p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_9p) {
        x0_9p->v4();
    } else {
        if (x0_9p) {
            x0_9p->v5();
        }
    }
    if (x20_2) {
        ((Owner*)x20_2)->__release_weak();
    }
}
}

namespace at_2dfd50 {
struct C_2dfd50;
struct C_2dfd50_1;
struct C_2dfd50 {
    void f_2dfd50() noexcept;
    char _0[0x1410];
    C_2dfd50_1* m1410;
    char _1418[0x571];
    unsigned char m1989;
};
struct C_2dfd50_1 {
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
    char _8[0x38];
    unsigned m40;
};
void C_2dfd50::f_2dfd50() noexcept {
    C_2dfd50_1* x0_1 = m1410;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m1989 = 1;
}
}

namespace at_2dff30 {
struct C_2dff30_3;
struct C_2dff30;
struct C_2dff30_1;
struct C_2dff30_2;
struct C_2dff30_3 {
    void sub_02d7140(unsigned);
};
struct C_2dff30 {
    void f_2dff30();
    char _0[0xff0];
    C_2dff30_3 mff0;
    char _ff1[0x92f];
    float m1920;
};
struct C_2dff30_1 {
    float m0;
};
struct C_2dff30_2 {
    float m0;
};
extern C_2dff30_1 data_16afa04;
extern C_2dff30_2 data_1cc6e88;
void C_2dff30::f_2dff30() {
    float s0_2 = data_1cc6e88.m0 + m1920;
    float t2 = data_16afa04.m0;
    m1920 = s0_2;
    if (!(s0_2 >= t2)) {
        return;
    }
    mff0.sub_02d7140(7);
}
}

namespace at_2dff70 {
struct C_2dff70;
struct C_2dff70_1;
struct C_2dff70_2;
struct C_2dff70 {
    void f_2dff70();
    char _0[0x1400];
    C_2dff70_1* m1400;
    char _1408[0x18];
    C_2dff70_2* m1420;
};
struct C_2dff70_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_2dff70_2 {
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
};
void C_2dff70::f_2dff70() {
    m1400->m1c4 = 1;
    m1420->v30();
}
}

namespace at_2dff90 {
struct C_2dff90;
struct C_2dff90_1;
struct C_2dff90 {
    void f_2dff90();
    char _0[0x1400];
    C_2dff90_1* m1400;
    char _1408[0x518];
    unsigned m1920;
};
struct C_2dff90_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_2dff90::f_2dff90() {
    m1400->m1c4 = 0;
    m1920 = 0;
}
}

namespace at_2dffa0 {
struct C_2dffa0_2;
struct C_2dffa0;
struct C_2dffa0_1;
struct C_2dffa0_2 {
    void sub_02d7140(unsigned);
};
struct C_2dffa0 {
    void f_2dffa0();
    char _0[0xff0];
    C_2dffa0_2 mff0;
    char _ff1[0x92f];
    float m1920;
};
struct C_2dffa0_1 {
    float m0;
};
extern C_2dffa0_1 data_1cc6e88;
void C_2dffa0::f_2dffa0() {
    float s0_2 = data_1cc6e88.m0 + m1920;
    m1920 = s0_2;
    if (!(s0_2 >= 0.0f)) {
        return;
    }
    mff0.sub_02d7140(8);
}
}

namespace at_2dffd0 {
struct C_2dffd0;
struct C_2dffd0_1;
struct C_2dffd0 {
    void f_2dffd0();
    char _0[0x1400];
    C_2dffd0_1* m1400;
};
struct C_2dffd0_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_2dffd0::f_2dffd0() {
    m1400->m1c4 = 1;
}
}

}
// family 0x02d54c0 _ZN3per9at_2d54c08C_2d54c08f_2d54c0Ev
// family 0x02d59d0 _ZN3per9at_2d59d08C_2d59d08f_2d59d0Ev
// family 0x02d6990 _ZN3per9at_2d69908C_2d69908f_2d6990EPvPNS0_10C_2d6990_1E
// family 0x02d7700 _ZN3per9at_2d77008C_2d77008f_2d7700Ev
// family 0x02d77a0 _ZN3per9at_2d77a08C_2d77a08f_2d77a0Ev
// family 0x02d77c0 _ZN3per9at_2d77c08f_2d77c0EPNS0_10C_2d77c0_2E
// family 0x02d7910 _ZN3per9at_2d79108C_2d79108f_2d7910Ev
// family 0x02d79c0 _ZN3per9at_2d79c08C_2d79c08f_2d79c0Ev
// family 0x02d7a60 _ZN3per9at_2d7a608C_2d7a608f_2d7a60Ev
// family 0x02d8060 _ZN3per9at_2d80608C_2d80608f_2d8060Ev
// family 0x02d8510 _ZN3per9at_2d85108C_2d85108f_2d8510Ev
// family 0x02dbe50 _ZN3per9at_2dbe508C_2dbe508f_2dbe50Ev
// family 0x02dede0 _ZN3per9at_2dede08C_2dede08f_2dede0Ev
// family 0x02defb0 _ZN3per9at_2defb08C_2defb08f_2defb0Ev
// family 0x02defd0 _ZN3per9at_2defd08C_2defd08f_2defd0Ev
// family 0x02df2a0 _ZN3per9at_2df2a08C_2df2a08f_2df2a0Ev
// family 0x02df560 _ZN3per9at_2df5608C_2df5608f_2df560Ev
// family 0x02df5b0 _ZN3per9at_2df5b08C_2df5b08f_2df5b0Ev
// family 0x02dfac0 _ZN3per9at_2dfac08C_2dfac08f_2dfac0Ev
// family 0x02dfb20 _ZN3per9at_2dfb208C_2dfb208f_2dfb20Ev
// family 0x02dfb60 _ZN3per9at_2dfb608C_2dfb608f_2dfb60Ev
// family 0x02dfd50 _ZN3per9at_2dfd508C_2dfd508f_2dfd50Ev
// family 0x02dff30 _ZN3per9at_2dff308C_2dff308f_2dff30Ev
// family 0x02dff70 _ZN3per9at_2dff708C_2dff708f_2dff70Ev
// family 0x02dff90 _ZN3per9at_2dff908C_2dff908f_2dff90Ev
// family 0x02dffa0 _ZN3per9at_2dffa08C_2dffa08f_2dffa0Ev
// family 0x02dffd0 _ZN3per9at_2dffd08C_2dffd08f_2dffd0Ev
