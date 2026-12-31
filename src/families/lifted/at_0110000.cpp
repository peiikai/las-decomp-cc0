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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_112d20 {
struct C_112d20;
struct C_112d20_1;
struct C_112d20 {
    void f_112d20(C_112d20_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
};
struct C_112d20_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
};
extern char data_1b5d4b0;
void C_112d20::f_112d20(C_112d20_1* x1) {
    x1->m0 = &data_1b5d4b0;
    x1->m10 = m10;
    Owner* x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m28 = m28;
    x1->m20 = m20;
    void* x8_8 = m38;
    x1->m48 = m48;
    void* x9_4 = m30;
    void* x10_2 = m40;
    x1->m40 = x10_2;
    x1->m38 = x8_8;
    x1->m30 = x9_4;
    x1->m50 = m50;
}
}

namespace at_112dd0 {
struct C_112dd0_2;
struct C_112dd0;
struct C_112dd0_1;
struct C_112dd0_2 {
    void sub_0112de0(float);
};
struct C_112dd0 {
    void f_112dd0(C_112dd0_1* x1);
    char _0[0x10];
    C_112dd0_2 m10;
};
struct C_112dd0_1 {
    float m0;
};
void C_112dd0::f_112dd0(C_112dd0_1* x1) {
    m10.sub_0112de0(x1->m0);
}
}

namespace at_112de0 {
struct C_112de0_4;
struct C_112de0;
struct C_112de0_1;
struct C_112de0_2;
struct C_112de0_3;
struct C_112de0_5;
struct C_112de0_4 {
};
struct C_112de0 {
    void sub_0112e40(void*, void*) noexcept;
    void f_112de0() noexcept;
    C_112de0_3* m0;
    char _8[0x8];
    C_112de0_4 m10;
    char _11[0x2f];
    unsigned m40;
};
struct C_112de0_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_112de0_2 {
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_112de0_3 {
    char _0[0x8];
    C_112de0_5* m8;
};
struct C_112de0_5 {
    char _0[0x8];
    C_112de0_2* m8;
};
void C_112de0::f_112de0() noexcept {
    C_112de0_1 fr8;
    C_112de0_2* x20_1 = m0->m8->m8;
    float s1_1 = x20_1->m4;
    float s2_1 = x20_1->m8;
    void* x8_3 = x20_1->m10;
    void* x0_1 = x20_1->m18;
    x20_1->m0 = ((float (*)(unsigned long, float, float, float))x8_3)((unsigned long)x0_1, fundef, s1_1, s2_1);
    fr8.m0 = m40;
    sub_0112e40(&m10, &fr8);
}
}

namespace at_113200 {
struct C_113200;
struct C_113200_1;
struct C_113200_2;
struct C_113200_3;
struct C_113200 {
    void f_113200();
    char _0[0x8];
    C_113200_1* m8;
};
struct C_113200_1 {
    char _0[0x8];
    C_113200_2* m8;
};
struct C_113200_2 {
    char _0[0x8];
    C_113200_3* m8;
};
struct C_113200_3 {
    void sub_0113210();
};
void C_113200::f_113200() {
    m8->m8->m8->sub_0113210();
}
}

namespace at_113210 {
struct C_113210 {
    void f_113210() noexcept;
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
void C_113210::f_113210() noexcept {
    float s0_1 = m8;
    m0 = ((float (*)(unsigned long, float, float, float))m10)((unsigned long)m18, s0_1, m4, s0_1);
}
}

namespace at_113340 {
struct C_113340;
struct C_113340_1;
struct C_113340 {
    void f_113340(C_113340_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
};
struct C_113340_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned m50;
};
extern char data_1b5d420;
void C_113340::f_113340(C_113340_1* x1) {
    x1->m0 = &data_1b5d420;
    x1->m10 = m10;
    Owner* x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m28 = m28;
    x1->m20 = m20;
    void* x8_8 = m38;
    x1->m48 = m48;
    void* x9_4 = m30;
    void* x10_2 = m40;
    x1->m40 = x10_2;
    x1->m38 = x8_8;
    x1->m30 = x9_4;
    x1->m50 = m50;
}
}

namespace at_113400 {
struct C_113400_4;
struct C_113400;
struct C_113400_1;
struct C_113400_2;
struct C_113400_3;
struct C_113400_5;
struct C_113400_4 {
};
struct C_113400 {
    void sub_0112e40(void*, void*);
    unsigned long f_113400();
    C_113400_3* m0;
    char _8[0x8];
    C_113400_4 m10;
    char _11[0x2f];
    unsigned m40;
};
struct C_113400_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_113400_2 {
    void sub_0fdd5d0();
    float m0;
    char _4[0x4];
    float m8;
};
struct C_113400_3 {
    char _0[0x8];
    C_113400_5* m8;
};
struct C_113400_5 {
    char _0[0x8];
    C_113400_2* m8;
};
unsigned long C_113400::f_113400() {
    C_113400_1 frh;
    m0->m8->m8->sub_0fdd5d0();
    frh.m0 = m40;
    sub_0112e40(&m10, &frh);
    C_113400_2* x8_6 = m0->m8->m8;
    return (unsigned long)(x8_6->m0 >= x8_6->m8);
}
}

namespace at_113910 {
struct C_113910;
struct C_113910_1;
struct C_113910 {
    C_113910_1 f_113910(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_113910_1 {
    void sub_0113930(void*, void*, unsigned);
    C_113910_1() {}
    C_113910_1(const C_113910_1&);
};
C_113910_1 C_113910::f_113910(void* x1) {
    C_113910_1 result;
    result.sub_0113930(m8, x1, 2);
    return result;
}
}

namespace at_114070 {
struct C_114070;
struct C_114070_1;
struct C_114070 {
    C_114070_1 f_114070(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_114070_1 {
    void sub_0113930(void*, void*, unsigned);
    C_114070_1() {}
    C_114070_1(const C_114070_1&);
};
C_114070_1 C_114070::f_114070(void* x1) {
    C_114070_1 result;
    result.sub_0113930(m8, x1, 1);
    return result;
}
}

namespace at_1142d0 {
struct C_1142d0;
struct C_1142d0_1;
struct C_1142d0 {
    C_1142d0_1 f_1142d0(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_1142d0_1 {
    void sub_0113930(void*, void*, unsigned);
    C_1142d0_1() {}
    C_1142d0_1(const C_1142d0_1&);
};
C_1142d0_1 C_1142d0::f_1142d0(void* x1) {
    C_1142d0_1 result;
    result.sub_0113930(m8, x1, 0);
    return result;
}
}

namespace at_114530 {
struct C_114530;
struct C_114530_1;
struct C_114530_2;
struct C_114530_6;
struct C_114530_3;
struct C_114530_4;
struct C_114530_5;
struct C_114530 {
    C_114530_1 f_114530();
    char _0[0x8];
    C_114530_3* m8;
};
struct C_114530_1 {
    C_114530_1() {}
    C_114530_1(const C_114530_1&);
    void* m0;
    void* m8;
};
struct C_114530_2 {
    unsigned char m0;
    char _1[0x3];
};
struct C_114530_6 {
};
struct C_114530_3 {
    char _0[0x2c0];
    C_114530_4* m2c0;
    char _2c8[0x198];
    C_114530_6 m460;
    char _461[0x1f];
    C_114530_5* m480;
    char _488[0x8];
    unsigned char m490;
    char _491[0x6f];
    unsigned m500;
    char _504[0x5];
    unsigned char m509;
};
struct C_114530_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
struct C_114530_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
C_114530_1 C_114530::f_114530() {
    C_114530_1 result;
    unsigned char frc_; C_114530_2& frc = *(C_114530_2*)&frc_;
    C_114530_3* x20_1 = m8;
    C_114530_4* x0_1 = x20_1->m2c0;
    if (x0_1) {
        frc.m0 = 0;
        x0_1->v6(&frc, &nn::util::Vector3f::ConstantZero);
    }
    C_114530_5* x0_2p = x20_1->m480;
    x20_1->m480 = nullptr;
    if ((void*)&x20_1->m460 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    x20_1->m490 = 0;
    x20_1->m500 = 0;
    x20_1->m509 = 1;
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_118da0 {
struct C_118da0;
struct C_118da0_1;
struct C_118da0_2;
struct C_118da0_3;
struct C_118da0_4;
struct C_118da0_5;
struct C_118da0_6;
struct C_118da0 {
    void sub_07f3c30(void*);
    void f_118da0(C_118da0_5* x1, C_118da0_6* x2);
};
struct C_118da0_1 {
    float sub_109fba0(void*);
    void* m0;
};
struct C_118da0_2 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_118da0_3 {
    void* m0;
    unsigned long m8;
};
struct C_118da0_4 {
    void sub_00f3bb0(void*, void*, float);
    char _0[0x8];
    Owner* m8;
};
struct C_118da0_5 {
    void* m0;
};
struct C_118da0_6 {
    void* m0;
};
extern char data_16c9e6f;
extern char data_16e7d3c;
void C_118da0::f_118da0(C_118da0_5* x1, C_118da0_6* x2) {
    float s0_1;
    Owner* x21_2;
    C_118da0_1 frh;
    C_118da0_2 fr20;
    C_118da0_3 fr10;
    C_118da0_4 fr0;
    frh.m0 = x2->m0;
    fr10.m0 = &data_16c9e6f;
    fr10.m8 = 4;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_109fc50(&frh, &fr10);
    cw.on = false;
    frh.m0 = x2->m0;
    fr10.m0 = &data_16e7d3c;
    fr10.m8 = 9;
    {
    auto c8_ = [&]() INLINE {
    };
    Guard<decltype(c8_)> c8{c8_, true};
    s0_1 = frh.sub_109fba0(&fr10);
    c8.on = false;
    }
    fr0.sub_00f3bb0(x1->m0, &fr20, s0_1);
    x21_2 = fr0.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    sub_07f3c30(x2);
}
}

namespace at_119730 {
struct C_119730_5;
struct C_119730_4;
struct C_119730;
struct C_119730_1;
struct C_119730_2;
struct C_119730_3;
struct C_119730_6;
struct C_119730_5 {
};
struct C_119730_4 {
};
struct C_119730 {
    void f_119730();
    C_119730_2* m0;
    char _8[0x8];
    C_119730_4 m10;
    char _11[0xf];
    float m20;
    char _24[0x4];
    C_119730_5 m28;
};
struct C_119730_1 {
    void sub_0119810(void*, unsigned, float, float);
};
struct C_119730_2 {
    char _0[0xb0];
    C_119730_1* mb0;
};
struct C_119730_3 {
    float sub_1088740(void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    C_119730_6* m18;
};
struct C_119730_6 {
    char _0[0x4];
    float m4;
};
void C_119730::f_119730() {
    float s1_1;
    float s8_1;
    C_119730_1* x0_2;
    Owner* x19_2;
    C_119730_2* x20_1;
    C_119730_3 fr0;
    s8_1 = m20;
    x20_1 = m0;
    fr0.sub_1088740(&m28);
    s1_1 = fr0.m18->m4;
    x0_2 = x20_1->mb0;
    {
    auto c6_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_2->sub_0119810(&m10, 2, s8_1, s1_1);
    c6.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_119ae0 {
struct C_119ae0_3;
struct C_119ae0;
struct C_119ae0_1;
struct C_119ae0_2;
struct C_119ae0_4;
struct C_119ae0_3 {
};
struct C_119ae0 {
    void f_119ae0(C_119ae0_2* x1);
    char _0[0x8];
    C_119ae0_1* m8;
    char _10[0x8];
    C_119ae0_3 m18;
    char _19[0xf];
    float m28;
};
struct C_119ae0_1 {
    char _0[0xb0];
    C_119ae0_4* mb0;
};
struct C_119ae0_2 {
    float m0;
};
struct C_119ae0_4 {
    void sub_0119810(void*, unsigned, float, float);
};
void C_119ae0::f_119ae0(C_119ae0_2* x1) {
    C_119ae0_1* x8_1 = m8;
    float s1_1 = x1->m0;
    float s0_1 = m28;
    x8_1->mb0->sub_0119810(&m18, 1, s0_1, s1_1);
}
}

namespace at_11ac10 {
struct C_11ac10_0 {
    void sub_011ac20(void*, void*);
    C_11ac10_0() {}
    C_11ac10_0(const C_11ac10_0&);
};
C_11ac10_0 f_11ac10(void* x0, void* x1) {
    C_11ac10_0 result;
    result.sub_011ac20(((char*)x0 + 16), x1);
    return result;
}
}

namespace at_11ad90 {
struct C_11ad90_0;
struct C_11ad90_1;
struct C_11ad90_2;
struct C_11ad90_3;
struct C_11ad90_0 {
    void* m0;
};
struct C_11ad90_1 {
    void* m0;
};
struct C_11ad90_2 {
    C_11ad90_3* m0;
};
struct C_11ad90_3 {
    char _0[0x30];
    void* m30;
};
C_11ad90_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_11ad90(C_11ad90_2* x0, void* x1) {
    C_11ad90_0 fr8;
    fr8.m0 = x1;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&fr8) & 1;
    }
    C_11ad90_1* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_11b150 {
struct C_11b150_0;
struct C_11b150_1;
struct C_11b150_2;
struct C_11b150_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_11b150_1* m20;
    char _28[0x8];
};
struct C_11b150_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_11b150_2 {
    void* m0;
    void* m8;
};
extern char data_1b5ded0;
void f_11b150(void* x0, C_11b150_2* x1) {
    C_11b150_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1b5ded0;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_11b150_1*)&fr0;
    fr0.sub_011b350(x0);
    C_11b150_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_11b1d0 {
struct C_11b1d0_0;
struct C_11b1d0_1;
struct C_11b1d0_2;
struct C_11b1d0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_11b1d0_1* m20;
    char _28[0x8];
};
struct C_11b1d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_11b1d0_2 {
    void* m0;
    void* m8;
};
extern char data_1b5de88;
void f_11b1d0(void* x0, C_11b1d0_2* x1) {
    C_11b1d0_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1b5de88;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_11b1d0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_11b1d0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_11b250 {
struct C_11b250_0;
struct C_11b250_1;
struct C_11b250_2;
struct C_11b250_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_11b250_1* m20;
    char _28[0x8];
};
struct C_11b250_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_11b250_2 {
    void* m0;
    void* m8;
};
extern char data_1b5de40;
void f_11b250(void* x0, C_11b250_2* x1) {
    C_11b250_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1b5de40;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_11b250_1*)&fr0;
    fr0.sub_011b350(x0);
    C_11b250_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_11b2d0 {
struct C_11b2d0_0;
struct C_11b2d0_1;
struct C_11b2d0_2;
struct C_11b2d0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_11b2d0_1* m20;
    char _28[0x8];
};
struct C_11b2d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_11b2d0_2 {
    void* m0;
    void* m8;
};
extern char data_1b5ddf8;
void f_11b2d0(void* x0, C_11b2d0_2* x1) {
    C_11b2d0_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1b5ddf8;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_11b2d0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_11b2d0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_11c4b0 {
struct C_11c4b0 {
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
    void f_11c4b0();
    char _8[0x5c];
    float m64;
};
void C_11c4b0::f_11c4b0() {
    m64 = v18();
}
}

namespace at_11c530 {
struct C_11c530 {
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
    void f_11c530();
};
void C_11c530::f_11c530() {
    v16(1);
}
}

namespace at_11ca60 {
struct C_11ca60;
struct C_11ca60_1;
struct C_11ca60_2;
struct C_11ca60 {
    void f_11ca60(unsigned p1);
    C_11ca60_2* m0;
    char _8[0x58];
    unsigned char m60;
    char _61[0x3];
    float m64;
    C_11ca60_1* m68;
};
struct C_11ca60_1 {
    char _0[0x30];
    void* m30;
};
struct C_11ca60_2 {
    char _0[0x90];
    void* m90;
};
void C_11ca60::f_11ca60(unsigned p1) {
    unsigned long x1 = p1;
    m60 = (unsigned)x1 & 1;
    void* x8_3 = m0->m90;
    float s0_1 = ((float (*)(unsigned long, unsigned))x8_3)((unsigned long)this, (unsigned)x1);
    C_11ca60_1* x8_4 = m68;
    m64 = s0_1;
    unsigned x1_1 = m60;
    ((void (*)(unsigned long, unsigned))x8_4->m30)((unsigned long)&m68, x1_1);
}
}

namespace at_11cab0 {
struct C_11cab0;
struct C_11cab0_1;
struct C_11cab0 {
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
    virtual void v16(unsigned, float, float);
    void f_11cab0();
    char _8[0x58];
    unsigned char m60;
    char _61[0x3];
    float m64;
};
struct C_11cab0_1 {
    float m0;
};
extern C_11cab0_1 data_1cc6e88;
void C_11cab0::f_11cab0() {
    float s0_1 = data_1cc6e88.m0;
    float s1_1 = m64;
    float s0_2 = s1_1 - s0_1;
    m64 = s0_2;
    if (!(s0_2 < 0.0f)) {
        return;
    }
    v16(m60 == 0, s0_2, s1_1);
}
}

namespace at_11cda0 {
struct C_11cda0;
struct C_11cda0_1;
struct C_11cda0_2;
struct C_11cda0 {
    C_11cda0_1 f_11cda0();
    char _0[0x8];
    C_11cda0_2* m8;
};
struct C_11cda0_1 {
    C_11cda0_1() {}
    C_11cda0_1(const C_11cda0_1&);
    void* m0;
};
struct C_11cda0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_11cda0_1 C_11cda0::f_11cda0() {
    C_11cda0_1 result;
    C_11cda0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v17();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_11ff80 {
struct C_11ff80;
struct C_11ff80_1;
struct C_11ff80_2;
struct C_11ff80_3;
struct C_11ff80 {
    void f_11ff80(unsigned p1, unsigned p2);
    char _0[0x80];
    C_11ff80_3* m80;
};
struct C_11ff80_1 {
    unsigned m0;
};
struct C_11ff80_2 {
    unsigned m0;
};
struct C_11ff80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
void C_11ff80::f_11ff80(unsigned p1, unsigned p2) {
    unsigned frc_; C_11ff80_1& frc = *(C_11ff80_1*)&frc_;
    unsigned fr8_; C_11ff80_2& fr8 = *(C_11ff80_2*)&fr8_;
    C_11ff80_3* x0_1 = m80;
    if (x0_1) {
        frc.m0 = p1;
        fr8.m0 = p2;
        x0_1->v6(&frc, &fr8);
    }
}
}

namespace at_11ffc0 {
struct C_11ffc0;
struct C_11ffc0_1;
struct C_11ffc0 {
    bool f_11ffc0() noexcept;
    char _0[0xb0];
    C_11ffc0_1* mb0;
};
struct C_11ffc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6();
};
bool C_11ffc0::f_11ffc0() noexcept {
    bool x0_1b;
    C_11ffc0_1* x0_1 = mb0;
    if (x0_1) {
        x0_1b = x0_1->v6();
    } else {
        x0_1b = 0;
    }
    return x0_1b;
}
}

}
// family 0x0112d20 _ZN3per9at_112d208C_112d208f_112d20EPNS0_10C_112d20_1E
// family 0x0112dd0 _ZN3per9at_112dd08C_112dd08f_112dd0EPNS0_10C_112dd0_1E
// family 0x0112de0 _ZN3per9at_112de08C_112de08f_112de0Ev
// family 0x0113200 _ZN3per9at_1132008C_1132008f_113200Ev
// family 0x0113210 _ZN3per9at_1132108C_1132108f_113210Ev
// family 0x0113340 _ZN3per9at_1133408C_1133408f_113340EPNS0_10C_113340_1E
// family 0x0113400 _ZN3per9at_1134008C_1134008f_113400Ev
// family 0x0113910 _ZN3per9at_1139108C_1139108f_113910EPv
// family 0x0114070 _ZN3per9at_1140708C_1140708f_114070EPv
// family 0x01142d0 _ZN3per9at_1142d08C_1142d08f_1142d0EPv
// family 0x0114530 _ZN3per9at_1145308C_1145308f_114530Ev
// family 0x0118da0 _ZN3per9at_118da08C_118da08f_118da0EPNS0_10C_118da0_5EPNS0_10C_118da0_6E
// family 0x0119730 _ZN3per9at_1197308C_1197308f_119730Ev
// family 0x0119ae0 _ZN3per9at_119ae08C_119ae08f_119ae0EPNS0_10C_119ae0_2E
// family 0x011ac10 _ZN3per9at_11ac108f_11ac10EPvS1_
// family 0x011ad90 _ZN3per9at_11ad908f_11ad90EPNS0_10C_11ad90_2EPv
// family 0x011b150 _ZN3per9at_11b1508f_11b150EPvPNS0_10C_11b150_2E
// family 0x011b1d0 _ZN3per9at_11b1d08f_11b1d0EPvPNS0_10C_11b1d0_2E
// family 0x011b250 _ZN3per9at_11b2508f_11b250EPvPNS0_10C_11b250_2E
// family 0x011b2d0 _ZN3per9at_11b2d08f_11b2d0EPvPNS0_10C_11b2d0_2E
// family 0x011c4b0 _ZN3per9at_11c4b08C_11c4b08f_11c4b0Ev
// family 0x011c530 _ZN3per9at_11c5308C_11c5308f_11c530Ev
// family 0x011ca60 _ZN3per9at_11ca608C_11ca608f_11ca60Ej
// family 0x011cab0 _ZN3per9at_11cab08C_11cab08f_11cab0Ev
// family 0x011cda0 _ZN3per9at_11cda08C_11cda08f_11cda0Ev
// family 0x011ff80 _ZN3per9at_11ff808C_11ff808f_11ff80Ejj
// family 0x011ffc0 _ZN3per9at_11ffc08C_11ffc08f_11ffc0Ev
