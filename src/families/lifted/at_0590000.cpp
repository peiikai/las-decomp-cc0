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
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_590380 {
struct C_590380_3;
struct C_590380_2;
struct C_590380;
struct C_590380_1;
struct C_590380_3 {
    void sub_0591180(unsigned);
};
struct C_590380_2 {
};
struct C_590380 {
    void sub_0590cc0();
    void f_590380();
    char _0[0x80];
    C_590380_1* m80;
    char _88[0x1d8];
    C_590380_2 m260;
    char _261[0xd8f];
    C_590380_3 mff0;
    char _ff1[0x377];
    unsigned short m1368;
    unsigned char m136a;
};
struct C_590380_1 {
    void sub_0fb68e0(void*);
};
void C_590380::f_590380() {
    sub_0590cc0();
    C_590380_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1368 = 0;
    m136a = 0;
    mff0.sub_0591180(0);
}
}

namespace at_5913c0 {
struct C_5913c0 {
    V4 f_5913c0(unsigned p1);
    float m0;
    float m4;
    float m8;
    char _c[0xc];
    float m18;
    float m1c;
    float m20;
    char _24[0xc];
    float m30;
    float m34;
    float m38;
    char _3c[0xc];
    float m48;
    float m4c;
    float m50;
    char _54[0xc];
    float m60;
    float m64;
    float m68;
    char _6c[0xc];
    float m78;
    float m7c;
    float m80;
    char _84[0xc];
    float m90;
    float m94;
    float m98;
    char _9c[0xc];
    float ma8;
    float mac;
    float mb0;
};
V4 C_5913c0::f_5913c0(unsigned p1) {
    switch ((unsigned long)p1 & 255) {
    case 0: goto L5913e4;
    case 1: goto L59140c;
    case 2: goto L59142c;
    case 3: goto L59144c;
    case 4: goto L59146c;
    case 5: goto L59148c;
    case 6: goto L5914ac;
    case 7: goto L5914cc;
    default: goto L5913fc;
    }
L5913e4:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m0), 1, m4), 2, m8);
L5913fc:;
    return *(V4*)&nn::util::Vector3f::ConstantZero;
L59140c:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m18), 1, m1c), 2, m20);
L59142c:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m30), 1, m34), 2, m38);
L59144c:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m48), 1, m4c), 2, m50);
L59146c:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m60), 1, m64), 2, m68);
L59148c:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m78), 1, m7c), 2, m80);
L5914ac:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m90), 1, m94), 2, m98);
L5914cc:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, ma8), 1, mac), 2, mb0);
}
}

namespace at_591830 {
struct C_591830;
struct C_591830_1;
struct C_591830_3;
struct C_591830_2;
struct C_591830 {
    C_591830_1 f_591830();
    char _0[0x8];
    C_591830_2* m8;
};
struct C_591830_1 {
    C_591830_1() {}
    C_591830_1(const C_591830_1&);
    void* m0;
};
struct C_591830_3 {
    void sub_0591880();
};
struct C_591830_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_591830_3 mff0;
};
C_591830_1 C_591830::f_591830() {
    C_591830_1 result;
    C_591830_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->mff0.sub_0591880();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_592c00 {
struct C_592c00;
struct C_592c00_2;
struct C_592c00_1;
struct C_592c00 {
    void f_592c00();
    char _0[0x8];
    C_592c00_1* m8;
};
struct C_592c00_2 {
    void sub_0591180(unsigned);
};
struct C_592c00_1 {
    char _0[0xff0];
    C_592c00_2 mff0;
};
void C_592c00::f_592c00() {
    m8->mff0.sub_0591180(5);
}
}

namespace at_592d10 {
struct C_592d10;
struct C_592d10_1;
struct C_592d10_2;
struct C_592d10 {
    void f_592d10();
    char _0[0x1210];
    unsigned long m1210;
    char _1218[0x10];
    C_592d10_1* m1228;
    char _1230[0x48];
    void* m1278;
    Owner* m1280;
    char _1288[0xe1];
    unsigned char m1369;
};
struct C_592d10_1 {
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
struct C_592d10_2 {
    void* m0;
    Owner* m8;
};
void C_592d10::f_592d10() {
    C_592d10_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_592d10_2 fr0;
    x0_1 = m1228;
    fr0.m0 = m1278;
    x8_2 = m1280;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1210 = 0xa00003dcccccdul;
    m1369 = 0;
}
}

namespace at_5930c0 {
struct C_5930c0_1;
struct C_5930c0;
struct C_5930c0_1 {
    void sub_0591180(unsigned);
};
struct C_5930c0 {
    void f_5930c0();
    char _0[0xff0];
    C_5930c0_1 mff0;
    char _ff1[0x223];
    short m1214;
    short m1216;
};
void C_5930c0::f_5930c0() {
    unsigned x8_1 = (unsigned)m1214;
    unsigned x9_1 = (unsigned)m1216;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1214 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_0591180(3);
}
}

namespace at_593100 {
struct C_593100;
struct C_593100_1;
struct C_593100_2;
struct C_593100 {
    void f_593100();
    char _0[0x1210];
    void* m1210;
    char _1218[0x10];
    C_593100_1* m1228;
    char _1230[0x28];
    void* m1258;
    Owner* m1260;
    char _1268[0x101];
    unsigned char m1369;
};
struct C_593100_1 {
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
struct C_593100_2 {
    void* m0;
    Owner* m8;
};
void C_593100::f_593100() {
    C_593100_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_593100_2 fr0;
    x0_1 = m1228;
    fr0.m0 = m1258;
    x8_2 = m1260;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1369 = 0;
    m1210 = nullptr;
}
}

namespace at_593a30 {
struct C_593a30_1;
struct C_593a30;
struct C_593a30_1 {
    void sub_0591180(unsigned);
};
struct C_593a30 {
    void f_593a30();
    char _0[0xff0];
    C_593a30_1 mff0;
    char _ff1[0x223];
    short m1214;
    short m1216;
    char _1218[0x152];
    unsigned char m136a;
};
void C_593a30::f_593a30() {
    unsigned x8_1 = (unsigned)m1214;
    unsigned x9_1 = (unsigned)m1216;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1214 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    if (m136a != 0) {
        mff0.sub_0591180(1);
        return;
    }
    mff0.sub_0591180(7);
}
}

namespace at_593a80 {
struct C_593a80;
struct C_593a80_1;
struct C_593a80_2;
struct C_593a80_3;
struct C_593a80_4;
struct C_593a80 {
    void f_593a80();
    char _0[0x12a8];
    C_593a80_2* m12a8;
};
struct C_593a80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_593a80_2 {
    void sub_058d2f0(void*, void*, unsigned);
};
struct C_593a80_3 {
    void* m0;
    unsigned long m8;
};
struct C_593a80_4 {
    void* m0;
    C_593a80* m8;
    char _10[0x10];
    C_593a80_1* m20;
    char _28[0x8];
};
extern char data_16c96f6;
extern char data_1b9c3f0;
void C_593a80::f_593a80() {
    C_593a80_1* x0_2p;
    C_593a80_2* x8_1;
    C_593a80_3 fr30;
    C_593a80_4 fr0;
    x8_1 = m12a8;
    fr30.m0 = &data_16c96f6;
    fr30.m8 = 12;
    fr0.m0 = &data_1b9c3f0;
    fr0.m8 = this;
    fr0.m20 = (C_593a80_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_593a80_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x8_1->sub_058d2f0(&fr30, &fr0, 0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_593b50 {
struct C_593b50;
struct C_593b50_1;
struct C_593b50_2;
struct C_593b50_3;
struct C_593b50_4;
struct C_593b50 {
    void f_593b50();
    char _0[0x12a8];
    C_593b50_2* m12a8;
};
struct C_593b50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_593b50_2 {
    void sub_058d2f0(void*, void*, unsigned);
};
struct C_593b50_3 {
    void* m0;
    unsigned long m8;
};
struct C_593b50_4 {
    void* m0;
    C_593b50* m8;
    char _10[0x10];
    C_593b50_1* m20;
    char _28[0x8];
};
extern char data_16dbf71;
extern char data_1b9c3a8;
void C_593b50::f_593b50() {
    C_593b50_1* x0_2p;
    C_593b50_2* x8_1;
    C_593b50_3 fr30;
    C_593b50_4 fr0;
    x8_1 = m12a8;
    fr30.m0 = &data_16dbf71;
    fr30.m8 = 20;
    fr0.m0 = &data_1b9c3a8;
    fr0.m8 = this;
    fr0.m20 = (C_593b50_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_593b50_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x8_1->sub_058d2f0(&fr30, &fr0, 0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_594e50 {
struct C_594e50;
struct C_594e50_1;
struct C_594e50_2;
struct C_594e50_3;
struct C_594e50 {
    void f_594e50(bool p1);
    C_594e50_2* m0;
    Owner* m8;
};
struct C_594e50_1 {
    void sub_058ba80();
};
struct C_594e50_2 {
    char _0[0x1218];
    C_594e50_3* m1218;
};
struct C_594e50_3 {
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
LOCAL void C_594e50::f_594e50(bool p1) {
    C_594e50_1* x19_1;
    C_594e50_2* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_594e50_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        C_594e50_3* x0_3 = x8_1->m1218;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (!p1 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    x19_1->sub_058ba80();
}
}

namespace at_599db0 {
struct C_599db0_0;
struct C_599db0_1;
struct C_599db0_2;
struct C_599db0_3;
struct C_599db0_0 {
    char _0[0x1238];
    C_599db0_3* m1238;
};
struct C_599db0_1 {
    void* m0;
    unsigned long m8;
};
struct C_599db0_2 {
    C_599db0_0* m0;
    Owner* m8;
};
struct C_599db0_3 {
    char _0[0x58];
    void* m58;
};
void sub_058ba80(void*) noexcept;
void sub_10d4ee0(void*, void*, void*);
extern char data_16dc7b9;
void f_599db0(C_599db0_2* x0, void* x1) {
    Owner* x0_1;
    void* x0_3;
    Owner* x19_1;
    C_599db0_0* x21_2;
    C_599db0_1 fr0;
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
        x0_3 = x21_2->m1238->m58;
        if (x0_3) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            {
            auto c4_ = [&]() INLINE {
                sub_058ba80(x19_1);
            };
            Guard<decltype(c4_)> c4{c4_, true};
            sub_10d4ee0(x0_3, &fr0, x1);
            c4.on = false;
            }
        }
    }
    sub_058ba80(x19_1);
}
}

namespace at_59a410 {
struct C_59a410_5;
struct C_59a410;
struct C_59a410_1;
struct C_59a410_2;
struct C_59a410_3;
struct C_59a410_4;
struct C_59a410_5 {
};
struct C_59a410 {
    void f_59a410();
    C_59a410_2* m0;
    C_59a410_5 m8;
};
struct C_59a410_1 {
    void* m0;
    unsigned long m8;
};
struct C_59a410_2 {
    char _0[0x1238];
    C_59a410_3* m1238;
    void* m1240;
};
struct C_59a410_3 {
    char _0[0x58];
    C_59a410_4* m58;
};
struct C_59a410_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_59a410::f_59a410() {
    C_59a410_1 fr0;
    C_59a410_2* x21_1 = m0;
    C_59a410_3* x8_1 = x21_1->m1238;
    void* x20_1 = x21_1->m1240;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_59a410_4* x0_1 = x21_1->m1238->m58;
        if (x0_1) {
            void* x2_1 = &m8;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x2_1);
        }
    }
}
}

namespace at_59a810 {
struct C_59a810;
struct C_59a810_2;
struct C_59a810_1;
struct C_59a810 {
    void f_59a810();
    char _0[0x8];
    C_59a810_1* m8;
};
struct C_59a810_2 {
    void sub_0591180(unsigned);
};
struct C_59a810_1 {
    char _0[0xff0];
    C_59a810_2 mff0;
    char _ff1[0x379];
    unsigned char m136a;
};
void C_59a810::f_59a810() {
    C_59a810_1* x8_1 = m8;
    x8_1->m136a = 1;
    x8_1->mff0.sub_0591180(1);
}
}

namespace at_59a950 {
struct C_59a950 {
    V4 f_59a950(unsigned p1);
    char _0[0xc];
    float mc;
    float m10;
    float m14;
    char _18[0xc];
    float m24;
    float m28;
    float m2c;
    char _30[0xc];
    float m3c;
    float m40;
    float m44;
    char _48[0xc];
    float m54;
    float m58;
    float m5c;
    char _60[0xc];
    float m6c;
    float m70;
    float m74;
    char _78[0xc];
    float m84;
    float m88;
    float m8c;
    char _90[0xc];
    float m9c;
    float ma0;
    float ma4;
    char _a8[0xc];
    float mb4;
    float mb8;
    float mbc;
};
V4 C_59a950::f_59a950(unsigned p1) {
    switch ((unsigned long)p1 & 255) {
    case 0: goto L59a974;
    case 1: goto L59a9a4;
    case 2: goto L59a9c4;
    case 3: goto L59a9e4;
    case 4: goto L59aa04;
    case 5: goto L59aa24;
    case 6: goto L59aa44;
    case 7: goto L59aa64;
    default: goto L59a994;
    }
L59a974:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, mc), 1, m10), 2, m14);
L59a994:;
    return *(V4*)&nn::util::Vector3f::ConstantZero;
L59a9a4:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m24), 1, m28), 2, m2c);
L59a9c4:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m3c), 1, m40), 2, m44);
L59a9e4:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m54), 1, m58), 2, m5c);
L59aa04:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m6c), 1, m70), 2, m74);
L59aa24:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m84), 1, m88), 2, m8c);
L59aa44:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m9c), 1, ma0), 2, ma4);
L59aa64:;
    return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, mb4), 1, mb8), 2, mbc);
}
}

namespace at_59e490 {
struct C_59e490_4;
struct C_59e490;
struct C_59e490_1;
struct C_59e490_2;
struct C_59e490_3;
struct C_59e490_4 {
};
struct C_59e490 {
    void sub_059d1f0();
    void f_59e490();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    void* m1000;
    char _1008[0x8];
    C_59e490_4 m1010;
    char _1011[0x1f];
    C_59e490_3* m1030;
    char _1038[0x3e0];
    Owner* m1418;
    C_59e490_1* m1420;
    C_59e490_1* m1428;
    char _1430[0x40];
    Owner* m1470;
    char _1478[0x8];
    Owner* m1480;
};
struct C_59e490_1 {
    C_59e490_2* m0;
};
struct C_59e490_2 {
    virtual void v0();
    virtual void v1();
};
struct C_59e490_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b9c9f8;
void C_59e490::f_59e490() {
    Owner* x20_1 = m1480;
    m0 = &data_1b9c9f8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1470;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_59e490_1* x20_3 = m1420;
    if (x20_3) {
        C_59e490_1* x21_1 = m1428;
        while ((unsigned long)x21_1 != (unsigned long)x20_3) {
            x21_1 = (C_59e490_1*)((char*)x21_1 - 8);
            C_59e490_2* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                x0_1->v1();
            }
        }
        C_59e490_1* x0_2 = m1420;
        m1428 = x20_3;
        ::operator delete(x0_2);
    }
    Owner* x20_4 = m1418;
    if (x20_4) {
        x20_4->__release_shared();
    }
    C_59e490_3* x0_3 = m1030;
    m1000 = &data_1b52ef0;
    if ((void*)&m1010 != (void*)x0_3) {
        if (x0_3) {
            x0_3->v5();
        }
    } else {
        x0_3->v4();
    }
    Owner* x20_5 = mff8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_059d1f0();
}
}

}
// family 0x0590380 _ZN3per9at_5903808C_5903808f_590380Ev
// family 0x05913c0 _ZN3per9at_5913c08C_5913c08f_5913c0Ej
// family 0x0591830 _ZN3per9at_5918308C_5918308f_591830Ev
// family 0x0592c00 _ZN3per9at_592c008C_592c008f_592c00Ev
// family 0x0592d10 _ZN3per9at_592d108C_592d108f_592d10Ev
// family 0x05930c0 _ZN3per9at_5930c08C_5930c08f_5930c0Ev
// family 0x0593100 _ZN3per9at_5931008C_5931008f_593100Ev
// family 0x0593a30 _ZN3per9at_593a308C_593a308f_593a30Ev
// family 0x0593a80 _ZN3per9at_593a808C_593a808f_593a80Ev
// family 0x0593b50 _ZN3per9at_593b508C_593b508f_593b50Ev
// family 0x0594e50 _ZN3per9at_594e508C_594e508f_594e50Eb
// family 0x0599db0 _ZN3per9at_599db08f_599db0EPNS0_10C_599db0_2EPv
// family 0x059a410 _ZN3per9at_59a4108C_59a4108f_59a410Ev
// family 0x059a810 _ZN3per9at_59a8108C_59a8108f_59a810Ev
// family 0x059a950 _ZN3per9at_59a9508C_59a9508f_59a950Ej
// family 0x059e490 _ZN3per9at_59e4908C_59e4908f_59e490Ev
