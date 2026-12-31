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

namespace per {
namespace at_c0690 {
struct C_c0690;
struct C_c0690_2;
struct C_c0690_1;
struct C_c0690 {
    void f_c0690();
    C_c0690_1* m0;
    void* m8;
};
struct C_c0690_2 {
    void sub_00c1a80();
};
struct C_c0690_1 {
    char _0[0x2c0];
    C_c0690_2 m2c0;
};
void C_c0690::f_c0690() {
    C_c0690_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m0->m2c0.sub_00c1a80();
}
}

namespace at_c0980 {
struct C_c0980;
struct C_c0980_1;
struct C_c0980 {
    unsigned long f_c0980();
    char _0[0x8];
    C_c0980_1* m8;
    Owner* m10;
};
struct C_c0980_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x29c];
    void* m2e0;
    char _2e8[0x224];
    unsigned char m50c;
};
unsigned long C_c0980::f_c0980() {
    unsigned long x0_1;
    Owner* x20_1;
    bool x21_1;
    C_c0980_1* x8_1;
    C_c0980_1* x8_4;
    x8_1 = m8;
    x20_1 = m10;
    if (!x20_1) {
        goto Lc09b0;
    }
n1:;
    x20_1->__add_shared();
Lc09b0:;
    x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        goto Lc0a14;
    }
Lc09dc:;
    if (!x21_1) {
        goto Lc0a30;
    }
Lc09e0:;
    x8_4 = m8;
    if (!x8_4->m2e0) {
        goto Lc0a30;
    }
n5:;
    x0_1 = x8_4->m50c != 0;
Lc09f8:;
    return x0_1;
Lc0a14:;
    x20_1->__release_shared();
    goto Lc09dc;
Lc0a30:;
    x0_1 = 1;
    goto Lc09f8;
}
}

namespace at_c1db0 {
struct Own;
struct C_c1db0;
struct C_c1db0_1;
struct C_c1db0_2;
struct C_c1db0 {
    void f_c1db0(C_c1db0_2* x1);
    C_c1db0_1* m0;
    Owner* m8;
    char _10[0x10];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    char _50[0x1a0];
    unsigned m1f0;
};
struct C_c1db0_1 {
    void sub_0fb68e0(void*);
};
struct C_c1db0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void C_c1db0::f_c1db0(C_c1db0_2* x1) {
    C_c1db0_1* x0_1;
    Owner* x21_1;
    Owner* x21_2;
    C_c1db0_1* x8_1;
    void* x8_11;
    void* x8_13;
    x8_1 = m0;
    x21_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x0_1 = m0;
        x21_2 = m8;
        if (x21_2) {
            x21_2->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            if (x21_2) {
                x21_2->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->sub_0fb68e0(x1);
        cw.on = false;
        if (x21_2) {
            x21_2->__release_shared();
        }
    } else {
        m28 = x1->m8;
        x8_11 = x1->m18;
        m48 = x1->m28;
        m38 = x8_11;
        m20 = x1->m0;
        x8_13 = x1->m10;
        m40 = x1->m20;
        m30 = x8_13;
    }
    m1f0 = m1f0 | 13;
}
}

namespace at_c3420 {
struct Own;
struct C_c3420;
struct C_c3420_1;
struct C_c3420_2;
struct C_c3420 {
    void f_c3420(C_c3420_2* x1);
    C_c3420_1* m0;
    Owner* m8;
    char _10[0x10];
    void* m20;
    void* m28;
    char _30[0x1c0];
    unsigned m1f0;
};
struct C_c3420_1 {
    void sub_0fb6e00(void*);
};
struct C_c3420_2 {
    void* m0;
    void* m8;
};
void C_c3420::f_c3420(C_c3420_2* x1) {
    C_c3420_1* x0_1;
    Owner* x21_1;
    Owner* x21_2;
    C_c3420_1* x8_1;
    x8_1 = m0;
    x21_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x0_1 = m0;
        x21_2 = m8;
        if (x21_2) {
            x21_2->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            if (x21_2) {
                x21_2->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->sub_0fb6e00(x1);
        cw.on = false;
        if (x21_2) {
            x21_2->__release_shared();
        }
    } else {
        m28 = x1->m8;
        m20 = x1->m0;
    }
    m1f0 = m1f0 | 13;
}
}

namespace at_c3990 {
struct Own;
struct C_c3990;
struct C_c3990_1;
struct C_c3990_2;
struct C_c3990 {
    void f_c3990(C_c3990_2* x1);
    C_c3990_1* m0;
    Owner* m8;
    char _10[0x20];
    void* m30;
    void* m38;
    char _40[0x1b0];
    unsigned m1f0;
};
struct C_c3990_1 {
    void sub_0fb73c0(void*);
};
struct C_c3990_2 {
    void* m0;
    void* m8;
};
void C_c3990::f_c3990(C_c3990_2* x1) {
    C_c3990_1* x0_1;
    Owner* x21_1;
    Owner* x21_2;
    C_c3990_1* x8_1;
    x8_1 = m0;
    x21_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x0_1 = m0;
        x21_2 = m8;
        if (x21_2) {
            x21_2->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            if (x21_2) {
                x21_2->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->sub_0fb73c0(x1);
        cw.on = false;
        if (x21_2) {
            x21_2->__release_shared();
        }
    } else {
        m38 = x1->m8;
        m30 = x1->m0;
    }
    m1f0 = m1f0 | 13;
}
}

namespace at_c3af0 {
struct C_c3af0_4;
struct C_c3af0;
struct C_c3af0_1;
struct C_c3af0_2;
struct C_c3af0_3;
struct C_c3af0_5;
struct C_c3af0_4 {
    float sub_00c1640(void*);
};
struct C_c3af0 {
    float f_c3af0(C_c3af0_3* x1);
    char _0[0x20];
    C_c3af0_1* m20;
    char _28[0x8];
    unsigned m30;
    char _34[0xc];
    C_c3af0_4 m40;
    char _41[0x1ff];
    unsigned m240;
    char _244[0x8];
    unsigned char m24c;
};
struct C_c3af0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual C_c3af0_5* v6(void*);
};
struct C_c3af0_2 {
    void* m0;
};
struct C_c3af0_3 {
    char _0[0x14];
    unsigned m14;
};
struct C_c3af0_5 {
    void sub_00c1640(void*);
};
C_c3af0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
float C_c3af0::f_c3af0(C_c3af0_3* x1) {
    m30 = x1->m14;
    C_c3af0_1* x0_1 = m20;
    if (x0_1) {
        x0_1->v6(x1)->sub_00c1640(x1);
        float s0_1 = m40.sub_00c1640(x1);
        m240 = 0;
        m24c = 1;
        return s0_1;
    }
    C_c3af0_2* x0_5 = lib___cxa_allocate_exception(8);
    x0_5->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_5, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_c6250 {
struct C_c6250;
struct C_c6250_1;
struct C_c6250_4;
struct C_c6250_2;
struct C_c6250_3;
struct C_c6250 {
    C_c6250_1 f_c6250();
    char _0[0x8];
    C_c6250_2* m8;
};
struct C_c6250_1 {
    C_c6250_1() {}
    C_c6250_1(const C_c6250_1&);
    void* m0;
};
struct C_c6250_4 {
    void sub_00c2120(V4);
};
struct C_c6250_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x28c];
    C_c6250_4 m2d0;
    char _2d1[0x1f];
    void* m2f0;
    char _2f8[0x224];
    unsigned char m51c;
};
struct C_c6250_3 {
    float m0;
};
extern C_c6250_3 data_1cc6e88;
C_c6250_1 C_c6250::f_c6250() {
    C_c6250_1 result;
    C_c6250_2* x9_1 = m8;
    if ((x9_1->m40 & 1073742103) != 279 || !x9_1->m2f0 || x9_1->m51c != 0) {
        result.m0 = nullptr;
        return result;
    }
    x9_1->m2d0.sub_00c2120(vOne(data_1cc6e88.m0));
    result.m0 = nullptr;
    return result;
}
}

namespace at_c62c0 {
struct C_c62c0;
struct C_c62c0_1;
struct C_c62c0 {
    void sub_00bfda0(void*, void*, void*, unsigned, float);
    void f_c62c0(void* x1, void* x2, unsigned p3, float s0);
};
struct C_c62c0_1 {
    void* m0;
    void* m8;
};
void C_c62c0::f_c62c0(void* x1, void* x2, unsigned p3, float s0) {
    C_c62c0_1 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_00bfda0(x1, x2, &fr0, p3, s0);
    cw.on = false;
}
}

namespace at_c62f0 {
struct C_c62f0_0;
struct C_c62f0_1;
struct C_c62f0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_c62f0_1 {
    char _0[0x20];
    C_c62f0_0* m20;
};
void f_c62f0(C_c62f0_1* x0) {
    C_c62f0_0* x0_1 = x0->m20;
    if ((void*)x0 != (void*)x0_1) {
        if (!x0_1) {
            return;
        }
        x0_1->v5();
        return;
    }
    x0_1->v4();
}
}

namespace at_c73e0 {
struct C_c73e0;
struct C_c73e0_1;
struct C_c73e0_3;
struct C_c73e0_2;
struct C_c73e0 {
    void* f_c73e0();
    char _0[0x8];
    C_c73e0_1* m8;
};
struct C_c73e0_1 {
    char _0[0x2b8];
    C_c73e0_2* m2b8;
};
struct C_c73e0_3 {
};
struct C_c73e0_2 {
    char _0[0x150];
    C_c73e0_3 m150;
};
void* C_c73e0::f_c73e0() {
    return &m8->m2b8->m150;
}
}

namespace at_c7a50 {
struct C_c7a50;
struct C_c7a50_2;
struct C_c7a50_1;
struct C_c7a50 {
    void f_c7a50();
    C_c7a50_1* m0;
    void* m8;
};
struct C_c7a50_2 {
    void sub_00c1a80();
};
struct C_c7a50_1 {
    char _0[0x2d0];
    C_c7a50_2 m2d0;
};
void C_c7a50::f_c7a50() {
    C_c7a50_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m0->m2d0.sub_00c1a80();
}
}

namespace at_c7d50 {
struct C_c7d50;
struct C_c7d50_1;
struct C_c7d50 {
    unsigned long f_c7d50();
    C_c7d50_1* m0;
    Owner* m8;
};
struct C_c7d50_1 {
    char _0[0x2f0];
    void* m2f0;
    char _2f8[0x224];
    unsigned char m51c;
};
unsigned long C_c7d50::f_c7d50() {
    unsigned long x0_3;
    Owner* x20_1;
    bool x21_1;
    C_c7d50_1* x8_1;
    C_c7d50_1* x8_4;
    x8_1 = m0;
    x20_1 = m8;
    if (!x20_1) {
        goto Lc7d80;
    }
n1:;
    x20_1->__add_shared();
Lc7d80:;
    x21_1 = isAlive((const void*)x8_1);
    if (x20_1) {
        goto Lc7dd8;
    }
Lc7dac:;
    if (!x21_1) {
        goto Lc7df4;
    }
Lc7db0:;
    x8_4 = m0;
    if (!x8_4->m2f0) {
        goto Lc7df4;
    }
n5:;
    x0_3 = x8_4->m51c != 0;
    goto Lc7df8;
Lc7dd8:;
    x20_1->__release_shared();
    goto Lc7dac;
Lc7df4:;
    x0_3 = 1;
Lc7df8:;
    return x0_3;
}
}

namespace at_c8c40 {
struct C_c8c40_2;
struct C_c8c40;
struct C_c8c40_1;
struct C_c8c40_2 {
    void sub_00c44f0(void*);
};
struct C_c8c40 {
    V4 sub_00c89d0();
    void f_c8c40(V4 q0);
    char _0[0x30];
    C_c8c40_2 m30;
    char _31[0xcf];
    V4 m100;
    char _110[0x20];
    V4 m130;
};
struct C_c8c40_1 {
    V4 m0;
};
void C_c8c40::f_c8c40(V4 q0) {
    C_c8c40_1 fr10;
    V4 sp0qa = vSub(q0, sub_00c89d0());
    m30.sub_00c44f0(&fr10);
    m100 = vSub(sp0qa, vAdd(fr10.m0, m130));
}
}

namespace at_c9940 {
struct C_c9940_4;
struct C_c9940;
struct C_c9940_1;
struct C_c9940_2;
struct C_c9940_3;
struct C_c9940_4 {
};
struct C_c9940 {
    void sub_00cc640(void*) noexcept;
    void sub_0fac040() noexcept;
    void f_c9940() noexcept;
    char _0[0x48];
    C_c9940_3* m48;
    Owner* m50;
    char _58[0x18];
    void* m70;
    void* m78;
    char _80[0x8];
    C_c9940_4 m88;
    char _89[0x47];
    void* md0;
    void* md8;
};
struct C_c9940_1 {
    void* m0;
    void* m8;
};
struct C_c9940_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_c9940_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_c9940_3 {
    char _0[0x80];
    C_c9940_2* m80;
};
extern C_c9940_1 data_1cc6e10;
void C_c9940::f_c9940() noexcept {
    C_c9940_1* x8_6;
    void* x8_1 = m70;
    void* x20_1 = m78;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        sub_0fac040();
        return;
    }
    sub_00cc640(&m88);
    Owner* x0_3 = m50->lock();
    C_c9940_2* x21_2 = m48->m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            x21_2->sub_0fb63e0();
        }
        x8_6 = &x21_2->mb0;
    } else {
        x8_6 = &data_1cc6e10;
    }
    md8 = x8_6->m8;
    md0 = x8_6->m0;
    if (x0_3) {
        x0_3->__release_shared();
    }
}
}

namespace at_c9a90 {
struct C_c9a90;
struct C_c9a90_1;
struct C_c9a90 {
    void sub_00cc4c0(void*);
    void f_c9a90() noexcept;
    char _0[0x70];
    void* m70;
    Owner* m78;
};
struct C_c9a90_1 {
    void* m0;
    void* m8;
};
void C_c9a90::f_c9a90() noexcept {
    C_c9a90_1 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    sub_00cc4c0(&fr0);
    Owner* x19_1 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_cc3e0 {
struct C_cc3e0;
struct C_cc3e0_1;
struct C_cc3e0_2;
struct C_cc3e0 {
    C_cc3e0_1 f_cc3e0();
    char _0[0x8];
    C_cc3e0_2* m8;
};
struct C_cc3e0_1 {
    C_cc3e0_1() {}
    C_cc3e0_1(const C_cc3e0_1&);
    void* m0;
};
struct C_cc3e0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_cc3e0_1 C_cc3e0::f_cc3e0() {
    C_cc3e0_1 result;
    C_cc3e0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v18();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_cce60 {
struct C_cce60;
struct C_cce60_1;
struct C_cce60 {
    void f_cce60(void* x1);
    char _0[0x8];
    C_cce60_1* m8;
};
struct C_cce60_1 {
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
    virtual void v17(void*);
};
void C_cce60::f_cce60(void* x1) {
    m8->v17(x1);
}
}

namespace at_cd0b0 {
struct C_cd0b0;
struct C_cd0b0_1;
struct C_cd0b0 {
    void f_cd0b0(void* x1);
    char _0[0x8];
    C_cd0b0_1* m8;
};
struct C_cd0b0_1 {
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
    virtual void v16(void*);
};
void C_cd0b0::f_cd0b0(void* x1) {
    m8->v16(x1);
}
}

}
// family 0x00c0690 _ZN3per8at_c06907C_c06907f_c0690Ev
// family 0x00c0980 _ZN3per8at_c09807C_c09807f_c0980Ev
// family 0x00c1db0 _ZN3per8at_c1db07C_c1db07f_c1db0EPNS0_9C_c1db0_2E
// family 0x00c3420 _ZN3per8at_c34207C_c34207f_c3420EPNS0_9C_c3420_2E
// family 0x00c3990 _ZN3per8at_c39907C_c39907f_c3990EPNS0_9C_c3990_2E
// family 0x00c3af0 _ZN3per8at_c3af07C_c3af07f_c3af0EPNS0_9C_c3af0_3E
// family 0x00c6250 _ZN3per8at_c62507C_c62507f_c6250Ev
// family 0x00c62c0 _ZN3per8at_c62c07C_c62c07f_c62c0EPvS2_jf
// family 0x00c62f0 _ZN3per8at_c62f07f_c62f0EPNS0_9C_c62f0_1E
// family 0x00c73e0 _ZN3per8at_c73e07C_c73e07f_c73e0Ev
// family 0x00c7a50 _ZN3per8at_c7a507C_c7a507f_c7a50Ev
// family 0x00c7d50 _ZN3per8at_c7d507C_c7d507f_c7d50Ev
// family 0x00c8c40 _ZN3per8at_c8c407C_c8c407f_c8c40EDv4_f
// family 0x00c9940 _ZN3per8at_c99407C_c99407f_c9940Ev
// family 0x00c9a90 _ZN3per8at_c9a907C_c9a907f_c9a90Ev
// family 0x00cc3e0 _ZN3per8at_cc3e07C_cc3e07f_cc3e0Ev
// family 0x00cce60 _ZN3per8at_cce607C_cce607f_cce60EPv
// family 0x00cd0b0 _ZN3per8at_cd0b07C_cd0b07f_cd0b0EPv
