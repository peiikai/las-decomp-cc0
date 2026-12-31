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
namespace at_4d12b0 {
struct C_4d12b0_7;
struct C_4d12b0_6;
struct C_4d12b0_5;
struct C_4d12b0_4;
struct C_4d12b0_3;
struct C_4d12b0;
struct C_4d12b0_1;
struct C_4d12b0_2;
struct C_4d12b0_8;
struct C_4d12b0_9;
struct C_4d12b0_7 {
    void sub_01d2690();
};
struct C_4d12b0_6 {
    void sub_04ccdb0();
};
struct C_4d12b0_5 {
    void sub_015ae50();
};
struct C_4d12b0_4 {
};
struct C_4d12b0_3 {
};
struct C_4d12b0 {
    void sub_04d02f0();
    void f_4d12b0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_4d12b0_3 m1000;
    char _1001[0x1f];
    C_4d12b0_2* m1020;
    char _1028[0x288];
    void* m12b0;
    char _12b8[0x8];
    C_4d12b0_4 m12c0;
    char _12c1[0x1f];
    C_4d12b0_1* m12e0;
    char _12e8[0x120];
    void* m1408;
    void* m1410;
    char _1418[0x18];
    Owner* m1430;
    char _1438[0x18];
    C_4d12b0_5 m1450;
    char _1451[0x13f];
    C_4d12b0_6 m1590;
    char _1591[0x57];
    Owner* m15e8;
    char _15f0[0x8];
    Owner* m15f8;
    C_4d12b0_7 m1600;
    char _1601[0xc7];
    Owner* m16c8;
    char _16d0[0x8];
    Owner* m16d8;
    char _16e0[0x8];
    Owner* m16e8;
    char _16f0[0x8];
    Owner* m16f8;
    char _1700[0x8];
    Owner* m1708;
    char _1710[0x8];
    Owner* m1718;
    char _1720[0x8];
    Owner* m1728;
    char _1730[0x8];
    C_4d12b0_8* m1738;
    char _1740[0x8];
    C_4d12b0_9* m1748;
};
struct C_4d12b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_4d12b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_4d12b0_8 {
    void sub_04cd330();
};
struct C_4d12b0_9 {
    void sub_0078170();
};
extern char data_1b52ef0;
extern char data_1b91228;
void C_4d12b0::f_4d12b0() {
    m0 = &data_1b91228;
    m1748->sub_0078170();
    m1738->sub_04cd330();
    Owner* x20_1 = m1728;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1718;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1708;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m16f8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m16e8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m16d8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m16c8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    m1600.sub_01d2690();
    Owner* x20_8 = m15f8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m15e8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    m1590.sub_04ccdb0();
    m1450.sub_015ae50();
    Owner* x20_10 = m1430;
    if (x20_10) {
        x20_10->__release_shared();
    }
    void* x0_6 = m1408;
    if (x0_6) {
        m1410 = x0_6;
        ::operator delete(x0_6);
    }
    C_4d12b0_1* x0_7 = m12e0;
    m12b0 = &data_1b52ef0;
    if ((void*)&m12c0 != (void*)x0_7) {
        if (x0_7) {
            x0_7->v5();
        }
    } else {
        x0_7->v4();
    }
    C_4d12b0_2* x0_8p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_8p) {
        if (x0_8p) {
            x0_8p->v5();
        }
    } else {
        x0_8p->v4();
    }
    sub_04d02f0();
}
}

namespace at_4d33a0 {
struct C_4d33a0;
struct C_4d33a0_1;
struct C_4d33a0_2;
struct C_4d33a0 {
    void sub_04d87e0(unsigned, void*);
    void f_4d33a0();
};
struct C_4d33a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4d33a0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_4d33a0_1* m20;
    char _28[0x8];
};
extern char data_1b90fa0;
void C_4d33a0::f_4d33a0() {
    C_4d33a0_1* x0_1p;
    C_4d33a0_2 fr0;
    fr0.m0 = &data_1b90fa0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_4d33a0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_4d33a0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_04d87e0(39, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_4d4b20 {
struct C_4d4b20;
struct C_4d4b20_1;
struct C_4d4b20_2;
struct C_4d4b20 {
    void sub_04d5390(void*);
    void f_4d4b20();
};
struct C_4d4b20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4d4b20_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_4d4b20_1* m20;
    char _28[0x8];
};
extern char data_1b90a40;
void C_4d4b20::f_4d4b20() {
    C_4d4b20_1* x0_1p;
    C_4d4b20_2 fr0;
    fr0.m0 = &data_1b90a40;
    fr0.m8 = nullptr;
    fr0.m20 = (C_4d4b20_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_4d4b20_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_04d5390(&fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_4d4e80 {
struct C_4d4e80_0 {
    void* m0;
    Owner* m8;
};
void sub_0079d20(void*);
void sub_04d4f60(void*, unsigned);
LOCAL void f_4d4e80(C_4d4e80_0* x0, unsigned char p1, unsigned p2) {
    Owner* x19_1;
    void* x22_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        if (p1 == 6) {
            sub_04d4f60(((char*)x22_2 + 4080), 5);
        } else {
            sub_04d4f60(((char*)x22_2 + 4080), p2);
        }
    }
    sub_0079d20(x19_1);
}
}

namespace at_4d5280 {
struct C_4d5280_0;
struct C_4d5280_1;
struct C_4d5280_2;
struct C_4d5280_0 {
    char _0[0x15e0];
    C_4d5280_1* m15e0;
};
struct C_4d5280_1 {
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
struct C_4d5280_2 {
    C_4d5280_0* m0;
    Owner* m8;
};
void sub_0079d20(void*);
LOCAL void f_4d5280(C_4d5280_2* x0, bool p1) {
    Owner* x19_1;
    C_4d5280_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        C_4d5280_1* x0_3 = x21_2->m15e0;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    sub_0079d20(x19_1);
}
}

namespace at_4d5390 {
struct C_4d5390_6;
struct C_4d5390;
struct C_4d5390_1;
struct C_4d5390_2;
struct C_4d5390_3;
struct C_4d5390_4;
struct C_4d5390_5;
struct C_4d5390_6 {
};
struct C_4d5390 {
    unsigned sub_04ce490();
    unsigned sub_04ce590();
    void f_4d5390(C_4d5390_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_4d5390_6 m130;
};
struct C_4d5390_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_4d5390_4* m20;
    char _28[0x8];
};
struct C_4d5390_2 {
    char _0[0x20];
    C_4d5390_3* m20;
};
struct C_4d5390_3 {
    virtual void v0();
    virtual void v1();
    virtual C_4d5390_4* v2();
    virtual void v3(void*);
};
struct C_4d5390_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_4d5390_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cafd90;
void C_4d5390::f_4d5390(C_4d5390_5* x1) {
    C_4d5390_1 fr0;
    if (sub_04ce490() >> 0 & 1 && sub_04ce590() >> 0 & 1) {
        m120 = 39;
        void* x19_2 = &m130;
        C_4d5390_2* x8_3 = (C_4d5390_2*)(!x1->m20 ? (char*)&data_1cafd90 : (char*)x1);
        C_4d5390_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_4d5390_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_4d5390_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_4dac60 {
struct C_4dac60_2;
struct C_4dac60;
struct C_4dac60_1;
struct C_4dac60_2 {
    void sub_04dac70(unsigned, void*);
};
struct C_4dac60 {
    void f_4dac60(C_4dac60_1* x1, void* x2, void* x3);
    char _0[0x8];
    C_4dac60_2 m8;
};
struct C_4dac60_1 {
    unsigned short m0;
};
void C_4dac60::f_4dac60(C_4dac60_1* x1, void* x2, void* x3) {
    m8.sub_04dac70(x1->m0, x3);
}
}

namespace at_4daf90 {
struct C_4daf90_0 {
    void* m0;
    Owner* m8;
};
void sub_0079d20(void*) noexcept;
void sub_04d0e70(void*, void*, void*, unsigned);
void sub_04e25c0(void*);
LOCAL void f_4daf90(C_4daf90_0* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0079d20(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_04d0e70(x22_2, x1, x2, 0);
        cw.on = false;
        cw.on = true;
        sub_04e25c0(x22_2);
        cw.on = false;
    }
    sub_0079d20(x19_1);
}
}

namespace at_4db3b0 {
struct C_4db3b0_0;
struct C_4db3b0_5;
struct C_4db3b0_4;
struct C_4db3b0_1;
struct C_4db3b0_2;
struct C_4db3b0_3;
struct C_4db3b0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4db3b0_5 {
};
struct C_4db3b0_4 {
};
struct C_4db3b0_1 {
    char _0[0x1750];
    C_4db3b0_4 m1750;
    char _1751[0x3f];
    C_4db3b0_5 m1790;
};
struct C_4db3b0_2 {
    void* m0;
    char _8[0x18];
    C_4db3b0_0* m20;
    char _28[0x8];
};
struct C_4db3b0_3 {
    C_4db3b0_1* m0;
    Owner* m8;
};
void sub_0079d20(void*) noexcept;
void sub_04db500(void*, void*, void*, void*);
extern char data_1b90eb0;
void f_4db3b0(C_4db3b0_3* x0, void* x1) {
    Owner* x0_1;
    void* x0_3;
    C_4db3b0_0* x0_4p;
    Owner* x19_1;
    C_4db3b0_1* x21_2;
    C_4db3b0_2 fr0;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x0_3 = &x21_2->m1790;
        fr0.m0 = &data_1b90eb0;
        fr0.m20 = (C_4db3b0_0*)&fr0;
        {
        auto c6_ = [&]() INLINE {
            C_4db3b0_0* x0_9e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_9e) {
                x0_9e->v4();
            } else {
                if (x0_9e) {
                    x0_9e->v5();
                }
            }
            sub_0079d20(x19_1);
        };
        Guard<decltype(c6_)> c6{c6_, true};
        sub_04db500(x0_3, x1, &x21_2->m1750, &fr0);
        c6.on = false;
        }
        x0_4p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
    }
    sub_0079d20(x19_1);
}
}

namespace at_4dbe20 {
struct C_4dbe20_0 {
    float m0;
};
extern C_4dbe20_0 data_16afe00;
float f_4dbe20() {
    return data_16afe00.m0;
}
}

namespace at_4dbf40 {
struct C_4dbf40_0;
struct C_4dbf40_5;
struct C_4dbf40_4;
struct C_4dbf40_1;
struct C_4dbf40_2;
struct C_4dbf40_3;
struct C_4dbf40_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4dbf40_5 {
};
struct C_4dbf40_4 {
};
struct C_4dbf40_1 {
    char _0[0x1750];
    C_4dbf40_4 m1750;
    char _1751[0xf];
    C_4dbf40_5 m1760;
};
struct C_4dbf40_2 {
    void* m0;
    char _8[0x18];
    C_4dbf40_0* m20;
    char _28[0x8];
};
struct C_4dbf40_3 {
    C_4dbf40_1* m0;
    Owner* m8;
};
void sub_0079d20(void*) noexcept;
void sub_04db500(void*, void*, void*, void*);
extern char data_1b90ef8;
void f_4dbf40(C_4dbf40_3* x0, void* x1) {
    Owner* x0_1;
    void* x0_3;
    C_4dbf40_0* x0_4p;
    Owner* x19_1;
    C_4dbf40_1* x21_2;
    C_4dbf40_2 fr0;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x0_3 = &x21_2->m1760;
        fr0.m0 = &data_1b90ef8;
        fr0.m20 = (C_4dbf40_0*)&fr0;
        {
        auto c6_ = [&]() INLINE {
            C_4dbf40_0* x0_9e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_9e) {
                x0_9e->v4();
            } else {
                if (x0_9e) {
                    x0_9e->v5();
                }
            }
            sub_0079d20(x19_1);
        };
        Guard<decltype(c6_)> c6{c6_, true};
        sub_04db500(x0_3, x1, &x21_2->m1750, &fr0);
        c6.on = false;
        }
        x0_4p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
    }
    sub_0079d20(x19_1);
}
}

namespace at_4dc100 {
struct C_4dc100_0 {
    float m0;
};
extern C_4dc100_0 data_16afebc;
float f_4dc100() {
    return data_16afebc.m0;
}
}

namespace at_4ddb30 {
struct C_4ddb30_3;
struct C_4ddb30_4;
struct C_4ddb30_2;
struct C_4ddb30;
struct C_4ddb30_1;
struct C_4ddb30_3 {
    void sub_04d4f60(unsigned);
};
struct C_4ddb30_4 {
    void sub_04ddb80(unsigned);
};
struct C_4ddb30_2 {
};
struct C_4ddb30 {
    void f_4ddb30();
    char _0[0x80];
    C_4ddb30_1* m80;
    char _88[0x1d8];
    C_4ddb30_2 m260;
    char _261[0xd8f];
    C_4ddb30_3 mff0;
    char _ff1[0x2bf];
    C_4ddb30_4 m12b0;
    char _12b1[0x147];
    unsigned char m13f8;
};
struct C_4ddb30_1 {
    void sub_0fb68e0(void*);
};
void C_4ddb30::f_4ddb30() {
    C_4ddb30_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m13f8 = 0;
    mff0.sub_04d4f60(1);
    m12b0.sub_04ddb80(0);
}
}

namespace at_4de0c0 {
struct C_4de0c0;
struct C_4de0c0_1;
struct C_4de0c0_2;
struct C_4de0c0 {
    void f_4de0c0(bool p1);
    char _0[0x1710];
    C_4de0c0_2* m1710;
    char _1718[0x8];
    C_4de0c0_1* m1720;
};
struct C_4de0c0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_4de0c0_2 {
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
    char _8[0x38];
    unsigned m40;
};
void C_4de0c0::f_4de0c0(bool p1) {
    C_4de0c0_1* x0_1 = m1720;
    bool x21_1 = p1;
    x0_1->v21(x21_1);
    C_4de0c0_1* x0_2 = m1720;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = (p1 == 0 ? x0_2->m40 & 0xfffffffe : x0_2->m40 | 1);
    if (x8_3 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_4de0c0_2* x0_3 = m1710;
    x0_3->v21(x21_1);
    C_4de0c0_2* x0_4 = m1710;
    bool x8_10 = isActive((const void*)x0_4);
    x0_4->m40 = (p1 == 0 ? x0_4->m40 & 0xfffffffe : x0_4->m40 | 1);
    if (x8_10 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
}
}

namespace at_4de1c0 {
struct C_4de1c0;
struct C_4de1c0_1;
struct C_4de1c0 {
    void sub_04de220(unsigned);
    void f_4de1c0();
    char _0[0x1428];
    C_4de1c0_1* m1428;
};
struct C_4de1c0_1 {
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
    virtual void v18();
    virtual unsigned v19();
};
void C_4de1c0::f_4de1c0() {
    float t2 = (float)(int)m1428->v17();
    sub_04de220((float)(int)m1428->v19() * 0.5f >= t2);
}
}

namespace at_4de880 {
struct C_4de880_6;
struct C_4de880;
struct C_4de880_1;
struct C_4de880_2;
struct C_4de880_7;
struct C_4de880_3;
struct C_4de880_4;
struct C_4de880_5;
struct C_4de880_6 {
    void sub_04de980(void*);
};
struct C_4de880 {
    unsigned f_4de880(C_4de880_5* x1);
    char _0[0x1408];
    C_4de880_6 m1408;
    char _1409[0x7];
    C_4de880_3* m1410;
    C_4de880_3* m1418;
    char _1420[0x320];
    C_4de880_2* m1740;
};
struct C_4de880_1 {
    unsigned sub_007d2e0(void*, void*);
};
struct C_4de880_2 {
    char _0[0x310];
    C_4de880_1* m310;
    void* m318;
};
struct C_4de880_7 {
};
struct C_4de880_3 {
    void* m0;
    unsigned m8;
    C_4de880_7 mc;
};
struct C_4de880_4 {
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_4de880_5 {
    unsigned sub_04de920(void*);
};
unsigned C_4de880::f_4de880(C_4de880_5* x1) {
    C_4de880_1* x0_3;
    unsigned x0_6;
    void* x1_2;
    C_4de880_2* x8_2;
    C_4de880_3* x8_3;
    void* x9_2;
    C_4de880_4 fr0;
    if (x1->sub_04de920(&fr0) >> 0 & 1) {
        x8_2 = m1740;
        x0_3 = x8_2->m310;
        x1_2 = x8_2->m318;
        if (x0_3->sub_007d2e0(x1_2, &fr0) >> 0 & 1) {
            x8_3 = m1410;
            if (x8_3 != m1418) {
                x9_2 = fr0.m0;
                x8_3->m8 = fr0.m8;
                x8_3->m0 = x9_2;
                m1410 = (C_4de880_3*)&m1410->mc;
            } else {
                m1408.sub_04de980(&fr0);
            }
            x0_6 = 1;
        } else {
L4de8f0:;
            x0_6 = 0;
        }
    } else {
        goto L4de8f0;
    }
    return x0_6;
}
}

namespace at_4dfaf0 {
struct C_4dfaf0;
struct C_4dfaf0_1;
struct C_4dfaf0_2;
struct C_4dfaf0_3;
struct C_4dfaf0_4;
struct C_4dfaf0_5;
struct C_4dfaf0_6;
struct C_4dfaf0 {
    unsigned f_4dfaf0(C_4dfaf0_6* x1);
    char _0[0x118];
    C_4dfaf0_1* m118;
    unsigned long m120;
};
struct C_4dfaf0_1 {
    char _0[0x8];
    C_4dfaf0_2* m8;
};
struct C_4dfaf0_2 {
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_4dfaf0_3* m20;
};
struct C_4dfaf0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual C_4dfaf0_4* v7(unsigned);
    virtual void v8();
    virtual C_4dfaf0_5* v9(unsigned);
};
struct C_4dfaf0_4 {
    float m0;
    float m4;
    float m8;
    char _c[0x20];
    unsigned short m2c;
    char _2e[0x2];
    unsigned short m30;
};
struct C_4dfaf0_5 {
    float m0;
    float m4;
    float m8;
};
struct C_4dfaf0_6 {
    V4 m0;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned C_4dfaf0::f_4dfaf0(C_4dfaf0_6* x1) {
    unsigned x0_9;
    C_4dfaf0_1* x8_1 = m118;
    if ((unsigned long)((long)(m120 - (unsigned long)x8_1) >> 3) <= 1) {
        lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m118);
    } else {
        C_4dfaf0_2* x21_1 = x8_1->m8;
        C_4dfaf0_3* x0_1 = x21_1->m20;
        unsigned x1_1 = x21_1->m18;
        unsigned x22_1 = x0_1->v7(x1_1)->m2c;
        C_4dfaf0_3* x0_3 = x21_1->m20;
        unsigned x1_2 = x21_1->m18;
        C_4dfaf0_4* x0_4 = x0_3->v7(x1_2);
        if (x22_1 != 0) {
            C_4dfaf0_3* x0_5 = x21_1->m20;
            unsigned x1_3 = x21_1->m18;
            unsigned x1_4 = x0_5->v7(x1_3)->m30;
            C_4dfaf0_3* x0_7 = x21_1->m20;
            C_4dfaf0_5* x0_8 = x0_7->v9(x1_4);
            V4 q1_3 = vOne(x0_4->m4 + x0_8->m4 + -0.20000000298023224f);
            x0_9 = 1;
            x1->m0 = vMix(vMix(vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(x0_4->m0 + x0_8->m0), 4, 1, 2, 3), q1_3, 0, 4, 2, 3), vOne(x0_4->m8 + x0_8->m8), 0, 1, 4, 3);
        } else {
            x0_9 = 0;
        }
        return x0_9;
    }
}
}

}
// family 0x04d12b0 _ZN3per9at_4d12b08C_4d12b08f_4d12b0Ev
// family 0x04d33a0 _ZN3per9at_4d33a08C_4d33a08f_4d33a0Ev
// family 0x04d4b20 _ZN3per9at_4d4b208C_4d4b208f_4d4b20Ev
// family 0x04d4e80 _ZN3per9at_4d4e808f_4d4e80EPNS0_10C_4d4e80_0Ehj
// family 0x04d5280 _ZN3per9at_4d52808f_4d5280EPNS0_10C_4d5280_2Eb
// family 0x04d5390 _ZN3per9at_4d53908C_4d53908f_4d5390EPNS0_10C_4d5390_5E
// family 0x04dac60 _ZN3per9at_4dac608C_4dac608f_4dac60EPNS0_10C_4dac60_1EPvS4_
// family 0x04daf90 _ZN3per9at_4daf908f_4daf90EPNS0_10C_4daf90_0EPvS3_
// family 0x04db3b0 _ZN3per9at_4db3b08f_4db3b0EPNS0_10C_4db3b0_3EPv
// family 0x04dbe20 _ZN3per9at_4dbe208f_4dbe20Ev
// family 0x04dbf40 _ZN3per9at_4dbf408f_4dbf40EPNS0_10C_4dbf40_3EPv
// family 0x04dc100 _ZN3per9at_4dc1008f_4dc100Ev
// family 0x04ddb30 _ZN3per9at_4ddb308C_4ddb308f_4ddb30Ev
// family 0x04de0c0 _ZN3per9at_4de0c08C_4de0c08f_4de0c0Eb
// family 0x04de1c0 _ZN3per9at_4de1c08C_4de1c08f_4de1c0Ev
// family 0x04de880 _ZN3per9at_4de8808C_4de8808f_4de880EPNS0_10C_4de880_5E
// family 0x04dfaf0 _ZN3per9at_4dfaf08C_4dfaf08f_4dfaf0EPNS0_10C_4dfaf0_6E
