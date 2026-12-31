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
namespace at_905b0 {
struct C_905b0_0;
struct C_905b0_1;
struct C_905b0_0 {
    void* m0;
};
struct C_905b0_1 {
    void sub_0066350();
    void sub_0090600();
    char _0[0x40];
    unsigned m40;
};
void f_905b0(C_905b0_0* __restrict x0, C_905b0_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->sub_0090600();
        x1->sub_0066350();
    }
    x0->m0 = nullptr;
}
}

namespace at_927c0 {
struct C_927c0;
struct C_927c0_1;
struct C_927c0_2;
struct C_927c0 {
    C_927c0_1 f_927c0();
    char _0[0x8];
    C_927c0_2* m8;
};
struct C_927c0_1 {
    C_927c0_1() {}
    C_927c0_1(const C_927c0_1&);
    void* m0;
};
struct C_927c0_2 {
    void sub_0066350();
    void sub_0090600();
    char _0[0x40];
    unsigned m40;
};
C_927c0_1 C_927c0::f_927c0() {
    C_927c0_1 result;
    C_927c0_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        x20_1->sub_0090600();
        x20_1->sub_0066350();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_92fa0 {
struct C_92fa0_3;
struct C_92fa0;
struct C_92fa0_1;
struct C_92fa0_2;
struct C_92fa0_3 {
};
struct C_92fa0 {
    void sub_001da50();
    void f_92fa0();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_92fa0_3 m2c0;
    char _2c1[0x1f];
    C_92fa0_2* m2e0;
    char _2e8[0xb0];
    Owner* m398;
    char _3a0[0x10];
    C_92fa0_1* m3b0;
    C_92fa0_1* m3b8;
};
struct C_92fa0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_92fa0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b53b70;
extern char data_1b56af0;
void C_92fa0::f_92fa0() {
    C_92fa0_1* x21_1;
    C_92fa0_1* x20_1 = m3b0;
    m0 = &data_1b56af0;
    if (x20_1) {
        C_92fa0_1* x8_3 = m3b8;
        C_92fa0_1* x0_1 = x20_1;
        if (x8_3 != x20_1) {
            do {
                Owner* x0_6 = x8_3[-1].m8;
                x21_1 = x8_3 - 1;
                if (x0_6) {
                    x0_6->__release_weak();
                }
                x8_3 = x21_1;
            } while (x20_1 != x21_1);
            x0_1 = m3b0;
        }
        m3b8 = x20_1;
        ::operator delete(x0_1);
    }
    Owner* x20_2 = m398;
    m0 = &data_1b53b70;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_92fa0_2* x0_2p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_001da50();
}
}

namespace at_93710 {
struct C_93710_4;
struct C_93710;
struct C_93710_5;
struct C_93710_1;
struct C_93710_2;
struct C_93710_3;
struct C_93710_4 {
    void sub_0093e80(void*);
};
struct C_93710 {
    unsigned f_93710();
    char _0[0x3b0];
    C_93710_4 m3b0;
    char _3b1[0x7];
    C_93710_1* m3b8;
    unsigned long m3c0;
};
struct C_93710_5 {
};
struct C_93710_1 {
    void* m0;
    Owner* m8;
    C_93710_5 m10;
};
struct C_93710_2 {
    void* m0;
    Owner* m8;
};
struct C_93710_3 {
    void* m0;
    Owner* m8;
};
void lib_placedv_39(void*, void*) __asm__("placedv:39");
unsigned C_93710::f_93710() {
    Owner* x0_3;
    C_93710_1* x10_5;
    unsigned x19_2;
    Owner* x20_1;
    Owner* x20_2;
    void* x8_3;
    void* x8_6;
    Owner* x9_4;
    C_93710_2 fr10;
    C_93710_3 fr0;
    put<39>(&fr10, this);
    x8_3 = fr10.m0;
    x20_1 = fr10.m8;
    if (!isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
        x19_2 = 0;
    } else {
        x8_6 = fr10.m0;
        x9_4 = fr10.m8;
        fr0.m0 = x8_6;
        fr0.m8 = x9_4;
        if (x9_4) {
            x9_4->__add_weak();
        }
        x10_5 = m3b8;
        if (x10_5 < *(__typeof__(x10_5)*)&m3c0) {
            x10_5->m0 = x8_6;
            x10_5->m8 = x9_4;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            m3b8 = (C_93710_1*)&m3b8->m10;
        } else {
            {
            auto c4_ = [&]() INLINE {
                Owner* x0_9e = fr0.m8;
                if (x0_9e) {
                    x0_9e->__release_weak();
                }
                Owner* x20_3e = fr10.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            m3b0.sub_0093e80(&fr0);
            c4.on = false;
            }
            x0_3 = fr0.m8;
            if (x0_3) {
                x0_3->__release_weak();
            }
        }
        x19_2 = 1;
    }
    x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_94260 {
struct C_94260;
struct C_94260_1;
struct C_94260_2;
struct C_94260 {
    C_94260_1 f_94260();
    char _0[0x8];
    C_94260_2* m8;
};
struct C_94260_1 {
    C_94260_1() {}
    C_94260_1(const C_94260_1&);
    void* m0;
};
struct C_94260_2 {
    void sub_0066350();
    void sub_00942b0();
    char _0[0x40];
    unsigned m40;
};
C_94260_1 C_94260::f_94260() {
    C_94260_1 result;
    C_94260_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        x20_1->sub_00942b0();
        x20_1->sub_0066350();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_95120 {
struct C_95120;
struct C_95120_1;
struct C_95120_2;
struct C_95120_3;
struct C_95120 {
    C_95120_3 f_95120();
    char _0[0x10];
    Owner* m10;
};
struct C_95120_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_95120_2 {
    void* m0;
};
struct C_95120_3 {
    C_95120_3() {}
    C_95120_3(const C_95120_3&);
    C_95120* m0;
    C_95120_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
C_95120_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
C_95120_3 C_95120::f_95120() {
    Owner* x0_1;
    C_95120_1* x0_2;
    C_95120_2* x0_6;
    C_95120_3 result;
    x0_1 = m10;
    if (!x0_1) {
        goto L951ac;
    }
n1:;
    x0_2 = (C_95120_1*)x0_1->lock();
    if (!x0_2) {
        goto L951ac;
    }
n2:;
    result.m0 = this;
    result.m8 = x0_2;
    ((Owner*)x0_2)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L95188;
    }
n3:;
    return result;
L95188:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    return result;
L951ac:;
    x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
    return result;
}
}

namespace at_95320 {
struct C_95320;
struct C_95320_1;
struct C_95320_3;
struct C_95320_4;
struct C_95320_2;
struct C_95320 {
    void sub_0fb9120(void*);
    void f_95320();
    C_95320_2* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    C_95320_1* m80;
    void* m88;
    void* m90;
};
struct C_95320_1 {
    virtual void v0();
    virtual void v1();
};
struct C_95320_3 {
};
struct C_95320_4 {
};
struct C_95320_2 {
    char _0[0x88];
    C_95320_3 m88;
    char _89[0x47];
    C_95320_4 md0;
};
extern char data_1b56d78;
extern C_95320_2 data_1b56e60;
void C_95320::f_95320() {
    m0 = &data_1b56e60;
    m88 = &data_1b56e60.m88;
    m90 = &data_1b56e60.md0;
    C_95320_1* x0_1 = m80;
    m80 = nullptr;
    if (x0_1) {
        x0_1->v1();
    }
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1b56d78);
}
}

namespace at_95600 {
struct C_95600_0;
struct C_95600_1;
struct C_95600_0 {
    C_95600_0() {}
    C_95600_0(const C_95600_0&);
    void* m0;
    void* m8;
};
struct C_95600_1 {
    void sub_0095640(void*);
    void* m0;
    void* m8;
};
C_95600_0 f_95600(void* x0, void* x1) {
    C_95600_0 result;
    C_95600_1 fr0;
    fr0.sub_0095640(x1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    return result;
}
}

namespace at_95830 {
struct C_95830_0 {
    C_95830_0() {}
    C_95830_0(const C_95830_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e471e;
C_95830_0 f_95830() {
    C_95830_0 result;
    result.m0 = &data_16e471e;
    result.m8 = 4;
    return result;
}
}

namespace at_95870 {
struct C_95870_0 {
    C_95870_0() {}
    C_95870_0(const C_95870_0&);
    void* m0;
    void* m8;
};
C_95870_0 f_95870() {
    C_95870_0 result;
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_958e0 {
struct C_958e0;
struct C_958e0_1;
struct C_958e0_2;
struct C_958e0_3;
struct C_958e0_4;
struct C_958e0 {
    void sub_0fb8f10(void*, void*);
    void sub_0fb9120(void*) noexcept;
    void f_958e0(C_958e0_4* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
    void* m80;
    C_958e0_1* m88;
    void* m90;
    void* m98;
};
struct C_958e0_1 {
    void sub_0095880() noexcept;
};
struct C_958e0_2 {
    void sub_0095b50(void*);
    void* m0;
    C_958e0_1* m8;
};
struct C_958e0_3 {
    void* m0;
    Owner* m8;
};
struct C_958e0_4 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
void sub_0095880(void*) noexcept;
extern char data_1b57328;
extern char data_1b573e8;
extern char data_1b574d0;
void C_958e0::f_958e0(C_958e0_4* x1) {
    C_958e0_1* x0_2;
    Owner* x19_2;
    Owner* x20_1;
    void* x8_11;
    Owner* x8_7;
    void* x8_9;
    C_958e0_1* x9_12;
    void* x9_6;
    C_958e0_2 fr10;
    C_958e0_3 fr0;
    m0 = ((char*)&data_1b57328 + 72);
    m90 = &data_1b57328;
    m98 = ((char*)&data_1b57328 + 144);
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0fb8f10(&data_1b573e8, x1);
    c11.on = false;
    }
    m0 = &data_1b574d0;
    m90 = ((char*)&data_1b574d0 + 136);
    m98 = ((char*)&data_1b574d0 + 208);
    m60 = x1->m40;
    x8_7 = x1->m48;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
        x20_1 = m68;
    } else {
        x20_1 = nullptr;
    }
    x8_9 = x1->m50;
    m70 = x8_9;
    x9_6 = x1->m58;
    m80 = nullptr;
    m88 = nullptr;
    m78 = x9_6;
    if (x20_1) {
        x20_1->__add_shared();
        fr0.m0 = m70;
        fr0.m8 = x20_1;
        x20_1->__add_shared();
    } else {
        fr0.m0 = x8_9;
        fr0.m8 = nullptr;
    }
    {
    auto c12_ = [&]() INLINE {
        Owner* x22_1e = fr0.m8;
        if (x22_1e) {
            x22_1e->__release_shared();
        }
        if (x20_1) {
            x20_1->__release_shared();
        }
        m88->sub_0095880();
        Owner* x20_2e = m68;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
        sub_0fb9120(&data_1b573e8);
    };
    Guard<decltype(c12_)> c12{c12_, true};
    fr10.sub_0095b50(&fr0);
    c12.on = false;
    }
    x8_11 = fr10.m0;
    x9_12 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x0_2 = m88;
    m80 = x8_11;
    m88 = x9_12;
    x0_2->sub_0095880();
    sub_0095880(nullptr);
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
}
}

namespace at_95b50 {
struct C_95b50;
struct C_95b50_4;
struct C_95b50_1;
struct C_95b50_2;
struct C_95b50_3;
struct C_95b50 {
    void f_95b50(C_95b50_3* x1);
    void* m0;
    C_95b50_1* m8;
};
struct C_95b50_4 {
    void sub_0fd2fe0(void*);
    void* m0;
};
struct C_95b50_1 {
    void* m0;
    void* m8;
    void* m10;
    C_95b50_4 m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    C_95b50_2* m58;
    void* m60;
    Owner* m68;
    unsigned m70;
};
struct C_95b50_2 {
    void sub_0095d90() noexcept;
};
struct C_95b50_3 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b575d0;
extern char data_1b57608;
void C_95b50::f_95b50(C_95b50_3* x1) {
    C_95b50_1* x0_2;
    void* x1_1;
    Owner* x8_5;
    x0_2 = (C_95b50_1*)::operator new(120);
    x0_2->m8 = nullptr;
    x0_2->m0 = &data_1b575d0;
    x0_2->m10 = nullptr;
    x0_2->m18.m0 = &data_1b57608;
    x0_2->m20 = nullptr;
    x0_2->m58 = nullptr;
    x0_2->m30 = nullptr;
    x0_2->m48 = nullptr;
    x0_2->m40 = nullptr;
    x0_2->m38 = nullptr;
    x0_2->m50 = nullptr;
    x0_2->m28 = nullptr;
    x1_1 = x1->m0;
    x8_5 = x1->m8;
    x0_2->m60 = x1_1;
    x0_2->m68 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
        x1_1 = x0_2->m60;
    }
    x0_2->m70 = 0;
    auto cw_ = [&]() INLINE {
        Owner* x21_3e = x0_2->m68;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
        C_95b50_2* x0_7e = x0_2->m58;
        x0_2->m58 = nullptr;
        if (x0_7e) {
            x0_7e->sub_0095d90();
        }
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2->m18.sub_0fd2fe0(x1_1);
    cw.on = false;
    m0 = &x0_2->m18;
    m8 = x0_2;
}
}

namespace at_95c50 {
struct C_95c50;
struct C_95c50_1;
struct C_95c50 {
    void f_95c50();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x38];
    C_95c50_1* m58;
    char _60[0x8];
    Owner* m68;
};
struct C_95c50_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b575d0;
extern char data_1b57608;
void C_95c50::f_95c50() {
    m0 = &data_1b575d0;
    m18 = &data_1b57608;
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_95c50_1* x0_1 = m58;
    m58 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_95ce0 {
struct C_95ce0;
struct C_95ce0_1;
struct C_95ce0 {
    void f_95ce0();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x38];
    C_95ce0_1* m58;
    char _60[0x8];
    Owner* m68;
};
struct C_95ce0_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b575d0;
extern char data_1b57608;
void C_95ce0::f_95ce0() {
    m0 = &data_1b575d0;
    m18 = &data_1b57608;
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_95ce0_1* x0_1 = m58;
    m58 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_95e50 {
struct C_95e50;
struct C_95e50_1;
struct C_95e50 {
    void f_95e50();
    void* m0;
    char _8[0x38];
    C_95e50_1* m40;
    char _48[0x8];
    Owner* m50;
};
struct C_95e50_1 {
    void sub_0095d90();
};
extern char data_1b57608;
void C_95e50::f_95e50() {
    Owner* x20_1 = m50;
    m0 = &data_1b57608;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_95e50_1* x0_1 = m40;
    m40 = nullptr;
    if (!x0_1) {
        return;
    }
    x0_1->sub_0095d90();
}
}

namespace at_95ed0 {
struct C_95ed0;
struct C_95ed0_1;
struct C_95ed0 {
    void f_95ed0();
    void* m0;
    char _8[0x38];
    C_95ed0_1* m40;
    char _48[0x8];
    Owner* m50;
};
struct C_95ed0_1 {
    void sub_0095d90();
};
extern char data_1b57608;
void C_95ed0::f_95ed0() {
    Owner* x20_1 = m50;
    m0 = &data_1b57608;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_95ed0_1* x0_1 = m40;
    m40 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    ::operator delete(this);
}
}

namespace at_96090 {
struct C_96090;
struct C_96090_3;
struct C_96090_4;
struct C_96090_1;
struct C_96090_2;
struct C_96090 {
    void sub_0fb9120(void*);
    void f_96090();
    C_96090_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    C_96090_2* m88;
    void* m90;
    void* m98;
};
struct C_96090_3 {
};
struct C_96090_4 {
};
struct C_96090_1 {
    char _0[0x88];
    C_96090_3 m88;
    char _89[0x47];
    C_96090_4 md0;
};
struct C_96090_2 {
    void sub_0095880();
};
extern char data_1b573e8;
extern C_96090_1 data_1b574d0;
void C_96090::f_96090() {
    m0 = &data_1b574d0;
    m90 = &data_1b574d0.m88;
    m98 = &data_1b574d0.md0;
    m88->sub_0095880();
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1b573e8);
}
}

namespace at_96180 {
struct C_96180_0;
struct C_96180_1;
struct C_96180_0 {
    C_96180_0() {}
    C_96180_0(const C_96180_0&);
    void* m0;
    void* m8;
};
struct C_96180_1 {
    void sub_00961c0(void*);
    void* m0;
    void* m8;
};
void sub_00962f0(void*);
C_96180_0 f_96180(void* x0, void* x1) {
    C_96180_0 result;
    C_96180_1 fr0;
    fr0.sub_00961c0(x1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    sub_00962f0(nullptr);
    return result;
}
}

namespace at_963f0 {
struct C_963f0_0 {
    C_963f0_0() {}
    C_963f0_0(const C_963f0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c78df;
C_963f0_0 f_963f0() {
    C_963f0_0 result;
    result.m0 = &data_16c78df;
    result.m8 = 4;
    return result;
}
}

namespace at_96410 {
struct C_96410;
struct C_96410_1;
struct C_96410 {
    void f_96410();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    void* m30;
    char _38[0x38];
    C_96410_1* m70;
    char _78[0x8];
    Owner* m80;
};
struct C_96410_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b57608;
extern char data_1b57988;
extern char data_1bcc2f8;
void C_96410::f_96410() {
    m0 = &data_1b57988;
    m18 = &data_1bcc2f8;
    m30 = &data_1b57608;
    Owner* x20_1 = m80;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_96410_1* x0_1 = m70;
    m70 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    Owner* x0_2 = m28;
    if (x0_2) {
        x0_2->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_964c0 {
struct C_964c0;
struct C_964c0_1;
struct C_964c0 {
    void f_964c0();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    Owner* m28;
    void* m30;
    char _38[0x38];
    C_964c0_1* m70;
    char _78[0x8];
    Owner* m80;
};
struct C_964c0_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b57608;
extern char data_1b57988;
extern char data_1bcc2f8;
void C_964c0::f_964c0() {
    m0 = &data_1b57988;
    m18 = &data_1bcc2f8;
    m30 = &data_1b57608;
    Owner* x20_1 = m80;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_964c0_1* x0_1 = m70;
    m70 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    Owner* x0_2 = m28;
    if (x0_2) {
        x0_2->__release_weak();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_965a0 {
struct C_965a0_3;
struct C_965a0_0;
struct C_965a0_1;
struct C_965a0_2;
struct C_965a0_3 {
    void sub_0fb8f10(void*, void*);
    void* m0;
};
struct C_965a0_0 {
    void* m0;
    void* m8;
    void* m10;
    C_965a0_3 m18;
    void* m20;
    C_965a0_0* m28;
    char _30[0x48];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    unsigned char ma8;
    char _a9[0x7];
    void* mb0;
    void* mb8;
};
struct C_965a0_1 {
    C_965a0_1() {}
    C_965a0_1(const C_965a0_1&);
    void* m0;
    C_965a0_0* m8;
};
struct C_965a0_2 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b579c0;
extern char data_1b57a28;
extern char data_1b57ae8;
extern char data_1b57bd0;
C_965a0_1 f_965a0(void* x0, C_965a0_2* x1) {
    C_965a0_0* x0_2;
    C_965a0_0* x0_4;
    void* x8_12;
    Owner* x8_9;
    C_965a0_1 result;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_965a0_0*)::operator new(192);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1b579c0;
    x0_2->m18.m0 = ((char*)&data_1b57a28 + 72);
    x0_2->mb0 = &data_1b57a28;
    x0_2->mb8 = ((char*)&data_1b57a28 + 144);
    cw.on = true;
    x0_2->m18.sub_0fb8f10(&data_1b57ae8, x1);
    cw.on = false;
    x0_2->m18.m0 = &data_1b57bd0;
    x0_2->mb0 = ((char*)&data_1b57bd0 + 136);
    x0_2->mb8 = ((char*)&data_1b57bd0 + 208);
    x0_2->m78 = x1->m40;
    x8_9 = x1->m48;
    x0_2->m80 = x8_9;
    if (!x8_9) {
        goto L96654;
    }
n1:;
    x8_9->__add_shared();
L96654:;
    x0_2->m88 = x1->m50;
    x8_12 = x1->m58;
    x0_4 = x0_2->m28;
    x0_2->m90 = x8_12;
    x0_2->m98 = nullptr;
    x0_2->ma8 = 0;
    x0_2->ma0 = nullptr;
    if (x0_4) {
        goto L966e0;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
L96698:;
    ((Owner*)x0_2)->__release_shared();
L966ac:;
    result.m0 = &x0_2->m18;
    result.m8 = x0_2;
    return result;
L966e0:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L966ac;
    }
n4:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L96698;
}
}

namespace at_96740 {
struct C_96740;
struct C_96740_2;
struct C_96740_3;
struct C_96740_1;
struct C_96740 {
    void sub_0fb9120(void*);
    void f_96740();
    C_96740_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    Owner* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_96740_2 {
};
struct C_96740_3 {
};
struct C_96740_1 {
    char _0[0x88];
    C_96740_2 m88;
    char _89[0x47];
    C_96740_3 md0;
};
extern char data_1b57ae8;
extern C_96740_1 data_1b57bd0;
void C_96740::f_96740() {
    Owner* x20_1 = m88;
    m0 = &data_1b57bd0;
    m98 = &data_1b57bd0.m88;
    ma0 = &data_1b57bd0.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(&data_1b57ae8);
}
}

namespace at_96800 {
struct C_96800;
struct C_96800_2;
struct C_96800_3;
struct C_96800_1;
struct C_96800 {
    void sub_0fb9120(void*);
    void f_96800();
    C_96800_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    Owner* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_96800_2 {
};
struct C_96800_3 {
};
struct C_96800_1 {
    char _0[0x88];
    C_96800_2 m88;
    char _89[0x47];
    C_96800_3 md0;
};
extern char data_1b57ae8;
extern C_96800_1 data_1b57bd0;
void C_96800::f_96800() {
    Owner* x20_1 = m88;
    m0 = &data_1b57bd0;
    m98 = &data_1b57bd0.m88;
    ma0 = &data_1b57bd0.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(&data_1b57ae8);
    ::operator delete(this);
}
}

namespace at_96a20 {
struct C_96a20_0;
struct C_96a20_1;
struct C_96a20_0 {
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    Owner* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_96a20_1 {
    void* m0;
};
void sub_0fb9120(void*, void*);
extern char data_1b57ae8;
extern char data_1b57bd0;
void f_96a20(C_96a20_1* x0) {
    C_96a20_0* x19_1 = (C_96a20_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x20_1 = x19_1->m88;
    x19_1->m0 = &data_1b57bd0;
    x19_1->m98 = ((char*)&data_1b57bd0 + 136);
    x19_1->ma0 = ((char*)&data_1b57bd0 + 208);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(x19_1, &data_1b57ae8);
}
}

namespace at_96af0 {
struct C_96af0_0;
struct C_96af0_1;
struct C_96af0_0 {
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    Owner* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_96af0_1 {
    void* m0;
};
void sub_0fb9120(void*, void*);
extern char data_1b57ae8;
extern char data_1b57bd0;
void f_96af0(C_96af0_1* x0) {
    C_96af0_0* x19_1 = (C_96af0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x20_1 = x19_1->m88;
    x19_1->m0 = &data_1b57bd0;
    x19_1->m98 = ((char*)&data_1b57bd0 + 136);
    x19_1->ma0 = ((char*)&data_1b57bd0 + 208);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(x19_1, &data_1b57ae8);
    ::operator delete(x19_1);
}
}

namespace at_96bc0 {
struct C_96bc0_1;
struct C_96bc0;
struct C_96bc0_1 {
    void sub_0fb9120(void*);
    void* m0;
};
struct C_96bc0 {
    void f_96bc0();
    void* m0;
    char _8[0x10];
    C_96bc0_1 m18;
    char _20[0x60];
    Owner* m80;
    char _88[0x18];
    Owner* ma0;
    char _a8[0x8];
    void* mb0;
    void* mb8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b579c0;
extern char data_1b57ae8;
extern char data_1b57bd0;
void C_96bc0::f_96bc0() {
    m0 = &data_1b579c0;
    m18.m0 = &data_1b57bd0;
    mb0 = ((char*)&data_1b57bd0 + 136);
    mb8 = ((char*)&data_1b57bd0 + 208);
    Owner* x21_1 = ma0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = m80;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m18.sub_0fb9120(&data_1b57ae8);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_96ca0 {
struct C_96ca0_1;
struct C_96ca0;
struct C_96ca0_1 {
    void sub_0fb9120(void*);
    void* m0;
};
struct C_96ca0 {
    void f_96ca0();
    void* m0;
    char _8[0x10];
    C_96ca0_1 m18;
    char _20[0x60];
    Owner* m80;
    char _88[0x18];
    Owner* ma0;
    char _a8[0x8];
    void* mb0;
    void* mb8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b579c0;
extern char data_1b57ae8;
extern char data_1b57bd0;
void C_96ca0::f_96ca0() {
    m0 = &data_1b579c0;
    m18.m0 = &data_1b57bd0;
    mb0 = ((char*)&data_1b57bd0 + 136);
    mb8 = ((char*)&data_1b57bd0 + 208);
    Owner* x21_1 = ma0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = m80;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m18.sub_0fb9120(&data_1b57ae8);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_96dc0 {
struct C_96dc0_0 {
    C_96dc0_0() {}
    C_96dc0_0(const C_96dc0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16b62fb;
C_96dc0_0 f_96dc0() {
    C_96dc0_0 result;
    result.m0 = &data_16b62fb;
    result.m8 = 4;
    return result;
}
}

namespace at_96de0 {
struct C_96de0;
struct C_96de0_1;
struct C_96de0 {
    void sub_0fb8f10(void*, void*);
    void f_96de0(C_96de0_1* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
};
struct C_96de0_1 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
extern char data_1b58018;
extern char data_1b580d8;
extern char data_1b581c0;
void C_96de0::f_96de0(C_96de0_1* x1) {
    m0 = ((char*)&data_1b58018 + 72);
    m80 = &data_1b58018;
    m88 = ((char*)&data_1b58018 + 144);
    sub_0fb8f10(&data_1b580d8, x1);
    m0 = &data_1b581c0;
    m80 = ((char*)&data_1b581c0 + 136);
    m88 = ((char*)&data_1b581c0 + 208);
    m60 = x1->m40;
    Owner* x8_7 = x1->m48;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    m70 = x1->m50;
    m78 = x1->m58;
}
}

namespace at_97050 {
struct C_97050;
struct C_97050_2;
struct C_97050_3;
struct C_97050_1;
struct C_97050 {
    void sub_0fb9120(void*);
    void f_97050();
    C_97050_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    void* m80;
    void* m88;
};
struct C_97050_2 {
};
struct C_97050_3 {
};
struct C_97050_1 {
    char _0[0x88];
    C_97050_2 m88;
    char _89[0x47];
    C_97050_3 md0;
};
extern char data_1b580d8;
extern C_97050_1 data_1b581c0;
void C_97050::f_97050() {
    Owner* x20_1 = m68;
    m0 = &data_1b581c0;
    m80 = &data_1b581c0.m88;
    m88 = &data_1b581c0.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1b580d8);
}
}

namespace at_972f0 {
struct C_972f0_0 {
    C_972f0_0() {}
    C_972f0_0(const C_972f0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16ce2dc;
C_972f0_0 f_972f0() {
    C_972f0_0 result;
    result.m0 = &data_16ce2dc;
    result.m8 = 4;
    return result;
}
}

namespace at_97310 {
struct C_97310;
struct C_97310_1;
struct C_97310 {
    void sub_0fb8f10(void*, void*);
    void f_97310(C_97310_1* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
};
struct C_97310_1 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
extern char data_1b58648;
extern char data_1b58708;
extern char data_1b587f0;
void C_97310::f_97310(C_97310_1* x1) {
    m0 = ((char*)&data_1b58648 + 72);
    m80 = &data_1b58648;
    m88 = ((char*)&data_1b58648 + 144);
    sub_0fb8f10(&data_1b58708, x1);
    m0 = &data_1b587f0;
    m80 = ((char*)&data_1b587f0 + 136);
    m88 = ((char*)&data_1b587f0 + 208);
    m60 = x1->m40;
    Owner* x8_7 = x1->m48;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    m70 = x1->m50;
    m78 = x1->m58;
}
}

namespace at_97580 {
struct C_97580;
struct C_97580_2;
struct C_97580_3;
struct C_97580_1;
struct C_97580 {
    void sub_0fb9120(void*);
    void f_97580();
    C_97580_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    void* m80;
    void* m88;
};
struct C_97580_2 {
};
struct C_97580_3 {
};
struct C_97580_1 {
    char _0[0x88];
    C_97580_2 m88;
    char _89[0x47];
    C_97580_3 md0;
};
extern char data_1b58708;
extern C_97580_1 data_1b587f0;
void C_97580::f_97580() {
    Owner* x20_1 = m68;
    m0 = &data_1b587f0;
    m80 = &data_1b587f0.m88;
    m88 = &data_1b587f0.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1b58708);
}
}

namespace at_97820 {
struct C_97820_0 {
    C_97820_0() {}
    C_97820_0(const C_97820_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16bb236;
C_97820_0 f_97820() {
    C_97820_0 result;
    result.m0 = &data_16bb236;
    result.m8 = 5;
    return result;
}
}

namespace at_985b0 {
struct C_985b0 {
    void sub_0098620();
    void f_985b0();
    char _0[0x840];
    void* m840;
    void* m848;
    char _850[0x8];
    void* m858;
    void* m860;
    char _868[0x2008];
    void* m2870;
    void* m2878;
    char _2880[0x8];
    void* m2888;
    void* m2890;
};
void C_985b0::f_985b0() {
    sub_0098620();
    void* x0_1 = m2888;
    if (x0_1) {
        m2890 = x0_1;
        ::operator delete(x0_1);
    }
    void* x0_2 = m2870;
    if (x0_2) {
        m2878 = x0_2;
        ::operator delete(x0_2);
    }
    void* x0_3 = m858;
    if (x0_3) {
        m860 = x0_3;
        ::operator delete(x0_3);
    }
    void* x0_4 = m840;
    if (x0_4) {
        m848 = x0_4;
        ::operator delete(x0_4);
        return;
    }
}
}

namespace at_98620 {
struct C_98620;
struct C_98620_1;
struct C_98620_2;
struct C_98620_3;
struct C_98620_4;
struct C_98620_5;
struct C_98620_6;
struct C_98620_7;
struct C_98620_8;
struct C_98620 {
    void f_98620();
    char _0[0x840];
    void* m840;
    void* m848;
    char _850[0x8];
    C_98620_1* m858;
    C_98620_1* m860;
    char _868[0x2008];
    void* m2870;
    void* m2878;
    char _2880[0x8];
    C_98620_5* m2888;
    C_98620_5* m2890;
    char _2898[0x38];
    unsigned short m28d0;
    unsigned char m28d2;
    char _28d3[0x1];
    unsigned m28d4;
    unsigned short m28d8;
};
struct C_98620_1 {
    C_98620_2* m0;
};
struct C_98620_2 {
    char _0[0x60];
    C_98620_3* m60;
    unsigned m68;
};
struct C_98620_3 {
    char _0[0x8];
    C_98620_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_98620_4 {
    void sub_10e98c0(unsigned);
};
struct C_98620_5 {
    C_98620_6* m0;
};
struct C_98620_6 {
    char _0[0x60];
    C_98620_7* m60;
    unsigned m68;
};
struct C_98620_7 {
    char _0[0x8];
    C_98620_8* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_98620_8 {
    void sub_10e98c0(unsigned);
};
void C_98620::f_98620() {
    C_98620_1* x20_1 = m858;
    C_98620_1* x21_1 = m860;
    if (x20_1 != x21_1) {
        do {
            C_98620_2* x9_1 = x20_1->m0;
            C_98620_3* x8_1 = x9_1->m60;
            if (x8_1 && x9_1->m68 == x8_1->m130) {
                C_98620_4* x0_1 = x8_1->m8;
                if (x0_1) {
                    x0_1->sub_10e98c0(x8_1->m58);
                }
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
    }
    C_98620_5* x20_2 = m2888;
    C_98620_5* x21_2 = m2890;
    if (x20_2 != x21_2) {
        do {
            C_98620_6* x9_3 = x20_2->m0;
            C_98620_7* x8_2 = x9_3->m60;
            if (x8_2 && x9_3->m68 == x8_2->m130) {
                C_98620_8* x0_2 = x8_2->m8;
                if (x0_2) {
                    x0_2->sub_10e98c0(x8_2->m58);
                }
            }
            x20_2 = x20_2 + 1;
        } while (x21_2 != x20_2);
        x20_2 = m2888;
    }
    m848 = m840;
    m860 = m858;
    m2878 = m2870;
    m2890 = x20_2;
    m28d2 = 0;
    m28d0 = 0;
    m28d4 = 0;
    m28d8 = 0;
}
}

namespace at_99640 {
struct C_99640_1;
struct C_99640;
struct C_99640_1 {
    void sub_00996d0();
};
struct C_99640 {
    void f_99640();
    unsigned m0;
    char _4[0x14];
    void* m18;
    void* m20;
    unsigned long m28;
    unsigned long m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    unsigned char m68;
    char _69[0x7];
    void* m70;
    C_99640_1 m78;
    char _79[0x8f];
    unsigned char m108;
    char _109[0x3];
    unsigned m10c;
    unsigned m110;
    char _114[0x4];
    void* m118;
    unsigned char m120;
    char _121[0x3];
    unsigned m124;
    unsigned m128;
    unsigned char m12c;
    char _12d[0x3];
    unsigned m130;
    unsigned char m134;
    char _135[0x3];
    unsigned char m138;
    char _139[0x7];
    void* m140;
    void* m148;
    void* m150;
    void* m158;
    unsigned char m160;
};
void C_99640::f_99640() {
    m0 = 0;
    m18 = nullptr;
    m20 = nullptr;
    m28 = 0xfffffffffffffffful;
    m70 = nullptr;
    m68 = 0;
    m58 = nullptr;
    m48 = nullptr;
    m30 = 0xfffffffffffffffful;
    m60 = nullptr;
    m50 = nullptr;
    m38 = nullptr;
    m40 = nullptr;
    m78.sub_00996d0();
    m108 = 0;
    m10c = 0;
    m110 = 0;
    m118 = nullptr;
    m120 = 0;
    m124 = 0;
    m128 = 127;
    m12c = 0;
    m130 = 0;
    m134 = 0;
    m138 = 0;
    m160 = 1;
    m150 = nullptr;
    m158 = nullptr;
    m140 = nullptr;
    m148 = nullptr;
}
}

namespace at_99ed0 {
struct C_99ed0_0;
struct C_99ed0_1;
struct C_99ed0_0 {
    void sub_10e7490(void*);
    void sub_10e7570();
    C_99ed0_1* m0;
};
struct C_99ed0_1 {
    unsigned long sub_10fc500(unsigned);
};
unsigned long f_99ed0(void* x0) {
    unsigned long x19_1;
    C_99ed0_0 frh;
    frh.sub_10e7490(((char*)x0 + 8));
    C_99ed0_1* x0_2 = frh.m0;
    if (x0_2) {
        x19_1 = x0_2->sub_10fc500(1);
    } else {
        x19_1 = 0xfffffffffffffffful;
    }
    frh.sub_10e7570();
    return x19_1;
}
}

namespace at_99f20 {
struct C_99f20_0;
struct C_99f20_1;
struct C_99f20_2;
struct C_99f20_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    unsigned sub_10fc4e0(void*);
};
struct C_99f20_1 {
    void sub_10e7490(void*);
    void sub_10e7570();
    C_99f20_0* m0;
};
struct C_99f20_2 {
    char _0[0x4];
    unsigned m4;
    char _8[0x28];
};
unsigned f_99f20(void* x0) {
    C_99f20_0* x0_2;
    C_99f20_0* x0_4;
    unsigned x19_1;
    C_99f20_1 frh;
    C_99f20_2 fr0;
    frh.sub_10e7490(((char*)x0 + 8));
    x0_2 = frh.m0;
    if (!x0_2 || !(x0_2->v5() >> 0 & 1)) {
        goto L99f70;
    }
n2:;
    x0_4 = frh.m0;
    if (!x0_4 || !(x0_4->sub_10fc4e0(&fr0) >> 0 & 1)) {
        goto L99f70;
    }
n4:;
    x19_1 = fr0.m4;
    goto L99f74;
L99f70:;
    x19_1 = 0xffffffff;
L99f74:;
    frh.sub_10e7570();
    return x19_1;
}
}

namespace at_9a4e0 {
struct C_9a4e0_1;
struct C_9a4e0_2;
struct C_9a4e0;
struct C_9a4e0_1 {
    void* m0;
    void* m8;
    char _10[0x8];
};
struct C_9a4e0_2 {
    void sub_009a400();
    char _0[0x130];
};
struct C_9a4e0 {
    void sub_009a570();
    void f_9a4e0();
    char _0[0x10];
    C_9a4e0_2 m10;
    char _140[0x850];
    C_9a4e0_1 m990;
};
void C_9a4e0::f_9a4e0() {
    sub_009a570();
    C_9a4e0_1* ar0 = &m990;
    C_9a4e0_1* el0 = ar0 + 3;
    do {
        el0 = el0 - 1;
        void* x0_1 = el0->m0;
        if (x0_1) {
            el0->m8 = x0_1;
            ::operator delete(x0_1);
        }
    } while (el0 != ar0);
    C_9a4e0_2* ar1 = &m10;
    C_9a4e0_2* el1 = ar1 + 8;
    do {
        el1 = el1 - 1;
        el1->sub_009a400();
    } while (el1 != ar1);
}
}

namespace at_9b3a0 {
struct C_9b3a0_0;
struct C_9b3a0_1;
struct C_9b3a0_2;
struct C_9b3a0_3;
struct C_9b3a0_0 {
    C_9b3a0_1* m0;
};
struct C_9b3a0_1 {
    char _0[0x8];
    C_9b3a0_2* m8;
    char _10[0xe0];
    unsigned char mf0;
    char _f1[0xb];
    float mfc;
};
struct C_9b3a0_2 {
    float sub_10ea990(unsigned, float);
};
struct C_9b3a0_3 {
    C_9b3a0_0* m0;
    C_9b3a0_0* m8;
};
extern C_9b3a0_3 data_1ca7ff0;
void f_9b3a0(unsigned p0, float s0) {
    C_9b3a0_0* x20_1 = data_1ca7ff0.m0;
    C_9b3a0_0* x21_1 = data_1ca7ff0.m8;
    if (x20_1 != x21_1) {
        do {
            C_9b3a0_1* x8_3 = x20_1->m0;
            if (x8_3->mf0 == 1) {
                C_9b3a0_2* x0_1 = x8_3->m8;
                if (x0_1) {
                    x8_3->mfc = s0;
                    x0_1->sub_10ea990(p0, s0);
                }
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
    }
}
}

namespace at_9b420 {
struct C_9b420_0;
struct C_9b420_1;
struct C_9b420_2;
struct C_9b420_3;
struct C_9b420_0 {
    C_9b420_1* m0;
};
struct C_9b420_1 {
    char _0[0x8];
    C_9b420_2* m8;
    char _10[0xe0];
    unsigned char mf0;
};
struct C_9b420_2 {
    float sub_10ea990(unsigned, float);
};
struct C_9b420_3 {
    C_9b420_0* m0;
    C_9b420_0* m8;
};
extern C_9b420_3 data_1ca7ff0;
void f_9b420(unsigned p0) {
    C_9b420_0* x21_1 = data_1ca7ff0.m0;
    C_9b420_0* x20_1 = data_1ca7ff0.m8;
    if (x21_1 != x20_1) {
        C_9b420_1* x8_3 = x21_1->m0;
        if (x8_3->mf0 == 1) {
            C_9b420_2* x0_1 = x8_3->m8;
            if (x0_1) {
                x0_1->sub_10ea990(p0, 0.0f);
            }
        }
        C_9b420_0* x21_2 = x21_1 + 1;
        if (x21_2 != x20_1) {
            do {
                C_9b420_1* x8_4 = x21_2->m0;
                if (x8_4->mf0 == 1) {
                    C_9b420_2* x0_2 = x8_4->m8;
                    if (x0_2) {
                        x0_2->sub_10ea990(p0, 0.0f);
                    }
                }
                x21_2 = x21_2 + 1;
            } while (x20_1 != x21_2);
        }
    }
}
}

namespace at_9b4d0 {
struct C_9b4d0_0;
struct C_9b4d0_1;
struct C_9b4d0_2;
struct C_9b4d0_3;
struct C_9b4d0_0 {
    C_9b4d0_1* m0;
};
struct C_9b4d0_1 {
    char _0[0x8];
    C_9b4d0_2* m8;
    char _10[0xe0];
    unsigned char mf0;
    char _f1[0xb];
    float mfc;
};
struct C_9b4d0_2 {
    float sub_10ea990(unsigned, float);
};
struct C_9b4d0_3 {
    C_9b4d0_0* m0;
    C_9b4d0_0* m8;
};
extern C_9b4d0_3 data_1ca7ff0;
void f_9b4d0(unsigned p0, unsigned p1, float s0) {
    C_9b4d0_0* x21_1 = data_1ca7ff0.m0;
    C_9b4d0_0* x22_1 = data_1ca7ff0.m8;
    if (x21_1 != x22_1) {
        do {
            C_9b4d0_1* x8_3 = x21_1->m0;
            if (x8_3->mf0 == (unsigned char)p0) {
                C_9b4d0_2* x0_1 = x8_3->m8;
                if (x0_1) {
                    x8_3->mfc = s0;
                    x0_1->sub_10ea990(p1, s0);
                }
            }
            x21_1 = x21_1 + 1;
        } while (x22_1 != x21_1);
    }
}
}

namespace at_9b550 {
struct C_9b550_0;
struct C_9b550_1;
struct C_9b550_2;
struct C_9b550_3;
struct C_9b550_0 {
    C_9b550_1* m0;
};
struct C_9b550_1 {
    char _0[0x8];
    C_9b550_2* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_9b550_2 {
    void sub_10e98c0(unsigned);
};
struct C_9b550_3 {
    void sub_009b600();
    char _0[0x9c0];
    C_9b550_0* m9c0;
    C_9b550_0* m9c8;
};
extern C_9b550_3 data_1ca7630;
void f_9b550(unsigned p0) {
    data_1ca7630.sub_009b600();
    C_9b550_0* x21_1 = data_1ca7630.m9c0;
    C_9b550_0* x20_3 = data_1ca7630.m9c8;
    if (x21_1 != x20_3) {
        C_9b550_1* x8_1 = x21_1->m0;
        if (x8_1->m8) {
            x8_1->m58 = p0;
            C_9b550_1* x8_2 = x21_1->m0;
            C_9b550_2* x0_2 = x8_2->m8;
            if (x0_2) {
                x0_2->sub_10e98c0(x8_2->m58);
            }
        }
        C_9b550_0* x21_2 = x21_1 + 1;
        if (x21_2 != x20_3) {
            do {
                C_9b550_1* x8_3 = x21_2->m0;
                if (x8_3->m8) {
                    x8_3->m58 = p0;
                    C_9b550_1* x8_4 = x21_2->m0;
                    C_9b550_2* x0_3 = x8_4->m8;
                    if (x0_3) {
                        x0_3->sub_10e98c0(x8_4->m58);
                    }
                }
                x21_2 = x21_2 + 1;
            } while (x20_3 != x21_2);
        }
    }
}
}

namespace at_9c030 {
struct C_9c030_0;
struct C_9c030_1;
struct C_9c030_2;
struct C_9c030_3;
struct C_9c030_0 {
    C_9c030_1* m0;
};
struct C_9c030_1 {
    char _0[0x8];
    C_9c030_2* m8;
    char _10[0xe0];
    unsigned char mf0;
    char _f1[0xb];
    float mfc;
};
struct C_9c030_2 {
    void sub_10ea990(unsigned, float);
};
struct C_9c030_3 {
    C_9c030_0* m0;
    C_9c030_0* m8;
};
extern C_9c030_3 data_1ca7ff0;
void f_9c030() {
    C_9c030_0* x19_1 = data_1ca7ff0.m0;
    C_9c030_0* x20_1 = data_1ca7ff0.m8;
    if (x19_1 != x20_1) {
        do {
            C_9c030_1* x8_3 = x19_1->m0;
            if (x8_3->mf0 == 1) {
                C_9c030_2* x0_1 = x8_3->m8;
                if (x0_1) {
                    x0_1->sub_10ea990(8, x8_3->mfc);
                }
            }
            x19_1 = x19_1 + 1;
        } while (x20_1 != x19_1);
    }
}
}

namespace at_9c330 {
struct C_9c330;
struct C_9c330_1;
struct C_9c330_2;
struct C_9c330 {
    void f_9c330(C_9c330* x1, unsigned p2, unsigned p3, unsigned p4, float s0);
    C_9c330_1* m0;
};
struct C_9c330_1 {
    float sub_0099e70(unsigned, unsigned, float);
    char _0[0x8];
    C_9c330_2* m8;
};
struct C_9c330_2 {
    char _0[0x110];
    unsigned m110;
};
void C_9c330::f_9c330(C_9c330* x1, unsigned p2, unsigned p3, unsigned p4, float s0) {
    C_9c330* x22_1 = this;
    while (x1 != x22_1) {
        C_9c330_1* x0_1 = x22_1->m0;
        C_9c330_2* x8_1 = x0_1->m8;
        if (x8_1 && x8_1->m110 == p2) {
            x0_1->sub_0099e70(p3, p4, vGet(vOne(s0), 0));
        }
        x22_1 = x22_1 + 1;
    }
}
}

namespace at_9c470 {
struct C_9c470_0;
struct C_9c470_1;
struct C_9c470_2;
struct C_9c470_3;
struct C_9c470_0 {
    C_9c470_1* m0;
};
struct C_9c470_1 {
    unsigned long sub_0099ed0();
    char _0[0x8];
    C_9c470_2* m8;
};
struct C_9c470_2 {
    char _0[0x110];
    unsigned m110;
};
struct C_9c470_3 {
    C_9c470_0* m0;
    C_9c470_0* m8;
};
extern C_9c470_3 data_1ca7ff0;
unsigned long f_9c470(unsigned p0) {
    C_9c470_0* x9_1 = data_1ca7ff0.m0;
    C_9c470_0* x10_1 = data_1ca7ff0.m8;
    if (x9_1 != x10_1) {
        do {
            C_9c470_1* x8_3 = x9_1->m0;
            C_9c470_2* x11_1 = x8_3->m8;
            if (!x11_1 || x11_1->m110 != p0) {
                x9_1 = x9_1 + 1;
                if (x10_1 == x9_1) {
                    break;
                }
                continue;
            }
            return x8_3->sub_0099ed0();
        } while (1);
        return 0xfffffffffffffffful;
    }
    return 0xfffffffffffffffful;
}
}

namespace at_9c570 {
struct C_9c570_0;
struct C_9c570_1;
struct C_9c570_2;
struct C_9c570_3;
struct C_9c570_0 {
    C_9c570_1* m0;
};
struct C_9c570_1 {
    unsigned long sub_0099f20();
    char _0[0x8];
    C_9c570_2* m8;
};
struct C_9c570_2 {
    char _0[0x110];
    unsigned m110;
};
struct C_9c570_3 {
    C_9c570_0* m0;
    C_9c570_0* m8;
};
extern C_9c570_3 data_1ca7ff0;
unsigned long f_9c570(unsigned p0) {
    C_9c570_0* x9_1 = data_1ca7ff0.m0;
    C_9c570_0* x10_1 = data_1ca7ff0.m8;
    if (x9_1 != x10_1) {
        do {
            C_9c570_1* x8_3 = x9_1->m0;
            C_9c570_2* x11_1 = x8_3->m8;
            if (!x11_1 || x11_1->m110 != p0) {
                x9_1 = x9_1 + 1;
                if (x10_1 == x9_1) {
                    break;
                }
                continue;
            }
            return x8_3->sub_0099f20();
        } while (1);
        return 0xffffffff;
    }
    return 0xffffffff;
}
}

namespace at_9c9e0 {
struct C_9c9e0 {
    void sub_009ca60(unsigned char);
    void sub_009d070(unsigned char);
    void f_9c9e0(unsigned char p1);
    char _0[0x1];
    unsigned char m1;
    char _2[0x2];
    unsigned char m4;
    unsigned char m5;
};
void C_9c9e0::f_9c9e0(unsigned char p1) {
    if ((p1 - 5 & 255) <= 1) {
        unsigned char x19_1 = p1;
        if (m4 != (unsigned long)p1) {
            unsigned x8_4 = m1;
            if (x8_4 != 1) {
                if (x8_4 == 2) {
                    m5 = x19_1;
                } else {
                    sub_009d070(x19_1);
                    m4 = x19_1;
                }
                return;
            }
            sub_009ca60(x19_1);
            return;
        }
        return;
    }
}
}

namespace at_9ca60 {
struct C_9ca60;
struct C_9ca60_1;
struct C_9ca60_2;
struct C_9ca60_3;
struct C_9ca60 {
    void f_9ca60(unsigned p1);
    char _0[0x1];
    unsigned char m1;
    char _2[0x2];
    unsigned char m4;
    unsigned char m5;
};
struct C_9ca60_1 {
    void sub_0fa2720();
};
struct C_9ca60_2 {
    void sub_11140b0(unsigned);
};
struct C_9ca60_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009c5c0();
extern char data_1b50000;
extern C_9ca60_1 data_1cac798;
extern C_9ca60_2 data_1cac8d8;
extern C_9ca60_3 data_1cac978;
void C_9ca60::f_9ca60(unsigned p1) {
    m1 = 2;
    unsigned t1 = m4 - 5;
    m5 = p1;
    if (t1 <= 1) {
        if (!((unsigned long)__atomic_load_n(&data_1cac978.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac978) != 0) {
            data_1cac798.sub_0fa2720();
            sub_00001c0((void*)sub_009c5c0, &data_1cac798, &data_1b50000);
            __cxa_guard_release(&data_1cac978);
        }
        data_1cac8d8.sub_11140b0(0);
        return;
    }
}
}

namespace at_9cb00 {
struct C_9cb00 {
    void sub_009cb80(unsigned char);
    void sub_009cca0(unsigned char);
    void f_9cb00(unsigned char p1);
    unsigned char m0;
    char _1[0x1];
    unsigned char m2;
    unsigned char m3;
};
void C_9cb00::f_9cb00(unsigned char p1) {
    if ((p1 - 1 & 255) <= 3) {
        unsigned char x19_1 = p1;
        if (m2 != (unsigned long)p1) {
            unsigned x8_4 = m0;
            if (x8_4 != 2) {
                if (x8_4 != 1) {
                    sub_009cca0(x19_1);
                    m2 = x19_1;
                    return;
                }
                sub_009cb80(x19_1);
                return;
            }
            m3 = x19_1;
            return;
        }
        return;
    }
}
}

namespace at_9cb80 {
struct C_9cb80;
struct C_9cb80_1;
struct C_9cb80_2;
struct C_9cb80_3;
struct C_9cb80 {
    void f_9cb80(unsigned p1);
    unsigned char m0;
    char _1[0x1];
    unsigned char m2;
    unsigned char m3;
};
struct C_9cb80_1 {
    void sub_0fa2720();
    void sub_11158f0(unsigned);
};
struct C_9cb80_2 {
    void sub_1114d50(unsigned);
};
struct C_9cb80_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009c5c0();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_9cb80_1 data_1cac798;
extern C_9cb80_2 data_1cac830;
extern C_9cb80_3 data_1cac978;
void C_9cb80::f_9cb80(unsigned p1) {
    unsigned x8_2;
    m0 = 2;
    x8_2 = m2;
    m3 = p1;
    switch (x8_2) {
    case 1: case 2: goto L9cbc0;
    case 3: case 4: goto L9cbe8;
    default: goto n2;
    }
n2:;
    return;
L9cbc0:;
    if (!((unsigned long)__atomic_load_n(&data_1cac978.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac978) != 0) {
        goto n5;
    }
L9cbd0:;
    data_1cac798.sub_11158f0(0);
    return;
L9cbe8:;
    if (!((unsigned long)__atomic_load_n(&data_1cac978.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac978) != 0) {
        goto n6;
    }
L9cbf8:;
    data_1cac830.sub_1114d50(0);
    return;
n5:;
    data_1cac798.sub_0fa2720();
    sub_00001c0((void*)sub_009c5c0, &data_1cac798, &data_1b50000);
    __cxa_guard_release(&data_1cac978);
    goto L9cbd0;
n6:;
    data_1cac798.sub_0fa2720();
    sub_00001c0((void*)sub_009c5c0, &data_1cac798, &data_1b50000);
    __cxa_guard_release(&data_1cac978);
    goto L9cbf8;
}
}

namespace at_9d220 {
struct C_9d220_5;
struct C_9d220_4;
struct C_9d220_3;
struct C_9d220_2;
struct C_9d220_1;
struct C_9d220;
struct C_9d220_5 {
    void sub_00a7760();
};
struct C_9d220_4 {
    void sub_00985b0();
};
struct C_9d220_3 {
    void sub_009a4e0();
};
struct C_9d220_2 {
    void sub_00ac720();
};
struct C_9d220_1 {
    void sub_009c5f0();
};
struct C_9d220 {
    void sub_009d2c0();
    void f_9d220();
    char _0[0x40];
    C_9d220_1 m40;
    char _41[0xf];
    C_9d220_2 m50;
    char _51[0x586f];
    C_9d220_3 m58c0;
    char _58c1[0x9ef];
    C_9d220_4 m62b0;
    char _62b1[0x28ff];
    C_9d220_5 m8bb0;
    char _8bb1[0x56f];
    void* m9120;
    void* m9128;
    char _9130[0x2e8];
    unsigned char m9418;
};
void lib_operator_delete__(void*) __asm__("operator delete[]");
LOCAL void C_9d220::f_9d220() {
    if (m9418 != 0) {
        sub_009d2c0();
    }
    m9418 = 0;
    void* x0_2 = m9128;
    m9128 = nullptr;
    if (x0_2) {
        delete[] (char*)x0_2;
    }
    void* x0_3 = m9120;
    m9120 = nullptr;
    if (x0_3) {
        delete[] (char*)x0_3;
    }
    m8bb0.sub_00a7760();
    m62b0.sub_00985b0();
    m58c0.sub_009a4e0();
    m50.sub_00ac720();
    m40.sub_009c5f0();
}
}

}
// family 0x00905b0 _ZN3per8at_905b07f_905b0EPNS0_9C_905b0_0EPNS0_9C_905b0_1E
// family 0x00927c0 _ZN3per8at_927c07C_927c07f_927c0Ev
// family 0x0092fa0 _ZN3per8at_92fa07C_92fa07f_92fa0Ev
// family 0x0093710 _ZN3per8at_937107C_937107f_93710Ev
// family 0x0094260 _ZN3per8at_942607C_942607f_94260Ev
// family 0x0095120 _ZN3per8at_951207C_951207f_95120Ev
// family 0x0095320 _ZN3per8at_953207C_953207f_95320Ev
// family 0x0095600 _ZN3per8at_956007f_95600EPvS1_
// family 0x0095830 _ZN3per8at_958307f_95830Ev
// family 0x0095870 _ZN3per8at_958707f_95870Ev
// family 0x00958e0 _ZN3per8at_958e07C_958e07f_958e0EPNS0_9C_958e0_4E
// family 0x0095b50 _ZN3per8at_95b507C_95b507f_95b50EPNS0_9C_95b50_3E
// family 0x0095c50 _ZN3per8at_95c507C_95c507f_95c50Ev
// family 0x0095ce0 _ZN3per8at_95ce07C_95ce07f_95ce0Ev
// family 0x0095e50 _ZN3per8at_95e507C_95e507f_95e50Ev
// family 0x0095ed0 _ZN3per8at_95ed07C_95ed07f_95ed0Ev
// family 0x0096090 _ZN3per8at_960907C_960907f_96090Ev
// family 0x0096180 _ZN3per8at_961807f_96180EPvS1_
// family 0x00963f0 _ZN3per8at_963f07f_963f0Ev
// family 0x0096410 _ZN3per8at_964107C_964107f_96410Ev
// family 0x00964c0 _ZN3per8at_964c07C_964c07f_964c0Ev
// family 0x00965a0 _ZN3per8at_965a07f_965a0EPvPNS0_9C_965a0_2E
// family 0x0096740 _ZN3per8at_967407C_967407f_96740Ev
// family 0x0096800 _ZN3per8at_968007C_968007f_96800Ev
// family 0x0096a20 _ZN3per8at_96a207f_96a20EPNS0_9C_96a20_1E
// family 0x0096af0 _ZN3per8at_96af07f_96af0EPNS0_9C_96af0_1E
// family 0x0096bc0 _ZN3per8at_96bc07C_96bc07f_96bc0Ev
// family 0x0096ca0 _ZN3per8at_96ca07C_96ca07f_96ca0Ev
// family 0x0096dc0 _ZN3per8at_96dc07f_96dc0Ev
// family 0x0096de0 _ZN3per8at_96de07C_96de07f_96de0EPNS0_9C_96de0_1E
// family 0x0097050 _ZN3per8at_970507C_970507f_97050Ev
// family 0x00972f0 _ZN3per8at_972f07f_972f0Ev
// family 0x0097310 _ZN3per8at_973107C_973107f_97310EPNS0_9C_97310_1E
// family 0x0097580 _ZN3per8at_975807C_975807f_97580Ev
// family 0x0097820 _ZN3per8at_978207f_97820Ev
// family 0x00985b0 _ZN3per8at_985b07C_985b07f_985b0Ev
// family 0x0098620 _ZN3per8at_986207C_986207f_98620Ev
// family 0x0099640 _ZN3per8at_996407C_996407f_99640Ev
// family 0x0099ed0 _ZN3per8at_99ed07f_99ed0EPv
// family 0x0099f20 _ZN3per8at_99f207f_99f20EPv
// family 0x009a4e0 _ZN3per8at_9a4e07C_9a4e07f_9a4e0Ev
// family 0x009b3a0 _ZN3per8at_9b3a07f_9b3a0Ejf
// family 0x009b420 _ZN3per8at_9b4207f_9b420Ej
// family 0x009b4d0 _ZN3per8at_9b4d07f_9b4d0Ejjf
// family 0x009b550 _ZN3per8at_9b5507f_9b550Ej
// family 0x009c030 _ZN3per8at_9c0307f_9c030Ev
// family 0x009c330 _ZN3per8at_9c3307C_9c3307f_9c330EPS1_jjjf
// family 0x009c470 _ZN3per8at_9c4707f_9c470Ej
// family 0x009c570 _ZN3per8at_9c5707f_9c570Ej
// family 0x009c9e0 _ZN3per8at_9c9e07C_9c9e07f_9c9e0Eh
// family 0x009ca60 _ZN3per8at_9ca607C_9ca607f_9ca60Ej
// family 0x009cb00 _ZN3per8at_9cb007C_9cb007f_9cb00Eh
// family 0x009cb80 _ZN3per8at_9cb807C_9cb807f_9cb80Ej
// family 0x009d220 _ZN3per8at_9d2207C_9d2207f_9d220Ev
