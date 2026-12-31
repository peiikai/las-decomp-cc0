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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace os { struct MemoryInfo; }}
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Allocate(unsigned long, unsigned long) noexcept; void Free(void*) noexcept; void Initialize(void*, unsigned long, bool) noexcept; void* Allocate(unsigned long) noexcept; };
}}
namespace nn { namespace os {
IMPORT void AllocateMemoryBlock(unsigned long*, unsigned long) noexcept;
IMPORT void QueryMemoryInfo(nn::os::MemoryInfo*) noexcept;
IMPORT void SetMemoryHeapSize(unsigned long) noexcept;
}}

namespace per {
namespace at_10450 {
struct C_10450;
struct C_10450_1;
struct C_10450_2;
struct C_10450_3;
struct C_10450 {
    C_10450_1 f_10450();
    char _0[0x30];
    C_10450_2* m30;
};
struct C_10450_1 {
    C_10450_1() {}
    C_10450_1(const C_10450_1&);
    void* m0;
};
struct C_10450_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_10450_3 {
    void* m0;
};
C_10450_3* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
C_10450_1 C_10450::f_10450() {
    C_10450_1 result;
    C_10450_2* x0_1 = m30;
    if (x0_1) {
        x0_1->v6();
        result.m0 = nullptr;
        return result;
    }
    C_10450_3* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    return result;
}
}

namespace at_11b70 {
struct C_11b70;
struct C_11b70_1;
struct C_11b70_2;
struct C_11b70_3;
struct C_11b70_4;
struct C_11b70 {
    void f_11b70(C_11b70_2* x1);
    C_11b70_1* m0;
    Owner* m8;
};
struct C_11b70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool v5(void*);
};
struct C_11b70_2 {
    char _0[0x88];
    C_11b70_1* m88;
    Owner* m90;
};
struct C_11b70_3 {
    unsigned char m0;
};
struct C_11b70_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
V4 lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50a78;
extern C_11b70_3 data_1cab220;
extern __attribute__((aligned(8))) C_11b70_4 data_1cab228;
void C_11b70::f_11b70(C_11b70_2* x1) {
    V4 q0;
    bool x0_2;
    Owner* x19_1;
    C_11b70_1* x21_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1) {
        x21_1 = x1->m88;
        x19_1 = x1->m90;
        if (x19_1) {
            x19_1->__add_shared();
        }
        if ((unsigned long)__atomic_load_n(&data_1cab220.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab220) == 0) {
            if (x21_1) {
L11bb8:;
                cw.on = true;
                x0_2 = x21_1->v5(&data_1cab228);
                cw.on = false;
                if (x0_2) {
                    m0 = x21_1;
                    m8 = x19_1;
                    if (x19_1) {
                        x19_1->__add_shared();
L11c30:;
                        x19_1->__release_shared();
                        return;
                    }
                    return;
                }
L11c24:;
                m0 = nullptr;
                m8 = nullptr;
                if (x19_1) {
                    goto L11c30;
                }
                return;
            }
            goto L11c24;
        }
        data_1cab228.m0 = &data_1b50a78;
        __cxa_guard_release(&data_1cab220);
        if (!x21_1) {
            goto L11c24;
        }
        goto L11bb8;
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_12960 {
struct C_12960;
struct C_12960_1;
struct C_12960_3;
struct C_12960_2;
struct C_12960_4;
struct C_12960_5;
struct C_12960 {
    void f_12960();
    C_12960_5* m0;
    C_12960_4* m8;
    void* m10;
};
struct C_12960_1 {
    void* m0;
};
struct C_12960_3 {
    void* m0;
};
struct C_12960_2 {
    C_12960_2* m0;
    char _8[0x48];
    C_12960_3 m50;
};
struct C_12960_4 {
    void sub_00129c0(void*);
};
struct C_12960_5 {
    char _0[0x10];
    C_12960_2* m10;
};
void lib__ZNSt3__16futureIvE3getEv(void*) __asm__("_ZNSt3__16futureIvE3getEv");
void C_12960::f_12960() {
    C_12960_1 fr8;
    C_12960_2* x20_1 = m0->m10;
    while (x20_1) {
        C_12960_3* x0_2 = &x20_1->m50;
        if (x0_2->m0) {
            lib__ZNSt3__16futureIvE3getEv(x0_2);
        }
        x20_1 = x20_1->m0;
    }
    C_12960_4* x0_3 = m8;
    fr8.m0 = m10;
    x0_3->sub_00129c0(&fr8);
}
}

namespace at_12fb0 {
struct C_12fb0;
struct C_12fb0_1;
struct C_12fb0 {
    void f_12fb0();
    char _0[0x8];
    C_12fb0_1* m8;
};
struct C_12fb0_1 {
    unsigned char m0;
};
void C_12fb0::f_12fb0() {
    __atomic_store_n(&m8->m0, 1, __ATOMIC_RELEASE);
}
}

namespace at_13510 {
struct C_13510;
struct C_13510_1;
struct C_13510_5;
struct C_13510_2;
struct C_13510_3;
struct C_13510_4;
struct C_13510 {
    void sub_000e8e0(void*, void*, unsigned);
    void f_13510(C_13510_4* x1, unsigned p2);
};
struct C_13510_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_13510_5 {
};
struct C_13510_2 {
    void sub_00133c0(void*, unsigned, unsigned);
    char _0[0x20];
    C_13510_1* m20;
    char _28[0x8];
    C_13510_5 m30;
    char _31[0xf];
};
struct C_13510_3 {
    char _0[0x20];
    C_13510_1* m20;
    char _28[0x8];
};
struct C_13510_4 {
    unsigned m0;
};
void lib__ZNSt3__16futureIvED1Ev(void*) noexcept __asm__("_ZNSt3__16futureIvED1Ev");
void C_13510::f_13510(C_13510_4* x1, unsigned p2) {
    C_13510_1* x0_2;
    C_13510_1* x0_4p;
    C_13510_1* x0_6p;
    C_13510_2 fr30;
    C_13510_3 fr0;
    fr30.sub_00133c0(this, x1->m0, 0);
    x0_2 = fr30.m20;
    if (x0_2) {
        if ((void*)&fr30 == (void*)x0_2) {
            fr0.m20 = (C_13510_1*)&fr0;
            [&]() INLINE noexcept { x0_2->v3(&fr0); }();
        } else {
            fr0.m20 = x0_2;
            fr30.m20 = nullptr;
        }
    } else {
        fr0.m20 = nullptr;
    }
    auto cw_ = [&]() INLINE {
        C_13510_1* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
        lib__ZNSt3__16futureIvED1Ev(&fr30.m30);
        C_13510_1* x0_10pe = fr30.m20;
        if ((void*)&fr30 == (void*)x0_10pe) {
            x0_10pe->v4();
        } else {
            if (x0_10pe) {
                x0_10pe->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_000e8e0(x1, &fr0, p2);
    cw.on = false;
    x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    lib__ZNSt3__16futureIvED1Ev(&fr30.m30);
    x0_6p = fr30.m20;
    if ((void*)&fr30 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
}
}

namespace at_13790 {
struct C_13790_0;
struct C_13790_3;
struct C_13790_4;
struct C_13790_1;
struct C_13790_2;
struct C_13790_0 {
    void sub_0013d20(void*, void*);
    C_13790_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_13790_3 {
};
struct C_13790_4 {
};
struct C_13790_1 {
    char _0[0x20];
    C_13790_3 m20;
    char _21[0x1f];
    C_13790_2* m40;
    char _48[0x8];
    C_13790_4 m50;
};
struct C_13790_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
void f_13790(void* x0, void* x1) {
    C_13790_0 fr8;
    fr8.sub_0013d20(x0, x1);
    C_13790_1* x19_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x19_1) {
        if (fr8.m10 != 0) {
            void* x20_1 = &x19_1->m20;
            lib__ZNSt3__16futureIvED1Ev(&x19_1->m50);
            C_13790_2* x0_3p = x19_1->m40;
            if ((void*)x20_1 == (void*)x0_3p) {
                x0_3p->v4();
            } else {
                if (x0_3p) {
                    x0_3p->v5();
                }
            }
        }
        ::operator delete(x19_1);
    }
}
}

namespace at_14210 {
struct C_14210;
struct C_14210_1;
struct C_14210_3;
struct C_14210_2;
struct C_14210 {
    void f_14210();
    char _0[0x8];
    C_14210_1* m8;
};
struct C_14210_1 {
    char _0[0x510];
    unsigned char m510;
    unsigned char m511;
};
struct C_14210_3 {
    void sub_0facb80() noexcept;
};
struct C_14210_2 {
    char _0[0x1f8];
    C_14210_3 m1f8;
};
void sub_0fac140();
void sub_0facb00();
extern std::unique_ptr<Single<1760>, void (*)(Single<1760>*)> data_1cc6d98;
void C_14210::f_14210() {
    C_14210_1* x8_1 = m8;
    if (x8_1->m510 != 0 || x8_1->m511 != 0) {
        return;
    }
    ((C_14210_2*)single<1760>(&data_1cc6d98, (void*)sub_0fac140, (void*)sub_0facb00))->m1f8.sub_0facb80();
}
}

namespace at_14350 {
struct C_14350;
struct C_14350_1;
struct C_14350_2;
struct C_14350 {
    void f_14350();
    char _0[0x8];
    C_14350_1* m8;
};
struct C_14350_1 {
    char _0[0x5b0];
    C_14350_2* m5b0;
};
struct C_14350_2 {
    void sub_10c6be0();
};
void C_14350::f_14350() {
    m8->m5b0->sub_10c6be0();
}
}

namespace at_143f0 {
struct C_143f0_0;
struct C_143f0_1;
struct C_143f0_0 {
    void sub_0ecc6e0();
    void sub_0ed1a20();
};
struct C_143f0_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_143f0_0 data_1c971c0;
extern C_143f0_1 data_1cab1d8;
void f_143f0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0ed1a20();
}
}

namespace at_174d0 {
struct C_174d0;
struct C_174d0_2;
struct C_174d0_1;
struct C_174d0 {
    void f_174d0();
    char _0[0x8];
    C_174d0_1* m8;
};
struct C_174d0_2 {
    void sub_0fd2080();
};
struct C_174d0_1 {
    char _0[0x60];
    C_174d0_2 m60;
};
void C_174d0::f_174d0() {
    m8->m60.sub_0fd2080();
}
}

namespace at_19050 {
struct C_19050;
struct C_19050_1;
struct C_19050 {
    void f_19050() noexcept;
    char _0[0x18];
    C_19050_1* m18;
};
struct C_19050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_0fee220();
};
void C_19050::f_19050() noexcept {
    C_19050_1* x19_1 = m18;
    x19_1->v2();
    x19_1->sub_0fee220();
}
}

namespace at_19200 {
void sub_00197c0();
extern char data_1cab270;
unsigned long f_19200(void* x0, void* x1) {
    sub_00197c0();
    return (unsigned long)((void*)x1 == (void*)&data_1cab270);
}
}

namespace at_19250 {
struct C_19250_4;
struct C_19250_3;
struct C_19250;
struct C_19250_1;
struct C_19250_2;
struct C_19250_4 {
    void sub_0fe25f0();
};
struct C_19250_3 {
};
struct C_19250 {
    void sub_0019690();
    void f_19250();
    void* m0;
    char _8[0x348];
    void* m350;
    char _358[0x198];
    Owner* m4f0;
    char _4f8[0x58];
    C_19250_1* m550;
    C_19250_1* m558;
    char _560[0x8];
    C_19250_3 m568;
    char _569[0x7];
    C_19250_4 m570;
};
struct C_19250_1 {
    C_19250_2* m0;
};
struct C_19250_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
extern char data_1b50c68;
extern char data_1c45b58;
void C_19250::f_19250() {
    m0 = &data_1b50c68;
    m570.sub_0fe25f0();
    lib__ZNSt3__16futureIvED1Ev(&m568);
    C_19250_1* x20_1 = m550;
    if (x20_1) {
        C_19250_1* x21_1 = m558;
        C_19250_1* x0_4 = x20_1;
        if (x21_1 != x20_1) {
            do {
                x21_1 = (C_19250_1*)((char*)x21_1 - 8);
                C_19250_2* x0_3 = x21_1->m0;
                if (x0_3 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                    [&]() INLINE noexcept { x0_3->v3(); }();
                }
            } while (x21_1 != x20_1);
            x0_4 = m550;
        }
        m558 = x20_1;
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m4f0;
    m350 = &data_1c45b58;
    if (x0_5) {
        x0_5->__release_weak();
    }
    sub_0019690();
}
}

namespace at_19310 {
struct C_19310_4;
struct C_19310_3;
struct C_19310;
struct C_19310_1;
struct C_19310_2;
struct C_19310_4 {
    void sub_0fe25f0();
};
struct C_19310_3 {
};
struct C_19310 {
    void sub_0019690();
    void f_19310();
    void* m0;
    char _8[0x348];
    void* m350;
    char _358[0x198];
    Owner* m4f0;
    char _4f8[0x58];
    C_19310_1* m550;
    C_19310_1* m558;
    char _560[0x8];
    C_19310_3 m568;
    char _569[0x7];
    C_19310_4 m570;
};
struct C_19310_1 {
    C_19310_2* m0;
};
struct C_19310_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
extern char data_1b50c68;
extern char data_1c45b58;
void C_19310::f_19310() {
    m0 = &data_1b50c68;
    m570.sub_0fe25f0();
    lib__ZNSt3__16futureIvED1Ev(&m568);
    C_19310_1* x20_1 = m550;
    if (x20_1) {
        C_19310_1* x21_1 = m558;
        C_19310_1* x0_4 = x20_1;
        if (x21_1 != x20_1) {
            do {
                x21_1 = (C_19310_1*)((char*)x21_1 - 8);
                C_19310_2* x0_3 = x21_1->m0;
                if (x0_3 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
                    [&]() INLINE noexcept { x0_3->v3(); }();
                }
            } while (x21_1 != x20_1);
            x0_4 = m550;
        }
        m558 = x20_1;
        ::operator delete(x0_4);
    }
    Owner* x0_5 = m4f0;
    m350 = &data_1c45b58;
    if (x0_5) {
        x0_5->__release_weak();
    }
    sub_0019690();
    ::operator delete(this);
}
}

namespace at_19590 {
struct C_19590;
struct C_19590_1;
struct C_19590_2;
struct C_19590 {
    void f_19590(void* x1);
    char _0[0x2e8];
    C_19590_1* m2e8;
    C_19590_1* m2f0;
};
struct C_19590_1 {
    C_19590_2* m0;
};
struct C_19590_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
void C_19590::f_19590(void* x1) {
    C_19590_1* x20_1 = m2e8;
    C_19590_1* x21_1 = m2f0;
    if (x20_1 != x21_1) {
        do {
            C_19590_2* x0_1 = x20_1->m0;
            x20_1 = x20_1 + 1;
            x0_1->v4(x1);
        } while (x21_1 != x20_1);
    }
}
}

namespace at_195e0 {
struct C_195e0;
struct C_195e0_2;
struct C_195e0_1;
struct C_195e0 {
    void f_195e0(void* x1);
    char _0[0x2d8];
    C_195e0_1* m2d8;
};
struct C_195e0_2 {
    void sub_0ffc760(void*);
};
struct C_195e0_1 {
    char _0[0x18];
    C_195e0_2 m18;
};
void C_195e0::f_195e0(void* x1) {
    m2d8->m18.sub_0ffc760(x1);
}
}

namespace at_19690 {
struct C_19690_1;
struct C_19690;
struct C_19690_1 {
    void sub_0fe25f0();
};
struct C_19690 {
    void sub_10258d0();
    void f_19690();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x1e0];
    Owner* m1f8;
    char _200[0x78];
    Owner* m278;
    C_19690_1 m280;
    char _281[0x5f];
    Owner* m2e0;
    void* m2e8;
    void* m2f0;
    char _2f8[0x20];
    Owner* m318;
};
extern char data_1c46db0;
void C_19690::f_19690() {
    m0 = &data_1c46db0;
    sub_10258d0();
    Owner* x20_1 = m318;
    if (x20_1) {
        x20_1->__release_shared();
    }
    void* x0_1 = m2e8;
    if (x0_1) {
        m2f0 = x0_1;
        ::operator delete(x0_1);
    }
    Owner* x20_2 = m2e0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m280.sub_0fe25f0();
    Owner* x20_3 = m278;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x0_3 = m1f8;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m10;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_19810 {
struct C_19810_1;
struct C_19810;
struct C_19810_1 {
    void sub_0ffc460(unsigned, void*);
};
struct C_19810 {
    void f_19810();
    void* m0;
    void* m8;
    Owner* m10;
    C_19810_1 m18;
    char _19[0x6f];
    unsigned m88;
};
extern char data_16c40a7;
extern char data_1c46eb0;
void C_19810::f_19810() {
    auto cw_ = [&]() INLINE {
        Owner* x0_3e = m10;
        if (x0_3e) {
            x0_3e->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m8 = nullptr;
    m10 = nullptr;
    m0 = &data_1c46eb0;
    cw.on = true;
    m18.sub_0ffc460(0, &data_16c40a7);
    cw.on = false;
    m88 = 0;
}
}

namespace at_19b60 {
struct C_19b60;
struct C_19b60_1;
struct C_19b60 {
    void f_19b60() noexcept;
    char _0[0x18];
    C_19b60_1* m18;
};
struct C_19b60_1 {
    void sub_0fee220();
    void sub_0ff9790() noexcept;
};
void C_19b60::f_19b60() noexcept {
    C_19b60_1* x19_1 = m18;
    x19_1->sub_0ff9790();
    x19_1->sub_0fee220();
}
}

namespace at_19bd0 {
struct C_19bd0;
struct C_19bd0_1;
struct C_19bd0 {
    void f_19bd0() noexcept;
    char _0[0x18];
    C_19bd0_1* m18;
};
struct C_19bd0_1 {
    virtual void v0();
    void sub_0fee220();
};
void C_19bd0::f_19bd0() noexcept {
    C_19bd0_1* x19_1 = m18;
    x19_1->v0();
    x19_1->sub_0fee220();
}
}

namespace at_19ec0 {
struct C_19ec0_0 {
    void sub_0019ed0();
    C_19ec0_0() {}
    C_19ec0_0(const C_19ec0_0&);
};
C_19ec0_0 f_19ec0() {
    C_19ec0_0 result;
    result.sub_0019ed0();
    return result;
}
}

namespace at_19f10 {
struct C_19f10;
struct C_19f10_1;
struct C_19f10_2;
struct C_19f10 {
    void sub_0019fb0();
    void f_19f10();
    C_19f10_1* m0;
    C_19f10_2* m8;
};
struct C_19f10_1 {
    void sub_0ff8930(unsigned);
};
struct C_19f10_2 {
    void sub_0019f50() noexcept;
};
void C_19f10::f_19f10() {
    auto cw_ = [&] {
        m8->sub_0019f50();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    sub_0019fb0();
    cw.on = true;
    m0->sub_0ff8930(3);
    cw.on = false;
}
}

namespace at_1a0d0 {
struct C_1a0d0_1;
struct C_1a0d0;
struct C_1a0d0_1 {
    void sub_1146c90();
};
struct C_1a0d0 {
    void sub_0fd95d0();
    void f_1a0d0();
    void* m0;
    char _8[0xf0];
    void* mf8;
    void* m100;
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    C_1a0d0_1 m128;
    char _129[0x47];
    unsigned char m170;
    char _171[0x7];
    unsigned m178;
};
extern char data_1c45af0;
void C_1a0d0::f_1a0d0() {
    sub_0fd95d0();
    mf8 = nullptr;
    m120 = nullptr;
    m0 = &data_1c45af0;
    m108 = nullptr;
    m110 = nullptr;
    m118 = nullptr;
    m100 = nullptr;
    m128.sub_1146c90();
    m170 = 0;
    m178 = 0;
}
}

namespace at_1af80 {
struct C_1af80_0;
struct C_1af80_1;
struct C_1af80_0 {
    void sub_009d2c0();
    void sub_009d3b0();
};
struct C_1af80_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_1b50000;
extern C_1af80_0 data_1ca1d70;
extern C_1af80_1 data_1cab240;
void f_1af80() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    data_1ca1d70.sub_009d2c0();
}
}

namespace at_1b010 {
struct C_1b010_4;
struct C_1b010_5;
struct C_1b010;
struct C_1b010_1;
struct C_1b010_6;
struct C_1b010_2;
struct C_1b010_3;
struct C_1b010_4 {
    void sub_001b660();
};
struct C_1b010_5 {
    void sub_000e7d0(void*);
};
struct C_1b010 {
    void f_1b010();
    char _0[0x8];
    void* m8;
    C_1b010_3* m10;
    void* m18;
    C_1b010_4 m20;
    char _21[0x27];
    C_1b010_5 m48;
    char _49[0xa7];
    unsigned char mf0;
};
struct C_1b010_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1b010_6 {
};
struct C_1b010_2 {
    unsigned m0;
    char _4[0xc];
    C_1b010_6 m10;
    char _11[0x1f];
    C_1b010_1* m30;
    char _38[0x18];
};
struct C_1b010_3 {
    void sub_0007ce0();
};
void C_1b010::f_1b010() {
    C_1b010_1* x0_3p;
    C_1b010_2 fr0;
    m20.sub_001b660();
    if (mf0 != 0) {
        fr0.m30 = nullptr;
        fr0.m0 = 2;
        {
        auto c6_ = [&]() INLINE {
            C_1b010_1* x0_6pe = fr0.m30;
            if ((void*)&fr0.m10 == (void*)x0_6pe) {
                x0_6pe->v4();
            } else {
                if (x0_6pe) {
                    x0_6pe->v5();
                }
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        m48.sub_000e7d0(&fr0);
        c6.on = false;
        }
        x0_3p = fr0.m30;
        if ((void*)&fr0.m10 == (void*)x0_3p) {
            x0_3p->v4();
        } else {
            if (x0_3p) {
                x0_3p->v5();
            }
        }
    } else {
        m10->sub_0007ce0();
        m10 = nullptr;
        m18 = nullptr;
        m8 = &m10;
    }
}
}

namespace at_1b0e0 {
struct C_1b0e0_0 {
    void sub_0fc6520(void*);
};
void sub_0fb9660();
extern char data_170298c;
extern Single<1208>* data_1cc6db8;
void f_1b0e0() {
    ((C_1b0e0_0*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660))->sub_0fc6520(&data_170298c);
}
}

namespace at_1b140 {
struct C_1b140;
struct C_1b140_1;
struct C_1b140_2;
struct C_1b140 {
    void f_1b140();
    char _0[0x5a8];
    void* m5a8;
    C_1b140_1* m5b0;
    Owner* m5b8;
};
struct C_1b140_1 {
    void sub_10c6b80(unsigned);
};
struct C_1b140_2 {
    void sub_10c1d70();
};
extern C_1b140_2 data_1ccf660;
void C_1b140::f_1b140() {
    m5b0->sub_10c6b80(0);
    Owner* x20_1 = m5b8;
    m5b0 = nullptr;
    m5b8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    data_1ccf660.sub_10c1d70();
    void* x0_4 = m5a8;
    m5a8 = nullptr;
    if (!x0_4) {
        return;
    }
    ::operator delete(x0_4);
}
}

namespace at_1b520 {
struct C_1b520_3;
struct C_1b520;
struct C_1b520_1;
struct C_1b520_2;
struct C_1b520_3 {
    void sub_0f9db80(void*);
};
struct C_1b520 {
    void f_1b520();
    C_1b520_2* m0;
    void* m8;
    Owner* m10;
    void* m18;
    void* m20;
    C_1b520_3 m28;
};
struct C_1b520_1 {
    void sub_0007af0();
    void* m0;
    void* m8;
};
struct C_1b520_2 {
    void sub_0007b40();
};
void sub_001b620();
void sub_0fb9660();
extern char data_1c308c8;
extern Single<1208>* data_1cc6db8;
void C_1b520::f_1b520() {
    C_1b520_1 fr0;
    (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    sub_001b620();
    m8 = nullptr;
    Owner* x20_1 = m10;
    m10 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_1c308c8;
    fr0.m8 = nullptr;
    m28.sub_0f9db80(&fr0);
    void* x0_2 = m18;
    m18 = nullptr;
    if (x0_2) {
        [&]() INLINE noexcept { ((void (*)(unsigned long))m20)((unsigned long)x0_2); }();
    }
    C_1b520_2* x20_2 = m0;
    m0 = nullptr;
    if (x20_2) {
        x20_2->sub_0007b40();
        ::operator delete(x20_2);
    }
    fr0.sub_0007af0();
}
}

namespace at_1b620 {
struct C_1b620_0;
struct C_1b620_1;
struct C_1b620_0 {
    void sub_0fbba00();
};
struct C_1b620_1 {
    C_1b620_0* m0;
};
extern C_1b620_1 data_1cc6db8;
void f_1b620() {
    C_1b620_0* x19_1 = data_1cc6db8.m0;
    if (x19_1) {
        x19_1->sub_0fbba00();
        ::operator delete(x19_1);
        data_1cc6db8.m0 = nullptr;
    }
}
}

namespace at_1bb10 {
struct C_1bb10_0;
struct C_1bb10_1;
struct C_1bb10_2;
struct C_1bb10_0 {
    unsigned long m0;
    unsigned long m8;
    char _10[0x28];
};
struct C_1bb10_1 {
    void* m0;
};
struct C_1bb10_2 {
    unsigned long m0;
};
void sub_001bbb0();
void sub_001bbd0();
void lib__ZN2nn2os32SetMemoryAllocatorForThreadLocalEPFPvmmEPFvS1_mE(void*, void*) __asm__("_ZN2nn2os32SetMemoryAllocatorForThreadLocalEPFPvmmEPFvS1_mE");
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
extern nn::mem::StandardAllocator data_1cab190;
extern C_1bb10_2 data_1cab280;
extern C_1bb10_1 data_1cab2c8;
void f_1bb10() {
    C_1bb10_0 fr8;
    nn::os::QueryMemoryInfo((nn::os::MemoryInfo*)&fr8);
    unsigned long x0_2 = fr8.m0 - fr8.m8 & 0xffffffffffe00000ul;
    data_1cab280.m0 = x0_2;
    nn::os::SetMemoryHeapSize(x0_2);
    nn::os::AllocateMemoryBlock((unsigned long*)&data_1cab2c8, data_1cab280.m0);
    lib__ZN2nn3mem17StandardAllocatorC1Ev(&data_1cab190);
    data_1cab190.Initialize(data_1cab2c8.m0, data_1cab280.m0, 1);
    lib__ZN2nn2os32SetMemoryAllocatorForThreadLocalEPFPvmmEPFvS1_mE((void*)sub_001bbb0, (void*)sub_001bbd0);
}
}

namespace at_1bbb0 {
extern nn::mem::StandardAllocator data_1cab190;
void f_1bbb0(void* x0, void* x1) {
    data_1cab190.Allocate((unsigned long)x0, (unsigned long)x1);
}
}

namespace at_1bbf0 {
struct C_1bbf0_0;
struct C_1bbf0_1;
struct C_1bbf0_0 {
    void sub_0fed860() noexcept;
};
struct C_1bbf0_1 {
    void sub_0009410() noexcept;
    void sub_001ab30() noexcept;
    void sub_001b920() noexcept;
    char _0[0x4e6];
    unsigned char m4e6;
};
void sub_0007370();
void sub_001bcf0();
void sub_0fed920() noexcept;
extern nn::mem::StandardAllocator data_1cab190;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_1bbf0() {
    unsigned x25_1;
    C_1bbf0_0* x0_3 = (C_1bbf0_0*)data_1cab190.Allocate(83886080);
    x0_3->sub_0fed860();
    do {
        C_1bbf0_1* x21_1 = (C_1bbf0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x21_1->sub_0009410();
        x21_1->sub_001b920();
        x25_1 = x21_1->m4e6;
        x21_1->sub_001ab30();
    } while (x25_1 != 0);
    sub_0fed920();
    if (x0_3) {
        data_1cab190.Free(x0_3);
        return;
    }
}
}

namespace at_1bcf0 {
struct C_1bcf0_0 {
    void sub_0009010();
};
void f_1bcf0(C_1bcf0_0* x0) {
    if (x0) {
        x0->sub_0009010();
        ::operator delete(x0);
        return;
    }
}
}

namespace at_1bd30 {
struct C_1bd30;
struct C_1bd30_1;
struct C_1bd30 {
    void f_1bd30();
    C_1bd30_1* m0;
    C_1bd30_1* m8;
};
struct C_1bd30_1 {
    unsigned char m0;
};
void C_1bd30::f_1bd30() {
    C_1bd30_1* x20_1 = m0;
    if (x20_1) {
        C_1bd30_1* x8_1 = m8;
        C_1bd30_1* x21_1 = x8_1;
        while (x21_1 != x20_1) {
            x21_1 = (C_1bd30_1*)((char*)x21_1 - 32);
            if (x21_1->m0 >> 0 & 1) {
                ::operator delete(*(void**)((char*)x8_1 - 16));
            }
            x8_1 = x21_1;
        }
        C_1bd30_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_1d510 {
struct C_1d510_0;
struct C_1d510_1;
struct C_1d510_0 {
    void* m0;
    void* m8;
    void* m10;
};
struct C_1d510_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_001bd20();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_1d510_0 data_1cab2d0;
extern C_1d510_1 data_1cab2e8;
void f_1d510() {
    if ((unsigned long)__atomic_load_n(&data_1cab2e8.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab2e8) == 0) {
        return;
    }
    data_1cab2d0.m0 = nullptr;
    data_1cab2d0.m10 = nullptr;
    data_1cab2d0.m8 = nullptr;
    sub_00001c0((void*)sub_001bd20, &data_1cab2d0, &data_1b50000);
    __cxa_guard_release(&data_1cab2e8);
}
}

namespace at_1d580 {
struct C_1d580_0;
struct C_1d580_1;
struct C_1d580_2;
struct C_1d580_0 {
    unsigned char m0;
    char _1[0x7];
    void* m8;
    C_1d580_2* m10;
    void* m18;
};
struct C_1d580_1 {
    unsigned long m0;
    unsigned long m8;
};
struct C_1d580_2 {
    unsigned char m0;
};
void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
extern C_1d580_1 data_1cab2d0;
unsigned long f_1d580(unsigned long x0) {
    unsigned long x8_1 = data_1cab2d0.m0;
    if ((long)(data_1cab2d0.m8 - x8_1) >> 5 > x0) {
        C_1d580_0* x8_2 = (C_1d580_0*)(x8_1 + (x0 << 5));
        void* t3 = x8_2->m18;
        x8_2->m18 = ((char*)t3 - 1);
        if ((unsigned long)t3 != 1) {
            return x0;
        }
        if (!(x8_2->m0 >> 0 & 1)) {
            *(unsigned short*)x8_2 = 0;
            return x0;
        }
        x8_2->m10->m0 = 0;
        x8_2->m8 = nullptr;
        return x0;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&data_1cab2d0);
}
}

namespace at_1d5f0 {
struct C_1d5f0 {
    void f_1d5f0() noexcept;
    void* m0;
    unsigned m8;
    unsigned char mc;
    char _d[0x3];
    unsigned m10;
    unsigned char m14;
    char _15[0x13];
    Owner* m28;
};
void sub_001d510();
void sub_001d580(unsigned);
extern char data_1b51068;
void C_1d5f0::f_1d5f0() noexcept {
    Owner* x20_1 = m28;
    m0 = &data_1b51068;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m14 == 5) {
        sub_001d510();
        sub_001d580(m10);
    }
    if (mc == 5) {
        sub_001d510();
        sub_001d580(m8);
    }
}
}

namespace at_1d690 {
struct C_1d690 {
    void f_1d690() noexcept;
    void* m0;
    unsigned m8;
    unsigned char mc;
    char _d[0x3];
    unsigned m10;
    unsigned char m14;
    char _15[0x13];
    Owner* m28;
};
void sub_001d510();
void sub_001d580(unsigned);
extern char data_1b51068;
void C_1d690::f_1d690() noexcept {
    Owner* x20_1 = m28;
    m0 = &data_1b51068;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m14 == 5) {
        sub_001d510();
        sub_001d580(m10);
    }
    if (mc == 5) {
        sub_001d510();
        sub_001d580(m8);
    }
    ::operator delete(this);
}
}

namespace at_1d8d0 {
struct C_1d8d0 {
    void f_1d8d0() noexcept;
    void* m0;
    char _8[0x8];
    Owner* m10;
    unsigned m18;
    unsigned char m1c;
    char _1d[0x3];
    unsigned m20;
    unsigned char m24;
    char _25[0xb];
    Owner* m30;
};
void sub_001d510();
void sub_001d580(unsigned);
extern char data_1b51088;
void C_1d8d0::f_1d8d0() noexcept {
    Owner* x20_1 = m30;
    m0 = &data_1b51088;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m24 == 5) {
        sub_001d510();
        sub_001d580(m20);
    }
    if (m1c == 5) {
        sub_001d510();
        sub_001d580(m18);
    }
    Owner* x0_1 = m10;
    if (!x0_1) {
        return;
    }
    x0_1->__release_weak();
}
}

namespace at_1d990 {
struct C_1d990 {
    void f_1d990() noexcept;
    void* m0;
    char _8[0x8];
    Owner* m10;
    unsigned m18;
    unsigned char m1c;
    char _1d[0x3];
    unsigned m20;
    unsigned char m24;
    char _25[0xb];
    Owner* m30;
};
void sub_001d510();
void sub_001d580(unsigned);
extern char data_1b51088;
void C_1d990::f_1d990() noexcept {
    Owner* x20_1 = m30;
    m0 = &data_1b51088;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m24 == 5) {
        sub_001d510();
        sub_001d580(m20);
    }
    if (m1c == 5) {
        sub_001d510();
        sub_001d580(m18);
    }
    Owner* x0_1 = m10;
    if (x0_1) {
        x0_1->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_1dda0 {
struct C_1dda0;
struct C_1dda0_1;
struct C_1dda0 {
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
    void f_1dda0();
};
struct C_1dda0_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_1dda0::f_1dda0() {
    C_1dda0_1 fr0;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_1e580 {
struct C_1e580_3;
struct C_1e580;
struct C_1e580_1;
struct C_1e580_2;
struct C_1e580_3 {
};
struct C_1e580 {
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
    virtual void v29(void*);
    void f_1e580();
    char _8[0x78];
    C_1e580_1* m80;
    C_1e580_2* m88;
    char _90[0x16];
    unsigned char ma6;
    char _a7[0x1b9];
    C_1e580_3 m260;
};
struct C_1e580_1 {
    void sub_0fb68e0(void*);
};
struct C_1e580_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_1e580::f_1e580() {
    C_1e580_1* x0_1;
    C_1e580_2* x20_1;
    C_1e580_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L1e5c4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L1e604;
    }
L1e5c4:;
    if (!x21_1) {
        goto L1e5d8;
    }
L1e5c8:;
    x0_1 = m80;
    if (!x0_1) {
        goto L1e5d8;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L1e5d8:;
    v29(nullptr);
    ma6 = 1;
    return;
L1e604:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L1e5c8;
    }
    goto L1e5d8;
}
}

namespace at_1e630 {
struct C_1e630;
struct C_1e630_1;
struct C_1e630_2;
struct C_1e630 {
    void sub_0fa8f20(void*);
    void f_1e630();
};
struct C_1e630_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1e630_2 {
    void* m0;
    char _8[0x18];
    C_1e630_1* m20;
    char _28[0x8];
};
extern char data_1b51368;
void C_1e630::f_1e630() {
    C_1e630_1* x0_1p;
    C_1e630_2 fr0;
    fr0.m0 = &data_1b51368;
    fr0.m20 = (C_1e630_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_1e630_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0fa8f20(&fr0);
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

namespace at_1e6d0 {
struct C_1e6d0 {
    void sub_0fac040();
    void f_1e6d0() noexcept;
};
void C_1e6d0::f_1e6d0() noexcept {
    sub_0fac040();
}
}

namespace at_1e7d0 {
struct C_1e7d0;
struct C_1e7d0_1;
struct C_1e7d0_2;
struct C_1e7d0_3;
struct C_1e7d0 {
    void sub_001fa90(void*);
    void sub_0fa8f20(void*);
    void f_1e7d0();
    char _0[0x40];
    unsigned m40;
};
struct C_1e7d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1e7d0_2 {
    void* m0;
    char _8[0x18];
    C_1e7d0_1* m20;
    char _28[0x8];
};
struct C_1e7d0_3 {
    void* m0;
    char _8[0x18];
    C_1e7d0_1* m20;
    char _28[0x8];
};
extern char data_1b51210;
extern char data_1b51258;
void C_1e7d0::f_1e7d0() {
    C_1e7d0_1* x0_1p;
    C_1e7d0_1* x0_3p;
    C_1e7d0_2 fr30;
    C_1e7d0_3 fr0;
    m40 = m40 & 0xfffff8ff;
    fr30.m0 = &data_1b51210;
    fr30.m20 = (C_1e7d0_1*)&fr30;
    {
    auto c10_ = [&]() INLINE {
        C_1e7d0_1* x0_5e = fr30.m20;
        if ((void*)&fr30 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_0fa8f20(&fr30);
    c10.on = false;
    }
    x0_1p = fr30.m20;
    if ((void*)&fr30 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    fr0.m0 = &data_1b51258;
    fr0.m20 = (C_1e7d0_1*)&fr0;
    {
    auto c11_ = [&]() INLINE {
        C_1e7d0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 != (void*)x0_5e) {
            if (x0_5e) {
                x0_5e->v5();
            }
        } else {
            x0_5e->v4();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_001fa90(&fr0);
    c11.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_1e8d0 {
struct C_1e8d0;
struct C_1e8d0_1;
struct C_1e8d0_2;
struct C_1e8d0 {
    void sub_0fa8f20(void*);
    void f_1e8d0();
    char _0[0x40];
    unsigned m40;
};
struct C_1e8d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1e8d0_2 {
    void* m0;
    char _8[0x18];
    C_1e8d0_1* m20;
    char _28[0x8];
};
extern char data_1b51180;
void C_1e8d0::f_1e8d0() {
    C_1e8d0_1* x0_1p;
    C_1e8d0_2 fr0;
    m40 = m40 | 1792;
    fr0.m0 = &data_1b51180;
    fr0.m20 = (C_1e8d0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_1e8d0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0fa8f20(&fr0);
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

namespace at_1f090 {
struct C_1f090;
struct C_1f090_1;
struct C_1f090_2;
struct C_1f090 {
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
    virtual void v29(void*);
    virtual void v30(void*, void*);
    void f_1f090(C_1f090_1* x1, C_1f090_2* x2);
    char _8[0x38];
    unsigned m40;
    char _44[0x5e];
    unsigned short ma2;
    unsigned char ma4;
    char _a5[0xb];
    unsigned mb0;
};
struct C_1f090_1 {
    unsigned m0;
};
struct C_1f090_2 {
    unsigned m0;
};
void C_1f090::f_1f090(C_1f090_1* x1, C_1f090_2* x2) {
    unsigned x10_1;
    unsigned x9_1;
    unsigned x8_1 = mb0;
    if (x1) {
        x9_1 = x1->m0;
    } else {
        x9_1 = 0xffffffff;
    }
    if (!x2) {
        x10_1 = 0xffffffff;
    } else {
        x10_1 = x2->m0;
    }
    if (x8_1 != 0xffffffff) {
        if (x9_1 == x8_1) {
            if (x10_1 != x8_1) {
                unsigned x8_2 = ma2;
                if (x8_2 >> 0 & 1) {
                    if (ma4 >> 0 & 1) {
                        bool x9_3 = isActive((const void*)this);
                        m40 = ((x8_2 & 2) == 0 ? m40 & 0xfffffffb : m40 | 4);
                        if (x9_3 != isActive((const void*)this)) {
                            [&]() INLINE noexcept { v10(); }();
                            x8_2 = ma2;
                        }
                    }
                    ma2 = x8_2 & 65534;
                }
                v29(x1);
                return;
            }
            return;
        }
        if (x10_1 != x8_1) {
            return;
        }
        v30(x2, x2);
        return;
    }
}
}

namespace at_1f1f0 {
struct C_1f1f0 {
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
    void f_1f1f0();
    char _8[0x9a];
    unsigned char ma2;
};
void C_1f1f0::f_1f1f0() {
    if (!(ma2 >> 4 & 1)) {
        return;
    }
    v19();
}
}

namespace at_1f450 {
struct C_1f450;
struct C_1f450_1;
struct C_1f450_2;
struct C_1f450_3;
struct C_1f450_4;
struct C_1f450 {
    void f_1f450(C_1f450_3* x1, C_1f450_4* x2);
    char _0[0x8];
    C_1f450_1* m8;
};
struct C_1f450_1 {
    C_1f450_2* m0;
    char _8[0x3b];
    unsigned char m43;
};
struct C_1f450_2 {
    char _0[0xe0];
    void* me0;
};
struct C_1f450_3 {
    void* m0;
};
struct C_1f450_4 {
    void* m0;
};
void C_1f450::f_1f450(C_1f450_3* x1, C_1f450_4* x2) {
    C_1f450_1* x0_1 = m8;
    if (!(x0_1->m43 >> 6 & 1)) {
        C_1f450_2* x8_2 = x0_1->m0;
        void* x2_1 = x2->m0;
        void* x1_1 = x1->m0;
        ((void (*)(unsigned long, unsigned long, unsigned long))x8_2->me0)((unsigned long)x0_1, (unsigned long)x1_1, (unsigned long)x2_1);
        return;
    }
}
}

}
// family 0x0010450 _ZN3per8at_104507C_104507f_10450Ev
// family 0x0011b70 _ZN3per8at_11b707C_11b707f_11b70EPNS0_9C_11b70_2E
// family 0x0012960 _ZN3per8at_129607C_129607f_12960Ev
// family 0x0012fb0 _ZN3per8at_12fb07C_12fb07f_12fb0Ev
// family 0x0013510 _ZN3per8at_135107C_135107f_13510EPNS0_9C_13510_4Ej
// family 0x0013790 _ZN3per8at_137907f_13790EPvS1_
// family 0x0014210 _ZN3per8at_142107C_142107f_14210Ev
// family 0x0014350 _ZN3per8at_143507C_143507f_14350Ev
// family 0x00143f0 _ZN3per8at_143f07f_143f0Ev
// family 0x00174d0 _ZN3per8at_174d07C_174d07f_174d0Ev
// family 0x0019050 _ZN3per8at_190507C_190507f_19050Ev
// family 0x0019200 _ZN3per8at_192007f_19200EPvS1_
// family 0x0019250 _ZN3per8at_192507C_192507f_19250Ev
// family 0x0019310 _ZN3per8at_193107C_193107f_19310Ev
// family 0x0019590 _ZN3per8at_195907C_195907f_19590EPv
// family 0x00195e0 _ZN3per8at_195e07C_195e07f_195e0EPv
// family 0x0019690 _ZN3per8at_196907C_196907f_19690Ev
// family 0x0019810 _ZN3per8at_198107C_198107f_19810Ev
// family 0x0019b60 _ZN3per8at_19b607C_19b607f_19b60Ev
// family 0x0019bd0 _ZN3per8at_19bd07C_19bd07f_19bd0Ev
// family 0x0019ec0 _ZN3per8at_19ec07f_19ec0Ev
// family 0x0019f10 _ZN3per8at_19f107C_19f107f_19f10Ev
// family 0x001a0d0 _ZN3per8at_1a0d07C_1a0d07f_1a0d0Ev
// family 0x001af80 _ZN3per8at_1af807f_1af80Ev
// family 0x001b010 _ZN3per8at_1b0107C_1b0107f_1b010Ev
// family 0x001b0e0 _ZN3per8at_1b0e07f_1b0e0Ev
// family 0x001b140 _ZN3per8at_1b1407C_1b1407f_1b140Ev
// family 0x001b520 _ZN3per8at_1b5207C_1b5207f_1b520Ev
// family 0x001b620 _ZN3per8at_1b6207f_1b620Ev
// family 0x001bb10 _ZN3per8at_1bb107f_1bb10Ev
// family 0x001bbb0 _ZN3per8at_1bbb07f_1bbb0EPvS1_
// family 0x001bbf0 _ZN3per8at_1bbf07f_1bbf0Ev
// family 0x001bcf0 _ZN3per8at_1bcf07f_1bcf0EPNS0_9C_1bcf0_0E
// family 0x001bd30 _ZN3per8at_1bd307C_1bd307f_1bd30Ev
// family 0x001d510 _ZN3per8at_1d5107f_1d510Ev
// family 0x001d580 _ZN3per8at_1d5807f_1d580Em
// family 0x001d5f0 _ZN3per8at_1d5f07C_1d5f07f_1d5f0Ev
// family 0x001d690 _ZN3per8at_1d6907C_1d6907f_1d690Ev
// family 0x001d8d0 _ZN3per8at_1d8d07C_1d8d07f_1d8d0Ev
// family 0x001d990 _ZN3per8at_1d9907C_1d9907f_1d990Ev
// family 0x001dda0 _ZN3per8at_1dda07C_1dda07f_1dda0Ev
// family 0x001e580 _ZN3per8at_1e5807C_1e5807f_1e580Ev
// family 0x001e630 _ZN3per8at_1e6307C_1e6307f_1e630Ev
// family 0x001e6d0 _ZN3per8at_1e6d07C_1e6d07f_1e6d0Ev
// family 0x001e7d0 _ZN3per8at_1e7d07C_1e7d07f_1e7d0Ev
// family 0x001e8d0 _ZN3per8at_1e8d07C_1e8d07f_1e8d0Ev
// family 0x001f090 _ZN3per8at_1f0907C_1f0907f_1f090EPNS0_9C_1f090_1EPNS0_9C_1f090_2E
// family 0x001f1f0 _ZN3per8at_1f1f07C_1f1f07f_1f1f0Ev
// family 0x001f450 _ZN3per8at_1f4507C_1f4507f_1f450EPNS0_9C_1f450_3EPNS0_9C_1f450_4E
