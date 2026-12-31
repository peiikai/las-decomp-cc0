// build: lto ../actor/angles.cpp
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
#include "actor/place_of.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_6068d0 {
struct C_6068d0;
struct C_6068d0_1;
struct C_6068d0_2;
struct C_6068d0_3;
struct C_6068d0 {
    void sub_0607570();
    void f_6068d0();
    char _0[0x80];
    C_6068d0_3* m80;
    char _88[0xf68];
    C_6068d0_2* mff0;
    char _ff8[0x618];
    V4 m1610;
    void* m1620;
    void* m1628;
};
struct C_6068d0_1 {
    V4 m0;
};
struct C_6068d0_2 {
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
struct C_6068d0_3 {
    void sub_0fb73c0(void*);
};
V4 sub_0d56b80();
float lib_atan2f(float, float) __asm__("atan2f");
__attribute__((used)) void C_6068d0::f_6068d0() {
    C_6068d0_1 fr0;
    C_6068d0_2* x0_1 = mff0;
    x0_1->v21(1);
    sub_0607570();
    V4 q0_1 = sub_0d56b80();
    m1610 = vMix(q0_1, vOne(-vGet(q0_1, 1)), 0, 4, 2, 3);
    void* x8_5 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1620 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1628 = x8_5;
    fr0.m0 = vFromAngles(0.0f, (float)((unsigned)(long)(atan2f(vGet(q0_1, 0), vGet(q0_1, 2)) * 2147483648.0f / 3.1415927410125732f) + 2147483647) * 1.462918119976564e-09f, 0.0f);
    C_6068d0_3* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb73c0(&fr0);
    }
}
}

namespace at_64c200 {
struct C_64c200;
struct C_64c200_1;
struct C_64c200 {
    V4 f_64c200();
    char _0[0x80];
    void* m80;
};
struct C_64c200_1 {
    V4 m0;
    V4 m10;
};
__attribute__((used)) V4 C_64c200::f_64c200() {
    void* x20_1 = m80;
    C_64c200_1* x8_2 = ((C_64c200_1*)&placeOf(x20_1));
    V4 q19_1 = *(V4*)&nn::util::Vector3f::ConstantUnitZ;
    V4 q22_1 = x8_2->m10;
    return vAdd(vUnit(vMix(vAnd(vTurn(q22_1, vTurn(q19_1, vMul(q22_1, vMake(-1.0f, -1.0f, -1.0f, 1.0f)))), vMakeU(0xffffffff, 0, 0xffffffff, 0)), vOne(0.0f), 0, 4, 2, 3)), vAdd(((C_64c200_1*)&placeOf(m80))->m0, vMake(0.0f, 1.0f, 0.0f, 0.0f)));
}
}

namespace at_6e0db0 {
struct C_6e0db0;
struct C_6e0db0_1;
struct C_6e0db0_2;
struct C_6e0db0_3;
struct C_6e0db0_4;
struct C_6e0db0 {
    unsigned f_6e0db0(C_6e0db0_3* x1, C_6e0db0_4* x2, float s0) noexcept;
    char _0[0x80];
    C_6e0db0_2* m80;
};
struct C_6e0db0_1 {
    V4 m0;
};
struct C_6e0db0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6e0db0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6e0db0_3 {
    V4 m0;
};
struct C_6e0db0_4 {
    V4 m0;
};
extern C_6e0db0_1 data_1cc6e10;
__attribute__((used)) unsigned C_6e0db0::f_6e0db0(C_6e0db0_3* x1, C_6e0db0_4* x2, float s0) noexcept {
    unsigned x0_1;
    C_6e0db0_1* x8_2;
    C_6e0db0_1* x8_4;
    C_6e0db0_2* x22_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x22_1);
    V4 q0_1 = x1->m0;
    V4 q1_2 = vSub(q0_1, x8_2->m0);
    V4 q1_3 = vMul(q1_2, q1_2);
    V4 q1_4 = vMix2(q1_3, q1_3, 0, 2);
    if (vGet(vPair2(q1_4, q1_4), 0) < s0 * s0) {
        x0_1 = 1;
    } else {
        C_6e0db0_2* x21_2 = m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                x21_2->sub_0fb63e0();
                q0_1 = x1->m0;
            }
            x8_4 = &x21_2->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        V4 q0_5 = vUnit(vMix(vSub(q0_1, x8_4->m0), vOne(0.0f), 0, 4, 2, 3));
        x0_1 = vGet(vDot(x2->m0, q0_5), 0) <= 0.0f;
    }
    return x0_1;
}
}

}
// family 0x06068d0 _ZN3per9at_6068d08C_6068d08f_6068d0Ev
// family 0x064c200 _ZN3per9at_64c2008C_64c2008f_64c200Ev
// family 0x06e0db0 _ZN3per9at_6e0db08C_6e0db08f_6e0db0EPNS0_10C_6e0db0_3EPNS0_10C_6e0db0_4Ef
