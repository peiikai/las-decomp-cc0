// level: O3 no-exceptions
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
namespace at_1190b80 {
struct C_1190b80;
struct C_1190b80_1;
struct C_1190b80_2;
struct C_1190b80_3;
struct C_1190b80_4;
struct C_1190b80 {
    unsigned f_1190b80();
    char _0[0x238];
    C_1190b80_1* m238;
};
struct C_1190b80_1 {
    char _0[0x340];
    C_1190b80_2* m340;
    C_1190b80_3* m348;
    C_1190b80_4* m350;
};
struct C_1190b80_2 {
    char _0[0x10c];
    unsigned m10c;
    unsigned m110;
};
struct C_1190b80_3 {
    char _0[0x10c];
    unsigned m10c;
    unsigned m110;
};
struct C_1190b80_4 {
    char _0[0x10c];
    unsigned m10c;
    unsigned m110;
};
unsigned C_1190b80::f_1190b80() {
    unsigned x0_2;
    C_1190b80_1* x8_1 = m238;
    C_1190b80_2* x9_1 = x8_1->m340;
    if (!x9_1 || x9_1->m10c == 0xffffffff && x9_1->m110 == 0xffffffff) {
        x0_2 = 0;
    } else {
        x0_2 = 1;
    }
    C_1190b80_3* x9_3 = x8_1->m348;
    if (x9_3 && (x9_3->m10c != 0xffffffff || x9_3->m110 != 0xffffffff)) {
        x0_2 = 1;
    }
    C_1190b80_4* x8_2 = x8_1->m350;
    if (!x8_2 || x8_2->m10c == 0xffffffff && x8_2->m110 == 0xffffffff) {
        return x0_2;
    }
    return 1;
}
}

namespace at_1190c10 {
struct C_1190c10;
struct C_1190c10_1;
struct C_1190c10_2;
struct C_1190c10_3;
struct C_1190c10_4;
struct C_1190c10 {
    unsigned f_1190c10();
    char _0[0x238];
    C_1190c10_1* m238;
};
struct C_1190c10_1 {
    char _0[0x340];
    C_1190c10_2* m340;
    C_1190c10_3* m348;
    C_1190c10_4* m350;
};
struct C_1190c10_2 {
    char _0[0x114];
    unsigned m114;
    unsigned m118;
};
struct C_1190c10_3 {
    char _0[0x114];
    unsigned m114;
    unsigned m118;
};
struct C_1190c10_4 {
    char _0[0x114];
    unsigned m114;
    unsigned m118;
};
unsigned C_1190c10::f_1190c10() {
    unsigned x0_2;
    C_1190c10_1* x8_1 = m238;
    C_1190c10_2* x9_1 = x8_1->m340;
    if (!x9_1 || x9_1->m114 == 0xffffffff && x9_1->m118 == 0xffffffff) {
        x0_2 = 0;
    } else {
        x0_2 = 1;
    }
    C_1190c10_3* x9_3 = x8_1->m348;
    if (x9_3 && (x9_3->m114 != 0xffffffff || x9_3->m118 != 0xffffffff)) {
        x0_2 = 1;
    }
    C_1190c10_4* x8_2 = x8_1->m350;
    if (!x8_2 || x8_2->m114 == 0xffffffff && x8_2->m118 == 0xffffffff) {
        return x0_2;
    }
    return 1;
}
}

namespace at_119d170 {
struct C_119d170_0;
struct C_119d170_1;
struct C_119d170_0 {
    char _0[0x154];
    unsigned m154;
    unsigned m158;
};
struct C_119d170_1 {
    void sub_113fe40(unsigned, unsigned, void*, void*);
};
unsigned f_119d170(unsigned long x0, C_119d170_1* x1, unsigned p2, void* x3, void* x4) {
    unsigned x0_3;
    unsigned x1_1;
    unsigned x22_1;
    C_119d170_0* x8_1;
    x8_1 = (C_119d170_0*)((char*)x0 + ((unsigned long)p2 << 3));
    x1_1 = x8_1->m154;
    x22_1 = x8_1->m158;
    if (x1_1 != 0xffffffff) {
        x1->sub_113fe40(x1_1, 0, x3, x4);
        x0_3 = 1;
    } else {
        x0_3 = 0;
    }
    if (x22_1 != 0xffffffff) {
        x1->sub_113fe40(x22_1, 4, x3, x4);
        x0_3 = 1;
    }
    return x0_3;
}
}

namespace at_119dbc0 {
struct C_119dbc0;
struct C_119dbc0_1;
struct C_119dbc0_2;
struct C_119dbc0_3;
struct C_119dbc0_4;
struct C_119dbc0_5;
struct C_119dbc0_6;
struct C_119dbc0 {
    unsigned f_119dbc0();
    char _0[0x8];
    C_119dbc0_2* m8;
    C_119dbc0_1* m10;
    char _18[0x8];
    int m20;
};
struct C_119dbc0_1 {
    char _0[0xa0];
    C_119dbc0_5* ma0;
    char _a8[0x148];
    unsigned long m1f0;
    char _1f8[0x220];
    C_119dbc0_3* m418;
};
struct C_119dbc0_2 {
    char _0[0x20];
    V4 m20;
    char _30[0x44];
    unsigned m74;
    char _78[0x10];
    unsigned m88;
};
struct C_119dbc0_3 {
    char _0[0x28];
    unsigned m28;
    unsigned m2c;
};
struct C_119dbc0_4 {
    C_119dbc0_6* m0;
};
struct C_119dbc0_5 {
    char _0[0x752];
    unsigned char m752;
};
struct C_119dbc0_6 {
    C_119dbc0_2* sub_119e200(void*);
};
extern __attribute__((visibility("default"))) C_119dbc0_4 slot_1c95c48;
unsigned C_119dbc0::f_119dbc0() {
    C_119dbc0_1* x1_1 = m10;
    if (x1_1->ma0->m752 != 0) {
        return 0;
    }
    C_119dbc0_2* x0_3 = slot_1c95c48.m0->sub_119e200(x1_1);
    if (x0_3) {
        x0_3->m88 = 0;
        C_119dbc0_1* x8_5 = m10;
        m8 = x0_3;
        C_119dbc0_3* x8_6 = x8_5->m418;
        unsigned x9_1 = x8_6->m28;
        unsigned x10_1 = x8_6->m2c;
        x0_3->m74 = x10_1 - (unsigned)((int)x10_1 / (int)x9_1) * x9_1;
        unsigned x10_2 = x8_6->m2c;
        x8_6->m2c = ((int)(x10_2 + 1) >= (int)x8_6->m28 ? 0 : x10_2 + 1);
        x0_3->m20 = *(V4*)((char*)m10->m1f0 + ((long)m20 << 4));
        x0_3 = (C_119dbc0_2*)1;
    }
    return (unsigned)(unsigned long)x0_3;
}
}

}
// family 0x1190b80 _ZN3per10at_1190b809C_1190b809f_1190b80Ev
// family 0x1190c10 _ZN3per10at_1190c109C_1190c109f_1190c10Ev
// family 0x119d170 _ZN3per10at_119d1709f_119d170EmPNS0_11C_119d170_1EjPvS3_
// family 0x119dbc0 _ZN3per10at_119dbc09C_119dbc09f_119dbc0Ev
