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
namespace at_11b14d0 {
struct C_11b14d0_2;
struct C_11b14d0_1;
struct C_11b14d0;
struct C_11b14d0_2 {
};
struct C_11b14d0_1 {
};
struct C_11b14d0 {
    void sub_11b1130(void*, void*, void*, unsigned);
    void f_11b14d0(void* x1);
    char _0[0xe8];
    C_11b14d0_1 me8;
    char _e9[0x3];
    C_11b14d0_2 mec;
};
void C_11b14d0::f_11b14d0(void* x1) {
    sub_11b1130(x1, &mec, &me8, 1);
}
}

namespace at_11b3690 {
struct C_11b3690;
struct C_11b3690_1;
struct C_11b3690 {
    void f_11b3690(unsigned p1, C_11b3690_1* x2);
    char _0[0x90];
    unsigned long m90;
};
struct C_11b3690_1 {
    char _0[0x68];
    unsigned m68;
};
void C_11b3690::f_11b3690(unsigned p1, C_11b3690_1* x2) {
    unsigned long x1 = p1;
    *(C_11b3690_1**)((char*)m90 + ((unsigned long)(unsigned)x1 << 3)) = x2;
    x2->m68 = (unsigned)x1;
}
}

namespace at_11b50f0 {
struct C_11b50f0 {
    void sub_11b4670(unsigned long, unsigned long, unsigned, void*);
    void f_11b50f0(void* x1, unsigned long x2, unsigned long x3, void* x4);
};
void C_11b50f0::f_11b50f0(void* x1, unsigned long x2, unsigned long x3, void* x4) {
    sub_11b4670(x2 & 0xffffffff, x3 & 0xffffffff, 0, x4);
}
}

namespace at_11b5100 {
struct C_11b5100 {
    void sub_11b4670(unsigned long, unsigned long, unsigned, void*);
    void f_11b5100(void* x1, unsigned long x2, unsigned long x3, void* x4);
};
void C_11b5100::f_11b5100(void* x1, unsigned long x2, unsigned long x3, void* x4) {
    sub_11b4670(x2 & 0xffffffff, x3 & 0xffffffff, 1, x4);
}
}

namespace at_11b5210 {
struct C_11b5210 {
    void sub_11b5110(unsigned long);
    void f_11b5210(unsigned long p1);
};
void C_11b5210::f_11b5210(unsigned long p1) {
    if ((unsigned)p1 > 0xffffffbf) {
        return;
    }
    sub_11b5110(p1 & 0xffffffff);
}
}

namespace at_11bb4d0 {
struct C_11bb4d0 {
    void f_11bb4d0();
    char _0[0x8];
    void* m8;
    unsigned m10;
};
void C_11bb4d0::f_11bb4d0() {
    m8 = nullptr;
    m10 = 0;
}
}

namespace at_11bb4e0 {
struct C_11bb4e0 {
    void f_11bb4e0(void* x1);
    void* m0;
    void* m8;
    unsigned m10;
};
void C_11bb4e0::f_11bb4e0(void* x1) {
    m0 = x1;
    m8 = nullptr;
    m10 = 0;
}
}

namespace at_11bd0b0 {
struct C_11bd0b0;
struct C_11bd0b0_1;
struct C_11bd0b0 {
    void f_11bd0b0(void* x1);
    char _0[0x6e8];
    C_11bd0b0_1* m6e8;
};
struct C_11bd0b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
void C_11bd0b0::f_11bd0b0(void* x1) {
    m6e8->v5(x1);
}
}

namespace at_11bd4e0 {
float f_11bd4e0(unsigned long x0, unsigned p1) {
    return *(float*)((char*)(x0 + ((unsigned long)p1 << 2)) + 1784);
}
}

namespace at_11bd4f0 {
void f_11bd4f0(unsigned long x0, unsigned p1, float s0) {
    *(float*)((char*)(x0 + ((unsigned long)p1 << 2)) + 1784) = s0;
}
}

}
// family 0x11b14d0 _ZN3per10at_11b14d09C_11b14d09f_11b14d0EPv
// family 0x11b3690 _ZN3per10at_11b36909C_11b36909f_11b3690EjPNS0_11C_11b3690_1E
// family 0x11b50f0 _ZN3per10at_11b50f09C_11b50f09f_11b50f0EPvmmS2_
// family 0x11b5100 _ZN3per10at_11b51009C_11b51009f_11b5100EPvmmS2_
// family 0x11b5210 _ZN3per10at_11b52109C_11b52109f_11b5210Em
// family 0x11bb4d0 _ZN3per10at_11bb4d09C_11bb4d09f_11bb4d0Ev
// family 0x11bb4e0 _ZN3per10at_11bb4e09C_11bb4e09f_11bb4e0EPv
// family 0x11bd0b0 _ZN3per10at_11bd0b09C_11bd0b09f_11bd0b0EPv
// family 0x11bd4e0 _ZN3per10at_11bd4e09f_11bd4e0Emj
// family 0x11bd4f0 _ZN3per10at_11bd4f09f_11bd4f0Emjf
