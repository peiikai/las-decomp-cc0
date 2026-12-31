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
#include "actor/random.h"

namespace per {
namespace at_3b2c80 {
struct C_3b2c80;
struct C_3b2c80_1;
struct C_3b2c80_2;
struct C_3b2c80_3;
struct C_3b2c80_4;
struct C_3b2c80 {
    void f_3b2c80();
    char _0[0xff0];
    void* mff0;
    Owner* mff8;
    char _1000[0x490];
    unsigned m1490;
    char _1494[0x3c];
    C_3b2c80_3* m14d0;
    char _14d8[0x8];
    C_3b2c80_1* m14e0;
    char _14e8[0x38];
    C_3b2c80_4* m1520;
};
struct C_3b2c80_1 {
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
struct C_3b2c80_2 {
    void* m0;
    Owner* m8;
};
struct C_3b2c80_3 {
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
    virtual void v16(unsigned);
};
struct C_3b2c80_4 {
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
void C_3b2c80::f_3b2c80() {
    C_3b2c80_1* x0_2;
    Owner* x20_1;
    Owner* x8_4;
    C_3b2c80_2 fr0;
    m14d0->v16(0);
    x0_2 = m14e0;
    fr0.m0 = mff0;
    x8_4 = mff8;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1520->v21(0);
    m1490 = 0;
}
}

namespace at_3b32f0 {
struct C_3b32f0;
struct C_3b32f0_1;
struct C_3b32f0 {
    void f_3b32f0();
    char _0[0x14d0];
    C_3b32f0_1* m14d0;
};
struct C_3b32f0_1 {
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
    virtual void v16(unsigned);
};
void C_3b32f0::f_3b32f0() {
    m14d0->v16(1);
}
}

namespace at_3b3310 {
struct C_3b3310;
struct C_3b3310_1;
struct C_3b3310_2;
struct C_3b3310_3;
struct C_3b3310 {
    void f_3b3310();
    char _0[0x1000];
    void* m1000;
    Owner* m1008;
    char _1010[0x490];
    V4 m14a0;
    char _14b0[0x30];
    C_3b3310_1* m14e0;
    char _14e8[0x38];
    C_3b3310_3* m1520;
};
struct C_3b3310_1 {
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
struct C_3b3310_2 {
    void* m0;
    Owner* m8;
};
struct C_3b3310_3 {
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
    virtual V4 v21(unsigned);
};
void C_3b3310::f_3b3310() {
    C_3b3310_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_3b3310_2 fr0;
    x0_1 = m14e0;
    fr0.m0 = m1000;
    x8_2 = m1008;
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
    m1520->v21(1);
    m14a0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_3b3420 {
struct C_3b3420_1;
struct C_3b3420;
struct C_3b3420_2;
struct C_3b3420_1 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3420 {
    void f_3b3420();
    char _0[0x1040];
    C_3b3420_1 m1040;
    char _1041[0x47c];
    unsigned char m14bd;
    char _14be[0x22];
    C_3b3420_2* m14e0;
};
struct C_3b3420_2 {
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
void C_3b3420::f_3b3420() {
    if (m14e0->v23(0) >> 0 & 1) {
        if (m14bd != 0) {
            m1040.sub_03ac2f0(3);
            return;
        }
        m1040.sub_03ac2f0(6);
        return;
    }
}
}

namespace at_3b3480 {
struct C_3b3480;
struct C_3b3480_1;
struct C_3b3480_2;
struct C_3b3480_4;
struct C_3b3480_3;
struct C_3b3480_5;
struct C_3b3480_6;
struct C_3b3480_7;
struct C_3b3480_8;
struct C_3b3480_9;
struct C_3b3480_10;
struct C_3b3480_11;
struct C_3b3480 {
    void f_3b3480();
    char _0[0x80];
    C_3b3480_3* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0xda0];
    void* m1010;
    Owner* m1018;
    char _1020[0x480];
    V4 m14a0;
    unsigned m14b0;
    char _14b4[0x2c];
    C_3b3480_1* m14e0;
    char _14e8[0x38];
    C_3b3480_2* m1520;
    char _1528[0x8];
    C_3b3480_5* m1530;
};
struct C_3b3480_1 {
    C_3b3480_9* m0;
};
struct C_3b3480_2 {
    C_3b3480_10* m0;
};
struct C_3b3480_4 {
    V4 m0;
};
struct C_3b3480_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_3b3480_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_3b3480_5 {
    char _0[0x160];
    C_3b3480_6* m160;
    char _168[0x120];
    float m288;
};
struct C_3b3480_6 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_3b3480_7 {
    C_3b3480_11* sub_03b3fc0(unsigned);
    unsigned long m0;
};
struct C_3b3480_8 {
    void* m0;
    Owner* m8;
};
struct C_3b3480_9 {
    char _0[0x88];
    void* m88;
};
struct C_3b3480_10 {
    char _0[0xa8];
    void* ma8;
};
struct C_3b3480_11 {
    unsigned char m0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_3b3480_4 data_1cc6e10;
void C_3b3480::f_3b3480() {
    V4 q0_4;
    V4 q0_5;
    V4 q1_5;
    float s0_3;
    float s1_3;
    C_3b3480_1* x0_1;
    C_3b3480_2* x0_2;
    unsigned x1_3;
    Owner* x20_1;
    C_3b3480_3* x20_2;
    void* x8_1;
    C_3b3480_4* x8_11;
    Owner* x8_2;
    unsigned x8_22;
    void* x8_5;
    void* x8_7;
    C_3b3480_5* x8_8;
    C_3b3480_6* x8_9;
    C_3b3480_7 fr18;
    C_3b3480_8 fr8;
    x0_1 = m14e0;
    x8_1 = m1010;
    fr8.m0 = x8_1;
    x8_2 = m1018;
    fr8.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x8_5 = x0_1->m0->m88;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr8.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    ((void (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x0_1, (unsigned long)&fr8, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr8.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1520;
    x8_7 = x0_2->m0->ma8;
    ((V4 (*)(unsigned long, unsigned))x8_7)((unsigned long)x0_2, 1);
    x8_8 = m1530;
    m14a0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    s0_3 = x8_8->m288;
    x8_9 = x8_8->m160;
    s1_3 = x8_9->m4 + x8_9->m8;
    if (s0_3 > s1_3 * s1_3) {
        x20_2 = m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x8_11 = &x20_2->mb0;
        } else {
            x8_11 = &data_1cc6e10;
        }
        q0_4 = m260;
        q1_5 = x8_11->m0;
        q0_5 = vSub(q0_4, q1_5);
        x1_3 = (unsigned)(long)(atan2f(vGet(q0_5, 0), vGet(q0_5, 2)) * 2147483648.0f / 3.1415927410125732f) + 268435456 >> 29;
        fr18.m0 = 0x600040207010503ul;
        x8_22 = fr18.sub_03b3fc0(x1_3)->m0;
    } else {
        x8_22 = randomNext() & 7;
    }
    m14b0 = x8_22;
}
}

namespace at_3b3670 {
struct C_3b3670_1;
struct C_3b3670;
struct C_3b3670_1 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3670 {
    void f_3b3670();
    char _0[0x1040];
    C_3b3670_1 m1040;
};
void C_3b3670::f_3b3670() {
    m1040.sub_03ac2f0(3);
}
}

namespace at_3b3680 {
struct C_3b3680;
struct C_3b3680_1;
struct C_3b3680_2;
struct C_3b3680_3;
struct C_3b3680 {
    void f_3b3680();
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
    char _1020[0x480];
    V4 m14a0;
    char _14b0[0x30];
    C_3b3680_1* m14e0;
    char _14e8[0x38];
    C_3b3680_2* m1520;
};
struct C_3b3680_1 {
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
struct C_3b3680_2 {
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
    virtual V4 v21(unsigned);
};
struct C_3b3680_3 {
    void* m0;
    Owner* m8;
};
void C_3b3680::f_3b3680() {
    C_3b3680_1* x0_1;
    C_3b3680_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3b3680_3 fr0;
    x0_1 = m14e0;
    fr0.m0 = m1010;
    x8_2 = m1018;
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
    x0_2 = m1520;
    x0_2->v21(1);
    m14a0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_3b3790 {
struct C_3b3790_2;
struct C_3b3790;
struct C_3b3790_1;
struct C_3b3790_2 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3790 {
    void f_3b3790();
    char _0[0x1040];
    C_3b3790_2 m1040;
    char _1041[0x457];
    float m1498;
    char _149c[0x14];
    unsigned m14b0;
};
struct C_3b3790_1 {
    float m0;
};
extern char data_16ed2a0;
extern C_3b3790_1 data_1cc6e88;
void C_3b3790::f_3b3790() {
    float s1_1 = *(float*)((char*)&data_16ed2a0 + ((unsigned long)m14b0 << 2));
    float s0_1 = m1498;
    float s2_1 = s1_1 - s0_1;
    float s2_2 = s2_1 + (s2_1 > 180.0f ? -360.0f : 0.0f);
    float s2_3 = s2_2 + (s2_2 < -180.0f ? 360.0f : 0.0f);
    float s3_8 = data_1cc6e88.m0 * 1080.0f;
    if ((s2_3 > 0.0f ? s2_3 : -s2_3) < s3_8) {
        m1498 = s1_1;
        m1040.sub_03ac2f0(4);
        return;
    }
    m1498 = s0_1 + s3_8 * (s2_3 < 0.0f ? -1.0f : 1.0f);
}
}

namespace at_3b3840 {
struct C_3b3840;
struct C_3b3840_1;
struct C_3b3840_2;
struct C_3b3840_3;
struct C_3b3840 {
    void f_3b3840(unsigned char p1);
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
    char _1020[0x494];
    float m14b4;
    char _14b8[0x28];
    C_3b3840_2* m14e0;
    char _14e8[0x38];
    C_3b3840_1* m1520;
};
struct C_3b3840_1 {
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
struct C_3b3840_2 {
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
struct C_3b3840_3 {
    void* m0;
    Owner* m8;
};
void C_3b3840::f_3b3840(unsigned char p1) {
    C_3b3840_1* x0_1;
    C_3b3840_2* x0_2;
    Owner* x19_2;
    Owner* x8_6;
    C_3b3840_3 fr0;
    if (p1 == 3) {
        m14b4 = 4.5f;
    }
    x0_1 = m1520;
    x0_1->v21(1);
    x0_2 = m14e0;
    fr0.m0 = m1010;
    x8_6 = m1018;
    fr0.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_3b3c00 {
struct C_3b3c00;
struct C_3b3c00_1;
struct C_3b3c00_2;
struct C_3b3c00_3;
struct C_3b3c00_4;
struct C_3b3c00 {
    void f_3b3c00();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x470];
    V4 m14a0;
    char _14b0[0x30];
    C_3b3c00_1* m14e0;
    char _14e8[0x38];
    C_3b3c00_2* m1520;
    char _1528[0x8];
    C_3b3c00_3* m1530;
};
struct C_3b3c00_1 {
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
struct C_3b3c00_2 {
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
    virtual V4 v21(unsigned);
};
struct C_3b3c00_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_3b3c00_4 {
    void* m0;
    Owner* m8;
};
void C_3b3c00::f_3b3c00() {
    C_3b3c00_1* x0_1;
    C_3b3c00_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3b3c00_3* x8_8;
    C_3b3c00_3* x8_9;
    C_3b3c00_4 fr0;
    x0_1 = m14e0;
    fr0.m0 = m1020;
    x8_2 = m1028;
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
    x0_2 = m1520;
    x0_2->v21(1);
    x8_8 = m1530;
    x8_8->mca = x8_8->mca | 8;
    x8_9 = m1530;
    x8_9->mca = x8_9->mca | 128;
    m14a0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_3b3d30 {
struct C_3b3d30_1;
struct C_3b3d30;
struct C_3b3d30_2;
struct C_3b3d30_1 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3d30 {
    void f_3b3d30();
    char _0[0x1040];
    C_3b3d30_1 m1040;
    char _1041[0x457];
    unsigned m1498;
    char _149c[0x44];
    C_3b3d30_2* m14e0;
};
struct C_3b3d30_2 {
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
void C_3b3d30::f_3b3d30() {
    if (m14e0->v23(0) >> 0 & 1) {
        m1498 = 0;
        m1040.sub_03ac2f0(0);
        return;
    }
}
}

namespace at_3b3d80 {
struct C_3b3d80;
struct C_3b3d80_1;
struct C_3b3d80 {
    void f_3b3d80();
    char _0[0x1530];
    C_3b3d80_1* m1530;
};
struct C_3b3d80_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_3b3d80::f_3b3d80() {
    C_3b3d80_1* x8_1 = m1530;
    x8_1->mca = x8_1->mca & 0xfffffff7;
    C_3b3d80_1* x8_2 = m1530;
    x8_2->mca = x8_2->mca & 0xffffff7f;
}
}

namespace at_3b3db0 {
struct C_3b3db0;
struct C_3b3db0_1;
struct C_3b3db0_2;
struct C_3b3db0_3;
struct C_3b3db0 {
    void f_3b3db0();
    char _0[0x1030];
    void* m1030;
    Owner* m1038;
    char _1040[0x460];
    V4 m14a0;
    char _14b0[0x30];
    C_3b3db0_1* m14e0;
    char _14e8[0x38];
    C_3b3db0_2* m1520;
};
struct C_3b3db0_1 {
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
struct C_3b3db0_2 {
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
    virtual V4 v21(unsigned);
};
struct C_3b3db0_3 {
    void* m0;
    Owner* m8;
};
void C_3b3db0::f_3b3db0() {
    C_3b3db0_1* x0_1;
    C_3b3db0_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3b3db0_3 fr0;
    x0_1 = m14e0;
    fr0.m0 = m1030;
    x8_2 = m1038;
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
    x0_2 = m1520;
    x0_2->v21(1);
    m14a0 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_3b3ec0 {
struct C_3b3ec0_1;
struct C_3b3ec0;
struct C_3b3ec0_2;
struct C_3b3ec0_1 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3ec0 {
    void f_3b3ec0();
    char _0[0x1040];
    C_3b3ec0_1 m1040;
    char _1041[0x49f];
    C_3b3ec0_2* m14e0;
};
struct C_3b3ec0_2 {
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
void C_3b3ec0::f_3b3ec0() {
    if (m14e0->v23(0) >> 0 & 1) {
        m1040.sub_03ac2f0(3);
        return;
    }
}
}

namespace at_3b3fa0 {
struct C_3b3fa0;
struct C_3b3fa0_1;
struct C_3b3fa0_3;
struct C_3b3fa0_2;
struct C_3b3fa0 {
    void f_3b3fa0(void* x1, C_3b3fa0_1* x2);
    char _0[0x8];
    C_3b3fa0_2* m8;
};
struct C_3b3fa0_1 {
    unsigned char m0;
};
struct C_3b3fa0_3 {
    void sub_03ac2f0(unsigned);
};
struct C_3b3fa0_2 {
    char _0[0x1040];
    C_3b3fa0_3 m1040;
};
void C_3b3fa0::f_3b3fa0(void* x1, C_3b3fa0_1* x2) {
    m8->m1040.sub_03ac2f0(x2->m0);
}
}

namespace at_3b3fc0 {
struct C_3b3fc0_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_3b3fc0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_3b3fc0(unsigned long x0, unsigned long x1) {
    C_3b3fc0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 8) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1));
}
}

namespace at_3b45f0 {
struct C_3b45f0;
struct C_3b45f0_1;
struct C_3b45f0 {
    void f_3b45f0(void* x1, void* x2);
    char _0[0x8];
    C_3b45f0_1* m8;
};
struct C_3b45f0_1 {
    void sub_03ac0d0(void*, void*, unsigned);
};
void C_3b45f0::f_3b45f0(void* x1, void* x2) {
    m8->sub_03ac0d0(x1, x2, 0);
}
}

namespace at_3b9ca0 {
struct C_3b9ca0;
struct C_3b9ca0_2;
struct C_3b9ca0_1;
struct C_3b9ca0 {
    void f_3b9ca0();
    C_3b9ca0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_3b9ca0_2 {
};
struct C_3b9ca0_1 {
    char _0[0x48];
    C_3b9ca0_2 m48;
};
extern C_3b9ca0_1 data_1b81040;
void C_3b9ca0::f_3b9ca0() {
    m40 = nullptr;
    m0 = &data_1b81040;
    m8 = &data_1b81040.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_3bf770 {
struct C_3bf770_7;
struct C_3bf770_6;
struct C_3bf770;
struct C_3bf770_1;
struct C_3bf770_2;
struct C_3bf770_3;
struct C_3bf770_4;
struct C_3bf770_5;
struct C_3bf770_7 {
    void sub_03bfc60(unsigned);
};
struct C_3bf770_6 {
};
struct C_3bf770 {
    void sub_03bf8b0();
    void f_3bf770();
    char _0[0x80];
    C_3bf770_1* m80;
    char _88[0x1d8];
    C_3bf770_6 m260;
    char _261[0xd8f];
    C_3bf770_7 mff0;
    char _ff1[0x5fb];
    unsigned m15ec;
    unsigned m15f0;
    unsigned m15f4;
    char _15f8[0x70];
    C_3bf770_2* m1668;
    char _1670[0x220];
    void* m1890;
    Owner* m1898;
    char _18a0[0x8];
    C_3bf770_3* m18a8;
    char _18b0[0x58];
    unsigned char m1908;
};
struct C_3bf770_1 {
    void sub_0fb68e0(void*);
};
struct C_3bf770_2 {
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
struct C_3bf770_3 {
    void sub_03bf9d0(void*);
};
struct C_3bf770_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_3bf770_5 {
    void* m0;
    C_3bf770* m8;
    char _10[0x10];
    C_3bf770_4* m20;
    char _28[0x8];
};
extern char data_1b812e0;
void C_3bf770::f_3bf770() {
    C_3bf770_1* x0_1;
    C_3bf770_2* x0_2;
    C_3bf770_3* x0_4;
    C_3bf770_4* x0_5p;
    Owner* x20_1;
    C_3bf770_5 fr0;
    x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m15ec = 0;
    m15f0 = 0;
    m15f4 = 35791392;
    m1908 = 0;
    x0_2 = m1668;
    x0_2->v24();
    sub_03bf8b0();
    x20_1 = m1898;
    m1890 = nullptr;
    m1898 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_4 = m18a8;
    fr0.m0 = &data_1b812e0;
    fr0.m8 = this;
    fr0.m20 = (C_3bf770_4*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_3bf770_4* x0_10e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_10e) {
            x0_10e->v4();
        } else {
            if (x0_10e) {
                x0_10e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_4->sub_03bf9d0(&fr0);
    c4.on = false;
    }
    x0_5p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    mff0.sub_03bfc60(0);
}
}

namespace at_3bf8b0 {
struct C_3bf8b0;
struct C_3bf8b0_1;
struct C_3bf8b0_2;
struct C_3bf8b0_3;
struct C_3bf8b0_4;
struct C_3bf8b0 {
    void f_3bf8b0();
    char _0[0x16a8];
    C_3bf8b0_1* m16a8;
    char _16b0[0x18];
    void* m16c8;
    Owner* m16d0;
    char _16d8[0x231];
    unsigned char m1909;
};
struct C_3bf8b0_1 {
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
    void sub_1055830(unsigned, void*, float);
    char _8[0x98];
    C_3bf8b0_4* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_3bf8b0_2 {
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
struct C_3bf8b0_3 {
    void* m0;
    Owner* m8;
};
struct C_3bf8b0_4 {
    char _0[0x8];
    C_3bf8b0_2* m8;
};
void C_3bf8b0::f_3bf8b0() {
    float s0_2;
    C_3bf8b0_1* x0_1;
    C_3bf8b0_1* x0_2;
    Owner* x20_1;
    C_3bf8b0_2* x8_5;
    void* x8_801;
    C_3bf8b0_3 fr0;
    s0_2 = (float)m1909;
    x0_1 = m16a8;
    x8_801 = m16c8;
    x20_1 = m16d0;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->sub_1055830(1, &fr0, s0_2);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m16a8;
    if ((int)x0_2->mb8 >= 2) {
        x8_5 = x0_2->ma0->m8;
        if (x8_5) {
            x8_5->v15();
            x0_2 = m16a8;
        }
    }
    x0_2->v16();
}
}

}
// family 0x03b2c80 _ZN3per9at_3b2c808C_3b2c808f_3b2c80Ev
// family 0x03b32f0 _ZN3per9at_3b32f08C_3b32f08f_3b32f0Ev
// family 0x03b3310 _ZN3per9at_3b33108C_3b33108f_3b3310Ev
// family 0x03b3420 _ZN3per9at_3b34208C_3b34208f_3b3420Ev
// family 0x03b3480 _ZN3per9at_3b34808C_3b34808f_3b3480Ev
// family 0x03b3670 _ZN3per9at_3b36708C_3b36708f_3b3670Ev
// family 0x03b3680 _ZN3per9at_3b36808C_3b36808f_3b3680Ev
// family 0x03b3790 _ZN3per9at_3b37908C_3b37908f_3b3790Ev
// family 0x03b3840 _ZN3per9at_3b38408C_3b38408f_3b3840Eh
// family 0x03b3c00 _ZN3per9at_3b3c008C_3b3c008f_3b3c00Ev
// family 0x03b3d30 _ZN3per9at_3b3d308C_3b3d308f_3b3d30Ev
// family 0x03b3d80 _ZN3per9at_3b3d808C_3b3d808f_3b3d80Ev
// family 0x03b3db0 _ZN3per9at_3b3db08C_3b3db08f_3b3db0Ev
// family 0x03b3ec0 _ZN3per9at_3b3ec08C_3b3ec08f_3b3ec0Ev
// family 0x03b3fa0 _ZN3per9at_3b3fa08C_3b3fa08f_3b3fa0EPvPNS0_10C_3b3fa0_1E
// family 0x03b3fc0 _ZN3per9at_3b3fc08f_3b3fc0Emm
// family 0x03b45f0 _ZN3per9at_3b45f08C_3b45f08f_3b45f0EPvS2_
// family 0x03b9ca0 _ZN3per9at_3b9ca08C_3b9ca08f_3b9ca0Ev
// family 0x03bf770 _ZN3per9at_3bf7708C_3bf7708f_3bf770Ev
// family 0x03bf8b0 _ZN3per9at_3bf8b08C_3bf8b08f_3bf8b0Ev
