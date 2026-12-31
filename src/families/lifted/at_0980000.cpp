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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_981290 {
struct C_981290;
struct C_981290_1;
struct C_981290_2;
struct C_981290 {
    void sub_001de40();
    void f_981290();
    char _0[0x2a8];
    void* m2a8;
    C_981290_1* m2b0;
    void* m2b8;
    C_981290_2* m2c0;
};
struct C_981290_1 {
    void sub_0981e50();
};
struct C_981290_2 {
    void sub_0923d10();
};
void sub_0923d10(void*);
void sub_0981e50(void*);
LOCAL void C_981290::f_981290() {
    m2a8 = nullptr;
    C_981290_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_0981e50();
    sub_0981e50(nullptr);
    C_981290_2* x0_3 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    x0_3->sub_0923d10();
    sub_0923d10(nullptr);
    sub_001de40();
}
}

namespace at_981d30 {
struct C_981d30;
struct C_981d30_1;
struct C_981d30_3;
struct C_981d30_2;
struct C_981d30 {
    C_981d30_1 f_981d30();
    char _0[0x8];
    C_981d30_2* m8;
};
struct C_981d30_1 {
    C_981d30_1() {}
    C_981d30_1(const C_981d30_1&);
    void* m0;
};
struct C_981d30_3 {
    void sub_0981d80();
};
struct C_981d30_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x28c];
    C_981d30_3 m2d0;
    char _2d1[0x123];
    unsigned char m3f4;
};
C_981d30_1 C_981d30::f_981d30() {
    C_981d30_1 result;
    C_981d30_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279 && x8_1->m3f4 != 0) {
        x8_1->m2d0.sub_0981d80();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_982220 {
struct C_982220;
struct C_982220_1;
struct C_982220 {
    void sub_09816e0(unsigned);
    void f_982220();
    char _0[0x3f0];
    float m3f0;
};
struct C_982220_1 {
    float m0;
};
extern C_982220_1 data_1cc6e88;
void C_982220::f_982220() {
    float s0_2 = data_1cc6e88.m0 + m3f0;
    m3f0 = s0_2;
    if (s0_2 > 1.5f) {
        sub_09816e0(1);
        return;
    }
}
}

namespace at_9830d0 {
struct C_9830d0 {
    void f_9830d0(bool p1, V4 q0);
    char _0[0x3e0];
    V4 m3e0;
};
void C_9830d0::f_9830d0(bool p1, V4 q0) {
    if (vGet(q0, 1) <= 0.5f) {
        m3e0 = vMix(vUnit((p1 ? vNeg(q0) : q0)), vOne(0.0f), 0, 4, 2, 3);
    }
}
}

namespace at_9834d0 {
struct C_9834d0;
struct C_9834d0_1;
struct C_9834d0_2;
struct C_9834d0 {
    void sub_0943e90(void*, void*, void*);
    void f_9834d0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
};
struct C_9834d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_9834d0_2 {
    void* m0;
    void* m8;
};
extern char data_16de252;
extern char data_1bdf1f0;
void C_9834d0::f_9834d0(void* x1) {
    C_9834d0_1 fr10;
    C_9834d0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16de252;
    fr10.m8 = 14;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bdf1f0;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
}
}

namespace at_9837d0 {
struct C_9837d0 {
    void sub_0946ae0();
    void f_9837d0();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
};
void C_9837d0::f_9837d0() {
    Owner* x20_1 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_1 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_0946ae0();
}
}

namespace at_986de0 {
struct C_986de0;
struct C_986de0_1;
struct C_986de0_2;
struct C_986de0_3;
struct C_986de0 {
    unsigned sub_0947c90();
    unsigned f_986de0();
};
struct C_986de0_1 {
    void sub_0989850();
};
struct C_986de0_2 {
    char _0[0x43];
    unsigned char m43;
};
struct C_986de0_3 {
    void sub_09892d0(void*);
    C_986de0_2* m0;
    C_986de0_1* m8;
};
unsigned C_986de0::f_986de0() {
    unsigned x19_1;
    C_986de0_1* x20_1;
    C_986de0_2* x8_1;
    C_986de0_3 fr0;
    if (!(sub_0947c90() >> 0 & 1)) {
        x19_1 = 0;
    } else {
        fr0.sub_09892d0(this);
        x8_1 = fr0.m0;
        x20_1 = fr0.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
        }
        if (x8_1) {
            x19_1 = x8_1->m43 >> 6 & 1;
            if (x20_1) {
L986e4c:;
                ((Owner*)x20_1)->__release_shared();
            }
        } else {
            x19_1 = 1;
            if (x20_1) {
                goto L986e4c;
            }
        }
        fr0.m8->sub_0989850();
    }
    return x19_1;
}
}

namespace at_986ea0 {
struct C_986ea0_0;
struct C_986ea0_1;
struct C_986ea0_2;
struct C_986ea0_3;
struct C_986ea0_8;
struct C_986ea0_9;
struct C_986ea0_4;
struct C_986ea0_5;
struct C_986ea0_6;
struct C_986ea0_7;
struct C_986ea0_0 {
    C_986ea0_0() {}
    C_986ea0_0(const C_986ea0_0&);
    C_986ea0_4* m0;
    Owner* m8;
};
struct C_986ea0_1 {
    void sub_016bc80(void*);
    void sub_016c000(void*);
    void* m0;
    char _8[0x18];
    C_986ea0_6* m20;
    char _28[0x8];
};
struct C_986ea0_2 {
    void* m0;
    char _8[0x18];
    C_986ea0_5* m20;
    char _28[0x8];
};
struct C_986ea0_3 {
    void* m0;
    char _8[0x18];
    C_986ea0_7* m20;
    char _28[0x8];
};
struct C_986ea0_8 {
};
struct C_986ea0_9 {
};
struct C_986ea0_4 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x3bc];
    C_986ea0_8 m400;
    char _401[0x2f];
    C_986ea0_9 m430;
};
struct C_986ea0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_986ea0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_986ea0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void sub_094f220();
void lib_placed_sub_094f220(void*, void*, void*) __asm__("placed:sub_094f220");
extern char data_1bdfb68;
extern char data_1bdfbb0;
C_986ea0_0 f_986ea0(void* x0, void* x1) {
    C_986ea0_0 result;
    C_986ea0_1 fr60;
    C_986ea0_2 fr30;
    C_986ea0_3 fr0;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long))sub_094f220)((unsigned long)x0, (unsigned long)x1));
    C_986ea0_4* x8_1 = result.m0;
    Owner* x20_1 = result.m8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        C_986ea0_4* x19_2 = result.m0;
        fr30.m0 = &data_1bdfb68;
        fr30.m20 = (C_986ea0_5*)&fr30;
        fr60.m20 = (C_986ea0_6*)&fr60;
        fr60.m0 = &data_1bdfb68;
        fr60.sub_016bc80(&x19_2->m400);
        C_986ea0_6* x0_2p = fr60.m20;
        if ((void*)&fr60 != (void*)x0_2p) {
            if (x0_2p) {
                x0_2p->v5();
            }
        } else {
            x0_2p->v4();
        }
        C_986ea0_5* x0_3p = fr30.m20;
        if ((void*)&fr30 != (void*)x0_3p) {
            if (x0_3p) {
                x0_3p->v5();
            }
        } else {
            x0_3p->v4();
        }
        fr0.m0 = &data_1bdfbb0;
        fr0.m20 = (C_986ea0_7*)&fr0;
        fr60.m20 = (C_986ea0_6*)&fr60;
        fr60.m0 = &data_1bdfbb0;
        fr60.sub_016c000(&x19_2->m430);
        C_986ea0_6* x0_5p = fr60.m20;
        if ((void*)&fr60 != (void*)x0_5p) {
            if (x0_5p) {
                x0_5p->v5();
            }
        } else {
            x0_5p->v4();
        }
        C_986ea0_7* x0_6p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_6p) {
            if (x0_6p) {
                x0_6p->v5();
            }
        } else {
            x0_6p->v4();
        }
    }
    return result;
}
}

namespace at_987cf0 {
struct C_987cf0_0 {
    unsigned sub_0ce81a0();
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
unsigned f_987cf0() {
    return (unsigned long)(((C_987cf0_0*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->sub_0ce81a0() & 1);
}
}

namespace at_988600 {
struct C_988600_0;
struct C_988600_1;
struct C_988600_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988600_1* m20;
    char _28[0x8];
};
struct C_988600_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be0150;
void* f_988600(void* x0) {
    C_988600_0 fr0;
    fr0.m0 = &data_1be0150;
    fr0.m20 = (C_988600_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988600_1* x0_2p = fr0.m20;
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

namespace at_988670 {
struct C_988670_0;
struct C_988670_1;
struct C_988670_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988670_1* m20;
    char _28[0x8];
};
struct C_988670_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be0108;
void* f_988670(void* x0) {
    C_988670_0 fr0;
    fr0.m0 = &data_1be0108;
    fr0.m20 = (C_988670_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988670_1* x0_2p = fr0.m20;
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

namespace at_9886e0 {
struct C_9886e0_0;
struct C_9886e0_1;
struct C_9886e0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_9886e0_1* m20;
    char _28[0x8];
};
struct C_9886e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be00c0;
void* f_9886e0(void* x0) {
    C_9886e0_0 fr0;
    fr0.m0 = &data_1be00c0;
    fr0.m20 = (C_9886e0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_9886e0_1* x0_2p = fr0.m20;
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

namespace at_988750 {
struct C_988750_0;
struct C_988750_1;
struct C_988750_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988750_1* m20;
    char _28[0x8];
};
struct C_988750_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be0078;
void* f_988750(void* x0) {
    C_988750_0 fr0;
    fr0.m0 = &data_1be0078;
    fr0.m20 = (C_988750_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988750_1* x0_2p = fr0.m20;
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

namespace at_9887c0 {
struct C_9887c0_0;
struct C_9887c0_1;
struct C_9887c0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_9887c0_1* m20;
    char _28[0x8];
};
struct C_9887c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1be0030;
void* f_9887c0(void* x0) {
    C_9887c0_0 fr0;
    fr0.m0 = &data_1be0030;
    fr0.m20 = (C_9887c0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_9887c0_1* x0_2p = fr0.m20;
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

namespace at_988830 {
struct C_988830_0;
struct C_988830_1;
struct C_988830_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988830_1* m20;
    char _28[0x8];
};
struct C_988830_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bdffe8;
void* f_988830(void* x0) {
    C_988830_0 fr0;
    fr0.m0 = &data_1bdffe8;
    fr0.m20 = (C_988830_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988830_1* x0_2p = fr0.m20;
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

namespace at_9888a0 {
struct C_9888a0_0;
struct C_9888a0_1;
struct C_9888a0_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_9888a0_1* m20;
    char _28[0x8];
};
struct C_9888a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bdffa0;
void* f_9888a0(void* x0) {
    C_9888a0_0 fr0;
    fr0.m0 = &data_1bdffa0;
    fr0.m20 = (C_9888a0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_9888a0_1* x0_2p = fr0.m20;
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

namespace at_988910 {
struct C_988910_0;
struct C_988910_1;
struct C_988910_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988910_1* m20;
    char _28[0x8];
};
struct C_988910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bdff58;
void* f_988910(void* x0) {
    C_988910_0 fr0;
    fr0.m0 = &data_1bdff58;
    fr0.m20 = (C_988910_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988910_1* x0_2p = fr0.m20;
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

namespace at_988980 {
struct C_988980_0;
struct C_988980_1;
struct C_988980_0 {
    void sub_0108f90(void*);
    void* m0;
    char _8[0x18];
    C_988980_1* m20;
    char _28[0x8];
};
struct C_988980_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bdff10;
void* f_988980(void* x0) {
    C_988980_0 fr0;
    fr0.m0 = &data_1bdff10;
    fr0.m20 = (C_988980_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_988980_1* x0_2p = fr0.m20;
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

namespace at_988a60 {
struct C_988a60_0 {
    C_988a60_0() {}
    C_988a60_0(const C_988a60_0&);
    void* m0;
    void* m8;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void sub_0ce8450();
extern Single<6432>* data_1cb9fb8;
C_988a60_0 f_988a60() {
    C_988a60_0 result;
    (void*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    sub_0ce8450();
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_9898b0 {
struct C_9898b0;
struct C_9898b0_1;
struct C_9898b0_2;
struct C_9898b0 {
    void sub_0989b70(void*);
    void f_9898b0(C_9898b0_2* x1);
};
struct C_9898b0_1 {
    void* m0;
    Owner* m8;
};
struct C_9898b0_2 {
    char _0[0x48];
    void* m48;
    Owner* m50;
};
void C_9898b0::f_9898b0(C_9898b0_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x19_1;
    void* x8_1;
    C_9898b0_1 fr0;
    x0_1 = x1->m50;
    if (!x0_1) {
        goto L989940;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L989944;
    }
n2:;
    x8_1 = x1->m48;
L9898e4:;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0989b70(&fr0);
    c4.on = false;
    }
    if (x19_1) {
        goto L989924;
    }
L989910:;
    return;
L989924:;
    x19_1->__release_shared();
    goto L989910;
L989940:;
    x19_1 = nullptr;
L989944:;
    x8_1 = nullptr;
    goto L9898e4;
}
}

namespace at_989990 {
struct C_989990;
struct C_989990_1;
struct C_989990_2;
struct C_989990_3;
struct C_989990_4;
struct C_989990_5;
struct C_989990_6;
struct C_989990 {
    void sub_0989b70(void*);
    void f_989990(void* x1, C_989990_6* x2);
};
struct C_989990_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_989990_2 {
    void sub_0989850() noexcept;
};
struct C_989990_3 {
    void sub_09898b0(void*);
    void* m0;
    C_989990_2* m8;
};
struct C_989990_4 {
    void sub_0fb49f0(void*, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_989990_5 {
    void* m0;
    void* m8;
    C_989990_2* m10;
    char _18[0x8];
    C_989990_1* m20;
    char _28[0x8];
};
struct C_989990_6 {
    void* m0;
};
void sub_0989850(void*) noexcept;
extern char data_1be0198;
void C_989990::f_989990(void* x1, C_989990_6* x2) {
    C_989990_1* x0_3p;
    Owner* x19_2;
    void* x1_1;
    void* x8_1;
    C_989990_2* x9_1;
    C_989990_3 fr40;
    C_989990_4 fr30;
    C_989990_5 fr0;
    fr40.sub_09898b0(x1);
    x1_1 = x2->m0;
    x8_1 = fr40.m0;
    x9_1 = fr40.m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    fr0.m0 = &data_1be0198;
    fr0.m10 = x9_1;
    fr0.m8 = x8_1;
    fr0.m20 = (C_989990_1*)&fr0;
    {
    auto c10_ = [&]() INLINE {
        C_989990_1* x0_13e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_13e) {
            x0_13e->v4();
        } else {
            if (x0_13e) {
                x0_13e->v5();
            }
        }
        sub_0989850(nullptr);
        fr40.m8->sub_0989850();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr30.sub_0fb49f0(x1_1, &fr0);
    c10.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    sub_0989850(nullptr);
    {
    auto c11_ = [&]() INLINE {
        Owner* x20_3e = fr30.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
        fr40.m8->sub_0989850();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0989b70(&fr30);
    c11.on = false;
    }
    x19_2 = fr30.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    fr40.m8->sub_0989850();
}
}

namespace at_989d80 {
struct C_989d80;
struct C_989d80_1;
struct C_989d80_2;
struct C_989d80_3;
struct C_989d80 {
    unsigned f_989d80(void* x1);
    C_989d80_2* m0;
};
struct C_989d80_1 {
    void sub_0989850();
};
struct C_989d80_2 {
    char _0[0x43];
    unsigned char m43;
};
struct C_989d80_3 {
    void sub_0989b70(void*);
    C_989d80_2* m0;
    C_989d80_1* m8;
};
unsigned C_989d80::f_989d80(void* x1) {
    C_989d80_1* x19_1;
    unsigned x20_2;
    C_989d80_2* x8_1;
    C_989d80_3 fr0;
    fr0.sub_0989b70(x1);
    x8_1 = fr0.m0;
    x19_1 = fr0.m8;
    if (!x19_1) {
        goto L989db8;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
L989db8:;
    if (!x8_1 || x8_1->m43 >> 6 & 1) {
        goto L989dd8;
    }
n3:;
    x20_2 = m0 != x8_1;
    if (x19_1) {
        goto L989de0;
    }
    goto L989df8;
L989dd8:;
    x20_2 = 0;
    if (!x19_1) {
        goto L989df8;
    }
L989de0:;
    ((Owner*)x19_1)->__release_shared();
L989df8:;
    fr0.m8->sub_0989850();
    return x20_2;
}
}

namespace at_98a270 {
struct C_98a270;
struct C_98a270_5;
struct C_98a270_1;
struct C_98a270_2;
struct C_98a270_3;
struct C_98a270_4;
struct C_98a270 {
    void f_98a270();
    char _0[0x8];
    C_98a270_1* m8;
};
struct C_98a270_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_98a270_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    char _8[0x10];
    C_98a270_2* m18;
    char _20[0x18];
    C_98a270_3* m38;
    char _40[0x18];
    C_98a270_4* m58;
    char _60[0x18];
    C_98a270_5 m78;
};
struct C_98a270_2 {
    char _0[0x78];
    unsigned m78;
};
struct C_98a270_3 {
    char _0[0x78];
    unsigned m78;
};
struct C_98a270_4 {
    char _0[0x78];
    unsigned m78;
};
void C_98a270::f_98a270() {
    C_98a270_1* x19_1 = m8;
    if (!(x19_1->v3() >> 0 & 1)) {
        C_98a270_2* x8_3 = x19_1->m18;
        if (!x8_3 || __atomic_load_n(&x8_3->m78, __ATOMIC_ACQUIRE) == 0) {
            C_98a270_3* x8_6 = x19_1->m38;
            if (!x8_6 || __atomic_load_n(&x8_6->m78, __ATOMIC_ACQUIRE) == 0) {
                C_98a270_4* x8_9 = x19_1->m58;
                if (!x8_9 || __atomic_load_n(&x8_9->m78, __ATOMIC_ACQUIRE) == 0) {
                    itself(x19_1->m78).v6();
                    return;
                }
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_98a8a0 {
struct C_98a8a0;
struct C_98a8a0_1;
struct C_98a8a0 {
    void f_98a8a0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
    char _38[0x8];
    Owner* m40;
    char _48[0x8];
    Owner* m50;
    char _58[0x8];
    Owner* m60;
    char _68[0x8];
    Owner* m70;
    void* m78;
    void* m80;
    void* m88;
    char _90[0x8];
    C_98a8a0_1* m98;
    char _a0[0x10];
    std::__1::recursive_mutex mb0;
};
struct C_98a8a0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1be0320;
void C_98a8a0::f_98a8a0() {
    m0 = &data_1be0320;
    m78 = &data_1b59608;
    mb0.~recursive_mutex();
    m98->sub_00b0b60();
    Owner* x20_1 = m70;
    m78 = &data_1b59650;
    m80 = &data_1b59698;
    m88 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m60;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m50;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m40;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m30;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m20;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_98aad0 {
struct C_98aad0 {
    unsigned long f_98aad0();
    char _0[0xa8];
    unsigned ma8;
};
unsigned long C_98aad0::f_98aad0() {
    return (unsigned long)(__atomic_load_n(&ma8, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_98abb0 {
struct C_98abb0_0;
struct C_98abb0_1;
struct C_98abb0_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_98abb0_1 {
    C_98abb0_0* m0;
};
extern C_98abb0_1 data_1cb8360;
void f_98abb0() {
    C_98abb0_0* x19_1 = data_1cb8360.m0;
    data_1cb8360.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x19_1->m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_98b930 {
struct C_98b930;
struct C_98b930_1;
struct C_98b930 {
    void sub_001de40();
    void f_98b930();
    char _0[0x2a8];
    void* m2a8;
    C_98b930_1* m2b0;
};
struct C_98b930_1 {
    void sub_098bd10();
};
void sub_098bd10(void*);
LOCAL void C_98b930::f_98b930() {
    m2a8 = nullptr;
    C_98b930_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_098bd10();
    sub_098bd10(nullptr);
    sub_001de40();
}
}

namespace at_98c580 {
struct C_98c580;
struct C_98c580_1;
struct C_98c580_2;
struct C_98c580 {
    void sub_0943e90(void*, void*, void*);
    void f_98c580(void* x1);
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
};
struct C_98c580_1 {
    void* m0;
    unsigned long m8;
};
struct C_98c580_2 {
    void* m0;
    void* m8;
};
extern char data_16c9c6d;
extern char data_1be0540;
void C_98c580::f_98c580(void* x1) {
    C_98c580_1 fr10;
    C_98c580_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c9c6d;
    fr10.m8 = 10;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be0540;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = nullptr;
    m318 = nullptr;
}
}

namespace at_98c8f0 {
struct C_98c8f0 {
    void sub_0946ae0();
    void f_98c8f0();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
};
void C_98c8f0::f_98c8f0() {
    Owner* x20_1 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_98cdc0 {
struct C_98cdc0_0 {
    void sub_098cdd0(void*);
    C_98cdc0_0() {}
    C_98cdc0_0(const C_98cdc0_0&);
};
C_98cdc0_0 f_98cdc0(void* x0) {
    C_98cdc0_0 result;
    result.sub_098cdd0(x0);
    return result;
}
}

namespace at_98deb0 {
struct C_98deb0;
struct C_98deb0_1;
struct C_98deb0_2;
struct C_98deb0 {
    void f_98deb0(C_98deb0_2* x1);
    char _0[0x20];
    C_98deb0_1* m20;
};
struct C_98deb0_1 {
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
struct C_98deb0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1be0928;
void C_98deb0::f_98deb0(C_98deb0_2* x1) {
    m20 = nullptr;
    C_98deb0_1* x0_2 = (C_98deb0_1*)::operator new(72);
    x0_2->m0 = &data_1be0928;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_98e3d0 {
struct C_98e3d0;
struct C_98e3d0_1;
struct C_98e3d0 {
    void f_98e3d0();
    char _0[0x10];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
    char _38[0x8];
    C_98e3d0_1* m40;
};
struct C_98e3d0_1 {
    void sub_098bd10();
};
void C_98e3d0::f_98e3d0() {
    m40->sub_098bd10();
    Owner* x20_1 = m30;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m20;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m10;
    if (x20_3) {
        x20_3->__release_shared();
    }
    ::operator delete(this);
}
}

namespace at_98e4d0 {
struct C_98e4d0_9;
struct C_98e4d0;
struct C_98e4d0_1;
struct C_98e4d0_2;
struct C_98e4d0_3;
struct C_98e4d0_4;
struct C_98e4d0_5;
struct C_98e4d0_6;
struct C_98e4d0_7;
struct C_98e4d0_8;
struct C_98e4d0_10;
struct C_98e4d0_9 {
};
struct C_98e4d0 {
    void f_98e4d0();
    char _0[0x20];
    C_98e4d0_9 m20;
    char _21[0xf];
    C_98e4d0_2* m30;
};
struct C_98e4d0_1 {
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
    virtual void* v33();
};
struct C_98e4d0_2 {
    char _0[0x2f0];
    C_98e4d0_1* m2f0;
    Owner* m2f8;
    C_98e4d0_1* m300;
    Owner* m308;
    C_98e4d0_1* m310;
    Owner* m318;
};
struct C_98e4d0_3 {
    void sub_0057d50(void*);
    void* m0;
    Owner* m8;
};
struct C_98e4d0_4 {
    void sub_09662e0(void*, void*, void*);
    void sub_1033cd0(void*, void*);
    C_98e4d0_1* m0;
    Owner* m8;
};
struct C_98e4d0_5 {
    void sub_098d430(void*);
    void* m0;
    C_98e4d0_10* m8;
};
struct C_98e4d0_6 {
    void* m0;
    unsigned long m8;
};
struct C_98e4d0_7 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_98e4d0_8 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_98e4d0_10 {
    void sub_098b2d0() noexcept;
};
extern char data_16c0c31;
extern char data_16d4077;
extern char data_16d91da;
void C_98e4d0::f_98e4d0() {
    C_98e4d0_1* x0_10;
    C_98e4d0_1* x0_6;
    Owner* x10_1;
    Owner* x10_2;
    Owner* x10_4;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    Owner* x19_5;
    void* x1_3;
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    C_98e4d0_2* x8_14;
    C_98e4d0_2* x8_5;
    C_98e4d0_2* x8_9;
    C_98e4d0_1* x9_1;
    C_98e4d0_1* x9_2;
    C_98e4d0_1* x9_4;
    C_98e4d0_3 fr60;
    C_98e4d0_4 fr50;
    C_98e4d0_5 fr40;
    C_98e4d0_6 fr30;
    C_98e4d0_7 fr18;
    C_98e4d0_8 fr0;
    fr60.sub_0057d50(this);
    if (fr60.m0) {
        {
        auto c01_ = [&]() INLINE {
            Owner* x20_6e = fr60.m8;
            if (x20_6e) {
                x20_6e->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        fr40.sub_098d430(m30);
        x1_3 = fr40.m0;
        fr30.m0 = &data_16d91da;
        fr30.m8 = 20;
        {
        auto c35_ = [&]() INLINE {
            fr40.m8->sub_098b2d0();
        };
        Guard<decltype(c35_)> c35{c35_, true};
        fr50.sub_09662e0(x1_3, &fr30, &m20);
        c35.on = false;
        }
        x8_5 = m30;
        x9_1 = fr50.m0;
        x10_1 = fr50.m8;
        fr50.m0 = nullptr;
        fr50.m8 = nullptr;
        x20_1 = x8_5->m2f8;
        x8_5->m2f0 = x9_1;
        x8_5->m2f8 = x10_1;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x20_2 = fr50.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        fr40.m8->sub_098b2d0();
        {
        auto c36_ = [&]() INLINE {
        };
        Guard<decltype(c36_)> c36{c36_, true};
        fr18.sub_1046550(fr60.m0, &data_16d4077);
        c36.on = false;
        }
        x0_6 = m30->m2f0;
        {
        auto c37_ = [&]() INLINE {
            Owner* x20_7e = fr18.m8;
            if (x20_7e) {
                x20_7e->__release_shared();
            }
        };
        Guard<decltype(c37_)> c37{c37_, true};
        fr50.sub_1033cd0(&fr18, x0_6->v33());
        c37.on = false;
        }
        x8_9 = m30;
        x9_2 = fr50.m0;
        x10_2 = fr50.m8;
        fr50.m0 = nullptr;
        fr50.m8 = nullptr;
        x20_3 = x8_9->m308;
        x8_9->m300 = x9_2;
        x8_9->m308 = x10_2;
        if (x20_3) {
            x20_3->__release_shared();
        }
        x20_4 = fr50.m8;
        if (x20_4) {
            x20_4->__release_shared();
        }
        x20_5 = fr18.m8;
        if (x20_5) {
            x20_5->__release_shared();
        }
        {
        auto c38_ = [&]() INLINE {
        };
        Guard<decltype(c38_)> c38{c38_, true};
        fr0.sub_1046550(fr60.m0, &data_16c0c31);
        c38.on = false;
        }
        x0_10 = m30->m2f0;
        {
        auto c39_ = [&]() INLINE {
            Owner* x20_7e = fr0.m8;
            if (x20_7e) {
                x20_7e->__release_shared();
            }
        };
        Guard<decltype(c39_)> c39{c39_, true};
        fr50.sub_1033cd0(&fr0, x0_10->v33());
        c39.on = false;
        }
        c01.on = false;
        }
        x8_14 = m30;
        x9_4 = fr50.m0;
        x10_4 = fr50.m8;
        fr50.m0 = nullptr;
        fr50.m8 = nullptr;
        x19_2 = x8_14->m318;
        x8_14->m310 = x9_4;
        x8_14->m318 = x10_4;
        if (x19_2) {
            x19_2->__release_shared();
        }
        x19_3 = fr50.m8;
        if (x19_3) {
            x19_3->__release_shared();
        }
        x19_4 = fr0.m8;
        if (x19_4) {
            x19_4->__release_shared();
        }
    }
    x19_5 = fr60.m8;
    if (x19_5) {
        x19_5->__release_shared();
    }
}
}

namespace at_98f580 {
struct C_98f580_0;
struct C_98f580_1;
struct C_98f580_2;
struct C_98f580_0 {
    void sub_07e6040(void*);
};
struct C_98f580_1 {
    void sub_098f740(void*);
    C_98f580_0* m0;
    Owner* m8;
};
struct C_98f580_2 {
    C_98f580_0* m0;
    Owner* m8;
};
void f_98f580(C_98f580_2* __restrict x0, void* x1, void* x2) {
    C_98f580_0* x20_1;
    Owner* x8_1;
    C_98f580_1 fr0;
    fr0.sub_098f740(x2);
    x20_1 = fr0.m0;
    {
    auto c2_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x20_1->sub_07e6040(x1);
    c2.on = false;
    }
    x8_1 = fr0.m8;
    x0->m0 = x20_1;
    x0->m8 = x8_1;
}
}

namespace at_98f6a0 {
struct C_98f6a0_0;
struct C_98f6a0_1;
struct C_98f6a0_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_98f6a0_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_98f6a0_0 data_1c971c0;
extern C_98f6a0_1 data_1cab1d8;
void f_98f6a0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(24);
}
}

namespace at_98fb80 {
struct C_98fb80_3;
struct C_98fb80;
struct C_98fb80_1;
struct C_98fb80_2;
struct C_98fb80_3 {
    void sub_07e57e0(void*);
};
struct C_98fb80 {
    void f_98fb80(void* x1);
    char _0[0x18];
    C_98fb80_3 m18;
};
struct C_98fb80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_98fb80_2 {
    void* m0;
    char _8[0x18];
    C_98fb80_1* m20;
    char _28[0x8];
};
extern char data_1be0ad8;
void C_98fb80::f_98fb80(void* x1) {
    C_98fb80_1* x0_3p;
    C_98fb80_2 fr0;
    m18.sub_07e57e0(x1);
    fr0.m0 = &data_1be0ad8;
    fr0.m20 = (C_98fb80_1*)&fr0;
    {
    auto c5_ = [&]() INLINE {
        C_98fb80_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    m18.sub_07e57e0(&fr0);
    c5.on = false;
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

}
// family 0x0981290 _ZN3per9at_9812908C_9812908f_981290Ev
// family 0x0981d30 _ZN3per9at_981d308C_981d308f_981d30Ev
// family 0x0982220 _ZN3per9at_9822208C_9822208f_982220Ev
// family 0x09830d0 _ZN3per9at_9830d08C_9830d08f_9830d0EbDv4_f
// family 0x09834d0 _ZN3per9at_9834d08C_9834d08f_9834d0EPv
// family 0x09837d0 _ZN3per9at_9837d08C_9837d08f_9837d0Ev
// family 0x0986de0 _ZN3per9at_986de08C_986de08f_986de0Ev
// family 0x0986ea0 _ZN3per9at_986ea08f_986ea0EPvS1_
// family 0x0987cf0 _ZN3per9at_987cf08f_987cf0Ev
// family 0x0988600 _ZN3per9at_9886008f_988600EPv
// family 0x0988670 _ZN3per9at_9886708f_988670EPv
// family 0x09886e0 _ZN3per9at_9886e08f_9886e0EPv
// family 0x0988750 _ZN3per9at_9887508f_988750EPv
// family 0x09887c0 _ZN3per9at_9887c08f_9887c0EPv
// family 0x0988830 _ZN3per9at_9888308f_988830EPv
// family 0x09888a0 _ZN3per9at_9888a08f_9888a0EPv
// family 0x0988910 _ZN3per9at_9889108f_988910EPv
// family 0x0988980 _ZN3per9at_9889808f_988980EPv
// family 0x0988a60 _ZN3per9at_988a608f_988a60Ev
// family 0x09898b0 _ZN3per9at_9898b08C_9898b08f_9898b0EPNS0_10C_9898b0_2E
// family 0x0989990 _ZN3per9at_9899908C_9899908f_989990EPvPNS0_10C_989990_6E
// family 0x0989d80 _ZN3per9at_989d808C_989d808f_989d80EPv
// family 0x098a270 _ZN3per9at_98a2708C_98a2708f_98a270Ev
// family 0x098a8a0 _ZN3per9at_98a8a08C_98a8a08f_98a8a0Ev
// family 0x098aad0 _ZN3per9at_98aad08C_98aad08f_98aad0Ev
// family 0x098abb0 _ZN3per9at_98abb08f_98abb0Ev
// family 0x098b930 _ZN3per9at_98b9308C_98b9308f_98b930Ev
// family 0x098c580 _ZN3per9at_98c5808C_98c5808f_98c580EPv
// family 0x098c8f0 _ZN3per9at_98c8f08C_98c8f08f_98c8f0Ev
// family 0x098cdc0 _ZN3per9at_98cdc08f_98cdc0EPv
// family 0x098deb0 _ZN3per9at_98deb08C_98deb08f_98deb0EPNS0_10C_98deb0_2E
// family 0x098e3d0 _ZN3per9at_98e3d08C_98e3d08f_98e3d0Ev
// family 0x098e4d0 _ZN3per9at_98e4d08C_98e4d08f_98e4d0Ev
// family 0x098f580 _ZN3per9at_98f5808f_98f580EPNS0_10C_98f580_2EPvS3_
// family 0x098f6a0 _ZN3per9at_98f6a08f_98f6a0Ev
// family 0x098fb80 _ZN3per9at_98fb808C_98fb808f_98fb80EPv
