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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_e10960 {
struct C_e10960;
struct C_e10960_1;
struct C_e10960_2;
struct C_e10960_3;
struct C_e10960_4;
struct C_e10960_5;
struct C_e10960 {
    void sub_001de40() noexcept;
    void f_e10960() noexcept;
    char _0[0x2a8];
    unsigned m2a8;
    char _2ac[0x4];
    C_e10960_2* m2b0;
    C_e10960_2* m2b8;
};
struct C_e10960_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_e10960_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_e10960_3 {
    char _0[0x6b0];
    C_e10960_1* m6b0;
};
struct C_e10960_4 {
    void sub_0011b70(void*);
    C_e10960_3* m0;
    Owner* m8;
};
struct C_e10960_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_e10960::f_e10960() noexcept {
    Owner* x0_1;
    C_e10960_1* x0_3;
    C_e10960_2* x20_1;
    Owner* x20_3;
    C_e10960_2* x8_1;
    unsigned x8_2;
    C_e10960_3* x8_4;
    C_e10960_4 fr0;
    x20_1 = m2b0;
    x8_1 = m2b8;
    while (x8_1 != x20_1) {
        x8_1 = x8_1 - 1;
        x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->__release_weak();
        }
    }
    x8_2 = m2a8;
    m2b8 = x20_1;
    if (x8_2 != 0) {
        fr0.sub_0011b70(((C_e10960_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
        x8_4 = fr0.m0;
        if (x8_4) {
            x0_3 = x8_4->m6b0;
            {
            auto c9_ = [&]() INLINE {
                Owner* x20_4e = fr0.m8;
                if (x20_4e) {
                    x20_4e->__release_shared();
                }
            };
            Guard<decltype(c9_)> c9{c9_, true};
            x0_3->v5(m2a8);
            c9.on = false;
            }
        }
        x20_3 = fr0.m8;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    m2a8 = 0;
    sub_001de40();
}
}

namespace at_e113e0 {
struct C_e113e0;
struct C_e113e0_1;
struct C_e113e0_2;
struct C_e113e0_3;
struct C_e113e0_4;
struct C_e113e0_5;
struct C_e113e0 {
    void f_e113e0(unsigned long x1);
    C_e113e0_4* m0;
};
struct C_e113e0_1 {
    void sub_070f5b0(unsigned);
    C_e113e0_2* m0;
    C_e113e0_3* m8;
};
struct C_e113e0_2 {
    char _0[0x250];
    C_e113e0_5* m250;
};
struct C_e113e0_3 {
    void sub_070f6c0();
};
struct C_e113e0_4 {
    unsigned long m0;
};
struct C_e113e0_5 {
    unsigned sub_0023490(void*);
};
void sub_0023490();
void C_e113e0::f_e113e0(unsigned long x1) {
    C_e113e0_1 fr0;
    fr0.sub_070f5b0((unsigned)x1);
    C_e113e0_2* x8_1 = fr0.m0;
    C_e113e0_3* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_e113e0_2* x20_2 = fr0.m0;
        if (x20_2->m250->sub_0023490(nullptr) >> 0 & 1 || ((unsigned (*)(unsigned long, unsigned))sub_0023490)((unsigned long)x20_2->m250, 1) >> 0 & 1) {
            C_e113e0_4* x8_4 = m0;
            x8_4->m0 = x8_4->m0 + 1;
        }
    }
    fr0.m8->sub_070f6c0();
}
}

namespace at_e118e0 {
struct C_e118e0;
struct C_e118e0_1;
struct C_e118e0_2;
struct C_e118e0 {
    C_e118e0_1 f_e118e0();
    char _0[0x8];
    C_e118e0_2* m8;
};
struct C_e118e0_1 {
    C_e118e0_1() {}
    C_e118e0_1(const C_e118e0_1&);
    void* m0;
};
struct C_e118e0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_e118e0_1 C_e118e0::f_e118e0() {
    C_e118e0_1 result;
    C_e118e0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v38();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_e11b90 {
struct C_e11b90;
struct C_e11b90_5;
struct C_e11b90_1;
struct C_e11b90_2;
struct C_e11b90_6;
struct C_e11b90_3;
struct C_e11b90_4;
struct C_e11b90 {
    void f_e11b90(void* x1);
    char _0[0x8];
    C_e11b90_1* m8;
};
struct C_e11b90_5 {
    void sub_0e11d40(void*);
};
struct C_e11b90_1 {
    char _0[0x2b0];
    C_e11b90_5 m2b0;
    char _2b1[0x7];
    C_e11b90_3* m2b8;
    unsigned long m2c0;
};
struct C_e11b90_2 {
    void sub_0e114d0() noexcept;
};
struct C_e11b90_6 {
};
struct C_e11b90_3 {
    void* m0;
    C_e11b90_2* m8;
    C_e11b90_6 m10;
};
struct C_e11b90_4 {
    void sub_0e11c30(void*);
    void* m0;
    C_e11b90_2* m8;
};
void C_e11b90::f_e11b90(void* x1) {
    C_e11b90_1* x19_1;
    void* x8_1;
    C_e11b90_2* x8_2;
    C_e11b90_3* x9_1;
    C_e11b90_4 fr0;
    x19_1 = m8;
    fr0.sub_0e11c30(x1);
    x8_1 = fr0.m0;
    if (x8_1) {
        x9_1 = x19_1->m2b8;
        if (x9_1 < *(__typeof__(x9_1)*)&x19_1->m2c0) {
            x9_1->m0 = x8_1;
            x8_2 = fr0.m8;
            x9_1->m8 = x8_2;
            if (x8_2) {
                ((Owner*)x8_2)->__add_weak();
            }
            x19_1->m2b8 = (C_e11b90_3*)&x19_1->m2b8->m10;
        } else {
            {
            auto c3_ = [&]() INLINE {
                fr0.m8->sub_0e114d0();
            };
            Guard<decltype(c3_)> c3{c3_, true};
            x19_1->m2b0.sub_0e11d40(&fr0);
            c3.on = false;
            }
        }
    }
    fr0.m8->sub_0e114d0();
}
}

namespace at_e12320 {
struct C_e12320_0 {
    void* m0;
    Owner* m8;
};
void sub_0e102b0(void*);
void sub_0e123f0(void*, void*);
LOCAL void f_e12320(C_e12320_0* x0, void* x1, void* x2) {
    Owner* x19_1;
    void* x21_2;
    if (x1 && x2) {
        Owner* x0_1 = x0->m8;
        if (x0_1) {
            x19_1 = x0_1->lock();
        } else {
            x19_1 = nullptr;
        }
        if (!x19_1) {
            x21_2 = nullptr;
        } else {
            x21_2 = x0->m0;
        }
        if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
            sub_0e123f0(x21_2, x1);
        }
        sub_0e102b0(x19_1);
    }
}
}

namespace at_e14c80 {
struct C_e14c80;
struct C_e14c80_1;
struct C_e14c80_2;
struct C_e14c80_3;
struct C_e14c80_4;
struct C_e14c80_5;
struct C_e14c80_6;
struct C_e14c80 {
    void sub_001de40();
    void f_e14c80();
    char _0[0x2b0];
    C_e14c80_1* m2b0;
    char _2b8[0x28];
    C_e14c80_2* m2e0;
    char _2e8[0x28];
    C_e14c80_3* m310;
    char _318[0x28];
    C_e14c80_4* m340;
    char _348[0x28];
    C_e14c80_5* m370;
    char _378[0x28];
    C_e14c80_6* m3a0;
};
struct C_e14c80_1 {
    char _0[0x18];
    unsigned m18;
};
struct C_e14c80_2 {
    char _0[0x18];
    unsigned m18;
};
struct C_e14c80_3 {
    char _0[0x18];
    unsigned m18;
};
struct C_e14c80_4 {
    char _0[0x18];
    unsigned m18;
};
struct C_e14c80_5 {
    char _0[0x18];
    unsigned m18;
};
struct C_e14c80_6 {
    char _0[0x18];
    unsigned m18;
};
void C_e14c80::f_e14c80() {
    C_e14c80_1* x8_1 = m2b0;
    if (x8_1) {
        x8_1->m18 = x8_1->m18 | 1;
    }
    C_e14c80_2* x8_2 = m2e0;
    if (x8_2) {
        x8_2->m18 = x8_2->m18 | 1;
    }
    C_e14c80_3* x8_3 = m310;
    if (x8_3) {
        x8_3->m18 = x8_3->m18 | 1;
    }
    C_e14c80_4* x8_4 = m340;
    if (x8_4) {
        x8_4->m18 = x8_4->m18 | 1;
    }
    C_e14c80_5* x8_5 = m370;
    if (x8_5) {
        x8_5->m18 = x8_5->m18 | 1;
    }
    C_e14c80_6* x8_6 = m3a0;
    if (x8_6) {
        x8_6->m18 = x8_6->m18 | 1;
    }
    sub_001de40();
}
}

namespace at_e15bd0 {
struct C_e15bd0_1;
struct C_e15bd0_2;
struct C_e15bd0;
struct C_e15bd0_1 {
    void sub_107ddd0();
    char _0[0x30];
};
struct C_e15bd0_2 {
    void sub_001da50();
    void* m0;
};
struct C_e15bd0 {
    void f_e15bd0();
    void* m0;
    char _8[0x18];
    C_e15bd0_2 m20;
    char _28[0x2a8];
    C_e15bd0_1 m2d0;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c23cb0;
extern char data_1c23ce8;
void C_e15bd0::f_e15bd0() {
    m0 = &data_1c23cb0;
    m20.m0 = &data_1c23ce8;
    C_e15bd0_1* ar0 = &m2d0;
    C_e15bd0_1* el0 = ar0 + 6;
    do {
        el0 = el0 - 1;
        el0->sub_107ddd0();
    } while (el0 != ar0);
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e15c50 {
struct C_e15c50_1;
struct C_e15c50_2;
struct C_e15c50;
struct C_e15c50_1 {
    void sub_107ddd0();
    char _0[0x30];
};
struct C_e15c50_2 {
    void sub_001da50();
    void* m0;
};
struct C_e15c50 {
    void f_e15c50();
    void* m0;
    char _8[0x18];
    C_e15c50_2 m20;
    char _28[0x2a8];
    C_e15c50_1 m2d0;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c23cb0;
extern char data_1c23ce8;
void C_e15c50::f_e15c50() {
    m0 = &data_1c23cb0;
    m20.m0 = &data_1c23ce8;
    C_e15c50_1* ar0 = &m2d0;
    C_e15c50_1* el0 = ar0 + 6;
    do {
        el0 = el0 - 1;
        el0->sub_107ddd0();
    } while (el0 != ar0);
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_e180f0 {
struct C_e180f0_1;
struct C_e180f0_0;
struct C_e180f0_1 {
};
struct C_e180f0_0 {
    char _0[0x2b0];
    C_e180f0_1 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0xf2];
    unsigned m3b0;
    char _3b4[0x1fc];
    unsigned m5b0;
    unsigned m5b4;
    unsigned m5b8;
    unsigned m5bc;
    unsigned m5c0;
};
void sub_0e18300(void*, unsigned);
void sub_0e18340(void*);
unsigned sub_0e18390(void*);
unsigned sub_0e18560(void*, unsigned, unsigned, unsigned);
void f_e180f0(C_e180f0_0* x0) {
    unsigned x0_4;
    unsigned x1_1;
    unsigned x8_10;
    unsigned x8_11;
    unsigned x8_12;
    unsigned x8_14;
    unsigned x8_16;
    unsigned x8_18;
    unsigned x8_20;
    unsigned x8_3;
    unsigned x8_4;
    unsigned x8_5;
    unsigned x8_6;
    unsigned x8_7;
    unsigned x8_8;
    unsigned x8_9;
    x1_1 = x0->m3b0;
    if ((int)x1_1 > 2) {
        goto Le18128;
    }
n1:;
    if (x0->m2bd == (unsigned char)x1_1) {
        goto Le18120;
    }
n2:;
    sub_0e18300(&x0->m2b0, x1_1);
Le18120:;
    x0->m3b0 = 3;
Le18128:;
    sub_0e18340(&x0->m2b0);
    x0_4 = sub_0e18390(x0);
    x8_3 = x0->m5b0;
    if (x0_4 < 5) {
        goto n3;
    }
Le181c8:;
    if (x8_3 == 0) {
        goto Le181d4;
    }
    goto n15;
n3:;
    if (x8_3 == 0) {
        goto tail1;
    }
n4:;
    x8_4 = x8_3 - 1;
    x0->m5b0 = x8_4;
    if (x8_4 == 0 && !(sub_0e18560(x0, 0, 0xffffffff, 0) >> 0 & 1)) {
        goto n20;
    }
    goto tail1;
Le18160:;
    x8_6 = x8_5 - 1;
    x0->m5b4 = x8_6;
    if (x8_6 == 0 && !(sub_0e18560(x0, 0, 0xffffffff, 0) >> 0 & 1)) {
        goto n22;
    }
    goto tail2;
Le18174:;
    x8_8 = x8_7 - 1;
    x0->m5b8 = x8_8;
    if (x8_8 == 0 && !(sub_0e18560(x0, 0, 0xffffffff, 0) >> 0 & 1)) {
        goto n24;
    }
    goto tail3;
Le18188:;
    x8_10 = x8_9 - 1;
    x0->m5bc = x8_10;
    if (x8_10 == 0 && !(sub_0e18560(x0, 0, 0xffffffff, 0) >> 0 & 1)) {
        goto n26;
    }
    goto tail4;
Le1819c:;
    x8_12 = x8_11 - 1;
    x0->m5c0 = x8_12;
    if (x8_12 == 0 && !(sub_0e18560(x0, 0, 0xffffffff, 0) >> 0 & 1)) {
        goto n28;
    }
Le181a8:;
    if (x0_4 != 0) {
        goto Le18214;
    }
Le181ac:;
    ((void (*)(unsigned long, unsigned, unsigned, unsigned))sub_0e18560)((unsigned long)x0, 0, 0xffffffff, 0);
    return;
n15:;
    x0->m5b0 = x8_3 - 1;
Le181d4:;
    x8_14 = x0->m5b4;
    if (x8_14 == 0) {
        goto Le181e4;
    }
n16:;
    x0->m5b4 = x8_14 - 1;
Le181e4:;
    x8_16 = x0->m5b8;
    if (x8_16 == 0) {
        goto Le181f4;
    }
n17:;
    x0->m5b8 = x8_16 - 1;
Le181f4:;
    x8_18 = x0->m5bc;
    if (x8_18 == 0) {
        goto Le18204;
    }
n18:;
    x0->m5bc = x8_18 - 1;
Le18204:;
    x8_20 = x0->m5c0;
    if (x8_20 == 0) {
        goto Le18214;
    }
n19:;
    x0->m5c0 = x8_20 - 1;
Le18214:;
    return;
n20:;
    x0->m5b0 = 1;
tail1:;
    x8_5 = x0->m5b4;
    if (x8_5 != 0) {
        goto Le18160;
    }
    goto tail2;
n22:;
    x0->m5b4 = 1;
tail2:;
    x8_7 = x0->m5b8;
    if (x8_7 != 0) {
        goto Le18174;
    }
    goto tail3;
n24:;
    x0->m5b8 = 1;
tail3:;
    x8_9 = x0->m5bc;
    if (x8_9 != 0) {
        goto Le18188;
    }
    goto tail4;
n26:;
    x0->m5bc = 1;
tail4:;
    x8_11 = x0->m5c0;
    if (x8_11 != 0) {
        goto Le1819c;
    }
    goto Le181a8;
n28:;
    x0->m5c0 = 1;
    if (x0_4 != 0) {
        goto Le18214;
    }
    goto Le181ac;
}
}

namespace at_e19160 {
struct C_e19160;
struct C_e19160_1;
struct C_e19160 {
    void f_e19160(C_e19160_1* x1, void* x2);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_e19160_1 {
    void* m0;
    Owner* m8;
};
void C_e19160::f_e19160(C_e19160_1* x1, void* x2) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m10 = x2;
}
}

namespace at_e1a3a0 {
struct C_e1a3a0;
struct C_e1a3a0_2;
struct C_e1a3a0_1;
struct C_e1a3a0_3;
struct C_e1a3a0_4;
struct C_e1a3a0_5;
struct C_e1a3a0 {
    void f_e1a3a0(C_e1a3a0_5* x1);
    C_e1a3a0_2* m0;
    C_e1a3a0_1* m8;
};
struct C_e1a3a0_2 {
    void sub_0e1c420(void*);
};
struct C_e1a3a0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e1a3a0_2 m18;
};
struct C_e1a3a0_3 {
    void sub_0db59a0() noexcept;
};
struct C_e1a3a0_4 {
    void* m0;
    C_e1a3a0_3* m8;
};
struct C_e1a3a0_5 {
    void* m0;
    C_e1a3a0_3* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c24170;
void C_e1a3a0::f_e1a3a0(C_e1a3a0_5* x1) {
    C_e1a3a0_1* x0_2;
    C_e1a3a0_2* x21_1;
    C_e1a3a0_3* x22_1;
    C_e1a3a0_4 fr0;
    x0_2 = (C_e1a3a0_1*)::operator new(144);
    x21_1 = &x0_2->m18;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c24170;
    x22_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x22_1;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    {
    auto c2_ = [&]() INLINE {
        x22_1->sub_0db59a0();
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x21_1->sub_0e1c420(&fr0);
    c2.on = false;
    }
    x22_1->sub_0db59a0();
    m0 = x21_1;
    m8 = x0_2;
}
}

namespace at_e1bc90 {
struct C_e1bc90;
struct C_e1bc90_1;
struct C_e1bc90_2;
struct C_e1bc90 {
    void f_e1bc90();
    char _0[0x8];
    C_e1bc90_1* m8;
    C_e1bc90_2* m10;
};
struct C_e1bc90_1 {
    void sub_0e1bca0(unsigned);
};
struct C_e1bc90_2 {
    char _0[0xa0];
    unsigned ma0;
};
void C_e1bc90::f_e1bc90() {
    m8->sub_0e1bca0(m10->ma0);
}
}

namespace at_e1c420 {
struct C_e1c420_3;
struct C_e1c420;
struct C_e1c420_1;
struct C_e1c420_2;
struct C_e1c420_3 {
};
struct C_e1c420 {
    void f_e1c420(C_e1c420_2* x1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_e1c420_1* m30;
    void* m38;
    unsigned long m40;
    C_e1c420_3 m48;
    char _49[0x1f];
    void* m68;
    Owner* m70;
};
struct C_e1c420_1 {
    void sub_00b0b60() noexcept;
};
struct C_e1c420_2 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c241c8;
void C_e1c420::f_e1c420(C_e1c420_2* x1) {
    void* x0_1;
    Owner* x8_11;
    m0 = &data_1c241c8;
    m8 = nullptr;
    m18 = &data_1b59698;
    m10 = &data_1b59608;
    m20 = &m10;
    m30 = nullptr;
    m38 = nullptr;
    m28 = &m30;
    m40 = 0x100000001ul;
    x0_1 = &m48;
    auto cw_ = [&]() INLINE {
        m30->sub_00b0b60();
        m10 = &data_1b59650;
        m18 = &data_1b59698;
        m20 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(x0_1);
    cw.on = false;
    m10 = &data_1b596b0;
    m68 = x1->m0;
    x8_11 = x1->m8;
    m70 = x8_11;
    if (x8_11) {
        x8_11->__add_weak();
    }
}
}

namespace at_e1c850 {
struct C_e1c850;
struct C_e1c850_1;
struct C_e1c850 {
    void f_e1c850();
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_e1c850_1* m30;
    char _38[0x10];
    std::__1::recursive_mutex m48;
    char _49[0x27];
    Owner* m70;
};
struct C_e1c850_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c241c8;
void C_e1c850::f_e1c850() {
    m0 = &data_1c241c8;
    Owner* x0_1 = m70;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m10 = &data_1b59608;
    m48.~recursive_mutex();
    m30->sub_00b0b60();
    m10 = &data_1b59650;
    m18 = &data_1b59698;
    m20 = nullptr;
}
}

namespace at_e1cc70 {
struct C_e1cc70_0;
struct C_e1cc70_1;
struct C_e1cc70_2;
struct C_e1cc70_0 {
    void sub_0108f90(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e1cc70_1* m20;
    char _28[0x8];
};
struct C_e1cc70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e1cc70_2 {
    void* m0;
    void* m8;
};
void sub_0db59a0(void*);
extern char data_1c242d8;
void f_e1cc70(void* x0, C_e1cc70_2* x1) {
    C_e1cc70_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c242d8;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_e1cc70_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_e1cc70_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    sub_0db59a0(nullptr);
}
}

namespace at_e1ccf0 {
struct C_e1ccf0_0;
struct C_e1ccf0_1;
struct C_e1ccf0_2;
struct C_e1ccf0_0 {
    void sub_0108f90(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e1ccf0_1* m20;
    char _28[0x8];
};
struct C_e1ccf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e1ccf0_2 {
    void* m0;
    void* m8;
};
void sub_0db59a0(void*);
extern char data_1c24290;
void f_e1ccf0(void* x0, C_e1ccf0_2* x1) {
    C_e1ccf0_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c24290;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_e1ccf0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_e1ccf0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    sub_0db59a0(nullptr);
}
}

namespace at_e1cd70 {
struct C_e1cd70_0;
struct C_e1cd70_1;
struct C_e1cd70_2;
struct C_e1cd70_0 {
    void sub_0108f90(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e1cd70_1* m20;
    char _28[0x8];
};
struct C_e1cd70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e1cd70_2 {
    void* m0;
    void* m8;
};
void sub_0db59a0(void*);
extern char data_1c24248;
void f_e1cd70(void* x0, C_e1cd70_2* x1) {
    C_e1cd70_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c24248;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_e1cd70_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_e1cd70_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    sub_0db59a0(nullptr);
}
}

namespace at_e1cf60 {
struct C_e1cf60_0 {
    char _0[0x3e8];
    void* m3e8;
    Owner* m3f0;
};
void sub_0b5b390(void*) noexcept;
void sub_0b7c520(void*);
LOCAL void f_e1cf60(C_e1cf60_0* x0) {
    Owner* x0_1;
    Owner* x19_1;
    void* x20_2;
    x0_1 = x0->m3f0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m3e8;
    }
    auto cw_ = [&]() INLINE {
        sub_0b5b390(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0b7c520(x20_2);
        cw.on = false;
    }
    sub_0b5b390(x19_1);
}
}

namespace at_e1d1a0 {
struct C_e1d1a0_0;
struct C_e1d1a0_1;
struct C_e1d1a0_2;
struct C_e1d1a0_3;
struct C_e1d1a0_4;
struct C_e1d1a0_0 {
    char _0[0x758];
    unsigned m758;
    unsigned m75c;
    unsigned m760;
};
struct C_e1d1a0_1 {
    void* m0;
};
struct C_e1d1a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_e1d1a0_3 {
    char _0[0x3e8];
    C_e1d1a0_0* m3e8;
    Owner* m3f0;
};
struct C_e1d1a0_4 {
    void* m0;
};
void sub_0b5b390(void*) noexcept;
void sub_0b78800(void*, unsigned);
unsigned sub_109f860(void*, void*);
extern char data_16e701a;
void f_e1d1a0(C_e1d1a0_3* x0, C_e1d1a0_4* x1) {
    Owner* x0_1;
    unsigned x0_4;
    Owner* x19_1;
    C_e1d1a0_0* x20_2;
    C_e1d1a0_1 fr18;
    C_e1d1a0_2 fr8;
    x0_1 = x0->m3f0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m3e8;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        fr18.m0 = x1->m0;
        fr8.m0 = &data_16e701a;
        fr8.m8 = 4;
        {
        auto c10_ = [&]() INLINE {
            sub_0b5b390(x19_1);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x0_4 = sub_109f860(&fr18, &fr8);
        c10.on = false;
        }
        x20_2->m75c = x20_2->m758;
        {
        auto c11_ = [&]() INLINE {
            sub_0b5b390(x19_1);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0b78800(x20_2, x0_4 - 1);
        c11.on = false;
        }
        x20_2->m760 = (x20_2->m758 == 2 ? 16 : 15);
    }
    sub_0b5b390(x19_1);
}
}

namespace at_e1dc70 {
struct C_e1dc70;
struct C_e1dc70_1;
struct C_e1dc70_2;
struct C_e1dc70_3;
struct C_e1dc70_4;
struct C_e1dc70_5;
struct C_e1dc70_6;
struct C_e1dc70_7;
struct C_e1dc70_8;
struct C_e1dc70 {
    unsigned f_e1dc70(C_e1dc70_7* x1, C_e1dc70_8* x2);
    char _0[0x8];
    void* m8;
    C_e1dc70_3* m10;
};
struct C_e1dc70_1 {
    unsigned char m0;
};
struct C_e1dc70_2 {
    unsigned char m0;
};
struct C_e1dc70_3 {
    void sub_0db59a0();
};
struct C_e1dc70_4 {
    C_e1dc70_1* m0;
    void* m8;
};
struct C_e1dc70_5 {
    unsigned char m0;
};
struct C_e1dc70_6 {
    void* m0;
    C_e1dc70_3* m8;
};
struct C_e1dc70_7 {
    unsigned long m0;
};
struct C_e1dc70_8 {
    C_e1dc70_4* m0;
};
void sub_0e1dd80(unsigned, void*);
void sub_0e1de00(unsigned long, void*);
extern C_e1dc70_2 data_16bf803;
extern char data_16bf810;
extern C_e1dc70_5 data_16d92b5;
extern char data_16d92c0;
unsigned C_e1dc70::f_e1dc70(C_e1dc70_7* x1, C_e1dc70_8* x2) {
    unsigned long x0_2;
    C_e1dc70_1* x10_1;
    C_e1dc70_2* x11_4;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    C_e1dc70_3* x8_2;
    C_e1dc70_3* x8_4;
    C_e1dc70_4* x9_1;
    void* x9_2;
    C_e1dc70_5* x9_4;
    unsigned x9_5;
    C_e1dc70_6 fr0;
    x9_1 = x2->m0;
    x10_1 = x9_1->m0;
    if (!x10_1) {
        goto Le1dcc4;
    }
n1:;
    x9_2 = x9_1->m8;
    x0_2 = x1->m0;
    if ((unsigned long)x9_2 != 11) {
        goto Le1dd10;
    }
n2:;
    x9_4 = &data_16d92b5;
Le1dcac:;
    if (x9_4 >= (__typeof__(x9_4))&data_16d92c0) {
        goto Le1dcd8;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_4->m0;
    x9_4 = x9_4 + 1;
    if (x12_1 == x13_1) {
        goto Le1dcac;
    }
Le1dcc4:;
    x9_5 = 0;
Le1dcc8:;
    return x9_5;
Le1dcd8:;
    x8_2 = m10;
    fr0.m0 = m8;
    fr0.m8 = x8_2;
    if (!x8_2) {
        goto Le1dcf8;
    }
n5:;
    ((Owner*)x8_2)->__add_shared();
Le1dcf8:;
    sub_0e1dd80((unsigned)x0_2, &fr0);
Le1dd00:;
    fr0.m8->sub_0db59a0();
    x9_5 = 1;
    goto Le1dcc8;
Le1dd10:;
    if ((unsigned long)x9_2 != 13) {
        goto Le1dcc4;
    }
n6:;
    x11_4 = &data_16bf803;
Le1dd28:;
    if (x11_4 >= (__typeof__(x11_4))&data_16bf810) {
        goto Le1dd48;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_5 = 0;
    x14_1 = x11_4->m0;
    x11_4 = x11_4 + 1;
    if (x13_2 == x14_1) {
        goto Le1dd28;
    }
    goto Le1dcc8;
Le1dd48:;
    x8_4 = m10;
    fr0.m0 = m8;
    fr0.m8 = x8_4;
    if (!x8_4) {
        goto Le1dd68;
    }
n9:;
    ((Owner*)x8_4)->__add_shared();
Le1dd68:;
    sub_0e1de00(x0_2, &fr0);
    goto Le1dd00;
}
}

namespace at_e1dd80 {
struct C_e1dd80_0;
struct C_e1dd80_1;
struct C_e1dd80_2;
struct C_e1dd80_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e1dd80_1* m20;
    char _28[0x8];
};
struct C_e1dd80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e1dd80_2 {
    void* m0;
    void* m8;
};
void sub_0db59a0(void*);
extern char data_1c24368;
void f_e1dd80(void* x0, C_e1dd80_2* x1) {
    C_e1dd80_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c24368;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_e1dd80_1*)&fr0;
    fr0.sub_011b350(x0);
    C_e1dd80_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0db59a0(nullptr);
}
}

namespace at_e1de00 {
struct C_e1de00_0;
struct C_e1de00_1;
struct C_e1de00_2;
struct C_e1de00_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_e1de00_1* m20;
    char _28[0x8];
};
struct C_e1de00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e1de00_2 {
    void* m0;
    void* m8;
};
void sub_0db59a0(void*);
extern char data_1c24320;
void f_e1de00(void* x0, C_e1de00_2* x1) {
    C_e1de00_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c24320;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_e1de00_1*)&fr0;
    fr0.sub_011b350(x0);
    C_e1de00_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0db59a0(nullptr);
}
}

namespace at_e1dfd0 {
struct C_e1dfd0;
struct C_e1dfd0_1;
struct C_e1dfd0_2;
struct C_e1dfd0_3;
struct C_e1dfd0_4;
struct C_e1dfd0 {
    unsigned long f_e1dfd0(C_e1dfd0_3* x1);
    C_e1dfd0_4* m0;
};
struct C_e1dfd0_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_e1dfd0_2 {
    void* m0;
    unsigned long m8;
};
struct C_e1dfd0_3 {
    void* m0;
};
struct C_e1dfd0_4 {
    char _0[0x3b8];
    float m3b8;
};
extern char data_16c4d66;
unsigned long C_e1dfd0::f_e1dfd0(C_e1dfd0_3* x1) {
    unsigned x0_2;
    C_e1dfd0_1 frh;
    C_e1dfd0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = ((char*)x1->m0 + 40);
    fr0.m0 = &data_16c4d66;
    fr0.m8 = 6;
    cw.on = true;
    x0_2 = frh.sub_109f860(&fr0);
    cw.on = false;
    return (unsigned long)((int)x0_2 <= (int)m0->m3b8);
}
}

namespace at_e1e180 {
struct C_e1e180;
struct C_e1e180_1;
struct C_e1e180 {
    unsigned long f_e1e180();
    char _0[0x8];
    C_e1e180_1* m8;
};
struct C_e1e180_1 {
    char _0[0x3b4];
    unsigned short m3b4;
};
unsigned sub_0e1b8d0(unsigned);
unsigned long C_e1e180::f_e1e180() {
    unsigned x0_2 = sub_0e1b8d0(m8->m3b4);
    return (unsigned long)(x0_2 & ~(unsigned)((int)x0_2 >> 31));
}
}

namespace at_e1ebb0 {
struct C_e1ebb0_4;
struct C_e1ebb0;
struct C_e1ebb0_1;
struct C_e1ebb0_2;
struct C_e1ebb0_3;
struct C_e1ebb0_5;
struct C_e1ebb0_4 {
};
struct C_e1ebb0 {
    void f_e1ebb0();
    C_e1ebb0_1* m0;
    C_e1ebb0_4 m8;
    char _9[0x1f];
    C_e1ebb0_5* m28;
};
struct C_e1ebb0_1 {
    void sub_0fac040();
    char _0[0x3c8];
    void* m3c8;
    C_e1ebb0_2* m3d0;
};
struct C_e1ebb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e1ebb0_3 {
    void sub_003d9f0(void*);
    void* m0;
    C_e1ebb0_2* m8;
};
struct C_e1ebb0_5 {
    char _0[0x58];
    unsigned char m58;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_e1ebb0::f_e1ebb0() {
    C_e1ebb0_1* x20_1;
    C_e1ebb0_2* x21_1;
    C_e1ebb0_2* x21_2;
    void* x8_1;
    C_e1ebb0_2* x9_1;
    C_e1ebb0_3 fr0;
    x20_1 = m0;
    fr0.sub_003d9f0(&m8);
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x21_1 = x20_1->m3d0;
    x20_1->m3c8 = x8_1;
    x20_1->m3d0 = x9_1;
    if (x21_1) {
        goto n4;
    }
    goto tail1;
Le1ebf8:;
    if (!x20_1->m3c8) {
        goto Le1ec90;
    }
Le1ec00:;
    m28->m58 = 1;
Le1ec0c:;
    return;
n4:;
    ((Owner*)x21_1)->__release_shared();
tail1:;
    x21_2 = fr0.m8;
    if (!x21_2 || __atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le1ebf8;
    }
n6:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    if (x20_1->m3c8) {
        goto Le1ec00;
    }
Le1ec90:;
    x20_1->sub_0fac040();
    goto Le1ec0c;
}
}

namespace at_e1ed30 {
struct C_e1ed30;
struct C_e1ed30_1;
struct C_e1ed30_2;
struct C_e1ed30 {
    void f_e1ed30();
    char _0[0x598];
    void* m598;
    C_e1ed30_2* m5a0;
    C_e1ed30_1* m5a8;
};
struct C_e1ed30_1 {
    void sub_0e19f90();
};
struct C_e1ed30_2 {
    char _0[0x8];
    void* m8;
};
LOCAL void C_e1ed30::f_e1ed30() {
    m598 = nullptr;
    C_e1ed30_1* x0_1 = m5a8;
    if (x0_1) {
        x0_1 = (C_e1ed30_1*)((Owner*)x0_1)->lock();
        if (x0_1) {
            C_e1ed30_2* x8_1 = m5a0;
            if (x8_1) {
                x8_1->m8 = nullptr;
            }
        }
    }
    x0_1->sub_0e19f90();
}
}

namespace at_e1fba0 {
struct C_e1fba0 {
    void sub_001bdb0(void*);
    void f_e1fba0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x1fe];
    unsigned m2a4;
    unsigned short m2a8;
    char _2aa[0x6];
    void* m2b0;
    void* m2b8;
    void* m2c0;
};
extern char data_1c24430;
void C_e1fba0::f_e1fba0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c24430;
    m2a4 = 0;
    m2a8 = 0;
    *(unsigned short*)((char*)this + 683) = 0;
    unsigned x8_5 = ma4 | 16385;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    ma4 = x8_5;
}
}

namespace at_e1fc80 {
struct C_e1fc80 {
    void f_e1fc80();
    char _0[0xbc];
    unsigned mbc;
    char _c0[0x4];
    unsigned mc4;
    char _c8[0x1e0];
    unsigned short m2a8;
    unsigned char m2aa;
};
void C_e1fc80::f_e1fc80() {
    m2aa = mbc;
    m2a8 = mc4;
}
}

namespace at_e1fed0 {
struct C_e1fed0 {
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
    void sub_0e1ff10();
    void f_e1fed0(void* x1);
};
void C_e1fed0::f_e1fed0(void* x1) {
    if (x1) {
        sub_0e1ff10();
    }
    *(unsigned short*)((char*)this + 683) = 0;
    v32();
}
}

}
// family 0x0e10960 _ZN3per9at_e109608C_e109608f_e10960Ev
// family 0x0e113e0 _ZN3per9at_e113e08C_e113e08f_e113e0Em
// family 0x0e118e0 _ZN3per9at_e118e08C_e118e08f_e118e0Ev
// family 0x0e11b90 _ZN3per9at_e11b908C_e11b908f_e11b90EPv
// family 0x0e12320 _ZN3per9at_e123208f_e12320EPNS0_10C_e12320_0EPvS3_
// family 0x0e14c80 _ZN3per9at_e14c808C_e14c808f_e14c80Ev
// family 0x0e15bd0 _ZN3per9at_e15bd08C_e15bd08f_e15bd0Ev
// family 0x0e15c50 _ZN3per9at_e15c508C_e15c508f_e15c50Ev
// family 0x0e180f0 _ZN3per9at_e180f08f_e180f0EPNS0_10C_e180f0_0E
// family 0x0e19160 _ZN3per9at_e191608C_e191608f_e19160EPNS0_10C_e19160_1EPv
// family 0x0e1a3a0 _ZN3per9at_e1a3a08C_e1a3a08f_e1a3a0EPNS0_10C_e1a3a0_5E
// family 0x0e1bc90 _ZN3per9at_e1bc908C_e1bc908f_e1bc90Ev
// family 0x0e1c420 _ZN3per9at_e1c4208C_e1c4208f_e1c420EPNS0_10C_e1c420_2E
// family 0x0e1c850 _ZN3per9at_e1c8508C_e1c8508f_e1c850Ev
// family 0x0e1cc70 _ZN3per9at_e1cc708f_e1cc70EPvPNS0_10C_e1cc70_2E
// family 0x0e1ccf0 _ZN3per9at_e1ccf08f_e1ccf0EPvPNS0_10C_e1ccf0_2E
// family 0x0e1cd70 _ZN3per9at_e1cd708f_e1cd70EPvPNS0_10C_e1cd70_2E
// family 0x0e1cf60 _ZN3per9at_e1cf608f_e1cf60EPNS0_10C_e1cf60_0E
// family 0x0e1d1a0 _ZN3per9at_e1d1a08f_e1d1a0EPNS0_10C_e1d1a0_3EPNS0_10C_e1d1a0_4E
// family 0x0e1dc70 _ZN3per9at_e1dc708C_e1dc708f_e1dc70EPNS0_10C_e1dc70_7EPNS0_10C_e1dc70_8E
// family 0x0e1dd80 _ZN3per9at_e1dd808f_e1dd80EPvPNS0_10C_e1dd80_2E
// family 0x0e1de00 _ZN3per9at_e1de008f_e1de00EPvPNS0_10C_e1de00_2E
// family 0x0e1dfd0 _ZN3per9at_e1dfd08C_e1dfd08f_e1dfd0EPNS0_10C_e1dfd0_3E
// family 0x0e1e180 _ZN3per9at_e1e1808C_e1e1808f_e1e180Ev
// family 0x0e1ebb0 _ZN3per9at_e1ebb08C_e1ebb08f_e1ebb0Ev
// family 0x0e1ed30 _ZN3per9at_e1ed308C_e1ed308f_e1ed30Ev
// family 0x0e1fba0 _ZN3per9at_e1fba08C_e1fba08f_e1fba0EPv
// family 0x0e1fc80 _ZN3per9at_e1fc808C_e1fc808f_e1fc80Ev
// family 0x0e1fed0 _ZN3per9at_e1fed08C_e1fed08f_e1fed0EPv
