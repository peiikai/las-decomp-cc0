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
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_cc02b0 {
struct C_cc02b0;
struct C_cc02b0_1;
struct C_cc02b0_2;
struct C_cc02b0 {
    C_cc02b0_1 f_cc02b0(void* x1);
    char _0[0x2e0];
    unsigned char m2e0;
};
struct C_cc02b0_1 {
    C_cc02b0_1() {}
    C_cc02b0_1(const C_cc02b0_1&);
    void* m0;
    void* m8;
};
struct C_cc02b0_2 {
    void* m0;
    void* m8;
};
void sub_0950910();
void lib_placed_sub_0950910(void*, void*, void*) __asm__("placed:sub_0950910");
C_cc02b0_1 C_cc02b0::f_cc02b0(void* x1) {
    C_cc02b0_1 result;
    C_cc02b0_2 fr0;
    if (m2e0 != 2) {
        new (&fr0) Ret(((Ret (*)(unsigned long, unsigned long))sub_0950910)((unsigned long)this, (unsigned long)x1));
        void* x8_3 = fr0.m0;
        void* x9_1 = fr0.m8;
        result.m0 = x8_3;
        result.m8 = x9_1;
    } else {
        result.m0 = nullptr;
        result.m8 = nullptr;
    }
    return result;
}
}

namespace at_cc0300 {
struct C_cc0300;
struct C_cc0300_1;
struct C_cc0300_2;
struct C_cc0300_3;
struct C_cc0300 {
    void sub_0957d80();
    void f_cc0300();
    char _0[0x2e0];
    unsigned char m2e0;
};
struct C_cc0300_1 {
    void sub_0cc03a0(void*);
    C_cc0300_2* m0;
    Owner* m8;
};
struct C_cc0300_2 {
    char _0[0x250];
    C_cc0300_3* m250;
};
struct C_cc0300_3 {
    bool sub_0023490(void*);
};
void C_cc0300::f_cc0300() {
    C_cc0300_1 fr0;
    fr0.sub_0cc03a0(this);
    m2e0 = ((fr0.m0->m250->sub_0023490(nullptr)) != 0 ? 2 : 0);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0957d80();
}
}

namespace at_cc05a0 {
struct C_cc05a0_0;
struct C_cc05a0_1;
struct C_cc05a0_2;
struct C_cc05a0_3;
struct C_cc05a0_4;
struct C_cc05a0_0 {
    unsigned char m0;
};
struct C_cc05a0_1 {
    unsigned char m0;
};
struct C_cc05a0_2 {
    void* m0;
};
struct C_cc05a0_3 {
    void* m0;
};
struct C_cc05a0_4 {
    C_cc05a0_1* m0;
    void* m8;
};
void sub_0cc06c0(void*);
void sub_0cc0730(void*, void*);
void sub_0cc07b0(void*, void*);
extern C_cc05a0_0 data_16d912d;
extern char data_16d913a;
unsigned f_cc05a0(C_cc05a0_3* x0, void* x1, C_cc05a0_4* x2) {
    unsigned x0_2;
    C_cc05a0_0* x10_2;
    void* x10_3;
    void* x11_1;
    unsigned x12_1;
    unsigned x13_1;
    C_cc05a0_1* x9_1;
    C_cc05a0_2 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto Lcc05ec;
    }
n1:;
    x11_1 = x2->m8;
    if ((unsigned long)x11_1 != 13) {
        goto Lcc060c;
    }
n2:;
    x10_2 = &data_16d912d;
Lcc05d4:;
    if (x10_2 >= (__typeof__(x10_2))&data_16d913a) {
        goto Lcc05f4;
    }
n3:;
    x12_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x13_1 = x10_2->m0;
    x10_2 = x10_2 + 1;
    if (x12_1 == x13_1) {
        goto Lcc05d4;
    }
Lcc05ec:;
    x0_2 = 0;
    goto Lcc0600;
Lcc05f4:;
    sub_0cc06c0(x1);
Lcc05fc:;
    x0_2 = 1;
Lcc0600:;
    return x0_2;
Lcc060c:;
    x10_3 = x0->m0;
    if ((unsigned long)x11_1 != 5) {
        goto Lcc0668;
    }
n5:;
    if (x9_1->m0 != 67 || x9_1[1].m0 != 114 || x9_1[2].m0 != 97 || x9_1[3].m0 != 99 || x9_1[4].m0 != 107) {
        goto Lcc05ec;
    }
n10:;
    fr8.m0 = x10_3;
    sub_0cc07b0(x1, &fr8);
    goto Lcc05fc;
Lcc0668:;
    if ((unsigned long)x11_1 != 4 || x9_1->m0 != 79 || x9_1[1].m0 != 112 || x9_1[2].m0 != 101 || x9_1[3].m0 != 110) {
        goto Lcc05ec;
    }
n15:;
    fr8.m0 = x10_3;
    sub_0cc0730(x1, &fr8);
    goto Lcc05fc;
}
}

namespace at_cc06c0 {
struct C_cc06c0_0;
struct C_cc06c0_1;
struct C_cc06c0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_cc06c0_1* m20;
    char _28[0x8];
};
struct C_cc06c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c13f18;
void* f_cc06c0(void* x0) {
    C_cc06c0_0 fr0;
    fr0.m0 = &data_1c13f18;
    fr0.m20 = (C_cc06c0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_cc06c0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    return x0;
}
}

namespace at_cc08f0 {
struct C_cc08f0;
struct C_cc08f0_1;
struct C_cc08f0 {
    void f_cc08f0();
    char _0[0xd8];
    void* md8;
    Owner* me0;
    char _e8[0x1f8];
    unsigned char m2e0;
};
struct C_cc08f0_1 {
    void sub_0cc0a40(unsigned);
    void* m0;
    Owner* m8;
};
void C_cc08f0::f_cc08f0() {
    Owner* x20_1;
    Owner* x20_2;
    void* x8_2;
    C_cc08f0_1 fr0;
    m2e0 = 1;
    x8_2 = md8;
    x20_1 = me0;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        x20_2 = me0;
        fr0.m0 = md8;
        fr0.m8 = x20_2;
        if (x20_2) {
            x20_2->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            if (x20_2) {
                x20_2->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        fr0.sub_0cc0a40(m2e0);
        c4.on = false;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
}
}

namespace at_cc0a40 {
struct C_cc0a40;
struct C_cc0a40_1;
struct C_cc0a40 {
    void f_cc0a40(unsigned p1);
    C_cc0a40_1* m0;
};
struct C_cc0a40_1 {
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
extern char data_16bbc1c;
extern char data_16d5d1d;
extern char data_16de46a;
void C_cc0a40::f_cc0a40(unsigned p1) {
    unsigned long x1 = p1;
    unsigned x20_1 = (unsigned)x1 & 255;
    m0->v19(&data_16d5d1d, ((unsigned)x1 & 255) == 0);
    m0->v19(&data_16de46a, x20_1 == 1);
    m0->v19(&data_16bbc1c, x20_1 == 2);
}
}

namespace at_cc1060 {
struct C_cc1060;
struct C_cc1060_1;
struct C_cc1060_2;
struct C_cc1060_3;
struct C_cc1060 {
    void sub_00afbe0(unsigned);
    void f_cc1060(C_cc1060_3* x1);
};
struct C_cc1060_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_cc1060_2 {
    void* m0;
    unsigned long m8;
};
struct C_cc1060_3 {
    void* m0;
};
extern char data_16e7031;
void C_cc1060::f_cc1060(C_cc1060_3* x1) {
    unsigned x0_2;
    C_cc1060_1 frh;
    C_cc1060_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    sub_00afbe0(x0_2 & 1);
}
}

namespace at_cc1fa0 {
struct C_cc1fa0;
struct C_cc1fa0_1;
struct C_cc1fa0 {
    void f_cc1fa0() noexcept;
    char _0[0x158];
    C_cc1fa0_1* m158;
    void* m160;
};
struct C_cc1fa0_1 {
    void sub_0fac040();
};
void C_cc1fa0::f_cc1fa0() noexcept {
    C_cc1fa0_1* x8_1 = m158;
    void* x20_1 = m160;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m158->sub_0fac040();
    }
}
}

namespace at_cc2050 {
struct C_cc2050;
struct C_cc2050_1;
struct C_cc2050 {
    void f_cc2050();
    char _0[0x148];
    void* m148;
    Owner* m150;
    void* m158;
    C_cc2050_1* m160;
};
struct C_cc2050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_cc2050::f_cc2050() {
    Owner* x20_1 = m150;
    m148 = nullptr;
    m150 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_cc2050_1* x20_2 = m160;
    m158 = nullptr;
    m160 = nullptr;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_cc2e80 {
struct C_cc2e80;
struct C_cc2e80_1;
struct C_cc2e80_2;
struct C_cc2e80 {
    void f_cc2e80();
    C_cc2e80_2* m0;
};
struct C_cc2e80_1 {
    void* m0;
    Owner* m8;
};
struct C_cc2e80_2 {
    void sub_0fac040();
    char _0[0x148];
    void* m148;
};
void lib_placedv_4(void*, void*) __asm__("placedv:4");
void C_cc2e80::f_cc2e80() {
    C_cc2e80_1 fr0;
    put<4>(&fr0, m0->m148);
    void* x8_4 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    bool x21_1 = isAlive((const void*)x8_4);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (!x21_1) {
        m0->sub_0fac040();
    }
}
}

namespace at_cc37d0 {
struct C_cc37d0;
struct C_cc37d0_1;
struct C_cc37d0 {
    void f_cc37d0();
    C_cc37d0_1* m0;
    void* m8;
};
struct C_cc37d0_1 {
    char _0[0x1b0];
    unsigned m1b0;
    unsigned m1b4;
};
void C_cc37d0::f_cc37d0() {
    C_cc37d0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(RareCopy((const void*)x8_1, (Owner*)x20_1))) {
        C_cc37d0_1* x8_4 = m0;
        x8_4->m1b0 = x8_4->m1b4;
    }
}
}

namespace at_cc3ad0 {
struct C_cc3ad0;
struct C_cc3ad0_1;
struct C_cc3ad0 {
    unsigned long f_cc3ad0();
    C_cc3ad0_1* m0;
    void* m8;
};
struct C_cc3ad0_1 {
    char _0[0x1b0];
    float m1b0;
    float m1b4;
};
unsigned long C_cc3ad0::f_cc3ad0() {
    unsigned long x0_3;
    C_cc3ad0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(RareCopy((const void*)x8_1, (Owner*)x20_1))) {
        x0_3 = 1;
    } else {
        C_cc3ad0_1* x8_4 = m0;
        x0_3 = x8_4->m1b0 >= x8_4->m1b4;
    }
    return x0_3;
}
}

namespace at_cc42b0 {
struct C_cc42b0;
struct C_cc42b0_1;
struct C_cc42b0_2;
struct C_cc42b0_3;
struct C_cc42b0_4;
struct C_cc42b0_5;
struct C_cc42b0 {
    void f_cc42b0(C_cc42b0_3* x1, C_cc42b0_4* x2);
    char _0[0x80];
    C_cc42b0_2* m80;
    char _88[0x220];
    C_cc42b0_5* m2a8;
    char _2b0[0x30];
    V4 m2e0;
};
struct C_cc42b0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_cc42b0_2 {
    void sub_0fb68e0(void*);
};
struct C_cc42b0_3 {
    void* m0;
    void* m8;
};
struct C_cc42b0_4 {
    V4 m0;
};
struct C_cc42b0_5 {
    float m0;
};
void C_cc42b0::f_cc42b0(C_cc42b0_3* x1, C_cc42b0_4* x2) {
    C_cc42b0_1 fr0;
    void* x8_1 = x1->m8;
    fr0.m8 = x8_1;
    void* x8_2 = x1->m0;
    fr0.m0 = x8_2;
    void* x8_3 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    void* x9_3 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m18 = x9_3;
    fr0.m10 = x8_3;
    void* x8_4 = *(void**)&nn::util::Vector3f::ConstantOne;
    void* x9_6 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m20 = x8_4;
    fr0.m28 = x9_6;
    C_cc42b0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&fr0);
    }
    V4 q0_1 = vOne(m2a8->m0);
    m2e0 = vMul(x2->m0, vDup(q0_1, 0));
}
}

namespace at_cc4340 {
struct C_cc4340;
struct C_cc4340_1;
struct C_cc4340_2;
struct C_cc4340 {
    unsigned f_cc4340(C_cc4340_2* x1);
    char _0[0x2b0];
    unsigned m2b0;
};
struct C_cc4340_1 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_cc4340_2 {
    char _0[0x10];
    C_cc4340_1* m10;
    Owner* m18;
};
unsigned C_cc4340::f_cc4340(C_cc4340_2* x1) {
    Owner* x0_2;
    unsigned x20_2;
    C_cc4340_1* x8_1;
    Owner* x0_1 = x1->m18;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = x1->m10;
    }
    if (x8_1) {
        x20_2 = x8_1->ma8 != m2b0;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_cc5030 {
struct C_cc5030;
struct C_cc5030_1;
struct C_cc5030_2;
struct C_cc5030_3;
struct C_cc5030_4;
struct C_cc5030_5;
struct C_cc5030 {
    void f_cc5030(C_cc5030_4* x1, void* x2, C_cc5030_5* x3);
    char _0[0x8];
    C_cc5030_2* m8;
    Owner* m10;
};
struct C_cc5030_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_cc5030_2 {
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
    virtual void v40(void*, void*, unsigned);
};
struct C_cc5030_3 {
    void* m0;
    Owner* m8;
};
struct C_cc5030_4 {
    void* m0;
    Owner* m8;
};
struct C_cc5030_5 {
    unsigned char m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_cc5030::f_cc5030(C_cc5030_4* x1, void* x2, C_cc5030_5* x3) {
    Owner* x0_1;
    C_cc5030_1* x0_2;
    C_cc5030_2* x0_3;
    Owner* x0_4;
    Owner* x19_1;
    void* x23_1;
    unsigned x24_1;
    C_cc5030_3 fr0;
    x23_1 = x1->m0;
    x19_1 = x1->m8;
    if (!x19_1) {
        goto Lcc506c;
    }
n1:;
    x19_1->__add_weak();
Lcc506c:;
    x0_1 = m10;
    if (!x0_1) {
        goto Lcc50e8;
    }
n2:;
    x24_1 = x3->m0;
    x0_2 = (C_cc5030_1*)x0_1->lock();
    if (!x0_2) {
        goto Lcc50e8;
    }
n3:;
    x0_3 = m8;
    if (!x0_3) {
        goto Lcc50d0;
    }
n4:;
    fr0.m0 = x23_1;
    fr0.m8 = x19_1;
    if (!x19_1) {
        goto Lcc50a8;
    }
n5:;
    x19_1->__add_weak();
Lcc50a8:;
    {
    auto c3_ = [&]() INLINE {
        Owner* x0_9e = fr0.m8;
        if (x0_9e) {
            x0_9e->__release_weak();
        }
        ((Owner*)x0_2)->__release_shared();
        if (!x19_1) {
            return;
        }
        x19_1->__release_weak();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3->v40(&fr0, x2, x24_1 != 0);
    c3.on = false;
    }
    x0_4 = fr0.m8;
    if (!x0_4) {
        goto Lcc50d0;
    }
n6:;
    x0_4->__release_weak();
Lcc50d0:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lcc510c;
    }
Lcc50e8:;
    if (!x19_1) {
        goto Lcc50f4;
    }
Lcc50ec:;
    x19_1->__release_weak();
Lcc50f4:;
    return;
Lcc510c:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (!x19_1) {
        goto Lcc50f4;
    }
    goto Lcc50ec;
}
}

namespace at_cc58c0 {
struct C_cc58c0;
struct C_cc58c0_1;
struct C_cc58c0_2;
struct C_cc58c0_3;
struct C_cc58c0_4;
struct C_cc58c0 {
    void f_cc58c0(C_cc58c0_2* x1, C_cc58c0_3* x2);
    char _0[0x8];
    C_cc58c0_1* m8;
};
struct C_cc58c0_1 {
    void sub_0cc5c20();
    char _0[0x2a8];
    C_cc58c0_4* m2a8;
    char _2b0[0x54];
    unsigned char m304;
};
struct C_cc58c0_2 {
    unsigned char m0;
};
struct C_cc58c0_3 {
    unsigned sub_0cc5920();
};
struct C_cc58c0_4 {
    char _0[0x2d];
    unsigned char m2d;
};
void C_cc58c0::f_cc58c0(C_cc58c0_2* x1, C_cc58c0_3* x2) {
    C_cc58c0_1* x19_1 = m8;
    unsigned x8_1 = x1->m0;
    if (x8_1 == 0) {
        x19_1->m304 = 1;
    } else {
        if (x8_1 == 1) {
            x19_1->m304 = x8_1;
            if ((unsigned long)x19_1->m2a8->m2d >> 0 & 1 && x2->sub_0cc5920() >> 0 & 1) {
                x19_1->sub_0cc5c20();
                x19_1->m304 = 0;
            }
        }
    }
}
}

namespace at_cc60d0 {
struct C_cc60d0;
struct C_cc60d0_1;
struct C_cc60d0_2;
struct C_cc60d0 {
    void sub_0cc6170(void*, void*);
    void f_cc60d0(void* x1);
};
struct C_cc60d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cc60d0_2 {
    void* m0;
    char _8[0x18];
    C_cc60d0_1* m20;
    char _28[0x8];
};
extern char data_1c14358;
void C_cc60d0::f_cc60d0(void* x1) {
    C_cc60d0_1* x0_1p;
    C_cc60d0_2 fr0;
    fr0.m0 = &data_1c14358;
    fr0.m20 = (C_cc60d0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cc60d0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0cc6170(x1, &fr0);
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

namespace at_cc63e0 {
struct C_cc63e0;
struct C_cc63e0_2;
struct C_cc63e0_1;
struct C_cc63e0_3;
struct C_cc63e0 {
    void* f_cc63e0(C_cc63e0_3* x1);
    char _0[0x20];
    C_cc63e0_1* m20;
};
struct C_cc63e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_cc63e0_2* v3(void*);
};
struct C_cc63e0_1 {
    void* m0;
    char _8[0x8];
    C_cc63e0_2 m10;
    char _18[0x18];
    C_cc63e0_2* m30;
};
struct C_cc63e0_3 {
    char _0[0x20];
    C_cc63e0_2* m20;
};
extern char data_1c143a0;
void* C_cc63e0::f_cc63e0(C_cc63e0_3* x1) {
    m20 = nullptr;
    C_cc63e0_1* x0_2 = (C_cc63e0_1*)::operator new(64);
    x0_2->m0 = &data_1c143a0;
    C_cc63e0_2* x1_2 = &x0_2->m10;
    C_cc63e0_2* x0_3 = x1->m20;
    if (x0_3) {
        if ((void*)x1 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            [&]() INLINE noexcept { x0_3 = x0_3->v3(x1_2); }();
        } else {
            x0_2->m30 = x0_3;
            x1->m20 = nullptr;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    m20 = x0_2;
    return x0_3;
}
}

namespace at_cc66b0 {
struct C_cc66b0;
struct C_cc66b0_1;
struct C_cc66b0_2;
struct C_cc66b0_3;
struct C_cc66b0_4;
struct C_cc66b0_5;
struct C_cc66b0_6;
struct C_cc66b0_7;
struct C_cc66b0 {
    bool f_cc66b0(C_cc66b0_5* x1);
    char _0[0x20];
    C_cc66b0_2* m20;
};
struct C_cc66b0_1 {
    void* m0;
};
struct C_cc66b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_cc66b0_3 {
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
struct C_cc66b0_4 {
    C_cc66b0_3* m0;
    Owner* m8;
};
struct C_cc66b0_5 {
    C_cc66b0_3* m0;
    Owner* m8;
};
struct C_cc66b0_6 {
    unsigned char m0;
};
struct C_cc66b0_7 {
    void* m0;
};
C_cc66b0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
extern char data_1b512e8;
extern C_cc66b0_6 data_1cab390;
extern __attribute__((aligned(8))) C_cc66b0_7 data_1cab398;
bool C_cc66b0::f_cc66b0(C_cc66b0_5* x1) {
    C_cc66b0_1* x0_14;
    C_cc66b0_2* x0_4;
    bool x0_5;
    bool x19_1;
    Owner* x20_2;
    C_cc66b0_3* x21_1;
    Owner* x8_6;
    C_cc66b0_4 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab390.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab390) != 0) {
        data_1cab398.m0 = &data_1b512e8;
        __cxa_guard_release(&data_1cab390);
    }
    if (!x21_1 || !(x21_1->v13(&data_1cab398) >> 0 & 1)) {
        x19_1 = 0;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        return x19_1;
    }
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_4 = m20;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_4) {
        cw.on = true;
        x0_5 = x0_4->v6(&fr0);
        cw.on = false;
        x20_2 = fr0.m8;
        x19_1 = x0_5;
        if (x20_2) {
            x20_2->__release_shared();
        }
        return x19_1;
    }
    x0_14 = lib___cxa_allocate_exception(8);
    x0_14->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_14, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

namespace at_cc7990 {
struct C_cc7990_0;
struct C_cc7990_1;
struct C_cc7990_2;
struct C_cc7990_0 {
    char _0[0x4b8];
    C_cc7990_1* m4b8;
    Owner* m4c0;
};
struct C_cc7990_1 {
    char _0[0x328];
    C_cc7990_2* m328;
    Owner* m330;
};
struct C_cc7990_2 {
    char _0[0x1d0];
    float m1d0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned f_cc7990() {
    C_cc7990_0* x19_1 = (C_cc7990_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_cc7990_1* x20_2 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    unsigned x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1 != 0) {
        C_cc7990_2* x21_2 = x20_2->m328;
        Owner* x20_3 = x20_2->m330;
        if (x20_3) {
            x20_3->__add_shared();
            x20_3->__add_shared();
        }
        bool x22_1 = isAlive((const void*)x21_2);
        if (x20_3) {
            x20_3->__release_shared();
        }
        if (!x22_1) {
            x21_1 = 0;
        } else {
            x21_1 = !(vabds_f32(0.0f, x21_2->m1d0) < 9.999999747378752e-05f);
        }
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x21_1;
}
}

namespace at_cc8690 {
struct C_cc8690;
struct C_cc8690_1;
struct C_cc8690 {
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
    void f_cc8690();
    char _8[0x2b8];
    C_cc8690_1* m2c0;
};
struct C_cc8690_1 {
    void sub_10bc920();
    char _0[0x40];
    unsigned m40;
};
LOCAL void C_cc8690::f_cc8690() {
    v24();
    C_cc8690_1* x0_1 = m2c0;
    if ((x0_1->m40 & 1073741847) == 23) {
        [&]() INLINE noexcept { x0_1->sub_10bc920(); }();
    }
}
}

namespace at_cc86e0 {
struct C_cc86e0;
struct C_cc86e0_1;
struct C_cc86e0 {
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
    void f_cc86e0();
    char _8[0x2b8];
    C_cc86e0_1* m2c0;
};
struct C_cc86e0_1 {
    void sub_10bccc0();
    char _0[0x40];
    unsigned m40;
};
LOCAL void C_cc86e0::f_cc86e0() {
    v25();
    C_cc86e0_1* x0_1 = m2c0;
    if ((x0_1->m40 & 1073741847) == 23) {
        [&]() INLINE noexcept { x0_1->sub_10bccc0(); }();
    }
}
}

namespace at_cc8fb0 {
struct C_cc8fb0;
struct C_cc8fb0_1;
struct C_cc8fb0_2;
struct C_cc8fb0 {
    unsigned f_cc8fb0(C_cc8fb0_2* x1);
    char _0[0x2e0];
    unsigned m2e0;
};
struct C_cc8fb0_1 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_cc8fb0_2 {
    char _0[0x10];
    C_cc8fb0_1* m10;
    Owner* m18;
};
unsigned C_cc8fb0::f_cc8fb0(C_cc8fb0_2* x1) {
    Owner* x0_2;
    unsigned x20_2;
    C_cc8fb0_1* x8_1;
    Owner* x0_1 = x1->m18;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = x1->m10;
    }
    if (x8_1) {
        x20_2 = x8_1->ma8 != m2e0;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_cc9050 {
struct C_cc9050_0;
struct C_cc9050_1;
struct C_cc9050_0 {
    unsigned char m0;
};
struct C_cc9050_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16ec0e9;
extern C_cc9050_0 data_1cb9ca8;
extern C_cc9050_1 data_1cb9cb0;
void* f_cc9050() {
    if (!((unsigned long)__atomic_load_n(&data_1cb9ca8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb9ca8) != 0) {
        data_1cb9cb0.m0 = &data_16ec0e9;
        data_1cb9cb0.m8 = 24;
        __cxa_guard_release(&data_1cb9ca8);
    }
    return &data_1cb9cb0;
}
}

namespace at_cc90b0 {
struct C_cc90b0_0;
struct C_cc90b0_1;
struct C_cc90b0_0 {
    unsigned char m0;
};
struct C_cc90b0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16cd231;
extern C_cc90b0_0 data_1cb9c90;
extern C_cc90b0_1 data_1cb9c98;
void* f_cc90b0() {
    if (!((unsigned long)__atomic_load_n(&data_1cb9c90.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb9c90) != 0) {
        data_1cb9c98.m0 = &data_16cd231;
        data_1cb9c98.m8 = 24;
        __cxa_guard_release(&data_1cb9c90);
    }
    return &data_1cb9c98;
}
}

namespace at_cc91f0 {
struct C_cc91f0_0;
struct C_cc91f0_1;
struct C_cc91f0_0 {
    unsigned char m0;
};
struct C_cc91f0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16ec0e9;
extern C_cc91f0_0 data_1cb9c48;
extern C_cc91f0_1 data_1cb9c50;
void* f_cc91f0() {
    if (!((unsigned long)__atomic_load_n(&data_1cb9c48.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb9c48) != 0) {
        data_1cb9c50.m0 = &data_16ec0e9;
        data_1cb9c50.m8 = 24;
        __cxa_guard_release(&data_1cb9c48);
    }
    return &data_1cb9c50;
}
}

namespace at_cca3d0 {
struct C_cca3d0;
struct C_cca3d0_1;
struct C_cca3d0_2;
struct C_cca3d0 {
    void f_cca3d0(unsigned long x1, void* x2);
    C_cca3d0_2* m0;
    Owner* m8;
};
struct C_cca3d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_cca3d0_2 {
    void sub_0cca4a0(unsigned, void*);
};
void C_cca3d0::f_cca3d0(unsigned long x1, void* x2) {
    Owner* x0_1;
    C_cca3d0_1* x0_2;
    C_cca3d0_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_cca3d0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0cca4a0((unsigned)x1, x2);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_ccb990 {
struct C_ccb990;
struct C_ccb990_1;
struct C_ccb990 {
    bool f_ccb990(void* x1);
    C_ccb990_1* m0;
    Owner* m8;
};
struct C_ccb990_1 {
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
    virtual bool v38(void*);
};
bool C_ccb990::f_ccb990(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_ccb990_1* x0_3;
    bool x0_4;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->v38(x1);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_ccc900 {
struct C_ccc900_3;
struct C_ccc900;
struct C_ccc900_1;
struct C_ccc900_2;
struct C_ccc900_3 {
};
struct C_ccc900 {
    void f_ccc900();
    char _0[0x1b0];
    C_ccc900_3 m1b0;
    char _1b1[0xff];
    void* m2b0;
    Owner* m2b8;
};
struct C_ccc900_1 {
    void sub_0e24ae0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_ccc900_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16cedd5;
void C_ccc900::f_ccc900() {
    C_ccc900_1 fr10;
    C_ccc900_2 fr0;
    void* x3_1 = &m1b0;
    fr0.m0 = &data_16cedd5;
    fr0.m8 = 17;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m2b8;
    m2b0 = x8_4;
    m2b8 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_ccceb0 {
struct C_ccceb0;
struct C_ccceb0_1;
struct C_ccceb0 {
    void sub_08def30(void*, void*, unsigned);
    void sub_08e4610() noexcept;
    void sub_0cccfe0(void*, void*);
    void f_ccceb0(void* x1, void* x2, unsigned p3, void* x4);
    void* m0;
    char _8[0x254];
    unsigned m25c;
    unsigned m260;
    unsigned m264;
    unsigned m268;
    unsigned m26c;
    unsigned m270;
    unsigned m274;
    unsigned m278;
    unsigned m27c;
    unsigned m280;
    unsigned m284;
    unsigned m288;
    unsigned m28c;
    unsigned m290;
    unsigned m294;
    unsigned m298;
    unsigned m29c;
    unsigned m2a0;
    unsigned m2a4;
    unsigned m2a8;
    unsigned m2ac;
    unsigned m2b0;
    unsigned m2b4;
    unsigned m2b8;
    char _2bc[0x4];
    void* m2c0;
    C_ccceb0_1* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    unsigned long m320;
    unsigned long m328;
    unsigned short m330;
    unsigned char m332;
    char _333[0x1];
    unsigned short m334;
    unsigned char m336;
    char _337[0x1];
    unsigned short m338;
};
struct C_ccceb0_1 {
    void sub_0ccd2d0() noexcept;
};
extern char data_1c14628;
void C_ccceb0::f_ccceb0(void* x1, void* x2, unsigned p3, void* x4) {
    auto cw_ = [&]() INLINE {
        m2c8->sub_0ccd2d0();
        sub_08e4610();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    sub_08def30(x1, x2, p3 & 1);
    m0 = &data_1c14628;
    m2ac = 0;
    m2b0 = 0;
    m2a4 = 0;
    m2a8 = 0;
    m29c = 0;
    m2a0 = 0;
    m294 = 0;
    m298 = 0;
    m28c = 0;
    m290 = 0;
    m284 = 0;
    m288 = 0;
    m2b4 = 0;
    m2b8 = 0;
    m25c = 0;
    m260 = 0;
    m27c = 0;
    m280 = 0;
    m274 = 0;
    m278 = 0;
    m26c = 0;
    m270 = 0;
    m264 = 0;
    m268 = 0;
    m320 = 0xffffffff;
    m328 = 0x4000000fffffffful;
    m2c0 = nullptr;
    m2c8 = nullptr;
    m2d0 = nullptr;
    m2d8 = nullptr;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = nullptr;
    m330 = 65535;
    m332 = 4;
    m334 = 65535;
    m336 = 4;
    m338 = 65535;
    cw.on = true;
    sub_0cccfe0(x1, x4);
    cw.on = false;
}
}

namespace at_ccd330 {
struct C_ccd330;
struct C_ccd330_1;
struct C_ccd330 {
    void f_ccd330();
    void* m0;
    C_ccd330_1* m8;
};
struct TC_ccd330_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_ccd330_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_ccd330_1* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned m60;
};
void sub_0005390();
extern char data_1bcc3c8;
extern char data_1c14668;
void C_ccd330::f_ccd330() {
    C_ccd330_1* x0_2 = (C_ccd330_1*)::operator new(104);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c14668;
    x0_2->m18 = &data_1bcc3c8;
    x0_2->m50 = (void*)sub_0005390;
    x0_2->m58 = nullptr;
    x0_2->m30 = nullptr;
    x0_2->m48 = nullptr;
    x0_2->m60 = 0xffffffff;
    x0_2->m40 = nullptr;
    x0_2->m38 = nullptr;
    m0 = &x0_2->m18;
    m8 = x0_2;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    ((TC_ccd330_1*)x0_2)->v2();
    ((Owner*)x0_2)->__release_weak();
}
}

namespace at_cce300 {
struct C_cce300;
struct C_cce300_2;
struct C_cce300_1;
struct C_cce300 {
    void* f_cce300();
    char _0[0x1a8];
    C_cce300_1* m1a8;
};
struct C_cce300_2 {
};
struct C_cce300_1 {
    char _0[0x10];
    C_cce300_2 m10;
};
void* C_cce300::f_cce300() {
    return &m1a8->m10;
}
}

namespace at_cce3c0 {
struct C_cce3c0_3;
struct C_cce3c0;
struct C_cce3c0_4;
struct C_cce3c0_1;
struct C_cce3c0_2;
struct C_cce3c0_3 {
    void sub_0cce3f0(void*);
};
struct C_cce3c0 {
    void f_cce3c0(C_cce3c0_2* x1);
    char _0[0x18];
    C_cce3c0_3 m18;
    char _19[0x7];
    C_cce3c0_1* m20;
    unsigned long m28;
};
struct C_cce3c0_4 {
};
struct C_cce3c0_1 {
    void* m0;
    C_cce3c0_4 m8;
};
struct C_cce3c0_2 {
    void* m0;
};
void C_cce3c0::f_cce3c0(C_cce3c0_2* x1) {
    C_cce3c0_1* x8_1 = m20;
    if (x8_1 >= *(__typeof__(x8_1)*)&m28) {
        m18.sub_0cce3f0(x1);
        return;
    }
    void* x9_2 = x1->m0;
    x1->m0 = nullptr;
    x8_1->m0 = x9_2;
    m20 = (C_cce3c0_1*)&m20->m8;
}
}

namespace at_cce610 {
struct C_cce610;
struct C_cce610_2;
struct C_cce610_1;
struct C_cce610 {
    void f_cce610();
    void* m0;
    void* m8;
    void* m10;
};
struct C_cce610_2 {
    void sub_001d3b0();
};
struct C_cce610_1 {
    char _0[0x38];
    C_cce610_2 m38;
};
void C_cce610::f_cce610() {
    void* x21_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x21_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_cce610_1* x20_1 = *(C_cce610_1**)((char*)x8_1 - 8);
        *(C_cce610_1**)((char*)x8_1 - 8) = nullptr;
        if (x20_1) {
            x20_1->m38.sub_001d3b0();
            ::operator delete(x20_1);
            continue;
        }
    } while (1);
    void* x0_3 = m0;
    if (x0_3) {
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_cce690 {
struct C_cce690;
struct C_cce690_1;
struct C_cce690_4;
struct C_cce690_5;
struct C_cce690_2;
struct C_cce690_3;
struct C_cce690 {
    void f_cce690(C_cce690_3* x1, void* x2, void* x3, void* x4);
    char _0[0x40];
    void* m40;
};
struct C_cce690_1 {
    void sub_0ccec50(void*, void*, void*, void*, void*);
    void* m0;
};
struct C_cce690_4 {
};
struct C_cce690_5 {
};
struct C_cce690_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_cce690_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_cce690_5 m60;
    char _61[0x97];
};
struct C_cce690_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_cce690::f_cce690(C_cce690_3* x1, void* x2, void* x3, void* x4) {
    void* at1;
    C_cce690_1 frh;
    C_cce690_2 fr8;
    fr8.sub_0023f80(this, 64);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_0ccec50(x1->m0, x1->m8, x2, x3, x4);
    c2.on = false;
    }
    m40 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_cce750 {
struct C_cce750;
struct C_cce750_4;
struct C_cce750_5;
struct C_cce750_1;
struct C_cce750_2;
struct C_cce750_3;
struct C_cce750 {
    void f_cce750(C_cce750_3* x1, void* x2, void* x3);
    char _0[0x40];
    void* m40;
};
struct C_cce750_4 {
};
struct C_cce750_5 {
};
struct C_cce750_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_cce750_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_cce750_5 m60;
    char _61[0x97];
};
struct C_cce750_2 {
    void sub_0cce800(void*, void*, void*, void*);
    void* m0;
};
struct C_cce750_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_cce750::f_cce750(C_cce750_3* x1, void* x2, void* x3) {
    void* at1;
    C_cce750_1 fr8;
    C_cce750_2 fr0;
    fr8.sub_0023f80(this, 64);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_0cce800(x1->m0, x1->m8, x2, x3);
    c2.on = false;
    }
    m40 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_ccfaa0 {
struct C_ccfaa0_1;
struct C_ccfaa0_2;
struct C_ccfaa0_0;
struct C_ccfaa0_1 {
};
struct C_ccfaa0_2 {
};
struct C_ccfaa0_0 {
    char _0[0x14];
    C_ccfaa0_1 m14;
    char _15[0xb];
    C_ccfaa0_2 m20;
    char _21[0xb];
    float m2c;
    float m30;
    float m34;
};
void sub_0ccfaf0(unsigned, void*);
void sub_0ccfbb0(unsigned, void*);
void f_ccfaa0(unsigned p0, C_ccfaa0_0* x1) {
    unsigned long x0 = p0;
    sub_0ccfaf0((unsigned)x0, &x1->m14);
    sub_0ccfbb0((unsigned)x0, &x1->m20);
    x1->m34 = 1.0f;
    x1->m2c = 1.0f;
    x1->m30 = 1.0f;
}
}

}
// family 0x0cc02b0 _ZN3per9at_cc02b08C_cc02b08f_cc02b0EPv
// family 0x0cc0300 _ZN3per9at_cc03008C_cc03008f_cc0300Ev
// family 0x0cc05a0 _ZN3per9at_cc05a08f_cc05a0EPNS0_10C_cc05a0_3EPvPNS0_10C_cc05a0_4E
// family 0x0cc06c0 _ZN3per9at_cc06c08f_cc06c0EPv
// family 0x0cc08f0 _ZN3per9at_cc08f08C_cc08f08f_cc08f0Ev
// family 0x0cc0a40 _ZN3per9at_cc0a408C_cc0a408f_cc0a40Ej
// family 0x0cc1060 _ZN3per9at_cc10608C_cc10608f_cc1060EPNS0_10C_cc1060_3E
// family 0x0cc1fa0 _ZN3per9at_cc1fa08C_cc1fa08f_cc1fa0Ev
// family 0x0cc2050 _ZN3per9at_cc20508C_cc20508f_cc2050Ev
// family 0x0cc2e80 _ZN3per9at_cc2e808C_cc2e808f_cc2e80Ev
// family 0x0cc37d0 _ZN3per9at_cc37d08C_cc37d08f_cc37d0Ev
// family 0x0cc3ad0 _ZN3per9at_cc3ad08C_cc3ad08f_cc3ad0Ev
// family 0x0cc42b0 _ZN3per9at_cc42b08C_cc42b08f_cc42b0EPNS0_10C_cc42b0_3EPNS0_10C_cc42b0_4E
// family 0x0cc4340 _ZN3per9at_cc43408C_cc43408f_cc4340EPNS0_10C_cc4340_2E
// family 0x0cc5030 _ZN3per9at_cc50308C_cc50308f_cc5030EPNS0_10C_cc5030_4EPvPNS0_10C_cc5030_5E
// family 0x0cc58c0 _ZN3per9at_cc58c08C_cc58c08f_cc58c0EPNS0_10C_cc58c0_2EPNS0_10C_cc58c0_3E
// family 0x0cc60d0 _ZN3per9at_cc60d08C_cc60d08f_cc60d0EPv
// family 0x0cc63e0 _ZN3per9at_cc63e08C_cc63e08f_cc63e0EPNS0_10C_cc63e0_3E
// family 0x0cc66b0 _ZN3per9at_cc66b08C_cc66b08f_cc66b0EPNS0_10C_cc66b0_5E
// family 0x0cc7990 _ZN3per9at_cc79908f_cc7990Ev
// family 0x0cc8690 _ZN3per9at_cc86908C_cc86908f_cc8690Ev
// family 0x0cc86e0 _ZN3per9at_cc86e08C_cc86e08f_cc86e0Ev
// family 0x0cc8fb0 _ZN3per9at_cc8fb08C_cc8fb08f_cc8fb0EPNS0_10C_cc8fb0_2E
// family 0x0cc9050 _ZN3per9at_cc90508f_cc9050Ev
// family 0x0cc90b0 _ZN3per9at_cc90b08f_cc90b0Ev
// family 0x0cc91f0 _ZN3per9at_cc91f08f_cc91f0Ev
// family 0x0cca3d0 _ZN3per9at_cca3d08C_cca3d08f_cca3d0EmPv
// family 0x0ccb990 _ZN3per9at_ccb9908C_ccb9908f_ccb990EPv
// family 0x0ccc900 _ZN3per9at_ccc9008C_ccc9008f_ccc900Ev
// family 0x0ccceb0 _ZN3per9at_ccceb08C_ccceb08f_ccceb0EPvS2_jS2_
// family 0x0ccd330 _ZN3per9at_ccd3308C_ccd3308f_ccd330Ev
// family 0x0cce300 _ZN3per9at_cce3008C_cce3008f_cce300Ev
// family 0x0cce3c0 _ZN3per9at_cce3c08C_cce3c08f_cce3c0EPNS0_10C_cce3c0_2E
// family 0x0cce610 _ZN3per9at_cce6108C_cce6108f_cce610Ev
// family 0x0cce690 _ZN3per9at_cce6908C_cce6908f_cce690EPNS0_10C_cce690_3EPvS4_S4_
// family 0x0cce750 _ZN3per9at_cce7508C_cce7508f_cce750EPNS0_10C_cce750_3EPvS4_
// family 0x0ccfaa0 _ZN3per9at_ccfaa08f_ccfaa0EjPNS0_10C_ccfaa0_0E
