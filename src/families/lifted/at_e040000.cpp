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
#include "actor/place_of.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_442f50 {
struct C_442f50_5;
struct C_442f50;
struct C_442f50_1;
struct C_442f50_2;
struct C_442f50_3;
struct C_442f50_4;
struct C_442f50_5 {
    void sub_0442320(unsigned) noexcept;
};
struct C_442f50 {
    bool sub_0449b70() noexcept;
    void f_442f50() noexcept;
    char _0[0xff0];
    C_442f50_5 mff0;
    char _ff1[0x6bf];
    C_442f50_1* m16b0;
    char _16b8[0xa8];
    void* m1760;
    void* m1768;
    char _1770[0x58];
    float m17c8;
};
struct C_442f50_1 {
    char _0[0x278];
    C_442f50_4* m278;
    Owner* m280;
};
struct C_442f50_2 {
    void* m0;
    void* m8;
};
struct C_442f50_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_442f50_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_442f50_4 {
    char _0[0x80];
    C_442f50_3* m80;
};
extern C_442f50_2 data_1cc6e10;
__attribute__((used)) void C_442f50::f_442f50() noexcept {
    Owner* x0_2;
    Owner* x0_3;
    C_442f50_1* x21_1;
    C_442f50_2* x21_3;
    C_442f50_3* x21_5;
    C_442f50_4* x8_1;
    if (sub_0449b70()) {
        x21_1 = m16b0;
        x0_2 = x21_1->m280;
        if (x0_2) {
            x0_3 = x0_2->lock();
        } else {
            x0_3 = nullptr;
        }
        if (!x0_3) {
            x8_1 = nullptr;
        } else {
            x8_1 = x21_1->m278;
        }
        if (!x8_1) {
            x21_3 = (C_442f50_2*)(&nn::util::Vector3f::ConstantZero);
        } else {
            x21_5 = x8_1->m80;
            x21_3 = (decltype(x21_3))&placeOf(x21_5);
        }
        if (x0_3) {
            x0_3->__release_shared();
        }
        m1768 = x21_3->m8;
        m1760 = x21_3->m0;
        mff0.sub_0442320(2);
        return;
    }
    if (!(m17c8 <= 0.0f)) {
        return;
    }
    mff0.sub_0442320(1);
}
}

namespace at_443150 {
struct C_443150_5;
struct C_443150;
struct C_443150_1;
struct C_443150_2;
struct C_443150_3;
struct C_443150_4;
struct C_443150_5 {
    void sub_0442320(unsigned) noexcept;
};
struct C_443150 {
    bool sub_0449b70() noexcept;
    void f_443150() noexcept;
    char _0[0xff0];
    C_443150_5 mff0;
    char _ff1[0x6bf];
    C_443150_1* m16b0;
    char _16b8[0xa8];
    void* m1760;
    void* m1768;
    char _1770[0x58];
    float m17c8;
};
struct C_443150_1 {
    char _0[0x278];
    C_443150_4* m278;
    Owner* m280;
};
struct C_443150_2 {
    void* m0;
    void* m8;
};
struct C_443150_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_443150_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_443150_4 {
    char _0[0x80];
    C_443150_3* m80;
};
extern C_443150_2 data_1cc6e10;
__attribute__((used)) void C_443150::f_443150() noexcept {
    Owner* x0_2;
    Owner* x0_3;
    C_443150_1* x21_1;
    C_443150_2* x21_3;
    C_443150_3* x21_5;
    C_443150_4* x8_1;
    if (sub_0449b70()) {
        x21_1 = m16b0;
        x0_2 = x21_1->m280;
        if (x0_2) {
            x0_3 = x0_2->lock();
        } else {
            x0_3 = nullptr;
        }
        if (!x0_3) {
            x8_1 = nullptr;
        } else {
            x8_1 = x21_1->m278;
        }
        if (!x8_1) {
            x21_3 = (C_443150_2*)(&nn::util::Vector3f::ConstantZero);
        } else {
            x21_5 = x8_1->m80;
            x21_3 = (decltype(x21_3))&placeOf(x21_5);
        }
        if (x0_3) {
            x0_3->__release_shared();
        }
        m1768 = x21_3->m8;
        m1760 = x21_3->m0;
        mff0.sub_0442320(2);
        return;
    }
    if (!(m17c8 <= 0.0f)) {
        return;
    }
    mff0.sub_0442320(0);
}
}

}
// family 0x0442f50 _ZN3per9at_442f508C_442f508f_442f50Ev
// family 0x0443150 _ZN3per9at_4431508C_4431508f_443150Ev
