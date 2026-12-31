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
#include "actor/length.h"
#include "actor/place_of.h"

namespace per {
namespace at_7db40 {
struct C_7db40;
struct C_7db40_1;
struct C_7db40_3;
struct C_7db40_2;
struct C_7db40_4;
struct C_7db40_5;
struct C_7db40_6;
struct C_7db40_7;
struct C_7db40 {
    unsigned f_7db40(V4 q0) noexcept;
    char _0[0x80];
    C_7db40_2* m80;
    char _88[0x238];
    C_7db40_4* m2c0;
    C_7db40_4* m2c8;
};
struct C_7db40_1 {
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
    virtual C_7db40_6* v24(unsigned);
};
struct C_7db40_3 {
    V4 m0;
};
struct C_7db40_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7db40_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_7db40_4 {
    char _0[0x18];
    C_7db40_1* m18;
    char _20[0x9];
    unsigned char m29;
    char _2a[0x6];
};
struct C_7db40_5 {
    char _0[0x10];
    float m10;
    float m14;
    float m18;
    char _1c[0x4];
};
struct C_7db40_6 {
    C_7db40_7* m0;
};
struct C_7db40_7 {
    char _0[0x18];
    void* m18;
};
void lib_placedv_19(void*, void*) __asm__("placedv:19");
extern C_7db40_3 data_1cc6e10;
__attribute__((used)) unsigned C_7db40::f_7db40(V4 q0) noexcept {
    V4 q0_8;
    C_7db40_1* x0_2;
    unsigned x0_5;
    C_7db40_2* x20_1;
    C_7db40_3* x20_2;
    C_7db40_4* x21_1;
    C_7db40_4* x22_1;
    C_7db40_5 fr10;
    x21_1 = m2c0;
    x22_1 = m2c8;
    if (x21_1 != x22_1) {
        do {
            if (x21_1->m29 >> 0 & 1) {
                x20_1 = m80;
                x20_2 = (decltype(x20_2))&placeOf(x20_1);
                x0_2 = x21_1->m18;
                put<19>(&fr10, x0_2->v24(0)->m0->m18);
                q0_8 = vSub(vMix(vAdd(x20_2->m0, vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, fr10.m10), 1, fr10.m14), 2, fr10.m18)), vOne(0.0f), 0, 4, 2, 3), vMix(q0, vOne(0.0f), 0, 4, 2, 3));
                if (!(vGet(vSqrt(vDots(q0_8, q0_8)), 0) < 4.75f)) {
L7dc3c:;
                    x21_1 = x21_1 + 1;
                    if (x22_1 == x21_1) {
                        break;
                    }
                    continue;
                }
                x0_5 = 1;
            } else {
                goto L7dc3c;
            }
            return x0_5;
        } while (1);
    }
    x0_5 = 0;
    return x0_5;
}
}

}
// family 0x007db40 _ZN3per8at_7db407C_7db407f_7db40EDv4_f
