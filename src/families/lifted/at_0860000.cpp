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
#include "actor/back.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_860860 {
struct C_860860_0;
struct C_860860_1;
struct C_860860_0 {
    C_860860_1* m0;
};
struct C_860860_1 {
    char _0[0xc1];
    unsigned char mc1;
};
unsigned f_860860(void* x0, C_860860_0* x1) {
    x1->m0->mc1 = 1;
    return 0;
}
}

namespace at_860eb0 {
struct C_860eb0_0;
struct C_860eb0_1;
struct C_860eb0_0 {
    C_860eb0_1* m0;
};
struct C_860eb0_1 {
    char _0[0xc0];
    unsigned char mc0;
};
unsigned f_860eb0(void* x0, C_860eb0_0* x1) {
    x1->m0->mc0 = 1;
    return 0;
}
}

namespace at_860f60 {
struct C_860f60;
struct C_860f60_1;
struct C_860f60_2;
struct C_860f60_3;
struct C_860f60_7;
struct C_860f60_4;
struct C_860f60_5;
struct C_860f60_6;
struct C_860f60 {
    unsigned f_860f60(C_860f60_6* x1);
    char _0[0x8];
    C_860f60_4* m8;
    unsigned char m10;
};
struct C_860f60_1 {
    virtual void v0();
    virtual void v1() noexcept;
    char _8[0x1a0];
    C_860f60_2* m1a8;
};
struct C_860f60_2 {
    char _0[0xc0];
    unsigned char mc0;
};
struct C_860f60_3 {
    C_860f60_1* m0;
};
struct C_860f60_7 {
    void sub_085fc20(void*);
    C_860f60_3* m0;
};
struct C_860f60_4 {
    char _0[0x210];
    C_860f60_7 m210;
    C_860f60_3* m218;
    unsigned long m220;
};
struct C_860f60_5 {
    C_860f60_1* m0;
};
struct C_860f60_6 {
    C_860f60_2* m0;
};
void lib_placedv_12(void*, void*, void*, unsigned) __asm__("placedv:12");
unsigned C_860f60::f_860f60(C_860f60_6* x1) {
    C_860f60_1* x0_3;
    C_860f60_2* x10_1;
    C_860f60_3* x11_1;
    C_860f60_3* x11_2;
    C_860f60_1* x12_3;
    C_860f60_4* x20_1;
    unsigned x8_2;
    C_860f60_3* x8_5;
    C_860f60_3* x9_1;
    C_860f60_1* x9_5;
    C_860f60_5 fr8;
    x20_1 = m8;
    x11_1 = x20_1->m210.m0;
    x9_1 = x20_1->m218;
    x8_2 = m10;
    if (x11_1 == x9_1) {
        goto L860fc0;
    }
n1:;
    x10_1 = x1->m0;
    if (x11_1->m0->m1a8 == x10_1) {
        goto L860fc0;
    }
n2:;
    x11_2 = x11_1 + 1;
L860fa4:;
    if (x9_1 == x11_2) {
        goto L860fe8;
    }
n3:;
    x12_3 = x11_2->m0;
    x11_2 = x11_2 + 1;
    if (x12_3->m1a8 != x10_1) {
        goto L860fa4;
    }
n4:;
    x11_1 = x11_2 - 1;
L860fc0:;
    if (x11_1 == x9_1) {
        goto L860fe8;
    }
L860fc8:;
    x1->m0->mc0 = 1;
    return 0;
L860fe8:;
    put<12, unsigned long, unsigned>(&fr8, x20_1, (unsigned long)x1, x8_2 != 0);
    x8_5 = x20_1->m218;
    if (x8_5 >= *(__typeof__(x8_5)*)&x20_1->m220) {
        goto L86104c;
    }
n6:;
    x9_5 = fr8.m0;
    fr8.m0 = nullptr;
    x8_5->m0 = x9_5;
    x20_1->m218 = x20_1->m218 + 1;
L861030:;
    x0_3 = fr8.m0;
    fr8.m0 = nullptr;
    if (!x0_3) {
        goto L860fc8;
    }
n7:;
    x0_3->v1();
    goto L860fc8;
L86104c:;
    {
    auto c3_ = [&]() INLINE {
        C_860f60_1* x0_6e = fr8.m0;
        fr8.m0 = nullptr;
        if (x0_6e) {
            x0_6e->v1();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x20_1->m210.sub_085fc20(&fr8);
    c3.on = false;
    }
    goto L861030;
}
}

namespace at_8611a0 {
struct C_8611a0;
struct C_8611a0_1;
struct C_8611a0_2;
struct C_8611a0_3;
struct C_8611a0_8;
struct C_8611a0_4;
struct C_8611a0_5;
struct C_8611a0_6;
struct C_8611a0_7;
struct C_8611a0 {
    unsigned f_8611a0(C_8611a0_6* x1);
    char _0[0x8];
    C_8611a0_4* m8;
    C_8611a0_7* m10;
};
struct C_8611a0_1 {
    virtual void v0();
    virtual void v1() noexcept;
    char _8[0x1a0];
    C_8611a0_2* m1a8;
};
struct C_8611a0_2 {
    char _0[0xc0];
    unsigned char mc0;
};
struct C_8611a0_3 {
    C_8611a0_1* m0;
};
struct C_8611a0_8 {
    void sub_085fc20(void*);
    C_8611a0_3* m0;
};
struct C_8611a0_4 {
    char _0[0x210];
    C_8611a0_8 m210;
    C_8611a0_3* m218;
    unsigned long m220;
};
struct C_8611a0_5 {
    C_8611a0_1* m0;
};
struct C_8611a0_6 {
    C_8611a0_2* m0;
};
struct C_8611a0_7 {
    unsigned char m0;
};
void lib_placedv_12(void*, void*, void*, unsigned) __asm__("placedv:12");
unsigned C_8611a0::f_8611a0(C_8611a0_6* x1) {
    C_8611a0_1* x0_3;
    C_8611a0_2* x10_1;
    C_8611a0_3* x11_1;
    C_8611a0_3* x11_2;
    C_8611a0_1* x12_3;
    C_8611a0_4* x20_1;
    unsigned long x8_3;
    C_8611a0_3* x8_6;
    C_8611a0_3* x9_1;
    C_8611a0_1* x9_5;
    C_8611a0_5 fr8;
    x20_1 = m8;
    x11_1 = x20_1->m210.m0;
    x9_1 = x20_1->m218;
    x8_3 = m10->m0;
    if (x11_1 == x9_1) {
        goto L861200;
    }
n1:;
    x10_1 = x1->m0;
    if (x11_1->m0->m1a8 == x10_1) {
        goto L861200;
    }
n2:;
    x11_2 = x11_1 + 1;
L8611e4:;
    if (x9_1 == x11_2) {
        goto L861228;
    }
n3:;
    x12_3 = x11_2->m0;
    x11_2 = x11_2 + 1;
    if (x12_3->m1a8 != x10_1) {
        goto L8611e4;
    }
n4:;
    x11_1 = x11_2 - 1;
L861200:;
    if (x11_1 == x9_1) {
        goto L861228;
    }
L861208:;
    x1->m0->mc0 = 1;
    return 0;
L861228:;
    put<12, unsigned long, unsigned>(&fr8, x20_1, (unsigned long)x1, (unsigned)x8_3 != 0);
    x8_6 = x20_1->m218;
    if (x8_6 >= *(__typeof__(x8_6)*)&x20_1->m220) {
        goto L86128c;
    }
n6:;
    x9_5 = fr8.m0;
    fr8.m0 = nullptr;
    x8_6->m0 = x9_5;
    x20_1->m218 = x20_1->m218 + 1;
L861270:;
    x0_3 = fr8.m0;
    fr8.m0 = nullptr;
    if (!x0_3) {
        goto L861208;
    }
n7:;
    x0_3->v1();
    goto L861208;
L86128c:;
    {
    auto c3_ = [&]() INLINE {
        C_8611a0_1* x0_6e = fr8.m0;
        fr8.m0 = nullptr;
        if (x0_6e) {
            x0_6e->v1();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x20_1->m210.sub_085fc20(&fr8);
    c3.on = false;
    }
    goto L861270;
}
}

namespace at_861620 {
struct C_861620;
struct C_861620_1;
struct C_861620 {
    void f_861620() noexcept;
    char _0[0x400];
    C_861620_1* m400;
    void* m408;
};
struct C_861620_1 {
    void sub_082a7c0() noexcept;
};
void C_861620::f_861620() noexcept {
    C_861620_1* x0_1 = m400;
    if (x0_1) {
        x0_1->sub_082a7c0();
        C_861620_1* x0_2 = m400;
        m400 = nullptr;
        if (x0_2) {
            ((void (*)(unsigned long))m408)((unsigned long)x0_2);
        }
    }
}
}

namespace at_861670 {
struct C_861670;
struct C_861670_1;
struct C_861670 {
    void f_861670() noexcept;
    char _0[0x10];
    unsigned long m10;
    int m18;
    char _1c[0x4];
    unsigned m20;
};
struct C_861670_1 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_861670_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
void C_861670::f_861670() noexcept {
    C_861670_1* x0_2;
    unsigned long x8_3;
    if (m20 + 7 < 8) {
        return;
    }
    x8_3 = 0;
    do {
        if ((long)x8_3 < (long)m18) {
            *(unsigned char*)((char*)m10 + x8_3) = 0;
            x8_3 = x8_3 + 1;
            if (x8_3 >= (unsigned long)(m20 + 7 >> 3)) {
                return;
            }
            continue;
        }
        break;
    } while (1);
    x0_2 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16d2cb5);
    cw.on = false;
    x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_861b10 {
struct C_861b10_0;
struct C_861b10_1;
struct C_861b10_2;
struct C_861b10_0 {
    void sub_0861da0(void*);
};
struct C_861b10_1 {
    void sub_0861bb0(void*, void*, void*, void*);
    C_861b10_0* m0;
    Owner* m8;
};
struct C_861b10_2 {
    C_861b10_0* m0;
    Owner* m8;
};
void f_861b10(C_861b10_2* __restrict x0, void* x1, void* x2, void* x3, void* x4, void* x5) {
    C_861b10_0* x20_1;
    Owner* x8_1;
    C_861b10_1 fr0;
    fr0.sub_0861bb0(x2, x3, x4, x5);
    x20_1 = fr0.m0;
    {
    auto c2_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x20_1->sub_0861da0(x1);
    c2.on = false;
    }
    x8_1 = fr0.m8;
    x0->m0 = x20_1;
    x0->m8 = x8_1;
}
}

namespace at_862d80 {
struct C_862d80_4;
struct C_862d80;
struct C_862d80_1;
struct C_862d80_2;
struct C_862d80_3;
struct C_862d80_4 {
    void sub_0862e50(void*);
};
struct C_862d80 {
    void sub_0863570(void*, void*, void*);
    void f_862d80(void* x1, C_862d80_3* x2, void* x3, void* x4);
    char _0[0x18];
    C_862d80_4 m18;
};
struct C_862d80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_862d80_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_862d80_1* m20;
    char _28[0x8];
};
struct C_862d80_3 {
    void* m0;
};
extern char data_1bc4018;
void C_862d80::f_862d80(void* x1, C_862d80_3* x2, void* x3, void* x4) {
    C_862d80_1* x0_3p;
    void* x8_1;
    C_862d80_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1bc4018;
    fr0.m20 = (C_862d80_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_862d80_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0863570(&fr0, x3, x4);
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
}
}

namespace at_863570 {
struct C_863570_4;
struct C_863570;
struct C_863570_1;
struct C_863570_2;
struct C_863570_3;
struct C_863570_4 {
    void sub_0862e50(void*);
};
struct C_863570 {
    void sub_0863630(void*, void*);
    void f_863570(void* x1, C_863570_3* x2, void* x3);
    char _0[0x18];
    C_863570_4 m18;
};
struct C_863570_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_863570_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_863570_1* m20;
    char _28[0x8];
};
struct C_863570_3 {
    void* m0;
};
extern char data_1bc4060;
void C_863570::f_863570(void* x1, C_863570_3* x2, void* x3) {
    C_863570_1* x0_3p;
    void* x8_1;
    C_863570_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1bc4060;
    fr0.m20 = (C_863570_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_863570_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0863630(&fr0, x3);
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
}
}

namespace at_863630 {
struct C_863630_4;
struct C_863630;
struct C_863630_1;
struct C_863630_2;
struct C_863630_3;
struct C_863630_4 {
    void sub_0862e50(void*);
};
struct C_863630 {
    void f_863630(void* x1, C_863630_3* x2);
    char _0[0x18];
    C_863630_4 m18;
};
struct C_863630_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_863630_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_863630_1* m20;
    char _28[0x8];
};
struct C_863630_3 {
    void* m0;
};
extern char data_1bc40a8;
void C_863630::f_863630(void* x1, C_863630_3* x2) {
    C_863630_1* x0_3p;
    void* x8_1;
    C_863630_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1bc40a8;
    fr0.m20 = (C_863630_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_863630_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m18.sub_0862e50(&fr0);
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
}
}

namespace at_863790 {
struct C_863790;
struct C_863790_1;
struct C_863790 {
    Ret f_863790();
    char _0[0x8];
    C_863790_1* m8;
};
struct C_863790_1 {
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
    virtual Ret v18();
};
Ret C_863790::f_863790() {
    return m8->v18();
}
}

namespace at_863c10 {
struct C_863c10;
struct C_863c10_1;
struct C_863c10 {
    Ret f_863c10();
    char _0[0x8];
    C_863c10_1* m8;
};
struct C_863c10_1 {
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
    virtual Ret v13(unsigned);
};
Ret C_863c10::f_863c10() {
    return m8->v13(1);
}
}

namespace at_864230 {
struct C_864230_2;
struct C_864230;
struct C_864230_1;
struct C_864230_3;
struct C_864230_2 {
    void sub_08627c0();
    void* m0;
};
struct C_864230 {
    void f_864230();
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_864230_2 m18;
    C_864230_1* m20;
    C_864230_1* m28;
    char _30[0x18];
    void* m48;
    void* m50;
    void* m58;
    char _60[0x8];
    C_864230_3* m68;
    char _70[0x10];
    std::__1::recursive_mutex m80;
};
struct C_864230_1 {
    void* m0;
};
struct C_864230_3 {
    void sub_00b0b60();
};
void lib_backBy8(void*, void*) __asm__("backBy8");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3fe8;
void C_864230::f_864230() {
    m0 = &data_1bc3fe8;
    m48 = &data_1b59608;
    m80.~recursive_mutex();
    m68->sub_00b0b60();
    m48 = &data_1b59650;
    m50 = &data_1b59698;
    m58 = nullptr;
    m18.sub_08627c0();
    C_864230_1* x21_1 = m20;
    C_864230_1* x22_1 = m28;
    if (x21_1 != x22_1) {
        do {
            void* x0_4 = x21_1->m0;
            x21_1 = x21_1 + 1;
            ::operator delete(x0_4);
        } while (x22_1 != x21_1);
        backBy8(&m28, m20);
    }
    void* x0_5 = m18.m0;
    if (x0_5) {
        ::operator delete(x0_5);
    }
    Owner* x0_6 = m10;
    if (!x0_6) {
        return;
    }
    x0_6->__release_weak();
}
}

namespace at_864310 {
struct C_864310_2;
struct C_864310;
struct C_864310_1;
struct C_864310_3;
struct C_864310_2 {
    void sub_08627c0();
    void* m0;
};
struct C_864310 {
    void f_864310();
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_864310_2 m18;
    C_864310_1* m20;
    C_864310_1* m28;
    char _30[0x18];
    void* m48;
    void* m50;
    void* m58;
    char _60[0x8];
    C_864310_3* m68;
    char _70[0x10];
    std::__1::recursive_mutex m80;
};
struct C_864310_1 {
    void* m0;
};
struct C_864310_3 {
    void sub_00b0b60();
};
void lib_backBy8(void*, void*) __asm__("backBy8");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3fe8;
void C_864310::f_864310() {
    m0 = &data_1bc3fe8;
    m48 = &data_1b59608;
    m80.~recursive_mutex();
    m68->sub_00b0b60();
    m48 = &data_1b59650;
    m50 = &data_1b59698;
    m58 = nullptr;
    m18.sub_08627c0();
    C_864310_1* x21_1 = m20;
    C_864310_1* x22_1 = m28;
    if (x21_1 != x22_1) {
        do {
            void* x0_4 = x21_1->m0;
            x21_1 = x21_1 + 1;
            ::operator delete(x0_4);
        } while (x22_1 != x21_1);
        backBy8(&m28, m20);
    }
    void* x0_5 = m18.m0;
    if (x0_5) {
        ::operator delete(x0_5);
    }
    Owner* x0_6 = m10;
    if (x0_6) {
        x0_6->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_8643f0 {
struct C_8643f0 {
    unsigned long f_8643f0();
    char _0[0x78];
    unsigned m78;
};
unsigned long C_8643f0::f_8643f0() {
    return (unsigned long)(__atomic_load_n(&m78, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_864410 {
struct C_864410_2;
struct C_864410;
struct C_864410_1;
struct C_864410_3;
struct C_864410_2 {
    void sub_08627c0();
    void* m0;
};
struct C_864410 {
    void f_864410();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    C_864410_2 m30;
    C_864410_1* m38;
    C_864410_1* m40;
    char _48[0x18];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_864410_3* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_864410_1 {
    void* m0;
};
struct C_864410_3 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_backBy8(void*, void*) __asm__("backBy8");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3fb0;
extern char data_1bc3fe8;
void C_864410::f_864410() {
    m0 = &data_1bc3fb0;
    m18 = &data_1bc3fe8;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    m30.sub_08627c0();
    C_864410_1* x21_1 = m38;
    C_864410_1* x22_1 = m40;
    if (x21_1 != x22_1) {
        do {
            void* x0_4 = x21_1->m0;
            x21_1 = x21_1 + 1;
            ::operator delete(x0_4);
        } while (x22_1 != x21_1);
        backBy8(&m40, m38);
    }
    void* x0_5 = m30.m0;
    if (x0_5) {
        ::operator delete(x0_5);
    }
    Owner* x0_6 = m28;
    if (x0_6) {
        x0_6->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_864520 {
struct C_864520_2;
struct C_864520;
struct C_864520_1;
struct C_864520_3;
struct C_864520_2 {
    void sub_08627c0();
    void* m0;
};
struct C_864520 {
    void f_864520();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    Owner* m28;
    C_864520_2 m30;
    C_864520_1* m38;
    C_864520_1* m40;
    char _48[0x18];
    void* m60;
    void* m68;
    void* m70;
    char _78[0x8];
    C_864520_3* m80;
    char _88[0x10];
    std::__1::recursive_mutex m98;
};
struct C_864520_1 {
    void* m0;
};
struct C_864520_3 {
    void sub_00b0b60();
};
void lib_backBy8(void*, void*) __asm__("backBy8");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3fe8;
void C_864520::f_864520() {
    m18 = &data_1bc3fe8;
    m60 = &data_1b59608;
    m98.~recursive_mutex();
    m80->sub_00b0b60();
    m60 = &data_1b59650;
    m68 = &data_1b59698;
    m70 = nullptr;
    m30.sub_08627c0();
    C_864520_1* x21_1 = m38;
    C_864520_1* x22_1 = m40;
    if (x21_1 != x22_1) {
        C_864520_1* x21_2 = x21_1 + 1;
        ::operator delete(x21_1->m0);
        if (x21_2 != x22_1) {
            do {
                void* x0_5 = x21_2->m0;
                x21_2 = x21_2 + 1;
                ::operator delete(x0_5);
            } while (x22_1 != x21_2);
        }
        backBy8(&m40, m38);
    }
    void* x0_6 = m30.m0;
    if (x0_6) {
        ::operator delete(x0_6);
    }
    Owner* x0_7 = m28;
    if (!x0_7) {
        return;
    }
    x0_7->__release_weak();
}
}

namespace at_8646b0 {
struct C_8646b0;
struct C_8646b0_1;
struct C_8646b0 {
    Ret f_8646b0();
    char _0[0x8];
    C_8646b0_1* m8;
};
struct C_8646b0_1 {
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
    virtual Ret v15();
};
Ret C_8646b0::f_8646b0() {
    return m8->v15();
}
}

namespace at_864ce0 {
struct C_864ce0;
struct C_864ce0_1;
struct C_864ce0 {
    void f_864ce0();
    char _0[0x8];
    void* m8;
};
struct C_864ce0_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_18(void*, void*) __asm__("placedv:18");
void C_864ce0::f_864ce0() {
    C_864ce0_1 fr0;
    put<18>(&fr0, m8);
    Owner* x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_865d10 {
struct C_865d10_0;
struct C_865d10_1;
struct C_865d10_0 {
    C_865d10_1* m0;
};
struct C_865d10_1 {
    void* m0;
};
void* f_865d10(void* x0, C_865d10_0* x1) {
    return x1->m0->m0;
}
}

namespace at_865db0 {
struct C_865db0;
struct C_865db0_1;
struct C_865db0_2;
struct C_865db0_3;
struct C_865db0_4;
struct C_865db0 {
    void* f_865db0(unsigned p1);
    char _0[0x210];
    C_865db0_3* m210;
    C_865db0_3* m218;
};
struct C_865db0_1 {
    char _0[0x1a8];
    C_865db0_4* m1a8;
    C_865db0_2* m1b0;
};
struct C_865db0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_865db0_3 {
    C_865db0_1* m0;
};
struct C_865db0_4 {
    char _0[0x60];
    unsigned m60;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void* C_865db0::f_865db0(unsigned p1) {
    C_865db0_1* x0_1;
    C_865db0_2* x21_1;
    C_865db0_3* x22_1;
    C_865db0_3* x23_1;
    unsigned x24_1;
    C_865db0_4* x8_1;
    C_865db0_1* x9_1;
    x22_1 = m210;
    x23_1 = m218;
    if (x22_1 == x23_1) {
        goto L865e74;
    }
L865ddc:;
    x9_1 = x22_1->m0;
    x8_1 = x9_1->m1a8;
    x21_1 = x9_1->m1b0;
    if (!x21_1) {
        goto L865e7c;
    }
n2:;
    ((Owner*)x21_1)->__add_shared();
    x24_1 = x8_1->m60;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L865e40;
    }
n3:;
    if (x24_1 != p1) {
        goto L865e60;
    }
L865e1c:;
    if (m218 == x22_1) {
        goto L865e74;
    }
n5:;
    x0_1 = x22_1->m0;
L865e2c:;
    return x0_1;
L865e40:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (x24_1 == p1) {
        goto L865e1c;
    }
L865e60:;
    x22_1 = x22_1 + 1;
    if (x22_1 != x23_1) {
        goto L865ddc;
    }
n7:;
    x22_1 = x23_1;
    goto L865e1c;
L865e74:;
    x0_1 = nullptr;
    goto L865e2c;
L865e7c:;
    if (x8_1->m60 == p1) {
        goto L865e1c;
    }
    goto L865e60;
}
}

namespace at_866860 {
struct C_866860;
struct C_866860_1;
struct C_866860_2;
struct C_866860_3;
struct C_866860_4;
struct C_866860 {
    unsigned f_866860();
    C_866860_4* m0;
    Owner* m8;
    unsigned m10;
};
struct C_866860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_866860_2 {
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x222];
    unsigned m240;
};
struct C_866860_3 {
    C_866860_2* m0;
};
struct C_866860_4 {
    char _0[0x210];
    C_866860_3* m210;
    C_866860_3* m218;
    char _220[0x1d8];
    unsigned char m3f8;
};
unsigned C_866860::f_866860() {
    Owner* x0_1;
    C_866860_1* x0_2;
    unsigned x10_1;
    C_866860_2* x11_1;
    unsigned x20_2;
    C_866860_3* x8_2;
    C_866860_4* x9_1;
    C_866860_3* x9_2;
    x0_1 = m8;
    if (!x0_1) {
        goto L86690c;
    }
n1:;
    x0_2 = (C_866860_1*)x0_1->lock();
    if (!x0_2) {
        goto L86690c;
    }
n2:;
    x9_1 = m0;
    if (!x9_1 || x9_1->m3f8 != 1) {
        goto L8668d4;
    }
n4:;
    x8_2 = x9_1->m210;
    x9_2 = x9_1->m218;
    if (x8_2 == x9_2) {
        goto L8668d4;
    }
n5:;
    x10_1 = m10;
L8668ac:;
    x11_1 = x8_2->m0;
    if (x11_1->m240 == x10_1 && x11_1->m1d < 4) {
        goto L866920;
    }
L8668c8:;
    x8_2 = x8_2 + 1;
    if (x9_2 != x8_2) {
        goto L8668ac;
    }
L8668d4:;
    x20_2 = 1;
L8668d8:;
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L866910;
    }
n9:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    goto L866910;
L86690c:;
    x20_2 = 1;
L866910:;
    return x20_2;
L866920:;
    x20_2 = 0;
    goto L8668d8;
}
}

namespace at_866f90 {
struct C_866f90_0;
struct C_866f90_1;
struct C_866f90_0 {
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
    virtual void v10(void*);
    char _8[0x38];
    unsigned m40;
};
struct C_866f90_1 {
    C_866f90_0* m0;
};
unsigned long f_866f90(void* x0, C_866f90_1* x1) noexcept {
    C_866f90_0* x0_1 = x1->m0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 4;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10(x1);
    }
    return 1;
}
}

namespace at_867280 {
struct C_867280_0 {
    C_867280_0() {}
    C_867280_0(const C_867280_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e1995;
C_867280_0 f_867280() {
    C_867280_0 result;
    result.m0 = &data_16e1995;
    result.m8 = 4;
    return result;
}
}

namespace at_867950 {
struct C_867950_0;
struct C_867950_1;
struct C_867950_2;
struct C_867950_0 {
    void sub_0861da0(void*);
};
struct C_867950_1 {
    void sub_08679f0(void*, void*);
    C_867950_0* m0;
    Owner* m8;
};
struct C_867950_2 {
    C_867950_0* m0;
    Owner* m8;
};
void f_867950(C_867950_2* __restrict x0, void* x1, void* x2, void* x3) {
    C_867950_0* x20_1;
    Owner* x8_1;
    C_867950_1 fr0;
    fr0.sub_08679f0(x2, x3);
    x20_1 = fr0.m0;
    {
    auto c2_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x20_1->sub_0861da0(x1);
    c2.on = false;
    }
    x8_1 = fr0.m8;
    x0->m0 = x20_1;
    x0->m8 = x8_1;
}
}

namespace at_867df0 {
struct C_867df0_4;
struct C_867df0;
struct C_867df0_1;
struct C_867df0_2;
struct C_867df0_3;
struct C_867df0_4 {
    void sub_0862e50(void*);
};
struct C_867df0 {
    void f_867df0(void* x1, C_867df0_3* x2);
    char _0[0x18];
    C_867df0_4 m18;
};
struct C_867df0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_867df0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_867df0_1* m20;
    char _28[0x8];
};
struct C_867df0_3 {
    void* m0;
};
extern char data_1bc43b0;
void C_867df0::f_867df0(void* x1, C_867df0_3* x2) {
    C_867df0_1* x0_3p;
    void* x8_1;
    C_867df0_2 fr0;
    m18.sub_0862e50(x1);
    x8_1 = x2->m0;
    fr0.m0 = &data_1bc43b0;
    fr0.m20 = (C_867df0_1*)&fr0;
    fr0.m8 = x8_1;
    {
    auto c6_ = [&]() INLINE {
        C_867df0_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m18.sub_0862e50(&fr0);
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
}
}

namespace at_86b030 {
struct C_86b030;
struct C_86b030_1;
struct C_86b030_2;
struct C_86b030_3;
struct C_86b030_4;
struct C_86b030_5;
struct C_86b030_6;
struct C_86b030_7;
struct C_86b030_8;
struct C_86b030 {
    void f_86b030(C_86b030_7* x1, C_86b030_8* x2, void* x3);
    C_86b030_3* m0;
    C_86b030_2* m8;
};
struct C_86b030_1 {
    void* m0;
    char _8[0x7b];
    unsigned char m83;
};
struct C_86b030_2 {
    void sub_086b200() noexcept;
};
struct C_86b030_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
    virtual void v8();
    virtual void v9();
};
struct C_86b030_4 {
    void sub_086b300(void*, void*);
    C_86b030_3* m0;
    C_86b030_2* m8;
};
struct C_86b030_5 {
    C_86b030_3* m0;
    C_86b030_2* m8;
};
struct C_86b030_6 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
};
struct C_86b030_7 {
    unsigned m0;
};
struct C_86b030_8 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void sub_082ae90(unsigned, void*, void*);
extern char data_16d0780;
extern char data_1b74968;
extern char data_1bc24f8;
extern char data_1bc2550;
void C_86b030::f_86b030(C_86b030_7* x1, C_86b030_8* x2, void* x3) {
    C_86b030_1* x0_2;
    unsigned x0_6;
    C_86b030_2* x0_8;
    C_86b030_3* x22_2;
    C_86b030_2* x22_3;
    C_86b030_3* x8_16;
    C_86b030_2* x9_4;
    C_86b030_4 fr30;
    C_86b030_5 fr20;
    C_86b030_6 fr0;
    x0_2 = (C_86b030_1*)::operator new(136);
    x0_2->m0 = &data_1b74968;
    {
    auto c16_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c16_)> c16{c16_, true};
    sub_082ae90((unsigned)(unsigned long)x0_2, &data_1bc24f8, x3);
    c16.on = false;
    }
    x0_2->m0 = &data_1bc2550;
    *(unsigned short*)((char*)x0_2 + 129) = 0;
    x0_2->m83 = 0;
    fr30.sub_086b300(x0_2, x1);
    x22_2 = fr30.m0;
    if (x22_2) {
        {
        auto c17_ = [&]() INLINE {
            fr30.m8->sub_086b200();
        };
        Guard<decltype(c17_)> c17{c17_, true};
        x22_2->v9();
        c17.on = false;
        }
        x0_6 = x22_2->v7();
        fr20.m0 = x22_2;
        x22_3 = fr30.m8;
        fr20.m8 = x22_3;
        if (x22_3) {
            ((Owner*)x22_3)->__add_shared();
        }
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.m10 = &data_16d0780;
        fr0.m18 = 26;
        {
        auto c18_ = [&]() INLINE {
            if (x22_3) {
                ((Owner*)x22_3)->__release_shared();
            }
            fr30.m8->sub_086b200();
        };
        Guard<decltype(c18_)> c18{c18_, true};
        x2->sub_0fcffd0(&fr20, x0_6, &fr0);
        c18.on = false;
        }
        if (x22_3) {
            ((Owner*)x22_3)->__release_shared();
        }
        x1->m0 = x1->m0 + 1;
        x8_16 = fr30.m0;
        x9_4 = fr30.m8;
        x0_8 = nullptr;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        m0 = x8_16;
        m8 = x9_4;
    } else {
        x0_8 = fr30.m8;
        m0 = nullptr;
        m8 = nullptr;
    }
    x0_8->sub_086b200();
}
}

namespace at_86d730 {
struct C_86d730;
struct C_86d730_2;
struct C_86d730_1;
struct C_86d730 {
    void f_86d730();
    char _0[0x8];
    C_86d730_1* m8;
};
struct C_86d730_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_86d730_1 {
    char _0[0x8];
    C_86d730_2 m8;
};
void C_86d730::f_86d730() {
    if ((int)__atomic_fetch_sub((unsigned*)((char*)m8 + 96), 1, __ATOMIC_ACQ_REL) <= 1) {
        itself(m8->m8).v6();
        return;
    }
}
}

namespace at_86dcf0 {
struct C_86dcf0;
struct C_86dcf0_1;
struct C_86dcf0 {
    void f_86dcf0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_86dcf0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_86dcf0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1bc4718;
void C_86dcf0::f_86dcf0() {
    m0 = &data_1bc4718;
    m18 = &data_1b5b5d0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

}
// family 0x0860860 _ZN3per9at_8608608f_860860EPvPNS0_10C_860860_0E
// family 0x0860eb0 _ZN3per9at_860eb08f_860eb0EPvPNS0_10C_860eb0_0E
// family 0x0860f60 _ZN3per9at_860f608C_860f608f_860f60EPNS0_10C_860f60_6E
// family 0x08611a0 _ZN3per9at_8611a08C_8611a08f_8611a0EPNS0_10C_8611a0_6E
// family 0x0861620 _ZN3per9at_8616208C_8616208f_861620Ev
// family 0x0861670 _ZN3per9at_8616708C_8616708f_861670Ev
// family 0x0861b10 _ZN3per9at_861b108f_861b10EPNS0_10C_861b10_2EPvS3_S3_S3_S3_
// family 0x0862d80 _ZN3per9at_862d808C_862d808f_862d80EPvPNS0_10C_862d80_3ES2_S2_
// family 0x0863570 _ZN3per9at_8635708C_8635708f_863570EPvPNS0_10C_863570_3ES2_
// family 0x0863630 _ZN3per9at_8636308C_8636308f_863630EPvPNS0_10C_863630_3E
// family 0x0863790 _ZN3per9at_8637908C_8637908f_863790Ev
// family 0x0863c10 _ZN3per9at_863c108C_863c108f_863c10Ev
// family 0x0864230 _ZN3per9at_8642308C_8642308f_864230Ev
// family 0x0864310 _ZN3per9at_8643108C_8643108f_864310Ev
// family 0x08643f0 _ZN3per9at_8643f08C_8643f08f_8643f0Ev
// family 0x0864410 _ZN3per9at_8644108C_8644108f_864410Ev
// family 0x0864520 _ZN3per9at_8645208C_8645208f_864520Ev
// family 0x08646b0 _ZN3per9at_8646b08C_8646b08f_8646b0Ev
// family 0x0864ce0 _ZN3per9at_864ce08C_864ce08f_864ce0Ev
// family 0x0865d10 _ZN3per9at_865d108f_865d10EPvPNS0_10C_865d10_0E
// family 0x0865db0 _ZN3per9at_865db08C_865db08f_865db0Ej
// family 0x0866860 _ZN3per9at_8668608C_8668608f_866860Ev
// family 0x0866f90 _ZN3per9at_866f908f_866f90EPvPNS0_10C_866f90_1E
// family 0x0867280 _ZN3per9at_8672808f_867280Ev
// family 0x0867950 _ZN3per9at_8679508f_867950EPNS0_10C_867950_2EPvS3_S3_
// family 0x0867df0 _ZN3per9at_867df08C_867df08f_867df0EPvPNS0_10C_867df0_3E
// family 0x086b030 _ZN3per9at_86b0308C_86b0308f_86b030EPNS0_10C_86b030_7EPNS0_10C_86b030_8EPv
// family 0x086d730 _ZN3per9at_86d7308C_86d7308f_86d730Ev
// family 0x086dcf0 _ZN3per9at_86dcf08C_86dcf08f_86dcf0Ev
