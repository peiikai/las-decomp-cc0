// build: lto ../actor/angles.cpp ../actor/held.cpp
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
#include "actor/angle_calls.h"
#include "actor/length.h"
#include "actor/held.h"
#include "actor/place_of.h"

namespace per {
namespace at_a1b5c0 {
struct C_a1b5c0_0;
struct C_a1b5c0_1;
struct C_a1b5c0_2;
struct C_a1b5c0_3;
struct C_a1b5c0_0 {
    char _0[0x80];
    void* m80;
    char _88[0x278];
    V4 m300;
    char _310[0x4];
    unsigned char m314;
};
struct C_a1b5c0_1 {
    C_a1b5c0_0* sub_00a5c70(void*, void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_a1b5c0_2 {
    void sub_009d3b0();
};
struct C_a1b5c0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16de29f;
extern char data_1b50000;
extern C_a1b5c0_2 data_1ca1d70;
extern C_a1b5c0_3 data_1cab240;
__attribute__((used)) void* f_a1b5c0(C_a1b5c0_0* x0, unsigned p1) {
    V4 q0_1;
    V4 q0_3;
    C_a1b5c0_0* x19_2;
    unsigned x8_2;
    C_a1b5c0_1 fr0;
    q0_1 = x0->m300;
    if ((p1 | 2) == 2) {
        q0_3 = vMix(vMix(q0_1, vOne(-vGet(q0_1, 2)), 0, 1, 4, 3), vOne(0.0f), 0, 1, 2, 4);
    } else {
        q0_3 = vMix(q0_1, vOne(-vGet(q0_1, 0)), 4, 1, 2, 3);
    }
    x8_2 = x0->m314;
    x0->m300 = q0_3;
    if (x8_2 != 0) {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1)) {
            x19_2 = x0;
            x0 = x19_2;
            if (__cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c3_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c3_)> c3{c3_, true};
                data_1ca1d70.sub_009d3b0();
                c3.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
                x0 = x19_2;
            }
        }
        fr0.m0 = &data_16de29f;
        fr0.m8 = 19;
        x0 = fr0.sub_00a5c70(((void*)&placeOf(x0->m80)), nullptr, 1.0f, 1.0f);
    }
    return x0;
}
}

namespace at_a494d0 {
struct C_a494d0;
struct C_a494d0_1;
struct C_a494d0_2;
struct C_a494d0_3;
struct C_a494d0_4;
struct C_a494d0_5;
struct C_a494d0 {
    void f_a494d0();
    char _0[0x80];
    C_a494d0_5* m80;
    char _88[0x25c];
    unsigned m2e4;
};
struct C_a494d0_1 {
    V4 m0;
};
struct C_a494d0_2 {
    char _0[0x4b8];
    C_a494d0_3* m4b8;
    Owner* m4c0;
};
struct C_a494d0_3 {
    char _0[0x80];
    C_a494d0_4* m80;
};
struct C_a494d0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a494d0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a494d0_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a494d0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
float sub_107b920(V4);
extern C_a494d0_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
__attribute__((used)) void C_a494d0::f_a494d0() {
    C_a494d0_1* x22_2;
    C_a494d0_1* x8_6;
    C_a494d0_2* x20_1 = (C_a494d0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    HeldPlayer held = heldPlayer(x20_1);
    C_a494d0_3* x21_2 = (C_a494d0_3*)held.mObject;
    Owner* x20_2 = (Owner*)held.mOwner;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        C_a494d0_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x22_2 = &x21_3->mb0;
        } else {
            x22_2 = &data_1cc6e10;
        }
        C_a494d0_5* x21_4 = m80;
        if (!x21_4) {
            x8_6 = &data_1cc6e10;
        } else {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
            }
            x8_6 = &x21_4->mb0;
        }
        V4 q0_3 = vMix(vSub(x22_2->m0, x8_6->m0), vOne(0.0f), 0, 4, 2, 3);
        V4 q0_71 = vUnit(q0_3);
        if (vGet(vDot(q0_3, q0_3), 0) != 0.0f) {
            m2e4 = (unsigned)(long)(sub_107b920(q0_71) * 2147483648.0f / 3.1415927410125732f) + 268435456 & 0xe0000000;
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_a9c6b0 {
struct C_a9c6b0;
struct C_a9c6b0_1;
struct C_a9c6b0_2;
struct C_a9c6b0_3;
struct C_a9c6b0_4;
struct C_a9c6b0 {
    void sub_001de40() noexcept;
    void f_a9c6b0() noexcept;
    char _0[0x2a8];
    void* m2a8;
    C_a9c6b0_2* m2b0;
    unsigned m2b8;
};
struct C_a9c6b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_a9c6b0_2 {
    void sub_0a9cf20() noexcept;
};
struct C_a9c6b0_3 {
    char _0[0x4b8];
    C_a9c6b0_4* m4b8;
    Owner* m4c0;
};
struct C_a9c6b0_4 {
    char _0[0x1d30];
    C_a9c6b0_1* m1d30;
};
void sub_0007370();
void sub_001bcf0();
void sub_0a9cf20(void*) noexcept;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
__attribute__((used)) void C_a9c6b0::f_a9c6b0() noexcept {
    C_a9c6b0_1* x0_1;
    C_a9c6b0_2* x0_2;
    unsigned x1_1;
    C_a9c6b0_3* x20_1;
    Owner* x20_2;
    C_a9c6b0_4* x8_3;
    if (m2b8 != 0) {
        x20_1 = (C_a9c6b0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        HeldPlayer held = heldPlayer(x20_1);
        x8_3 = (C_a9c6b0_4*)held.mObject;
        x20_2 = (Owner*)held.mOwner;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x8_3) {
            x0_1 = x8_3->m1d30;
            x1_1 = m2b8;
            auto cw_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v5(x1_1);
            cw.on = false;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x0_2 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    x0_2->sub_0a9cf20();
    sub_0a9cf20(nullptr);
    sub_001de40();
}
}

namespace at_a9fac0 {
struct C_a9fac0;
struct C_a9fac0_1;
struct C_a9fac0 {
    void sub_0cc8740();
    void f_a9fac0();
    char _0[0x2f8];
    C_a9fac0_1* m2f8;
};
struct C_a9fac0_1 {
    void sub_0fb6b70();
    char _0[0x90];
    V4 m90;
};
__attribute__((used)) LOCAL void C_a9fac0::f_a9fac0() {
    C_a9fac0_1* x0_1 = m2f8;
    x0_1->m90 = vFromAngles(3.1415927410125732f, 0.0f, 0.0f);
    x0_1->sub_0fb6b70();
    sub_0cc8740();
}
}

}
// family 0x0a1b5c0 _ZN3per9at_a1b5c08f_a1b5c0EPNS0_10C_a1b5c0_0Ej
// family 0x0a494d0 _ZN3per9at_a494d08C_a494d08f_a494d0Ev
// family 0x0a9c6b0 _ZN3per9at_a9c6b08C_a9c6b08f_a9c6b0Ev
// family 0x0a9fac0 _ZN3per9at_a9fac08C_a9fac08f_a9fac0Ev
