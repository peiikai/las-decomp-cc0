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
#include "actor/place_of.h"

namespace per {
namespace at_54b690 {
struct C_54b690_3;
struct C_54b690_4;
struct C_54b690_2;
struct C_54b690;
struct C_54b690_5;
struct C_54b690_1;
struct C_54b690_3 {
    void sub_002ad00(void*, void*, void*, float, unsigned) noexcept;
};
struct C_54b690_4 {
};
struct C_54b690_2 {
};
struct C_54b690 {
    void f_54b690() noexcept;
    char _0[0x80];
    C_54b690_1* m80;
    char _88[0x1d8];
    C_54b690_2 m260;
    char _261[0x124f];
    C_54b690_3 m14b0;
    char _14b1[0xf];
    C_54b690_4 m14c0;
};
struct C_54b690_5 {
};
struct C_54b690_1 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_54b690_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
__attribute__((used)) void C_54b690::f_54b690() noexcept {
    C_54b690_1* x20_1;
    void* x2_1;
    x20_1 = m80;
    x2_1 = (decltype(x2_1))&placeOf(x20_1);
    m14b0.sub_002ad00(&m14c0, x2_1, &m260, 5.0f, 0x810300c8);
}
}

namespace at_57e280 {
struct C_57e280;
struct C_57e280_2;
struct C_57e280_1;
struct C_57e280_3;
struct C_57e280 {
    void sub_057e8c0() noexcept;
    void f_57e280() noexcept;
    char _0[0x80];
    C_57e280_1* m80;
    char _88[0x1e0];
    float m268;
    char _26c[0x119c];
    float m1408;
    char _140c[0x4];
    V4 m1410;
};
struct C_57e280_2 {
    char _0[0x8];
    float m8;
};
struct C_57e280_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_57e280_2 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_57e280_3 {
    float m0;
};
extern C_57e280_2 data_1cc6e10;
extern C_57e280_3 data_1cc6e88;
__attribute__((used)) void C_57e280::f_57e280() noexcept {
    float s0_3;
    C_57e280_1* x20_1;
    C_57e280_2* x8_2;
    m1410 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(data_1cc6e88.m0 * 1.5f), 0, 1, 4, 3);
    sub_057e8c0();
    x20_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x20_1);
    s0_3 = x8_2->m8;
    if (s0_3 > m268 + 6.0f) {
        s0_3 = data_1cc6e88.m0 + m1408;
        m1408 = s0_3;
    } else {
        m1408 = 0;
    }
}
}

namespace at_57e420 {
struct C_57e420;
struct C_57e420_2;
struct C_57e420_1;
struct C_57e420_3;
struct C_57e420 {
    void sub_057e8c0() noexcept;
    float f_57e420() noexcept;
    char _0[0x80];
    C_57e420_1* m80;
    char _88[0x1e0];
    float m268;
    char _26c[0x119c];
    float m1408;
    char _140c[0x4];
    V4 m1410;
};
struct C_57e420_2 {
    char _0[0x8];
    float m8;
};
struct C_57e420_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_57e420_2 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_57e420_3 {
    float m0;
};
extern C_57e420_2 data_1cc6e10;
extern C_57e420_3 data_1cc6e88;
__attribute__((used)) float C_57e420::f_57e420() noexcept {
    float s0_3;
    C_57e420_1* x20_1;
    C_57e420_2* x8_2;
    m1410 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(data_1cc6e88.m0 * -1.5f), 0, 1, 4, 3);
    sub_057e8c0();
    x20_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x20_1);
    s0_3 = x8_2->m8;
    if (s0_3 < m268 + -6.0f) {
        s0_3 = data_1cc6e88.m0 + m1408;
        m1408 = s0_3;
    } else {
        m1408 = 0;
    }
    return s0_3;
}
}

namespace at_57e5c0 {
struct C_57e5c0;
struct C_57e5c0_2;
struct C_57e5c0_1;
struct C_57e5c0_3;
struct C_57e5c0 {
    void sub_057e8c0() noexcept;
    float f_57e5c0() noexcept;
    char _0[0x80];
    C_57e5c0_1* m80;
    char _88[0x1d8];
    float m260;
    char _264[0x11a4];
    float m1408;
    char _140c[0x4];
    V4 m1410;
};
struct C_57e5c0_2 {
    float m0;
};
struct C_57e5c0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_57e5c0_2 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_57e5c0_3 {
    float m0;
};
extern C_57e5c0_2 data_1cc6e10;
extern C_57e5c0_3 data_1cc6e88;
__attribute__((used)) float C_57e5c0::f_57e5c0() noexcept {
    float s0_3;
    C_57e5c0_1* x20_1;
    C_57e5c0_2* x8_2;
    m1410 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(data_1cc6e88.m0 * -4.0f), 4, 1, 2, 3);
    sub_057e8c0();
    x20_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x20_1);
    s0_3 = x8_2->m0;
    if (s0_3 < m260 + -6.0f) {
        s0_3 = data_1cc6e88.m0 + m1408;
        m1408 = s0_3;
    } else {
        m1408 = 0;
    }
    return s0_3;
}
}

namespace at_57e760 {
struct C_57e760;
struct C_57e760_2;
struct C_57e760_1;
struct C_57e760_3;
struct C_57e760 {
    void sub_057e8c0() noexcept;
    float f_57e760() noexcept;
    char _0[0x80];
    C_57e760_1* m80;
    char _88[0x1d8];
    float m260;
    char _264[0x11a4];
    float m1408;
    char _140c[0x4];
    V4 m1410;
};
struct C_57e760_2 {
    float m0;
};
struct C_57e760_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_57e760_2 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_57e760_3 {
    float m0;
};
extern C_57e760_2 data_1cc6e10;
extern C_57e760_3 data_1cc6e88;
__attribute__((used)) float C_57e760::f_57e760() noexcept {
    float s0_3;
    C_57e760_1* x20_1;
    C_57e760_2* x8_2;
    m1410 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(data_1cc6e88.m0 * 4.0f), 4, 1, 2, 3);
    sub_057e8c0();
    x20_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x20_1);
    s0_3 = x8_2->m0;
    if (s0_3 > m260 + 6.0f) {
        s0_3 = data_1cc6e88.m0 + m1408;
        m1408 = s0_3;
    } else {
        m1408 = 0;
    }
    return s0_3;
}
}

}
// family 0x054b690 _ZN3per9at_54b6908C_54b6908f_54b690Ev
// family 0x057e280 _ZN3per9at_57e2808C_57e2808f_57e280Ev
// family 0x057e420 _ZN3per9at_57e4208C_57e4208f_57e420Ev
// family 0x057e5c0 _ZN3per9at_57e5c08C_57e5c08f_57e5c0Ev
// family 0x057e760 _ZN3per9at_57e7608C_57e7608f_57e760Ev
