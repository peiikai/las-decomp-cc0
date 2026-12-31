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

namespace per {
namespace at_97bdb0 {
struct C_97bdb0;
struct C_97bdb0_1;
struct C_97bdb0_2;
struct C_97bdb0_3;
struct C_97bdb0_4;
struct C_97bdb0_5;
struct C_97bdb0_6;
struct C_97bdb0_7;
struct C_97bdb0_8;
struct C_97bdb0 {
    bool sub_097bf80();
    bool sub_097c1e0();
    bool sub_097c440();
    unsigned f_97bdb0();
    char _0[0x80];
    void* m80;
    char _88[0xf90];
    C_97bdb0_6* m1018;
};
struct C_97bdb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_97bdb0_2 {
    float sub_08e9880(void*);
    char _0[0x28];
    void* m28;
    void* m30;
};
struct C_97bdb0_3 {
    void sub_001b730(void*);
    C_97bdb0_7* m0;
    C_97bdb0_1* m8;
};
struct C_97bdb0_4 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_97bdb0_5 {
    char _0[0x4];
    float m4;
};
struct C_97bdb0_6 {
    char _0[0x288];
    unsigned char m288;
};
struct C_97bdb0_7 {
    char _0[0x208];
    C_97bdb0_8* m208;
};
struct C_97bdb0_8 {
    char _0[0x228];
    C_97bdb0_2* m228;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
__attribute__((used)) unsigned C_97bdb0::f_97bdb0() {
    float s8_1;
    unsigned x0_4;
    C_97bdb0_1* x20_2;
    C_97bdb0_2* x8_6;
    C_97bdb0_3 fr0;
    if (!sub_097bf80()) {
        if (!sub_097c1e0()) {
L97bddc:;
            x0_4 = 0;
        } else {
            if (!sub_097c440()) {
                if (m1018->m288 != 0) {
                    fr0.sub_001b730(((C_97bdb0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
                    x20_2 = fr0.m8;
                    x8_6 = fr0.m0->m208->m228;
                    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                        x20_2->v2();
                        ((Owner*)x20_2)->__release_weak();
                        x8_6 = x8_6;
                    }
                    if (!x8_6 || x8_6->m28 == x8_6->m30) {
                        goto L97bddc;
                    }
                    s8_1 = ((C_97bdb0_5*)&placeOf(m80))->m4;
                    if (s8_1 >= x8_6->sub_08e9880(((C_97bdb0_5*)&placeOf(m80))) + 1.0f) {
                        goto L97be00;
                    }
                    goto L97bddc;
                }
                goto L97bddc;
            }
L97be00:;
            x0_4 = 1;
        }
    } else {
        goto L97be00;
    }
    return x0_4;
}
}

}
// family 0x097bdb0 _ZN3per9at_97bdb08C_97bdb08f_97bdb0Ev
