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
#include "actor/steps.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_6e0cd0 {
struct C_6e0cd0_6;
struct C_6e0cd0_5;
struct C_6e0cd0;
struct C_6e0cd0_1;
struct C_6e0cd0_2;
struct C_6e0cd0_3;
struct C_6e0cd0_4;
struct C_6e0cd0_6 {
};
struct C_6e0cd0_5 {
};
struct C_6e0cd0 {
    void sub_06d4f80(void*, void*);
    void sub_06e0ef0();
    unsigned f_6e0cd0();
    char _0[0x12e0];
    C_6e0cd0_4* m12e0;
    char _12e8[0x18];
    C_6e0cd0_3* m1300;
    char _1308[0x68];
    C_6e0cd0_5 m1370;
    char _1371[0x5f];
    C_6e0cd0_6 m13d0;
    char _13d1[0x1c];
    unsigned char m13ed;
    char _13ee[0x1f6];
    unsigned char m15e4;
    unsigned char m15e5;
    char _15e6[0x2];
    unsigned m15e8;
    char _15ec[0x8];
    unsigned char m15f4;
    char _15f5[0x3];
    unsigned m15f8;
    char _15fc[0xac];
    float m16a8;
    unsigned char m16ac;
};
struct C_6e0cd0_1 {
    void* m0;
    unsigned long m8;
};
struct C_6e0cd0_2 {
    unsigned sub_07c4680();
};
struct C_6e0cd0_3 {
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
struct C_6e0cd0_4 {
    char _0[0x288];
    unsigned char m288;
};
void sub_06e16a0();
extern char data_16d576c;
unsigned C_6e0cd0::f_6e0cd0() {
    C_6e0cd0_1 fr0;
    C_6e0cd0_2* ad0 = (C_6e0cd0_2*)&m13d0;
    if (m13ed == 3 && m15e4 != 0 && m12e0->m288 != 0) {
        m15e5 = 1;
        m15e8 = 0;
        m15f4 = 0;
        C_6e0cd0_3* x0_4 = m1300;
        m15f8 = 0;
        x0_4->v21(1);
        m16a8 = 0.166667f;
        m16ac = 1;
        sub_06e0ef0();
        sub_06e16a0();
        fr0.m0 = &data_16d576c;
        fr0.m8 = 5;
        sub_06d4f80(&fr0, &m1370);
    }
    return ad0->sub_07c4680() & 1;
}
}

namespace at_6e1da0 {
struct C_6e1da0;
struct C_6e1da0_1;
struct C_6e1da0 {
    unsigned f_6e1da0();
    char _0[0x1320];
    C_6e1da0_1* m1320;
};
struct C_6e1da0_1 {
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
    virtual unsigned v17();
    virtual void v18();
    virtual unsigned v19();
};
unsigned sub_019e660(unsigned);
extern char data_16f6ef0;
unsigned C_6e1da0::f_6e1da0() {
    unsigned x20_1 = m1320->v17() * 100;
    unsigned x8_6 = (unsigned)((int)x20_1 / (int)m1320->v19());
    return ((sub_019e660(*(unsigned char*)((char*)&data_16f6ef0 + ((int)x8_6 < 50 ? (unsigned long)((int)x8_6 < 20 ? 280 : 279) : 277))) & 1) != 0 ? 2 : 1);
}
}

namespace at_6e1e20 {
struct C_6e1e20;
struct C_6e1e20_1;
struct C_6e1e20_2;
struct C_6e1e20_3;
struct C_6e1e20 {
    bool sub_06e0db0(void*, void*, float) noexcept;
    bool f_6e1e20() noexcept;
    char _0[0x80];
    C_6e1e20_2* m80;
    char _88[0x12f8];
    V4 m1380;
    char _1390[0x10];
    V4 m13a0;
    V4 m13b0;
    float m13c0;
};
struct C_6e1e20_1 {
    V4 m0;
};
struct C_6e1e20_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6e1e20_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6e1e20_3 {
    float m0;
};
extern C_6e1e20_1 data_1cc6e10;
extern C_6e1e20_3 data_1cc6e88;
bool C_6e1e20::f_6e1e20() noexcept {
    V4 q0_10;
    C_6e1e20_1* x8_5;
    V4 q0_2 = vOne(m13c0 * data_1cc6e88.m0);
    bool x0_1 = sub_06e0db0(&m13a0, &m13b0, vGet(q0_2, 0));
    if (x0_1) {
        C_6e1e20_2* x23_1 = m80;
        if (x23_1) {
            if (x23_1->me0 != 0) {
                x23_1->sub_0fb63e0();
            }
            x8_5 = &x23_1->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q0_4 = vSub(m13a0, x8_5->m0);
        V4 q0_5 = vMul(q0_4, q0_4);
        V4 q0_6 = vMix2(q0_5, q0_5, 0, 2);
        q0_10 = vMul(m13b0, vDup(vSqrt2(vPair2(q0_6, q0_6)), 0));
    } else {
        q0_10 = vMul(m13b0, vDup(q0_2, 0));
    }
    m1380 = q0_10;
    return x0_1;
}
}

namespace at_6e5210 {
struct C_6e5210;
struct C_6e5210_1;
struct C_6e5210 {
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
    void sub_06e6830();
    void sub_06e6b40();
    void sub_06e77d0();
    void sub_06e7e00();
    void sub_06e83c0();
    void sub_06e8640();
    void sub_06e88d0();
    void sub_06e8bf0();
    void f_6e5210();
};
struct C_6e5210_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_6e5210::f_6e5210() {
    C_6e5210_1 fr0;
    sub_06e6830();
    sub_06e6b40();
    sub_06e77d0();
    sub_06e7e00();
    sub_06e83c0();
    sub_06e8640();
    sub_06e88d0();
    sub_06e8bf0();
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_6e5450 {
struct C_6e5450_3;
struct C_6e5450_2;
struct C_6e5450;
struct C_6e5450_1;
struct C_6e5450_4;
struct C_6e5450_3 {
    void sub_06e5d90(unsigned);
};
struct C_6e5450_2 {
};
struct C_6e5450 {
    void f_6e5450();
    char _0[0x80];
    C_6e5450_1* m80;
    char _88[0x1d8];
    C_6e5450_2 m260;
    char _261[0xdef];
    C_6e5450_3 m1050;
    char _1051[0x4ff];
    C_6e5450_4* m1550;
};
struct C_6e5450_1 {
    void sub_0fb68e0(void*);
};
struct C_6e5450_4 {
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
void C_6e5450::f_6e5450() {
    m1550->v24();
    C_6e5450_1* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb68e0(&m260);
    }
    m1050.sub_06e5d90(0);
}
}

namespace at_6e6310 {
struct C_6e6310_4;
struct C_6e6310_5;
struct C_6e6310;
struct C_6e6310_1;
struct C_6e6310_2;
struct C_6e6310_3;
struct C_6e6310_4 {
    void sub_06e5d90(unsigned);
    void sub_06e6440();
};
struct C_6e6310_5 {
};
struct C_6e6310 {
    void f_6e6310();
    char _0[0x40];
    unsigned m40;
    char _44[0x100c];
    C_6e6310_4 m1050;
    char _1051[0xc];
    unsigned char m105d;
    char _105e[0x452];
    C_6e6310_5 m14b0;
    char _14b1[0x6f];
    void* m1520;
    char _1528[0x28];
    C_6e6310_1* m1550;
};
struct C_6e6310_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_6e6310_2 {
    char _0[0x8];
};
struct C_6e6310_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_6e6310_3 data_1cc6e80;
void C_6e6310::f_6e6310() {
    C_6e6310_2 fr8;
    C_6e6310_1* x0_1 = m1550;
    if (x0_1) {
        unsigned char x8_2 = topStep(x0_1->mcc);
        if (x0_1->mdb < x8_2) {
            unsigned x8_3 = m105d;
            unsigned x0_2 = x0_1->sub_01310e0((x8_3 == 1 ? 4 : x8_3));
            if (m105d != (unsigned char)x0_2) {
                m1050.sub_06e5d90(x0_2);
            }
        }
    }
    m1050.sub_06e6440();
    if (!(m40 >> 31 & 1)) {
        void* x0_5 = m1520;
        if (x0_5) {
            void* x1_3 = &m14b0;
            float s1_1 = data_1cc6e80.m0;
            put<26, unsigned long, float, float>(&fr8, x0_5, (unsigned long)x1_3, 0.0f, s1_1);
        }
    }
}
}

namespace at_6e9dc0 {
struct C_6e9dc0;
struct C_6e9dc0_1;
struct C_6e9dc0_3;
struct C_6e9dc0_2;
struct C_6e9dc0 {
    void f_6e9dc0(void* x1, C_6e9dc0_1* x2);
    char _0[0x8];
    C_6e9dc0_2* m8;
};
struct C_6e9dc0_1 {
    unsigned char m0;
};
struct C_6e9dc0_3 {
    void sub_06e5d90(unsigned);
};
struct C_6e9dc0_2 {
    char _0[0x1050];
    C_6e9dc0_3 m1050;
};
void C_6e9dc0::f_6e9dc0(void* x1, C_6e9dc0_1* x2) {
    m8->m1050.sub_06e5d90(x2->m0);
}
}

namespace at_6e9de0 {
struct C_6e9de0;
struct C_6e9de0_1;
struct C_6e9de0_2;
struct C_6e9de0_3;
struct C_6e9de0_4;
struct C_6e9de0 {
    void sub_06ea780(unsigned);
    void f_6e9de0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x13fe];
    unsigned m14a0;
    char _14a4[0xc];
    void* m14b0;
    void* m14b8;
    C_6e9de0_2* m14c0;
    char _14c8[0x8];
    C_6e9de0_3* m14d0;
    char _14d8[0x58];
    C_6e9de0_1* m1530;
    char _1538[0x8];
    C_6e9de0_4* m1540;
};
struct C_6e9de0_1 {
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
struct C_6e9de0_2 {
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
struct C_6e9de0_3 {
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
struct C_6e9de0_4 {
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
extern char data_16f70f4;
extern char data_16f71d4;
extern char data_16f72b4;
void C_6e9de0::f_6e9de0() {
    m14c0->v16(1);
    m14d0->v16(0);
    sub_06ea780(5);
    unsigned x10_1 = ma0;
    m14a0 = *(unsigned*)((char*)(x10_1 == 76 ? &data_16f70f4 : (x10_1 == 75 ? &data_16f72b4 : &data_16f71d4)) + 20);
    void* x8_12 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    C_6e9de0_1* x0_4 = m1530;
    m14b0 = *(void**)&nn::util::Vector3f::ConstantZero;
    m14b8 = x8_12;
    x0_4->v21(0);
    m1540->v21(0);
}
}

namespace at_6ea120 {
struct C_6ea120_1;
struct C_6ea120;
struct C_6ea120_2;
struct C_6ea120_1 {
    void sub_06e5d90(unsigned);
};
struct C_6ea120 {
    void f_6ea120();
    char _0[0x1050];
    C_6ea120_1 m1050;
    char _1051[0x49f];
    C_6ea120_2* m14f0;
};
struct C_6ea120_2 {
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
void C_6ea120::f_6ea120() {
    if (m14f0->v23(0) >> 0 & 1) {
        m1050.sub_06e5d90(4);
        return;
    }
}
}

namespace at_6ea350 {
struct C_6ea350_2;
struct C_6ea350_3;
struct C_6ea350;
struct C_6ea350_1;
struct C_6ea350_2 {
    void sub_06e5d90(unsigned);
};
struct C_6ea350_3 {
};
struct C_6ea350 {
    unsigned sub_06eaa50(void*);
    void f_6ea350();
    char _0[0x1050];
    C_6ea350_2 m1050;
    char _1051[0x45b];
    float m14ac;
    char _14b0[0xe0];
    C_6ea350_3 m1590;
};
struct C_6ea350_1 {
    float m0;
};
extern C_6ea350_1 data_1cc6e88;
void C_6ea350::f_6ea350() {
    if (sub_06eaa50(&m1590) >> 0 & 1) {
        m1050.sub_06e5d90(3);
        return;
    }
    float s0_2 = m14ac - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m14ac = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    m1050.sub_06e5d90(6);
}
}

namespace at_6ea3e0 {
struct C_6ea3e0;
struct C_6ea3e0_1;
struct C_6ea3e0_2;
struct C_6ea3e0 {
    void sub_06ea780(unsigned);
    void f_6ea3e0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x140a];
    unsigned m14ac;
    char _14b0[0x10];
    C_6ea3e0_1* m14c0;
    char _14c8[0x8];
    C_6ea3e0_2* m14d0;
};
struct C_6ea3e0_1 {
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
struct C_6ea3e0_2 {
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
extern char data_16f70f4;
extern char data_16f71d4;
extern char data_16f72b4;
void C_6ea3e0::f_6ea3e0() {
    m14c0->v16(1);
    m14d0->v16(0);
    sub_06ea780(2);
    unsigned x10_1 = ma0;
    m14ac = *(unsigned*)((char*)(x10_1 == 76 ? &data_16f70f4 : (x10_1 == 75 ? &data_16f72b4 : &data_16f71d4)) + 32);
}
}

namespace at_6ea470 {
struct C_6ea470_2;
struct C_6ea470_3;
struct C_6ea470;
struct C_6ea470_1;
struct C_6ea470_2 {
    void sub_06e5d90(unsigned);
};
struct C_6ea470_3 {
};
struct C_6ea470 {
    unsigned sub_06eaa50(void*);
    void f_6ea470();
    char _0[0x1050];
    C_6ea470_2 m1050;
    char _1051[0x45b];
    float m14ac;
    char _14b0[0xd0];
    C_6ea470_3 m1580;
};
struct C_6ea470_1 {
    float m0;
};
extern C_6ea470_1 data_1cc6e88;
void C_6ea470::f_6ea470() {
    if (sub_06eaa50(&m1580) >> 0 & 1) {
        m1050.sub_06e5d90(6);
        return;
    }
    float s0_2 = m14ac - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m14ac = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    m1050.sub_06e5d90(6);
}
}

namespace at_6ea4f0 {
struct C_6ea4f0;
struct C_6ea4f0_1;
struct C_6ea4f0_2;
struct C_6ea4f0 {
    void sub_06ea780(unsigned);
    void f_6ea4f0();
    char _0[0x14b0];
    Wide m14b0;
    C_6ea4f0_1* m14c0;
    char _14c8[0x8];
    C_6ea4f0_2* m14d0;
};
struct C_6ea4f0_1 {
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
struct C_6ea4f0_2 {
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
void C_6ea4f0::f_6ea4f0() {
    C_6ea4f0_1* x0_1 = m14c0;
    x0_1->v16(0);
    C_6ea4f0_2* x0_2 = m14d0;
    x0_2->v16(1);
    sub_06ea780(4);
    put16(m14b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_6ea560 {
struct C_6ea560_2;
struct C_6ea560;
struct C_6ea560_1;
struct C_6ea560_2 {
    void sub_06e5d90(unsigned);
};
struct C_6ea560 {
    void f_6ea560();
    char _0[0x1050];
    C_6ea560_2 m1050;
    char _1051[0x453];
    float m14a4;
};
struct C_6ea560_1 {
    float m0;
};
extern C_6ea560_1 data_1cc6e88;
void C_6ea560::f_6ea560() {
    float s0_2 = m14a4 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m14a4 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    m1050.sub_06e5d90(5);
}
}

namespace at_6ea5b0 {
struct C_6ea5b0;
struct C_6ea5b0_1;
struct C_6ea5b0_2;
struct C_6ea5b0_3;
struct C_6ea5b0_4;
struct C_6ea5b0 {
    void sub_06ea780(unsigned);
    void f_6ea5b0();
    char _0[0x14b0];
    Wide m14b0;
    C_6ea5b0_1* m14c0;
    char _14c8[0x8];
    C_6ea5b0_2* m14d0;
    char _14d8[0x58];
    C_6ea5b0_3* m1530;
    char _1538[0x8];
    C_6ea5b0_4* m1540;
};
struct C_6ea5b0_1 {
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
struct C_6ea5b0_2 {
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
struct C_6ea5b0_3 {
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
struct C_6ea5b0_4 {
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
void C_6ea5b0::f_6ea5b0() {
    C_6ea5b0_1* x0_1 = m14c0;
    x0_1->v16(0);
    C_6ea5b0_2* x0_2 = m14d0;
    x0_2->v16(1);
    sub_06ea780(1);
    C_6ea5b0_3* x0_4 = m1530;
    x0_4->v21(0);
    C_6ea5b0_4* x0_5 = m1540;
    x0_5->v21(0);
    put16(m14b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_6ea640 {
struct C_6ea640_1;
struct C_6ea640;
struct C_6ea640_2;
struct C_6ea640_1 {
    void sub_06e5d90(unsigned);
};
struct C_6ea640 {
    void f_6ea640();
    char _0[0x1050];
    C_6ea640_1 m1050;
    char _1051[0x49f];
    C_6ea640_2* m14f0;
};
struct C_6ea640_2 {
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
void C_6ea640::f_6ea640() {
    if (m14f0->v23(0) >> 0 & 1) {
        m1050.sub_06e5d90(0);
        return;
    }
}
}

namespace at_6ea690 {
struct C_6ea690;
struct C_6ea690_1;
struct C_6ea690_2;
struct C_6ea690 {
    void sub_06ea780(unsigned);
    void f_6ea690();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x1406];
    unsigned m14a8;
    char _14ac[0x4];
    void* m14b0;
    void* m14b8;
    C_6ea690_1* m14c0;
    char _14c8[0x8];
    C_6ea690_2* m14d0;
};
struct C_6ea690_1 {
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
struct C_6ea690_2 {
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
extern char data_16f70f4;
extern char data_16f71d4;
extern char data_16f72b4;
void C_6ea690::f_6ea690() {
    m14c0->v16(1);
    m14d0->v16(0);
    sub_06ea780(5);
    unsigned x10_1 = ma0;
    m14a8 = *(unsigned*)((char*)(x10_1 == 76 ? (char*)&data_16f70f4 : (char*)(x10_1 == 75 ? (char*)&data_16f72b4 : (char*)&data_16f71d4)) + 24);
    void* x8_12 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m14b0 = *(void**)&nn::util::Vector3f::ConstantZero;
    m14b8 = x8_12;
}
}

namespace at_6ea730 {
struct C_6ea730_2;
struct C_6ea730;
struct C_6ea730_1;
struct C_6ea730_2 {
    void sub_06e5d90(unsigned);
};
struct C_6ea730 {
    void f_6ea730();
    char _0[0x1050];
    C_6ea730_2 m1050;
    char _1051[0x457];
    float m14a8;
};
struct C_6ea730_1 {
    float m0;
};
extern C_6ea730_1 data_1cc6e88;
void C_6ea730::f_6ea730() {
    float s0_2 = m14a8 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m14a8 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    m1050.sub_06e5d90(1);
}
}

namespace at_6eb5c0 {
struct C_6eb5c0_0;
struct C_6eb5c0_1;
struct C_6eb5c0_2;
struct C_6eb5c0_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_6eb5c0_1 {
    char _0[0x20];
    C_6eb5c0_2* m20;
    void* m28;
};
struct C_6eb5c0_2 {
    char _0[0xd];
    unsigned char md;
};
Two sub_00b3d40(unsigned, void*);
void sub_06e41b0(void*);
Two f_6eb5c0(C_6eb5c0_0* x0, void* x1, C_6eb5c0_1* x2) {
    Owner* x19_1;
    Two x21_3;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (!isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        new ((void*)&x21_3) Two(sub_00b3d40(x2->m20->md, x2->m28));
    }
    sub_06e41b0(x19_1);
    return x21_3;
}
}

}
// family 0x06e0cd0 _ZN3per9at_6e0cd08C_6e0cd08f_6e0cd0Ev
// family 0x06e1da0 _ZN3per9at_6e1da08C_6e1da08f_6e1da0Ev
// family 0x06e1e20 _ZN3per9at_6e1e208C_6e1e208f_6e1e20Ev
// family 0x06e5210 _ZN3per9at_6e52108C_6e52108f_6e5210Ev
// family 0x06e5450 _ZN3per9at_6e54508C_6e54508f_6e5450Ev
// family 0x06e6310 _ZN3per9at_6e63108C_6e63108f_6e6310Ev
// family 0x06e9dc0 _ZN3per9at_6e9dc08C_6e9dc08f_6e9dc0EPvPNS0_10C_6e9dc0_1E
// family 0x06e9de0 _ZN3per9at_6e9de08C_6e9de08f_6e9de0Ev
// family 0x06ea120 _ZN3per9at_6ea1208C_6ea1208f_6ea120Ev
// family 0x06ea350 _ZN3per9at_6ea3508C_6ea3508f_6ea350Ev
// family 0x06ea3e0 _ZN3per9at_6ea3e08C_6ea3e08f_6ea3e0Ev
// family 0x06ea470 _ZN3per9at_6ea4708C_6ea4708f_6ea470Ev
// family 0x06ea4f0 _ZN3per9at_6ea4f08C_6ea4f08f_6ea4f0Ev
// family 0x06ea560 _ZN3per9at_6ea5608C_6ea5608f_6ea560Ev
// family 0x06ea5b0 _ZN3per9at_6ea5b08C_6ea5b08f_6ea5b0Ev
// family 0x06ea640 _ZN3per9at_6ea6408C_6ea6408f_6ea640Ev
// family 0x06ea690 _ZN3per9at_6ea6908C_6ea6908f_6ea690Ev
// family 0x06ea730 _ZN3per9at_6ea7308C_6ea7308f_6ea730Ev
// family 0x06eb5c0 _ZN3per9at_6eb5c08f_6eb5c0EPNS0_10C_6eb5c0_0EPvPNS0_10C_6eb5c0_1E
