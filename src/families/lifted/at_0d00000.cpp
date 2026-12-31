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
struct IMPORT Color4f { static char ConstantBlack; };
}}

namespace per {
namespace at_d01690 {
struct C_d01690 {
    void sub_001bdb0(void*);
    void f_d01690(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x60];
    void* m358;
    unsigned char m360;
    char _361[0x7];
    void* m368;
    void* m370;
    char _378[0x8];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
};
extern char data_1b53ce8;
extern char data_1c164a0;
extern char data_1c165d8;
void C_d01690::f_d01690(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c164a0;
    m2b0 = &data_1c165d8;
    m358 = &data_1b53ce8;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m360 = 0;
    m368 = nullptr;
    m370 = nullptr;
    m380 = nullptr;
    m388 = nullptr;
    m390 = nullptr;
    m398 = nullptr;
    ma4 = x8_7 | 1032;
}
}

namespace at_d02c50 {
struct C_d02c50 {
    void sub_0d02ca0();
    void sub_0d02ce0();
    void f_d02c50();
    char _0[0x8];
    unsigned m8;
    char _c[0x1];
    unsigned char md;
};
void C_d02c50::f_d02c50() {
    if (md == 255) {
        sub_0d02ca0();
    }
    sub_0d02ce0();
    m8 = m8 + 1;
}
}

namespace at_d02ca0 {
struct C_d02ca0 {
    void sub_0d02d60();
    void sub_0d02e00(unsigned);
    void f_d02ca0();
    char _0[0x8];
    unsigned m8;
    unsigned short mc;
    unsigned char me;
};
void C_d02ca0::f_d02ca0() {
    sub_0d02d60();
    unsigned x1_1 = *(unsigned char*)((char*)this + 13);
    mc = 0;
    me = x1_1;
    m8 = 0;
    sub_0d02e00(x1_1);
}
}

namespace at_d02f30 {
struct C_d02f30;
struct C_d02f30_1;
struct C_d02f30_4;
struct C_d02f30_5;
struct C_d02f30_2;
struct C_d02f30_3;
struct C_d02f30 {
    void f_d02f30(C_d02f30_3* x1, void* x2, void* x3, void* x4);
    char _0[0x108];
    void* m108;
};
struct C_d02f30_1 {
    void sub_0d030e0(void*, void*, void*, void*, void*);
    void* m0;
};
struct C_d02f30_4 {
};
struct C_d02f30_5 {
};
struct C_d02f30_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_d02f30_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_d02f30_5 m60;
    char _61[0x97];
};
struct C_d02f30_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_d02f30::f_d02f30(C_d02f30_3* x1, void* x2, void* x3, void* x4) {
    void* at1;
    C_d02f30_1 frh;
    C_d02f30_2 fr8;
    fr8.sub_0023f80(this, 260);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_0d030e0(x1->m0, x1->m8, x2, x3, x4);
    c2.on = false;
    }
    m108 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_d02ff0 {
struct C_d02ff0_0;
struct C_d02ff0_1;
struct C_d02ff0_0 {
    void* m0;
};
struct C_d02ff0_1 {
    char _0[0x108];
    unsigned long m108;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d02ff0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_d02ff0(C_d02ff0_1* x0, unsigned p1) {
    C_d02ff0_0* x0_2;
    unsigned long x8_1;
    unsigned long x8_3;
    x8_1 = x0->m108;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1 + 1 >= 260) {
        x0_2 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16e564e);
        cw.on = false;
        x0_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_2, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    *(unsigned char*)((char*)x0 + x8_1) = p1;
    x8_3 = x0->m108 + 1;
    x0->m108 = x8_3;
    *(unsigned char*)((char*)x0 + x8_3) = 0;
}
}

namespace at_d03080 {
struct C_d03080;
struct C_d03080_1;
struct C_d03080 {
    void f_d03080();
    char _0[0x380];
    C_d03080_1* m380;
};
struct C_d03080_1 {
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
void C_d03080::f_d03080() {
    m380->v16(1);
}
}

namespace at_d030b0 {
struct C_d030b0;
struct C_d030b0_1;
struct C_d030b0 {
    void f_d030b0();
    char _0[0x380];
    C_d030b0_1* m380;
};
struct C_d030b0_1 {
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
void C_d030b0::f_d030b0() {
    m380->v16(0);
}
}

namespace at_d04e50 {
struct C_d04e50 {
    void sub_08ed7b0();
    void sub_0d04eb0(void*, void*);
    void f_d04e50(void* x1, void* x2);
    void* m0;
    char _8[0x3a0];
    unsigned m3a8;
    char _3ac[0x4];
    void* m3b0;
    void* m3b8;
    void* m3c0;
};
extern char data_1c16650;
void C_d04e50::f_d04e50(void* x1, void* x2) {
    sub_08ed7b0();
    m3a8 = 0;
    m3c0 = nullptr;
    m0 = &data_1c16650;
    m3b8 = nullptr;
    m3b0 = nullptr;
    sub_0d04eb0(x1, x2);
}
}

namespace at_d06990 {
struct C_d06990_1;
struct C_d06990;
struct C_d06990_2;
struct C_d06990_1 {
    C_d06990_2* sub_0d06620(unsigned long);
};
struct C_d06990 {
    void f_d06990(unsigned p1, unsigned p2, unsigned p3);
    char _0[0x2a8];
    C_d06990_1 m2a8;
    char _2a9[0xff];
    unsigned m3a8;
};
struct C_d06990_2 {
    unsigned short m0;
};
void C_d06990::f_d06990(unsigned p1, unsigned p2, unsigned p3) {
    if (p3 <= 7) {
        if (p2 <= 7) {
            m2a8.sub_0d06620(((unsigned long)p3 << 3) + (unsigned long)p2)->m0 = p1;
        } else {
            m2a8.sub_0d06620((unsigned long)m3a8 + 64)->m0 = p1;
            m3a8 = m3a8 + 1;
        }
    }
}
}

namespace at_d07260 {
void sub_0800950();
void sub_0d07470();
extern char data_1cb22b8;
extern char data_1cbae38;
unsigned long f_d07260(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0d07470();
    if ((void*)x1 != (void*)&data_1cbae38) {
        sub_0800950();
        x0_1 = (void*)x1 == (void*)&data_1cb22b8;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_d072d0 {
struct C_d072d0_5;
struct C_d072d0;
struct C_d072d0_1;
struct C_d072d0_6;
struct C_d072d0_2;
struct C_d072d0_3;
struct C_d072d0_4;
struct C_d072d0_5 {
    void sub_08f58a0() noexcept;
    void* m0;
};
struct C_d072d0 {
    void sub_08f12a0() noexcept;
    void f_d072d0() noexcept;
    void* m0;
    char _8[0x1f0];
    C_d072d0_1* m1f8;
    C_d072d0_1* m200;
    char _208[0x1a8];
    C_d072d0_5 m3b0;
    void* m3b8;
};
struct C_d072d0_1 {
    C_d072d0_2* m0;
    char _8[0x8];
};
struct C_d072d0_6 {
};
struct C_d072d0_2 {
    char _0[0x68];
    C_d072d0_6 m68;
    char _69[0x4f];
    void* mb8;
};
struct C_d072d0_3 {
    void* m0;
    void* m8;
};
struct C_d072d0_4 {
    unsigned long m0;
};
void sub_0fb9660(unsigned);
void sub_0fc3280(unsigned long, void*);
extern char data_1c16650;
extern __attribute__((aligned(8))) C_d072d0_4 data_1cc6db8;
void C_d072d0::f_d072d0() noexcept {
    void* x0_2;
    unsigned long x0_5;
    unsigned long x20_1;
    C_d072d0_1* x21_2;
    C_d072d0_1* x22_1;
    C_d072d0_2* x8_3;
    void* x8_4;
    void* x9_1;
    C_d072d0_3 fr0;
    m0 = &data_1c16650;
    x20_1 = data_1cc6db8.m0;
    if (x20_1 == 0) {
        {
        auto c13_ = [&]() INLINE {
            m3b0.sub_08f58a0();
            sub_08f12a0();
        };
        Guard<decltype(c13_)> c13{c13_, true};
        x0_5 = (unsigned long)::operator new(1208);
        c13.on = false;
        }
        x20_1 = x0_5;
        {
        auto c14_ = [&]() INLINE {
            ::operator delete((void*)x20_1);
            m3b0.sub_08f58a0();
            sub_08f12a0();
        };
        Guard<decltype(c14_)> c14{c14_, true};
        sub_0fb9660((unsigned)x0_5);
        c14.on = false;
        }
        data_1cc6db8.m0 = x20_1;
    }
    x21_2 = m1f8;
    x22_1 = m200;
    auto cw_ = [&]() INLINE {
        m3b0.sub_08f58a0();
        sub_08f12a0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_2 != x22_1) {
        do {
            x8_3 = x21_2->m0;
            x9_1 = &x8_3->m68;
            x8_4 = x8_3->mb8;
            fr0.m0 = x9_1;
            fr0.m8 = x8_4;
            cw.on = true;
            sub_0fc3280(x20_1, &fr0);
            cw.on = false;
            x21_2 = x21_2 + 1;
        } while (x22_1 != x21_2);
    }
    x0_2 = m3b0.m0;
    if (x0_2) {
        m3b8 = x0_2;
        ::operator delete(x0_2);
    }
    sub_08f12a0();
}
}

namespace at_d07420 {
V4 f_d07420() {
    return *(V4*)&nn::util::Color4f::ConstantBlack;
}
}

namespace at_d07440 {
struct C_d07440 {
    unsigned long f_d07440();
    char _0[0x3b0];
    unsigned long m3b0;
    unsigned long m3b8;
};
unsigned long C_d07440::f_d07440() {
    return ((long)(m3b8 - m3b0) >> 4) * 0xaaaaaaaaaaaaaaabul;
}
}

namespace at_d07460 {
struct C_d07460 {
    unsigned long f_d07460(unsigned long x1);
    char _0[0x3b0];
    unsigned long m3b0;
};
unsigned long C_d07460::f_d07460(unsigned long x1) {
    return (unsigned long)((unsigned long)((char*)m3b0 + x1 * 48));
}
}

namespace at_d09a60 {
struct C_d09a60_6;
struct C_d09a60_5;
struct C_d09a60_3;
struct C_d09a60;
struct C_d09a60_1;
struct C_d09a60_2;
struct C_d09a60_4;
struct C_d09a60_6 {
    void sub_015ae50();
};
struct C_d09a60_5 {
    void sub_015ae50();
};
struct C_d09a60_3 {
};
struct C_d09a60 {
    void sub_0d08790();
    void f_d09a60();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_d09a60_3 m1000;
    char _1001[0x1f];
    C_d09a60_2* m1020;
    char _1028[0x610];
    C_d09a60_4* m1638;
    char _1640[0x8];
    Owner* m1648;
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
    char _16e0[0x8];
    Owner* m16e8;
    void* m16f0;
    C_d09a60_1* m16f8;
    char _1700[0x30];
    C_d09a60_5 m1730;
    char _1731[0x13f];
    C_d09a60_6 m1870;
    char _1871[0x147];
    Owner* m19b8;
};
struct C_d09a60_1 {
    void sub_0d18120();
};
struct C_d09a60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d09a60_4 {
    void sub_0d08730();
};
extern char data_1b52ef0;
extern char data_1c16730;
void C_d09a60::f_d09a60() {
    m0 = &data_1c16730;
    Owner* x0_1 = m19b8;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m1870.sub_015ae50();
    m1730.sub_015ae50();
    C_d09a60_1* x20_1 = m16f8;
    m16f8 = nullptr;
    if (x20_1) {
        x20_1->sub_0d18120();
        ::operator delete(x20_1);
    }
    void* x0_4 = m16f0;
    m16f0 = nullptr;
    if (x0_4) {
        ::operator delete(x0_4);
    }
    Owner* x20_2 = m16e8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m16d8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m16c8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m16b8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m16a8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1698;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1688;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1678;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1668;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1658;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1648;
    if (x20_12) {
        x20_12->__release_shared();
    }
    m1638->sub_0d08730();
    C_d09a60_2* x0_6p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    sub_0d08790();
}
}

namespace at_d09e30 {
struct C_d09e30_4;
struct C_d09e30_3;
struct C_d09e30;
struct C_d09e30_1;
struct C_d09e30_2;
struct C_d09e30_4 {
    void sub_0d0a3f0(unsigned);
};
struct C_d09e30_3 {
};
struct C_d09e30 {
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
    void sub_0d0b740();
    void sub_0d0b9f0();
    void sub_0d0bcb0();
    void sub_0d0be50();
    void sub_0d0c4c0();
    void sub_0d0d460();
    void sub_0d0da80();
    void sub_0d0e1b0();
    void sub_0d0e650();
    void sub_0d0ec50();
    void sub_0d0eee0();
    void f_d09e30();
    char _8[0x78];
    C_d09e30_2* m80;
    char _88[0x1d8];
    C_d09e30_3 m260;
    char _261[0xd8f];
    C_d09e30_4 mff0;
    char _ff1[0x717];
    float m1708;
    char _170c[0x2a4];
    void* m19b0;
    Owner* m19b8;
};
struct C_d09e30_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_d09e30_2 {
    void sub_0fb68e0(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_d09e30::f_d09e30() {
    C_d09e30_1 fr0;
    sub_0d0b740();
    sub_0d0b9f0();
    sub_0d0bcb0();
    sub_0d0be50();
    sub_0d0c4c0();
    sub_0d0d460();
    sub_0d0da80();
    sub_0d0e1b0();
    sub_0d0e650();
    sub_0d0ec50();
    sub_0d0eee0();
    C_d09e30_2* x0_11 = m80;
    if (x0_11) {
        x0_11->sub_0fb68e0(&m260);
    }
    Owner* x0_12 = m19b8;
    m1708 = 1.5f;
    m19b0 = nullptr;
    m19b8 = nullptr;
    if (x0_12) {
        x0_12->__release_weak();
    }
    mff0.sub_0d0a3f0(2);
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_d0a970 {
struct C_d0a970_7;
struct C_d0a970_8;
struct C_d0a970_5;
struct C_d0a970;
struct C_d0a970_1;
struct C_d0a970_2;
struct C_d0a970_3;
struct C_d0a970_4;
struct C_d0a970_6;
struct C_d0a970_7 {
    void sub_07cdea0(void*);
    unsigned sub_07cf410(void*);
};
struct C_d0a970_8 {
    void sub_07cdea0(void*);
    unsigned sub_07cf410(void*);
};
struct C_d0a970_5 {
    void sub_0d0ac00();
};
struct C_d0a970 {
    void sub_0d0aa80();
    void sub_0d0ac50();
    void f_d0a970();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_d0a970_5 mff0;
    char _ff1[0x63f];
    void* m1630;
    char _1638[0x48];
    C_d0a970_2* m1680;
    char _1688[0x70];
    C_d0a970_6* m16f8;
    char _1700[0x1];
    unsigned char m1701;
    unsigned char m1702;
    char _1703[0x1d];
    V4 m1720;
    C_d0a970_7 m1730;
    char _1731[0x13f];
    C_d0a970_8 m1870;
};
struct C_d0a970_1 {
    V4 m0;
};
struct C_d0a970_2 {
    char _0[0xcc];
    unsigned short mcc;
};
struct C_d0a970_3 {
    char _0[0x8];
};
struct C_d0a970_4 {
    float m0;
};
struct C_d0a970_6 {
    void sub_0d21980();
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_d0a970_4 data_1cc6e88;
void C_d0a970::f_d0a970() {
    C_d0a970_1 fr0;
    C_d0a970_3 frh;
    sub_0d0aa80();
    if (m1701 != 0 && !(m1730.sub_07cf410(this) >> 0 & 1)) {
        C_d0a970_2* x8_4 = m1680;
        x8_4->mcc = 0;
        *(unsigned short*)((char*)x8_4 + 219) = 0;
        m1730.sub_07cdea0(this);
        m1701 = 0;
    }
    if (m1702 != 0 && !(m1870.sub_07cf410(this) >> 0 & 1)) {
        C_d0a970_2* x8_8 = m1680;
        x8_8->mcc = 0;
        *(unsigned short*)((char*)x8_8 + 219) = 0;
        m1870.sub_07cdea0(this);
        m1702 = 0;
    }
    mff0.sub_0d0ac00();
    m16f8->sub_0d21980();
    if (!(m40 >> 31 & 1)) {
        void* x0_9 = m1630;
        if (x0_9) {
            V4 q1_1 = vOne(data_1cc6e88.m0);
            fr0.m0 = vMul(m1720, vDup(q1_1, 0));
            put<26, unsigned long, float, float>(&frh, x0_9, (unsigned long)&fr0, 0.0f, vGet(q1_1, 0));
        }
    }
    sub_0d0ac50();
}
}

namespace at_d0b0c0 {
struct C_d0b0c0_2;
struct C_d0b0c0_3;
struct C_d0b0c0;
struct C_d0b0c0_1;
struct C_d0b0c0_2 {
    void sub_07cdea0(void*);
};
struct C_d0b0c0_3 {
    void sub_07cdea0(void*);
};
struct C_d0b0c0 {
    void f_d0b0c0();
    char _0[0x1680];
    C_d0b0c0_1* m1680;
    char _1688[0x79];
    unsigned char m1701;
    unsigned char m1702;
    char _1703[0x2d];
    C_d0b0c0_2 m1730;
    char _1731[0x13f];
    C_d0b0c0_3 m1870;
};
struct C_d0b0c0_1 {
    char _0[0xcc];
    unsigned short mcc;
};
void C_d0b0c0::f_d0b0c0() {
    if (m1701 != 0) {
        C_d0b0c0_1* x8_3 = m1680;
        x8_3->mcc = 0;
        *(unsigned short*)((char*)x8_3 + 219) = 0;
        m1730.sub_07cdea0(this);
        m1701 = 0;
    }
    if (m1702 != 0) {
        C_d0b0c0_1* x8_7 = m1680;
        x8_7->mcc = 0;
        *(unsigned short*)((char*)x8_7 + 219) = 0;
        m1870.sub_07cdea0(this);
        m1702 = 0;
    }
}
}

namespace at_d0b140 {
struct C_d0b140_5;
struct C_d0b140;
struct C_d0b140_1;
struct C_d0b140_2;
struct C_d0b140_3;
struct C_d0b140_4;
struct C_d0b140_5 {
    C_d0b140_5* sub_0d0a3f0(unsigned char);
};
struct C_d0b140 {
    void sub_0d0b1f0();
    void* f_d0b140(unsigned char p1, unsigned char p2);
    char _0[0xff0];
    C_d0b140_5 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x6c2];
    C_d0b140_3* m16c0;
};
struct C_d0b140_1 {
    void* m0;
    unsigned long m8;
};
struct C_d0b140_2 {
    void* m0;
    unsigned long m8;
};
struct C_d0b140_3 {
    char _0[0x58];
    C_d0b140_4* m58;
};
struct C_d0b140_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9fab;
extern char data_16dc7b9;
void* C_d0b140::f_d0b140(unsigned char p1, unsigned char p2) {
    C_d0b140_1 fr10;
    C_d0b140_2 fr0;
    unsigned char x19_1 = p1;
    if (p1 == 19) {
        sub_0d0b1f0();
        C_d0b140_3* x8_2 = m16c0;
        fr0.m0 = &data_16c9fab;
        fr0.m8 = 11;
        C_d0b140_4* x0_2 = x8_2->m58;
        if (x0_2) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4ee0(&fr10, &fr0);
        }
    }
    C_d0b140_5* x0_3 = &mff0;
    if (!(p2 >> 0 & 1) || mffd != (unsigned long)x19_1) {
        x0_3 = x0_3->sub_0d0a3f0(x19_1);
    }
    return x0_3;
}
}

namespace at_d0b9f0 {
struct C_d0b9f0;
struct C_d0b9f0_1;
struct C_d0b9f0_2;
struct C_d0b9f0_3;
struct C_d0b9f0_4;
struct C_d0b9f0_5;
struct C_d0b9f0_6;
struct C_d0b9f0 {
    void f_d0b9f0();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x118];
    void* m130;
    char _138[0x1508];
    void* m1640;
    Owner* m1648;
};
struct C_d0b9f0_1 {
    void sub_085a4c0() noexcept;
};
struct C_d0b9f0_2 {
    void sub_1047430(void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_d0b9f0_3 {
    void sub_0d1ac60(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_d0b9f0_4 {
    void* m0;
    unsigned long m8;
};
struct C_d0b9f0_5 {
    void sub_0d0a5b0(void*, void*);
    void* m0;
    C_d0b9f0_1* m8;
};
struct C_d0b9f0_6 {
    void* m0;
    Owner* m8;
    void* m10;
};
extern char data_16d9199;
void C_d0b9f0::f_d0b9f0() {
    C_d0b9f0_1* x19_1;
    Owner* x19_2;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x21_1;
    Owner* x21_2;
    void* x2_3;
    void* x8_4;
    void* x8_7;
    Owner* x9_3;
    C_d0b9f0_2 fr48;
    C_d0b9f0_3 fr38;
    C_d0b9f0_4 fr28;
    C_d0b9f0_5 fr18;
    C_d0b9f0_6 fr0;
    fr48.sub_1047430(m130, 0);
    fr28.m0 = &data_16d9199;
    fr28.m8 = 16;
    {
    auto c01_ = [&]() INLINE {
        Owner* x19_3e = fr48.m8;
        if (x19_3e) {
            x19_3e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr18.sub_0d0a5b0(m8, m10);
    x2_3 = fr18.m0;
    x19_1 = fr18.m8;
    x8_4 = fr48.m0;
    x21_1 = fr48.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    fr0.m0 = x8_4;
    fr0.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    fr0.m10 = fr48.m10;
    {
    auto c11_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
        fr18.m8->sub_085a4c0();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr38.sub_0d1ac60(&fr28, x2_3, &fr0);
    c11.on = false;
    }
    c01.on = false;
    }
    x8_7 = fr38.m0;
    x9_3 = fr38.m8;
    fr38.m0 = nullptr;
    fr38.m8 = nullptr;
    x21_2 = m1648;
    m1640 = x8_7;
    m1648 = x9_3;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x20_2 = fr38.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
    fr18.m8->sub_085a4c0();
    x19_2 = fr48.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_d0bcb0 {
struct C_d0bcb0_3;
struct C_d0bcb0;
struct C_d0bcb0_1;
struct C_d0bcb0_2;
struct C_d0bcb0_3 {
};
struct C_d0bcb0 {
    void f_d0bcb0();
    char _0[0x1640];
    C_d0bcb0_3 m1640;
    char _1641[0x1f];
    void* m1660;
    Owner* m1668;
    void* m1670;
    Owner* m1678;
};
struct C_d0bcb0_1 {
    void sub_01769b0(void*, void*, void*);
    void sub_01771b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_d0bcb0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16ceceb;
extern char data_16e6f94;
void C_d0bcb0::f_d0bcb0() {
    C_d0bcb0_1 fr10;
    C_d0bcb0_2 fr0;
    fr0.m0 = &data_16e6f94;
    fr0.m8 = 27;
    fr10.sub_01769b0(this, &fr0, &m1640);
    void* x20_1 = &m1660;
    void* x8_5 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x21_1 = m1668;
    m1660 = x8_5;
    m1668 = x9_2;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr10.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr0.m0 = &data_16ceceb;
    fr0.m8 = 27;
    fr10.sub_01771b0(this, &fr0, x20_1);
    void* x8_9 = fr10.m0;
    Owner* x9_3 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_2 = m1678;
    m1670 = x8_9;
    m1678 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_d0f330 {
struct C_d0f330_3;
struct C_d0f330;
struct C_d0f330_1;
struct C_d0f330_2;
struct C_d0f330_3 {
    void sub_0d0f360(void*, float);
};
struct C_d0f330 {
    C_d0f330_1 f_d0f330(void* x1, C_d0f330_2* x2);
    char _0[0x8];
    C_d0f330_3 m8;
};
struct C_d0f330_1 {
    C_d0f330_1() {}
    C_d0f330_1(const C_d0f330_1&);
    void* m0;
    void* m8;
};
struct C_d0f330_2 {
    float m0;
};
C_d0f330_1 C_d0f330::f_d0f330(void* x1, C_d0f330_2* x2) {
    C_d0f330_1 result;
    m8.sub_0d0f360(x1, x2->m0);
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_d0f360 {
struct C_d0f360_0;
struct C_d0f360_1;
struct C_d0f360_0 {
    char _0[0x16e0];
    void* m16e0;
};
struct C_d0f360_1 {
    C_d0f360_0* m0;
    Owner* m8;
};
void sub_085a4c0(void*);
void sub_0decf40(void*, void*, float);
LOCAL void f_d0f360(C_d0f360_1* x0, void* x1, float s0) {
    Owner* x19_1;
    C_d0f360_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_0decf40(x21_2->m16e0, x1, s0);
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d0f530 {
struct C_d0f530;
struct C_d0f530_1;
struct C_d0f530_2;
struct C_d0f530_3;
struct C_d0f530_4;
struct C_d0f530_5;
struct C_d0f530_6;
struct C_d0f530 {
    unsigned f_d0f530(C_d0f530_5* x1, C_d0f530_6* x2);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_d0f530_1 {
    void* m0;
    Owner* m8;
};
struct C_d0f530_2 {
    C_d0f530_3* m0;
    void* m8;
};
struct C_d0f530_3 {
    unsigned char m0;
};
struct C_d0f530_4 {
    unsigned char m0;
};
struct C_d0f530_5 {
    unsigned long m0;
};
struct C_d0f530_6 {
    C_d0f530_2* m0;
};
void sub_0d0f5e0(unsigned, void*);
extern C_d0f530_4 data_16d282e;
extern char data_16d2836;
unsigned C_d0f530::f_d0f530(C_d0f530_5* x1, C_d0f530_6* x2) {
    C_d0f530_2* x10_1 = x2->m0;
    C_d0f530_3* x9_1 = x10_1->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x10_1->m8 != 8) {
        return 0;
    }
    unsigned long x0_2 = x1->m0;
    C_d0f530_4* x10_4 = &data_16d282e;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16d2836) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    Owner* x8_2 = m10;
    C_d0f530_1 fr0;
    fr0.m0 = m8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_weak();
    }
    sub_0d0f5e0((unsigned)x0_2, &fr0);
    Owner* x0_3 = fr0.m8;
    if (x0_3) {
        x0_3->__release_weak();
    }
    return 1;
}
}

}
// family 0x0d01690 _ZN3per9at_d016908C_d016908f_d01690EPv
// family 0x0d02c50 _ZN3per9at_d02c508C_d02c508f_d02c50Ev
// family 0x0d02ca0 _ZN3per9at_d02ca08C_d02ca08f_d02ca0Ev
// family 0x0d02f30 _ZN3per9at_d02f308C_d02f308f_d02f30EPNS0_10C_d02f30_3EPvS4_S4_
// family 0x0d02ff0 _ZN3per9at_d02ff08f_d02ff0EPNS0_10C_d02ff0_1Ej
// family 0x0d03080 _ZN3per9at_d030808C_d030808f_d03080Ev
// family 0x0d030b0 _ZN3per9at_d030b08C_d030b08f_d030b0Ev
// family 0x0d04e50 _ZN3per9at_d04e508C_d04e508f_d04e50EPvS2_
// family 0x0d06990 _ZN3per9at_d069908C_d069908f_d06990Ejjj
// family 0x0d07260 _ZN3per9at_d072608f_d07260EPvS1_
// family 0x0d072d0 _ZN3per9at_d072d08C_d072d08f_d072d0Ev
// family 0x0d07420 _ZN3per9at_d074208f_d07420Ev
// family 0x0d07440 _ZN3per9at_d074408C_d074408f_d07440Ev
// family 0x0d07460 _ZN3per9at_d074608C_d074608f_d07460Em
// family 0x0d09a60 _ZN3per9at_d09a608C_d09a608f_d09a60Ev
// family 0x0d09e30 _ZN3per9at_d09e308C_d09e308f_d09e30Ev
// family 0x0d0a970 _ZN3per9at_d0a9708C_d0a9708f_d0a970Ev
// family 0x0d0b0c0 _ZN3per9at_d0b0c08C_d0b0c08f_d0b0c0Ev
// family 0x0d0b140 _ZN3per9at_d0b1408C_d0b1408f_d0b140Ehh
// family 0x0d0b9f0 _ZN3per9at_d0b9f08C_d0b9f08f_d0b9f0Ev
// family 0x0d0bcb0 _ZN3per9at_d0bcb08C_d0bcb08f_d0bcb0Ev
// family 0x0d0f330 _ZN3per9at_d0f3308C_d0f3308f_d0f330EPvPNS0_10C_d0f330_2E
// family 0x0d0f360 _ZN3per9at_d0f3608f_d0f360EPNS0_10C_d0f360_1EPvf
// family 0x0d0f530 _ZN3per9at_d0f5308C_d0f5308f_d0f530EPNS0_10C_d0f530_5EPNS0_10C_d0f530_6E
