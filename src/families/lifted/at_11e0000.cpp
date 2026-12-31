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

namespace per {
namespace at_11e0460 {
struct C_11e0460;
struct C_11e0460_2;
struct C_11e0460_1;
struct C_11e0460 {
    void* f_11e0460();
    char _0[0x18];
    C_11e0460_1* m18;
};
struct C_11e0460_2 {
};
struct C_11e0460_1 {
    char _0[0x8];
    C_11e0460_2 m8;
};
void* C_11e0460::f_11e0460() {
    return &m18->m8;
}
}

namespace at_11e0470 {
struct C_11e0470;
struct C_11e0470_2;
struct C_11e0470_1;
struct C_11e0470 {
    void* f_11e0470();
    char _0[0x10];
    C_11e0470_1* m10;
};
struct C_11e0470_2 {
};
struct C_11e0470_1 {
    char _0[0x8];
    C_11e0470_2 m8;
};
void* C_11e0470::f_11e0470() {
    return &m10->m8;
}
}

namespace at_11e04c0 {
struct C_11e04c0 {
    unsigned long f_11e04c0();
    char _0[0x40];
    unsigned m40;
};
unsigned long C_11e04c0::f_11e04c0() {
    return (unsigned long)(m40 - 1);
}
}

namespace at_11e04d0 {
struct C_11e04d0 {
    unsigned long f_11e04d0();
    char _0[0x38];
    unsigned m38;
};
unsigned long C_11e04d0::f_11e04d0() {
    return (unsigned long)(m38 - 1);
}
}

namespace at_11e04e0 {
struct C_11e04e0 {
    unsigned long f_11e04e0();
    char _0[0x94];
    unsigned m94;
};
unsigned long C_11e04e0::f_11e04e0() {
    return (unsigned long)(m94 << 1);
}
}

namespace at_11e04f0 {
struct C_11e04f0 {
    unsigned long f_11e04f0();
    char _0[0x8c];
    unsigned m8c;
};
unsigned long C_11e04f0::f_11e04f0() {
    return (unsigned long)(m8c << 1);
}
}

namespace at_11e06c0 {
struct C_11e06c0 {
    void f_11e06c0(float s0);
    char _0[0x78];
    float m78;
};
void C_11e06c0::f_11e06c0(float s0) {
    m78 = m78 * s0;
}
}

namespace at_11e06d0 {
struct C_11e06d0 {
    void f_11e06d0(float s0);
    char _0[0x70];
    float m70;
};
void C_11e06d0::f_11e06d0(float s0) {
    m70 = m70 * s0;
}
}

namespace at_11e06e0 {
struct C_11e06e0;
struct C_11e06e0_1;
struct C_11e06e0_3;
struct C_11e06e0_2;
struct C_11e06e0 {
    void f_11e06e0();
    void* m0;
};
struct C_11e06e0_1 {
    C_11e06e0_2* m0;
};
struct C_11e06e0_3 {
};
struct C_11e06e0_2 {
    char _0[0x10];
    C_11e06e0_3 m10;
};
extern C_11e06e0_1 data_1c95f68;
void C_11e06e0::f_11e06e0() {
    m0 = &data_1c95f68.m0->m10;
}
}

namespace at_11efaf0 {
struct C_11efaf0;
struct C_11efaf0_2;
struct C_11efaf0_1;
struct C_11efaf0 {
    void* f_11efaf0();
    char _0[0x8];
    C_11efaf0_1* m8;
};
struct C_11efaf0_2 {
};
struct C_11efaf0_1 {
    char _0[0x8];
    C_11efaf0_2 m8;
};
void* C_11efaf0::f_11efaf0() {
    return &m8->m8;
}
}

}
// family 0x11e0460 _ZN3per10at_11e04609C_11e04609f_11e0460Ev
// family 0x11e0470 _ZN3per10at_11e04709C_11e04709f_11e0470Ev
// family 0x11e04c0 _ZN3per10at_11e04c09C_11e04c09f_11e04c0Ev
// family 0x11e04d0 _ZN3per10at_11e04d09C_11e04d09f_11e04d0Ev
// family 0x11e04e0 _ZN3per10at_11e04e09C_11e04e09f_11e04e0Ev
// family 0x11e04f0 _ZN3per10at_11e04f09C_11e04f09f_11e04f0Ev
// family 0x11e06c0 _ZN3per10at_11e06c09C_11e06c09f_11e06c0Ef
// family 0x11e06d0 _ZN3per10at_11e06d09C_11e06d09f_11e06d0Ef
// family 0x11e06e0 _ZN3per10at_11e06e09C_11e06e09f_11e06e0Ev
// family 0x11efaf0 _ZN3per10at_11efaf09C_11efaf09f_11efaf0Ev
