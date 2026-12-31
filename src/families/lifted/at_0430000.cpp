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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_430190 {
struct C_430190;
struct C_430190_1;
struct C_430190_2;
struct C_430190 {
    void f_430190(C_430190_2* x1);
    char _0[0x528];
    void* m528;
    C_430190_1* m530;
};
struct C_430190_1 {
    void sub_0428620();
};
struct C_430190_2 {
    void* m0;
    C_430190_1* m8;
};
LOCAL void C_430190::f_430190(C_430190_2* x1) {
    void* x8_1 = x1->m0;
    C_430190_1* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    m528 = x8_1;
    C_430190_1* x8_2 = m530;
    m530 = x9_1;
    x8_2->sub_0428620();
}
}

namespace at_4304c0 {
struct C_4304c0;
struct C_4304c0_1;
struct C_4304c0_2;
struct C_4304c0 {
    void sub_00d9070(unsigned, void*, unsigned);
    void f_4304c0(C_4304c0_2* x1);
};
struct C_4304c0_1 {
    void* m0;
    Owner* m8;
};
struct C_4304c0_2 {
    void* m0;
    Owner* m8;
};
void C_4304c0::f_4304c0(C_4304c0_2* x1) {
    Owner* x19_1;
    C_4304c0_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_00d9070(5, &fr0, 1);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_4310a0 {
struct C_4310a0_3;
struct C_4310a0;
struct C_4310a0_1;
struct C_4310a0_2;
struct C_4310a0_3 {
    void sub_04301d0(unsigned);
};
struct C_4310a0 {
    void f_4310a0();
    char _0[0x1110];
    C_4310a0_3 m1110;
    char _1111[0x327];
    C_4310a0_2* m1438;
};
struct C_4310a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_4310a0_2 {
    void sub_042add0(void*, unsigned);
};
extern char data_16e11fb;
void C_4310a0::f_4310a0() {
    C_4310a0_1 fr0;
    m1110.sub_04301d0(0);
    C_4310a0_2* x0_2 = m1438;
    fr0.m0 = &data_16e11fb;
    fr0.m8 = 10;
    x0_2->sub_042add0(&fr0, 0);
}
}

namespace at_432470 {
struct C_432470;
struct C_432470_1;
struct C_432470_3;
struct C_432470_2;
struct C_432470_4;
struct C_432470 {
    void f_432470();
    char _0[0x80];
    C_432470_2* m80;
    char _88[0xf78];
    C_432470_1* m1000;
    char _1008[0x78];
    void* m1080;
    Owner* m1088;
    char _1090[0x354];
    unsigned m13e4;
    float m13e8;
    unsigned m13ec;
    unsigned m13f0;
};
struct C_432470_1 {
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
struct C_432470_3 {
    char _0[0x10];
    V4 m10;
};
struct C_432470_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_432470_3 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_432470_4 {
    void* m0;
    Owner* m8;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_432470_3 data_1cc6e10;
void C_432470::f_432470() {
    V4 q0_13;
    C_432470_1* x0_1;
    Owner* x20_1;
    C_432470_2* x20_2;
    Owner* x8_2;
    unsigned long x8_20;
    C_432470_3* x8_8;
    C_432470_4 fr0;
    x0_1 = m1000;
    fr0.m0 = m1080;
    x8_2 = m1088;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13e4 = 0;
    m13e8 = 1.0f;
    x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
        }
        x8_8 = &x20_2->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    q0_13 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_8->m10);
    x8_20 = (long)(atan2f(vGet(q0_13, 0), vGet(q0_13, 2)) * 2147483648.0f / 3.1415927410125732f);
    m13ec = (unsigned)x8_20;
    m13f0 = (unsigned)x8_20;
}
}

namespace at_432700 {
struct C_432700;
struct C_432700_1;
struct C_432700_2;
struct C_432700 {
    void f_432700();
    char _0[0x1000];
    C_432700_1* m1000;
    char _1008[0x48];
    void* m1050;
    Owner* m1058;
};
struct C_432700_1 {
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
struct C_432700_2 {
    void* m0;
    Owner* m8;
};
void C_432700::f_432700() {
    C_432700_1* x0_1;
    C_432700_1* x0_3;
    Owner* x19_2;
    void* x1_1;
    Owner* x8_4;
    C_432700_2 fr0;
    x0_1 = m1000;
    x1_1 = m1050;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1000;
        fr0.m0 = m1050;
        x8_4 = m1058;
        fr0.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_432f10 {
struct C_432f10_2;
struct C_432f10;
struct C_432f10_1;
struct C_432f10_2 {
    void sub_04301d0(unsigned);
};
struct C_432f10 {
    void f_432f10();
    char _0[0x1000];
    C_432f10_1* m1000;
    char _1008[0x108];
    C_432f10_2 m1110;
};
struct C_432f10_1 {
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
void C_432f10::f_432f10() {
    if (m1000->v23(0) >> 0 & 1) {
        m1110.sub_04301d0(3);
        return;
    }
}
}

namespace at_433f10 {
struct C_433f10 {
    void f_433f10();
    char _0[0x1498];
    unsigned char m1498;
};
void C_433f10::f_433f10() {
    m1498 = 0;
}
}

namespace at_433f20 {
struct C_433f20_3;
struct C_433f20;
struct C_433f20_1;
struct C_433f20_2;
struct C_433f20_3 {
};
struct C_433f20 {
    void f_433f20();
    char _0[0x1000];
    C_433f20_1* m1000;
    char _1008[0x88];
    void* m1090;
    Owner* m1098;
    char _10a0[0x300];
    C_433f20_3 m13a0;
};
struct C_433f20_1 {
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
    virtual bool v19(void*);
};
struct C_433f20_2 {
    void* m0;
    Owner* m8;
};
void C_433f20::f_433f20() {
    C_433f20_1* x0_1;
    C_433f20_1* x0_3;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_11;
    C_433f20_2 fr0;
    x0_1 = m1000;
    x1_1 = m1090;
    if (!x0_1->v19(x1_1)) {
        x0_3 = m1000;
        fr0.m0 = m1090;
        x8_11 = m1098;
        fr0.m8 = x8_11;
        if (x8_11) {
            x8_11->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    timerStart(&m13a0, randomNext() % 56 + 45);
}
}

namespace at_434540 {
struct C_434540_5;
struct C_434540_7;
struct C_434540;
struct C_434540_1;
struct C_434540_2;
struct C_434540_3;
struct C_434540_4;
struct C_434540_6;
struct C_434540_5 {
    void sub_04301d0(unsigned);
};
struct C_434540_7 {
};
struct C_434540 {
    unsigned sub_043b640(void*);
    void sub_043b8e0(unsigned, unsigned, void*, float, float, float);
    void f_434540();
    char _0[0x1000];
    C_434540_4* m1000;
    char _1008[0x108];
    C_434540_5 m1110;
    char _1111[0x293];
    short m13a4;
    short m13a6;
    C_434540_6* m13a8;
    char _13b0[0x60];
    C_434540_7 m1410;
};
struct C_434540_1 {
    float m0;
};
struct C_434540_2 {
    float m0;
};
struct C_434540_3 {
    float m0;
};
struct C_434540_4 {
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
    virtual float v25();
};
struct C_434540_6 {
    char _0[0x512];
    unsigned char m512;
};
extern C_434540_1 data_16af6d4;
extern C_434540_2 data_16af858;
extern C_434540_3 data_16aff04;
void C_434540::f_434540() {
    if (m13a8->m512 != 0) {
        m1110.sub_04301d0(1);
        return;
    }
    if ((int)m13a4 < (int)m13a6) {
        if (!(m1000->v25() <= 1.0f) || !(sub_043b640(&m1410) >> 0 & 1)) {
            sub_043b8e0(7, 25, &m1410, data_16af858.m0, data_16aff04.m0, data_16af6d4.m0);
            return;
        }
        m1110.sub_04301d0(6);
        return;
    }
    m1110.sub_04301d0(5);
}
}

namespace at_434b10 {
struct C_434b10_3;
struct C_434b10;
struct C_434b10_1;
struct C_434b10_2;
struct C_434b10_3 {
    void sub_04301d0(unsigned);
};
struct C_434b10 {
    void f_434b10();
    char _0[0x1000];
    C_434b10_2* m1000;
    char _1008[0x108];
    C_434b10_3 m1110;
    char _1111[0x31f];
    float m1430;
};
struct C_434b10_1 {
    float m0;
};
struct C_434b10_2 {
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
    virtual unsigned v23(unsigned, float, float, float);
};
extern C_434b10_1 data_16afea8;
void C_434b10::f_434b10() {
    float s0_1 = m1430;
    float s2_1 = data_16afea8.m0;
    float s1_3 = (0.0f - s0_1) * s2_1;
    float s0_2 = s0_1 + s1_3;
    m1430 = s0_2;
    if (m1000->v23(0, s0_2, s1_3, s2_1) >> 0 & 1) {
        m1110.sub_04301d0(1);
        return;
    }
}
}

namespace at_4361b0 {
struct C_4361b0;
struct C_4361b0_2;
struct C_4361b0_1;
struct C_4361b0 {
    void f_4361b0();
    char _0[0x13a8];
    C_4361b0_1* m13a8;
    void* m13b0;
};
struct C_4361b0_2 {
    void sub_0bd3a50(unsigned);
};
struct C_4361b0_1 {
    char _0[0x330];
    C_4361b0_2 m330;
    char _331[0xc];
    unsigned char m33d;
    char _33e[0x1df];
    unsigned char m51d;
};
void C_4361b0::f_4361b0() {
    C_4361b0_1* x8_1 = m13a8;
    void* x20_1 = m13b0;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    C_4361b0_1* x8_4 = m13a8;
    if (x8_4->m33d - 1 <= 1u) {
        x8_4->m51d = 1;
        return;
    }
    x8_4->m330.sub_0bd3a50(5);
}
}

namespace at_4363e0 {
struct C_4363e0_0;
struct C_4363e0_1;
struct C_4363e0_0 {
    char _0[0x13a8];
    void* m13a8;
    char _13b0[0x34];
    unsigned m13e4;
    float m13e8;
};
struct C_4363e0_1 {
    C_4363e0_0* m0;
    Owner* m8;
};
void sub_0428620(void*) noexcept;
void sub_0bd81c0(void*);
LOCAL void f_4363e0(C_4363e0_1* x0) {
    Owner* x0_1;
    Owner* x19_1;
    C_4363e0_0* x20_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0428620(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m13e4 = 0;
        x20_2->m13e8 = 0.15f;
        cw.on = true;
        sub_0bd81c0(x20_2->m13a8);
        cw.on = false;
    }
    sub_0428620(x19_1);
}
}

namespace at_436610 {
struct C_436610_0 {
    void* m0;
    Owner* m8;
};
void sub_0428620(void*);
void sub_04301d0(void*, unsigned);
LOCAL void f_436610(C_436610_0* x0) {
    Owner* x19_1;
    void* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_04301d0(((char*)x20_2 + 4368), 1);
    }
    sub_0428620(x19_1);
}
}

namespace at_43c3f0 {
struct C_43c3f0_0;
struct C_43c3f0_1;
struct C_43c3f0_2;
struct C_43c3f0_0 {
    char _0[0x1499];
    unsigned char m1499;
};
struct C_43c3f0_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_43c3f0_2 {
    C_43c3f0_0* m0;
    Owner* m8;
};
void sub_0428620(void*) noexcept;
void sub_0429ae0(void*, void*, void*, void*);
void f_43c3f0(C_43c3f0_2* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    C_43c3f0_0* x22_2;
    unsigned short fre4_; C_43c3f0_1& fre4 = *(C_43c3f0_1*)&fre4_;
    fre4.m0 = p1;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c3_ = [&]() INLINE {
            sub_0428620(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0429ae0(x22_2, &fre4, x2, x3);
        c3.on = false;
        }
        if (*(unsigned char*)&fre4 != 3) {
            x22_2->m1499 = 1;
        }
    }
    sub_0428620(x19_1);
}
}

}
// family 0x0430190 _ZN3per9at_4301908C_4301908f_430190EPNS0_10C_430190_2E
// family 0x04304c0 _ZN3per9at_4304c08C_4304c08f_4304c0EPNS0_10C_4304c0_2E
// family 0x04310a0 _ZN3per9at_4310a08C_4310a08f_4310a0Ev
// family 0x0432470 _ZN3per9at_4324708C_4324708f_432470Ev
// family 0x0432700 _ZN3per9at_4327008C_4327008f_432700Ev
// family 0x0432f10 _ZN3per9at_432f108C_432f108f_432f10Ev
// family 0x0433f10 _ZN3per9at_433f108C_433f108f_433f10Ev
// family 0x0433f20 _ZN3per9at_433f208C_433f208f_433f20Ev
// family 0x0434540 _ZN3per9at_4345408C_4345408f_434540Ev
// family 0x0434b10 _ZN3per9at_434b108C_434b108f_434b10Ev
// family 0x04361b0 _ZN3per9at_4361b08C_4361b08f_4361b0Ev
// family 0x04363e0 _ZN3per9at_4363e08f_4363e0EPNS0_10C_4363e0_1E
// family 0x0436610 _ZN3per9at_4366108f_436610EPNS0_10C_436610_0E
// family 0x043c3f0 _ZN3per9at_43c3f08f_43c3f0EPNS0_10C_43c3f0_2EjPvS3_
