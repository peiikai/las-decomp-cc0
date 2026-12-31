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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT ios_base { void init(void*); };
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_ef1190 {
struct C_ef1190_4;
struct C_ef1190;
struct C_ef1190_1;
struct C_ef1190_5;
struct C_ef1190_2;
struct C_ef1190_3;
struct C_ef1190_4 {
    void sub_0ef1010(unsigned);
};
struct C_ef1190 {
    void f_ef1190();
    char _0[0xe18];
    C_ef1190_1* me18;
    char _e20[0x440];
    C_ef1190_4 m1260;
    char _1261[0x8f7];
    C_ef1190_2* m1b58;
    C_ef1190_3* m1b60;
};
struct C_ef1190_1 {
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
};
struct C_ef1190_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ef1190_2 {
    char _0[0x8];
    C_ef1190_5 m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    unsigned char m60;
};
struct C_ef1190_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_ef1190::f_ef1190() {
    C_ef1190_1* x0_2;
    C_ef1190_2* x0_3;
    C_ef1190_3* x19_1;
    C_ef1190_3* x21_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m1260.sub_0ef1010(0);
    x0_2 = me18;
    x0_2->v15();
    x0_3 = m1b58;
    x19_1 = m1b60;
    if (!x19_1) {
        goto Lef11e4;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
Lef11e4:;
    if (x0_3 && __atomic_load_n(&x0_3->m38, __ATOMIC_ACQUIRE) != 0) {
        goto n8;
    }
Lef11e8:;
    m1b58 = nullptr;
    x21_1 = m1b60;
    m1b60 = nullptr;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n5;
    }
Lef11f8:;
    if (x19_1) {
        goto Lef1240;
    }
Lef11fc:;
    return;
n5:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (!x19_1) {
        goto Lef11fc;
    }
Lef1240:;
    ((Owner*)x19_1)->__release_shared();
    goto Lef11fc;
n8:;
    x0_3->m60 = 255;
    cw.on = true;
    itself(x0_3->m8).v6();
    cw.on = false;
    goto Lef11e8;
}
}

namespace at_ef13d0 {
struct C_ef13d0;
struct C_ef13d0_1;
struct C_ef13d0_2;
struct C_ef13d0_3;
struct C_ef13d0_4;
struct C_ef13d0_5;
struct C_ef13d0 {
    void f_ef13d0();
    char _0[0xe18];
    C_ef13d0_1* me18;
    char _e20[0x7e1];
    unsigned char m1601;
    char _1602[0x568];
    unsigned short m1b6a;
    char _1b6c[0x168];
    unsigned m1cd4;
};
struct C_ef13d0_1 {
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
    virtual void v13(unsigned);
    void sub_0f53d50();
    char _8[0xc8];
    C_ef13d0_2* md0;
    char _d8[0x1a4];
    float m27c;
    float m280;
    float m284;
    char _288[0x4];
    unsigned m28c;
    unsigned m290;
};
struct C_ef13d0_2 {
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
    virtual void v25(unsigned, float);
    virtual void v26(float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
};
struct C_ef13d0_3 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_ef13d0_4 {
    void sub_0ecc6e0();
};
struct C_ef13d0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_ef13d0_4 data_1c971c0;
extern C_ef13d0_5 data_1cab1d8;
void C_ef13d0::f_ef13d0() {
    float s0_2;
    float s0_3;
    float s0_4;
    float s0_7;
    float s0_8;
    float s1_4;
    float s8_1;
    C_ef13d0_1* x0_2;
    C_ef13d0_2* x0_4;
    unsigned x0_5;
    C_ef13d0_2* x0_6;
    unsigned x1_3;
    Owner* x20_1;
    C_ef13d0_1* x20_2;
    unsigned x8_10;
    C_ef13d0_3 fr0;
    if (m1601 == 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c4_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c4_)> c4{c4_, true};
            data_1c971c0.sub_0ecc6e0();
            c4.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        fr0.sub_0ed9c00(&data_1c971c0, 36);
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_2 = me18;
        x1_3 = m1cd4;
        x0_2->v13(x1_3);
        me18->sub_0f53d50();
        if ((int)m1cd4 >= 1) {
            x8_10 = m1b6a;
            x20_2 = me18;
            s0_2 = (float)x8_10 * x20_2->m27c;
            s0_3 = x20_2->m280 * s0_2 + 0.5f;
            x0_4 = x20_2->md0;
            x20_2->m28c = x8_10;
            x20_2->m290 = 0;
            s8_1 = __builtin_floorf(s0_3);
            x0_5 = x0_4->sub_114c910();
            if (!(s8_1 < 0.0f)) {
                s0_4 = (float)(x0_5 & 65535);
                if (s8_1 > s0_4) {
                    s8_1 = s0_4;
                }
            } else {
                s8_1 = 0.0f;
            }
            x0_6 = x20_2->md0;
            if (x0_6->m20 >= s8_1) {
                x0_6->v26(s8_1);
            } else {
                s0_7 = x20_2->m284;
                s1_4 = x20_2->m280;
                s0_8 = s0_7 * s1_4;
                x0_6->v25(0, (s0_8 < s8_1 ? s0_8 : s8_1));
            }
        }
        m1cd4 = 0;
    }
}
}

namespace at_ef15a0 {
struct C_ef15a0_3;
struct C_ef15a0;
struct C_ef15a0_1;
struct C_ef15a0_2;
struct C_ef15a0_3 {
    void sub_0ef1010(unsigned);
};
struct C_ef15a0 {
    unsigned sub_0ef6340();
    void f_ef15a0();
    char _0[0xe18];
    C_ef15a0_2* me18;
    char _e20[0x440];
    C_ef15a0_3 m1260;
    char _1261[0xc];
    unsigned char m126d;
};
struct C_ef15a0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_ef15a0_2 {
    char _0[0xa0];
    C_ef15a0_1* ma0;
};
void C_ef15a0::f_ef15a0() {
    unsigned x0_1 = sub_0ef6340();
    if (m126d == (unsigned char)x0_1) {
        C_ef15a0_1* x0_2 = me18->ma0;
        if (x0_2->m24 == 0 || x0_2->m20 != (float)(x0_2->sub_114c910() & 65535)) {
            return;
        }
        m1260.sub_0ef1010(3);
        return;
    }
    m1260.sub_0ef1010(x0_1);
}
}

namespace at_ef1750 {
struct C_ef1750_3;
struct C_ef1750;
struct C_ef1750_1;
struct C_ef1750_2;
struct C_ef1750_3 {
    float sub_0ef1010(unsigned);
};
struct C_ef1750 {
    unsigned sub_0ef6340();
    float f_ef1750();
    char _0[0xe18];
    C_ef1750_2* me18;
    char _e20[0x440];
    C_ef1750_3 m1260;
    char _1261[0xc];
    unsigned char m126d;
};
struct C_ef1750_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_ef1750_2 {
    char _0[0xa0];
    C_ef1750_1* ma0;
};
float C_ef1750::f_ef1750() {
    float s0_1;
    unsigned x0_1 = sub_0ef6340();
    if (m126d != (unsigned char)x0_1) {
        return m1260.sub_0ef1010(x0_1);
    }
    C_ef1750_1* x0_2 = me18->ma0;
    if (x0_2->m24 == 0) {
        return s0_1;
    }
    float s8_1 = x0_2->m20;
    s0_1 = (float)(x0_2->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        return m1260.sub_0ef1010(3);
    }
    return s0_1;
}
}

namespace at_ef1b80 {
struct C_ef1b80 {
    void f_ef1b80();
    char _0[0x1cf8];
    unsigned long m1cf8;
};
void C_ef1b80::f_ef1b80() {
    m1cf8 = 0x400003e800000ul;
}
}

namespace at_ef1b90 {
struct C_ef1b90_2;
struct C_ef1b90;
struct C_ef1b90_1;
struct C_ef1b90_2 {
    void sub_0ef1010(unsigned);
};
struct C_ef1b90 {
    void sub_0ef4480();
    void f_ef1b90();
    char _0[0xe18];
    C_ef1b90_1* me18;
    char _e20[0x440];
    C_ef1b90_2 m1260;
    char _1261[0x3bf];
    unsigned m1620;
    char _1624[0x6b0];
    unsigned m1cd4;
    char _1cd8[0x24];
    short m1cfc;
    short m1cfe;
};
struct C_ef1b90_1 {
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
    virtual void v20(unsigned);
};
void C_ef1b90::f_ef1b90() {
    unsigned x8_1 = (unsigned)m1cfc;
    if ((int)x8_1 < (int)m1cfe) {
        m1cfc = x8_1 + 1;
        me18->v20(~(unsigned)(int)((float)(int)(short)(x8_1 + 1) * 255.0f * 0.25f));
        return;
    }
    m1620 = m1620 + 1;
    sub_0ef4480();
    C_ef1b90_1* x0_3 = me18;
    x0_3->v20(255);
    if ((int)m1cd4 >= 1 && (int)m1620 >= 1) {
        m1260.sub_0ef1010(2);
    } else {
        m1260.sub_0ef1010(3);
    }
}
}

namespace at_ef1c60 {
struct C_ef1c60;
struct C_ef1c60_1;
struct C_ef1c60_2;
struct C_ef1c60_3;
struct C_ef1c60_4;
struct C_ef1c60_5;
struct C_ef1c60 {
    void f_ef1c60();
    char _0[0xe18];
    C_ef1c60_1* me18;
    char _e20[0xed0];
    unsigned long m1cf0;
};
struct C_ef1c60_1 {
    char _0[0x220];
    C_ef1c60_2* m220;
    char _228[0x10];
    C_ef1c60_3* m238;
    char _240[0x10];
    C_ef1c60_4* m250;
    char _258[0x10];
    C_ef1c60_5* m268;
    unsigned char m270;
    char _271[0x23];
    unsigned char m294;
};
struct C_ef1c60_2 {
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
struct C_ef1c60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ef1c60_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ef1c60_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_ef1c60::f_ef1c60() {
    C_ef1c60_1* x20_1 = me18;
    if (x20_1->m294 != 0) {
        x20_1->m220->v4(1);
        x20_1->m238->v4(0);
        x20_1->m250->v4(0);
        x20_1->m268->v4(0);
        x20_1->m220->v24(1.0f);
        x20_1->m270 = 1;
    }
    m1cf0 = 0x600003e2aaaabul;
}
}

namespace at_ef22c0 {
struct C_ef22c0_1;
struct C_ef22c0;
struct C_ef22c0_1 {
    void sub_0ef1010(unsigned);
};
struct C_ef22c0 {
    void f_ef22c0();
    char _0[0x1260];
    C_ef22c0_1 m1260;
    char _1261[0xa93];
    short m1cf4;
    short m1cf6;
};
void C_ef22c0::f_ef22c0() {
    unsigned x8_1 = (unsigned)m1cf4;
    unsigned x9_1 = (unsigned)m1cf6;
    if ((int)x8_1 >= (int)x9_1) {
        m1260.sub_0ef1010(7);
        x8_1 = (unsigned short)m1cf4;
        x9_1 = (unsigned short)m1cf6;
    }
    if ((int)(short)x8_1 < (int)(short)x9_1) {
        m1cf4 = x8_1 + 1;
    }
}
}

namespace at_ef2bd0 {
struct C_ef2bd0_0;
struct C_ef2bd0_1;
struct C_ef2bd0_0 {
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
    virtual void v24(float);
};
struct C_ef2bd0_1 {
    char _0[0x1cc4];
    int m1cc4;
};
void f_ef2bd0(C_ef2bd0_1* x0) {
    (*(C_ef2bd0_0**)((char*)((long)x0->m1cc4 * 24 + (unsigned long)x0) + 88))->v24(-1.0f);
}
}

namespace at_ef2bf0 {
struct C_ef2bf0_0;
struct C_ef2bf0_2;
struct C_ef2bf0_1;
struct C_ef2bf0_0 {
    char _0[0x20];
    float m20;
};
struct C_ef2bf0_2 {
};
struct C_ef2bf0_1 {
    char _0[0x1260];
    C_ef2bf0_2 m1260;
    char _1261[0xc];
    unsigned char m126d;
    char _126e[0xa56];
    int m1cc4;
    char _1cc8[0x54];
    unsigned char m1d1c;
};
void sub_0ef1010(void*, unsigned);
void f_ef2bf0(C_ef2bf0_1* x0) {
    if ((*(C_ef2bf0_0**)((char*)((long)x0->m1cc4 * 24 + (unsigned long)x0) + 88))->m20 == 0.0f) {
        unsigned long x8_5 = x0->m126d;
        if ((unsigned)x8_5 <= 14 && (1 << (unsigned)x8_5 & 20481) != 0) {
            return;
        }
        if (x0->m1d1c == 0) {
            sub_0ef1010(&x0->m1260, 12);
            return;
        }
        sub_0ef1010(&x0->m1260, 14);
        return;
    }
}
}

namespace at_ef2c60 {
struct C_ef2c60 {
    void f_ef2c60(unsigned p1);
    char _0[0x1601];
    unsigned char m1601;
};
void C_ef2c60::f_ef2c60(unsigned p1) {
    m1601 = p1;
}
}

namespace at_ef2f50 {
struct C_ef2f50 {
    void f_ef2f50();
    char _0[0x1b54];
    unsigned char m1b54;
};
void C_ef2f50::f_ef2f50() {
    m1b54 = 255;
}
}

namespace at_ef31f0 {
struct C_ef31f0;
struct C_ef31f0_2;
struct C_ef31f0_1;
struct C_ef31f0 {
    void f_ef31f0();
    char _0[0x1b54];
    unsigned char m1b54;
    char _1b55[0x3];
    C_ef31f0_1* m1b58;
    Owner* m1b60;
};
struct C_ef31f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ef31f0_1 {
    char _0[0x8];
    C_ef31f0_2 m8;
    char _10[0x50];
    unsigned char m60;
};
void C_ef31f0::f_ef31f0() {
    Owner* x19_1;
    C_ef31f0_1* x20_1;
    Owner* x21_1;
    if (m1b54 == 255) {
        m1b54 = 0;
    }
    x20_1 = m1b58;
    x19_1 = m1b60;
    if (x19_1) {
        x19_1->__add_shared();
        x21_1 = m1b60;
        m1b58 = nullptr;
        m1b60 = nullptr;
        if (x21_1) {
            x21_1->__release_shared();
        }
    } else {
        m1b58 = nullptr;
        m1b60 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x20_1) {
        x20_1->m60 = m1b54;
        cw.on = true;
        itself(x20_1->m8).v6();
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_ef3350 {
struct C_ef3350;
struct C_ef3350_1;
struct C_ef3350 {
    void f_ef3350();
    char _0[0xe18];
    C_ef3350_1* me18;
    char _e20[0xeb8];
    unsigned m1cd8;
};
struct C_ef3350_1 {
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
    virtual void v14(unsigned);
};
void C_ef3350::f_ef3350() {
    me18->v14(m1cd8);
    m1cd8 = 0;
}
}

namespace at_ef3390 {
struct C_ef3390_3;
struct C_ef3390;
struct C_ef3390_1;
struct C_ef3390_2;
struct C_ef3390_3 {
    void sub_0ef1010(unsigned);
};
struct C_ef3390 {
    void sub_0ef4480();
    void f_ef3390();
    char _0[0xe18];
    C_ef3390_2* me18;
    char _e20[0x440];
    C_ef3390_3 m1260;
    char _1261[0x3bf];
    unsigned m1620;
};
struct C_ef3390_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_ef3390_2 {
    char _0[0xb8];
    C_ef3390_1* mb8;
};
void C_ef3390::f_ef3390() {
    C_ef3390_1* x0_1 = me18->mb8;
    if (x0_1->m24 == 0 || x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m1620 = m1620 + 1;
    sub_0ef4480();
    m1260.sub_0ef1010(2);
}
}

namespace at_ef3410 {
struct C_ef3410;
struct C_ef3410_1;
struct C_ef3410_2;
struct C_ef3410_3;
struct C_ef3410 {
    void f_ef3410();
    char _0[0xe18];
    C_ef3410_3* me18;
    char _e20[0xeb8];
    unsigned m1cd8;
};
struct C_ef3410_1 {
    void sub_009d3b0();
};
struct C_ef3410_2 {
    unsigned char m0;
};
struct C_ef3410_3 {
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
    virtual void v14(unsigned);
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00ae200();
extern char data_1b50000;
extern C_ef3410_1 data_1ca1d70;
extern C_ef3410_2 data_1cab240;
void C_ef3410::f_ef3410() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    me18->v14(m1cd8);
    m1cd8 = 0;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_00ae200();
}
}

namespace at_ef34c0 {
struct C_ef34c0_4;
struct C_ef34c0;
struct C_ef34c0_1;
struct C_ef34c0_5;
struct C_ef34c0_2;
struct C_ef34c0_3;
struct C_ef34c0_4 {
    void sub_0ef1010(unsigned);
};
struct C_ef34c0 {
    void f_ef34c0();
    char _0[0xe18];
    C_ef34c0_3* me18;
    char _e20[0x440];
    C_ef34c0_4 m1260;
    char _1261[0x8f3];
    unsigned char m1b54;
    char _1b55[0x3];
    C_ef34c0_2* m1b58;
    Owner* m1b60;
};
struct C_ef34c0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_ef34c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ef34c0_2 {
    char _0[0x8];
    C_ef34c0_5 m8;
    char _10[0x50];
    unsigned char m60;
};
struct C_ef34c0_3 {
    char _0[0xb8];
    C_ef34c0_1* mb8;
};
void C_ef34c0::f_ef34c0() {
    C_ef34c0_1* x0_1;
    Owner* x19_1;
    C_ef34c0_2* x20_1;
    Owner* x21_2;
    x0_1 = me18->mb8;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1->m24 != 0 && x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (m1b54 == 255) {
            m1b54 = 0;
        }
        m1260.sub_0ef1010(0);
        x20_1 = m1b58;
        x19_1 = m1b60;
        if (x19_1) {
            x19_1->__add_shared();
            x21_2 = m1b60;
            m1b58 = nullptr;
            m1b60 = nullptr;
            if (x21_2) {
                x21_2->__release_shared();
            }
        } else {
            m1b58 = nullptr;
            m1b60 = nullptr;
        }
        if (x20_1) {
            x20_1->m60 = m1b54;
            cw.on = true;
            itself(x20_1->m8).v6();
            cw.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_ef56e0 {
struct C_ef56e0_1;
struct C_ef56e0;
struct C_ef56e0_1 {
};
struct C_ef56e0 {
    void f_ef56e0() noexcept;
    void* m0;
    C_ef56e0_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c2ad58;
extern char data_1c2add8;
void C_ef56e0::f_ef56e0() noexcept {
    m0 = &data_1c2add8;
    m58 = ((char*)&data_1c2add8 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2ad58);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2ad58);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
}
}

namespace at_ef5770 {
struct C_ef5770;
struct C_ef5770_1;
struct C_ef5770 {
    void f_ef5770(C_ef5770_1* x1);
    void* m0;
    void* m8;
    char _10[0x8];
    unsigned long m18;
    unsigned long m20;
    void* m28;
    unsigned long m30;
    unsigned long m38;
    void* m40;
    unsigned char m48;
    char _49[0x7];
    C_ef5770_1* m50;
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
struct C_ef5770_1 {
    char _0[0x2ff];
    unsigned char m2ff;
    unsigned long m300;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c2ad58;
extern char data_1c2ad88;
extern char data_1c2add8;
extern char data_1c2ae20;
void C_ef5770::f_ef5770(C_ef5770_1* x1) {
    unsigned long x24_1;
    unsigned long x8_7;
    m58 = ((char*)&data_1c2ad88 + 40);
    m0 = &data_1c2ad88;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    m0 = &data_1c2add8;
    m58 = ((char*)&data_1c2add8 + 40);
    x24_1 = x1->m300;
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2ad58);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(&m8);
    c6.on = false;
    }
    m48 = 1;
    x8_7 = (unsigned long)((unsigned long)((char*)x1 + x24_1));
    x1->m2ff = 0;
    m50 = x1;
    m28 = &x1->m2ff;
    m30 = x8_7;
    m38 = x8_7;
    m40 = &x1->m2ff;
    m8 = &data_1c2ae20;
    m18 = x8_7;
    m20 = x8_7;
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2ad58);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)this + 88)).init(&m8);
    c7.on = false;
    }
    me0 = nullptr;
    me8 = 0xffffffff;
}
}

namespace at_ef58b0 {
struct C_ef58b0;
struct C_ef58b0_1;
struct C_ef58b0_2;
struct C_ef58b0 {
    unsigned f_ef58b0();
    char _0[0x30];
    C_ef58b0_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_ef58b0_2* m48;
};
struct C_ef58b0_1 {
    unsigned char m0;
};
struct C_ef58b0_2 {
    char _0[0x300];
    void* m300;
};
unsigned C_ef58b0::f_ef58b0() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_ef58b0_1* x8_3 = m30;
    C_ef58b0_2* x9_1 = m48;
    x9_1->m300 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_ef58e0 {
struct C_ef58e0_0;
struct C_ef58e0_1;
struct C_ef58e0_2;
struct C_ef58e0_0 {
    char _0[0x300];
    void* m300;
};
struct C_ef58e0_1 {
    C_ef58e0_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_ef58e0_0* m48;
};
struct C_ef58e0_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_ef58e0(C_ef58e0_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_ef58e0_0* x9_1 = x0->m48;
    x9_1->m300 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_ef59a0 {
struct C_ef59a0_0;
struct C_ef59a0_2;
struct C_ef59a0_1;
struct C_ef59a0_0 {
    void* m0;
    void* m8;
};
struct C_ef59a0_2 {
    void sub_090d7f0();
};
struct C_ef59a0_1 {
    void sub_090c8f0(void*, void*, void*, void*, void*);
    void sub_090cb10();
    void sub_090d9c0();
    void sub_090daa0() noexcept;
    char _0[0x38];
    C_ef59a0_2 m38;
    char _39[0xf];
    void* m48;
    void* m50;
    char _58[0x10];
    void* m68;
    void* m70;
    char _78[0x8];
};
extern char data_1c2aea0;
unsigned f_ef59a0(void* x0, void* x1, void* x2, void* x3) {
    unsigned x19_2;
    void* x8_3;
    void* x8_4;
    void* x9_5;
    C_ef59a0_0 fr80;
    C_ef59a0_1 fr0;
    fr80.m0 = &data_1c2aea0;
    fr80.m8 = nullptr;
    {
    auto c18_ = [&]() INLINE {
    };
    Guard<decltype(c18_)> c18{c18_, true};
    fr0.sub_090c8f0(&fr80, x0, x1, x2, x3);
    c18.on = false;
    }
    x8_3 = fr0.m48;
    if (!x8_3) {
        goto Lef5a3c;
    }
Lef59e8:;
    if (x8_3 == fr0.m68) {
        goto Lef5a2c;
    }
Lef59f4:;
    {
    auto c19_ = [&]() INLINE {
        fr0.sub_090daa0();
    };
    fr0.sub_090cb10();
    Guard<decltype(c19_)> c19{c19_, true};
    c19.on = false;
    }
    x8_3 = fr0.m48;
    if (!x8_3) {
        goto Lef5a3c;
    }
n3:;
    if (x8_3 == fr0.m68) {
        goto Lef5a5c;
    }
Lef5a10:;
    {
    auto c20_ = [&]() INLINE {
        fr0.sub_090daa0();
    };
    Guard<decltype(c20_)> c20{c20_, true};
    fr0.m38.sub_090d7f0();
    fr0.sub_090d9c0();
    c20.on = false;
    }
    x8_3 = fr0.m48;
Lef5a24:;
    if (x8_3) {
        goto Lef59e8;
    }
    goto Lef5a3c;
Lef5a2c:;
    x8_4 = fr0.m50;
    if (x8_4 != fr0.m70) {
        goto Lef59f4;
    }
Lef5a3c:;
    x19_2 = *(unsigned*)((char*)&fr80 + 12);
    fr0.sub_090daa0();
    return x19_2;
Lef5a5c:;
    x9_5 = fr0.m50;
    if (x9_5 != fr0.m70) {
        goto Lef5a10;
    }
    goto Lef5a24;
}
}

namespace at_ef5ab0 {
struct C_ef5ab0 {
    void f_ef5ab0();
    char _0[0x8];
    unsigned m8;
};
void C_ef5ab0::f_ef5ab0() {
    m8 = m8 + 1;
}
}

namespace at_ef5ac0 {
struct C_ef5ac0 {
    void f_ef5ac0();
    char _0[0x8];
    unsigned m8;
    unsigned mc;
};
void C_ef5ac0::f_ef5ac0() {
    unsigned x9_1 = mc;
    m8 = m8 + 1;
    mc = x9_1 + 1;
}
}

namespace at_ef70e0 {
struct C_ef70e0;
struct C_ef70e0_1;
struct C_ef70e0_2;
struct C_ef70e0_3;
struct C_ef70e0_4;
struct C_ef70e0 {
    void f_ef70e0();
    C_ef70e0_2* m0;
    C_ef70e0_1* m8;
    void* m10;
};
struct C_ef70e0_1 {
    C_ef70e0_4* m0;
    C_ef70e0_1* m8;
};
struct C_ef70e0_2 {
    char _0[0x8];
    C_ef70e0_3* m8;
};
struct C_ef70e0_3 {
    C_ef70e0_4* m0;
};
struct C_ef70e0_4 {
    char _0[0x8];
    C_ef70e0_3* m8;
};
void C_ef70e0::f_ef70e0() {
    C_ef70e0_1* x20_1;
    if (m10) {
        C_ef70e0_2* x8_2 = m0;
        C_ef70e0_1* x0_1 = m8;
        x0_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x0_1->m0;
        m10 = nullptr;
        if ((void*)x0_1 != (void*)this) {
            do {
                x20_1 = x0_1->m8;
                ::operator delete(x0_1);
                x0_1 = x20_1;
            } while ((void*)x20_1 != (void*)this);
        }
    }
}
}

namespace at_ef7340 {
struct C_ef7340;
struct C_ef7340_1;
struct C_ef7340_2;
struct C_ef7340_3;
struct C_ef7340_4;
struct C_ef7340_5;
struct C_ef7340 {
    void sub_0ef73d0(void*, unsigned, void*, void*);
    void f_ef7340(C_ef7340_3* x1, C_ef7340_4* x2, unsigned p3);
};
struct C_ef7340_1 {
    char _0[0x18];
    unsigned long m18;
    char _20[0x10];
    int m30;
};
struct C_ef7340_2 {
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
};
struct C_ef7340_3 {
    char _0[0x1d1c];
    unsigned char m1d1c;
};
struct C_ef7340_4 {
    C_ef7340_5* m0;
    char _8[0x8];
    int m10;
};
struct C_ef7340_5 {
    char _0[0x90];
    C_ef7340_1* m90;
};
void C_ef7340::f_ef7340(C_ef7340_3* x1, C_ef7340_4* x2, unsigned p3) {
    C_ef7340_1* x10_2;
    unsigned long x10_3;
    unsigned long x11_1;
    unsigned x2_1;
    unsigned long x9_4;
    unsigned long x9_7;
    C_ef7340_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr8.m10 = 0xffffffff;
    fr8.m0 = nullptr;
    fr8.m8 = nullptr;
    x1->m1d1c = p3 & 1;
    x10_2 = x2->m0->m90;
    x9_4 = (long)x10_2->m30;
    if ((unsigned)x9_4 == 0xffffffff) {
        goto Lef73ac;
    }
n1:;
    x10_3 = x10_2->m18;
    x11_1 = (long)x2->m10;
    x9_7 = (unsigned long)((long)*(int*)((char*)*(unsigned long*)((char*)x10_3 + x9_4 * 24) + (x11_1 << 2)));
    if ((unsigned)x9_7 > 19) {
        goto Lef73ac;
    }
n2:;
    x2_1 = *(unsigned char*)((char*)((char*)x1 + x9_7) + 7344);
    goto Lef73b0;
Lef73ac:;
    x2_1 = 0;
Lef73b0:;
    cw.on = true;
    sub_0ef73d0(x1, x2_1, x2, &fr8);
    cw.on = false;
}
}

namespace at_ef7830 {
struct C_ef7830;
struct C_ef7830_1;
struct C_ef7830 {
    void f_ef7830();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_ef7830_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_ef7830_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2af68;
void C_ef7830::f_ef7830() {
    m0 = &data_1c2af68;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_ef7890 {
struct C_ef7890;
struct C_ef7890_1;
struct C_ef7890 {
    void f_ef7890();
    void* m0;
    void* m8;
    char _10[0x18];
    C_ef7890_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_ef7890_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1c2af68;
void C_ef7890::f_ef7890() {
    m0 = &data_1c2af68;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_ef7980 {
struct C_ef7980;
struct C_ef7980_1;
struct C_ef7980 {
    void f_ef7980();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_ef7980_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_ef7980_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2af10;
extern char data_1c2af68;
void C_ef7980::f_ef7980() {
    m0 = &data_1c2af10;
    m18 = &data_1c2af68;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_ef79f0 {
struct C_ef79f0;
struct C_ef79f0_1;
struct C_ef79f0 {
    void f_ef79f0();
    char _0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_ef79f0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_ef79f0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2af68;
void C_ef79f0::f_ef79f0() {
    m18 = &data_1c2af68;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
}
}

namespace at_ef7a60 {
struct C_ef7a60;
struct C_ef7a60_1;
struct C_ef7a60 {
    void sub_0ef7aa0(void*, void*, void*, void*);
    void f_ef7a60(void* x1, void* x2, void* x3);
};
struct C_ef7a60_1 {
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
};
void C_ef7a60::f_ef7a60(void* x1, void* x2, void* x3) {
    C_ef7a60_1 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr8.m10 = 0xffffffff;
    fr8.m0 = nullptr;
    fr8.m8 = nullptr;
    cw.on = true;
    sub_0ef7aa0(x1, x2, &fr8, x3);
    cw.on = false;
}
}

namespace at_ef7aa0 {
struct C_ef7aa0;
struct C_ef7aa0_1;
struct C_ef7aa0_2;
struct C_ef7aa0 {
    void sub_0ef7b00(void*, void*, void*, void*);
    void f_ef7aa0(void* x1, void* x2, void* x3, C_ef7aa0_2* x4);
};
struct C_ef7aa0_1 {
    double m0;
};
struct C_ef7aa0_2 {
    double sub_0f88d10();
};
void C_ef7aa0::f_ef7aa0(void* x1, void* x2, void* x3, C_ef7aa0_2* x4) {
    C_ef7aa0_1 fr8;
    fr8.m0 = x4->sub_0f88d10();
    sub_0ef7b00(x1, x2, x3, &fr8);
}
}

namespace at_ef8070 {
struct C_ef8070_0;
struct C_ef8070_1;
struct C_ef8070_0 {
    void* m0;
};
struct C_ef8070_1 {
    char _0[0x20];
    unsigned long m20;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ef8070_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_ef8070(C_ef8070_1* x0, unsigned p1) {
    C_ef8070_0* x0_2;
    unsigned long x8_1;
    unsigned long x8_3;
    x8_1 = x0->m20;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1 + 1 >= 32) {
        x0_2 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16e564e);
        cw.on = false;
        x0_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_2, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    *(unsigned char*)((char*)x0 + x8_1) = p1;
    x8_3 = x0->m20 + 1;
    x0->m20 = x8_3;
    *(unsigned char*)((char*)x0 + x8_3) = 0;
}
}

namespace at_ef8100 {
struct C_ef8100;
struct C_ef8100_1;
struct C_ef8100_4;
struct C_ef8100_5;
struct C_ef8100_2;
struct C_ef8100_3;
struct C_ef8100 {
    void f_ef8100(C_ef8100_3* x1, void* x2, void* x3, void* x4);
    char _0[0x20];
    void* m20;
};
struct C_ef8100_1 {
    void sub_0ef81c0(void*, void*, void*, void*, void*);
    void* m0;
};
struct C_ef8100_4 {
};
struct C_ef8100_5 {
};
struct C_ef8100_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_ef8100_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_ef8100_5 m60;
    char _61[0x97];
};
struct C_ef8100_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_ef8100::f_ef8100(C_ef8100_3* x1, void* x2, void* x3, void* x4) {
    void* at1;
    C_ef8100_1 frh;
    C_ef8100_2 fr8;
    fr8.sub_0023f80(this, 32);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_0ef81c0(x1->m0, x1->m8, x2, x3, x4);
    c2.on = false;
    }
    m20 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_ef85b0 {
struct C_ef85b0;
struct C_ef85b0_1;
struct C_ef85b0_2;
struct C_ef85b0 {
    void sub_0ef7dd0(unsigned, float);
    void f_ef85b0(unsigned p1, float s0);
};
struct C_ef85b0_1 {
    char _0[0x20];
    unsigned m20;
};
struct C_ef85b0_2 {
    C_ef85b0_1* m0;
};
void sub_0900a10(void*);
void sub_0901310(unsigned);
extern C_ef85b0_2 data_1cb2db8;
void C_ef85b0::f_ef85b0(unsigned p1, float s0) {
    float s8_1;
    C_ef85b0_1* x0_3;
    C_ef85b0_1* x21_1;
    C_ef85b0_1* x22_1;
    unsigned x8_1;
    x21_1 = data_1cb2db8.m0;
    s8_1 = s0;
    auto cw_ = [&]() INLINE {
        ::operator delete(x21_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x21_1) {
        x0_3 = (C_ef85b0_1*)::operator new(88);
        x21_1 = x0_3;
        cw.on = true;
        sub_0901310((unsigned)(unsigned long)x0_3);
        cw.on = false;
        x22_1 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x21_1;
        if (x22_1) {
            sub_0900a10(x22_1);
            ::operator delete(x22_1);
            x21_1 = data_1cb2db8.m0;
        }
    }
    x8_1 = x21_1->m20;
    if (x8_1 == 16 || x8_1 == 2) {
        s8_1 = s8_1 * 0.3937009871006012f;
    }
    sub_0ef7dd0(p1, s8_1);
}
}

namespace at_efa030 {
struct C_efa030_2;
struct C_efa030;
struct C_efa030_1;
struct C_efa030_3;
struct C_efa030_2 {
    void sub_0efa100();
};
struct C_efa030 {
    void f_efa030();
    char _0[0x80];
    C_efa030_2 m80;
    char _81[0xc0f];
    unsigned char mc90;
    char _c91[0x2f];
    C_efa030_1* mcc0;
    char _cc8[0x28];
    C_efa030_3* mcf0;
    char _cf8[0x55f];
    unsigned char m1257;
};
struct C_efa030_1 {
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
struct C_efa030_3 {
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
void sub_0920c80();
void sub_0ce8540();
void C_efa030::f_efa030() {
    m80.sub_0efa100();
    if (mc90 != 0) {
        C_efa030_1* x0_2 = mcc0;
        if (x0_2->m24 != 0) {
            float s8_1 = x0_2->m20;
            float s0_1 = (float)(x0_2->sub_114c910() & 65535);
            if (s8_1 == s0_1) {
                mcc0->v4(0, s0_1);
                mcf0->v4(1);
                mcf0->v24(1.0f);
            }
        }
    }
    if (m1257 != 0) {
        return;
    }
    sub_0ce8540();
    sub_0920c80();
}
}

namespace at_efa530 {
struct C_efa530;
struct C_efa530_1;
struct C_efa530_2;
struct C_efa530_3;
struct C_efa530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_efa530_3* v9();
    void f_efa530();
};
struct C_efa530_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_efa530_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_efa530_3 {
    char _0[0x18];
    C_efa530_1* m18;
};
void sub_091f600();
void sub_0920d60();
void sub_0ce8540();
extern C_efa530_2 data_1cbac60;
void C_efa530::f_efa530() {
    C_efa530_1* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
    sub_0ce8540();
    sub_091f600();
    sub_0920d60();
    data_1cbac60.m0 = nullptr;
    data_1cbac60.m18 = nullptr;
    data_1cbac60.m8 = nullptr;
    data_1cbac60.m10 = nullptr;
}
}

namespace at_efa580 {
struct C_efa580_2;
struct C_efa580;
struct C_efa580_1;
struct C_efa580_2 {
    void sub_0efa150(unsigned);
};
struct C_efa580 {
    void f_efa580();
    char _0[0x80];
    C_efa580_2 m80;
};
struct C_efa580_1 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efa580_1 data_1cbac92;
void C_efa580::f_efa580() {
    sub_0ce8540();
    if (data_1cbac92.m0 != 0) {
        m80.sub_0efa150(2);
        return;
    }
}
}

namespace at_efa5c0 {
void sub_0920ee0();
void sub_0ce8540();
void f_efa5c0() {
    sub_0ce8540();
    sub_0920ee0();
}
}

namespace at_efa980 {
struct C_efa980_2;
struct C_efa980;
struct C_efa980_1;
struct C_efa980_2 {
    void sub_0efa150(unsigned);
};
struct C_efa980 {
    void f_efa980();
    char _0[0x80];
    C_efa980_2 m80;
    char _81[0xa17];
    C_efa980_1* ma98;
    char _aa0[0x7b0];
    unsigned char m1250;
};
struct C_efa980_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_efa980::f_efa980() {
    C_efa980_1* x0_1 = ma98;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0efa150(m1250);
        return;
    }
}
}

namespace at_efab50 {
struct C_efab50_2;
struct C_efab50;
struct C_efab50_1;
struct C_efab50_2 {
    void sub_0efa150(unsigned);
};
struct C_efab50 {
    void f_efab50();
    char _0[0x80];
    C_efab50_2 m80;
    char _81[0xa17];
    C_efab50_1* ma98;
    char _aa0[0x7b0];
    unsigned char m1250;
};
struct C_efab50_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
unsigned sub_0f8c520();
void C_efab50::f_efab50() {
    C_efab50_1* x0_1 = ma98;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535) || sub_0f8c520() >> 0 & 1) {
        return;
    }
    m80.sub_0efa150(m1250);
}
}

namespace at_efabc0 {
struct C_efabc0;
struct C_efabc0_1;
struct C_efabc0 {
    void sub_0efeb00();
    void sub_0efee50(void*, unsigned);
    void f_efabc0();
};
struct C_efabc0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16de6d5;
void C_efabc0::f_efabc0() {
    C_efabc0_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16de6d5;
    fr0.m8 = 26;
    sub_0efee50(&fr0, 1);
}
}

namespace at_efaf30 {
struct C_efaf30;
struct C_efaf30_1;
struct C_efaf30_2;
struct C_efaf30_3;
struct C_efaf30 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efaf30();
};
struct C_efaf30_1 {
    void* m0;
    unsigned long m8;
};
struct C_efaf30_2 {
    void* m0;
    unsigned long m8;
};
struct C_efaf30_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16bbeef;
extern char data_16d77d2;
extern char data_16e5391;
void C_efaf30::f_efaf30() {
    C_efaf30_1 fr20;
    C_efaf30_2 fr10;
    C_efaf30_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16bbeef;
    fr20.m8 = 25;
    fr10.m0 = &data_16d77d2;
    fr10.m8 = 20;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efb050 {
struct C_efb050;
struct C_efb050_1;
struct C_efb050_2;
struct C_efb050_3;
struct C_efb050 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efb050();
};
struct C_efb050_1 {
    void* m0;
    unsigned long m8;
};
struct C_efb050_2 {
    void* m0;
    unsigned long m8;
};
struct C_efb050_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16c8472;
extern char data_16e1b58;
extern char data_16e5391;
void C_efb050::f_efb050() {
    C_efb050_1 fr20;
    C_efb050_2 fr10;
    C_efb050_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16e1b58;
    fr20.m8 = 21;
    fr10.m0 = &data_16c8472;
    fr10.m8 = 22;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efb160 {
struct C_efb160;
struct C_efb160_1;
struct C_efb160_2;
struct C_efb160_3;
struct C_efb160_4;
struct C_efb160 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efb160();
    char _0[0x1228];
    void* m1228;
    void* m1230;
    void* m1238;
    void* m1240;
};
struct C_efb160_1 {
    void* m0;
    unsigned long m8;
};
struct C_efb160_2 {
    void* m0;
    unsigned long m8;
};
struct C_efb160_3 {
    void* m0;
    unsigned long m8;
};
struct C_efb160_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void sub_0ce8540();
extern char data_16d0f1a;
extern char data_16e1b43;
extern char data_16e5391;
extern C_efb160_4 data_1cbac60;
void C_efb160::f_efb160() {
    C_efb160_1 fr20;
    C_efb160_2 fr10;
    C_efb160_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16e1b43;
    fr20.m8 = 20;
    fr10.m0 = &data_16d0f1a;
    fr10.m8 = 17;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
    sub_0ce8540();
    void* x8_8 = m1228;
    void* x9_3 = m1230;
    void* x10_1 = m1238;
    void* x11_1 = m1240;
    data_1cbac60.m10 = x10_1;
    data_1cbac60.m18 = x11_1;
    data_1cbac60.m0 = x8_8;
    data_1cbac60.m8 = x9_3;
}
}

namespace at_efb510 {
struct C_efb510;
struct C_efb510_1;
struct C_efb510_2;
struct C_efb510_3;
struct C_efb510_4;
struct C_efb510 {
    void sub_0efeb00();
    void sub_0efffc0(void*, void*, void*, void*);
    void f_efb510();
};
struct C_efb510_1 {
    void* m0;
    unsigned long m8;
};
struct C_efb510_2 {
    void* m0;
    unsigned long m8;
};
struct C_efb510_3 {
    void* m0;
    unsigned long m8;
};
struct C_efb510_4 {
    void* m0;
    unsigned long m8;
};
extern char data_16d77a6;
extern char data_16d77bc;
extern char data_16e3836;
extern char data_16e5391;
void C_efb510::f_efb510() {
    C_efb510_1 fr30;
    C_efb510_2 fr20;
    C_efb510_3 fr10;
    C_efb510_4 fr0;
    sub_0efeb00();
    fr30.m0 = &data_16e3836;
    fr30.m8 = 24;
    fr20.m0 = &data_16d77bc;
    fr20.m8 = 21;
    fr10.m0 = &data_16d77a6;
    fr10.m8 = 21;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0efffc0(&fr30, &fr20, &fr10, &fr0);
}
}

namespace at_efb780 {
struct C_efb780;
struct C_efb780_1;
struct C_efb780_2;
struct C_efb780_3;
struct C_efb780 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efb780();
};
struct C_efb780_1 {
    void* m0;
    unsigned long m8;
};
struct C_efb780_2 {
    void* m0;
    unsigned long m8;
};
struct C_efb780_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16c6abf;
extern char data_16c8472;
extern char data_16e5391;
void C_efb780::f_efb780() {
    C_efb780_1 fr20;
    C_efb780_2 fr10;
    C_efb780_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16c6abf;
    fr20.m8 = 23;
    fr10.m0 = &data_16c8472;
    fr10.m8 = 22;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efbb50 {
struct C_efbb50;
struct C_efbb50_1;
struct C_efbb50_2;
struct C_efbb50_3;
struct C_efbb50 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efbb50();
};
struct C_efbb50_1 {
    void* m0;
    unsigned long m8;
};
struct C_efbb50_2 {
    void* m0;
    unsigned long m8;
};
struct C_efbb50_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cef69;
extern char data_16d445e;
extern char data_16de6c3;
void C_efbb50::f_efbb50() {
    C_efbb50_1 fr20;
    C_efbb50_2 fr10;
    C_efbb50_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16cef69;
    fr20.m8 = 21;
    fr10.m0 = &data_16d445e;
    fr10.m8 = 18;
    fr0.m0 = &data_16de6c3;
    fr0.m8 = 17;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efbc70 {
struct C_efbc70;
struct C_efbc70_1;
struct C_efbc70 {
    void sub_0efeb00();
    void sub_0f00390(void*);
    void f_efbc70();
};
struct C_efbc70_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16e381e;
void C_efbc70::f_efbc70() {
    C_efbc70_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16e381e;
    fr0.m8 = 23;
    sub_0f00390(&fr0);
}
}

namespace at_efbd40 {
struct C_efbd40;
struct C_efbd40_1;
struct C_efbd40_2;
struct C_efbd40_3;
struct C_efbd40 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efbd40();
};
struct C_efbd40_1 {
    void* m0;
    unsigned long m8;
};
struct C_efbd40_2 {
    void* m0;
    unsigned long m8;
};
struct C_efbd40_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cef53;
extern char data_16de6ae;
extern char data_16e5391;
void C_efbd40::f_efbd40() {
    C_efbd40_1 fr20;
    C_efbd40_2 fr10;
    C_efbd40_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16de6ae;
    fr20.m8 = 20;
    fr10.m0 = &data_16cef53;
    fr10.m8 = 21;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efbe60 {
struct C_efbe60;
struct C_efbe60_1;
struct C_efbe60_2;
struct C_efbe60_3;
struct C_efbe60 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efbe60();
};
struct C_efbe60_1 {
    void* m0;
    unsigned long m8;
};
struct C_efbe60_2 {
    void* m0;
    unsigned long m8;
};
struct C_efbe60_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16cd4be;
extern char data_16cef53;
extern char data_16e5391;
void C_efbe60::f_efbe60() {
    C_efbe60_1 fr20;
    C_efbe60_2 fr10;
    C_efbe60_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16cd4be;
    fr20.m8 = 18;
    fr10.m0 = &data_16cef53;
    fr10.m8 = 21;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efbf80 {
struct C_efbf80;
struct C_efbf80_1;
struct C_efbf80 {
    void sub_0efeb00();
    void sub_0efee50(void*, unsigned);
    void f_efbf80();
};
struct C_efbf80_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16bf8f3;
void C_efbf80::f_efbf80() {
    C_efbf80_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16bf8f3;
    fr0.m8 = 24;
    sub_0efee50(&fr0, 1);
}
}

namespace at_efc210 {
struct C_efc210;
struct C_efc210_1;
struct C_efc210 {
    void sub_0efeb00();
    void sub_0efee50(void*, unsigned);
    void f_efc210();
};
struct C_efc210_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16d778f;
void C_efc210::f_efc210() {
    C_efc210_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16d778f;
    fr0.m8 = 22;
    sub_0efee50(&fr0, 1);
}
}

namespace at_efc360 {
struct C_efc360;
struct C_efc360_1;
struct C_efc360 {
    void sub_0efeb00();
    void sub_0efee50(void*, unsigned);
    void f_efc360();
};
struct C_efc360_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16e00f6;
void C_efc360::f_efc360() {
    C_efc360_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16e00f6;
    fr0.m8 = 16;
    sub_0efee50(&fr0, 1);
}
}

namespace at_efc4b0 {
struct C_efc4b0;
struct C_efc4b0_1;
struct C_efc4b0_2;
struct C_efc4b0_3;
struct C_efc4b0 {
    void sub_0efeb00();
    void sub_0effca0(void*, void*, void*);
    void f_efc4b0();
};
struct C_efc4b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_efc4b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_efc4b0_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16c8472;
extern char data_16cbadf;
extern char data_16e5391;
void C_efc4b0::f_efc4b0() {
    C_efc4b0_1 fr20;
    C_efc4b0_2 fr10;
    C_efc4b0_3 fr0;
    sub_0efeb00();
    fr20.m0 = &data_16cbadf;
    fr20.m8 = 20;
    fr10.m0 = &data_16c8472;
    fr10.m8 = 22;
    fr0.m0 = &data_16e5391;
    fr0.m8 = 22;
    sub_0effca0(&fr20, &fr10, &fr0);
}
}

namespace at_efc5e0 {
struct C_efc5e0_0 {
    unsigned char m0;
};
void sub_0ce8540();
void sub_0efa150(unsigned long, unsigned);
extern C_efc5e0_0 data_1cbac8a;
void f_efc5e0(unsigned long x0) {
    unsigned long x8_3;
    unsigned x9_1;
    sub_0ce8540();
    unsigned long x8_2 = data_1cbac8a.m0;
    if ((unsigned)x8_2 != 2) {
        if ((unsigned)x8_2 == 0) {
            x8_3 = 4688;
            x9_1 = 3;
            *(unsigned char*)((char*)x0 + x8_3) = x9_1;
            sub_0efa150(x0 + 128, 5);
            return;
        }
        return;
    }
    x8_3 = 4688;
    x9_1 = 39;
    *(unsigned char*)((char*)x0 + x8_3) = x9_1;
    sub_0efa150(x0 + 128, 5);
}
}

namespace at_efc640 {
struct C_efc640;
struct C_efc640_1;
struct C_efc640_2;
struct C_efc640_3;
struct C_efc640_4;
struct C_efc640 {
    void sub_0efeb00();
    void sub_0eff0d0();
    void sub_0effa30(void*, void*);
    void f_efc640();
    char _0[0x1228];
    void* m1228;
    void* m1230;
    void* m1238;
    void* m1240;
    char _1248[0x4];
    unsigned m124c;
    char _1250[0x8];
    unsigned char m1258;
    unsigned char m1259;
};
struct C_efc640_1 {
    void* m0;
    unsigned long m8;
};
struct C_efc640_2 {
    void* m0;
    unsigned long m8;
};
struct C_efc640_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_efc640_4 {
    unsigned long m0;
};
void sub_0921160(unsigned long);
void sub_0921520(unsigned long);
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void sub_0ce8540();
extern char data_16d2a94;
extern char data_16d782b;
extern __attribute__((aligned(8))) C_efc640_3 data_1cbac60;
extern __attribute__((aligned(8))) C_efc640_4 data_1cc11c8;
extern Single<6432>* data_1cb9fb8;
void C_efc640::f_efc640() {
    C_efc640_1 fr10;
    C_efc640_2 fr0;
    sub_0efeb00();
    if (m1259 != 0) {
        sub_0ce8540();
        void* x8_3 = m1228;
        void* x9_1 = m1230;
        void* x8_801 = m1238;
        void* x11_1 = m1240;
        data_1cbac60.m10 = x8_801;
        data_1cbac60.m18 = x11_1;
        data_1cbac60.m0 = x8_3;
        data_1cbac60.m8 = x9_1;
    }
    fr10.m0 = &data_16d2a94;
    fr10.m8 = 23;
    fr0.m0 = &data_16d782b;
    fr0.m8 = 18;
    sub_0effa30(&fr10, &fr0);
    sub_0eff0d0();
    (void*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    unsigned long x20_1 = m124c;
    unsigned long x21_1 = data_1cc11c8.m0;
    sub_0ce8540();
    auto v_26_ = m1258;
    unsigned long x0_3 = (unsigned long)((unsigned long)((char*)x21_1 + x20_1 * 224));
    if (v_26_ != 0) {
        sub_0921520(x0_3);
    } else {
        sub_0921160(x0_3);
    }
}
}

namespace at_efca50 {
struct C_efca50;
struct C_efca50_1;
struct C_efca50 {
    void sub_0efeb00();
    void sub_0efee50(void*, unsigned);
    void sub_0eff0d0();
    void f_efca50();
};
struct C_efca50_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16ca19f;
void C_efca50::f_efca50() {
    C_efca50_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16ca19f;
    fr0.m8 = 17;
    sub_0efee50(&fr0, 0);
    sub_0eff0d0();
}
}

namespace at_efcab0 {
struct C_efcab0_8;
struct C_efcab0;
struct C_efcab0_1;
struct C_efcab0_2;
struct C_efcab0_3;
struct C_efcab0_4;
struct C_efcab0_5;
struct C_efcab0_6;
struct C_efcab0_7;
struct C_efcab0_9;
struct C_efcab0_10;
struct C_efcab0_8 {
    void sub_0efa150(unsigned);
};
struct C_efcab0 {
    void f_efcab0();
    char _0[0x80];
    C_efcab0_8 m80;
    char _81[0x11cf];
    unsigned char m1250;
    char _1251[0x1];
    unsigned char m1252;
};
struct C_efcab0_1 {
    unsigned short m0;
};
struct C_efcab0_2 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_efcab0_3 {
    char _0[0x628];
    C_efcab0_9* m628;
};
struct C_efcab0_4 {
    void sub_009d3b0();
};
struct C_efcab0_5 {
    unsigned char m0;
};
struct C_efcab0_6 {
    unsigned char m0;
};
struct C_efcab0_7 {
    C_efcab0_10* m0;
};
struct C_efcab0_9 {
    void sub_0df62d0();
};
struct C_efcab0_10 {
    char _0[0x50b4];
    C_efcab0_1 m50b4;
};
void sub_00001c0(void*, void*, void*);
void sub_0007370();
void sub_001bcf0();
void sub_009d220();
float sub_0ce8540();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16bf8e0;
extern char data_16d93c2;
extern char data_1b50000;
extern C_efcab0_4 data_1ca1d70;
extern C_efcab0_5 data_1cab240;
extern C_efcab0_6 data_1cbac89;
extern __attribute__((aligned(8))) C_efcab0_7 data_1cc11c8;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_efcab0::f_efcab0() {
    C_efcab0_1* x8_12;
    unsigned long x8_2;
    unsigned x9_3;
    C_efcab0_2 fr0;
    sub_0ce8540();
    x8_2 = data_1cbac89.m0;
    if ((unsigned)x8_2 != 2) {
        if ((unsigned)x8_2 == 0) {
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c18_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c18_)> c18{c18_, true};
                data_1ca1d70.sub_009d3b0();
                c18.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16d93c2;
            fr0.m8 = 20;
            fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
            m1250 = 30;
            m80.sub_0efa150(5);
            x8_12 = &data_1cc11c8.m0->m50b4;
            x9_3 = x8_12->m0;
            if (x9_3 != 65535) {
                x8_12->m0 = x9_3 + 1;
            }
            ((C_efcab0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m628->sub_0df62d0();
        }
    } else {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c19_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c19_)> c19{c19_, true};
            data_1ca1d70.sub_009d3b0();
            c19.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16bf8e0;
        fr0.m8 = 18;
        fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
        m1252 = 19;
        m1250 = 42;
        m80.sub_0efa150(5);
    }
}
}

namespace at_efcce0 {
struct C_efcce0;
struct C_efcce0_1;
struct C_efcce0 {
    void sub_0efeb00();
    void sub_0efeb80(void*);
    void sub_0efec20();
    void f_efcce0();
};
struct C_efcce0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c845c;
void C_efcce0::f_efcce0() {
    C_efcce0_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16c845c;
    fr0.m8 = 21;
    sub_0efeb80(&fr0);
    sub_0efec20();
}
}

namespace at_efd6c0 {
struct C_efd6c0;
struct C_efd6c0_1;
struct C_efd6c0 {
    void sub_0efeb00();
    void sub_0efeb80(void*);
    void sub_0efec20();
    void f_efd6c0();
};
struct C_efd6c0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16cd4a8;
void C_efd6c0::f_efd6c0() {
    C_efd6c0_1 fr0;
    sub_0efeb00();
    fr0.m0 = &data_16cd4a8;
    fr0.m8 = 21;
    sub_0efeb80(&fr0);
    sub_0efec20();
}
}

namespace at_efd710 {
struct C_efd710_3;
struct C_efd710;
struct C_efd710_1;
struct C_efd710_2;
struct C_efd710_3 {
    void sub_0efa150(unsigned);
};
struct C_efd710 {
    void f_efd710();
    char _0[0x80];
    C_efd710_3 m80;
    char _81[0x9ff];
    C_efd710_1* ma80;
    char _a88[0x7c8];
    unsigned char m1250;
};
struct C_efd710_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_efd710_2 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efd710_2 data_1cbac90;
void C_efd710::f_efd710() {
    C_efd710_1* x0_1 = ma80;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0ce8540();
        if (data_1cbac90.m0 != 0) {
            m1250 = 40;
            m80.sub_0efa150(5);
            return;
        }
        return;
    }
}
}

namespace at_efd7e0 {
struct C_efd7e0_3;
struct C_efd7e0;
struct C_efd7e0_1;
struct C_efd7e0_2;
struct C_efd7e0_3 {
    void sub_0efa150(unsigned);
};
struct C_efd7e0 {
    void f_efd7e0();
    char _0[0x80];
    C_efd7e0_3 m80;
    char _81[0x9ff];
    C_efd7e0_1* ma80;
    char _a88[0x7c8];
    unsigned char m1250;
};
struct C_efd7e0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_efd7e0_2 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efd7e0_2 data_1cbac90;
void C_efd7e0::f_efd7e0() {
    C_efd7e0_1* x0_1 = ma80;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0ce8540();
        if (data_1cbac90.m0 != 0) {
            m1250 = 9;
            m80.sub_0efa150(5);
            return;
        }
        return;
    }
}
}

namespace at_efd8b0 {
struct C_efd8b0_3;
struct C_efd8b0;
struct C_efd8b0_1;
struct C_efd8b0_2;
struct C_efd8b0_3 {
    void sub_0efa150(unsigned);
};
struct C_efd8b0 {
    void f_efd8b0();
    char _0[0x80];
    C_efd8b0_3 m80;
    char _81[0x9ff];
    C_efd8b0_1* ma80;
    char _a88[0x7c8];
    unsigned char m1250;
};
struct C_efd8b0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_efd8b0_2 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efd8b0_2 data_1cbac90;
void C_efd8b0::f_efd8b0() {
    C_efd8b0_1* x0_1 = ma80;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0ce8540();
        if (data_1cbac90.m0 != 0) {
            m1250 = 7;
            m80.sub_0efa150(5);
            return;
        }
        return;
    }
}
}

namespace at_efd940 {
struct C_efd940_2;
struct C_efd940;
struct C_efd940_1;
struct C_efd940_2 {
    void sub_0efa150(unsigned);
};
struct C_efd940 {
    void f_efd940();
    char _0[0x80];
    C_efd940_2 m80;
};
struct C_efd940_1 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efd940_1 data_1cb9fdd;
void C_efd940::f_efd940() {
    sub_0ce8540();
    unsigned long x8_2 = data_1cb9fdd.m0;
    if ((unsigned)x8_2 != 5) {
        if ((unsigned)x8_2 == 9) {
            m80.sub_0efa150(39);
            return;
        }
        return;
    }
    m80.sub_0efa150(40);
}
}

namespace at_efd9b0 {
struct C_efd9b0_2;
struct C_efd9b0;
struct C_efd9b0_1;
struct C_efd9b0_2 {
    void sub_0efa150(unsigned);
};
struct C_efd9b0 {
    void f_efd9b0();
    char _0[0x80];
    C_efd9b0_2 m80;
    char _81[0x11cf];
    unsigned char m1250;
};
struct C_efd9b0_1 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efd9b0_1 data_1cb9fdd;
void C_efd9b0::f_efd9b0() {
    sub_0ce8540();
    if (data_1cb9fdd.m0 == 5) {
        m80.sub_0efa150(m1250);
        return;
    }
}
}

namespace at_efda20 {
struct C_efda20_1;
struct C_efda20;
struct C_efda20_1 {
    void sub_0efa150(unsigned);
};
struct C_efda20 {
    void f_efda20();
    char _0[0x80];
    C_efda20_1 m80;
    char _81[0x11cf];
    unsigned char m1250;
};
void sub_0ce8540();
void C_efda20::f_efda20() {
    sub_0ce8540();
    m1250 = 3;
    m80.sub_0efa150(37);
}
}

namespace at_efdf40 {
struct C_efdf40_0 {
    unsigned char m0;
};
void sub_09214a0();
void sub_0ce8540();
extern C_efdf40_0 data_1cb9fdd;
void f_efdf40() {
    sub_0ce8540();
    unsigned long x8_2 = data_1cb9fdd.m0;
    if (!((unsigned)x8_2 != 9 && (unsigned)x8_2 != 6)) {
        sub_09214a0();
        return;
    }
}
}

namespace at_efdf70 {
struct C_efdf70_2;
struct C_efdf70;
struct C_efdf70_1;
struct C_efdf70_2 {
    void sub_0efa150(unsigned);
};
struct C_efdf70 {
    void f_efdf70();
    char _0[0x80];
    C_efdf70_2 m80;
};
struct C_efdf70_1 {
    unsigned char m0;
};
void sub_0ce8540();
extern C_efdf70_1 data_1cb9fdd;
void C_efdf70::f_efdf70() {
    sub_0ce8540();
    if (data_1cb9fdd.m0 == 5) {
        m80.sub_0efa150(40);
        return;
    }
}
}

namespace at_efdfe0 {
struct C_efdfe0_8;
struct C_efdfe0;
struct C_efdfe0_1;
struct C_efdfe0_9;
struct C_efdfe0_2;
struct C_efdfe0_3;
struct C_efdfe0_4;
struct C_efdfe0_5;
struct C_efdfe0_6;
struct C_efdfe0_7;
struct C_efdfe0_8 {
    void sub_0efa150(unsigned);
};
struct C_efdfe0 {
    void f_efdfe0();
    char _0[0x80];
    C_efdfe0_8 m80;
    char _81[0x11d5];
    unsigned char m1256;
};
struct C_efdfe0_1 {
    void sub_0ecaf20();
};
struct C_efdfe0_9 {
    void sub_0f20df0(unsigned);
};
struct C_efdfe0_2 {
    char _0[0x1e0];
    C_efdfe0_9 m1e0;
    char _1e1[0xc];
    unsigned char m1ed;
};
struct C_efdfe0_3 {
    void sub_0efe490();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_efdfe0_2* m18;
    C_efdfe0_1* m20;
};
struct C_efdfe0_4 {
    void sub_0ecc6e0();
};
struct C_efdfe0_5 {
    unsigned char m0;
};
struct C_efdfe0_6 {
    void sub_091f1b0();
};
struct C_efdfe0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ce8540();
void sub_0ec04b0();
extern char data_1b50000;
extern char data_1c2b068;
extern C_efdfe0_4 data_1c971c0;
extern C_efdfe0_5 data_1cab1d8;
extern C_efdfe0_6 data_1cb9fc0;
extern C_efdfe0_7 data_1cb9fdd;
void C_efdfe0::f_efdfe0() {
    C_efdfe0_1* x19_2;
    C_efdfe0_2* x8_7;
    C_efdfe0_3 fr8;
    sub_0ce8540();
    if (data_1cb9fdd.m0 == 25) {
        data_1cb9fc0.sub_091f1b0();
        m1256 = 1;
        m80.sub_0efa150(0);
        if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c6_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c6_)> c6{c6_, true};
            data_1c971c0.sub_0ecc6e0();
            c6.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        fr8.sub_0efe490();
        x8_7 = fr8.m18;
        x19_2 = fr8.m20;
        if (x8_7) {
            if (x19_2) {
                ((Owner*)x19_2)->__add_shared();
            }
            if (x8_7->m1ed == 4) {
                x8_7->m1e0.sub_0f20df0(7);
            }
            x19_2->sub_0ecaf20();
        }
        fr8.m0 = &data_1c2b068;
        x19_2->sub_0ecaf20();
        if (fr8.m10 != 0) {
            fr8.m8->unlock();
        }
    }
}
}

namespace at_efe450 {
struct C_efe450_2;
struct C_efe450;
struct C_efe450_1;
struct C_efe450_2 {
    void sub_0efa150(unsigned);
};
struct C_efe450 {
    void f_efe450();
    char _0[0x80];
    C_efe450_2 m80;
    char _81[0x11d1];
    unsigned char m1252;
};
struct C_efe450_1 {
    unsigned m0;
};
void sub_0ce8540();
void lib__ZN2nn3err9ShowErrorENS_6ResultE(unsigned) __asm__("_ZN2nn3err9ShowErrorENS_6ResultE");
extern C_efe450_1 data_1cbac8c;
void C_efe450::f_efe450() {
    sub_0ce8540();
    lib__ZN2nn3err9ShowErrorENS_6ResultE(data_1cbac8c.m0);
    m80.sub_0efa150(m1252);
}
}

namespace at_efe6f0 {
struct C_efe6f0;
struct C_efe6f0_1;
struct C_efe6f0 {
    void f_efe6f0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_efe6f0_1* m20;
};
struct C_efe6f0_1 {
    void sub_0ecaf20();
};
extern char data_1c2b068;
void C_efe6f0::f_efe6f0() {
    m0 = &data_1c2b068;
    m20->sub_0ecaf20();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_efe740 {
struct C_efe740;
struct C_efe740_1;
struct C_efe740 {
    void f_efe740();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_efe740_1* m20;
};
struct C_efe740_1 {
    void sub_0ecaf20();
};
extern char data_1c2b068;
void C_efe740::f_efe740() {
    m0 = &data_1c2b068;
    m20->sub_0ecaf20();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_efe9d0 {
struct C_efe9d0;
struct C_efe9d0_1;
struct C_efe9d0_2;
struct C_efe9d0_3;
struct C_efe9d0_4;
struct C_efe9d0_5;
struct C_efe9d0 {
    void f_efe9d0();
    char _0[0x18];
    void* m18;
};
struct C_efe9d0_1 {
    void sub_0f2ac00(void*);
};
struct C_efe9d0_2 {
    void sub_0ecaf20() noexcept;
};
struct C_efe9d0_3 {
    void sub_0efe490();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_efe9d0_1* m18;
    C_efe9d0_2* m20;
};
struct C_efe9d0_4 {
    void sub_0ecc6e0();
};
struct C_efe9d0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c2b068;
extern C_efe9d0_4 data_1c971c0;
extern C_efe9d0_5 data_1cab1d8;
void C_efe9d0::f_efe9d0() {
    C_efe9d0_1* x0_2;
    C_efe9d0_2* x19_1;
    void* x20_1;
    C_efe9d0_3 fr8;
    x20_1 = m18;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c12_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        data_1c971c0.sub_0ecc6e0();
        c12.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_0efe490();
    x0_2 = fr8.m18;
    x19_1 = fr8.m20;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    {
    auto c11_ = [&]() INLINE {
        x19_1->sub_0ecaf20();
        fr8.m0 = &data_1c2b068;
        x19_1->sub_0ecaf20();
        if (fr8.m10 == 0) {
            return;
        }
        fr8.m8->unlock();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_2->sub_0f2ac00(((char*)x20_1 + 4096));
    c11.on = false;
    }
    x19_1->sub_0ecaf20();
    fr8.m0 = &data_1c2b068;
    x19_1->sub_0ecaf20();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_efeb00 {
struct C_efeb00;
struct C_efeb00_1;
struct C_efeb00_2;
struct C_efeb00_3;
struct C_efeb00_4;
struct C_efeb00 {
    void f_efeb00();
    char _0[0xa50];
    C_efeb00_1* ma50;
    char _a58[0x10];
    C_efeb00_2* ma68;
    char _a70[0x10];
    C_efeb00_3* ma80;
    char _a88[0x10];
    C_efeb00_4* ma98;
    char _aa0[0x7a8];
    unsigned m1248;
};
struct C_efeb00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efeb00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efeb00_3 {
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
struct C_efeb00_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_efeb00::f_efeb00() {
    m1248 = 0;
    ma80->v4(1);
    ma80->v24(1.0f);
    ma50->v4(0);
    ma68->v4(0);
    ma98->v4(0);
}
}

namespace at_efeb80 {
struct C_efeb80_6;
struct C_efeb80;
struct C_efeb80_1;
struct C_efeb80_2;
struct C_efeb80_3;
struct C_efeb80_4;
struct C_efeb80_5;
struct C_efeb80_6 {
    void sub_0f8c980(unsigned);
};
struct C_efeb80 {
    void f_efeb80(unsigned long x1);
    char _0[0xab0];
    C_efeb80_1* mab0;
    char _ab8[0x10];
    C_efeb80_2* mac8;
    char _ad0[0x10];
    C_efeb80_3* mae0;
    char _ae8[0x10];
    C_efeb80_4* maf8;
    char _b00[0x10];
    C_efeb80_5* mb10;
    char _b18[0x5e0];
    C_efeb80_6 m10f8;
};
struct C_efeb80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efeb80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efeb80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efeb80_4 {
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
struct C_efeb80_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_efeb80::f_efeb80(unsigned long x1) {
    m10f8.sub_0f8c980((unsigned)x1);
    maf8->v4(1);
    maf8->v24(1.0f);
    mab0->v4(0);
    mac8->v4(0);
    mae0->v4(0);
    mb10->v4(0);
}
}

namespace at_efedc0 {
struct C_efedc0_0;
struct C_efedc0_1;
struct C_efedc0_0 {
    char _0[0x610];
    C_efedc0_1* m610;
};
struct C_efedc0_1 {
    float sub_0df59f0() noexcept;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
float f_efedc0() {
    return ((C_efedc0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m610->sub_0df59f0();
}
}

namespace at_eff270 {
struct C_eff270_1;
struct C_eff270_0;
struct C_eff270_1 {
};
struct C_eff270_0 {
    void* m0;
    C_eff270_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void sub_0eff4a0(void*, void*);
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c2b0c8;
extern char data_1c2b0f8;
extern char data_1c2b148;
void f_eff270(C_eff270_0* x0, void* x1) {
    x0->m58 = ((char*)&data_1c2b148 + 40);
    x0->m0 = &data_1c2b148;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(nullptr);
    cw.on = false;
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
    x0->m0 = &data_1c2b0f8;
    x0->m58 = ((char*)&data_1c2b0f8 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c2b0c8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0eff4a0(&x0->m8, x1);
    c6.on = false;
    }
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x0->m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c2b0c8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(&x0->m8);
    c7.on = false;
    }
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
}
}

namespace at_eff350 {
struct C_eff350_1;
struct C_eff350;
struct C_eff350_1 {
};
struct C_eff350 {
    void f_eff350() noexcept;
    void* m0;
    C_eff350_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern char data_1c2b0c8;
extern char data_1c2b0f8;
void C_eff350::f_eff350() noexcept {
    m0 = &data_1c2b0f8;
    m58 = ((char*)&data_1c2b0f8 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2b0c8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c2b0c8);
}
}

namespace at_eff4a0 {
struct C_eff4a0;
struct C_eff4a0_1;
struct C_eff4a0 {
    void f_eff4a0(C_eff4a0_1* x1);
    void* m0;
    char _8[0x8];
    unsigned long m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    unsigned long m30;
    void* m38;
    unsigned char m40;
    char _41[0x7];
    C_eff4a0_1* m48;
};
struct C_eff4a0_1 {
    char _0[0x1ff];
    unsigned char m1ff;
    unsigned long m200;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
extern char data_1c2b190;
void C_eff4a0::f_eff4a0(C_eff4a0_1* x1) {
    unsigned long x21_1 = (unsigned long)((unsigned long)((char*)x1 + x1->m200));
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    m40 = 1;
    x1->m1ff = 0;
    m20 = &x1->m1ff;
    m28 = x21_1;
    m48 = x1;
    m30 = x21_1;
    m38 = &x1->m1ff;
    m0 = &data_1c2b190;
    m10 = x21_1;
    m18 = x21_1;
}
}

namespace at_eff530 {
struct C_eff530;
struct C_eff530_1;
struct C_eff530_2;
struct C_eff530 {
    unsigned f_eff530();
    char _0[0x30];
    C_eff530_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_eff530_2* m48;
};
struct C_eff530_1 {
    unsigned char m0;
};
struct C_eff530_2 {
    char _0[0x200];
    void* m200;
};
unsigned C_eff530::f_eff530() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_eff530_1* x8_3 = m30;
    C_eff530_2* x9_1 = m48;
    x9_1->m200 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_eff560 {
struct C_eff560_0;
struct C_eff560_1;
struct C_eff560_2;
struct C_eff560_0 {
    char _0[0x200];
    void* m200;
};
struct C_eff560_1 {
    C_eff560_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_eff560_0* m48;
};
struct C_eff560_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_eff560(C_eff560_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_eff560_0* x9_1 = x0->m48;
    x9_1->m200 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_effa30 {
struct C_effa30_11;
struct C_effa30_13;
struct C_effa30_14;
struct C_effa30_15;
struct C_effa30;
struct C_effa30_1;
struct C_effa30_2;
struct C_effa30_3;
struct C_effa30_4;
struct C_effa30_5;
struct C_effa30_6;
struct C_effa30_7;
struct C_effa30_8;
struct C_effa30_9;
struct C_effa30_10;
struct C_effa30_12;
struct C_effa30_16;
struct C_effa30_17;
struct C_effa30_18;
struct C_effa30_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effa30_16* v9();
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_effa30_13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effa30_17* v9();
    void sub_0f39d80();
};
struct C_effa30_14 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effa30_18* v9();
    void sub_0f39d80();
};
struct C_effa30_15 {
    void sub_0f8c980(void*);
};
struct C_effa30 {
    void f_effa30(void* x1, void* x2);
    char _0[0xab0];
    C_effa30_2* mab0;
    char _ab8[0x10];
    C_effa30_3* mac8;
    char _ad0[0x10];
    C_effa30_4* mae0;
    char _ae8[0x10];
    C_effa30_5* maf8;
    char _b00[0x10];
    C_effa30_1* mb10;
    char _b18[0x200];
    C_effa30_11 md18;
    char _d20[0xe0];
    C_effa30_12* me00;
    C_effa30_13 me08;
    char _e10[0xe8];
    C_effa30_14 mef8;
    char _f00[0x1f8];
    C_effa30_15 m10f8;
};
struct C_effa30_1 {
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
struct C_effa30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effa30_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effa30_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effa30_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effa30_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effa30_7 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effa30_8 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effa30_9 {
    void sub_0903250(unsigned long, void*);
    void* m0;
    Owner* m8;
    char _10[0x8];
};
struct C_effa30_10 {
    unsigned long m0;
};
struct C_effa30_12 {
    void sub_0f39e60(void*);
};
struct C_effa30_16 {
    char _0[0x18];
    C_effa30_6* m18;
};
struct C_effa30_17 {
    char _0[0x18];
    C_effa30_7* m18;
};
struct C_effa30_18 {
    char _0[0x18];
    C_effa30_8* m18;
};
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
extern __attribute__((aligned(8))) C_effa30_10 data_1cb2db8;
void C_effa30::f_effa30(void* x1, void* x2) {
    C_effa30_1* x0_16;
    C_effa30_1* x0_17;
    C_effa30_2* x0_18;
    C_effa30_3* x0_19;
    C_effa30_4* x0_20;
    C_effa30_5* x0_21;
    unsigned long x0_25;
    Owner* x20_2;
    unsigned long x22_2;
    unsigned long x23_3;
    C_effa30_6* x8_12;
    C_effa30_6* x8_3;
    C_effa30_7* x8_6;
    C_effa30_8* x8_9;
    C_effa30_9 fr8;
    md18.sub_0f39d80();
    x8_3 = itself(md18).v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
    me08.sub_0f39d80();
    x8_6 = itself(me08).v9()->m18;
    x8_6->m58 = x8_6->m58 & 254;
    mef8.sub_0f39d80();
    x8_9 = itself(mef8).v9()->m18;
    x8_9->m58 = x8_9->m58 & 254;
    x8_12 = itself(md18).v9()->m18;
    x8_12->m58 = x8_12->m58 | 1;
    md18.sub_0f39d10();
    x22_2 = data_1cb2db8.m0;
    if (x22_2 == 0) {
        x0_25 = (unsigned long)::operator new(88);
        x22_2 = x0_25;
        {
        auto c11_ = [&]() INLINE {
            ::operator delete((void*)x22_2);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0901310((unsigned)x0_25);
        c11.on = false;
        }
        x23_3 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x22_2;
        if (x23_3 != 0) {
            sub_0900a10(x23_3);
            ::operator delete((void*)x23_3);
            x22_2 = data_1cb2db8.m0;
        }
    }
    m10f8.sub_0f8c980(x1);
    fr8.sub_0903250(x22_2, x2);
    if (fr8.m0) {
        {
        auto c10_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        me00->sub_0f39e60(&fr8);
        c10.on = false;
        }
    }
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_16 = mb10;
    x0_16->v4(1);
    x0_17 = mb10;
    x0_17->v24(1.0f);
    x0_18 = mab0;
    x0_18->v4(0);
    x0_19 = mac8;
    x0_19->v4(0);
    x0_20 = mae0;
    x0_20->v4(0);
    x0_21 = maf8;
    x0_21->v4(0);
}
}

namespace at_effca0 {
struct C_effca0_11;
struct C_effca0_13;
struct C_effca0_15;
struct C_effca0_16;
struct C_effca0;
struct C_effca0_1;
struct C_effca0_2;
struct C_effca0_3;
struct C_effca0_4;
struct C_effca0_5;
struct C_effca0_6;
struct C_effca0_7;
struct C_effca0_8;
struct C_effca0_9;
struct C_effca0_10;
struct C_effca0_12;
struct C_effca0_14;
struct C_effca0_17;
struct C_effca0_18;
struct C_effca0_19;
struct C_effca0_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effca0_17* v9();
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_effca0_13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effca0_18* v9();
    void sub_0f39d80();
};
struct C_effca0_15 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_effca0_19* v9();
    void sub_0f39d80();
};
struct C_effca0_16 {
    void sub_0f8c980(void*);
};
struct C_effca0 {
    void f_effca0(void* x1, void* x2, void* x3);
    char _0[0xab0];
    C_effca0_2* mab0;
    char _ab8[0x10];
    C_effca0_1* mac8;
    char _ad0[0x10];
    C_effca0_3* mae0;
    char _ae8[0x10];
    C_effca0_4* maf8;
    char _b00[0x10];
    C_effca0_5* mb10;
    char _b18[0x200];
    C_effca0_11 md18;
    char _d20[0xe0];
    C_effca0_12* me00;
    C_effca0_13 me08;
    char _e10[0xe0];
    C_effca0_14* mef0;
    C_effca0_15 mef8;
    char _f00[0x1e0];
    C_effca0_16 m10e0;
};
struct C_effca0_1 {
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
struct C_effca0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effca0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effca0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effca0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_effca0_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effca0_7 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effca0_8 {
    char _0[0x58];
    unsigned char m58;
};
struct C_effca0_9 {
    void sub_0903250(unsigned long, void*);
    void* m0;
    Owner* m8;
    char _10[0x8];
};
struct C_effca0_10 {
    unsigned long m0;
};
struct C_effca0_12 {
    void sub_0f39e60(void*);
};
struct C_effca0_14 {
    void sub_0f39e60(void*);
};
struct C_effca0_17 {
    char _0[0x18];
    C_effca0_6* m18;
};
struct C_effca0_18 {
    char _0[0x18];
    C_effca0_7* m18;
};
struct C_effca0_19 {
    char _0[0x18];
    C_effca0_8* m18;
};
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
extern __attribute__((aligned(8))) C_effca0_10 data_1cb2db8;
void C_effca0::f_effca0(void* x1, void* x2, void* x3) {
    C_effca0_1* x0_20;
    C_effca0_1* x0_21;
    C_effca0_2* x0_22;
    C_effca0_3* x0_23;
    C_effca0_4* x0_24;
    C_effca0_5* x0_25;
    unsigned long x0_31;
    Owner* x20_2;
    Owner* x21_2;
    unsigned long x23_2;
    unsigned long x24_2;
    C_effca0_6* x8_12;
    C_effca0_7* x8_15;
    C_effca0_6* x8_3;
    C_effca0_7* x8_6;
    C_effca0_8* x8_9;
    C_effca0_9 fr8;
    md18.sub_0f39d80();
    x8_3 = itself(md18).v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
    me08.sub_0f39d80();
    x8_6 = itself(me08).v9()->m18;
    x8_6->m58 = x8_6->m58 & 254;
    mef8.sub_0f39d80();
    x8_9 = itself(mef8).v9()->m18;
    x8_9->m58 = x8_9->m58 & 254;
    x8_12 = itself(md18).v9()->m18;
    x8_12->m58 = x8_12->m58 | 1;
    md18.sub_0f39d10();
    x8_15 = itself(me08).v9()->m18;
    x8_15->m58 = x8_15->m58 | 1;
    x23_2 = data_1cb2db8.m0;
    if (x23_2 == 0) {
        x0_31 = (unsigned long)::operator new(88);
        x23_2 = x0_31;
        {
        auto c18_ = [&]() INLINE {
            ::operator delete((void*)x23_2);
        };
        Guard<decltype(c18_)> c18{c18_, true};
        sub_0901310((unsigned)x0_31);
        c18.on = false;
        }
        x24_2 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x23_2;
        if (x24_2 != 0) {
            sub_0900a10(x24_2);
            ::operator delete((void*)x24_2);
            x23_2 = data_1cb2db8.m0;
        }
    }
    m10e0.sub_0f8c980(x1);
    fr8.sub_0903250(x23_2, x2);
    if (fr8.m0) {
        {
        auto c16_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c16_)> c16{c16_, true};
        me00->sub_0f39e60(&fr8);
        c16.on = false;
        }
    }
    x21_2 = fr8.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr8.sub_0903250(x23_2, x3);
    if (fr8.m0) {
        {
        auto c17_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c17_)> c17{c17_, true};
        mef0->sub_0f39e60(&fr8);
        c17.on = false;
        }
    }
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_20 = mac8;
    x0_20->v4(1);
    x0_21 = mac8;
    x0_21->v24(1.0f);
    x0_22 = mab0;
    x0_22->v4(0);
    x0_23 = mae0;
    x0_23->v4(0);
    x0_24 = maf8;
    x0_24->v4(0);
    x0_25 = mb10;
    x0_25->v4(0);
}
}

namespace at_efffc0 {
struct C_efffc0_11;
struct C_efffc0_13;
struct C_efffc0_15;
struct C_efffc0_17;
struct C_efffc0;
struct C_efffc0_1;
struct C_efffc0_2;
struct C_efffc0_3;
struct C_efffc0_4;
struct C_efffc0_5;
struct C_efffc0_6;
struct C_efffc0_7;
struct C_efffc0_8;
struct C_efffc0_9;
struct C_efffc0_10;
struct C_efffc0_12;
struct C_efffc0_14;
struct C_efffc0_16;
struct C_efffc0_18;
struct C_efffc0_19;
struct C_efffc0_20;
struct C_efffc0_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_efffc0_18* v9();
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_efffc0_13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_efffc0_19* v9();
    void sub_0f39d80();
};
struct C_efffc0_15 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_efffc0_20* v9();
    void sub_0f39d80();
};
struct C_efffc0_17 {
    void sub_0f8c980(void*);
};
struct C_efffc0 {
    void f_efffc0(void* x1, void* x2, void* x3, void* x4);
    char _0[0xab0];
    C_efffc0_2* mab0;
    char _ab8[0x10];
    C_efffc0_3* mac8;
    char _ad0[0x10];
    C_efffc0_1* mae0;
    char _ae8[0x10];
    C_efffc0_4* maf8;
    char _b00[0x10];
    C_efffc0_5* mb10;
    char _b18[0x200];
    C_efffc0_11 md18;
    char _d20[0xe0];
    C_efffc0_12* me00;
    C_efffc0_13 me08;
    char _e10[0xe0];
    C_efffc0_14* mef0;
    C_efffc0_15 mef8;
    char _f00[0xe0];
    C_efffc0_16* mfe0;
    char _fe8[0xf8];
    C_efffc0_17 m10e0;
};
struct C_efffc0_1 {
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
struct C_efffc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efffc0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efffc0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efffc0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_efffc0_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_efffc0_7 {
    char _0[0x58];
    unsigned char m58;
};
struct C_efffc0_8 {
    char _0[0x58];
    unsigned char m58;
};
struct C_efffc0_9 {
    void sub_0903250(unsigned long, void*);
    void* m0;
    Owner* m8;
    char _10[0x8];
};
struct C_efffc0_10 {
    unsigned long m0;
};
struct C_efffc0_12 {
    void sub_0f39e60(void*);
};
struct C_efffc0_14 {
    void sub_0f39e60(void*);
};
struct C_efffc0_16 {
    void sub_0f39e60(void*);
};
struct C_efffc0_18 {
    char _0[0x18];
    C_efffc0_6* m18;
};
struct C_efffc0_19 {
    char _0[0x18];
    C_efffc0_7* m18;
};
struct C_efffc0_20 {
    char _0[0x18];
    C_efffc0_8* m18;
};
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
extern __attribute__((aligned(8))) C_efffc0_10 data_1cb2db8;
void C_efffc0::f_efffc0(void* x1, void* x2, void* x3, void* x4) {
    C_efffc0_1* x0_24;
    C_efffc0_1* x0_25;
    C_efffc0_2* x0_26;
    C_efffc0_3* x0_27;
    C_efffc0_4* x0_28;
    C_efffc0_5* x0_29;
    unsigned long x0_37;
    Owner* x20_2;
    Owner* x21_2;
    Owner* x22_2;
    unsigned long x23_2;
    unsigned long x25_2;
    C_efffc0_6* x8_12;
    C_efffc0_7* x8_15;
    C_efffc0_8* x8_18;
    C_efffc0_6* x8_3;
    C_efffc0_7* x8_6;
    C_efffc0_8* x8_9;
    C_efffc0_9 fr8;
    md18.sub_0f39d80();
    x8_3 = itself(md18).v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
    me08.sub_0f39d80();
    x8_6 = itself(me08).v9()->m18;
    x8_6->m58 = x8_6->m58 & 254;
    mef8.sub_0f39d80();
    x8_9 = itself(mef8).v9()->m18;
    x8_9->m58 = x8_9->m58 & 254;
    x8_12 = itself(md18).v9()->m18;
    x8_12->m58 = x8_12->m58 | 1;
    md18.sub_0f39d10();
    x8_15 = itself(me08).v9()->m18;
    x8_15->m58 = x8_15->m58 | 1;
    x8_18 = itself(mef8).v9()->m18;
    x8_18->m58 = x8_18->m58 | 1;
    x23_2 = data_1cb2db8.m0;
    if (x23_2 == 0) {
        x0_37 = (unsigned long)::operator new(88);
        x23_2 = x0_37;
        {
        auto c25_ = [&]() INLINE {
            ::operator delete((void*)x23_2);
        };
        Guard<decltype(c25_)> c25{c25_, true};
        sub_0901310((unsigned)x0_37);
        c25.on = false;
        }
        x25_2 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x23_2;
        if (x25_2 != 0) {
            sub_0900a10(x25_2);
            ::operator delete((void*)x25_2);
            x23_2 = data_1cb2db8.m0;
        }
    }
    m10e0.sub_0f8c980(x1);
    fr8.sub_0903250(x23_2, x2);
    if (fr8.m0) {
        {
        auto c22_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c22_)> c22{c22_, true};
        me00->sub_0f39e60(&fr8);
        c22.on = false;
        }
    }
    x22_2 = fr8.m8;
    if (x22_2) {
        x22_2->__release_shared();
    }
    fr8.sub_0903250(x23_2, x3);
    if (fr8.m0) {
        {
        auto c23_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c23_)> c23{c23_, true};
        mef0->sub_0f39e60(&fr8);
        c23.on = false;
        }
    }
    x21_2 = fr8.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr8.sub_0903250(x23_2, x4);
    if (fr8.m0) {
        {
        auto c24_ = [&]() INLINE {
            Owner* x20_3e = fr8.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c24_)> c24{c24_, true};
        mfe0->sub_0f39e60(&fr8);
        c24.on = false;
        }
    }
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_24 = mae0;
    x0_24->v4(1);
    x0_25 = mae0;
    x0_25->v24(1.0f);
    x0_26 = mab0;
    x0_26->v4(0);
    x0_27 = mac8;
    x0_27->v4(0);
    x0_28 = maf8;
    x0_28->v4(0);
    x0_29 = mb10;
    x0_29->v4(0);
}
}

}
// family 0x0ef1190 _ZN3per9at_ef11908C_ef11908f_ef1190Ev
// family 0x0ef13d0 _ZN3per9at_ef13d08C_ef13d08f_ef13d0Ev
// family 0x0ef15a0 _ZN3per9at_ef15a08C_ef15a08f_ef15a0Ev
// family 0x0ef1750 _ZN3per9at_ef17508C_ef17508f_ef1750Ev
// family 0x0ef1b80 _ZN3per9at_ef1b808C_ef1b808f_ef1b80Ev
// family 0x0ef1b90 _ZN3per9at_ef1b908C_ef1b908f_ef1b90Ev
// family 0x0ef1c60 _ZN3per9at_ef1c608C_ef1c608f_ef1c60Ev
// family 0x0ef22c0 _ZN3per9at_ef22c08C_ef22c08f_ef22c0Ev
// family 0x0ef2bd0 _ZN3per9at_ef2bd08f_ef2bd0EPNS0_10C_ef2bd0_1E
// family 0x0ef2bf0 _ZN3per9at_ef2bf08f_ef2bf0EPNS0_10C_ef2bf0_1E
// family 0x0ef2c60 _ZN3per9at_ef2c608C_ef2c608f_ef2c60Ej
// family 0x0ef2f50 _ZN3per9at_ef2f508C_ef2f508f_ef2f50Ev
// family 0x0ef31f0 _ZN3per9at_ef31f08C_ef31f08f_ef31f0Ev
// family 0x0ef3350 _ZN3per9at_ef33508C_ef33508f_ef3350Ev
// family 0x0ef3390 _ZN3per9at_ef33908C_ef33908f_ef3390Ev
// family 0x0ef3410 _ZN3per9at_ef34108C_ef34108f_ef3410Ev
// family 0x0ef34c0 _ZN3per9at_ef34c08C_ef34c08f_ef34c0Ev
// family 0x0ef56e0 _ZN3per9at_ef56e08C_ef56e08f_ef56e0Ev
// family 0x0ef5770 _ZN3per9at_ef57708C_ef57708f_ef5770EPNS0_10C_ef5770_1E
// family 0x0ef58b0 _ZN3per9at_ef58b08C_ef58b08f_ef58b0Ev
// family 0x0ef58e0 _ZN3per9at_ef58e08f_ef58e0EPNS0_10C_ef58e0_1E
// family 0x0ef59a0 _ZN3per9at_ef59a08f_ef59a0EPvS1_S1_S1_
// family 0x0ef5ab0 _ZN3per9at_ef5ab08C_ef5ab08f_ef5ab0Ev
// family 0x0ef5ac0 _ZN3per9at_ef5ac08C_ef5ac08f_ef5ac0Ev
// family 0x0ef70e0 _ZN3per9at_ef70e08C_ef70e08f_ef70e0Ev
// family 0x0ef7340 _ZN3per9at_ef73408C_ef73408f_ef7340EPNS0_10C_ef7340_3EPNS0_10C_ef7340_4Ej
// family 0x0ef7830 _ZN3per9at_ef78308C_ef78308f_ef7830Ev
// family 0x0ef7890 _ZN3per9at_ef78908C_ef78908f_ef7890Ev
// family 0x0ef7980 _ZN3per9at_ef79808C_ef79808f_ef7980Ev
// family 0x0ef79f0 _ZN3per9at_ef79f08C_ef79f08f_ef79f0Ev
// family 0x0ef7a60 _ZN3per9at_ef7a608C_ef7a608f_ef7a60EPvS2_S2_
// family 0x0ef7aa0 _ZN3per9at_ef7aa08C_ef7aa08f_ef7aa0EPvS2_S2_PNS0_10C_ef7aa0_2E
// family 0x0ef8070 _ZN3per9at_ef80708f_ef8070EPNS0_10C_ef8070_1Ej
// family 0x0ef8100 _ZN3per9at_ef81008C_ef81008f_ef8100EPNS0_10C_ef8100_3EPvS4_S4_
// family 0x0ef85b0 _ZN3per9at_ef85b08C_ef85b08f_ef85b0Ejf
// family 0x0efa030 _ZN3per9at_efa0308C_efa0308f_efa030Ev
// family 0x0efa530 _ZN3per9at_efa5308C_efa5308f_efa530Ev
// family 0x0efa580 _ZN3per9at_efa5808C_efa5808f_efa580Ev
// family 0x0efa5c0 _ZN3per9at_efa5c08f_efa5c0Ev
// family 0x0efa980 _ZN3per9at_efa9808C_efa9808f_efa980Ev
// family 0x0efab50 _ZN3per9at_efab508C_efab508f_efab50Ev
// family 0x0efabc0 _ZN3per9at_efabc08C_efabc08f_efabc0Ev
// family 0x0efaf30 _ZN3per9at_efaf308C_efaf308f_efaf30Ev
// family 0x0efb050 _ZN3per9at_efb0508C_efb0508f_efb050Ev
// family 0x0efb160 _ZN3per9at_efb1608C_efb1608f_efb160Ev
// family 0x0efb510 _ZN3per9at_efb5108C_efb5108f_efb510Ev
// family 0x0efb780 _ZN3per9at_efb7808C_efb7808f_efb780Ev
// family 0x0efbb50 _ZN3per9at_efbb508C_efbb508f_efbb50Ev
// family 0x0efbc70 _ZN3per9at_efbc708C_efbc708f_efbc70Ev
// family 0x0efbd40 _ZN3per9at_efbd408C_efbd408f_efbd40Ev
// family 0x0efbe60 _ZN3per9at_efbe608C_efbe608f_efbe60Ev
// family 0x0efbf80 _ZN3per9at_efbf808C_efbf808f_efbf80Ev
// family 0x0efc210 _ZN3per9at_efc2108C_efc2108f_efc210Ev
// family 0x0efc360 _ZN3per9at_efc3608C_efc3608f_efc360Ev
// family 0x0efc4b0 _ZN3per9at_efc4b08C_efc4b08f_efc4b0Ev
// family 0x0efc5e0 _ZN3per9at_efc5e08f_efc5e0Em
// family 0x0efc640 _ZN3per9at_efc6408C_efc6408f_efc640Ev
// family 0x0efca50 _ZN3per9at_efca508C_efca508f_efca50Ev
// family 0x0efcab0 _ZN3per9at_efcab08C_efcab08f_efcab0Ev
// family 0x0efcce0 _ZN3per9at_efcce08C_efcce08f_efcce0Ev
// family 0x0efd6c0 _ZN3per9at_efd6c08C_efd6c08f_efd6c0Ev
// family 0x0efd710 _ZN3per9at_efd7108C_efd7108f_efd710Ev
// family 0x0efd7e0 _ZN3per9at_efd7e08C_efd7e08f_efd7e0Ev
// family 0x0efd8b0 _ZN3per9at_efd8b08C_efd8b08f_efd8b0Ev
// family 0x0efd940 _ZN3per9at_efd9408C_efd9408f_efd940Ev
// family 0x0efd9b0 _ZN3per9at_efd9b08C_efd9b08f_efd9b0Ev
// family 0x0efda20 _ZN3per9at_efda208C_efda208f_efda20Ev
// family 0x0efdf40 _ZN3per9at_efdf408f_efdf40Ev
// family 0x0efdf70 _ZN3per9at_efdf708C_efdf708f_efdf70Ev
// family 0x0efdfe0 _ZN3per9at_efdfe08C_efdfe08f_efdfe0Ev
// family 0x0efe450 _ZN3per9at_efe4508C_efe4508f_efe450Ev
// family 0x0efe6f0 _ZN3per9at_efe6f08C_efe6f08f_efe6f0Ev
// family 0x0efe740 _ZN3per9at_efe7408C_efe7408f_efe740Ev
// family 0x0efe9d0 _ZN3per9at_efe9d08C_efe9d08f_efe9d0Ev
// family 0x0efeb00 _ZN3per9at_efeb008C_efeb008f_efeb00Ev
// family 0x0efeb80 _ZN3per9at_efeb808C_efeb808f_efeb80Em
// family 0x0efedc0 _ZN3per9at_efedc08f_efedc0Ev
// family 0x0eff270 _ZN3per9at_eff2708f_eff270EPNS0_10C_eff270_0EPv
// family 0x0eff350 _ZN3per9at_eff3508C_eff3508f_eff350Ev
// family 0x0eff4a0 _ZN3per9at_eff4a08C_eff4a08f_eff4a0EPNS0_10C_eff4a0_1E
// family 0x0eff530 _ZN3per9at_eff5308C_eff5308f_eff530Ev
// family 0x0eff560 _ZN3per9at_eff5608f_eff560EPNS0_10C_eff560_1E
// family 0x0effa30 _ZN3per9at_effa308C_effa308f_effa30EPvS2_
// family 0x0effca0 _ZN3per9at_effca08C_effca08f_effca0EPvS2_S2_
// family 0x0efffc0 _ZN3per9at_efffc08C_efffc08f_efffc0EPvS2_S2_S2_
