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
namespace at_300110 {
struct C_300110;
struct C_300110_2;
struct C_300110_1;
struct C_300110 {
    void f_300110(void* x1, C_300110_1* x2);
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0xf5b];
    unsigned char mffd;
    char _ffe[0x6a6];
    float m16a4;
    char _16a8[0xc];
    float m16b4;
    signed char m16b8;
    signed char m16b9;
};
struct C_300110_2 {
    void sub_0154460(unsigned);
};
struct C_300110_1 {
    char _0[0x20];
    C_300110_2 m20;
};
void C_300110::f_300110(void* x1, C_300110_1* x2) {
    if ((int)m16b8 >= (int)m16b9) {
        x2->m20.sub_0154460(ma0);
        m16b9 = 10;
        m16b4 = 0.1f;
        m16b8 = 0;
    }
    if (mffd - 16 >= 3u) {
        m16a4 = 0.8f;
    }
}
}

namespace at_300a90 {
struct C_300a90_0;
struct C_300a90_1;
struct C_300a90_2;
struct C_300a90_3;
struct C_300a90_4;
struct C_300a90_5;
struct C_300a90_6;
struct C_300a90_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_300a90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
};
struct C_300a90_2 {
    char _0[0xa0];
    C_300a90_6* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_300a90_3 {
    char _0[0x1570];
    C_300a90_2* m1570;
    char _1578[0x28];
    void* m15a0;
    Owner* m15a8;
};
struct C_300a90_4 {
    void* m0;
    Owner* m8;
};
struct C_300a90_5 {
    C_300a90_3* m0;
    void* m8;
    Owner* m10;
};
struct C_300a90_6 {
    char _0[0x8];
    C_300a90_0* m8;
    C_300a90_1* m10;
};
void sub_02bbd80(void*) noexcept;
void sub_1055830(void*, unsigned, void*, float);
unsigned f_300a90(C_300a90_5* x0) {
    Owner* x0_1;
    C_300a90_0* x0_3;
    unsigned x0_4;
    C_300a90_1* x0_5;
    unsigned x0_6;
    C_300a90_2* x0_7;
    C_300a90_1* x0_8;
    Owner* x19_1;
    Owner* x20_3;
    unsigned x20_4;
    C_300a90_3* x21_1;
    C_300a90_2* x8_11;
    C_300a90_2* x8_2;
    C_300a90_2* x8_6;
    void* x8_801;
    void* x9_1;
    C_300a90_4 fr0;
    x0_1 = x0->m10;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x21_1 = x0->m0;
    x19_1 = x0_1->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x9_1 = x0->m8;
    goto n2;
lock1o:;
    x9_1 = nullptr;
n2:;
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
    } else {
        goto L300bb8;
    }
L300b00:;
    x8_2 = x21_1->m1570;
    if ((int)x8_2->mb8 < 2) {
        goto L300bdc;
    }
n5:;
    x0_3 = x8_2->ma0->m8;
    if (!x0_3) {
        goto L300bdc;
    }
n6:;
    {
    auto c12_ = [&]() INLINE {
        sub_02bbd80(x19_1);
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_4 = x0_3->v8(0);
    c12.on = false;
    }
    if (!(x0_4 >> 0 & 1)) {
        goto L300bdc;
    }
n7:;
    x8_6 = x21_1->m1570;
    if ((int)x8_6->mb8 < 3) {
        goto L300bdc;
    }
n8:;
    x0_5 = x8_6->ma0->m10;
    if (!x0_5) {
        goto L300bdc;
    }
n9:;
    {
    auto c13_ = [&]() INLINE {
        sub_02bbd80(x19_1);
    };
    x0_6 = x0_5->v8(0);
    Guard<decltype(c13_)> c13{c13_, true};
    c13.on = false;
    }
    if (!(x0_6 >> 0 & 1)) {
        goto L300bdc;
    }
n10:;
    x0_7 = x21_1->m1570;
    x8_801 = x21_1->m15a0;
    x20_3 = x21_1->m15a8;
    fr0.m0 = x8_801;
    fr0.m8 = x20_3;
    if (x20_3) {
        goto L300be4;
    }
L300b74:;
    {
    auto c14_ = [&]() INLINE {
        if (x20_3) {
            x20_3->__release_shared();
        }
        sub_02bbd80(x19_1);
    };
    Guard<decltype(c14_)> c14{c14_, true};
    sub_1055830(x0_7, 2, &fr0, 0.0f);
    c14.on = false;
    }
    if (x20_3) {
        goto n15;
    }
L300b88:;
    x8_11 = x21_1->m1570;
    if ((int)x8_11->mb8 < 3) {
        goto L300bb8;
    }
n13:;
    x0_8 = x8_11->ma0->m10;
    if (!x0_8) {
        goto L300bb8;
    }
n14:;
    {
    auto c15_ = [&]() INLINE {
        sub_02bbd80(x19_1);
    };
    x0_8->v15();
    Guard<decltype(c15_)> c15{c15_, true};
    c15.on = false;
    }
    goto L300bb8;
    x19_1 = nullptr;
L300bb8:;
    x20_4 = 1;
L300bbc:;
    sub_02bbd80(x19_1);
    return x20_4;
L300bdc:;
    x20_4 = 0;
    goto L300bbc;
L300be4:;
    x20_3->__add_shared();
    goto L300b74;
n15:;
    x20_3->__release_shared();
    goto L300b88;
}
}

namespace at_301f90 {
struct C_301f90_0;
struct C_301f90_1;
struct C_301f90_2;
struct C_301f90_3;
struct C_301f90_0 {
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
struct C_301f90_1 {
    char _0[0x58];
    C_301f90_0* m58;
    char _60[0x88];
    unsigned char me8;
};
struct C_301f90_2 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x4c2];
    C_301f90_3* m14c0;
    char _14c8[0xe8];
    C_301f90_1* m15b0;
};
struct C_301f90_3 {
    char _0[0x40];
    unsigned m40;
};
void f_301f90(C_301f90_2* x0) noexcept {
    C_301f90_0* x0_1;
    C_301f90_0* x0_2;
    unsigned x8_1;
    C_301f90_1* x8_2;
    bool x8_3;
    C_301f90_1* x9_8;
    bool x9_9;
    x8_1 = x0->mffd;
    if (x8_1 != 18) {
        if (x8_1 == 0) {
            x8_2 = x0->m15b0;
            x0_1 = x8_2->m58;
            x8_2->me8 = 0;
            if (x0_1) {
                x8_3 = isActive((const void*)x0_1);
                x0_1->m40 = x0_1->m40 & 0xfffffffe;
                if (x8_3 != isActive((const void*)x0_1)) {
                    x0_1->v10();
                }
            }
        } else {
L302004:;
            x0->m15b0->me8 = 1;
        }
    } else {
        if ((x0->m14c0->m40 & 1073741847) == 23) {
            goto L302004;
        }
        auto v_29_ = x0->m15b0;
        x9_8 = v_29_;
        x0_2 = x9_8->m58;
        x9_8->me8 = 0;
        if (x0_2) {
            x9_9 = isActive((const void*)x0_2);
            x0_2->m40 = x0_2->m40 & 0xfffffffe;
            if (x9_9 != isActive((const void*)x0_2)) {
                x0_2->v10();
            }
        }
    }
}
}

namespace at_302060 {
struct C_302060;
struct C_302060_4;
struct C_302060_1;
struct C_302060_2;
struct C_302060_3;
struct C_302060 {
    void f_302060() noexcept;
    char _0[0x14c0];
    C_302060_3* m14c0;
    char _14c8[0x1dc];
    float m16a4;
};
struct C_302060_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_302060_1 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_302060_4 m280;
};
struct C_302060_2 {
    float m0;
};
struct C_302060_3 {
    char _0[0x148];
    C_302060_1* m148;
};
extern C_302060_2 data_1cc6e88;
void C_302060::f_302060() noexcept {
    float s0_2 = m16a4 - data_1cc6e88.m0;
    if (s0_2 < 0.0f) {
        s0_2 = 0.0f;
    }
    m16a4 = s0_2;
    if (s0_2 > 0.0f) {
        C_302060_1* x8_3 = m14c0->m148;
        unsigned x9_1 = x8_3->m26d;
        x8_3->m26d = 1;
        if (x9_1 == 0) {
            itself(x8_3->m280).v6(0);
        }
    }
}
}

namespace at_303930 {
struct C_303930;
struct C_303930_1;
struct C_303930_2;
struct C_303930_3;
struct C_303930_4;
struct C_303930 {
    void f_303930();
    char _0[0x14b0];
    C_303930_2* m14b0;
    char _14b8[0x8];
    C_303930_1* m14c0;
    char _14c8[0x108];
    C_303930_3* m15d0;
    char _15d8[0x8];
    C_303930_4* m15e0;
};
struct C_303930_1 {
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
struct C_303930_2 {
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
struct C_303930_3 {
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
struct C_303930_4 {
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
void C_303930::f_303930() {
    C_303930_1* x0_1 = m14c0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    m14b0->v21(0);
    m15d0->v21(0);
    m15e0->v21(0);
}
}

namespace at_3039d0 {
struct C_3039d0;
struct C_3039d0_1;
struct C_3039d0_2;
struct C_3039d0_3;
struct C_3039d0_4;
struct C_3039d0_5;
struct C_3039d0 {
    void f_3039d0();
    char _0[0x14b0];
    C_3039d0_3* m14b0;
    char _14b8[0x8];
    C_3039d0_2* m14c0;
    char _14c8[0x108];
    C_3039d0_4* m15d0;
    char _15d8[0x8];
    C_3039d0_5* m15e0;
    char _15e8[0x18];
    C_3039d0_1* m1600;
    char _1608[0x98];
    void* m16a0;
};
struct C_3039d0_1 {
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
};
struct C_3039d0_2 {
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
struct C_3039d0_3 {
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
struct C_3039d0_4 {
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
struct C_3039d0_5 {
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
void C_3039d0::f_3039d0() {
    m16a0 = nullptr;
    *(unsigned short*)((char*)this + 5805) = 0;
    *(unsigned*)((char*)this + 5801) = 0;
    C_3039d0_1* x0_1 = m1600;
    x0_1->v24();
    C_3039d0_2* x0_2 = m14c0;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_3039d0_3* x0_3 = m14b0;
    x0_3->v21(1);
    C_3039d0_4* x0_4 = m15d0;
    x0_4->v21(1);
    m15e0->v21(1);
}
}

namespace at_303aa0 {
struct C_303aa0;
struct C_303aa0_1;
struct C_303aa0_2;
struct C_303aa0 {
    void f_303aa0();
    char _0[0x14d0];
    C_303aa0_1* m14d0;
    char _14d8[0x8];
    void* m14e0;
    Owner* m14e8;
    char _14f0[0x18c];
    unsigned m167c;
};
struct C_303aa0_1 {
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
struct C_303aa0_2 {
    void* m0;
    Owner* m8;
};
void C_303aa0::f_303aa0() {
    C_303aa0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_303aa0_2 fr0;
    x0_1 = m14d0;
    fr0.m0 = m14e0;
    x8_2 = m14e8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m167c = 0;
}
}

namespace at_303d10 {
struct C_303d10_1;
struct C_303d10;
struct C_303d10_2;
struct C_303d10_1 {
    void sub_0300e40(unsigned);
};
struct C_303d10 {
    void f_303d10();
    char _0[0xff0];
    C_303d10_1 mff0;
    char _ff1[0x4df];
    C_303d10_2* m14d0;
};
struct C_303d10_2 {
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
};
void C_303d10::f_303d10() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_0300e40(3);
        return;
    }
}
}

namespace at_3040d0 {
struct C_3040d0;
struct C_3040d0_1;
struct C_3040d0_2;
struct C_3040d0_3;
struct C_3040d0_4;
struct C_3040d0_5;
struct C_3040d0_6;
struct C_3040d0 {
    void f_3040d0();
    char _0[0x14d0];
    C_3040d0_1* m14d0;
    char _14d8[0x58];
    void* m1530;
    Owner* m1538;
    char _1540[0xb0];
    C_3040d0_3* m15f0;
};
struct C_3040d0_1 {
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
struct C_3040d0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_3040d0_3 {
    char _0[0x58];
    C_3040d0_2* m58;
};
struct C_3040d0_4 {
    void* m0;
    unsigned long m8;
};
struct C_3040d0_5 {
    void* m0;
    Owner* m8;
};
struct C_3040d0_6 {
    void* m0;
    unsigned long m8;
};
extern char data_16dc7b9;
extern char data_16eb829;
void C_3040d0::f_3040d0() {
    C_3040d0_1* x0_1;
    C_3040d0_2* x0_2;
    C_3040d0_2* x0_3;
    C_3040d0_3* x19_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3040d0_4 fr20;
    C_3040d0_5 fr10;
    C_3040d0_6 fr0;
    x0_1 = m14d0;
    fr10.m0 = m1530;
    x8_2 = m1538;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m15f0;
    fr0.m0 = &data_16eb829;
    fr0.m8 = 9;
    x0_2 = x19_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr0);
        x0_3 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr0);
    }
}
}

namespace at_304220 {
struct C_304220_1;
struct C_304220;
struct C_304220_2;
struct C_304220_1 {
    void sub_0300e40(unsigned);
};
struct C_304220 {
    void f_304220();
    char _0[0xff0];
    C_304220_1 mff0;
    char _ff1[0x4df];
    C_304220_2* m14d0;
};
struct C_304220_2 {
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
};
void C_304220::f_304220() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_0300e40(1);
        return;
    }
}
}

namespace at_304360 {
struct C_304360_1;
struct C_304360;
struct C_304360_2;
struct C_304360_1 {
    void sub_0300e40(unsigned);
};
struct C_304360 {
    void f_304360();
    char _0[0xff0];
    C_304360_1 mff0;
    char _ff1[0x4df];
    C_304360_2* m14d0;
};
struct C_304360_2 {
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
};
void C_304360::f_304360() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_0300e40(7);
        return;
    }
}
}

namespace at_304630 {
struct C_304630;
struct C_304630_1;
struct C_304630_2;
struct C_304630 {
    void f_304630();
    char _0[0x14b0];
    C_304630_2* m14b0;
    char _14b8[0x1cc];
    float m1684;
};
struct C_304630_1 {
    V4 m0;
};
struct C_304630_2 {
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
    virtual void v29(void*);
};
void C_304630::f_304630() {
    C_304630_1 fr0;
    C_304630_2* x8_1 = m14b0;
    fr0.m0 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1684);
    x8_1->v29(&fr0);
}
}

namespace at_304a50 {
struct C_304a50;
struct C_304a50_1;
struct C_304a50_2;
struct C_304a50_3;
struct C_304a50_4;
struct C_304a50_5;
struct C_304a50_6;
struct C_304a50_7;
struct C_304a50_8;
struct C_304a50_9;
struct C_304a50 {
    void f_304a50(unsigned char p1);
    char _0[0x14d0];
    C_304a50_1* m14d0;
    char _14d8[0x58];
    void* m1530;
    Owner* m1538;
    char _1540[0xb0];
    C_304a50_4* m15f0;
    char _15f8[0x8];
    C_304a50_6* m1600;
    char _1608[0x28];
    C_304a50_3* m1630;
    Owner* m1638;
};
struct C_304a50_1 {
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
struct C_304a50_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_304a50_3 {
    void sub_02c9a20();
};
struct C_304a50_4 {
    char _0[0x58];
    C_304a50_2* m58;
};
struct C_304a50_5 {
    void sub_02b75a0();
};
struct C_304a50_6 {
    char _0[0xce];
    unsigned char mce;
    unsigned char mcf;
    unsigned char md0;
    unsigned char md1;
    unsigned char md2;
    unsigned char md3;
    unsigned char md4;
    unsigned char md5;
    unsigned char md6;
    unsigned char md7;
    unsigned char md8;
    unsigned char md9;
};
struct C_304a50_7 {
    void* m0;
    unsigned long m8;
};
struct C_304a50_8 {
    void* m0;
    Owner* m8;
};
struct C_304a50_9 {
    void* m0;
    unsigned long m8;
};
extern char data_16d3a95;
extern char data_16dc7b9;
void C_304a50::f_304a50(unsigned char p1) {
    C_304a50_1* x0_1;
    C_304a50_2* x0_2;
    C_304a50_2* x0_3;
    Owner* x0_4;
    C_304a50_3* x19_2;
    Owner* x20_1;
    C_304a50_4* x20_2;
    C_304a50_5* x20_3;
    C_304a50_6* x8_1;
    Owner* x8_4;
    C_304a50_7 fr20;
    C_304a50_8 fr10;
    C_304a50_9 fr0;
    x8_1 = m1600;
    if (x8_1->mce != p1 && x8_1->mcf != p1 && x8_1->md0 != p1 && x8_1->md1 != p1 && x8_1->md2 != p1 && x8_1->md3 != p1 && x8_1->md4 != p1 && x8_1->md5 != p1 && x8_1->md6 != p1 && x8_1->md7 != p1 && x8_1->md8 != p1 && x8_1->md9 != p1) {
        x0_1 = m14d0;
        fr10.m0 = m1530;
        x8_4 = m1538;
        fr10.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_4e = fr10.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_1->v17(&fr10, 0.10000000149011612f, 0.0f);
        c3.on = false;
        }
        x20_1 = fr10.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x20_2 = m15f0;
        fr0.m0 = &data_16d3a95;
        fr0.m8 = 11;
        x0_2 = x20_2->m58;
        if (x0_2) {
            fr20.m0 = &data_16dc7b9;
            fr20.m8 = 5;
            x0_2->sub_10d4ee0(&fr20, &fr0);
            x0_3 = x20_2->m58;
            fr20.m0 = &data_16dc7b9;
            fr20.m8 = 5;
            x0_3->sub_10d4410(&fr20, &fr0);
        }
        x0_4 = m1638;
        if (x0_4) {
            x20_3 = (C_304a50_5*)x0_4->lock();
        } else {
            x20_3 = nullptr;
        }
        if (!x20_3) {
            x19_2 = nullptr;
        } else {
            x19_2 = m1630;
        }
        if (isAlive(Copy((const void*)x19_2, (Owner*)x20_3))) {
            x19_2->sub_02c9a20();
        }
        x20_3->sub_02b75a0();
    }
}
}

namespace at_304d10 {
struct C_304d10 {
    void f_304d10();
    char _0[0x16aa];
    unsigned char m16aa;
};
void C_304d10::f_304d10() {
    m16aa = 1;
}
}

namespace at_304e10 {
struct C_304e10_1;
struct C_304e10;
struct C_304e10_2;
struct C_304e10_1 {
    void sub_0300e40(unsigned);
};
struct C_304e10 {
    void f_304e10();
    char _0[0xff0];
    C_304e10_1 mff0;
    char _ff1[0x4df];
    C_304e10_2* m14d0;
};
struct C_304e10_2 {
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
};
void C_304e10::f_304e10() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_0300e40(11);
        return;
    }
}
}

namespace at_305150 {
struct C_305150;
struct C_305150_1;
struct C_305150_2;
struct C_305150_3;
struct C_305150 {
    void f_305150();
    char _0[0x14b0];
    C_305150_2* m14b0;
    char _14b8[0x8];
    C_305150_3* m14c0;
    char _14c8[0x1bc];
    float m1684;
};
struct C_305150_1 {
    V4 m0;
};
struct C_305150_2 {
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
    virtual void v29(void*);
};
struct C_305150_3 {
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
void C_305150::f_305150() {
    C_305150_1 fr0;
    C_305150_2* x0_1 = m14b0;
    fr0.m0 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1684);
    x0_1->v29(&fr0);
    C_305150_3* x0_2 = m14c0;
    unsigned x8_5 = x0_2->m40;
    if ((x8_5 & 1073741847) == 23) {
        x0_2->m40 = x8_5 & 0xfffffffe;
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
}
}

namespace at_3051d0 {
struct C_3051d0;
struct C_3051d0_1;
struct C_3051d0 {
    void f_3051d0();
    char _0[0x14b0];
    C_3051d0_1* m14b0;
};
struct C_3051d0_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_3051d0::f_3051d0() {
    m14b0->m1c4 = 0;
}
}

namespace at_3051e0 {
struct C_3051e0_1;
struct C_3051e0;
struct C_3051e0_1 {
    void sub_0300e40(unsigned);
};
struct C_3051e0 {
    void f_3051e0();
    char _0[0xff0];
    C_3051e0_1 mff0;
    char _ff1[0x6bc];
    unsigned char m16ad;
    unsigned char m16ae;
};
void C_3051e0::f_3051e0() {
    if (m16ae != 0) {
        mff0.sub_0300e40(15);
        return;
    }
    if (m16ad != 0) {
        mff0.sub_0300e40(13);
        return;
    }
}
}

namespace at_305220 {
struct C_305220;
struct C_305220_1;
struct C_305220 {
    void f_305220();
    char _0[0x14b0];
    C_305220_1* m14b0;
};
struct C_305220_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_305220::f_305220() {
    m14b0->m1c4 = 1;
}
}

namespace at_305230 {
struct C_305230;
struct C_305230_1;
struct C_305230 {
    void f_305230();
    char _0[0x14b0];
    C_305230_1* m14b0;
    char _14b8[0x1c4];
    unsigned m167c;
};
struct C_305230_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_305230::f_305230() {
    m14b0->m1c4 = 0;
    m167c = 0;
}
}

namespace at_305240 {
struct C_305240_3;
struct C_305240;
struct C_305240_1;
struct C_305240_2;
struct C_305240_3 {
    void sub_0300e40(unsigned);
};
struct C_305240 {
    void f_305240();
    char _0[0xff0];
    C_305240_3 mff0;
    char _ff1[0x68b];
    float m167c;
};
struct C_305240_1 {
    float m0;
};
struct C_305240_2 {
    float m0;
};
extern C_305240_1 data_16afea8;
extern C_305240_2 data_1cc6e88;
void C_305240::f_305240() {
    float s0_2 = data_1cc6e88.m0 + m167c;
    float t2 = data_16afea8.m0;
    m167c = s0_2;
    if (!(s0_2 >= t2)) {
        return;
    }
    mff0.sub_0300e40(14);
}
}

namespace at_3052a0 {
struct C_3052a0_0;
struct C_3052a0_2;
struct C_3052a0_1;
struct C_3052a0_0 {
    unsigned char m0;
};
struct C_3052a0_2 {
};
struct C_3052a0_1 {
    char _0[0xff0];
    C_3052a0_2 mff0;
    char _ff1[0x6bd];
    C_3052a0_0 m16ae;
};
C_3052a0_1* sub_0300e40(void*, unsigned);
void* f_3052a0(C_3052a0_1* x0) {
    C_3052a0_0* x19_1 = &x0->m16ae;
    if (x19_1->m0 != 0) {
        x0 = sub_0300e40(&x0->mff0, 8);
        x19_1->m0 = 0;
    }
    return x0;
}
}

namespace at_3052e0 {
struct C_3052e0;
struct C_3052e0_1;
struct C_3052e0 {
    void f_3052e0();
    char _0[0x14b0];
    C_3052e0_1* m14b0;
};
struct C_3052e0_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_3052e0::f_3052e0() {
    m14b0->m1c4 = 1;
    *(unsigned*)((char*)this + 5803) = 0;
}
}

namespace at_3055c0 {
struct C_3055c0;
struct C_3055c0_1;
struct C_3055c0_2;
struct C_3055c0_3;
struct C_3055c0 {
    void f_3055c0();
    char _0[0x14b0];
    C_3055c0_2* m14b0;
    char _14b8[0x8];
    C_3055c0_3* m14c0;
    char _14c8[0x1bc];
    float m1684;
};
struct C_3055c0_1 {
    V4 m0;
};
struct C_3055c0_2 {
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
    virtual void v29(void*);
};
struct C_3055c0_3 {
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
void C_3055c0::f_3055c0() {
    C_3055c0_1 fr0;
    C_3055c0_2* x0_1 = m14b0;
    fr0.m0 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1684);
    x0_1->v29(&fr0);
    C_3055c0_3* x0_2 = m14c0;
    unsigned x8_5 = x0_2->m40;
    if ((x8_5 & 1073741847) == 23) {
        unsigned x8_6 = x8_5 | 1;
        x0_2->m40 = x8_6;
        if ((x8_6 & 1073741847) != 23) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
    }
    *(unsigned*)((char*)this + 5803) = 0;
}
}

namespace at_305660 {
struct C_305660_0;
struct C_305660_1;
struct C_305660_2;
struct C_305660_3;
struct C_305660_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_305660_1 {
    void* m0;
    Owner* m8;
};
struct C_305660_2 {
    void* m0;
    C_305660_3* m8;
    void* m10;
    Owner* m18;
    C_305660_0* m20;
    char _28[0x8];
};
struct C_305660_3 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x1608];
    void* m1620;
};
void sub_02bbd80(void*);
void sub_0300810(void*, void*, void*);
void sub_030d590(void*, void*, void*);
extern char data_16cc944;
extern char data_1b77570;
void f_305660(C_305660_3* x0) {
    void* x0_3;
    C_305660_0* x0_4p;
    Owner* x19_1;
    void* x1_1;
    void* x21_1;
    void* x2_1;
    C_305660_1 fr30;
    C_305660_2 fr0;
    x1_1 = x0->m8;
    x2_1 = x0->m10;
    sub_0300810(&fr30, x1_1, x2_1);
    x21_1 = fr30.m0;
    x19_1 = fr30.m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    sub_02bbd80(x19_1);
    x0_3 = x0->m1620;
    fr30.m0 = &data_16cc944;
    fr30.m8 = (Owner*)10;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m0 = &data_1b77570;
    fr0.m8 = x0;
    fr0.m10 = x21_1;
    fr0.m18 = x19_1;
    fr0.m20 = (C_305660_0*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_305660_0* x0_7e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_7e) {
            x0_7e->v4();
        } else {
            if (x0_7e) {
                x0_7e->v5();
            }
        }
        if (!x19_1) {
            return;
        }
        x19_1->__release_weak();
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_030d590(x0_3, &fr30, &fr0);
    c4.on = false;
    }
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_307450 {
struct C_307450;
struct C_307450_4;
struct C_307450_1;
struct C_307450_2;
struct C_307450_5;
struct C_307450_3;
struct C_307450 {
    void f_307450(C_307450_3* x1);
    char _0[0x20];
    C_307450_1* m20;
};
struct C_307450_4 {
};
struct C_307450_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_307450_4 m30;
    char _31[0x1f];
    C_307450_2* m50;
};
struct C_307450_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_307450_5 {
};
struct C_307450_3 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_307450_5 m20;
    char _21[0x1f];
    C_307450_2* m40;
};
extern char data_1b77100;
void C_307450::f_307450(C_307450_3* x1) {
    m20 = nullptr;
    C_307450_1* x0_2 = (C_307450_1*)::operator new(96);
    x0_2->m0 = &data_1b77100;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    x0_2->m20 = x1->m10;
    C_307450_2* x0_3 = x1->m40;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    if (!x0_3) {
        x0_2->m50 = nullptr;
    } else {
        if ((void*)&x1->m20 != (void*)x0_3) {
            x0_2->m50 = x0_3;
            x1->m40 = nullptr;
        } else {
            x0_2->m50 = (C_307450_2*)&x0_2->m30;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m30); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_307500 {
struct C_307500;
struct C_307500_2;
struct C_307500_1;
struct C_307500_4;
struct C_307500_3;
struct C_307500 {
    void f_307500(C_307500_3* x1);
    char _0[0x20];
    C_307500_1* m20;
};
struct C_307500_2 {
    void sub_02e46d0(void*);
};
struct C_307500_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_307500_2 m30;
};
struct C_307500_4 {
};
struct C_307500_3 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_307500_4 m20;
};
extern char data_1b770b8;
void C_307500::f_307500(C_307500_3* x1) {
    m20 = nullptr;
    C_307500_1* x0_2 = (C_307500_1*)::operator new(96);
    x0_2->m0 = &data_1b770b8;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    void* x1_1 = &x1->m20;
    x0_2->m20 = x1->m10;
    C_307500_2* x0_3 = &x0_2->m30;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x0_3->sub_02e46d0(x1_1);
    m20 = x0_2;
}
}

namespace at_307830 {
struct C_307830_0;
struct C_307830_1;
struct C_307830_2;
struct C_307830_0 {
    char _0[0x14c0];
    C_307830_1* m14c0;
};
struct C_307830_1 {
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
struct C_307830_2 {
    C_307830_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbd80(void*);
LOCAL void f_307830(C_307830_2* x0, bool p1) {
    Owner* x19_1;
    C_307830_0* x22_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x22_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        C_307830_1* x0_3 = x22_1->m14c0;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    sub_02bbd80(x19_1);
}
}

namespace at_308010 {
struct C_308010_2;
struct C_308010;
struct C_308010_1;
struct C_308010_2 {
};
struct C_308010 {
    void f_308010();
    void* m0;
    char _8[0x18];
    Owner* m20;
    char _28[0x8];
    C_308010_2 m30;
    char _31[0x1f];
    C_308010_1* m50;
};
struct C_308010_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b77100;
void C_308010::f_308010() {
    m0 = &data_1b77100;
    void* x8_3 = &m30;
    C_308010_1* x0_1p = m50;
    if ((void*)x8_3 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m20;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_30e250 {
struct C_30e250_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbd80(void*);
void sub_0300e40(void*, unsigned);
LOCAL void f_30e250(C_30e250_0* x0) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_0300e40(((char*)x21_1 + 4080), 19);
    }
    sub_02bbd80(x19_1);
}
}

namespace at_30fee0 {
struct C_30fee0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbd80(void*);
void sub_030ffb0(void*, void*, unsigned);
LOCAL void f_30fee0(C_30fee0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_030ffb0(x21_1, x1, 2);
    }
    sub_02bbd80(x19_1);
}
}

}
// family 0x0300110 _ZN3per9at_3001108C_3001108f_300110EPvPNS0_10C_300110_1E
// family 0x0300a90 _ZN3per9at_300a908f_300a90EPNS0_10C_300a90_5E
// family 0x0301f90 _ZN3per9at_301f908f_301f90EPNS0_10C_301f90_2E
// family 0x0302060 _ZN3per9at_3020608C_3020608f_302060Ev
// family 0x0303930 _ZN3per9at_3039308C_3039308f_303930Ev
// family 0x03039d0 _ZN3per9at_3039d08C_3039d08f_3039d0Ev
// family 0x0303aa0 _ZN3per9at_303aa08C_303aa08f_303aa0Ev
// family 0x0303d10 _ZN3per9at_303d108C_303d108f_303d10Ev
// family 0x03040d0 _ZN3per9at_3040d08C_3040d08f_3040d0Ev
// family 0x0304220 _ZN3per9at_3042208C_3042208f_304220Ev
// family 0x0304360 _ZN3per9at_3043608C_3043608f_304360Ev
// family 0x0304630 _ZN3per9at_3046308C_3046308f_304630Ev
// family 0x0304a50 _ZN3per9at_304a508C_304a508f_304a50Eh
// family 0x0304d10 _ZN3per9at_304d108C_304d108f_304d10Ev
// family 0x0304e10 _ZN3per9at_304e108C_304e108f_304e10Ev
// family 0x0305150 _ZN3per9at_3051508C_3051508f_305150Ev
// family 0x03051d0 _ZN3per9at_3051d08C_3051d08f_3051d0Ev
// family 0x03051e0 _ZN3per9at_3051e08C_3051e08f_3051e0Ev
// family 0x0305220 _ZN3per9at_3052208C_3052208f_305220Ev
// family 0x0305230 _ZN3per9at_3052308C_3052308f_305230Ev
// family 0x0305240 _ZN3per9at_3052408C_3052408f_305240Ev
// family 0x03052a0 _ZN3per9at_3052a08f_3052a0EPNS0_10C_3052a0_1E
// family 0x03052e0 _ZN3per9at_3052e08C_3052e08f_3052e0Ev
// family 0x03055c0 _ZN3per9at_3055c08C_3055c08f_3055c0Ev
// family 0x0305660 _ZN3per9at_3056608f_305660EPNS0_10C_305660_3E
// family 0x0307450 _ZN3per9at_3074508C_3074508f_307450EPNS0_10C_307450_3E
// family 0x0307500 _ZN3per9at_3075008C_3075008f_307500EPNS0_10C_307500_3E
// family 0x0307830 _ZN3per9at_3078308f_307830EPNS0_10C_307830_2Eb
// family 0x0308010 _ZN3per9at_3080108C_3080108f_308010Ev
// family 0x030e250 _ZN3per9at_30e2508f_30e250EPNS0_10C_30e250_0E
// family 0x030fee0 _ZN3per9at_30fee08f_30fee0EPNS0_10C_30fee0_0EPv
