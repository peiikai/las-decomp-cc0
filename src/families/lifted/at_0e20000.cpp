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
#include "actor/single.h"

namespace per {
namespace at_e20520 {
struct C_e20520;
struct C_e20520_1;
struct C_e20520_2;
struct C_e20520_3;
struct C_e20520 {
    unsigned f_e20520(C_e20520_2* x1, C_e20520_3* x2);
    C_e20520_1* m0;
};
struct C_e20520_1 {
    char _0[0x10];
    unsigned m10;
};
struct C_e20520_2 {
    C_e20520_1* m0;
};
struct C_e20520_3 {
    C_e20520_1* m0;
};
unsigned C_e20520::f_e20520(C_e20520_2* x1, C_e20520_3* x2) {
    C_e20520_1* x9_1 = x1->m0;
    C_e20520_1* x8_1 = m0;
    C_e20520_1* x10_1 = x2->m0;
    unsigned x11_1 = x9_1->m10;
    unsigned x12_1 = x10_1->m10;
    if ((int)x11_1 < (int)x8_1->m10) {
        if ((int)x12_1 < (int)x11_1) {
            m0 = x10_1;
            x2->m0 = x8_1;
            return 1;
        }
        m0 = x9_1;
        x1->m0 = x8_1;
        C_e20520_1* x9_3 = x2->m0;
        if ((int)x9_3->m10 < (int)x8_1->m10) {
            x1->m0 = x9_3;
            x2->m0 = x8_1;
            return 2;
        }
        return 1;
    }
    if ((int)x12_1 < (int)x11_1) {
        x1->m0 = x10_1;
        x2->m0 = x9_1;
        C_e20520_1* x9_2 = x1->m0;
        C_e20520_1* x8_2 = m0;
        if ((int)x9_2->m10 < (int)x8_2->m10) {
            m0 = x9_2;
            x1->m0 = x8_2;
            return 2;
        }
        return 1;
    }
    return 0;
}
}

namespace at_e20770 {
struct C_e20770_0;
struct C_e20770_1;
struct C_e20770_2;
struct C_e20770_3;
struct C_e20770_4;
struct C_e20770_6;
struct C_e20770_5;
struct C_e20770_0 {
    C_e20770_2* m0;
};
struct C_e20770_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_e20770_2 {
    char _0[0x8];
    Owner* m8;
    unsigned m10;
};
struct C_e20770_3 {
    char _0[0x8];
    C_e20770_4* m8;
    C_e20770_1* m10;
    C_e20770_1* m18;
};
struct C_e20770_4 {
    char _0[0x10];
    unsigned m10;
};
struct C_e20770_6 {
};
struct C_e20770_5 {
    C_e20770_2* m0;
    C_e20770_6 m8;
    char _9[0x7];
    C_e20770_0 m10;
    C_e20770_0 m18;
};
void sub_0e20520(void*, void*, void*);
void f_e20770(C_e20770_5* x0, C_e20770_0* x1) {
    Owner* x0_1;
    Owner* x0_3;
    C_e20770_0* x21_1;
    C_e20770_1* x22_1;
    C_e20770_2* x22_2;
    unsigned long x23_1;
    C_e20770_2* x24_1;
    unsigned long x25_1;
    C_e20770_3* x26_1;
    C_e20770_0* x8_1;
    unsigned x8_2;
    C_e20770_1* x8_3;
    C_e20770_4* x8_4;
    C_e20770_5* x8_7;
    C_e20770_2* x9_1;
    unsigned x9_3;
    x21_1 = &x0->m10;
    sub_0e20520(x0, &x0->m8, x21_1);
    x8_1 = &x0->m18;
    if (x8_1 == x1) {
        goto Le20858;
    }
n1:;
    x23_1 = 0;
Le207b0:;
    x9_1 = x21_1->m0;
    x24_1 = x8_1->m0;
    x21_1 = x8_1;
    x8_2 = x24_1->m10;
    if ((int)x8_2 >= (int)x9_1->m10) {
        goto Le20848;
    }
n2:;
    x25_1 = x23_1;
    x21_1->m0 = nullptr;
Le207d4:;
    x26_1 = (C_e20770_3*)((char*)x0 + x25_1);
    x8_3 = x26_1->m10;
    x22_1 = x26_1->m18;
    x26_1->m10 = nullptr;
    x26_1->m18 = x8_3;
    if (!x22_1) {
        goto Le207f8;
    }
n3:;
    x0_1 = x22_1->m8;
    if (!x0_1) {
        goto Le207f0;
    }
n4:;
    x0_1->__release_weak();
Le207f0:;
    ::operator delete(x22_1);
Le207f8:;
    if (x25_1 == 0xfffffffffffffff0ul) {
        goto Le20824;
    }
n5:;
    x8_4 = x26_1->m8;
    x9_3 = x24_1->m10;
    x25_1 = (unsigned long)((char*)x25_1 - 8);
    if ((int)x9_3 < (int)x8_4->m10) {
        goto Le207d4;
    }
n6:;
    x8_7 = (C_e20770_5*)((unsigned long)((char*)x0 + x25_1) + 24);
    goto Le20828;
Le20824:;
    x8_7 = x0;
Le20828:;
    x22_2 = x8_7->m0;
    x8_7->m0 = x24_1;
    if (!x22_2) {
        goto Le20848;
    }
n7:;
    x0_3 = x22_2->m8;
    if (!x0_3) {
        goto Le20840;
    }
n8:;
    x0_3->__release_weak();
Le20840:;
    ::operator delete(x22_2);
Le20848:;
    x8_1 = x21_1 + 1;
    x23_1 = x23_1 + 8;
    if (x8_1 != x1) {
        goto Le207b0;
    }
Le20858:;
}
}

namespace at_e211a0 {
struct C_e211a0;
struct C_e211a0_1;
struct C_e211a0 {
    void sub_0e21280();
    void sub_0e21300();
    void sub_0fac040();
    void f_e211a0();
    char _0[0xa2];
    unsigned short ma2;
    char _a4[0x1ac];
    C_e211a0_1* m250;
    char _258[0x4c];
    unsigned m2a4;
    char _2a8[0x2];
    unsigned char m2aa;
    unsigned char m2ab;
};
struct C_e211a0_1 {
    void sub_0022df0(void*);
    unsigned sub_0023490(unsigned);
    char _0[0x7a];
    unsigned char m7a;
    unsigned char m7b;
};
void sub_0022df0();
void C_e211a0::f_e211a0() {
    C_e211a0_1* x0_5;
    unsigned x8_2;
    unsigned x8_4;
    if (!(m250->sub_0023490(1) >> 0 & 1)) {
        goto Le211dc;
    }
n1:;
    if (m2ab == 0) {
        goto Le211e8;
    }
n2:;
    x8_2 = m2a4;
    if ((int)x8_2 > 0) {
        goto n3;
    }
Le21208:;
    m250->sub_0022df0(nullptr);
    x0_5 = m250;
    if (!x0_5) {
        goto Le2124c;
    }
    goto n6;
n3:;
    m2a4 = x8_2 - 1;
Le211dc:;
    return;
Le211e8:;
    x8_4 = m2aa;
    if (x8_4 == 0) {
        goto Le21268;
    }
n4:;
    if (x8_4 != 1) {
        goto Le211dc;
    }
n5:;
    sub_0e21280();
    return;
n6:;
    if (x0_5->m7a == 4) {
        goto Le21238;
    }
n7:;
    ((void (*)(unsigned long, unsigned))sub_0022df0)((unsigned long)x0_5, 2);
    x0_5 = m250;
    if (!x0_5) {
        goto Le2124c;
    }
Le21238:;
    if (x0_5->m7b == 4) {
        goto Le2124c;
    }
n9:;
    ((void (*)(unsigned long, unsigned))sub_0022df0)((unsigned long)x0_5, 3);
Le2124c:;
    ma2 = ma2 | 4;
    sub_0fac040();
    return;
Le21268:;
    sub_0e21300();
}
}

namespace at_e214a0 {
struct C_e214a0;
struct C_e214a0_1;
struct C_e214a0 {
    unsigned f_e214a0();
    C_e214a0_1* m0;
    Owner* m8;
};
struct C_e214a0_1 {
    char _0[0x40];
    unsigned m40;
};
unsigned C_e214a0::f_e214a0() {
    Owner* x0_2;
    unsigned x19_2;
    C_e214a0_1* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        x19_2 = x8_1->m40 >> 31;
    } else {
        x19_2 = 1;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_e21530 {
struct C_e21530;
struct C_e21530_1;
struct C_e21530 {
    unsigned f_e21530();
    C_e21530_1* m0;
    Owner* m8;
};
struct C_e21530_1 {
    char _0[0x40];
    unsigned m40;
};
unsigned C_e21530::f_e21530() {
    Owner* x0_2;
    unsigned x19_2;
    C_e21530_1* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        x19_2 = x8_1->m40 >> 31 ^ 1;
    } else {
        x19_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return (unsigned long)x19_2;
}
}

namespace at_e215c0 {
struct C_e215c0;
struct C_e215c0_1;
struct C_e215c0_2;
struct C_e215c0 {
    void f_e215c0();
    C_e215c0_1* m0;
    C_e215c0_1* m8;
};
struct C_e215c0_1 {
    C_e215c0_2* m0;
};
struct C_e215c0_2 {
    char _0[0x8];
    Owner* m8;
};
void C_e215c0::f_e215c0() {
    C_e215c0_1* x21_1 = m0;
    if (x21_1) {
        C_e215c0_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = (C_e215c0_1*)((char*)x22_1 - 8);
            C_e215c0_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                Owner* x0_1 = x20_1->m8;
                if (x0_1) {
                    x0_1->__release_weak();
                }
                ::operator delete(x20_1);
            }
        }
        C_e215c0_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_e23d00 {
struct C_e23d00_4;
struct C_e23d00;
struct C_e23d00_1;
struct C_e23d00_2;
struct C_e23d00_3;
struct C_e23d00_4 {
};
struct C_e23d00 {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    void sub_0e24aa0();
    void f_e23d00();
    char _8[0x1a8];
    C_e23d00_4 m1b0;
    char _1b1[0xf7];
    C_e23d00_3* m2a8;
    Owner* m2b0;
};
struct C_e23d00_1 {
    void sub_0e24ae0(void*, void*, void*);
    C_e23d00_3* m0;
    Owner* m8;
};
struct C_e23d00_2 {
    void* m0;
    unsigned long m8;
};
struct C_e23d00_3 {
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
    char _8[0x38];
    unsigned m40;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16cedd5;
void C_e23d00::f_e23d00() {
    C_e23d00_1 fr10;
    C_e23d00_2 fr0;
    sub_0e24aa0();
    fr0.m0 = &data_16cedd5;
    fr0.m8 = 17;
    fr10.sub_0e24ae0(this, &fr0, &m1b0);
    C_e23d00_3* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m2b0;
    m2a8 = x8_4;
    m2b0 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_e23d00_3* x0_2 = m2a8;
    bool x8_7 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_7 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    put<21>(&fr10, this);
    Owner* x20_3 = fr10.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    v18();
}
}

namespace at_e270b0 {
struct C_e270b0;
struct C_e270b0_1;
struct C_e270b0_2;
struct C_e270b0_3;
struct C_e270b0_4;
struct C_e270b0_5;
struct C_e270b0_6;
struct C_e270b0_7;
struct C_e270b0 {
    void f_e270b0(C_e270b0_7* x1);
    void* m0;
    void* m8;
};
struct C_e270b0_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x1b4];
    void* m1f8;
};
struct C_e270b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e270b0_3 {
    void sub_096a340(void*);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_e270b0_4 {
    void sub_0e26ff0(void*);
    char _0[0x10];
};
struct C_e270b0_5 {
    void sub_0076050(void*, void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_e270b0_6 {
    void* m0;
    void* m8;
};
struct C_e270b0_7 {
    char _0[0x2a8];
    C_e270b0_1* m2a8;
    C_e270b0_2* m2b0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_placedv_46(void*, void*, void*) __asm__("placedv:46");
void C_e270b0::f_e270b0(C_e270b0_7* x1) {
    C_e270b0_1* x0_3;
    Owner* x19_2;
    C_e270b0_2* x21_1;
    C_e270b0_1* x8_1;
    void* x8_6;
    C_e270b0_3 fr68;
    C_e270b0_4 fr58;
    C_e270b0_5 fr10;
    C_e270b0_6 fr0;
    x8_1 = x1->m2a8;
    x21_1 = x1->m2b0;
    if (!x21_1) {
        goto Le270ec;
    }
n1:;
    ((Owner*)x21_1)->__add_shared();
Le270ec:;
    if (x8_1 && !((unsigned long)x8_1->m43 >> 6 & 1)) {
        goto Le2719c;
    }
Le270f8:;
    fr68.m8 = nullptr;
    fr68.m10 = nullptr;
    fr68.m0 = nullptr;
Le27100:;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le271b0;
    }
Le2711c:;
    if (!fr68.m0) {
        goto Le271d0;
    }
Le27124:;
    if (!fr68.m10) {
        goto Le271d0;
    }
n7:;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_2e = fr68.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr58.sub_0e26ff0(x1);
    fr10.m38 = nullptr;
    fr10.m40 = nullptr;
    fr10.m0 = nullptr;
    fr10.m28 = nullptr;
    fr10.m30 = nullptr;
    fr10.m18 = nullptr;
    fr10.m20 = nullptr;
    fr10.m8 = nullptr;
    fr10.m10 = nullptr;
    {
    auto c23_ = [&]() INLINE {
    };
    Guard<decltype(c23_)> c23{c23_, true};
    fr10.sub_0076050(&fr68, &fr58);
    c23.on = false;
    }
    x8_6 = fr10.m40;
    x0_3 = x1->m2a8;
    fr0.m0 = &fr10;
    fr0.m8 = x8_6;
    {
    auto c24_ = [&]() INLINE {
    };
    Guard<decltype(c24_)> c24{c24_, true};
    put<46, unsigned long>(this, x0_3, (unsigned long)&fr0);
    c24.on = false;
    }
    c01.on = false;
    }
    goto tail1;
Le27188:;
    return;
Le2719c:;
    {
    auto c25_ = [&]() INLINE {
        if (x21_1) {
            ((Owner*)x21_1)->__release_shared();
        }
    };
    Guard<decltype(c25_)> c25{c25_, true};
    fr68.sub_096a340(x1->m2a8->m1f8);
    c25.on = false;
    }
    goto Le27100;
Le271b0:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (fr68.m0) {
        goto Le27124;
    }
Le271d0:;
    m0 = nullptr;
    m8 = nullptr;
tail1:;
    x19_2 = fr68.m8;
    if (!x19_2) {
        goto Le27188;
    }
n11:;
    x19_2->__release_shared();
    goto Le27188;
}
}

namespace at_e27d30 {
struct C_e27d30 {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    void sub_0e27d70();
    void f_e27d30(void* x1);
};
void C_e27d30::f_e27d30(void* x1) {
    if (x1) {
        sub_0e27d70();
    }
    v32();
}
}

namespace at_e281e0 {
struct C_e281e0;
struct C_e281e0_4;
struct C_e281e0_1;
struct C_e281e0_5;
struct C_e281e0_2;
struct C_e281e0_3;
struct C_e281e0 {
    void f_e281e0(void* x1);
    char _0[0x8];
    C_e281e0_1* m8;
};
struct C_e281e0_4 {
    void sub_0e282f0(void*);
};
struct C_e281e0_1 {
    char _0[0x2a8];
    C_e281e0_4 m2a8;
    char _2a9[0x7];
    C_e281e0_2* m2b0;
    unsigned long m2b8;
};
struct C_e281e0_5 {
};
struct C_e281e0_2 {
    void* m0;
    Owner* m8;
    C_e281e0_5 m10;
};
struct C_e281e0_3 {
    void sub_002ebe0(void*);
    void* m0;
    Owner* m8;
};
void C_e281e0::f_e281e0(void* x1) {
    C_e281e0_1* x19_1;
    Owner* x19_2;
    void* x8_1;
    Owner* x8_2;
    C_e281e0_2* x9_1;
    C_e281e0_3 fr0;
    x19_1 = m8;
    fr0.sub_002ebe0(x1);
    x8_1 = fr0.m0;
    if (x8_1) {
        x9_1 = x19_1->m2b0;
        if (x9_1 < *(__typeof__(x9_1)*)&x19_1->m2b8) {
            x9_1->m0 = x8_1;
            x8_2 = fr0.m8;
            x9_1->m8 = x8_2;
            if (x8_2) {
                x8_2->__add_weak();
            }
            x19_1->m2b0 = (C_e281e0_2*)&x19_1->m2b0->m10;
        } else {
            {
            auto c3_ = [&]() INLINE {
                Owner* x20_1e = fr0.m8;
                if (x20_1e) {
                    x20_1e->__release_shared();
                }
            };
            Guard<decltype(c3_)> c3{c3_, true};
            x19_1->m2a8.sub_0e282f0(&fr0);
            c3.on = false;
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e28b20 {
struct C_e28b20;
struct C_e28b20_1;
struct C_e28b20_2;
struct C_e28b20 {
    void sub_0e28bc0(void*, void*);
    void f_e28b20(void* x1);
};
struct C_e28b20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e28b20_2 {
    void* m0;
    char _8[0x18];
    C_e28b20_1* m20;
    char _28[0x8];
};
extern char data_1c24d20;
void C_e28b20::f_e28b20(void* x1) {
    C_e28b20_1* x0_1p;
    C_e28b20_2 fr0;
    fr0.m0 = &data_1c24d20;
    fr0.m20 = (C_e28b20_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_e28b20_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e28bc0(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_e28fc0 {
struct C_e28fc0_2;
struct C_e28fc0_0;
struct C_e28fc0_3;
struct C_e28fc0_1;
struct C_e28fc0_2 {
    void sub_0e28d90(void*);
};
struct C_e28fc0_0 {
    void* m0;
    char _8[0x8];
    C_e28fc0_2 m10;
};
struct C_e28fc0_3 {
};
struct C_e28fc0_1 {
    char _0[0x10];
    C_e28fc0_3 m10;
};
extern char data_1c24d68;
void* f_e28fc0(C_e28fc0_1* x0) {
    C_e28fc0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e28fc0_0*)::operator new(64);
    x0_2->m0 = &data_1c24d68;
    cw.on = true;
    x0_2->m10.sub_0e28d90(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_e29020 {
struct C_e29020_2;
struct C_e29020_0;
struct C_e29020_3;
struct C_e29020_1;
struct C_e29020_2 {
};
struct C_e29020_0 {
    char _0[0x10];
    C_e29020_2 m10;
};
struct C_e29020_3 {
    void sub_0e28d90(void*);
};
struct C_e29020_1 {
    void* m0;
    char _8[0x8];
    C_e29020_3 m10;
};
extern char data_1c24d68;
void f_e29020(C_e29020_0* x0, C_e29020_1* x1) {
    x1->m0 = &data_1c24d68;
    x1->m10.sub_0e28d90(&x0->m10);
}
}

namespace at_e299e0 {
struct C_e299e0;
struct C_e299e0_1;
struct C_e299e0 {
    void sub_001da50();
    void f_e299e0();
    void* m0;
    char _8[0x2a0];
    C_e299e0_1* m2a8;
    C_e299e0_1* m2b0;
};
struct C_e299e0_1 {
    char _0[0x8];
    Owner* m8;
};
extern char data_1c24de8;
void C_e299e0::f_e299e0() {
    C_e299e0_1* x20_1 = m2a8;
    m0 = &data_1c24de8;
    if (x20_1) {
        C_e299e0_1* x8_3 = m2b0;
        while (x8_3 != x20_1) {
            x8_3 = x8_3 - 1;
            Owner* x0_1 = x8_3->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
        }
        C_e299e0_1* x0_2 = m2a8;
        m2b0 = x20_1;
        ::operator delete(x0_2);
    }
    sub_001da50();
    ::operator delete(this);
}
}

namespace at_e29ef0 {
struct C_e29ef0;
struct C_e29ef0_1;
struct C_e29ef0_2;
struct C_e29ef0_3;
struct C_e29ef0 {
    void sub_001de40() noexcept;
    void f_e29ef0() noexcept;
    char _0[0x2c0];
    unsigned m2c0;
};
struct C_e29ef0_1 {
    char _0[0xd8];
    C_e29ef0_3* md8;
};
struct C_e29ef0_2 {
    C_e29ef0_1* m0;
};
struct C_e29ef0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void sub_0dee060(void*) noexcept;
void sub_0dee290(unsigned);
extern C_e29ef0_2 data_1cbb110;
void C_e29ef0::f_e29ef0() noexcept {
    C_e29ef0_1* x0_4;
    C_e29ef0_1* x20_1;
    C_e29ef0_1* x21_1;
    x20_1 = data_1cbb110.m0;
    auto cw_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x20_1) {
        x0_4 = (C_e29ef0_1*)::operator new(464);
        x20_1 = x0_4;
        cw.on = true;
        sub_0dee290((unsigned)(unsigned long)x0_4);
        cw.on = false;
        x21_1 = data_1cbb110.m0;
        data_1cbb110.m0 = x20_1;
        if (x21_1) {
            sub_0dee060(x21_1);
            ::operator delete(x21_1);
            x20_1 = data_1cbb110.m0;
        }
    }
    x20_1->md8->v5(m2c0);
    sub_001de40();
}
}

namespace at_e2b740 {
struct C_e2b740;
struct C_e2b740_1;
struct C_e2b740_2;
struct C_e2b740_3;
struct C_e2b740 {
    void f_e2b740();
    C_e2b740_2* m0;
    Owner* m8;
};
struct C_e2b740_1 {
    char _0[0x24];
    unsigned char m24;
};
struct C_e2b740_2 {
    char _0[0xa8];
    unsigned ma8;
};
struct C_e2b740_3 {
    unsigned long m0;
};
void sub_0dee060(unsigned long);
void sub_0dee290(unsigned);
C_e2b740_1* sub_0df2bf0(unsigned long, unsigned);
extern __attribute__((aligned(8))) C_e2b740_3 data_1cbb110;
void C_e2b740::f_e2b740() {
    C_e2b740_1* x0_2;
    unsigned long x0_4;
    Owner* x19_1;
    unsigned long x20_1;
    unsigned long x21_1;
    C_e2b740_2* x22_1;
    x22_1 = m0;
    x19_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    x20_1 = data_1cbb110.m0;
    if (x20_1 == 0) {
        {
        auto c01_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        x0_4 = (unsigned long)::operator new(464);
        x20_1 = x0_4;
        {
        auto c11_ = [&]() INLINE {
            ::operator delete((void*)x20_1);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0dee290((unsigned)x0_4);
        c11.on = false;
        }
        c01.on = false;
        }
        x21_1 = data_1cbb110.m0;
        data_1cbb110.m0 = x20_1;
        if (x21_1 != 0) {
            sub_0dee060(x21_1);
            ::operator delete((void*)x21_1);
            x20_1 = data_1cbb110.m0;
        }
    }
    x0_2 = sub_0df2bf0(x20_1 + 72, x22_1->ma8);
    if (x0_2) {
        x0_2->m24 = 1;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_e2b870 {
struct C_e2b870_2;
struct C_e2b870;
struct C_e2b870_1;
struct C_e2b870_2 {
    void sub_001da50();
    void* m0;
};
struct C_e2b870 {
    void f_e2b870();
    void* m0;
    char _8[0x18];
    C_e2b870_2 m20;
    char _28[0x2a0];
    C_e2b870_1* m2c8;
    C_e2b870_1* m2d0;
};
struct C_e2b870_1 {
    char _0[0x8];
    Owner* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c24db0;
extern char data_1c24de8;
void C_e2b870::f_e2b870() {
    m0 = &data_1c24db0;
    m20.m0 = &data_1c24de8;
    C_e2b870_1* x21_1 = m2c8;
    if (x21_1) {
        C_e2b870_1* x8_5 = m2d0;
        while (x8_5 != x21_1) {
            x8_5 = x8_5 - 1;
            Owner* x0_1 = x8_5->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
        }
        C_e2b870_1* x0_2 = m2c8;
        m2d0 = x21_1;
        ::operator delete(x0_2);
    }
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e2b900 {
struct C_e2b900_2;
struct C_e2b900;
struct C_e2b900_1;
struct C_e2b900_2 {
    void sub_001da50();
    void* m0;
};
struct C_e2b900 {
    void f_e2b900();
    void* m0;
    char _8[0x18];
    C_e2b900_2 m20;
    char _28[0x2a0];
    C_e2b900_1* m2c8;
    C_e2b900_1* m2d0;
};
struct C_e2b900_1 {
    char _0[0x8];
    Owner* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c24db0;
extern char data_1c24de8;
void C_e2b900::f_e2b900() {
    m0 = &data_1c24db0;
    m20.m0 = &data_1c24de8;
    C_e2b900_1* x21_1 = m2c8;
    if (x21_1) {
        C_e2b900_1* x8_5 = m2d0;
        while (x8_5 != x21_1) {
            x8_5 = x8_5 - 1;
            Owner* x0_1 = x8_5->m8;
            if (x0_1) {
                x0_1->__release_weak();
            }
        }
        C_e2b900_1* x0_2 = m2c8;
        m2d0 = x21_1;
        ::operator delete(x0_2);
    }
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_e2c1b0 {
struct C_e2c1b0 {
    void sub_001bdb0(void*);
    void f_e2c1b0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0xc0];
    void* m3b8;
    unsigned char m3c0;
    char _3c1[0x7];
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    char _3e8[0x8];
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
    void* m410;
    void* m418;
    unsigned m420;
};
extern char data_1b52ed0;
extern char data_1c24fe8;
extern char data_1c25120;
void C_e2c1b0::f_e2c1b0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c24fe8;
    m2b0 = &data_1c25120;
    m3b8 = &data_1b52ed0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m3c0 = 0;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3f0 = nullptr;
    m3f8 = nullptr;
    m400 = nullptr;
    m408 = nullptr;
    m410 = nullptr;
    m418 = nullptr;
    m420 = 0;
    ma4 = x8_7 | 16393;
}
}

namespace at_e2c4b0 {
struct C_e2c4b0;
struct C_e2c4b0_1;
struct C_e2c4b0_2;
struct C_e2c4b0 {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    void sub_0e2e070();
    void sub_0e2e350();
    void sub_0e2e760();
    void f_e2c4b0();
};
struct C_e2c4b0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_e2c4b0_2 {
    char _0[0x8];
    Owner* m8;
};
void sub_001e6f0();
void lib_placed_sub_001e6f0(void*, void*) __asm__("placed:sub_001e6f0");
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_e2c4b0::f_e2c4b0() {
    C_e2c4b0_1 fr10;
    C_e2c4b0_2 fr0;
    new (&fr0) Ret(((Ret (*)(unsigned long))sub_001e6f0)((unsigned long)this));
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0e2e070();
    sub_0e2e350();
    sub_0e2e760();
    put<21>(&fr10, this);
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    v18();
}
}

namespace at_e2e070 {
struct C_e2e070;
struct C_e2e070_1;
struct C_e2e070_2;
struct C_e2e070_3;
struct C_e2e070_4;
struct C_e2e070_5;
struct C_e2e070_6;
struct C_e2e070_7;
struct C_e2e070 {
    void f_e2e070();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x118];
    void* m130;
    char _138[0x2b8];
    C_e2e070_1* m3f0;
    Owner* m3f8;
};
struct C_e2e070_1 {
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
    virtual void v15();
    virtual void v16(unsigned);
};
struct C_e2e070_2 {
    void sub_0d15d20() noexcept;
};
struct C_e2e070_3 {
    void sub_1047430(void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_e2e070_4 {
    void sub_0d1ac60(void*, void*, void*);
    C_e2e070_1* m0;
    Owner* m8;
};
struct C_e2e070_5 {
    void* m0;
    unsigned long m8;
};
struct C_e2e070_6 {
    void sub_0e2d250(void*, void*);
    void* m0;
    C_e2e070_2* m8;
};
struct C_e2e070_7 {
    void* m0;
    Owner* m8;
    void* m10;
};
extern char data_16cedc6;
void C_e2e070::f_e2e070() {
    C_e2e070_1* x0_5;
    C_e2e070_2* x19_1;
    Owner* x19_2;
    Owner* x21_1;
    Owner* x21_2;
    Owner* x21_3;
    Owner* x21_4;
    void* x2_3;
    void* x8_4;
    C_e2e070_1* x8_7;
    Owner* x9_3;
    C_e2e070_3 fr48;
    C_e2e070_4 fr38;
    C_e2e070_5 fr28;
    C_e2e070_6 fr18;
    C_e2e070_7 fr0;
    fr48.sub_1047430(m130, 0);
    fr28.m0 = &data_16cedc6;
    fr28.m8 = 14;
    {
    auto c01_ = [&]() INLINE {
        Owner* x19_3e = fr48.m8;
        if (x19_3e) {
            x19_3e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr18.sub_0e2d250(m8, m10);
    x2_3 = fr18.m0;
    x19_1 = fr18.m8;
    x8_4 = fr48.m0;
    x21_1 = fr48.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    fr0.m0 = x8_4;
    fr0.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    fr0.m10 = fr48.m10;
    {
    auto c17_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
        fr18.m8->sub_0d15d20();
    };
    Guard<decltype(c17_)> c17{c17_, true};
    fr38.sub_0d1ac60(&fr28, x2_3, &fr0);
    c17.on = false;
    }
    x8_7 = fr38.m0;
    x9_3 = fr38.m8;
    fr38.m0 = nullptr;
    fr38.m8 = nullptr;
    x21_2 = m3f8;
    m3f0 = x8_7;
    m3f8 = x9_3;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x21_3 = fr38.m8;
    if (x21_3) {
        x21_3->__release_shared();
    }
    x21_4 = fr0.m8;
    if (x21_4) {
        x21_4->__release_shared();
    }
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
    fr18.m8->sub_0d15d20();
    x0_5 = m3f0;
    {
    auto c18_ = [&]() INLINE {
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_5->v16(2);
    c18.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr48.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e2e850 {
struct C_e2e850;
struct C_e2e850_1;
struct C_e2e850_2;
struct C_e2e850 {
    void f_e2e850() noexcept;
    char _0[0x3f0];
    C_e2e850_1* m3f0;
    char _3f8[0x8];
    C_e2e850_2* m400;
};
struct C_e2e850_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_e2e850_2 {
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
    char _8[0x38];
    unsigned m40;
};
void C_e2e850::f_e2e850() noexcept {
    C_e2e850_1* x0_1 = m3f0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_e2e850_2* x0_2 = m400;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_e2e8f0 {
struct Own;
struct C_e2e8f0;
struct C_e2e8f0_1;
struct C_e2e8f0_2;
struct C_e2e8f0_3;
struct C_e2e8f0_4;
struct C_e2e8f0 {
    void f_e2e8f0();
    char _0[0x3f0];
    C_e2e8f0_1* m3f0;
    char _3f8[0x8];
    C_e2e8f0_2* m400;
};
struct C_e2e8f0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_e2e8f0_2 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_e2e8f0_3 {
    char _0[0x18b8];
    void* m18b8;
};
struct C_e2e8f0_4 {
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
    char _8[0x38];
    unsigned m40;
};
void sub_085a4c0(unsigned long);
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
LOCAL void C_e2e8f0::f_e2e8f0() {
    C_e2e8f0_1* x0_1 = m3f0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_e2e8f0_2* x0_2 = m400;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_e2e8f0_3* x20_1 = (C_e2e8f0_3*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    Held<Own, 0> x20_3_s((void*)&x20_1->m18b8);
    C_e2e8f0_4* x20_3 = (C_e2e8f0_4*)x20_3_s.p.get();
    unsigned long x19_3 = (unsigned long)x20_3_s.raw[1];
    if (isAlive<Own, 0>(x20_3_s)) {
        bool x8_13 = isActive((const void*)x20_3);
        x20_3->m40 = x20_3->m40 & 0xfffffffe;
        if (x8_13 != isActive((const void*)x20_3)) {
            [&]() INLINE noexcept { x20_3->v10(); }();
        }
    }
    sub_085a4c0(x19_3);
}
}

namespace at_e2ede0 {
struct C_e2ede0;
struct C_e2ede0_1;
struct C_e2ede0_2;
struct C_e2ede0_3;
struct C_e2ede0_4;
struct C_e2ede0_5;
struct C_e2ede0_6;
struct C_e2ede0_7;
struct C_e2ede0 {
    void f_e2ede0();
    char _0[0x3f0];
    C_e2ede0_1* m3f0;
    char _3f8[0x8];
    C_e2ede0_3* m400;
    char _408[0x18];
    float m420;
};
struct C_e2ede0_1 {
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
    void sub_0fb6e00(void*);
    char _8[0x38];
    unsigned m40;
};
struct C_e2ede0_2 {
    void sub_0fb6e00(void*);
};
struct C_e2ede0_3 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_e2ede0_4 {
    void sub_085a4c0() noexcept;
};
struct C_e2ede0_5 {
    char _0[0x18b8];
    C_e2ede0_6* m18b8;
    Owner* m18c0;
};
struct C_e2ede0_6 {
    char _0[0x80];
    C_e2ede0_2* m80;
};
struct C_e2ede0_7 {
    V4 m0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
V4 sub_0d15b20();
extern Single<6432>* data_1cb9fb8;
void C_e2ede0::f_e2ede0() {
    C_e2ede0_1* x0_1;
    C_e2ede0_2* x0_11;
    C_e2ede0_3* x0_2;
    Owner* x0_4;
    C_e2ede0_4* x20_4;
    C_e2ede0_5* x21_1;
    C_e2ede0_6* x21_3;
    bool x8_1;
    bool x8_5;
    C_e2ede0_7 fr0;
    x0_1 = m3f0;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m400;
    x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    fr0.m0 = sub_0d15b20();
    m3f0->sub_0fb6e00(&fr0);
    x21_1 = (C_e2ede0_5*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    x0_4 = x21_1->m18c0;
    if (!x0_4) {
        x20_4 = nullptr;
    } else {
        x20_4 = (C_e2ede0_4*)x0_4->lock();
    }
    if (!x20_4) {
        x21_3 = nullptr;
    } else {
        x21_3 = x21_1->m18b8;
    }
    if (isAlive(Copy((const void*)x21_3, (Owner*)x20_4))) {
        x0_11 = x21_3->m80;
        if (x0_11) {
            {
            auto c9_ = [&]() INLINE {
                x20_4->sub_085a4c0();
            };
            Guard<decltype(c9_)> c9{c9_, true};
            x0_11->sub_0fb6e00(&fr0);
            c9.on = false;
            }
        }
    }
    m420 = 1.0f;
    x20_4->sub_085a4c0();
}
}

namespace at_e2efd0 {
struct Own;
struct C_e2efd0_4;
struct C_e2efd0;
struct C_e2efd0_1;
struct C_e2efd0_5;
struct C_e2efd0_2;
struct C_e2efd0_3;
struct C_e2efd0_4 {
    void sub_0e2d380(unsigned);
};
struct C_e2efd0 {
    void f_e2efd0();
    char _0[0x2b0];
    C_e2efd0_4 m2b0;
    char _2b1[0x16f];
    float m420;
};
struct C_e2efd0_1 {
    char _0[0x18b8];
    void* m18b8;
};
struct C_e2efd0_5 {
};
struct C_e2efd0_2 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0xfac];
    C_e2efd0_5 mff0;
};
struct C_e2efd0_3 {
    float m0;
};
void sub_085a4c0(unsigned long);
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void sub_0d0a3f0(void*, unsigned);
extern C_e2efd0_3 data_1cc6e88;
extern Single<6432>* data_1cb9fb8;
LOCAL void C_e2efd0::f_e2efd0() {
    float s0_2 = m420 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m420 = s0_3;
    if (s0_3 <= 1.1920928955078125e-07f && s0_3 >= -1.1920928955078125e-07f) {
        C_e2efd0_1* x21_1 = (C_e2efd0_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
        Held<Own, 0> x21_3_s((void*)&x21_1->m18b8);
        C_e2efd0_2* x21_3 = (C_e2efd0_2*)x21_3_s.p.get();
        unsigned long x20_2 = (unsigned long)x21_3_s.raw[1];
        if (isAlive<Own, 0>(x21_3_s)) {
            bool x8_8 = isActive((const void*)x21_3);
            x21_3->m40 = x21_3->m40 | 1;
            if (x8_8 != isActive((const void*)x21_3)) {
                [&]() INLINE noexcept { x21_3->v10(); }();
            }
            sub_0d0a3f0(&x21_3->mff0, 4);
        }
        m2b0.sub_0e2d380(0);
        sub_085a4c0(x20_2);
    }
}
}

namespace at_e2f190 {
struct C_e2f190;
struct C_e2f190_1;
struct C_e2f190_2;
struct C_e2f190_3;
struct C_e2f190_4;
struct C_e2f190_5;
struct C_e2f190_6;
struct C_e2f190_7;
struct C_e2f190_8;
struct C_e2f190 {
    void f_e2f190();
    char _0[0x3f0];
    C_e2f190_1* m3f0;
    char _3f8[0x8];
    C_e2f190_3* m400;
};
struct C_e2f190_1 {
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
    void sub_0fb6e00(void*);
    char _8[0x38];
    unsigned m40;
};
struct C_e2f190_2 {
    void sub_0fb6e00(void*);
};
struct C_e2f190_3 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_e2f190_4 {
    char _0[0x18b8];
    C_e2f190_6* m18b8;
    Owner* m18c0;
};
struct C_e2f190_5 {
    void sub_085a4c0() noexcept;
};
struct C_e2f190_6 {
    char _0[0x80];
    C_e2f190_2* m80;
};
struct C_e2f190_7 {
    V4 m0;
};
struct C_e2f190_8 {
    C_e2f190_4* m0;
};
void sub_0cdf010(void*);
void sub_0cdf1c0(unsigned);
V4 sub_0d15b20();
extern __attribute__((aligned(8))) C_e2f190_8 data_1cb9fb8;
void C_e2f190::f_e2f190() {
    C_e2f190_1* x0_1;
    C_e2f190_2* x0_11;
    C_e2f190_3* x0_2;
    Owner* x0_4;
    C_e2f190_4* x0_7;
    C_e2f190_5* x19_2;
    C_e2f190_4* x19_3;
    C_e2f190_4* x20_3;
    C_e2f190_6* x20_4;
    bool x8_1;
    bool x8_5;
    C_e2f190_7 fr0;
    x0_1 = m3f0;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m400;
    x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    fr0.m0 = sub_0d15b20();
    m3f0->sub_0fb6e00(&fr0);
    x20_3 = data_1cb9fb8.m0;
    if (!x20_3) {
        x0_7 = (C_e2f190_4*)::operator new(6432);
        x20_3 = x0_7;
        {
        auto c8_ = [&]() INLINE {
            ::operator delete(x20_3);
        };
        Guard<decltype(c8_)> c8{c8_, true};
        sub_0cdf1c0((unsigned)(unsigned long)x0_7);
        c8.on = false;
        }
        x19_3 = data_1cb9fb8.m0;
        data_1cb9fb8.m0 = x20_3;
        if (x19_3) {
            sub_0cdf010(x19_3);
            ::operator delete(x19_3);
            x20_3 = data_1cb9fb8.m0;
        }
    }
    x0_4 = x20_3->m18c0;
    if (!x0_4) {
        x19_2 = nullptr;
    } else {
        x19_2 = (C_e2f190_5*)x0_4->lock();
    }
    if (!x19_2) {
        x20_4 = nullptr;
    } else {
        x20_4 = x20_3->m18b8;
    }
    if (isAlive(Copy((const void*)x20_4, (Owner*)x19_2))) {
        x0_11 = x20_4->m80;
        if (x0_11) {
            {
            auto c9_ = [&]() INLINE {
                x19_2->sub_085a4c0();
            };
            Guard<decltype(c9_)> c9{c9_, true};
            x0_11->sub_0fb6e00(&fr0);
            c9.on = false;
            }
        }
    }
    x19_2->sub_085a4c0();
}
}

namespace at_e2f640 {
struct C_e2f640_3;
struct C_e2f640;
struct C_e2f640_1;
struct C_e2f640_2;
struct C_e2f640_3 {
    void sub_0e2d380(unsigned);
};
struct C_e2f640 {
    void f_e2f640(float s0);
    char _0[0x2b0];
    C_e2f640_3 m2b0;
    char _2b1[0x16f];
    float m420;
};
struct C_e2f640_1 {
    void sub_085a4c0();
};
struct C_e2f640_2 {
    char _0[0x18b8];
    void* m18b8;
    Owner* m18c0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
LOCAL void C_e2f640::f_e2f640(float s0) {
    C_e2f640_1* x20_2;
    void* x8_2;
    C_e2f640_2* x21_1 = (C_e2f640_2*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    Owner* x0_1 = x21_1->m18c0;
    if (!x0_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = (C_e2f640_1*)x0_1->lock();
    }
    if (!x20_2) {
        x8_2 = nullptr;
    } else {
        x8_2 = x21_1->m18b8;
    }
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_2))) {
        m2b0.sub_0e2d380(1);
        m420 = s0;
    }
    x20_2->sub_085a4c0();
}
}

}
// family 0x0e20520 _ZN3per9at_e205208C_e205208f_e20520EPNS0_10C_e20520_2EPNS0_10C_e20520_3E
// family 0x0e20770 _ZN3per9at_e207708f_e20770EPNS0_10C_e20770_5EPNS0_10C_e20770_0E
// family 0x0e211a0 _ZN3per9at_e211a08C_e211a08f_e211a0Ev
// family 0x0e214a0 _ZN3per9at_e214a08C_e214a08f_e214a0Ev
// family 0x0e21530 _ZN3per9at_e215308C_e215308f_e21530Ev
// family 0x0e215c0 _ZN3per9at_e215c08C_e215c08f_e215c0Ev
// family 0x0e23d00 _ZN3per9at_e23d008C_e23d008f_e23d00Ev
// family 0x0e270b0 _ZN3per9at_e270b08C_e270b08f_e270b0EPNS0_10C_e270b0_7E
// family 0x0e27d30 _ZN3per9at_e27d308C_e27d308f_e27d30EPv
// family 0x0e281e0 _ZN3per9at_e281e08C_e281e08f_e281e0EPv
// family 0x0e28b20 _ZN3per9at_e28b208C_e28b208f_e28b20EPv
// family 0x0e28fc0 _ZN3per9at_e28fc08f_e28fc0EPNS0_10C_e28fc0_1E
// family 0x0e29020 _ZN3per9at_e290208f_e29020EPNS0_10C_e29020_0EPNS0_10C_e29020_1E
// family 0x0e299e0 _ZN3per9at_e299e08C_e299e08f_e299e0Ev
// family 0x0e29ef0 _ZN3per9at_e29ef08C_e29ef08f_e29ef0Ev
// family 0x0e2b740 _ZN3per9at_e2b7408C_e2b7408f_e2b740Ev
// family 0x0e2b870 _ZN3per9at_e2b8708C_e2b8708f_e2b870Ev
// family 0x0e2b900 _ZN3per9at_e2b9008C_e2b9008f_e2b900Ev
// family 0x0e2c1b0 _ZN3per9at_e2c1b08C_e2c1b08f_e2c1b0EPv
// family 0x0e2c4b0 _ZN3per9at_e2c4b08C_e2c4b08f_e2c4b0Ev
// family 0x0e2e070 _ZN3per9at_e2e0708C_e2e0708f_e2e070Ev
// family 0x0e2e850 _ZN3per9at_e2e8508C_e2e8508f_e2e850Ev
// family 0x0e2e8f0 _ZN3per9at_e2e8f08C_e2e8f08f_e2e8f0Ev
// family 0x0e2ede0 _ZN3per9at_e2ede08C_e2ede08f_e2ede0Ev
// family 0x0e2efd0 _ZN3per9at_e2efd08C_e2efd08f_e2efd0Ev
// family 0x0e2f190 _ZN3per9at_e2f1908C_e2f1908f_e2f190Ev
// family 0x0e2f640 _ZN3per9at_e2f6408C_e2f6408f_e2f640Ef
