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
#include "actor/copies.h"
#include "actor/steps.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_500370 {
struct C_500370 {
    void sub_05046e0(unsigned, unsigned, float);
    void f_500370();
    char _0[0x1401];
    unsigned char m1401;
};
void C_500370::f_500370() {
    sub_05046e0(m1401 ^ 1, 1, 0.0f);
}
}

namespace at_5005e0 {
struct C_5005e0 {
    void f_5005e0();
    char _0[0x1420];
    unsigned char m1420;
};
void C_5005e0::f_5005e0() {
    m1420 = 1;
}
}

namespace at_5025e0 {
struct C_5025e0;
struct C_5025e0_1;
struct C_5025e0_3;
struct C_5025e0_2;
struct C_5025e0 {
    void f_5025e0(unsigned char p1, unsigned p2);
    C_5025e0_2* m0;
    Owner* m8;
};
struct C_5025e0_1 {
    void sub_04fc000();
};
struct C_5025e0_3 {
    void sub_04ff750(unsigned);
};
struct C_5025e0_2 {
    char _0[0xff0];
    C_5025e0_3 mff0;
    char _ff1[0x42f];
    unsigned char m1420;
};
LOCAL void C_5025e0::f_5025e0(unsigned char p1, unsigned p2) {
    C_5025e0_1* x19_1;
    C_5025e0_2* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_5025e0_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        if ((p1 >= 4 && p1 <= 8)) {
            x8_1->m1420 = 1;
        }
        x8_1->mff0.sub_04ff750(p2);
    }
    x19_1->sub_04fc000();
}
}

namespace at_5027b0 {
struct C_5027b0;
struct C_5027b0_1;
struct C_5027b0_2;
struct C_5027b0 {
    void f_5027b0(void* x1, void* x2);
    C_5027b0_1* m0;
    Owner* m8;
};
struct C_5027b0_1 {
    void sub_04ff360(void*, void*, unsigned);
};
struct C_5027b0_2 {
    void sub_04fc000() noexcept;
};
LOCAL void C_5027b0::f_5027b0(void* x1, void* x2) {
    Owner* x0_1;
    C_5027b0_1* x0_3;
    C_5027b0_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_5027b0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_04fc000();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_04ff360(x1, x2, 1);
        cw.on = false;
    }
    x19_1->sub_04fc000();
}
}

namespace at_504060 {
struct C_504060;
struct C_504060_1;
struct C_504060_2;
struct C_504060_3;
struct C_504060 {
    unsigned f_504060();
    C_504060_2* m0;
    void* m8;
};
struct C_504060_1 {
    void* m0;
};
struct C_504060_2 {
    char _0[0x4ed];
    unsigned char m4ed;
};
struct C_504060_3 {
    char _0[0x28];
    unsigned char m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_504060_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned C_504060::f_504060() {
    unsigned x0_3;
    C_504060_1* x0_5;
    void* x20_1;
    C_504060_2* x8_1;
    C_504060_2* x8_4;
    unsigned long x8_7;
    unsigned long x9_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m0;
    x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x8_4 = m0;
        x9_3 = x8_4->m4ed;
        if (x9_3 >= 64) {
            x0_5 = lib___cxa_allocate_exception(16);
            cw.on = true;
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e02e0);
            cw.on = false;
            x0_5->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x0_5, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
        } else {
            x8_7 = (*(C_504060_3**)((char*)((char*)x8_4 + (x9_3 << 3)) + 4928))->m28;
            if ((unsigned)x8_7 <= 21) {
                x0_3 = 2098179 >> (unsigned)x8_7 & 1;
            } else {
                goto L504120;
            }
            return x0_3;
        }
    } else {
L504120:;
        x0_3 = 0;
        return x0_3;
    }
}
}

namespace at_5067d0 {
struct C_5067d0_1;
struct C_5067d0_2;
struct C_5067d0_3;
struct C_5067d0;
struct C_5067d0_1 {
    void* m0;
};
struct C_5067d0_2 {
    void* m0;
};
struct C_5067d0_3 {
    void* m0;
};
struct C_5067d0 {
    void sub_0506990(void*);
    void f_5067d0(void* x1);
    void* m0;
    char _8[0x9a];
    unsigned short ma2;
    unsigned short ma4;
    char _a6[0xf4a];
    C_5067d0_1 mff0;
    char _ff8[0x98];
    void* m1090;
    unsigned m1098;
    unsigned char m109c;
    char _109d[0x23];
    void* m10c0;
    char _10c8[0x8];
    void* m10d0;
    char _10d8[0x300];
    void* m13d8;
    unsigned short m13e0;
    char _13e2[0x6];
    C_5067d0_2 m13e8;
    char _13f0[0x80];
    unsigned char m1470;
    char _1471[0x3];
    float m1474;
    unsigned m1478;
    char _147c[0x4];
    void* m1480;
    void* m1488;
    void* m1490;
    unsigned char m1498;
    char _1499[0x7];
    C_5067d0_3 m14a0;
    char _14a8[0x38];
    void* m14e0;
    char _14e8[0x8];
    void* m14f0;
    void* m14f8;
    void* m1500;
    unsigned long m1508;
    unsigned long m1510;
    float m1518;
    unsigned char m151c;
    char _151d[0x3];
    unsigned char m1520;
};
extern char data_1b62dc8;
extern char data_1b933f0;
extern char data_1b93550;
extern char data_1bbb548;
void C_5067d0::f_5067d0(void* x1) {
    sub_0506990(x1);
    unsigned x8_1 = ma2;
    m0 = &data_1b933f0;
    unsigned x9_3 = ma4;
    ma2 = x8_1 | 16;
    ma4 = x9_3 | 259;
    m1098 = 0;
    m109c = 0;
    C_5067d0_1* ar0 = &mff0;
    C_5067d0_1* el0 = ar0 + 20;
    do {
        el0 = el0 - 1;
        el0->m0 = nullptr;
    } while (el0 != ar0);
    *(unsigned short*)((char*)this + 4253) = 65535;
    m1090 = &data_1b93550;
    m13d8 = &data_1b62dc8;
    m10c0 = nullptr;
    m10d0 = nullptr;
    m13e0 = 0;
    C_5067d0_2* ar1 = &m13e8;
    C_5067d0_2* el1 = ar1 + 16;
    do {
        el1 = el1 - 1;
        el1->m0 = nullptr;
    } while (el1 != ar1);
    m1470 = 16;
    m1474 = -1.0f;
    m1478 = 0xffff0000;
    m1498 = 0;
    m1490 = nullptr;
    m1488 = nullptr;
    m1480 = nullptr;
    *(void**)((char*)this + 5325) = nullptr;
    C_5067d0_3* ar2 = &m14a0;
    C_5067d0_3* el2 = ar2 + 6;
    do {
        el2 = el2 - 1;
        el2->m0 = nullptr;
    } while (el2 != ar2);
    m14e0 = &data_1bbb548;
    void* x9_10 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m14f0 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1508 = 1056964608;
    m1510 = 0x38e38e300000000ul;
    m1518 = 1.0f;
    m14f8 = x9_10;
    m1500 = nullptr;
    m151c = 0;
    m1520 = 0;
}
}

namespace at_508870 {
struct C_508870;
struct C_508870_1;
struct C_508870_2;
struct C_508870_3;
struct C_508870 {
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
    void sub_0509a30();
    void sub_0509c70();
    void sub_0509f20();
    void sub_050a250();
    void sub_050a400(void*);
    void sub_050a950(void*);
    void sub_050ae80(void*);
    void sub_050b440();
    void sub_050b660();
    void sub_050b8a0(void*);
    void sub_050bcb0();
    void f_508870();
    void* m8;
    void* m10;
};
struct C_508870_1 {
    void sub_018f590();
};
struct C_508870_2 {
    void sub_0508fc0(void*, void*);
    void* m0;
    C_508870_1* m8;
};
struct C_508870_3 {
    void* m0;
    C_508870_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_508870::f_508870() {
    C_508870_1* x19_1;
    void* x1_1;
    C_508870_1* x21_1;
    void* x2_1;
    C_508870_2 fr10;
    C_508870_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_0508fc0(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_018f590();
    sub_0509a30();
    sub_0509c70();
    sub_0509f20();
    sub_050a250();
    sub_050a400(&fr0);
    sub_050a950(&fr0);
    sub_050ae80(&fr0);
    sub_050b440();
    sub_050b660();
    sub_050b8a0(&fr0);
    sub_050bcb0();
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

namespace at_5089c0 {
struct C_5089c0;
struct C_5089c0_1;
struct C_5089c0_2;
struct C_5089c0 {
    void sub_001de40() noexcept;
    void f_5089c0() noexcept;
    char _0[0x1080];
    C_5089c0_1* m1080;
};
struct C_5089c0_1 {
    void sub_0fb6b70();
    char _0[0x140];
    C_5089c0_2* m140;
};
struct C_5089c0_2 {
    void sub_0fb8e20() noexcept;
};
void C_5089c0::f_5089c0() noexcept {
    C_5089c0_1* x20_1 = m1080;
    C_5089c0_2* x21_1 = x20_1->m140;
    if (x21_1) {
        x20_1->m140 = nullptr;
        x21_1->sub_0fb8e20();
        ::operator delete(x21_1);
        x20_1->sub_0fb6b70();
    }
    sub_001de40();
}
}

namespace at_508b60 {
struct C_508b60 {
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
    void f_508b60();
    char _8[0x1518];
    unsigned char m1520;
};
void C_508b60::f_508b60() {
    if (m1520 != 0) {
        return;
    }
    v24();
}
}

namespace at_508b80 {
struct C_508b80 {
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
    virtual void v25();
    void f_508b80();
    char _8[0x1518];
    unsigned char m1520;
};
void C_508b80::f_508b80() {
    if (m1520 != 0) {
        return;
    }
    v25();
}
}

namespace at_508ba0 {
struct C_508ba0_2;
struct C_508ba0;
struct C_508ba0_1;
struct C_508ba0_2 {
    void sub_0508e00(unsigned);
};
struct C_508ba0 {
    void sub_0508d20();
    void f_508ba0();
    char _0[0xff0];
    C_508ba0_1* mff0;
    char _ff8[0x98];
    C_508ba0_2 m1090;
    char _1091[0x3df];
    unsigned char m1470;
    char _1471[0x5f];
    unsigned m14d0;
    unsigned char m14d4;
};
struct C_508ba0_1 {
    char _0[0x295];
    unsigned char m295;
};
void C_508ba0::f_508ba0() {
    mff0->m295 = 1;
    sub_0508d20();
    m14d0 = 0;
    m14d4 = 0;
    m1470 = 16;
    m1090.sub_0508e00(0);
}
}

namespace at_508c30 {
struct C_508c30;
struct C_508c30_1;
struct C_508c30_2;
struct C_508c30 {
    void sub_0508040(unsigned, unsigned, unsigned);
    unsigned long f_508c30(unsigned long x1, unsigned long x2, unsigned p3);
    char _0[0x1050];
    C_508c30_2* m1050;
    char _1058[0x458];
    C_508c30_1* m14b0;
};
struct C_508c30_1 {
    char _0[0xc4];
    short mc4;
    short mc6;
    char _c8[0x4];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_508c30_2 {
    void sub_00e84b0(unsigned, unsigned);
};
unsigned long C_508c30::f_508c30(unsigned long x1, unsigned long x2, unsigned p3) {
    C_508c30_1* x8_1 = m14b0;
    unsigned x20_1 = (unsigned)x8_1->mc4;
    unsigned x21_1 = (unsigned)x8_1->mc6;
    sub_0508040((unsigned)x1, (unsigned)x2, p3 & 1);
    if ((int)x20_1 >= (int)x21_1) {
        C_508c30_1* x8_2 = m14b0;
        unsigned char x9_2 = topStep(x8_2->mcc);
        if (x8_2->mdb >= x9_2) {
            m1050->sub_00e84b0(0, 0);
        }
    }
    return 1;
}
}

namespace at_508d20 {
struct C_508d20;
struct C_508d20_1;
struct C_508d20_2;
struct C_508d20_3;
struct C_508d20_4;
struct C_508d20_5;
struct C_508d20 {
    void f_508d20() noexcept;
    char _0[0x80];
    C_508d20_3* m80;
    char _88[0x1438];
    C_508d20_2* m14c0;
    char _14c8[0x44];
    unsigned m150c;
    unsigned m1510;
};
struct C_508d20_1 {
    V4 m0;
};
struct C_508d20_2 {
    void sub_08ebec0();
    V4 m0;
    char _10[0x18];
    unsigned m28;
    unsigned m2c;
    unsigned m30;
};
struct C_508d20_3 {
    void sub_0fb6e00(void*);
    void sub_0fb73c0(void*);
};
struct C_508d20_4 {
    unsigned char m0;
};
struct C_508d20_5 {
    unsigned m0;
};
V4 sub_07c58a0(unsigned) noexcept;
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_508d20_4 data_1caff20;
extern C_508d20_5 data_1caff28;
void C_508d20::f_508d20() noexcept {
    unsigned x9_2;
    C_508d20_1 fr0;
    C_508d20_2* x8_1 = m14c0;
    if (!(x8_1->m30 >> 31 & 1)) {
        x9_2 = 0;
    } else {
        x9_2 = x8_1->m28 - 1;
    }
    x8_1->m2c = x9_2;
    m14c0->sub_08ebec0();
    fr0.m0 = m14c0->m0;
    C_508d20_3* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb6e00(&fr0);
    }
    if (!((unsigned long)__atomic_load_n(&data_1caff20.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1caff20) != 0) {
        data_1caff28.m0 = 0xc0000000;
        __cxa_guard_release(&data_1caff20);
    }
    unsigned x0_3 = data_1caff28.m0;
    m150c = x0_3;
    m1510 = x0_3;
    fr0.m0 = sub_07c58a0(x0_3);
    C_508d20_3* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb73c0(&fr0);
    }
}
}

namespace at_50bcb0 {
struct C_50bcb0_0;
struct C_50bcb0_1;
struct C_50bcb0_2;
struct C_50bcb0_3;
struct C_50bcb0_0 {
    C_50bcb0_2* m0;
    void* m8;
};
struct C_50bcb0_1 {
    void* m0;
};
struct C_50bcb0_2 {
    char _0[0x30];
    unsigned m30;
};
struct C_50bcb0_3 {
    char _0[0x118];
    C_50bcb0_1* m118;
    C_50bcb0_1* m120;
    char _128[0x1398];
    C_50bcb0_2* m14c0;
    void* m14c8;
};
[[noreturn]] void* sub_0005350(void*);
void sub_0025db0(void*, void*, unsigned);
void sub_05071b0(void*);
void* lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
void f_50bcb0(C_50bcb0_3* x0) {
    C_50bcb0_1* x8_1 = x0->m118;
    if (x0->m120 == x8_1) {
        sub_0005350(lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&x0->m118));
        return;
    }
    void* x1_1 = x8_1->m0;
    C_50bcb0_0 fr0;
    [&]() INLINE noexcept { sub_0025db0(&fr0, x1_1, 120); }();
    C_50bcb0_2* x8_2 = fr0.m0;
    void* x9_2 = fr0.m8;
    void* x0_2 = x0->m14c8;
    x0->m14c0 = x8_2;
    x0->m14c8 = x9_2;
    sub_05071b0(x0_2);
    sub_05071b0(nullptr);
    x0->m14c0->m30 = 1;
}
}

namespace at_50cba0 {
struct C_50cba0_0;
struct C_50cba0_1;
struct C_50cba0_0 {
    void sub_0120150(void*);
    void* m0;
    char _8[0x18];
    C_50cba0_1* m20;
    char _28[0x8];
};
struct C_50cba0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b93770;
void f_50cba0(void* x0) {
    C_50cba0_0 fr0;
    fr0.m0 = &data_1b93770;
    fr0.m20 = (C_50cba0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_50cba0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_50ce70 {
struct C_50ce70;
struct C_50ce70_1;
struct C_50ce70 {
    void sub_0fac040();
    void f_50ce70(unsigned p1, unsigned p2) noexcept;
    char _0[0x1470];
    unsigned char m1470;
    char _1471[0x3f];
    C_50ce70_1* m14b0;
    char _14b8[0x68];
    unsigned char m1520;
};
struct C_50ce70_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_50ce70::f_50ce70(unsigned p1, unsigned p2) noexcept {
    if ((p1 & 255) == 11) {
        if (m1520 != 0) {
            sub_0fac040();
            return;
        }
        C_50ce70_1* x8_5 = m14b0;
        x8_5->mca = x8_5->mca | 2048;
        m1470 = 0;
        return;
    }
    m1470 = p2;
}
}

namespace at_50ced0 {
struct C_50ced0;
struct C_50ced0_1;
struct C_50ced0_2;
struct C_50ced0_3;
struct C_50ced0_4;
struct C_50ced0_5;
struct C_50ced0_6;
struct C_50ced0_7;
struct C_50ced0_8;
struct C_50ced0_9;
struct C_50ced0_10;
struct C_50ced0 {
    void f_50ced0();
    char _0[0xa2];
    unsigned short ma2;
    char _a4[0xf4c];
    C_50ced0_3* mff0;
    char _ff8[0x68];
    C_50ced0_5* m1060;
    char _1068[0x8];
    C_50ced0_6* m1070;
    char _1078[0x8];
    C_50ced0_4* m1080;
    char _1088[0x3f8];
    C_50ced0_8* m1480;
    C_50ced0_8* m1488;
    char _1490[0x8];
    unsigned char m1498;
    char _1499[0x7];
    C_50ced0_9* m14a0;
    char _14a8[0x8];
    C_50ced0_7* m14b0;
    char _14b8[0x48];
    void* m1500;
    char _1508[0xc];
    unsigned m1514;
    unsigned m1518;
};
struct C_50ced0_1 {
    void* m0;
    unsigned long m8;
};
struct C_50ced0_2 {
    void* m0;
    unsigned long m8;
};
struct C_50ced0_3 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x16c];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
struct C_50ced0_4 {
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
struct C_50ced0_5 {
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
struct C_50ced0_6 {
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
struct C_50ced0_7 {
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
struct C_50ced0_8 {
    char _0[0x8];
    Owner* m8;
};
struct C_50ced0_9 {
    char _0[0x58];
    C_50ced0_10* m58;
};
struct C_50ced0_10 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16ce527;
extern char data_16dc7b9;
void C_50ced0::f_50ced0() {
    C_50ced0_1 fr10;
    C_50ced0_2 fr0;
    unsigned x8_1 = ma2;
    if (x8_1 >> 2 & 1) {
        ma2 = x8_1 & 0xfffffffb;
    }
    mff0->m1c4 = 0;
    C_50ced0_3* x8_4 = mff0;
    put16(x8_4->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    C_50ced0_3* x0_1 = mff0;
    x0_1->v21(0);
    C_50ced0_4* x0_2 = m1080;
    x0_2->v21(0);
    C_50ced0_5* x0_3 = m1060;
    x0_3->v21(1);
    C_50ced0_6* x0_4 = m1070;
    x0_4->v21(1);
    C_50ced0_7* x0_5 = m14b0;
    x0_5->v24();
    m1514 = 0;
    m1518 = 0;
    C_50ced0_8* x20_1 = m1480;
    C_50ced0_8* x8_16 = m1488;
    m1500 = nullptr;
    while ((unsigned long)x8_16 != (unsigned long)x20_1) {
        x8_16 = x8_16 - 1;
        Owner* x0_6 = x8_16->m8;
        if (x0_6) {
            x0_6->__release_weak();
        }
    }
    m1488 = x20_1;
    m1498 = 0;
    C_50ced0_9* x8_18 = m14a0;
    fr0.m0 = &data_16ce527;
    fr0.m8 = 11;
    C_50ced0_10* x0_7 = x8_18->m58;
    if (x0_7) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_7->sub_10d4ee0(&fr10, &fr0);
    }
    C_50ced0_7* x8_22 = m14b0;
    x8_22->mca = x8_22->mca & 0xfffff7ff;
    C_50ced0_3* x0_8 = mff0;
    bool x8_23 = isActive((const void*)x0_8);
    x0_8->m40 = x0_8->m40 & 0xfffffffe;
    if (x8_23 != isActive((const void*)x0_8)) {
        [&]() INLINE noexcept { x0_8->v10(); }();
    }
}
}

namespace at_50d070 {
void f_50d070(void* x0) {
    timerStart(((char*)x0 + 5236), randomNext() % 11 + 10);
}
}

namespace at_50d0e0 {
struct C_50d0e0 {
    void f_50d0e0();
    char _0[0x1470];
    unsigned char m1470;
    char _1471[0x7];
    short m1478;
    short m147a;
};
void C_50d0e0::f_50d0e0() {
    unsigned x8_1 = (unsigned)m1478;
    if ((int)x8_1 >= (int)m147a) {
        m1470 = 2;
        return;
    }
    m1478 = x8_1 + 1;
}
}

namespace at_50d110 {
struct C_50d110;
struct C_50d110_1;
struct C_50d110_2;
struct C_50d110_3;
struct C_50d110_4;
struct C_50d110_5;
struct C_50d110 {
    void sub_0508d20() noexcept;
    void sub_050dff0() noexcept;
    float sub_050e100() noexcept;
    void f_50d110() noexcept;
    char _0[0xff0];
    C_50d110_3* mff0;
    char _ff8[0xa4];
    unsigned char m109c;
    char _109d[0x403];
    C_50d110_4* m14a0;
    char _14a8[0x28];
    float m14d0;
    unsigned char m14d4;
    char _14d5[0x3f];
    unsigned m1514;
    float m1518;
};
struct C_50d110_1 {
    void* m0;
    unsigned long m8;
};
struct C_50d110_2 {
    void* m0;
    unsigned long m8;
};
struct C_50d110_3 {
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
struct C_50d110_4 {
    char _0[0x58];
    C_50d110_5* m58;
};
struct C_50d110_5 {
    void sub_10d4410(void*, void*) noexcept;
    void sub_10d4ee0(void*, void*) noexcept;
};
extern char data_16ce527;
extern char data_16dc7b9;
void C_50d110::f_50d110() noexcept {
    C_50d110_1 fr10;
    C_50d110_2 fr0;
    m109c = 0;
    sub_0508d20();
    C_50d110_3* x0_1 = mff0;
    bool x8_2 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_2 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    sub_050dff0();
    m1514 = 11930464;
    m1518 = 0.5f;
    m14d0 = sub_050e100();
    m14d4 = 1;
    C_50d110_4* x19_2 = m14a0;
    fr0.m0 = &data_16ce527;
    fr0.m8 = 11;
    C_50d110_5* x0_4 = x19_2->m58;
    if (x0_4) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4ee0(&fr10, &fr0);
        C_50d110_5* x0_5 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_5->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_50d670 {
struct C_50d670;
struct C_50d670_1;
struct C_50d670_2;
struct C_50d670 {
    void f_50d670(unsigned char p1);
    char _0[0xff0];
    C_50d670_1* mff0;
    char _ff8[0x88];
    C_50d670_2* m1080;
    char _1088[0x478];
    void* m1500;
    char _1508[0xc];
    unsigned m1514;
    unsigned m1518;
};
struct C_50d670_1 {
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
struct C_50d670_2 {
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
void C_50d670::f_50d670(unsigned char p1) {
    mff0->v21(1);
    m1080->v21(1);
    m1514 = 0;
    m1518 = 0;
    if (p1 != 3) {
        m1500 = nullptr;
    }
}
}

namespace at_50d6d0 {
struct C_50d6d0 {
    void sub_050dff0();
    void f_50d6d0();
    char _0[0x1504];
    float m1504;
    float m1508;
    char _150c[0x8];
    unsigned m1514;
    unsigned m1518;
};
void C_50d6d0::f_50d6d0() {
    sub_050dff0();
    m1514 = 59652320;
    m1518 = 0;
    m1504 = 0.08f;
    m1508 = 0.78f;
}
}

namespace at_50d950 {
struct C_50d950;
struct C_50d950_1;
struct C_50d950 {
    void f_50d950();
    char _0[0xff0];
    C_50d950_1* mff0;
    char _ff8[0x508];
    void* m1500;
};
struct C_50d950_1 {
    char _0[0x295];
    unsigned char m295;
};
void C_50d950::f_50d950() {
    mff0->m295 = 1;
    m1500 = nullptr;
}
}

namespace at_50d970 {
struct C_50d970;
struct C_50d970_1;
struct C_50d970 {
    void sub_050dcc0();
    void f_50d970();
    char _0[0x1010];
    C_50d970_1* m1010;
    char _1018[0x4f4];
    unsigned m150c;
    unsigned m1510;
};
struct C_50d970_1 {
    void sub_050dc10(float);
    float sub_050dc50(unsigned);
};
void C_50d970::f_50d970() {
    sub_050dcc0();
    m1010->sub_050dc50(1);
    m1010->sub_050dc10(1.0f);
    m1510 = -(m150c & 0x80000000 | 1073741824);
}
}

namespace at_50dbb0 {
struct C_50dbb0;
struct C_50dbb0_1;
struct C_50dbb0_2;
struct C_50dbb0_3;
struct C_50dbb0 {
    void f_50dbb0();
    char _0[0x80];
    C_50dbb0_2* m80;
    char _88[0xf88];
    C_50dbb0_3* m1010;
    char _1018[0x4f4];
    unsigned m150c;
    unsigned m1510;
};
struct C_50dbb0_1 {
    V4 m0;
};
struct C_50dbb0_2 {
    void sub_0fb73c0(void*);
};
struct C_50dbb0_3 {
    void sub_050dc10(float);
    void sub_050dc50(unsigned);
};
V4 sub_07c58a0(unsigned);
void C_50dbb0::f_50dbb0() {
    C_50dbb0_1 fr0;
    m1010->sub_050dc10(0.0f);
    m1010->sub_050dc50(0);
    unsigned x0_3 = m1510;
    m150c = x0_3;
    fr0.m0 = sub_07c58a0(x0_3);
    C_50dbb0_2* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb73c0(&fr0);
    }
}
}

namespace at_50dcc0 {
struct C_50dcc0;
struct C_50dcc0_1;
struct C_50dcc0_2;
struct C_50dcc0_3;
struct C_50dcc0 {
    void f_50dcc0() noexcept;
    char _0[0x1010];
    C_50dcc0_1* m1010;
    char _1018[0x8];
    void* m1020;
    C_50dcc0_2* m1028;
};
struct C_50dcc0_1 {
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
struct C_50dcc0_2 {
    void sub_0173170() noexcept;
};
struct C_50dcc0_3 {
    void* m0;
    C_50dcc0_2* m8;
};
void C_50dcc0::f_50dcc0() noexcept {
    C_50dcc0_1* x0_1;
    C_50dcc0_2* x19_1;
    C_50dcc0_2* x8_2;
    void* x9_1;
    C_50dcc0_3 fr0;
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
        x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_50dd80 {
struct C_50dd80;
struct C_50dd80_1;
struct C_50dd80_2;
struct C_50dd80_3;
struct C_50dd80 {
    unsigned sub_050de60(void*);
    unsigned f_50dd80();
    char _0[0x1480];
    C_50dd80_2* m1480;
    C_50dd80_2* m1488;
};
struct C_50dd80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_50dd80_2 {
    void* m0;
    Owner* m8;
};
struct C_50dd80_3 {
    void* m0;
    C_50dd80_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_50dd80::f_50dd80() {
    Owner* x0_1;
    C_50dd80_1* x0_2;
    unsigned x0_5;
    unsigned x21_1;
    C_50dd80_2* x22_1;
    C_50dd80_2* x23_1;
    C_50dd80_3 fr0;
    x22_1 = m1480;
    x23_1 = m1488;
    if (x22_1 == x23_1) {
        goto L50de08;
    }
L50ddac:;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x0_1 = x22_1->m8;
    if (!x0_1) {
        goto L50de48;
    }
n2:;
    x0_2 = (C_50dd80_1*)x0_1->lock();
    fr0.m8 = x0_2;
    if (!x0_2) {
        goto L50de4c;
    }
n3:;
    fr0.m0 = x22_1->m0;
    x21_1 = sub_050de60(&fr0);
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L50de24;
    }
n4:;
    if (x21_1 >> 0 & 1) {
        goto L50de40;
    }
L50ddfc:;
    x22_1 = x22_1 + 1;
    if (x22_1 != x23_1) {
        goto L50ddac;
    }
L50de08:;
    x0_5 = 0;
L50de0c:;
    return x0_5;
L50de24:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (!(x21_1 >> 0 & 1)) {
        goto L50ddfc;
    }
L50de40:;
    x0_5 = 1;
    goto L50de0c;
L50de48:;
    fr0.m8 = nullptr;
L50de4c:;
    if (!(sub_050de60(&fr0) >> 0 & 1)) {
        goto L50ddfc;
    }
    goto L50de40;
}
}

namespace at_50dff0 {
struct C_50dff0;
struct C_50dff0_1;
struct C_50dff0_2;
struct C_50dff0 {
    void f_50dff0() noexcept;
    char _0[0x1010];
    C_50dff0_1* m1010;
    char _1018[0x18];
    void* m1030;
    Owner* m1038;
};
struct C_50dff0_1 {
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
struct C_50dff0_2 {
    void* m0;
    Owner* m8;
};
void C_50dff0::f_50dff0() noexcept {
    C_50dff0_1* x0_1;
    C_50dff0_1* x0_3;
    Owner* x19_2;
    void* x1_1;
    Owner* x8_4;
    C_50dff0_2 fr0;
    x1_1 = m1030;
    auto cw_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1_1) {
        x0_1 = m1010;
        if (!(x0_1->v19(x1_1) >> 0 & 1)) {
            x0_3 = m1010;
            fr0.m0 = m1030;
            x8_4 = m1038;
            fr0.m8 = x8_4;
            if (x8_4) {
                x8_4->__add_shared();
            }
            cw.on = true;
            x0_3->v17(&fr0, 0.05000000074505806f, 0.0f);
            cw.on = false;
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
    }
}
}

namespace at_50e5f0 {
struct C_50e5f0_0;
struct C_50e5f0_1;
struct C_50e5f0_0 {
    void* m0;
    Owner* m8;
};
struct C_50e5f0_1 {
    char _0[0x10];
    void* m10;
};
void sub_018f590(void*);
void sub_050e6b0(void*, void*);
LOCAL void f_50e5f0(C_50e5f0_0* x0, C_50e5f0_1* x1) {
    Owner* x19_1;
    void* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_050e6b0(x21_2, x1->m10);
    }
    sub_018f590(x19_1);
}
}

}
// family 0x0500370 _ZN3per9at_5003708C_5003708f_500370Ev
// family 0x05005e0 _ZN3per9at_5005e08C_5005e08f_5005e0Ev
// family 0x05025e0 _ZN3per9at_5025e08C_5025e08f_5025e0Ehj
// family 0x05027b0 _ZN3per9at_5027b08C_5027b08f_5027b0EPvS2_
// family 0x0504060 _ZN3per9at_5040608C_5040608f_504060Ev
// family 0x05067d0 _ZN3per9at_5067d08C_5067d08f_5067d0EPv
// family 0x0508870 _ZN3per9at_5088708C_5088708f_508870Ev
// family 0x05089c0 _ZN3per9at_5089c08C_5089c08f_5089c0Ev
// family 0x0508b60 _ZN3per9at_508b608C_508b608f_508b60Ev
// family 0x0508b80 _ZN3per9at_508b808C_508b808f_508b80Ev
// family 0x0508ba0 _ZN3per9at_508ba08C_508ba08f_508ba0Ev
// family 0x0508c30 _ZN3per9at_508c308C_508c308f_508c30Emmj
// family 0x0508d20 _ZN3per9at_508d208C_508d208f_508d20Ev
// family 0x050bcb0 _ZN3per9at_50bcb08f_50bcb0EPNS0_10C_50bcb0_3E
// family 0x050cba0 _ZN3per9at_50cba08f_50cba0EPv
// family 0x050ce70 _ZN3per9at_50ce708C_50ce708f_50ce70Ejj
// family 0x050ced0 _ZN3per9at_50ced08C_50ced08f_50ced0Ev
// family 0x050d070 _ZN3per9at_50d0708f_50d070EPv
// family 0x050d0e0 _ZN3per9at_50d0e08C_50d0e08f_50d0e0Ev
// family 0x050d110 _ZN3per9at_50d1108C_50d1108f_50d110Ev
// family 0x050d670 _ZN3per9at_50d6708C_50d6708f_50d670Eh
// family 0x050d6d0 _ZN3per9at_50d6d08C_50d6d08f_50d6d0Ev
// family 0x050d950 _ZN3per9at_50d9508C_50d9508f_50d950Ev
// family 0x050d970 _ZN3per9at_50d9708C_50d9708f_50d970Ev
// family 0x050dbb0 _ZN3per9at_50dbb08C_50dbb08f_50dbb0Ev
// family 0x050dcc0 _ZN3per9at_50dcc08C_50dcc08f_50dcc0Ev
// family 0x050dd80 _ZN3per9at_50dd808C_50dd808f_50dd80Ev
// family 0x050dff0 _ZN3per9at_50dff08C_50dff08f_50dff0Ev
// family 0x050e5f0 _ZN3per9at_50e5f08f_50e5f0EPNS0_10C_50e5f0_0EPNS0_10C_50e5f0_1E
