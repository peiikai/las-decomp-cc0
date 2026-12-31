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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_450180 {
struct C_450180;
struct C_450180_1;
struct C_450180_2;
struct C_450180 {
    void f_450180();
    char _0[0x1050];
    void* m1050;
    Owner* m1058;
    char _1060[0x3d0];
    void* m1430;
    char _1438[0x4];
    unsigned m143c;
    unsigned m1440;
    char _1444[0x14];
    unsigned m1458;
    char _145c[0x14];
    C_450180_1* m1470;
};
struct C_450180_1 {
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
struct C_450180_2 {
    void* m0;
    Owner* m8;
};
void C_450180::f_450180() {
    C_450180_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_450180_2 fr0;
    x0_1 = m1470;
    fr0.m0 = m1050;
    x8_2 = m1058;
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
    m1430 = nullptr;
    m143c = 0;
    m1440 = 0;
    m1458 = 0;
}
}

namespace at_450280 {
struct C_450280_3;
struct C_450280;
struct C_450280_1;
struct C_450280_2;
struct C_450280_3 {
    void sub_044f210(unsigned);
};
struct C_450280 {
    void f_450280();
    char _0[0x1060];
    C_450280_3 m1060;
    char _1061[0x44f];
    C_450280_1* m14b0;
};
struct C_450280_1 {
    char _0[0x160];
    C_450280_2* m160;
    char _168[0x124];
    float m28c;
};
struct C_450280_2 {
    char _0[0x4];
    float m4;
    float m8;
};
void C_450280::f_450280() {
    C_450280_1* x8_1 = m14b0;
    C_450280_2* x9_1 = x8_1->m160;
    float s0_2 = x9_1->m4 + x9_1->m8;
    if (!(x8_1->m28c <= s0_2 * s0_2)) {
        return;
    }
    m1060.sub_044f210(1);
}
}

namespace at_4503e0 {
struct C_4503e0_1;
struct C_4503e0;
struct C_4503e0_1 {
    void sub_044f210(unsigned);
};
struct C_4503e0 {
    void f_4503e0();
    char _0[0x1060];
    C_4503e0_1 m1060;
    char _1061[0x3a3];
    short m1404;
    short m1406;
};
void C_4503e0::f_4503e0() {
    unsigned x8_1 = (unsigned)m1404;
    unsigned x9_1 = (unsigned)m1406;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1404 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m1060.sub_044f210(2);
}
}

namespace at_450690 {
struct C_450690_1;
struct C_450690;
struct C_450690_1 {
    void sub_044f210(unsigned);
};
struct C_450690 {
    void sub_044f120(unsigned);
    unsigned sub_0451780();
    void sub_0451eb0();
    void f_450690();
    char _0[0x1060];
    C_450690_1 m1060;
    char _1061[0x3a3];
    short m1404;
    short m1406;
    char _1408[0x34];
    float m143c;
    unsigned m1440;
    char _1444[0x10];
    float m1454;
    char _1458[0x4];
    unsigned char m145c;
};
void C_450690::f_450690() {
    unsigned x8_1 = (unsigned)m1404;
    if ((int)x8_1 < (int)m1406) {
        m1404 = x8_1 + 1;
    }
    if (m145c != 0 && !(sub_0451780() >> 0 & 1)) {
        sub_044f120(1);
        m145c = 0;
    }
    if ((int)m1404 < (int)m1406) {
        unsigned long x8_8 = (long)(((float)bits<unsigned>(m143c) * 8.381903171539307e-08f + m1454) * 2147483648.0f / 180.0f);
        *(unsigned*)&m143c = (unsigned)x8_8;
        m1440 = (unsigned)x8_8;
        sub_0451eb0();
        return;
    }
    m1060.sub_044f210(0);
}
}

namespace at_450760 {
struct C_450760;
struct C_450760_1;
struct C_450760_2;
struct C_450760 {
    void f_450760();
    char _0[0x1030];
    void* m1030;
    Owner* m1038;
    char _1040[0x3f0];
    void* m1430;
    char _1438[0x4];
    unsigned m143c;
    unsigned m1440;
    char _1444[0x2c];
    C_450760_1* m1470;
};
struct C_450760_1 {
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
struct C_450760_2 {
    void* m0;
    Owner* m8;
};
void C_450760::f_450760() {
    C_450760_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_450760_2 fr0;
    x0_1 = m1470;
    fr0.m0 = m1030;
    x8_2 = m1038;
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
    m1430 = nullptr;
    m143c = 0;
    m1440 = 0;
}
}

namespace at_451760 {
struct C_451760;
struct C_451760_1;
struct C_451760_3;
struct C_451760_2;
struct C_451760 {
    void f_451760(void* x1, C_451760_1* x2);
    char _0[0x8];
    C_451760_2* m8;
};
struct C_451760_1 {
    unsigned char m0;
};
struct C_451760_3 {
    void sub_044f210(unsigned);
};
struct C_451760_2 {
    char _0[0x1060];
    C_451760_3 m1060;
};
void C_451760::f_451760(void* x1, C_451760_1* x2) {
    m8->m1060.sub_044f210(x2->m0);
}
}

namespace at_457060 {
struct C_457060_5;
struct C_457060_4;
struct C_457060_3;
struct C_457060;
struct C_457060_1;
struct C_457060_2;
struct C_457060_5 {
    void sub_0188c60();
};
struct C_457060_4 {
    void sub_015ae50();
};
struct C_457060_3 {
};
struct C_457060 {
    void sub_0455e10();
    void f_457060();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_457060_3 m1000;
    char _1001[0x1f];
    C_457060_2* m1020;
    char _1028[0x438];
    Owner* m1460;
    char _1468[0x8];
    C_457060_4 m1470;
    char _1471[0x157];
    Owner* m15c8;
    char _15d0[0x8];
    C_457060_1* m15d8;
    char _15e0[0x8];
    Owner* m15e8;
    char _15f0[0x8];
    Owner* m15f8;
    char _1600[0x8];
    Owner* m1608;
    char _1610[0x8];
    Owner* m1618;
    char _1620[0x8];
    Owner* m1628;
    C_457060_5 m1630;
    char _1631[0xb7];
    Owner* m16e8;
    char _16f0[0x8];
    Owner* m16f8;
    char _1700[0x8];
    Owner* m1708;
    char _1710[0x8];
    Owner* m1718;
    char _1720[0x8];
    Owner* m1728;
    char _1730[0x8];
    Owner* m1738;
    char _1740[0x8];
    Owner* m1748;
    char _1750[0x8];
    Owner* m1758;
    char _1760[0x8];
    Owner* m1768;
    char _1770[0x8];
    Owner* m1778;
    char _1780[0x8];
    Owner* m1788;
    char _1790[0x8];
    Owner* m1798;
    char _17a0[0x8];
    Owner* m17a8;
    char _17b0[0x8];
    Owner* m17b8;
};
struct C_457060_1 {
    void sub_0455db0();
};
struct C_457060_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b89818;
void C_457060::f_457060() {
    Owner* x20_1 = m17b8;
    m0 = &data_1b89818;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m17a8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1798;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1788;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1778;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1768;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1758;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1748;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1738;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1728;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1718;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1708;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m16f8;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m16e8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    m1630.sub_0188c60();
    Owner* x20_15 = m1628;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m1618;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m1608;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m15f8;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m15e8;
    if (x20_19) {
        x20_19->__release_shared();
    }
    C_457060_1* x0_2 = m15d8;
    x0_2->sub_0455db0();
    Owner* x0_3 = m15c8;
    if (x0_3) {
        x0_3->__release_weak();
    }
    m1470.sub_015ae50();
    Owner* x20_20 = m1460;
    if (x20_20) {
        x20_20->__release_shared();
    }
    C_457060_2* x0_5p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_0455e10();
}
}

namespace at_458c70 {
struct C_458c70;
struct C_458c70_1;
struct C_458c70 {
    void sub_001de40();
    void f_458c70();
    char _0[0x1458];
    void* m1458;
    Owner* m1460;
    char _1468[0x168];
    void* m15d0;
    C_458c70_1* m15d8;
    void* m15e0;
    Owner* m15e8;
    void* m15f0;
    Owner* m15f8;
    void* m1600;
    Owner* m1608;
    void* m1610;
    Owner* m1618;
    void* m1620;
    Owner* m1628;
    char _1630[0xb0];
    void* m16e0;
    Owner* m16e8;
    char _16f0[0xb0];
    void* m17a0;
    Owner* m17a8;
    void* m17b0;
    Owner* m17b8;
};
struct C_458c70_1 {
    void sub_0455db0();
};
void sub_0455db0(void*);
LOCAL void C_458c70::f_458c70() {
    Owner* x20_1 = m17b8;
    m17b0 = nullptr;
    m17b8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m17a8;
    m17a0 = nullptr;
    m17a8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m16e8;
    m16e0 = nullptr;
    m16e8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1628;
    m1620 = nullptr;
    m1628 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m15f8;
    m15f0 = nullptr;
    m15f8 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1608;
    m1600 = nullptr;
    m1608 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m15e8;
    m15e0 = nullptr;
    m15e8 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    C_458c70_1* x0_1 = m15d8;
    m15d0 = nullptr;
    m15d8 = nullptr;
    x0_1->sub_0455db0();
    sub_0455db0(nullptr);
    Owner* x20_8 = m1460;
    m1458 = nullptr;
    m1460 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1618;
    m1610 = nullptr;
    m1618 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    sub_001de40();
}
}

namespace at_459050 {
struct C_459050_6;
struct C_459050_5;
struct C_459050_4;
struct C_459050;
struct C_459050_1;
struct C_459050_2;
struct C_459050_3;
struct C_459050_6 {
    void sub_07cdea0(void*);
};
struct C_459050_5 {
    void sub_0459920(unsigned);
};
struct C_459050_4 {
};
struct C_459050 {
    void f_459050();
    char _0[0x80];
    C_459050_1* m80;
    char _88[0x1d8];
    C_459050_4 m260;
    char _261[0xf];
    V4 m270;
    char _280[0xd70];
    C_459050_5 mff0;
    char _ff1[0x467];
    C_459050_2* m1458;
    char _1460[0x10];
    C_459050_6 m1470;
    char _1471[0x6f];
    C_459050_3* m14e0;
    void* m14e8;
    char _14f0[0xb4];
    unsigned char m15a4;
    char _15a5[0x1b];
    void* m15c0;
    Owner* m15c8;
    char _15d0[0x210];
    void* m17e0;
    char _17e8[0x4];
    unsigned m17ec;
    unsigned m17f0;
    char _17f4[0x2c];
    unsigned char m1820;
};
struct C_459050_1 {
    void sub_0fb68e0(void*);
};
struct C_459050_2 {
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
struct C_459050_3 {
    char _0[0xb0];
    Wide mb0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void C_459050::f_459050() {
    C_459050_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_459050_2* x0_2 = m1458;
    x0_2->v24();
    m17e0 = nullptr;
    V4 q1_1 = m270;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, q1_1);
    unsigned long x8_16 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m17ec = (unsigned)x8_16;
    m17f0 = (unsigned)x8_16;
    m1470.sub_07cdea0(this);
    C_459050_3* x8_18 = m14e0;
    void* x20_1 = m14e8;
    if (isAlive(Copy((const void*)x8_18, (Owner*)x20_1))) {
        C_459050_3* x8_21 = m14e0;
        put16(x8_21->mb0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    m15a4 = 0;
    Owner* x0_4 = m15c8;
    m15c0 = nullptr;
    m15c8 = nullptr;
    if (x0_4) {
        x0_4->__release_weak();
    }
    m1820 = 255;
    mff0.sub_0459920(0);
}
}

namespace at_45bc20 {
struct C_45bc20 {
    void sub_045c320(unsigned, unsigned);
    void f_45bc20();
    char _0[0x17e4];
    float m17e4;
    float m17e8;
};
void C_45bc20::f_45bc20() {
    m17e4 = 0.05f;
    m17e8 = 0.22f;
    sub_045c320(0, 1);
}
}

namespace at_45bdd0 {
struct C_45bdd0 {
    void f_45bdd0();
    char _0[0x17e4];
    unsigned m17e4;
    float m17e8;
};
void C_45bdd0::f_45bdd0() {
    m17e4 = 0;
    m17e8 = 0.05f;
}
}

namespace at_45bdf0 {
struct C_45bdf0 {
    void sub_045c320(unsigned, unsigned);
    void f_45bdf0();
};
void C_45bdf0::f_45bdf0() {
    sub_045c320(1, 0);
}
}

namespace at_45c110 {
struct C_45c110;
struct C_45c110_1;
struct C_45c110 {
    void f_45c110();
    char _0[0x1600];
    C_45c110_1* m1600;
};
struct C_45c110_1 {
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
void sub_045ca30(unsigned);
void C_45c110::f_45c110() {
    sub_045ca30(0);
    m1600->v21(0);
}
}

namespace at_45c150 {
struct C_45c150 {
    void sub_045c320(unsigned, unsigned);
    void f_45c150();
};
void C_45c150::f_45c150() {
    sub_045c320(3, 0);
}
}

namespace at_45c160 {
struct C_45c160_1;
struct C_45c160;
struct C_45c160_2;
struct C_45c160_1 {
    void sub_0459920(unsigned);
};
struct C_45c160 {
    void f_45c160();
    char _0[0xff0];
    C_45c160_1 mff0;
    char _ff1[0x62f];
    C_45c160_2* m1620;
};
struct C_45c160_2 {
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
void C_45c160::f_45c160() {
    if (m1620->v23(0) >> 0 & 1) {
        mff0.sub_0459920(0);
        return;
    }
}
}

namespace at_45c1b0 {
struct C_45c1b0;
struct C_45c1b0_1;
struct C_45c1b0 {
    void sub_045c320(unsigned, unsigned);
    void f_45c1b0();
    char _0[0xffc];
    unsigned char mffc;
    char _ffd[0x623];
    C_45c1b0_1* m1620;
};
struct C_45c1b0_1 {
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
void C_45c1b0::f_45c1b0() {
    sub_045c320(4, 0);
    m1620->v21(0);
    mffc = 0;
}
}

namespace at_45c1f0 {
struct C_45c1f0_1;
struct C_45c1f0;
struct C_45c1f0_2;
struct C_45c1f0_1 {
    void sub_0459920(unsigned);
};
struct C_45c1f0 {
    void sub_045c320(unsigned, unsigned);
    void f_45c1f0();
    char _0[0xff0];
    C_45c1f0_1 mff0;
    char _ff1[0xb];
    unsigned char mffc;
    char _ffd[0x623];
    C_45c1f0_2* m1620;
};
struct C_45c1f0_2 {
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
void C_45c1f0::f_45c1f0() {
    if (m1620->v23(0) >> 0 & 1) {
        if (mffc != 0) {
            mff0.sub_0459920(5);
            return;
        }
        sub_045c320(6, 0);
        mffc = 1;
        return;
    }
}
}

namespace at_45c260 {
struct C_45c260 {
    void sub_045c320(unsigned, unsigned);
    void f_45c260();
    char _0[0x1440];
    unsigned long m1440;
};
void C_45c260::f_45c260() {
    m1440 = 0x4400003c70f0f1ul;
    sub_045c320(5, 0);
}
}

namespace at_45c280 {
struct C_45c280_1;
struct C_45c280;
struct C_45c280_1 {
    void sub_0459920(unsigned);
};
struct C_45c280 {
    void f_45c280();
    char _0[0xff0];
    C_45c280_1 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
};
void C_45c280::f_45c280() {
    if ((int)m1444 < (int)m1446) {
        return;
    }
    mff0.sub_0459920(6);
}
}

namespace at_45c2a0 {
struct C_45c2a0 {
    void sub_045c320(unsigned, unsigned);
    void sub_045c570();
    void f_45c2a0();
};
void C_45c2a0::f_45c2a0() {
    sub_045c320(7, 0);
    sub_045c570();
}
}

namespace at_45ca30 {
struct C_45ca30_0;
struct C_45ca30_1;
struct C_45ca30_0 {
    char _0[0x4b8];
    C_45ca30_1* m4b8;
    Owner* m4c0;
};
struct C_45ca30_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_45ca30(bool p0) {
    C_45ca30_0* x20_1 = (C_45ca30_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_45ca30_1* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        unsigned x8_4 = x21_2->m1b8c;
        x21_2->m1b8c = (p0 != 0 ? x8_4 | 32 : x8_4 & 0xffffffdf);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_45d380 {
struct C_45d380;
struct C_45d380_1;
struct C_45d380_2;
struct C_45d380 {
    unsigned f_45d380() noexcept;
    char _0[0x80];
    C_45d380_2* m80;
    char _88[0x1788];
    V4 m1810;
};
struct C_45d380_1 {
    V4 m0;
};
struct C_45d380_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_45d380_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_45d380_1 data_1cc6e10;
unsigned C_45d380::f_45d380() noexcept {
    C_45d380_1* x8_2;
    C_45d380_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m1810);
    return vGet(vDot(q0_2, q0_2), 0) < 0.5625f;
}
}

namespace at_45e5a0 {
struct C_45e5a0_4;
struct C_45e5a0;
struct C_45e5a0_1;
struct C_45e5a0_2;
struct C_45e5a0_3;
struct C_45e5a0_5;
struct C_45e5a0_6;
struct C_45e5a0_4 {
    void sub_045ee50(void*);
    void sub_045eed0(void*);
    void sub_045ef50(void*);
};
struct C_45e5a0 {
    void f_45e5a0(C_45e5a0_5* x1, C_45e5a0_6* x2);
    char _0[0x10];
    C_45e5a0_4 m10;
};
struct C_45e5a0_1 {
    void* m0;
    Owner* m8;
};
struct C_45e5a0_2 {
    void* m0;
    Owner* m8;
};
struct C_45e5a0_3 {
    void* m0;
    Owner* m8;
};
struct C_45e5a0_5 {
    void* m0;
    Owner* m8;
};
struct C_45e5a0_6 {
    void* m0;
    Owner* m8;
};
void C_45e5a0::f_45e5a0(C_45e5a0_5* x1, C_45e5a0_6* x2) {
    C_45e5a0_1 fr20;
    C_45e5a0_2 fr10;
    C_45e5a0_3 fr0;
    Owner* x21_1 = x1->m8;
    C_45e5a0_4* x19_1 = &m10;
    fr20.m0 = x1->m0;
    fr20.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
        x19_1->sub_045ee50(&fr20);
        x21_1->__release_shared();
    } else {
        x19_1->sub_045ee50(&fr20);
    }
    Owner* x21_2 = x2->m8;
    fr10.m0 = x2->m0;
    fr10.m8 = x21_2;
    if (!x21_2) {
        x19_1->sub_045eed0(&fr10);
    } else {
        x21_2->__add_shared();
        x19_1->sub_045eed0(&fr10);
        x21_2->__release_shared();
    }
    Owner* x20_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x20_2;
    if (!x20_2) {
        x19_1->sub_045ef50(&fr0);
    } else {
        x20_2->__add_shared();
        x19_1->sub_045ef50(&fr0);
        x20_2->__release_shared();
    }
}
}

namespace at_45e880 {
struct C_45e880;
struct C_45e880_1;
struct C_45e880 {
    void f_45e880(C_45e880_1* x1);
    char _0[0x20];
    void* m20;
    Owner* m28;
    char _30[0x20];
    unsigned m50;
};
struct C_45e880_1 {
    void* m0;
    Owner* m8;
};
void C_45e880::f_45e880(C_45e880_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x20_1 = m28;
    m20 = x9_1;
    m28 = x8_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m50 = 0;
}
}

namespace at_45e900 {
struct C_45e900;
struct C_45e900_1;
struct C_45e900_2;
struct C_45e900 {
    void f_45e900(C_45e900_2* x1);
    char _0[0x40];
    void* m40;
    C_45e900_1* m48;
};
struct C_45e900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_45e900_2 {
    void* m0;
    C_45e900_1* m8;
};
void C_45e900::f_45e900(C_45e900_2* x1) {
    void* x9_1 = x1->m0;
    C_45e900_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_45e900_1* x19_1 = m48;
    m40 = x9_1;
    m48 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_45ee50 {
struct C_45ee50;
struct C_45ee50_1;
struct C_45ee50 {
    void f_45ee50(C_45ee50_1* x1);
    char _0[0x38];
    void* m38;
    Owner* m40;
    unsigned m48;
};
struct C_45ee50_1 {
    void* m0;
    Owner* m8;
};
void C_45ee50::f_45ee50(C_45ee50_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x20_1 = m40;
    m38 = x9_1;
    m40 = x8_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m48 = 0;
}
}

namespace at_45eed0 {
struct C_45eed0;
struct C_45eed0_1;
struct C_45eed0_2;
struct C_45eed0 {
    void f_45eed0(C_45eed0_2* x1);
    char _0[0x50];
    void* m50;
    C_45eed0_1* m58;
};
struct C_45eed0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_45eed0_2 {
    void* m0;
    C_45eed0_1* m8;
};
void C_45eed0::f_45eed0(C_45eed0_2* x1) {
    void* x9_1 = x1->m0;
    C_45eed0_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_45eed0_1* x19_1 = m58;
    m50 = x9_1;
    m58 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_45ef50 {
struct C_45ef50;
struct C_45ef50_1;
struct C_45ef50_2;
struct C_45ef50 {
    void f_45ef50(C_45ef50_2* x1);
    char _0[0x60];
    void* m60;
    C_45ef50_1* m68;
};
struct C_45ef50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_45ef50_2 {
    void* m0;
    C_45ef50_1* m8;
};
void C_45ef50::f_45ef50(C_45ef50_2* x1) {
    void* x9_1 = x1->m0;
    C_45ef50_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_45ef50_1* x19_1 = m68;
    m60 = x9_1;
    m68 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_45f4d0 {
struct C_45f4d0_0;
struct C_45f4d0_1;
struct C_45f4d0_2;
struct C_45f4d0_0 {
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
    virtual bool v23();
};
struct C_45f4d0_1 {
    char _0[0x1458];
    C_45f4d0_0* m1458;
};
struct C_45f4d0_2 {
    C_45f4d0_1* m0;
    Owner* m8;
};
void sub_0455100(void*) noexcept;
bool sub_0456490(void*, void*);
bool f_45f4d0(C_45f4d0_2* x0, void* x1) {
    Owner* x0_1;
    C_45f4d0_0* x0_3;
    bool x0_4;
    bool x0_6;
    Owner* x19_1;
    bool x20_2;
    C_45f4d0_1* x21_2;
    auto cw_ = [&]() INLINE {
        sub_0455100(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
L45f568:;
        x20_2 = 0;
    } else {
        x0_3 = x21_2->m1458;
        cw.on = true;
        x0_4 = x0_3->v23();
        cw.on = false;
        if (!x0_4) {
            cw.on = true;
            x0_6 = sub_0456490(x21_2, x1);
            cw.on = false;
            x20_2 = x0_6;
        } else {
            goto L45f568;
        }
    }
    sub_0455100(x19_1);
    return x20_2;
}
}

}
// family 0x0450180 _ZN3per9at_4501808C_4501808f_450180Ev
// family 0x0450280 _ZN3per9at_4502808C_4502808f_450280Ev
// family 0x04503e0 _ZN3per9at_4503e08C_4503e08f_4503e0Ev
// family 0x0450690 _ZN3per9at_4506908C_4506908f_450690Ev
// family 0x0450760 _ZN3per9at_4507608C_4507608f_450760Ev
// family 0x0451760 _ZN3per9at_4517608C_4517608f_451760EPvPNS0_10C_451760_1E
// family 0x0457060 _ZN3per9at_4570608C_4570608f_457060Ev
// family 0x0458c70 _ZN3per9at_458c708C_458c708f_458c70Ev
// family 0x0459050 _ZN3per9at_4590508C_4590508f_459050Ev
// family 0x045bc20 _ZN3per9at_45bc208C_45bc208f_45bc20Ev
// family 0x045bdd0 _ZN3per9at_45bdd08C_45bdd08f_45bdd0Ev
// family 0x045bdf0 _ZN3per9at_45bdf08C_45bdf08f_45bdf0Ev
// family 0x045c110 _ZN3per9at_45c1108C_45c1108f_45c110Ev
// family 0x045c150 _ZN3per9at_45c1508C_45c1508f_45c150Ev
// family 0x045c160 _ZN3per9at_45c1608C_45c1608f_45c160Ev
// family 0x045c1b0 _ZN3per9at_45c1b08C_45c1b08f_45c1b0Ev
// family 0x045c1f0 _ZN3per9at_45c1f08C_45c1f08f_45c1f0Ev
// family 0x045c260 _ZN3per9at_45c2608C_45c2608f_45c260Ev
// family 0x045c280 _ZN3per9at_45c2808C_45c2808f_45c280Ev
// family 0x045c2a0 _ZN3per9at_45c2a08C_45c2a08f_45c2a0Ev
// family 0x045ca30 _ZN3per9at_45ca308f_45ca30Eb
// family 0x045d380 _ZN3per9at_45d3808C_45d3808f_45d380Ev
// family 0x045e5a0 _ZN3per9at_45e5a08C_45e5a08f_45e5a0EPNS0_10C_45e5a0_5EPNS0_10C_45e5a0_6E
// family 0x045e880 _ZN3per9at_45e8808C_45e8808f_45e880EPNS0_10C_45e880_1E
// family 0x045e900 _ZN3per9at_45e9008C_45e9008f_45e900EPNS0_10C_45e900_2E
// family 0x045ee50 _ZN3per9at_45ee508C_45ee508f_45ee50EPNS0_10C_45ee50_1E
// family 0x045eed0 _ZN3per9at_45eed08C_45eed08f_45eed0EPNS0_10C_45eed0_2E
// family 0x045ef50 _ZN3per9at_45ef508C_45ef508f_45ef50EPNS0_10C_45ef50_2E
// family 0x045f4d0 _ZN3per9at_45f4d08f_45f4d0EPNS0_10C_45f4d0_2EPv
