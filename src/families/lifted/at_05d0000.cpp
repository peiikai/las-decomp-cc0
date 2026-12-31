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
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}

namespace per {
namespace at_5d1d90 {
struct C_5d1d90_4;
struct C_5d1d90_3;
struct C_5d1d90;
struct C_5d1d90_1;
struct C_5d1d90_2;
struct C_5d1d90_5;
struct C_5d1d90_4 {
    void sub_05d1e20(unsigned);
};
struct C_5d1d90_3 {
};
struct C_5d1d90 {
    void f_5d1d90();
    char _0[0x80];
    C_5d1d90_1* m80;
    char _88[0x1d8];
    C_5d1d90_3 m260;
    char _261[0xd8f];
    C_5d1d90_4 mff0;
    char _ff1[0x45f];
    void* m1450;
    void* m1458;
    char _1460[0x4];
    unsigned char m1464;
    char _1465[0x23];
    C_5d1d90_5* m1488;
    char _1490[0x28];
    C_5d1d90_2* m14b8;
};
struct C_5d1d90_1 {
    void sub_0fb68e0(void*);
};
struct C_5d1d90_2 {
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
    char _8[0xc2];
    unsigned short mca;
};
struct C_5d1d90_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_5d1d90::f_5d1d90() {
    C_5d1d90_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1488->m1c4 = 1;
    void* x9_2 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1458 = x9_2;
    m1450 = *(void**)&nn::util::Vector3f::ConstantZero;
    C_5d1d90_2* x8_5 = m14b8;
    x8_5->mca &= 0xfffffff7;
    C_5d1d90_2* x8_6 = m14b8;
    x8_6->mca = x8_6->mca & 0xffffff7f;
    m1464 = 0;
    C_5d1d90_2* x0_2 = m14b8;
    x0_2->v24();
    mff0.sub_05d1e20(0);
}
}

namespace at_5d23a0 {
struct C_5d23a0_7;
struct C_5d23a0_8;
struct C_5d23a0;
struct C_5d23a0_1;
struct C_5d23a0_2;
struct C_5d23a0_3;
struct C_5d23a0_4;
struct C_5d23a0_5;
struct C_5d23a0_6;
struct C_5d23a0_7 {
    void sub_05d25d0();
};
struct C_5d23a0_8 {
    void sub_07c5b80(void*);
};
struct C_5d23a0 {
    void sub_05d2550(unsigned);
    void f_5d23a0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_5d23a0_2* m80;
    char _88[0xf68];
    C_5d23a0_7 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x402];
    C_5d23a0_8 m1400;
    char _1401[0x2b];
    unsigned m142c;
    char _1430[0x14];
    short m1444;
    short m1446;
    char _1448[0x8];
    V4 m1450;
    unsigned m1460;
    unsigned char m1464;
    char _1465[0x23];
    C_5d23a0_3* m1488;
    char _1490[0x28];
    C_5d23a0_1* m14b8;
};
struct C_5d23a0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_5d23a0_2 {
    void sub_0fb73c0(void*);
};
struct C_5d23a0_3 {
    char _0[0x28c];
    unsigned m28c;
    float m290;
    unsigned char m294;
};
struct C_5d23a0_4 {
    V4 m0;
};
struct C_5d23a0_5 {
    V4 m0;
};
struct C_5d23a0_6 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5d23a0_6 data_1cc6e80;
void C_5d23a0::f_5d23a0() {
    V4 q0_1;
    float s8_1;
    C_5d23a0_1* x0_1;
    C_5d23a0_2* x0_8;
    unsigned char x8_2;
    unsigned x8_3;
    C_5d23a0_3* x9_4;
    C_5d23a0_3* x9_5;
    C_5d23a0_4 fr10;
    C_5d23a0_5 fr0;
    x0_1 = m14b8;
    x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb >= x8_2) {
        goto L5d240c;
    }
n11:;
    sub_05d2550(x0_1->sub_01310e0(mffd));
L5d240c:;
    mff0.sub_05d25d0();
    x8_3 = (unsigned)m1444;
    if ((int)x8_3 < (int)m1446) {
        goto L5d24ec;
    }
n12:;
    if (m40 >> 31 & 1) {
        goto L5d24d8;
    }
L5d242c:;
    s8_1 = data_1cc6e80.m0;
    m1400.sub_07c5b80(&m14b8);
    m1488->m294 = m1464;
    x9_4 = m1488;
    x9_4->m28c = m1460;
    x9_5 = m1488;
    x9_5->m290 = 0.6f;
    q0_1 = m14b8->mb0;
    if (m1464 == 0) {
        goto L5d248c;
    }
n14:;
    q0_1 = vAdd(q0_1, m1450);
L5d248c:;
    fr10.m0 = q0_1;
    put<26, unsigned long, float, float>(&fr0, m1488, (unsigned long)&fr10, 0.0f, s8_1);
    if (m14b8->mdb != 0) {
        goto L5d24d8;
    }
n15:;
    fr0.m0 = sub_07c58a0(m142c);
    x0_8 = m80;
    if (!x0_8) {
        goto L5d24d8;
    }
n16:;
    x0_8->sub_0fb73c0(&fr0);
L5d24d8:;
    return;
L5d24ec:;
    m1444 = x8_3 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L5d242c;
    }
    goto L5d24d8;
}
}

namespace at_5d2550 {
struct C_5d2550_2;
struct C_5d2550;
struct C_5d2550_1;
struct C_5d2550_3;
struct C_5d2550_2 {
    void sub_05d1e20(unsigned);
};
struct C_5d2550 {
    void f_5d2550(unsigned p1);
    char _0[0xff0];
    C_5d2550_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x452];
    void* m1450;
    void* m1458;
    char _1460[0x4];
    unsigned char m1464;
    char _1465[0x23];
    C_5d2550_3* m1488;
    char _1490[0x28];
    C_5d2550_1* m14b8;
};
struct C_5d2550_1 {
    char _0[0xca];
    unsigned short mca;
};
struct C_5d2550_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_5d2550::f_5d2550(unsigned p1) {
    if (mffd != (unsigned char)p1) {
        mff0.sub_05d1e20(p1);
    }
    m1488->m1c4 = 1;
    m1458 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    C_5d2550_1* x9_3 = m14b8;
    void* x8_5 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1450 = x8_5;
    x9_3->mca = x9_3->mca & 0xfffffff7;
    C_5d2550_1* x8_8 = m14b8;
    x8_8->mca = x8_8->mca & 0xffffff7f;
    m1464 = 0;
}
}

namespace at_5d2ec0 {
struct C_5d2ec0_1;
struct C_5d2ec0;
struct C_5d2ec0_2;
struct C_5d2ec0_1 {
    void sub_05d1e20(unsigned);
};
struct C_5d2ec0 {
    void f_5d2ec0();
    char _0[0xff0];
    C_5d2ec0_1 mff0;
    char _ff1[0x487];
    C_5d2ec0_2* m1478;
};
struct C_5d2ec0_2 {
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
void C_5d2ec0::f_5d2ec0() {
    if (m1478->v23(0) >> 0 & 1) {
        mff0.sub_05d1e20(1);
        return;
    }
}
}

namespace at_5d2f10 {
struct C_5d2f10;
struct C_5d2f10_1;
struct C_5d2f10_2;
struct C_5d2f10 {
    void sub_05d5350();
    void f_5d2f10();
    char _0[0x1420];
    void* m1420;
    char _1428[0x50];
    C_5d2f10_1* m1478;
    char _1480[0xc8];
    void* m1548;
    Owner* m1550;
};
struct C_5d2f10_1 {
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
struct C_5d2f10_2 {
    void* m0;
    Owner* m8;
};
void C_5d2f10::f_5d2f10() {
    C_5d2f10_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_5d2f10_2 fr0;
    x0_1 = m1478;
    fr0.m0 = m1548;
    x8_2 = m1550;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1420 = nullptr;
    sub_05d5350();
}
}

namespace at_5d3010 {
struct C_5d3010_1;
struct C_5d3010;
struct C_5d3010_2;
struct C_5d3010_1 {
    void sub_05d1e20(unsigned);
};
struct C_5d3010 {
    void f_5d3010();
    char _0[0xff0];
    C_5d3010_1 mff0;
    char _ff1[0x487];
    C_5d3010_2* m1478;
};
struct C_5d3010_2 {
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
void C_5d3010::f_5d3010() {
    if (m1478->v23(0) >> 0 & 1) {
        mff0.sub_05d1e20(2);
        return;
    }
}
}

namespace at_5d3060 {
struct C_5d3060;
struct C_5d3060_1;
struct C_5d3060_2;
struct C_5d3060 {
    void f_5d3060();
    char _0[0x1420];
    void* m1420;
    char _1428[0x50];
    C_5d3060_1* m1478;
    char _1480[0xb8];
    void* m1538;
    Owner* m1540;
};
struct C_5d3060_1 {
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
struct C_5d3060_2 {
    void* m0;
    Owner* m8;
};
void C_5d3060::f_5d3060() {
    C_5d3060_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_5d3060_2 fr0;
    x0_1 = m1478;
    fr0.m0 = m1538;
    x8_2 = m1540;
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
    x0_1->v17(&fr0, 0.03333299979567528f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1420 = nullptr;
}
}

namespace at_5d3150 {
struct C_5d3150_1;
struct C_5d3150;
struct C_5d3150_2;
struct C_5d3150_1 {
    void sub_05d1e20(unsigned);
};
struct C_5d3150 {
    void f_5d3150();
    char _0[0xff0];
    C_5d3150_1 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
    char _1448[0x40];
    C_5d3150_2* m1488;
};
struct C_5d3150_2 {
    char _0[0x288];
    unsigned char m288;
};
void C_5d3150::f_5d3150() {
    if (m1488->m288 != 0) {
        mff0.sub_05d1e20(4);
        return;
    }
    if ((int)m1444 < (int)m1446) {
        return;
    }
    mff0.sub_05d1e20(3);
}
}

namespace at_5d3190 {
struct C_5d3190;
struct C_5d3190_1;
struct C_5d3190 {
    void f_5d3190();
    char _0[0x1420];
    void* m1420;
    char _1428[0x28];
    V4 m1450;
};
struct C_5d3190_1 {
    float m0;
};
extern C_5d3190_1 data_1cc6e80;
void C_5d3190::f_5d3190() {
    m1420 = nullptr;
    V4 q0_2 = vOne(data_1cc6e80.m0 * -5.0f);
    m1450 = vMix(m1450, q0_2, 0, 4, 2, 3);
}
}

namespace at_5d31c0 {
struct C_5d31c0_1;
struct C_5d31c0;
struct C_5d31c0_2;
struct C_5d31c0_1 {
    void sub_05d1e20(unsigned);
};
struct C_5d31c0 {
    void f_5d31c0();
    char _0[0xff0];
    C_5d31c0_1 mff0;
    char _ff1[0x497];
    C_5d31c0_2* m1488;
};
struct C_5d31c0_2 {
    char _0[0x288];
    unsigned char m288;
};
void C_5d31c0::f_5d31c0() {
    if (m1488->m288 != 0) {
        mff0.sub_05d1e20(4);
        return;
    }
}
}

namespace at_5d3330 {
struct C_5d3330_1;
struct C_5d3330;
struct C_5d3330_2;
struct C_5d3330_3;
struct C_5d3330_1 {
    void sub_05d1e20(unsigned);
};
struct C_5d3330 {
    void f_5d3330();
    char _0[0xff0];
    C_5d3330_1 mff0;
    char _ff1[0x487];
    C_5d3330_2* m1478;
    char _1480[0x8];
    C_5d3330_3* m1488;
};
struct C_5d3330_2 {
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
struct C_5d3330_3 {
    char _0[0x288];
    unsigned char m288;
};
void C_5d3330::f_5d3330() {
    if (m1488->m288 == 0 || !(m1478->v23(0) >> 0 & 1)) {
        return;
    }
    mff0.sub_05d1e20(1);
}
}

namespace at_5da820 {
struct C_5da820_2;
struct C_5da820;
struct C_5da820_1;
struct C_5da820_2 {
    void sub_07c72c0(void*);
};
struct C_5da820 {
    void f_5da820(C_5da820_1* x1);
    char _0[0x10];
    C_5da820_2 m10;
    char _11[0x157];
    unsigned long m168;
};
struct C_5da820_1 {
    void sub_07cfcf0();
};
void C_5da820::f_5da820(C_5da820_1* x1) {
    m168 = 0x2800003ccccccdul;
    m10.sub_07c72c0(x1);
    x1->sub_07cfcf0();
}
}

namespace at_5da860 {
struct C_5da860_3;
struct C_5da860;
struct C_5da860_1;
struct C_5da860_2;
struct C_5da860_4;
struct C_5da860_3 {
    unsigned sub_07cf410(void*);
    unsigned sub_07cfb70();
};
struct C_5da860 {
    void f_5da860(C_5da860_2* x1);
    char _0[0x10];
    C_5da860_3 m10;
    char _11[0x137];
    C_5da860_4* m148;
    char _150[0x8];
    C_5da860_1* m158;
    char _160[0x8];
    float m168;
    short m16c;
    short m16e;
};
struct C_5da860_1 {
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
    virtual unsigned v22();
};
struct C_5da860_2 {
    void sub_07cff10();
};
struct C_5da860_4 {
    void sub_05daaf0(float);
};
void C_5da860::f_5da860(C_5da860_2* x1) {
    unsigned x9_1 = (unsigned)m16c;
    unsigned x8_1 = (unsigned)m16e;
    if ((int)x9_1 < (int)x8_1) {
        float s0_2 = 0.0f;
        m16c = x9_1 + 1;
        if (x8_1 != 0) {
            unsigned x9_3 = (unsigned)(short)(x9_1 + 1);
            if (x9_3 != 0) {
                if ((int)x9_3 < (int)x8_1) {
                    s0_2 = (float)(int)x9_3 * m168;
                } else {
                    s0_2 = 1.0f;
                }
            }
        }
        m148->sub_05daaf0(s0_2);
    } else {
        C_5da860_1* x0_1 = m158;
        if (x0_1->v22() >> 0 & 1) {
            C_5da860_1* x0_3 = m158;
            x0_3->v21(0);
        }
    }
    if (m10.sub_07cf410(x1) >> 0 & 1 || m10.sub_07cfb70() >> 0 & 1) {
        return;
    }
    x1->sub_07cff10();
}
}

namespace at_5daaf0 {
struct C_5daaf0;
struct C_5daaf0_1;
struct C_5daaf0_2;
struct C_5daaf0_3;
struct C_5daaf0_4;
struct C_5daaf0 {
    float f_5daaf0(float s0);
    char _0[0x148];
    C_5daaf0_3* m148;
};
struct C_5daaf0_1 {
    V4 m0;
};
struct C_5daaf0_2 {
    V4 sub_0fddf30(unsigned, unsigned);
    float sub_103bed0(unsigned, void*);
};
struct C_5daaf0_3 {
    char _0[0x60];
    C_5daaf0_4* m60;
};
struct C_5daaf0_4 {
    char _0[0x10];
    C_5daaf0_2* m10;
};
float C_5daaf0::f_5daaf0(float s0) {
    C_5daaf0_1 fr0;
    C_5daaf0_2* x19_1 = m148->m60->m10;
    fr0.m0 = vMix(x19_1->sub_0fddf30(0, 6), vOne(s0 * -0.5f + 1.0f), 0, 1, 2, 4);
    return x19_1->sub_103bed0(6, &fr0);
}
}

namespace at_5dab60 {
struct C_5dab60;
struct C_5dab60_2;
struct C_5dab60_1;
struct C_5dab60 {
    void sub_05dce20();
    void f_5dab60();
    C_5dab60_1* m0;
    void* m8;
    char _10[0x48];
    Owner* m58;
};
struct C_5dab60_2 {
};
struct C_5dab60_1 {
    char _0[0x48];
    C_5dab60_2 m48;
};
extern C_5dab60_1 data_1b9fff0;
void C_5dab60::f_5dab60() {
    Owner* x20_1 = m58;
    m0 = &data_1b9fff0;
    m8 = &data_1b9fff0.m48;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_05dce20();
}
}

namespace at_5dabd0 {
struct C_5dabd0;
struct C_5dabd0_2;
struct C_5dabd0_1;
struct C_5dabd0 {
    void sub_05dce20();
    void f_5dabd0();
    C_5dabd0_1* m0;
    void* m8;
    char _10[0x48];
    Owner* m58;
};
struct C_5dabd0_2 {
};
struct C_5dabd0_1 {
    char _0[0x48];
    C_5dabd0_2 m48;
};
extern C_5dabd0_1 data_1b9fff0;
void C_5dabd0::f_5dabd0() {
    Owner* x20_1 = m58;
    m0 = &data_1b9fff0;
    m8 = &data_1b9fff0.m48;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_05dce20();
    ::operator delete(this);
}
}

namespace at_5dac50 {
struct C_5dac50_2;
struct C_5dac50;
struct C_5dac50_1;
struct C_5dac50_2 {
    void sub_07c7460(void*);
};
struct C_5dac50 {
    void f_5dac50(C_5dac50_1* x1);
    char _0[0x8];
    C_5dac50_2 m8;
    char _9[0x57];
    unsigned long m60;
};
struct C_5dac50_1 {
    void sub_07cfcf0();
};
void C_5dac50::f_5dac50(C_5dac50_1* x1) {
    m60 = 0x2800003ccccccdul;
    m8.sub_07c7460(x1);
    x1->sub_07cfcf0();
}
}

namespace at_5dac90 {
struct C_5dac90_2;
struct C_5dac90;
struct C_5dac90_1;
struct C_5dac90_3;
struct C_5dac90_2 {
    unsigned sub_07c7630(void*);
};
struct C_5dac90 {
    void f_5dac90(C_5dac90_1* x1);
    char _0[0x8];
    C_5dac90_2 m8;
    char _9[0x47];
    C_5dac90_3* m50;
    char _58[0x8];
    float m60;
    short m64;
    short m66;
};
struct C_5dac90_1 {
    void sub_07cff10();
};
struct C_5dac90_3 {
    void sub_05daaf0(V4);
};
void C_5dac90::f_5dac90(C_5dac90_1* x1) {
    unsigned x9_1 = (unsigned)m64;
    unsigned x8_1 = (unsigned)m66;
    if ((int)x9_1 < (int)x8_1) {
        float s0_2 = 0.0f;
        m64 = x9_1 + 1;
        if (x8_1 != 0) {
            unsigned x9_3 = (unsigned)(short)(x9_1 + 1);
            if (x9_3 != 0) {
                if ((int)x9_3 < (int)x8_1) {
                    s0_2 = (float)(int)x9_3 * m60;
                } else {
                    s0_2 = 1.0f;
                }
            }
        }
        m50->sub_05daaf0(vOne(1.0f - s0_2));
    }
    if (m8.sub_07c7630(x1) >> 0 & 1) {
        return;
    }
    x1->sub_07cff10();
}
}

namespace at_5dce20 {
struct C_5dce20;
struct C_5dce20_2;
struct C_5dce20_1;
struct C_5dce20 {
    void f_5dce20();
    C_5dce20_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_5dce20_2 {
};
struct C_5dce20_1 {
    char _0[0x48];
    C_5dce20_2 m48;
};
extern C_5dce20_1 data_1ba0310;
void C_5dce20::f_5dce20() {
    m40 = nullptr;
    m0 = &data_1ba0310;
    m8 = &data_1ba0310.m48;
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

namespace at_5dd7b0 {
struct C_5dd7b0;
struct C_5dd7b0_1;
struct C_5dd7b0_2;
struct C_5dd7b0_3;
struct C_5dd7b0_4;
struct C_5dd7b0 {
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
    bool sub_05e1f50();
    void sub_05e2130();
    void sub_05e21d0();
    void sub_05e2420();
    void sub_05e2ba0();
    void sub_05e2ff0();
    void sub_05e3590(void*);
    void sub_05e3dc0(void*);
    void sub_05e43c0();
    void sub_05e4760();
    void sub_05e4a90(void*);
    void sub_05e5920(void*);
    void sub_05e5dc0(void*);
    void sub_05e6340(void*);
    void sub_05e6dc0(void*);
    V4 sub_05e7560(void*);
    void sub_0fac040();
    void f_5dd7b0();
    void* m8;
    void* m10;
    char _18[0x238];
    C_5dd7b0_4* m250;
    char _258[0x28];
    V4 m280;
};
struct C_5dd7b0_1 {
    void sub_05d86a0();
};
struct C_5dd7b0_2 {
    void sub_05dfd50(void*, void*);
    void* m0;
    C_5dd7b0_1* m8;
};
struct C_5dd7b0_3 {
    void* m0;
    C_5dd7b0_1* m8;
};
struct C_5dd7b0_4 {
    bool sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_5dd7b0::f_5dd7b0() {
    bool x0_4;
    void* x1_2;
    bool x20_1;
    C_5dd7b0_1* x20_2;
    C_5dd7b0_1* x21_1;
    void* x2_1;
    x20_1 = m250->sub_0023490(nullptr);
    x0_4 = sub_05e1f50();
    if (x20_1 || !x0_4) {
        sub_05e2130();
        sub_0fac040();
        return;
    }
    x1_2 = m8;
    x2_1 = m10;
    C_5dd7b0_2 fr10;
    C_5dd7b0_3 fr0;
    fr10.sub_05dfd50(x1_2, x2_1);
    x20_2 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_2;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
    }
    x20_2->sub_05d86a0();
    sub_05e21d0();
    sub_05e2420();
    sub_05e2ba0();
    sub_05e2ff0();
    sub_05e3590(&fr0);
    sub_05e3dc0(&fr0);
    sub_05e43c0();
    sub_05e4760();
    sub_05e4a90(&fr0);
    sub_05e5920(&fr0);
    sub_05e5dc0(&fr0);
    sub_05e6340(&fr0);
    sub_05e6dc0(&fr0);
    sub_05e7560(&fr0);
    m280 = vMul(*(V4*)&nn::util::Vector3f::ConstantOne, vAllU(1063675494));
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            ((Owner*)x20_2)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x20_2) {
        ((Owner*)x20_2)->__release_weak();
    }
}
}

namespace at_5dd990 {
struct C_5dd990;
struct C_5dd990_1;
struct C_5dd990_2;
struct C_5dd990_3;
struct C_5dd990 {
    void sub_05d9950();
    void f_5dd990();
    char _0[0x40];
    unsigned m40;
    char _44[0x1ba4];
    C_5dd990_1* m1be8;
};
struct C_5dd990_1 {
    void sub_05e16e0(void*);
};
struct C_5dd990_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_5dd990_3 {
    void* m0;
    C_5dd990* m8;
    char _10[0x10];
    C_5dd990_2* m20;
    char _28[0x8];
};
extern char data_1ba0420;
void C_5dd990::f_5dd990() {
    C_5dd990_1* x0_1;
    C_5dd990_2* x0_2p;
    C_5dd990_3 fr0;
    sub_05d9950();
    if (m40 >> 30 == 0) {
        x0_1 = m1be8;
        fr0.m0 = &data_1ba0420;
        fr0.m8 = this;
        fr0.m20 = (C_5dd990_2*)&fr0;
        {
        auto c6_ = [&]() INLINE {
            C_5dd990_2* x0_4pe = fr0.m20;
            if ((void*)&fr0 == (void*)x0_4pe) {
                x0_4pe->v4();
            } else {
                if (x0_4pe) {
                    x0_4pe->v5();
                }
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        x0_1->sub_05e16e0(&fr0);
        c6.on = false;
        }
        x0_2p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_2p) {
            x0_2p->v4();
        } else {
            if (x0_2p) {
                x0_2p->v5();
            }
        }
    }
}
}

namespace at_5de9e0 {
struct C_5de9e0;
struct C_5de9e0_1;
struct C_5de9e0 {
    float f_5de9e0() noexcept;
    char _0[0x17b0];
    C_5de9e0_1* m17b0;
};
struct C_5de9e0_1 {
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
    virtual unsigned v17();
    virtual void v18();
    virtual unsigned v19();
};
float C_5de9e0::f_5de9e0() noexcept {
    float s0_1 = (float)(int)m17b0->v17();
    return s0_1 / (float)(int)m17b0->v19();
}
}

namespace at_5dea30 {
struct C_5dea30;
struct C_5dea30_1;
struct C_5dea30_2;
struct C_5dea30_3;
struct C_5dea30_4;
struct C_5dea30 {
    void sub_05dead0(void*, void*);
    void sub_05defb0(void*, void*);
    void f_5dea30(void* x1, C_5dea30_3* x2);
    char _0[0x17b0];
    C_5dea30_2* m17b0;
};
struct C_5dea30_1 {
    void* m0;
    void* m8;
    Wide m10;
    void* m20;
    void* m28;
};
struct C_5dea30_2 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_5dea30_3 {
    char _0[0x20];
    C_5dea30_4* m20;
    char _28[0x8];
    void* m30;
    void* m38;
};
struct C_5dea30_4 {
    char _0[0xd];
    unsigned char md;
};
extern char data_16cca79;
void C_5dea30::f_5dea30(void* x1, C_5dea30_3* x2) {
    C_5dea30_2* x8_1 = m17b0;
    if ((int)*(short*)((char*)x8_1 + 196) < (int)*(short*)((char*)x8_1 + 198)) {
        return;
    }
    x8_1->mc0 = 0xa00003dcccccdul;
    if ((x2->m20->md | 8) == 13) {
        sub_05dead0(x1, x2);
        return;
    }
    C_5dea30_1 fr0;
    fr0.m8 = x2->m38;
    void* x10_3 = x2->m30;
    put16(fr0.m10, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
    void* x8_8 = *(void**)&nn::util::Vector3f::ConstantOne;
    void* x9_7 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m0 = x10_3;
    fr0.m20 = x8_8;
    fr0.m28 = x9_7;
    sub_05defb0(&data_16cca79, &fr0);
}
}

namespace at_5df050 {
struct C_5df050_0;
struct C_5df050_1;
struct C_5df050_0 {
    unsigned char m0;
};
struct C_5df050_1 {
    unsigned m0;
};
extern C_5df050_0 data_1cb07c8;
extern C_5df050_1 data_1cb07d0;
unsigned long f_5df050() {
    if (!((unsigned long)__atomic_load_n(&data_1cb07c8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb07c8) != 0) {
        data_1cb07d0.m0 = 0xd1073cc8;
        __cxa_guard_release(&data_1cb07c8);
    }
    return (unsigned long)data_1cb07d0.m0;
}
}

namespace at_5df5b0 {
struct C_5df5b0_5;
struct C_5df5b0;
struct C_5df5b0_1;
struct C_5df5b0_2;
struct C_5df5b0_3;
struct C_5df5b0_4;
struct C_5df5b0_5 {
};
struct C_5df5b0 {
    void f_5df5b0() noexcept;
    char _0[0x1930];
    C_5df5b0_5 m1930;
    char _1931[0x2a7];
    C_5df5b0_3* m1bd8;
    void* m1be0;
};
struct C_5df5b0_1 {
    void sub_0fb6b70();
    void sub_0fb83f0(void*, unsigned, void*);
    char _0[0x80];
    Wide m80;
    Wide m90;
};
struct C_5df5b0_2 {
    void sub_00b9c40() noexcept;
};
struct C_5df5b0_3 {
    char _0[0x80];
    C_5df5b0_1* m80;
    C_5df5b0_2* m88;
};
struct C_5df5b0_4 {
    unsigned char m0;
    char _1[0x7];
};
void C_5df5b0::f_5df5b0() noexcept {
    C_5df5b0_1* x0_3;
    void* x1_1;
    void* x20_1;
    C_5df5b0_2* x20_2;
    C_5df5b0_2* x20_3;
    C_5df5b0_1* x21_2;
    C_5df5b0_3* x8_1;
    C_5df5b0_3* x8_13;
    C_5df5b0_3* x8_4;
    C_5df5b0_4 frh;
    x8_1 = m1bd8;
    x20_1 = m1be0;
    auto cw_ = [&]() INLINE {
        x20_2->sub_00b9c40();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x8_4 = m1bd8;
        x21_2 = x8_4->m80;
        x20_2 = x8_4->m88;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
        }
        put16(x21_2->m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
        cw.on = true;
        x21_2->sub_0fb6b70();
        cw.on = false;
        put16(x21_2->m90, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
        cw.on = true;
        x21_2->sub_0fb6b70();
        cw.on = false;
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
        x8_13 = m1bd8;
        x0_3 = x8_13->m80;
        x20_3 = x8_13->m88;
        if (x20_3) {
            ((Owner*)x20_3)->__add_shared();
        }
        if (x0_3) {
            x1_1 = &m1930;
            frh.m0 = 3;
            {
            auto c8_ = [&]() INLINE {
                if (x20_3) {
                    ((Owner*)x20_3)->__release_shared();
                }
            };
            Guard<decltype(c8_)> c8{c8_, true};
            x0_3->sub_0fb83f0(x1_1, 0, &frh);
            c8.on = false;
            }
        }
        if (x20_3) {
            ((Owner*)x20_3)->__release_shared();
        }
    }
}
}

}
// family 0x05d1d90 _ZN3per9at_5d1d908C_5d1d908f_5d1d90Ev
// family 0x05d23a0 _ZN3per9at_5d23a08C_5d23a08f_5d23a0Ev
// family 0x05d2550 _ZN3per9at_5d25508C_5d25508f_5d2550Ej
// family 0x05d2ec0 _ZN3per9at_5d2ec08C_5d2ec08f_5d2ec0Ev
// family 0x05d2f10 _ZN3per9at_5d2f108C_5d2f108f_5d2f10Ev
// family 0x05d3010 _ZN3per9at_5d30108C_5d30108f_5d3010Ev
// family 0x05d3060 _ZN3per9at_5d30608C_5d30608f_5d3060Ev
// family 0x05d3150 _ZN3per9at_5d31508C_5d31508f_5d3150Ev
// family 0x05d3190 _ZN3per9at_5d31908C_5d31908f_5d3190Ev
// family 0x05d31c0 _ZN3per9at_5d31c08C_5d31c08f_5d31c0Ev
// family 0x05d3330 _ZN3per9at_5d33308C_5d33308f_5d3330Ev
// family 0x05da820 _ZN3per9at_5da8208C_5da8208f_5da820EPNS0_10C_5da820_1E
// family 0x05da860 _ZN3per9at_5da8608C_5da8608f_5da860EPNS0_10C_5da860_2E
// family 0x05daaf0 _ZN3per9at_5daaf08C_5daaf08f_5daaf0Ef
// family 0x05dab60 _ZN3per9at_5dab608C_5dab608f_5dab60Ev
// family 0x05dabd0 _ZN3per9at_5dabd08C_5dabd08f_5dabd0Ev
// family 0x05dac50 _ZN3per9at_5dac508C_5dac508f_5dac50EPNS0_10C_5dac50_1E
// family 0x05dac90 _ZN3per9at_5dac908C_5dac908f_5dac90EPNS0_10C_5dac90_1E
// family 0x05dce20 _ZN3per9at_5dce208C_5dce208f_5dce20Ev
// family 0x05dd7b0 _ZN3per9at_5dd7b08C_5dd7b08f_5dd7b0Ev
// family 0x05dd990 _ZN3per9at_5dd9908C_5dd9908f_5dd990Ev
// family 0x05de9e0 _ZN3per9at_5de9e08C_5de9e08f_5de9e0Ev
// family 0x05dea30 _ZN3per9at_5dea308C_5dea308f_5dea30EPvPNS0_10C_5dea30_3E
// family 0x05df050 _ZN3per9at_5df0508f_5df050Ev
// family 0x05df5b0 _ZN3per9at_5df5b08C_5df5b08f_5df5b0Ev
