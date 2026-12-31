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
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_370340 {
struct C_370340;
struct C_370340_1;
struct C_370340_2;
struct C_370340_3;
struct C_370340 {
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
    void sub_0371b50(void*);
    void sub_0371e80();
    void sub_0372130();
    void sub_0372360(void*);
    void sub_03728b0(void*);
    void sub_0372e40();
    void sub_0372fd0(void*);
    void f_370340();
    void* m8;
    void* m10;
    char _18[0x1078];
    C_370340* m1090;
    Method m1098;
    Method m10a8;
    Method m10b8;
    char _10c8[0x38];
    unsigned char m1100;
    char _1101[0x7];
    void* m1108;
};
struct C_370340_1 {
    void sub_036f480();
};
struct C_370340_2 {
    void sub_0371290(void*, void*);
    void* m0;
    C_370340_1* m8;
};
struct C_370340_3 {
    void* m0;
    C_370340_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
struct At { void sub_0372d10(); void sub_0372d40(); void sub_0372e30(); };
extern char data_16b9a3d;
void C_370340::f_370340() {
    C_370340_1* x19_1;
    C_370340_1* x21_1;
    C_370340_2 fr10;
    C_370340_3 fr0;
    fr10.sub_0371290(m8, m10);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_036f480();
    sub_0371b50(&fr0);
    sub_0371e80();
    sub_0372130();
    sub_0372360(&fr0);
    sub_03728b0(&fr0);
    m1090 = this;
    m1098 = (Method)&At::sub_0372d10;
    m10a8 = (Method)&At::sub_0372d40;
    m10b8 = (Method)&At::sub_0372e30;
    m1100 = 0;
    m1108 = &data_16b9a3d;
    sub_0372e40();
    sub_0372fd0(&fr0);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_372d10 {
struct C_372d10 {
    void sub_03735b0();
    void f_372d10();
    char _0[0x1150];
    unsigned m1150;
};
void C_372d10::f_372d10() {
    sub_03735b0();
    m1150 = 0;
}
}

namespace at_372e40 {
struct C_372e40_4;
struct C_372e40_5;
struct C_372e40;
struct C_372e40_1;
struct C_372e40_2;
struct C_372e40_3;
struct C_372e40_4 {
};
struct C_372e40_5 {
};
struct C_372e40 {
    void f_372e40() noexcept;
    char _0[0x1b0];
    C_372e40_4 m1b0;
    char _1b1[0xe5f];
    void* m1010;
    Owner* m1018;
    char _1020[0x30];
    C_372e40_5 m1050;
    char _1051[0xd7];
    void* m1128;
    Owner* m1130;
};
struct C_372e40_1 {
    void sub_0e3ea00(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_372e40_2 {
    void* m0;
    Owner* m8;
};
struct C_372e40_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16b651b;
void C_372e40::f_372e40() noexcept {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x2_1;
    void* x4_1;
    void* x8_1;
    void* x8_7;
    Owner* x9_3;
    C_372e40_1 fr20;
    C_372e40_2 fr10;
    C_372e40_3 fr0;
    x8_1 = m1010;
    x19_1 = m1018;
    x2_1 = &m1b0;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    x4_1 = &m1050;
    fr0.m0 = &data_16b651b;
    fr0.m8 = 28;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_0e3ea00(this, x2_1, &fr10, x4_1, &fr0);
    cw.on = false;
    x8_7 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m1130;
    m1128 = x8_7;
    m1130 = x9_3;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr10.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_373570 {
struct C_373570_0 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_373570_0 data_1c341f8;
unsigned long f_373570() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    return (unsigned long)((x9_5 & 2) - 1);
}
}

namespace at_3735b0 {
struct C_3735b0;
struct C_3735b0_1;
struct C_3735b0_2;
struct C_3735b0_3;
struct C_3735b0 {
    void f_3735b0() noexcept;
    char _0[0x1010];
    C_3735b0_1* m1010;
    char _1018[0x8];
    void* m1020;
    C_3735b0_2* m1028;
};
struct C_3735b0_1 {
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
struct C_3735b0_2 {
    void sub_0173170() noexcept;
};
struct C_3735b0_3 {
    void* m0;
    C_3735b0_2* m8;
};
void C_3735b0::f_3735b0() noexcept {
    C_3735b0_1* x0_1;
    C_3735b0_2* x19_1;
    C_3735b0_2* x8_2;
    void* x9_1;
    C_3735b0_3 fr0;
    x9_1 = m1020;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1) {
        x0_1 = m1010;
        x8_2 = m1028;
        fr0.m0 = x9_1;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.0f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_37b440 {
struct C_37b440_11;
struct C_37b440_10;
struct C_37b440;
struct C_37b440_9;
struct C_37b440_1;
struct C_37b440_2;
struct C_37b440_3;
struct C_37b440_4;
struct C_37b440_5;
struct C_37b440_6;
struct C_37b440_7;
struct C_37b440_8;
struct C_37b440_11 {
    void sub_037b830(unsigned);
};
struct C_37b440_10 {
};
struct C_37b440 {
    void f_37b440();
    char _0[0x80];
    C_37b440_1* m80;
    char _88[0x1d8];
    C_37b440_10 m260;
    char _261[0xd8f];
    C_37b440_11 mff0;
    char _ff1[0x3cb];
    unsigned m13bc;
    unsigned m13c0;
    char _13c4[0x14];
    C_37b440_7* m13d8;
    char _13e0[0x8];
    C_37b440_8* m13e8;
    char _13f0[0x8];
    C_37b440_6* m13f8;
    char _1400[0x8];
    C_37b440_4* m1408;
    char _1410[0x8];
    C_37b440_5* m1418;
    char _1420[0x8];
    C_37b440_2* m1428;
    char _1430[0x38];
    void* m1468;
    C_37b440_3* m1470;
    char _1478[0x40];
    unsigned char m14b8;
};
struct C_37b440_9 {
    char _0[0x10];
    V4 m10;
};
struct C_37b440_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*);
    char _0[0xb0];
    C_37b440_9 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_37b440_2 {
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
    char _8[0xc2];
    unsigned short mca;
};
struct C_37b440_3 {
    void sub_037b9f0();
};
struct C_37b440_4 {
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
struct C_37b440_5 {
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
struct C_37b440_6 {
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
struct C_37b440_7 {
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
struct C_37b440_8 {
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
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_37b440_9 data_1cc6e10;
LOCAL void C_37b440::f_37b440() {
    V4 q0_12;
    C_37b440_1* x0_1;
    C_37b440_2* x0_2;
    C_37b440_3* x0_3;
    C_37b440_4* x0_4;
    C_37b440_5* x0_5;
    C_37b440_6* x0_6;
    C_37b440_7* x0_7;
    C_37b440_8* x0_8;
    C_37b440_1* x20_1;
    unsigned long x8_15;
    bool x8_25;
    bool x8_29;
    C_37b440_9* x8_3;
    C_37b440_2* x8_33;
    m14b8 = 4;
    x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
        x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            }
            x8_3 = &x20_1->mb0;
        } else {
L37b6f8:;
            x8_3 = &data_1cc6e10;
        }
    } else {
        goto L37b6f8;
    }
    q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_3->m10);
    x8_15 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x0_2 = m1428;
    m13bc = (unsigned)x8_15;
    m13c0 = (unsigned)x8_15;
    x0_2->v24();
    x0_3 = m1470;
    m1468 = nullptr;
    m1470 = nullptr;
    x0_3->sub_037b9f0();
    x0_4 = m1408;
    x0_4->v21(1);
    x0_5 = m1418;
    x0_5->v21(1);
    x0_6 = m13f8;
    x0_6->v21(1);
    m13f8->m1c4 = 1;
    x0_7 = m13d8;
    x8_25 = isActive((const void*)x0_7);
    x0_7->m40 = x0_7->m40 | 1;
    if (isActive((const void*)x0_7) != x8_25) {
        [&]() INLINE noexcept { x0_7->v10(); }();
    }
    x0_8 = m13e8;
    x8_29 = isActive((const void*)x0_8);
    x0_8->m40 = x0_8->m40 | 1;
    if (isActive((const void*)x0_8) != x8_29) {
        [&]() INLINE noexcept { x0_8->v10(); }();
    }
    x8_33 = m1428;
    x8_33->mca = x8_33->mca & 0xfffffdff;
    mff0.sub_037b830(1);
}
}

namespace at_37b710 {
struct C_37b710_2;
struct C_37b710;
struct C_37b710_1;
struct C_37b710_3;
struct C_37b710_2 {
    void sub_037b830(unsigned);
};
struct C_37b710 {
    unsigned long sub_0378540(void*, void*);
    unsigned long f_37b710(void* x1, C_37b710_1* x2);
    char _0[0xff0];
    C_37b710_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_37b710_1 {
    char _0[0x20];
    C_37b710_3* m20;
};
struct C_37b710_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned long C_37b710::f_37b710(void* x1, C_37b710_1* x2) {
    void* undef;
    unsigned long x19_1;
    unsigned long x8_4;
    if (x2->m20->md == 2) {
        if (mffd == 2) {
            x8_4 = 0;
            x19_1 = 2;
        } else {
            x19_1 = 2;
            mff0.sub_037b830(2);
            x8_4 = 0;
        }
    } else {
        unsigned long x0_1 = sub_0378540(undef, x2);
        x8_4 = x0_1 & 65280;
        x19_1 = x0_1 & 255;
    }
    return x8_4 | x19_1;
}
}

namespace at_37b780 {
struct C_37b780;
struct C_37b780_1;
struct C_37b780_2;
struct C_37b780_3;
struct C_37b780_4;
struct C_37b780_5;
struct C_37b780_6;
struct C_37b780 {
    unsigned sub_0378890(unsigned, void*, unsigned) noexcept;
    unsigned f_37b780(unsigned long x1, void* x2, unsigned p3) noexcept;
    char _0[0x1428];
    C_37b780_3* m1428;
    char _1430[0x8];
    C_37b780_6* m1438;
    char _1440[0x18];
    C_37b780_5* m1458;
};
struct C_37b780_1 {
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
struct C_37b780_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_37b780_3 {
    char _0[0xc4];
    short mc4;
    short mc6;
};
struct C_37b780_4 {
    char _0[0xa0];
    unsigned long ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_37b780_5 {
    char _0[0x78];
    C_37b780_1* m78;
    char _80[0x8];
    C_37b780_4* m88;
    char _90[0x38];
    int mc8;
};
struct C_37b780_6 {
    void sub_0e3e830() noexcept;
};
unsigned C_37b780::f_37b780(unsigned long x1, void* x2, unsigned p3) noexcept {
    C_37b780_1* x0_3;
    unsigned x0_4;
    C_37b780_2* x0_6;
    unsigned x20_1;
    unsigned x21_1;
    unsigned x22_1;
    C_37b780_3* x8_1;
    C_37b780_4* x8_2;
    C_37b780_5* x9_1;
    unsigned long x9_2;
    x8_1 = m1428;
    x21_1 = (unsigned)x8_1->mc4;
    x22_1 = (unsigned)x8_1->mc6;
    x20_1 = sub_0378890((unsigned)x1, x2, p3 & 1);
    if ((int)x21_1 >= (int)x22_1) {
        goto L37b7c8;
    }
L37b7b4:;
    return (unsigned long)(x20_1 & 1);
L37b7c8:;
    x9_1 = m1458;
    x8_2 = x9_1->m88;
    if (x8_2) {
        goto L37b7f4;
    }
n2:;
    x0_3 = x9_1->m78;
    x0_4 = x0_3->v22();
L37b7e4:;
    if (x0_4 >> 0 & 1) {
        goto L37b7b4;
    }
L37b7e8:;
    m1438->sub_0e3e830();
    goto L37b7b4;
L37b7f4:;
    x9_2 = (long)x9_1->mc8;
    if (x9_2 >> 31 & 1 || (int)x8_2->mb8 <= (int)x9_2) {
        goto L37b7e8;
    }
n5:;
    x0_6 = *(C_37b780_2**)((char*)x8_2->ma0 + (x9_2 << 3));
    if (!x0_6) {
        goto L37b7e8;
    }
n6:;
    x0_4 = x0_6->v8(0);
    goto L37b7e4;
}
}

namespace at_37be10 {
struct C_37be10_6;
struct C_37be10_7;
struct C_37be10;
struct C_37be10_1;
struct C_37be10_2;
struct C_37be10_3;
struct C_37be10_4;
struct C_37be10_5;
struct C_37be10_6 {
    void sub_037b830(unsigned);
    void sub_037bf80();
};
struct C_37be10_7 {
    void sub_07c5b80(void*);
};
struct C_37be10 {
    void f_37be10();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_37be10_4* m80;
    char _88[0xf68];
    C_37be10_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x392];
    C_37be10_7 m1390;
    char _1391[0xf];
    V4 m13a0;
    char _13b0[0xc];
    unsigned m13bc;
    char _13c0[0x38];
    void* m13f8;
    char _1400[0x28];
    C_37be10_3* m1428;
};
struct C_37be10_1 {
    V4 m0;
};
struct C_37be10_2 {
    V4 m0;
};
struct C_37be10_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_37be10_4 {
    void sub_0fb73c0(void*);
};
struct C_37be10_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_37be10_5 data_1cc6e80;
void C_37be10::f_37be10() {
    C_37be10_1 fr10;
    C_37be10_2 fr0;
    C_37be10_3* x0_1 = m1428;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_037b830(x0_2);
        }
    }
    mff0.sub_037bf80();
    if (!(m40 >> 31 & 1)) {
        float s8_1 = data_1cc6e80.m0;
        m1390.sub_07c5b80(&m1428);
        V4 q0_1 = m1428->mb0;
        if (mffd == 1) {
            q0_1 = vAdd(q0_1, m13a0);
        }
        fr10.m0 = q0_1;
        put<26, unsigned long, float, float>(&fr0, m13f8, (unsigned long)&fr10, 0.0f, s8_1);
        if (m1428->mdb == 0) {
            fr0.m0 = sub_07c58a0(m13bc);
            C_37be10_4* x0_8 = m80;
            if (x0_8) {
                x0_8->sub_0fb73c0(&fr0);
            }
        }
    }
}
}

namespace at_37c730 {
struct C_37c730;
struct C_37c730_1;
struct C_37c730_2;
struct C_37c730 {
    void f_37c730(unsigned char p1);
    char _0[0x13d0];
    unsigned long m13d0;
    char _13d8[0x10];
    C_37c730_1* m13e8;
    char _13f0[0xa8];
    void* m1498;
    Owner* m14a0;
};
struct C_37c730_1 {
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
struct C_37c730_2 {
    void* m0;
    Owner* m8;
};
void C_37c730::f_37c730(unsigned char p1) {
    C_37c730_1* x0_1;
    C_37c730_1* x0_3;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_8;
    C_37c730_2 fr0;
    x0_1 = m13e8;
    x1_1 = m1498;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m13e8;
        fr0.m0 = m1498;
        x8_8 = m14a0;
        fr0.m8 = x8_8;
        if (x8_8) {
            x8_8->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        cw.on = false;
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if (p1 <= 3) {
        m13d0 = 0x3c00003c888889ul;
    }
}
}

namespace at_37c860 {
struct C_37c860_1;
struct C_37c860;
struct C_37c860_1 {
    void sub_037b830(unsigned);
};
struct C_37c860 {
    void f_37c860();
    char _0[0xff0];
    C_37c860_1 mff0;
    char _ff1[0x3e3];
    short m13d4;
    short m13d6;
};
void C_37c860::f_37c860() {
    unsigned x8_1 = (unsigned)m13d4;
    unsigned x9_1 = (unsigned)m13d6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m13d4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_037b830(1);
}
}

namespace at_37c8a0 {
struct C_37c8a0;
struct C_37c8a0_1;
struct C_37c8a0_2;
struct C_37c8a0 {
    void sub_037e6c0();
    void f_37c8a0(unsigned char p1);
    char _0[0x13d0];
    unsigned long m13d0;
    char _13d8[0x10];
    C_37c8a0_1* m13e8;
    char _13f0[0xb8];
    void* m14a8;
    Owner* m14b0;
};
struct C_37c8a0_1 {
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
struct C_37c8a0_2 {
    void* m0;
    Owner* m8;
};
void C_37c8a0::f_37c8a0(unsigned char p1) {
    C_37c8a0_1* x0_1;
    C_37c8a0_1* x0_4;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_8;
    C_37c8a0_2 fr0;
    x0_1 = m13e8;
    x1_1 = m14a8;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_4 = m13e8;
        fr0.m0 = m14a8;
        x8_8 = m14b0;
        fr0.m8 = x8_8;
        if (x8_8) {
            x8_8->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        cw.on = false;
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if (p1 <= 3) {
        m13d0 = 0x3c00003c888889ul;
        sub_037e6c0();
    }
}
}

namespace at_37c9e0 {
struct C_37c9e0_1;
struct C_37c9e0;
struct C_37c9e0_1 {
    void sub_037b830(unsigned);
};
struct C_37c9e0 {
    void f_37c9e0();
    char _0[0xff0];
    C_37c9e0_1 mff0;
    char _ff1[0x3e3];
    short m13d4;
    short m13d6;
};
void C_37c9e0::f_37c9e0() {
    unsigned x8_1 = (unsigned)m13d4;
    unsigned x9_1 = (unsigned)m13d6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m13d4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_037b830(0);
}
}

namespace at_37ca20 {
struct C_37ca20;
struct C_37ca20_1;
struct C_37ca20_2;
struct C_37ca20_3;
struct C_37ca20_4;
struct C_37ca20_5;
struct C_37ca20_6;
struct C_37ca20 {
    void f_37ca20();
    char _0[0x13b0];
    void* m13b0;
    char _13b8[0x30];
    C_37ca20_1* m13e8;
    char _13f0[0x8];
    C_37ca20_4* m13f8;
    char _1400[0x8];
    C_37ca20_2* m1408;
    char _1410[0x8];
    C_37ca20_3* m1418;
    char _1420[0x8];
    C_37ca20_5* m1428;
    char _1430[0x58];
    void* m1488;
    Owner* m1490;
};
struct C_37ca20_1 {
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
struct C_37ca20_2 {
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
struct C_37ca20_3 {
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
struct C_37ca20_4 {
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
struct C_37ca20_5 {
    char _0[0xca];
    unsigned short mca;
};
struct C_37ca20_6 {
    void* m0;
    Owner* m8;
};
void C_37ca20::f_37ca20() {
    C_37ca20_1* x0_1;
    C_37ca20_2* x0_3;
    C_37ca20_3* x0_4;
    C_37ca20_4* x0_5;
    C_37ca20_1* x0_6;
    void* x1_1;
    Owner* x20_1;
    C_37ca20_5* x8_10;
    Owner* x8_12;
    C_37ca20_6 fr0;
    x0_1 = m13e8;
    x1_1 = m1488;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_6 = m13e8;
        fr0.m0 = m1488;
        x8_12 = m1490;
        fr0.m8 = x8_12;
        if (x8_12) {
            x8_12->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_6->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    x0_3 = m1408;
    m13b0 = nullptr;
    x0_3->v21(0);
    x0_4 = m1418;
    x0_4->v21(0);
    x0_5 = m13f8;
    x0_5->v21(0);
    m13f8->m1c4 = 0;
    x8_10 = m1428;
    x8_10->mca = x8_10->mca | 512;
}
}

namespace at_37cb80 {
struct C_37cb80_1;
struct C_37cb80;
struct C_37cb80_2;
struct C_37cb80_1 {
    void sub_037b830(unsigned);
};
struct C_37cb80 {
    void sub_037e0e0();
    void f_37cb80();
    char _0[0xff0];
    C_37cb80_1 mff0;
    char _ff1[0x3f7];
    C_37cb80_2* m13e8;
};
struct C_37cb80_2 {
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
void C_37cb80::f_37cb80() {
    if (m13e8->v23(0) >> 0 & 1) {
        sub_037e0e0();
        mff0.sub_037b830(3);
        return;
    }
}
}

namespace at_37cbd0 {
struct C_37cbd0;
struct C_37cbd0_1;
struct C_37cbd0_2;
struct C_37cbd0 {
    void f_37cbd0() noexcept;
    char _0[0x13d8];
    C_37cbd0_1* m13d8;
    char _13e0[0x8];
    C_37cbd0_2* m13e8;
};
struct C_37cbd0_1 {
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
struct C_37cbd0_2 {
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
void C_37cbd0::f_37cbd0() noexcept {
    C_37cbd0_1* x0_1 = m13d8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_37cbd0_2* x0_2 = m13e8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_37e0a0 {
struct C_37e0a0_2;
struct C_37e0a0;
struct C_37e0a0_1;
struct C_37e0a0_2 {
};
struct C_37e0a0 {
    void f_37e0a0(unsigned p1, unsigned p2);
    char _0[0xff0];
    C_37e0a0_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_37e0a0_1 {
    void sub_037b830(unsigned);
};
void C_37e0a0::f_37e0a0(unsigned p1, unsigned p2) {
    C_37e0a0_1* ad0 = (C_37e0a0_1*)&mff0;
    if ((p1 & 255) == 8) {
        if (mffd == 2) {
            return;
        }
        ad0->sub_037b830(2);
        return;
    }
    ad0->sub_037b830(p2);
}
}

namespace at_37e6c0 {
struct C_37e6c0;
struct C_37e6c0_1;
struct C_37e6c0 {
    void sub_037e700();
    void f_37e6c0();
    char _0[0x14b8];
    unsigned char m14b8;
};
struct C_37e6c0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_37e6c0_1 data_1c341f8;
void C_37e6c0::f_37e6c0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    m14b8 = x9_5 & 3;
    sub_037e700();
}
}

namespace at_37e700 {
struct C_37e700;
struct C_37e700_1;
struct C_37e700 {
    void f_37e700();
    char _0[0x13b0];
    float m13b0;
    float m13b4;
    char _13b8[0x4];
    unsigned m13bc;
    unsigned m13c0;
    char _13c4[0xc];
    unsigned long m13d0;
    char _13d8[0xe0];
    unsigned char m14b8;
};
struct C_37e700_1 {
    float m0;
};
extern C_37e700_1 data_1cc6e80;
void C_37e700::f_37e700() {
    float s0_1;
    float s0_2;
    unsigned long x8_3;
    unsigned x8_6;
    s0_1 = data_1cc6e80.m0;
    s0_2 = s0_1 + s0_1;
    m13b0 = s0_2;
    m13b4 = s0_2;
    x8_3 = m14b8;
    switch (x8_3) {
    case 0: goto L37e738;
    case 1: goto L37e74c;
    case 2: goto L37e758;
    case 3: goto L37e764;
    default: goto L37e744;
    }
L37e738:;
    x8_6 = 0xc0000000;
    m13bc = x8_6;
    goto L37e76c;
L37e744:;
    x8_6 = m13bc;
    goto L37e76c;
L37e74c:;
    x8_6 = 1073741824;
    m13bc = x8_6;
    goto L37e76c;
L37e758:;
    x8_6 = 2147483647;
    m13bc = x8_6;
    goto L37e76c;
L37e764:;
    x8_6 = 0;
    m13bc = 0;
L37e76c:;
    m13c0 = x8_6;
    m13d0 = 0x3c00003c888889ul;
}
}

}
// family 0x0370340 _ZN3per9at_3703408C_3703408f_370340Ev
// family 0x0372d10 _ZN3per9at_372d108C_372d108f_372d10Ev
// family 0x0372e40 _ZN3per9at_372e408C_372e408f_372e40Ev
// family 0x0373570 _ZN3per9at_3735708f_373570Ev
// family 0x03735b0 _ZN3per9at_3735b08C_3735b08f_3735b0Ev
// family 0x037b440 _ZN3per9at_37b4408C_37b4408f_37b440Ev
// family 0x037b710 _ZN3per9at_37b7108C_37b7108f_37b710EPvPNS0_10C_37b710_1E
// family 0x037b780 _ZN3per9at_37b7808C_37b7808f_37b780EmPvj
// family 0x037be10 _ZN3per9at_37be108C_37be108f_37be10Ev
// family 0x037c730 _ZN3per9at_37c7308C_37c7308f_37c730Eh
// family 0x037c860 _ZN3per9at_37c8608C_37c8608f_37c860Ev
// family 0x037c8a0 _ZN3per9at_37c8a08C_37c8a08f_37c8a0Eh
// family 0x037c9e0 _ZN3per9at_37c9e08C_37c9e08f_37c9e0Ev
// family 0x037ca20 _ZN3per9at_37ca208C_37ca208f_37ca20Ev
// family 0x037cb80 _ZN3per9at_37cb808C_37cb808f_37cb80Ev
// family 0x037cbd0 _ZN3per9at_37cbd08C_37cbd08f_37cbd0Ev
// family 0x037e0a0 _ZN3per9at_37e0a08C_37e0a08f_37e0a0Ejj
// family 0x037e6c0 _ZN3per9at_37e6c08C_37e6c08f_37e6c0Ev
// family 0x037e700 _ZN3per9at_37e7008C_37e7008f_37e700Ev
