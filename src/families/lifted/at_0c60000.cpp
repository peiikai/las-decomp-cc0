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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_c60b30 {
struct C_c60b30;
struct C_c60b30_1;
struct C_c60b30 {
    void f_c60b30();
    C_c60b30_1* m0;
    void* m8;
};
struct C_c60b30_1 {
    char _0[0x4a0];
    unsigned char m4a0;
};
void C_c60b30::f_c60b30() {
    C_c60b30_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m0->m4a0 = 0;
    }
}
}

namespace at_c60ff0 {
struct C_c60ff0_5;
struct C_c60ff0;
struct C_c60ff0_1;
struct C_c60ff0_2;
struct C_c60ff0_3;
struct C_c60ff0_4;
struct C_c60ff0_5 {
};
struct C_c60ff0 {
    void f_c60ff0();
    char _0[0x80];
    C_c60ff0_4* m80;
    Owner* m88;
    char _90[0x1d0];
    C_c60ff0_5 m260;
    char _261[0x1e7];
    C_c60ff0_2* m448;
    char _450[0x8];
    C_c60ff0_3* m458;
    char _460[0x18];
    C_c60ff0_1* m478;
};
struct C_c60ff0_1 {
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
struct C_c60ff0_2 {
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
struct C_c60ff0_3 {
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
struct C_c60ff0_4 {
    void sub_0fb68e0(void*);
};
void C_c60ff0::f_c60ff0() {
    C_c60ff0_1* x0_1;
    C_c60ff0_2* x0_2;
    C_c60ff0_3* x0_3;
    C_c60ff0_4* x0_4;
    Owner* x20_3;
    C_c60ff0_4* x21_1;
    bool x8_1;
    bool x8_5;
    bool x8_9;
    x0_1 = m478;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m448;
    x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    x0_3 = m458;
    x8_9 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 & 0xfffffffe;
    if (x8_9 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
    x21_1 = m80;
    x20_3 = m88;
    if (x20_3) {
        x20_3->__add_shared();
        x20_3->__release_shared();
Lc610b8:;
        if (x21_1) {
Lc610bc:;
            x0_4 = m80;
            if (x0_4) {
                x0_4->sub_0fb68e0(&m260);
                return;
            }
            return;
        }
        return;
    }
    goto Lc610b8;
}
}

namespace at_c61200 {
struct C_c61200;
struct C_c61200_1;
struct C_c61200 {
    void f_c61200() noexcept;
    char _0[0x478];
    C_c61200_1* m478;
};
struct C_c61200_1 {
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
void C_c61200::f_c61200() noexcept {
    C_c61200_1* x0_1 = m478;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_c61310 {
struct C_c61310;
struct C_c61310_1;
struct C_c61310_2;
struct C_c61310 {
    void f_c61310();
    char _0[0x468];
    C_c61310_1* m468;
};
struct C_c61310_1 {
    char _0[0x60];
    C_c61310_2* m60;
    char _68[0x1e8];
    unsigned char m250;
};
struct C_c61310_2 {
    char _0[0x8];
    void* m8;
};
void C_c61310::f_c61310() {
    C_c61310_1* x8_1 = m468;
    C_c61310_2* x9_1 = x8_1->m60;
    if (x9_1 && (unsigned long)x9_1->m8 != 0xfffffffffffffffful) {
        x8_1->m250 = 1;
    }
}
}

namespace at_c61340 {
struct Own;
struct C_c61340_5;
struct C_c61340;
struct C_c61340_1;
struct C_c61340_2;
struct C_c61340_3;
struct C_c61340_4;
struct C_c61340_5 {
};
struct C_c61340 {
    void f_c61340();
    char _0[0x80];
    C_c61340_4* m80;
    Owner* m88;
    char _90[0x1d0];
    C_c61340_5 m260;
    char _261[0x1e7];
    C_c61340_2* m448;
    void* m450;
    C_c61340_3* m458;
    char _460[0x18];
    C_c61340_1* m478;
    char _480[0x8];
    unsigned char m488;
};
struct C_c61340_1 {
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
struct C_c61340_2 {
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
struct C_c61340_3 {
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
struct C_c61340_4 {
    void sub_0fb68e0(void*);
};
void C_c61340::f_c61340() {
    C_c61340_1* x0_1;
    C_c61340_2* x0_2;
    C_c61340_3* x0_3;
    C_c61340_4* x0_4;
    void* x20_1;
    Owner* x20_2;
    C_c61340_4* x21_3;
    bool x8_1;
    C_c61340_2* x8_3;
    bool x8_6;
    bool x8_8;
    x0_1 = m478;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x8_3 = m448;
    x20_1 = m450;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_3, (Owner*)x20_1))) {
        x0_2 = m448;
        x8_6 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x8_6 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
    }
    x0_3 = m458;
    x8_8 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 | 1;
    if (x8_8 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
    x21_3 = m80;
    x20_2 = m88;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__release_shared();
Lc61444:;
        if (x21_3) {
Lc61448:;
            x0_4 = m80;
            if (x0_4) {
                x0_4->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto Lc61444;
    }
    m488 = 127;
}
}

namespace at_c61d20 {
struct C_c61d20;
struct C_c61d20_1;
struct C_c61d20_2;
struct C_c61d20 {
    unsigned f_c61d20(C_c61d20_2* x1);
    C_c61d20_1* m0;
};
struct C_c61d20_1 {
    char _0[0x488];
    unsigned char m488;
    char _489[0x34];
    unsigned char m4bd;
};
struct C_c61d20_2 {
    void* m0;
    Owner* m8;
};
unsigned C_c61d20::f_c61d20(C_c61d20_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_c61d20_1* x8_1 = m0;
    bool x20_1 = x8_1->m4bd != 0 && x8_1->m488 != 127;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_c61e40 {
struct C_c61e40;
struct C_c61e40_1;
struct C_c61e40_4;
struct C_c61e40_2;
struct C_c61e40_3;
struct C_c61e40 {
    void f_c61e40(C_c61e40_3* x1);
    C_c61e40_2* m0;
};
struct C_c61e40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c61e40_4 {
    void sub_0c60be0(unsigned);
};
struct C_c61e40_2 {
    char _0[0x4b0];
    C_c61e40_4 m4b0;
    char _4b1[0xc];
    unsigned char m4bd;
};
struct C_c61e40_3 {
    void* m0;
    C_c61e40_1* m8;
};
void C_c61e40::f_c61e40(C_c61e40_3* x1) {
    C_c61e40_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_c61e40_2* x8_1 = m0;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    if (x8_1->m4bd == 2) {
        x8_1->m4b0.sub_0c60be0(1);
    }
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
        if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        return;
    }
}
}

namespace at_c620e0 {
struct C_c620e0_7;
struct C_c620e0;
struct C_c620e0_1;
struct C_c620e0_2;
struct C_c620e0_3;
struct C_c620e0_4;
struct C_c620e0_5;
struct C_c620e0_6;
struct C_c620e0_7 {
    void sub_0c60be0(unsigned);
};
struct C_c620e0 {
    void f_c620e0();
    char _0[0x4b0];
    C_c620e0_7 m4b0;
    char _4b1[0xc];
    unsigned char m4bd;
};
struct C_c620e0_1 {
    void sub_0ef1190();
};
struct C_c620e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c620e0_3 {
    void sub_0901050();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_c620e0_1* m18;
    C_c620e0_2* m20;
};
struct C_c620e0_4 {
    void sub_0ecc6e0();
};
struct C_c620e0_5 {
    unsigned char m0;
};
struct C_c620e0_6 {
    unsigned long m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1b5c568;
extern C_c620e0_4 data_1c971c0;
extern C_c620e0_5 data_1cab1d8;
extern __attribute__((aligned(8))) C_c620e0_6 data_1cb2db8;
void C_c620e0::f_c620e0() {
    C_c620e0_1* x0_3;
    unsigned long x0_6;
    C_c620e0_2* x19_1;
    C_c620e0_2* x19_2;
    unsigned long x19_3;
    C_c620e0_3 fr8;
    if ((m4bd | 2) != 2) {
        goto Lc62118;
    }
Lc62104:;
    return;
Lc62118:;
    m4b0.sub_0c60be0(2);
    if (data_1cb2db8.m0 == 0) {
        goto Lc621c4;
    }
Lc62130:;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n12;
    }
Lc62140:;
    fr8.sub_0901050();
    x0_3 = fr8.m18;
    x19_1 = fr8.m20;
    if (!x19_1) {
        goto Lc62164;
    }
n4:;
    ((Owner*)x19_1)->__add_shared();
Lc62164:;
    {
    auto c13_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
        C_c620e0_2* x20_2e = fr8.m20;
        fr8.m0 = &data_1b5c568;
        if (x20_2e) {
            ((Owner*)x20_2e)->__release_shared();
        }
        if (fr8.m10 == 0) {
            return;
        }
        fr8.m8->unlock();
    };
    Guard<decltype(c13_)> c13{c13_, true};
    x0_3->sub_0ef1190();
    c13.on = false;
    }
    if (x19_1) {
        goto Lc621f4;
    }
Lc62184:;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1b5c568;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lc62210;
    }
Lc621b0:;
    if (fr8.m10 == 0) {
        goto Lc62104;
    }
Lc621b8:;
    fr8.m8->unlock();
    goto Lc62104;
Lc621c4:;
    x0_6 = (unsigned long)::operator new(88);
    {
    auto c14_ = [&]() INLINE {
        ::operator delete((void*)x0_6);
    };
    Guard<decltype(c14_)> c14{c14_, true};
    sub_0901310((unsigned)x0_6);
    c14.on = false;
    }
    x19_3 = data_1cb2db8.m0;
    data_1cb2db8.m0 = x0_6;
    if (x19_3 == 0) {
        goto Lc62130;
    }
n10:;
    sub_0900a10(x19_3);
    ::operator delete((void*)x19_3);
    goto Lc62130;
Lc621f4:;
    ((Owner*)x19_1)->__release_shared();
    goto Lc62184;
Lc62210:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto Lc621b8;
    }
    goto Lc62104;
n12:;
    {
    auto c15_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c15_)> c15{c15_, true};
    data_1c971c0.sub_0ecc6e0();
    c15.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto Lc62140;
}
}

namespace at_c62350 {
struct C_c62350;
struct C_c62350_2;
struct C_c62350_1;
struct C_c62350 {
    void f_c62350();
    void* m0;
    C_c62350_1* m8;
};
struct C_c62350_2 {
    void sub_0c63860();
};
struct TC_c62350_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c62350_1 {
    void* m0;
    void* m8;
    void* m10;
    C_c62350_2 m18;
    char _19[0x7];
    void* m20;
    C_c62350_1* m28;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_operator_delete(void*) __asm__("operator delete");
C_c62350_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1c0db08;
void C_c62350::f_c62350() {
    C_c62350_1* x0_2;
    C_c62350_1* x0_4;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_c62350_1*)::operator new(152);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c0db08;
    cw.on = true;
    x0_2->m18.sub_0c63860();
    cw.on = false;
    x0_4 = x0_2->m28;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (!x0_4) {
        goto Lc623e0;
    }
n1:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Lc62418;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Lc62404;
Lc623e0:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Lc62404:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lc6242c;
    }
Lc62418:;
    return;
Lc6242c:;
    ((TC_c62350_1*)x0_2)->v2();
    ((Owner*)x0_2)->__release_weak();
}
}

namespace at_c62d50 {
struct C_c62d50;
struct C_c62d50_1;
struct C_c62d50_2;
struct C_c62d50_3;
struct C_c62d50_5;
struct C_c62d50_4;
struct C_c62d50 {
    void f_c62d50(C_c62d50_4* x1);
    char _0[0x20];
    C_c62d50_1* m20;
};
struct C_c62d50_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    Owner* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    char _68[0x40];
    unsigned long ma8;
};
struct C_c62d50_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_c62d50_3 {
    void* m0;
};
struct C_c62d50_5 {
};
struct C_c62d50_4 {
    void* m0;
    void* m8;
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    C_c62d50_5 m60;
    char _61[0x3f];
    unsigned long ma0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_c62d50_3* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1c0dac0;
void C_c62d50::f_c62d50(C_c62d50_4* x1) {
    C_c62d50_1* x0_2;
    C_c62d50_2* x0_4;
    C_c62d50_3* x0_6;
    unsigned long x2_1;
    Owner* x8_11;
    Owner* x8_6;
    m20 = nullptr;
    x0_2 = (C_c62d50_1*)::operator new(176);
    [&]() INLINE noexcept {
    x0_2->m0 = &data_1c0dac0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x8_6 = x1->m18;
    x0_2->m20 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    x8_11 = x1->m38;
    x0_2->m40 = x8_11;
    if (x8_11) {
        x8_11->__add_shared();
    }
    x0_2->m48 = x1->m40;
    x0_2->m50 = x1->m48;
    x1->m40 = nullptr;
    x1->m48 = nullptr;
    x0_2->m58 = x1->m50;
    x0_2->m60 = x1->m58;
    x1->m50 = nullptr;
    x1->m58 = nullptr;
    x0_4 = &(*(C_c62d50_2*)((char*)x0_2 + 104));
    x0_4->m0 = nullptr;
    x0_4->m8 = nullptr;
    x0_4->m40 = nullptr;
    x0_4->m18 = nullptr;
    x0_4->m30 = nullptr;
    x0_4->m28 = nullptr;
    x0_4->m20 = nullptr;
    x0_4->m38 = nullptr;
    x0_4->m10 = nullptr;
    x2_1 = x1->ma0;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_6);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 64) {
        x0_6 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16e564e);
        cw.on = false;
        x0_6->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_6, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0_2->ma8 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_4, &x1->m60, x2_1);
        x0_4 = (C_c62d50_2*)((unsigned long)((char*)x0_2 + x0_2->ma8) + 104);
    }
    *(unsigned char*)x0_4 = 0;
    m20 = x0_2;
    }();
}
}

namespace at_c62ed0 {
struct C_c62ed0_1;
struct C_c62ed0;
struct C_c62ed0_1 {
    void sub_0c636f0();
};
struct C_c62ed0 {
    void f_c62ed0();
    void* m0;
    C_c62ed0_1 m8;
};
extern char data_1c0dac0;
void C_c62ed0::f_c62ed0() {
    m0 = &data_1c0dac0;
    m8.sub_0c636f0();
}
}

namespace at_c630c0 {
struct C_c630c0_4;
struct C_c630c0;
struct C_c630c0_1;
struct C_c630c0_2;
struct C_c630c0_3;
struct C_c630c0_4 {
};
struct C_c630c0 {
    void f_c630c0(C_c630c0_3* x1) noexcept;
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    C_c630c0_4 m68;
    char _69[0x3f];
    unsigned long ma8;
};
struct C_c630c0_1 {
    void* m0;
};
struct C_c630c0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_c630c0_3 {
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    Owner* m40;
    void* m48;
    Owner* m50;
    void* m58;
    Owner* m60;
    char _68[0x40];
    unsigned long ma8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_c630c0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1c0dac0;
void C_c630c0::f_c630c0(C_c630c0_3* x1) noexcept {
    C_c630c0_1* x0_3;
    unsigned long x2_1;
    Owner* x8_12;
    Owner* x8_15;
    Owner* x8_17;
    C_c630c0_2* x8_20;
    Owner* x8_4;
    Owner* x8_7;
    x1->m0 = &data_1c0dac0;
    x1->m8 = m8;
    x8_4 = m10;
    x1->m10 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m18 = m18;
    x8_7 = m20;
    x1->m20 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    x1->m28 = m28;
    x1->m30 = m30;
    x1->m38 = m38;
    x8_12 = m40;
    x1->m40 = x8_12;
    if (x8_12) {
        x8_12->__add_shared();
    }
    x1->m48 = m48;
    x8_15 = m50;
    x1->m50 = x8_15;
    if (x8_15) {
        x8_15->__add_shared();
    }
    x1->m58 = m58;
    x8_17 = m60;
    x1->m60 = x8_17;
    if (x8_17) {
        x8_17->__add_shared();
    }
    x8_20 = &(*(C_c630c0_2*)((char*)x1 + 104));
    x8_20->m0 = nullptr;
    x8_20->m8 = nullptr;
    x8_20->m40 = nullptr;
    x8_20->m18 = nullptr;
    x8_20->m30 = nullptr;
    x8_20->m28 = nullptr;
    x8_20->m20 = nullptr;
    x8_20->m38 = nullptr;
    x8_20->m10 = nullptr;
    x2_1 = ma8;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e564e);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_3, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x1->ma8 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x8_20, &m68, x2_1);
        x8_20 = (C_c630c0_2*)((unsigned long)((char*)x1 + x1->ma8) + 104);
    }
    *(unsigned char*)x8_20 = 0;
}
}

namespace at_c63860 {
struct C_c63860_2;
struct C_c63860;
struct C_c63860_1;
struct C_c63860_2 {
};
struct C_c63860 {
    void f_c63860();
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    C_c63860_1* m48;
    void* m50;
    unsigned long m58;
    C_c63860_2 m60;
};
struct C_c63860_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c0db60;
void C_c63860::f_c63860() {
    m8 = nullptr;
    m10 = nullptr;
    m20 = nullptr;
    m0 = &data_1c0db60;
    m18 = nullptr;
    m28 = &data_1b59608;
    m30 = &data_1b59698;
    m38 = &m28;
    m48 = nullptr;
    m50 = nullptr;
    m40 = &m48;
    m58 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m48->sub_00b0b60();
        m28 = &data_1b59650;
        m30 = &data_1b59698;
        m38 = nullptr;
        Owner* x21_3e = m20;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
        Owner* x0_6e = m10;
        if (x0_6e) {
            x0_6e->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m60);
    cw.on = false;
    m28 = &data_1b596b0;
}
}

namespace at_c639f0 {
struct C_c639f0;
struct C_c639f0_1;
struct C_c639f0 {
    void f_c639f0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_c639f0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_c639f0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c0db60;
void C_c639f0::f_c639f0() {
    m0 = &data_1c0db60;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_c63bb0 {
struct C_c63bb0_3;
struct C_c63bb0;
struct C_c63bb0_1;
struct C_c63bb0_2;
struct C_c63bb0_3 {
};
struct C_c63bb0 {
    void f_c63bb0(C_c63bb0_2* x1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_c63bb0_1* m28;
    void* m30;
    unsigned long m38;
    C_c63bb0_3 m40;
    char _41[0x1f];
    void* m60;
    Owner* m68;
};
struct C_c63bb0_1 {
    void sub_00b0b60() noexcept;
};
struct C_c63bb0_2 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c0dbd0;
void C_c63bb0::f_c63bb0(C_c63bb0_2* x1) {
    Owner* x8_9;
    m0 = &data_1c0dbd0;
    m10 = &data_1b59698;
    m8 = &data_1b59608;
    m18 = &m8;
    m28 = nullptr;
    m20 = &m28;
    m30 = nullptr;
    m38 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m28->sub_00b0b60();
        m8 = &data_1b59650;
        m10 = &data_1b59698;
        m18 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m40);
    cw.on = false;
    m8 = &data_1b596b0;
    m60 = x1->m0;
    x8_9 = x1->m8;
    m68 = x8_9;
    if (x8_9) {
        x8_9->__add_shared();
    }
}
}

namespace at_c63c80 {
struct C_c63c80;
struct C_c63c80_1;
struct C_c63c80 {
    void f_c63c80();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_c63c80_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
};
struct C_c63c80_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c0dbd0;
void C_c63c80::f_c63c80() {
    Owner* x20_1 = m68;
    m0 = &data_1c0dbd0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_c65730 {
struct C_c65730;
struct C_c65730_6;
struct C_c65730_1;
struct C_c65730_2;
struct C_c65730_3;
struct C_c65730_4;
struct C_c65730_5;
struct C_c65730_7;
struct C_c65730 {
    void f_c65730();
    char _0[0x80];
    C_c65730_1* m80;
};
struct C_c65730_6 {
};
struct C_c65730_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_c65730_6 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_c65730_2 {
    void sub_08e9ce0(void*, unsigned);
};
struct C_c65730_3 {
    char _0[0x208];
    C_c65730_7* m208;
};
struct C_c65730_4 {
    void sub_001b730(void*);
    C_c65730_3* m0;
    Owner* m8;
};
struct C_c65730_5 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_c65730_7 {
    char _0[0x228];
    C_c65730_2* m228;
};
void sub_0007370();
void sub_001bcf0();
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_c65730::f_c65730() {
    C_c65730_1* x19_2;
    Owner* x19_3;
    void* x1_2;
    C_c65730_2* x20_2;
    C_c65730_3* x8_2;
    C_c65730_4 fr0;
    fr0.sub_001b730(((C_c65730_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr0.m0;
    if (x8_2) {
        x20_2 = x8_2->m208->m228;
        if (x20_2) {
            x19_2 = m80;
            if (x19_2) {
                if (x19_2->me0 != 0) {
                    [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
                }
                x1_2 = &x19_2->mb0;
            } else {
                x1_2 = &data_1cc6e10;
            }
            {
            auto c11_ = [&]() INLINE {
                Owner* x20_3e = fr0.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c11_)> c11{c11_, true};
            x20_2->sub_08e9ce0(x1_2, 2);
            c11.on = false;
            }
        }
    }
    x19_3 = fr0.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_c658b0 {
struct C_c658b0;
struct C_c658b0_1;
struct C_c658b0_2;
struct C_c658b0 {
    void sub_001de40();
    void f_c658b0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    unsigned m2b8;
};
struct C_c658b0_1 {
    unsigned m0;
};
struct C_c658b0_2 {
    unsigned m0;
};
extern C_c658b0_1 data_1cb9960;
extern C_c658b0_2 data_1cb9964;
void C_c658b0::f_c658b0() {
    if ((int)m2b8 >= 1) {
        unsigned t2 = data_1cb9960.m0;
        data_1cb9960.m0 = t2 - 1;
        if ((int)t2 <= 1) {
            data_1cb9960.m0 = 0;
            data_1cb9964.m0 = 0;
        }
    }
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c68720 {
struct C_c68720_0;
struct C_c68720_1;
struct C_c68720_2;
struct C_c68720_3;
struct C_c68720_0 {
    unsigned char m0;
};
struct C_c68720_1 {
    unsigned char m0;
};
struct C_c68720_2 {
    unsigned char m0;
};
struct C_c68720_3 {
    C_c68720_2* m0;
    void* m8;
};
void sub_0c687c0(unsigned);
void sub_0c68830(unsigned);
extern C_c68720_0 data_16b87a2;
extern char data_16b87b1;
extern C_c68720_1 data_16e6f34;
extern char data_16e6f48;
unsigned f_c68720(unsigned long x0, C_c68720_3* x1) {
    C_c68720_0* x10_4;
    unsigned x11_1;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x13_1;
    void* x8_1;
    C_c68720_1* x8_3;
    unsigned x8_4;
    C_c68720_2* x9_1;
    x9_1 = x1->m0;
    if (!x9_1) {
        goto Lc68764;
    }
n1:;
    x8_1 = x1->m8;
    if ((unsigned long)x8_1 != 20) {
        goto Lc68780;
    }
n2:;
    x8_3 = &data_16e6f34;
Lc6874c:;
    if (x8_3 >= (__typeof__(x8_3))&data_16e6f48) {
        goto Lc6876c;
    }
n3:;
    x11_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x12_1 = x8_3->m0;
    x8_3 = x8_3 + 1;
    if (x11_1 == x12_1) {
        goto Lc6874c;
    }
Lc68764:;
    x8_4 = 0;
    goto Lc68774;
Lc6876c:;
    sub_0c687c0((unsigned)x0);
Lc68770:;
    x8_4 = 1;
Lc68774:;
    return x8_4;
Lc68780:;
    if ((unsigned long)x8_1 != 15) {
        goto Lc68764;
    }
n5:;
    x10_4 = &data_16b87a2;
Lc68798:;
    if (x10_4 >= (__typeof__(x10_4))&data_16b87b1) {
        goto Lc687b8;
    }
n6:;
    x12_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x8_4 = 0;
    x13_1 = x10_4->m0;
    x10_4 = x10_4 + 1;
    if (x12_2 == x13_1) {
        goto Lc68798;
    }
    goto Lc68774;
Lc687b8:;
    sub_0c68830((unsigned)x0);
    goto Lc68770;
}
}

namespace at_c68920 {
struct C_c68920_0;
struct C_c68920_1;
struct C_c68920_0 {
    char _0[0x118];
    unsigned char m118;
    unsigned char m119;
    unsigned char m11a;
    unsigned char m11b;
    unsigned char m11c;
    char _11d[0x1];
    unsigned char m11e;
    unsigned char m11f;
};
struct C_c68920_1 {
    C_c68920_0* m0;
};
extern __attribute__((aligned(8))) C_c68920_1 data_1cc1368;
unsigned f_c68920() {
    C_c68920_0* x8_2 = data_1cc1368.m0;
    { unsigned char* p = &x8_2->m118; unsigned s = 0; for (int i = 0; i < 5; i++) s += p[i]; s += x8_2->m11e; return (unsigned long)(s != -x8_2->m11f); }
}
}

namespace at_c689e0 {
struct C_c689e0_0;
struct C_c689e0_1;
struct C_c689e0_0 {
    C_c689e0_1* m0;
};
struct C_c689e0_1 {
    char _0[0xf0];
    void* mf0;
};
extern C_c689e0_0 data_1cc1368;
unsigned long f_c689e0() {
    return (unsigned long)(data_1cc1368.m0->mf0 != nullptr);
}
}

namespace at_c68a80 {
struct C_c68a80;
struct C_c68a80_1;
struct C_c68a80_2;
struct C_c68a80_3;
struct C_c68a80_4;
struct C_c68a80_5;
struct C_c68a80_6;
struct C_c68a80 {
    unsigned f_c68a80(C_c68a80_5* x1, C_c68a80_6* x2);
    void* m0;
};
struct C_c68a80_1 {
    unsigned char m0;
};
struct C_c68a80_2 {
    unsigned char m0;
};
struct C_c68a80_3 {
    unsigned char m0;
};
struct C_c68a80_4 {
    void* m0;
};
struct C_c68a80_5 {
    void sub_0c68b50(void*);
    void sub_0c68bd0(void*);
};
struct C_c68a80_6 {
    C_c68a80_3* m0;
    void* m8;
};
extern C_c68a80_1 data_16cb8be;
extern char data_16cb8ce;
extern C_c68a80_2 data_16d27aa;
extern char data_16d27b8;
unsigned C_c68a80::f_c68a80(C_c68a80_5* x1, C_c68a80_6* x2) {
    unsigned x0_2;
    void* x10_1;
    void* x11_1;
    C_c68a80_1* x11_3;
    C_c68a80_2* x11_5;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    C_c68a80_3* x9_1;
    C_c68a80_4 fr8;
    x9_1 = x2->m0;
    if (!x9_1) {
        goto Lc68ad0;
    }
n1:;
    x11_1 = x2->m8;
    x10_1 = m0;
    if ((unsigned long)x11_1 != 16) {
        goto Lc68af8;
    }
n2:;
    x11_3 = &data_16cb8be;
Lc68ab8:;
    if (x11_3 >= (__typeof__(x11_3))&data_16cb8ce) {
        goto Lc68ad8;
    }
n3:;
    x13_1 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x14_1 = x11_3->m0;
    x11_3 = x11_3 + 1;
    if (x13_1 == x14_1) {
        goto Lc68ab8;
    }
Lc68ad0:;
    x0_2 = 0;
    goto Lc68aec;
Lc68ad8:;
    fr8.m0 = x10_1;
    x1->sub_0c68b50(&fr8);
Lc68ae8:;
    x0_2 = 1;
Lc68aec:;
    return x0_2;
Lc68af8:;
    if ((unsigned long)x11_1 != 14) {
        goto Lc68ad0;
    }
n5:;
    x11_5 = &data_16d27aa;
Lc68b10:;
    if (x11_5 >= (__typeof__(x11_5))&data_16d27b8) {
        goto Lc68b30;
    }
n6:;
    x13_2 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x0_2 = 0;
    x14_2 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_2) {
        goto Lc68b10;
    }
    goto Lc68aec;
Lc68b30:;
    fr8.m0 = x10_1;
    x1->sub_0c68bd0(&fr8);
    goto Lc68ae8;
}
}

namespace at_c6e0a0 {
struct C_c6e0a0;
struct C_c6e0a0_1;
struct C_c6e0a0_2;
struct C_c6e0a0 {
    void sub_0943e90(void*, void*, void*);
    void f_c6e0a0(void* x1);
    void* m0;
    char _8[0x2d8];
    unsigned m2e0;
};
struct C_c6e0a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c6e0a0_2 {
    void* m0;
    void* m8;
};
extern char data_16bf6bb;
extern char data_1c0e820;
void C_c6e0a0::f_c6e0a0(void* x1) {
    C_c6e0a0_1 fr10;
    C_c6e0a0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16bf6bb;
    fr10.m8 = 18;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0e820;
    m2e0 = 0;
}
}

namespace at_c6f1f0 {
struct C_c6f1f0_0;
struct C_c6f1f0_1;
struct C_c6f1f0_2;
struct C_c6f1f0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_c6f1f0_1* m20;
    char _28[0x8];
};
struct C_c6f1f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_c6f1f0_2 {
    void* m0;
    void* m8;
};
extern char data_1c0ec50;
void* f_c6f1f0(void* x0, C_c6f1f0_2* x1) {
    C_c6f1f0_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c0ec50;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_c6f1f0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_c6f1f0_1* x0_2p = fr0.m20;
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

namespace at_c6f4b0 {
struct C_c6f4b0;
struct C_c6f4b0_1;
struct C_c6f4b0 {
    unsigned long f_c6f4b0();
    char _0[0x8];
    C_c6f4b0_1* m8;
};
struct C_c6f4b0_1 {
    char _0[0x2e0];
    unsigned m2e0;
};
unsigned long C_c6f4b0::f_c6f4b0() {
    return (unsigned long)(m8->m2e0 != 0);
}
}

namespace at_c6fc00 {
struct C_c6fc00;
struct C_c6fc00_1;
struct C_c6fc00_2;
struct C_c6fc00_3;
struct C_c6fc00_4;
struct C_c6fc00_5;
struct C_c6fc00_6;
struct C_c6fc00 {
    void f_c6fc00(C_c6fc00_6* x1);
    void* m0;
};
struct C_c6fc00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c6fc00_2 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_c6fc00_3 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_c6fc00_4 {
    void sub_0c6fd40(void*);
    void* m0;
    C_c6fc00_1* m8;
};
struct C_c6fc00_5 {
    char _0[0x8];
    Owner* m8;
};
struct C_c6fc00_6 {
    void* m0;
};
unsigned sub_0c6fea0(unsigned);
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_placedv_35(void*, void*, void*, unsigned) __asm__("placedv:35");
extern char data_16c8283;
extern char data_16cb8fe;
void C_c6fc00::f_c6fc00(C_c6fc00_6* x1) {
    unsigned x0_3;
    unsigned x0_6;
    Owner* x19_2;
    C_c6fc00_1* x21_1;
    C_c6fc00_2 frh;
    C_c6fc00_3 fr20;
    C_c6fc00_4 fr10;
    C_c6fc00_5 fr0;
    frh.m0 = x1->m0;
    fr10.m0 = &data_16c8283;
    fr10.m8 = (C_c6fc00_1*)7;
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr20.sub_109fc50(&frh, &fr10);
    c11.on = false;
    }
    frh.m0 = x1->m0;
    fr10.m0 = &data_16cb8fe;
    fr10.m8 = (C_c6fc00_1*)5;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_3 = frh.sub_109f860(&fr10);
    c12.on = false;
    }
    fr10.sub_0c6fd40(m0);
    x0_6 = sub_0c6fea0(x0_3);
    x21_1 = fr10.m8;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lc6fd14;
    }
Lc6fca4:;
    if (!(x0_6 >> 0 & 1)) {
        goto Lc6fccc;
    }
Lc6fca8:;
    put<35, unsigned long, unsigned>(&fr0, m0, (unsigned long)&fr20, 1);
    x19_2 = fr0.m8;
    if (x19_2) {
        goto n5;
    }
Lc6fccc:;
    return;
n5:;
    x19_2->__release_shared();
    goto Lc6fccc;
Lc6fd14:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (x0_6 >> 0 & 1) {
        goto Lc6fca8;
    }
    goto Lc6fccc;
}
}

namespace at_c6fea0 {
unsigned sub_08d1a30(unsigned, unsigned, unsigned);
unsigned f_c6fea0(unsigned p0) noexcept {
    return sub_08d1a30(p0 + 49, 1, 0xffffffff) & 1;
}
}

}
// family 0x0c60b30 _ZN3per9at_c60b308C_c60b308f_c60b30Ev
// family 0x0c60ff0 _ZN3per9at_c60ff08C_c60ff08f_c60ff0Ev
// family 0x0c61200 _ZN3per9at_c612008C_c612008f_c61200Ev
// family 0x0c61310 _ZN3per9at_c613108C_c613108f_c61310Ev
// family 0x0c61340 _ZN3per9at_c613408C_c613408f_c61340Ev
// family 0x0c61d20 _ZN3per9at_c61d208C_c61d208f_c61d20EPNS0_10C_c61d20_2E
// family 0x0c61e40 _ZN3per9at_c61e408C_c61e408f_c61e40EPNS0_10C_c61e40_3E
// family 0x0c620e0 _ZN3per9at_c620e08C_c620e08f_c620e0Ev
// family 0x0c62350 _ZN3per9at_c623508C_c623508f_c62350Ev
// family 0x0c62d50 _ZN3per9at_c62d508C_c62d508f_c62d50EPNS0_10C_c62d50_4E
// family 0x0c62ed0 _ZN3per9at_c62ed08C_c62ed08f_c62ed0Ev
// family 0x0c630c0 _ZN3per9at_c630c08C_c630c08f_c630c0EPNS0_10C_c630c0_3E
// family 0x0c63860 _ZN3per9at_c638608C_c638608f_c63860Ev
// family 0x0c639f0 _ZN3per9at_c639f08C_c639f08f_c639f0Ev
// family 0x0c63bb0 _ZN3per9at_c63bb08C_c63bb08f_c63bb0EPNS0_10C_c63bb0_2E
// family 0x0c63c80 _ZN3per9at_c63c808C_c63c808f_c63c80Ev
// family 0x0c65730 _ZN3per9at_c657308C_c657308f_c65730Ev
// family 0x0c658b0 _ZN3per9at_c658b08C_c658b08f_c658b0Ev
// family 0x0c68720 _ZN3per9at_c687208f_c68720EmPNS0_10C_c68720_3E
// family 0x0c68920 _ZN3per9at_c689208f_c68920Ev
// family 0x0c689e0 _ZN3per9at_c689e08f_c689e0Ev
// family 0x0c68a80 _ZN3per9at_c68a808C_c68a808f_c68a80EPNS0_10C_c68a80_5EPNS0_10C_c68a80_6E
// family 0x0c6e0a0 _ZN3per9at_c6e0a08C_c6e0a08f_c6e0a0EPv
// family 0x0c6f1f0 _ZN3per9at_c6f1f08f_c6f1f0EPvPNS0_10C_c6f1f0_2E
// family 0x0c6f4b0 _ZN3per9at_c6f4b08C_c6f4b08f_c6f4b0Ev
// family 0x0c6fc00 _ZN3per9at_c6fc008C_c6fc008f_c6fc00EPNS0_10C_c6fc00_6E
// family 0x0c6fea0 _ZN3per9at_c6fea08f_c6fea0Ej
