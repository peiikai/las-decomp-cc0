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
namespace at_3a1570 {
struct C_3a1570_4;
struct C_3a1570_3;
struct C_3a1570;
struct C_3a1570_1;
struct C_3a1570_2;
struct C_3a1570_4 {
    void sub_03a22f0(unsigned);
};
struct C_3a1570_3 {
};
struct C_3a1570 {
    void f_3a1570();
    char _0[0x80];
    C_3a1570_1* m80;
    char _88[0x1d8];
    C_3a1570_3 m260;
    char _261[0xd8f];
    C_3a1570_4 mff0;
    char _ff1[0x39f];
    C_3a1570_2* m1390;
    char _1398[0x48];
    unsigned char m13e0;
    char _13e1[0xf];
    Wide m13f0;
    unsigned char m1400;
};
struct C_3a1570_1 {
    void sub_0fb68e0(void*);
};
struct C_3a1570_2 {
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
void C_3a1570::f_3a1570() {
    C_3a1570_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_3a1570_2* x0_2 = m1390;
    x0_2->v24();
    m13e0 = 2;
    put16(m13f0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1400 = 0;
    mff0.sub_03a22f0(0);
}
}

namespace at_3a2d80 {
struct C_3a2d80 {
    void sub_03a73c0(unsigned, unsigned, float);
    void f_3a2d80();
};
void C_3a2d80::f_3a2d80() {
    sub_03a73c0(0, 1, 0.0f);
}
}

namespace at_3a2fe0 {
struct C_3a2fe0 {
    void f_3a2fe0();
    char _0[0x1400];
    unsigned char m1400;
};
void C_3a2fe0::f_3a2fe0() {
    m1400 = 1;
}
}

namespace at_3a6c60 {
struct C_3a6c60;
struct C_3a6c60_1;
struct C_3a6c60_2;
struct C_3a6c60_3;
struct C_3a6c60 {
    unsigned f_3a6c60();
    C_3a6c60_2* m0;
    void* m8;
};
struct C_3a6c60_1 {
    void* m0;
};
struct C_3a6c60_2 {
    char _0[0x4ed];
    unsigned char m4ed;
};
struct C_3a6c60_3 {
    char _0[0x28];
    unsigned char m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_3a6c60_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned C_3a6c60::f_3a6c60() {
    unsigned x0_3;
    C_3a6c60_1* x0_5;
    void* x20_1;
    C_3a6c60_2* x8_1;
    C_3a6c60_2* x8_4;
    unsigned long x8_7;
    unsigned long x9_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m0;
    x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x8_4 = m0;
        x9_3 = x8_4->m4ed;
        if (x9_3 >= 64) {
            x0_5 = lib___cxa_allocate_exception(16);
            cw.on = true;
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e02e0);
            cw.on = false;
            x0_5->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x0_5, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
        } else {
            x8_7 = (*(C_3a6c60_3**)((char*)((char*)x8_4 + (x9_3 << 3)) + 4928))->m28;
            if ((unsigned)x8_7 <= 10) {
                x0_3 = 1027 >> (unsigned)x8_7 & 1;
            } else {
                goto L3a6d1c;
            }
            return x0_3;
        }
    } else {
L3a6d1c:;
        x0_3 = 0;
        return x0_3;
    }
}
}

namespace at_3a72e0 {
struct C_3a72e0_0;
struct C_3a72e0_1;
struct C_3a72e0_2;
struct C_3a72e0_0 {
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
    virtual bool v19(void*);
};
struct C_3a72e0_1 {
    char _0[0x1320];
    void* m1320;
    Owner* m1328;
};
struct C_3a72e0_2 {
    char _0[0x1350];
    C_3a72e0_0* m1350;
};
bool f_3a72e0(C_3a72e0_2* x0, unsigned char p1) {
    C_3a72e0_0* x0_1;
    bool x0_2;
    Owner* x19_1;
    void* x1_1;
    bool x20_1;
    C_3a72e0_1* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = (C_3a72e0_1*)((char*)x0 + ((unsigned long)p1 << 4));
    x1_1 = x8_1->m1320;
    x19_1 = x8_1->m1328;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (x1_1) {
        x0_1 = x0->m1350;
        cw.on = true;
        x0_2 = x0_1->v19(x1_1);
        cw.on = false;
        x20_1 = x0_2;
        if (x19_1) {
L3a732c:;
            x19_1->__release_shared();
        }
    } else {
        x20_1 = 0;
        if (x19_1) {
            goto L3a732c;
        }
    }
    return x20_1;
}
}

namespace at_3aa180 {
struct C_3aa180;
struct C_3aa180_1;
struct C_3aa180 {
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
    void sub_03aef80();
    void f_3aa180();
    char _8[0xb4];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x3];
    unsigned mc4;
    unsigned char mc8;
    char _c9[0x13cb];
    unsigned char m1494;
    char _1495[0x1b];
    unsigned m14b0;
    char _14b4[0x9];
    unsigned char m14bd;
    char _14be[0xe2];
    unsigned char m15a0;
};
struct C_3aa180_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_3aa180::f_3aa180() {
    unsigned x8_4;
    C_3aa180_1 fr0;
    m1494 = 0;
    if (mc0 == 3) {
        unsigned x9_2 = mbc;
        if ((int)x9_2 <= 2) {
            m1494 = x9_2;
        }
    }
    if (mc8 != 3) {
        x8_4 = 0;
    } else {
        x8_4 = mc4;
    }
    m14b0 = x8_4;
    m14bd = 0;
    sub_03aef80();
    m15a0 = 0;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_3ad260 {
struct C_3ad260;
struct C_3ad260_1;
struct C_3ad260_2;
struct C_3ad260 {
    void sub_03ad2c0();
    void f_3ad260(C_3ad260_2* x1);
};
struct C_3ad260_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_3ad260_2 {
    void* m0;
    C_3ad260_1* m8;
};
void C_3ad260::f_3ad260(C_3ad260_2* x1) {
    C_3ad260_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    sub_03ad2c0();
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_3ad2c0 {
struct C_3ad2c0;
struct C_3ad2c0_1;
struct C_3ad2c0 {
    void f_3ad2c0();
    C_3ad2c0_1* m0;
    Owner* m8;
};
struct C_3ad2c0_1 {
    char _0[0x1570];
    void* m1570;
    Owner* m1578;
};
void C_3ad2c0::f_3ad2c0() {
    Owner* x0_2;
    C_3ad2c0_1* x21_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m0;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
        Owner* x0_3 = x21_1->m1578;
        x21_1->m1570 = nullptr;
        x21_1->m1578 = nullptr;
        if (x0_3) {
            x0_3->__release_weak();
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_3ad700 {
struct C_3ad700;
struct C_3ad700_1;
struct C_3ad700_2;
struct C_3ad700_3;
struct C_3ad700_4;
struct C_3ad700_5;
struct C_3ad700_6;
struct C_3ad700_7;
struct C_3ad700 {
    bool f_3ad700(C_3ad700_5* x1);
    char _0[0x30];
    C_3ad700_2* m30;
};
struct C_3ad700_1 {
    void* m0;
};
struct C_3ad700_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_3ad700_3 {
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
    virtual unsigned v13(void*);
};
struct C_3ad700_4 {
    C_3ad700_3* m0;
    Owner* m8;
};
struct C_3ad700_5 {
    C_3ad700_3* m0;
    Owner* m8;
};
struct C_3ad700_6 {
    unsigned char m0;
};
struct C_3ad700_7 {
    void* m0;
};
C_3ad700_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
extern char data_1b511e0;
extern C_3ad700_6 data_1cacb68;
extern __attribute__((aligned(8))) C_3ad700_7 data_1cacb70;
bool C_3ad700::f_3ad700(C_3ad700_5* x1) {
    C_3ad700_1* x0_14;
    C_3ad700_2* x0_3;
    bool x0_4;
    bool x19_2;
    Owner* x20_2;
    C_3ad700_3* x21_1;
    Owner* x8_6;
    C_3ad700_4 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cacb68.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cacb68) != 0) {
        data_1cacb70.m0 = &data_1b511e0;
        __cxa_guard_release(&data_1cacb68);
    }
    if (!x21_1 || !(x21_1->v13(&data_1cacb70) >> 0 & 1)) {
        x19_2 = 0;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        return x19_2;
    }
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_3 = m30;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->v6(&fr0);
        cw.on = false;
        x20_2 = fr0.m8;
        x19_2 = x0_4;
        if (x20_2) {
            x20_2->__release_shared();
        }
        return x19_2;
    }
    x0_14 = lib___cxa_allocate_exception(8);
    x0_14->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_14, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

namespace at_3adb50 {
struct C_3adb50;
struct C_3adb50_1;
struct C_3adb50_2;
struct C_3adb50_3;
struct C_3adb50_4;
struct C_3adb50_5;
struct C_3adb50_6;
struct C_3adb50_7;
struct C_3adb50 {
    bool f_3adb50(C_3adb50_5* x1);
    char _0[0x30];
    C_3adb50_2* m30;
};
struct C_3adb50_1 {
    void* m0;
};
struct C_3adb50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_3adb50_3 {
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
    virtual unsigned v13(void*);
};
struct C_3adb50_4 {
    C_3adb50_3* m0;
    Owner* m8;
};
struct C_3adb50_5 {
    C_3adb50_3* m0;
    Owner* m8;
};
struct C_3adb50_6 {
    unsigned char m0;
};
struct C_3adb50_7 {
    void* m0;
};
C_3adb50_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
extern char data_1b51300;
extern C_3adb50_6 data_1cab3a0;
extern __attribute__((aligned(8))) C_3adb50_7 data_1cab3a8;
bool C_3adb50::f_3adb50(C_3adb50_5* x1) {
    C_3adb50_1* x0_14;
    C_3adb50_2* x0_3;
    bool x0_4;
    bool x19_2;
    Owner* x20_2;
    C_3adb50_3* x21_1;
    Owner* x8_6;
    C_3adb50_4 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3a0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3a0) != 0) {
        data_1cab3a8.m0 = &data_1b51300;
        __cxa_guard_release(&data_1cab3a0);
    }
    if (!x21_1 || !(x21_1->v13(&data_1cab3a8) >> 0 & 1)) {
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        x19_2 = 1;
        return x19_2;
    }
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    x0_3 = m30;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->v6(&fr0);
        cw.on = false;
        x20_2 = fr0.m8;
        x19_2 = x0_4;
        if (x20_2) {
            x20_2->__release_shared();
        }
        return x19_2;
    }
    x0_14 = lib___cxa_allocate_exception(8);
    x0_14->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_14, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

}
// family 0x03a1570 _ZN3per9at_3a15708C_3a15708f_3a1570Ev
// family 0x03a2d80 _ZN3per9at_3a2d808C_3a2d808f_3a2d80Ev
// family 0x03a2fe0 _ZN3per9at_3a2fe08C_3a2fe08f_3a2fe0Ev
// family 0x03a6c60 _ZN3per9at_3a6c608C_3a6c608f_3a6c60Ev
// family 0x03a72e0 _ZN3per9at_3a72e08f_3a72e0EPNS0_10C_3a72e0_2Eh
// family 0x03aa180 _ZN3per9at_3aa1808C_3aa1808f_3aa180Ev
// family 0x03ad260 _ZN3per9at_3ad2608C_3ad2608f_3ad260EPNS0_10C_3ad260_2E
// family 0x03ad2c0 _ZN3per9at_3ad2c08C_3ad2c08f_3ad2c0Ev
// family 0x03ad700 _ZN3per9at_3ad7008C_3ad7008f_3ad700EPNS0_10C_3ad700_5E
// family 0x03adb50 _ZN3per9at_3adb508C_3adb508f_3adb50EPNS0_10C_3adb50_5E
