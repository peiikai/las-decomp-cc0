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
namespace at_12a0360 {
struct C_12a0360_0;
struct C_12a0360_1;
struct C_12a0360_0 {
    unsigned char m0;
};
struct C_12a0360_1 {
    C_12a0360_0* m0;
};
unsigned long sub_142d250();
void sub_142d260(unsigned, unsigned, void*, unsigned, void*, void*, void*, void*, V4, V4, V4, V4, V4, V4, V4, V4);
extern char data_16d6917;
extern char data_16eb0fa;
extern C_12a0360_1 data_1c963d0;
unsigned f_12a0360() {
    V4 q0_1;
    V4 q1;
    V4 q2;
    V4 q3;
    V4 q4;
    V4 q5;
    V4 q6;
    V4 q7;
    void* x5;
    void* x6;
    void* x7;
    C_12a0360_0* x8_2 = data_1c963d0.m0;
    if (x8_2->m0 != 0) {
        return 0;
    }
    x8_2->m0 = 1;
    sub_142d260((unsigned)sub_142d250(), 8, &data_16eb0fa, 178, &data_16d6917, x5, x6, x7, q0_1, q1, q2, q3, q4, q5, q6, q7);
    return 0;
}
}

namespace at_12a4834 {
struct C_12a4834 {
    void f_12a4834(unsigned p1, float s0);
    char _0[0xc0];
    float mc0;
    unsigned char mc4;
};
void C_12a4834::f_12a4834(unsigned p1, float s0) {
    mc4 = p1 & 1;
    mc0 = s0;
}
}

namespace at_12a4844 {
struct C_12a4844 {
    void f_12a4844(unsigned p1);
    char _0[0xc5];
    unsigned char mc5;
};
void C_12a4844::f_12a4844(unsigned p1) {
    mc5 = p1 & 1;
}
}

namespace at_12a4850 {
struct C_12a4850 {
    void f_12a4850(unsigned p1);
    char _0[0xc6];
    unsigned char mc6;
};
void C_12a4850::f_12a4850(unsigned p1) {
    mc6 = p1 & 1;
}
}

namespace at_12a485c {
struct C_12a485c {
    void f_12a485c(unsigned p1);
    char _0[0xc7];
    unsigned char mc7;
};
void C_12a485c::f_12a485c(unsigned p1) {
    mc7 = p1 & 1;
}
}

namespace at_12a71b4 {
struct C_12a71b4 {
    void f_12a71b4(float s0);
    char _0[0x3c];
    float m3c;
};
void C_12a71b4::f_12a71b4(float s0) {
    if (s0 > 0.0f) {
        m3c = s0;
    }
}
}

namespace at_12a71e4 {
struct C_12a71e4 {
    void f_12a71e4(float s0);
    char _0[0x38];
    float m38;
};
void C_12a71e4::f_12a71e4(float s0) {
    if (s0 > 0.0f) {
        m38 = s0;
    }
}
}

namespace at_12a7220 {
struct C_12a7220 {
    void f_12a7220(float s0);
    char _0[0x34];
    float m34;
};
void C_12a7220::f_12a7220(float s0) {
    if (s0 > 0.0f) {
        m34 = s0;
    }
}
}

}
// family 0x12a0360 _ZN3per10at_12a03609f_12a0360Ev
// family 0x12a4834 _ZN3per10at_12a48349C_12a48349f_12a4834Ejf
// family 0x12a4844 _ZN3per10at_12a48449C_12a48449f_12a4844Ej
// family 0x12a4850 _ZN3per10at_12a48509C_12a48509f_12a4850Ej
// family 0x12a485c _ZN3per10at_12a485c9C_12a485c9f_12a485cEj
// family 0x12a71b4 _ZN3per10at_12a71b49C_12a71b49f_12a71b4Ef
// family 0x12a71e4 _ZN3per10at_12a71e49C_12a71e49f_12a71e4Ef
// family 0x12a7220 _ZN3per10at_12a72209C_12a72209f_12a7220Ef
