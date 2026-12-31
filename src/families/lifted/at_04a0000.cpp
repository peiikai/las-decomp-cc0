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
namespace at_4a14a0 {
struct C_4a14a0;
struct C_4a14a0_1;
struct C_4a14a0_2;
struct C_4a14a0_3;
struct C_4a14a0_4;
struct C_4a14a0 {
    unsigned f_4a14a0();
    char _0[0xbed];
    unsigned char mbed;
};
struct C_4a14a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4a14a0_2 {
    char _0[0xdb];
    unsigned char mdb;
};
struct C_4a14a0_3 {
    void* m0;
    char _8[0x18];
    C_4a14a0_1* m20;
    char _28[0x8];
};
struct C_4a14a0_4 {
    void sub_015c200(void*, void*);
    C_4a14a0_2* m0;
    Owner* m8;
};
extern char data_1b60a08;
unsigned C_4a14a0::f_4a14a0() {
    C_4a14a0_1* x0_2p;
    unsigned x19_2;
    Owner* x20_2;
    Owner* x20_3;
    C_4a14a0_2* x8_5;
    unsigned long x8_9;
    unsigned long x91;
    C_4a14a0_3 fr10;
    C_4a14a0_4 fr0;
    fr10.m0 = &data_1b60a08;
    fr10.m20 = (C_4a14a0_1*)&fr10;
    {
    auto c4_ = [&]() INLINE {
        C_4a14a0_1* x0_9e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_9e) {
            x0_9e->v4();
        } else {
            if (x0_9e) {
                x0_9e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_015c200(this, &fr10);
    c4.on = false;
    }
    x0_2p = fr10.m20;
    if ((void*)&fr10 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x8_5 = fr0.m0;
    x20_2 = fr0.m8;
    if (!isAlive(Copy((const void*)x8_5, (Owner*)x20_2))) {
        x19_2 = 0;
    } else {
        x8_9 = fr0.m0->mdb;
        if ((unsigned)x8_9 != 5) {
            x91 = (unsigned long)((unsigned)x8_9 == 0);
        } else {
            x91 = (unsigned long)(mbed == 3);
        }
        x19_2 = x91 != 0;
    }
    x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    return x19_2;
}
}

namespace at_4a5c30 {
struct C_4a5c30 {
    void sub_001de40();
    void f_4a5c30();
    char _0[0x1628];
    void* m1628;
    Owner* m1630;
};
void C_4a5c30::f_4a5c30() {
    m1628 = nullptr;
    Owner* x19_1 = m1630;
    m1630 = nullptr;
    if (x19_1) {
        x19_1->__release_shared();
    }
    sub_001de40();
}
}

namespace at_4a6480 {
struct C_4a6480_2;
struct C_4a6480;
struct C_4a6480_1;
struct C_4a6480_2 {
    void sub_04a6800(unsigned);
};
struct C_4a6480 {
    void sub_04a1640(unsigned, void*, void*);
    void f_4a6480(C_4a6480_1* x1, void* x2, void* x3);
    char _0[0xff0];
    C_4a6480_2 mff0;
};
struct C_4a6480_1 {
    unsigned char m0;
};
void C_4a6480::f_4a6480(C_4a6480_1* x1, void* x2, void* x3) {
    sub_04a1640((unsigned)(unsigned long)x1, x2, x3);
    if (x1->m0 != 0) {
        return;
    }
    mff0.sub_04a6800(5);
}
}

namespace at_4a84d0 {
struct C_4a84d0;
struct C_4a84d0_1;
struct C_4a84d0_2;
struct C_4a84d0_3;
struct C_4a84d0_4;
struct C_4a84d0_5;
struct C_4a84d0_6;
struct C_4a84d0 {
    void f_4a84d0();
    char _0[0x1490];
    void* m1490;
    char _1498[0x4];
    unsigned m149c;
    unsigned m14a0;
    char _14a4[0x3c];
    C_4a84d0_5* m14e0;
    Owner* m14e8;
    C_4a84d0_3* m14f0;
    char _14f8[0x18];
    C_4a84d0_4* m1510;
};
struct C_4a84d0_1 {
    void sub_04aafa0();
    C_4a84d0_5* m0;
    Owner* m8;
};
struct C_4a84d0_2 {
    void sub_04ab120();
    C_4a84d0_5* m0;
    Owner* m8;
};
struct C_4a84d0_3 {
    C_4a84d0_6* m0;
};
struct C_4a84d0_4 {
    char _0[0xca];
    unsigned short mca;
};
struct C_4a84d0_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_4a84d0_6 {
    char _0[0xa8];
    void* ma8;
};
void C_4a84d0::f_4a84d0() {
    C_4a84d0_1 fr10;
    C_4a84d0_2 fr0;
    m1490 = nullptr;
    C_4a84d0_3* x0_1 = m14f0;
    void* x8_2 = x0_1->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    m149c = 0;
    m14a0 = 0;
    C_4a84d0_4* x8_4 = m1510;
    unsigned x9_1 = x8_4->mca;
    x8_4->mca = x9_1 | 2048;
    C_4a84d0_5* x8_5 = m14e0;
    Owner* x20_1 = m14e8;
    fr10.m0 = x8_5;
    fr10.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
        fr10.sub_04aafa0();
        x20_1->__release_shared();
    } else {
        fr10.sub_04aafa0();
    }
    C_4a84d0_5* x8_9 = m14e0;
    Owner* x20_2 = m14e8;
    fr0.m0 = x8_9;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
        fr0.sub_04ab120();
        x20_2->__release_shared();
    } else {
        fr0.sub_04ab120();
    }
    m14e0->m1c4 = 0;
}
}

namespace at_4a8610 {
struct C_4a8610_1;
struct C_4a8610;
struct C_4a8610_2;
struct C_4a8610_1 {
    void sub_04a6800(unsigned);
};
struct C_4a8610 {
    void sub_04ab1d0();
    void f_4a8610();
    char _0[0xff0];
    C_4a8610_1 mff0;
    char _ff1[0x4df];
    C_4a8610_2* m14d0;
};
struct C_4a8610_2 {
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
void C_4a8610::f_4a8610() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_04a6800(2);
        return;
    }
    sub_04ab1d0();
}
}

namespace at_4a8980 {
struct C_4a8980_0;
struct C_4a8980_1;
struct C_4a8980_2;
struct C_4a8980_5;
struct C_4a8980_3;
struct C_4a8980_4;
struct C_4a8980_0 {
    char _0[0x9c];
    unsigned char m9c;
    char _9d[0xb];
    unsigned char ma8;
};
struct C_4a8980_1 {
    char _0[0x4b8];
    C_4a8980_2* m4b8;
    Owner* m4c0;
};
struct C_4a8980_2 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_4a8980_5 {
};
struct C_4a8980_3 {
    char _0[0xff0];
    C_4a8980_5 mff0;
    char _ff1[0x4c3];
    short m14b4;
    short m14b6;
    char _14b8[0x149];
    unsigned char m1601;
};
struct C_4a8980_4 {
    C_4a8980_0* m0;
};
void sub_0007370();
void sub_001bcf0();
void sub_04a6800(void*, unsigned) noexcept;
void sub_04ab1d0(void*) noexcept;
void sub_0df83c0(unsigned, unsigned) noexcept;
extern __attribute__((aligned(8))) C_4a8980_4 data_1cc1368;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_4a8980(C_4a8980_3* x0) {
    if ((int)x0->m14b4 < (int)x0->m14b6) {
        sub_04ab1d0(x0);
        return;
    }
    C_4a8980_0* x8_3 = data_1cc1368.m0;
    if (x8_3->ma8 >> 1 & 1 && !((unsigned long)x8_3->m9c >> 1 & 1)) {
        sub_0df83c0(1, 0);
        x0->m1601 = 1;
        C_4a8980_1* x20_2 = (C_4a8980_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_4a8980_2* x21_2 = x20_2->m4b8;
        Owner* x20_3 = x20_2->m4c0;
        if (x20_3) {
            x20_3->__add_shared();
            x20_3->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_3) {
            x20_3->__release_shared();
        }
        if (x22_1) {
            x21_2->m1b8c = x21_2->m1b8c | 8192;
        }
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    sub_04a6800(&x0->mff0, 3);
}
}

namespace at_4a9000 {
struct C_4a9000_1;
struct C_4a9000;
struct C_4a9000_2;
struct C_4a9000_3;
struct C_4a9000_1 {
    void sub_04a6800(unsigned);
};
struct C_4a9000 {
    void f_4a9000();
    char _0[0xff0];
    C_4a9000_1 mff0;
    char _ff1[0x4df];
    C_4a9000_2* m14d0;
    char _14d8[0x38];
    C_4a9000_3* m1510;
};
struct C_4a9000_2 {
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
struct C_4a9000_3 {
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
    virtual unsigned v23();
};
void C_4a9000::f_4a9000() {
    if (!(m14d0->v23(0) >> 0 & 1)) {
        return;
    }
    if (m1510->v23() >> 0 & 1) {
        mff0.sub_04a6800(7);
        return;
    }
    mff0.sub_04a6800(4);
}
}

namespace at_4a97c0 {
struct C_4a97c0_1;
struct C_4a97c0;
struct C_4a97c0_2;
struct C_4a97c0_1 {
    void sub_04a6800(unsigned);
};
struct C_4a97c0 {
    void f_4a97c0();
    char _0[0xff0];
    C_4a97c0_1 mff0;
    char _ff1[0x4df];
    C_4a97c0_2* m14d0;
};
struct C_4a97c0_2 {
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
void C_4a97c0::f_4a97c0() {
    if (m14d0->v22() == 3) {
        mff0.sub_04a6800(0);
        return;
    }
}
}

namespace at_4a9c10 {
struct C_4a9c10_3;
struct C_4a9c10;
struct C_4a9c10_2;
struct C_4a9c10_1;
struct C_4a9c10_3 {
    void sub_04a6800(unsigned) noexcept;
};
struct C_4a9c10 {
    void f_4a9c10() noexcept;
    char _0[0x80];
    C_4a9c10_1* m80;
    char _88[0xf68];
    C_4a9c10_3 mff0;
    char _ff1[0x4bf];
    float m14b0;
    short m14b4;
    short m14b6;
    char _14b8[0x158];
    V4 m1610;
    char _1620[0x20];
    V4 m1640;
    V4 m1650;
};
struct C_4a9c10_2 {
    float m0;
    char _4[0x4];
    float m8;
};
struct C_4a9c10_1 {
    float sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_4a9c10_2 mb0;
    char _bc[0x24];
    unsigned char me0;
};
void sub_0fb63e0();
extern C_4a9c10_2 data_1cc6e10;
void C_4a9c10::f_4a9c10() noexcept {
    C_4a9c10_1* x20_1;
    C_4a9c10_2* x8_3;
    C_4a9c10_2* x8_5;
    unsigned x8_1 = (unsigned)m14b4;
    unsigned x9_1 = (unsigned)m14b6;
    if ((int)x8_1 < (int)x9_1) {
        float s8_1 = 0.0f;
        if (x8_1 != 0 && x9_1 != 0) {
            s8_1 = (float)(int)x8_1 * m14b0;
        }
        V4 q2_1 = m1640;
        V4 q3_1 = m1650;
        C_4a9c10_1* x21_1 = m80;
        if (x21_1) {
            if (x21_1->me0 != 0) {
                x21_1->sub_0fb63e0();
                q3_1 = q3_1;
                q2_1 = q2_1;
            }
            x20_1 = m80;
            x8_3 = &x21_1->mb0;
        } else {
            x20_1 = nullptr;
            x8_3 = &data_1cc6e10;
        }
        float s9_1 = 1.0f - s8_1;
        V4 q1_4 = vOne(s9_1 * vGet(q2_1, 0) + s8_1 * vGet(q3_1, 0) - x8_3->m0);
        V4 q0_6 = vMix(m1610, q1_4, 4, 1, 2, 3);
        m1610 = q0_6;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                ((void (*)(unsigned long))sub_0fb63e0)((unsigned long)x20_1);
                q3_1 = q3_1;
                q2_1 = q2_1;
                q0_6 = m1610;
            }
            x8_5 = &x20_1->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        m1610 = vMix(vMix(q0_6, vOne(s9_1 * vGet(q2_1, 2) + s8_1 * vGet(q3_1, 2) - x8_5->m8), 0, 1, 4, 3), vOne(0.0f), 0, 1, 2, 4);
        return;
    }
    C_4a9c10_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00(&m1650);
    }
    mff0.sub_04a6800(1);
}
}

namespace at_4a9d70 {
struct C_4a9d70;
struct C_4a9d70_1;
struct C_4a9d70_2;
struct C_4a9d70 {
    void f_4a9d70();
    char _0[0x14e0];
    C_4a9d70_1* m14e0;
    char _14e8[0x28];
    C_4a9d70_2* m1510;
};
struct C_4a9d70_1 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_4a9d70_2 {
    char _0[0x172];
    unsigned char m172;
};
void C_4a9d70::f_4a9d70() {
    m14e0->v21(1);
    m14e0->m1c4 = 1;
    m1510->m172 = 1;
}
}

namespace at_4a9dc0 {
struct C_4a9dc0;
struct C_4a9dc0_1;
struct C_4a9dc0_2;
struct C_4a9dc0_3;
struct C_4a9dc0_4;
struct C_4a9dc0 {
    void f_4a9dc0();
    char _0[0x1490];
    void* m1490;
    char _1498[0x38];
    C_4a9dc0_1* m14d0;
    char _14d8[0x18];
    C_4a9dc0_2* m14f0;
    char _14f8[0x8];
    C_4a9dc0_4* m1500;
    char _1508[0x78];
    void* m1580;
    Owner* m1588;
};
struct C_4a9dc0_1 {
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
struct C_4a9dc0_2 {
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
struct C_4a9dc0_3 {
    void* m0;
    Owner* m8;
};
struct C_4a9dc0_4 {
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
void C_4a9dc0::f_4a9dc0() {
    C_4a9dc0_1* x0_1;
    C_4a9dc0_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_4a9dc0_3 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1580;
    x8_2 = m1588;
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
    x0_2 = m14f0;
    m1490 = nullptr;
    x0_2->v21(0);
    m1500->v21(0);
}
}

namespace at_4aa0a0 {
struct C_4aa0a0;
struct C_4aa0a0_1;
struct C_4aa0a0_2;
struct C_4aa0a0_3;
struct C_4aa0a0_4;
struct C_4aa0a0_5;
struct C_4aa0a0_6;
struct C_4aa0a0 {
    void f_4aa0a0();
    char _0[0x1490];
    void* m1490;
    char _1498[0x18];
    unsigned long m14b0;
    char _14b8[0x38];
    C_4aa0a0_5* m14f0;
    char _14f8[0x8];
    C_4aa0a0_6* m1500;
    char _1508[0x28];
    C_4aa0a0_3* m1530;
};
struct C_4aa0a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_4aa0a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_4aa0a0_3 {
    char _0[0x58];
    C_4aa0a0_4* m58;
};
struct C_4aa0a0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_4aa0a0_5 {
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
struct C_4aa0a0_6 {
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
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_4aa0a0::f_4aa0a0() {
    C_4aa0a0_1 fr10;
    C_4aa0a0_2 fr0;
    m1490 = nullptr;
    m14f0->v21(0);
    m1500->v21(0);
    C_4aa0a0_3* x20_1 = m1530;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_4aa0a0_4* x0_3 = x20_1->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4ee0(&fr10, &fr0);
        C_4aa0a0_4* x0_4 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4410(&fr10, &fr0);
    }
    m14b0 = 0xe00003d924925ul;
}
}

namespace at_4aa160 {
struct C_4aa160 {
    void sub_04aabb0();
    void f_4aa160();
    char _0[0x14b4];
    short m14b4;
    short m14b6;
};
void C_4aa160::f_4aa160() {
    if ((int)m14b4 < (int)m14b6) {
        return;
    }
    sub_04aabb0();
}
}

namespace at_4aa2d0 {
struct C_4aa2d0;
struct C_4aa2d0_1;
struct C_4aa2d0 {
    unsigned f_4aa2d0();
    C_4aa2d0_1* m0;
    Owner* m8;
};
struct C_4aa2d0_1 {
    unsigned sub_04aa3b0();
    void sub_0fac040();
};
unsigned C_4aa2d0::f_4aa2d0() {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x0_4;
    C_4aa2d0_1* x20_2;
    unsigned x20_3;
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x0_2 = x0_1->lock();
    goto lock1y;
lock1z:;
    x0_2 = nullptr;
lock1y:;
    if (!x0_2) {
        goto lock1o;
    }
lock1g:;
    x20_2 = m0;
    goto n2;
lock1o:;
    x20_2 = nullptr;
n2:;
    if (!x20_2) {
        goto L4aa308;
    }
n3:;
    cw.on = true;
    x0_4 = x20_2->sub_04aa3b0();
    cw.on = false;
    if (x0_4 >> 0 & 1) {
        goto L4aa334;
    }
L4aa308:;
    x20_3 = 1;
L4aa30c:;
    if (!x0_2) {
        goto L4aa324;
    }
lock2r:;
    x0_2->__release_shared();
L4aa324:;
    return x20_3;
L4aa334:;
    cw.on = true;
    x20_2->sub_0fac040();
    cw.on = false;
    x20_3 = 0;
    goto L4aa30c;
    x20_3 = 1;
    goto L4aa324;
}
}

namespace at_4aafa0 {
struct C_4aafa0;
struct C_4aafa0_1;
struct C_4aafa0_2;
struct C_4aafa0_3;
struct C_4aafa0_4;
struct C_4aafa0_5;
struct C_4aafa0 {
    void f_4aafa0();
    C_4aafa0_1* m0;
};
struct C_4aafa0_1 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_4aafa0_4* v24(unsigned);
};
struct C_4aafa0_2 {
    unsigned long m0;
    void* m8;
};
struct C_4aafa0_3 {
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
    virtual Pair v23();
};
struct C_4aafa0_4 {
    C_4aafa0_5* m0;
};
struct C_4aafa0_5 {
    char _0[0x18];
    C_4aafa0_3* m18;
};
void C_4aafa0::f_4aafa0() {
    C_4aafa0_1* x0_8;
    C_4aafa0_2 fr0;
    C_4aafa0_1* x0_1 = m0;
    if (x0_1 && x0_1->v23() != 0) {
        unsigned x20_1 = 0;
        do {
            C_4aafa0_1* x0_3 = m0;
            C_4aafa0_3* x0_5 = x0_3->v24(x20_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
            unsigned long x0_6 = pairA(pr1);
            fr0.m0 = x0_6;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (unsigned)x0_6 & 685244447;
            C_4aafa0_1* x0_7 = m0;
            x0_7->v19(x20_1, &fr0);
            x0_8 = m0;
            x20_1 = x20_1 + 1;
        } while (x20_1 < x0_8->v23());
    }
}
}

namespace at_4ab060 {
struct C_4ab060;
struct C_4ab060_1;
struct C_4ab060_2;
struct C_4ab060_3;
struct C_4ab060_4;
struct C_4ab060_5;
struct C_4ab060_6;
struct C_4ab060 {
    void f_4ab060(C_4ab060_4* x1);
    C_4ab060_1* m0;
};
struct C_4ab060_1 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_4ab060_5* v24(unsigned);
};
struct C_4ab060_2 {
    unsigned long m0;
    void* m8;
};
struct C_4ab060_3 {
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
    virtual Pair v23();
};
struct C_4ab060_4 {
    unsigned m0;
};
struct C_4ab060_5 {
    C_4ab060_6* m0;
};
struct C_4ab060_6 {
    char _0[0x18];
    C_4ab060_3* m18;
};
void C_4ab060::f_4ab060(C_4ab060_4* x1) {
    C_4ab060_1* x0_8;
    C_4ab060_2 fr0;
    C_4ab060_1* x0_1 = m0;
    if (x0_1 && x0_1->v23((unsigned)(unsigned long)x1) != 0) {
        unsigned x21_1 = 0;
        do {
            C_4ab060_1* x0_3 = m0;
            C_4ab060_3* x0_5 = x0_3->v24(x21_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
            unsigned long x0_6 = pairA(pr1);
            fr0.m0 = x0_6;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (unsigned)x0_6 | x1->m0 << 5;
            C_4ab060_1* x0_7 = m0;
            x0_7->v19(x21_1, &fr0);
            x0_8 = m0;
            x21_1 = x21_1 + 1;
        } while (x21_1 < (*(unsigned (***)(void*))x0_8)[23]((void*)x0_8));
    }
}
}

namespace at_4ab1d0 {
struct C_4ab1d0_3;
struct C_4ab1d0;
struct C_4ab1d0_1;
struct C_4ab1d0_2;
struct C_4ab1d0_3 {
    void sub_04a6800(unsigned) noexcept;
};
struct C_4ab1d0 {
    void f_4ab1d0();
    char _0[0xff0];
    C_4ab1d0_3 mff0;
};
struct C_4ab1d0_1 {
    char _0[0x4b8];
    C_4ab1d0_2* m4b8;
    Owner* m4c0;
};
struct C_4ab1d0_2 {
    char _0[0x4ed];
    unsigned char m4ed;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_4ab1d0::f_4ab1d0() {
    C_4ab1d0_1* x20_1 = (C_4ab1d0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_4ab1d0_2* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1 && x21_2->m4ed != 11) {
        mff0.sub_04a6800(4);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_4ab490 {
struct Own;
struct C_4ab490;
struct C_4ab490_1;
struct C_4ab490 {
    void f_4ab490(C_4ab490_1* x1);
    void* m0;
};
struct C_4ab490_1 {
    char _0[0x10];
    void* m10;
    void* m18;
};
void sub_04ab5c0(unsigned long, void*, void*);
void C_4ab490::f_4ab490(C_4ab490_1* x1) {
    std::shared_ptr<Item<Own, 0>> x21_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x21_2 = (unsigned long)x21_2_s.get();
    if (isAlive<Own, 0>(x21_2_s)) {
        void* x1_1 = x1->m10;
        void* x2_1 = x1->m18;
        sub_04ab5c0(x21_2, x1_1, x2_1);
    }
}
}

namespace at_4ac350 {
struct Own;
struct C_4ac350;
struct C_4ac350_1;
struct C_4ac350 {
    void f_4ac350(unsigned p1, void* x2, void* x3);
    void* m0;
};
struct C_4ac350_1 {
    unsigned short m0;
    char _2[0x2];
};
void sub_04a6480(unsigned long, void*, void*, void*);
void C_4ac350::f_4ac350(unsigned p1, void* x2, void* x3) {
    unsigned short frc_; C_4ac350_1& frc = *(C_4ac350_1*)&frc_;
    frc.m0 = p1;
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        sub_04a6480(x22_2, &frc, x2, x3);
    }
}
}

namespace at_4ac5e0 {
struct C_4ac5e0;
struct C_4ac5e0_1;
struct C_4ac5e0_2;
struct C_4ac5e0 {
    unsigned f_4ac5e0(void* x1);
    C_4ac5e0_2* m0;
    Owner* m8;
};
struct C_4ac5e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_4ac5e0_2 {
    unsigned sub_04a61f0(void*);
    char _0[0x43];
    unsigned char m43;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_4ac5e0::f_4ac5e0(void* x1) {
    Owner* x0_1;
    C_4ac5e0_1* x0_2;
    unsigned x0_4;
    unsigned x20_2;
    C_4ac5e0_2* x21_2;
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
        goto L4ac69c;
    }
n1:;
    x0_2 = (C_4ac5e0_1*)x0_1->lock();
    if (!x0_2) {
        goto L4ac69c;
    }
n2:;
    x21_2 = m0;
    ((Owner*)x0_2)->__add_shared();
    x23_1 = x21_2 && (x21_2->m43 & 64) == 0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L4ac6a4;
    }
n3:;
    if (x23_1 == 0) {
        goto L4ac68c;
    }
L4ac650:;
    cw.on = true;
    x0_4 = x21_2->sub_04a61f0(x1);
    cw.on = false;
    x20_2 = x0_4;
L4ac660:;
    ((Owner*)x0_2)->__release_shared();
L4ac674:;
    return (unsigned long)(x20_2 & 1);
L4ac68c:;
    x20_2 = 0;
    goto L4ac660;
L4ac69c:;
    x20_2 = 0;
    goto L4ac674;
L4ac6a4:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L4ac650;
    }
n6:;
    x20_2 = 0;
    goto L4ac660;
}
}

}
// family 0x04a14a0 _ZN3per9at_4a14a08C_4a14a08f_4a14a0Ev
// family 0x04a5c30 _ZN3per9at_4a5c308C_4a5c308f_4a5c30Ev
// family 0x04a6480 _ZN3per9at_4a64808C_4a64808f_4a6480EPNS0_10C_4a6480_1EPvS4_
// family 0x04a84d0 _ZN3per9at_4a84d08C_4a84d08f_4a84d0Ev
// family 0x04a8610 _ZN3per9at_4a86108C_4a86108f_4a8610Ev
// family 0x04a8980 _ZN3per9at_4a89808f_4a8980EPNS0_10C_4a8980_3E
// family 0x04a9000 _ZN3per9at_4a90008C_4a90008f_4a9000Ev
// family 0x04a97c0 _ZN3per9at_4a97c08C_4a97c08f_4a97c0Ev
// family 0x04a9c10 _ZN3per9at_4a9c108C_4a9c108f_4a9c10Ev
// family 0x04a9d70 _ZN3per9at_4a9d708C_4a9d708f_4a9d70Ev
// family 0x04a9dc0 _ZN3per9at_4a9dc08C_4a9dc08f_4a9dc0Ev
// family 0x04aa0a0 _ZN3per9at_4aa0a08C_4aa0a08f_4aa0a0Ev
// family 0x04aa160 _ZN3per9at_4aa1608C_4aa1608f_4aa160Ev
// family 0x04aa2d0 _ZN3per9at_4aa2d08C_4aa2d08f_4aa2d0Ev
// family 0x04aafa0 _ZN3per9at_4aafa08C_4aafa08f_4aafa0Ev
// family 0x04ab060 _ZN3per9at_4ab0608C_4ab0608f_4ab060EPNS0_10C_4ab060_4E
// family 0x04ab1d0 _ZN3per9at_4ab1d08C_4ab1d08f_4ab1d0Ev
// family 0x04ab490 _ZN3per9at_4ab4908C_4ab4908f_4ab490EPNS0_10C_4ab490_1E
// family 0x04ac350 _ZN3per9at_4ac3508C_4ac3508f_4ac350EjPvS2_
// family 0x04ac5e0 _ZN3per9at_4ac5e08C_4ac5e08f_4ac5e0EPv
