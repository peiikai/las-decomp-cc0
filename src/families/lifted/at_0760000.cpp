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
#include "actor/vec_set.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_764e30 {
struct C_764e30;
struct C_764e30_1;
struct C_764e30_2;
struct C_764e30_5;
struct C_764e30_3;
struct C_764e30_4;
struct C_764e30_6;
struct C_764e30_7;
struct C_764e30 {
    unsigned f_764e30();
    char _0[0x80];
    C_764e30_3* m80;
    char _88[0x28];
    unsigned mb0;
};
struct C_764e30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual C_764e30_2* v6(unsigned);
};
struct C_764e30_2 {
    char _0[0x10];
    V4 m10;
    V4 m20;
};
struct C_764e30_5 {
    V4 m0;
};
struct C_764e30_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_764e30_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_764e30_4 {
    char _0[0x208];
    C_764e30_1* m208;
};
struct C_764e30_6 {
    void sub_001b730(void*);
    C_764e30_4* m0;
    Owner* m8;
};
struct C_764e30_7 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern C_764e30_5 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_764e30::f_764e30() {
    V4 q0_1;
    V4 q1_1;
    V4 q2_1;
    float s0_2;
    float s3_1;
    C_764e30_1* x0_2;
    C_764e30_2* x0_3;
    C_764e30_3* x19_2;
    unsigned x19_3;
    unsigned x1_2;
    Owner* x20_3;
    C_764e30_4* x8_2;
    C_764e30_5* x8_6;
    C_764e30_6 fr0;
    fr0.sub_001b730(((C_764e30_7*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr0.m0;
    if (!x8_2) {
        goto L764ef8;
    }
n2:;
    x0_2 = x8_2->m208;
    if (!x0_2) {
        goto L764ef8;
    }
n3:;
    x1_2 = mb0;
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_4e = fr0.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3 = x0_2->v6(x1_2);
    c11.on = false;
    }
    if (!x0_3) {
        goto L764ef8;
    }
n4:;
    x19_2 = m80;
    if (!x19_2) {
        goto L764f58;
    }
n5:;
    if (x19_2->me0 != 0) {
        goto L764f30;
    }
L764e94:;
    x8_6 = &x19_2->mb0;
L764e98:;
    q0_1 = x8_6->m0;
    q1_1 = x0_3->m20;
    if (!(vGet(q0_1, 0) <= vGet(q1_1, 0))) {
        goto L764ef8;
    }
n7:;
    q2_1 = x0_3->m10;
    if (!(vGet(q0_1, 0) >= vGet(q2_1, 0))) {
        goto L764ef8;
    }
n8:;
    s3_1 = vGet(q0_1, 1);
    if (!(s3_1 <= vGet(q1_1, 1)) || !(s3_1 >= vGet(q2_1, 1))) {
        goto L764ef8;
    }
n9:;
    s0_2 = vGet(q0_1, 2);
    x19_3 = s0_2 <= vGet(q1_1, 2) & s0_2 >= vGet(q2_1, 2);
    goto tail2;
L764ef8:;
    x19_3 = 0;
tail2:;
    x20_3 = fr0.m8;
    if (x20_3) {
        goto L764f3c;
    }
L764f1c:;
    return x19_3;
L764f30:;
    [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
    goto L764e94;
L764f3c:;
    x20_3->__release_shared();
    goto L764f1c;
L764f58:;
    x8_6 = &data_1cc6e10;
    goto L764e98;
}
}

namespace at_7652a0 {
struct C_7652a0_0;
struct C_7652a0_1;
struct C_7652a0_0 {
    V4 m0;
};
struct C_7652a0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7652a0_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_7652a0_0 data_1cc6e10;
V4 f_7652a0(C_7652a0_1* x0) noexcept {
    C_7652a0_0* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return vAdd(x8_2->m0, vMake(0.0f, 0.10000000149011612f, 0.0f, 0.0f));
}
}

namespace at_765840 {
struct C_765840;
struct C_765840_1;
struct C_765840_2;
struct C_765840_3;
struct C_765840_4;
struct C_765840 {
    void f_765840(unsigned p1);
    C_765840_1* m0;
    Owner* m8;
};
struct C_765840_1 {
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
struct C_765840_2 {
    void sub_0829e50(void*, unsigned);
    C_765840_1* m0;
    Owner* m8;
};
struct C_765840_3 {
    unsigned char m0;
};
struct C_765840_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16f8078;
extern char data_1b511c8;
extern C_765840_3 data_1cab3b0;
extern C_765840_4 data_1cab3b8;
void C_765840::f_765840(unsigned p1) {
    Owner* x19_2;
    C_765840_1* x21_1;
    C_765840_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
L765870:;
    if (!x21_1) {
        goto L7658e4;
    }
L765874:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto L7658e4;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto L7658ec;
    }
n4:;
    x19_2->__add_shared();
    goto L7658ec;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto L765874;
    }
L7658e4:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
L7658ec:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_16f8078, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto L765930;
    }
L76591c:;
    return;
L765930:;
    x19_2->__release_shared();
    goto L76591c;
}
}

namespace at_765e20 {
struct C_765e20_0;
struct C_765e20_1;
struct C_765e20_2;
struct C_765e20_8;
struct C_765e20_3;
struct C_765e20_11;
struct C_765e20_12;
struct C_765e20_9;
struct C_765e20_10;
struct C_765e20_13;
struct C_765e20_4;
struct C_765e20_5;
struct C_765e20_6;
struct C_765e20_7;
struct C_765e20_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_765e20_3* m0;
    C_765e20_4* m8;
    char _10[0x10];
    C_765e20_6* m20;
    char _28[0x8];
};
struct C_765e20_1 {
    void* m0;
    unsigned long m8;
};
struct C_765e20_2 {
    C_765e20_3* m0;
    C_765e20_4* m8;
    char _10[0x10];
    C_765e20_5* m20;
    char _28[0x8];
};
struct C_765e20_8 {
};
struct C_765e20_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_765e20_8 m80;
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
struct C_765e20_11 {
    void sub_076c3f0(unsigned long);
};
struct C_765e20_12 {
    void sub_076c4b0(unsigned long);
};
struct C_765e20_9 {
    void sub_076c570(unsigned long);
};
struct C_765e20_10 {
    void sub_076c630(unsigned long);
};
struct C_765e20_13 {
};
struct C_765e20_4 {
    char _0[0x4e0];
    C_765e20_9 m4e0;
    char _4e1[0x19f];
    C_765e20_10 m680;
    char _681[0x14f];
    C_765e20_11 m7d0;
    char _7d1[0x6f];
    C_765e20_12 m840;
    char _841[0xf8f];
    C_765e20_3* m17d0;
    C_765e20_4* m17d8;
    char _17e0[0x50];
    C_765e20_13 m1830;
    char _1831[0x7f];
    void* m18b0;
    Owner* m18b8;
};
struct C_765e20_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_765e20_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_765e20_7 {
    C_765e20_3* m0;
    C_765e20_4* m8;
};
void sub_076c3f0(void*, void*);
void sub_076c4b0(void*, void*);
void sub_076c570(void*, void*);
void sub_076c630(void*, void*);
void sub_076c710(void*, void*, void*);
extern C_765e20_3 data_16d8b02;
extern char data_16e341d;
extern char data_16f83dc;
extern C_765e20_3 data_1bb5bf8;
void f_765e20(C_765e20_4* x0, C_765e20_7* x1) {
    C_765e20_0 fr40;
    C_765e20_1 fr30;
    C_765e20_2 fr0;
    fr30.m0 = &data_16e341d;
    fr30.m8 = 22;
    fr40.sub_0169080(x0, &fr30, &data_16f83dc);
    C_765e20_3* x8_2 = fr40.m0;
    C_765e20_4* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_765e20_4* x21_1 = x0->m17d8;
    x0->m17d0 = x8_2;
    x0->m17d8 = x9_3;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    C_765e20_4* x21_2 = fr40.m8;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
    C_765e20_3* x8_3 = x0->m17d0;
    x8_3->md1 = 6;
    x8_3->mca = x8_3->mca & 0xfffffff7;
    C_765e20_3* x8_4 = x0->m17d0;
    x8_4->md6 = 7;
    x8_4->mca = x8_4->mca & 0xfffffeff;
    C_765e20_3* x8_5 = x0->m17d0;
    x8_5->md4 = 8;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_765e20_3* x8_6 = x0->m17d0;
    x8_6->md9 = 9;
    x8_6->mca = x8_6->mca & 0xfffff7ff;
    C_765e20_3* x8_7 = x0->m17d0;
    x8_7->md5 = 10;
    x8_7->mca = x8_7->mca & 0xffffff7f;
    C_765e20_3* x8_8 = x0->m17d0;
    x8_8->md0 = 11;
    x8_8->mca = x8_8->mca & 0xfffffffb;
    C_765e20_3* x8_9 = x0->m17d0;
    x8_9->md7 = 12;
    x8_9->mca = x8_9->mca & 0xfffffdff;
    C_765e20_3* x8_10 = x0->m17d0;
    x8_10->md2 = 13;
    x8_10->mca = x8_10->mca & 0xffffffef;
    C_765e20_3* x8_11 = x0->m17d0;
    x8_11->md3 = 14;
    x8_11->mca = x8_11->mca & 0xffffffdf;
    C_765e20_3* x8_12 = x0->m17d0;
    x8_12->mcf = 15;
    x8_12->mca = x8_12->mca & 0xfffffffd;
    C_765e20_3* x8_13 = x0->m17d0;
    x8_13->md8 = 16;
    x8_13->mca = x8_13->mca & 0xfffffbff;
    C_765e20_3* x8_14 = x0->m17d0;
    x8_14->mca = x8_14->mca | 2;
    x0->m17d0->mde = 0;
    C_765e20_4* x21_3 = x1->m8;
    fr40.m0 = x1->m0;
    fr40.m8 = x21_3;
    if (x21_3) {
        ((Owner*)x21_3)->__add_weak();
        sub_076c3f0(&x0->m7d0, &fr40);
        ((Owner*)x21_3)->__release_weak();
    } else {
        sub_076c3f0(&x0->m7d0, &fr40);
    }
    C_765e20_4* x21_4 = x1->m8;
    fr40.m0 = x1->m0;
    fr40.m8 = x21_4;
    if (x21_4) {
        ((Owner*)x21_4)->__add_weak();
        sub_076c4b0(&x0->m840, &fr40);
        ((Owner*)x21_4)->__release_weak();
    } else {
        sub_076c4b0(&x0->m840, &fr40);
    }
    C_765e20_4* x21_5 = x1->m8;
    fr40.m0 = x1->m0;
    fr40.m8 = x21_5;
    if (x21_5) {
        ((Owner*)x21_5)->__add_weak();
        sub_076c570(&x0->m4e0, &fr40);
        ((Owner*)x21_5)->__release_weak();
    } else {
        sub_076c570(&x0->m4e0, &fr40);
    }
    C_765e20_4* x20_2 = x1->m8;
    fr40.m0 = x1->m0;
    fr40.m8 = x20_2;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
        sub_076c630(&x0->m680, &fr40);
        ((Owner*)x20_2)->__release_weak();
    } else {
        sub_076c630(&x0->m680, &fr40);
    }
    C_765e20_3* x8_24 = x0->m17d0;
    fr0.m0 = &data_1bb5bf8;
    fr0.m8 = x0;
    fr0.m20 = (C_765e20_5*)&fr0;
    fr40.m0 = &data_1bb5bf8;
    fr40.m8 = x0;
    fr40.m20 = (C_765e20_6*)&fr40;
    fr40.sub_0169730(&x8_24->m80);
    C_765e20_6* x0_11p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_11p) {
        x0_11p->v4();
    } else {
        if (x0_11p) {
            x0_11p->v5();
        }
    }
    C_765e20_5* x0_12p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_12p) {
        x0_12p->v4();
    } else {
        if (x0_12p) {
            x0_12p->v5();
        }
    }
    C_765e20_3* x8_30 = x0->m17d0;
    void* x10_6 = x0->m18b0;
    Owner* x9_49 = x0->m18b8;
    if (x9_49) {
        x9_49->__add_shared();
    }
    Owner* x20_4 = x8_30->m60;
    x8_30->m58 = x10_6;
    x8_30->m60 = x9_49;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr40.m0 = &data_16d8b02;
    fr40.m8 = (C_765e20_4*)4;
    sub_076c710(x0, &fr40, &x0->m1830);
}
}

namespace at_7666c0 {
struct C_7666c0_4;
struct C_7666c0;
struct C_7666c0_1;
struct C_7666c0_2;
struct C_7666c0_3;
struct C_7666c0_4 {
    void sub_0763410(void*) noexcept;
};
struct C_7666c0 {
    V4 sub_076bf60(void*) noexcept;
    void sub_076c2e0() noexcept;
    void f_7666c0() noexcept;
    char _0[0x80];
    C_7666c0_3* m80;
    char _88[0x1398];
    C_7666c0_4 m1420;
};
struct C_7666c0_1 {
    Wide m0;
};
struct C_7666c0_2 {
    Wide m0;
};
struct C_7666c0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7666c0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_7666c0_1 data_1cc6e10;
void C_7666c0::f_7666c0() noexcept {
    C_7666c0_1* x8_2;
    C_7666c0_2 fr0;
    sub_076c2e0();
    C_7666c0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    put16(fr0.m0, x8_2->m0);
    V4 q0_1 = sub_076bf60(&fr0);
    *(V4*)&fr0.m0 = vMix(*(V4*)&fr0.m0, q0_1, 0, 4, 2, 3);
    m1420.sub_0763410(&fr0);
}
}

namespace at_766750 {
struct C_766750;
struct C_766750_1;
struct C_766750_5;
struct C_766750_2;
struct C_766750_3;
struct C_766750_4;
struct C_766750_6;
struct C_766750_7;
struct C_766750 {
    void sub_07612f0();
    void f_766750();
    char _0[0x80];
    C_766750_2* m80;
    char _88[0x1748];
    C_766750_6* m17d0;
};
struct C_766750_1 {
    char _0[0x4b8];
    C_766750_4* m4b8;
    Owner* m4c0;
};
struct C_766750_5 {
    V4 m0;
};
struct C_766750_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_766750_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_766750_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_766750_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_766750_4 {
    char _0[0x80];
    C_766750_3* m80;
};
struct C_766750_6 {
    char _0[0x160];
    C_766750_7* m160;
};
struct C_766750_7 {
    char _0[0x4];
    float m4;
};
void sub_0007370();
void sub_001bcf0();
extern C_766750_5 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_766750::f_766750() {
    V4 q0_2;
    V4 q0_3;
    V4 q0_4;
    float s1_3;
    C_766750_1* x20_1;
    Owner* x20_2;
    bool x21_2;
    C_766750_2* x21_3;
    C_766750_3* x21_4;
    C_766750_4* x22_1;
    C_766750_5* x23_1;
    C_766750_5* x8_6;
    x20_1 = (C_766750_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x22_1 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = isAlive(Copy((const void*)x22_1, (Owner*)x20_2));
    if (x21_2) {
        x21_3 = m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x23_1 = &x21_3->mb0;
        } else {
            x23_1 = &data_1cc6e10;
        }
        x21_4 = x22_1->m80;
        if (!x21_4) {
            x8_6 = &data_1cc6e10;
        } else {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
            }
            x8_6 = &x21_4->mb0;
        }
        q0_2 = vSub(x23_1->m0, x8_6->m0);
        q0_3 = vMul(q0_2, q0_2);
        q0_4 = vMix2(q0_3, q0_3, 0, 2);
        s1_3 = m17d0->m160->m4;
        if (vGet(vPair2(q0_4, q0_4), 0) < s1_3 * s1_3) {
            {
            auto c10_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
            };
            Guard<decltype(c10_)> c10{c10_, true};
            sub_07612f0();
            c10.on = false;
            }
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_7669a0 {
struct C_7669a0_7;
struct C_7669a0_6;
struct C_7669a0;
struct C_7669a0_1;
struct C_7669a0_2;
struct C_7669a0_3;
struct C_7669a0_4;
struct C_7669a0_5;
struct C_7669a0_7 {
    void sub_0763410(void*);
};
struct C_7669a0_6 {
};
struct C_7669a0 {
    V4 sub_0761f20();
    void sub_0769390(unsigned);
    void f_7669a0();
    char _0[0x80];
    C_7669a0_2* m80;
    char _88[0x1378];
    C_7669a0_6 m1400;
    char _1401[0x1f];
    C_7669a0_7 m1420;
    char _1421[0x36f];
    void* m1790;
    Owner* m1798;
    char _17a0[0x50];
    C_7669a0_5* m17f0;
    char _17f8[0x8];
    C_7669a0_4* m1800;
    char _1808[0x18];
    C_7669a0_3* m1820;
};
struct C_7669a0_1 {
    V4 m0;
};
struct C_7669a0_2 {
    void sub_0fb6e00(void*);
};
struct C_7669a0_3 {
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
struct C_7669a0_4 {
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
struct C_7669a0_5 {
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
void C_7669a0::f_7669a0() {
    C_7669a0_1 fr0;
    m1790 = nullptr;
    Owner* x0_1 = m1798;
    m1798 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_0769390(0);
    V4 q0_1 = sub_0761f20();
    fr0.m0 = vMix(vAdd(q0_1, vMul(*(V4*)&nn::util::Vector3f::ConstantUnitZ, vMake(15.0f, 15.0f, 15.0f, 15.0f))), vOne(3.0f), 0, 4, 2, 3);
    m1420.sub_0763410(&fr0);
    C_7669a0_2* x0_5 = m80;
    if (x0_5) {
        x0_5->sub_0fb6e00(&fr0);
    }
    unsigned x8_10 = randomNext() % 61;
    timerStart(&m1400, x8_10);
    C_7669a0_3* x0_6 = m1820;
    x0_6->v16(0);
    C_7669a0_4* x0_7 = m1800;
    x0_7->v21(0);
    C_7669a0_5* x0_8 = m17f0;
    x0_8->v21(0);
}
}

namespace at_766ae0 {
struct C_766ae0_3;
struct C_766ae0_2;
struct C_766ae0;
struct C_766ae0_1;
struct C_766ae0_3 {
    void sub_0763410(void*);
};
struct C_766ae0_2 {
    void sub_0761a40(unsigned);
};
struct C_766ae0 {
    V4 sub_0761f20();
    void f_766ae0();
    char _0[0xff0];
    C_766ae0_2 mff0;
    char _ff1[0x413];
    short m1404;
    short m1406;
    char _1408[0x18];
    C_766ae0_3 m1420;
};
struct C_766ae0_1 {
    V4 m0;
};
void C_766ae0::f_766ae0() {
    C_766ae0_1 fr0;
    V4 q0_1 = sub_0761f20();
    fr0.m0 = vAdd(q0_1, vMul(*(V4*)&nn::util::Vector3f::ConstantUnitZ, vMake(15.0f, 15.0f, 15.0f, 15.0f)));
    m1420.sub_0763410(&fr0);
    if ((int)m1404 >= (int)m1406) {
        mff0.sub_0761a40(2);
    }
}
}

namespace at_766b50 {
struct C_766b50;
struct C_766b50_1;
struct C_766b50_2;
struct C_766b50_3;
struct C_766b50 {
    void f_766b50();
    char _0[0x17f0];
    C_766b50_1* m17f0;
    char _17f8[0x8];
    C_766b50_2* m1800;
    char _1808[0x18];
    C_766b50_3* m1820;
};
struct C_766b50_1 {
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
struct C_766b50_2 {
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
struct C_766b50_3 {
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
void C_766b50::f_766b50() {
    m1820->v16(1);
    m1800->v21(1);
    m17f0->v21(1);
}
}

namespace at_767c00 {
struct C_767c00_7;
struct C_767c00;
struct C_767c00_1;
struct C_767c00_2;
struct C_767c00_3;
struct C_767c00_8;
struct C_767c00_4;
struct C_767c00_5;
struct C_767c00_6;
struct C_767c00_7 {
    void sub_0761a40(unsigned);
};
struct C_767c00 {
    unsigned sub_07650b0(void*);
    V4 sub_0769a10();
    void f_767c00();
    char _0[0x80];
    C_767c00_6* m80;
    char _88[0xf68];
    C_767c00_7 mff0;
    char _ff1[0x413];
    short m1404;
    short m1406;
    char _1408[0x94];
    float m149c;
    char _14a0[0x10];
    float m14b0;
    char _14b4[0x33c];
    C_767c00_3* m17f0;
};
struct C_767c00_1 {
    Wide m0;
};
struct C_767c00_2 {
    V4 m0;
    float m10;
    char _14[0xc];
};
struct C_767c00_3 {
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
    virtual unsigned v22();
};
struct C_767c00_8 {
    unsigned sub_1130160(void*);
};
struct C_767c00_4 {
    char _0[0xe0];
    C_767c00_8 me0;
};
struct C_767c00_5 {
    char _0[0x560];
    C_767c00_4* m560;
};
struct C_767c00_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_767c00_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_767c00_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_767c00::f_767c00() {
    C_767c00_1* x8_9;
    C_767c00_2 fr0;
    C_767c00_3* x0_1 = m17f0;
    if (!(x0_1->v22() >> 0 & 1) && (int)m1404 >= (int)m1406) {
        C_767c00_3* x0_3 = m17f0;
        x0_3->v21(1);
    }
    V4 q0_1 = sub_0769a10();
    fr0.m0 = vMix(q0_1, vOne(m149c + 0.10000000149011612f), 0, 4, 2, 3);
    if (sub_07650b0(&fr0) >> 0 & 1) {
        m14b0 = m14b0 + 1.0f;
    }
    C_767c00_4* x21_1 = ((C_767c00_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m560;
    C_767c00_6* x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
        }
        x8_9 = &x20_2->mb0;
    } else {
        x8_9 = &data_1cc6e10;
    }
    put16(*(Wide*)&fr0.m0, x8_9->m0);
    fr0.m10 = 2.0f;
    if (!(x21_1->me0.sub_1130160(&fr0) >> 0 & 1)) {
        mff0.sub_0761a40(1);
    }
}
}

namespace at_769a10 {
struct C_769a10_3;
struct C_769a10;
struct C_769a10_2;
struct C_769a10_1;
struct C_769a10_3 {
    V4 sub_0769be0(float) noexcept;
};
struct C_769a10 {
    V4 f_769a10() noexcept;
    char _0[0x80];
    C_769a10_1* m80;
    char _88[0x1420];
    float m14a8;
    char _14ac[0x1d4];
    C_769a10_3 m1680;
    char _1681[0xcf];
    float m1750;
    char _1754[0xc];
    V4 m1760;
};
struct C_769a10_2 {
    char _0[0x10];
    V4 m10;
};
struct C_769a10_1 {
    V4 sub_07652a0() noexcept;
    void sub_0fb63e0();
    char _0[0xb0];
    C_769a10_2 mb0;
    char _d0[0x10];
    unsigned char me0;
};
extern C_769a10_2 data_1cc6e10;
V4 C_769a10::f_769a10() noexcept {
    V4 q1_7;
    V4 q2_4;
    V4 sp10q;
    C_769a10_1* x20_1;
    C_769a10_2* x8_2;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    q2_4 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    sp10q = vFma(q2_4, vSub(m1760, q2_4), vFour(vOne(m1750), 0));
    q1_7 = m80->sub_07652a0();
    return vAdd(q1_7, vMul(vMul(sp10q, vFour(m1680.sub_0769be0(m14a8), 0)), vAllU(1058642330)));
}
}

namespace at_76a280 {
struct C_76a280;
struct C_76a280_1;
struct C_76a280_2;
struct C_76a280_3;
struct C_76a280_4;
struct C_76a280 {
    void f_76a280(C_76a280_3* x1);
    C_76a280_1* m0;
    char _8[0x4];
    unsigned mc;
    char _10[0x14];
    float m24;
    char _28[0x38];
    float m60;
    char _64[0xc];
    C_76a280_4* m70;
    char _78[0x4];
    unsigned m7c;
    char _80[0x14];
    float m94;
    char _98[0x38];
    float md0;
    char _d4[0xc];
    C_76a280_2* me0;
    char _e8[0x4];
    unsigned mec;
    char _f0[0x14];
    float m104;
    char _108[0x38];
    float m140;
};
struct C_76a280_1 {
    void* m0;
};
struct C_76a280_2 {
    void* m0;
};
struct C_76a280_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
struct C_76a280_4 {
    void* m0;
};
void C_76a280::f_76a280(C_76a280_3* x1) {
    unsigned x8_1 = x1->m0;
    mc = x8_1;
    C_76a280_1* x8_2 = m0;
    float s0_1 = m24;
    void* x8_3 = x8_2->m0;
    m60 = ((float (*)(unsigned long, unsigned long, float))x8_3)((unsigned long)this, (unsigned long)x1, s0_1);
    unsigned x8_4 = x1->m4;
    m7c = x8_4;
    float s0_3 = m94;
    void* x8_6 = m70->m0;
    float s0_4 = ((float (*)(unsigned long, float))x8_6)((unsigned long)&m70, s0_3);
    C_76a280_2* x8_7 = me0;
    md0 = s0_4;
    unsigned x9_1 = x1->m8;
    mec = x9_1;
    m140 = ((float (*)(unsigned long, float))x8_7->m0)((unsigned long)&me0, m104);
}
}

namespace at_76a300 {
struct C_76a300;
struct C_76a300_1;
struct C_76a300_4;
struct C_76a300_2;
struct C_76a300_3;
struct C_76a300 {
    void sub_07625b0(void*, float) noexcept;
    void f_76a300(C_76a300_3* x1) noexcept;
};
struct C_76a300_1 {
    char _0[0x80];
    C_76a300_2* m80;
};
struct C_76a300_4 {
};
struct C_76a300_2 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_76a300_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_76a300_3 {
    C_76a300_1* m0;
    void* m8;
};
extern char data_1cc6e10;
void C_76a300::f_76a300(C_76a300_3* x1) noexcept {
    void* x1_1;
    C_76a300_1* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    C_76a300_2* x20_2 = x1->m0->m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x1_1 = &x20_2->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    sub_07625b0(x1_1, 0.5f);
}
}

namespace at_76bd30 {
struct C_76bd30;
struct C_76bd30_1;
struct C_76bd30_2;
struct C_76bd30_3;
struct C_76bd30_4;
struct C_76bd30 {
    void f_76bd30();
    void* m0;
    Owner* m8;
};
struct C_76bd30_1 {
    char _0[0x228];
    C_76bd30_2* m228;
};
struct C_76bd30_2 {
    char _0[0x1b8];
    void* m1b8;
    Owner* m1c0;
};
struct C_76bd30_3 {
    void sub_001b730(void*) noexcept;
    C_76bd30_1* m0;
    Owner* m8;
};
struct C_76bd30_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_76bd30::f_76bd30() {
    Owner* x19_2;
    C_76bd30_1* x8_3;
    C_76bd30_2* x8_4;
    Owner* x8_5;
    C_76bd30_3 fr0;
    fr0.sub_001b730(((C_76bd30_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_3 = fr0.m0;
    if (!x8_3) {
        goto L76bdbc;
    }
n2:;
    x8_4 = x8_3->m228;
    if (!x8_4) {
        goto L76bdbc;
    }
n3:;
    x8_5 = x8_4->m1c0;
    m0 = x8_4->m1b8;
    m8 = x8_5;
    if (!x8_5) {
        goto tail1;
    }
n4:;
    x8_5->__add_shared();
    goto tail1;
L76bdac:;
    return;
L76bdbc:;
    m0 = nullptr;
    m8 = nullptr;
tail1:;
    x19_2 = fr0.m8;
    if (!x19_2) {
        goto L76bdac;
    }
L76bdcc:;
    x19_2->__release_shared();
    goto L76bdac;
}
}

namespace at_76bf10 {
struct C_76bf10_0;
struct C_76bf10_1;
struct C_76bf10_0 {
    V4 m0;
};
struct C_76bf10_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_76bf10_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_76bf10_0 data_1cc6e10;
V4 f_76bf10(C_76bf10_1* x0) noexcept {
    C_76bf10_0* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return vMix(x8_2->m0, vOne(3.0f), 0, 4, 2, 3);
}
}

namespace at_76c2e0 {
struct C_76c2e0;
struct C_76c2e0_1;
struct C_76c2e0_2;
struct C_76c2e0_3;
struct C_76c2e0 {
    void f_76c2e0();
    char _0[0x1830];
    C_76c2e0_1* m1830;
    char _1838[0x8];
    void* m1840;
    Owner* m1848;
};
struct C_76c2e0_1 {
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
    virtual void v17(void*, float);
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_76c2e0_2 {
    void* m0;
    Owner* m8;
};
struct C_76c2e0_3 {
    float m0;
};
extern C_76c2e0_3 data_1cc6e80;
void C_76c2e0::f_76c2e0() {
    C_76c2e0_1* x0_1;
    C_76c2e0_1* x0_3;
    Owner* x19_2;
    void* x1_1;
    Owner* x8_4;
    C_76c2e0_2 fr0;
    x0_1 = m1830;
    x1_1 = m1840;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1830;
        fr0.m0 = m1840;
        x8_4 = m1848;
        fr0.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, data_1cc6e80.m0 * 0.0f);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_76c4b0 {
struct C_76c4b0_0;
struct C_76c4b0_1;
struct C_76c4b0_2;
struct C_76c4b0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_76c4b0_1* m20;
    char _28[0x8];
};
struct C_76c4b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_76c4b0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1bb5cd0;
void f_76c4b0(void* x0, C_76c4b0_2* x1) {
    C_76c4b0_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1bb5cd0;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_76c4b0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_76c4b0_1* x0_2p = fr0.m20;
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

namespace at_76d5b0 {
struct C_76d5b0;
struct C_76d5b0_4;
struct C_76d5b0_1;
struct C_76d5b0_2;
struct C_76d5b0_3;
struct C_76d5b0 {
    void f_76d5b0(C_76d5b0_2* x1, C_76d5b0_3* x2);
    char _0[0x8];
    C_76d5b0_1* m8;
};
struct C_76d5b0_4 {
    void sub_0761a40(unsigned);
};
struct C_76d5b0_1 {
    void sub_07612f0();
    char _0[0xff0];
    C_76d5b0_4 mff0;
};
struct C_76d5b0_2 {
    unsigned char m0;
};
struct C_76d5b0_3 {
    unsigned char m0;
};
void C_76d5b0::f_76d5b0(C_76d5b0_2* x1, C_76d5b0_3* x2) {
    unsigned x8_1 = x1->m0;
    C_76d5b0_1* x0_1 = m8;
    if (x8_1 <= 8 && (1 << x8_1 & 368) != 0) {
        x0_1->sub_07612f0();
        return;
    }
    x0_1->mff0.sub_0761a40(x2->m0);
}
}

namespace at_76d740 {
struct C_76d740;
struct C_76d740_1;
struct C_76d740_2;
struct C_76d740 {
    void f_76d740();
    C_76d740_2* m0;
    Owner* m8;
};
struct C_76d740_1 {
    void sub_075c1e0();
};
struct C_76d740_2 {
    void sub_0761e70(unsigned);
};
LOCAL void C_76d740::f_76d740() {
    C_76d740_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_76d740_1* x0_2 = (C_76d740_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_76d740_2* x0_3 = m0;
            if (x0_3) {
                x0_3->sub_0761e70(1);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_075c1e0();
}
}

namespace at_76d8e0 {
struct C_76d8e0;
struct C_76d8e0_1;
struct C_76d8e0_2;
struct C_76d8e0_3;
struct C_76d8e0 {
    void f_76d8e0();
    C_76d8e0_2* m0;
    Owner* m8;
};
struct C_76d8e0_1 {
    void sub_075c1e0();
};
struct C_76d8e0_2 {
    void sub_0761e70(unsigned);
    char _0[0x17e0];
    C_76d8e0_3* m17e0;
};
struct C_76d8e0_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
LOCAL void C_76d8e0::f_76d8e0() {
    C_76d8e0_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_76d8e0_1* x0_2 = (C_76d8e0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_76d8e0_2* x20_2 = m0;
            if (x20_2) {
                x20_2->sub_0761e70(1);
                x20_2->m17e0->m1c4 = 1;
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_075c1e0();
}
}

namespace at_76dab0 {
struct C_76dab0;
struct C_76dab0_1;
struct C_76dab0_2;
struct C_76dab0 {
    void f_76dab0();
    C_76dab0_1* m0;
    Owner* m8;
};
struct C_76dab0_1 {
    void sub_076db10();
};
struct C_76dab0_2 {
    void sub_075c1e0() noexcept;
};
LOCAL void C_76dab0::f_76dab0() {
    Owner* x0_1;
    C_76dab0_1* x0_3;
    C_76dab0_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_76dab0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_075c1e0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_076db10();
        cw.on = false;
    }
    x19_1->sub_075c1e0();
}
}

namespace at_76f0b0 {
struct C_76f0b0_0;
struct C_76f0b0_1;
struct C_76f0b0_2;
struct C_76f0b0_3;
struct C_76f0b0_0 {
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
struct C_76f0b0_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38(void*, void*, void*);
    char _8[0xff5];
    unsigned char mffd;
    char _ffe[0x7b2];
    unsigned char m17b0;
    char _17b1[0x4f];
    C_76f0b0_0* m1800;
};
struct C_76f0b0_2 {
    unsigned short m0;
    char _2[0x2];
};
struct C_76f0b0_3 {
    C_76f0b0_1* m0;
    Owner* m8;
};
void sub_075c1e0(void*) noexcept;
void f_76f0b0(C_76f0b0_3* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    C_76f0b0_0* x0_4;
    Owner* x19_1;
    C_76f0b0_1* x20_2;
    unsigned short fre4_; C_76f0b0_2& fre4 = *(C_76f0b0_2*)&fre4_;
    fre4.m0 = p1;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        {
        auto c3_ = [&]() INLINE {
            sub_075c1e0(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x20_2->v38(&fre4, x2, x3);
        c3.on = false;
        }
        if (x20_2->mffd == 5 && *(unsigned char*)&fre4 != 3) {
            x20_2->m17b0 = 1;
            x0_4 = x20_2->m1800;
            x0_4->v21(0);
        }
    }
    sub_075c1e0(x19_1);
}
}

namespace at_76f8b0 {
struct C_76f8b0;
struct C_76f8b0_1;
struct C_76f8b0_2;
struct C_76f8b0 {
    unsigned long f_76f8b0(void* x1, void* x2);
    C_76f8b0_1* m0;
    Owner* m8;
};
struct C_76f8b0_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual unsigned long v39(void*, void*);
    char _8[0xff5];
    unsigned char mffd;
    char _ffe[0x406];
    short m1404;
    short m1406;
};
struct C_76f8b0_2 {
    void sub_075c1e0() noexcept;
};
unsigned long C_76f8b0::f_76f8b0(void* x1, void* x2) {
    Owner* x0_1;
    C_76f8b0_1* x0_3;
    unsigned long x0_4;
    C_76f8b0_2* x19_1;
    unsigned long x21_2;
    unsigned long x20_2;
    unsigned x8_2;
    auto cw_ = [&]() INLINE {
        x19_1->sub_075c1e0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x19_1 = (C_76f8b0_2*)x0_1->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x0_3 = m0;
    goto n2;
lock1o:;
    x0_3 = nullptr;
n2:;
    if (!x0_3) {
        goto L76f928;
    }
n3:;
    if (x0_3->mffd != 3) {
        goto L76f904;
    }
n4:;
    x8_2 = (unsigned)x0_3->m1404;
    if ((int)x8_2 < (int)x0_3->m1406) {
        goto L76f928;
    }
L76f904:;
    cw.on = true;
    x0_4 = x0_3->v39(x1, x2);
    cw.on = false;
    x20_2 = x0_4 & 65280;
    x21_2 = x0_4 & 255;
    goto L76f930;
    x19_1 = nullptr;
L76f928:;
    x20_2 = 0;
    x21_2 = 3;
L76f930:;
    x19_1->sub_075c1e0();
    return x21_2 | x20_2;
}
}

namespace at_76fc90 {
struct C_76fc90;
struct C_76fc90_1;
struct C_76fc90_4;
struct C_76fc90_2;
struct C_76fc90_5;
struct C_76fc90_3;
struct C_76fc90 {
    void sub_076fd20(void*);
    void f_76fc90(void* x1, void* x2, C_76fc90_2* x3);
};
struct C_76fc90_1 {
    C_76fc90_3* m0;
    char _8[0x140];
    void* m148;
};
struct C_76fc90_4 {
};
struct C_76fc90_2 {
    char _0[0x10];
    C_76fc90_4 m10;
};
struct C_76fc90_5 {
};
struct C_76fc90_3 {
    char _0[0x100];
    C_76fc90_5 m100;
};
void sub_0225c20(unsigned, void*, void*, void*);
extern C_76fc90_3 data_1bb5dc0;
void C_76fc90::f_76fc90(void* x1, void* x2, C_76fc90_2* x3) {
    C_76fc90_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_76fc90_1*)::operator new(496);
    cw.on = true;
    sub_0225c20((unsigned)(unsigned long)x0_2, x1, x2, &x3->m10);
    cw.on = false;
    x0_2->m0 = &data_1bb5dc0;
    x0_2->m148 = &data_1bb5dc0.m100;
    sub_076fd20(x0_2);
}
}

}
// family 0x0764e30 _ZN3per9at_764e308C_764e308f_764e30Ev
// family 0x07652a0 _ZN3per9at_7652a08f_7652a0EPNS0_10C_7652a0_1E
// family 0x0765840 _ZN3per9at_7658408C_7658408f_765840Ej
// family 0x0765e20 _ZN3per9at_765e208f_765e20EPNS0_10C_765e20_4EPNS0_10C_765e20_7E
// family 0x07666c0 _ZN3per9at_7666c08C_7666c08f_7666c0Ev
// family 0x0766750 _ZN3per9at_7667508C_7667508f_766750Ev
// family 0x07669a0 _ZN3per9at_7669a08C_7669a08f_7669a0Ev
// family 0x0766ae0 _ZN3per9at_766ae08C_766ae08f_766ae0Ev
// family 0x0766b50 _ZN3per9at_766b508C_766b508f_766b50Ev
// family 0x0767c00 _ZN3per9at_767c008C_767c008f_767c00Ev
// family 0x0769a10 _ZN3per9at_769a108C_769a108f_769a10Ev
// family 0x076a280 _ZN3per9at_76a2808C_76a2808f_76a280EPNS0_10C_76a280_3E
// family 0x076a300 _ZN3per9at_76a3008C_76a3008f_76a300EPNS0_10C_76a300_3E
// family 0x076bd30 _ZN3per9at_76bd308C_76bd308f_76bd30Ev
// family 0x076bf10 _ZN3per9at_76bf108f_76bf10EPNS0_10C_76bf10_1E
// family 0x076c2e0 _ZN3per9at_76c2e08C_76c2e08f_76c2e0Ev
// family 0x076c4b0 _ZN3per9at_76c4b08f_76c4b0EPvPNS0_10C_76c4b0_2E
// family 0x076d5b0 _ZN3per9at_76d5b08C_76d5b08f_76d5b0EPNS0_10C_76d5b0_2EPNS0_10C_76d5b0_3E
// family 0x076d740 _ZN3per9at_76d7408C_76d7408f_76d740Ev
// family 0x076d8e0 _ZN3per9at_76d8e08C_76d8e08f_76d8e0Ev
// family 0x076dab0 _ZN3per9at_76dab08C_76dab08f_76dab0Ev
// family 0x076f0b0 _ZN3per9at_76f0b08f_76f0b0EPNS0_10C_76f0b0_3EjPvS3_
// family 0x076f8b0 _ZN3per9at_76f8b08C_76f8b08f_76f8b0EPvS2_
// family 0x076fc90 _ZN3per9at_76fc908C_76fc908f_76fc90EPvS2_PNS0_10C_76fc90_2E
