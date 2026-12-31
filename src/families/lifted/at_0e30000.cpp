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
namespace at_e30870 {
struct C_e30870;
struct C_e30870_1;
struct C_e30870_2;
struct C_e30870_3;
struct C_e30870_4;
struct C_e30870_5;
struct C_e30870_6;
struct C_e30870_7;
struct C_e30870 {
    void sub_001de40();
    void f_e30870();
    char _0[0x2a8];
    void* m2a8;
    C_e30870_1* m2b0;
    void* m2b8;
    C_e30870_2* m2c0;
    void* m2c8;
    C_e30870_3* m2d0;
    void* m2d8;
    C_e30870_4* m2e0;
    void* m2e8;
    C_e30870_5* m2f0;
    void* m2f8;
    C_e30870_6* m300;
    void* m308;
    C_e30870_7* m310;
};
struct C_e30870_1 {
    void sub_0650360();
};
struct C_e30870_2 {
    void sub_0699270();
};
struct C_e30870_3 {
    void sub_0643b40();
};
struct C_e30870_4 {
    void sub_02942a0();
};
struct C_e30870_5 {
    void sub_067ef50();
};
struct C_e30870_6 {
    void sub_068ce00();
};
struct C_e30870_7 {
    void sub_0663010();
};
LOCAL void C_e30870::f_e30870() {
    m2a8 = nullptr;
    C_e30870_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_0650360();
    C_e30870_2* x0_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    x0_2->sub_0699270();
    C_e30870_3* x0_3 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    x0_3->sub_0643b40();
    C_e30870_4* x0_4 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    x0_4->sub_02942a0();
    C_e30870_5* x0_5 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    x0_5->sub_067ef50();
    C_e30870_6* x0_6 = m300;
    m2f8 = nullptr;
    m300 = nullptr;
    x0_6->sub_068ce00();
    C_e30870_7* x0_7 = m310;
    m308 = nullptr;
    m310 = nullptr;
    x0_7->sub_0663010();
    sub_001de40();
}
}

namespace at_e30b10 {
struct C_e30b10 {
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
    virtual void v32(void*);
    void sub_0e30b50();
    void f_e30b10(void* x1);
};
void C_e30b10::f_e30b10(void* x1) {
    v32(x1);
    if (x1) {
        sub_0e30b50();
        return;
    }
}
}

namespace at_e30b50 {
struct C_e30b50;
struct C_e30b50_1;
struct C_e30b50_2;
struct C_e30b50_3;
struct C_e30b50_4;
struct C_e30b50_5;
struct C_e30b50_6;
struct C_e30b50 {
    void f_e30b50() noexcept;
    char _0[0x2b8];
    C_e30b50_1* m2b8;
    char _2c0[0x8];
    C_e30b50_2* m2c8;
    char _2d0[0x8];
    C_e30b50_3* m2d8;
    char _2e0[0x8];
    C_e30b50_4* m2e8;
    char _2f0[0x8];
    C_e30b50_5* m2f8;
    char _300[0x8];
    C_e30b50_6* m308;
};
struct C_e30b50_1 {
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
struct C_e30b50_2 {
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
struct C_e30b50_3 {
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
struct C_e30b50_4 {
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
struct C_e30b50_5 {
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
struct C_e30b50_6 {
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
void C_e30b50::f_e30b50() noexcept {
    C_e30b50_1* x0_1 = m2b8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e30b50_2* x0_2 = m2c8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    C_e30b50_3* x0_3 = m2d8;
    bool x8_5 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_3)) {
        x0_3->v10();
    }
    C_e30b50_4* x0_4 = m2e8;
    bool x8_7 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_7 != isActive((const void*)x0_4)) {
        x0_4->v10();
    }
    C_e30b50_5* x0_5 = m2f8;
    bool x8_9 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 & 0xfffffffe;
    if (x8_9 != isActive((const void*)x0_5)) {
        x0_5->v10();
    }
    C_e30b50_6* x0_6 = m308;
    bool x8_11 = isActive((const void*)x0_6);
    x0_6->m40 = x0_6->m40 & 0xfffffffe;
    if (x8_11 != isActive((const void*)x0_6)) {
        x0_6->v10();
    }
}
}

namespace at_e30e20 {
struct C_e30e20;
struct C_e30e20_1;
struct C_e30e20_2;
struct C_e30e20_3;
struct C_e30e20_4;
struct C_e30e20_5;
struct C_e30e20_6;
struct C_e30e20 {
    void f_e30e20(C_e30e20_4* x1);
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_e30e20_1 {
    void sub_0e30f30(void*);
};
struct C_e30e20_2 {
    void sub_0e30e90(void*);
    C_e30e20_1* m0;
    C_e30e20_5* m8;
};
struct C_e30e20_3 {
    void sub_0e30ca0(void*, void*);
    char _0[0x8];
    C_e30e20_6* m8;
};
struct C_e30e20_4 {
    void* m0;
};
struct C_e30e20_5 {
    void sub_00f06e0() noexcept;
};
struct C_e30e20_6 {
    void sub_00f0920();
};
void C_e30e20::f_e30e20(C_e30e20_4* x1) {
    C_e30e20_1* x19_1;
    C_e30e20_2 fr10;
    C_e30e20_3 fr0;
    fr10.sub_0e30e90(x1->m0);
    x19_1 = fr10.m0;
    {
    auto c2_ = [&]() INLINE {
        fr10.m8->sub_00f06e0();
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_0e30ca0(m8, m10);
    c2.on = false;
    }
    x19_1->sub_0e30f30(&fr0);
    fr0.m8->sub_00f0920();
    fr10.m8->sub_00f06e0();
}
}

namespace at_e30e90 {
struct C_e30e90;
struct C_e30e90_1;
struct C_e30e90_2;
struct C_e30e90 {
    void sub_0e30f70(void*, void*);
    void f_e30e90(void* x1);
};
struct C_e30e90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e30e90_2 {
    void* m0;
    char _8[0x18];
    C_e30e90_1* m20;
    char _28[0x8];
};
extern char data_1c25350;
void C_e30e90::f_e30e90(void* x1) {
    C_e30e90_1* x0_1p;
    C_e30e90_2 fr0;
    fr0.m0 = &data_1c25350;
    fr0.m20 = (C_e30e90_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_e30e90_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e30f70(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_e30f30 {
struct C_e30f30;
struct C_e30f30_1;
struct C_e30f30_2;
struct C_e30f30 {
    void f_e30f30(C_e30f30_2* x1);
    char _0[0x68];
    void* m68;
    C_e30f30_1* m70;
};
struct C_e30f30_1 {
    void sub_00f0920();
};
struct C_e30f30_2 {
    void* m0;
    C_e30f30_1* m8;
};
LOCAL void C_e30f30::f_e30f30(C_e30f30_2* x1) {
    void* x8_1 = x1->m0;
    C_e30f30_1* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    m68 = x8_1;
    C_e30f30_1* x8_2 = m70;
    m70 = x9_1;
    x8_2->sub_00f0920();
}
}

namespace at_e31330 {
struct C_e31330_2;
struct C_e31330_0;
struct C_e31330_3;
struct C_e31330_1;
struct C_e31330_2 {
    void sub_0e31140(void*);
};
struct C_e31330_0 {
    void* m0;
    char _8[0x8];
    C_e31330_2 m10;
};
struct C_e31330_3 {
};
struct C_e31330_1 {
    char _0[0x10];
    C_e31330_3 m10;
};
extern char data_1c25398;
void* f_e31330(C_e31330_1* x0) {
    C_e31330_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e31330_0*)::operator new(64);
    x0_2->m0 = &data_1c25398;
    cw.on = true;
    x0_2->m10.sub_0e31140(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_e31390 {
struct C_e31390_2;
struct C_e31390_0;
struct C_e31390_3;
struct C_e31390_1;
struct C_e31390_2 {
};
struct C_e31390_0 {
    char _0[0x10];
    C_e31390_2 m10;
};
struct C_e31390_3 {
    void sub_0e31140(void*);
};
struct C_e31390_1 {
    void* m0;
    char _8[0x8];
    C_e31390_3 m10;
};
extern char data_1c25398;
void f_e31390(C_e31390_0* x0, C_e31390_1* x1) {
    x1->m0 = &data_1c25398;
    x1->m10.sub_0e31140(&x0->m10);
}
}

namespace at_e31440 {
struct C_e31440;
struct C_e31440_1;
struct C_e31440_2;
struct C_e31440_3;
struct C_e31440 {
    bool f_e31440(void* x1);
    char _0[0x20];
    C_e31440_2* m20;
};
struct C_e31440_1 {
    void sub_0e31210(void*);
    void* m0;
    C_e31440_3* m8;
};
struct C_e31440_2 {
    bool sub_0e314b0(void*);
};
struct C_e31440_3 {
    void sub_00f06e0() noexcept;
};
bool C_e31440::f_e31440(void* x1) {
    bool x0_3;
    bool x19_2;
    C_e31440_1 fr0;
    fr0.sub_0e31210(x1);
    if (fr0.m0) {
        {
        auto c3_ = [&]() INLINE {
            fr0.m8->sub_00f06e0();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3 = m20->sub_0e314b0(&fr0);
        c3.on = false;
        }
        x19_2 = x0_3;
    } else {
        x19_2 = 0;
    }
    fr0.m8->sub_00f06e0();
    return x19_2;
}
}

namespace at_e31610 {
struct C_e31610;
struct C_e31610_1;
struct C_e31610_2;
struct C_e31610 {
    void f_e31610() noexcept;
    char _0[0x2a8];
    C_e31610_1* m2a8;
    char _2b0[0x8];
    C_e31610_2* m2b8;
    char _2c0[0x58];
    unsigned char m318;
};
struct C_e31610_1 {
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
struct C_e31610_2 {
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
void C_e31610::f_e31610() noexcept {
    C_e31610_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31610_2* x0_2 = m2b8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m318 = 1;
}
}

namespace at_e316b0 {
struct C_e316b0;
struct C_e316b0_1;
struct C_e316b0_7;
struct C_e316b0_2;
struct C_e316b0_3;
struct C_e316b0_4;
struct C_e316b0_5;
struct C_e316b0_6;
struct C_e316b0 {
    void f_e316b0() noexcept;
    char _0[0x2a8];
    C_e316b0_1* m2a8;
    char _2b0[0x8];
    C_e316b0_4* m2b8;
    C_e316b0_5* m2c0;
    C_e316b0_6* m2c8;
    char _2d0[0x48];
    unsigned char m318;
};
struct C_e316b0_1 {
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
    void sub_0662780(void*, void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e316b0_7 {
};
struct C_e316b0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e316b0_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e316b0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e316b0_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e316b0_4 {
    char _0[0x80];
    C_e316b0_2* m80;
};
struct C_e316b0_5 {
    void sub_0699270() noexcept;
};
struct C_e316b0_6 {
    char _0[0x80];
    C_e316b0_3* m80;
};
extern char data_1cc6e10;
void C_e316b0::f_e316b0() noexcept {
    void* x21_2;
    void* x2_1;
    C_e316b0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e316b0_1* x20_1 = m2a8;
    C_e316b0_2* x21_1 = m2b8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x21_2 = &x21_1->mb0;
    } else {
        x21_2 = &data_1cc6e10;
    }
    C_e316b0_3* x22_1 = m2c8->m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x2_1 = &x22_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x20_1->sub_0662780(x21_2, x2_1);
    m2b8 = nullptr;
    C_e316b0_5* x0_3 = m2c0;
    m2c0 = nullptr;
    x0_3->sub_0699270();
    m318 = 2;
}
}

namespace at_e317b0 {
struct C_e317b0;
struct C_e317b0_1;
struct C_e317b0_2;
struct C_e317b0 {
    void f_e317b0() noexcept;
    char _0[0x2a8];
    C_e317b0_1* m2a8;
    char _2b0[0x18];
    C_e317b0_2* m2c8;
    char _2d0[0x48];
    unsigned char m318;
};
struct C_e317b0_1 {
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
struct C_e317b0_2 {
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
void C_e317b0::f_e317b0() noexcept {
    C_e317b0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e317b0_2* x0_2 = m2c8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m318 = 3;
}
}

namespace at_e31850 {
struct C_e31850;
struct C_e31850_1;
struct C_e31850_7;
struct C_e31850_2;
struct C_e31850_3;
struct C_e31850_4;
struct C_e31850_5;
struct C_e31850_6;
struct C_e31850 {
    void f_e31850() noexcept;
    char _0[0x2a8];
    C_e31850_1* m2a8;
    char _2b0[0x18];
    C_e31850_4* m2c8;
    C_e31850_5* m2d0;
    C_e31850_6* m2d8;
    char _2e0[0x38];
    unsigned char m318;
};
struct C_e31850_1 {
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
    void sub_06627d0(void*, void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e31850_7 {
};
struct C_e31850_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31850_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e31850_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31850_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e31850_4 {
    char _0[0x80];
    C_e31850_2* m80;
};
struct C_e31850_5 {
    void sub_0643b40() noexcept;
};
struct C_e31850_6 {
    char _0[0x80];
    C_e31850_3* m80;
};
extern char data_1cc6e10;
void C_e31850::f_e31850() noexcept {
    void* x21_2;
    void* x2_1;
    C_e31850_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31850_1* x20_1 = m2a8;
    C_e31850_2* x21_1 = m2c8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x21_2 = &x21_1->mb0;
    } else {
        x21_2 = &data_1cc6e10;
    }
    C_e31850_3* x22_1 = m2d8->m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x2_1 = &x22_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x20_1->sub_06627d0(x21_2, x2_1);
    m2c8 = nullptr;
    C_e31850_5* x0_3 = m2d0;
    m2d0 = nullptr;
    x0_3->sub_0643b40();
    m318 = 4;
}
}

namespace at_e31950 {
struct C_e31950;
struct C_e31950_1;
struct C_e31950_2;
struct C_e31950 {
    void f_e31950() noexcept;
    char _0[0x2a8];
    C_e31950_1* m2a8;
    char _2b0[0x28];
    C_e31950_2* m2d8;
    char _2e0[0x38];
    unsigned char m318;
};
struct C_e31950_1 {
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
struct C_e31950_2 {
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
void C_e31950::f_e31950() noexcept {
    C_e31950_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31950_2* x0_2 = m2d8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m318 = 5;
}
}

namespace at_e319f0 {
struct C_e319f0;
struct C_e319f0_1;
struct C_e319f0_7;
struct C_e319f0_2;
struct C_e319f0_3;
struct C_e319f0_4;
struct C_e319f0_5;
struct C_e319f0_6;
struct C_e319f0 {
    void f_e319f0() noexcept;
    char _0[0x2a8];
    C_e319f0_1* m2a8;
    char _2b0[0x28];
    C_e319f0_4* m2d8;
    C_e319f0_5* m2e0;
    C_e319f0_6* m2e8;
    char _2f0[0x28];
    unsigned char m318;
};
struct C_e319f0_1 {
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
    void sub_0662820(void*, void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e319f0_7 {
};
struct C_e319f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e319f0_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e319f0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e319f0_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e319f0_4 {
    char _0[0x80];
    C_e319f0_2* m80;
};
struct C_e319f0_5 {
    void sub_02942a0() noexcept;
};
struct C_e319f0_6 {
    char _0[0x80];
    C_e319f0_3* m80;
};
extern char data_1cc6e10;
void C_e319f0::f_e319f0() noexcept {
    void* x21_2;
    void* x2_1;
    C_e319f0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e319f0_1* x20_1 = m2a8;
    C_e319f0_2* x21_1 = m2d8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x21_2 = &x21_1->mb0;
    } else {
        x21_2 = &data_1cc6e10;
    }
    C_e319f0_3* x22_1 = m2e8->m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x2_1 = &x22_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x20_1->sub_0662820(x21_2, x2_1);
    m2d8 = nullptr;
    C_e319f0_5* x0_3 = m2e0;
    m2e0 = nullptr;
    x0_3->sub_02942a0();
    m318 = 6;
}
}

namespace at_e31af0 {
struct C_e31af0;
struct C_e31af0_1;
struct C_e31af0_3;
struct C_e31af0_2;
struct C_e31af0 {
    void f_e31af0() noexcept;
    char _0[0x2a8];
    C_e31af0_1* m2a8;
    char _2b0[0x38];
    C_e31af0_2* m2e8;
    char _2f0[0x28];
    unsigned char m318;
};
struct C_e31af0_1 {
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
struct C_e31af0_3 {
    void sub_06810e0(unsigned) noexcept;
};
struct C_e31af0_2 {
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
    char _44[0xfac];
    C_e31af0_3 mff0;
};
void C_e31af0::f_e31af0() noexcept {
    C_e31af0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31af0_2* x0_2 = m2e8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m2e8->mff0.sub_06810e0(2);
    m318 = 7;
}
}

namespace at_e31ba0 {
struct C_e31ba0;
struct C_e31ba0_1;
struct C_e31ba0_5;
struct C_e31ba0_2;
struct C_e31ba0_3;
struct C_e31ba0_4;
struct C_e31ba0 {
    void f_e31ba0() noexcept;
    char _0[0x2a8];
    C_e31ba0_1* m2a8;
    char _2b0[0x38];
    C_e31ba0_3* m2e8;
    C_e31ba0_4* m2f0;
    char _2f8[0x20];
    unsigned char m318;
};
struct C_e31ba0_1 {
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
    void sub_0662870(void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e31ba0_5 {
};
struct C_e31ba0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31ba0_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e31ba0_3 {
    char _0[0x80];
    C_e31ba0_2* m80;
};
struct C_e31ba0_4 {
    void sub_067ef50() noexcept;
};
extern char data_1cc6e10;
void C_e31ba0::f_e31ba0() noexcept {
    void* x1_1;
    C_e31ba0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31ba0_1* x20_1 = m2a8;
    C_e31ba0_2* x21_1 = m2e8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    x20_1->sub_0662870(x1_1);
    m2e8 = nullptr;
    C_e31ba0_4* x0_3 = m2f0;
    m2f0 = nullptr;
    x0_3->sub_067ef50();
    m318 = 8;
}
}

namespace at_e31c70 {
struct C_e31c70;
struct C_e31c70_1;
struct C_e31c70_2;
struct C_e31c70_4;
struct C_e31c70_3;
struct C_e31c70 {
    void f_e31c70() noexcept;
    char _0[0x2a8];
    C_e31c70_1* m2a8;
    char _2b0[0x48];
    C_e31c70_2* m2f8;
    char _300[0x18];
    unsigned char m318;
};
struct C_e31c70_1 {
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
    char _44[0x3c];
    C_e31c70_3* m80;
};
struct C_e31c70_2 {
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
    void sub_0698cd0(void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e31c70_4 {
};
struct C_e31c70_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31c70_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_e31c70::f_e31c70() noexcept {
    void* x1_1;
    C_e31c70_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31c70_2* x0_2 = m2f8;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    C_e31c70_2* x20_3 = m2f8;
    C_e31c70_3* x21_1 = m2a8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    x20_3->sub_0698cd0(x1_1);
    m318 = 9;
}
}

namespace at_e31d60 {
struct C_e31d60;
struct C_e31d60_1;
struct C_e31d60_7;
struct C_e31d60_2;
struct C_e31d60_3;
struct C_e31d60_4;
struct C_e31d60_5;
struct C_e31d60_6;
struct C_e31d60 {
    void f_e31d60() noexcept;
    char _0[0x2a8];
    C_e31d60_1* m2a8;
    char _2b0[0x48];
    C_e31d60_4* m2f8;
    C_e31d60_5* m300;
    C_e31d60_6* m308;
    char _310[0x8];
    unsigned char m318;
};
struct C_e31d60_1 {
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
    void sub_06628b0(void*, void*) noexcept;
    char _8[0x38];
    unsigned m40;
};
struct C_e31d60_7 {
};
struct C_e31d60_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31d60_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e31d60_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_e31d60_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_e31d60_4 {
    char _0[0x80];
    C_e31d60_2* m80;
};
struct C_e31d60_5 {
    void sub_068ce00() noexcept;
};
struct C_e31d60_6 {
    char _0[0x80];
    C_e31d60_3* m80;
};
extern char data_1cc6e10;
void C_e31d60::f_e31d60() noexcept {
    void* x21_2;
    void* x2_1;
    C_e31d60_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e31d60_1* x20_1 = m2a8;
    C_e31d60_2* x21_1 = m2f8->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x21_2 = &x21_1->mb0;
    } else {
        x21_2 = &data_1cc6e10;
    }
    C_e31d60_3* x22_1 = m308->m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x2_1 = &x22_1->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    x20_1->sub_06628b0(x21_2, x2_1);
    m2f8 = nullptr;
    C_e31d60_5* x0_3 = m300;
    m300 = nullptr;
    x0_3->sub_068ce00();
    m318 = 10;
}
}

namespace at_e31e60 {
struct C_e31e60;
struct C_e31e60_1;
struct C_e31e60_2;
struct C_e31e60 {
    void f_e31e60() noexcept;
    char _0[0x2a8];
    void* m2a8;
    C_e31e60_1* m2b0;
    char _2b8[0x50];
    C_e31e60_2* m308;
    char _310[0x8];
    unsigned char m318;
};
struct C_e31e60_1 {
    void sub_0650360() noexcept;
};
struct C_e31e60_2 {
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
    void sub_067e910() noexcept;
    char _8[0x38];
    unsigned m40;
};
void C_e31e60::f_e31e60() noexcept {
    m2a8 = nullptr;
    C_e31e60_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_0650360();
    C_e31e60_2* x0_2 = m308;
    bool x8_1 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_1 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    m308->sub_067e910();
    m318 = 11;
}
}

namespace at_e326e0 {
struct C_e326e0 {
    void f_e326e0();
    char _0[0xbc];
    unsigned mbc;
    char _c0[0xc];
    unsigned char mcc;
    char _cd[0x1d9];
    unsigned char m2a6;
    unsigned char m2a7;
};
void C_e326e0::f_e326e0() {
    m2a6 = mbc;
    m2a7 = mcc + 1;
}
}

namespace at_e32ce0 {
struct C_e32ce0;
struct C_e32ce0_1;
struct C_e32ce0 {
    void sub_0e32d90();
    void sub_0e32df0();
    void sub_0e32e50();
    void sub_0fac040();
    void f_e32ce0();
    char _0[0xc4];
    unsigned char mc4;
    char _c5[0x18b];
    C_e32ce0_1* m250;
    char _258[0x4c];
    short m2a4;
    unsigned char m2a6;
    char _2a7[0x1];
    unsigned char m2a8;
};
struct C_e32ce0_1 {
    void sub_0022df0(void*);
};
void C_e32ce0::f_e32ce0() {
    unsigned x8_2;
    unsigned x8_4;
    if (m2a8 != 0) {
        x8_2 = (unsigned)m2a4;
        if ((int)x8_2 <= 0) {
            m250->sub_0022df0(nullptr);
            if (mc4 == 0) {
                sub_0fac040();
                return;
            }
            goto Le32d0c;
        } else {
            m2a4 = x8_2 - 1;
Le32d0c:;
            x8_4 = m2a6;
            if (x8_4 != 2) {
                if (x8_4 != 1) {
                    if (x8_4 == 0) {
                        sub_0e32d90();
                        return;
                    }
                    return;
                }
                sub_0e32df0();
                return;
            }
            sub_0e32e50();
            return;
        }
    }
    goto Le32d0c;
}
}

namespace at_e32d90 {
struct C_e32d90;
struct C_e32d90_1;
struct C_e32d90 {
    void sub_0e32eb0(unsigned);
    void f_e32d90();
    char _0[0x250];
    C_e32d90_1* m250;
    char _258[0x4f];
    unsigned char m2a7;
};
struct C_e32d90_1 {
    unsigned sub_0023660(unsigned long);
};
void C_e32d90::f_e32d90() {
    unsigned x1_2;
    unsigned long x20_1;
    if (m2a7 < 2) {
        goto Le32dd0;
    }
n1:;
    x20_1 = 1;
Le32db0:;
    if (m250->sub_0023660(x20_1) >> 0 & 1) {
        goto Le32de4;
    }
n2:;
    x20_1 = x20_1 + 1;
    if (x20_1 < (unsigned long)m2a7) {
        goto Le32db0;
    }
Le32dd0:;
    x1_2 = 1;
Le32dd4:;
    sub_0e32eb0(x1_2);
    return;
Le32de4:;
    x1_2 = 0;
    goto Le32dd4;
}
}

namespace at_e32df0 {
struct C_e32df0;
struct C_e32df0_1;
struct C_e32df0 {
    void sub_0e32eb0(unsigned);
    void f_e32df0();
    char _0[0x250];
    C_e32df0_1* m250;
    char _258[0x4f];
    unsigned char m2a7;
};
struct C_e32df0_1 {
    unsigned sub_0023490(unsigned long);
};
void C_e32df0::f_e32df0() {
    unsigned x1_2;
    unsigned long x20_1;
    if (m2a7 < 2) {
        goto Le32e30;
    }
n1:;
    x20_1 = 1;
Le32e10:;
    if (m250->sub_0023490(x20_1) >> 0 & 1) {
        goto Le32e44;
    }
n2:;
    x20_1 = x20_1 + 1;
    if (x20_1 < (unsigned long)m2a7) {
        goto Le32e10;
    }
Le32e30:;
    x1_2 = 0;
Le32e34:;
    sub_0e32eb0(x1_2);
    return;
Le32e44:;
    x1_2 = 1;
    goto Le32e34;
}
}

namespace at_e32eb0 {
struct C_e32eb0;
struct C_e32eb0_1;
struct C_e32eb0 {
    void f_e32eb0(unsigned p1);
    char _0[0xc4];
    unsigned char mc4;
    char _c5[0xf];
    unsigned md4;
    unsigned char md8;
    char _d9[0x177];
    C_e32eb0_1* m250;
    char _258[0x4c];
    unsigned short m2a4;
    char _2a6[0x2];
    unsigned char m2a8;
};
struct C_e32eb0_1 {
    void sub_0022fd0(void*);
    unsigned sub_0023490(void*);
};
void C_e32eb0::f_e32eb0(unsigned p1) {
    unsigned x8_5;
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        if (!(p1 >> 0 & 1)) {
            if (mc4 == 1) {
                m250->sub_0022fd0(nullptr);
            }
            m2a8 = 0;
        }
    } else {
        if (p1 >> 0 & 1 && m2a8 == 0) {
            m2a8 = 1;
            if (md8 == 3) {
                x8_5 = md4;
            } else {
                x8_5 = 0;
            }
            m2a4 = x8_5;
        }
    }
}
}

namespace at_e33810 {
struct C_e33810_0;
struct C_e33810_1;
struct C_e33810_2;
struct C_e33810_0 {
    void sub_0e33be0(void*, void*);
    char _0[0x8];
    C_e33810_2* m8;
};
struct C_e33810_1 {
    void* m0;
    unsigned long m8;
};
struct C_e33810_2 {
    void sub_0e33e20();
};
extern char data_16e5262;
void f_e33810(void* x0) {
    C_e33810_0 fr10;
    C_e33810_1 fr0;
    fr0.m0 = &data_16e5262;
    fr0.m8 = 3;
    fr10.sub_0e33be0(x0, &fr0);
    fr10.m8->sub_0e33e20();
}
}

namespace at_e34200 {
struct C_e34200;
struct C_e34200_1;
struct C_e34200_2;
struct C_e34200 {
    void sub_0943e90(void*, void*, void*);
    void f_e34200(void* x1);
    void* m0;
};
struct C_e34200_1 {
    void* m0;
    unsigned long m8;
};
struct C_e34200_2 {
    void* m0;
    void* m8;
};
extern char data_16cd33b;
extern char data_1c25740;
void C_e34200::f_e34200(void* x1) {
    C_e34200_1 fr10;
    C_e34200_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16cd33b;
    fr10.m8 = 21;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c25740;
}
}

namespace at_e36b90 {
struct C_e36b90;
struct C_e36b90_1;
struct C_e36b90 {
    void f_e36b90();
    char _0[0x3a0];
    float m3a0;
    unsigned short m3a4;
    unsigned short m3a6;
};
struct C_e36b90_1 {
    float m0;
};
extern C_e36b90_1 data_1cc6e7c;
void C_e36b90::f_e36b90() {
    float s0_3;
    unsigned x8_2 = (unsigned)(int)data_1cc6e7c.m0;
    m3a6 = x8_2;
    if (x8_2 != 0) {
        s0_3 = 1.0f / (float)(int)x8_2;
    } else {
        s0_3 = 0.0f;
    }
    m3a0 = s0_3;
    m3a4 = 0;
}
}

namespace at_e374f0 {
struct C_e374f0_3;
struct C_e374f0;
struct C_e374f0_1;
struct C_e374f0_2;
struct C_e374f0_3 {
};
struct C_e374f0 {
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
    void f_e374f0();
    char _8[0x1a8];
    C_e374f0_3 m1b0;
    char _1b1[0xf7];
    void* m2a8;
    Owner* m2b0;
};
struct C_e374f0_1 {
    void sub_0e24ae0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_e374f0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16cedd5;
void C_e374f0::f_e374f0() {
    C_e374f0_1 fr10;
    C_e374f0_2 fr0;
    fr0.m0 = &data_16cedd5;
    fr0.m8 = 17;
    fr10.sub_0e24ae0(this, &fr0, &m1b0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m2b0;
    m2a8 = x8_4;
    m2b0 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    put<21>(&fr10, this);
    Owner* x20_3 = fr10.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    v18();
}
}

namespace at_e37630 {
struct C_e37630 {
    void sub_0e37d70();
    void f_e37630();
    char _0[0xc4];
    unsigned mc4;
    unsigned char mc8;
};
void C_e37630::f_e37630() {
    if (mc8 != 3 || mc4 == 0) {
        return;
    }
    sub_0e37d70();
}
}

namespace at_e37bf0 {
struct C_e37bf0 {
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
    void sub_0e37d70();
    void f_e37bf0();
    char _8[0xbc];
    unsigned mc4;
    unsigned char mc8;
};
void C_e37bf0::f_e37bf0() {
    v32();
    if (mc8 != 3 || mc4 == 0) {
        sub_0e37d70();
        return;
    }
}
}

namespace at_e37c40 {
struct C_e37c40 {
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
    void sub_0e37c90();
    void f_e37c40();
    char _8[0xbc];
    unsigned mc4;
    unsigned char mc8;
};
void C_e37c40::f_e37c40() {
    v31();
    if (mc8 != 3 || mc4 == 0) {
        sub_0e37c90();
        return;
    }
}
}

namespace at_e380b0 {
struct C_e380b0;
struct C_e380b0_1;
struct C_e380b0_2;
struct C_e380b0_3;
struct C_e380b0_4;
struct C_e380b0 {
    C_e380b0_1 f_e380b0();
    char _0[0x8];
    C_e380b0_2* m8;
};
struct C_e380b0_1 {
    C_e380b0_1() {}
    C_e380b0_1(const C_e380b0_1&);
    void* m0;
};
struct C_e380b0_2 {
    void sub_0fac040();
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_e380b0_4* m2a8;
};
struct C_e380b0_3 {
    unsigned sub_10d5230(void*);
};
struct C_e380b0_4 {
    char _0[0x58];
    C_e380b0_3* m58;
};
extern char data_16dc7b9;
C_e380b0_1 C_e380b0::f_e380b0() {
    C_e380b0_1 result;
    C_e380b0_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        C_e380b0_3* x0_1 = x20_1->m2a8->m58;
        if (!x0_1 || !(x0_1->sub_10d5230(&data_16dc7b9) >> 0 & 1)) {
            x20_1->sub_0fac040();
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_e38470 {
struct C_e38470;
struct C_e38470_1;
struct C_e38470_2;
struct C_e38470 {
    void f_e38470() noexcept;
    char _0[0x58];
    C_e38470_1* m58;
    C_e38470_1* m60;
};
struct C_e38470_1 {
    C_e38470_2* m0;
    char _8[0x30];
};
struct C_e38470_2 {
    void sub_10d3c20(void*);
};
extern char data_16dc7b9;
void C_e38470::f_e38470() noexcept {
    C_e38470_1* x20_1 = m58;
    C_e38470_1* x21_1 = m60;
    while (x20_1 != x21_1) {
        x20_1->m0->sub_10d3c20(&data_16dc7b9);
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_e38ba0 {
struct C_e38ba0;
struct C_e38ba0_1;
struct C_e38ba0_2;
struct C_e38ba0_3;
struct C_e38ba0 {
    void f_e38ba0();
    char _0[0x58];
    C_e38ba0_1* m58;
    C_e38ba0_1* m60;
};
struct C_e38ba0_1 {
    C_e38ba0_2* m0;
    char _8[0x30];
};
struct C_e38ba0_2 {
    char _0[0x30];
    C_e38ba0_3* m30;
    void* m38;
};
struct C_e38ba0_3 {
    void sub_10d5990(void*, unsigned, void*);
};
void C_e38ba0::f_e38ba0() {
    C_e38ba0_1* x19_1 = m58;
    C_e38ba0_1* x20_1 = m60;
    if (x19_1 != x20_1) {
        do {
            C_e38ba0_2* x8_1 = x19_1->m0;
            x19_1 = x19_1 + 1;
            x8_1->m30->sub_10d5990(x8_1->m38, 1, nullptr);
        } while (x20_1 != x19_1);
    }
}
}

namespace at_e38be0 {
struct C_e38be0;
struct C_e38be0_1;
struct C_e38be0_2;
struct C_e38be0_3;
struct C_e38be0 {
    void f_e38be0();
    char _0[0x43];
    unsigned char m43;
    char _44[0x14];
    C_e38be0_1* m58;
    C_e38be0_1* m60;
};
struct C_e38be0_1 {
    C_e38be0_2* m0;
    char _8[0x30];
};
struct C_e38be0_2 {
    char _0[0x30];
    C_e38be0_3* m30;
    void* m38;
};
struct C_e38be0_3 {
    void sub_10d5990(void*, unsigned, void*);
};
void C_e38be0::f_e38be0() {
    if (!(m43 >> 6 & 1)) {
        C_e38be0_1* x19_1 = m58;
        C_e38be0_1* x20_1 = m60;
        if (x19_1 != x20_1) {
            do {
                C_e38be0_2* x8_2 = x19_1->m0;
                x19_1 = x19_1 + 1;
                x8_2->m30->sub_10d5990(x8_2->m38, 0, nullptr);
            } while (x20_1 != x19_1);
        }
    }
}
}

namespace at_e39880 {
struct C_e39880;
struct C_e39880_1;
struct C_e39880_2;
struct C_e39880_3;
struct C_e39880 {
    void sub_0e399a0(void*, unsigned);
    void f_e39880();
    char _0[0x58];
    unsigned long m58;
    unsigned long m60;
    char _68[0x8];
    void* m70;
};
struct C_e39880_1 {
    void* m0;
    unsigned long m8;
};
struct C_e39880_2 {
    void* m0;
    unsigned long m8;
};
struct C_e39880_3 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16bdb3f;
extern char data_16dc7a6;
extern char data_16dc7b9;
extern char data_16ea8b1;
void C_e39880::f_e39880() {
    unsigned long x8_8;
    C_e39880_1 fr10;
    C_e39880_2 fr0;
    unsigned long x8_1 = m58;
    if ((unsigned)(m60 - x8_1 >> 3) * 0xb6db6db7 != 0) {
        unsigned long x20_1 = 0;
        do {
            sub_0e399a0(&data_16bdb3f, (unsigned)x20_1);
            sub_0e399a0(&data_16ea8b1, (unsigned)x20_1);
            fr0.m0 = &data_16dc7a6;
            fr0.m8 = 8;
            if (m70) {
                unsigned long x8_6 = m58;
                if (((long)(m60 - x8_6) >> 3) * 0x6db6db6db6db6db7ul > x20_1 && (unsigned long)((char*)x8_6 + x20_1 * 56) != 0) {
                    C_e39880_3* x0_3 = *(C_e39880_3**)((char*)x8_6 + x20_1 * 56);
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    x0_3->sub_10d4ee0(&fr10, &fr0);
                }
            }
            x8_8 = m58;
            x20_1 = x20_1 + 1;
        } while (x20_1 < (unsigned long)((unsigned)(m60 - x8_8 >> 3) * 0xb6db6db7));
    }
}
}

namespace at_e3a890 {
struct C_e3a890;
struct C_e3a890_1;
struct C_e3a890_2;
struct C_e3a890_3;
struct C_e3a890_4;
struct C_e3a890_5;
struct C_e3a890_7;
struct C_e3a890_6;
struct C_e3a890 {
    void f_e3a890(C_e3a890_4* x1);
    C_e3a890_1* m0;
    Owner* m8;
    unsigned m10;
};
struct C_e3a890_1 {
    void sub_0e3a9a0(void*, void*, unsigned);
};
struct C_e3a890_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3a890_3 {
    void* m0;
    void* m8;
};
struct C_e3a890_4 {
    char _0[0x18];
    C_e3a890_5* m18;
};
struct C_e3a890_5 {
    char _0[0x8];
    C_e3a890_6* m8;
};
struct C_e3a890_7 {
};
struct C_e3a890_6 {
    char _0[0x2];
    C_e3a890_7 m2;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16bdb3f;
void C_e3a890::f_e3a890(C_e3a890_4* x1) {
    Owner* x0_1;
    Owner* x0_2;
    void* x0_3;
    C_e3a890_1* x22_1;
    C_e3a890_2 fr10;
    C_e3a890_3 fr0;
    if (x1 && x1->m18) {
        x0_1 = m8;
        if (x0_1) {
            x0_2 = x0_1->lock();
        } else {
            x0_2 = nullptr;
        }
        if (!x0_2) {
            x22_1 = nullptr;
        } else {
            x22_1 = m0;
        }
        if (x22_1) {
            fr10.m0 = &data_16bdb3f;
            fr10.m8 = 6;
            x0_3 = &x1->m18->m8->m2;
            fr0.m0 = x0_3;
            fr0.m8 = (void*)(__builtin_strlen((char*)x0_3));
            {
            auto c6_ = [&]() INLINE {
                x0_2->__release_shared();
            };
            Guard<decltype(c6_)> c6{c6_, true};
            x22_1->sub_0e3a9a0(&fr10, &fr0, m10);
            c6.on = false;
            }
        }
        if (x0_2) {
            x0_2->__release_shared();
        }
    }
}
}

namespace at_e3aa30 {
struct C_e3aa30 {
    void f_e3aa30();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c25fe8;
extern char data_1c26b68;
void C_e3aa30::f_e3aa30() {
    m0 = &data_1c25fe8;
    m20 = &data_1c26b68;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (x0_4) {
        x0_4->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e3aab0 {
struct C_e3aab0 {
    void f_e3aab0();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c25fe8;
extern char data_1c26b68;
void C_e3aab0::f_e3aab0() {
    m0 = &data_1c25fe8;
    m20 = &data_1c26b68;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (x0_4) {
        x0_4->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_e3ab30 {
struct C_e3ab30 {
    void f_e3ab30();
    char _0[0x20];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
extern char data_1c26b68;
void C_e3ab30::f_e3ab30() {
    m20 = &data_1c26b68;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_e3afa0 {
struct C_e3afa0_2;
struct C_e3afa0;
struct C_e3afa0_1;
struct C_e3afa0_2 {
    void sub_0e3afb0(void*);
};
struct C_e3afa0 {
    void f_e3afa0(void* x1, C_e3afa0_1* x2);
    char _0[0x8];
    C_e3afa0_2 m8;
};
struct C_e3afa0_1 {
    void* m0;
};
void C_e3afa0::f_e3afa0(void* x1, C_e3afa0_1* x2) {
    m8.sub_0e3afb0(x2->m0);
}
}

namespace at_e3afb0 {
struct C_e3afb0;
struct C_e3afb0_1;
struct C_e3afb0_2;
struct C_e3afb0_3;
struct C_e3afb0_4;
struct C_e3afb0 {
    void f_e3afb0(void* x1);
    C_e3afb0_1* m0;
    Owner* m8;
};
struct C_e3afb0_1 {
    char _0[0x58];
    C_e3afb0_4* m58;
    void* m60;
};
struct C_e3afb0_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3afb0_3 {
    void* m0;
    void* m8;
};
struct C_e3afb0_4 {
    void sub_0e3b0b0(void*, void*, void*);
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16ea8b1;
void C_e3afb0::f_e3afb0(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_e3afb0_1* x21_2;
    C_e3afb0_2 fr10;
    C_e3afb0_3 fr0;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
        if (x0_2) {
            if (x1) {
                x21_2 = m0;
                if (x21_2) {
                    fr10.m0 = &data_16ea8b1;
                    fr0.m0 = x1;
                    fr10.m8 = 5;
                    fr0.m8 = (void*)(__builtin_strlen((char*)x1));
                    {
                    auto c4_ = [&]() INLINE {
                        x0_2->__release_shared();
                    };
                    Guard<decltype(c4_)> c4{c4_, true};
                    x21_2->m58->sub_0e3b0b0(x21_2->m60, &fr10, &fr0);
                    c4.on = false;
                    }
                }
            }
            x0_2->__release_shared();
        }
    }
}
}

namespace at_e3b0b0 {
struct C_e3b0b0_0;
struct C_e3b0b0_1;
struct C_e3b0b0_2;
struct C_e3b0b0_3;
struct C_e3b0b0_4;
struct C_e3b0b0_5;
struct C_e3b0b0_6;
struct C_e3b0b0_7;
struct C_e3b0b0_8;
struct C_e3b0b0_0 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_1 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_2 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_3 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_4 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_5 {
    C_e3b0b0_6* m0;
    char _8[0x30];
};
struct C_e3b0b0_6 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3b0b0_7 {
    C_e3b0b0_0* m0;
    char _8[0x30];
    C_e3b0b0_1* m38;
    char _40[0x30];
    C_e3b0b0_2* m70;
    char _78[0x30];
    C_e3b0b0_3* ma8;
    char _b0[0x30];
    C_e3b0b0_4* me0;
    char _e8[0x30];
    C_e3b0b0_5 m118;
};
struct C_e3b0b0_8 {
    void* m0;
};
void f_e3b0b0(C_e3b0b0_7* x0, C_e3b0b0_5* x1, C_e3b0b0_8* x2, void* x3) {
    if ((unsigned long)x1 != (unsigned long)x0) {
        C_e3b0b0_0* x0_1 = x0->m0;
        void* x1_1 = x2->m0;
        x0_1->sub_10d3c20(x1_1);
        x0->m0->sub_10d4410(x2, x3);
        if ((void*)&x0->m38 != (void*)x1) {
            C_e3b0b0_1* x0_3 = x0->m38;
            void* x1_3 = x2->m0;
            x0_3->sub_10d3c20(x1_3);
            x0->m38->sub_10d4410(x2, x3);
            if ((void*)&x0->m70 != (void*)x1) {
                C_e3b0b0_2* x0_5 = x0->m70;
                void* x1_5 = x2->m0;
                x0_5->sub_10d3c20(x1_5);
                x0->m70->sub_10d4410(x2, x3);
                if ((void*)&x0->ma8 != (void*)x1) {
                    C_e3b0b0_3* x0_7 = x0->ma8;
                    void* x1_7 = x2->m0;
                    x0_7->sub_10d3c20(x1_7);
                    x0->ma8->sub_10d4410(x2, x3);
                    if ((void*)&x0->me0 != (void*)x1) {
                        C_e3b0b0_4* x0_9 = x0->me0;
                        void* x1_9 = x2->m0;
                        x0_9->sub_10d3c20(x1_9);
                        x0->me0->sub_10d4410(x2, x3);
                        C_e3b0b0_5* x22_2 = &x0->m118;
                        while (x1 != x22_2) {
                            C_e3b0b0_6* x0_11 = x22_2->m0;
                            void* x1_11 = x2->m0;
                            x0_11->sub_10d3c20(x1_11);
                            C_e3b0b0_6* x0_12 = x22_2->m0;
                            x22_2 = x22_2 + 1;
                            x0_12->sub_10d4410(x2, x3);
                        }
                    }
                }
            }
        }
    }
}
}

namespace at_e3b1e0 {
struct C_e3b1e0;
struct C_e3b1e0_1;
struct C_e3b1e0_2;
struct C_e3b1e0 {
    void f_e3b1e0(void* x1);
    char _0[0x58];
    C_e3b1e0_1* m58;
    C_e3b1e0_1* m60;
    char _68[0x8];
    void* m70;
};
struct C_e3b1e0_1 {
    C_e3b1e0_2* m0;
};
struct C_e3b1e0_2 {
    void sub_10d3850(void*, void*);
};
extern char data_16dc7b9;
LOCAL void C_e3b1e0::f_e3b1e0(void* x1) {
    if (m70) {
        auto v_3_ = m60;
        C_e3b1e0_1* x8_2 = m58;
        if (v_3_ != x8_2 && x8_2) {
            x8_2->m0->sub_10d3850(&data_16dc7b9, x1);
        }
    }
}
}

namespace at_e3b2b0 {
struct C_e3b2b0;
struct C_e3b2b0_1;
struct C_e3b2b0_2;
struct C_e3b2b0_3;
struct C_e3b2b0 {
    void sub_0e3b1e0(void*);
    void f_e3b2b0(void* x1);
    char _0[0x58];
    C_e3b2b0_2* m58;
    C_e3b2b0_2* m60;
    char _68[0x8];
    void* m70;
};
struct C_e3b2b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3b2b0_2 {
    C_e3b2b0_3* m0;
};
struct C_e3b2b0_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_e3b2b0::f_e3b2b0(void* x1) {
    C_e3b2b0_1 fr0;
    if (m70) {
        auto v_4_ = m60;
        C_e3b2b0_2* x8_2 = m58;
        if (v_4_ != x8_2 && x8_2) {
            C_e3b2b0_3* x0_1 = x8_2->m0;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
            auto v_11_ = m60;
            C_e3b2b0_2* x8_4 = m58;
            if (v_11_ != x8_4 && x8_4) {
                C_e3b2b0_3* x0_2 = x8_4->m0;
                fr0.m0 = &data_16dc7b9;
                fr0.m8 = 5;
                x0_2->sub_10d4410(&fr0, x1);
            }
        }
    }
    sub_0e3b1e0(x1);
}
}

namespace at_e3b350 {
struct C_e3b350;
struct C_e3b350_1;
struct C_e3b350_2;
struct C_e3b350_3;
struct C_e3b350_4;
struct C_e3b350 {
    void f_e3b350();
    char _0[0x58];
    C_e3b350_3* m58;
    C_e3b350_3* m60;
    char _68[0x8];
    void* m70;
};
struct C_e3b350_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3b350_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3b350_3 {
    C_e3b350_4* m0;
};
struct C_e3b350_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e87bb;
void C_e3b350::f_e3b350() {
    C_e3b350_1 fr10;
    C_e3b350_2 fr0;
    fr0.m0 = &data_16e87bb;
    fr0.m8 = 9;
    if (m70) {
        auto v_7_ = m60;
        C_e3b350_3* x8_5 = m58;
        if (v_7_ != x8_5 && x8_5) {
            C_e3b350_4* x0_1 = x8_5->m0;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            auto v_13_ = m60;
            C_e3b350_3* x8_7 = m58;
            if (v_13_ != x8_7 && x8_7) {
                C_e3b350_4* x0_2 = x8_7->m0;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_2->sub_10d4410(&fr10, &fr0);
            }
        }
    }
}
}

namespace at_e3b460 {
struct C_e3b460_0;
struct C_e3b460_1;
struct C_e3b460_2;
struct C_e3b460_0 {
    C_e3b460_1* m0;
    char _8[0x30];
};
struct C_e3b460_1 {
    char _0[0x30];
    C_e3b460_2* m30;
    void* m38;
};
struct C_e3b460_2 {
    void sub_10d5990(void*, unsigned, void*);
};
void f_e3b460(C_e3b460_0* x0, C_e3b460_0* x1) {
    if ((void*)x0 != (void*)x1) {
        C_e3b460_0* x20_1 = x0;
        do {
            C_e3b460_1* x8_1 = x20_1->m0;
            x20_1 = x20_1 + 1;
            x8_1->m30->sub_10d5990(x8_1->m38, 2, nullptr);
        } while ((void*)x1 != (void*)x20_1);
    }
}
}

namespace at_e3b4b0 {
struct C_e3b4b0_0;
struct C_e3b4b0_1;
struct C_e3b4b0_2;
struct C_e3b4b0_0 {
    C_e3b4b0_1* m0;
    char _8[0x30];
};
struct C_e3b4b0_1 {
    char _0[0x30];
    C_e3b4b0_2* m30;
    void* m38;
};
struct C_e3b4b0_2 {
    void sub_10d5990(void*, unsigned, void*);
};
void f_e3b4b0(C_e3b4b0_0* x0, C_e3b4b0_0* x1) {
    if ((void*)x0 != (void*)x1) {
        C_e3b4b0_0* x20_1 = x0;
        do {
            C_e3b4b0_1* x8_1 = x20_1->m0;
            x20_1 = x20_1 + 1;
            x8_1->m30->sub_10d5990(x8_1->m38, 3, nullptr);
        } while ((void*)x1 != (void*)x20_1);
    }
}
}

namespace at_e3bdf0 {
struct C_e3bdf0;
struct C_e3bdf0_1;
struct C_e3bdf0 {
    void f_e3bdf0() noexcept;
    char _0[0x58];
    C_e3bdf0_1* m58;
};
struct C_e3bdf0_1 {
    void sub_10d3c20(void*);
};
extern char data_16dc7b9;
void C_e3bdf0::f_e3bdf0() noexcept {
    C_e3bdf0_1* x0_1 = m58;
    if (x0_1) {
        x0_1->sub_10d3c20(&data_16dc7b9);
    }
}
}

namespace at_e3bf30 {
struct C_e3bf30;
struct C_e3bf30_1;
struct C_e3bf30_2;
struct C_e3bf30 {
    void f_e3bf30();
    char _0[0x58];
    C_e3bf30_1* m58;
};
struct C_e3bf30_1 {
    char _0[0x30];
    C_e3bf30_2* m30;
    void* m38;
};
struct C_e3bf30_2 {
    void sub_10d5990(void*, unsigned, void*);
};
void C_e3bf30::f_e3bf30() {
    C_e3bf30_1* x8_1 = m58;
    if (x8_1) {
        x8_1->m30->sub_10d5990(x8_1->m38, 1, nullptr);
        return;
    }
}
}

namespace at_e3bf50 {
struct C_e3bf50;
struct C_e3bf50_1;
struct C_e3bf50_2;
struct C_e3bf50 {
    void f_e3bf50();
    char _0[0x43];
    unsigned char m43;
    char _44[0x14];
    C_e3bf50_1* m58;
};
struct C_e3bf50_1 {
    char _0[0x30];
    C_e3bf50_2* m30;
    void* m38;
};
struct C_e3bf50_2 {
    void sub_10d5990(void*, unsigned, void*);
};
void C_e3bf50::f_e3bf50() {
    if (!(m43 >> 6 & 1)) {
        C_e3bf50_1* x8_2 = m58;
        if (x8_2) {
            x8_2->m30->sub_10d5990(x8_2->m38, 0, nullptr);
            return;
        }
        return;
    }
}
}

namespace at_e3d2d0 {
struct C_e3d2d0 {
    void f_e3d2d0();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c261a0;
extern char data_1c26a48;
void C_e3d2d0::f_e3d2d0() {
    m0 = &data_1c261a0;
    m20 = &data_1c26a48;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (x0_4) {
        x0_4->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e3d350 {
struct C_e3d350 {
    void f_e3d350();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c261a0;
extern char data_1c26a48;
void C_e3d350::f_e3d350() {
    m0 = &data_1c261a0;
    m20 = &data_1c26a48;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (x0_4) {
        x0_4->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_e3d3d0 {
struct C_e3d3d0 {
    void f_e3d3d0();
    char _0[0x20];
    void* m20;
    char _28[0x8];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
};
extern char data_1c26a48;
void C_e3d3d0::f_e3d3d0() {
    m20 = &data_1c26a48;
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_e3d450 {
struct C_e3d450;
struct C_e3d450_1;
struct C_e3d450_2;
struct C_e3d450_3;
struct C_e3d450 {
    void f_e3d450();
    char _0[0x58];
    C_e3d450_3* m58;
};
struct C_e3d450_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3d450_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3d450_3 {
    void sub_10d4ce0(void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16bdb3f;
extern char data_16dc7a6;
extern char data_16dc7b9;
extern char data_16ea8b1;
void C_e3d450::f_e3d450() {
    C_e3d450_1 fr10;
    C_e3d450_2 fr0;
    C_e3d450_3* x0_1 = m58;
    if (x0_1) {
        x0_1->sub_10d4ce0(&data_16bdb3f);
        C_e3d450_3* x0_2 = m58;
        if (x0_2) {
            x0_2->sub_10d4ce0(&data_16ea8b1);
            C_e3d450_3* x0_3 = m58;
            fr0.m0 = &data_16dc7a6;
            fr0.m8 = 8;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
            }
        } else {
            fr0.m0 = &data_16dc7a6;
            fr0.m8 = 8;
        }
    }
}
}

namespace at_e3d4f0 {
struct C_e3d4f0;
struct C_e3d4f0_1;
struct C_e3d4f0_2;
struct C_e3d4f0_3;
struct C_e3d4f0_4;
struct C_e3d4f0_5;
struct C_e3d4f0 {
    void f_e3d4f0(C_e3d4f0_5* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x40];
    void* m58;
    char _60[0x28];
    void* m88;
    Owner* m90;
    unsigned m98;
};
struct C_e3d4f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e3d4f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e3d4f0_3 {
    void sub_0658c90(void*);
    void sub_0e3c390(void*, void*);
    Owner* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_e3d4f0_1* m20;
    char _28[0x8];
};
struct C_e3d4f0_4 {
    Owner* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_e3d4f0_2* m20;
    char _28[0x8];
};
struct C_e3d4f0_5 {
    void* m0;
    Owner* m8;
};
extern char data_1c261d8;
void C_e3d4f0::f_e3d4f0(C_e3d4f0_5* x1) {
    C_e3d4f0_1* x0_3p;
    C_e3d4f0_2* x0_4p;
    Owner* x0_5;
    Owner* x20_1;
    Owner* x22_1;
    Owner* x8_12;
    void* x8_6;
    void* x9_8;
    C_e3d4f0_3 fr30;
    C_e3d4f0_4 fr0;
    if (!m58 || !x1->m0) {
        goto Le3d62c;
    }
n2:;
    fr30.sub_0e3c390(m8, m10);
    x22_1 = fr30.m0;
    x20_1 = fr30.m8;
    if (!x20_1) {
        goto Le3d68c;
    }
n3:;
    x20_1->__add_weak();
    x20_1->__release_shared();
    x8_6 = x1->m0;
    x20_1->__add_weak();
Le3d574:;
    fr0.m0 = (Owner*)(&data_1c261d8);
    fr0.m8 = x22_1;
    fr0.m10 = x20_1;
    fr0.m20 = (C_e3d4f0_2*)&fr0;
    fr30.m20 = (C_e3d4f0_1*)&fr30;
    fr30.m0 = (Owner*)(&data_1c261d8);
    fr30.m10 = x20_1;
    fr30.m8 = x22_1;
    if (!x20_1) {
        goto Le3d5b4;
    }
n5:;
    x20_1->__add_weak();
Le3d5b4:;
    fr30.sub_0658c90(((char*)x8_6 + 384));
    x0_3p = fr30.m20;
    if ((void*)&fr30 != (void*)x0_3p) {
        goto Le3d644;
    }
n6:;
    x0_3p->v4();
Le3d5d8:;
    x0_4p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_4p) {
        goto Le3d654;
    }
n7:;
    x0_4p->v4();
Le3d5f4:;
    m98 = 0;
    x9_8 = x1->m0;
    x8_12 = x1->m8;
    if (!x8_12) {
        goto Le3d614;
    }
n8:;
    x8_12->__add_weak();
Le3d614:;
    m88 = x9_8;
    x0_5 = m90;
    m90 = x8_12;
    if (x0_5) {
        goto Le3d664;
    }
n9:;
    if (!x20_1) {
        goto Le3d62c;
    }
Le3d624:;
    x20_1->__release_weak();
Le3d62c:;
    return;
Le3d644:;
    if (!x0_3p) {
        goto Le3d5d8;
    }
n11:;
    x0_3p->v5();
    goto Le3d5d8;
Le3d654:;
    if (!x0_4p) {
        goto Le3d5f4;
    }
n12:;
    x0_4p->v5();
    goto Le3d5f4;
Le3d664:;
    x0_5->__release_weak();
    if (x20_1) {
        goto Le3d624;
    }
    goto Le3d62c;
Le3d68c:;
    x8_6 = x1->m0;
    goto Le3d574;
}
}

namespace at_e3d7e0 {
struct C_e3d7e0;
struct C_e3d7e0_1;
struct C_e3d7e0_2;
struct C_e3d7e0_3;
struct C_e3d7e0_4;
struct C_e3d7e0_5;
struct C_e3d7e0_6;
struct C_e3d7e0_7;
struct C_e3d7e0_9;
struct C_e3d7e0_8;
struct C_e3d7e0 {
    void f_e3d7e0(C_e3d7e0_7* x1);
    char _0[0x8];
    C_e3d7e0_2* m8;
    Owner* m10;
};
struct C_e3d7e0_1 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3d7e0_2 {
    char _0[0x58];
    C_e3d7e0_1* m58;
};
struct C_e3d7e0_3 {
    char _0[0x18];
    C_e3d7e0_4* m18;
};
struct C_e3d7e0_4 {
    char _0[0x8];
    C_e3d7e0_8* m8;
};
struct C_e3d7e0_5 {
    void* m0;
    unsigned long m8;
};
struct C_e3d7e0_6 {
    void* m0;
    void* m8;
};
struct C_e3d7e0_7 {
    C_e3d7e0_3* m0;
};
struct C_e3d7e0_9 {
};
struct C_e3d7e0_8 {
    char _0[0x2];
    C_e3d7e0_9 m2;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16bdb3f;
void C_e3d7e0::f_e3d7e0(C_e3d7e0_7* x1) {
    Owner* x0_1;
    Owner* x0_2;
    void* x0_3;
    C_e3d7e0_1* x0_5;
    C_e3d7e0_2* x20_2;
    C_e3d7e0_3* x21_1;
    C_e3d7e0_4* x8_1;
    C_e3d7e0_5 fr10;
    C_e3d7e0_6 fr0;
    x0_1 = m10;
    if (x0_1) {
        x21_1 = x1->m0;
        x0_2 = x0_1->lock();
        if (x0_2) {
            if (x21_1) {
                x20_2 = m8;
                if (x20_2) {
                    x8_1 = x21_1->m18;
                    if (x8_1) {
                        fr10.m0 = &data_16bdb3f;
                        fr10.m8 = 6;
                        x0_3 = &x8_1->m8->m2;
                        fr0.m0 = x0_3;
                        fr0.m8 = (void*)(__builtin_strlen((char*)x0_3));
                        x0_5 = x20_2->m58;
                        if (x0_5) {
                            {
                            auto c4_ = [&]() INLINE {
                                x0_2->__release_shared();
                            };
                            Guard<decltype(c4_)> c4{c4_, true};
                            x0_5->sub_10d3c20(&data_16bdb3f);
                            x20_2->m58->sub_10d4410(&fr10, &fr0);
                            c4.on = false;
                            }
                        }
                    }
                }
            }
            x0_2->__release_shared();
        }
    }
}
}

namespace at_e3d900 {
struct C_e3d900;
struct C_e3d900_1;
struct C_e3d900_2;
struct C_e3d900_3;
struct C_e3d900_4;
struct C_e3d900_5;
struct C_e3d900 {
    void f_e3d900(C_e3d900_5* x1);
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x40];
    void* m58;
    char _60[0x28];
    void* m88;
    Owner* m90;
    unsigned m98;
};
struct C_e3d900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e3d900_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e3d900_3 {
    void sub_0658c90(void*);
    void sub_0e3c390(void*, void*);
    Owner* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_e3d900_1* m20;
    char _28[0x8];
};
struct C_e3d900_4 {
    Owner* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_e3d900_2* m20;
    char _28[0x8];
};
struct C_e3d900_5 {
    void* m0;
    Owner* m8;
};
extern char data_1c26220;
void C_e3d900::f_e3d900(C_e3d900_5* x1) {
    C_e3d900_1* x0_3p;
    C_e3d900_2* x0_4p;
    Owner* x0_5;
    Owner* x20_1;
    Owner* x22_1;
    Owner* x8_13;
    void* x8_6;
    void* x9_8;
    C_e3d900_3 fr30;
    C_e3d900_4 fr0;
    if (!m58 || !x1->m0) {
        goto Le3da40;
    }
n2:;
    fr30.sub_0e3c390(m8, m10);
    x22_1 = fr30.m0;
    x20_1 = fr30.m8;
    if (!x20_1) {
        goto Le3daa0;
    }
n3:;
    x20_1->__add_weak();
    x20_1->__release_shared();
    x8_6 = x1->m0;
    x20_1->__add_weak();
Le3d984:;
    fr0.m0 = (Owner*)(&data_1c26220);
    fr0.m8 = x22_1;
    fr0.m10 = x20_1;
    fr0.m20 = (C_e3d900_2*)&fr0;
    fr30.m20 = (C_e3d900_1*)&fr30;
    fr30.m0 = (Owner*)(&data_1c26220);
    fr30.m10 = x20_1;
    fr30.m8 = x22_1;
    if (!x20_1) {
        goto Le3d9c4;
    }
n5:;
    x20_1->__add_weak();
Le3d9c4:;
    fr30.sub_0658c90(((char*)x8_6 + 384));
    x0_3p = fr30.m20;
    if ((void*)&fr30 != (void*)x0_3p) {
        goto Le3da58;
    }
n6:;
    x0_3p->v4();
Le3d9e8:;
    x0_4p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_4p) {
        goto Le3da68;
    }
n7:;
    x0_4p->v4();
Le3da04:;
    m98 = 1;
    x9_8 = x1->m0;
    x8_13 = x1->m8;
    if (!x8_13) {
        goto Le3da28;
    }
n8:;
    x8_13->__add_weak();
Le3da28:;
    m88 = x9_8;
    x0_5 = m90;
    m90 = x8_13;
    if (x0_5) {
        goto Le3da78;
    }
n9:;
    if (!x20_1) {
        goto Le3da40;
    }
Le3da38:;
    x20_1->__release_weak();
Le3da40:;
    return;
Le3da58:;
    if (!x0_3p) {
        goto Le3d9e8;
    }
n11:;
    x0_3p->v5();
    goto Le3d9e8;
Le3da68:;
    if (!x0_4p) {
        goto Le3da04;
    }
n12:;
    x0_4p->v5();
    goto Le3da04;
Le3da78:;
    x0_5->__release_weak();
    if (x20_1) {
        goto Le3da38;
    }
    goto Le3da40;
Le3daa0:;
    x8_6 = x1->m0;
    goto Le3d984;
}
}

namespace at_e3dbf0 {
struct C_e3dbf0;
struct C_e3dbf0_1;
struct C_e3dbf0_2;
struct C_e3dbf0_3;
struct C_e3dbf0_4;
struct C_e3dbf0 {
    void f_e3dbf0(C_e3dbf0_3* x1, C_e3dbf0_4* x2);
    char _0[0x8];
    C_e3dbf0_2* m8;
    Owner* m10;
};
struct C_e3dbf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e3dbf0_2 {
    void sub_0e3dcc0(void*, unsigned);
};
struct C_e3dbf0_3 {
    void* m0;
};
struct C_e3dbf0_4 {
    unsigned m0;
};
void C_e3dbf0::f_e3dbf0(C_e3dbf0_3* x1, C_e3dbf0_4* x2) {
    Owner* x0_1;
    C_e3dbf0_1* x0_2;
    C_e3dbf0_2* x0_3;
    void* x20_1;
    unsigned x21_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m10;
    if (x0_1) {
        x20_1 = x1->m0;
        x21_1 = x2->m0;
        x0_2 = (C_e3dbf0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m8;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0e3dcc0(x20_1, x21_1);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_e3ddb0 {
struct C_e3ddb0;
struct C_e3ddb0_1;
struct C_e3ddb0_2;
struct C_e3ddb0_3;
struct C_e3ddb0 {
    void f_e3ddb0(C_e3ddb0_3* x1);
    char _0[0x58];
    void* m58;
    char _60[0x8];
    C_e3ddb0_1* m68;
};
struct C_e3ddb0_1 {
    char _0[0x20];
    void* m20;
    C_e3ddb0_2* m28;
};
struct C_e3ddb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e3ddb0_3 {
    void* m0;
    C_e3ddb0_2* m8;
};
void C_e3ddb0::f_e3ddb0(C_e3ddb0_3* x1) {
    if (m58) {
        C_e3ddb0_1* x8_2 = m68;
        void* x9_1 = x1->m0;
        C_e3ddb0_2* x19_1 = x1->m8;
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
            ((Owner*)x19_1)->__add_weak();
        }
        C_e3ddb0_2* x0_1 = x8_2->m28;
        x8_2->m20 = x9_1;
        x8_2->m28 = x19_1;
        if (x0_1) {
            ((Owner*)x0_1)->__release_weak();
        }
        if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        return;
    }
}
}

namespace at_e3e100 {
struct C_e3e100;
struct C_e3e100_1;
struct C_e3e100_2;
struct C_e3e100_3;
struct C_e3e100_4;
struct C_e3e100_5;
struct C_e3e100 {
    void f_e3e100(void* x1, C_e3e100_5* x2);
    char _0[0x8];
    C_e3e100_2* m8;
    Owner* m10;
};
struct C_e3e100_1 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
};
struct C_e3e100_2 {
    char _0[0x58];
    C_e3e100_1* m58;
};
struct C_e3e100_3 {
    void* m0;
    unsigned long m8;
};
struct C_e3e100_4 {
    void* m0;
    void* m8;
};
struct C_e3e100_5 {
    void* m0;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16ea8b1;
void C_e3e100::f_e3e100(void* x1, C_e3e100_5* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_e3e100_1* x0_5;
    void* x20_1;
    C_e3e100_2* x21_2;
    C_e3e100_3 fr10;
    C_e3e100_4 fr0;
    x0_1 = m10;
    if (x0_1) {
        x20_1 = x2->m0;
        x0_2 = x0_1->lock();
        if (x0_2) {
            if (x20_1) {
                x21_2 = m8;
                if (x21_2) {
                    fr10.m0 = &data_16ea8b1;
                    fr0.m0 = x20_1;
                    fr10.m8 = 5;
                    fr0.m8 = (void*)(__builtin_strlen((char*)x20_1));
                    x0_5 = x21_2->m58;
                    if (x0_5) {
                        {
                        auto c6_ = [&]() INLINE {
                            x0_2->__release_shared();
                        };
                        Guard<decltype(c6_)> c6{c6_, true};
                        x0_5->sub_10d3c20(&data_16ea8b1);
                        x21_2->m58->sub_10d4410(&fr10, &fr0);
                        c6.on = false;
                        }
                    }
                }
            }
            x0_2->__release_shared();
        }
    }
}
}

namespace at_e3e210 {
struct C_e3e210;
struct C_e3e210_1;
struct C_e3e210_2;
struct C_e3e210_3;
struct C_e3e210 {
    void f_e3e210();
    char _0[0x58];
    C_e3e210_3* m58;
};
struct C_e3e210_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e210_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e210_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e7036;
void C_e3e210::f_e3e210() {
    C_e3e210_1 fr10;
    C_e3e210_2 fr0;
    fr0.m0 = &data_16e7036;
    fr0.m8 = 7;
    C_e3e210_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e210_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e290 {
struct C_e3e290;
struct C_e3e290_1;
struct C_e3e290_2;
struct C_e3e290_3;
struct C_e3e290 {
    void f_e3e290();
    char _0[0x58];
    C_e3e290_3* m58;
};
struct C_e3e290_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e290_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e290_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e3743;
void C_e3e290::f_e3e290() {
    C_e3e290_1 fr10;
    C_e3e290_2 fr0;
    fr0.m0 = &data_16e3743;
    fr0.m8 = 7;
    C_e3e290_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e290_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e310 {
struct C_e3e310;
struct C_e3e310_1;
struct C_e3e310_2;
struct C_e3e310_3;
struct C_e3e310 {
    void f_e3e310();
    char _0[0x58];
    C_e3e310_3* m58;
};
struct C_e3e310_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e310_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e310_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16ea642;
void C_e3e310::f_e3e310() {
    C_e3e310_1 fr10;
    C_e3e310_2 fr0;
    fr0.m0 = &data_16ea642;
    fr0.m8 = 7;
    C_e3e310_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e310_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e390 {
struct C_e3e390;
struct C_e3e390_1;
struct C_e3e390_2;
struct C_e3e390_3;
struct C_e3e390 {
    void f_e3e390();
    char _0[0x58];
    C_e3e390_3* m58;
};
struct C_e3e390_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e390_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e390_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16bbd8e;
extern char data_16dc7b9;
void C_e3e390::f_e3e390() {
    C_e3e390_1 fr10;
    C_e3e390_2 fr0;
    fr0.m0 = &data_16bbd8e;
    fr0.m8 = 12;
    C_e3e390_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e390_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e410 {
struct C_e3e410;
struct C_e3e410_1;
struct C_e3e410_2;
struct C_e3e410_3;
struct C_e3e410 {
    void f_e3e410();
    char _0[0x58];
    C_e3e410_3* m58;
};
struct C_e3e410_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e410_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e410_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16daf74;
extern char data_16dc7b9;
void C_e3e410::f_e3e410() {
    C_e3e410_1 fr10;
    C_e3e410_2 fr0;
    fr0.m0 = &data_16daf74;
    fr0.m8 = 11;
    C_e3e410_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e410_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e490 {
struct C_e3e490;
struct C_e3e490_1;
struct C_e3e490_2;
struct C_e3e490 {
    void sub_0e3e390();
    void f_e3e490();
    char _0[0x58];
    C_e3e490_2* m58;
};
struct C_e3e490_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e490_2 {
    void sub_10d3850(void*, void*);
};
extern char data_16bbd8e;
extern char data_16dc7b9;
void C_e3e490::f_e3e490() {
    C_e3e490_1 fr0;
    sub_0e3e390();
    fr0.m0 = &data_16bbd8e;
    fr0.m8 = 12;
    C_e3e490_2* x0_1 = m58;
    if (x0_1) {
        x0_1->sub_10d3850(&data_16dc7b9, &fr0);
    }
}
}

namespace at_e3e4f0 {
struct C_e3e4f0;
struct C_e3e4f0_1;
struct C_e3e4f0_2;
struct C_e3e4f0 {
    void sub_0e3e410();
    void f_e3e4f0();
    char _0[0x58];
    C_e3e4f0_2* m58;
};
struct C_e3e4f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e4f0_2 {
    void sub_10d3850(void*, void*);
};
extern char data_16daf74;
extern char data_16dc7b9;
void C_e3e4f0::f_e3e4f0() {
    C_e3e4f0_1 fr0;
    sub_0e3e410();
    fr0.m0 = &data_16daf74;
    fr0.m8 = 11;
    C_e3e4f0_2* x0_1 = m58;
    if (x0_1) {
        x0_1->sub_10d3850(&data_16dc7b9, &fr0);
    }
}
}

namespace at_e3e550 {
struct C_e3e550;
struct C_e3e550_1;
struct C_e3e550_2;
struct C_e3e550_3;
struct C_e3e550 {
    void f_e3e550();
    char _0[0x58];
    C_e3e550_3* m58;
};
struct C_e3e550_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e550_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e550_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16de584;
void C_e3e550::f_e3e550() {
    C_e3e550_1 fr10;
    C_e3e550_2 fr0;
    fr0.m0 = &data_16de584;
    fr0.m8 = 9;
    C_e3e550_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e550_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e5d0 {
struct C_e3e5d0;
struct C_e3e5d0_1;
struct C_e3e5d0_2;
struct C_e3e5d0_3;
struct C_e3e5d0 {
    void f_e3e5d0();
    char _0[0x58];
    C_e3e5d0_3* m58;
};
struct C_e3e5d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e5d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e5d0_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7af;
extern char data_16dc7b9;
void C_e3e5d0::f_e3e5d0() {
    C_e3e5d0_1 fr10;
    C_e3e5d0_2 fr0;
    fr0.m0 = &data_16dc7af;
    fr0.m8 = 9;
    C_e3e5d0_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e5d0_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e650 {
struct C_e3e650_0;
struct C_e3e650_1;
struct C_e3e650_2;
struct C_e3e650_0 {
    void* m0;
    unsigned long m8;
};
struct C_e3e650_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e650_2 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e7036;
void f_e3e650(C_e3e650_2* x0) {
    C_e3e650_0 fr10;
    C_e3e650_1 fr0;
    fr0.m0 = &data_16e7036;
    fr0.m8 = 7;
    if (x0) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_e3e760 {
struct C_e3e760;
struct C_e3e760_1;
struct C_e3e760_2;
struct C_e3e760_3;
struct C_e3e760 {
    void f_e3e760();
    char _0[0x58];
    C_e3e760_3* m58;
};
struct C_e3e760_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e760_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e760_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d43c8;
extern char data_16dc7b9;
void C_e3e760::f_e3e760() {
    C_e3e760_1 fr10;
    C_e3e760_2 fr0;
    fr0.m0 = &data_16d43c8;
    fr0.m8 = 10;
    C_e3e760_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e760_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3e7e0 {
struct C_e3e7e0_0;
struct C_e3e7e0_1;
struct C_e3e7e0_2;
struct C_e3e7e0_0 {
    void* m0;
    unsigned long m8;
};
struct C_e3e7e0_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e7e0_2 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16d43c8;
extern char data_16dc7b9;
void f_e3e7e0(C_e3e7e0_2* x0) {
    C_e3e7e0_0 fr10;
    C_e3e7e0_1 fr0;
    fr0.m0 = &data_16d43c8;
    fr0.m8 = 10;
    if (x0) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_e3e830 {
struct C_e3e830;
struct C_e3e830_1;
struct C_e3e830_2;
struct C_e3e830_3;
struct C_e3e830 {
    void f_e3e830();
    char _0[0x58];
    C_e3e830_3* m58;
};
struct C_e3e830_1 {
    void* m0;
    unsigned long m8;
};
struct C_e3e830_2 {
    void* m0;
    unsigned long m8;
};
struct C_e3e830_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e87bb;
void C_e3e830::f_e3e830() {
    C_e3e830_1 fr10;
    C_e3e830_2 fr0;
    fr0.m0 = &data_16e87bb;
    fr0.m8 = 9;
    C_e3e830_3* x0_1 = m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_e3e830_3* x0_2 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_e3ea00 {
struct C_e3ea00;
struct C_e3ea00_1;
struct C_e3ea00_2;
struct C_e3ea00_3;
struct C_e3ea00 {
    void sub_0e24ae0(void*, void*, void*);
    float f_e3ea00(void* x1, void* x2, C_e3ea00_3* x3, void* x4, void* x5);
    C_e3ea00_1* m0;
    Owner* m8;
};
struct C_e3ea00_1 {
    void sub_0e3d4f0(void*);
    float sub_0e3de50(void*);
};
struct C_e3ea00_2 {
    void* m0;
    Owner* m8;
};
struct C_e3ea00_3 {
    void* m0;
    Owner* m8;
};
float C_e3ea00::f_e3ea00(void* x1, void* x2, C_e3ea00_3* x3, void* x4, void* x5) {
    float s0_1;
    C_e3ea00_1* x0_1;
    Owner* x20_2;
    void* x8_802;
    C_e3ea00_2 fr0;
    sub_0e24ae0(x1, x5, x2);
    x0_1 = m0;
    x8_802 = x3->m0;
    x20_2 = x3->m8;
    fr0.m0 = x8_802;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    {
    auto c01_ = [&]() INLINE {
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    {
    auto c10_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x0_1->sub_0e3d4f0(&fr0);
    c10.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    s0_1 = m0->sub_0e3de50(x4);
    c01.on = false;
    }
    return s0_1;
}
}

namespace at_e3ff10 {
void sub_0e40960();
void sub_0e40a00();
extern char data_1cc1b00;
extern char data_1cc1b10;
unsigned long f_e3ff10(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0e40960();
    if ((void*)x1 != (void*)&data_1cc1b00) {
        sub_0e40a00();
        x0_1 = (void*)x1 == (void*)&data_1cc1b10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

}
// family 0x0e30870 _ZN3per9at_e308708C_e308708f_e30870Ev
// family 0x0e30b10 _ZN3per9at_e30b108C_e30b108f_e30b10EPv
// family 0x0e30b50 _ZN3per9at_e30b508C_e30b508f_e30b50Ev
// family 0x0e30e20 _ZN3per9at_e30e208C_e30e208f_e30e20EPNS0_10C_e30e20_4E
// family 0x0e30e90 _ZN3per9at_e30e908C_e30e908f_e30e90EPv
// family 0x0e30f30 _ZN3per9at_e30f308C_e30f308f_e30f30EPNS0_10C_e30f30_2E
// family 0x0e31330 _ZN3per9at_e313308f_e31330EPNS0_10C_e31330_1E
// family 0x0e31390 _ZN3per9at_e313908f_e31390EPNS0_10C_e31390_0EPNS0_10C_e31390_1E
// family 0x0e31440 _ZN3per9at_e314408C_e314408f_e31440EPv
// family 0x0e31610 _ZN3per9at_e316108C_e316108f_e31610Ev
// family 0x0e316b0 _ZN3per9at_e316b08C_e316b08f_e316b0Ev
// family 0x0e317b0 _ZN3per9at_e317b08C_e317b08f_e317b0Ev
// family 0x0e31850 _ZN3per9at_e318508C_e318508f_e31850Ev
// family 0x0e31950 _ZN3per9at_e319508C_e319508f_e31950Ev
// family 0x0e319f0 _ZN3per9at_e319f08C_e319f08f_e319f0Ev
// family 0x0e31af0 _ZN3per9at_e31af08C_e31af08f_e31af0Ev
// family 0x0e31ba0 _ZN3per9at_e31ba08C_e31ba08f_e31ba0Ev
// family 0x0e31c70 _ZN3per9at_e31c708C_e31c708f_e31c70Ev
// family 0x0e31d60 _ZN3per9at_e31d608C_e31d608f_e31d60Ev
// family 0x0e31e60 _ZN3per9at_e31e608C_e31e608f_e31e60Ev
// family 0x0e326e0 _ZN3per9at_e326e08C_e326e08f_e326e0Ev
// family 0x0e32ce0 _ZN3per9at_e32ce08C_e32ce08f_e32ce0Ev
// family 0x0e32d90 _ZN3per9at_e32d908C_e32d908f_e32d90Ev
// family 0x0e32df0 _ZN3per9at_e32df08C_e32df08f_e32df0Ev
// family 0x0e32eb0 _ZN3per9at_e32eb08C_e32eb08f_e32eb0Ej
// family 0x0e33810 _ZN3per9at_e338108f_e33810EPv
// family 0x0e34200 _ZN3per9at_e342008C_e342008f_e34200EPv
// family 0x0e36b90 _ZN3per9at_e36b908C_e36b908f_e36b90Ev
// family 0x0e374f0 _ZN3per9at_e374f08C_e374f08f_e374f0Ev
// family 0x0e37630 _ZN3per9at_e376308C_e376308f_e37630Ev
// family 0x0e37bf0 _ZN3per9at_e37bf08C_e37bf08f_e37bf0Ev
// family 0x0e37c40 _ZN3per9at_e37c408C_e37c408f_e37c40Ev
// family 0x0e380b0 _ZN3per9at_e380b08C_e380b08f_e380b0Ev
// family 0x0e38470 _ZN3per9at_e384708C_e384708f_e38470Ev
// family 0x0e38ba0 _ZN3per9at_e38ba08C_e38ba08f_e38ba0Ev
// family 0x0e38be0 _ZN3per9at_e38be08C_e38be08f_e38be0Ev
// family 0x0e39880 _ZN3per9at_e398808C_e398808f_e39880Ev
// family 0x0e3a890 _ZN3per9at_e3a8908C_e3a8908f_e3a890EPNS0_10C_e3a890_4E
// family 0x0e3aa30 _ZN3per9at_e3aa308C_e3aa308f_e3aa30Ev
// family 0x0e3aab0 _ZN3per9at_e3aab08C_e3aab08f_e3aab0Ev
// family 0x0e3ab30 _ZN3per9at_e3ab308C_e3ab308f_e3ab30Ev
// family 0x0e3afa0 _ZN3per9at_e3afa08C_e3afa08f_e3afa0EPvPNS0_10C_e3afa0_1E
// family 0x0e3afb0 _ZN3per9at_e3afb08C_e3afb08f_e3afb0EPv
// family 0x0e3b0b0 _ZN3per9at_e3b0b08f_e3b0b0EPNS0_10C_e3b0b0_7EPNS0_10C_e3b0b0_5EPNS0_10C_e3b0b0_8EPv
// family 0x0e3b1e0 _ZN3per9at_e3b1e08C_e3b1e08f_e3b1e0EPv
// family 0x0e3b2b0 _ZN3per9at_e3b2b08C_e3b2b08f_e3b2b0EPv
// family 0x0e3b350 _ZN3per9at_e3b3508C_e3b3508f_e3b350Ev
// family 0x0e3b460 _ZN3per9at_e3b4608f_e3b460EPNS0_10C_e3b460_0ES2_
// family 0x0e3b4b0 _ZN3per9at_e3b4b08f_e3b4b0EPNS0_10C_e3b4b0_0ES2_
// family 0x0e3bdf0 _ZN3per9at_e3bdf08C_e3bdf08f_e3bdf0Ev
// family 0x0e3bf30 _ZN3per9at_e3bf308C_e3bf308f_e3bf30Ev
// family 0x0e3bf50 _ZN3per9at_e3bf508C_e3bf508f_e3bf50Ev
// family 0x0e3d2d0 _ZN3per9at_e3d2d08C_e3d2d08f_e3d2d0Ev
// family 0x0e3d350 _ZN3per9at_e3d3508C_e3d3508f_e3d350Ev
// family 0x0e3d3d0 _ZN3per9at_e3d3d08C_e3d3d08f_e3d3d0Ev
// family 0x0e3d450 _ZN3per9at_e3d4508C_e3d4508f_e3d450Ev
// family 0x0e3d4f0 _ZN3per9at_e3d4f08C_e3d4f08f_e3d4f0EPNS0_10C_e3d4f0_5E
// family 0x0e3d7e0 _ZN3per9at_e3d7e08C_e3d7e08f_e3d7e0EPNS0_10C_e3d7e0_7E
// family 0x0e3d900 _ZN3per9at_e3d9008C_e3d9008f_e3d900EPNS0_10C_e3d900_5E
// family 0x0e3dbf0 _ZN3per9at_e3dbf08C_e3dbf08f_e3dbf0EPNS0_10C_e3dbf0_3EPNS0_10C_e3dbf0_4E
// family 0x0e3ddb0 _ZN3per9at_e3ddb08C_e3ddb08f_e3ddb0EPNS0_10C_e3ddb0_3E
// family 0x0e3e100 _ZN3per9at_e3e1008C_e3e1008f_e3e100EPvPNS0_10C_e3e100_5E
// family 0x0e3e210 _ZN3per9at_e3e2108C_e3e2108f_e3e210Ev
// family 0x0e3e290 _ZN3per9at_e3e2908C_e3e2908f_e3e290Ev
// family 0x0e3e310 _ZN3per9at_e3e3108C_e3e3108f_e3e310Ev
// family 0x0e3e390 _ZN3per9at_e3e3908C_e3e3908f_e3e390Ev
// family 0x0e3e410 _ZN3per9at_e3e4108C_e3e4108f_e3e410Ev
// family 0x0e3e490 _ZN3per9at_e3e4908C_e3e4908f_e3e490Ev
// family 0x0e3e4f0 _ZN3per9at_e3e4f08C_e3e4f08f_e3e4f0Ev
// family 0x0e3e550 _ZN3per9at_e3e5508C_e3e5508f_e3e550Ev
// family 0x0e3e5d0 _ZN3per9at_e3e5d08C_e3e5d08f_e3e5d0Ev
// family 0x0e3e650 _ZN3per9at_e3e6508f_e3e650EPNS0_10C_e3e650_2E
// family 0x0e3e760 _ZN3per9at_e3e7608C_e3e7608f_e3e760Ev
// family 0x0e3e7e0 _ZN3per9at_e3e7e08f_e3e7e0EPNS0_10C_e3e7e0_2E
// family 0x0e3e830 _ZN3per9at_e3e8308C_e3e8308f_e3e830Ev
// family 0x0e3ea00 _ZN3per9at_e3ea008C_e3ea008f_e3ea00EPvS2_PNS0_10C_e3ea00_3ES2_S2_
// family 0x0e3ff10 _ZN3per9at_e3ff108f_e3ff10EPvS1_
