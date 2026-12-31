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
namespace at_11f26a0 {
struct C_11f26a0 {
    void f_11f26a0(float s0);
    char _0[0x238];
    float m238;
    char _23c[0x60];
    unsigned m29c;
};
void C_11f26a0::f_11f26a0(float s0) {
    m238 = s0;
    m29c = 0;
}
}

namespace at_11f26b0 {
struct C_11f26b0 {
    void f_11f26b0(float s0);
    char _0[0x230];
    float m230;
    char _234[0x60];
    unsigned m294;
};
void C_11f26b0::f_11f26b0(float s0) {
    m230 = s0;
    m294 = 0;
}
}

namespace at_11f3850 {
struct C_11f3850 {
    unsigned long f_11f3850();
    char _0[0x294];
    unsigned m294;
    char _298[0x4];
    unsigned m29c;
};
unsigned long C_11f3850::f_11f3850() {
    return (unsigned long)(m29c >= m294);
}
}

namespace at_11f3870 {
struct C_11f3870 {
    unsigned long f_11f3870();
    char _0[0x28c];
    unsigned m28c;
    char _290[0x4];
    unsigned m294;
};
unsigned long C_11f3870::f_11f3870() {
    return (unsigned long)(m294 >= m28c);
}
}

namespace at_11f3890 {
struct C_11f3890 {
    void f_11f3890();
    char _0[0x294];
    unsigned m294;
    char _298[0x4];
    unsigned m29c;
};
void C_11f3890::f_11f3890() {
    m29c = m294;
}
}

namespace at_11f38a0 {
struct C_11f38a0 {
    void f_11f38a0();
    char _0[0x28c];
    unsigned m28c;
    char _290[0x4];
    unsigned m294;
};
void C_11f38a0::f_11f38a0() {
    m294 = m28c;
}
}

namespace at_11f3cb0 {
struct C_11f3cb0_0 {
    C_11f3cb0_0() {}
    C_11f3cb0_0(const C_11f3cb0_0&);
    void* m0;
    void* m8;
    void* m10;
};
C_11f3cb0_0 f_11f3cb0() {
    C_11f3cb0_0 result;
    result.m0 = nullptr;
    result.m10 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_11f56c0 {
struct C_11f56c0 {
    void f_11f56c0(void* x1);
    void* m0;
    void* m8;
};
void C_11f56c0::f_11f56c0(void* x1) {
    m0 = nullptr;
    m8 = x1;
}
}

namespace at_11f56e0 {
unsigned long f_11f56e0(void* x0, unsigned p1) {
    return (unsigned long)(p1 & 63);
}
}

}
// family 0x11f26a0 _ZN3per10at_11f26a09C_11f26a09f_11f26a0Ef
// family 0x11f26b0 _ZN3per10at_11f26b09C_11f26b09f_11f26b0Ef
// family 0x11f3850 _ZN3per10at_11f38509C_11f38509f_11f3850Ev
// family 0x11f3870 _ZN3per10at_11f38709C_11f38709f_11f3870Ev
// family 0x11f3890 _ZN3per10at_11f38909C_11f38909f_11f3890Ev
// family 0x11f38a0 _ZN3per10at_11f38a09C_11f38a09f_11f38a0Ev
// family 0x11f3cb0 _ZN3per10at_11f3cb09f_11f3cb0Ev
// family 0x11f56c0 _ZN3per10at_11f56c09C_11f56c09f_11f56c0EPv
// family 0x11f56e0 _ZN3per10at_11f56e09f_11f56e0EPvj
