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
#include "actor/copies.h"
#include "actor/length.h"
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_250b70 {
struct C_250b70_3;
struct C_250b70_2;
struct C_250b70;
struct C_250b70_1;
struct C_250b70_4;
struct C_250b70_3 {
    void sub_0250bd0(unsigned);
};
struct C_250b70_2 {
};
struct C_250b70 {
    void f_250b70();
    char _0[0x80];
    C_250b70_1* m80;
    char _88[0x1d8];
    C_250b70_2 m260;
    char _261[0xd8f];
    C_250b70_3 mff0;
    char _ff1[0x4cf];
    void* m14c0;
    void* m14c8;
    char _14d0[0x58];
    C_250b70_4* m1528;
    char _1530[0x79];
    unsigned char m15a9;
};
struct C_250b70_1 {
    void sub_0fb68e0(void*);
};
struct C_250b70_4 {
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
void C_250b70::f_250b70() {
    C_250b70_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    void* x9_1 = *(void**)&nn::util::Vector3f::ConstantZero;
    m14c8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m14c0 = x9_1;
    m15a9 = 0;
    m1528->v24();
    mff0.sub_0250bd0(2);
}
}

namespace at_2519c0 {
struct C_2519c0_1;
struct C_2519c0;
struct C_2519c0_2;
struct C_2519c0_1 {
    void sub_0250bd0(unsigned);
};
struct C_2519c0 {
    unsigned sub_0253ac0(unsigned);
    void f_2519c0();
    char _0[0xff0];
    C_2519c0_1 mff0;
    char _ff1[0x4c3];
    short m14b4;
    short m14b6;
    char _14b8[0x18];
    unsigned char m14d0;
    unsigned char m14d1;
    char _14d2[0x56];
    C_2519c0_2* m1528;
};
struct C_2519c0_2 {
    char _0[0x288];
    float m288;
};
extern char data_16b0268;
void C_2519c0::f_2519c0() {
    float s0_1;
    unsigned x1_1;
    unsigned x8_1;
    unsigned x8_5;
    unsigned x9_1;
    x8_1 = (unsigned)m14b4;
    x9_1 = (unsigned)m14b6;
    if ((int)x8_1 < (int)x9_1) {
        goto L2519f8;
    }
L2519e0:;
    if ((int)(short)x8_1 >= (int)x9_1) {
        goto L251a04;
    }
n2:;
    return;
L2519f8:;
    x8_1 = x8_1 + 1;
    m14b4 = x8_1;
    goto L2519e0;
L251a04:;
    s0_1 = m1528->m288;
    x8_5 = m14d1;
    if (s0_1 >= *(float*)((char*)&data_16b0268 + ((unsigned long)(x8_5 == 0) << 2))) {
        goto L251a6c;
    }
n3:;
    if (m14d0 != 1 && !(sub_0253ac0(0) >> 0 & 1)) {
        goto n5;
    }
L251a44:;
    x1_1 = 1;
L251a48:;
    mff0.sub_0250bd0(x1_1);
    return;
n5:;
    x8_5 = m14d1;
L251a6c:;
    x1_1 = (x8_5 != 0 ? 5 : 4);
    goto L251a48;
}
}

namespace at_251c40 {
struct C_251c40_1;
struct C_251c40;
struct C_251c40_1 {
    void sub_0250bd0(unsigned);
};
struct C_251c40 {
    void sub_0253d80();
    void f_251c40();
    char _0[0xff0];
    C_251c40_1 mff0;
    char _ff1[0x4c3];
    short m14b4;
    short m14b6;
};
void C_251c40::f_251c40() {
    sub_0253d80();
    unsigned x8_1 = (unsigned)m14b4;
    unsigned x9_1 = (unsigned)m14b6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m14b4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_0250bd0(0);
}
}

namespace at_251e20 {
struct C_251e20_1;
struct C_251e20;
struct C_251e20_1 {
    void sub_0250bd0(unsigned);
};
struct C_251e20 {
    unsigned sub_0253ac0(unsigned);
    void f_251e20();
    char _0[0xff0];
    C_251e20_1 mff0;
    char _ff1[0x5b7];
    unsigned char m15a8;
    unsigned char m15a9;
};
void C_251e20::f_251e20() {
    if (m15a8 == 0) {
        if (!(sub_0253ac0(0) >> 0 & 1)) {
            return;
        }
        mff0.sub_0250bd0(3);
        return;
    }
    if (m15a9 != 0) {
        mff0.sub_0250bd0(1);
        return;
    }
}
}

namespace at_251fc0 {
struct C_251fc0_1;
struct C_251fc0;
struct C_251fc0_1 {
    void sub_0250bd0(unsigned);
};
struct C_251fc0 {
    unsigned sub_0253ac0(unsigned);
    void sub_0253d80();
    void f_251fc0();
    char _0[0xff0];
    C_251fc0_1 mff0;
};
void C_251fc0::f_251fc0() {
    if (!(sub_0253ac0(1) >> 0 & 1)) {
        if (sub_0253ac0(0) >> 0 & 1) {
            sub_0253d80();
            return;
        }
        mff0.sub_0250bd0(2);
        return;
    }
    mff0.sub_0250bd0(1);
}
}

namespace at_2526c0 {
struct C_2526c0_3;
struct C_2526c0;
struct C_2526c0_1;
struct C_2526c0_2;
struct C_2526c0_3 {
    void sub_0250bd0(unsigned) noexcept;
};
struct C_2526c0 {
    void f_2526c0() noexcept;
    char _0[0x80];
    C_2526c0_2* m80;
    char _88[0xf68];
    C_2526c0_3 mff0;
    char _ff1[0x5d3];
    float m15c4;
};
struct C_2526c0_1 {
    char _0[0x4];
    float m4;
};
struct C_2526c0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_2526c0_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_2526c0_1 data_1cc6e10;
void C_2526c0::f_2526c0() noexcept {
    C_2526c0_1* x8_2;
    float s8_1 = m15c4;
    C_2526c0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    if (!(s8_1 <= x8_2->m4)) {
        return;
    }
    mff0.sub_0250bd0(6);
}
}

namespace at_252740 {
struct C_252740 {
    void f_252740();
    char _0[0x14c0];
    Wide m14c0;
};
void C_252740::f_252740() {
    put16(m14c0, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_252be0 {
struct C_252be0;
struct C_252be0_1;
struct C_252be0_2;
struct C_252be0_3;
struct C_252be0_4;
struct C_252be0_5;
struct C_252be0 {
    void f_252be0();
    char _0[0x1490];
    void* m1490;
    char _1498[0x8];
    unsigned m14a0;
    char _14a4[0x1c];
    V4 m14c0;
    char _14d0[0x18];
    C_252be0_1* m14e8;
    char _14f0[0x8];
    C_252be0_3* m14f8;
    char _1500[0x18];
    C_252be0_2* m1518;
    char _1520[0x48];
    void* m1568;
    Owner* m1570;
};
struct C_252be0_1 {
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
    virtual float v17(void*, float, float);
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_252be0_2 {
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
struct C_252be0_3 {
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
struct C_252be0_4 {
    void* m0;
    Owner* m8;
};
struct C_252be0_5 {
    float m0;
};
extern C_252be0_5 data_1cc6e80;
void C_252be0::f_252be0() {
    float s8_1;
    C_252be0_1* x0_1;
    C_252be0_2* x0_3;
    C_252be0_3* x0_4;
    C_252be0_1* x0_5;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_10;
    C_252be0_3* x8_4;
    C_252be0_4 fr0;
    x0_1 = m14e8;
    s8_1 = data_1cc6e80.m0;
    x1_1 = m1568;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_5 = m14e8;
        fr0.m0 = m1568;
        x8_10 = m1570;
        fr0.m8 = x8_10;
        if (x8_10) {
            x8_10->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    m14a0 = 0;
    m1490 = nullptr;
    x8_4 = m14f8;
    m14c0 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s8_1 * -2.0f), 0, 4, 2, 3);
    x8_4->m1c4 = 0;
    x0_3 = m1518;
    x0_3->v21(1);
    x0_4 = m14f8;
    x0_4->v21(0);
}
}

namespace at_252d40 {
struct C_252d40_3;
struct C_252d40;
struct C_252d40_1;
struct C_252d40_2;
struct C_252d40_3 {
    void sub_0250bd0(unsigned) noexcept;
};
struct C_252d40 {
    void f_252d40() noexcept;
    char _0[0x80];
    C_252d40_2* m80;
    char _88[0x1dc];
    float m264;
    char _268[0xd88];
    C_252d40_3 mff0;
};
struct C_252d40_1 {
    char _0[0x4];
    float m4;
};
struct C_252d40_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_252d40_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_252d40_1 data_1cc6e10;
void C_252d40::f_252d40() noexcept {
    C_252d40_1* x8_2;
    float s8_1 = m264;
    C_252d40_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    if (!(s8_1 >= x8_2->m4)) {
        return;
    }
    mff0.sub_0250bd0(2);
}
}

namespace at_252f30 {
struct C_252f30;
struct C_252f30_1;
struct C_252f30 {
    unsigned f_252f30();
    C_252f30_1* m0;
    Owner* m8;
};
struct C_252f30_1 {
    void sub_0253000();
};
unsigned C_252f30::f_252f30() {
    Owner* x0_1;
    Owner* x0_2;
    C_252f30_1* x0_3;
    unsigned x20_2;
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
        x0_3->sub_0253000();
        cw.on = false;
        x20_2 = 0;
    } else {
        x20_2 = 1;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_253700 {
struct C_253700;
struct C_253700_1;
struct C_253700 {
    V4 f_253700();
    char _0[0x8];
    C_253700_1* m8;
};
struct C_253700_1 {
    V4 m0;
};
V4 C_253700::f_253700() {
    return m8->m0;
}
}

namespace at_2538e0 {
struct Own;
struct C_2538e0 {
    void f_2538e0(unsigned p1, unsigned p2);
    void* m0;
};
void sub_0253a20(unsigned long, unsigned, unsigned);
void C_2538e0::f_2538e0(unsigned p1, unsigned p2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        sub_0253a20(x22_2, p1, p2);
    }
}
}

namespace at_2546c0 {
struct Own;
struct C_2546c0 {
    Two f_2546c0(void* x1, void* x2);
    void* m0;
};
Two sub_024c390(unsigned long, void*, void*);
Two C_2546c0::f_2546c0(void* x1, void* x2) {
    Two x20_2;
    unsigned long x22_2;
    {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        new ((void*)&x20_2) Two(sub_024c390(x22_2, x1, x2));
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    }
    return x20_2;
}
}

namespace at_254bd0 {
struct C_254bd0;
struct C_254bd0_1;
struct C_254bd0_2;
struct C_254bd0 {
    unsigned f_254bd0(void* x1);
    char _0[0x8];
    C_254bd0_2* m8;
    Owner* m10;
};
struct C_254bd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_254bd0_2 {
    unsigned sub_024c010(void*);
    char _0[0x43];
    unsigned char m43;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_254bd0::f_254bd0(void* x1) {
    Owner* x0_1;
    C_254bd0_1* x0_2;
    unsigned x0_4;
    unsigned x20_2;
    C_254bd0_2* x21_2;
    bool x23_1;
    auto cw_ = [&]() INLINE {
        if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m10;
    if (!x0_1) {
        goto L254c84;
    }
n1:;
    x0_2 = (C_254bd0_1*)x0_1->lock();
    if (!x0_2) {
        goto L254c84;
    }
n2:;
    x21_2 = m8;
    ((Owner*)x0_2)->__add_shared();
    x23_1 = x21_2 && (x21_2->m43 & 64) == 0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L254c94;
    }
n3:;
    if (x23_1 == 0) {
        goto L254c8c;
    }
L254c40:;
    cw.on = true;
    x0_4 = x21_2->sub_024c010(x1);
    cw.on = false;
    x20_2 = x0_4;
L254c50:;
    ((Owner*)x0_2)->__release_shared();
L254c64:;
    return (unsigned long)(x20_2 & 1);
L254c84:;
    x20_2 = 0;
    goto L254c64;
L254c8c:;
    x20_2 = 0;
    goto L254c50;
L254c94:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L254c40;
    }
n6:;
    x20_2 = 0;
    goto L254c50;
}
}

namespace at_257500 {
struct C_257500 {
    void sub_0257600(void*);
    void f_257500(void* x1);
    void* m0;
    char _8[0x9a];
    unsigned short ma2;
    unsigned short ma4;
    char _a6[0xf4a];
    void* mff0;
    unsigned mff8;
    unsigned short mffc;
    unsigned char mffe;
    char _fff[0x21];
    void* m1020;
    char _1028[0x8];
    void* m1030;
    char _1038[0xf0];
    void* m1128;
    unsigned char m1130;
    char _1131[0x7];
    void* m1138;
    void* m1140;
    void* m1148;
    void* m1150;
    void* m1158;
    void* m1160;
    void* m1168;
    void* m1170;
    void* m1178;
    void* m1180;
    void* m1188;
    void* m1190;
    void* m1198;
    unsigned short m11a0;
    unsigned char m11a2;
    char _11a3[0x1];
    unsigned m11a4;
    unsigned m11a8;
    unsigned char m11ac;
    char _11ad[0x3];
    unsigned m11b0;
    unsigned char m11b4;
    char _11b5[0x3];
    void* m11b8;
    void* m11c0;
    void* m11c8;
    void* m11d0;
    void* m11d8;
    void* m11e0;
    void* m11e8;
    void* m11f0;
};
extern char data_1b55ee0;
extern char data_1b6ebf0;
extern char data_1b6ed50;
void C_257500::f_257500(void* x1) {
    sub_0257600(x1);
    mffc = 65280;
    unsigned x8_3 = ma2 | 16;
    m0 = &data_1b6ebf0;
    mffe = 255;
    unsigned x9_4 = ma4;
    mff8 = 0;
    m1020 = nullptr;
    ma2 = x8_3;
    mff0 = &data_1b6ed50;
    m1030 = nullptr;
    m1128 = &data_1b55ee0;
    m1130 = 0;
    m1138 = nullptr;
    m1140 = nullptr;
    m1148 = nullptr;
    m1150 = nullptr;
    m1158 = nullptr;
    m1160 = nullptr;
    m1168 = nullptr;
    m1170 = nullptr;
    m1178 = nullptr;
    m1180 = nullptr;
    m1188 = nullptr;
    m1190 = nullptr;
    m1198 = nullptr;
    m11a0 = 0;
    m11a2 = 0;
    m11a4 = 0;
    m11a8 = 0;
    m11ac = 0;
    m11b0 = 0;
    m11b4 = 0;
    m11b8 = nullptr;
    m11c0 = nullptr;
    m11c8 = nullptr;
    m11d0 = nullptr;
    m11d8 = nullptr;
    m11e0 = nullptr;
    m11e8 = nullptr;
    m11f0 = nullptr;
    ma4 = x9_4 | 259;
}
}

namespace at_2591a0 {
struct C_2591a0 {
    void sub_001de40() noexcept;
    void f_2591a0() noexcept;
    char _0[0x11a0];
    unsigned char m11a0;
    char _11a1[0x37];
    void* m11d8;
    Owner* m11e0;
    void* m11e8;
    Owner* m11f0;
};
void sub_025f2c0(unsigned);
void C_2591a0::f_2591a0() noexcept {
    Owner* x20_1 = m11f0;
    m11e8 = nullptr;
    m11f0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m11e0;
    m11d8 = nullptr;
    m11e0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_025f2c0(m11a0);
    sub_001de40();
}
}

namespace at_259640 {
struct C_259640_5;
struct C_259640;
struct C_259640_1;
struct C_259640_2;
struct C_259640_3;
struct C_259640_4;
struct C_259640_5 {
    void sub_0259ed0(unsigned);
};
struct C_259640 {
    void f_259640();
    char _0[0xff0];
    C_259640_5 mff0;
    char _ff1[0x19f];
    C_259640_3* m1190;
    void* m1198;
    char _11a0[0x4];
    unsigned m11a4;
    unsigned m11a8;
};
struct C_259640_1 {
    void* m0;
    unsigned long m8;
};
struct C_259640_2 {
    void* m0;
    unsigned long m8;
};
struct C_259640_3 {
    char _0[0x58];
    C_259640_4* m58;
};
struct C_259640_4 {
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16d8a21;
extern char data_16dc7b9;
void C_259640::f_259640() {
    C_259640_1 fr10;
    C_259640_2 fr0;
    C_259640_3* x8_1 = m1190;
    void* x20_1 = m1198;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_259640_3* x8_4 = m1190;
        fr10.m0 = &data_16d8a21;
        fr10.m8 = 6;
        C_259640_4* x0_1 = x8_4->m58;
        if (x0_1 && x0_1->sub_10d5400(&data_16dc7b9, &fr10) >> 0 & 1) {
            C_259640_3* x8_5 = m1190;
            fr0.m0 = &data_16d8a21;
            fr0.m8 = 6;
            C_259640_4* x0_3 = x8_5->m58;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
            }
        }
    }
    m11a4 = 0;
    m11a8 = 0;
    mff0.sub_0259ed0(0);
}
}

namespace at_259760 {
struct C_259760_4;
struct C_259760;
struct C_259760_1;
struct C_259760_2;
struct C_259760_3;
struct C_259760_5;
struct C_259760_4 {
    void sub_0259ed0(unsigned);
};
struct C_259760 {
    void f_259760();
    char _0[0xff0];
    C_259760_4 mff0;
    char _ff1[0x18f];
    C_259760_5* m1180;
    char _1188[0x8];
    C_259760_2* m1190;
    char _1198[0xc];
    unsigned m11a4;
    unsigned m11a8;
};
struct C_259760_1 {
    void* m0;
    unsigned long m8;
};
struct C_259760_2 {
    char _0[0x58];
    C_259760_3* m58;
};
struct C_259760_3 {
    void sub_10d3850(void*, void*);
};
struct C_259760_5 {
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
extern char data_16d7904;
extern char data_16dc7b9;
void C_259760::f_259760() {
    C_259760_1 fr0;
    m1180->v24();
    m11a4 = 0;
    m11a8 = 0;
    mff0.sub_0259ed0(0);
    C_259760_2* x8_4 = m1190;
    fr0.m0 = &data_16d7904;
    fr0.m8 = 4;
    C_259760_3* x0_3 = x8_4->m58;
    if (x0_3) {
        x0_3->sub_10d3850(&data_16dc7b9, &fr0);
    }
}
}

namespace at_259eb0 {
struct C_259eb0_1;
struct C_259eb0;
struct C_259eb0_1 {
    void sub_0259ed0(unsigned);
};
struct C_259eb0 {
    unsigned long f_259eb0();
    char _0[0xff0];
    C_259eb0_1 mff0;
};
unsigned long C_259eb0::f_259eb0() {
    mff0.sub_0259ed0(3);
    return 1;
}
}

namespace at_25a450 {
struct Own;
struct C_25a450_4;
struct C_25a450;
struct C_25a450_1;
struct C_25a450_2;
struct C_25a450_3;
struct C_25a450_4 {
    void sub_025a670();
};
struct C_25a450 {
    void sub_025a6c0();
    void sub_025a720();
    void f_25a450();
    char _0[0xb0];
    unsigned mb0;
    char _b4[0xf3c];
    C_25a450_4 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x1a3];
    unsigned char m11a1;
    char _11a2[0xe];
    float m11b0;
    unsigned char m11b4;
};
struct C_25a450_1 {
    char _0[0x4b8];
    C_25a450_2* m4b8;
    Owner* m4c0;
};
struct C_25a450_2 {
    char _0[0xb0];
    unsigned mb0;
};
struct C_25a450_3 {
    float m0;
};
void sub_0007370();
void sub_001bcf0();
extern C_25a450_3 data_1cc6e88;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_25a450::f_25a450() {
    float s0_2;
    C_25a450_1* x20_1;
    Owner* x20_2;
    C_25a450_2* x21_2;
    bool x22_1;
    x20_1 = (C_25a450_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x22_1 = isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2));
    if (x22_1) {
        m11a1 = x21_2->mb0 == mb0;
    }
    mff0.sub_025a670();
    if (mffd != 4) {
        sub_025a6c0();
        {
        auto c10_ = [&]() INLINE {
            if (x20_2) {
                x20_2->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        sub_025a720();
        c10.on = false;
        }
    }
    if (m11a1 != 0 && m11b4 != 0) {
        s0_2 = m11b0 - data_1cc6e88.m0;
        m11b0 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_25a6c0 {
struct C_25a6c0;
struct C_25a6c0_1;
struct C_25a6c0_2;
struct C_25a6c0 {
    void f_25a6c0();
    char _0[0x11a4];
    float m11a4;
    float m11a8;
    char _11ac[0x24];
    C_25a6c0_1* m11d0;
};
struct C_25a6c0_1 {
    char _0[0x14];
    float m14;
    float m18;
};
struct C_25a6c0_2 {
    float m0;
};
extern C_25a6c0_2 data_1cc6e88;
void C_25a6c0::f_25a6c0() {
    float s1_1 = m11a4;
    float s0_1 = m11a8;
    C_25a6c0_1* x8_1 = m11d0;
    if (s1_1 < s0_1) {
        float s1_2 = s1_1 + x8_1->m14 * data_1cc6e88.m0;
        m11a4 = (s1_2 > s0_1 ? s0_1 : s1_2);
        return;
    }
    float s1_3 = s1_1 - x8_1->m18 * data_1cc6e88.m0;
    m11a4 = (s1_3 < s0_1 ? s0_1 : s1_3);
}
}

namespace at_25b040 {
struct C_25b040;
struct C_25b040_1;
struct C_25b040_2;
struct C_25b040_3;
struct C_25b040 {
    unsigned f_25b040(C_25b040_3* x1, float s0) noexcept;
    char _0[0x80];
    C_25b040_2* m80;
    char _88[0x1118];
    unsigned char m11a0;
};
struct C_25b040_1 {
    V4 m0;
};
struct C_25b040_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25b040_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25b040_3 {
    V4 m0;
};
extern C_25b040_1 data_1cc6e10;
unsigned C_25b040::f_25b040(C_25b040_3* x1, float s0) noexcept {
    unsigned x0_1;
    C_25b040_1* x8_4;
    if (m11a0 != 0) {
        C_25b040_2* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_4 = &x20_1->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        V4 q0_2 = vSub(x8_4->m0, x1->m0);
        V4 q0_3 = vMul(q0_2, q0_2);
        V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
        x0_1 = vGet(vPair2(q0_4, q0_4), 0) <= s0;
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

namespace at_25b0d0 {
struct C_25b0d0_2;
struct C_25b0d0;
struct C_25b0d0_1;
struct C_25b0d0_2 {
    void sub_0259ed0(unsigned);
};
struct C_25b0d0 {
    void f_25b0d0();
    char _0[0xff0];
    C_25b0d0_2 mff0;
};
struct C_25b0d0_1 {
    void sub_025ec30(void*);
    char _0[0x8];
    Owner* m8;
};
void C_25b0d0::f_25b0d0() {
    C_25b0d0_1 fr0;
    fr0.sub_025ec30(this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    mff0.sub_0259ed0(4);
}
}

namespace at_25da10 {
struct C_25da10;
struct C_25da10_1;
struct C_25da10_2;
struct C_25da10_3;
struct C_25da10_4;
struct C_25da10_5;
struct C_25da10_6;
struct C_25da10 {
    void f_25da10(C_25da10_5* x1, C_25da10_6* x2, float s0, V4 q1);
    char _0[0x80];
    C_25da10_3* m80;
    char _88[0x1124];
    unsigned char m11ac;
};
struct C_25da10_1 {
    V4 m0;
};
struct C_25da10_2 {
    V4 m0;
};
struct C_25da10_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25da10_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25da10_4 {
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
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117(void*, unsigned);
};
struct C_25da10_5 {
    V4 m0;
};
struct C_25da10_6 {
    C_25da10_4* m0;
};
extern C_25da10_1 data_1cc6e10;
void C_25da10::f_25da10(C_25da10_5* x1, C_25da10_6* x2, float s0, V4 q1) {
    C_25da10_1* x8_2;
    C_25da10_2 fr10;
    C_25da10_3* x22_1 = m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
        }
        x8_2 = &x22_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    fr10.m0 = vMix(vMul(vUnit(vMix(vSub(x8_2->m0, x1->m0), vOne(0.0f), 0, 4, 2, 3)), vFour(vOne((m11ac == 0 ? s0 : -s0)), 0)), q1, 0, 4, 2, 3);
    C_25da10_4* x0_1 = x2->m0;
    x0_1->v117(&fr10, 0);
}
}

namespace at_25eb50 {
struct C_25eb50;
struct C_25eb50_1;
struct C_25eb50_2;
struct C_25eb50_3;
struct C_25eb50_4;
struct C_25eb50_5;
struct C_25eb50 {
    void f_25eb50(C_25eb50_3* x1, C_25eb50_4* x2, float s0);
    char _0[0x80];
    C_25eb50_2* m80;
    char _88[0x1124];
    unsigned char m11ac;
};
struct C_25eb50_1 {
    V4 m0;
};
struct C_25eb50_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25eb50_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25eb50_3 {
    V4 m0;
};
struct C_25eb50_4 {
    C_25eb50_5* m0;
};
struct C_25eb50_5 {
    void sub_0d83700(V4);
};
extern C_25eb50_1 data_1cc6e10;
LOCAL void C_25eb50::f_25eb50(C_25eb50_3* x1, C_25eb50_4* x2, float s0) {
    C_25eb50_1* x8_2;
    C_25eb50_2* x22_1 = m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
        }
        x8_2 = &x22_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q1_2 = vOne(0.0f);
    x2->m0->sub_0d83700(vMix(vMul(vUnit(vMix(vSub(x8_2->m0, x1->m0), q1_2, 0, 4, 2, 3)), vDup(vOne((m11ac == 0 ? s0 : -s0)), 0)), q1_2, 0, 4, 2, 3));
}
}

namespace at_25f2c0 {
struct C_25f2c0_0;
struct C_25f2c0_1;
struct C_25f2c0_2;
struct C_25f2c0_3;
struct C_25f2c0_0 {
    char _0[0x4b8];
    C_25f2c0_1* m4b8;
    Owner* m4c0;
};
struct C_25f2c0_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_25f2c0_2 {
    C_25f2c0_0* m0;
};
struct C_25f2c0_3 {
    void* m0;
};
void sub_0007370(unsigned);
void sub_001bcf0();
extern __attribute__((aligned(8))) C_25f2c0_2 data_1c97188;
extern __attribute__((aligned(8))) C_25f2c0_3 data_1c97190;
void f_25f2c0(unsigned char p0) {
    C_25f2c0_0* x0_6;
    C_25f2c0_0* x0_7;
    C_25f2c0_0* x19_1;
    Owner* x19_2;
    C_25f2c0_1* x20_2;
    bool x21_1;
    void* x8_12;
    if (p0 != 0) {
        x19_1 = data_1c97188.m0;
        if (!x19_1) {
            x0_6 = (C_25f2c0_0*)::operator new(1728);
            x19_1 = x0_6;
            auto cw_ = [&]() INLINE {
                ::operator delete(x19_1);
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            sub_0007370((unsigned)(unsigned long)x0_6);
            cw.on = false;
            x0_7 = data_1c97188.m0;
            data_1c97188.m0 = x19_1;
            if (x0_7) {
                auto v_23_ = data_1c97190.m0;
                x8_12 = v_23_;
                ((void (*)(unsigned long))x8_12)((unsigned long)x0_7);
                x19_1 = data_1c97188.m0;
            }
            data_1c97190.m0 = (void*)sub_001bcf0;
        }
        x20_2 = x19_1->m4b8;
        x19_2 = x19_1->m4c0;
        if (x19_2) {
            x19_2->__add_shared();
            x19_2->__add_shared();
        }
        x21_1 = isAlive((const void*)x20_2);
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x21_1) {
            x20_2->m1b8c = x20_2->m1b8c & 0xfffffff7;
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_25f430 {
struct C_25f430;
struct C_25f430_1;
struct C_25f430_2;
struct C_25f430 {
    void f_25f430(C_25f430_2* x1);
    char _0[0x20];
    C_25f430_1* m20;
};
struct C_25f430_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_25f430_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1b6eff0;
void C_25f430::f_25f430(C_25f430_2* x1) {
    m20 = nullptr;
    C_25f430_1* x0_2 = (C_25f430_1*)::operator new(72);
    x0_2->m0 = &data_1b6eff0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_25f4c0 {
struct C_25f4c0;
struct C_25f4c0_1;
struct C_25f4c0_2;
struct C_25f4c0_3;
struct C_25f4c0_4;
struct C_25f4c0 {
    void f_25f4c0(unsigned char p1);
    char _0[0x1190];
    C_25f4c0_3* m1190;
    char _1198[0x18];
    unsigned m11b0;
    unsigned char m11b4;
    char _11b5[0x1b];
    unsigned long m11d0;
};
struct C_25f4c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f4c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f4c0_3 {
    char _0[0x58];
    C_25f4c0_4* m58;
};
struct C_25f4c0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d7904;
extern char data_16dc7b9;
void C_25f4c0::f_25f4c0(unsigned char p1) {
    C_25f4c0_1 fr10;
    C_25f4c0_2 fr0;
    C_25f4c0_3* x21_1 = m1190;
    fr0.m0 = &data_16d7904;
    fr0.m8 = 4;
    C_25f4c0_4* x0_1 = x21_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_25f4c0_4* x0_2 = x21_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    unsigned long idx = ((unsigned long)(p1 - 1) & 0xFF) < 2;
    m11b0 = *(unsigned*)((char*)m11d0 + (idx << 2));
    m11b4 = 1;
}
}

namespace at_25f570 {
struct C_25f570_1;
struct C_25f570;
struct C_25f570_1 {
    void sub_0259ed0(unsigned);
};
struct C_25f570 {
    void f_25f570();
    char _0[0xff0];
    C_25f570_1 mff0;
    char _ff1[0x1af];
    unsigned char m11a0;
    unsigned char m11a1;
    unsigned char m11a2;
    char _11a3[0xd];
    float m11b0;
    char _11b4[0x24];
    void* m11d8;
};
void C_25f570::f_25f570() {
    if (m11a2 != 0 && !m11d8 || m11a1 == 0 || !(m11b0 <= 0.0f)) {
        return;
    }
    mff0.sub_0259ed0((m11a0 == 0 ? 2 : 1));
}
}

namespace at_25f5c0 {
struct C_25f5c0;
struct C_25f5c0_1;
struct C_25f5c0_2;
struct C_25f5c0_3;
struct C_25f5c0_4;
struct C_25f5c0 {
    void sub_0260d90();
    void f_25f5c0();
    char _0[0x1190];
    C_25f5c0_3* m1190;
};
struct C_25f5c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f5c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f5c0_3 {
    char _0[0x58];
    C_25f5c0_4* m58;
};
struct C_25f5c0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d7904;
extern char data_16dc7b9;
void C_25f5c0::f_25f5c0() {
    C_25f5c0_1 fr10;
    C_25f5c0_2 fr0;
    C_25f5c0_3* x8_1 = m1190;
    fr0.m0 = &data_16d7904;
    fr0.m8 = 4;
    C_25f5c0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    sub_0260d90();
}
}

namespace at_25f630 {
struct C_25f630;
struct C_25f630_1;
struct C_25f630_2;
struct C_25f630_3;
struct C_25f630_4;
struct C_25f630 {
    void sub_0261290();
    void f_25f630();
    char _0[0x1190];
    C_25f630_3* m1190;
    char _1198[0x14];
    unsigned char m11ac;
};
struct C_25f630_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f630_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f630_3 {
    char _0[0x58];
    C_25f630_4* m58;
};
struct C_25f630_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d8a21;
extern char data_16dc7b9;
void C_25f630::f_25f630() {
    C_25f630_1 fr10;
    C_25f630_2 fr0;
    C_25f630_3* x20_1 = m1190;
    fr0.m0 = &data_16d8a21;
    fr0.m8 = 6;
    C_25f630_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_25f630_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m11ac = 0;
    sub_0261290();
}
}

namespace at_25f6d0 {
struct C_25f6d0;
struct C_25f6d0_1;
struct C_25f6d0_2;
struct C_25f6d0_3;
struct C_25f6d0_4;
struct C_25f6d0 {
    void sub_0260d90();
    void f_25f6d0(unsigned p1);
    char _0[0x1190];
    C_25f6d0_3* m1190;
};
struct C_25f6d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f6d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f6d0_3 {
    char _0[0x58];
    C_25f6d0_4* m58;
};
struct C_25f6d0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d8a21;
extern char data_16dc7b9;
void C_25f6d0::f_25f6d0(unsigned p1) {
    C_25f6d0_1 fr10;
    C_25f6d0_2 fr0;
    if ((p1 & 255) != 4) {
        C_25f6d0_3* x8_2 = m1190;
        fr0.m0 = &data_16d8a21;
        fr0.m8 = 6;
        C_25f6d0_4* x0_1 = x8_2->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
        }
    }
    sub_0260d90();
}
}

namespace at_25f750 {
struct C_25f750;
struct C_25f750_1;
struct C_25f750_2;
struct C_25f750_3;
struct C_25f750_4;
struct C_25f750 {
    void sub_0261290();
    void f_25f750();
    char _0[0x1190];
    C_25f750_3* m1190;
    char _1198[0x14];
    unsigned char m11ac;
};
struct C_25f750_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f750_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f750_3 {
    char _0[0x58];
    C_25f750_4* m58;
};
struct C_25f750_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d058e;
extern char data_16dc7b9;
void C_25f750::f_25f750() {
    C_25f750_1 fr10;
    C_25f750_2 fr0;
    C_25f750_3* x20_1 = m1190;
    fr0.m0 = &data_16d058e;
    fr0.m8 = 7;
    C_25f750_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_25f750_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m11ac = 1;
    sub_0261290();
}
}

namespace at_25f7f0 {
struct C_25f7f0;
struct C_25f7f0_1;
struct C_25f7f0_2;
struct C_25f7f0_3;
struct C_25f7f0_4;
struct C_25f7f0 {
    void sub_0260d90();
    void f_25f7f0();
    char _0[0x1190];
    C_25f7f0_3* m1190;
};
struct C_25f7f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f7f0_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f7f0_3 {
    char _0[0x58];
    C_25f7f0_4* m58;
};
struct C_25f7f0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d058e;
extern char data_16dc7b9;
void C_25f7f0::f_25f7f0() {
    C_25f7f0_1 fr10;
    C_25f7f0_2 fr0;
    C_25f7f0_3* x8_1 = m1190;
    fr0.m0 = &data_16d058e;
    fr0.m8 = 7;
    C_25f7f0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    sub_0260d90();
}
}

namespace at_25f860 {
struct C_25f860;
struct C_25f860_1;
struct C_25f860_2;
struct C_25f860_3;
struct C_25f860_4;
struct C_25f860 {
    void f_25f860();
    char _0[0x1190];
    C_25f860_3* m1190;
    char _1198[0x8];
    unsigned char m11a0;
};
struct C_25f860_1 {
    void* m0;
    unsigned long m8;
};
struct C_25f860_2 {
    void* m0;
    unsigned long m8;
};
struct C_25f860_3 {
    char _0[0x58];
    C_25f860_4* m58;
};
struct C_25f860_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
void sub_025f2c0(unsigned);
extern char data_16bbaf2;
extern char data_16dc7b9;
void C_25f860::f_25f860() {
    C_25f860_1 fr10;
    C_25f860_2 fr0;
    C_25f860_3* x20_1 = m1190;
    fr0.m0 = &data_16bbaf2;
    fr0.m8 = 4;
    C_25f860_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_25f860_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    sub_025f2c0(m11a0);
}
}

}
// family 0x0250b70 _ZN3per9at_250b708C_250b708f_250b70Ev
// family 0x02519c0 _ZN3per9at_2519c08C_2519c08f_2519c0Ev
// family 0x0251c40 _ZN3per9at_251c408C_251c408f_251c40Ev
// family 0x0251e20 _ZN3per9at_251e208C_251e208f_251e20Ev
// family 0x0251fc0 _ZN3per9at_251fc08C_251fc08f_251fc0Ev
// family 0x02526c0 _ZN3per9at_2526c08C_2526c08f_2526c0Ev
// family 0x0252740 _ZN3per9at_2527408C_2527408f_252740Ev
// family 0x0252be0 _ZN3per9at_252be08C_252be08f_252be0Ev
// family 0x0252d40 _ZN3per9at_252d408C_252d408f_252d40Ev
// family 0x0252f30 _ZN3per9at_252f308C_252f308f_252f30Ev
// family 0x0253700 _ZN3per9at_2537008C_2537008f_253700Ev
// family 0x02538e0 _ZN3per9at_2538e08C_2538e08f_2538e0Ejj
// family 0x02546c0 _ZN3per9at_2546c08C_2546c08f_2546c0EPvS2_
// family 0x0254bd0 _ZN3per9at_254bd08C_254bd08f_254bd0EPv
// family 0x0257500 _ZN3per9at_2575008C_2575008f_257500EPv
// family 0x02591a0 _ZN3per9at_2591a08C_2591a08f_2591a0Ev
// family 0x0259640 _ZN3per9at_2596408C_2596408f_259640Ev
// family 0x0259760 _ZN3per9at_2597608C_2597608f_259760Ev
// family 0x0259eb0 _ZN3per9at_259eb08C_259eb08f_259eb0Ev
// family 0x025a450 _ZN3per9at_25a4508C_25a4508f_25a450Ev
// family 0x025a6c0 _ZN3per9at_25a6c08C_25a6c08f_25a6c0Ev
// family 0x025b040 _ZN3per9at_25b0408C_25b0408f_25b040EPNS0_10C_25b040_3Ef
// family 0x025b0d0 _ZN3per9at_25b0d08C_25b0d08f_25b0d0Ev
// family 0x025da10 _ZN3per9at_25da108C_25da108f_25da10EPNS0_10C_25da10_5EPNS0_10C_25da10_6EfDv4_f
// family 0x025eb50 _ZN3per9at_25eb508C_25eb508f_25eb50EPNS0_10C_25eb50_3EPNS0_10C_25eb50_4Ef
// family 0x025f2c0 _ZN3per9at_25f2c08f_25f2c0Eh
// family 0x025f430 _ZN3per9at_25f4308C_25f4308f_25f430EPNS0_10C_25f430_2E
// family 0x025f4c0 _ZN3per9at_25f4c08C_25f4c08f_25f4c0Eh
// family 0x025f570 _ZN3per9at_25f5708C_25f5708f_25f570Ev
// family 0x025f5c0 _ZN3per9at_25f5c08C_25f5c08f_25f5c0Ev
// family 0x025f630 _ZN3per9at_25f6308C_25f6308f_25f630Ev
// family 0x025f6d0 _ZN3per9at_25f6d08C_25f6d08f_25f6d0Ej
// family 0x025f750 _ZN3per9at_25f7508C_25f7508f_25f750Ev
// family 0x025f7f0 _ZN3per9at_25f7f08C_25f7f08f_25f7f0Ev
// family 0x025f860 _ZN3per9at_25f8608C_25f8608f_25f860Ev
