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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_3d3440 {
struct C_3d3440;
struct C_3d3440_1;
struct C_3d3440_2;
struct C_3d3440_3;
struct C_3d3440 {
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
    void sub_03d4ea0();
    void sub_03d50a0();
    void sub_03d56d0();
    void sub_03d5bf0();
    void sub_03d5da0(void*);
    void sub_03d6320(void*);
    void sub_03d6d80(void*);
    void sub_03d6f70();
    void sub_03d7150();
    void sub_03d7460(void*);
    void f_3d3440();
    void* m8;
    void* m10;
};
struct C_3d3440_1 {
    void sub_03d1110();
};
struct C_3d3440_2 {
    void sub_03d45f0(void*, void*);
    void* m0;
    C_3d3440_1* m8;
};
struct C_3d3440_3 {
    void* m0;
    C_3d3440_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_3d3440::f_3d3440() {
    C_3d3440_1* x19_1;
    void* x1_1;
    C_3d3440_1* x21_1;
    void* x2_1;
    C_3d3440_2 fr10;
    C_3d3440_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_03d45f0(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_03d1110();
    sub_03d4ea0();
    sub_03d50a0();
    sub_03d56d0();
    sub_03d5bf0();
    sub_03d5da0(&fr0);
    sub_03d6320(&fr0);
    sub_03d6d80(&fr0);
    sub_03d6f70();
    sub_03d7150();
    sub_03d7460(&fr0);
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

namespace at_3d3590 {
struct C_3d3590;
struct C_3d3590_1;
struct C_3d3590_2;
struct C_3d3590 {
    void sub_001de40();
    void f_3d3590();
    char _0[0x14d0];
    void* m14d0;
    Owner* m14d8;
    C_3d3590_1* m14e0;
    C_3d3590_2* m14e8;
};
struct C_3d3590_1 {
    void sub_0fac040();
};
struct C_3d3590_2 {
    void sub_03d4220();
};
LOCAL void C_3d3590::f_3d3590() {
    m14d0 = nullptr;
    Owner* x20_1 = m14d8;
    m14d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_3d3590_1* x8_2 = m14e0;
    C_3d3590_2* x20_2 = m14e8;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_2))) {
        [&]() INLINE noexcept { m14e0->sub_0fac040(); }();
    }
    m14e0 = nullptr;
    C_3d3590_2* x0_2 = m14e8;
    m14e8 = nullptr;
    x0_2->sub_03d4220();
    sub_001de40();
}
}

namespace at_3d3e10 {
struct C_3d3e10 {
    unsigned long sub_03d2770(void*, void*);
    bool sub_03d3ea0();
    bool sub_03d3fc0(void*);
    unsigned long f_3d3e10(void* x1, void* x2);
    char _0[0x10cd];
    unsigned char m10cd;
    char _10ce[0x392];
    unsigned char m1460;
};
unsigned long C_3d3e10::f_3d3e10(void* x1, void* x2) {
    unsigned long x9_1;
    unsigned long x8_5;
    if (m10cd == 3 || m1460 == 3 || sub_03d3ea0() && sub_03d3fc0(x2)) {
        x8_5 = 0;
        x9_1 = 3;
    } else {
        unsigned long x0_7 = sub_03d2770(x1, x2);
        x8_5 = x0_7 & 65280;
        x9_1 = x0_7 & 255;
    }
    return x8_5 | x9_1;
}
}

namespace at_3d3ea0 {
struct C_3d3ea0;
struct C_3d3ea0_1;
struct C_3d3ea0_2;
struct C_3d3ea0 {
    unsigned f_3d3ea0();
    char _0[0x14e0];
    C_3d3ea0_1* m14e0;
    void* m14e8;
};
struct C_3d3ea0_1 {
    char _0[0x80];
    C_3d3ea0_2* m80;
    Owner* m88;
};
struct C_3d3ea0_2 {
    char _0[0x140];
    void* m140;
};
unsigned C_3d3ea0::f_3d3ea0() {
    Owner* x19_2;
    void* x20_1;
    unsigned x20_2;
    C_3d3ea0_1* x8_1;
    C_3d3ea0_2* x8_4;
    C_3d3ea0_1* x9_3;
    x8_1 = m14e0;
    x20_1 = m14e8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x20_2 = 0;
    } else {
        x9_3 = m14e0;
        x8_4 = x9_3->m80;
        x19_2 = x9_3->m88;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x8_4) {
            x20_2 = (x8_4->m140 != nullptr);
            if (x19_2) {
L3d3f38:;
                x19_2->__release_shared();
            }
        } else {
            x20_2 = 0;
            if (x19_2) {
                goto L3d3f38;
            }
        }
    }
    return x20_2;
}
}

namespace at_3d6d80 {
struct C_3d6d80;
struct C_3d6d80_1;
struct C_3d6d80_2;
struct C_3d6d80_3;
struct C_3d6d80_4;
struct C_3d6d80_5;
struct C_3d6d80_6;
struct C_3d6d80 {
    void f_3d6d80(C_3d6d80_6* x1);
    char _0[0x10b0];
    void* m10b0;
    Owner* m10b8;
};
struct C_3d6d80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3d6d80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3d6d80_3 {
    void sub_03d9390(void*, void*);
    void sub_03d9a40(void*);
    void* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_3d6d80_1* m20;
    char _28[0x8];
};
struct C_3d6d80_4 {
    void* m0;
    unsigned long m8;
};
struct C_3d6d80_5 {
    void* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_3d6d80_2* m20;
    char _28[0x8];
};
struct C_3d6d80_6 {
    Owner* m0;
    Owner* m8;
};
extern char data_16b653f;
extern char data_1b826a8;
void C_3d6d80::f_3d6d80(C_3d6d80_6* x1) {
    C_3d6d80_1* x0_3p;
    C_3d6d80_2* x0_4p;
    Owner* x11_4;
    Owner* x19_2;
    Owner* x21_1;
    Owner* x21_2;
    void* x8_2;
    void* x8_3;
    Owner* x9_3;
    Owner* x9_4;
    C_3d6d80_3 fr40;
    C_3d6d80_4 fr30;
    C_3d6d80_5 fr0;
    fr30.m0 = &data_16b653f;
    fr30.m8 = 23;
    [&]() INLINE noexcept { fr40.sub_03d9390(this, &fr30); }();
    x8_2 = fr40.m0;
    x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    x21_1 = m10b8;
    m10b0 = x8_2;
    m10b8 = x9_3;
    if (x21_1) {
        x21_1->__release_shared();
    }
    x21_2 = fr40.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x8_3 = m10b0;
    x9_4 = x1->m0;
    x19_2 = x1->m8;
    if (x19_2) {
        x19_2->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b826a8;
    fr0.m8 = x9_4;
    fr0.m10 = x19_2;
    if (x19_2) {
        x19_2->__add_weak();
        x11_4 = fr0.m10;
    } else {
        x11_4 = nullptr;
    }
    fr0.m20 = (C_3d6d80_2*)&fr0;
    fr40.m20 = (C_3d6d80_1*)&fr40;
    fr40.m0 = &data_1b826a8;
    fr40.m8 = x9_4;
    fr40.m10 = x11_4;
    if (x11_4) {
        x11_4->__add_weak();
    }
    fr40.sub_03d9a40(((char*)x8_3 + 640));
    x0_3p = fr40.m20;
    if ((void*)&fr40 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    x0_4p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    if (x19_2) {
        x19_2->__release_weak();
    }
}
}

namespace at_3d7460 {
struct C_3d7460_8;
struct C_3d7460;
struct C_3d7460_1;
struct C_3d7460_2;
struct C_3d7460_3;
struct C_3d7460_9;
struct C_3d7460_4;
struct C_3d7460_5;
struct C_3d7460_6;
struct C_3d7460_7;
struct C_3d7460_8 {
};
struct C_3d7460 {
    void sub_03d7820(void*, void*);
    void f_3d7460(C_3d7460_7* x1);
    char _0[0x1010];
    C_3d7460_8 m1010;
    char _1011[0x5f];
    void* m1070;
    Owner* m1078;
    char _1080[0x3f0];
    C_3d7460_4* m1470;
    Owner* m1478;
};
struct C_3d7460_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_3d7460_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_3d7460_6* m20;
    char _28[0x8];
};
struct C_3d7460_2 {
    void* m0;
    unsigned long m8;
};
struct C_3d7460_3 {
    C_3d7460_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_3d7460_5* m20;
    char _28[0x8];
};
struct C_3d7460_9 {
};
struct C_3d7460_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_3d7460_9 m80;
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
struct C_3d7460_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3d7460_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3d7460_7 {
    Owner* m0;
    Owner* m8;
};
extern char data_16d6e12;
extern C_3d7460_4 data_16ddd2b;
extern char data_16f1be8;
extern C_3d7460_4 data_1b82660;
void C_3d7460::f_3d7460(C_3d7460_7* x1) {
    Owner* x11_4;
    C_3d7460_1 fr40;
    C_3d7460_2 fr30;
    C_3d7460_3 fr0;
    fr30.m0 = &data_16d6e12;
    fr30.m8 = 20;
    [&]() INLINE noexcept { fr40.sub_0169080(this, &fr30, &data_16f1be8); }();
    C_3d7460_4* x8_2 = fr40.m0;
    Owner* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    Owner* x21_1 = m1478;
    m1470 = x8_2;
    m1478 = x9_3;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr40.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    C_3d7460_4* x8_3 = m1470;
    x8_3->md1 = 4;
    x8_3->mca = x8_3->mca & 0xfffffff7;
    C_3d7460_4* x8_4 = m1470;
    x8_4->md6 = 5;
    x8_4->mca = x8_4->mca & 0xfffffeff;
    C_3d7460_4* x8_5 = m1470;
    x8_5->md4 = 6;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_3d7460_4* x8_6 = m1470;
    x8_6->md9 = 7;
    x8_6->mca = x8_6->mca & 0xfffff7ff;
    C_3d7460_4* x8_7 = m1470;
    x8_7->md5 = 8;
    x8_7->mca = x8_7->mca & 0xffffff7f;
    C_3d7460_4* x8_8 = m1470;
    x8_8->md0 = 9;
    x8_8->mca = x8_8->mca & 0xfffffffb;
    C_3d7460_4* x8_9 = m1470;
    x8_9->md7 = 10;
    x8_9->mca = x8_9->mca & 0xfffffdff;
    C_3d7460_4* x8_10 = m1470;
    x8_10->md2 = 11;
    x8_10->mca = x8_10->mca & 0xffffffef;
    C_3d7460_4* x8_11 = m1470;
    x8_11->md3 = 12;
    x8_11->mca = x8_11->mca & 0xffffffdf;
    C_3d7460_4* x8_12 = m1470;
    x8_12->mcf = 13;
    x8_12->mca = x8_12->mca & 0xfffffffd;
    C_3d7460_4* x8_13 = m1470;
    x8_13->md8 = 14;
    x8_13->mca = x8_13->mca & 0xfffffbff;
    C_3d7460_4* x8_14 = m1470;
    x8_14->mca = x8_14->mca | 32;
    C_3d7460_4* x8_15 = m1470;
    Owner* x9_39 = x1->m0;
    Owner* x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b82660;
    fr0.m8 = x9_39;
    fr0.m10 = x20_2;
    if (x20_2) {
        x20_2->__add_weak();
        x11_4 = fr0.m10;
    } else {
        x11_4 = nullptr;
    }
    fr0.m20 = (C_3d7460_5*)&fr0;
    fr40.m20 = (C_3d7460_6*)&fr40;
    fr40.m0 = &data_1b82660;
    fr40.m8 = x9_39;
    fr40.m10 = x11_4;
    if (x11_4) {
        x11_4->__add_weak();
    }
    fr40.sub_0169730(&x8_15->m80);
    C_3d7460_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_3d7460_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    if (x20_2) {
        x20_2->__release_weak();
    }
    C_3d7460_4* x8_21 = m1470;
    void* x10_6 = m1070;
    Owner* x9_41 = m1078;
    if (x9_41) {
        x9_41->__add_shared();
    }
    Owner* x20_3 = x8_21->m60;
    x8_21->m58 = x10_6;
    x8_21->m60 = x9_41;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr40.m0 = &data_16ddd2b;
    fr40.m8 = (Owner*)7;
    [&]() INLINE noexcept { sub_03d7820(&fr40, &m1010); }();
}
}

namespace at_3d88c0 {
struct C_3d88c0;
struct C_3d88c0_1;
struct C_3d88c0_2;
struct C_3d88c0 {
    void f_3d88c0();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x468];
    unsigned char m1460;
    char _1461[0x7];
    short m1468;
    short m146a;
};
struct C_3d88c0_1 {
    char _0[0x8];
};
struct C_3d88c0_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_3d88c0_2 data_1cc6e88;
void C_3d88c0::f_3d88c0() {
    C_3d88c0_1 frh;
    put<26, unsigned long, float, float>(&frh, mff0, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    unsigned x8_4 = (unsigned)m1468;
    if ((int)x8_4 >= (int)m146a) {
        m1460 = 1;
    } else {
        m1468 = x8_4 + 1;
    }
}
}

namespace at_3d8b80 {
struct C_3d8b80_7;
struct C_3d8b80_6;
struct C_3d8b80_8;
struct C_3d8b80;
struct C_3d8b80_1;
struct C_3d8b80_2;
struct C_3d8b80_3;
struct C_3d8b80_4;
struct C_3d8b80_5;
struct C_3d8b80_7 {
};
struct C_3d8b80_6 {
};
struct C_3d8b80_8 {
};
struct C_3d8b80 {
    void f_3d8b80();
    char _0[0x80];
    C_3d8b80_4* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0x468];
    unsigned char m1460;
    char _1461[0xf];
    C_3d8b80_6 m1470;
    char _1471[0x1f];
    C_3d8b80_7 m1490;
    char _1491[0xf];
    C_3d8b80_8 m14a0;
    char _14a1[0x1b];
    unsigned m14bc;
};
struct C_3d8b80_1 {
    char _0[0x10];
    V4 m10;
};
struct C_3d8b80_2 {
    V4 m0;
};
struct C_3d8b80_3 {
    bool sub_07c5b80(void*);
};
struct C_3d8b80_4 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*);
    char _0[0xb0];
    C_3d8b80_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_3d8b80_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_3d8b80_1 data_1cc6e10;
extern C_3d8b80_5 data_1cc6e88;
void C_3d8b80::f_3d8b80() {
    C_3d8b80_1* x8_2;
    C_3d8b80_2 fr0;
    C_3d8b80_3* ad0 = (C_3d8b80_3*)&m1490;
    C_3d8b80_4* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    m14bc = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    bool x20_3 = ad0->sub_07c5b80(&m1470);
    put<26, unsigned long, float, float>(&fr0, mff0, (unsigned long)&m14a0, 0.0f, data_1cc6e88.m0);
    fr0.m0 = sub_07c58a0(m14bc);
    C_3d8b80_4* x0_5 = m80;
    if (x0_5) {
        x0_5->sub_0fb73c0(&fr0);
    }
    if (x20_3) {
        m1460 = 2;
    }
}
}

namespace at_3d8d90 {
struct C_3d8d90 {
    void f_3d8d90();
    char _0[0x14c4];
    unsigned m14c4;
    unsigned m14c8;
};
void C_3d8d90::f_3d8d90() {
    m14c4 = 0;
    m14c8 = 0;
}
}

namespace at_3d8da0 {
struct C_3d8da0;
struct C_3d8da0_1;
struct C_3d8da0 {
    float f_3d8da0();
    char _0[0x1464];
    float m1464;
    unsigned short m1468;
    unsigned short m146a;
};
struct C_3d8da0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_3d8da0_1 data_1c341f8;
float C_3d8da0::f_3d8da0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    unsigned long x8_6 = (unsigned long)x9_5 * 138547333 >> 32;
    unsigned x8_8 = (unsigned)x8_6 + (x9_5 - (unsigned)x8_6 >> 1) >> 4;
    unsigned x8_11 = 15 + x9_5 + (x8_8 - (x8_8 << 5));
    float s0_2 = 1.0f / (float)(int)(short)x8_11;
    m146a = x8_11;
    m1464 = s0_2;
    m1468 = 0;
    return s0_2;
}
}

namespace at_3d9060 {
struct C_3d9060;
struct C_3d9060_1;
struct C_3d9060 {
    void sub_03d9140(unsigned);
    void f_3d9060();
    char _0[0x10a0];
    C_3d9060_1* m10a0;
};
struct C_3d9060_1 {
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
void C_3d9060::f_3d9060() {
    sub_03d9140(0);
    m10a0->v21(0);
}
}

namespace at_3d9110 {
struct C_3d9110;
struct C_3d9110_1;
struct C_3d9110 {
    void f_3d9110();
    char _0[0x14e0];
    void* m14e0;
    C_3d9110_1* m14e8;
};
struct C_3d9110_1 {
    void sub_03d4220();
};
LOCAL void C_3d9110::f_3d9110() {
    C_3d9110_1* x8_1 = m14e8;
    m14e0 = nullptr;
    m14e8 = nullptr;
    x8_1->sub_03d4220();
}
}

namespace at_3d9c90 {
struct C_3d9c90_0;
struct C_3d9c90_1;
struct C_3d9c90_0 {
    bool sub_03d9d00();
};
struct C_3d9c90_1 {
    void* m0;
    Owner* m8;
};
bool f_3d9c90(C_3d9c90_0* p0, C_3d9c90_1* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    bool x20_1 = p0->sub_03d9d00();
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_3d9d00 {
struct C_3d9d00_0 {
    void* m0;
    Owner* m8;
};
void sub_03d1110(void*);
bool sub_03d9dd0(void*);
bool f_3d9d00(C_3d9d00_0* x0) {
    Owner* x19_1;
    void* x20_2;
    bool x20_3;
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
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = sub_03d9dd0(x20_2);
    }
    sub_03d1110(x19_1);
    return x20_3;
}
}

namespace at_3d9dd0 {
struct C_3d9dd0_0;
struct C_3d9dd0_1;
struct C_3d9dd0_0 {
    char _0[0x10cd];
    unsigned char m10cd;
    char _10ce[0x392];
    unsigned char m1460;
    char _1461[0x7f];
    C_3d9dd0_1* m14e0;
};
struct C_3d9dd0_1 {
    char _0[0x2cd];
    unsigned char m2cd;
};
unsigned sub_03d3ea0(unsigned);
unsigned f_3d9dd0(C_3d9dd0_0* x0) {
    unsigned x0_2;
    if (!(sub_03d3ea0((unsigned)(unsigned long)x0) >> 0 & 1) || x0->m10cd != 3 && x0->m1460 != 3) {
        x0_2 = 0;
    } else {
        x0_2 = x0->m14e0->m2cd == 0;
    }
    return x0_2;
}
}

namespace at_3da5a0 {
struct C_3da5a0;
struct C_3da5a0_1;
struct C_3da5a0_2;
struct C_3da5a0_3;
struct C_3da5a0_4;
struct C_3da5a0 {
    unsigned long sub_03d2770(void*, void*);
    unsigned sub_03d3ea0();
    unsigned sub_03d3fc0(void*);
    unsigned long f_3da5a0(void* x1, C_3da5a0_3* x2);
    char _0[0x10a0];
    C_3da5a0_2* m10a0;
    char _10a8[0x25];
    unsigned char m10cd;
    char _10ce[0x392];
    unsigned char m1460;
    char _1461[0x7f];
    void* m14e0;
    C_3da5a0_1* m14e8;
};
struct C_3da5a0_1 {
    void sub_03d4220();
};
struct C_3da5a0_2 {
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
struct C_3da5a0_3 {
    char _0[0x20];
    C_3da5a0_4* m20;
};
struct C_3da5a0_4 {
    char _0[0xd];
    unsigned char md;
};
unsigned long C_3da5a0::f_3da5a0(void* x1, C_3da5a0_3* x2) {
    C_3da5a0_1* x0_5;
    C_3da5a0_2* x0_6;
    unsigned long x0_9;
    unsigned long x8_9;
    unsigned long x9_2;
    if (m10cd == 3 || m1460 == 3 || !(sub_03d3fc0(x2) >> 0 & 1)) {
        goto L3da644;
    }
n3:;
    if (!(sub_03d3ea0() >> 0 & 1)) {
        goto L3da620;
    }
n4:;
    if (x2->m20->md != 8) {
        goto L3da660;
    }
n5:;
    x8_9 = 0;
    m1460 = 3;
    x9_2 = 2;
    goto L3da64c;
L3da620:;
    x0_5 = m14e8;
    m14e0 = nullptr;
    m14e8 = nullptr;
    x0_5->sub_03d4220();
    x0_6 = m10a0;
    x0_6->v21(0);
L3da644:;
    x8_9 = 0;
    x9_2 = 3;
L3da64c:;
    return x9_2 | x8_9;
L3da660:;
    [&]() INLINE noexcept { x0_9 = sub_03d2770(x1, x2); }();
    x8_9 = x0_9 & 65280;
    x9_2 = x0_9 & 255;
    goto L3da64c;
}
}

namespace at_3df6c0 {
struct C_3df6c0;
struct C_3df6c0_2;
struct C_3df6c0_1;
struct C_3df6c0 {
    void f_3df6c0();
    C_3df6c0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_3df6c0_2 {
};
struct C_3df6c0_1 {
    char _0[0x48];
    C_3df6c0_2 m48;
};
extern C_3df6c0_1 data_1b83100;
void C_3df6c0::f_3df6c0() {
    m40 = nullptr;
    m0 = &data_1b83100;
    m8 = &data_1b83100.m48;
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

}
// family 0x03d3440 _ZN3per9at_3d34408C_3d34408f_3d3440Ev
// family 0x03d3590 _ZN3per9at_3d35908C_3d35908f_3d3590Ev
// family 0x03d3e10 _ZN3per9at_3d3e108C_3d3e108f_3d3e10EPvS2_
// family 0x03d3ea0 _ZN3per9at_3d3ea08C_3d3ea08f_3d3ea0Ev
// family 0x03d6d80 _ZN3per9at_3d6d808C_3d6d808f_3d6d80EPNS0_10C_3d6d80_6E
// family 0x03d7460 _ZN3per9at_3d74608C_3d74608f_3d7460EPNS0_10C_3d7460_7E
// family 0x03d88c0 _ZN3per9at_3d88c08C_3d88c08f_3d88c0Ev
// family 0x03d8b80 _ZN3per9at_3d8b808C_3d8b808f_3d8b80Ev
// family 0x03d8d90 _ZN3per9at_3d8d908C_3d8d908f_3d8d90Ev
// family 0x03d8da0 _ZN3per9at_3d8da08C_3d8da08f_3d8da0Ev
// family 0x03d9060 _ZN3per9at_3d90608C_3d90608f_3d9060Ev
// family 0x03d9110 _ZN3per9at_3d91108C_3d91108f_3d9110Ev
// family 0x03d9c90 _ZN3per9at_3d9c908f_3d9c90EPNS0_10C_3d9c90_0EPNS0_10C_3d9c90_1E
// family 0x03d9d00 _ZN3per9at_3d9d008f_3d9d00EPNS0_10C_3d9d00_0E
// family 0x03d9dd0 _ZN3per9at_3d9dd08f_3d9dd0EPNS0_10C_3d9dd0_0E
// family 0x03da5a0 _ZN3per9at_3da5a08C_3da5a08f_3da5a0EPvPNS0_10C_3da5a0_3E
// family 0x03df6c0 _ZN3per9at_3df6c08C_3df6c08f_3df6c0Ev
