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
#include "actor/length.h"

namespace per {
namespace at_340410 {
struct C_340410_0;
struct C_340410_1;
struct C_340410_2;
struct C_340410_0 {
    char _0[0x13e0];
    C_340410_1* m13e0;
};
struct C_340410_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_340410_2 {
    C_340410_0* m0;
    Owner* m8;
};
void sub_03306c0(void*);
LOCAL void f_340410(C_340410_2* x0, bool p1) {
    Owner* x19_1;
    C_340410_0* x21_2;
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
        C_340410_1* x0_3 = x21_2->m13e0;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    sub_03306c0(x19_1);
}
}

namespace at_3466a0 {
struct C_3466a0_3;
struct C_3466a0;
struct C_3466a0_1;
struct C_3466a0_2;
struct C_3466a0_3 {
    void sub_03362f0(unsigned);
};
struct C_3466a0 {
    void sub_0346ca0();
    void f_3466a0();
    char _0[0xff0];
    C_3466a0_3 mff0;
    char _ff1[0x3ff];
    C_3466a0_1* m13f0;
    char _13f8[0x28];
    void* m1420;
    Owner* m1428;
    char _1430[0x218];
    unsigned char m1648;
};
struct C_3466a0_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_3466a0_2 {
    void* m0;
    Owner* m8;
};
void C_3466a0::f_3466a0() {
    C_3466a0_1* x0_1;
    C_3466a0_1* x0_4;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_6;
    C_3466a0_2 fr0;
    sub_0346ca0();
    x0_1 = m13f0;
    x1_1 = m1420;
    if (!(x0_1->v19(x1_1) >> 0 & 1) && m1648 == 0) {
        x0_4 = m13f0;
        fr0.m0 = m1420;
        x8_6 = m1428;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        c3.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    mff0.sub_03362f0(2);
}
}

namespace at_346950 {
struct C_346950;
struct C_346950_1;
struct C_346950_2;
struct C_346950 {
    void f_346950();
    char _0[0x14e0];
    C_346950_1* m14e0;
    char _14e8[0x8];
    void* m14f0;
    Owner* m14f8;
    char _1500[0x74];
    unsigned m1574;
    float m1578;
    char _157c[0xd4];
    float m1650;
    char _1654[0x10];
    float m1664;
};
struct C_346950_1 {
    void sub_1055830(unsigned, void*, float);
};
struct C_346950_2 {
    void* m0;
    Owner* m8;
};
void C_346950::f_346950() {
    C_346950_1* x0_1;
    Owner* x19_1;
    void* x8_1;
    C_346950_2 fr0;
    x0_1 = m14e0;
    x8_1 = m14f0;
    x19_1 = m14f8;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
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
    x0_1->sub_1055830(1, &fr0, (float)bits<int>(m1664));
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    m1574 = 0;
    m1578 = 0.25f;
    m1650 = 3.0f;
}
}

namespace at_346c20 {
struct C_346c20;
struct C_346c20_1;
struct C_346c20_2;
struct C_346c20 {
    unsigned f_346c20() noexcept;
    char _0[0x80];
    C_346c20_2* m80;
    char _88[0x15a8];
    V4 m1630;
};
struct C_346c20_1 {
    V4 m0;
};
struct C_346c20_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_346c20_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_346c20_1 data_1cc6e10;
unsigned C_346c20::f_346c20() noexcept {
    C_346c20_1* x8_2;
    C_346c20_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m1630);
    V4 q0_3 = vMul(q0_2, q0_2);
    V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
    return vGet(vPair2(q0_4, q0_4), 0) < 0.140625f;
}
}

namespace at_348090 {
struct C_348090_0;
struct C_348090_1;
struct C_348090_0 {
    void* m0;
    Owner* m8;
};
struct C_348090_1 {
    void* m0;
    char _8[0x40];
    void* m48;
};
void sub_03306c0(void*) noexcept;
void sub_0348180(void*, void*, void*, unsigned);
LOCAL void f_348090(C_348090_0* x0, C_348090_1* x1, unsigned p2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_03306c0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0348180(x22_2, x1->m0, x1->m48, p2 & 1);
        cw.on = false;
    }
    sub_03306c0(x19_1);
}
}

}
// family 0x0340410 _ZN3per9at_3404108f_340410EPNS0_10C_340410_2Eb
// family 0x03466a0 _ZN3per9at_3466a08C_3466a08f_3466a0Ev
// family 0x0346950 _ZN3per9at_3469508C_3469508f_346950Ev
// family 0x0346c20 _ZN3per9at_346c208C_346c208f_346c20Ev
// family 0x0348090 _ZN3per9at_3480908f_348090EPNS0_10C_348090_0EPNS0_10C_348090_1Ej
