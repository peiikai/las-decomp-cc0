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
#include "actor/angle_calls.h"
#include "actor/copies.h"
#include "actor/steps.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantOne; static char ConstantUnitY; static char ConstantZero; };
}}

namespace per {
namespace at_640ac0 {
struct C_640ac0_0;
struct C_640ac0_1;
struct C_640ac0_0 {
    void* m0;
    Owner* m8;
};
struct C_640ac0_1 {
    void* m0;
    char _8[0x40];
    void* m48;
};
void sub_0636d60(void*);
void sub_0640ba0(void*, void*, void*, unsigned);
LOCAL void f_640ac0(C_640ac0_0* x0, C_640ac0_1* x1, unsigned p2) {
    Owner* x19_1;
    void* x22_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        sub_0640ba0(x22_2, x1->m0, x1->m48, p2 & 1);
    }
    sub_0636d60(x19_1);
}
}

namespace at_644f80 {
struct C_644f80_5;
struct C_644f80_4;
struct C_644f80_6;
struct C_644f80;
struct C_644f80_1;
struct C_644f80_2;
struct C_644f80_3;
struct C_644f80_5 {
    void sub_0645990(unsigned);
};
struct C_644f80_4 {
};
struct C_644f80_6 {
};
struct C_644f80 {
    void f_644f80();
    char _0[0x80];
    C_644f80_2* m80;
    C_644f80_3* m88;
    char _90[0x1d0];
    C_644f80_4 m260;
    char _261[0xd8f];
    C_644f80_5 mff0;
    char _ff1[0x59f];
    C_644f80_1* m1590;
    char _1598[0x59];
    unsigned char m15f1;
    char _15f2[0xe];
    C_644f80_6 m1600;
};
struct C_644f80_1 {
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
struct C_644f80_2 {
    void sub_0fb68e0(void*);
    void sub_0fb6e00(void*);
};
struct C_644f80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_644f80::f_644f80() {
    C_644f80_1* x0_1;
    C_644f80_2* x0_2;
    C_644f80_2* x0_4;
    C_644f80_3* x20_1;
    C_644f80_2* x21_1;
    x0_1 = m1590;
    x0_1->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L644fd4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L64501c;
    }
L644fd4:;
    if (!x21_1) {
        goto L644fe8;
    }
L644fd8:;
    x0_2 = m80;
    if (!x0_2) {
        goto L644fe8;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
L644fe8:;
    mff0.sub_0645990(4);
    m15f1 = 0;
    x0_4 = m80;
    if (!x0_4) {
        goto L64503c;
    }
n5:;
    x0_4->sub_0fb6e00(&m1600);
    return;
L64501c:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L644fd8;
    }
    goto L644fe8;
L64503c:;
}
}

namespace at_645f10 {
struct C_645f10_4;
struct C_645f10_5;
struct C_645f10;
struct C_645f10_1;
struct C_645f10_2;
struct C_645f10_3;
struct C_645f10_4 {
    void sub_0645990(unsigned);
    void sub_0646020();
};
struct C_645f10_5 {
};
struct C_645f10 {
    void f_645f10();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_645f10_4 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x592];
    C_645f10_1* m1590;
    char _1598[0x18];
    void* m15b0;
    char _15b8[0x28];
    C_645f10_5 m15e0;
};
struct C_645f10_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_645f10_2 {
    char _0[0x8];
};
struct C_645f10_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_645f10_3 data_1cc6e88;
void C_645f10::f_645f10() {
    C_645f10_2 frh;
    C_645f10_1* x0_1 = m1590;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0645990(x0_2);
        }
    }
    mff0.sub_0646020();
    if (!(m40 >> 31 & 1)) {
        void* x0_5 = m15b0;
        void* x1_3 = &m15e0;
        float s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&frh, x0_5, (unsigned long)x1_3, 0.0f, s1_1);
    }
}
}

namespace at_646f50 {
struct C_646f50_3;
struct C_646f50;
struct C_646f50_1;
struct C_646f50_2;
struct C_646f50_3 {
};
struct C_646f50 {
    void f_646f50();
    char _0[0x1400];
    C_646f50_3 m1400;
    char _1401[0x13f];
    void* m1540;
    Owner* m1548;
};
struct C_646f50_1 {
    void sub_01769b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_646f50_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c81f8;
void C_646f50::f_646f50() {
    C_646f50_1 fr10;
    C_646f50_2 fr0;
    fr0.m0 = &data_16c81f8;
    fr0.m8 = 17;
    fr10.sub_01769b0(this, &fr0, &m1400);
    void* x8_4 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m1548;
    m1540 = x8_4;
    m1548 = x9_2;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_648c90 {
struct C_648c90_0;
struct C_648c90_1;
struct C_648c90_2;
struct C_648c90_8;
struct C_648c90_3;
struct C_648c90_12;
struct C_648c90_9;
struct C_648c90_10;
struct C_648c90_11;
struct C_648c90_4;
struct C_648c90_5;
struct C_648c90_6;
struct C_648c90_7;
struct C_648c90_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_648c90_3* m0;
    C_648c90_4* m8;
    char _10[0x10];
    C_648c90_6* m20;
    char _28[0x8];
};
struct C_648c90_1 {
    void* m0;
    unsigned long m8;
};
struct C_648c90_2 {
    C_648c90_3* m0;
    C_648c90_4* m8;
    char _10[0x10];
    C_648c90_5* m20;
    char _28[0x8];
};
struct C_648c90_8 {
};
struct C_648c90_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_648c90_8 m80;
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
struct C_648c90_12 {
};
struct C_648c90_9 {
};
struct C_648c90_10 {
};
struct C_648c90_11 {
};
struct C_648c90_4 {
    char _0[0x560];
    C_648c90_9 m560;
    char _561[0x2df];
    C_648c90_10 m840;
    char _841[0x76f];
    C_648c90_11 mfb0;
    char _fb1[0x46f];
    C_648c90_12 m1420;
    char _1421[0x14f];
    void* m1570;
    Owner* m1578;
    char _1580[0x10];
    C_648c90_3* m1590;
    C_648c90_4* m1598;
};
struct C_648c90_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_648c90_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_648c90_7 {
    C_648c90_3* m0;
    C_648c90_4* m8;
};
void sub_0649a70(void*, void*, void*);
void sub_064a8a0(void*, void*);
extern C_648c90_3 data_16c7b4d;
extern char data_16e341d;
extern char data_16f5af8;
extern C_648c90_3 data_1ba6088;
void f_648c90(C_648c90_4* x0, C_648c90_7* x1) {
    C_648c90_0 fr40;
    C_648c90_1 fr30;
    C_648c90_2 fr0;
    fr30.m0 = &data_16e341d;
    fr30.m8 = 22;
    fr40.sub_0169080(x0, &fr30, &data_16f5af8);
    C_648c90_3* x8_2 = fr40.m0;
    C_648c90_4* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_648c90_4* x21_1 = x0->m1598;
    x0->m1590 = x8_2;
    x0->m1598 = x9_3;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    C_648c90_4* x21_2 = fr40.m8;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
    C_648c90_3* x8_3 = x0->m1590;
    x8_3->md1 = 6;
    unsigned x9_5 = x8_3->mca;
    x8_3->mca = x9_5 & 0xfffffff7;
    C_648c90_3* x8_4 = x0->m1590;
    x8_4->md6 = 7;
    unsigned x9_8 = x8_4->mca;
    x8_4->mca = x9_8 & 0xfffffeff;
    C_648c90_3* x8_5 = x0->m1590;
    x8_5->md4 = 8;
    unsigned x9_11 = x8_5->mca;
    x8_5->mca = x9_11 & 0xffffffbf;
    C_648c90_3* x8_6 = x0->m1590;
    x8_6->md9 = 9;
    unsigned x9_14 = x8_6->mca;
    x8_6->mca = x9_14 & 0xfffff7ff;
    C_648c90_3* x8_7 = x0->m1590;
    x8_7->md5 = 10;
    unsigned x9_17 = x8_7->mca;
    x8_7->mca = x9_17 & 0xffffff7f;
    C_648c90_3* x8_8 = x0->m1590;
    x8_8->md0 = 11;
    unsigned x9_20 = x8_8->mca;
    x8_8->mca = x9_20 & 0xfffffffb;
    C_648c90_3* x8_9 = x0->m1590;
    x8_9->md7 = 12;
    unsigned x9_23 = x8_9->mca;
    x8_9->mca = x9_23 & 0xfffffdff;
    C_648c90_3* x8_10 = x0->m1590;
    x8_10->md2 = 13;
    unsigned x9_26 = x8_10->mca;
    x8_10->mca = x9_26 & 0xffffffef;
    C_648c90_3* x8_11 = x0->m1590;
    x8_11->md3 = 14;
    unsigned x9_29 = x8_11->mca;
    x8_11->mca = x9_29 & 0xffffffdf;
    C_648c90_3* x8_12 = x0->m1590;
    x8_12->mcf = 15;
    unsigned x9_32 = x8_12->mca;
    x8_12->mca = x9_32 & 0xfffffffd;
    C_648c90_3* x8_13 = x0->m1590;
    x8_13->md8 = 16;
    unsigned x9_35 = x8_13->mca;
    x8_13->mca = x9_35 & 0xfffffbff;
    C_648c90_3* x8_14 = x0->m1590;
    fr0.m0 = &data_1ba6088;
    fr0.m8 = x0;
    fr0.m20 = (C_648c90_5*)&fr0;
    fr40.m20 = (C_648c90_6*)&fr40;
    fr40.m0 = &data_1ba6088;
    fr40.m8 = x0;
    fr40.sub_0169730(&x8_14->m80);
    C_648c90_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_648c90_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_648c90_3* x8_20 = x0->m1590;
    void* x10_2 = x0->m1570;
    Owner* x9_39 = x0->m1578;
    if (x9_39) {
        x9_39->__add_shared();
    }
    Owner* x21_4 = x8_20->m60;
    x8_20->m58 = x10_2;
    x8_20->m60 = x9_39;
    if (x21_4) {
        x21_4->__release_shared();
    }
    fr40.m0 = &data_16c7b4d;
    fr40.m8 = (C_648c90_4*)13;
    sub_0649a70(x0, &fr40, &x0->m1420);
    C_648c90_3* x8_24 = x1->m0;
    C_648c90_4* x20_2 = x1->m8;
    fr40.m0 = x8_24;
    fr40.m8 = x20_2;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
        sub_064a8a0(&x0->m560, &fr40);
        sub_064a8a0(&x0->m840, &fr40);
        sub_064a8a0(&x0->mfb0, &fr40);
        ((Owner*)x20_2)->__release_weak();
    } else {
        sub_064a8a0(&x0->m560, &fr40);
        sub_064a8a0(&x0->m840, &fr40);
        sub_064a8a0(&x0->mfb0, &fr40);
    }
}
}

namespace at_64a8a0 {
struct C_64a8a0_0;
struct C_64a8a0_1;
struct C_64a8a0_2;
struct C_64a8a0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_64a8a0_1* m20;
    char _28[0x8];
};
struct C_64a8a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_64a8a0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba60d0;
void f_64a8a0(void* x0, C_64a8a0_2* x1) {
    C_64a8a0_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba60d0;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_64a8a0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_64a8a0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_64aaa0 {
struct C_64aaa0_1;
struct C_64aaa0;
struct C_64aaa0_1 {
    void sub_064aac0();
};
struct C_64aaa0 {
    unsigned f_64aaa0();
    char _0[0x8];
    C_64aaa0_1 m8;
};
unsigned C_64aaa0::f_64aaa0() {
    m8.sub_064aac0();
    return 0;
}
}

namespace at_64aac0 {
struct C_64aac0_0;
struct C_64aac0_1;
struct C_64aac0_0 {
    char _0[0x15a0];
    void* m15a0;
};
struct C_64aac0_1 {
    C_64aac0_0* m0;
    Owner* m8;
};
void sub_00f0980(void*);
void sub_0643b40(void*) noexcept;
LOCAL void f_64aac0(C_64aac0_1* x0) {
    Owner* x0_1;
    Owner* x19_1;
    C_64aac0_0* x20_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_0643b40(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_00f0980(x20_2->m15a0);
        cw.on = false;
    }
    sub_0643b40(x19_1);
}
}

namespace at_64ac30 {
struct C_64ac30;
struct C_64ac30_1;
struct C_64ac30_2;
struct C_64ac30 {
    void sub_064b790(unsigned, unsigned);
    void f_64ac30();
    char _0[0x15c0];
    C_64ac30_2* m15c0;
    char _15c8[0x8];
    C_64ac30_1* m15d0;
    char _15d8[0x8];
    Wide m15e0;
};
struct C_64ac30_1 {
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
struct C_64ac30_2 {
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
void C_64ac30::f_64ac30() {
    C_64ac30_1* x0_1 = m15d0;
    x0_1->v21(1);
    C_64ac30_2* x0_2 = m15c0;
    x0_2->v21(1);
    put16(m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_064b790(0, 0);
}
}

namespace at_64aca0 {
struct C_64aca0_1;
struct C_64aca0;
struct C_64aca0_1 {
    void sub_0645990(unsigned);
};
struct C_64aca0 {
    void f_64aca0();
    char _0[0xff0];
    C_64aca0_1 mff0;
};
void C_64aca0::f_64aca0() {
    mff0.sub_0645990(1);
}
}

namespace at_64acb0 {
struct C_64acb0;
struct C_64acb0_1;
struct C_64acb0_2;
struct C_64acb0_3;
struct C_64acb0_4;
struct C_64acb0_5;
struct C_64acb0_6;
struct C_64acb0_7;
struct C_64acb0_8;
struct C_64acb0_9;
struct C_64acb0 {
    void sub_064b790(unsigned, unsigned);
    V4 sub_064c200();
    void f_64acb0();
    char _0[0x80];
    C_64acb0_7* m80;
    char _88[0x14f8];
    C_64acb0_6* m1580;
    char _1588[0x38];
    C_64acb0_5* m15c0;
    char _15c8[0x8];
    C_64acb0_4* m15d0;
    char _15d8[0x8];
    Wide m15e0;
};
struct C_64acb0_1 {
    char _0[0x10];
    V4 m10;
};
struct C_64acb0_2 {
    void* m0;
    unsigned long m8;
};
struct C_64acb0_3 {
    void* m0;
    unsigned long m8;
};
struct C_64acb0_4 {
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
struct C_64acb0_5 {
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
struct C_64acb0_6 {
    char _0[0x58];
    C_64acb0_9* m58;
    char _60[0x8];
    C_64acb0_8* m68;
};
struct C_64acb0_7 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_64acb0_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_64acb0_8 {
    char _0[0x30];
    V4 m30;
    V4 m40;
    V4 m50;
};
struct C_64acb0_9 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16bbca2;
extern char data_16dc7b9;
extern C_64acb0_1 data_1cc6e10;
void C_64acb0::f_64acb0() {
    C_64acb0_1* x8_9;
    C_64acb0_2 fr20;
    C_64acb0_3 fr10;
    C_64acb0_4* x0_1 = m15d0;
    x0_1->v21(1);
    C_64acb0_5* x0_2 = m15c0;
    x0_2->v21(1);
    put16(m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_064b790(1, 0);
    C_64acb0_6* x21_1 = m1580;
    V4 q0_1 = sub_064c200();
    C_64acb0_7* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            q0_1 = q0_1;
        }
        x8_9 = &x20_1->mb0;
    } else {
        x8_9 = &data_1cc6e10;
    }
    if (x21_1->m58) {
        V4 q2_1 = *(V4*)&nn::util::Vector3f::ConstantOne;
        V4 q1_1 = x8_9->m10;
        C_64acb0_8* x8_10 = x21_1->m68;
        x8_10->m30 = q0_1;
        x8_10->m40 = q1_1;
        x8_10->m50 = q2_1;
    }
    C_64acb0_6* x19_2 = m1580;
    fr10.m0 = &data_16bbca2;
    fr10.m8 = 6;
    C_64acb0_9* x0_5 = x19_2->m58;
    if (x0_5) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_5->sub_10d4ee0(&fr20, &fr10);
        C_64acb0_9* x0_6 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_6->sub_10d4410(&fr20, &fr10);
    }
}
}

namespace at_64adf0 {
struct C_64adf0_6;
struct C_64adf0;
struct C_64adf0_1;
struct C_64adf0_4;
struct C_64adf0_2;
struct C_64adf0_3;
struct C_64adf0_5;
struct C_64adf0_6 {
    void sub_0645990(unsigned);
};
struct C_64adf0 {
    void sub_064b3b0();
    V4 sub_064c200();
    void f_64adf0();
    char _0[0x80];
    C_64adf0_2* m80;
    char _88[0xf68];
    C_64adf0_6 mff0;
    char _ff1[0x42f];
    C_64adf0_1* m1420;
    char _1428[0x158];
    C_64adf0_3* m1580;
};
struct C_64adf0_1 {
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
    virtual unsigned v22();
};
struct C_64adf0_4 {
    char _0[0x10];
    V4 m10;
};
struct C_64adf0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_64adf0_4 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_64adf0_3 {
    char _0[0x58];
    void* m58;
    char _60[0x8];
    C_64adf0_5* m68;
};
struct C_64adf0_5 {
    char _0[0x30];
    V4 m30;
    V4 m40;
    V4 m50;
};
extern C_64adf0_4 data_1cc6e10;
LOCAL void C_64adf0::f_64adf0() {
    V4 q0_1;
    V4 q1_1;
    V4 q2_1;
    C_64adf0_1* x0_2;
    C_64adf0_2* x20_1;
    C_64adf0_3* x21_1;
    C_64adf0_4* x8_2;
    C_64adf0_5* x8_3;
    sub_064b3b0();
    x21_1 = m1580;
    q0_1 = sub_064c200();
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            q0_1 = q0_1;
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    if (x21_1->m58) {
        q2_1 = *(V4*)&nn::util::Vector3f::ConstantOne;
        q1_1 = x8_2->m10;
        x8_3 = x21_1->m68;
        x8_3->m30 = q0_1;
        x8_3->m40 = q1_1;
        x8_3->m50 = q2_1;
    }
    x0_2 = m1420;
    if ((int)x0_2->v22() >= 3) {
        mff0.sub_0645990(2);
    }
}
}

namespace at_64aec0 {
struct C_64aec0;
struct C_64aec0_1;
struct C_64aec0_2;
struct C_64aec0_3;
struct C_64aec0_4;
struct C_64aec0 {
    void f_64aec0();
    char _0[0x1580];
    C_64aec0_3* m1580;
};
struct C_64aec0_1 {
    void* m0;
    unsigned long m8;
};
struct C_64aec0_2 {
    void* m0;
    unsigned long m8;
};
struct C_64aec0_3 {
    char _0[0x58];
    C_64aec0_4* m58;
};
struct C_64aec0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16bbca2;
extern char data_16dc7b9;
void C_64aec0::f_64aec0() {
    C_64aec0_1 fr10;
    C_64aec0_2 fr0;
    C_64aec0_3* x8_1 = m1580;
    fr0.m0 = &data_16bbca2;
    fr0.m8 = 6;
    C_64aec0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_64af20 {
struct C_64af20;
struct C_64af20_1;
struct C_64af20_2;
struct C_64af20 {
    void sub_064b790(unsigned, unsigned);
    void sub_064bc80();
    void f_64af20();
    char _0[0x15c0];
    C_64af20_2* m15c0;
    char _15c8[0x8];
    C_64af20_1* m15d0;
    char _15d8[0x8];
    Wide m15e0;
    char _15f0[0x2];
    unsigned char m15f2;
};
struct C_64af20_1 {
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
struct C_64af20_2 {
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
void C_64af20::f_64af20() {
    unsigned x1_3;
    C_64af20_1* x0_1 = m15d0;
    x0_1->v21(1);
    C_64af20_2* x0_2 = m15c0;
    x0_2->v21(1);
    put16(m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_064bc80();
    if (m15f2 != 0) {
        x1_3 = 3;
    } else {
        x1_3 = 5;
    }
    sub_064b790(x1_3, 0);
}
}

namespace at_64b050 {
struct C_64b050;
struct C_64b050_1;
struct C_64b050_2;
struct C_64b050_3;
struct C_64b050_4;
struct C_64b050_5;
struct C_64b050_6;
struct C_64b050 {
    void sub_064b790(unsigned, unsigned);
    void f_64b050();
    char _0[0x1580];
    C_64b050_5* m1580;
    char _1588[0x38];
    C_64b050_4* m15c0;
    char _15c8[0x8];
    C_64b050_3* m15d0;
    char _15d8[0x8];
    Wide m15e0;
};
struct C_64b050_1 {
    void* m0;
    unsigned long m8;
};
struct C_64b050_2 {
    void* m0;
    unsigned long m8;
};
struct C_64b050_3 {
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
struct C_64b050_4 {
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
struct C_64b050_5 {
    char _0[0x58];
    C_64b050_6* m58;
};
struct C_64b050_6 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9fab;
extern char data_16dc7b9;
void C_64b050::f_64b050() {
    C_64b050_1 fr10;
    C_64b050_2 fr0;
    C_64b050_3* x0_1 = m15d0;
    x0_1->v21(0);
    C_64b050_4* x0_2 = m15c0;
    x0_2->v21(0);
    put16(m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_064b790(6, 0);
    C_64b050_5* x8_8 = m1580;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    C_64b050_6* x0_4 = x8_8->m58;
    if (x0_4) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_64b100 {
struct C_64b100_1;
struct C_64b100;
struct C_64b100_2;
struct C_64b100_1 {
    void sub_0645990(unsigned);
};
struct C_64b100 {
    void f_64b100();
    char _0[0xff0];
    C_64b100_1 mff0;
    char _ff1[0x42f];
    C_64b100_2* m1420;
};
struct C_64b100_2 {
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
void C_64b100::f_64b100() {
    if (m1420->v23(0) >> 0 & 1) {
        mff0.sub_0645990(4);
        return;
    }
}
}

namespace at_64b150 {
struct C_64b150;
struct C_64b150_1;
struct C_64b150_2;
struct C_64b150_3;
struct C_64b150_4;
struct C_64b150 {
    void sub_064baf0();
    void f_64b150();
    char _0[0x1400];
    C_64b150_3* m1400;
    char _1408[0x8];
    C_64b150_4* m1410;
    char _1418[0x1a8];
    C_64b150_2* m15c0;
    char _15c8[0x8];
    C_64b150_1* m15d0;
    char _15d8[0x8];
    Wide m15e0;
    char _15f0[0x1];
    unsigned char m15f1;
};
struct C_64b150_1 {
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
struct C_64b150_2 {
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
struct C_64b150_3 {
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
struct C_64b150_4 {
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
unsigned sub_064ba50(unsigned);
void C_64b150::f_64b150() {
    C_64b150_1* x0_1 = m15d0;
    x0_1->v21(0);
    C_64b150_2* x0_2 = m15c0;
    x0_2->v21(0);
    put16(m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m15f1 = sub_064ba50(m15f1);
    C_64b150_3* x0_5 = m1400;
    x0_5->v16(0);
    C_64b150_4* x0_6 = m1410;
    x0_6->v16(1);
    sub_064baf0();
}
}

namespace at_64b270 {
struct C_64b270;
struct C_64b270_1;
struct C_64b270_2;
struct C_64b270_3;
struct C_64b270_4;
struct C_64b270_5;
struct C_64b270_6;
struct C_64b270_7;
struct C_64b270_8;
struct C_64b270 {
    void sub_064b790(unsigned, unsigned);
    void f_64b270();
    char _0[0x1400];
    C_64b270_5* m1400;
    char _1408[0x8];
    C_64b270_6* m1410;
    char _1418[0x168];
    C_64b270_7* m1580;
    char _1588[0x38];
    C_64b270_4* m15c0;
    char _15c8[0x8];
    C_64b270_3* m15d0;
    char _15d8[0x8];
    void* m15e0;
    void* m15e8;
};
struct C_64b270_1 {
    void* m0;
    unsigned long m8;
};
struct C_64b270_2 {
    void* m0;
    unsigned long m8;
};
struct C_64b270_3 {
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
struct C_64b270_4 {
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
struct C_64b270_5 {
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
struct C_64b270_6 {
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
struct C_64b270_7 {
    char _0[0x58];
    C_64b270_8* m58;
};
struct C_64b270_8 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9fab;
extern char data_16dc7b9;
void C_64b270::f_64b270() {
    C_64b270_1 fr10;
    C_64b270_2 fr0;
    C_64b270_3* x0_1 = m15d0;
    x0_1->v21(0);
    C_64b270_4* x0_2 = m15c0;
    x0_2->v21(0);
    void* x8_7 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m15e0 = *(void**)&nn::util::Vector3f::ConstantZero;
    m15e8 = x8_7;
    C_64b270_5* x0_3 = m1400;
    x0_3->v16(1);
    C_64b270_6* x0_4 = m1410;
    x0_4->v16(0);
    sub_064b790(7, 1);
    C_64b270_7* x19_2 = m1580;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    C_64b270_8* x0_6 = x19_2->m58;
    if (x0_6) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_6->sub_10d4ee0(&fr10, &fr0);
        C_64b270_8* x0_7 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_7->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_64b360 {
struct C_64b360_1;
struct C_64b360;
struct C_64b360_2;
struct C_64b360_1 {
    void sub_0645990(unsigned);
};
struct C_64b360 {
    void sub_064b3b0();
    void f_64b360();
    char _0[0xff0];
    C_64b360_1 mff0;
    char _ff1[0x42f];
    C_64b360_2* m1420;
};
struct C_64b360_2 {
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
void C_64b360::f_64b360() {
    sub_064b3b0();
    if (m1420->v23(0) >> 0 & 1) {
        mff0.sub_0645990(0);
        return;
    }
}
}

namespace at_64b3b0 {
struct Own;
struct C_64b3b0;
struct C_64b3b0_5;
struct C_64b3b0_1;
struct C_64b3b0_2;
struct C_64b3b0_3;
struct C_64b3b0_4;
struct C_64b3b0_6;
struct C_64b3b0 {
    void f_64b3b0();
    char _0[0x80];
    C_64b3b0_1* m80;
};
struct C_64b3b0_5 {
    V4 m0;
};
struct C_64b3b0_1 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*);
    char _0[0xb0];
    C_64b3b0_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_64b3b0_2 {
    char _0[0x4b8];
    C_64b3b0_3* m4b8;
    Owner* m4c0;
};
struct C_64b3b0_3 {
    char _0[0x80];
    C_64b3b0_4* m80;
};
struct C_64b3b0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_64b3b0_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_64b3b0_6 {
    V4 m0;
};
void sub_0007370();
void sub_001bcf0();
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_64b3b0_5 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_64b3b0::f_64b3b0() {
    V4 q0_2;
    float s0_7;
    C_64b3b0_1* x0_1;
    C_64b3b0_2* x19_1;
    Owner* x19_2;
    C_64b3b0_3* x21_2;
    C_64b3b0_4* x21_3;
    C_64b3b0_1* x21_4;
    bool x22_1;
    C_64b3b0_5* x22_2;
    C_64b3b0_5* x8_6;
    C_64b3b0_6 fr0;
    x19_1 = (C_64b3b0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x22_1 = isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x19_2));
    if (x22_1) {
        x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x22_2 = &x21_3->mb0;
        } else {
            x22_2 = &data_1cc6e10;
        }
        x21_4 = m80;
        if (!x21_4) {
            x8_6 = &data_1cc6e10;
        } else {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
            }
            x8_6 = &x21_4->mb0;
        }
        q0_2 = vSub(x22_2->m0, x8_6->m0);
        if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
            s0_7 = (float)(unsigned)(long)(atan2f(vGet(q0_2, 0), vGet(q0_2, 2)) * 2147483648.0f / 3.1415927410125732f) * 1.462918119976564e-09f;
            fr0.m0 = vAroundAxis(*(V4*)&nn::util::Vector3f::ConstantUnitY, s0_7);
            x0_1 = m80;
            if (x0_1) {
                {
                auto c11_ = [&]() INLINE {
                    if (x19_2) {
                        x19_2->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                x0_1->sub_0fb73c0(&fr0);
                c11.on = false;
                }
            }
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_64b940 {
struct C_64b940;
struct C_64b940_2;
struct C_64b940_1;
struct C_64b940_3;
struct C_64b940_4;
struct C_64b940 {
    unsigned f_64b940(C_64b940_3* x1) noexcept;
    char _0[0x80];
    C_64b940_1* m80;
    char _88[0x1558];
    V4 m15e0;
};
struct C_64b940_2 {
    V4 m0;
};
struct C_64b940_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_64b940_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_64b940_3 {
    V4 m0;
};
struct C_64b940_4 {
    float m0;
};
extern C_64b940_2 data_1cc6e10;
extern C_64b940_4 data_1cc6e88;
unsigned C_64b940::f_64b940(C_64b940_3* x1) noexcept {
    V4 q0_3;
    V4 q0_5;
    V4 q1_5;
    V4 q2_6;
    unsigned x0_1;
    C_64b940_1* x21_1;
    C_64b940_2* x8_2;
    x21_1 = m80;
    if (!x21_1) {
        goto L64ba3c;
    }
n1:;
    if (x21_1->me0 != 0) {
        goto L64ba30;
    }
L64b968:;
    x8_2 = &x21_1->mb0;
L64b96c:;
    q0_3 = vMix(vSub(x1->m0, x8_2->m0), vOne(0.0f), 0, 4, 2, 3);
    q1_5 = vSqrt(vDots(q0_3, q0_3));
    if (!(vGet(q1_5, 0) > 0.0f)) {
        goto L64b9f0;
    }
n3:;
    q0_5 = vUnit(q0_3);
    q2_6 = vOne(data_1cc6e88.m0);
    if (!(vGet(q2_6, 0) * 4.5f > vGet(q1_5, 0))) {
        goto L64ba18;
    }
n4:;
    m15e0 = vMul(q0_5, vDup(q1_5, 0));
    goto L64ba04;
L64b9f0:;
    put16(*(Wide*)&m15e0, *(Wide*)&nn::util::Vector3f::ConstantZero);
L64ba04:;
    x0_1 = 1;
L64ba08:;
    return x0_1;
L64ba18:;
    x0_1 = 0;
    m15e0 = vMul(vMul(q0_5, vMake(4.5f, 4.5f, 4.5f, 4.5f)), vDup(q2_6, 0));
    goto L64ba08;
L64ba30:;
    x21_1->sub_0fb63e0();
    goto L64b968;
L64ba3c:;
    x8_2 = &data_1cc6e10;
    goto L64b96c;
}
}

namespace at_64c600 {
struct C_64c600_0;
struct C_64c600_1;
struct C_64c600_2;
struct C_64c600_3;
struct C_64c600_4;
struct C_64c600_0 {
    char _0[0x1580];
    C_64c600_1* m1580;
};
struct C_64c600_1 {
    char _0[0x58];
    void* m58;
};
struct C_64c600_2 {
    void* m0;
    unsigned long m8;
};
struct C_64c600_3 {
    void* m0;
    unsigned long m8;
};
struct C_64c600_4 {
    C_64c600_0* m0;
    Owner* m8;
};
void sub_0643b40(void*) noexcept;
void sub_06455e0(void*, void*, void*, unsigned);
void sub_10d4ee0(void*, void*, void*);
extern char data_16c9fab;
extern char data_16dc7b9;
void f_64c600(C_64c600_4* x0, void* x1, void* x2) {
    Owner* x0_1;
    void* x0_4;
    Owner* x19_1;
    C_64c600_0* x22_2;
    C_64c600_1* x8_2;
    C_64c600_2 fr10;
    C_64c600_3 fr0;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c10_ = [&]() INLINE {
            sub_0643b40(x19_1);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        sub_06455e0(x22_2, x1, x2, 0);
        c10.on = false;
        }
        x8_2 = x22_2->m1580;
        fr0.m0 = &data_16c9fab;
        fr0.m8 = 11;
        x0_4 = x8_2->m58;
        if (x0_4) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            {
            auto c11_ = [&]() INLINE {
                sub_0643b40(x19_1);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            sub_10d4ee0(x0_4, &fr10, &fr0);
            c11.on = false;
            }
        }
    }
    sub_0643b40(x19_1);
}
}

namespace at_64d0d0 {
struct C_64d0d0_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_64d0d0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern char data_1cb0b98;
unsigned long f_64d0d0(unsigned long x0) {
    C_64d0d0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 8) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)&data_1cb0b98 + (x0 << 5);
}
}

namespace at_64d4e0 {
struct C_64d4e0;
struct C_64d4e0_1;
struct C_64d4e0_2;
struct C_64d4e0_3;
struct C_64d4e0_4;
struct C_64d4e0 {
    void f_64d4e0(unsigned p1);
    C_64d4e0_1* m0;
    Owner* m8;
};
struct C_64d4e0_1 {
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
struct C_64d4e0_2 {
    void sub_0829e50(void*, unsigned);
    C_64d4e0_1* m0;
    Owner* m8;
};
struct C_64d4e0_3 {
    unsigned char m0;
};
struct C_64d4e0_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16f5bac;
extern char data_1b511c8;
extern C_64d4e0_3 data_1cab3b0;
extern C_64d4e0_4 data_1cab3b8;
void C_64d4e0::f_64d4e0(unsigned p1) {
    Owner* x19_2;
    C_64d4e0_1* x21_1;
    C_64d4e0_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
L64d510:;
    if (!x21_1) {
        goto L64d584;
    }
L64d514:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto L64d584;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto L64d58c;
    }
n4:;
    x19_2->__add_shared();
    goto L64d58c;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto L64d514;
    }
L64d584:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
L64d58c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_16f5bac, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto L64d5d0;
    }
L64d5bc:;
    return;
L64d5d0:;
    x19_2->__release_shared();
    goto L64d5bc;
}
}

}
// family 0x0640ac0 _ZN3per9at_640ac08f_640ac0EPNS0_10C_640ac0_0EPNS0_10C_640ac0_1Ej
// family 0x0644f80 _ZN3per9at_644f808C_644f808f_644f80Ev
// family 0x0645f10 _ZN3per9at_645f108C_645f108f_645f10Ev
// family 0x0646f50 _ZN3per9at_646f508C_646f508f_646f50Ev
// family 0x0648c90 _ZN3per9at_648c908f_648c90EPNS0_10C_648c90_4EPNS0_10C_648c90_7E
// family 0x064a8a0 _ZN3per9at_64a8a08f_64a8a0EPvPNS0_10C_64a8a0_2E
// family 0x064aaa0 _ZN3per9at_64aaa08C_64aaa08f_64aaa0Ev
// family 0x064aac0 _ZN3per9at_64aac08f_64aac0EPNS0_10C_64aac0_1E
// family 0x064ac30 _ZN3per9at_64ac308C_64ac308f_64ac30Ev
// family 0x064aca0 _ZN3per9at_64aca08C_64aca08f_64aca0Ev
// family 0x064acb0 _ZN3per9at_64acb08C_64acb08f_64acb0Ev
// family 0x064adf0 _ZN3per9at_64adf08C_64adf08f_64adf0Ev
// family 0x064aec0 _ZN3per9at_64aec08C_64aec08f_64aec0Ev
// family 0x064af20 _ZN3per9at_64af208C_64af208f_64af20Ev
// family 0x064b050 _ZN3per9at_64b0508C_64b0508f_64b050Ev
// family 0x064b100 _ZN3per9at_64b1008C_64b1008f_64b100Ev
// family 0x064b150 _ZN3per9at_64b1508C_64b1508f_64b150Ev
// family 0x064b270 _ZN3per9at_64b2708C_64b2708f_64b270Ev
// family 0x064b360 _ZN3per9at_64b3608C_64b3608f_64b360Ev
// family 0x064b3b0 _ZN3per9at_64b3b08C_64b3b08f_64b3b0Ev
// family 0x064b940 _ZN3per9at_64b9408C_64b9408f_64b940EPNS0_10C_64b940_3E
// family 0x064c600 _ZN3per9at_64c6008f_64c600EPNS0_10C_64c600_4EPvS3_
// family 0x064d0d0 _ZN3per9at_64d0d08f_64d0d0Em
// family 0x064d4e0 _ZN3per9at_64d4e08C_64d4e08f_64d4e0Ej
