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

namespace per {
namespace at_100080 {
struct C_100080;
struct C_100080_1;
struct C_100080 {
    C_100080_1 f_100080();
    char _0[0x10];
    void* m10;
    void* m18;
};
struct C_100080_1 {
    C_100080_1() {}
    C_100080_1(const C_100080_1&);
    void* m0;
    void* m8;
    unsigned char m10;
};
C_100080_1 C_100080::f_100080() {
    C_100080_1 result;
    result.m8 = m18;
    result.m0 = m10;
    result.m10 = 1;
    return result;
}
}

namespace at_1002f0 {
struct C_1002f0_0;
struct C_1002f0_1;
struct C_1002f0_2;
struct C_1002f0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_1002f0_1 {
    float m0;
};
struct C_1002f0_2 {
    void* m0;
};
C_1002f0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
void lib_placedv_6(void*, void*, void*, void*, void*) __asm__("placedv:6");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_1002f0(void* x0, void* x1, void* x2, unsigned p3, float s0) {
    unsigned char frc_; C_1002f0_0& frc = *(C_1002f0_0*)&frc_;
    C_1002f0_1 fr8;
    frc.m0 = p3;
    fr8.m0 = s0;
    if (x1) {
        put<6, unsigned long, unsigned long, unsigned long>(x0, x1, (unsigned long)x2, (unsigned long)&frc, (unsigned long)&fr8);
        return;
    }
    C_1002f0_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_100360 {
struct C_100360;
struct C_100360_3;
struct C_100360_1;
struct C_100360_2;
struct C_100360 {
    void sub_0100460(void*, void*);
    void f_100360(void* x1);
    char _0[0x48];
    C_100360_2* m48;
    Owner* m50;
};
struct C_100360_3 {
};
struct C_100360_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_100360_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_100360_2 {
    char _0[0x80];
    C_100360_1* m80;
};
extern char data_1cc6e10;
void C_100360::f_100360(void* x1) {
    Owner* x0_2;
    C_100360_1* x22_1;
    void* x8_3;
    x0_2 = m50->lock();
    x22_1 = m48->m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
        }
        x8_3 = &x22_1->mb0;
    } else {
        x8_3 = &data_1cc6e10;
    }
    auto cw_ = [&]() INLINE {
        if (x0_2) {
            x0_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0100460(x1, ((char*)x8_3 + 16));
    cw.on = false;
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_100460 {
struct C_100460;
struct C_100460_1;
struct C_100460_2;
struct C_100460_3;
struct C_100460 {
    void f_100460(void* x1, void* x2);
    char _0[0x48];
    C_100460_3* m48;
    Owner* m50;
    char _58[0x1d8];
    C_100460_1* m230;
};
struct C_100460_1 {
    void sub_01005d0(void*, void*);
};
struct C_100460_2 {
    void sub_0fb6e00(void*);
    void sub_0fb73c0(void*);
};
struct C_100460_3 {
    char _0[0x80];
    C_100460_2* m80;
};
void C_100460::f_100460(void* x1, void* x2) {
    C_100460_1* x0_1;
    C_100460_2* x0_4;
    C_100460_2* x0_7;
    Owner* x20_1;
    Owner* x20_1a;
    x0_1 = m230;
    if (x0_1) {
        x0_1->sub_01005d0(x1, x2);
        return;
    }
    x20_1 = m50->lock();
    x0_4 = m48->m80;
    if (x0_4) {
        {
        auto c10_ = [&]() INLINE {
            if (x20_1) {
                x20_1->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x0_4->sub_0fb6e00(x1);
        c10.on = false;
        }
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_1a = m50->lock();
    x0_7 = m48->m80;
    if (x0_7) {
        {
        auto c11_ = [&]() INLINE {
            if (x20_1a) {
                x20_1a->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_7->sub_0fb73c0(x2);
        c11.on = false;
        }
    }
    if (x20_1a) {
        x20_1a->__release_shared();
    }
}
}

namespace at_1005d0 {
struct C_1005d0_0;
struct C_1005d0_1;
struct C_1005d0_2;
struct C_1005d0_0 {
    void* m0;
};
struct C_1005d0_1 {
    C_1005d0_2* m0;
};
struct C_1005d0_2 {
    char _0[0x30];
    void* m30;
};
C_1005d0_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_1005d0(C_1005d0_1* x0, void* x1, void* x2) {
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)x1, (unsigned long)x2);
        return;
    }
    C_1005d0_0* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_100950 {
struct C_100950_0;
struct C_100950_1;
struct C_100950_2;
struct C_100950_3;
struct C_100950_0 {
    void* m0;
};
struct C_100950_1 {
    unsigned char m0;
    char _1[0x3];
};
struct C_100950_2 {
    float m0;
};
struct C_100950_3 {
    void* m0;
};
C_100950_3* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
void lib_placedv_6(void*, void*, void*, void*, void*, void*) __asm__("placedv:6");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_100950(void* x0, void* x1, void* x2, void* x3, unsigned p4, float s0) {
    C_100950_0 fr8;
    unsigned char fr4_; C_100950_1& fr4 = *(C_100950_1*)&fr4_;
    C_100950_2 fr0;
    fr8.m0 = x3;
    fr4.m0 = p4;
    fr0.m0 = s0;
    if (x1) {
        put<6, unsigned long, unsigned long, unsigned long, unsigned long>(x0, x1, (unsigned long)x2, (unsigned long)&fr8, (unsigned long)&fr4, (unsigned long)&fr0);
        return;
    }
    C_100950_3* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_102350 {
struct C_102350;
struct C_102350_1;
struct C_102350 {
    void f_102350();
    C_102350_1* m0;
    void* m8;
};
struct C_102350_1 {
    void sub_0d55c00();
};
void C_102350::f_102350() {
    C_102350_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m0->sub_0d55c00();
}
}

namespace at_102ae0 {
struct C_102ae0;
struct C_102ae0_1;
struct C_102ae0 {
    void sub_07f3c90(float);
    void f_102ae0(void* x1, unsigned p2, V4 q0);
};
struct C_102ae0_1 {
    void sub_00fa190(void*, unsigned, float, V4);
    char _0[0x8];
    Owner* m8;
};
void C_102ae0::f_102ae0(void* x1, unsigned p2, V4 q0) {
    C_102ae0_1 fr0;
    if ((unsigned long)p2 >> 0 & 1) {
        fr0.sub_00fa190(x1, 2, 0.09799999743700027f, q0);
        Owner* x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    sub_07f3c90(0.4000000059604645f);
}
}

namespace at_102b70 {
struct C_102b70;
struct C_102b70_1;
struct C_102b70_2;
struct C_102b70_3;
struct C_102b70_4;
struct C_102b70_5;
struct C_102b70_6;
struct C_102b70 {
    void sub_00f2d50(void*, void*);
    void f_102b70(C_102b70_4* x1, C_102b70_5* x2);
    void* m0;
    void* m8;
};
struct C_102b70_1 {
    void* m0;
    void* m8;
};
struct C_102b70_2 {
    void* m0;
    void* m8;
};
struct C_102b70_3 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x28];
    unsigned m40;
};
struct C_102b70_4 {
    C_102b70_6* m0;
};
struct C_102b70_5 {
    char _0[0x10];
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    void* m38;
};
struct C_102b70_6 {
    C_102b70_3* sub_1091c30(void*, void*);
};
void C_102b70::f_102b70(C_102b70_4* x1, C_102b70_5* x2) {
    C_102b70_1 fr10;
    C_102b70_2 fr0;
    fr10.m0 = x2->m10;
    fr10.m8 = x2->m18;
    fr0.m0 = x2->m30;
    fr0.m8 = x2->m38;
    C_102b70_3* x0_2 = x1->m0->sub_1091c30(&fr10, &fr0);
    if (!x0_2 || x0_2->m40 >> 31 & 1) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        sub_00f2d50(x0_2->m8, x0_2->m10);
    }
}
}

namespace at_102bf0 {
struct C_102bf0;
struct C_102bf0_1;
struct C_102bf0_2;
struct C_102bf0_3;
struct C_102bf0_4;
struct C_102bf0_5;
struct C_102bf0 {
    void sub_00f2d50(void*, void*);
    void f_102bf0(C_102bf0_4* x1, C_102bf0_5* x2);
    void* m0;
    void* m8;
};
struct C_102bf0_1 {
    void* m0;
    void* m8;
};
struct C_102bf0_2 {
    void* m0;
    void* m8;
};
struct C_102bf0_3 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x28];
    unsigned m40;
};
struct C_102bf0_4 {
    C_102bf0_3* sub_10a65d0(void*, void*);
};
struct C_102bf0_5 {
    char _0[0x10];
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    void* m38;
};
void C_102bf0::f_102bf0(C_102bf0_4* x1, C_102bf0_5* x2) {
    C_102bf0_1 fr10;
    C_102bf0_2 fr0;
    fr10.m0 = x2->m10;
    fr10.m8 = x2->m18;
    fr0.m0 = x2->m30;
    fr0.m8 = x2->m38;
    C_102bf0_3* x0_2 = x1->sub_10a65d0(&fr10, &fr0);
    if (!x0_2 || x0_2->m40 >> 31 & 1) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        sub_00f2d50(x0_2->m8, x0_2->m10);
    }
}
}

namespace at_106ec0 {
struct C_106ec0;
struct C_106ec0_4;
struct C_106ec0_1;
struct C_106ec0_2;
struct C_106ec0_5;
struct C_106ec0_3;
struct C_106ec0 {
    void f_106ec0(C_106ec0_3* x1);
    char _0[0x20];
    C_106ec0_1* m20;
};
struct C_106ec0_4 {
};
struct C_106ec0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_106ec0_4 m20;
    char _21[0x1f];
    C_106ec0_2* m40;
};
struct C_106ec0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_106ec0_5 {
};
struct C_106ec0_3 {
    void* m0;
    char _8[0x8];
    C_106ec0_5 m10;
    char _11[0x1f];
    C_106ec0_2* m30;
};
extern char data_1b5ddb0;
void C_106ec0::f_106ec0(C_106ec0_3* x1) {
    m20 = nullptr;
    C_106ec0_1* x0_2 = (C_106ec0_1*)::operator new(80);
    x0_2->m0 = &data_1b5ddb0;
    x0_2->m10 = x1->m0;
    C_106ec0_2* x0_3 = x1->m30;
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = (C_106ec0_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        } else {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_109310 {
struct C_109310;
struct C_109310_1;
struct C_109310 {
    C_109310_1 f_109310(void* x1);
    char _0[0x8];
    void* m8;
};
struct C_109310_1 {
    void sub_01041e0(void*, void*);
    C_109310_1() {}
    C_109310_1(const C_109310_1&);
};
C_109310_1 C_109310::f_109310(void* x1) {
    C_109310_1 result;
    result.sub_01041e0(m8, x1);
    return result;
}
}

namespace at_109a00 {
struct C_109a00_0 {
    void sub_0109a10(void*, void*);
    C_109a00_0() {}
    C_109a00_0(const C_109a00_0&);
};
C_109a00_0 f_109a00(void* x0, void* x1) {
    C_109a00_0 result;
    result.sub_0109a10(((char*)x0 + 8), x1);
    return result;
}
}

namespace at_109a10 {
struct C_109a10;
struct C_109a10_1;
struct C_109a10_2;
struct C_109a10_3;
struct C_109a10_4;
struct C_109a10 {
    void sub_0102ae0(void*, unsigned, float);
    void f_109a10(C_109a10_3* x1, C_109a10_4* x2);
};
struct C_109a10_1 {
    unsigned sub_109f7b0(void*);
    float sub_109fba0(void*);
    void* m0;
};
struct C_109a10_2 {
    void* m0;
    unsigned long m8;
};
struct C_109a10_3 {
    void* m0;
};
struct C_109a10_4 {
    void* m0;
};
extern char data_16e2c55;
extern char data_16e4ad2;
void C_109a10::f_109a10(C_109a10_3* x1, C_109a10_4* x2) {
    float s0_1;
    unsigned x0_2;
    C_109a10_1 fr18;
    C_109a10_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16e2c55;
    fr8.m8 = 12;
    cw.on = true;
    x0_2 = fr18.sub_109f7b0(&fr8);
    cw.on = false;
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16e4ad2;
    fr8.m8 = 14;
    {
    auto c7_ = [&]() INLINE {
    };
    Guard<decltype(c7_)> c7{c7_, true};
    s0_1 = fr18.sub_109fba0(&fr8);
    c7.on = false;
    }
    sub_0102ae0(x1->m0, x0_2 & 1, s0_1);
}
}

namespace at_10a9e0 {
struct C_10a9e0;
struct C_10a9e0_1;
struct C_10a9e0_2;
struct C_10a9e0_3;
struct C_10a9e0_4;
struct C_10a9e0 {
    void f_10a9e0(C_10a9e0_3* x1);
    C_10a9e0_4* m0;
};
struct C_10a9e0_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_10a9e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_10a9e0_3 {
    void* m0;
};
struct C_10a9e0_4 {
    void sub_01009d0(unsigned);
};
extern char data_16e1a62;
void C_10a9e0::f_10a9e0(C_10a9e0_3* x1) {
    unsigned x0_2;
    C_10a9e0_1 frh;
    C_10a9e0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16e1a62;
    fr0.m8 = 6;
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    m0->sub_01009d0(x0_2 & 1);
}
}

namespace at_10b4f0 {
struct C_10b4f0;
struct C_10b4f0_1;
struct C_10b4f0_2;
struct C_10b4f0_3;
struct C_10b4f0_4;
struct C_10b4f0_5;
struct C_10b4f0_6;
struct C_10b4f0 {
    void f_10b4f0(C_10b4f0_4* x1, C_10b4f0_5* x2);
    void* m0;
    void* m8;
};
struct C_10b4f0_1 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_10b4f0_2 {
    void* m0;
};
struct C_10b4f0_3 {
    void* m0;
    unsigned long m8;
};
struct C_10b4f0_4 {
    C_10b4f0_6* m0;
};
struct C_10b4f0_5 {
    void* m0;
};
struct C_10b4f0_6 {
    void sub_00f9810(void*);
};
extern char data_16e0fe4;
void C_10b4f0::f_10b4f0(C_10b4f0_4* x1, C_10b4f0_5* x2) {
    C_10b4f0_1 fr20;
    C_10b4f0_2 fr18;
    C_10b4f0_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16e0fe4;
    fr8.m8 = 10;
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    x1->m0->sub_00f9810(&fr20);
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_10b7b0 {
struct C_10b7b0;
struct C_10b7b0_1;
struct C_10b7b0_2;
struct C_10b7b0_3;
struct C_10b7b0_4;
struct C_10b7b0_5;
struct C_10b7b0_6;
struct C_10b7b0 {
    void f_10b7b0(C_10b7b0_4* x1, C_10b7b0_5* x2);
    void* m0;
    void* m8;
};
struct C_10b7b0_1 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_10b7b0_2 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_10b7b0_3 {
    unsigned sub_109f860(void*);
    void* m0;
    unsigned long m8;
};
struct C_10b7b0_4 {
    C_10b7b0_6* m0;
};
struct C_10b7b0_5 {
    void* m0;
};
struct C_10b7b0_6 {
    void sub_00f9530(unsigned, void*, unsigned);
};
extern char data_16b8520;
extern char data_16cb8fe;
extern char data_16e650d;
void C_10b7b0::f_10b7b0(C_10b7b0_4* x1, C_10b7b0_5* x2) {
    unsigned x0_2;
    unsigned x0_5;
    C_10b7b0_1 fr20;
    C_10b7b0_2 fr18;
    C_10b7b0_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr8.m0 = x2->m0;
    fr20.m0 = &data_16e650d;
    fr20.m8 = 13;
    cw.on = true;
    x0_2 = fr8.sub_109f860(&fr20);
    cw.on = false;
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16b8520;
    fr8.m8 = 5;
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr20.sub_109fc50(&fr18, &fr8);
    c11.on = false;
    }
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16cb8fe;
    fr8.m8 = 5;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_5 = fr18.sub_109f860(&fr8);
    c12.on = false;
    }
    x1->m0->sub_00f9530(x0_2, &fr20, x0_5);
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_10bad0 {
struct C_10bad0;
struct C_10bad0_1;
struct C_10bad0_2;
struct C_10bad0_3;
struct C_10bad0_4;
struct C_10bad0_5;
struct C_10bad0_6;
struct C_10bad0 {
    void f_10bad0(C_10bad0_4* x1, C_10bad0_5* x2);
    void* m0;
    void* m8;
};
struct C_10bad0_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_10bad0_2 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_10bad0_3 {
    void* m0;
    unsigned long m8;
};
struct C_10bad0_4 {
    C_10bad0_6* m0;
};
struct C_10bad0_5 {
    void* m0;
};
struct C_10bad0_6 {
    void sub_00f8e30(void*, unsigned);
};
extern char data_16c8283;
extern char data_16cb8fe;
void C_10bad0::f_10bad0(C_10bad0_4* x1, C_10bad0_5* x2) {
    unsigned x0_3;
    C_10bad0_1 frh;
    C_10bad0_2 fr10;
    C_10bad0_3 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x2->m0;
    fr0.m0 = &data_16c8283;
    fr0.m8 = 7;
    cw.on = true;
    fr10.sub_109fc50(&frh, &fr0);
    cw.on = false;
    frh.m0 = x2->m0;
    fr0.m0 = &data_16cb8fe;
    fr0.m8 = 5;
    {
    auto c7_ = [&]() INLINE {
    };
    Guard<decltype(c7_)> c7{c7_, true};
    x0_3 = frh.sub_109f860(&fr0);
    c7.on = false;
    }
    x1->m0->sub_00f8e30(&fr10, x0_3);
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_10bdc0 {
struct C_10bdc0;
struct C_10bdc0_1;
struct C_10bdc0_2;
struct C_10bdc0_3;
struct C_10bdc0_4;
struct C_10bdc0_5;
struct C_10bdc0_6;
struct C_10bdc0 {
    void f_10bdc0(C_10bdc0_5* x1, C_10bdc0_6* x2);
    void* m0;
    void* m8;
};
struct C_10bdc0_1 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_10bdc0_2 {
    bool sub_109f7b0(void*);
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_10bdc0_3 {
    void* m0;
    unsigned long m8;
};
struct C_10bdc0_4 {
    void sub_00f8430(void*, void*, unsigned, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_10bdc0_5 {
    void* m0;
};
struct C_10bdc0_6 {
    void* m0;
};
extern char data_16c5e81;
extern char data_16c8283;
extern char data_16cb8fe;
void C_10bdc0::f_10bdc0(C_10bdc0_5* x1, C_10bdc0_6* x2) {
    bool x0_3;
    unsigned x0_5;
    Owner* x20_2;
    C_10bdc0_1 fr30;
    C_10bdc0_2 fr28;
    C_10bdc0_3 fr18;
    C_10bdc0_4 fr8;
    fr28.m0 = x2->m0;
    fr18.m0 = &data_16c8283;
    fr18.m8 = 7;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr30.sub_109fc50(&fr28, &fr18);
    cw.on = false;
    fr28.m0 = x2->m0;
    fr18.m0 = &data_16c5e81;
    fr18.m8 = 7;
    {
    auto c13_ = [&]() INLINE {
    };
    Guard<decltype(c13_)> c13{c13_, true};
    x0_3 = fr28.sub_109f7b0(&fr18);
    c13.on = false;
    }
    fr28.m0 = x2->m0;
    fr18.m0 = &data_16cb8fe;
    fr18.m8 = 5;
    {
    auto c14_ = [&]() INLINE {
    };
    Guard<decltype(c14_)> c14{c14_, true};
    x0_5 = fr28.sub_109f860(&fr18);
    c14.on = false;
    }
    fr8.sub_00f8430(x1->m0, &fr30, x0_3, x0_5);
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_10f270 {
struct C_10f270;
struct C_10f270_1;
struct C_10f270_2;
struct C_10f270_3;
struct C_10f270_4;
struct C_10f270 {
    void sub_0100610(void*, unsigned long, unsigned, V4);
    void f_10f270(C_10f270_3* x1, C_10f270_4* x2);
};
struct C_10f270_1 {
    unsigned sub_109f860(void*);
    V4 sub_109fba0(void*);
    void* m0;
};
struct C_10f270_2 {
    void* m0;
    unsigned long m8;
};
struct C_10f270_3 {
    void* m0;
};
struct C_10f270_4 {
    void* m0;
};
extern char data_16c8348;
extern char data_16cb862;
extern char data_16e2c62;
void C_10f270::f_10f270(C_10f270_3* x1, C_10f270_4* x2) {
    V4 q0_1;
    unsigned x0_2;
    unsigned x0_4;
    C_10f270_1 frh;
    C_10f270_2 fr0;
    frh.m0 = x2->m0;
    fr0.m0 = &data_16e2c62;
    fr0.m8 = 9;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = frh.sub_109f860(&fr0);
    cw.on = false;
    frh.m0 = x2->m0;
    fr0.m0 = &data_16cb862;
    fr0.m8 = 5;
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_4 = frh.sub_109f860(&fr0);
    c11.on = false;
    }
    frh.m0 = x2->m0;
    fr0.m0 = &data_16c8348;
    fr0.m8 = 7;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    q0_1 = frh.sub_109fba0(&fr0);
    c12.on = false;
    }
    sub_0100610(x1->m0, (long)(int)x0_2, x0_4, q0_1);
}
}

}
// family 0x0100080 _ZN3per9at_1000808C_1000808f_100080Ev
// family 0x01002f0 _ZN3per9at_1002f08f_1002f0EPvS1_S1_jf
// family 0x0100360 _ZN3per9at_1003608C_1003608f_100360EPv
// family 0x0100460 _ZN3per9at_1004608C_1004608f_100460EPvS2_
// family 0x01005d0 _ZN3per9at_1005d08f_1005d0EPNS0_10C_1005d0_1EPvS3_
// family 0x0100950 _ZN3per9at_1009508f_100950EPvS1_S1_S1_jf
// family 0x0102350 _ZN3per9at_1023508C_1023508f_102350Ev
// family 0x0102ae0 _ZN3per9at_102ae08C_102ae08f_102ae0EPvjDv4_f
// family 0x0102b70 _ZN3per9at_102b708C_102b708f_102b70EPNS0_10C_102b70_4EPNS0_10C_102b70_5E
// family 0x0102bf0 _ZN3per9at_102bf08C_102bf08f_102bf0EPNS0_10C_102bf0_4EPNS0_10C_102bf0_5E
// family 0x0106ec0 _ZN3per9at_106ec08C_106ec08f_106ec0EPNS0_10C_106ec0_3E
// family 0x0109310 _ZN3per9at_1093108C_1093108f_109310EPv
// family 0x0109a00 _ZN3per9at_109a008f_109a00EPvS1_
// family 0x0109a10 _ZN3per9at_109a108C_109a108f_109a10EPNS0_10C_109a10_3EPNS0_10C_109a10_4E
// family 0x010a9e0 _ZN3per9at_10a9e08C_10a9e08f_10a9e0EPNS0_10C_10a9e0_3E
// family 0x010b4f0 _ZN3per9at_10b4f08C_10b4f08f_10b4f0EPNS0_10C_10b4f0_4EPNS0_10C_10b4f0_5E
// family 0x010b7b0 _ZN3per9at_10b7b08C_10b7b08f_10b7b0EPNS0_10C_10b7b0_4EPNS0_10C_10b7b0_5E
// family 0x010bad0 _ZN3per9at_10bad08C_10bad08f_10bad0EPNS0_10C_10bad0_4EPNS0_10C_10bad0_5E
// family 0x010bdc0 _ZN3per9at_10bdc08C_10bdc08f_10bdc0EPNS0_10C_10bdc0_5EPNS0_10C_10bdc0_6E
// family 0x010f270 _ZN3per9at_10f2708C_10f2708f_10f270EPNS0_10C_10f270_3EPNS0_10C_10f270_4E
