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
#include "actor/random.h"

namespace per {
namespace at_384050 {
struct C_384050;
struct C_384050_2;
struct C_384050_1;
struct C_384050 {
    void f_384050();
    C_384050_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_384050_2 {
};
struct C_384050_1 {
    char _0[0x48];
    C_384050_2 m48;
};
extern C_384050_1 data_1b7e278;
void C_384050::f_384050() {
    m40 = nullptr;
    m0 = &data_1b7e278;
    m8 = &data_1b7e278.m48;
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

namespace at_386340 {
struct C_386340_8;
struct C_386340_6;
struct C_386340_2;
struct C_386340_4;
struct C_386340;
struct C_386340_1;
struct C_386340_3;
struct C_386340_5;
struct C_386340_7;
struct C_386340_8 {
    void sub_0384050();
};
struct C_386340_6 {
    void sub_0fd3b20();
};
struct C_386340_2 {
    void sub_03829d0();
};
struct C_386340_4 {
};
struct C_386340 {
    void sub_0382f00();
    void f_386340();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    C_386340_2 m1010;
    char _1011[0x137];
    C_386340_3* m1148;
    char _1150[0x8];
    Owner* m1158;
    char _1160[0x8];
    Owner* m1168;
    char _1170[0x8];
    Owner* m1178;
    char _1180[0x8];
    Owner* m1188;
    char _1190[0x8];
    Owner* m1198;
    char _11a0[0x8];
    Owner* m11a8;
    char _11b0[0x8];
    Owner* m11b8;
    char _11c0[0x8];
    Owner* m11c8;
    char _11d0[0x8];
    Owner* m11d8;
    char _11e0[0x8];
    Owner* m11e8;
    char _11f0[0x8];
    Owner* m11f8;
    void* m1200;
    char _1208[0x8];
    C_386340_4 m1210;
    char _1211[0x1f];
    C_386340_1* m1230;
    char _1238[0x378];
    C_386340_5* m15b0;
    char _15b8[0x68];
    C_386340_6 m1620;
    char _1621[0x177];
    C_386340_7* m1798;
    C_386340_8 m17a0;
    char _17a1[0x7f];
    Owner* m1820;
};
struct C_386340_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_386340_3 {
    void sub_0382970();
};
struct C_386340_5 {
    void sub_0381990();
};
struct C_386340_7 {
    void sub_03845e0();
};
extern char data_1b52ef0;
extern char data_1b7e0e8;
void C_386340::f_386340() {
    Owner* x20_1 = m1820;
    m0 = &data_1b7e0e8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m17a0.sub_0384050();
    m1798->sub_03845e0();
    m1620.sub_0fd3b20();
    m15b0->sub_0381990();
    C_386340_1* x0_5 = m1230;
    m1200 = &data_1b52ef0;
    if ((void*)&m1210 != (void*)x0_5) {
        if (x0_5) {
            x0_5->v5();
        }
    } else {
        x0_5->v4();
    }
    Owner* x20_2 = m11f8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m11e8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m11d8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m11c8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m11b8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m11a8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1198;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1188;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1178;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1168;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1158;
    if (x20_12) {
        x20_12->__release_shared();
    }
    m1148->sub_0382970();
    m1010.sub_03829d0();
    Owner* x20_13 = m1008;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = mff8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    sub_0382f00();
}
}

namespace at_38b3f0 {
struct C_38b3f0;
struct C_38b3f0_1;
struct C_38b3f0_2;
struct C_38b3f0_3;
struct C_38b3f0 {
    void sub_001de40();
    void f_38b3f0();
    char _0[0x15a8];
    void* m15a8;
    C_38b3f0_3* m15b0;
    char _15b8[0x1d8];
    C_38b3f0_1* m1790;
    C_38b3f0_2* m1798;
};
struct C_38b3f0_1 {
    void sub_038e870();
};
struct C_38b3f0_2 {
    void sub_03845e0();
};
struct C_38b3f0_3 {
    void sub_0381990();
};
void sub_0381990(void*);
void sub_03845e0(void*);
LOCAL void C_38b3f0::f_38b3f0() {
    C_38b3f0_1* x0_1 = m1790;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_038e870(); }();
        m1790 = nullptr;
        C_38b3f0_2* x0_2 = m1798;
        m1798 = nullptr;
        x0_2->sub_03845e0();
        sub_03845e0(nullptr);
    }
    m15a8 = nullptr;
    C_38b3f0_3* x0_4 = m15b0;
    m15b0 = nullptr;
    x0_4->sub_0381990();
    sub_0381990(nullptr);
    sub_001de40();
}
}

namespace at_38c110 {
struct C_38c110;
struct C_38c110_1;
struct C_38c110_2;
struct C_38c110_3;
struct C_38c110_4;
struct C_38c110_5;
struct C_38c110_6;
struct C_38c110_7;
struct C_38c110_8;
struct C_38c110_9;
struct C_38c110_10;
struct C_38c110_11;
struct C_38c110_12;
struct C_38c110_13;
struct C_38c110_14;
struct C_38c110 {
    void f_38c110(bool p1) noexcept;
    char _0[0xff0];
    C_38c110_1* mff0;
    char _ff8[0x8];
    C_38c110_2* m1000;
    char _1008[0x138];
    C_38c110_3* m1140;
    char _1148[0x8];
    C_38c110_4* m1150;
    char _1158[0x8];
    C_38c110_5* m1160;
    char _1168[0x8];
    C_38c110_6* m1170;
    char _1178[0x8];
    C_38c110_7* m1180;
    char _1188[0x8];
    C_38c110_8* m1190;
    char _1198[0x8];
    C_38c110_9* m11a0;
    char _11a8[0x8];
    C_38c110_10* m11b0;
    char _11b8[0x8];
    C_38c110_11* m11c0;
    char _11c8[0x8];
    C_38c110_12* m11d0;
    char _11d8[0x8];
    C_38c110_13* m11e0;
    char _11e8[0x8];
    C_38c110_14* m11f0;
};
struct C_38c110_1 {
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
struct C_38c110_2 {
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
struct C_38c110_3 {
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
struct C_38c110_4 {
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
struct C_38c110_5 {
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
struct C_38c110_6 {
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
struct C_38c110_7 {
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
struct C_38c110_8 {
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
struct C_38c110_9 {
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
struct C_38c110_10 {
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
struct C_38c110_11 {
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
struct C_38c110_12 {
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
struct C_38c110_13 {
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
struct C_38c110_14 {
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
void C_38c110::f_38c110(bool p1) noexcept {
    C_38c110_1* x0_1 = mff0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = (p1 == 0 ? x0_1->m40 & 0xfffffffe : x0_1->m40 | 1);
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_38c110_2* x0_2 = m1000;
    bool x8_6 = isActive((const void*)x0_2);
    x0_2->m40 = (p1 == 0 ? x0_2->m40 & 0xfffffffe : x0_2->m40 | 1);
    if (x8_6 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    C_38c110_3* x0_3 = m1140;
    bool x8_11 = isActive((const void*)x0_3);
    x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
    if (x8_11 != isActive((const void*)x0_3)) {
        x0_3->v10();
    }
    C_38c110_4* x0_4 = m1150;
    bool x8_16 = isActive((const void*)x0_4);
    x0_4->m40 = (p1 == 0 ? x0_4->m40 & 0xfffffffe : x0_4->m40 | 1);
    if (x8_16 != isActive((const void*)x0_4)) {
        x0_4->v10();
    }
    C_38c110_5* x0_5 = m1160;
    bool x8_21 = isActive((const void*)x0_5);
    x0_5->m40 = (p1 == 0 ? x0_5->m40 & 0xfffffffe : x0_5->m40 | 1);
    if (x8_21 != isActive((const void*)x0_5)) {
        x0_5->v10();
    }
    C_38c110_6* x0_6 = m1170;
    bool x8_26 = isActive((const void*)x0_6);
    x0_6->m40 = (p1 == 0 ? x0_6->m40 & 0xfffffffe : x0_6->m40 | 1);
    if (x8_26 != isActive((const void*)x0_6)) {
        x0_6->v10();
    }
    C_38c110_7* x0_7 = m1180;
    bool x8_31 = isActive((const void*)x0_7);
    x0_7->m40 = (p1 == 0 ? x0_7->m40 & 0xfffffffe : x0_7->m40 | 1);
    if (x8_31 != isActive((const void*)x0_7)) {
        x0_7->v10();
    }
    C_38c110_8* x0_8 = m1190;
    bool x8_36 = isActive((const void*)x0_8);
    x0_8->m40 = (p1 == 0 ? x0_8->m40 & 0xfffffffe : x0_8->m40 | 1);
    if (x8_36 != isActive((const void*)x0_8)) {
        x0_8->v10();
    }
    C_38c110_9* x0_9 = m11a0;
    bool x8_41 = isActive((const void*)x0_9);
    x0_9->m40 = (p1 == 0 ? x0_9->m40 & 0xfffffffe : x0_9->m40 | 1);
    if (x8_41 != isActive((const void*)x0_9)) {
        x0_9->v10();
    }
    C_38c110_10* x0_10 = m11b0;
    bool x8_46 = isActive((const void*)x0_10);
    x0_10->m40 = (p1 == 0 ? x0_10->m40 & 0xfffffffe : x0_10->m40 | 1);
    if (x8_46 != isActive((const void*)x0_10)) {
        x0_10->v10();
    }
    C_38c110_11* x0_11 = m11c0;
    bool x8_51 = isActive((const void*)x0_11);
    x0_11->m40 = (p1 == 0 ? x0_11->m40 & 0xfffffffe : x0_11->m40 | 1);
    if (x8_51 != isActive((const void*)x0_11)) {
        x0_11->v10();
    }
    C_38c110_12* x0_12 = m11d0;
    bool x8_56 = isActive((const void*)x0_12);
    x0_12->m40 = (p1 == 0 ? x0_12->m40 & 0xfffffffe : x0_12->m40 | 1);
    if (x8_56 != isActive((const void*)x0_12)) {
        x0_12->v10();
    }
    C_38c110_13* x0_13 = m11e0;
    bool x8_61 = isActive((const void*)x0_13);
    x0_13->m40 = (p1 == 0 ? x0_13->m40 & 0xfffffffe : x0_13->m40 | 1);
    if (x8_61 != isActive((const void*)x0_13)) {
        x0_13->v10();
    }
    C_38c110_14* x0_14 = m11f0;
    bool x8_66 = isActive((const void*)x0_14);
    x0_14->m40 = (p1 == 0 ? x0_14->m40 & 0xfffffffe : x0_14->m40 | 1);
    if (x8_66 != isActive((const void*)x0_14)) {
        x0_14->v10();
    }
}
}

namespace at_38d550 {
struct C_38d550_0 {
    void* m0;
    Owner* m8;
};
void sub_0381990(void*) noexcept;
void sub_038d620(void*);
LOCAL void f_38d550(C_38d550_0* x0) {
    Owner* x0_1;
    Owner* x19_1;
    void* x20_2;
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
        sub_0381990(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_038d620(x20_2);
        cw.on = false;
    }
    sub_0381990(x19_1);
}
}

namespace at_38df40 {
struct C_38df40_1;
struct C_38df40;
struct C_38df40_1 {
    void sub_038bf50(unsigned);
};
struct C_38df40 {
    void f_38df40(float s0, float s1);
    char _0[0x1200];
    C_38df40_1 m1200;
    char _1201[0xc];
    unsigned char m120d;
    char _120e[0x402];
    float m1610;
    float m1614;
    char _1618[0x172];
    unsigned char m178a;
};
void C_38df40::f_38df40(float s0, float s1) {
    m1610 = s0;
    m1614 = s1;
    m178a = 1;
    C_38df40_1* x0_1 = &m1200;
    unsigned long x8_2 = m120d;
    if ((unsigned)x8_2 != 13) {
        if ((unsigned)x8_2 == 0) {
            x0_1->sub_038bf50(0);
            return;
        }
        return;
    }
    x0_1->sub_038bf50(13);
}
}

namespace at_38ef00 {
struct C_38ef00;
struct C_38ef00_1;
struct C_38ef00_2;
struct C_38ef00 {
    void f_38ef00(C_38ef00_2* x1);
    char _0[0x15a8];
    void* m15a8;
    C_38ef00_1* m15b0;
};
struct C_38ef00_1 {
    void sub_0381990();
};
struct C_38ef00_2 {
    void* m0;
    C_38ef00_1* m8;
};
LOCAL void C_38ef00::f_38ef00(C_38ef00_2* x1) {
    void* x8_1 = x1->m0;
    C_38ef00_1* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    m15a8 = x8_1;
    C_38ef00_1* x8_2 = m15b0;
    m15b0 = x9_1;
    x8_2->sub_0381990();
}
}

namespace at_38ef40 {
struct C_38ef40;
struct C_38ef40_1;
struct C_38ef40_2;
struct C_38ef40_3;
struct C_38ef40_4;
struct C_38ef40 {
    void f_38ef40() noexcept;
    char _0[0x80];
    C_38ef40_2* m80;
    char _88[0x1520];
    C_38ef40_4* m15a8;
    char _15b0[0x1d8];
    unsigned char m1788;
    unsigned char m1789;
};
struct C_38ef40_1 {
    char _0[0x8];
    float m8;
};
struct C_38ef40_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_38ef40_1 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_38ef40_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_38ef40_1 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_38ef40_4 {
    char _0[0x80];
    C_38ef40_3* m80;
};
extern C_38ef40_1 data_1cc6e10;
void C_38ef40::f_38ef40() noexcept {
    C_38ef40_1* x8_2;
    C_38ef40_1* x8_5;
    C_38ef40_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    float s8_1 = x8_2->m8;
    C_38ef40_3* x20_2 = m15a8->m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x8_5 = &x20_2->mb0;
    } else {
        x8_5 = &data_1cc6e10;
    }
    if (s8_1 < x8_5->m8) {
        m1788 = 1;
    }
    m1789 = 0;
}
}

namespace at_38f810 {
struct C_38f810_1;
struct C_38f810;
struct C_38f810_1 {
};
struct C_38f810 {
    void sub_03995f0(unsigned);
    void f_38f810();
    char _0[0x15a0];
    C_38f810_1 m15a0;
};
void C_38f810::f_38f810() {
    sub_03995f0(0);
    timerStart(&m15a0, randomNext() % 61 + 120);
}
}

namespace at_38f8a0 {
struct C_38f8a0_4;
struct C_38f8a0_5;
struct C_38f8a0;
struct C_38f8a0_1;
struct C_38f8a0_2;
struct C_38f8a0_3;
struct C_38f8a0_4 {
    void sub_038bf50(unsigned);
};
struct C_38f8a0_5 {
};
struct C_38f8a0 {
    bool sub_0399550(float);
    void sub_03995f0(unsigned);
    unsigned sub_039a420();
    void sub_039a5b0();
    void f_38f8a0();
    char _0[0x80];
    C_38f8a0_3* m80;
    char _88[0xf78];
    C_38f8a0_2* m1000;
    char _1008[0x1f8];
    C_38f8a0_4 m1200;
    char _1201[0x39f];
    C_38f8a0_5 m15a0;
    char _15a1[0x3];
    short m15a4;
    short m15a6;
    char _15a8[0x10];
    unsigned m15b8;
    char _15bc[0x24];
    float m15e0;
    float m15e4;
    float m15e8;
    char _15ec[0x14];
    V4 m1600;
    char _1610[0x174];
    unsigned m1784;
};
struct C_38f8a0_1 {
    V4 m0;
};
struct C_38f8a0_2 {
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
    virtual void v27(float);
};
struct C_38f8a0_3 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_38f8a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_38f8a0_1 data_1cc6e10;
void C_38f8a0::f_38f8a0() {
    C_38f8a0_1* x8_8;
    C_38f8a0_2* x0_1 = m1000;
    x0_1->v27(m15e0 / 0.07500000298023224f);
    bool x0_3 = sub_0399550(m15e0);
    C_38f8a0_3* x20_1 = m80;
    if (x0_3) {
        if (x20_1) {
            x20_1->sub_0fb6e00(&m1600);
        }
        m15b8 = -m15b8;
        sub_03995f0(0);
        return;
    }
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_8 = &x20_1->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    V4 q0_5 = vSub(m1600, x8_8->m0);
    if (!(vGet(vDot(q0_5, q0_5), 0) <= 1.440000057220459f)) {
        if ((int)m15a4 >= (int)m15a6) {
            unsigned x8_11 = sub_039a420() & 255;
            if (x8_11 != 2) {
                if (x8_11 != 1) {
                    if (x8_11 == 0) {
                        sub_039a5b0();
                        return;
                    }
                    return;
                }
                m1784 = m1784 + 1;
                m1200.sub_038bf50(6);
                return;
            }
            timerStart(&m15a0, randomNext() % 61 + 120);
            return;
        }
        return;
    }
    m15e4 = 0.016667f;
    m15e8 = 0.05f;
}
}

namespace at_38fa60 {
struct C_38fa60;
struct C_38fa60_1;
struct C_38fa60 {
    void f_38fa60();
    char _0[0x1000];
    C_38fa60_1* m1000;
};
struct C_38fa60_1 {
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
    virtual void v27(float);
};
void C_38fa60::f_38fa60() {
    m1000->v27(1.0f);
}
}

namespace at_38fbc0 {
struct C_38fbc0_1;
struct C_38fbc0;
struct C_38fbc0_1 {
    void sub_038bf50(unsigned);
};
struct C_38fbc0 {
    void f_38fbc0();
    char _0[0x1200];
    C_38fbc0_1 m1200;
    char _1201[0x3a3];
    short m15a4;
    short m15a6;
};
void C_38fbc0::f_38fbc0() {
    if ((int)m15a4 < (int)m15a6) {
        return;
    }
    m1200.sub_038bf50(2);
}
}

}
// family 0x0384050 _ZN3per9at_3840508C_3840508f_384050Ev
// family 0x0386340 _ZN3per9at_3863408C_3863408f_386340Ev
// family 0x038b3f0 _ZN3per9at_38b3f08C_38b3f08f_38b3f0Ev
// family 0x038c110 _ZN3per9at_38c1108C_38c1108f_38c110Eb
// family 0x038d550 _ZN3per9at_38d5508f_38d550EPNS0_10C_38d550_0E
// family 0x038df40 _ZN3per9at_38df408C_38df408f_38df40Eff
// family 0x038ef00 _ZN3per9at_38ef008C_38ef008f_38ef00EPNS0_10C_38ef00_2E
// family 0x038ef40 _ZN3per9at_38ef408C_38ef408f_38ef40Ev
// family 0x038f810 _ZN3per9at_38f8108C_38f8108f_38f810Ev
// family 0x038f8a0 _ZN3per9at_38f8a08C_38f8a08f_38f8a0Ev
// family 0x038fa60 _ZN3per9at_38fa608C_38fa608f_38fa60Ev
// family 0x038fbc0 _ZN3per9at_38fbc08C_38fbc08f_38fbc0Ev
