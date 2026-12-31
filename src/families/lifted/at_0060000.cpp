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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_60090 {
struct C_60090;
struct C_60090_1;
struct C_60090 {
    C_60090_1 f_60090();
    char _0[0x8];
    void* m8;
};
struct C_60090_1 {
    void sub_00600a0(void*);
    C_60090_1() {}
    C_60090_1(const C_60090_1&);
};
C_60090_1 C_60090::f_60090() {
    C_60090_1 result;
    result.sub_00600a0(m8);
    return result;
}
}

namespace at_600a0 {
struct C_600a0_0;
struct C_600a0_2;
struct C_600a0_1;
struct C_600a0_0 {
    void* m0;
};
struct C_600a0_2 {
    void sub_00600f0();
};
struct C_600a0_1 {
    void sub_0060140();
    char _0[0x40];
    unsigned m40;
    char _44[0x29c];
    C_600a0_2 m2e0;
};
void f_600a0(C_600a0_0* __restrict x0, C_600a0_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->m2e0.sub_00600f0();
        x1->sub_0060140();
    }
    x0->m0 = nullptr;
}
}

namespace at_60910 {
struct C_60910;
struct C_60910_1;
struct C_60910_2;
struct C_60910_5;
struct C_60910_3;
struct C_60910_4;
struct C_60910 {
    void f_60910(C_60910_4* x1);
    void* m0;
    void* m8;
};
struct C_60910_1 {
    C_60910_3* sub_0035c30();
};
struct C_60910_2 {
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
    virtual void* v10(unsigned);
};
struct C_60910_5 {
};
struct C_60910_3 {
    unsigned char m0;
    C_60910_5 m1;
    char _2[0x6];
    void* m8;
    void* m10;
};
struct C_60910_4 {
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x17f];
    C_60910_2* m240;
};
void C_60910::f_60910(C_60910_4* x1) {
    C_60910_1* ad0 = (C_60910_1*)&x1->mbc;
    C_60910_2* x8_1 = x1->m240;
    if (x8_1) {
        unsigned x1_1 = x1->mbc;
        void* x0_3 = x8_1->v10(x1_1);
        m0 = x0_3;
        if (x0_3) {
            x0_3 = (void*)(__builtin_strlen((char*)x0_3));
        }
        m8 = x0_3;
    } else {
        if (x1->mc0 == 5) {
            C_60910_3* x0_4 = ad0->sub_0035c30();
            unsigned long x8_3 = x0_4->m0;
            void* x9_3 = x0_4->m10;
            unsigned t2 = (unsigned)x8_3;
            m0 = (void*)((t2 & 1) != 0 ? (char*)x9_3 : (char*)&x0_4->m1);
            auto v_18_ = x0_4->m8;
            m8 = (void*)((t2 & 1) == 0 ? (char*)(x8_3 >> 1) : (char*)v_18_);
        } else {
            m0 = nullptr;
            m8 = nullptr;
        }
    }
}
}

namespace at_615f0 {
struct C_615f0;
struct C_615f0_1;
struct C_615f0_2;
struct C_615f0 {
    void f_615f0(C_615f0_1* x1);
    char _0[0x8];
    C_615f0_2* m8;
};
struct C_615f0_1 {
    char _0[0x10];
    void* m10;
};
struct C_615f0_2 {
    void sub_0061600(void*);
};
void C_615f0::f_615f0(C_615f0_1* x1) {
    m8->sub_0061600(x1->m10);
}
}

namespace at_61600 {
struct C_61600;
struct C_61600_1;
struct C_61600 {
    void f_61600(void* x1);
    char _0[0x3f0];
    void* m3f0;
    Owner* m3f8;
};
struct C_61600_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_61600::f_61600(void* x1) {
    C_61600_1 fr0;
    fr0.sub_003ed00(x1);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        Owner* x0_2 = m3f8;
        m3f0 = nullptr;
        m3f8 = nullptr;
        if (x0_2) {
            x0_2->__release_weak();
        }
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_617a0 {
struct C_617a0;
struct C_617a0_1;
struct C_617a0 {
    void f_617a0(void* x1);
    char _0[0x3f0];
    void* m3f0;
    Owner* m3f8;
};
struct C_617a0_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_617a0::f_617a0(void* x1) {
    Owner* x0_2;
    Owner* x20_1;
    Owner* x20_2;
    void* x8_1;
    void* x8_4;
    C_617a0_1 fr0;
    fr0.sub_003ed00(x1);
    x8_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x20_2 = fr0.m8;
L61870:;
        if (x20_2) {
L61874:;
            x20_2->__release_shared();
        }
    } else {
        x8_4 = fr0.m0;
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__add_weak();
        }
        x0_2 = m3f8;
        m3f0 = x8_4;
        m3f8 = x20_2;
        if (x0_2) {
            x0_2->__release_weak();
            if (x20_2) {
                goto L61874;
            }
        } else {
            goto L61870;
        }
    }
}
}

namespace at_623c0 {
struct C_623c0_4;
struct C_623c0;
struct C_623c0_1;
struct C_623c0_2;
struct C_623c0_3;
struct C_623c0_5;
struct C_623c0_4 {
};
struct C_623c0 {
    void f_623c0();
    C_623c0_1* m0;
    C_623c0_4 m8;
    char _9[0x1f];
    C_623c0_5* m28;
};
struct C_623c0_1 {
    void sub_0fac040();
    char _0[0x2a8];
    void* m2a8;
    C_623c0_2* m2b0;
};
struct C_623c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_623c0_3 {
    void sub_003d9f0(void*);
    void* m0;
    C_623c0_2* m8;
};
struct C_623c0_5 {
    char _0[0x58];
    unsigned char m58;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_623c0::f_623c0() {
    C_623c0_1* x20_1;
    C_623c0_2* x21_1;
    C_623c0_2* x21_2;
    void* x8_1;
    C_623c0_2* x9_1;
    C_623c0_3 fr0;
    x20_1 = m0;
    fr0.sub_003d9f0(&m8);
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x21_1 = x20_1->m2b0;
    x20_1->m2a8 = x8_1;
    x20_1->m2b0 = x9_1;
    if (x21_1) {
        goto n4;
    }
    goto tail1;
L62408:;
    if (!x20_1->m2a8) {
        goto L624a0;
    }
L62410:;
    m28->m58 = 1;
L6241c:;
    return;
n4:;
    ((Owner*)x21_1)->__release_shared();
tail1:;
    x21_2 = fr0.m8;
    if (!x21_2 || __atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L62408;
    }
n6:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    if (x20_1->m2a8) {
        goto L62410;
    }
L624a0:;
    x20_1->sub_0fac040();
    goto L6241c;
}
}

namespace at_634d0 {
struct C_634d0;
struct C_634d0_1;
struct C_634d0_2;
struct C_634d0 {
    void sub_001de40() noexcept;
    void f_634d0() noexcept;
    char _0[0x2b8];
    void* m2b8;
    Owner* m2c0;
};
struct C_634d0_1 {
    char _0[0x4b8];
    C_634d0_2* m4b8;
    Owner* m4c0;
};
struct C_634d0_2 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_634d0::f_634d0() noexcept {
    C_634d0_1* x20_1 = (C_634d0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_634d0_2* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        x21_2->m1b8c = x21_2->m1b8c & 0xfff7ffff;
    }
    Owner* x0_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_001de40();
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_63a80 {
struct C_63a80_0;
struct C_63a80_1;
struct C_63a80_0 {
    char _0[0x3a0];
    V4 m3a0;
    unsigned long m3b0;
    unsigned m3b8;
    unsigned char m3bc;
};
struct C_63a80_1 {
    char _0[0xcc];
    float mcc;
    char _d0[0x1e8];
    C_63a80_0* m2b8;
    Owner* m2c0;
};
void sub_0063b60(void*);
LOCAL void f_63a80(C_63a80_1* x0) {
    Owner* x19_1;
    C_63a80_0* x21_1;
    Owner* x0_1 = x0->m2c0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m2b8;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        V4 q0_2 = vPut(vMake(0.0f, 0.0f, 0.0f, 0.0f), 2, x0->mcc);
        x21_1->m3b0 = 1048576000;
        x21_1->m3b8 = 2139095039;
        x21_1->m3bc = 1;
        x21_1->m3a0 = q0_2;
    }
    sub_0063b60(x19_1);
}
}

namespace at_65e60 {
struct C_65e60;
struct C_65e60_1;
struct C_65e60_2;
struct C_65e60_3;
struct C_65e60 {
    void f_65e60(C_65e60_3* x1);
    C_65e60_2* m0;
    Owner* m8;
};
struct C_65e60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_65e60_2 {
    void sub_0065f30(void*);
};
struct C_65e60_3 {
    char _0[0x10];
    void* m10;
};
void C_65e60::f_65e60(C_65e60_3* x1) {
    Owner* x0_1;
    C_65e60_1* x0_2;
    C_65e60_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_65e60_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0065f30(x1->m10);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_65f30 {
struct C_65f30_2;
struct C_65f30;
struct C_65f30_1;
struct C_65f30_2 {
    void sub_0065b90(unsigned);
};
struct C_65f30 {
    void f_65f30(unsigned long x1);
    char _0[0x2b0];
    C_65f30_2 m2b0;
};
struct C_65f30_1 {
    void sub_003ed00(unsigned);
    void* m0;
    Owner* m8;
};
void C_65f30::f_65f30(unsigned long x1) {
    C_65f30_1 fr0;
    fr0.sub_003ed00((unsigned)x1);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m2b0.sub_0065b90(0);
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_66250 {
struct C_66250_2;
struct C_66250;
struct C_66250_1;
struct C_66250_2 {
    void sub_0065b90(unsigned);
};
struct C_66250 {
    void f_66250(unsigned long x1);
    char _0[0x2b0];
    C_66250_2 m2b0;
};
struct C_66250_1 {
    void sub_003ed00(unsigned);
    void* m0;
    Owner* m8;
};
void C_66250::f_66250(unsigned long x1) {
    C_66250_1 fr0;
    fr0.sub_003ed00((unsigned)x1);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m2b0.sub_0065b90(1);
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_66630 {
struct C_66630;
struct C_66630_1;
struct C_66630_2;
struct C_66630 {
    void sub_001da50();
    void f_66630();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_66630_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_66630_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
};
struct C_66630_1 {
    void sub_005cd50();
};
struct C_66630_2 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
void C_66630::f_66630() {
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
}
}

namespace at_666c0 {
struct C_666c0;
struct C_666c0_1;
struct C_666c0_2;
struct C_666c0 {
    void sub_001da50();
    void f_666c0();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_666c0_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_666c0_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
};
struct C_666c0_1 {
    void sub_005cd50();
};
struct C_666c0_2 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
void C_666c0::f_666c0() {
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
    ::operator delete(this);
}
}

namespace at_66760 {
struct C_66760_2;
struct C_66760;
struct C_66760_1;
struct C_66760_2 {
};
struct C_66760 {
    void f_66760();
    char _0[0x80];
    C_66760_1* m80;
    char _88[0x34];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x23];
    unsigned me4;
    unsigned char me8;
    char _e9[0x177];
    C_66760_2 m260;
    char _261[0xf7];
    unsigned char m358;
    unsigned char m359;
};
struct C_66760_1 {
    void sub_0fb68e0(void*);
};
void C_66760::f_66760() {
    if (mc0 == 3) {
        m358 = mbc != 0;
    }
    if (me8 == 3) {
        m359 = me4 != 0;
    }
    C_66760_1* x8_3 = m80;
    if (!x8_3) {
        return;
    }
    x8_3->sub_0fb68e0(&m260);
}
}

namespace at_670e0 {
struct C_670e0;
struct C_670e0_1;
struct C_670e0 {
    void f_670e0(C_670e0_1* x1);
    void* m0;
};
struct C_670e0_1 {
    void sub_0067140(unsigned);
    char _0[0x40];
    unsigned m40;
    char _44[0x315];
    unsigned char m359;
};
void C_670e0::f_670e0(C_670e0_1* x1) {
    if ((x1->m40 & 1073742359) != 535 || x1->m359 == 0) {
        m0 = nullptr;
        return;
    }
    x1->sub_0067140(1);
    m0 = nullptr;
}
}

namespace at_67210 {
struct C_67210;
struct C_67210_1;
struct C_67210 {
    void sub_0067140(unsigned);
    void sub_0fac040();
    void f_67210();
    char _0[0x2a8];
    C_67210_1* m2a8;
    char _2b0[0xa8];
    unsigned char m358;
};
struct C_67210_1 {
    char _0[0x30];
    void* m30;
};
void C_67210::f_67210() {
    void* x8_2 = m2a8->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)&m2a8);
    sub_0067140(0);
    if (m358 != 0) {
        return;
    }
    sub_0fac040();
}
}

namespace at_67860 {
struct C_67860;
struct C_67860_1;
struct C_67860_2;
struct C_67860 {
    void sub_001da50();
    void f_67860();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_67860_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_67860_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x2f];
    Owner* m368;
};
struct C_67860_1 {
    void sub_005cd50();
};
struct C_67860_2 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b53f50;
void C_67860::f_67860() {
    Owner* x20_1 = m368;
    m0 = &data_1b53f50;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
}
}

namespace at_67940 {
struct C_67940;
struct C_67940_1;
struct C_67940_2;
struct C_67940 {
    void sub_001da50();
    void f_67940();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_67940_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_67940_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x2f];
    Owner* m368;
};
struct C_67940_1 {
    void sub_005cd50();
};
struct C_67940_2 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b53f50;
void C_67940::f_67940() {
    Owner* x20_1 = m368;
    m0 = &data_1b53f50;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
    ::operator delete(this);
}
}

namespace at_67a20 {
struct C_67a20_3;
struct C_67a20;
struct C_67a20_1;
struct C_67a20_2;
struct C_67a20_3 {
};
struct C_67a20 {
    void f_67a20();
    char _0[0x80];
    C_67a20_2* m80;
    char _88[0x34];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x23];
    unsigned me4;
    unsigned char me8;
    char _e9[0x177];
    C_67a20_3 m260;
    char _261[0xf7];
    unsigned char m358;
    unsigned char m359;
    char _35a[0x6];
    void* m360;
    Owner* m368;
};
struct C_67a20_1 {
    void* m0;
    Owner* m8;
};
struct C_67a20_2 {
    void sub_0fb68e0(void*);
};
void lib_placedv_37(void*, void*) __asm__("placedv:37");
void C_67a20::f_67a20() {
    C_67a20_1 fr0;
    put<37>(&fr0, this);
    void* x8_3 = fr0.m0;
    Owner* x9_2 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_1 = m368;
    m360 = x8_3;
    m368 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (mc0 == 3) {
        m358 = mbc != 0;
    }
    if (me8 == 3) {
        m359 = me4 != 0;
    }
    C_67a20_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
}
}

namespace at_68570 {
struct C_68570;
struct C_68570_2;
struct C_68570_1;
struct C_68570 {
    void f_68570(void* x1);
    char _0[0x8];
    C_68570_1* m8;
};
struct C_68570_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_68570_1 {
    char _0[0x300];
    C_68570_2 m300;
};
void C_68570::f_68570(void* x1) {
    itself(m8->m300).v6(x1);
}
}

namespace at_68870 {
struct C_68870;
struct C_68870_1;
struct C_68870_2;
struct C_68870 {
    C_68870_1 f_68870();
    char _0[0x8];
    C_68870_2* m8;
};
struct C_68870_1 {
    C_68870_1() {}
    C_68870_1(const C_68870_1&);
    void* m0;
};
struct C_68870_2 {
    void sub_0067140(unsigned);
    char _0[0x40];
    unsigned m40;
    char _44[0x315];
    unsigned char m359;
};
C_68870_1 C_68870::f_68870() {
    C_68870_1 result;
    C_68870_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742359) != 535 || x0_1->m359 == 0) {
        result.m0 = nullptr;
        return result;
    }
    x0_1->sub_0067140(1);
    result.m0 = nullptr;
    return result;
}
}

namespace at_688d0 {
struct C_688d0_1;
struct C_688d0;
struct C_688d0_2;
struct C_688d0_3;
struct C_688d0_1 {
    void sub_001da50();
    void* m0;
};
struct C_688d0 {
    void f_688d0();
    void* m0;
    char _8[0x18];
    C_688d0_1 m20;
    char _28[0x2a0];
    void* m2c8;
    void* m2d0;
    void* m2d8;
    char _2e0[0x8];
    C_688d0_2* m2e8;
    char _2f0[0x10];
    std::__1::recursive_mutex m300;
    char _301[0x1f];
    void* m320;
    void* m328;
    void* m330;
    char _338[0x8];
    C_688d0_3* m340;
    char _348[0x10];
    std::__1::recursive_mutex m358;
    char _359[0x2f];
    Owner* m388;
};
struct C_688d0_2 {
    void sub_005cd50();
};
struct C_688d0_3 {
    void sub_005cd50();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b53f18;
extern char data_1b53f50;
void C_688d0::f_688d0() {
    m0 = &data_1b53f18;
    m20.m0 = &data_1b53f50;
    Owner* x21_1 = m388;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m20.m0 = &data_1b53d98;
    m320 = &data_1b53550;
    m358.~recursive_mutex();
    m340->sub_005cd50();
    m320 = &data_1b53598;
    m328 = &data_1b535e0;
    m330 = nullptr;
    m2c8 = &data_1b53550;
    m300.~recursive_mutex();
    m2e8->sub_005cd50();
    m2c8 = &data_1b53598;
    m2d0 = &data_1b535e0;
    m2d8 = nullptr;
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_69090 {
struct C_69090;
struct C_69090_2;
struct C_69090_1;
struct C_69090 {
    void f_69090(void* x1);
    void* m0;
    C_69090_1* m8;
};
struct C_69090_2 {
    void sub_00664f0(void*);
    void* m0;
};
struct C_69090_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_69090_2 m20;
    void* m28;
    C_69090_1* m30;
    char _38[0x348];
    void* m380;
    void* m388;
    void* m390;
    unsigned char m398;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b54168;
extern char data_1b541a0;
void C_69090::f_69090(void* x1) {
    C_69090_1* x0_2;
    C_69090_1* x0_4;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_69090_1*)::operator new(928);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1b54168;
    cw.on = true;
    x0_2->m20.sub_00664f0(x1);
    cw.on = false;
    x0_4 = x0_2->m30;
    x0_2->m380 = nullptr;
    x0_2->m388 = nullptr;
    x0_2->m20.m0 = &data_1b541a0;
    x0_2->m390 = nullptr;
    x0_2->m398 = 0;
    m0 = &x0_2->m20;
    m8 = x0_2;
    if (x0_4) {
        goto L69180;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
L69130:;
    ((Owner*)x0_2)->__release_shared();
L69144:;
    return;
L69180:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L69144;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L69130;
}
}

namespace at_6b580 {
struct C_6b580;
struct C_6b580_1;
struct C_6b580_2;
struct C_6b580 {
    void sub_001da50();
    void f_6b580();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_6b580_1* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_6b580_2* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x2f];
    Owner* m368;
};
struct C_6b580_1 {
    void sub_005cd50();
};
struct C_6b580_2 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b543f0;
void C_6b580::f_6b580() {
    Owner* x20_1 = m368;
    m0 = &data_1b543f0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
}
}

namespace at_6c0f0 {
struct C_6c0f0;
struct C_6c0f0_1;
struct C_6c0f0_2;
struct C_6c0f0 {
    C_6c0f0_1 f_6c0f0();
    char _0[0x8];
    C_6c0f0_2* m8;
};
struct C_6c0f0_1 {
    C_6c0f0_1() {}
    C_6c0f0_1(const C_6c0f0_1&);
    void* m0;
};
struct C_6c0f0_2 {
    void sub_0067140(unsigned);
    char _0[0x40];
    unsigned m40;
    char _44[0x315];
    unsigned char m359;
};
C_6c0f0_1 C_6c0f0::f_6c0f0() {
    C_6c0f0_1 result;
    C_6c0f0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742359) != 535 || x0_1->m359 == 0) {
        result.m0 = nullptr;
        return result;
    }
    x0_1->sub_0067140(1);
    result.m0 = nullptr;
    return result;
}
}

namespace at_6d390 {
struct C_6d390;
struct C_6d390_1;
struct C_6d390_2;
struct C_6d390_3;
struct C_6d390 {
    void sub_001da50();
    void f_6d390();
    void* m0;
    char _8[0x2a0];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    char _2c0[0x8];
    C_6d390_2* m2c8;
    char _2d0[0x10];
    std::__1::recursive_mutex m2e0;
    char _2e1[0x1f];
    void* m300;
    void* m308;
    void* m310;
    char _318[0x8];
    C_6d390_3* m320;
    char _328[0x10];
    std::__1::recursive_mutex m338;
    char _339[0x27];
    void* m360;
    void* m368;
    char _370[0x18];
    C_6d390_1* m388;
    C_6d390_1* m390;
};
struct C_6d390_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_6d390_2 {
    void sub_005cd50();
};
struct C_6d390_3 {
    void sub_005cd50();
};
extern char data_1b53550;
extern char data_1b53598;
extern char data_1b535e0;
extern char data_1b53d98;
extern char data_1b54670;
void C_6d390::f_6d390() {
    C_6d390_1* x20_1 = m388;
    m0 = &data_1b54670;
    if (x20_1) {
        C_6d390_1* x8_5 = m390;
        while ((unsigned long)x8_5 != (unsigned long)x20_1) {
            x8_5 = x8_5 - 1;
            Owner* x0_8 = x8_5->m8;
            if (x0_8) {
                x0_8->__release_weak();
            }
        }
        C_6d390_1* x0_7 = m388;
        m390 = x20_1;
        ::operator delete(x0_7);
    }
    void* x0_1 = m360;
    if (x0_1) {
        m368 = x0_1;
        ::operator delete(x0_1);
    }
    m0 = &data_1b53d98;
    m300 = &data_1b53550;
    m338.~recursive_mutex();
    m320->sub_005cd50();
    m300 = &data_1b53598;
    m308 = &data_1b535e0;
    m310 = nullptr;
    m2a8 = &data_1b53550;
    m2e0.~recursive_mutex();
    m2c8->sub_005cd50();
    m2a8 = &data_1b53598;
    m2b0 = &data_1b535e0;
    m2b8 = nullptr;
    sub_001da50();
}
}

namespace at_6f580 {
struct C_6f580;
struct C_6f580_1;
struct C_6f580 {
    void f_6f580();
    char _0[0x8];
    C_6f580_1* m8;
    int m10;
};
struct C_6f580_1 {
    char _0[0x360];
    unsigned long m360;
};
void C_6f580::f_6f580() {
    C_6f580_1* x8_1 = m8;
    unsigned long x9_1 = (long)m10;
    *(unsigned char*)((char*)((char*)x8_1->m360 + x9_1 * 12) + 8) = 0;
}
}

namespace at_6f630 {
struct C_6f630;
struct C_6f630_1;
struct C_6f630 {
    void f_6f630();
    char _0[0x8];
    C_6f630_1* m8;
    int m10;
};
struct C_6f630_1 {
    char _0[0x360];
    unsigned long m360;
};
void C_6f630::f_6f630() {
    C_6f630_1* x8_1 = m8;
    unsigned long x9_1 = (long)m10;
    *(unsigned char*)((char*)((char*)x8_1->m360 + x9_1 * 12) + 8) = 1;
}
}

}
// family 0x0060090 _ZN3per8at_600907C_600907f_60090Ev
// family 0x00600a0 _ZN3per8at_600a07f_600a0EPNS0_9C_600a0_0EPNS0_9C_600a0_1E
// family 0x0060910 _ZN3per8at_609107C_609107f_60910EPNS0_9C_60910_4E
// family 0x00615f0 _ZN3per8at_615f07C_615f07f_615f0EPNS0_9C_615f0_1E
// family 0x0061600 _ZN3per8at_616007C_616007f_61600EPv
// family 0x00617a0 _ZN3per8at_617a07C_617a07f_617a0EPv
// family 0x00623c0 _ZN3per8at_623c07C_623c07f_623c0Ev
// family 0x00634d0 _ZN3per8at_634d07C_634d07f_634d0Ev
// family 0x0063a80 _ZN3per8at_63a807f_63a80EPNS0_9C_63a80_1E
// family 0x0065e60 _ZN3per8at_65e607C_65e607f_65e60EPNS0_9C_65e60_3E
// family 0x0065f30 _ZN3per8at_65f307C_65f307f_65f30Em
// family 0x0066250 _ZN3per8at_662507C_662507f_66250Em
// family 0x0066630 _ZN3per8at_666307C_666307f_66630Ev
// family 0x00666c0 _ZN3per8at_666c07C_666c07f_666c0Ev
// family 0x0066760 _ZN3per8at_667607C_667607f_66760Ev
// family 0x00670e0 _ZN3per8at_670e07C_670e07f_670e0EPNS0_9C_670e0_1E
// family 0x0067210 _ZN3per8at_672107C_672107f_67210Ev
// family 0x0067860 _ZN3per8at_678607C_678607f_67860Ev
// family 0x0067940 _ZN3per8at_679407C_679407f_67940Ev
// family 0x0067a20 _ZN3per8at_67a207C_67a207f_67a20Ev
// family 0x0068570 _ZN3per8at_685707C_685707f_68570EPv
// family 0x0068870 _ZN3per8at_688707C_688707f_68870Ev
// family 0x00688d0 _ZN3per8at_688d07C_688d07f_688d0Ev
// family 0x0069090 _ZN3per8at_690907C_690907f_69090EPv
// family 0x006b580 _ZN3per8at_6b5807C_6b5807f_6b580Ev
// family 0x006c0f0 _ZN3per8at_6c0f07C_6c0f07f_6c0f0Ev
// family 0x006d390 _ZN3per8at_6d3907C_6d3907f_6d390Ev
// family 0x006f580 _ZN3per8at_6f5807C_6f5807f_6f580Ev
// family 0x006f630 _ZN3per8at_6f6307C_6f6307f_6f630Ev
