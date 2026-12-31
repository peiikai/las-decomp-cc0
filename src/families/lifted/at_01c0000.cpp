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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitX; static char ConstantZero; };
}}

namespace per {
namespace at_1c17f0 {
struct C_1c17f0;
struct C_1c17f0_1;
struct C_1c17f0_2;
struct C_1c17f0_3;
struct C_1c17f0_4;
struct C_1c17f0 {
    void f_1c17f0();
    char _0[0x13e8];
    C_1c17f0_1* m13e8;
    char _13f0[0x18];
    C_1c17f0_3* m1408;
    char _1410[0x8];
    C_1c17f0_4* m1418;
    char _1420[0xa8];
    void* m14c8;
    Owner* m14d0;
};
struct C_1c17f0_1 {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};
struct C_1c17f0_2 {
    void* m0;
    Owner* m8;
};
struct C_1c17f0_3 {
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
struct C_1c17f0_4 {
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
void C_1c17f0::f_1c17f0() {
    C_1c17f0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1c17f0_2 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14c8;
    x8_2 = m14d0;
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
    x0_1->v17(&fr0, 1.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13e8->v30();
    m1408->v21(1);
    m1418->v21(1);
}
}

namespace at_1c1920 {
struct C_1c1920 {
    void sub_01bfbf0(unsigned, unsigned);
    void sub_01c22e0();
    void f_1c1920();
    char _0[0x1525];
    unsigned char m1525;
};
void C_1c1920::f_1c1920() {
    sub_01c22e0();
    sub_01bfbf0(0, 0);
    m1525 = 0;
}
}

namespace at_1c1960 {
struct C_1c1960 {
    void sub_01c22e0();
    void f_1c1960();
    char _0[0x13d4];
    short m13d4;
    short m13d6;
};
void C_1c1960::f_1c1960() {
    if ((int)m13d4 < (int)m13d6) {
        return;
    }
    sub_01c22e0();
}
}

namespace at_1c1980 {
struct C_1c1980;
struct C_1c1980_1;
struct C_1c1980_2;
struct C_1c1980 {
    void sub_01bfbf0(unsigned, unsigned);
    void f_1c1980();
    char _0[0x13e8];
    C_1c1980_1* m13e8;
    char _13f0[0x88];
    void* m1478;
    Owner* m1480;
    char _1488[0x94];
    float m151c;
    unsigned m1520;
    unsigned char m1524;
    unsigned char m1525;
};
struct C_1c1980_1 {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};
struct C_1c1980_2 {
    void* m0;
    Owner* m8;
};
void C_1c1980::f_1c1980() {
    C_1c1980_1* x0_1;
    C_1c1980_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_1c1980_2 fr0;
    x0_1 = m13e8;
    fr0.m0 = m1478;
    x8_2 = m1480;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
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
    x0_2 = m13e8;
    x0_2->v30();
    m1524 = 4;
    m151c = 0.016666668f;
    m1520 = 3932160;
    sub_01bfbf0(1, 0);
    m1525 = 1;
}
}

namespace at_1c1ad0 {
struct C_1c1ad0;
struct C_1c1ad0_1;
struct C_1c1ad0_2;
struct C_1c1ad0 {
    void f_1c1ad0();
    char _0[0x13e8];
    C_1c1ad0_1* m13e8;
    char _13f0[0x88];
    void* m1478;
    Owner* m1480;
    char _1488[0x9d];
    unsigned char m1525;
};
struct C_1c1ad0_1 {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};
struct C_1c1ad0_2 {
    void* m0;
    Owner* m8;
};
void C_1c1ad0::f_1c1ad0() {
    C_1c1ad0_1* x0_1;
    C_1c1ad0_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_1c1ad0_2 fr0;
    x0_1 = m13e8;
    fr0.m0 = m1478;
    x8_2 = m1480;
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
    x0_2 = m13e8;
    x0_2->v30();
    m1525 = 1;
}
}

namespace at_1c1bf0 {
struct C_1c1bf0;
struct C_1c1bf0_1;
struct C_1c1bf0_2;
struct C_1c1bf0_3;
struct C_1c1bf0_4;
struct C_1c1bf0_5;
struct C_1c1bf0_6;
struct C_1c1bf0_7;
struct C_1c1bf0_8;
struct C_1c1bf0_9;
struct C_1c1bf0 {
    void f_1c1bf0();
    char _0[0x13d0];
    unsigned long m13d0;
    char _13d8[0x10];
    C_1c1bf0_1* m13e8;
    char _13f0[0x18];
    C_1c1bf0_7* m1408;
    char _1410[0x8];
    C_1c1bf0_8* m1418;
    char _1420[0x18];
    C_1c1bf0_3* m1438;
    char _1440[0x58];
    void* m1498;
    Owner* m14a0;
    char _14a8[0x7d];
    unsigned char m1525;
    char _1526[0x12];
    C_1c1bf0_9* m1538;
};
struct C_1c1bf0_1 {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};
struct C_1c1bf0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_1c1bf0_3 {
    char _0[0x58];
    C_1c1bf0_2* m58;
};
struct C_1c1bf0_4 {
    void* m0;
    unsigned long m8;
};
struct C_1c1bf0_5 {
    void* m0;
    Owner* m8;
};
struct C_1c1bf0_6 {
    void* m0;
    unsigned long m8;
};
struct C_1c1bf0_7 {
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
struct C_1c1bf0_8 {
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
struct C_1c1bf0_9 {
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
extern char data_16dc7b9;
extern char data_16e5034;
void C_1c1bf0::f_1c1bf0() {
    C_1c1bf0_1* x0_1;
    C_1c1bf0_2* x0_5;
    C_1c1bf0_2* x0_6;
    Owner* x20_1;
    C_1c1bf0_3* x20_2;
    Owner* x8_2;
    C_1c1bf0_4 fr20;
    C_1c1bf0_5 fr10;
    C_1c1bf0_6 fr0;
    x0_1 = m13e8;
    fr10.m0 = m1498;
    x8_2 = m14a0;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13e8->v30();
    m1408->v21(0);
    m1418->v21(0);
    x20_2 = m1438;
    fr0.m0 = &data_16e5034;
    fr0.m8 = 9;
    x0_5 = x20_2->m58;
    if (x0_5) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_5->sub_10d4ee0(&fr20, &fr0);
        x0_6 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_6->sub_10d4410(&fr20, &fr0);
    }
    m1538->v21(1);
    m13d0 = 0x400003e800000ul;
    m1525 = 0;
}
}

namespace at_1c1ef0 {
struct C_1c1ef0_3;
struct C_1c1ef0;
struct C_1c1ef0_1;
struct C_1c1ef0_2;
struct C_1c1ef0_3 {
    void sub_01c1f00(unsigned, unsigned);
};
struct C_1c1ef0 {
    void f_1c1ef0(C_1c1ef0_1* x1, C_1c1ef0_2* x2);
    char _0[0x8];
    C_1c1ef0_3 m8;
};
struct C_1c1ef0_1 {
    unsigned char m0;
};
struct C_1c1ef0_2 {
    unsigned char m0;
};
void C_1c1ef0::f_1c1ef0(C_1c1ef0_1* x1, C_1c1ef0_2* x2) {
    unsigned long x2_1 = x2->m0;
    m8.sub_01c1f00(x1->m0, (unsigned)x2_1);
}
}

namespace at_1c1f00 {
struct C_1c1f00_0 {
    void* m0;
    Owner* m8;
};
void sub_01ba3d0(void*);
void sub_01c1fd0(void*, unsigned, unsigned);
LOCAL void f_1c1f00(C_1c1f00_0* x0, unsigned p1, unsigned p2) {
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
        sub_01c1fd0(x22_2, p1, p2);
    }
    sub_01ba3d0(x19_1);
}
}

namespace at_1c3db0 {
struct C_1c3db0;
struct C_1c3db0_1;
struct C_1c3db0_2;
struct C_1c3db0_3;
struct C_1c3db0 {
    void f_1c3db0(unsigned p1, void* x2, void* x3);
    C_1c3db0_1* m0;
    Owner* m8;
};
struct C_1c3db0_1 {
    void sub_01bebb0(void*, void*, void*);
};
struct C_1c3db0_2 {
    void sub_01ba3d0() noexcept;
};
struct C_1c3db0_3 {
    unsigned short m0;
    char _2[0x2];
};
void C_1c3db0::f_1c3db0(unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    C_1c3db0_1* x0_3;
    C_1c3db0_2* x19_1;
    unsigned short frc_; C_1c3db0_3& frc = *(C_1c3db0_3*)&frc_;
    frc.m0 = p1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_1c3db0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        {
        auto c3_ = [&]() INLINE {
            x19_1->sub_01ba3d0();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3->sub_01bebb0(&frc, x2, x3);
        c3.on = false;
        }
    }
    x19_1->sub_01ba3d0();
}
}

namespace at_1c7a50 {
struct C_1c7a50_4;
struct C_1c7a50_2;
struct C_1c7a50;
struct C_1c7a50_1;
struct C_1c7a50_3;
struct C_1c7a50_4 {
    void sub_017ccf0();
};
struct C_1c7a50_2 {
};
struct C_1c7a50 {
    void sub_01cfbe0();
    void f_1c7a50();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_1c7a50_2 m1000;
    char _1001[0x1f];
    C_1c7a50_1* m1020;
    char _1028[0x3b8];
    Owner* m13e0;
    char _13e8[0x8];
    Owner* m13f0;
    char _13f8[0x8];
    C_1c7a50_3* m1400;
    char _1408[0x8];
    Owner* m1410;
    char _1418[0x8];
    Owner* m1420;
    char _1428[0x8];
    Owner* m1430;
    char _1438[0x8];
    Owner* m1440;
    char _1448[0x8];
    Owner* m1450;
    char _1458[0x8];
    Owner* m1460;
    C_1c7a50_4 m1468;
    char _1469[0xaf];
    Owner* m1518;
};
struct C_1c7a50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_1c7a50_3 {
    void sub_01cc170();
};
extern char data_1b52ef0;
extern char data_1b664c8;
void C_1c7a50::f_1c7a50() {
    Owner* x20_1 = m1518;
    m0 = &data_1b664c8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1468.sub_017ccf0();
    Owner* x20_2 = m1460;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1450;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1440;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1430;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1420;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1410;
    if (x20_7) {
        x20_7->__release_shared();
    }
    m1400->sub_01cc170();
    Owner* x20_8 = m13f0;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m13e0;
    if (x20_9) {
        x20_9->__release_shared();
    }
    C_1c7a50_1* x0_3p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    sub_01cfbe0();
}
}

namespace at_1c9dc0 {
struct C_1c9dc0_4;
struct C_1c9dc0_3;
struct C_1c9dc0;
struct C_1c9dc0_1;
struct C_1c9dc0_2;
struct C_1c9dc0_5;
struct C_1c9dc0_6;
struct C_1c9dc0_7;
struct C_1c9dc0_4 {
    void sub_01cad10(unsigned);
};
struct C_1c9dc0_3 {
};
struct C_1c9dc0 {
    void f_1c9dc0();
    char _0[0x80];
    C_1c9dc0_2* m80;
    char _88[0x1d8];
    C_1c9dc0_3 m260;
    char _261[0xd8f];
    C_1c9dc0_4 mff0;
    char _ff1[0x417];
    C_1c9dc0_1* m1408;
    char _1410[0x8];
    C_1c9dc0_5* m1418;
    char _1420[0x8];
    C_1c9dc0_6* m1428;
    char _1430[0xd8];
    unsigned char m1508;
    char _1509[0x7];
    C_1c9dc0_7* m1510;
    char _1518[0x8];
    void* m1520;
    void* m1528;
    float m1530;
};
struct C_1c9dc0_1 {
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
struct C_1c9dc0_2 {
    void sub_0fb68e0(void*);
};
struct C_1c9dc0_5 {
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
struct C_1c9dc0_6 {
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
struct C_1c9dc0_7 {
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
void C_1c9dc0::f_1c9dc0() {
    m1508 = 4;
    m1510->v21(0);
    m1530 = 14.0f;
    void* x8_7 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    C_1c9dc0_1* x0_2 = m1408;
    m1520 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1528 = x8_7;
    x0_2->v21(1);
    m1418->v21(1);
    C_1c9dc0_2* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb68e0(&m260);
    }
    m1428->v24();
    mff0.sub_01cad10(1);
}
}

namespace at_1cb110 {
struct C_1cb110;
struct C_1cb110_1;
struct C_1cb110 {
    V4 f_1cb110() noexcept;
    char _0[0xf120];
    C_1cb110_1* mf120;
};
struct C_1cb110_1 {
    V4 sub_00e5d50();
};
V4 C_1cb110::f_1cb110() noexcept {
    C_1cb110_1* x0_1 = mf120;
    if (x0_1) {
        return x0_1->sub_00e5d50();
    }
    return *(V4*)&nn::util::Vector3f::ConstantUnitX;
}
}

namespace at_1cc300 {
struct C_1cc300;
struct C_1cc300_1;
struct C_1cc300_2;
struct C_1cc300_3;
struct C_1cc300 {
    void f_1cc300();
    char _0[0x13e8];
    C_1cc300_1* m13e8;
    char _13f0[0x18];
    C_1cc300_3* m1408;
    char _1410[0xa8];
    void* m14b8;
    Owner* m14c0;
};
struct C_1cc300_1 {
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
struct C_1cc300_2 {
    void* m0;
    Owner* m8;
};
struct C_1cc300_3 {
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
void C_1cc300::f_1cc300() {
    C_1cc300_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1cc300_2 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14b8;
    x8_2 = m14c0;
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
    x0_1->v17(&fr0, 1.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1408->v21(1);
}
}

namespace at_1cc410 {
struct C_1cc410;
struct C_1cc410_1;
struct C_1cc410 {
    void sub_01cd940();
    void f_1cc410();
    char _0[0x1408];
    C_1cc410_1* m1408;
};
struct C_1cc410_1 {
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
void C_1cc410::f_1cc410() {
    sub_01cd940();
    m1408->v21(1);
}
}

namespace at_1cc440 {
struct C_1cc440 {
    void sub_01cd940();
    void f_1cc440();
    char _0[0x13d4];
    short m13d4;
    short m13d6;
};
void C_1cc440::f_1cc440() {
    unsigned x8_1 = (unsigned)m13d4;
    unsigned x9_1 = (unsigned)m13d6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m13d4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    sub_01cd940();
}
}

namespace at_1cc470 {
struct C_1cc470;
struct C_1cc470_1;
struct C_1cc470_2;
struct C_1cc470 {
    void f_1cc470();
    char _0[0x13d0];
    unsigned long m13d0;
    char _13d8[0x10];
    C_1cc470_1* m13e8;
    char _13f0[0xb8];
    void* m14a8;
    Owner* m14b0;
    char _14b8[0x68];
    Wide m1520;
    float m1530;
};
struct C_1cc470_1 {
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
struct C_1cc470_2 {
    void* m0;
    Owner* m8;
};
void C_1cc470::f_1cc470() {
    C_1cc470_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1cc470_2 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14a8;
    x8_2 = m14b0;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13d0 = 0x7800003c088889ul;
    m1530 = 14.0f;
    put16(m1520, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_1cc6b0 {
struct C_1cc6b0;
struct C_1cc6b0_1;
struct C_1cc6b0_2;
struct C_1cc6b0_3;
struct C_1cc6b0_4;
struct C_1cc6b0_5;
struct C_1cc6b0_6;
struct C_1cc6b0_7;
struct C_1cc6b0_8;
struct C_1cc6b0_9;
struct C_1cc6b0 {
    void f_1cc6b0();
    char _0[0x13d0];
    unsigned long m13d0;
    char _13d8[0x10];
    C_1cc6b0_1* m13e8;
    char _13f0[0x18];
    C_1cc6b0_7* m1408;
    char _1410[0x8];
    C_1cc6b0_8* m1418;
    char _1420[0x18];
    C_1cc6b0_3* m1438;
    char _1440[0x48];
    void* m1488;
    Owner* m1490;
    char _1498[0x78];
    C_1cc6b0_9* m1510;
};
struct C_1cc6b0_1 {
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
struct C_1cc6b0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_1cc6b0_3 {
    char _0[0x58];
    C_1cc6b0_2* m58;
};
struct C_1cc6b0_4 {
    void* m0;
    unsigned long m8;
};
struct C_1cc6b0_5 {
    void* m0;
    Owner* m8;
};
struct C_1cc6b0_6 {
    void* m0;
    unsigned long m8;
};
struct C_1cc6b0_7 {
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
struct C_1cc6b0_8 {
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
struct C_1cc6b0_9 {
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
extern char data_16dc7b9;
extern char data_16e5034;
void C_1cc6b0::f_1cc6b0() {
    C_1cc6b0_1* x0_1;
    C_1cc6b0_2* x0_4;
    C_1cc6b0_2* x0_5;
    Owner* x20_1;
    C_1cc6b0_3* x20_2;
    Owner* x8_2;
    C_1cc6b0_4 fr20;
    C_1cc6b0_5 fr10;
    C_1cc6b0_6 fr0;
    x0_1 = m13e8;
    fr10.m0 = m1488;
    x8_2 = m1490;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1408->v21(0);
    m1418->v21(0);
    x20_2 = m1438;
    fr0.m0 = &data_16e5034;
    fr0.m8 = 9;
    x0_4 = x20_2->m58;
    if (x0_4) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_4->sub_10d4ee0(&fr20, &fr0);
        x0_5 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_5->sub_10d4410(&fr20, &fr0);
    }
    m1510->v21(1);
    m13d0 = 0x400003e800000ul;
}
}

namespace at_1cd8c0 {
struct C_1cd8c0_1;
struct C_1cd8c0;
struct C_1cd8c0_1 {
    void sub_01cad10(unsigned);
};
struct C_1cd8c0 {
    void f_1cd8c0(unsigned char p1, unsigned p2);
    char _0[0xff0];
    C_1cd8c0_1 mff0;
};
namespace {
    inline unsigned char dec_p2(unsigned x) {
        return (unsigned char)(x - 1);
    }
}
void C_1cd8c0::f_1cd8c0(unsigned char p1, unsigned p2) {
    if (p1 == 7) {
        if (dec_p2(p2) == 0 || dec_p2(p2) == 1) {
            mff0.sub_01cad10(3);
            return;
        }
        mff0.sub_01cad10(p2);
        return;
    }
    mff0.sub_01cad10(p2);
}
}

namespace at_1cd900 {
struct C_1cd900_1;
struct C_1cd900;
struct C_1cd900_1 {
    void sub_01cad10(unsigned);
};
struct C_1cd900 {
    void f_1cd900();
    char _0[0xff0];
    C_1cd900_1 mff0;
    char _ff1[0x3e3];
    short m13d4;
    short m13d6;
};
void C_1cd900::f_1cd900() {
    unsigned x8_1 = (unsigned)m13d4;
    unsigned x9_1 = (unsigned)m13d6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m13d4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_01cad10(4);
}
}

}
// family 0x01c17f0 _ZN3per9at_1c17f08C_1c17f08f_1c17f0Ev
// family 0x01c1920 _ZN3per9at_1c19208C_1c19208f_1c1920Ev
// family 0x01c1960 _ZN3per9at_1c19608C_1c19608f_1c1960Ev
// family 0x01c1980 _ZN3per9at_1c19808C_1c19808f_1c1980Ev
// family 0x01c1ad0 _ZN3per9at_1c1ad08C_1c1ad08f_1c1ad0Ev
// family 0x01c1bf0 _ZN3per9at_1c1bf08C_1c1bf08f_1c1bf0Ev
// family 0x01c1ef0 _ZN3per9at_1c1ef08C_1c1ef08f_1c1ef0EPNS0_10C_1c1ef0_1EPNS0_10C_1c1ef0_2E
// family 0x01c1f00 _ZN3per9at_1c1f008f_1c1f00EPNS0_10C_1c1f00_0Ejj
// family 0x01c3db0 _ZN3per9at_1c3db08C_1c3db08f_1c3db0EjPvS2_
// family 0x01c7a50 _ZN3per9at_1c7a508C_1c7a508f_1c7a50Ev
// family 0x01c9dc0 _ZN3per9at_1c9dc08C_1c9dc08f_1c9dc0Ev
// family 0x01cb110 _ZN3per9at_1cb1108C_1cb1108f_1cb110Ev
// family 0x01cc300 _ZN3per9at_1cc3008C_1cc3008f_1cc300Ev
// family 0x01cc410 _ZN3per9at_1cc4108C_1cc4108f_1cc410Ev
// family 0x01cc440 _ZN3per9at_1cc4408C_1cc4408f_1cc440Ev
// family 0x01cc470 _ZN3per9at_1cc4708C_1cc4708f_1cc470Ev
// family 0x01cc6b0 _ZN3per9at_1cc6b08C_1cc6b08f_1cc6b0Ev
// family 0x01cd8c0 _ZN3per9at_1cd8c08C_1cd8c08f_1cd8c0Ehj
// family 0x01cd900 _ZN3per9at_1cd9008C_1cd9008f_1cd900Ev
