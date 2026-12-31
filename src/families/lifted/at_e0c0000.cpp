// build: lto ../actor/held.cpp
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
#include "actor/held.h"

namespace per {
namespace at_c19620 {
struct C_c19620;
struct C_c19620_1;
struct C_c19620_2;
struct C_c19620_3;
struct C_c19620_4;
struct C_c19620 {
    void sub_001de40() noexcept;
    void f_c19620() noexcept;
    char _0[0x420];
    void* m420;
    C_c19620_2* m428;
    void* m430;
    Owner* m438;
    void* m440;
    Owner* m448;
    char _450[0x4];
    unsigned m454;
};
struct C_c19620_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_c19620_2 {
    void sub_0c1a180() noexcept;
};
struct C_c19620_3 {
    char _0[0x4b8];
    C_c19620_4* m4b8;
    Owner* m4c0;
};
struct C_c19620_4 {
    char _0[0x1d30];
    C_c19620_1* m1d30;
};
void sub_0007370();
void sub_001bcf0();
void sub_0c1a180(void*) noexcept;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
__attribute__((used)) void C_c19620::f_c19620() noexcept {
    C_c19620_1* x0_1;
    C_c19620_2* x0_2;
    unsigned x1_1;
    C_c19620_3* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    C_c19620_4* x21_2;
    bool x22_1;
    if (m454 != 0) {
        x20_1 = (C_c19620_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        HeldPlayer held = heldPlayer(x20_1);
        x21_2 = (C_c19620_4*)held.mObject;
        x20_2 = (Owner*)held.mOwner;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__add_shared();
        }
        x22_1 = isAlive((const void*)x21_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x22_1) {
            x0_1 = x21_2->m1d30;
            x1_1 = m454;
            auto cw_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v5(x1_1);
            cw.on = false;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x20_3 = m438;
    m430 = nullptr;
    m438 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = m448;
    m440 = nullptr;
    m448 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x0_2 = m428;
    m420 = nullptr;
    m428 = nullptr;
    x0_2->sub_0c1a180();
    sub_0c1a180(nullptr);
    sub_001de40();
}
}

namespace at_c48720 {
struct C_c48720;
struct C_c48720_1;
struct C_c48720_2;
struct C_c48720_3;
struct C_c48720_4;
struct C_c48720 {
    void sub_0c49b10(unsigned);
    ELSEWHERE void b_c48720();
    void f_c48720();
    char _0[0x308];
    C_c48720_3* m308;
};
struct C_c48720_1 {
    void* m0;
    unsigned long m8;
};
struct C_c48720_2 {
    void* m0;
    unsigned long m8;
};
struct C_c48720_3 {
    char _0[0x58];
    C_c48720_4* m58;
};
struct C_c48720_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_c48720::b_c48720() {
    C_c48720_1 fr10;
    C_c48720_2 fr0;
    C_c48720_3* x20_1 = m308;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_c48720_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_c48720_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
__attribute__((used)) void C_c48720::f_c48720() {
    b_c48720();
    sub_0c49b10(0);
}
}

}
// family 0x0c19620 _ZN3per9at_c196208C_c196208f_c19620Ev
// family 0x0c48720 _ZN3per9at_c487208C_c487208f_c48720Ev
