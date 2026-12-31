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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_8d2760 {
unsigned sub_08d27a0(unsigned);
unsigned long sub_08d27e0(unsigned);
void sub_08d2880(unsigned);
void f_8d2760(unsigned p0) {
    unsigned long x0 = p0;
    if (sub_08d27a0((unsigned)x0) >> 0 & 1) {
        sub_08d2880((unsigned)sub_08d27e0((unsigned)x0));
        return;
    }
}
}

namespace at_8d27a0 {
unsigned f_8d27a0(unsigned p0) {
    unsigned long x0;
    x0 = p0;
    switch ((unsigned long)(unsigned)x0 & 255) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 16: case 113: case 126: goto L8d27cc;
    default: goto L8d27d0;
    }
L8d27cc:;
    return 1;
L8d27d0:;
    return 0;
}
}

namespace at_8d2940 {
struct C_8d2940_0;
struct C_8d2940_1;
struct C_8d2940_2;
struct C_8d2940_3;
struct C_8d2940_4;
struct C_8d2940_5;
struct C_8d2940_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_8d2940_1 {
    char _0[0x70];
    void* m70;
    unsigned m78;
};
struct C_8d2940_2 {
    void sub_0899bc0(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    C_8d2940_1* m10;
};
struct C_8d2940_3 {
    void* m0;
    unsigned long m8;
};
struct C_8d2940_4 {
    C_8d2940_0* m0;
};
struct C_8d2940_5 {
    bool sub_0dfa920(void*);
};
extern __attribute__((aligned(8))) C_8d2940_4 data_1cb2990;
extern C_8d2940_5 data_1cc1120;
bool f_8d2940(unsigned p0) {
    bool x0_4;
    C_8d2940_0* x0_9;
    bool x19_2;
    C_8d2940_0* x1_1;
    Owner* x20_2;
    C_8d2940_1* x8_1;
    unsigned long x8_2;
    void* x9_1;
    C_8d2940_2 fr18;
    C_8d2940_3 fr8;
    x1_1 = data_1cb2990.m0;
    if (!x1_1) {
        x0_9 = (C_8d2940_0*)::operator new(32);
        x1_1 = x0_9;
        x0_9->m0 = nullptr;
        x0_9->m18 = nullptr;
        x0_9->m8 = nullptr;
        x0_9->m10 = nullptr;
        data_1cb2990.m0 = x0_9;
    }
    fr18.sub_0899bc0(x1_1, p0);
    x8_1 = fr18.m10;
    if (x8_1) {
        x9_1 = x8_1->m70;
        x8_2 = x8_1->m78;
        fr8.m0 = x9_1;
        if (!x9_1) {
            x8_2 = 0;
        }
        fr8.m8 = x8_2;
        if (x8_2 != 0) {
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_3e = fr18.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_4 = data_1cc1120.sub_0dfa920(&fr8);
            c4.on = false;
            }
            x19_2 = x0_4;
        } else {
L8d29d8:;
            x19_2 = 0;
        }
    } else {
        goto L8d29d8;
    }
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_8d2a70 {
struct C_8d2a70_0;
struct C_8d2a70_1;
struct C_8d2a70_2;
struct C_8d2a70_3;
struct C_8d2a70_4;
struct C_8d2a70_5;
struct C_8d2a70_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_8d2a70_1 {
    char _0[0x70];
    void* m70;
    unsigned m78;
};
struct C_8d2a70_2 {
    void sub_0899bc0(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    C_8d2a70_1* m10;
};
struct C_8d2a70_3 {
    void* m0;
    unsigned long m8;
};
struct C_8d2a70_4 {
    C_8d2a70_0* m0;
};
struct C_8d2a70_5 {
    void sub_0dfa7b0(void*, unsigned);
};
extern C_8d2a70_4 data_1cb2990;
extern C_8d2a70_5 data_1cc1120;
void f_8d2a70(unsigned p0) {
    C_8d2a70_0* x0_7;
    Owner* x19_2;
    C_8d2a70_0* x1_1;
    C_8d2a70_1* x8_1;
    unsigned long x8_2;
    void* x9_1;
    C_8d2a70_2 fr18;
    C_8d2a70_3 fr8;
    x1_1 = data_1cb2990.m0;
    if (!x1_1) {
        x0_7 = (C_8d2a70_0*)::operator new(32);
        x1_1 = x0_7;
        x0_7->m0 = nullptr;
        x0_7->m8 = nullptr;
        x0_7->m10 = nullptr;
        x0_7->m18 = nullptr;
        data_1cb2990.m0 = x0_7;
    }
    fr18.sub_0899bc0(x1_1, p0);
    x8_1 = fr18.m10;
    if (x8_1) {
        x9_1 = x8_1->m70;
        x8_2 = x8_1->m78;
        fr8.m0 = x9_1;
        if (!x9_1) {
            x8_2 = 0;
        }
        fr8.m8 = x8_2;
        if (x8_2 != 0) {
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_2e = fr18.m8;
                if (x20_2e) {
                    x20_2e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            data_1cc1120.sub_0dfa7b0(&fr8, 1);
            c4.on = false;
            }
        }
    }
    x19_2 = fr18.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8d3f20 {
struct C_8d3f20_1;
struct C_8d3f20;
struct C_8d3f20_1 {
    void sub_08d48b0();
};
struct C_8d3f20 {
    void f_8d3f20();
    void* m0;
    C_8d3f20_1 m8;
};
extern char data_1bcb6d8;
void C_8d3f20::f_8d3f20() {
    m0 = &data_1bcb6d8;
    m8.sub_08d48b0();
}
}

namespace at_8d5180 {
struct C_8d5180;
struct C_8d5180_1;
struct C_8d5180 {
    void f_8d5180();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_8d5180_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_8d5180_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bcb6a0;
void C_8d5180::f_8d5180() {
    m0 = &data_1bcb6a0;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_8d5230 {
struct C_8d5230;
struct C_8d5230_1;
struct C_8d5230 {
    void f_8d5230();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_8d5230_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_8d5230_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bcb6a0;
void C_8d5230::f_8d5230() {
    m0 = &data_1bcb6a0;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_8d5340 {
struct C_8d5340;
struct C_8d5340_1;
struct C_8d5340 {
    void f_8d5340();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_8d5340_1* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
};
struct C_8d5340_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bcb648;
extern char data_1bcb6a0;
void C_8d5340::f_8d5340() {
    m0 = &data_1bcb648;
    m18 = &data_1bcb6a0;
    m40 = &data_1b59608;
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    Owner* x20_1 = m38;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_8d5400 {
struct C_8d5400;
struct C_8d5400_1;
struct C_8d5400 {
    void f_8d5400();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_8d5400_1* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
};
struct C_8d5400_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bcb648;
extern char data_1bcb6a0;
void C_8d5400::f_8d5400() {
    m0 = &data_1bcb648;
    m18 = &data_1bcb6a0;
    m40 = &data_1b59608;
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    Owner* x20_1 = m38;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m28;
    if (x0_3) {
        x0_3->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_8d54d0 {
struct C_8d54d0;
struct C_8d54d0_1;
struct C_8d54d0 {
    void f_8d54d0();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    Owner* m28;
    char _30[0x8];
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_8d54d0_1* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
};
struct C_8d54d0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bcb6a0;
void C_8d54d0::f_8d54d0() {
    m18 = &data_1bcb6a0;
    m40 = &data_1b59608;
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    Owner* x20_1 = m38;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m28;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_8d5ad0 {
struct C_8d5ad0_0;
struct C_8d5ad0_1;
struct C_8d5ad0_2;
struct C_8d5ad0_3;
struct C_8d5ad0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_8d5ad0_1 {
    void sub_0899bc0(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    C_8d5ad0_3* m10;
};
struct C_8d5ad0_2 {
    C_8d5ad0_0* m0;
};
struct C_8d5ad0_3 {
    bool sub_08d5bc0();
};
extern C_8d5ad0_2 data_1cb2990;
bool f_8d5ad0(unsigned p0) {
    bool x0_3;
    C_8d5ad0_0* x0_8;
    C_8d5ad0_0* x1_1;
    Owner* x20_2;
    C_8d5ad0_1 fr8;
    x1_1 = data_1cb2990.m0;
    if (!x1_1) {
        x0_8 = (C_8d5ad0_0*)::operator new(32);
        x1_1 = x0_8;
        x0_8->m0 = nullptr;
        x0_8->m8 = nullptr;
        x0_8->m10 = nullptr;
        x0_8->m18 = nullptr;
        data_1cb2990.m0 = x0_8;
    }
    fr8.sub_0899bc0(x1_1, p0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr8.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3 = fr8.m10->sub_08d5bc0();
    c4.on = false;
    }
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x0_3;
}
}

namespace at_8d65f0 {
struct C_8d65f0 {
    void sub_001de40();
    void f_8d65f0();
    char _0[0x2d0];
    void* m2d0;
    Owner* m2d8;
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    Owner* m2f8;
    char _300[0x18];
    void* m318;
    Owner* m320;
};
void C_8d65f0::f_8d65f0() {
    Owner* x20_1 = m320;
    m318 = nullptr;
    m320 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2d8;
    m2d0 = nullptr;
    m2d8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2f8;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

namespace at_8d77e0 {
struct C_8d77e0 {
    void sub_0890950();
    void f_8d77e0();
    char _0[0x388];
    void* m388;
    Owner* m390;
    void* m398;
    Owner* m3a0;
    void* m3a8;
    Owner* m3b0;
    void* m3b8;
    Owner* m3c0;
};
void C_8d77e0::f_8d77e0() {
    Owner* x20_1 = m390;
    m388 = nullptr;
    m390 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3a0;
    m398 = nullptr;
    m3a0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m3b0;
    m3a8 = nullptr;
    m3b0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m3c0;
    m3b8 = nullptr;
    m3c0 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_0890950();
}
}

namespace at_8d9ea0 {
struct C_8d9ea0 {
    void sub_104a400(unsigned, unsigned);
    void f_8d9ea0() noexcept;
    char _0[0x68];
    void* m68;
    Owner* m70;
    unsigned m78;
    unsigned m7c;
    unsigned m80;
    unsigned m84;
};
void C_8d9ea0::f_8d9ea0() noexcept {
    Owner* x20_1;
    unsigned x2_1;
    unsigned x2_2;
    x2_1 = m78;
    if (x2_1 != 0) {
        sub_104a400(m80, x2_1);
        m78 = 0;
    }
    x2_2 = m7c;
    if (x2_2 != 0) {
        sub_104a400(m84, x2_2);
        m7c = 0;
    }
    *(void**)((char*)this + 128) = (void*)0xfffffffffffffffful;
    m68 = nullptr;
    x20_1 = m70;
    m70 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
}
}

namespace at_8da210 {
struct C_8da210;
struct C_8da210_1;
struct C_8da210_2;
struct C_8da210_3;
struct C_8da210_4;
struct C_8da210_5;
struct C_8da210_6;
struct C_8da210_7;
struct C_8da210 {
    void f_8da210(C_8da210_3* x1, bool p2);
    char _0[0x40];
    unsigned m40;
    char _44[0x44];
    C_8da210_1* m88;
};
struct C_8da210_1 {
    float m0;
};
struct C_8da210_2 {
    char _0[0x30];
    V4 m30;
};
struct C_8da210_3 {
    C_8da210_4* m0;
    int m8;
};
struct C_8da210_4 {
    char _0[0x60];
    C_8da210_5* m60;
};
struct C_8da210_5 {
    char _0[0x10];
    C_8da210_6* m10;
};
struct C_8da210_6 {
    char _0[0x38];
    C_8da210_7* m38;
};
struct C_8da210_7 {
    char _0[0x20];
    unsigned long m20;
};
void C_8da210::f_8da210(C_8da210_3* x1, bool p2) {
    float s0_2;
    if ((m40 & 1073741847) == 23) {
        unsigned long x8_3 = (long)x1->m8;
        C_8da210_1* x9_3 = m88;
        if (x9_3) {
            float s0_1 = x9_3->m0;
            s0_2 = (p2 != 0 ? -s0_1 : s0_1);
        } else {
            s0_2 = 0.0f;
        }
        C_8da210_2* x8_4 = (C_8da210_2*)((char*)x1->m0->m60->m10->m38->m20 + (x8_3 << 6));
        V4 q1_2 = x8_4->m30;
        x8_4->m30 = vMix(q1_2, vOne(s0_2 + vGet(q1_2, 0)), 4, 1, 2, 3);
    }
}
}

namespace at_8da830 {
struct C_8da830;
struct C_8da830_1;
struct C_8da830 {
    void f_8da830(void* x1);
    char _0[0x8];
    C_8da830_1* m8;
};
struct C_8da830_1 {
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
    virtual void v16(void*, unsigned);
};
void C_8da830::f_8da830(void* x1) {
    m8->v16(x1, 1);
}
}

namespace at_8daa90 {
struct C_8daa90;
struct C_8daa90_1;
struct C_8daa90 {
    void f_8daa90(void* x1);
    char _0[0x8];
    C_8daa90_1* m8;
};
struct C_8daa90_1 {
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
    virtual void v16(void*, unsigned);
};
void C_8daa90::f_8daa90(void* x1) {
    m8->v16(x1, 0);
}
}

namespace at_8dd390 {
struct C_8dd390 {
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
    void f_8dd390();
    char _8[0x145];
    unsigned char m14d;
};
void C_8dd390::f_8dd390() {
    if (m14d == 0) {
        return;
    }
    v18();
}
}

namespace at_8ddc00 {
struct C_8ddc00;
struct C_8ddc00_1;
struct C_8ddc00 {
    void sub_08ddeb0(unsigned);
    void f_8ddc00() noexcept;
    char _0[0x14d];
    unsigned char m14d;
    unsigned char m14e;
};
struct C_8ddc00_1 {
    unsigned m0;
};
extern C_8ddc00_1 data_1cb2b80;
void C_8ddc00::f_8ddc00() noexcept {
    m14d = 0;
    data_1cb2b80.m0 = data_1cb2b80.m0 - 1;
    if (m14e != 0) {
        sub_08ddeb0(0);
    }
}
}

namespace at_8dde80 {
float f_8dde80() {
    return 6.5f;
}
}

namespace at_8dde90 {
float f_8dde90() {
    return 4.0f;
}
}

namespace at_8ddea0 {
float f_8ddea0() {
    return 1.0f;
}
}

namespace at_8dee00 {
struct C_8dee00_1;
struct C_8dee00;
struct C_8dee00_2;
struct C_8dee00_3;
struct C_8dee00_1 {
    C_8dee00_1* sub_08ded10(unsigned long);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    unsigned short m58;
    unsigned char m5a;
    unsigned char m5b;
    unsigned char m5c;
};
struct C_8dee00 {
    void* f_8dee00(C_8dee00_2* x1, C_8dee00_3* x2, unsigned p3);
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    V4 m20;
    V4 m30;
    V4 m40;
    V4 m50;
    unsigned m60;
    char _64[0x4];
    C_8dee00_1 m68;
};
struct C_8dee00_2 {
    char _0[0x30];
    unsigned long m30;
};
struct C_8dee00_3 {
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    unsigned m30;
    unsigned m34;
    char _38[0x4];
    unsigned char m3c;
    unsigned char m3d;
    unsigned char m3e;
    unsigned char m3f;
};
extern char data_1bcc0e0;
void* C_8dee00::f_8dee00(C_8dee00_2* x1, C_8dee00_3* x2, unsigned p3) {
    m0 = &data_1bcc0e0;
    m18 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m10 = *(void**)&nn::util::Vector3f::ConstantZero;
    m60 = x2->m34;
    unsigned x8_6 = x2->m3c;
    C_8dee00_1* x0_1 = &m68;
    x0_1->m0 = nullptr;
    x0_1->m48 = nullptr;
    x0_1->m50 = nullptr;
    *(unsigned*)((char*)x0_1 - 4) = x8_6;
    x0_1->m8 = nullptr;
    x0_1->m40 = nullptr;
    x0_1->m18 = nullptr;
    x0_1->m30 = nullptr;
    x0_1->m28 = nullptr;
    x0_1->m58 = 1;
    x0_1->m20 = nullptr;
    x0_1->m38 = nullptr;
    x0_1->m10 = nullptr;
    x0_1->m5a = x2->m3e;
    x0_1->m5b = x2->m3f;
    x0_1->m5c = x2->m3d;
    unsigned long x8_11 = x2->m30;
    if ((unsigned)x8_11 != 0xffffffff) {
        x0_1 = x0_1->sub_08ded10(x1->m30 + x8_11);
    }
    V4 q0_1 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    m20 = vSet(vSet(vSet(q0_1, 0, x2->m0), 1, x2->m4), 2, x2->m8);
    m30 = vSet(vSet(vSet(q0_1, 0, x2->mc), 1, x2->m10), 2, x2->m14);
    m40 = vSet(vSet(vSet(q0_1, 0, x2->m18), 1, x2->m1c), 2, x2->m20);
    auto v_31_ = x2->m28;
    V4 q0_4 = vSet(vSet(vSet(q0_1, 0, x2->m24), 1, v_31_), 2, x2->m2c);
    m60 = p3;
    m50 = q0_4;
    return x0_1;
}
}

namespace at_8df740 {
struct C_8df740_2;
struct C_8df740;
struct C_8df740_1;
struct C_8df740_3;
struct C_8df740_2 {
};
struct C_8df740 {
    void f_8df740();
    char _0[0x10];
    C_8df740_2 m10;
    char _11[0x197];
    C_8df740_3* m1a8;
    char _1b0[0x9a];
    unsigned char m24a;
};
struct C_8df740_1 {
    void sub_08e2eb0(unsigned);
};
struct C_8df740_3 {
    char _0[0xc0];
    unsigned char mc0;
};
void C_8df740::f_8df740() {
    C_8df740_1* ad0 = (C_8df740_1*)&m10;
    if (m24a != 0 || m1a8->mc0 == 0) {
        ad0->sub_08e2eb0(4);
        return;
    }
    ad0->sub_08e2eb0(1);
}
}

namespace at_8df770 {
struct C_8df770;
struct C_8df770_1;
struct C_8df770_2;
struct C_8df770_4;
struct C_8df770_3;
struct C_8df770 {
    void f_8df770();
    char _0[0x180];
    void* m180;
    Owner* m188;
    void* m190;
    Owner* m198;
    char _1a0[0x8];
    C_8df770_3* m1a8;
};
struct C_8df770_1 {
    void sub_0fbbe50(void*, void*);
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
};
struct C_8df770_2 {
    void* m0;
    void* m8;
};
struct C_8df770_4 {
};
struct C_8df770_3 {
    char _0[0x68];
    C_8df770_4 m68;
    char _69[0x4f];
    void* mb8;
};
void sub_0fb9660();
extern Single<1208>* data_1cc6db8;
void C_8df770::f_8df770() {
    C_8df770_1 fr10;
    C_8df770_2 fr0;
    void* x1_1 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    C_8df770_3* x8_2 = m1a8;
    void* x9_1 = &x8_2->m68;
    void* x8_3 = x8_2->mb8;
    fr0.m0 = x9_1;
    fr0.m8 = x8_3;
    fr10.sub_0fbbe50(x1_1, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m188;
    m180 = x8_4;
    m188 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    void* x8_5 = fr10.m10;
    Owner* x9_3 = fr10.m18;
    fr10.m10 = nullptr;
    fr10.m18 = nullptr;
    Owner* x20_2 = m198;
    m190 = x8_5;
    m198 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = fr10.m18;
    if (x19_2) {
        x19_2->__release_shared();
    }
    Owner* x19_3 = fr10.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

}
// family 0x08d2760 _ZN3per9at_8d27608f_8d2760Ej
// family 0x08d27a0 _ZN3per9at_8d27a08f_8d27a0Ej
// family 0x08d2940 _ZN3per9at_8d29408f_8d2940Ej
// family 0x08d2a70 _ZN3per9at_8d2a708f_8d2a70Ej
// family 0x08d3f20 _ZN3per9at_8d3f208C_8d3f208f_8d3f20Ev
// family 0x08d5180 _ZN3per9at_8d51808C_8d51808f_8d5180Ev
// family 0x08d5230 _ZN3per9at_8d52308C_8d52308f_8d5230Ev
// family 0x08d5340 _ZN3per9at_8d53408C_8d53408f_8d5340Ev
// family 0x08d5400 _ZN3per9at_8d54008C_8d54008f_8d5400Ev
// family 0x08d54d0 _ZN3per9at_8d54d08C_8d54d08f_8d54d0Ev
// family 0x08d5ad0 _ZN3per9at_8d5ad08f_8d5ad0Ej
// family 0x08d65f0 _ZN3per9at_8d65f08C_8d65f08f_8d65f0Ev
// family 0x08d77e0 _ZN3per9at_8d77e08C_8d77e08f_8d77e0Ev
// family 0x08d9ea0 _ZN3per9at_8d9ea08C_8d9ea08f_8d9ea0Ev
// family 0x08da210 _ZN3per9at_8da2108C_8da2108f_8da210EPNS0_10C_8da210_3Eb
// family 0x08da830 _ZN3per9at_8da8308C_8da8308f_8da830EPv
// family 0x08daa90 _ZN3per9at_8daa908C_8daa908f_8daa90EPv
// family 0x08dd390 _ZN3per9at_8dd3908C_8dd3908f_8dd390Ev
// family 0x08ddc00 _ZN3per9at_8ddc008C_8ddc008f_8ddc00Ev
// family 0x08dde80 _ZN3per9at_8dde808f_8dde80Ev
// family 0x08dde90 _ZN3per9at_8dde908f_8dde90Ev
// family 0x08ddea0 _ZN3per9at_8ddea08f_8ddea0Ev
// family 0x08dee00 _ZN3per9at_8dee008C_8dee008f_8dee00EPNS0_10C_8dee00_2EPNS0_10C_8dee00_3Ej
// family 0x08df740 _ZN3per9at_8df7408C_8df7408f_8df740Ev
// family 0x08df770 _ZN3per9at_8df7708C_8df7708f_8df770Ev
