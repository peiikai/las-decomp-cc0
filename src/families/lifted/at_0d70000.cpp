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
#include "actor/length.h"
#include "actor/owner_new.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_d720e0 {
struct C_d720e0_4;
struct C_d720e0;
struct C_d720e0_1;
struct C_d720e0_2;
struct C_d720e0_3;
struct C_d720e0_4 {
    void sub_07e57e0(void*);
};
struct C_d720e0 {
    void sub_0d721e0(void*, void*, void*, void*, void*, void*);
    void f_d720e0(void* x1, C_d720e0_3* x2, void* x3, void* x4, void* x5, void* x6, void* x7);
    char _0[0x18];
    C_d720e0_4 m18;
};
struct C_d720e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d720e0_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d720e0_1* m20;
    char _28[0x8];
};
struct C_d720e0_3 {
    void* m0;
    void* m8;
};
extern char data_1c1a070;
void C_d720e0::f_d720e0(void* x1, C_d720e0_3* x2, void* x3, void* x4, void* x5, void* x6, void* x7) {
    C_d720e0_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_d720e0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c1a070;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_d720e0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_d720e0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0d721e0(&fr0, x3, x4, x5, x6, x7);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_d721e0 {
struct C_d721e0_4;
struct C_d721e0;
struct C_d721e0_1;
struct C_d721e0_2;
struct C_d721e0_3;
struct C_d721e0_4 {
    void sub_07e57e0(void*);
};
struct C_d721e0 {
    void sub_0d722d0(void*, void*, void*, void*, void*);
    void f_d721e0(void* x1, C_d721e0_3* x2, void* x3, void* x4, void* x5, void* x6);
    char _0[0x18];
    C_d721e0_4 m18;
};
struct C_d721e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d721e0_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d721e0_1* m20;
    char _28[0x8];
};
struct C_d721e0_3 {
    void* m0;
    void* m8;
};
extern char data_1c1a0b8;
void C_d721e0::f_d721e0(void* x1, C_d721e0_3* x2, void* x3, void* x4, void* x5, void* x6) {
    C_d721e0_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_d721e0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c1a0b8;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_d721e0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_d721e0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0d722d0(&fr0, x3, x4, x5, x6);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_d722d0 {
struct C_d722d0_4;
struct C_d722d0;
struct C_d722d0_1;
struct C_d722d0_2;
struct C_d722d0_3;
struct C_d722d0_4 {
    void sub_07e57e0(void*);
};
struct C_d722d0 {
    void sub_0d723b0(void*, void*, void*, void*);
    void f_d722d0(void* x1, C_d722d0_3* x2, void* x3, void* x4, void* x5);
    char _0[0x18];
    C_d722d0_4 m18;
};
struct C_d722d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d722d0_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d722d0_1* m20;
    char _28[0x8];
};
struct C_d722d0_3 {
    void* m0;
    void* m8;
};
extern char data_1c1a100;
void C_d722d0::f_d722d0(void* x1, C_d722d0_3* x2, void* x3, void* x4, void* x5) {
    C_d722d0_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_d722d0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c1a100;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_d722d0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_d722d0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0d723b0(&fr0, x3, x4, x5);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_d728e0 {
struct C_d728e0_4;
struct C_d728e0;
struct C_d728e0_1;
struct C_d728e0_2;
struct C_d728e0_3;
struct C_d728e0_4 {
    void sub_07e57e0(void*);
};
struct C_d728e0 {
    void sub_0d729b0(void*, void*);
    void f_d728e0(void* x1, C_d728e0_3* x2, void* x3);
    char _0[0x18];
    C_d728e0_4 m18;
};
struct C_d728e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d728e0_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
    char _1c[0x4];
    C_d728e0_1* m20;
    char _28[0x8];
};
struct C_d728e0_3 {
    void* m0;
    void* m8;
    unsigned m10;
};
extern char data_1c1a148;
void C_d728e0::f_d728e0(void* x1, C_d728e0_3* x2, void* x3) {
    C_d728e0_1* x0_3p;
    unsigned x10_1;
    void* x8_1;
    void* x9_1;
    C_d728e0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x10_1 = x2->m10;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c1a148;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m18 = x10_1;
    fr0.m20 = (C_d728e0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_d728e0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0d729b0(&fr0, x3);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_d73340 {
struct C_d73340_2;
struct C_d73340;
struct C_d73340_1;
struct C_d73340_2 {
};
struct C_d73340 {
    void f_d73340();
    char _0[0x18];
    Owner* m18;
    char _20[0x60];
    C_d73340_2 m80;
    char _81[0x1f];
    C_d73340_1* ma0;
};
struct C_d73340_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d73340::f_d73340() {
    void* x8_1 = &m80;
    C_d73340_1* x0_1p = ma0;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_1 = m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_d740f0 {
struct C_d740f0_2;
struct C_d740f0;
struct C_d740f0_1;
struct C_d740f0_2 {
};
struct C_d740f0 {
    void f_d740f0();
    char _0[0x18];
    Owner* m18;
    char _20[0x60];
    C_d740f0_2 m80;
    char _81[0x1f];
    C_d740f0_1* ma0;
    char _a8[0x18];
    Owner* mc0;
};
struct C_d740f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d740f0::f_d740f0() {
    Owner* x20_1 = mc0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_d740f0_1* x0_1p = ma0;
    if ((void*)&m80 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_2 = m18;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_d753f0 {
struct C_d753f0_4;
struct C_d753f0;
struct C_d753f0_1;
struct C_d753f0_2;
struct C_d753f0_3;
struct C_d753f0_4 {
    void sub_07e57e0(void*);
};
struct C_d753f0 {
    void f_d753f0(void* x1, C_d753f0_3* x2);
    char _0[0x18];
    C_d753f0_4 m18;
};
struct C_d753f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d753f0_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d753f0_1* m20;
    char _28[0x8];
};
struct C_d753f0_3 {
    void* m0;
    void* m8;
};
extern char data_1c1a268;
void C_d753f0::f_d753f0(void* x1, C_d753f0_3* x2) {
    C_d753f0_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_d753f0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1c1a268;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_d753f0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_d753f0_1* x0_5pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5pe) {
            x0_5pe->v4();
        } else {
            if (x0_5pe) {
                x0_5pe->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    m18.sub_07e57e0(&fr0);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_d75e30 {
struct C_d75e30_2;
struct C_d75e30;
struct C_d75e30_1;
struct C_d75e30_2 {
};
struct C_d75e30 {
    void f_d75e30();
    char _0[0x18];
    Owner* m18;
    char _20[0x60];
    C_d75e30_2 m80;
    char _81[0x1f];
    C_d75e30_1* ma0;
    char _a8[0x10];
    Owner* mb8;
    char _c0[0x8];
    Owner* mc8;
};
struct C_d75e30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d75e30::f_d75e30() {
    Owner* x20_1 = mc8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = mb8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_d75e30_1* x0_1p = ma0;
    if ((void*)&m80 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_3 = m18;
    if (x20_3) {
        x20_3->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_d764d0 {
struct C_d764d0_0;
struct C_d764d0_1;
struct C_d764d0_2;
struct C_d764d0_3;
struct C_d764d0_4;
struct C_d764d0_5;
struct C_d764d0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_d764d0_1 {
    char _0[0x1d19];
    unsigned char m1d19;
};
struct C_d764d0_2 {
    void sub_0901050();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_d764d0_1* m18;
    C_d764d0_0* m20;
};
struct C_d764d0_3 {
    void sub_0ecc6e0();
};
struct C_d764d0_4 {
    unsigned char m0;
};
struct C_d764d0_5 {
    unsigned long m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1b5c568;
extern C_d764d0_3 data_1c971c0;
extern C_d764d0_4 data_1cab1d8;
extern __attribute__((aligned(8))) C_d764d0_5 data_1cb2db8;
void f_d764d0() {
    unsigned long x0_6;
    C_d764d0_0* x19_1;
    C_d764d0_0* x19_2;
    unsigned long x20_1;
    C_d764d0_1* x8_5;
    C_d764d0_2 fr8;
    if (data_1cb2db8.m0 == 0) {
        goto Ld765d4;
    }
Ld764f0:;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n11;
    }
Ld76500:;
    fr8.sub_0901050();
    x8_5 = fr8.m18;
    x19_1 = fr8.m20;
    if (!x19_1) {
        goto Ld76594;
    }
n3:;
    ((Owner*)x19_1)->__add_shared();
    x8_5->m1d19 = 1;
    ((Owner*)x19_1)->__release_shared();
    x19_2 = fr8.m20;
    fr8.m0 = &data_1b5c568;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ld76604;
    }
Ld76570:;
    if (fr8.m10 == 0) {
        goto Ld76580;
    }
Ld76578:;
    fr8.m8->unlock();
Ld76580:;
    return;
Ld76594:;
    x8_5->m1d19 = 1;
    fr8.m0 = &data_1b5c568;
    if (fr8.m10 != 0) {
        goto Ld76578;
    }
    goto Ld76580;
Ld765d4:;
    x0_6 = (unsigned long)::operator new(88);
    {
    auto c11_ = [&]() INLINE {
        ::operator delete((void*)x0_6);
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0901310((unsigned)x0_6);
    c11.on = false;
    }
    x20_1 = data_1cb2db8.m0;
    data_1cb2db8.m0 = x0_6;
    if (x20_1 == 0) {
        goto Ld764f0;
    }
n9:;
    sub_0900a10(x20_1);
    ::operator delete((void*)x20_1);
    goto Ld764f0;
Ld76604:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto Ld76578;
    }
    goto Ld76580;
n11:;
    {
    auto c12_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c12_)> c12{c12_, true};
    data_1c971c0.sub_0ecc6e0();
    c12.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto Ld76500;
}
}

namespace at_d76b60 {
struct C_d76b60;
struct C_d76b60_1;
struct C_d76b60_2;
struct C_d76b60_3;
struct C_d76b60_4;
struct C_d76b60_5;
struct C_d76b60 {
    void f_d76b60(C_d76b60_5* x1);
    void* m0;
    C_d76b60_1* m8;
};
struct C_d76b60_1 {
    void* m0;
    void* m8;
    void* m10;
    C_d76b60_4* m18;
};
struct C_d76b60_2 {
    char _0[0x308];
    void* m308;
    void* m310;
};
struct C_d76b60_3 {
    void* m0;
    C_d76b60_1* m8;
};
struct C_d76b60_4 {
    void* m0;
};
struct C_d76b60_5 {
    C_d76b60_2* m0;
};
void lib_placedv_16(void*, void*) __asm__("placedv:16");
extern char data_1b56f60;
extern __attribute__((aligned(8))) C_d76b60_4 data_1cc6e40;
void C_d76b60::f_d76b60(C_d76b60_5* x1) {
    C_d76b60_1* x0_3;
    C_d76b60_1* x0_9;
    C_d76b60_1* x19_2;
    void* x21_1;
    void* x8_1;
    void* x8_10;
    void* x8_7;
    C_d76b60_2* x9_1;
    C_d76b60_1* x9_5;
    void* x9_9;
    C_d76b60_3 fr0;
    x9_1 = x1->m0;
    x8_1 = x9_1->m308;
    x21_1 = x9_1->m310;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        put<16>(&fr0, x1->m0->m308);
        x8_7 = fr0.m0;
        if (x8_7) {
            x9_5 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            m0 = x8_7;
            m8 = x9_5;
        } else {
            {
            auto c53_ = [&]() INLINE {
                C_d76b60_1* x20_2e = fr0.m8;
                if (x20_2e) {
                    ((Owner*)x20_2e)->__release_shared();
                }
            };
            Guard<decltype(c53_)> c53{c53_, true};
            x0_3 = (C_d76b60_1*)ownerNew(32);
            c53.on = false;
            }
            x0_3->m0 = &data_1b56f60;
            x0_3->m8 = nullptr;
            x8_10 = data_1cc6e40.m0;
            x0_3->m10 = nullptr;
            x0_3->m18 = &data_1cc6e40;
            m0 = (void*)(unsigned long)((char*)&data_1cc6e40 + *(unsigned long*)((char*)x8_10 - 96));
            m8 = x0_3;
            x19_2 = fr0.m8;
            if (x19_2) {
                ((Owner*)x19_2)->__release_shared();
            }
        }
    } else {
        x0_9 = (C_d76b60_1*)ownerNew(32);
        x0_9->m0 = &data_1b56f60;
        x0_9->m8 = nullptr;
        x9_9 = data_1cc6e40.m0;
        x0_9->m10 = nullptr;
        x0_9->m18 = &data_1cc6e40;
        m0 = (void*)(unsigned long)((char*)&data_1cc6e40 + *(unsigned long*)((char*)x9_9 - 96));
        m8 = x0_9;
    }
}
}

namespace at_d77b30 {
struct C_d77b30_0;
struct C_d77b30_2;
struct C_d77b30_1;
struct C_d77b30_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d77b30_2 {
};
struct C_d77b30_1 {
    char _0[0x18];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x60];
    C_d77b30_2 m90;
    char _91[0x1f];
    C_d77b30_0* mb0;
    char _b8[0x18];
    Owner* md0;
};
void f_d77b30(C_d77b30_1* x0) {
    Owner* x20_1 = x0->md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_d77b30_0* x0_1p = x0->mb0;
    if ((void*)&x0->m90 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_2 = x0->m28;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x0->m18;
    if (x20_3) {
        x20_3->__release_shared();
    }
    ::operator delete(x0);
}
}

namespace at_d7c590 {
struct C_d7c590;
struct C_d7c590_1;
struct C_d7c590_2;
struct C_d7c590_3;
struct C_d7c590_4;
struct C_d7c590 {
    void f_d7c590();
    void* m0;
};
struct C_d7c590_1 {
    char _0[0x80];
    unsigned m80;
};
struct C_d7c590_2 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_d7c590_3 {
    void* m0;
    unsigned long m8;
};
struct C_d7c590_4 {
    C_d7c590_1* m0;
};
extern char data_16c4d66;
extern C_d7c590_4 data_1cc1368;
void C_d7c590::f_d7c590() {
    unsigned x0_2;
    C_d7c590_1* x8_4;
    unsigned x9_4;
    unsigned x9_5;
    C_d7c590_2 fr18;
    C_d7c590_3 fr8;
    fr18.m0 = m0;
    fr8.m0 = &data_16c4d66;
    fr8.m8 = 6;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    x8_4 = data_1cc1368.m0;
    x9_4 = x8_4->m80 + x0_2;
    x9_5 = ((int)x9_4 < 9999 ? x9_4 : 9999);
    if ((int)x9_5 <= 0) {
        x9_5 = 0;
    }
    x8_4->m80 = x9_5;
}
}

namespace at_d7ce30 {
struct C_d7ce30_0;
struct C_d7ce30_1;
struct C_d7ce30_2;
struct C_d7ce30_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d7ce30_1* m20;
    char _28[0x8];
};
struct C_d7ce30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d7ce30_2 {
    void* m0;
    void* m8;
};
extern char data_1c1aab8;
void f_d7ce30(void* x0, C_d7ce30_2* x1) {
    C_d7ce30_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c1aab8;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_d7ce30_1*)&fr0;
    fr0.sub_011b350(x0);
    C_d7ce30_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_d7ceb0 {
struct C_d7ceb0_0;
struct C_d7ceb0_1;
struct C_d7ceb0_2;
struct C_d7ceb0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d7ceb0_1* m20;
    char _28[0x8];
};
struct C_d7ceb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d7ceb0_2 {
    void* m0;
    void* m8;
};
extern char data_1c1aa70;
void f_d7ceb0(void* x0, C_d7ceb0_2* x1) {
    C_d7ceb0_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c1aa70;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_d7ceb0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_d7ceb0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_d7cf30 {
struct C_d7cf30_0;
struct C_d7cf30_1;
struct C_d7cf30_2;
struct C_d7cf30_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d7cf30_1* m20;
    char _28[0x8];
};
struct C_d7cf30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d7cf30_2 {
    void* m0;
    void* m8;
};
extern char data_1c1aa28;
void f_d7cf30(void* x0, C_d7cf30_2* x1) {
    C_d7cf30_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c1aa28;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_d7cf30_1*)&fr0;
    fr0.sub_011b350(x0);
    C_d7cf30_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_d7d310 {
struct C_d7d310;
struct C_d7d310_1;
struct C_d7d310 {
    unsigned f_d7d310();
    char _0[0x8];
    C_d7d310_1* m8;
};
struct C_d7d310_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
unsigned C_d7d310::f_d7d310() {
    return m8->m1b8c >> 21 & 1;
}
}

namespace at_d7d560 {
struct C_d7d560;
struct C_d7d560_1;
struct C_d7d560 {
    unsigned long f_d7d560();
    char _0[0x8];
    C_d7d560_1* m8;
};
struct C_d7d560_1 {
    char _0[0x1b39];
    unsigned char m1b39;
};
unsigned long C_d7d560::f_d7d560() {
    return (unsigned long)m8->m1b39;
}
}

namespace at_d7d9d0 {
struct C_d7d9d0_0;
struct C_d7d9d0_1;
struct C_d7d9d0_0 {
    C_d7d9d0_1* m0;
};
struct C_d7d9d0_1 {
    char _0[0x9d];
    unsigned char m9d;
};
extern C_d7d9d0_0 data_1cc1368;
unsigned long f_d7d9d0() {
    return (unsigned long)(data_1cc1368.m0->m9d == 4);
}
}

namespace at_d7da60 {
struct C_d7da60_0;
struct C_d7da60_1;
struct C_d7da60_0 {
    C_d7da60_1* m0;
};
struct C_d7da60_1 {
    char _0[0x9d];
    unsigned char m9d;
};
extern C_d7da60_0 data_1cc1368;
unsigned long f_d7da60() {
    return (unsigned long)(data_1cc1368.m0->m9d == 3);
}
}

namespace at_d7daf0 {
struct C_d7daf0_0;
struct C_d7daf0_1;
struct C_d7daf0_0 {
    C_d7daf0_1* m0;
};
struct C_d7daf0_1 {
    char _0[0x9d];
    unsigned char m9d;
};
extern C_d7daf0_0 data_1cc1368;
unsigned long f_d7daf0() {
    return (unsigned long)(data_1cc1368.m0->m9d == 2);
}
}

namespace at_d7db80 {
struct C_d7db80_0;
struct C_d7db80_1;
struct C_d7db80_0 {
    C_d7db80_1* m0;
};
struct C_d7db80_1 {
    char _0[0x9d];
    unsigned char m9d;
};
extern C_d7db80_0 data_1cc1368;
unsigned long f_d7db80() {
    return (unsigned long)(data_1cc1368.m0->m9d == 1);
}
}

namespace at_d7dc10 {
struct C_d7dc10_0;
struct C_d7dc10_1;
struct C_d7dc10_0 {
    C_d7dc10_1* m0;
};
struct C_d7dc10_1 {
    char _0[0x9d];
    unsigned char m9d;
};
extern C_d7dc10_0 data_1cc1368;
unsigned long f_d7dc10() {
    return (unsigned long)(data_1cc1368.m0->m9d == 0);
}
}

namespace at_d7dca0 {
struct C_d7dca0_0;
struct C_d7dca0_1;
struct C_d7dca0_0 {
    C_d7dca0_1* m0;
};
struct C_d7dca0_1 {
    char _0[0x90];
    unsigned long m90;
};
extern C_d7dca0_0 data_1cc1368;
unsigned f_d7dca0() {
    unsigned long x8_3 = data_1cc1368.m0->m90;
    unsigned long x8_6 = (x8_3 & 0x5555555555555555ul) + (x8_3 >> 1 & 0x5555555555555555ul);
    unsigned long x8_9 = (x8_6 & 0x3333333333333333ul) + (x8_6 >> 2 & 0x3333333333333333ul);
    unsigned long x8_12 = (x8_9 & 0x707070707070707ul) + (x8_9 >> 4 & 0x707070707070707ul);
    unsigned long x8_15 = (x8_12 & 0xf000f000f000ful) + (x8_12 >> 8 & 0xf000f000f000ful);
    unsigned long x8_18 = (x8_15 & 0x1f0000001ful) + (x8_15 >> 16 & 0x1f0000001ful);
    return (unsigned)x8_18 + (unsigned)(x8_18 >> 32) & 3;
}
}

namespace at_d7de90 {
struct C_d7de90;
struct C_d7de90_1;
struct C_d7de90_2;
struct C_d7de90_3;
struct C_d7de90_4;
struct C_d7de90 {
    unsigned f_d7de90();
    void* m0;
};
struct C_d7de90_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_d7de90_2 {
    void* m0;
    unsigned long m8;
};
struct C_d7de90_3 {
    C_d7de90_4* m0;
};
struct C_d7de90_4 {
    char _0[0x84];
    short m84;
};
extern char data_16c4d66;
extern __attribute__((aligned(8))) C_d7de90_3 data_1cc1368;
unsigned C_d7de90::f_d7de90() {
    unsigned x0_2;
    void* x9_1;
    C_d7de90_1 fr18;
    C_d7de90_2 fr8;
    x9_1 = m0;
    fr18.m0 = ((char*)x9_1 + 40);
    fr8.m0 = &data_16c4d66;
    fr8.m8 = 6;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    return (unsigned long)((int)x0_2 <= (int)data_1cc1368.m0->m84);
}
}

namespace at_d7df70 {
struct C_d7df70;
struct C_d7df70_1;
struct C_d7df70_2;
struct C_d7df70_3;
struct C_d7df70_4;
struct C_d7df70 {
    unsigned f_d7df70();
    void* m0;
};
struct C_d7df70_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_d7df70_2 {
    void* m0;
    unsigned long m8;
};
struct C_d7df70_3 {
    C_d7df70_4* m0;
};
struct C_d7df70_4 {
    char _0[0x80];
    unsigned m80;
};
extern char data_16c4d66;
extern __attribute__((aligned(8))) C_d7df70_3 data_1cc1368;
unsigned C_d7df70::f_d7df70() {
    unsigned x0_2;
    void* x9_1;
    C_d7df70_1 fr18;
    C_d7df70_2 fr8;
    x9_1 = m0;
    fr18.m0 = ((char*)x9_1 + 40);
    fr8.m0 = &data_16c4d66;
    fr8.m8 = 6;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    return (unsigned long)((int)data_1cc1368.m0->m80 >= (int)x0_2);
}
}

namespace at_d7ec20 {
struct C_d7ec20;
struct C_d7ec20_1;
struct C_d7ec20_2;
struct C_d7ec20_3;
struct C_d7ec20_4;
struct C_d7ec20_5;
struct C_d7ec20 {
    void sub_0d7faf0(void*);
    void f_d7ec20();
    char _0[0x2b8];
    C_d7ec20_2* m2b8;
    char _2c0[0x8];
    C_d7ec20_3* m2c8;
    char _2d0[0x28];
    C_d7ec20_4* m2f8;
    char _300[0x1b0];
    float m4b0;
    char _4b4[0x2c];
    C_d7ec20_5* m4e0;
    char _4e8[0x8];
    unsigned m4f0;
    unsigned m4f4;
    unsigned m4f8;
};
struct C_d7ec20_1 {
    char _0[0x4];
    float m4;
    char _8[0x8];
};
struct C_d7ec20_2 {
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
    virtual void v20(unsigned, unsigned, float);
};
struct C_d7ec20_3 {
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
struct C_d7ec20_4 {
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
struct C_d7ec20_5 {
    char _0[0xc];
    unsigned mc;
    char _10[0x4];
    unsigned m14;
};
void C_d7ec20::f_d7ec20() {
    C_d7ec20_1 fr0;
    sub_0d7faf0(&fr0);
    float s0_1 = fr0.m4;
    C_d7ec20_2* x0_1 = m2b8;
    m4b0 = s0_1;
    x0_1->v20(0, 1, s0_1);
    C_d7ec20_3* x0_2 = m2c8;
    if (x0_2) {
        x0_2->v21(1);
    }
    C_d7ec20_4* x0_3 = m2f8;
    if (x0_3) {
        x0_3->v21(1);
    }
    C_d7ec20_5* x8_7 = m4e0;
    m4f8 = 0;
    m4f0 = x8_7->mc;
    m4f4 = x8_7->m14;
}
}

namespace at_d7f510 {
struct C_d7f510;
struct C_d7f510_1;
struct C_d7f510_2;
struct C_d7f510_3;
struct C_d7f510_4;
struct C_d7f510_5;
struct C_d7f510 {
    void sub_0d7faf0(void*);
    void sub_0d7fbb0();
    void f_d7f510();
    char _0[0x80];
    C_d7f510_5* m80;
    char _88[0x240];
    C_d7f510_3* m2c8;
    char _2d0[0x28];
    C_d7f510_4* m2f8;
    char _300[0x180];
    V4 m480;
};
struct C_d7f510_1 {
    V4 m0;
};
struct C_d7f510_2 {
    V4 m0;
};
struct C_d7f510_3 {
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
struct C_d7f510_4 {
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
struct C_d7f510_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_d7f510_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_d7f510_1 data_1cc6e10;
void C_d7f510::f_d7f510() {
    C_d7f510_1* x8_6;
    C_d7f510_2 fr0;
    C_d7f510_3* x0_1 = m2c8;
    if (x0_1) {
        x0_1->v21(0);
    }
    C_d7f510_4* x0_2 = m2f8;
    if (x0_2) {
        x0_2->v21(1);
    }
    sub_0d7faf0(&fr0);
    C_d7f510_5* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_6 = &x20_1->mb0;
    } else {
        x8_6 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(fr0.m0, x8_6->m0);
    m480 = vUnit(q0_2);
    if (vGet(vDot(q0_2, q0_2), 0) == 0.0f) {
        sub_0d7fbb0();
    }
}
}

namespace at_d7f610 {
struct C_d7f610_6;
struct C_d7f610;
struct C_d7f610_1;
struct C_d7f610_2;
struct C_d7f610_3;
struct C_d7f610_4;
struct C_d7f610_5;
struct C_d7f610_6 {
    void sub_0d69180() noexcept;
    void sub_0d69920() noexcept;
};
struct C_d7f610 {
    void sub_0d7faf0(void*) noexcept;
    void sub_0d7fbb0() noexcept;
    void f_d7f610() noexcept;
    char _0[0x80];
    C_d7f610_4* m80;
    char _88[0x3f8];
    V4 m480;
    char _490[0x10];
    V4 m4a0;
    char _4b0[0x50];
    C_d7f610_6 m500;
};
struct C_d7f610_1 {
    V4 m0;
};
struct C_d7f610_2 {
    V4 m0;
};
struct C_d7f610_3 {
    V4 m0;
};
struct C_d7f610_4 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_d7f610_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d7f610_5 {
    float m0;
};
extern C_d7f610_1 data_1cc6e10;
extern C_d7f610_5 data_1cc6e88;
void C_d7f610::f_d7f610() noexcept {
    C_d7f610_1* x8_2;
    C_d7f610_1* x8_5;
    C_d7f610_2 fr30;
    C_d7f610_3 fr20;
    sub_0d7faf0(&fr30);
    C_d7f610_4* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q5_1 = fr30.m0;
    V4 q0_2 = vSub(q5_1, x8_2->m0);
    V4 q0_4 = vUnit(q0_2);
    m480 = q0_4;
    if (vGet(vDot(q0_2, q0_2), 0) != 0.0f) {
        V4 q2_5 = vOne(data_1cc6e88.m0);
        C_d7f610_4* x20_2 = m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                x20_2->sub_0fb63e0();
                q2_5 = q2_5;
                q5_1 = q5_1;
                q0_4 = m480;
            }
            x8_5 = &x20_2->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q1_8 = vAdd(x8_5->m0, vMul(vMul(q0_4, vMake(25.0f, 25.0f, 25.0f, 25.0f)), vDup(q2_5, 0)));
        V4 q1_9 = vAdd(m4a0, q1_8);
        fr20.m0 = q1_9;
        if (vGet(vDot(q0_4, vSub(q1_9, q5_1)), 0) > 0.0f) {
            *(void**)((char*)&fr20 + 8) = *(void**)((char*)&fr30 + 8);
            *(void**)&fr20 = *(void**)&fr30;
            m500.sub_0d69920();
            sub_0d7fbb0();
        }
        C_d7f610_4* x0_3 = m80;
        if (x0_3) {
            x0_3->sub_0fb6e00(&fr20);
        }
        m500.sub_0d69180();
    } else {
        sub_0d7fbb0();
    }
}
}

namespace at_d7f790 {
struct C_d7f790;
struct C_d7f790_1;
struct C_d7f790_2;
struct C_d7f790 {
    void f_d7f790();
    char _0[0x2c8];
    C_d7f790_1* m2c8;
    char _2d0[0x28];
    C_d7f790_2* m2f8;
};
struct C_d7f790_1 {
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
struct C_d7f790_2 {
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
void C_d7f790::f_d7f790() {
    C_d7f790_1* x0_1 = m2c8;
    if (x0_1) {
        x0_1->v21(0);
    }
    C_d7f790_2* x0_2 = m2f8;
    if (x0_2) {
        x0_2->v21(0);
        return;
    }
}
}

namespace at_d7f800 {
struct C_d7f800;
struct C_d7f800_1;
struct C_d7f800_2;
struct C_d7f800 {
    void f_d7f800();
    char _0[0x2c8];
    C_d7f800_1* m2c8;
    char _2d0[0x28];
    C_d7f800_2* m2f8;
    char _300[0x1b4];
    float m4b4;
};
struct C_d7f800_1 {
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
struct C_d7f800_2 {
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
void C_d7f800::f_d7f800() {
    C_d7f800_1* x0_1 = m2c8;
    if (x0_1) {
        x0_1->v21(0);
    }
    C_d7f800_2* x0_2 = m2f8;
    if (x0_2) {
        x0_2->v21(0);
    }
    m4b4 = 0.1f;
}
}

namespace at_d7f860 {
struct C_d7f860_6;
struct C_d7f860_5;
struct C_d7f860;
struct C_d7f860_2;
struct C_d7f860_1;
struct C_d7f860_3;
struct C_d7f860_4;
struct C_d7f860_6 {
    void sub_0d69180() noexcept;
};
struct C_d7f860_5 {
    void sub_0d7f930(unsigned) noexcept;
};
struct C_d7f860 {
    void f_d7f860() noexcept;
    char _0[0x80];
    C_d7f860_1* m80;
    char _88[0x288];
    C_d7f860_5 m310;
    char _311[0x18f];
    V4 m4a0;
    char _4b0[0x4];
    float m4b4;
    char _4b8[0x48];
    C_d7f860_6 m500;
};
struct C_d7f860_2 {
    V4 m0;
};
struct C_d7f860_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_d7f860_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d7f860_3 {
    V4 m0;
};
struct C_d7f860_4 {
    float m0;
};
extern C_d7f860_2 data_1cc6e10;
extern C_d7f860_4 data_1cc6e88;
void C_d7f860::f_d7f860() noexcept {
    C_d7f860_1* x0_1;
    C_d7f860_2* x8_2;
    C_d7f860_3 fr0;
    C_d7f860_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_1 = m80;
        x8_2 = &x20_1->mb0;
    } else {
        x0_1 = nullptr;
        x8_2 = &data_1cc6e10;
    }
    fr0.m0 = vAdd(x8_2->m0, m4a0);
    if (x0_1) {
        x0_1->sub_0fb6e00(&fr0);
    }
    m500.sub_0d69180();
    float s0_4 = m4b4 - data_1cc6e88.m0;
    float s0_5 = (s0_4 < 0.0f ? 0.0f : s0_4);
    m4b4 = s0_5;
    if (s0_5 <= 1.1920928955078125e-07f && s0_5 >= -1.1920928955078125e-07f) {
        m310.sub_0d7f930(2);
    }
}
}

namespace at_d7fbb0 {
struct C_d7fbb0_7;
struct C_d7fbb0;
struct C_d7fbb0_1;
struct C_d7fbb0_2;
struct C_d7fbb0_3;
struct C_d7fbb0_4;
struct C_d7fbb0_5;
struct C_d7fbb0_6;
struct C_d7fbb0_7 {
    void sub_0d69380(void*);
};
struct C_d7fbb0 {
    void f_d7fbb0();
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_d7fbb0_1* m2a8;
    char _2b0[0x8];
    C_d7fbb0_2* m2b8;
    char _2c0[0x8];
    C_d7fbb0_4* m2c8;
    char _2d0[0x28];
    C_d7fbb0_5* m2f8;
    char _300[0x1c0];
    void* m4c0;
    Owner* m4c8;
    char _4d0[0x30];
    C_d7fbb0_7 m500;
    char _501[0x7];
    C_d7fbb0_6* m508;
    C_d7fbb0_6* m510;
};
struct C_d7fbb0_1 {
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
struct C_d7fbb0_2 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0xfc];
    C_d7fbb0_3* m140;
};
struct C_d7fbb0_3 {
    void sub_0fb8e20();
};
struct C_d7fbb0_4 {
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
struct C_d7fbb0_5 {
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
struct C_d7fbb0_6 {
    char _0[0x18];
};
void C_d7fbb0::f_d7fbb0() {
    if ((m40 & 1073741847) == 23 && (m2b8->m40 & 1073741847) == 23) {
        C_d7fbb0_1* x0_1 = m2a8;
        bool x8_6 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_6 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
        C_d7fbb0_2* x0_2 = m2b8;
        bool x8_8 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x8_8 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        C_d7fbb0_2* x0_3 = m2b8;
        x0_3->v20(0, 0);
        C_d7fbb0_2* x20_3 = m2b8;
        C_d7fbb0_3* x21_1 = x20_3->m140;
        if (x21_1) {
            x20_3->m140 = nullptr;
            x21_1->sub_0fb8e20();
            ::operator delete(x21_1);
            x20_3->sub_0fb6b70();
        }
        Owner* x0_4 = m4c8;
        m4c0 = nullptr;
        m4c8 = nullptr;
        if (x0_4) {
            x0_4->__release_weak();
        }
        C_d7fbb0_4* x0_5 = m2c8;
        if (x0_5) {
            x0_5->v21(0);
        }
        C_d7fbb0_5* x0_6 = m2f8;
        if (x0_6) {
            x0_6->v21(0);
        }
        C_d7fbb0_6* x20_4 = m508;
        C_d7fbb0_6* x21_2 = m510;
        while (x20_4 != (__typeof__(x20_4))x21_2) {
            m500.sub_0d69380(x20_4);
            x20_4 = x20_4 + 1;
        }
    }
}
}

}
// family 0x0d720e0 _ZN3per9at_d720e08C_d720e08f_d720e0EPvPNS0_10C_d720e0_3ES2_S2_S2_S2_S2_
// family 0x0d721e0 _ZN3per9at_d721e08C_d721e08f_d721e0EPvPNS0_10C_d721e0_3ES2_S2_S2_S2_
// family 0x0d722d0 _ZN3per9at_d722d08C_d722d08f_d722d0EPvPNS0_10C_d722d0_3ES2_S2_S2_
// family 0x0d728e0 _ZN3per9at_d728e08C_d728e08f_d728e0EPvPNS0_10C_d728e0_3ES2_
// family 0x0d73340 _ZN3per9at_d733408C_d733408f_d73340Ev
// family 0x0d740f0 _ZN3per9at_d740f08C_d740f08f_d740f0Ev
// family 0x0d753f0 _ZN3per9at_d753f08C_d753f08f_d753f0EPvPNS0_10C_d753f0_3E
// family 0x0d75e30 _ZN3per9at_d75e308C_d75e308f_d75e30Ev
// family 0x0d764d0 _ZN3per9at_d764d08f_d764d0Ev
// family 0x0d76b60 _ZN3per9at_d76b608C_d76b608f_d76b60EPNS0_10C_d76b60_5E
// family 0x0d77b30 _ZN3per9at_d77b308f_d77b30EPNS0_10C_d77b30_1E
// family 0x0d7c590 _ZN3per9at_d7c5908C_d7c5908f_d7c590Ev
// family 0x0d7ce30 _ZN3per9at_d7ce308f_d7ce30EPvPNS0_10C_d7ce30_2E
// family 0x0d7ceb0 _ZN3per9at_d7ceb08f_d7ceb0EPvPNS0_10C_d7ceb0_2E
// family 0x0d7cf30 _ZN3per9at_d7cf308f_d7cf30EPvPNS0_10C_d7cf30_2E
// family 0x0d7d310 _ZN3per9at_d7d3108C_d7d3108f_d7d310Ev
// family 0x0d7d560 _ZN3per9at_d7d5608C_d7d5608f_d7d560Ev
// family 0x0d7d9d0 _ZN3per9at_d7d9d08f_d7d9d0Ev
// family 0x0d7da60 _ZN3per9at_d7da608f_d7da60Ev
// family 0x0d7daf0 _ZN3per9at_d7daf08f_d7daf0Ev
// family 0x0d7db80 _ZN3per9at_d7db808f_d7db80Ev
// family 0x0d7dc10 _ZN3per9at_d7dc108f_d7dc10Ev
// family 0x0d7dca0 _ZN3per9at_d7dca08f_d7dca0Ev
// family 0x0d7de90 _ZN3per9at_d7de908C_d7de908f_d7de90Ev
// family 0x0d7df70 _ZN3per9at_d7df708C_d7df708f_d7df70Ev
// family 0x0d7ec20 _ZN3per9at_d7ec208C_d7ec208f_d7ec20Ev
// family 0x0d7f510 _ZN3per9at_d7f5108C_d7f5108f_d7f510Ev
// family 0x0d7f610 _ZN3per9at_d7f6108C_d7f6108f_d7f610Ev
// family 0x0d7f790 _ZN3per9at_d7f7908C_d7f7908f_d7f790Ev
// family 0x0d7f800 _ZN3per9at_d7f8008C_d7f8008f_d7f800Ev
// family 0x0d7f860 _ZN3per9at_d7f8608C_d7f8608f_d7f860Ev
// family 0x0d7fbb0 _ZN3per9at_d7fbb08C_d7fbb08f_d7fbb0Ev
