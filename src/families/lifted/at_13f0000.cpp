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
namespace at_13f1590 {
struct C_13f1590_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
C_13f1590_0* sub_142d6f0();
void f_13f1590(void* x0, void* x1) {
    sub_142d6f0()->v3(x1);
}
}

namespace at_13f3390 {
struct C_13f3390;
struct C_13f3390_1;
struct C_13f3390 {
    void f_13f3390();
    char _0[0xb0];
    C_13f3390_1* mb0;
};
struct C_13f3390_1 {
    char _0[0x1c];
    unsigned char m1c;
};
void C_13f3390::f_13f3390() {
    mb0->m1c = 0;
}
}

namespace at_13f3450 {
struct C_13f3450;
struct C_13f3450_1;
struct C_13f3450 {
    unsigned f_13f3450();
    C_13f3450_1* m0;
};
struct C_13f3450_1 {
    char _0[0x7c];
    unsigned short m7c;
};
unsigned C_13f3450::f_13f3450() {
    return m0->m7c & 1;
}
}

namespace at_13f3460 {
struct C_13f3460;
struct C_13f3460_1;
struct C_13f3460 {
    void f_13f3460(unsigned p1);
    C_13f3460_1* m0;
    char _8[0x26];
    unsigned short m2e;
};
struct C_13f3460_1 {
    char _0[0x7e];
    unsigned short m7e;
};
void C_13f3460::f_13f3460(unsigned p1) {
    unsigned long x1 = p1;
    C_13f3460_1* x8_1 = m0;
    m2e = (unsigned)x1;
    if (x8_1) {
        x8_1->m7e = (unsigned)x1;
    }
}
}

namespace at_13f3bb0 {
struct C_13f3bb0 {
    void f_13f3bb0();
    char _0[0xb4];
    unsigned short mb4;
};
void C_13f3bb0::f_13f3bb0() {
    mb4 = mb4 | 4;
}
}

namespace at_13f45a0 {
struct C_13f45a0;
struct C_13f45a0_1;
struct C_13f45a0_2;
struct C_13f45a0 {
    void f_13f45a0();
    char _0[0x40];
    C_13f45a0_1* m40;
    char _48[0x68];
    unsigned mb0;
};
struct C_13f45a0_1 {
    char _0[0x748];
    C_13f45a0_2* m748;
};
struct C_13f45a0_2 {
    void sub_11b2fb0(unsigned);
};
void C_13f45a0::f_13f45a0() {
    m40->m748->sub_11b2fb0(mb0);
}
}

namespace at_13f4c20 {
struct C_13f4c20 {
    void f_13f4c20();
    char _0[0x90];
    void* m90;
    unsigned m98;
    char _9c[0x4];
    void* ma0;
    unsigned ma8;
};
void C_13f4c20::f_13f4c20() {
    ma0 = nullptr;
    ma8 = 0;
    m90 = nullptr;
    m98 = 0;
}
}

namespace at_13f5e40 {
struct C_13f5e40;
struct C_13f5e40_1;
struct C_13f5e40 {
    void f_13f5e40(void* x1, void* x2);
    char _0[0x50];
    C_13f5e40_1* m50;
};
struct C_13f5e40_1 {
    void sub_13f9cb0(void*, void*);
};
void C_13f5e40::f_13f5e40(void* x1, void* x2) {
    C_13f5e40_1* x0_1 = m50;
    if (x0_1) {
        x0_1->sub_13f9cb0(x1, x2);
        return;
    }
}
}

namespace at_13f5e90 {
struct C_13f5e90;
struct C_13f5e90_1;
struct C_13f5e90_2;
struct C_13f5e90 {
    void f_13f5e90(C_13f5e90_1* x1, C_13f5e90_2* x2);
    char _0[0x44];
    unsigned m44;
    unsigned m48;
};
struct C_13f5e90_1 {
    unsigned m0;
};
struct C_13f5e90_2 {
    unsigned m0;
};
void C_13f5e90::f_13f5e90(C_13f5e90_1* x1, C_13f5e90_2* x2) {
    x1->m0 = m44;
    x2->m0 = m48;
}
}

namespace at_13f5eb0 {
struct C_13f5eb0;
struct C_13f5eb0_1;
struct C_13f5eb0 {
    void f_13f5eb0(float s0);
    char _0[0x4c];
    float m4c;
    C_13f5eb0_1* m50;
};
struct C_13f5eb0_1 {
    char _0[0x50];
    float m50;
};
void C_13f5eb0::f_13f5eb0(float s0) {
    C_13f5eb0_1* x8_1 = m50;
    m4c = s0;
    if (x8_1) {
        x8_1->m50 = s0;
    }
}
}

namespace at_13f5ed0 {
struct C_13f5ed0_0;
struct C_13f5ed0_1;
struct C_13f5ed0_0 {
    C_13f5ed0_1* m0;
};
struct C_13f5ed0_1 {
    char _0[0x28];
    unsigned long m28;
};
extern C_13f5ed0_0 data_1c961e8;
unsigned long f_13f5ed0(unsigned long x0) {
    return (unsigned long)((unsigned long)((char*)x0 + data_1c961e8.m0->m28));
}
}

namespace at_13f5ef0 {
struct C_13f5ef0 {
    void f_13f5ef0();
    unsigned short m0;
};
void C_13f5ef0::f_13f5ef0() {
    m0 = m0 | 1;
}
}

namespace at_13f9c00 {
struct C_13f9c00 {
    unsigned f_13f9c00();
    char _0[0x88];
    unsigned char m88;
};
unsigned C_13f9c00::f_13f9c00() {
    return m88 >> 3 & 1;
}
}

namespace at_13fac60 {
struct C_13fac60;
struct C_13fac60_1;
struct C_13fac60_3;
struct C_13fac60_2;
struct C_13fac60 {
    void f_13fac60();
    void* m0;
};
struct C_13fac60_1 {
    C_13fac60_2* m0;
};
struct C_13fac60_3 {
};
struct C_13fac60_2 {
    char _0[0x10];
    C_13fac60_3 m10;
};
extern C_13fac60_1 data_1c967e8;
void C_13fac60::f_13fac60() {
    m0 = &data_1c967e8.m0->m10;
}
}

namespace at_13fad80 {
struct C_13fad80 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    void f_13fad80();
};
void C_13fad80::f_13fad80() {
    v2(nullptr);
}
}

}
// family 0x13f1590 _ZN3per10at_13f15909f_13f1590EPvS1_
// family 0x13f3390 _ZN3per10at_13f33909C_13f33909f_13f3390Ev
// family 0x13f3450 _ZN3per10at_13f34509C_13f34509f_13f3450Ev
// family 0x13f3460 _ZN3per10at_13f34609C_13f34609f_13f3460Ej
// family 0x13f3bb0 _ZN3per10at_13f3bb09C_13f3bb09f_13f3bb0Ev
// family 0x13f45a0 _ZN3per10at_13f45a09C_13f45a09f_13f45a0Ev
// family 0x13f4c20 _ZN3per10at_13f4c209C_13f4c209f_13f4c20Ev
// family 0x13f5e40 _ZN3per10at_13f5e409C_13f5e409f_13f5e40EPvS2_
// family 0x13f5e90 _ZN3per10at_13f5e909C_13f5e909f_13f5e90EPNS0_11C_13f5e90_1EPNS0_11C_13f5e90_2E
// family 0x13f5eb0 _ZN3per10at_13f5eb09C_13f5eb09f_13f5eb0Ef
// family 0x13f5ed0 _ZN3per10at_13f5ed09f_13f5ed0Em
// family 0x13f5ef0 _ZN3per10at_13f5ef09C_13f5ef09f_13f5ef0Ev
// family 0x13f9c00 _ZN3per10at_13f9c009C_13f9c009f_13f9c00Ev
// family 0x13fac60 _ZN3per10at_13fac609C_13fac609f_13fac60Ev
// family 0x13fad80 _ZN3per10at_13fad809C_13fad809f_13fad80Ev
