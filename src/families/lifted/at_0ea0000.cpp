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
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Finalize() noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_ea0ba0 {
struct C_ea0ba0_2;
struct C_ea0ba0;
struct C_ea0ba0_1;
struct C_ea0ba0_2 {
    void sub_0ea0820(unsigned);
};
struct C_ea0ba0 {
    void f_ea0ba0();
    char _0[0x80];
    C_ea0ba0_2 m80;
    char _81[0x17f];
    C_ea0ba0_1* m200;
};
struct C_ea0ba0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_ea0ba0::f_ea0ba0() {
    C_ea0ba0_1* x0_1 = m200;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0ea0820(2);
        return;
    }
}
}

namespace at_ea0c80 {
struct C_ea0c80_1;
struct C_ea0c80;
struct C_ea0c80_1 {
    void sub_0ea0820(unsigned);
};
struct C_ea0c80 {
    void f_ea0c80();
    char _0[0x80];
    C_ea0c80_1 m80;
    char _81[0x25f];
    unsigned char m2e0;
    unsigned char m2e1;
};
void C_ea0c80::f_ea0c80() {
    if (m2e1 != 0) {
        m80.sub_0ea0820(3);
        return;
    }
    if (m2e0 != 0) {
        m80.sub_0ea0820(4);
        return;
    }
}
}

namespace at_ea0ce0 {
struct C_ea0ce0_4;
struct C_ea0ce0;
struct C_ea0ce0_1;
struct C_ea0ce0_2;
struct C_ea0ce0_3;
struct C_ea0ce0_4 {
    void sub_0ea0820(unsigned);
};
struct C_ea0ce0 {
    void f_ea0ce0();
    char _0[0x80];
    C_ea0ce0_4 m80;
    char _81[0x1af];
    C_ea0ce0_1* m230;
    char _238[0x70];
    C_ea0ce0_2* m2a8;
    char _2b0[0x10];
    C_ea0ce0_3* m2c0;
};
struct C_ea0ce0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_ea0ce0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ea0ce0_3 {
    char _0[0x58];
    unsigned char m58;
};
void C_ea0ce0::f_ea0ce0() {
    C_ea0ce0_1* x0_1 = m230;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_ea0ce0_2* x8_2 = m2a8;
        x8_2->m58 = x8_2->m58 & 254;
        C_ea0ce0_3* x8_3 = m2c0;
        x8_3->m58 = x8_3->m58 & 254;
        m80.sub_0ea0820(0);
        return;
    }
}
}

namespace at_ea0d70 {
struct C_ea0d70_1;
struct C_ea0d70;
struct C_ea0d70_1 {
    void sub_0ea0820(unsigned);
};
struct C_ea0d70 {
    void sub_0ea0dd0();
    void f_ea0d70();
    char _0[0x80];
    C_ea0d70_1 m80;
    char _81[0x25f];
    unsigned char m2e0;
    unsigned char m2e1;
};
void C_ea0d70::f_ea0d70() {
    if (m2e1 != 0) {
        m80.sub_0ea0820(3);
        return;
    }
    if (m2e0 != 0) {
        return;
    }
    sub_0ea0dd0();
    m80.sub_0ea0820(2);
}
}

namespace at_ea0dd0 {
struct C_ea0dd0;
struct C_ea0dd0_1;
struct C_ea0dd0_2;
struct C_ea0dd0_3;
struct C_ea0dd0_4;
struct C_ea0dd0 {
    void f_ea0dd0();
    char _0[0x248];
    C_ea0dd0_1* m248;
    char _250[0x10];
    C_ea0dd0_2* m260;
};
struct TC_ea0dd0_1 {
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
    virtual void v25(unsigned, float);
};
struct C_ea0dd0_1 {
    C_ea0dd0_3* m0;
};
struct C_ea0dd0_2 {
    C_ea0dd0_4* m0;
};
struct C_ea0dd0_3 {
    char _0[0x20];
    void* m20;
};
struct C_ea0dd0_4 {
    char _0[0x20];
    void* m20;
};
void C_ea0dd0::f_ea0dd0() {
    C_ea0dd0_1* x0_1 = m248;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_ea0dd0_2* x0_2 = m260;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_ea0dd0_1* x0_3 = m248;
    void* x8_6 = x0_3->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 1);
    ((TC_ea0dd0_1*)m248)->v25(0, 1.0f);
}
}

namespace at_ea0e40 {
struct C_ea0e40;
struct C_ea0e40_1;
struct C_ea0e40_2;
struct C_ea0e40_3;
struct C_ea0e40_4;
struct C_ea0e40 {
    void f_ea0e40();
    char _0[0x248];
    C_ea0e40_1* m248;
    char _250[0x10];
    C_ea0e40_2* m260;
};
struct TC_ea0e40_1 {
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
    virtual void v25(unsigned, float);
};
struct C_ea0e40_1 {
    C_ea0e40_3* m0;
};
struct C_ea0e40_2 {
    C_ea0e40_4* m0;
};
struct C_ea0e40_3 {
    char _0[0x20];
    void* m20;
};
struct C_ea0e40_4 {
    char _0[0x20];
    void* m20;
};
void C_ea0e40::f_ea0e40() {
    C_ea0e40_1* x0_1 = m248;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_ea0e40_2* x0_2 = m260;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_ea0e40_1* x0_3 = m248;
    void* x8_6 = x0_3->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 1);
    ((TC_ea0e40_1*)m248)->v25(0, -1.0f);
}
}

namespace at_ea10d0 {
struct C_ea10d0_4;
struct C_ea10d0;
struct C_ea10d0_1;
struct C_ea10d0_2;
struct C_ea10d0_3;
struct C_ea10d0_4 {
    float sub_0ea0820(unsigned);
};
struct C_ea10d0 {
    void f_ea10d0();
    char _0[0x80];
    C_ea10d0_4 m80;
    char _81[0x260];
    unsigned char m2e1;
};
struct C_ea10d0_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_ea10d0_2 {
    void sub_009d3b0();
};
struct C_ea10d0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e89d4;
extern char data_1b50000;
extern C_ea10d0_2 data_1ca1d70;
extern C_ea10d0_3 data_1cab240;
void C_ea10d0::f_ea10d0() {
    C_ea10d0_1 fr0;
    m2e1 = 0;
    m80.sub_0ea0820(1);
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
    fr0.m0 = &data_16e89d4;
    fr0.m8 = 21;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_ea1fc0 {
struct C_ea1fc0_2;
struct C_ea1fc0_3;
struct C_ea1fc0;
struct C_ea1fc0_1;
struct C_ea1fc0_2 {
    void sub_0f39d80();
};
struct C_ea1fc0_3 {
    void sub_0f39d80();
};
struct C_ea1fc0 {
    void f_ea1fc0();
    char _0[0x230];
    unsigned m230;
    char _234[0x14];
    C_ea1fc0_1* m248;
    C_ea1fc0_2 m250;
    char _251[0xef];
    C_ea1fc0_3 m340;
    char _341[0xf0];
    unsigned char m431;
};
struct C_ea1fc0_1 {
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
    virtual void v24(float);
};
void C_ea1fc0::f_ea1fc0() {
    m248->v24(1.0f);
    m230 = 0xffffffff;
    m250.sub_0f39d80();
    m340.sub_0f39d80();
    m431 = 0;
}
}

namespace at_ea2130 {
struct C_ea2130_0 {
    char _0[0x431];
    unsigned char m431;
};
void sub_0f39d10(unsigned long);
void f_ea2130(C_ea2130_0* x0) {
    sub_0f39d10((unsigned long)x0->m431 * 240 + (unsigned long)x0 + 592);
}
}

namespace at_ea2390 {
struct C_ea2390 {
    void f_ea2390();
    char _0[0x230];
    unsigned m230;
    char _234[0x1fd];
    unsigned char m431;
};
void C_ea2390::f_ea2390() {
    m230 = m431;
}
}

namespace at_ea2d30 {
struct C_ea2d30;
struct C_ea2d30_1;
struct C_ea2d30_8;
struct C_ea2d30_2;
struct C_ea2d30_3;
struct C_ea2d30_4;
struct C_ea2d30_5;
struct C_ea2d30_6;
struct C_ea2d30_7;
struct C_ea2d30 {
    void f_ea2d30();
    void* m0;
    C_ea2d30_4* m8;
};
struct C_ea2d30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_ea2d30_8 {
    void sub_0e8a5e0(void*);
};
struct C_ea2d30_2 {
    virtual unsigned v0(void*);
    char _8[0x14a08];
    C_ea2d30_8 m14a10;
    char _14a11[0xf50];
    unsigned char m15961;
};
struct C_ea2d30_3 {
    void sub_0e8a650() noexcept;
};
struct C_ea2d30_4 {
    char _0[0x60];
    C_ea2d30_2* m60;
    C_ea2d30_3* m68;
};
struct C_ea2d30_5 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_ea2d30_1* m20;
    char _28[0x8];
};
struct C_ea2d30_6 {
    unsigned char m0;
};
struct C_ea2d30_7 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50908;
extern char data_1c28508;
extern C_ea2d30_6 data_1cadf68;
extern C_ea2d30_7 data_1cadf70;
void C_ea2d30::f_ea2d30() {
    C_ea2d30_1* x0_11p;
    unsigned x0_2;
    C_ea2d30_2* x19_1;
    C_ea2d30_3* x20_1;
    C_ea2d30_3* x21_1;
    void* x22_1;
    C_ea2d30_4* x8_1;
    C_ea2d30_5 fr0;
    x22_1 = m0;
    x8_1 = m8;
    x19_1 = x8_1->m60;
    x20_1 = x8_1->m68;
    if (!x20_1) {
        goto Lea2d64;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
Lea2d64:;
    if (!((unsigned long)__atomic_load_n(&data_1cadf68.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadf68) != 0) {
        goto n7;
    }
Lea2d74:;
    if (!x19_1) {
        goto Lea2e18;
    }
Lea2d78:;
    {
    auto c8_ = [&]() INLINE {
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    };
    Guard<decltype(c8_)> c8{c8_, true};
    x0_2 = x19_1->v0(&data_1cadf70);
    c8.on = false;
    }
    if (!(x0_2 >> 0 & 1)) {
        goto Lea2e18;
    }
n4:;
    if (!x20_1) {
        goto Lea2de0;
    }
n5:;
    ((Owner*)x20_1)->__add_shared();
    x21_1 = x20_1;
Lea2db0:;
    ((Owner*)x20_1)->__release_shared();
    goto Lea2e24;
Lea2de0:;
    x21_1 = nullptr;
    goto Lea2e24;
n7:;
    data_1cadf70.m0 = &data_1b50908;
    __cxa_guard_release(&data_1cadf68);
    if (x19_1) {
        goto Lea2d78;
    }
Lea2e18:;
    x21_1 = nullptr;
    x19_1 = nullptr;
    if (x20_1) {
        goto Lea2db0;
    }
Lea2e24:;
    x19_1->m15961 = 0;
    fr0.m0 = &data_1c28508;
    fr0.m8 = x22_1;
    fr0.m20 = (C_ea2d30_1*)&fr0;
    {
    auto c9_ = [&]() INLINE {
        C_ea2d30_1* x0_17e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_17e) {
            x0_17e->v4();
        } else {
            if (x0_17e) {
                x0_17e->v5();
            }
        }
        x21_1->sub_0e8a650();
    };
    Guard<decltype(c9_)> c9{c9_, true};
    x19_1->m14a10.sub_0e8a5e0(&fr0);
    c9.on = false;
    }
    x0_11p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_11p) {
        goto Lea2e90;
    }
n10:;
    if (!x0_11p) {
        goto Lea2e74;
    }
n11:;
    x0_11p->v5();
Lea2e74:;
    x21_1->sub_0e8a650();
    return;
Lea2e90:;
    x0_11p->v4();
    goto Lea2e74;
}
}

namespace at_ea2fb0 {
struct C_ea2fb0;
struct C_ea2fb0_3;
struct C_ea2fb0_1;
struct C_ea2fb0_2;
struct C_ea2fb0 {
    void f_ea2fb0(C_ea2fb0_2* x1);
    char _0[0x8];
    C_ea2fb0_1* m8;
};
struct C_ea2fb0_3 {
    void sub_0ea1d10(unsigned);
};
struct C_ea2fb0_1 {
    char _0[0x80];
    C_ea2fb0_3 m80;
};
struct C_ea2fb0_2 {
    unsigned m0;
};
void C_ea2fb0::f_ea2fb0(C_ea2fb0_2* x1) {
    unsigned x9_1 = x1->m0;
    C_ea2fb0_1* x8_1 = m8;
    if (x9_1 != 1) {
        if (x9_1 == 0) {
            x8_1->m80.sub_0ea1d10(3);
            return;
        }
        return;
    }
    x8_1->m80.sub_0ea1d10(2);
}
}

namespace at_ea35d0 {
struct C_ea35d0;
struct C_ea35d0_1;
struct C_ea35d0_2;
struct C_ea35d0 {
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
    void f_ea35d0();
    char _8[0x228];
    unsigned m230;
    char _234[0x1fd];
    unsigned char m431;
};
struct C_ea35d0_1 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_ea35d0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_ea35d0_1 data_1c971c0;
extern C_ea35d0_2 data_1cab1d8;
void C_ea35d0::f_ea35d0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(v12());
    m230 = m431;
}
}

namespace at_ea52b0 {
struct C_ea52b0_1;
struct C_ea52b0;
struct C_ea52b0_1 {
    void sub_0ea6190();
};
struct C_ea52b0 {
    void sub_0e5ada0();
    void f_ea52b0();
    void* m0;
    char _8[0x90];
    Owner* m98;
    char _a0[0x10];
    Owner* mb0;
    char _b8[0x10];
    Owner* mc8;
    char _d0[0x10];
    Owner* me0;
    char _e8[0x8];
    C_ea52b0_1 mf0;
};
extern char data_1c2f890;
void C_ea52b0::f_ea52b0() {
    m0 = &data_1c2f890;
    mf0.sub_0ea6190();
    Owner* x20_1 = me0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = mc8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = mb0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m98;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_0e5ada0();
}
}

namespace at_eaa500 {
struct C_eaa500_3;
struct C_eaa500;
struct C_eaa500_1;
struct C_eaa500_2;
struct C_eaa500_4;
struct C_eaa500_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_eaa500_4* v9();
    void sub_0f39380();
    void sub_0f393e0();
};
struct C_eaa500 {
    void sub_0eace10();
    void f_eaa500();
    char _0[0x6378];
    C_eaa500_3 m6378;
};
struct C_eaa500_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_eaa500_2 {
    unsigned char m0;
};
struct C_eaa500_4 {
    char _0[0x18];
    C_eaa500_1* m18;
};
extern C_eaa500_2 data_1cc13c8;
void C_eaa500::f_eaa500() {
    sub_0eace10();
    if (data_1cc13c8.m0 != 8) {
        m6378.sub_0f393e0();
        C_eaa500_1* x8_5 = itself(m6378).v9()->m18;
        x8_5->m58 = x8_5->m58 & 254;
        return;
    }
    m6378.sub_0f39380();
}
}

namespace at_eaa570 {
struct C_eaa570_2;
struct C_eaa570;
struct C_eaa570_1;
struct C_eaa570_2 {
    void sub_07f3380(unsigned);
};
struct C_eaa570 {
    void f_eaa570();
    char _0[0x80];
    C_eaa570_2 m80;
    char _81[0x2cf];
    C_eaa570_1* m350;
};
struct C_eaa570_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_eaa570::f_eaa570() {
    C_eaa570_1* x0_1 = m350;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_07f3380(3);
}
}

namespace at_eac670 {
struct C_eac670_2;
struct C_eac670;
struct C_eac670_1;
struct C_eac670_2 {
    void sub_07f3380(unsigned);
};
struct C_eac670 {
    void f_eac670();
    char _0[0x80];
    C_eac670_2 m80;
    char _81[0x317];
    C_eac670_1* m398;
};
struct C_eac670_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_eac670::f_eac670() {
    C_eac670_1* x0_1 = m398;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_07f3380(3);
        return;
    }
}
}

namespace at_eac6f0 {
struct C_eac6f0_2;
struct C_eac6f0;
struct C_eac6f0_1;
struct C_eac6f0_2 {
    void sub_07f3380(unsigned);
};
struct C_eac6f0 {
    void f_eac6f0();
    char _0[0x80];
    C_eac6f0_2 m80;
    char _81[0x2ff];
    C_eac6f0_1* m380;
};
struct C_eac6f0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_eac6f0::f_eac6f0() {
    C_eac6f0_1* x0_1 = m380;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_07f3380(6);
        return;
    }
}
}

namespace at_eac770 {
struct C_eac770_2;
struct C_eac770_1;
struct C_eac770;
struct C_eac770_2 {
    void sub_0ea9850(unsigned);
};
struct C_eac770_1 {
    void sub_07f3380(unsigned);
};
struct C_eac770 {
    void sub_0eaccf0();
    void f_eac770();
    char _0[0x80];
    C_eac770_1 m80;
    char _81[0x448f];
    C_eac770_2 m4510;
};
void C_eac770::f_eac770() {
    m4510.sub_0ea9850(4);
    sub_0eaccf0();
    m80.sub_07f3380(8);
}
}

namespace at_eac7c0 {
struct C_eac7c0_1;
struct C_eac7c0;
struct C_eac7c0_1 {
    void sub_07f3380(unsigned);
};
struct C_eac7c0 {
    void sub_0eaca70();
    void f_eac7c0();
    char _0[0x80];
    C_eac7c0_1 m80;
};
void C_eac7c0::f_eac7c0() {
    sub_0eaca70();
    m80.sub_07f3380(2);
}
}

namespace at_eaca70 {
struct C_eaca70;
struct C_eaca70_1;
struct C_eaca70_2;
struct C_eaca70 {
    void f_eaca70();
    char _0[0x3c8];
    C_eaca70_1* m3c8;
    char _3d0[0x10];
    C_eaca70_2* m3e0;
};
struct C_eaca70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eaca70_2 {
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
void C_eaca70::f_eaca70() {
    m3c8->v4(0);
    m3e0->v4(1);
    m3e0->v24(1.0f);
}
}

namespace at_eaccf0 {
struct C_eaccf0;
struct C_eaccf0_1;
struct C_eaccf0_2;
struct C_eaccf0 {
    void f_eaccf0();
    char _0[0x3c8];
    C_eaccf0_1* m3c8;
    char _3d0[0x10];
    C_eaccf0_2* m3e0;
};
struct C_eaccf0_1 {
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
struct C_eaccf0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_eaccf0::f_eaccf0() {
    m3e0->v4(0);
    m3c8->v4(1);
    m3c8->v24(1.0f);
}
}

namespace at_eacd50 {
struct C_eacd50;
struct C_eacd50_1;
struct C_eacd50_2;
struct C_eacd50 {
    void f_eacd50();
    char _0[0x380];
    C_eacd50_1* m380;
    char _388[0x10];
    C_eacd50_2* m398;
};
struct C_eacd50_1 {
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
struct C_eacd50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_eacd50::f_eacd50() {
    m380->v4(1);
    m398->v4(0);
    m380->v24(1.0f);
}
}

namespace at_eacdb0 {
struct C_eacdb0;
struct C_eacdb0_1;
struct C_eacdb0_2;
struct C_eacdb0 {
    void f_eacdb0();
    char _0[0x380];
    C_eacdb0_1* m380;
    char _388[0x10];
    C_eacdb0_2* m398;
};
struct C_eacdb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eacdb0_2 {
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
void C_eacdb0::f_eacdb0() {
    m380->v4(0);
    m398->v4(1);
    m398->v24(1.0f);
}
}

namespace at_eace10 {
struct C_eace10;
struct C_eace10_1;
struct C_eace10_2;
struct C_eace10 {
    void f_eace10();
    char _0[0x350];
    C_eace10_1* m350;
    char _358[0x10];
    C_eace10_2* m368;
};
struct C_eace10_1 {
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
struct C_eace10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_eace10::f_eace10() {
    m350->v4(1);
    m368->v4(0);
    m350->v24(1.0f);
}
}

namespace at_eadbb0 {
struct C_eadbb0;
struct C_eadbb0_1;
struct C_eadbb0 {
    void f_eadbb0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_eadbb0_1* m20;
};
struct C_eadbb0_1 {
    void sub_0eadb00();
};
extern char data_1c28688;
void C_eadbb0::f_eadbb0() {
    m0 = &data_1c28688;
    m20->sub_0eadb00();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_eae110 {
struct C_eae110_0;
struct C_eae110_1;
struct C_eae110_2;
struct C_eae110_3;
struct C_eae110_4;
struct C_eae110_0 {
    void sub_0f7d580(unsigned, unsigned, unsigned);
};
struct C_eae110_1 {
    void sub_0eadb00() noexcept;
};
struct C_eae110_2 {
    void sub_0ead920();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_eae110_0* m18;
    C_eae110_1* m20;
};
struct C_eae110_3 {
    void sub_0ecc6e0();
};
struct C_eae110_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c28688;
extern C_eae110_3 data_1c971c0;
extern C_eae110_4 data_1cab1d8;
void f_eae110(unsigned p0, unsigned p1, unsigned p2) {
    C_eae110_0* x0_2;
    C_eae110_1* x22_1;
    C_eae110_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c12_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        data_1c971c0.sub_0ecc6e0();
        c12.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_0ead920();
    x0_2 = fr8.m18;
    x22_1 = fr8.m20;
    if (x0_2) {
        if (x22_1) {
            ((Owner*)x22_1)->__add_shared();
        }
        {
        auto c11_ = [&]() INLINE {
            x22_1->sub_0eadb00();
            fr8.m0 = &data_1c28688;
            x22_1->sub_0eadb00();
            if (fr8.m10 == 0) {
                return;
            }
            fr8.m8->unlock();
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_2->sub_0f7d580(p0, p1, p2);
        c11.on = false;
        }
        x22_1->sub_0eadb00();
    }
    fr8.m0 = &data_1c28688;
    x22_1->sub_0eadb00();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_eae260 {
struct C_eae260_3;
struct C_eae260;
struct C_eae260_1;
struct C_eae260_2;
struct C_eae260_3 {
    void sub_0f431d0();
};
struct C_eae260 {
    void f_eae260();
    char _0[0x3f8];
    C_eae260_1* m3f8;
    char _400[0x10];
    C_eae260_2* m410;
    char _418[0x4068];
    C_eae260_3 m4480;
};
struct C_eae260_1 {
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
struct C_eae260_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_eae260::f_eae260() {
    m410->v4(0);
    m3f8->v4(1);
    m3f8->v24(1.0f);
    m4480.sub_0f431d0();
}
}

namespace at_eae2c0 {
struct C_eae2c0_3;
struct C_eae2c0;
struct C_eae2c0_1;
struct C_eae2c0_2;
struct C_eae2c0_3 {
    void sub_0f432f0();
};
struct C_eae2c0 {
    void f_eae2c0(unsigned p1);
    char _0[0x3f8];
    C_eae2c0_1* m3f8;
    char _400[0x10];
    C_eae2c0_2* m410;
    char _418[0x4068];
    C_eae2c0_3 m4480;
};
struct C_eae2c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eae2c0_2 {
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
void C_eae2c0::f_eae2c0(unsigned p1) {
    m3f8->v4(0);
    m410->v4(1);
    m410->v24(1.0f);
    if (p1 >> 0 & 1) {
        m4480.sub_0f432f0();
        return;
    }
}
}

namespace at_eae340 {
struct C_eae340;
struct C_eae340_1;
struct C_eae340_2;
struct C_eae340 {
    void f_eae340();
    char _0[0x350];
    C_eae340_1* m350;
    char _358[0x10];
    C_eae340_2* m368;
};
struct C_eae340_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_eae340_2 {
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
void C_eae340::f_eae340() {
    m350->v4(0);
    m368->v4(1);
    m368->v24(1.0f);
}
}

namespace at_eaeb50 {
struct C_eaeb50_7;
struct C_eaeb50_6;
struct C_eaeb50_5;
struct C_eaeb50_4;
struct C_eaeb50;
struct C_eaeb50_1;
struct C_eaeb50_2;
struct C_eaeb50_3;
struct C_eaeb50_7 {
    void sub_0e5e140();
};
struct C_eaeb50_6 {
    void sub_0e5deb0();
};
struct C_eaeb50_5 {
};
struct C_eaeb50_4 {
};
struct C_eaeb50 {
    void sub_0e59540();
    void f_eaeb50();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_eaeb50_4 m90;
    char _91[0x1f];
    C_eaeb50_3* mb0;
    char _b8[0x1b0];
    Owner* m268;
    char _270[0x10];
    Owner* m280;
    char _288[0x10];
    Owner* m298;
    char _2a0[0x10];
    Owner* m2b0;
    char _2b8[0x8];
    C_eaeb50_5 m2c0;
    char _2c1[0x167];
    C_eaeb50_6 m428;
    char _429[0x197];
    C_eaeb50_1* m5c0;
    C_eaeb50_7 m5c8;
};
struct C_eaeb50_1 {
    unsigned char m0;
};
struct C_eaeb50_2 {
    void sub_0e5deb0();
};
struct C_eaeb50_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c286a8;
void C_eaeb50::f_eaeb50() {
    m0 = &data_1c286a8;
    m5c8.sub_0e5e140();
    C_eaeb50_1* x20_1 = m5c0;
    m5c0 = nullptr;
    if (x20_1) {
        if (x20_1->m0 != 0) {
            ((nn::mem::StandardAllocator*)x20_1)->nn::mem::StandardAllocator::Finalize();
        }
        ::operator delete(x20_1);
    }
    C_eaeb50_2* at1 = (C_eaeb50_2*)&m2c0;
    m428.sub_0e5deb0();
    at1->sub_0e5deb0();
    Owner* x20_3 = m2b0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m298;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m280;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m268;
    if (x20_6) {
        x20_6->__release_shared();
    }
    C_eaeb50_3* x0_4p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    sub_0e59540();
}
}

namespace at_eaf570 {
struct C_eaf570_2;
struct C_eaf570_3;
struct C_eaf570;
struct C_eaf570_1;
struct C_eaf570_2 {
    void sub_0eaf840();
};
struct C_eaf570_3 {
    void sub_0f569c0();
};
struct C_eaf570 {
    void f_eaf570();
    char _0[0x80];
    C_eaf570_2 m80;
    char _81[0x547];
    C_eaf570_3 m5c8;
    char _5c9[0xf17];
    float m14e0;
};
struct C_eaf570_1 {
    float m0;
};
extern C_eaf570_1 data_1cc6e88;
void C_eaf570::f_eaf570() {
    m80.sub_0eaf840();
    m5c8.sub_0f569c0();
    float s0_1 = m14e0;
    if (s0_1 == 0.0f) {
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    m14e0 = s0_2;
    if (s0_2 < 0.0f) {
        m14e0 = 0;
    } else {
        return;
    }
}
}

namespace at_eaf5d0 {
struct C_eaf5d0_1;
struct C_eaf5d0;
struct C_eaf5d0_1 {
    void sub_0eaf610(unsigned);
};
struct C_eaf5d0 {
    void sub_0eaf650();
    void f_eaf5d0();
    char _0[0x80];
    C_eaf5d0_1 m80;
};
void C_eaf5d0::f_eaf5d0() {
    m80.sub_0eaf610(1);
    sub_0eaf650();
}
}

namespace at_eaf910 {
struct C_eaf910_2;
struct C_eaf910;
struct C_eaf910_1;
struct C_eaf910_2 {
    void sub_0eaf610(unsigned);
};
struct C_eaf910 {
    void f_eaf910();
    char _0[0x80];
    C_eaf910_2 m80;
    char _81[0x1ef];
    C_eaf910_1* m270;
    char _278[0x126c];
    unsigned short m14e4;
};
struct C_eaf910_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_eaf910::f_eaf910() {
    C_eaf910_1* x0_1 = m270;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m14e4 = 0;
        m80.sub_0eaf610(2);
        return;
    }
}
}

namespace at_eaff50 {
struct C_eaff50_0;
struct C_eaff50_1;
struct C_eaff50_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_eaff50_1 {
    char _0[0x590];
    unsigned char m590;
    char _591[0xf54];
    unsigned char m14e5;
};
void f_eaff50(C_eaff50_1* x0) {
    C_eaff50_0* x0_1 = *(C_eaff50_0**)((char*)((unsigned long)x0->m590 * 360 + (unsigned long)x0) + 936);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        x0->m14e5 = 1;
    }
}
}

namespace at_eaffe0 {
struct C_eaffe0;
struct C_eaffe0_1;
struct C_eaffe0 {
    void sub_0eb0360(void*);
    void f_eaffe0() noexcept;
};
struct C_eaffe0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16e87f1;
void C_eaffe0::f_eaffe0() noexcept {
    C_eaffe0_1 fr0;
    fr0.m0 = &data_16e87f1;
    fr0.m8 = 4;
    sub_0eb0360(&fr0);
}
}

}
// family 0x0ea0ba0 _ZN3per9at_ea0ba08C_ea0ba08f_ea0ba0Ev
// family 0x0ea0c80 _ZN3per9at_ea0c808C_ea0c808f_ea0c80Ev
// family 0x0ea0ce0 _ZN3per9at_ea0ce08C_ea0ce08f_ea0ce0Ev
// family 0x0ea0d70 _ZN3per9at_ea0d708C_ea0d708f_ea0d70Ev
// family 0x0ea0dd0 _ZN3per9at_ea0dd08C_ea0dd08f_ea0dd0Ev
// family 0x0ea0e40 _ZN3per9at_ea0e408C_ea0e408f_ea0e40Ev
// family 0x0ea10d0 _ZN3per9at_ea10d08C_ea10d08f_ea10d0Ev
// family 0x0ea1fc0 _ZN3per9at_ea1fc08C_ea1fc08f_ea1fc0Ev
// family 0x0ea2130 _ZN3per9at_ea21308f_ea2130EPNS0_10C_ea2130_0E
// family 0x0ea2390 _ZN3per9at_ea23908C_ea23908f_ea2390Ev
// family 0x0ea2d30 _ZN3per9at_ea2d308C_ea2d308f_ea2d30Ev
// family 0x0ea2fb0 _ZN3per9at_ea2fb08C_ea2fb08f_ea2fb0EPNS0_10C_ea2fb0_2E
// family 0x0ea35d0 _ZN3per9at_ea35d08C_ea35d08f_ea35d0Ev
// family 0x0ea52b0 _ZN3per9at_ea52b08C_ea52b08f_ea52b0Ev
// family 0x0eaa500 _ZN3per9at_eaa5008C_eaa5008f_eaa500Ev
// family 0x0eaa570 _ZN3per9at_eaa5708C_eaa5708f_eaa570Ev
// family 0x0eac670 _ZN3per9at_eac6708C_eac6708f_eac670Ev
// family 0x0eac6f0 _ZN3per9at_eac6f08C_eac6f08f_eac6f0Ev
// family 0x0eac770 _ZN3per9at_eac7708C_eac7708f_eac770Ev
// family 0x0eac7c0 _ZN3per9at_eac7c08C_eac7c08f_eac7c0Ev
// family 0x0eaca70 _ZN3per9at_eaca708C_eaca708f_eaca70Ev
// family 0x0eaccf0 _ZN3per9at_eaccf08C_eaccf08f_eaccf0Ev
// family 0x0eacd50 _ZN3per9at_eacd508C_eacd508f_eacd50Ev
// family 0x0eacdb0 _ZN3per9at_eacdb08C_eacdb08f_eacdb0Ev
// family 0x0eace10 _ZN3per9at_eace108C_eace108f_eace10Ev
// family 0x0eadbb0 _ZN3per9at_eadbb08C_eadbb08f_eadbb0Ev
// family 0x0eae110 _ZN3per9at_eae1108f_eae110Ejjj
// family 0x0eae260 _ZN3per9at_eae2608C_eae2608f_eae260Ev
// family 0x0eae2c0 _ZN3per9at_eae2c08C_eae2c08f_eae2c0Ej
// family 0x0eae340 _ZN3per9at_eae3408C_eae3408f_eae340Ev
// family 0x0eaeb50 _ZN3per9at_eaeb508C_eaeb508f_eaeb50Ev
// family 0x0eaf570 _ZN3per9at_eaf5708C_eaf5708f_eaf570Ev
// family 0x0eaf5d0 _ZN3per9at_eaf5d08C_eaf5d08f_eaf5d0Ev
// family 0x0eaf910 _ZN3per9at_eaf9108C_eaf9108f_eaf910Ev
// family 0x0eaff50 _ZN3per9at_eaff508f_eaff50EPNS0_10C_eaff50_1E
// family 0x0eaffe0 _ZN3per9at_eaffe08C_eaffe08f_eaffe0Ev
