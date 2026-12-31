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
namespace at_6d1690 {
struct C_6d1690_10;
struct C_6d1690_8;
struct C_6d1690_7;
struct C_6d1690_4;
struct C_6d1690_6;
struct C_6d1690_3;
struct C_6d1690;
struct C_6d1690_1;
struct C_6d1690_2;
struct C_6d1690_5;
struct C_6d1690_9;
struct C_6d1690_10 {
    void sub_06cf3a0();
};
struct C_6d1690_8 {
    void sub_06e21a0();
};
struct C_6d1690_7 {
    void sub_027a450();
};
struct C_6d1690_4 {
    void sub_0188c60();
};
struct C_6d1690_6 {
};
struct C_6d1690_3 {
};
struct C_6d1690 {
    void sub_06e2220();
    void f_6d1690();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_6d1690_3 m1000;
    char _1001[0x1f];
    C_6d1690_2* m1020;
    char _1028[0x1e8];
    C_6d1690_4 m1210;
    char _1211[0xb7];
    Owner* m12c8;
    char _12d0[0x8];
    Owner* m12d8;
    char _12e0[0x8];
    C_6d1690_5* m12e8;
    char _12f0[0x8];
    Owner* m12f8;
    char _1300[0x8];
    Owner* m1308;
    char _1310[0x8];
    Owner* m1318;
    char _1320[0x8];
    Owner* m1328;
    char _1330[0x8];
    Owner* m1338;
    char _1340[0x8];
    Owner* m1348;
    char _1350[0x8];
    Owner* m1358;
    char _1360[0x80];
    void* m13e0;
    char _13e8[0x8];
    C_6d1690_6 m13f0;
    char _13f1[0x1f];
    C_6d1690_1* m1410;
    char _1418[0x138];
    C_6d1690_7 m1550;
    char _1551[0x57];
    Owner* m15a8;
    char _15b0[0x68];
    void* m1618;
    void* m1620;
    char _1628[0x8];
    C_6d1690_8 m1630;
    char _1631[0x1f];
    C_6d1690_9* m1650;
    C_6d1690_10 m1658;
};
struct C_6d1690_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_6d1690_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_6d1690_5 {
    void sub_06d7ad0();
};
struct C_6d1690_9 {
    void sub_06cf930();
};
extern char data_1b52ef0;
extern char data_1badc60;
void C_6d1690::f_6d1690() {
    m0 = &data_1badc60;
    m1658.sub_06cf3a0();
    m1650->sub_06cf930();
    m1630.sub_06e21a0();
    void* x0_4 = m1618;
    if (x0_4) {
        m1620 = x0_4;
        ::operator delete(x0_4);
    }
    Owner* x20_1 = m15a8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1550.sub_027a450();
    C_6d1690_1* x0_6 = m1410;
    m13e0 = &data_1b52ef0;
    if ((void*)&m13f0 != (void*)x0_6) {
        if (x0_6) {
            x0_6->v5();
        }
    } else {
        x0_6->v4();
    }
    Owner* x20_2 = m1358;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1348;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1338;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1328;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1318;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1308;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m12f8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    m12e8->sub_06d7ad0();
    Owner* x20_9 = m12d8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m12c8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    m1210.sub_0188c60();
    C_6d1690_2* x0_9p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_9p) {
        if (x0_9p) {
            x0_9p->v5();
        }
    } else {
        x0_9p->v4();
    }
    sub_06e2220();
}
}

namespace at_6d3ef0 {
struct C_6d3ef0;
struct C_6d3ef0_1;
struct C_6d3ef0_2;
struct C_6d3ef0_3;
struct C_6d3ef0 {
    void sub_001de40();
    void f_6d3ef0();
    char _0[0x1618];
    void* m1618;
    void* m1620;
    char _1628[0x8];
    C_6d3ef0_3* m1630;
    C_6d3ef0_3* m1638;
    char _1640[0x8];
    C_6d3ef0_1* m1648;
    C_6d3ef0_2* m1650;
};
struct C_6d3ef0_1 {
    void sub_06d6aa0();
};
struct C_6d3ef0_2 {
    void sub_06cf930();
};
struct C_6d3ef0_3 {
    char _0[0x8];
    Owner* m8;
};
void sub_06cf930(void*);
LOCAL void C_6d3ef0::f_6d3ef0() {
    C_6d3ef0_1* x0_1 = m1648;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_06d6aa0(); }();
    }
    m1648 = nullptr;
    C_6d3ef0_2* x0_2 = m1650;
    m1650 = nullptr;
    x0_2->sub_06cf930();
    sub_06cf930(nullptr);
    m1620 = m1618;
    C_6d3ef0_3* x20_1 = m1630;
    C_6d3ef0_3* x8_2 = m1638;
    while (x8_2 != x20_1) {
        x8_2 = x8_2 - 1;
        Owner* x0_4 = x8_2->m8;
        if (x0_4) {
            x0_4->__release_weak();
        }
    }
    m1638 = x20_1;
    sub_001de40();
}
}

namespace at_6d71a0 {
struct C_6d71a0 {
    void sub_06e2010(unsigned, float);
    void f_6d71a0();
    char _0[0x1380];
    Wide m1380;
};
void C_6d71a0::f_6d71a0() {
    put16(m1380, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06e2010(0, 0.0f);
}
}

namespace at_6d71d0 {
struct C_6d71d0 {
    void sub_06e2010(unsigned, float);
    void f_6d71d0(unsigned p1);
    char _0[0x1380];
    Wide m1380;
    char _1390[0x320];
    float m16b0;
    unsigned char m16b4;
};
void C_6d71d0::f_6d71d0(unsigned p1) {
    put16(m1380, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06e2010(0, 0.10000000149011612f);
    if ((p1 & 254) == 2) {
        m16b0 = 0.083333f;
        m16b4 = 1;
    }
}
}

namespace at_6d7240 {
struct C_6d7240_1;
struct C_6d7240;
struct C_6d7240_1 {
    void sub_06d4f40(unsigned);
};
struct C_6d7240 {
    void f_6d7240();
    char _0[0xff0];
    C_6d7240_1 mff0;
    char _ff1[0x6bf];
    float m16b0;
};
void C_6d7240::f_6d7240() {
    if (!(m16b0 <= 0.0f)) {
        return;
    }
    mff0.sub_06d4f40(4);
}
}

namespace at_6d7260 {
struct C_6d7260;
struct C_6d7260_1;
struct C_6d7260 {
    void sub_06e2010(unsigned, float);
    void f_6d7260();
    char _0[0x260];
    V4 m260;
    char _270[0x1120];
    unsigned char m1390;
    char _1391[0xf];
    V4 m13a0;
    void* m13b0;
    void* m13b8;
    unsigned m13c0;
    char _13c4[0x1ec];
    unsigned char m15b0;
    char _15b1[0x33];
    unsigned short m15e4;
    char _15e6[0x2];
    unsigned m15e8;
    char _15ec[0x8];
    unsigned char m15f4;
    char _15f5[0x3];
    unsigned m15f8;
    char _15fc[0x10];
    unsigned char m160c;
};
struct C_6d7260_1 {
    void sub_06e1f00(unsigned);
    unsigned char m0;
    char _1[0x3];
    float m4;
    char _8[0x8];
    void* m10;
    void* m18;
    unsigned m20;
    float m24;
    char _28[0x8];
};
void C_6d7260::f_6d7260() {
    C_6d7260_1 fr0;
    unsigned x8_8 = randomNext() % 3;
    unsigned x9_7 = m1390;
    unsigned x20_1 = (x9_7 == 4 ? x8_8 : (x8_8 != x9_7 ? x8_8 : (x8_8 > 1 ? 0 : x8_8 + 1)));
    fr0.sub_06e1f00(x20_1);
    m1390 = x20_1;
    float s0_1 = fr0.m4;
    sub_06e2010(fr0.m0, s0_1);
    m13b8 = fr0.m18;
    m13b0 = fr0.m10;
    m13c0 = fr0.m20;
    V4 q0_2 = *(V4*)((char*)this + 5040);
    V4 q1_1 = vOne(fr0.m24);
    m15e4 = 0;
    m13a0 = vAdd(m260, vMul(q0_2, vDup(q1_1, 0)));
    m160c = 0;
    m15e8 = 0;
    m15b0 = 5;
    m15f4 = 0;
    m15f8 = 0;
}
}

namespace at_6d7520 {
struct C_6d7520_1;
struct C_6d7520;
struct C_6d7520_1 {
    void sub_06d4f40(unsigned);
};
struct C_6d7520 {
    unsigned sub_06e1e20();
    void f_6d7520();
    char _0[0xff0];
    C_6d7520_1 mff0;
};
void C_6d7520::f_6d7520() {
    if (sub_06e1e20() >> 0 & 1) {
        mff0.sub_06d4f40(1);
        return;
    }
}
}

namespace at_6d7780 {
struct C_6d7780;
struct C_6d7780_1;
struct C_6d7780 {
    void f_6d7780();
    char _0[0x1300];
    C_6d7780_1* m1300;
};
struct C_6d7780_1 {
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
void C_6d7780::f_6d7780() {
    m1300->v21(0);
}
}

namespace at_6d9c70 {
struct C_6d9c70;
struct C_6d9c70_1;
struct C_6d9c70_2;
struct C_6d9c70_3;
struct C_6d9c70 {
    void sub_06d9d20();
    void f_6d9c70();
    char _0[0x12f0];
    C_6d9c70_1* m12f0;
    char _12f8[0x8];
    C_6d9c70_2* m1300;
    char _1308[0x8];
    C_6d9c70_3* m1310;
    char _1318[0x68];
    Wide m1380;
    char _1390[0x20];
    void* m13b0;
    void* m13b8;
    unsigned m13c0;
    char _13c4[0x1ec];
    unsigned char m15b0;
    char _15b1[0x33];
    unsigned short m15e4;
    char _15e6[0x2];
    unsigned m15e8;
    char _15ec[0x8];
    unsigned char m15f4;
    char _15f5[0x3];
    unsigned m15f8;
    char _15fc[0x10];
    unsigned char m160c;
};
struct C_6d9c70_1 {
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
struct C_6d9c70_2 {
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
struct C_6d9c70_3 {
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
void C_6d9c70::f_6d9c70() {
    C_6d9c70_1* x0_1 = m12f0;
    x0_1->v21(0);
    C_6d9c70_2* x0_2 = m1300;
    x0_2->v21(0);
    C_6d9c70_3* x0_3 = m1310;
    x0_3->v21(0);
    m13b8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m13b0 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m1380, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m13c0 = 0;
    m15e4 = 0;
    m160c = 0;
    m15e8 = 0;
    m15b0 = 5;
    m15f4 = 0;
    m15f8 = 0;
    sub_06d9d20();
}
}

namespace at_6d9d20 {
struct C_6d9d20;
struct C_6d9d20_1;
struct C_6d9d20_2;
struct C_6d9d20_3;
struct C_6d9d20_4;
struct C_6d9d20_5;
struct C_6d9d20 {
    void f_6d9d20();
    char _0[0x1630];
    C_6d9d20_4* m1630;
    C_6d9d20_4* m1638;
};
struct C_6d9d20_1 {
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
struct C_6d9d20_2 {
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
struct C_6d9d20_3 {
    void sub_06d68b0();
};
struct C_6d9d20_4 {
    C_6d9d20_5* m0;
    Owner* m8;
};
struct C_6d9d20_5 {
    char _0[0x410];
    C_6d9d20_1* m410;
    char _418[0x8];
    C_6d9d20_2* m420;
};
void C_6d9d20::f_6d9d20() {
    Owner* x0_1;
    C_6d9d20_1* x0_3;
    C_6d9d20_2* x0_4;
    C_6d9d20_3* x20_1;
    C_6d9d20_4* x21_1;
    C_6d9d20_5* x22_1;
    x21_1 = m1630;
    if (x21_1 == m1638) {
        goto L6d9dec;
    }
L6d9d48:;
    x0_1 = x21_1->m8;
    if (!x0_1) {
        goto lock1z;
    }
n2:;
    x20_1 = (C_6d9d20_3*)x0_1->lock();
    goto lock1y;
lock1z:;
    x20_1 = nullptr;
lock1y:;
    if (!x20_1) {
        goto lock1o;
    }
lock1g:;
    x22_1 = x21_1->m0;
    goto n3;
lock1o:;
    x22_1 = nullptr;
n3:;
    if (!isAlive(Copy((const void*)x22_1, (Owner*)x20_1))) {
        goto L6d9dc8;
    }
L6d9da0:;
    x0_3 = x22_1->m410;
    x0_3->v21(0);
    x0_4 = x22_1->m420;
    x0_4->v21(0);
L6d9dc8:;
    x20_1->sub_06d68b0();
    x21_1 = x21_1 + 1;
    if (x21_1 != m1638) {
        goto L6d9d48;
    }
    goto L6d9dec;
    x20_1 = nullptr;
    goto L6d9dc8;
L6d9dec:;
}
}

}
// family 0x06d1690 _ZN3per9at_6d16908C_6d16908f_6d1690Ev
// family 0x06d3ef0 _ZN3per9at_6d3ef08C_6d3ef08f_6d3ef0Ev
// family 0x06d71a0 _ZN3per9at_6d71a08C_6d71a08f_6d71a0Ev
// family 0x06d71d0 _ZN3per9at_6d71d08C_6d71d08f_6d71d0Ej
// family 0x06d7240 _ZN3per9at_6d72408C_6d72408f_6d7240Ev
// family 0x06d7260 _ZN3per9at_6d72608C_6d72608f_6d7260Ev
// family 0x06d7520 _ZN3per9at_6d75208C_6d75208f_6d7520Ev
// family 0x06d7780 _ZN3per9at_6d77808C_6d77808f_6d7780Ev
// family 0x06d9c70 _ZN3per9at_6d9c708C_6d9c708f_6d9c70Ev
// family 0x06d9d20 _ZN3per9at_6d9d208C_6d9d208f_6d9d20Ev
