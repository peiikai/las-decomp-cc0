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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Finalize() noexcept; void Initialize(void*, unsigned long) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_f90090 {
struct C_f90090 {
    void f_f90090();
    char _0[0x62fa];
    unsigned char m62fa;
};
void C_f90090::f_f90090() {
    m62fa = 1;
}
}

namespace at_f900a0 {
struct C_f900a0;
struct C_f900a0_5;
struct C_f900a0_1;
struct C_f900a0_2;
struct C_f900a0_3;
struct C_f900a0_4;
struct C_f900a0 {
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
    virtual unsigned v12();
    void f_f900a0();
    char _8[0x62e0];
    C_f900a0_1* m62e8;
    C_f900a0_2* m62f0;
    char _62f8[0x4];
    unsigned m62fc;
};
struct C_f900a0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_f900a0_1 {
    char _0[0x8];
    C_f900a0_5 m8;
    char _10[0x50];
    unsigned m60;
};
struct C_f900a0_2 {
    void sub_07ea110() noexcept;
};
struct C_f900a0_3 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f900a0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f900a0_3 data_1c971c0;
extern C_f900a0_4 data_1cab1d8;
LOCAL void C_f900a0::f_f900a0() {
    C_f900a0_1* x0_3;
    C_f900a0_2* x20_1;
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c19_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c19_)> c19{c19_, true};
        data_1c971c0.sub_0ecc6e0();
        c19.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(37);
    x0_3 = m62e8;
    x20_1 = m62f0;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    x0_3->m60 = m62fc;
    {
    auto c18_ = [&]() INLINE {
        x20_1->sub_07ea110();
    };
    Guard<decltype(c18_)> c18{c18_, true};
    itself(x0_3->m8).v6();
    c18.on = false;
    }
    x20_1->sub_07ea110();
    if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c20_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c20_)> c20{c20_, true};
        data_1c971c0.sub_0ecc6e0();
        c20.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(v12());
}
}

namespace at_f902a0 {
struct C_f902a0;
struct C_f902a0_8;
struct C_f902a0_1;
struct C_f902a0_2;
struct C_f902a0_3;
struct C_f902a0_4;
struct C_f902a0_5;
struct C_f902a0_6;
struct C_f902a0_7;
struct C_f902a0 {
    void f_f902a0(C_f902a0_5* x1);
    char _0[0x8];
    C_f902a0_2* m8;
};
struct C_f902a0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_f902a0_1 {
    char _0[0x8];
    C_f902a0_8 m8;
    char _10[0x50];
    unsigned m60;
};
struct C_f902a0_2 {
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
    char _8[0x62e0];
    C_f902a0_1* m62e8;
    C_f902a0_3* m62f0;
    char _62f8[0x4];
    unsigned m62fc;
};
struct C_f902a0_3 {
    void sub_07ea110() noexcept;
};
struct C_f902a0_4 {
    char _0[0x510];
    unsigned char m510;
};
struct C_f902a0_5 {
    unsigned m0;
};
struct C_f902a0_6 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f902a0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0007370();
void sub_001bcf0();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f902a0_6 data_1c971c0;
extern C_f902a0_7 data_1cab1d8;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
LOCAL void C_f902a0::f_f902a0(C_f902a0_5* x1) {
    C_f902a0_1* x0_1;
    C_f902a0_2* x19_1;
    C_f902a0_3* x20_1;
    unsigned x8_1;
    x19_1 = m8;
    x8_1 = x1->m0;
    if (x8_1 != 0) {
        if (x8_1 == 1) {
            x8_1 = 0xffffffff;
Lf902c8:;
            x19_1->m62fc = x8_1;
        }
    } else {
        goto Lf902c8;
    }
    x0_1 = x19_1->m62e8;
    x20_1 = x19_1->m62f0;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    x0_1->m60 = x19_1->m62fc;
    {
    auto c18_ = [&]() INLINE {
        x20_1->sub_07ea110();
    };
    Guard<decltype(c18_)> c18{c18_, true};
    itself(x0_1->m8).v6(x1);
    c18.on = false;
    }
    x20_1->sub_07ea110();
    x19_1->v21();
    ((C_f902a0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m510 = 0;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c19_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c19_)> c19{c19_, true};
        data_1c971c0.sub_0ecc6e0();
        c19.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(38);
}
}

namespace at_f904a0 {
struct C_f904a0;
struct C_f904a0_1;
struct C_f904a0_2;
struct C_f904a0 {
    void f_f904a0(C_f904a0_2* x1);
    char _0[0x62e8];
    void* m62e8;
    C_f904a0_1* m62f0;
};
struct C_f904a0_1 {
    void sub_07ea110();
};
struct C_f904a0_2 {
    void* m0;
    C_f904a0_1* m8;
};
LOCAL void C_f904a0::f_f904a0(C_f904a0_2* x1) {
    void* x8_1 = x1->m0;
    C_f904a0_1* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    m62e8 = x8_1;
    C_f904a0_1* x8_2 = m62f0;
    m62f0 = x9_1;
    x8_2->sub_07ea110();
}
}

namespace at_f904e0 {
struct C_f904e0_2;
struct C_f904e0;
struct C_f904e0_1;
struct C_f904e0_2 {
};
struct C_f904e0 {
    void f_f904e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_f904e0_1* m28;
    void* m30;
    unsigned long m38;
    C_f904e0_2 m40;
    char _41[0x1f];
    unsigned m60;
};
struct C_f904e0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c30648;
void C_f904e0::f_f904e0() {
    m0 = &data_1c30648;
    m10 = &data_1b59698;
    m8 = &data_1b59608;
    m18 = &m8;
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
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
    m60 = 0xffffffff;
}
}

namespace at_f90610 {
struct C_f90610;
struct C_f90610_1;
struct C_f90610 {
    void f_f90610();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_f90610_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_f90610_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c30648;
void C_f90610::f_f90610() {
    m0 = &data_1c30648;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_f91980 {
struct C_f91980_1;
struct C_f91980_2;
struct C_f91980;
struct C_f91980_1 {
    void sub_0f92010();
};
struct C_f91980_2 {
    void sub_0f569c0();
};
struct C_f91980 {
    void f_f91980();
    char _0[0x80];
    C_f91980_1 m80;
    char _81[0x1b7];
    C_f91980_2 m238;
};
void C_f91980::f_f91980() {
    m80.sub_0f92010();
    m238.sub_0f569c0();
}
}

namespace at_f91df0 {
struct C_f91df0;
struct C_f91df0_1;
struct C_f91df0_2;
struct C_f91df0_3;
struct C_f91df0_4;
struct C_f91df0 {
    void f_f91df0();
    char _0[0x1d0];
    C_f91df0_1* m1d0;
    char _1d8[0x10];
    C_f91df0_2* m1e8;
    char _1f0[0x10];
    C_f91df0_3* m200;
    char _208[0x10];
    C_f91df0_4* m218;
};
struct C_f91df0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f91df0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f91df0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f91df0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f91df0::f_f91df0() {
    m1e8->v4(0);
    m1d0->v4(1);
    m1d0->v24(1.0f);
    m218->v4(0);
    m200->v4(1);
    m200->v24(1.0f);
}
}

namespace at_f93180 {
struct C_f93180;
struct C_f93180_1;
struct C_f93180_2;
struct C_f93180_3;
struct C_f93180_4;
struct C_f93180 {
    void f_f93180();
    char _0[0x1d0];
    C_f93180_1* m1d0;
    char _1d8[0x10];
    C_f93180_2* m1e8;
    char _1f0[0x10];
    C_f93180_3* m200;
    char _208[0x10];
    C_f93180_4* m218;
};
struct C_f93180_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f93180_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f93180_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f93180_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
void C_f93180::f_f93180() {
    m1d0->v4(0);
    m1e8->v4(1);
    m1e8->v24(1.0f);
    m200->v4(0);
    m218->v4(1);
    m218->v24(1.0f);
}
}

namespace at_f93240 {
struct C_f93240_3;
struct C_f93240_1;
struct C_f93240;
struct C_f93240_2;
struct C_f93240_4;
struct C_f93240_3 {
    void sub_0f57280(unsigned, unsigned);
    void sub_0f57bb0();
};
struct C_f93240_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f93240_4* v9();
};
struct C_f93240 {
    void f_f93240();
    char _0[0x238];
    C_f93240_3 m238;
    char _239[0x8f];
    C_f93240_1 m2c8;
    char _2d0[0x988];
    C_f93240_1 mc58;
    char _c60[0x4e4];
    unsigned m1144;
    unsigned char m1148;
    char _1149[0x1];
    unsigned char m114a;
};
struct C_f93240_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f93240_4 {
    char _0[0x18];
    C_f93240_2* m18;
};
void C_f93240::f_f93240() {
    C_f93240_1* x20_2;
    m238.sub_0f57bb0();
    m238.sub_0f57280(0, 17);
    if (m114a == 0 || m1144 != 0) {
        x20_2 = &m2c8;
    } else {
        x20_2 = &mc58;
    }
    if (!((unsigned long)x20_2->v9()->m18->m58 >> 0 & 1)) {
        C_f93240_2* x9_1 = x20_2->v9()->m18;
        x9_1->m58 = x9_1->m58 | 1;
        m1148 = 1;
    }
}
}

namespace at_f98170 {
struct C_f98170_4;
struct C_f98170_5;
struct C_f98170_6;
struct C_f98170_3;
struct C_f98170;
struct C_f98170_1;
struct C_f98170_2;
struct C_f98170_4 {
    void sub_0f98c80();
};
struct C_f98170_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f98170_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f98170_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    char _8[0x150];
};
struct C_f98170 {
    void sub_0f98b90();
    void f_f98170();
    char _0[0xf0];
    C_f98170_4 mf0;
    char _f1[0x8e7];
    C_f98170_3 m9d8;
    char _b30[0x54a8];
    C_f98170_1* m5fd8;
    C_f98170_1* m5fe0;
    char _5fe8[0xd0];
    C_f98170_5 m60b8;
    char _60c0[0x108];
    C_f98170_6 m61c8;
};
struct C_f98170_1 {
    C_f98170_2* m0;
    char _8[0x8];
};
struct C_f98170_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_f98170::f_f98170() {
    sub_0f98b90();
    mf0.sub_0f98c80();
    itself(m60b8).v5();
    itself(m61c8).v5();
    C_f98170_1* x20_1 = m5fd8;
    C_f98170_1* x21_1 = m5fe0;
    while (x20_1 != x21_1) {
        C_f98170_2* x0_4 = x20_1->m0;
        x20_1 = x20_1 + 1;
        x0_4->v5();
    }
    C_f98170_3* x19_2 = &m9d8;
    for (unsigned long x20_2 = 22016; x20_2 != 0; x20_2 -= 344) {
        x19_2->v5();
        x19_2 = x19_2 + 1;
    }
}
}

namespace at_f98220 {
struct C_f98220_0;
struct C_f98220_1;
struct C_f98220_2;
struct C_f98220_3;
struct C_f98220_0 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_f98220_1 {
    char _0[0x510];
    unsigned char m510;
};
struct C_f98220_2 {
    void sub_0ecc6e0();
};
struct C_f98220_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0007370();
void sub_001bcf0();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f98220_2 data_1c971c0;
extern C_f98220_3 data_1cab1d8;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_f98220() {
    Owner* x19_2;
    C_f98220_0 fr0;
    ((C_f98220_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m510 = 1;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c11_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        data_1c971c0.sub_0ecc6e0();
        c11.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr0.sub_0ed9c00(&data_1c971c0, 28);
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f98420 {
struct C_f98420;
struct C_f98420_1;
struct C_f98420_2;
struct C_f98420 {
    void f_f98420();
    char _0[0x370];
    C_f98420_1* m370;
    char _378[0x10];
    C_f98420_2* m388;
};
struct C_f98420_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f98420_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f98420::f_f98420() {
    m388->v4(0);
    m370->v4(1);
    m370->v24(1.0f);
}
}

namespace at_f98480 {
struct C_f98480;
struct C_f98480_1;
struct C_f98480_2;
struct C_f98480 {
    void f_f98480();
    char _0[0x370];
    C_f98480_1* m370;
    char _378[0x10];
    C_f98480_2* m388;
};
struct C_f98480_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f98480_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f98480::f_f98480() {
    m370->v4(0);
    m388->v4(1);
    m388->v24(1.0f);
}
}

namespace at_f984e0 {
struct C_f984e0;
struct C_f984e0_1;
struct C_f984e0 {
    unsigned long f_f984e0();
    char _0[0x370];
    C_f984e0_1* m370;
};
struct C_f984e0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
unsigned long C_f984e0::f_f984e0() {
    C_f984e0_1* x0_1 = m370;
    return (unsigned long)(x0_1->m20 == (float)(x0_1->sub_114c910() & 65535));
}
}

namespace at_f98520 {
struct C_f98520;
struct C_f98520_1;
struct C_f98520 {
    unsigned long f_f98520();
    char _0[0x388];
    C_f98520_1* m388;
};
struct C_f98520_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
unsigned long C_f98520::f_f98520() {
    C_f98520_1* x0_1 = m388;
    return (unsigned long)(x0_1->m20 == (float)(x0_1->sub_114c910() & 65535));
}
}

namespace at_f98af0 {
struct C_f98af0;
struct C_f98af0_1;
struct C_f98af0 {
    void f_f98af0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f98af0_1* m20;
};
struct C_f98af0_1 {
    void sub_0ec6240();
};
extern char data_1c30870;
void C_f98af0::f_f98af0() {
    m0 = &data_1c30870;
    m20->sub_0ec6240();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_f98b40 {
struct C_f98b40;
struct C_f98b40_1;
struct C_f98b40 {
    void f_f98b40();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f98b40_1* m20;
};
struct C_f98b40_1 {
    void sub_0ec6240();
};
extern char data_1c30870;
void C_f98b40::f_f98b40() {
    m0 = &data_1c30870;
    m20->sub_0ec6240();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_f98b90 {
struct C_f98b90_0;
struct C_f98b90_1;
struct C_f98b90_2;
struct C_f98b90_0 {
    char _0[0x9c0];
    float m9c0;
};
struct C_f98b90_1 {
    char _0[0x9c0];
    float m9c0;
};
struct C_f98b90_2 {
    char _0[0x990];
    float m990;
    unsigned m994;
    float m998;
    char _99c[0x4];
    float m9a0;
    unsigned char m9a4;
    unsigned char m9a5;
    unsigned char m9a6;
    char _9a7[0x9];
    void* m9b0;
    void* m9b8;
};
float sub_0f98f10(void*);
float f_f98b90(C_f98b90_2* x0) {
    float s0_2;
    float s0_5;
    float s1_2;
    float s1_4;
    C_f98b90_0* x8_12;
    unsigned long x8_2;
    unsigned x8_5;
    C_f98b90_1* x8_7;
    unsigned long x9_3;
    x8_2 = x0->m9a6 - 1;
    switch (x8_2) {
    case 0: goto Lf98bb4;
    case 1: goto Lf98c14;
    case 2: goto Lf98bd0;
    case 3: goto Lf98bf8;
    default: goto Lf98bf4;
    }
Lf98bb4:;
    x8_5 = x0->m9a4;
    x9_3 = x0->m9a5;
    if (x8_5 <= (unsigned)x9_3) {
        goto Lf98c48;
    }
n2:;
    x0->m9a6 = 2;
    goto Lf98c5c;
Lf98bd0:;
    s1_2 = x0->m9a0 + x0->m990;
    x8_7 = (C_f98b90_1*)((char*)x0 + ((unsigned long)x0->m9a4 << 2));
    x0->m990 = s1_2;
    s0_2 = x8_7->m9c0;
    if (s1_2 <= s0_2) {
        goto Lf98c38;
    }
Lf98bf4:;
    return sub_0f98f10(x0);
Lf98bf8:;
    x0->m998 = 1.0f;
    x0->m9a6 = 0;
    x0->m9a0 = 0.05f;
    return sub_0f98f10(x0);
Lf98c14:;
    s1_4 = x0->m9a0 + x0->m990;
    x8_12 = (C_f98b90_0*)((char*)x0 + ((unsigned long)x0->m9a4 << 2));
    x0->m990 = s1_4;
    s0_2 = x8_12->m9c0;
    if (!(s1_4 >= s0_2)) {
        goto Lf98bf4;
    }
Lf98c38:;
    x0->m990 = s0_2;
    x0->m9a6 = 4;
    return sub_0f98f10(x0);
Lf98c48:;
    s0_5 = -x0->m9a0;
    x0->m9a6 = 3;
    x0->m9a0 = s0_5;
Lf98c5c:;
    x0->m994 = *(unsigned*)((char*)((char*)x0 + (x9_3 << 2)) + 2496);
    x0->m9b0 = x0->m9b8;
    x0->m9a5 = x8_5;
    return sub_0f98f10(x0);
}
}

namespace at_f99610 {
struct C_f99610_7;
struct C_f99610;
struct C_f99610_1;
struct C_f99610_2;
struct C_f99610_3;
struct C_f99610_4;
struct C_f99610_5;
struct C_f99610_6;
struct C_f99610_7 {
    void sub_0f35450(unsigned, void*);
};
struct C_f99610 {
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
    void f_f99610();
    char _8[0x5ff0];
    C_f99610_7 m5ff8;
};
struct C_f99610_1 {
    void sub_0903250(unsigned long, void*);
    void* m0;
    Owner* m8;
    char _10[0x8];
};
struct C_f99610_2 {
    void* m0;
    unsigned long m8;
};
struct C_f99610_3 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_f99610_4 {
    void sub_0ecc6e0();
};
struct C_f99610_5 {
    unsigned char m0;
};
struct C_f99610_6 {
    unsigned long m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c117d;
extern char data_16e72bc;
extern char data_1b50000;
extern C_f99610_4 data_1c971c0;
extern C_f99610_5 data_1cab1d8;
extern __attribute__((aligned(8))) C_f99610_6 data_1cb2db8;
void C_f99610::f_f99610() {
    unsigned long x0_13;
    Owner* x19_2;
    Owner* x19_3;
    unsigned long x20_1;
    Owner* x21_1;
    unsigned long x21_2;
    C_f99610_1 fr28;
    C_f99610_2 fr18;
    C_f99610_3 fr8;
    v18();
    x20_1 = data_1cb2db8.m0;
    if (x20_1 == 0) {
        x0_13 = (unsigned long)::operator new(88);
        x20_1 = x0_13;
        {
        auto c27_ = [&]() INLINE {
            ::operator delete((void*)x20_1);
        };
        Guard<decltype(c27_)> c27{c27_, true};
        sub_0901310((unsigned)x0_13);
        c27.on = false;
        }
        x21_2 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x20_1;
        if (x21_2 != 0) {
            sub_0900a10(x21_2);
            ::operator delete((void*)x21_2);
            x20_1 = data_1cb2db8.m0;
        }
    }
    fr18.m0 = &data_16e72bc;
    fr18.m8 = 22;
    fr28.sub_0903250(x20_1, &fr18);
    if (fr28.m0) {
        {
        auto c25_ = [&]() INLINE {
            Owner* x20_2e = fr28.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c25_)> c25{c25_, true};
        m5ff8.sub_0f35450(0, &fr28);
        c25.on = false;
        }
    }
    x21_1 = fr28.m8;
    if (x21_1) {
        x21_1->__release_shared();
    }
    fr18.m0 = &data_16c117d;
    fr18.m8 = 20;
    fr28.sub_0903250(x20_1, &fr18);
    if (fr28.m0) {
        {
        auto c26_ = [&]() INLINE {
            Owner* x20_2e = fr28.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c26_)> c26{c26_, true};
        m5ff8.sub_0f35450(1, &fr28);
        c26.on = false;
        }
    }
    x19_2 = fr28.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c28_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c28_)> c28{c28_, true};
        data_1c971c0.sub_0ecc6e0();
        c28.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_0ed9c00(&data_1c971c0, 8);
    x19_3 = fr8.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_f998c0 {
struct C_f998c0_1;
struct C_f998c0;
struct C_f998c0_1 {
    void sub_0f98cd0(unsigned);
};
struct C_f998c0 {
    void f_f998c0();
    char _0[0xf0];
    C_f998c0_1 mf0;
};
void C_f998c0::f_f998c0() {
    mf0.sub_0f98cd0(3);
}
}

namespace at_f998d0 {
struct C_f998d0;
struct C_f998d0_1;
struct C_f998d0_2;
struct C_f998d0_3;
struct C_f998d0 {
    void f_f998d0();
    char _0[0xd0];
    C_f998d0_3* md0;
};
struct C_f998d0_1 {
    unsigned m0;
};
struct C_f998d0_2 {
    unsigned m0;
};
struct C_f998d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
void C_f998d0::f_f998d0() {
    unsigned frc_; C_f998d0_1& frc = *(C_f998d0_1*)&frc_;
    unsigned fr8_; C_f998d0_2& fr8 = *(C_f998d0_2*)&fr8_;
    C_f998d0_3* x0_1 = md0;
    if (x0_1) {
        frc.m0 = 0;
        fr8.m0 = 17;
        x0_1->v6(&frc, &fr8);
    }
}
}

namespace at_f99c80 {
struct C_f99c80;
struct C_f99c80_1;
struct C_f99c80_2;
struct C_f99c80_3;
struct C_f99c80 {
    void f_f99c80();
    char _0[0xd0];
    C_f99c80_3* md0;
};
struct C_f99c80_1 {
    unsigned m0;
};
struct C_f99c80_2 {
    unsigned m0;
};
struct C_f99c80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
void C_f99c80::f_f99c80() {
    unsigned frc_; C_f99c80_1& frc = *(C_f99c80_1*)&frc_;
    unsigned fr8_; C_f99c80_2& fr8 = *(C_f99c80_2*)&fr8_;
    C_f99c80_3* x0_1 = md0;
    if (x0_1) {
        frc.m0 = 0;
        fr8.m0 = 28;
        x0_1->v6(&frc, &fr8);
    }
}
}

namespace at_f99cc0 {
struct C_f99cc0_2;
struct C_f99cc0;
struct C_f99cc0_1;
struct C_f99cc0_3;
struct C_f99cc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f99cc0_3* v9();
    void sub_0f35250();
};
struct C_f99cc0 {
    void f_f99cc0();
    char _0[0x5ff8];
    C_f99cc0_2 m5ff8;
};
struct C_f99cc0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f99cc0_3 {
    char _0[0x18];
    C_f99cc0_1* m18;
};
void C_f99cc0::f_f99cc0() {
    C_f99cc0_1* x8_4 = itself(m5ff8).v9()->m18;
    x8_4->m58 = x8_4->m58 | 1;
    m5ff8.sub_0f35250();
}
}

namespace at_f9b160 {
struct C_f9b160;
struct C_f9b160_1;
struct C_f9b160_2;
struct C_f9b160 {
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
    virtual unsigned v20();
    void f_f9b160();
    char _8[0x68];
    unsigned char m70;
    char _71[0x626f];
    unsigned m62e0;
    char _62e4[0x4];
    C_f9b160_1* m62e8;
    char _62f0[0x9];
    unsigned char m62f9;
    unsigned char m62fa;
};
struct C_f9b160_1 {
    char _0[0x8];
    C_f9b160_2* m8;
    char _10[0x50];
    unsigned m60;
};
struct C_f9b160_2 {
    char _0[0x30];
    void* m30;
};
void C_f9b160::f_f9b160() {
    if (v20() >> 0 & 1) {
        m70 = 0;
        if (m62f9 == 0) {
            C_f9b160_1* x0_2 = m62e8;
            unsigned long x8_6 = m62e0;
            C_f9b160_2* x9_1 = x0_2->m8;
            x0_2->m60 = (unsigned)x8_6;
            ((void (*)(unsigned long))x9_1->m30)((unsigned long)&x0_2->m8);
            m62fa = 1;
        }
    }
}
}

namespace at_f9cd50 {
struct C_f9cd50_0;
struct C_f9cd50_1;
struct C_f9cd50_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_f9cd50_1 {
    C_f9cd50_0* m0;
};
extern C_f9cd50_1 data_1cc3960;
void f_f9cd50() {
    C_f9cd50_0* x19_1 = data_1cc3960.m0;
    data_1cc3960.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_f9d040 {
struct C_f9d040_0;
struct C_f9d040_1;
struct C_f9d040_0 {
    void sub_0f9ce90();
};
struct C_f9d040_1 {
    C_f9d040_0* m0;
};
extern C_f9d040_1 data_1cc3a18;
void f_f9d040() {
    C_f9d040_0* x19_1 = data_1cc3a18.m0;
    data_1cc3a18.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_0f9ce90();
    ::operator delete(x19_1);
}
}

namespace at_f9d080 {
struct C_f9d080;
struct C_f9d080_1;
struct C_f9d080_2;
struct C_f9d080_3;
struct C_f9d080_4;
struct C_f9d080_5;
struct C_f9d080_6;
struct C_f9d080 {
    void f_f9d080(C_f9d080_1* x1, C_f9d080_2* x2, C_f9d080_3* x3, C_f9d080_4* x4, C_f9d080_5* x5, C_f9d080_6* x6);
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    Owner* m58;
};
struct C_f9d080_1 {
    void* m0;
    Owner* m8;
};
struct C_f9d080_2 {
    void* m0;
    Owner* m8;
};
struct C_f9d080_3 {
    void* m0;
    Owner* m8;
};
struct C_f9d080_4 {
    void* m0;
    Owner* m8;
};
struct C_f9d080_5 {
    void* m0;
    Owner* m8;
};
struct C_f9d080_6 {
    void* m0;
    Owner* m8;
};
void C_f9d080::f_f9d080(C_f9d080_1* x1, C_f9d080_2* x2, C_f9d080_3* x3, C_f9d080_4* x4, C_f9d080_5* x5, C_f9d080_6* x6) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x25_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x25_1) {
        x25_1->__release_shared();
    }
    void* x9_3 = x2->m0;
    Owner* x8_3 = x2->m8;
    if (x8_3) {
        x8_3->__add_shared();
    }
    Owner* x24_2 = m18;
    m10 = x9_3;
    m18 = x8_3;
    if (x24_2) {
        x24_2->__release_shared();
    }
    void* x9_5 = x3->m0;
    Owner* x8_5 = x3->m8;
    if (x8_5) {
        x8_5->__add_shared();
    }
    Owner* x23_2 = m28;
    m20 = x9_5;
    m28 = x8_5;
    if (x23_2) {
        x23_2->__release_shared();
    }
    void* x9_7 = x4->m0;
    Owner* x8_7 = x4->m8;
    if (x8_7) {
        x8_7->__add_shared();
    }
    Owner* x22_2 = m38;
    m30 = x9_7;
    m38 = x8_7;
    if (x22_2) {
        x22_2->__release_shared();
    }
    void* x9_9 = x5->m0;
    Owner* x8_9 = x5->m8;
    if (x8_9) {
        x8_9->__add_shared();
    }
    Owner* x21_2 = m48;
    m40 = x9_9;
    m48 = x8_9;
    if (x21_2) {
        x21_2->__release_shared();
    }
    void* x9_11 = x6->m0;
    Owner* x8_11 = x6->m8;
    if (x8_11) {
        x8_11->__add_shared();
    }
    Owner* x20_2 = m58;
    m50 = x9_11;
    m58 = x8_11;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_f9d330 {
struct C_f9d330;
struct C_f9d330_1;
struct C_f9d330_2;
struct C_f9d330 {
    void f_f9d330(C_f9d330_2* x1, void* x2);
    void* m0;
    C_f9d330_1* m8;
    void* m10;
};
struct C_f9d330_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f9d330_2 {
    void* sub_0fa6440(void*, unsigned);
    char _0[0x60];
    void* m60;
    C_f9d330_1* m68;
};
void C_f9d330::f_f9d330(C_f9d330_2* x1, void* x2) {
    void* x0_2 = x1->sub_0fa6440(x2, 32);
    if (x0_2) {
        void* x9_1 = x1->m60;
        C_f9d330_1* x20_2 = x1->m68;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
            m0 = x9_1;
            m8 = x20_2;
            ((Owner*)x20_2)->__add_shared();
            m10 = x0_2;
            if (__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            return;
        }
        m0 = x9_1;
        m8 = nullptr;
        m10 = x0_2;
        return;
    }
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
}
}

namespace at_f9d3f0 {
struct C_f9d3f0;
struct C_f9d3f0_1;
struct C_f9d3f0_2;
struct C_f9d3f0 {
    void f_f9d3f0(C_f9d3f0_2* x1, unsigned p2);
    void* m0;
    C_f9d3f0_1* m8;
    void* m10;
};
struct C_f9d3f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f9d3f0_2 {
    void* sub_0fa6200(unsigned, unsigned);
    char _0[0x60];
    void* m60;
    C_f9d3f0_1* m68;
};
void C_f9d3f0::f_f9d3f0(C_f9d3f0_2* x1, unsigned p2) {
    void* x0_2 = x1->sub_0fa6200(p2, 40);
    if (x0_2) {
        void* x9_1 = x1->m60;
        C_f9d3f0_1* x20_2 = x1->m68;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
            m0 = x9_1;
            m8 = x20_2;
            ((Owner*)x20_2)->__add_shared();
            m10 = x0_2;
            if (__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            return;
        }
        m0 = x9_1;
        m8 = nullptr;
        m10 = x0_2;
        return;
    }
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
}
}

namespace at_f9d570 {
struct C_f9d570;
struct C_f9d570_1;
struct C_f9d570 {
    void f_f9d570();
    C_f9d570_1* m0;
};
struct C_f9d570_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
};
void C_f9d570::f_f9d570() {
    C_f9d570_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m28;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m18;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x19_1->m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_f9d670 {
struct C_f9d670_0;
struct C_f9d670_1;
struct C_f9d670_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
    char _20[0x8];
    Owner* m28;
};
struct C_f9d670_1 {
    C_f9d670_0* m0;
};
extern C_f9d670_1 data_1cc3ad0;
void f_f9d670() {
    C_f9d670_0* x19_1 = data_1cc3ad0.m0;
    data_1cc3ad0.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m28;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m18;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x19_1->m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_f9d770 {
struct C_f9d770;
struct C_f9d770_1;
struct C_f9d770_2;
struct C_f9d770_3;
struct C_f9d770_4;
struct C_f9d770_5;
struct C_f9d770_6;
struct C_f9d770_7;
struct C_f9d770_8;
struct C_f9d770 {
    void f_f9d770(C_f9d770_4* x1, C_f9d770_5* x2, C_f9d770_6* x3);
    void* m0;
    C_f9d770_1* m8;
    void* m10;
    C_f9d770_2* m18;
    void* m20;
    C_f9d770_3* m28;
};
struct C_f9d770_1 {
    C_f9d770_7* m0;
};
struct C_f9d770_2 {
    C_f9d770_8* m0;
};
struct C_f9d770_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_f9d770_4 {
    void* m0;
    C_f9d770_1* m8;
};
struct C_f9d770_5 {
    void* m0;
    C_f9d770_2* m8;
};
struct C_f9d770_6 {
    void* m0;
    C_f9d770_3* m8;
};
struct C_f9d770_7 {
    char _0[0x10];
    void* m10;
};
struct C_f9d770_8 {
    char _0[0x10];
    void* m10;
};
void C_f9d770::f_f9d770(C_f9d770_4* x1, C_f9d770_5* x2, C_f9d770_6* x3) {
    void* x9_3;
    void* x9_5;
    void* x9_1 = x1->m0;
    C_f9d770_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_f9d770_1* x22_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x22_1 && !__atomic_fetch_sub((unsigned long*)((char*)x22_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_8 = x22_1->m0->m10;
        ((void (*)(unsigned long))x8_8)((unsigned long)x22_1);
        ((Owner*)x22_1)->__release_weak();
        x9_3 = x2->m0;
    } else {
        x9_3 = x2->m0;
    }
    C_f9d770_2* x8_3 = x2->m8;
    if (x8_3) {
        ((Owner*)x8_3)->__add_shared();
    }
    C_f9d770_2* x21_2 = m18;
    m10 = x9_3;
    m18 = x8_3;
    if (x21_2 && !__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_10 = x21_2->m0->m10;
        ((void (*)(unsigned long))x8_10)((unsigned long)x21_2);
        ((Owner*)x21_2)->__release_weak();
        x9_5 = x3->m0;
    } else {
        x9_5 = x3->m0;
    }
    C_f9d770_3* x8_5 = x3->m8;
    if (x8_5) {
        ((Owner*)x8_5)->__add_shared();
    }
    C_f9d770_3* x20_2 = m28;
    m20 = x9_5;
    m28 = x8_5;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_f9d8d0 {
struct C_f9d8d0_0;
struct C_f9d8d0_1;
struct C_f9d8d0_2;
struct C_f9d8d0_3;
struct C_f9d8d0_4;
struct C_f9d8d0_5;
struct C_f9d8d0_6;
struct C_f9d8d0_0 {
    char _0[0x68];
    C_f9d8d0_6* m68;
    unsigned long m70;
};
struct C_f9d8d0_1 {
    bool sub_0f9dee0(unsigned, void*, void*);
    void* m0;
    void* m8;
};
struct C_f9d8d0_2 {
    char _0[0x10];
    unsigned m10;
    char _14[0x4];
};
struct C_f9d8d0_3 {
    C_f9d8d0_0* sub_0fa6200(unsigned, unsigned);
    char _0[0x68];
    Owner* m68;
};
struct C_f9d8d0_4 {
    C_f9d8d0_3* m0;
};
struct C_f9d8d0_5 {
    C_f9d8d0_1* m0;
};
struct C_f9d8d0_6 {
    char _0[0x8];
    C_f9d8d0_2 m8;
};
extern __attribute__((aligned(8))) C_f9d8d0_5 data_1cc3b88;
extern Single<48>* data_1cc3ad0;
unsigned f_f9d8d0(unsigned p0) {
    C_f9d8d0_0* x0_3;
    C_f9d8d0_1* x0_4;
    bool x0_5;
    Owner* x19_2;
    C_f9d8d0_2* x20_3;
    unsigned x20_4;
    C_f9d8d0_3* x21_1;
    unsigned long x21_2;
    unsigned long x22_1;
    unsigned long x8_2;
    auto cw_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x21_1 = ((C_f9d8d0_4*)fresh<48,48>(data_1cc3ad0))->m0;
    x0_3 = x21_1->sub_0fa6200(p0, 120);
    x19_2 = x21_1->m68;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
        x19_2->__release_shared();
    }
    x8_2 = x0_3->m70;
    if ((unsigned)x8_2 == 0) {
Lf9d9f0:;
        x20_4 = 0;
        if (x19_2) {
Lf9d9a0:;
            x19_2->__release_shared();
        }
    } else {
        x21_2 = x8_2 & 0xffffffff;
        if (x21_2 != 0) {
            x22_1 = 0;
            x20_3 = &x0_3->m68->m8;
            do {
                x0_4 = data_1cc3b88.m0;
                if (!x0_4) {
                    cw.on = true;
                    x0_4 = (C_f9d8d0_1*)::operator new(16);
                    cw.on = false;
                    x0_4->m0 = nullptr;
                    x0_4->m8 = nullptr;
                    data_1cc3b88.m0 = x0_4;
                }
                cw.on = true;
                x0_5 = x0_4->sub_0f9dee0(x20_3[-1].m10, x20_3, nullptr);
                cw.on = false;
                if (x0_5) {
                    x22_1 = x22_1 + 1;
                    x20_3 = x20_3 + 1;
                    if (x22_1 >= x21_2) {
                        break;
                    }
                    continue;
                }
                goto Lf9d9f0;
            } while (1);
        }
        x20_4 = 1;
        if (x19_2) {
            goto Lf9d9a0;
        }
    }
    return x20_4;
}
}

namespace at_f9daf0 {
struct C_f9daf0;
struct C_f9daf0_1;
struct C_f9daf0 {
    void f_f9daf0(void* x1, void* x2);
    void* m0;
    C_f9daf0_1* m8;
};
struct C_f9daf0_1 {
    unsigned char m0;
};
void lib__ZN2nn3mem17StandardAllocatorC1Ev() __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
void lib_operator_delete(void*) __asm__("operator delete");
C_f9daf0_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1c308c8;
void C_f9daf0::f_f9daf0(void* x1, void* x2) {
    C_f9daf0_1* x0_2;
    C_f9daf0_1* x22_1;
    C_f9daf0_1* x23_1;
    auto cw_ = [&]() INLINE {
        m8 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = &data_1c308c8;
    m8 = nullptr;
    cw.on = true;
    x0_2 = (C_f9daf0_1*)::operator new(72);
    cw.on = false;
    x22_1 = x0_2;
    lib__ZN2nn3mem17StandardAllocatorC1Ev();
    x23_1 = m8;
    m8 = x22_1;
    if (x23_1) {
        if (x23_1->m0 != 0) {
            ((nn::mem::StandardAllocator*)x23_1)->nn::mem::StandardAllocator::Finalize();
        }
        ::operator delete(x23_1);
        x22_1 = m8;
    }
    ((nn::mem::StandardAllocator*)x22_1)->nn::mem::StandardAllocator::Initialize(x1, (unsigned long)x2);
}
}

namespace at_f9db80 {
struct C_f9db80;
struct C_f9db80_1;
struct C_f9db80_2;
struct C_f9db80 {
    void* f_f9db80(C_f9db80_2* x1);
    char _0[0x8];
    C_f9db80_1* m8;
};
struct C_f9db80_1 {
    unsigned char m0;
};
struct C_f9db80_2 {
    char _0[0x8];
    C_f9db80_1* m8;
};
void* C_f9db80::f_f9db80(C_f9db80_2* x1) {
    C_f9db80_1* x8_1 = x1->m8;
    x1->m8 = nullptr;
    C_f9db80_1* x20_1 = m8;
    m8 = x8_1;
    if (x20_1) {
        if (x20_1->m0 != 0) {
            ((nn::mem::StandardAllocator*)x20_1)->nn::mem::StandardAllocator::Finalize();
        }
        ::operator delete(x20_1);
    }
    return this;
}
}

namespace at_f9dc40 {
struct C_f9dc40_0;
struct C_f9dc40_1;
struct C_f9dc40_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_f9dc40_1 {
    C_f9dc40_0* m0;
};
extern C_f9dc40_1 data_1cc3b88;
void f_f9dc40() {
    C_f9dc40_0* x19_1 = data_1cc3b88.m0;
    data_1cc3b88.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_f9eb50 {
struct C_f9eb50_0;
struct C_f9eb50_1;
struct C_f9eb50_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_f9eb50_1 {
    C_f9eb50_0* m0;
};
extern C_f9eb50_1 data_1cc3c40;
void f_f9eb50() {
    C_f9eb50_0* x19_1 = data_1cc3c40.m0;
    data_1cc3c40.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

}
// family 0x0f90090 _ZN3per9at_f900908C_f900908f_f90090Ev
// family 0x0f900a0 _ZN3per9at_f900a08C_f900a08f_f900a0Ev
// family 0x0f902a0 _ZN3per9at_f902a08C_f902a08f_f902a0EPNS0_10C_f902a0_5E
// family 0x0f904a0 _ZN3per9at_f904a08C_f904a08f_f904a0EPNS0_10C_f904a0_2E
// family 0x0f904e0 _ZN3per9at_f904e08C_f904e08f_f904e0Ev
// family 0x0f90610 _ZN3per9at_f906108C_f906108f_f90610Ev
// family 0x0f91980 _ZN3per9at_f919808C_f919808f_f91980Ev
// family 0x0f91df0 _ZN3per9at_f91df08C_f91df08f_f91df0Ev
// family 0x0f93180 _ZN3per9at_f931808C_f931808f_f93180Ev
// family 0x0f93240 _ZN3per9at_f932408C_f932408f_f93240Ev
// family 0x0f98170 _ZN3per9at_f981708C_f981708f_f98170Ev
// family 0x0f98220 _ZN3per9at_f982208f_f98220Ev
// family 0x0f98420 _ZN3per9at_f984208C_f984208f_f98420Ev
// family 0x0f98480 _ZN3per9at_f984808C_f984808f_f98480Ev
// family 0x0f984e0 _ZN3per9at_f984e08C_f984e08f_f984e0Ev
// family 0x0f98520 _ZN3per9at_f985208C_f985208f_f98520Ev
// family 0x0f98af0 _ZN3per9at_f98af08C_f98af08f_f98af0Ev
// family 0x0f98b40 _ZN3per9at_f98b408C_f98b408f_f98b40Ev
// family 0x0f98b90 _ZN3per9at_f98b908f_f98b90EPNS0_10C_f98b90_2E
// family 0x0f99610 _ZN3per9at_f996108C_f996108f_f99610Ev
// family 0x0f998c0 _ZN3per9at_f998c08C_f998c08f_f998c0Ev
// family 0x0f998d0 _ZN3per9at_f998d08C_f998d08f_f998d0Ev
// family 0x0f99c80 _ZN3per9at_f99c808C_f99c808f_f99c80Ev
// family 0x0f99cc0 _ZN3per9at_f99cc08C_f99cc08f_f99cc0Ev
// family 0x0f9b160 _ZN3per9at_f9b1608C_f9b1608f_f9b160Ev
// family 0x0f9cd50 _ZN3per9at_f9cd508f_f9cd50Ev
// family 0x0f9d040 _ZN3per9at_f9d0408f_f9d040Ev
// family 0x0f9d080 _ZN3per9at_f9d0808C_f9d0808f_f9d080EPNS0_10C_f9d080_1EPNS0_10C_f9d080_2EPNS0_10C_f9d080_3EPNS0_10C_f9d080_4EPNS0_10C_f9d080_5EPNS0_10C_f9d080_6E
// family 0x0f9d330 _ZN3per9at_f9d3308C_f9d3308f_f9d330EPNS0_10C_f9d330_2EPv
// family 0x0f9d3f0 _ZN3per9at_f9d3f08C_f9d3f08f_f9d3f0EPNS0_10C_f9d3f0_2Ej
// family 0x0f9d570 _ZN3per9at_f9d5708C_f9d5708f_f9d570Ev
// family 0x0f9d670 _ZN3per9at_f9d6708f_f9d670Ev
// family 0x0f9d770 _ZN3per9at_f9d7708C_f9d7708f_f9d770EPNS0_10C_f9d770_4EPNS0_10C_f9d770_5EPNS0_10C_f9d770_6E
// family 0x0f9d8d0 _ZN3per9at_f9d8d08f_f9d8d0Ej
// family 0x0f9daf0 _ZN3per9at_f9daf08C_f9daf08f_f9daf0EPvS2_
// family 0x0f9db80 _ZN3per9at_f9db808C_f9db808f_f9db80EPNS0_10C_f9db80_2E
// family 0x0f9dc40 _ZN3per9at_f9dc408f_f9dc40Ev
// family 0x0f9eb50 _ZN3per9at_f9eb508f_f9eb50Ev
