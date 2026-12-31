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

namespace per {
namespace at_cb0360 {
struct C_cb0360;
struct C_cb0360_1;
struct C_cb0360_2;
struct C_cb0360_3;
struct C_cb0360 {
    void f_cb0360(C_cb0360_3* x1);
    char _0[0x8];
    C_cb0360_1* m8;
};
struct C_cb0360_1 {
    void* m0;
    C_cb0360_2* m8;
};
struct C_cb0360_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_cb0360_3 {
    void* m0;
    C_cb0360_2* m8;
};
void C_cb0360::f_cb0360(C_cb0360_3* x1) {
    C_cb0360_1* x8_1 = m8;
    void* x10_1 = x1->m0;
    C_cb0360_2* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    C_cb0360_2* x19_1 = x8_1->m8;
    x8_1->m0 = x10_1;
    x8_1->m8 = x9_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_cb03e0 {
struct C_cb03e0;
struct C_cb03e0_1;
struct C_cb03e0_2;
struct C_cb03e0_3;
struct C_cb03e0 {
    void f_cb03e0();
    char _0[0x3c0];
    C_cb03e0_1* m3c0;
    char _3c8[0x88];
    void* m450;
    Owner* m458;
    char _460[0x18];
    C_cb03e0_3* m478;
};
struct C_cb03e0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_cb03e0_2 {
    void* m0;
    Owner* m8;
};
struct C_cb03e0_3 {
    char _0[0x60];
    float m60;
};
void C_cb03e0::f_cb03e0() {
    C_cb03e0_1* x0_1;
    Owner* x19_1;
    Owner* x9_2;
    C_cb03e0_2 fr0;
    x0_1 = m3c0;
    fr0.m0 = m450;
    x9_2 = m458;
    fr0.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, m478->m60, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_cb06c0 {
struct C_cb06c0_1;
struct C_cb06c0;
struct C_cb06c0_2;
struct C_cb06c0_1 {
    void sub_0cb0000(unsigned);
};
struct C_cb06c0 {
    void f_cb06c0();
    char _0[0x2b0];
    C_cb06c0_1 m2b0;
    char _2b1[0x10f];
    C_cb06c0_2* m3c0;
};
struct C_cb06c0_2 {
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
void C_cb06c0::f_cb06c0() {
    if (!(m3c0->v23(0) >> 0 & 1)) {
        return;
    }
    m2b0.sub_0cb0000(0);
}
}

namespace at_cb08b0 {
struct Own;
struct C_cb08b0 {
    void f_cb08b0();
    void* m0;
};
void sub_0cb09d0(unsigned long);
void C_cb08b0::f_cb08b0() {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x20_2 = (unsigned long)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        sub_0cb09d0(x20_2);
    }
}
}

namespace at_cb15a0 {
struct Own;
struct C_cb15a0;
struct C_cb15a0_1;
struct C_cb15a0_2;
struct C_cb15a0_3;
struct C_cb15a0 {
    C_cb15a0_3* sub_0022780(void*);
    void f_cb15a0();
    char _0[0x100];
    void* m100;
    void* m108;
};
struct C_cb15a0_1 {
    void sub_0cb16c0(void*);
    C_cb15a0_2* m0;
    Owner* m8;
};
struct C_cb15a0_2 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x5aa];
    unsigned char m15a8;
    unsigned char m15a9;
};
struct C_cb15a0_3 {
    void* m0;
};
void C_cb15a0::f_cb15a0() {
    void* t2 = m100;
    if (m108 != t2) {
        C_cb15a0_1 fr0;
        fr0.sub_0cb16c0(sub_0022780(nullptr)->m0);
        C_cb15a0_2* x8_2 = fr0.m0;
        Owner* x19_1 = fr0.m8;
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x19_1))) {
            C_cb15a0_2* x8_5 = fr0.m0;
            if (x8_5->m15a8 != 0 && x8_5->mffd == 2) {
                x8_5->m15a9 = 1;
            }
        }
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_cb18b0 {
struct C_cb18b0_0;
struct C_cb18b0_1;
struct C_cb18b0_0 {
    char _0[0x40];
    C_cb18b0_1* m40;
};
struct C_cb18b0_1 {
    char _0[0xd];
    unsigned char md;
};
unsigned long f_cb18b0(void* x0, C_cb18b0_0* x1) {
    unsigned long x8_2 = x1->m40->md;
    if ((unsigned)x8_2 <= 20 && (1 << (unsigned)x8_2 & 1050626) != 0) {
        return 0;
    }
    return 3;
}
}

namespace at_cb2900 {
struct C_cb2900;
struct C_cb2900_1;
struct C_cb2900_2;
struct C_cb2900_3;
struct C_cb2900_4;
struct C_cb2900_5;
struct C_cb2900 {
    V4 f_cb2900(C_cb2900_1* x1, C_cb2900_2* x2, C_cb2900_3* x3, C_cb2900_4* x4);
    char _0[0x8];
    C_cb2900_5* m8;
};
struct C_cb2900_1 {
    V4 sub_0899f40(unsigned, unsigned, unsigned);
};
struct C_cb2900_2 {
    unsigned char m0;
};
struct C_cb2900_3 {
    unsigned m0;
};
struct C_cb2900_4 {
    unsigned m0;
};
struct C_cb2900_5 {
    float m0;
};
V4 C_cb2900::f_cb2900(C_cb2900_1* x1, C_cb2900_2* x2, C_cb2900_3* x3, C_cb2900_4* x4) {
    unsigned x8_1 = x3->m0;
    unsigned x3_1 = x4->m0;
    unsigned x1_1 = x2->m0;
    V4 q0_1 = x1->sub_0899f40(x1_1, x8_1, x3_1);
    return vAdd(q0_1, vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m8->m0));
}
}

namespace at_cb4ca0 {
struct C_cb4ca0_2;
struct C_cb4ca0;
struct C_cb4ca0_1;
struct C_cb4ca0_2 {
};
struct C_cb4ca0 {
    void f_cb4ca0();
    char _0[0x80];
    C_cb4ca0_1* m80;
    char _88[0x1d8];
    C_cb4ca0_2 m260;
};
struct C_cb4ca0_1 {
    void sub_0fb68e0(void*);
};
void C_cb4ca0::f_cb4ca0() {
    C_cb4ca0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
        return;
    }
}
}

namespace at_cb6ad0 {
struct C_cb6ad0_1;
struct C_cb6ad0;
struct C_cb6ad0_1 {
    void sub_0fd4470();
};
struct C_cb6ad0 {
    void sub_001de40() noexcept;
    void f_cb6ad0() noexcept;
    char _0[0x410];
    C_cb6ad0_1 m410;
};
void C_cb6ad0::f_cb6ad0() noexcept {
    m410.sub_0fd4470();
    sub_001de40();
}
}

namespace at_cb6d60 {
struct C_cb6d60_1;
struct C_cb6d60;
struct C_cb6d60_2;
struct C_cb6d60_1 {
    void sub_0cb6da0(unsigned);
};
struct C_cb6d60 {
    void sub_0cb6de0();
    void f_cb6d60();
    char _0[0x2b0];
    C_cb6d60_1 m2b0;
    char _2b1[0x127];
    C_cb6d60_2* m3d8;
    char _3e0[0x191];
    unsigned char m571;
};
struct C_cb6d60_2 {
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
};
void C_cb6d60::f_cb6d60() {
    m571 = 0;
    m2b0.sub_0cb6da0(1);
    m3d8->v35();
    sub_0cb6de0();
}
}

namespace at_cb6de0 {
struct C_cb6de0_2;
struct C_cb6de0;
struct C_cb6de0_1;
struct C_cb6de0_3;
struct C_cb6de0_2 {
    C_cb6de0_3* sub_0fd3c10();
};
struct C_cb6de0 {
    void f_cb6de0();
    char _0[0x264];
    float m264;
    char _268[0x180];
    C_cb6de0_1* m3e8;
    char _3f0[0x20];
    C_cb6de0_2 m410;
};
struct C_cb6de0_1 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
struct C_cb6de0_3 {
    char _0[0x4];
    float m4;
};
LOCAL void C_cb6de0::f_cb6de0() {
    float s0_1 = m410.sub_0fd3c10()->m4;
    C_cb6de0_1* x0_3 = m3e8;
    x0_3->m80 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s0_1 - m264 + -0.42500001192092896f), 0, 4, 2, 3);
    x0_3->sub_0fb6b70();
}
}

namespace at_cb7740 {
struct C_cb7740 {
    void sub_0cb7cf0();
    void sub_0cb7d40(unsigned);
    void f_cb7740();
    char _0[0x570];
    unsigned char m570;
};
void C_cb7740::f_cb7740() {
    sub_0cb7cf0();
    if (m570 != 0) {
        sub_0cb7d40(0);
        return;
    }
    sub_0cb7d40(2);
}
}

namespace at_cb7780 {
struct C_cb7780_1;
struct C_cb7780;
struct C_cb7780_1 {
    void sub_0cb6da0(unsigned);
};
struct C_cb7780 {
    unsigned sub_0cb7f60();
    void f_cb7780();
    char _0[0x2b0];
    C_cb7780_1 m2b0;
};
void C_cb7780::f_cb7780() {
    if (sub_0cb7f60() >> 0 & 1) {
        m2b0.sub_0cb6da0(1);
        return;
    }
}
}

namespace at_cb7810 {
struct C_cb7810_1;
struct C_cb7810;
struct C_cb7810_2;
struct C_cb7810_1 {
    void sub_0cb6da0(unsigned);
};
struct C_cb7810 {
    void f_cb7810();
    char _0[0x2b0];
    C_cb7810_1 m2b0;
    char _2b1[0x10f];
    unsigned char m3c0;
    char _3c1[0x17];
    C_cb7810_2* m3d8;
};
struct C_cb7810_2 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_cb7810::f_cb7810() {
    if (m3c0 == 4 || m3d8->v20() >> 0 & 1 || m3d8->v23(0) >> 0 & 1) {
        m2b0.sub_0cb6da0(0);
        return;
    }
}
}

namespace at_cb7cf0 {
struct C_cb7cf0 {
    void f_cb7cf0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x4ce];
    unsigned char m570;
};
unsigned sub_0cb7ed0();
void C_cb7cf0::f_cb7cf0() {
    unsigned x0_1;
    unsigned x8_1;
    unsigned x8_3;
    x0_1 = sub_0cb7ed0();
    x8_1 = ma0;
    if (x8_1 == 426) {
        goto Lcb7d24;
    }
n1:;
    if (x8_1 != 427) {
        goto Lcb7d2c;
    }
n2:;
    x8_3 = ~x0_1 & 1;
    goto Lcb7d28;
Lcb7d24:;
    x8_3 = x0_1 & 1;
Lcb7d28:;
    m570 = x8_3;
Lcb7d2c:;
}
}

namespace at_cb7f60 {
struct C_cb7f60 {
    unsigned f_cb7f60();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x4ce];
    unsigned char m570;
};
unsigned sub_0cb7ed0();
unsigned C_cb7f60::f_cb7f60() {
    unsigned x0_1;
    unsigned x0_2;
    unsigned x8_1;
    unsigned x8_2;
    x0_1 = sub_0cb7ed0();
    x8_1 = ma0;
    if (x8_1 == 426) {
        goto Lcb7f9c;
    }
n1:;
    if (x8_1 != 427) {
        goto Lcb7fa8;
    }
n2:;
    x8_2 = m570;
    if (!(x0_1 >> 0 & 1)) {
        goto Lcb7fa4;
    }
Lcb7f90:;
    if (x8_2 == 0) {
        goto Lcb7fa8;
    }
Lcb7f94:;
    x0_2 = 1;
    goto Lcb7fac;
Lcb7f9c:;
    x8_2 = m570;
    if (!(x0_1 >> 0 & 1)) {
        goto Lcb7f90;
    }
Lcb7fa4:;
    if (x8_2 == 0) {
        goto Lcb7f94;
    }
Lcb7fa8:;
    x0_2 = 0;
Lcb7fac:;
    return x0_2;
}
}

namespace at_cb8ac0 {
struct C_cb8ac0_0;
struct C_cb8ac0_1;
struct C_cb8ac0_2;
struct C_cb8ac0_3;
struct C_cb8ac0_4;
struct C_cb8ac0_5;
struct C_cb8ac0_0 {
    char _0[0x58];
    void* m58;
};
struct C_cb8ac0_1 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_cb8ac0_2 {
    void* m0;
    Owner* m8;
};
struct C_cb8ac0_3 {
    void* m0;
    Owner* m8;
};
struct C_cb8ac0_4 {
    void* m0;
    unsigned long m8;
};
struct C_cb8ac0_5 {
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
    void* m8;
    void* m10;
    char _18[0x290];
    C_cb8ac0_1* m2a8;
    char _2b0[0x40];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0x1c];
    C_cb8ac0_0* m318;
};
void sub_076beb0(void*);
void sub_0cb9040(void*, void*, void*);
void sub_0cb9400(void*, void*);
void sub_0cb98c0(void*);
void sub_0cc5190(void*, unsigned);
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16d45e3;
extern char data_16dc7b9;
void f_cb8ac0(C_cb8ac0_5* x0) {
    void* x0_6;
    void* x0_7;
    Owner* x19_1;
    C_cb8ac0_0* x21_1;
    Owner* x21_2;
    C_cb8ac0_1* x8_3;
    C_cb8ac0_2 fr20;
    C_cb8ac0_3 fr10;
    C_cb8ac0_4 fr0;
    sub_0cb9040(&fr20, x0->m8, x0->m10);
    x19_1 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    sub_076beb0(x19_1);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0cc5190(x0, 1);
    sub_0cb9400(x0, &fr10);
    sub_0cb98c0(x0);
    cw.on = false;
    x8_3 = x0->m2a8;
    x0->m2f0 = 0;
    x0->m2f4 = x8_3->m24;
    x21_1 = x0->m318;
    x0->m2f8 = x8_3->m28;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    x0_6 = x21_1->m58;
    if (x0_6) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        {
        auto c12_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_weak();
            }
        };
        Guard<decltype(c12_)> c12{c12_, true};
        sub_10d4ee0(x0_6, &fr20, &fr0);
        x0_7 = x21_1->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        sub_10d4410(x0_7, &fr20, &fr0);
        c12.on = false;
        }
    }
    cw.on = true;
    put<21>(&fr20, x0);
    cw.on = false;
    x21_2 = fr20.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    cw.on = true;
    x0->v18();
    cw.on = false;
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_cb8c40 {
struct C_cb8c40;
struct C_cb8c40_1;
struct C_cb8c40 {
    void sub_001de40();
    void f_cb8c40();
    char _0[0x308];
    void* m308;
    C_cb8c40_1* m310;
    void* m318;
    Owner* m320;
};
struct C_cb8c40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_cb8c40::f_cb8c40() {
    sub_001de40();
    Owner* x20_1 = m320;
    m318 = nullptr;
    m320 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_cb8c40_1* x20_2 = m310;
    m308 = nullptr;
    m310 = nullptr;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_cb9b30 {
struct C_cb9b30_0;
struct C_cb9b30_1;
struct C_cb9b30_2;
struct C_cb9b30_3;
struct C_cb9b30_4;
struct C_cb9b30_0 {
    char _0[0x305];
    unsigned char m305;
};
struct C_cb9b30_1 {
    unsigned m0;
};
struct C_cb9b30_2 {
    C_cb9b30_0* m0;
    Owner* m8;
};
struct C_cb9b30_3 {
    char _0[0x40];
    C_cb9b30_4* m40;
};
struct C_cb9b30_4 {
    char _0[0xd];
    unsigned char md;
};
void sub_002bb80(void*, void*);
void sub_076beb0(void*) noexcept;
void sub_0cb8f70(void*);
void sub_0cb9c50(void*);
void f_cb9b30(C_cb9b30_2* x0, C_cb9b30_3* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_cb9b30_0* x20_2;
    unsigned frc_; C_cb9b30_1& frc = *(C_cb9b30_1*)&frc_;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_076beb0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        if ((x1->m40->md | 1) == 3) {
            cw.on = true;
            sub_0cb9c50(x20_2);
            cw.on = false;
        } else {
            x20_2->m305 = 1;
            cw.on = true;
            sub_0cb8f70(x20_2);
            cw.on = false;
        }
        frc.m0 = 1;
        {
        auto c12_ = [&]() INLINE {
            sub_076beb0(x19_1);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        sub_002bb80(x20_2, &frc);
        c12.on = false;
        }
    }
    cw.on = true;
    sub_076beb0(x19_1);
    cw.on = false;
}
}

namespace at_cbc6b0 {
struct C_cbc6b0_2;
struct C_cbc6b0;
struct C_cbc6b0_1;
struct C_cbc6b0_3;
struct C_cbc6b0_2 {
    void sub_0cbc200(unsigned);
};
struct C_cbc6b0 {
    void sub_0cbceb0();
    void f_cbc6b0();
    char _0[0x2f0];
    C_cbc6b0_2 m2f0;
    char _2f1[0x10f];
    unsigned m400;
};
struct C_cbc6b0_1 {
    C_cbc6b0_3* m0;
};
struct C_cbc6b0_3 {
    char _0[0xb8];
    unsigned long mb8;
};
extern __attribute__((aligned(8))) C_cbc6b0_1 data_1cc1368;
void C_cbc6b0::f_cbc6b0() {
    sub_0cbceb0();
    unsigned long x8_1 = m400;
    if (x8_1 >> 31 & 1 || (data_1cc1368.m0->mb8 & (unsigned long)(1ul << x8_1)) == 0) {
        return;
    }
    m2f0.sub_0cbc200(1);
}
}

namespace at_cbcd30 {
struct C_cbcd30;
struct C_cbcd30_7;
struct C_cbcd30_1;
struct C_cbcd30_2;
struct C_cbcd30_3;
struct C_cbcd30_4;
struct C_cbcd30_5;
struct C_cbcd30_6;
struct C_cbcd30 {
    void f_cbcd30();
    char _0[0x80];
    C_cbcd30_1* m80;
};
struct C_cbcd30_7 {
};
struct C_cbcd30_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_cbcd30_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_cbcd30_2 {
    void sub_08e8bf0(void*);
};
struct C_cbcd30_3 {
    char _0[0x208];
    C_cbcd30_4* m208;
};
struct C_cbcd30_4 {
    char _0[0x228];
    C_cbcd30_2* m228;
};
struct C_cbcd30_5 {
    void sub_001b730(void*);
    C_cbcd30_3* m0;
    Owner* m8;
};
struct C_cbcd30_6 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_cbcd30::f_cbcd30() {
    C_cbcd30_1* x19_2;
    Owner* x19_3;
    void* x1_2;
    C_cbcd30_2* x20_2;
    C_cbcd30_3* x8_2;
    C_cbcd30_4* x8_3;
    C_cbcd30_5 fr0;
    fr0.sub_001b730(((C_cbcd30_6*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr0.m0;
    if (x8_2) {
        x8_3 = x8_2->m208;
        if (x8_3) {
            x20_2 = x8_3->m228;
            if (x20_2) {
                x19_2 = m80;
                if (x19_2) {
                    if (x19_2->me0 != 0) {
                        [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
                    }
                    x1_2 = &x19_2->mb0;
                } else {
                    x1_2 = &data_1cc6e10;
                }
                {
                auto c11_ = [&]() INLINE {
                    Owner* x20_3e = fr0.m8;
                    if (x20_3e) {
                        x20_3e->__release_shared();
                    }
                };
                Guard<decltype(c11_)> c11{c11_, true};
                x20_2->sub_08e8bf0(x1_2);
                c11.on = false;
                }
            }
        }
    }
    x19_3 = fr0.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_cbd100 {
struct C_cbd100;
struct C_cbd100_1;
struct C_cbd100 {
    void f_cbd100();
    char _0[0x8];
    C_cbd100_1* m8;
};
struct C_cbd100_1 {
    char _0[0x404];
    unsigned char m404;
};
void C_cbd100::f_cbd100() {
    m8->m404 = 0;
}
}

namespace at_cbd1a0 {
struct C_cbd1a0;
struct C_cbd1a0_1;
struct C_cbd1a0 {
    void f_cbd1a0();
    char _0[0x8];
    C_cbd1a0_1* m8;
};
struct C_cbd1a0_1 {
    char _0[0x404];
    unsigned char m404;
};
void C_cbd1a0::f_cbd1a0() {
    m8->m404 = 1;
}
}

namespace at_cbd250 {
struct C_cbd250;
struct C_cbd250_1;
struct C_cbd250 {
    void f_cbd250(void* x1);
    char _0[0x405];
    unsigned char m405;
};
struct C_cbd250_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_cbd250::f_cbd250(void* x1) {
    C_cbd250_1 fr0;
    fr0.sub_003ed00(x1);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m405 = 0;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_cbd3e0 {
struct C_cbd3e0;
struct C_cbd3e0_1;
struct C_cbd3e0 {
    void f_cbd3e0(void* x1);
    char _0[0x404];
    unsigned char m404;
    unsigned char m405;
};
struct C_cbd3e0_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_cbd3e0::f_cbd3e0(void* x1) {
    if (m404 != 0) {
        return;
    }
    C_cbd3e0_1 fr0;
    fr0.sub_003ed00(x1);
    void* x8_2 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        m405 = 1;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_cbf860 {
struct C_cbf860;
struct C_cbf860_1;
struct C_cbf860_2;
struct C_cbf860 {
    void sub_0943e90(void*, void*, void*);
    void f_cbf860(void* x1);
    void* m0;
    char _8[0x2d8];
    unsigned char m2e0;
};
struct C_cbf860_1 {
    void* m0;
    unsigned long m8;
};
struct C_cbf860_2 {
    void* m0;
    void* m8;
};
extern char data_16b87d4;
extern char data_1c13aa0;
void C_cbf860::f_cbf860(void* x1) {
    C_cbf860_1 fr10;
    C_cbf860_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16b87d4;
    fr10.m8 = 15;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c13aa0;
    m2e0 = 0;
}
}

namespace at_cbfd60 {
struct C_cbfd60;
struct C_cbfd60_1;
struct C_cbfd60_2;
struct C_cbfd60 {
    C_cbfd60_1 f_cbfd60(unsigned long x1, void* x2, void* x3);
    char _0[0x2e0];
    unsigned char m2e0;
};
struct C_cbfd60_1 {
    C_cbfd60_1() {}
    C_cbfd60_1(const C_cbfd60_1&);
    void* m0;
    Owner* m8;
};
struct C_cbfd60_2 {
    void sub_0cc0a40(unsigned);
    void* m0;
    Owner* m8;
};
void sub_094b0c0();
void lib_placed_sub_094b0c0(void*, void*, unsigned, void*, void*) __asm__("placed:sub_094b0c0");
C_cbfd60_1 C_cbfd60::f_cbfd60(unsigned long x1, void* x2, void* x3) {
    Owner* x21_1;
    Owner* x21_2;
    void* x8_1;
    C_cbfd60_1 result;
    C_cbfd60_2 fr0;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned, unsigned long, unsigned long))sub_094b0c0)((unsigned long)this, (unsigned)x1, (unsigned long)x2, (unsigned long)x3));
    x8_1 = result.m0;
    x21_1 = result.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        x21_2 = result.m8;
        fr0.m0 = result.m0;
        fr0.m8 = x21_2;
        if (x21_2) {
            x21_2->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            if (x21_2) {
                x21_2->__release_shared();
            }
            Owner* x19_2e = result.m8;
            if (x19_2e) {
                x19_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        fr0.sub_0cc0a40(m2e0);
        c4.on = false;
        }
        if (x21_2) {
            x21_2->__release_shared();
        }
    }
    return result;
}
}

}
// family 0x0cb0360 _ZN3per9at_cb03608C_cb03608f_cb0360EPNS0_10C_cb0360_3E
// family 0x0cb03e0 _ZN3per9at_cb03e08C_cb03e08f_cb03e0Ev
// family 0x0cb06c0 _ZN3per9at_cb06c08C_cb06c08f_cb06c0Ev
// family 0x0cb08b0 _ZN3per9at_cb08b08C_cb08b08f_cb08b0Ev
// family 0x0cb15a0 _ZN3per9at_cb15a08C_cb15a08f_cb15a0Ev
// family 0x0cb18b0 _ZN3per9at_cb18b08f_cb18b0EPvPNS0_10C_cb18b0_0E
// family 0x0cb2900 _ZN3per9at_cb29008C_cb29008f_cb2900EPNS0_10C_cb2900_1EPNS0_10C_cb2900_2EPNS0_10C_cb2900_3EPNS0_10C_cb2900_4E
// family 0x0cb4ca0 _ZN3per9at_cb4ca08C_cb4ca08f_cb4ca0Ev
// family 0x0cb6ad0 _ZN3per9at_cb6ad08C_cb6ad08f_cb6ad0Ev
// family 0x0cb6d60 _ZN3per9at_cb6d608C_cb6d608f_cb6d60Ev
// family 0x0cb6de0 _ZN3per9at_cb6de08C_cb6de08f_cb6de0Ev
// family 0x0cb7740 _ZN3per9at_cb77408C_cb77408f_cb7740Ev
// family 0x0cb7780 _ZN3per9at_cb77808C_cb77808f_cb7780Ev
// family 0x0cb7810 _ZN3per9at_cb78108C_cb78108f_cb7810Ev
// family 0x0cb7cf0 _ZN3per9at_cb7cf08C_cb7cf08f_cb7cf0Ev
// family 0x0cb7f60 _ZN3per9at_cb7f608C_cb7f608f_cb7f60Ev
// family 0x0cb8ac0 _ZN3per9at_cb8ac08f_cb8ac0EPNS0_10C_cb8ac0_5E
// family 0x0cb8c40 _ZN3per9at_cb8c408C_cb8c408f_cb8c40Ev
// family 0x0cb9b30 _ZN3per9at_cb9b308f_cb9b30EPNS0_10C_cb9b30_2EPNS0_10C_cb9b30_3E
// family 0x0cbc6b0 _ZN3per9at_cbc6b08C_cbc6b08f_cbc6b0Ev
// family 0x0cbcd30 _ZN3per9at_cbcd308C_cbcd308f_cbcd30Ev
// family 0x0cbd100 _ZN3per9at_cbd1008C_cbd1008f_cbd100Ev
// family 0x0cbd1a0 _ZN3per9at_cbd1a08C_cbd1a08f_cbd1a0Ev
// family 0x0cbd250 _ZN3per9at_cbd2508C_cbd2508f_cbd250EPv
// family 0x0cbd3e0 _ZN3per9at_cbd3e08C_cbd3e08f_cbd3e0EPv
// family 0x0cbf860 _ZN3per9at_cbf8608C_cbf8608f_cbf860EPv
// family 0x0cbfd60 _ZN3per9at_cbfd608C_cbfd608f_cbfd60EmPvS2_
