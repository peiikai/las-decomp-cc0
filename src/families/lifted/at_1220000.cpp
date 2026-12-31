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
namespace at_122a4c0 {
struct C_122a4c0_0;
struct C_122a4c0_1;
struct C_122a4c0_2;
struct C_122a4c0_3;
struct C_122a4c0_4;
struct C_122a4c0_5;
struct C_122a4c0_6;
struct C_122a4c0_7;
struct C_122a4c0_8;
struct C_122a4c0_0 {
    void* m0;
};
struct C_122a4c0_1 {
    unsigned char m0;
};
struct C_122a4c0_2 {
    unsigned char m0;
};
struct C_122a4c0_3 {
    unsigned char m0;
};
struct C_122a4c0_4 {
    unsigned char m0;
};
struct C_122a4c0_5 {
    unsigned char m0;
};
struct C_122a4c0_6 {
    unsigned char m0;
};
struct C_122a4c0_7 {
    unsigned char m0;
};
struct C_122a4c0_8 {
    unsigned char m0;
};
extern C_122a4c0_0 data_1cd8c08;
extern C_122a4c0_1 data_1cd8c10;
extern C_122a4c0_2 data_1cd8c18;
extern C_122a4c0_3 data_1cd8c20;
extern C_122a4c0_4 data_1cd8c28;
extern C_122a4c0_5 data_1cd8c30;
extern C_122a4c0_6 data_1cd8c38;
extern C_122a4c0_7 data_1cd8c40;
extern C_122a4c0_8 data_1cd8c48;
extern __attribute__((visibility("default"))) char slot_1c960e8;
void f_122a4c0() {
    data_1cd8c08.m0 = &slot_1c960e8;
    data_1cd8c10.m0 = 1;
    data_1cd8c18.m0 = 1;
    data_1cd8c20.m0 = 1;
    data_1cd8c28.m0 = 1;
    data_1cd8c30.m0 = 1;
    data_1cd8c38.m0 = 1;
    data_1cd8c40.m0 = 1;
    data_1cd8c48.m0 = 1;
}
}

namespace at_122a600 {
struct C_122a600_0 {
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
};
void f_122a600(C_122a600_0* x0) {
    if (x0) {
        x0->v9();
        return;
    }
}
}

namespace at_122e630 {
struct C_122e630 {
    void* f_122e630();
    char _0[0x10];
    void* m10;
};
void* C_122e630::f_122e630() {
    void* x8_1 = m10;
    m10 = nullptr;
    return x8_1;
}
}

}
// family 0x122a4c0 _ZN3per10at_122a4c09f_122a4c0Ev
// family 0x122a600 _ZN3per10at_122a6009f_122a600EPNS0_11C_122a600_0E
// family 0x122e630 _ZN3per10at_122e6309C_122e6309f_122e630Ev
