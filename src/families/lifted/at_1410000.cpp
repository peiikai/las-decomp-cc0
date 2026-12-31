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
namespace at_1412260 {
struct C_1412260;
struct C_1412260_1;
struct C_1412260 {
    void* f_1412260();
    char _0[0x720];
    C_1412260_1* m720;
};
struct C_1412260_1 {
    char _0[0x7b0];
    void* m7b0;
};
void* C_1412260::f_1412260() {
    return m720->m7b0;
}
}

namespace at_1416950 {
struct C_1416950;
struct C_1416950_2;
struct C_1416950_1;
struct C_1416950 {
    void f_1416950(void* x1);
    char _0[0x720];
    C_1416950_1* m720;
};
struct C_1416950_2 {
    void sub_11b0450(void*);
};
struct C_1416950_1 {
    char _0[0x28];
    C_1416950_2 m28;
};
void C_1416950::f_1416950(void* x1) {
    m720->m28.sub_11b0450(x1);
}
}

namespace at_14186e0 {
struct C_14186e0;
struct C_14186e0_1;
struct C_14186e0 {
    unsigned long f_14186e0();
    char _0[0x750];
    C_14186e0_1* m750;
};
struct C_14186e0_1 {
    char _0[0x84];
    unsigned m84;
};
unsigned long C_14186e0::f_14186e0() {
    return (unsigned long)m750->m84;
}
}

namespace at_1418780 {
struct C_1418780;
struct C_1418780_2;
struct C_1418780_1;
struct C_1418780 {
    void* f_1418780();
    char _0[0x720];
    C_1418780_1* m720;
};
struct C_1418780_2 {
};
struct C_1418780_1 {
    char _0[0x78c];
    C_1418780_2 m78c;
};
void* C_1418780::f_1418780() {
    return &m720->m78c;
}
}

namespace at_1418790 {
struct C_1418790;
struct C_1418790_1;
struct C_1418790 {
    float f_1418790();
    char _0[0x750];
    C_1418790_1* m750;
};
struct C_1418790_1 {
    char _0[0x78];
    float m78;
};
float C_1418790::f_1418790() {
    return m750->m78;
}
}

namespace at_141af90 {
struct C_141af90;
struct C_141af90_1;
struct C_141af90_2;
struct C_141af90 {
    void f_141af90(void* x1);
    char _0[0x720];
    C_141af90_1* m720;
};
struct C_141af90_1 {
    char _0[0x6e8];
    C_141af90_2* m6e8;
};
struct C_141af90_2 {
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
    virtual void v13(void*);
};
void C_141af90::f_141af90(void* x1) {
    m720->m6e8->v13(x1);
}
}

namespace at_141afb0 {
struct C_141afb0;
struct C_141afb0_1;
struct C_141afb0_2;
struct C_141afb0 {
    void f_141afb0(void* x1);
    char _0[0x720];
    C_141afb0_1* m720;
};
struct C_141afb0_1 {
    char _0[0x6e8];
    C_141afb0_2* m6e8;
};
struct C_141afb0_2 {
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
    virtual void v14(void*);
};
void C_141afb0::f_141afb0(void* x1) {
    m720->m6e8->v14(x1);
}
}

namespace at_141afd0 {
struct C_141afd0;
struct C_141afd0_1;
struct C_141afd0_2;
struct C_141afd0 {
    void f_141afd0(void* x1);
    char _0[0x720];
    C_141afd0_1* m720;
};
struct C_141afd0_1 {
    char _0[0x6e8];
    C_141afd0_2* m6e8;
};
struct C_141afd0_2 {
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
    virtual void v15(void*);
};
void C_141afd0::f_141afd0(void* x1) {
    m720->m6e8->v15(x1);
}
}

namespace at_141b200 {
struct C_141b200;
struct C_141b200_1;
struct C_141b200 {
    unsigned long f_141b200();
    char _0[0x8];
    C_141b200_1* m8;
};
struct C_141b200_1 {
    char _0[0x830];
    unsigned m830;
};
unsigned long C_141b200::f_141b200() {
    return (unsigned long)m8->m830;
}
}

namespace at_141d960 {
struct C_141d960;
struct C_141d960_1;
struct C_141d960 {
    void f_141d960();
    char _0[0x28];
    void* m28;
    float m30;
    char _34[0x4];
    C_141d960_1* m38;
    void* m40;
};
struct C_141d960_1 {
    void sub_13f08c0(void*, void*, float);
};
void C_141d960::f_141d960() {
    float s0_1 = m30;
    C_141d960_1* x8_1 = m38;
    void* x2_1 = m40;
    x8_1->sub_13f08c0(m28, x2_1, s0_1);
}
}

namespace at_141f8a0 {
struct C_141f8a0;
struct C_141f8a0_1;
struct C_141f8a0_2;
struct C_141f8a0 {
    void f_141f8a0();
    char _0[0x18];
    void* m18;
    char _20[0x8];
    C_141f8a0_1* m28;
};
struct C_141f8a0_1 {
    char _0[0x1048];
    C_141f8a0_2* m1048;
};
struct C_141f8a0_2 {
    void sub_13fff60(void*);
};
void C_141f8a0::f_141f8a0() {
    C_141f8a0_1* x8_1 = m28;
    void* x1_1 = m18;
    x8_1->m1048->sub_13fff60(x1_1);
}
}

}
// family 0x1412260 _ZN3per10at_14122609C_14122609f_1412260Ev
// family 0x1416950 _ZN3per10at_14169509C_14169509f_1416950EPv
// family 0x14186e0 _ZN3per10at_14186e09C_14186e09f_14186e0Ev
// family 0x1418780 _ZN3per10at_14187809C_14187809f_1418780Ev
// family 0x1418790 _ZN3per10at_14187909C_14187909f_1418790Ev
// family 0x141af90 _ZN3per10at_141af909C_141af909f_141af90EPv
// family 0x141afb0 _ZN3per10at_141afb09C_141afb09f_141afb0EPv
// family 0x141afd0 _ZN3per10at_141afd09C_141afd09f_141afd0EPv
// family 0x141b200 _ZN3per10at_141b2009C_141b2009f_141b200Ev
// family 0x141d960 _ZN3per10at_141d9609C_141d9609f_141d960Ev
// family 0x141f8a0 _ZN3per10at_141f8a09C_141f8a09f_141f8a0Ev
