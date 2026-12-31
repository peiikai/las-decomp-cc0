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
#include "actor/single.h"

namespace per {
namespace at_f603a0 {
struct C_f603a0_0;
struct C_f603a0_1;
struct C_f603a0_2;
struct C_f603a0_3;
struct C_f603a0_4;
struct C_f603a0_5;
struct C_f603a0_0 {
    void sub_0f6c4a0(void*);
    char _0[0x2e0];
    C_f603a0_2* m2e0;
};
struct C_f603a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f603a0_5* v9();
};
struct C_f603a0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f603a0_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f603a0_4 {
    void* m0;
    void* m8;
    void* m10;
};
struct C_f603a0_5 {
    char _0[0x18];
    C_f603a0_3* m18;
};
float f_f603a0(void* x0) {
    float s0_1;
    C_f603a0_0* x0_1;
    C_f603a0_1* x0_2;
    unsigned long x20_1;
    unsigned long x20_2;
    C_f603a0_0* x8_1;
    C_f603a0_2* x8_2;
    C_f603a0_3* x8_5;
    C_f603a0_4 fr8;
    x20_1 = 0;
    do {
        x0_1 = *(C_f603a0_0**)((char*)((char*)x0 + 496) + x20_1);
        fr8.m0 = nullptr;
        fr8.m8 = nullptr;
        fr8.m10 = nullptr;
        {
        auto c3_ = [&]() INLINE {
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_1->sub_0f6c4a0(&fr8);
        c3.on = false;
        }
        x8_1 = *(C_f603a0_0**)((char*)((char*)x0 + 496) + x20_1);
        x20_1 = x20_1 + 16;
        x8_2 = x8_1->m2e0;
        x8_2->m58 = x8_2->m58 & 254;
    } while (x20_1 != 1024);
    x20_2 = 0;
    do {
        x0_2 = *(C_f603a0_1**)((char*)((char*)x0 + 1520) + x20_2);
        x8_5 = x0_2->v9()->m18;
        x20_2 = x20_2 + 16;
        x8_5->m58 = x8_5->m58 & 254;
    } while (x20_2 != 1024);
    return s0_1;
}
}

namespace at_f605f0 {
struct C_f605f0_0;
struct C_f605f0_1;
struct C_f605f0_2;
struct C_f605f0_3;
struct C_f605f0_4;
struct C_f605f0_0 {
    char _0[0x5f0];
    C_f605f0_2* m5f0;
};
struct C_f605f0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f605f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f605f0_3* v9();
    char _8[0x98];
    C_f605f0_4* ma0;
};
struct C_f605f0_3 {
    char _0[0x18];
    C_f605f0_1* m18;
};
struct C_f605f0_4 {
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
    virtual void v26(unsigned, unsigned, unsigned long, float);
};
void f_f605f0(unsigned long x0, unsigned p1, unsigned p2, unsigned long x3) {
    unsigned long x1 = p1;
    unsigned long x2 = p2;
    C_f605f0_0* x19_1 = (C_f605f0_0*)(x0 + (((long)(x3 << 32) >> 29) + (long)(int)x2 << 4));
    x19_1->m5f0->ma0->v26((unsigned)x1, (unsigned)x2, x3, (float)(unsigned)x1);
    C_f605f0_1* x8_8 = x19_1->m5f0->v9()->m18;
    x8_8->m58 = x8_8->m58 | 1;
}
}

namespace at_f606e0 {
struct C_f606e0;
struct C_f606e0_1;
struct C_f606e0_2;
struct C_f606e0_3;
struct C_f606e0 {
    void sub_0f60820(void*);
    void f_f606e0(C_f606e0_3* x1, bool p2);
};
struct TC_f606e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f606e0_1 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    unsigned char m20;
};
struct C_f606e0_2 {
    char _0[0x20];
    C_f606e0_1* m20;
    char _28[0x8];
};
struct C_f606e0_3 {
    void* m0;
    Owner* m8;
    void* m10;
};
extern char data_1c2ecc8;
void C_f606e0::f_f606e0(C_f606e0_3* x1, bool p2) {
    C_f606e0_1* x0_2;
    C_f606e0_1* x0_4p;
    Owner* x19_1;
    void* x22_1;
    void* x23_1;
    C_f606e0_2 fr0;
    x23_1 = x1->m10;
    if (x23_1) {
        x22_1 = x1->m0;
        x19_1 = x1->m8;
        if (x19_1) {
            x19_1->__add_shared();
            x23_1 = x1->m10;
        }
        fr0.m20 = nullptr;
        auto cw_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_2 = (C_f606e0_1*)::operator new(40);
        cw.on = false;
        x0_2->m0 = &data_1c2ecc8;
        x0_2->m8 = x22_1;
        x0_2->m10 = x19_1;
        x0_2->m18 = x23_1;
        x0_2->m20 = p2;
        fr0.m20 = x0_2;
        {
        auto c8_ = [&]() INLINE {
            C_f606e0_1* x0_6e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_6e) {
                ((TC_f606e0_1*)x0_6e)->v4();
                return;
            }
            if (x0_6e) {
                ((TC_f606e0_1*)x0_6e)->v5();
            }
        };
        Guard<decltype(c8_)> c8{c8_, true};
        sub_0f60820(&fr0);
        c8.on = false;
        }
        x0_4p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                ((TC_f606e0_1*)x0_4p)->v5();
            }
        } else {
            ((TC_f606e0_1*)x0_4p)->v4();
        }
    }
}
}

namespace at_f60820 {
struct C_f60820_1;
struct C_f60820;
struct C_f60820_2;
struct C_f60820_3;
struct C_f60820_4;
struct C_f60820_5;
struct C_f60820_6;
struct C_f60820_1 {
    C_f60820_4* m0;
    char _8[0x8];
};
struct C_f60820 {
    void f_f60820(C_f60820_3* x1);
    char _0[0x1f0];
    C_f60820_1 m1f0;
};
struct C_f60820_2 {
};
struct C_f60820_3 {
    char _0[0x20];
    C_f60820_5* m20;
};
struct C_f60820_4 {
    char _0[0x2e0];
    C_f60820_6* m2e0;
};
struct C_f60820_5 {
    unsigned sub_0f60890(void*, unsigned, unsigned long);
};
struct C_f60820_6 {
    char _0[0x58];
    unsigned char m58;
};
void C_f60820::f_f60820(C_f60820_3* x1) {
    C_f60820_1* x20_1;
    C_f60820_2* x21_1;
    x21_1 = nullptr;
    x20_1 = &m1f0;
Lf6083c:;
    if ((unsigned long)x20_1->m0->m2e0->m58 >> 0 & 1 && x1->m20->sub_0f60890(x20_1, (unsigned)(unsigned long)x21_1 & 7, (unsigned long)x21_1 >> 3 & 536870911) >> 0 & 1) {
        goto Lf60874;
    }
Lf60864:;
    x21_1 = &(*(C_f60820_2*)((char*)x21_1 + 1));
    x20_1 = x20_1 + 1;
    if ((unsigned long)x21_1 < 64) {
        goto Lf6083c;
    }
Lf60874:;
}
}

namespace at_f60890 {
struct C_f60890_0;
struct C_f60890_1;
struct C_f60890_2;
struct C_f60890_3;
struct C_f60890_4;
struct C_f60890_0 {
    unsigned m0;
};
struct C_f60890_1 {
    unsigned m0;
};
struct C_f60890_2 {
    void* m0;
};
struct C_f60890_3 {
    C_f60890_4* m0;
};
struct C_f60890_4 {
    char _0[0x30];
    void* m30;
};
C_f60890_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_f60890(C_f60890_3* x0, void* x1, unsigned p2, unsigned p3) {
    unsigned frc_; C_f60890_0& frc = *(C_f60890_0*)&frc_;
    unsigned fr8_; C_f60890_1& fr8 = *(C_f60890_1*)&fr8_;
    frc.m0 = p2;
    fr8.m0 = p3;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)x1, (unsigned long)&frc, (unsigned long)&fr8) & 1;
    }
    C_f60890_2* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f60b60 {
struct C_f60b60;
struct C_f60b60_1;
struct C_f60b60_2;
struct C_f60b60 {
    unsigned f_f60b60(C_f60b60_2* x1);
    char _0[0x18];
    void* m18;
    unsigned char m20;
};
struct C_f60b60_1 {
    char _0[0x3d0];
    void* m3d0;
};
struct C_f60b60_2 {
    C_f60b60_1* m0;
};
void sub_0f6cad0(unsigned, unsigned);
unsigned C_f60b60::f_f60b60(C_f60b60_2* x1) {
    void* x9_1 = m18;
    C_f60b60_1* x0_1 = x1->m0;
    if ((void*)x0_1->m3d0 != (void*)x9_1) {
        return 0;
    }
    sub_0f6cad0((unsigned)(unsigned long)x0_1, m20 != 0);
    return 1;
}
}

namespace at_f60bb0 {
struct C_f60bb0;
struct C_f60bb0_1;
struct C_f60bb0_2;
struct C_f60bb0 {
    void sub_0f60820(void*);
    void f_f60bb0(unsigned p1);
};
struct C_f60bb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f60bb0_2 {
    void* m0;
    unsigned char m8;
    char _9[0x17];
    C_f60bb0_1* m20;
    char _28[0x8];
};
extern char data_1c2ed10;
void C_f60bb0::f_f60bb0(unsigned p1) {
    C_f60bb0_1* x0_1p;
    C_f60bb0_2 fr0;
    fr0.m0 = &data_1c2ed10;
    fr0.m8 = p1 & 1;
    fr0.m20 = (C_f60bb0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_f60bb0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0f60820(&fr0);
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

namespace at_f60d20 {
struct C_f60d20;
struct C_f60d20_1;
struct C_f60d20_2;
struct C_f60d20_3;
struct C_f60d20_4;
struct C_f60d20 {
    void f_f60d20(C_f60d20_3* x1);
    unsigned char m0;
};
struct C_f60d20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f60d20_2 {
    void sub_0f6c9f0(unsigned);
    char _0[0x3c8];
    C_f60d20_1* m3c8;
    C_f60d20_4* m3d0;
};
struct C_f60d20_3 {
    C_f60d20_2* m0;
};
struct C_f60d20_4 {
    char _0[0x7c];
    unsigned m7c;
};
void C_f60d20::f_f60d20(C_f60d20_3* x1) {
    C_f60d20_1* x19_1;
    C_f60d20_2* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = x1->m0;
    x19_1 = x8_1->m3c8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    if (x8_1->m3d0->m7c == 16) {
        cw.on = true;
        x1->m0->sub_0f6c9f0(m0);
        cw.on = false;
    }
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_f60e00 {
struct C_f60e00_0;
struct C_f60e00_1;
struct C_f60e00_2;
struct C_f60e00_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f60e00_1 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_f60e00_0* m20;
    char _28[0x8];
};
struct C_f60e00_2 {
    unsigned sub_0cddac0(void*);
};
extern char data_1c2ed58;
unsigned long f_f60e00(void* x0, C_f60e00_2* x1) {
    unsigned x0_2;
    C_f60e00_0* x0_3p;
    C_f60e00_1 fr0;
    fr0.m0 = &data_1c2ed58;
    fr0.m8 = x0;
    fr0.m20 = (C_f60e00_0*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_f60e00_0* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_2 = x1->sub_0cddac0(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    return (unsigned long)(x0_2 & 1);
}
}

namespace at_f614c0 {
struct C_f614c0_0;
struct C_f614c0_1;
struct C_f614c0_2;
struct C_f614c0_3;
struct C_f614c0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_f614c0_1 {
    void* m0;
};
struct C_f614c0_2 {
    C_f614c0_3* m0;
};
struct C_f614c0_3 {
    char _0[0x30];
    void* m30;
};
C_f614c0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_f614c0(C_f614c0_2* x0, void* x1, unsigned p2) {
    unsigned char frc_; C_f614c0_0& frc = *(C_f614c0_0*)&frc_;
    frc.m0 = p2;
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)x1, (unsigned long)&frc);
        return;
    }
    C_f614c0_1* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_f61650 {
struct C_f61650;
struct C_f61650_1;
struct C_f61650_2;
struct C_f61650_3;
struct C_f61650 {
    void sub_0f60820(void*);
    unsigned f_f61650(void* x1);
};
struct C_f61650_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f61650_2 {
    unsigned m0;
};
struct C_f61650_3 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_f61650_1* m20;
    char _28[0x8];
};
extern char data_1c2eda0;
unsigned C_f61650::f_f61650(void* x1) {
    C_f61650_1* x0_1p;
    unsigned fre4_; C_f61650_2& fre4 = *(C_f61650_2*)&fre4_;
    C_f61650_3 fr0;
    fr0.m0 = &data_1c2eda0;
    fre4.m0 = 0;
    fr0.m8 = &fre4;
    fr0.m10 = x1;
    fr0.m20 = (C_f61650_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_f61650_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0f60820(&fr0);
    c3.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    return fre4.m0;
}
}

namespace at_f61790 {
struct C_f61790;
struct C_f61790_1;
struct C_f61790_2;
struct C_f61790_3;
struct C_f61790_4;
struct C_f61790_5;
struct C_f61790_6;
struct C_f61790_7;
struct C_f61790 {
    unsigned f_f61790(C_f61790_2* x1, C_f61790_3* x2, C_f61790_4* x3);
    char _0[0x8];
    C_f61790_1* m8;
    C_f61790_5* m10;
};
struct C_f61790_1 {
    unsigned m0;
};
struct C_f61790_2 {
    C_f61790_6* m0;
};
struct C_f61790_3 {
    unsigned m0;
};
struct C_f61790_4 {
    unsigned m0;
};
struct C_f61790_5 {
    char _0[0x1598];
    C_f61790_7* m1598;
};
struct C_f61790_6 {
    char _0[0x3c8];
    Owner* m3c8;
};
struct C_f61790_7 {
    unsigned sub_0cd81e0(unsigned);
};
unsigned C_f61790::f_f61790(C_f61790_2* x1, C_f61790_3* x2, C_f61790_4* x3) {
    unsigned x8_1 = x2->m0;
    unsigned x9_1 = x3->m0;
    Owner* x19_1 = x1->m0->m3c8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if ((m10->m1598->sub_0cd81e0(x8_1 + (x9_1 << 3)) & 255) != 1) {
        C_f61790_1* x8_3 = m8;
        x8_3->m0 = x8_3->m0 + 1;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    return 0;
}
}

namespace at_f618f0 {
struct C_f618f0_2;
struct C_f618f0;
struct C_f618f0_1;
struct C_f618f0_3;
struct C_f618f0_4;
struct C_f618f0_2 {
    C_f618f0_3* m0;
    char _8[0x8];
};
struct C_f618f0 {
    void f_f618f0(unsigned p1, C_f618f0_4* x2);
    char _0[0x1f0];
    C_f618f0_2 m1f0;
};
struct C_f618f0_1 {
};
struct C_f618f0_3 {
    void sub_0f6cbe0(unsigned);
    char _0[0x3d0];
    void* m3d0;
};
struct C_f618f0_4 {
    unsigned sub_0cdb2d0(unsigned, unsigned);
};
void C_f618f0::f_f618f0(unsigned p1, C_f618f0_4* x2) {
    C_f618f0_1* x21_1 = nullptr;
    C_f618f0_2* x23_1 = &m1f0;
    do {
        C_f618f0_3* x22_1 = x23_1->m0;
        if (x22_1->m3d0) {
            unsigned t1 = x2->sub_0cdb2d0((unsigned)(unsigned long)x21_1, p1);
            unsigned x1_2 = 1;
            if ((t1 & 255) != 0 && (t1 & 255) != 9) {
                x1_2 = 0;
            }
            x22_1->sub_0f6cbe0(x1_2);
        }
        x21_1 = &(*(C_f618f0_1*)((char*)x21_1 + 1));
        x23_1 = x23_1 + 1;
    } while ((unsigned long)x21_1 != 64);
}
}

namespace at_f61980 {
struct C_f61980;
struct C_f61980_1;
struct C_f61980_2;
struct C_f61980_3;
struct C_f61980_4;
struct C_f61980_5;
struct C_f61980_6;
struct C_f61980_7;
struct C_f61980_8;
struct C_f61980_9;
struct C_f61980_10;
struct C_f61980_11;
struct C_f61980_12;
struct C_f61980_13;
struct C_f61980_14;
struct C_f61980_15;
struct C_f61980_16;
struct C_f61980_17;
struct C_f61980_18;
struct C_f61980_19;
struct C_f61980_20;
struct C_f61980_21;
struct C_f61980_22;
struct C_f61980_23;
struct C_f61980_24;
struct C_f61980_25;
struct C_f61980_26;
struct C_f61980_27;
struct C_f61980_28;
struct C_f61980_29;
struct C_f61980_30;
struct C_f61980_31;
struct C_f61980_32;
struct C_f61980_33;
struct C_f61980_34;
struct C_f61980_35;
struct C_f61980_36;
struct C_f61980_37;
struct C_f61980_38;
struct C_f61980_39;
struct C_f61980_40;
struct C_f61980_41;
struct C_f61980_42;
struct C_f61980_43;
struct C_f61980_44;
struct C_f61980_45;
struct C_f61980_46;
struct C_f61980_47;
struct C_f61980_48;
struct C_f61980_49;
struct C_f61980_50;
struct C_f61980_51;
struct C_f61980_52;
struct C_f61980_53;
struct C_f61980_54;
struct C_f61980_55;
struct C_f61980_56;
struct C_f61980_57;
struct C_f61980_58;
struct C_f61980_59;
struct C_f61980_60;
struct C_f61980_61;
struct C_f61980_62;
struct C_f61980_63;
struct C_f61980_64;
struct C_f61980 {
    float f_f61980();
    char _0[0x1f0];
    C_f61980_1* m1f0;
    char _1f8[0x8];
    C_f61980_2* m200;
    char _208[0x8];
    C_f61980_3* m210;
    char _218[0x8];
    C_f61980_4* m220;
    char _228[0x8];
    C_f61980_5* m230;
    char _238[0x8];
    C_f61980_6* m240;
    char _248[0x8];
    C_f61980_7* m250;
    char _258[0x8];
    C_f61980_8* m260;
    char _268[0x8];
    C_f61980_9* m270;
    char _278[0x8];
    C_f61980_10* m280;
    char _288[0x8];
    C_f61980_11* m290;
    char _298[0x8];
    C_f61980_12* m2a0;
    char _2a8[0x8];
    C_f61980_13* m2b0;
    char _2b8[0x8];
    C_f61980_14* m2c0;
    char _2c8[0x8];
    C_f61980_15* m2d0;
    char _2d8[0x8];
    C_f61980_16* m2e0;
    char _2e8[0x8];
    C_f61980_17* m2f0;
    char _2f8[0x8];
    C_f61980_18* m300;
    char _308[0x8];
    C_f61980_19* m310;
    char _318[0x8];
    C_f61980_20* m320;
    char _328[0x8];
    C_f61980_21* m330;
    char _338[0x8];
    C_f61980_22* m340;
    char _348[0x8];
    C_f61980_23* m350;
    char _358[0x8];
    C_f61980_24* m360;
    char _368[0x8];
    C_f61980_25* m370;
    char _378[0x8];
    C_f61980_26* m380;
    char _388[0x8];
    C_f61980_27* m390;
    char _398[0x8];
    C_f61980_28* m3a0;
    char _3a8[0x8];
    C_f61980_29* m3b0;
    char _3b8[0x8];
    C_f61980_30* m3c0;
    char _3c8[0x8];
    C_f61980_31* m3d0;
    char _3d8[0x8];
    C_f61980_32* m3e0;
    char _3e8[0x8];
    C_f61980_33* m3f0;
    char _3f8[0x8];
    C_f61980_34* m400;
    char _408[0x8];
    C_f61980_35* m410;
    char _418[0x8];
    C_f61980_36* m420;
    char _428[0x8];
    C_f61980_37* m430;
    char _438[0x8];
    C_f61980_38* m440;
    char _448[0x8];
    C_f61980_39* m450;
    char _458[0x8];
    C_f61980_40* m460;
    char _468[0x8];
    C_f61980_41* m470;
    char _478[0x8];
    C_f61980_42* m480;
    char _488[0x8];
    C_f61980_43* m490;
    char _498[0x8];
    C_f61980_44* m4a0;
    char _4a8[0x8];
    C_f61980_45* m4b0;
    char _4b8[0x8];
    C_f61980_46* m4c0;
    char _4c8[0x8];
    C_f61980_47* m4d0;
    char _4d8[0x8];
    C_f61980_48* m4e0;
    char _4e8[0x8];
    C_f61980_49* m4f0;
    char _4f8[0x8];
    C_f61980_50* m500;
    char _508[0x8];
    C_f61980_51* m510;
    char _518[0x8];
    C_f61980_52* m520;
    char _528[0x8];
    C_f61980_53* m530;
    char _538[0x8];
    C_f61980_54* m540;
    char _548[0x8];
    C_f61980_55* m550;
    char _558[0x8];
    C_f61980_56* m560;
    char _568[0x8];
    C_f61980_57* m570;
    char _578[0x8];
    C_f61980_58* m580;
    char _588[0x8];
    C_f61980_59* m590;
    char _598[0x8];
    C_f61980_60* m5a0;
    char _5a8[0x8];
    C_f61980_61* m5b0;
    char _5b8[0x8];
    C_f61980_62* m5c0;
    char _5c8[0x8];
    C_f61980_63* m5d0;
    char _5d8[0x8];
    C_f61980_64* m5e0;
};
struct C_f61980_1 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_2 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_3 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_4 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_5 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_6 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_7 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_8 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_9 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_10 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_11 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_12 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_13 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_14 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_15 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_16 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_17 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_18 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_19 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_20 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_21 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_22 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_23 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_24 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_25 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_26 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_27 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_28 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_29 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_30 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_31 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_32 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_33 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_34 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_35 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_36 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_37 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_38 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_39 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_40 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_41 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_42 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_43 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_44 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_45 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_46 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_47 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_48 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_49 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_50 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_51 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_52 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_53 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_54 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_55 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_56 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_57 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_58 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_59 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_60 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_61 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_62 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_63 {
    void sub_0f6cbe0(unsigned);
};
struct C_f61980_64 {
    float sub_0f6cbe0(unsigned);
};
float C_f61980::f_f61980() {
    m1f0->sub_0f6cbe0(1);
    m200->sub_0f6cbe0(1);
    m210->sub_0f6cbe0(1);
    m220->sub_0f6cbe0(1);
    m230->sub_0f6cbe0(1);
    m240->sub_0f6cbe0(1);
    m250->sub_0f6cbe0(1);
    m260->sub_0f6cbe0(1);
    m270->sub_0f6cbe0(1);
    m280->sub_0f6cbe0(1);
    m290->sub_0f6cbe0(1);
    m2a0->sub_0f6cbe0(1);
    m2b0->sub_0f6cbe0(1);
    m2c0->sub_0f6cbe0(1);
    m2d0->sub_0f6cbe0(1);
    m2e0->sub_0f6cbe0(1);
    m2f0->sub_0f6cbe0(1);
    m300->sub_0f6cbe0(1);
    m310->sub_0f6cbe0(1);
    m320->sub_0f6cbe0(1);
    m330->sub_0f6cbe0(1);
    m340->sub_0f6cbe0(1);
    m350->sub_0f6cbe0(1);
    m360->sub_0f6cbe0(1);
    m370->sub_0f6cbe0(1);
    m380->sub_0f6cbe0(1);
    m390->sub_0f6cbe0(1);
    m3a0->sub_0f6cbe0(1);
    m3b0->sub_0f6cbe0(1);
    m3c0->sub_0f6cbe0(1);
    m3d0->sub_0f6cbe0(1);
    m3e0->sub_0f6cbe0(1);
    m3f0->sub_0f6cbe0(1);
    m400->sub_0f6cbe0(1);
    m410->sub_0f6cbe0(1);
    m420->sub_0f6cbe0(1);
    m430->sub_0f6cbe0(1);
    m440->sub_0f6cbe0(1);
    m450->sub_0f6cbe0(1);
    m460->sub_0f6cbe0(1);
    m470->sub_0f6cbe0(1);
    m480->sub_0f6cbe0(1);
    m490->sub_0f6cbe0(1);
    m4a0->sub_0f6cbe0(1);
    m4b0->sub_0f6cbe0(1);
    m4c0->sub_0f6cbe0(1);
    m4d0->sub_0f6cbe0(1);
    m4e0->sub_0f6cbe0(1);
    m4f0->sub_0f6cbe0(1);
    m500->sub_0f6cbe0(1);
    m510->sub_0f6cbe0(1);
    m520->sub_0f6cbe0(1);
    m530->sub_0f6cbe0(1);
    m540->sub_0f6cbe0(1);
    m550->sub_0f6cbe0(1);
    m560->sub_0f6cbe0(1);
    m570->sub_0f6cbe0(1);
    m580->sub_0f6cbe0(1);
    m590->sub_0f6cbe0(1);
    m5a0->sub_0f6cbe0(1);
    m5b0->sub_0f6cbe0(1);
    m5c0->sub_0f6cbe0(1);
    m5d0->sub_0f6cbe0(1);
    return m5e0->sub_0f6cbe0(1);
}
}

namespace at_f62590 {
struct C_f62590_2;
struct C_f62590_3;
struct C_f62590_4;
struct C_f62590_5;
struct C_f62590_6;
struct C_f62590_7;
struct C_f62590_8;
struct C_f62590;
struct C_f62590_1;
struct C_f62590_9;
struct C_f62590_2 {
    void sub_0f62780();
};
struct C_f62590_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f62590_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f62590_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f62590_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f62590_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f62590_8 {
    void sub_0f6fbd0();
};
struct C_f62590 {
    void sub_0f62690(unsigned);
    void sub_0f627e0();
    void sub_0f62820();
    void f_f62590();
    char _0[0x90];
    C_f62590_3 m90;
    char _98[0x798];
    C_f62590_4 m830;
    char _838[0x798];
    C_f62590_5 mfd0;
    char _fd8[0x798];
    C_f62590_6 m1770;
    char _1778[0x798];
    C_f62590_7 m1f10;
    char _1f18[0x9f0];
    C_f62590_8 m2908;
    char _2909[0x154f];
    C_f62590_2 m3e58;
    char _3e59[0xf];
    C_f62590_1* m3e68;
    char _3e70[0x44];
    unsigned char m3eb4;
    unsigned char m3eb5;
};
struct C_f62590_1 {
    unsigned sub_114c910();
    C_f62590_9* m0;
    char _8[0x18];
    float m20;
};
struct C_f62590_9 {
    char _0[0xd0];
    void* md0;
};
void C_f62590::f_f62590() {
    C_f62590_1* x0_1 = m3e68;
    if (x0_1 && x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_f62590_2* x20_1 = &m3e58;
        unsigned x1_1 = m3eb5;
        sub_0f62690(x1_1);
        C_f62590_1* x0_4 = m3e68;
        void* x8_5 = x0_4->m0->md0;
        ((void (*)(unsigned long, float))x8_5)((unsigned long)x0_4, 0.0f);
        x20_1->sub_0f62780();
        if (m3eb4 != 0) {
            sub_0f627e0();
        } else {
            sub_0f62820();
        }
    }
    itself(m90).v5();
    itself(m830).v5();
    itself(mfd0).v5();
    itself(m1770).v5();
    itself(m1f10).v5();
    m2908.sub_0f6fbd0();
}
}

namespace at_f627e0 {
struct C_f627e0_1;
struct C_f627e0_2;
struct C_f627e0;
struct C_f627e0_1 {
};
struct C_f627e0_2 {
};
struct C_f627e0 {
    void sub_0f62900(void*);
    void f_f627e0();
    char _0[0x830];
    C_f627e0_1 m830;
    char _831[0x79f];
    C_f627e0_2 mfd0;
    char _fd1[0x2e4f];
    void* m3e20;
};
void C_f627e0::f_f627e0() {
    sub_0f62900(&m830);
    sub_0f62900(m3e20);
    sub_0f62900(&mfd0);
}
}

namespace at_f62820 {
struct C_f62820_1;
struct C_f62820_2;
struct C_f62820;
struct C_f62820_3;
struct C_f62820_1 {
    void sub_0f62850();
};
struct C_f62820_2 {
    void sub_0f62850();
};
struct C_f62820 {
    void f_f62820();
    char _0[0x830];
    C_f62820_1 m830;
    char _831[0x79f];
    C_f62820_2 mfd0;
    char _fd1[0x2e4f];
    C_f62820_3* m3e20;
};
struct C_f62820_3 {
    void sub_0f62850();
};
void C_f62820::f_f62820() {
    m830.sub_0f62850();
    m3e20->sub_0f62850();
    mfd0.sub_0f62850();
}
}

namespace at_f62850 {
struct C_f62850_1;
struct C_f62850;
struct C_f62850_2;
struct C_f62850_3;
struct C_f62850_4;
struct C_f62850_1 {
    void* m0;
    char _8[0x30];
    C_f62850_2* m38;
    char _40[0x18];
};
struct C_f62850 {
    void sub_0f65be0();
    void f_f62850();
    char _0[0x250];
    C_f62850_1 m250;
    char _2a8[0x4ec];
    unsigned m794;
};
struct C_f62850_2 {
    char _0[0xe8];
    C_f62850_3* me8;
    char _f0[0x10];
    C_f62850_4* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f62850_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f62850_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
void C_f62850::f_f62850() {
    sub_0f65be0();
    unsigned x8_1 = m794;
    unsigned long x20_1 = 0;
    C_f62850_1* x21_1 = &m250;
    while ((long)x20_1 < (long)(int)x8_1) {
        if (x21_1->m0) {
            C_f62850_2* x22_1 = x21_1[-1].m38;
            C_f62850_3* x0_1 = x22_1->me8;
            x22_1->m230 = 0;
            x0_1->v4(0);
            x22_1->m100->v4(1);
            x22_1->m100->v24(1.0f);
            x8_1 = m794;
        }
        x20_1 = x20_1 + 1;
        x21_1 = x21_1 + 1;
    }
}
}

namespace at_f62900 {
struct C_f62900;
struct C_f62900_1;
struct C_f62900_2;
struct C_f62900_5;
struct C_f62900_3;
struct C_f62900_4;
struct C_f62900 {
    void f_f62900(C_f62900_4* x1);
    char _0[0x3eb6];
    unsigned char m3eb6;
    unsigned char m3eb7;
};
struct C_f62900_1 {
    void sub_0cd83c0(void*, unsigned, unsigned long);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f62900_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f62900_5 {
};
struct C_f62900_3 {
    char _0[0x8];
    C_f62900_5 m8;
};
struct C_f62900_4 {
    void sub_0f62850();
    void sub_0f62b40(void*, unsigned);
    void sub_0f65be0();
    char _0[0x790];
    unsigned m790;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_f62900::f_f62900(C_f62900_4* x1) {
    void* x20_2;
    Owner* x21_1;
    Owner* x21_2;
    unsigned long x22_2;
    void* x8_7;
    if (m3eb6 != 0 && x1->m790 == 0 || m3eb7 != 0 && x1->m790 == 1) {
        x1->sub_0f62850();
        return;
    }
    x1->sub_0f65be0();
    x22_2 = 0;
    x20_2 = &((C_f62900_3*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m8;
    C_f62900_1 fr18;
    C_f62900_2 fr0;
    do {
        fr18.sub_0cd83c0(x20_2, (unsigned)x22_2 & 7, x22_2 >> 3);
        x8_7 = fr18.m10;
        if (x8_7) {
            x21_1 = fr18.m8;
            fr0.m0 = fr18.m0;
            fr0.m8 = x21_1;
            if (x21_1) {
                x21_1->__add_shared();
            }
            fr0.m10 = x8_7;
            {
            auto c8_ = [&]() INLINE {
                if (x21_1) {
                    x21_1->__release_shared();
                }
                Owner* x20_3e = fr18.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c8_)> c8{c8_, true};
            x1->sub_0f62b40(&fr0, 0);
            c8.on = false;
            }
            if (x21_1) {
                x21_1->__release_shared();
            }
        }
        x21_2 = fr18.m8;
        if (x21_2) {
            x21_2->__release_shared();
        }
        x22_2 = x22_2 + 1;
    } while (x22_2 < 64);
}
}

namespace at_f63190 {
struct C_f63190_3;
struct C_f63190_2;
struct C_f63190;
struct C_f63190_1;
struct C_f63190_3 {
};
struct C_f63190_2 {
};
struct C_f63190 {
    void sub_0f631f0();
    void f_f63190(unsigned p1);
    char _0[0x26b0];
    C_f63190_2 m26b0;
    char _26b1[0x257];
    C_f63190_3 m2908;
    char _2909[0x14f7];
    unsigned m3e00;
};
struct C_f63190_1 {
    void sub_0f70090(void*, unsigned);
};
void C_f63190::f_f63190(unsigned p1) {
    C_f63190_1* ad0 = (C_f63190_1*)&m2908;
    unsigned x20_1 = m3e00;
    ad0->sub_0f70090(&m26b0, p1);
    if (x20_1 == m3e00) {
        return;
    }
    sub_0f631f0();
}
}

namespace at_f636b0 {
struct C_f636b0_5;
struct C_f636b0_6;
struct C_f636b0_3;
struct C_f636b0_4;
struct C_f636b0;
struct C_f636b0_1;
struct C_f636b0_2;
struct C_f636b0_7;
struct C_f636b0_8;
struct C_f636b0_5 {
};
struct C_f636b0_6 {
    void sub_0f63830(void*, void*);
};
struct C_f636b0_3 {
    void sub_0f62850();
};
struct C_f636b0_4 {
    void sub_0f62850();
};
struct C_f636b0 {
    void sub_0f62900(void*);
    void sub_0f62ff0();
    void f_f636b0();
    char _0[0xfd0];
    C_f636b0_3 mfd0;
    char _fd1[0xf3f];
    C_f636b0_4 m1f10;
    char _1f11[0x1f17];
    C_f636b0_5 m3e28;
    char _3e29[0xf];
    C_f636b0_1* m3e38;
    char _3e40[0x10];
    C_f636b0_2* m3e50;
    C_f636b0_6 m3e58;
    char _3e59[0x5b];
    unsigned char m3eb4;
};
struct C_f636b0_1 {
    C_f636b0_7* m0;
};
struct C_f636b0_2 {
    C_f636b0_8* m0;
};
struct C_f636b0_7 {
    char _0[0x20];
    void* m20;
    char _28[0x98];
    void* mc0;
};
struct C_f636b0_8 {
    char _0[0x20];
    void* m20;
};
void C_f636b0::f_f636b0() {
    sub_0f62ff0();
    C_f636b0_1* x0_1 = m3e38;
    void* x20_1 = &m3e28;
    void* x8_3 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_3)((unsigned long)x0_1, 1);
    C_f636b0_2* x0_2 = m3e50;
    void* x8_5 = x0_2->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_5)((unsigned long)x0_2, 0);
    C_f636b0_1* x0_3 = m3e38;
    void* x8_7 = x0_3->m0->mc0;
    ((void (*)(unsigned long, float))x8_7)((unsigned long)x0_3, 1.0f);
    C_f636b0_1* x2_1 = m3e38;
    m3e58.sub_0f63830(x20_1, x2_1);
    if (m3eb4 != 0) {
        sub_0f62900(&mfd0);
        sub_0f62900(&m1f10);
        return;
    }
    mfd0.sub_0f62850();
    m1f10.sub_0f62850();
}
}

namespace at_f63770 {
struct C_f63770_5;
struct C_f63770_6;
struct C_f63770_3;
struct C_f63770_4;
struct C_f63770;
struct C_f63770_1;
struct C_f63770_2;
struct C_f63770_7;
struct C_f63770_8;
struct C_f63770_5 {
};
struct C_f63770_6 {
    void sub_0f63830(void*, void*);
};
struct C_f63770_3 {
    void sub_0f62850();
};
struct C_f63770_4 {
    void sub_0f62850();
};
struct C_f63770 {
    void sub_0f62900(void*);
    void sub_0f62ff0();
    void f_f63770();
    char _0[0x830];
    C_f63770_3 m830;
    char _831[0xf3f];
    C_f63770_4 m1770;
    char _1771[0x26c7];
    C_f63770_1* m3e38;
    C_f63770_5 m3e40;
    char _3e41[0xf];
    C_f63770_2* m3e50;
    C_f63770_6 m3e58;
    char _3e59[0x5b];
    unsigned char m3eb4;
};
struct C_f63770_1 {
    C_f63770_7* m0;
};
struct C_f63770_2 {
    C_f63770_8* m0;
};
struct C_f63770_7 {
    char _0[0x20];
    void* m20;
};
struct C_f63770_8 {
    char _0[0x20];
    void* m20;
    char _28[0x98];
    void* mc0;
};
void C_f63770::f_f63770() {
    sub_0f62ff0();
    C_f63770_1* x0_1 = m3e38;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f63770_2* x0_2 = m3e50;
    void* x20_1 = &m3e40;
    void* x8_5 = x0_2->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_5)((unsigned long)x0_2, 1);
    C_f63770_2* x0_3 = m3e50;
    void* x8_7 = x0_3->m0->mc0;
    ((void (*)(unsigned long, float))x8_7)((unsigned long)x0_3, 1.0f);
    C_f63770_2* x2_1 = m3e50;
    m3e58.sub_0f63830(x20_1, x2_1);
    if (m3eb4 != 0) {
        sub_0f62900(&m830);
        sub_0f62900(&m1770);
        return;
    }
    m830.sub_0f62850();
    m1770.sub_0f62850();
}
}

namespace at_f63c90 {
struct C_f63c90;
struct C_f63c90_1;
struct C_f63c90 {
    void sub_0f62ff0();
    void sub_0f63190(unsigned);
    void f_f63c90(unsigned p1);
    char _0[0x3eac];
    int m3eac;
    unsigned m3eb0;
};
struct C_f63c90_1 {
};
void C_f63c90::f_f63c90(unsigned p1) {
    unsigned long x8_1 = (long)m3eac;
    if ((int)x8_1 >= 1) {
        C_f63c90_1* x9_1 = nullptr;
        do {
            if (*(unsigned*)((char*)((char*)this + 10428) + ((unsigned long)x9_1 << 2)) != p1) {
                x9_1 = &(*(C_f63c90_1*)((char*)x9_1 + 1));
                if ((long)(unsigned long)x9_1 < (long)x8_1) {
                    continue;
                }
            } else {
                break;
            }
            sub_0f62ff0();
            sub_0f63190(p1);
            return;
        } while (1);
        m3eb0 = (unsigned)(unsigned long)x9_1;
    }
    sub_0f62ff0();
    sub_0f63190(p1);
}
}

namespace at_f63ea0 {
struct C_f63ea0 {
    void sub_0f63f10(unsigned);
    void f_f63ea0();
};
void C_f63ea0::f_f63ea0() {
    sub_0f63f10(0);
    sub_0f63f10(1);
    sub_0f63f10(2);
    sub_0f63f10(3);
    sub_0f63f10(4);
    sub_0f63f10(5);
    sub_0f63f10(6);
}
}

namespace at_f63f90 {
struct C_f63f90_0;
struct C_f63f90_1;
struct C_f63f90_2;
struct C_f63f90_0 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f63f90_1 {
    bool sub_0f66790(void*, void*, void*);
};
struct C_f63f90_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
bool f_f63f90(C_f63f90_1* p0, void* x1, void* x2, C_f63f90_2* x3) {
    C_f63f90_0 fr8;
    Owner* x19_1 = x3->m8;
    fr8.m0 = x3->m0;
    fr8.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr8.m10 = x3->m10;
    bool x20_1 = p0->sub_0f66790(x1, x2, &fr8);
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_f64910 {
struct C_f64910;
struct C_f64910_1;
struct C_f64910_2;
struct C_f64910_3;
struct C_f64910_4;
struct C_f64910_5;
struct C_f64910_6;
struct C_f64910_7;
struct C_f64910_8;
struct C_f64910_9;
struct C_f64910_10;
struct C_f64910_11;
struct C_f64910_12;
struct C_f64910_13;
struct C_f64910_14;
struct C_f64910_15;
struct C_f64910_16;
struct C_f64910_17;
struct C_f64910_18;
struct C_f64910_19;
struct C_f64910_20;
struct C_f64910_21;
struct C_f64910_22;
struct C_f64910_23;
struct C_f64910_24;
struct C_f64910_25;
struct C_f64910_26;
struct C_f64910_27;
struct C_f64910_28;
struct C_f64910_29;
struct C_f64910_30;
struct C_f64910_31;
struct C_f64910_32;
struct C_f64910 {
    void f_f64910();
    char _0[0x210];
    C_f64910_1* m210;
    char _218[0x8];
    C_f64910_2* m220;
    char _228[0x40];
    C_f64910_3* m268;
    char _270[0x8];
    C_f64910_4* m278;
    char _280[0x40];
    C_f64910_5* m2c0;
    char _2c8[0x8];
    C_f64910_6* m2d0;
    char _2d8[0x40];
    C_f64910_7* m318;
    char _320[0x8];
    C_f64910_8* m328;
    char _330[0x40];
    C_f64910_9* m370;
    char _378[0x8];
    C_f64910_10* m380;
    char _388[0x40];
    C_f64910_11* m3c8;
    char _3d0[0x8];
    C_f64910_12* m3d8;
    char _3e0[0x40];
    C_f64910_13* m420;
    char _428[0x8];
    C_f64910_14* m430;
    char _438[0x40];
    C_f64910_15* m478;
    char _480[0x8];
    C_f64910_16* m488;
    char _490[0x40];
    C_f64910_17* m4d0;
    char _4d8[0x8];
    C_f64910_18* m4e0;
    char _4e8[0x40];
    C_f64910_19* m528;
    char _530[0x8];
    C_f64910_20* m538;
    char _540[0x40];
    C_f64910_21* m580;
    char _588[0x8];
    C_f64910_22* m590;
    char _598[0x40];
    C_f64910_23* m5d8;
    char _5e0[0x8];
    C_f64910_24* m5e8;
    char _5f0[0x40];
    C_f64910_25* m630;
    char _638[0x8];
    C_f64910_26* m640;
    char _648[0x40];
    C_f64910_27* m688;
    char _690[0x8];
    C_f64910_28* m698;
    char _6a0[0x40];
    C_f64910_29* m6e0;
    char _6e8[0x8];
    C_f64910_30* m6f0;
    char _6f8[0x40];
    C_f64910_31* m738;
    char _740[0x8];
    C_f64910_32* m748;
};
struct C_f64910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_14 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_15 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_16 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_17 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_19 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_21 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_22 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_23 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_24 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_25 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_26 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_27 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_29 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_31 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f64910_32 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f64910::f_f64910() {
    m210->v5();
    m220->v5();
    m268->v5();
    m278->v5();
    m2c0->v5();
    m2d0->v5();
    m318->v5();
    m328->v5();
    m370->v5();
    m380->v5();
    m3c8->v5();
    m3d8->v5();
    m420->v5();
    m430->v5();
    m478->v5();
    m488->v5();
    m4d0->v5();
    m4e0->v5();
    m528->v5();
    m538->v5();
    m580->v5();
    m590->v5();
    m5d8->v5();
    m5e8->v5();
    m630->v5();
    m640->v5();
    m688->v5();
    m698->v5();
    m6e0->v5();
    m6f0->v5();
    m738->v5();
    m748->v5();
}
}

namespace at_f650b0 {
struct C_f650b0 {
    void f_f650b0();
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
    char _40[0x18];
};
void C_f650b0::f_f650b0() {
    C_f650b0* x21_1 = this + 16;
    do {
        x21_1 = x21_1 - 1;
        Owner* x20_1 = x21_1->m38;
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = x21_1->m28;
        if (x20_2) {
            x20_2->__release_shared();
        }
        Owner* x20_3 = x21_1->m18;
        if (x20_3) {
            x20_3->__release_shared();
        }
        Owner* x20_4 = x21_1->m8;
        if (x20_4) {
            x20_4->__release_shared();
        }
    } while (x21_1 != this);
}
}

namespace at_f65be0 {
struct C_f65be0;
struct C_f65be0_1;
struct C_f65be0_2;
struct C_f65be0_3;
struct C_f65be0_4;
struct C_f65be0_5;
struct C_f65be0_6;
struct C_f65be0_7;
struct C_f65be0_8;
struct C_f65be0_9;
struct C_f65be0_10;
struct C_f65be0_11;
struct C_f65be0_12;
struct C_f65be0_13;
struct C_f65be0_14;
struct C_f65be0_15;
struct C_f65be0_16;
struct C_f65be0_17;
struct C_f65be0_18;
struct C_f65be0_19;
struct C_f65be0_20;
struct C_f65be0_21;
struct C_f65be0_22;
struct C_f65be0_23;
struct C_f65be0_24;
struct C_f65be0_25;
struct C_f65be0_26;
struct C_f65be0_27;
struct C_f65be0_28;
struct C_f65be0_29;
struct C_f65be0_30;
struct C_f65be0_31;
struct C_f65be0_32;
struct C_f65be0_33;
struct C_f65be0_34;
struct C_f65be0_35;
struct C_f65be0_36;
struct C_f65be0_37;
struct C_f65be0_38;
struct C_f65be0_39;
struct C_f65be0_40;
struct C_f65be0_41;
struct C_f65be0_42;
struct C_f65be0_43;
struct C_f65be0_44;
struct C_f65be0_45;
struct C_f65be0_46;
struct C_f65be0_47;
struct C_f65be0_48;
struct C_f65be0_49;
struct C_f65be0_50;
struct C_f65be0_51;
struct C_f65be0_52;
struct C_f65be0_53;
struct C_f65be0_54;
struct C_f65be0_55;
struct C_f65be0_56;
struct C_f65be0_57;
struct C_f65be0_58;
struct C_f65be0_59;
struct C_f65be0_60;
struct C_f65be0_61;
struct C_f65be0_62;
struct C_f65be0_63;
struct C_f65be0_64;
struct C_f65be0_65;
struct C_f65be0_66;
struct C_f65be0_67;
struct C_f65be0_68;
struct C_f65be0_69;
struct C_f65be0_70;
struct C_f65be0_71;
struct C_f65be0_72;
struct C_f65be0_73;
struct C_f65be0_74;
struct C_f65be0_75;
struct C_f65be0_76;
struct C_f65be0_77;
struct C_f65be0_78;
struct C_f65be0_79;
struct C_f65be0_80;
struct C_f65be0_81;
struct C_f65be0_82;
struct C_f65be0_83;
struct C_f65be0_84;
struct C_f65be0_85;
struct C_f65be0_86;
struct C_f65be0_87;
struct C_f65be0_88;
struct C_f65be0_89;
struct C_f65be0_90;
struct C_f65be0_91;
struct C_f65be0_92;
struct C_f65be0_93;
struct C_f65be0_94;
struct C_f65be0_95;
struct C_f65be0_96;
struct C_f65be0 {
    void f_f65be0();
    char _0[0x210];
    C_f65be0_1* m210;
    char _218[0x8];
    C_f65be0_3* m220;
    char _228[0x40];
    C_f65be0_5* m268;
    char _270[0x8];
    C_f65be0_7* m278;
    char _280[0x40];
    C_f65be0_9* m2c0;
    char _2c8[0x8];
    C_f65be0_11* m2d0;
    char _2d8[0x40];
    C_f65be0_13* m318;
    char _320[0x8];
    C_f65be0_15* m328;
    char _330[0x40];
    C_f65be0_17* m370;
    char _378[0x8];
    C_f65be0_19* m380;
    char _388[0x40];
    C_f65be0_21* m3c8;
    char _3d0[0x8];
    C_f65be0_23* m3d8;
    char _3e0[0x40];
    C_f65be0_25* m420;
    char _428[0x8];
    C_f65be0_27* m430;
    char _438[0x40];
    C_f65be0_29* m478;
    char _480[0x8];
    C_f65be0_31* m488;
    char _490[0x40];
    C_f65be0_33* m4d0;
    char _4d8[0x8];
    C_f65be0_35* m4e0;
    char _4e8[0x40];
    C_f65be0_37* m528;
    char _530[0x8];
    C_f65be0_39* m538;
    char _540[0x40];
    C_f65be0_41* m580;
    char _588[0x8];
    C_f65be0_43* m590;
    char _598[0x40];
    C_f65be0_45* m5d8;
    char _5e0[0x8];
    C_f65be0_47* m5e8;
    char _5f0[0x40];
    C_f65be0_49* m630;
    char _638[0x8];
    C_f65be0_51* m640;
    char _648[0x40];
    C_f65be0_53* m688;
    char _690[0x8];
    C_f65be0_55* m698;
    char _6a0[0x40];
    C_f65be0_57* m6e0;
    char _6e8[0x8];
    C_f65be0_59* m6f0;
    char _6f8[0x40];
    C_f65be0_61* m738;
    char _740[0x8];
    C_f65be0_63* m748;
};
struct C_f65be0_1 {
    char _0[0xe8];
    C_f65be0_2* me8;
    char _f0[0x10];
    C_f65be0_65* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_3 {
    char _0[0xe8];
    C_f65be0_4* me8;
    char _f0[0x10];
    C_f65be0_66* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_5 {
    char _0[0xe8];
    C_f65be0_6* me8;
    char _f0[0x10];
    C_f65be0_67* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_7 {
    char _0[0xe8];
    C_f65be0_8* me8;
    char _f0[0x10];
    C_f65be0_68* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_9 {
    char _0[0xe8];
    C_f65be0_10* me8;
    char _f0[0x10];
    C_f65be0_69* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_11 {
    char _0[0xe8];
    C_f65be0_12* me8;
    char _f0[0x10];
    C_f65be0_70* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_13 {
    char _0[0xe8];
    C_f65be0_14* me8;
    char _f0[0x10];
    C_f65be0_71* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_14 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_15 {
    char _0[0xe8];
    C_f65be0_16* me8;
    char _f0[0x10];
    C_f65be0_72* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_16 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_17 {
    char _0[0xe8];
    C_f65be0_18* me8;
    char _f0[0x10];
    C_f65be0_73* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_19 {
    char _0[0xe8];
    C_f65be0_20* me8;
    char _f0[0x10];
    C_f65be0_74* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_21 {
    char _0[0xe8];
    C_f65be0_22* me8;
    char _f0[0x10];
    C_f65be0_75* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_22 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_23 {
    char _0[0xe8];
    C_f65be0_24* me8;
    char _f0[0x10];
    C_f65be0_76* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_24 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_25 {
    char _0[0xe8];
    C_f65be0_26* me8;
    char _f0[0x10];
    C_f65be0_77* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_26 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_27 {
    char _0[0xe8];
    C_f65be0_28* me8;
    char _f0[0x10];
    C_f65be0_78* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_29 {
    char _0[0xe8];
    C_f65be0_30* me8;
    char _f0[0x10];
    C_f65be0_79* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_31 {
    char _0[0xe8];
    C_f65be0_32* me8;
    char _f0[0x10];
    C_f65be0_80* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_32 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_33 {
    char _0[0xe8];
    C_f65be0_34* me8;
    char _f0[0x10];
    C_f65be0_81* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_34 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_35 {
    char _0[0xe8];
    C_f65be0_36* me8;
    char _f0[0x10];
    C_f65be0_82* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_36 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_37 {
    char _0[0xe8];
    C_f65be0_38* me8;
    char _f0[0x10];
    C_f65be0_83* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_38 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_39 {
    char _0[0xe8];
    C_f65be0_40* me8;
    char _f0[0x10];
    C_f65be0_84* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_41 {
    char _0[0xe8];
    C_f65be0_42* me8;
    char _f0[0x10];
    C_f65be0_85* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_42 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_43 {
    char _0[0xe8];
    C_f65be0_44* me8;
    char _f0[0x10];
    C_f65be0_86* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_44 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_45 {
    char _0[0xe8];
    C_f65be0_46* me8;
    char _f0[0x10];
    C_f65be0_87* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_46 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_47 {
    char _0[0xe8];
    C_f65be0_48* me8;
    char _f0[0x10];
    C_f65be0_88* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_48 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_49 {
    char _0[0xe8];
    C_f65be0_50* me8;
    char _f0[0x10];
    C_f65be0_89* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_50 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_51 {
    char _0[0xe8];
    C_f65be0_52* me8;
    char _f0[0x10];
    C_f65be0_90* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_52 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_53 {
    char _0[0xe8];
    C_f65be0_54* me8;
    char _f0[0x10];
    C_f65be0_91* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_54 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_55 {
    char _0[0xe8];
    C_f65be0_56* me8;
    char _f0[0x10];
    C_f65be0_92* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_56 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_57 {
    char _0[0xe8];
    C_f65be0_58* me8;
    char _f0[0x10];
    C_f65be0_93* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_58 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_59 {
    char _0[0xe8];
    C_f65be0_60* me8;
    char _f0[0x10];
    C_f65be0_94* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_61 {
    char _0[0xe8];
    C_f65be0_62* me8;
    char _f0[0x10];
    C_f65be0_95* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_62 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_63 {
    char _0[0xe8];
    C_f65be0_64* me8;
    char _f0[0x10];
    C_f65be0_96* m100;
    char _108[0x128];
    unsigned char m230;
};
struct C_f65be0_64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f65be0_65 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_66 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_67 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_68 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_69 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_71 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_72 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_73 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_74 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_75 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_76 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_77 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_78 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_79 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_81 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_82 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_83 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_84 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_85 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_86 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_87 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_88 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_89 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_91 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_92 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_93 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_94 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_95 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f65be0_96 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f65be0::f_f65be0() {
    C_f65be0_1* x21_1 = m210;
    C_f65be0_2* x0_1 = x21_1->me8;
    x21_1->m230 = 1;
    x0_1->v4(1);
    x21_1->m100->v4(0);
    x21_1->me8->v24(1.0f);
    C_f65be0_3* x21_2 = m220;
    C_f65be0_4* x0_4 = x21_2->me8;
    x21_2->m230 = 1;
    x0_4->v4(1);
    x21_2->m100->v4(0);
    x21_2->me8->v24(1.0f);
    C_f65be0_5* x21_3 = m268;
    C_f65be0_6* x0_7 = x21_3->me8;
    x21_3->m230 = 1;
    x0_7->v4(1);
    x21_3->m100->v4(0);
    x21_3->me8->v24(1.0f);
    C_f65be0_7* x21_4 = m278;
    C_f65be0_8* x0_10 = x21_4->me8;
    x21_4->m230 = 1;
    x0_10->v4(1);
    x21_4->m100->v4(0);
    x21_4->me8->v24(1.0f);
    C_f65be0_9* x21_5 = m2c0;
    C_f65be0_10* x0_13 = x21_5->me8;
    x21_5->m230 = 1;
    x0_13->v4(1);
    x21_5->m100->v4(0);
    x21_5->me8->v24(1.0f);
    C_f65be0_11* x21_6 = m2d0;
    C_f65be0_12* x0_16 = x21_6->me8;
    x21_6->m230 = 1;
    x0_16->v4(1);
    x21_6->m100->v4(0);
    x21_6->me8->v24(1.0f);
    C_f65be0_13* x21_7 = m318;
    C_f65be0_14* x0_19 = x21_7->me8;
    x21_7->m230 = 1;
    x0_19->v4(1);
    x21_7->m100->v4(0);
    x21_7->me8->v24(1.0f);
    C_f65be0_15* x21_8 = m328;
    C_f65be0_16* x0_22 = x21_8->me8;
    x21_8->m230 = 1;
    x0_22->v4(1);
    x21_8->m100->v4(0);
    x21_8->me8->v24(1.0f);
    C_f65be0_17* x21_9 = m370;
    C_f65be0_18* x0_25 = x21_9->me8;
    x21_9->m230 = 1;
    x0_25->v4(1);
    x21_9->m100->v4(0);
    x21_9->me8->v24(1.0f);
    C_f65be0_19* x21_10 = m380;
    C_f65be0_20* x0_28 = x21_10->me8;
    x21_10->m230 = 1;
    x0_28->v4(1);
    x21_10->m100->v4(0);
    x21_10->me8->v24(1.0f);
    C_f65be0_21* x21_11 = m3c8;
    C_f65be0_22* x0_31 = x21_11->me8;
    x21_11->m230 = 1;
    x0_31->v4(1);
    x21_11->m100->v4(0);
    x21_11->me8->v24(1.0f);
    C_f65be0_23* x21_12 = m3d8;
    C_f65be0_24* x0_34 = x21_12->me8;
    x21_12->m230 = 1;
    x0_34->v4(1);
    x21_12->m100->v4(0);
    x21_12->me8->v24(1.0f);
    C_f65be0_25* x21_13 = m420;
    C_f65be0_26* x0_37 = x21_13->me8;
    x21_13->m230 = 1;
    x0_37->v4(1);
    x21_13->m100->v4(0);
    x21_13->me8->v24(1.0f);
    C_f65be0_27* x21_14 = m430;
    C_f65be0_28* x0_40 = x21_14->me8;
    x21_14->m230 = 1;
    x0_40->v4(1);
    x21_14->m100->v4(0);
    x21_14->me8->v24(1.0f);
    C_f65be0_29* x21_15 = m478;
    C_f65be0_30* x0_43 = x21_15->me8;
    x21_15->m230 = 1;
    x0_43->v4(1);
    x21_15->m100->v4(0);
    x21_15->me8->v24(1.0f);
    C_f65be0_31* x21_16 = m488;
    C_f65be0_32* x0_46 = x21_16->me8;
    x21_16->m230 = 1;
    x0_46->v4(1);
    x21_16->m100->v4(0);
    x21_16->me8->v24(1.0f);
    C_f65be0_33* x21_17 = m4d0;
    C_f65be0_34* x0_49 = x21_17->me8;
    x21_17->m230 = 1;
    x0_49->v4(1);
    x21_17->m100->v4(0);
    x21_17->me8->v24(1.0f);
    C_f65be0_35* x21_18 = m4e0;
    C_f65be0_36* x0_52 = x21_18->me8;
    x21_18->m230 = 1;
    x0_52->v4(1);
    x21_18->m100->v4(0);
    x21_18->me8->v24(1.0f);
    C_f65be0_37* x21_19 = m528;
    C_f65be0_38* x0_55 = x21_19->me8;
    x21_19->m230 = 1;
    x0_55->v4(1);
    x21_19->m100->v4(0);
    x21_19->me8->v24(1.0f);
    C_f65be0_39* x21_20 = m538;
    C_f65be0_40* x0_58 = x21_20->me8;
    x21_20->m230 = 1;
    x0_58->v4(1);
    x21_20->m100->v4(0);
    x21_20->me8->v24(1.0f);
    C_f65be0_41* x21_21 = m580;
    C_f65be0_42* x0_61 = x21_21->me8;
    x21_21->m230 = 1;
    x0_61->v4(1);
    x21_21->m100->v4(0);
    x21_21->me8->v24(1.0f);
    C_f65be0_43* x21_22 = m590;
    C_f65be0_44* x0_64 = x21_22->me8;
    x21_22->m230 = 1;
    x0_64->v4(1);
    x21_22->m100->v4(0);
    x21_22->me8->v24(1.0f);
    C_f65be0_45* x21_23 = m5d8;
    C_f65be0_46* x0_67 = x21_23->me8;
    x21_23->m230 = 1;
    x0_67->v4(1);
    x21_23->m100->v4(0);
    x21_23->me8->v24(1.0f);
    C_f65be0_47* x21_24 = m5e8;
    C_f65be0_48* x0_70 = x21_24->me8;
    x21_24->m230 = 1;
    x0_70->v4(1);
    x21_24->m100->v4(0);
    x21_24->me8->v24(1.0f);
    C_f65be0_49* x21_25 = m630;
    C_f65be0_50* x0_73 = x21_25->me8;
    x21_25->m230 = 1;
    x0_73->v4(1);
    x21_25->m100->v4(0);
    x21_25->me8->v24(1.0f);
    C_f65be0_51* x21_26 = m640;
    C_f65be0_52* x0_76 = x21_26->me8;
    x21_26->m230 = 1;
    x0_76->v4(1);
    x21_26->m100->v4(0);
    x21_26->me8->v24(1.0f);
    C_f65be0_53* x21_27 = m688;
    C_f65be0_54* x0_79 = x21_27->me8;
    x21_27->m230 = 1;
    x0_79->v4(1);
    x21_27->m100->v4(0);
    x21_27->me8->v24(1.0f);
    C_f65be0_55* x21_28 = m698;
    C_f65be0_56* x0_82 = x21_28->me8;
    x21_28->m230 = 1;
    x0_82->v4(1);
    x21_28->m100->v4(0);
    x21_28->me8->v24(1.0f);
    C_f65be0_57* x21_29 = m6e0;
    C_f65be0_58* x0_85 = x21_29->me8;
    x21_29->m230 = 1;
    x0_85->v4(1);
    x21_29->m100->v4(0);
    x21_29->me8->v24(1.0f);
    C_f65be0_59* x21_30 = m6f0;
    C_f65be0_60* x0_88 = x21_30->me8;
    x21_30->m230 = 1;
    x0_88->v4(1);
    x21_30->m100->v4(0);
    x21_30->me8->v24(1.0f);
    C_f65be0_61* x21_31 = m738;
    C_f65be0_62* x0_91 = x21_31->me8;
    x21_31->m230 = 1;
    x0_91->v4(1);
    x21_31->m100->v4(0);
    x21_31->me8->v24(1.0f);
    C_f65be0_63* x19_2 = m748;
    C_f65be0_64* x0_94 = x19_2->me8;
    x19_2->m230 = 1;
    x0_94->v4(1);
    x19_2->m100->v4(0);
    x19_2->me8->v24(1.0f);
}
}

namespace at_f665f0 {
struct C_f665f0;
struct C_f665f0_1;
struct C_f665f0_2;
struct C_f665f0_3;
struct C_f665f0_4;
struct C_f665f0_5;
struct C_f665f0_6;
struct C_f665f0_7;
struct C_f665f0_8;
struct C_f665f0_9;
struct C_f665f0_10;
struct C_f665f0_11;
struct C_f665f0_12;
struct C_f665f0_13;
struct C_f665f0_14;
struct C_f665f0_15;
struct C_f665f0_16;
struct C_f665f0_17;
struct C_f665f0_18;
struct C_f665f0_19;
struct C_f665f0_20;
struct C_f665f0_21;
struct C_f665f0_22;
struct C_f665f0_23;
struct C_f665f0_24;
struct C_f665f0_25;
struct C_f665f0_26;
struct C_f665f0_27;
struct C_f665f0_28;
struct C_f665f0_29;
struct C_f665f0_30;
struct C_f665f0_31;
struct C_f665f0_32;
struct C_f665f0 {
    void f_f665f0();
    char _0[0x210];
    C_f665f0_1* m210;
    char _218[0x8];
    C_f665f0_2* m220;
    char _228[0x40];
    C_f665f0_3* m268;
    char _270[0x8];
    C_f665f0_4* m278;
    char _280[0x40];
    C_f665f0_5* m2c0;
    char _2c8[0x8];
    C_f665f0_6* m2d0;
    char _2d8[0x40];
    C_f665f0_7* m318;
    char _320[0x8];
    C_f665f0_8* m328;
    char _330[0x40];
    C_f665f0_9* m370;
    char _378[0x8];
    C_f665f0_10* m380;
    char _388[0x40];
    C_f665f0_11* m3c8;
    char _3d0[0x8];
    C_f665f0_12* m3d8;
    char _3e0[0x40];
    C_f665f0_13* m420;
    char _428[0x8];
    C_f665f0_14* m430;
    char _438[0x40];
    C_f665f0_15* m478;
    char _480[0x8];
    C_f665f0_16* m488;
    char _490[0x40];
    C_f665f0_17* m4d0;
    char _4d8[0x8];
    C_f665f0_18* m4e0;
    char _4e8[0x40];
    C_f665f0_19* m528;
    char _530[0x8];
    C_f665f0_20* m538;
    char _540[0x40];
    C_f665f0_21* m580;
    char _588[0x8];
    C_f665f0_22* m590;
    char _598[0x40];
    C_f665f0_23* m5d8;
    char _5e0[0x8];
    C_f665f0_24* m5e8;
    char _5f0[0x40];
    C_f665f0_25* m630;
    char _638[0x8];
    C_f665f0_26* m640;
    char _648[0x40];
    C_f665f0_27* m688;
    char _690[0x8];
    C_f665f0_28* m698;
    char _6a0[0x40];
    C_f665f0_29* m6e0;
    char _6e8[0x8];
    C_f665f0_30* m6f0;
    char _6f8[0x40];
    C_f665f0_31* m738;
    char _740[0x8];
    C_f665f0_32* m748;
};
struct C_f665f0_1 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_2 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_3 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_4 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_5 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_6 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_7 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_8 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_9 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_10 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_11 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_12 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_13 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_14 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_15 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_16 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_17 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_18 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_19 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_20 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_21 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_22 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_23 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_24 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_25 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_26 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_27 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_28 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_29 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_30 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_31 {
    void sub_0f68480(unsigned);
};
struct C_f665f0_32 {
    void sub_0f68480(unsigned);
};
void C_f665f0::f_f665f0() {
    m210->sub_0f68480(0);
    m220->sub_0f68480(0);
    m268->sub_0f68480(0);
    m278->sub_0f68480(0);
    m2c0->sub_0f68480(0);
    m2d0->sub_0f68480(0);
    m318->sub_0f68480(0);
    m328->sub_0f68480(0);
    m370->sub_0f68480(0);
    m380->sub_0f68480(0);
    m3c8->sub_0f68480(0);
    m3d8->sub_0f68480(0);
    m420->sub_0f68480(0);
    m430->sub_0f68480(0);
    m478->sub_0f68480(0);
    m488->sub_0f68480(0);
    m4d0->sub_0f68480(0);
    m4e0->sub_0f68480(0);
    m528->sub_0f68480(0);
    m538->sub_0f68480(0);
    m580->sub_0f68480(0);
    m590->sub_0f68480(0);
    m5d8->sub_0f68480(0);
    m5e8->sub_0f68480(0);
    m630->sub_0f68480(0);
    m640->sub_0f68480(0);
    m688->sub_0f68480(0);
    m698->sub_0f68480(0);
    m6e0->sub_0f68480(0);
    m6f0->sub_0f68480(0);
    m738->sub_0f68480(0);
    m748->sub_0f68480(0);
}
}

namespace at_f66a00 {
struct C_f66a00 {
    unsigned f_f66a00(float s0, float s1);
    char _0[0x258];
    float m258;
    float m25c;
    float m260;
    float m264;
    char _268[0x48];
    float m2b0;
    float m2b4;
    float m2b8;
    float m2bc;
    char _2c0[0x48];
    float m308;
    float m30c;
    float m310;
    float m314;
    char _318[0x48];
    float m360;
    float m364;
    float m368;
    float m36c;
    char _370[0x48];
    float m3b8;
    float m3bc;
    float m3c0;
    float m3c4;
    char _3c8[0x48];
    float m410;
    float m414;
    float m418;
    float m41c;
    char _420[0x48];
    float m468;
    float m46c;
    float m470;
    float m474;
    char _478[0x48];
    float m4c0;
    float m4c4;
    float m4c8;
    float m4cc;
    char _4d0[0x48];
    float m518;
    float m51c;
    float m520;
    float m524;
    char _528[0x48];
    float m570;
    float m574;
    float m578;
    float m57c;
    char _580[0x48];
    float m5c8;
    float m5cc;
    float m5d0;
    float m5d4;
    char _5d8[0x48];
    float m620;
    float m624;
    float m628;
    float m62c;
    char _630[0x48];
    float m678;
    float m67c;
    float m680;
    float m684;
    char _688[0x48];
    float m6d0;
    float m6d4;
    float m6d8;
    float m6dc;
    char _6e0[0x48];
    float m728;
    float m72c;
    float m730;
    float m734;
    char _738[0x48];
    float m780;
    float m784;
    float m788;
    float m78c;
};
unsigned C_f66a00::f_f66a00(float s0, float s1) {
    if (!(m258 <= s0) || !(m260 >= s0) || !(m25c >= s1) || !(m264 <= s1)) {
        if (!(m2b0 <= s0) || !(m2b8 >= s0) || !(m2b4 >= s1) || !(m2bc <= s1)) {
            if (!(m308 <= s0) || !(m310 >= s0) || !(m30c >= s1) || !(m314 <= s1)) {
                if (!(m360 <= s0) || !(m368 >= s0) || !(m364 >= s1) || !(m36c <= s1)) {
                    if (!(m3b8 <= s0) || !(m3c0 >= s0) || !(m3bc >= s1) || !(m3c4 <= s1)) {
                        if (!(m410 <= s0) || !(m418 >= s0) || !(m414 >= s1) || !(m41c <= s1)) {
                            if (!(m468 <= s0) || !(m470 >= s0) || !(m46c >= s1) || !(m474 <= s1)) {
                                if (!(m4c0 <= s0) || !(m4c8 >= s0) || !(m4c4 >= s1) || !(m4cc <= s1)) {
                                    if (!(m518 <= s0) || !(m520 >= s0) || !(m51c >= s1) || !(m524 <= s1)) {
                                        if (!(m570 <= s0) || !(m578 >= s0) || !(m574 >= s1) || !(m57c <= s1)) {
                                            if (!(m5c8 <= s0) || !(m5d0 >= s0) || !(m5cc >= s1) || !(m5d4 <= s1)) {
                                                if (!(m620 <= s0) || !(m628 >= s0) || !(m624 >= s1) || !(m62c <= s1)) {
                                                    if (!(m678 <= s0) || !(m680 >= s0) || !(m67c >= s1) || !(m684 <= s1)) {
                                                        if (!(m6d0 <= s0) || !(m6d8 >= s0) || !(m6d4 >= s1) || !(m6dc <= s1)) {
                                                            if (!(m728 <= s0) || !(m730 >= s0) || !(m72c >= s1) || !(m734 <= s1)) {
                                                                if (!(m780 <= s0)) {
                                                                    return 0xffffffff;
                                                                }
                                                                if (!(m788 >= s0)) {
                                                                    return 0xffffffff;
                                                                }
                                                                if (!(m784 >= s1)) {
                                                                    return 0xffffffff;
                                                                }
                                                                return (m78c <= s1 ? 15 : 0xffffffff);
                                                            }
                                                            return 14;
                                                        }
                                                        return 13;
                                                    }
                                                    return 12;
                                                }
                                                return 11;
                                            }
                                            return 10;
                                        }
                                        return 9;
                                    }
                                    return 8;
                                }
                                return 7;
                            }
                            return 6;
                        }
                        return 5;
                    }
                    return 4;
                }
                return 3;
            }
            return 2;
        }
        return 1;
    }
    return 0;
}
}

namespace at_f67950 {
struct C_f67950;
struct C_f67950_1;
struct C_f67950_2;
struct C_f67950 {
    void f_f67950();
    char _0[0xa0];
    C_f67950_1* ma0;
    char _a8[0x10];
    C_f67950_2* mb8;
    char _c0[0x171];
    unsigned char m231;
};
struct C_f67950_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f67950_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f67950::f_f67950() {
    if (m231 != 0) {
        C_f67950_1* x0_1 = ma0;
        if (x0_1->m24 != 0) {
            float s8_1 = x0_1->m20;
            float s0_1 = (float)(x0_1->sub_114c910() & 65535);
            if (s8_1 == s0_1) {
                ma0->v4(0, s0_1);
                mb8->v4(1);
                mb8->v24(1.0f);
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_f679f0 {
struct C_f679f0_1;
struct C_f679f0;
struct C_f679f0_2;
struct C_f679f0_3;
struct C_f679f0_4;
struct C_f679f0_5;
struct C_f679f0_6;
struct C_f679f0_7;
struct C_f679f0_1 {
    void sub_0f34470(void*, void*);
};
struct C_f679f0 {
    void f_f679f0();
    char _0[0x90];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
    void* md8;
    Owner* me0;
    void* me8;
    void* mf0;
    Owner* mf8;
    void* m100;
    void* m108;
    Owner* m110;
    void* m118;
    void* m120;
    Owner* m128;
    void* m130;
    void* m138;
    Owner* m140;
    void* m148;
    void* m150;
    Owner* m158;
    void* m160;
    C_f679f0_1 m168;
};
struct C_f679f0_2 {
    void sub_10db040(void*, void*);
};
struct C_f679f0_3 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f679f0_4 {
    void* m0;
    unsigned long m8;
};
struct C_f679f0_5 {
    void sub_0ecc6e0();
};
struct C_f679f0_6 {
    C_f679f0_2* m0;
};
struct C_f679f0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16b8a4b;
extern char data_16bf990;
extern char data_16c1167;
extern char data_16c2ee2;
extern char data_16cd5cc;
extern char data_16d611d;
extern char data_16d9501;
extern char data_16e01e4;
extern char data_16ea81f;
extern char data_16ec491;
extern char data_1b50000;
extern C_f679f0_5 data_1c971c0;
extern __attribute__((aligned(8))) C_f679f0_6 data_1c972c8;
extern C_f679f0_7 data_1cab1d8;
void C_f679f0::f_f679f0() {
    C_f679f0_1* x0_12;
    C_f679f0_2* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_17;
    Owner* x20_18;
    Owner* x20_19;
    Owner* x20_2;
    Owner* x20_20;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    void* x8_11;
    void* x8_19;
    void* x8_27;
    void* x8_35;
    void* x8_43;
    void* x8_51;
    void* x8_59;
    void* x8_63;
    void* x8_67;
    Owner* x9_11;
    Owner* x9_14;
    Owner* x9_17;
    Owner* x9_2;
    Owner* x9_20;
    Owner* x9_23;
    Owner* x9_26;
    Owner* x9_5;
    Owner* x9_8;
    C_f679f0_3 fr18;
    C_f679f0_4 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1c971c0.sub_0ecc6e0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x20_1->sub_10db040(fr18.m0, fr18.m8);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16c2ee2;
    fr8.m8 = 2;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_11 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = m98;
    m90 = x8_11;
    m98 = x9_2;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16d9501;
    fr8.m8 = 4;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_19 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = mb0;
    ma8 = x8_19;
    mb0 = x9_5;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16d611d;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_27 = fr18.m0;
    x9_8 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_7 = mc8;
    mc0 = x8_27;
    mc8 = x9_8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr8.m0 = &data_16e01e4;
    fr8.m8 = 6;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_35 = fr18.m0;
    x9_11 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_9 = me0;
    md8 = x8_35;
    me0 = x9_11;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr8.m0 = &data_16ec491;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_43 = fr18.m0;
    x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_11 = mf8;
    mf0 = x8_43;
    mf8 = x9_14;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = fr18.m8;
    m100 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    fr8.m0 = &data_16c1167;
    fr8.m8 = 4;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_51 = fr18.m0;
    x9_17 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_13 = m110;
    m108 = x8_51;
    m110 = x9_17;
    if (x20_13) {
        x20_13->__release_shared();
    }
    x20_14 = fr18.m8;
    m118 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    fr8.m0 = &data_16bf990;
    fr8.m8 = 4;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_59 = fr18.m0;
    x9_20 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_15 = m128;
    m120 = x8_59;
    m128 = x9_20;
    if (x20_15) {
        x20_15->__release_shared();
    }
    x20_16 = fr18.m8;
    m130 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16ea81f, 8);
    x8_63 = fr18.m0;
    x9_23 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_17 = m140;
    m138 = x8_63;
    m140 = x9_23;
    if (x20_17) {
        x20_17->__release_shared();
    }
    x20_18 = fr18.m8;
    m148 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16b8a4b, 11);
    x8_67 = fr18.m0;
    x9_26 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_19 = m158;
    m150 = x8_67;
    m158 = x9_26;
    if (x20_19) {
        x20_19->__release_shared();
    }
    x20_20 = fr18.m8;
    m160 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_20) {
        x20_20->__release_shared();
    }
    x0_12 = &m168;
    fr18.m0 = &data_16cd5cc;
    fr18.m8 = (Owner*)13;
    x0_12->sub_0f34470(this, &fr18);
}
}

namespace at_f683a0 {
struct C_f683a0_3;
struct C_f683a0;
struct C_f683a0_1;
struct C_f683a0_2;
struct C_f683a0_3 {
    void sub_0f6a390(unsigned long);
};
struct C_f683a0 {
    void f_f683a0(unsigned p1);
    char _0[0x168];
    C_f683a0_3 m168;
    char _169[0xb7];
    void* m220;
    unsigned m228;
};
struct C_f683a0_1 {
    unsigned char m0;
};
struct C_f683a0_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned long m38;
    void* m40;
    unsigned long m48;
    void* m50;
    unsigned long m58;
    void* m60;
    unsigned long m68;
};
extern char data_16b70b0;
extern char data_16bdd44;
extern char data_16bf982;
extern char data_16c2ec7;
extern char data_16d101a;
extern char data_16d94d7;
extern char data_1703a6c;
extern C_f683a0_1 data_1cc38e8;
extern C_f683a0_2 data_1cc38f0;
void C_f683a0::f_f683a0(unsigned p1) {
    if (!m220) {
        if (!((unsigned long)__atomic_load_n(&data_1cc38e8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc38e8) != 0) {
            data_1cc38f0.m0 = &data_1703a6c;
            data_1cc38f0.m8 = nullptr;
            data_1cc38f0.m10 = &data_16d101a;
            data_1cc38f0.m18 = 4;
            data_1cc38f0.m20 = &data_16b70b0;
            data_1cc38f0.m28 = 4;
            data_1cc38f0.m30 = &data_16bdd44;
            data_1cc38f0.m38 = 4;
            data_1cc38f0.m40 = &data_16bf982;
            data_1cc38f0.m48 = 4;
            data_1cc38f0.m50 = &data_16c2ec7;
            data_1cc38f0.m58 = 4;
            data_1cc38f0.m60 = &data_16d94d7;
            data_1cc38f0.m68 = 4;
            __cxa_guard_release(&data_1cc38e8);
        }
        m168.sub_0f6a390((unsigned long)&data_1cc38f0 + ((long)(int)p1 << 4));
    }
    m228 = p1;
}
}

namespace at_f68470 {
struct C_f68470 {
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
    virtual void v15(unsigned);
    void f_f68470();
};
void C_f68470::f_f68470() {
    v15(0);
}
}

namespace at_f68560 {
struct C_f68560;
struct C_f68560_1;
struct C_f68560_2;
struct C_f68560 {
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
    virtual void v15(unsigned);
    void f_f68560(C_f68560_2* x1);
};
struct C_f68560_1 {
    unsigned m0;
    char _4[0x78];
    unsigned m7c;
};
struct C_f68560_2 {
    char _0[0x10];
    C_f68560_1* m10;
};
void C_f68560::f_f68560(C_f68560_2* x1) {
    C_f68560_1* x8_1 = x1->m10;
    if (!x8_1 || x8_1->m7c != 27) {
        return;
    }
    v15((x8_1->m0 >> 4 & 15) + 1);
}
}

namespace at_f69270 {
struct C_f69270;
struct C_f69270_1;
struct C_f69270_2;
struct C_f69270_3;
struct C_f69270_4;
struct C_f69270_5;
struct C_f69270_6;
struct C_f69270 {
    void sub_0f679f0();
    void f_f69270();
    char _0[0x238];
    void* m238;
    Owner* m240;
    void* m248;
    void* m250;
    Owner* m258;
    void* m260;
    void* m268;
    Owner* m270;
    void* m278;
    void* m280;
    Owner* m288;
    void* m290;
    void* m298;
    Owner* m2a0;
    void* m2a8;
    void* m2b0;
    Owner* m2b8;
    void* m2c0;
    void* m2c8;
    Owner* m2d0;
    void* m2d8;
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    void* m2f8;
    Owner* m300;
    void* m308;
    void* m310;
    Owner* m318;
    void* m320;
    char _328[0x18];
    void* m340;
    Owner* m348;
    void* m350;
    void* m358;
    Owner* m360;
    void* m368;
    void* m370;
    Owner* m378;
    void* m380;
    void* m388;
    Owner* m390;
    void* m398;
    void* m3a0;
    Owner* m3a8;
    void* m3b0;
};
struct C_f69270_1 {
    void sub_10db040(void*, void*);
};
struct C_f69270_2 {
    void sub_0e68ef0(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f69270_3 {
    void* m0;
    unsigned long m8;
};
struct C_f69270_4 {
    void sub_0ecc6e0();
};
struct C_f69270_5 {
    C_f69270_1* m0;
};
struct C_f69270_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16bdd49;
extern char data_16c4f3c;
extern char data_16c4f49;
extern char data_16d101f;
extern char data_16d4583;
extern char data_16d60c6;
extern char data_16d60d2;
extern char data_16d60de;
extern char data_16d789a;
extern char data_16d78a1;
extern char data_16dc975;
extern char data_16e8944;
extern char data_16e894e;
extern char data_16ec42d;
extern char data_16ec438;
extern char data_1b50000;
extern C_f69270_4 data_1c971c0;
extern __attribute__((aligned(8))) C_f69270_5 data_1c972c8;
extern C_f69270_6 data_1cab1d8;
void C_f69270::f_f69270() {
    Owner* x19_2;
    C_f69270_1* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_17;
    Owner* x20_18;
    Owner* x20_19;
    Owner* x20_2;
    Owner* x20_20;
    Owner* x20_21;
    Owner* x20_22;
    Owner* x20_23;
    Owner* x20_24;
    Owner* x20_25;
    Owner* x20_26;
    Owner* x20_27;
    Owner* x20_28;
    Owner* x20_29;
    Owner* x20_3;
    Owner* x20_30;
    Owner* x20_31;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    void* x8_107;
    void* x8_11;
    void* x8_115;
    void* x8_119;
    void* x8_19;
    void* x8_27;
    void* x8_35;
    void* x8_43;
    void* x8_51;
    void* x8_59;
    void* x8_67;
    void* x8_75;
    void* x8_83;
    void* x8_91;
    void* x8_99;
    Owner* x9_11;
    Owner* x9_14;
    Owner* x9_17;
    Owner* x9_2;
    Owner* x9_20;
    Owner* x9_23;
    Owner* x9_26;
    Owner* x9_29;
    Owner* x9_32;
    Owner* x9_35;
    Owner* x9_38;
    Owner* x9_41;
    Owner* x9_44;
    Owner* x9_5;
    Owner* x9_8;
    C_f69270_2 fr18;
    C_f69270_3 fr8;
    sub_0f679f0();
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c6_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c6_)> c6{c6_, true};
        data_1c971c0.sub_0ecc6e0();
        c6.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x20_1->sub_10db040(fr18.m0, fr18.m8);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16d60c6;
    fr8.m8 = 11;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_11 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m238 = x8_11;
    x20_3 = m240;
    m240 = x9_2;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    m248 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16c4f3c;
    fr8.m8 = 12;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_19 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m250 = x8_19;
    x20_5 = m258;
    m258 = x9_5;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    m260 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16ec42d;
    fr8.m8 = 10;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_27 = fr18.m0;
    x9_8 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m268 = x8_27;
    x20_7 = m270;
    m270 = x9_8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    m278 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr8.m0 = &data_16d60d2;
    fr8.m8 = 11;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_35 = fr18.m0;
    x9_11 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m280 = x8_35;
    x20_9 = m288;
    m288 = x9_11;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr18.m8;
    m290 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr8.m0 = &data_16bdd49;
    fr8.m8 = 14;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_43 = fr18.m0;
    x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m298 = x8_43;
    x20_11 = m2a0;
    m2a0 = x9_14;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = fr18.m8;
    m2a8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    fr8.m0 = &data_16c4f49;
    fr8.m8 = 15;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_51 = fr18.m0;
    x9_17 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2b0 = x8_51;
    x20_13 = m2b8;
    m2b8 = x9_17;
    if (x20_13) {
        x20_13->__release_shared();
    }
    x20_14 = fr18.m8;
    m2c0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    fr8.m0 = &data_16e8944;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_59 = fr18.m0;
    x9_20 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2c8 = x8_59;
    x20_15 = m2d0;
    m2d0 = x9_20;
    if (x20_15) {
        x20_15->__release_shared();
    }
    x20_16 = fr18.m8;
    m2d8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    fr8.m0 = &data_16d4583;
    fr8.m8 = 10;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_67 = fr18.m0;
    x9_23 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2e0 = x8_67;
    x20_17 = m2e8;
    m2e8 = x9_23;
    if (x20_17) {
        x20_17->__release_shared();
    }
    x20_18 = fr18.m8;
    m2f0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    fr8.m0 = &data_16e894e;
    fr8.m8 = 8;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_75 = fr18.m0;
    x9_26 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2f8 = x8_75;
    x20_19 = m300;
    m300 = x9_26;
    if (x20_19) {
        x20_19->__release_shared();
    }
    x20_20 = fr18.m8;
    m308 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_20) {
        x20_20->__release_shared();
    }
    fr8.m0 = &data_16dc975;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_83 = fr18.m0;
    x9_29 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m310 = x8_83;
    x20_21 = m318;
    m318 = x9_29;
    if (x20_21) {
        x20_21->__release_shared();
    }
    x20_22 = fr18.m8;
    m320 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_22) {
        x20_22->__release_shared();
    }
    fr8.m0 = &data_16d789a;
    fr8.m8 = 6;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_91 = fr18.m0;
    x9_32 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m340 = x8_91;
    x20_23 = m348;
    m348 = x9_32;
    if (x20_23) {
        x20_23->__release_shared();
    }
    x20_24 = fr18.m8;
    m350 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_24) {
        x20_24->__release_shared();
    }
    fr8.m0 = &data_16d101f;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_99 = fr18.m0;
    x9_35 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m358 = x8_99;
    x20_25 = m360;
    m360 = x9_35;
    if (x20_25) {
        x20_25->__release_shared();
    }
    x20_26 = fr18.m8;
    m368 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_26) {
        x20_26->__release_shared();
    }
    fr8.m0 = &data_16ec438;
    fr8.m8 = 8;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_107 = fr18.m0;
    x9_38 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m370 = x8_107;
    x20_27 = m378;
    m378 = x9_38;
    if (x20_27) {
        x20_27->__release_shared();
    }
    x20_28 = fr18.m8;
    m380 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_28) {
        x20_28->__release_shared();
    }
    fr8.m0 = &data_16d60de;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_115 = fr18.m0;
    x9_41 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m388 = x8_115;
    x20_29 = m390;
    m390 = x9_41;
    if (x20_29) {
        x20_29->__release_shared();
    }
    x20_30 = fr18.m8;
    m398 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_30) {
        x20_30->__release_shared();
    }
    fr18.sub_0e68ef0(this, &data_16d78a1, 12);
    x8_119 = fr18.m0;
    x9_44 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m3a0 = x8_119;
    x20_31 = m3a8;
    m3a8 = x9_44;
    if (x20_31) {
        x20_31->__release_shared();
    }
    m3b0 = fr18.m10;
    x19_2 = fr18.m8;
    fr18.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f6a1c0 {
struct C_f6a1c0_4;
struct C_f6a1c0;
struct C_f6a1c0_1;
struct C_f6a1c0_2;
struct C_f6a1c0_3;
struct C_f6a1c0_5;
struct C_f6a1c0_6;
struct C_f6a1c0_7;
struct C_f6a1c0_8;
struct C_f6a1c0_4 {
    void sub_0f6a390(unsigned long);
};
struct C_f6a1c0 {
    void f_f6a1c0(unsigned p1);
    char _0[0x168];
    C_f6a1c0_4 m168;
    char _169[0xb7];
    void* m220;
    unsigned m228;
    char _22c[0x7c];
    C_f6a1c0_5* m2a8;
    char _2b0[0x10];
    C_f6a1c0_6* m2c0;
    char _2c8[0x40];
    C_f6a1c0_1* m308;
    char _310[0x10];
    C_f6a1c0_7* m320;
    char _328[0x10];
    C_f6a1c0_8* m338;
};
struct C_f6a1c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6a1c0_2 {
    unsigned char m0;
};
struct C_f6a1c0_3 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    void* m30;
    unsigned long m38;
    void* m40;
    unsigned long m48;
    void* m50;
    unsigned long m58;
    void* m60;
    unsigned long m68;
};
struct C_f6a1c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6a1c0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6a1c0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6a1c0_8 {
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
    virtual void v26(float, float);
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16b70b0;
extern char data_16bdd44;
extern char data_16bf982;
extern char data_16c2ec7;
extern char data_16d101a;
extern char data_16d94d7;
extern char data_1703a6c;
extern C_f6a1c0_2 data_1cc38e8;
extern C_f6a1c0_3 data_1cc38f0;
void C_f6a1c0::f_f6a1c0(unsigned p1) {
    if (!m220) {
        if (!((unsigned long)__atomic_load_n(&data_1cc38e8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc38e8) != 0) {
            data_1cc38f0.m0 = &data_1703a6c;
            data_1cc38f0.m8 = nullptr;
            data_1cc38f0.m10 = &data_16d101a;
            data_1cc38f0.m18 = 4;
            data_1cc38f0.m20 = &data_16b70b0;
            data_1cc38f0.m28 = 4;
            data_1cc38f0.m30 = &data_16bdd44;
            data_1cc38f0.m38 = 4;
            data_1cc38f0.m40 = &data_16bf982;
            data_1cc38f0.m48 = 4;
            data_1cc38f0.m50 = &data_16c2ec7;
            data_1cc38f0.m58 = 4;
            data_1cc38f0.m60 = &data_16d94d7;
            data_1cc38f0.m68 = 4;
            __cxa_guard_release(&data_1cc38e8);
        }
        m168.sub_0f6a390((unsigned long)&data_1cc38f0 + ((long)(int)p1 << 4));
    }
    C_f6a1c0_1* x0_2 = m308;
    m228 = p1;
    x0_2->v4(1);
    m320->v4(0);
    m2a8->v4(0);
    m2c0->v4(1);
    m308->v24(1.0f);
    m2c0->v24(1.0f);
    float s1_1 = -1.0f;
    m338->v26((float)p1 + s1_1, s1_1);
}
}

namespace at_f6a330 {
struct C_f6a330;
struct C_f6a330_1;
struct C_f6a330_2;
struct C_f6a330 {
    void f_f6a330();
    char _0[0x308];
    C_f6a330_1* m308;
    char _310[0x10];
    C_f6a330_2* m320;
};
struct C_f6a330_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6a330_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f6a330::f_f6a330() {
    m308->v4(0);
    m320->v4(1);
    m320->v24(1.0f);
}
}

namespace at_f6b190 {
struct C_f6b190_2;
struct C_f6b190;
struct C_f6b190_1;
struct C_f6b190_3;
struct C_f6b190_4;
struct C_f6b190_5;
struct C_f6b190_6;
struct C_f6b190_7;
struct C_f6b190_8;
struct C_f6b190_2 {
    void sub_0f34470(void*, void*);
};
struct C_f6b190 {
    void f_f6b190();
    char _0[0x90];
    void* m90;
    Owner* m98;
    C_f6b190_1* ma0;
    void* ma8;
    Owner* mb0;
    C_f6b190_1* mb8;
    void* mc0;
    Owner* mc8;
    C_f6b190_1* md0;
    void* md8;
    Owner* me0;
    C_f6b190_1* me8;
    void* mf0;
    Owner* mf8;
    C_f6b190_1* m100;
    void* m108;
    Owner* m110;
    C_f6b190_1* m118;
    void* m120;
    Owner* m128;
    C_f6b190_1* m130;
    void* m138;
    Owner* m140;
    C_f6b190_1* m148;
    void* m150;
    Owner* m158;
    C_f6b190_1* m160;
    void* m168;
    Owner* m170;
    C_f6b190_1* m178;
    void* m180;
    Owner* m188;
    C_f6b190_1* m190;
    void* m198;
    Owner* m1a0;
    C_f6b190_1* m1a8;
    void* m1b0;
    Owner* m1b8;
    C_f6b190_1* m1c0;
    void* m1c8;
    Owner* m1d0;
    C_f6b190_1* m1d8;
    void* m1e0;
    Owner* m1e8;
    C_f6b190_1* m1f0;
    void* m1f8;
    Owner* m200;
    C_f6b190_1* m208;
    void* m210;
    Owner* m218;
    C_f6b190_1* m220;
    void* m228;
    Owner* m230;
    C_f6b190_1* m238;
    void* m240;
    Owner* m248;
    C_f6b190_1* m250;
    void* m258;
    Owner* m260;
    C_f6b190_1* m268;
    void* m270;
    Owner* m278;
    C_f6b190_1* m280;
    void* m288;
    Owner* m290;
    C_f6b190_1* m298;
    void* m2a0;
    Owner* m2a8;
    C_f6b190_1* m2b0;
    void* m2b8;
    Owner* m2c0;
    C_f6b190_1* m2c8;
    void* m2d0;
    Owner* m2d8;
    C_f6b190_1* m2e0;
    C_f6b190_2 m2e8;
    char _2e9[0xff];
    unsigned short m3e8;
};
struct C_f6b190_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6b190_3 {
    void sub_10db040(void*, void*);
};
struct C_f6b190_4 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    C_f6b190_1* m10;
};
struct C_f6b190_5 {
    void* m0;
    unsigned long m8;
};
struct C_f6b190_6 {
    void sub_0ecc6e0();
};
struct C_f6b190_7 {
    C_f6b190_3* m0;
};
struct C_f6b190_8 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16b70b5;
extern char data_16b8a57;
extern char data_16bc009;
extern char data_16bdd58;
extern char data_16c2ecc;
extern char data_16c4f59;
extern char data_16c6bc0;
extern char data_16ca233;
extern char data_16cbbef;
extern char data_16cbbfa;
extern char data_16cbc05;
extern char data_16cd5da;
extern char data_16d1027;
extern char data_16d2bdf;
extern char data_16d458e;
extern char data_16d60e8;
extern char data_16d60f3;
extern char data_16d78ae;
extern char data_16dc97f;
extern char data_16e01d3;
extern char data_16e01e4;
extern char data_16e3907;
extern char data_16e7214;
extern char data_16e721f;
extern char data_16e722f;
extern char data_16ec491;
extern char data_1b50000;
extern C_f6b190_6 data_1c971c0;
extern __attribute__((aligned(8))) C_f6b190_7 data_1c972c8;
extern C_f6b190_8 data_1cab1d8;
void C_f6b190::f_f6b190() {
    C_f6b190_1* x0_29;
    C_f6b190_2* x0_3;
    C_f6b190_1* x0_30;
    C_f6b190_1* x0_31;
    C_f6b190_1* x0_32;
    C_f6b190_1* x0_33;
    C_f6b190_1* x0_34;
    C_f6b190_1* x0_35;
    C_f6b190_1* x0_36;
    C_f6b190_1* x0_37;
    C_f6b190_1* x0_38;
    C_f6b190_1* x0_39;
    C_f6b190_3* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_17;
    Owner* x20_18;
    Owner* x20_19;
    Owner* x20_2;
    Owner* x20_20;
    Owner* x20_21;
    Owner* x20_22;
    Owner* x20_23;
    Owner* x20_24;
    Owner* x20_25;
    Owner* x20_26;
    Owner* x20_27;
    Owner* x20_28;
    Owner* x20_29;
    Owner* x20_30;
    Owner* x20_31;
    Owner* x20_32;
    Owner* x20_33;
    Owner* x20_34;
    Owner* x20_35;
    Owner* x20_36;
    Owner* x20_37;
    Owner* x20_38;
    Owner* x20_39;
    Owner* x20_4;
    Owner* x20_40;
    Owner* x20_41;
    Owner* x20_42;
    Owner* x20_43;
    Owner* x20_44;
    Owner* x20_45;
    Owner* x20_46;
    Owner* x20_47;
    Owner* x20_48;
    Owner* x20_49;
    Owner* x20_5;
    Owner* x20_50;
    Owner* x20_51;
    Owner* x20_52;
    Owner* x20_53;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    void* x8_104;
    void* x8_112;
    void* x8_12;
    void* x8_120;
    void* x8_128;
    void* x8_136;
    void* x8_144;
    void* x8_152;
    void* x8_160;
    void* x8_168;
    void* x8_176;
    void* x8_180;
    void* x8_20;
    void* x8_28;
    void* x8_36;
    void* x8_40;
    void* x8_44;
    void* x8_48;
    void* x8_52;
    void* x8_56;
    void* x8_64;
    void* x8_72;
    void* x8_80;
    void* x8_88;
    void* x8_96;
    Owner* x9_11;
    Owner* x9_14;
    Owner* x9_17;
    Owner* x9_2;
    Owner* x9_20;
    Owner* x9_23;
    Owner* x9_26;
    Owner* x9_29;
    Owner* x9_32;
    Owner* x9_35;
    Owner* x9_38;
    Owner* x9_41;
    Owner* x9_44;
    Owner* x9_47;
    Owner* x9_5;
    Owner* x9_50;
    Owner* x9_53;
    Owner* x9_56;
    Owner* x9_59;
    Owner* x9_62;
    Owner* x9_65;
    Owner* x9_68;
    Owner* x9_71;
    Owner* x9_74;
    Owner* x9_8;
    C_f6b190_4 fr18;
    C_f6b190_5 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c6_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c6_)> c6{c6_, true};
        data_1c971c0.sub_0ecc6e0();
        c6.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x20_1->sub_10db040(fr18.m0, fr18.m8);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = &m2e8;
    fr18.m0 = &data_16d60e8;
    fr18.m8 = (Owner*)10;
    x0_3->sub_0f34470(this, &fr18);
    fr8.m0 = &data_16cbbef;
    fr8.m8 = 10;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_12 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m90 = x8_12;
    x20_4 = m98;
    m98 = x9_2;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x20_5 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    fr8.m0 = &data_16e3907;
    fr8.m8 = 12;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_20 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    ma8 = x8_20;
    x20_6 = mb0;
    mb0 = x9_5;
    if (x20_6) {
        x20_6->__release_shared();
    }
    x20_7 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    fr8.m0 = &data_16c6bc0;
    fr8.m8 = 13;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_28 = fr18.m0;
    x9_8 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    mc0 = x8_28;
    x20_8 = mc8;
    mc8 = x9_8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    x20_9 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    fr8.m0 = &data_16d78ae;
    fr8.m8 = 12;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_36 = fr18.m0;
    x9_11 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    md8 = x8_36;
    x20_10 = me0;
    me0 = x9_11;
    if (x20_10) {
        x20_10->__release_shared();
    }
    x20_11 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16e7214, 10);
    x8_40 = fr18.m0;
    x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    mf0 = x8_40;
    x20_12 = mf8;
    mf8 = x9_14;
    if (x20_12) {
        x20_12->__release_shared();
    }
    x20_13 = fr18.m8;
    m100 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_13) {
        x20_13->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16c4f59, 10);
    x8_44 = fr18.m0;
    x9_17 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m108 = x8_44;
    x20_14 = m110;
    m110 = x9_17;
    if (x20_14) {
        x20_14->__release_shared();
    }
    x20_15 = fr18.m8;
    m118 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_15) {
        x20_15->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16e01d3, 9);
    x8_48 = fr18.m0;
    x9_20 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m120 = x8_48;
    x20_16 = m128;
    m128 = x9_20;
    if (x20_16) {
        x20_16->__release_shared();
    }
    x20_17 = fr18.m8;
    m130 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_17) {
        x20_17->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16d60f3, 10);
    x8_52 = fr18.m0;
    x9_23 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m138 = x8_52;
    x20_18 = m140;
    m140 = x9_23;
    if (x20_18) {
        x20_18->__release_shared();
    }
    x20_19 = fr18.m8;
    m148 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_19) {
        x20_19->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16d458e, 7);
    x8_56 = fr18.m0;
    x9_26 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m150 = x8_56;
    x20_20 = m158;
    m158 = x9_26;
    if (x20_20) {
        x20_20->__release_shared();
    }
    x20_21 = fr18.m8;
    m160 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_21) {
        x20_21->__release_shared();
    }
    fr8.m0 = &data_16c2ecc;
    fr8.m8 = 11;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_64 = fr18.m0;
    x9_29 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m168 = x8_64;
    x20_22 = m170;
    m170 = x9_29;
    if (x20_22) {
        x20_22->__release_shared();
    }
    x20_23 = fr18.m8;
    m178 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_23) {
        x20_23->__release_shared();
    }
    fr8.m0 = &data_16e722f;
    fr8.m8 = 12;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_72 = fr18.m0;
    x9_32 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m180 = x8_72;
    x20_24 = m188;
    m188 = x9_32;
    if (x20_24) {
        x20_24->__release_shared();
    }
    x20_25 = fr18.m8;
    m190 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_25) {
        x20_25->__release_shared();
    }
    fr8.m0 = &data_16ca233;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_80 = fr18.m0;
    x9_35 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m198 = x8_80;
    x20_26 = m1a0;
    m1a0 = x9_35;
    if (x20_26) {
        x20_26->__release_shared();
    }
    x20_27 = fr18.m8;
    m1a8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_27) {
        x20_27->__release_shared();
    }
    fr8.m0 = &data_16dc97f;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_88 = fr18.m0;
    x9_38 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m1b0 = x8_88;
    x20_28 = m1b8;
    m1b8 = x9_38;
    if (x20_28) {
        x20_28->__release_shared();
    }
    x20_29 = fr18.m8;
    m1c0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_29) {
        x20_29->__release_shared();
    }
    fr8.m0 = &data_16cbbfa;
    fr8.m8 = 10;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_96 = fr18.m0;
    x9_41 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m1c8 = x8_96;
    x20_30 = m1d0;
    m1d0 = x9_41;
    if (x20_30) {
        x20_30->__release_shared();
    }
    x20_31 = fr18.m8;
    m1d8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_31) {
        x20_31->__release_shared();
    }
    fr8.m0 = &data_16bdd58;
    fr8.m8 = 10;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_104 = fr18.m0;
    x9_44 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m1e0 = x8_104;
    x20_32 = m1e8;
    m1e8 = x9_44;
    if (x20_32) {
        x20_32->__release_shared();
    }
    x20_33 = fr18.m8;
    m1f0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_33) {
        x20_33->__release_shared();
    }
    fr8.m0 = &data_16e721f;
    fr8.m8 = 15;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_112 = fr18.m0;
    x9_47 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m1f8 = x8_112;
    x20_34 = m200;
    m200 = x9_47;
    if (x20_34) {
        x20_34->__release_shared();
    }
    x20_35 = fr18.m8;
    m208 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_35) {
        x20_35->__release_shared();
    }
    fr8.m0 = &data_16b8a57;
    fr8.m8 = 8;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_120 = fr18.m0;
    x9_50 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m210 = x8_120;
    x20_36 = m218;
    m218 = x9_50;
    if (x20_36) {
        x20_36->__release_shared();
    }
    x20_37 = fr18.m8;
    m220 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_37) {
        x20_37->__release_shared();
    }
    fr8.m0 = &data_16b70b5;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_128 = fr18.m0;
    x9_53 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m228 = x8_128;
    x20_38 = m230;
    m230 = x9_53;
    if (x20_38) {
        x20_38->__release_shared();
    }
    x20_39 = fr18.m8;
    m238 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_39) {
        x20_39->__release_shared();
    }
    fr8.m0 = &data_16d2bdf;
    fr8.m8 = 14;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_136 = fr18.m0;
    x9_56 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m240 = x8_136;
    x20_40 = m248;
    m248 = x9_56;
    if (x20_40) {
        x20_40->__release_shared();
    }
    x20_41 = fr18.m8;
    m250 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_41) {
        x20_41->__release_shared();
    }
    fr8.m0 = &data_16d1027;
    fr8.m8 = 15;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_144 = fr18.m0;
    x9_59 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m258 = x8_144;
    x20_42 = m260;
    m260 = x9_59;
    if (x20_42) {
        x20_42->__release_shared();
    }
    x20_43 = fr18.m8;
    m268 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_43) {
        x20_43->__release_shared();
    }
    fr8.m0 = &data_16bc009;
    fr8.m8 = 8;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_152 = fr18.m0;
    x9_62 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m270 = x8_152;
    x20_44 = m278;
    m278 = x9_62;
    if (x20_44) {
        x20_44->__release_shared();
    }
    x20_45 = fr18.m8;
    m280 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_45) {
        x20_45->__release_shared();
    }
    fr8.m0 = &data_16cbc05;
    fr8.m8 = 9;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_160 = fr18.m0;
    x9_65 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m288 = x8_160;
    x20_46 = m290;
    m290 = x9_65;
    if (x20_46) {
        x20_46->__release_shared();
    }
    x20_47 = fr18.m8;
    m298 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_47) {
        x20_47->__release_shared();
    }
    fr8.m0 = &data_16e01e4;
    fr8.m8 = 6;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_168 = fr18.m0;
    x9_68 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2a0 = x8_168;
    x20_48 = m2a8;
    m2a8 = x9_68;
    if (x20_48) {
        x20_48->__release_shared();
    }
    x20_49 = fr18.m8;
    m2b0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_49) {
        x20_49->__release_shared();
    }
    fr8.m0 = &data_16ec491;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_176 = fr18.m0;
    x9_71 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2b8 = x8_176;
    x20_50 = m2c0;
    m2c0 = x9_71;
    if (x20_50) {
        x20_50->__release_shared();
    }
    x20_51 = fr18.m8;
    m2c8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_51) {
        x20_51->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16cd5da, 12);
    x8_180 = fr18.m0;
    x9_74 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m2d0 = x8_180;
    x20_52 = m2d8;
    m2d8 = x9_74;
    if (x20_52) {
        x20_52->__release_shared();
    }
    x20_53 = fr18.m8;
    m2e0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_53) {
        x20_53->__release_shared();
    }
    x0_29 = m190;
    x0_29->v4(0);
    x0_30 = m1a8;
    x0_30->v4(0);
    x0_31 = m1c0;
    x0_31->v4(0);
    x0_32 = m1d8;
    x0_32->v4(0);
    x0_33 = m1f0;
    x0_33->v4(0);
    x0_34 = m220;
    x0_34->v4(0);
    x0_35 = m250;
    x0_35->v4(0);
    x0_36 = m2b0;
    x0_36->v4(0);
    x0_37 = m2c8;
    x0_37->v4(0);
    x0_38 = m178;
    x0_38->v24(1.0f);
    x0_39 = m268;
    x0_39->v24(1.0f);
    m3e8 = 0;
}
}

namespace at_f6c780 {
struct C_f6c780;
struct C_f6c780_1;
struct C_f6c780_2;
struct C_f6c780_3;
struct C_f6c780_4;
struct C_f6c780_5;
struct C_f6c780_6;
struct C_f6c780 {
    void f_f6c780(unsigned p1);
    char _0[0x160];
    C_f6c780_1* m160;
    char _168[0x10];
    C_f6c780_2* m178;
    char _180[0xa0];
    C_f6c780_3* m220;
    char _228[0x10];
    C_f6c780_4* m238;
    char _240[0x190];
    void* m3d0;
    unsigned m3d8;
};
struct C_f6c780_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f6c780_2 {
    C_f6c780_5* m0;
};
struct TC_f6c780_3 {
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
    virtual void v24(float);
};
struct C_f6c780_3 {
    C_f6c780_6* m0;
};
struct C_f6c780_4 {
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
    virtual void v26(float, float);
};
struct C_f6c780_5 {
    char _0[0x20];
    void* m20;
};
struct C_f6c780_6 {
    char _0[0x20];
    void* m20;
};
void C_f6c780::f_f6c780(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 0) {
        C_f6c780_1* x8_1 = m160;
        m3d8 = (unsigned)x1;
        void* x10_1 = m3d0;
        unsigned x9_1 = x8_1->m58;
        if (x10_1) {
            x8_1->m58 = x9_1 | 1;
        } else {
            x8_1->m58 = x9_1 & 254;
            C_f6c780_2* x0_2 = m178;
            void* x8_4 = x0_2->m0->m20;
            ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
            C_f6c780_3* x0_3 = m220;
            void* x8_6 = x0_3->m0->m20;
            ((float (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 1);
            ((TC_f6c780_3*)m220)->v24(1.0f);
        }
        float s1_1 = -1.0f;
        m238->v26((float)(unsigned)x1 + s1_1, s1_1);
        return;
    }
}
}

namespace at_f6cb50 {
struct C_f6cb50;
struct C_f6cb50_1;
struct C_f6cb50_2;
struct C_f6cb50 {
    V4 f_f6cb50();
    char _0[0xf8];
    C_f6cb50_1* mf8;
    C_f6cb50_2* m100;
};
struct C_f6cb50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f6cb50_2 {
    char _0[0x30];
    float m30;
    float m34;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
V4 C_f6cb50::f_f6cb50() {
    C_f6cb50_1* x19_1 = mf8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    C_f6cb50_2* x8_2 = m100;
    V4 q0_2 = vSet(vOne(x8_2->m30), 1, x8_2->m34);
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        q0_2 = q0_2;
    }
    return q0_2;
}
}

namespace at_f6cd50 {
struct C_f6cd50_1;
struct C_f6cd50_2;
struct C_f6cd50_3;
struct C_f6cd50;
struct C_f6cd50_4;
struct C_f6cd50_5;
struct C_f6cd50_6;
struct C_f6cd50_7;
struct C_f6cd50_8;
struct C_f6cd50_9;
struct C_f6cd50_10;
struct C_f6cd50_11;
struct C_f6cd50_12;
struct C_f6cd50_13;
struct C_f6cd50_14;
struct C_f6cd50_15;
struct C_f6cd50_1 {
    void sub_0f34470(void*, void*);
};
struct C_f6cd50_2 {
    void sub_0f34470(void*, void*);
};
struct C_f6cd50_3 {
    void sub_0f34470(void*, void*);
};
struct C_f6cd50 {
    void sub_0f6da00(unsigned, unsigned);
    void f_f6cd50();
    char _0[0x90];
    void* m90;
    Owner* m98;
    C_f6cd50_15* ma0;
    void* ma8;
    Owner* mb0;
    C_f6cd50_15* mb8;
    void* mc0;
    Owner* mc8;
    C_f6cd50_15* md0;
    void* md8;
    Owner* me0;
    C_f6cd50_15* me8;
    void* mf0;
    Owner* mf8;
    C_f6cd50_15* m100;
    void* m108;
    Owner* m110;
    C_f6cd50_15* m118;
    void* m120;
    Owner* m128;
    C_f6cd50_15* m130;
    void* m138;
    Owner* m140;
    C_f6cd50_15* m148;
    void* m150;
    Owner* m158;
    C_f6cd50_15* m160;
    char _168[0x18];
    void* m180;
    Owner* m188;
    C_f6cd50_15* m190;
    void* m198;
    Owner* m1a0;
    C_f6cd50_15* m1a8;
    C_f6cd50_1 m1b0;
    char _1b1[0x3f7];
    C_f6cd50_2 m5a8;
    char _5a9[0xe7];
    C_f6cd50_6* m690;
    char _698[0x10];
    C_f6cd50_7* m6a8;
    char _6b0[0x10];
    C_f6cd50_4* m6c0;
    char _6c8[0x10];
    C_f6cd50_5* m6d8;
    char _6e0[0xf8];
    unsigned char m7d8;
    char _7d9[0x187];
    C_f6cd50_3 m960;
    char _961[0xe7];
    C_f6cd50_10* ma48;
    char _a50[0x10];
    C_f6cd50_11* ma60;
    char _a68[0x10];
    C_f6cd50_8* ma78;
    char _a80[0x10];
    C_f6cd50_9* ma90;
    char _a98[0xf8];
    unsigned char mb90;
    char _b91[0x1f];
    void* mbb0;
    double mbb8;
    double mbc0;
    double mbc8;
    double mbd0;
};
struct C_f6cd50_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6cd50_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6cd50_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6cd50_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6cd50_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6cd50_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6cd50_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6cd50_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6cd50_12 {
    char _0[0x30];
    float m30;
    float m34;
};
struct C_f6cd50_13 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    C_f6cd50_15* m10;
};
struct C_f6cd50_14 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    C_f6cd50_12* m10;
};
struct C_f6cd50_15 {
    char _0[0x50];
    void* m50;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16b70bb;
extern char data_16b8a60;
extern char data_16c2ee2;
extern char data_16c6bce;
extern char data_16c6bdc;
extern char data_16c6bea;
extern char data_16ca23d;
extern char data_16ca24c;
extern char data_16ca259;
extern char data_16cbc0f;
extern char data_16cbc1e;
extern char data_16cd606;
extern char data_16d45e3;
extern char data_16d611d;
extern char data_16d94dc;
extern char data_16d9501;
extern char data_16db071;
extern char data_16db075;
extern char data_16e1bff;
void C_f6cd50::f_f6cd50() {
    C_f6cd50_1* x0_11;
    C_f6cd50_2* x0_12;
    C_f6cd50_3* x0_13;
    C_f6cd50_4* x0_14;
    C_f6cd50_5* x0_15;
    C_f6cd50_4* x0_16;
    C_f6cd50_6* x0_17;
    C_f6cd50_7* x0_18;
    C_f6cd50_6* x0_19;
    C_f6cd50_8* x0_20;
    C_f6cd50_9* x0_21;
    C_f6cd50_8* x0_22;
    C_f6cd50_10* x0_23;
    C_f6cd50_11* x0_24;
    C_f6cd50_10* x0_25;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_17;
    Owner* x20_18;
    Owner* x20_19;
    Owner* x20_2;
    Owner* x20_20;
    Owner* x20_21;
    Owner* x20_22;
    Owner* x20_24;
    Owner* x20_25;
    Owner* x20_26;
    Owner* x20_27;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    C_f6cd50_12* x8_125;
    C_f6cd50_12* x8_128;
    C_f6cd50_12* x8_131;
    C_f6cd50_12* x8_134;
    void* x8_15;
    void* x8_24;
    void* x8_33;
    void* x8_42;
    void* x8_51;
    void* x8_6;
    void* x8_60;
    void* x8_69;
    void* x8_78;
    void* x8_82;
    void* x8_86;
    Owner* x9_10;
    Owner* x9_14;
    Owner* x9_18;
    Owner* x9_2;
    Owner* x9_22;
    Owner* x9_26;
    Owner* x9_30;
    Owner* x9_34;
    Owner* x9_37;
    Owner* x9_40;
    Owner* x9_6;
    C_f6cd50_13 fr18;
    C_f6cd50_14 fr0;
    fr0.m0 = &data_16c2ee2;
    fr0.m8 = (Owner*)2;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_6 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m90 = x8_6;
    x20_1 = m98;
    m98 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.m0 = &data_16d9501;
    fr0.m8 = (Owner*)4;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_15 = fr18.m0;
    x9_6 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    ma8 = x8_15;
    x20_3 = mb0;
    mb0 = x9_6;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr0.m0 = &data_16d611d;
    fr0.m8 = (Owner*)3;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_24 = fr18.m0;
    x9_10 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    mc0 = x8_24;
    x20_5 = mc8;
    mc8 = x9_10;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr0.m0 = &data_16d94dc;
    fr0.m8 = (Owner*)4;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_33 = fr18.m0;
    x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    md8 = x8_33;
    x20_7 = me0;
    me0 = x9_14;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr0.m0 = &data_16d45e3;
    fr0.m8 = (Owner*)4;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_42 = fr18.m0;
    x9_18 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    mf0 = x8_42;
    x20_9 = mf8;
    mf8 = x9_18;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr18.m8;
    m100 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr0.m0 = &data_16db071;
    fr0.m8 = (Owner*)3;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_51 = fr18.m0;
    x9_22 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m108 = x8_51;
    x20_11 = m110;
    m110 = x9_22;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = fr18.m8;
    m118 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    fr0.m0 = &data_16cd606;
    fr0.m8 = (Owner*)6;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_60 = fr18.m0;
    x9_26 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m120 = x8_60;
    x20_13 = m128;
    m128 = x9_26;
    if (x20_13) {
        x20_13->__release_shared();
    }
    x20_14 = fr18.m8;
    m130 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    fr0.m0 = &data_16db075;
    fr0.m8 = (Owner*)9;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_69 = fr18.m0;
    x9_30 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m138 = x8_69;
    x20_15 = m140;
    m140 = x9_30;
    if (x20_15) {
        x20_15->__release_shared();
    }
    x20_16 = fr18.m8;
    m148 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    fr0.m0 = &data_16b8a60;
    fr0.m8 = (Owner*)11;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr0);
    x8_78 = fr18.m0;
    x9_34 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m150 = x8_78;
    x20_17 = m158;
    m158 = x9_34;
    if (x20_17) {
        x20_17->__release_shared();
    }
    x20_18 = fr18.m8;
    m160 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16ca23d, 14);
    x8_82 = fr18.m0;
    x9_37 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m180 = x8_82;
    x20_19 = m188;
    m188 = x9_37;
    if (x20_19) {
        x20_19->__release_shared();
    }
    x20_20 = fr18.m8;
    m190 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_20) {
        x20_20->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16c6bce, 13);
    x8_86 = fr18.m0;
    x9_40 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m198 = x8_86;
    x20_21 = m1a0;
    m1a0 = x9_40;
    if (x20_21) {
        x20_21->__release_shared();
    }
    x20_22 = fr18.m8;
    m1a8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_22) {
        x20_22->__release_shared();
    }
    x0_11 = &m1b0;
    fr18.m0 = &data_16e1bff;
    fr18.m8 = (Owner*)12;
    x0_11->sub_0f34470(this, &fr18);
    x0_12 = &m5a8;
    fr18.m0 = &data_16cbc0f;
    fr18.m8 = (Owner*)14;
    x0_12->sub_0f34470(this, &fr18);
    x0_13 = &m960;
    fr18.m0 = &data_16c6bdc;
    fr18.m8 = (Owner*)13;
    x0_13->sub_0f34470(this, &fr18);
    x0_14 = m6c0;
    x0_14->v4(1);
    x0_15 = m6d8;
    x0_15->v4(0);
    x0_16 = m6c0;
    x0_16->v24(1.0f);
    x0_17 = m690;
    m7d8 = 1;
    x0_17->v4(1);
    x0_18 = m6a8;
    x0_18->v4(0);
    x0_19 = m690;
    x0_19->v24(1.0f);
    x0_20 = ma78;
    x0_20->v4(1);
    x0_21 = ma90;
    x0_21->v4(0);
    x0_22 = ma78;
    x0_22->v24(1.0f);
    x0_23 = ma48;
    mb90 = 1;
    x0_23->v4(1);
    x0_24 = ma60;
    x0_24->v4(0);
    x0_25 = ma48;
    x0_25->v24(1.0f);
    fr18.sub_0e7ff40(this, &data_16ca24c, 12);
    mbb0 = fr18.m10->m50;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_28e = fr18.m8;
        if (x20_28e) {
            x20_28e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr0.sub_0e7ff40(this, &data_16ca259, 16);
    x20_24 = fr0.m8;
    x8_125 = fr0.m10;
    mbb8 = vGetD(vSet(vOne(x8_125->m30), 1, x8_125->m34));
    if (x20_24) {
        x20_24->__release_shared();
    }
    {
    auto c29_ = [&]() INLINE {
    };
    Guard<decltype(c29_)> c29{c29_, true};
    fr0.sub_0e7ff40(this, &data_16cbc1e, 16);
    c29.on = false;
    }
    x20_25 = fr0.m8;
    x8_128 = fr0.m10;
    mbc0 = vGetD(vSet(vOne(x8_128->m30), 1, x8_128->m34));
    if (x20_25) {
        x20_25->__release_shared();
    }
    {
    auto c30_ = [&]() INLINE {
    };
    Guard<decltype(c30_)> c30{c30_, true};
    fr0.sub_0e7ff40(this, &data_16b70bb, 15);
    c30.on = false;
    }
    x20_26 = fr0.m8;
    x8_131 = fr0.m10;
    mbc8 = vGetD(vSet(vOne(x8_131->m30), 1, x8_131->m34));
    if (x20_26) {
        x20_26->__release_shared();
    }
    {
    auto c31_ = [&]() INLINE {
    };
    Guard<decltype(c31_)> c31{c31_, true};
    fr0.sub_0e7ff40(this, &data_16c6bea, 14);
    c31.on = false;
    }
    x20_27 = fr0.m8;
    x8_134 = fr0.m10;
    mbd0 = vGetD(vSet(vOne(x8_134->m30), 1, x8_134->m34));
    if (x20_27) {
        x20_27->__release_shared();
    }
    {
    auto c32_ = [&]() INLINE {
    };
    Guard<decltype(c32_)> c32{c32_, true};
    sub_0f6da00(0, 1);
    c32.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr18.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f6db20 {
struct C_f6db20_8;
struct C_f6db20_9;
struct C_f6db20_7;
struct C_f6db20_6;
struct C_f6db20;
struct C_f6db20_1;
struct C_f6db20_2;
struct C_f6db20_3;
struct C_f6db20_4;
struct C_f6db20_5;
struct C_f6db20_8 {
    void sub_0f6c4a0(void*);
};
struct C_f6db20_9 {
    void sub_0f69df0(void*);
};
struct C_f6db20_7 {
    void sub_0f63830(void*, void*);
};
struct C_f6db20_6 {
};
struct C_f6db20 {
    void f_f6db20();
    char _0[0xe8];
    C_f6db20_3* me8;
    char _f0[0x10];
    C_f6db20_4* m100;
    char _108[0x10];
    C_f6db20_5* m118;
    C_f6db20_6 m120;
    char _121[0xf];
    C_f6db20_1* m130;
    char _138[0x30];
    C_f6db20_7 m168;
    char _169[0x47];
    C_f6db20_8 m1b0;
    char _1b1[0x3f7];
    C_f6db20_9 m5a8;
    char _5a9[0x5ef];
    void* mb98;
    Owner* mba0;
    void* mba8;
    char _bb0[0x2c];
    unsigned mbdc;
    unsigned char mbe0;
};
struct C_f6db20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6db20_2 {
    void* m0;
    void* m8;
    void* m10;
};
struct C_f6db20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6db20_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6db20_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f6db20::f_f6db20() {
    Owner* x20_1;
    C_f6db20_1* x2_1;
    C_f6db20_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (mba8) {
        fr8.m8 = nullptr;
        fr8.m10 = nullptr;
        fr8.m0 = nullptr;
        cw.on = true;
        m1b0.sub_0f6c4a0(&fr8);
        cw.on = false;
        fr8.m8 = nullptr;
        fr8.m10 = nullptr;
        fr8.m0 = nullptr;
        {
        auto c14_ = [&]() INLINE {
        };
        Guard<decltype(c14_)> c14{c14_, true};
        m5a8.sub_0f69df0(&fr8);
        c14.on = false;
        }
    }
    me8->v4(0);
    m100->v4(0);
    m118->v4(0);
    m130->v4(1);
    m130->v24(1.0f);
    x20_1 = mba0;
    mb98 = nullptr;
    mba0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x2_1 = m130;
    mba8 = nullptr;
    mbdc = 0;
    m168.sub_0f63830(&m120, x2_1);
    mbe0 = 0;
}
}

namespace at_f6e060 {
struct C_f6e060_8;
struct C_f6e060_9;
struct C_f6e060_7;
struct C_f6e060_5;
struct C_f6e060;
struct C_f6e060_1;
struct C_f6e060_2;
struct C_f6e060_3;
struct C_f6e060_4;
struct C_f6e060_6;
struct C_f6e060_8 {
    void sub_0f6c4a0(void*);
};
struct C_f6e060_9 {
    void sub_0f69df0(void*);
};
struct C_f6e060_7 {
    void sub_0f63830(void*, void*);
};
struct C_f6e060_5 {
};
struct C_f6e060 {
    void f_f6e060();
    char _0[0xe8];
    C_f6e060_3* me8;
    char _f0[0x10];
    C_f6e060_4* m100;
    C_f6e060_5 m108;
    char _109[0xf];
    C_f6e060_1* m118;
    char _120[0x10];
    C_f6e060_6* m130;
    char _138[0x30];
    C_f6e060_7 m168;
    char _169[0x47];
    C_f6e060_8 m1b0;
    char _1b1[0x3f7];
    C_f6e060_9 m5a8;
    char _5a9[0x5ef];
    void* mb98;
    Owner* mba0;
    void* mba8;
    char _bb0[0x2c];
    unsigned mbdc;
    unsigned char mbe0;
};
struct C_f6e060_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f6e060_2 {
    void* m0;
    void* m8;
    void* m10;
};
struct C_f6e060_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6e060_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f6e060_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f6e060::f_f6e060() {
    Owner* x20_1;
    C_f6e060_1* x2_1;
    C_f6e060_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (mbe0 != 0) {
        if (mba8) {
            fr8.m8 = nullptr;
            fr8.m10 = nullptr;
            fr8.m0 = nullptr;
            cw.on = true;
            m1b0.sub_0f6c4a0(&fr8);
            cw.on = false;
            fr8.m8 = nullptr;
            fr8.m10 = nullptr;
            fr8.m0 = nullptr;
            {
            auto c14_ = [&]() INLINE {
            };
            Guard<decltype(c14_)> c14{c14_, true};
            m5a8.sub_0f69df0(&fr8);
            c14.on = false;
            }
        }
        me8->v4(0);
        m100->v4(0);
        m118->v4(1);
        m130->v4(0);
        m118->v24(1.0f);
        x20_1 = mba0;
        mb98 = nullptr;
        mba0 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x2_1 = m118;
        mba8 = nullptr;
        mbdc = 0;
        m168.sub_0f63830(&m108, x2_1);
        mbe0 = 0;
    }
}
}

namespace at_f6e190 {
struct C_f6e190_1;
struct C_f6e190_2;
struct C_f6e190;
struct C_f6e190_1 {
    void sub_0f6c830();
};
struct C_f6e190_2 {
    void sub_0f6a330();
};
struct C_f6e190 {
    void f_f6e190();
    char _0[0x1b0];
    C_f6e190_1 m1b0;
    char _1b1[0x3f7];
    C_f6e190_2 m5a8;
    char _5a9[0x5ff];
    void* mba8;
    char _bb0[0x2c];
    unsigned mbdc;
};
void C_f6e190::f_f6e190() {
    if (mba8 && mbdc != 0) {
        m1b0.sub_0f6c830();
        m5a8.sub_0f6a330();
        mbdc = 0;
    }
}
}

namespace at_f6e260 {
struct C_f6e260_0 {
    char _0[0x20];
    float m20;
    unsigned char m24;
};
unsigned sub_114c910(unsigned);
unsigned long f_f6e260(C_f6e260_0* x0) {
    if (x0) {
        if (x0->m24 != 0) {
            return (unsigned long)(x0->m20 == (float)(sub_114c910((unsigned)(unsigned long)x0) & 65535));
        }
        return 1;
    }
    return 1;
}
}

namespace at_f6e7a0 {
struct C_f6e7a0;
struct C_f6e7a0_1;
struct C_f6e7a0_2;
struct C_f6e7a0_3;
struct C_f6e7a0 {
    void f_f6e7a0();
    char _0[0x100];
    C_f6e7a0_1* m100;
    char _108[0x50];
    Owner* m158;
    C_f6e7a0_3* m160;
    unsigned char m168;
};
struct C_f6e7a0_1 {
    char _0[0x50];
    float m50;
    char _54[0x4];
    unsigned char m58;
};
struct C_f6e7a0_2 {
    float m0;
    char _4[0x4];
    float m8;
    char _c[0x4];
};
struct C_f6e7a0_3 {
    char _0[0x30];
    float m30;
};
void lib_placedv_36(void*, void*) __asm__("placedv:36");
void C_f6e7a0::f_f6e7a0() {
    float s0_2;
    float s0_3;
    float s8_1;
    Owner* x19_1;
    C_f6e7a0_1* x8_7;
    C_f6e7a0_2 fr0;
    if (m168 != 0) {
        x19_1 = m158;
        if (x19_1) {
            x19_1->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        put<36>(&fr0, m160);
        c4.on = false;
        }
        s8_1 = fr0.m8 - fr0.m0;
        if (x19_1) {
            x19_1->__release_shared();
        }
        s0_2 = m160->m30;
        x8_7 = m100;
        s0_3 = (s0_2 > 0.0f ? s0_2 : -s0_2);
        x8_7->m58 = x8_7->m58 | 16;
        x8_7->m50 = s8_1 + (s0_3 + s0_3);
        m168 = 0;
    }
}
}

}
// family 0x0f603a0 _ZN3per9at_f603a08f_f603a0EPv
// family 0x0f605f0 _ZN3per9at_f605f08f_f605f0Emjjm
// family 0x0f606e0 _ZN3per9at_f606e08C_f606e08f_f606e0EPNS0_10C_f606e0_3Eb
// family 0x0f60820 _ZN3per9at_f608208C_f608208f_f60820EPNS0_10C_f60820_3E
// family 0x0f60890 _ZN3per9at_f608908f_f60890EPNS0_10C_f60890_3EPvjj
// family 0x0f60b60 _ZN3per9at_f60b608C_f60b608f_f60b60EPNS0_10C_f60b60_2E
// family 0x0f60bb0 _ZN3per9at_f60bb08C_f60bb08f_f60bb0Ej
// family 0x0f60d20 _ZN3per9at_f60d208C_f60d208f_f60d20EPNS0_10C_f60d20_3E
// family 0x0f60e00 _ZN3per9at_f60e008f_f60e00EPvPNS0_10C_f60e00_2E
// family 0x0f614c0 _ZN3per9at_f614c08f_f614c0EPNS0_10C_f614c0_2EPvj
// family 0x0f61650 _ZN3per9at_f616508C_f616508f_f61650EPv
// family 0x0f61790 _ZN3per9at_f617908C_f617908f_f61790EPNS0_10C_f61790_2EPNS0_10C_f61790_3EPNS0_10C_f61790_4E
// family 0x0f618f0 _ZN3per9at_f618f08C_f618f08f_f618f0EjPNS0_10C_f618f0_4E
// family 0x0f61980 _ZN3per9at_f619808C_f619808f_f61980Ev
// family 0x0f62590 _ZN3per9at_f625908C_f625908f_f62590Ev
// family 0x0f627e0 _ZN3per9at_f627e08C_f627e08f_f627e0Ev
// family 0x0f62820 _ZN3per9at_f628208C_f628208f_f62820Ev
// family 0x0f62850 _ZN3per9at_f628508C_f628508f_f62850Ev
// family 0x0f62900 _ZN3per9at_f629008C_f629008f_f62900EPNS0_10C_f62900_4E
// family 0x0f63190 _ZN3per9at_f631908C_f631908f_f63190Ej
// family 0x0f636b0 _ZN3per9at_f636b08C_f636b08f_f636b0Ev
// family 0x0f63770 _ZN3per9at_f637708C_f637708f_f63770Ev
// family 0x0f63c90 _ZN3per9at_f63c908C_f63c908f_f63c90Ej
// family 0x0f63ea0 _ZN3per9at_f63ea08C_f63ea08f_f63ea0Ev
// family 0x0f63f90 _ZN3per9at_f63f908f_f63f90EPNS0_10C_f63f90_1EPvS3_PNS0_10C_f63f90_2E
// family 0x0f64910 _ZN3per9at_f649108C_f649108f_f64910Ev
// family 0x0f650b0 _ZN3per9at_f650b08C_f650b08f_f650b0Ev
// family 0x0f65be0 _ZN3per9at_f65be08C_f65be08f_f65be0Ev
// family 0x0f665f0 _ZN3per9at_f665f08C_f665f08f_f665f0Ev
// family 0x0f66a00 _ZN3per9at_f66a008C_f66a008f_f66a00Eff
// family 0x0f67950 _ZN3per9at_f679508C_f679508f_f67950Ev
// family 0x0f679f0 _ZN3per9at_f679f08C_f679f08f_f679f0Ev
// family 0x0f683a0 _ZN3per9at_f683a08C_f683a08f_f683a0Ej
// family 0x0f68470 _ZN3per9at_f684708C_f684708f_f68470Ev
// family 0x0f68560 _ZN3per9at_f685608C_f685608f_f68560EPNS0_10C_f68560_2E
// family 0x0f69270 _ZN3per9at_f692708C_f692708f_f69270Ev
// family 0x0f6a1c0 _ZN3per9at_f6a1c08C_f6a1c08f_f6a1c0Ej
// family 0x0f6a330 _ZN3per9at_f6a3308C_f6a3308f_f6a330Ev
// family 0x0f6b190 _ZN3per9at_f6b1908C_f6b1908f_f6b190Ev
// family 0x0f6c780 _ZN3per9at_f6c7808C_f6c7808f_f6c780Ej
// family 0x0f6cb50 _ZN3per9at_f6cb508C_f6cb508f_f6cb50Ev
// family 0x0f6cd50 _ZN3per9at_f6cd508C_f6cd508f_f6cd50Ev
// family 0x0f6db20 _ZN3per9at_f6db208C_f6db208f_f6db20Ev
// family 0x0f6e060 _ZN3per9at_f6e0608C_f6e0608f_f6e060Ev
// family 0x0f6e190 _ZN3per9at_f6e1908C_f6e1908f_f6e190Ev
// family 0x0f6e260 _ZN3per9at_f6e2608f_f6e260EPNS0_10C_f6e260_0E
// family 0x0f6e7a0 _ZN3per9at_f6e7a08C_f6e7a08f_f6e7a0Ev
