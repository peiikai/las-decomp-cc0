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
#include "actor/steps.h"

namespace per {
namespace at_4727e0 {
struct C_4727e0_3;
struct C_4727e0_2;
struct C_4727e0;
struct C_4727e0_1;
struct C_4727e0_4;
struct C_4727e0_5;
struct C_4727e0_3 {
    void sub_04728d0(unsigned);
};
struct C_4727e0_2 {
};
struct C_4727e0 {
    void sub_0472850();
    void f_4727e0();
    char _0[0x80];
    C_4727e0_1* m80;
    char _88[0x1d8];
    C_4727e0_2 m260;
    char _261[0xd8f];
    C_4727e0_3 mff0;
    char _ff1[0x407];
    C_4727e0_4* m13f8;
    char _1400[0x28];
    C_4727e0_5* m1428;
};
struct C_4727e0_1 {
    void sub_0fb68e0(void*);
};
struct C_4727e0_4 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_4727e0_5 {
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
};
void C_4727e0::f_4727e0() {
    C_4727e0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1428->v24();
    sub_0472850();
    m13f8->v21(1);
    m13f8->m1c4 = 1;
    mff0.sub_04728d0(0);
}
}

namespace at_472e80 {
struct C_472e80_6;
struct C_472e80_7;
struct C_472e80;
struct C_472e80_1;
struct C_472e80_2;
struct C_472e80_3;
struct C_472e80_4;
struct C_472e80_5;
struct C_472e80_6 {
    void sub_04728d0(unsigned);
    void sub_0473010();
};
struct C_472e80_7 {
    void sub_07c5b80(void*);
};
struct C_472e80 {
    void f_472e80();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_472e80_2* m80;
    char _88[0xf68];
    C_472e80_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x392];
    C_472e80_7 m1390;
    char _1391[0xf];
    V4 m13a0;
    char _13b0[0xc];
    unsigned m13bc;
    char _13c0[0x14];
    short m13d4;
    short m13d6;
    char _13d8[0x20];
    void* m13f8;
    char _1400[0x28];
    C_472e80_1* m1428;
};
struct C_472e80_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_472e80_2 {
    void sub_0fb73c0(void*);
};
struct C_472e80_3 {
    V4 m0;
};
struct C_472e80_4 {
    V4 m0;
};
struct C_472e80_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_472e80_5 data_1cc6e80;
void C_472e80::f_472e80() {
    float s8_1;
    C_472e80_1* x0_1;
    unsigned x0_2;
    C_472e80_2* x0_8;
    unsigned char x8_2;
    unsigned x8_4;
    C_472e80_3 fr10;
    C_472e80_4 fr0;
    x0_1 = m1428;
    x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb >= x8_2) {
        goto L472ef8;
    }
n11:;
    x0_2 = x0_1->sub_01310e0(mffd);
    if (mffd == (unsigned char)x0_2) {
        goto L472ef8;
    }
n12:;
    mff0.sub_04728d0(x0_2);
L472ef8:;
    mff0.sub_0473010();
    x8_4 = (unsigned)m13d4;
    if ((int)x8_4 < (int)m13d6) {
        goto L472fa4;
    }
n13:;
    if (m40 >> 31 & 1) {
        goto L472f90;
    }
L472f18:;
    s8_1 = data_1cc6e80.m0;
    m1390.sub_07c5b80(&m1428);
    fr10.m0 = vAdd(m13a0, m1428->mb0);
    put<26, unsigned long, float, float>(&fr0, m13f8, (unsigned long)&fr10, 0.0f, s8_1);
    if (m1428->mdb != 0) {
        goto L472f90;
    }
n15:;
    fr0.m0 = sub_07c58a0(m13bc);
    x0_8 = m80;
    if (!x0_8) {
        goto L472f90;
    }
n16:;
    x0_8->sub_0fb73c0(&fr0);
L472f90:;
    return;
L472fa4:;
    m13d4 = x8_4 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L472f18;
    }
    goto L472f90;
}
}

namespace at_4737c0 {
struct C_4737c0;
struct C_4737c0_1;
struct C_4737c0_2;
struct C_4737c0_3;
struct C_4737c0_4;
struct C_4737c0 {
    void f_4737c0();
    char _0[0x13b0];
    void* m13b0;
    char _13b8[0x8];
    unsigned m13c0;
    char _13c4[0x24];
    C_4737c0_1* m13e8;
    char _13f0[0x18];
    C_4737c0_2* m1408;
    char _1410[0x8];
    C_4737c0_3* m1418;
    char _1420[0xc8];
    void* m14e8;
    Owner* m14f0;
};
struct C_4737c0_1 {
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
struct C_4737c0_2 {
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
struct C_4737c0_3 {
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
struct C_4737c0_4 {
    void* m0;
    Owner* m8;
};
void C_4737c0::f_4737c0() {
    C_4737c0_1* x0_1;
    C_4737c0_2* x0_2;
    C_4737c0_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_4737c0_4 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14e8;
    x8_2 = m14f0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1408;
    m13b0 = nullptr;
    x0_2->v21(1);
    x0_3 = m1418;
    x0_3->v21(1);
    m13c0 = 0;
}
}

namespace at_4738e0 {
struct C_4738e0_2;
struct C_4738e0;
struct C_4738e0_1;
struct C_4738e0_3;
struct C_4738e0_2 {
    void sub_04728d0(unsigned);
};
struct C_4738e0 {
    void f_4738e0();
    char _0[0xff0];
    C_4738e0_2 mff0;
    char _ff1[0x437];
    C_4738e0_3* m1428;
};
struct C_4738e0_1 {
    float m0;
};
struct C_4738e0_3 {
    char _0[0x28c];
    float m28c;
};
extern C_4738e0_1 data_16afb44;
void C_4738e0::f_4738e0() {
    if (!(m1428->m28c <= data_16afb44.m0)) {
        return;
    }
    mff0.sub_04728d0(1);
}
}

namespace at_473910 {
struct C_473910;
struct C_473910_1;
struct C_473910_2;
struct C_473910_3;
struct C_473910 {
    void f_473910();
    char _0[0x13bc];
    unsigned m13bc;
    unsigned m13c0;
    char _13c4[0x24];
    C_473910_1* m13e8;
    char _13f0[0x8];
    C_473910_2* m13f8;
    char _1400[0xd8];
    void* m14d8;
    Owner* m14e0;
};
struct C_473910_1 {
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
struct C_473910_2 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_473910_3 {
    void* m0;
    Owner* m8;
};
void C_473910::f_473910() {
    C_473910_1* x0_1;
    C_473910_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_473910_3 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14d8;
    x8_2 = m14e0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13bc = 0;
    m13c0 = 0;
    x0_2 = m13f8;
    x0_2->v21(0);
    m13f8->m1c4 = 0;
}
}

namespace at_473a20 {
struct C_473a20_1;
struct C_473a20_0;
struct C_473a20_2;
struct C_473a20_3;
struct C_473a20_4;
struct C_473a20_6;
struct C_473a20_5;
struct C_473a20_7;
struct C_473a20_1 {
    void* m0;
    void* m8;
};
struct C_473a20_0 {
    void sub_0fb63e0();
    void sub_0fb6e00(unsigned long);
    char _0[0xb0];
    C_473a20_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_473a20_2 {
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
    virtual void v24();
    virtual float v25();
};
struct C_473a20_3 {
    char _0[0x1500];
    void* m1500;
    void* m1508;
};
struct C_473a20_4 {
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
struct C_473a20_6 {
};
struct C_473a20_5 {
    char _0[0x80];
    C_473a20_0* m80;
    char _88[0xf68];
    C_473a20_6 mff0;
    char _ff1[0x3f7];
    C_473a20_2* m13e8;
    char _13f0[0x18];
    C_473a20_4* m1408;
    char _1410[0x8];
    C_473a20_7* m1418;
    char _1420[0x100];
    unsigned char m1520;
};
struct C_473a20_7 {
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
void sub_04728d0(void*, unsigned);
extern C_473a20_1 data_1cc6e10;
void f_473a20(C_473a20_5* x0) {
    C_473a20_0* x0_3;
    C_473a20_1* x8_4;
    C_473a20_2* x0_1 = x0->m13e8;
    if (x0_1->v23(0) >> 0 & 1) {
        C_473a20_0* x20_1 = x0->m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            }
            x0_3 = x0->m80;
            x8_4 = &x20_1->mb0;
        } else {
            x0_3 = nullptr;
            x8_4 = &data_1cc6e10;
        }
        C_473a20_3* x10_2 = (C_473a20_3*)((char*)x0 + ((unsigned long)x0->m1520 << 4));
        x10_2->m1508 = x8_4->m8;
        x10_2->m1500 = x8_4->m0;
        unsigned long x8_7 = (unsigned long)x0->m1520 ^ 1;
        x0->m1520 = (unsigned)x8_7;
        if (x0_3) {
            x0_3->sub_0fb6e00((unsigned long)((unsigned long)((char*)x0 + (x8_7 << 4)) + 5376));
        }
        sub_04728d0(&x0->mff0, 2);
        return;
    }
    C_473a20_2* x0_5 = x0->m13e8;
    if (!(x0_5->v25() >= 3.0f)) {
        return;
    }
    C_473a20_4* x0_6 = x0->m1408;
    x0_6->v21(0);
    x0->m1418->v21(0);
}
}

namespace at_473b30 {
struct C_473b30;
struct C_473b30_1;
struct C_473b30 {
    void f_473b30();
    char _0[0x13f8];
    C_473b30_1* m13f8;
};
struct C_473b30_1 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
void C_473b30::f_473b30() {
    m13f8->v21(1);
    m13f8->m1c4 = 1;
}
}

namespace at_473b70 {
struct C_473b70;
struct C_473b70_1;
struct C_473b70_2;
struct C_473b70_3;
struct C_473b70_4;
struct C_473b70_5;
struct C_473b70 {
    void f_473b70();
    char _0[0x13e8];
    C_473b70_1* m13e8;
    char _13f0[0x8];
    C_473b70_4* m13f8;
    char _1400[0x8];
    C_473b70_2* m1408;
    char _1410[0x8];
    C_473b70_3* m1418;
    char _1420[0xa8];
    void* m14c8;
    Owner* m14d0;
};
struct C_473b70_1 {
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
struct C_473b70_2 {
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
struct C_473b70_3 {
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
struct C_473b70_4 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_473b70_5 {
    void* m0;
    Owner* m8;
};
void C_473b70::f_473b70() {
    C_473b70_1* x0_1;
    C_473b70_2* x0_2;
    C_473b70_3* x0_3;
    C_473b70_4* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_473b70_5 fr0;
    x0_1 = m13e8;
    fr0.m0 = m14c8;
    x8_2 = m14d0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1408;
    x0_2->v21(0);
    x0_3 = m1418;
    x0_3->v21(0);
    x0_4 = m13f8;
    x0_4->v21(0);
    m13f8->m1c4 = 0;
}
}

namespace at_473ca0 {
struct C_473ca0_1;
struct C_473ca0;
struct C_473ca0_2;
struct C_473ca0_1 {
    void sub_04728d0(unsigned);
};
struct C_473ca0 {
    void f_473ca0();
    char _0[0xff0];
    C_473ca0_1 mff0;
    char _ff1[0x3f7];
    C_473ca0_2* m13e8;
};
struct C_473ca0_2 {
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
void C_473ca0::f_473ca0() {
    if (m13e8->v23(0) >> 0 & 1) {
        mff0.sub_04728d0(3);
        return;
    }
}
}

namespace at_476180 {
struct C_476180;
struct C_476180_1;
struct C_476180_2;
struct C_476180_3;
struct C_476180 {
    void f_476180(unsigned p1, void* x2, void* x3);
    C_476180_1* m0;
    Owner* m8;
};
struct C_476180_1 {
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
    virtual void v38(void*, void*, void*);
};
struct C_476180_2 {
    void sub_046e600() noexcept;
};
struct C_476180_3 {
    unsigned short m0;
    char _2[0x2];
};
void C_476180::f_476180(unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    C_476180_1* x0_3;
    C_476180_2* x19_1;
    unsigned short frc_; C_476180_3& frc = *(C_476180_3*)&frc_;
    frc.m0 = p1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_476180_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        {
        auto c3_ = [&]() INLINE {
            x19_1->sub_046e600();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3->v38(&frc, x2, x3);
        c3.on = false;
        }
    }
    x19_1->sub_046e600();
}
}

namespace at_479760 {
struct C_479760;
struct C_479760_2;
struct C_479760_1;
struct C_479760 {
    void f_479760();
    C_479760_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_479760_2 {
};
struct C_479760_1 {
    char _0[0x48];
    C_479760_2 m48;
};
extern C_479760_1 data_1b8bd98;
void C_479760::f_479760() {
    m40 = nullptr;
    m0 = &data_1b8bd98;
    m8 = &data_1b8bd98.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_47ba40 {
struct C_47ba40_10;
struct C_47ba40_2;
struct C_47ba40;
struct C_47ba40_1;
struct C_47ba40_3;
struct C_47ba40_4;
struct C_47ba40_5;
struct C_47ba40_6;
struct C_47ba40_7;
struct C_47ba40_8;
struct C_47ba40_9;
struct C_47ba40_11;
struct C_47ba40_10 {
    void sub_0479760();
};
struct C_47ba40_2 {
};
struct C_47ba40 {
    void sub_04946e0();
    void f_47ba40();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_47ba40_2 m1000;
    char _1001[0x1f];
    C_47ba40_1* m1020;
    char _1028[0x370];
    Owner* m1398;
    char _13a0[0x8];
    C_47ba40_3* m13a8;
    char _13b0[0x8];
    C_47ba40_4* m13b8;
    char _13c0[0x8];
    C_47ba40_5* m13c8;
    char _13d0[0x8];
    C_47ba40_6* m13d8;
    char _13e0[0x8];
    C_47ba40_7* m13e8;
    char _13f0[0x8];
    C_47ba40_8* m13f8;
    char _1400[0x8];
    C_47ba40_9* m1408;
    char _1410[0x8];
    Owner* m1418;
    char _1420[0x8];
    Owner* m1428;
    char _1430[0x8];
    Owner* m1438;
    char _1440[0x8];
    Owner* m1448;
    char _1450[0x8];
    Owner* m1458;
    char _1460[0x8];
    Owner* m1468;
    char _1470[0x8];
    Owner* m1478;
    char _1480[0x8];
    Owner* m1488;
    C_47ba40_10 m1490;
    char _1491[0x57];
    C_47ba40_11* m14e8;
};
struct C_47ba40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_47ba40_3 {
    void sub_047e610();
};
struct C_47ba40_4 {
    void sub_047e610();
};
struct C_47ba40_5 {
    void sub_047e610();
};
struct C_47ba40_6 {
    void sub_047e610();
};
struct C_47ba40_7 {
    void sub_047e610();
};
struct C_47ba40_8 {
    void sub_047e610();
};
struct C_47ba40_9 {
    void sub_047e610();
};
struct C_47ba40_11 {
    void sub_0479ce0();
};
extern char data_1b52ef0;
extern char data_1b8bc08;
void C_47ba40::f_47ba40() {
    m0 = &data_1b8bc08;
    m14e8->sub_0479ce0();
    m1490.sub_0479760();
    Owner* x20_1 = m1488;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1478;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1468;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1458;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1448;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1438;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1428;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1418;
    if (x20_8) {
        x20_8->__release_shared();
    }
    m1408->sub_047e610();
    m13f8->sub_047e610();
    m13e8->sub_047e610();
    m13d8->sub_047e610();
    m13c8->sub_047e610();
    m13b8->sub_047e610();
    m13a8->sub_047e610();
    Owner* x20_9 = m1398;
    if (x20_9) {
        x20_9->__release_shared();
    }
    C_47ba40_1* x0_10p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_10p) {
        if (x0_10p) {
            x0_10p->v5();
        }
    } else {
        x0_10p->v4();
    }
    sub_04946e0();
}
}

namespace at_47c260 {
struct C_47c260;
struct C_47c260_1;
struct C_47c260_2;
struct C_47c260_3;
struct C_47c260_4;
struct C_47c260_5;
struct C_47c260_6;
struct C_47c260_7;
struct C_47c260_8;
struct C_47c260_9;
struct C_47c260 {
    void sub_001de40();
    void f_47c260();
    char _0[0x13a0];
    void* m13a0;
    C_47c260_2* m13a8;
    void* m13b0;
    C_47c260_3* m13b8;
    void* m13c0;
    C_47c260_4* m13c8;
    void* m13d0;
    C_47c260_5* m13d8;
    void* m13e0;
    C_47c260_6* m13e8;
    void* m13f0;
    C_47c260_7* m13f8;
    void* m1400;
    C_47c260_8* m1408;
    void* m1410;
    Owner* m1418;
    void* m1420;
    Owner* m1428;
    void* m1430;
    Owner* m1438;
    void* m1440;
    Owner* m1448;
    void* m1450;
    Owner* m1458;
    void* m1460;
    Owner* m1468;
    char _1470[0x10];
    void* m1480;
    Owner* m1488;
    char _1490[0x50];
    C_47c260_1* m14e0;
    C_47c260_9* m14e8;
};
struct C_47c260_1 {
    void sub_047e2c0();
};
struct C_47c260_2 {
    void sub_047e610();
};
struct C_47c260_3 {
    void sub_047e610();
};
struct C_47c260_4 {
    void sub_047e610();
};
struct C_47c260_5 {
    void sub_047e610();
};
struct C_47c260_6 {
    void sub_047e610();
};
struct C_47c260_7 {
    void sub_047e610();
};
struct C_47c260_8 {
    void sub_047e610();
};
struct C_47c260_9 {
    void sub_0479ce0();
};
void sub_0479ce0(void*);
void sub_047e610(void*);
LOCAL void C_47c260::f_47c260() {
    C_47c260_1* x0_1 = m14e0;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_047e2c0(); }();
    }
    m13a0 = nullptr;
    C_47c260_2* x0_2 = m13a8;
    m13a8 = nullptr;
    x0_2->sub_047e610();
    m13b0 = nullptr;
    C_47c260_3* x0_3 = m13b8;
    m13b8 = nullptr;
    x0_3->sub_047e610();
    m13c0 = nullptr;
    C_47c260_4* x0_4 = m13c8;
    m13c8 = nullptr;
    x0_4->sub_047e610();
    m13d0 = nullptr;
    C_47c260_5* x0_5 = m13d8;
    m13d8 = nullptr;
    x0_5->sub_047e610();
    m13e0 = nullptr;
    C_47c260_6* x0_6 = m13e8;
    m13e8 = nullptr;
    x0_6->sub_047e610();
    m13f0 = nullptr;
    C_47c260_7* x0_7 = m13f8;
    m13f8 = nullptr;
    x0_7->sub_047e610();
    m1400 = nullptr;
    C_47c260_8* x0_8 = m1408;
    m1408 = nullptr;
    x0_8->sub_047e610();
    sub_047e610(nullptr);
    m1410 = nullptr;
    Owner* x20_1 = m1418;
    m1418 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1420 = nullptr;
    Owner* x20_2 = m1428;
    m1428 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1430 = nullptr;
    Owner* x20_3 = m1438;
    m1438 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m1440 = nullptr;
    Owner* x20_4 = m1448;
    m1448 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m1450 = nullptr;
    Owner* x20_5 = m1458;
    m1458 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    m1460 = nullptr;
    Owner* x20_6 = m1468;
    m1468 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    m1480 = nullptr;
    Owner* x20_7 = m1488;
    m1488 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    m14e0 = nullptr;
    C_47c260_9* x0_10 = m14e8;
    m14e8 = nullptr;
    x0_10->sub_0479ce0();
    sub_0479ce0(nullptr);
    sub_001de40();
}
}

namespace at_47c9e0 {
struct C_47c9e0_3;
struct C_47c9e0;
struct C_47c9e0_1;
struct C_47c9e0_2;
struct C_47c9e0_4;
struct C_47c9e0_3 {
};
struct C_47c9e0 {
    void f_47c9e0();
    char _0[0x80];
    C_47c9e0_1* m80;
    C_47c9e0_2* m88;
    char _90[0x1d0];
    C_47c9e0_3 m260;
    char _261[0x121f];
    C_47c9e0_4* m1480;
};
struct C_47c9e0_1 {
    void sub_0fb68e0(void*);
};
struct C_47c9e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_47c9e0_4 {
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
};
void C_47c9e0::f_47c9e0() {
    C_47c9e0_1* x0_2;
    C_47c9e0_2* x20_1;
    C_47c9e0_1* x21_1;
    m1480->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L47ca34;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L47ca54;
    }
L47ca34:;
    if (!x21_1) {
        goto L47ca70;
    }
L47ca38:;
    x0_2 = m80;
    if (!x0_2) {
        goto L47ca70;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
    return;
L47ca54:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L47ca38;
    }
L47ca70:;
}
}

namespace at_47ce00 {
struct C_47ce00;
struct C_47ce00_1;
struct C_47ce00 {
    unsigned long sub_047d200(void*, void*);
    unsigned long f_47ce00(void* x1, void* x2);
    char _0[0x1480];
    C_47ce00_1* m1480;
};
struct C_47ce00_1 {
    char _0[0xc0];
    void* mc0;
};
unsigned long C_47ce00::f_47ce00(void* x1, void* x2) {
    void* undef;
    m1480->mc0 = nullptr;
    return sub_047d200(undef, x2) & 65535;
}
}

}
// family 0x04727e0 _ZN3per9at_4727e08C_4727e08f_4727e0Ev
// family 0x0472e80 _ZN3per9at_472e808C_472e808f_472e80Ev
// family 0x04737c0 _ZN3per9at_4737c08C_4737c08f_4737c0Ev
// family 0x04738e0 _ZN3per9at_4738e08C_4738e08f_4738e0Ev
// family 0x0473910 _ZN3per9at_4739108C_4739108f_473910Ev
// family 0x0473a20 _ZN3per9at_473a208f_473a20EPNS0_10C_473a20_5E
// family 0x0473b30 _ZN3per9at_473b308C_473b308f_473b30Ev
// family 0x0473b70 _ZN3per9at_473b708C_473b708f_473b70Ev
// family 0x0473ca0 _ZN3per9at_473ca08C_473ca08f_473ca0Ev
// family 0x0476180 _ZN3per9at_4761808C_4761808f_476180EjPvS2_
// family 0x0479760 _ZN3per9at_4797608C_4797608f_479760Ev
// family 0x047ba40 _ZN3per9at_47ba408C_47ba408f_47ba40Ev
// family 0x047c260 _ZN3per9at_47c2608C_47c2608f_47c260Ev
// family 0x047c9e0 _ZN3per9at_47c9e08C_47c9e08f_47c9e0Ev
// family 0x047ce00 _ZN3per9at_47ce008C_47ce008f_47ce00EPvS2_
