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

namespace per {
namespace at_6607d0 {
struct C_6607d0;
struct C_6607d0_1;
struct C_6607d0_2;
struct C_6607d0_3;
struct C_6607d0_4;
struct C_6607d0_5;
struct C_6607d0_6;
struct C_6607d0_7;
struct C_6607d0 {
    void f_6607d0();
    char _0[0x1000];
    C_6607d0_1* m1000;
    char _1008[0x58];
    void* m1060;
    Owner* m1068;
    char _1070[0x90];
    C_6607d0_7* m1100;
    char _1108[0x18];
    C_6607d0_3* m1120;
    char _1128[0x28c];
    unsigned m13b4;
    float m13b8;
    char _13bc[0x1c];
    unsigned char m13d8;
};
struct C_6607d0_1 {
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
struct C_6607d0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_6607d0_3 {
    char _0[0x58];
    C_6607d0_2* m58;
};
struct C_6607d0_4 {
    void* m0;
    unsigned long m8;
};
struct C_6607d0_5 {
    void* m0;
    Owner* m8;
};
struct C_6607d0_6 {
    void* m0;
    unsigned long m8;
};
struct C_6607d0_7 {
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
extern char data_16c9fab;
extern char data_16dc7b9;
void C_6607d0::f_6607d0() {
    C_6607d0_1* x0_1;
    C_6607d0_2* x0_3;
    C_6607d0_2* x0_4;
    Owner* x20_1;
    C_6607d0_3* x20_2;
    Owner* x8_2;
    C_6607d0_4 fr20;
    C_6607d0_5 fr10;
    C_6607d0_6 fr0;
    x0_1 = m1000;
    fr10.m0 = m1060;
    x8_2 = m1068;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1100->v21(0);
    m13b4 = 0;
    m13b8 = 1.0f;
    x20_2 = m1120;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    x0_3 = x20_2->m58;
    if (x0_3) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4ee0(&fr20, &fr0);
        x0_4 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_4->sub_10d4410(&fr20, &fr0);
    }
    m13d8 = 0;
}
}

namespace at_662780 {
struct C_662780_3;
struct C_662780;
struct C_662780_1;
struct C_662780_2;
struct C_662780_3 {
    void sub_0655380(unsigned);
};
struct C_662780 {
    void f_662780(unsigned long x1, C_662780_2* x2);
    char _0[0x80];
    C_662780_1* m80;
    char _88[0x10b8];
    C_662780_3 m1140;
    char _1141[0x29f];
    void* m13e0;
    void* m13e8;
};
struct C_662780_1 {
    void sub_0fb6e00(unsigned);
};
struct C_662780_2 {
    void* m0;
    void* m8;
};
void C_662780::f_662780(unsigned long x1, C_662780_2* x2) {
    C_662780_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    m13e8 = x2->m8;
    m13e0 = x2->m0;
    m1140.sub_0655380(3);
}
}

namespace at_6627d0 {
struct C_6627d0_3;
struct C_6627d0;
struct C_6627d0_1;
struct C_6627d0_2;
struct C_6627d0_3 {
    void sub_0655380(unsigned);
};
struct C_6627d0 {
    void f_6627d0(unsigned long x1, C_6627d0_2* x2);
    char _0[0x80];
    C_6627d0_1* m80;
    char _88[0x10b8];
    C_6627d0_3 m1140;
    char _1141[0x29f];
    void* m13e0;
    void* m13e8;
};
struct C_6627d0_1 {
    void sub_0fb6e00(unsigned);
};
struct C_6627d0_2 {
    void* m0;
    void* m8;
};
void C_6627d0::f_6627d0(unsigned long x1, C_6627d0_2* x2) {
    C_6627d0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    m13e8 = x2->m8;
    m13e0 = x2->m0;
    m1140.sub_0655380(4);
}
}

namespace at_662820 {
struct C_662820_3;
struct C_662820;
struct C_662820_1;
struct C_662820_2;
struct C_662820_3 {
    void sub_0655380(unsigned);
};
struct C_662820 {
    void f_662820(unsigned long x1, C_662820_2* x2);
    char _0[0x80];
    C_662820_1* m80;
    char _88[0x10b8];
    C_662820_3 m1140;
    char _1141[0x29f];
    void* m13e0;
    void* m13e8;
};
struct C_662820_1 {
    void sub_0fb6e00(unsigned);
};
struct C_662820_2 {
    void* m0;
    void* m8;
};
void C_662820::f_662820(unsigned long x1, C_662820_2* x2) {
    C_662820_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    m13e8 = x2->m8;
    m13e0 = x2->m0;
    m1140.sub_0655380(5);
}
}

namespace at_662870 {
struct C_662870_2;
struct C_662870;
struct C_662870_1;
struct C_662870_2 {
    void sub_0655380(unsigned);
};
struct C_662870 {
    void f_662870(unsigned long x1);
    char _0[0x80];
    C_662870_1* m80;
    char _88[0x10b8];
    C_662870_2 m1140;
};
struct C_662870_1 {
    void sub_0fb6e00(unsigned);
};
void C_662870::f_662870(unsigned long x1) {
    C_662870_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    m1140.sub_0655380(6);
}
}

namespace at_6628b0 {
struct C_6628b0_3;
struct C_6628b0;
struct C_6628b0_1;
struct C_6628b0_2;
struct C_6628b0_3 {
    void sub_0655380(unsigned);
};
struct C_6628b0 {
    void f_6628b0(unsigned long x1, C_6628b0_2* x2);
    char _0[0x80];
    C_6628b0_1* m80;
    char _88[0x10b8];
    C_6628b0_3 m1140;
    char _1141[0x29f];
    void* m13e0;
    void* m13e8;
};
struct C_6628b0_1 {
    void sub_0fb6e00(unsigned);
};
struct C_6628b0_2 {
    void* m0;
    void* m8;
};
void C_6628b0::f_6628b0(unsigned long x1, C_6628b0_2* x2) {
    C_6628b0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    m13e8 = x2->m8;
    m13e0 = x2->m0;
    m1140.sub_0655380(7);
}
}

namespace at_663bf0 {
struct C_663bf0;
struct C_663bf0_2;
struct C_663bf0_1;
struct C_663bf0 {
    void f_663bf0();
    C_663bf0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_663bf0_2 {
};
struct C_663bf0_1 {
    char _0[0x48];
    C_663bf0_2 m48;
};
extern C_663bf0_1 data_1ba7ba0;
void C_663bf0::f_663bf0() {
    m40 = nullptr;
    m0 = &data_1ba7ba0;
    m8 = &data_1ba7ba0.m48;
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

namespace at_667970 {
struct C_667970;
struct C_667970_1;
struct C_667970_2;
struct C_667970_3;
struct C_667970_4;
struct C_667970_5;
struct C_667970_6;
struct C_667970 {
    void sub_001de40();
    void f_667970();
    char _0[0x12a0];
    C_667970_1* m12a0;
    C_667970_2* m12a8;
    char _12b0[0x80];
    void* m1330;
    Owner* m1338;
    char _1340[0x18];
    C_667970_3* m1358;
    unsigned m1360;
    char _1364[0x3c];
    void* m13a0;
    Owner* m13a8;
    char _13b0[0x18];
    C_667970_5* m13c8;
    unsigned m13d0;
};
struct C_667970_1 {
    void sub_0668a60();
};
struct C_667970_2 {
    void sub_0663c50();
};
struct C_667970_3 {
    char _0[0x8];
    C_667970_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_667970_4 {
    void sub_10e98c0(unsigned);
};
struct C_667970_5 {
    char _0[0x8];
    C_667970_6* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_667970_6 {
    void sub_10e98c0(unsigned);
};
void sub_0663c50(void*);
LOCAL void C_667970::f_667970() {
    C_667970_1* x0_1 = m12a0;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0668a60(); }();
        m12a0 = nullptr;
        C_667970_2* x0_2 = m12a8;
        m12a8 = nullptr;
        x0_2->sub_0663c50();
        sub_0663c50(nullptr);
    }
    m1330 = nullptr;
    Owner* x20_1 = m1338;
    m1338 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_667970_3* x8_1 = m1358;
    if (x8_1 && m1360 == x8_1->m130) {
        C_667970_4* x0_4 = x8_1->m8;
        if (x0_4) {
            x0_4->sub_10e98c0(x8_1->m58);
        }
    }
    m13a0 = nullptr;
    Owner* x20_2 = m13a8;
    m13a8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_667970_5* x8_2 = m13c8;
    if (x8_2 && m13d0 == x8_2->m130) {
        C_667970_6* x0_5 = x8_2->m8;
        if (x0_5) {
            x0_5->sub_10e98c0(x8_2->m58);
        }
    }
    sub_001de40();
}
}

namespace at_667f70 {
struct C_667f70_10;
struct C_667f70_9;
struct C_667f70;
struct C_667f70_1;
struct C_667f70_2;
struct C_667f70_3;
struct C_667f70_4;
struct C_667f70_5;
struct C_667f70_6;
struct C_667f70_7;
struct C_667f70_8;
struct C_667f70_11;
struct C_667f70_10 {
    void sub_06680e0(unsigned);
};
struct C_667f70_9 {
};
struct C_667f70 {
    void f_667f70();
    char _0[0x80];
    C_667f70_3* m80;
    C_667f70_4* m88;
    char _90[0x1d0];
    C_667f70_9 m260;
    char _261[0xd8f];
    C_667f70_10 mff0;
    char _ff1[0x26f];
    C_667f70_11* m1260;
    char _1268[0xa8];
    unsigned long m1310;
    unsigned m1318;
    char _131c[0x34];
    C_667f70_7* m1350;
    C_667f70_5* m1358;
    unsigned m1360;
    char _1364[0x1c];
    unsigned long m1380;
    unsigned m1388;
    char _138c[0x34];
    C_667f70_8* m13c0;
    C_667f70_6* m13c8;
    unsigned m13d0;
    char _13d4[0x38];
    unsigned m140c;
};
struct C_667f70_1 {
    void sub_10ea990(unsigned, float);
};
struct C_667f70_2 {
    void sub_10ea990(unsigned, float);
};
struct C_667f70_3 {
    void sub_0fb68e0(void*);
};
struct C_667f70_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_667f70_5 {
    char _0[0x8];
    C_667f70_1* m8;
    char _10[0x120];
    unsigned m130;
};
struct C_667f70_6 {
    char _0[0x8];
    C_667f70_2* m8;
    char _10[0x120];
    unsigned m130;
};
struct C_667f70_7 {
    char _0[0x18];
    unsigned m18;
};
struct C_667f70_8 {
    char _0[0x18];
    unsigned m18;
};
struct C_667f70_11 {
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
void C_667f70::f_667f70() {
    C_667f70_1* x0_2;
    C_667f70_2* x0_3;
    C_667f70_3* x0_4;
    C_667f70_4* x20_1;
    C_667f70_3* x21_1;
    C_667f70_5* x8_10;
    C_667f70_6* x8_11;
    C_667f70_7* x8_8;
    C_667f70_8* x8_9;
    m1260->v24();
    m1310 = 0x2e38e380fffffffful;
    m1380 = 0xd1c71c0000000001ul;
    x8_8 = m1350;
    m1318 = 5965232;
    m1388 = 5965232;
    if (!x8_8) {
        goto L667fd4;
    }
n1:;
    x8_8->m18 = x8_8->m18 | 1;
L667fd4:;
    x8_9 = m13c0;
    if (!x8_9) {
        goto L667fe8;
    }
n2:;
    x8_9->m18 = x8_9->m18 | 1;
L667fe8:;
    x8_10 = m1358;
    if (!x8_10 || m1360 != x8_10->m130) {
        goto L668014;
    }
n4:;
    x0_2 = x8_10->m8;
    if (!x0_2) {
        goto L668014;
    }
n5:;
    x0_2->sub_10ea990(0, 0.0f);
L668014:;
    x8_11 = m13c8;
    if (!x8_11 || m13d0 != x8_11->m130) {
        goto L668040;
    }
n7:;
    x0_3 = x8_11->m8;
    if (!x0_3) {
        goto L668040;
    }
n8:;
    x0_3->sub_10ea990(0, 0.0f);
L668040:;
    x21_1 = m80;
    x20_1 = m88;
    m140c = 0;
    if (!x20_1) {
        goto L668074;
    }
n9:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L6680a0;
    }
L668074:;
    if (!x21_1) {
        goto L668088;
    }
L668078:;
    x0_4 = m80;
    if (!x0_4) {
        goto L668088;
    }
n12:;
    x0_4->sub_0fb68e0(&m260);
L668088:;
    mff0.sub_06680e0(1);
    return;
L6680a0:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L668078;
    }
    goto L668088;
}
}

namespace at_6680c0 {
struct C_6680c0;
struct C_6680c0_1;
struct C_6680c0 {
    unsigned long f_6680c0(void* x1, void* x2);
    char _0[0x1300];
    C_6680c0_1* m1300;
};
struct C_6680c0_1 {
    void sub_00f0c40(void*);
};
unsigned long C_6680c0::f_6680c0(void* x1, void* x2) {
    m1300->sub_00f0c40(x2);
    return 3;
}
}

namespace at_668660 {
struct C_668660_3;
struct C_668660_4;
struct C_668660;
struct C_668660_1;
struct C_668660_2;
struct C_668660_3 {
    void sub_06686c0();
};
struct C_668660_4 {
};
struct C_668660 {
    void f_668660();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_668660_3 mff0;
    char _ff1[0x1bf];
    void* m11b0;
    char _11b8[0x238];
    C_668660_4 m13f0;
};
struct C_668660_1 {
    char _0[0x8];
};
struct C_668660_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_668660_2 data_1cc6e80;
void C_668660::f_668660() {
    C_668660_1 frh;
    mff0.sub_06686c0();
    if (!(m40 >> 31 & 1)) {
        put<26, unsigned long, float, float>(&frh, m11b0, (unsigned long)&m13f0, 0.0f, data_1cc6e80.m0);
    }
}
}

namespace at_66d0c0 {
struct C_66d0c0;
struct C_66d0c0_1;
struct C_66d0c0_2;
struct C_66d0c0_3;
struct C_66d0c0 {
    void f_66d0c0();
    char _0[0x1260];
    C_66d0c0_3* m1260;
    Owner* m1268;
};
struct C_66d0c0_1 {
    void sub_0169080(void*, void*, void*);
    C_66d0c0_3* m0;
    Owner* m8;
};
struct C_66d0c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_66d0c0_3 {
    char _0[0x171];
    unsigned char m171;
};
extern char data_16e341d;
extern char data_16f5dfc;
void C_66d0c0::f_66d0c0() {
    C_66d0c0_1 fr10;
    C_66d0c0_2 fr0;
    fr0.m0 = &data_16e341d;
    fr0.m8 = 22;
    fr10.sub_0169080(this, &fr0, &data_16f5dfc);
    C_66d0c0_3* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m1268;
    m1260 = x8_4;
    m1268 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1260->m171 = 0;
}
}

namespace at_66dec0 {
struct C_66dec0_3;
struct C_66dec0;
struct C_66dec0_1;
struct C_66dec0_2;
struct C_66dec0_3 {
    void sub_066ded0(void*, unsigned);
};
struct C_66dec0 {
    void f_66dec0(C_66dec0_1* x1, C_66dec0_2* x2);
    char _0[0x8];
    C_66dec0_3 m8;
};
struct C_66dec0_1 {
    void* m0;
};
struct C_66dec0_2 {
    unsigned m0;
};
void C_66dec0::f_66dec0(C_66dec0_1* x1, C_66dec0_2* x2) {
    m8.sub_066ded0(x1->m0, x2->m0);
}
}

namespace at_66ded0 {
struct C_66ded0_0 {
    void* m0;
    Owner* m8;
};
void sub_0663010(void*) noexcept;
void sub_066dfc0(void*, void*, unsigned);
LOCAL void f_66ded0(C_66ded0_0* x0, void* x1, unsigned p2) {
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
        sub_0663010(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_066dfc0(x22_2, x1, p2);
        cw.on = false;
    }
    sub_0663010(x19_1);
}
}

namespace at_66e6a0 {
struct C_66e6a0_3;
struct C_66e6a0;
struct C_66e6a0_1;
struct C_66e6a0_2;
struct C_66e6a0_4;
struct C_66e6a0_3 {
    void sub_06680e0(unsigned);
};
struct C_66e6a0 {
    void sub_0670ac0();
    void f_66e6a0();
    char _0[0xff0];
    C_66e6a0_3 mff0;
    char _ff1[0x10f];
    C_66e6a0_1* m1100;
};
struct C_66e6a0_1 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_66e6a0_4* m1d0;
};
struct C_66e6a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_66e6a0_4 {
    C_66e6a0_2* m0;
};
void C_66e6a0::f_66e6a0() {
    sub_0670ac0();
    C_66e6a0_1* x8_1 = m1100;
    if ((int)x8_1->m1c8 >= 1) {
        C_66e6a0_2* x0_1 = x8_1->m1d0->m0;
        if (!x0_1 || !(x0_1->v8(0) >> 0 & 1)) {
            return;
        }
        mff0.sub_06680e0(1);
        return;
    }
}
}

}
// family 0x06607d0 _ZN3per9at_6607d08C_6607d08f_6607d0Ev
// family 0x0662780 _ZN3per9at_6627808C_6627808f_662780EmPNS0_10C_662780_2E
// family 0x06627d0 _ZN3per9at_6627d08C_6627d08f_6627d0EmPNS0_10C_6627d0_2E
// family 0x0662820 _ZN3per9at_6628208C_6628208f_662820EmPNS0_10C_662820_2E
// family 0x0662870 _ZN3per9at_6628708C_6628708f_662870Em
// family 0x06628b0 _ZN3per9at_6628b08C_6628b08f_6628b0EmPNS0_10C_6628b0_2E
// family 0x0663bf0 _ZN3per9at_663bf08C_663bf08f_663bf0Ev
// family 0x0667970 _ZN3per9at_6679708C_6679708f_667970Ev
// family 0x0667f70 _ZN3per9at_667f708C_667f708f_667f70Ev
// family 0x06680c0 _ZN3per9at_6680c08C_6680c08f_6680c0EPvS2_
// family 0x0668660 _ZN3per9at_6686608C_6686608f_668660Ev
// family 0x066d0c0 _ZN3per9at_66d0c08C_66d0c08f_66d0c0Ev
// family 0x066dec0 _ZN3per9at_66dec08C_66dec08f_66dec0EPNS0_10C_66dec0_1EPNS0_10C_66dec0_2E
// family 0x066ded0 _ZN3per9at_66ded08f_66ded0EPNS0_10C_66ded0_0EPvj
// family 0x066e6a0 _ZN3per9at_66e6a08C_66e6a08f_66e6a0Ev
