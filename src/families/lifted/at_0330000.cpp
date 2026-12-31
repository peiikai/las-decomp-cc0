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
#include "actor/random.h"

namespace per {
namespace at_332880 {
struct C_332880;
struct C_332880_2;
struct C_332880_1;
struct C_332880 {
    void f_332880();
    C_332880_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_332880_2 {
};
struct C_332880_1 {
    char _0[0x48];
    C_332880_2 m48;
};
extern C_332880_1 data_1b79478;
void C_332880::f_332880() {
    m40 = nullptr;
    m0 = &data_1b79478;
    m8 = &data_1b79478.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_335110 {
struct C_335110_4;
struct C_335110;
struct C_335110_1;
struct C_335110_2;
struct C_335110_3;
struct C_335110_4 {
    void sub_03362f0(unsigned);
};
struct C_335110 {
    void sub_0331b30();
    void f_335110();
    char _0[0xff0];
    C_335110_4 mff0;
    char _ff1[0x59f];
    C_335110_1* m1590;
};
struct C_335110_1 {
    unsigned sub_033a560(void*);
};
struct C_335110_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_335110_3 {
    void* m0;
    C_335110* m8;
    char _10[0x10];
    C_335110_2* m20;
    char _28[0x8];
};
extern char data_1b797f0;
void C_335110::f_335110() {
    C_335110_1* x0_1;
    unsigned x0_2;
    C_335110_2* x0_3p;
    C_335110_3 fr0;
    sub_0331b30();
    x0_1 = m1590;
    fr0.m0 = &data_1b797f0;
    fr0.m8 = this;
    fr0.m20 = (C_335110_2*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_335110_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_2 = x0_1->sub_033a560(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    if (!(x0_2 >> 0 & 1)) {
        mff0.sub_03362f0(0);
    }
}
}

namespace at_3351d0 {
struct C_3351d0;
struct C_3351d0_1;
struct C_3351d0_2;
struct C_3351d0 {
    void sub_001de40();
    void f_3351d0();
    char _0[0x1590];
    C_3351d0_1* m1590;
    C_3351d0_2* m1598;
};
struct C_3351d0_1 {
    void sub_0339e80();
};
struct C_3351d0_2 {
    void sub_0332e10();
};
LOCAL void C_3351d0::f_3351d0() {
    C_3351d0_1* x0_1 = m1590;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0339e80(); }();
        m1590 = nullptr;
        C_3351d0_2* x0_2 = m1598;
        m1598 = nullptr;
        x0_2->sub_0332e10();
    }
    sub_001de40();
}
}

namespace at_335700 {
struct C_335700_15;
struct C_335700_14;
struct C_335700;
struct C_335700_1;
struct C_335700_2;
struct C_335700_3;
struct C_335700_4;
struct C_335700_5;
struct C_335700_6;
struct C_335700_7;
struct C_335700_8;
struct C_335700_9;
struct C_335700_10;
struct C_335700_11;
struct C_335700_12;
struct C_335700_13;
struct C_335700_15 {
    void sub_0336130();
};
struct C_335700_14 {
};
struct C_335700 {
    void f_335700();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x68];
    C_335700_2* m80;
    Owner* m88;
    char _90[0x1d0];
    C_335700_14 m260;
    char _261[0x118f];
    C_335700_4* m13f0;
    char _13f8[0x18];
    void* m1410;
    Owner* m1418;
    char _1420[0xc0];
    C_335700_3* m14e0;
    char _14e8[0x8];
    void* m14f0;
    Owner* m14f8;
    char _1500[0x20];
    C_335700_5* m1520;
    char _1528[0x18];
    C_335700_1* m1540;
    char _1548[0xb8];
    C_335700_15 m1600;
    char _1601[0x4b];
    float m164c;
    float m1650;
    unsigned m1654;
    unsigned m1658;
    unsigned char m165c;
    char _165d[0x3];
    void* m1660;
    char _1668[0x18];
    double m1680;
    double m1688;
};
struct C_335700_1 {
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
    char _8[0x16c];
    unsigned char m174;
};
struct C_335700_2 {
    void sub_0fb68e0(void*);
};
struct C_335700_3 {
    void sub_1055830(unsigned, void*, float);
};
struct C_335700_4 {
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
struct C_335700_5 {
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
struct C_335700_6 {
    char _0[0x1a8];
    C_335700_9* m1a8;
};
struct C_335700_7 {
    void sub_03306c0() noexcept;
};
struct C_335700_8 {
    unsigned m0;
};
struct C_335700_9 {
    char _0[0x20];
    V4 m20;
    V4 m30;
};
struct C_335700_10 {
    void* m0;
    Owner* m8;
};
struct C_335700_11 {
    void* m0;
    Owner* m8;
};
struct C_335700_12 {
    C_335700_6* sub_002b630();
    void* m0;
    C_335700_7* m8;
};
struct C_335700_13 {
    void sub_03364b0(void*, void*);
    void* m0;
    C_335700_7* m8;
};
extern C_335700_8 data_16f0ea8;
extern char data_1b79740;
void C_335700::f_335700() {
    V4 q0_6;
    V4 q1_5;
    float s0_1;
    float s0_4;
    C_335700_1* x0_1;
    C_335700_2* x0_2;
    C_335700_3* x0_4;
    C_335700_4* x0_5;
    C_335700_5* x0_6;
    C_335700_6* x0_9;
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    C_335700_7* x20_4;
    C_335700_2* x21_1;
    C_335700_8* x8_10;
    void* x8_13;
    Owner* x8_16;
    bool x8_20;
    void* x8_24;
    C_335700_9* x8_26;
    unsigned long x8_8;
    C_335700_10 fr30;
    C_335700_11 fr20;
    C_335700_12 fr10;
    C_335700_13 fr0;
    x0_1 = m1540;
    x0_1->v24();
    m165c = 0;
    x21_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
L335760:;
        if (x21_1) {
L335764:;
            x0_2 = m80;
            if (x0_2) {
                x0_2->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto L335760;
    }
    s0_1 = (float)randomNext();
    m164c = s0_1 * 2.3283064365386963e-10f * 1.5f + 2.0f;
    x8_8 = (unsigned long)((long)*(int*)((char*)this + 5732));
    if ((unsigned)x8_8 <= 4) {
        x8_10 = *(C_335700_8**)((char*)&data_1b79740 + (x8_8 << 3));
    } else {
        x8_10 = &data_16f0ea8;
    }
    m1654 = x8_10->m0;
    m1650 = 3.0f;
    m1600.sub_0336130();
    x0_4 = m14e0;
    x8_13 = m14f0;
    m1658 = 0;
    x20_2 = m14f8;
    m1660 = nullptr;
    fr30.m0 = x8_13;
    fr30.m8 = x20_2;
    if (!x20_2) {
        s0_4 = 0.0f;
    } else {
        x20_2->__add_shared();
        s0_4 = (float)bits<int>(*(float*)((char*)this + 5732));
    }
    {
    auto c18_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_4->sub_1055830(1, &fr30, s0_4);
    c18.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1540->m174 = 1;
    x0_5 = m13f0;
    fr20.m0 = m1410;
    x8_16 = m1418;
    fr20.m8 = x8_16;
    if (x8_16) {
        x8_16->__add_shared();
    }
    {
    auto c19_ = [&]() INLINE {
        Owner* x20_2e = fr20.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c19_)> c19{c19_, true};
    x0_5->v17(&fr20, 0.0f, 0.0f);
    c19.on = false;
    }
    x20_3 = fr20.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x0_6 = m1520;
    x8_20 = isActive((const void*)x0_6);
    x0_6->m40 = x0_6->m40 | 1;
    if (x8_20 != isActive((const void*)x0_6)) {
        [&]() INLINE noexcept { x0_6->v10(); }();
    }
    fr0.sub_03364b0(m8, m10);
    x8_24 = fr0.m0;
    fr0.m0 = nullptr;
    x20_4 = fr0.m8;
    fr0.m8 = nullptr;
    fr10.m0 = x8_24;
    fr10.m8 = x20_4;
    {
    auto c20_ = [&]() INLINE {
        if (x20_4) {
            ((Owner*)x20_4)->__release_shared();
        }
        fr0.m8->sub_03306c0();
    };
    Guard<decltype(c20_)> c20{c20_, true};
    x0_9 = fr10.sub_002b630();
    c20.on = false;
    }
    if (x20_4) {
        ((Owner*)x20_4)->__release_shared();
    }
    fr0.m8->sub_03306c0();
    if (x0_9) {
        x8_26 = x0_9->m1a8;
        q0_6 = x8_26->m20;
        q1_5 = x8_26->m30;
        m1680 = vGetD(vMix(q0_6, q1_5, 0, 4, 1, 5));
        m1688 = vGetD(vMix(q0_6, q1_5, 2, 6, 3, 7));
    }
}
}

namespace at_336130 {
struct C_336130;
struct C_336130_1;
struct C_336130_2;
struct C_336130_3;
struct C_336130_4;
struct C_336130_5;
struct C_336130 {
    void f_336130();
    C_336130_2* m0;
    C_336130_1* m8;
    void* m10;
};
struct C_336130_1 {
    C_336130_4* m0;
    C_336130_1* m8;
    char _10[0x8];
    C_336130_5* m18;
};
struct C_336130_2 {
    char _0[0x8];
    C_336130_3* m8;
};
struct C_336130_3 {
    C_336130_4* m0;
};
struct C_336130_4 {
    char _0[0x8];
    C_336130_3* m8;
};
struct C_336130_5 {
    void sub_03361b0();
};
void C_336130::f_336130() {
    C_336130_1* x21_1;
    if (m10) {
        C_336130_2* x8_2 = m0;
        C_336130_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                x21_1 = x20_1->m8;
                x20_1->m18->sub_03361b0();
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while ((void*)x21_1 != (void*)this);
        }
    }
}
}

namespace at_338ec0 {
struct C_338ec0;
struct C_338ec0_1;
struct C_338ec0_2;
struct C_338ec0 {
    void f_338ec0(C_338ec0_2* x1);
    C_338ec0* m0;
    C_338ec0* m8;
    C_338ec0_1* m10;
    Owner* m18;
};
struct C_338ec0_1 {
};
struct C_338ec0_2 {
    C_338ec0_1* m0;
    Owner* m8;
};
C_338ec0* lib_operator_new(unsigned long) __asm__("operator new");
void C_338ec0::f_338ec0(C_338ec0_2* x1) {
    C_338ec0* x0_2 = (C_338ec0*)::operator new(32);
    x0_2->m0 = nullptr;
    x0_2->m10 = x1->m0;
    Owner* x8_2 = x1->m8;
    x0_2->m18 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    C_338ec0* x8_4 = m0;
    x0_2->m0 = x8_4;
    x0_2->m8 = this;
    x8_4->m8 = x0_2;
    C_338ec0_1* x8_6 = &(*(C_338ec0_1*)((char*)m10 + 1));
    m0 = x0_2;
    m10 = x8_6;
}
}

namespace at_339c50 {
struct C_339c50;
struct C_339c50_1;
struct C_339c50_2;
struct C_339c50_3;
struct C_339c50_4;
struct C_339c50 {
    void* f_339c50(C_339c50_3* x1);
    char _0[0x10];
    unsigned long m10;
};
struct C_339c50_1 {
    C_339c50_2* m0;
};
struct C_339c50_2 {
    char _0[0x8];
    C_339c50_1* m8;
};
struct C_339c50_3 {
    C_339c50_2* m0;
    C_339c50_1* m8;
    char _10[0x8];
    C_339c50_4* m18;
};
struct C_339c50_4 {
    void sub_03361b0();
};
void* C_339c50::f_339c50(C_339c50_3* x1) {
    C_339c50_1* x20_1 = x1->m8;
    x1->m0->m8 = x20_1;
    x1->m8->m0 = x1->m0;
    m10 = m10 - 1;
    x1->m18->sub_03361b0();
    ::operator delete(x1);
    return x20_1;
}
}

namespace at_33ad90 {
struct C_33ad90;
struct C_33ad90_1;
struct C_33ad90_2;
struct C_33ad90 {
    void f_33ad90();
    char _0[0x8];
    C_33ad90_1* m8;
};
struct C_33ad90_1 {
    char _0[0x1590];
    C_33ad90_2* m1590;
};
struct C_33ad90_2 {
    void sub_033ada0();
};
void C_33ad90::f_33ad90() {
    m8->m1590->sub_033ada0();
}
}

namespace at_33ada0 {
struct C_33ada0;
struct C_33ada0_1;
struct C_33ada0 {
    void sub_0333240(void*, unsigned);
    void f_33ada0() noexcept;
};
struct C_33ada0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c2223;
void C_33ada0::f_33ada0() noexcept {
    C_33ada0_1 fr0;
    fr0.m0 = &data_16c2223;
    fr0.m8 = 12;
    sub_0333240(&fr0, 0);
}
}

namespace at_33ade0 {
struct C_33ade0;
struct C_33ade0_1;
struct C_33ade0_2;
struct C_33ade0 {
    void sub_0343450(unsigned, void*);
    void f_33ade0();
};
struct C_33ade0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_33ade0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_33ade0_1* m20;
    char _28[0x8];
};
extern char data_1b7a190;
void C_33ade0::f_33ade0() {
    C_33ade0_1* x0_1p;
    C_33ade0_2 fr0;
    fr0.m0 = &data_1b7a190;
    fr0.m8 = nullptr;
    fr0.m20 = (C_33ade0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_33ade0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0343450(14, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_33b6b0 {
struct C_33b6b0;
struct C_33b6b0_1;
struct C_33b6b0_2;
struct C_33b6b0_3;
struct C_33b6b0_4;
struct C_33b6b0_5;
struct C_33b6b0_6;
struct C_33b6b0_7;
struct C_33b6b0_8;
struct C_33b6b0_9;
struct C_33b6b0_10;
struct C_33b6b0_11;
struct C_33b6b0_12;
struct C_33b6b0_13;
struct C_33b6b0_14;
struct C_33b6b0_15;
struct C_33b6b0_16;
struct C_33b6b0 {
    void f_33b6b0();
    char _0[0x130];
    void* m130;
    Owner* m138;
    char _140[0x12b0];
    C_33b6b0_1* m13f0;
    char _13f8[0x8];
    void* m1400;
    Owner* m1408;
    void* m1410;
    Owner* m1418;
    void* m1420;
    Owner* m1428;
    void* m1430;
    Owner* m1438;
    void* m1440;
    Owner* m1448;
    void* m1450;
    Owner* m1458;
    void* m1460;
    Owner* m1468;
    void* m1470;
    Owner* m1478;
    void* m1480;
    Owner* m1488;
    void* m1490;
    Owner* m1498;
    void* m14a0;
    Owner* m14a8;
    void* m14b0;
    Owner* m14b8;
    void* m14c0;
    Owner* m14c8;
    void* m14d0;
    Owner* m14d8;
};
struct C_33b6b0_1 {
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
    virtual void* v33();
};
struct C_33b6b0_2 {
    void sub_1033cd0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_33b6b0_3 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_4 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_5 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_6 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_7 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_8 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_9 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_10 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_11 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_12 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_13 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_14 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_15 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_33b6b0_16 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
extern char data_16bd8a0;
extern char data_16bf703;
extern char data_16c0668;
extern char data_16c2b11;
extern char data_16c79fa;
extern char data_16c806b;
extern char data_16cc962;
extern char data_16d6de3;
extern char data_16de372;
extern char data_16df78d;
extern char data_16dfff4;
extern char data_16e7031;
extern char data_16e7e5e;
extern char data_16eb83d;
void C_33b6b0::f_33b6b0() {
    C_33b6b0_1* x0_10;
    C_33b6b0_1* x0_14;
    C_33b6b0_1* x0_18;
    C_33b6b0_1* x0_2;
    C_33b6b0_1* x0_22;
    C_33b6b0_1* x0_26;
    C_33b6b0_1* x0_30;
    C_33b6b0_1* x0_34;
    C_33b6b0_1* x0_38;
    C_33b6b0_1* x0_42;
    C_33b6b0_1* x0_46;
    C_33b6b0_1* x0_50;
    C_33b6b0_1* x0_54;
    C_33b6b0_1* x0_6;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x20_3;
    void* x21_1;
    Owner* x21_2;
    Owner* x22_1;
    Owner* x22_10;
    Owner* x22_11;
    Owner* x22_12;
    Owner* x22_13;
    Owner* x22_14;
    Owner* x22_15;
    Owner* x22_16;
    Owner* x22_17;
    Owner* x22_18;
    Owner* x22_19;
    Owner* x22_2;
    Owner* x22_20;
    Owner* x22_21;
    Owner* x22_22;
    Owner* x22_23;
    Owner* x22_24;
    Owner* x22_25;
    Owner* x22_26;
    Owner* x22_27;
    Owner* x22_28;
    Owner* x22_29;
    Owner* x22_3;
    Owner* x22_30;
    Owner* x22_31;
    Owner* x22_32;
    Owner* x22_33;
    Owner* x22_34;
    Owner* x22_35;
    Owner* x22_36;
    Owner* x22_37;
    Owner* x22_38;
    Owner* x22_39;
    Owner* x22_4;
    Owner* x22_5;
    Owner* x22_6;
    Owner* x22_7;
    Owner* x22_8;
    Owner* x22_9;
    void* x8_11;
    void* x8_15;
    void* x8_19;
    void* x8_23;
    void* x8_27;
    void* x8_3;
    void* x8_31;
    void* x8_35;
    void* x8_39;
    void* x8_43;
    void* x8_47;
    void* x8_51;
    void* x8_55;
    void* x8_7;
    Owner* x9_1;
    Owner* x9_11;
    Owner* x9_13;
    Owner* x9_15;
    Owner* x9_17;
    Owner* x9_19;
    Owner* x9_21;
    Owner* x9_23;
    Owner* x9_25;
    Owner* x9_27;
    Owner* x9_3;
    Owner* x9_5;
    Owner* x9_7;
    Owner* x9_9;
    C_33b6b0_2 fr150;
    C_33b6b0_3 fr138;
    C_33b6b0_4 fr120;
    C_33b6b0_5 fr108;
    C_33b6b0_6 frf0;
    C_33b6b0_7 frd8;
    C_33b6b0_8 frc0;
    C_33b6b0_9 fra8;
    C_33b6b0_10 fr90;
    C_33b6b0_11 fr78;
    C_33b6b0_12 fr60;
    C_33b6b0_13 fr48;
    C_33b6b0_14 fr30;
    C_33b6b0_15 fr18;
    C_33b6b0_16 fr0;
    x21_1 = m130;
    x19_1 = m138;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c01_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr138.sub_1046550(x21_1, &data_16e7031);
    x0_2 = m13f0;
    {
    auto c167_ = [&]() INLINE {
        Owner* x21_3e = fr138.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c167_)> c167{c167_, true};
    fr150.sub_1033cd0(&fr138, x0_2->v33());
    c167.on = false;
    }
    x8_3 = fr150.m0;
    x9_1 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1400 = x8_3;
    x22_1 = m1408;
    m1408 = x9_1;
    if (x22_1) {
        x22_1->__release_shared();
    }
    x22_2 = fr150.m8;
    if (x22_2) {
        x22_2->__release_shared();
    }
    x22_3 = fr138.m8;
    if (x22_3) {
        x22_3->__release_shared();
    }
    {
    auto c168_ = [&]() INLINE {
    };
    Guard<decltype(c168_)> c168{c168_, true};
    fr120.sub_1046550(x21_1, &data_16d6de3);
    c168.on = false;
    }
    x0_6 = m13f0;
    {
    auto c169_ = [&]() INLINE {
        Owner* x21_3e = fr120.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c169_)> c169{c169_, true};
    fr150.sub_1033cd0(&fr120, x0_6->v33());
    c169.on = false;
    }
    x8_7 = fr150.m0;
    x9_3 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1410 = x8_7;
    x22_4 = m1418;
    m1418 = x9_3;
    if (x22_4) {
        x22_4->__release_shared();
    }
    x22_5 = fr150.m8;
    if (x22_5) {
        x22_5->__release_shared();
    }
    x22_6 = fr120.m8;
    if (x22_6) {
        x22_6->__release_shared();
    }
    {
    auto c170_ = [&]() INLINE {
    };
    Guard<decltype(c170_)> c170{c170_, true};
    fr108.sub_1046550(x21_1, &data_16c2b11);
    c170.on = false;
    }
    x0_10 = m13f0;
    {
    auto c171_ = [&]() INLINE {
        Owner* x21_3e = fr108.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c171_)> c171{c171_, true};
    fr150.sub_1033cd0(&fr108, x0_10->v33());
    c171.on = false;
    }
    x8_11 = fr150.m0;
    x9_5 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1420 = x8_11;
    x22_7 = m1428;
    m1428 = x9_5;
    if (x22_7) {
        x22_7->__release_shared();
    }
    x22_8 = fr150.m8;
    if (x22_8) {
        x22_8->__release_shared();
    }
    x22_9 = fr108.m8;
    if (x22_9) {
        x22_9->__release_shared();
    }
    {
    auto c172_ = [&]() INLINE {
    };
    Guard<decltype(c172_)> c172{c172_, true};
    frf0.sub_1046550(x21_1, &data_16de372);
    c172.on = false;
    }
    x0_14 = m13f0;
    {
    auto c173_ = [&]() INLINE {
        Owner* x21_3e = frf0.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c173_)> c173{c173_, true};
    fr150.sub_1033cd0(&frf0, x0_14->v33());
    c173.on = false;
    }
    x8_15 = fr150.m0;
    x9_7 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1430 = x8_15;
    x22_10 = m1438;
    m1438 = x9_7;
    if (x22_10) {
        x22_10->__release_shared();
    }
    x22_11 = fr150.m8;
    if (x22_11) {
        x22_11->__release_shared();
    }
    x22_12 = frf0.m8;
    if (x22_12) {
        x22_12->__release_shared();
    }
    {
    auto c174_ = [&]() INLINE {
    };
    Guard<decltype(c174_)> c174{c174_, true};
    frd8.sub_1046550(x21_1, &data_16df78d);
    c174.on = false;
    }
    x0_18 = m13f0;
    {
    auto c175_ = [&]() INLINE {
        Owner* x21_3e = frd8.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c175_)> c175{c175_, true};
    fr150.sub_1033cd0(&frd8, x0_18->v33());
    c175.on = false;
    }
    x8_19 = fr150.m0;
    x9_9 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1440 = x8_19;
    x22_13 = m1448;
    m1448 = x9_9;
    if (x22_13) {
        x22_13->__release_shared();
    }
    x22_14 = fr150.m8;
    if (x22_14) {
        x22_14->__release_shared();
    }
    x22_15 = frd8.m8;
    if (x22_15) {
        x22_15->__release_shared();
    }
    {
    auto c176_ = [&]() INLINE {
    };
    Guard<decltype(c176_)> c176{c176_, true};
    frc0.sub_1046550(x21_1, &data_16c79fa);
    c176.on = false;
    }
    x0_22 = m13f0;
    {
    auto c177_ = [&]() INLINE {
        Owner* x21_3e = frc0.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c177_)> c177{c177_, true};
    fr150.sub_1033cd0(&frc0, x0_22->v33());
    c177.on = false;
    }
    x8_23 = fr150.m0;
    x9_11 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1450 = x8_23;
    x22_16 = m1458;
    m1458 = x9_11;
    if (x22_16) {
        x22_16->__release_shared();
    }
    x22_17 = fr150.m8;
    if (x22_17) {
        x22_17->__release_shared();
    }
    x22_18 = frc0.m8;
    if (x22_18) {
        x22_18->__release_shared();
    }
    {
    auto c178_ = [&]() INLINE {
    };
    Guard<decltype(c178_)> c178{c178_, true};
    fra8.sub_1046550(x21_1, &data_16c806b);
    c178.on = false;
    }
    x0_26 = m13f0;
    {
    auto c179_ = [&]() INLINE {
        Owner* x21_3e = fra8.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c179_)> c179{c179_, true};
    fr150.sub_1033cd0(&fra8, x0_26->v33());
    c179.on = false;
    }
    x8_27 = fr150.m0;
    x9_13 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1460 = x8_27;
    x22_19 = m1468;
    m1468 = x9_13;
    if (x22_19) {
        x22_19->__release_shared();
    }
    x22_20 = fr150.m8;
    if (x22_20) {
        x22_20->__release_shared();
    }
    x22_21 = fra8.m8;
    if (x22_21) {
        x22_21->__release_shared();
    }
    {
    auto c180_ = [&]() INLINE {
    };
    Guard<decltype(c180_)> c180{c180_, true};
    fr90.sub_1046550(x21_1, &data_16bd8a0);
    c180.on = false;
    }
    x0_30 = m13f0;
    {
    auto c181_ = [&]() INLINE {
        Owner* x21_3e = fr90.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c181_)> c181{c181_, true};
    fr150.sub_1033cd0(&fr90, x0_30->v33());
    c181.on = false;
    }
    x8_31 = fr150.m0;
    x9_15 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1470 = x8_31;
    x22_22 = m1478;
    m1478 = x9_15;
    if (x22_22) {
        x22_22->__release_shared();
    }
    x22_23 = fr150.m8;
    if (x22_23) {
        x22_23->__release_shared();
    }
    x22_24 = fr90.m8;
    if (x22_24) {
        x22_24->__release_shared();
    }
    {
    auto c182_ = [&]() INLINE {
    };
    Guard<decltype(c182_)> c182{c182_, true};
    fr78.sub_1046550(x21_1, &data_16cc962);
    c182.on = false;
    }
    x0_34 = m13f0;
    {
    auto c183_ = [&]() INLINE {
        Owner* x21_3e = fr78.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c183_)> c183{c183_, true};
    fr150.sub_1033cd0(&fr78, x0_34->v33());
    c183.on = false;
    }
    x8_35 = fr150.m0;
    x9_17 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1480 = x8_35;
    x22_25 = m1488;
    m1488 = x9_17;
    if (x22_25) {
        x22_25->__release_shared();
    }
    x22_26 = fr150.m8;
    if (x22_26) {
        x22_26->__release_shared();
    }
    x22_27 = fr78.m8;
    if (x22_27) {
        x22_27->__release_shared();
    }
    {
    auto c184_ = [&]() INLINE {
    };
    Guard<decltype(c184_)> c184{c184_, true};
    fr60.sub_1046550(x21_1, &data_16dfff4);
    c184.on = false;
    }
    x0_38 = m13f0;
    {
    auto c185_ = [&]() INLINE {
        Owner* x21_3e = fr60.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c185_)> c185{c185_, true};
    fr150.sub_1033cd0(&fr60, x0_38->v33());
    c185.on = false;
    }
    x8_39 = fr150.m0;
    x9_19 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m1490 = x8_39;
    x22_28 = m1498;
    m1498 = x9_19;
    if (x22_28) {
        x22_28->__release_shared();
    }
    x22_29 = fr150.m8;
    if (x22_29) {
        x22_29->__release_shared();
    }
    x22_30 = fr60.m8;
    if (x22_30) {
        x22_30->__release_shared();
    }
    {
    auto c186_ = [&]() INLINE {
    };
    Guard<decltype(c186_)> c186{c186_, true};
    fr48.sub_1046550(x21_1, &data_16bf703);
    c186.on = false;
    }
    x0_42 = m13f0;
    {
    auto c187_ = [&]() INLINE {
        Owner* x21_3e = fr48.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c187_)> c187{c187_, true};
    fr150.sub_1033cd0(&fr48, x0_42->v33());
    c187.on = false;
    }
    x8_43 = fr150.m0;
    x9_21 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m14a0 = x8_43;
    x22_31 = m14a8;
    m14a8 = x9_21;
    if (x22_31) {
        x22_31->__release_shared();
    }
    x22_32 = fr150.m8;
    if (x22_32) {
        x22_32->__release_shared();
    }
    x22_33 = fr48.m8;
    if (x22_33) {
        x22_33->__release_shared();
    }
    {
    auto c188_ = [&]() INLINE {
    };
    Guard<decltype(c188_)> c188{c188_, true};
    fr30.sub_1046550(x21_1, &data_16c0668);
    c188.on = false;
    }
    x0_46 = m13f0;
    {
    auto c189_ = [&]() INLINE {
        Owner* x21_3e = fr30.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c189_)> c189{c189_, true};
    fr150.sub_1033cd0(&fr30, x0_46->v33());
    c189.on = false;
    }
    x8_47 = fr150.m0;
    x9_23 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m14b0 = x8_47;
    x22_34 = m14b8;
    m14b8 = x9_23;
    if (x22_34) {
        x22_34->__release_shared();
    }
    x22_35 = fr150.m8;
    if (x22_35) {
        x22_35->__release_shared();
    }
    x22_36 = fr30.m8;
    if (x22_36) {
        x22_36->__release_shared();
    }
    {
    auto c190_ = [&]() INLINE {
    };
    Guard<decltype(c190_)> c190{c190_, true};
    fr18.sub_1046550(x21_1, &data_16e7e5e);
    c190.on = false;
    }
    x0_50 = m13f0;
    {
    auto c191_ = [&]() INLINE {
        Owner* x21_3e = fr18.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c191_)> c191{c191_, true};
    fr150.sub_1033cd0(&fr18, x0_50->v33());
    c191.on = false;
    }
    x8_51 = fr150.m0;
    x9_25 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m14c0 = x8_51;
    x22_37 = m14c8;
    m14c8 = x9_25;
    if (x22_37) {
        x22_37->__release_shared();
    }
    x22_38 = fr150.m8;
    if (x22_38) {
        x22_38->__release_shared();
    }
    x22_39 = fr18.m8;
    if (x22_39) {
        x22_39->__release_shared();
    }
    {
    auto c192_ = [&]() INLINE {
    };
    Guard<decltype(c192_)> c192{c192_, true};
    fr0.sub_1046550(x21_1, &data_16eb83d);
    c192.on = false;
    }
    x0_54 = m13f0;
    {
    auto c193_ = [&]() INLINE {
        Owner* x21_3e = fr0.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c193_)> c193{c193_, true};
    fr150.sub_1033cd0(&fr0, x0_54->v33());
    c193.on = false;
    }
    c01.on = false;
    }
    x8_55 = fr150.m0;
    x9_27 = fr150.m8;
    fr150.m0 = nullptr;
    fr150.m8 = nullptr;
    m14d0 = x8_55;
    x21_2 = m14d8;
    m14d8 = x9_27;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x20_2 = fr150.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_33d980 {
struct C_33d980_0;
struct C_33d980_1;
struct C_33d980_2;
struct C_33d980_7;
struct C_33d980_3;
struct C_33d980_8;
struct C_33d980_4;
struct C_33d980_5;
struct C_33d980_6;
struct C_33d980_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_33d980_3* m0;
    C_33d980_4* m8;
    char _10[0x10];
    C_33d980_6* m20;
    char _28[0x8];
};
struct C_33d980_1 {
    void* m0;
    unsigned long m8;
};
struct C_33d980_2 {
    C_33d980_3* m0;
    C_33d980_4* m8;
    char _10[0x10];
    C_33d980_5* m20;
    char _28[0x8];
};
struct C_33d980_7 {
};
struct C_33d980_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_33d980_7 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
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
struct C_33d980_8 {
};
struct C_33d980_4 {
    char _0[0x13f0];
    C_33d980_8 m13f0;
    char _13f1[0x12f];
    void* m1520;
    Owner* m1528;
    char _1530[0x10];
    C_33d980_3* m1540;
    C_33d980_4* m1548;
};
struct C_33d980_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_33d980_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void sub_03457e0(void*, void*, void*);
extern C_33d980_3 data_16b9a2f;
extern char data_16c064e;
extern char data_16f0eec;
extern C_33d980_3 data_1b79dc8;
void f_33d980(C_33d980_4* x0) {
    C_33d980_0 fr40;
    C_33d980_1 fr30;
    C_33d980_2 fr0;
    fr30.m0 = &data_16c064e;
    fr30.m8 = 25;
    fr40.sub_0169080(x0, &fr30, &data_16f0eec);
    C_33d980_3* x8_4 = fr40.m0;
    C_33d980_4* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_33d980_4* x20_1 = x0->m1548;
    x0->m1540 = x8_4;
    x0->m1548 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_33d980_4* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    C_33d980_3* x8_5 = x0->m1540;
    x8_5->md1 = 5;
    unsigned x9_3 = x8_5->mca;
    x8_5->mca = x9_3 & 0xfffffff7;
    C_33d980_3* x8_6 = x0->m1540;
    x8_6->md6 = 6;
    unsigned x9_6 = x8_6->mca;
    x8_6->mca = x9_6 & 0xfffffeff;
    C_33d980_3* x8_7 = x0->m1540;
    x8_7->md4 = 7;
    unsigned x9_9 = x8_7->mca;
    x8_7->mca = x9_9 & 0xffffffbf;
    C_33d980_3* x8_8 = x0->m1540;
    x8_8->md9 = 8;
    unsigned x9_12 = x8_8->mca;
    x8_8->mca = x9_12 & 0xfffff7ff;
    C_33d980_3* x8_9 = x0->m1540;
    x8_9->md5 = 9;
    unsigned x9_15 = x8_9->mca;
    x8_9->mca = x9_15 & 0xffffff7f;
    C_33d980_3* x8_10 = x0->m1540;
    x8_10->md0 = 10;
    unsigned x9_18 = x8_10->mca;
    x8_10->mca = x9_18 & 0xfffffffb;
    C_33d980_3* x8_11 = x0->m1540;
    x8_11->md7 = 11;
    unsigned x9_21 = x8_11->mca;
    x8_11->mca = x9_21 & 0xfffffdff;
    C_33d980_3* x8_12 = x0->m1540;
    x8_12->md2 = 12;
    unsigned x9_24 = x8_12->mca;
    x8_12->mca = x9_24 & 0xffffffef;
    C_33d980_3* x8_13 = x0->m1540;
    x8_13->md3 = 13;
    unsigned x9_27 = x8_13->mca;
    x8_13->mca = x9_27 & 0xffffffdf;
    C_33d980_3* x8_14 = x0->m1540;
    x8_14->mcf = 14;
    unsigned x9_30 = x8_14->mca;
    x8_14->mca = x9_30 & 0xfffffffd;
    C_33d980_3* x8_15 = x0->m1540;
    x8_15->md8 = 15;
    unsigned x9_33 = x8_15->mca;
    x8_15->mca = x9_33 & 0xfffffbff;
    C_33d980_3* x8_16 = x0->m1540;
    fr0.m0 = &data_1b79dc8;
    fr0.m8 = x0;
    fr0.m20 = (C_33d980_5*)&fr0;
    fr40.m20 = (C_33d980_6*)&fr40;
    fr40.m0 = &data_1b79dc8;
    fr40.m8 = x0;
    fr40.sub_0169730(&x8_16->m80);
    C_33d980_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_33d980_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_33d980_3* x8_22 = x0->m1540;
    void* x10_2 = x0->m1520;
    Owner* x9_37 = x0->m1528;
    if (x9_37) {
        x9_37->__add_shared();
    }
    Owner* x20_4 = x8_22->m60;
    x8_22->m58 = x10_2;
    x8_22->m60 = x9_37;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr40.m0 = &data_16b9a2f;
    fr40.m8 = (C_33d980_4*)7;
    sub_03457e0(x0, &fr40, &x0->m13f0);
    C_33d980_3* x8_26 = x0->m1540;
    x8_26->md9 = 4;
    x8_26->mca = x8_26->mca & 0xfffff7ff;
}
}

namespace at_33fdb0 {
struct C_33fdb0_2;
struct C_33fdb0_0;
struct C_33fdb0_1;
struct C_33fdb0_2 {
};
struct C_33fdb0_0 {
    char _0[0xff0];
    C_33fdb0_2 mff0;
    char _ff1[0xd];
    unsigned char mffe;
};
struct C_33fdb0_1 {
    C_33fdb0_0* m0;
    Owner* m8;
};
void sub_03306c0(void*);
void sub_03362f0(void*, unsigned);
LOCAL void f_33fdb0(C_33fdb0_1* x0) {
    Owner* x19_1;
    C_33fdb0_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_03362f0(&x20_2->mff0, x20_2->mffe);
    }
    sub_03306c0(x19_1);
}
}

namespace at_33ffc0 {
struct C_33ffc0_2;
struct C_33ffc0_0;
struct C_33ffc0_1;
struct C_33ffc0_2 {
};
struct C_33ffc0_0 {
    char _0[0xff0];
    C_33ffc0_2 mff0;
    char _ff1[0x61f];
    unsigned long m1610;
    char _1618[0x50];
    unsigned char m1668;
    char _1669[0x3];
    unsigned m166c;
    unsigned char m1670;
};
struct C_33ffc0_1 {
    C_33ffc0_0* m0;
    Owner* m8;
};
void sub_03306c0(void*);
void sub_03362f0(void*, unsigned);
LOCAL void f_33ffc0(C_33ffc0_1* x0) {
    Owner* x19_1;
    C_33ffc0_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        if (x20_2->m1610 <= 4) {
            x20_2->m1668 = 1;
            x20_2->m166c = 0;
            x20_2->m1670 = 0;
        }
        sub_03362f0(&x20_2->mff0, 1);
    }
    sub_03306c0(x19_1);
}
}

}
// family 0x0332880 _ZN3per9at_3328808C_3328808f_332880Ev
// family 0x0335110 _ZN3per9at_3351108C_3351108f_335110Ev
// family 0x03351d0 _ZN3per9at_3351d08C_3351d08f_3351d0Ev
// family 0x0335700 _ZN3per9at_3357008C_3357008f_335700Ev
// family 0x0336130 _ZN3per9at_3361308C_3361308f_336130Ev
// family 0x0338ec0 _ZN3per9at_338ec08C_338ec08f_338ec0EPNS0_10C_338ec0_2E
// family 0x0339c50 _ZN3per9at_339c508C_339c508f_339c50EPNS0_10C_339c50_3E
// family 0x033ad90 _ZN3per9at_33ad908C_33ad908f_33ad90Ev
// family 0x033ada0 _ZN3per9at_33ada08C_33ada08f_33ada0Ev
// family 0x033ade0 _ZN3per9at_33ade08C_33ade08f_33ade0Ev
// family 0x033b6b0 _ZN3per9at_33b6b08C_33b6b08f_33b6b0Ev
// family 0x033d980 _ZN3per9at_33d9808f_33d980EPNS0_10C_33d980_4E
// family 0x033fdb0 _ZN3per9at_33fdb08f_33fdb0EPNS0_10C_33fdb0_1E
// family 0x033ffc0 _ZN3per9at_33ffc08f_33ffc0EPNS0_10C_33ffc0_1E
