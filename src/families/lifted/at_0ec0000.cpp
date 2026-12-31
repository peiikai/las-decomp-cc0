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
namespace at_ec1170 {
struct C_ec1170_3;
struct C_ec1170_4;
struct C_ec1170_5;
struct C_ec1170_6;
struct C_ec1170_43;
struct C_ec1170_7;
struct C_ec1170_9;
struct C_ec1170_39;
struct C_ec1170_41;
struct C_ec1170_10;
struct C_ec1170_13;
struct C_ec1170_8;
struct C_ec1170_34;
struct C_ec1170_35;
struct C_ec1170_15;
struct C_ec1170_16;
struct C_ec1170_17;
struct C_ec1170_18;
struct C_ec1170_19;
struct C_ec1170_20;
struct C_ec1170_21;
struct C_ec1170_22;
struct C_ec1170_23;
struct C_ec1170_24;
struct C_ec1170_25;
struct C_ec1170_26;
struct C_ec1170_27;
struct C_ec1170_28;
struct C_ec1170_29;
struct C_ec1170_11;
struct C_ec1170_44;
struct C_ec1170_45;
struct C_ec1170_12;
struct C_ec1170_40;
struct C_ec1170_37;
struct C_ec1170_36;
struct C_ec1170_32;
struct C_ec1170_33;
struct C_ec1170_14;
struct C_ec1170_46;
struct C_ec1170_38;
struct C_ec1170_42;
struct C_ec1170_31;
struct C_ec1170_30;
struct C_ec1170;
struct C_ec1170_1;
struct C_ec1170_2;
struct C_ec1170_3 {
    void sub_0ec14f0();
};
struct C_ec1170_4 {
    void sub_0ec1570();
};
struct C_ec1170_5 {
    void sub_0ec15f0();
};
struct C_ec1170_6 {
    void sub_0ec1670();
};
struct C_ec1170_43 {
    void sub_0ec16f0();
};
struct C_ec1170_7 {
    void sub_0ec1770();
};
struct C_ec1170_9 {
    void sub_0ec17f0();
};
struct C_ec1170_39 {
    void sub_0ec1870();
};
struct C_ec1170_41 {
    void sub_0ec18f0();
};
struct C_ec1170_10 {
    void sub_0ec1970();
};
struct C_ec1170_13 {
    void sub_0ec19f0();
};
struct C_ec1170_8 {
    void sub_0ec1a70();
};
struct C_ec1170_34 {
    void sub_0ec1af0();
};
struct C_ec1170_35 {
    void sub_0ec1b70();
};
struct C_ec1170_15 {
    void sub_0ec1bf0();
};
struct C_ec1170_16 {
    void sub_0ec1c70();
};
struct C_ec1170_17 {
    void sub_0ec1cf0();
};
struct C_ec1170_18 {
    void sub_0ec1d70();
};
struct C_ec1170_19 {
    void sub_0ec1df0(unsigned);
};
struct C_ec1170_20 {
};
struct C_ec1170_21 {
};
struct C_ec1170_22 {
};
struct C_ec1170_23 {
    void sub_0ec1fb0();
};
struct C_ec1170_24 {
    void sub_0ec2030();
};
struct C_ec1170_25 {
};
struct C_ec1170_26 {
};
struct C_ec1170_27 {
};
struct C_ec1170_28 {
};
struct C_ec1170_29 {
    void sub_0ec20b0();
};
struct C_ec1170_11 {
    void sub_0ec2130();
};
struct C_ec1170_44 {
    void sub_0ec21b0();
};
struct C_ec1170_45 {
    void sub_0ec2230();
};
struct C_ec1170_12 {
    void sub_0ec22b0();
};
struct C_ec1170_40 {
    void sub_0ec2330();
};
struct C_ec1170_37 {
    void sub_0ec23b0();
};
struct C_ec1170_36 {
    void sub_0ec2430();
};
struct C_ec1170_32 {
    void sub_0ec24b0();
};
struct C_ec1170_33 {
    void sub_0ec2530();
};
struct C_ec1170_14 {
    void sub_0ec25b0();
};
struct C_ec1170_46 {
    void sub_0ec2630();
};
struct C_ec1170_38 {
    void sub_0ec26b0();
};
struct C_ec1170_42 {
    void sub_0ec2730();
};
struct C_ec1170_31 {
    void sub_0ec27b0();
};
struct C_ec1170_30 {
    void sub_0ec2830();
};
struct C_ec1170 {
    void f_ec1170();
    char _0[0x110];
    C_ec1170_3 m110;
    char _111[0x2f];
    C_ec1170_4 m140;
    char _141[0x2f];
    C_ec1170_5 m170;
    char _171[0x2f];
    C_ec1170_6 m1a0;
    char _1a1[0x2f];
    C_ec1170_7 m1d0;
    char _1d1[0x2f];
    C_ec1170_8 m200;
    char _201[0x2f];
    C_ec1170_9 m230;
    char _231[0x2f];
    C_ec1170_10 m260;
    char _261[0x2f];
    C_ec1170_11 m290;
    char _291[0x2f];
    C_ec1170_12 m2c0;
    char _2c1[0x2f];
    C_ec1170_13 m2f0;
    char _2f1[0x2f];
    C_ec1170_14 m320;
    char _321[0x2f];
    C_ec1170_15 m350;
    char _351[0x2f];
    C_ec1170_16 m380;
    char _381[0x2f];
    C_ec1170_17 m3b0;
    char _3b1[0x2f];
    C_ec1170_18 m3e0;
    char _3e1[0x2f];
    C_ec1170_19 m410;
    char _411[0x2f];
    C_ec1170_20 m440;
    char _441[0x2f];
    C_ec1170_21 m470;
    char _471[0x2f];
    C_ec1170_22 m4a0;
    char _4a1[0x2f];
    C_ec1170_23 m4d0;
    char _4d1[0x2f];
    C_ec1170_24 m500;
    char _501[0x2f];
    C_ec1170_25 m530;
    char _531[0x2f];
    C_ec1170_26 m560;
    char _561[0x2f];
    C_ec1170_27 m590;
    char _591[0x2f];
    C_ec1170_28 m5c0;
    char _5c1[0x2f];
    C_ec1170_29 m5f0;
    char _5f1[0x2f];
    C_ec1170_30 m620;
    char _621[0x2f];
    C_ec1170_31 m650;
    char _651[0x2f];
    C_ec1170_32 m680;
    char _681[0x2f];
    C_ec1170_33 m6b0;
    char _6b1[0x2f];
    C_ec1170_34 m6e0;
    char _6e1[0x2f];
    C_ec1170_35 m710;
    char _711[0x2f];
    C_ec1170_36 m740;
    char _741[0x2f];
    C_ec1170_37 m770;
    char _771[0x2f];
    C_ec1170_38 m7a0;
    char _7a1[0x2f];
    C_ec1170_39 m7d0;
    char _7d1[0x2f];
    C_ec1170_40 m800;
    char _801[0x2f];
    C_ec1170_41 m830;
    char _831[0x2f];
    C_ec1170_42 m860;
    char _861[0x2f];
    C_ec1170_43 m890;
    char _891[0x2f];
    C_ec1170_44 m8c0;
    char _8c1[0x2f];
    C_ec1170_45 m8f0;
    char _8f1[0x2f];
    C_ec1170_46 m920;
};
struct C_ec1170_1 {
    void sub_0ec1e70(void*);
    void* m0;
    unsigned m8;
    char _c[0x14];
    C_ec1170_2* m20;
    char _28[0x8];
};
struct C_ec1170_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c28b10;
extern char data_1c28b58;
void C_ec1170::f_ec1170() {
    C_ec1170_1 fr0;
    m110.sub_0ec14f0();
    m140.sub_0ec1570();
    m170.sub_0ec15f0();
    m1a0.sub_0ec1670();
    m890.sub_0ec16f0();
    m1d0.sub_0ec1770();
    m230.sub_0ec17f0();
    m7d0.sub_0ec1870();
    m830.sub_0ec18f0();
    m260.sub_0ec1970();
    m2f0.sub_0ec19f0();
    m200.sub_0ec1a70();
    m6e0.sub_0ec1af0();
    m710.sub_0ec1b70();
    m350.sub_0ec1bf0();
    m380.sub_0ec1c70();
    m3b0.sub_0ec1cf0();
    m3e0.sub_0ec1d70();
    m410.sub_0ec1df0(1);
    void* x1_2 = &m440;
    fr0.m0 = &data_1c28b10;
    fr0.m8 = 17;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_2);
    C_ec1170_2* x0_21p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_21p) {
        if (x0_21p) {
            x0_21p->v5();
        }
    } else {
        x0_21p->v4();
    }
    void* x1_3 = &m470;
    fr0.m0 = &data_1c28b10;
    fr0.m8 = 18;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_3);
    C_ec1170_2* x0_23p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_23p) {
        if (x0_23p) {
            x0_23p->v5();
        }
    } else {
        x0_23p->v4();
    }
    void* x1_4 = &m4a0;
    fr0.m0 = &data_1c28b10;
    fr0.m8 = 19;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_4);
    C_ec1170_2* x0_25p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_25p) {
        if (x0_25p) {
            x0_25p->v5();
        }
    } else {
        x0_25p->v4();
    }
    m4d0.sub_0ec1fb0();
    m500.sub_0ec2030();
    void* x1_5 = &m530;
    fr0.m0 = &data_1c28b58;
    fr0.m8 = 22;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_5);
    C_ec1170_2* x0_29p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_29p) {
        if (x0_29p) {
            x0_29p->v5();
        }
    } else {
        x0_29p->v4();
    }
    void* x1_6 = &m560;
    fr0.m0 = &data_1c28b58;
    fr0.m8 = 23;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_6);
    C_ec1170_2* x0_31p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_31p) {
        if (x0_31p) {
            x0_31p->v5();
        }
    } else {
        x0_31p->v4();
    }
    void* x1_7 = &m590;
    fr0.m0 = &data_1c28b58;
    fr0.m8 = 24;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_7);
    C_ec1170_2* x0_33p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_33p) {
        if (x0_33p) {
            x0_33p->v5();
        }
    } else {
        x0_33p->v4();
    }
    void* x1_8 = &m5c0;
    fr0.m0 = &data_1c28b58;
    fr0.m8 = 25;
    fr0.m20 = (C_ec1170_2*)&fr0;
    fr0.sub_0ec1e70(x1_8);
    C_ec1170_2* x0_35p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_35p) {
        if (x0_35p) {
            x0_35p->v5();
        }
    } else {
        x0_35p->v4();
    }
    m5f0.sub_0ec20b0();
    m290.sub_0ec2130();
    m8c0.sub_0ec21b0();
    m8f0.sub_0ec2230();
    m2c0.sub_0ec22b0();
    m800.sub_0ec2330();
    m770.sub_0ec23b0();
    m740.sub_0ec2430();
    m680.sub_0ec24b0();
    m6b0.sub_0ec2530();
    m320.sub_0ec25b0();
    m920.sub_0ec2630();
    m7a0.sub_0ec26b0();
    m860.sub_0ec2730();
    m650.sub_0ec27b0();
    m620.sub_0ec2830();
}
}

namespace at_ec1df0 {
struct C_ec1df0_0;
struct C_ec1df0_1;
struct C_ec1df0_0 {
    void sub_0ec1e70(void*);
    void* m0;
    unsigned m8;
    char _c[0x14];
    C_ec1df0_1* m20;
    char _28[0x8];
};
struct C_ec1df0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c29510;
void* f_ec1df0(void* x0, unsigned p1) {
    C_ec1df0_0 fr0;
    fr0.m0 = &data_1c29510;
    fr0.m8 = p1;
    fr0.m20 = (C_ec1df0_1*)&fr0;
    fr0.sub_0ec1e70(x0);
    C_ec1df0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_ec2930 {
struct C_ec2930_3;
struct C_ec2930_0;
struct C_ec2930_1;
struct C_ec2930_2;
struct C_ec2930_3 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_ec2930_0 {
    void* m0;
    void* m8;
    void* m10;
    C_ec2930_3 m18;
    void* m20;
    C_ec2930_0* m28;
    char _30[0x60];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
    void* mf8;
    void* m100;
};
struct C_ec2930_1 {
    C_ec2930_1() {}
    C_ec2930_1(const C_ec2930_1&);
    void* m0;
    C_ec2930_0* m8;
};
struct C_ec2930_2 {
    void* m0;
    unsigned long m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_16e8855;
extern char data_1c28be8;
extern char data_1c2a798;
C_ec2930_1 f_ec2930() {
    C_ec2930_0* x0_2;
    C_ec2930_0* x0_4;
    C_ec2930_1 result;
    C_ec2930_2 fr0;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    x0_2 = (C_ec2930_0*)::operator new(264);
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c28be8;
    fr0.m0 = &data_16e8855;
    fr0.m8 = 18;
    x0_2->m18.m0 = &data_1c2a798;
    cw.on = true;
    x0_2->m18.sub_0e591d0(&fr0, 27, 0, 0);
    cw.on = false;
    x0_4 = x0_2->m28;
    x0_2->m18.m0 = &data_1c2a798;
    x0_2->m90 = nullptr;
    x0_2->m98 = nullptr;
    x0_2->m100 = nullptr;
    x0_2->ma8 = nullptr;
    x0_2->mf0 = nullptr;
    x0_2->mb8 = nullptr;
    x0_2->me0 = nullptr;
    x0_2->mc8 = nullptr;
    x0_2->md0 = nullptr;
    x0_2->md8 = nullptr;
    x0_2->mc0 = nullptr;
    x0_2->me8 = nullptr;
    x0_2->mb0 = nullptr;
    x0_2->mf8 = nullptr;
    x0_2->ma0 = nullptr;
    if (x0_4) {
        goto Lec2a4c;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Lec2a00:;
    ((Owner*)x0_2)->__release_shared();
Lec2a14:;
    result.m0 = &x0_2->m18;
    result.m8 = x0_2;
    return result;
Lec2a4c:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Lec2a14;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Lec2a00;
}
}

namespace at_ec2d20 {
struct C_ec2d20_3;
struct C_ec2d20_4;
struct C_ec2d20_0;
struct C_ec2d20_1;
struct C_ec2d20_2;
struct C_ec2d20_3 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_ec2d20_4 {
};
struct C_ec2d20_0 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_ec2d20_3 m20;
    void* m28;
    C_ec2d20_0* m30;
    char _38[0x68];
    void* ma0;
    unsigned ma8;
    unsigned short mac;
    unsigned char mae;
    char _af[0x21];
    void* md0;
    char _d8[0x8];
    void* me0;
    char _e8[0xf0];
    void* m1d8;
    unsigned char m1e0;
    char _1e1[0x7];
    C_ec2d20_4 m1e8;
    char _1e9[0x117];
    unsigned short m300;
    char _302[0x6];
    void* m308;
    void* m310;
    void* m318;
};
struct C_ec2d20_1 {
    C_ec2d20_1() {}
    C_ec2d20_1(const C_ec2d20_1&);
    void* m0;
    C_ec2d20_0* m8;
};
struct C_ec2d20_2 {
    void* m0;
    unsigned long m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_16bbdfc;
extern char data_1b55ee0;
extern char data_1c28370;
extern char data_1c283e8;
extern char data_1c28c68;
C_ec2d20_1 f_ec2d20() {
    C_ec2d20_0* x0_2;
    C_ec2d20_0* x0_5;
    C_ec2d20_1 result;
    C_ec2d20_2 fr0;
    x0_2 = (C_ec2d20_0*)::operator new(816);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c28c68;
    fr0.m0 = &data_16bbdfc;
    fr0.m8 = 18;
    x0_2->m20.m0 = &data_1c28370;
    {
    auto c4_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->m20.sub_0e591d0(&fr0, 28, 0, 1);
    c4.on = false;
    }
    x0_2->mac = 65280;
    x0_2->mae = 255;
    x0_2->ma0 = &data_1c283e8;
    x0_2->m20.m0 = &data_1c28370;
    x0_2->ma8 = 0;
    x0_2->md0 = nullptr;
    x0_2->me0 = nullptr;
    x0_2->m1d8 = &data_1b55ee0;
    x0_2->m1e0 = 0;
    (unsigned long)__builtin_memset(&x0_2->m1e8, 0, 280);
    x0_5 = x0_2->m30;
    x0_2->m300 = 1;
    x0_2->m308 = nullptr;
    x0_2->m310 = nullptr;
    x0_2->m318 = nullptr;
    if (x0_5) {
        goto Lec2e80;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
Lec2e30:;
    ((Owner*)x0_2)->__release_shared();
Lec2e44:;
    result.m0 = &x0_2->m20;
    result.m8 = x0_2;
    return result;
Lec2e80:;
    if ((unsigned long)x0_5->m8 != 0xfffffffffffffffful) {
        goto Lec2e44;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_5)->__release_weak();
    goto Lec2e30;
}
}

namespace at_ec3240 {
struct C_ec3240_1;
struct C_ec3240_9;
struct C_ec3240_2;
struct C_ec3240_8;
struct C_ec3240_4;
struct C_ec3240_7;
struct C_ec3240_6;
struct C_ec3240;
struct C_ec3240_3;
struct C_ec3240_5;
struct C_ec3240_1 {
    Owner* m0;
    char _8[0x10];
};
struct C_ec3240_9 {
    void sub_0ec3640();
};
struct C_ec3240_2 {
    void sub_111f2b0();
    void* m0;
};
struct C_ec3240_8 {
    void sub_0ec3780();
};
struct C_ec3240_4 {
    void sub_0e6da10();
    char _0[0xf0];
};
struct C_ec3240_7 {
};
struct C_ec3240_6 {
};
struct C_ec3240 {
    void sub_0e59540();
    void f_ec3240();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_ec3240_6 m90;
    char _91[0x1f];
    C_ec3240_5* mb0;
    char _b8[0x188];
    C_ec3240_4 m240;
    char _330[0x1e8];
    Owner* m518;
    char _520[0x10];
    C_ec3240_7 m530;
    char _531[0x1f];
    C_ec3240_3* m550;
    char _558[0x8];
    C_ec3240_8 m560;
    char _561[0x51f];
    C_ec3240_2 ma80;
    char _a88[0x10];
    Owner* ma98;
    char _aa0[0x10];
    Owner* mab0;
    char _ab8[0xe0];
    C_ec3240_9 mb98;
    char _b99[0xff];
    C_ec3240_1 mc98;
    char _cb0[0xa8];
    Owner* md58;
};
struct C_ec3240_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ec3240_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1bda908;
extern char data_1c2b210;
void C_ec3240::f_ec3240() {
    Owner* x20_1 = md58;
    m0 = &data_1c2b210;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_ec3240_1* ar0 = &mc98;
    C_ec3240_1* el0 = ar0 + 8;
    do {
        el0 = el0 - 1;
        Owner* x20_2 = el0->m0;
        if (x20_2) {
            x20_2->__release_shared();
        }
    } while (el0 != ar0);
    mb98.sub_0ec3640();
    C_ec3240_2* x20_10 = &ma80;
    ma80.m0 = &data_1bda908;
    Owner* x21_1 = mab0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = ma98;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x20_10->sub_111f2b0();
    m560.sub_0ec3780();
    C_ec3240_3* x0_4p = m550;
    if ((void*)&m530 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    Owner* x20_11 = m518;
    if (x20_11) {
        x20_11->__release_shared();
    }
    C_ec3240_4* ar1 = &m240;
    C_ec3240_4* el1 = ar1 + 3;
    do {
        el1 = el1 - 1;
        el1->sub_0e6da10();
    } while (el1 != ar1);
    C_ec3240_5* x0_8p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_8p) {
        if (x0_8p) {
            x0_8p->v5();
        }
    } else {
        x0_8p->v4();
    }
    sub_0e59540();
}
}

namespace at_ec44b0 {
struct C_ec44b0_8;
struct C_ec44b0_7;
struct C_ec44b0_6;
struct C_ec44b0_5;
struct C_ec44b0_4;
struct C_ec44b0_3;
struct C_ec44b0_2;
struct C_ec44b0_1;
struct C_ec44b0;
struct C_ec44b0_8 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_7 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_6 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_5 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_4 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_3 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_2 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0_1 {
    void sub_0e5ada0();
    void* m0;
};
struct C_ec44b0 {
    void sub_0e5ada0();
    void f_ec44b0();
    void* m0;
    char _8[0x90];
    Owner* m98;
    char _a0[0x8];
    C_ec44b0_1 ma8;
    char _b0[0x90];
    Owner* m140;
    char _148[0x8];
    C_ec44b0_2 m150;
    char _158[0x90];
    Owner* m1e8;
    char _1f0[0x8];
    C_ec44b0_3 m1f8;
    char _200[0x90];
    Owner* m290;
    char _298[0x8];
    C_ec44b0_4 m2a0;
    char _2a8[0x90];
    Owner* m338;
    char _340[0x8];
    C_ec44b0_5 m348;
    char _350[0x90];
    Owner* m3e0;
    char _3e8[0x8];
    C_ec44b0_6 m3f0;
    char _3f8[0x90];
    Owner* m488;
    char _490[0x8];
    C_ec44b0_7 m498;
    char _4a0[0x90];
    Owner* m530;
    char _538[0x8];
    C_ec44b0_8 m540;
    char _548[0x90];
    Owner* m5d8;
};
extern char data_1c2f9f8;
void C_ec44b0::f_ec44b0() {
    m540.m0 = &data_1c2f9f8;
    Owner* x21_1 = m5d8;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m540.sub_0e5ada0();
    Owner* x21_2 = m530;
    m498.m0 = &data_1c2f9f8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m498.sub_0e5ada0();
    Owner* x21_3 = m488;
    m3f0.m0 = &data_1c2f9f8;
    if (x21_3) {
        x21_3->__release_shared();
    }
    m3f0.sub_0e5ada0();
    Owner* x21_4 = m3e0;
    m348.m0 = &data_1c2f9f8;
    if (x21_4) {
        x21_4->__release_shared();
    }
    m348.sub_0e5ada0();
    Owner* x21_5 = m338;
    m2a0.m0 = &data_1c2f9f8;
    if (x21_5) {
        x21_5->__release_shared();
    }
    m2a0.sub_0e5ada0();
    Owner* x21_6 = m290;
    m1f8.m0 = &data_1c2f9f8;
    if (x21_6) {
        x21_6->__release_shared();
    }
    m1f8.sub_0e5ada0();
    Owner* x21_7 = m1e8;
    m150.m0 = &data_1c2f9f8;
    if (x21_7) {
        x21_7->__release_shared();
    }
    m150.sub_0e5ada0();
    ma8.m0 = &data_1c2f9f8;
    Owner* x21_8 = m140;
    if (x21_8) {
        x21_8->__release_shared();
    }
    ma8.sub_0e5ada0();
    Owner* x20_10 = m98;
    m0 = &data_1c2f9f8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    sub_0e5ada0();
}
}

namespace at_ec4e30 {
struct C_ec4e30_2;
struct C_ec4e30_1;
struct C_ec4e30;
struct C_ec4e30_2 {
    void sub_0e8ade0();
};
struct C_ec4e30_1 {
    void sub_0e59540();
    void* m0;
};
struct C_ec4e30 {
    void f_ec4e30();
    void* m0;
    char _8[0x10];
    C_ec4e30_1 m18;
    char _20[0x70];
    C_ec4e30_2 m90;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c280c0;
extern char data_1c28fe8;
void C_ec4e30::f_ec4e30() {
    m0 = &data_1c28fe8;
    m18.m0 = &data_1c280c0;
    m90.sub_0e8ade0();
    m18.sub_0e59540();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_ec4e80 {
struct C_ec4e80_2;
struct C_ec4e80_1;
struct C_ec4e80;
struct C_ec4e80_2 {
    void sub_0e8ade0();
};
struct C_ec4e80_1 {
    void sub_0e59540();
    void* m0;
};
struct C_ec4e80 {
    void f_ec4e80();
    void* m0;
    char _8[0x10];
    C_ec4e80_1 m18;
    char _20[0x70];
    C_ec4e80_2 m90;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c280c0;
extern char data_1c28fe8;
void C_ec4e80::f_ec4e80() {
    m0 = &data_1c28fe8;
    m18.m0 = &data_1c280c0;
    m90.sub_0e8ade0();
    m18.sub_0e59540();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_ec6620 {
struct C_ec6620;
struct C_ec6620_1;
struct C_ec6620 {
    C_ec6620_1 f_ec6620();
    char _0[0x8];
    unsigned m8;
};
struct C_ec6620_1 {
    void sub_0ec6630(unsigned);
    C_ec6620_1() {}
    C_ec6620_1(const C_ec6620_1&);
};
C_ec6620_1 C_ec6620::f_ec6620() {
    C_ec6620_1 result;
    result.sub_0ec6630(m8);
    return result;
}
}

namespace at_ec77a0 {
struct C_ec77a0;
struct C_ec77a0_1;
struct C_ec77a0_2;
struct C_ec77a0 {
    C_ec77a0_1 f_ec77a0();
    char _0[0x8];
    unsigned m8;
};
struct C_ec77a0_1 {
    C_ec77a0_1() {}
    C_ec77a0_1(const C_ec77a0_1&);
    void* m0;
    void* m8;
};
struct C_ec77a0_2 {
    void sub_0ec77e0(unsigned);
    void* m0;
    void* m8;
};
C_ec77a0_1 C_ec77a0::f_ec77a0() {
    C_ec77a0_1 result;
    C_ec77a0_2 fr0;
    unsigned x1_1 = m8;
    fr0.sub_0ec77e0(x1_1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    return result;
}
}

namespace at_ec7a10 {
struct C_ec7a10_2;
struct C_ec7a10_0;
struct C_ec7a10_1;
struct C_ec7a10_2 {
    void sub_0e8b6c0();
};
struct C_ec7a10_0 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_ec7a10_2 m20;
    char _21[0x7];
    void* m28;
    C_ec7a10_0* m30;
};
struct C_ec7a10_1 {
    C_ec7a10_1() {}
    C_ec7a10_1(const C_ec7a10_1&);
    void* m0;
    C_ec7a10_0* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c29558;
C_ec7a10_1 f_ec7a10() {
    C_ec7a10_0* x0_2;
    C_ec7a10_0* x0_4;
    C_ec7a10_1 result;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_ec7a10_0*)::operator new(33264);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c29558;
    cw.on = true;
    x0_2->m20.sub_0e8b6c0();
    cw.on = false;
    x0_4 = x0_2->m30;
    if (x0_4) {
        goto Lec7ad0;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
Lec7a88:;
    ((Owner*)x0_2)->__release_shared();
Lec7a9c:;
    result.m0 = &x0_2->m20;
    result.m8 = x0_2;
    return result;
Lec7ad0:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Lec7a9c;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Lec7a88;
}
}

namespace at_eca930 {
struct C_eca930;
struct C_eca930_1;
struct C_eca930_2;
struct C_eca930_3;
struct C_eca930_4;
struct C_eca930 {
    void f_eca930();
    C_eca930_2* m0;
    C_eca930_1* m8;
    void* m10;
};
struct C_eca930_1 {
    C_eca930_4* m0;
    C_eca930_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_eca930_2 {
    char _0[0x8];
    C_eca930_3* m8;
};
struct C_eca930_3 {
    C_eca930_4* m0;
};
struct C_eca930_4 {
    char _0[0x8];
    C_eca930_3* m8;
};
void C_eca930::f_eca930() {
    C_eca930_1* x22_1;
    if (m10) {
        C_eca930_2* x8_2 = m0;
        C_eca930_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                x22_1 = x20_1->m8;
                Owner* x21_1 = x20_1->m18;
                if (x21_1) {
                    x21_1->__release_shared();
                }
                ::operator delete(x20_1);
                x20_1 = x22_1;
            } while ((void*)x22_1 != (void*)this);
        }
    }
}
}

namespace at_eca9e0 {
struct C_eca9e0;
struct C_eca9e0_1;
struct C_eca9e0 {
    void f_eca9e0();
    C_eca9e0_1* m0;
    C_eca9e0_1* m8;
};
struct C_eca9e0_1 {
    char _0[0x10];
    Owner* m10;
    char _18[0x10];
    Owner* m28;
    char _30[0x8];
};
void C_eca9e0::f_eca9e0() {
    C_eca9e0_1* x21_1 = m0;
    if (x21_1) {
        C_eca9e0_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = x22_1 - 1;
            Owner* x20_1 = x22_1->m28;
            if (x20_1) {
                x20_1->__release_shared();
            }
            Owner* x20_2 = x22_1->m10;
            if (x20_2) {
                x20_2->__release_shared();
            }
        }
        C_eca9e0_1* x0_5 = m0;
        m8 = x21_1;
        ::operator delete(x0_5);
        return;
    }
}
}

namespace at_ecd0f0 {
struct C_ecd0f0_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_ecd0f0_0() {}
    C_ecd0f0_0(const C_ecd0f0_0&);
};
C_ecd0f0_0 f_ecd0f0(void* x0, void* x1) {
    C_ecd0f0_0 result;
    result.sub_00081b0(4098, 32768, x1);
    return result;
}
}

namespace at_ecd140 {
struct C_ecd140_0;
struct C_ecd140_1;
struct C_ecd140_0 {
    unsigned char m0;
};
struct C_ecd140_1 {
    void* m0;
};
void sub_0ecd200();
extern C_ecd140_0 data_1cc3118;
extern C_ecd140_1 data_1cc3120;
extern char data_1cc3130;
void* f_ecd140() {
    if (!((unsigned long)__atomic_load_n(&data_1cc3118.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc3118) != 0) {
        sub_0ecd200();
        data_1cc3120.m0 = &data_1cc3130;
        __cxa_guard_release(&data_1cc3118);
    }
    return &data_1cc3120;
}
}

namespace at_ecd1d0 {
struct C_ecd1d0 {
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
    virtual void v19(void*);
    void f_ecd1d0(void* x1);
};
void C_ecd1d0::f_ecd1d0(void* x1) {
    v19(x1);
}
}

namespace at_ecd1e0 {
struct C_ecd1e0;
struct C_ecd1e0_1;
struct C_ecd1e0 {
    void f_ecd1e0(void* x1);
    char _0[0x10];
    C_ecd1e0_1* m10;
    char _18[0x1a];
    unsigned short m32;
};
struct C_ecd1e0_1 {
    void sub_11220c0(void*, unsigned);
};
void C_ecd1e0::f_ecd1e0(void* x1) {
    m10->sub_11220c0(x1, m32);
}
}

namespace at_ecd200 {
struct C_ecd200_0;
struct C_ecd200_1;
struct C_ecd200_0 {
    unsigned char m0;
};
struct C_ecd200_1 {
    void* m0;
};
extern C_ecd200_0 data_1cc3128;
extern C_ecd200_1 data_1cc3130;
void f_ecd200() {
    if ((unsigned long)__atomic_load_n(&data_1cc3128.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cc3128) == 0) {
        return;
    }
    data_1cc3130.m0 = nullptr;
    __cxa_guard_release(&data_1cc3128);
}
}

}
// family 0x0ec1170 _ZN3per9at_ec11708C_ec11708f_ec1170Ev
// family 0x0ec1df0 _ZN3per9at_ec1df08f_ec1df0EPvj
// family 0x0ec2930 _ZN3per9at_ec29308f_ec2930Ev
// family 0x0ec2d20 _ZN3per9at_ec2d208f_ec2d20Ev
// family 0x0ec3240 _ZN3per9at_ec32408C_ec32408f_ec3240Ev
// family 0x0ec44b0 _ZN3per9at_ec44b08C_ec44b08f_ec44b0Ev
// family 0x0ec4e30 _ZN3per9at_ec4e308C_ec4e308f_ec4e30Ev
// family 0x0ec4e80 _ZN3per9at_ec4e808C_ec4e808f_ec4e80Ev
// family 0x0ec6620 _ZN3per9at_ec66208C_ec66208f_ec6620Ev
// family 0x0ec77a0 _ZN3per9at_ec77a08C_ec77a08f_ec77a0Ev
// family 0x0ec7a10 _ZN3per9at_ec7a108f_ec7a10Ev
// family 0x0eca930 _ZN3per9at_eca9308C_eca9308f_eca930Ev
// family 0x0eca9e0 _ZN3per9at_eca9e08C_eca9e08f_eca9e0Ev
// family 0x0ecd0f0 _ZN3per9at_ecd0f08f_ecd0f0EPvS1_
// family 0x0ecd140 _ZN3per9at_ecd1408f_ecd140Ev
// family 0x0ecd1d0 _ZN3per9at_ecd1d08C_ecd1d08f_ecd1d0EPv
// family 0x0ecd1e0 _ZN3per9at_ecd1e08C_ecd1e08f_ecd1e0EPv
// family 0x0ecd200 _ZN3per9at_ecd2008f_ecd200Ev
