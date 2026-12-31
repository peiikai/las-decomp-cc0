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
#include "actor/copies.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_5c13d0 {
struct C_5c13d0_3;
struct C_5c13d0_4;
struct C_5c13d0_6;
struct C_5c13d0;
struct C_5c13d0_1;
struct C_5c13d0_2;
struct C_5c13d0_5;
struct C_5c13d0_7;
struct C_5c13d0_3 {
    void sub_05bfc90();
    char _0[0x3d0];
};
struct C_5c13d0_4 {
    Owner* m0;
    char _8[0x8];
};
struct C_5c13d0_6 {
};
struct C_5c13d0 {
    void sub_05bffb0();
    void f_5c13d0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_5c13d0_6 m1000;
    char _1001[0x1f];
    C_5c13d0_5* m1020;
    char _1028[0x220];
    Owner* m1248;
    char _1250[0x8];
    C_5c13d0_7* m1258;
    char _1260[0x8];
    Owner* m1268;
    char _1270[0x8];
    Owner* m1278;
    char _1280[0x20];
    C_5c13d0_4 m12a0;
    char _12b0[0x20];
    C_5c13d0_3 m12d0;
    char _16a0[0x7c0];
    void* m1e60;
    C_5c13d0_1* m1e68;
    C_5c13d0_1* m1e70;
};
struct C_5c13d0_1 {
    C_5c13d0_2* m0;
};
struct C_5c13d0_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_5c13d0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_5c13d0_7 {
    void sub_05bff50();
};
extern char data_1b52ef0;
extern char data_1b609e8;
extern char data_1b9e588;
void C_5c13d0::f_5c13d0() {
    m0 = &data_1b9e588;
    m1e60 = &data_1b609e8;
    C_5c13d0_1* x21_1 = m1e68;
    if (x21_1) {
        C_5c13d0_1* x22_1 = m1e70;
        while (x22_1 != x21_1) {
            x22_1 = (C_5c13d0_1*)((char*)x22_1 - 8);
            C_5c13d0_2* x20_8 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_8) {
                Owner* x0_8 = x20_8->m8;
                if (x0_8) {
                    x0_8->__release_weak();
                }
                ::operator delete(x20_8);
            }
        }
        C_5c13d0_1* x0_1 = m1e68;
        m1e70 = x21_1;
        ::operator delete(x0_1);
    }
    C_5c13d0_3* ar0 = &m12d0;
    C_5c13d0_3* el0 = ar0 + 3;
    do {
        el0 = el0 - 1;
        el0->sub_05bfc90();
    } while (el0 != ar0);
    C_5c13d0_4* ar1 = &m12a0;
    C_5c13d0_4* el1 = ar1 + 3;
    do {
        el1 = el1 - 1;
        Owner* x20_2 = el1->m0;
        if (x20_2) {
            x20_2->__release_shared();
        }
    } while (el1 != ar1);
    Owner* x20_5 = m1278;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1268;
    if (x20_6) {
        x20_6->__release_shared();
    }
    m1258->sub_05bff50();
    Owner* x20_7 = m1248;
    if (x20_7) {
        x20_7->__release_shared();
    }
    C_5c13d0_5* x0_6p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    sub_05bffb0();
}
}

namespace at_5c2550 {
struct C_5c2550_1;
struct C_5c2550;
struct C_5c2550_1 {
    void sub_07c5ec0(void*);
};
struct C_5c2550 {
    void sub_05c03b0();
    void f_5c2550();
    char _0[0x1e60];
    C_5c2550_1 m1e60;
};
void C_5c2550::f_5c2550() {
    sub_05c03b0();
    m1e60.sub_07c5ec0(this);
}
}

namespace at_5c2580 {
struct C_5c2580_1;
struct C_5c2580_2;
struct C_5c2580_3;
struct C_5c2580;
struct C_5c2580_1 {
    void sub_05c4600();
};
struct C_5c2580_2 {
    void sub_05c4600();
};
struct C_5c2580_3 {
    void sub_05c4600();
};
struct C_5c2580 {
    void sub_001de40();
    void f_5c2580();
    char _0[0x12d0];
    C_5c2580_1 m12d0;
    char _12d1[0x3cf];
    C_5c2580_2 m16a0;
    char _16a1[0x3cf];
    C_5c2580_3 m1a70;
};
void C_5c2580::f_5c2580() {
    m12d0.sub_05c4600();
    m16a0.sub_05c4600();
    m1a70.sub_05c4600();
    sub_001de40();
}
}

namespace at_5c2720 {
struct C_5c2720_6;
struct C_5c2720_7;
struct C_5c2720_8;
struct C_5c2720_5;
struct C_5c2720_4;
struct C_5c2720;
struct C_5c2720_1;
struct C_5c2720_2;
struct C_5c2720_3;
struct C_5c2720_6 {
    void sub_05c3380();
};
struct C_5c2720_7 {
    void sub_05c3380();
};
struct C_5c2720_8 {
    void sub_05c3380();
};
struct C_5c2720_5 {
    void sub_05c2bd0(unsigned);
};
struct C_5c2720_4 {
};
struct C_5c2720 {
    void sub_05c3410();
    void sub_05c35d0();
    void f_5c2720();
    char _0[0x80];
    C_5c2720_1* m80;
    char _88[0x1d8];
    C_5c2720_4 m260;
    char _261[0xd8f];
    C_5c2720_5 mff0;
    char _ff1[0x26f];
    C_5c2720_2* m1260;
    char _1268[0x18];
    void* m1280;
    void* m1288;
    unsigned m1290;
    char _1294[0x3c];
    C_5c2720_6 m12d0;
    char _12d1[0x3cf];
    C_5c2720_7 m16a0;
    char _16a1[0x3cf];
    C_5c2720_8 m1a70;
    char _1a71[0x3cf];
    unsigned char m1e40;
    char _1e41[0x27];
    C_5c2720_3* m1e68;
    void* m1e70;
    char _1e78[0xc];
    unsigned m1e84;
    char _1e88[0x8];
    unsigned short m1e90;
    char _1e92[0x2];
    unsigned m1e94;
    unsigned char m1e98;
    char _1e99[0x3];
    unsigned m1e9c;
    unsigned char m1ea0;
};
struct C_5c2720_1 {
    void sub_0fb68e0(void*);
};
struct C_5c2720_2 {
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
struct C_5c2720_3 {
    void sub_07c6380(void*, void*);
};
void C_5c2720::f_5c2720() {
    C_5c2720_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_5c2720_2* x0_2 = m1260;
    x0_2->v24();
    m1288 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1280 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1290 = 0;
    m1e40 = 3;
    C_5c2720_3* x0_3 = m1e68;
    void* x1_2 = m1e70;
    m1e90 = 0;
    m1e84 = 0;
    x0_3->sub_07c6380(x1_2, &nn::util::Vector3f::ConstantZero);
    m1e94 = 0;
    m1e98 = 0;
    m1e9c = 0;
    m1ea0 = 0;
    m12d0.sub_05c3380();
    m16a0.sub_05c3380();
    m1a70.sub_05c3380();
    mff0.sub_05c2bd0(0);
    sub_05c3410();
    sub_05c35d0();
}
}

namespace at_5c2da0 {
struct C_5c2da0_2;
struct C_5c2da0;
struct C_5c2da0_1;
struct C_5c2da0_2 {
    void sub_05c3040(unsigned);
};
struct C_5c2da0 {
    unsigned sub_05c2f80();
    void f_5c2da0(C_5c2da0_1* x1);
    char _0[0x10];
    C_5c2da0_2 m10;
    char _11[0x2ff];
    void* m310;
    void* m318;
};
struct C_5c2da0_1 {
    void* m0;
    void* m8;
};
void C_5c2da0::f_5c2da0(C_5c2da0_1* x1) {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m318 = x1->m8;
    m310 = x1->m0;
    *(V4*)((char*)this + 784) = vUnit(vMix(*(V4*)((char*)this + 784), vOne(0.0f), 0, 4, 2, 3));
    m10.sub_05c3040(2);
}
}

namespace at_5c2e40 {
struct C_5c2e40;
struct C_5c2e40_1;
struct C_5c2e40 {
    void f_5c2e40(C_5c2e40_1* x1);
    char _0[0x2e8];
    void* m2e8;
    Owner* m2f0;
    void* m2f8;
    Owner* m300;
    char _308[0xa4];
    unsigned m3ac;
};
struct C_5c2e40_1 {
    void* m0;
    Owner* m8;
};
void C_5c2e40::f_5c2e40(C_5c2e40_1* x1) {
    void* x9_1 = m2e8;
    Owner* x8_1 = m2f0;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m300;
    m2f8 = x9_1;
    m300 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    void* x9_2 = x1->m0;
    Owner* x8_2 = x1->m8;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x20_2 = m2f0;
    m2e8 = x9_2;
    m2f0 = x8_2;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m3ac = 0;
}
}

namespace at_5c2f40 {
struct C_5c2f40_1;
struct C_5c2f40;
struct C_5c2f40_1 {
    void sub_05c3040(unsigned);
};
struct C_5c2f40 {
    unsigned sub_05c2f80();
    void f_5c2f40();
    char _0[0x10];
    C_5c2f40_1 m10;
};
void C_5c2f40::f_5c2f40() {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m10.sub_05c3040(1);
}
}

namespace at_5c2f80 {
struct C_5c2f80;
struct C_5c2f80_1;
struct C_5c2f80 {
    unsigned f_5c2f80();
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x1d2];
    C_5c2f80_1* m1f0;
    Owner* m1f8;
};
struct C_5c2f80_1 {
    char _0[0x40];
    unsigned m40;
};
unsigned C_5c2f80::f_5c2f80() {
    unsigned x0_3;
    C_5c2f80_1* x8_1 = m1f0;
    Owner* x20_1 = m1f8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (*(unsigned char*)((char*)x8_1 + 67) & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!x21_1 || (unsigned long)m1f0->m40 >> 31 & 1) {
        x0_3 = 1;
    } else {
        x0_3 = m1d == 6;
    }
    return x0_3;
}
}

namespace at_5c35d0 {
struct C_5c35d0_1;
struct C_5c35d0_2;
struct C_5c35d0_3;
struct C_5c35d0;
struct C_5c35d0_1 {
    void sub_05c3610();
};
struct C_5c35d0_2 {
    void sub_05c3610();
};
struct C_5c35d0_3 {
    void sub_05c3610();
};
struct C_5c35d0 {
    void f_5c35d0();
    char _0[0x12d0];
    C_5c35d0_1 m12d0;
    char _12d1[0x3cf];
    C_5c35d0_2 m16a0;
    char _16a1[0x3cf];
    C_5c35d0_3 m1a70;
};
void C_5c35d0::f_5c35d0() {
    m12d0.sub_05c3610();
    m16a0.sub_05c3610();
    m1a70.sub_05c3610();
}
}

namespace at_5c3610 {
struct C_5c3610;
struct C_5c3610_1;
struct C_5c3610 {
    void sub_05c3690();
    void sub_05c3840();
    void sub_05c3930();
    void f_5c3610();
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x1e2];
    C_5c3610_1* m200;
    char _208[0xd8];
    unsigned char m2e0;
    char _2e1[0x2f];
    void* m310;
    void* m318;
    float m320;
    char _324[0xc];
    void* m330;
    void* m338;
    unsigned m340;
};
struct C_5c3610_1 {
    void sub_05c38d0(V4, float);
};
void C_5c3610::f_5c3610() {
    if (m340 != 0) {
        m318 = m338;
        m310 = m330;
        m338 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m330 = *(void**)&nn::util::Vector3f::ConstantZero;
        m340 = 0;
    }
    unsigned x8_6 = m1d;
    if (x8_6 >= 2) {
        if (x8_6 != 2) {
            if (x8_6 == 3) {
                sub_05c3930();
                return;
            }
            return;
        }
        if (m2e0 != 0) {
            m200->sub_05c38d0(*(V4*)((char*)this + 784), m320);
            return;
        }
        sub_05c3840();
        return;
    }
    sub_05c3690();
}
}

namespace at_5c38d0 {
struct C_5c38d0;
struct C_5c38d0_1;
struct C_5c38d0_2;
struct C_5c38d0_3;
struct C_5c38d0 {
    void f_5c38d0(V4 q0, float s1);
    char _0[0x1a0];
    V4 m1a0;
};
struct C_5c38d0_1 {
    V4 m0;
};
struct C_5c38d0_2 {
    char _0[0x8];
};
struct C_5c38d0_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5c38d0_3 data_1cc6e88;
void C_5c38d0::f_5c38d0(V4 q0, float s1) {
    V4 q2_1 = vOne(data_1cc6e88.m0);
    C_5c38d0_1 fr10;
    C_5c38d0_2 fr8;
    fr10.m0 = vAdd(vMul(q0, vDup(vOne(vGet(q2_1, 0) * s1), 0)), vMul(m1a0, vDup(q2_1, 0)));
    put<26, unsigned long, float, float>(&fr8, this, (unsigned long)&fr10, 0.0f, vGet(q2_1, 0));
}
}

namespace at_5c39b0 {
struct C_5c39b0 {
    void f_5c39b0();
    char _0[0x1c];
    signed char m1c;
    signed char m1d;
    char _1e[0x6];
    signed char m24;
    signed char m25;
    char _26[0x6];
    signed char m2c;
    signed char m2d;
    char _2e[0x2];
    unsigned char m30;
    unsigned char m31;
};
void C_5c39b0::f_5c39b0() {
    unsigned x8_2;
    unsigned x8_3;
    unsigned x8_5;
    unsigned x9_3;
    if (m31 == 0) {
        goto L5c39bc;
    }
n1:;
    return;
L5c39bc:;
    x8_2 = m30;
    if (x8_2 == 1) {
        goto L5c39e4;
    }
n2:;
    if (x8_2 != 0) {
        goto L5c39fc;
    }
n3:;
    x8_3 = (unsigned)m1c;
    if ((int)x8_3 < (int)m1d) {
        goto L5c3a38;
    }
n4:;
    m30 = 1;
L5c39e4:;
    x8_5 = (unsigned)m24;
    if ((int)x8_5 < (int)m25) {
        goto L5c3a2c;
    }
n5:;
    m30 = 2;
L5c39fc:;
    x9_3 = (unsigned)m2c;
    if ((int)x9_3 < (int)m2d) {
        goto L5c3a18;
    }
n6:;
    m31 = 1;
    return;
L5c3a18:;
    m2c = x9_3 + 1;
    m31 = 0;
    return;
L5c3a2c:;
    m24 = x8_5 + 1;
    goto L5c39fc;
L5c3a38:;
    m1c = x8_3 + 1;
    goto L5c39fc;
}
}

namespace at_5c3aa0 {
struct C_5c3aa0_2;
struct C_5c3aa0;
struct C_5c3aa0_1;
struct C_5c3aa0_2 {
    void sub_05c3b50();
};
struct C_5c3aa0 {
    void f_5c3aa0();
    char _0[0x10];
    C_5c3aa0_2 m10;
    char _11[0x3a3];
    float m3b4;
    unsigned char m3b8;
    char _3b9[0x3];
    float m3bc;
    unsigned char m3c0;
    char _3c1[0x3];
    float m3c4;
    unsigned char m3c8;
};
struct C_5c3aa0_1 {
    float m0;
};
extern C_5c3aa0_1 data_1cc6e88;
void C_5c3aa0::f_5c3aa0() {
    m10.sub_05c3b50();
    if (m3b8 != 0) {
        float s0_2 = m3b4 - data_1cc6e88.m0;
        m3b4 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
    if (m3c0 != 0) {
        float s0_5 = m3bc - data_1cc6e88.m0;
        m3bc = (s0_5 < 0.0f ? 0.0f : s0_5);
    }
    if (m3c8 != 0) {
        float s0_8 = m3c4 - data_1cc6e88.m0;
        m3c4 = (s0_8 < 0.0f ? 0.0f : s0_8);
    }
}
}

namespace at_5c3ea0 {
struct C_5c3ea0_0;
struct C_5c3ea0_1;
struct C_5c3ea0_2;
struct C_5c3ea0_3;
struct C_5c3ea0_4;
struct C_5c3ea0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_5c3ea0_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x68];
    unsigned mac;
};
struct C_5c3ea0_2 {
    C_5c3ea0_1* m0;
};
struct C_5c3ea0_3 {
    void* m0;
    C_5c3ea0_1* m8;
    Owner* m10;
    char _18[0x8];
    C_5c3ea0_0* m20;
    char _28[0x10];
};
struct C_5c3ea0_4 {
    C_5c3ea0_1* m0;
    Owner* m8;
};
void sub_00321e0(void*, void*, void*, unsigned);
void sub_05befc0(void*) noexcept;
extern char data_1b9e900;
void f_5c3ea0(void* x0, C_5c3ea0_4* x1) {
    C_5c3ea0_0* x0_1p;
    Owner* x19_1;
    unsigned x3_1;
    C_5c3ea0_1* x8_1;
    C_5c3ea0_1* x8_2;
    Owner* x9_4;
    C_5c3ea0_2 fr38;
    C_5c3ea0_3 fr0;
    x8_1 = x1->m0;
    x8_1->m40 = x8_1->m40 | 512;
    x8_2 = x1->m0;
    x19_1 = x1->m8;
    x3_1 = x8_2->mac;
    fr38.m0 = x8_2;
    if (x19_1) {
        x19_1->__add_shared();
        x9_4 = x19_1;
    } else {
        x9_4 = nullptr;
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b9e900;
    fr0.m8 = x8_2;
    fr0.m10 = x9_4;
    if (x9_4) {
        x9_4->__add_shared();
    }
    fr0.m20 = (C_5c3ea0_0*)&fr0;
    {
    auto c42_ = [&]() INLINE {
        C_5c3ea0_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
        sub_05befc0(x19_1);
    };
    Guard<decltype(c42_)> c42{c42_, true};
    sub_00321e0(x0, &fr38, &fr0, x3_1);
    c42.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    sub_05befc0(x19_1);
}
}

namespace at_5c40f0 {
struct C_5c40f0;
struct C_5c40f0_1;
struct C_5c40f0_2;
struct C_5c40f0 {
    C_5c40f0_1 f_5c40f0();
    char _0[0x8];
    C_5c40f0_2* m8;
};
struct C_5c40f0_1 {
    C_5c40f0_1() {}
    C_5c40f0_1(const C_5c40f0_1&);
    void* m0;
};
struct C_5c40f0_2 {
    void sub_05c35d0();
    char _0[0x40];
    unsigned m40;
};
C_5c40f0_1 C_5c40f0::f_5c40f0() {
    C_5c40f0_1 result;
    C_5c40f0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742359) == 535) {
        x0_1->sub_05c35d0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_5c48e0 {
struct C_5c48e0_1;
struct C_5c48e0;
struct C_5c48e0_1 {
    void sub_05c2bd0(unsigned);
};
struct C_5c48e0 {
    void f_5c48e0();
    char _0[0xff0];
    C_5c48e0_1 mff0;
    char _ff1[0xea3];
    float m1e94;
};
void C_5c48e0::f_5c48e0() {
    if (!(m1e94 <= 0.0f)) {
        return;
    }
    mff0.sub_05c2bd0(0);
}
}

namespace at_5c4910 {
struct C_5c4910_1;
struct C_5c4910;
struct C_5c4910_1 {
    void sub_05c2f40();
    char _0[0x3d0];
};
struct C_5c4910 {
    void f_5c4910();
    char _0[0x12d0];
    C_5c4910_1 m12d0;
    char _16a0[0x7a0];
    unsigned char m1e40;
};
void C_5c4910::f_5c4910() {
    unsigned long x21_1 = 0;
    C_5c4910_1* x19_1 = &m12d0;
    while (x21_1 < (unsigned long)m1e40) {
        x19_1->sub_05c2f40();
        x21_1 = x21_1 + 1;
        x19_1 = x19_1 + 1;
    }
}
}

namespace at_5c4970 {
struct C_5c4970_1;
struct C_5c4970;
struct C_5c4970_1 {
    void sub_05c2bd0(unsigned);
};
struct C_5c4970 {
    unsigned sub_05cc100();
    void f_5c4970();
    char _0[0xff0];
    C_5c4970_1 mff0;
    char _ff1[0xeab];
    float m1e9c;
};
void C_5c4970::f_5c4970() {
    if (!(sub_05cc100() >> 0 & 1)) {
        return;
    }
    if (!(m1e9c <= 0.0f)) {
        mff0.sub_05c2bd0(4);
        return;
    }
    mff0.sub_05c2bd0(0);
}
}

namespace at_5c49c0 {
struct C_5c49c0;
struct C_5c49c0_1;
struct C_5c49c0 {
    void f_5c49c0();
    char _0[0x1250];
    C_5c49c0_1* m1250;
};
struct C_5c49c0_1 {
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
void C_5c49c0::f_5c49c0() {
    m1250->v21(0);
}
}

namespace at_5c5170 {
struct C_5c5170_1;
struct C_5c5170;
struct C_5c5170_2;
struct C_5c5170_1 {
    void sub_05cbfd0();
    char _0[0x3d0];
};
struct C_5c5170 {
    void f_5c5170();
    char _0[0x1250];
    C_5c5170_2* m1250;
    char _1258[0x78];
    C_5c5170_1 m12d0;
    char _16a0[0x7a0];
    unsigned char m1e40;
};
struct C_5c5170_2 {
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
void C_5c5170::f_5c5170() {
    m1250->v21(0);
    unsigned long x21_1 = 0;
    C_5c5170_1* x19_2 = &m12d0;
    while (x21_1 < (unsigned long)m1e40) {
        x19_2->sub_05cbfd0();
        x21_1 = x21_1 + 1;
        x19_2 = x19_2 + 1;
    }
}
}

namespace at_5c51e0 {
struct C_5c51e0_2;
struct C_5c51e0_3;
struct C_5c51e0_4;
struct C_5c51e0_1;
struct C_5c51e0;
struct C_5c51e0_2 {
    unsigned sub_05c2f80();
};
struct C_5c51e0_3 {
    unsigned sub_05c2f80();
};
struct C_5c51e0_4 {
    unsigned sub_05c2f80();
};
struct C_5c51e0_1 {
    void sub_05c2bd0(unsigned);
};
struct C_5c51e0 {
    void f_5c51e0();
    char _0[0xff0];
    C_5c51e0_1 mff0;
    char _ff1[0x2df];
    C_5c51e0_2 m12d0;
    char _12d1[0x3cf];
    C_5c51e0_3 m16a0;
    char _16a1[0x3cf];
    C_5c51e0_4 m1a70;
};
void C_5c51e0::f_5c51e0() {
    if (!(m12d0.sub_05c2f80() >> 0 & 1) || !(m16a0.sub_05c2f80() >> 0 & 1) || !(m1a70.sub_05c2f80() >> 0 & 1)) {
        return;
    }
    mff0.sub_05c2bd0(2);
}
}

namespace at_5c5310 {
struct C_5c5310_1;
struct C_5c5310;
struct C_5c5310_1 {
    void sub_05c2bd0(unsigned);
};
struct C_5c5310 {
    void f_5c5310();
    char _0[0xff0];
    C_5c5310_1 mff0;
    char _ff1[0xeab];
    float m1e9c;
};
void C_5c5310::f_5c5310() {
    if (!(m1e9c <= 0.0f)) {
        return;
    }
    mff0.sub_05c2bd0(5);
}
}

namespace at_5c5330 {
struct C_5c5330_2;
struct C_5c5330;
struct C_5c5330_3;
struct C_5c5330_1;
struct C_5c5330_2 {
    void sub_07c62b0(void*) noexcept;
};
struct C_5c5330 {
    void f_5c5330() noexcept;
    char _0[0x80];
    C_5c5330_1* m80;
    char _88[0x1dd8];
    C_5c5330_2 m1e60;
};
struct C_5c5330_3 {
};
struct C_5c5330_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5c5330_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_5c5330::f_5c5330() noexcept {
    void* x1_1;
    C_5c5330_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x1_1 = &x20_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    m1e60.sub_07c62b0(x1_1);
}
}

namespace at_5c5390 {
struct C_5c5390_2;
struct C_5c5390_1;
struct C_5c5390;
struct C_5c5390_2 {
    unsigned sub_07c6490();
};
struct C_5c5390_1 {
    void sub_05c2bd0(unsigned);
};
struct C_5c5390 {
    void f_5c5390();
    char _0[0xff0];
    C_5c5390_1 mff0;
    char _ff1[0xe6f];
    C_5c5390_2 m1e60;
};
void C_5c5390::f_5c5390() {
    if (m1e60.sub_07c6490() >> 0 & 1) {
        mff0.sub_05c2bd0(0);
        return;
    }
}
}

namespace at_5c53d0 {
struct C_5c53d0;
struct C_5c53d0_1;
struct C_5c53d0 {
    void f_5c53d0();
    char _0[0x1e68];
    C_5c53d0_1* m1e68;
    void* m1e70;
    char _1e78[0xc];
    unsigned m1e84;
};
struct C_5c53d0_1 {
    void sub_07c6380(void*, void*);
};
void C_5c53d0::f_5c53d0() {
    m1e84 = 0;
    m1e68->sub_07c6380(m1e70, &nn::util::Vector3f::ConstantZero);
}
}

namespace at_5c53f0 {
struct C_5c53f0_1;
struct C_5c53f0;
struct C_5c53f0_1 {
    float sub_05cbe90(float);
    char _0[0x3d0];
};
struct C_5c53f0 {
    void f_5c53f0();
    char _0[0x12d0];
    C_5c53f0_1 m12d0;
    char _16a0[0x7a0];
    unsigned char m1e40;
};
void C_5c53f0::f_5c53f0() {
    unsigned x8_2 = m1e40;
    if (x8_2 != 0) {
        float s8_1 = (float)(int)(x8_2 - 1) * 0.10000000149011612f;
        C_5c53f0_1* x19_1 = &m12d0;
        unsigned long x21_1 = 0;
        do {
            x19_1->sub_05cbe90(s8_1);
            s8_1 = s8_1 + -0.10000000149011612f;
            x21_1 = x21_1 + 1;
            x19_1 = x19_1 + 1;
        } while (x21_1 < (unsigned long)m1e40);
    }
}
}

namespace at_5c5d50 {
struct C_5c5d50;
struct C_5c5d50_1;
struct C_5c5d50_2;
struct C_5c5d50_3;
struct C_5c5d50 {
    void sub_05ca7c0(unsigned, float);
    void sub_05ca950(void*);
    void f_5c5d50(unsigned char p1);
    char _0[0x230];
    C_5c5d50_2* m230;
    char _238[0x8];
    C_5c5d50_3* m240;
    char _248[0x98];
    unsigned char m2e0;
};
struct C_5c5d50_1 {
    void* m0;
    unsigned long m8;
};
struct C_5c5d50_2 {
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
struct C_5c5d50_3 {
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
extern char data_16dbfb9;
void C_5c5d50::f_5c5d50(unsigned char p1) {
    C_5c5d50_1 fr0;
    C_5c5d50_2* x0_1 = m230;
    x0_1->v21(1);
    C_5c5d50_3* x0_2 = m240;
    x0_2->v21(1);
    if (p1 != 0) {
        sub_05ca7c0(0, 0.16666699945926666f);
    }
    if (m2e0 == 0) {
        fr0.m0 = &data_16dbfb9;
        fr0.m8 = 6;
        sub_05ca950(&fr0);
    }
}
}

namespace at_5c5df0 {
struct C_5c5df0;
struct C_5c5df0_1;
struct C_5c5df0_2;
struct C_5c5df0 {
    void sub_05ca7c0(unsigned, float);
    void f_5c5df0();
    char _0[0x230];
    C_5c5df0_1* m230;
    char _238[0x8];
    C_5c5df0_2* m240;
    char _248[0x16c];
    float m3b4;
    unsigned char m3b8;
};
struct C_5c5df0_1 {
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
struct C_5c5df0_2 {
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
void C_5c5df0::f_5c5df0() {
    m230->v21(1);
    m240->v21(1);
    sub_05ca7c0(1, 0.0f);
    m3b4 = 0.166667f;
    m3b8 = 1;
}
}

namespace at_5c5f70 {
struct C_5c5f70 {
    void sub_05c94c0(unsigned);
    void f_5c5f70();
    char _0[0x2e0];
    unsigned char m2e0;
    char _2e1[0x6f];
    Wide m350;
    char _360[0x21];
    unsigned char m381;
    char _382[0x42];
    float m3c4;
};
void C_5c5f70::f_5c5f70() {
    if (m2e0 == 0 && m381 != 0) {
        sub_05c94c0(1);
        return;
    }
    if (!(m3c4 <= 0.0f)) {
        return;
    }
    put16(m350, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m381 = 0;
    sub_05c94c0(1);
}
}

namespace at_5c6120 {
struct C_5c6120;
struct C_5c6120_1;
struct C_5c6120 {
    void sub_05c94c0(unsigned);
    void f_5c6120();
    char _0[0x220];
    C_5c6120_1* m220;
    char _228[0xb9];
    unsigned char m2e1;
};
struct C_5c6120_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_5c6120::f_5c6120() {
    if (m2e1 != 7) {
        unsigned x0_2 = m220->v20();
        if (m220->v23(x0_2 & 1) >> 0 & 1) {
            sub_05c94c0(1);
            return;
        }
        return;
    }
    sub_05c94c0(1);
}
}

namespace at_5c6190 {
struct C_5c6190;
struct C_5c6190_1;
struct C_5c6190_2;
struct C_5c6190_3;
struct C_5c6190_4;
struct C_5c6190 {
    void sub_05c9df0(void*);
    void sub_05ca7c0(unsigned, float);
    void f_5c6190(unsigned char p1);
    char _0[0x1f0];
    C_5c6190_4* m1f0;
    Owner* m1f8;
    char _200[0x30];
    C_5c6190_2* m230;
    char _238[0x8];
    C_5c6190_3* m240;
    char _248[0x98];
    unsigned char m2e0;
};
struct C_5c6190_1 {
    void* m0;
    unsigned long m8;
};
struct C_5c6190_2 {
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
struct C_5c6190_3 {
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
struct C_5c6190_4 {
    char _0[0x1e40];
    unsigned char m1e40;
};
extern char data_16dbfb9;
void C_5c6190::f_5c6190(unsigned char p1) {
    unsigned x1_3;
    C_5c6190_1 fr0;
    C_5c6190_2* x0_1 = m230;
    x0_1->v21(0);
    C_5c6190_3* x0_2 = m240;
    x0_2->v21(1);
    if (m2e0 != 0) {
        x1_3 = 4;
    } else {
        C_5c6190_4* x8_11 = m1f0;
        Owner* x21_1 = m1f8;
        if (x21_1) {
            x21_1->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x8_11);
        if (x21_1) {
            x21_1->__release_shared();
        }
        x1_3 = 4;
        if (x22_1) {
            x1_3 = (m1f0->m1e40 == 1 ? 6 : x1_3);
        }
    }
    sub_05ca7c0(x1_3, 0.0f);
    if (p1 != 1 && m2e0 == 0) {
        fr0.m0 = &data_16dbfb9;
        fr0.m8 = 6;
        sub_05c9df0(&fr0);
    }
}
}

namespace at_5c62e0 {
struct C_5c62e0;
struct C_5c62e0_1;
struct C_5c62e0 {
    void sub_05ca950(void*);
    void f_5c62e0(unsigned p1);
    char _0[0x2e0];
    unsigned char m2e0;
};
struct C_5c62e0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16dbfb9;
void C_5c62e0::f_5c62e0(unsigned p1) {
    C_5c62e0_1 fr0;
    if ((p1 & 255) == 1 || m2e0 != 0) {
        return;
    }
    fr0.m0 = &data_16dbfb9;
    fr0.m8 = 6;
    sub_05ca950(&fr0);
}
}

namespace at_5c6330 {
struct C_5c6330;
struct C_5c6330_1;
struct C_5c6330_2;
struct C_5c6330 {
    void sub_05ca7c0(unsigned, float);
    void f_5c6330();
    char _0[0x230];
    C_5c6330_1* m230;
    char _238[0x8];
    C_5c6330_2* m240;
    char _248[0x168];
    unsigned char m3b0;
    char _3b1[0xf];
    unsigned char m3c0;
};
struct C_5c6330_1 {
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
struct C_5c6330_2 {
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
void C_5c6330::f_5c6330() {
    m230->v21(0);
    m240->v21(0);
    m3c0 = 1;
    m3b0 = 0;
    sub_05ca7c0(5, 0.0f);
}
}

namespace at_5c6390 {
struct C_5c6390;
struct C_5c6390_1;
struct C_5c6390 {
    void sub_05c9df0(void*);
    void f_5c6390();
    char _0[0x3b0];
    unsigned char m3b0;
    char _3b1[0x3];
    unsigned m3b4;
    unsigned char m3b8;
    char _3b9[0x3];
    float m3bc;
};
struct C_5c6390_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c8350;
void C_5c6390::f_5c6390() {
    unsigned x8_1;
    unsigned x8_6;
    C_5c6390_1 fr0;
    x8_1 = m3b0;
    if (x8_1 == 1) {
        goto L5c63f4;
    }
n1:;
    if (x8_1 != 0 || !(m3bc <= 0.0f)) {
        goto L5c6408;
    }
n3:;
    fr0.m0 = &data_16c8350;
    fr0.m8 = 4;
    sub_05c9df0(&fr0);
    m3b4 = 1056964608;
    x8_6 = 1;
    m3b8 = x8_6;
    goto L5c6404;
L5c63f4:;
    if (!(*(float*)&m3b4 <= 0.0f)) {
        goto L5c6408;
    }
n4:;
    x8_6 = 2;
L5c6404:;
    m3b0 = x8_6;
L5c6408:;
}
}

namespace at_5c6420 {
struct C_5c6420;
struct C_5c6420_1;
struct C_5c6420_2;
struct C_5c6420_3;
struct C_5c6420_4;
struct C_5c6420_5;
struct C_5c6420 {
    void sub_05c9df0(void*);
    void f_5c6420();
    char _0[0x200];
    C_5c6420_2* m200;
    char _208[0x8];
    C_5c6420_5* m210;
    char _218[0x18];
    C_5c6420_3* m230;
    char _238[0x8];
    C_5c6420_4* m240;
    char _248[0x160];
    unsigned char m3a8;
};
struct C_5c6420_1 {
    void* m0;
    unsigned long m8;
};
struct C_5c6420_2 {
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
struct C_5c6420_3 {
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
struct C_5c6420_4 {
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
struct C_5c6420_5 {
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
extern char data_16ea4f7;
void C_5c6420::f_5c6420() {
    C_5c6420_1 fr0;
    C_5c6420_2* x0_1 = m200;
    x0_1->v21(0);
    C_5c6420_3* x0_2 = m230;
    x0_2->v21(0);
    C_5c6420_4* x0_3 = m240;
    x0_3->v21(0);
    if (m3a8 != 0) {
        fr0.m0 = &data_16ea4f7;
        fr0.m8 = 5;
        sub_05c9df0(&fr0);
    }
    C_5c6420_5* x0_5 = m210;
    bool x8_11 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 & 0xfffffffe;
    if (x8_11 != isActive((const void*)x0_5)) {
        [&]() INLINE noexcept { x0_5->v10(); }();
    }
}
}

namespace at_5c8ea0 {
struct C_5c8ea0_0;
struct C_5c8ea0_1;
struct C_5c8ea0_2;
struct C_5c8ea0_0 {
    void* m0;
};
struct C_5c8ea0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned long m20;
};
struct C_5c8ea0_2 {
    char _0[0x18];
    unsigned long m18;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_5c8ea0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_5c8ea0(C_5c8ea0_1* x0, C_5c8ea0_2* x1) noexcept {
    C_5c8ea0_0* x0_3;
    C_5c8ea0_1* x19_1;
    unsigned long x2_1;
    x0->m0 = nullptr;
    x0->m20 = 0;
    x0->m8 = nullptr;
    x0->m18 = nullptr;
    x0->m10 = nullptr;
    x2_1 = x1->m18;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e564e);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_3, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x19_1 = x0;
    x0->m20 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x19_1, x1, x2_1);
        x19_1 = (C_5c8ea0_1*)((char*)x19_1 + x19_1->m20);
    }
    *(unsigned char*)x19_1 = 0;
}
}

namespace at_5c9360 {
struct C_5c9360;
struct C_5c9360_1;
struct C_5c9360_2;
struct C_5c9360_3;
struct C_5c9360_4;
struct C_5c9360_5;
struct C_5c9360 {
    void sub_05c94c0(unsigned) noexcept;
    void f_5c9360(void* x1, void* x2) noexcept;
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x1d2];
    C_5c9360_4* m1f0;
    void* m1f8;
    char _200[0xd0];
    C_5c9360_5* m2d0;
};
struct C_5c9360_1 {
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
    virtual bool v22();
};
struct C_5c9360_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool v8(unsigned);
};
struct C_5c9360_3 {
    char _0[0xa0];
    unsigned long ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_5c9360_4 {
    void sub_05c2830(void*, void*, unsigned) noexcept;
};
struct C_5c9360_5 {
    char _0[0x78];
    C_5c9360_1* m78;
    char _80[0x8];
    C_5c9360_3* m88;
    char _90[0x38];
    int mc8;
};
void C_5c9360::f_5c9360(void* x1, void* x2) noexcept {
    C_5c9360_1* x0_1;
    bool x0_2;
    C_5c9360_2* x0_5;
    void* x22_1;
    unsigned x8_1;
    C_5c9360_3* x8_2;
    C_5c9360_4* x8_5;
    C_5c9360_5* x9_1;
    unsigned long x9_4;
    x8_1 = m1d;
    if (x8_1 != 6) {
        if (x8_1 == 2) {
            x9_1 = m2d0;
            x8_2 = x9_1->m88;
            if (!x8_2) {
                x0_1 = x9_1->m78;
                x0_2 = x0_1->v22();
L5c93a8:;
                if (x0_2) {
                    sub_05c94c0(1);
                    return;
                }
                return;
            }
            x9_4 = (long)x9_1->mc8;
            if (x9_4 >> 31 & 1 || (int)x8_2->mb8 <= (int)x9_4) {
                return;
            }
            x0_5 = *(C_5c9360_2**)((char*)x8_2->ma0 + (x9_4 << 3));
            if (x0_5) {
                x0_2 = x0_5->v8(0);
                goto L5c93a8;
            }
            return;
        }
        x8_5 = m1f0;
        x22_1 = m1f8;
        if (!isAlive(Copy((const void*)x8_5, (Owner*)x22_1))) {
            return;
        }
        m1f0->sub_05c2830(x1, x2, 0);
        return;
    }
}
}

namespace at_5c94c0 {
struct C_5c94c0_1;
struct C_5c94c0;
struct C_5c94c0_1 {
    void sub_05c3040(unsigned);
};
struct C_5c94c0 {
    unsigned sub_05c2f80();
    void f_5c94c0(unsigned p1);
    char _0[0x10];
    C_5c94c0_1 m10;
    char _11[0x397];
    unsigned char m3a8;
};
void C_5c94c0::f_5c94c0(unsigned p1) {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m3a8 = p1 & 1;
    m10.sub_05c3040(6);
}
}

namespace at_5c9cc0 {
struct C_5c9cc0;
struct C_5c9cc0_1;
struct C_5c9cc0 {
    void sub_05c9df0(void*);
    void f_5c9cc0(unsigned p1, V4 q0);
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x2f2];
    V4 m310;
    char _320[0x10];
    V4 m330;
    unsigned m340;
};
struct C_5c9cc0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16dbfb0;
void C_5c9cc0::f_5c9cc0(unsigned p1, V4 q0) {
    C_5c9cc0_1 fr0;
    if ((m1d & 254) == 2) {
        V4 q1_1 = m310;
        V4 q2_3 = vDot(q1_1, q0);
        if (!(vGet(q2_3, 0) >= 0.0f)) {
            m330 = vUnit(vAdd(vUnit(vMix(vSub(q1_1, vMul(q0, vDup(vOne(vGet(q2_3, 0) + vGet(q2_3, 0)), 0))), vOne(0.0f), 0, 4, 2, 3)), m330));
            if ((unsigned long)p1 >> 0 & 1 && m340 == 0) {
                fr0.m0 = &data_16dbfb0;
                fr0.m8 = 8;
                sub_05c9df0(&fr0);
            }
            m340 = m340 + 1;
        }
    }
}
}

namespace at_5ca500 {
struct C_5ca500_0 {
    char _0[0x1d];
    unsigned char m1d;
    char _1e[0x396];
    float m3b4;
};
void sub_05c94c0(unsigned, unsigned);
unsigned f_5ca500(C_5ca500_0* x0, V4 q0) {
    if (!(vGet(q0, 1) <= 0.5f)) {
        return 0;
    }
    if (x0->m1d == 3) {
        return 1;
    }
    if (!(x0->m3b4 <= 0.0f)) {
        return 1;
    }
    sub_05c94c0((unsigned)(unsigned long)x0, 1);
    return 0;
}
}

namespace at_5cb040 {
struct C_5cb040;
struct C_5cb040_1;
struct C_5cb040 {
    void f_5cb040();
    char _0[0x18];
    C_5cb040_1* m18;
};
struct C_5cb040_1 {
    virtual void v0();
    virtual void v1();
};
void C_5cb040::f_5cb040() {
    C_5cb040_1* x0_1 = m18;
    if (x0_1) {
        x0_1->v1();
        return;
    }
}
}

namespace at_5cbe90 {
struct C_5cbe90_1;
struct C_5cbe90;
struct C_5cbe90_1 {
    void sub_05c3040(unsigned);
};
struct C_5cbe90 {
    unsigned sub_05c2f80();
    void f_5cbe90(float s0);
    char _0[0x10];
    C_5cbe90_1 m10;
    char _11[0x3ab];
    float m3bc;
    unsigned char m3c0;
};
void C_5cbe90::f_5cbe90(float s0) {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m3bc = s0;
    m3c0 = 0;
    m10.sub_05c3040(5);
}
}

namespace at_5cbf90 {
struct C_5cbf90_1;
struct C_5cbf90;
struct C_5cbf90_1 {
    void sub_05c3040(unsigned);
};
struct C_5cbf90 {
    unsigned sub_05c2f80();
    void f_5cbf90();
    char _0[0x10];
    C_5cbf90_1 m10;
};
void C_5cbf90::f_5cbf90() {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m10.sub_05c3040(4);
}
}

namespace at_5cbfd0 {
struct C_5cbfd0_1;
struct C_5cbfd0;
struct C_5cbfd0_1 {
    void sub_05c3040(unsigned);
};
struct C_5cbfd0 {
    unsigned sub_05c2f80();
    void f_5cbfd0();
    char _0[0x10];
    C_5cbfd0_1 m10;
};
void C_5cbfd0::f_5cbfd0() {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m10.sub_05c3040(3);
}
}

namespace at_5cc010 {
struct C_5cc010_1;
struct C_5cc010_0;
struct C_5cc010_1 {
};
struct C_5cc010_0 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5cc010_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
void* f_5cc010(C_5cc010_0* x0) noexcept {
    void* x0_3;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x0_3 = &x0->mb0;
    } else {
        x0_3 = &nn::util::Vector3f::ConstantZero;
    }
    return x0_3;
}
}

namespace at_5cc100 {
struct C_5cc100_2;
struct C_5cc100;
struct C_5cc100_1;
struct C_5cc100_2 {
    C_5cc100_1* m0;
    char _8[0xb9];
    unsigned char mc1;
    char _c2[0x30e];
};
struct C_5cc100 {
    unsigned f_5cc100();
    char _0[0x14f0];
    C_5cc100_2 m14f0;
    char _18c0[0x580];
    unsigned char m1e40;
};
struct C_5cc100_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual bool v23(unsigned);
};
unsigned C_5cc100::f_5cc100() {
    C_5cc100_1* x0_1;
    unsigned x0_2;
    unsigned x0_5;
    unsigned long x20_1;
    C_5cc100_2* x21_1;
    unsigned char x8_2;
    x8_2 = m1e40;
    if (x8_2 == 0) {
        goto L5cc178;
    }
n1:;
    x20_1 = 0;
    x21_1 = &m14f0;
L5cc12c:;
    if (x21_1->mc1 == 7) {
        goto L5cc168;
    }
n2:;
    x0_1 = x21_1->m0;
    x0_2 = x0_1->v20();
    if (!x21_1->m0->v23(x0_2 & 1)) {
        goto L5cc18c;
    }
n3:;
    x8_2 = m1e40;
L5cc168:;
    x20_1 = x20_1 + 1;
    x21_1 = x21_1 + 1;
    if (x20_1 < (unsigned long)(unsigned char)x8_2) {
        goto L5cc12c;
    }
L5cc178:;
    x0_5 = 1;
L5cc17c:;
    return x0_5;
L5cc18c:;
    x0_5 = 0;
    goto L5cc17c;
}
}

namespace at_5cc1a0 {
struct C_5cc1a0_1;
struct C_5cc1a0;
struct C_5cc1a0_1 {
    void sub_05c3040(unsigned);
};
struct C_5cc1a0 {
    unsigned sub_05c2f80();
    void f_5cc1a0();
    char _0[0x10];
    C_5cc1a0_1 m10;
};
void C_5cc1a0::f_5cc1a0() {
    if (sub_05c2f80() >> 0 & 1) {
        return;
    }
    m10.sub_05c3040(0);
}
}

namespace at_5cc1e0 {
struct C_5cc1e0_0 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_5cc1e0_0 data_1c341f8;
float f_5cc1e0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    return (float)x9_5 * 2.3283064365386963e-10f * 1.3333330154418945f + 0.6666669845581055f;
}
}

}
// family 0x05c13d0 _ZN3per9at_5c13d08C_5c13d08f_5c13d0Ev
// family 0x05c2550 _ZN3per9at_5c25508C_5c25508f_5c2550Ev
// family 0x05c2580 _ZN3per9at_5c25808C_5c25808f_5c2580Ev
// family 0x05c2720 _ZN3per9at_5c27208C_5c27208f_5c2720Ev
// family 0x05c2da0 _ZN3per9at_5c2da08C_5c2da08f_5c2da0EPNS0_10C_5c2da0_1E
// family 0x05c2e40 _ZN3per9at_5c2e408C_5c2e408f_5c2e40EPNS0_10C_5c2e40_1E
// family 0x05c2f40 _ZN3per9at_5c2f408C_5c2f408f_5c2f40Ev
// family 0x05c2f80 _ZN3per9at_5c2f808C_5c2f808f_5c2f80Ev
// family 0x05c35d0 _ZN3per9at_5c35d08C_5c35d08f_5c35d0Ev
// family 0x05c3610 _ZN3per9at_5c36108C_5c36108f_5c3610Ev
// family 0x05c38d0 _ZN3per9at_5c38d08C_5c38d08f_5c38d0EDv4_ff
// family 0x05c39b0 _ZN3per9at_5c39b08C_5c39b08f_5c39b0Ev
// family 0x05c3aa0 _ZN3per9at_5c3aa08C_5c3aa08f_5c3aa0Ev
// family 0x05c3ea0 _ZN3per9at_5c3ea08f_5c3ea0EPvPNS0_10C_5c3ea0_4E
// family 0x05c40f0 _ZN3per9at_5c40f08C_5c40f08f_5c40f0Ev
// family 0x05c48e0 _ZN3per9at_5c48e08C_5c48e08f_5c48e0Ev
// family 0x05c4910 _ZN3per9at_5c49108C_5c49108f_5c4910Ev
// family 0x05c4970 _ZN3per9at_5c49708C_5c49708f_5c4970Ev
// family 0x05c49c0 _ZN3per9at_5c49c08C_5c49c08f_5c49c0Ev
// family 0x05c5170 _ZN3per9at_5c51708C_5c51708f_5c5170Ev
// family 0x05c51e0 _ZN3per9at_5c51e08C_5c51e08f_5c51e0Ev
// family 0x05c5310 _ZN3per9at_5c53108C_5c53108f_5c5310Ev
// family 0x05c5330 _ZN3per9at_5c53308C_5c53308f_5c5330Ev
// family 0x05c5390 _ZN3per9at_5c53908C_5c53908f_5c5390Ev
// family 0x05c53d0 _ZN3per9at_5c53d08C_5c53d08f_5c53d0Ev
// family 0x05c53f0 _ZN3per9at_5c53f08C_5c53f08f_5c53f0Ev
// family 0x05c5d50 _ZN3per9at_5c5d508C_5c5d508f_5c5d50Eh
// family 0x05c5df0 _ZN3per9at_5c5df08C_5c5df08f_5c5df0Ev
// family 0x05c5f70 _ZN3per9at_5c5f708C_5c5f708f_5c5f70Ev
// family 0x05c6120 _ZN3per9at_5c61208C_5c61208f_5c6120Ev
// family 0x05c6190 _ZN3per9at_5c61908C_5c61908f_5c6190Eh
// family 0x05c62e0 _ZN3per9at_5c62e08C_5c62e08f_5c62e0Ej
// family 0x05c6330 _ZN3per9at_5c63308C_5c63308f_5c6330Ev
// family 0x05c6390 _ZN3per9at_5c63908C_5c63908f_5c6390Ev
// family 0x05c6420 _ZN3per9at_5c64208C_5c64208f_5c6420Ev
// family 0x05c8ea0 _ZN3per9at_5c8ea08f_5c8ea0EPNS0_10C_5c8ea0_1EPNS0_10C_5c8ea0_2E
// family 0x05c9360 _ZN3per9at_5c93608C_5c93608f_5c9360EPvS2_
// family 0x05c94c0 _ZN3per9at_5c94c08C_5c94c08f_5c94c0Ej
// family 0x05c9cc0 _ZN3per9at_5c9cc08C_5c9cc08f_5c9cc0EjDv4_f
// family 0x05ca500 _ZN3per9at_5ca5008f_5ca500EPNS0_10C_5ca500_0EDv4_f
// family 0x05cb040 _ZN3per9at_5cb0408C_5cb0408f_5cb040Ev
// family 0x05cbe90 _ZN3per9at_5cbe908C_5cbe908f_5cbe90Ef
// family 0x05cbf90 _ZN3per9at_5cbf908C_5cbf908f_5cbf90Ev
// family 0x05cbfd0 _ZN3per9at_5cbfd08C_5cbfd08f_5cbfd0Ev
// family 0x05cc010 _ZN3per9at_5cc0108f_5cc010EPNS0_10C_5cc010_0E
// family 0x05cc100 _ZN3per9at_5cc1008C_5cc1008f_5cc100Ev
// family 0x05cc1a0 _ZN3per9at_5cc1a08C_5cc1a08f_5cc1a0Ev
// family 0x05cc1e0 _ZN3per9at_5cc1e08f_5cc1e0Ev
