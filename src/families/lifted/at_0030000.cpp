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

namespace per {
namespace at_30220 {
struct C_30220_2;
struct C_30220;
struct C_30220_1;
struct C_30220_2 {
    void sub_0030230(void*, unsigned);
};
struct C_30220 {
    void f_30220(void* x1, C_30220_1* x2);
    char _0[0x8];
    C_30220_2 m8;
};
struct C_30220_1 {
    unsigned char m0;
};
void C_30220::f_30220(void* x1, C_30220_1* x2) {
    m8.sub_0030230(x1, x2->m0);
}
}

namespace at_31af0 {
struct C_31af0 {
    void sub_001bdb0(void*);
    void f_31af0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    char _2b8[0x8];
    V4 m2c0;
    V4 m2d0;
    unsigned m2e0;
    unsigned char m2e4;
};
extern char data_1b51ac8;
void C_31af0::f_31af0(void* x1) {
    sub_001bdb0(x1);
    unsigned x9_3 = ma4;
    m2b0 = nullptr;
    m0 = &data_1b51ac8;
    m2e0 = 0;
    m2e4 = 0;
    m2a8 = nullptr;
    ma4 = x9_3 | 4097;
    m2c0 = vMakeU(8388608, 8388608, 8388608, 0);
    m2d0 = vMakeU(2139095039, 2139095039, 2139095039, 0);
}
}

namespace at_31bf0 {
struct C_31bf0;
struct C_31bf0_1;
struct C_31bf0_2;
struct C_31bf0 {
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
    void sub_0034040();
    void f_31bf0();
};
struct C_31bf0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_31bf0_2 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_31bf0::f_31bf0() {
    C_31bf0_1 fr10;
    C_31bf0_2 fr0;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0034040();
    put<21>(&fr10, this);
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    v18();
}
}

namespace at_31f00 {
struct C_31f00;
struct C_31f00_1;
struct C_31f00_2;
struct C_31f00_3;
struct C_31f00_4;
struct C_31f00 {
    void f_31f00() noexcept;
    char _0[0x2a8];
    C_31f00_3* m2a8;
    char _2b0[0x30];
    unsigned m2e0;
    unsigned char m2e4;
};
struct C_31f00_1 {
    void* m0;
    unsigned long m8;
};
struct C_31f00_2 {
    void* m0;
    unsigned long m8;
};
struct C_31f00_3 {
    char _0[0x58];
    C_31f00_4* m58;
};
struct C_31f00_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16b62dc;
extern char data_16dc7b9;
void C_31f00::f_31f00() noexcept {
    C_31f00_1 fr10;
    C_31f00_2 fr0;
    C_31f00_3* x8_1 = m2a8;
    m2e0 = 0;
    fr0.m0 = &data_16b62dc;
    fr0.m8 = 4;
    C_31f00_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m2e4 = 0;
}
}

namespace at_35610 {
struct C_35610;
struct C_35610_1;
struct C_35610_2;
struct C_35610 {
    C_35610_1 f_35610();
    char _0[0x8];
    C_35610_2* m8;
};
struct C_35610_1 {
    C_35610_1() {}
    C_35610_1(const C_35610_1&);
    void* m0;
};
struct C_35610_2 {
    void sub_0035660();
    char _0[0x40];
    unsigned m40;
};
C_35610_1 C_35610::f_35610() {
    C_35610_1 result;
    C_35610_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->sub_0035660();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_35c30 {
struct C_35c30;
struct C_35c30_1;
struct C_35c30 {
    unsigned long f_35c30();
    unsigned m0;
};
struct C_35c30_1 {
    unsigned long m0;
    unsigned long m8;
};
void sub_001d510();
void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
extern C_35c30_1 data_1cab2d0;
unsigned long C_35c30::f_35c30() {
    sub_001d510();
    unsigned long x8_1 = m0;
    unsigned long x9_1 = data_1cab2d0.m0;
    if ((long)(data_1cab2d0.m8 - x9_1) >> 5 > x8_1) {
        return x9_1 + (x8_1 << 5);
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&data_1cab2d0);
}
}

namespace at_379a0 {
struct C_379a0 {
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
    void f_379a0();
    char _8[0x38];
    unsigned m40;
};
void C_379a0::f_379a0() {
    if ((m40 & 1073741847) == 23) {
        v8();
        return;
    }
    v9();
}
}

namespace at_381f0 {
struct C_381f0;
struct C_381f0_1;
struct C_381f0_2;
struct C_381f0_3;
struct C_381f0_4;
struct C_381f0_5;
struct C_381f0_6;
struct C_381f0_7;
struct C_381f0_8;
struct C_381f0 {
    void sub_001da50();
    void f_381f0();
    void* m0;
    char _8[0x2a8];
    Owner* m2b0;
    char _2b8[0x8];
    Owner* m2c0;
    char _2c8[0x8];
    Owner* m2d0;
    char _2d8[0x8];
    Owner* m2e0;
    char _2e8[0x8];
    C_381f0_6* m2f0;
    C_381f0_2* m2f8;
    void* m300;
    C_381f0_3* m308;
    C_381f0_1* m310;
    void* m318;
};
struct C_381f0_1 {
    C_381f0_5* m0;
    C_381f0_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_381f0_2 {
    C_381f0_8* m0;
    C_381f0_2* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_381f0_3 {
    char _0[0x8];
    C_381f0_4* m8;
};
struct C_381f0_4 {
    C_381f0_5* m0;
};
struct C_381f0_5 {
    char _0[0x8];
    C_381f0_4* m8;
};
struct C_381f0_6 {
    char _0[0x8];
    C_381f0_7* m8;
};
struct C_381f0_7 {
    C_381f0_8* m0;
};
struct C_381f0_8 {
    char _0[0x8];
    C_381f0_7* m8;
};
extern char data_1b52040;
void C_381f0::f_381f0() {
    C_381f0_1* x22_1;
    C_381f0_2* x22_2;
    m0 = &data_1b52040;
    if (m318) {
        C_381f0_1* x20_5p = m310;
        C_381f0_1* x20_5 = x20_5p;
        C_381f0_3* x8_17 = m308;
        x20_5->m0->m8 = x8_17->m8;
        x8_17->m8->m0 = x20_5->m0;
        m318 = nullptr;
        if ((void*)x20_5p != (void*)&m308) {
            do {
                x22_1 = x20_5->m8;
                Owner* x0_10 = x20_5->m18;
                if (x0_10) {
                    x0_10->__release_weak();
                }
                ::operator delete(x20_5);
                x20_5 = x22_1;
            } while ((void*)x22_1 != (void*)&m308);
        }
    }
    if (m300) {
        C_381f0_2* x20_6p = m2f8;
        C_381f0_2* x20_6 = x20_6p;
        C_381f0_6* x8_19 = m2f0;
        x20_6->m0->m8 = x8_19->m8;
        x8_19->m8->m0 = x20_6->m0;
        m300 = nullptr;
        if ((void*)x20_6p != (void*)&m2f0) {
            do {
                x22_2 = x20_6->m8;
                Owner* x0_12 = x20_6->m18;
                if (x0_12) {
                    x0_12->__release_weak();
                }
                ::operator delete(x20_6);
                x20_6 = x22_2;
            } while ((void*)x22_2 != (void*)&m2f0);
        }
    }
    Owner* x20_1 = m2e0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2c0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m2b0;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_001da50();
}
}

namespace at_3ab80 {
struct C_3ab80;
struct C_3ab80_1;
struct C_3ab80_2;
struct C_3ab80_3;
struct C_3ab80 {
    void* f_3ab80(C_3ab80_3* x1);
    char _0[0x10];
    unsigned long m10;
};
struct C_3ab80_1 {
    C_3ab80_2* m0;
};
struct C_3ab80_2 {
    char _0[0x8];
    C_3ab80_1* m8;
};
struct C_3ab80_3 {
    C_3ab80_2* m0;
    C_3ab80_1* m8;
    char _10[0x8];
    Owner* m18;
};
void* C_3ab80::f_3ab80(C_3ab80_3* x1) {
    C_3ab80_1* x20_1 = x1->m8;
    x1->m0->m8 = x20_1;
    x1->m8->m0 = x1->m0;
    m10 = (unsigned long)((char*)m10 - 1);
    Owner* x0_1 = x1->m18;
    if (x0_1) {
        x0_1->__release_weak();
    }
    ::operator delete(x1);
    return x20_1;
}
}

namespace at_3c0e0 {
struct C_3c0e0;
struct C_3c0e0_1;
struct C_3c0e0_2;
struct C_3c0e0 {
    void f_3c0e0(C_3c0e0_2* x1);
    char _0[0x20];
    C_3c0e0_1* m20;
};
struct C_3c0e0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_3c0e0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1b52360;
void C_3c0e0::f_3c0e0(C_3c0e0_2* x1) {
    m20 = nullptr;
    C_3c0e0_1* x0_2 = (C_3c0e0_1*)::operator new(72);
    x0_2->m0 = &data_1b52360;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_3d860 {
struct C_3d860_0;
struct C_3d860_1;
struct C_3d860_2;
struct C_3d860_4;
struct C_3d860_3;
struct C_3d860_5;
struct C_3d860_0 {
    char _0[0x2c8];
    void* m2c8;
    C_3d860_1* m2d0;
};
struct C_3d860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_3d860_2 {
    void* m0;
    C_3d860_1* m8;
};
struct C_3d860_4 {
};
struct C_3d860_3 {
    C_3d860_0* m0;
    Owner* m8;
    C_3d860_4 m10;
    char _11[0x1f];
    C_3d860_5* m30;
};
struct C_3d860_5 {
    char _0[0x58];
    unsigned char m58;
};
void sub_0037f40(void*) noexcept;
void sub_003d9f0(void*, void*);
void sub_0fac040(void*);
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void f_3d860(C_3d860_3* x0) {
    Owner* x0_1;
    Owner* x19_1;
    C_3d860_0* x21_1;
    C_3d860_1* x22_2;
    C_3d860_1* x22_3;
    void* x8_2;
    C_3d860_1* x9_5;
    C_3d860_2 fr0;
    x0_1 = x0->m8;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x19_1 = x0_1->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x21_1 = x0->m0;
    goto n2;
lock1o:;
    x21_1 = nullptr;
n2:;
    if (!isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        goto L3d910;
    }
L3d8cc:;
    {
    auto c10_ = [&]() INLINE {
        sub_0037f40(x19_1);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_003d9f0(&fr0, &x0->m10);
    c10.on = false;
    }
    x8_2 = fr0.m0;
    x9_5 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x22_2 = x21_1->m2d0;
    x21_1->m2c8 = x8_2;
    x21_1->m2d0 = x9_5;
    if (x22_2) {
        goto n8;
    }
    goto tail1;
L3d8f8:;
    if (x21_1->m2c8) {
        goto L3d910;
    }
L3d900:;
    {
    auto c11_ = [&]() INLINE {
        sub_0037f40(x19_1);
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0fac040(x21_1);
    c11.on = false;
    }
    goto L3d91c;
    x19_1 = nullptr;
L3d910:;
    x0->m30->m58 = 1;
L3d91c:;
    sub_0037f40(x19_1);
    return;
n8:;
    ((Owner*)x22_2)->__release_shared();
tail1:;
    x22_3 = fr0.m8;
    if (!x22_3 || __atomic_fetch_sub((unsigned long*)((char*)x22_3 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L3d8f8;
    }
n10:;
    x22_3->v2();
    ((Owner*)x22_3)->__release_weak();
    if (x21_1->m2c8) {
        goto L3d910;
    }
    goto L3d900;
}
}

namespace at_3df30 {
void f_3df30(Owner* x0) {
    if (!x0) {
        return;
    }
    x0->__release_weak();
}
}

namespace at_3f2a0 {
struct C_3f2a0;
struct C_3f2a0_1;
struct C_3f2a0_2;
struct C_3f2a0 {
    void sub_003f610(void*);
    void f_3f2a0(C_3f2a0_2* x1);
};
struct C_3f2a0_1 {
    void* m0;
    Owner* m8;
};
struct C_3f2a0_2 {
    void* m0;
    Owner* m8;
};
void C_3f2a0::f_3f2a0(C_3f2a0_2* x1) {
    C_3f2a0_1 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        sub_003f610(&fr0);
        x19_1->__release_shared();
    } else {
        sub_003f610(&fr0);
    }
}
}

namespace at_3f330 {
struct C_3f330;
struct C_3f330_1;
struct C_3f330_2;
struct C_3f330 {
    void sub_003f3c0(void*);
    void f_3f330(C_3f330_2* x1);
};
struct C_3f330_1 {
    void* m0;
    Owner* m8;
};
struct C_3f330_2 {
    void* m0;
    Owner* m8;
};
void C_3f330::f_3f330(C_3f330_2* x1) {
    C_3f330_1 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        sub_003f3c0(&fr0);
        x19_1->__release_shared();
    } else {
        sub_003f3c0(&fr0);
    }
}
}

namespace at_3f3c0 {
struct C_3f3c0_0;
struct C_3f3c0_1;
struct C_3f3c0_2;
struct C_3f3c0_3;
struct C_3f3c0_4;
struct C_3f3c0_0 {
    char _0[0x8];
    C_3f3c0_0* m8;
    void* m10;
    Owner* m18;
};
struct C_3f3c0_1 {
    void* m0;
    Owner* m8;
};
struct C_3f3c0_2 {
    void* m0;
    Owner* m8;
};
struct C_3f3c0_3 {
    C_3f3c0_0* sub_003f580(void*, void*);
    char _0[0x8];
    C_3f3c0_0* m8;
};
struct C_3f3c0_4 {
    unsigned sub_003f4f0(void*);
};
void f_3f3c0(C_3f3c0_3* x0, C_3f3c0_4* x1) {
    C_3f3c0_0* x0_12;
    C_3f3c0_0* x21_1;
    Owner* x22_1;
    C_3f3c0_0* x22_2;
    unsigned x23_1;
    Owner* x23_2;
    unsigned x24_1;
    C_3f3c0_1 fr10;
    C_3f3c0_2 fr0;
    x21_1 = x0->m8;
    if ((void*)x0 == (void*)x21_1) {
        goto L3f4d4;
    }
    goto L3f404;
L3f3f0:;
    if (x1->sub_003f4f0(&fr10) >> 0 & 1) {
        goto L3f440;
    }
    goto L3f4c8;
L3f404:;
    x22_1 = x21_1->m18;
    fr10.m0 = x21_1->m10;
    fr10.m8 = x22_1;
    if (!x22_1) {
        goto L3f3f0;
    }
n3:;
    x22_1->__add_weak();
    x23_1 = x1->sub_003f4f0(&fr10);
    x22_1->__release_weak();
    if (!(x23_1 >> 0 & 1)) {
        goto L3f4c8;
    }
L3f440:;
    x22_2 = x21_1->m8;
    if ((void*)x0 != (void*)x22_2) {
        goto L3f45c;
    }
    goto L3f4ac;
L3f450:;
    x22_2 = x22_2->m8;
    if ((void*)x0 == (void*)x22_2) {
        goto L3f4ac;
    }
L3f45c:;
    x23_2 = x22_2->m18;
    fr0.m0 = x22_2->m10;
    fr0.m8 = x23_2;
    if (!x23_2) {
        goto L3f49c;
    }
n7:;
    x23_2->__add_weak();
    x24_1 = x1->sub_003f4f0(&fr0);
    x23_2->__release_weak();
    if (x24_1 >> 0 & 1) {
        goto L3f450;
    }
    goto L3f4ac;
L3f49c:;
    if (x1->sub_003f4f0(&fr0) >> 0 & 1) {
        goto L3f450;
    }
L3f4ac:;
    x0_12 = x0->sub_003f580(x21_1, x22_2);
    x21_1 = x0_12;
    if ((void*)x0 == (void*)x0_12) {
        goto L3f4cc;
    }
L3f4c8:;
    x21_1 = x21_1->m8;
L3f4cc:;
    if ((void*)x0 != (void*)x21_1) {
        goto L3f404;
    }
L3f4d4:;
}
}

namespace at_3f7e0 {
struct C_3f7e0;
struct C_3f7e0_1;
struct C_3f7e0 {
    unsigned f_3f7e0(C_3f7e0_1* x1);
    void* m0;
};
struct C_3f7e0_1 {
    void* m0;
    Owner* m8;
};
unsigned C_3f7e0::f_3f7e0(C_3f7e0_1* x1) {
    void* t2;
    Owner* x0_1;
    Owner* x0_2;
    unsigned x19_2;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L3f864;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L3f864;
    }
n2:;
    t2 = x1->m0;
    x19_2 = m0 == t2;
    x0_2->__release_shared();
L3f834:;
    return x19_2;
L3f864:;
    x19_2 = (m0 == nullptr);
    goto L3f834;
}
}

}
// family 0x0030220 _ZN3per8at_302207C_302207f_30220EPvPNS0_9C_30220_1E
// family 0x0031af0 _ZN3per8at_31af07C_31af07f_31af0EPv
// family 0x0031bf0 _ZN3per8at_31bf07C_31bf07f_31bf0Ev
// family 0x0031f00 _ZN3per8at_31f007C_31f007f_31f00Ev
// family 0x0035610 _ZN3per8at_356107C_356107f_35610Ev
// family 0x0035c30 _ZN3per8at_35c307C_35c307f_35c30Ev
// family 0x00379a0 _ZN3per8at_379a07C_379a07f_379a0Ev
// family 0x00381f0 _ZN3per8at_381f07C_381f07f_381f0Ev
// family 0x003ab80 _ZN3per8at_3ab807C_3ab807f_3ab80EPNS0_9C_3ab80_3E
// family 0x003c0e0 _ZN3per8at_3c0e07C_3c0e07f_3c0e0EPNS0_9C_3c0e0_2E
// family 0x003d860 _ZN3per8at_3d8607f_3d860EPNS0_9C_3d860_3E
// family 0x003df30 _ZN3per8at_3df307f_3df30EPNSt3__119__shared_weak_countE
// family 0x003f2a0 _ZN3per8at_3f2a07C_3f2a07f_3f2a0EPNS0_9C_3f2a0_2E
// family 0x003f330 _ZN3per8at_3f3307C_3f3307f_3f330EPNS0_9C_3f330_2E
// family 0x003f3c0 _ZN3per8at_3f3c07f_3f3c0EPNS0_9C_3f3c0_3EPNS0_9C_3f3c0_4E
// family 0x003f7e0 _ZN3per8at_3f7e07C_3f7e07f_3f7e0EPNS0_9C_3f7e0_1E
