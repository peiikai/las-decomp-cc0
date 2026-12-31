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
namespace at_533e90 {
struct C_533e90_5;
struct C_533e90_6;
struct C_533e90_1;
struct C_533e90;
struct C_533e90_2;
struct C_533e90_3;
struct C_533e90_4;
struct C_533e90_5 {
    void sub_07c5ec0(void*);
};
struct C_533e90_6 {
    void sub_07c5ec0(void*);
};
struct C_533e90_1 {
    void sub_0536610(void*);
};
struct C_533e90 {
    void f_533e90();
    char _0[0x40];
    unsigned m40;
    char _44[0x5c];
    unsigned short ma0;
    char _a2[0x2a];
    float mcc;
    unsigned char md0;
    char _d1[0x2f];
    void* m100;
    void* m108;
    char _110[0xa78];
    C_533e90_5 mb88;
    char _b89[0x307];
    C_533e90_6 me90;
    char _e91[0x8ef];
    C_533e90_3* m1780;
    char _1788[0x118];
    C_533e90_1 m18a0;
    char _18a1[0x1df];
    float m1a80;
};
struct C_533e90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_533e90_3 {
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
struct C_533e90_4 {
    void* m0;
    C_533e90* m8;
    char _10[0x10];
    C_533e90_2* m20;
    char _28[0x8];
};
extern char data_1b959b8;
void C_533e90::f_533e90() {
    float s0_1;
    void* t2;
    C_533e90_1* x0_3;
    C_533e90_2* x0_4p;
    C_533e90_3* x0_5;
    bool x8_11;
    C_533e90_4 fr0;
    mb88.sub_07c5ec0(this);
    me90.sub_07c5ec0(this);
    if (m40 >> 30 == 0) {
        t2 = m100;
        if (m108 != t2) {
            x0_3 = &m18a0;
            fr0.m0 = &data_1b959b8;
            fr0.m8 = this;
            fr0.m20 = (C_533e90_2*)&fr0;
            {
            auto c4_ = [&]() INLINE {
                C_533e90_2* x0_7e = fr0.m20;
                if ((void*)&fr0 == (void*)x0_7e) {
                    x0_7e->v4();
                } else {
                    if (x0_7e) {
                        x0_7e->v5();
                    }
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_3->sub_0536610(&fr0);
            c4.on = false;
            }
            x0_4p = fr0.m20;
            if ((void*)&fr0 == (void*)x0_4p) {
                x0_4p->v4();
            } else {
                if (x0_4p) {
                    x0_4p->v5();
                }
            }
        }
        if (ma0 == 53 && (md0 | 1) == 3) {
            s0_1 = mcc;
            m1a80 = s0_1;
            if (s0_1 != 0.0f) {
                x0_5 = m1780;
                x8_11 = isActive((const void*)x0_5);
                x0_5->m40 = x0_5->m40 & 0xfffffffe;
                if (x8_11 != isActive((const void*)x0_5)) {
                    [&]() INLINE noexcept { x0_5->v10(); }();
                }
            }
        }
    }
}
}

namespace at_5357b0 {
struct C_5357b0;
struct C_5357b0_1;
struct C_5357b0_2;
struct C_5357b0 {
    void f_5357b0(C_5357b0_2* x1);
    char _0[0x28];
    void* m28;
    C_5357b0_1* m30;
};
struct C_5357b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_5357b0_2 {
    void* m0;
    C_5357b0_1* m8;
};
void C_5357b0::f_5357b0(C_5357b0_2* x1) {
    void* x9_1 = x1->m0;
    C_5357b0_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_5357b0_1* x19_1 = m30;
    m28 = x9_1;
    m30 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_5364a0 {
struct C_5364a0_0;
struct C_5364a0_1;
struct C_5364a0_2;
struct C_5364a0_3;
struct C_5364a0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_5364a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_5364a0_2 {
    char _0[0x2b8];
    C_5364a0_1* m2b8;
};
struct C_5364a0_3 {
    char _0[0xd8];
    unsigned md8;
    char _dc[0x4];
    C_5364a0_2* me0;
    Owner* me8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void f_5364a0(C_5364a0_3* x0) {
    Owner* x0_1;
    Owner* x0_2;
    C_5364a0_0* x0_3;
    C_5364a0_1* x0_4;
    unsigned x1_1;
    C_5364a0_2* x8_2;
    bool x9_4;
    auto cw_ = [&]() INLINE {
        if (!__atomic_fetch_sub((unsigned long*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL)) {
            x0_3->v2();
            ((Owner*)x0_3)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0->md8 != 0) {
        goto L5364e0;
    }
L5364c0:;
    x0_1 = x0->me8;
    x0->me0 = nullptr;
    x0->me8 = nullptr;
    if (x0_1) {
        goto L5364f8;
    }
n2:;
    return;
L5364e0:;
    x0_2 = x0->me8;
    if (!x0_2) {
        goto L5364f0;
    }
n3:;
    x0_3 = (C_5364a0_0*)x0_2->lock();
    if (x0_3) {
        goto L53650c;
    }
L5364f0:;
    x0->md8 = 0;
    goto L5364c0;
L5364f8:;
    x0_1->__release_weak();
    return;
L53650c:;
    x8_2 = x0->me0;
    ((Owner*)x0_3)->__add_shared();
    x9_4 = isAlive((const void*)x8_2);
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L536598;
    }
n5:;
    if (x9_4 == 0) {
        goto L536564;
    }
L536550:;
    x0_4 = x8_2->m2b8;
    x1_1 = x0->md8;
    cw.on = true;
    x0_4->v5(x1_1);
    cw.on = false;
L536564:;
    x0->md8 = 0;
    ((Owner*)x0_3)->__release_shared();
    goto L5364c0;
L536598:;
    x0_3->v2();
    ((Owner*)x0_3)->__release_weak();
    x8_2 = x8_2;
    if (x9_4 >> 0 & 1) {
        goto L536550;
    }
    goto L536564;
}
}

namespace at_536dc0 {
struct C_536dc0;
struct C_536dc0_1;
struct C_536dc0_2;
struct C_536dc0 {
    void f_536dc0();
    C_536dc0_1* m0;
    char _8[0x28];
    C_536dc0_2* m30;
    char _38[0x8];
    unsigned char m40;
};
struct C_536dc0_1 {
    void sub_05364a0();
    void* m0;
    void* m8;
};
struct C_536dc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
void C_536dc0::f_536dc0() {
    C_536dc0_1* x19_1 = m0;
    void* x8_1 = x19_1->m0;
    void* x21_1 = x19_1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    C_536dc0_2* x0_1 = m30;
    if (x0_1) {
        x0_1->v6();
        if (m40 != 0) {
            x19_1->sub_05364a0();
            return;
        }
        return;
    }
}
}

namespace at_536f30 {
struct C_536f30_5;
struct C_536f30_1;
struct C_536f30_6;
struct C_536f30;
struct C_536f30_2;
struct C_536f30_3;
struct C_536f30_4;
struct C_536f30_5 {
    void sub_0535830(unsigned);
};
struct C_536f30_1 {
    void sub_0537000(void*, void*);
};
struct C_536f30_6 {
};
struct C_536f30 {
    void f_536f30();
    char _0[0xff0];
    C_536f30_5 mff0;
    char _ff1[0x4cf];
    C_536f30_6 m14c0;
    char _14c1[0xf];
    void* m14d0;
    char _14d8[0x3c8];
    C_536f30_1 m18a0;
};
struct C_536f30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_536f30_3 {
    void* m0;
    void* m8;
};
struct C_536f30_4 {
    void* m0;
    C_536f30* m8;
    char _10[0x10];
    C_536f30_2* m20;
    char _28[0x8];
};
extern char data_1b95a48;
void C_536f30::f_536f30() {
    C_536f30_1* x0_2;
    C_536f30_2* x0_3p;
    void* x8_1;
    C_536f30_3 fr30;
    C_536f30_4 fr0;
    mff0.sub_0535830(0);
    x8_1 = m14d0;
    fr30.m0 = &m14c0;
    fr30.m8 = x8_1;
    fr0.m0 = &data_1b95a48;
    fr0.m8 = this;
    x0_2 = &m18a0;
    fr0.m20 = (C_536f30_2*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_536f30_2* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_2->sub_0537000(&fr30, &fr0);
    c3.on = false;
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

namespace at_537c70 {
struct C_537c70;
struct C_537c70_1;
struct C_537c70_2;
struct C_537c70 {
    void f_537c70();
    C_537c70_1* m0;
    char _8[0x28];
    C_537c70_2* m30;
};
struct C_537c70_1 {
    void* m0;
    void* m8;
};
struct C_537c70_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
void C_537c70::f_537c70() {
    C_537c70_1* x9_1 = m0;
    void* x8_1 = x9_1->m0;
    void* x20_1 = x9_1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    C_537c70_2* x0_1 = m30;
    if (x0_1) {
        x0_1->v6();
        return;
    }
}
}

namespace at_537d30 {
struct C_537d30;
struct C_537d30_1;
struct C_537d30 {
    void f_537d30();
    char _0[0x1c8];
    C_537d30_1* m1c8;
    Owner* m1d0;
};
struct C_537d30_1 {
    void sub_081ac60();
};
void C_537d30::f_537d30() {
    C_537d30_1* x0_1 = m1c8;
    if (x0_1) {
        x0_1->sub_081ac60();
    }
    m1c8 = nullptr;
    Owner* x8_1 = m1d0;
    m1d0 = nullptr;
    if (x8_1) {
        x8_1->__release_shared();
    }
}
}

namespace at_537e40 {
struct C_537e40;
struct C_537e40_2;
struct C_537e40_1;
struct C_537e40 {
    void f_537e40();
    char _0[0x8];
    C_537e40_1* m8;
};
struct C_537e40_2 {
    void sub_0535830(unsigned);
};
struct C_537e40_1 {
    char _0[0xff0];
    C_537e40_2 mff0;
    char _ff1[0x4ea];
    unsigned char m14db;
};
void C_537e40::f_537e40() {
    C_537e40_1* x8_1 = m8;
    unsigned x1_1 = x8_1->m14db;
    if (x1_1 != 20) {
        x8_1->mff0.sub_0535830(x1_1);
        x8_1->m14db = 20;
    }
}
}

namespace at_53a580 {
struct C_53a580;
struct C_53a580_1;
struct C_53a580_2;
struct C_53a580_3;
struct C_53a580_4;
struct C_53a580_5;
struct C_53a580_6;
struct C_53a580 {
    void f_53a580(C_53a580_5* x1);
    C_53a580_2* m0;
    char _8[0x28];
    C_53a580_6* m30;
};
struct C_53a580_1 {
    char _0[0x43];
    unsigned char m43;
};
struct C_53a580_2 {
    C_53a580_1* m0;
    Owner* m8;
};
struct C_53a580_3 {
    bool sub_109f7b0(void*);
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_53a580_4 {
    void* m0;
    unsigned long m8;
};
struct C_53a580_5 {
    void* m0;
};
struct C_53a580_6 {
    void sub_016e470(unsigned, unsigned);
};
extern char data_16dad2d;
extern char data_16e1395;
void C_53a580::f_53a580(C_53a580_5* x1) {
    unsigned x0_2;
    bool x0_4;
    Owner* x21_1;
    bool x22_1;
    C_53a580_1* x8_1;
    C_53a580_2* x9_1;
    C_53a580_3 fr18;
    C_53a580_4 fr8;
    x9_1 = m0;
    x8_1 = x9_1->m0;
    x21_1 = x9_1->m8;
    if (x21_1) {
        x21_1->__add_shared();
    }
    x22_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x22_1 && m30) {
        fr18.m0 = x1->m0;
        fr8.m0 = &data_16e1395;
        fr8.m8 = 10;
        cw.on = true;
        x0_2 = fr18.sub_109f860(&fr8);
        cw.on = false;
        fr18.m0 = x1->m0;
        fr8.m0 = &data_16dad2d;
        fr8.m8 = 7;
        {
        auto c8_ = [&]() INLINE {
        };
        Guard<decltype(c8_)> c8{c8_, true};
        x0_4 = fr18.sub_109f7b0(&fr8);
        c8.on = false;
        }
        m30->sub_016e470(x0_2, x0_4);
    }
}
}

namespace at_53bdb0 {
struct C_53bdb0;
struct C_53bdb0_1;
struct C_53bdb0 {
    void f_53bdb0();
    void* m0;
    void* m8;
    char _10[0xf8];
    C_53bdb0_1* m108;
    void* m110;
};
struct C_53bdb0_1 {
    void sub_053be60(void*);
};
void C_53bdb0::f_53bdb0() {
    void* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m108->sub_053be60(m110);
}
}

namespace at_53d280 {
struct C_53d280;
struct C_53d280_1;
struct C_53d280 {
    bool f_53d280();
    C_53d280_1* m0;
    Owner* m8;
};
struct C_53d280_1 {
    bool sub_053d350();
};
bool C_53d280::f_53d280() {
    Owner* x0_1;
    Owner* x0_2;
    C_53d280_1* x0_3;
    bool x0_4;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->sub_053d350();
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 1;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_53d350 {
struct C_53d350;
struct C_53d350_1;
struct C_53d350_2;
struct C_53d350_3;
struct C_53d350_4;
struct C_53d350 {
    void sub_089b7e0(void*);
    void sub_0fac040();
    unsigned f_53d350();
    char _0[0xc8];
    unsigned char mc8;
    char _c9[0xb];
    unsigned md4;
    unsigned char md8;
    char _d9[0x177];
    C_53d350_2* m250;
};
struct C_53d350_1 {
    void* m0;
    unsigned long m8;
};
struct C_53d350_2 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_53d350_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_53d350_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_089a300();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c7a69;
extern char data_1b50000;
extern C_53d350_3 data_1cab410;
extern C_53d350_4 data_1cab430;
unsigned C_53d350::f_53d350() {
    unsigned x0_2;
    C_53d350_1 fr0;
    if (md8 != 3 || md4 == 0) {
        C_53d350_2* x0_1 = m250;
        if (x0_1 && x0_1->m78 != 4) {
            x0_1->sub_0022df0(nullptr);
        }
    }
    if (mc8 != 3) {
        x0_2 = 1;
    } else {
        if (!((unsigned long)__atomic_load_n(&data_1cab430.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab430) != 0) {
            data_1cab410.m0 = nullptr;
            data_1cab410.m18 = nullptr;
            data_1cab410.m8 = nullptr;
            data_1cab410.m10 = nullptr;
            sub_00001c0((void*)sub_089a300, &data_1cab410, &data_1b50000);
            __cxa_guard_release(&data_1cab430);
        }
        fr0.m0 = &data_16c7a69;
        fr0.m8 = 11;
        sub_089b7e0(&fr0);
        sub_0fac040();
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_53d4d0 {
struct C_53d4d0;
struct C_53d4d0_6;
struct C_53d4d0_1;
struct C_53d4d0_2;
struct C_53d4d0_3;
struct C_53d4d0_4;
struct C_53d4d0_5;
struct C_53d4d0 {
    void f_53d4d0(C_53d4d0_4* x1, C_53d4d0_5* x2);
    char _0[0x8];
    C_53d4d0_1* m8;
};
struct C_53d4d0_6 {
    void sub_0535830(unsigned);
};
struct C_53d4d0_1 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0xf4e];
    C_53d4d0_6 mff0;
    char _ff1[0x7bf];
    C_53d4d0_2* m17b0;
};
struct C_53d4d0_2 {
    char _0[0x160];
    C_53d4d0_3* m160;
    char _168[0x120];
    float m288;
};
struct C_53d4d0_3 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_53d4d0_4 {
    unsigned char m0;
};
struct C_53d4d0_5 {
    unsigned char m0;
};
void C_53d4d0::f_53d4d0(C_53d4d0_4* x1, C_53d4d0_5* x2) {
    C_53d4d0_1* x8_1 = m8;
    unsigned x10_1 = x8_1->ma0;
    unsigned x9_1 = x1->m0;
    unsigned x1_1 = x2->m0;
    if (x10_1 == 19 || x10_1 == 8) {
        if ((x9_1 | 1) != 5) {
            if (x9_1 < 2 || x1_1 >= 7) {
                x8_1->mff0.sub_0535830(x1_1);
                return;
            }
            C_53d4d0_2* x9_2 = x8_1->m17b0;
            float s0_1 = x9_2->m288;
            C_53d4d0_3* x9_3 = x9_2->m160;
            float s1_2 = x9_3->m4 + x9_3->m8;
            if (s0_1 > s1_2 * s1_2) {
                x8_1->mff0.sub_0535830(4);
                return;
            }
            x8_1->mff0.sub_0535830(6);
            return;
        }
        x8_1->mff0.sub_0535830(3);
        return;
    }
    if (x9_1 < 2 || x1_1 >= 7) {
        x8_1->mff0.sub_0535830(x1_1);
        return;
    }
    C_53d4d0_2* x9_4 = x8_1->m17b0;
    float s0_2 = x9_4->m288;
    C_53d4d0_3* x9_5 = x9_4->m160;
    float s1_5 = x9_5->m4 + x9_5->m8;
    if (s0_2 > s1_5 * s1_5) {
        x8_1->mff0.sub_0535830(4);
        return;
    }
    x8_1->mff0.sub_0535830(8);
}
}

namespace at_53d5a0 {
struct C_53d5a0 {
    void f_53d5a0(unsigned p1);
    char _0[0x14db];
    unsigned char m14db;
};
void C_53d5a0::f_53d5a0(unsigned p1) {
    m14db = p1;
}
}

namespace at_53d920 {
struct C_53d920_1;
struct C_53d920;
struct C_53d920_1 {
    void sub_0535830(unsigned);
};
struct C_53d920 {
    void f_53d920();
    char _0[0xff0];
    C_53d920_1 mff0;
    char _ff1[0x4cb];
    short m14bc;
    short m14be;
};
void C_53d920::f_53d920() {
    if ((int)m14bc < (int)m14be) {
        return;
    }
    mff0.sub_0535830(4);
}
}

namespace at_53ded0 {
struct C_53ded0;
struct C_53ded0_1;
struct C_53ded0 {
    void f_53ded0();
    char _0[0x17e0];
    C_53ded0_1* m17e0;
};
struct C_53ded0_1 {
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
    virtual void v27(float);
};
void C_53ded0::f_53ded0() {
    m17e0->v27(1.0f);
}
}

namespace at_53e110 {
struct C_53e110_2;
struct C_53e110;
struct C_53e110_1;
struct C_53e110_3;
struct C_53e110_2 {
    void sub_0535830(unsigned);
};
struct C_53e110 {
    void f_53e110();
    char _0[0xff0];
    C_53e110_2 mff0;
    char _ff1[0x4bf];
    C_53e110_3* m14b0;
    char _14b8[0x54];
    unsigned m150c;
    unsigned m1510;
    char _1514[0x2cc];
    C_53e110_1* m17e0;
};
struct C_53e110_1 {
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
struct C_53e110_3 {
    char _0[0x1a8];
    float m1a8;
};
void C_53e110::f_53e110() {
    float s0_1 = m14b0->m1a8;
    unsigned x8_2 = m1510;
    unsigned x9_1 = m150c;
    unsigned x10_1 = x8_2 - x9_1;
    unsigned x12_1 = (unsigned)(int)(s0_1 * (float)(int)x10_1);
    unsigned x12_2 = ((int)(x12_1 - 0) < 0 ? -x12_1 : x12_1);
    unsigned x12_3 = (x12_2 > 21474 ? x12_2 : 2147483647);
    unsigned x11_3 = (x12_3 > 11930464 ? x12_3 : 11930464);
    if (x11_3 != 2147483647) {
        if ((int)x10_1 <= (int)x11_3) {
            x8_2 = ((int)x10_1 < (int)-x11_3 ? x9_1 - x11_3 : x8_2);
        } else {
            x8_2 = x11_3 + x9_1;
        }
    }
    C_53e110_1* x0_1 = m17e0;
    m150c = x8_2;
    if (!(x0_1->v23(0) >> 0 & 1)) {
        return;
    }
    mff0.sub_0535830(8);
}
}

namespace at_53e3d0 {
struct C_53e3d0 {
    void f_53e3d0();
    char _0[0x1750];
    unsigned m1750;
};
void C_53e3d0::f_53e3d0() {
    m1750 = m1750 & 0xfffffffe;
}
}

namespace at_53e3e0 {
struct C_53e3e0;
struct C_53e3e0_1;
struct C_53e3e0_2;
struct C_53e3e0_3;
struct C_53e3e0_4;
struct C_53e3e0_5;
struct C_53e3e0 {
    void f_53e3e0();
    char _0[0x14b0];
    C_53e3e0_4* m14b0;
    char _14b8[0x20];
    unsigned char m14d8;
    unsigned char m14d9;
    char _14da[0x3a];
    unsigned m1514;
    unsigned m1518;
    char _151c[0x1a8];
    unsigned short m16c4;
    char _16c6[0x8a];
    unsigned m1750;
    char _1754[0x3c];
    C_53e3e0_2* m1790;
    char _1798[0x8];
    C_53e3e0_3* m17a0;
    char _17a8[0x38];
    C_53e3e0_1* m17e0;
    char _17e8[0x38];
    void* m1820;
    Owner* m1828;
};
struct C_53e3e0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_53e3e0_2 {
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
struct C_53e3e0_3 {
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
struct C_53e3e0_4 {
    char _0[0x1c0];
    float m1c0;
    char _1c4[0xc];
    float m1d0;
    unsigned m1d4;
};
struct C_53e3e0_5 {
    void* m0;
    Owner* m8;
};
void C_53e3e0::f_53e3e0() {
    float s0_1;
    C_53e3e0_1* x0_1;
    C_53e3e0_2* x0_2;
    C_53e3e0_3* x0_3;
    Owner* x20_1;
    Owner* x8_3;
    C_53e3e0_4* x8_8;
    C_53e3e0_5 fr0;
    m14d8 = 3;
    x0_1 = m17e0;
    fr0.m0 = m1820;
    x8_3 = m1828;
    fr0.m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
    s0_1 = m14b0->m1c0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, s0_1, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_8 = m14b0;
    x0_2 = m1790;
    m1514 = (unsigned)(int)x8_8->m1d0;
    m1518 = x8_8->m1d4;
    x0_2->v21(1);
    x0_3 = m17a0;
    x0_3->v21(1);
    m14d9 = 0;
    m1750 = m1750 & 0xfffffff3 | 1;
    m16c4 = 120;
}
}

namespace at_53e8e0 {
struct C_53e8e0;
struct C_53e8e0_1;
struct C_53e8e0_2;
struct C_53e8e0_3;
struct C_53e8e0 {
    void f_53e8e0();
    char _0[0x1750];
    unsigned m1750;
    char _1754[0x3c];
    C_53e8e0_1* m1790;
    char _1798[0x8];
    C_53e8e0_2* m17a0;
    char _17a8[0x38];
    C_53e8e0_3* m17e0;
};
struct C_53e8e0_1 {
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
struct C_53e8e0_2 {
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
struct C_53e8e0_3 {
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
    virtual void v27(float);
};
void C_53e8e0::f_53e8e0() {
    m17e0->v27(1.0f);
    m1790->v21(0);
    m17a0->v21(0);
    m1750 = m1750 & 0xfffffffe;
}
}

namespace at_53e950 {
struct C_53e950;
struct C_53e950_1;
struct C_53e950_2;
struct C_53e950_3;
struct C_53e950 {
    void f_53e950();
    char _0[0x14b0];
    C_53e950_3* m14b0;
    char _14b8[0x4c];
    unsigned m1504;
    unsigned m1508;
    char _150c[0x148];
    unsigned char m1654;
    char _1655[0x6f];
    unsigned short m16c4;
    char _16c6[0x8a];
    unsigned m1750;
    char _1754[0x8c];
    C_53e950_1* m17e0;
    char _17e8[0x28];
    void* m1810;
    Owner* m1818;
};
struct C_53e950_1 {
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
    virtual void v17(void*, float, float);
};
struct C_53e950_2 {
    void* m0;
    Owner* m8;
};
struct C_53e950_3 {
    char _0[0x1d8];
    float m1d8;
    unsigned m1dc;
};
void C_53e950::f_53e950() {
    C_53e950_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x9_4;
    C_53e950_2 fr0;
    x0_1 = m17e0;
    fr0.m0 = m1810;
    x8_2 = m1818;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, m14b0->m1d8, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x9_4 = m1750 & 0xfffffff3;
    m1508 = m14b0->m1dc;
    m1504 = 0;
    m16c4 = 120;
    m1750 = x9_4 | 1;
    m1654 = 1;
}
}

namespace at_53ea70 {
struct C_53ea70_1;
struct C_53ea70;
struct C_53ea70_2;
struct C_53ea70_1 {
    void sub_0535830(unsigned);
};
struct C_53ea70 {
    void f_53ea70();
    char _0[0xff0];
    C_53ea70_1 mff0;
    char _ff1[0x7ef];
    C_53ea70_2* m17e0;
};
struct C_53ea70_2 {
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
void C_53ea70::f_53ea70() {
    if (!(m17e0->v23(0) >> 0 & 1)) {
        return;
    }
    mff0.sub_0535830(7);
}
}

namespace at_53ec10 {
struct C_53ec10_1;
struct C_53ec10;
struct C_53ec10_1 {
    void sub_053ec30(void*, void*);
};
struct C_53ec10 {
    unsigned long f_53ec10(void* x1, void* x2);
    char _0[0x8];
    C_53ec10_1 m8;
};
unsigned long C_53ec10::f_53ec10(void* x1, void* x2) {
    m8.sub_053ec30(x1, x2);
    return 3;
}
}

namespace at_53ec30 {
struct C_53ec30;
struct C_53ec30_1;
struct C_53ec30_2;
struct C_53ec30 {
    void f_53ec30(void* x1, void* x2);
    C_53ec30_2* m0;
    Owner* m8;
};
struct C_53ec30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_53ec30_2 {
    unsigned sub_052cf90(void*, void*);
    void sub_0535570(void*, void*);
};
void C_53ec30::f_53ec30(void* x1, void* x2) {
    Owner* x0_1;
    C_53ec30_1* x0_2;
    unsigned x0_4;
    C_53ec30_2* x22_2;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_53ec30_1*)x0_1->lock();
        if (x0_2) {
            x22_2 = m0;
            if (x22_2) {
                cw.on = true;
                x0_4 = x22_2->sub_052cf90(x1, x2);
                cw.on = false;
                if ((x0_4 & 255) != 3) {
                    cw.on = true;
                    x22_2->sub_0535570(x1, x2);
                    cw.on = false;
                }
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

namespace at_53f850 {
struct C_53f850;
struct C_53f850_1;
struct C_53f850_2;
struct C_53f850 {
    void f_53f850(unsigned p1, void* x2, void* x3);
    C_53f850_1* m0;
    Owner* m8;
};
struct C_53f850_1 {
    void sub_053f930(void*, void*, void*);
};
struct C_53f850_2 {
    unsigned short m0;
    char _2[0x2];
};
void C_53f850::f_53f850(unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x0_2;
    C_53f850_1* x0_3;
    unsigned long x1;
    unsigned short frc_; C_53f850_2& frc = *(C_53f850_2*)&frc_;
    x1 = p1;
    frc.m0 = (unsigned)x1;
    if (((unsigned)x1 & 255) != 3) {
        x0_1 = m8;
        if (x0_1) {
            x0_2 = x0_1->lock();
        } else {
            x0_2 = nullptr;
        }
        if (!x0_2) {
            x0_3 = nullptr;
        } else {
            x0_3 = m0;
        }
        if (x0_3) {
            {
            auto c4_ = [&]() INLINE {
                x0_2->__release_shared();
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_3->sub_053f930(&frc, x2, x3);
            c4.on = false;
            }
        }
        if (x0_2) {
            x0_2->__release_shared();
        }
    }
}
}

namespace at_53fcd0 {
struct C_53fcd0;
struct C_53fcd0_1;
struct C_53fcd0 {
    bool f_53fcd0(void* x1);
    C_53fcd0_1* m0;
    Owner* m8;
};
struct C_53fcd0_1 {
    bool sub_052cc10(void*);
};
bool C_53fcd0::f_53fcd0(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_53fcd0_1* x0_3;
    bool x0_4;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->sub_052cc10(x1);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

}
// family 0x0533e90 _ZN3per9at_533e908C_533e908f_533e90Ev
// family 0x05357b0 _ZN3per9at_5357b08C_5357b08f_5357b0EPNS0_10C_5357b0_2E
// family 0x05364a0 _ZN3per9at_5364a08f_5364a0EPNS0_10C_5364a0_3E
// family 0x0536dc0 _ZN3per9at_536dc08C_536dc08f_536dc0Ev
// family 0x0536f30 _ZN3per9at_536f308C_536f308f_536f30Ev
// family 0x0537c70 _ZN3per9at_537c708C_537c708f_537c70Ev
// family 0x0537d30 _ZN3per9at_537d308C_537d308f_537d30Ev
// family 0x0537e40 _ZN3per9at_537e408C_537e408f_537e40Ev
// family 0x053a580 _ZN3per9at_53a5808C_53a5808f_53a580EPNS0_10C_53a580_5E
// family 0x053bdb0 _ZN3per9at_53bdb08C_53bdb08f_53bdb0Ev
// family 0x053d280 _ZN3per9at_53d2808C_53d2808f_53d280Ev
// family 0x053d350 _ZN3per9at_53d3508C_53d3508f_53d350Ev
// family 0x053d4d0 _ZN3per9at_53d4d08C_53d4d08f_53d4d0EPNS0_10C_53d4d0_4EPNS0_10C_53d4d0_5E
// family 0x053d5a0 _ZN3per9at_53d5a08C_53d5a08f_53d5a0Ej
// family 0x053d920 _ZN3per9at_53d9208C_53d9208f_53d920Ev
// family 0x053ded0 _ZN3per9at_53ded08C_53ded08f_53ded0Ev
// family 0x053e110 _ZN3per9at_53e1108C_53e1108f_53e110Ev
// family 0x053e3d0 _ZN3per9at_53e3d08C_53e3d08f_53e3d0Ev
// family 0x053e3e0 _ZN3per9at_53e3e08C_53e3e08f_53e3e0Ev
// family 0x053e8e0 _ZN3per9at_53e8e08C_53e8e08f_53e8e0Ev
// family 0x053e950 _ZN3per9at_53e9508C_53e9508f_53e950Ev
// family 0x053ea70 _ZN3per9at_53ea708C_53ea708f_53ea70Ev
// family 0x053ec10 _ZN3per9at_53ec108C_53ec108f_53ec10EPvS2_
// family 0x053ec30 _ZN3per9at_53ec308C_53ec308f_53ec30EPvS2_
// family 0x053f850 _ZN3per9at_53f8508C_53f8508f_53f850EjPvS2_
// family 0x053fcd0 _ZN3per9at_53fcd08C_53fcd08f_53fcd0EPv
