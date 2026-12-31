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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}

namespace per {
namespace at_b70010 {
struct C_b70010;
struct C_b70010_1;
struct C_b70010 {
    void f_b70010();
    char _0[0x2c8];
    void* m2c8;
    Owner* m2d0;
};
struct C_b70010_1 {
    void sub_0757e40(unsigned);
    void* m0;
    Owner* m8;
};
void C_b70010::f_b70010() {
    C_b70010_1 fr0;
    void* x8_1 = m2c8;
    Owner* x19_1 = m2d0;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        fr0.sub_0757e40(256);
        x19_1->__release_shared();
    } else {
        fr0.sub_0757e40(256);
    }
}
}

namespace at_b70320 {
struct C_b70320;
struct C_b70320_1;
struct C_b70320 {
    void f_b70320();
    char _0[0x2c8];
    C_b70320_1* m2c8;
};
struct C_b70320_1 {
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
void C_b70320::f_b70320() {
    m2c8->v21(0);
}
}

namespace at_b70500 {
struct C_b70500_0;
struct C_b70500_1;
struct C_b70500_0 {
    V4 m0;
};
struct C_b70500_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b70500_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_b70500_0 data_1cc6e10;
V4 f_b70500(C_b70500_1* x0) noexcept {
    C_b70500_0* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_1 = x8_2->m0;
    return vMix(q0_1, vOne(vGet(q0_1, 1) + 0.30000001192092896f), 0, 4, 2, 3);
}
}

namespace at_b70b30 {
struct C_b70b30_0;
struct C_b70b30_1;
struct C_b70b30_2;
struct C_b70b30_0 {
    char _0[0x80];
    void* m80;
    char _88[0x295];
    unsigned char m31d;
    char _31e[0x132];
    unsigned m450;
};
struct C_b70b30_1 {
    V4 m0;
};
struct C_b70b30_2 {
    C_b70b30_0* m0;
    Owner* m8;
};
unsigned sub_0b5b2c0(void*, void*);
void sub_0b5b730(void*);
void sub_0b5cc90(void*, void*, unsigned);
V4 sub_0b70500(void*);
void f_b70b30(C_b70b30_2* x0) {
    Owner* x19_1;
    C_b70b30_0* x20_2;
    C_b70b30_1 fr0;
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
        unsigned x8_2 = x20_2->m31d;
        if (x8_2 != 2) {
            if (x8_2 == 1) {
                x20_2->m450 = 0;
            }
        } else {
            if (sub_0b5b2c0(x20_2, &fr0) >> 0 & 1) {
                V4 q0_1 = sub_0b70500(x20_2->m80);
                fr0.m0 = vSub(q0_1, fr0.m0);
                sub_0b5cc90(x20_2, &fr0, 0);
            }
        }
    }
    sub_0b5b730(x19_1);
}
}

namespace at_b72170 {
struct C_b72170;
struct C_b72170_1;
struct C_b72170_2;
struct C_b72170 {
    void sub_0b72260(void*);
    void f_b72170(void* x1, C_b72170_2* x2);
};
struct C_b72170_1 {
    void sub_0fb5670(void*);
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    unsigned m158;
    unsigned char m15c;
    char _15d[0x3];
    void* m160;
    Owner* m168;
};
struct C_b72170_2 {
    void* m0;
    Owner* m8;
};
extern char data_1c49598;
LOCAL void C_b72170::f_b72170(void* x1, C_b72170_2* x2) {
    C_b72170_1* x0_2;
    Owner* x20_2;
    HIDDEN unsigned x23_1;
    void* x24_1;
    x0_2 = (C_b72170_1*)::operator new(368);
    x24_1 = x2->m0;
    x20_2 = x2->m8;
    if (x20_2) {
        x20_2->__add_weak();
    }
    x23_1 = 1;
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_weak();
        }
        if (x23_1 == 0) {
            return;
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2->sub_0fb5670(x1);
    cw.on = false;
    x0_2->m148 = nullptr;
    x0_2->m150 = nullptr;
    x0_2->m0 = &data_1c49598;
    x0_2->m158 = 500;
    x0_2->m15c = x23_1;
    x0_2->m160 = x24_1;
    x0_2->m168 = x20_2;
    if (x20_2) {
        x20_2->__add_weak();
    }
    x23_1 = 0;
    cw.on = true;
    sub_0b72260(x0_2);
    cw.on = false;
    if (x20_2) {
        x20_2->__release_weak();
    }
}
}

namespace at_b724c0 {
struct C_b724c0;
struct C_b724c0_1;
struct C_b724c0_2;
struct C_b724c0_3;
struct C_b724c0_4;
struct C_b724c0 {
    void f_b724c0(C_b724c0_4* x1, unsigned p2);
    char _0[0x2a8];
    C_b724c0_3* m2a8;
};
struct C_b724c0_1 {
    V4 m0;
};
struct C_b724c0_2 {
    void sub_1052c10(void*, void*, void*);
    char _0[0x70];
    unsigned m70;
    char _74[0x7c];
    unsigned mf0;
};
struct C_b724c0_3 {
    char _0[0x148];
    C_b724c0_2* m148;
};
struct C_b724c0_4 {
    void* sub_0b72570(unsigned long);
};
void C_b724c0::f_b724c0(C_b724c0_4* x1, unsigned p2) {
    C_b724c0_1 fr0;
    C_b724c0_2* x8_2 = m2a8->m148;
    x8_2->mf0 = 0;
    x8_2->m70 = 0;
    fr0.m0 = vMake(1.0f, 1.0f, 1.0f, 0.75f);
    if ((int)p2 >= 2) {
        unsigned long x21_1 = 0;
        do {
            C_b724c0_3* x24_1 = m2a8;
            void* x0_2 = x1->sub_0b72570(x21_1);
            x21_1 = x21_1 + 1;
            void* x2_1 = x1->sub_0b72570(x21_1);
            x24_1->m148->sub_1052c10(x0_2, x2_1, &fr0);
        } while ((unsigned long)(p2 - 1) != x21_1);
    }
}
}

namespace at_b75000 {
struct C_b75000_1;
struct C_b75000;
struct C_b75000_1 {
    void sub_0b750b0();
};
struct C_b75000 {
    void sub_0b75050();
    void sub_0b75100();
    void sub_0b75c40();
    void sub_0b760b0();
    void sub_0b76390();
    void f_b75000();
    char _0[0x320];
    C_b75000_1 m320;
    char _321[0x579];
    unsigned char m89a;
};
void C_b75000::f_b75000() {
    sub_0b75050();
    m320.sub_0b750b0();
    sub_0b75100();
    sub_0b75c40();
    sub_0b760b0();
    sub_0b76390();
    m89a = 0;
}
}

namespace at_b75050 {
struct C_b75050_1;
struct C_b75050;
struct C_b75050_1 {
    void sub_0b780d0(unsigned);
};
struct C_b75050 {
    void f_b75050();
    char _0[0x320];
    C_b75050_1 m320;
    char _321[0xc];
    unsigned char m32d;
    char _32e[0x432];
    unsigned m760;
};
void C_b75050::f_b75050() {
    unsigned x1_1;
    unsigned x8_1;
    x1_1 = m760;
    if (x1_1 > 16) {
        goto Lb750a0;
    }
n1:;
    x8_1 = m32d;
    if (x8_1 == 0) {
        goto Lb75098;
    }
n2:;
    if (x1_1 - 1 > 15) {
        goto Lb750a0;
    }
n3:;
    if (x8_1 == (unsigned char)x1_1) {
        goto Lb75098;
    }
n4:;
    m320.sub_0b780d0(x1_1);
    if (m760 == 0) {
        goto Lb750a0;
    }
Lb75098:;
    m760 = 17;
Lb750a0:;
}
}

namespace at_b77f40 {
struct C_b77f40;
struct C_b77f40_3;
struct C_b77f40_1;
struct C_b77f40_2;
struct C_b77f40 {
    float f_b77f40() noexcept;
    char _0[0x80];
    C_b77f40_1* m80;
    char _88[0x2a5];
    unsigned char m32d;
    char _32e[0x422];
    C_b77f40_2* m750;
    char _758[0x143];
    unsigned char m89b;
    char _89c[0x4];
    float m8a0;
};
struct C_b77f40_3 {
    char _0[0x4];
    float m4;
};
struct C_b77f40_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b77f40_3 mb0;
    char _b8[0x28];
    unsigned char me0;
};
struct C_b77f40_2 {
    char _0[0x10];
    float m10;
    float m14;
    float m18;
};
extern C_b77f40_3 data_1cc6e10;
float C_b77f40::f_b77f40() noexcept {
    float s0_2;
    float s0_4;
    float s1_6;
    float s8_1;
    C_b77f40_1* x20_1;
    C_b77f40_2* x8_1;
    unsigned x8_3;
    C_b77f40_3* x9_2;
    unsigned long x9_4;
    x8_1 = m750;
    s8_1 = x8_1->m10;
    x20_1 = m80;
    if (!x20_1) {
        goto Lb78028;
    }
n1:;
    if (x20_1->me0 != 0) {
        goto Lb77ff8;
    }
Lb77f6c:;
    x9_2 = &x20_1->mb0;
Lb77f70:;
    if (!(x9_2->m4 < x8_1->m18)) {
        goto Lb77f9c;
    }
n3:;
    s0_2 = m8a0;
    s8_1 = s0_2 + (x8_1->m14 - s0_2) * 0.05000000074505806f;
Lb77f9c:;
    x8_3 = m89b;
    s1_6 = (x8_3 == 0 ? 1.0f : 0.5f);
    x9_4 = m32d - 1;
    m8a0 = s8_1;
    s0_4 = 0.0f;
    switch (x9_4) {
    case 0: case 13: goto Lb78008;
    case 1: goto Lb78010;
    case 4: goto Lb77fe8;
    case 7: goto Lb7801c;
    case 8: case 9: case 10: case 11: case 12: goto Lb77fdc;
    default: goto Lb78020;
    }
Lb77fdc:;
    s0_4 = s8_1 * s1_6 * 0.0f;
Lb77fe8:;
    return s0_4;
Lb77ff8:;
    x20_1->sub_0fb63e0();
    x8_1 = m750;
    goto Lb77f6c;
Lb78008:;
    s0_4 = 5.0f;
    goto Lb77fe8;
Lb78010:;
    s0_4 = 0.30000001192092896f;
    goto Lb77fe8;
Lb7801c:;
    if (x8_3 == 0) {
        goto Lb77fdc;
    }
Lb78020:;
    s0_4 = s8_1 * s1_6;
    goto Lb77fe8;
Lb78028:;
    x9_2 = &data_1cc6e10;
    goto Lb77f70;
}
}

namespace at_b78360 {
struct C_b78360_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_b78360_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern char data_1c01008;
unsigned long f_b78360(unsigned long x0) {
    C_b78360_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)&data_1c01008 + (x0 << 3);
}
}

namespace at_b78800 {
struct C_b78800;
struct C_b78800_1;
struct C_b78800_2;
struct C_b78800 {
    void sub_0b75c40();
    void sub_0b78930();
    void f_b78800(unsigned p1);
    char _0[0x750];
    void* m750;
    int m758;
};
struct C_b78800_1 {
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
struct C_b78800_2 {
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
extern char data_16fecf0;
extern char data_16fed44;
extern char data_16fed98;
void C_b78800::f_b78800(unsigned p1) {
    C_b78800_1* x0_1;
    C_b78800_2* x0_2;
    unsigned long x20_1;
    unsigned long x8_1;
    void* x8_12;
    x8_1 = (long)m758;
    if ((unsigned)x8_1 != p1) {
        goto Lb7882c;
    }
Lb7881c:;
    return;
Lb7882c:;
    x0_1 = *(C_b78800_1**)((x8_1 << 4) + (char*)((char*)this + 744));
    x20_1 = p1;
    x0_1->v16(0);
    m758 = (unsigned)x20_1;
    x0_2 = *(C_b78800_2**)((char*)((char*)this + 744) + ((long)(x20_1 << 32) >> 28));
    x0_2->v16(1);
    sub_0b75c40();
    if ((unsigned)x20_1 == 2) {
        goto Lb78894;
    }
n2:;
    if ((unsigned)x20_1 == 1) {
        goto Lb788b4;
    }
n3:;
    if ((unsigned)x20_1 != 0) {
        goto Lb7881c;
    }
n4:;
    x8_12 = &data_16fecf0;
    goto Lb788bc;
Lb78894:;
    m750 = &data_16fed98;
    sub_0b78930();
    return;
Lb788b4:;
    x8_12 = &data_16fed44;
Lb788bc:;
    m750 = x8_12;
    goto Lb7881c;
}
}

namespace at_b788d0 {
struct C_b788d0_0;
struct C_b788d0_1;
struct C_b788d0_0 {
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
struct C_b788d0_1 {
    char _0[0x32d];
    unsigned char m32d;
    char _32e[0x42a];
    int m758;
    char _75c[0x4];
    unsigned m760;
};
void f_b788d0(C_b788d0_1* x0, unsigned long p1) {
    if (p1 >> 0 & 1) {
        (*(C_b788d0_0**)((char*)((char*)x0 + ((long)x0->m758 << 4)) + 744))->v16((unsigned)p1 & 1);
        return;
    }
    unsigned x8_4 = x0->m760;
    auto v_6_ = x0->m32d;
    if (x8_4 - 15 < 2 || x8_4 == 17 && (x0->m32d == 15 || v_6_ == 16)) {
        return;
    }
    (*(C_b788d0_0**)((char*)((char*)x0 + ((long)x0->m758 << 4)) + 744))->v16((unsigned)p1 & 1);
}
}

namespace at_b795d0 {
struct C_b795d0;
struct C_b795d0_1;
struct C_b795d0_2;
struct C_b795d0_3;
struct C_b795d0_4;
struct C_b795d0 {
    void sub_0b7b080(void*);
    void f_b795d0(unsigned char p1);
    char _0[0x770];
    void* m770;
    void* m778;
    Wide m780;
    char _790[0x108];
    unsigned char m898;
    char _899[0x3];
    unsigned char m89c;
};
struct C_b795d0_1 {
    void* m0;
    void* m8;
};
struct C_b795d0_2 {
    void sub_009b7b0(unsigned);
    unsigned sub_009ba40();
    void* m0;
    unsigned long m8;
};
struct C_b795d0_3 {
    void sub_009d3b0();
};
struct C_b795d0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00a6790(unsigned);
void sub_0b5be20(void*) noexcept;
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e355f;
extern char data_1b50000;
extern C_b795d0_3 data_1ca1d70;
extern C_b795d0_4 data_1cab240;
void C_b795d0::f_b795d0(unsigned char p1) {
    C_b795d0_1 fr10;
    C_b795d0_2 fr0;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    {
    auto c25_ = [&]() INLINE {
        sub_0b5be20(nullptr);
    };
    Guard<decltype(c25_)> c25{c25_, true};
    sub_0b7b080(&fr10);
    c25.on = false;
    }
    sub_0b5be20(nullptr);
    m778 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m770 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m780, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m898 = 0;
    m89c = p1 == 0;
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c26_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c26_)> c26{c26_, true};
        data_1ca1d70.sub_009d3b0();
        c26.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16e355f;
    fr0.m8 = 20;
    if (fr0.sub_009ba40() >> 0 & 1) {
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c27_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c27_)> c27{c27_, true};
            data_1ca1d70.sub_009d3b0();
            c27.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16e355f;
        fr0.m8 = 20;
        fr0.sub_009b7b0(1);
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c28_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c28_)> c28{c28_, true};
            data_1ca1d70.sub_009d3b0();
            c28.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        sub_00a6790(0);
    }
}
}

namespace at_b79a90 {
struct C_b79a90_3;
struct C_b79a90;
struct C_b79a90_1;
struct C_b79a90_2;
struct C_b79a90_3 {
};
struct C_b79a90 {
    void f_b79a90();
    char _0[0x7b0];
    C_b79a90_2* m7b0;
    char _7b8[0x8];
    C_b79a90_3 m7c0;
    char _7c1[0xdd];
    unsigned char m89e;
};
struct C_b79a90_1 {
    void* m0;
    unsigned long m8;
};
struct C_b79a90_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16ceb97;
void C_b79a90::f_b79a90() {
    C_b79a90_1 fr0;
    C_b79a90_2* x0_1 = m7b0;
    fr0.m0 = &data_16ceb97;
    fr0.m8 = 23;
    x0_1->sub_00aa9e0(&fr0, &m7c0, 1.0f, 1.0f);
    m89e = 0;
}
}

namespace at_b79b00 {
struct C_b79b00;
struct C_b79b00_1;
struct C_b79b00_2;
struct C_b79b00 {
    void f_b79b00();
    char _0[0x7c0];
    C_b79b00_1* m7c0;
    unsigned m7c8;
    char _7cc[0xd2];
    unsigned char m89e;
};
struct C_b79b00_1 {
    char _0[0x8];
    C_b79b00_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b79b00_2 {
    void sub_10e98c0(unsigned);
};
void C_b79b00::f_b79b00() {
    C_b79b00_1* x8_1 = m7c0;
    if (x8_1 && m7c8 == x8_1->m130) {
        C_b79b00_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    m89e = 0;
}
}

namespace at_b79b90 {
struct C_b79b90 {
    void f_b79b90();
    char _0[0x760];
    unsigned m760;
    char _764[0x10];
    float m774;
};
void C_b79b90::f_b79b90() {
    if (m774 < 0.0f) {
        m760 = 3;
    }
}
}

namespace at_b79bf0 {
struct C_b79bf0;
struct C_b79bf0_1;
struct C_b79bf0 {
    void f_b79bf0();
    char _0[0x328];
    unsigned m328;
    char _32c[0x424];
    C_b79bf0_1* m750;
    char _758[0x8];
    unsigned m760;
};
struct C_b79bf0_1 {
    char _0[0x1c];
    short m1c;
};
void C_b79bf0::f_b79bf0() {
    if (m328 >= (unsigned)m750->m1c) {
        m760 = 3;
    }
}
}

namespace at_b79c10 {
struct C_b79c10_3;
struct C_b79c10;
struct C_b79c10_1;
struct C_b79c10_2;
struct C_b79c10_3 {
};
struct C_b79c10 {
    void f_b79c10(unsigned p1);
    char _0[0x7b0];
    C_b79c10_2* m7b0;
    char _7b8[0x8];
    C_b79c10_3 m7c0;
};
struct C_b79c10_1 {
    void* m0;
    unsigned long m8;
};
struct C_b79c10_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c675a;
void C_b79c10::f_b79c10(unsigned p1) {
    C_b79c10_1 fr0;
    if ((p1 & 255) != 7) {
        C_b79c10_2* x8_2 = m7b0;
        fr0.m0 = &data_16c675a;
        fr0.m8 = 23;
        x8_2->sub_00aa9e0(&fr0, &m7c0, 1.0f, 1.0f);
    }
}
}

namespace at_b79d20 {
struct C_b79d20;
struct C_b79d20_1;
struct C_b79d20_2;
struct C_b79d20 {
    void f_b79d20(unsigned p1);
    char _0[0x7c0];
    C_b79d20_1* m7c0;
    unsigned m7c8;
};
struct C_b79d20_1 {
    char _0[0x8];
    C_b79d20_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b79d20_2 {
    void sub_10e98c0(unsigned);
};
void C_b79d20::f_b79d20(unsigned p1) {
    if ((p1 & 255) == 7) {
        return;
    }
    C_b79d20_1* x8_2 = m7c0;
    if (!x8_2 || m7c8 != x8_2->m130) {
        return;
    }
    C_b79d20_2* x0_1 = x8_2->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_2->m58);
        return;
    }
}
}

namespace at_b79d60 {
struct C_b79d60_3;
struct C_b79d60;
struct C_b79d60_1;
struct C_b79d60_2;
struct C_b79d60_3 {
};
struct C_b79d60 {
    void f_b79d60(unsigned p1);
    char _0[0x7b0];
    C_b79d60_2* m7b0;
    char _7b8[0x8];
    C_b79d60_3 m7c0;
};
struct C_b79d60_1 {
    void* m0;
    unsigned long m8;
};
struct C_b79d60_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c675a;
void C_b79d60::f_b79d60(unsigned p1) {
    C_b79d60_1 fr0;
    if ((p1 & 255) != 6) {
        C_b79d60_2* x8_2 = m7b0;
        fr0.m0 = &data_16c675a;
        fr0.m8 = 23;
        x8_2->sub_00aa9e0(&fr0, &m7c0, 1.0f, 1.0f);
    }
}
}

namespace at_b79e70 {
struct C_b79e70;
struct C_b79e70_1;
struct C_b79e70_2;
struct C_b79e70 {
    void f_b79e70(unsigned p1);
    char _0[0x7c0];
    C_b79e70_1* m7c0;
    unsigned m7c8;
};
struct C_b79e70_1 {
    char _0[0x8];
    C_b79e70_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b79e70_2 {
    void sub_10e98c0(unsigned);
};
void C_b79e70::f_b79e70(unsigned p1) {
    if ((p1 & 255) == 6) {
        return;
    }
    C_b79e70_1* x8_2 = m7c0;
    if (!x8_2 || m7c8 != x8_2->m130) {
        return;
    }
    C_b79e70_2* x0_1 = x8_2->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_2->m58);
        return;
    }
}
}

namespace at_b79ed0 {
struct C_b79ed0_0;
struct C_b79ed0_1;
struct C_b79ed0_2;
struct C_b79ed0_0 {
    void* m0;
    unsigned long m8;
};
struct C_b79ed0_1 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_b79ed0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
float sub_00a6510();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e355f;
extern char data_1b50000;
extern C_b79ed0_1 data_1ca1d70;
extern C_b79ed0_2 data_1cab240;
void f_b79ed0() {
    C_b79ed0_0 fr0;
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c11_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        data_1ca1d70.sub_009d3b0();
        c11.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_00a6510();
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c12_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        data_1ca1d70.sub_009d3b0();
        c12.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16e355f;
    fr0.m8 = 20;
    data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
}
}

namespace at_b7a480 {
struct C_b7a480_3;
struct C_b7a480;
struct C_b7a480_1;
struct C_b7a480_2;
struct C_b7a480_3 {
};
struct C_b7a480 {
    void f_b7a480(unsigned p1);
    char _0[0x7b0];
    C_b7a480_2* m7b0;
    char _7b8[0x8];
    C_b7a480_3 m7c0;
};
struct C_b7a480_1 {
    void* m0;
    unsigned long m8;
};
struct C_b7a480_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c675a;
void C_b7a480::f_b7a480(unsigned p1) {
    C_b7a480_1 fr0;
    if ((p1 & 255) != 13) {
        C_b7a480_2* x8_2 = m7b0;
        fr0.m0 = &data_16c675a;
        fr0.m8 = 23;
        x8_2->sub_00aa9e0(&fr0, &m7c0, 1.0f, 1.0f);
    }
}
}

namespace at_b7a5b0 {
struct C_b7a5b0;
struct C_b7a5b0_1;
struct C_b7a5b0_2;
struct C_b7a5b0 {
    void f_b7a5b0(unsigned p1);
    char _0[0x7c0];
    C_b7a5b0_1* m7c0;
    unsigned m7c8;
};
struct C_b7a5b0_1 {
    char _0[0x8];
    C_b7a5b0_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b7a5b0_2 {
    void sub_10e98c0(unsigned);
};
void C_b7a5b0::f_b7a5b0(unsigned p1) {
    if ((p1 & 255) == 13) {
        return;
    }
    C_b7a5b0_1* x8_2 = m7c0;
    if (!x8_2 || m7c8 != x8_2->m130) {
        return;
    }
    C_b7a5b0_2* x0_1 = x8_2->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_2->m58);
        return;
    }
}
}

namespace at_b7a5f0 {
struct C_b7a5f0_3;
struct C_b7a5f0;
struct C_b7a5f0_1;
struct C_b7a5f0_2;
struct C_b7a5f0_3 {
};
struct C_b7a5f0 {
    void f_b7a5f0(unsigned p1);
    char _0[0x7b0];
    C_b7a5f0_2* m7b0;
    char _7b8[0x8];
    C_b7a5f0_3 m7c0;
};
struct C_b7a5f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b7a5f0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c675a;
void C_b7a5f0::f_b7a5f0(unsigned p1) {
    C_b7a5f0_1 fr0;
    if ((p1 & 255) != 12) {
        C_b7a5f0_2* x8_2 = m7b0;
        fr0.m0 = &data_16c675a;
        fr0.m8 = 23;
        x8_2->sub_00aa9e0(&fr0, &m7c0, 1.0f, 1.0f);
    }
}
}

namespace at_b7a720 {
struct C_b7a720;
struct C_b7a720_1;
struct C_b7a720_2;
struct C_b7a720 {
    void f_b7a720(unsigned p1);
    char _0[0x7c0];
    C_b7a720_1* m7c0;
    unsigned m7c8;
};
struct C_b7a720_1 {
    char _0[0x8];
    C_b7a720_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_b7a720_2 {
    void sub_10e98c0(unsigned);
};
void C_b7a720::f_b7a720(unsigned p1) {
    if ((p1 & 255) == 12) {
        return;
    }
    C_b7a720_1* x8_2 = m7c0;
    if (!x8_2 || m7c8 != x8_2->m130) {
        return;
    }
    C_b7a720_2* x0_1 = x8_2->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_2->m58);
        return;
    }
}
}

namespace at_b7a760 {
struct C_b7a760;
struct C_b7a760_1;
struct C_b7a760_2;
struct C_b7a760_3;
struct C_b7a760 {
    void f_b7a760();
    char _0[0x770];
    void* m770;
    void* m778;
    Wide m780;
    char _790[0xf4];
    unsigned m884;
    unsigned m888;
    char _88c[0xc];
    unsigned char m898;
    char _899[0x3];
    unsigned char m89c;
};
struct C_b7a760_1 {
    void sub_009b7b0(unsigned);
    unsigned sub_009ba40();
    void* m0;
    unsigned long m8;
};
struct C_b7a760_2 {
    void sub_009d3b0();
};
struct C_b7a760_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00a6790(unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e355f;
extern char data_1b50000;
extern C_b7a760_2 data_1ca1d70;
extern C_b7a760_3 data_1cab240;
void C_b7a760::f_b7a760() {
    C_b7a760_1 fr0;
    m884 = 0;
    m888 = 0;
    m778 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m770 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m780, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m898 = 0;
    m89c = 0;
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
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
    fr0.m0 = &data_16e355f;
    fr0.m8 = 20;
    if (fr0.sub_009ba40() >> 0 & 1) {
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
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
        fr0.m0 = &data_16e355f;
        fr0.m8 = 20;
        fr0.sub_009b7b0(1);
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c20_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c20_)> c20{c20_, true};
            data_1ca1d70.sub_009d3b0();
            c20.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        sub_00a6790(0);
    }
}
}

namespace at_b7a970 {
struct C_b7a970;
struct C_b7a970_1;
struct C_b7a970_2;
struct C_b7a970_3;
struct C_b7a970 {
    void sub_0b7ab30();
    void f_b7a970();
    char _0[0x80];
    C_b7a970_1* m80;
    char _88[0x220];
    C_b7a970_3* m2a8;
    char _2b0[0x4a8];
    int m758;
    char _75c[0x74];
    unsigned m7d0;
    char _7d4[0x4];
    unsigned m7d8;
    char _7dc[0xc8];
    unsigned m8a4;
};
struct C_b7a970_1 {
    void sub_0fb7920(void*);
};
struct C_b7a970_2 {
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(unsigned);
    void sub_0fb6b70();
    char _8[0x78];
    V4 m80;
};
struct C_b7a970_3 {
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
LOCAL void C_b7a970::f_b7a970() {
    m2a8->v21(0);
    sub_0b7ab30();
    C_b7a970_1* x0_3 = m80;
    m7d0 = 0;
    m7d8 = 0;
    m8a4 = 0;
    if (x0_3) {
        x0_3->sub_0fb7920(&nn::util::Vector3f::ConstantZero);
    }
    C_b7a970_2* x0_4 = *(C_b7a970_2**)((char*)((char*)this + 744) + ((long)m758 << 4));
    x0_4->m80 = vMake(0.0f, 0.0f, 0.30000001192092896f, 0.0f);
    x0_4->sub_0fb6b70();
    (*(C_b7a970_2**)((char*)((char*)this + 744) + ((long)m758 << 4)))->v35(1);
}
}

namespace at_b7aad0 {
struct C_b7aad0;
struct C_b7aad0_1;
struct C_b7aad0 {
    void f_b7aad0();
    char _0[0x2a8];
    C_b7aad0_1* m2a8;
};
struct C_b7aad0_1 {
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
void C_b7aad0::f_b7aad0() {
    m2a8->v21(1);
}
}

namespace at_b7c520 {
struct C_b7c520;
struct C_b7c520_1;
struct C_b7c520_2;
struct C_b7c520 {
    void sub_0b78800(unsigned);
    void f_b7c520();
    char _0[0x80];
    C_b7c520_1* m80;
    char _88[0x6d0];
    int m758;
    unsigned m75c;
    unsigned m760;
};
struct C_b7c520_1 {
    void sub_0fb7920(void*);
};
struct C_b7c520_2 {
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(unsigned);
    void sub_0fb6b70();
    char _8[0x78];
    Wide m80;
};
void C_b7c520::f_b7c520() {
    C_b7c520_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb7920(&nn::util::Vector3f::ConstantOne);
    }
    C_b7c520_2* x0_2 = *(C_b7c520_2**)((char*)((char*)this + 744) + ((long)m758 << 4));
    put16(x0_2->m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x0_2->sub_0fb6b70();
    C_b7c520_2* x0_3 = *(C_b7c520_2**)((char*)((char*)this + 744) + ((long)m758 << 4));
    x0_3->v35(0);
    sub_0b78800(m75c);
    m760 = 1;
}
}

namespace at_b7eb60 {
struct C_b7eb60 {
    void f_b7eb60();
    char _0[0x430];
    C_b7eb60* m430;
    Method m438;
    Method m448;
    Method m458;
    Method m468;
    Method m478;
    Method m488;
    Method m498;
    Method m4a8;
    Method m4b8;
    Method m4c8;
    Method m4d8;
    Method m4e8;
    Method m4f8;
    Method m508;
    Method m518;
    Method m528;
    Method m538;
    Method m548;
    Method m558;
    Method m568;
    Method m578;
    Method m588;
    Method m598;
    Method m5a8;
    Method m5b8;
    Method m5c8;
    Method m5d8;
    Method m5e8;
    Method m5f8;
    Method m608;
    Method m618;
    Method m628;
    Method m638;
    Method m648;
    Method m658;
    Method m668;
    Method m678;
    Method m688;
    Method m698;
    Method m6a8;
    Method m6b8;
    Method m6c8;
    Method m6d8;
    Method m6e8;
    Method m6f8;
    char _708[0x8];
    unsigned short m710;
    char _712[0x6];
    void* m718;
    void* m720;
    void* m728;
    void* m730;
    void* m738;
    void* m740;
    void* m748;
    void* m750;
    void* m758;
    void* m760;
    void* m768;
    void* m770;
    void* m778;
    void* m780;
    void* m788;
};
struct At { void sub_0b7efe0(); void sub_0b7eff0(); void sub_0b7f000(); void sub_0b7f010(); void sub_0b7f020(); void sub_0b7f030(); void sub_0b7f090(); void sub_0b7f0b0(); void sub_0b7f110(); void sub_0b7f120(); void sub_0b7f130(); void sub_0b7f140(); void sub_0b7f150(); void sub_0b7f160(); void sub_0b7f170(); void sub_0b7f180(); void sub_0b7f190(); void sub_0b7f1a0(); void sub_0b7f1b0(); void sub_0b7f1c0(); void sub_0b7f1d0(); void sub_0b7f1e0(); void sub_0b7f1f0(); void sub_0b7f200(); void sub_0b7f210(); void sub_0b7f220(); void sub_0b7f230(); void sub_0b7f240(); void sub_0b7f250(); void sub_0b7f260(); };
extern char data_16b6f34;
extern char data_16b6f3c;
extern char data_16bf7bf;
extern char data_16c0f14;
extern char data_16c4d06;
extern char data_16c69a2;
extern char data_16c69b2;
extern char data_16c81c3;
extern char data_16ca025;
extern char data_16cd0e5;
extern char data_16d4374;
extern char data_16d7904;
extern char data_16daee6;
extern char data_16e5246;
extern char data_16e6f2f;
void C_b7eb60::f_b7eb60() {
    m430 = this;
    m710 = 0;
    m438 = (Method)&At::sub_0b7efe0;
    m448 = (Method)&At::sub_0b7eff0;
    m458 = (Method)nullptr;
    m718 = &data_16d7904;
    m468 = (Method)&At::sub_0b7f000;
    m478 = (Method)&At::sub_0b7f010;
    m488 = (Method)nullptr;
    m720 = &data_16b6f34;
    m498 = (Method)&At::sub_0b7f020;
    m4a8 = (Method)&At::sub_0b7f030;
    m4b8 = (Method)nullptr;
    m728 = &data_16ca025;
    m4c8 = (Method)&At::sub_0b7f090;
    m4d8 = (Method)&At::sub_0b7f0b0;
    m4e8 = (Method)nullptr;
    m730 = &data_16b6f3c;
    m4f8 = (Method)&At::sub_0b7f110;
    m508 = (Method)&At::sub_0b7f120;
    m518 = (Method)nullptr;
    m738 = &data_16e6f2f;
    m528 = (Method)&At::sub_0b7f130;
    m538 = (Method)&At::sub_0b7f140;
    m548 = (Method)nullptr;
    m740 = &data_16c81c3;
    m558 = (Method)&At::sub_0b7f150;
    m568 = (Method)&At::sub_0b7f160;
    m578 = (Method)nullptr;
    m748 = &data_16e5246;
    m588 = (Method)&At::sub_0b7f170;
    m598 = (Method)&At::sub_0b7f180;
    m5a8 = (Method)nullptr;
    m750 = &data_16c0f14;
    m5b8 = (Method)&At::sub_0b7f190;
    m5c8 = (Method)&At::sub_0b7f1a0;
    m5d8 = (Method)nullptr;
    m758 = &data_16daee6;
    m5e8 = (Method)&At::sub_0b7f1b0;
    m5f8 = (Method)&At::sub_0b7f1c0;
    m608 = (Method)nullptr;
    m760 = &data_16d4374;
    m618 = (Method)&At::sub_0b7f1d0;
    m628 = (Method)&At::sub_0b7f1e0;
    m638 = (Method)nullptr;
    m768 = &data_16cd0e5;
    m648 = (Method)&At::sub_0b7f1f0;
    m658 = (Method)&At::sub_0b7f200;
    m668 = (Method)nullptr;
    m770 = &data_16c69a2;
    m678 = (Method)&At::sub_0b7f210;
    m688 = (Method)&At::sub_0b7f220;
    m698 = (Method)nullptr;
    m778 = &data_16c4d06;
    m6a8 = (Method)&At::sub_0b7f230;
    m6b8 = (Method)&At::sub_0b7f240;
    m6c8 = (Method)nullptr;
    m780 = &data_16c69b2;
    m6d8 = (Method)&At::sub_0b7f250;
    m6f8 = (Method)nullptr;
    m6e8 = (Method)&At::sub_0b7f260;
    *(unsigned char*)((char*)this + 1809) = 0;
    m788 = &data_16bf7bf;
}
}

namespace at_b7ee80 {
struct C_b7ee80;
struct C_b7ee80_1;
struct C_b7ee80_2;
struct C_b7ee80_3;
struct C_b7ee80_4;
struct C_b7ee80 {
    void f_b7ee80(C_b7ee80_4* x1);
    char _0[0x2a8];
    C_b7ee80_1* m2a8;
};
struct C_b7ee80_1 {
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
    virtual void v20(unsigned, unsigned);
    void sub_0fb6b70();
    void sub_0fb83f0(void*, unsigned, void*);
    char _8[0x38];
    unsigned m40;
    char _44[0x3c];
    Wide m80;
};
struct C_b7ee80_2 {
    void* m0;
    Owner* m8;
};
struct C_b7ee80_3 {
    unsigned char m0;
    char _1[0x7];
};
struct C_b7ee80_4 {
    void* m0;
    Owner* m8;
};
void C_b7ee80::f_b7ee80(C_b7ee80_4* x1) {
    C_b7ee80_1* x0_1;
    C_b7ee80_1* x0_2;
    C_b7ee80_1* x0_3;
    C_b7ee80_1* x0_4;
    Owner* x20_2;
    bool x8_1;
    C_b7ee80_2 fr10;
    C_b7ee80_3 fr8;
    x0_1 = m2a8;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m2a8;
    x0_2->v20(0, 1);
    x0_3 = m2a8;
    x20_2 = x1->m8;
    fr10.m0 = x1->m0;
    fr10.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    fr8.m0 = 3;
    {
    auto c3_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3->sub_0fb83f0(&fr10, 0, &fr8);
    c3.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_4 = m2a8;
    put16(x0_4->m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x0_4->sub_0fb6b70();
}
}

namespace at_b7f020 {
struct C_b7f020 {
    void sub_0b7f270(unsigned);
    void f_b7f020();
};
void C_b7f020::f_b7f020() {
    sub_0b7f270(2);
}
}

namespace at_b7f030 {
struct C_b7f030;
struct C_b7f030_1;
struct C_b7f030 {
    void sub_0b7f270(unsigned) noexcept;
    unsigned sub_0b7f340(unsigned) noexcept;
    void f_b7f030() noexcept;
    char _0[0x2b8];
    C_b7f030_1* m2b8;
};
struct C_b7f030_1 {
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
void C_b7f030::f_b7f030() noexcept {
    if (!(sub_0b7f340(2) >> 0 & 1) || !(m2b8->v23(0) >> 0 & 1)) {
        return;
    }
    sub_0b7f270(3);
}
}

namespace at_b7f090 {
struct C_b7f090 {
    void sub_0b7f270(unsigned);
    void f_b7f090(unsigned p1);
};
void C_b7f090::f_b7f090(unsigned p1) {
    if ((p1 & 255) == 2) {
        sub_0b7f270(4);
        return;
    }
    sub_0b7f270(5);
}
}

namespace at_b7f0b0 {
struct C_b7f0b0;
struct C_b7f0b0_1;
struct C_b7f0b0 {
    void sub_0b7f270(unsigned) noexcept;
    unsigned sub_0b7f340(unsigned) noexcept;
    void f_b7f0b0() noexcept;
    char _0[0x2b8];
    C_b7f0b0_1* m2b8;
};
struct C_b7f0b0_1 {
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
void C_b7f0b0::f_b7f0b0() noexcept {
    if (!(sub_0b7f340(4) >> 0 & 1) || !(m2b8->v23(0) >> 0 & 1)) {
        return;
    }
    sub_0b7f270(5);
}
}

namespace at_b7f110 {
struct C_b7f110 {
    void sub_0b7f270(unsigned);
    void f_b7f110();
};
void C_b7f110::f_b7f110() {
    sub_0b7f270(8);
}
}

namespace at_b7f150 {
struct C_b7f150 {
    void sub_0b7f270(unsigned);
    void f_b7f150();
};
void C_b7f150::f_b7f150() {
    sub_0b7f270(7);
}
}

namespace at_b7f170 {
struct C_b7f170 {
    void sub_0b7f270(unsigned);
    void f_b7f170();
};
void C_b7f170::f_b7f170() {
    sub_0b7f270(11);
}
}

namespace at_b7f190 {
struct C_b7f190 {
    void sub_0b7f270(unsigned);
    void f_b7f190();
};
void C_b7f190::f_b7f190() {
    sub_0b7f270(9);
}
}

namespace at_b7f1b0 {
struct C_b7f1b0 {
    void sub_0b7f270(unsigned);
    void f_b7f1b0();
};
void C_b7f1b0::f_b7f1b0() {
    sub_0b7f270(10);
}
}

namespace at_b7f1d0 {
struct C_b7f1d0 {
    void sub_0b7f270(unsigned);
    void f_b7f1d0();
};
void C_b7f1d0::f_b7f1d0() {
    sub_0b7f270(12);
}
}

namespace at_b7f1f0 {
struct C_b7f1f0 {
    void sub_0b7f270(unsigned);
    void f_b7f1f0();
};
void C_b7f1f0::f_b7f1f0() {
    sub_0b7f270(13);
}
}

namespace at_b7f210 {
struct C_b7f210 {
    void sub_0b7f270(unsigned);
    void f_b7f210();
};
void C_b7f210::f_b7f210() {
    sub_0b7f270(14);
}
}

namespace at_b7f230 {
struct C_b7f230 {
    void sub_0b7f270(unsigned);
    void f_b7f230();
};
void C_b7f230::f_b7f230() {
    sub_0b7f270(16);
}
}

namespace at_b7f250 {
struct C_b7f250 {
    void sub_0b7f270(unsigned);
    void f_b7f250();
};
void C_b7f250::f_b7f250() {
    sub_0b7f270(17);
}
}

namespace at_b7f340 {
struct C_b7f340_0;
struct C_b7f340_1;
struct C_b7f340_0 {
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
    virtual bool v19(void*);
};
struct C_b7f340_1 {
    char _0[0x2b8];
    C_b7f340_0* m2b8;
};
bool f_b7f340(C_b7f340_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 712);
    if (x1_1) {
        C_b7f340_0* x0_1 = x0->m2b8;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_b7fbb0 {
struct C_b7fbb0 {
    void sub_001bdb0(void*);
    void f_b7fbb0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    char _2c8[0x8];
    void* m2d0;
    unsigned m2d8;
    unsigned char m2dc;
    char _2dd[0x23];
    void* m300;
    char _308[0x8];
    void* m310;
    char _318[0x60];
    void* m378;
    unsigned char m380;
    char _381[0x7];
    void* m388;
    void* m390;
    char _398[0x8];
    float m3a0;
    unsigned short m3a4;
    unsigned short m3a6;
    unsigned long m3a8;
    unsigned long m3b0;
};
extern char data_1b53ce8;
extern char data_1c013c0;
extern char data_1c014f8;
void C_b7fbb0::f_b7fbb0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c013c0;
    m2d8 = 0;
    m2dc = 0;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 733) = 65535;
    m3a6 = 65535;
    m3a0 = -1.0f;
    m3a8 = 0xffff0000bf800000ul;
    m3b0 = 0xffff0000bf800000ul;
    unsigned x8_7 = ma4;
    m2d0 = &data_1c014f8;
    m300 = nullptr;
    m310 = nullptr;
    m380 = 0;
    m390 = nullptr;
    m388 = nullptr;
    m378 = &data_1b53ce8;
    m3a4 = 0;
    ma4 = x8_7 | 4097;
}
}

}
// family 0x0b70010 _ZN3per9at_b700108C_b700108f_b70010Ev
// family 0x0b70320 _ZN3per9at_b703208C_b703208f_b70320Ev
// family 0x0b70500 _ZN3per9at_b705008f_b70500EPNS0_10C_b70500_1E
// family 0x0b70b30 _ZN3per9at_b70b308f_b70b30EPNS0_10C_b70b30_2E
// family 0x0b72170 _ZN3per9at_b721708C_b721708f_b72170EPvPNS0_10C_b72170_2E
// family 0x0b724c0 _ZN3per9at_b724c08C_b724c08f_b724c0EPNS0_10C_b724c0_4Ej
// family 0x0b75000 _ZN3per9at_b750008C_b750008f_b75000Ev
// family 0x0b75050 _ZN3per9at_b750508C_b750508f_b75050Ev
// family 0x0b77f40 _ZN3per9at_b77f408C_b77f408f_b77f40Ev
// family 0x0b78360 _ZN3per9at_b783608f_b78360Em
// family 0x0b78800 _ZN3per9at_b788008C_b788008f_b78800Ej
// family 0x0b788d0 _ZN3per9at_b788d08f_b788d0EPNS0_10C_b788d0_1Em
// family 0x0b795d0 _ZN3per9at_b795d08C_b795d08f_b795d0Eh
// family 0x0b79a90 _ZN3per9at_b79a908C_b79a908f_b79a90Ev
// family 0x0b79b00 _ZN3per9at_b79b008C_b79b008f_b79b00Ev
// family 0x0b79b90 _ZN3per9at_b79b908C_b79b908f_b79b90Ev
// family 0x0b79bf0 _ZN3per9at_b79bf08C_b79bf08f_b79bf0Ev
// family 0x0b79c10 _ZN3per9at_b79c108C_b79c108f_b79c10Ej
// family 0x0b79d20 _ZN3per9at_b79d208C_b79d208f_b79d20Ej
// family 0x0b79d60 _ZN3per9at_b79d608C_b79d608f_b79d60Ej
// family 0x0b79e70 _ZN3per9at_b79e708C_b79e708f_b79e70Ej
// family 0x0b79ed0 _ZN3per9at_b79ed08f_b79ed0Ev
// family 0x0b7a480 _ZN3per9at_b7a4808C_b7a4808f_b7a480Ej
// family 0x0b7a5b0 _ZN3per9at_b7a5b08C_b7a5b08f_b7a5b0Ej
// family 0x0b7a5f0 _ZN3per9at_b7a5f08C_b7a5f08f_b7a5f0Ej
// family 0x0b7a720 _ZN3per9at_b7a7208C_b7a7208f_b7a720Ej
// family 0x0b7a760 _ZN3per9at_b7a7608C_b7a7608f_b7a760Ev
// family 0x0b7a970 _ZN3per9at_b7a9708C_b7a9708f_b7a970Ev
// family 0x0b7aad0 _ZN3per9at_b7aad08C_b7aad08f_b7aad0Ev
// family 0x0b7c520 _ZN3per9at_b7c5208C_b7c5208f_b7c520Ev
// family 0x0b7eb60 _ZN3per9at_b7eb608C_b7eb608f_b7eb60Ev
// family 0x0b7ee80 _ZN3per9at_b7ee808C_b7ee808f_b7ee80EPNS0_10C_b7ee80_4E
// family 0x0b7f020 _ZN3per9at_b7f0208C_b7f0208f_b7f020Ev
// family 0x0b7f030 _ZN3per9at_b7f0308C_b7f0308f_b7f030Ev
// family 0x0b7f090 _ZN3per9at_b7f0908C_b7f0908f_b7f090Ej
// family 0x0b7f0b0 _ZN3per9at_b7f0b08C_b7f0b08f_b7f0b0Ev
// family 0x0b7f110 _ZN3per9at_b7f1108C_b7f1108f_b7f110Ev
// family 0x0b7f150 _ZN3per9at_b7f1508C_b7f1508f_b7f150Ev
// family 0x0b7f170 _ZN3per9at_b7f1708C_b7f1708f_b7f170Ev
// family 0x0b7f190 _ZN3per9at_b7f1908C_b7f1908f_b7f190Ev
// family 0x0b7f1b0 _ZN3per9at_b7f1b08C_b7f1b08f_b7f1b0Ev
// family 0x0b7f1d0 _ZN3per9at_b7f1d08C_b7f1d08f_b7f1d0Ev
// family 0x0b7f1f0 _ZN3per9at_b7f1f08C_b7f1f08f_b7f1f0Ev
// family 0x0b7f210 _ZN3per9at_b7f2108C_b7f2108f_b7f210Ev
// family 0x0b7f230 _ZN3per9at_b7f2308C_b7f2308f_b7f230Ev
// family 0x0b7f250 _ZN3per9at_b7f2508C_b7f2508f_b7f250Ev
// family 0x0b7f340 _ZN3per9at_b7f3408f_b7f340EPNS0_10C_b7f340_1Eh
// family 0x0b7fbb0 _ZN3per9at_b7fbb08C_b7fbb08f_b7fbb0EPv
