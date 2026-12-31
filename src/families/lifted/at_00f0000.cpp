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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_f05d0 {
struct C_f05d0_0;
struct C_f05d0_1;
struct C_f05d0_2;
struct C_f05d0_3;
struct C_f05d0_4;
struct C_f05d0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f05d0_1 {
    char _0[0x40];
    unsigned m40;
};
struct C_f05d0_2 {
    C_f05d0_1* m0;
};
struct C_f05d0_3 {
    void* m0;
    C_f05d0_1* m8;
    Owner* m10;
    char _18[0x8];
    C_f05d0_0* m20;
    char _28[0x10];
};
struct C_f05d0_4 {
    C_f05d0_1* m0;
    Owner* m8;
};
void sub_00321e0(void*, void*, void*, unsigned);
void sub_00f06e0(void*) noexcept;
extern char data_1b5c130;
void f_f05d0(void* x0, C_f05d0_4* x1) {
    C_f05d0_0* x0_1p;
    Owner* x19_1;
    C_f05d0_1* x8_1;
    C_f05d0_1* x8_2;
    Owner* x9_4;
    C_f05d0_2 fr38;
    C_f05d0_3 fr0;
    x8_1 = x1->m0;
    x8_1->m40 = x8_1->m40 | 256;
    x8_2 = x1->m0;
    x19_1 = x1->m8;
    fr38.m0 = x8_2;
    if (x19_1) {
        x19_1->__add_shared();
        x9_4 = x19_1;
    } else {
        x9_4 = nullptr;
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b5c130;
    fr0.m8 = x8_2;
    fr0.m10 = x9_4;
    if (x9_4) {
        x9_4->__add_shared();
    }
    fr0.m20 = (C_f05d0_0*)&fr0;
    {
    auto c42_ = [&]() INLINE {
        C_f05d0_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
        sub_00f06e0(x19_1);
    };
    Guard<decltype(c42_)> c42{c42_, true};
    sub_00321e0(x0, &fr38, &fr0, 0);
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
    sub_00f06e0(x19_1);
}
}

namespace at_f0880 {
struct C_f0880;
struct C_f0880_1;
struct C_f0880_2;
struct C_f0880 {
    C_f0880_1 f_f0880();
    char _0[0x8];
    C_f0880_2* m8;
};
struct C_f0880_1 {
    C_f0880_1() {}
    C_f0880_1(const C_f0880_1&);
    void* m0;
};
struct C_f0880_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x38];
    short m7c;
    short m7e;
};
C_f0880_1 C_f0880::f_f0880() {
    C_f0880_1 result;
    C_f0880_2* x9_1 = m8;
    if ((x9_1->m40 & 1073742103) == 279) {
        unsigned x10_3 = (unsigned)x9_1->m7c;
        if ((int)x10_3 >= (int)x9_1->m7e) {
            result.m0 = nullptr;
            return result;
        }
        x9_1->m7c = x10_3 + 1;
        result.m0 = nullptr;
        return result;
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_f0f80 {
struct C_f0f80;
struct C_f0f80_1;
struct C_f0f80_2;
struct C_f0f80 {
    void sub_00f1020(void*, void*);
    void f_f0f80(void* x1);
};
struct C_f0f80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f0f80_2 {
    void* m0;
    char _8[0x18];
    C_f0f80_1* m20;
    char _28[0x8];
};
extern char data_1b5c178;
void C_f0f80::f_f0f80(void* x1) {
    C_f0f80_1* x0_1p;
    C_f0f80_2 fr0;
    fr0.m0 = &data_1b5c178;
    fr0.m20 = (C_f0f80_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_f0f80_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_00f1020(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_f13f0 {
struct C_f13f0_2;
struct C_f13f0_0;
struct C_f13f0_3;
struct C_f13f0_1;
struct C_f13f0_2 {
    void sub_00f1280(void*);
};
struct C_f13f0_0 {
    void* m0;
    char _8[0x8];
    C_f13f0_2 m10;
};
struct C_f13f0_3 {
};
struct C_f13f0_1 {
    char _0[0x10];
    C_f13f0_3 m10;
};
extern char data_1b5c1c0;
void* f_f13f0(C_f13f0_1* x0) {
    C_f13f0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f13f0_0*)::operator new(64);
    x0_2->m0 = &data_1b5c1c0;
    cw.on = true;
    x0_2->m10.sub_00f1280(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_f1450 {
struct C_f1450_2;
struct C_f1450_0;
struct C_f1450_3;
struct C_f1450_1;
struct C_f1450_2 {
};
struct C_f1450_0 {
    char _0[0x10];
    C_f1450_2 m10;
};
struct C_f1450_3 {
    void sub_00f1280(void*);
};
struct C_f1450_1 {
    void* m0;
    char _8[0x8];
    C_f1450_3 m10;
};
extern char data_1b5c1c0;
void f_f1450(C_f1450_0* x0, C_f1450_1* x1) {
    x1->m0 = &data_1b5c1c0;
    x1->m10.sub_00f1280(&x0->m10);
}
}

namespace at_f1500 {
struct C_f1500;
struct C_f1500_1;
struct C_f1500_2;
struct C_f1500_3;
struct C_f1500_4;
struct C_f1500_5;
struct C_f1500_6;
struct C_f1500 {
    unsigned f_f1500(C_f1500_3* x1);
    char _0[0x20];
    C_f1500_6* m20;
};
struct C_f1500_1 {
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
    virtual unsigned v13(void*);
};
struct C_f1500_2 {
    C_f1500_1* m0;
    Owner* m8;
};
struct C_f1500_3 {
    C_f1500_1* m0;
    Owner* m8;
};
struct C_f1500_4 {
    unsigned char m0;
};
struct C_f1500_5 {
    void* m0;
};
struct C_f1500_6 {
    unsigned sub_00f1660(void*);
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b511e0;
extern C_f1500_4 data_1cab310;
extern __attribute__((aligned(8))) C_f1500_5 data_1cab318;
unsigned C_f1500::f_f1500(C_f1500_3* x1) {
    unsigned x0_5;
    unsigned x19_1;
    Owner* x20_2;
    C_f1500_1* x21_1;
    Owner* x8_6;
    C_f1500_2 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab310.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab310) != 0) {
        goto n7;
    }
Lf1530:;
    if (!x21_1) {
        goto Lf1550;
    }
Lf1534:;
    if (x21_1->v13(&data_1cab318) >> 0 & 1) {
        goto Lf1570;
    }
Lf1550:;
    x19_1 = 0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Lf1558:;
    return (unsigned long)(x19_1 & 1);
Lf1570:;
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (!x8_6) {
        goto Lf1590;
    }
n4:;
    x8_6->__add_shared();
Lf1590:;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_5 = m20->sub_00f1660(&fr0);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    x19_1 = x0_5;
    if (!x20_2) {
        goto Lf1558;
    }
n6:;
    x20_2->__release_shared();
    goto Lf1558;
n7:;
    data_1cab318.m0 = &data_1b511e0;
    __cxa_guard_release(&data_1cab310);
    if (x21_1) {
        goto Lf1534;
    }
    goto Lf1550;
}
}

namespace at_f3c40 {
struct C_f3c40_0;
struct C_f3c40_1;
struct C_f3c40_0 {
    float m0;
};
struct C_f3c40_1 {
    void* m0;
};
C_f3c40_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
void lib_placedv_6(void*, void*, void*, void*) __asm__("placedv:6");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
float f_f3c40(void* x0, void* x1, void* x2, float s0) {
    float s0_1;
    unsigned char frc_ __attribute__((aligned(4)));
    C_f3c40_0& frc = *(C_f3c40_0*)&frc_;
    frc.m0 = s0;
    if (x1) {
        put<6, unsigned long, unsigned long>(x0, x1, (unsigned long)x2, (unsigned long)&frc);
        return s0_1;
    }
    C_f3c40_1* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, (void*)(&lib__ZNSt9exceptionD2Ev));
}
}

namespace at_f5960 {
struct C_f5960_5;
struct C_f5960_6;
struct C_f5960;
struct C_f5960_1;
struct C_f5960_2;
struct C_f5960_3;
struct C_f5960_4;
struct C_f5960_5 {
    void sub_00f5990(void*, void*, void*, unsigned, V4, float);
};
struct C_f5960_6 {
};
struct C_f5960 {
    void f_f5960(C_f5960_1* x1, C_f5960_2* x2, C_f5960_3* x3, C_f5960_4* x4);
    char _0[0x8];
    C_f5960_5 m8;
    char _9[0xf];
    C_f5960_6 m18;
};
struct C_f5960_1 {
    void* m0;
    void* m8;
};
struct C_f5960_2 {
    float m0;
};
struct C_f5960_3 {
    unsigned char m0;
};
struct C_f5960_4 {
    float m0;
};
void C_f5960::f_f5960(C_f5960_1* x1, C_f5960_2* x2, C_f5960_3* x3, C_f5960_4* x4) {
    V4 q0_1 = vOne(x2->m0);
    float s1_1 = x4->m0;
    m8.sub_00f5990(&m18, x1->m0, x1->m8, x3->m0, q0_1, s1_1);
}
}

namespace at_f6190 {
struct C_f6190_0;
struct C_f6190_1;
struct C_f6190_2;
struct C_f6190_0 {
    void sub_00f61b0(void*, void*, void*, void*, V4);
    C_f6190_0() {}
    C_f6190_0(const C_f6190_0&);
};
struct C_f6190_1 {
    void* m0;
    void* m8;
};
struct C_f6190_2 {
    float m0;
};
C_f6190_0 f_f6190(void* x0, C_f6190_1* x1, C_f6190_2* x2) {
    C_f6190_0 result;
    V4 q0_1 = vOne(x2->m0);
    void* x3_1 = x1->m0;
    result.sub_00f61b0(((char*)x0 + 8), ((char*)x0 + 24), x3_1, x1->m8, q0_1);
    return result;
}
}

namespace at_f6960 {
struct Own;
struct C_f6960;
struct C_f6960_1;
struct C_f6960 {
    void f_f6960();
    void* m0;
};
struct C_f6960_1 {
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
};
void C_f6960::f_f6960() {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_f6960_1* x20_2 = (C_f6960_1*)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        x20_2->v26();
        x20_2->v24();
    }
}
}

namespace at_f7b50 {
struct C_f7b50;
struct C_f7b50_1;
struct C_f7b50 {
    void f_f7b50();
    C_f7b50_1* m0;
    void* m8;
};
struct C_f7b50_1 {
    char _0[0x50d];
    unsigned char m50d;
};
void C_f7b50::f_f7b50() {
    C_f7b50_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_f7b50_1* x8_4 = m0;
        x8_4->m50d = x8_4->m50d - 1;
    }
}
}

namespace at_f7cf0 {
struct C_f7cf0_4;
struct C_f7cf0;
struct C_f7cf0_1;
struct C_f7cf0_2;
struct C_f7cf0_3;
struct C_f7cf0_4 {
};
struct C_f7cf0 {
    void f_f7cf0(C_f7cf0_2* x1, C_f7cf0_3* x2);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_f7cf0_4 m20;
    char _21[0x1f];
    void* m40;
    char _48[0x8];
    unsigned char m50;
    char _51[0x7];
    void* m58;
    void* m60;
};
struct C_f7cf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*, void*);
    virtual void v3(void*, void*);
};
struct C_f7cf0_2 {
    void* m0;
    Owner* m8;
};
struct C_f7cf0_3 {
    char _0[0x20];
    C_f7cf0_1* m20;
};
extern char data_1b5c600;
void C_f7cf0::f_f7cf0(C_f7cf0_2* x1, C_f7cf0_3* x2) {
    C_f7cf0_1* x0_1;
    C_f7cf0_1* x0_2;
    void* x0_3;
    Owner* x8_5;
    m0 = &data_1b5c600;
    m58 = ((char*)&data_1b5c600 + 112);
    m60 = ((char*)&data_1b5c600 + 184);
    m8 = x1->m0;
    x8_5 = x1->m8;
    m10 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    x0_1 = x2->m20;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m10;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        if ((void*)x2 == (void*)x0_1) {
            m40 = &m20;
            x0_2 = x2->m20;
            cw.on = true;
            x0_2->v3(&m20, x2);
            cw.on = false;
        } else {
            cw.on = true;
            x0_3 = x0_1->v2(x1, x2);
            cw.on = false;
            m40 = x0_3;
        }
    } else {
        m40 = nullptr;
    }
    m50 = 0;
}
}

namespace at_f7e80 {
struct C_f7e80_0;
struct C_f7e80_1;
struct C_f7e80_2;
struct C_f7e80_3;
struct TC_f7e80_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_f7e80_0 {
    C_f7e80_3* m0;
    char _8[0x38];
    C_f7e80_1* m40;
    char _48[0x8];
    unsigned char m50;
};
struct C_f7e80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_f7e80_2 {
    void* m0;
};
struct C_f7e80_3 {
    char _0[0x18];
    void* m18;
};
C_f7e80_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_f7e80(C_f7e80_0* x0) {
    if (((unsigned (*)(unsigned))x0->m0->m18)((unsigned)(unsigned long)x0) >> 0 & 1 || ((TC_f7e80_0*)x0)->v6() >> 0 & 1) {
        return;
    }
    __atomic_store_n(&x0->m50, 1, __ATOMIC_RELEASE);
    C_f7e80_1* x0_4 = x0->m40;
    if (x0_4) {
        x0_4->v6();
        return;
    }
    C_f7e80_2* x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f7f10 {
struct C_f7f10 {
    unsigned f_f7f10();
    char _0[0x50];
    unsigned char m50;
};
unsigned C_f7f10::f_f7f10() {
    return __atomic_load_n(&m50, __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_f7f70 {
struct C_f7f70_0 {
    void* m0;
};
unsigned f_f7f70(C_f7f70_0* x0) {
    return __atomic_load_n((unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 80), __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_f7f90 {
struct C_f7f90_2;
struct C_f7f90;
struct C_f7f90_1;
struct C_f7f90_2 {
};
struct C_f7f90 {
    void f_f7f90();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    C_f7f90_2 m20;
    char _21[0x1f];
    C_f7f90_1* m40;
    char _48[0x10];
    void* m58;
    void* m60;
};
struct C_f7f90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b5c600;
void C_f7f90::f_f7f90() {
    m0 = &data_1b5c600;
    m58 = ((char*)&data_1b5c600 + 112);
    m60 = ((char*)&data_1b5c600 + 184);
    void* x8_4 = &m20;
    C_f7f90_1* x0_1p = m40;
    if ((void*)x8_4 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f8a80 {
struct C_f8a80_0;
struct C_f8a80_1;
struct C_f8a80_2;
struct C_f8a80_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_f8a80_1 {
    unsigned m0;
};
struct C_f8a80_2 {
    void* m0;
};
C_f8a80_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
void lib_placedv_6(void*, void*, void*, void*, void*, unsigned) __asm__("placedv:6");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_f8a80(void* x0, void* x1, void* x2, unsigned p3, unsigned p4) {
    unsigned char frc_; C_f8a80_0& frc = *(C_f8a80_0*)&frc_;
    unsigned fr8_; C_f8a80_1& fr8 = *(C_f8a80_1*)&fr8_;
    frc.m0 = p3 & 1;
    fr8.m0 = p4;
    if (x1) {
        put<6, unsigned long, unsigned long, unsigned long, unsigned>(x0, x1, (unsigned long)x2, (unsigned long)&frc, (unsigned long)&fr8, p4);
        return;
    }
    C_f8a80_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f8d70 {
struct C_f8d70_2;
struct C_f8d70;
struct C_f8d70_1;
struct C_f8d70_2 {
};
struct C_f8d70 {
    void f_f8d70();
    C_f8d70_1* m0;
    void* m8;
    C_f8d70_2 m10;
    char _11[0xf];
    unsigned m20;
};
struct C_f8d70_1 {
    void sub_00f8e30(void*, unsigned);
};
void C_f8d70::f_f8d70() {
    C_f8d70_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    m0->sub_00f8e30(&m10, m20);
}
}

namespace at_f90a0 {
struct C_f90a0_0;
struct C_f90a0_1;
struct C_f90a0_2;
struct C_f90a0_3;
struct C_f90a0_0 {
    unsigned m0;
};
struct C_f90a0_1 {
    void* m0;
};
struct C_f90a0_2 {
    C_f90a0_3* m0;
};
struct C_f90a0_3 {
    char _0[0x30];
    void* m30;
};
C_f90a0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_f90a0(C_f90a0_2* x0, void* x1, unsigned p2) {
    unsigned frc_; C_f90a0_0& frc = *(C_f90a0_0*)&frc_;
    frc.m0 = p2;
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)x1, (unsigned long)&frc);
        return;
    }
    C_f90a0_1* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f97b0 {
struct C_f97b0_0;
struct C_f97b0_1;
struct C_f97b0_2;
struct C_f97b0_3;
struct C_f97b0_4;
struct C_f97b0_0 {
    unsigned m0;
};
struct C_f97b0_1 {
    unsigned m0;
};
struct C_f97b0_2 {
    void* m0;
};
struct C_f97b0_3 {
    C_f97b0_4* m0;
};
struct C_f97b0_4 {
    char _0[0x30];
    void* m30;
};
C_f97b0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_f97b0(C_f97b0_3* x0, unsigned p1, void* x2, unsigned p3) {
    unsigned frc_; C_f97b0_0& frc = *(C_f97b0_0*)&frc_;
    unsigned fr8_; C_f97b0_1& fr8 = *(C_f97b0_1*)&fr8_;
    frc.m0 = p1;
    fr8.m0 = p3;
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc, (unsigned long)x2, (unsigned long)&fr8);
        return;
    }
    C_f97b0_2* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f99f0 {
struct C_f99f0;
struct C_f99f0_1;
struct C_f99f0_2;
struct C_f99f0 {
    void sub_00f9ad0(void*, void*);
    void f_f99f0(void* x1);
};
struct C_f99f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f99f0_2 {
    void* m0;
    char _8[0x18];
    C_f99f0_1* m20;
    char _28[0x8];
};
extern char data_1b5c778;
void C_f99f0::f_f99f0(void* x1) {
    C_f99f0_1* x0_1p;
    C_f99f0_2 fr0;
    fr0.m0 = &data_1b5c778;
    fr0.m20 = (C_f99f0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_f99f0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_00f9ad0(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_f9ed0 {
struct C_f9ed0_2;
struct C_f9ed0_0;
struct C_f9ed0_3;
struct C_f9ed0_1;
struct C_f9ed0_2 {
    void sub_00f9ca0(void*);
};
struct C_f9ed0_0 {
    void* m0;
    char _8[0x8];
    C_f9ed0_2 m10;
};
struct C_f9ed0_3 {
};
struct C_f9ed0_1 {
    char _0[0x10];
    C_f9ed0_3 m10;
};
extern char data_1b5c7c0;
void* f_f9ed0(C_f9ed0_1* x0) {
    C_f9ed0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f9ed0_0*)::operator new(64);
    x0_2->m0 = &data_1b5c7c0;
    cw.on = true;
    x0_2->m10.sub_00f9ca0(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_f9f30 {
struct C_f9f30_2;
struct C_f9f30_0;
struct C_f9f30_3;
struct C_f9f30_1;
struct C_f9f30_2 {
};
struct C_f9f30_0 {
    char _0[0x10];
    C_f9f30_2 m10;
};
struct C_f9f30_3 {
    void sub_00f9ca0(void*);
};
struct C_f9f30_1 {
    void* m0;
    char _8[0x8];
    C_f9f30_3 m10;
};
extern char data_1b5c7c0;
void f_f9f30(C_f9f30_0* x0, C_f9f30_1* x1) {
    x1->m0 = &data_1b5c7c0;
    x1->m10.sub_00f9ca0(&x0->m10);
}
}

namespace at_f9fe0 {
struct C_f9fe0;
struct C_f9fe0_1;
struct C_f9fe0_2;
struct C_f9fe0 {
    bool f_f9fe0(void* x1);
    char _0[0x20];
    C_f9fe0_2* m20;
};
struct C_f9fe0_1 {
    void sub_00f9d70(void*);
    void* m0;
    Owner* m8;
};
struct C_f9fe0_2 {
    bool sub_00fa0c0(void*);
};
bool C_f9fe0::f_f9fe0(void* x1) {
    bool x0_3;
    bool x19_2;
    Owner* x20_1;
    C_f9fe0_1 fr0;
    fr0.sub_00f9d70(x1);
    if (fr0.m0) {
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = m20->sub_00fa0c0(&fr0);
        c4.on = false;
        }
        x19_2 = x0_3;
    } else {
        x19_2 = 0;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    return x19_2;
}
}

namespace at_fbd60 {
struct C_fbd60;
struct C_fbd60_1;
struct C_fbd60_2;
struct C_fbd60 {
    void f_fbd60(C_fbd60_2* x1);
    char _0[0x20];
    C_fbd60_1* m20;
};
struct C_fbd60_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
};
struct C_fbd60_2 {
    void* m0;
    void* m8;
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
};
extern char data_1b5c8e0;
void C_fbd60::f_fbd60(C_fbd60_2* x1) {
    m20 = nullptr;
    C_fbd60_1* x0_2 = (C_fbd60_1*)::operator new(56);
    x0_2->m0 = &data_1b5c8e0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    Owner* x8_6 = x1->m18;
    x0_2->m20 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    m20 = x0_2;
}
}

namespace at_fc120 {
struct C_fc120;
struct C_fc120_1;
struct C_fc120_2;
struct C_fc120_3;
struct C_fc120_5;
struct C_fc120_4;
struct C_fc120 {
    float sub_07f3c90(float);
    float f_fc120(C_fc120_4* x1);
};
struct C_fc120_1 {
    unsigned char m0;
    char _1[0x3];
};
struct C_fc120_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
struct C_fc120_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_fc120_5 {
};
struct C_fc120_4 {
    char _0[0x2c0];
    C_fc120_2* m2c0;
    char _2c8[0x198];
    C_fc120_5 m460;
    char _461[0x1f];
    C_fc120_3* m480;
    char _488[0x8];
    unsigned char m490;
    char _491[0x6f];
    unsigned m500;
    char _504[0x5];
    unsigned char m509;
};
float C_fc120::f_fc120(C_fc120_4* x1) {
    unsigned char frc_; C_fc120_1& frc = *(C_fc120_1*)&frc_;
    C_fc120_2* x0_1 = x1->m2c0;
    if (x0_1) {
        frc.m0 = 0;
        x0_1->v6(&frc, &nn::util::Vector3f::ConstantZero);
    }
    C_fc120_3* x0_2p = x1->m480;
    x1->m480 = nullptr;
    if ((void*)&x1->m460 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    x1->m490 = 0;
    x1->m500 = 0;
    x1->m509 = 1;
    return sub_07f3c90(0.0f);
}
}

namespace at_fc400 {
struct C_fc400_0 {
    void sub_00fc410(void*);
    C_fc400_0() {}
    C_fc400_0(const C_fc400_0&);
};
C_fc400_0 f_fc400(void* x0) {
    C_fc400_0 result;
    result.sub_00fc410(((char*)x0 + 8));
    return result;
}
}

namespace at_fc410 {
struct C_fc410;
struct C_fc410_1;
struct C_fc410_2;
struct C_fc410 {
    void f_fc410(C_fc410_2* x1) noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_fc410_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_fc410_2 {
    C_fc410_1* m0;
    void* m8;
};
void C_fc410::f_fc410(C_fc410_2* x1) noexcept {
    unsigned x8_9;
    C_fc410_1* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        x8_9 = 0;
        void* x9_5 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m0 = *(void**)&nn::util::Vector3f::ConstantZero;
        m8 = x9_5;
    } else {
        C_fc410_1* x20_2 = x1->m0;
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        m8 = x20_2->mb8;
        m0 = x20_2->mb0;
        x8_9 = 1;
    }
    m10 = x8_9;
}
}

namespace at_fc500 {
struct C_fc500_0;
struct C_fc500_1;
struct C_fc500_0 {
    void sub_00fc570(void*);
    void sub_00fc5e0(void*);
    char _0[0x20];
    C_fc500_1* m20;
    char _28[0x8];
};
struct C_fc500_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* f_fc500(void* x0, void* x1) {
    C_fc500_0 fr0;
    fr0.sub_00fc570(x1);
    fr0.sub_00fc5e0(x0);
    C_fc500_1* x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    return x0;
}
}

namespace at_fcad0 {
struct C_fcad0;
struct C_fcad0_1;
struct C_fcad0_3;
struct C_fcad0_4;
struct C_fcad0_2;
struct C_fcad0 {
    void f_fcad0(C_fcad0_2* x1);
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_fcad0_1 {
    unsigned char m0;
    char _1[0x3];
};
struct C_fcad0_3 {
    V4 sub_00fcbb0(void*, void*);
};
struct C_fcad0_4 {
};
struct C_fcad0_2 {
    void* m0;
    void* m8;
    C_fcad0_3 m10;
    char _11[0xf];
    C_fcad0_4 m20;
};
void C_fcad0::f_fcad0(C_fcad0_2* x1) {
    unsigned x8_6;
    unsigned char frc_; C_fcad0_1& frc = *(C_fcad0_1*)&frc_;
    void* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        x8_6 = 0;
        void* x9_5 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m0 = *(void**)&nn::util::Vector3f::ConstantZero;
        m8 = x9_5;
    } else {
        V4 q0_1 = x1->m10.sub_00fcbb0(&x1->m20, &frc);
        x8_6 = frc.m0;
        *(V4*)this = q0_1;
    }
    m10 = x8_6;
}
}

namespace at_fd850 {
struct C_fd850;
struct C_fd850_1;
struct C_fd850_2;
struct C_fd850 {
    void sub_00fe420(void*, void*);
    void f_fd850(void* x1);
};
struct C_fd850_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_fd850_2 {
    void* m0;
    char _8[0x18];
    C_fd850_1* m20;
    char _28[0x8];
};
extern char data_1b5c9b8;
void C_fd850::f_fd850(void* x1) {
    C_fd850_1* x0_1p;
    C_fd850_2 fr0;
    fr0.m0 = &data_1b5c9b8;
    fr0.m20 = (C_fd850_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_fd850_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_00fe420(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_fe6b0 {
struct C_fe6b0;
struct C_fe6b0_1;
struct C_fe6b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void f_fe6b0(C_fe6b0_1* x1) noexcept;
    char _8[0x18];
    C_fe6b0* m20;
};
struct C_fe6b0_1 {
    char _0[0x20];
    C_fe6b0* m20;
};
void C_fe6b0::f_fe6b0(C_fe6b0_1* x1) noexcept {
    C_fe6b0* x9_1 = x1->m20;
    if (x9_1) {
        if ((void*)x1 == (void*)x9_1) {
            m20 = this;
            x1->m20->v3(this);
            return;
        }
        m20 = x9_1;
        x1->m20 = nullptr;
        return;
    }
    m20 = nullptr;
}
}

}
// family 0x00f05d0 _ZN3per8at_f05d07f_f05d0EPvPNS0_9C_f05d0_4E
// family 0x00f0880 _ZN3per8at_f08807C_f08807f_f0880Ev
// family 0x00f0f80 _ZN3per8at_f0f807C_f0f807f_f0f80EPv
// family 0x00f13f0 _ZN3per8at_f13f07f_f13f0EPNS0_9C_f13f0_1E
// family 0x00f1450 _ZN3per8at_f14507f_f1450EPNS0_9C_f1450_0EPNS0_9C_f1450_1E
// family 0x00f1500 _ZN3per8at_f15007C_f15007f_f1500EPNS0_9C_f1500_3E
// family 0x00f3c40 _ZN3per8at_f3c407f_f3c40EPvS1_S1_f
// family 0x00f5960 _ZN3per8at_f59607C_f59607f_f5960EPNS0_9C_f5960_1EPNS0_9C_f5960_2EPNS0_9C_f5960_3EPNS0_9C_f5960_4E
// family 0x00f6190 _ZN3per8at_f61907f_f6190EPvPNS0_9C_f6190_1EPNS0_9C_f6190_2E
// family 0x00f6960 _ZN3per8at_f69607C_f69607f_f6960Ev
// family 0x00f7b50 _ZN3per8at_f7b507C_f7b507f_f7b50Ev
// family 0x00f7cf0 _ZN3per8at_f7cf07C_f7cf07f_f7cf0EPNS0_9C_f7cf0_2EPNS0_9C_f7cf0_3E
// family 0x00f7e80 _ZN3per8at_f7e807f_f7e80EPNS0_9C_f7e80_0E
// family 0x00f7f10 _ZN3per8at_f7f107C_f7f107f_f7f10Ev
// family 0x00f7f70 _ZN3per8at_f7f707f_f7f70EPNS0_9C_f7f70_0E
// family 0x00f7f90 _ZN3per8at_f7f907C_f7f907f_f7f90Ev
// family 0x00f8a80 _ZN3per8at_f8a807f_f8a80EPvS1_S1_jj
// family 0x00f8d70 _ZN3per8at_f8d707C_f8d707f_f8d70Ev
// family 0x00f90a0 _ZN3per8at_f90a07f_f90a0EPNS0_9C_f90a0_2EPvj
// family 0x00f97b0 _ZN3per8at_f97b07f_f97b0EPNS0_9C_f97b0_3EjPvj
// family 0x00f99f0 _ZN3per8at_f99f07C_f99f07f_f99f0EPv
// family 0x00f9ed0 _ZN3per8at_f9ed07f_f9ed0EPNS0_9C_f9ed0_1E
// family 0x00f9f30 _ZN3per8at_f9f307f_f9f30EPNS0_9C_f9f30_0EPNS0_9C_f9f30_1E
// family 0x00f9fe0 _ZN3per8at_f9fe07C_f9fe07f_f9fe0EPv
// family 0x00fbd60 _ZN3per8at_fbd607C_fbd607f_fbd60EPNS0_9C_fbd60_2E
// family 0x00fc120 _ZN3per8at_fc1207C_fc1207f_fc120EPNS0_9C_fc120_4E
// family 0x00fc400 _ZN3per8at_fc4007f_fc400EPv
// family 0x00fc410 _ZN3per8at_fc4107C_fc4107f_fc410EPNS0_9C_fc410_2E
// family 0x00fc500 _ZN3per8at_fc5007f_fc500EPvS1_
// family 0x00fcad0 _ZN3per8at_fcad07C_fcad07f_fcad0EPNS0_9C_fcad0_2E
// family 0x00fd850 _ZN3per8at_fd8507C_fd8507f_fd850EPv
// family 0x00fe6b0 _ZN3per8at_fe6b07C_fe6b07f_fe6b0EPNS0_9C_fe6b0_1E
