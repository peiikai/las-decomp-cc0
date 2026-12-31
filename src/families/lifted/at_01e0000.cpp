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
#include "actor/copies.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_1e40f0 {
struct C_1e40f0_2;
struct C_1e40f0;
struct C_1e40f0_1;
struct C_1e40f0_2 {
    void sub_01e2020(unsigned);
};
struct C_1e40f0 {
    void f_1e40f0();
    char _0[0x1010];
    C_1e40f0_2 m1010;
    char _1011[0x37f];
    float m1390;
    unsigned m1394;
    float m1398;
    float m139c;
};
struct C_1e40f0_1 {
    float m0;
};
extern C_1e40f0_1 data_1cc6e88;
void C_1e40f0::f_1e40f0() {
    float s0_1 = m1398;
    float s2_1 = m139c;
    float s1_1 = data_1cc6e88.m0;
    m1390 = m1390 + s0_1 * s1_1;
    float s0_4 = s2_1 - s1_1;
    m139c = s0_4;
    if (!(s0_4 <= 0.0f)) {
        return;
    }
    *(unsigned*)&m1390 = m1394;
    m1010.sub_01e2020((randomNext() % 100 < 20 ? 2 : 1));
}
}

namespace at_1e4350 {
struct C_1e4350_3;
struct C_1e4350;
struct C_1e4350_1;
struct C_1e4350_2;
struct C_1e4350_3 {
    void sub_01e2020(unsigned);
};
struct C_1e4350 {
    void f_1e4350();
    char _0[0x1010];
    C_1e4350_3 m1010;
    char _1011[0x36f];
    V4 m1380;
    char _1390[0x10];
    V4 m13a0;
    float m13b0;
};
struct C_1e4350_1 {
    float m0;
};
struct C_1e4350_2 {
    float m0;
};
extern C_1e4350_1 data_1cc6e80;
extern C_1e4350_2 data_1cc6e88;
void C_1e4350::f_1e4350() {
    V4 q0_1 = vOne(data_1cc6e80.m0);
    V4 q1_1 = m13a0;
    m1380 = vMul(q1_1, vDup(q0_1, 0));
    float s0_3 = data_1cc6e88.m0;
    float s0_4 = m13b0 - s0_3;
    m13b0 = s0_4;
    if (!(s0_4 <= 0.0f)) {
        return;
    }
    m1010.sub_01e2020(0);
}
}

namespace at_1e5a20 {
struct C_1e5a20;
struct C_1e5a20_2;
struct C_1e5a20_1;
struct C_1e5a20 {
    void f_1e5a20();
    char _0[0x8];
    C_1e5a20_1* m8;
};
struct C_1e5a20_2 {
    void sub_01e2020(unsigned);
};
struct C_1e5a20_1 {
    char _0[0x1010];
    C_1e5a20_2 m1010;
};
void C_1e5a20::f_1e5a20() {
    m8->m1010.sub_01e2020(0);
}
}

namespace at_1e5fa0 {
struct C_1e5fa0;
struct C_1e5fa0_1;
struct C_1e5fa0 {
    unsigned long f_1e5fa0(void* x1, void* x2);
    char _0[0x8];
    C_1e5fa0_1* m8;
};
struct C_1e5fa0_1 {
    unsigned long sub_01e0bb0(void*, void*);
};
unsigned long C_1e5fa0::f_1e5fa0(void* x1, void* x2) {
    void* undef;
    return m8->sub_01e0bb0(undef, x2) & 65535;
}
}

namespace at_1ebbc0 {
struct C_1ebbc0;
struct C_1ebbc0_1;
struct C_1ebbc0 {
    void sub_01ee570();
    void f_1ebbc0();
    char _0[0x1424];
    unsigned char m1424;
    char _1425[0x83];
    C_1ebbc0_1* m14a8;
};
struct C_1ebbc0_1 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_1ebbc0::f_1ebbc0() {
    sub_01ee570();
    if (m1424 != 0) {
        m1424 = 0;
        m14a8->sub_00e84b0(0, 0);
        return;
    }
}
}

namespace at_1efb00 {
struct C_1efb00_2;
struct C_1efb00;
struct C_1efb00_1;
struct C_1efb00_3;
struct C_1efb00_2 {
    void sub_01ed8c0(unsigned);
};
struct C_1efb00 {
    void f_1efb00();
    char _0[0x1030];
    C_1efb00_2 m1030;
    char _1031[0x3bf];
    float m13f0;
    unsigned m13f4;
    float m13f8;
    char _13fc[0x14];
    unsigned long m1410;
    float m1418;
    char _141c[0x1c];
    C_1efb00_1* m1438;
};
struct C_1efb00_1 {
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
    virtual bool v23(unsigned);
};
struct C_1efb00_3 {
    float m0;
};
extern C_1efb00_3 data_1cc6e88;
void C_1efb00::f_1efb00() {
    float s0_2 = m13f8 * data_1cc6e88.m0;
    m13f0 = m13f0 + s0_2;
    C_1efb00_1* x0_1 = m1438;
    if (x0_1->v23(0)) {
        unsigned x8_4 = m13f4;
        *(unsigned*)&m13f0 = x8_4;
        m1410 = 0x3f4000003e99999aul;
        m1418 = 0.5f;
        C_1efb00_2* x0_3 = &m1030;
        x0_3->sub_01ed8c0(2);
        return;
    }
}
}

namespace at_1efb90 {
struct C_1efb90_2;
struct C_1efb90;
struct C_1efb90_1;
struct C_1efb90_3;
struct C_1efb90_2 {
    void sub_01ed8c0(unsigned);
};
struct C_1efb90 {
    void f_1efb90();
    char _0[0x1030];
    C_1efb90_2 m1030;
    char _1031[0x3bf];
    float m13f0;
    unsigned m13f4;
    float m13f8;
    char _13fc[0x14];
    unsigned long m1410;
    float m1418;
    char _141c[0x1c];
    C_1efb90_1* m1438;
};
struct C_1efb90_1 {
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
    virtual bool v23(unsigned);
};
struct C_1efb90_3 {
    float m0;
};
extern C_1efb90_3 data_1cc6e88;
void C_1efb90::f_1efb90() {
    float s0_2 = m13f8 * data_1cc6e88.m0;
    m13f0 = m13f0 + s0_2;
    C_1efb90_1* x0_1 = m1438;
    if (x0_1->v23(0)) {
        unsigned x8_4 = m13f4;
        *(unsigned*)&m13f0 = x8_4;
        m1410 = 0x3f99999a3f000000ul;
        m1418 = 2.0f;
        C_1efb90_2* x0_3 = &m1030;
        x0_3->sub_01ed8c0(2);
        return;
    }
}
}

namespace at_1efdd0 {
struct C_1efdd0_2;
struct C_1efdd0;
struct C_1efdd0_1;
struct C_1efdd0_2 {
    void sub_01ed8c0(unsigned);
};
struct C_1efdd0 {
    void f_1efdd0();
    char _0[0x1030];
    C_1efdd0_2 m1030;
    char _1031[0x39f];
    unsigned char m13d0;
    unsigned char m13d1;
    char _13d2[0xe];
    V4 m13e0;
    char _13f0[0x10];
    V4 m1400;
    char _1410[0xc];
    float m141c;
};
struct C_1efdd0_1 {
    float m0;
};
extern C_1efdd0_1 data_1cc6e80;
void C_1efdd0::f_1efdd0() {
    V4 q2_1 = vOne(data_1cc6e80.m0);
    V4 q0_1 = m1400;
    V4 q0_2 = vMix(q0_1, vOne(vGet(q0_1, 1) - vGet(q2_1, 0) * m141c), 0, 4, 2, 3);
    m1400 = q0_2;
    m13e0 = vMul(q0_2, vDup(q2_1, 0));
    if (!((unsigned long)m13d1 >> 2 & 1) || (unsigned long)m13d0 >> 2 & 1) {
        return;
    }
    m1030.sub_01ed8c0(3);
}
}

namespace at_1efe30 {
struct C_1efe30;
struct C_1efe30_1;
struct C_1efe30 {
    void f_1efe30();
    char _0[0x1448];
    C_1efe30_1* m1448;
};
struct C_1efe30_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_1efe30::f_1efe30() {
    m1448->m1c4 = 1;
}
}

namespace at_1efe40 {
struct C_1efe40;
struct C_1efe40_1;
struct C_1efe40_2;
struct C_1efe40 {
    void f_1efe40();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x3b0];
    Wide m13e0;
    char _13f0[0x48];
    C_1efe40_1* m1438;
};
struct C_1efe40_1 {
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
struct C_1efe40_2 {
    void* m0;
    Owner* m8;
};
void C_1efe40::f_1efe40() {
    C_1efe40_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1efe40_2 fr0;
    x0_1 = m1438;
    fr0.m0 = m1020;
    x8_2 = m1028;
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
    put16(m13e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_1eff40 {
struct C_1eff40_1;
struct C_1eff40;
struct C_1eff40_2;
struct C_1eff40_1 {
    void sub_01ed8c0(unsigned);
};
struct C_1eff40 {
    void f_1eff40();
    char _0[0x1030];
    C_1eff40_1 m1030;
    char _1031[0x407];
    C_1eff40_2* m1438;
};
struct C_1eff40_2 {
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
void C_1eff40::f_1eff40() {
    if (m1438->v23(0) >> 0 & 1) {
        m1030.sub_01ed8c0(0);
        return;
    }
}
}

}
// family 0x01e40f0 _ZN3per9at_1e40f08C_1e40f08f_1e40f0Ev
// family 0x01e4350 _ZN3per9at_1e43508C_1e43508f_1e4350Ev
// family 0x01e5a20 _ZN3per9at_1e5a208C_1e5a208f_1e5a20Ev
// family 0x01e5fa0 _ZN3per9at_1e5fa08C_1e5fa08f_1e5fa0EPvS2_
// family 0x01ebbc0 _ZN3per9at_1ebbc08C_1ebbc08f_1ebbc0Ev
// family 0x01efb00 _ZN3per9at_1efb008C_1efb008f_1efb00Ev
// family 0x01efb90 _ZN3per9at_1efb908C_1efb908f_1efb90Ev
// family 0x01efdd0 _ZN3per9at_1efdd08C_1efdd08f_1efdd0Ev
// family 0x01efe30 _ZN3per9at_1efe308C_1efe308f_1efe30Ev
// family 0x01efe40 _ZN3per9at_1efe408C_1efe408f_1efe40Ev
// family 0x01eff40 _ZN3per9at_1eff408C_1eff408f_1eff40Ev
