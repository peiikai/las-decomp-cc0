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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_5a2670 {
struct C_5a2670;
struct C_5a2670_1;
struct C_5a2670_2;
struct C_5a2670 {
    void sub_001de40() noexcept;
    void f_5a2670() noexcept;
    char _0[0x1420];
    C_5a2670_1* m1420;
    C_5a2670_1* m1428;
};
struct C_5a2670_1 {
    C_5a2670_2* m0;
};
struct C_5a2670_2 {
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
void C_5a2670::f_5a2670() noexcept {
    C_5a2670_1* x20_1 = m1420;
    C_5a2670_1* x21_1 = m1428;
    while (x20_1 != x21_1) {
        x20_1->m0->v8();
        x20_1 = x20_1 + 1;
    }
    sub_001de40();
}
}

namespace at_5a2e10 {
struct C_5a2e10;
struct C_5a2e10_1;
struct C_5a2e10_2;
struct C_5a2e10_3;
struct C_5a2e10_4;
struct C_5a2e10 {
    bool sub_059dd90(void*, void*, unsigned);
    bool f_5a2e10(void* x1, void* x2);
    char _0[0xff0];
    C_5a2e10_3* mff0;
    char _ff8[0x418];
    C_5a2e10_4* m1410;
    char _1418[0x8];
    C_5a2e10_1* m1420;
    C_5a2e10_1* m1428;
};
struct C_5a2e10_1 {
    C_5a2e10_2* m0;
};
struct C_5a2e10_2 {
    void sub_05a2ed0();
};
struct C_5a2e10_3 {
    void sub_0e3e830();
};
struct C_5a2e10_4 {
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
    virtual unsigned v17(void*, void*);
};
bool C_5a2e10::f_5a2e10(void* x1, void* x2) {
    unsigned x21_1 = m1410->v17(x1, x2);
    bool x0_4 = sub_059dd90(x1, x2, 0);
    if (x0_4 && (int)x21_1 > (int)(*(unsigned (***)(void*))m1410)[17]((void*)m1410)) {
        C_5a2e10_1* x22_2 = m1420;
        C_5a2e10_1* x23_1 = m1428;
        if (x22_2 != x23_1) {
            do {
                C_5a2e10_2* x0_7 = x22_2->m0;
                x22_2 = x22_2 + 1;
                x0_7->sub_05a2ed0();
            } while (x23_1 != x22_2);
        }
        if ((int)x21_1 > (int)(*(unsigned (***)(void*))m1410)[17]((void*)m1410)) {
            mff0->sub_0e3e830();
        }
    }
    return (bool)(x0_4 & 1);
}
}

namespace at_5a2ed0 {
struct C_5a2ed0;
struct C_5a2ed0_1;
struct C_5a2ed0 {
    void f_5a2ed0();
    char _0[0x48];
    C_5a2ed0_1* m48;
    void* m50;
};
struct C_5a2ed0_1 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_5a2ed0::f_5a2ed0() {
    C_5a2ed0_1* x8_1 = m48;
    void* x20_1 = m50;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m48->sub_00e84b0(0, 0);
}
}

namespace at_5a3d50 {
struct C_5a3d50;
struct C_5a3d50_1;
struct C_5a3d50_2;
struct C_5a3d50_4;
struct C_5a3d50_5;
struct C_5a3d50_3;
struct C_5a3d50 {
    C_5a3d50_1 f_5a3d50();
    char _0[0x8];
    C_5a3d50_2* m8;
};
struct C_5a3d50_1 {
    C_5a3d50_1() {}
    C_5a3d50_1(const C_5a3d50_1&);
    void* m0;
};
struct C_5a3d50_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0xba9];
    unsigned char mbed;
    char _bee[0x41f];
    unsigned char m100d;
    char _100e[0x412];
    unsigned long m1420;
    unsigned long m1428;
};
struct C_5a3d50_4 {
};
struct C_5a3d50_5 {
};
struct C_5a3d50_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*);
    char _8[0x68];
    C_5a3d50_4 m70;
    char _71[0x1f];
    C_5a3d50_5 m90;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
C_5a3d50_1 C_5a3d50::f_5a3d50() {
    C_5a3d50_1 result;
    C_5a3d50_1* x8 = &result;
    C_5a3d50_2* x9_1 = m8;
    if ((x9_1->m40 & 1073742359) != 535 || x9_1->m100d != 14 || (x9_1->mbed & 254) != 2) {
        x8->m0 = nullptr;
        return result;
    }
    unsigned long x11_3 = x9_1->m1428;
    unsigned long x10_7 = x9_1->m1420;
    unsigned long x11_4 = x11_3 - x10_7;
    if ((long)x11_4 >= 9) {
        C_5a3d50_1* x19_1 = x8;
        unsigned long x22_1 = (x11_4 >> 3) - 2;
        do {
            C_5a3d50_3* x0_1 = *(C_5a3d50_3**)((char*)x10_7 + (x22_1 << 3));
            x0_1->v4(&x0_1->m70, &x0_1->m90);
            unsigned long t5 = x22_1;
            x22_1 = t5 - 1;
            x8 = x19_1;
            if ((long)t5 >= 1) {
                unsigned long x8_5 = x9_1->m1428;
                x10_7 = x9_1->m1420;
                if ((long)(x8_5 - x10_7) >> 3 <= x22_1) {
                    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&x9_1->m1420);
                    return result;
                }
                continue;
            }
            break;
        } while (1);
        x8->m0 = nullptr;
        return result;
    }
    x8->m0 = nullptr;
    return result;
}
}

namespace at_5a9ff0 {
struct C_5a9ff0_3;
struct C_5a9ff0;
struct C_5a9ff0_1;
struct C_5a9ff0_2;
struct C_5a9ff0_3 {
    void sub_05a2f90(unsigned);
};
struct C_5a9ff0 {
    void f_5a9ff0();
    char _0[0x1000];
    C_5a9ff0_3 m1000;
    char _1001[0x7];
    unsigned m1008;
    char _100c[0x414];
    C_5a9ff0_1* m1420;
    C_5a9ff0_1* m1428;
};
struct C_5a9ff0_1 {
    C_5a9ff0_2* m0;
};
struct C_5a9ff0_2 {
    char _0[0xa0];
    V4 ma0;
};
void C_5a9ff0::f_5a9ff0() {
    C_5a9ff0_1* x8_1 = m1420;
    C_5a9ff0_1* x9_1 = m1428;
    if (x8_1 != x9_1) {
        unsigned long x10_2 = (unsigned long)(x9_1 - 1) - (unsigned long)x8_1;
        if (!(x10_2 >> 3 & 1)) {
            C_5a9ff0_2* x11_1 = x8_1->m0;
            x8_1 = x8_1 + 1;
            x11_1->ma0 = vMul(x11_1->ma0, vMake(0.5f, 0.5f, 0.5f, 0.5f));
        }
        if (x10_2 >= 8) {
            V4 q0_3 = vMake(0.5f, 0.5f, 0.5f, 0.5f);
            do {
                C_5a9ff0_2* x10_3 = x8_1->m0;
                x10_3->ma0 = vMul(x10_3->ma0, q0_3);
                C_5a9ff0_2* x10_4 = x8_1[1].m0;
                x8_1 = x8_1 + 2;
                x10_4->ma0 = vMul(x10_4->ma0, q0_3);
            } while (x8_1 != x9_1);
        }
    }
    if (m1008 < 30) {
        return;
    }
    m1000.sub_05a2f90(4);
}
}

namespace at_5aa6e0 {
struct C_5aa6e0_1;
struct C_5aa6e0;
struct C_5aa6e0_1 {
    void sub_05a2f90(unsigned);
};
struct C_5aa6e0 {
    void f_5aa6e0();
    char _0[0x1000];
    C_5aa6e0_1 m1000;
    char _1001[0x453];
    float m1454;
    float m1458;
};
void C_5aa6e0::f_5aa6e0() {
    float s1_1 = m1458;
    float s0_1 = m1454;
    float s3_1 = 0.03333299979567528f;
    float s2_1 = s1_1 - s0_1;
    if (!(s2_1 > s3_1)) {
        s3_1 = -0.03333299979567528f;
        if (s2_1 < s3_1) {
            m1454 = s0_1 + s3_1;
            return;
        }
        m1454 = s1_1;
        m1000.sub_05a2f90(0);
        return;
    }
    m1454 = s0_1 + s3_1;
}
}

namespace at_5ab4e0 {
struct C_5ab4e0;
struct C_5ab4e0_1;
struct C_5ab4e0_2;
struct C_5ab4e0 {
    void f_5ab4e0(void* x1);
    char _0[0xb0];
    C_5ab4e0_2* mb0;
};
struct C_5ab4e0_1 {
    void sub_0fb6e00(void*);
};
struct C_5ab4e0_2 {
    char _0[0x80];
    C_5ab4e0_1* m80;
};
void C_5ab4e0::f_5ab4e0(void* x1) {
    C_5ab4e0_1* x0_1 = mb0->m80;
    if (x0_1) {
        x0_1->sub_0fb6e00(x1);
        return;
    }
}
}

namespace at_5ab520 {
struct C_5ab520;
struct C_5ab520_1;
struct C_5ab520_2;
struct C_5ab520_3;
struct C_5ab520_4;
struct C_5ab520_5;
struct C_5ab520 {
    void f_5ab520(C_5ab520_3* x1, C_5ab520_4* x2);
    char _0[0xb0];
    C_5ab520_5* mb0;
};
struct C_5ab520_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_5ab520_2 {
    void sub_0fb68e0(void*);
};
struct C_5ab520_3 {
    void* m0;
    void* m8;
};
struct C_5ab520_4 {
    void* m0;
    void* m8;
};
struct C_5ab520_5 {
    char _0[0x80];
    C_5ab520_2* m80;
};
void C_5ab520::f_5ab520(C_5ab520_3* x1, C_5ab520_4* x2) {
    C_5ab520_1 fr0;
    fr0.m8 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m18 = x2->m8;
    fr0.m10 = x2->m0;
    void* x8_7 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m20 = *(void**)&nn::util::Vector3f::ConstantOne;
    fr0.m28 = x8_7;
    C_5ab520_2* x0_1 = mb0->m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&fr0);
    }
}
}

namespace at_5ab590 {
struct C_5ab590;
struct C_5ab590_2;
struct C_5ab590_1;
struct C_5ab590 {
    void* f_5ab590();
    char _0[0xb0];
    C_5ab590_1* mb0;
};
struct C_5ab590_2 {
};
struct C_5ab590_1 {
    char _0[0x2a8];
    C_5ab590_2 m2a8;
};
void* C_5ab590::f_5ab590() {
    return &mb0->m2a8;
}
}

namespace at_5ab5a0 {
struct C_5ab5a0;
struct C_5ab5a0_1;
struct C_5ab5a0_2;
struct C_5ab5a0 {
    C_5ab5a0_1 f_5ab5a0();
    char _0[0xb0];
    C_5ab5a0_2* mb0;
};
struct C_5ab5a0_1 {
    C_5ab5a0_1() {}
    C_5ab5a0_1(const C_5ab5a0_1&);
    void* m0;
    Owner* m8;
};
struct C_5ab5a0_2 {
    char _0[0x2b8];
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
C_5ab5a0_1 C_5ab5a0::f_5ab5a0() {
    C_5ab5a0_1 result;
    C_5ab5a0_2* x21_1 = mb0;
    void* x8_1 = x21_1->m2c8;
    Owner* x20_1 = x21_1->m2d0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        result.m0 = x21_1->m2c8;
        Owner* x8_5 = x21_1->m2d0;
        result.m8 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
    } else {
        result.m0 = x21_1->m2b8;
        Owner* x8_10 = x21_1->m2c0;
        result.m8 = x8_10;
        if (x8_10) {
            x8_10->__add_shared();
        }
    }
    return result;
}
}

namespace at_5ab6a0 {
struct C_5ab6a0;
struct C_5ab6a0_1;
struct C_5ab6a0 {
    void f_5ab6a0();
    char _0[0xb0];
    C_5ab6a0_1* mb0;
    Owner* mb8;
};
struct C_5ab6a0_1 {
    void sub_0fac040();
};
void C_5ab6a0::f_5ab6a0() {
    C_5ab6a0_1* x0_1 = mb0;
    if (x0_1) {
        x0_1->sub_0fac040();
    }
    mb0 = nullptr;
    Owner* x19_1 = mb8;
    mb8 = nullptr;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_5ab710 {
struct C_5ab710;
struct C_5ab710_1;
struct C_5ab710_2;
struct C_5ab710 {
    C_5ab710_1 f_5ab710();
    char _0[0xb0];
    C_5ab710_2* mb0;
};
struct C_5ab710_1 {
    C_5ab710_1() {}
    C_5ab710_1(const C_5ab710_1&);
    void* m0;
    Owner* m8;
};
struct C_5ab710_2 {
    char _0[0x2d8];
    void* m2d8;
    Owner* m2e0;
};
C_5ab710_1 C_5ab710::f_5ab710() {
    C_5ab710_1 result;
    C_5ab710_2* x9_1 = mb0;
    void* x10_1 = x9_1->m2d8;
    Owner* x9_2 = x9_1->m2e0;
    result.m0 = x10_1;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_5ab740 {
struct C_5ab740;
struct C_5ab740_1;
struct C_5ab740_2;
struct C_5ab740 {
    C_5ab740_1 f_5ab740();
    char _0[0xb0];
    C_5ab740_2* mb0;
};
struct C_5ab740_1 {
    C_5ab740_1() {}
    C_5ab740_1(const C_5ab740_1&);
    void* m0;
    Owner* m8;
};
struct C_5ab740_2 {
    char _0[0x2e8];
    void* m2e8;
    Owner* m2f0;
};
C_5ab740_1 C_5ab740::f_5ab740() {
    C_5ab740_1 result;
    C_5ab740_2* x9_1 = mb0;
    void* x10_1 = x9_1->m2e8;
    Owner* x9_2 = x9_1->m2f0;
    result.m0 = x10_1;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_5ab780 {
struct C_5ab780;
struct C_5ab780_1;
struct C_5ab780 {
    void f_5ab780(void* x1);
    char _0[0x8];
    C_5ab780_1* m8;
    void* m10;
    C_5ab780_1* m18;
    void* m20;
};
struct C_5ab780_1 {
    void sub_0fb6e00(void*);
};
void C_5ab780::f_5ab780(void* x1) {
    C_5ab780_1* x0_1;
    C_5ab780_1* x8_1 = m8;
    void* x21_1 = m10;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        x0_1 = m8;
        x0_1->sub_0fb6e00(x1);
        return;
    }
    C_5ab780_1* x8_6 = m18;
    void* x21_2 = m20;
    if (!isAlive(Copy((const void*)x8_6, (Owner*)x21_2))) {
        return;
    }
    x0_1 = m18;
    x0_1->sub_0fb6e00(x1);
}
}

namespace at_5abce0 {
struct C_5abce0 {
    void f_5abce0();
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
};
void C_5abce0::f_5abce0() {
    Owner* x20_1 = m10;
    m8 = nullptr;
    m10 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m20;
    m18 = nullptr;
    m20 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m30;
    m28 = nullptr;
    m30 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m40;
    m38 = nullptr;
    m40 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m50;
    m48 = nullptr;
    m50 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m60;
    m58 = nullptr;
    m60 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
}
}

namespace at_5abe80 {
struct C_5abe80;
struct C_5abe80_1;
struct C_5abe80 {
    C_5abe80_1 f_5abe80();
    char _0[0x28];
    void* m28;
    Owner* m30;
};
struct C_5abe80_1 {
    C_5abe80_1() {}
    C_5abe80_1(const C_5abe80_1&);
    void* m0;
    Owner* m8;
};
C_5abe80_1 C_5abe80::f_5abe80() {
    C_5abe80_1 result;
    result.m0 = m28;
    Owner* x9_2 = m30;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_5abeb0 {
struct C_5abeb0;
struct C_5abeb0_1;
struct C_5abeb0 {
    C_5abeb0_1 f_5abeb0();
    char _0[0x38];
    void* m38;
    Owner* m40;
};
struct C_5abeb0_1 {
    C_5abeb0_1() {}
    C_5abeb0_1(const C_5abeb0_1&);
    void* m0;
    Owner* m8;
};
C_5abeb0_1 C_5abeb0::f_5abeb0() {
    C_5abeb0_1 result;
    result.m0 = m38;
    Owner* x9_2 = m40;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_5abf50 {
struct C_5abf50_0;
struct C_5abf50_1;
struct C_5abf50_0 {
    char _0[0x80];
    C_5abf50_1* m80;
};
struct C_5abf50_1 {
    void sub_05abf60();
};
void f_5abf50(void* x0, C_5abf50_0* x1) {
    x1->m80->sub_05abf60();
}
}

namespace at_5abf60 {
struct C_5abf60_0;
struct C_5abf60_1;
struct C_5abf60_0 {
    V4 m0;
};
struct C_5abf60_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5abf60_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_5abf60_0 data_1cc6e10;
V4 f_5abf60(C_5abf60_1* x0) noexcept {
    C_5abf60_0* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return vAdd(x8_2->m0, vMake(0.0f, 0.20000000298023224f, 0.0f, 0.0f));
}
}

namespace at_5ac050 {
struct C_5ac050;
struct C_5ac050_1;
struct C_5ac050_2;
struct C_5ac050_3;
struct C_5ac050_4;
struct C_5ac050_5;
struct C_5ac050_6;
struct C_5ac050_7;
struct C_5ac050_8;
struct C_5ac050_9;
struct C_5ac050 {
    void f_5ac050();
    char _0[0x8];
    C_5ac050_2* m8;
};
struct C_5ac050_1 {
    unsigned long m0;
    void* m8;
};
struct C_5ac050_2 {
    char _0[0x1420];
    C_5ac050_3* m1420;
    C_5ac050_3* m1428;
};
struct C_5ac050_3 {
    C_5ac050_4* m0;
};
struct C_5ac050_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual C_5ac050_5* v6();
};
struct C_5ac050_5 {
    C_5ac050_6* m0;
    Owner* m8;
};
struct C_5ac050_6 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21(unsigned);
    virtual void v22();
    virtual unsigned v23();
    virtual C_5ac050_8* v24(unsigned);
};
struct C_5ac050_7 {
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
    virtual Pair v23();
};
struct C_5ac050_8 {
    C_5ac050_9* m0;
};
struct C_5ac050_9 {
    char _0[0x18];
    C_5ac050_7* m18;
};
void C_5ac050::f_5ac050() {
    C_5ac050_1 fr0;
    C_5ac050_2* x8_1 = m8;
    C_5ac050_3* x22_1 = x8_1->m1420;
    C_5ac050_3* x23_1 = x8_1->m1428;
    while (x22_1 != x23_1) {
        C_5ac050_4* x0_1 = x22_1->m0;
        C_5ac050_5* x0_2 = x0_1->v6();
        C_5ac050_6* x8_4 = x0_2->m0;
        Owner* x19_1 = x0_2->m8;
        if (isAlive(Copy((const void*)x8_4, (Owner*)x19_1))) {
            C_5ac050_4* x0_3 = x22_1->m0;
            C_5ac050_6* x0_5 = x0_3->v6()->m0;
            x0_5->v21(1);
            C_5ac050_4* x0_6 = x22_1->m0;
            C_5ac050_5* x0_7 = x0_6->v6();
            C_5ac050_6* x20_2 = x0_7->m0;
            Owner* x19_2 = x0_7->m8;
            if (x19_2) {
                x19_2->__add_shared();
            }
            if (x20_2 && x20_2->v23() != 0) {
                C_5ac050_7* x0_12 = x20_2->v24(0)->m0->m18;
                Pair pr6;
                [&]() INLINE noexcept { pr6 = x0_12->v23(); }();
                unsigned long x0_13 = pairA(pr6);
                fr0.m0 = x0_13;
                fr0.m8 = (void*)pairB(pr6);
                *(unsigned*)&fr0 = (unsigned)x0_13 & 0xffbfffff;
                x20_2->v19(0, &fr0);
                if (x20_2->v23() >= 2) {
                    unsigned x21_1 = 1;
                    do {
                        C_5ac050_7* x0_19 = x20_2->v24(x21_1)->m0->m18;
                        Pair pr8;
                        [&]() INLINE noexcept { pr8 = x0_19->v23(); }();
                        unsigned long x0_20 = pairA(pr8);
                        fr0.m0 = x0_20;
                        fr0.m8 = (void*)pairB(pr8);
                        *(unsigned*)&fr0 = (unsigned)x0_20 & 0xffbfffff;
                        x20_2->v19(x21_1, &fr0);
                        x21_1 = x21_1 + 1;
                    } while (x21_1 < x20_2->v23());
                }
            }
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
        x22_1 = x22_1 + 1;
    }
}
}

namespace at_5ac340 {
struct C_5ac340;
struct C_5ac340_1;
struct C_5ac340_2;
struct C_5ac340_3;
struct C_5ac340_4;
struct C_5ac340_5;
struct C_5ac340_6;
struct C_5ac340_7;
struct C_5ac340_8;
struct C_5ac340_9;
struct C_5ac340 {
    void f_5ac340();
    char _0[0x8];
    C_5ac340_2* m8;
};
struct C_5ac340_1 {
    unsigned long m0;
    void* m8;
};
struct C_5ac340_2 {
    char _0[0x1420];
    C_5ac340_3* m1420;
    C_5ac340_3* m1428;
};
struct C_5ac340_3 {
    C_5ac340_4* m0;
};
struct C_5ac340_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual C_5ac340_5* v6();
};
struct C_5ac340_5 {
    C_5ac340_6* m0;
    Owner* m8;
};
struct C_5ac340_6 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21(unsigned);
    virtual void v22();
    virtual unsigned v23();
    virtual C_5ac340_8* v24(unsigned);
};
struct C_5ac340_7 {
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
    virtual Pair v23();
};
struct C_5ac340_8 {
    C_5ac340_9* m0;
};
struct C_5ac340_9 {
    char _0[0x18];
    C_5ac340_7* m18;
};
void C_5ac340::f_5ac340() {
    C_5ac340_1 fr0;
    C_5ac340_2* x8_1 = m8;
    C_5ac340_3* x22_1 = x8_1->m1420;
    C_5ac340_3* x23_1 = x8_1->m1428;
    while (x22_1 != x23_1) {
        C_5ac340_4* x0_1 = x22_1->m0;
        C_5ac340_5* x0_2 = x0_1->v6();
        C_5ac340_6* x8_4 = x0_2->m0;
        Owner* x19_1 = x0_2->m8;
        if (isAlive(Copy((const void*)x8_4, (Owner*)x19_1))) {
            C_5ac340_4* x0_3 = x22_1->m0;
            C_5ac340_6* x0_5 = x0_3->v6()->m0;
            x0_5->v21(1);
            C_5ac340_4* x0_6 = x22_1->m0;
            C_5ac340_5* x0_7 = x0_6->v6();
            C_5ac340_6* x20_2 = x0_7->m0;
            Owner* x19_2 = x0_7->m8;
            if (x19_2) {
                x19_2->__add_shared();
            }
            if (x20_2 && x20_2->v23() != 0) {
                C_5ac340_7* x0_12 = x20_2->v24(0)->m0->m18;
                Pair pr6;
                [&]() INLINE noexcept { pr6 = x0_12->v23(); }();
                unsigned long x0_13 = pairA(pr6);
                fr0.m0 = x0_13;
                fr0.m8 = (void*)pairB(pr6);
                *(unsigned*)&fr0 = (unsigned)x0_13 | 4194304;
                x20_2->v19(0, &fr0);
                if (x20_2->v23() >= 2) {
                    unsigned x21_1 = 1;
                    do {
                        C_5ac340_7* x0_19 = x20_2->v24(x21_1)->m0->m18;
                        Pair pr8;
                        [&]() INLINE noexcept { pr8 = x0_19->v23(); }();
                        unsigned long x0_20 = pairA(pr8);
                        fr0.m0 = x0_20;
                        fr0.m8 = (void*)pairB(pr8);
                        *(unsigned*)&fr0 = (unsigned)x0_20 | 4194304;
                        x20_2->v19(x21_1, &fr0);
                        x21_1 = x21_1 + 1;
                    } while (x21_1 < x20_2->v23());
                }
            }
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
        x22_1 = x22_1 + 1;
    }
}
}

namespace at_5aca30 {
struct C_5aca30;
struct C_5aca30_1;
struct C_5aca30_2;
struct C_5aca30_3;
struct C_5aca30_4;
struct C_5aca30_5;
struct C_5aca30 {
    void f_5aca30();
    char _0[0x28];
    C_5aca30_3* m28;
    char _30[0x130];
    C_5aca30_1* m160;
    Owner* m168;
};
struct C_5aca30_1 {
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
    virtual float v10();
};
struct C_5aca30_2 {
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
    virtual void v12(float);
};
struct C_5aca30_3 {
    float sub_1055830(unsigned, void*, float);
    char _0[0xa0];
    C_5aca30_5* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_5aca30_4 {
    C_5aca30_1* m0;
    Owner* m8;
};
struct C_5aca30_5 {
    char _0[0x10];
    C_5aca30_2* m10;
};
void C_5aca30::f_5aca30() {
    C_5aca30_1* x0_1;
    C_5aca30_2* x0_3;
    Owner* x19_1;
    C_5aca30_3* x21_1;
    C_5aca30_3* x8_3;
    C_5aca30_4 fr0;
    x21_1 = m28;
    x0_1 = m160;
    x19_1 = m168;
    fr0.m0 = x0_1;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        x0_1 = m160;
    }
    {
    auto c6_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x21_1->sub_1055830(2, &fr0, x0_1->v10());
    c6.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x8_3 = m28;
    if ((int)x8_3->mb8 >= 3) {
        x0_3 = x8_3->ma0->m10;
        if (x0_3) {
            x0_3->v12(-1.0f);
        }
    }
}
}

namespace at_5ad060 {
struct C_5ad060;
struct C_5ad060_1;
struct C_5ad060_2;
struct C_5ad060 {
    void f_5ad060();
    char _0[0x58];
    C_5ad060_1* m58;
    char _60[0x50];
    void* mb0;
    Owner* mb8;
};
struct C_5ad060_1 {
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
};
struct C_5ad060_2 {
    void* m0;
    Owner* m8;
};
void C_5ad060::f_5ad060() {
    C_5ad060_1* x0_1;
    Owner* x19_1;
    Owner* x8_2;
    C_5ad060_2 fr0;
    x0_1 = m58;
    x8_2 = mb8;
    fr0.m0 = mb0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_5ad140 {
struct C_5ad140;
struct C_5ad140_1;
struct C_5ad140_2;
struct C_5ad140_3;
struct C_5ad140_4;
struct C_5ad140 {
    void f_5ad140();
    char _0[0x28];
    C_5ad140_1* m28;
    char _30[0x130];
    void* m160;
    Owner* m168;
};
struct C_5ad140_1 {
    float sub_1055830(unsigned, void*, float);
    char _0[0xa0];
    C_5ad140_4* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_5ad140_2 {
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
    virtual void v12(float);
};
struct C_5ad140_3 {
    void* m0;
    Owner* m8;
};
struct C_5ad140_4 {
    char _0[0x10];
    C_5ad140_2* m10;
};
void C_5ad140::f_5ad140() {
    C_5ad140_1* x0_1;
    C_5ad140_2* x0_2;
    Owner* x19_1;
    C_5ad140_1* x8_2;
    C_5ad140_3 fr0;
    x0_1 = m28;
    x19_1 = m168;
    fr0.m0 = m160;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c6_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1->sub_1055830(2, &fr0, 0.0f);
    c6.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x8_2 = m28;
    if ((int)x8_2->mb8 >= 3) {
        x0_2 = x8_2->ma0->m10;
        if (x0_2) {
            x0_2->v12(1.0f);
        }
    }
}
}

namespace at_5ad730 {
struct C_5ad730;
struct C_5ad730_1;
struct C_5ad730_2;
struct C_5ad730 {
    void f_5ad730();
    char _0[0x58];
    C_5ad730_1* m58;
    char _60[0x60];
    void* mc0;
    Owner* mc8;
};
struct C_5ad730_1 {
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
    virtual unsigned v19(void*);
};
struct C_5ad730_2 {
    void* m0;
    Owner* m8;
};
void C_5ad730::f_5ad730() {
    C_5ad730_1* x0_3;
    Owner* x19_2;
    Owner* x8_4;
    C_5ad730_2 fr0;
    if (!(m58->v19(mc0) >> 0 & 1)) {
        x0_3 = m58;
        fr0.m0 = mc0;
        x8_4 = mc8;
        fr0.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_5ad830 {
struct C_5ad830;
struct C_5ad830_1;
struct C_5ad830_2;
struct C_5ad830 {
    void f_5ad830();
    char _0[0x58];
    C_5ad830_1* m58;
    char _60[0x70];
    void* md0;
    Owner* md8;
};
struct C_5ad830_1 {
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
};
struct C_5ad830_2 {
    void* m0;
    Owner* m8;
};
void C_5ad830::f_5ad830() {
    C_5ad830_1* x0_1;
    Owner* x19_1;
    Owner* x8_2;
    C_5ad830_2 fr0;
    x0_1 = m58;
    x8_2 = md8;
    fr0.m0 = md0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_5adeb0 {
struct C_5adeb0;
struct C_5adeb0_1;
struct C_5adeb0 {
    Two f_5adeb0(void* x1, void* x2);
    C_5adeb0_1* m0;
    Owner* m8;
};
struct C_5adeb0_1 {
    Two sub_059da40(void*, void*);
};
Two C_5adeb0::f_5adeb0(void* x1, void* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_5adeb0_1* x0_3;
    Two x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        new ((void*)&x20_2) Two(x0_3->sub_059da40(x1, x2));
        cw.on = false;
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_5ae970 {
struct C_5ae970;
struct C_5ae970_1;
struct C_5ae970 {
    void f_5ae970();
    char _0[0x8];
    C_5ae970_1* m8;
    Owner* m10;
};
struct C_5ae970_1 {
    char _0[0x1464];
    unsigned char m1464;
};
void C_5ae970::f_5ae970() {
    Owner* x0_2;
    C_5ae970_1* x21_1;
    Owner* x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m8;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
        x21_1->m1464 = 1;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

}
// family 0x05a2670 _ZN3per9at_5a26708C_5a26708f_5a2670Ev
// family 0x05a2e10 _ZN3per9at_5a2e108C_5a2e108f_5a2e10EPvS2_
// family 0x05a2ed0 _ZN3per9at_5a2ed08C_5a2ed08f_5a2ed0Ev
// family 0x05a3d50 _ZN3per9at_5a3d508C_5a3d508f_5a3d50Ev
// family 0x05a9ff0 _ZN3per9at_5a9ff08C_5a9ff08f_5a9ff0Ev
// family 0x05aa6e0 _ZN3per9at_5aa6e08C_5aa6e08f_5aa6e0Ev
// family 0x05ab4e0 _ZN3per9at_5ab4e08C_5ab4e08f_5ab4e0EPv
// family 0x05ab520 _ZN3per9at_5ab5208C_5ab5208f_5ab520EPNS0_10C_5ab520_3EPNS0_10C_5ab520_4E
// family 0x05ab590 _ZN3per9at_5ab5908C_5ab5908f_5ab590Ev
// family 0x05ab5a0 _ZN3per9at_5ab5a08C_5ab5a08f_5ab5a0Ev
// family 0x05ab6a0 _ZN3per9at_5ab6a08C_5ab6a08f_5ab6a0Ev
// family 0x05ab710 _ZN3per9at_5ab7108C_5ab7108f_5ab710Ev
// family 0x05ab740 _ZN3per9at_5ab7408C_5ab7408f_5ab740Ev
// family 0x05ab780 _ZN3per9at_5ab7808C_5ab7808f_5ab780EPv
// family 0x05abce0 _ZN3per9at_5abce08C_5abce08f_5abce0Ev
// family 0x05abe80 _ZN3per9at_5abe808C_5abe808f_5abe80Ev
// family 0x05abeb0 _ZN3per9at_5abeb08C_5abeb08f_5abeb0Ev
// family 0x05abf50 _ZN3per9at_5abf508f_5abf50EPvPNS0_10C_5abf50_0E
// family 0x05abf60 _ZN3per9at_5abf608f_5abf60EPNS0_10C_5abf60_1E
// family 0x05ac050 _ZN3per9at_5ac0508C_5ac0508f_5ac050Ev
// family 0x05ac340 _ZN3per9at_5ac3408C_5ac3408f_5ac340Ev
// family 0x05aca30 _ZN3per9at_5aca308C_5aca308f_5aca30Ev
// family 0x05ad060 _ZN3per9at_5ad0608C_5ad0608f_5ad060Ev
// family 0x05ad140 _ZN3per9at_5ad1408C_5ad1408f_5ad140Ev
// family 0x05ad730 _ZN3per9at_5ad7308C_5ad7308f_5ad730Ev
// family 0x05ad830 _ZN3per9at_5ad8308C_5ad8308f_5ad830Ev
// family 0x05adeb0 _ZN3per9at_5adeb08C_5adeb08f_5adeb0EPvS2_
// family 0x05ae970 _ZN3per9at_5ae9708C_5ae9708f_5ae970Ev
