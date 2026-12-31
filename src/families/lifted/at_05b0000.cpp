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
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_5b7d10 {
struct C_5b7d10;
struct C_5b7d10_1;
struct C_5b7d10_2;
struct C_5b7d10_3;
struct C_5b7d10 {
    void sub_05b2e90(unsigned, void*, void*);
    void f_5b7d10(C_5b7d10_1* x1, void* x2, C_5b7d10_2* x3);
    char _0[0x10cd];
    unsigned char m10cd;
    char _10ce[0x392];
    unsigned char m1460;
    char _1461[0x27];
    C_5b7d10_3* m1488;
    char _1490[0x40];
    unsigned m14d0;
};
struct C_5b7d10_1 {
    unsigned char m0;
};
struct C_5b7d10_2 {
    char _0[0x80];
    unsigned m80;
};
struct C_5b7d10_3 {
    void sub_0131030(unsigned);
};
void C_5b7d10::f_5b7d10(C_5b7d10_1* x1, void* x2, C_5b7d10_2* x3) {
    sub_05b2e90((unsigned)(unsigned long)x1, x2, x3);
    if (m10cd == 0 && x1->m0 == 1) {
        unsigned t2 = m14d0;
        unsigned t3 = x3->m80;
        unsigned x8_5 = t2 - t3;
        if (((int)(t2 - t3) < 0 ? -x8_5 : x8_5) >> 29 == 0) {
            m1488->sub_0131030(3);
            m1460 = 1;
        }
    }
}
}

namespace at_5b8e60 {
struct C_5b8e60;
struct C_5b8e60_1;
struct C_5b8e60_2;
struct C_5b8e60_3;
struct C_5b8e60_4;
struct C_5b8e60_5;
struct C_5b8e60 {
    void f_5b8e60();
    char _0[0x1020];
    C_5b8e60_1* m1020;
    char _1028[0x38];
    void* m1060;
    C_5b8e60_3* m1068;
    char _1070[0x30];
    C_5b8e60_2* m10a0;
    char _10a8[0x3c8];
    signed char m1470;
    signed char m1471;
    char _1472[0x16];
    C_5b8e60_4* m1488;
    char _1490[0x34];
    float m14c4;
    float m14c8;
    char _14cc[0x8];
    unsigned m14d4;
    float m14d8;
};
struct C_5b8e60_1 {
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
struct C_5b8e60_2 {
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
struct C_5b8e60_3 {
    void sub_0173170() noexcept;
};
struct C_5b8e60_4 {
    char _0[0xca];
    unsigned short mca;
    char _cc[0x1a5];
    unsigned char m271;
};
struct C_5b8e60_5 {
    void* m0;
    C_5b8e60_3* m8;
};
void C_5b8e60::f_5b8e60() {
    C_5b8e60_1* x0_1;
    C_5b8e60_2* x0_2;
    C_5b8e60_3* x20_1;
    void* x8_1;
    C_5b8e60_4* x8_16;
    C_5b8e60_3* x8_2;
    C_5b8e60_5 fr0;
    x8_1 = m1060;
    if (x8_1) {
        x0_1 = m1020;
        fr0.m0 = x8_1;
        x8_2 = m1068;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            fr0.m8->sub_0173170();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->v17(&fr0, 0.5f, 0.0f);
        cw.on = false;
        x20_1 = fr0.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    m14d4 = 59652320;
    m14d8 = 0.5f;
    m14c4 = 0.048f;
    m14c8 = 0.78f;
    x0_2 = m10a0;
    x0_2->v21(0);
    m1488->m271 = 0;
    if ((int)m1470 < (int)m1471) {
        x8_16 = m1488;
        x8_16->mca = x8_16->mca | 8;
    }
}
}

namespace at_5b9430 {
struct C_5b9430;
struct C_5b9430_1;
struct C_5b9430 {
    void f_5b9430();
    char _0[0x1488];
    C_5b9430_1* m1488;
    char _1490[0x30];
    void* m14c0;
    char _14c8[0xc];
    unsigned m14d4;
    unsigned m14d8;
};
struct C_5b9430_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_5b9430::f_5b9430() {
    m14d4 = 0;
    m14d8 = 0;
    C_5b9430_1* x8_2 = m1488;
    m14c0 = nullptr;
    x8_2->mca = x8_2->mca & 0xfffffff7;
}
}

namespace at_5b9450 {
struct C_5b9450;
struct C_5b9450_1;
struct C_5b9450 {
    void f_5b9450();
    char _0[0x1488];
    C_5b9450_1* m1488;
    char _1490[0x40];
    unsigned m14d0;
    unsigned m14d4;
    float m14d8;
};
struct C_5b9450_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_5b9450::f_5b9450() {
    m14d4 = 2147483520;
    m14d8 = 0.5f;
    m14d0 = m14d0 & 0x80000000 ^ 0xc0000000;
    C_5b9450_1* x8_5 = m1488;
    x8_5->mca = x8_5->mca | 8;
}
}

namespace at_5b9490 {
struct C_5b9490_4;
struct C_5b9490_6;
struct C_5b9490;
struct C_5b9490_1;
struct C_5b9490_2;
struct C_5b9490_3;
struct C_5b9490_5;
struct C_5b9490_4 {
    void sub_07c5b80(void*);
};
struct C_5b9490_6 {
};
struct C_5b9490 {
    void sub_05b8740(void*, void*);
    void f_5b9490();
    char _0[0x80];
    C_5b9490_3* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0x468];
    unsigned char m1460;
    char _1461[0x27];
    C_5b9490_6 m1488;
    char _1489[0x17];
    C_5b9490_4 m14a0;
    char _14a1[0x2b];
    unsigned m14cc;
    unsigned m14d0;
    unsigned m14d4;
    char _14d8[0x18];
    float m14f0;
};
struct C_5b9490_1 {
    char _0[0x10];
    V4 m10;
};
struct C_5b9490_2 {
    V4 m0;
};
struct C_5b9490_3 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*);
    char _0[0xb0];
    C_5b9490_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_5b9490_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5b9490_1 data_1cc6e10;
extern C_5b9490_5 data_1cc6e88;
void C_5b9490::f_5b9490() {
    float s0_199;
    C_5b9490_1* x8_2;
    C_5b9490_2 fr0;
    C_5b9490_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    C_5b9490_4* x20_2 = &m14a0;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    m14cc = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x20_2->sub_07c5b80(&m1488);
    put<26, unsigned long, float, float>(&fr0, mff0, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    fr0.m0 = sub_07c58a0(m14cc);
    C_5b9490_3* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb73c0(&fr0);
    }
    float s0_18 = m14f0;
    float s1_9 = s0_18 + 0.8999999761581421f;
    if (!(s1_9 <= 1.1920928955078125e-07f) || !(s1_9 >= -1.1920928955078125e-07f)) {
        float s1_12 = -0.8999999761581421f;
        if (!(s0_18 < s1_12)) {
            float s0_20 = s0_18 + -0.07999999821186066f;
            s0_199 = (s0_20 < s1_12 ? s1_12 : s0_20);
        } else {
            float s0_21 = s0_18 + 0.07999999821186066f;
            s0_199 = (s0_21 > s1_12 ? s1_12 : s0_21);
        }
    } else {
        s0_199 = -0.8999999761581421f;
    }
    m14f0 = s0_199;
    fr0.m0 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s0_199), 0, 4, 2, 3);
    sub_05b8740(&nn::util::Quaternion::ConstantIdentity, &fr0);
    unsigned x8_22 = m14d0;
    unsigned t6 = m14cc;
    unsigned x9_7 = x8_22 - t6;
    unsigned x10_1 = m14d4;
    if (((int)(x8_22 - t6) < 0 ? -x9_7 : x9_7) <= ((int)(x10_1 - 0) < 0 ? -x10_1 : x10_1)) {
        m14cc = x8_22;
        m1460 = 0;
    }
}
}

namespace at_5b9750 {
struct C_5b9750;
struct C_5b9750_1;
struct C_5b9750 {
    void f_5b9750();
    char _0[0x1488];
    C_5b9750_1* m1488;
    char _1490[0x44];
    unsigned m14d4;
    unsigned m14d8;
};
struct C_5b9750_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_5b9750::f_5b9750() {
    m14d4 = 0;
    m14d8 = 0;
    C_5b9750_1* x8_2 = m1488;
    x8_2->mca = x8_2->mca & 0xfffffff7;
}
}

namespace at_5b9770 {
struct C_5b9770_1;
struct C_5b9770;
struct C_5b9770_1 {
    void sub_05b7d90(unsigned);
};
struct C_5b9770 {
    void f_5b9770();
    char _0[0x1500];
    C_5b9770_1 m1500;
    char _1501[0x16f];
    unsigned char m1670;
    char _1671[0x17];
    unsigned char m1688;
};
void C_5b9770::f_5b9770() {
    m1500.sub_05b7d90(0);
    m1688 = 1;
    m1670 = 1;
}
}

namespace at_5b9ee0 {
struct C_5b9ee0_2;
struct C_5b9ee0_1;
struct C_5b9ee0;
struct C_5b9ee0_2 {
    float sub_05b7d90(unsigned);
};
struct C_5b9ee0_1 {
};
struct C_5b9ee0 {
    void f_5b9ee0();
    char _0[0x1464];
    C_5b9ee0_1 m1464;
    char _1465[0x5b];
    void* m14c0;
    char _14c8[0x2c];
    unsigned char m14f4;
    char _14f5[0xb];
    C_5b9ee0_2 m1500;
    char _1501[0x187];
    unsigned char m1688;
};
void C_5b9ee0::f_5b9ee0() {
    m1500.sub_05b7d90(0);
    m1688 = 0;
    timerStart(&m1464, randomNext() % 166 + 75);
    m14f4 = 0;
    m14c0 = nullptr;
}
}

namespace at_5b9f80 {
struct C_5b9f80;
struct C_5b9f80_1;
struct C_5b9f80_2;
struct C_5b9f80_3;
struct C_5b9f80_4;
struct C_5b9f80 {
    void f_5b9f80() noexcept;
    char _0[0x1020];
    C_5b9f80_1* m1020;
    char _1028[0x18];
    void* m1040;
    C_5b9f80_2* m1048;
    char _1050[0x7c];
    unsigned char m10cc;
    char _10cd[0x3bb];
    C_5b9f80_3* m1488;
};
struct C_5b9f80_1 {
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
struct C_5b9f80_2 {
    void sub_0173170() noexcept;
};
struct C_5b9f80_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_5b9f80_4 {
    void* m0;
    C_5b9f80_2* m8;
};
void C_5b9f80::f_5b9f80() noexcept {
    C_5b9f80_1* x0_1;
    C_5b9f80_2* x20_1;
    void* x8_2;
    C_5b9f80_2* x8_3;
    C_5b9f80_3* x8_7;
    C_5b9f80_4 fr0;
    m10cc = 0;
    x8_2 = m1040;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_2) {
        x0_1 = m1020;
        fr0.m0 = x8_2;
        x8_3 = m1048;
        fr0.m8 = x8_3;
        if (x8_3) {
            ((Owner*)x8_3)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.5f, 0.0f);
        cw.on = false;
        x20_1 = fr0.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    x8_7 = m1488;
    x8_7->mca = x8_7->mca | 8;
}
}

namespace at_5ba680 {
struct C_5ba680;
struct C_5ba680_1;
struct C_5ba680 {
    void f_5ba680();
    char _0[0x1488];
    C_5ba680_1* m1488;
};
struct C_5ba680_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_5ba680::f_5ba680() {
    C_5ba680_1* x8_1 = m1488;
    x8_1->mca = x8_1->mca & 0xfffffff7;
}
}

namespace at_5ba6a0 {
struct C_5ba6a0 {
    void f_5ba6a0();
    char _0[0x190];
    void* m190;
    void* m198;
    void* m1a0;
};
void C_5ba6a0::f_5ba6a0() {
    *(unsigned*)((char*)this + 393) = 0;
    m190 = nullptr;
    m198 = nullptr;
    m1a0 = nullptr;
}
}

namespace at_5bae80 {
struct C_5bae80;
struct C_5bae80_1;
struct C_5bae80_2;
struct C_5bae80_3;
struct C_5bae80 {
    void f_5bae80();
    char _0[0xc];
    unsigned char mc;
    char _d[0x163];
    unsigned char m170;
    char _171[0x7];
    C_5bae80_1* m178;
    Owner* m180;
    char _188[0x2];
    unsigned char m18a;
    char _18b[0x1];
    unsigned char m18c;
    char _18d[0x7];
    float m194;
    char _198[0x8];
    float m1a0;
    float m1a4;
};
struct C_5bae80_1 {
    char _0[0x1478];
    C_5bae80_3* m1478;
    char _1480[0x40];
    float m14c0;
    float m14c4;
    char _14c8[0x28];
    float m14f0;
};
struct C_5bae80_2 {
    float m0;
};
struct C_5bae80_3 {
    void sub_05bb680();
};
float lib_sinf(float) noexcept __asm__("sinf");
extern C_5bae80_2 data_1cc6e88;
void C_5bae80::f_5bae80() {
    float s0_12;
    float s0_14;
    float s0_4;
    float s0_7;
    float s0_8;
    float s0_9;
    float s10_1;
    float s11_1;
    float s13_1;
    float s1_13;
    float s1_6;
    Owner* x0_1;
    Owner* x0_2;
    Owner* x19_1;
    C_5bae80_1* x21_1;
    unsigned x8_6;
    x0_1 = m180;
    if (!x0_1) {
        goto L5bb028;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L5bb064;
    }
n2:;
    x21_1 = m178;
L5baeb8:;
    s0_4 = sinf(m1a0 / m1a4 * 1.5707963705062866f);
    s10_1 = -0.8999999761581421f;
    s11_1 = (1.0f - s0_4) * s10_1 + s0_4 * 2.9000000953674316f;
    if (mc != 0) {
        goto L5bafbc;
    }
n3:;
    s0_7 = 1.0f;
    if (s11_1 >= 2.799999952316284f) {
        goto L5baffc;
    }
L5baf1c:;
    s0_8 = s0_7 * data_1cc6e88.m0;
    s0_9 = m1a0 + s0_8;
    s1_6 = m1a4;
    s13_1 = (s0_9 > s1_6 ? s1_6 : s0_9);
    s0_12 = sinf(s13_1 / s1_6 * 1.5707963705062866f);
    x8_6 = m18a;
    s0_14 = (1.0f - s0_12) * s10_1 + s0_12 * 2.9000000953674316f - s11_1;
    m1a0 = s13_1;
    m194 = (s0_14 > 0.0f ? s0_14 : -s0_14);
    if (x8_6 != 0 && !(x21_1->m14f0 < -1.2000000476837158f)) {
        goto n9;
    }
L5baf78:;
    if (s13_1 >= m1a4) {
        goto L5bafec;
    }
n6:;
    if (!x19_1) {
        goto L5bafa0;
    }
L5baf88:;
    x19_1->__release_shared();
L5bafa0:;
    return;
L5bafbc:;
    s0_7 = 0.5400000214576721f;
    goto L5baf1c;
n9:;
    m18a = 0;
    x21_1->m1478->sub_05bb680();
    s13_1 = m1a0;
    goto L5baf78;
L5bafec:;
    m170 = 3;
    if (x19_1) {
        goto L5baf88;
    }
    goto L5bafa0;
L5baffc:;
    mc = 1;
    s0_7 = 0.5400000214576721f;
    if (m18c == 0) {
        goto L5baf1c;
    }
n11:;
    s0_7 = 0.5400000214576721f;
    s1_13 = x21_1->m14c0 * s0_7;
    x21_1->m14c0 = s1_13;
    x21_1->m14c4 = s1_13;
    goto L5baf1c;
L5bb028:;
    x19_1 = nullptr;
    x21_1 = nullptr;
    goto L5baeb8;
L5bb064:;
    x21_1 = nullptr;
    goto L5baeb8;
}
}

namespace at_5bb070 {
struct C_5bb070;
struct C_5bb070_1;
struct C_5bb070 {
    void f_5bb070();
    char _0[0xc];
    unsigned char mc;
    char _d[0x173];
    Owner* m180;
    char _188[0x8];
    float m190;
    char _194[0xc];
    unsigned long m1a0;
};
struct C_5bb070_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_5bb070::f_5bb070() {
    C_5bb070_1* x19_1;
    Owner* x0_1 = m180;
    if (x0_1) {
        x19_1 = (C_5bb070_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    mc = 1;
    m190 = -0.9f;
    m1a0 = 0x3eeb851f00000000ul;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_5bb370 {
struct C_5bb370;
struct C_5bb370_1;
struct C_5bb370_2;
struct C_5bb370 {
    void f_5bb370();
    char _0[0x178];
    C_5bb370_1* m178;
    Owner* m180;
    char _188[0x1];
    unsigned char m189;
    char _18a[0x2];
    unsigned char m18c;
    char _18d[0x3];
    float m190;
};
struct C_5bb370_1 {
    char _0[0x1478];
    C_5bb370_2* m1478;
    char _1480[0x44];
    float m14c4;
    float m14c8;
};
struct C_5bb370_2 {
    void sub_05bb600();
};
void C_5bb370::f_5bb370() {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x19_1;
    C_5bb370_1* x8_1;
    x0_1 = m180;
    if (x0_1) {
        x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x8_1 = m178;
        } else {
L5bb3f4:;
            x8_1 = nullptr;
        }
        if (m18c != 0) {
            x8_1->m14c4 = 0.04f;
            x8_1->m14c8 = 0.5f;
        }
    } else {
        x19_1 = nullptr;
        goto L5bb3f4;
    }
    m189 = 0;
    m190 = -2.0f;
    x8_1->m1478->sub_05bb600();
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_5bb600 {
struct C_5bb600;
struct C_5bb600_1;
struct C_5bb600_2;
struct C_5bb600_3;
struct C_5bb600 {
    void f_5bb600() noexcept;
    char _0[0x58];
    C_5bb600_1* m58;
};
struct C_5bb600_1 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_5bb600_2 {
    void* m0;
    unsigned long m8;
};
struct C_5bb600_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16b6d64;
extern char data_16dc7b9;
void C_5bb600::f_5bb600() noexcept {
    C_5bb600_1* x0_1;
    C_5bb600_1* x0_2;
    C_5bb600_2 fr10;
    C_5bb600_3 fr0;
    fr0.m0 = &data_16b6d64;
    fr0.m8 = 8;
    x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_5bb680 {
struct C_5bb680;
struct C_5bb680_1;
struct C_5bb680_2;
struct C_5bb680_3;
struct C_5bb680 {
    void f_5bb680() noexcept;
    char _0[0x58];
    C_5bb680_1* m58;
};
struct C_5bb680_1 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_5bb680_2 {
    void* m0;
    unsigned long m8;
};
struct C_5bb680_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16bd9de;
extern char data_16dc7b9;
void C_5bb680::f_5bb680() noexcept {
    C_5bb680_1* x0_1;
    C_5bb680_1* x0_2;
    C_5bb680_2 fr10;
    C_5bb680_3 fr0;
    fr0.m0 = &data_16bd9de;
    fr0.m8 = 6;
    x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_5bb700 {
struct C_5bb700;
struct C_5bb700_1;
struct C_5bb700_2;
struct C_5bb700_3;
struct C_5bb700 {
    void f_5bb700() noexcept;
    char _0[0x1020];
    C_5bb700_1* m1020;
    char _1028[0x28];
    void* m1050;
    C_5bb700_2* m1058;
};
struct C_5bb700_1 {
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
struct C_5bb700_2 {
    void sub_0173170() noexcept;
};
struct C_5bb700_3 {
    void* m0;
    C_5bb700_2* m8;
};
void C_5bb700::f_5bb700() noexcept {
    C_5bb700_1* x0_1;
    C_5bb700_2* x19_1;
    C_5bb700_2* x8_2;
    void* x9_1;
    C_5bb700_3 fr0;
    x9_1 = m1050;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1) {
        x0_1 = m1020;
        x8_2 = m1058;
        fr0.m0 = x9_1;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.5f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_5bb8a0 {
struct C_5bb8a0;
struct C_5bb8a0_1;
struct C_5bb8a0_2;
struct C_5bb8a0_3;
struct C_5bb8a0 {
    void f_5bb8a0() noexcept;
    char _0[0x1020];
    C_5bb8a0_1* m1020;
    char _1028[0x18];
    void* m1040;
    C_5bb8a0_2* m1048;
};
struct C_5bb8a0_1 {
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
struct C_5bb8a0_2 {
    void sub_0173170() noexcept;
};
struct C_5bb8a0_3 {
    void* m0;
    C_5bb8a0_2* m8;
};
void C_5bb8a0::f_5bb8a0() noexcept {
    C_5bb8a0_1* x0_1;
    C_5bb8a0_2* x19_1;
    C_5bb8a0_2* x8_2;
    void* x9_1;
    C_5bb8a0_3 fr0;
    x9_1 = m1040;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1) {
        x0_1 = m1020;
        x8_2 = m1048;
        fr0.m0 = x9_1;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.5f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_5bb960 {
struct C_5bb960;
struct C_5bb960_1;
struct C_5bb960_2;
struct C_5bb960_3;
struct C_5bb960 {
    void f_5bb960() noexcept;
    char _0[0x1020];
    C_5bb960_1* m1020;
    char _1028[0x8];
    void* m1030;
    C_5bb960_2* m1038;
};
struct C_5bb960_1 {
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
struct C_5bb960_2 {
    void sub_0173170() noexcept;
};
struct C_5bb960_3 {
    void* m0;
    C_5bb960_2* m8;
};
void C_5bb960::f_5bb960() noexcept {
    C_5bb960_1* x0_1;
    C_5bb960_2* x19_1;
    C_5bb960_2* x8_2;
    void* x9_1;
    C_5bb960_3 fr0;
    x9_1 = m1030;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1) {
        x0_1 = m1020;
        x8_2 = m1038;
        fr0.m0 = x9_1;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.5f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_5bbd20 {
struct Own;
struct C_5bbd20;
struct C_5bbd20_1;
struct C_5bbd20_2;
struct C_5bbd20_3;
struct C_5bbd20 {
    void f_5bbd20(C_5bbd20_2* x1, C_5bbd20_3* x2);
    char _0[0x8];
    void* m8;
};
struct C_5bbd20_1 {
    char _0[0x1460];
    unsigned char m1460;
    char _1461[0xb];
    float m146c;
    unsigned short m1470;
};
struct C_5bbd20_2 {
    unsigned char m0;
};
struct C_5bbd20_3 {
    unsigned char m0;
};
void C_5bbd20::f_5bbd20(C_5bbd20_2* x1, C_5bbd20_3* x2) {
    unsigned x23_1 = x1->m0;
    unsigned x21_1 = x2->m0;
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m8)->lock();
    C_5bbd20_1* x22_1 = (C_5bbd20_1*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s)) {
        if (x23_1 == 3) {
            x22_1->m146c = 0.033333335f;
            x22_1->m1470 = 7680;
        }
        x22_1->m1460 = (x21_1 == 2 ? 3 : x21_1);
    }
}
}

}
// family 0x05b7d10 _ZN3per9at_5b7d108C_5b7d108f_5b7d10EPNS0_10C_5b7d10_1EPvPNS0_10C_5b7d10_2E
// family 0x05b8e60 _ZN3per9at_5b8e608C_5b8e608f_5b8e60Ev
// family 0x05b9430 _ZN3per9at_5b94308C_5b94308f_5b9430Ev
// family 0x05b9450 _ZN3per9at_5b94508C_5b94508f_5b9450Ev
// family 0x05b9490 _ZN3per9at_5b94908C_5b94908f_5b9490Ev
// family 0x05b9750 _ZN3per9at_5b97508C_5b97508f_5b9750Ev
// family 0x05b9770 _ZN3per9at_5b97708C_5b97708f_5b9770Ev
// family 0x05b9ee0 _ZN3per9at_5b9ee08C_5b9ee08f_5b9ee0Ev
// family 0x05b9f80 _ZN3per9at_5b9f808C_5b9f808f_5b9f80Ev
// family 0x05ba680 _ZN3per9at_5ba6808C_5ba6808f_5ba680Ev
// family 0x05ba6a0 _ZN3per9at_5ba6a08C_5ba6a08f_5ba6a0Ev
// family 0x05bae80 _ZN3per9at_5bae808C_5bae808f_5bae80Ev
// family 0x05bb070 _ZN3per9at_5bb0708C_5bb0708f_5bb070Ev
// family 0x05bb370 _ZN3per9at_5bb3708C_5bb3708f_5bb370Ev
// family 0x05bb600 _ZN3per9at_5bb6008C_5bb6008f_5bb600Ev
// family 0x05bb680 _ZN3per9at_5bb6808C_5bb6808f_5bb680Ev
// family 0x05bb700 _ZN3per9at_5bb7008C_5bb7008f_5bb700Ev
// family 0x05bb8a0 _ZN3per9at_5bb8a08C_5bb8a08f_5bb8a0Ev
// family 0x05bb960 _ZN3per9at_5bb9608C_5bb9608f_5bb960Ev
// family 0x05bbd20 _ZN3per9at_5bbd208C_5bbd208f_5bbd20EPNS0_10C_5bbd20_2EPNS0_10C_5bbd20_3E
