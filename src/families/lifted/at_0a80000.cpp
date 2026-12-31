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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_a80530 {
struct C_a80530 {
    void sub_001de40();
    void f_a80530();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
};
void C_a80530::f_a80530() {
    Owner* x20_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_a80ac0 {
struct C_a80ac0 {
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
    void f_a80ac0();
    char _8[0x2c0];
    unsigned char m2c8;
};
void C_a80ac0::f_a80ac0() {
    if (m2c8 != 0) {
        v25();
        return;
    }
}
}

namespace at_a80ae0 {
struct C_a80ae0 {
    void sub_001e7d0();
    void f_a80ae0();
    char _0[0x2c8];
    unsigned char m2c8;
};
void C_a80ae0::f_a80ae0() {
    m2c8 = 1;
    sub_001e7d0();
}
}

namespace at_a80af0 {
struct C_a80af0;
struct C_a80af0_1;
struct C_a80af0_2;
struct C_a80af0 {
    void sub_0fa8f20(void*);
    void f_a80af0();
    char _0[0x40];
    unsigned m40;
    char _44[0x284];
    unsigned char m2c8;
};
struct C_a80af0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_a80af0_2 {
    void* m0;
    char _8[0x18];
    C_a80af0_1* m20;
    char _28[0x8];
};
extern char data_1b51180;
void C_a80af0::f_a80af0() {
    C_a80af0_1* x0_1p;
    C_a80af0_2 fr0;
    m40 = m40 | 1792;
    fr0.m0 = &data_1b51180;
    fr0.m20 = (C_a80af0_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_a80af0_1* x0_3e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3e) {
            x0_3e->v4();
        } else {
            if (x0_3e) {
                x0_3e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0fa8f20(&fr0);
    c4.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m2c8 = 0;
}
}

namespace at_a816b0 {
struct C_a816b0;
struct C_a816b0_1;
struct C_a816b0_2;
struct C_a816b0 {
    void sub_0943e90(void*, void*, void*);
    void f_a816b0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    unsigned char m308;
};
struct C_a816b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a816b0_2 {
    void* m0;
    void* m8;
};
extern char data_16d8f08;
extern char data_1bf2b50;
void C_a816b0::f_a816b0(void* x1) {
    C_a816b0_1 fr10;
    C_a816b0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d8f08;
    fr10.m8 = 6;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf2b50;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = 0;
}
}

namespace at_a82050 {
struct C_a82050;
struct C_a82050_1;
struct C_a82050_2;
struct C_a82050_3;
struct C_a82050_4;
struct C_a82050_5;
struct C_a82050 {
    unsigned f_a82050(C_a82050_4* x1, C_a82050_5* x2);
    void* m0;
};
struct C_a82050_1 {
    void* m0;
};
struct C_a82050_2 {
    unsigned char m0;
};
struct C_a82050_3 {
    unsigned char m0;
};
struct C_a82050_4 {
    void sub_0a820e0(void*);
};
struct C_a82050_5 {
    C_a82050_2* m0;
    void* m8;
};
extern C_a82050_3 data_16cb721;
extern char data_16cb729;
unsigned C_a82050::f_a82050(C_a82050_4* x1, C_a82050_5* x2) {
    C_a82050_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 8) {
        return 0;
    }
    void* x10_2 = m0;
    C_a82050_3* x11_2 = &data_16cb721;
    C_a82050_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16cb729) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_0a820e0(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_a82220 {
struct C_a82220_0;
struct C_a82220_1;
struct C_a82220_2;
struct C_a82220_3;
struct C_a82220_6;
struct C_a82220_4;
struct C_a82220_5;
struct C_a82220_0 {
    void* m0;
};
struct C_a82220_1 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_a82220_2 {
    void* m0;
};
struct C_a82220_3 {
    void* m0;
    unsigned long m8;
};
struct C_a82220_6 {
};
struct C_a82220_4 {
    char _0[0x2e0];
    C_a82220_6 m2e0;
    char _2e1[0x1f];
    unsigned long m300;
    unsigned char m308;
};
struct C_a82220_5 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_a82220_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16dc700;
extern char data_16e564e;
extern char data_1b50070;
void f_a82220(C_a82220_4* x0, C_a82220_5* x1) {
    C_a82220_0* x0_4;
    unsigned long x2_2;
    unsigned long x8_4;
    C_a82220_1 fr20;
    C_a82220_2 fr18;
    C_a82220_3 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16dc700;
    fr8.m8 = 8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    x0->m308 = 1;
    x2_2 = fr20.m8;
    if (x2_2 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        {
        auto c8_ = [&]() INLINE {
            lib___cxa_free_exception(x0_4);
        };
        Guard<decltype(c8_)> c8{c8_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        c8.on = false;
        }
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0->m300 = x2_2;
    if (x2_2 != 0) {
        (unsigned long)__builtin_memcpy(&x0->m2e0, fr20.m0, x2_2);
        x8_4 = x0->m300;
    } else {
        x8_4 = 0;
    }
    *(unsigned char*)((char*)((char*)x0 + x8_4) + 736) = 0;
}
}

namespace at_a82780 {
struct C_a82780;
struct C_a82780_1;
struct C_a82780_2;
struct C_a82780 {
    void f_a82780(C_a82780_2* x1);
    char _0[0x2b8];
    void* m2b8;
    C_a82780_1* m2c0;
};
struct C_a82780_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_a82780_2 {
    void* m0;
    C_a82780_1* m8;
};
void C_a82780::f_a82780(C_a82780_2* x1) {
    void* x9_1 = x1->m0;
    C_a82780_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_a82780_1* x19_1 = m2c0;
    m2b8 = x9_1;
    m2c0 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_a84840 {
struct C_a84840;
struct C_a84840_1;
struct C_a84840_2;
struct C_a84840_3;
struct C_a84840_4;
struct C_a84840 {
    void sub_001de40();
    void f_a84840();
    char _0[0x4a8];
    C_a84840_1* m4a8;
    unsigned m4b0;
    char _4b4[0x4];
    C_a84840_3* m4b8;
    unsigned m4c0;
};
struct C_a84840_1 {
    char _0[0x8];
    C_a84840_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a84840_2 {
    void sub_10e98c0(unsigned);
};
struct C_a84840_3 {
    char _0[0x8];
    C_a84840_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a84840_4 {
    void sub_10e98c0(unsigned);
};
void C_a84840::f_a84840() {
    C_a84840_1* x8_1 = m4a8;
    if (x8_1 && m4b0 == x8_1->m130) {
        C_a84840_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    C_a84840_3* x8_2 = m4b8;
    if (x8_2 && m4c0 == x8_2->m130) {
        C_a84840_4* x0_2 = x8_2->m8;
        if (x0_2) {
            x0_2->sub_10e98c0(x8_2->m58);
        }
    }
    sub_001de40();
}
}

namespace at_a84ad0 {
struct C_a84ad0_5;
struct C_a84ad0_4;
struct C_a84ad0;
struct C_a84ad0_2;
struct C_a84ad0_1;
struct C_a84ad0_3;
struct C_a84ad0_5 {
    void sub_0a84db0(unsigned) noexcept;
};
struct C_a84ad0_4 {
};
struct C_a84ad0 {
    void sub_0a84c20(unsigned) noexcept;
    void f_a84ad0() noexcept;
    char _0[0x80];
    C_a84ad0_1* m80;
    char _88[0x1d8];
    C_a84ad0_4 m260;
    char _261[0x5f];
    C_a84ad0_5 m2c0;
    char _2c1[0x1af];
    unsigned char m470;
    char _471[0x3];
    float m474;
    char _478[0x8];
    void* m480;
    void* m488;
    unsigned char m490;
};
struct C_a84ad0_2 {
    void* m0;
    void* m8;
};
struct C_a84ad0_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*) noexcept;
    char _0[0xb0];
    C_a84ad0_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a84ad0_3 {
    float m0;
};
extern C_a84ad0_2 data_1cc6e10;
extern C_a84ad0_3 data_1cc6e7c;
void C_a84ad0::f_a84ad0() noexcept {
    C_a84ad0_1* x20_1;
    C_a84ad0_2* x8_4;
    C_a84ad0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
        x20_1 = m80;
    } else {
        x20_1 = nullptr;
    }
    m470 = 4;
    m474 = 0.0f / data_1cc6e7c.m0;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_4 = &x20_1->mb0;
    } else {
        x8_4 = &data_1cc6e10;
    }
    m488 = x8_4->m8;
    m480 = x8_4->m0;
    m490 = 0;
    sub_0a84c20(0);
    m2c0.sub_0a84db0(0);
}
}

namespace at_a84b80 {
struct C_a84b80;
struct C_a84b80_1;
struct C_a84b80_2;
struct C_a84b80_3;
struct C_a84b80_4;
struct C_a84b80 {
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
    void f_a84b80();
    char _8[0x9a];
    unsigned char ma2;
    char _a3[0x405];
    C_a84b80_1* m4a8;
    unsigned m4b0;
    char _4b4[0x4];
    C_a84b80_3* m4b8;
    unsigned m4c0;
};
struct C_a84b80_1 {
    char _0[0x8];
    C_a84b80_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a84b80_2 {
    void sub_10e98c0(unsigned);
};
struct C_a84b80_3 {
    char _0[0x8];
    C_a84b80_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a84b80_4 {
    void sub_10e98c0(unsigned);
};
void C_a84b80::f_a84b80() {
    C_a84b80_1* x8_1 = m4a8;
    if (x8_1 && m4b0 == x8_1->m130) {
        C_a84b80_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    C_a84b80_3* x8_2 = m4b8;
    if (x8_2 && m4c0 == x8_2->m130) {
        C_a84b80_4* x0_2 = x8_2->m8;
        if (x0_2) {
            x0_2->sub_10e98c0(x8_2->m58);
        }
    }
    if (!(ma2 >> 4 & 1)) {
        return;
    }
    v19();
}
}

namespace at_a85330 {
struct C_a85330_2;
struct C_a85330;
struct C_a85330_1;
struct C_a85330_2 {
    void sub_0a85380();
};
struct C_a85330 {
    void sub_0a853d0();
    void f_a85330();
    char _0[0x2c0];
    C_a85330_2 m2c0;
    char _2c1[0x1b3];
    float m474;
};
struct C_a85330_1 {
    float m0;
};
extern C_a85330_1 data_1cc6e88;
void C_a85330::f_a85330() {
    m2c0.sub_0a85380();
    sub_0a853d0();
    float s0_2 = m474 - data_1cc6e88.m0;
    m474 = (s0_2 < 0.0f ? 0.0f : s0_2);
}
}

namespace at_a855f0 {
struct C_a855f0;
struct C_a855f0_1;
struct C_a855f0_2;
struct C_a855f0_3;
struct C_a855f0 {
    void f_a855f0();
    char _0[0x80];
    C_a855f0_2* m80;
    char _88[0x398];
    C_a855f0_3* m420;
    char _428[0x58];
    void* m480;
    void* m488;
    unsigned char m490;
    unsigned char m491;
};
struct C_a855f0_1 {
    void* m0;
    void* m8;
};
struct C_a855f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a855f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a855f0_3 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
extern C_a855f0_1 data_1cc6e10;
void C_a855f0::f_a855f0() {
    C_a855f0_1* x8_6;
    m420->v21(1);
    m420->m1c4 = m491 ^ 1;
    C_a855f0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_6 = &x20_1->mb0;
    } else {
        x8_6 = &data_1cc6e10;
    }
    m488 = x8_6->m8;
    m480 = x8_6->m0;
    m490 = 0;
}
}

namespace at_a85a70 {
struct C_a85a70_4;
struct C_a85a70;
struct C_a85a70_1;
struct C_a85a70_2;
struct C_a85a70_3;
struct C_a85a70_4 {
};
struct C_a85a70 {
    void f_a85a70();
    char _0[0x490];
    unsigned char m490;
    char _491[0x7];
    C_a85a70_2* m498;
    char _4a0[0x8];
    C_a85a70_4 m4a8;
    char _4a9[0x2f];
    float m4d8;
};
struct C_a85a70_1 {
    void* m0;
    unsigned long m8;
};
struct C_a85a70_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_a85a70_3 {
    float m0;
};
extern C_a85a70_3 data_16af920;
extern char data_16ea373;
void C_a85a70::f_a85a70() {
    C_a85a70_1 fr0;
    m490 = 1;
    m4d8 = 0.8f;
    C_a85a70_2* x8_4 = m498;
    fr0.m0 = &data_16ea373;
    fr0.m8 = 19;
    x8_4->sub_00aa9e0(&fr0, &m4a8, 1.0f, data_16af920.m0);
}
}

namespace at_a85c50 {
struct C_a85c50_4;
struct C_a85c50;
struct C_a85c50_1;
struct C_a85c50_2;
struct C_a85c50_3;
struct C_a85c50_4 {
};
struct C_a85c50 {
    void f_a85c50();
    char _0[0x420];
    C_a85c50_3* m420;
    char _428[0x70];
    C_a85c50_2* m498;
    char _4a0[0x28];
    C_a85c50_4 m4c8;
};
struct C_a85c50_1 {
    void* m0;
    unsigned long m8;
};
struct C_a85c50_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_a85c50_3 {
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
    virtual float v21(unsigned);
    char _8[0x1bc];
    unsigned char m1c4;
};
extern char data_16cd015;
void C_a85c50::f_a85c50() {
    C_a85c50_1 fr0;
    m420->v21(0);
    m420->m1c4 = 0;
    C_a85c50_2* x0_2 = m498;
    fr0.m0 = &data_16cd015;
    fr0.m8 = 21;
    x0_2->sub_00aa9e0(&fr0, &m4c8, 1.0f, 1.0f);
}
}

namespace at_a86420 {
struct C_a86420_0;
struct C_a86420_1;
struct C_a86420_0 {
    char _0[0x460];
    void* m460;
};
struct C_a86420_1 {
    C_a86420_0* m0;
    Owner* m8;
};
void sub_0131560(void*, void*, void*);
void sub_0a82d70(void*) noexcept;
LOCAL void f_a86420(C_a86420_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_a86420_0* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0a82d70(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0131560(x22_2->m460, x1, x2);
        cw.on = false;
    }
    sub_0a82d70(x19_1);
}
}

namespace at_a867b0 {
struct C_a867b0;
struct C_a867b0_1;
struct C_a867b0 {
    V4 f_a867b0(V4 q0, V4 q1, float s2);
    char _0[0x264];
    float m264;
    char _268[0x229];
    unsigned char m491;
};
struct C_a867b0_1 {
    float m0;
};
extern C_a867b0_1 data_1cc6e88;
V4 C_a867b0::f_a867b0(V4 q0, V4 q1, float s2) {
    V4 q2_1 = vOne(data_1cc6e88.m0 * s2);
    V4 q0_1 = vSub(q0, q1);
    if (m491 != 0) {
        q0_1 = vMix(q0_1, vOne(m264 - vGet(q1, 1)), 0, 4, 2, 3);
    }
    V4 q1_5 = vDot(q0_1, q0_1);
    if (vGet(q1_5, 0) > vGet(q2_1, 0) * vGet(q2_1, 0)) {
        V4 q1_6 = vMix(q1_5, q1_5, 0, 1, 4, 5);
        V4 q3_5 = vRsqrte(q1_6);
        V4 q3_6 = vMul(q3_5, vRsqrts(q3_5, vMul(q1_6, q3_5)));
        q0_1 = vMul(vAnd(vMul(q0_1, vMul(q3_6, vRsqrts(q3_6, vMul(q1_6, q3_6)))), vNot(vEq(q1_6, vMake(0.0f, 0.0f, 0.0f, 0.0f)))), vDup(q2_1, 0));
    }
    return q0_1;
}
}

namespace at_a89d00 {
struct C_a89d00;
struct C_a89d00_1;
struct C_a89d00 {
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
    void f_a89d00();
    char _8[0x4c8];
    C_a89d00_1* m4d0;
};
struct C_a89d00_1 {
    void sub_10bccc0();
    char _0[0x40];
    unsigned m40;
};
LOCAL void C_a89d00::f_a89d00() {
    v25();
    C_a89d00_1* x0_1 = m4d0;
    if ((x0_1->m40 & 1073741847) == 23) {
        [&]() INLINE noexcept { x0_1->sub_10bccc0(); }();
    }
}
}

namespace at_a89d50 {
struct C_a89d50;
struct C_a89d50_1;
struct C_a89d50_2;
struct C_a89d50_3;
struct C_a89d50 {
    void sub_001f090(void*, void*);
    void sub_0fac040();
    void f_a89d50(void* x1, void* x2);
    char _0[0x4f0];
    C_a89d50_2* m4f0;
    char _4f8[0x8];
    C_a89d50_3* m500;
    char _508[0x153];
    unsigned char m65b;
};
struct C_a89d50_1 {
    char _0[0x8];
    void* m8;
};
struct C_a89d50_2 {
    void sub_0e3e5d0();
};
struct C_a89d50_3 {
    char _0[0x60];
    C_a89d50_1* m60;
};
void C_a89d50::f_a89d50(void* x1, void* x2) {
    C_a89d50_1* x8_2 = m500->m60;
    if ((!x8_2 || (unsigned long)x8_2->m8 == 0xfffffffffffffffful) && m65b == 0) {
        m4f0->sub_0e3e5d0();
        sub_0fac040();
    }
    sub_001f090(x1, x2);
}
}

namespace at_a89dd0 {
struct C_a89dd0;
struct C_a89dd0_1;
struct C_a89dd0 {
    void f_a89dd0();
    char _0[0x4d0];
    void* m4d0;
    Owner* m4d8;
};
struct C_a89dd0_1 {
    void sub_0a8bae0(unsigned);
    void* m0;
    Owner* m8;
};
void C_a89dd0::f_a89dd0() {
    C_a89dd0_1 fr0;
    void* x8_1 = m4d0;
    Owner* x19_1 = m4d8;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        fr0.sub_0a8bae0(262144);
        x19_1->__release_shared();
    } else {
        fr0.sub_0a8bae0(262144);
    }
}
}

namespace at_a89e60 {
struct C_a89e60_1;
struct C_a89e60;
struct C_a89e60_1 {
    void sub_0a8b960(unsigned);
};
struct C_a89e60 {
    void sub_0a8b6e0();
    void f_a89e60(unsigned p1);
    char _0[0x2b0];
    C_a89e60_1 m2b0;
    char _2b1[0x3a4];
    unsigned char m655;
};
void C_a89e60::f_a89e60(unsigned p1) {
    if ((unsigned long)p1 >> 0 & 1) {
        m655 = 1;
        sub_0a8b6e0();
    }
    m2b0.sub_0a8b960(1);
}
}

namespace at_a89ea0 {
struct C_a89ea0;
struct C_a89ea0_1;
struct C_a89ea0_2;
struct C_a89ea0_3;
struct C_a89ea0 {
    void f_a89ea0() noexcept;
    char _0[0x4c0];
    C_a89ea0_1* m4c0;
    char _4c8[0xf8];
    void* m5c0;
    C_a89ea0_2* m5c8;
};
struct C_a89ea0_1 {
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
    virtual float v21(unsigned);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(float);
};
struct C_a89ea0_2 {
    void sub_0173170() noexcept;
};
struct C_a89ea0_3 {
    void* m0;
    C_a89ea0_2* m8;
};
void C_a89ea0::f_a89ea0() noexcept {
    C_a89ea0_1* x0_1;
    C_a89ea0_2* x20_1;
    C_a89ea0_2* x8_2;
    C_a89ea0_3 fr0;
    x0_1 = m4c0;
    fr0.m0 = m5c0;
    x8_2 = m5c8;
    fr0.m8 = x8_2;
    if (x8_2) {
        ((Owner*)x8_2)->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_1->v17(&fr0, 0.0f, 0.0f);
    cw.on = false;
    x20_1 = fr0.m8;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    m4c0->v21(0);
    m4c0->v27(1.0f);
}
}

namespace at_a8a870 {
struct C_a8a870_0;
struct C_a8a870_1;
struct C_a8a870_0 {
    void sub_0177a70(void*, void*, void*);
    C_a8a870_0() {}
    C_a8a870_0(const C_a8a870_0&);
};
struct C_a8a870_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16d91da;
C_a8a870_0 f_a8a870(void* x0) noexcept {
    C_a8a870_0 result;
    C_a8a870_1 fr0;
    fr0.m0 = &data_16d91da;
    fr0.m8 = 20;
    result.sub_0177a70(x0, &fr0, ((char*)x0 + 1168));
    return result;
}
}

namespace at_a8a8b0 {
struct C_a8a8b0_0;
struct C_a8a8b0_1;
struct C_a8a8b0_2;
struct C_a8a8b0_0 {
    void sub_01c1290(void*, void*, void*, void*);
    C_a8a8b0_0() {}
    C_a8a8b0_0(const C_a8a8b0_0&);
};
struct C_a8a8b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a8a8b0_2 {
    unsigned m0;
};
extern char data_16dfdaf;
C_a8a8b0_0 f_a8a8b0(void* x0) noexcept {
    C_a8a8b0_0 result;
    C_a8a8b0_1 fr10;
    unsigned frc_; C_a8a8b0_2& frc = *(C_a8a8b0_2*)&frc_;
    fr10.m0 = &data_16dfdaf;
    fr10.m8 = 19;
    frc.m0 = 2;
    result.sub_01c1290(x0, &fr10, ((char*)x0 + 1168), &frc);
    return result;
}
}

namespace at_a8b6e0 {
struct C_a8b6e0;
struct C_a8b6e0_1;
struct C_a8b6e0_2;
struct C_a8b6e0_3;
struct C_a8b6e0_4;
struct C_a8b6e0_5;
struct C_a8b6e0_6;
struct C_a8b6e0_7;
struct C_a8b6e0 {
    void f_a8b6e0();
    char _0[0x4d0];
    C_a8b6e0_3* m4d0;
    char _4d8[0x98];
    unsigned char m570;
};
struct C_a8b6e0_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(void*, unsigned);
    virtual void v40();
    virtual void v41(void*, unsigned);
};
struct C_a8b6e0_2 {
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
struct C_a8b6e0_3 {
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
    void sub_10bd500(unsigned);
    void sub_10bd660(unsigned);
    char _8[0x168];
    C_a8b6e0_4* m170;
    Owner* m178;
};
struct C_a8b6e0_4 {
    virtual unsigned v0(void*);
    char _8[0x668];
    C_a8b6e0_1* m670;
};
struct C_a8b6e0_5 {
    void* m0;
    C_a8b6e0_2* m8;
};
struct C_a8b6e0_6 {
    unsigned char m0;
};
struct C_a8b6e0_7 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placedv_25(void*, void*, unsigned, unsigned) __asm__("placedv:25");
extern char data_1b53138;
extern char data_1c50cb0;
extern C_a8b6e0_6 data_1cab5b8;
extern __attribute__((aligned(8))) C_a8b6e0_7 data_1cab5c0;
void C_a8b6e0::f_a8b6e0() {
    V4 q0_2;
    V4 q0_3;
    C_a8b6e0_1* x0_11;
    C_a8b6e0_1* x0_12;
    C_a8b6e0_2* x0_5;
    C_a8b6e0_2* x0_6;
    C_a8b6e0_3* x19_1;
    Owner* x19_2;
    C_a8b6e0_4* x20_1;
    C_a8b6e0_5 fr0;
    if (m570 != 0) {
        x19_1 = m4d0;
        m570 = 0;
        x19_1->v21(1);
        x19_1->sub_10bd500(0);
        x19_1->sub_10bd660(1);
        put<25, unsigned, unsigned>(&fr0, x19_1, 0, 0);
        x0_5 = fr0.m8;
        if (x0_5) {
            [&]() INLINE noexcept { x0_5->v12(0.6000000238418579f); }();
            x0_6 = fr0.m8;
            fr0.m0 = &data_1c50cb0;
            if (x0_6) {
                [&]() INLINE noexcept { x0_6->v0(); }();
                fr0.m8 = nullptr;
            }
        } else {
            fr0.m0 = &data_1c50cb0;
        }
        x20_1 = x19_1->m170;
        if (!((unsigned long)__atomic_load_n(&data_1cab5b8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab5b8) != 0) {
            data_1cab5c0.m0 = &data_1b53138;
            __cxa_guard_release(&data_1cab5b8);
        }
        if (x20_1) {
            if (x20_1->v0(&data_1cab5c0) >> 0 & 1) {
                x19_2 = x19_1->m178;
                if (x19_2) {
                    x19_2->__add_shared();
                    x19_2->__release_shared();
                }
            } else {
                x20_1 = nullptr;
            }
        }
        x0_11 = x20_1->m670;
        q0_2 = *(V4*)&nn::util::Vector3f::ConstantZero;
        *(double*)&fr0.m0 = vGetD(q0_2);
        *(float*)((char*)&fr0 + 8) = vGet(q0_2, 2);
        [&]() INLINE noexcept { x0_11->v39(&fr0, 1); }();
        q0_3 = *(V4*)&nn::util::Vector3f::ConstantZero;
        x0_12 = x20_1->m670;
        *(double*)&fr0.m0 = vGetD(q0_3);
        *(float*)((char*)&fr0 + 8) = vGet(q0_3, 2);
        [&]() INLINE noexcept { x0_12->v41(&fr0, 1); }();
    }
}
}

namespace at_a8b8e0 {
struct C_a8b8e0_0;
struct C_a8b8e0_1;
struct C_a8b8e0_2;
struct C_a8b8e0_3;
struct C_a8b8e0_4;
struct C_a8b8e0_5;
struct C_a8b8e0_0 {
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
    virtual unsigned v23(unsigned);
    virtual C_a8b8e0_4* v24(unsigned);
};
struct C_a8b8e0_1 {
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
    virtual unsigned long v23();
};
struct C_a8b8e0_2 {
    unsigned m0;
};
struct C_a8b8e0_3 {
    C_a8b8e0_0* m0;
};
struct C_a8b8e0_4 {
    C_a8b8e0_5* m0;
};
struct C_a8b8e0_5 {
    char _0[0x18];
    C_a8b8e0_1* m18;
};
void f_a8b8e0(C_a8b8e0_2* __restrict x0, C_a8b8e0_3* x1) noexcept {
    C_a8b8e0_0* x0_1;
    C_a8b8e0_0* x0_3;
    C_a8b8e0_1* x0_5;
    unsigned long x8_8;
    x0_1 = x1->m0;
    if (!x0_1 || x0_1->v23((unsigned)(unsigned long)x1) == 0) {
        x8_8 = 0;
    } else {
        x0_3 = x1->m0;
        x0_5 = x0_3->v24(0)->m0->m18;
        x8_8 = x0_5->v23() >> 5 & 134217727;
    }
    x0->m0 = (unsigned)x8_8;
}
}

namespace at_a8d160 {
struct C_a8d160_4;
struct C_a8d160;
struct C_a8d160_1;
struct C_a8d160_2;
struct C_a8d160_3;
struct C_a8d160_4 {
    void sub_0a8b960(unsigned) noexcept;
};
struct C_a8d160 {
    void f_a8d160() noexcept;
    char _0[0x80];
    C_a8d160_3* m80;
    char _88[0x228];
    C_a8d160_4 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0x262];
    C_a8d160_2* m520;
    char _528[0x30];
    float m558;
};
struct C_a8d160_1 {
    char _0[0x4];
    float m4;
};
struct C_a8d160_2 {
    char _0[0x151];
    unsigned char m151;
    char _152[0x2];
    float m154;
};
struct C_a8d160_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a8d160_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_a8d160_1 data_1cc6e10;
void C_a8d160::f_a8d160() noexcept {
    C_a8d160_1* x8_4;
    unsigned x8_1 = m2bd;
    if (x8_1 == 2 || x8_1 == 5) {
        return;
    }
    C_a8d160_2* x8_2 = m520;
    if (x8_2->m151 != 0) {
        float s8_1 = x8_2->m154;
        C_a8d160_3* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_4 = &x20_1->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        if (x8_4->m4 + m558 < s8_1) {
            m2b0.sub_0a8b960(5);
            return;
        }
        return;
    }
}
}

namespace at_a8d3c0 {
struct C_a8d3c0;
struct C_a8d3c0_1;
struct C_a8d3c0_2;
struct C_a8d3c0 {
    void sub_0a8d510(unsigned) noexcept;
    void f_a8d3c0() noexcept;
    char _0[0x530];
    C_a8d3c0_2* m530;
    Owner* m538;
    char _540[0xf6];
    unsigned char m636;
    char _637[0x9];
    unsigned char m640;
    unsigned char m641;
};
struct C_a8d3c0_1 {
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
struct C_a8d3c0_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x14];
    C_a8d3c0_1* m58;
    char _60[0x88];
    unsigned char me8;
};
void C_a8d3c0::f_a8d3c0() noexcept {
    C_a8d3c0_1* x0_6;
    Owner* x19_1;
    unsigned x21_1;
    C_a8d3c0_2* x8_1;
    C_a8d3c0_2* x8_11;
    bool x8_12;
    x8_1 = m530;
    x19_1 = m538;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        if (x19_1) {
            x19_1->__release_shared();
        }
        return;
    }
    x21_1 = m640;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x21_1 == 0) {
        return;
    }
La8d490:;
    if (m641 != 0) {
        if (m636 != 0) {
            sub_0a8d510(0);
            return;
        }
        m530->me8 = 1;
        return;
    }
    x8_11 = m530;
    x0_6 = x8_11->m58;
    x8_11->me8 = 0;
    if (x0_6) {
        x8_12 = isActive((const void*)x0_6);
        x0_6->m40 = x0_6->m40 & 0xfffffffe;
        if (x8_12 != isActive((const void*)x0_6)) {
            x0_6->v10();
        }
    }
}
}

namespace at_a8d630 {
struct C_a8d630 {
    void f_a8d630();
    char _0[0x2f0];
    C_a8d630* m2f0;
    Method m2f8;
    Method m308;
    Method m318;
    Method m328;
    Method m338;
    Method m348;
    Method m358;
    Method m368;
    Method m378;
    Method m388;
    Method m398;
    Method m3a8;
    Method m3b8;
    Method m3c8;
    Method m3d8;
    Method m3e8;
    Method m3f8;
    Method m408;
    Method m418;
    Method m428;
    Method m438;
    char _448[0x8];
    unsigned char m450;
    char _451[0x7];
    void* m458;
    void* m460;
    void* m468;
    void* m470;
    void* m478;
    void* m480;
    void* m488;
};
struct At { void sub_0a8f880(); void sub_0a8f930(); void sub_0a8f9a0(); void sub_0a8fa40(); void sub_0a8faa0(); void sub_0a8fbf0(); void sub_0a8fc20(); void sub_0a8fd30(); void sub_0a8fea0(); void sub_0a90050(); void sub_0a90080(); void sub_0a902d0(); void sub_0a90300(); void sub_0a90360(); };
extern char data_16b6bd8;
extern char data_16ba219;
extern char data_16c80fa;
extern char data_16c8102;
extern char data_16d7904;
extern char data_16e1815;
extern char data_16e6d80;
void C_a8d630::f_a8d630() {
    m2f0 = this;
    m2f8 = (Method)&At::sub_0a8f880;
    m308 = (Method)&At::sub_0a8f930;
    m318 = (Method)nullptr;
    m458 = &data_16d7904;
    m328 = (Method)&At::sub_0a8f9a0;
    m338 = (Method)&At::sub_0a8fa40;
    m348 = (Method)nullptr;
    m460 = &data_16c80fa;
    m358 = (Method)&At::sub_0a8faa0;
    m368 = (Method)&At::sub_0a8fbf0;
    m378 = (Method)nullptr;
    m468 = &data_16b6bd8;
    m388 = (Method)&At::sub_0a8fc20;
    m398 = (Method)&At::sub_0a8fd30;
    m3a8 = (Method)nullptr;
    m470 = &data_16e1815;
    m3b8 = (Method)&At::sub_0a8fea0;
    m3c8 = (Method)&At::sub_0a90050;
    m3d8 = (Method)nullptr;
    m478 = &data_16ba219;
    m3e8 = (Method)&At::sub_0a90080;
    m3f8 = (Method)&At::sub_0a902d0;
    m408 = (Method)nullptr;
    m480 = &data_16e6d80;
    m418 = (Method)&At::sub_0a90300;
    m450 = 0;
    m428 = (Method)&At::sub_0a90360;
    m438 = (Method)nullptr;
    m488 = &data_16c8102;
}
}

namespace at_a8d9d0 {
struct C_a8d9d0;
struct C_a8d9d0_1;
struct C_a8d9d0_2;
struct C_a8d9d0 {
    unsigned long f_a8d9d0(C_a8d9d0_1* x1);
    C_a8d9d0_2* m0;
};
struct C_a8d9d0_1 {
    void* m0;
    Owner* m8;
};
struct C_a8d9d0_2 {
    char _0[0x2bd];
    unsigned char m2bd;
};
unsigned long C_a8d9d0::f_a8d9d0(C_a8d9d0_1* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    unsigned x20_1 = m0->m2bd;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)(x20_1 < 2);
}
}

namespace at_a8dc30 {
struct C_a8dc30_6;
struct C_a8dc30;
struct C_a8dc30_1;
struct C_a8dc30_2;
struct C_a8dc30_3;
struct C_a8dc30_4;
struct C_a8dc30_5;
struct C_a8dc30_7;
struct C_a8dc30_6 {
    void sub_0a8b960(unsigned);
};
struct C_a8dc30 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(unsigned, unsigned);
    void sub_0a8b6e0();
    void f_a8dc30(C_a8dc30_5* x1);
    char _8[0x2a8];
    C_a8dc30_6 m2b0;
    char _2b1[0x23f];
    C_a8dc30_3* m4f0;
    char _4f8[0x58];
    float m550;
    char _554[0x8c];
    void* m5e0;
    void* m5e8;
    char _5f0[0x54];
    unsigned char m644;
    char _645[0x3];
    unsigned m648;
    char _64c[0x9];
    unsigned char m655;
};
struct C_a8dc30_1 {
    void* m0;
    unsigned long m8;
};
struct C_a8dc30_2 {
    void* m0;
    unsigned long m8;
};
struct C_a8dc30_3 {
    char _0[0x58];
    C_a8dc30_4* m58;
};
struct C_a8dc30_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    bool sub_10d5400(void*, void*);
};
struct C_a8dc30_5 {
    C_a8dc30_7* m0;
};
struct C_a8dc30_7 {
    char _0[0xa8];
    unsigned ma8;
};
extern char data_16bba05;
extern char data_16dc7b9;
void C_a8dc30::f_a8dc30(C_a8dc30_5* x1) {
    C_a8dc30_1 fr10;
    C_a8dc30_2 fr0;
    C_a8dc30_3* x22_1 = m4f0;
    fr0.m0 = &data_16bba05;
    fr0.m8 = 8;
    C_a8dc30_4* x0_1 = x22_1->m58;
    if (x0_1 && !x0_1->sub_10d5400(&data_16dc7b9, &fr0)) {
        C_a8dc30_4* x0_3 = x22_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_a8dc30_4* x0_4 = x22_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
    m648 = 0;
    m644 = 0;
    sub_0a8b6e0();
    unsigned x2_4 = x1->m0->ma8;
    v39(1, x2_4);
    m655 = 1;
    void* x9_1 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m5e8 = x9_1;
    m5e0 = *(void**)&nn::util::Vector3f::ConstantZero;
    float s0_1 = m550;
    if (s0_1 <= 1.1920928955078125e-07f && s0_1 >= -1.1920928955078125e-07f) {
        m550 = 0.1f;
    }
    m2b0.sub_0a8b960(0);
}
}

namespace at_a8e970 {
struct C_a8e970;
struct C_a8e970_1;
struct C_a8e970_2;
struct C_a8e970 {
    void f_a8e970(C_a8e970_2* x1);
    C_a8e970_1* m0;
};
struct C_a8e970_1 {
    void sub_0a8ea20();
};
struct C_a8e970_2 {
    void* m0;
    Owner* m8;
};
void C_a8e970::f_a8e970(C_a8e970_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_a8e970_1* x0_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x0_1->sub_0a8ea20();
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x0_1->sub_0a8ea20();
}
}

namespace at_a8ea20 {
struct C_a8ea20;
struct C_a8ea20_1;
struct C_a8ea20 {
    void f_a8ea20();
    char _0[0x4d0];
    C_a8ea20_1* m4d0;
    char _4d8[0x98];
    unsigned char m570;
};
struct C_a8ea20_1 {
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
    void sub_10bd500(unsigned);
    void sub_10bd660(unsigned);
};
void C_a8ea20::f_a8ea20() {
    if (m570 == 2) {
        return;
    }
    C_a8ea20_1* x19_1 = m4d0;
    m570 = 2;
    x19_1->v21(0);
    x19_1->sub_10bd500(1);
    x19_1->sub_10bd660(0);
}
}

namespace at_a8eb90 {
struct C_a8eb90;
struct C_a8eb90_1;
struct C_a8eb90_2;
struct C_a8eb90_3;
struct C_a8eb90_4;
struct C_a8eb90_5;
struct C_a8eb90_6;
struct C_a8eb90 {
    void f_a8eb90(C_a8eb90_4* x1, C_a8eb90_5* x2, C_a8eb90_6* x3);
    C_a8eb90_2* m0;
};
struct C_a8eb90_1 {
    char _0[0x14];
    float m14;
};
struct C_a8eb90_2 {
    char _0[0x570];
    unsigned char m570;
    char _571[0xc5];
    unsigned char m636;
};
struct C_a8eb90_3 {
    C_a8eb90_1* m0;
};
struct C_a8eb90_4 {
    void* m0;
    Owner* m8;
};
struct C_a8eb90_5 {
    char _0[0x48];
    C_a8eb90_3* m48;
    C_a8eb90_3* m50;
};
struct C_a8eb90_6 {
    unsigned char m0;
};
float sub_0a8ed90(unsigned, void*, unsigned);
void C_a8eb90::f_a8eb90(C_a8eb90_4* x1, C_a8eb90_5* x2, C_a8eb90_6* x3) {
    C_a8eb90_1* x10_3;
    C_a8eb90_1* x10_4;
    Owner* x19_1;
    C_a8eb90_2* x21_1;
    unsigned x22_1;
    C_a8eb90_3* x8_5;
    C_a8eb90_3* x9_5;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x22_1 = x3->m0;
    x21_1 = m0;
    if (!x19_1) {
        goto La8ebd0;
    }
n1:;
    x19_1->__add_shared();
La8ebd0:;
    cw.on = true;
    sub_0a8ed90(x21_1->m570, x2, x22_1 != 0);
    cw.on = false;
    if (!x19_1) {
        goto La8ec10;
    }
n2:;
    x19_1->__release_shared();
    x19_1->__add_shared();
La8ec10:;
    x8_5 = x2->m48;
    x9_5 = x2->m50;
    if (x8_5 == x9_5) {
        goto La8ec70;
    }
n4:;
    if (x22_1 == 0) {
        goto La8ec4c;
    }
La8ec28:;
    x10_3 = x8_5->m0;
    x8_5 = x8_5 + 1;
    if (!(0.0f - x10_3->m14 <= 0.5f)) {
        goto La8ec68;
    }
n6:;
    if (x9_5 != x8_5) {
        goto La8ec28;
    }
    goto La8ec70;
La8ec4c:;
    x10_4 = x8_5->m0;
    x8_5 = x8_5 + 1;
    if (!(x10_4->m14 <= 0.5f)) {
        goto La8ec68;
    }
n8:;
    if (x9_5 != x8_5) {
        goto La8ec4c;
    }
    goto La8ec70;
La8ec68:;
    x21_1->m636 = 1;
La8ec70:;
    if (!x19_1) {
        goto La8eca0;
    }
n10:;
    x19_1->__release_shared();
    x19_1->__release_shared();
La8eca0:;
}
}

namespace at_a8ed90 {
struct C_a8ed90_0;
struct C_a8ed90_1;
struct C_a8ed90_2;
struct C_a8ed90_3;
struct C_a8ed90_4;
struct C_a8ed90_5;
struct C_a8ed90_0 {
    char _0[0x14];
    float m14;
};
struct C_a8ed90_1 {
    char _0[0x48];
    C_a8ed90_2* m48;
    C_a8ed90_2* m50;
};
struct C_a8ed90_2 {
    C_a8ed90_0* m0;
};
struct C_a8ed90_3 {
    void sub_00a5c70(void*, void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_a8ed90_4 {
    void sub_009d3b0(void*);
};
struct C_a8ed90_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d0b08;
extern char data_1b50000;
extern C_a8ed90_4 data_1ca1d70;
extern C_a8ed90_5 data_1cab240;
void f_a8ed90(unsigned char p0, C_a8ed90_1* x1, unsigned p2) {
    C_a8ed90_0* x10_1;
    C_a8ed90_0* x10_2;
    C_a8ed90_1* x19_1;
    C_a8ed90_2* x8_1;
    C_a8ed90_2* x9_1;
    C_a8ed90_3 fr0;
    if (p0 == 0) {
        x8_1 = x1->m48;
        x9_1 = x1->m50;
        if (x8_1 != x9_1) {
            if ((unsigned long)p2 >> 0 & 1) {
                do {
                    x10_1 = x8_1->m0;
                    x8_1 = x8_1 + 1;
                    if (!(0.0f - x10_1->m14 <= 0.5f)) {
                        if (x9_1 != x8_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return;
                } while (1);
            } else {
                do {
                    x10_2 = x8_1->m0;
                    x8_1 = x8_1 + 1;
                    if (!(x10_2->m14 <= 0.5f)) {
                        if (x9_1 != x8_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return;
                } while (1);
            }
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1)) {
                x19_1 = x1;
                x1 = x19_1;
                if (__cxa_guard_acquire(&data_1cab240) != 0) {
                    {
                    auto c4_ = [&]() INLINE {
                        __cxa_guard_abort(&data_1cab240);
                    };
                    Guard<decltype(c4_)> c4{c4_, true};
                    data_1ca1d70.sub_009d3b0(x1);
                    c4.on = false;
                    }
                    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                    __cxa_guard_release(&data_1cab240);
                    x1 = x19_1;
                }
            }
            fr0.m0 = &data_16d0b08;
            fr0.m8 = 22;
            fr0.sub_00a5c70(x1->m48->m0, nullptr, 1.0f, 1.0f);
        }
    }
}
}

namespace at_a8ef60 {
struct C_a8ef60;
struct C_a8ef60_1;
struct C_a8ef60_2;
struct C_a8ef60_3;
struct C_a8ef60_4;
struct C_a8ef60_5;
struct C_a8ef60_6;
struct C_a8ef60 {
    void f_a8ef60(C_a8ef60_4* x1, C_a8ef60_5* x2, C_a8ef60_6* x3);
    C_a8ef60_3* m0;
};
struct C_a8ef60_1 {
    C_a8ef60_2* m0;
};
struct C_a8ef60_2 {
    char _0[0x14];
    float m14;
};
struct C_a8ef60_3 {
    char _0[0x636];
    unsigned char m636;
};
struct C_a8ef60_4 {
    void* m0;
    Owner* m8;
};
struct C_a8ef60_5 {
    char _0[0x48];
    C_a8ef60_1* m48;
    C_a8ef60_1* m50;
};
struct C_a8ef60_6 {
    unsigned char m0;
};
void C_a8ef60::f_a8ef60(C_a8ef60_4* x1, C_a8ef60_5* x2, C_a8ef60_6* x3) {
    C_a8ef60_1* x10_3;
    unsigned x11_1;
    C_a8ef60_2* x11_2;
    C_a8ef60_2* x11_3;
    Owner* x19_1;
    C_a8ef60_3* x8_1;
    C_a8ef60_1* x9_2;
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x11_1 = x3->m0;
    x8_1 = m0;
    if (!x19_1) {
        goto La8ef94;
    }
n1:;
    x19_1->__add_shared();
La8ef94:;
    x9_2 = x2->m48;
    x10_3 = x2->m50;
    if (x9_2 == x10_3) {
        goto La8eff4;
    }
n2:;
    if (x11_1 == 0) {
        goto La8efd0;
    }
La8efac:;
    x11_2 = x9_2->m0;
    x9_2 = x9_2 + 1;
    if (!(0.0f - x11_2->m14 <= 0.5f)) {
        goto La8efec;
    }
n4:;
    if (x10_3 != x9_2) {
        goto La8efac;
    }
    goto La8eff4;
La8efd0:;
    x11_3 = x9_2->m0;
    x9_2 = x9_2 + 1;
    if (!(x11_3->m14 <= 0.5f)) {
        goto La8efec;
    }
n6:;
    if (x10_3 != x9_2) {
        goto La8efd0;
    }
    goto La8eff4;
La8efec:;
    x8_1->m636 = 1;
La8eff4:;
    if (!x19_1) {
        goto La8f024;
    }
n8:;
    x19_1->__release_shared();
    x19_1->__release_shared();
La8f024:;
}
}

namespace at_a8f610 {
struct C_a8f610;
struct C_a8f610_1;
struct C_a8f610_2;
struct C_a8f610 {
    void f_a8f610();
    char _0[0x8];
    C_a8f610_1* m8;
};
struct C_a8f610_1 {
    char _0[0x4d0];
    C_a8f610_2* m4d0;
    char _4d8[0x15e];
    unsigned char m636;
    unsigned char m637;
};
struct C_a8f610_2 {
    unsigned sub_08b9ae0();
};
void C_a8f610::f_a8f610() {
    C_a8f610_1* x19_1 = m8;
    unsigned x8_1 = x19_1->m636;
    C_a8f610_2* x0_1 = x19_1->m4d0;
    x19_1->m637 = x8_1;
    x19_1->m636 = x0_1->sub_08b9ae0() & 1;
}
}

namespace at_a8f880 {
struct C_a8f880;
struct C_a8f880_1;
struct C_a8f880_2;
struct C_a8f880_3;
struct C_a8f880_4;
struct C_a8f880 {
    void sub_0a8e800();
    void f_a8f880();
    char _0[0x4f0];
    C_a8f880_3* m4f0;
    char _4f8[0x150];
    unsigned m648;
    char _64c[0x4];
    float m650;
    unsigned char m654;
    char _655[0x4];
    unsigned char m659;
};
struct C_a8f880_1 {
    void* m0;
    unsigned long m8;
};
struct C_a8f880_2 {
    void* m0;
    unsigned long m8;
};
struct C_a8f880_3 {
    char _0[0x58];
    C_a8f880_4* m58;
};
struct C_a8f880_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16bba05;
extern char data_16dc7b9;
void C_a8f880::f_a8f880() {
    C_a8f880_1 fr10;
    C_a8f880_2 fr0;
    m648 = 0;
    m659 = 0;
    sub_0a8e800();
    m650 = 1.0f;
    m654 = 0;
    C_a8f880_3* x20_1 = m4f0;
    fr0.m0 = &data_16bba05;
    fr0.m8 = 8;
    C_a8f880_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_a8f880_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_a8f880_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_a8f930 {
struct C_a8f930_3;
struct C_a8f930;
struct C_a8f930_1;
struct C_a8f930_2;
struct C_a8f930_4;
struct C_a8f930_3 {
    void sub_0a8b960(unsigned);
};
struct C_a8f930 {
    void f_a8f930();
    char _0[0x2b0];
    C_a8f930_3 m2b0;
    char _2b1[0x24f];
    C_a8f930_4* m500;
    char _508[0x48];
    float m550;
    char _554[0xf4];
    float m648;
    char _64c[0xb];
    unsigned char m657;
    char _658[0x4];
    unsigned char m65c;
};
struct C_a8f930_1 {
    char _0[0x8];
    void* m8;
};
struct C_a8f930_2 {
    float m0;
};
struct C_a8f930_4 {
    char _0[0x60];
    C_a8f930_1* m60;
};
extern C_a8f930_2 data_1cc6e88;
void C_a8f930::f_a8f930() {
    float s0_1 = m550;
    if (s0_1 > 0.0f) {
        C_a8f930_1* x8_2 = m500->m60;
        if ((!x8_2 || (unsigned long)x8_2->m8 == 0xfffffffffffffffful) && m65c == 0 && m657 == 0) {
            m648 = data_1cc6e88.m0 + m648;
        }
        if (!(s0_1 <= m648)) {
            return;
        }
        m2b0.sub_0a8b960(1);
        return;
    }
}
}

namespace at_a8f9a0 {
struct C_a8f9a0;
struct C_a8f9a0_1;
struct C_a8f9a0_2;
struct C_a8f9a0_3;
struct C_a8f9a0_4;
struct C_a8f9a0 {
    void sub_0a90370();
    void f_a8f9a0();
    char _0[0x4f0];
    C_a8f9a0_3* m4f0;
    char _4f8[0x150];
    unsigned m648;
};
struct C_a8f9a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a8f9a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a8f9a0_3 {
    char _0[0x58];
    C_a8f9a0_4* m58;
};
struct C_a8f9a0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16bba05;
extern char data_16dc7b9;
void C_a8f9a0::f_a8f9a0() {
    C_a8f9a0_1 fr10;
    C_a8f9a0_2 fr0;
    m648 = 0;
    sub_0a90370();
    C_a8f9a0_3* x20_1 = m4f0;
    fr0.m0 = &data_16bba05;
    fr0.m8 = 8;
    C_a8f9a0_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_a8f9a0_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_a8f9a0_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_a8fa40 {
struct C_a8fa40_3;
struct C_a8fa40;
struct C_a8fa40_1;
struct C_a8fa40_2;
struct C_a8fa40_4;
struct C_a8fa40_3 {
    void sub_0a8b960(unsigned);
};
struct C_a8fa40 {
    void f_a8fa40();
    char _0[0x2b0];
    C_a8fa40_3 m2b0;
    char _2b1[0x24f];
    C_a8fa40_4* m500;
    char _508[0x4c];
    float m554;
    char _558[0xf0];
    float m648;
    char _64c[0xb];
    unsigned char m657;
    char _658[0x4];
    unsigned char m65c;
};
struct C_a8fa40_1 {
    char _0[0x8];
    void* m8;
};
struct C_a8fa40_2 {
    float m0;
};
struct C_a8fa40_4 {
    char _0[0x60];
    C_a8fa40_1* m60;
};
extern C_a8fa40_2 data_1cc6e88;
void C_a8fa40::f_a8fa40() {
    C_a8fa40_1* x8_2 = m500->m60;
    if ((!x8_2 || (unsigned long)x8_2->m8 == 0xfffffffffffffffful) && m65c == 0 && m657 == 0) {
        m648 = data_1cc6e88.m0 + m648;
    }
    if (!(m554 <= m648)) {
        return;
    }
    m2b0.sub_0a8b960(2);
}
}

namespace at_a8faa0 {
struct C_a8faa0;
struct C_a8faa0_1;
struct C_a8faa0_2;
struct C_a8faa0_3;
struct C_a8faa0_4;
struct C_a8faa0 {
    void f_a8faa0() noexcept;
    char _0[0x490];
    C_a8faa0_2* m490;
    char _498[0x48];
    C_a8faa0_1* m4e0;
    char _4e8[0x18];
    C_a8faa0_4* m500;
    char _508[0x140];
    unsigned m648;
};
struct C_a8faa0_1 {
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
struct C_a8faa0_2 {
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
struct C_a8faa0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a8faa0_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x1e8];
    unsigned char m250;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_a8faa0::f_a8faa0() noexcept {
    C_a8faa0_1* x0_1;
    C_a8faa0_2* x0_2;
    C_a8faa0_3* x20_1;
    Owner* x21_1;
    void* x22_1;
    bool x22_199;
    unsigned x8_3;
    C_a8faa0_4* x8_5;
    m648 = 0;
    x0_1 = m4e0;
    x0_1->v21(1);
    x0_2 = m490;
    x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        goto La8fb98;
    }
La8faf0:;
    x8_5 = m500;
    x21_1 = x8_5->m60;
    if (!x21_1) {
        goto La8fb88;
    }
n2:;
    x22_1 = x8_5->m58;
    x21_1->__add_weak();
    x20_1 = (C_a8faa0_3*)x21_1->lock();
    x21_1->__release_weak();
    if (!x20_1) {
        goto La8fb88;
    }
n3:;
    ((Owner*)x20_1)->__add_shared();
    x22_199 = isAlive((const void*)x22_1);
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto La8fba8;
    }
n5:;
    if (x22_199 == 0) {
        goto La8fb74;
    }
La8fb68:;
    m500->m250 = 1;
La8fb74:;
    ((Owner*)x20_1)->__release_shared();
La8fb88:;
    return;
La8fb98:;
    x0_2->v10();
    goto La8faf0;
La8fba8:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x22_199 >> 0 & 1) {
        goto La8fb68;
    }
    goto La8fb74;
}
}

namespace at_a8fbf0 {
struct C_a8fbf0;
struct C_a8fbf0_1;
struct C_a8fbf0 {
    void sub_0fac040();
    void f_a8fbf0();
    char _0[0x56c];
    float m56c;
    char _570[0xd8];
    float m648;
};
struct C_a8fbf0_1 {
    float m0;
};
extern C_a8fbf0_1 data_1cc6e88;
void C_a8fbf0::f_a8fbf0() {
    float s0_2 = data_1cc6e88.m0 + m648;
    float t1 = m56c;
    m648 = s0_2;
    if (!(t1 <= s0_2)) {
        return;
    }
    sub_0fac040();
}
}

namespace at_a8fc20 {
struct C_a8fc20;
struct C_a8fc20_1;
struct C_a8fc20_2;
struct C_a8fc20_3;
struct C_a8fc20_4;
struct C_a8fc20_5;
struct C_a8fc20_6;
struct C_a8fc20 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(unsigned, unsigned);
    void f_a8fc20();
    char _8[0xa0];
    unsigned ma8;
    char _ac[0x424];
    C_a8fc20_4* m4d0;
    char _4d8[0x18];
    C_a8fc20_5* m4f0;
    char _4f8[0x18];
    C_a8fc20_3* m510;
    char _518[0x58];
    unsigned char m570;
    char _571[0x23];
    float m594;
    char _598[0xb0];
    unsigned m648;
    char _64c[0xa];
    unsigned char m656;
};
struct C_a8fc20_1 {
    void* m0;
    unsigned long m8;
};
struct C_a8fc20_2 {
    void* m0;
    unsigned long m8;
};
struct C_a8fc20_3 {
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
struct C_a8fc20_4 {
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
    void sub_10bd500(unsigned);
    void sub_10bd660(unsigned);
};
struct C_a8fc20_5 {
    char _0[0x58];
    C_a8fc20_6* m58;
};
struct C_a8fc20_6 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16bba05;
extern char data_16dc7b9;
void C_a8fc20::f_a8fc20() {
    C_a8fc20_1 fr10;
    C_a8fc20_2 fr0;
    C_a8fc20_3* x0_1 = m510;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    unsigned t2 = m570;
    m648 = 0;
    m656 = 0;
    if (t2 != 1) {
        C_a8fc20_4* x20_1 = m4d0;
        m570 = 1;
        x20_1->v21(1);
        x20_1->sub_10bd500(1);
        x20_1->sub_10bd660(0);
    }
    unsigned x2_1 = ma8;
    v39(3, x2_1);
    if (m594 < 0.0f) {
        C_a8fc20_5* x8_9 = m4f0;
        fr0.m0 = &data_16bba05;
        fr0.m8 = 8;
        C_a8fc20_6* x0_6 = x8_9->m58;
        if (x0_6) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_6->sub_10d4ee0(&fr10, &fr0);
        }
    }
}
}

}
// family 0x0a80530 _ZN3per9at_a805308C_a805308f_a80530Ev
// family 0x0a80ac0 _ZN3per9at_a80ac08C_a80ac08f_a80ac0Ev
// family 0x0a80ae0 _ZN3per9at_a80ae08C_a80ae08f_a80ae0Ev
// family 0x0a80af0 _ZN3per9at_a80af08C_a80af08f_a80af0Ev
// family 0x0a816b0 _ZN3per9at_a816b08C_a816b08f_a816b0EPv
// family 0x0a82050 _ZN3per9at_a820508C_a820508f_a82050EPNS0_10C_a82050_4EPNS0_10C_a82050_5E
// family 0x0a82220 _ZN3per9at_a822208f_a82220EPNS0_10C_a82220_4EPNS0_10C_a82220_5E
// family 0x0a82780 _ZN3per9at_a827808C_a827808f_a82780EPNS0_10C_a82780_2E
// family 0x0a84840 _ZN3per9at_a848408C_a848408f_a84840Ev
// family 0x0a84ad0 _ZN3per9at_a84ad08C_a84ad08f_a84ad0Ev
// family 0x0a84b80 _ZN3per9at_a84b808C_a84b808f_a84b80Ev
// family 0x0a85330 _ZN3per9at_a853308C_a853308f_a85330Ev
// family 0x0a855f0 _ZN3per9at_a855f08C_a855f08f_a855f0Ev
// family 0x0a85a70 _ZN3per9at_a85a708C_a85a708f_a85a70Ev
// family 0x0a85c50 _ZN3per9at_a85c508C_a85c508f_a85c50Ev
// family 0x0a86420 _ZN3per9at_a864208f_a86420EPNS0_10C_a86420_1EPvS3_
// family 0x0a867b0 _ZN3per9at_a867b08C_a867b08f_a867b0EDv4_fS2_f
// family 0x0a89d00 _ZN3per9at_a89d008C_a89d008f_a89d00Ev
// family 0x0a89d50 _ZN3per9at_a89d508C_a89d508f_a89d50EPvS2_
// family 0x0a89dd0 _ZN3per9at_a89dd08C_a89dd08f_a89dd0Ev
// family 0x0a89e60 _ZN3per9at_a89e608C_a89e608f_a89e60Ej
// family 0x0a89ea0 _ZN3per9at_a89ea08C_a89ea08f_a89ea0Ev
// family 0x0a8a870 _ZN3per9at_a8a8708f_a8a870EPv
// family 0x0a8a8b0 _ZN3per9at_a8a8b08f_a8a8b0EPv
// family 0x0a8b6e0 _ZN3per9at_a8b6e08C_a8b6e08f_a8b6e0Ev
// family 0x0a8b8e0 _ZN3per9at_a8b8e08f_a8b8e0EPNS0_10C_a8b8e0_2EPNS0_10C_a8b8e0_3E
// family 0x0a8d160 _ZN3per9at_a8d1608C_a8d1608f_a8d160Ev
// family 0x0a8d3c0 _ZN3per9at_a8d3c08C_a8d3c08f_a8d3c0Ev
// family 0x0a8d630 _ZN3per9at_a8d6308C_a8d6308f_a8d630Ev
// family 0x0a8d9d0 _ZN3per9at_a8d9d08C_a8d9d08f_a8d9d0EPNS0_10C_a8d9d0_1E
// family 0x0a8dc30 _ZN3per9at_a8dc308C_a8dc308f_a8dc30EPNS0_10C_a8dc30_5E
// family 0x0a8e970 _ZN3per9at_a8e9708C_a8e9708f_a8e970EPNS0_10C_a8e970_2E
// family 0x0a8ea20 _ZN3per9at_a8ea208C_a8ea208f_a8ea20Ev
// family 0x0a8eb90 _ZN3per9at_a8eb908C_a8eb908f_a8eb90EPNS0_10C_a8eb90_4EPNS0_10C_a8eb90_5EPNS0_10C_a8eb90_6E
// family 0x0a8ed90 _ZN3per9at_a8ed908f_a8ed90EhPNS0_10C_a8ed90_1Ej
// family 0x0a8ef60 _ZN3per9at_a8ef608C_a8ef608f_a8ef60EPNS0_10C_a8ef60_4EPNS0_10C_a8ef60_5EPNS0_10C_a8ef60_6E
// family 0x0a8f610 _ZN3per9at_a8f6108C_a8f6108f_a8f610Ev
// family 0x0a8f880 _ZN3per9at_a8f8808C_a8f8808f_a8f880Ev
// family 0x0a8f930 _ZN3per9at_a8f9308C_a8f9308f_a8f930Ev
// family 0x0a8f9a0 _ZN3per9at_a8f9a08C_a8f9a08f_a8f9a0Ev
// family 0x0a8fa40 _ZN3per9at_a8fa408C_a8fa408f_a8fa40Ev
// family 0x0a8faa0 _ZN3per9at_a8faa08C_a8faa08f_a8faa0Ev
// family 0x0a8fbf0 _ZN3per9at_a8fbf08C_a8fbf08f_a8fbf0Ev
// family 0x0a8fc20 _ZN3per9at_a8fc208C_a8fc208f_a8fc20Ev
