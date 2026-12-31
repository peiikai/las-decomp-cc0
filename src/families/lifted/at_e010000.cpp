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
#include "actor/vec_set.h"
#include "actor/place_of.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_10ce60 {
struct C_10ce60_0 {
    unsigned long m0;
    unsigned long m8;
    unsigned long m10;
};
__attribute__((used)) V4 f_10ce60(unsigned p0) {
    C_10ce60_0 fr8;
    fr8.m0 = 0x4000000000000000ul;
    fr8.m8 = 0xc00000007ffffffful;
    fr8.m10 = 0x7fffffff00000000ul;
    return vFromAngles(0.0f, (float)bits<unsigned>(*(float*)((char*)&fr8 + ((long)(int)p0 << 2))) * 1.462918119976564e-09f, 0.0f);
}
}

namespace at_173630 {
struct C_173630_0 {
    V4 m0;
};
__attribute__((used)) V4 f_173630(void* x0, unsigned p1) {
    V4 q1_3 = vOne(0.0f);
    return vAdd(vMix(vMix(vMix(vOne((float)(int)(!((int)p1 < 0) ? 1 : -1) * 0.5f), vOne(1.5f), 0, 4, 2, 3), q1_3, 0, 1, 4, 3), q1_3, 0, 1, 2, 4), ((C_173630_0*)&placeOf(x0))->m0);
}
}

namespace at_183820 {
struct C_183820;
struct C_183820_1;
struct C_183820_2;
struct C_183820_3;
struct C_183820_4;
struct C_183820_5;
struct C_183820 {
    ELSEWHERE void b_183820();
    void f_183820();
    char _0[0x1400];
    C_183820_3* m1400;
    char _1408[0x280];
    C_183820_5* m1688;
    void* m1690;
    char _1698[0xc];
    unsigned m16a4;
};
struct C_183820_1 {
    void* m0;
    unsigned long m8;
};
struct C_183820_2 {
    void* m0;
    unsigned long m8;
};
struct C_183820_3 {
    char _0[0x58];
    C_183820_4* m58;
};
struct C_183820_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_183820_5 {
    void sub_07c6380(void*, void*);
};
extern char data_16dc7b9;
extern char data_16de584;
void C_183820::b_183820() {
    C_183820_1 fr10;
    C_183820_2 fr0;
    C_183820_3* x8_1 = m1400;
    fr0.m0 = &data_16de584;
    fr0.m8 = 9;
    C_183820_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m16a4 = 0;
}
__attribute__((used)) void C_183820::f_183820() {
    b_183820();
    m1688->sub_07c6380(m1690, &nn::util::Vector3f::ConstantZero);
}
}

namespace at_19e9c0 {
struct C_19e9c0;
struct C_19e9c0_1;
struct C_19e9c0_2;
struct C_19e9c0_3;
struct C_19e9c0 {
    V4 f_19e9c0(C_19e9c0_2* x1);
    char _0[0x1620];
    float m1620;
};
struct C_19e9c0_1 {
    V4 m0;
};
struct C_19e9c0_2 {
    C_19e9c0_3* m0;
};
struct C_19e9c0_3 {
    char _0[0x80];
    void* m80;
};
__attribute__((used)) V4 C_19e9c0::f_19e9c0(C_19e9c0_2* x1) {
    C_19e9c0_1* x8_3 = (C_19e9c0_1*)&placeOf(x1->m0->m80);
    V4 q0_2 = vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1620);
    return vAdd(x8_3->m0, q0_2);
}
}

namespace at_1d8990 {
struct C_1d8990;
struct C_1d8990_1;
struct C_1d8990_2;
struct C_1d8990_3;
struct C_1d8990_4;
struct C_1d8990_5;
struct C_1d8990_6;
struct C_1d8990 {
    void sub_01d7b30();
    void sub_01da9b0(unsigned, float);
    ELSEWHERE void b_1d8990();
    void f_1d8990();
    char _0[0x13f0];
    C_1d8990_3* m13f0;
    char _13f8[0x8];
    C_1d8990_4* m1400;
    char _1408[0x18];
    C_1d8990_5* m1420;
};
struct C_1d8990_1 {
    void* m0;
    unsigned long m8;
};
struct C_1d8990_2 {
    void* m0;
    unsigned long m8;
};
struct C_1d8990_3 {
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
struct C_1d8990_4 {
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
struct C_1d8990_5 {
    char _0[0x58];
    C_1d8990_6* m58;
};
struct C_1d8990_6 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_1d8990::b_1d8990() {
    C_1d8990_1 fr10;
    C_1d8990_2 fr0;
    sub_01da9b0(11, 0.16666699945926666f);
    C_1d8990_3* x0_1 = m13f0;
    x0_1->v21(0);
    C_1d8990_4* x0_2 = m1400;
    x0_2->v21(0);
    C_1d8990_5* x20_1 = m1420;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_1d8990_6* x0_3 = x20_1->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4ee0(&fr10, &fr0);
        C_1d8990_6* x0_4 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4410(&fr10, &fr0);
    }
}
__attribute__((used)) void C_1d8990::f_1d8990() {
    b_1d8990();
    sub_01d7b30();
}
}

}
// family 0x010ce60 _ZN3per9at_10ce608f_10ce60Ej
// family 0x0173630 _ZN3per9at_1736308f_173630EPvj
// family 0x0183820 _ZN3per9at_1838208C_1838208f_183820Ev
// family 0x019e9c0 _ZN3per9at_19e9c08C_19e9c08f_19e9c0EPNS0_10C_19e9c0_2E
// family 0x01d8990 _ZN3per9at_1d89908C_1d89908f_1d8990Ev
