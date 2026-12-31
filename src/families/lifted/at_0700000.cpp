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
#include "actor/vec_set.h"

namespace per {
namespace at_7017d0 {
struct C_7017d0_5;
struct C_7017d0_4;
struct C_7017d0;
struct C_7017d0_1;
struct C_7017d0_2;
struct C_7017d0_3;
struct C_7017d0_5 {
    void sub_0702180(unsigned);
};
struct C_7017d0_4 {
};
struct C_7017d0 {
    void f_7017d0();
    char _0[0x80];
    C_7017d0_1* m80;
    C_7017d0_3* m88;
    char _90[0x1d0];
    C_7017d0_4 m260;
    char _261[0xdcf];
    C_7017d0_5 m1030;
    char _1031[0x3e7];
    unsigned m1418;
    char _141c[0x7c];
    C_7017d0_2* m1498;
};
struct C_7017d0_1 {
    void sub_0fb68e0(void*);
};
struct C_7017d0_2 {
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
    char _8[0x268];
    unsigned char m270;
};
struct C_7017d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_7017d0::f_7017d0() {
    C_7017d0_1* x0_1;
    C_7017d0_2* x0_2;
    C_7017d0_3* x20_1;
    C_7017d0_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L701814;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L701868;
    }
L701814:;
    if (!x21_1) {
        goto L701828;
    }
L701818:;
    x0_1 = m80;
    if (!x0_1) {
        goto L701828;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L701828:;
    x0_2 = m1498;
    x0_2->v24();
    m1498->m270 = 1;
    m1030.sub_0702180(0);
    m1418 = 0;
    return;
L701868:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L701818;
    }
    goto L701828;
}
}

namespace at_7037b0 {
struct C_7037b0_2;
struct C_7037b0;
struct C_7037b0_1;
struct C_7037b0_2 {
    void sub_0702180(unsigned);
};
struct C_7037b0 {
    void f_7037b0();
    char _0[0x1030];
    C_7037b0_2 m1030;
    char _1031[0x3bf];
    float m13f0;
    float m13f4;
};
struct C_7037b0_1 {
    float m0;
};
extern C_7037b0_1 data_1cc6e80;
void C_7037b0::f_7037b0() {
    float s0_2 = data_1cc6e80.m0 + m13f0;
    float t2 = m13f4;
    m13f0 = s0_2;
    if (!(s0_2 >= t2)) {
        return;
    }
    m1030.sub_0702180(1);
}
}

namespace at_7037f0 {
struct C_7037f0;
struct C_7037f0_1;
struct C_7037f0_2;
struct C_7037f0 {
    void f_7037f0();
    char _0[0x1000];
    void* m1000;
    Owner* m1008;
    char _1010[0x3d0];
    V4 m13e0;
    char _13f0[0x68];
    C_7037f0_1* m1458;
};
struct C_7037f0_1 {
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
    virtual V4 v17(void*, float, float);
};
struct C_7037f0_2 {
    void* m0;
    Owner* m8;
};
void C_7037f0::f_7037f0() {
    C_7037f0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_7037f0_2 fr0;
    x0_1 = m1458;
    fr0.m0 = m1000;
    x8_2 = m1008;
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
    m13e0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_7038f0 {
struct C_7038f0_1;
struct C_7038f0;
struct C_7038f0_2;
struct C_7038f0_1 {
    void sub_0702180(unsigned);
};
struct C_7038f0 {
    void f_7038f0();
    char _0[0x1030];
    C_7038f0_1 m1030;
    char _1031[0x427];
    C_7038f0_2* m1458;
};
struct C_7038f0_2 {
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
void C_7038f0::f_7038f0() {
    if (!(m1458->v23(0) >> 0 & 1)) {
        return;
    }
    m1030.sub_0702180(2);
}
}

namespace at_704020 {
struct C_704020_2;
struct C_704020;
struct C_704020_1;
struct C_704020_2 {
    void sub_0702180(unsigned);
};
struct C_704020 {
    void f_704020();
    char _0[0x1030];
    C_704020_2 m1030;
    char _1031[0x39f];
    unsigned char m13d0;
    unsigned char m13d1;
    char _13d2[0xe];
    V4 m13e0;
    char _13f0[0x8];
    float m13f8;
    char _13fc[0x4];
    V4 m1400;
};
struct C_704020_1 {
    float m0;
};
extern C_704020_1 data_1cc6e80;
void C_704020::f_704020() {
    V4 q2_1 = vOne(data_1cc6e80.m0);
    V4 q0_1 = m1400;
    V4 q0_2 = vMix(q0_1, vOne(vGet(q0_1, 1) - vGet(q2_1, 0) * m13f8), 0, 4, 2, 3);
    m1400 = q0_2;
    m13e0 = vMul(q0_2, vFour(q2_1, 0));
    if (!((unsigned long)m13d1 >> 2 & 1) || (unsigned long)m13d0 >> 2 & 1) {
        return;
    }
    m1030.sub_0702180(3);
}
}

namespace at_704080 {
struct C_704080;
struct C_704080_1;
struct C_704080 {
    void f_704080(unsigned char p1);
    char _0[0x3c0];
    unsigned m3c0;
    char _3c4[0x14c];
    unsigned m510;
    char _514[0x19c];
    unsigned m6b0;
    char _6b4[0x14c];
    unsigned m800;
    char _804[0xc64];
    C_704080_1* m1468;
};
struct C_704080_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_704080::f_704080(unsigned char p1) {
    m1468->m1c4 = 1;
    if (p1 == 3) {
        return;
    }
    m3c0 = 8388608;
    m510 = 8388608;
    m6b0 = 8388608;
    m800 = 8388608;
}
}

namespace at_704230 {
struct C_704230_1;
struct C_704230;
struct C_704230_2;
struct C_704230_1 {
    void sub_0702180(unsigned);
};
struct C_704230 {
    void f_704230();
    char _0[0x1030];
    C_704230_1 m1030;
    char _1031[0x427];
    C_704230_2* m1458;
};
struct C_704230_2 {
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
void C_704230::f_704230() {
    if (!(m1458->v23(0) >> 0 & 1)) {
        return;
    }
    m1030.sub_0702180(0);
}
}

namespace at_704280 {
struct C_704280;
struct C_704280_1;
struct C_704280 {
    void f_704280();
    char _0[0x1498];
    C_704280_1* m1498;
};
struct C_704280_1 {
    char _0[0x270];
    unsigned char m270;
};
void C_704280::f_704280() {
    m1498->m270 = 1;
}
}

namespace at_704320 {
struct C_704320;
struct C_704320_2;
struct C_704320_1;
struct C_704320 {
    void f_704320();
    char _0[0x8];
    C_704320_1* m8;
};
struct C_704320_2 {
    void sub_0702180(unsigned);
};
struct C_704320_1 {
    char _0[0x3c0];
    float m3c0;
    char _3c4[0x14c];
    float m510;
    char _514[0x19c];
    float m6b0;
    char _6b4[0x14c];
    float m800;
    char _804[0x82c];
    C_704320_2 m1030;
};
void C_704320::f_704320() {
    C_704320_1* x8_1 = m8;
    x8_1->m3c0 = -1.0f;
    x8_1->m510 = -1.0f;
    x8_1->m6b0 = -1.0f;
    x8_1->m800 = -1.0f;
    x8_1->m1030.sub_0702180(0);
}
}

namespace at_709ad0 {
struct C_709ad0_3;
struct C_709ad0_9;
struct C_709ad0;
struct C_709ad0_1;
struct C_709ad0_2;
struct C_709ad0_4;
struct C_709ad0_5;
struct C_709ad0_6;
struct C_709ad0_7;
struct C_709ad0_8;
struct C_709ad0_3 {
    void sub_027a450();
};
struct C_709ad0_9 {
};
struct C_709ad0 {
    void sub_0708880();
    void f_709ad0();
    void* m0;
    char _8[0xff0];
    C_709ad0_2* mff8;
    char _1000[0x8];
    Owner* m1008;
    char _1010[0x8];
    Owner* m1018;
    C_709ad0_3 m1020;
    char _1021[0x57];
    Owner* m1078;
    char _1080[0x8];
    C_709ad0_4* m1088;
    char _1090[0x8];
    C_709ad0_5* m1098;
    char _10a0[0x8];
    C_709ad0_6* m10a8;
    char _10b0[0x8];
    C_709ad0_7* m10b8;
    char _10c0[0x8];
    C_709ad0_8* m10c8;
    char _10d0[0x8];
    Owner* m10d8;
    char _10e0[0x8];
    Owner* m10e8;
    char _10f0[0x8];
    Owner* m10f8;
    char _1100[0x8];
    Owner* m1108;
    char _1110[0x8];
    Owner* m1118;
    void* m1120;
    char _1128[0x8];
    C_709ad0_9 m1130;
    char _1131[0x1f];
    C_709ad0_1* m1150;
    char _1158[0x380];
    Owner* m14d8;
    char _14e0[0x8];
    Owner* m14e8;
};
struct C_709ad0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_709ad0_2 {
    void sub_0708820();
};
struct C_709ad0_4 {
    void sub_0022240();
};
struct C_709ad0_5 {
    void sub_0022240();
};
struct C_709ad0_6 {
    void sub_0022240();
};
struct C_709ad0_7 {
    void sub_0022240();
};
struct C_709ad0_8 {
    void sub_0022240();
};
extern char data_1b52ef0;
extern char data_1bb11a0;
void C_709ad0::f_709ad0() {
    Owner* x20_1 = m14e8;
    m0 = &data_1bb11a0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m14d8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_709ad0_1* x0_1 = m1150;
    m1120 = &data_1b52ef0;
    if ((void*)&m1130 != (void*)x0_1) {
        if (x0_1) {
            x0_1->v5();
        }
    } else {
        x0_1->v4();
    }
    Owner* x20_3 = m1118;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1108;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m10f8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m10e8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m10d8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    m10c8->sub_0022240();
    m10b8->sub_0022240();
    m10a8->sub_0022240();
    m1098->sub_0022240();
    m1088->sub_0022240();
    Owner* x20_8 = m1078;
    if (x20_8) {
        x20_8->__release_shared();
    }
    m1020.sub_027a450();
    Owner* x20_9 = m1018;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1008;
    if (x20_10) {
        x20_10->__release_shared();
    }
    mff8->sub_0708820();
    sub_0708880();
}
}

namespace at_709e30 {
struct C_709e30;
struct C_709e30_1;
struct C_709e30_2;
struct C_709e30_3;
struct C_709e30 {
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
    void sub_070aee0(void*);
    void sub_070b210();
    void sub_070b4c0();
    void sub_070be50();
    void sub_070c200(void*);
    void sub_070c750(void*);
    void sub_070cd50();
    void sub_070cf30();
    void sub_070d170(void*);
    void sub_070d560();
    void f_709e30();
    void* m8;
    void* m10;
};
struct C_709e30_1 {
    void sub_0707c50();
};
struct C_709e30_2 {
    void sub_070a630(void*, void*);
    void* m0;
    C_709e30_1* m8;
};
struct C_709e30_3 {
    void* m0;
    C_709e30_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_709e30::f_709e30() {
    C_709e30_1* x19_1;
    void* x1_1;
    C_709e30_1* x21_1;
    void* x2_1;
    C_709e30_2 fr10;
    C_709e30_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_070a630(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_0707c50();
    sub_070aee0(&fr0);
    sub_070b210();
    sub_070b4c0();
    sub_070be50();
    sub_070c200(&fr0);
    sub_070c750(&fr0);
    sub_070cd50();
    sub_070cf30();
    sub_070d170(&fr0);
    sub_070d560();
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_70e790 {
struct C_70e790;
struct C_70e790_1;
struct C_70e790 {
    void sub_070f770(unsigned, float);
    void f_70e790();
};
struct C_70e790_1 {
    float m0;
};
extern C_70e790_1 data_16afea8;
void C_70e790::f_70e790() {
    sub_070f770(3, data_16afea8.m0);
}
}

namespace at_70e7a0 {
struct C_70e7a0;
struct C_70e7a0_1;
struct C_70e7a0_2;
struct C_70e7a0 {
    void f_70e7a0();
    char _0[0x14c0];
    unsigned char m14c0;
    char _14c1[0x1f];
    C_70e7a0_1* m14e0;
};
struct C_70e7a0_1 {
    unsigned sub_00ef180(float);
    char _0[0x160];
    C_70e7a0_2* m160;
};
struct C_70e7a0_2 {
    char _0[0x4];
    float m4;
    float m8;
};
void C_70e7a0::f_70e7a0() {
    C_70e7a0_1* x0_1 = m14e0;
    C_70e7a0_2* x8_1 = x0_1->m160;
    if ((x0_1->sub_00ef180(x8_1->m4 + x8_1->m8) & 255) != 0) {
        m14c0 = 1;
    }
}
}

namespace at_70e7f0 {
struct C_70e7f0;
struct C_70e7f0_1;
struct C_70e7f0_3;
struct C_70e7f0_2;
struct C_70e7f0 {
    void sub_070f770(unsigned, float) noexcept;
    void f_70e7f0() noexcept;
    char _0[0x80];
    C_70e7f0_2* m80;
    char _88[0x1458];
    C_70e7f0_1* m14e0;
    char _14e8[0x2c];
    float m1514;
    float m1518;
    unsigned m151c;
    unsigned m1520;
    unsigned m1524;
    float m1528;
};
struct C_70e7f0_1 {
    unsigned sub_00ef010(void*, unsigned) noexcept;
};
struct C_70e7f0_3 {
};
struct C_70e7f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_70e7f0_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_70e7f0::f_70e7f0() noexcept {
    void* x1_2;
    sub_070f770(4, 0.20000000298023224f);
    m1524 = 35791392;
    m1528 = 0.8f;
    m1514 = 0.045f;
    m1518 = 0.3f;
    C_70e7f0_1* x20_1 = m14e0;
    C_70e7f0_2* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x1_2 = &x21_1->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    m1520 = x20_1->sub_00ef010(x1_2, m151c);
}
}

namespace at_70eb30 {
struct C_70eb30;
struct C_70eb30_1;
struct C_70eb30_2;
struct C_70eb30_3;
struct C_70eb30_7;
struct C_70eb30_4;
struct C_70eb30_5;
struct C_70eb30_6;
struct C_70eb30 {
    float sub_070f770(unsigned, float);
    void f_70eb30();
    char _0[0x80];
    C_70eb30_4* m80;
    char _88[0x1048];
    C_70eb30_1* m10d0;
    char _10d8[0x38];
    C_70eb30_5* m1110;
    char _1118[0x3c8];
    C_70eb30_3* m14e0;
    char _14e8[0x2c];
    float m1514;
    float m1518;
    unsigned m151c;
    unsigned m1520;
    unsigned m1524;
    float m1528;
    char _152c[0x44];
    unsigned char m1570;
};
struct C_70eb30_1 {
    char _0[0xa0];
    C_70eb30_6* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_70eb30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float);
};
struct C_70eb30_3 {
    unsigned sub_00ef010(void*, unsigned);
};
struct C_70eb30_7 {
};
struct C_70eb30_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_70eb30_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_70eb30_5 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_70eb30_6 {
    char _0[0x8];
    C_70eb30_2* m8;
};
extern char data_16f7558;
extern char data_1cc6e10;
void C_70eb30::f_70eb30() {
    void* x1_2;
    sub_070f770(1, 0.20000000298023224f);
    C_70eb30_1* x8_2 = m10d0;
    if ((int)x8_2->mb8 >= 2) {
        C_70eb30_2* x0_1 = x8_2->ma0->m8;
        if (x0_1) {
            x0_1->v9(1.0f);
        }
    }
    m1524 = 35791392;
    m1528 = 0.8f;
    m1514 = 0.045f;
    m1518 = 0.3f;
    C_70eb30_3* x20_1 = m14e0;
    C_70eb30_4* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
        }
        x1_2 = &x21_1->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    m1520 = x20_1->sub_00ef010(x1_2, m151c) + 2147483647;
    m1570 = 0;
    m1110->m2c0 = &data_16f7558;
}
}

namespace at_70f030 {
struct C_70f030;
struct C_70f030_1;
struct C_70f030_2;
struct C_70f030_3;
struct C_70f030_4;
struct C_70f030_5;
struct C_70f030 {
    void f_70f030();
    char _0[0xff0];
    C_70f030_4* mff0;
    char _ff8[0xd8];
    C_70f030_1* m10d0;
    char _10d8[0x38];
    C_70f030_3* m1110;
    char _1118[0x3f8];
    void* m1510;
    char _1518[0xc];
    unsigned m1524;
    unsigned m1528;
};
struct C_70f030_1 {
    char _0[0xa0];
    C_70f030_5* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_70f030_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float);
};
struct C_70f030_3 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_70f030_4 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_70f030_5 {
    char _0[0x8];
    C_70f030_2* m8;
};
extern char data_16f74d4;
void C_70f030::f_70f030() {
    C_70f030_1* x8_1 = m10d0;
    if ((int)x8_1->mb8 >= 2) {
        C_70f030_2* x0_1 = x8_1->ma0->m8;
        if (x0_1) {
            x0_1->v9(0.0f);
        }
    }
    m1524 = 0;
    m1528 = 0;
    C_70f030_3* x8_6 = m1110;
    m1510 = nullptr;
    x8_6->m2c0 = &data_16f74d4;
    mff0->m1c4 = 1;
}
}

namespace at_70f350 {
struct C_70f350;
struct C_70f350_1;
struct C_70f350_2;
struct C_70f350_3;
struct C_70f350_4;
struct C_70f350 {
    void f_70f350();
    char _0[0xff0];
    C_70f350_1* mff0;
    char _ff8[0x8];
    C_70f350_2* m1000;
    char _1008[0xf8];
    C_70f350_3* m1100;
    char _1108[0x8];
    C_70f350_4* m1110;
};
struct C_70f350_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_70f350_2 {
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
    virtual void v16(unsigned);
};
struct C_70f350_3 {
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
struct C_70f350_4 {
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
void C_70f350::f_70f350() {
    m1000->v16(1);
    m1100->v21(1);
    m1110->v21(1);
    mff0->m1c4 = 1;
}
}

namespace at_70f490 {
struct C_70f490;
struct C_70f490_1;
struct C_70f490_2;
struct C_70f490_3;
struct C_70f490_4;
struct C_70f490_5;
struct C_70f490 {
    C_70f490_4* sub_0022780(unsigned long);
    unsigned f_70f490() noexcept;
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_70f490_1 {
    void sub_070f6c0() noexcept;
};
struct C_70f490_2 {
    char _0[0x250];
    C_70f490_5* m250;
};
struct C_70f490_3 {
    void sub_070f5b0(void*);
    C_70f490_2* m0;
    C_70f490_1* m8;
};
struct C_70f490_4 {
    void* m0;
};
struct C_70f490_5 {
    unsigned sub_0023490(void*) noexcept;
};
unsigned C_70f490::f_70f490() noexcept {
    unsigned long t1;
    unsigned x0_7;
    unsigned long x20_1;
    C_70f490_1* x21_1;
    bool x23_1;
    unsigned long x8_1;
    C_70f490_2* x8_3;
    C_70f490_3 fr0;
    x8_1 = m100;
    t1 = m108;
    if (t1 == x8_1) {
        goto L70f55c;
    }
n1:;
    x20_1 = 0;
L70f4c0:;
    fr0.sub_070f5b0(sub_0022780(x20_1)->m0);
    x8_3 = fr0.m0;
    x21_1 = fr0.m8;
    if (!x21_1) {
        goto L70f4f4;
    }
n2:;
    ((Owner*)x21_1)->__add_shared();
L70f4f4:;
    x23_1 = isAlive((const void*)x8_3);
    if (x21_1) {
        goto L70f588;
    }
L70f520:;
    if (x23_1 && fr0.m0->m250->sub_0023490(nullptr) >> 0 & 1) {
        goto L70f578;
    }
L70f538:;
    fr0.m8->sub_070f6c0();
    x20_1 = x20_1 + 1;
    if ((long)(t1 - x8_1) >> 3 > x20_1) {
        goto L70f4c0;
    }
L70f55c:;
    x0_7 = 0;
L70f560:;
    return x0_7;
L70f578:;
    fr0.m8->sub_070f6c0();
    x0_7 = 1;
    goto L70f560;
L70f588:;
    ((Owner*)x21_1)->__release_shared();
    goto L70f520;
}
}

namespace at_70f8e0 {
struct C_70f8e0_0;
struct C_70f8e0_1;
struct C_70f8e0_2;
struct C_70f8e0_0 {
    char _0[0x4];
    float m4;
};
struct C_70f8e0_1 {
    char _0[0xb0];
    C_70f8e0_0 mb0;
    char _b8[0x28];
    unsigned char me0;
};
struct C_70f8e0_2 {
    char _0[0x80];
    C_70f8e0_1* m80;
    char _88[0x1dc];
    float m264;
    char _268[0x1308];
    unsigned char m1570;
    unsigned char m1571;
};
void sub_0fb63e0(void*);
extern C_70f8e0_0 data_1cc6e10;
unsigned f_70f8e0(C_70f8e0_2* x0) noexcept {
    unsigned x0_1;
    C_70f8e0_0* x8_6;
    if (x0->m1570 != 0) {
        if (x0->m1571 != 0) {
            x0_1 = 1;
        } else {
            C_70f8e0_1* x20_1 = x0->m80;
            if (x20_1) {
                if (x20_1->me0 != 0) {
                    sub_0fb63e0(x20_1);
                }
                x8_6 = &x20_1->mb0;
            } else {
                x8_6 = &data_1cc6e10;
            }
            x0_1 = x8_6->m4 - x0->m264 >= 1.0f;
        }
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

namespace at_70fa30 {
struct C_70fa30;
struct C_70fa30_1;
struct C_70fa30_2;
struct C_70fa30 {
    unsigned f_70fa30() noexcept;
    char _0[0x80];
    C_70fa30_2* m80;
    char _88[0x1dc];
    float m264;
    char _268[0x1308];
    unsigned char m1570;
};
struct C_70fa30_1 {
    char _0[0x4];
    float m4;
};
struct C_70fa30_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_70fa30_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_70fa30_1 data_1cc6e10;
unsigned C_70fa30::f_70fa30() noexcept {
    unsigned x0_1;
    C_70fa30_1* x8_4;
    if (m1570 != 0) {
        C_70fa30_2* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_4 = &x20_1->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        x0_1 = x8_4->m4 - m264 >= 2.5f;
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

}
// family 0x07017d0 _ZN3per9at_7017d08C_7017d08f_7017d0Ev
// family 0x07037b0 _ZN3per9at_7037b08C_7037b08f_7037b0Ev
// family 0x07037f0 _ZN3per9at_7037f08C_7037f08f_7037f0Ev
// family 0x07038f0 _ZN3per9at_7038f08C_7038f08f_7038f0Ev
// family 0x0704020 _ZN3per9at_7040208C_7040208f_704020Ev
// family 0x0704080 _ZN3per9at_7040808C_7040808f_704080Eh
// family 0x0704230 _ZN3per9at_7042308C_7042308f_704230Ev
// family 0x0704280 _ZN3per9at_7042808C_7042808f_704280Ev
// family 0x0704320 _ZN3per9at_7043208C_7043208f_704320Ev
// family 0x0709ad0 _ZN3per9at_709ad08C_709ad08f_709ad0Ev
// family 0x0709e30 _ZN3per9at_709e308C_709e308f_709e30Ev
// family 0x070e790 _ZN3per9at_70e7908C_70e7908f_70e790Ev
// family 0x070e7a0 _ZN3per9at_70e7a08C_70e7a08f_70e7a0Ev
// family 0x070e7f0 _ZN3per9at_70e7f08C_70e7f08f_70e7f0Ev
// family 0x070eb30 _ZN3per9at_70eb308C_70eb308f_70eb30Ev
// family 0x070f030 _ZN3per9at_70f0308C_70f0308f_70f030Ev
// family 0x070f350 _ZN3per9at_70f3508C_70f3508f_70f350Ev
// family 0x070f490 _ZN3per9at_70f4908C_70f4908f_70f490Ev
// family 0x070f8e0 _ZN3per9at_70f8e08f_70f8e0EPNS0_10C_70f8e0_2E
// family 0x070fa30 _ZN3per9at_70fa308C_70fa308f_70fa30Ev
