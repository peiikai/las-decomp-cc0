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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_ab5160 {
struct C_ab5160_0;
struct C_ab5160_1;
struct C_ab5160_2;
struct C_ab5160_3;
struct C_ab5160_0 {
    void* m0;
    Owner* m8;
};
struct C_ab5160_1 {
    void* m0;
    Owner* m8;
};
struct C_ab5160_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_ab5160_3 {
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
};
void sub_0ab4bc0(void*);
void sub_0ab5920(void*, void*, void*);
void sub_0ab6370(void*);
void sub_0ab6620(void*, void*);
void sub_0ab6c10(void*);
void sub_0ab6e30(void*);
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void f_ab5160(C_ab5160_3* x0) {
    Owner* x0_10;
    Owner* x0_2;
    Owner* x20_1;
    Owner* x20_2;
    C_ab5160_0 fr20;
    C_ab5160_1 fr10;
    C_ab5160_2 fr0;
    sub_0ab5920(&fr20, x0->m8, x0->m10);
    x0_2 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x0_2;
    if (x0_2) {
        x0_2->__add_weak();
    }
    sub_0ab4bc0(x0_2);
    {
    auto c7_ = [&]() INLINE {
        Owner* x0_16e = fr10.m8;
        if (x0_16e) {
            x0_16e->__release_weak();
        }
    };
    put<21>(&fr0, x0);
    Guard<decltype(c7_)> c7{c7_, true};
    c7.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    {
    auto c8_ = [&]() INLINE {
        Owner* x0_16e = fr10.m8;
        if (x0_16e) {
            x0_16e->__release_weak();
        }
    };
    Guard<decltype(c8_)> c8{c8_, true};
    sub_0ab6370(x0);
    sub_0ab6620(x0, &fr10);
    sub_0ab6c10(x0);
    sub_0ab6e30(x0);
    put<21>(&fr20, x0);
    c8.on = false;
    }
    x20_2 = fr20.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    {
    auto c9_ = [&]() INLINE {
        Owner* x0_16e = fr10.m8;
        if (x0_16e) {
            x0_16e->__release_weak();
        }
    };
    x0->v18();
    Guard<decltype(c9_)> c9{c9_, true};
    c9.on = false;
    }
    x0_10 = fr10.m8;
    if (x0_10) {
        x0_10->__release_weak();
    }
}
}

namespace at_ab5420 {
struct C_ab5420;
struct C_ab5420_1;
struct C_ab5420_2;
struct C_ab5420 {
    void sub_001de40();
    void f_ab5420();
    char _0[0x578];
    void* m578;
    Owner* m580;
    char _588[0x10];
    C_ab5420_1* m598;
    unsigned m5a0;
};
struct C_ab5420_1 {
    char _0[0x8];
    C_ab5420_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_ab5420_2 {
    void sub_10e98c0(unsigned);
};
void C_ab5420::f_ab5420() {
    C_ab5420_1* x8_1 = m598;
    if (x8_1 && m5a0 == x8_1->m130) {
        C_ab5420_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    Owner* x0_2 = m580;
    m578 = nullptr;
    m580 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    sub_001de40();
}
}

namespace at_ab56a0 {
struct C_ab56a0_1;
struct C_ab56a0_2;
struct C_ab56a0_0;
struct C_ab56a0_1 {
};
struct C_ab56a0_2 {
};
struct C_ab56a0_0 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1d0];
    C_ab56a0_1 m260;
    char _261[0x6f];
    C_ab56a0_2 m2d0;
    char _2d1[0x28f];
    unsigned char m560;
    char _561[0x27];
    unsigned long m588;
    char _590[0x18];
    float m5a8;
    unsigned short m5ac;
    char _5ae[0x2];
    unsigned short m5b0;
    unsigned char m5b2;
};
void sub_0ab5760(void*, unsigned);
void sub_0fb68e0(void*, void*);
void f_ab56a0(C_ab56a0_0* x0) {
    void* x21_1 = x0->m80;
    Owner* x20_1 = x0->m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
    }
    if (x21_1) {
        void* x0_1 = x0->m80;
        if (x0_1) {
            sub_0fb68e0(x0_1, &x0->m260);
        }
    }
    x0->m588 = 0xffff0000bf800000ul;
    x0->m5a8 = -1.0f;
    x0->m5ac = 65280;
    x0->m5b0 = 0;
    x0->m5b2 = 0;
    x0->m560 = 10;
    sub_0ab5760(&x0->m2d0, 0);
}
}

namespace at_ab6e30 {
struct C_ab6e30_4;
struct C_ab6e30_5;
struct C_ab6e30;
struct C_ab6e30_1;
struct C_ab6e30_2;
struct C_ab6e30_3;
struct C_ab6e30_4 {
};
struct C_ab6e30_5 {
};
struct C_ab6e30 {
    void f_ab6e30() noexcept;
    char _0[0x1b0];
    C_ab6e30_4 m1b0;
    char _1b1[0x11f];
    C_ab6e30_5 m2d0;
    char _2d1[0x297];
    C_ab6e30_1* m568;
    Owner* m570;
};
struct C_ab6e30_1 {
    void sub_0e3de50(void*);
};
struct C_ab6e30_2 {
    void sub_0e24ae0(void*, void*, void*);
    C_ab6e30_1* m0;
    Owner* m8;
};
struct C_ab6e30_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16dc506;
void C_ab6e30::f_ab6e30() noexcept {
    Owner* x19_2;
    C_ab6e30_1* x20_1;
    Owner* x20_2;
    void* x3_1;
    Owner* x8_4;
    C_ab6e30_2 fr10;
    C_ab6e30_3 fr0;
    fr0.m0 = &data_16dc506;
    x3_1 = &m1b0;
    fr0.m8 = 30;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    x20_1 = fr10.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_0e3de50(&m2d0);
    c4.on = false;
    }
    x8_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m568 = x20_1;
    x20_2 = m570;
    m570 = x8_4;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_ab6f80 {
struct C_ab6f80 {
    void f_ab6f80();
    char _0[0x588];
    unsigned long m588;
};
void C_ab6f80::f_ab6f80() {
    m588 = 0xa00003dcccccdul;
}
}

namespace at_ab6fa0 {
struct C_ab6fa0 {
    unsigned sub_0ab7ab0();
    void f_ab6fa0();
    char _0[0x560];
    unsigned char m560;
    char _561[0x2b];
    short m58c;
    short m58e;
    char _590[0x20];
    unsigned char m5b0;
};
void C_ab6fa0::f_ab6fa0() {
    unsigned x8_2;
    unsigned x8_3;
    if (m5b0 == 0) {
        goto Lab6fdc;
    }
n1:;
    x8_2 = (unsigned)m58c;
    if ((int)x8_2 < (int)m58e) {
        goto Lab6ff8;
    }
n2:;
    x8_3 = 2;
Lab6fcc:;
    m560 = x8_3;
Lab6fd0:;
    return;
Lab6fdc:;
    if (!(sub_0ab7ab0() >> 0 & 1)) {
        goto Lab6ff0;
    }
n3:;
    x8_3 = 5;
    goto Lab6fcc;
Lab6ff0:;
    m560 = 0;
    goto Lab6fd0;
Lab6ff8:;
    m58c = x8_2 + 1;
    goto Lab6fd0;
}
}

namespace at_ab70f0 {
struct C_ab70f0 {
    void sub_0ab7b10();
    void f_ab70f0(unsigned p1);
};
void C_ab70f0::f_ab70f0(unsigned p1) {
    if ((p1 & 255) == 4) {
        return;
    }
    sub_0ab7b10();
}
}

namespace at_ab7110 {
struct C_ab7110 {
    void f_ab7110();
    char _0[0x560];
    unsigned char m560;
    char _561[0x4f];
    unsigned char m5b0;
};
void C_ab7110::f_ab7110() {
    if (m5b0 != 0) {
        return;
    }
    m560 = 5;
}
}

namespace at_ab7150 {
struct C_ab7150;
struct C_ab7150_1;
struct C_ab7150_2;
struct C_ab7150_3;
struct C_ab7150 {
    void f_ab7150() noexcept;
    char _0[0x80];
    C_ab7150_1* m80;
    char _88[0x4d8];
    unsigned char m560;
    char _561[0x2b];
    short m58c;
    short m58e;
    char _590[0x22];
    unsigned char m5b2;
};
struct C_ab7150_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ab7150_2 {
    V4 m0;
};
struct C_ab7150_3 {
    V4 m0;
};
extern C_ab7150_3 data_1cc6e10;
void C_ab7150::f_ab7150() noexcept {
    V4 q0_3;
    C_ab7150_1* x20_1;
    unsigned x8_5;
    C_ab7150_1* x8_8;
    C_ab7150_2 fr0;
    if (m5b2 == 0) {
        goto Lab7184;
    }
Lab716c:;
    m560 = 5;
Lab7174:;
    return;
Lab7184:;
    x20_1 = m80;
    if (!x20_1) {
        goto Lab71fc;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lab71d0;
    }
n3:;
    fr0.m0 = vAdd(x20_1->mb0, vMake(0.0f, -0.02500000037252903f, 0.0f, 0.0f));
Lab71a8:;
    x20_1->sub_0fb6e00(&fr0);
Lab71b4:;
    x8_5 = (unsigned)m58c;
    if ((int)x8_5 >= (int)m58e) {
        goto Lab716c;
    }
n4:;
    m58c = x8_5 + 1;
    goto Lab7174;
Lab71d0:;
    x20_1->sub_0fb63e0();
    x8_8 = m80;
    q0_3 = x20_1->mb0;
    x20_1 = x8_8;
    fr0.m0 = vAdd(q0_3, vMake(0.0f, -0.02500000037252903f, 0.0f, 0.0f));
    if (x8_8) {
        goto Lab71a8;
    }
    goto Lab71b4;
Lab71fc:;
    fr0.m0 = vAdd(data_1cc6e10.m0, vMake(0.0f, -0.02500000037252903f, 0.0f, 0.0f));
    goto Lab71b4;
}
}

namespace at_ab7230 {
struct C_ab7230 {
    void f_ab7230();
    char _0[0x588];
    unsigned long m588;
};
void C_ab7230::f_ab7230() {
    m588 = 0x12c00003b5a740eul;
}
}

namespace at_ab7250 {
struct C_ab7250 {
    void f_ab7250();
    char _0[0x560];
    unsigned char m560;
    char _561[0x2b];
    short m58c;
    short m58e;
};
void C_ab7250::f_ab7250() {
    unsigned x8_1 = (unsigned)m58c;
    if ((int)x8_1 >= (int)m58e) {
        m560 = 6;
        return;
    }
    m58c = x8_1 + 1;
}
}

namespace at_ab7870 {
struct C_ab7870_2;
struct C_ab7870_0;
struct C_ab7870_1;
struct C_ab7870_3;
struct C_ab7870_4;
struct C_ab7870_2 {
    char _0[0x4];
    float m4;
};
struct C_ab7870_0 {
    char _0[0xb0];
    C_ab7870_2 mb0;
    char _b8[0x28];
    unsigned char me0;
};
struct C_ab7870_1 {
    char _0[0x80];
    C_ab7870_0* m80;
    char _88[0x1dc];
    float m264;
    char _268[0x75];
    unsigned char m2dd;
};
struct C_ab7870_3 {
    V4 m0;
};
struct C_ab7870_4 {
    char _0[0x80];
    void* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0x2f0];
    unsigned char m560;
    char _561[0x17];
    C_ab7870_1* m578;
    Owner* m580;
};
void sub_0ab4bc0(void*) noexcept;
bool sub_0ab7ab0(void*);
void sub_0fb63e0(void*);
void sub_0fb6e00(void*, void*);
extern C_ab7870_2 data_1cc6e10;
void f_ab7870(C_ab7870_4* x0) {
    V4 q1_3;
    Owner* x0_1;
    void* x0_3;
    Owner* x19_1;
    C_ab7870_0* x21_2;
    C_ab7870_1* x22_1;
    unsigned x8_2;
    C_ab7870_2* x8_4;
    C_ab7870_3 fr0;
    x0_1 = x0->m580;
    if (!x0_1) {
        goto lock2z;
    }
n1:;
    x19_1 = x0_1->lock();
    goto lock2y;
lock2z:;
    x19_1 = nullptr;
lock2y:;
    if (!x19_1) {
        goto lock2o;
    }
lock2g:;
    x22_1 = x0->m578;
    goto n2;
lock2o:;
    x22_1 = nullptr;
n2:;
    if (isAlive(Copy((const void*)x22_1, (Owner*)x19_1))) {
    } else {
        goto Lab7940;
    }
Lab78dc:;
    x8_2 = x22_1->m2dd;
    if (x8_2 != 4 && x8_2 != 2) {
        goto Lab7940;
    }
Lab78f0:;
    x21_2 = x22_1->m80;
    if (!x21_2) {
        goto Lab79a4;
    }
n7:;
    if (x21_2->me0 != 0) {
        goto Lab7978;
    }
Lab7900:;
    x8_4 = &x21_2->mb0;
Lab7904:;
    q1_3 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(-(x8_4->m4 - x22_1->m264)), 0, 4, 2, 3);
    fr0.m0 = vAdd(x0->m260, q1_3);
    x0_3 = x0->m80;
    if (!x0_3) {
        goto Lab795c;
    }
n9:;
    {
    auto c3_ = [&]() INLINE {
        sub_0ab4bc0(x19_1);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0fb6e00(x0_3, &fr0);
    c3.on = false;
    }
    goto Lab795c;
    x19_1 = nullptr;
Lab7940:;
    if (!sub_0ab7ab0(x0)) {
        goto Lab7958;
    }
n10:;
    x0->m560 = 5;
    goto Lab795c;
Lab7958:;
    x0->m560 = 0;
Lab795c:;
    sub_0ab4bc0(x19_1);
    return;
Lab7978:;
    [&]() INLINE noexcept { sub_0fb63e0(x21_2); }();
    goto Lab7900;
Lab79a4:;
    x8_4 = &data_1cc6e10;
    goto Lab7904;
}
}

namespace at_ab7ab0 {
struct C_ab7ab0;
struct C_ab7ab0_1;
struct C_ab7ab0_2;
struct C_ab7ab0 {
    unsigned f_ab7ab0() noexcept;
    char _0[0x80];
    C_ab7ab0_2* m80;
    char _88[0x1dc];
    float m264;
};
struct C_ab7ab0_1 {
    char _0[0x4];
    float m4;
};
struct C_ab7ab0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ab7ab0_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_ab7ab0_1 data_1cc6e10;
unsigned C_ab7ab0::f_ab7ab0() noexcept {
    C_ab7ab0_1* x8_2;
    C_ab7ab0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return x8_2->m4 < m264;
}
}

namespace at_ab7be0 {
struct C_ab7be0;
struct C_ab7be0_1;
struct C_ab7be0_2;
struct C_ab7be0_3;
struct C_ab7be0 {
    void f_ab7be0() noexcept;
    char _0[0x58];
    C_ab7be0_1* m58;
};
struct C_ab7be0_1 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*) noexcept;
};
struct C_ab7be0_2 {
    void* m0;
    unsigned long m8;
};
struct C_ab7be0_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_ab7be0::f_ab7be0() noexcept {
    C_ab7be0_1* x0_1;
    C_ab7be0_1* x0_3;
    C_ab7be0_1* x0_4;
    C_ab7be0_2 fr10;
    C_ab7be0_3 fr0;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    x0_1 = m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        x0_3 = m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            x0_4 = m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_ab8660 {
struct C_ab8660_0;
struct C_ab8660_1;
struct C_ab8660_0 {
    void* m0;
    Owner* m8;
};
struct C_ab8660_1 {
    void* m0;
    char _8[0x18];
    V4 m20;
};
void sub_0ab4bc0(void*);
void sub_0ab8730(void*, void*, V4);
LOCAL void f_ab8660(C_ab8660_0* x0, C_ab8660_1* x1) {
    Owner* x19_1;
    void* x21_2;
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
        sub_0ab8730(x21_2, x1->m0, x1->m20);
    }
    sub_0ab4bc0(x19_1);
}
}

namespace at_ab8b00 {
struct C_ab8b00_0;
struct C_ab8b00_1;
struct C_ab8b00_2;
struct C_ab8b00_0 {
    void* m0;
    Owner* m8;
};
struct C_ab8b00_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_ab8b00_2 {
    char _0[0x48];
    void* m48;
    void* m50;
};
void sub_0ab4bc0(void*);
void sub_0ab8c10(void*, void*, void*, bool);
LOCAL void f_ab8b00(C_ab8b00_0* x0, C_ab8b00_1* x1, C_ab8b00_2* x2, bool p3) {
    Owner* x19_1;
    void* x22_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        Owner* x23_2 = x1->m8;
        if (x23_2) {
            x23_2->__add_weak();
            sub_0ab8c10(x22_2, x2->m48, x2->m50, p3);
            x23_2->__release_weak();
        } else {
            sub_0ab8c10(x22_2, x2->m48, x2->m50, p3);
        }
    }
    sub_0ab4bc0(x19_1);
}
}

namespace at_abba30 {
struct C_abba30_1;
struct C_abba30;
struct C_abba30_1 {
    void sub_0abba70();
};
struct C_abba30 {
    void sub_0abbac0();
    void f_abba30();
    char _0[0x40];
    unsigned m40;
    char _44[0x41c];
    C_abba30_1 m460;
};
void C_abba30::f_abba30() {
    if (!(m40 >> 31 & 1)) {
        m460.sub_0abba70();
        sub_0abbac0();
        return;
    }
}
}

namespace at_abc350 {
struct C_abc350;
struct C_abc350_1;
struct C_abc350_2;
struct C_abc350 {
    void f_abc350();
    char _0[0x2b8];
    C_abc350_1* m2b8;
    char _2c0[0x18];
    C_abc350_2* m2d8;
};
struct C_abc350_1 {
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
struct C_abc350_2 {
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
void C_abc350::f_abc350() {
    m2b8->v21(0);
    m2d8->v21(0);
}
}

namespace at_abc3a0 {
struct C_abc3a0;
struct C_abc3a0_1;
struct C_abc3a0_2;
struct C_abc3a0 {
    void f_abc3a0();
    char _0[0x2b8];
    C_abc3a0_1* m2b8;
    char _2c0[0x18];
    C_abc3a0_2* m2d8;
};
struct C_abc3a0_1 {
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
struct C_abc3a0_2 {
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
void C_abc3a0::f_abc3a0() {
    m2b8->v21(1);
    m2d8->v21(0);
}
}

namespace at_abc4e0 {
struct C_abc4e0;
struct C_abc4e0_1;
struct C_abc4e0 {
    void sub_0abc940();
    void f_abc4e0();
    char _0[0x2b8];
    C_abc4e0_1* m2b8;
    char _2c0[0x32c];
    unsigned short m5ec;
    char _5ee[0x52];
    float m640;
    unsigned short m644;
    unsigned short m646;
};
struct C_abc4e0_1 {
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
void C_abc4e0::f_abc4e0() {
    float s0_2;
    m2b8->v21(1);
    sub_0abc940();
    unsigned x8_3 = m5ec;
    m646 = x8_3;
    if (x8_3 != 0) {
        s0_2 = 1.0f / (float)(int)(short)x8_3;
    } else {
        s0_2 = 0.0f;
    }
    m640 = s0_2;
    m644 = 0;
}
}

namespace at_abc550 {
struct C_abc550_4;
struct C_abc550_3;
struct C_abc550_5;
struct C_abc550;
struct C_abc550_1;
struct C_abc550_2;
struct C_abc550_4 {
    V4 sub_0abca60(void*, float);
};
struct C_abc550_3 {
    void sub_0abc020(unsigned);
};
struct C_abc550_5 {
};
struct C_abc550 {
    void sub_0abc940();
    void f_abc550();
    char _0[0x80];
    C_abc550_2* m80;
    char _88[0x3d8];
    C_abc550_3 m460;
    char _461[0x18f];
    C_abc550_4 m5f0;
    char _5f1[0xf];
    C_abc550_5 m600;
    char _601[0x3f];
    float m640;
    short m644;
    short m646;
};
struct C_abc550_1 {
    V4 m0;
};
struct C_abc550_2 {
    void sub_0fb6e00(void*);
};
void C_abc550::f_abc550() {
    C_abc550_1 fr0;
    unsigned x8_1 = (unsigned)m644;
    if ((int)x8_1 < (int)m646) {
        m644 = x8_1 + 1;
    }
    sub_0abc940();
    unsigned x8_2 = (unsigned)m646;
    float s0_2 = 0.0f;
    if (x8_2 != 0) {
        unsigned x9_2 = (unsigned)m644;
        if (x9_2 != 0) {
            if ((int)x9_2 < (int)x8_2) {
                s0_2 = (float)(int)x9_2 * m640;
            } else {
                s0_2 = 1.0f;
            }
        }
    }
    fr0.m0 = m5f0.sub_0abca60(&m600, s0_2);
    C_abc550_2* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb6e00(&fr0);
    }
    if ((int)m644 >= (int)m646) {
        m460.sub_0abc020(3);
    }
}
}

namespace at_abc610 {
struct C_abc610;
struct C_abc610_1;
struct C_abc610_2;
struct C_abc610 {
    void f_abc610();
    char _0[0x2b8];
    C_abc610_1* m2b8;
    char _2c0[0x18];
    C_abc610_2* m2d8;
    char _2e0[0x30e];
    unsigned short m5ee;
    char _5f0[0x50];
    float m640;
    unsigned short m644;
    unsigned short m646;
};
struct C_abc610_1 {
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
struct C_abc610_2 {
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
void C_abc610::f_abc610() {
    float s0_2;
    m2b8->v21(1);
    m2d8->v21(0);
    unsigned x8_5 = m5ee;
    m646 = x8_5;
    if (x8_5 != 0) {
        s0_2 = 1.0f / (float)(int)(short)x8_5;
    } else {
        s0_2 = 0.0f;
    }
    m640 = s0_2;
    m644 = 0;
}
}

namespace at_abc720 {
struct C_abc720;
struct C_abc720_1;
struct C_abc720_2;
struct C_abc720_3;
struct C_abc720_4;
struct C_abc720 {
    void f_abc720();
    char _0[0x2b8];
    C_abc720_3* m2b8;
    char _2c0[0x18];
    C_abc720_4* m2d8;
    char _2e0[0x18];
    C_abc720_1* m2f8;
    char _300[0x8];
    void* m308;
    Owner* m310;
    char _318[0x328];
    unsigned long m640;
};
struct C_abc720_1 {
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
struct C_abc720_2 {
    void* m0;
    Owner* m8;
};
struct C_abc720_3 {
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
struct C_abc720_4 {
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
void C_abc720::f_abc720() {
    C_abc720_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_abc720_2 fr0;
    x0_1 = m2f8;
    fr0.m0 = m308;
    x8_2 = m310;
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
    m2b8->v21(1);
    m2d8->v21(0);
    m640 = 0x1e00003d088889ul;
}
}

namespace at_abc840 {
struct C_abc840 {
    void f_abc840();
    char _0[0x644];
    short m644;
    short m646;
};
void C_abc840::f_abc840() {
    unsigned x8_1 = (unsigned)m644;
    if ((int)x8_1 >= (int)m646) {
        return;
    }
    m644 = x8_1 + 1;
}
}

namespace at_abd3e0 {
struct C_abd3e0;
struct C_abd3e0_1;
struct C_abd3e0_2;
struct C_abd3e0_3;
struct C_abd3e0 {
    void sub_0abd450(void*, void*, unsigned);
    void f_abd3e0(C_abd3e0_2* x1, void* x2, C_abd3e0_3* x3);
};
struct C_abd3e0_1 {
    void* m0;
    Owner* m8;
};
struct C_abd3e0_2 {
    void* m0;
    Owner* m8;
};
struct C_abd3e0_3 {
    unsigned char m0;
};
void C_abd3e0::f_abd3e0(C_abd3e0_2* x1, void* x2, C_abd3e0_3* x3) {
    Owner* x19_1;
    C_abd3e0_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0abd450(&fr0, x2, x3->m0);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_abd450 {
struct C_abd450;
struct C_abd450_1;
struct C_abd450_2;
struct C_abd450_3;
struct C_abd450_4;
struct C_abd450 {
    void f_abd450(C_abd450_3* x1, C_abd450_4* x2, unsigned p3);
    C_abd450_1* m0;
    Owner* m8;
};
struct C_abd450_1 {
    void sub_0abd510(void*, void*, unsigned);
};
struct C_abd450_2 {
    void sub_06a9360() noexcept;
};
struct C_abd450_3 {
    char _0[0x8];
    Owner* m8;
};
struct C_abd450_4 {
    char _0[0x48];
    void* m48;
    void* m50;
};
LOCAL void C_abd450::f_abd450(C_abd450_3* x1, C_abd450_4* x2, unsigned p3) {
    Owner* x0_1;
    C_abd450_1* x0_3;
    C_abd450_2* x19_1;
    Owner* x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_abd450_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_weak();
        }
        x19_1->sub_06a9360();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_weak();
        }
        cw.on = true;
        x0_3->sub_0abd510(x2->m48, x2->m50, p3 & 1);
        cw.on = false;
        if (x20_2) {
            x20_2->__release_weak();
        }
    }
    x19_1->sub_06a9360();
}
}

namespace at_abd9f0 {
struct C_abd9f0_0 {
    void* m0;
    Owner* m8;
};
void sub_0155730(void*);
void sub_06a9360(void*) noexcept;
LOCAL void f_abd9f0(C_abd9f0_0* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x9_1;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_06a9360(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        cw.on = true;
        sub_0155730(((char*)x1 + 32));
        cw.on = false;
    }
    sub_06a9360(x19_1);
}
}

namespace at_abdd50 {
struct C_abdd50;
struct C_abdd50_1;
struct C_abdd50_2;
struct C_abdd50 {
    void f_abdd50(C_abdd50_2* x1);
    char _0[0x630];
    void* m630;
    C_abdd50_1* m638;
};
struct C_abdd50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_abdd50_2 {
    void* m0;
    C_abdd50_1* m8;
};
void C_abdd50::f_abdd50(C_abdd50_2* x1) {
    void* x9_1 = x1->m0;
    C_abdd50_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_abdd50_1* x19_1 = m638;
    m630 = x9_1;
    m638 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_abddd0 {
struct C_abddd0;
struct C_abddd0_1;
struct C_abddd0_2;
struct C_abddd0 {
    void sub_0abbac0();
    V4 sub_0abcb30();
    void f_abddd0();
    char _0[0x80];
    C_abddd0_2* m80;
    char _88[0x548];
    unsigned long m5d0;
    float m5d8;
    char _5dc[0xc];
    unsigned m5e8;
};
struct C_abddd0_1 {
    V4 m0;
    void* m10;
    void* m18;
    Wide m20;
};
struct C_abddd0_2 {
    void sub_0fb68e0(void*);
};
void C_abddd0::f_abddd0() {
    C_abddd0_1 fr0;
    m5d0 = 1065353216;
    m5e8 = 0;
    m5d8 = 1.8f;
    V4 q0_1 = sub_0abcb30();
    fr0.m0 = q0_1;
    fr0.m18 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m10 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    put16(fr0.m20, *(Wide*)&nn::util::Vector3f::ConstantOne);
    C_abddd0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&fr0);
    }
    sub_0abbac0();
}
}

namespace at_abf440 {
struct C_abf440;
struct C_abf440_1;
struct C_abf440 {
    void sub_001de40();
    void f_abf440();
    char _0[0x480];
    void* m480;
    C_abf440_1* m488;
    void* m490;
    Owner* m498;
};
struct C_abf440_1 {
    void sub_0ac1ba0();
};
void sub_0ac1ba0(void*);
LOCAL void C_abf440::f_abf440() {
    Owner* x20_1 = m498;
    m490 = nullptr;
    m498 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_abf440_1* x0_1 = m488;
    m480 = nullptr;
    m488 = nullptr;
    x0_1->sub_0ac1ba0();
    sub_0ac1ba0(nullptr);
    sub_001de40();
}
}

namespace at_abfa70 {
struct C_abfa70;
struct C_abfa70_1;
struct C_abfa70 {
    void sub_0ac0bd0();
    void f_abfa70();
    char _0[0x250];
    C_abfa70_1* m250;
    char _258[0x65];
    unsigned char m2bd;
    char _2be[0x1e5];
    unsigned char m4a3;
};
struct C_abfa70_1 {
    void sub_0022fd0(unsigned);
    char _0[0x79];
    unsigned char m79;
};
void C_abfa70::f_abfa70() {
    if (m4a3 != 0) {
        C_abfa70_1* x0_1 = m250;
        if (x0_1 && x0_1->m79 != 4) {
            x0_1->sub_0022fd0(1);
        }
        if (m2bd == 1) {
            sub_0ac0bd0();
            return;
        }
        return;
    }
}
}

}
// family 0x0ab5160 _ZN3per9at_ab51608f_ab5160EPNS0_10C_ab5160_3E
// family 0x0ab5420 _ZN3per9at_ab54208C_ab54208f_ab5420Ev
// family 0x0ab56a0 _ZN3per9at_ab56a08f_ab56a0EPNS0_10C_ab56a0_0E
// family 0x0ab6e30 _ZN3per9at_ab6e308C_ab6e308f_ab6e30Ev
// family 0x0ab6f80 _ZN3per9at_ab6f808C_ab6f808f_ab6f80Ev
// family 0x0ab6fa0 _ZN3per9at_ab6fa08C_ab6fa08f_ab6fa0Ev
// family 0x0ab70f0 _ZN3per9at_ab70f08C_ab70f08f_ab70f0Ej
// family 0x0ab7110 _ZN3per9at_ab71108C_ab71108f_ab7110Ev
// family 0x0ab7150 _ZN3per9at_ab71508C_ab71508f_ab7150Ev
// family 0x0ab7230 _ZN3per9at_ab72308C_ab72308f_ab7230Ev
// family 0x0ab7250 _ZN3per9at_ab72508C_ab72508f_ab7250Ev
// family 0x0ab7870 _ZN3per9at_ab78708f_ab7870EPNS0_10C_ab7870_4E
// family 0x0ab7ab0 _ZN3per9at_ab7ab08C_ab7ab08f_ab7ab0Ev
// family 0x0ab7be0 _ZN3per9at_ab7be08C_ab7be08f_ab7be0Ev
// family 0x0ab8660 _ZN3per9at_ab86608f_ab8660EPNS0_10C_ab8660_0EPNS0_10C_ab8660_1E
// family 0x0ab8b00 _ZN3per9at_ab8b008f_ab8b00EPNS0_10C_ab8b00_0EPNS0_10C_ab8b00_1EPNS0_10C_ab8b00_2Eb
// family 0x0abba30 _ZN3per9at_abba308C_abba308f_abba30Ev
// family 0x0abc350 _ZN3per9at_abc3508C_abc3508f_abc350Ev
// family 0x0abc3a0 _ZN3per9at_abc3a08C_abc3a08f_abc3a0Ev
// family 0x0abc4e0 _ZN3per9at_abc4e08C_abc4e08f_abc4e0Ev
// family 0x0abc550 _ZN3per9at_abc5508C_abc5508f_abc550Ev
// family 0x0abc610 _ZN3per9at_abc6108C_abc6108f_abc610Ev
// family 0x0abc720 _ZN3per9at_abc7208C_abc7208f_abc720Ev
// family 0x0abc840 _ZN3per9at_abc8408C_abc8408f_abc840Ev
// family 0x0abd3e0 _ZN3per9at_abd3e08C_abd3e08f_abd3e0EPNS0_10C_abd3e0_2EPvPNS0_10C_abd3e0_3E
// family 0x0abd450 _ZN3per9at_abd4508C_abd4508f_abd450EPNS0_10C_abd450_3EPNS0_10C_abd450_4Ej
// family 0x0abd9f0 _ZN3per9at_abd9f08f_abd9f0EPNS0_10C_abd9f0_0EPv
// family 0x0abdd50 _ZN3per9at_abdd508C_abdd508f_abdd50EPNS0_10C_abdd50_2E
// family 0x0abddd0 _ZN3per9at_abddd08C_abddd08f_abddd0Ev
// family 0x0abf440 _ZN3per9at_abf4408C_abf4408f_abf440Ev
// family 0x0abfa70 _ZN3per9at_abfa708C_abfa708f_abfa70Ev
