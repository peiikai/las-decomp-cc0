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
#include "actor/vec_set.h"

namespace per {
namespace at_c50130 {
struct C_c50130;
struct C_c50130_1;
struct C_c50130_2;
struct C_c50130_3;
struct C_c50130 {
    void f_c50130();
    char _0[0x450];
    V4 m450;
    V4 m460;
    unsigned char m470;
    unsigned char m471;
    char _472[0x2];
    float m474;
    float m478;
    char _47c[0x4c];
    C_c50130_1* m4c8;
    unsigned m4d0;
};
struct C_c50130_1 {
    char _0[0x8];
    C_c50130_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c50130_2 {
    void sub_10e98c0(unsigned);
    void sub_10ea990(unsigned, float);
    void sub_10ea9f0(float);
};
struct C_c50130_3 {
    float m0;
};
float lib_sinf(float) noexcept __asm__("sinf");
extern C_c50130_3 data_1cc6e88;
void C_c50130::f_c50130() {
    float s8_1;
    if (m470 != 0) {
        if (m471 != 0) {
            float s0_1 = m478;
            float s1_1 = m474;
            if (s0_1 < s1_1) {
                float s0_4 = sinf(s0_1 / s1_1 * 1.5707963705062866f);
                s8_1 = (1.0f - s0_4) * 6.0f + s0_4 * 0.0f;
                auto v_10_ = m478;
                float s0_7 = data_1cc6e88.m0 + v_10_;
                float s3_4 = m474;
                m478 = (s0_7 > s3_4 ? s3_4 : s0_7);
                C_c50130_1* x8_5 = m4c8;
                if (x8_5 && m4d0 == x8_5->m130) {
                    C_c50130_2* x0_1 = x8_5->m8;
                    if (x0_1) {
                        float s9_1 = 1.0f - (6.0f - s8_1) / 6.0f;
                        x0_1->sub_10ea990(0, s9_1 * 0.699999988079071f);
                        C_c50130_2* x0_2 = m4c8->m8;
                        if (x0_2) {
                            x0_2->sub_10ea9f0(0.800000011920929f + s9_1 * 0.20000000298023224f);
                        }
                    }
                }
            } else {
                C_c50130_1* x8_11 = m4c8;
                s8_1 = 0.0f;
                m470 = 0;
                if (x8_11 && m4d0 == x8_11->m130) {
                    C_c50130_2* x0_3 = x8_11->m8;
                    if (x0_3) {
                        x0_3->sub_10e98c0(x8_11->m58);
                    }
                }
            }
        } else {
            s8_1 = 6.0f;
        }
        V4 q0_17 = vOne(s8_1 * data_1cc6e88.m0);
        m460 = vMul(m450, vFour(q0_17, 0));
    }
}
}

namespace at_c52620 {
struct C_c52620;
struct C_c52620_1;
struct C_c52620 {
    void sub_001de40();
    void f_c52620();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    C_c52620_1* m2d0;
    void* m2d8;
    Owner* m2e0;
    void* m2e8;
    Owner* m2f0;
};
struct C_c52620_1 {
    void sub_0c51200();
};
void sub_0c51200(void*);
LOCAL void C_c52620::f_c52620() {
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
    C_c52620_1* x0_1 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    x0_1->sub_0c51200();
    sub_0c51200(nullptr);
    Owner* x20_3 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c530c0 {
struct C_c530c0;
struct C_c530c0_1;
struct C_c530c0 {
    void f_c530c0();
    char _0[0x2c8];
    C_c530c0_1* m2c8;
    void* m2d0;
    char _2d8[0x24];
    float m2fc;
};
struct C_c530c0_1 {
    char _0[0x70];
    float m70;
};
void C_c530c0::f_c530c0() {
    C_c530c0_1* x8_1 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m2c8->m70 = m2fc * 6.0f / 50.0f;
    }
}
}

namespace at_c54030 {
struct C_c54030 {
    void sub_0c54170(unsigned long);
    void f_c54030(void* x1, void* x2);
};
void sub_0c54090(unsigned, void*, void*);
void C_c54030::f_c54030(void* x1, void* x2) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(120);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0c54090((unsigned)x0_2, x1, x2);
    cw.on = false;
    sub_0c54170(x0_2);
}
}

namespace at_c54090 {
struct C_c54090;
struct C_c54090_1;
struct C_c54090_2;
struct C_c54090 {
    void sub_104ab00(void*, void*, void*);
    void f_c54090(void* x1, C_c54090_2* x2);
    void* m0;
    char _8[0x68];
    unsigned m70;
};
struct C_c54090_1 {
    void* m0;
    Owner* m8;
};
struct C_c54090_2 {
    void* m0;
    Owner* m8;
};
extern char data_16d5cbd;
extern char data_1c0cdb0;
void C_c54090::f_c54090(void* x1, C_c54090_2* x2) {
    Owner* x19_1;
    C_c54090_1 fr0;
    x19_1 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_104ab00(x1, &fr0, &data_16d5cbd);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    m0 = &data_1c0cdb0;
    m70 = 0;
}
}

namespace at_c54c70 {
struct C_c54c70;
struct C_c54c70_1;
struct C_c54c70 {
    void f_c54c70();
    C_c54c70_1* m0;
    void* m8;
};
struct C_c54c70_1 {
    char _0[0x2f8];
    float m2f8;
    float m2fc;
};
void C_c54c70::f_c54c70() {
    C_c54c70_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_c54c70_1* x8_4 = m0;
        x8_4->m2fc = (float)bits<int>(x8_4->m2f8);
    }
}
}

namespace at_c54e70 {
struct C_c54e70;
struct C_c54e70_1;
struct C_c54e70 {
    unsigned long f_c54e70();
    C_c54e70_1* m0;
    void* m8;
};
struct C_c54e70_1 {
    char _0[0x2f8];
    float m2f8;
    float m2fc;
};
unsigned long C_c54e70::f_c54e70() {
    unsigned long x0_3;
    C_c54e70_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_3 = 1;
    } else {
        C_c54e70_1* x8_4 = m0;
        x0_3 = x8_4->m2fc >= (float)bits<int>(x8_4->m2f8);
    }
    return x0_3;
}
}

namespace at_c55880 {
struct C_c55880 {
    void sub_001bdb0(void*);
    void f_c55880(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    unsigned char m2c8;
    char _2c9[0x3];
    unsigned m2cc;
    unsigned m2d0;
    unsigned char m2d4;
};
extern char data_1c0cf10;
void C_c55880::f_c55880(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c0cf10;
    m2c8 = 101;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    m2cc = 0xffffffff;
    m2d0 = 0;
    unsigned x8_6 = ma4 | 4096;
    m2d4 = 0;
    ma4 = x8_6;
}
}

namespace at_c55dd0 {
struct C_c55dd0;
struct C_c55dd0_1;
struct C_c55dd0 {
    void sub_001de40();
    void f_c55dd0();
    char _0[0x2a8];
    void* m2a8;
    C_c55dd0_1* m2b0;
    void* m2b8;
    Owner* m2c0;
};
struct C_c55dd0_1 {
    void sub_0c564d0();
};
void sub_0c564d0(void*);
LOCAL void C_c55dd0::f_c55dd0() {
    m2a8 = nullptr;
    C_c55dd0_1* x0_1 = m2b0;
    m2b0 = nullptr;
    x0_1->sub_0c564d0();
    sub_0c564d0(nullptr);
    Owner* x0_3 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    sub_001de40();
}
}

namespace at_c56dc0 {
struct C_c56dc0;
struct C_c56dc0_1;
struct C_c56dc0_2;
struct C_c56dc0 {
    void sub_0943e90(void*, void*, void*);
    void f_c56dc0(void* x1);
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
struct C_c56dc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c56dc0_2 {
    void* m0;
    void* m8;
};
extern char data_16e518c;
extern char data_1c0d0c8;
void C_c56dc0::f_c56dc0(void* x1) {
    C_c56dc0_1 fr10;
    C_c56dc0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e518c;
    fr10.m8 = 22;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0d0c8;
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

namespace at_c57130 {
struct C_c57130 {
    void sub_0946ae0();
    void f_c57130();
    char _0[0x300];
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
};
void C_c57130::f_c57130() {
    Owner* x20_1 = m308;
    m300 = nullptr;
    m308 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m318;
    m310 = nullptr;
    m318 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_c573e0 {
struct C_c573e0_0;
struct C_c573e0_1;
struct C_c573e0_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_c573e0_1 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_46(void*, void*, void*) __asm__("placedv:46");
extern char data_16c8261;
void f_c573e0(void* x0) {
    C_c573e0_0 fr10;
    C_c573e0_1 fr0;
    fr0.m0 = &data_16c8261;
    fr0.m8 = 3;
    put<46, unsigned long>(&fr10, x0, (unsigned long)&fr0);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_c57af0 {
struct C_c57af0_0;
struct C_c57af0_1;
struct C_c57af0_2;
struct C_c57af0_3;
struct C_c57af0_4;
struct C_c57af0_5;
struct C_c57af0_0 {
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
struct C_c57af0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c57af0_2 {
    C_c57af0_2() {}
    C_c57af0_2(const C_c57af0_2&);
    C_c57af0_0* m0;
    C_c57af0_1* m8;
};
struct C_c57af0_3 {
    void sub_0c58010(void*) noexcept;
    C_c57af0_4* m0;
    C_c57af0_5* m8;
};
struct C_c57af0_4 {
    char _0[0x2d4];
    unsigned char m2d4;
};
struct C_c57af0_5 {
    void sub_0a35cd0() noexcept;
};
void sub_09506a0() noexcept;
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_placed_sub_09506a0(void*, void*, void*, void*) __asm__("placed:sub_09506a0");
C_c57af0_2 f_c57af0(void* x0, void* x1, void* x2) noexcept {
    C_c57af0_0* x0_3;
    C_c57af0_1* x20_2;
    unsigned x21_2;
    C_c57af0_0* x8_2;
    bool x8_6;
    C_c57af0_2 result;
    C_c57af0_3 fr0;
    fr0.sub_0c58010(x0);
    {
    auto c6_ = [&]() INLINE {
        fr0.m8->sub_0a35cd0();
    };
    Guard<decltype(c6_)> c6{c6_, true};
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long, unsigned long))sub_09506a0)((unsigned long)x0, (unsigned long)x1, (unsigned long)x2));
    c6.on = false;
    }
    x8_2 = result.m0;
    x20_2 = result.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__add_shared();
    }
    if (!x8_2 || (unsigned long)*(unsigned char*)((char*)x8_2 + 67) >> 6 & 1) {
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    } else {
        x21_2 = fr0.m0->m2d4;
        if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            if (x21_2 != 0) {
                goto Lc57b84;
            }
        } else {
            if (x21_2 != 0) {
Lc57b84:;
                x0_3 = result.m0;
                x8_6 = isActive((const void*)x0_3);
                x0_3->m40 = x0_3->m40 & 0xfffffffe;
                if (x8_6 != isActive((const void*)x0_3)) {
                    x0_3->v10();
                }
            }
        }
    }
    fr0.m8->sub_0a35cd0();
    return result;
}
}

namespace at_c57e50 {
struct C_c57e50_0;
struct C_c57e50_1;
struct C_c57e50_2;
struct C_c57e50_3;
struct C_c57e50_4;
struct C_c57e50_0 {
    char _0[0x2b8];
    C_c57e50_1* m2b8;
    Owner* m2c0;
};
struct C_c57e50_1 {
    char _0[0x2a8];
    C_c57e50_2* m2a8;
};
struct C_c57e50_2 {
    char _0[0x128];
    C_c57e50_0* m128;
    Owner* m130;
};
struct C_c57e50_3 {
    C_c57e50_0* m0;
    Owner* m8;
};
struct C_c57e50_4 {
    void* m0;
};
void sub_080f7d0(void*, void*);
unsigned sub_09563d0(void*, void*, void*);
void sub_0a31bc0(void*) noexcept;
void sub_0a35cd0(void*);
void sub_0c58010(void*, void*);
unsigned f_c57e50(void* x0, C_c57e50_4* x1, void* x2) {
    Owner* x0_3;
    Owner* x0_4;
    void* x0_6;
    Owner* x19_2;
    Owner* x20_2;
    unsigned x20_3;
    C_c57e50_0* x21_1;
    C_c57e50_1* x21_2;
    C_c57e50_2* x8_4;
    C_c57e50_3 fr0;
    if (sub_09563d0(x0, x1, x2) >> 0 & 1) {
        sub_0c58010(&fr0, x0);
        x21_1 = fr0.m0;
        x0_3 = x21_1->m2c0;
        if (x0_3) {
            x0_4 = x0_3->lock();
            x19_2 = x0_4;
            if (x0_4) {
                x21_2 = x21_1->m2b8;
            } else {
Lc57eac:;
                x21_2 = nullptr;
            }
        } else {
            x19_2 = nullptr;
            goto Lc57eac;
        }
        sub_0a35cd0(fr0.m8);
        if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_2))) {
            x20_3 = 0;
        } else {
            x8_4 = x21_2->m2a8;
            x0_6 = x1->m0;
            x20_2 = x8_4->m130;
            fr0.m0 = x8_4->m128;
            fr0.m8 = x20_2;
            if (x20_2) {
                x20_2->__add_shared();
            }
            {
            auto c3_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
                sub_0a31bc0(x19_2);
            };
            Guard<decltype(c3_)> c3{c3_, true};
            sub_080f7d0(x0_6, &fr0);
            c3.on = false;
            }
            if (x20_2) {
                x20_2->__release_shared();
            }
            x20_3 = 1;
        }
        sub_0a31bc0(x19_2);
    } else {
        x20_3 = 0;
    }
    return x20_3;
}
}

namespace at_c59fa0 {
struct C_c59fa0;
struct C_c59fa0_1;
struct C_c59fa0 {
    void sub_0c5b110();
    void f_c59fa0();
};
struct C_c59fa0_1 {
    char _0[0x15e0];
    unsigned char m15e0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_c59fa0::f_c59fa0() {
    if (((C_c59fa0_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        sub_0c5b110();
        return;
    }
}
}

namespace at_c5a050 {
struct C_c5a050 {
    void sub_001de40() noexcept;
    void sub_0c5af90();
    void f_c5a050() noexcept;
    char _0[0x4d8];
    void* m4d8;
    Owner* m4e0;
    void* m4e8;
    Owner* m4f0;
    void* m4f8;
    Owner* m500;
    char _508[0x38];
    void* m540;
    Owner* m548;
    void* m550;
    Owner* m558;
    void* m560;
    void* m568;
    Owner* m570;
};
void C_c5a050::f_c5a050() noexcept {
    Owner* x20_1 = m500;
    m4f8 = nullptr;
    m500 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m4f0;
    m4e8 = nullptr;
    m4f0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m4e0;
    m4d8 = nullptr;
    m4e0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_0c5af90();
    Owner* x20_4 = m570;
    m568 = nullptr;
    m570 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m558;
    m550 = nullptr;
    m558 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m548;
    m560 = nullptr;
    m540 = nullptr;
    m548 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c5a780 {
struct C_c5a780_6;
struct C_c5a780;
struct C_c5a780_1;
struct C_c5a780_2;
struct C_c5a780_3;
struct C_c5a780_4;
struct C_c5a780_5;
struct C_c5a780_6 {
    void sub_0c5a850(unsigned);
};
struct C_c5a780 {
    void sub_0c5a890();
    void f_c5a780();
    char _0[0x250];
    C_c5a780_5* m250;
    char _258[0x58];
    C_c5a780_6 m2b0;
    char _2b1[0x247];
    C_c5a780_3* m4f8;
    char _500[0xa];
    unsigned char m50a;
    char _50b[0x6e];
    unsigned char m579;
};
struct C_c5a780_1 {
    void* m0;
    unsigned long m8;
};
struct C_c5a780_2 {
    void* m0;
    unsigned long m8;
};
struct C_c5a780_3 {
    char _0[0x58];
    C_c5a780_4* m58;
};
struct C_c5a780_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_c5a780_5 {
    void sub_0022df0(unsigned);
    unsigned sub_0023490(void*);
    unsigned sub_0023660(unsigned);
};
extern char data_16c8265;
extern char data_16dc7b9;
void C_c5a780::f_c5a780() {
    C_c5a780_1 fr10;
    C_c5a780_2 fr0;
    C_c5a780_3* x8_1 = m4f8;
    fr0.m0 = &data_16c8265;
    fr0.m8 = 9;
    C_c5a780_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    C_c5a780_5* x0_2 = m250;
    m579 = 0;
    if (x0_2->sub_0023490(nullptr) >> 0 & 1 && m250->sub_0023660(1) >> 0 & 1) {
        m250->sub_0022df0(1);
    }
    if (m50a != 0 || !(m250->sub_0023490(nullptr) >> 0 & 1)) {
        sub_0c5a890();
    } else {
        m2b0.sub_0c5a850(3);
    }
}
}

namespace at_c5a890 {
struct C_c5a890_1;
struct C_c5a890;
struct C_c5a890_1 {
    void sub_0c5a850(unsigned);
};
struct C_c5a890 {
    void f_c5a890();
    char _0[0x2b0];
    C_c5a890_1 m2b0;
    char _2b1[0x258];
    unsigned char m509;
    unsigned char m50a;
    unsigned char m50b;
};
void C_c5a890::f_c5a890() {
    unsigned x8_1 = m509;
    m50b = x8_1 == 0;
    if (x8_1 != 0 || m50a == 0) {
        m2b0.sub_0c5a850(1);
        return;
    }
    m2b0.sub_0c5a850(0);
}
}

namespace at_c5ba70 {
struct C_c5ba70;
struct C_c5ba70_1;
struct C_c5ba70 {
    void sub_0c5bac0();
    void f_c5ba70();
    char _0[0x250];
    C_c5ba70_1* m250;
    char _258[0x321];
    unsigned char m579;
};
struct C_c5ba70_1 {
    unsigned sub_0023490(void*);
};
void C_c5ba70::f_c5ba70() {
    if (m250->sub_0023490(nullptr) >> 0 & 1 || m579 != 0) {
        return;
    }
    sub_0c5bac0();
}
}

namespace at_c5c2b0 {
struct C_c5c2b0;
struct C_c5c2b0_1;
struct C_c5c2b0 {
    void f_c5c2b0();
    char _0[0x8];
    C_c5c2b0_1* m8;
};
struct C_c5c2b0_1 {
    char _0[0x579];
    unsigned char m579;
};
void C_c5c2b0::f_c5c2b0() {
    m8->m579 = 1;
}
}

namespace at_c5d060 {
struct C_c5d060;
struct C_c5d060_1;
struct C_c5d060 {
    void sub_0c5d650(unsigned) noexcept;
    void f_c5d060() noexcept;
    char _0[0x4e8];
    C_c5d060_1* m4e8;
    char _4f0[0x1c];
    unsigned char m50c;
};
struct C_c5d060_1 {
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
void C_c5d060::f_c5d060() noexcept {
    C_c5d060_1* x0_1 = m4e8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m50c = 0;
    sub_0c5d650(0);
}
}

namespace at_c5d0e0 {
struct C_c5d0e0_1;
struct C_c5d0e0;
struct C_c5d0e0_1 {
    void sub_0c5a850(unsigned);
};
struct C_c5d0e0 {
    void f_c5d0e0();
    char _0[0x2b0];
    C_c5d0e0_1 m2b0;
    char _2b1[0x25b];
    unsigned char m50c;
    char _50d[0x7];
    short m514;
    short m516;
};
void C_c5d0e0::f_c5d0e0() {
    if (m50c != 0) {
        unsigned x8_2 = (unsigned)m514;
        unsigned x9_1 = (unsigned)m516;
        if ((int)x8_2 < (int)x9_1) {
            x8_2 = x8_2 + 1;
            m514 = x8_2;
        }
        if ((int)(short)x8_2 < (int)x9_1) {
            return;
        }
        m2b0.sub_0c5a850(2);
        return;
    }
}
}

namespace at_c5d1a0 {
struct C_c5d1a0_1;
struct C_c5d1a0;
struct C_c5d1a0_1 {
    void sub_0c5a850(unsigned);
};
struct C_c5d1a0 {
    void f_c5d1a0();
    char _0[0x2b0];
    C_c5d1a0_1 m2b0;
    char _2b1[0x25a];
    unsigned char m50b;
    unsigned char m50c;
    char _50d[0x7];
    short m514;
    short m516;
};
void C_c5d1a0::f_c5d1a0() {
    if (m50c != 0) {
        unsigned x8_2 = (unsigned)m514;
        unsigned x9_1 = (unsigned)m516;
        if ((int)x8_2 < (int)x9_1) {
            x8_2 = x8_2 + 1;
            m514 = x8_2;
        }
        if ((int)(short)x8_2 < (int)x9_1) {
            return;
        }
        if (m50b != 0) {
            m2b0.sub_0c5a850(2);
            return;
        }
        m2b0.sub_0c5a850(4);
        return;
    }
}
}

namespace at_c5d1f0 {
struct C_c5d1f0;
struct C_c5d1f0_1;
struct C_c5d1f0 {
    void sub_0c5d650(unsigned);
    void f_c5d1f0();
    char _0[0x4d0];
    float m4d0;
    unsigned short m4d4;
    unsigned short m4d6;
    char _4d8[0x31];
    unsigned char m509;
    char _50a[0x2];
    unsigned char m50c;
};
struct C_c5d1f0_1 {
    float m0;
};
extern C_c5d1f0_1 data_16afa58;
void C_c5d1f0::f_c5d1f0() {
    m50c = 0;
    sub_0c5d650(1);
    unsigned x8_1 = m509;
    float s0_1 = data_16afa58.m0;
    m4d4 = 0;
    m4d6 = (x8_1 == 4 ? 30 : 0);
    m4d0 = (x8_1 == 4 ? s0_1 : 0.0f);
}
}

namespace at_c5d250 {
struct C_c5d250_4;
struct C_c5d250;
struct C_c5d250_1;
struct C_c5d250_6;
struct C_c5d250_2;
struct C_c5d250_3;
struct C_c5d250_5;
struct C_c5d250_4 {
    void sub_0c5a850(unsigned);
};
struct C_c5d250 {
    C_c5d250_3* sub_0022780(unsigned long);
    void f_c5d250();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0x1a0];
    C_c5d250_4 m2b0;
    char _2b1[0x223];
    short m4d4;
    short m4d6;
    char _4d8[0x31];
    unsigned char m509;
    char _50a[0x1];
    unsigned char m50b;
};
struct C_c5d250_1 {
    void sub_0c5c020(void*);
    C_c5d250_2* m0;
    C_c5d250_5* m8;
};
struct C_c5d250_6 {
    void sub_0c5a850(unsigned);
};
struct C_c5d250_2 {
    char _0[0x2b0];
    C_c5d250_6 m2b0;
    char _2b1[0x258];
    unsigned char m509;
    unsigned char m50a;
    unsigned char m50b;
};
struct C_c5d250_3 {
    void* m0;
};
struct C_c5d250_5 {
    void sub_0c588a0();
};
void C_c5d250::f_c5d250() {
    C_c5d250_1 fr0;
    unsigned x8_1 = (unsigned)m4d4;
    if ((int)x8_1 >= (int)m4d6) {
        unsigned long x8_2 = m100;
        unsigned long x9_2 = m108;
        unsigned long x20_1 = x9_2 - x8_2;
        unsigned x8_3 = m509;
        unsigned long x22_1 = (long)x20_1 >> 3;
        if (x8_3 == 4) {
            m2b0.sub_0c5a850(5);
            if (x20_1 != 0) {
                unsigned long x20_2 = 0;
                do {
                    void* x1_3 = sub_0022780(x20_2)->m0;
                    fr0.sub_0c5c020(x1_3);
                    C_c5d250_2* x8_4 = fr0.m0;
                    if (x8_4) {
                        x8_4->m2b0.sub_0c5a850(5);
                    }
                    fr0.m8->sub_0c588a0();
                    x20_2 = x20_2 + 1;
                } while (x22_1 > x20_2);
            }
        } else {
            if (x20_1 != 0) {
                unsigned long x20_3 = 0;
                do {
                    void* x1_6 = sub_0022780(x20_3)->m0;
                    fr0.sub_0c5c020(x1_6);
                    C_c5d250_2* x8_5 = fr0.m0;
                    if (!x8_5 || x8_3 + 1 != x8_5->m509) {
                        fr0.m8->sub_0c588a0();
                        x20_3 = x20_3 + 1;
                        if (x22_1 <= x20_3) {
                            break;
                        }
                        continue;
                    }
                    x8_5->m50b = 1;
                    if (x8_5->m50a != 0) {
                        x8_5->m2b0.sub_0c5a850(0);
                    }
                    fr0.m8->sub_0c588a0();
                    break;
                } while (1);
            }
            m50b = 0;
            m2b0.sub_0c5a850(3);
        }
    }
}
}

namespace at_c5d390 {
struct C_c5d390;
struct C_c5d390_1;
struct C_c5d390 {
    void sub_0c5d650(unsigned) noexcept;
    void f_c5d390() noexcept;
    char _0[0x4e8];
    C_c5d390_1* m4e8;
    char _4f0[0x1c];
    unsigned char m50c;
};
struct C_c5d390_1 {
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
void C_c5d390::f_c5d390() noexcept {
    C_c5d390_1* x0_1 = m4e8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m50c = 0;
    sub_0c5d650(1);
}
}

namespace at_c5d400 {
struct C_c5d400;
struct C_c5d400_1;
struct C_c5d400_2;
struct C_c5d400_3;
struct C_c5d400_4;
struct C_c5d400 {
    void f_c5d400();
    char _0[0x4d0];
    unsigned long m4d0;
    char _4d8[0x20];
    C_c5d400_3* m4f8;
    char _500[0xc];
    unsigned char m50c;
};
struct C_c5d400_1 {
    void* m0;
    unsigned long m8;
};
struct C_c5d400_2 {
    void* m0;
    unsigned long m8;
};
struct C_c5d400_3 {
    char _0[0x58];
    C_c5d400_4* m58;
};
struct C_c5d400_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c8265;
extern char data_16dc7b9;
void C_c5d400::f_c5d400() {
    C_c5d400_1 fr10;
    C_c5d400_2 fr0;
    C_c5d400_3* x8_1 = m4f8;
    m50c = 0;
    fr0.m0 = &data_16c8265;
    fr0.m8 = 9;
    C_c5d400_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m4d0 = 0x1e00003d088889ul;
}
}

namespace at_c5d480 {
struct C_c5d480;
struct C_c5d480_1;
struct C_c5d480_2;
struct C_c5d480_3;
struct C_c5d480_4;
struct C_c5d480 {
    C_c5d480_3* sub_0022780(unsigned long);
    void sub_0c5a890();
    void f_c5d480();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0x3c4];
    short m4d4;
    short m4d6;
};
struct C_c5d480_1 {
    void sub_0c5c020(void*);
    C_c5d480_2* m0;
    C_c5d480_4* m8;
};
struct C_c5d480_2 {
    void sub_0c5a890();
};
struct C_c5d480_3 {
    void* m0;
};
struct C_c5d480_4 {
    void sub_0c588a0();
};
void C_c5d480::f_c5d480() {
    C_c5d480_1 fr0;
    if ((int)m4d4 >= (int)m4d6) {
        unsigned long t3 = m108;
        unsigned long t4 = m100;
        if (t3 != t4) {
            unsigned long x20_1 = 0;
            do {
                fr0.sub_0c5c020(sub_0022780(x20_1)->m0);
                C_c5d480_2* x0_4 = fr0.m0;
                if (x0_4) {
                    x0_4->sub_0c5a890();
                }
                fr0.m8->sub_0c588a0();
                x20_1 = x20_1 + 1;
            } while ((long)(t3 - t4) >> 3 > x20_1);
        }
        sub_0c5a890();
    }
}
}

namespace at_c5d510 {
struct C_c5d510;
struct C_c5d510_1;
struct C_c5d510 {
    void sub_0c5d650(unsigned);
    void f_c5d510();
    char _0[0x250];
    C_c5d510_1* m250;
    char _258[0x278];
    unsigned long m4d0;
    char _4d8[0x34];
    unsigned char m50c;
};
struct C_c5d510_1 {
    void sub_0022df0(void*);
    unsigned sub_0023660(void*);
};
void C_c5d510::f_c5d510() {
    m50c = 0;
    sub_0c5d650(1);
    if (m250->sub_0023660(nullptr) >> 0 & 1) {
        m250->sub_0022df0(nullptr);
    }
    m4d0 = 0x3c00003c888889ul;
}
}

namespace at_c5d570 {
struct C_c5d570_2;
struct C_c5d570;
struct C_c5d570_1;
struct C_c5d570_2 {
    void sub_0c5a850(unsigned);
};
struct C_c5d570 {
    void f_c5d570();
    char _0[0x250];
    C_c5d570_1* m250;
    char _258[0x58];
    C_c5d570_2 m2b0;
    char _2b1[0x223];
    short m4d4;
    short m4d6;
};
struct C_c5d570_1 {
    void sub_0022df0(unsigned);
    unsigned sub_0023660(unsigned);
};
void C_c5d570::f_c5d570() {
    if ((int)m4d4 < (int)m4d6) {
        return;
    }
    if (m250->sub_0023660(1) >> 0 & 1) {
        m250->sub_0022df0(1);
    }
    m2b0.sub_0c5a850(3);
}
}

namespace at_c5d5d0 {
struct C_c5d5d0 {
    void f_c5d5d0();
    char _0[0x4d0];
    unsigned long m4d0;
};
void C_c5d5d0::f_c5d5d0() {
    m4d0 = 0xa00003dcccccdul;
}
}

namespace at_c5d5f0 {
struct C_c5d5f0_1;
struct C_c5d5f0;
struct C_c5d5f0_1 {
    void sub_0c5a850(unsigned);
};
struct C_c5d5f0 {
    void sub_0c5c130();
    void f_c5d5f0();
    char _0[0x2b0];
    C_c5d5f0_1 m2b0;
    char _2b1[0x223];
    short m4d4;
    short m4d6;
    char _4d8[0xa0];
    unsigned char m578;
};
void C_c5d5f0::f_c5d5f0() {
    if ((int)m4d4 < (int)m4d6) {
        return;
    }
    unsigned x8_3 = m578 + 1;
    m578 = x8_3;
    if ((x8_3 & 255) <= 4) {
        sub_0c5c130();
    }
    m2b0.sub_0c5a850(1);
}
}

namespace at_c5d7f0 {
struct C_c5d7f0;
struct C_c5d7f0_1;
struct C_c5d7f0 {
    void f_c5d7f0(void* x1);
    char _0[0x2bd];
    unsigned char m2bd;
    char _2be[0x24e];
    unsigned char m50c;
};
struct C_c5d7f0_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_c5d7f0::f_c5d7f0(void* x1) {
    C_c5d7f0_1 fr0;
    if (m50c != 0 && m2bd <= 1) {
        fr0.sub_003ed00(x1);
        void* x8_3 = fr0.m0;
        Owner* x20_1 = fr0.m8;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
            m50c = 0;
        }
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_c5d990 {
struct C_c5d990;
struct C_c5d990_1;
struct C_c5d990 {
    void f_c5d990(void* x1);
    char _0[0x2bd];
    unsigned char m2bd;
    char _2be[0x24e];
    unsigned char m50c;
    char _50d[0x3];
    unsigned long m510;
};
struct C_c5d990_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_c5d990::f_c5d990(void* x1) {
    C_c5d990_1 fr0;
    if (m50c == 0 && m2bd <= 1) {
        fr0.sub_003ed00(x1);
        void* x8_3 = fr0.m0;
        Owner* x20_1 = fr0.m8;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
            m510 = 0x1000003d800000ul;
            m50c = 1;
        }
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_c5e270 {
struct C_c5e270_1;
struct C_c5e270;
struct C_c5e270_1 {
};
struct C_c5e270 {
    void sub_001bdb0(unsigned);
    void f_c5e270(unsigned long x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    C_c5e270_1 m2a8;
    char _2a9[0xf];
    unsigned char m2b8;
    char _2b9[0x3f];
    void* m2f8;
    unsigned char m300;
    char _301[0x3f];
    void* m340;
    unsigned char m348;
    char _349[0x3f];
    void* m388;
    unsigned char m390;
    char _391[0x3f];
    void* m3d0;
    char _3d8[0x48];
    unsigned long m420;
    char _428[0x60];
    unsigned char m488;
    char _489[0x7];
    void* m490;
    void* m498;
    unsigned char m4a0;
    char _4a1[0xf];
    void* m4b0;
    unsigned m4b8;
    unsigned char m4bc;
    char _4bd[0x23];
    void* m4e0;
    char _4e8[0x8];
    void* m4f0;
    char _4f8[0xc0];
    void* m5b8;
    unsigned char m5c0;
    char _5c1[0x7];
    void* m5c8;
    void* m5d0;
    void* m5d8;
    void* m5e0;
};
extern char data_1b52ed0;
extern char data_1c0d7a8;
extern char data_1c0d8e0;
void C_c5e270::f_c5e270(unsigned long x1) {
    sub_001bdb0((unsigned)x1);
    m0 = &data_1c0d7a8;
    (unsigned long)__builtin_memset(&m2a8, 0, 480);
    m488 = 127;
    m4b8 = 0;
    m4bc = 0;
    m4a0 = 0;
    m498 = nullptr;
    m490 = nullptr;
    *(unsigned short*)((char*)this + 1213) = 65535;
    m4b0 = &data_1c0d8e0;
    m5b8 = &data_1b52ed0;
    m4e0 = nullptr;
    m4f0 = nullptr;
    m5c0 = 0;
    m5e0 = nullptr;
    m5d8 = nullptr;
    m5d0 = nullptr;
    ma4 = ma4 | 4097;
    m5c8 = nullptr;
    m2f8 = nullptr;
    m2b8 = 0;
    m340 = nullptr;
    m300 = 0;
    m3d0 = nullptr;
    m390 = 0;
    m388 = nullptr;
    m348 = 0;
    m420 = 0xffffffff;
}
}

namespace at_c5e670 {
struct C_c5e670;
struct C_c5e670_1;
struct C_c5e670_2;
struct C_c5e670_3;
struct C_c5e670_4;
struct C_c5e670 {
    void f_c5e670();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x290];
    void* m2a8;
    unsigned long m2b0;
};
struct C_c5e670_1 {
    void sub_0c5f9f0(void*, void*);
    char _0[0x8];
    C_c5e670_4* m8;
};
struct C_c5e670_2 {
    void sub_003b920(void*, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_c5e670_3 {
    void sub_0c63b30(void*);
    void* m0;
    unsigned long m8;
};
struct C_c5e670_4 {
    void sub_0a49760() noexcept;
};
void sub_0c60e20(void*);
extern char data_16ea635;
void C_c5e670::f_c5e670() {
    unsigned long x0_4;
    Owner* x19_2;
    void* x1_1;
    void* x2_1;
    void* x8_4;
    unsigned long x9_1;
    C_c5e670_1 fr20;
    C_c5e670_2 fr10;
    C_c5e670_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr20.sub_0c5f9f0(x1_1, x2_1);
    fr0.m0 = &data_16ea635;
    fr0.m8 = 12;
    {
    auto c11_ = [&]() INLINE {
        fr20.m8->sub_0a49760();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr10.sub_003b920(this, &fr0);
    c11.on = false;
    }
    {
    auto c12_ = [&]() INLINE {
        Owner* x20_1e = fr10.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
        fr20.m8->sub_0a49760();
    };
    Guard<decltype(c12_)> c12{c12_, true};
    fr0.sub_0c63b30(&fr10);
    c12.on = false;
    }
    x8_4 = fr0.m0;
    x9_1 = fr0.m8;
    x0_4 = m2b0;
    m2a8 = x8_4;
    m2b0 = x9_1;
    sub_0c60e20((void*)x0_4);
    sub_0c60e20(nullptr);
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    fr20.m8->sub_0a49760();
}
}

namespace at_c5f5e0 {
struct C_c5f5e0;
struct C_c5f5e0_3;
struct C_c5f5e0_1;
struct C_c5f5e0_2;
struct C_c5f5e0_4;
struct C_c5f5e0 {
    void sub_001de40();
    void f_c5f5e0();
    char _0[0x2a8];
    C_c5f5e0_1* m2a8;
    C_c5f5e0_2* m2b0;
    char _2b8[0x170];
    void* m428;
    Owner* m430;
    void* m438;
    Owner* m440;
    void* m448;
    Owner* m450;
    void* m458;
    Owner* m460;
    void* m468;
    Owner* m470;
};
struct C_c5f5e0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_c5f5e0_1 {
    char _0[0x8];
    C_c5f5e0_3 m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    C_c5f5e0_4* m60;
};
struct C_c5f5e0_2 {
    void sub_0c60e20();
};
struct C_c5f5e0_4 {
    char _0[0x58];
    unsigned char m58;
};
void sub_0c60e20(void*);
LOCAL void C_c5f5e0::f_c5f5e0() {
    C_c5f5e0_1* x8_1 = m2a8;
    if (x8_1 && __atomic_load_n(&x8_1->m38, __ATOMIC_ACQUIRE) != 0) {
        C_c5f5e0_1* x0_1 = m2a8;
        if (__atomic_load_n(&x0_1->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_1->m60->m58 = 1;
            [&]() INLINE noexcept { itself(x0_1->m8).v6(); }();
        }
    }
    m2a8 = nullptr;
    C_c5f5e0_2* x0_3 = m2b0;
    m2b0 = nullptr;
    x0_3->sub_0c60e20();
    sub_0c60e20(nullptr);
    m428 = nullptr;
    Owner* x20_1 = m430;
    m430 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m438 = nullptr;
    Owner* x20_2 = m440;
    m440 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m448 = nullptr;
    Owner* x20_3 = m450;
    m450 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m458 = nullptr;
    Owner* x20_4 = m460;
    m460 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m468 = nullptr;
    Owner* x20_5 = m470;
    m470 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c5fde0 {
struct C_c5fde0_2;
struct C_c5fde0;
struct C_c5fde0_1;
struct C_c5fde0_2 {
    void sub_0c5fec0();
};
struct C_c5fde0 {
    void sub_0c5ff10();
    void f_c5fde0();
    char _0[0x448];
    C_c5fde0_1* m448;
    Owner* m450;
    char _458[0x58];
    C_c5fde0_2 m4b0;
};
struct C_c5fde0_1 {
    char _0[0x40];
    unsigned m40;
};
void C_c5fde0::f_c5fde0() {
    m4b0.sub_0c5fec0();
    C_c5fde0_1* x8_1 = m448;
    Owner* x20_1 = m450;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (*(unsigned char*)((char*)x8_1 + 67) & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!x21_1 || (m448->m40 & 1073741847) != 23) {
        return;
    }
    sub_0c5ff10();
}
}

}
// family 0x0c50130 _ZN3per9at_c501308C_c501308f_c50130Ev
// family 0x0c52620 _ZN3per9at_c526208C_c526208f_c52620Ev
// family 0x0c530c0 _ZN3per9at_c530c08C_c530c08f_c530c0Ev
// family 0x0c54030 _ZN3per9at_c540308C_c540308f_c54030EPvS2_
// family 0x0c54090 _ZN3per9at_c540908C_c540908f_c54090EPvPNS0_10C_c54090_2E
// family 0x0c54c70 _ZN3per9at_c54c708C_c54c708f_c54c70Ev
// family 0x0c54e70 _ZN3per9at_c54e708C_c54e708f_c54e70Ev
// family 0x0c55880 _ZN3per9at_c558808C_c558808f_c55880EPv
// family 0x0c55dd0 _ZN3per9at_c55dd08C_c55dd08f_c55dd0Ev
// family 0x0c56dc0 _ZN3per9at_c56dc08C_c56dc08f_c56dc0EPv
// family 0x0c57130 _ZN3per9at_c571308C_c571308f_c57130Ev
// family 0x0c573e0 _ZN3per9at_c573e08f_c573e0EPv
// family 0x0c57af0 _ZN3per9at_c57af08f_c57af0EPvS1_S1_
// family 0x0c57e50 _ZN3per9at_c57e508f_c57e50EPvPNS0_10C_c57e50_4ES1_
// family 0x0c59fa0 _ZN3per9at_c59fa08C_c59fa08f_c59fa0Ev
// family 0x0c5a050 _ZN3per9at_c5a0508C_c5a0508f_c5a050Ev
// family 0x0c5a780 _ZN3per9at_c5a7808C_c5a7808f_c5a780Ev
// family 0x0c5a890 _ZN3per9at_c5a8908C_c5a8908f_c5a890Ev
// family 0x0c5ba70 _ZN3per9at_c5ba708C_c5ba708f_c5ba70Ev
// family 0x0c5c2b0 _ZN3per9at_c5c2b08C_c5c2b08f_c5c2b0Ev
// family 0x0c5d060 _ZN3per9at_c5d0608C_c5d0608f_c5d060Ev
// family 0x0c5d0e0 _ZN3per9at_c5d0e08C_c5d0e08f_c5d0e0Ev
// family 0x0c5d1a0 _ZN3per9at_c5d1a08C_c5d1a08f_c5d1a0Ev
// family 0x0c5d1f0 _ZN3per9at_c5d1f08C_c5d1f08f_c5d1f0Ev
// family 0x0c5d250 _ZN3per9at_c5d2508C_c5d2508f_c5d250Ev
// family 0x0c5d390 _ZN3per9at_c5d3908C_c5d3908f_c5d390Ev
// family 0x0c5d400 _ZN3per9at_c5d4008C_c5d4008f_c5d400Ev
// family 0x0c5d480 _ZN3per9at_c5d4808C_c5d4808f_c5d480Ev
// family 0x0c5d510 _ZN3per9at_c5d5108C_c5d5108f_c5d510Ev
// family 0x0c5d570 _ZN3per9at_c5d5708C_c5d5708f_c5d570Ev
// family 0x0c5d5d0 _ZN3per9at_c5d5d08C_c5d5d08f_c5d5d0Ev
// family 0x0c5d5f0 _ZN3per9at_c5d5f08C_c5d5f08f_c5d5f0Ev
// family 0x0c5d7f0 _ZN3per9at_c5d7f08C_c5d7f08f_c5d7f0EPv
// family 0x0c5d990 _ZN3per9at_c5d9908C_c5d9908f_c5d990EPv
// family 0x0c5e270 _ZN3per9at_c5e2708C_c5e2708f_c5e270Em
// family 0x0c5e670 _ZN3per9at_c5e6708C_c5e6708f_c5e670Ev
// family 0x0c5f5e0 _ZN3per9at_c5f5e08C_c5f5e08f_c5f5e0Ev
// family 0x0c5fde0 _ZN3per9at_c5fde08C_c5fde08f_c5fde0Ev
