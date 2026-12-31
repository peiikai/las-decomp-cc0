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
namespace at_9d0b20 {
struct C_9d0b20;
struct C_9d0b20_1;
struct C_9d0b20_2;
struct C_9d0b20 {
    float sub_09d5db0(unsigned);
    void f_9d0b20();
    char _0[0x2a8];
    void* m2a8;
    char _2b0[0x50];
    unsigned m300;
};
struct C_9d0b20_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9d0b20_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e7031;
void C_9d0b20::f_9d0b20() {
    C_9d0b20_1 fr10;
    C_9d0b20_2 fr0;
    sub_09d5db0(0);
    void* x0_1 = m2a8;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m300 = 0;
}
}

namespace at_9d0ea0 {
struct C_9d0ea0;
struct C_9d0ea0_1;
struct C_9d0ea0_2;
struct C_9d0ea0 {
    float sub_09d5db0(unsigned);
    void f_9d0ea0();
    char _0[0x2a8];
    void* m2a8;
    char _2b0[0x50];
    unsigned m300;
};
struct C_9d0ea0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9d0ea0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e4fa2;
void C_9d0ea0::f_9d0ea0() {
    C_9d0ea0_1 fr10;
    C_9d0ea0_2 fr0;
    sub_09d5db0(1);
    void* x0_1 = m2a8;
    fr0.m0 = &data_16e4fa2;
    fr0.m8 = 10;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m300 = 0;
}
}

namespace at_9d3110 {
struct C_9d3110;
struct C_9d3110_1;
struct C_9d3110_2;
struct C_9d3110 {
    void f_9d3110();
    char _0[0x2a8];
    void* m2a8;
};
struct C_9d3110_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9d3110_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16d28f6;
void C_9d3110::f_9d3110() {
    C_9d3110_1 fr10;
    C_9d3110_2 fr0;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16d28f6;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9d3aa0 {
struct C_9d3aa0_4;
struct C_9d3aa0;
struct C_9d3aa0_1;
struct C_9d3aa0_2;
struct C_9d3aa0_3;
struct C_9d3aa0_4 {
    void sub_09d0590(unsigned);
};
struct C_9d3aa0 {
    void f_9d3aa0();
    char _0[0x2a8];
    C_9d3aa0_1* m2a8;
    char _2b0[0x44];
    float m2f4;
    char _2f8[0x18];
    C_9d3aa0_4 m310;
};
struct C_9d3aa0_1 {
    char _0[0x2e0];
    C_9d3aa0_2* m2e0;
    Owner* m2e8;
};
struct C_9d3aa0_2 {
    char _0[0x160];
    unsigned char m160;
    unsigned char m161;
};
struct C_9d3aa0_3 {
    float m0;
};
extern C_9d3aa0_3 data_1cc6e88;
void C_9d3aa0::f_9d3aa0() {
    unsigned x21_1;
    C_9d3aa0_1* x9_1 = m2a8;
    C_9d3aa0_2* x8_1 = x9_1->m2e0;
    Owner* x20_1 = x9_1->m2e8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x8_1->m160 != 0) {
        x21_1 = 0;
    } else {
        x21_1 = x8_1->m161 == 0;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!x21_1) {
        float s0_1 = data_1cc6e88.m0;
        float s0_2 = m2f4 - s0_1;
        m2f4 = s0_2;
        if (!(s0_2 <= 0.0f)) {
            return;
        }
        m310.sub_09d0590(4);
        return;
    }
    m310.sub_09d0590(4);
}
}

namespace at_9d3d60 {
struct C_9d3d60;
struct C_9d3d60_1;
struct C_9d3d60_2;
struct C_9d3d60 {
    void f_9d3d60();
    char _0[0x2a8];
    void* m2a8;
    char _2b0[0x40];
    float m2f0;
};
struct C_9d3d60_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9d3d60_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16dfff4;
void C_9d3d60::f_9d3d60() {
    C_9d3d60_1 fr10;
    C_9d3d60_2 fr0;
    m2f0 = 1.0f;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16dfff4;
    fr0.m8 = 6;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9d3e00 {
struct C_9d3e00_4;
struct C_9d3e00;
struct C_9d3e00_1;
struct C_9d3e00_2;
struct C_9d3e00_3;
struct C_9d3e00_4 {
    void sub_09d0590(unsigned);
};
struct C_9d3e00 {
    void f_9d3e00();
    char _0[0x2a8];
    C_9d3e00_3* m2a8;
    char _2b0[0x48];
    unsigned m2f8;
    char _2fc[0x14];
    C_9d3e00_4 m310;
};
struct C_9d3e00_1 {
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
struct C_9d3e00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9d3e00_3 {
    char _0[0xe8];
    C_9d3e00_1* me8;
    C_9d3e00_2* mf0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_9d3e00::f_9d3e00() {
    C_9d3e00_1* x0_1;
    unsigned x0_2;
    C_9d3e00_2* x19_1;
    C_9d3e00_3* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m2a8;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (!x19_1) {
        goto L9d3e34;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
L9d3e34:;
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n5;
    }
L9d3e4c:;
    if (!(x0_2 >> 0 & 1)) {
        goto L9d3ea8;
    }
L9d3e50:;
    if ((int)m2f8 > 0) {
        goto n4;
    }
L9d3eb8:;
    m310.sub_09d0590(10);
    return;
n4:;
    m310.sub_09d0590(4);
    return;
n5:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x0_2 >> 0 & 1) {
        goto L9d3e50;
    }
L9d3ea8:;
}
}

namespace at_9d43e0 {
struct C_9d43e0_5;
struct C_9d43e0;
struct C_9d43e0_1;
struct C_9d43e0_2;
struct C_9d43e0_3;
struct C_9d43e0_4;
struct C_9d43e0_5 {
    void sub_09d0590(unsigned);
};
struct C_9d43e0 {
    V4 sub_09d5940(unsigned);
    void f_9d43e0();
    char _0[0x2a8];
    C_9d43e0_2* m2a8;
    char _2b0[0x44];
    float m2f4;
    char _2f8[0x18];
    C_9d43e0_5 m310;
};
struct C_9d43e0_1 {
    void sub_091bbc0(void*);
    char _0[0x160];
    unsigned char m160;
    unsigned char m161;
    char _162[0x22];
    unsigned char m184;
};
struct C_9d43e0_2 {
    char _0[0x2e0];
    C_9d43e0_1* m2e0;
    Owner* m2e8;
};
struct C_9d43e0_3 {
    V4 m0;
};
struct C_9d43e0_4 {
    float m0;
};
extern C_9d43e0_4 data_1cc6e88;
void C_9d43e0::f_9d43e0() {
    float s0_1;
    float s0_2;
    Owner* x19_1;
    C_9d43e0_1* x20_1;
    C_9d43e0_2* x8_1;
    C_9d43e0_3 fr0;
    x8_1 = m2a8;
    x20_1 = x8_1->m2e0;
    x19_1 = x8_1->m2e8;
    if (!x19_1) {
        goto L9d4414;
    }
n1:;
    x19_1->__add_shared();
L9d4414:;
    if (x20_1->m160 == 0 && x20_1->m161 == 0) {
        goto n5;
    }
L9d441c:;
    s0_1 = data_1cc6e88.m0;
    s0_2 = m2f4 - s0_1;
    m2f4 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        goto L9d4444;
    }
L9d4438:;
    m310.sub_09d0590(11);
L9d4444:;
    if (x19_1) {
        goto L9d4484;
    }
L9d4448:;
    return;
n5:;
    if (x20_1->m184 == 0) {
        goto L9d4438;
    }
n6:;
    fr0.m0 = sub_09d5940(1);
    x20_1->sub_091bbc0(&fr0);
    if (!x19_1) {
        goto L9d4448;
    }
L9d4484:;
    x19_1->__release_shared();
    goto L9d4448;
}
}

namespace at_9d5160 {
struct C_9d5160;
struct C_9d5160_1;
struct C_9d5160_8;
struct C_9d5160_2;
struct C_9d5160_3;
struct C_9d5160_4;
struct C_9d5160_5;
struct C_9d5160_6;
struct C_9d5160_7;
struct C_9d5160 {
    void f_9d5160();
    char _0[0x2a8];
    C_9d5160_1* m2a8;
};
struct C_9d5160_1 {
    char _0[0xf8];
    C_9d5160_3* mf8;
    C_9d5160_2* m100;
};
struct C_9d5160_8 {
};
struct C_9d5160_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    C_9d5160_8 m8;
};
struct C_9d5160_3 {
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
    virtual bool v13(void*);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual float v21(unsigned);
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_9d5160_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_9d5160_5 {
    void* m0;
    unsigned long m8;
};
struct C_9d5160_6 {
    unsigned char m0;
};
struct C_9d5160_7 {
    void* m0;
};
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16dfce9;
extern char data_1b51300;
extern C_9d5160_6 data_1cab498;
extern __attribute__((aligned(8))) C_9d5160_7 data_1cab4a0;
void C_9d5160::f_9d5160() {
    C_9d5160_1* x0_11;
    bool x0_2;
    C_9d5160_2* x19_1;
    Owner* x20_2;
    C_9d5160_3* x21_1;
    C_9d5160_2* x22_1;
    C_9d5160_1* x8_1;
    void* x8_8;
    C_9d5160_4 fr10;
    C_9d5160_5 fr0;
    x8_1 = m2a8;
    x21_1 = x8_1->mf8;
    x22_1 = x8_1->m100;
    if (x22_1) {
        ((Owner*)x22_1)->__add_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab498.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab498) != 0) {
        data_1cab4a0.m0 = &data_1b51300;
        __cxa_guard_release(&data_1cab498);
    }
    if (x21_1) {
        {
        auto c11_ = [&]() INLINE {
            if (x22_1) {
                ((Owner*)x22_1)->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_2 = x21_1->v13(&data_1cab4a0);
        c11.on = false;
        }
        if (x0_2) {
            if (x22_1) {
                x8_8 = &x22_1->m8;
                __atomic_fetch_add((unsigned long*)x8_8, 1, __ATOMIC_RELAXED);
                x19_1 = x22_1;
L9d51e4:;
                if (!__atomic_fetch_sub((unsigned long*)x8_8, 1, __ATOMIC_ACQ_REL)) {
                    x22_1->v2();
                    ((Owner*)x22_1)->__release_weak();
                }
            } else {
                x19_1 = nullptr;
            }
        } else {
L9d524c:;
            x19_1 = nullptr;
            x21_1 = nullptr;
            if (x22_1) {
                x8_8 = &x22_1->m8;
                goto L9d51e4;
            }
        }
    } else {
        goto L9d524c;
    }
    x21_1->v21(1);
    x21_1->m1c4 = 1;
    x0_11 = m2a8;
    fr0.m0 = &data_16dfce9;
    fr0.m8 = 3;
    {
    auto c12_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(c12_)> c12{c12_, true};
    put<25, unsigned long, unsigned, float>(&fr10, x0_11, (unsigned long)&fr0, 1, -1.0f);
    c12.on = false;
    }
    x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
}
}

namespace at_9d5940 {
struct C_9d5940;
struct C_9d5940_1;
struct C_9d5940_2;
struct C_9d5940_3;
struct C_9d5940 {
    V4 f_9d5940(unsigned long x1) noexcept;
    char _0[0x118];
    unsigned long m118;
    unsigned long m120;
};
struct C_9d5940_1 {
    char _0[0x1c];
    unsigned m1c;
    C_9d5940_3* m20;
};
struct C_9d5940_2 {
    float m0;
    float m4;
    float m8;
};
struct C_9d5940_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_9d5940_2* v9(unsigned);
};
V4 C_9d5940::f_9d5940(unsigned long x1) noexcept {
    unsigned long x9_1 = m118;
    unsigned long x8_1 = x1 & 255;
    if ((long)(m120 - x9_1) >> 3 > x8_1) {
        C_9d5940_1* x8_2 = *(C_9d5940_1**)((char*)x9_1 + (x8_1 << 3));
        C_9d5940_2* x0_2 = x8_2->m20->v9(x8_2->m1c);
        return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_2->m0), 1, x0_2->m4), 2, x0_2->m8);
    }
    return *(V4*)&nn::util::Vector3f::ConstantZero;
}
}

namespace at_9d64d0 {
struct C_9d64d0;
struct C_9d64d0_3;
struct C_9d64d0_1;
struct C_9d64d0_2;
struct C_9d64d0 {
    void f_9d64d0();
    char _0[0x8];
    C_9d64d0_1* m8;
    char _10[0x8];
    C_9d64d0_2* m18;
};
struct C_9d64d0_3 {
    void sub_09d0590(unsigned);
};
struct C_9d64d0_1 {
    char _0[0x310];
    C_9d64d0_3 m310;
};
struct C_9d64d0_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_9d64d0::f_9d64d0() {
    m8->m310.sub_09d0590(1);
    m18->m58 = 1;
}
}

namespace at_9d70f0 {
struct C_9d70f0;
struct C_9d70f0_1;
struct C_9d70f0 {
    unsigned f_9d70f0();
    char _0[0x88];
    C_9d70f0_1* m88;
};
struct C_9d70f0_1 {
    char _0[0x1c0];
    unsigned m1c0;
};
extern char data_1702080;
unsigned C_9d70f0::f_9d70f0() {
    unsigned x8_3 = m88->m1c0 - 1;
    if (x8_3 <= 6) {
        return *(unsigned*)((char*)&data_1702080 + ((long)(int)x8_3 << 2)) & 0xffffefff;
    }
    return 0xd727efe0;
}
}

namespace at_9d9020 {
struct C_9d9020;
struct C_9d9020_1;
struct C_9d9020_2;
struct C_9d9020 {
    void f_9d9020(void* x1, C_9d9020_1* x2);
    char _0[0x8];
    C_9d9020_2* m8;
};
struct C_9d9020_1 {
    unsigned char m0;
};
struct C_9d9020_2 {
    void sub_09d9030(void*, unsigned);
};
void C_9d9020::f_9d9020(void* x1, C_9d9020_1* x2) {
    m8->sub_09d9030(x1, x2->m0);
}
}

namespace at_9d9bb0 {
struct C_9d9bb0;
struct C_9d9bb0_1;
struct C_9d9bb0_2;
struct C_9d9bb0 {
    void f_9d9bb0();
    char _0[0x8];
    C_9d9bb0_1* m8;
};
struct C_9d9bb0_1 {
    char _0[0x2a8];
    C_9d9bb0_2* m2a8;
};
struct C_9d9bb0_2 {
    void sub_09d9bc0();
};
void C_9d9bb0::f_9d9bb0() {
    m8->m2a8->sub_09d9bc0();
}
}

namespace at_9da080 {
struct C_9da080;
struct C_9da080_1;
struct C_9da080_2;
struct C_9da080_3;
struct C_9da080_4;
struct C_9da080_5;
struct C_9da080 {
    unsigned f_9da080(C_9da080_4* x1, C_9da080_5* x2);
    void* m0;
};
struct C_9da080_1 {
    void* m0;
};
struct C_9da080_2 {
    unsigned char m0;
};
struct C_9da080_3 {
    unsigned char m0;
};
struct C_9da080_4 {
    void sub_09da110(void*);
};
struct C_9da080_5 {
    C_9da080_2* m0;
    void* m8;
};
extern C_9da080_3 data_16c4a19;
extern char data_16c4a21;
unsigned C_9da080::f_9da080(C_9da080_4* x1, C_9da080_5* x2) {
    C_9da080_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 8) {
        return 0;
    }
    void* x10_2 = m0;
    C_9da080_3* x11_2 = &data_16c4a19;
    C_9da080_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16c4a21) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_09da110(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_9da250 {
struct C_9da250_3;
struct C_9da250_0;
struct C_9da250_1;
struct C_9da250_2;
struct C_9da250_3 {
    void sub_09d0590(unsigned);
};
struct C_9da250_0 {
    char _0[0x310];
    C_9da250_3 m310;
};
struct C_9da250_1 {
    void sub_09d8600(void*);
    C_9da250_0* m0;
    Owner* m8;
};
struct C_9da250_2 {
    void sub_09d8600(void*);
    char _0[0x8];
    Owner* m8;
};
void f_9da250(void* x0) {
    Owner* x19_2;
    Owner* x19_3;
    C_9da250_0* x20_1;
    C_9da250_1 fr10;
    C_9da250_2 fr0;
    fr10.sub_09d8600(x0);
    x20_1 = fr10.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr10.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_09d8600(x0);
    c4.on = false;
    }
    x20_1->m310.sub_09d0590(4);
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr10.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_9dc510 {
struct C_9dc510;
struct C_9dc510_1;
struct C_9dc510 {
    void f_9dc510();
    char _0[0x18];
    C_9dc510_1* m18;
};
struct C_9dc510_1 {
    char _0[0x58];
    unsigned char m58;
};
void C_9dc510::f_9dc510() {
    m18->m58 = 1;
}
}

namespace at_9de2d0 {
struct C_9de2d0;
struct C_9de2d0_1;
struct C_9de2d0_2;
struct C_9de2d0 {
    void f_9de2d0();
    C_9de2d0_1* m0;
    void* m8;
    C_9de2d0_2* m10;
};
struct C_9de2d0_1 {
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
struct C_9de2d0_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_9de2d0::f_9de2d0() {
    C_9de2d0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_9de2d0_1* x0_1 = m0;
        x0_1->v18();
    }
    m10->m58 = 1;
}
}

namespace at_9de710 {
struct C_9de710;
struct C_9de710_1;
struct C_9de710_2;
struct C_9de710 {
    void sub_0943e90(void*, void*, void*);
    void f_9de710(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    void* m308;
    float m310;
};
struct C_9de710_1 {
    void* m0;
    unsigned long m8;
};
struct C_9de710_2 {
    void* m0;
    void* m8;
};
extern char data_16e4fad;
extern char data_1be6640;
void C_9de710::f_9de710(void* x1) {
    C_9de710_1 fr10;
    C_9de710_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e4fad;
    fr10.m8 = 16;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be6640;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = 1.0f;
}
}

namespace at_9dfd00 {
struct C_9dfd00;
struct C_9dfd00_1;
struct C_9dfd00_2;
struct C_9dfd00_3;
struct C_9dfd00_4;
struct C_9dfd00 {
    C_9dfd00_1 f_9dfd00();
    char _0[0xd8];
    void* md8;
    Owner* me0;
    char _e8[0x1f8];
    void* m2e0;
    Owner* m2e8;
};
struct C_9dfd00_1 {
    C_9dfd00_1() {}
    C_9dfd00_1(const C_9dfd00_1&);
    void* m0;
    void* m8;
};
struct C_9dfd00_2 {
    void sub_09dfe90(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_9dfd00_3 {
    void* m0;
    unsigned long m8;
};
struct C_9dfd00_4 {
    void* m0;
    Owner* m8;
};
extern char data_16ba286;
C_9dfd00_1 C_9dfd00::f_9dfd00() {
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    void* x8_4;
    Owner* x9_5;
    C_9dfd00_1 result;
    C_9dfd00_2 fr20;
    C_9dfd00_3 fr10;
    C_9dfd00_4 fr0;
    fr10.m0 = &data_16ba286;
    fr10.m8 = 9;
    x20_1 = me0;
    fr0.m0 = md8;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_09dfe90(this, &fr10, &fr0);
    c4.on = false;
    }
    x8_4 = fr20.m0;
    x9_5 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x20_2 = m2e8;
    m2e0 = x8_4;
    m2e8 = x9_5;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr20.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr0.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_9dfe90 {
struct C_9dfe90;
struct C_9dfe90_1;
struct C_9dfe90_2;
struct C_9dfe90_3;
struct C_9dfe90_4;
struct C_9dfe90 {
    void sub_093ddc0(void*, void*, void*);
    void f_9dfe90(C_9dfe90_2* x1, void* x2, C_9dfe90_3* x3);
    void* m0;
    void* m8;
};
struct C_9dfe90_1 {
    void sub_09dff20(void*);
    void* m0;
    C_9dfe90_4* m8;
};
struct C_9dfe90_2 {
    char _0[0x88];
    void* m88;
};
struct C_9dfe90_3 {
    void* m0;
};
struct C_9dfe90_4 {
    void sub_09dd1e0() noexcept;
};
void C_9dfe90::f_9dfe90(C_9dfe90_2* x1, void* x2, C_9dfe90_3* x3) {
    C_9dfe90_1 fr0;
    if (!x1->m88) {
        m0 = nullptr;
        m8 = nullptr;
    } else if (!x3->m0) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        fr0.sub_09dff20(x1);
        {
        auto c3_ = [&]() INLINE {
            fr0.m8->sub_09dd1e0();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_093ddc0(fr0.m0, x2, x3);
        c3.on = false;
        }
        fr0.m8->sub_09dd1e0();
    }
}
}

}
// family 0x09d0b20 _ZN3per9at_9d0b208C_9d0b208f_9d0b20Ev
// family 0x09d0ea0 _ZN3per9at_9d0ea08C_9d0ea08f_9d0ea0Ev
// family 0x09d3110 _ZN3per9at_9d31108C_9d31108f_9d3110Ev
// family 0x09d3aa0 _ZN3per9at_9d3aa08C_9d3aa08f_9d3aa0Ev
// family 0x09d3d60 _ZN3per9at_9d3d608C_9d3d608f_9d3d60Ev
// family 0x09d3e00 _ZN3per9at_9d3e008C_9d3e008f_9d3e00Ev
// family 0x09d43e0 _ZN3per9at_9d43e08C_9d43e08f_9d43e0Ev
// family 0x09d5160 _ZN3per9at_9d51608C_9d51608f_9d5160Ev
// family 0x09d5940 _ZN3per9at_9d59408C_9d59408f_9d5940Em
// family 0x09d64d0 _ZN3per9at_9d64d08C_9d64d08f_9d64d0Ev
// family 0x09d70f0 _ZN3per9at_9d70f08C_9d70f08f_9d70f0Ev
// family 0x09d9020 _ZN3per9at_9d90208C_9d90208f_9d9020EPvPNS0_10C_9d9020_1E
// family 0x09d9bb0 _ZN3per9at_9d9bb08C_9d9bb08f_9d9bb0Ev
// family 0x09da080 _ZN3per9at_9da0808C_9da0808f_9da080EPNS0_10C_9da080_4EPNS0_10C_9da080_5E
// family 0x09da250 _ZN3per9at_9da2508f_9da250EPv
// family 0x09dc510 _ZN3per9at_9dc5108C_9dc5108f_9dc510Ev
// family 0x09de2d0 _ZN3per9at_9de2d08C_9de2d08f_9de2d0Ev
// family 0x09de710 _ZN3per9at_9de7108C_9de7108f_9de710EPv
// family 0x09dfd00 _ZN3per9at_9dfd008C_9dfd008f_9dfd00Ev
// family 0x09dfe90 _ZN3per9at_9dfe908C_9dfe908f_9dfe90EPNS0_10C_9dfe90_2EPvPNS0_10C_9dfe90_3E
