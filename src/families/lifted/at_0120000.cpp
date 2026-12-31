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
#include "actor/length.h"
#include "actor/holds.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; ~recursive_mutex(); };
IMPORT void* __next_prime(unsigned long);
}}

namespace per {
namespace at_1204d0 {
struct C_1204d0;
struct C_1204d0_1;
struct C_1204d0 {
    unsigned f_1204d0();
    char _0[0x8];
    C_1204d0_1* m8;
    void* m10;
};
struct C_1204d0_1 {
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
unsigned C_1204d0::f_1204d0() {
    C_1204d0_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return 0;
    }
    return m8->v22();
}
}

namespace at_120c30 {
struct C_120c30 {
    void sub_0120d20(unsigned long);
    void f_120c30(unsigned long x1);
    char _0[0x8];
    unsigned long m8;
    char _10[0x8];
    unsigned long m18;
    float m20;
};
void C_120c30::f_120c30(unsigned long x1) {
    C_120c30* x0_3;
    unsigned long x0_5;
    unsigned long x1_1;
    unsigned long x20_1;
    bool x8_2;
    unsigned long x8_1 = x1 - 1;
    if (x8_1 != 0) {
        x20_1 = x1;
        if ((x8_1 & x1) != 0) {
            x20_1 = (unsigned long)std::__1::__next_prime(x20_1);
        }
    } else {
        x20_1 = 2;
    }
    unsigned long x21_1 = m8;
    unsigned long t4 = x20_1;
    if (t4 > x21_1) {
        x0_3 = this;
        x1_1 = x20_1;
        x0_3->sub_0120d20(x1_1);
        return;
    }
    if (t4 >= x21_1) {
        return;
    }
    if (x21_1 >= 3) {
        x8_2 = (x21_1 - 1 & x21_1) == 0;
    } else {
        x8_2 = 0;
    }
    unsigned long x0_4 = (unsigned long)__builtin_ceilf((float)m18 / m20);
    if (x8_2 != 0) {
        void* x8_3 = (void*)(x0_4 - 1);
        x0_5 = (x0_4 < 2 ? x0_4 : (unsigned long)(1ul << -(unsigned long)(x8_3 ? __builtin_clzl((unsigned long)x8_3) : 64)));
    } else {
        x0_5 = (unsigned long)std::__1::__next_prime(x0_4);
    }
    x1_1 = (x20_1 < x0_5 ? x0_5 : x20_1);
    if (x1_1 >= x21_1) {
        return;
    }
    x0_3 = this;
    x0_3->sub_0120d20(x1_1);
}
}

namespace at_121850 {
struct C_121850_2;
struct C_121850;
struct C_121850_1;
struct C_121850_2 {
};
struct C_121850 {
    void f_121850();
    char _0[0x150];
    C_121850_2 m150;
    char _151[0x1f];
    C_121850_1* m170;
};
struct C_121850_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_121850::f_121850() {
    void* x9_1 = &m150;
    C_121850_1* x0_1p = m170;
    m170 = nullptr;
    if ((void*)x9_1 == (void*)x0_1p) {
        x0_1p->v4();
        return;
    }
    if (x0_1p) {
        x0_1p->v5();
        return;
    }
}
}

namespace at_123140 {
struct C_123140;
struct C_123140_1;
struct C_123140_2;
struct C_123140_3;
struct C_123140 {
    unsigned f_123140(C_123140_3* x1);
    char _0[0x58];
    void* m58;
    C_123140_1* m60;
    char _68[0x248];
    unsigned char m2b0;
};
struct C_123140_1 {
    char _0[0x8];
    void* m8;
};
struct C_123140_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_123140_3 {
    void* m0;
    C_123140_1* m8;
};
unsigned C_123140::f_123140(C_123140_3* x1) {
    C_123140_1* x0_1;
    C_123140_2* x0_2;
    C_123140_1* x0_3;
    unsigned x21_1;
    void* x23_1;
    C_123140_1* x8_4;
    void* x9_2;
    x0_1 = m60;
    if (!x0_1 || (unsigned long)x0_1->m8 == 0xfffffffffffffffful) {
        goto L1231a8;
    }
n2:;
    x0_2 = (C_123140_2*)((Owner*)x0_1)->lock();
    if (!x0_2) {
        goto L1231a8;
    }
n3:;
    x23_1 = m58;
    x21_1 = x23_1 == x1->m0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L1231f4;
    }
n4:;
    if (x23_1) {
        goto L1231dc;
    }
L1231a8:;
    x9_2 = x1->m0;
    x8_4 = x1->m8;
    if (!x8_4) {
        goto L1231c4;
    }
n6:;
    ((Owner*)x8_4)->__add_weak();
L1231c4:;
    x0_3 = m60;
    m58 = x9_2;
    m60 = x8_4;
    if (!x0_3) {
        goto L1231d4;
    }
n7:;
    ((Owner*)x0_3)->__release_weak();
L1231d4:;
    x21_1 = 1;
    m2b0 = 0;
L1231dc:;
    return x21_1;
L1231f4:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L1231dc;
    }
    goto L1231a8;
}
}

namespace at_1238c0 {
struct Own;
struct C_1238c0;
struct C_1238c0_1;
struct C_1238c0_2;
struct C_1238c0_3;
struct C_1238c0_4;
struct C_1238c0_5;
struct C_1238c0 {
    void sub_0fac040();
    void f_1238c0();
    char _0[0x58];
    C_1238c0_3* m58;
    void* m60;
    unsigned m68;
};
struct C_1238c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
};
struct C_1238c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1238c0_3 {
    char _0[0x158];
    C_1238c0_5* m158;
};
struct C_1238c0_4 {
    void* m0;
    C_1238c0* m8;
    char _10[0x10];
    C_1238c0_2* m20;
    char _28[0x8];
};
struct C_1238c0_5 {
    char _0[0xd8];
    C_1238c0_1* md8;
};
extern char data_1b5e3c8;
void C_1238c0::f_1238c0() {
    C_1238c0_1* x0_1;
    unsigned x0_2;
    C_1238c0_2* x0_3p;
    void* x20_1;
    C_1238c0_3* x8_1;
    x8_1 = m58;
    x20_1 = m60;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        sub_0fac040();
        return;
    }
    C_1238c0_4 fr0;
    fr0.m0 = &data_1b5e3c8;
    fr0.m8 = this;
    fr0.m20 = (C_1238c0_2*)&fr0;
    x0_1 = m58->m158->md8;
    {
    auto c4_ = [&]() INLINE {
        C_1238c0_2* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2 = x0_1->v4(&fr0);
    c4.on = false;
    }
    m68 = x0_2;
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

namespace at_123fa0 {
struct C_123fa0;
struct C_123fa0_1;
struct C_123fa0_2;
struct C_123fa0_3;
struct C_123fa0_4;
struct C_123fa0_5;
struct C_123fa0_6;
struct C_123fa0_7;
struct C_123fa0_8;
struct C_123fa0 {
    void f_123fa0(C_123fa0_5* x1, C_123fa0_6* x2);
    char _0[0x8];
    C_123fa0_2* m8;
};
struct C_123fa0_1 {
    V4 m0;
};
struct C_123fa0_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x28];
    float m6c;
    char _70[0x20];
    C_123fa0_3* m90;
};
struct C_123fa0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_123fa0_4 {
    void* m0;
};
struct C_123fa0_5 {
    C_123fa0_7* m0;
    char _8[0x18];
    V4 m20;
    char _30[0x10];
    float m40;
};
struct C_123fa0_6 {
    unsigned char m0;
};
struct C_123fa0_7 {
    char _0[0x158];
    C_123fa0_8* m158;
};
struct C_123fa0_8 {
    unsigned sub_0d56800();
};
C_123fa0_4* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_123fa0::f_123fa0(C_123fa0_5* x1, C_123fa0_6* x2) {
    C_123fa0_2* x20_1 = m8;
    if ((x20_1->m40 & 1073741847) != 23 || x2->m0 == 0 || !x20_1->m90 || !(x1->m0->m158->sub_0d56800() >> 0 & 1)) {
        return;
    }
    C_123fa0_1 fr0;
    fr0.m0 = vMul(vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), x1->m20), vDup(vOne(x1->m40 * x20_1->m6c), 0));
    C_123fa0_3* x0_3 = x20_1->m90;
    if (x0_3) {
        x0_3->v6(&fr0);
        return;
    }
    C_123fa0_4* x0_5 = lib___cxa_allocate_exception(8);
    x0_5->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_5, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_124940 {
struct C_124940 {
    void f_124940();
    char _0[0x58];
    unsigned m58;
    char _5c[0x38];
    unsigned char m94;
};
void C_124940::f_124940() {
    m58 = 0;
    m94 = 0;
}
}

namespace at_125110 {
struct C_125110;
struct C_125110_1;
struct C_125110_2;
struct C_125110 {
    C_125110_2 f_125110();
    char _0[0x8];
    C_125110_1* m8;
};
struct C_125110_1 {
    void sub_0125180();
    char _0[0x40];
    unsigned m40;
    char _44[0x14];
    unsigned m58;
    char _5c[0x38];
    unsigned short m94;
};
struct C_125110_2 {
    C_125110_2() {}
    C_125110_2(const C_125110_2&);
    void* m0;
};
unsigned sub_002b3c0();
C_125110_2 C_125110::f_125110() {
    C_125110_1* x20_1;
    C_125110_2 result;
    x20_1 = m8;
    if ((x20_1->m40 & 1073742103) != 279) {
        goto L12514c;
    }
n1:;
    if (*(unsigned char*)((char*)x20_1 + 149) != 0) {
        goto L12515c;
    }
n2:;
    if (sub_002b3c0() >> 0 & 1) {
        goto L12516c;
    }
L12514c:;
    result.m0 = nullptr;
    return result;
L12515c:;
    x20_1->m58 = 0;
    x20_1->m94 = 0;
    if (!(sub_002b3c0() >> 0 & 1)) {
        goto L12514c;
    }
L12516c:;
    x20_1->sub_0125180();
    goto L12514c;
}
}

namespace at_125d10 {
struct Own;
struct C_125d10;
struct C_125d10_1;
struct C_125d10 {
    void f_125d10();
    char _0[0x8];
    void* m8;
};
struct C_125d10_1 {
    char _0[0x95];
    unsigned char m95;
};
void C_125d10::f_125d10() {
    std::shared_ptr<Item<Own, 0>> x21_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m8)->lock();
    C_125d10_1* x21_1 = (C_125d10_1*)x21_1_s.get();
    if (isAlive<Own, 0>(x21_1_s)) {
        x21_1->m95 = 1;
    }
}
}

namespace at_126f50 {
struct C_126f50_4;
struct C_126f50_3;
struct C_126f50;
struct C_126f50_1;
struct C_126f50_2;
struct C_126f50_4 {
};
struct C_126f50_3 {
};
struct C_126f50 {
    void f_126f50(C_126f50_1* x1, void* x2, C_126f50_2* x3, unsigned p4);
    char _0[0x58];
    unsigned short m58;
    unsigned short m5a;
    char _5c[0x4];
    C_126f50_3 m60;
    char _61[0x1f];
    C_126f50_4 m80;
};
struct C_126f50_1 {
    unsigned m0;
};
struct C_126f50_2 {
    unsigned sub_10c0780(void*, unsigned, void*);
    unsigned sub_10c0c80(void*, unsigned, void*);
};
void C_126f50::f_126f50(C_126f50_1* x1, void* x2, C_126f50_2* x3, unsigned p4) {
    unsigned x8_4;
    unsigned long x4 = p4;
    if (!(x3->sub_10c0c80(&m80, (unsigned)x4, x2) >> 0 & 1) || !(x3->sub_10c0780(&m60, (unsigned)x4, x2) >> 0 & 1)) {
        x8_4 = 0;
        m5a = 0;
    } else {
        m5a = x1->m0 >> 6 & 15;
        x8_4 = *(unsigned short*)x1 & 63;
    }
    m58 = x8_4;
}
}

namespace at_127950 {
struct C_127950;
struct C_127950_1;
struct C_127950 {
    void sub_0128150();
    void f_127950() noexcept;
    char _0[0xf8];
    C_127950_1* mf8;
    char _100[0x5c];
    unsigned m15c;
};
struct C_127950_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void C_127950::f_127950() noexcept {
    unsigned x1_1 = m15c;
    mf8->v5(x1_1);
    m15c = 0;
    sub_0128150();
}
}

namespace at_128610 {
struct C_128610_0;
struct C_128610_4;
struct C_128610_1;
struct C_128610_2;
struct C_128610_3;
struct C_128610_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_128610_4 {
};
struct C_128610_1 {
    C_128610_2* m0;
    C_128610_3* m8;
    char _10[0x20];
    C_128610_4 m30;
    char _31[0x1f];
    C_128610_0* m50;
};
struct C_128610_2 {
    void sub_0128610();
};
struct C_128610_3 {
    void sub_0128610();
};
void f_128610(C_128610_1* x0) {
    if (!x0) {
        return;
    }
    x0->m0->sub_0128610();
    x0->m8->sub_0128610();
    C_128610_0* x0_3p = x0->m50;
    if ((void*)&x0->m30 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    ::operator delete(x0);
}
}

namespace at_1286b0 {
struct C_1286b0;
struct C_1286b0_1;
struct C_1286b0 {
    void f_1286b0();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_1286b0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_1286b0_1 {
    void sub_0128610();
};
extern char data_1b5e6f8;
extern char data_1b5e710;
extern char data_1b5e758;
void C_1286b0::f_1286b0() {
    m0 = &data_1b5e710;
    m38.~recursive_mutex();
    m20->sub_0128610();
    m0 = &data_1b5e758;
    m8 = &data_1b5e6f8;
    m10 = nullptr;
}
}

namespace at_128700 {
struct C_128700;
struct C_128700_1;
struct C_128700 {
    void f_128700();
    void* m0;
    char _8[0x18];
    C_128700_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_128700_1 {
    void sub_0128610();
};
extern char data_1b5e710;
void C_128700::f_128700() {
    m0 = &data_1b5e710;
    m38.~recursive_mutex();
    m20->sub_0128610();
    ::operator delete(this);
}
}

namespace at_128740 {
struct C_128740;
struct C_128740_1;
struct C_128740 {
    void f_128740();
    char _0[0x18];
    void* m18;
    C_128740_1* m20;
    void* m28;
    unsigned m30;
    char _34[0x4];
    std::__1::recursive_mutex m38;
};
struct C_128740_1 {
    void sub_0128610();
};
void C_128740::f_128740() {
    m38.lock();
    __atomic_store_n(&m30, 0, __ATOMIC_RELEASE);
    m20->sub_0128610();
    m20 = nullptr;
    m28 = nullptr;
    m18 = &m20;
    m38.unlock();
}
}

namespace at_128bb0 {
struct C_128bb0_0;
struct C_128bb0_1;
struct C_128bb0_2;
struct C_128bb0_3;
struct C_128bb0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_128bb0_1 {
    void* m0;
};
struct C_128bb0_2 {
    C_128bb0_3* m0;
};
struct C_128bb0_3 {
    char _0[0x30];
    void* m30;
};
C_128bb0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_128bb0(C_128bb0_2* x0, unsigned p1) {
    unsigned char frc_; C_128bb0_0& frc = *(C_128bb0_0*)&frc_;
    frc.m0 = p1;
    if (x0) {
        ((void (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc);
        return;
    }
    C_128bb0_1* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_129340 {
struct C_129340_2;
struct C_129340;
struct C_129340_1;
struct C_129340_3;
struct C_129340_2 {
};
struct C_129340 {
    void sub_003dfc0();
    void f_129340();
    void* m0;
    char _8[0x58];
    C_129340_2 m60;
    char _61[0x1f];
    C_129340_1* m80;
    char _88[0x20];
    void* ma8;
    void* mb0;
    void* mb8;
    char _c0[0x8];
    C_129340_3* mc8;
    char _d0[0x10];
    std::__1::recursive_mutex me0;
};
struct C_129340_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_129340_3 {
    void sub_0128610();
};
extern char data_1b5e650;
extern char data_1b5e6f8;
extern char data_1b5e710;
extern char data_1b5e758;
void C_129340::f_129340() {
    m0 = &data_1b5e650;
    ma8 = &data_1b5e710;
    me0.~recursive_mutex();
    mc8->sub_0128610();
    C_129340_1* x0_3p = m80;
    ma8 = &data_1b5e758;
    mb0 = &data_1b5e6f8;
    mb8 = nullptr;
    if ((void*)&m60 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    sub_003dfc0();
}
}

namespace at_129530 {
struct C_129530 {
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
    virtual float v18();
    void f_129530();
    char _8[0x9c];
    float ma4;
};
void C_129530::f_129530() {
    ma4 = v18();
}
}

namespace at_1295b0 {
struct C_1295b0 {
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
    void f_1295b0();
};
void C_1295b0::f_1295b0() {
    v16(0);
}
}

namespace at_129ae0 {
struct C_129ae0;
struct C_129ae0_1;
struct C_129ae0_2;
struct C_129ae0 {
    void f_129ae0(unsigned p1);
    C_129ae0_1* m0;
    char _8[0x98];
    unsigned char ma0;
    char _a1[0x3];
    float ma4;
    C_129ae0_2* ma8;
};
struct C_129ae0_1 {
    char _0[0x90];
    void* m90;
};
struct C_129ae0_2 {
    char _0[0x30];
    void* m30;
};
void C_129ae0::f_129ae0(unsigned p1) {
    unsigned long x1 = p1;
    C_129ae0_1* x8_1 = m0;
    ma0 = (unsigned)x1;
    float s0_1 = ((float (*)(unsigned long, unsigned))x8_1->m90)((unsigned long)this, (unsigned)x1);
    C_129ae0_2* x8_3 = ma8;
    ma4 = s0_1;
    ((void (*)(unsigned long, unsigned))x8_3->m30)((unsigned long)&ma8, ma0);
}
}

namespace at_129b20 {
struct C_129b20;
struct C_129b20_1;
struct C_129b20_2;
struct C_129b20_3;
struct TC_129b20 {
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
struct C_129b20 {
    void f_129b20();
    C_129b20_3* m0;
    char _8[0x78];
    C_129b20_1* m80;
    char _88[0x18];
    unsigned char ma0;
    char _a1[0x3];
    float ma4;
};
struct C_129b20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6();
};
struct C_129b20_2 {
    float m0;
};
struct C_129b20_3 {
    char _0[0x80];
    void* m80;
};
extern C_129b20_2 data_1cc6e88;
void C_129b20::f_129b20() {
    unsigned x1_1a;
    void* x2_1a;
    C_129b20_1* x0_1 = m80;
    if (x0_1) {
        bool x0_2 = x0_1->v6();
        unsigned x8_3 = ma0;
        if (!x0_2) {
            if (x8_3 == 0) {
                return;
            }
            ((TC_129b20*)this)->v16(0);
            return;
        }
        if (x8_3 != 0) {
            float s0_1 = data_1cc6e88.m0;
            float s0_2 = ma4 - s0_1;
            ma4 = s0_2;
            if (s0_2 < 0.0f) {
                x1_1a = (x8_3 != 2 ? 2 : 1);
                x2_1a = m0->m80;
                ((void (*)(unsigned long, unsigned))x2_1a)((unsigned long)this, x1_1a);
                return;
            }
            return;
        }
        x2_1a = m0->m80;
        x1_1a = 2;
        ((void (*)(unsigned long, unsigned))x2_1a)((unsigned long)this, x1_1a);
        return;
    }
    if (ma0 != 0) {
        ((TC_129b20*)this)->v16(0);
        return;
    }
}
}

namespace at_129fe0 {
struct C_129fe0;
struct C_129fe0_1;
struct C_129fe0 {
    void f_129fe0();
    void* m0;
    char _8[0x18];
    C_129fe0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_129fe0_1 {
    void sub_0129ef0();
};
extern char data_1b5e890;
void C_129fe0::f_129fe0() {
    m0 = &data_1b5e890;
    m38.~recursive_mutex();
    m20->sub_0129ef0();
    ::operator delete(this);
}
}

namespace at_12ab80 {
struct C_12ab80;
struct C_12ab80_1;
struct C_12ab80 {
    void sub_00a9270();
    void f_12ab80();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    char _160[0x8];
    C_12ab80_1* m168;
    char _170[0x10];
    std::__1::recursive_mutex m180;
};
struct C_12ab80_1 {
    void sub_0129ef0();
};
extern char data_1b5e7e8;
extern char data_1b5e878;
extern char data_1b5e890;
extern char data_1b5e8d8;
void C_12ab80::f_12ab80() {
    m0 = &data_1b5e7e8;
    m148 = &data_1b5e890;
    m180.~recursive_mutex();
    m168->sub_0129ef0();
    m148 = &data_1b5e8d8;
    m150 = &data_1b5e878;
    m158 = nullptr;
    sub_00a9270();
}
}

namespace at_12abe0 {
struct C_12abe0;
struct C_12abe0_1;
struct C_12abe0 {
    void sub_00a9270();
    void f_12abe0();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    char _160[0x8];
    C_12abe0_1* m168;
    char _170[0x10];
    std::__1::recursive_mutex m180;
};
struct C_12abe0_1 {
    void sub_0129ef0();
};
extern char data_1b5e7e8;
extern char data_1b5e878;
extern char data_1b5e890;
extern char data_1b5e8d8;
void C_12abe0::f_12abe0() {
    m0 = &data_1b5e7e8;
    m148 = &data_1b5e890;
    m180.~recursive_mutex();
    m168->sub_0129ef0();
    m148 = &data_1b5e8d8;
    m150 = &data_1b5e878;
    m158 = nullptr;
    sub_00a9270();
    ::operator delete(this);
}
}

namespace at_12af60 {
struct C_12af60;
struct C_12af60_1;
struct C_12af60_2;
struct C_12af60_3;
struct C_12af60_4;
struct C_12af60 {
    void f_12af60() noexcept;
    char _0[0x160];
    void* m160;
    C_12af60_4* m168;
    void* m170;
    unsigned m178;
    char _17c[0x4];
    std::__1::recursive_mutex m180;
    char _181[0x23];
    unsigned m1a4;
};
struct C_12af60_1 {
    char _0[0x4b8];
    C_12af60_2* m4b8;
    Owner* m4c0;
};
struct C_12af60_2 {
    char _0[0x1c28];
    C_12af60_3* m1c28;
};
struct C_12af60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_12af60_4 {
    void sub_0129ef0() noexcept;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_12af60::f_12af60() noexcept {
    if (m1a4 != 0) {
        C_12af60_1* x20_1 = (C_12af60_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_12af60_2* x21_2 = x20_1->m4b8;
        Owner* x20_2 = x20_1->m4c0;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        HOLDS((unsigned long)x20_2);
        if (x22_1) {
            C_12af60_3* x0_1 = x21_2->m1c28;
            unsigned x1_1 = m1a4;
            x0_1->v5(x1_1);
        }
        m1a4 = 0;
    }
    m180.lock();
    __atomic_store_n(&m178, 0, __ATOMIC_RELEASE);
    m168->sub_0129ef0();
    m168 = nullptr;
    m170 = nullptr;
    m160 = &m168;
    m180.unlock();
}
}

namespace at_12b7d0 {
struct C_12b7d0;
struct C_12b7d0_1;
struct C_12b7d0 {
    void f_12b7d0(unsigned p1);
    C_12b7d0_1* m0;
    void* m8;
};
struct C_12b7d0_1 {
    void sub_012b890(unsigned);
};
void C_12b7d0::f_12b7d0(unsigned p1) {
    C_12b7d0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    m0->sub_012b890(p1);
}
}

namespace at_12b890 {
struct C_12b890_5;
struct C_12b890;
struct C_12b890_1;
struct C_12b890_2;
struct C_12b890_4;
struct C_12b890_3;
struct C_12b890_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_12b890 {
    void sub_0fb63e0();
    void f_12b890(unsigned p1);
    char _0[0x40];
    unsigned m40;
    char _44[0x6c];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
    char _e1[0x67];
    C_12b890_5 m148;
    char _150[0x50];
    float m1a0;
};
struct C_12b890_1 {
    char _0[0x4b8];
    C_12b890_2* m4b8;
    Owner* m4c0;
};
struct C_12b890_2 {
    char _0[0x80];
    C_12b890_3* m80;
};
struct C_12b890_4 {
    V4 m0;
};
struct C_12b890_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_12b890_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_12b890_4 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_12b890::f_12b890(unsigned p1) {
    V4 q0_2;
    float s0_71;
    float s1_3;
    C_12b890_1* x21_1;
    Owner* x21_2;
    C_12b890_2* x22_2;
    C_12b890_3* x22_3;
    C_12b890_4* x22_4;
    bool x23_1;
    if ((m40 & 1073741847) == 23) {
        x21_1 = (C_12b890_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x22_2 = x21_1->m4b8;
        x21_2 = x21_1->m4c0;
        if (x21_2) {
            x21_2->__add_shared();
            x21_2->__add_shared();
        }
        x23_1 = isAlive((const void*)x22_2);
        if (x21_2) {
            x21_2->__release_shared();
        }
        if (x23_1) {
            x22_3 = x22_2->m80;
            if (x22_3) {
                if (x22_3->me0 != 0) {
                    [&]() INLINE noexcept { x22_3->sub_0fb63e0(); }();
                }
                x22_4 = &x22_3->mb0;
            } else {
                x22_4 = &data_1cc6e10;
            }
            if (me0 != 0) {
                [&]() INLINE noexcept { sub_0fb63e0(); }();
            }
            q0_2 = vSub(x22_4->m0, mb0);
            s0_71 = vGet(vDot(q0_2, q0_2), 0);
            s1_3 = m1a0;
            if (s0_71 < s1_3 * s1_3) {
                {
                auto c10_ = [&]() INLINE {
                    if (x21_2) {
                        x21_2->__release_shared();
                    }
                };
                Guard<decltype(c10_)> c10{c10_, true};
                itself(m148).v6(p1);
                c10.on = false;
                }
            }
        }
        if (x21_2) {
            x21_2->__release_shared();
        }
    }
}
}

namespace at_12bc90 {
struct C_12bc90_4;
struct C_12bc90;
struct C_12bc90_1;
struct C_12bc90_2;
struct C_12bc90_3;
struct C_12bc90_4 {
};
struct C_12bc90 {
    void sub_00a9270();
    void f_12bc90();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    char _160[0x8];
    C_12bc90_2* m168;
    char _170[0x10];
    std::__1::recursive_mutex m180;
    char _181[0x1f];
    void* m1a0;
    void* m1a8;
    void* m1b0;
    char _1b8[0x8];
    C_12bc90_3* m1c0;
    char _1c8[0x10];
    std::__1::recursive_mutex m1d8;
    char _1d9[0x27];
    C_12bc90_4 m200;
    char _201[0x1f];
    C_12bc90_1* m220;
};
struct C_12bc90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_12bc90_2 {
    void sub_00b0b60();
};
struct C_12bc90_3 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5e968;
void C_12bc90::f_12bc90() {
    m0 = &data_1b5e968;
    void* x8_3 = &m200;
    C_12bc90_1* x0_1p = m220;
    if ((void*)x8_3 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m1a0 = &data_1b59608;
    m1d8.~recursive_mutex();
    m1c0->sub_00b0b60();
    m1a0 = &data_1b59650;
    m1a8 = &data_1b59698;
    m1b0 = nullptr;
    m148 = &data_1b59608;
    m180.~recursive_mutex();
    m168->sub_00b0b60();
    m148 = &data_1b59650;
    m150 = &data_1b59698;
    m158 = nullptr;
    sub_00a9270();
}
}

namespace at_12bd70 {
struct C_12bd70 {
    void f_12bd70();
    char _0[0x234];
    unsigned m234;
    unsigned char m238;
};
void C_12bd70::f_12bd70() {
    m234 = 0;
    m238 = 0;
}
}

namespace at_12c3f0 {
struct C_12c3f0_0;
struct C_12c3f0_1;
struct C_12c3f0_2;
struct C_12c3f0_6;
struct C_12c3f0_5;
struct C_12c3f0_3;
struct C_12c3f0_4;
struct C_12c3f0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_12c3f0_1 {
    void* m0;
};
struct C_12c3f0_2 {
    unsigned char m0;
};
struct C_12c3f0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_12c3f0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_12c3f0_3 {
    char _0[0x148];
    C_12c3f0_5 m148;
    char _150[0x50];
    C_12c3f0_6 m1a0;
    char _1a8[0x78];
    C_12c3f0_0* m220;
    char _228[0xc];
    float m234;
    unsigned char m238;
};
struct C_12c3f0_4 {
    float m0;
};
unsigned sub_012c4c0(unsigned);
C_12c3f0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
extern C_12c3f0_4 data_1cc6e88;
void f_12c3f0(C_12c3f0_3* x0) {
    C_12c3f0_0* x0_2;
    unsigned x0_3;
    C_12c3f0_1* x0_7;
    C_12c3f0_2* x20_1;
    unsigned x8_3;
    if (!(sub_012c4c0((unsigned)(unsigned long)x0) >> 0 & 1)) {
        goto L12c448;
    }
n1:;
    x0_2 = x0->m220;
    if (!x0_2) {
        goto L12c494;
    }
n2:;
    x0_3 = x0_2->v6();
    x8_3 = x0->m238;
    x20_1 = (C_12c3f0_2*)&x0->m238;
    if (!(x0_3 >> 0 & 1)) {
        goto L12c450;
    }
n3:;
    if (x8_3 == 0) {
        goto L12c478;
    }
n4:;
    x0->m234 = data_1cc6e88.m0 + x0->m234;
    x8_3 = 1;
    goto L12c468;
L12c448:;
    x8_3 = x0->m238;
    x20_1 = (C_12c3f0_2*)&x0->m238;
L12c450:;
    if (x8_3 == 0) {
        goto L12c468;
    }
n5:;
    itself(x0->m1a0).v6();
    x8_3 = 0;
L12c468:;
    x20_1->m0 = x8_3;
    return;
L12c478:;
    x0->m234 = 0;
    itself(x0->m148).v6();
    x8_3 = 1;
    goto L12c468;
L12c494:;
    x0_7 = lib___cxa_allocate_exception(8);
    x0_7->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_12dcb0 {
struct C_12dcb0;
struct C_12dcb0_1;
struct C_12dcb0_2;
struct C_12dcb0_3;
struct C_12dcb0 {
    unsigned f_12dcb0(C_12dcb0_3* x1);
    char _0[0x58];
    void* m58;
    C_12dcb0_1* m60;
};
struct C_12dcb0_1 {
    char _0[0x8];
    void* m8;
};
struct C_12dcb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_12dcb0_3 {
    void* m0;
    C_12dcb0_1* m8;
};
unsigned C_12dcb0::f_12dcb0(C_12dcb0_3* x1) {
    C_12dcb0_1* x0_1;
    C_12dcb0_2* x0_2;
    C_12dcb0_1* x0_3;
    unsigned x21_1;
    void* x23_1;
    C_12dcb0_1* x8_4;
    void* x9_2;
    x0_1 = m60;
    if (!x0_1 || (unsigned long)x0_1->m8 == 0xfffffffffffffffful) {
        goto L12dd18;
    }
n2:;
    x0_2 = (C_12dcb0_2*)((Owner*)x0_1)->lock();
    if (!x0_2) {
        goto L12dd18;
    }
n3:;
    x23_1 = m58;
    x21_1 = (void*)x23_1 == (void*)x1->m0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L12dd60;
    }
n4:;
    if (x23_1) {
        goto L12dd48;
    }
L12dd18:;
    x9_2 = x1->m0;
    x8_4 = x1->m8;
    if (!x8_4) {
        goto L12dd34;
    }
n6:;
    ((Owner*)x8_4)->__add_weak();
L12dd34:;
    x0_3 = m60;
    m58 = x9_2;
    m60 = x8_4;
    if (!x0_3) {
        goto L12dd44;
    }
n7:;
    ((Owner*)x0_3)->__release_weak();
L12dd44:;
    x21_1 = 1;
L12dd48:;
    return x21_1;
L12dd60:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L12dd48;
    }
    goto L12dd18;
}
}

namespace at_12dd80 {
struct C_12dd80_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_12dd80_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1702238;
extern char data_1b50ee0;
unsigned long f_12dd80(unsigned long x0) {
    C_12dd80_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)&data_1702238 + x0));
}
}

namespace at_12de80 {
struct C_12de80_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_12de80_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern char data_1cacdc8;
unsigned long f_12de80(unsigned long x0) {
    C_12de80_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)&data_1cacdc8 + (x0 << 2);
}
}

namespace at_12df10 {
struct C_12df10_4;
struct C_12df10_3;
struct C_12df10;
struct C_12df10_1;
struct C_12df10_2;
struct C_12df10_4 {
};
struct C_12df10_3 {
};
struct C_12df10 {
    void sub_003dfc0();
    void f_12df10();
    void* m0;
    char _8[0x90];
    Owner* m98;
    C_12df10_3 ma0;
    char _a1[0x1f];
    C_12df10_2* mc0;
    char _c8[0x8];
    C_12df10_4 md0;
    char _d1[0x1f];
    C_12df10_1* mf0;
};
struct C_12df10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_12df10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b5ebc0;
void C_12df10::f_12df10() {
    m0 = &data_1b5ebc0;
    void* x8_3 = &md0;
    C_12df10_1* x0_1p = mf0;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    C_12df10_2* x0_2p = mc0;
    if ((void*)&ma0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    Owner* x20_1 = m98;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_003dfc0();
}
}

namespace at_12ead0 {
struct C_12ead0;
struct C_12ead0_1;
struct C_12ead0_2;
struct C_12ead0 {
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
    virtual unsigned v17();
    virtual void v18(void*);
    virtual void v19();
    virtual V4 v20();
    void f_12ead0();
    char _8[0xf8];
    unsigned char m100;
    unsigned char m101;
    char _102[0x2];
    float m104;
};
struct C_12ead0_1 {
    V4 m0;
};
struct C_12ead0_2 {
    float m0;
};
extern C_12ead0_2 data_1cc6e88;
void C_12ead0::f_12ead0() {
    if (m101 == 0) {
        if (m100 == 0) {
            float s0_1 = data_1cc6e88.m0;
            float s0_2 = m104 - s0_1;
            m104 = s0_2;
            if (s0_2 <= 0.0f) {
                C_12ead0_1 fr0;
                fr0.m0 = v20();
                v18(&fr0);
            }
            return;
        }
        if (v17() >> 0 & 1) {
            v19();
            return;
        }
        return;
    }
}
}

namespace at_12f400 {
struct C_12f400_2;
struct C_12f400;
struct C_12f400_1;
struct C_12f400_2 {
};
struct C_12f400 {
    V4 f_12f400();
    char _0[0x60];
    C_12f400_2 m60;
    char _61[0xf];
    float m70;
};
struct C_12f400_1 {
    void sub_002aad0(void*, V4);
    V4 m0;
};
V4 C_12f400::f_12f400() {
    C_12f400_1 fr0;
    fr0.sub_002aad0(&m60, vOne(m70));
    return fr0.m0;
}
}

namespace at_12ffe0 {
float f_12ffe0() {
    return 12.0f;
}
}

}
// family 0x01204d0 _ZN3per9at_1204d08C_1204d08f_1204d0Ev
// family 0x0120c30 _ZN3per9at_120c308C_120c308f_120c30Em
// family 0x0121850 _ZN3per9at_1218508C_1218508f_121850Ev
// family 0x0123140 _ZN3per9at_1231408C_1231408f_123140EPNS0_10C_123140_3E
// family 0x01238c0 _ZN3per9at_1238c08C_1238c08f_1238c0Ev
// family 0x0123fa0 _ZN3per9at_123fa08C_123fa08f_123fa0EPNS0_10C_123fa0_5EPNS0_10C_123fa0_6E
// family 0x0124940 _ZN3per9at_1249408C_1249408f_124940Ev
// family 0x0125110 _ZN3per9at_1251108C_1251108f_125110Ev
// family 0x0125d10 _ZN3per9at_125d108C_125d108f_125d10Ev
// family 0x0126f50 _ZN3per9at_126f508C_126f508f_126f50EPNS0_10C_126f50_1EPvPNS0_10C_126f50_2Ej
// family 0x0127950 _ZN3per9at_1279508C_1279508f_127950Ev
// family 0x0128610 _ZN3per9at_1286108f_128610EPNS0_10C_128610_1E
// family 0x01286b0 _ZN3per9at_1286b08C_1286b08f_1286b0Ev
// family 0x0128700 _ZN3per9at_1287008C_1287008f_128700Ev
// family 0x0128740 _ZN3per9at_1287408C_1287408f_128740Ev
// family 0x0128bb0 _ZN3per9at_128bb08f_128bb0EPNS0_10C_128bb0_2Ej
// family 0x0129340 _ZN3per9at_1293408C_1293408f_129340Ev
// family 0x0129530 _ZN3per9at_1295308C_1295308f_129530Ev
// family 0x01295b0 _ZN3per9at_1295b08C_1295b08f_1295b0Ev
// family 0x0129ae0 _ZN3per9at_129ae08C_129ae08f_129ae0Ej
// family 0x0129b20 _ZN3per9at_129b208C_129b208f_129b20Ev
// family 0x0129fe0 _ZN3per9at_129fe08C_129fe08f_129fe0Ev
// family 0x012ab80 _ZN3per9at_12ab808C_12ab808f_12ab80Ev
// family 0x012abe0 _ZN3per9at_12abe08C_12abe08f_12abe0Ev
// family 0x012af60 _ZN3per9at_12af608C_12af608f_12af60Ev
// family 0x012b7d0 _ZN3per9at_12b7d08C_12b7d08f_12b7d0Ej
// family 0x012b890 _ZN3per9at_12b8908C_12b8908f_12b890Ej
// family 0x012bc90 _ZN3per9at_12bc908C_12bc908f_12bc90Ev
// family 0x012bd70 _ZN3per9at_12bd708C_12bd708f_12bd70Ev
// family 0x012c3f0 _ZN3per9at_12c3f08f_12c3f0EPNS0_10C_12c3f0_3E
// family 0x012dcb0 _ZN3per9at_12dcb08C_12dcb08f_12dcb0EPNS0_10C_12dcb0_3E
// family 0x012dd80 _ZN3per9at_12dd808f_12dd80Em
// family 0x012de80 _ZN3per9at_12de808f_12de80Em
// family 0x012df10 _ZN3per9at_12df108C_12df108f_12df10Ev
// family 0x012ead0 _ZN3per9at_12ead08C_12ead08f_12ead0Ev
// family 0x012f400 _ZN3per9at_12f4008C_12f4008f_12f400Ev
// family 0x012ffe0 _ZN3per9at_12ffe08f_12ffe0Ev
