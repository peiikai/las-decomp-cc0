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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_7a3e10 {
struct C_7a3e10;
struct C_7a3e10_1;
struct C_7a3e10_2;
struct C_7a3e10_3;
struct C_7a3e10 {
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
    void sub_07a4aa0(void*);
    void sub_07a4d90();
    void sub_07a5040();
    void sub_07a5650();
    void sub_07a5800(void*);
    void sub_07a5d50(void*);
    void sub_07a6350(void*);
    void sub_07a69b0();
    void sub_07a6b80();
    void sub_07a6e90(void*);
    void f_7a3e10();
    void* m8;
    void* m10;
};
struct C_7a3e10_1 {
    void sub_0090100();
};
struct C_7a3e10_2 {
    void sub_07a4300(void*, void*);
    void* m0;
    C_7a3e10_1* m8;
};
struct C_7a3e10_3 {
    void* m0;
    C_7a3e10_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_7a3e10::f_7a3e10() {
    C_7a3e10_1* x19_1;
    void* x1_1;
    C_7a3e10_1* x21_1;
    void* x2_1;
    C_7a3e10_2 fr10;
    C_7a3e10_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_07a4300(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_0090100();
    sub_07a4aa0(&fr0);
    sub_07a4d90();
    sub_07a5040();
    sub_07a5650();
    sub_07a5800(&fr0);
    sub_07a5d50(&fr0);
    sub_07a6350(&fr0);
    sub_07a69b0();
    sub_07a6b80();
    sub_07a6e90(&fr0);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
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
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_7a40a0 {
struct C_7a40a0_4;
struct C_7a40a0_3;
struct C_7a40a0;
struct C_7a40a0_1;
struct C_7a40a0_2;
struct C_7a40a0_4 {
    void sub_07a4140(unsigned);
};
struct C_7a40a0_3 {
};
struct C_7a40a0 {
    void f_7a40a0();
    char _0[0x80];
    C_7a40a0_1* m80;
    C_7a40a0_2* m88;
    char _90[0x1d0];
    C_7a40a0_3 m260;
    char _261[0xedf];
    C_7a40a0_4 m1140;
    char _1141[0x39f];
    unsigned char m14e0;
};
struct C_7a40a0_1 {
    void sub_0fb68e0(void*);
};
struct C_7a40a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_7a40a0::f_7a40a0() {
    C_7a40a0_1* x0_1;
    C_7a40a0_2* x20_1;
    C_7a40a0_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L7a40e4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7a4120;
    }
L7a40e4:;
    if (!x21_1) {
        goto L7a40f8;
    }
L7a40e8:;
    x0_1 = m80;
    if (!x0_1) {
        goto L7a40f8;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L7a40f8:;
    m14e0 = 15;
    m1140.sub_07a4140(0);
    return;
L7a4120:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L7a40e8;
    }
    goto L7a40f8;
}
}

namespace at_7a81c0 {
struct C_7a81c0_0;
struct C_7a81c0_1;
struct C_7a81c0_0 {
    char _0[0x14e0];
    unsigned char m14e0;
};
struct C_7a81c0_1 {
    C_7a81c0_0* m0;
    Owner* m8;
};
void sub_0090100(void*);
LOCAL void f_7a81c0(C_7a81c0_1* x0, unsigned p1) {
    Owner* x19_1;
    C_7a81c0_0* x21_2;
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
        x21_2->m14e0 = ((p1 & 255) == 1 ? 2 : p1);
    }
    sub_0090100(x19_1);
}
}

namespace at_7a8290 {
struct C_7a8290;
struct C_7a8290_1;
struct C_7a8290_2;
struct C_7a8290_3;
struct C_7a8290_4;
struct C_7a8290_5;
struct C_7a8290 {
    void sub_07a8d10(unsigned, float);
    void f_7a8290();
    char _0[0xff0];
    C_7a8290_2* mff0;
    char _ff8[0x8];
    C_7a8290_3* m1000;
    char _1008[0x88];
    C_7a8290_4* m1090;
    char _1098[0x8];
    C_7a8290_5* m10a0;
    char _10a8[0x458];
    C_7a8290_1* m1500;
    char _1508[0x28];
    void* m1530;
    char _1538[0x18];
    unsigned char m1550;
};
struct C_7a8290_1 {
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
struct C_7a8290_2 {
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
    char _8[0x1a8];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
struct C_7a8290_3 {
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
    virtual void v16(unsigned);
};
struct C_7a8290_4 {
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
struct C_7a8290_5 {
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
void C_7a8290::f_7a8290() {
    sub_07a8d10(1, 0.0f);
    C_7a8290_1* x0_1 = m1500;
    x0_1->v24();
    m1530 = nullptr;
    m1550 = 0;
    C_7a8290_2* x0_2 = mff0;
    x0_2->v21(0);
    mff0->m1c4 = 0;
    C_7a8290_2* x8_7 = mff0;
    put16(x8_7->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    C_7a8290_3* x0_3 = m1000;
    x0_3->v16(0);
    C_7a8290_4* x0_4 = m1090;
    x0_4->v21(0);
    m10a0->v21(0);
}
}

namespace at_7a8340 {
struct C_7a8340 {
    void f_7a8340();
    char _0[0x14e0];
    unsigned char m14e0;
};
void C_7a8340::f_7a8340() {
    m14e0 = 1;
}
}

namespace at_7a8750 {
struct C_7a8750;
struct C_7a8750_1;
struct C_7a8750_2;
struct C_7a8750_3;
struct C_7a8750 {
    void sub_07a8d10(unsigned, float);
    void f_7a8750();
    char _0[0x1010];
    C_7a8750_1* m1010;
    char _1018[0x78];
    C_7a8750_2* m1090;
    char _1098[0x8];
    C_7a8750_3* m10a0;
    char _10a8[0x488];
    float m1530;
};
struct C_7a8750_1 {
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
struct C_7a8750_2 {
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
struct C_7a8750_3 {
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
void C_7a8750::f_7a8750() {
    sub_07a8d10(4, 0.20000000298023224f);
    C_7a8750_1* x0_1 = m1010;
    [&]() INLINE noexcept { x0_1->v27(m1530 / 0.05249999836087227f); }();
    C_7a8750_2* x0_2 = m1090;
    x0_2->v21(1);
    m10a0->v21(1);
}
}

namespace at_7a8910 {
struct C_7a8910;
struct C_7a8910_1;
struct C_7a8910 {
    void f_7a8910(unsigned p1) noexcept;
    char _0[0x1010];
    C_7a8910_1* m1010;
    char _1018[0x518];
    void* m1530;
};
struct C_7a8910_1 {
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
    virtual void v27(unsigned, float);
};
void C_7a8910::f_7a8910(unsigned p1) noexcept {
    unsigned long x1 = p1;
    m1010->v27((unsigned)x1, 1.0f);
    if (((unsigned)x1 & 255) == 3) {
        m1530 = nullptr;
    }
}
}

namespace at_7a8960 {
struct C_7a8960;
struct C_7a8960_1;
struct C_7a8960_2;
struct C_7a8960_3;
struct C_7a8960_4;
struct C_7a8960 {
    void f_7a8960();
    char _0[0x1090];
    C_7a8960_2* m1090;
    char _1098[0x8];
    C_7a8960_3* m10a0;
    char _10a8[0x70];
    C_7a8960_1* m1118;
    char _1120[0x8];
    void* m1128;
    Owner* m1130;
};
struct C_7a8960_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_7a8960_2 {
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
struct C_7a8960_3 {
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
struct C_7a8960_4 {
    void* m0;
    Owner* m8;
};
void C_7a8960::f_7a8960() {
    C_7a8960_1* x0_1;
    C_7a8960_1* x0_2;
    C_7a8960_2* x0_3;
    C_7a8960_3* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_7a8960_4 fr0;
    x0_1 = m1118;
    fr0.m0 = m1128;
    x8_2 = m1130;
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
    x0_1->v17(&fr0, 0.20000000298023224f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1118;
    x0_2->v24(0.0f);
    x0_3 = m1090;
    x0_3->v21(0);
    x0_4 = m10a0;
    x0_4->v21(1);
}
}

namespace at_7a8f60 {
struct C_7a8f60_0;
struct C_7a8f60_1;
struct C_7a8f60_2;
struct C_7a8f60_0 {
    char _0[0x10a0];
    C_7a8f60_1* m10a0;
};
struct C_7a8f60_1 {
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
struct C_7a8f60_2 {
    C_7a8f60_0* m0;
    Owner* m8;
};
void sub_0090100(void*);
LOCAL void f_7a8f60(C_7a8f60_2* x0) {
    Owner* x19_1;
    C_7a8f60_0* x20_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        C_7a8f60_1* x0_3 = x20_2->m10a0;
        x0_3->v21(0);
    }
    sub_0090100(x19_1);
}
}

namespace at_7a9140 {
struct C_7a9140_0;
struct C_7a9140_1;
struct C_7a9140_2;
struct C_7a9140_0 {
    char _0[0x10a0];
    C_7a9140_1* m10a0;
};
struct C_7a9140_1 {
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
struct C_7a9140_2 {
    C_7a9140_0* m0;
    Owner* m8;
};
void sub_0090100(void*);
LOCAL void f_7a9140(C_7a9140_2* x0) {
    Owner* x19_1;
    C_7a9140_0* x20_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        C_7a9140_1* x0_3 = x20_2->m10a0;
        x0_3->v21(1);
    }
    sub_0090100(x19_1);
}
}

}
// family 0x07a3e10 _ZN3per9at_7a3e108C_7a3e108f_7a3e10Ev
// family 0x07a40a0 _ZN3per9at_7a40a08C_7a40a08f_7a40a0Ev
// family 0x07a81c0 _ZN3per9at_7a81c08f_7a81c0EPNS0_10C_7a81c0_1Ej
// family 0x07a8290 _ZN3per9at_7a82908C_7a82908f_7a8290Ev
// family 0x07a8340 _ZN3per9at_7a83408C_7a83408f_7a8340Ev
// family 0x07a8750 _ZN3per9at_7a87508C_7a87508f_7a8750Ev
// family 0x07a8910 _ZN3per9at_7a89108C_7a89108f_7a8910Ej
// family 0x07a8960 _ZN3per9at_7a89608C_7a89608f_7a8960Ev
// family 0x07a8f60 _ZN3per9at_7a8f608f_7a8f60EPNS0_10C_7a8f60_2E
// family 0x07a9140 _ZN3per9at_7a91408f_7a9140EPNS0_10C_7a9140_2E
