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
namespace at_11d7e90 {
struct C_11d7e90;
struct C_11d7e90_1;
struct C_11d7e90 {
    unsigned long f_11d7e90();
    char _0[0x88];
    C_11d7e90_1* m88;
};
struct C_11d7e90_1 {
    char _0[0x4];
    unsigned m4;
};
unsigned long C_11d7e90::f_11d7e90() {
    return (unsigned long)m88->m4;
}
}

namespace at_11d7ff0 {
struct C_11d7ff0;
struct C_11d7ff0_1;
struct C_11d7ff0 {
    void f_11d7ff0(void* x1, unsigned p2);
    char _0[0x88];
    C_11d7ff0_1* m88;
};
struct C_11d7ff0_1 {
    void sub_11d5f70(void*, unsigned);
};
void C_11d7ff0::f_11d7ff0(void* x1, unsigned p2) {
    m88->sub_11d5f70(x1, p2 & 1);
}
}

namespace at_11d8730 {
struct C_11d8730;
struct C_11d8730_1;
struct C_11d8730 {
    unsigned long f_11d8730();
    char _0[0x88];
    C_11d8730_1* m88;
};
struct C_11d8730_1 {
    char _0[0x14a0];
    unsigned m14a0;
};
unsigned long C_11d8730::f_11d8730() {
    return (unsigned long)m88->m14a0;
}
}

namespace at_11d8740 {
struct C_11d8740;
struct C_11d8740_1;
struct C_11d8740 {
    void* f_11d8740();
    char _0[0x88];
    C_11d8740_1* m88;
};
struct C_11d8740_1 {
    char _0[0x1498];
    void* m1498;
};
void* C_11d8740::f_11d8740() {
    return m88->m1498;
}
}

namespace at_11dadb0 {
struct C_11dadb0_1;
struct C_11dadb0;
struct C_11dadb0_1 {
};
struct C_11dadb0 {
    void f_11dadb0();
    char _0[0x160];
    C_11dadb0_1 m160;
    char _161[0x4f];
    void* m1b0;
    char _1b8[0x8];
    unsigned m1c0;
};
void sub_11dd690(unsigned, void*, void*);
void C_11dadb0::f_11dadb0() {
    sub_11dd690(m1c0, m1b0, &m160);
}
}

namespace at_11dc700 {
struct C_11dc700_0 {
    void* m0;
    unsigned char m8;
};
unsigned long f_11dc700(void* x0, C_11dc700_0* x1) {
    x1->m0 = nullptr;
    x1->m8 = 0;
    return 1;
}
}

namespace at_11de420 {
struct C_11de420_0 {
    unsigned m0;
};
extern C_11de420_0 data_1cd89e4;
unsigned long f_11de420() {
    unsigned long x0_1 = data_1cd89e4.m0;
    data_1cd89e4.m0 = (unsigned)x0_1 + 1;
    return x0_1;
}
}

namespace at_11df8b0 {
struct C_11df8b0_0;
struct C_11df8b0_1;
struct C_11df8b0_2;
struct C_11df8b0_3;
struct C_11df8b0_4;
struct C_11df8b0_5;
struct C_11df8b0_6;
struct C_11df8b0_7;
struct C_11df8b0_8;
struct C_11df8b0_9;
struct C_11df8b0_10;
struct C_11df8b0_11;
struct C_11df8b0_12;
struct C_11df8b0_13;
struct C_11df8b0_14;
struct C_11df8b0_15;
struct C_11df8b0_16;
struct C_11df8b0_17;
struct C_11df8b0_18;
struct C_11df8b0_19;
struct C_11df8b0_20;
struct C_11df8b0_21;
struct C_11df8b0_22;
struct C_11df8b0_23;
struct C_11df8b0_24;
struct C_11df8b0_25;
struct C_11df8b0_26;
struct C_11df8b0_27;
struct C_11df8b0_28;
struct C_11df8b0_29;
struct C_11df8b0_30;
struct C_11df8b0_31;
struct C_11df8b0_32;
struct C_11df8b0_33;
struct C_11df8b0_34;
struct C_11df8b0_35;
struct C_11df8b0_0 {
    unsigned char m0;
};
struct C_11df8b0_1 {
    unsigned char m0;
};
struct C_11df8b0_2 {
    unsigned char m0;
};
struct C_11df8b0_3 {
    unsigned char m0;
};
struct C_11df8b0_4 {
    unsigned char m0;
};
struct C_11df8b0_5 {
    unsigned char m0;
};
struct C_11df8b0_6 {
    unsigned char m0;
};
struct C_11df8b0_7 {
    unsigned long m0;
    void* m8;
};
struct C_11df8b0_8 {
    unsigned char m0;
};
struct C_11df8b0_9 {
    unsigned long m0;
    unsigned long m8;
};
struct C_11df8b0_10 {
    unsigned char m0;
};
struct C_11df8b0_11 {
    unsigned m0;
};
struct C_11df8b0_12 {
    C_11df8b0_0* m0;
};
struct C_11df8b0_13 {
    C_11df8b0_30* m0;
};
struct C_11df8b0_14 {
    C_11df8b0_1* m0;
};
struct C_11df8b0_15 {
    C_11df8b0_31* m0;
};
struct C_11df8b0_16 {
    C_11df8b0_2* m0;
};
struct C_11df8b0_17 {
    C_11df8b0_32* m0;
};
struct C_11df8b0_18 {
    C_11df8b0_3* m0;
};
struct C_11df8b0_19 {
    C_11df8b0_33* m0;
};
struct C_11df8b0_20 {
    C_11df8b0_4* m0;
};
struct C_11df8b0_21 {
    C_11df8b0_34* m0;
};
struct C_11df8b0_22 {
    C_11df8b0_5* m0;
};
struct C_11df8b0_23 {
    C_11df8b0_35* m0;
};
struct C_11df8b0_24 {
    C_11df8b0_6* m0;
};
struct C_11df8b0_25 {
    C_11df8b0_7* m0;
};
struct C_11df8b0_26 {
    C_11df8b0_8* m0;
};
struct C_11df8b0_27 {
    C_11df8b0_9* m0;
};
struct C_11df8b0_28 {
    C_11df8b0_10* m0;
};
struct C_11df8b0_29 {
    C_11df8b0_11* m0;
};
struct C_11df8b0_30 {
    float m0;
};
struct C_11df8b0_31 {
    float m0;
};
struct C_11df8b0_32 {
    float m0;
};
struct C_11df8b0_33 {
    float m0;
};
struct C_11df8b0_34 {
    unsigned m0;
};
struct C_11df8b0_35 {
    unsigned m0;
};
extern C_11df8b0_12 data_1c95ed0;
extern C_11df8b0_13 data_1c95ed8;
extern C_11df8b0_14 data_1c95ee0;
extern C_11df8b0_15 data_1c95ee8;
extern C_11df8b0_16 data_1c95ef0;
extern C_11df8b0_17 data_1c95ef8;
extern C_11df8b0_18 data_1c95f00;
extern C_11df8b0_19 data_1c95f08;
extern C_11df8b0_20 data_1c95f10;
extern C_11df8b0_21 data_1c95f18;
extern C_11df8b0_22 data_1c95f20;
extern C_11df8b0_23 data_1c95f28;
extern C_11df8b0_24 data_1c95f30;
extern C_11df8b0_25 data_1c95f38;
extern C_11df8b0_26 data_1c95f40;
extern C_11df8b0_27 data_1c95f48;
extern C_11df8b0_28 data_1c95f50;
extern C_11df8b0_29 data_1c95f58;
void f_11df8b0() {
    C_11df8b0_0* x8_2 = data_1c95ed0.m0;
    if (!(x8_2->m0 >> 0 & 1)) {
        data_1c95ed8.m0->m0 = -1.0f;
        *(void**)x8_2 = (void*)1;
    }
    C_11df8b0_1* x8_4 = data_1c95ee0.m0;
    if (!(x8_4->m0 >> 0 & 1)) {
        data_1c95ee8.m0->m0 = 0.5f;
        *(void**)x8_4 = (void*)1;
    }
    C_11df8b0_2* x8_6 = data_1c95ef0.m0;
    if (!(x8_6->m0 >> 0 & 1)) {
        data_1c95ef8.m0->m0 = 2.0f;
        *(void**)x8_6 = (void*)1;
    }
    C_11df8b0_3* x8_8 = data_1c95f00.m0;
    if (!(x8_8->m0 >> 0 & 1)) {
        data_1c95f08.m0->m0 = 3.1415927f;
        *(void**)x8_8 = (void*)1;
    }
    C_11df8b0_4* x8_10 = data_1c95f10.m0;
    if (!(x8_10->m0 >> 0 & 1)) {
        data_1c95f18.m0->m0 = 872415232;
        *(void**)x8_10 = (void*)1;
    }
    C_11df8b0_5* x8_12 = data_1c95f20.m0;
    if (!(x8_12->m0 >> 0 & 1)) {
        data_1c95f28.m0->m0 = 2139095039;
        *(void**)x8_12 = (void*)1;
    }
    C_11df8b0_6* x8_14 = data_1c95f30.m0;
    if (!(x8_14->m0 >> 0 & 1)) {
        C_11df8b0_7* x9_27 = data_1c95f38.m0;
        x9_27->m0 = 0xffffffff;
        x9_27->m8 = nullptr;
        *(void**)x8_14 = (void*)1;
    }
    C_11df8b0_8* x8_16 = data_1c95f40.m0;
    if (!(x8_16->m0 >> 0 & 1)) {
        C_11df8b0_9* x9_31 = data_1c95f48.m0;
        x9_31->m0 = 0xfffffffffffffffful;
        x9_31->m8 = 0xffffffff;
        *(void**)x8_16 = (void*)1;
    }
    C_11df8b0_10* x8_18 = data_1c95f50.m0;
    if (!(x8_18->m0 >> 0 & 1)) {
        C_11df8b0_11* x9_35 = data_1c95f58.m0;
        *(void**)x8_18 = (void*)1;
        x9_35->m0 = 1;
    }
}
}

}
// family 0x11d7e90 _ZN3per10at_11d7e909C_11d7e909f_11d7e90Ev
// family 0x11d7ff0 _ZN3per10at_11d7ff09C_11d7ff09f_11d7ff0EPvj
// family 0x11d8730 _ZN3per10at_11d87309C_11d87309f_11d8730Ev
// family 0x11d8740 _ZN3per10at_11d87409C_11d87409f_11d8740Ev
// family 0x11dadb0 _ZN3per10at_11dadb09C_11dadb09f_11dadb0Ev
// family 0x11dc700 _ZN3per10at_11dc7009f_11dc700EPvPNS0_11C_11dc700_0E
// family 0x11de420 _ZN3per10at_11de4209f_11de420Ev
// family 0x11df8b0 _ZN3per10at_11df8b09f_11df8b0Ev
