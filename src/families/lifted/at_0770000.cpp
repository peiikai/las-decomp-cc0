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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_773c80 {
struct C_773c80_14;
struct C_773c80_13;
struct C_773c80_12;
struct C_773c80_11;
struct C_773c80_10;
struct C_773c80_9;
struct C_773c80_8;
struct C_773c80;
struct C_773c80_1;
struct C_773c80_2;
struct C_773c80_3;
struct C_773c80_4;
struct C_773c80_5;
struct C_773c80_6;
struct C_773c80_7;
struct C_773c80_15;
struct C_773c80_14 {
};
struct C_773c80_13 {
};
struct C_773c80_12 {
};
struct C_773c80_11 {
};
struct C_773c80_10 {
};
struct C_773c80_9 {
};
struct C_773c80_8 {
};
struct C_773c80 {
    void sub_0772a80();
    void f_773c80();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_773c80_8 m1000;
    char _1001[0x1f];
    C_773c80_7* m1020;
    char _1028[0x318];
    void* m1340;
    char _1348[0x28];
    C_773c80_9 m1370;
    char _1371[0x1f];
    C_773c80_6* m1390;
    char _1398[0x18];
    void* m13b0;
    char _13b8[0x28];
    C_773c80_10 m13e0;
    char _13e1[0x1f];
    C_773c80_5* m1400;
    char _1408[0x18];
    void* m1420;
    char _1428[0x28];
    C_773c80_11 m1450;
    char _1451[0x1f];
    C_773c80_4* m1470;
    char _1478[0x38];
    void* m14b0;
    char _14b8[0x28];
    C_773c80_12 m14e0;
    char _14e1[0x1f];
    C_773c80_3* m1500;
    char _1508[0x18];
    void* m1520;
    char _1528[0x28];
    C_773c80_13 m1550;
    char _1551[0x1f];
    C_773c80_2* m1570;
    char _1578[0x28];
    void* m15a0;
    char _15a8[0x28];
    C_773c80_14 m15d0;
    char _15d1[0x1f];
    C_773c80_1* m15f0;
    char _15f8[0x20];
    Owner* m1618;
    char _1620[0x18];
    Owner* m1638;
    char _1640[0x8];
    C_773c80_15* m1648;
    char _1650[0x8];
    Owner* m1658;
    char _1660[0x8];
    Owner* m1668;
    char _1670[0x8];
    Owner* m1678;
    char _1680[0x8];
    Owner* m1688;
    char _1690[0x8];
    Owner* m1698;
    char _16a0[0x8];
    Owner* m16a8;
    char _16b0[0x8];
    Owner* m16b8;
    char _16c0[0x8];
    Owner* m16c8;
    char _16d0[0x8];
    Owner* m16d8;
};
struct C_773c80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_773c80_15 {
    void sub_0777510();
};
extern char data_1b52ef0;
extern char data_1b94ab0;
extern char data_1bb63c8;
void C_773c80::f_773c80() {
    Owner* x20_1 = m16d8;
    m0 = &data_1bb63c8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m16c8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m16b8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m16a8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1698;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1688;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1678;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1668;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1658;
    if (x20_9) {
        x20_9->__release_shared();
    }
    m1648->sub_0777510();
    Owner* x20_10 = m1638;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x0_2 = m1618;
    if (x0_2) {
        x0_2->__release_weak();
    }
    C_773c80_1* x0_3 = m15f0;
    m15a0 = &data_1b94ab0;
    if ((void*)&m15d0 == (void*)x0_3) {
        x0_3->v4();
    } else {
        if (x0_3) {
            x0_3->v5();
        }
    }
    C_773c80_2* x0_4 = m1570;
    m1520 = &data_1b94ab0;
    if ((void*)&m1550 == (void*)x0_4) {
        x0_4->v4();
    } else {
        if (x0_4) {
            x0_4->v5();
        }
    }
    C_773c80_3* x0_5 = m1500;
    m14b0 = &data_1b94ab0;
    if ((void*)&m14e0 == (void*)x0_5) {
        x0_5->v4();
    } else {
        if (x0_5) {
            x0_5->v5();
        }
    }
    C_773c80_4* x0_6 = m1470;
    m1420 = &data_1b94ab0;
    if ((void*)&m1450 == (void*)x0_6) {
        x0_6->v4();
    } else {
        if (x0_6) {
            x0_6->v5();
        }
    }
    C_773c80_5* x0_7 = m1400;
    m13b0 = &data_1b94ab0;
    if ((void*)&m13e0 == (void*)x0_7) {
        x0_7->v4();
    } else {
        if (x0_7) {
            x0_7->v5();
        }
    }
    C_773c80_6* x0_8 = m1390;
    m1340 = &data_1b94ab0;
    if ((void*)&m1370 == (void*)x0_8) {
        x0_8->v4();
    } else {
        if (x0_8) {
            x0_8->v5();
        }
    }
    C_773c80_7* x0_9p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_9p) {
        if (x0_9p) {
            x0_9p->v5();
        }
    } else {
        x0_9p->v4();
    }
    sub_0772a80();
}
}

namespace at_775450 {
struct C_775450;
struct C_775450_1;
struct C_775450 {
    void sub_001de40();
    void f_775450();
    char _0[0x1630];
    void* m1630;
    Owner* m1638;
    void* m1640;
    C_775450_1* m1648;
    void* m1650;
    Owner* m1658;
    void* m1660;
    Owner* m1668;
    void* m1670;
    Owner* m1678;
    void* m1680;
    Owner* m1688;
    char _1690[0x20];
    void* m16b0;
    Owner* m16b8;
    void* m16c0;
    Owner* m16c8;
    void* m16d0;
    Owner* m16d8;
};
struct C_775450_1 {
    void sub_0777510();
};
void sub_0777510(void*);
LOCAL void C_775450::f_775450() {
    Owner* x20_1 = m16d8;
    m16d0 = nullptr;
    m16d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m16c8;
    m16c0 = nullptr;
    m16c8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m16b8;
    m16b0 = nullptr;
    m16b8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1688;
    m1680 = nullptr;
    m1688 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1668;
    m1660 = nullptr;
    m1668 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1658;
    m1650 = nullptr;
    m1658 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    C_775450_1* x0_1 = m1648;
    m1640 = nullptr;
    m1648 = nullptr;
    x0_1->sub_0777510();
    sub_0777510(nullptr);
    Owner* x20_7 = m1638;
    m1630 = nullptr;
    m1638 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1678;
    m1670 = nullptr;
    m1678 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    sub_001de40();
}
}

namespace at_776520 {
struct C_776520_1;
struct C_776520;
struct C_776520_2;
struct C_776520_3;
struct C_776520_4;
struct C_776520_1 {
    float m0;
};
struct C_776520 {
    V4 f_776520(C_776520_4* x1, float s0) noexcept;
    char _0[0x80];
    C_776520_3* m80;
    char _88[0x1318];
    float m13a0;
    char _13a4[0x6c];
    C_776520_1 m1410;
    char _1414[0x6c];
    float m1480;
    char _1484[0x17c];
    float m1600;
};
struct C_776520_2 {
    V4 m0;
};
struct C_776520_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_776520_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_776520_4 {
    V4 m0;
};
void sub_0fb63e0();
extern C_776520_2 data_1cc6e10;
V4 C_776520::f_776520(C_776520_4* x1, float s0) noexcept {
    V4 q1_17;
    C_776520_1* x21_1;
    C_776520_2* x8_17;
    C_776520_2* x8_19;
    V4 q0_1 = vOne(m1600);
    if (vGet(q0_1, 0) > 0.0f) {
        V4 q7_1 = *(V4*)&nn::util::Vector3f::ConstantUnitZ;
        x21_1 = &m1410;
        q1_17 = vMul(vRotate(q7_1, x1->m0), vDup(q0_1, 0));
    } else {
        C_776520_3* x20_1 = m80;
        V4 q1_14 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m13a0);
        x21_1 = &m1410;
        V4 q1_16 = vSet(vSet(q1_14, 1, x21_1->m0), 2, m1480);
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
                q1_16 = q1_16;
            }
            x8_17 = &x20_1->mb0;
        } else {
            x8_17 = &data_1cc6e10;
        }
        q1_17 = vSub(q1_16, x8_17->m0);
    }
    float s9_1 = x21_1->m0;
    C_776520_3* x19_3 = m80;
    if (x19_3) {
        if (x19_3->me0 != 0) {
            ((V4 (*)(unsigned long))sub_0fb63e0)((unsigned long)x19_3);
            q1_17 = q1_17;
        }
        x8_19 = &x19_3->mb0;
    } else {
        x8_19 = &data_1cc6e10;
    }
    return vMix(vMul(q1_17, vAllU(1058642330)), vOne((s9_1 - *(float*)((char*)x8_19 + 4)) * s0), 0, 4, 2, 3);
}
}

namespace at_777ad0 {
struct C_777ad0;
struct C_777ad0_1;
struct C_777ad0_2;
struct C_777ad0_3;
struct C_777ad0_4;
struct C_777ad0 {
    void f_777ad0(unsigned p1);
    C_777ad0_1* m0;
    Owner* m8;
};
struct C_777ad0_1 {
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
    virtual unsigned v13(void*);
};
struct C_777ad0_2 {
    void sub_0829e50(void*, unsigned);
    C_777ad0_1* m0;
    Owner* m8;
};
struct C_777ad0_3 {
    unsigned char m0;
};
struct C_777ad0_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16f8558;
extern char data_1b511c8;
extern C_777ad0_3 data_1cab3b0;
extern C_777ad0_4 data_1cab3b8;
void C_777ad0::f_777ad0(unsigned p1) {
    Owner* x19_2;
    C_777ad0_1* x21_1;
    C_777ad0_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
L777b00:;
    if (!x21_1) {
        goto L777b74;
    }
L777b04:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto L777b74;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto L777b7c;
    }
n4:;
    x19_2->__add_shared();
    goto L777b7c;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto L777b04;
    }
L777b74:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
L777b7c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_16f8558, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto L777bc0;
    }
L777bac:;
    return;
L777bc0:;
    x19_2->__release_shared();
    goto L777bac;
}
}

namespace at_778200 {
struct C_778200_0;
struct C_778200_1;
struct C_778200_2;
struct C_778200_8;
struct C_778200_3;
struct C_778200_9;
struct C_778200_10;
struct C_778200_4;
struct C_778200_5;
struct C_778200_6;
struct C_778200_7;
struct C_778200_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_778200_3* m0;
    C_778200_4* m8;
    char _10[0x10];
    C_778200_6* m20;
    char _28[0x8];
};
struct C_778200_1 {
    void* m0;
    unsigned long m8;
};
struct C_778200_2 {
    C_778200_3* m0;
    C_778200_4* m8;
    char _10[0x10];
    C_778200_5* m20;
    char _28[0x8];
};
struct C_778200_8 {
};
struct C_778200_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_778200_8 m80;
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
    char _da[0x4];
    unsigned char mde;
};
struct C_778200_9 {
    void sub_0779fc0(unsigned long);
};
struct C_778200_10 {
};
struct C_778200_4 {
    char _0[0x7d0];
    C_778200_9 m7d0;
    char _7d1[0xe5f];
    C_778200_3* m1630;
    C_778200_4* m1638;
    char _1640[0x40];
    C_778200_10 m1680;
    char _1681[0x3f];
    void* m16c0;
    Owner* m16c8;
};
struct C_778200_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_778200_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_778200_7 {
    C_778200_3* m0;
    C_778200_4* m8;
};
void sub_0779fc0(void*, void*);
void sub_077a0a0(void*, void*, void*);
extern C_778200_3 data_16d206f;
extern char data_16e341d;
extern char data_16f86ac;
extern C_778200_3 data_1bb6868;
void f_778200(C_778200_4* x0, C_778200_7* x1) {
    C_778200_0 fr40;
    C_778200_1 fr30;
    C_778200_2 fr0;
    fr30.m0 = &data_16e341d;
    fr30.m8 = 22;
    fr40.sub_0169080(x0, &fr30, &data_16f86ac);
    C_778200_3* x8_2 = fr40.m0;
    C_778200_4* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_778200_4* x21_1 = x0->m1638;
    x0->m1630 = x8_2;
    x0->m1638 = x9_3;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    C_778200_4* x21_2 = fr40.m8;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
    C_778200_3* x8_3 = x0->m1630;
    x8_3->md1 = 2;
    x8_3->mca = x8_3->mca & 0xfffffff7;
    C_778200_3* x8_4 = x0->m1630;
    x8_4->md6 = 3;
    x8_4->mca = x8_4->mca & 0xfffffeff;
    C_778200_3* x8_5 = x0->m1630;
    x8_5->md4 = 4;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_778200_3* x8_6 = x0->m1630;
    x8_6->md9 = 5;
    x8_6->mca = x8_6->mca & 0xfffff7ff;
    C_778200_3* x8_7 = x0->m1630;
    x8_7->md5 = 6;
    x8_7->mca = x8_7->mca & 0xffffff7f;
    C_778200_3* x8_8 = x0->m1630;
    x8_8->md0 = 7;
    x8_8->mca = x8_8->mca & 0xfffffffb;
    C_778200_3* x8_9 = x0->m1630;
    x8_9->md7 = 8;
    x8_9->mca = x8_9->mca & 0xfffffdff;
    C_778200_3* x8_10 = x0->m1630;
    x8_10->md2 = 9;
    x8_10->mca = x8_10->mca & 0xffffffef;
    C_778200_3* x8_11 = x0->m1630;
    x8_11->md3 = 10;
    x8_11->mca = x8_11->mca & 0xffffffdf;
    C_778200_3* x8_12 = x0->m1630;
    x8_12->mcf = 11;
    x8_12->mca = x8_12->mca & 0xfffffffd;
    C_778200_3* x8_13 = x0->m1630;
    x8_13->md8 = 12;
    x8_13->mca = x8_13->mca & 0xfffffbff;
    C_778200_4* x20_2 = x1->m8;
    fr40.m0 = x1->m0;
    fr40.m8 = x20_2;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
        sub_0779fc0(&x0->m7d0, &fr40);
        ((Owner*)x20_2)->__release_weak();
    } else {
        sub_0779fc0(&x0->m7d0, &fr40);
    }
    C_778200_3* x8_16 = x0->m1630;
    fr0.m0 = &data_1bb6868;
    fr0.m8 = x0;
    fr0.m20 = (C_778200_5*)&fr0;
    fr40.m0 = &data_1bb6868;
    fr40.m8 = x0;
    fr40.m20 = (C_778200_6*)&fr40;
    fr40.sub_0169730(&x8_16->m80);
    C_778200_6* x0_5p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    C_778200_5* x0_6p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
    C_778200_3* x8_22 = x0->m1630;
    void* x10_3 = x0->m16c0;
    Owner* x9_41 = x0->m16c8;
    if (x9_41) {
        x9_41->__add_shared();
    }
    Owner* x20_4 = x8_22->m60;
    x8_22->m58 = x10_3;
    x8_22->m60 = x9_41;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr40.m0 = &data_16d206f;
    fr40.m8 = (C_778200_4*)9;
    sub_077a0a0(x0, &fr40, &x0->m1680);
    C_778200_3* x8_26 = x0->m1630;
    x8_26->mca = x8_26->mca | 2;
    x0->m1630->mde = 0;
}
}

namespace at_779a80 {
struct C_779a80_3;
struct C_779a80;
struct C_779a80_2;
struct C_779a80_1;
struct C_779a80_3 {
    V4 sub_0769be0(float) noexcept;
};
struct C_779a80 {
    V4 f_779a80() noexcept;
    char _0[0x80];
    C_779a80_1* m80;
    char _88[0x1340];
    float m13c8;
    char _13cc[0x1d4];
    C_779a80_3 m15a0;
};
struct C_779a80_2 {
    char _0[0x10];
    V4 m10;
};
struct C_779a80_1 {
    V4 sub_0777120() noexcept;
    void sub_0fb63e0();
    char _0[0xb0];
    C_779a80_2 mb0;
    char _d0[0x10];
    unsigned char me0;
};
extern C_779a80_2 data_1cc6e10;
V4 C_779a80::f_779a80() noexcept {
    V4 q1_6;
    V4 sp10q;
    C_779a80_1* x0_1;
    C_779a80_1* x20_1;
    C_779a80_2* x8_2;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_1 = m80;
        x8_2 = &x20_1->mb0;
    } else {
        x0_1 = nullptr;
        x8_2 = &data_1cc6e10;
    }
    sp10q = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    q1_6 = x0_1->sub_0777120();
    return vAdd(q1_6, vMul(vMul(sp10q, vFour(m15a0.sub_0769be0(m13c8), 0)), vAllU(1058642330)));
}
}

namespace at_77be00 {
struct C_77be00;
struct C_77be00_1;
struct C_77be00_4;
struct C_77be00_2;
struct C_77be00_5;
struct C_77be00_3;
struct C_77be00 {
    void sub_077be90(void*);
    void f_77be00(void* x1, void* x2, C_77be00_2* x3);
};
struct C_77be00_1 {
    C_77be00_3* m0;
    char _8[0x140];
    void* m148;
};
struct C_77be00_4 {
};
struct C_77be00_2 {
    char _0[0x10];
    C_77be00_4 m10;
};
struct C_77be00_5 {
};
struct C_77be00_3 {
    char _0[0x100];
    C_77be00_5 m100;
};
void sub_0225c20(unsigned, void*, void*, void*);
extern C_77be00_3 data_1bb68f8;
void C_77be00::f_77be00(void* x1, void* x2, C_77be00_2* x3) {
    C_77be00_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_77be00_1*)::operator new(496);
    cw.on = true;
    sub_0225c20((unsigned)(unsigned long)x0_2, x1, x2, &x3->m10);
    cw.on = false;
    x0_2->m0 = &data_1bb68f8;
    x0_2->m148 = &data_1bb68f8.m100;
    sub_077be90(x0_2);
}
}

}
// family 0x0773c80 _ZN3per9at_773c808C_773c808f_773c80Ev
// family 0x0775450 _ZN3per9at_7754508C_7754508f_775450Ev
// family 0x0776520 _ZN3per9at_7765208C_7765208f_776520EPNS0_10C_776520_4Ef
// family 0x0777ad0 _ZN3per9at_777ad08C_777ad08f_777ad0Ej
// family 0x0778200 _ZN3per9at_7782008f_778200EPNS0_10C_778200_4EPNS0_10C_778200_7E
// family 0x0779a80 _ZN3per9at_779a808C_779a808f_779a80Ev
// family 0x077be00 _ZN3per9at_77be008C_77be008f_77be00EPvS2_PNS0_10C_77be00_2E
