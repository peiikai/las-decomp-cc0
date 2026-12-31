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
namespace at_f326b0 {
struct C_f326b0_2;
struct C_f326b0_1;
struct C_f326b0;
struct C_f326b0_2 {
    void sub_0f33430();
};
struct C_f326b0_1 {
    void sub_0f33490();
};
struct C_f326b0 {
    void f_f326b0();
    char _0[0x70];
    unsigned char m70;
    char _71[0x2df];
    C_f326b0_1 m350;
    char _351[0x3a7];
    C_f326b0_2 m6f8;
};
void C_f326b0::f_f326b0() {
    m6f8.sub_0f33430();
    m350.sub_0f33490();
    m70 = 0;
}
}

namespace at_f32a20 {
struct C_f32a20_2;
struct C_f32a20;
struct C_f32a20_1;
struct C_f32a20_2 {
    void sub_0f32470(unsigned);
};
struct C_f32a20 {
    void f_f32a20();
    char _0[0x80];
    C_f32a20_2 m80;
    char _81[0x1ef];
    C_f32a20_1* m270;
};
struct C_f32a20_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f32a20::f_f32a20() {
    C_f32a20_1* x0_1 = m270;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f32470(2);
        return;
    }
}
}

namespace at_f32a80 {
struct C_f32a80;
struct C_f32a80_1;
struct C_f32a80_2;
struct C_f32a80 {
    void sub_0f33030();
    void f_f32a80();
    char _0[0x2a0];
    C_f32a80_1* m2a0;
    char _2a8[0x10];
    C_f32a80_2* m2b8;
};
struct C_f32a80_1 {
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
struct C_f32a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f32a80::f_f32a80() {
    sub_0f33030();
    m2a0->v4(1);
    m2b8->v4(0);
    m2a0->v24(1.0f);
}
}

namespace at_f32ae0 {
struct C_f32ae0_2;
struct C_f32ae0;
struct C_f32ae0_1;
struct C_f32ae0_2 {
    void sub_0f32470(unsigned);
};
struct C_f32ae0 {
    void f_f32ae0();
    char _0[0x80];
    C_f32ae0_2 m80;
    char _81[0x21f];
    C_f32ae0_1* m2a0;
};
struct C_f32ae0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f32ae0::f_f32ae0() {
    C_f32ae0_1* x0_1 = m2a0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f32470(3);
        return;
    }
}
}

namespace at_f32b40 {
struct C_f32b40_2;
struct C_f32b40;
struct C_f32b40_1;
struct C_f32b40_3;
struct C_f32b40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f32b40_3* v9();
    void sub_0f39d10();
};
struct C_f32b40 {
    void f_f32b40();
    char _0[0x410];
    C_f32b40_2 m410;
};
struct C_f32b40_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f32b40_3 {
    char _0[0x18];
    C_f32b40_1* m18;
};
void C_f32b40::f_f32b40() {
    C_f32b40_1* x8_3 = itself(m410).v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
    m410.sub_0f39d10();
}
}

namespace at_f32d40 {
struct C_f32d40_4;
struct C_f32d40;
struct C_f32d40_1;
struct C_f32d40_2;
struct C_f32d40_3;
struct C_f32d40_4 {
    float sub_0f39df0();
};
struct C_f32d40 {
    void f_f32d40();
    char _0[0x410];
    C_f32d40_4 m410;
};
struct C_f32d40_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_f32d40_2 {
    void sub_009d3b0();
};
struct C_f32d40_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba72c;
extern char data_1b50000;
extern C_f32d40_2 data_1ca1d70;
extern C_f32d40_3 data_1cab240;
void C_f32d40::f_f32d40() {
    C_f32d40_1 fr0;
    m410.sub_0f39df0();
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1ca1d70.sub_009d3b0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16ba72c;
    fr0.m8 = 12;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_f32e00 {
struct C_f32e00_2;
struct C_f32e00;
struct C_f32e00_1;
struct C_f32e00_3;
struct C_f32e00_2 {
    void sub_0f32470(unsigned);
};
struct C_f32e00 {
    void f_f32e00();
    char _0[0x80];
    C_f32e00_2 m80;
    char _81[0x45f];
    C_f32e00_1* m4e0;
    char _4e8[0x220];
    C_f32e00_3* m708;
    char _710[0x320];
    unsigned ma30;
};
struct C_f32e00_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f32e00_3 {
    char _0[0x38];
    unsigned m38;
};
void C_f32e00::f_f32e00() {
    C_f32e00_1* x0_1 = m4e0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (ma30 < m708->m38) {
            m80.sub_0f32470(5);
            return;
        }
        m80.sub_0f32470(6);
        return;
    }
}
}

namespace at_f32e80 {
struct C_f32e80_4;
struct C_f32e80;
struct C_f32e80_1;
struct C_f32e80_2;
struct C_f32e80_3;
struct C_f32e80_5;
struct C_f32e80_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f32e80_5* v9();
};
struct C_f32e80 {
    void f_f32e80();
    char _0[0x2a0];
    C_f32e80_2* m2a0;
    char _2a8[0x10];
    C_f32e80_3* m2b8;
    char _2c0[0x150];
    C_f32e80_4 m410;
};
struct C_f32e80_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f32e80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f32e80_3 {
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
struct C_f32e80_5 {
    char _0[0x18];
    C_f32e80_1* m18;
};
void C_f32e80::f_f32e80() {
    m2a0->v4(0);
    m2b8->v4(1);
    m2b8->v24(1.0f);
    C_f32e80_1* x8_9 = itself(m410).v9()->m18;
    x8_9->m58 = x8_9->m58 & 254;
}
}

namespace at_f32f00 {
struct C_f32f00_2;
struct C_f32f00;
struct C_f32f00_1;
struct C_f32f00_2 {
    void sub_0f32470(unsigned);
};
struct C_f32f00 {
    void f_f32f00();
    char _0[0x80];
    C_f32f00_2 m80;
    char _81[0x237];
    C_f32f00_1* m2b8;
};
struct C_f32f00_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f32f00::f_f32f00() {
    C_f32f00_1* x0_1 = m2b8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f32470(2);
        return;
    }
}
}

namespace at_f32f60 {
struct C_f32f60;
struct C_f32f60_1;
struct C_f32f60_2;
struct C_f32f60 {
    void f_f32f60();
    char _0[0x270];
    C_f32f60_1* m270;
    char _278[0x10];
    C_f32f60_2* m288;
};
struct C_f32f60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f32f60_2 {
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
void C_f32f60::f_f32f60() {
    m270->v4(0);
    m288->v4(1);
    m288->v24(1.0f);
}
}

namespace at_f32fc0 {
struct C_f32fc0_2;
struct C_f32fc0;
struct C_f32fc0_1;
struct C_f32fc0_2 {
    void sub_0f32470(unsigned);
};
struct C_f32fc0 {
    void f_f32fc0();
    char _0[0x80];
    C_f32fc0_2 m80;
    char _81[0x207];
    C_f32fc0_1* m288;
    char _290[0x460];
    void* m6f0;
};
struct C_f32fc0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f32fc0::f_f32fc0() {
    C_f32fc0_1* x0_1 = m288;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (m6f0) {
            m80.sub_0f32470(1);
            return;
        }
        m80.sub_0f32470(0);
        return;
    }
}
}

namespace at_f333b0 {
struct C_f333b0;
struct C_f333b0_1;
struct C_f333b0_2;
struct C_f333b0_3;
struct C_f333b0 {
    void f_f333b0();
    char _0[0x8];
    C_f333b0_1* m8;
    unsigned long m10;
};
struct C_f333b0_1 {
    C_f333b0_3* m0;
    C_f333b0_2* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_f333b0_2 {
    C_f333b0_3* m0;
};
struct C_f333b0_3 {
    char _0[0x8];
    C_f333b0_2* m8;
};
void C_f333b0::f_f333b0() {
    C_f333b0_1* x19_1 = m8;
    x19_1->m0->m8 = x19_1->m8;
    x19_1->m8->m0 = x19_1->m0;
    m10 = m10 - 1;
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_f33740 {
struct C_f33740;
struct C_f33740_1;
struct C_f33740_2;
struct C_f33740 {
    void f_f33740(C_f33740_2* x1);
    C_f33740* m0;
    C_f33740* m8;
    C_f33740_1* m10;
    Owner* m18;
    void* m20;
};
struct C_f33740_1 {
};
struct C_f33740_2 {
    C_f33740_1* m0;
    Owner* m8;
    void* m10;
};
C_f33740* lib_operator_new(unsigned long) __asm__("operator new");
void C_f33740::f_f33740(C_f33740_2* x1) {
    C_f33740* x0_2 = (C_f33740*)::operator new(40);
    x0_2->m0 = nullptr;
    x0_2->m10 = x1->m0;
    Owner* x8_2 = x1->m8;
    x0_2->m18 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x0_2->m20 = x1->m10;
    C_f33740* x8_5 = m0;
    x0_2->m0 = x8_5;
    x0_2->m8 = this;
    x8_5->m8 = x0_2;
    C_f33740_1* x8_7 = &(*(C_f33740_1*)((char*)m10 + 1));
    m0 = x0_2;
    m10 = x8_7;
}
}

namespace at_f34470 {
struct C_f34470;
struct C_f34470_1;
struct C_f34470_2;
struct C_f34470_3;
struct C_f34470_4;
struct C_f34470_5;
struct C_f34470_6;
struct C_f34470 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
    void* f_f34470(C_f34470_4* x1, C_f34470_5* x2);
    char _8[0x20];
    C_f34470_4* m28;
    char _30[0x48];
    void* m78;
    Owner* m80;
    void* m88;
};
struct C_f34470_1 {
    void* m0;
};
struct C_f34470_2 {
    unsigned char m0;
    char _1[0xff];
    unsigned long m100;
};
struct C_f34470_3 {
    void* m0;
    Owner* m8;
};
struct C_f34470_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f34470_6* v9();
};
struct C_f34470_5 {
    void* m0;
    void* m8;
};
struct C_f34470_6 {
    void* sub_11599f0(void*);
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_f34470_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void* C_f34470::f_f34470(C_f34470_4* x1, C_f34470_5* x2) {
    C_f34470_1* x0_16;
    void* x1_2;
    Owner* x20_2;
    Owner* x20_3;
    C_f34470_2* x21_2;
    void* x21_3;
    Owner* x22_1;
    unsigned long x2_2;
    void* x8_7;
    C_f34470_2 fr18;
    C_f34470_3 fr8;
    m28 = x1;
    (unsigned long)__builtin_memset(&fr18, 0, 264);
    x1_2 = x2->m0;
    auto v_15_ = x2->m8;
    x2_2 = (unsigned long)((!x1_2 ? 0 : v_15_));
    if (x2_2 >= 256) {
        x0_16 = lib___cxa_allocate_exception(16);
        {
        auto c4_ = [&]() INLINE {
            lib___cxa_free_exception(x0_16);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_16, &data_16e564e);
        c4.on = false;
        }
        x0_16->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_16, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x21_2 = &fr18;
        fr18.m100 = x2_2;
        if (x2_2 != 0) {
            (unsigned long)__builtin_memcpy(&fr18, x1_2, x2_2);
            x21_2 = (C_f34470_2*)((char*)x21_2 + fr18.m100);
        }
        x21_2->m0 = 0;
        x21_3 = x1->v9()->sub_11599f0(&fr18);
        put<8>(&fr8, this);
        x8_7 = fr8.m0;
        fr8.m0 = nullptr;
        x20_2 = fr8.m8;
        fr8.m8 = nullptr;
        if (x20_2) {
            x20_2->__add_shared();
        }
        m78 = x8_7;
        x22_1 = m80;
        m80 = x20_2;
        if (x22_1) {
            x22_1->__release_shared();
        }
        m88 = x21_3;
        if (x20_2) {
Lf34558:;
            x20_2->__release_shared();
        }
        x20_3 = fr8.m8;
        if (x20_3) {
            x20_3->__release_shared();
        }
        return v4();
    }
}
}

namespace at_f35210 {
struct C_f35210_1;
struct C_f35210_2;
struct C_f35210;
struct C_f35210_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f35210_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f35210 {
    void f_f35210();
    char _0[0xc0];
    C_f35210_1 mc0;
    char _c8[0x108];
    C_f35210_2 m1d0;
};
void C_f35210::f_f35210() {
    itself(mc0).v5();
    itself(m1d0).v5();
}
}

namespace at_f35250 {
struct C_f35250_3;
struct C_f35250_4;
struct C_f35250;
struct C_f35250_1;
struct C_f35250_2;
struct C_f35250_3 {
    void sub_0f54930();
};
struct C_f35250_4 {
    void sub_0f54930();
};
struct C_f35250 {
    void sub_0f352d0(unsigned);
    void f_f35250();
    char _0[0xa0];
    C_f35250_1* ma0;
    char _a8[0x10];
    C_f35250_2* mb8;
    C_f35250_3 mc0;
    char _c1[0x10f];
    C_f35250_4 m1d0;
    char _1d1[0x113];
    unsigned m2e4;
};
struct C_f35250_1 {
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
struct C_f35250_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f35250::f_f35250() {
    ma0->v4(1);
    mb8->v4(0);
    ma0->v24(1.0f);
    sub_0f352d0(0);
    mc0.sub_0f54930();
    m1d0.sub_0f54930();
    m2e4 = 0xffffffff;
}
}

namespace at_f353b0 {
struct C_f353b0;
struct C_f353b0_1;
struct C_f353b0_2;
struct C_f353b0 {
    void f_f353b0();
    char _0[0xa0];
    C_f353b0_1* ma0;
    char _a8[0x10];
    C_f353b0_2* mb8;
};
struct C_f353b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f353b0_2 {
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
void C_f353b0::f_f353b0() {
    ma0->v4(0);
    mb8->v4(1);
    mb8->v24(1.0f);
}
}

namespace at_f35410 {
struct C_f35410_0 {
    char _0[0x2e0];
    int m2e0;
    unsigned m2e4;
};
void sub_0f353b0(void*);
void sub_0f548a0(unsigned long);
void f_f35410(C_f35410_0* x0) {
    sub_0f548a0((long)x0->m2e0 * 272 + (unsigned long)x0 + 192);
    sub_0f353b0(x0);
    x0->m2e4 = (unsigned)x0->m2e0;
}
}

namespace at_f35450 {
struct C_f35450_0;
struct C_f35450_1;
struct C_f35450_6;
struct C_f35450_2;
struct C_f35450_3;
struct C_f35450_4;
struct C_f35450_5;
struct C_f35450_7;
struct C_f35450_0 {
    char _0[0x18];
    void* m18;
    unsigned m20;
};
struct C_f35450_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};
struct C_f35450_6 {
};
struct C_f35450_2 {
    void sub_0908e90(void*);
    void sub_0dd7a10(void*);
    void sub_0dd7af0() noexcept;
    char _0[0x58];
    C_f35450_6 m58;
    char _59[0x97];
};
struct C_f35450_3 {
    void sub_10aa460(void*, unsigned, unsigned);
    char _0[0x8];
    Owner* m8;
    char _10[0x10];
};
struct C_f35450_4 {
    void sub_10de6f0(void*);
};
struct C_f35450_5 {
    C_f35450_7* m0;
    char _8[0x8];
    unsigned m10;
};
struct C_f35450_7 {
    char _0[0x90];
    C_f35450_0* m90;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_f35450(unsigned long x0, unsigned p1, C_f35450_5* x2) {
    Owner* x19_2;
    void* x1_4;
    unsigned x2_1;
    unsigned x3_1;
    C_f35450_0* x8_4;
    C_f35450_1 fr118;
    C_f35450_2 fr28;
    C_f35450_3 fr8;
    fr118.m0 = nullptr;
    fr118.m18 = nullptr;
    fr118.m20 = nullptr;
    fr118.m8 = nullptr;
    fr118.m10 = nullptr;
    fr28.sub_0dd7a10(&fr118);
    {
    auto c01_ = [&]() INLINE {
        fr28.sub_0dd7af0();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr28.m58);
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr28.sub_0908e90(x2);
    (*(C_f35450_4**)((char*)((char*)x0 + (long)(int)p1 * 272) + 448))->sub_10de6f0(&fr118);
    x8_4 = x2->m0->m90;
    x1_4 = x8_4->m18;
    x3_1 = x2->m10;
    x2_1 = x8_4->m20;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    fr8.sub_10aa460(x1_4, x2_1, x3_1);
    c12.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr8.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    fr28.sub_0dd7af0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr28.m58);
}
}

namespace at_f35d50 {
struct C_f35d50;
struct C_f35d50_1;
struct C_f35d50_2;
struct C_f35d50 {
    void f_f35d50();
    char _0[0x100];
    C_f35d50_1* m100;
    char _108[0x10];
    C_f35d50_2* m118;
};
struct C_f35d50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f35d50_2 {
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
void C_f35d50::f_f35d50() {
    m100->v4(0);
    m118->v4(1);
    m118->v24(1.0f);
}
}

namespace at_f360f0 {
struct C_f360f0;
struct C_f360f0_1;
struct C_f360f0_2;
struct C_f360f0_3;
struct C_f360f0_4;
struct C_f360f0 {
    void f_f360f0();
    char _0[0xa0];
    C_f360f0_1* ma0;
    char _a8[0x10];
    C_f360f0_2* mb8;
    char _c0[0x10];
    C_f360f0_3* md0;
    char _d8[0x10];
    C_f360f0_4* me8;
};
struct C_f360f0_1 {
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
struct C_f360f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f360f0_3 {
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
struct C_f360f0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f360f0::f_f360f0() {
    ma0->v4(1);
    mb8->v4(0);
    md0->v4(1);
    me8->v4(0);
    ma0->v24(1.0f);
    md0->v24(1.0f);
}
}

namespace at_f36190 {
struct C_f36190;
struct C_f36190_1;
struct C_f36190_2;
struct C_f36190_3;
struct C_f36190_4;
struct C_f36190 {
    void f_f36190();
    char _0[0xa0];
    C_f36190_1* ma0;
    char _a8[0x10];
    C_f36190_2* mb8;
    char _c0[0x10];
    C_f36190_3* md0;
    char _d8[0x10];
    C_f36190_4* me8;
};
struct C_f36190_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f36190_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f36190_3 {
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
struct C_f36190_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f36190::f_f36190() {
    ma0->v4(0);
    mb8->v4(0);
    md0->v4(1);
    me8->v4(0);
    md0->v24(1.0f);
}
}

namespace at_f36210 {
struct C_f36210;
struct C_f36210_1;
struct C_f36210_2;
struct C_f36210_3;
struct C_f36210_4;
struct C_f36210 {
    void f_f36210();
    char _0[0xa0];
    C_f36210_1* ma0;
    char _a8[0x10];
    C_f36210_2* mb8;
    char _c0[0x10];
    C_f36210_3* md0;
    char _d8[0x10];
    C_f36210_4* me8;
};
struct C_f36210_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f36210_2 {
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
struct C_f36210_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f36210_4 {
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
void C_f36210::f_f36210() {
    ma0->v4(0);
    mb8->v4(1);
    md0->v4(0);
    me8->v4(1);
    mb8->v24(1.0f);
    me8->v24(1.0f);
}
}

namespace at_f36630 {
struct C_f36630;
struct C_f36630_1;
struct C_f36630_2;
struct C_f36630 {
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
    virtual void v15(float);
    void f_f36630();
    char _8[0x98];
    C_f36630_1* ma0;
    char _a8[0x10];
    C_f36630_2* mb8;
};
struct C_f36630_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_f36630_2 {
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
void C_f36630::f_f36630() {
    C_f36630_1* x0_1 = ma0;
    if (x0_1->m24 != 0) {
        float s8_1 = x0_1->m20;
        float s0_1 = (float)(x0_1->sub_114c910() & 65535);
        if (s8_1 == s0_1) {
            v15(s0_1);
            mb8->v4(1);
            mb8->v24(1.0f);
            return;
        }
        return;
    }
}
}

namespace at_f366e0 {
struct C_f366e0;
struct C_f366e0_1;
struct C_f366e0_2;
struct C_f366e0_3;
struct C_f366e0 {
    void f_f366e0();
    char _0[0xa0];
    C_f366e0_1* ma0;
    char _a8[0x10];
    C_f366e0_2* mb8;
    char _c0[0x10];
    C_f366e0_3* md0;
};
struct C_f366e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f366e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f366e0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f366e0::f_f366e0() {
    ma0->v4(0);
    mb8->v4(0);
    md0->v4(0);
}
}

namespace at_f36740 {
struct C_f36740;
struct C_f36740_1;
struct C_f36740 {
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
    void f_f36740();
    char _8[0xc8];
    C_f36740_1* md0;
};
struct C_f36740_1 {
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
void C_f36740::f_f36740() {
    v15();
    md0->v4(1);
    md0->v24(1.0f);
}
}

namespace at_f36790 {
struct C_f36790;
struct C_f36790_1;
struct C_f36790 {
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
    void f_f36790();
    char _8[0x98];
    C_f36790_1* ma0;
};
struct C_f36790_1 {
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
void C_f36790::f_f36790() {
    v15();
    ma0->v4(1);
    ma0->v24(1.0f);
}
}

namespace at_f36d70 {
struct C_f36d70;
struct C_f36d70_1;
struct C_f36d70 {
    void sub_0f36e70();
    void f_f36d70(C_f36d70_1* x1);
};
struct C_f36d70_1 {
    char _0[0x1e];
    unsigned char m1e;
    char _1f[0x1];
    unsigned short m20;
};
unsigned sub_0f88790(unsigned, unsigned);
void C_f36d70::f_f36d70(C_f36d70_1* x1) {
    unsigned x1_1 = x1->m20;
    if (sub_0f88790(x1->m1e, x1_1) >> 0 & 1) {
        sub_0f36e70();
        return;
    }
}
}

namespace at_f36db0 {
struct C_f36db0;
struct C_f36db0_1;
struct C_f36db0_2;
struct C_f36db0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f36db0_2* v9(unsigned);
    void f_f36db0(unsigned p1);
};
struct C_f36db0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f36db0_2 {
    char _0[0x18];
    C_f36db0_1* m18;
};
void C_f36db0::f_f36db0(unsigned p1) {
    unsigned long x1 = p1;
    C_f36db0_1* x8_3 = v9((unsigned)x1)->m18;
    x8_3->m58 = (unsigned)(x8_3->m58 & 0xfffffffffffffffeul | (unsigned)x1 >> 0 & 1);
}
}

namespace at_f36e30 {
struct C_f36e30;
struct C_f36e30_1;
struct C_f36e30_2;
struct C_f36e30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f36e30_2* v9(float);
    void f_f36e30(float s0);
};
struct C_f36e30_1 {
    char _0[0x48];
    float m48;
    float m4c;
    char _50[0x8];
    unsigned char m58;
};
struct C_f36e30_2 {
    char _0[0x18];
    C_f36e30_1* m18;
};
void C_f36e30::f_f36e30(float s0) {
    C_f36e30_1* x8_3 = v9(s0)->m18;
    unsigned x9_2 = x8_3->m58 | 16;
    x8_3->m48 = s0;
    x8_3->m4c = s0;
    x8_3->m58 = x9_2;
}
}

namespace at_f36e70 {
struct C_f36e70;
struct C_f36e70_1;
struct C_f36e70_2;
struct C_f36e70 {
    void f_f36e70();
    char _0[0xa0];
    C_f36e70_1* ma0;
    char _a8[0x10];
    C_f36e70_2* mb8;
};
struct C_f36e70_1 {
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
struct C_f36e70_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f36e70::f_f36e70() {
    mb8->v4(0);
    ma0->v4(1);
    ma0->v24(1.0f);
}
}

namespace at_f36f30 {
struct C_f36f30;
struct C_f36f30_1;
struct C_f36f30_2;
struct C_f36f30_3;
struct C_f36f30_4;
struct C_f36f30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f36f30_4* v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(void*, unsigned);
    virtual void v14(void*);
    void sub_0f36ed0();
    void f_f36f30(void* x1, unsigned p2);
    char _8[0x88];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    char _c0[0x4];
    unsigned char mc4;
    char _c5[0x7];
    unsigned char mcc;
};
struct C_f36f30_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f36f30_2 {
    void* m0;
    unsigned long m8;
};
struct C_f36f30_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f36f30_4 {
    char _0[0x18];
    C_f36f30_3* m18;
};
void sub_0e59900();
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
extern char data_16c2ee2;
extern char data_16d611d;
void C_f36f30::f_f36f30(void* x1, unsigned p2) {
    C_f36f30_1 fr18;
    C_f36f30_2 fr8;
    unsigned long x2 = p2;
    mcc = (unsigned)x2 & 1;
    v13(x1, (unsigned)x2);
    fr8.m0 = &data_16c2ee2;
    fr8.m8 = 2;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    void* x8_8 = fr18.m0;
    Owner* x9_1 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x21_1 = m98;
    m90 = x8_8;
    m98 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr8.m0 = &data_16d611d;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    void* x8_16 = fr18.m0;
    Owner* x9_4 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x21_3 = mb0;
    ma8 = x8_16;
    mb0 = x9_4;
    if (x21_3) {
        x21_3->__release_shared();
    }
    Owner* x21_4 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x21_4) {
        x21_4->__release_shared();
    }
    sub_0f36ed0();
    v14(x1);
    unsigned x20_2 = mc4;
    C_f36f30_3* x8_24 = v9()->m18;
    x8_24->m58 = x8_24->m58 & 254 | x20_2;
}
}

namespace at_f371c0 {
struct C_f371c0;
struct C_f371c0_1;
struct C_f371c0_2;
struct C_f371c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f371c0_2* v9(unsigned);
    void f_f371c0(unsigned p1);
    char _8[0xbc];
    unsigned char mc4;
};
struct C_f371c0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f371c0_2 {
    char _0[0x18];
    C_f371c0_1* m18;
};
void C_f371c0::f_f371c0(unsigned p1) {
    unsigned long x1 = p1;
    unsigned x19_1 = mc4 != 0 & (unsigned)x1;
    C_f371c0_1* x8_5 = v9((unsigned)x1)->m18;
    x8_5->m58 = x8_5->m58 & 254 | x19_1;
}
}

namespace at_f37210 {
struct C_f37210;
struct C_f37210_1;
struct C_f37210_2;
struct C_f37210 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f37210_2* v9();
    void f_f37210(V4 q0);
    char _8[0xc0];
    float mc8;
};
struct C_f37210_1 {
    char _0[0x30];
    float m30;
    float m34;
    unsigned m38;
    char _3c[0x1c];
    unsigned char m58;
};
struct C_f37210_2 {
    char _0[0x18];
    C_f37210_1* m18;
};
float lib_cosf(float) __asm__("cosf");
float lib_sinf(float) __asm__("sinf");
void C_f37210::f_f37210(V4 q0) {
    float s8_1 = (float)bits<unsigned>(mc8) * 1.462918119976564e-09f;
    float s10_1 = vGet(q0, 0) - sinf(s8_1) * 4.0f;
    float s8_2 = vGet(q0, 1) + cosf(s8_1) * 4.0f;
    C_f37210_1* x8_4 = v9()->m18;
    unsigned x9_2 = x8_4->m58 | 16;
    x8_4->m30 = s10_1;
    x8_4->m34 = s8_2;
    x8_4->m38 = 0;
    x8_4->m58 = x9_2;
}
}

namespace at_f37830 {
struct C_f37830;
struct C_f37830_1;
struct C_f37830_2;
struct C_f37830 {
    void sub_0f36c60();
    void f_f37830();
    char _0[0xd0];
    void* md0;
    Owner* md8;
    void* me0;
};
struct C_f37830_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f37830_2 {
    void* m0;
    unsigned long m8;
};
void sub_0e59900();
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
extern char data_16e54b8;
void C_f37830::f_f37830() {
    C_f37830_1 fr18;
    C_f37830_2 fr8;
    sub_0f36c60();
    fr8.m0 = &data_16e54b8;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    void* x8_5 = fr18.m0;
    Owner* x9_1 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = md8;
    md0 = x8_5;
    md8 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    me0 = fr18.m10;
    Owner* x19_2 = fr18.m8;
    fr18.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f37ce0 {
struct C_f37ce0;
struct C_f37ce0_1;
struct C_f37ce0 {
    void sub_0f36ed0();
    void f_f37ce0(C_f37ce0_1* x1);
    char _0[0xc4];
    unsigned char mc4;
    char _c5[0x3];
    unsigned mc8;
    unsigned char mcc;
};
struct C_f37ce0_1 {
    char _0[0x10];
    unsigned m10;
};
void C_f37ce0::f_f37ce0(C_f37ce0_1* x1) {
    unsigned x8_1 = mcc;
    mc4 = x8_1;
    if (x8_1 != 0) {
        sub_0f36ed0();
    }
    mc8 = x1->m10;
}
}

namespace at_f37e40 {
struct C_f37e40;
struct C_f37e40_1;
struct C_f37e40_2;
struct C_f37e40 {
    void sub_0f36c60();
    void f_f37e40();
    char _0[0xd0];
    void* md0;
    Owner* md8;
    void* me0;
    void* me8;
    Owner* mf0;
    void* mf8;
};
struct C_f37e40_1 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f37e40_2 {
    void* m0;
    unsigned long m8;
};
void sub_0e59900();
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
extern char data_16bf938;
extern char data_16ea8b1;
void C_f37e40::f_f37e40() {
    C_f37e40_1 fr18;
    C_f37e40_2 fr8;
    sub_0f36c60();
    fr18.sub_0e7ff40(this, &data_16bf938, 11);
    void* x8_1 = fr18.m0;
    Owner* x9_1 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = mf0;
    me8 = x8_1;
    mf0 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    mf8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16ea8b1;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    void* x8_9 = fr18.m0;
    Owner* x9_4 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_3 = md8;
    md0 = x8_9;
    md8 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    me0 = fr18.m10;
    Owner* x19_2 = fr18.m8;
    fr18.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f37fc0 {
struct C_f37fc0;
struct C_f37fc0_1;
struct C_f37fc0_2;
struct C_f37fc0_3;
struct C_f37fc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f37fc0_3* v9();
    void f_f37fc0(C_f37fc0_2* x1);
    char _8[0xbc];
    unsigned char mc4;
    char _c5[0x7];
    unsigned char mcc;
};
struct C_f37fc0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f37fc0_2 {
    char _0[0x1e];
    unsigned char m1e;
    char _1f[0x1];
    unsigned short m20;
};
struct C_f37fc0_3 {
    char _0[0x18];
    C_f37fc0_1* m18;
};
bool sub_0f88790(unsigned, unsigned);
void C_f37fc0::f_f37fc0(C_f37fc0_2* x1) {
    unsigned x20_1;
    unsigned x1_1 = x1->m20;
    if (sub_0f88790(x1->m1e, x1_1)) {
        x20_1 = mcc;
    } else {
        x20_1 = 0;
    }
    mc4 = x20_1;
    C_f37fc0_1* x8_4 = v9()->m18;
    x8_4->m58 = x8_4->m58 & 254 | x20_1;
}
}

namespace at_f38110 {
struct C_f38110;
struct C_f38110_1;
struct C_f38110_2;
struct C_f38110_3;
struct C_f38110 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f38110_3* v9();
    void sub_0f36e70();
    void sub_0f36ed0();
    void f_f38110(C_f38110_2* x1);
    char _8[0xbc];
    unsigned char mc4;
    char _c5[0x1];
    unsigned char mc6;
    char _c7[0x5];
    unsigned char mcc;
};
struct C_f38110_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f38110_2 {
    char _0[0x1e];
    unsigned char m1e;
    char _1f[0x1];
    unsigned short m20;
    unsigned char m22;
    char _23[0x1];
    unsigned short m24;
};
struct C_f38110_3 {
    char _0[0x18];
    C_f38110_1* m18;
};
unsigned sub_0f88790(unsigned, unsigned);
void C_f38110::f_f38110(C_f38110_2* x1) {
    unsigned long x1_1 = x1->m20;
    unsigned x0_1 = x1->m1e;
    unsigned x0_2 = sub_0f88790(x0_1, (unsigned)x1_1);
    unsigned x8_1 = mc6;
    unsigned x21_1 = x8_1 != 0;
    if (x8_1 == 0 && x0_2 >> 0 & 1) {
        x21_1 = mcc != 0;
    }
    mc4 = x21_1;
    C_f38110_1* x8_5 = v9()->m18;
    unsigned x9_1 = x8_5->m58;
    x8_5->m58 = x9_1 & 254 | x21_1;
    if (sub_0f88790(x1->m22, x1->m24) >> 0 & 1) {
        sub_0f36e70();
        return;
    }
    sub_0f36ed0();
}
}

namespace at_f38270 {
struct C_f38270_0;
struct C_f38270_1;
struct C_f38270_2;
struct C_f38270_3;
struct C_f38270_4;
struct C_f38270_5;
struct C_f38270_6;
struct C_f38270_0 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f38270_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f38270_2 {
    void* m0;
    unsigned long m8;
};
struct C_f38270_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f38270_6* v9();
    char _8[0x88];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
};
struct C_f38270_4 {
    void* m0;
};
struct C_f38270_5 {
    unsigned char m0;
};
struct C_f38270_6 {
    char _0[0x18];
    C_f38270_0* m18;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0e7ff40(void*, void*, void*, unsigned);
void sub_0ec04b0();
void sub_0ecc6e0(void*);
void sub_10db040(void*, void*, void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16bbf2e;
extern char data_16d2c60;
extern char data_16ea8b1;
extern char data_1b50000;
extern char data_1c971c0;
extern __attribute__((aligned(8))) C_f38270_4 data_1c972c8;
extern C_f38270_5 data_1cab1d8;
void f_f38270(C_f38270_3* x0) {
    void* x1_1;
    void* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x2_1;
    void* x8_10;
    void* x8_18;
    void* x8_26;
    C_f38270_0* x8_3;
    C_f38270_0* x8_32;
    Owner* x9_10;
    Owner* x9_4;
    Owner* x9_7;
    C_f38270_1 fr18;
    C_f38270_2 fr8;
    x8_3 = x0->v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_0ecc6e0(&data_1c971c0);
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, x0);
    x1_1 = fr18.m0;
    x2_1 = fr18.m8;
    sub_10db040(x20_1, x1_1, x2_1);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0e7ff40(&fr18, x0, &data_16bbf2e, 13);
    x8_10 = fr18.m0;
    x9_4 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = x0->mc8;
    x0->mc0 = x8_10;
    x0->mc8 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    x0->md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16d2c60;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)x0, (unsigned long)&fr8));
    x8_18 = fr18.m0;
    x9_7 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = x0->m98;
    x0->m90 = x8_18;
    x0->m98 = x9_7;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    x0->ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16ea8b1;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)x0, (unsigned long)&fr8));
    x8_26 = fr18.m0;
    x9_10 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_7 = x0->mb0;
    x0->ma8 = x8_26;
    x0->mb0 = x9_10;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    x0->mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    x8_32 = x0->v9()->m18;
    x8_32->m58 = x8_32->m58 | 1;
}
}

namespace at_f39380 {
struct C_f39380;
struct C_f39380_1;
struct C_f39380_2;
struct C_f39380 {
    void f_f39380();
    char _0[0xa0];
    C_f39380_1* ma0;
    char _a8[0x10];
    C_f39380_2* mb8;
};
struct C_f39380_1 {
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
struct C_f39380_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f39380::f_f39380() {
    ma0->v4(1);
    mb8->v4(0);
    ma0->v24(1.0f);
}
}

namespace at_f39d10 {
struct C_f39d10;
struct C_f39d10_1;
struct C_f39d10_2;
struct C_f39d10_3;
struct C_f39d10 {
    void f_f39d10();
    char _0[0xa0];
    C_f39d10_1* ma0;
    char _a8[0x10];
    C_f39d10_2* mb8;
    char _c0[0x10];
    C_f39d10_3* md0;
};
struct C_f39d10_1 {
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
struct C_f39d10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f39d10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f39d10::f_f39d10() {
    ma0->v4(1);
    mb8->v4(0);
    md0->v4(0);
    ma0->v24(1.0f);
}
}

namespace at_f39d80 {
struct C_f39d80;
struct C_f39d80_1;
struct C_f39d80_2;
struct C_f39d80_3;
struct C_f39d80 {
    void f_f39d80();
    char _0[0xa0];
    C_f39d80_1* ma0;
    char _a8[0x10];
    C_f39d80_2* mb8;
    char _c0[0x10];
    C_f39d80_3* md0;
};
struct C_f39d80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f39d80_2 {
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
struct C_f39d80_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f39d80::f_f39d80() {
    ma0->v4(0);
    mb8->v4(1);
    md0->v4(0);
    mb8->v24(1.0f);
}
}

namespace at_f39e60 {
struct C_f39e60;
struct C_f39e60_1;
struct C_f39e60_2;
struct C_f39e60_3;
struct C_f39e60_4;
struct C_f39e60_5;
struct C_f39e60 {
    void sub_10de6f0(void*);
    void f_f39e60(C_f39e60_4* x1);
    char _0[0x191];
    unsigned char m191;
};
struct C_f39e60_1 {
    char _0[0x18];
    void* m18;
    unsigned m20;
};
struct C_f39e60_2 {
    void sub_10aa460(void*, unsigned, unsigned);
    char _0[0x8];
    Owner* m8;
    char _10[0xf8];
};
struct C_f39e60_3 {
    void sub_0908e90(void*);
    void sub_0e6bda0(void*);
    void sub_0e6c230() noexcept;
    char _0[0xf0];
};
struct C_f39e60_4 {
    C_f39e60_5* m0;
    char _8[0x8];
    unsigned m10;
};
struct C_f39e60_5 {
    char _0[0x90];
    C_f39e60_1* m90;
};
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void C_f39e60::f_f39e60(C_f39e60_4* x1) {
    Owner* x19_2;
    void* x1_5;
    unsigned x2_2;
    unsigned x3_1;
    C_f39e60_1* x8_3;
    C_f39e60_2 frf8;
    C_f39e60_3 fr8;
    (unsigned long)__builtin_memset(&frf8, 0, 264);
    fr8.sub_0e6bda0(&frf8);
    {
    auto c4_ = [&]() INLINE {
        fr8.sub_0e6c230();
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr8.sub_0908e90(x1);
    m191 = 1;
    sub_10de6f0(&frf8);
    c4.on = false;
    }
    fr8.sub_0e6c230();
    x8_3 = x1->m0->m90;
    x3_1 = x1->m10;
    x1_5 = x8_3->m18;
    x2_2 = x8_3->m20;
    frf8.sub_10aa460(x1_5, x2_2, x3_1);
    x19_2 = frf8.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f3a360 {
struct C_f3a360;
struct C_f3a360_1;
struct C_f3a360_2;
struct C_f3a360_3;
struct C_f3a360 {
    void f_f3a360();
    char _0[0xa0];
    C_f3a360_1* ma0;
    char _a8[0x10];
    C_f3a360_3* mb8;
    char _c0[0x10];
    C_f3a360_2* md0;
    char _d8[0x30];
    unsigned m108;
};
struct C_f3a360_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
};
struct C_f3a360_2 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f3a360_3 {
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
void C_f3a360::f_f3a360() {
    unsigned x8_1 = m108;
    if (x8_1 != 2) {
        if (x8_1 != 0) {
            return;
        }
        C_f3a360_1* x0_3 = ma0;
        float s8_2 = x0_3->m20;
        float s0_2 = (float)(x0_3->sub_114c910() & 65535);
        if (s8_2 == s0_2) {
            C_f3a360_1* x0_5 = ma0;
            m108 = 1;
            x0_5->v4(0, s0_2);
            mb8->v4(1);
            mb8->v24(1.0f);
            return;
        }
        return;
    }
    C_f3a360_2* x0_1 = md0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m108 = 3;
    }
}
}

namespace at_f3ac00 {
struct C_f3ac00_2;
struct C_f3ac00;
struct C_f3ac00_1;
struct C_f3ac00_2 {
    void sub_0f3a990(unsigned);
};
struct C_f3ac00 {
    void f_f3ac00();
    char _0[0x90];
    C_f3ac00_2 m90;
    char _91[0x14f];
    C_f3ac00_1* m1e0;
};
struct C_f3ac00_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f3ac00::f_f3ac00() {
    C_f3ac00_1* x0_1 = m1e0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f3a990(2);
        return;
    }
}
}

namespace at_f3ac70 {
struct C_f3ac70_1;
struct C_f3ac70;
struct C_f3ac70_1 {
    void sub_0f3a990(unsigned);
};
struct C_f3ac70 {
    void f_f3ac70();
    char _0[0x90];
    C_f3ac70_1 m90;
    char _91[0x1b7];
    unsigned char m248;
};
void C_f3ac70::f_f3ac70() {
    if (m248 != 0) {
        m90.sub_0f3a990(3);
        return;
    }
}
}

namespace at_f3aca0 {
struct C_f3aca0_2;
struct C_f3aca0;
struct C_f3aca0_1;
struct C_f3aca0_2 {
    void sub_0f3a990(unsigned);
};
struct C_f3aca0 {
    void f_f3aca0();
    char _0[0x90];
    C_f3aca0_2 m90;
    char _91[0x17f];
    C_f3aca0_1* m210;
};
struct C_f3aca0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f3aca0::f_f3aca0() {
    C_f3aca0_1* x0_1 = m210;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f3a990(0);
        return;
    }
}
}

namespace at_f3ad00 {
struct C_f3ad00;
struct C_f3ad00_1;
struct C_f3ad00 {
    void sub_0f3ad50();
    void f_f3ad00();
    char _0[0x210];
    C_f3ad00_1* m210;
};
struct C_f3ad00_1 {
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
void C_f3ad00::f_f3ad00() {
    sub_0f3ad50();
    m210->v4(1);
    m210->v24(1.0f);
}
}

namespace at_f3ad50 {
struct C_f3ad50;
struct C_f3ad50_1;
struct C_f3ad50_2;
struct C_f3ad50_3;
struct C_f3ad50 {
    void f_f3ad50();
    char _0[0x1e0];
    C_f3ad50_1* m1e0;
    char _1e8[0x10];
    C_f3ad50_2* m1f8;
    char _200[0x10];
    C_f3ad50_3* m210;
};
struct C_f3ad50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3ad50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3ad50_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f3ad50::f_f3ad50() {
    m1e0->v4(0);
    m1f8->v4(0);
    m210->v4(0);
}
}

namespace at_f3adb0 {
struct C_f3adb0;
struct C_f3adb0_1;
struct C_f3adb0 {
    void sub_0f3ad50();
    void f_f3adb0();
    char _0[0x1f8];
    C_f3adb0_1* m1f8;
};
struct C_f3adb0_1 {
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
void C_f3adb0::f_f3adb0() {
    sub_0f3ad50();
    m1f8->v4(1);
    m1f8->v24(1.0f);
}
}

namespace at_f3ae00 {
struct C_f3ae00;
struct C_f3ae00_1;
struct C_f3ae00 {
    void sub_0f3ad50();
    void f_f3ae00();
    char _0[0x1e0];
    C_f3ae00_1* m1e0;
};
struct C_f3ae00_1 {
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
void C_f3ae00::f_f3ae00() {
    sub_0f3ad50();
    m1e0->v4(1);
    m1e0->v24(1.0f);
}
}

namespace at_f3bc60 {
struct C_f3bc60;
struct C_f3bc60_1;
struct C_f3bc60_2;
struct C_f3bc60_3;
struct C_f3bc60 {
    void f_f3bc60();
    char _0[0xd0];
    C_f3bc60_1* md0;
    char _d8[0x40];
    C_f3bc60_2* m118;
    char _120[0x10];
    C_f3bc60_3* m130;
};
struct C_f3bc60_1 {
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
    virtual void v24();
    virtual void v25(unsigned, float);
};
struct C_f3bc60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3bc60_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f3bc60::f_f3bc60() {
    m130->v4(0);
    m118->v4(0);
    md0->v4(1);
    md0->v25(0, 1.0f);
}
}

namespace at_f3bcd0 {
struct C_f3bcd0;
struct C_f3bcd0_1;
struct C_f3bcd0_2;
struct C_f3bcd0_3;
struct C_f3bcd0 {
    void f_f3bcd0();
    char _0[0xd0];
    C_f3bcd0_1* md0;
    char _d8[0x40];
    C_f3bcd0_2* m118;
    char _120[0x10];
    C_f3bcd0_3* m130;
};
struct C_f3bcd0_1 {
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
    virtual void v24();
    virtual void v25(unsigned, float);
};
struct C_f3bcd0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3bcd0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f3bcd0::f_f3bcd0() {
    m130->v4(0);
    m118->v4(0);
    md0->v4(1);
    md0->v25(0, -1.0f);
}
}

namespace at_f3be20 {
struct C_f3be20;
struct C_f3be20_1;
struct C_f3be20_2;
struct C_f3be20_3;
struct C_f3be20 {
    void f_f3be20();
    char _0[0xd0];
    C_f3be20_1* md0;
    char _d8[0x40];
    C_f3be20_2* m118;
    char _120[0x10];
    C_f3be20_3* m130;
};
struct C_f3be20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3be20_2 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};
struct C_f3be20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f3be20::f_f3be20() {
    md0->v4(0);
    m130->v4(0);
    m118->v4(1);
    m118->v29();
}
}

namespace at_f3c770 {
struct C_f3c770_3;
struct C_f3c770_2;
struct C_f3c770_1;
struct C_f3c770;
struct C_f3c770_3 {
    void sub_111f2b0();
    void* m0;
};
struct C_f3c770_2 {
    void sub_0f3c530();
};
struct C_f3c770_1 {
    void sub_0ea5bb0();
};
struct C_f3c770 {
    void sub_0e5ada0();
    void f_f3c770();
    void* m0;
    char _8[0x90];
    Owner* m98;
    char _a0[0x10];
    Owner* mb0;
    char _b8[0x10];
    Owner* mc8;
    char _d0[0x10];
    Owner* me0;
    char _e8[0x10];
    Owner* mf8;
    char _100[0x10];
    Owner* m110;
    char _118[0x10];
    Owner* m128;
    char _130[0x10];
    Owner* m140;
    char _148[0x10];
    Owner* m158;
    char _160[0x10];
    Owner* m170;
    char _178[0x10];
    Owner* m188;
    char _190[0x10];
    Owner* m1a0;
    char _1a8[0x10];
    Owner* m1b8;
    char _1c0[0x10];
    Owner* m1d0;
    char _1d8[0x10];
    Owner* m1e8;
    char _1f0[0x10];
    Owner* m200;
    char _208[0x10];
    Owner* m218;
    char _220[0x10];
    Owner* m230;
    char _238[0x8];
    C_f3c770_1 m240;
    char _241[0x3bff];
    C_f3c770_2 m3e40;
    char _3e41[0xc7];
    Owner* m3f08;
    char _3f10[0x10];
    Owner* m3f20;
    char _3f28[0x10];
    Owner* m3f38;
    char _3f40[0x10];
    void* m3f50;
    Owner* m3f58;
    C_f3c770_3 m3f60;
    char _3f68[0x10];
    Owner* m3f78;
    char _3f80[0x10];
    Owner* m3f90;
};
extern char data_1bda908;
extern char data_1c2d0c8;
void C_f3c770::f_f3c770() {
    m0 = &data_1c2d0c8;
    if (m3f50) {
        m3f50 = nullptr;
        Owner* x20_1 = m3f58;
        m3f58 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    m3f60.m0 = &data_1bda908;
    Owner* x21_1 = m3f90;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = m3f78;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m3f60.sub_111f2b0();
    Owner* x20_3 = m3f58;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m3f38;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m3f20;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m3f08;
    if (x20_6) {
        x20_6->__release_shared();
    }
    m3e40.sub_0f3c530();
    m240.sub_0ea5bb0();
    Owner* x20_7 = m230;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m218;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m200;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1e8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1d0;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1b8;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1a0;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m188;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m170;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m158;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m140;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m128;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m110;
    if (x20_19) {
        x20_19->__release_shared();
    }
    Owner* x20_20 = mf8;
    if (x20_20) {
        x20_20->__release_shared();
    }
    Owner* x20_21 = me0;
    if (x20_21) {
        x20_21->__release_shared();
    }
    Owner* x20_22 = mc8;
    if (x20_22) {
        x20_22->__release_shared();
    }
    Owner* x20_23 = mb0;
    if (x20_23) {
        x20_23->__release_shared();
    }
    Owner* x20_24 = m98;
    if (x20_24) {
        x20_24->__release_shared();
    }
    sub_0e5ada0();
}
}

namespace at_f3dfd0 {
struct C_f3dfd0;
struct C_f3dfd0_1;
struct C_f3dfd0_2;
struct C_f3dfd0_3;
struct C_f3dfd0_4;
struct C_f3dfd0 {
    void f_f3dfd0();
    char _0[0x118];
    C_f3dfd0_1* m118;
    char _120[0x10];
    C_f3dfd0_2* m130;
    char _138[0x10];
    C_f3dfd0_3* m148;
    char _150[0x10];
    C_f3dfd0_4* m160;
    char _168[0x3de1];
    unsigned char m3f49;
};
struct C_f3dfd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3dfd0_2 {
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
struct C_f3dfd0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3dfd0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f3dfd0::f_f3dfd0() {
    m118->v4(0);
    m130->v4(1);
    m148->v4(0);
    m160->v4(0);
    m130->v24(1.0f);
    m3f49 = 1;
}
}

namespace at_f3e060 {
struct C_f3e060;
struct C_f3e060_1;
struct C_f3e060_2;
struct C_f3e060_3;
struct C_f3e060_4;
struct C_f3e060 {
    void f_f3e060();
    char _0[0x118];
    C_f3e060_1* m118;
    char _120[0x10];
    C_f3e060_2* m130;
    char _138[0x10];
    C_f3e060_3* m148;
    char _150[0x10];
    C_f3e060_4* m160;
    char _168[0x3de1];
    unsigned char m3f49;
};
struct C_f3e060_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3e060_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3e060_3 {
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
struct C_f3e060_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f3e060::f_f3e060() {
    m118->v4(0);
    m130->v4(0);
    m148->v4(1);
    m160->v4(0);
    m148->v24(1.0f);
    m3f49 = 0;
}
}

namespace at_f3e0f0 {
struct C_f3e0f0;
struct C_f3e0f0_1;
struct C_f3e0f0_2;
struct C_f3e0f0_3;
struct C_f3e0f0_4;
struct C_f3e0f0 {
    void f_f3e0f0();
    char _0[0x118];
    C_f3e0f0_1* m118;
    char _120[0x10];
    C_f3e0f0_2* m130;
    char _138[0x10];
    C_f3e0f0_3* m148;
    char _150[0x10];
    C_f3e0f0_4* m160;
    char _168[0x3de1];
    unsigned char m3f49;
};
struct C_f3e0f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3e0f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3e0f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f3e0f0_4 {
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
void C_f3e0f0::f_f3e0f0() {
    m118->v4(0);
    m130->v4(0);
    m148->v4(0);
    m160->v4(1);
    m160->v24(1.0f);
    m3f49 = 0;
}
}

namespace at_f3f7b0 {
struct C_f3f7b0;
struct C_f3f7b0_1;
struct C_f3f7b0_2;
struct C_f3f7b0 {
    void sub_0905ad0(void*, void*);
    void f_f3f7b0(C_f3f7b0_2* x1);
    void* m0;
    void* m8;
    void* m10;
};
struct C_f3f7b0_1 {
    void sub_0f3fa40();
};
struct C_f3f7b0_2 {
    C_f3f7b0_1* m0;
    void* m8;
};
void C_f3f7b0::f_f3f7b0(C_f3f7b0_2* x1) {
    C_f3f7b0_1* x21_1 = x1->m0;
    x21_1->sub_0f3fa40();
    void* x2_1 = x1->m8;
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
    sub_0905ad0(x21_1, x2_1);
}
}

namespace at_f3fa40 {
struct C_f3fa40_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_f3fa40_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12domain_errorD1Ev __asm__("_ZNSt12domain_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12domain_error __asm__("_ZTVSt12domain_error");
extern char data_16c85fc;
extern char data_1b50f00;
void f_f3fa40(void* x0) {
    C_f3fa40_0* x0_2;
    if (x0) {
        return;
    }
    x0_2 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16c85fc);
    cw.on = false;
    x0_2->m0 = ((char*)&lib__ZTVSt12domain_error + 16);
    lib___cxa_throw(x0_2, &data_1b50f00, &lib__ZNSt12domain_errorD1Ev);
}
}

}
// family 0x0f326b0 _ZN3per9at_f326b08C_f326b08f_f326b0Ev
// family 0x0f32a20 _ZN3per9at_f32a208C_f32a208f_f32a20Ev
// family 0x0f32a80 _ZN3per9at_f32a808C_f32a808f_f32a80Ev
// family 0x0f32ae0 _ZN3per9at_f32ae08C_f32ae08f_f32ae0Ev
// family 0x0f32b40 _ZN3per9at_f32b408C_f32b408f_f32b40Ev
// family 0x0f32d40 _ZN3per9at_f32d408C_f32d408f_f32d40Ev
// family 0x0f32e00 _ZN3per9at_f32e008C_f32e008f_f32e00Ev
// family 0x0f32e80 _ZN3per9at_f32e808C_f32e808f_f32e80Ev
// family 0x0f32f00 _ZN3per9at_f32f008C_f32f008f_f32f00Ev
// family 0x0f32f60 _ZN3per9at_f32f608C_f32f608f_f32f60Ev
// family 0x0f32fc0 _ZN3per9at_f32fc08C_f32fc08f_f32fc0Ev
// family 0x0f333b0 _ZN3per9at_f333b08C_f333b08f_f333b0Ev
// family 0x0f33740 _ZN3per9at_f337408C_f337408f_f33740EPNS0_10C_f33740_2E
// family 0x0f34470 _ZN3per9at_f344708C_f344708f_f34470EPNS0_10C_f34470_4EPNS0_10C_f34470_5E
// family 0x0f35210 _ZN3per9at_f352108C_f352108f_f35210Ev
// family 0x0f35250 _ZN3per9at_f352508C_f352508f_f35250Ev
// family 0x0f353b0 _ZN3per9at_f353b08C_f353b08f_f353b0Ev
// family 0x0f35410 _ZN3per9at_f354108f_f35410EPNS0_10C_f35410_0E
// family 0x0f35450 _ZN3per9at_f354508f_f35450EmjPNS0_10C_f35450_5E
// family 0x0f35d50 _ZN3per9at_f35d508C_f35d508f_f35d50Ev
// family 0x0f360f0 _ZN3per9at_f360f08C_f360f08f_f360f0Ev
// family 0x0f36190 _ZN3per9at_f361908C_f361908f_f36190Ev
// family 0x0f36210 _ZN3per9at_f362108C_f362108f_f36210Ev
// family 0x0f36630 _ZN3per9at_f366308C_f366308f_f36630Ev
// family 0x0f366e0 _ZN3per9at_f366e08C_f366e08f_f366e0Ev
// family 0x0f36740 _ZN3per9at_f367408C_f367408f_f36740Ev
// family 0x0f36790 _ZN3per9at_f367908C_f367908f_f36790Ev
// family 0x0f36d70 _ZN3per9at_f36d708C_f36d708f_f36d70EPNS0_10C_f36d70_1E
// family 0x0f36db0 _ZN3per9at_f36db08C_f36db08f_f36db0Ej
// family 0x0f36e30 _ZN3per9at_f36e308C_f36e308f_f36e30Ef
// family 0x0f36e70 _ZN3per9at_f36e708C_f36e708f_f36e70Ev
// family 0x0f36f30 _ZN3per9at_f36f308C_f36f308f_f36f30EPvj
// family 0x0f371c0 _ZN3per9at_f371c08C_f371c08f_f371c0Ej
// family 0x0f37210 _ZN3per9at_f372108C_f372108f_f37210EDv4_f
// family 0x0f37830 _ZN3per9at_f378308C_f378308f_f37830Ev
// family 0x0f37ce0 _ZN3per9at_f37ce08C_f37ce08f_f37ce0EPNS0_10C_f37ce0_1E
// family 0x0f37e40 _ZN3per9at_f37e408C_f37e408f_f37e40Ev
// family 0x0f37fc0 _ZN3per9at_f37fc08C_f37fc08f_f37fc0EPNS0_10C_f37fc0_2E
// family 0x0f38110 _ZN3per9at_f381108C_f381108f_f38110EPNS0_10C_f38110_2E
// family 0x0f38270 _ZN3per9at_f382708f_f38270EPNS0_10C_f38270_3E
// family 0x0f39380 _ZN3per9at_f393808C_f393808f_f39380Ev
// family 0x0f39d10 _ZN3per9at_f39d108C_f39d108f_f39d10Ev
// family 0x0f39d80 _ZN3per9at_f39d808C_f39d808f_f39d80Ev
// family 0x0f39e60 _ZN3per9at_f39e608C_f39e608f_f39e60EPNS0_10C_f39e60_4E
// family 0x0f3a360 _ZN3per9at_f3a3608C_f3a3608f_f3a360Ev
// family 0x0f3ac00 _ZN3per9at_f3ac008C_f3ac008f_f3ac00Ev
// family 0x0f3ac70 _ZN3per9at_f3ac708C_f3ac708f_f3ac70Ev
// family 0x0f3aca0 _ZN3per9at_f3aca08C_f3aca08f_f3aca0Ev
// family 0x0f3ad00 _ZN3per9at_f3ad008C_f3ad008f_f3ad00Ev
// family 0x0f3ad50 _ZN3per9at_f3ad508C_f3ad508f_f3ad50Ev
// family 0x0f3adb0 _ZN3per9at_f3adb08C_f3adb08f_f3adb0Ev
// family 0x0f3ae00 _ZN3per9at_f3ae008C_f3ae008f_f3ae00Ev
// family 0x0f3bc60 _ZN3per9at_f3bc608C_f3bc608f_f3bc60Ev
// family 0x0f3bcd0 _ZN3per9at_f3bcd08C_f3bcd08f_f3bcd0Ev
// family 0x0f3be20 _ZN3per9at_f3be208C_f3be208f_f3be20Ev
// family 0x0f3c770 _ZN3per9at_f3c7708C_f3c7708f_f3c770Ev
// family 0x0f3dfd0 _ZN3per9at_f3dfd08C_f3dfd08f_f3dfd0Ev
// family 0x0f3e060 _ZN3per9at_f3e0608C_f3e0608f_f3e060Ev
// family 0x0f3e0f0 _ZN3per9at_f3e0f08C_f3e0f08f_f3e0f0Ev
// family 0x0f3f7b0 _ZN3per9at_f3f7b08C_f3f7b08f_f3f7b0EPNS0_10C_f3f7b0_2E
// family 0x0f3fa40 _ZN3per9at_f3fa408f_f3fa40EPv
