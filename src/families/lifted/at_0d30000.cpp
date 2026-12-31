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
namespace at_d336d0 {
struct C_d336d0_0;
struct C_d336d0_1;
struct C_d336d0_4;
struct C_d336d0_3;
struct C_d336d0_2;
struct C_d336d0_0 {
    void* m0;
};
struct C_d336d0_1 {
    char _0[0x28];
    unsigned char m28;
};
struct C_d336d0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_d336d0_3 {
};
struct C_d336d0_2 {
    char _0[0x4ed];
    unsigned char m4ed;
    char _4ee[0x1652];
    C_d336d0_3 m1b40;
    char _1b41[0x28f];
    C_d336d0_4 m1dd0;
};
void sub_0d337a0(void*, void*, unsigned);
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d336d0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void f_d336d0(C_d336d0_2* x0) {
    C_d336d0_0* x0_4;
    unsigned long x8_1;
    x8_1 = x0->m4ed;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1 >= 64) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e02e0);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_4, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    if ((*(C_d336d0_1**)((char*)((char*)x0 + (x8_1 << 3)) + 4928))->m28 - 21 < 2u) {
        return;
    }
    sub_0d337a0(x0, &x0->m1b40, 1);
    itself(x0->m1dd0).v6(&x0->m1b40);
}
}

namespace at_d3e980 {
struct C_d3e980_0;
struct C_d3e980_1;
struct C_d3e980_2;
struct C_d3e980_3;
struct C_d3e980_4;
struct C_d3e980_0 {
    unsigned long m0;
    void* m8;
};
struct C_d3e980_1 {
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
    virtual Pair v23();
};
struct C_d3e980_2 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_d3e980_3* v24(unsigned);
};
struct C_d3e980_3 {
    C_d3e980_4* m0;
};
struct C_d3e980_4 {
    char _0[0x18];
    C_d3e980_1* m18;
};
void f_d3e980(C_d3e980_2* x0, unsigned p1) {
    C_d3e980_0 fr0;
    if (x0 && x0->v23(p1) != 0) {
        unsigned x20_1 = 0;
        do {
            C_d3e980_1* x0_4 = x0->v24(x20_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_4->v23(); }();
            unsigned long x0_5 = pairA(pr1);
            fr0.m0 = x0_5;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (unsigned)x0_5 & (0xffffffff ^ p1 << 5);
            x0->v19(x20_1, &fr0);
            x20_1 = x20_1 + 1;
        } while (x20_1 < (*(unsigned (***)(void*))x0)[23]((void*)x0));
    }
}
}

namespace at_d3f040 {
struct C_d3f040_0;
struct C_d3f040_1;
struct C_d3f040_2;
struct C_d3f040_0 {
    void sub_0d3f0a0(void*, void*);
    C_d3f040_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_d3f040_1 {
    char _0[0x20];
    Owner* m20;
};
struct C_d3f040_2 {
    void* m0;
};
void* f_d3f040(void* x0, C_d3f040_2* x1) {
    C_d3f040_0 fr8;
    void* x19_1 = x1->m0;
    fr8.sub_0d3f0a0(x0, x1);
    C_d3f040_1* x20_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x20_1) {
        if (fr8.m10 != 0) {
            Owner* x0_2 = x20_1->m20;
            if (x0_2) {
                x0_2->__release_weak();
            }
        }
        ::operator delete(x20_1);
    }
    return x19_1;
}
}

namespace at_d3f1d0 {
struct C_d3f1d0_22;
struct C_d3f1d0;
struct C_d3f1d0_1;
struct C_d3f1d0_2;
struct C_d3f1d0_3;
struct C_d3f1d0_4;
struct C_d3f1d0_5;
struct C_d3f1d0_6;
struct C_d3f1d0_7;
struct C_d3f1d0_8;
struct C_d3f1d0_9;
struct C_d3f1d0_10;
struct C_d3f1d0_11;
struct C_d3f1d0_12;
struct C_d3f1d0_13;
struct C_d3f1d0_14;
struct C_d3f1d0_15;
struct C_d3f1d0_16;
struct C_d3f1d0_17;
struct C_d3f1d0_18;
struct C_d3f1d0_19;
struct C_d3f1d0_20;
struct C_d3f1d0_21;
struct C_d3f1d0_23;
struct C_d3f1d0_24;
struct C_d3f1d0_25;
struct C_d3f1d0_26;
struct C_d3f1d0_27;
struct C_d3f1d0_28;
struct C_d3f1d0_29;
struct C_d3f1d0_30;
struct C_d3f1d0_31;
struct C_d3f1d0_32;
struct C_d3f1d0_33;
struct C_d3f1d0_34;
struct C_d3f1d0_35;
struct C_d3f1d0_36;
struct C_d3f1d0_37;
struct C_d3f1d0_38;
struct C_d3f1d0_39;
struct C_d3f1d0_40;
struct C_d3f1d0_41;
struct C_d3f1d0_42;
struct C_d3f1d0_43;
struct C_d3f1d0_22 {
    void sub_0d508b0(unsigned, void*);
};
struct C_d3f1d0 {
    void f_d3f1d0();
    char _0[0x1590];
    C_d3f1d0_22 m1590;
};
struct C_d3f1d0_1 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_23* m20;
    char _28[0x8];
};
struct C_d3f1d0_2 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_24* m20;
    char _28[0x8];
};
struct C_d3f1d0_3 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_25* m20;
    char _28[0x8];
};
struct C_d3f1d0_4 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_26* m20;
    char _28[0x8];
};
struct C_d3f1d0_5 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_27* m20;
    char _28[0x8];
};
struct C_d3f1d0_6 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_28* m20;
    char _28[0x8];
};
struct C_d3f1d0_7 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_29* m20;
    char _28[0x8];
};
struct C_d3f1d0_8 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_30* m20;
    char _28[0x8];
};
struct C_d3f1d0_9 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_31* m20;
    char _28[0x8];
};
struct C_d3f1d0_10 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_32* m20;
    char _28[0x8];
};
struct C_d3f1d0_11 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_33* m20;
    char _28[0x8];
};
struct C_d3f1d0_12 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_34* m20;
    char _28[0x8];
};
struct C_d3f1d0_13 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_35* m20;
    char _28[0x8];
};
struct C_d3f1d0_14 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_36* m20;
    char _28[0x8];
};
struct C_d3f1d0_15 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_37* m20;
    char _28[0x8];
};
struct C_d3f1d0_16 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_38* m20;
    char _28[0x8];
};
struct C_d3f1d0_17 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_39* m20;
    char _28[0x8];
};
struct C_d3f1d0_18 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_40* m20;
    char _28[0x8];
};
struct C_d3f1d0_19 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_41* m20;
    char _28[0x8];
};
struct C_d3f1d0_20 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_42* m20;
    char _28[0x8];
};
struct C_d3f1d0_21 {
    void* m0;
    char _8[0x18];
    C_d3f1d0_43* m20;
    char _28[0x8];
};
struct C_d3f1d0_23 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_24 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_25 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_26 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_27 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_29 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_31 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_32 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_33 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_34 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_35 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_36 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_37 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_38 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_39 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_41 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_42 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d3f1d0_43 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c18cb8;
extern char data_1c18d00;
extern char data_1c18d48;
extern char data_1c18d90;
extern char data_1c18dd8;
extern char data_1c18e20;
extern char data_1c18e68;
extern char data_1c18eb0;
extern char data_1c18ef8;
extern char data_1c18f40;
extern char data_1c18f88;
extern char data_1c18fd0;
extern char data_1c19018;
extern char data_1c19060;
extern char data_1c190a8;
extern char data_1c190f0;
extern char data_1c19138;
extern char data_1c19180;
extern char data_1c191c8;
extern char data_1c19210;
extern char data_1c19258;
void C_d3f1d0::f_d3f1d0() {
    C_d3f1d0_1 fr3c0;
    C_d3f1d0_2 fr390;
    C_d3f1d0_3 fr360;
    C_d3f1d0_4 fr330;
    C_d3f1d0_5 fr300;
    C_d3f1d0_6 fr2d0;
    C_d3f1d0_7 fr2a0;
    C_d3f1d0_8 fr270;
    C_d3f1d0_9 fr240;
    C_d3f1d0_10 fr210;
    C_d3f1d0_11 fr1e0;
    C_d3f1d0_12 fr1b0;
    C_d3f1d0_13 fr180;
    C_d3f1d0_14 fr150;
    C_d3f1d0_15 fr120;
    C_d3f1d0_16 frf0;
    C_d3f1d0_17 frc0;
    C_d3f1d0_18 fr90;
    C_d3f1d0_19 fr60;
    C_d3f1d0_20 fr30;
    C_d3f1d0_21 fr0;
    C_d3f1d0_22* x19_1 = &m1590;
    fr3c0.m0 = &data_1c18cb8;
    fr3c0.m20 = (C_d3f1d0_23*)&fr3c0;
    x19_1->sub_0d508b0(1, &fr3c0);
    C_d3f1d0_23* x0_2p = fr3c0.m20;
    if ((void*)&fr3c0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    fr390.m0 = &data_1c18d00;
    fr390.m20 = (C_d3f1d0_24*)&fr390;
    x19_1->sub_0d508b0(3, &fr390);
    C_d3f1d0_24* x0_4p = fr390.m20;
    if ((void*)&fr390 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    fr360.m0 = &data_1c18d48;
    fr360.m20 = (C_d3f1d0_25*)&fr360;
    x19_1->sub_0d508b0(4, &fr360);
    C_d3f1d0_25* x0_6p = fr360.m20;
    if ((void*)&fr360 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
    fr330.m0 = &data_1c18d90;
    fr330.m20 = (C_d3f1d0_26*)&fr330;
    x19_1->sub_0d508b0(5, &fr330);
    C_d3f1d0_26* x0_8p = fr330.m20;
    if ((void*)&fr330 == (void*)x0_8p) {
        x0_8p->v4();
    } else {
        if (x0_8p) {
            x0_8p->v5();
        }
    }
    fr300.m0 = &data_1c18dd8;
    fr300.m20 = (C_d3f1d0_27*)&fr300;
    x19_1->sub_0d508b0(2, &fr300);
    C_d3f1d0_27* x0_10p = fr300.m20;
    if ((void*)&fr300 == (void*)x0_10p) {
        x0_10p->v4();
    } else {
        if (x0_10p) {
            x0_10p->v5();
        }
    }
    fr2d0.m0 = &data_1c18e20;
    fr2d0.m20 = (C_d3f1d0_28*)&fr2d0;
    x19_1->sub_0d508b0(6, &fr2d0);
    C_d3f1d0_28* x0_12p = fr2d0.m20;
    if ((void*)&fr2d0 == (void*)x0_12p) {
        x0_12p->v4();
    } else {
        if (x0_12p) {
            x0_12p->v5();
        }
    }
    fr2a0.m0 = &data_1c18e68;
    fr2a0.m20 = (C_d3f1d0_29*)&fr2a0;
    x19_1->sub_0d508b0(7, &fr2a0);
    C_d3f1d0_29* x0_14p = fr2a0.m20;
    if ((void*)&fr2a0 == (void*)x0_14p) {
        x0_14p->v4();
    } else {
        if (x0_14p) {
            x0_14p->v5();
        }
    }
    fr270.m0 = &data_1c18eb0;
    fr270.m20 = (C_d3f1d0_30*)&fr270;
    x19_1->sub_0d508b0(8, &fr270);
    C_d3f1d0_30* x0_16p = fr270.m20;
    if ((void*)&fr270 == (void*)x0_16p) {
        x0_16p->v4();
    } else {
        if (x0_16p) {
            x0_16p->v5();
        }
    }
    fr240.m0 = &data_1c18ef8;
    fr240.m20 = (C_d3f1d0_31*)&fr240;
    x19_1->sub_0d508b0(9, &fr240);
    C_d3f1d0_31* x0_18p = fr240.m20;
    if ((void*)&fr240 == (void*)x0_18p) {
        x0_18p->v4();
    } else {
        if (x0_18p) {
            x0_18p->v5();
        }
    }
    fr210.m0 = &data_1c18f40;
    fr210.m20 = (C_d3f1d0_32*)&fr210;
    x19_1->sub_0d508b0(10, &fr210);
    C_d3f1d0_32* x0_20p = fr210.m20;
    if ((void*)&fr210 == (void*)x0_20p) {
        x0_20p->v4();
    } else {
        if (x0_20p) {
            x0_20p->v5();
        }
    }
    fr1e0.m0 = &data_1c18f88;
    fr1e0.m20 = (C_d3f1d0_33*)&fr1e0;
    x19_1->sub_0d508b0(11, &fr1e0);
    C_d3f1d0_33* x0_22p = fr1e0.m20;
    if ((void*)&fr1e0 == (void*)x0_22p) {
        x0_22p->v4();
    } else {
        if (x0_22p) {
            x0_22p->v5();
        }
    }
    fr1b0.m0 = &data_1c18fd0;
    fr1b0.m20 = (C_d3f1d0_34*)&fr1b0;
    x19_1->sub_0d508b0(12, &fr1b0);
    C_d3f1d0_34* x0_24p = fr1b0.m20;
    if ((void*)&fr1b0 == (void*)x0_24p) {
        x0_24p->v4();
    } else {
        if (x0_24p) {
            x0_24p->v5();
        }
    }
    fr180.m0 = &data_1c19018;
    fr180.m20 = (C_d3f1d0_35*)&fr180;
    x19_1->sub_0d508b0(13, &fr180);
    C_d3f1d0_35* x0_26p = fr180.m20;
    if ((void*)&fr180 == (void*)x0_26p) {
        x0_26p->v4();
    } else {
        if (x0_26p) {
            x0_26p->v5();
        }
    }
    fr150.m0 = &data_1c19060;
    fr150.m20 = (C_d3f1d0_36*)&fr150;
    x19_1->sub_0d508b0(14, &fr150);
    C_d3f1d0_36* x0_28p = fr150.m20;
    if ((void*)&fr150 == (void*)x0_28p) {
        x0_28p->v4();
    } else {
        if (x0_28p) {
            x0_28p->v5();
        }
    }
    fr120.m0 = &data_1c190a8;
    fr120.m20 = (C_d3f1d0_37*)&fr120;
    x19_1->sub_0d508b0(15, &fr120);
    C_d3f1d0_37* x0_30p = fr120.m20;
    if ((void*)&fr120 == (void*)x0_30p) {
        x0_30p->v4();
    } else {
        if (x0_30p) {
            x0_30p->v5();
        }
    }
    frf0.m0 = &data_1c190f0;
    frf0.m20 = (C_d3f1d0_38*)&frf0;
    x19_1->sub_0d508b0(21, &frf0);
    C_d3f1d0_38* x0_32p = frf0.m20;
    if ((void*)&frf0 == (void*)x0_32p) {
        x0_32p->v4();
    } else {
        if (x0_32p) {
            x0_32p->v5();
        }
    }
    frc0.m0 = &data_1c19138;
    frc0.m20 = (C_d3f1d0_39*)&frc0;
    x19_1->sub_0d508b0(16, &frc0);
    C_d3f1d0_39* x0_34p = frc0.m20;
    if ((void*)&frc0 == (void*)x0_34p) {
        x0_34p->v4();
    } else {
        if (x0_34p) {
            x0_34p->v5();
        }
    }
    fr90.m0 = &data_1c19180;
    fr90.m20 = (C_d3f1d0_40*)&fr90;
    x19_1->sub_0d508b0(17, &fr90);
    C_d3f1d0_40* x0_36p = fr90.m20;
    if ((void*)&fr90 == (void*)x0_36p) {
        x0_36p->v4();
    } else {
        if (x0_36p) {
            x0_36p->v5();
        }
    }
    fr60.m0 = &data_1c191c8;
    fr60.m20 = (C_d3f1d0_41*)&fr60;
    x19_1->sub_0d508b0(18, &fr60);
    C_d3f1d0_41* x0_38p = fr60.m20;
    if ((void*)&fr60 == (void*)x0_38p) {
        x0_38p->v4();
    } else {
        if (x0_38p) {
            x0_38p->v5();
        }
    }
    fr30.m0 = &data_1c19210;
    fr30.m20 = (C_d3f1d0_42*)&fr30;
    x19_1->sub_0d508b0(19, &fr30);
    C_d3f1d0_42* x0_40p = fr30.m20;
    if ((void*)&fr30 == (void*)x0_40p) {
        x0_40p->v4();
    } else {
        if (x0_40p) {
            x0_40p->v5();
        }
    }
    fr0.m0 = &data_1c19258;
    fr0.m20 = (C_d3f1d0_43*)&fr0;
    x19_1->sub_0d508b0(20, &fr0);
    C_d3f1d0_43* x0_42p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_42p) {
        x0_42p->v4();
    } else {
        if (x0_42p) {
            x0_42p->v5();
        }
    }
}
}

}
// family 0x0d336d0 _ZN3per9at_d336d08f_d336d0EPNS0_10C_d336d0_2E
// family 0x0d3e980 _ZN3per9at_d3e9808f_d3e980EPNS0_10C_d3e980_2Ej
// family 0x0d3f040 _ZN3per9at_d3f0408f_d3f040EPvPNS0_10C_d3f040_2E
// family 0x0d3f1d0 _ZN3per9at_d3f1d08C_d3f1d08f_d3f1d0Ev
