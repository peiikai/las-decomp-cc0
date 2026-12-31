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
namespace at_1264cb0 {
struct C_1264cb0;
struct C_1264cb0_1;
struct C_1264cb0 {
    C_1264cb0_1 f_1264cb0();
    char _0[0x3c];
    unsigned short m3c;
};
struct C_1264cb0_1 {
    C_1264cb0_1() {}
    C_1264cb0_1(const C_1264cb0_1&);
    unsigned short m0;
};
C_1264cb0_1 C_1264cb0::f_1264cb0() {
    C_1264cb0_1 result;
    result.m0 = m3c;
    return result;
}
}

namespace at_1264cf0 {
struct C_1264cf0 {
    unsigned f_1264cf0();
    char _0[0x3e];
    unsigned char m3e;
};
unsigned C_1264cf0::f_1264cf0() {
    return m3e >> 4;
}
}

namespace at_1264d30 {
struct C_1264d30 {
    unsigned f_1264d30();
    char _0[0x3e];
    unsigned char m3e;
};
unsigned C_1264d30::f_1264d30() {
    return m3e & 15;
}
}

namespace at_1265500 {
struct C_1265500;
struct C_1265500_1;
struct C_1265500_2;
struct C_1265500 {
    void f_1265500(C_1265500_1* x1, C_1265500_2* x2);
    char _0[0x10];
    void* m10;
    void* m18;
};
struct C_1265500_1 {
    void* m0;
};
struct C_1265500_2 {
    void* m0;
};
void C_1265500::f_1265500(C_1265500_1* x1, C_1265500_2* x2) {
    x1->m0 = m10;
    x2->m0 = m18;
}
}

namespace at_1265d40 {
struct C_1265d40;
struct C_1265d40_1;
struct C_1265d40 {
    void f_1265d40(void* x1);
    char _0[0x58];
    C_1265d40_1* m58;
};
struct C_1265d40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
void C_1265d40::f_1265d40(void* x1) {
    m58->v5(x1);
}
}

namespace at_1269320 {
struct C_1269320_1;
struct C_1269320;
struct C_1269320_1 {
};
struct C_1269320 {
    void sub_1269330(void*, void*, void*);
    void f_1269320(void* x1);
    char _0[0x20f8];
    C_1269320_1 m20f8;
};
void C_1269320::f_1269320(void* x1) {
    sub_1269330(x1, &m20f8, nullptr);
}
}

namespace at_1269700 {
struct C_1269700_1;
struct C_1269700;
struct C_1269700_1 {
};
struct C_1269700 {
    void sub_1269710(void*, void*, void*);
    void f_1269700(void* x1);
    char _0[0x2168];
    C_1269700_1 m2168;
};
void C_1269700::f_1269700(void* x1) {
    sub_1269710(x1, &m2168, nullptr);
}
}

}
// family 0x1264cb0 _ZN3per10at_1264cb09C_1264cb09f_1264cb0Ev
// family 0x1264cf0 _ZN3per10at_1264cf09C_1264cf09f_1264cf0Ev
// family 0x1264d30 _ZN3per10at_1264d309C_1264d309f_1264d30Ev
// family 0x1265500 _ZN3per10at_12655009C_12655009f_1265500EPNS0_11C_1265500_1EPNS0_11C_1265500_2E
// family 0x1265d40 _ZN3per10at_1265d409C_1265d409f_1265d40EPv
// family 0x1269320 _ZN3per10at_12693209C_12693209f_1269320EPv
// family 0x1269700 _ZN3per10at_12697009C_12697009f_1269700EPv
