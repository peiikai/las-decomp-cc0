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
namespace at_11c1c60 {
struct C_11c1c60 {
    void f_11c1c60();
    char _0[0xb4];
    unsigned mb4;
    unsigned mb8;
};
void C_11c1c60::f_11c1c60() {
    mb4 = 0;
    mb8 = 0;
}
}

namespace at_11c53a0 {
struct C_11c53a0;
struct C_11c53a0_1;
struct C_11c53a0 {
    void f_11c53a0();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    C_11c53a0_1* m28;
};
struct C_11c53a0_1 {
    void sub_11c37c0(void*);
};
void C_11c53a0::f_11c53a0() {
    m28->sub_11c37c0(m18);
}
}

namespace at_11c68c0 {
struct C_11c68c0 {
    void f_11c68c0(float s0, float s1);
    float m0;
    float m4;
};
void C_11c68c0::f_11c68c0(float s0, float s1) {
    m0 = s0;
    m4 = s1;
}
}

namespace at_11c8770 {
struct C_11c8770 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32(void*);
    void f_11c8770(void* x1);
};
void C_11c8770::f_11c8770(void* x1) {
    v32(x1);
}
}

namespace at_11c9610 {
struct C_11c9610 {
    unsigned long f_11c9610(unsigned p1);
    char _0[0x68];
    unsigned long m68;
};
unsigned long C_11c9610::f_11c9610(unsigned p1) {
    return ((unsigned long)(p1 >> 3 & 268435455) << 5) + m68;
}
}

namespace at_11c9620 {
struct C_11c9620 {
    unsigned long f_11c9620(unsigned p1);
    char _0[0x58];
    unsigned long m58;
};
unsigned long C_11c9620::f_11c9620(unsigned p1) {
    return ((unsigned long)(p1 >> 3 & 268435455) << 5) + m58;
}
}

namespace at_11c96a0 {
struct C_11c96a0;
struct C_11c96a0_1;
struct C_11c96a0 {
    C_11c96a0_1 f_11c96a0();
    char _0[0x30];
    void* m30;
};
struct C_11c96a0_1 {
    C_11c96a0_1() {}
    C_11c96a0_1(const C_11c96a0_1&);
    unsigned m0;
    char _4[0x1c];
    void* m20;
};
C_11c96a0_1 C_11c96a0::f_11c96a0() {
    C_11c96a0_1 result;
    result.m20 = m30;
    result.m0 = 0;
    return result;
}
}

}
// family 0x11c1c60 _ZN3per10at_11c1c609C_11c1c609f_11c1c60Ev
// family 0x11c53a0 _ZN3per10at_11c53a09C_11c53a09f_11c53a0Ev
// family 0x11c68c0 _ZN3per10at_11c68c09C_11c68c09f_11c68c0Eff
// family 0x11c8770 _ZN3per10at_11c87709C_11c87709f_11c8770EPv
// family 0x11c9610 _ZN3per10at_11c96109C_11c96109f_11c9610Ej
// family 0x11c9620 _ZN3per10at_11c96209C_11c96209f_11c9620Ej
// family 0x11c96a0 _ZN3per10at_11c96a09C_11c96a09f_11c96a0Ev
