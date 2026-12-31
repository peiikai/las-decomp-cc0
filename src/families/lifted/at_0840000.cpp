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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_844d90 {
struct C_844d90;
struct C_844d90_1;
struct C_844d90_2;
struct C_844d90_3;
struct C_844d90_4;
struct C_844d90_5;
struct C_844d90_6;
struct C_844d90_7;
struct C_844d90_8;
struct C_844d90_9;
struct C_844d90 {
    unsigned long f_844d90(C_844d90_6* x1);
    char _0[0x8];
    C_844d90_7* m8;
    C_844d90_8* m10;
};
struct C_844d90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_844d90_2 {
    C_844d90_5* m0;
};
struct C_844d90_3 {
    char _0[0x210];
    C_844d90_2* m210;
    C_844d90_2* m218;
};
struct C_844d90_4 {
    char _0[0x60];
    unsigned m60;
};
struct C_844d90_5 {
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x18a];
    C_844d90_4* m1a8;
    C_844d90_1* m1b0;
};
struct C_844d90_6 {
    C_844d90_9* m0;
};
struct C_844d90_7 {
    char _0[0x618];
    C_844d90_3* m618;
};
struct C_844d90_8 {
    unsigned char m0;
};
struct C_844d90_9 {
    char _0[0x60];
    unsigned m60;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned long C_844d90::f_844d90(C_844d90_6* x1) {
    C_844d90_1* x20_1;
    C_844d90_2* x21_1;
    C_844d90_3* x22_1;
    C_844d90_2* x23_1;
    unsigned x24_1;
    unsigned x25_1;
    C_844d90_4* x8_3;
    C_844d90_5* x8_6;
    C_844d90_5* x9_1;
    x22_1 = m8->m618;
    x21_1 = x22_1->m210;
    x23_1 = x22_1->m218;
    if (x21_1 == x23_1) {
        goto L844e88;
    }
n1:;
    x24_1 = x1->m0->m60;
L844dcc:;
    x9_1 = x21_1->m0;
    x8_3 = x9_1->m1a8;
    x20_1 = x9_1->m1b0;
    if (!x20_1) {
        goto L844e90;
    }
n2:;
    ((Owner*)x20_1)->__add_shared();
    x25_1 = x8_3->m60;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L844e54;
    }
n3:;
    if (x25_1 != x24_1) {
        goto L844e74;
    }
L844e0c:;
    if (x22_1->m218 == x21_1) {
        goto L844e88;
    }
n5:;
    x8_6 = x21_1->m0;
    if (!x8_6) {
        goto L844e2c;
    }
n6:;
    x8_6 = (C_844d90_5*)(x8_6->m1d < 4);
L844e2c:;
    m10->m0 = (unsigned)(unsigned long)x8_6;
    return (unsigned long)m10->m0;
L844e54:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x25_1 == x24_1) {
        goto L844e0c;
    }
L844e74:;
    x21_1 = x21_1 + 1;
    if (x21_1 != x23_1) {
        goto L844dcc;
    }
n8:;
    x21_1 = x23_1;
    goto L844e0c;
L844e88:;
    x8_6 = nullptr;
    goto L844e2c;
L844e90:;
    if (x8_3->m60 == x24_1) {
        goto L844e0c;
    }
    goto L844e74;
}
}

namespace at_844ea0 {
struct C_844ea0_7;
struct C_844ea0_6;
struct C_844ea0_5;
struct C_844ea0_4;
struct C_844ea0_3;
struct C_844ea0_2;
struct C_844ea0;
struct C_844ea0_1;
struct C_844ea0_7 {
    void sub_0835130();
};
struct C_844ea0_6 {
    void sub_0834280();
};
struct C_844ea0_5 {
    void sub_0833660();
};
struct C_844ea0_4 {
    void sub_0832810();
};
struct C_844ea0_3 {
    void sub_07d71a0();
};
struct C_844ea0_2 {
    void sub_0835d80();
};
struct C_844ea0 {
    void f_844ea0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_844ea0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x2f];
    C_844ea0_2 m90;
    char _91[0x47f];
    C_844ea0_3 m510;
    char _511[0x10f];
    Owner* m620;
    char _628[0x8];
    Owner* m630;
    char _638[0x68];
    C_844ea0_4 m6a0;
    char _6a1[0x57];
    C_844ea0_5 m6f8;
    char _6f9[0x57];
    C_844ea0_6 m750;
    char _751[0x57];
    C_844ea0_7 m7a8;
};
struct C_844ea0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc2f90;
extern char data_1bc3020;
void C_844ea0::f_844ea0() {
    m0 = &data_1bc2f90;
    m7a8.sub_0835130();
    m750.sub_0834280();
    m6f8.sub_0833660();
    m6a0.sub_0832810();
    Owner* x20_1 = m630;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m620;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m510.sub_07d71a0();
    m90.sub_0835d80();
    m0 = &data_1bc3020;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_3 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x0_9 = m10;
    if (!x0_9) {
        return;
    }
    x0_9->__release_weak();
}
}

namespace at_845010 {
struct C_845010;
struct C_845010_1;
struct C_845010_2;
struct C_845010_3;
struct C_845010 {
    unsigned f_845010();
    char _0[0x618];
    C_845010_1* m618;
    char _620[0x1e4];
    unsigned m804;
};
struct C_845010_1 {
    char _0[0x80];
    unsigned char m80;
    char _81[0x187];
    C_845010_2* m208;
};
struct C_845010_2 {
    char _0[0x210];
    unsigned long m210;
    unsigned long m218;
};
struct C_845010_3 {
    unsigned m0;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned C_845010::f_845010() {
    unsigned long x8_1 = m804;
    if ((unsigned)x8_1 == 0xffffffff) {
        return 0xffffffff;
    }
    C_845010_1* x9_1 = m618;
    if (!x9_1) {
        return 0xffffffff;
    }
    if (x9_1->m80 != 0) {
        return 0xffffffff;
    }
    C_845010_2* x9_2 = x9_1->m208;
    if (!x9_2) {
        return 0xffffffff;
    }
    unsigned long x11_1 = x9_2->m218;
    unsigned long x10_2 = x9_2->m210;
    if ((long)(x11_1 - x10_2) >> 3 <= x8_1) {
        lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&x9_2->m210);
        __builtin_unreachable();
    }
    C_845010_3* x8_2 = *(C_845010_3**)((char*)x10_2 + (x8_1 << 3));
    if (x8_2) {
        return x8_2->m0;
    }
    return 0xffffffff;
}
}

namespace at_845560 {
struct C_845560;
struct C_845560_1;
struct C_845560_2;
struct C_845560 {
    void f_845560(unsigned p1, unsigned p2);
    char _0[0x618];
    C_845560_1* m618;
    char _620[0x188];
    C_845560_2* m7a8;
};
struct C_845560_1 {
    void sub_0866130(unsigned, unsigned);
};
struct C_845560_2 {
    char _0[0x30];
    void* m30;
};
void C_845560::f_845560(unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    unsigned long x2 = p2;
    void* x8_2 = m7a8->m30;
    ((void (*)(unsigned long, unsigned, unsigned))x8_2)((unsigned long)&m7a8, (unsigned)x1, (unsigned)x2);
    C_845560_1* x0_2 = m618;
    if (x0_2) {
        x0_2->sub_0866130((unsigned)x1, (unsigned)x2);
        return;
    }
}
}

namespace at_845930 {
struct C_845930_0 {
    C_845930_0() {}
    C_845930_0(const C_845930_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c0914;
C_845930_0 f_845930() {
    C_845930_0 result;
    result.m0 = &data_16c0914;
    result.m8 = 9;
    return result;
}
}

namespace at_846740 {
struct C_846740_3;
struct C_846740_4;
struct C_846740;
struct C_846740_1;
struct C_846740_2;
struct C_846740_3 {
    unsigned char m0;
};
struct C_846740_4 {
    unsigned char m0;
};
struct C_846740 {
    void sub_0857660();
    void f_846740();
    char _0[0x88];
    C_846740_4 m88;
    char _89[0x3f];
    void* mc8;
    char _d0[0x68];
    C_846740_3 m138;
    char _139[0x3f];
    void* m178;
};
struct C_846740_1 {
    void sub_0ce2d10();
    char _0[0x15e1];
    unsigned char m15e1;
    char _15e2[0x2c6];
    unsigned char m18a8;
};
struct C_846740_2 {
    unsigned char m0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern C_846740_2 data_16bdcb0;
extern char data_16bdcbe;
extern Single<6432>* data_1cb9fb8;
void C_846740::f_846740() {
    unsigned x11_1;
    unsigned x11_2;
    unsigned x12_1;
    unsigned x12_2;
    C_846740_1* x19_2;
    C_846740_2* x8_3;
    C_846740_2* x8_6;
    C_846740_3* x9_1;
    C_846740_4* x9_2;
    sub_0857660();
    if ((unsigned long)m178 != 14) {
        goto L84678c;
    }
n1:;
    x8_3 = &data_16bdcb0;
    x9_1 = &m138;
L846774:;
    if (x8_3 >= (__typeof__(x8_3))&data_16bdcbe) {
        goto L8467c4;
    }
n2:;
    x11_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x12_1 = x8_3->m0;
    x8_3 = x8_3 + 1;
    if (x11_1 == x12_1) {
        goto L846774;
    }
L84678c:;
    if ((unsigned long)mc8 != 14) {
        goto L8467c4;
    }
n4:;
    x8_6 = &data_16bdcb0;
    x9_2 = &m88;
L8467ac:;
    if (x8_6 >= (__typeof__(x8_6))&data_16bdcbe) {
        goto L8467fc;
    }
n5:;
    x11_2 = x9_2->m0;
    x9_2 = x9_2 + 1;
    x12_2 = x8_6->m0;
    x8_6 = x8_6 + 1;
    if (x11_2 == x12_2) {
        goto L8467ac;
    }
L8467c4:;
    x19_2 = (C_846740_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    if (x19_2->m15e1 != 2) {
        goto L8467ec;
    }
n8:;
    x19_2->sub_0ce2d10();
L8467ec:;
    x19_2->m15e1 = 0;
    return;
L8467fc:;
    ((C_846740_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m18a8 = 0;
    goto L8467c4;
}
}

namespace at_8470e0 {
struct C_8470e0 {
    void f_8470e0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    Owner* m20;
};
extern char data_1bc34c8;
void C_8470e0::f_8470e0() {
    Owner* x20_1 = m20;
    m0 = &data_1bc34c8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_847160 {
struct C_847160;
struct C_847160_1;
struct C_847160 {
    void f_847160();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_847160_1* m20;
};
struct C_847160_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1bc34c8;
void C_847160::f_847160() {
    C_847160_1* x20_1;
    x20_1 = m20;
    m0 = &data_1bc34c8;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n3;
    }
L847184:;
    if (m10 == 0) {
        goto L847194;
    }
L84718c:;
    m8->unlock();
L847194:;
    ::operator delete(this);
    return;
n3:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (m10 != 0) {
        goto L84718c;
    }
    goto L847194;
}
}

namespace at_8471e0 {
struct C_8471e0;
struct C_8471e0_1;
struct C_8471e0 {
    void f_8471e0();
    char _0[0x618];
    void* m618;
    Owner* m620;
};
struct C_8471e0_1 {
    void sub_0847730();
    void* m0;
    Owner* m8;
};
void C_8471e0::f_8471e0() {
    C_8471e0_1 fr0;
    fr0.sub_0847730();
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x19_1 = m620;
    m618 = x8_1;
    m620 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_847380 {
struct C_847380_2;
struct C_847380;
struct C_847380_1;
struct C_847380_2 {
};
struct C_847380 {
    void f_847380(void* x1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_847380_1* m30;
    void* m38;
    unsigned long m40;
    C_847380_2 m48;
    char _49[0x1f];
    unsigned char m68;
};
struct C_847380_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bc3540;
void C_847380::f_847380(void* x1) {
    void* x0_1;
    m0 = &data_1bc3540;
    m8 = x1;
    m18 = &data_1b59698;
    m10 = &data_1b59608;
    m20 = &m10;
    m30 = nullptr;
    m38 = nullptr;
    m28 = &m30;
    m40 = 0x100000001ul;
    x0_1 = &m48;
    auto cw_ = [&]() INLINE {
        m30->sub_00b0b60();
        m10 = &data_1b59650;
        m18 = &data_1b59698;
        m20 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(x0_1);
    cw.on = false;
    m10 = &data_1b596b0;
    m68 = 0;
}
}

namespace at_847430 {
struct C_847430;
struct C_847430_1;
struct C_847430 {
    void f_847430();
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_847430_1* m30;
    char _38[0x10];
    std::__1::recursive_mutex m48;
};
struct C_847430_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3540;
void C_847430::f_847430() {
    m0 = &data_1bc3540;
    m10 = &data_1b59608;
    m48.~recursive_mutex();
    m30->sub_00b0b60();
    m10 = &data_1b59650;
    m18 = &data_1b59698;
    m20 = nullptr;
}
}

namespace at_847500 {
struct C_847500_7;
struct C_847500;
struct C_847500_1;
struct C_847500_2;
struct C_847500_3;
struct C_847500_4;
struct C_847500_5;
struct C_847500_6;
struct C_847500_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_847500 {
    void f_847500();
    char _0[0x8];
    C_847500_5* m8;
    C_847500_7 m10;
    char _18[0x50];
    unsigned char m68;
};
struct C_847500_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
};
struct C_847500_2 {
    void sub_003dc20();
    char _0[0x38];
    void* m38;
    C_847500_3* m40;
    char _48[0x30];
    unsigned m78;
};
struct C_847500_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_847500_4 {
    C_847500_2* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
};
struct C_847500_5 {
    char _0[0x418];
    C_847500_4 m418;
    char _438[0x1e0];
    C_847500_6* m618;
};
struct C_847500_6 {
    char _0[0x30];
    C_847500_1* m30;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_847500::f_847500() {
    C_847500_1* x0_2;
    C_847500_2* x20_1;
    C_847500_3* x20_2;
    C_847500_4* x21_1;
    void* x23_1;
    C_847500_5* x8_1;
    C_847500_2* x8_3;
    C_847500_6* x8_8;
    x8_1 = m8;
    x21_1 = &x8_1->m418;
L847524:;
    x20_1 = x21_1->m0;
    if (x20_1) {
        goto L847558;
    }
n1:;
    if (!x21_1->m10) {
        goto L847548;
    }
L847534:;
    x8_3 = x21_1->m0;
    if (x8_3 && __atomic_load_n(&x8_3->m78, __ATOMIC_ACQUIRE) != 0) {
        goto L8475e0;
    }
L847548:;
    x21_1 = x21_1 + 1;
    if ((void*)x21_1 != (void*)&x8_1->m618) {
        goto L847524;
    }
n5:;
    x8_8 = m8->m618;
    if (!x8_8) {
        goto L8475b8;
    }
    goto n9;
L847558:;
    x20_1->sub_003dc20();
    x23_1 = x20_1->m38;
    x20_2 = x20_1->m40;
    if (!x20_2) {
        goto L847590;
    }
n6:;
    ((Owner*)x20_2)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L8475f4;
    }
L847590:;
    if (x23_1) {
        goto L847534;
    }
    goto L847548;
n9:;
    x0_2 = x8_8->m30;
    if (!(x0_2->v3() >> 0 & 1)) {
        goto L8475e0;
    }
L8475b8:;
    m68 = 1;
    itself(m10).v6();
    return;
L8475e0:;
    return;
L8475f4:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x23_1) {
        goto L847534;
    }
    goto L847548;
}
}

namespace at_847620 {
struct C_847620;
struct C_847620_1;
struct C_847620 {
    void f_847620();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_847620_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_847620_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc34e8;
extern char data_1bc3540;
void C_847620::f_847620() {
    m0 = &data_1bc34e8;
    m18 = &data_1bc3540;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_847690 {
struct C_847690;
struct C_847690_1;
struct C_847690 {
    void f_847690();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_847690_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_847690_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc34e8;
extern char data_1bc3540;
void C_847690::f_847690() {
    m0 = &data_1bc34e8;
    m18 = &data_1bc3540;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

}
// family 0x0844d90 _ZN3per9at_844d908C_844d908f_844d90EPNS0_10C_844d90_6E
// family 0x0844ea0 _ZN3per9at_844ea08C_844ea08f_844ea0Ev
// family 0x0845010 _ZN3per9at_8450108C_8450108f_845010Ev
// family 0x0845560 _ZN3per9at_8455608C_8455608f_845560Ejj
// family 0x0845930 _ZN3per9at_8459308f_845930Ev
// family 0x0846740 _ZN3per9at_8467408C_8467408f_846740Ev
// family 0x08470e0 _ZN3per9at_8470e08C_8470e08f_8470e0Ev
// family 0x0847160 _ZN3per9at_8471608C_8471608f_847160Ev
// family 0x08471e0 _ZN3per9at_8471e08C_8471e08f_8471e0Ev
// family 0x0847380 _ZN3per9at_8473808C_8473808f_847380EPv
// family 0x0847430 _ZN3per9at_8474308C_8474308f_847430Ev
// family 0x0847500 _ZN3per9at_8475008C_8475008f_847500Ev
// family 0x0847620 _ZN3per9at_8476208C_8476208f_847620Ev
// family 0x0847690 _ZN3per9at_8476908C_8476908f_847690Ev
