// build: lto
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
#include "actor/copies.h"
#include "actor/vec_set.h"
#include "actor/place_of.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_74bc00 {
struct C_74bc00;
struct C_74bc00_1;
struct C_74bc00 {
    V4 f_74bc00();
    char _0[0x80];
    void* m80;
    char _88[0x13c8];
    float m1450;
    char _1454[0x6c];
    float m14c0;
    char _14c4[0x6c];
    float m1530;
    char _1534[0x8c];
    float m15c0;
    char _15c4[0xc];
    V4 m15d0;
};
struct C_74bc00_1 {
    V4 m0;
};
__attribute__((used)) V4 C_74bc00::f_74bc00() {
    V4 q0_5;
    V4 q0_1 = vOne(m15c0);
    if (vGet(q0_1, 0) > 0.0f) {
        q0_5 = vMul(m15d0, vFour(q0_1, 0));
    } else {
        V4 q0_7 = vSub(vPut(vMix(vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, m1450), vOne(m14c0), 0, 4, 2, 3), 2, m1530), ((C_74bc00_1*)&placeOf(m80))->m0);
        q0_5 = vMix(vMul(q0_7, vAllU(1061997773)), vOne((vGet(vOne(m14c0), 0) - *(float*)((char*)((C_74bc00_1*)&placeOf(m80)) + 4)) * 0.800000011920929f), 0, 4, 2, 3);
    }
    return q0_5;
}
}

namespace at_7b5920 {
struct C_7b5920;
struct C_7b5920_1;
struct C_7b5920_3;
struct C_7b5920_2;
struct C_7b5920 {
    unsigned long f_7b5920() noexcept;
    char _0[0x80];
    C_7b5920_2* m80;
    char _88[0x1478];
    C_7b5920_1* m1500;
    char _1508[0x94];
    unsigned m159c;
};
struct C_7b5920_1 {
    unsigned long sub_00ef010(void*, unsigned) noexcept;
};
struct C_7b5920_3 {
};
struct C_7b5920_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7b5920_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
__attribute__((used)) unsigned long C_7b5920::f_7b5920() noexcept {
    C_7b5920_1* x19_1;
    void* x1_1;
    C_7b5920_2* x21_1;
    x19_1 = m1500;
    x21_1 = m80;
    x1_1 = (decltype(x1_1))&placeOf(x21_1);
    return (x19_1->sub_00ef010(x1_1, m159c) & 0xffffffff);
}
}

namespace at_7d20b0 {
struct Own;
struct C_7d20b0_5;
struct C_7d20b0;
struct C_7d20b0_1;
struct C_7d20b0_2;
struct C_7d20b0_3;
struct C_7d20b0_4;
struct C_7d20b0_6;
struct C_7d20b0_5 {
    void sub_07d07d0(unsigned);
};
struct C_7d20b0 {
    ELSEWHERE void b_7d20b0();
    void f_7d20b0();
    char _0[0x10];
    C_7d20b0_5 m10;
    char _11[0x1ef];
    C_7d20b0_4* m200;
    char _208[0x48];
    C_7d20b0_2* m250;
    void* m258;
    C_7d20b0_6* m260;
    char _268[0x40];
    C_7d20b0_3* m2a8;
    C_7d20b0_3* m2b0;
    char _2b8[0x4c];
    unsigned char m304;
    char _305[0x5f];
    unsigned char m364;
};
struct C_7d20b0_1 {
    void sub_07d21e0(void*);
    unsigned char m0;
    char _1[0x7];
};
struct C_7d20b0_2 {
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
    char _8[0x1a8];
    Wide m1b0;
};
struct C_7d20b0_3 {
    char _0[0x10];
};
struct C_7d20b0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_7d20b0_6 {
    char _0[0x173];
    unsigned char m173;
};
void C_7d20b0::b_7d20b0() {
    C_7d20b0_1 frh;
    C_7d20b0_2* x8_1 = m250;
    void* x20_1 = m258;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_7d20b0_2* x0_1 = m250;
        unsigned x1_1 = m304;
        x0_1->v21(x1_1);
        C_7d20b0_2* x8_6 = m250;
        put16(x8_6->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    C_7d20b0_3* x20_2 = m2a8;
    C_7d20b0_3* x21_2 = m2b0;
    frh.m0 = 1;
    while (x20_2 != (__typeof__(x20_2))x21_2) {
        frh.sub_07d21e0(x20_2);
        x20_2 = x20_2 + 1;
    }
    C_7d20b0_4* x0_3 = m200;
    if (x0_3) {
        x0_3->v6();
    }
    m260->m173 = 1;
    m364 = 1;
}
__attribute__((used)) void C_7d20b0::f_7d20b0() {
    b_7d20b0();
    m10.sub_07d07d0(1);
}
}

}
// family 0x074bc00 _ZN3per9at_74bc008C_74bc008f_74bc00Ev
// family 0x07b5920 _ZN3per9at_7b59208C_7b59208f_7b5920Ev
// family 0x07d20b0 _ZN3per9at_7d20b08C_7d20b08f_7d20b0Ev
