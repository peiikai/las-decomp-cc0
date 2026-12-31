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
#include "actor/length.h"

namespace per {
namespace at_3f0a30 {
struct C_3f0a30_0;
struct C_3f0a30_1;
struct C_3f0a30_2;
struct C_3f0a30_0 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x142e];
    C_3f0a30_1* m14d0;
};
struct C_3f0a30_1 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_3f0a30_2 {
    char _0[0x8];
    C_3f0a30_0* m8;
    Owner* m10;
};
void sub_0154460(void*, unsigned);
void sub_03dd7d0(void*) noexcept;
LOCAL void f_3f0a30(C_3f0a30_2* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_3f0a30_0* x21_2;
    C_3f0a30_1* x8_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_03dd7d0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x8_2 = x21_2->m14d0;
        if ((int)*(short*)((char*)x8_2 + 196) >= (int)*(short*)((char*)x8_2 + 198)) {
            x8_2->mc0 = 0xa00003dcccccdul;
            cw.on = true;
            sub_0154460(((char*)x2 + 32), x21_2->ma0);
            cw.on = false;
        }
    }
    sub_03dd7d0(x19_1);
}
}

namespace at_3f2f30 {
struct C_3f2f30;
struct C_3f2f30_1;
struct C_3f2f30_2;
struct C_3f2f30_3;
struct C_3f2f30_4;
struct C_3f2f30 {
    unsigned f_3f2f30();
    void* m0;
    void* m8;
};
struct C_3f2f30_1 {
    void* m0;
    void* m8;
};
struct C_3f2f30_2 {
    char _0[0x4b8];
    C_3f2f30_3* m4b8;
    Owner* m4c0;
};
struct C_3f2f30_3 {
    char _0[0x80];
    C_3f2f30_4* m80;
};
struct C_3f2f30_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_3f2f30_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_3f2f30_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_3f2f30::f_3f2f30() {
    unsigned x19_2;
    C_3f2f30_1* x8_5;
    C_3f2f30_2* x20_1 = (C_3f2f30_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_3f2f30_3* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (!x22_1) {
        x19_2 = 0;
    } else {
        C_3f2f30_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x8_5 = &x21_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        m8 = x8_5->m8;
        m0 = x8_5->m0;
        x19_2 = 1;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_3f32f0 {
struct C_3f32f0;
struct C_3f32f0_1;
struct C_3f32f0_2;
struct C_3f32f0_3;
struct C_3f32f0 {
    void f_3f32f0(unsigned p1);
    char _0[0x1480];
    C_3f32f0_1* m1480;
    char _1488[0x8];
    C_3f32f0_2* m1490;
    char _1498[0x8];
    C_3f32f0_3* m14a0;
};
struct C_3f32f0_1 {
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
struct C_3f32f0_2 {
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
struct C_3f32f0_3 {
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
void C_3f32f0::f_3f32f0(unsigned p1) {
    C_3f32f0_1* x0_1;
    C_3f32f0_2* x0_2;
    C_3f32f0_2* x0_2a;
    C_3f32f0_1* x0_3;
    C_3f32f0_1* x0_3a;
    C_3f32f0_1* x0_4;
    C_3f32f0_2* x0_5;
    switch ((unsigned long)p1 & 255) {
    case 0: goto L3f3324;
    case 1: goto L3f3358;
    case 2: goto L3f336c;
    case 3: goto L3f33a8;
    default: goto L3f334c;
    }
L3f3324:;
    x0_1 = m1480;
    x0_1->v21(0);
    x0_2 = m1490;
    x0_2->v21(0);
    goto L3f33ccn;
L3f334c:;
    return;
L3f3358:;
    x0_3 = m1480;
    x0_3->v21(1);
    goto L3f33b8n;
L3f336c:;
    x0_4 = m1480;
    x0_4->v21(0);
    x0_5 = m1490;
    x0_5->v21(0);
    m14a0->v21(1);
    return;
L3f33a8:;
    x0_3a = m1480;
    x0_3a->v21(0);
L3f33b8n:;
    x0_2a = m1490;
    x0_2a->v21(1);
L3f33ccn:;
    m14a0->v21(0);
}
}

namespace at_3f33f0 {
struct C_3f33f0;
struct C_3f33f0_1;
struct C_3f33f0_2;
struct C_3f33f0 {
    unsigned f_3f33f0() noexcept;
    char _0[0x80];
    C_3f33f0_2* m80;
    char _88[0x16c8];
    V4 m1750;
};
struct C_3f33f0_1 {
    V4 m0;
};
struct C_3f33f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_3f33f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_3f33f0_1 data_1cc6e10;
unsigned C_3f33f0::f_3f33f0() noexcept {
    C_3f33f0_1* x8_2;
    C_3f33f0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m1750);
    V4 q0_3 = vMul(q0_2, q0_2);
    V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
    return vGet(vPair2(q0_4, q0_4), 0) <= 1.5625f;
}
}

namespace at_3f4050 {
struct C_3f4050;
struct C_3f4050_1;
struct C_3f4050_2;
struct C_3f4050 {
    unsigned f_3f4050() noexcept;
    char _0[0x80];
    C_3f4050_2* m80;
    char _88[0x16b8];
    V4 m1740;
    V4 m1750;
};
struct C_3f4050_1 {
    V4 m0;
};
struct C_3f4050_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_3f4050_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_3f4050_1 data_1cc6e10;
unsigned C_3f4050::f_3f4050() noexcept {
    V4 q0_1;
    C_3f4050_1* x8_2;
    V4 q1_1 = m1740;
    V4 q2_1 = m1750;
    C_3f4050_2* x19_1 = m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
            q2_1 = q2_1;
            q1_1 = q1_1;
        }
        q0_1 = m1740;
        x8_2 = &x19_1->mb0;
    } else {
        q0_1 = q1_1;
        x8_2 = &data_1cc6e10;
    }
    V4 q1_2 = vSub(q1_1, q2_1);
    V4 q1_3 = vMul(q1_2, q1_2);
    V4 q1_4 = vMix2(q1_3, q1_3, 0, 2);
    V4 q0_2 = vSub(q0_1, x8_2->m0);
    V4 q0_3 = vMul(q0_2, q0_2);
    V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
    return vGet(vPair2(q0_4, q0_4), 0) >= vGet(vPair2(q1_4, q1_4), 0);
}
}

namespace at_3f6890 {
struct C_3f6890;
struct C_3f6890_2;
struct C_3f6890_1;
struct C_3f6890 {
    void f_3f6890();
    C_3f6890_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_3f6890_2 {
};
struct C_3f6890_1 {
    char _0[0x48];
    C_3f6890_2 m48;
};
extern C_3f6890_1 data_1b84668;
void C_3f6890::f_3f6890() {
    m40 = nullptr;
    m0 = &data_1b84668;
    m8 = &data_1b84668.m48;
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

namespace at_3f8e40 {
struct C_3f8e40_25;
struct C_3f8e40_23;
struct C_3f8e40_22;
struct C_3f8e40_20;
struct C_3f8e40;
struct C_3f8e40_1;
struct C_3f8e40_2;
struct C_3f8e40_3;
struct C_3f8e40_4;
struct C_3f8e40_5;
struct C_3f8e40_6;
struct C_3f8e40_7;
struct C_3f8e40_8;
struct C_3f8e40_9;
struct C_3f8e40_10;
struct C_3f8e40_11;
struct C_3f8e40_12;
struct C_3f8e40_13;
struct C_3f8e40_14;
struct C_3f8e40_15;
struct C_3f8e40_16;
struct C_3f8e40_17;
struct C_3f8e40_18;
struct C_3f8e40_19;
struct C_3f8e40_21;
struct C_3f8e40_24;
struct C_3f8e40_25 {
    void sub_03f6890();
};
struct C_3f8e40_23 {
    void sub_03f8a70();
};
struct C_3f8e40_22 {
    void sub_015ae50();
};
struct C_3f8e40_20 {
};
struct C_3f8e40 {
    void sub_041d6e0();
    void f_3f8e40();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_3f8e40_20 m1000;
    char _1001[0x1f];
    C_3f8e40_19* m1020;
    char _1028[0x490];
    C_3f8e40_21* m14b8;
    char _14c0[0x8];
    Owner* m14c8;
    char _14d0[0x8];
    Owner* m14d8;
    char _14e0[0x10];
    C_3f8e40_22 m14f0;
    char _14f1[0x13f];
    C_3f8e40_23 m1630;
    char _1631[0x1b7];
    Owner* m17e8;
    char _17f0[0x8];
    C_3f8e40_24* m17f8;
    C_3f8e40_25 m1800;
    char _1801[0x97];
    C_3f8e40_18* m1898;
    C_3f8e40_17* m18a0;
    C_3f8e40_16* m18a8;
    C_3f8e40_15* m18b0;
    C_3f8e40_14* m18b8;
    C_3f8e40_13* m18c0;
    C_3f8e40_12* m18c8;
    C_3f8e40_11* m18d0;
    C_3f8e40_10* m18d8;
    C_3f8e40_9* m18e0;
    C_3f8e40_8* m18e8;
    C_3f8e40_7* m18f0;
    C_3f8e40_6* m18f8;
    C_3f8e40_5* m1900;
    C_3f8e40_4* m1908;
    C_3f8e40_3* m1910;
    C_3f8e40_2* m1918;
    C_3f8e40_1* m1920;
    char _1928[0x1360];
    Owner* m2c88;
};
struct C_3f8e40_1 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_2 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_3 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_4 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_5 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_6 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_7 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_8 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_9 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_10 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_11 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_12 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_13 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_14 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_15 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_16 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_17 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_18 {
    virtual void v0();
    virtual void v1();
};
struct C_3f8e40_19 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_3f8e40_21 {
    void sub_041bef0();
};
struct C_3f8e40_24 {
    void sub_03f6e10();
};
extern char data_1b52ef0;
extern char data_1b843d8;
void C_3f8e40::f_3f8e40() {
    Owner* x20_1 = m2c88;
    m0 = &data_1b843d8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_3f8e40_1* x0_1 = m1920;
    m1920 = nullptr;
    if (x0_1) {
        x0_1->v1();
    }
    C_3f8e40_2* x0_2 = m1918;
    m1918 = nullptr;
    if (x0_2) {
        x0_2->v1();
    }
    C_3f8e40_3* x0_3 = m1910;
    m1910 = nullptr;
    if (x0_3) {
        x0_3->v1();
    }
    C_3f8e40_4* x0_4 = m1908;
    m1908 = nullptr;
    if (x0_4) {
        x0_4->v1();
    }
    C_3f8e40_5* x0_5 = m1900;
    m1900 = nullptr;
    if (x0_5) {
        x0_5->v1();
    }
    C_3f8e40_6* x0_6 = m18f8;
    m18f8 = nullptr;
    if (x0_6) {
        x0_6->v1();
    }
    C_3f8e40_7* x0_7 = m18f0;
    m18f0 = nullptr;
    if (x0_7) {
        x0_7->v1();
    }
    C_3f8e40_8* x0_8 = m18e8;
    m18e8 = nullptr;
    if (x0_8) {
        x0_8->v1();
    }
    C_3f8e40_9* x0_9 = m18e0;
    m18e0 = nullptr;
    if (x0_9) {
        x0_9->v1();
    }
    C_3f8e40_10* x0_10 = m18d8;
    m18d8 = nullptr;
    if (x0_10) {
        x0_10->v1();
    }
    C_3f8e40_11* x0_11 = m18d0;
    m18d0 = nullptr;
    if (x0_11) {
        x0_11->v1();
    }
    C_3f8e40_12* x0_12 = m18c8;
    m18c8 = nullptr;
    if (x0_12) {
        x0_12->v1();
    }
    C_3f8e40_13* x0_13 = m18c0;
    m18c0 = nullptr;
    if (x0_13) {
        x0_13->v1();
    }
    C_3f8e40_14* x0_14 = m18b8;
    m18b8 = nullptr;
    if (x0_14) {
        x0_14->v1();
    }
    C_3f8e40_15* x0_15 = m18b0;
    m18b0 = nullptr;
    if (x0_15) {
        x0_15->v1();
    }
    C_3f8e40_16* x0_16 = m18a8;
    m18a8 = nullptr;
    if (x0_16) {
        x0_16->v1();
    }
    C_3f8e40_17* x0_17 = m18a0;
    m18a0 = nullptr;
    if (x0_17) {
        x0_17->v1();
    }
    C_3f8e40_18* x0_18 = m1898;
    m1898 = nullptr;
    if (x0_18) {
        x0_18->v1();
    }
    m1800.sub_03f6890();
    m17f8->sub_03f6e10();
    Owner* x20_2 = m17e8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1630.sub_03f8a70();
    m14f0.sub_015ae50();
    Owner* x20_3 = m14d8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m14c8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m14b8->sub_041bef0();
    C_3f8e40_19* x0_24p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_24p) {
        if (x0_24p) {
            x0_24p->v5();
        }
    } else {
        x0_24p->v4();
    }
    sub_041d6e0();
}
}

namespace at_3f9410 {
struct C_3f9410;
struct C_3f9410_1;
struct C_3f9410_2;
struct C_3f9410_3;
struct C_3f9410 {
    void f_3f9410();
    char _0[0x17f0];
    C_3f9410_2* m17f0;
};
struct C_3f9410_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_3f9410_2 {
    void sub_03fe2f0(void*);
};
struct C_3f9410_3 {
    void* m0;
    C_3f9410* m8;
    char _10[0x10];
    C_3f9410_1* m20;
    char _28[0x8];
};
extern char data_1b84820;
void C_3f9410::f_3f9410() {
    C_3f9410_1* x0_2p;
    C_3f9410_2* x8_1;
    C_3f9410_3 fr0;
    x8_1 = m17f0;
    fr0.m0 = &data_1b84820;
    fr0.m8 = this;
    fr0.m20 = (C_3f9410_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_3f9410_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x8_1->sub_03fe2f0(&fr0);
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

namespace at_3f94c0 {
struct C_3f94c0;
struct C_3f94c0_1;
struct C_3f94c0_2;
struct C_3f94c0_3;
struct C_3f94c0_4;
struct C_3f94c0_5;
struct C_3f94c0_6;
struct C_3f94c0 {
    void sub_001de40();
    void f_3f94c0();
    char _0[0x17f0];
    C_3f94c0_5* m17f0;
    C_3f94c0_6* m17f8;
    char _1800[0x1490];
    C_3f94c0_1* m2c90;
    unsigned m2c98;
    char _2c9c[0x4];
    C_3f94c0_3* m2ca0;
    unsigned m2ca8;
};
struct C_3f94c0_1 {
    char _0[0x8];
    C_3f94c0_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_3f94c0_2 {
    void sub_10e98c0(unsigned);
};
struct C_3f94c0_3 {
    char _0[0x8];
    C_3f94c0_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_3f94c0_4 {
    void sub_10e98c0(unsigned);
};
struct C_3f94c0_5 {
    void sub_03fdc10();
};
struct C_3f94c0_6 {
    void sub_03f6e10();
};
void sub_03f6e10(void*);
LOCAL void C_3f94c0::f_3f94c0() {
    C_3f94c0_1* x8_1 = m2c90;
    if (x8_1 && m2c98 == x8_1->m130) {
        C_3f94c0_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    C_3f94c0_3* x8_2 = m2ca0;
    if (x8_2 && m2ca8 == x8_2->m130) {
        C_3f94c0_4* x0_2 = x8_2->m8;
        if (x0_2) {
            x0_2->sub_10e98c0(x8_2->m58);
        }
    }
    C_3f94c0_5* x0_3 = m17f0;
    if (x0_3) {
        [&]() INLINE noexcept { x0_3->sub_03fdc10(); }();
    }
    m17f0 = nullptr;
    C_3f94c0_6* x0_4 = m17f8;
    m17f8 = nullptr;
    x0_4->sub_03f6e10();
    sub_03f6e10(nullptr);
    sub_001de40();
}
}

namespace at_3f9a20 {
struct C_3f9a20_6;
struct C_3f9a20_5;
struct C_3f9a20;
struct C_3f9a20_1;
struct C_3f9a20_2;
struct C_3f9a20_3;
struct C_3f9a20_4;
struct C_3f9a20_7;
struct C_3f9a20_8;
struct C_3f9a20_9;
struct C_3f9a20_10;
struct C_3f9a20_11;
struct C_3f9a20_12;
struct C_3f9a20_13;
struct C_3f9a20_14;
struct C_3f9a20_15;
struct C_3f9a20_16;
struct C_3f9a20_17;
struct C_3f9a20_18;
struct C_3f9a20_19;
struct C_3f9a20_20;
struct C_3f9a20_21;
struct C_3f9a20_22;
struct C_3f9a20_23;
struct C_3f9a20_6 {
    void sub_03fa760(unsigned);
};
struct C_3f9a20_5 {
};
struct C_3f9a20 {
    void f_3f9a20();
    char _0[0x80];
    C_3f9a20_1* m80;
    C_3f9a20_4* m88;
    char _90[0x1d0];
    C_3f9a20_5 m260;
    char _261[0xd8f];
    C_3f9a20_6 mff0;
    char _ff1[0x4cf];
    C_3f9a20_3* m14c0;
    char _14c8[0x3c8];
    unsigned short m1890;
    char _1892[0x6];
    C_3f9a20_2* m1898;
    C_3f9a20_7* m18a0;
    C_3f9a20_8* m18a8;
    C_3f9a20_9* m18b0;
    C_3f9a20_10* m18b8;
    C_3f9a20_11* m18c0;
    C_3f9a20_12* m18c8;
    C_3f9a20_13* m18d0;
    C_3f9a20_14* m18d8;
    C_3f9a20_15* m18e0;
    C_3f9a20_16* m18e8;
    C_3f9a20_17* m18f0;
    C_3f9a20_18* m18f8;
    C_3f9a20_19* m1900;
    C_3f9a20_20* m1908;
    C_3f9a20_21* m1910;
    C_3f9a20_22* m1918;
    C_3f9a20_23* m1920;
};
struct C_3f9a20_1 {
    void sub_0fb68e0(void*);
};
struct C_3f9a20_2 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_3 {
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
struct C_3f9a20_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_3f9a20_7 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_8 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_9 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_10 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_11 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_12 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_13 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_14 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_15 {
    void sub_03fa530(unsigned);
};
struct C_3f9a20_16 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_17 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_18 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_19 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_20 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_21 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_22 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
struct C_3f9a20_23 {
    float sub_03fa530(unsigned);
    void sub_03fa5c0(unsigned, float);
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_3f9a20::f_3f9a20() {
    C_3f9a20_1* x0_1;
    C_3f9a20_2* x0_2;
    C_3f9a20_3* x0_28;
    C_3f9a20_4* x20_1;
    C_3f9a20_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L3f9a68;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L3f9c0c;
    }
L3f9a68:;
    if (!x21_1) {
        goto L3f9a7c;
    }
L3f9a6c:;
    x0_1 = m80;
    if (!x0_1) {
        goto L3f9a7c;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L3f9a7c:;
    x0_2 = m1898;
    m1890 = 1028;
    x0_2->sub_03fa530(0);
    m18a0->sub_03fa530(0);
    m18a8->sub_03fa530(0);
    m18b0->sub_03fa530(0);
    m18b8->sub_03fa530(0);
    m18c0->sub_03fa530(0);
    m18c8->sub_03fa530(0);
    m18d0->sub_03fa530(0);
    m18d8->sub_03fa530(0);
    m18e0->sub_03fa530(0);
    m18e8->sub_03fa530(0);
    m18e8->sub_03fa5c0(0, 0.0f);
    m18f0->sub_03fa530(0);
    m18f0->sub_03fa5c0(0, 0.0f);
    m18f8->sub_03fa530(0);
    m18f8->sub_03fa5c0(0, 0.0f);
    m1900->sub_03fa530(0);
    m1900->sub_03fa5c0(0, 0.0f);
    m1908->sub_03fa530(0);
    m1908->sub_03fa5c0(0, 0.0f);
    m1910->sub_03fa530(0);
    m1910->sub_03fa5c0(0, 0.0f);
    m1918->sub_03fa530(0);
    m1918->sub_03fa5c0(0, 0.0f);
    m1920->sub_03fa530(0);
    m1920->sub_03fa5c0(0, 0.0f);
    x0_28 = m14c0;
    x0_28->v24();
    mff0.sub_03fa760(18);
    return;
L3f9c0c:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L3f9a6c;
    }
    goto L3f9a7c;
}
}

namespace at_3fa300 {
struct C_3fa300;
struct C_3fa300_1;
struct C_3fa300 {
    void sub_03fa310(void*, void*, unsigned);
    void f_3fa300(void* x1, void* x2, unsigned p3);
    char _0[0x14c0];
    C_3fa300_1* m14c0;
};
struct C_3fa300_1 {
    char _0[0xc0];
    void* mc0;
};
void C_3fa300::f_3fa300(void* x1, void* x2, unsigned p3) {
    m14c0->mc0 = nullptr;
    sub_03fa310(x1, x2, p3 & 1);
}
}

namespace at_3faca0 {
struct C_3faca0_4;
struct C_3faca0;
struct C_3faca0_1;
struct C_3faca0_2;
struct C_3faca0_3;
struct C_3faca0_5;
struct C_3faca0_6;
struct C_3faca0_7;
struct C_3faca0_8;
struct C_3faca0_9;
struct C_3faca0_10;
struct C_3faca0_11;
struct C_3faca0_12;
struct C_3faca0_13;
struct C_3faca0_14;
struct C_3faca0_4 {
};
struct C_3faca0 {
    void sub_03fb070();
    void sub_03fb430();
    void f_3faca0();
    char _0[0x80];
    C_3faca0_3* m80;
    Owner* m88;
    char _90[0xf60];
    C_3faca0_4 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x4c2];
    C_3faca0_2* m14c0;
    char _14c8[0x3d8];
    C_3faca0_5* m18a0;
    C_3faca0_6* m18a8;
    C_3faca0_7* m18b0;
    C_3faca0_8* m18b8;
    C_3faca0_9* m18c0;
    char _18c8[0x60];
    unsigned char m1928;
};
struct C_3faca0_1 {
    float sub_03fa760(unsigned);
    void sub_03fb020();
};
struct C_3faca0_2 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_3faca0_3 {
    void sub_0fb6b70();
};
struct C_3faca0_5 {
    void sub_03fa5c0(unsigned, float);
    char _0[0x80];
    C_3faca0_10* m80;
};
struct C_3faca0_6 {
    void sub_03fa5c0(unsigned, float);
    char _0[0x80];
    C_3faca0_11* m80;
};
struct C_3faca0_7 {
    void sub_03fa5c0(unsigned, float);
    char _0[0x80];
    C_3faca0_12* m80;
};
struct C_3faca0_8 {
    void sub_03fa5c0(unsigned, float);
    char _0[0x80];
    C_3faca0_13* m80;
};
struct C_3faca0_9 {
    void sub_03fa5c0(unsigned, float);
    char _0[0x80];
    C_3faca0_14* m80;
};
struct C_3faca0_10 {
    float sub_00e84b0(unsigned, unsigned);
};
struct C_3faca0_11 {
    float sub_00e84b0(unsigned, unsigned);
};
struct C_3faca0_12 {
    float sub_00e84b0(unsigned, unsigned);
};
struct C_3faca0_13 {
    float sub_00e84b0(unsigned, unsigned);
};
struct C_3faca0_14 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_3faca0::f_3faca0() {
    C_3faca0_1* ad0;
    C_3faca0_2* x0_5;
    unsigned x0_6;
    Owner* x19_2;
    unsigned x1_1;
    C_3faca0_3* x20_2;
    bool x21_1;
    unsigned char x8_9;
    ad0 = (C_3faca0_1*)&mff0;
    x1_1 = mffd;
    if (x1_1 != 19) {
        x0_5 = m14c0;
        x8_9 = topStep(x0_5->mcc);
        if (x0_5->mdb < x8_9) {
            x0_6 = x0_5->sub_01310e0(x1_1);
            if (mffd != (unsigned char)x0_6) {
                ad0->sub_03fa760(x0_6);
                if ((x0_6 & 255) == 17) {
                    m18a0->sub_03fa5c0(5, 0.05000000074505806f);
                    m18a0->m80->sub_00e84b0(0, 0);
                    m18a8->sub_03fa5c0(5, 0.05000000074505806f);
                    m18a8->m80->sub_00e84b0(0, 0);
                    m18b0->sub_03fa5c0(5, 0.05000000074505806f);
                    m18b0->m80->sub_00e84b0(0, 0);
                    m18b8->sub_03fa5c0(5, 0.05000000074505806f);
                    m18b8->m80->sub_00e84b0(0, 0);
                    m18c0->sub_03fa5c0(5, 0.05000000074505806f);
                    m18c0->m80->sub_00e84b0(0, 0);
                }
            }
        }
    }
    ad0->sub_03fb020();
    if (mffd != 19 && m1928 != 0) {
        sub_03fb070();
    }
    sub_03fb430();
    x20_2 = m80;
    x19_2 = m88;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        auto cw_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x20_2->sub_0fb6b70();
        cw.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_3fcd50 {
struct C_3fcd50;
struct C_3fcd50_1;
struct C_3fcd50_2;
struct C_3fcd50 {
    void f_3fcd50();
    char _0[0x2ca0];
    C_3fcd50_1* m2ca0;
    unsigned m2ca8;
};
struct C_3fcd50_1 {
    char _0[0x8];
    C_3fcd50_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_3fcd50_2 {
    void sub_10e98c0(unsigned);
};
void C_3fcd50::f_3fcd50() {
    C_3fcd50_1* x8_1 = m2ca0;
    if (!x8_1 || m2ca8 != x8_1->m130) {
        return;
    }
    C_3fcd50_2* x0_1 = x8_1->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_1->m58);
        return;
    }
}
}

namespace at_3fcdd0 {
struct C_3fcdd0;
struct C_3fcdd0_1;
struct C_3fcdd0_2;
struct C_3fcdd0_3;
struct C_3fcdd0_4;
struct C_3fcdd0 {
    void f_3fcdd0(C_3fcdd0_4* x1);
    char _0[0x2ca0];
    C_3fcdd0_2* m2ca0;
    unsigned m2ca8;
};
struct C_3fcdd0_1 {
    void sub_03fd350(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_3fcdd0_2 {
    char _0[0x60];
    C_3fcdd0_3* m60;
    C_3fcdd0_3* m68;
    char _70[0xb0];
    void* m120;
    unsigned long m128;
    unsigned m130;
    char _134[0x25];
    unsigned char m159;
};
struct C_3fcdd0_3 {
    void sub_10e0dd0(void*);
};
struct C_3fcdd0_4 {
    V4 m0;
};
extern char data_16ce462;
void C_3fcdd0::f_3fcdd0(C_3fcdd0_4* x1) {
    C_3fcdd0_1 fr0;
    C_3fcdd0_2* x19_1 = m2ca0;
    if (!x19_1 || m2ca8 != x19_1->m130) {
        fr0.m0 = &data_16ce462;
        fr0.m8 = 28;
        fr0.sub_03fd350(x1, &m2ca0);
    } else {
        *(V4*)&fr0 = x1->m0;
        if (x19_1->m159 != 0) {
            C_3fcdd0_3* x0_1 = x19_1->m60;
            if (!x0_1) {
                x0_1 = x19_1->m68;
            }
            x0_1->sub_10e0dd0(&fr0);
            x19_1->m128 = fr0.m8;
            x19_1->m120 = fr0.m0;
        }
    }
}
}

namespace at_3fd480 {
struct C_3fd480;
struct C_3fd480_1;
struct C_3fd480_2;
struct C_3fd480 {
    void f_3fd480();
    char _0[0x1890];
    unsigned char m1890;
    char _1891[0x7];
    C_3fd480_2* m1898;
    char _18a0[0x28];
    C_3fd480_1* m18c8;
};
struct C_3fd480_1 {
    char _0[0x100];
    V4 m100;
};
struct C_3fd480_2 {
    char _0[0x100];
    V4 m100;
};
void sub_03fd4d0(unsigned, void*, V4);
void sub_03fd610(unsigned, void*, V4);
void C_3fd480::f_3fd480() {
    V4 q0_1 = m1898->m100;
    unsigned long x0_1 = m1890;
    sub_03fd4d0((unsigned)x0_1, &m1898, q0_1);
    C_3fd480_1* x8_4 = m18c8;
    unsigned x0_2 = m1890;
    sub_03fd610(x0_2, &m18c8, x8_4->m100);
}
}

namespace at_3feef0 {
struct C_3feef0;
struct C_3feef0_2;
struct C_3feef0_1;
struct C_3feef0 {
    void f_3feef0();
    char _0[0x8];
    C_3feef0_1* m8;
};
struct C_3feef0_2 {
    void sub_03fa760(unsigned);
};
struct C_3feef0_1 {
    char _0[0xff0];
    C_3feef0_2 mff0;
    char _ff1[0x1cc0];
    unsigned char m2cb1;
};
void C_3feef0::f_3feef0() {
    C_3feef0_1* x8_1 = m8;
    x8_1->m2cb1 = 0;
    x8_1->mff0.sub_03fa760(0);
}
}

namespace at_3fef10 {
struct C_3fef10;
struct C_3fef10_1;
struct C_3fef10_2;
struct C_3fef10 {
    void sub_0409960(unsigned, void*);
    void f_3fef10();
};
struct C_3fef10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_3fef10_2 {
    void* m0;
    unsigned long m8;
    char _10[0x10];
    C_3fef10_1* m20;
    char _28[0x8];
};
extern char data_1b85de8;
void C_3fef10::f_3fef10() {
    C_3fef10_1* x0_1p;
    C_3fef10_2 fr0;
    fr0.m0 = &data_1b85de8;
    fr0.m8 = 1;
    fr0.m20 = (C_3fef10_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_3fef10_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0409960(38, &fr0);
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

}
// family 0x03f0a30 _ZN3per9at_3f0a308f_3f0a30EPNS0_10C_3f0a30_2EPvS3_
// family 0x03f2f30 _ZN3per9at_3f2f308C_3f2f308f_3f2f30Ev
// family 0x03f32f0 _ZN3per9at_3f32f08C_3f32f08f_3f32f0Ej
// family 0x03f33f0 _ZN3per9at_3f33f08C_3f33f08f_3f33f0Ev
// family 0x03f4050 _ZN3per9at_3f40508C_3f40508f_3f4050Ev
// family 0x03f6890 _ZN3per9at_3f68908C_3f68908f_3f6890Ev
// family 0x03f8e40 _ZN3per9at_3f8e408C_3f8e408f_3f8e40Ev
// family 0x03f9410 _ZN3per9at_3f94108C_3f94108f_3f9410Ev
// family 0x03f94c0 _ZN3per9at_3f94c08C_3f94c08f_3f94c0Ev
// family 0x03f9a20 _ZN3per9at_3f9a208C_3f9a208f_3f9a20Ev
// family 0x03fa300 _ZN3per9at_3fa3008C_3fa3008f_3fa300EPvS2_j
// family 0x03faca0 _ZN3per9at_3faca08C_3faca08f_3faca0Ev
// family 0x03fcd50 _ZN3per9at_3fcd508C_3fcd508f_3fcd50Ev
// family 0x03fcdd0 _ZN3per9at_3fcdd08C_3fcdd08f_3fcdd0EPNS0_10C_3fcdd0_4E
// family 0x03fd480 _ZN3per9at_3fd4808C_3fd4808f_3fd480Ev
// family 0x03feef0 _ZN3per9at_3feef08C_3feef08f_3feef0Ev
// family 0x03fef10 _ZN3per9at_3fef108C_3fef108f_3fef10Ev
