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

namespace per {
namespace at_2a1200 {
struct C_2a1200;
struct C_2a1200_2;
struct C_2a1200_1;
struct C_2a1200 {
    void f_2a1200();
    char _0[0x8];
    C_2a1200_1* m8;
};
struct C_2a1200_2 {
    void sub_02a0840(unsigned);
};
struct C_2a1200_1 {
    char _0[0xff0];
    C_2a1200_2 mff0;
};
void C_2a1200::f_2a1200() {
    m8->mff0.sub_02a0840(4);
}
}

namespace at_2a3490 {
struct C_2a3490_1;
struct C_2a3490_2;
struct C_2a3490_3;
struct C_2a3490_4;
struct C_2a3490;
struct C_2a3490_1 {
    void sub_02a3510();
};
struct C_2a3490_2 {
    void sub_02a3510();
};
struct C_2a3490_3 {
    void sub_02a3510();
};
struct C_2a3490_4 {
    void sub_02a3510();
};
struct C_2a3490 {
    void f_2a3490(unsigned p1);
    char _0[0x28f0];
    C_2a3490_1 m28f0;
    char _28f1[0x3];
    C_2a3490_2 m28f4;
    char _28f5[0x3];
    C_2a3490_3 m28f8;
    char _28f9[0x3];
    C_2a3490_4 m28fc;
};
void C_2a3490::f_2a3490(unsigned p1) {
    unsigned t2;
    unsigned long x1 = p1;
    if ((int)x1 >= 1) {
        unsigned x19_1 = (unsigned)x1;
        do {
            m28f0.sub_02a3510();
            m28f4.sub_02a3510();
            m28f8.sub_02a3510();
            m28fc.sub_02a3510();
            t2 = x19_1;
            x19_1 = t2 - 1;
        } while (t2 != 1);
    }
}
}

namespace at_2a3510 {
struct C_2a3510 {
    void f_2a3510();
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};
void C_2a3510::f_2a3510() {
    unsigned x8_1 = m2;
    if (x8_1 != 0) {
        m2 = x8_1 - 1;
        return;
    }
    unsigned x8_3 = m0;
    if (x8_3 < m1) {
        m3 -= 1;
        unsigned x9_3 = m3;
        if ((x9_3 & 255) != 0) {
            return;
        }
        m0 = x8_3 + 1;
        m3 = 2;
        return;
    }
}
}

namespace at_2a44f0 {
struct C_2a44f0;
struct C_2a44f0_1;
struct C_2a44f0_2;
struct C_2a44f0 {
    void sub_02ada70(unsigned, void*);
    void f_2a44f0();
};
struct C_2a44f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2a44f0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_2a44f0_1* m20;
    char _28[0x8];
};
extern char data_1b730c0;
void C_2a44f0::f_2a44f0() {
    C_2a44f0_1* x0_1p;
    C_2a44f0_2 fr0;
    fr0.m0 = &data_1b730c0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_2a44f0_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_2a44f0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_02ada70(34, &fr0);
    c4.on = false;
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

namespace at_2a4df0 {
struct C_2a4df0;
struct C_2a4df0_1;
struct C_2a4df0 {
    void sub_02a35e0(unsigned, unsigned);
    void f_2a4df0();
    char _0[0x1470];
    unsigned long m1470;
    char _1478[0x160];
    C_2a4df0_1* m15d8;
    char _15e0[0x15dd];
    unsigned char m2bbd;
};
struct C_2a4df0_1 {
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
void C_2a4df0::f_2a4df0() {
    m1470 = 0xa00003dcccccdul;
    m15d8->v21(0);
    sub_02a35e0(4, 0);
    *(unsigned*)((char*)this + 11193) = 0;
    m2bbd = 4;
}
}

namespace at_2a4e60 {
struct C_2a4e60_1;
struct C_2a4e60;
struct C_2a4e60_1 {
    void sub_02a0840(unsigned);
};
struct C_2a4e60 {
    void sub_02a24e0(unsigned);
    void sub_02b4560();
    void f_2a4e60();
    char _0[0xff0];
    C_2a4e60_1 mff0;
    char _ff1[0x483];
    short m1474;
    short m1476;
};
void C_2a4e60::f_2a4e60() {
    sub_02a24e0(6);
    sub_02b4560();
    unsigned x8_1 = (unsigned)m1474;
    unsigned x9_1 = (unsigned)m1476;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1474 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_02a0840(2);
}
}

namespace at_2a6960 {
struct C_2a6960;
struct C_2a6960_1;
struct C_2a6960_2;
struct C_2a6960_3;
struct C_2a6960_4;
struct C_2a6960 {
    void sub_02b4230(unsigned);
    void f_2a6960();
    char _0[0x250];
    C_2a6960_4* m250;
    char _258[0x12a0];
    C_2a6960_1* m14f8;
    char _1500[0x1460];
    void* m2960;
    Owner* m2968;
};
struct C_2a6960_1 {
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
struct C_2a6960_2 {
    void* m0;
    Owner* m8;
};
struct C_2a6960_3 {
    char _0[0x15e0];
    unsigned char m15e0;
};
struct C_2a6960_4 {
    unsigned sub_0023490(unsigned);
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_2a6960::f_2a6960() {
    C_2a6960_1* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    if (!(m250->sub_0023490(1) >> 0 & 1) && ((C_2a6960_3*)soleThere<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 == 0) {
        sub_02b4230(0);
        return;
    }
    x0_3 = m14f8;
    C_2a6960_2 fr0;
    fr0.m0 = m2960;
    x8_2 = m2968;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_4e = fr0.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3->v17(&fr0, 0.0f, 0.0f);
    c11.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_02b4230(1);
}
}

namespace at_2a6e30 {
struct C_2a6e30_1;
struct C_2a6e30;
struct C_2a6e30_2;
struct C_2a6e30_1 {
    void sub_02a0840(unsigned);
};
struct C_2a6e30 {
    void f_2a6e30();
    char _0[0xff0];
    C_2a6e30_1 mff0;
    char _ff1[0x507];
    C_2a6e30_2* m14f8;
};
struct C_2a6e30_2 {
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
void C_2a6e30::f_2a6e30() {
    if (m14f8->v23(0) >> 0 & 1) {
        mff0.sub_02a0840(0);
        return;
    }
}
}

namespace at_2a8b90 {
struct C_2a8b90_0;
struct C_2a8b90_1;
struct C_2a8b90_2;
struct C_2a8b90_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_2a8b90_1* m20;
    char _28[0x8];
};
struct C_2a8b90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2a8b90_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b72e88;
void f_2a8b90(void* x0, C_2a8b90_2* x1) {
    C_2a8b90_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1b72e88;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_2a8b90_1*)&fr0;
    fr0.sub_0120150(x0);
    C_2a8b90_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_2a9a50 {
struct C_2a9a50;
struct C_2a9a50_1;
struct C_2a9a50_2;
struct C_2a9a50 {
    void sub_02aa410(void*);
    void f_2a9a50();
};
struct C_2a9a50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2a9a50_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_2a9a50_1* m20;
    char _28[0x8];
};
extern char data_1b72988;
void C_2a9a50::f_2a9a50() {
    C_2a9a50_1* x0_1p;
    C_2a9a50_2 fr0;
    fr0.m0 = &data_1b72988;
    fr0.m8 = nullptr;
    fr0.m20 = (C_2a9a50_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_2a9a50_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_02aa410(&fr0);
    c4.on = false;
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

namespace at_2aa180 {
struct C_2aa180;
struct C_2aa180_1;
struct C_2aa180_2;
struct C_2aa180 {
    void sub_02aa280(unsigned long);
    void f_2aa180(void* x1, C_2aa180_2* x2);
};
struct C_2aa180_1 {
    void* m0;
    Owner* m8;
};
struct C_2aa180_2 {
    void* m0;
    Owner* m8;
};
void sub_00effe0(unsigned, void*, void*);
void C_2aa180::f_2aa180(void* x1, C_2aa180_2* x2) {
    unsigned long x0_2;
    Owner* x19_1;
    HIDDEN bool x22_2;
    C_2aa180_1 fr0;
    x0_2 = (unsigned long)::operator new(128);
    x19_1 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_1;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    x22_2 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
        if (x22_2 != 0) {
            ::operator delete((void*)x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_00effe0((unsigned)x0_2, x1, &fr0);
    x22_2 = 0;
    sub_02aa280(x0_2);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_2aa410 {
struct C_2aa410_6;
struct C_2aa410;
struct C_2aa410_1;
struct C_2aa410_2;
struct C_2aa410_3;
struct C_2aa410_4;
struct C_2aa410_5;
struct C_2aa410_6 {
};
struct C_2aa410 {
    unsigned sub_02966f0();
    unsigned sub_02967f0();
    void f_2aa410(C_2aa410_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_2aa410_6 m130;
};
struct C_2aa410_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_2aa410_4* m20;
    char _28[0x8];
};
struct C_2aa410_2 {
    char _0[0x20];
    C_2aa410_3* m20;
};
struct C_2aa410_3 {
    virtual void v0();
    virtual void v1();
    virtual C_2aa410_4* v2();
    virtual void v3(void*);
};
struct C_2aa410_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2aa410_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1caec00;
void C_2aa410::f_2aa410(C_2aa410_5* x1) {
    C_2aa410_1 fr0;
    if (sub_02966f0() >> 0 & 1 && sub_02967f0() >> 0 & 1) {
        m120 = 34;
        void* x19_2 = &m130;
        C_2aa410_2* x8_3 = (C_2aa410_2*)(!x1->m20 ? (char*)&data_1caec00 : (char*)x1);
        C_2aa410_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_2aa410_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_2aa410_4* x0_6p = fr0.m20;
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

namespace at_2aaa90 {
struct C_2aaa90;
struct C_2aaa90_1;
struct C_2aaa90_2;
struct C_2aaa90 {
    void f_2aaa90(unsigned p1, bool p2);
    unsigned long m0;
    Owner* m8;
};
struct C_2aaa90_1 {
    void sub_02942a0();
};
struct C_2aaa90_2 {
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
LOCAL void C_2aaa90::f_2aaa90(unsigned p1, bool p2) {
    C_2aaa90_1* x19_1;
    unsigned long x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_2aaa90_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = 0;
    } else {
        x8_1 = m0;
    }
    if (x8_1 != 0) {
        C_2aaa90_2* x0_3 = *(C_2aaa90_2**)((char*)((char*)x8_1 + ((long)(int)p1 << 4)) + 5288);
        bool x8_3 = isActive((const void*)x0_3);
        x0_3->m40 = (!p2 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_3 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    x19_1->sub_02942a0();
}
}

namespace at_2af9e0 {
struct C_2af9e0_2;
struct C_2af9e0;
struct C_2af9e0_1;
struct C_2af9e0_2 {
    void sub_02af9f0(void*, unsigned);
};
struct C_2af9e0 {
    void f_2af9e0(void* x1, C_2af9e0_1* x2);
    char _0[0x8];
    C_2af9e0_2 m8;
};
struct C_2af9e0_1 {
    unsigned m0;
};
void C_2af9e0::f_2af9e0(void* x1, C_2af9e0_1* x2) {
    m8.sub_02af9f0(x1, x2->m0);
}
}

namespace at_2afc80 {
struct C_2afc80_0;
struct C_2afc80_1;
struct C_2afc80_2;
struct C_2afc80_0 {
    void sub_02afcb0(void*, void*, unsigned, unsigned);
    C_2afc80_0() {}
    C_2afc80_0(const C_2afc80_0&);
};
struct C_2afc80_1 {
    unsigned char m0;
};
struct C_2afc80_2 {
    unsigned m0;
};
C_2afc80_0 f_2afc80(void* x0, void* x1, C_2afc80_1* x2, C_2afc80_2* x3) {
    C_2afc80_0 result;
    auto v_2_ = x3->m0;
    result.sub_02afcb0(((char*)x0 + 8), x1, x2->m0 != 0, v_2_);
    return result;
}
}

namespace at_2afcb0 {
struct C_2afcb0_0;
struct C_2afcb0_1;
struct C_2afcb0_0 {
    void* m0;
    void* m8;
};
struct C_2afcb0_1 {
    void* m0;
    Owner* m8;
};
void sub_02942a0(void*) noexcept;
void sub_02afdb0(void*, void*, void*, unsigned, unsigned);
LOCAL void f_2afcb0(C_2afcb0_0* x0, C_2afcb0_1* x1, void* x2, unsigned p3, unsigned p4) {
    Owner* x0_1;
    Owner* x19_1;
    void* x24_2;
    x0_1 = x1->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x24_2 = nullptr;
    } else {
        x24_2 = x1->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_02942a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!isAlive(Copy((const void*)x24_2, (Owner*)x19_1))) {
        x0->m0 = nullptr;
        x0->m8 = nullptr;
    } else {
        cw.on = true;
        sub_02afdb0(x0, x24_2, x2, p3 & 1, p4);
        cw.on = false;
    }
    sub_02942a0(x19_1);
}
}

}
// family 0x02a1200 _ZN3per9at_2a12008C_2a12008f_2a1200Ev
// family 0x02a3490 _ZN3per9at_2a34908C_2a34908f_2a3490Ej
// family 0x02a3510 _ZN3per9at_2a35108C_2a35108f_2a3510Ev
// family 0x02a44f0 _ZN3per9at_2a44f08C_2a44f08f_2a44f0Ev
// family 0x02a4df0 _ZN3per9at_2a4df08C_2a4df08f_2a4df0Ev
// family 0x02a4e60 _ZN3per9at_2a4e608C_2a4e608f_2a4e60Ev
// family 0x02a6960 _ZN3per9at_2a69608C_2a69608f_2a6960Ev
// family 0x02a6e30 _ZN3per9at_2a6e308C_2a6e308f_2a6e30Ev
// family 0x02a8b90 _ZN3per9at_2a8b908f_2a8b90EPvPNS0_10C_2a8b90_2E
// family 0x02a9a50 _ZN3per9at_2a9a508C_2a9a508f_2a9a50Ev
// family 0x02aa180 _ZN3per9at_2aa1808C_2aa1808f_2aa180EPvPNS0_10C_2aa180_2E
// family 0x02aa410 _ZN3per9at_2aa4108C_2aa4108f_2aa410EPNS0_10C_2aa410_5E
// family 0x02aaa90 _ZN3per9at_2aaa908C_2aaa908f_2aaa90Ejb
// family 0x02af9e0 _ZN3per9at_2af9e08C_2af9e08f_2af9e0EPvPNS0_10C_2af9e0_1E
// family 0x02afc80 _ZN3per9at_2afc808f_2afc80EPvS1_PNS0_10C_2afc80_1EPNS0_10C_2afc80_2E
// family 0x02afcb0 _ZN3per9at_2afcb08f_2afcb0EPNS0_10C_2afcb0_0EPNS0_10C_2afcb0_1EPvjj
