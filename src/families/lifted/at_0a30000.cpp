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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_a305f0 {
struct C_a305f0;
struct C_a305f0_1;
struct C_a305f0_2;
struct C_a305f0 {
    void sub_0943e90(void*, void*, void*);
    void f_a305f0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
};
struct C_a305f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a305f0_2 {
    void* m0;
    void* m8;
};
extern char data_16c667f;
extern char data_1bec470;
void C_a305f0::f_a305f0(void* x1) {
    C_a305f0_1 fr10;
    C_a305f0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c667f;
    fr10.m8 = 18;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bec470;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
}
}

namespace at_a30a20 {
struct C_a30a20;
struct C_a30a20_1;
struct C_a30a20 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    C_a30a20_1 f_a30a20(void* x1, unsigned p2, float s0);
};
struct C_a30a20_1 {
    C_a30a20_1() {}
    C_a30a20_1(const C_a30a20_1&);
    char _0[0x8];
    Owner* m8;
};
void sub_0948a70();
void lib_placed_sub_0948a70(void*, void*, void*, unsigned, V4) __asm__("placed:sub_0948a70");
LOCAL C_a30a20_1 C_a30a20::f_a30a20(void* x1, unsigned p2, float s0) {
    C_a30a20_1 result;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long, unsigned, V4))sub_0948a70)((unsigned long)this, (unsigned long)x1, p2 & 1, vOne(s0)));
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = result.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    v41();
    cw.on = false;
    return result;
}
}

namespace at_a311a0 {
struct C_a311a0;
struct C_a311a0_1;
struct C_a311a0_2;
struct C_a311a0_3;
struct C_a311a0_4;
struct C_a311a0_5;
struct C_a311a0_6;
struct C_a311a0 {
    unsigned f_a311a0(C_a311a0_5* x1, C_a311a0_6* x2);
    void* m0;
    C_a311a0_4* m8;
};
struct C_a311a0_1 {
    void* m0;
    C_a311a0_4* m8;
};
struct C_a311a0_2 {
    unsigned char m0;
};
struct C_a311a0_3 {
    unsigned char m0;
};
struct C_a311a0_4 {
    void sub_0a2fd80();
};
struct C_a311a0_5 {
    void sub_0a31250(void*);
};
struct C_a311a0_6 {
    C_a311a0_2* m0;
    void* m8;
};
extern C_a311a0_3 data_16d73da;
extern char data_16d73ed;
unsigned C_a311a0::f_a311a0(C_a311a0_5* x1, C_a311a0_6* x2) {
    C_a311a0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 19) {
        return 0;
    }
    C_a311a0_3* x10_3 = &data_16d73da;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16d73ed) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_a311a0_1 fr0;
    fr0.m0 = m0;
    C_a311a0_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0a31250(&fr0);
    fr0.m8->sub_0a2fd80();
    return 1;
}
}

namespace at_a31450 {
struct C_a31450;
struct C_a31450_1;
struct C_a31450_7;
struct C_a31450_2;
struct C_a31450_3;
struct C_a31450_4;
struct C_a31450_5;
struct C_a31450_6;
struct C_a31450 {
    void f_a31450(C_a31450_6* x1);
    C_a31450_2* m0;
};
struct C_a31450_1 {
    void* m0;
};
struct C_a31450_7 {
};
struct C_a31450_2 {
    char _0[0x2e0];
    C_a31450_7 m2e0;
    char _2e1[0x1f];
    unsigned long m300;
};
struct C_a31450_3 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_a31450_4 {
    void* m0;
};
struct C_a31450_5 {
    void* m0;
    unsigned long m8;
};
struct C_a31450_6 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_a31450_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16dc700;
extern char data_16e564e;
extern char data_1b50070;
void C_a31450::f_a31450(C_a31450_6* x1) {
    C_a31450_1* x0_4;
    C_a31450_2* x19_2;
    unsigned long x2_2;
    unsigned long x8_3;
    C_a31450_3 fr20;
    C_a31450_4 fr18;
    C_a31450_5 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16dc700;
    fr8.m8 = 8;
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

namespace at_a331b0 {
struct C_a331b0;
struct C_a331b0_1;
struct C_a331b0_2;
struct C_a331b0_3;
struct C_a331b0 {
    void sub_0a333b0(void*);
    void f_a331b0(C_a331b0_2* x1);
    void* m0;
    C_a331b0_1* m8;
};
struct C_a331b0_1 {
    void sub_0a33350();
};
struct C_a331b0_2 {
    C_a331b0_3* sub_0022780(unsigned long);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_a331b0_3 {
    void* m0;
};
void C_a331b0::f_a331b0(C_a331b0_2* x1) {
    unsigned long t1;
    unsigned long t2;
    unsigned long x21_1;
    C_a331b0_1* x22_1;
    bool x24_1;
    void* x8_3;
    t1 = x1->m108;
    t2 = x1->m100;
    if (t1 == t2) {
        goto La33268;
    }
n1:;
    x21_1 = 0;
La331e0:;
    sub_0a333b0(x1->sub_0022780(x21_1)->m0);
    x8_3 = m0;
    x22_1 = m8;
    if (!x22_1) {
        goto La33214;
    }
n2:;
    ((Owner*)x22_1)->__add_shared();
La33214:;
    x24_1 = isAlive((const void*)x8_3);
    if (x22_1) {
        goto La33280;
    }
La33240:;
    if (x24_1) {
        goto La3326c;
    }
La33244:;
    m8->sub_0a33350();
    x21_1 = x21_1 + 1;
    if (x21_1 < (long)(t1 - t2) >> 3) {
        goto La331e0;
    }
La33268:;
    m0 = nullptr;
    m8 = nullptr;
La3326c:;
    return;
La33280:;
    ((Owner*)x22_1)->__release_shared();
    goto La33240;
}
}

namespace at_a33890 {
struct C_a33890;
struct C_a33890_1;
struct C_a33890_2;
struct C_a33890 {
    void sub_0943e90(void*, void*, void*);
    void f_a33890(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_a33890_1 {
    void* m0;
    unsigned long m8;
};
struct C_a33890_2 {
    void* m0;
    void* m8;
};
extern char data_16c6692;
extern char data_1beca90;
void C_a33890::f_a33890(void* x1) {
    C_a33890_1 fr10;
    C_a33890_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c6692;
    fr10.m8 = 21;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1beca90;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_a33b00 {
struct C_a33b00;
struct C_a33b00_1;
struct C_a33b00 {
    void sub_0946ae0();
    void f_a33b00();
    char _0[0x2e0];
    void* m2e0;
    C_a33b00_1* m2e8;
};
struct C_a33b00_1 {
    void sub_0a35cd0();
};
void sub_0a35cd0(void*);
LOCAL void C_a33b00::f_a33b00() {
    m2e0 = nullptr;
    C_a33b00_1* x0_1 = m2e8;
    m2e8 = nullptr;
    x0_1->sub_0a35cd0();
    sub_0a35cd0(nullptr);
    sub_0946ae0();
}
}

namespace at_a342d0 {
struct C_a342d0;
struct C_a342d0_1;
struct C_a342d0_2;
struct C_a342d0_3;
struct C_a342d0_4;
struct C_a342d0_5;
struct C_a342d0_6;
struct C_a342d0 {
    unsigned f_a342d0(C_a342d0_5* x1, C_a342d0_6* x2);
    void* m0;
    C_a342d0_4* m8;
};
struct C_a342d0_1 {
    void* m0;
    C_a342d0_4* m8;
};
struct C_a342d0_2 {
    unsigned char m0;
};
struct C_a342d0_3 {
    unsigned char m0;
};
struct C_a342d0_4 {
    void sub_0a32a10();
};
struct C_a342d0_5 {
    void sub_0a34380(void*);
};
struct C_a342d0_6 {
    C_a342d0_2* m0;
    void* m8;
};
extern C_a342d0_3 data_16dfd64;
extern char data_16dfd75;
unsigned C_a342d0::f_a342d0(C_a342d0_5* x1, C_a342d0_6* x2) {
    C_a342d0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 17) {
        return 0;
    }
    C_a342d0_3* x10_3 = &data_16dfd64;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16dfd75) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_a342d0_1 fr0;
    fr0.m0 = m0;
    C_a342d0_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0a34380(&fr0);
    fr0.m8->sub_0a32a10();
    return 1;
}
}

namespace at_a34380 {
struct C_a34380_0;
struct C_a34380_1;
struct C_a34380_2;
struct C_a34380_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_a34380_1* m20;
    char _28[0x8];
};
struct C_a34380_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a34380_2 {
    void* m0;
    void* m8;
};
void sub_0a32a10(void*);
extern char data_1becec0;
void* f_a34380(void* x0, C_a34380_2* x1) {
    C_a34380_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1becec0;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_a34380_1*)&fr0;
    fr0.sub_011b350(x0);
    C_a34380_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0a32a10(nullptr);
    return x0;
}
}

namespace at_a34550 {
struct C_a34550;
struct C_a34550_1;
struct C_a34550 {
    unsigned long f_a34550();
    char _0[0x8];
    C_a34550_1* m8;
};
struct C_a34550_1 {
    unsigned sub_0a34570();
};
unsigned long C_a34550::f_a34550() {
    return (unsigned long)(m8->sub_0a34570() & 255);
}
}

namespace at_a34720 {
struct C_a34720;
struct C_a34720_1;
struct C_a34720_2;
struct C_a34720 {
    void f_a34720(C_a34720_2* x1);
    C_a34720_1* m0;
    Owner* m8;
};
struct C_a34720_1 {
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
struct C_a34720_2 {
    char _0[0x48];
    C_a34720_1* m48;
    Owner* m50;
};
void sub_0a329c0();
extern char data_1cb86d0;
void C_a34720::f_a34720(C_a34720_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x0_4;
    Owner* x19_1;
    C_a34720_1* x21_2;
    auto cw_ = [&]() INLINE {
        x19_1->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x1->m50;
    if (!x0_1) {
        goto La34790;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto La34794;
    }
n2:;
    x21_2 = x1->m48;
    sub_0a329c0();
    if (!x21_2) {
        goto La34798;
    }
n3:;
    cw.on = true;
    x0_4 = x21_2->v13(&data_1cb86d0);
    cw.on = false;
    if (!(x0_4 >> 0 & 1)) {
        goto La34798;
    }
n4:;
    m0 = x21_2;
    m8 = x19_1;
    x19_1->__add_shared();
    goto La347a4;
La34790:;
    x19_1 = nullptr;
La34794:;
    sub_0a329c0();
La34798:;
    m0 = nullptr;
    m8 = nullptr;
    if (!x19_1) {
        goto La347b8;
    }
La347a4:;
    x19_1->__release_shared();
La347b8:;
}
}

namespace at_a34f60 {
struct C_a34f60;
struct C_a34f60_1;
struct C_a34f60_2;
struct C_a34f60_3;
struct C_a34f60_4;
struct C_a34f60_5;
struct C_a34f60_6;
struct C_a34f60_7;
struct C_a34f60_8;
struct C_a34f60_9;
struct C_a34f60_10;
struct C_a34f60_11;
struct C_a34f60_12;
struct C_a34f60_13;
struct C_a34f60_14;
struct C_a34f60_15;
struct C_a34f60 {
    void f_a34f60(C_a34f60_14* x1);
    C_a34f60_15* m0;
};
struct C_a34f60_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_2 {
    void* m0;
    unsigned long m8;
    unsigned m10;
    unsigned m14;
};
struct C_a34f60_3 {
    unsigned sub_109f860(void*);
    void* m0;
    unsigned long m8;
};
struct C_a34f60_4 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_5 {
    V4 sub_109fba0(void*);
    void* m0;
    unsigned long m8;
};
struct C_a34f60_6 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_7 {
    void* m0;
    unsigned long m8;
};
struct C_a34f60_8 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_9 {
    void* m0;
    unsigned long m8;
};
struct C_a34f60_10 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_11 {
    void* m0;
    unsigned long m8;
};
struct C_a34f60_12 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_a34f60_13 {
    void* m0;
    unsigned long m8;
};
struct C_a34f60_14 {
    void* m0;
};
struct C_a34f60_15 {
    void sub_0a35100(unsigned, void*, V4);
};
extern char data_16c4a3c;
extern char data_16c66a8;
extern char data_16c9cdc;
extern char data_16cea18;
extern char data_16cea23;
extern char data_16d40a2;
extern char data_16dac06;
extern char data_16e4fed;
void C_a34f60::f_a34f60(C_a34f60_14* x1) {
    V4 q0_1;
    unsigned x0_10;
    unsigned x0_12;
    unsigned x0_14;
    unsigned x0_2;
    unsigned x0_4;
    unsigned x0_6;
    unsigned x0_8;
    C_a34f60_1 frh;
    C_a34f60_2 fr88;
    C_a34f60_3 fr78;
    C_a34f60_4 fr70;
    C_a34f60_5 fr60;
    C_a34f60_6 fr58;
    C_a34f60_7 fr48;
    C_a34f60_8 fr40;
    C_a34f60_9 fr30;
    C_a34f60_10 fr28;
    C_a34f60_11 fr18;
    C_a34f60_12 fr10;
    C_a34f60_13 fr0;
    fr78.m0 = x1->m0;
    fr88.m0 = &data_16cea18;
    fr88.m8 = 10;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = fr78.sub_109f860(&fr88);
    cw.on = false;
    frh.m0 = x1->m0;
    fr78.m0 = &data_16dac06;
    fr78.m8 = 11;
    {
    auto c16_ = [&]() INLINE {
    };
    Guard<decltype(c16_)> c16{c16_, true};
    x0_4 = frh.sub_109f860(&fr78);
    c16.on = false;
    }
    *(unsigned*)&fr88 = x0_4;
    fr70.m0 = x1->m0;
    fr60.m0 = &data_16c66a8;
    fr60.m8 = 11;
    {
    auto c17_ = [&]() INLINE {
    };
    Guard<decltype(c17_)> c17{c17_, true};
    x0_6 = fr70.sub_109f860(&fr60);
    c17.on = false;
    }
    *(unsigned*)((char*)&fr88 + 4) = x0_6;
    fr58.m0 = x1->m0;
    fr48.m0 = &data_16c4a3c;
    fr48.m8 = 12;
    {
    auto c18_ = [&]() INLINE {
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_8 = fr58.sub_109f860(&fr48);
    c18.on = false;
    }
    *(unsigned*)((char*)&fr88 + 8) = x0_8;
    fr40.m0 = x1->m0;
    fr30.m0 = &data_16e4fed;
    fr30.m8 = 12;
    {
    auto c19_ = [&]() INLINE {
    };
    Guard<decltype(c19_)> c19{c19_, true};
    x0_10 = fr40.sub_109f860(&fr30);
    c19.on = false;
    }
    *(unsigned*)((char*)&fr88 + 12) = x0_10;
    fr28.m0 = x1->m0;
    fr18.m0 = &data_16c9cdc;
    fr18.m8 = 13;
    {
    auto c20_ = [&]() INLINE {
    };
    Guard<decltype(c20_)> c20{c20_, true};
    x0_12 = fr28.sub_109f860(&fr18);
    c20.on = false;
    }
    fr88.m10 = x0_12;
    fr10.m0 = x1->m0;
    fr0.m0 = &data_16cea23;
    fr0.m8 = 13;
    {
    auto c21_ = [&]() INLINE {
    };
    Guard<decltype(c21_)> c21{c21_, true};
    x0_14 = fr10.sub_109f860(&fr0);
    c21.on = false;
    }
    fr88.m14 = x0_14;
    fr60.m0 = x1->m0;
    fr78.m0 = &data_16d40a2;
    fr78.m8 = 11;
    {
    auto c22_ = [&]() INLINE {
    };
    Guard<decltype(c22_)> c22{c22_, true};
    q0_1 = fr60.sub_109fba0(&fr78);
    c22.on = false;
    }
    m0->sub_0a35100(x0_2, &fr88, q0_1);
}
}

namespace at_a35620 {
struct C_a35620_0;
struct C_a35620_1;
struct C_a35620_2;
struct C_a35620_3;
struct C_a35620_4;
struct C_a35620_5;
struct C_a35620_0 {
    float m0;
    float m4;
    float m8;
};
struct C_a35620_1 {
    char _0[0x1c];
    unsigned m1c;
    C_a35620_4* m20;
};
struct C_a35620_2 {
    char _0[0x118];
    unsigned long m118;
    unsigned long m120;
};
struct C_a35620_3 {
    void sub_0a34720(void*);
    C_a35620_2* m0;
    C_a35620_5* m8;
};
struct C_a35620_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_a35620_0* v9(unsigned);
};
struct C_a35620_5 {
    void sub_0a34830() noexcept;
};
V4 f_a35620(void* x0, unsigned long x1) {
    V4 q0_4;
    C_a35620_0* x0_3;
    unsigned long x8_1;
    C_a35620_1* x8_2;
    C_a35620_2* x9_1;
    C_a35620_3 fr10;
    fr10.sub_0a34720(x0);
    x9_1 = fr10.m0;
    x8_1 = x9_1->m118;
    if ((long)(x9_1->m120 - x8_1) >> 3 > x1) {
        x8_2 = *(C_a35620_1**)((char*)x8_1 + (x1 << 3));
        {
        auto c3_ = [&]() INLINE {
            fr10.m8->sub_0a34830();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3 = x8_2->m20->v9(x8_2->m1c);
        c3.on = false;
        }
        q0_4 = vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_3->m0), 1, x0_3->m4), 2, x0_3->m8);
    } else {
        q0_4 = *(V4*)&nn::util::Vector3f::ConstantZero;
    }
    fr10.m8->sub_0a34830();
    return q0_4;
}
}

namespace at_a36650 {
struct C_a36650;
struct C_a36650_1;
struct C_a36650_2;
struct C_a36650_3;
struct C_a36650_4;
struct C_a36650_5;
struct C_a36650_6;
struct C_a36650 {
    void f_a36650();
    C_a36650_5* m0;
};
struct C_a36650_1 {
    void sub_0a33350() noexcept;
};
struct C_a36650_2 {
    void sub_0c54f30(unsigned, unsigned);
};
struct C_a36650_3 {
    void sub_0a331b0(void*);
    C_a36650_2* m0;
    C_a36650_1* m8;
};
struct C_a36650_4 {
    void sub_0a35510(void*);
    void* m0;
    C_a36650_6* m8;
};
struct C_a36650_5 {
    unsigned sub_0a34570();
};
struct C_a36650_6 {
    void sub_0a31bc0() noexcept;
};
void C_a36650::f_a36650() {
    unsigned x0_5;
    C_a36650_1* x20_1;
    C_a36650_2* x8_1;
    C_a36650_3 fr10;
    C_a36650_4 fr0;
    fr0.sub_0a35510(m0);
    {
    auto c10_ = [&]() INLINE {
        fr0.m8->sub_0a31bc0();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr10.sub_0a331b0(fr0.m0);
    c10.on = false;
    }
    fr0.m8->sub_0a31bc0();
    x8_1 = fr10.m0;
    x20_1 = fr10.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        {
        auto c11_ = [&]() INLINE {
            fr10.m8->sub_0a33350();
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_5 = m0->sub_0a34570();
        fr10.m0->sub_0c54f30((x0_5 & 255) - 1, 0);
        c11.on = false;
        }
    }
    fr10.m8->sub_0a33350();
}
}

namespace at_a36df0 {
struct C_a36df0;
struct C_a36df0_1;
struct C_a36df0_2;
struct C_a36df0 {
    void f_a36df0();
    char _0[0x8];
    unsigned m8;
    char _c[0x4];
    C_a36df0_1* m10;
};
struct C_a36df0_1 {
    C_a36df0_2* m0;
};
struct C_a36df0_2 {
    char _0[0x134];
    unsigned char m134;
};
void C_a36df0::f_a36df0() {
    C_a36df0_1* x8_1 = m10;
    unsigned x9_1 = m8;
    unsigned x9_2 = ((int)x9_1 < 50 ? x9_1 : 50);
    x8_1->m0->m134 = ((int)x9_2 > 0 ? x9_2 : 0);
}
}

namespace at_a37b70 {
struct C_a37b70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void f_a37b70();
    char _8[0x90];
    unsigned m98;
    char _9c[0x19];
    unsigned char mb5;
};
void C_a37b70::f_a37b70() {
    if (!(v3() >> 0 & 1) && !(v6() >> 0 & 1)) {
        mb5 = 1;
        m98 = 0;
    }
}
}

namespace at_a37c10 {
struct C_a37c10_0;
struct C_a37c10_1;
struct C_a37c10_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    char _8[0x90];
    unsigned m98;
    char _9c[0x19];
    unsigned char mb5;
};
struct C_a37c10_1 {
    void* m0;
};
void f_a37c10(C_a37c10_1* x0) {
    C_a37c10_0* x19_1 = (C_a37c10_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (!(x19_1->v3() >> 0 & 1) && !(x19_1->v6() >> 0 & 1)) {
        x19_1->mb5 = 1;
        x19_1->m98 = 0;
    }
}
}

namespace at_a37c70 {
struct C_a37c70_0 {
    void* m0;
};
unsigned long f_a37c70(C_a37c70_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 181);
}
}

namespace at_a37c90 {
struct C_a37c90;
struct C_a37c90_1;
struct C_a37c90 {
    void f_a37c90();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_a37c90_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x57];
    void* mb8;
    void* mc0;
};
struct C_a37c90_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bed0f8;
void C_a37c90::f_a37c90() {
    m0 = &data_1bed0f8;
    mb8 = ((char*)&data_1bed0f8 + 112);
    m28 = &data_1b59608;
    mc0 = ((char*)&data_1bed0f8 + 184);
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a39410 {
struct C_a39410;
struct C_a39410_1;
struct C_a39410_2;
struct C_a39410_3;
struct C_a39410_4;
struct C_a39410_5;
struct C_a39410_6;
struct C_a39410_7;
struct C_a39410 {
    void f_a39410();
    C_a39410_1* m0;
    void* m8;
    C_a39410_6* m10;
};
struct C_a39410_1 {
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
    char _8[0x110];
    C_a39410_2* m118;
    C_a39410_2* m120;
    char _128[0x128];
    C_a39410_7* m250;
    char _258[0x8];
    V4 m260;
};
struct C_a39410_2 {
    C_a39410_3* m0;
};
struct C_a39410_3 {
    char _0[0x1c];
    unsigned m1c;
    C_a39410_4* m20;
};
struct C_a39410_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_a39410_5* v9(unsigned);
};
struct C_a39410_5 {
    float m0;
    float m4;
    float m8;
};
struct C_a39410_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_a39410_7 {
    bool sub_0023490(void*);
};
void C_a39410::f_a39410() {
    C_a39410_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        if (m0->m250->sub_0023490(nullptr)) {
            C_a39410_1* x9_3 = m0;
            C_a39410_2* x8_5 = x9_3->m118;
            if (x9_3->m120 != x8_5) {
                C_a39410_3* x8_6 = x8_5->m0;
                C_a39410_4* x0_3 = x8_6->m20;
                C_a39410_5* x0_4 = x0_3->v9(x8_6->m1c);
                auto v_11_ = x0_4->m8;
                auto* p_12_ = m0;
                p_12_->m260 = vPut(vPut(vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_4->m0), 1, x0_4->m4), 2, v_11_);
            }
        }
        C_a39410_1* x0_6 = m0;
        x0_6->v18();
    }
    m10->m58 = 1;
}
}

namespace at_a39840 {
struct C_a39840;
struct C_a39840_1;
struct C_a39840_2;
struct C_a39840 {
    void sub_0a39910(void*);
    void f_a39840(void* x1, void* x2);
};
struct C_a39840_1 {
    void sub_0a398d0(void*, void*);
};
struct C_a39840_2 {
    void* m0;
    void* m8;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
void C_a39840::f_a39840(void* x1, void* x2) {
    void* x0_3;
    C_a39840_1* x20_1;
    C_a39840_2 fr0;
    x20_1 = (C_a39840_1*)::operator new(736);
    fr0.m0 = x2;
    if (!x2) {
        x0_3 = nullptr;
    } else {
        x0_3 = (void*)(__builtin_strlen((char*)x2));
    }
    fr0.m8 = x0_3;
    {
    auto c10_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x20_1->sub_0a398d0(x1, &fr0);
    c10.on = false;
    }
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0a39910(x20_1);
    c11.on = false;
    }
}
}

namespace at_a3b980 {
struct C_a3b980;
struct C_a3b980_1;
struct C_a3b980_2;
struct C_a3b980 {
    void sub_0a3ba70(void*);
    void f_a3b980(void* x1, void* x2);
};
struct C_a3b980_1 {
    void sub_0a3ba10(void*, void*);
};
struct C_a3b980_2 {
    void* m0;
    void* m8;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
void C_a3b980::f_a3b980(void* x1, void* x2) {
    void* x0_3;
    C_a3b980_1* x20_1;
    C_a3b980_2 fr0;
    x20_1 = (C_a3b980_1*)::operator new(800);
    fr0.m0 = x2;
    if (!x2) {
        x0_3 = nullptr;
    } else {
        x0_3 = (void*)(__builtin_strlen((char*)x2));
    }
    fr0.m8 = x0_3;
    {
    auto c10_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x20_1->sub_0a3ba10(x1, &fr0);
    c10.on = false;
    }
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0a3ba70(x20_1);
    c11.on = false;
    }
}
}

namespace at_a3c850 {
struct C_a3c850_0;
struct C_a3c850_1;
struct C_a3c850_2;
struct C_a3c850_0 {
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
struct C_a3c850_1 {
    C_a3c850_1() {}
    C_a3c850_1(const C_a3c850_1&);
    C_a3c850_0* m0;
    Owner* m8;
};
struct C_a3c850_2 {
    C_a3c850_0* m0;
    Owner* m8;
};
void sub_094b0c0();
void lib_placed_sub_094b0c0(void*, void*, void*, unsigned, void*) __asm__("placed:sub_094b0c0");
extern char data_16b85a3;
C_a3c850_1 f_a3c850(void* x0, void* x1, unsigned long x2, void* x3) {
    Owner* x20_1;
    C_a3c850_0* x20_2;
    Owner* x20_3;
    C_a3c850_0* x8_2;
    Owner* x8_7;
    C_a3c850_1 result;
    C_a3c850_2 fr0;
    new (&fr0) Ret(((Ret (*)(unsigned long, unsigned long, unsigned, unsigned long))sub_094b0c0)((unsigned long)x0, (unsigned long)x1, (unsigned)x2, (unsigned long)x3));
    x8_2 = fr0.m0;
    x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        x20_2 = fr0.m0;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_4e = fr0.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x20_2->v19(&data_16b85a3, 0);
        c4.on = false;
        }
        x8_7 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        result.m0 = x20_2;
        result.m8 = x8_7;
    } else {
        x20_3 = fr0.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    return result;
}
}

namespace at_a3cbb0 {
struct C_a3cbb0;
struct C_a3cbb0_1;
struct C_a3cbb0_2;
struct C_a3cbb0_3;
struct C_a3cbb0_4;
struct C_a3cbb0_5;
struct C_a3cbb0 {
    C_a3cbb0_1 f_a3cbb0();
    char _0[0xd8];
    void* md8;
    Owner* me0;
    char _e8[0x1f8];
    void* m2e0;
    Owner* m2e8;
};
struct C_a3cbb0_1 {
    C_a3cbb0_1() {}
    C_a3cbb0_1(const C_a3cbb0_1&);
    void* m0;
    void* m8;
};
struct C_a3cbb0_2 {
    float sub_0a3d0d0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_a3cbb0_3 {
    void* m0;
    unsigned long m8;
};
struct C_a3cbb0_4 {
    void* m0;
    Owner* m8;
};
struct C_a3cbb0_5 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16ba286;
extern char data_16e7031;
C_a3cbb0_1 C_a3cbb0::f_a3cbb0() {
    Owner* x20_2;
    Owner* x21_1;
    Owner* x21_2;
    Owner* x21_3;
    Owner* x21_4;
    void* x8_4;
    Owner* x9_5;
    C_a3cbb0_1 result;
    C_a3cbb0_2 fr30;
    C_a3cbb0_3 fr20;
    C_a3cbb0_4 fr10;
    C_a3cbb0_5 fr0;
    fr20.m0 = &data_16ba286;
    fr20.m8 = 9;
    x21_1 = me0;
    fr10.m0 = md8;
    fr10.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr30.sub_0a3d0d0(this, &fr20, &fr10);
    c4.on = false;
    }
    x8_4 = fr30.m0;
    x9_5 = fr30.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    x21_2 = m2e8;
    m2e0 = x8_4;
    m2e8 = x9_5;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x21_3 = fr30.m8;
    if (x21_3) {
        x21_3->__release_shared();
    }
    x21_4 = fr10.m8;
    if (x21_4) {
        x21_4->__release_shared();
    }
    fr30.m0 = &data_16e7031;
    fr30.m8 = (Owner*)4;
    put<25, unsigned long, unsigned, float>(&fr0, this, (unsigned long)&fr30, 1, -1.0f);
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_a3cf80 {
struct C_a3cf80;
struct C_a3cf80_1;
struct C_a3cf80 {
    void f_a3cf80();
    char _0[0xd8];
    C_a3cf80_1* md8;
    Owner* me0;
};
struct C_a3cf80_1 {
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
extern char data_16b85a3;
void C_a3cf80::f_a3cf80() {
    Owner* x19_1;
    C_a3cf80_1* x20_1;
    bool x21_1;
    x20_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        cw.on = true;
        x20_1->v19(&data_16b85a3, 1);
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_a3d3e0 {
struct C_a3d3e0;
struct C_a3d3e0_1;
struct C_a3d3e0_2;
struct C_a3d3e0_3;
struct C_a3d3e0_4;
struct C_a3d3e0_5;
struct C_a3d3e0_6;
struct C_a3d3e0 {
    unsigned f_a3d3e0(C_a3d3e0_5* x1, C_a3d3e0_6* x2);
    void* m0;
    C_a3d3e0_4* m8;
};
struct C_a3d3e0_1 {
    void* m0;
    C_a3d3e0_4* m8;
};
struct C_a3d3e0_2 {
    unsigned char m0;
};
struct C_a3d3e0_3 {
    unsigned char m0;
};
struct C_a3d3e0_4 {
    void sub_0a3b3b0();
};
struct C_a3d3e0_5 {
    void sub_0a3d490(void*);
};
struct C_a3d3e0_6 {
    C_a3d3e0_2* m0;
    void* m8;
};
extern C_a3d3e0_3 data_16bb9d0;
extern char data_16bb9da;
unsigned C_a3d3e0::f_a3d3e0(C_a3d3e0_5* x1, C_a3d3e0_6* x2) {
    C_a3d3e0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 10) {
        return 0;
    }
    C_a3d3e0_3* x10_3 = &data_16bb9d0;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16bb9da) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_a3d3e0_1 fr0;
    fr0.m0 = m0;
    C_a3d3e0_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0a3d490(&fr0);
    fr0.m8->sub_0a3b3b0();
    return 1;
}
}

namespace at_a3d690 {
struct C_a3d690_0;
struct C_a3d690_1;
struct C_a3d690_2;
struct C_a3d690_3;
struct C_a3d690_0 {
    void sub_0a3ce70(void*);
    C_a3d690_1* m0;
    C_a3d690_2* m8;
};
struct C_a3d690_1 {
    char _0[0x2a8];
    C_a3d690_3* m2a8;
};
struct C_a3d690_2 {
    void sub_0a3a650() noexcept;
};
struct C_a3d690_3 {
    void sub_0a3cf80();
};
void f_a3d690(void* x0) {
    C_a3d690_0 fr0;
    fr0.sub_0a3ce70(x0);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_0a3a650();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.m0->m2a8->sub_0a3cf80();
    c3.on = false;
    }
    fr0.m8->sub_0a3a650();
}
}

namespace at_a3fb10 {
struct C_a3fb10;
struct C_a3fb10_1;
struct C_a3fb10_2;
struct C_a3fb10 {
    void sub_0943e90(void*, void*, void*);
    void f_a3fb10(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
};
struct C_a3fb10_1 {
    void* m0;
    unsigned long m8;
};
struct C_a3fb10_2 {
    void* m0;
    void* m8;
};
extern char data_16d5b5f;
extern char data_1bedf80;
void C_a3fb10::f_a3fb10(void* x1) {
    C_a3fb10_1 fr10;
    C_a3fb10_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d5b5f;
    fr10.m8 = 8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bedf80;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
}
}

namespace at_a3fe70 {
struct C_a3fe70 {
    void sub_0946ae0();
    void f_a3fe70();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
};
void C_a3fe70::f_a3fe70() {
    Owner* x20_1 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0946ae0();
}
}

}
// family 0x0a305f0 _ZN3per9at_a305f08C_a305f08f_a305f0EPv
// family 0x0a30a20 _ZN3per9at_a30a208C_a30a208f_a30a20EPvjf
// family 0x0a311a0 _ZN3per9at_a311a08C_a311a08f_a311a0EPNS0_10C_a311a0_5EPNS0_10C_a311a0_6E
// family 0x0a31450 _ZN3per9at_a314508C_a314508f_a31450EPNS0_10C_a31450_6E
// family 0x0a331b0 _ZN3per9at_a331b08C_a331b08f_a331b0EPNS0_10C_a331b0_2E
// family 0x0a33890 _ZN3per9at_a338908C_a338908f_a33890EPv
// family 0x0a33b00 _ZN3per9at_a33b008C_a33b008f_a33b00Ev
// family 0x0a342d0 _ZN3per9at_a342d08C_a342d08f_a342d0EPNS0_10C_a342d0_5EPNS0_10C_a342d0_6E
// family 0x0a34380 _ZN3per9at_a343808f_a34380EPvPNS0_10C_a34380_2E
// family 0x0a34550 _ZN3per9at_a345508C_a345508f_a34550Ev
// family 0x0a34720 _ZN3per9at_a347208C_a347208f_a34720EPNS0_10C_a34720_2E
// family 0x0a34f60 _ZN3per9at_a34f608C_a34f608f_a34f60EPNS0_11C_a34f60_14E
// family 0x0a35620 _ZN3per9at_a356208f_a35620EPvm
// family 0x0a36650 _ZN3per9at_a366508C_a366508f_a36650Ev
// family 0x0a36df0 _ZN3per9at_a36df08C_a36df08f_a36df0Ev
// family 0x0a37b70 _ZN3per9at_a37b708C_a37b708f_a37b70Ev
// family 0x0a37c10 _ZN3per9at_a37c108f_a37c10EPNS0_10C_a37c10_1E
// family 0x0a37c70 _ZN3per9at_a37c708f_a37c70EPNS0_10C_a37c70_0E
// family 0x0a37c90 _ZN3per9at_a37c908C_a37c908f_a37c90Ev
// family 0x0a39410 _ZN3per9at_a394108C_a394108f_a39410Ev
// family 0x0a39840 _ZN3per9at_a398408C_a398408f_a39840EPvS2_
// family 0x0a3b980 _ZN3per9at_a3b9808C_a3b9808f_a3b980EPvS2_
// family 0x0a3c850 _ZN3per9at_a3c8508f_a3c850EPvS1_mS1_
// family 0x0a3cbb0 _ZN3per9at_a3cbb08C_a3cbb08f_a3cbb0Ev
// family 0x0a3cf80 _ZN3per9at_a3cf808C_a3cf808f_a3cf80Ev
// family 0x0a3d3e0 _ZN3per9at_a3d3e08C_a3d3e08f_a3d3e0EPNS0_10C_a3d3e0_5EPNS0_10C_a3d3e0_6E
// family 0x0a3d690 _ZN3per9at_a3d6908f_a3d690EPv
// family 0x0a3fb10 _ZN3per9at_a3fb108C_a3fb108f_a3fb10EPv
// family 0x0a3fe70 _ZN3per9at_a3fe708C_a3fe708f_a3fe70Ev
