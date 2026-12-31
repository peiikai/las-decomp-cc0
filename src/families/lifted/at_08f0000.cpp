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

namespace per {
namespace at_8f0400 {
struct C_8f0400 {
    void f_8f0400();
    void* m0;
    void* m8;
    void* m10;
};
void C_8f0400::f_8f0400() {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        void* x0_2 = *(void**)((char*)x8_1 - 8);
        *(void**)((char*)x8_1 - 8) = nullptr;
        if (x0_2) {
            ::operator delete(x0_2);
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_8f07c0 {
struct C_8f07c0;
struct C_8f07c0_1;
struct C_8f07c0 {
    void f_8f07c0();
    void* m0;
    void* m8;
    void* m10;
};
struct C_8f07c0_1 {
    virtual void v0();
    virtual void v1();
};
void C_8f07c0::f_8f07c0() {
    void* x20_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_8f07c0_1* x0_2 = *(C_8f07c0_1**)((char*)x8_1 - 8);
        *(C_8f07c0_1**)((char*)x8_1 - 8) = nullptr;
        if (x0_2) {
            x0_2->v1();
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_8f0850 {
void sub_08008b0();
void sub_0800950();
extern char data_1cb22a8;
extern char data_1cb22b8;
unsigned long f_8f0850(void* x0, void* x1) {
    unsigned long x0_1;
    sub_08008b0();
    if ((void*)x1 != (void*)&data_1cb22a8) {
        sub_0800950();
        x0_1 = (void*)x1 == (void*)&data_1cb22b8;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_8f08c0 {
struct C_8f08c0_2;
struct C_8f08c0;
struct C_8f08c0_1;
struct C_8f08c0_2 {
    void sub_08f1230();
};
struct C_8f08c0 {
    void sub_08f12a0();
    void f_8f08c0();
    void* m0;
    char _8[0x2b0];
    void* m2b8;
    void* m2c0;
    char _2c8[0x8];
    C_8f08c0_2 m2d0;
    char _2d1[0x27];
    void* m2f8;
    char _300[0x8];
    C_8f08c0_1* m308;
};
struct C_8f08c0_1 {
    C_8f08c0_1* m0;
};
extern char data_1bcc4c0;
void C_8f08c0::f_8f08c0() {
    C_8f08c0_1* x20_1;
    m0 = &data_1bcc4c0;
    C_8f08c0_1* x0_1 = m308;
    if (x0_1) {
        do {
            x20_1 = x0_1->m0;
            ::operator delete(x0_1);
            x0_1 = x20_1;
        } while (x20_1);
    }
    void* x0_2 = m2f8;
    m2f8 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    m2d0.sub_08f1230();
    void* x0_4 = m2b8;
    if (x0_4) {
        m2c0 = x0_4;
        ::operator delete(x0_4);
    }
    sub_08f12a0();
}
}

namespace at_8f0970 {
struct C_8f0970;
struct C_8f0970_1;
struct C_8f0970_2;
struct C_8f0970_3;
struct C_8f0970 {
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
    virtual void v16(void*, void*);
    C_8f0970_1 f_8f0970();
};
struct C_8f0970_1 {
    C_8f0970_1() {}
    C_8f0970_1(const C_8f0970_1&);
    void* m0;
    void* m8;
};
struct C_8f0970_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_8f0970_3* m20;
    char _28[0x8];
};
struct C_8f0970_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bcc5c0;
C_8f0970_1 C_8f0970::f_8f0970() {
    void* x1;
    C_8f0970_1 result;
    C_8f0970_2 fr0;
    result.m0 = nullptr;
    result.m8 = nullptr;
    fr0.m0 = &data_1bcc5c0;
    fr0.m8 = &result;
    fr0.m20 = (C_8f0970_3*)&fr0;
    v16(x1, &fr0);
    C_8f0970_3* x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    return result;
}
}

namespace at_8f0ae0 {
struct C_8f0ae0;
struct C_8f0ae0_1;
struct C_8f0ae0_2;
struct C_8f0ae0 {
    void* f_8f0ae0(void* x1);
    char _0[0x210];
    C_8f0ae0_2* m210;
    C_8f0ae0_2* m218;
};
struct C_8f0ae0_1 {
    unsigned m0;
};
struct C_8f0ae0_2 {
    C_8f0ae0_1* m0;
};
void* C_8f0ae0::f_8f0ae0(void* x1) {
    C_8f0ae0_1* x10_3;
    C_8f0ae0_2* x8_2;
    C_8f0ae0_2* x9_1;
    C_8f0ae0_2* x9_2;
    if ((unsigned long)x1 == 0xffffffff) {
        return nullptr;
    }
    x9_1 = m210;
    x8_2 = m218;
    if (x9_1 == x8_2 || (unsigned long)x9_1->m0->m0 == (unsigned long)x1) {
L8f0b14:;
        if (x9_1 != x8_2) {
            return x9_1->m0;
        }
        return nullptr;
    }
    x9_2 = x9_1 + 1;
    do {
        if (x8_2 == x9_2) {
            return nullptr;
        }
        x10_3 = x9_2->m0;
        x9_2 = x9_2 + 1;
        if ((unsigned long)x10_3->m0 == (unsigned long)x1) {
            break;
        }
    } while (1);
    x9_1 = x9_2 - 1;
    goto L8f0b14;
}
}

namespace at_8f0da0 {
struct C_8f0da0 {
    unsigned long f_8f0da0();
    char _0[0x2b0];
    unsigned char m2b0;
};
unsigned long C_8f0da0::f_8f0da0() {
    return (unsigned long)(m2b0 < 3);
}
}

namespace at_8f0dc0 {
struct C_8f0dc0 {
    V4 f_8f0dc0();
    char _0[0x2b3];
    unsigned char m2b3;
    unsigned char m2b4;
    unsigned char m2b5;
    unsigned char m2b6;
};
V4 C_8f0dc0::f_8f0dc0() {
    return vMix(vMix(vMix(vOne((float)m2b3 / 255.0f), vOne((float)m2b4 / 255.0f), 0, 4, 2, 3), vOne((float)m2b5 / 255.0f), 0, 1, 4, 3), vOne((float)m2b6 / 255.0f), 0, 1, 2, 4);
}
}

namespace at_8f0e20 {
struct C_8f0e20 {
    unsigned long f_8f0e20();
    char _0[0x2b8];
    unsigned long m2b8;
    unsigned long m2c0;
};
unsigned long C_8f0e20::f_8f0e20() {
    return ((long)(m2c0 - m2b8) >> 4) * 0xaaaaaaaaaaaaaaabul;
}
}

namespace at_8f0e40 {
struct C_8f0e40 {
    unsigned long f_8f0e40(unsigned long x1);
    char _0[0x2b8];
    unsigned long m2b8;
    unsigned long m2c0;
};
void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned long C_8f0e40::f_8f0e40(unsigned long x1) {
    unsigned long x9_1 = m2c0;
    unsigned long x8_1 = m2b8;
    if (((long)(x9_1 - x8_1) >> 4) * 0xaaaaaaaaaaaaaaabul > x1) {
        return x1 * 48 + x8_1;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m2b8);
}
}

namespace at_8f11b0 {
struct C_8f11b0;
struct C_8f11b0_1;
struct C_8f11b0_2;
struct C_8f11b0 {
    unsigned long f_8f11b0(C_8f11b0_2* x1);
    char _0[0x8];
    C_8f11b0_1* m8;
};
struct C_8f11b0_1 {
    void* m0;
    Owner* m8;
};
struct C_8f11b0_2 {
    void* m0;
    Owner* m8;
};
unsigned long C_8f11b0::f_8f11b0(C_8f11b0_2* x1) {
    C_8f11b0_1* x8_1 = m8;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_shared();
    }
    Owner* x19_1 = x8_1->m8;
    x8_1->m0 = x10_1;
    x8_1->m8 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return 1;
}
}

namespace at_8f1230 {
struct C_8f1230;
struct C_8f1230_1;
struct C_8f1230_2;
struct C_8f1230 {
    void f_8f1230();
    void* m0;
    char _8[0x8];
    C_8f1230_2* m10;
};
struct C_8f1230_1 {
    C_8f1230_1* m0;
};
struct C_8f1230_2 {
    C_8f1230_1* m0;
};
void C_8f1230::f_8f1230() {
    C_8f1230_1* x21_1;
    C_8f1230_2* x0_1 = m10;
    if (x0_1) {
        C_8f1230_1* x20_1 = x0_1->m0;
        ::operator delete(x0_1);
        if (x20_1) {
            do {
                x21_1 = x20_1->m0;
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1);
        }
    }
    void* x0_2 = m0;
    m0 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_8f12a0 {
struct C_8f12a0_8;
struct C_8f12a0_7;
struct C_8f12a0_6;
struct C_8f12a0_5;
struct C_8f12a0_4;
struct C_8f12a0_3;
struct C_8f12a0;
struct C_8f12a0_1;
struct C_8f12a0_2;
struct C_8f12a0_8 {
    void sub_08f1440();
};
struct C_8f12a0_7 {
    void sub_08f14c0();
};
struct C_8f12a0_6 {
    void sub_08f1560();
};
struct C_8f12a0_5 {
    void sub_08f1630();
};
struct C_8f12a0_4 {
    void sub_08e6950();
};
struct C_8f12a0_3 {
    void sub_08e6950();
};
struct C_8f12a0 {
    void f_8f12a0();
    void* m0;
    void* m8;
    C_8f12a0_3 m10;
    char _11[0x2f];
    void* m40;
    void* m48;
    char _50[0x10];
    void* m60;
    void* m68;
    char _70[0x10];
    void* m80;
    void* m88;
    char _90[0x10];
    void* ma0;
    void* ma8;
    char _b0[0x10];
    void* mc0;
    void* mc8;
    char _d0[0x10];
    void* me0;
    C_8f12a0_4 me8;
    char _e9[0x2f];
    void* m118;
    void* m120;
    char _128[0x10];
    void* m138;
    void* m140;
    char _148[0x10];
    void* m158;
    void* m160;
    char _168[0x10];
    void* m178;
    void* m180;
    char _188[0x10];
    void* m198;
    void* m1a0;
    char _1a8[0x38];
    C_8f12a0_5 m1e0;
    char _1e1[0x17];
    C_8f12a0_6 m1f8;
    char _1f9[0x17];
    C_8f12a0_7 m210;
    char _211[0x17];
    C_8f12a0_2* m228;
    C_8f12a0_1* m230;
    C_8f12a0_8 m238;
};
struct C_8f12a0_1 {
    char _0[0x10];
    void* m10;
    void* m18;
};
struct C_8f12a0_2 {
    void sub_08ea1f0();
};
extern char data_1bcc2b8;
extern char data_1bcc608;
void C_8f12a0::f_8f12a0() {
    m0 = &data_1bcc608;
    m238.sub_08f1440();
    C_8f12a0_1* x20_1 = m230;
    m230 = nullptr;
    if (x20_1) {
        void* x0_19 = x20_1->m10;
        if (x0_19) {
            x20_1->m18 = x0_19;
            ::operator delete(x0_19);
        }
        ::operator delete(x20_1);
    }
    C_8f12a0_2* x20_2 = m228;
    m228 = nullptr;
    if (x20_2) {
        x20_2->sub_08ea1f0();
        ::operator delete(x20_2);
    }
    m210.sub_08f14c0();
    m1f8.sub_08f1560();
    m1e0.sub_08f1630();
    void* x0_5 = m198;
    me0 = &data_1bcc2b8;
    if (x0_5) {
        m1a0 = x0_5;
        ::operator delete(x0_5);
    }
    void* x0_6 = m178;
    if (x0_6) {
        m180 = x0_6;
        ::operator delete(x0_6);
    }
    void* x0_7 = m158;
    if (x0_7) {
        m160 = x0_7;
        ::operator delete(x0_7);
    }
    void* x0_8 = m138;
    if (x0_8) {
        m140 = x0_8;
        ::operator delete(x0_8);
    }
    void* x0_9 = m118;
    if (x0_9) {
        m120 = x0_9;
        ::operator delete(x0_9);
    }
    me8.sub_08e6950();
    void* x0_11 = mc0;
    m8 = &data_1bcc2b8;
    if (x0_11) {
        mc8 = x0_11;
        ::operator delete(x0_11);
    }
    void* x0_12 = ma0;
    if (x0_12) {
        ma8 = x0_12;
        ::operator delete(x0_12);
    }
    void* x0_13 = m80;
    if (x0_13) {
        m88 = x0_13;
        ::operator delete(x0_13);
    }
    void* x0_14 = m60;
    if (x0_14) {
        m68 = x0_14;
        ::operator delete(x0_14);
    }
    void* x0_15 = m40;
    if (x0_15) {
        m48 = x0_15;
        ::operator delete(x0_15);
    }
    m10.sub_08e6950();
}
}

namespace at_8f1440 {
struct C_8f1440;
struct C_8f1440_1;
struct C_8f1440_2;
struct C_8f1440_3;
struct C_8f1440 {
    void f_8f1440();
    void* m0;
    char _8[0x8];
    C_8f1440_2* m10;
};
struct C_8f1440_1 {
    C_8f1440_1* m0;
};
struct C_8f1440_2 {
    C_8f1440_3* m0;
};
struct C_8f1440_3 {
    C_8f1440_1* m0;
};
void C_8f1440::f_8f1440() {
    C_8f1440_1* x21_2;
    C_8f1440_2* x0_1 = m10;
    if (x0_1) {
        C_8f1440_3* x21_1 = x0_1->m0;
        ::operator delete(x0_1);
        if (x21_1) {
            C_8f1440_1* x20_1 = x21_1->m0;
            ::operator delete(x21_1);
            if (x20_1) {
                do {
                    x21_2 = x20_1->m0;
                    ::operator delete(x20_1);
                    x20_1 = x21_2;
                } while (x21_2);
            }
        }
    }
    void* x0_3 = m0;
    m0 = nullptr;
    if (x0_3) {
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_8f1560 {
struct C_8f1560;
struct C_8f1560_1;
struct C_8f1560 {
    void f_8f1560();
    C_8f1560_1* m0;
    C_8f1560_1* m8;
};
struct C_8f1560_1 {
    char _0[0x8];
    Owner* m8;
};
void C_8f1560::f_8f1560() {
    C_8f1560_1* x21_1 = m0;
    if (x21_1) {
        C_8f1560_1* x8_1 = m8;
        if (x8_1 != x21_1) {
            Owner* x20_1 = x8_1[-1].m8;
            C_8f1560_1* x22_1 = x8_1 - 1;
            do {
                if (x20_1) {
                    x20_1->__release_shared();
                }
                if (x22_1 == x21_1) {
                    break;
                }
                x20_1 = x22_1[-1].m8;
                x22_1 = x22_1 - 1;
            } while (1);
        }
        C_8f1560_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_8f16e0 {
void sub_0800950();
extern char data_1cb22b8;
unsigned long f_8f16e0(void* x0, void* x1) {
    sub_0800950();
    return (unsigned long)((void*)x1 == (void*)&data_1cb22b8);
}
}

namespace at_8f1740 {
void* f_8f1740(void* x0, void* x1) {
    return x1;
}
}

namespace at_8f19f0 {
struct C_8f19f0_0;
struct C_8f19f0_1;
struct C_8f19f0_2;
struct C_8f19f0_0 {
    void* m0;
};
struct C_8f19f0_1 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
};
struct C_8f19f0_2 {
    void* m0;
    void* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_8f19f0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_8f19f0(C_8f19f0_1* x0, C_8f19f0_2* x1) {
    C_8f19f0_0* x0_3;
    C_8f19f0_1* x19_1;
    void* x1_1;
    unsigned long x2_1;
    x0->m0 = nullptr;
    x0->m18 = 0;
    x0->m8 = nullptr;
    x0->m10 = nullptr;
    x1_1 = x1->m0;
    auto v_10_ = x1->m8;
    x2_1 = (unsigned long)((!x1_1 ? 0 : v_10_));
    if (x2_1 >= 24) {
        x0_3 = lib___cxa_allocate_exception(16);
        auto cw_ = [&]() INLINE {
            lib___cxa_free_exception(x0_3);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e564e);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_3, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x19_1 = x0;
        x0->m18 = x2_1;
        if (x2_1 != 0) {
            (unsigned long)__builtin_memcpy(x19_1, x1_1, x2_1);
            x19_1 = (C_8f19f0_1*)((char*)x19_1 + x19_1->m18);
        }
        *(unsigned char*)x19_1 = 0;
    }
}
}

namespace at_8f1ce0 {
struct C_8f1ce0 {
    void sub_08e4610();
    void f_8f1ce0();
    void* m0;
};
extern char data_1bcc6b0;
void C_8f1ce0::f_8f1ce0() {
    m0 = &data_1bcc6b0;
    sub_08e4610();
}
}

namespace at_8f1cf0 {
struct C_8f1cf0 {
    void sub_08e4610();
    void f_8f1cf0();
    void* m0;
};
extern char data_1bcc6b0;
void C_8f1cf0::f_8f1cf0() {
    m0 = &data_1bcc6b0;
    sub_08e4610();
    ::operator delete(this);
}
}

namespace at_8f1f90 {
struct C_8f1f90;
struct C_8f1f90_1;
struct C_8f1f90_2;
struct C_8f1f90 {
    void sub_08f2c40(void*);
    void f_8f1f90(C_8f1f90_2* x1);
    void* m0;
    Owner* m8;
};
struct C_8f1f90_1 {
    void* m0;
    Owner* m8;
};
struct C_8f1f90_2 {
    char _0[0x68];
    Owner* m68;
    void* m70;
    char _78[0x8];
    void* m80;
    Owner* m88;
    unsigned char m90;
};
void C_8f1f90::f_8f1f90(C_8f1f90_2* x1) {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x22_1;
    Owner* x8_5;
    void* x9_8;
    C_8f1f90_1 fr0;
    x19_1 = x1->m68;
    x1->m90 = 1;
    if (x19_1) {
        x19_1->__add_shared();
        fr0.m0 = x1->m70;
        fr0.m8 = x19_1;
        x19_1->__add_shared();
    } else {
        fr0.m0 = x1->m70;
        fr0.m8 = nullptr;
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x21_2e = fr0.m8;
        if (x21_2e) {
            x21_2e->__release_shared();
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_08f2c40(&fr0);
    c4.on = false;
    }
    x22_1 = fr0.m8;
    if (x22_1) {
        x22_1->__release_shared();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x9_8 = m0;
    x8_5 = m8;
    if (x8_5) {
        x8_5->__add_shared();
    }
    x19_2 = x1->m88;
    x1->m80 = x9_8;
    x1->m88 = x8_5;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8f21d0 {
struct C_8f21d0;
struct C_8f21d0_4;
struct C_8f21d0_5;
struct C_8f21d0_1;
struct C_8f21d0_2;
struct C_8f21d0_3;
struct C_8f21d0 {
    void f_8f21d0(C_8f21d0_3* x1, void* x2, void* x3);
    char _0[0x20];
    void* m20;
};
struct C_8f21d0_4 {
};
struct C_8f21d0_5 {
};
struct C_8f21d0_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_8f21d0_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_8f21d0_5 m60;
    char _61[0x97];
};
struct C_8f21d0_2 {
    void sub_08f27e0(void*, void*, void*, void*);
    void* m0;
};
struct C_8f21d0_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_8f21d0::f_8f21d0(C_8f21d0_3* x1, void* x2, void* x3) {
    void* at1;
    C_8f21d0_1 fr8;
    C_8f21d0_2 fr0;
    fr8.sub_0023f80(this, 32);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_08f27e0(x1->m0, x1->m8, x2, x3);
    c2.on = false;
    }
    m20 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_8f27a0 {
struct C_8f27a0 {
    void f_8f27a0();
    void* m0;
    unsigned long m8;
    unsigned long m10;
};
void C_8f27a0::f_8f27a0() {
    unsigned long x9_1 = m8;
    unsigned long x8_1 = m10;
    unsigned long diff = x8_1 - x9_1;
    if (diff != 0) {
        m10 = (unsigned long)((unsigned long)((char*)x8_1 + (0xfffffffffffffffful ^ (diff - 40) / 40) * 40));
    }
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_8f4320 {
struct C_8f4320;
struct C_8f4320_1;
struct C_8f4320 {
    void f_8f4320();
    char _0[0x8];
    C_8f4320_1* m8;
};
struct C_8f4320_1 {
    char _0[0x2e0];
    unsigned m2e0;
    unsigned m2e4;
};
void C_8f4320::f_8f4320() {
    C_8f4320_1* x8_1 = m8;
    x8_1->m2e0 = x8_1->m2e4;
}
}

namespace at_8f47d0 {
struct C_8f47d0_0;
struct C_8f47d0_1;
struct C_8f47d0_2;
struct C_8f47d0_5;
struct C_8f47d0_3;
struct C_8f47d0_4;
struct C_8f47d0_0 {
    void* m0;
};
struct C_8f47d0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};
struct C_8f47d0_2 {
    unsigned m0;
    char _4[0xc];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    V4 m30;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    char _4c[0x68];
    unsigned mb4;
    unsigned char mb8;
    unsigned char mb9;
    char _ba[0x2];
    unsigned mbc;
    unsigned mc0;
    unsigned mc4;
    unsigned mc8;
    unsigned mcc;
    unsigned md0;
    unsigned md4;
    unsigned md8;
    unsigned mdc;
    unsigned me0;
    unsigned me4;
    unsigned me8;
    unsigned mec;
    char _f0[0x20];
    unsigned long m110;
};
struct C_8f47d0_5 {
};
struct C_8f47d0_3 {
    unsigned m0;
    char _4[0x18];
    float m1c;
    float m20;
    float m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    char _34[0x68];
    unsigned m9c;
    unsigned char ma0;
    unsigned char ma1;
    unsigned char ma2;
    unsigned char ma3;
    unsigned char ma4;
    unsigned char ma5;
    unsigned char ma6;
    unsigned char ma7;
    unsigned char ma8;
    unsigned char ma9;
    unsigned char maa;
    unsigned char mab;
    unsigned char mac;
    unsigned char mad;
    unsigned char mae;
    unsigned char maf;
    C_8f47d0_5 mb0;
};
struct C_8f47d0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_8f47d0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_8f47d0(C_8f47d0_2* x0, C_8f47d0_3* x1, C_8f47d0_4* x2) {
    unsigned long x0_2;
    C_8f47d0_0* x0_5;
    void* x10_1;
    void* x10_2;
    void* x10_3;
    void* x10_4;
    void* x11_1;
    void* x11_2;
    void* x12_2;
    C_8f47d0_1* x21_2;
    unsigned long x2_1;
    unsigned x8_10;
    void* x8_3;
    void* x8_5;
    void* x8_6;
    void* x8_7;
    void* x9_1;
    void* x9_2;
    void* x9_3;
    x0->m0 = x1->m0;
    x9_1 = x2->m8;
    x0->m28 = x2->m18;
    x8_3 = x2->m0;
    x10_1 = x2->m10;
    x0->m20 = x10_1;
    x0->m18 = x9_1;
    x0->m10 = x8_3;
    x9_2 = *(void**)((char*)x1 + 52);
    *(void**)((char*)x0 + 84) = *(void**)((char*)x1 + 60);
    x8_5 = *(void**)((char*)x1 + 68);
    x10_2 = *(void**)((char*)x1 + 76);
    x11_1 = *(void**)((char*)x1 + 84);
    *(void**)((char*)x0 + 116) = *(void**)((char*)x1 + 92);
    *(void**)((char*)x0 + 108) = x11_1;
    *(void**)((char*)x0 + 100) = x10_2;
    *(void**)((char*)x0 + 92) = x8_5;
    x8_6 = *(void**)((char*)x1 + 100);
    x10_3 = *(void**)((char*)x1 + 108);
    x11_2 = *(void**)((char*)x1 + 116);
    x12_2 = *(void**)((char*)x1 + 124);
    *(void**)((char*)x0 + 76) = x9_2;
    *(void**)((char*)x0 + 148) = x12_2;
    *(void**)((char*)x0 + 140) = x11_2;
    *(void**)((char*)x0 + 132) = x10_3;
    *(void**)((char*)x0 + 124) = x8_6;
    x8_7 = *(void**)((char*)x1 + 132);
    x9_3 = *(void**)((char*)x1 + 140);
    x10_4 = *(void**)((char*)x1 + 148);
    x0->mb4 = x1->m9c;
    *(void**)((char*)x0 + 172) = x10_4;
    *(void**)((char*)x0 + 164) = x9_3;
    *(void**)((char*)x0 + 156) = x8_7;
    x0->mb8 = x1->ma0;
    x0->mb9 = x1->ma1;
    x8_10 = x1->ma2;
    x21_2 = &(*(C_8f47d0_1*)((char*)x0 + 240));
    x21_2->m0 = nullptr;
    x21_2->m8 = nullptr;
    x21_2->m20 = nullptr;
    *(unsigned char*)((char*)x21_2 - 54) = x8_10;
    x21_2->m18 = nullptr;
    x21_2->m10 = nullptr;
    x0_2 = __builtin_strlen((char*)&x1->mb0);
    if (x0_2 >= 32) {
        x0_5 = lib___cxa_allocate_exception(16);
        auto cw_ = [&]() INLINE {
            lib___cxa_free_exception(x0_5);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        cw.on = false;
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x2_1 = x0_2;
        x0->m110 = x0_2;
        if (x0_2 != 0) {
            x0_2 = (unsigned long)__builtin_memcpy(x21_2, &x1->mb0, x2_1);
            x21_2 = (C_8f47d0_1*)((unsigned long)((char*)x0 + x0->m110) + 240);
        }
        *(unsigned char*)x21_2 = 0;
        x0->m30 = vPut(vPut(vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x1->m1c), 1, x1->m20), 2, x1->m24);
        x0->m40 = x1->m28;
        x0->m44 = x1->m2c;
        x0->m48 = x1->m30;
        x0->mbc = x1->ma3;
        x0->mc0 = x1->ma4;
        x0->mc4 = x1->ma5;
        x0->mc8 = x1->ma6;
        x0->mcc = x1->ma7;
        x0->md0 = x1->ma8;
        x0->md4 = x1->ma9;
        x0->md8 = x1->maa;
        x0->mdc = x1->mab;
        x0->me0 = x1->mac;
        x0->me4 = x1->mad;
        x0->me8 = x1->mae;
        x0->mec = x1->maf;
    }
}
}

namespace at_8f49f0 {
struct C_8f49f0_2;
struct C_8f49f0_0;
struct C_8f49f0_1;
struct C_8f49f0_2 {
    void sub_08deba0(void*, void*, void*, unsigned);
};
struct C_8f49f0_0 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_8f49f0_2 m20;
    char _21[0x5f];
    unsigned m80;
    char _84[0x5e];
    unsigned char me2;
    unsigned char me3;
};
struct C_8f49f0_1 {
    void* m0;
    C_8f49f0_0* m8;
};
extern char data_1bcc588;
void f_8f49f0(C_8f49f0_1* __restrict x0, void* x1, void* x2, unsigned p3, unsigned p4, unsigned p5, void* x6, unsigned p7) {
    C_8f49f0_0* x0_2 = (C_8f49f0_0*)::operator new(240);
    x0_2->m0 = &data_1bcc588;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m20.sub_08deba0(x1, x2, x6, p7);
    x0_2->m80 = p3;
    x0_2->me2 = p4;
    x0_2->me3 = p5;
    x0->m0 = &x0_2->m20;
    x0->m8 = x0_2;
}
}

namespace at_8f4a90 {
struct C_8f4a90;
struct C_8f4a90_1;
struct C_8f4a90 {
    void sub_08f47d0(void*, void*);
    void f_8f4a90(void* x1, void* x2, unsigned p3, C_8f4a90_1* x4);
    unsigned m0;
    char _4[0xb8];
    unsigned mbc;
    unsigned mc0;
    unsigned mc4;
    unsigned mc8;
    unsigned mcc;
    unsigned md0;
    unsigned md4;
    unsigned md8;
    unsigned mdc;
    unsigned me0;
    unsigned me4;
    unsigned me8;
    unsigned mec;
};
struct C_8f4a90_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
};
void C_8f4a90::f_8f4a90(void* x1, void* x2, unsigned p3, C_8f4a90_1* x4) {
    sub_08f47d0(x1, x2);
    m0 = p3;
    mbc = x4->m0;
    mc0 = x4->m4;
    mc4 = x4->m8;
    mc8 = x4->mc;
    mcc = x4->m10;
    md0 = x4->m14;
    md4 = x4->m18;
    md8 = x4->m1c;
    mdc = x4->m20;
    me0 = x4->m24;
    me4 = x4->m28;
    me8 = x4->m2c;
    mec = x4->m30;
}
}

namespace at_8f4f10 {
struct C_8f4f10 {
    void* sub_08f0ae0(unsigned long);
    void* f_8f4f10(unsigned long x1);
    char _0[0x210];
    unsigned long m210;
    unsigned long m218;
    char _220[0xbc];
    unsigned m2dc;
};
void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
void* C_8f4f10::f_8f4f10(unsigned long x1) {
    if (x1 >> 31 == 0) {
        return sub_08f0ae0(x1);
    }
    unsigned long x8_2 = m2dc;
    unsigned long x8_4 = x1 + x8_2 + 0xffffffff80000000ul;
    unsigned long x10_1 = m218;
    unsigned long x9_2 = m210;
    if ((long)(x10_1 - x9_2) >> 3 > x8_4) {
        return *(void**)((char*)x9_2 + (x8_4 << 3));
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m210);
}
}

namespace at_8f5770 {
struct C_8f5770_1;
struct C_8f5770;
struct C_8f5770_1 {
};
struct C_8f5770 {
    void f_8f5770(unsigned p1, unsigned p2);
    char _0[0x2e0];
    unsigned char m2e0;
    unsigned char m2e1;
    char _2e2[0x2];
    C_8f5770_1 m2e4;
};
unsigned sub_08f4680(unsigned, unsigned, void*);
void C_8f5770::f_8f5770(unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    unsigned x20_1 = (unsigned)x1;
    unsigned x0_2 = sub_08f4680((unsigned)x1, p2, &m2e0);
    if (m2e0 == (unsigned char)x20_1) {
        if (x0_2 != 2 || m2e1 == (unsigned char)p2) {
            return;
        }
        ((bool (*)(unsigned, unsigned, unsigned long))sub_08f4680)(x20_1, p2, (unsigned long)&m2e4);
        return;
    }
    if (x0_2 != 2) {
        return;
    }
    ((bool (*)(unsigned, unsigned, unsigned long))sub_08f4680)(x20_1, p2, (unsigned long)&m2e4);
}
}

namespace at_8f57f0 {
struct C_8f57f0;
struct C_8f57f0_1;
struct C_8f57f0_2;
struct C_8f57f0_3;
struct C_8f57f0 {
    void f_8f57f0(C_8f57f0_1* x1, C_8f57f0_2* x2, C_8f57f0_3* x3);
    unsigned m0;
};
struct C_8f57f0_1 {
    unsigned m0;
};
struct C_8f57f0_2 {
    unsigned m0;
};
struct C_8f57f0_3 {
    float m0;
    char _4[0x4];
    float m8;
};
void C_8f57f0::f_8f57f0(C_8f57f0_1* x1, C_8f57f0_2* x2, C_8f57f0_3* x3) {
    unsigned x8_1;
    float s0_1 = x3->m0;
    if (s0_1 < 0.0f) {
        x8_1 = 0xfffffffe;
    } else {
        if (!(s0_1 >= 1515.0f)) {
            x8_1 = (unsigned)(int)(s0_1 / 15.0f);
        } else {
            x8_1 = 0xfffffffd;
        }
    }
    x1->m0 = x8_1;
    float s0_2 = x3->m8;
    if (s0_2 < 108.0f) {
        m0 = 0xfffffffe;
        return;
    }
    if (s0_2 >= 744.0f) {
        m0 = 0xfffffffd;
        return;
    }
    unsigned x8_7 = (unsigned)(int)((s0_2 + -108.0f) / 12.0f);
    m0 = x8_7;
    unsigned x9_1 = x1->m0;
    if (!((x9_1 | x8_7) >> 31 & 1)) {
        x2->m0 = x8_7 * 101 + x9_1;
    }
}
}

namespace at_8f58c0 {
struct C_8f58c0;
struct C_8f58c0_1;
struct C_8f58c0_2;
struct C_8f58c0 {
    unsigned f_8f58c0(C_8f58c0_2* x1);
    char _0[0x210];
    unsigned long m210;
    unsigned long m218;
};
struct C_8f58c0_1 {
    unsigned m0;
};
struct C_8f58c0_2 {
    char _0[0x38];
    float m38;
    char _3c[0x28];
    unsigned m64;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned C_8f58c0::f_8f58c0(C_8f58c0_2* x1) {
    if (x1) {
        if (x1->m38 < 108.0f) {
            return 2;
        }
        unsigned long x8_2 = x1->m64;
        auto v_7_ = m218;
        unsigned long x9_1 = m210;
        if ((long)(v_7_ - x9_1) >> 3 > x8_2) {
            return (*(C_8f58c0_1**)((char*)x9_1 + (x8_2 << 3)))->m0 & 3;
        }
        lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m210);
        __builtin_unreachable();
    }
    return 2;
}
}

namespace at_8f5ae0 {
struct C_8f5ae0_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_8f5ae0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_8f5ae0(unsigned long x0, unsigned long x1) {
    C_8f5ae0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1 * 88));
}
}

namespace at_8f5b60 {
struct C_8f5b60_0;
struct C_8f5b60_1;
struct C_8f5b60_2;
struct C_8f5b60_0 {
    void* m0;
};
struct C_8f5b60_1 {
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
    unsigned long m50;
};
struct C_8f5b60_2 {
    char _0[0x50];
    unsigned long m50;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_8f5b60_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_8f5b60(C_8f5b60_1* x0, C_8f5b60_2* x1) noexcept {
    C_8f5b60_0* x0_3;
    C_8f5b60_1* x19_1;
    unsigned long x2_1;
    x0->m0 = nullptr;
    x0->m50 = 0;
    x0->m8 = nullptr;
    x0->m18 = nullptr;
    x0->m40 = nullptr;
    x0->m28 = nullptr;
    x0->m30 = nullptr;
    x0->m38 = nullptr;
    x0->m20 = nullptr;
    x0->m48 = nullptr;
    x0->m10 = nullptr;
    x2_1 = x1->m50;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 80) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e564e);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_3, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x19_1 = x0;
    x0->m50 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x19_1, x1, x2_1);
        x19_1 = (C_8f5b60_1*)((char*)x19_1 + x19_1->m50);
    }
    *(unsigned char*)x19_1 = 0;
}
}

namespace at_8f5d70 {
struct C_8f5d70_0 {
    C_8f5d70_0* m0;
    char _8[0x18];
    Owner* m20;
};
void f_8f5d70(C_8f5d70_0* x0) {
    if (x0) {
        C_8f5d70_0* x19_1 = x0;
        do {
            C_8f5d70_0* x20_1 = x19_1;
            x19_1 = x19_1->m0;
            Owner* x21_1 = x20_1->m20;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
        } while (x19_1);
    }
}
}

namespace at_8f5df0 {
struct C_8f5df0_0;
struct C_8f5df0_1;
struct C_8f5df0_0 {
    void sub_08f5d30();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
};
struct C_8f5df0_1 {
    C_8f5df0_0* m0;
};
void sub_08f5e60();
extern C_8f5df0_1 data_1cb2d00;
void f_8f5df0() {
    C_8f5df0_0* x19_1;
    if (!data_1cb2d00.m0) {
        x19_1 = nullptr;
    } else {
        sub_08f5e60();
        x19_1 = data_1cb2d00.m0;
    }
    C_8f5df0_0* x0_2 = (C_8f5df0_0*)::operator new(40);
    x0_2->m0 = nullptr;
    x0_2->m18 = nullptr;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m20 = 1065353216;
    data_1cb2d00.m0 = x0_2;
    if (!x19_1) {
        return;
    }
    x19_1->sub_08f5d30();
    ::operator delete(x19_1);
}
}

namespace at_8f5e60 {
struct C_8f5e60_0;
struct C_8f5e60_1;
struct C_8f5e60_0 {
    void sub_08f5d30();
};
struct C_8f5e60_1 {
    C_8f5e60_0* m0;
};
extern C_8f5e60_1 data_1cb2d00;
void f_8f5e60() {
    C_8f5e60_0* x19_1 = data_1cb2d00.m0;
    data_1cb2d00.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_08f5d30();
    ::operator delete(x19_1);
}
}

namespace at_8f8200 {
struct C_8f8200;
struct C_8f8200_1;
struct C_8f8200_2;
struct C_8f8200_3;
struct C_8f8200_4;
struct C_8f8200 {
    void f_8f8200(unsigned long x1);
    void* m0;
    Owner* m8;
};
struct C_8f8200_1 {
    unsigned long m0;
    unsigned long m8;
};
struct C_8f8200_2 {
    C_8f8200_3* m0;
};
struct C_8f8200_3 {
    C_8f8200_3* m0;
    unsigned long m8;
    void* m10;
    void* m18;
    Owner* m20;
};
struct C_8f8200_4 {
    C_8f8200_1* m0;
};
extern __attribute__((aligned(8))) C_8f8200_4 data_1cb2d00;
void C_8f8200::f_8f8200(unsigned long x1) {
    unsigned long x10_1;
    unsigned long x10_2;
    unsigned long x11_1;
    unsigned long x11_2;
    unsigned long x8_3;
    Owner* x8_5;
    C_8f8200_1* x9_1;
    C_8f8200_2* x9_3;
    C_8f8200_3* x9_4;
    x9_1 = data_1cb2d00.m0;
    x10_1 = x9_1->m8;
    if (x10_1 != 0) {
        x11_1 = x10_1 - 1;
        if ((x11_1 & x10_1) != 0) {
            x8_3 = x1;
            if (x10_1 <= x1) {
                x8_3 = x1 - x1 / x10_1 * x10_1;
            }
        } else {
            x8_3 = x11_1 & x1;
        }
        x9_3 = *(C_8f8200_2**)((char*)x9_1->m0 + (x8_3 << 3));
        if (x9_3) {
            x9_4 = x9_3->m0;
            if (x9_4) {
                if ((x11_1 & x10_1) != 0) {
                    do {
                        x11_2 = x9_4->m8;
                        if (x11_2 == x1) {
                            if ((unsigned long)x9_4->m10 != x1) {
L8f827c:;
                                x9_4 = x9_4->m0;
                                if (!x9_4) {
                                    m0 = nullptr;
                                    m8 = nullptr;
                                    return;
                                }
                                continue;
                            }
                            break;
                        }
                        if (x11_2 >= x10_1) {
                            x11_2 = x11_2 - x11_2 / x10_1 * x10_1;
                        }
                        if (x11_2 == x8_3) {
                            goto L8f827c;
                        }
                        m0 = nullptr;
                        m8 = nullptr;
                        return;
                    } while (1);
L8f82c0:;
                    m0 = x9_4->m18;
                    x8_5 = x9_4->m20;
                    m8 = x8_5;
                    if (x8_5) {
                        x8_5->__add_shared();
                    }
                    return;
                }
                do {
                    x10_2 = x9_4->m8;
                    if (x10_2 == x1 || (x10_2 & x11_1) == x8_3) {
                        if (x10_2 != x1 || (unsigned long)x9_4->m10 != x1) {
                            x9_4 = x9_4->m0;
                            if (!x9_4) {
                                m0 = nullptr;
                                m8 = nullptr;
                                return;
                            }
                            continue;
                        }
                        break;
                    }
                    m0 = nullptr;
                    m8 = nullptr;
                    return;
                } while (1);
                goto L8f82c0;
            }
            m0 = nullptr;
            m8 = nullptr;
            return;
        }
        m0 = nullptr;
        m8 = nullptr;
        return;
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_8f8b80 {
struct C_8f8b80;
struct C_8f8b80_1;
struct C_8f8b80_2;
struct C_8f8b80_3;
struct C_8f8b80_4;
struct C_8f8b80 {
    void sub_08fd170();
    void f_8f8b80();
    char _0[0x118];
    C_8f8b80_2* m118;
    void* m120;
    char _128[0x268];
    C_8f8b80_3* m390;
    C_8f8b80_4* m398;
};
struct C_8f8b80_1 {
    void sub_0025db0(void*, unsigned);
    C_8f8b80_3* m0;
    C_8f8b80_4* m8;
};
struct C_8f8b80_2 {
    void* m0;
};
struct C_8f8b80_3 {
    void sub_08ebec0();
};
struct C_8f8b80_4 {
    void sub_05071b0();
};
void sub_05071b0(void*);
void C_8f8b80::f_8f8b80() {
    C_8f8b80_1 fr0;
    sub_08fd170();
    C_8f8b80_2* x8_1 = m118;
    if ((void*)m120 != (void*)x8_1) {
        void* x1_1 = x8_1->m0;
        fr0.sub_0025db0(x1_1, 60);
        C_8f8b80_3* x8_2 = fr0.m0;
        C_8f8b80_4* x9_2 = fr0.m8;
        C_8f8b80_4* x0_2 = m398;
        m390 = x8_2;
        m398 = x9_2;
        x0_2->sub_05071b0();
        sub_05071b0(nullptr);
        m390->sub_08ebec0();
    }
}
}

namespace at_8f9290 {
struct C_8f9290;
struct C_8f9290_1;
struct C_8f9290 {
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
    void sub_08f92d0();
    void f_8f9290();
    char _8[0x388];
    C_8f9290_1* m390;
};
struct C_8f9290_1 {
    void sub_08ebec0();
};
void C_8f9290::f_8f9290() {
    v37();
    C_8f9290_1* x0_1 = m390;
    if (x0_1) {
        x0_1->sub_08ebec0();
    }
    sub_08f92d0();
}
}

namespace at_8f95f0 {
struct C_8f95f0;
struct C_8f95f0_1;
struct C_8f95f0_2;
struct C_8f95f0_3;
struct C_8f95f0 {
    void sub_001da50() noexcept;
    void f_8f95f0() noexcept;
    void* m0;
    char _8[0x2a8];
    Owner* m2b0;
    char _2b8[0x8];
    Owner* m2c0;
    char _2c8[0x8];
    Owner* m2d0;
    C_8f95f0_3* m2d8;
    C_8f95f0_3* m2e0;
    char _2e8[0x8];
    C_8f95f0_2* m2f0;
    C_8f95f0_2* m2f8;
    char _300[0x10];
    Owner* m310;
    C_8f95f0_1* m318;
};
struct C_8f95f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_8f95f0_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_8f95f0_3 {
    char _0[0x8];
    Owner* m8;
};
extern char data_1bda510;
void C_8f95f0::f_8f95f0() noexcept {
    m0 = &data_1bda510;
    C_8f95f0_1* x0_1 = m318;
    if (x0_1 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_1->v3();
    }
    Owner* x20_1 = m310;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_8f95f0_2* x21_1 = m2f0;
    if (x21_1) {
        C_8f95f0_2* x22_1 = m2f8;
        while (x22_1 != x21_1) {
            Owner* x20_5 = x22_1[-1].m8;
            x22_1 = x22_1 - 1;
            if (x20_5) {
                x20_5->__release_shared();
            }
        }
        C_8f95f0_2* x0_5 = m2f0;
        m2f8 = x21_1;
        ::operator delete(x0_5);
    }
    C_8f95f0_3* x21_2 = m2d8;
    if (x21_2) {
        C_8f95f0_3* x22_2 = m2e0;
        while (x22_2 != x21_2) {
            Owner* x20_6 = x22_2[-1].m8;
            x22_2 = x22_2 - 1;
            if (x20_6) {
                x20_6->__release_shared();
            }
        }
        C_8f95f0_3* x0_6 = m2d8;
        m2e0 = x21_2;
        ::operator delete(x0_6);
    }
    Owner* x20_2 = m2d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2c0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m2b0;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_001da50();
}
}

namespace at_8fa6b0 {
struct C_8fa6b0 {
    void sub_001de40();
    void f_8fa6b0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    char _2c8[0x28];
    void* m2f0;
    Owner* m2f8;
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
    void* m320;
    Owner* m328;
    void* m330;
    Owner* m338;
};
void C_8fa6b0::f_8fa6b0() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m308;
    m300 = nullptr;
    m308 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m318;
    m310 = nullptr;
    m318 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m328;
    m320 = nullptr;
    m328 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m338;
    m330 = nullptr;
    m338 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    sub_001de40();
}
}

namespace at_8fd750 {
struct C_8fd750;
struct C_8fd750_1;
struct C_8fd750_2;
struct C_8fd750_3;
struct C_8fd750 {
    void sub_001de40();
    void f_8fd750();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    C_8fd750_1* m2d8;
    C_8fd750_1* m2e0;
    char _2e8[0x8];
    C_8fd750_3* m2f0;
    C_8fd750_3* m2f8;
    char _300[0x8];
    void* m308;
    Owner* m310;
};
struct C_8fd750_1 {
    char _0[0x8];
    C_8fd750_2* m8;
};
struct C_8fd750_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_8fd750_3 {
    char _0[0x8];
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_8fd750::f_8fd750() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    C_8fd750_1* x8_2 = m2d8;
    C_8fd750_1* x21_1 = m2e0;
    while (x21_1 != x8_2) {
        C_8fd750_2* x20_6 = x21_1[-1].m8;
        x21_1 = x21_1 - 1;
        if (!x20_6 || __atomic_fetch_sub((unsigned long*)((char*)x20_6 + 8), 1, __ATOMIC_ACQ_REL)) {
            continue;
        }
        x20_6->v2();
        ((Owner*)x20_6)->__release_weak();
        x8_2 = x8_2;
    }
    C_8fd750_3* x21_2 = m2f0;
    C_8fd750_3* x22_1 = m2f8;
    m2e0 = x8_2;
    while (x22_1 != x21_2) {
        Owner* x20_4 = x22_1[-1].m8;
        x22_1 = x22_1 - 1;
        if (x20_4) {
            x20_4->__release_shared();
        }
    }
    Owner* x20_5 = m310;
    m2f8 = x21_2;
    m308 = nullptr;
    m310 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_001de40();
}
}

}
// family 0x08f0400 _ZN3per9at_8f04008C_8f04008f_8f0400Ev
// family 0x08f07c0 _ZN3per9at_8f07c08C_8f07c08f_8f07c0Ev
// family 0x08f0850 _ZN3per9at_8f08508f_8f0850EPvS1_
// family 0x08f08c0 _ZN3per9at_8f08c08C_8f08c08f_8f08c0Ev
// family 0x08f0970 _ZN3per9at_8f09708C_8f09708f_8f0970Ev
// family 0x08f0ae0 _ZN3per9at_8f0ae08C_8f0ae08f_8f0ae0EPv
// family 0x08f0da0 _ZN3per9at_8f0da08C_8f0da08f_8f0da0Ev
// family 0x08f0dc0 _ZN3per9at_8f0dc08C_8f0dc08f_8f0dc0Ev
// family 0x08f0e20 _ZN3per9at_8f0e208C_8f0e208f_8f0e20Ev
// family 0x08f0e40 _ZN3per9at_8f0e408C_8f0e408f_8f0e40Em
// family 0x08f11b0 _ZN3per9at_8f11b08C_8f11b08f_8f11b0EPNS0_10C_8f11b0_2E
// family 0x08f1230 _ZN3per9at_8f12308C_8f12308f_8f1230Ev
// family 0x08f12a0 _ZN3per9at_8f12a08C_8f12a08f_8f12a0Ev
// family 0x08f1440 _ZN3per9at_8f14408C_8f14408f_8f1440Ev
// family 0x08f1560 _ZN3per9at_8f15608C_8f15608f_8f1560Ev
// family 0x08f16e0 _ZN3per9at_8f16e08f_8f16e0EPvS1_
// family 0x08f1740 _ZN3per9at_8f17408f_8f1740EPvS1_
// family 0x08f19f0 _ZN3per9at_8f19f08f_8f19f0EPNS0_10C_8f19f0_1EPNS0_10C_8f19f0_2E
// family 0x08f1ce0 _ZN3per9at_8f1ce08C_8f1ce08f_8f1ce0Ev
// family 0x08f1cf0 _ZN3per9at_8f1cf08C_8f1cf08f_8f1cf0Ev
// family 0x08f1f90 _ZN3per9at_8f1f908C_8f1f908f_8f1f90EPNS0_10C_8f1f90_2E
// family 0x08f21d0 _ZN3per9at_8f21d08C_8f21d08f_8f21d0EPNS0_10C_8f21d0_3EPvS4_
// family 0x08f27a0 _ZN3per9at_8f27a08C_8f27a08f_8f27a0Ev
// family 0x08f4320 _ZN3per9at_8f43208C_8f43208f_8f4320Ev
// family 0x08f47d0 _ZN3per9at_8f47d08f_8f47d0EPNS0_10C_8f47d0_2EPNS0_10C_8f47d0_3EPNS0_10C_8f47d0_4E
// family 0x08f49f0 _ZN3per9at_8f49f08f_8f49f0EPNS0_10C_8f49f0_1EPvS3_jjjS3_j
// family 0x08f4a90 _ZN3per9at_8f4a908C_8f4a908f_8f4a90EPvS2_jPNS0_10C_8f4a90_1E
// family 0x08f4f10 _ZN3per9at_8f4f108C_8f4f108f_8f4f10Em
// family 0x08f5770 _ZN3per9at_8f57708C_8f57708f_8f5770Ejj
// family 0x08f57f0 _ZN3per9at_8f57f08C_8f57f08f_8f57f0EPNS0_10C_8f57f0_1EPNS0_10C_8f57f0_2EPNS0_10C_8f57f0_3E
// family 0x08f58c0 _ZN3per9at_8f58c08C_8f58c08f_8f58c0EPNS0_10C_8f58c0_2E
// family 0x08f5ae0 _ZN3per9at_8f5ae08f_8f5ae0Emm
// family 0x08f5b60 _ZN3per9at_8f5b608f_8f5b60EPNS0_10C_8f5b60_1EPNS0_10C_8f5b60_2E
// family 0x08f5d70 _ZN3per9at_8f5d708f_8f5d70EPNS0_10C_8f5d70_0E
// family 0x08f5df0 _ZN3per9at_8f5df08f_8f5df0Ev
// family 0x08f5e60 _ZN3per9at_8f5e608f_8f5e60Ev
// family 0x08f8200 _ZN3per9at_8f82008C_8f82008f_8f8200Em
// family 0x08f8b80 _ZN3per9at_8f8b808C_8f8b808f_8f8b80Ev
// family 0x08f9290 _ZN3per9at_8f92908C_8f92908f_8f9290Ev
// family 0x08f95f0 _ZN3per9at_8f95f08C_8f95f08f_8f95f0Ev
// family 0x08fa6b0 _ZN3per9at_8fa6b08C_8fa6b08f_8fa6b0Ev
// family 0x08fd750 _ZN3per9at_8fd7508C_8fd7508f_8fd750Ev
