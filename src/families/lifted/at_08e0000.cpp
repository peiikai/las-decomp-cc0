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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
IMPORT void* __next_prime(unsigned long);
}}

namespace per {
namespace at_8e2b60 {
struct C_8e2b60;
struct C_8e2b60_1;
struct C_8e2b60_2;
struct C_8e2b60_3;
struct C_8e2b60_4;
struct C_8e2b60 {
    void f_8e2b60();
    char _0[0x228];
    C_8e2b60_2* m228;
    C_8e2b60_1* m230;
    void* m238;
};
struct C_8e2b60_1 {
    C_8e2b60_4* m0;
    C_8e2b60_1* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_8e2b60_2 {
    char _0[0x8];
    C_8e2b60_3* m8;
};
struct C_8e2b60_3 {
    C_8e2b60_4* m0;
};
struct C_8e2b60_4 {
    char _0[0x8];
    C_8e2b60_3* m8;
};
void C_8e2b60::f_8e2b60() {
    C_8e2b60_1* x21_1;
    if (m238) {
        C_8e2b60_1* x19_1p = m230;
        C_8e2b60_1* x19_1 = x19_1p;
        C_8e2b60_2* x8_2 = m228;
        x19_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x19_1->m0;
        m238 = nullptr;
        if ((void*)x19_1p != (void*)&m228) {
            do {
                x21_1 = x19_1->m8;
                Owner* x0_1 = x19_1->m18;
                if (x0_1) {
                    x0_1->__release_weak();
                }
                ::operator delete(x19_1);
                x19_1 = x21_1;
            } while ((void*)x21_1 != (void*)&m228);
        }
    }
}
}

namespace at_8e4500 {
struct C_8e4500;
struct C_8e4500_1;
struct C_8e4500 {
    void f_8e4500(void* x1, void* x2);
    char _0[0x8];
    C_8e4500_1* m8;
};
struct C_8e4500_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*);
};
void C_8e4500::f_8e4500(void* x1, void* x2) {
    m8->v4(x1, x2);
}
}

namespace at_8e55d0 {
void* f_8e55d0() {
    return &nn::util::Vector3f::ConstantZero;
}
}

namespace at_8e5a80 {
struct C_8e5a80;
struct C_8e5a80_1;
struct C_8e5a80_2;
struct C_8e5a80 {
    void f_8e5a80();
    C_8e5a80_1* m0;
    C_8e5a80* m8;
    void* m10;
    Owner* m18;
};
struct C_8e5a80_1 {
    char _0[0x8];
    C_8e5a80_2* m8;
};
struct C_8e5a80_2 {
    C_8e5a80_1* m0;
};
void C_8e5a80::f_8e5a80() {
    C_8e5a80* x21_1;
    if (m10) {
        C_8e5a80_1* x8_2 = m0;
        C_8e5a80* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if (x20_1 != this) {
            do {
                x21_1 = x20_1->m8;
                Owner* x0_1 = x20_1->m18;
                if (x0_1) {
                    x0_1->__release_weak();
                }
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1 != this);
        }
    }
}
}

namespace at_8e5b10 {
struct C_8e5b10;
struct C_8e5b10_1;
struct C_8e5b10_2;
struct C_8e5b10_3;
struct C_8e5b10 {
    void f_8e5b10();
    C_8e5b10_1* m0;
    C_8e5b10* m8;
    C_8e5b10_3* m10;
};
struct C_8e5b10_1 {
    char _0[0x8];
    C_8e5b10_2* m8;
};
struct C_8e5b10_2 {
    C_8e5b10_1* m0;
};
struct C_8e5b10_3 {
    virtual void v0();
    virtual void v1();
};
void C_8e5b10::f_8e5b10() {
    C_8e5b10* x21_1;
    if (m10) {
        C_8e5b10_1* x8_2 = m0;
        C_8e5b10* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if (x20_1 != this) {
            do {
                x21_1 = x20_1->m8;
                C_8e5b10_3* x0_1 = x20_1->m10;
                x20_1->m10 = nullptr;
                if (x0_1) {
                    x0_1->v1();
                }
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1 != this);
        }
    }
}
}

namespace at_8e6950 {
struct C_8e6950;
struct C_8e6950_1;
struct C_8e6950 {
    void f_8e6950();
    void* m0;
    char _8[0x8];
    C_8e6950_1* m10;
};
struct C_8e6950_1 {
    C_8e6950_1* m0;
};
void C_8e6950::f_8e6950() {
    C_8e6950_1* x20_1;
    C_8e6950_1* x0_1 = m10;
    if (x0_1) {
        do {
            x20_1 = x0_1->m0;
            ::operator delete(x0_1);
            x0_1 = x20_1;
        } while (x20_1);
    }
    void* x0_2 = m0;
    m0 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_8e7cd0 {
struct C_8e7cd0_0;
struct C_8e7cd0_4;
struct C_8e7cd0_1;
struct C_8e7cd0_2;
struct C_8e7cd0_3;
struct C_8e7cd0_0 {
    void* m0;
};
struct C_8e7cd0_4 {
};
struct C_8e7cd0_1 {
    void* m0;
    C_8e7cd0_4 m8;
};
struct C_8e7cd0_2 {
    void* m0;
    void* m8;
    C_8e7cd0_1* m10;
    C_8e7cd0_1* m18;
    unsigned long m20;
};
struct C_8e7cd0_3 {
    void* m0;
    void* m8;
};
void sub_08e7db0(void*, unsigned long);
void sub_08e7e80(void*, void*);
void f_8e7cd0(C_8e7cd0_2* x0, C_8e7cd0_3* x1, C_8e7cd0_0* x2) {
    C_8e7cd0_0* x23_1;
    C_8e7cd0_1* x8_5;
    void* x9_1;
    x9_1 = x1->m8;
    x0->m0 = x1->m0;
    x0->m8 = x9_1;
    x0->m10 = nullptr;
    x0->m18 = nullptr;
    x0->m20 = 0;
    auto cw_ = [&]() INLINE {
        C_8e7cd0_1* x0_4e = x0->m10;
        if (x0_4e) {
            x0->m18 = x0_4e;
            ::operator delete(x0_4e);
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_08e7db0(&x0->m10, (unsigned long)((unsigned long)*(unsigned short*)((char*)x1 + 2) * (unsigned long)*(unsigned short*)x1));
    cw.on = false;
    if ((unsigned long)*(unsigned short*)((char*)x1 + 2) * (unsigned long)*(unsigned short*)x1 != 0) {
        x23_1 = x2;
        do {
            x8_5 = x0->m18;
            if (x8_5 < *(__typeof__(x8_5)*)&x0->m20) {
                x8_5->m0 = x23_1->m0;
                x0->m18 = (C_8e7cd0_1*)&x0->m18->m8;
            } else {
                {
                auto c8_ = [&]() INLINE {
                    C_8e7cd0_1* x0_4e = x0->m10;
                    if (x0_4e) {
                        x0->m18 = x0_4e;
                        ::operator delete(x0_4e);
                    }
                };
                Guard<decltype(c8_)> c8{c8_, true};
                sub_08e7e80(&x0->m10, x23_1);
                c8.on = false;
                }
            }
            x23_1 = x23_1 + 1;
        } while (x23_1 < (__typeof__(x23_1))(unsigned long)((char*)x2 + ((unsigned long)*(unsigned short*)((char*)x1 + 2) * (unsigned long)*(unsigned short*)x1 << 3)));
    }
}
}

namespace at_8e84d0 {
struct C_8e84d0 {
    unsigned long f_8e84d0(unsigned long x1);
    unsigned long m0;
    unsigned long m8;
    void* m10;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv");
unsigned long C_8e84d0::f_8e84d0(unsigned long x1) {
    if (x1 >> 62 == 0) {
        unsigned long x20_1 = x1 << 2;
        unsigned long x0_2 = (unsigned long)::operator new(x20_1);
        m0 = x0_2;
        m8 = x0_2;
        m10 = (void*)((char*)x0_2 + x20_1);
        return x0_2;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(this);
}
}

namespace at_8e8940 {
struct C_8e8940_0;
struct C_8e8940_1;
struct C_8e8940_2;
struct C_8e8940_0 {
    unsigned short m0;
    char _2[0x2];
};
struct C_8e8940_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_8e8940_2 {
    unsigned short m0;
    char _2[0x2];
};
bool sub_08e8520(unsigned, void*, void*, void*, void*);
bool sub_08e89a0(unsigned long, unsigned, unsigned, unsigned);
bool f_8e8940(unsigned long x0, void* x1) {
    bool x0_3;
    unsigned short fre4_; C_8e8940_0& fre4 = *(C_8e8940_0*)&fre4_;
    unsigned short fre0_; C_8e8940_1& fre0 = *(C_8e8940_1*)&fre0_;
    unsigned short frc_; C_8e8940_2& frc = *(C_8e8940_2*)&frc_;
    if (sub_08e8520((unsigned)x0, &fre4, &fre0, &frc, x1)) {
        unsigned x3_2 = frc.m0;
        unsigned x2_2 = fre0.m0;
        x0_3 = sub_08e89a0(x0, fre4.m0, x2_2, x3_2);
    } else {
        x0_3 = 0;
    }
    return x0_3;
}
}

namespace at_8ea130 {
struct C_8ea130_1;
struct C_8ea130;
struct C_8ea130_2;
struct C_8ea130_1 {
    void sub_112f600(void*, void*);
    V4 m0;
};
struct C_8ea130 {
    void f_8ea130();
    char _0[0x1c0];
    C_8ea130_1 m1c0;
    V4 m1d0;
    char _1e0[0x18];
    C_8ea130_2* m1f8;
    C_8ea130_2* m200;
    char _208[0x20];
    unsigned long m228;
};
struct C_8ea130_2 {
    void* m0;
    char _8[0x8];
};
void sub_08e8040(unsigned, void*);
void sub_08ea1f0(unsigned long);
void C_8ea130::f_8ea130() {
    unsigned long x0_3;
    C_8ea130_1* x20_1;
    unsigned long x20_2;
    C_8ea130_2* x21_1;
    C_8ea130_2* x22_1;
    void* x8_2;
    x20_1 = &m1c0;
    x21_1 = m1f8;
    x22_1 = m200;
    m1c0.m0 = vMakeU(2139095039, 2139095039, 2139095039, 0);
    m1d0 = vMakeU(0xff7fffff, 0xff7fffff, 0xff7fffff, 0);
    while (x21_1 != (__typeof__(x21_1))x22_1) {
        x8_2 = x21_1->m0;
        x21_1 = x21_1 + 1;
        x20_1->sub_112f600(x20_1, ((char*)x8_2 + 32));
    }
    x0_3 = (unsigned long)::operator new(160);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_08e8040((unsigned)x0_3, x20_1);
    cw.on = false;
    x20_2 = m228;
    m228 = x0_3;
    if (x20_2 == 0) {
        return;
    }
    sub_08ea1f0(x20_2);
    ::operator delete((void*)x20_2);
}
}

namespace at_8ea5f0 {
struct C_8ea5f0;
struct C_8ea5f0_1;
struct C_8ea5f0 {
    void f_8ea5f0(void* x1, void* x2);
    char _0[0x230];
    C_8ea5f0_1* m230;
};
struct C_8ea5f0_1 {
    char _0[0x10];
    void* m10;
    void* m18;
};
void sub_08e7cd0(unsigned, void*, void*);
void C_8ea5f0::f_8ea5f0(void* x1, void* x2) {
    C_8ea5f0_1* x0_2;
    void* x0_3;
    C_8ea5f0_1* x20_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x1 || !x2) {
        return;
    }
    x0_2 = (C_8ea5f0_1*)::operator new(40);
    cw.on = true;
    sub_08e7cd0((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x20_2 = m230;
    m230 = x0_2;
    if (!x20_2) {
        return;
    }
    x0_3 = x20_2->m10;
    if (x0_3) {
        x20_2->m18 = x0_3;
        ::operator delete(x0_3);
    }
    ::operator delete(x20_2);
}
}

namespace at_8eacf0 {
struct C_8eacf0;
struct C_8eacf0_1;
struct C_8eacf0 {
    void f_8eacf0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    char _20[0x38];
    C_8eacf0_1* m58;
    char _60[0x8];
    Owner* m68;
};
struct C_8eacf0_1 {
    void sub_0095d90();
};
extern char data_1b57608;
extern char data_1bcc2f8;
void C_8eacf0::f_8eacf0() {
    m0 = &data_1bcc2f8;
    m18 = &data_1b57608;
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_8eacf0_1* x0_1 = m58;
    m58 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    Owner* x0_2 = m10;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_8ead90 {
struct C_8ead90;
struct C_8ead90_1;
struct C_8ead90 {
    void f_8ead90();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    char _20[0x38];
    C_8ead90_1* m58;
    char _60[0x8];
    Owner* m68;
};
struct C_8ead90_1 {
    void sub_0095d90();
};
extern char data_1b57608;
extern char data_1bcc2f8;
void C_8ead90::f_8ead90() {
    m0 = &data_1bcc2f8;
    m18 = &data_1b57608;
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_8ead90_1* x0_1 = m58;
    m58 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    Owner* x0_2 = m10;
    if (x0_2) {
        x0_2->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_8eb0d0 {
struct C_8eb0d0;
struct C_8eb0d0_1;
struct C_8eb0d0 {
    unsigned long f_8eb0d0();
    char _0[0x78];
    C_8eb0d0_1* m78;
};
struct C_8eb0d0_1 {
    char _0[0x58];
    unsigned m58;
};
unsigned long C_8eb0d0::f_8eb0d0() {
    return (unsigned long)m78->m58;
}
}

namespace at_8eb0e0 {
struct C_8eb0e0;
struct C_8eb0e0_1;
struct C_8eb0e0_2;
struct C_8eb0e0 {
    unsigned long f_8eb0e0(unsigned p1);
    char _0[0x78];
    C_8eb0e0_1* m78;
};
struct C_8eb0e0_1 {
    char _0[0x18];
    unsigned long m18;
    unsigned long m20;
    unsigned long m28;
};
struct C_8eb0e0_2 {
    unsigned short m0;
    char _2[0xa];
    unsigned mc;
};
unsigned long C_8eb0e0::f_8eb0e0(unsigned p1) {
    C_8eb0e0_1* x8_1 = m78;
    C_8eb0e0_2* x9_2 = (C_8eb0e0_2*)(x8_1->m18 + (unsigned long)*(unsigned*)((char*)x8_1->m20 + ((unsigned long)p1 << 2)));
    if (x9_2->m0 >> 4 >= 4095) {
        return x8_1->m28 + (unsigned long)x9_2->mc + 8;
    }
    return 0;
}
}

namespace at_8eb120 {
struct C_8eb120;
struct C_8eb120_1;
struct C_8eb120 {
    unsigned long f_8eb120();
    char _0[0x80];
    C_8eb120_1* m80;
};
struct C_8eb120_1 {
    char _0[0x58];
    unsigned m58;
};
unsigned long C_8eb120::f_8eb120() {
    return (unsigned long)m80->m58;
}
}

namespace at_8eb130 {
struct C_8eb130;
struct C_8eb130_1;
struct C_8eb130_2;
struct C_8eb130 {
    unsigned long f_8eb130(unsigned p1);
    char _0[0x80];
    C_8eb130_1* m80;
};
struct C_8eb130_1 {
    char _0[0x18];
    unsigned long m18;
    unsigned long m20;
    unsigned long m28;
};
struct C_8eb130_2 {
    unsigned short m0;
    char _2[0xa];
    unsigned mc;
};
unsigned long C_8eb130::f_8eb130(unsigned p1) {
    C_8eb130_1* x8_1 = m80;
    C_8eb130_2* x9_2 = (C_8eb130_2*)(x8_1->m18 + (unsigned long)*(unsigned*)((char*)x8_1->m20 + ((unsigned long)p1 << 2)));
    if (x9_2->m0 >> 4 >= 4095) {
        return x8_1->m28 + (unsigned long)x9_2->mc + 8;
    }
    return 0;
}
}

namespace at_8eb170 {
struct C_8eb170;
struct C_8eb170_1;
struct C_8eb170 {
    unsigned long f_8eb170();
    char _0[0x88];
    C_8eb170_1* m88;
};
struct C_8eb170_1 {
    char _0[0x58];
    unsigned m58;
};
unsigned long C_8eb170::f_8eb170() {
    return (unsigned long)m88->m58;
}
}

namespace at_8eb180 {
struct C_8eb180;
struct C_8eb180_1;
struct C_8eb180_2;
struct C_8eb180 {
    unsigned long f_8eb180(unsigned p1);
    char _0[0x88];
    C_8eb180_1* m88;
};
struct C_8eb180_1 {
    char _0[0x18];
    unsigned long m18;
    unsigned long m20;
    unsigned long m28;
};
struct C_8eb180_2 {
    unsigned short m0;
    char _2[0xa];
    unsigned mc;
};
unsigned long C_8eb180::f_8eb180(unsigned p1) {
    C_8eb180_1* x8_1 = m88;
    C_8eb180_2* x9_2 = (C_8eb180_2*)(x8_1->m18 + (unsigned long)*(unsigned*)((char*)x8_1->m20 + ((unsigned long)p1 << 2)));
    if (x9_2->m0 >> 4 >= 4095) {
        return x8_1->m28 + (unsigned long)x9_2->mc + 8;
    }
    return 0;
}
}

namespace at_8eb1c0 {
struct C_8eb1c0 {
    unsigned long f_8eb1c0(unsigned p1);
    char _0[0x48];
    unsigned long m48;
};
unsigned long C_8eb1c0::f_8eb1c0(unsigned p1) {
    return m48 + (unsigned long)p1;
}
}

namespace at_8eb7a0 {
struct C_8eb7a0;
struct C_8eb7a0_1;
struct C_8eb7a0 {
    void f_8eb7a0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    void* m18;
    char _20[0x38];
    C_8eb7a0_1* m58;
    char _60[0x8];
    Owner* m68;
    char _70[0x4028];
    void* m4098;
    void* m40a0;
    char _40a8[0x8];
    void* m40b0;
    void* m40b8;
};
struct C_8eb7a0_1 {
    void sub_0095d90();
};
extern char data_1b57608;
extern char data_1bcc2f8;
extern char data_1bcc360;
void C_8eb7a0::f_8eb7a0() {
    m0 = &data_1bcc360;
    void* x0_1 = m40b0;
    if (x0_1) {
        m40b8 = x0_1;
        ::operator delete(x0_1);
    }
    void* x0_2 = m4098;
    if (x0_2) {
        m40a0 = x0_2;
        ::operator delete(x0_2);
    }
    m0 = &data_1bcc2f8;
    m18 = &data_1b57608;
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_8eb7a0_1* x0_3 = m58;
    m58 = nullptr;
    if (x0_3) {
        x0_3->sub_0095d90();
    }
    Owner* x0_4 = m10;
    if (!x0_4) {
        return;
    }
    x0_4->__release_weak();
}
}

namespace at_8ebb10 {
struct C_8ebb10 {
    unsigned long f_8ebb10();
    char _0[0x4098];
    unsigned long m4098;
    unsigned long m40a0;
};
unsigned long C_8ebb10::f_8ebb10() {
    return (long)(m40a0 - m4098) >> 3;
}
}

namespace at_8ebb30 {
struct C_8ebb30 {
    void* f_8ebb30(unsigned p1);
    char _0[0x4098];
    unsigned long m4098;
    unsigned long m40a0;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
void* C_8ebb30::f_8ebb30(unsigned p1) {
    unsigned long x8_1 = p1;
    auto v_3_ = m40a0;
    unsigned long x9_1 = m4098;
    if ((long)(v_3_ - x9_1) >> 3 > x8_1) {
        return *(void**)((char*)x9_1 + (x8_1 << 3));
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m4098);
}
}

namespace at_8ebb70 {
struct C_8ebb70 {
    unsigned long f_8ebb70(unsigned p1);
    char _0[0x48];
    unsigned long m48;
    char _50[0x4060];
    unsigned long m40b0;
    unsigned long m40b8;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned long C_8ebb70::f_8ebb70(unsigned p1) {
    if (!((unsigned long)p1 >> 31 & 1)) {
        return m48 + (unsigned long)p1;
    }
    unsigned long x8_2 = p1 & 2147483647;
    auto v_6_ = m40b8;
    unsigned long x9_1 = m40b0;
    if (((long)(v_6_ - x9_1) >> 3) * 0xcccccccccccccccdul > x8_2) {
        return (unsigned long)((unsigned long)((char*)x9_1 + x8_2 * 40));
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m40b0);
}
}

namespace at_8ebda0 {
struct C_8ebda0;
struct C_8ebda0_1;
struct C_8ebda0_2;
struct C_8ebda0 {
    float f_8ebda0(C_8ebda0_2* x1, C_8ebda0_1* x2, unsigned p3);
    char _0[0x10];
    void* m10;
    Owner* m18;
    C_8ebda0_1* m20;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
};
struct C_8ebda0_1 {
    char _0[0x2c];
    unsigned short m2c;
    unsigned char m2e;
};
struct C_8ebda0_2 {
    void* m0;
    Owner* m8;
};
float C_8ebda0::f_8ebda0(C_8ebda0_2* x1, C_8ebda0_1* x2, unsigned p3) {
    float s0;
    m10 = x1->m0;
    Owner* x8_2 = x1->m8;
    m18 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    m20 = x2;
    m28 = p3;
    m34 = 0;
    m38 = 0;
    m3c = 0;
    m2c = 0;
    m30 = 1;
    if (x2->m2e == 1) {
        unsigned x8_7 = x2->m2c - 1;
        m3c = x8_7;
        m38 = x8_7;
        m34 = x8_7;
        return s0;
    }
    m34 = 0;
    m38 = x2->m2c;
    m3c = x2->m2c - 1;
    return s0;
}
}

namespace at_8ebec0 {
struct C_8ebec0 {
    void sub_08ebe20();
    void f_8ebec0();
    char _0[0x28];
    unsigned m28;
    unsigned m2c;
    unsigned m30;
};
void C_8ebec0::f_8ebec0() {
    unsigned x8_1;
    x8_1 = m2c;
    if (m30 >> 31 & 1) {
        goto L8ebf04;
    }
n1:;
    if (x8_1 >= m28) {
        goto L8ebef8;
    }
L8ebee4:;
    sub_08ebe20();
    m2c = m30 + m2c;
L8ebef8:;
    return;
L8ebf04:;
    if ((int)x8_1 < 1) {
        goto L8ebef8;
    }
    goto L8ebee4;
}
}

namespace at_8ebf10 {
struct C_8ebf10_1;
struct C_8ebf10;
struct C_8ebf10_1 {
    void sub_08ebf70() noexcept;
};
struct C_8ebf10 {
    void f_8ebf10() noexcept;
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_8ebf10_1 m18;
    char _19[0x17];
    void* m30;
    void* m38;
};
extern char data_1bcc3c8;
void C_8ebf10::f_8ebf10() noexcept {
    m0 = &data_1bcc3c8;
    void* x0_1 = m30;
    m30 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m38)((unsigned long)x0_1);
    }
    m18.sub_08ebf70();
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_8ebf70 {
struct C_8ebf70;
struct C_8ebf70_1;
struct C_8ebf70_3;
struct C_8ebf70_2;
struct C_8ebf70 {
    void f_8ebf70();
    C_8ebf70_1* m0;
    C_8ebf70_1* m8;
};
struct C_8ebf70_1 {
    C_8ebf70_2* m0;
};
struct C_8ebf70_3 {
    void sub_001d3b0();
};
struct C_8ebf70_2 {
    char _0[0x38];
    C_8ebf70_3 m38;
};
void C_8ebf70::f_8ebf70() {
    C_8ebf70_1* x21_1 = m0;
    if (x21_1) {
        C_8ebf70_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = (C_8ebf70_1*)((char*)x22_1 - 8);
            C_8ebf70_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                x20_1->m38.sub_001d3b0();
                ::operator delete(x20_1);
            }
        }
        C_8ebf70_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_8ec030 {
struct C_8ec030 {
    unsigned long f_8ec030();
    char _0[0x18];
    unsigned long m18;
    unsigned long m20;
};
unsigned long C_8ec030::f_8ec030() {
    return (long)(m20 - m18) >> 3;
}
}

namespace at_8ec040 {
struct C_8ec040 {
    void* f_8ec040(unsigned p1);
    char _0[0x18];
    unsigned long m18;
};
void* C_8ec040::f_8ec040(unsigned p1) {
    return *(void**)((char*)m18 + ((unsigned long)p1 << 3));
}
}

namespace at_8ec060 {
struct C_8ec060_0;
struct C_8ec060_1;
struct C_8ec060_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    unsigned char m10;
    char _11[0x7];
    unsigned char m18;
    char _19[0x7];
    unsigned char m20;
    char _21[0x7];
    unsigned char m28;
};
struct C_8ec060_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_08eaa30();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_8ec060_0 data_1cb2bf0;
extern C_8ec060_1 data_1cb2c40;
void* f_8ec060() {
    if (!((unsigned long)__atomic_load_n(&data_1cb2c40.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2c40) != 0) {
        data_1cb2bf0.m0 = nullptr;
        data_1cb2bf0.m8 = 0;
        data_1cb2bf0.m10 = 0;
        data_1cb2bf0.m18 = 0;
        data_1cb2bf0.m20 = 0;
        data_1cb2bf0.m28 = 0;
        sub_00001c0((void*)sub_08eaa30, &data_1cb2bf0, &data_1b50000);
        __cxa_guard_release(&data_1cb2c40);
    }
    return &data_1cb2bf0;
}
}

namespace at_8ec0f0 {
struct C_8ec0f0_0;
struct C_8ec0f0_1;
struct C_8ec0f0_0 {
    unsigned char m0;
};
struct C_8ec0f0_1 {
    void* m0;
    void* m8;
    void* m10;
};
extern C_8ec0f0_0 data_1cb2c20;
extern C_8ec0f0_1 data_1cb2c28;
void* f_8ec0f0() {
    if (!((unsigned long)__atomic_load_n(&data_1cb2c20.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2c20) != 0) {
        data_1cb2c28.m0 = nullptr;
        data_1cb2c28.m10 = nullptr;
        data_1cb2c28.m8 = nullptr;
        __cxa_guard_release(&data_1cb2c20);
    }
    return &data_1cb2c28;
}
}

namespace at_8ec150 {
struct C_8ec150 {
    unsigned long f_8ec150(unsigned p1);
    char _0[0x30];
    unsigned long m30;
};
unsigned long C_8ec150::f_8ec150(unsigned p1) {
    return m30 + (unsigned long)p1;
}
}

namespace at_8ec1d0 {
struct C_8ec1d0_0;
struct C_8ec1d0_1;
struct C_8ec1d0_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_8ec1d0_1 {
    C_8ec1d0_0* m0;
};
extern C_8ec1d0_1 data_1cb2c48;
void f_8ec1d0() {
    C_8ec1d0_0* x19_1 = data_1cb2c48.m0;
    data_1cb2c48.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_8ec2d0 {
struct C_8ec2d0_0;
struct C_8ec2d0_1;
struct C_8ec2d0_2;
struct C_8ec2d0_3;
struct C_8ec2d0_4;
struct C_8ec2d0_0 {
    char _0[0x8];
    unsigned m8;
    unsigned mc;
};
struct C_8ec2d0_1 {
    char _0[0x60];
    void* m60;
    Owner* m68;
    C_8ec2d0_4* m70;
};
struct C_8ec2d0_2 {
    void* m0;
    Owner* m8;
    C_8ec2d0_0* m10;
};
struct C_8ec2d0_3 {
    C_8ec2d0_1* m0;
};
struct C_8ec2d0_4 {
    char _0[0x28];
    unsigned m28;
};
C_8ec2d0_0* sub_0fa6200(void*, unsigned, unsigned);
void f_8ec2d0(C_8ec2d0_2* x0, C_8ec2d0_3* x1, unsigned p2) {
    C_8ec2d0_0* x0_2;
    unsigned x22_1;
    C_8ec2d0_1* x23_1;
    Owner* x23_2;
    Owner* x23_3;
    unsigned x24_1;
    C_8ec2d0_0* x8_3;
    void* x9_1;
    x23_1 = x1->m0;
    x24_1 = x23_1->m70->m28;
    if (x24_1 != 0) {
        x22_1 = 0;
        do {
            x0_2 = sub_0fa6200(x23_1, x22_1, 64);
            if (x0_2) {
                x9_1 = x23_1->m60;
                x23_2 = x23_1->m68;
                if (x23_2) {
                    x23_2->__add_shared();
                    x0->m0 = x9_1;
                    x0->m8 = x23_2;
                    x23_2->__add_shared();
                    x0->m10 = x0_2;
                    x23_2->__release_shared();
                } else {
                    x0->m0 = x9_1;
                    x0->m8 = nullptr;
                    x0->m10 = x0_2;
                }
            } else {
                x0->m0 = nullptr;
                x0->m10 = nullptr;
                x0->m8 = nullptr;
            }
            x8_3 = x0->m10;
            if (x8_3->m8 <= p2 && x8_3->mc >= p2) {
                return;
            }
            x23_3 = x0->m8;
            if (x23_3) {
                x23_3->__release_shared();
            }
            x22_1 = x22_1 + 1;
            if (x22_1 >= x24_1) {
                break;
            }
            x23_1 = x1->m0;
            continue;
        } while (1);
    }
    x0->m0 = nullptr;
    x0->m10 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_8ec8f0 {
struct C_8ec8f0;
struct C_8ec8f0_1;
struct C_8ec8f0_2;
struct C_8ec8f0 {
    void f_8ec8f0(C_8ec8f0_1* x1);
    char _0[0x8];
    C_8ec8f0_2* m8;
};
struct C_8ec8f0_1 {
    void* m0;
};
struct C_8ec8f0_2 {
    void sub_08ec910(void*);
};
void C_8ec8f0::f_8ec8f0(C_8ec8f0_1* x1) {
    void* x1_1 = x1->m0;
    if (!x1_1) {
        return;
    }
    m8->sub_08ec910(x1_1);
}
}

namespace at_8ed440 {
struct C_8ed440;
struct C_8ed440_1;
struct C_8ed440_2;
struct C_8ed440_3;
struct C_8ed440_4;
struct C_8ed440_5;
struct C_8ed440 {
    void f_8ed440();
    char _0[0x20];
    unsigned m20;
    unsigned m24;
};
struct C_8ed440_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_8ed440_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_8ed440_3 {
    char _0[0x708];
    C_8ed440_1* m708;
    char _710[0x50];
    C_8ed440_2* m760;
};
struct C_8ed440_4 {
    void sub_0011b70(void*) noexcept;
    C_8ed440_3* m0;
    Owner* m8;
};
struct C_8ed440_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_8ed440::f_8ed440() {
    C_8ed440_1* x0_2;
    C_8ed440_2* x0_3;
    Owner* x19_2;
    unsigned x1_2;
    unsigned x1_3;
    C_8ed440_3* x20_2;
    C_8ed440_4 fr10;
    fr10.sub_0011b70(((C_8ed440_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x20_2 = fr10.m0;
    auto cw_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x20_2) {
        x1_2 = m20;
        if (x1_2 != 0) {
            x0_3 = x20_2->m760;
            cw.on = true;
            x0_3->v5(x1_2);
            cw.on = false;
            m20 = 0;
        }
        x1_3 = m24;
        if (x1_3 != 0) {
            x0_2 = x20_2->m708;
            cw.on = true;
            x0_2->v5(x1_3);
            cw.on = false;
            m24 = 0;
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8ed670 {
struct C_8ed670;
struct C_8ed670_1;
struct C_8ed670 {
    void f_8ed670();
    char _0[0x1];
    unsigned char m1;
    char _2[0x6];
    C_8ed670_1* m8;
    C_8ed670_1* m10;
};
struct C_8ed670_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
void C_8ed670::f_8ed670() {
    if (m1 == 0) {
        C_8ed670_1* x21_1 = m8;
        C_8ed670_1* x8_2 = m10;
        if (x8_2 != x21_1) {
            Owner* x20_1 = x8_2[-1].m8;
            C_8ed670_1* x22_1 = x8_2 - 1;
            do {
                if (x20_1) {
                    x20_1->__release_shared();
                }
                if (x22_1 == x21_1) {
                    break;
                }
                x20_1 = x22_1[-1].m8;
                x22_1 = x22_1 - 1;
            } while (1);
        }
        m10 = x21_1;
    }
}
}

namespace at_8ed720 {
struct C_8ed720 {
    void sub_08ed7b0();
    void sub_08ed8d0(void*);
    void f_8ed720(void* x1);
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    unsigned m2b0;
    unsigned short m2b4;
    unsigned char m2b6;
    char _2b7[0x1];
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    float m2f0;
    char _2f4[0x4];
    void* m2f8;
    void* m300;
    void* m308;
    void* m310;
    float m318;
};
extern char data_1bcc4c0;
extern char data_1bcc568;
void C_8ed720::f_8ed720(void* x1) {
    sub_08ed7b0();
    m0 = &data_1bcc4c0;
    m2a8 = &data_1bcc568;
    m2b0 = 256;
    m2b4 = 0;
    m2b6 = 255;
    m2b8 = nullptr;
    m2c0 = nullptr;
    m2c8 = nullptr;
    m2d0 = nullptr;
    m2d8 = nullptr;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = 1.0f;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = nullptr;
    m318 = 1.0f;
    sub_08ed8d0(x1);
}
}

namespace at_8eed90 {
struct C_8eed90 {
    void sub_08efcb0(unsigned long);
    void f_8eed90(unsigned long x1);
    char _0[0x8];
    unsigned long m8;
    char _10[0x8];
    unsigned long m18;
    float m20;
};
void C_8eed90::f_8eed90(unsigned long x1) {
    C_8eed90* x0_1;
    unsigned long x0_5;
    unsigned long x1_1;
    unsigned long x20_1;
    bool x8_2;
    unsigned long x8_1 = x1 - 1;
    if (x8_1 != 0) {
        x20_1 = x1;
        if ((x8_1 & x1) != 0) {
            x20_1 = (unsigned long)std::__1::__next_prime(x20_1);
        }
    } else {
        x20_1 = 2;
    }
    unsigned long x21_1 = m8;
    unsigned long t4 = x20_1;
    if (t4 > x21_1) {
        x0_1 = this;
        x1_1 = x20_1;
        x0_1->sub_08efcb0(x1_1);
        return;
    }
    if (t4 >= x21_1) {
        return;
    }
    if (x21_1 >= 3) {
        x8_2 = (x21_1 - 1 & x21_1) == 0;
    } else {
        x8_2 = 0;
    }
    unsigned long x0_4 = (unsigned long)__builtin_ceilf((float)m18 / m20);
    if (x8_2 != 0) {
        void* x8_3 = (void*)(x0_4 - 1);
        x0_5 = (x0_4 < 2 ? x0_4 : (unsigned long)(1ul << -(unsigned long)(x8_3 ? __builtin_clzl((unsigned long)x8_3) : 64)));
    } else {
        x0_5 = (unsigned long)std::__1::__next_prime(x0_4);
    }
    x1_1 = (x20_1 < x0_5 ? x0_5 : x20_1);
    if (x1_1 >= x21_1) {
        return;
    }
    x0_1 = this;
    x0_1->sub_08efcb0(x1_1);
}
}

namespace at_8ef270 {
struct C_8ef270;
struct C_8ef270_1;
struct C_8ef270 {
    void sub_08ef470(void*);
    void f_8ef270(void* x1, void* x2);
};
struct C_8ef270_1 {
    void sub_08ef2e0(void*, void*, void*);
    void* m0;
    char _8[0x10];
};
void C_8ef270::f_8ef270(void* x1, void* x2) {
    void* x19_1;
    C_8ef270_1 fr8;
    fr8.sub_08ef2e0(this, x1, x2);
    x19_1 = fr8.m0;
    {
    auto c2_ = [&]() INLINE {
        fr8.m0 = nullptr;
        if (x19_1) {
            ::operator delete(x19_1);
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    sub_08ef470(x19_1);
    c2.on = false;
    }
}
}

}
// family 0x08e2b60 _ZN3per9at_8e2b608C_8e2b608f_8e2b60Ev
// family 0x08e4500 _ZN3per9at_8e45008C_8e45008f_8e4500EPvS2_
// family 0x08e55d0 _ZN3per9at_8e55d08f_8e55d0Ev
// family 0x08e5a80 _ZN3per9at_8e5a808C_8e5a808f_8e5a80Ev
// family 0x08e5b10 _ZN3per9at_8e5b108C_8e5b108f_8e5b10Ev
// family 0x08e6950 _ZN3per9at_8e69508C_8e69508f_8e6950Ev
// family 0x08e7cd0 _ZN3per9at_8e7cd08f_8e7cd0EPNS0_10C_8e7cd0_2EPNS0_10C_8e7cd0_3EPNS0_10C_8e7cd0_0E
// family 0x08e84d0 _ZN3per9at_8e84d08C_8e84d08f_8e84d0Em
// family 0x08e8940 _ZN3per9at_8e89408f_8e8940EmPv
// family 0x08ea130 _ZN3per9at_8ea1308C_8ea1308f_8ea130Ev
// family 0x08ea5f0 _ZN3per9at_8ea5f08C_8ea5f08f_8ea5f0EPvS2_
// family 0x08eacf0 _ZN3per9at_8eacf08C_8eacf08f_8eacf0Ev
// family 0x08ead90 _ZN3per9at_8ead908C_8ead908f_8ead90Ev
// family 0x08eb0d0 _ZN3per9at_8eb0d08C_8eb0d08f_8eb0d0Ev
// family 0x08eb0e0 _ZN3per9at_8eb0e08C_8eb0e08f_8eb0e0Ej
// family 0x08eb120 _ZN3per9at_8eb1208C_8eb1208f_8eb120Ev
// family 0x08eb130 _ZN3per9at_8eb1308C_8eb1308f_8eb130Ej
// family 0x08eb170 _ZN3per9at_8eb1708C_8eb1708f_8eb170Ev
// family 0x08eb180 _ZN3per9at_8eb1808C_8eb1808f_8eb180Ej
// family 0x08eb1c0 _ZN3per9at_8eb1c08C_8eb1c08f_8eb1c0Ej
// family 0x08eb7a0 _ZN3per9at_8eb7a08C_8eb7a08f_8eb7a0Ev
// family 0x08ebb10 _ZN3per9at_8ebb108C_8ebb108f_8ebb10Ev
// family 0x08ebb30 _ZN3per9at_8ebb308C_8ebb308f_8ebb30Ej
// family 0x08ebb70 _ZN3per9at_8ebb708C_8ebb708f_8ebb70Ej
// family 0x08ebda0 _ZN3per9at_8ebda08C_8ebda08f_8ebda0EPNS0_10C_8ebda0_2EPNS0_10C_8ebda0_1Ej
// family 0x08ebec0 _ZN3per9at_8ebec08C_8ebec08f_8ebec0Ev
// family 0x08ebf10 _ZN3per9at_8ebf108C_8ebf108f_8ebf10Ev
// family 0x08ebf70 _ZN3per9at_8ebf708C_8ebf708f_8ebf70Ev
// family 0x08ec030 _ZN3per9at_8ec0308C_8ec0308f_8ec030Ev
// family 0x08ec040 _ZN3per9at_8ec0408C_8ec0408f_8ec040Ej
// family 0x08ec060 _ZN3per9at_8ec0608f_8ec060Ev
// family 0x08ec0f0 _ZN3per9at_8ec0f08f_8ec0f0Ev
// family 0x08ec150 _ZN3per9at_8ec1508C_8ec1508f_8ec150Ej
// family 0x08ec1d0 _ZN3per9at_8ec1d08f_8ec1d0Ev
// family 0x08ec2d0 _ZN3per9at_8ec2d08f_8ec2d0EPNS0_10C_8ec2d0_2EPNS0_10C_8ec2d0_3Ej
// family 0x08ec8f0 _ZN3per9at_8ec8f08C_8ec8f08f_8ec8f0EPNS0_10C_8ec8f0_1E
// family 0x08ed440 _ZN3per9at_8ed4408C_8ed4408f_8ed440Ev
// family 0x08ed670 _ZN3per9at_8ed6708C_8ed6708f_8ed670Ev
// family 0x08ed720 _ZN3per9at_8ed7208C_8ed7208f_8ed720EPv
// family 0x08eed90 _ZN3per9at_8eed908C_8eed908f_8eed90Em
// family 0x08ef270 _ZN3per9at_8ef2708C_8ef2708f_8ef270EPvS2_
