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
namespace at_2b0920 {
struct C_2b0920;
struct C_2b0920_1;
struct C_2b0920_2;
struct C_2b0920_3;
struct C_2b0920 {
    unsigned f_2b0920();
    C_2b0920_2* m0;
    Owner* m8;
};
struct C_2b0920_1 {
    void sub_02942a0() noexcept;
};
struct C_2b0920_2 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2bfe];
    C_2b0920_3* m2ca0;
};
struct C_2b0920_3 {
    void sub_00f0980();
};
unsigned C_2b0920::f_2b0920() {
    Owner* x0_1;
    C_2b0920_1* x0_2;
    C_2b0920_1* x19_1;
    unsigned x20_2;
    C_2b0920_2* x8_1;
    auto cw_ = [&]() INLINE {
        x19_1->sub_02942a0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto L2b0968;
    }
n1:;
    x0_2 = (C_2b0920_1*)x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L2b096c;
    }
n2:;
    x8_1 = m0;
    if (!x8_1) {
        goto L2b096c;
    }
n3:;
    if (x8_1->ma0 != 109) {
        goto L2b0960;
    }
n4:;
    cw.on = true;
    x8_1->m2ca0->sub_00f0980();
    cw.on = false;
L2b0960:;
    x20_2 = 0;
    goto L2b0970;
L2b0968:;
    x19_1 = nullptr;
L2b096c:;
    x20_2 = 1;
L2b0970:;
    x19_1->sub_02942a0();
    return x20_2;
}
}

namespace at_2b0c20 {
struct C_2b0c20_1;
struct C_2b0c20_0;
struct C_2b0c20_1 {
    void sub_0154460(unsigned);
};
struct C_2b0c20_0 {
    char _0[0x20];
    C_2b0c20_1 m20;
};
void f_2b0c20(void* x0, void* x1, C_2b0c20_0* x2) {
    x2->m20.sub_0154460(99);
}
}

namespace at_2b11e0 {
struct C_2b11e0_1;
struct C_2b11e0;
struct C_2b11e0_1 {
    void sub_02b11f0(void*);
};
struct C_2b11e0 {
    void f_2b11e0(void* x1, void* x2);
    char _0[0x8];
    C_2b11e0_1 m8;
};
void C_2b11e0::f_2b11e0(void* x1, void* x2) {
    m8.sub_02b11f0(x2);
}
}

namespace at_2b11f0 {
struct C_2b11f0_0;
struct C_2b11f0_1;
struct C_2b11f0_0 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2b1a];
    unsigned char m2bbc;
};
struct C_2b11f0_1 {
    C_2b11f0_0* m0;
    Owner* m8;
};
void sub_0154460(void*, unsigned);
void sub_02942a0(void*) noexcept;
LOCAL void f_2b11f0(C_2b11f0_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_2b11f0_0* x21_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_02942a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_2->m2bbc = 1;
        cw.on = true;
        sub_0154460(((char*)x1 + 32), x21_2->ma0);
        cw.on = false;
    }
    sub_02942a0(x19_1);
}
}

namespace at_2b1670 {
struct C_2b1670_0;
struct C_2b1670_1;
struct C_2b1670_0 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2b19];
    unsigned char m2bbb;
};
struct C_2b1670_1 {
    C_2b1670_0* m0;
    Owner* m8;
};
void sub_0154460(void*, unsigned);
void sub_02942a0(void*) noexcept;
LOCAL void f_2b1670(C_2b1670_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_2b1670_0* x21_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_02942a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_2->m2bbb = 1;
        cw.on = true;
        sub_0154460(((char*)x1 + 32), x21_2->ma0);
        cw.on = false;
    }
    sub_02942a0(x19_1);
}
}

namespace at_2b1850 {
struct C_2b1850;
struct C_2b1850_6;
struct C_2b1850_1;
struct C_2b1850_2;
struct C_2b1850_3;
struct C_2b1850_4;
struct C_2b1850_5;
struct C_2b1850 {
    unsigned long f_2b1850(void* x1, C_2b1850_5* x2);
    char _0[0x8];
    C_2b1850_3* m8;
    Owner* m10;
};
struct C_2b1850_6 {
};
struct C_2b1850_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_02942a0() noexcept;
    C_2b1850_6 m8;
};
struct C_2b1850_2 {
    void sub_00f0c40(void*);
};
struct C_2b1850_3 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x5c];
    unsigned short ma0;
    char _a2[0x2bfe];
    C_2b1850_2* m2ca0;
};
struct C_2b1850_4 {
    char _0[0xc];
    unsigned char mc;
    unsigned char md;
};
struct C_2b1850_5 {
    char _0[0x20];
    C_2b1850_4* m20;
};
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned long C_2b1850::f_2b1850(void* x1, C_2b1850_5* x2) {
    Owner* x0_1;
    C_2b1850_1* x0_2;
    C_2b1850_2* x0_3;
    C_2b1850_1* x19_1;
    unsigned long x20_2;
    C_2b1850_3* x21_2;
    unsigned long x21_3;
    unsigned x22_1;
    void* x8_1;
    C_2b1850_4* x8_4;
    unsigned x8_7;
    auto cw_ = [&]() INLINE {
        x19_1->sub_02942a0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m10;
    if (!x0_1) {
        goto L2b190c;
    }
n1:;
    x0_2 = (C_2b1850_1*)x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L2b1910;
    }
n2:;
    x21_2 = m8;
    x8_1 = &x19_1->m8;
    __atomic_fetch_add((unsigned long*)x8_1, 1, __ATOMIC_RELAXED);
    if (!x21_2 || x21_2->m43 >> 6 & 1) {
        goto L2b18dc;
    }
n4:;
    x22_1 = x21_2->ma0;
    if (!__atomic_fetch_sub((unsigned long*)x8_1, 1, __ATOMIC_ACQ_REL)) {
        goto L2b1960;
    }
n5:;
    if (x22_1 != 109) {
        goto L2b1910;
    }
L2b18c0:;
    x0_3 = x21_2->m2ca0;
    if (!x0_3) {
        goto L2b18d0;
    }
n7:;
    cw.on = true;
    x0_3->sub_00f0c40(x2);
    cw.on = false;
L2b18d0:;
    x20_2 = 0;
    x21_3 = 3;
    goto L2b1944;
L2b18dc:;
    if (__atomic_fetch_sub((unsigned long*)x8_1, 1, __ATOMIC_ACQ_REL)) {
        goto L2b1910;
    }
n8:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    goto L2b1910;
L2b190c:;
    x19_1 = nullptr;
L2b1910:;
    x8_4 = x2->m20;
    x8_7 = x8_4->mc == 5 | x8_4->md == 21;
    x20_2 = ((unsigned long)x8_7 ^ 1) << 8;
    x21_3 = (x8_7 != 0 ? 3 : 1);
L2b1944:;
    x19_1->sub_02942a0();
    return x20_2 | x21_3;
L2b1960:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x22_1 == 109) {
        goto L2b18c0;
    }
    goto L2b1910;
}
}

namespace at_2b1af0 {
struct C_2b1af0_0;
struct C_2b1af0_1;
struct C_2b1af0_0 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2b18];
    unsigned char m2bba;
};
struct C_2b1af0_1 {
    C_2b1af0_0* m0;
    Owner* m8;
};
void sub_0154460(void*, unsigned);
void sub_02942a0(void*) noexcept;
LOCAL void f_2b1af0(C_2b1af0_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_2b1af0_0* x21_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_02942a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_2->m2bba = 1;
        cw.on = true;
        sub_0154460(((char*)x1 + 32), x21_2->ma0);
        cw.on = false;
    }
    sub_02942a0(x19_1);
}
}

namespace at_2b1f70 {
struct C_2b1f70_0;
struct C_2b1f70_1;
struct C_2b1f70_0 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2b17];
    unsigned char m2bb9;
};
struct C_2b1f70_1 {
    C_2b1f70_0* m0;
    Owner* m8;
};
void sub_0154460(void*, unsigned);
void sub_02942a0(void*) noexcept;
LOCAL void f_2b1f70(C_2b1f70_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_2b1f70_0* x21_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_02942a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_2->m2bb9 = 1;
        cw.on = true;
        sub_0154460(((char*)x1 + 32), x21_2->ma0);
        cw.on = false;
    }
    sub_02942a0(x19_1);
}
}

namespace at_2b4230 {
struct C_2b4230;
struct C_2b4230_1;
struct C_2b4230_2;
struct C_2b4230_3;
struct C_2b4230_4;
struct C_2b4230_5;
struct C_2b4230 {
    void f_2b4230(bool p1) noexcept;
    char _0[0x14a8];
    C_2b4230_1* m14a8;
    char _14b0[0x8];
    C_2b4230_2* m14b8;
    char _14c0[0x8];
    C_2b4230_3* m14c8;
    char _14d0[0x8];
    C_2b4230_4* m14d8;
    char _14e0[0x8];
    C_2b4230_5* m14e8;
};
struct C_2b4230_1 {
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
struct C_2b4230_2 {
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
struct C_2b4230_3 {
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
struct C_2b4230_4 {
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
struct C_2b4230_5 {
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
void C_2b4230::f_2b4230(bool p1) noexcept {
    C_2b4230_1* x0_1 = m14a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = (p1 == 0 ? x0_1->m40 & 0xfffffffe : x0_1->m40 | 1);
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_2b4230_2* x0_2 = m14b8;
    bool x8_6 = isActive((const void*)x0_2);
    x0_2->m40 = (p1 == 0 ? x0_2->m40 & 0xfffffffe : x0_2->m40 | 1);
    if (x8_6 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    C_2b4230_3* x0_3 = m14c8;
    bool x8_11 = isActive((const void*)x0_3);
    x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
    if (x8_11 != isActive((const void*)x0_3)) {
        x0_3->v10();
    }
    C_2b4230_4* x0_4 = m14d8;
    bool x8_16 = isActive((const void*)x0_4);
    x0_4->m40 = (p1 == 0 ? x0_4->m40 & 0xfffffffe : x0_4->m40 | 1);
    if (x8_16 != isActive((const void*)x0_4)) {
        x0_4->v10();
    }
    C_2b4230_5* x0_5 = m14e8;
    bool x8_21 = isActive((const void*)x0_5);
    x0_5->m40 = (p1 == 0 ? x0_5->m40 & 0xfffffffe : x0_5->m40 | 1);
    if (x8_21 != isActive((const void*)x0_5)) {
        x0_5->v10();
    }
}
}

namespace at_2b4490 {
struct C_2b4490_1;
struct C_2b4490;
struct C_2b4490_1 {
    void sub_02a0840(unsigned);
};
struct C_2b4490 {
    void sub_02b4230(unsigned);
    void f_2b4490();
    char _0[0xff0];
    C_2b4490_1 mff0;
};
void C_2b4490::f_2b4490() {
    sub_02b4230(1);
    mff0.sub_02a0840(0);
}
}

namespace at_2b4c40 {
struct C_2b4c40;
struct C_2b4c40_1;
struct C_2b4c40 {
    V4 f_2b4c40() noexcept;
    char _0[0x264];
    float m264;
    char _268[0x1380];
    C_2b4c40_1* m15e8;
};
struct C_2b4c40_1 {
    void sub_0fb63e0();
    char _0[0xb4];
    float mb4;
    char _b8[0x28];
    unsigned char me0;
};
V4 C_2b4c40::f_2b4c40() noexcept {
    C_2b4c40_1* x20_1 = m15e8;
    if (x20_1->me0 != 0) {
        x20_1->sub_0fb63e0();
    }
    float s0_2 = x20_1->mb4 - m264;
    return vOne((s0_2 > 0.0f ? -s0_2 : 0.0f));
}
}

namespace at_2ba180 {
struct C_2ba180;
struct C_2ba180_1;
struct C_2ba180 {
    void f_2ba180();
    char _0[0x12b0];
    C_2ba180_1* m12b0;
};
struct C_2ba180_1 {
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
void C_2ba180::f_2ba180() {
    m12b0->v21(0);
}
}

namespace at_2bc1b0 {
struct C_2bc1b0;
struct C_2bc1b0_1;
struct C_2bc1b0_2;
struct C_2bc1b0 {
    void f_2bc1b0();
    char _0[0x1310];
    C_2bc1b0_2* m1310;
    C_2bc1b0_2* m1318;
};
struct C_2bc1b0_1 {
    void sub_0794b50();
};
struct C_2bc1b0_2 {
    C_2bc1b0_1* m0;
    Owner* m8;
};
void C_2bc1b0::f_2bc1b0() {
    Owner* x0_2;
    C_2bc1b0_1* x21_1;
    C_2bc1b0_2* x22_1 = m1310;
    C_2bc1b0_2* x23_1 = m1318;
    if (x22_1 != x23_1) {
        do {
            Owner* x0_1 = x22_1->m8;
            if (x0_1) {
                x0_2 = x0_1->lock();
            } else {
                x0_2 = nullptr;
            }
            if (!x0_2) {
                x21_1 = nullptr;
            } else {
                x21_1 = x22_1->m0;
            }
            if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
                x21_1->sub_0794b50();
            }
            if (x0_2) {
                x0_2->__release_shared();
            }
            x22_1 = x22_1 + 1;
        } while (x22_1 != x23_1);
        x22_1 = m1310;
        C_2bc1b0_2* x8_6 = m1318;
        while ((unsigned long)x8_6 != (unsigned long)x22_1) {
            x8_6 = x8_6 - 1;
            Owner* x0_4 = x8_6->m8;
            if (x0_4) {
                x0_4->__release_weak();
            }
        }
    }
    m1318 = x22_1;
}
}

namespace at_2bcd30 {
struct C_2bcd30;
struct C_2bcd30_1;
struct C_2bcd30_2;
struct C_2bcd30_3;
struct C_2bcd30_4;
struct C_2bcd30_5;
struct C_2bcd30_6;
struct C_2bcd30_7;
struct C_2bcd30 {
    void f_2bcd30() noexcept;
    char _0[0x1328];
    C_2bcd30_2* m1328;
    char _1330[0x8];
    C_2bcd30_3* m1338;
    char _1340[0x8];
    C_2bcd30_5* m1348;
};
struct C_2bcd30_1 {
    V4 m0;
};
struct C_2bcd30_2 {
    char _0[0x1410];
    C_2bcd30_7* m1410;
    char _1418[0x430];
    unsigned m1848;
    char _184c[0x5c];
    unsigned m18a8;
};
struct C_2bcd30_3 {
    char _0[0x80];
    C_2bcd30_4* m80;
};
struct C_2bcd30_4 {
    void sub_0fb6e00(void*);
};
struct C_2bcd30_5 {
    char _0[0x80];
    C_2bcd30_6* m80;
};
struct C_2bcd30_6 {
    void sub_0fb6e00(void*);
};
struct C_2bcd30_7 {
    V4 sub_02f9c40(unsigned) noexcept;
    V4 sub_02fa080(unsigned) noexcept;
};
void C_2bcd30::f_2bcd30() noexcept {
    C_2bcd30_1 fr0;
    C_2bcd30_2* x8_1 = m1328;
    C_2bcd30_3* x20_1 = m1338;
    fr0.m0 = x8_1->m1410->sub_02f9c40(x8_1->m1848);
    C_2bcd30_4* x0_2 = x20_1->m80;
    if (x0_2) {
        x0_2->sub_0fb6e00(&fr0);
    }
    C_2bcd30_5* x20_2 = m1348;
    C_2bcd30_2* x8_2 = m1328;
    fr0.m0 = x8_2->m1410->sub_02fa080(x8_2->m18a8);
    C_2bcd30_6* x0_4 = x20_2->m80;
    if (x0_4) {
        x0_4->sub_0fb6e00(&fr0);
    }
}
}

namespace at_2bd310 {
struct C_2bd310_1;
struct C_2bd310;
struct C_2bd310_2;
struct C_2bd310_3;
struct C_2bd310_1 {
    void sub_02bc960(unsigned);
    void sub_02bd3a0();
};
struct C_2bd310 {
    void sub_02bd3f0();
    void sub_02bd440();
    void f_2bd310();
    char _0[0xff0];
    C_2bd310_1 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x33a];
    C_2bd310_2* m1338;
    char _1340[0x8];
    C_2bd310_3* m1348;
};
struct C_2bd310_2 {
    char _0[0xffd];
    unsigned char mffd;
};
struct C_2bd310_3 {
    char _0[0xffd];
    unsigned char mffd;
};
void C_2bd310::f_2bd310() {
    mff0.sub_02bd3a0();
    sub_02bd3f0();
    sub_02bd440();
    if (mffd - 5 > 5u || (m1338->mffd | 2) != 19 || (m1348->mffd | 2) != 19) {
        return;
    }
    mff0.sub_02bc960(10);
}
}

namespace at_2bd3f0 {
struct C_2bd3f0 {
    void sub_02bd4b0();
    void sub_02bd870();
    void f_2bd3f0();
    char _0[0x13c0];
    unsigned m13c0;
};
void C_2bd3f0::f_2bd3f0() {
    unsigned x8_1 = m13c0;
    if (x8_1 != 2) {
        if (x8_1 == 1) {
            sub_02bd4b0();
        }
    } else {
        sub_02bd870();
    }
    m13c0 = 0;
}
}

namespace at_2bd440 {
struct C_2bd440;
struct C_2bd440_1;
struct C_2bd440_2;
struct C_2bd440_3;
struct C_2bd440 {
    void f_2bd440();
    char _0[0x12c0];
    C_2bd440_3* m12c0;
    char _12c8[0x160];
    float m1428;
};
struct C_2bd440_1 {
    float m0;
};
struct C_2bd440_2 {
    float m0;
};
struct C_2bd440_3 {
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
    virtual void v21(unsigned, float, float);
    virtual unsigned v22();
};
extern C_2bd440_1 data_16af9b4;
extern C_2bd440_2 data_1cc6e88;
void C_2bd440::f_2bd440() {
    if (m12c0->v22() >> 0 & 1) {
        float s0_2 = data_1cc6e88.m0 + m1428;
        float s1_2 = data_16af9b4.m0;
        m1428 = s0_2;
        if (!(s0_2 >= s1_2)) {
            return;
        }
        m12c0->v21(0, s0_2, s1_2);
        return;
    }
}
}

namespace at_2beb10 {
struct C_2beb10;
struct C_2beb10_1;
struct C_2beb10_2;
struct C_2beb10 {
    void sub_02c4a10(unsigned, void*);
    void f_2beb10();
};
struct C_2beb10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2beb10_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_2beb10_1* m20;
    char _28[0x8];
};
extern char data_1b74058;
void C_2beb10::f_2beb10() {
    C_2beb10_1* x0_1p;
    C_2beb10_2 fr0;
    fr0.m0 = &data_1b74058;
    fr0.m8 = nullptr;
    fr0.m20 = (C_2beb10_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_2beb10_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_02c4a10(36, &fr0);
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

namespace at_2bee70 {
struct C_2bee70;
struct C_2bee70_2;
struct C_2bee70_1;
struct C_2bee70 {
    void f_2bee70();
    char _0[0x1328];
    C_2bee70_1* m1328;
};
struct C_2bee70_2 {
    void sub_02d7140(unsigned);
};
struct C_2bee70_1 {
    char _0[0xff0];
    C_2bee70_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
void C_2bee70::f_2bee70() {
    C_2bee70_1* x8_1 = m1328;
    if (x8_1->mffd <= 2) {
        x8_1->mff0.sub_02d7140(3);
        return;
    }
}
}

namespace at_2beea0 {
struct C_2beea0_2;
struct C_2beea0;
struct C_2beea0_1;
struct C_2beea0_2 {
    void sub_02bc960(unsigned);
};
struct C_2beea0 {
    void f_2beea0();
    char _0[0xff0];
    C_2beea0_2 mff0;
    char _ff1[0x42f];
    float m1420;
};
struct C_2beea0_1 {
    float m0;
};
extern C_2beea0_1 data_1cc6e88;
void C_2beea0::f_2beea0() {
    float s0_2 = data_1cc6e88.m0 + m1420;
    m1420 = s0_2;
    if (!(s0_2 >= 2.0f)) {
        return;
    }
    mff0.sub_02bc960(3);
}
}

namespace at_2beed0 {
struct C_2beed0;
struct C_2beed0_1;
struct C_2beed0_2;
struct C_2beed0 {
    void f_2beed0();
    char _0[0x1300];
    C_2beed0_2* m1300;
    char _1308[0x118];
    unsigned m1420;
    char _1424[0x8];
    unsigned m142c;
};
struct C_2beed0_1 {
    void* m0;
    unsigned long m8;
};
struct C_2beed0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
void sub_02c7a10(float, float, float);
extern char data_16d540a;
void C_2beed0::f_2beed0() {
    C_2beed0_1 fr0;
    m1420 = 0;
    m142c = 0;
    C_2beed0_2* x0_1 = m1300;
    fr0.m0 = &data_16d540a;
    fr0.m8 = 25;
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
    sub_02c7a10(0.14000000059604645f, 14.0f, 0.5f);
}
}

namespace at_2beff0 {
struct C_2beff0_4;
struct C_2beff0;
struct C_2beff0_1;
struct C_2beff0_2;
struct C_2beff0_3;
struct C_2beff0_5;
struct C_2beff0_6;
struct C_2beff0_4 {
    void sub_02bc960(unsigned);
};
struct C_2beff0 {
    void f_2beff0();
    char _0[0xff0];
    C_2beff0_4 mff0;
    char _ff1[0x347];
    C_2beff0_5* m1338;
    char _1340[0x8];
    C_2beff0_6* m1348;
    char _1350[0xd0];
    float m1420;
    float m1424;
};
struct C_2beff0_1 {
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
    virtual unsigned v23();
};
struct C_2beff0_2 {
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
    virtual unsigned v23();
};
struct C_2beff0_3 {
    float m0;
};
struct C_2beff0_5 {
    char _0[0x1600];
    C_2beff0_1* m1600;
};
struct C_2beff0_6 {
    char _0[0x1600];
    C_2beff0_2* m1600;
};
extern C_2beff0_3 data_1cc6e88;
void C_2beff0::f_2beff0() {
    float s0_1;
    float s0_2;
    float s1_2;
    C_2beff0_1* x0_1;
    C_2beff0_2* x0_3;
    s0_1 = data_1cc6e88.m0;
    s1_2 = s0_1 + m1424;
    m1424 = s1_2;
    if (s1_2 >= 20.0f) {
        goto L2bf044;
    }
L2bf020:;
    s0_2 = s0_1 + m1420;
    m1420 = s0_2;
    if (s0_2 >= 2.0f) {
        goto L2bf080;
    }
n2:;
    return;
L2bf044:;
    x0_1 = m1338->m1600;
    if (x0_1->v23() >> 0 & 1) {
        goto L2bf074;
    }
n3:;
    x0_3 = m1348->m1600;
    if (!(x0_3->v23() >> 0 & 1)) {
        goto L2bf094;
    }
L2bf074:;
    m1424 = 0;
    s0_1 = data_1cc6e88.m0;
    goto L2bf020;
L2bf080:;
    mff0.sub_02bc960(6);
    return;
L2bf094:;
    mff0.sub_02bc960(7);
}
}

namespace at_2bf1d0 {
struct C_2bf1d0;
struct C_2bf1d0_1;
struct C_2bf1d0_2;
struct C_2bf1d0_3;
struct C_2bf1d0_4;
struct C_2bf1d0 {
    void f_2bf1d0();
    char _0[0x1338];
    C_2bf1d0_1* m1338;
    char _1340[0x8];
    C_2bf1d0_2* m1348;
};
struct C_2bf1d0_1 {
    char _0[0x1600];
    C_2bf1d0_3* m1600;
};
struct C_2bf1d0_2 {
    char _0[0x1600];
    C_2bf1d0_4* m1600;
};
struct C_2bf1d0_3 {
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
    virtual unsigned v23();
};
struct C_2bf1d0_4 {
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
    virtual unsigned v23();
};
void C_2bf1d0::f_2bf1d0() {
    if (!(m1338->m1600->v23() >> 0 & 1)) {
        *(unsigned short*)((char*)m1338 + 5801) = 0;
    }
    if (!(m1348->m1600->v23() >> 0 & 1)) {
        *(unsigned short*)((char*)m1348 + 5801) = 0;
    }
}
}

namespace at_2bf240 {
struct C_2bf240;
struct C_2bf240_1;
struct C_2bf240_2;
struct C_2bf240 {
    void f_2bf240();
    char _0[0x1338];
    C_2bf240_1* m1338;
    char _1340[0x8];
    C_2bf240_2* m1348;
};
struct C_2bf240_1 {
    char _0[0x16ab];
    unsigned char m16ab;
};
struct C_2bf240_2 {
    char _0[0x16ab];
    unsigned char m16ab;
};
void C_2bf240::f_2bf240() {
    m1338->m16ab = 1;
    m1348->m16ab = 1;
}
}

namespace at_2bf260 {
struct C_2bf260_2;
struct C_2bf260;
struct C_2bf260_1;
struct C_2bf260_3;
struct C_2bf260_4;
struct C_2bf260_5;
struct C_2bf260_2 {
    void sub_02bc960(unsigned);
};
struct C_2bf260 {
    void f_2bf260();
    char _0[0xff0];
    C_2bf260_2 mff0;
    char _ff1[0x347];
    C_2bf260_1* m1338;
    char _1340[0x8];
    C_2bf260_3* m1348;
};
struct C_2bf260_1 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x602];
    C_2bf260_4* m1600;
    char _1608[0xa6];
    unsigned char m16ae;
};
struct C_2bf260_3 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x602];
    C_2bf260_5* m1600;
    char _1608[0xa6];
    unsigned char m16ae;
};
struct C_2bf260_4 {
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
    virtual unsigned v23();
};
struct C_2bf260_5 {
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
    virtual unsigned v23();
};
void C_2bf260::f_2bf260() {
    C_2bf260_1* x8_4;
    if (!(m1338->m1600->v23() >> 0 & 1)) {
        goto L2bf2b4;
    }
L2bf288:;
    x8_4 = m1338;
    x8_4->m16ae = 1;
    m1348->m16ae = 1;
    mff0.sub_02bc960(5);
    return;
L2bf2b4:;
    if (m1338->mffd != 1) {
        goto L2bf2f8;
    }
n2:;
    if (m1348->m1600->v23() >> 0 & 1) {
        goto L2bf288;
    }
n3:;
    if (m1348->mffd != 1) {
        goto L2bf2f8;
    }
n4:;
    mff0.sub_02bc960(8);
    return;
L2bf2f8:;
}
}

namespace at_2bf310 {
struct C_2bf310;
struct C_2bf310_1;
struct C_2bf310_2;
struct C_2bf310 {
    void f_2bf310();
    char _0[0x1338];
    C_2bf310_1* m1338;
    char _1340[0x8];
    C_2bf310_2* m1348;
};
struct C_2bf310_1 {
    char _0[0x16ac];
    unsigned char m16ac;
};
struct C_2bf310_2 {
    char _0[0x16ac];
    unsigned char m16ac;
};
void C_2bf310::f_2bf310() {
    m1338->m16ac = 1;
    m1348->m16ac = 1;
}
}

namespace at_2bf330 {
struct C_2bf330_2;
struct C_2bf330;
struct C_2bf330_1;
struct C_2bf330_3;
struct C_2bf330_4;
struct C_2bf330_5;
struct C_2bf330_2 {
    void sub_02bc960(unsigned);
};
struct C_2bf330 {
    void f_2bf330();
    char _0[0xff0];
    C_2bf330_2 mff0;
    char _ff1[0x347];
    C_2bf330_1* m1338;
    char _1340[0x8];
    C_2bf330_3* m1348;
};
struct C_2bf330_1 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x602];
    C_2bf330_4* m1600;
    char _1608[0xa6];
    unsigned char m16ae;
};
struct C_2bf330_3 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x602];
    C_2bf330_5* m1600;
    char _1608[0xa6];
    unsigned char m16ae;
};
struct C_2bf330_4 {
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
    virtual unsigned v23();
};
struct C_2bf330_5 {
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
    virtual unsigned v23();
};
void C_2bf330::f_2bf330() {
    C_2bf330_1* x8_4;
    if (!(m1338->m1600->v23() >> 0 & 1)) {
        goto L2bf384;
    }
L2bf358:;
    x8_4 = m1338;
    x8_4->m16ae = 1;
    m1348->m16ae = 1;
    mff0.sub_02bc960(5);
    return;
L2bf384:;
    if (m1338->mffd != 12) {
        goto L2bf3c8;
    }
n2:;
    if (m1348->m1600->v23() >> 0 & 1) {
        goto L2bf358;
    }
n3:;
    if (m1348->mffd != 12) {
        goto L2bf3c8;
    }
n4:;
    mff0.sub_02bc960(9);
    return;
L2bf3c8:;
}
}

namespace at_2bf3e0 {
struct C_2bf3e0;
struct C_2bf3e0_1;
struct C_2bf3e0_2;
struct C_2bf3e0 {
    void f_2bf3e0();
    char _0[0x1338];
    C_2bf3e0_1* m1338;
    char _1340[0x8];
    C_2bf3e0_2* m1348;
};
struct C_2bf3e0_1 {
    char _0[0x16ad];
    unsigned char m16ad;
};
struct C_2bf3e0_2 {
    char _0[0x16ad];
    unsigned char m16ad;
};
void C_2bf3e0::f_2bf3e0() {
    m1338->m16ad = 1;
    m1348->m16ad = 1;
}
}

namespace at_2bf400 {
struct C_2bf400_1;
struct C_2bf400;
struct C_2bf400_2;
struct C_2bf400_3;
struct C_2bf400_4;
struct C_2bf400_1 {
    void sub_02bc960(unsigned);
};
struct C_2bf400 {
    void f_2bf400();
    char _0[0xff0];
    C_2bf400_1 mff0;
    char _ff1[0x337];
    C_2bf400_2* m1328;
    char _1330[0x8];
    C_2bf400_3* m1338;
    char _1340[0x8];
    C_2bf400_4* m1348;
};
struct C_2bf400_2 {
    void sub_02f9a90();
};
struct C_2bf400_3 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x6aa];
    unsigned char m16a8;
};
struct C_2bf400_4 {
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x6aa];
    unsigned char m16a8;
};
void C_2bf400::f_2bf400() {
    if (m1338->mffd != 14 || m1348->mffd != 14) {
        return;
    }
    m1328->sub_02f9a90();
    m1338->m16a8 = 1;
    m1348->m16a8 = 1;
    mff0.sub_02bc960(4);
}
}

namespace at_2bf470 {
struct C_2bf470;
struct C_2bf470_1;
struct C_2bf470_2;
struct C_2bf470_3;
struct C_2bf470 {
    void f_2bf470();
    char _0[0x250];
    C_2bf470_1* m250;
};
struct C_2bf470_1 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_2bf470_2 {
    char _0[0x4b8];
    C_2bf470_3* m4b8;
    Owner* m4c0;
};
struct C_2bf470_3 {
    void sub_0d54df0(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_2bf470::f_2bf470() {
    C_2bf470_1* x0_1;
    C_2bf470_2* x19_1;
    Owner* x19_2;
    C_2bf470_3* x20_2;
    bool x21_1;
    x0_1 = m250;
    if (x0_1 && x0_1->m78 != 4) {
        x0_1->sub_0022df0(nullptr);
    }
    x19_1 = (C_2bf470_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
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
        {
        auto c10_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x20_2->sub_0d54df0(0);
        c10.on = false;
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_2bf630 {
struct C_2bf630;
struct C_2bf630_1;
struct C_2bf630_2;
struct C_2bf630_3;
struct C_2bf630 {
    void sub_0fac040();
    void f_2bf630();
    char _0[0x1328];
    C_2bf630_1* m1328;
    char _1330[0x8];
    C_2bf630_2* m1338;
    char _1340[0x8];
    C_2bf630_3* m1348;
};
struct C_2bf630_1 {
    void sub_0fac040();
};
struct C_2bf630_2 {
    void sub_0fac040();
};
struct C_2bf630_3 {
    void sub_0fac040();
};
void C_2bf630::f_2bf630() {
    m1328->sub_0fac040();
    m1338->sub_0fac040();
    m1348->sub_0fac040();
    sub_0fac040();
}
}

}
// family 0x02b0920 _ZN3per9at_2b09208C_2b09208f_2b0920Ev
// family 0x02b0c20 _ZN3per9at_2b0c208f_2b0c20EPvS1_PNS0_10C_2b0c20_0E
// family 0x02b11e0 _ZN3per9at_2b11e08C_2b11e08f_2b11e0EPvS2_
// family 0x02b11f0 _ZN3per9at_2b11f08f_2b11f0EPNS0_10C_2b11f0_1EPv
// family 0x02b1670 _ZN3per9at_2b16708f_2b1670EPNS0_10C_2b1670_1EPv
// family 0x02b1850 _ZN3per9at_2b18508C_2b18508f_2b1850EPvPNS0_10C_2b1850_5E
// family 0x02b1af0 _ZN3per9at_2b1af08f_2b1af0EPNS0_10C_2b1af0_1EPv
// family 0x02b1f70 _ZN3per9at_2b1f708f_2b1f70EPNS0_10C_2b1f70_1EPv
// family 0x02b4230 _ZN3per9at_2b42308C_2b42308f_2b4230Eb
// family 0x02b4490 _ZN3per9at_2b44908C_2b44908f_2b4490Ev
// family 0x02b4c40 _ZN3per9at_2b4c408C_2b4c408f_2b4c40Ev
// family 0x02ba180 _ZN3per9at_2ba1808C_2ba1808f_2ba180Ev
// family 0x02bc1b0 _ZN3per9at_2bc1b08C_2bc1b08f_2bc1b0Ev
// family 0x02bcd30 _ZN3per9at_2bcd308C_2bcd308f_2bcd30Ev
// family 0x02bd310 _ZN3per9at_2bd3108C_2bd3108f_2bd310Ev
// family 0x02bd3f0 _ZN3per9at_2bd3f08C_2bd3f08f_2bd3f0Ev
// family 0x02bd440 _ZN3per9at_2bd4408C_2bd4408f_2bd440Ev
// family 0x02beb10 _ZN3per9at_2beb108C_2beb108f_2beb10Ev
// family 0x02bee70 _ZN3per9at_2bee708C_2bee708f_2bee70Ev
// family 0x02beea0 _ZN3per9at_2beea08C_2beea08f_2beea0Ev
// family 0x02beed0 _ZN3per9at_2beed08C_2beed08f_2beed0Ev
// family 0x02beff0 _ZN3per9at_2beff08C_2beff08f_2beff0Ev
// family 0x02bf1d0 _ZN3per9at_2bf1d08C_2bf1d08f_2bf1d0Ev
// family 0x02bf240 _ZN3per9at_2bf2408C_2bf2408f_2bf240Ev
// family 0x02bf260 _ZN3per9at_2bf2608C_2bf2608f_2bf260Ev
// family 0x02bf310 _ZN3per9at_2bf3108C_2bf3108f_2bf310Ev
// family 0x02bf330 _ZN3per9at_2bf3308C_2bf3308f_2bf330Ev
// family 0x02bf3e0 _ZN3per9at_2bf3e08C_2bf3e08f_2bf3e0Ev
// family 0x02bf400 _ZN3per9at_2bf4008C_2bf4008f_2bf400Ev
// family 0x02bf470 _ZN3per9at_2bf4708C_2bf4708f_2bf470Ev
// family 0x02bf630 _ZN3per9at_2bf6308C_2bf6308f_2bf630Ev
