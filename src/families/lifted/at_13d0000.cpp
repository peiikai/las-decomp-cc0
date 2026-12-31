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
namespace at_13d06f0 {
struct C_13d06f0 {
    unsigned long f_13d06f0(unsigned p1);
    char _0[0x1fa0];
    unsigned long m1fa0;
    unsigned long m1fa8;
};
unsigned long C_13d06f0::f_13d06f0(unsigned p1) {
    return m1fa0 + ((unsigned long)*(unsigned*)((char*)m1fa8 + ((unsigned long)p1 << 2)) << 4);
}
}

namespace at_13d0740 {
struct C_13d0740_1;
struct C_13d0740;
struct C_13d0740_1 {
    void sub_13d0e30(void*);
};
struct C_13d0740 {
    void f_13d0740(void* x1);
    char _0[0x1f90];
    C_13d0740_1 m1f90;
};
void C_13d0740::f_13d0740(void* x1) {
    m1f90.sub_13d0e30(x1);
}
}

namespace at_13d8270 {
struct C_13d8270 {
    unsigned long f_13d8270(unsigned p1);
    char _0[0x1eb0];
    unsigned long m1eb0;
    unsigned long m1eb8;
};
unsigned long C_13d8270::f_13d8270(unsigned p1) {
    return m1eb0 + ((unsigned long)*(unsigned*)((char*)m1eb8 + ((unsigned long)p1 << 2)) << 4);
}
}

namespace at_13d82c0 {
struct C_13d82c0_1;
struct C_13d82c0;
struct C_13d82c0_1 {
    void sub_13d0e30(void*);
};
struct C_13d82c0 {
    void f_13d82c0(void* x1);
    char _0[0x1ea0];
    C_13d82c0_1 m1ea0;
};
void C_13d82c0::f_13d82c0(void* x1) {
    m1ea0.sub_13d0e30(x1);
}
}

namespace at_13df760 {
struct C_13df760;
struct C_13df760_1;
struct C_13df760 {
    void f_13df760();
    C_13df760_1* m0;
};
struct C_13df760_1 {
    void sub_13e0350();
};
void C_13df760::f_13df760() {
    C_13df760_1* x0_1 = m0;
    if (x0_1) {
        x0_1->sub_13e0350();
        return;
    }
}
}

namespace at_13df770 {
struct C_13df770;
struct C_13df770_1;
struct C_13df770 {
    C_13df770_1 f_13df770();
    char _0[0x4c];
    unsigned m4c;
};
struct C_13df770_1 {
    C_13df770_1() {}
    C_13df770_1(const C_13df770_1&);
    unsigned short m0;
};
C_13df770_1 C_13df770::f_13df770() {
    C_13df770_1 result;
    result.m0 = m4c;
    return result;
}
}

namespace at_13df820 {
struct C_13df820 {
    void f_13df820();
    char _0[0x4c];
    unsigned m4c;
};
void C_13df820::f_13df820() {
    m4c = m4c & 0xffffffbf;
}
}

namespace at_13df830 {
struct C_13df830;
struct C_13df830_1;
struct C_13df830 {
    C_13df830_1 f_13df830();
    char _0[0x88];
    unsigned short m88;
};
struct C_13df830_1 {
    C_13df830_1() {}
    C_13df830_1(const C_13df830_1&);
    unsigned short m0;
};
C_13df830_1 C_13df830::f_13df830() {
    C_13df830_1 result;
    result.m0 = m88;
    return result;
}
}

namespace at_13df840 {
struct C_13df840;
struct C_13df840_1;
struct C_13df840 {
    void f_13df840(C_13df840_1* x1);
    char _0[0x88];
    unsigned short m88;
};
struct C_13df840_1 {
    unsigned short m0;
};
void C_13df840::f_13df840(C_13df840_1* x1) {
    m88 = x1->m0;
}
}

}
// family 0x13d06f0 _ZN3per10at_13d06f09C_13d06f09f_13d06f0Ej
// family 0x13d0740 _ZN3per10at_13d07409C_13d07409f_13d0740EPv
// family 0x13d8270 _ZN3per10at_13d82709C_13d82709f_13d8270Ej
// family 0x13d82c0 _ZN3per10at_13d82c09C_13d82c09f_13d82c0EPv
// family 0x13df760 _ZN3per10at_13df7609C_13df7609f_13df760Ev
// family 0x13df770 _ZN3per10at_13df7709C_13df7709f_13df770Ev
// family 0x13df820 _ZN3per10at_13df8209C_13df8209f_13df820Ev
// family 0x13df830 _ZN3per10at_13df8309C_13df8309f_13df830Ev
// family 0x13df840 _ZN3per10at_13df8409C_13df8409f_13df840EPNS0_11C_13df840_1E
