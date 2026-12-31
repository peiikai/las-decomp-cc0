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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_a40320 {
struct C_a40320_0;
struct C_a40320_1;
struct C_a40320_2;
struct C_a40320_3;
struct C_a40320_0 {
    C_a40320_0() {}
    C_a40320_0(const C_a40320_0&);
    void* m0;
    unsigned long m8;
};
struct C_a40320_1 {
    void sub_0a404c0(void*, unsigned, unsigned, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_a40320_2 {
    void sub_0a404c0(void*, unsigned, unsigned, void*);
    void* m0;
    Owner* m8;
};
struct C_a40320_3 {
    void sub_00dc880(void*, void*);
    void* m0;
    unsigned long m8;
};
extern char data_16bb9db;
extern char data_16d0ac5;
C_a40320_0 f_a40320(void* x0) {
    Owner* x19_2;
    Owner* x19_3;
    void* x8_802;
    unsigned long x9_3;
    C_a40320_0 result;
    C_a40320_1 fr20;
    C_a40320_2 fr10;
    C_a40320_3 fr0;
    fr10.m0 = &data_16bb9db;
    fr10.m8 = (Owner*)18;
    fr20.sub_0a404c0(x0, 0, 10, &fr10);
    fr0.m0 = &data_16d0ac5;
    fr0.m8 = 16;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_3e = fr20.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr10.sub_0a404c0(x0, 1, 11, &fr0);
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_2e = fr10.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr0.sub_00dc880(&fr20, &fr10);
    c11.on = false;
    }
    c01.on = false;
    }
    x8_802 = fr0.m0;
    x9_3 = fr0.m8;
    result.m0 = x8_802;
    result.m8 = x9_3;
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    return result;
}
}

namespace at_a41350 {
struct C_a41350;
struct C_a41350_1;
struct C_a41350_2;
struct C_a41350_3;
struct C_a41350_4;
struct C_a41350_5;
struct C_a41350_6;
struct C_a41350_7;
struct C_a41350 {
    unsigned f_a41350(C_a41350_6* x1, C_a41350_7* x2);
    void* m0;
    C_a41350_4* m8;
};
struct C_a41350_1 {
    unsigned char m0;
};
struct C_a41350_2 {
    unsigned char m0;
};
struct C_a41350_3 {
    unsigned char m0;
};
struct C_a41350_4 {
    void sub_0a3f4e0();
};
struct C_a41350_5 {
    void* m0;
    C_a41350_4* m8;
};
struct C_a41350_6 {
    void sub_0a41470(void*);
    void sub_0a41500(void*);
};
struct C_a41350_7 {
    C_a41350_1* m0;
    void* m8;
};
extern C_a41350_2 data_16c29a6;
extern char data_16c29b9;
extern C_a41350_3 data_16e8441;
extern char data_16e8456;
unsigned C_a41350::f_a41350(C_a41350_6* x1, C_a41350_7* x2) {
    C_a41350_1* x10_1;
    C_a41350_2* x11_5;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    void* x9_1;
    C_a41350_3* x9_3;
    C_a41350_4* x9_5;
    unsigned x9_7;
    C_a41350_4* x9_9;
    C_a41350_5 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto La4139c;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 21) {
        goto La413f4;
    }
n2:;
    x9_3 = &data_16e8441;
La41384:;
    if (x9_3 >= (__typeof__(x9_3))&data_16e8456) {
        goto La413a4;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto La41384;
    }
La4139c:;
    x9_7 = 0;
    goto La413e4;
La413a4:;
    fr0.m0 = m0;
    x9_5 = m8;
    fr0.m8 = x9_5;
    if (!x9_5) {
        goto La413cc;
    }
n5:;
    ((Owner*)x9_5)->__add_shared();
La413cc:;
    x1->sub_0a41470(&fr0);
La413d8:;
    fr0.m8->sub_0a3f4e0();
    x9_7 = 1;
La413e4:;
    return x9_7;
La413f4:;
    if ((unsigned long)x9_1 != 19) {
        goto La4139c;
    }
n6:;
    x11_5 = &data_16c29a6;
La4140c:;
    if (x11_5 >= (__typeof__(x11_5))&data_16c29b9) {
        goto La4142c;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_7 = 0;
    x14_1 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_1) {
        goto La4140c;
    }
    goto La413e4;
La4142c:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto La41454;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
La41454:;
    x1->sub_0a41500(&fr0);
    goto La413d8;
}
}

namespace at_a41700 {
struct C_a41700;
struct C_a41700_1;
struct C_a41700_2;
struct C_a41700_3;
struct C_a41700_4;
struct C_a41700 {
    void f_a41700(C_a41700_3* x1);
    C_a41700_4* m0;
};
struct C_a41700_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_a41700_2 {
    void* m0;
    unsigned long m8;
};
struct C_a41700_3 {
    void* m0;
};
struct C_a41700_4 {
    void sub_0a41760(unsigned, unsigned);
};
extern char data_16dad2d;
void C_a41700::f_a41700(C_a41700_3* x1) {
    unsigned x0_2;
    C_a41700_1 frh;
    C_a41700_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16dad2d;
    fr0.m8 = 7;
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    m0->sub_0a41760(1, x0_2 & 1);
}
}

namespace at_a41a80 {
struct C_a41a80;
struct C_a41a80_1;
struct C_a41a80_2;
struct C_a41a80_3;
struct C_a41a80_4;
struct C_a41a80 {
    void f_a41a80(C_a41a80_3* x1);
    C_a41a80_4* m0;
};
struct C_a41a80_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_a41a80_2 {
    void* m0;
    unsigned long m8;
};
struct C_a41a80_3 {
    void* m0;
};
struct C_a41a80_4 {
    void sub_0a41760(unsigned, unsigned);
};
extern char data_16dad2d;
void C_a41a80::f_a41a80(C_a41a80_3* x1) {
    unsigned x0_2;
    C_a41a80_1 frh;
    C_a41a80_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16dad2d;
    fr0.m8 = 7;
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    m0->sub_0a41760(0, x0_2 & 1);
}
}

namespace at_a42d80 {
struct C_a42d80;
struct C_a42d80_1;
struct C_a42d80_2;
struct C_a42d80_3;
struct C_a42d80_4;
struct C_a42d80 {
    void f_a42d80();
    char _0[0x8];
    void* m8;
    void* m10;
};
struct C_a42d80_1 {
    void sub_0a82780(void*);
};
struct C_a42d80_2 {
    void sub_0a43bc0(void*);
    C_a42d80_1* m0;
    Owner* m8;
};
struct C_a42d80_3 {
    void* m0;
    Owner* m8;
};
struct C_a42d80_4 {
    void sub_0a43a60(void*, void*);
    void* m0;
    Owner* m8;
};
void C_a42d80::f_a42d80() {
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x1_2;
    Owner* x20_1;
    C_a42d80_1* x20_2;
    void* x2_1;
    C_a42d80_1* x8_1;
    C_a42d80_2 fr20;
    C_a42d80_3 fr10;
    C_a42d80_4 fr0;
    fr20.sub_0a43bc0(this);
    x8_1 = fr20.m0;
    x20_1 = fr20.m8;
    if (isAlive(RareCopy((const void*)x8_1, (Owner*)x20_1))) {
        x20_2 = fr20.m0;
        x1_2 = m8;
        x2_1 = m10;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_3e = fr20.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        fr0.sub_0a43a60(x1_2, x2_1);
        c4.on = false;
        }
        x19_3 = fr0.m8;
        fr10.m0 = fr0.m0;
        fr10.m8 = x19_3;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        x20_2->sub_0a82780(&fr10);
        if (x19_3) {
            x19_3->__release_shared();
        }
        x19_4 = fr0.m8;
        if (x19_4) {
            x19_4->__release_shared();
        }
    }
    x19_2 = fr20.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a42f60 {
struct C_a42f60;
struct C_a42f60_1;
struct C_a42f60_2;
struct C_a42f60 {
    void sub_001de40();
    void f_a42f60();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    C_a42f60_2* m2b8;
    Owner* m2c0;
};
struct C_a42f60_1 {
    void* m0;
    void* m8;
};
struct C_a42f60_2 {
    void sub_0a82780(void*);
    char _0[0x43];
    unsigned char m43;
};
void C_a42f60::f_a42f60() {
    C_a42f60_1 fr0;
    C_a42f60_2* x8_1 = m2b8;
    Owner* x20_1 = m2c0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        C_a42f60_2* x0_8 = m2b8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        x0_8->sub_0a82780(&fr0);
    }
    m2b8 = nullptr;
    Owner* x20_2 = m2c0;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m2a8 = nullptr;
    Owner* x20_3 = m2b0;
    m2b0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

namespace at_a47a90 {
struct C_a47a90;
struct C_a47a90_1;
struct C_a47a90 {
    void sub_001bdb0(void*);
    void f_a47a90(C_a47a90_1* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    unsigned m2e0;
    unsigned m2e4;
};
struct C_a47a90_1 {
    char _0[0x18];
    void* m18;
    Owner* m20;
    char _28[0x198];
    V4 m1c0;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern char data_1beeae0;
void C_a47a90::f_a47a90(C_a47a90_1* x1) {
    sub_001bdb0(x1);
    m0 = &data_1beeae0;
    void* x9_1 = x1->m18;
    Owner* x21_1 = x1->m20;
    if (x21_1) {
        x21_1->__add_shared();
        m2a8 = x9_1;
        m2b0 = x21_1;
        x21_1->__add_weak();
        x21_1->__release_shared();
    } else {
        m2a8 = x9_1;
        m2b0 = nullptr;
    }
    m2e0 = 0;
    m2d8 = nullptr;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x1->m1c0);
    unsigned long x8_16 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    unsigned x9_5 = ma4;
    m2e4 = (unsigned)x8_16;
    ma4 = x9_5 | 2049;
}
}

namespace at_a480e0 {
struct C_a480e0;
struct C_a480e0_1;
struct C_a480e0_2;
struct C_a480e0_3;
struct C_a480e0 {
    void sub_001de40();
    void f_a480e0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    C_a480e0_2* m2c0;
    C_a480e0_1* m2c8;
    C_a480e0_1* m2d0;
};
struct C_a480e0_1 {
    char _0[0x8];
    C_a480e0_3* m8;
};
struct C_a480e0_2 {
    void sub_0a497c0();
};
struct C_a480e0_3 {
    void sub_0a49760();
};
void sub_0a497c0(void*);
LOCAL void C_a480e0::f_a480e0() {
    C_a480e0_1* x21_1;
    C_a480e0_1* x20_1 = m2c8;
    C_a480e0_1* x8_1 = m2d0;
    if (x8_1 != x20_1) {
        do {
            x21_1 = x8_1 - 1;
            x8_1[-1].m8->sub_0a49760();
            x8_1 = x21_1;
        } while (x20_1 != x21_1);
    }
    C_a480e0_2* x0_2 = m2c0;
    m2d0 = x20_1;
    m2b8 = nullptr;
    m2c0 = nullptr;
    x0_2->sub_0a497c0();
    sub_0a497c0(nullptr);
    Owner* x0_4 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x0_4) {
        x0_4->__release_weak();
    }
    sub_001de40();
}
}

namespace at_a48fe0 {
struct C_a48fe0;
struct C_a48fe0_1;
struct C_a48fe0 {
    unsigned f_a48fe0();
    char _0[0x2b8];
    C_a48fe0_1* m2b8;
    void* m2c0;
};
struct C_a48fe0_1 {
    char _0[0x90];
    unsigned m90;
};
unsigned C_a48fe0::f_a48fe0() {
    unsigned x0_3;
    C_a48fe0_1* x8_1 = m2b8;
    void* x20_1 = m2c0;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_3 = 0;
    } else {
        x0_3 = m2b8->m90 != 1;
    }
    return x0_3;
}
}

namespace at_a4a030 {
struct C_a4a030;
struct C_a4a030_1;
struct C_a4a030_2;
struct C_a4a030 {
    void sub_0943e90(void*, void*, void*);
    void f_a4a030(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    void* m308;
    void* m310;
    void* m318;
    void* m320;
    void* m328;
};
struct C_a4a030_1 {
    void* m0;
    unsigned long m8;
};
struct C_a4a030_2 {
    void* m0;
    void* m8;
};
extern char data_16ebe6b;
extern char data_1beece0;
void C_a4a030::f_a4a030(void* x1) {
    C_a4a030_1 fr10;
    C_a4a030_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ebe6b;
    fr10.m8 = 17;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1beece0;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = nullptr;
    m318 = nullptr;
    m320 = nullptr;
    m328 = nullptr;
}
}

namespace at_a4a3b0 {
struct C_a4a3b0;
struct C_a4a3b0_1;
struct C_a4a3b0_2;
struct C_a4a3b0 {
    void sub_0946ae0();
    void f_a4a3b0();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
    C_a4a3b0_1* m320;
    C_a4a3b0_2* m328;
};
struct C_a4a3b0_1 {
    void sub_0a4f130();
};
struct C_a4a3b0_2 {
    void sub_0a4b590();
};
void sub_0a4b590(void*);
LOCAL void C_a4a3b0::f_a4a3b0() {
    m2e0 = nullptr;
    Owner* x20_1 = m2e8;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m2f0 = nullptr;
    Owner* x20_2 = m2f8;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m300 = nullptr;
    Owner* x20_3 = m308;
    m308 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m310 = nullptr;
    Owner* x20_4 = m318;
    m318 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    C_a4a3b0_1* x0_1 = m320;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0a4f130(); }();
        m320 = nullptr;
        C_a4a3b0_2* x0_2 = m328;
        m328 = nullptr;
        x0_2->sub_0a4b590();
        sub_0a4b590(nullptr);
    }
    sub_0946ae0();
}
}

namespace at_a4a720 {
struct C_a4a720_0;
struct C_a4a720_5;
struct C_a4a720_1;
struct C_a4a720_2;
struct C_a4a720_3;
struct C_a4a720_4;
struct C_a4a720_0 {
    void sub_0a49760() noexcept;
};
struct C_a4a720_5 {
};
struct C_a4a720_1 {
    char _0[0x300];
    C_a4a720_5 m300;
    char _301[0x3f];
    void* m340;
};
struct C_a4a720_2 {
    C_a4a720_2() {}
    C_a4a720_2(const C_a4a720_2&);
};
struct C_a4a720_3 {
    void sub_0a4ece0();
    C_a4a720_1* m0;
    C_a4a720_0* m8;
};
struct C_a4a720_4 {
    void* m0;
    void* m8;
};
void lib_placedv_46(void*, void*, void*) __asm__("placedv:46");
void lib_placedv_48(void*, void*, unsigned) __asm__("placedv:48");
C_a4a720_2 f_a4a720(void* x0) {
    C_a4a720_0* x21_1;
    C_a4a720_1* x8_1;
    C_a4a720_1* x8_4;
    void* x8_5;
    void* x9_3;
    C_a4a720_2 result;
    C_a4a720_3 fr10;
    C_a4a720_4 fr0;
    fr10.sub_0a4ece0();
    x8_1 = fr10.m0;
    x21_1 = fr10.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        {
        auto c9_ = [&]() INLINE {
            fr10.m8->sub_0a49760();
        };
        Guard<decltype(c9_)> c9{c9_, true};
        put<48, unsigned>(&result, x0, 2);
        c9.on = false;
        }
    } else {
        x8_4 = fr10.m0;
        x9_3 = &x8_4->m300;
        x8_5 = x8_4->m340;
        fr0.m0 = x9_3;
        fr0.m8 = x8_5;
        {
        auto c8_ = [&]() INLINE {
            fr10.m8->sub_0a49760();
        };
        Guard<decltype(c8_)> c8{c8_, true};
        put<46, unsigned long>(&result, x0, (unsigned long)&fr0);
        c8.on = false;
        }
    }
    fr10.m8->sub_0a49760();
    return result;
}
}

namespace at_a4ad80 {
struct C_a4ad80_0;
struct C_a4ad80_1;
struct C_a4ad80_2;
struct C_a4ad80_3;
struct C_a4ad80_0 {
    bool sub_0a48fe0();
};
struct C_a4ad80_1 {
    void sub_0a4c510(void*);
    C_a4ad80_1() {}
    C_a4ad80_1(const C_a4ad80_1&);
    void* m0;
    void* m8;
};
struct C_a4ad80_2 {
    void sub_0a4b380(void*);
    C_a4ad80_0* m0;
    C_a4ad80_3* m8;
};
struct C_a4ad80_3 {
    void sub_0a47860() noexcept;
};
C_a4ad80_1 f_a4ad80(void* x0) {
    C_a4ad80_0* x20_1;
    C_a4ad80_1 result;
    C_a4ad80_2 fr0;
    fr0.sub_0a4b380(x0);
    x20_1 = fr0.m0;
    if (x20_1->sub_0a48fe0()) {
        result.m0 = nullptr;
        result.m8 = nullptr;
    } else {
        {
        auto c3_ = [&]() INLINE {
            fr0.m8->sub_0a47860();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        result.sub_0a4c510(x20_1);
        c3.on = false;
        }
    }
    fr0.m8->sub_0a47860();
    return result;
}
}

namespace at_a4c3d0 {
struct C_a4c3d0;
struct C_a4c3d0_1;
struct C_a4c3d0 {
    void f_a4c3d0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_a4c3d0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_a4c3d0_1 {
    void sub_00a94a0();
};
extern char data_1b59008;
extern char data_1b59050;
extern char data_1b59098;
extern char data_1bef100;
void C_a4c3d0::f_a4c3d0() {
    m0 = &data_1bef100;
    m8 = &data_1b59008;
    m40.~recursive_mutex();
    m28->sub_00a94a0();
    m8 = &data_1b59050;
    m10 = &data_1b59098;
    m18 = nullptr;
}
}

namespace at_a4cb00 {
struct C_a4cb00;
struct C_a4cb00_1;
struct C_a4cb00_2;
struct C_a4cb00_3;
struct C_a4cb00 {
    V4 f_a4cb00(unsigned p1);
    char _0[0x118];
    unsigned long m118;
    unsigned long m120;
};
struct C_a4cb00_1 {
    char _0[0x1c];
    unsigned m1c;
    C_a4cb00_3* m20;
};
struct C_a4cb00_2 {
    float m0;
    float m4;
    float m8;
};
struct C_a4cb00_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_a4cb00_2* v9(unsigned);
};
V4 C_a4cb00::f_a4cb00(unsigned p1) {
    unsigned long x9_1 = m118;
    unsigned long x8_1 = (long)(int)p1;
    if ((long)(m120 - x9_1) >> 3 > x8_1) {
        C_a4cb00_1* x8_2 = *(C_a4cb00_1**)((char*)x9_1 + (x8_1 << 3));
        C_a4cb00_2* x0_2 = x8_2->m20->v9(x8_2->m1c);
        return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_2->m0), 1, x0_2->m4), 2, x0_2->m8);
    }
    return *(V4*)&nn::util::Vector3f::ConstantZero;
}
}

namespace at_a4cb70 {
struct C_a4cb70_0;
struct C_a4cb70_1;
struct C_a4cb70_2;
struct C_a4cb70_3;
struct C_a4cb70_0 {
    unsigned sub_0f9dd40(void*, void*);
};
struct C_a4cb70_1 {
    void* m0;
    unsigned m8;
};
struct C_a4cb70_2 {
    void* m0;
    void* m8;
};
struct C_a4cb70_3 {
    char _0[0x8];
    unsigned long m8;
    unsigned m10;
};
extern Single<16>* data_1cc3b88;
unsigned long f_a4cb70(void* x0, C_a4cb70_3* x1) {
    unsigned x0_2;
    unsigned long x0_3;
    C_a4cb70_0* x21_1;
    unsigned long x23_1;
    unsigned long x22_2;
    unsigned long x8_2;
    C_a4cb70_1* x8_3;
    unsigned long x8_4;
    void* x9_1;
    C_a4cb70_2 fr0;
    x21_1 = (C_a4cb70_0*)fresh<16,16>(data_1cc3b88);
    if (x1->m10 == 0) {
        goto La4cbf4;
    }
La4cba4:;
    x8_2 = x1->m8;
    x22_2 = 0;
    x23_1 = 0;
La4cbb0:;
    x8_3 = (C_a4cb70_1*)((char*)x8_2 + x22_2);
    x9_1 = x8_3->m0;
    x8_4 = x8_3->m8;
    fr0.m0 = x9_1;
    fr0.m8 = (void*)(unsigned long)(!x9_1 ? 0 : x8_4);
    x0_2 = x21_1->sub_0f9dd40(&fr0, x0);
    x8_2 = x1->m8;
    if (x0_2 >> 0 & 1) {
        goto La4cc10;
    }
n3:;
    x23_1 = x23_1 + 1;
    x22_2 = x22_2 + 104;
    if (x23_1 < (unsigned long)x1->m10) {
        goto La4cbb0;
    }
La4cbf4:;
    x0_3 = 0;
La4cbf8:;
    return x0_3;
La4cc10:;
    x0_3 = (unsigned long)((unsigned long)((char*)x8_2 + x22_2));
    goto La4cbf8;
}
}

namespace at_a4d490 {
struct C_a4d490_4;
struct C_a4d490;
struct C_a4d490_1;
struct C_a4d490_2;
struct C_a4d490_5;
struct C_a4d490_3;
struct C_a4d490_4 {
    void sub_0a4d420(void*);
};
struct C_a4d490 {
    void f_a4d490(C_a4d490_3* x1, void* x2);
    void* m0;
    char _8[0x8];
    C_a4d490_4 m10;
};
struct C_a4d490_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_a4d490_2 {
    void sub_0a4d420(void*);
    char _0[0x20];
    C_a4d490_1* m20;
    char _28[0x8];
};
struct C_a4d490_5 {
};
struct C_a4d490_3 {
    char _0[0x10];
    C_a4d490_5 m10;
};
void C_a4d490::f_a4d490(C_a4d490_3* x1, void* x2) {
    C_a4d490_1* x0_3p;
    C_a4d490_2 fr0;
    fr0.sub_0a4d420(&x1->m10);
    m0 = x2;
    {
    auto c6_ = [&]() INLINE {
        C_a4d490_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    m10.sub_0a4d420(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_a4da60 {
struct C_a4da60;
struct C_a4da60_1;
struct C_a4da60 {
    void f_a4da60();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_a4da60_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_a4da60_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1bef178;
void C_a4da60::f_a4da60() {
    m0 = &data_1bef178;
    m18 = &data_1b5b5d0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_a4db70 {
struct C_a4db70_0;
struct C_a4db70_1;
struct C_a4db70_2;
struct C_a4db70_3;
struct C_a4db70_0 {
    C_a4db70_0() {}
    C_a4db70_0(const C_a4db70_0&);
    void* m0;
    Owner* m8;
};
struct C_a4db70_1 {
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
};
struct C_a4db70_2 {
    C_a4db70_3* m0;
};
struct C_a4db70_3 {
    C_a4db70_1* m0;
};
C_a4db70_0 f_a4db70(void* x0, C_a4db70_2* x1) {
    C_a4db70_0 result;
    C_a4db70_1* x9_2 = x1->m0->m0;
    void* x10_1 = x9_2->m2a8;
    Owner* x9_3 = x9_2->m2b0;
    result.m0 = x10_1;
    result.m8 = x9_3;
    if (x9_3) {
        x9_3->__add_shared();
    }
    return result;
}
}

namespace at_a4e1c0 {
struct C_a4e1c0_0;
struct C_a4e1c0_1;
struct C_a4e1c0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_a4e1c0_1* m20;
    char _28[0x8];
};
struct C_a4e1c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bef228;
void* f_a4e1c0(void* x0) {
    C_a4e1c0_0 fr0;
    fr0.m0 = &data_1bef228;
    fr0.m20 = (C_a4e1c0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_a4e1c0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    return x0;
}
}

namespace at_a4e7f0 {
struct C_a4e7f0_4;
struct C_a4e7f0;
struct C_a4e7f0_1;
struct C_a4e7f0_5;
struct C_a4e7f0_2;
struct C_a4e7f0_3;
struct C_a4e7f0_6;
struct C_a4e7f0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_a4e7f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    void f_a4e7f0();
    C_a4e7f0_4 m8;
    char _10[0x50];
    float m60;
    float m64;
};
struct C_a4e7f0_1 {
    char _0[0x1d0];
    void* m1d0;
};
struct C_a4e7f0_5 {
    unsigned sub_0df8260();
    C_a4e7f0_6* m0;
};
struct C_a4e7f0_2 {
    char _0[0x100];
    C_a4e7f0_5 m100;
};
struct C_a4e7f0_3 {
    float m0;
};
struct C_a4e7f0_6 {
    char _0[0x84];
    unsigned short m84;
};
void sub_081c100();
void sub_081c430();
extern __attribute__((aligned(8))) C_a4e7f0_2 data_1cc1268;
extern C_a4e7f0_3 data_1cc6e88;
extern std::unique_ptr<Single<480>, void (*)(Single<480>*)> data_1cb24d8;
void C_a4e7f0::f_a4e7f0() {
    if (v3() >> 0 & 1) {
        return;
    }
    m60 = m60 - m64 * data_1cc6e88.m0;
    if (((C_a4e7f0_1*)single<480>(&data_1cb24d8, (void*)sub_081c100, (void*)sub_081c430))->m1d0) {
        unsigned x8_7 = (unsigned)(int)m60;
        unsigned x9_1;
        [&]() INLINE noexcept { x9_1 = (unsigned)(short)data_1cc1268.m100.sub_0df8260(); }();
        data_1cc1268.m100.m0->m84 = ((int)x8_7 < 0 ? 0 : ((int)x9_1 < (int)x8_7 ? x9_1 : x8_7));
        if ((int)(short)data_1cc1268.m100.m0->m84 <= 0) {
            itself(m8).v6();
            return;
        }
        return;
    }
    itself(m8).v6();
}
}

namespace at_a4e940 {
struct C_a4e940 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void f_a4e940();
    char _8[0x58];
    unsigned m60;
    char _64[0x4];
    unsigned char m68;
};
void C_a4e940::f_a4e940() {
    if (!(v3() >> 0 & 1) && !(v6() >> 0 & 1)) {
        m68 = 1;
        m60 = 0;
    }
}
}

namespace at_a4e9e0 {
struct C_a4e9e0_0;
struct C_a4e9e0_1;
struct C_a4e9e0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    char _8[0x58];
    unsigned m60;
    char _64[0x4];
    unsigned char m68;
};
struct C_a4e9e0_1 {
    void* m0;
};
void f_a4e9e0(C_a4e9e0_1* x0) {
    C_a4e9e0_0* x19_1 = (C_a4e9e0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (!(x19_1->v3() >> 0 & 1) && !(x19_1->v6() >> 0 & 1)) {
        x19_1->m68 = 1;
        x19_1->m60 = 0;
    }
}
}

namespace at_a4ea40 {
struct C_a4ea40_0 {
    void* m0;
};
unsigned long f_a4ea40(C_a4ea40_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 104);
}
}

namespace at_a4ea60 {
struct C_a4ea60;
struct C_a4ea60_3;
struct C_a4ea60_4;
struct C_a4ea60_1;
struct C_a4ea60_2;
struct C_a4ea60 {
    void f_a4ea60();
    C_a4ea60_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_a4ea60_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x2f];
    void* m70;
    void* m78;
};
struct C_a4ea60_3 {
};
struct C_a4ea60_4 {
};
struct C_a4ea60_1 {
    char _0[0x70];
    C_a4ea60_3 m70;
    char _71[0x47];
    C_a4ea60_4 mb8;
};
struct C_a4ea60_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_a4ea60_1 data_1bef330;
void C_a4ea60::f_a4ea60() {
    m70 = &data_1bef330.m70;
    m78 = &data_1bef330.mb8;
    m0 = &data_1bef330;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_a4ec10 {
struct C_a4ec10_0;
struct C_a4ec10_3;
struct C_a4ec10_1;
struct C_a4ec10_2;
struct C_a4ec10_0 {
    void sub_0a4ece0();
    C_a4ec10_1* m0;
    C_a4ec10_2* m8;
};
struct C_a4ec10_3 {
    void sub_0c60be0(unsigned);
};
struct C_a4ec10_1 {
    char _0[0x488];
    unsigned char m488;
    char _489[0x27];
    C_a4ec10_3 m4b0;
};
struct C_a4ec10_2 {
    void sub_0a49760();
};
void f_a4ec10() {
    C_a4ec10_0 fr0;
    fr0.sub_0a4ece0();
    C_a4ec10_1* x8_1 = fr0.m0;
    C_a4ec10_2* x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        C_a4ec10_1* x8_4 = fr0.m0;
        if (x8_4->m488 != 127) {
            x8_4->m4b0.sub_0c60be0(1);
        }
    }
    fr0.m8->sub_0a49760();
}
}

namespace at_a4f070 {
struct C_a4f070_0;
struct C_a4f070_3;
struct C_a4f070_1;
struct C_a4f070_2;
struct C_a4f070_0 {
    void sub_0a4ece0();
    C_a4f070_1* m0;
    C_a4f070_2* m8;
};
struct C_a4f070_3 {
    void sub_0c60be0(unsigned);
};
struct C_a4f070_1 {
    char _0[0x4b0];
    C_a4f070_3 m4b0;
};
struct C_a4f070_2 {
    void sub_0a49760();
};
void f_a4f070() {
    C_a4f070_0 fr0;
    fr0.sub_0a4ece0();
    C_a4f070_1* x8_1 = fr0.m0;
    C_a4f070_2* x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        fr0.m0->m4b0.sub_0c60be0(3);
    }
    fr0.m8->sub_0a49760();
}
}

namespace at_a4ff40 {
struct C_a4ff40;
struct C_a4ff40_1;
struct C_a4ff40 {
    void sub_001de40();
    void f_a4ff40();
    char _0[0x2a8];
    void* m2a8;
    C_a4ff40_1* m2b0;
    void* m2b8;
    Owner* m2c0;
};
struct C_a4ff40_1 {
    void sub_0a50360();
};
void sub_0a50360(void*);
LOCAL void C_a4ff40::f_a4ff40() {
    m2a8 = nullptr;
    C_a4ff40_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_0a50360();
    sub_0a50360(nullptr);
    Owner* x20_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

}
// family 0x0a40320 _ZN3per9at_a403208f_a40320EPv
// family 0x0a41350 _ZN3per9at_a413508C_a413508f_a41350EPNS0_10C_a41350_6EPNS0_10C_a41350_7E
// family 0x0a41700 _ZN3per9at_a417008C_a417008f_a41700EPNS0_10C_a41700_3E
// family 0x0a41a80 _ZN3per9at_a41a808C_a41a808f_a41a80EPNS0_10C_a41a80_3E
// family 0x0a42d80 _ZN3per9at_a42d808C_a42d808f_a42d80Ev
// family 0x0a42f60 _ZN3per9at_a42f608C_a42f608f_a42f60Ev
// family 0x0a47a90 _ZN3per9at_a47a908C_a47a908f_a47a90EPNS0_10C_a47a90_1E
// family 0x0a480e0 _ZN3per9at_a480e08C_a480e08f_a480e0Ev
// family 0x0a48fe0 _ZN3per9at_a48fe08C_a48fe08f_a48fe0Ev
// family 0x0a4a030 _ZN3per9at_a4a0308C_a4a0308f_a4a030EPv
// family 0x0a4a3b0 _ZN3per9at_a4a3b08C_a4a3b08f_a4a3b0Ev
// family 0x0a4a720 _ZN3per9at_a4a7208f_a4a720EPv
// family 0x0a4ad80 _ZN3per9at_a4ad808f_a4ad80EPv
// family 0x0a4c3d0 _ZN3per9at_a4c3d08C_a4c3d08f_a4c3d0Ev
// family 0x0a4cb00 _ZN3per9at_a4cb008C_a4cb008f_a4cb00Ej
// family 0x0a4cb70 _ZN3per9at_a4cb708f_a4cb70EPvPNS0_10C_a4cb70_3E
// family 0x0a4d490 _ZN3per9at_a4d4908C_a4d4908f_a4d490EPNS0_10C_a4d490_3EPv
// family 0x0a4da60 _ZN3per9at_a4da608C_a4da608f_a4da60Ev
// family 0x0a4db70 _ZN3per9at_a4db708f_a4db70EPvPNS0_10C_a4db70_2E
// family 0x0a4e1c0 _ZN3per9at_a4e1c08f_a4e1c0EPv
// family 0x0a4e7f0 _ZN3per9at_a4e7f08C_a4e7f08f_a4e7f0Ev
// family 0x0a4e940 _ZN3per9at_a4e9408C_a4e9408f_a4e940Ev
// family 0x0a4e9e0 _ZN3per9at_a4e9e08f_a4e9e0EPNS0_10C_a4e9e0_1E
// family 0x0a4ea40 _ZN3per9at_a4ea408f_a4ea40EPNS0_10C_a4ea40_0E
// family 0x0a4ea60 _ZN3per9at_a4ea608C_a4ea608f_a4ea60Ev
// family 0x0a4ec10 _ZN3per9at_a4ec108f_a4ec10Ev
// family 0x0a4f070 _ZN3per9at_a4f0708f_a4f070Ev
// family 0x0a4ff40 _ZN3per9at_a4ff408C_a4ff408f_a4ff40Ev
