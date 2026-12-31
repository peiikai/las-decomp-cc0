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
namespace at_a078c0 {
struct C_a078c0;
struct C_a078c0_1;
struct C_a078c0_2;
struct C_a078c0 {
    void f_a078c0();
    char _0[0x8];
    C_a078c0_1* m8;
    void* m10;
    C_a078c0_2* m18;
};
struct C_a078c0_1 {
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
};
struct C_a078c0_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_a078c0::f_a078c0() {
    C_a078c0_1* x8_1 = m8;
    void* x20_1 = m10;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_a078c0_1* x0_1 = m8;
        x0_1->v18();
    }
    m18->m58 = 1;
}
}

namespace at_a07f90 {
struct C_a07f90_0;
struct C_a07f90_1;
struct C_a07f90_0 {
    C_a07f90_1* m0;
};
struct C_a07f90_1 {
    char _0[0x180];
    unsigned char m180;
};
bool sub_09563d0(unsigned, void*, void*);
unsigned f_a07f90(unsigned p0, C_a07f90_0* x1, void* x2) {
    unsigned x0_2;
    if (sub_09563d0(p0, x1, x2)) {
        x0_2 = 1;
        x1->m0->m180 = 5;
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_a08080 {
struct C_a08080;
struct C_a08080_1;
struct C_a08080_2;
struct C_a08080_3;
struct C_a08080_4;
struct C_a08080_5;
struct C_a08080_6;
struct C_a08080 {
    unsigned f_a08080(C_a08080_5* x1, C_a08080_6* x2);
    void* m0;
};
struct C_a08080_1 {
    unsigned char m0;
};
struct C_a08080_2 {
    unsigned char m0;
};
struct C_a08080_3 {
    unsigned char m0;
};
struct C_a08080_4 {
    void* m0;
};
struct C_a08080_5 {
    void sub_0a08150(void*);
    void sub_0a081d0(void*);
};
struct C_a08080_6 {
    C_a08080_3* m0;
    void* m8;
};
extern C_a08080_1 data_16cec25;
extern char data_16cec3a;
extern C_a08080_2 data_16d4224;
extern char data_16d423f;
unsigned C_a08080::f_a08080(C_a08080_5* x1, C_a08080_6* x2) {
    unsigned x0_2;
    void* x10_1;
    void* x11_1;
    C_a08080_1* x11_3;
    C_a08080_2* x11_5;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    C_a08080_3* x9_1;
    C_a08080_4 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto La080d0;
    }
n1:;
    x11_1 = x2->m8;
    x10_1 = m0;
    if ((unsigned long)x11_1 != 21) {
        goto La080f8;
    }
n2:;
    x11_3 = &data_16cec25;
La080b8:;
    if (x11_3 >= (__typeof__(x11_3))&data_16cec3a) {
        goto La080d8;
    }
n3:;
    x13_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x14_1 = x11_3->m0;
    x11_3 = x11_3 + 1;
    if (x13_1 == x14_1) {
        goto La080b8;
    }
La080d0:;
    x0_2 = 0;
    goto La080ec;
La080d8:;
    fr8.m0 = x10_1;
    x1->sub_0a08150(&fr8);
La080e8:;
    x0_2 = 1;
La080ec:;
    return x0_2;
La080f8:;
    if ((unsigned long)x11_1 != 27) {
        goto La080d0;
    }
n5:;
    x11_5 = &data_16d4224;
La08110:;
    if (x11_5 >= (__typeof__(x11_5))&data_16d423f) {
        goto La08130;
    }
n6:;
    x13_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x0_2 = 0;
    x14_2 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_2) {
        goto La08110;
    }
    goto La080ec;
La08130:;
    fr8.m0 = x10_1;
    x1->sub_0a081d0(&fr8);
    goto La080e8;
}
}

namespace at_a0ae10 {
struct C_a0ae10;
struct C_a0ae10_1;
struct C_a0ae10_2;
struct C_a0ae10_3;
struct C_a0ae10 {
    void f_a0ae10();
    char _0[0x2a8];
    C_a0ae10_1* m2a8;
};
struct C_a0ae10_1 {
    char _0[0x90];
    unsigned m90;
    char _94[0x114];
    C_a0ae10_2* m1a8;
    C_a0ae10_3* m1b0;
};
struct C_a0ae10_2 {
    char _0[0xf4];
    unsigned char mf4;
};
struct C_a0ae10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_a0ae10::f_a0ae10() {
    C_a0ae10_1* x9_1 = m2a8;
    C_a0ae10_2* x8_1 = x9_1->m1a8;
    C_a0ae10_3* x19_1 = x9_1->m1b0;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        x8_1->mf4 = m2a8->m90 != 2;
        if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        return;
    }
    x8_1->mf4 = x9_1->m90 != 2;
}
}

namespace at_a0b4c0 {
struct C_a0b4c0;
struct C_a0b4c0_1;
struct C_a0b4c0_2;
struct C_a0b4c0_9;
struct C_a0b4c0_3;
struct C_a0b4c0_4;
struct C_a0b4c0_5;
struct C_a0b4c0_6;
struct C_a0b4c0_7;
struct C_a0b4c0_8;
struct C_a0b4c0 {
    C_a0b4c0_4 f_a0b4c0(void* x1);
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_a0b4c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a0b4c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a0b4c0_9 {
};
struct C_a0b4c0_3 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x3bc];
    C_a0b4c0_9 m400;
};
struct C_a0b4c0_4 {
    C_a0b4c0_4() {}
    C_a0b4c0_4(const C_a0b4c0_4&);
    C_a0b4c0_3* m0;
    Owner* m8;
};
struct C_a0b4c0_5 {
    void sub_016bc80(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_a0b4c0_1* m20;
    char _28[0x8];
};
struct C_a0b4c0_6 {
    void sub_0a0bb40(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_a0b4c0_7 {
    C_a0b4c0_3* m0;
    Owner* m8;
};
struct C_a0b4c0_8 {
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_a0b4c0_2* m20;
    char _28[0x8];
};
void sub_094f220();
void lib_placed_sub_094f220(void*, void*, void*) __asm__("placed:sub_094f220");
extern char data_1be92c0;
C_a0b4c0_4 C_a0b4c0::f_a0b4c0(void* x1) {
    C_a0b4c0_1* x0_4p;
    C_a0b4c0_2* x0_5p;
    Owner* x19_2;
    Owner* x20_2;
    C_a0b4c0_3* x20_3;
    Owner* x20_4;
    bool x21_2;
    C_a0b4c0_3* x8_2;
    Owner* x8_5;
    Owner* x8_8;
    void* x9_3;
    C_a0b4c0_4 result;
    C_a0b4c0_5 fr50;
    C_a0b4c0_6 fr40;
    C_a0b4c0_7 fr30;
    C_a0b4c0_8 fr0;
    fr40.sub_0a0bb40(m8, m10);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_5e = fr40.m8;
        if (x20_5e) {
            x20_5e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    new (&fr30) Ret(((Ret (*)(unsigned long, unsigned long))sub_094f220)((unsigned long)this, (unsigned long)x1));
    c4.on = false;
    }
    x8_2 = fr30.m0;
    x20_2 = fr30.m8;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = x8_2 && (x8_2->m43 & 64) == 0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (!x21_2) {
        x20_4 = fr30.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_4) {
            x20_4->__release_shared();
        }
    } else {
        x20_3 = fr30.m0;
        x9_3 = fr40.m0;
        x8_5 = fr40.m8;
        if (x8_5) {
            x8_5->__add_shared();
        }
        fr0.m0 = &data_1be92c0;
        fr0.m8 = x9_3;
        fr0.m10 = x8_5;
        fr0.m20 = (C_a0b4c0_2*)&fr0;
        fr50.m0 = &data_1be92c0;
        fr50.m8 = x9_3;
        fr50.m20 = (C_a0b4c0_1*)&fr50;
        fr50.m10 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
        fr50.sub_016bc80(&x20_3->m400);
        x0_4p = fr50.m20;
        if ((void*)&fr50 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
        x0_5p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_5p) {
            if (x0_5p) {
                x0_5p->v5();
            }
        } else {
            x0_5p->v4();
        }
        x8_8 = fr30.m8;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        result.m0 = x20_3;
        result.m8 = x8_8;
    }
    x19_2 = fr40.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    return result;
}
}

namespace at_a0b9f0 {
struct C_a0b9f0;
struct C_a0b9f0_1;
struct C_a0b9f0 {
    void sub_0957d80();
    void sub_0a0bca0(unsigned);
    void f_a0b9f0();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_a0b9f0_1 {
    void sub_0a0bb40(void*, void*);
    void* m0;
    Owner* m8;
};
void C_a0b9f0::f_a0b9f0() {
    Owner* x19_2;
    Owner* x20_1;
    void* x8_1;
    C_a0b9f0_1 fr0;
    fr0.sub_0a0bb40(m8, m10);
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0957d80();
    cw.on = false;
    x8_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
    } else {
        cw.on = true;
        sub_0a0bca0(0);
        cw.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a0bca0 {
struct C_a0bca0;
struct C_a0bca0_1;
struct C_a0bca0 {
    void f_a0bca0(unsigned p1);
    char _0[0xd8];
    C_a0bca0_1* md8;
    Owner* me0;
};
struct C_a0bca0_1 {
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
    virtual void v19(void*, unsigned);
};
extern char data_16d8ead;
extern char data_16e3446;
extern char data_16e6cea;
void C_a0bca0::f_a0bca0(unsigned p1) {
    Owner* x19_1;
    C_a0bca0_1* x20_1;
    bool x22_1;
    x20_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x22_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x22_1) {
        cw.on = true;
        x20_1->v19(&data_16e6cea, p1 == 1);
        cw.on = false;
        cw.on = true;
        x20_1->v19(&data_16e3446, p1 == 2);
        cw.on = false;
        cw.on = true;
        x20_1->v19(&data_16d8ead, p1 != 0);
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_a0c560 {
struct C_a0c560;
struct C_a0c560_1;
struct C_a0c560_7;
struct C_a0c560_2;
struct C_a0c560_3;
struct C_a0c560_4;
struct C_a0c560_5;
struct C_a0c560_6;
struct C_a0c560 {
    void f_a0c560(C_a0c560_6* x1);
    C_a0c560_2* m0;
};
struct C_a0c560_1 {
    void* m0;
};
struct C_a0c560_7 {
};
struct C_a0c560_2 {
    char _0[0x2e0];
    C_a0c560_7 m2e0;
    char _2e1[0x1f];
    unsigned long m300;
};
struct C_a0c560_3 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_a0c560_4 {
    void* m0;
};
struct C_a0c560_5 {
    void* m0;
    unsigned long m8;
};
struct C_a0c560_6 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_a0c560_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16c9e6f;
extern char data_16e564e;
extern char data_1b50070;
void C_a0c560::f_a0c560(C_a0c560_6* x1) {
    C_a0c560_1* x0_4;
    C_a0c560_2* x19_2;
    unsigned long x2_2;
    unsigned long x8_3;
    C_a0c560_3 fr20;
    C_a0c560_4 fr18;
    C_a0c560_5 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16c9e6f;
    fr8.m8 = 4;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    x2_2 = fr20.m8;
    if (x2_2 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        {
        auto c8_ = [&]() INLINE {
            lib___cxa_free_exception(x0_4);
        };
        Guard<decltype(c8_)> c8{c8_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        c8.on = false;
        }
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x19_2 = m0;
    x19_2->m300 = x2_2;
    if (x2_2 != 0) {
        (unsigned long)__builtin_memcpy(&x19_2->m2e0, fr20.m0, x2_2);
        x8_3 = x19_2->m300;
    } else {
        x8_3 = 0;
    }
    *(unsigned char*)((char*)((char*)x19_2 + x8_3) + 736) = 0;
}
}

namespace at_a0c8b0 {
struct C_a0c8b0;
struct C_a0c8b0_1;
struct C_a0c8b0_2;
struct C_a0c8b0_3;
struct C_a0c8b0_4;
struct C_a0c8b0 {
    void f_a0c8b0(C_a0c8b0_3* x1);
    C_a0c8b0_4* m0;
};
struct C_a0c8b0_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a0c8b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a0c8b0_3 {
    void* m0;
};
struct C_a0c8b0_4 {
    void sub_0a0bca0(unsigned);
};
extern char data_16b6bc6;
void C_a0c8b0::f_a0c8b0(C_a0c8b0_3* x1) {
    unsigned x0_2;
    C_a0c8b0_1 frh;
    C_a0c8b0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16b6bc6;
    fr0.m8 = 6;
    cw.on = true;
    x0_2 = frh.sub_109f860(&fr0);
    cw.on = false;
    m0->sub_0a0bca0(x0_2);
}
}

namespace at_a0e8b0 {
struct C_a0e8b0_0 {
    char _0[0x2c8];
    void* m2c8;
    Owner* m2d0;
};
void sub_0a10400(void*) noexcept;
void sub_0fac040(void*);
void f_a0e8b0(C_a0e8b0_0* x0) noexcept {
    Owner* x0_1;
    Owner* x0_2;
    void* x20_2;
    x0_1 = x0->m2d0;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m2c8;
    }
    auto cw_ = [&]() INLINE {
        sub_0a10400(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x0_2))) {
        cw.on = true;
        sub_0fac040(x20_2);
        cw.on = false;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_a0e9b0 {
struct C_a0e9b0 {
    void sub_001de40();
    void f_a0e9b0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
void C_a0e9b0::f_a0e9b0() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    sub_001de40();
}
}

}
// family 0x0a078c0 _ZN3per9at_a078c08C_a078c08f_a078c0Ev
// family 0x0a07f90 _ZN3per9at_a07f908f_a07f90EjPNS0_10C_a07f90_0EPv
// family 0x0a08080 _ZN3per9at_a080808C_a080808f_a08080EPNS0_10C_a08080_5EPNS0_10C_a08080_6E
// family 0x0a0ae10 _ZN3per9at_a0ae108C_a0ae108f_a0ae10Ev
// family 0x0a0b4c0 _ZN3per9at_a0b4c08C_a0b4c08f_a0b4c0EPv
// family 0x0a0b9f0 _ZN3per9at_a0b9f08C_a0b9f08f_a0b9f0Ev
// family 0x0a0bca0 _ZN3per9at_a0bca08C_a0bca08f_a0bca0Ej
// family 0x0a0c560 _ZN3per9at_a0c5608C_a0c5608f_a0c560EPNS0_10C_a0c560_6E
// family 0x0a0c8b0 _ZN3per9at_a0c8b08C_a0c8b08f_a0c8b0EPNS0_10C_a0c8b0_3E
// family 0x0a0e8b0 _ZN3per9at_a0e8b08f_a0e8b0EPNS0_10C_a0e8b0_0E
// family 0x0a0e9b0 _ZN3per9at_a0e9b08C_a0e9b08f_a0e9b0Ev
