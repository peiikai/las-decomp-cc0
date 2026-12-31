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
#include "actor/single.h"

namespace per {
namespace at_ca1580 {
struct C_ca1580_0 {
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
    void* m320;
    Owner* m328;
};
void sub_0946ae0(void*);
void f_ca1580(C_ca1580_0* x0) {
    Owner* x20_1 = x0->m2e8;
    x0->m2e0 = nullptr;
    x0->m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x0->m2f8;
    x0->m2f0 = nullptr;
    x0->m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x0->m308;
    x0->m300 = nullptr;
    x0->m308 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x0->m318;
    x0->m310 = nullptr;
    x0->m318 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = x0->m328;
    x0->m320 = nullptr;
    x0->m328 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_0946ae0(x0);
}
}

namespace at_ca1c70 {
struct C_ca1c70;
struct C_ca1c70_1;
struct C_ca1c70 {
    unsigned f_ca1c70();
    char _0[0x88];
    C_ca1c70_1* m88;
};
struct C_ca1c70_1 {
    char _0[0x1c0];
    unsigned m1c0;
};
extern char data_1702080;
unsigned C_ca1c70::f_ca1c70() {
    unsigned x8_3 = m88->m1c0 - 1;
    if (x8_3 <= 6) {
        return *(unsigned*)((char*)&data_1702080 + ((long)(int)x8_3 << 2)) & 2147483647;
    }
    return 1462239200;
}
}

namespace at_ca26d0 {
struct C_ca26d0_0;
struct C_ca26d0_1;
struct C_ca26d0_2;
struct C_ca26d0_3;
struct C_ca26d0_4;
struct C_ca26d0_5;
struct C_ca26d0_0 {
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
struct C_ca26d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_ca26d0_2 {
    C_ca26d0_2() {}
    C_ca26d0_2(const C_ca26d0_2&);
    C_ca26d0_0* m0;
    C_ca26d0_1* m8;
};
struct C_ca26d0_3 {
    void sub_0ca0a00(void*);
    C_ca26d0_4* m0;
    Owner* m8;
};
struct C_ca26d0_4 {
    char _0[0x250];
    C_ca26d0_5* m250;
};
struct C_ca26d0_5 {
    bool sub_0023490(unsigned);
};
void sub_09506a0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_placed_sub_09506a0(void*, void*, void*, void*) __asm__("placed:sub_09506a0");
C_ca26d0_2 f_ca26d0(void* x0, void* x1, void* x2) {
    C_ca26d0_0* x0_11;
    Owner* x19_2;
    C_ca26d0_1* x20_2;
    bool x21_2;
    bool x8_14;
    C_ca26d0_0* x8_2;
    C_ca26d0_2 result;
    C_ca26d0_3 fr0;
    fr0.sub_0ca0a00(x0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long, unsigned long))sub_09506a0)((unsigned long)x0, (unsigned long)x1, (unsigned long)x2));
    c4.on = false;
    }
    x8_2 = result.m0;
    x20_2 = result.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__add_shared();
    }
    if (!x8_2 || (unsigned long)*(unsigned char*)((char*)x8_2 + 67) >> 6 & 1) {
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    } else {
        x21_2 = fr0.m0->m250->sub_0023490(1);
        if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            if (x21_2) {
                goto Lca281c;
            }
        } else {
            if (x21_2) {
Lca281c:;
                x0_11 = result.m0;
                x8_14 = isActive((const void*)x0_11);
                x0_11->m40 = x0_11->m40 & 0xfffffffe;
                if (x8_14 != isActive((const void*)x0_11)) {
                    [&]() INLINE noexcept { x0_11->v10(); }();
                }
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    return result;
}
}

namespace at_ca5000 {
struct C_ca5000_0;
struct C_ca5000_1;
struct C_ca5000_2;
struct C_ca5000_3;
struct C_ca5000_4;
struct C_ca5000_5;
struct C_ca5000_0 {
    unsigned char m0;
};
struct C_ca5000_1 {
    unsigned char m0;
};
struct C_ca5000_2 {
    unsigned char m0;
};
struct C_ca5000_3 {
    void* m0;
};
struct C_ca5000_4 {
    void* m0;
};
struct C_ca5000_5 {
    C_ca5000_2* m0;
    void* m8;
};
void sub_0ca50d0(void*, void*);
void sub_0ca5150(void*, void*);
extern C_ca5000_0 data_16ba3d5;
extern char data_16ba3e2;
extern C_ca5000_1 data_16bbbff;
extern char data_16bbc10;
unsigned f_ca5000(C_ca5000_4* x0, void* x1, C_ca5000_5* x2) {
    unsigned x0_2;
    void* x10_1;
    void* x11_1;
    C_ca5000_0* x11_3;
    C_ca5000_1* x11_5;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    C_ca5000_2* x9_1;
    C_ca5000_3 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto Lca5050;
    }
n1:;
    x11_1 = x2->m8;
    x10_1 = x0->m0;
    if ((unsigned long)x11_1 != 13) {
        goto Lca5078;
    }
n2:;
    x11_3 = &data_16ba3d5;
Lca5038:;
    if (x11_3 >= (__typeof__(x11_3))&data_16ba3e2) {
        goto Lca5058;
    }
n3:;
    x13_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x14_1 = x11_3->m0;
    x11_3 = x11_3 + 1;
    if (x13_1 == x14_1) {
        goto Lca5038;
    }
Lca5050:;
    x0_2 = 0;
    goto Lca506c;
Lca5058:;
    fr8.m0 = x10_1;
    sub_0ca50d0(x1, &fr8);
Lca5068:;
    x0_2 = 1;
Lca506c:;
    return x0_2;
Lca5078:;
    if ((unsigned long)x11_1 != 17) {
        goto Lca5050;
    }
n5:;
    x11_5 = &data_16bbbff;
Lca5090:;
    if (x11_5 >= (__typeof__(x11_5))&data_16bbc10) {
        goto Lca50b0;
    }
n6:;
    x13_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x0_2 = 0;
    x14_2 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_2) {
        goto Lca5090;
    }
    goto Lca506c;
Lca50b0:;
    fr8.m0 = x10_1;
    sub_0ca5150(x1, &fr8);
    goto Lca5068;
}
}

namespace at_ca50d0 {
struct C_ca50d0_0;
struct C_ca50d0_1;
struct C_ca50d0_2;
struct C_ca50d0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    char _10[0x10];
    C_ca50d0_1* m20;
    char _28[0x8];
};
struct C_ca50d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ca50d0_2 {
    void* m0;
};
extern char data_1c127b8;
void* f_ca50d0(void* x0, C_ca50d0_2* x1) {
    C_ca50d0_0 fr0;
    void* x8_1 = x1->m0;
    fr0.m0 = &data_1c127b8;
    fr0.m20 = (C_ca50d0_1*)&fr0;
    fr0.m8 = x8_1;
    fr0.sub_011b350(x0);
    C_ca50d0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_ca5150 {
struct C_ca5150_0;
struct C_ca5150_1;
struct C_ca5150_2;
struct C_ca5150_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    char _10[0x10];
    C_ca5150_1* m20;
    char _28[0x8];
};
struct C_ca5150_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ca5150_2 {
    void* m0;
};
extern char data_1c12770;
void* f_ca5150(void* x0, C_ca5150_2* x1) {
    C_ca5150_0 fr0;
    void* x8_1 = x1->m0;
    fr0.m0 = &data_1c12770;
    fr0.m20 = (C_ca5150_1*)&fr0;
    fr0.m8 = x8_1;
    fr0.sub_011b350(x0);
    C_ca5150_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_ca5270 {
struct C_ca5270_0;
struct C_ca5270_1;
struct C_ca5270_0 {
    void sub_0ca0a00(void*);
    C_ca5270_1* m0;
    Owner* m8;
};
struct C_ca5270_1 {
    char _0[0x2f8];
    unsigned m2f8;
};
unsigned f_ca5270(void* x0) {
    C_ca5270_0 fr0;
    fr0.sub_0ca0a00(x0);
    C_ca5270_1* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    unsigned x19_1 = x8_1->m2f8 == 1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_1;
}
}

namespace at_ca6c80 {
struct C_ca6c80_4;
struct C_ca6c80;
struct C_ca6c80_1;
struct C_ca6c80_2;
struct C_ca6c80_3;
struct C_ca6c80_4 {
    void sub_07e57e0(void*);
};
struct C_ca6c80 {
    void f_ca6c80(void* x1, C_ca6c80_3* x2);
    char _0[0x18];
    C_ca6c80_4 m18;
};
struct C_ca6c80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_ca6c80_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_ca6c80_1* m20;
    char _28[0x8];
};
struct C_ca6c80_3 {
    void* m0;
    void* m8;
};
extern char data_1c128d8;
void C_ca6c80::f_ca6c80(void* x1, C_ca6c80_3* x2) {
    C_ca6c80_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_ca6c80_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c128d8;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_ca6c80_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_ca6c80_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    m18.sub_07e57e0(&fr0);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_ca7a10 {
struct C_ca7a10;
struct C_ca7a10_1;
struct C_ca7a10 {
    void sub_0a55040(unsigned long);
    void f_ca7a10(void* x1, unsigned p2);
};
struct C_ca7a10_1 {
    void* m0;
    unsigned long m8;
};
void sub_0cc12b0(unsigned, void*, unsigned, void*);
extern char data_16c9f21;
void C_ca7a10::f_ca7a10(void* x1, unsigned p2) {
    unsigned long x0_2;
    C_ca7a10_1 fr0;
    x0_2 = (unsigned long)::operator new(448);
    fr0.m0 = &data_16c9f21;
    fr0.m8 = 26;
    {
    auto c5_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0cc12b0((unsigned)x0_2, x1, p2, &fr0);
    c5.on = false;
    }
    {
    auto c6_ = [&]() INLINE {
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0a55040(x0_2);
    c6.on = false;
    }
}
}

namespace at_ca88a0 {
struct C_ca88a0;
struct C_ca88a0_1;
struct C_ca88a0 {
    unsigned long f_ca88a0(void* x1);
    char _0[0x8];
    C_ca88a0_1* m8;
    void* m10;
};
struct C_ca88a0_1 {
    void sub_0ca88d0(void*, void*);
};
unsigned long C_ca88a0::f_ca88a0(void* x1) {
    m8->sub_0ca88d0(m10, x1);
    return 1;
}
}

namespace at_ca9190 {
struct C_ca9190_0;
struct C_ca9190_1;
struct C_ca9190_0 {
    void sub_0ca9290(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_ca9190_1 {
    void sub_0ca0a00(void*);
    void* m0;
    Owner* m8;
};
void f_ca9190(void* x0) {
    Owner* x19_1;
    Owner* x19_2;
    C_ca9190_0 fr10;
    C_ca9190_1 fr0;
    fr0.sub_0ca0a00(x0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr10.sub_0ca9290(fr0.m0);
    c4.on = false;
    }
    x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_ca9670 {
struct C_ca9670_0;
struct C_ca9670_1;
struct C_ca9670_7;
struct C_ca9670_2;
struct C_ca9670_3;
struct C_ca9670_4;
struct C_ca9670_5;
struct C_ca9670_8;
struct C_ca9670_6;
struct C_ca9670_0 {
    void* m0;
};
struct C_ca9670_1 {
    void sub_0ce3570(void*, void*, void*);
};
struct C_ca9670_7 {
};
struct C_ca9670_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ca9670_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_ca9670_3 {
    unsigned char m0;
    char _1[0x3];
};
struct C_ca9670_4 {
    unsigned m0;
};
struct C_ca9670_5 {
    void sub_08cf730(unsigned);
    void* m0;
    unsigned long m8;
};
struct C_ca9670_8 {
};
struct C_ca9670_6 {
    char _0[0x80];
    C_ca9670_2* m80;
    char _88[0x240];
    C_ca9670_8 m2c8;
    char _2c9[0x1f];
    unsigned long m2e8;
    char _2f0[0x4];
    unsigned m2f4;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_ca9670_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1cc6e10;
extern Single<6432>* data_1cb9fb8;
void f_ca9670(C_ca9670_6* x0) {
    C_ca9670_0* x0_10;
    void* x1_1;
    C_ca9670_1* x20_1;
    C_ca9670_2* x21_2;
    unsigned long x2_2;
    unsigned long x8_2;
    unsigned char fre4_; C_ca9670_3& fre4 = *(C_ca9670_3*)&fre4_;
    unsigned fre0_; C_ca9670_4& fre0 = *(C_ca9670_4*)&fre0_;
    C_ca9670_5 fr0;
    x20_1 = (C_ca9670_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    x21_2 = x0->m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
        }
        x1_1 = &x21_2->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    x20_1->sub_0ce3570(x1_1, &fre4, &fre0);
    fr0.sub_08cf730(fre4.m0);
    x2_2 = fr0.m8;
    if (x2_2 >= 32) {
        x0_10 = lib___cxa_allocate_exception(16);
        {
        auto c11_ = [&]() INLINE {
            lib___cxa_free_exception(x0_10);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_10, &data_16e564e);
        c11.on = false;
        }
        x0_10->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_10, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x0->m2e8 = x2_2;
        if (x2_2 != 0) {
            (unsigned long)__builtin_memcpy(&x0->m2c8, fr0.m0, x2_2);
            x8_2 = x0->m2e8;
        } else {
            x8_2 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_2) + 712) = 0;
        x0->m2f4 = fre0.m0;
    }
}
}

namespace at_cafa60 {
struct C_cafa60;
struct C_cafa60_1;
struct C_cafa60_3;
struct C_cafa60_2;
struct C_cafa60 {
    C_cafa60_1 f_cafa60();
    char _0[0x8];
    C_cafa60_2* m8;
};
struct C_cafa60_1 {
    C_cafa60_1() {}
    C_cafa60_1(const C_cafa60_1&);
    void* m0;
};
struct C_cafa60_3 {
    void sub_0cafab0();
};
struct C_cafa60_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x47c];
    unsigned char m4c0;
    char _4c1[0x7];
    C_cafa60_3 m4c8;
};
C_cafa60_1 C_cafa60::f_cafa60() {
    C_cafa60_1 result;
    C_cafa60_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742359) == 535 && x8_1->m4c0 != 0) {
        x8_1->m4c8.sub_0cafab0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_cafab0 {
struct Own;
struct C_cafab0;
struct C_cafab0_1;
struct C_cafab0_2;
struct C_cafab0_3;
struct C_cafab0_4;
struct C_cafab0_5;
struct C_cafab0_6;
struct C_cafab0_7;
struct C_cafab0_8;
struct C_cafab0_9;
struct C_cafab0_10;
struct C_cafab0_11;
struct C_cafab0 {
    void f_cafab0();
    C_cafab0_9* m0;
    char _8[0x8];
    C_cafab0_10* m10;
    char _18[0x8];
    C_cafab0_11* m20;
    char _28[0x8];
    C_cafab0_2* m30;
    void* m38;
    C_cafab0_5* m40;
    void* m48;
    C_cafab0_7* m50;
    void* m58;
    unsigned char m60;
};
struct C_cafab0_1 {
    void* m0;
    void* m8;
};
struct C_cafab0_2 {
    char _0[0x80];
    C_cafab0_4* m80;
};
struct C_cafab0_3 {
    void* m0;
    void* m8;
};
struct C_cafab0_4 {
    void sub_0fb6e00(void*);
};
struct C_cafab0_5 {
    char _0[0x80];
    C_cafab0_6* m80;
};
struct C_cafab0_6 {
    void sub_0fb6e00(void*);
};
struct C_cafab0_7 {
    char _0[0x80];
    C_cafab0_8* m80;
};
struct C_cafab0_8 {
    void sub_0fb6e00(void*);
};
struct C_cafab0_9 {
    C_cafab0_3* sub_0fd3c10();
};
struct C_cafab0_10 {
    C_cafab0_3* sub_0fd3c10();
};
struct C_cafab0_11 {
    C_cafab0_3* sub_0fd3c10();
};
void C_cafab0::f_cafab0() {
    C_cafab0_1 fr0;
    if (m60 == 0) {
        C_cafab0_2* x8_2 = m30;
        void* x20_1 = m38;
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_1))) {
            C_cafab0_3* x0_2 = m0->sub_0fd3c10();
            fr0.m8 = x0_2->m8;
            fr0.m0 = x0_2->m0;
            C_cafab0_4* x0_3 = m30->m80;
            if (x0_3) {
                x0_3->sub_0fb6e00(&fr0);
            }
        }
        C_cafab0_5* x8_8 = m40;
        void* x20_2 = m48;
        if (isAlive<Own, 1>(ItemCopy<Own, 1>((const void*)x8_8, (Owner*)x20_2))) {
            C_cafab0_3* x0_5 = m10->sub_0fd3c10();
            fr0.m8 = x0_5->m8;
            fr0.m0 = x0_5->m0;
            C_cafab0_6* x0_6 = m40->m80;
            if (x0_6) {
                x0_6->sub_0fb6e00(&fr0);
            }
        }
        C_cafab0_7* x8_14 = m50;
        void* x20_3 = m58;
        if (isAlive<Own, 2>(ItemCopy<Own, 2>((const void*)x8_14, (Owner*)x20_3))) {
            C_cafab0_3* x0_8 = m20->sub_0fd3c10();
            fr0.m8 = x0_8->m8;
            fr0.m0 = x0_8->m0;
            C_cafab0_8* x0_9 = m50->m80;
            if (x0_9) {
                x0_9->sub_0fb6e00(&fr0);
            }
        }
    }
}
}

}
// family 0x0ca1580 _ZN3per9at_ca15808f_ca1580EPNS0_10C_ca1580_0E
// family 0x0ca1c70 _ZN3per9at_ca1c708C_ca1c708f_ca1c70Ev
// family 0x0ca26d0 _ZN3per9at_ca26d08f_ca26d0EPvS1_S1_
// family 0x0ca5000 _ZN3per9at_ca50008f_ca5000EPNS0_10C_ca5000_4EPvPNS0_10C_ca5000_5E
// family 0x0ca50d0 _ZN3per9at_ca50d08f_ca50d0EPvPNS0_10C_ca50d0_2E
// family 0x0ca5150 _ZN3per9at_ca51508f_ca5150EPvPNS0_10C_ca5150_2E
// family 0x0ca5270 _ZN3per9at_ca52708f_ca5270EPv
// family 0x0ca6c80 _ZN3per9at_ca6c808C_ca6c808f_ca6c80EPvPNS0_10C_ca6c80_3E
// family 0x0ca7a10 _ZN3per9at_ca7a108C_ca7a108f_ca7a10EPvj
// family 0x0ca88a0 _ZN3per9at_ca88a08C_ca88a08f_ca88a0EPv
// family 0x0ca9190 _ZN3per9at_ca91908f_ca9190EPv
// family 0x0ca9670 _ZN3per9at_ca96708f_ca9670EPNS0_10C_ca9670_6E
// family 0x0cafa60 _ZN3per9at_cafa608C_cafa608f_cafa60Ev
// family 0x0cafab0 _ZN3per9at_cafab08C_cafab08f_cafab0Ev
