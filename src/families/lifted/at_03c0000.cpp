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
namespace at_3c0510 {
struct C_3c0510;
struct C_3c0510_2;
struct C_3c0510_1;
struct C_3c0510 {
    void f_3c0510();
    char _0[0x8];
    C_3c0510_1* m8;
};
struct C_3c0510_2 {
    void sub_03bfc60(unsigned);
};
struct C_3c0510_1 {
    char _0[0xff0];
    C_3c0510_2 mff0;
};
void C_3c0510::f_3c0510() {
    m8->mff0.sub_03bfc60(10);
}
}

namespace at_3c1f80 {
struct C_3c1f80;
struct C_3c1f80_1;
struct C_3c1f80_2;
struct C_3c1f80_3;
struct C_3c1f80_4;
struct C_3c1f80 {
    void f_3c1f80();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x30];
    C_3c1f80_1* m1618;
    char _1620[0x18];
    C_3c1f80_2* m1638;
    char _1640[0x8];
    C_3c1f80_4* m1648;
    char _1650[0x130];
    void* m1780;
    Owner* m1788;
};
struct C_3c1f80_1 {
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
struct C_3c1f80_2 {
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
struct C_3c1f80_3 {
    void* m0;
    Owner* m8;
};
struct C_3c1f80_4 {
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
void C_3c1f80::f_3c1f80() {
    C_3c1f80_1* x0_1;
    C_3c1f80_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3c1f80_3 fr0;
    x0_1 = m1618;
    fr0.m0 = m1780;
    x8_2 = m1788;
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
    x0_2 = m1638;
    m15e0 = nullptr;
    x0_2->v21(0);
    m1648->v21(0);
}
}

namespace at_3c20b0 {
struct C_3c20b0;
struct C_3c20b0_1;
struct C_3c20b0_2;
struct C_3c20b0_3;
struct C_3c20b0_4;
struct C_3c20b0 {
    void f_3c20b0();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x18];
    unsigned long m1600;
    char _1608[0x10];
    C_3c20b0_1* m1618;
    char _1620[0x18];
    C_3c20b0_2* m1638;
    char _1640[0x8];
    C_3c20b0_3* m1648;
    char _1650[0x130];
    void* m1780;
    Owner* m1788;
    char _1790[0x54];
    unsigned short m17e4;
    char _17e6[0x8a];
    unsigned m1870;
};
struct C_3c20b0_1 {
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
    virtual unsigned v19(void*);
};
struct C_3c20b0_2 {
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
struct C_3c20b0_3 {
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
struct C_3c20b0_4 {
    void* m0;
    Owner* m8;
};
void C_3c20b0::f_3c20b0() {
    C_3c20b0_1* x0_1;
    C_3c20b0_2* x0_3;
    C_3c20b0_3* x0_4;
    C_3c20b0_1* x0_5;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_15;
    C_3c20b0_4 fr0;
    x0_1 = m1618;
    x1_1 = m1780;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_5 = m1618;
        fr0.m0 = m1780;
        x8_15 = m1788;
        fr0.m8 = x8_15;
        if (x8_15) {
            x8_15->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    m15e0 = nullptr;
    x0_3 = m1638;
    m1600 = 0x3c00003c888889ul;
    x0_3->v21(1);
    x0_4 = m1648;
    x0_4->v21(0);
    m1870 = m1870 & 0xfffffff3 | 1;
    m17e4 = 120;
}
}

namespace at_3c2210 {
struct C_3c2210 {
    void sub_03cb860(unsigned);
    void f_3c2210();
    char _0[0x1604];
    short m1604;
    short m1606;
};
void C_3c2210::f_3c2210() {
    if ((int)m1604 < (int)m1606) {
        return;
    }
    sub_03cb860(12);
}
}

namespace at_3c2230 {
struct C_3c2230 {
    void f_3c2230();
    char _0[0x1870];
    unsigned m1870;
};
void C_3c2230::f_3c2230() {
    m1870 = m1870 & 0xfffffffe;
}
}

namespace at_3c2240 {
struct C_3c2240;
struct C_3c2240_1;
struct C_3c2240_2;
struct C_3c2240_3;
struct C_3c2240_4;
struct C_3c2240_5;
struct C_3c2240 {
    void f_3c2240();
    char _0[0x15e0];
    float m15e0;
    float m15e4;
    char _15e8[0x18];
    unsigned long m1600;
    char _1608[0x10];
    C_3c2240_1* m1618;
    char _1620[0x18];
    C_3c2240_2* m1638;
    char _1640[0x8];
    C_3c2240_3* m1648;
    char _1650[0x140];
    void* m1790;
    Owner* m1798;
    char _17a0[0x44];
    unsigned short m17e4;
    char _17e6[0x8a];
    unsigned m1870;
};
struct C_3c2240_1 {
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
struct C_3c2240_2 {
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
struct C_3c2240_3 {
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
struct C_3c2240_4 {
    void* m0;
    Owner* m8;
};
struct C_3c2240_5 {
    float m0;
};
extern C_3c2240_5 data_1cc6e80;
void C_3c2240::f_3c2240() {
    float s0_2;
    float s0_3;
    C_3c2240_1* x0_1;
    C_3c2240_2* x0_2;
    C_3c2240_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_3c2240_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1790;
    x8_2 = m1798;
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
    s0_2 = data_1cc6e80.m0;
    s0_3 = s0_2 * 0.8999999761581421f;
    m1600 = 0x7800003c088889ul;
    x0_2 = m1638;
    m15e0 = s0_3;
    m15e4 = s0_3;
    x0_2->v21(1);
    x0_3 = m1648;
    x0_3->v21(0);
    m1870 = m1870 & 0xfffffff3 | 1;
    m17e4 = 120;
}
}

namespace at_3c23a0 {
struct C_3c23a0_1;
struct C_3c23a0;
struct C_3c23a0_1 {
    void sub_03bfc60(unsigned);
};
struct C_3c23a0 {
    void f_3c23a0();
    char _0[0xff0];
    C_3c23a0_1 mff0;
    char _ff1[0x613];
    short m1604;
    short m1606;
};
void C_3c23a0::f_3c23a0() {
    if ((int)m1604 < (int)m1606) {
        return;
    }
    mff0.sub_03bfc60(1);
}
}

namespace at_3c23d0 {
struct C_3c23d0;
struct C_3c23d0_1;
struct C_3c23d0_2;
struct C_3c23d0_3;
struct C_3c23d0_4;
struct C_3c23d0 {
    void f_3c23d0();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x30];
    C_3c23d0_1* m1618;
    char _1620[0x18];
    C_3c23d0_2* m1638;
    char _1640[0x8];
    C_3c23d0_3* m1648;
    char _1650[0xb0];
    void* m1700;
    Owner* m1708;
};
struct C_3c23d0_1 {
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
struct C_3c23d0_2 {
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
struct C_3c23d0_3 {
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
struct C_3c23d0_4 {
    void* m0;
    Owner* m8;
};
void C_3c23d0::f_3c23d0() {
    C_3c23d0_1* x0_1;
    C_3c23d0_2* x0_2;
    C_3c23d0_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_3c23d0_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1700;
    x8_2 = m1708;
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
    x0_2 = m1638;
    m15e0 = nullptr;
    x0_2->v21(1);
    x0_3 = m1648;
    x0_3->v21(0);
}
}

namespace at_3c24f0 {
struct C_3c24f0_1;
struct C_3c24f0;
struct C_3c24f0_2;
struct C_3c24f0_1 {
    void sub_03bfc60(unsigned);
};
struct C_3c24f0 {
    void sub_03cb950();
    void f_3c24f0();
    char _0[0xff0];
    C_3c24f0_1 mff0;
    char _ff1[0x627];
    C_3c24f0_2* m1618;
};
struct C_3c24f0_2 {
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
void C_3c24f0::f_3c24f0() {
    sub_03cb950();
    if (m1618->v23(0) >> 0 & 1) {
        mff0.sub_03bfc60(4);
        return;
    }
}
}

namespace at_3c2540 {
struct C_3c2540;
struct C_3c2540_1;
struct C_3c2540_2;
struct C_3c2540_3;
struct C_3c2540_4;
struct C_3c2540_5;
struct C_3c2540 {
    void sub_03cb950();
    void f_3c2540();
    char _0[0x15e0];
    float m15e0;
    float m15e4;
    char _15e8[0x18];
    unsigned long m1600;
    char _1608[0x10];
    C_3c2540_1* m1618;
    char _1620[0x18];
    C_3c2540_3* m1638;
    char _1640[0x8];
    C_3c2540_2* m1648;
    char _1650[0xf0];
    void* m1740;
    Owner* m1748;
    char _1750[0x1b8];
    unsigned char m1908;
};
struct C_3c2540_1 {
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
struct C_3c2540_2 {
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
struct C_3c2540_3 {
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
struct C_3c2540_4 {
    void* m0;
    Owner* m8;
};
struct C_3c2540_5 {
    float m0;
};
extern C_3c2540_5 data_1cc6e80;
void C_3c2540::f_3c2540() {
    float s0_3;
    C_3c2540_1* x0_1;
    C_3c2540_2* x0_3;
    C_3c2540_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_3c2540_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1740;
    x8_2 = m1748;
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
    s0_3 = data_1cc6e80.m0 * 7.0f;
    m15e0 = s0_3;
    m15e4 = s0_3;
    sub_03cb950();
    m1600 = 0x1e00003d088889ul;
    m1908 = 0;
    x0_3 = m1648;
    x0_3->v21(1);
    x0_4 = m1638;
    x0_4->v21(0);
}
}

namespace at_3c2690 {
struct C_3c2690_2;
struct C_3c2690;
struct C_3c2690_1;
struct C_3c2690_3;
struct C_3c2690_2 {
    void sub_03bfc60(unsigned);
};
struct C_3c2690 {
    void sub_03cd670();
    void f_3c2690();
    char _0[0xff0];
    C_3c2690_2 mff0;
    char _ff1[0x613];
    short m1604;
    short m1606;
    char _1608[0x60];
    C_3c2690_3* m1668;
    char _1670[0x298];
    unsigned char m1908;
};
struct C_3c2690_1 {
    float m0;
};
struct C_3c2690_3 {
    unsigned sub_00ef9d0(unsigned, float);
};
extern C_3c2690_1 data_16afa04;
void C_3c2690::f_3c2690() {
    unsigned x20_1 = m1668->sub_00ef9d0(536870880, data_16afa04.m0);
    sub_03cd670();
    if (x20_1 >> 0 & 1 || m1908 != 0 || (int)m1604 >= (int)m1606) {
        mff0.sub_03bfc60(5);
        return;
    }
}
}

namespace at_3c2700 {
struct C_3c2700;
struct C_3c2700_1;
struct C_3c2700_2;
struct C_3c2700_3;
struct C_3c2700_4;
struct C_3c2700 {
    void f_3c2700();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x18];
    unsigned long m1600;
    char _1608[0x10];
    C_3c2700_1* m1618;
    char _1620[0x18];
    C_3c2700_3* m1638;
    char _1640[0x8];
    C_3c2700_2* m1648;
    char _1650[0xc0];
    void* m1710;
    Owner* m1718;
    char _1720[0x1e8];
    unsigned char m1908;
};
struct C_3c2700_1 {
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
struct C_3c2700_2 {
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
struct C_3c2700_3 {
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
struct C_3c2700_4 {
    void* m0;
    Owner* m8;
};
void C_3c2700::f_3c2700() {
    C_3c2700_1* x0_1;
    C_3c2700_2* x0_2;
    C_3c2700_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_3c2700_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1710;
    x8_2 = m1718;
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
    m15e0 = nullptr;
    m1600 = 0x700003e124925ul;
    if (m1908 == 0) {
        x0_2 = m1648;
        x0_2->v21(1);
    }
    x0_3 = m1638;
    x0_3->v21(0);
}
}

namespace at_3c2840 {
struct C_3c2840_1;
struct C_3c2840;
struct C_3c2840_2;
struct C_3c2840_3;
struct C_3c2840_1 {
    void sub_03bfc60(unsigned);
};
struct C_3c2840 {
    void sub_03cd670();
    void f_3c2840();
    char _0[0xff0];
    C_3c2840_1 mff0;
    char _ff1[0x613];
    short m1604;
    short m1606;
    char _1608[0x10];
    C_3c2840_2* m1618;
    char _1620[0x28];
    C_3c2840_3* m1648;
    char _1650[0x2b8];
    unsigned char m1908;
};
struct C_3c2840_2 {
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
struct C_3c2840_3 {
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
void C_3c2840::f_3c2840() {
    if ((int)m1604 >= (int)m1606) {
        m1648->v21(0);
    }
    sub_03cd670();
    if (m1618->v23(0) >> 0 & 1) {
        if (m1908 != 0) {
            mff0.sub_03bfc60(6);
            return;
        }
        mff0.sub_03bfc60(8);
        return;
    }
}
}

namespace at_3c2fc0 {
struct C_3c2fc0;
struct C_3c2fc0_1;
struct C_3c2fc0_2;
struct C_3c2fc0_3;
struct C_3c2fc0_4;
struct C_3c2fc0 {
    void sub_03cc8b0();
    void f_3c2fc0();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0xc];
    unsigned m15f4;
    char _15f8[0x20];
    C_3c2fc0_1* m1618;
    char _1620[0x18];
    C_3c2fc0_3* m1638;
    char _1640[0x8];
    C_3c2fc0_2* m1648;
    char _1650[0x88];
    unsigned char m16d8;
    char _16d9[0x77];
    void* m1750;
    Owner* m1758;
};
struct C_3c2fc0_1 {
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
struct C_3c2fc0_2 {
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
struct C_3c2fc0_3 {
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
struct C_3c2fc0_4 {
    void* m0;
    Owner* m8;
};
void C_3c2fc0::f_3c2fc0() {
    C_3c2fc0_1* x0_1;
    C_3c2fc0_2* x0_2;
    C_3c2fc0_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_3c2fc0_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1750;
    x8_2 = m1758;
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
    m15e0 = nullptr;
    m16d8 = 1;
    x0_2 = m1648;
    x0_2->v21(0);
    x0_3 = m1638;
    x0_3->v21(0);
    m15f4 = 119304640;
    sub_03cc8b0();
}
}

namespace at_3c3560 {
struct C_3c3560 {
    void f_3c3560();
    char _0[0x15f4];
    unsigned m15f4;
};
void C_3c3560::f_3c3560() {
    m15f4 = 35791392;
}
}

namespace at_3c3720 {
struct C_3c3720_1;
struct C_3c3720;
struct C_3c3720_2;
struct C_3c3720_1 {
    void sub_03bfc60(unsigned);
};
struct C_3c3720 {
    void f_3c3720();
    char _0[0xff0];
    C_3c3720_1 mff0;
    char _ff1[0x627];
    C_3c3720_2* m1618;
};
struct C_3c3720_2 {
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
void C_3c3720::f_3c3720() {
    if (m1618->v23(0) >> 0 & 1) {
        mff0.sub_03bfc60(12);
        return;
    }
}
}

namespace at_3c3770 {
struct C_3c3770;
struct C_3c3770_1;
struct C_3c3770_2;
struct C_3c3770_3;
struct C_3c3770_4;
struct C_3c3770 {
    void sub_03cb950();
    void f_3c3770();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x30];
    C_3c3770_1* m1618;
    char _1620[0x18];
    C_3c3770_3* m1638;
    char _1640[0x8];
    C_3c3770_2* m1648;
    char _1650[0x110];
    void* m1760;
    Owner* m1768;
    char _1770[0x130];
    unsigned char m18a0;
};
struct C_3c3770_1 {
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
struct C_3c3770_2 {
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
struct C_3c3770_3 {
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
struct C_3c3770_4 {
    void* m0;
    Owner* m8;
};
void C_3c3770::f_3c3770() {
    C_3c3770_1* x0_1;
    C_3c3770_2* x0_3;
    C_3c3770_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_3c3770_4 fr0;
    x0_1 = m1618;
    fr0.m0 = m1760;
    x8_2 = m1768;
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
    x0_1->v17(&fr0, 0.03333299979567528f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m15e0 = nullptr;
    sub_03cb950();
    x0_3 = m1648;
    x0_3->v21(0);
    x0_4 = m1638;
    x0_4->v21(1);
    m18a0 = 0;
}
}

namespace at_3c3980 {
struct C_3c3980;
struct C_3c3980_1;
struct C_3c3980 {
    void f_3c3980();
    char _0[0x1880];
    C_3c3980_1* m1880;
    Owner* m1888;
};
struct C_3c3980_1 {
    void sub_0fac040();
};
void C_3c3980::f_3c3980() {
    C_3c3980_1* x0_1 = m1880;
    if (x0_1) {
        x0_1->sub_0fac040();
        m1880 = nullptr;
        Owner* x8_1 = m1888;
        m1888 = nullptr;
        if (x8_1) {
            x8_1->__release_shared();
        }
    }
}
}

namespace at_3c3a00 {
struct C_3c3a00;
struct C_3c3a00_1;
struct C_3c3a00_2;
struct C_3c3a00_3;
struct C_3c3a00_4;
struct C_3c3a00 {
    void f_3c3a00();
    char _0[0x18a8];
    C_3c3a00_2* m18a8;
};
struct C_3c3a00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_3c3a00_2 {
    void sub_03ba940(void*, void*, unsigned);
};
struct C_3c3a00_3 {
    void* m0;
    unsigned long m8;
};
struct C_3c3a00_4 {
    void* m0;
    C_3c3a00* m8;
    char _10[0x10];
    C_3c3a00_1* m20;
    char _28[0x8];
};
extern char data_16e2de4;
extern char data_1b81ca8;
void C_3c3a00::f_3c3a00() {
    C_3c3a00_1* x0_2p;
    C_3c3a00_2* x8_1;
    C_3c3a00_3 fr30;
    C_3c3a00_4 fr0;
    x8_1 = m18a8;
    fr30.m0 = &data_16e2de4;
    fr30.m8 = 10;
    fr0.m0 = &data_1b81ca8;
    fr0.m8 = this;
    fr0.m20 = (C_3c3a00_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_3c3a00_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x8_1->sub_03ba940(&fr30, &fr0, 0);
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

namespace at_3c3e70 {
struct C_3c3e70 {
    void sub_03cb860(unsigned);
    void f_3c3e70();
    char _0[0x15ec];
    unsigned m15ec;
    unsigned m15f0;
    unsigned m15f4;
};
LOCAL void C_3c3e70::f_3c3e70() {
    unsigned t1 = m15f0;
    unsigned t2 = m15ec;
    unsigned x8_2 = t1 - t2;
    if (((int)(t1 - t2) < 0 ? -x8_2 : x8_2) <= m15f4) {
        sub_03cb860(2);
    }
}
}

namespace at_3c3eb0 {
struct C_3c3eb0;
struct C_3c3eb0_1;
struct C_3c3eb0_2;
struct C_3c3eb0 {
    void f_3c3eb0();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0x30];
    C_3c3eb0_1* m1618;
    char _1620[0x110];
    void* m1730;
    Owner* m1738;
};
struct C_3c3eb0_1 {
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
struct C_3c3eb0_2 {
    void* m0;
    Owner* m8;
};
void C_3c3eb0::f_3c3eb0() {
    C_3c3eb0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_3c3eb0_2 fr0;
    x0_1 = m1618;
    fr0.m0 = m1730;
    x8_2 = m1738;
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
    m15e0 = nullptr;
}
}

namespace at_3c4030 {
struct C_3c4030_0;
struct C_3c4030_1;
struct C_3c4030_2;
struct C_3c4030_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_3c4030_1* m20;
    char _28[0x8];
};
struct C_3c4030_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3c4030_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b81c60;
void f_3c4030(void* x0, C_3c4030_2* x1) {
    C_3c4030_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1b81c60;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_3c4030_1*)&fr0;
    fr0.sub_0120150(x0);
    C_3c4030_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_3c4f30 {
struct C_3c4f30_6;
struct C_3c4f30;
struct C_3c4f30_1;
struct C_3c4f30_2;
struct C_3c4f30_3;
struct C_3c4f30_4;
struct C_3c4f30_5;
struct C_3c4f30_6 {
};
struct C_3c4f30 {
    unsigned sub_03bb380();
    bool sub_03bb480();
    void f_3c4f30(unsigned p1, C_3c4f30_5* x2);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_3c4f30_6 m130;
};
struct C_3c4f30_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_3c4f30_4* m20;
    char _28[0x8];
};
struct C_3c4f30_2 {
    char _0[0x20];
    C_3c4f30_3* m20;
};
struct C_3c4f30_3 {
    virtual void v0();
    virtual void v1();
    virtual C_3c4f30_4* v2();
    virtual void v3(void*);
};
struct C_3c4f30_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3c4f30_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1caf440;
void C_3c4f30::f_3c4f30(unsigned p1, C_3c4f30_5* x2) {
    C_3c4f30_1 fr0;
    if (sub_03bb380() >> 0 & 1) {
        bool x0_3 = sub_03bb480();
        if (p1 != 0 && x0_3) {
            m120 = p1;
            C_3c4f30_2* x8_2 = (C_3c4f30_2*)(!x2->m20 ? (char*)&data_1caf440 : (char*)x2);
            void* x19_2 = &m130;
            C_3c4f30_3* x0_4 = x8_2->m20;
            if (x0_4) {
                if ((void*)x8_2 == (void*)x0_4) {
                    fr0.m20 = (C_3c4f30_4*)&fr0;
                    x0_4->v3(&fr0);
                } else {
                    fr0.m20 = x0_4->v2();
                }
            } else {
                fr0.m20 = nullptr;
            }
            fr0.sub_0085af0(x19_2);
            C_3c4f30_4* x0_6p = fr0.m20;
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
}

namespace at_3c5420 {
struct C_3c5420;
struct C_3c5420_1;
struct C_3c5420_2;
struct C_3c5420_3;
struct C_3c5420 {
    void f_3c5420(bool p1);
    C_3c5420_2* m0;
    Owner* m8;
};
struct C_3c5420_1 {
    void sub_03b7e20();
};
struct C_3c5420_2 {
    char _0[0x1608];
    C_3c5420_3* m1608;
};
struct C_3c5420_3 {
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
LOCAL void C_3c5420::f_3c5420(bool p1) {
    C_3c5420_1* x19_1;
    C_3c5420_2* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_3c5420_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        C_3c5420_3* x0_3 = x8_1->m1608;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (!p1 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    x19_1->sub_03b7e20();
}
}

namespace at_3cb860 {
struct C_3cb860_1;
struct C_3cb860;
struct C_3cb860_2;
struct C_3cb860_1 {
    void sub_03bfc60(unsigned);
};
struct C_3cb860 {
    void f_3cb860(unsigned p1);
    char _0[0xff0];
    C_3cb860_1 mff0;
    char _ff1[0x677];
    C_3cb860_2* m1668;
};
struct C_3cb860_2 {
    bool sub_00ef9d0(unsigned, float);
};
void C_3cb860::f_3cb860(unsigned p1) {
    if (m1668->sub_00ef9d0(1073741824, 8.0f)) {
        mff0.sub_03bfc60(3);
        return;
    }
    mff0.sub_03bfc60(p1);
}
}

namespace at_3ce3b0 {
struct C_3ce3b0;
struct C_3ce3b0_1;
struct C_3ce3b0_2;
struct C_3ce3b0 {
    void f_3ce3b0(unsigned long x1, void* x2);
    C_3ce3b0_1* m0;
    Owner* m8;
};
struct C_3ce3b0_1 {
    void sub_03ce430(unsigned long, void*);
};
struct C_3ce3b0_2 {
    void sub_03b7e20() noexcept;
};
LOCAL void C_3ce3b0::f_3ce3b0(unsigned long x1, void* x2) {
    Owner* x0_1;
    C_3ce3b0_1* x0_3;
    C_3ce3b0_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_3ce3b0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_03b7e20();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_03ce430(x1 & 65535, x2);
        cw.on = false;
    }
    x19_1->sub_03b7e20();
}
}

namespace at_3cecf0 {
struct C_3cecf0;
struct C_3cecf0_1;
struct C_3cecf0_3;
struct C_3cecf0_2;
struct C_3cecf0 {
    void f_3cecf0(void* x1);
    C_3cecf0_2* m0;
    Owner* m8;
};
struct C_3cecf0_1 {
    void sub_03b7e20();
};
struct C_3cecf0_3 {
    void sub_0f9ec50(void*);
};
struct C_3cecf0_2 {
    char _0[0x17b0];
    C_3cecf0_3 m17b0;
};
LOCAL void C_3cecf0::f_3cecf0(void* x1) {
    C_3cecf0_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_3cecf0_1* x0_2 = (C_3cecf0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_3cecf0_2* x8_1 = m0;
            if (x8_1) {
                x8_1->m17b0.sub_0f9ec50(x1);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_03b7e20();
}
}

}
// family 0x03c0510 _ZN3per9at_3c05108C_3c05108f_3c0510Ev
// family 0x03c1f80 _ZN3per9at_3c1f808C_3c1f808f_3c1f80Ev
// family 0x03c20b0 _ZN3per9at_3c20b08C_3c20b08f_3c20b0Ev
// family 0x03c2210 _ZN3per9at_3c22108C_3c22108f_3c2210Ev
// family 0x03c2230 _ZN3per9at_3c22308C_3c22308f_3c2230Ev
// family 0x03c2240 _ZN3per9at_3c22408C_3c22408f_3c2240Ev
// family 0x03c23a0 _ZN3per9at_3c23a08C_3c23a08f_3c23a0Ev
// family 0x03c23d0 _ZN3per9at_3c23d08C_3c23d08f_3c23d0Ev
// family 0x03c24f0 _ZN3per9at_3c24f08C_3c24f08f_3c24f0Ev
// family 0x03c2540 _ZN3per9at_3c25408C_3c25408f_3c2540Ev
// family 0x03c2690 _ZN3per9at_3c26908C_3c26908f_3c2690Ev
// family 0x03c2700 _ZN3per9at_3c27008C_3c27008f_3c2700Ev
// family 0x03c2840 _ZN3per9at_3c28408C_3c28408f_3c2840Ev
// family 0x03c2fc0 _ZN3per9at_3c2fc08C_3c2fc08f_3c2fc0Ev
// family 0x03c3560 _ZN3per9at_3c35608C_3c35608f_3c3560Ev
// family 0x03c3720 _ZN3per9at_3c37208C_3c37208f_3c3720Ev
// family 0x03c3770 _ZN3per9at_3c37708C_3c37708f_3c3770Ev
// family 0x03c3980 _ZN3per9at_3c39808C_3c39808f_3c3980Ev
// family 0x03c3a00 _ZN3per9at_3c3a008C_3c3a008f_3c3a00Ev
// family 0x03c3e70 _ZN3per9at_3c3e708C_3c3e708f_3c3e70Ev
// family 0x03c3eb0 _ZN3per9at_3c3eb08C_3c3eb08f_3c3eb0Ev
// family 0x03c4030 _ZN3per9at_3c40308f_3c4030EPvPNS0_10C_3c4030_2E
// family 0x03c4f30 _ZN3per9at_3c4f308C_3c4f308f_3c4f30EjPNS0_10C_3c4f30_5E
// family 0x03c5420 _ZN3per9at_3c54208C_3c54208f_3c5420Eb
// family 0x03cb860 _ZN3per9at_3cb8608C_3cb8608f_3cb860Ej
// family 0x03ce3b0 _ZN3per9at_3ce3b08C_3ce3b08f_3ce3b0EmPv
// family 0x03cecf0 _ZN3per9at_3cecf08C_3cecf08f_3cecf0EPv
