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
#include "actor/holds.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_ce04b0 {
unsigned f_ce04b0(unsigned long x0) {
    unsigned long x8_1 = x0 & 0xffffffff;
    unsigned long x9_1 = (long)x0 >> 32;
    unsigned long x10_4 = x9_1 * 0xd7b634db + (x8_1 * 0xd7b634db >> 32);
    return (unsigned)((unsigned long)((unsigned)(x9_1 * 1125899906 + (unsigned long)((long)(x8_1 * 1125899906 + (unsigned long)(unsigned)x10_4) >> 32) + (unsigned long)((long)x10_4 >> 32) >> 18) + (unsigned)(x0 >> 63)) * 0xcccccccd >> 35);
}
}

namespace at_ce0690 {
struct C_ce0690;
struct C_ce0690_1;
struct C_ce0690_2;
struct C_ce0690_3;
struct C_ce0690_4;
struct C_ce0690 {
    unsigned sub_0ce0770(unsigned);
    unsigned f_ce0690();
};
struct C_ce0690_1 {
    void* m0;
    void* m8;
    C_ce0690_2* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
};
struct C_ce0690_2 {
    char _0[0x70];
    C_ce0690_4* m70;
};
struct C_ce0690_3 {
    C_ce0690_1* m0;
};
struct C_ce0690_4 {
    char _0[0x28];
    unsigned m28;
};
extern C_ce0690_3 data_1cb9e50;
unsigned C_ce0690::f_ce0690() {
    unsigned t1;
    unsigned t3;
    C_ce0690_1* x0_1;
    unsigned x20_2;
    x0_1 = data_1cb9e50.m0;
    if (!x0_1) {
        goto Lce06f4;
    }
Lce06ac:;
    t1 = x0_1->m10->m70->m28;
    x20_2 = t1 - 1;
    if ((int)(t1 - 1) < 0) {
        goto Lce06e0;
    }
Lce06c0:;
    if (x20_2 != 48 && sub_0ce0770(x20_2) >> 0 & 1) {
        goto Lce06e4;
    }
Lce06d8:;
    t3 = x20_2;
    x20_2 = t3 - 1;
    if ((int)(t3 - 1) >= 0) {
        goto Lce06c0;
    }
Lce06e0:;
    x20_2 = 0;
Lce06e4:;
    return x20_2;
Lce06f4:;
    x0_1 = (C_ce0690_1*)::operator new(160);
    x0_1->m90 = nullptr;
    x0_1->m98 = nullptr;
    data_1cb9e50.m0 = x0_1;
    x0_1->m80 = nullptr;
    x0_1->m88 = nullptr;
    x0_1->m70 = nullptr;
    x0_1->m78 = nullptr;
    x0_1->m60 = nullptr;
    x0_1->m68 = nullptr;
    x0_1->m50 = nullptr;
    x0_1->m58 = nullptr;
    x0_1->m40 = nullptr;
    x0_1->m48 = nullptr;
    x0_1->m30 = nullptr;
    x0_1->m38 = nullptr;
    x0_1->m20 = nullptr;
    x0_1->m28 = nullptr;
    x0_1->m10 = nullptr;
    x0_1->m18 = nullptr;
    x0_1->m0 = nullptr;
    x0_1->m8 = nullptr;
    goto Lce06ac;
}
}

namespace at_ce0730 {
struct C_ce0730;
struct C_ce0730_1;
struct C_ce0730_2;
struct C_ce0730 {
    void f_ce0730(void* x1, unsigned p2, void* x3, void* x4);
    char _0[0x38];
    C_ce0730_1* m38;
    C_ce0730_2* m40;
};
struct C_ce0730_1 {
    void sub_0df4f30(void*, unsigned, void*, void*);
};
struct C_ce0730_2 {
    void sub_0df52d0(void*, unsigned);
};
void C_ce0730::f_ce0730(void* x1, unsigned p2, void* x3, void* x4) {
    unsigned long x2 = p2;
    m38->sub_0df4f30(x1, (unsigned)x2, x3, x4);
    m40->sub_0df52d0(x1, (unsigned)x2);
}
}

namespace at_ce0cd0 {
struct C_ce0cd0_0;
struct C_ce0cd0_1;
struct C_ce0cd0_2;
struct C_ce0cd0_3;
struct C_ce0cd0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_ce0cd0_1* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
};
struct C_ce0cd0_1 {
    char _0[0x70];
    C_ce0cd0_3* m70;
};
struct C_ce0cd0_2 {
    C_ce0cd0_0* m0;
};
struct C_ce0cd0_3 {
    char _0[0x28];
    unsigned m28;
};
extern C_ce0cd0_2 data_1cb9e50;
unsigned f_ce0cd0() {
    C_ce0cd0_0* x0_1 = data_1cb9e50.m0;
    if (!x0_1) {
        x0_1 = (C_ce0cd0_0*)::operator new(160);
        x0_1->m0 = nullptr;
        x0_1->m98 = nullptr;
        data_1cb9e50.m0 = x0_1;
        x0_1->m8 = nullptr;
        x0_1->m88 = nullptr;
        x0_1->m10 = nullptr;
        x0_1->m78 = nullptr;
        x0_1->m20 = nullptr;
        x0_1->m68 = nullptr;
        x0_1->m30 = nullptr;
        x0_1->m58 = nullptr;
        x0_1->m40 = nullptr;
        x0_1->m48 = nullptr;
        x0_1->m50 = nullptr;
        x0_1->m38 = nullptr;
        x0_1->m60 = nullptr;
        x0_1->m28 = nullptr;
        x0_1->m70 = nullptr;
        x0_1->m18 = nullptr;
        x0_1->m80 = nullptr;
        x0_1->m90 = nullptr;
    }
    return x0_1->m40->m70->m28;
}
}

namespace at_ce2720 {
struct C_ce2720_2;
struct C_ce2720;
struct C_ce2720_1;
struct C_ce2720_2 {
};
struct C_ce2720 {
    void f_ce2720();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_ce2720_1* m30;
    void* m38;
    unsigned long m40;
    C_ce2720_2 m48;
};
struct C_ce2720_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c14f18;
void C_ce2720::f_ce2720() {
    m0 = &data_1c14f18;
    m8 = nullptr;
    m10 = &data_1b59608;
    m18 = &data_1b59698;
    m20 = &m10;
    m30 = nullptr;
    m38 = nullptr;
    m28 = &m30;
    m40 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m30->sub_00b0b60();
        m10 = &data_1b59650;
        m18 = &data_1b59698;
        m20 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m48);
    cw.on = false;
    m10 = &data_1b596b0;
}
}

namespace at_ce2810 {
struct C_ce2810 {
    unsigned long f_ce2810();
    char _0[0x40];
    unsigned m40;
};
unsigned long C_ce2810::f_ce2810() {
    return (unsigned long)(__atomic_load_n(&m40, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_ce2c20 {
struct C_ce2c20;
struct C_ce2c20_1;
struct C_ce2c20 {
    void f_ce2c20();
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_ce2c20_1* m30;
    char _38[0x10];
    std::__1::recursive_mutex m48;
};
struct C_ce2c20_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c14f18;
void C_ce2c20::f_ce2c20() {
    m0 = &data_1c14f18;
    m10 = &data_1b59608;
    m48.~recursive_mutex();
    m30->sub_00b0b60();
    m10 = &data_1b59650;
    m18 = &data_1b59698;
    m20 = nullptr;
}
}

namespace at_ce32f0 {
struct C_ce32f0;
struct C_ce32f0_3;
struct C_ce32f0_1;
struct C_ce32f0_2;
struct C_ce32f0 {
    void f_ce32f0();
    char _0[0x18a7];
    unsigned char m18a7;
    char _18a8[0x10];
    void* m18b8;
    Owner* m18c0;
    void* m18c8;
    Owner* m18d0;
    C_ce32f0_1* m18d8;
    Owner* m18e0;
    void* m18e8;
    Owner* m18f0;
};
struct C_ce32f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ce32f0_1 {
    char _0[0x10];
    C_ce32f0_3 m10;
};
struct C_ce32f0_2 {
    void sub_0ce26c0() noexcept;
};
LOCAL void C_ce32f0::f_ce32f0() {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    C_ce32f0_1* x0_6;
    C_ce32f0_2* x20_1;
    m18a7 = 0;
    m18b8 = nullptr;
    x0_1 = m18c0;
    m18c0 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    x0_2 = m18d0;
    m18c8 = nullptr;
    m18d0 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    x0_3 = m18f0;
    m18e8 = nullptr;
    m18f0 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    x0_4 = m18e0;
    if (x0_4) {
        x20_1 = (C_ce32f0_2*)x0_4->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x0_6 = nullptr;
    } else {
        x0_6 = m18d8;
    }
    auto cw_ = [&]() INLINE {
        x20_1->sub_0ce26c0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_6) {
        cw.on = true;
        itself(x0_6->m10).v6();
        cw.on = false;
    }
    x20_1->sub_0ce26c0();
}
}

namespace at_ce33a0 {
struct C_ce33a0;
struct C_ce33a0_4;
struct C_ce33a0_1;
struct C_ce33a0_2;
struct C_ce33a0_3;
struct C_ce33a0_5;
struct C_ce33a0 {
    void f_ce33a0();
    char _0[0x18a0];
    unsigned m18a0;
    char _18a4[0x4];
    unsigned char m18a8;
    char _18a9[0x2f];
    C_ce33a0_1* m18d8;
    Owner* m18e0;
    char _18e8[0x14];
    unsigned char m18fc;
};
struct C_ce33a0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ce33a0_1 {
    char _0[0x10];
    C_ce33a0_4 m10;
};
struct C_ce33a0_2 {
    void sub_0ce26c0() noexcept;
};
struct C_ce33a0_3 {
    C_ce33a0_5* m0;
};
struct C_ce33a0_5 {
    char _0[0x80];
    unsigned m80;
};
extern C_ce33a0_3 data_1cc1368;
LOCAL void C_ce33a0::f_ce33a0() {
    Owner* x0_1;
    C_ce33a0_1* x0_3;
    C_ce33a0_2* x20_1;
    m18a8 = 0;
    m18a0 = data_1cc1368.m0->m80;
    x0_1 = m18e0;
    if (x0_1) {
        x20_1 = (C_ce33a0_2*)x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m18d8;
    }
    auto cw_ = [&]() INLINE {
        x20_1->sub_0ce26c0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        itself(x0_3->m10).v6();
        cw.on = false;
    }
    m18fc = 3;
    x20_1->sub_0ce26c0();
}
}

namespace at_ce34b0 {
struct C_ce34b0_0 {
    char _0[0x18ab];
    unsigned char m18ab;
    char _18ac[0xc];
    void* m18b8;
    Owner* m18c0;
};
void sub_085a4c0(void*);
LOCAL void f_ce34b0(C_ce34b0_0* x0) {
    Owner* x19_1;
    void* x9_1;
    Owner* x0_1 = x0->m18c0;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m18b8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        x0->m18ab = 0;
    }
    sub_085a4c0(x19_1);
}
}

namespace at_ce4900 {
struct C_ce4900_2;
struct C_ce4900;
struct C_ce4900_3;
struct C_ce4900_1;
struct C_ce4900_2 {
};
struct C_ce4900 {
    unsigned f_ce4900(C_ce4900_1* x1);
    unsigned char m0;
    unsigned char m1;
    char _2[0x2];
    unsigned m4;
    C_ce4900_2 m8;
};
struct C_ce4900_3 {
};
struct C_ce4900_1 {
    unsigned char m0;
    unsigned char m1;
    char _2[0x2];
    unsigned m4;
    C_ce4900_3 m8;
};
void lib___builtin_memcmp(void*, void*, unsigned long) __asm__("__builtin_memcmp");
unsigned C_ce4900::f_ce4900(C_ce4900_1* x1) {
    if (m0 == x1->m0) {
        if (m1 == x1->m1) {
            if (m4 == x1->m4) {
                return (unsigned long)__builtin_memcmp(&m8, &x1->m8, 128) == 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}

namespace at_ce4c60 {
struct C_ce4c60_2;
struct C_ce4c60;
struct C_ce4c60_1;
struct C_ce4c60_2 {
    float sub_0cd7ad0(unsigned long);
};
struct C_ce4c60 {
    float f_ce4c60(unsigned p1);
    char _0[0x8];
    C_ce4c60_2 m8;
    char _9[0x15db];
    unsigned m15e4;
    char _15e8[0xa8];
    void* m1690;
};
struct C_ce4c60_1 {
    unsigned long m0;
};
extern C_ce4c60_1 data_1cc11c8;
float C_ce4c60::f_ce4c60(unsigned p1) {
    float s0_1 = m8.sub_0cd7ad0((unsigned long)((unsigned long)((char*)data_1cc11c8.m0 + (unsigned long)p1 * 224)));
    m15e4 = p1;
    unsigned long x8_4 = *(unsigned*)((char*)((char*)data_1cc11c8.m0 + ((unsigned long)p1 << 5)) + 17928);
    m1690 = (void*)((unsigned long)((unsigned)x8_4 + ((unsigned)x8_4 << 2) << 1) * 1000000);
    return s0_1;
}
}

namespace at_ce4cd0 {
struct C_ce4cd0_0;
struct C_ce4cd0_1;
struct C_ce4cd0_2;
struct C_ce4cd0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
};
struct C_ce4cd0_1 {
    char _0[0x4600];
    unsigned short m4600;
    unsigned char m4602;
    char _4603[0x15];
    void* m4618;
};
struct C_ce4cd0_2 {
    unsigned long m0;
};
extern C_ce4cd0_2 data_1cc11c8;
void f_ce4cd0(unsigned p0) {
    C_ce4cd0_0* x9_2 = (C_ce4cd0_0*)((char*)data_1cc11c8.m0 + (unsigned long)p0 * 224);
    unsigned long x10_2 = p0;
    x9_2->md0 = nullptr;
    x9_2->md8 = nullptr;
    x9_2->mc0 = nullptr;
    x9_2->mc8 = nullptr;
    x9_2->mb0 = nullptr;
    x9_2->mb8 = nullptr;
    x9_2->ma0 = nullptr;
    x9_2->ma8 = nullptr;
    x9_2->m90 = nullptr;
    x9_2->m98 = nullptr;
    x9_2->m80 = nullptr;
    x9_2->m88 = nullptr;
    x9_2->m70 = nullptr;
    x9_2->m78 = nullptr;
    x9_2->m60 = nullptr;
    x9_2->m68 = nullptr;
    x9_2->m50 = nullptr;
    x9_2->m58 = nullptr;
    x9_2->m40 = nullptr;
    x9_2->m48 = nullptr;
    x9_2->m30 = nullptr;
    x9_2->m38 = nullptr;
    x9_2->m20 = nullptr;
    x9_2->m28 = nullptr;
    x9_2->m10 = nullptr;
    x9_2->m18 = nullptr;
    x9_2->m0 = nullptr;
    x9_2->m8 = nullptr;
    *(unsigned char*)x9_2 = 3;
    C_ce4cd0_1* x9_4 = (C_ce4cd0_1*)((char*)data_1cc11c8.m0 + (x10_2 << 5));
    x9_4->m4600 = 256;
    x9_4->m4602 = 1;
    *(void**)((char*)x9_4 + 17939) = nullptr;
    *(void**)((char*)x9_4 + 17931) = nullptr;
    *(void**)((char*)x9_4 + 17923) = nullptr;
    x9_4->m4618 = nullptr;
    *(unsigned char*)((char*)((char*)data_1cc11c8.m0 + x10_2) + 20480) = 0;
}
}

namespace at_ce5120 {
struct C_ce5120_0;
struct C_ce5120_1;
struct C_ce5120_2;
struct C_ce5120_3;
struct C_ce5120_0 {
    void* m0;
};
struct C_ce5120_1 {
    C_ce5120_3* m0;
};
struct C_ce5120_2 {
    unsigned m0;
};
struct C_ce5120_3 {
    unsigned char m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce5120_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce5120_1 data_1cc12a8;
extern C_ce5120_2 data_1cc12b0;
unsigned f_ce5120() noexcept {
    C_ce5120_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc12a8.m0->m0 & 1;
}
}

namespace at_ce51b0 {
struct C_ce51b0_0;
struct C_ce51b0_1;
struct C_ce51b0_2;
struct C_ce51b0_3;
struct C_ce51b0_0 {
    void* m0;
};
struct C_ce51b0_1 {
    C_ce51b0_3* m0;
};
struct C_ce51b0_2 {
    unsigned m0;
};
struct C_ce51b0_3 {
    unsigned char m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce51b0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce51b0_1 data_1cc12a8;
extern C_ce51b0_2 data_1cc12b0;
unsigned f_ce51b0() noexcept {
    C_ce51b0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc12a8.m0->m0 >> 2 & 1;
}
}

namespace at_ce5240 {
struct C_ce5240_0;
struct C_ce5240_1;
struct C_ce5240_2;
struct C_ce5240_3;
struct C_ce5240_0 {
    void* m0;
};
struct C_ce5240_1 {
    C_ce5240_3* m0;
};
struct C_ce5240_2 {
    unsigned m0;
};
struct C_ce5240_3 {
    unsigned char m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce5240_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce5240_1 data_1cc12a8;
extern C_ce5240_2 data_1cc12b0;
unsigned f_ce5240() noexcept {
    C_ce5240_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc12a8.m0->m0 >> 3 & 1;
}
}

namespace at_ce72e0 {
struct C_ce72e0;
struct C_ce72e0_1;
struct C_ce72e0_2;
struct C_ce72e0 {
    void sub_0d795d0(void*, unsigned, unsigned, void*);
    void f_ce72e0();
};
struct C_ce72e0_1 {
    void* m0;
    void* m8;
};
struct C_ce72e0_2 {
    char _0[0x4b8];
    void* m4b8;
    Owner* m4c0;
};
void sub_0007370();
void sub_001bcf0();
bool sub_0ce51b0();
extern char data_16c2bb7;
extern char data_16e520a;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_ce72e0::f_ce72e0() {
    C_ce72e0_1 fr0;
    C_ce72e0_2* x20_1 = (C_ce72e0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    void* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    bool t1 = sub_0ce51b0();
    fr0.m0 = (void*)(t1 != 0 ? (char*)&data_16e520a : (char*)&data_16c2bb7);
    fr0.m8 = (void*)(unsigned long)(t1 != 0 ? 14 : 8);
    HOLDS((unsigned long)x20_2);
    sub_0d795d0(x21_2, 115, 0, &fr0);
}
}

namespace at_ce7770 {
struct C_ce7770;
struct C_ce7770_1;
struct C_ce7770_2;
struct C_ce7770_3;
struct C_ce7770 {
    void sub_0d795d0(void*, unsigned, unsigned, void*);
    void f_ce7770();
};
struct C_ce7770_1 {
    char _0[0x4b8];
    void* m4b8;
    Owner* m4c0;
    char _4c8[0x150];
    C_ce7770_3* m618;
};
struct C_ce7770_2 {
    void* m0;
    unsigned long m8;
};
struct C_ce7770_3 {
    void sub_0df5d00(unsigned);
};
void sub_0007370();
void sub_001bcf0();
void sub_08d08e0(unsigned, unsigned, unsigned);
extern char data_16d42c1;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_ce7770::f_ce7770() {
    void* x1_3;
    C_ce7770_1* x20_1a;
    Owner* x20_2;
    C_ce7770_2 fr0;
    ((C_ce7770_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m618->sub_0df5d00(5);
    sub_08d08e0(114, 1, 32);
    x20_1a = (C_ce7770_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x1_3 = x20_1a->m4b8;
    x20_2 = x20_1a->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    fr0.m0 = &data_16d42c1;
    fr0.m8 = 17;
    {
    auto c18_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c18_)> c18{c18_, true};
    sub_0d795d0(x1_3, 117, 0, &fr0);
    c18.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_ce83c0 {
struct C_ce83c0_0;
struct C_ce83c0_1;
struct C_ce83c0_2;
struct C_ce83c0_3;
struct C_ce83c0_0 {
    void* m0;
};
struct C_ce83c0_1 {
    C_ce83c0_3* m0;
};
struct C_ce83c0_2 {
    unsigned m0;
};
struct C_ce83c0_3 {
    unsigned char m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce83c0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce83c0_1 data_1cc12a8;
extern C_ce83c0_2 data_1cc12b0;
unsigned f_ce83c0() noexcept {
    C_ce83c0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc12a8.m0->m0 >> 4 & 1;
}
}

namespace at_ce8450 {
struct C_ce8450_0;
struct C_ce8450_1;
struct C_ce8450_2;
struct C_ce8450_3;
struct C_ce8450_0 {
    void* m0;
};
struct C_ce8450_1 {
    unsigned char m0;
};
struct C_ce8450_2 {
    C_ce8450_1* m0;
};
struct C_ce8450_3 {
    unsigned m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce8450_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce8450_2 data_1cc12a8;
extern C_ce8450_3 data_1cc12b0;
void f_ce8450() noexcept {
    C_ce8450_0* x0_2;
    C_ce8450_1* x8_4;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc12b0.m0 <= 0) {
        x0_2 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16d2cb5);
        cw.on = false;
        x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x8_4 = data_1cc12a8.m0;
    x8_4->m0 = x8_4->m0 | 16;
}
}

namespace at_ce8540 {
struct C_ce8540_0;
struct C_ce8540_1;
struct C_ce8540_0 {
    void sub_091ee80();
};
struct C_ce8540_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_091f0c0();
extern char data_1b50000;
extern C_ce8540_0 data_1cb9fc0;
extern C_ce8540_1 data_1cbad98;
void f_ce8540() {
    if ((unsigned long)__atomic_load_n(&data_1cbad98.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cbad98) == 0) {
        return;
    }
    data_1cb9fc0.sub_091ee80();
    sub_00001c0((void*)sub_091f0c0, &data_1cb9fc0, &data_1b50000);
    __cxa_guard_release(&data_1cbad98);
}
}

namespace at_ce89e0 {
struct C_ce89e0_0;
struct C_ce89e0_1;
struct C_ce89e0_2;
struct C_ce89e0_0 {
    void* m0;
};
struct C_ce89e0_1 {
    unsigned long m0;
};
struct C_ce89e0_2 {
    unsigned m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_ce89e0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_ce89e0_1 data_1cc1280;
extern C_ce89e0_2 data_1cc1288;
unsigned f_ce89e0(unsigned p0) noexcept {
    C_ce89e0_0* x0_3;
    unsigned long x8_2;
    x8_2 = (unsigned long)p0 >> 3;
    if ((int)x8_2 < (int)data_1cc1288.m0) {
        return (1 << (p0 & 7) & *(unsigned char*)((char*)data_1cc1280.m0 + x8_2)) != 0;
    }
    x0_3 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
    cw.on = false;
    x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_ce8b40 {
struct C_ce8b40_0;
struct C_ce8b40_1;
struct C_ce8b40_0 {
    char _0[0x18ab];
    unsigned char m18ab;
    char _18ac[0xc];
    void* m18b8;
    Owner* m18c0;
};
struct C_ce8b40_1 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*) noexcept;
void sub_0fac040(void*);
LOCAL void f_ce8b40(C_ce8b40_0* x0, C_ce8b40_1* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x20_1;
    Owner* x21_2;
    void* x22_2;
    Owner* x8_1;
    void* x8_2;
    void* x9_1;
    x0_1 = x0->m18c0;
    if (!x0_1) {
        x20_1 = nullptr;
    } else {
        x20_1 = x0_1->lock();
    }
    if (!x20_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m18b8;
    }
    auto cw_ = [&]() INLINE {
        sub_085a4c0(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(RareCopy((const void*)x22_2, (Owner*)x20_1))) {
        cw.on = true;
        sub_0fac040(x22_2);
        cw.on = false;
    }
    x9_1 = x1->m0;
    x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_weak();
    }
    x0_2 = x0->m18c0;
    x0->m18b8 = x9_1;
    x0->m18c0 = x8_1;
    if (!x0_2) {
        x8_2 = x1->m0;
    } else {
        x0_2->__release_weak();
        x8_2 = x1->m0;
    }
    x21_2 = x1->m8;
    if (isAlive(RareCopy((const void*)x8_2, (Owner*)x21_2))) {
        x0->m18ab = 1;
    }
    sub_085a4c0(x20_1);
}
}

namespace at_ce8ce0 {
struct C_ce8ce0;
struct C_ce8ce0_1;
struct C_ce8ce0_2;
struct C_ce8ce0_3;
struct C_ce8ce0 {
    void f_ce8ce0();
    char _0[0x18ac];
    unsigned char m18ac;
};
struct C_ce8ce0_1 {
    unsigned sub_009ba40();
    void* m0;
    unsigned long m8;
};
struct C_ce8ce0_2 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_ce8ce0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0ce8e90(unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c0eb7;
extern char data_16d5d3f;
extern char data_1b50000;
extern C_ce8ce0_2 data_1ca1d70;
extern C_ce8ce0_3 data_1cab240;
void C_ce8ce0::f_ce8ce0() {
    C_ce8ce0_1 fr0;
    if (m18ac == 0) {
        m18ac = 1;
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c25_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c25_)> c25{c25_, true};
            data_1ca1d70.sub_009d3b0();
            c25.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16d5d3f;
        fr0.m8 = 23;
        if (!(fr0.sub_009ba40() >> 0 & 1)) {
            if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c26_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c26_)> c26{c26_, true};
                data_1ca1d70.sub_009d3b0();
                c26.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16c0eb7;
            fr0.m8 = 21;
            data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
            if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c27_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c27_)> c27{c27_, true};
                data_1ca1d70.sub_009d3b0();
                c27.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            sub_0ce8e90(1);
        }
    }
}
}

namespace at_ce8f00 {
struct C_ce8f00;
struct C_ce8f00_1;
struct C_ce8f00_2;
struct C_ce8f00_3;
struct C_ce8f00 {
    void f_ce8f00();
    char _0[0x18ac];
    unsigned char m18ac;
};
struct C_ce8f00_1 {
    void sub_009b7b0(unsigned);
    void* m0;
    unsigned long m8;
};
struct C_ce8f00_2 {
    void sub_009d3b0();
};
struct C_ce8f00_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0ce8e90(unsigned);
extern char data_16c0eb7;
extern char data_1b50000;
extern C_ce8f00_2 data_1ca1d70;
extern C_ce8f00_3 data_1cab240;
void C_ce8f00::f_ce8f00() {
    C_ce8f00_1 fr0;
    if (m18ac != 0) {
        m18ac = 0;
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c15_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c15_)> c15{c15_, true};
            data_1ca1d70.sub_009d3b0();
            c15.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16c0eb7;
        fr0.m8 = 21;
        fr0.sub_009b7b0(45);
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c16_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c16_)> c16{c16_, true};
            data_1ca1d70.sub_009d3b0();
            c16.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        sub_0ce8e90(0);
    }
}
}

namespace at_ce9020 {
struct C_ce9020_0;
struct C_ce9020_1;
struct C_ce9020_2;
struct C_ce9020_0 {
    unsigned sub_009ba40();
    void* m0;
    unsigned long m8;
};
struct C_ce9020_1 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_ce9020_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0ce8e90(unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c0eb7;
extern char data_1b50000;
extern C_ce9020_1 data_1ca1d70;
extern C_ce9020_2 data_1cab240;
void f_ce9020(unsigned p0) {
    C_ce9020_0 fr0;
    if ((p0 & 255) != 0) {
        if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c28_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
            };
            Guard<decltype(c28_)> c28{c28_, true};
            data_1ca1d70.sub_009d3b0();
            c28.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16c0eb7;
        fr0.m8 = 21;
        if (!(fr0.sub_009ba40() >> 0 & 1)) {
            if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c29_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c29_)> c29{c29_, true};
                data_1ca1d70.sub_009d3b0();
                c29.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16c0eb7;
            fr0.m8 = 21;
            data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
            if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c30_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c30_)> c30{c30_, true};
                data_1ca1d70.sub_009d3b0();
                c30.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            sub_0ce8e90(1);
        }
    }
}
}

namespace at_ce91b0 {
struct C_ce91b0_0;
struct C_ce91b0_1;
struct C_ce91b0_0 {
    char _0[0x18c8];
    void* m18c8;
    Owner* m18d0;
};
struct C_ce91b0_1 {
    void* m0;
    Owner* m8;
};
void sub_0ce3290(void*) noexcept;
void sub_0fac040(void*);
LOCAL void f_ce91b0(C_ce91b0_0* x0, C_ce91b0_1* x1) {
    Owner* x0_1;
    Owner* x0_4;
    Owner* x20_1;
    void* x22_1;
    Owner* x8_2;
    void* x9_5;
    x0_1 = x0->m18d0;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x22_1 = nullptr;
    } else {
        x22_1 = x0->m18c8;
    }
    auto cw_ = [&]() INLINE {
        sub_0ce3290(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_1, (Owner*)x20_1))) {
        cw.on = true;
        sub_0fac040(x22_1);
        cw.on = false;
    }
    x9_5 = x1->m0;
    x8_2 = x1->m8;
    if (x8_2) {
        x8_2->__add_weak();
    }
    x0_4 = x0->m18d0;
    x0->m18c8 = x9_5;
    x0->m18d0 = x8_2;
    if (x0_4) {
        x0_4->__release_weak();
    }
    sub_0ce3290(x20_1);
}
}

namespace at_ce92c0 {
struct C_ce92c0 {
    void sub_001bdb0(void*);
    void f_ce92c0(void* x1);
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
    char _2f8[0x90];
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    unsigned m3b0;
    char _3b4[0x4];
    void* m3b8;
    char _3c0[0x10];
    void* m3d0;
    void* m3d8;
    unsigned char m3e0;
};
extern char data_1b537d0;
extern char data_1c14f50;
extern char data_1c150b0;
void C_ce92c0::f_ce92c0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c14f50;
    m2b0 = &data_1c150b0;
    m388 = &data_1b537d0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m390 = 0;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = 0;
    m3b8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = 0;
    ma4 = x8_7 | 137;
}
}

namespace at_ce9890 {
struct C_ce9890 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    void f_ce9890();
    char _8[0x3d8];
    unsigned char m3e0;
};
void C_ce9890::f_ce9890() {
    m3e0 = 1;
    v41();
}
}

namespace at_ce98b0 {
struct C_ce98b0_1;
struct C_ce98b0;
struct C_ce98b0_1 {
    void sub_0ce9c00();
};
struct C_ce98b0 {
    void sub_0ce99a0();
    void f_ce98b0();
    char _0[0x2b0];
    C_ce98b0_1 m2b0;
};
void C_ce98b0::f_ce98b0() {
    sub_0ce99a0();
    m2b0.sub_0ce9c00();
}
}

namespace at_ce9e90 {
struct C_ce9e90;
struct C_ce9e90_3;
struct C_ce9e90_1;
struct C_ce9e90_2;
struct C_ce9e90 {
    void* f_ce9e90();
    C_ce9e90_1* m0;
};
struct C_ce9e90_3 {
};
struct C_ce9e90_1 {
    C_ce9e90_1* m0;
    char _8[0x10];
    Owner* m18;
    C_ce9e90_3 m20;
    char _21[0x1f];
    C_ce9e90_2* m40;
};
struct C_ce9e90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* C_ce9e90::f_ce9e90() {
    C_ce9e90_1* x20_1 = m0;
    m0 = x20_1->m0;
    C_ce9e90_2* x0_1p = x20_1->m40;
    if ((void*)&x20_1->m20 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    Owner* x0_2 = x20_1->m18;
    if (x0_2) {
        x0_2->__release_weak();
    }
    ::operator delete(x20_1);
    return m0;
}
}

namespace at_cea3b0 {
struct C_cea3b0;
struct C_cea3b0_3;
struct C_cea3b0_1;
struct C_cea3b0_2;
struct C_cea3b0 {
    void f_cea3b0();
    C_cea3b0_1* m0;
};
struct C_cea3b0_3 {
};
struct C_cea3b0_1 {
    C_cea3b0_1* m0;
    char _8[0x10];
    Owner* m18;
    C_cea3b0_3 m20;
    char _21[0x1f];
    C_cea3b0_2* m40;
};
struct C_cea3b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_cea3b0::f_cea3b0() {
    C_cea3b0_1* x21_1;
    C_cea3b0_1* x20_1 = m0;
    if (x20_1) {
        do {
            C_cea3b0_2* x0_1p = x20_1->m40;
            x21_1 = x20_1->m0;
            if ((void*)&x20_1->m20 == (void*)x0_1p) {
                x0_1p->v4();
            } else {
                if (x0_1p) {
                    x0_1p->v5();
                }
            }
            Owner* x0_2 = x20_1->m18;
            if (x0_2) {
                x0_2->__release_weak();
            }
            ::operator delete(x20_1);
            x20_1 = x21_1;
        } while (x21_1);
    }
    m0 = nullptr;
}
}

namespace at_cea440 {
struct C_cea440_1;
struct C_cea440;
struct C_cea440_1 {
    void sub_0ce9c50(unsigned);
};
struct C_cea440 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual unsigned v40();
    void f_cea440();
    char _8[0x2a8];
    C_cea440_1 m2b0;
    char _2b1[0xff];
    unsigned m3b0;
};
void C_cea440::f_cea440() {
    if (v40() >> 0 & 1) {
        m2b0.sub_0ce9c50(1);
        m3b0 = 0;
    }
}
}

namespace at_cea480 {
struct C_cea480;
struct C_cea480_1;
struct C_cea480 {
    float f_cea480();
    char _0[0x3b0];
    float m3b0;
    char _3b4[0x1c];
    float m3d0;
    float m3d4;
};
struct C_cea480_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_cea480_1 data_1c341f8;
float C_cea480::f_cea480() {
    float s0_1 = m3d0;
    unsigned x9_1 = data_1c341f8.m0;
    float s1_1 = m3d4;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    float s0_2 = s0_1 + (float)x9_5 * 2.3283064365386963e-10f * (s1_1 - s0_1);
    m3b0 = s0_2;
    return s0_2;
}
}

namespace at_cea4e0 {
struct C_cea4e0_3;
struct C_cea4e0;
struct C_cea4e0_1;
struct C_cea4e0_2;
struct C_cea4e0_3 {
    void sub_0ce9c50(unsigned);
};
struct C_cea4e0 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual bool v40();
    void f_cea4e0();
    char _8[0x2a8];
    C_cea4e0_3 m2b0;
    char _2b1[0xff];
    float m3b0;
    char _3b4[0x4];
    C_cea4e0_1* m3b8;
    char _3c0[0x18];
    unsigned long m3d8;
};
struct C_cea4e0_1 {
    C_cea4e0_1* m0;
};
struct C_cea4e0_2 {
    float m0;
};
extern C_cea4e0_2 data_1cc6e88;
void C_cea4e0::f_cea4e0() {
    unsigned long x9_1;
    if (v40()) {
        float s0_1 = data_1cc6e88.m0;
        float s0_2 = m3b0 - s0_1;
        m3b0 = s0_2;
        if (s0_2 < 0.0f) {
            m3b0 = 0;
            C_cea4e0_1* x8_4 = m3b8;
            if (x8_4) {
                x9_1 = 0;
                do {
                    x8_4 = x8_4->m0;
                    x9_1 = x9_1 + 1;
                } while (x8_4);
            } else {
                x9_1 = 0;
            }
            if (x9_1 < m3d8) {
                m2b0.sub_0ce9c50(2);
                return;
            }
            return;
        }
        return;
    }
    m2b0.sub_0ce9c50(0);
}
}

namespace at_cea590 {
struct C_cea590_1;
struct C_cea590;
struct C_cea590_1 {
    void sub_0ce9c50(unsigned);
};
struct C_cea590 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual unsigned v38();
    virtual void v39();
    virtual unsigned v40();
    void f_cea590();
    char _8[0x2a8];
    C_cea590_1 m2b0;
};
void C_cea590::f_cea590() {
    if (v38() >> 0 & 1) {
        if (v40() >> 0 & 1) {
            m2b0.sub_0ce9c50(1);
            return;
        }
        m2b0.sub_0ce9c50(0);
        return;
    }
}
}

namespace at_ceae20 {
struct C_ceae20_1;
struct C_ceae20;
struct C_ceae20_1 {
    void sub_08e8140(unsigned);
};
struct C_ceae20 {
    void sub_0ce94e0();
    void f_ceae20();
    char _0[0x3d0];
    unsigned long m3d0;
    unsigned long m3d8;
    char _3e0[0x8];
    C_ceae20_1 m3e8;
    char _3e9[0x17];
    unsigned long m400;
    unsigned long m408;
    unsigned long m410;
    unsigned long m418;
    unsigned long m420;
    unsigned long m428;
    unsigned long m430;
    unsigned long m438;
    unsigned long m440;
    unsigned long m448;
    unsigned long m450;
    unsigned long m458;
    unsigned long m460;
};
void C_ceae20::f_ceae20() {
    sub_0ce94e0();
    m3d8 = 8;
    m3d0 = 0x4019999a40000000ul;
    C_ceae20_1* x0_1 = &m3e8;
    x0_1->sub_08e8140(48);
    m400 = 0x100000000ul;
    m408 = 0x300000002ul;
    m410 = 0x500000004ul;
    m418 = 0x700000006ul;
    m420 = 0x100000000ul;
    m428 = 0x300000002ul;
    m430 = 0x500000004ul;
    m438 = 0x100000000ul;
    m440 = 0x300000002ul;
    m448 = 0x500000004ul;
    m450 = 0x700000006ul;
    m458 = 0x900000008ul;
    m460 = 0xb0000000aul;
}
}

namespace at_ceb000 {
struct C_ceb000;
struct C_ceb000_1;
struct C_ceb000 {
    bool sub_0ceb260();
    void sub_0ceb330();
    void sub_0ceb9f0();
    unsigned f_ceb000();
    char _0[0x468];
    unsigned m468;
    unsigned m46c;
    char _470[0x4];
    unsigned m474;
};
struct C_ceb000_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_ceb000_1 data_1c341f8;
unsigned C_ceb000::f_ceb000() {
    unsigned x0_5;
    unsigned x11_1;
    unsigned x8_1;
    unsigned x9_2;
    unsigned x9_3;
    unsigned x9_6;
    x8_1 = m474;
    if (x8_1 == 2) {
        goto Lceb088;
    }
n1:;
    if (x8_1 == 1) {
        goto Lceb094;
    }
n2:;
    if (x8_1 != 0 || !sub_0ceb260()) {
        goto Lceb080;
    }
n4:;
    if (m468 < m46c) {
        goto Lceb09c;
    }
n5:;
    x9_2 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_3 = x9_2 ^ x9_2 << 11;
    x9_6 = x9_3 ^ x9_3 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_6;
    m474 = (x9_6 & 1) + 1;
    goto Lceb09c;
Lceb080:;
    x0_5 = 0;
    goto Lceb0a0;
Lceb088:;
    sub_0ceb9f0();
    goto Lceb09c;
Lceb094:;
    sub_0ceb330();
Lceb09c:;
    x0_5 = 1;
Lceb0a0:;
    return x0_5;
}
}

namespace at_ceb0b0 {
struct C_ceb0b0 {
    unsigned f_ceb0b0();
    char _0[0x3e0];
    unsigned char m3e0;
    char _3e1[0x87];
    unsigned m468;
    unsigned m46c;
};
unsigned C_ceb0b0::f_ceb0b0() {
    if (m3e0 != 0) {
        return m468 < m46c;
    }
    return 0;
}
}

namespace at_ceb0e0 {
struct C_ceb0e0 {
    void sub_0ceb100();
    void f_ceb0e0();
    char _0[0x3b0];
    unsigned m3b0;
    char _3b4[0x1c];
    unsigned long m3d0;
    char _3d8[0x90];
    void* m468;
    void* m470;
};
void C_ceb0e0::f_ceb0e0() {
    m3b0 = 0;
    m470 = nullptr;
    m468 = nullptr;
    m3d0 = 0x4019999a40000000ul;
    sub_0ceb100();
}
}

namespace at_cec780 {
struct C_cec780;
struct C_cec780_4;
struct C_cec780_1;
struct C_cec780_2;
struct C_cec780_5;
struct C_cec780_3;
struct C_cec780 {
    void f_cec780(C_cec780_3* x1);
    C_cec780_1* m0;
};
struct C_cec780_4 {
};
struct C_cec780_1 {
    C_cec780_1* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    C_cec780_4 m20;
    char _21[0x1f];
    void* m40;
    char _48[0x8];
    unsigned m50;
};
struct C_cec780_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_cec780_5 {
};
struct C_cec780_3 {
    void* m0;
    Owner* m8;
    C_cec780_5 m10;
    char _11[0x1f];
    C_cec780_2* m30;
    char _38[0x8];
    unsigned m40;
};
void C_cec780::f_cec780(C_cec780_3* x1) {
    C_cec780_1* x0_2;
    C_cec780_2* x0_3;
    void* x0_4;
    Owner* x8_2;
    auto cw_ = [&]() INLINE {
        Owner* x0_6e = x0_2->m18;
        if (x0_6e) {
            x0_6e->__release_weak();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_cec780_1*)::operator new(96);
    x0_2->m10 = x1->m0;
    x8_2 = x1->m8;
    x0_2->m18 = x8_2;
    if (x8_2) {
        x8_2->__add_weak();
    }
    x0_3 = x1->m30;
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_4 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    x0_2->m50 = x1->m40;
    x0_2->m0 = m0;
    m0 = x0_2;
}
}

namespace at_cec8e0 {
struct C_cec8e0;
struct C_cec8e0_1;
struct C_cec8e0 {
    void f_cec8e0();
    void* m0;
    Owner* m8;
};
struct C_cec8e0_1 {
    void sub_0cec990();
    void* m0;
    Owner* m8;
};
void C_cec8e0::f_cec8e0() {
    Owner* x19_1;
    C_cec8e0_1 fr0;
    x19_1 = m8;
    fr0.m0 = m0;
    fr0.m8 = x19_1;
    m0 = nullptr;
    m8 = nullptr;
    {
    auto c5_ = [&] {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    fr0.sub_0cec990();
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_cec990 {
struct C_cec990_0;
struct C_cec990_1;
struct C_cec990_0 {
    void sub_0cec570(void*);
    C_cec990_1* m0;
    Owner* m8;
};
struct C_cec990_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37(unsigned);
};
void f_cec990(void* x0) {
    C_cec990_0 fr0;
    fr0.sub_0cec570(x0);
    fr0.m0->v37(1);
    Owner* x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_ceda40 {
struct C_ceda40_2;
struct C_ceda40_3;
struct C_ceda40;
struct C_ceda40_1;
struct C_ceda40_2 {
    void sub_08e8140(unsigned);
    void* m0;
};
struct C_ceda40_3 {
    void sub_0cef3a0();
    void* m0;
};
struct C_ceda40 {
    void sub_0ce94e0();
    unsigned sub_0ceddd0();
    void sub_0fac040();
    void f_ceda40();
    char _0[0x3d0];
    unsigned m3d0;
    unsigned m3d4;
    void* m3d8;
    char _3e0[0x8];
    C_ceda40_1* m3e8;
    C_ceda40_2 m3f0;
    void* m3f8;
    char _400[0x8];
    C_ceda40_3 m408;
    void* m410;
};
struct C_ceda40_1 {
    unsigned m0;
    char _4[0x18];
    unsigned m1c;
    unsigned m20;
};
void C_ceda40::f_ceda40() {
    sub_0ce94e0();
    if (sub_0ceddd0() >> 0 & 1) {
        sub_0fac040();
        return;
    }
    C_ceda40_1* x8_1 = m3e8;
    m3d8 = (void*)(unsigned long)x8_1->m0;
    unsigned x9_2 = x8_1->m1c;
    m3d4 = x8_1->m20;
    void* x8_3 = m3f0.m0;
    m3d0 = x9_2;
    m3f8 = x8_3;
    m3f0.sub_08e8140(48);
    m410 = m408.m0;
    m408.sub_0cef3a0();
}
}

namespace at_cedcd0 {
struct C_cedcd0 {
    unsigned f_cedcd0();
    char _0[0x3e0];
    unsigned char m3e0;
    char _3e1[0xf];
    unsigned long m3f0;
    unsigned long m3f8;
    char _400[0x20];
    unsigned m420;
    unsigned m424;
    unsigned m428;
};
unsigned C_cedcd0::f_cedcd0() {
    if (m3e0 != 0) {
        if (m420 < m424) {
            auto v_3_ = m428;
            return (long)(m3f8 - m3f0) >> 2 > (unsigned long)v_3_;
        }
        return 0;
    }
    return 0;
}
}

namespace at_cedd20 {
struct C_cedd20 {
    void sub_0cedd60();
    unsigned sub_0ceddd0();
    void sub_0fac040();
    void f_cedd20();
    char _0[0x3b0];
    unsigned m3b0;
};
void C_cedd20::f_cedd20() {
    m3b0 = 0;
    sub_0cedd60();
    if (sub_0ceddd0() >> 0 & 1) {
        sub_0fac040();
        return;
    }
}
}

namespace at_cedd60 {
struct C_cedd60;
struct C_cedd60_1;
struct C_cedd60 {
    void sub_0cede90();
    void sub_0cedff0();
    void sub_0cee2d0();
    void f_cedd60();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x32e];
    unsigned m3d0;
    unsigned m3d4;
    char _3d8[0x10];
    C_cedd60_1* m3e8;
    char _3f0[0x30];
    void* m420;
    unsigned m428;
};
struct C_cedd60_1 {
    char _0[0x1c];
    unsigned m1c;
    unsigned m20;
};
void C_cedd60::f_cedd60() {
    C_cedd60_1* x8_1 = m3e8;
    m428 = 0;
    m420 = nullptr;
    unsigned long x8_2 = x8_1->m20;
    m3d0 = x8_1->m1c;
    m3d4 = (unsigned)x8_2;
    sub_0cede90();
    unsigned x8_3 = ma0;
    if (x8_3 != 610) {
        if (x8_3 == 609) {
            sub_0cedff0();
            return;
        }
        return;
    }
    sub_0cee2d0();
}
}

namespace at_ceddd0 {
struct C_ceddd0 {
    unsigned f_ceddd0();
    char _0[0xa0];
    unsigned short ma0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
unsigned C_ceddd0::f_ceddd0() {
    unsigned x0_1;
    unsigned x8_1;
    unsigned long x8_2;
    unsigned long x9_1;
    x9_1 = (unsigned long)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    x8_1 = ma0;
    if (x8_1 != 610) {
        if (x8_1 == 609) {
            x8_2 = 6319;
Lcede0c:;
            x0_1 = *(unsigned char*)((char*)x9_1 + x8_2) != 0;
        } else {
            x0_1 = 0;
        }
    } else {
        x8_2 = 6320;
        goto Lcede0c;
    }
    return x0_1;
}
}

namespace at_cee2d0 {
struct C_cee2d0_3;
struct C_cee2d0;
struct C_cee2d0_1;
struct C_cee2d0_4;
struct C_cee2d0_2;
struct C_cee2d0_3 {
    void sub_0cee360(void*);
};
struct C_cee2d0 {
    void f_cee2d0();
    char _0[0x408];
    C_cee2d0_3 m408;
    char _409[0x7];
    C_cee2d0_2* m410;
    C_cee2d0_2* m418;
    char _420[0x4];
    unsigned m424;
};
struct C_cee2d0_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_cee2d0_4 {
};
struct C_cee2d0_2 {
    unsigned short m0;
    C_cee2d0_4 m2;
};
void C_cee2d0::f_cee2d0() {
    unsigned short frc_; C_cee2d0_1& frc = *(C_cee2d0_1*)&frc_;
    frc.m0 = 174;
    unsigned x22_1 = 0;
    while (x22_1 < m424) {
        C_cee2d0_2* x8_2 = m410;
        if (x8_2 != m418) {
            x8_2->m0 = 174;
            m410 = (C_cee2d0_2*)&m410->m2;
        } else {
            m408.sub_0cee360(&frc);
        }
        x22_1 = x22_1 + 1;
    }
}
}

namespace at_cee510 {
struct C_cee510;
struct C_cee510_1;
struct C_cee510 {
    bool sub_0cee600(void*, unsigned, unsigned);
    void sub_0cee7a0(void*, unsigned);
    unsigned f_cee510();
    char _0[0x3f0];
    unsigned long m3f0;
    unsigned long m3f8;
    char _400[0x8];
    unsigned long m408;
    unsigned long m410;
    char _418[0x8];
    unsigned m420;
    unsigned m424;
    unsigned m428;
};
struct C_cee510_1 {
    char _0[0x10];
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned C_cee510::f_cee510() {
    unsigned x0_4;
    C_cee510_1 fr0;
    unsigned long x10_1 = m3f8;
    unsigned long x9_1 = m3f0;
    unsigned long x8_1 = m428;
    if ((long)(x10_1 - x9_1) >> 2 > x8_1) {
        do {
            unsigned long x9_2 = *(unsigned*)((char*)x9_1 + (x8_1 << 2));
            m428 = (unsigned)x8_1 + 1;
            if (!sub_0cee600(&fr0, (unsigned)x9_2 & 7, (unsigned)x9_2 >> 3)) {
                unsigned long x10_4 = m3f8;
                x9_1 = m3f0;
                x8_1 = m428;
                if ((long)(x10_4 - x9_1) >> 2 <= x8_1) {
                    break;
                }
                continue;
            }
            unsigned long x10_7 = m410;
            unsigned long x8_5 = m420;
            unsigned long x9_3 = m408;
            if ((long)(x10_7 - x9_3) >> 1 > x8_5) {
                unsigned x2_2 = *(unsigned short*)((char*)x9_3 + (x8_5 << 1));
                sub_0cee7a0(&fr0, x2_2);
                m420 = m420 + 1;
                x0_4 = 1;
                return x0_4;
            }
            lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m408);
            __builtin_unreachable();
        } while (1);
        m428 = (unsigned)x8_1 - 1;
        x0_4 = 0;
        m420 = m424;
        return x0_4;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m3f0);
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m408);
}
}

}
// family 0x0ce04b0 _ZN3per9at_ce04b08f_ce04b0Em
// family 0x0ce0690 _ZN3per9at_ce06908C_ce06908f_ce0690Ev
// family 0x0ce0730 _ZN3per9at_ce07308C_ce07308f_ce0730EPvjS2_S2_
// family 0x0ce0cd0 _ZN3per9at_ce0cd08f_ce0cd0Ev
// family 0x0ce2720 _ZN3per9at_ce27208C_ce27208f_ce2720Ev
// family 0x0ce2810 _ZN3per9at_ce28108C_ce28108f_ce2810Ev
// family 0x0ce2c20 _ZN3per9at_ce2c208C_ce2c208f_ce2c20Ev
// family 0x0ce32f0 _ZN3per9at_ce32f08C_ce32f08f_ce32f0Ev
// family 0x0ce33a0 _ZN3per9at_ce33a08C_ce33a08f_ce33a0Ev
// family 0x0ce34b0 _ZN3per9at_ce34b08f_ce34b0EPNS0_10C_ce34b0_0E
// family 0x0ce4900 _ZN3per9at_ce49008C_ce49008f_ce4900EPNS0_10C_ce4900_1E
// family 0x0ce4c60 _ZN3per9at_ce4c608C_ce4c608f_ce4c60Ej
// family 0x0ce4cd0 _ZN3per9at_ce4cd08f_ce4cd0Ej
// family 0x0ce5120 _ZN3per9at_ce51208f_ce5120Ev
// family 0x0ce51b0 _ZN3per9at_ce51b08f_ce51b0Ev
// family 0x0ce5240 _ZN3per9at_ce52408f_ce5240Ev
// family 0x0ce72e0 _ZN3per9at_ce72e08C_ce72e08f_ce72e0Ev
// family 0x0ce7770 _ZN3per9at_ce77708C_ce77708f_ce7770Ev
// family 0x0ce83c0 _ZN3per9at_ce83c08f_ce83c0Ev
// family 0x0ce8450 _ZN3per9at_ce84508f_ce8450Ev
// family 0x0ce8540 _ZN3per9at_ce85408f_ce8540Ev
// family 0x0ce89e0 _ZN3per9at_ce89e08f_ce89e0Ej
// family 0x0ce8b40 _ZN3per9at_ce8b408f_ce8b40EPNS0_10C_ce8b40_0EPNS0_10C_ce8b40_1E
// family 0x0ce8ce0 _ZN3per9at_ce8ce08C_ce8ce08f_ce8ce0Ev
// family 0x0ce8f00 _ZN3per9at_ce8f008C_ce8f008f_ce8f00Ev
// family 0x0ce9020 _ZN3per9at_ce90208f_ce9020Ej
// family 0x0ce91b0 _ZN3per9at_ce91b08f_ce91b0EPNS0_10C_ce91b0_0EPNS0_10C_ce91b0_1E
// family 0x0ce92c0 _ZN3per9at_ce92c08C_ce92c08f_ce92c0EPv
// family 0x0ce9890 _ZN3per9at_ce98908C_ce98908f_ce9890Ev
// family 0x0ce98b0 _ZN3per9at_ce98b08C_ce98b08f_ce98b0Ev
// family 0x0ce9e90 _ZN3per9at_ce9e908C_ce9e908f_ce9e90Ev
// family 0x0cea3b0 _ZN3per9at_cea3b08C_cea3b08f_cea3b0Ev
// family 0x0cea440 _ZN3per9at_cea4408C_cea4408f_cea440Ev
// family 0x0cea480 _ZN3per9at_cea4808C_cea4808f_cea480Ev
// family 0x0cea4e0 _ZN3per9at_cea4e08C_cea4e08f_cea4e0Ev
// family 0x0cea590 _ZN3per9at_cea5908C_cea5908f_cea590Ev
// family 0x0ceae20 _ZN3per9at_ceae208C_ceae208f_ceae20Ev
// family 0x0ceb000 _ZN3per9at_ceb0008C_ceb0008f_ceb000Ev
// family 0x0ceb0b0 _ZN3per9at_ceb0b08C_ceb0b08f_ceb0b0Ev
// family 0x0ceb0e0 _ZN3per9at_ceb0e08C_ceb0e08f_ceb0e0Ev
// family 0x0cec780 _ZN3per9at_cec7808C_cec7808f_cec780EPNS0_10C_cec780_3E
// family 0x0cec8e0 _ZN3per9at_cec8e08C_cec8e08f_cec8e0Ev
// family 0x0cec990 _ZN3per9at_cec9908f_cec990EPv
// family 0x0ceda40 _ZN3per9at_ceda408C_ceda408f_ceda40Ev
// family 0x0cedcd0 _ZN3per9at_cedcd08C_cedcd08f_cedcd0Ev
// family 0x0cedd20 _ZN3per9at_cedd208C_cedd208f_cedd20Ev
// family 0x0cedd60 _ZN3per9at_cedd608C_cedd608f_cedd60Ev
// family 0x0ceddd0 _ZN3per9at_ceddd08C_ceddd08f_ceddd0Ev
// family 0x0cee2d0 _ZN3per9at_cee2d08C_cee2d08f_cee2d0Ev
// family 0x0cee510 _ZN3per9at_cee5108C_cee5108f_cee510Ev
