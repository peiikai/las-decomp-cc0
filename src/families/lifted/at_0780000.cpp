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
#include "actor/steps.h"
#include "actor/length.h"

namespace per {
namespace at_7827b0 {
struct C_7827b0_3;
struct C_7827b0_2;
struct C_7827b0;
struct C_7827b0_1;
struct C_7827b0_4;
struct C_7827b0_3 {
    void sub_0782800(unsigned);
};
struct C_7827b0_2 {
};
struct C_7827b0 {
    void f_7827b0();
    char _0[0x80];
    C_7827b0_1* m80;
    char _88[0x1d8];
    C_7827b0_2 m260;
    char _261[0xd8f];
    C_7827b0_3 mff0;
    char _ff1[0x477];
    C_7827b0_4* m1468;
    char _1470[0xf8];
    unsigned char m1568;
};
struct C_7827b0_1 {
    void sub_0fb68e0(void*);
};
struct C_7827b0_4 {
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
void C_7827b0::f_7827b0() {
    C_7827b0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1568 = 0;
    m1468->v24();
    mff0.sub_0782800(4);
}
}

namespace at_782db0 {
struct C_782db0_6;
struct C_782db0_7;
struct C_782db0;
struct C_782db0_1;
struct C_782db0_2;
struct C_782db0_3;
struct C_782db0_4;
struct C_782db0_5;
struct C_782db0_6 {
    void sub_0782800(unsigned);
    void sub_0782f40();
};
struct C_782db0_7 {
    void sub_07c5b80(void*);
};
struct C_782db0 {
    void f_782db0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_782db0_2* m80;
    char _88[0xf68];
    C_782db0_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x3d2];
    C_782db0_7 m13d0;
    char _13d1[0xf];
    V4 m13e0;
    char _13f0[0xc];
    unsigned m13fc;
    char _1400[0x14];
    short m1414;
    short m1416;
    char _1418[0x20];
    void* m1438;
    char _1440[0x28];
    C_782db0_1* m1468;
};
struct C_782db0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_782db0_2 {
    void sub_0fb73c0(void*);
};
struct C_782db0_3 {
    V4 m0;
};
struct C_782db0_4 {
    V4 m0;
};
struct C_782db0_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_782db0_5 data_1cc6e80;
void C_782db0::f_782db0() {
    float s8_1;
    C_782db0_1* x0_1;
    unsigned x0_2;
    C_782db0_2* x0_8;
    unsigned char x8_2;
    unsigned x8_4;
    C_782db0_3 fr10;
    C_782db0_4 fr0;
    x0_1 = m1468;
    x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb >= x8_2) {
        goto L782e28;
    }
n11:;
    x0_2 = x0_1->sub_01310e0(mffd);
    if (mffd == (unsigned char)x0_2) {
        goto L782e28;
    }
n12:;
    mff0.sub_0782800(x0_2);
L782e28:;
    mff0.sub_0782f40();
    x8_4 = (unsigned)m1414;
    if ((int)x8_4 < (int)m1416) {
        goto L782ed4;
    }
n13:;
    if (m40 >> 31 & 1) {
        goto L782ec0;
    }
L782e48:;
    s8_1 = data_1cc6e80.m0;
    m13d0.sub_07c5b80(&m1468);
    fr10.m0 = vAdd(m13e0, m1468->mb0);
    put<26, unsigned long, float, float>(&fr0, m1438, (unsigned long)&fr10, 0.0f, s8_1);
    if (m1468->mdb != 0) {
        goto L782ec0;
    }
n15:;
    fr0.m0 = sub_07c58a0(m13fc);
    x0_8 = m80;
    if (!x0_8) {
        goto L782ec0;
    }
n16:;
    x0_8->sub_0fb73c0(&fr0);
L782ec0:;
    return;
L782ed4:;
    m1414 = x8_4 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L782e48;
    }
    goto L782ec0;
}
}

namespace at_7836f0 {
struct C_7836f0;
struct C_7836f0_1;
struct C_7836f0_2;
struct C_7836f0 {
    void f_7836f0();
    char _0[0x1400];
    unsigned m1400;
    char _1404[0x24];
    C_7836f0_1* m1428;
    char _1430[0xf8];
    void* m1528;
    Owner* m1530;
};
struct C_7836f0_1 {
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
struct C_7836f0_2 {
    void* m0;
    Owner* m8;
};
void C_7836f0::f_7836f0() {
    C_7836f0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_7836f0_2 fr0;
    x0_1 = m1428;
    fr0.m0 = m1528;
    x8_2 = m1530;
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
    m1400 = 0;
}
}

namespace at_7837f0 {
struct C_7837f0;
struct C_7837f0_1;
struct C_7837f0_2;
struct C_7837f0_3;
struct C_7837f0_4;
struct C_7837f0 {
    void sub_0785920(unsigned);
    void f_7837f0();
    char _0[0x1400];
    unsigned m1400;
    char _1404[0x24];
    C_7837f0_1* m1428;
    char _1430[0x18];
    C_7837f0_2* m1448;
    char _1450[0x8];
    C_7837f0_3* m1458;
    char _1460[0x78];
    void* m14d8;
    Owner* m14e0;
};
struct C_7837f0_1 {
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
struct C_7837f0_2 {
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
struct C_7837f0_3 {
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
struct C_7837f0_4 {
    void* m0;
    Owner* m8;
};
void C_7837f0::f_7837f0() {
    C_7837f0_1* x0_1;
    C_7837f0_2* x0_3;
    C_7837f0_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_7837f0_4 fr0;
    x0_1 = m1428;
    fr0.m0 = m14d8;
    x8_2 = m14e0;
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
    sub_0785920(0);
    x0_3 = m1448;
    m1400 = 0;
    x0_3->v21(0);
    x0_4 = m1458;
    x0_4->v21(0);
}
}

namespace at_783920 {
struct C_783920_1;
struct C_783920;
struct C_783920_2;
struct C_783920_1 {
    void sub_0782800(unsigned);
};
struct C_783920 {
    void f_783920();
    char _0[0xff0];
    C_783920_1 mff0;
    char _ff1[0x437];
    C_783920_2* m1428;
};
struct C_783920_2 {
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
void C_783920::f_783920() {
    if (m1428->v23(0) >> 0 & 1) {
        mff0.sub_0782800(2);
        return;
    }
}
}

namespace at_783970 {
struct Own;
struct C_783970;
struct C_783970_1;
struct C_783970_2;
struct C_783970_3;
struct C_783970_4;
struct C_783970_5;
struct C_783970_6;
struct C_783970_7;
struct C_783970_8;
struct C_783970 {
    void f_783970(unsigned char p1);
    char _0[0x80];
    C_783970_6* m80;
    Owner* m88;
    char _90[0x1370];
    unsigned m1400;
    char _1404[0x24];
    C_783970_1* m1428;
    char _1430[0x18];
    C_783970_2* m1448;
    char _1450[0x8];
    C_783970_3* m1458;
    char _1460[0x88];
    void* m14e8;
    Owner* m14f0;
    char _14f8[0x70];
    unsigned char m1568;
};
struct C_783970_1 {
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
struct C_783970_2 {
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
struct C_783970_3 {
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
struct C_783970_4 {
    char _0[0x4b8];
    C_783970_7* m4b8;
    Owner* m4c0;
};
struct C_783970_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_783970_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_783970_7 {
    char _0[0x80];
    C_783970_5* m80;
    Owner* m88;
};
struct C_783970_8 {
    void* m0;
    Owner* m8;
};
void sub_0007370();
void sub_001bcf0();
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_783970::f_783970(unsigned char p1) {
    V4 q0_6;
    C_783970_1* x0_1;
    C_783970_2* x0_2;
    C_783970_3* x0_3;
    Owner* x20_1;
    C_783970_4* x20_2;
    Owner* x20_3;
    C_783970_5* x21_2;
    Owner* x22_1;
    C_783970_6* x22_3;
    Owner* x23_1;
    Owner* x8_3;
    C_783970_7* x8_7;
    C_783970_8 fr0;
    if (p1 == 1) {
        x0_1 = m1428;
        fr0.m0 = m14e8;
        x8_3 = m14f0;
        fr0.m8 = x8_3;
        if (x8_3) {
            x8_3->__add_shared();
        }
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_4e = fr0.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
        c11.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x20_2 = (C_783970_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x8_7 = x20_2->m4b8;
        x22_1 = x20_2->m4c0;
        if (x22_1) {
            x22_1->__add_shared();
        }
        x21_2 = x8_7->m80;
        x20_3 = x8_7->m88;
        if (x20_3) {
            x20_3->__add_shared();
        }
        if (x22_1) {
            x22_1->__release_shared();
        }
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_3))) {
            if (x21_2->me0 != 0) {
                [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
            }
            x22_3 = m80;
            x23_1 = m88;
            if (x23_1) {
                x23_1->__add_shared();
            }
            if (x22_3->me0 != 0) {
                [&]() INLINE noexcept { x22_3->sub_0fb63e0(); }();
            }
            if (x23_1) {
                x23_1->__release_shared();
            }
            q0_6 = vUnit(vMix(vSub(x21_2->mb0, x22_3->mb0), vOne(0.0f), 0, 4, 2, 3));
            m1400 = (unsigned)(long)(atan2f(vGet(q0_6, 0), vGet(q0_6, 2)) * 2147483648.0f / 3.1415927410125732f) + 536870912 & 0xc0000000;
        }
        m1568 = 0;
        x0_2 = m1448;
        x0_2->v21(1);
        x0_3 = m1458;
        x0_3->v21(1);
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
}
}

namespace at_784660 {
struct C_784660;
struct C_784660_1;
struct C_784660_2;
struct C_784660_3;
struct C_784660_4;
struct C_784660 {
    void sub_0785920(unsigned);
    void f_784660();
    char _0[0x1428];
    C_784660_1* m1428;
    char _1430[0x18];
    C_784660_2* m1448;
    char _1450[0x8];
    C_784660_3* m1458;
    char _1460[0xb8];
    void* m1518;
    Owner* m1520;
};
struct C_784660_1 {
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
struct C_784660_2 {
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
struct C_784660_3 {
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
struct C_784660_4 {
    void* m0;
    Owner* m8;
};
void C_784660::f_784660() {
    C_784660_1* x0_1;
    C_784660_2* x0_3;
    C_784660_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_784660_4 fr0;
    x0_1 = m1428;
    fr0.m0 = m1518;
    x8_2 = m1520;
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
    sub_0785920(2);
    x0_3 = m1448;
    x0_3->v21(0);
    x0_4 = m1458;
    x0_4->v21(0);
}
}

namespace at_784780 {
struct C_784780_1;
struct C_784780;
struct C_784780_2;
struct C_784780_1 {
    void sub_0782800(unsigned);
};
struct C_784780 {
    void f_784780();
    char _0[0xff0];
    C_784780_1 mff0;
    char _ff1[0x437];
    C_784780_2* m1428;
};
struct C_784780_2 {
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
void C_784780::f_784780() {
    if (m1428->v23(0) >> 0 & 1) {
        mff0.sub_0782800(4);
        return;
    }
}
}

namespace at_7847d0 {
struct C_7847d0;
struct C_7847d0_1;
struct C_7847d0_2;
struct C_7847d0_3;
struct C_7847d0_4;
struct C_7847d0 {
    void sub_0785920(unsigned);
    void f_7847d0();
    char _0[0x13f0];
    void* m13f0;
    char _13f8[0x18];
    unsigned long m1410;
    char _1418[0x10];
    C_7847d0_1* m1428;
    char _1430[0x18];
    C_7847d0_2* m1448;
    char _1450[0x8];
    C_7847d0_3* m1458;
    char _1460[0xa8];
    void* m1508;
    Owner* m1510;
};
struct C_7847d0_1 {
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
struct C_7847d0_2 {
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
struct C_7847d0_3 {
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
struct C_7847d0_4 {
    void* m0;
    Owner* m8;
};
void C_7847d0::f_7847d0() {
    C_7847d0_1* x0_1;
    C_7847d0_2* x0_3;
    C_7847d0_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_7847d0_4 fr0;
    x0_1 = m1428;
    fr0.m0 = m1508;
    x8_2 = m1510;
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
    sub_0785920(1);
    m13f0 = nullptr;
    x0_3 = m1448;
    m1410 = 0x3c00003c888889ul;
    x0_3->v21(0);
    x0_4 = m1458;
    x0_4->v21(0);
}
}

namespace at_784910 {
struct C_784910_1;
struct C_784910;
struct C_784910_1 {
    void sub_0782800(unsigned);
};
struct C_784910 {
    void f_784910();
    char _0[0xff0];
    C_784910_1 mff0;
    char _ff1[0x423];
    short m1414;
    short m1416;
};
void C_784910::f_784910() {
    if ((int)m1414 < (int)m1416) {
        return;
    }
    mff0.sub_0782800(1);
}
}

namespace at_7858b0 {
struct C_7858b0_0 {
    void* m0;
    Owner* m8;
};
void sub_077e000(void*);
void sub_0782800(void*, unsigned);
LOCAL void f_7858b0(C_7858b0_0* x0, unsigned p1) {
    Owner* x19_1;
    void* x8_1;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = x0->m0;
    }
    if (x8_1) {
        unsigned x8_2 = p1 & 255;
    unsigned x9_1 = x8_2 == 2 ? 3 : p1;
    sub_0782800(((char*)x8_1 + 4080), x9_1);
    }
    sub_077e000(x19_1);
}
}

}
// family 0x07827b0 _ZN3per9at_7827b08C_7827b08f_7827b0Ev
// family 0x0782db0 _ZN3per9at_782db08C_782db08f_782db0Ev
// family 0x07836f0 _ZN3per9at_7836f08C_7836f08f_7836f0Ev
// family 0x07837f0 _ZN3per9at_7837f08C_7837f08f_7837f0Ev
// family 0x0783920 _ZN3per9at_7839208C_7839208f_783920Ev
// family 0x0783970 _ZN3per9at_7839708C_7839708f_783970Eh
// family 0x0784660 _ZN3per9at_7846608C_7846608f_784660Ev
// family 0x0784780 _ZN3per9at_7847808C_7847808f_784780Ev
// family 0x07847d0 _ZN3per9at_7847d08C_7847d08f_7847d0Ev
// family 0x0784910 _ZN3per9at_7849108C_7849108f_784910Ev
// family 0x07858b0 _ZN3per9at_7858b08f_7858b0EPNS0_10C_7858b0_0Ej
