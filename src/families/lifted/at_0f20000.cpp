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
namespace at_f203f0 {
struct C_f203f0_1;
struct C_f203f0_2;
struct C_f203f0_3;
struct C_f203f0_4;
struct C_f203f0_11;
struct C_f203f0;
struct C_f203f0_5;
struct C_f203f0_6;
struct C_f203f0_7;
struct C_f203f0_8;
struct C_f203f0_9;
struct C_f203f0_10;
struct C_f203f0_12;
struct C_f203f0_13;
struct C_f203f0_14;
struct C_f203f0_1 {
    void sub_0f20a50();
};
struct C_f203f0_2 {
    void sub_0f5f990();
};
struct C_f203f0_3 {
    void sub_0f569c0();
};
struct C_f203f0_4 {
    void sub_0f20aa0();
};
struct C_f203f0_11 {
    void sub_0f73fb0();
};
struct C_f203f0 {
    void sub_0f20b10();
    void f_f203f0();
    char _0[0x1e0];
    C_f203f0_1 m1e0;
    char _1e1[0x21f];
    C_f203f0_2 m400;
    char _401[0xe37];
    C_f203f0_3 m1238;
    char _1239[0xf17];
    C_f203f0_4 m2150;
    char _2151[0x27f];
    C_f203f0_5* m23d0;
    char _23d8[0x120];
    C_f203f0_6* m24f8;
    char _2500[0x120];
    C_f203f0_7* m2620;
    char _2628[0x120];
    C_f203f0_8* m2748;
    char _2750[0x120];
    C_f203f0_9* m2870;
    char _2878[0x120];
    C_f203f0_10* m2998;
    char _29a0[0x5e0];
    C_f203f0_11 m2f80;
    char _2f81[0xb2f];
    C_f203f0_12* m3ab0;
    char _3ab8[0x168];
    C_f203f0_13* m3c20;
    char _3c28[0x168];
    C_f203f0_14* m3d90;
    char _3d98[0x1760];
    unsigned char m54f8;
};
struct C_f203f0_5 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_6 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_7 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_8 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_9 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_10 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_12 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_13 {
    char _0[0x28];
    void* m28;
};
struct C_f203f0_14 {
    char _0[0x28];
    void* m28;
};
void C_f203f0::f_f203f0() {
    m1e0.sub_0f20a50();
    m400.sub_0f5f990();
    m1238.sub_0f569c0();
    m2150.sub_0f20aa0();
    void* x8_5 = m23d0->m28;
    ((void (*)(unsigned long))x8_5)((unsigned long)&m23d0);
    void* x8_8 = m24f8->m28;
    ((void (*)(unsigned long))x8_8)((unsigned long)&m24f8);
    void* x8_11 = m2620->m28;
    ((void (*)(unsigned long))x8_11)((unsigned long)&m2620);
    void* x8_14 = m2748->m28;
    ((void (*)(unsigned long))x8_14)((unsigned long)&m2748);
    void* x8_17 = m2870->m28;
    ((void (*)(unsigned long))x8_17)((unsigned long)&m2870);
    void* x8_20 = m2998->m28;
    ((void (*)(unsigned long))x8_20)((unsigned long)&m2998);
    m2f80.sub_0f73fb0();
    void* x8_24 = m3ab0->m28;
    ((void (*)(unsigned long))x8_24)((unsigned long)&m3ab0);
    void* x8_27 = m3c20->m28;
    ((void (*)(unsigned long))x8_27)((unsigned long)&m3c20);
    void* x8_30 = m3d90->m28;
    ((void (*)(unsigned long))x8_30)((unsigned long)&m3d90);
    if (m54f8 != 0) {
        return;
    }
    sub_0f20b10();
}
}

namespace at_f20510 {
struct C_f20510_4;
struct C_f20510_5;
struct C_f20510_6;
struct C_f20510_7;
struct C_f20510;
struct C_f20510_1;
struct C_f20510_2;
struct C_f20510_3;
struct C_f20510_4 {
};
struct C_f20510_5 {
};
struct C_f20510_6 {
};
struct C_f20510_7 {
};
struct C_f20510 {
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
    virtual unsigned v12();
    void sub_0f20860(void*);
    void f_f20510();
    char _8[0x3a18];
    C_f20510_4 m3a20;
    char _3a21[0x17];
    C_f20510_5 m3a38;
    char _3a39[0x17];
    C_f20510_6 m3a50;
    char _3a51[0x17];
    C_f20510_7 m3a68;
};
struct C_f20510_1 {
    void* m0;
    unsigned long m8;
};
struct C_f20510_2 {
    void sub_0ecc6e0();
    void sub_0edb530(void*, unsigned);
};
struct C_f20510_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16cbb45;
extern char data_16d45a4;
extern char data_16d5ffa;
extern char data_16e88f0;
extern char data_16ec39b;
extern char data_1b50000;
extern C_f20510_2 data_1c971c0;
extern C_f20510_3 data_1cab1d8;
void C_f20510::f_f20510() {
    C_f20510_1 fr0;
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c32_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c32_)> c32{c32_, true};
        data_1c971c0.sub_0ecc6e0();
        c32.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.m0 = &data_16d45a4;
    fr0.m8 = 17;
    data_1c971c0.sub_0edb530(&fr0, v12());
    sub_0f20860(&m3a20);
    sub_0f20860(&m3a38);
    sub_0f20860(&m3a50);
    sub_0f20860(&m3a68);
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c33_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c33_)> c33{c33_, true};
        data_1c971c0.sub_0ecc6e0();
        c33.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.m0 = &data_16e88f0;
    fr0.m8 = 27;
    data_1c971c0.sub_0edb530(&fr0, v12());
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c34_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c34_)> c34{c34_, true};
        data_1c971c0.sub_0ecc6e0();
        c34.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.m0 = &data_16d5ffa;
    fr0.m8 = 28;
    data_1c971c0.sub_0edb530(&fr0, v12());
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c35_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c35_)> c35{c35_, true};
        data_1c971c0.sub_0ecc6e0();
        c35.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.m0 = &data_16ec39b;
    fr0.m8 = 27;
    data_1c971c0.sub_0edb530(&fr0, v12());
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c36_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c36_)> c36{c36_, true};
        data_1c971c0.sub_0ecc6e0();
        c36.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.m0 = &data_16cbb45;
    fr0.m8 = 32;
    data_1c971c0.sub_0edb530(&fr0, v12());
}
}

namespace at_f20d90 {
struct C_f20d90;
struct C_f20d90_1;
struct C_f20d90_2;
struct C_f20d90_3;
struct C_f20d90_4;
struct C_f20d90_5;
struct C_f20d90_6;
struct C_f20d90 {
    void f_f20d90(C_f20d90_4* x1);
    char _0[0x8];
    C_f20d90_1* m8;
};
struct C_f20d90_1 {
    char _0[0x54f8];
    unsigned char m54f8;
};
struct C_f20d90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f20d90_5* v9(void*);
    char _8[0x128];
    C_f20d90_3* m130;
};
struct C_f20d90_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f20d90_4 {
    C_f20d90_2* m0;
};
struct C_f20d90_5 {
    char _0[0x18];
    C_f20d90_6* m18;
};
struct C_f20d90_6 {
    char _0[0x59];
    unsigned char m59;
};
void C_f20d90::f_f20d90(C_f20d90_4* x1) {
    C_f20d90_1* x20_1 = m8;
    C_f20d90_2* x0_1 = x1->m0;
    if (x0_1->v9(x1)->m18->m59 != 0) {
        unsigned long x8_6 = x20_1->m54f8;
        C_f20d90_3* x9_2 = x1->m0->m130;
        x9_2->m58 = x9_2->m58 & 254 | (unsigned)x8_6;
    }
}
}

namespace at_f21cf0 {
struct C_f21cf0 {
    void sub_0f265b0();
    void sub_0f26870();
    void sub_0f26be0();
    void f_f21cf0();
};
void C_f21cf0::f_f21cf0() {
    sub_0f265b0();
    sub_0f26870();
    sub_0f26be0();
}
}

namespace at_f21da0 {
struct C_f21da0;
struct C_f21da0_1;
struct C_f21da0 {
    void sub_0f25610();
    void f_f21da0();
};
struct C_f21da0_1 {
    char _0[0x15e3];
    unsigned char m15e3;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_f21da0::f_f21da0() {
    if (((C_f21da0_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e3 == 1) {
        sub_0f25610();
        return;
    }
}
}

namespace at_f22b80 {
struct C_f22b80_4;
struct C_f22b80_5;
struct C_f22b80_6;
struct C_f22b80;
struct C_f22b80_1;
struct C_f22b80_2;
struct C_f22b80_3;
struct C_f22b80_7;
struct C_f22b80_8;
struct C_f22b80_9;
struct C_f22b80_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f22b80_7* v9();
};
struct C_f22b80_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f22b80_8* v9();
};
struct C_f22b80_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f22b80_9* v9();
};
struct C_f22b80 {
    void f_f22b80();
    char _0[0x3ab0];
    C_f22b80_4 m3ab0;
    char _3ab8[0x168];
    C_f22b80_5 m3c20;
    char _3c28[0x168];
    C_f22b80_6 m3d90;
};
struct C_f22b80_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f22b80_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f22b80_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f22b80_7 {
    char _0[0x18];
    C_f22b80_1* m18;
};
struct C_f22b80_8 {
    char _0[0x18];
    C_f22b80_2* m18;
};
struct C_f22b80_9 {
    char _0[0x18];
    C_f22b80_3* m18;
};
void C_f22b80::f_f22b80() {
    C_f22b80_1* x8_4 = itself(m3ab0).v9()->m18;
    x8_4->m58 = x8_4->m58 & 254;
    C_f22b80_2* x8_8 = itself(m3c20).v9()->m18;
    x8_8->m58 = x8_8->m58 & 254;
    C_f22b80_3* x8_12 = itself(m3d90).v9()->m18;
    x8_12->m58 = x8_12->m58 & 254;
}
}

namespace at_f23750 {
struct C_f23750_0;
struct C_f23750_1;
struct C_f23750_2;
struct C_f23750_3;
struct C_f23750_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f23750_2* v9(void*);
};
struct C_f23750_1 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f23750_2 {
    char _0[0x18];
    C_f23750_1* m18;
};
struct C_f23750_3 {
    C_f23750_0* m0;
};
void f_f23750(void* x0, C_f23750_3* x1) {
    C_f23750_0* x19_1 = x1->m0;
    C_f23750_1* x8_3 = x19_1->v9(x1)->m18;
    x8_3->m58 = x8_3->m58 | 2;
    (*(C_f23750_2* (***)(void*))x19_1)[9]((void*)x19_1)->m18->m59 = 0;
}
}

namespace at_f24860 {
struct C_f24860_0;
struct C_f24860_1;
struct C_f24860_0 {
    C_f24860_1* m0;
};
struct C_f24860_1 {
    void sub_0f75cb0();
};
void f_f24860(void* x0, C_f24860_0* x1) {
    x1->m0->sub_0f75cb0();
}
}

namespace at_f25010 {
struct C_f25010_2;
struct C_f25010;
struct C_f25010_1;
struct C_f25010_2 {
    void sub_0f60690(void*, void*, void*, unsigned, void*);
};
struct C_f25010 {
    void f_f25010(void* x1, void* x2, void* x3, C_f25010_1* x4, void* x5);
    char _0[0x400];
    C_f25010_2 m400;
};
struct C_f25010_1 {
    unsigned m0;
    unsigned m4;
};
void C_f25010::f_f25010(void* x1, void* x2, void* x3, C_f25010_1* x4, void* x5) {
        if (x4->m0 == 0) {
        m400.sub_0f60690(x1, x2, x3, x4->m0, x5);
    } else if (x4->m4 == 0) {
        m400.sub_0f60690(x1, x2, x3, x4->m0, x5);
    } else {
        m400.sub_0f60690(x1, x2, x3, x4->m4, x5);
    }
}
}

namespace at_f25ef0 {
struct C_f25ef0;
struct C_f25ef0_2;
struct C_f25ef0_1;
struct C_f25ef0 {
    void f_f25ef0(unsigned long x1, void* x2, unsigned p3, void* x4);
    void* m0;
    C_f25ef0_1* m8;
};
struct C_f25ef0_2 {
    void sub_0f26220(unsigned, void*, unsigned, void*);
};
struct C_f25ef0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_f25ef0_2 m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
C_f25ef0_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1c2bad0;
void C_f25ef0::f_f25ef0(unsigned long x1, void* x2, unsigned p3, void* x4) {
    C_f25ef0_1* x0_2;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f25ef0_1*)::operator new(5664);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c2bad0;
    cw.on = true;
    x0_2->m18.sub_0f26220((unsigned)x1, x2, p3, x4);
    cw.on = false;
    m0 = &x0_2->m18;
    m8 = x0_2;
}
}

namespace at_f26220 {
struct C_f26220_3;
struct C_f26220;
struct C_f26220_1;
struct C_f26220_2;
struct C_f26220_3 {
    void sub_0cd65c0();
};
struct C_f26220 {
    void f_f26220(unsigned p1, C_f26220_1* x2, unsigned p3, C_f26220_2* x4);
    unsigned m0;
    char _4[0x4];
    void* m8;
    Owner* m10;
    void* m18;
    C_f26220_3 m20;
    char _21[0x15d7];
    unsigned char m15f8;
    char _15f9[0x7];
    void* m1600;
};
struct C_f26220_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f26220_2 {
    void* m0;
};
void C_f26220::f_f26220(unsigned p1, C_f26220_1* x2, unsigned p3, C_f26220_2* x4) {
    Owner* x8_2;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m10;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = p1;
    m8 = x2->m0;
    x8_2 = x2->m8;
    m10 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    m18 = x2->m10;
    cw.on = true;
    m20.sub_0cd65c0();
    cw.on = false;
    m15f8 = p3;
    m1600 = x4->m0;
}
}

namespace at_f26370 {
struct C_f26370_0;
struct C_f26370_4;
struct C_f26370_3;
struct C_f26370_2;
struct C_f26370_1;
struct C_f26370_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_f26370_4 {
};
struct C_f26370_3 {
};
struct C_f26370_2 {
};
struct C_f26370_1 {
    char _0[0x10];
    Owner* m10;
    char _18[0x108];
    C_f26370_2 m120;
    char _121[0x5ff];
    C_f26370_0 m720;
    char _738[0x50];
    void* m788;
    void* m790;
    char _798[0x8];
    C_f26370_3 m7a0;
    char _7a1[0x17];
    C_f26370_4 m7b8;
    char _7b9[0xdf7];
    Owner* m15b0;
};
void sub_0cd6a00(void*);
void sub_0cd6ad0(void*);
void f_f26370(C_f26370_1* x0) {
    Owner* x20_1 = x0->m15b0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0cd6a00(&x0->m7b8);
    sub_0cd6ad0(&x0->m7a0);
    void* x0_3 = x0->m788;
    if (x0_3) {
        x0->m790 = x0_3;
        ::operator delete(x0_3);
    }
    void* x21_1 = (void*)&x0->m120;
    C_f26370_0* x22_1 = &x0->m720;
    do {
        Owner* x20_2 = x22_1[-1].m8;
        x22_1 = x22_1 - 1;
        if (x20_2) {
            x20_2->__release_shared();
        }
    } while ((void*)x22_1 != x21_1);
    Owner* x19_2 = x0->m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f28ca0 {
struct C_f28ca0_1;
struct C_f28ca0;
struct C_f28ca0_1 {
    void sub_0f20df0(unsigned);
};
struct C_f28ca0 {
    void f_f28ca0(unsigned p1);
    char _0[0x1e0];
    C_f28ca0_1 m1e0;
    char _1e1[0x3d37];
    unsigned char m3f18;
};
void C_f28ca0::f_f28ca0(unsigned p1) {
    if (p1 == 0) {
        m3f18 = 2;
        m1e0.sub_0f20df0(7);
    } else if (p1 == 1 || p1 == 4) {
        m1e0.sub_0f20df0(2);
    }
}
}

namespace at_f2ac00 {
struct C_f2ac00_1;
struct C_f2ac00;
struct C_f2ac00_1 {
    void sub_0cd7ad0(void*);
};
struct C_f2ac00 {
    void sub_0f2ac50(void*, void*);
    void f_f2ac00(void* x1);
    char _0[0x3f20];
    C_f2ac00_1 m3f20;
};
void C_f2ac00::f_f2ac00(void* x1) {
    m3f20.sub_0cd7ad0(x1);
    sub_0f2ac50(&m3f20, x1);
}
}

namespace at_f2d400 {
struct C_f2d400_2;
struct C_f2d400;
struct C_f2d400_1;
struct C_f2d400_3;
struct C_f2d400_2 {
    void sub_0f2d4b0();
};
struct C_f2d400 {
    void f_f2d400();
    char _0[0x1e0];
    C_f2d400_2 m1e0;
    char _1e1[0x20f];
    C_f2d400_1* m3f0;
    char _3f8[0x28];
    C_f2d400_3* m420;
};
struct C_f2d400_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f2d400_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f2d400::f_f2d400() {
    m1e0.sub_0f2d4b0();
    C_f2d400_1* x0_2 = m3f0;
    if (x0_2->m24 == 0) {
        return;
    }
    float s8_1 = x0_2->m20;
    float s0_1 = (float)(x0_2->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        m3f0->v4(0, s0_1);
        m420->v4(1);
        m420->v24(1.0f);
        return;
    }
}
}

namespace at_f2d740 {
struct C_f2d740;
struct C_f2d740_1;
struct C_f2d740_2;
struct C_f2d740_3;
struct C_f2d740_4;
struct C_f2d740_5;
struct C_f2d740 {
    void f_f2d740();
    char _0[0x88];
    C_f2d740_1* m88;
    char _90[0x10];
    C_f2d740_2* ma0;
    char _a8[0x10];
    C_f2d740_3* mb8;
    char _c0[0x10];
    C_f2d740_4* md0;
    char _d8[0x10];
    C_f2d740_5* me8;
    char _f0[0x470];
    unsigned char m560;
};
struct C_f2d740_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f2d740_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2d740_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
struct C_f2d740_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f2d740_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f2d740::f_f2d740() {
    m88->v4(1);
    ma0->v4(0);
    mb8->v4(0);
    m88->v24(1.0f);
    if (m560 != 0) {
        md0->v4(1);
        md0->v24(1.0f);
        me8->v4(0);
        return;
    }
}
}

namespace at_f2d800 {
struct C_f2d800_2;
struct C_f2d800;
struct C_f2d800_1;
struct C_f2d800_2 {
    void sub_0f2d500(unsigned);
};
struct C_f2d800 {
    void f_f2d800();
    char _0[0x88];
    C_f2d800_1* m88;
    char _90[0x150];
    C_f2d800_2 m1e0;
};
struct C_f2d800_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f2d800::f_f2d800() {
    C_f2d800_1* x0_1 = m88;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m1e0.sub_0f2d500(1);
        return;
    }
}
}

namespace at_f2d860 {
struct C_f2d860;
struct C_f2d860_1;
struct C_f2d860_2;
struct C_f2d860_3;
struct C_f2d860_4;
struct C_f2d860_5;
struct C_f2d860_6;
struct C_f2d860 {
    void f_f2d860();
    char _0[0x88];
    C_f2d860_1* m88;
    char _90[0x10];
    C_f2d860_2* ma0;
    char _a8[0x348];
    C_f2d860_3* m3f0;
    char _3f8[0x10];
    C_f2d860_4* m408;
    char _410[0x10];
    C_f2d860_5* m420;
    char _428[0x10];
    C_f2d860_6* m438;
    unsigned char m440;
};
struct C_f2d860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2d860_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f2d860_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f2d860_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2d860_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2d860_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f2d860::f_f2d860() {
    m88->v4(0);
    ma0->v4(1);
    ma0->v24(1.0f);
    m3f0->v4(1);
    m408->v4(0);
    m420->v4(0);
    m438->v4(0);
    m3f0->v24(1.0f);
    m440 = 1;
}
}

namespace at_f2db60 {
struct C_f2db60;
struct C_f2db60_1;
struct C_f2db60_2;
struct C_f2db60_3;
struct C_f2db60_4;
struct C_f2db60_5;
struct C_f2db60_6;
struct C_f2db60_7;
struct C_f2db60_8;
struct C_f2db60_9;
struct C_f2db60_10;
struct C_f2db60 {
    void f_f2db60();
    char _0[0x88];
    C_f2db60_4* m88;
    char _90[0x10];
    C_f2db60_5* ma0;
    char _a8[0x10];
    C_f2db60_6* mb8;
    char _c0[0x330];
    C_f2db60_7* m3f0;
    char _3f8[0x10];
    C_f2db60_8* m408;
    char _410[0x10];
    C_f2db60_9* m420;
    char _428[0x10];
    C_f2db60_10* m438;
    unsigned char m440;
};
struct C_f2db60_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_f2db60_2 {
    void sub_009d3b0();
};
struct C_f2db60_3 {
    unsigned char m0;
};
struct C_f2db60_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2db60_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2db60_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual float v24(float);
};
struct C_f2db60_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2db60_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual float v24(float);
};
struct C_f2db60_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2db60_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c10be;
extern char data_1b50000;
extern C_f2db60_2 data_1ca1d70;
extern C_f2db60_3 data_1cab240;
void C_f2db60::f_f2db60() {
    C_f2db60_1 fr0;
    m88->v4(0);
    ma0->v4(0);
    mb8->v4(1);
    mb8->v24(1.0f);
    if (m440 != 0) {
        m3f0->v4(0);
        m408->v4(1);
        m420->v4(0);
        m438->v4(0);
        m408->v24(1.0f);
        m440 = 0;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1ca1d70.sub_009d3b0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16c10be;
    fr0.m8 = 17;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_f2dce0 {
struct C_f2dce0_2;
struct C_f2dce0;
struct C_f2dce0_1;
struct C_f2dce0_2 {
    void sub_0f2d500(unsigned);
};
struct C_f2dce0 {
    void f_f2dce0();
    char _0[0xb8];
    C_f2dce0_1* mb8;
    char _c0[0x120];
    C_f2dce0_2 m1e0;
};
struct C_f2dce0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f2dce0::f_f2dce0() {
    C_f2dce0_1* x0_1 = mb8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m1e0.sub_0f2d500(3);
        return;
    }
}
}

namespace at_f2deb0 {
struct C_f2deb0_1;
struct C_f2deb0;
struct C_f2deb0_1 {
    void sub_0f2d500(unsigned);
};
struct C_f2deb0 {
    void f_f2deb0();
    char _0[0x1e0];
    C_f2deb0_1 m1e0;
};
unsigned sub_0f8c520();
void C_f2deb0::f_f2deb0() {
    if (sub_0f8c520() >> 0 & 1) {
        return;
    }
    m1e0.sub_0f2d500(4);
}
}

namespace at_f2def0 {
struct C_f2def0_0 {
    char _0[0x510];
    unsigned char m510;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_f2def0() {
    ((C_f2def0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m510 = 0;
}
}

namespace at_f2e2e0 {
struct C_f2e2e0 {
    void sub_0f82bd0();
    void f_f2e2e0();
    void* m0;
    char _8[0xd68];
    void* md70;
    unsigned md78;
    unsigned short md7c;
    unsigned char md7e;
    char _d7f[0x21];
    void* mda0;
    char _da8[0x8];
    void* mdb0;
    char _db8[0xc0];
    void* me78;
    unsigned char me80;
    char _e81[0x7];
    void* me88;
    void* me90;
    void* me98;
    void* mea0;
};
extern char data_1b52ed0;
extern char data_1c2c068;
extern char data_1c2c130;
void C_f2e2e0::f_f2e2e0() {
    sub_0f82bd0();
    m0 = &data_1c2c068;
    md7c = 65280;
    md78 = 0;
    md7e = 255;
    mda0 = nullptr;
    mdb0 = nullptr;
    md70 = &data_1c2c130;
    me78 = &data_1b52ed0;
    me80 = 0;
    mea0 = nullptr;
    me98 = nullptr;
    me90 = nullptr;
    me88 = nullptr;
}
}

namespace at_f2e870 {
struct C_f2e870_1;
struct C_f2e870;
struct C_f2e870_1 {
    void sub_0f2e8c0(unsigned);
};
struct C_f2e870 {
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
    void f_f2e870();
    char _8[0xd68];
    C_f2e870_1 md70;
};
void C_f2e870::f_f2e870() {
    md70.sub_0f2e8c0(1);
    v13();
}
}

namespace at_f2eb60 {
struct C_f2eb60_0;
struct C_f2eb60_1;
struct C_f2eb60_2;
struct C_f2eb60_3;
struct C_f2eb60_4;
struct C_f2eb60_5;
struct C_f2eb60_0 {
    void sub_0e5deb0() noexcept;
    void sub_0f2f070(unsigned long);
    char _0[0xa0];
    C_f2eb60_2* ma0;
    char _a8[0x10];
    C_f2eb60_3* mb8;
    char _c0[0x10];
    C_f2eb60_4* md0;
    char _d8[0x10];
    C_f2eb60_5* me8;
    char _f0[0x78];
};
struct C_f2eb60_1 {
    char _0[0x6e1];
    unsigned char m6e1;
};
struct C_f2eb60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2eb60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f2eb60_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f2eb60_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void f_f2eb60(C_f2eb60_1* x0) {
    C_f2eb60_0 fr8;
    fr8.sub_0f2f070((unsigned long)x0->m6e1 * 360 + (unsigned long)x0 + 680);
    {
    auto c3_ = [&]() INLINE {
        fr8.sub_0e5deb0();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr8.me8->v4(0);
    fr8.ma0->v4(0);
    fr8.mb8->v4(0);
    fr8.md0->v4(1);
    fr8.md0->v24(1.0f);
    c3.on = false;
    }
    fr8.sub_0e5deb0();
}
}

namespace at_f2ec20 {
struct C_f2ec20_1;
struct C_f2ec20;
struct C_f2ec20_1 {
    void sub_0f2e8c0(unsigned);
};
struct C_f2ec20 {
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
    virtual unsigned v19();
    void f_f2ec20();
    char _8[0xd68];
    C_f2ec20_1 md70;
};
void sub_0f84280(unsigned);
void C_f2ec20::f_f2ec20() {
    if (v19() >> 0 & 1) {
        sub_0f84280(1);
        md70.sub_0f2e8c0(2);
        return;
    }
}
}

namespace at_f2eee0 {
struct C_f2eee0_0;
struct C_f2eee0_1;
struct C_f2eee0_0 {
    void sub_0e5deb0() noexcept;
    void sub_0f2f070(unsigned long);
    void sub_0f35ce0();
    char _0[0x168];
};
struct C_f2eee0_1 {
    char _0[0x6e1];
    unsigned char m6e1;
};
void f_f2eee0(C_f2eee0_1* x0) {
    C_f2eee0_0 fr8;
    fr8.sub_0f2f070((unsigned long)x0->m6e1 * 360 + (unsigned long)x0 + 680);
    {
    auto c3_ = [&]() INLINE {
        fr8.sub_0e5deb0();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr8.sub_0f35ce0();
    c3.on = false;
    }
    fr8.sub_0e5deb0();
}
}

namespace at_f2f070 {
struct C_f2f070;
struct C_f2f070_1;
struct C_f2f070 {
    void f_f2f070(C_f2f070_1* x1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
    Owner* m60;
    void* m68;
    unsigned m70;
    char _74[0x4];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
    void* md8;
    Owner* me0;
    void* me8;
    void* mf0;
    Owner* mf8;
    void* m100;
    void* m108;
    Owner* m110;
    void* m118;
    void* m120;
    Owner* m128;
    void* m130;
    void* m138;
    Owner* m140;
    void* m148;
    void* m150;
    Owner* m158;
    void* m160;
};
struct C_f2f070_1 {
    char _0[0x18];
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
    Owner* m60;
    void* m68;
    unsigned m70;
    char _74[0x4];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
    void* md8;
    Owner* me0;
    void* me8;
    void* mf0;
    Owner* mf8;
    void* m100;
    void* m108;
    Owner* m110;
    void* m118;
    void* m120;
    Owner* m128;
    void* m130;
    void* m138;
    Owner* m140;
    void* m148;
    void* m150;
    Owner* m158;
    void* m160;
};
extern char data_1c27230;
extern char data_1c27338;
extern char data_1c2c440;
void C_f2f070::f_f2f070(C_f2f070_1* x1) {
    m0 = &data_1c27230;
    m8 = nullptr;
    m10 = nullptr;
    m18 = x1->m18;
    Owner* x8_4 = x1->m20;
    m20 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    m28 = x1->m28;
    m30 = x1->m30;
    Owner* x8_7 = x1->m38;
    m38 = x8_7;
    if (x8_7) {
        x8_7->__add_weak();
    }
    m40 = x1->m40;
    Owner* x8_10 = x1->m48;
    m48 = x8_10;
    if (x8_10) {
        x8_10->__add_shared();
    }
    m50 = x1->m50;
    m58 = x1->m58;
    Owner* x8_14 = x1->m60;
    m60 = x8_14;
    if (x8_14) {
        x8_14->__add_shared();
    }
    m68 = x1->m68;
    unsigned x8_17 = x1->m70;
    m0 = &data_1c27338;
    m70 = x8_17;
    m78 = x1->m78;
    Owner* x8_19 = x1->m80;
    m80 = x8_19;
    if (x8_19) {
        x8_19->__add_shared();
    }
    void* x8_21 = x1->m88;
    m0 = &data_1c2c440;
    m88 = x8_21;
    m90 = x1->m90;
    Owner* x8_23 = x1->m98;
    m98 = x8_23;
    if (x8_23) {
        x8_23->__add_shared();
    }
    ma0 = x1->ma0;
    ma8 = x1->ma8;
    Owner* x8_27 = x1->mb0;
    mb0 = x8_27;
    if (x8_27) {
        x8_27->__add_shared();
    }
    mb8 = x1->mb8;
    mc0 = x1->mc0;
    Owner* x8_31 = x1->mc8;
    mc8 = x8_31;
    if (x8_31) {
        x8_31->__add_shared();
    }
    md0 = x1->md0;
    md8 = x1->md8;
    Owner* x8_35 = x1->me0;
    me0 = x8_35;
    if (x8_35) {
        x8_35->__add_shared();
    }
    me8 = x1->me8;
    mf0 = x1->mf0;
    Owner* x8_39 = x1->mf8;
    mf8 = x8_39;
    if (x8_39) {
        x8_39->__add_shared();
    }
    m100 = x1->m100;
    m108 = x1->m108;
    Owner* x8_43 = x1->m110;
    m110 = x8_43;
    if (x8_43) {
        x8_43->__add_shared();
    }
    m118 = x1->m118;
    m120 = x1->m120;
    Owner* x8_47 = x1->m128;
    m128 = x8_47;
    if (x8_47) {
        x8_47->__add_shared();
    }
    m130 = x1->m130;
    m138 = x1->m138;
    Owner* x8_51 = x1->m140;
    m140 = x8_51;
    if (x8_51) {
        x8_51->__add_shared();
    }
    m148 = x1->m148;
    m150 = x1->m150;
    Owner* x8_55 = x1->m158;
    m158 = x8_55;
    if (x8_55) {
        x8_55->__add_shared();
    }
    m160 = x1->m160;
}
}

namespace at_f2f340 {
struct C_f2f340_0;
struct C_f2f340_1;
struct C_f2f340_2;
struct C_f2f340_3;
struct C_f2f340_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f2f340_1 {
    void sub_0f2f5b0(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_f2f340_2 {
    void* m0;
    unsigned long m8;
};
struct C_f2f340_3 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_f2f340_0* m20;
    char _28[0x8];
};
extern char data_16bdc9c;
extern char data_16cbb32;
extern char data_1c2c238;
void f_f2f340(void* x0) {
    C_f2f340_0* x0_2p;
    C_f2f340_1 fr40;
    C_f2f340_2 fr30;
    C_f2f340_3 fr0;
    fr40.m0 = &data_16cbb32;
    fr40.m8 = 18;
    fr30.m0 = &data_16bdc9c;
    fr30.m8 = 19;
    fr0.m0 = &data_1c2c238;
    fr0.m20 = (C_f2f340_0*)&fr0;
    fr0.m8 = x0;
    {
    auto c6_ = [&]() INLINE {
        C_f2f340_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr40.sub_0f2f5b0(&fr30, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_f2f410 {
struct C_f2f410_0;
struct C_f2f410_1;
struct C_f2f410_2;
struct C_f2f410_3;
struct C_f2f410_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f2f410_1 {
    void sub_0f2f5b0(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_f2f410_2 {
    void* m0;
    unsigned long m8;
};
struct C_f2f410_3 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_f2f410_0* m20;
    char _28[0x8];
};
extern char data_16d0f82;
extern char data_16db023;
extern char data_1c2c1f0;
void f_f2f410(void* x0) {
    C_f2f410_0* x0_2p;
    C_f2f410_1 fr40;
    C_f2f410_2 fr30;
    C_f2f410_3 fr0;
    fr40.m0 = &data_16db023;
    fr40.m8 = 17;
    fr30.m0 = &data_16d0f82;
    fr30.m8 = 17;
    fr0.m0 = &data_1c2c1f0;
    fr0.m8 = x0;
    fr0.m20 = (C_f2f410_0*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_f2f410_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr40.sub_0f2f5b0(&fr30, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_f2f4e0 {
struct C_f2f4e0_0;
struct C_f2f4e0_1;
struct C_f2f4e0_2;
struct C_f2f4e0_3;
struct C_f2f4e0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f2f4e0_1 {
    void sub_0f2f5b0(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_f2f4e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_f2f4e0_3 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_f2f4e0_0* m20;
    char _28[0x8];
};
extern char data_16d0f82;
extern char data_16e38ab;
extern char data_1c2c160;
void f_f2f4e0(void* x0) {
    C_f2f4e0_0* x0_2p;
    C_f2f4e0_1 fr40;
    C_f2f4e0_2 fr30;
    C_f2f4e0_3 fr0;
    fr40.m0 = &data_16e38ab;
    fr40.m8 = 16;
    fr30.m0 = &data_16d0f82;
    fr30.m8 = 17;
    fr0.m0 = &data_1c2c160;
    fr0.m20 = (C_f2f4e0_0*)&fr0;
    fr0.m8 = x0;
    {
    auto c6_ = [&]() INLINE {
        C_f2f4e0_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr40.sub_0f2f5b0(&fr30, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_f2fc50 {
struct C_f2fc50_2;
struct C_f2fc50;
struct C_f2fc50_3;
struct C_f2fc50_1;
struct C_f2fc50_2 {
};
struct C_f2fc50 {
    void* f_f2fc50();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_f2fc50_2 m40;
};
struct C_f2fc50_3 {
    void sub_0f03b60(void*);
};
struct C_f2fc50_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_f2fc50_3 m40;
};
extern char data_1c2c1a8;
void* C_f2fc50::f_f2fc50() {
    C_f2fc50_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f2fc50_1*)::operator new(112);
    x0_2->m0 = &data_1c2c1a8;
    x0_2->m10 = m10;
    x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    x0_2->m28 = m28;
    x0_2->m30 = m30;
    x0_2->m38 = m38;
    cw.on = true;
    x0_2->m40.sub_0f03b60(&m40);
    cw.on = false;
    return x0_2;
}
}

namespace at_f2fd30 {
struct C_f2fd30_2;
struct C_f2fd30;
struct C_f2fd30_3;
struct C_f2fd30_1;
struct C_f2fd30_2 {
};
struct C_f2fd30 {
    void f_f2fd30(C_f2fd30_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_f2fd30_2 m40;
};
struct C_f2fd30_3 {
    void sub_0f03b60(void*);
};
struct C_f2fd30_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_f2fd30_3 m40;
};
extern char data_1c2c1a8;
LOCAL void C_f2fd30::f_f2fd30(C_f2fd30_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c2c1a8;
    x1->m10 = m10;
    x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    x1->m28 = m28;
    x1->m30 = m30;
    x1->m38 = m38;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = x1->m18;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x1->m40.sub_0f03b60(&m40);
    cw.on = false;
}
}

namespace at_f2fe90 {
struct C_f2fe90_2;
struct C_f2fe90;
struct C_f2fe90_1;
struct C_f2fe90_2 {
};
struct C_f2fe90 {
    void f_f2fe90();
    char _0[0x18];
    Owner* m18;
    char _20[0x20];
    C_f2fe90_2 m40;
    char _41[0x1f];
    C_f2fe90_1* m60;
};
struct C_f2fe90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f2fe90::f_f2fe90() {
    void* x8_1 = &m40;
    C_f2fe90_1* x0_1p = m60;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_1 = m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(this);
}
}

}
// family 0x0f203f0 _ZN3per9at_f203f08C_f203f08f_f203f0Ev
// family 0x0f20510 _ZN3per9at_f205108C_f205108f_f20510Ev
// family 0x0f20d90 _ZN3per9at_f20d908C_f20d908f_f20d90EPNS0_10C_f20d90_4E
// family 0x0f21cf0 _ZN3per9at_f21cf08C_f21cf08f_f21cf0Ev
// family 0x0f21da0 _ZN3per9at_f21da08C_f21da08f_f21da0Ev
// family 0x0f22b80 _ZN3per9at_f22b808C_f22b808f_f22b80Ev
// family 0x0f23750 _ZN3per9at_f237508f_f23750EPvPNS0_10C_f23750_3E
// family 0x0f24860 _ZN3per9at_f248608f_f24860EPvPNS0_10C_f24860_0E
// family 0x0f25010 _ZN3per9at_f250108C_f250108f_f25010EPvS2_S2_PNS0_10C_f25010_1ES2_
// family 0x0f25ef0 _ZN3per9at_f25ef08C_f25ef08f_f25ef0EmPvjS2_
// family 0x0f26220 _ZN3per9at_f262208C_f262208f_f26220EjPNS0_10C_f26220_1EjPNS0_10C_f26220_2E
// family 0x0f26370 _ZN3per9at_f263708f_f26370EPNS0_10C_f26370_1E
// family 0x0f28ca0 _ZN3per9at_f28ca08C_f28ca08f_f28ca0Ej
// family 0x0f2ac00 _ZN3per9at_f2ac008C_f2ac008f_f2ac00EPv
// family 0x0f2d400 _ZN3per9at_f2d4008C_f2d4008f_f2d400Ev
// family 0x0f2d740 _ZN3per9at_f2d7408C_f2d7408f_f2d740Ev
// family 0x0f2d800 _ZN3per9at_f2d8008C_f2d8008f_f2d800Ev
// family 0x0f2d860 _ZN3per9at_f2d8608C_f2d8608f_f2d860Ev
// family 0x0f2db60 _ZN3per9at_f2db608C_f2db608f_f2db60Ev
// family 0x0f2dce0 _ZN3per9at_f2dce08C_f2dce08f_f2dce0Ev
// family 0x0f2deb0 _ZN3per9at_f2deb08C_f2deb08f_f2deb0Ev
// family 0x0f2def0 _ZN3per9at_f2def08f_f2def0Ev
// family 0x0f2e2e0 _ZN3per9at_f2e2e08C_f2e2e08f_f2e2e0Ev
// family 0x0f2e870 _ZN3per9at_f2e8708C_f2e8708f_f2e870Ev
// family 0x0f2eb60 _ZN3per9at_f2eb608f_f2eb60EPNS0_10C_f2eb60_1E
// family 0x0f2ec20 _ZN3per9at_f2ec208C_f2ec208f_f2ec20Ev
// family 0x0f2eee0 _ZN3per9at_f2eee08f_f2eee0EPNS0_10C_f2eee0_1E
// family 0x0f2f070 _ZN3per9at_f2f0708C_f2f0708f_f2f070EPNS0_10C_f2f070_1E
// family 0x0f2f340 _ZN3per9at_f2f3408f_f2f340EPv
// family 0x0f2f410 _ZN3per9at_f2f4108f_f2f410EPv
// family 0x0f2f4e0 _ZN3per9at_f2f4e08f_f2f4e0EPv
// family 0x0f2fc50 _ZN3per9at_f2fc508C_f2fc508f_f2fc50Ev
// family 0x0f2fd30 _ZN3per9at_f2fd308C_f2fd308f_f2fd30EPNS0_10C_f2fd30_1E
// family 0x0f2fe90 _ZN3per9at_f2fe908C_f2fe908f_f2fe90Ev
