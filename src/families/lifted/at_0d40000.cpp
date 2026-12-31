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
#include "lib/vec.h"

namespace per {
namespace at_d42cd0 {
struct C_d42cd0_0;
struct C_d42cd0_1;
struct C_d42cd0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42cd0_1 {
    char _0[0x1340];
    C_d42cd0_0* m1340;
};
void sub_0dcb710(unsigned);
void f_d42cd0(unsigned long x0) {
    C_d42cd0_0* x0_2;
    C_d42cd0_0* x0_3;
    C_d42cd0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42cd0_0*)::operator new(880);
    cw.on = true;
    sub_0dcb710((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d42cd0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42d40 {
struct C_d42d40_0;
struct C_d42d40_1;
struct C_d42d40_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42d40_1 {
    char _0[0x1340];
    C_d42d40_0* m1340;
};
void sub_0dc1c30(unsigned, void*);
void f_d42d40(unsigned long x0, void* x1) {
    C_d42d40_0* x0_2;
    C_d42d40_0* x0_3;
    C_d42d40_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42d40_0*)::operator new(576);
    cw.on = true;
    sub_0dc1c30((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d42d40_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42dc0 {
struct C_d42dc0_0;
struct C_d42dc0_1;
struct C_d42dc0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42dc0_1 {
    char _0[0x1340];
    C_d42dc0_0* m1340;
};
void sub_0de11f0(unsigned, void*);
void f_d42dc0(unsigned long x0, void* x1) {
    C_d42dc0_0* x0_2;
    C_d42dc0_0* x0_3;
    C_d42dc0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42dc0_0*)::operator new(208);
    cw.on = true;
    sub_0de11f0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d42dc0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42e40 {
struct C_d42e40_0;
struct C_d42e40_1;
struct C_d42e40_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42e40_1 {
    char _0[0x1340];
    C_d42e40_0* m1340;
};
void sub_0dad340(unsigned, void*);
void f_d42e40(unsigned long x0, void* x1) {
    C_d42e40_0* x0_2;
    C_d42e40_0* x0_3;
    C_d42e40_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42e40_0*)::operator new(704);
    cw.on = true;
    sub_0dad340((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d42e40_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42ec0 {
struct C_d42ec0_0;
struct C_d42ec0_1;
struct C_d42ec0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42ec0_1 {
    char _0[0x1340];
    C_d42ec0_0* m1340;
};
void sub_0de6f90(unsigned);
void f_d42ec0(unsigned long x0) {
    C_d42ec0_0* x0_2;
    C_d42ec0_0* x0_3;
    C_d42ec0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42ec0_0*)::operator new(88);
    cw.on = true;
    sub_0de6f90((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d42ec0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42f30 {
struct C_d42f30_0;
struct C_d42f30_1;
struct C_d42f30_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42f30_1 {
    char _0[0x1340];
    C_d42f30_0* m1340;
};
void sub_0dd7d50(unsigned);
void f_d42f30(unsigned long x0) {
    C_d42f30_0* x0_2;
    C_d42f30_0* x0_3;
    C_d42f30_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42f30_0*)::operator new(96);
    cw.on = true;
    sub_0dd7d50((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d42f30_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d42fa0 {
struct C_d42fa0_0;
struct C_d42fa0_1;
struct C_d42fa0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d42fa0_1 {
    char _0[0x1340];
    C_d42fa0_0* m1340;
};
void sub_0dd8150(unsigned);
void f_d42fa0(unsigned long x0) {
    C_d42fa0_0* x0_2;
    C_d42fa0_0* x0_3;
    C_d42fa0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d42fa0_0*)::operator new(144);
    cw.on = true;
    sub_0dd8150((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d42fa0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43080 {
struct C_d43080_0;
struct C_d43080_1;
struct C_d43080_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43080_1 {
    char _0[0x1340];
    C_d43080_0* m1340;
};
void sub_0d9e2a0(unsigned, void*);
void f_d43080(unsigned long x0, void* x1) {
    C_d43080_0* x0_2;
    C_d43080_0* x0_3;
    C_d43080_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43080_0*)::operator new(352);
    cw.on = true;
    sub_0d9e2a0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43080_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43100 {
struct C_d43100_0;
struct C_d43100_1;
struct C_d43100_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43100_1 {
    char _0[0x1340];
    C_d43100_0* m1340;
};
void sub_0da54c0(unsigned, void*);
void f_d43100(unsigned long x0, void* x1) {
    C_d43100_0* x0_2;
    C_d43100_0* x0_3;
    C_d43100_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43100_0*)::operator new(800);
    cw.on = true;
    sub_0da54c0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43100_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43180 {
struct C_d43180_0;
struct C_d43180_1;
struct C_d43180_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43180_1 {
    char _0[0x1340];
    C_d43180_0* m1340;
};
void sub_0db7530(unsigned, void*);
void f_d43180(unsigned long x0, void* x1) {
    C_d43180_0* x0_2;
    C_d43180_0* x0_3;
    C_d43180_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43180_0*)::operator new(672);
    cw.on = true;
    sub_0db7530((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43180_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43200 {
struct C_d43200_0;
struct C_d43200_1;
struct C_d43200_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43200_1 {
    char _0[0x1340];
    C_d43200_0* m1340;
};
void sub_0da1120(unsigned);
void f_d43200(unsigned long x0) {
    C_d43200_0* x0_2;
    C_d43200_0* x0_3;
    C_d43200_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43200_0*)::operator new(416);
    cw.on = true;
    sub_0da1120((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43200_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d432e0 {
struct C_d432e0_0;
struct C_d432e0_1;
struct C_d432e0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d432e0_1 {
    char _0[0x1340];
    C_d432e0_0* m1340;
};
void sub_0dd6350(unsigned);
void f_d432e0(unsigned long x0) {
    C_d432e0_0* x0_2;
    C_d432e0_0* x0_3;
    C_d432e0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d432e0_0*)::operator new(160);
    cw.on = true;
    sub_0dd6350((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d432e0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43450 {
struct C_d43450_0;
struct C_d43450_1;
struct C_d43450_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43450_1 {
    char _0[0x1340];
    C_d43450_0* m1340;
};
void sub_0dd43b0(unsigned);
void f_d43450(unsigned long x0) {
    C_d43450_0* x0_2;
    C_d43450_0* x0_3;
    C_d43450_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43450_0*)::operator new(208);
    cw.on = true;
    sub_0dd43b0((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43450_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43530 {
struct C_d43530;
struct C_d43530_1;
struct C_d43530_3;
struct C_d43530_2;
struct C_d43530 {
    void f_d43530();
    char _0[0x13d0];
    C_d43530_1* m13d0;
};
struct TC_d43530_1 {
    virtual void v0();
    virtual void v1();
};
struct C_d43530_1 {
    C_d43530_2* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned char m28;
};
struct C_d43530_3 {
};
struct C_d43530_2 {
    char _0[0xa8];
    C_d43530_3 ma8;
};
extern C_d43530_2 data_1c1c3b0;
void C_d43530::f_d43530() {
    C_d43530_1* x0_2 = (C_d43530_1*)::operator new(48);
    x0_2->m28 = 18;
    x0_2->m0 = &data_1c1c3b0;
    x0_2->m18 = nullptr;
    x0_2->m20 = nullptr;
    x0_2->m8 = &data_1c1c3b0.ma8;
    x0_2->m10 = nullptr;
    C_d43530_1* x0_3 = m13d0;
    m13d0 = x0_2;
    if (!x0_3) {
        return;
    }
    ((TC_d43530_1*)x0_3)->v1();
}
}

namespace at_d43610 {
struct C_d43610_0;
struct C_d43610_1;
struct C_d43610_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43610_1 {
    char _0[0x1340];
    C_d43610_0* m1340;
};
void sub_0de73e0(unsigned);
void f_d43610(unsigned long x0) {
    C_d43610_0* x0_2;
    C_d43610_0* x0_3;
    C_d43610_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43610_0*)::operator new(128);
    cw.on = true;
    sub_0de73e0((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43610_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43680 {
struct C_d43680;
struct C_d43680_1;
struct C_d43680 {
    void f_d43680();
    char _0[0x13e8];
    C_d43680_1* m13e8;
};
struct TC_d43680_1 {
    virtual void v0();
    virtual void v1();
};
struct C_d43680_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned char m28;
    char _29[0x27];
    void* m50;
    void* m58;
    unsigned long m60;
    unsigned char m68;
    char _69[0x3];
    unsigned m6c;
    unsigned m70;
    unsigned m74;
};
extern char data_1c1c920;
void C_d43680::f_d43680() {
    C_d43680_1* x0_2 = (C_d43680_1*)::operator new(128);
    x0_2->m0 = &data_1c1c920;
    x0_2->m28 = 21;
    x0_2->m18 = nullptr;
    x0_2->m20 = nullptr;
    x0_2->m8 = ((char*)&data_1c1c920 + 168);
    x0_2->m10 = nullptr;
    x0_2->m58 = nullptr;
    x0_2->m60 = 0x3f80000000000000ul;
    x0_2->m50 = nullptr;
    x0_2->m68 = 0;
    x0_2->m70 = 0;
    x0_2->m74 = 0;
    x0_2->m6c = 0;
    C_d43680_1* x0_3 = m13e8;
    m13e8 = x0_2;
    if (!x0_3) {
        return;
    }
    ((TC_d43680_1*)x0_3)->v1();
}
}

namespace at_d43700 {
struct C_d43700_0;
struct C_d43700_1;
struct C_d43700_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43700_1 {
    char _0[0x1340];
    C_d43700_0* m1340;
};
void sub_0dab800(unsigned);
void f_d43700(unsigned long x0) {
    C_d43700_0* x0_2;
    C_d43700_0* x0_3;
    C_d43700_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43700_0*)::operator new(176);
    cw.on = true;
    sub_0dab800((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43700_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43770 {
struct C_d43770_0;
struct C_d43770_1;
struct C_d43770_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43770_1 {
    char _0[0x1340];
    C_d43770_0* m1340;
};
void sub_0d95f90(unsigned);
void f_d43770(unsigned long x0) {
    C_d43770_0* x0_2;
    C_d43770_0* x0_3;
    C_d43770_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43770_0*)::operator new(240);
    cw.on = true;
    sub_0d95f90((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43770_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d438c0 {
struct C_d438c0_0;
struct C_d438c0_1;
struct C_d438c0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d438c0_1 {
    char _0[0x1340];
    C_d438c0_0* m1340;
};
void sub_0dbb250(unsigned, void*);
void f_d438c0(unsigned long x0, void* x1) {
    C_d438c0_0* x0_2;
    C_d438c0_0* x0_3;
    C_d438c0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d438c0_0*)::operator new(784);
    cw.on = true;
    sub_0dbb250((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d438c0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43940 {
struct C_d43940_0;
struct C_d43940_1;
struct C_d43940_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43940_1 {
    char _0[0x1340];
    C_d43940_0* m1340;
};
void sub_0dd2cb0(unsigned, void*);
void f_d43940(unsigned long x0, void* x1) {
    C_d43940_0* x0_2;
    C_d43940_0* x0_3;
    C_d43940_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43940_0*)::operator new(160);
    cw.on = true;
    sub_0dd2cb0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43940_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43aa0 {
struct C_d43aa0_0;
struct C_d43aa0_1;
struct C_d43aa0_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43aa0_1 {
    char _0[0x1340];
    C_d43aa0_0* m1340;
};
void sub_0ddc910(unsigned, void*);
void f_d43aa0(unsigned long x0, void* x1) {
    C_d43aa0_0* x0_2;
    C_d43aa0_0* x0_3;
    C_d43aa0_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43aa0_0*)::operator new(464);
    cw.on = true;
    sub_0ddc910((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43aa0_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43b90 {
struct C_d43b90_0;
struct C_d43b90_1;
struct C_d43b90_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43b90_1 {
    char _0[0x1340];
    C_d43b90_0* m1340;
};
void sub_0dd9f80(unsigned);
void f_d43b90(unsigned long x0) {
    C_d43b90_0* x0_2;
    C_d43b90_0* x0_3;
    C_d43b90_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43b90_0*)::operator new(224);
    cw.on = true;
    sub_0dd9f80((unsigned)(unsigned long)x0_2);
    cw.on = false;
    x8_2 = (C_d43b90_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43c00 {
struct C_d43c00_0;
struct C_d43c00_1;
struct C_d43c00_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43c00_1 {
    char _0[0x1340];
    C_d43c00_0* m1340;
};
void sub_0d9a3e0(unsigned, void*);
void f_d43c00(unsigned long x0, void* x1) {
    C_d43c00_0* x0_2;
    C_d43c00_0* x0_3;
    C_d43c00_1* x8_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d43c00_0*)::operator new(448);
    cw.on = true;
    sub_0d9a3e0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x8_2 = (C_d43c00_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43c80 {
struct C_d43c80_0;
struct C_d43c80_1;
struct C_d43c80_0 {
    virtual void v0();
    virtual void v1();
    char _8[0x20];
    unsigned char m28;
};
struct C_d43c80_1 {
    char _0[0x1340];
    C_d43c80_0* m1340;
};
void sub_0db21f0(unsigned);
void f_d43c80(unsigned long x0) {
    C_d43c80_0* x0_2 = (C_d43c80_0*)::operator new(1248);
    sub_0db21f0((unsigned)(unsigned long)x0_2);
    C_d43c80_1* x8_2 = (C_d43c80_1*)(x0 + ((unsigned long)x0_2->m28 << 3));
    C_d43c80_0* x0_3 = x8_2->m1340;
    x8_2->m1340 = x0_2;
    if (!x0_3) {
        return;
    }
    x0_3->v1();
}
}

namespace at_d43d50 {
struct C_d43d50;
struct C_d43d50_1;
struct C_d43d50 {
    void sub_0d43de0(unsigned long);
    void f_d43d50();
    C_d43d50_1* m0;
    C_d43d50_1* m8;
};
struct C_d43d50_1 {
    char _0[0x8];
    Owner* m8;
};
void C_d43d50::f_d43d50() {
    C_d43d50_1* x20_1 = m0;
    C_d43d50_1* x8_1 = m8;
    unsigned long x10_1 = (unsigned long)x8_1 - (unsigned long)x20_1;
    unsigned long x9_1 = (long)x10_1 >> 4;
    if (x9_1 <= 2) {
        sub_0d43de0(3 - x9_1);
        return;
    }
    if (x10_1 != 48) {
        if ((void*)(x20_1 + 3) != (void*)x8_1) {
            C_d43d50_1* x22_1 = x8_1 - 3;
            do {
                Owner* x0_2 = x22_1[2].m8;
                if (x0_2) {
                    x0_2->__release_weak();
                }
                x22_1 = x22_1 - 1;
            } while (x20_1 != x22_1);
        }
        m8 = x20_1 + 3;
    }
}
}

namespace at_d44070 {
struct C_d44070;
struct C_d44070_1;
struct C_d44070 {
    void f_d44070();
    void* m0;
    C_d44070_1* m8;
    C_d44070_1* m10;
};
struct C_d44070_1 {
    char _0[0x8];
    Owner* m8;
};
void C_d44070::f_d44070() {
    void* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    C_d44070_1* x20_1;
    C_d44070_1* x8_1;
    C_d44070_1* x9_1;
    C_d44070_1* x9_2;
    x20_1 = m8;
    x9_1 = m10;
    if (x9_1 != x20_1) {
        x8_1 = x9_1 - 1;
        m10 = x8_1;
        x0_2 = x9_1[-1].m8;
        if (!x0_2) {
            if (x8_1 != x20_1) {
                do {
Ld440e8:;
                    x9_2 = x8_1 - 1;
                    m10 = x9_2;
                    x0_3 = x8_1[-1].m8;
                    if (x0_3) {
                        x0_3->__release_weak();
                        x9_2 = m10;
                    }
                    x8_1 = x9_2;
                } while (x9_2 != x20_1);
            }
        } else {
            x0_2->__release_weak();
            x8_1 = m10;
            if (x8_1 != x20_1) {
                do {
                    goto Ld440e8;
                } while (x9_2 != x20_1);
            }
        }
    }
    x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_d44410 {
struct C_d44410_0 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
unsigned f_d44410(unsigned p0, C_d44410_0* x1) {
    unsigned x8_1 = x1->m1b8c;
    auto r_3_ = x8_1 >> 24 & 1;
    x1->m1b8c = x8_1 & 0xfeffffff;
    return r_3_;
}
}

namespace at_d448a0 {
struct C_d448a0_0 {
    char _0[0x17c0];
    unsigned char m17c0;
    char _17c1[0x3f];
    unsigned char m1800;
};
unsigned f_d448a0(void* x0, C_d448a0_0* x1) {
    auto v_1_ = x1->m17c0;
    return (unsigned long)(x1->m1800 != 0 & v_1_ == 0);
}
}

namespace at_d44940 {
struct C_d44940_0;
struct C_d44940_1;
struct C_d44940_2;
struct C_d44940_0 {
    void* m0;
};
struct C_d44940_1 {
    char _0[0x28];
    unsigned char m28;
};
struct C_d44940_2 {
    char _0[0x4ed];
    unsigned char m4ed;
    char _4ee[0x169e];
    unsigned char m1b8c;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d44940_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned f_d44940(void* x0, C_d44940_2* x1) {
    unsigned x0_1;
    C_d44940_0* x0_3;
    unsigned long x8_1;
    unsigned long x8_4;
    x8_1 = x1->m4ed;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    if (!((unsigned long)x1->m1b8c >> 0 & 1)) {
        x0_1 = 0;
    } else {
        x8_4 = (*(C_d44940_1**)((char*)((char*)x1 + (x8_1 << 3)) + 4928))->m28;
        x0_1 = (unsigned)x8_4 != 22 & (unsigned)x8_4 != 16;
    }
    return x0_1;
}
}

namespace at_d45540 {
struct C_d45540;
struct C_d45540_1;
struct C_d45540_2;
struct C_d45540_3;
struct C_d45540_4;
struct C_d45540 {
    void f_d45540(C_d45540_2* x1);
    char _0[0x8];
    C_d45540_1* m8;
};
struct C_d45540_1 {
    char _0[0x1568];
    C_d45540_3* m1568;
};
struct C_d45540_2 {
    void* m0;
    void* m8;
};
struct C_d45540_3 {
    char _0[0x28];
    C_d45540_4* m28;
    char _30[0x60];
    unsigned char m90;
};
struct C_d45540_4 {
    void sub_0ded5a0(void*, void*);
};
void C_d45540::f_d45540(C_d45540_2* x1) {
    C_d45540_1* x8_1 = m8;
    x8_1->m1568->m90 = 0;
    x8_1->m1568->m28->sub_0ded5a0(x1->m0, x1->m8);
}
}

namespace at_d455e0 {
struct C_d455e0;
struct C_d455e0_1;
struct C_d455e0_2;
struct C_d455e0_3;
struct C_d455e0 {
    void f_d455e0(C_d455e0_2* x1, C_d455e0_3* x2);
    char _0[0x8];
    C_d455e0_1* m8;
};
struct C_d455e0_1 {
    char _0[0x19e0];
    void* m19e0;
    void* m19e8;
    char _19f0[0xd0];
    unsigned char m1ac0;
};
struct C_d455e0_2 {
    unsigned char m0;
};
struct C_d455e0_3 {
    void* m0;
    void* m8;
};
void C_d455e0::f_d455e0(C_d455e0_2* x1, C_d455e0_3* x2) {
    unsigned x9_4;
    unsigned x9_1 = x1->m0;
    C_d455e0_1* x8_1 = m8;
    if (x9_1 == 2) {
        x8_1->m19e8 = x2->m8;
        x8_1->m19e0 = x2->m0;
        x9_4 = 2;
    } else {
        if (x9_1 == 1) x9_4 = x9_1; else x9_4 = 0;
    }
    x8_1->m1ac0 = x9_4;
}
}

namespace at_d45fb0 {
struct C_d45fb0;
struct C_d45fb0_1;
struct C_d45fb0_2;
struct C_d45fb0_3;
struct C_d45fb0 {
    C_d45fb0_1 f_d45fb0(void* x1, C_d45fb0_2* x2, C_d45fb0_3* x3);
    char _0[0x8];
    void* m8;
};
struct C_d45fb0_1 {
    void sub_0d6eb50(void*, void*, unsigned, float);
    C_d45fb0_1() {}
    C_d45fb0_1(const C_d45fb0_1&);
};
struct C_d45fb0_2 {
    unsigned char m0;
};
struct C_d45fb0_3 {
    float m0;
};
C_d45fb0_1 C_d45fb0::f_d45fb0(void* x1, C_d45fb0_2* x2, C_d45fb0_3* x3) {
    C_d45fb0_1 result;
    float s0_1 = x3->m0;
    void* x1_1 = m8;
    result.sub_0d6eb50(x1_1, x1, x2->m0, s0_1);
    return result;
}
}

namespace at_d46050 {
struct C_d46050;
struct C_d46050_1;
struct C_d46050_2;
struct C_d46050_3;
struct C_d46050_4;
struct C_d46050 {
    void f_d46050(void* x1, C_d46050_2* x2, C_d46050_3* x3, C_d46050_4* x4);
    char _0[0x8];
    C_d46050_1* m8;
};
struct C_d46050_1 {
    void sub_0d46070(void*, unsigned, float, float);
};
struct C_d46050_2 {
    float m0;
};
struct C_d46050_3 {
    unsigned char m0;
};
struct C_d46050_4 {
    float m0;
};
void C_d46050::f_d46050(void* x1, C_d46050_2* x2, C_d46050_3* x3, C_d46050_4* x4) {
    float s0_1 = x2->m0;
    float s1_1 = x4->m0;
    C_d46050_1* x0_1 = m8;
    x0_1->sub_0d46070(x1, x3->m0, s0_1, s1_1);
}
}

namespace at_d463e0 {
struct C_d463e0;
struct C_d463e0_1;
struct C_d463e0_2;
struct C_d463e0 {
    C_d463e0_1 f_d463e0(void* x1, C_d463e0_2* x2);
    char _0[0x8];
    void* m8;
};
struct C_d463e0_1 {
    void sub_0d46400(void*, void*, V4);
    C_d463e0_1() {}
    C_d463e0_1(const C_d463e0_1&);
};
struct C_d463e0_2 {
    float m0;
};
C_d463e0_1 C_d463e0::f_d463e0(void* x1, C_d463e0_2* x2) {
    C_d463e0_1 result;
    result.sub_0d46400(m8, x1, vOne(x2->m0));
    return result;
}
}

namespace at_d46ec0 {
struct C_d46ec0;
struct C_d46ec0_1;
struct C_d46ec0_2;
struct C_d46ec0_3;
struct C_d46ec0_4;
struct C_d46ec0_5;
struct C_d46ec0_6;
struct C_d46ec0_7;
struct C_d46ec0 {
    unsigned long f_d46ec0() noexcept;
    C_d46ec0_3* m0;
    Owner* m8;
};
struct C_d46ec0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d46ec0_2 {
    char _0[0x8];
    C_d46ec0_5* m8;
    char _10[0x68];
    C_d46ec0_6* m78;
};
struct C_d46ec0_3 {
    char _0[0x1568];
    C_d46ec0_2* m1568;
};
struct C_d46ec0_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_d46ec0_5 {
    unsigned sub_0ded550() noexcept;
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d46ec0_7* m1d0;
};
struct C_d46ec0_6 {
    char _0[0x10];
    C_d46ec0_4* m10;
};
struct C_d46ec0_7 {
    C_d46ec0_1* m0;
};
unsigned long C_d46ec0::f_d46ec0() noexcept {
    C_d46ec0_1* x0_1;
    C_d46ec0_1* x0_3;
    unsigned long x0_5;
    Owner* x20_1;
    C_d46ec0_2* x20_2;
    bool x21_1;
    C_d46ec0_3* x8_1;
    C_d46ec0_4* x8_10;
    C_d46ec0_5* x8_12;
    C_d46ec0_5* x8_5;
    x8_1 = m0;
    x20_1 = m8;
    if (!x20_1) {
        goto Ld46ef0;
    }
n1:;
    x20_1->__add_shared();
Ld46ef0:;
    x21_1 = isAlive((const void*)x8_1);
    if (x20_1) {
        goto Ld46fd8;
    }
Ld46f1c:;
    if (!x21_1) {
        goto Ld46f9c;
    }
Ld46f20:;
    x20_2 = m0->m1568;
    x8_5 = x20_2->m8;
    if ((int)x8_5->m1c8 < 1) {
        goto Ld46f54;
    }
n5:;
    x0_1 = x8_5->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld46fb0;
    }
Ld46f54:;
    x8_10 = x20_2->m78->m10;
    if (x8_10 && x8_10->m20 != 0xffffffff) {
        goto Ld46fb0;
    }
Ld46f6c:;
    x8_12 = x20_2->m8;
    if ((int)x8_12->m1c8 < 1) {
        goto Ld46fb0;
    }
n10:;
    x0_3 = x8_12->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld46fb0;
    }
Ld46f9c:;
    x0_5 = 1;
Ld46fa0:;
    return x0_5;
Ld46fb0:;
    x0_5 = m0->m1568->m8->sub_0ded550() == 1;
    goto Ld46fa0;
Ld46fd8:;
    x20_1->__release_shared();
    goto Ld46f1c;
}
}

namespace at_d47070 {
struct C_d47070;
struct C_d47070_1;
struct C_d47070_2;
struct C_d47070 {
    void f_d47070(C_d47070_1* x1, void* x2);
    char _0[0x8];
    C_d47070_2* m8;
};
struct C_d47070_1 {
    void* m0;
};
struct C_d47070_2 {
    void sub_0d7c910(void*, void*);
};
void C_d47070::f_d47070(C_d47070_1* x1, void* x2) {
    m8->sub_0d7c910(x1->m0, x2);
}
}

namespace at_d47a40 {
struct C_d47a40;
struct C_d47a40_1;
struct C_d47a40_2;
struct C_d47a40_3;
struct C_d47a40 {
    void sub_0d47c50(void*);
    void f_d47a40(void* x1, C_d47a40_3* x2);
};
struct C_d47a40_1 {
    void sub_0d47b50(void*, void*);
};
struct C_d47a40_2 {
    void* m0;
    Owner* m8;
};
struct C_d47a40_3 {
    void* m0;
    Owner* m8;
};
void C_d47a40::f_d47a40(void* x1, C_d47a40_3* x2) {
    C_d47a40_1* x0_2;
    Owner* x19_2;
    HIDDEN bool x23_1;
    C_d47a40_2 fr0;
    x0_2 = (C_d47a40_1*)::operator new(672);
    x19_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_1 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x23_1 != 0) {
            ::operator delete(x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_0d47b50(x1, &fr0);
    x23_1 = 0;
    sub_0d47c50(x0_2);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_d47e00 {
struct C_d47e00;
struct C_d47e00_1;
struct C_d47e00_2;
struct C_d47e00_3;
struct C_d47e00 {
    void sub_10babe0() noexcept;
    void f_d47e00() noexcept;
    void* m0;
    char _8[0x140];
    void* m148;
    char _150[0x128];
    C_d47e00_1* m278;
    C_d47e00_3* m280;
    C_d47e00_2* m288;
};
struct C_d47e00_1 {
    void sub_0d492f0() noexcept;
};
struct C_d47e00_2 {
    void sub_00cec30() noexcept;
};
struct C_d47e00_3 {
    void sub_0fd4470();
};
extern char data_1c18760;
void C_d47e00::f_d47e00() noexcept {
    C_d47e00_1* x0_2;
    C_d47e00_2* x20_1;
    m0 = &data_1c18760;
    m148 = ((char*)&data_1c18760 + 248);
    auto cw_ = [&]() INLINE {
        m288->sub_00cec30();
        m278->sub_0d492f0();
        sub_10babe0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m280->sub_0fd4470();
    cw.on = false;
    x20_1 = m288;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    x0_2 = m278;
    if (x0_2) {
        ((Owner*)x0_2)->__release_weak();
    }
    sub_10babe0();
}
}

namespace at_d492f0 {
void f_d492f0(Owner* x0) {
    if (x0) {
        x0->__release_weak();
        return;
    }
}
}

namespace at_d49850 {
struct C_d49850_0;
struct C_d49850_1;
struct C_d49850_2;
struct C_d49850_3;
struct C_d49850_0 {
    void* m0;
};
struct C_d49850_1 {
    void* m0;
    char _8[0x60];
    C_d49850_2* m68;
};
struct C_d49850_2 {
    char _0[0xd];
    unsigned char md;
};
struct C_d49850_3 {
    char _0[0x48];
    C_d49850_1 m48;
    char _b8[0x308];
    unsigned m3c0;
};
unsigned sub_00b4180(unsigned, void*) noexcept;
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d49850_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned f_d49850(unsigned p0, C_d49850_3* x1) noexcept {
    unsigned x0_1;
    C_d49850_0* x0_5;
    unsigned long x19_1;
    void* x1_1;
    unsigned long x20_1;
    C_d49850_1* x21_1;
    C_d49850_2* x8_1;
    x19_1 = x1->m3c0;
    if ((unsigned)x19_1 == 0) {
        x0_1 = 0;
        return x0_1;
    }
    x20_1 = 0;
    x21_1 = &x1->m48;
    do {
        if (x20_1 >= 8) {
            x0_5 = lib___cxa_allocate_exception(16);
            auto cw_ = [&]() INLINE {
                lib___cxa_free_exception(x0_5);
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e02e0);
            cw.on = false;
            x0_5->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x0_5, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
            __builtin_unreachable();
        } else {
            x8_1 = x21_1[-1].m68;
            x1_1 = x21_1->m0;
            if (sub_00b4180(x8_1->md, x1_1) >> 0 & 1) {
                x20_1 = x20_1 + 1;
                x0_1 = 0;
                x21_1 = x21_1 + 1;
                if (x20_1 < x19_1) {
                    continue;
                }
                return x0_1;
            }
            break;
        }
    } while (1);
    x0_1 = 1;
    return x0_1;
}
}

namespace at_d49d60 {
struct C_d49d60;
struct C_d49d60_1;
struct C_d49d60_2;
struct C_d49d60 {
    unsigned f_d49d60(C_d49d60_1* x1);
    char _0[0x8];
    C_d49d60_2* m8;
};
struct C_d49d60_1 {
    unsigned sub_0d4a5e0();
};
struct C_d49d60_2 {
    unsigned sub_0d49da0(void*);
};
unsigned C_d49d60::f_d49d60(C_d49d60_1* x1) {
    if (m8->sub_0d49da0(x1) >> 0 & 1) {
        return x1->sub_0d4a5e0();
    }
    return 0;
}
}

namespace at_d4a5e0 {
struct C_d4a5e0_2;
struct C_d4a5e0;
struct C_d4a5e0_1;
struct C_d4a5e0_3;
struct C_d4a5e0_2 {
    void* m0;
    char _8[0x60];
    C_d4a5e0_3* m68;
};
struct C_d4a5e0 {
    unsigned f_d4a5e0() noexcept;
    char _0[0x48];
    C_d4a5e0_2 m48;
    char _b8[0x308];
    unsigned m3c0;
};
struct C_d4a5e0_1 {
    void* m0;
};
struct C_d4a5e0_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned sub_00b4180(unsigned, void*) noexcept;
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d4a5e0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned C_d4a5e0::f_d4a5e0() noexcept {
    unsigned x0_3;
    C_d4a5e0_1* x0_5;
    unsigned long x19_1;
    void* x1_1;
    unsigned long x20_1;
    C_d4a5e0_2* x21_1;
    C_d4a5e0_3* x8_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = m3c0;
    if ((unsigned)x19_1 == 0) {
        goto Ld4a628;
    }
n1:;
    x20_1 = 0;
    x21_1 = &m48;
Ld4a600:;
    if (x20_1 < 8) {
        goto n2;
    }
Ld4a644:;
    x0_5 = lib___cxa_allocate_exception(16);
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e02e0);
    cw.on = false;
    x0_5->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_5, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    __builtin_unreachable();
n2:;
    x8_1 = x21_1[-1].m68;
    x1_1 = x21_1->m0;
    if (!(sub_00b4180(x8_1->md, x1_1) >> 0 & 1)) {
        goto Ld4a63c;
    }
n3:;
    x20_1 = x20_1 + 1;
    x21_1 = x21_1 + 1;
    if (x20_1 < x19_1) {
        goto Ld4a600;
    }
Ld4a628:;
    x0_3 = 0;
Ld4a62c:;
    return x0_3;
Ld4a63c:;
    x0_3 = 1;
    goto Ld4a62c;
}
}

namespace at_d4b560 {
struct C_d4b560;
struct C_d4b560_1;
struct C_d4b560_2;
struct C_d4b560_3;
struct C_d4b560_4;
struct C_d4b560_5;
struct C_d4b560 {
    void f_d4b560(C_d4b560_3* x1, C_d4b560_4* x2);
    char _0[0x8];
    C_d4b560_5* m8;
};
struct C_d4b560_1 {
    char _0[0xa0];
    unsigned long ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_d4b560_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float);
};
struct C_d4b560_3 {
    int m0;
};
struct C_d4b560_4 {
    float m0;
};
struct C_d4b560_5 {
    char _0[0x2c8];
    C_d4b560_1* m2c8;
};
void C_d4b560::f_d4b560(C_d4b560_3* x1, C_d4b560_4* x2) {
    unsigned long x8_1 = (long)x1->m0;
    if (!(x8_1 >> 31 & 1)) {
        C_d4b560_1* x9_2 = m8->m2c8;
        if ((int)x9_2->mb8 > (int)x8_1) {
            C_d4b560_2* x0_1 = *(C_d4b560_2**)((char*)x9_2->ma0 + (x8_1 << 3));
            if (x0_1) {
                x0_1->v9((float)bits<int>(x2->m0));
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_d4b630 {
struct C_d4b630;
struct C_d4b630_1;
struct C_d4b630 {
    void f_d4b630();
    char _0[0x8];
    C_d4b630_1* m8;
};
struct C_d4b630_1 {
    char _0[0x19a0];
    unsigned char m19a0;
};
void C_d4b630::f_d4b630() {
    m8->m19a0 = 0;
}
}

namespace at_d4b6d0 {
struct C_d4b6d0;
struct C_d4b6d0_1;
struct C_d4b6d0_2;
struct C_d4b6d0 {
    void f_d4b6d0(void* x1, C_d4b6d0_1* x2);
    char _0[0x8];
    C_d4b6d0_2* m8;
};
struct C_d4b6d0_1 {
    unsigned m0;
};
struct C_d4b6d0_2 {
    void sub_0d4b6e0(unsigned);
};
void C_d4b6d0::f_d4b6d0(void* x1, C_d4b6d0_1* x2) {
    m8->sub_0d4b6e0(x2->m0);
}
}

namespace at_d4b6e0 {
struct C_d4b6e0;
struct C_d4b6e0_1;
struct C_d4b6e0_2;
struct C_d4b6e0 {
    void sub_0d3ec60();
    void f_d4b6e0(unsigned p1);
    char _0[0x19a0];
    unsigned char m19a0;
};
struct C_d4b6e0_1 {
    C_d4b6e0_2* m0;
};
struct C_d4b6e0_2 {
    char _0[0xac];
    unsigned char mac;
};
extern C_d4b6e0_1 data_1cc1368;
void C_d4b6e0::f_d4b6e0(unsigned p1) {
    if ((p1 & 960) == 448 && (unsigned long)data_1cc1368.m0->mac >> 0 & 1) {
        sub_0d3ec60();
    }
    m19a0 = 1;
}
}

namespace at_d4b7a0 {
struct C_d4b7a0;
struct C_d4b7a0_1;
struct C_d4b7a0_2;
struct C_d4b7a0 {
    C_d4b7a0_1 f_d4b7a0();
    char _0[0x8];
    C_d4b7a0_2* m8;
};
struct C_d4b7a0_1 {
    C_d4b7a0_1() {}
    C_d4b7a0_1(const C_d4b7a0_1&);
    unsigned m0;
};
struct C_d4b7a0_2 {
    char _0[0x1700];
    unsigned m1700;
};
C_d4b7a0_1 C_d4b7a0::f_d4b7a0() {
    C_d4b7a0_1 result;
    result.m0 = m8->m1700;
    return result;
}
}

namespace at_d4f480 {
struct C_d4f480;
struct C_d4f480_1;
struct C_d4f480 {
    unsigned f_d4f480(C_d4f480_1* x1);
    void* m0;
};
struct C_d4f480_1 {
    void* m0;
    Owner* m8;
};
unsigned C_d4f480::f_d4f480(C_d4f480_1* x1) {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x19_2;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto Ld4f4e8;
    }
n1:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto Ld4f4e8;
    }
n2:;
    x19_2 = x1->m0 == m0;
    x0_2->__release_shared();
Ld4f4d4:;
    return x19_2;
Ld4f4e8:;
    x19_2 = (m0 == nullptr);
    goto Ld4f4d4;
}
}

}
// family 0x0d42cd0 _ZN3per9at_d42cd08f_d42cd0Em
// family 0x0d42d40 _ZN3per9at_d42d408f_d42d40EmPv
// family 0x0d42dc0 _ZN3per9at_d42dc08f_d42dc0EmPv
// family 0x0d42e40 _ZN3per9at_d42e408f_d42e40EmPv
// family 0x0d42ec0 _ZN3per9at_d42ec08f_d42ec0Em
// family 0x0d42f30 _ZN3per9at_d42f308f_d42f30Em
// family 0x0d42fa0 _ZN3per9at_d42fa08f_d42fa0Em
// family 0x0d43080 _ZN3per9at_d430808f_d43080EmPv
// family 0x0d43100 _ZN3per9at_d431008f_d43100EmPv
// family 0x0d43180 _ZN3per9at_d431808f_d43180EmPv
// family 0x0d43200 _ZN3per9at_d432008f_d43200Em
// family 0x0d432e0 _ZN3per9at_d432e08f_d432e0Em
// family 0x0d43450 _ZN3per9at_d434508f_d43450Em
// family 0x0d43530 _ZN3per9at_d435308C_d435308f_d43530Ev
// family 0x0d43610 _ZN3per9at_d436108f_d43610Em
// family 0x0d43680 _ZN3per9at_d436808C_d436808f_d43680Ev
// family 0x0d43700 _ZN3per9at_d437008f_d43700Em
// family 0x0d43770 _ZN3per9at_d437708f_d43770Em
// family 0x0d438c0 _ZN3per9at_d438c08f_d438c0EmPv
// family 0x0d43940 _ZN3per9at_d439408f_d43940EmPv
// family 0x0d43aa0 _ZN3per9at_d43aa08f_d43aa0EmPv
// family 0x0d43b90 _ZN3per9at_d43b908f_d43b90Em
// family 0x0d43c00 _ZN3per9at_d43c008f_d43c00EmPv
// family 0x0d43c80 _ZN3per9at_d43c808f_d43c80Em
// family 0x0d43d50 _ZN3per9at_d43d508C_d43d508f_d43d50Ev
// family 0x0d44070 _ZN3per9at_d440708C_d440708f_d44070Ev
// family 0x0d44410 _ZN3per9at_d444108f_d44410EjPNS0_10C_d44410_0E
// family 0x0d448a0 _ZN3per9at_d448a08f_d448a0EPvPNS0_10C_d448a0_0E
// family 0x0d44940 _ZN3per9at_d449408f_d44940EPvPNS0_10C_d44940_2E
// family 0x0d45540 _ZN3per9at_d455408C_d455408f_d45540EPNS0_10C_d45540_2E
// family 0x0d455e0 _ZN3per9at_d455e08C_d455e08f_d455e0EPNS0_10C_d455e0_2EPNS0_10C_d455e0_3E
// family 0x0d45fb0 _ZN3per9at_d45fb08C_d45fb08f_d45fb0EPvPNS0_10C_d45fb0_2EPNS0_10C_d45fb0_3E
// family 0x0d46050 _ZN3per9at_d460508C_d460508f_d46050EPvPNS0_10C_d46050_2EPNS0_10C_d46050_3EPNS0_10C_d46050_4E
// family 0x0d463e0 _ZN3per9at_d463e08C_d463e08f_d463e0EPvPNS0_10C_d463e0_2E
// family 0x0d46ec0 _ZN3per9at_d46ec08C_d46ec08f_d46ec0Ev
// family 0x0d47070 _ZN3per9at_d470708C_d470708f_d47070EPNS0_10C_d47070_1EPv
// family 0x0d47a40 _ZN3per9at_d47a408C_d47a408f_d47a40EPvPNS0_10C_d47a40_3E
// family 0x0d47e00 _ZN3per9at_d47e008C_d47e008f_d47e00Ev
// family 0x0d492f0 _ZN3per9at_d492f08f_d492f0EPNSt3__119__shared_weak_countE
// family 0x0d49850 _ZN3per9at_d498508f_d49850EjPNS0_10C_d49850_3E
// family 0x0d49d60 _ZN3per9at_d49d608C_d49d608f_d49d60EPNS0_10C_d49d60_1E
// family 0x0d4a5e0 _ZN3per9at_d4a5e08C_d4a5e08f_d4a5e0Ev
// family 0x0d4b560 _ZN3per9at_d4b5608C_d4b5608f_d4b560EPNS0_10C_d4b560_3EPNS0_10C_d4b560_4E
// family 0x0d4b630 _ZN3per9at_d4b6308C_d4b6308f_d4b630Ev
// family 0x0d4b6d0 _ZN3per9at_d4b6d08C_d4b6d08f_d4b6d0EPvPNS0_10C_d4b6d0_1E
// family 0x0d4b6e0 _ZN3per9at_d4b6e08C_d4b6e08f_d4b6e0Ej
// family 0x0d4b7a0 _ZN3per9at_d4b7a08C_d4b7a08f_d4b7a0Ev
// family 0x0d4f480 _ZN3per9at_d4f4808C_d4f4808f_d4f480EPNS0_10C_d4f480_1E
