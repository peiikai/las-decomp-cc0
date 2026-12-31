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

namespace per {
namespace at_511d10 {
struct C_511d10;
struct C_511d10_1;
struct C_511d10_2;
struct C_511d10_3;
struct C_511d10_4;
struct C_511d10 {
    void sub_0fac040();
    void f_511d10() noexcept;
    char _0[0x109d];
    unsigned char m109d;
    char _109e[0x402];
    C_511d10_3* m14a0;
    char _14a8[0x78];
    unsigned char m1520;
};
struct C_511d10_1 {
    void* m0;
    unsigned long m8;
};
struct C_511d10_2 {
    void* m0;
    unsigned long m8;
};
struct C_511d10_3 {
    char _0[0x58];
    C_511d10_4* m58;
};
struct C_511d10_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e801c;
void C_511d10::f_511d10() noexcept {
    C_511d10_1 fr10;
    C_511d10_2 fr0;
    m1520 = 1;
    if (m109d != 8) {
        C_511d10_3* x20_1 = m14a0;
        fr0.m0 = &data_16e801c;
        fr0.m8 = 13;
        C_511d10_4* x0_1 = x20_1->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_511d10_4* x0_2 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
        sub_0fac040();
    }
}
}

namespace at_515950 {
struct C_515950_1;
struct C_515950;
struct C_515950_1 {
    void sub_002c060(unsigned);
};
struct C_515950 {
    void sub_001de40() noexcept;
    void f_515950() noexcept;
    char _0[0x260];
    C_515950_1 m260;
    char _261[0x1238];
    unsigned char m1499;
};
void C_515950::f_515950() noexcept {
    m260.sub_002c060(m1499);
    sub_001de40();
}
}

namespace at_516830 {
struct C_516830_2;
struct C_516830_3;
struct C_516830;
struct C_516830_1;
struct C_516830_4;
struct C_516830_2 {
    void sub_002c060(unsigned);
};
struct C_516830_3 {
    void sub_0517190(unsigned);
};
struct C_516830 {
    void f_516830();
    char _0[0x80];
    C_516830_1* m80;
    char _88[0x1d8];
    C_516830_2 m260;
    char _261[0xdff];
    C_516830_3 m1060;
    char _1061[0x3ef];
    C_516830_4* m1450;
    char _1458[0x38];
    unsigned long m1490;
    unsigned char m1498;
};
struct C_516830_1 {
    void sub_0fb68e0(void*);
};
struct C_516830_4 {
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
void C_516830::f_516830() {
    m1450->v24();
    C_516830_1* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb68e0(&m260);
    }
    m1490 = 0xffff0000bf800000ul;
    m1498 = 1;
    m260.sub_002c060(2);
    m1060.sub_0517190(0);
}
}

namespace at_517eb0 {
struct C_517eb0_1;
struct C_517eb0;
struct C_517eb0_2;
struct C_517eb0_1 {
    void sub_0517190(unsigned);
};
struct C_517eb0 {
    void f_517eb0();
    char _0[0x1060];
    C_517eb0_1 m1060;
    char _1061[0x3af];
    C_517eb0_2* m1410;
};
struct C_517eb0_2 {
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
void C_517eb0::f_517eb0() {
    if (m1410->v23(0) >> 0 & 1) {
        m1060.sub_0517190(2);
        return;
    }
}
}

namespace at_518000 {
struct C_518000_1;
struct C_518000;
struct C_518000_1 {
    void sub_0517190(unsigned);
};
struct C_518000 {
    void f_518000();
    char _0[0x1060];
    C_518000_1 m1060;
    char _1061[0x433];
    short m1494;
    short m1496;
};
void C_518000::f_518000() {
    if ((int)m1494 < (int)m1496) {
        return;
    }
    m1060.sub_0517190(3);
}
}

namespace at_518120 {
struct C_518120_1;
struct C_518120;
struct C_518120_2;
struct C_518120_1 {
    void sub_0517190(unsigned);
};
struct C_518120 {
    void f_518120();
    char _0[0x1060];
    C_518120_1 m1060;
    char _1061[0x3af];
    C_518120_2* m1410;
};
struct C_518120_2 {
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
void C_518120::f_518120() {
    if (m1410->v23(0) >> 0 & 1) {
        m1060.sub_0517190(0);
        return;
    }
}
}

namespace at_5182b0 {
struct C_5182b0;
struct C_5182b0_1;
struct C_5182b0_3;
struct C_5182b0_2;
struct C_5182b0 {
    void f_5182b0();
    char _0[0x8];
    C_5182b0_2* m8;
    Owner* m10;
};
struct C_5182b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_5182b0_3 {
    void sub_0517190(unsigned);
};
struct C_5182b0_2 {
    char _0[0x1060];
    C_5182b0_3 m1060;
};
void C_5182b0::f_5182b0() {
    Owner* x0_1 = m10;
    if (x0_1) {
        C_5182b0_1* x0_2 = (C_5182b0_1*)x0_1->lock();
        if (x0_2) {
            C_5182b0_2* x8_1 = m8;
            if (x8_1) {
                x8_1->m1060.sub_0517190(0);
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_518770 {
struct C_518770_1;
struct C_518770;
struct C_518770_1 {
    void sub_0517190(unsigned);
};
struct C_518770 {
    void sub_0516db0(unsigned, void*);
    void f_518770(unsigned long x1, void* x2);
    char _0[0x1060];
    C_518770_1 m1060;
    char _1061[0xc];
    unsigned char m106d;
};
void C_518770::f_518770(unsigned long x1, void* x2) {
    sub_0516db0((unsigned)x1, x2);
    if (m106d != 0) {
        return;
    }
    m1060.sub_0517190(1);
}
}

namespace at_5189b0 {
struct C_5189b0;
struct C_5189b0_1;
struct C_5189b0_2;
struct C_5189b0 {
    unsigned long f_5189b0(C_5189b0_2* x1);
    char _0[0x106d];
    unsigned char m106d;
};
struct C_5189b0_1 {
    char _0[0xd];
    unsigned char md;
};
struct C_5189b0_2 {
    char _0[0x20];
    C_5189b0_1* m20;
    void* m28;
};
unsigned long sub_00b3d40(unsigned, void*);
unsigned long C_5189b0::f_5189b0(C_5189b0_2* x1) {
    C_5189b0_1* x8_1 = x1->m20;
    void* x1_1 = x1->m28;
    unsigned long x0_2 = sub_00b3d40(x8_1->md, x1_1);
    unsigned long x8_2 = (unsigned)x0_2 >> 8 & 255;
    if (((unsigned)x0_2 & 255) == 1) {
        unsigned t2 = m106d;
        x0_2 = t2 != 11;
        x8_2 = (t2 == 11 ? 0 : (unsigned)x8_2);
    }
    return (unsigned long long)x0_2 & 255 | ((unsigned long long)x8_2 << 8);
}
}

namespace at_518df0 {
struct C_518df0;
struct C_518df0_1;
struct C_518df0_2;
struct C_518df0 {
    unsigned f_518df0(void* x1);
    C_518df0_2* m0;
    Owner* m8;
};
struct C_518df0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_518df0_2 {
    unsigned sub_05168a0(void*);
    char _0[0x43];
    unsigned char m43;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_518df0::f_518df0(void* x1) {
    Owner* x0_1;
    C_518df0_1* x0_2;
    unsigned x0_4;
    unsigned x20_2;
    C_518df0_2* x21_2;
    bool x23_1;
    auto cw_ = [&]() INLINE {
        if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto L518ea4;
    }
n1:;
    x0_2 = (C_518df0_1*)x0_1->lock();
    if (!x0_2) {
        goto L518ea4;
    }
n2:;
    x21_2 = m0;
    ((Owner*)x0_2)->__add_shared();
    x23_1 = x21_2 && (x21_2->m43 & 64) == 0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L518eb4;
    }
n3:;
    if (x23_1 == 0) {
        goto L518e74;
    }
L518e60:;
    cw.on = true;
    x0_4 = x21_2->sub_05168a0(x1);
    cw.on = false;
    x20_2 = x0_4;
    goto L518e78;
L518e74:;
    x20_2 = 0;
L518e78:;
    ((Owner*)x0_2)->__release_shared();
L518e8c:;
    return (unsigned long)(x20_2 & 1);
L518ea4:;
    x20_2 = 0;
    goto L518e8c;
L518eb4:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L518e60;
    }
n6:;
    x20_2 = 0;
    goto L518e78;
}
}

namespace at_51d120 {
struct C_51d120_6;
struct C_51d120_4;
struct C_51d120_5;
struct C_51d120_3;
struct C_51d120;
struct C_51d120_1;
struct C_51d120_2;
struct C_51d120_6 {
    void sub_017ccf0();
};
struct C_51d120_4 {
    void sub_015c960();
};
struct C_51d120_5 {
};
struct C_51d120_3 {
};
struct C_51d120 {
    void sub_051bd70();
    void f_51d120();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_51d120_3 m1000;
    char _1001[0x1f];
    C_51d120_2* m1020;
    char _1028[0x5a0];
    Owner* m15c8;
    char _15d0[0x20];
    void* m15f0;
    char _15f8[0x30];
    Owner* m1628;
    char _1630[0x70];
    C_51d120_4 m16a0;
    char _16a1[0x4f];
    void* m16f0;
    char _16f8[0x28];
    C_51d120_5 m1720;
    char _1721[0x1f];
    C_51d120_1* m1740;
    char _1748[0x20];
    Owner* m1768;
    char _1770[0x8];
    Owner* m1778;
    char _1780[0x8];
    Owner* m1788;
    char _1790[0x8];
    Owner* m1798;
    char _17a0[0x8];
    Owner* m17a8;
    char _17b0[0x8];
    Owner* m17b8;
    char _17c0[0x8];
    Owner* m17c8;
    C_51d120_6 m17d0;
    char _17d1[0xa7];
    Owner* m1878;
    char _1880[0x8];
    Owner* m1888;
    char _1890[0x8];
    Owner* m1898;
    char _18a0[0x8];
    Owner* m18a8;
    char _18b0[0x8];
    Owner* m18b8;
};
struct C_51d120_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_51d120_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b71620;
extern char data_1b94920;
extern char data_1b94ab0;
void C_51d120::f_51d120() {
    Owner* x20_1 = m18b8;
    m0 = &data_1b94920;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m18a8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1898;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1888;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1878;
    if (x20_5) {
        x20_5->__release_shared();
    }
    m17d0.sub_017ccf0();
    Owner* x20_6 = m17c8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m17b8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m17a8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1798;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1788;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1778;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1768;
    if (x20_12) {
        x20_12->__release_shared();
    }
    C_51d120_1* x0_2 = m1740;
    m16f0 = &data_1b94ab0;
    if ((void*)&m1720 == (void*)x0_2) {
        x0_2->v4();
    } else {
        if (x0_2) {
            x0_2->v5();
        }
    }
    m16a0.sub_015c960();
    Owner* x20_13 = m1628;
    m15f0 = &data_1b71620;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m15c8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    C_51d120_2* x0_4p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    sub_051bd70();
}
}

}
// family 0x0511d10 _ZN3per9at_511d108C_511d108f_511d10Ev
// family 0x0515950 _ZN3per9at_5159508C_5159508f_515950Ev
// family 0x0516830 _ZN3per9at_5168308C_5168308f_516830Ev
// family 0x0517eb0 _ZN3per9at_517eb08C_517eb08f_517eb0Ev
// family 0x0518000 _ZN3per9at_5180008C_5180008f_518000Ev
// family 0x0518120 _ZN3per9at_5181208C_5181208f_518120Ev
// family 0x05182b0 _ZN3per9at_5182b08C_5182b08f_5182b0Ev
// family 0x0518770 _ZN3per9at_5187708C_5187708f_518770EmPv
// family 0x05189b0 _ZN3per9at_5189b08C_5189b08f_5189b0EPNS0_10C_5189b0_2E
// family 0x0518df0 _ZN3per9at_518df08C_518df08f_518df0EPv
// family 0x051d120 _ZN3per9at_51d1208C_51d1208f_51d120Ev
