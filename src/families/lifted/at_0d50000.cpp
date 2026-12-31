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
#include "actor/copies.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitX; static char ConstantZero; };
}}

namespace per {
namespace at_d511f0 {
struct C_d511f0_0;
struct C_d511f0_1;
struct C_d511f0_2;
struct C_d511f0_3;
struct C_d511f0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d511f0_1* v2(void*, void*);
};
struct C_d511f0_1 {
    unsigned m0;
    unsigned m4;
};
struct C_d511f0_2 {
    char _0[0x1b8c];
    unsigned char m1b8c;
};
struct C_d511f0_3 {
    char _0[0x10];
    C_d511f0_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
unsigned f_d511f0(void* x0, C_d511f0_2* x1, C_d511f0_3* x2) {
    C_d511f0_0* x0_1;
    C_d511f0_1* x0_2;
    if (x2->m234 != 0) {
        goto Ld51228;
    }
n1:;
    x0_1 = x2->m10;
    if (!x0_1) {
        goto Ld5122c;
    }
n2:;
    x0_2 = x0_1->v2(x1, x2);
    if ((x0_2->m0 & ~x0_2->m4) >> 0 & 1) {
        goto Ld51238;
    }
Ld51228:;
    x0_1 = nullptr;
Ld5122c:;
    return (unsigned)(unsigned long)x0_1;
Ld51238:;
    x0_1 = (C_d511f0_0*)(x1->m1b8c >> 2 & 1);
    goto Ld5122c;
}
}

namespace at_d512c0 {
struct C_d512c0_0;
struct C_d512c0_1;
struct C_d512c0_2;
struct C_d512c0_3;
struct C_d512c0_4;
struct C_d512c0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d512c0_1* v2();
};
struct C_d512c0_1 {
    unsigned m0;
    unsigned m4;
};
struct C_d512c0_2 {
    char _0[0x10];
    C_d512c0_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d512c0_3 {
    C_d512c0_4* m0;
};
struct C_d512c0_4 {
    char _0[0xa8];
    unsigned char ma8;
};
extern C_d512c0_3 data_1cc1368;
unsigned f_d512c0(void* x0, void* x1, C_d512c0_2* x2) {
    if (x2->m234 == 0) {
        C_d512c0_0* x0_1 = x2->m10;
        if (x0_1) {
            C_d512c0_1* x0_2 = x0_1->v2();
            if (!((x0_2->m4 & ~x0_2->m0) >> 1 & 1)) {
                return 0;
            }
            x0_1 = (C_d512c0_0*)(data_1cc1368.m0->ma8 & 1);
            return (unsigned)(unsigned long)x0_1;
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_d51390 {
struct C_d51390_0;
struct C_d51390_1;
struct C_d51390_2;
struct C_d51390_3;
struct C_d51390_4;
struct C_d51390_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d51390_3* v2();
};
struct C_d51390_1 {
    char _0[0x10];
    C_d51390_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d51390_2 {
    C_d51390_4* m0;
};
struct C_d51390_3 {
    unsigned char m0;
};
struct C_d51390_4 {
    char _0[0xa8];
    unsigned char ma8;
};
extern C_d51390_2 data_1cc1368;
unsigned f_d51390(void* x0, void* x1, C_d51390_1* x2) {
    if (x2->m234 == 0) {
        C_d51390_0* x0_1 = x2->m10;
        if (!x0_1 || !(x0_1->v2()->m0 >> 1 & 1)) {
            return data_1cc1368.m0->ma8 & 1;
        }
        return 0;
    }
    return data_1cc1368.m0->ma8 & 1;
}
}

namespace at_d51450 {
struct C_d51450_0;
struct C_d51450_1;
struct C_d51450_2;
struct C_d51450_3;
struct C_d51450_4;
struct C_d51450_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d51450_3* v2();
};
struct C_d51450_1 {
    char _0[0x10];
    C_d51450_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d51450_2 {
    C_d51450_4* m0;
};
struct C_d51450_3 {
    unsigned char m0;
};
struct C_d51450_4 {
    char _0[0xa8];
    unsigned char ma8;
};
extern C_d51450_2 data_1cc1368;
unsigned f_d51450(void* x0, void* x1, C_d51450_1* x2) {
    if (x2->m234 == 0) {
        C_d51450_0* x0_1 = x2->m10;
        if (x0_1) {
            if (!(x0_1->v2()->m0 >> 1 & 1)) {
                return 0;
            }
            x0_1 = (C_d51450_0*)(data_1cc1368.m0->ma8 & 1);
            return (unsigned)(unsigned long)x0_1;
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_d52150 {
struct C_d52150_0;
struct C_d52150_1;
struct C_d52150_0 {
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_d52150_1* m2a8;
};
struct C_d52150_1 {
    char _0[0x40];
    unsigned m40;
};
C_d52150_0* sub_0d521f0(unsigned, unsigned);
unsigned f_d52150(unsigned long x0) {
    C_d52150_0* x0_1 = sub_0d521f0((unsigned)x0, 0);
    unsigned x20_1 = 0;
    if ((x0_1->m40 & 1073741847) == 23) {
        if ((x0_1->m2a8->m40 & 1073741847) == 23) {
            x20_1 = 1;
            C_d52150_0* x0_3 = (C_d52150_0*)(((unsigned long (*)(unsigned long, unsigned))sub_0d521f0)(x0, 1));
            if ((x0_3->m40 & 1073741847) == 23) {
                x20_1 = ((x0_3->m2a8->m40 & 1073741847) != 23 ? 0xffffffff00000001ul : 0xffffffff);
            }
        } else {
            x20_1 = 0;
        }
    }
    return x20_1;
}
}

namespace at_d52be0 {
struct C_d52be0_0;
struct C_d52be0_1;
struct C_d52be0_2;
struct C_d52be0_3;
struct C_d52be0_4;
struct C_d52be0_5;
struct C_d52be0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d52be0_1* v2();
};
struct C_d52be0_1 {
    unsigned m0;
    unsigned m4;
};
struct C_d52be0_2 {
    char _0[0xa2];
    unsigned char ma2;
    unsigned char ma3;
    char _a4[0x8];
    unsigned char mac;
};
struct C_d52be0_3 {
    char _0[0x1700];
    unsigned m1700;
};
struct C_d52be0_4 {
    char _0[0x10];
    C_d52be0_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d52be0_5 {
    C_d52be0_2* m0;
};
extern C_d52be0_5 data_1cc1368;
unsigned f_d52be0(void* x0, C_d52be0_3* x1, C_d52be0_4* x2) noexcept {
    C_d52be0_0* x0_1;
    C_d52be0_1* x0_2;
    C_d52be0_0* x0_3;
    C_d52be0_1* x0_4;
    unsigned x10_1;
    C_d52be0_2* x8_12;
    unsigned x9_5;
    if (x2->m234 != 0) {
        goto Ld52c44;
    }
n1:;
    x0_1 = x2->m10;
    if (!x0_1) {
        goto Ld52c1c;
    }
n2:;
    x0_2 = x0_1->v2();
    if ((x0_2->m0 & ~x0_2->m4) >> 3 & 1) {
        goto Ld52c54;
    }
Ld52c1c:;
    if (x2->m234 != 0) {
        goto Ld52c44;
    }
n4:;
    x0_3 = x2->m10;
    if (!x0_3) {
        goto Ld52c48;
    }
n5:;
    x0_4 = x0_3->v2();
    if ((x0_4->m0 & ~x0_4->m4) >> 2 & 1) {
        goto Ld52c6c;
    }
Ld52c44:;
    x0_3 = nullptr;
Ld52c48:;
    return (unsigned)(unsigned long)x0_3;
Ld52c54:;
    x8_12 = data_1cc1368.m0;
    if (x8_12->ma2 != 12) {
        goto Ld52c1c;
    }
    goto Ld52c80;
Ld52c6c:;
    x8_12 = data_1cc1368.m0;
    if (x8_12->ma3 != 12) {
        goto Ld52c44;
    }
Ld52c80:;
    x9_5 = x1->m1700;
    x10_1 = x9_5 >> 6 & 15;
    if (x10_1 - 5 < 2 || x10_1 == 7 && !((unsigned long)x8_12->mac >> 0 & 1)) {
        goto Ld52c44;
    }
Ld52c9c:;
    x0_3 = (C_d52be0_0*)((x9_5 & 960) != 512);
    goto Ld52c48;
}
}

namespace at_d53020 {
struct C_d53020_0;
struct C_d53020_1;
struct C_d53020_2;
struct C_d53020_3;
struct C_d53020_4;
struct C_d53020_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d53020_3* v2();
};
struct C_d53020_1 {
    char _0[0x10];
    C_d53020_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d53020_2 {
    C_d53020_4* m0;
};
struct C_d53020_3 {
    unsigned char m0;
};
struct C_d53020_4 {
    char _0[0xa8];
    unsigned char ma8;
};
extern C_d53020_2 data_1cc1368;
unsigned f_d53020(void* x0, void* x1, C_d53020_1* x2) {
    if (x2->m234 == 0) {
        C_d53020_0* x0_1 = x2->m10;
        if (x0_1) {
            if ((x0_1->v2()->m0 & 160) == 0) {
                return 0;
            }
            x0_1 = (C_d53020_0*)(data_1cc1368.m0->ma8 >> 1 & 1);
            return (unsigned)(unsigned long)x0_1;
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_d530f0 {
struct C_d530f0_0;
struct C_d530f0_1;
struct C_d530f0_2;
struct C_d530f0_3;
struct C_d530f0_4;
struct C_d530f0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d530f0_3* v2();
};
struct C_d530f0_1 {
    char _0[0x10];
    C_d530f0_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_d530f0_2 {
    C_d530f0_4* m0;
};
struct C_d530f0_3 {
    unsigned char m0;
};
struct C_d530f0_4 {
    char _0[0xa9];
    unsigned char ma9;
};
extern C_d530f0_2 data_1cc1368;
unsigned f_d530f0(void* x0, void* x1, C_d530f0_1* x2) {
    if (x2->m234 == 0) {
        C_d530f0_0* x0_1 = x2->m10;
        if (x0_1) {
            if ((x0_1->v2()->m0 & 80) != 0) {
                x0_1 = (C_d530f0_0*)(data_1cc1368.m0->ma9 >> 3 & 1);
                return (unsigned)(unsigned long)x0_1;
            }
            return 0;
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_d531c0 {
struct C_d531c0_0;
struct C_d531c0_1;
struct C_d531c0_2;
struct C_d531c0_0 {
    virtual void v0();
    virtual void v1();
    virtual C_d531c0_1* v2();
};
struct C_d531c0_1 {
    unsigned m0;
    unsigned m4;
};
struct C_d531c0_2 {
    char _0[0x10];
    C_d531c0_0* m10;
    char _18[0x21c];
    unsigned char m234;
};
unsigned f_d531c0(void* x0, void* x1, C_d531c0_2* x2) {
    if (x2->m234 == 0) {
        C_d531c0_0* x0_1 = x2->m10;
        if (x0_1) {
            C_d531c0_1* x0_2 = x0_1->v2();
            x0_1 = (C_d531c0_0*)(x0_2->m0 & ~x0_2->m4 & 1);
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_d538e0 {
struct C_d538e0;
struct C_d538e0_1;
struct C_d538e0_2;
struct C_d538e0 {
    void f_d538e0();
    char _0[0x1b98];
    void* m1b98;
    Owner* m1ba0;
};
struct C_d538e0_1 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_d538e0_2 {
    C_d538e0_1* m0;
    Owner* m8;
};
void lib_placedv_2(void*, void*) __asm__("placedv:2");
void C_d538e0::f_d538e0() {
    void* x0_1;
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    bool x21_1;
    C_d538e0_1* x8_3;
    C_d538e0_2 fr0;
    x0_1 = m1b98;
    if (x0_1) {
        put<2>(&fr0, x0_1);
        x8_3 = fr0.m0;
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__add_shared();
        }
        x21_1 = x8_3 && (x8_3->m43 & 64) == 0;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (x21_1) {
            {
            auto c3_ = [&]() INLINE {
                Owner* x20_3e = fr0.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c3_)> c3{c3_, true};
            fr0.m0->sub_0fac040();
            c3.on = false;
            }
        }
        m1b98 = nullptr;
        x20_2 = m1ba0;
        m1ba0 = nullptr;
        if (x20_2) {
            x20_2->__release_shared();
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_d53b00 {
struct C_d53b00;
struct C_d53b00_1;
struct C_d53b00_2;
struct C_d53b00_3;
struct C_d53b00_4;
struct C_d53b00 {
    void f_d53b00() noexcept;
    char _0[0x2d8];
    C_d53b00_2* m2d8;
    char _2e0[0x16e0];
    void* m19c0;
    Owner* m19c8;
    char _19d0[0x1bc];
    unsigned m1b8c;
    char _1b90[0x320];
    Wide m1eb0;
    void* m1ec0;
    void* m1ec8;
};
struct C_d53b00_1 {
    V4 m0;
};
struct C_d53b00_2 {
    void sub_10b73f0(void*, unsigned) noexcept;
    char _0[0x150];
    C_d53b00_4* m150;
};
struct C_d53b00_3 {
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
    virtual void v24(float);
};
struct C_d53b00_4 {
    char _0[0x10];
    C_d53b00_3* m10;
};
void C_d53b00::f_d53b00() noexcept {
    C_d53b00_1 fr0;
    unsigned x8_1 = m1b8c;
    if (x8_1 >> 8 & 1) {
        m19c0 = nullptr;
        m1b8c = x8_1 & 0xfffffeff;
        Owner* x0_1 = m19c8;
        m19c8 = nullptr;
        if (x0_1) {
            x0_1->__release_weak();
        }
        C_d53b00_2* x0_2 = m2d8;
        fr0.m0 = vMake(1.0f, 1.0f, 1.0f, 0.0f);
        x0_2->sub_10b73f0(&fr0, 0);
        C_d53b00_3* x0_3 = m2d8->m150->m10;
        x0_3->v24(0.5500000715255737f);
        m1ec8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m1ec0 = *(void**)&nn::util::Vector3f::ConstantZero;
        put16(m1eb0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
}
}

namespace at_d54f90 {
struct C_d54f90;
struct C_d54f90_1;
struct C_d54f90 {
    void* f_d54f90();
    char _0[0x420];
    void* m420;
    Owner* m428;
};
struct C_d54f90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* C_d54f90::f_d54f90() {
    Owner* x0_1;
    C_d54f90_1* x0_2;
    void* x19_2;
    x0_1 = m428;
    if (!x0_1) {
        goto Ld54fec;
    }
n1:;
    x0_2 = (C_d54f90_1*)x0_1->lock();
    if (!x0_2) {
        goto Ld54fec;
    }
n2:;
    x19_2 = m420;
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ld54ff0;
    }
n3:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    goto Ld54ff0;
Ld54fec:;
    x19_2 = nullptr;
Ld54ff0:;
    return x19_2;
}
}

namespace at_d55860 {
struct C_d55860;
struct C_d55860_1;
struct C_d55860_2;
struct C_d55860_3;
struct C_d55860 {
    void f_d55860();
    char _0[0x8];
    C_d55860_3* m8;
};
struct C_d55860_1 {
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
    char _8[0x20];
    unsigned char m28;
};
struct C_d55860_2 {
    void* m0;
};
struct C_d55860_3 {
    char _0[0x4ed];
    unsigned char m4ed;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d55860_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void C_d55860::f_d55860() {
    C_d55860_1* x0_1;
    C_d55860_2* x0_3;
    C_d55860_3* x8_1;
    unsigned long x9_1;
    x8_1 = m8;
    x9_1 = x8_1->m4ed;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x0_1 = *(C_d55860_1**)((char*)((char*)x8_1 + (x9_1 << 3)) + 4928);
    if (x0_1->m28 == 16) {
        x0_1->v18();
        return;
    }
}
}

namespace at_d559a0 {
struct C_d559a0;
struct C_d559a0_1;
struct C_d559a0 {
    unsigned long f_d559a0();
    char _0[0x8];
    C_d559a0_1* m8;
};
struct C_d559a0_1 {
    char _0[0x4ed];
    unsigned char m4ed;
};
unsigned long C_d559a0::f_d559a0() {
    return (unsigned long)(m8->m4ed != 16);
}
}

namespace at_d55be0 {
struct C_d55be0;
struct C_d55be0_1;
struct C_d55be0 {
    unsigned long f_d55be0();
    char _0[0x8];
    C_d55be0_1* m8;
};
struct C_d55be0_1 {
    char _0[0x4ed];
    unsigned char m4ed;
};
unsigned long C_d55be0::f_d55be0() {
    return (unsigned long)(m8->m4ed != 23);
}
}

namespace at_d56730 {
struct C_d56730 {
    void sub_0d567c0(unsigned);
    void f_d56730();
    char _0[0x1b8c];
    unsigned char m1b8c;
};
void C_d56730::f_d56730() {
    if ((unsigned long)m1b8c >> 1 & 1) {
        return;
    }
    sub_0d567c0(0);
    sub_0d567c0(1);
    sub_0d567c0(2);
    sub_0d567c0(3);
    sub_0d567c0(4);
    sub_0d567c0(5);
    sub_0d567c0(6);
    sub_0d567c0(7);
}
}

namespace at_d569c0 {
struct C_d569c0;
struct C_d569c0_1;
struct C_d569c0_2;
struct C_d569c0 {
    unsigned f_d569c0();
    void* m0;
};
struct C_d569c0_1 {
    char _0[0x4b8];
    C_d569c0_2* m4b8;
    Owner* m4c0;
};
struct C_d569c0_2 {
    unsigned sub_0fa9780(void*);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_d569c0::f_d569c0() {
    unsigned x0_2;
    C_d569c0_1* x19_1;
    Owner* x19_2;
    unsigned x20_2;
    C_d569c0_2* x21_2;
    bool x22_1;
    if (!m0) {
        goto Ld56a94;
    }
n1:;
    x19_1 = (C_d569c0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (!x19_2) {
        goto Ld56a18;
    }
n3:;
    x19_2->__add_shared();
    x19_2->__add_shared();
Ld56a18:;
    x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        goto Ld56ab8;
    }
Ld56a44:;
    if (!x22_1) {
        goto Ld56ad4;
    }
Ld56a48:;
    {
    auto c11_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_2 = x21_2->sub_0fa9780(m0);
    c11.on = false;
    }
    x20_2 = x0_2;
    if (!x19_2) {
        goto Ld56a74;
    }
Ld56a5c:;
    x19_2->__release_shared();
Ld56a74:;
    return x20_2 & 1;
Ld56a94:;
    x20_2 = 0;
    goto Ld56a74;
Ld56ab8:;
    x19_2->__release_shared();
    goto Ld56a44;
Ld56ad4:;
    x20_2 = 0;
    if (x19_2) {
        goto Ld56a5c;
    }
    goto Ld56a74;
}
}

namespace at_d57150 {
struct C_d57150_0;
struct C_d57150_1;
struct C_d57150_2;
struct C_d57150_3;
struct C_d57150_4;
struct C_d57150_0 {
    V4 m0;
};
struct C_d57150_1 {
    char _0[0x4b8];
    C_d57150_3* m4b8;
    C_d57150_2* m4c0;
};
struct C_d57150_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_d57150_3 {
    char _0[0x3e0];
    C_d57150_4* m3e0;
};
struct C_d57150_4 {
    C_d57150_0* sub_0fd3c10() noexcept;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
V4 f_d57150() noexcept {
    C_d57150_0* x0_2;
    C_d57150_1* x19_1;
    C_d57150_2* x19_2;
    C_d57150_3* x20_2;
    x19_1 = (C_d57150_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x20_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (!x19_2) {
        goto Ld5719c;
    }
n2:;
    ((Owner*)x19_2)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ld571b8;
    }
Ld5719c:;
    if (!x20_2) {
        goto Ld571d4;
    }
Ld571a0:;
    x0_2 = x20_2->m3e0->sub_0fd3c10();
Ld571a8:;
    return x0_2->m0;
Ld571b8:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (x20_2) {
        goto Ld571a0;
    }
Ld571d4:;
    x0_2 = (C_d57150_0*)(&nn::util::Vector3f::ConstantZero);
    goto Ld571a8;
}
}

namespace at_d57240 {
struct C_d57240 {
    void sub_0d54180(unsigned);
    void f_d57240() noexcept;
};
void C_d57240::f_d57240() noexcept {
    sub_0d54180(1);
}
}

namespace at_d58c80 {
struct C_d58c80_0;
struct C_d58c80_1;
struct C_d58c80_2;
struct C_d58c80_3;
struct C_d58c80_0 {
    void* m0;
};
struct C_d58c80_1 {
    char _0[0xc];
    unsigned char mc;
};
struct C_d58c80_2 {
    char _0[0x28];
    unsigned char m28;
};
struct C_d58c80_3 {
    char _0[0x4ed];
    unsigned char m4ed;
    char _4ee[0x12c2];
    C_d58c80_1* m17b0;
    char _17b8[0x10];
    void* m17c8;
    Owner* m17d0;
    char _17d8[0x28];
    unsigned char m1800;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d58c80_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void f_d58c80(C_d58c80_3* x0) noexcept {
    C_d58c80_0* x0_3;
    unsigned long x8_1;
    Owner* x8_7;
    C_d58c80_1* x9_2;
    unsigned long x9_3;
    x8_1 = x0->m4ed;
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
    if ((*(C_d58c80_2**)((char*)((char*)x0 + (x8_1 << 3)) + 4928))->m28 != 11 || x0->m1800 == 0) {
        return;
    }
    x9_2 = x0->m17b0;
    if (x9_2) {
        x9_3 = x9_2->mc;
        if ((unsigned)x9_3 > 13 || (1 << (unsigned)x9_3 & 8576) == 0) {
            return;
        }
        x0->m1800 = 0;
        x8_7 = x0->m17d0;
        x0->m17c8 = nullptr;
        x0->m17d0 = nullptr;
        if (!x8_7) {
            return;
        }
        x8_7->__release_weak();
        return;
    }
}
}

namespace at_d58f80 {
struct C_d58f80;
struct C_d58f80_1;
struct C_d58f80_2;
struct C_d58f80_3;
struct C_d58f80 {
    unsigned f_d58f80() noexcept;
    char _0[0x80];
    C_d58f80_2* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0x68];
    C_d58f80_3* m2d8;
};
struct C_d58f80_1 {
    V4 m0;
};
struct C_d58f80_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_d58f80_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d58f80_3 {
    char _0[0x288];
    unsigned char m288;
};
extern C_d58f80_1 data_1cc6e10;
unsigned C_d58f80::f_d58f80() noexcept {
    unsigned x0_1;
    C_d58f80_1* x8_2;
    C_d58f80_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m260, x8_2->m0);
    V4 q0_3 = vMul(q0_2, q0_2);
    V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
    V4 q0_5 = vPair2(q0_4, q0_4);
    if (!(vGet(q0_5, 0) <= 1.1920928955078125e-07f) || !(vGet(q0_5, 0) >= -1.1920928955078125e-07f)) {
        x0_1 = m2d8->m288 != 0;
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

namespace at_d591b0 {
struct C_d591b0;
struct C_d591b0_1;
struct C_d591b0_2;
struct C_d591b0 {
    void f_d591b0() noexcept;
    char _0[0xa0];
    C_d591b0_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_d591b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_d591b0_2 {
    char _0[0x30];
    C_d591b0_1* m30;
};
void C_d591b0::f_d591b0() noexcept {
    if ((int)mb8 >= 7) {
        C_d591b0_1* x0_1 = ma0->m30;
        if (x0_1) {
            x0_1->v6(0);
        }
    }
}
}

namespace at_d59b00 {
struct C_d59b00_0;
struct C_d59b00_4;
struct C_d59b00_1;
struct C_d59b00_2;
struct C_d59b00_3;
struct C_d59b00_0 {
    void* m0;
};
struct C_d59b00_4 {
};
struct C_d59b00_1 {
    char _0[0x1ef8];
    C_d59b00_4 m1ef8;
    char _1ef9[0x1f];
    unsigned long m1f18;
    void* m1f20;
    Owner* m1f28;
};
struct C_d59b00_2 {
    void* m0;
    unsigned long m8;
};
struct C_d59b00_3 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_d59b00_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_d59b00(C_d59b00_1* x0, C_d59b00_2* x1, C_d59b00_3* x2) {
    Owner* x0_2;
    C_d59b00_0* x0_4;
    unsigned long x2_1;
    unsigned long x8_2;
    Owner* x8_4;
    void* x9_2;
    x2_1 = x1->m8;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0->m1f18 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(&x0->m1ef8, x1->m0, x2_1);
        x8_2 = x0->m1f18;
    } else {
        x8_2 = 0;
    }
    *(unsigned char*)((char*)((char*)x0 + x8_2) + 7928) = 0;
    x9_2 = x2->m0;
    x8_4 = x2->m8;
    if (x8_4) {
        x8_4->__add_weak();
    }
    x0_2 = x0->m1f28;
    x0->m1f20 = x9_2;
    x0->m1f28 = x8_4;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_d59bf0 {
struct C_d59bf0_0;
struct C_d59bf0_1;
struct C_d59bf0_2;
struct C_d59bf0_3;
struct C_d59bf0_4;
struct C_d59bf0_0 {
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
    virtual void v18(void*);
    virtual void v19();
    virtual unsigned long v20(unsigned);
};
struct C_d59bf0_1 {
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
    virtual bool v17();
};
struct C_d59bf0_2 {
    void* m0;
};
struct C_d59bf0_3 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_d59bf0_4 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x22c];
    C_d59bf0_0* m2d8;
    char _2e0[0x20d];
    unsigned char m4ed;
    char _4ee[0x169e];
    unsigned m1b8c;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d59bf0_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void f_d59bf0(C_d59bf0_4* x0) {
    C_d59bf0_0* x0_1;
    unsigned long x0_2;
    C_d59bf0_1* x0_3;
    bool x0_4;
    C_d59bf0_0* x0_5;
    C_d59bf0_2* x0_7;
    unsigned x8_10;
    unsigned long x8_3;
    unsigned x8_9;
    unsigned x9_3;
    C_d59bf0_3 fr0;
    x0_1 = x0->m2d8;
    x0_2 = x0_1->v20(0);
    x8_3 = x0->m4ed;
    if (x8_3 >= 64) {
        x0_7 = lib___cxa_allocate_exception(16);
        {
        auto c4_ = [&]() INLINE {
            lib___cxa_free_exception(x0_7);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_7, &data_16e02e0);
        c4.on = false;
        }
        x0_7->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_7, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x0_3 = *(C_d59bf0_1**)((char*)((char*)x0 + (x8_3 << 3)) + 4928);
    x0_4 = x0_3->v17();
    x8_9 = (x0_4 != 0 ? 0xd1773dc6 : 0xd1f73dc6);
    if (x8_9 != (unsigned)x0_2) {
        x0_5 = x0->m2d8;
        if (x0_5) {
            x9_3 = x0->ma8;
            fr0.m0 = x8_9;
            fr0.m4 = x9_3;
            fr0.m8 = nullptr;
            x0_5->v18(&fr0);
        }
    }
    x8_10 = x0->m1b8c;
    x0->m1b8c = (x0_4 == 0 ? x8_10 & 0xfffbffff : x8_10 | 262144);
}
}

namespace at_d59d10 {
struct C_d59d10_0;
struct C_d59d10_1;
struct C_d59d10_2;
struct C_d59d10_3;
struct C_d59d10_0 {
    void* m0;
};
struct C_d59d10_1 {
    char _0[0x140];
    void* m140;
};
struct C_d59d10_2 {
    char _0[0x28];
    unsigned char m28;
    char _29[0x78];
    unsigned char ma1;
};
struct C_d59d10_3 {
    unsigned sub_0d580e0(unsigned);
    char _0[0x80];
    C_d59d10_1* m80;
    Owner* m88;
    char _90[0x45d];
    unsigned char m4ed;
};
unsigned sub_0d580e0(void*, unsigned);
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d59d10_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned f_d59d10(C_d59d10_3* x0) noexcept {
    unsigned x0_2;
    C_d59d10_0* x0_6;
    Owner* x20_1;
    bool x21_1;
    C_d59d10_1* x8_1;
    unsigned long x8_4;
    C_d59d10_2* x8_6;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_6);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (sub_0d580e0(x0, 1) >> 0 & 1) {
        goto Ld59db8;
    }
n1:;
    x8_1 = x0->m80;
    x20_1 = x0->m88;
    if (!x20_1) {
        goto Ld59d4c;
    }
n2:;
    x20_1->__add_shared();
Ld59d4c:;
    x21_1 = x8_1 && x8_1->m140;
    if (x20_1) {
        goto Ld59dc0;
    }
Ld59d78:;
    if (x21_1) {
        goto Ld59db8;
    }
Ld59d7c:;
    x8_4 = x0->m4ed;
    if (x8_4 < 64) {
        goto n6;
    }
Ld59dec:;
    x0_6 = lib___cxa_allocate_exception(16);
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16e02e0);
    cw.on = false;
    x0_6->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_6, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    __builtin_unreachable();
n6:;
    x8_6 = *(C_d59d10_2**)((char*)((char*)x0 + (x8_4 << 3)) + 4928);
    if (x8_6->m28 == 22 && x8_6->ma1 != 0) {
        goto Ld59db8;
    }
Ld59d9c:;
    x0_2 = 1;
Ld59da0:;
    return x0_2;
Ld59db8:;
    x0_2 = 0;
    goto Ld59da0;
Ld59dc0:;
    x20_1->__release_shared();
    goto Ld59d78;
}
}

namespace at_d5ad50 {
struct C_d5ad50;
struct C_d5ad50_1;
struct C_d5ad50_2;
struct C_d5ad50_3;
struct C_d5ad50_4;
struct C_d5ad50_5;
struct C_d5ad50_6;
struct C_d5ad50_7;
struct C_d5ad50 {
    void f_d5ad50();
    char _0[0x2b8];
    C_d5ad50_3* m2b8;
    char _2c0[0x8];
    C_d5ad50_6* m2c8;
    char _2d0[0x8];
    C_d5ad50_4* m2d8;
    char _2e0[0x190];
    float m470;
    char _474[0x4];
    C_d5ad50_5* m478;
    char _480[0x8];
    unsigned m488;
    unsigned m48c;
    unsigned m490;
};
struct C_d5ad50_1 {
    void* m0;
    unsigned long m8;
};
struct C_d5ad50_2 {
    void* m0;
    unsigned long m8;
};
struct C_d5ad50_3 {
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
    virtual void v21(unsigned);
};
struct C_d5ad50_4 {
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
    virtual void v21(unsigned);
};
struct C_d5ad50_5 {
    char _0[0xc];
    unsigned mc;
    char _10[0x4];
    unsigned m14;
};
struct C_d5ad50_6 {
    char _0[0x58];
    C_d5ad50_7* m58;
};
struct C_d5ad50_7 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16ea590;
void C_d5ad50::f_d5ad50() {
    C_d5ad50_1 fr10;
    C_d5ad50_2 fr0;
    C_d5ad50_3* x0_1 = m2b8;
    if (x0_1) {
        x0_1->v21(1);
    }
    C_d5ad50_4* x0_2 = m2d8;
    if (x0_2) {
        x0_2->v21(1);
    }
    m470 = 2.0f;
    C_d5ad50_5* x8_6 = m478;
    m490 = 0;
    m488 = x8_6->mc;
    m48c = x8_6->m14;
    C_d5ad50_6* x19_2 = m2c8;
    if (x19_2) {
        fr0.m0 = &data_16ea590;
        fr0.m8 = 9;
        C_d5ad50_7* x0_3 = x19_2->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_d5ad50_7* x0_4 = x19_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
            C_d5ad50_7* x0_5 = x19_2->m58;
            if (x0_5) {
                x0_5->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
    }
}
}

namespace at_d5b740 {
struct C_d5b740 {
    V4 f_d5b740();
    char _0[0x410];
    V4 m410;
    char _420[0x30];
    unsigned m450;
    char _454[0x1c];
    float m470;
    unsigned char m474;
};
V4 C_d5b740::f_d5b740() {
    V4 q0_5;
    V4 q0_6;
    float s1_89;
    unsigned x8_1;
    unsigned x8_2;
    x8_1 = m474;
    q0_5 = vLong(vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), m410), 3.0f);
    m410 = q0_5;
    if (x8_1 != 0) {
        x8_2 = m450;
        if (((int)(x8_2 - 0) < 0 ? -x8_2 : x8_2) >> 29 == 0) {
            s1_89 = 0.0f;
        } else {
Ld5b7bc:;
            s1_89 = 8.0f;
        }
    } else {
        goto Ld5b7bc;
    }
    q0_6 = vMix(q0_5, vOne(s1_89), 0, 4, 2, 3);
    m410 = q0_6;
    m470 = 2.0f;
    return q0_6;
}
}

namespace at_d5bce0 {
struct C_d5bce0;
struct C_d5bce0_1;
struct C_d5bce0_2;
struct C_d5bce0_3;
struct C_d5bce0_4;
struct C_d5bce0_5;
struct C_d5bce0_6;
struct C_d5bce0_7;
struct C_d5bce0_8;
struct C_d5bce0 {
    void sub_0d5be10();
    void f_d5bce0();
    char _0[0x2a8];
    C_d5bce0_3* m2a8;
    char _2b0[0x8];
    C_d5bce0_5* m2b8;
    char _2c0[0x8];
    C_d5bce0_7* m2c8;
    char _2d0[0x8];
    C_d5bce0_6* m2d8;
};
struct C_d5bce0_1 {
    void* m0;
    unsigned long m8;
};
struct C_d5bce0_2 {
    void* m0;
    unsigned long m8;
};
struct C_d5bce0_3 {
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
    virtual void v20(unsigned, unsigned);
    void sub_0fb6b70();
    char _8[0x38];
    unsigned m40;
    char _44[0xfc];
    C_d5bce0_4* m140;
};
struct C_d5bce0_4 {
    void sub_0fb8e20();
};
struct C_d5bce0_5 {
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
    virtual void v21(unsigned);
};
struct C_d5bce0_6 {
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
    virtual void v21(unsigned);
};
struct C_d5bce0_7 {
    char _0[0x58];
    C_d5bce0_8* m58;
};
struct C_d5bce0_8 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16ea590;
void C_d5bce0::f_d5bce0() {
    C_d5bce0_1 fr10;
    C_d5bce0_2 fr0;
    C_d5bce0_3* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_d5bce0_3* x0_2 = m2a8;
    x0_2->v20(0, 0);
    C_d5bce0_3* x20_1 = m2a8;
    C_d5bce0_4* x21_1 = x20_1->m140;
    if (x21_1) {
        x20_1->m140 = nullptr;
        x21_1->sub_0fb8e20();
        ::operator delete(x21_1);
        x20_1->sub_0fb6b70();
    }
    C_d5bce0_5* x0_3 = m2b8;
    if (x0_3) {
        x0_3->v21(0);
    }
    C_d5bce0_6* x0_4 = m2d8;
    if (x0_4) {
        x0_4->v21(0);
    }
    C_d5bce0_7* x8_9 = m2c8;
    if (x8_9) {
        fr0.m0 = &data_16ea590;
        fr0.m8 = 9;
        C_d5bce0_8* x0_5 = x8_9->m58;
        if (x0_5) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_5->sub_10d4ee0(&fr10, &fr0);
        }
    }
    sub_0d5be10();
}
}

namespace at_d5c6b0 {
struct C_d5c6b0 {
    void sub_0d5be10();
    void f_d5c6b0() noexcept;
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    void* m2d8;
    Owner* m2e0;
};
void C_d5c6b0::f_d5c6b0() noexcept {
    sub_0d5be10();
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
}
}

namespace at_d5d210 {
struct C_d5d210_3;
struct C_d5d210;
struct C_d5d210_1;
struct C_d5d210_2;
struct C_d5d210_3 {
    void sub_0d5d2e0();
};
struct C_d5d210 {
    void sub_0d5bce0();
    void f_d5d210();
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_d5d210_2* m2a8;
    char _2b0[0x60];
    C_d5d210_3 m310;
    char _311[0x11f];
    Wide m430;
    char _440[0x30];
    float m470;
    char _474[0x14];
    float m488;
    float m48c;
};
struct C_d5d210_1 {
    float m0;
};
struct C_d5d210_2 {
    char _0[0x40];
    unsigned m40;
};
extern C_d5d210_1 data_1cc6e88;
void C_d5d210::f_d5d210() {
    if ((m40 & 1073741847) != 23 || (m2a8->m40 & 1073741847) != 23) {
        return;
    }
    m310.sub_0d5d2e0();
    float s3_1 = data_1cc6e88.m0;
    float s0_2 = m470 - s3_1;
    float s1_2 = m488 - s3_1;
    float s2_2 = m48c - s3_1;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m470 = s0_3;
    m488 = (s1_2 < 0.0f ? 0.0f : s1_2);
    m48c = (s2_2 < 0.0f ? 0.0f : s2_2);
    put16(m430, *(Wide*)&nn::util::Vector3f::ConstantZero);
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    sub_0d5bce0();
}
}

namespace at_d5e2f0 {
struct C_d5e2f0_1;
struct C_d5e2f0_0;
struct C_d5e2f0_2;
struct C_d5e2f0_1 {
    V4 m0;
};
struct C_d5e2f0_0 {
    char _0[0x440];
    C_d5e2f0_1 m440;
};
struct C_d5e2f0_2 {
    C_d5e2f0_0* m0;
    Owner* m8;
};
void sub_025e750(void*, V4);
LOCAL V4 f_d5e2f0(C_d5e2f0_2* x0) {
    Owner* x19_1;
    C_d5e2f0_0* x20_2;
    C_d5e2f0_1* x8_2;
    Owner* x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x8_2 = (C_d5e2f0_1*)(&nn::util::Vector3f::ConstantUnitX);
    } else {
        x8_2 = &x20_2->m440;
    }
    V4 q0_1 = x8_2->m0;
    sub_025e750(x19_1, q0_1);
    return q0_1;
}
}

namespace at_d5eba0 {
struct C_d5eba0;
struct C_d5eba0_1;
struct C_d5eba0_2;
struct C_d5eba0_3;
struct C_d5eba0_4;
struct C_d5eba0 {
    void sub_0d5bce0() noexcept;
    void sub_0d5bf50() noexcept;
    void sub_0d5c0a0() noexcept;
    void f_d5eba0(unsigned p1, C_d5eba0_3* x2) noexcept;
};
struct C_d5eba0_1 {
    void* m0;
};
struct C_d5eba0_2 {
    C_d5eba0_4* m0;
    char _8[0x68];
};
struct C_d5eba0_3 {
    char _0[0x48];
    C_d5eba0_2 m48;
    char _b8[0x308];
    unsigned m3c0;
};
struct C_d5eba0_4 {
    char _0[0x7d];
    unsigned char m7d;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d5eba0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void C_d5eba0::f_d5eba0(unsigned p1, C_d5eba0_3* x2) noexcept {
    C_d5eba0_1* x0_5;
    C_d5eba0_2* x10_1;
    unsigned x8_1;
    unsigned x8_2;
    unsigned long x9_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = p1 & 255;
    if (x8_1 == 2) {
        goto Ld5ebc8;
    }
n1:;
    if (x8_1 == 1) {
        goto Ld5ec08;
    }
n2:;
    if (x8_1 != 0) {
        goto Ld5ebfc;
    }
Ld5ebc8:;
    x8_2 = x2->m3c0;
    if (x8_2 == 0) {
        goto Ld5ebfc;
    }
n4:;
    x9_1 = 0;
    x10_1 = &x2->m48;
Ld5ebd8:;
    if (x9_1 < 8) {
        goto n5;
    }
Ld5ec30:;
    x0_5 = lib___cxa_allocate_exception(16);
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e02e0);
    cw.on = false;
    x0_5->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_5, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    return;
n5:;
    if (!((unsigned long)x10_1->m0->m7d >> 0 & 1)) {
        goto Ld5ec18;
    }
n6:;
    x9_1 = x9_1 + 1;
    x10_1 = x10_1 + 1;
    if (x8_2 > (unsigned)x9_1) {
        goto Ld5ebd8;
    }
Ld5ebfc:;
    return;
Ld5ec08:;
    sub_0d5bf50();
    return;
Ld5ec18:;
    sub_0d5c0a0();
    sub_0d5bce0();
}
}

namespace at_d5ec90 {
struct C_d5ec90_5;
struct C_d5ec90;
struct C_d5ec90_1;
struct C_d5ec90_2;
struct C_d5ec90_3;
struct C_d5ec90_4;
struct C_d5ec90_5 {
    void sub_0d5c060(unsigned);
};
struct C_d5ec90 {
    void f_d5ec90(C_d5ec90_4* x1);
    char _0[0x2a8];
    C_d5ec90_1* m2a8;
    char _2b0[0x60];
    C_d5ec90_5 m310;
    char _311[0x11f];
    void* m430;
    void* m438;
    char _440[0x30];
    float m470;
};
struct C_d5ec90_1 {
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
    virtual void v20(unsigned, unsigned);
    void sub_0fb6b70();
    void sub_0fb83f0(void*, unsigned, void*);
    char _8[0x38];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    void* m88;
};
struct C_d5ec90_2 {
    void* m0;
    Owner* m8;
};
struct C_d5ec90_3 {
    unsigned char m0;
    char _1[0x7];
};
struct C_d5ec90_4 {
    void* m0;
    Owner* m8;
};
void C_d5ec90::f_d5ec90(C_d5ec90_4* x1) {
    C_d5ec90_1* x0_1;
    C_d5ec90_1* x0_2;
    C_d5ec90_1* x0_3;
    C_d5ec90_1* x0_4;
    Owner* x20_2;
    bool x8_1;
    C_d5ec90_2 fr10;
    C_d5ec90_3 fr8;
    x0_1 = m2a8;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m2a8;
    x0_2->v20(0, 1);
    x0_3 = m2a8;
    x20_2 = x1->m8;
    fr10.m0 = x1->m0;
    fr10.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    fr8.m0 = 3;
    {
    auto c3_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3->sub_0fb83f0(&fr10, 1, &fr8);
    c3.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_4 = m2a8;
    x0_4->m88 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0_4->m80 = *(void**)&nn::util::Vector3f::ConstantZero;
    x0_4->sub_0fb6b70();
    m310.sub_0d5c060(0);
    m470 = 2.0f;
    m438 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m430 = *(void**)&nn::util::Vector3f::ConstantZero;
}
}

}
// family 0x0d511f0 _ZN3per9at_d511f08f_d511f0EPvPNS0_10C_d511f0_2EPNS0_10C_d511f0_3E
// family 0x0d512c0 _ZN3per9at_d512c08f_d512c0EPvS1_PNS0_10C_d512c0_2E
// family 0x0d51390 _ZN3per9at_d513908f_d51390EPvS1_PNS0_10C_d51390_1E
// family 0x0d51450 _ZN3per9at_d514508f_d51450EPvS1_PNS0_10C_d51450_1E
// family 0x0d52150 _ZN3per9at_d521508f_d52150Em
// family 0x0d52be0 _ZN3per9at_d52be08f_d52be0EPvPNS0_10C_d52be0_3EPNS0_10C_d52be0_4E
// family 0x0d53020 _ZN3per9at_d530208f_d53020EPvS1_PNS0_10C_d53020_1E
// family 0x0d530f0 _ZN3per9at_d530f08f_d530f0EPvS1_PNS0_10C_d530f0_1E
// family 0x0d531c0 _ZN3per9at_d531c08f_d531c0EPvS1_PNS0_10C_d531c0_2E
// family 0x0d538e0 _ZN3per9at_d538e08C_d538e08f_d538e0Ev
// family 0x0d53b00 _ZN3per9at_d53b008C_d53b008f_d53b00Ev
// family 0x0d54f90 _ZN3per9at_d54f908C_d54f908f_d54f90Ev
// family 0x0d55860 _ZN3per9at_d558608C_d558608f_d55860Ev
// family 0x0d559a0 _ZN3per9at_d559a08C_d559a08f_d559a0Ev
// family 0x0d55be0 _ZN3per9at_d55be08C_d55be08f_d55be0Ev
// family 0x0d56730 _ZN3per9at_d567308C_d567308f_d56730Ev
// family 0x0d569c0 _ZN3per9at_d569c08C_d569c08f_d569c0Ev
// family 0x0d57150 _ZN3per9at_d571508f_d57150Ev
// family 0x0d57240 _ZN3per9at_d572408C_d572408f_d57240Ev
// family 0x0d58c80 _ZN3per9at_d58c808f_d58c80EPNS0_10C_d58c80_3E
// family 0x0d58f80 _ZN3per9at_d58f808C_d58f808f_d58f80Ev
// family 0x0d591b0 _ZN3per9at_d591b08C_d591b08f_d591b0Ev
// family 0x0d59b00 _ZN3per9at_d59b008f_d59b00EPNS0_10C_d59b00_1EPNS0_10C_d59b00_2EPNS0_10C_d59b00_3E
// family 0x0d59bf0 _ZN3per9at_d59bf08f_d59bf0EPNS0_10C_d59bf0_4E
// family 0x0d59d10 _ZN3per9at_d59d108f_d59d10EPNS0_10C_d59d10_3E
// family 0x0d5ad50 _ZN3per9at_d5ad508C_d5ad508f_d5ad50Ev
// family 0x0d5b740 _ZN3per9at_d5b7408C_d5b7408f_d5b740Ev
// family 0x0d5bce0 _ZN3per9at_d5bce08C_d5bce08f_d5bce0Ev
// family 0x0d5c6b0 _ZN3per9at_d5c6b08C_d5c6b08f_d5c6b0Ev
// family 0x0d5d210 _ZN3per9at_d5d2108C_d5d2108f_d5d210Ev
// family 0x0d5e2f0 _ZN3per9at_d5e2f08f_d5e2f0EPNS0_10C_d5e2f0_2E
// family 0x0d5eba0 _ZN3per9at_d5eba08C_d5eba08f_d5eba0EjPNS0_10C_d5eba0_3E
// family 0x0d5ec90 _ZN3per9at_d5ec908C_d5ec908f_d5ec90EPNS0_10C_d5ec90_4E
