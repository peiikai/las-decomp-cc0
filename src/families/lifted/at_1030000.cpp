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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_1031f00 {
struct C_1031f00;
struct C_1031f00_1;
struct C_1031f00 {
    void* f_1031f00(C_1031f00_1* x1);
    char _0[0x60];
    V4 m60;
    V4 m70;
    V4 m80;
    V4 m90;
    V4 ma0;
    V4 mb0;
    V4 mc0;
    V4 md0;
    V4 me0;
};
struct C_1031f00_1 {
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
    float m58;
    float m5c;
    float m60;
    float m64;
    float m68;
    float m6c;
    float m70;
    float m74;
    float m78;
    float m7c;
    float m80;
    float m84;
    float m88;
    float m8c;
};
void* C_1031f00::f_1031f00(C_1031f00_1* x1) {
    m60 = vSet(vSet(vSet(vOne(x1->m0), 1, x1->m4), 2, x1->m8), 3, x1->mc);
    m90 = vSet(vSet(vSet(vOne(x1->m30), 1, x1->m34), 2, x1->m38), 3, x1->m3c);
    mc0 = vSet(vSet(vSet(vOne(x1->m60), 1, x1->m64), 2, x1->m68), 3, x1->m6c);
    m70 = vSet(vSet(vSet(vOne(x1->m10), 1, x1->m14), 2, x1->m18), 3, x1->m1c);
    ma0 = vSet(vSet(vSet(vOne(x1->m40), 1, x1->m44), 2, x1->m48), 3, x1->m4c);
    md0 = vSet(vSet(vSet(vOne(x1->m70), 1, x1->m74), 2, x1->m78), 3, x1->m7c);
    m80 = vSet(vSet(vSet(vOne(x1->m20), 1, x1->m24), 2, x1->m28), 3, x1->m2c);
    mb0 = vSet(vSet(vSet(vOne(x1->m50), 1, x1->m54), 2, x1->m58), 3, x1->m5c);
    me0 = vSet(vSet(vSet(vOne(x1->m80), 1, x1->m84), 2, x1->m88), 3, x1->m8c);
    return this;
}
}

namespace at_1032030 {
struct C_1032030;
struct C_1032030_1;
struct C_1032030 {
    void f_1032030();
    C_1032030_1* m0;
    C_1032030_1* m8;
    char _10[0x8];
    std::__1::mutex m18;
};
struct C_1032030_1 {
    char _0[0x8];
    Owner* m8;
};
void C_1032030::f_1032030() {
    m18.lock();
    C_1032030_1* x22_1 = m0;
    C_1032030_1* x8_1 = m8;
    if (x8_1 != x22_1) {
        Owner* x21_1 = x8_1[-1].m8;
        C_1032030_1* x23_1 = x8_1 - 1;
        do {
            if (x21_1) {
                x21_1->__release_shared();
            }
            if (x23_1 == x22_1) {
                break;
            }
            x21_1 = x23_1[-1].m8;
            x23_1 = x23_1 - 1;
        } while (1);
    }
    m8 = x22_1;
    m18.unlock();
}
}

namespace at_1032330 {
struct C_1032330;
struct C_1032330_1;
struct C_1032330_2;
struct C_1032330_3;
struct C_1032330 {
    C_1032330_1* sub_10320f0(void*, void*);
    void sub_1032450(void*);
    void f_1032330(C_1032330_3* x1);
    char _0[0x8];
    unsigned long m8;
    unsigned long m10;
    std::__1::mutex m18;
};
struct C_1032330_1 {
    C_1032330_2* m0;
    Owner* m8;
};
struct C_1032330_2 {
    char _0[0x40];
    Owner* m40;
    void* m48;
    void* m50;
};
struct C_1032330_3 {
    C_1032330_2* m0;
    Owner* m8;
};
void C_1032330::f_1032330(C_1032330_3* x1) {
    Owner* x22_1;
    C_1032330_1* x23_1;
    C_1032330_2* x8_1;
    Owner* x8_6;
    m18.lock();
    x8_1 = x1->m0;
    x22_1 = x8_1->m40;
    if (x22_1) {
        x22_1->__add_shared();
    }
    x23_1 = sub_10320f0(x8_1->m48, x8_1->m50);
    if (x22_1) {
        x22_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        m18.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m8 == (unsigned long)x23_1) {
        if (*(__typeof__(x23_1)*)&m10 <= x23_1) {
            cw.on = true;
            sub_1032450(x1);
            cw.on = false;
        } else {
            x23_1->m0 = x1->m0;
            x8_6 = x1->m8;
            x23_1->m8 = x8_6;
            if (x8_6) {
                x8_6->__add_shared();
            }
            m8 = m8 + 16;
        }
    }
    m18.unlock();
}
}

namespace at_10328e0 {
struct C_10328e0_4;
struct C_10328e0;
struct C_10328e0_1;
struct C_10328e0_2;
struct C_10328e0_3;
struct C_10328e0_4 {
    void sub_1032800() noexcept;
    void* m0;
};
struct C_10328e0 {
    void f_10328e0() noexcept;
    void* m0;
    char _8[0x8];
    C_10328e0_2* m10;
    char _18[0x8];
    C_10328e0_3* m20;
    char _28[0x20];
    C_10328e0_1* m48;
    char _50[0x10];
    C_10328e0_4 m60;
    char _68[0x8];
    Owner* m70;
};
struct C_10328e0_1 {
    void sub_0fee220();
};
struct C_10328e0_2 {
    void sub_0173170() noexcept;
};
struct C_10328e0_3 {
    void sub_0173170() noexcept;
};
extern char data_1c472f8;
extern char data_1c473e0;
void C_10328e0::f_10328e0() noexcept {
    C_10328e0_1* x0_1;
    C_10328e0_2* x19_2;
    Owner* x20_1;
    C_10328e0_3* x20_2;
    m0 = &data_1c472f8;
    x0_1 = m48;
    auto cw_ = [&]() INLINE {
        m60.sub_1032800();
        m20->sub_0173170();
        m10->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->sub_0fee220();
        cw.on = false;
    }
    x20_1 = m70;
    m60.m0 = &data_1c473e0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m20;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    x19_2 = m10;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_1032a40 {
struct C_1032a40_7;
struct C_1032a40_6;
struct C_1032a40;
struct C_1032a40_1;
struct C_1032a40_2;
struct C_1032a40_3;
struct C_1032a40_4;
struct C_1032a40_8;
struct C_1032a40_5;
struct C_1032a40_7 {
    void sub_1033440();
};
struct C_1032a40_6 {
    void sub_1137bb0(void*);
};
struct C_1032a40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    unsigned sub_10332b0();
    void f_1032a40();
    C_1032a40_2* m8;
    char _10[0x8];
    C_1032a40_4* m18;
    char _20[0x8];
    C_1032a40_5* m28;
    C_1032a40_1* m30;
    C_1032a40_6 m38;
    char _39[0x27];
    C_1032a40_7 m60;
    char _61[0x91];
    unsigned char mf2;
    unsigned char mf3;
};
struct C_1032a40_1 {
    char _0[0x38];
    void* m38;
};
struct C_1032a40_2 {
    C_1032a40_3* m0;
};
struct C_1032a40_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*);
    char _8[0x60];
    void* m68;
};
struct C_1032a40_4 {
    C_1032a40_3* m0;
};
struct C_1032a40_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_1032a40_5 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_1032a40_8 m280;
};
void C_1032a40::f_1032a40() {
    C_1032a40_1* x1_2;
    C_1032a40_2* x8_1 = m8;
    if (x8_1) {
        C_1032a40_3* x8_2 = x8_1->m0;
        if (x8_2 && x8_2->m68) {
            v3();
            if (mf2 != 0) {
                C_1032a40_4* x8_7 = m18;
                mf3 = 0;
                if (!x8_7) {
                    C_1032a40_3* x0_2 = m8->m0;
                    x0_2->v3();
                } else {
                    mf3 = sub_10332b0() & 1;
                }
                m60.sub_1033440();
                C_1032a40_5* x8_11 = m28;
                unsigned x9_1 = x8_11->m26d;
                x8_11->m26d = 1;
                if (x9_1 == 0) {
                    itself(x8_11->m280).v6(0);
                }
                *(unsigned short*)((char*)this + 241) = 1;
            }
        }
        C_1032a40_2* x8_14 = m8;
        if (x8_14) {
            C_1032a40_3* x0_5 = x8_14->m0;
            if (!x0_5 || !x0_5->m68) {
                return;
            }
            C_1032a40_4* x8_16 = m18;
            if (!x8_16) {
                x1_2 = m30;
                x0_5->v7(x1_2);
                return;
            }
            if (mf3 != 0) {
                m38.sub_1137bb0(m30->m38);
                return;
            }
            x1_2 = m30;
            x0_5 = x8_16->m0;
            x0_5->v7(x1_2);
            return;
        }
        return;
    }
}
}

namespace at_1032b60 {
struct C_1032b60;
struct C_1032b60_1;
struct C_1032b60_2;
struct C_1032b60_3;
struct C_1032b60 {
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
    virtual float v10();
    void f_1032b60();
    C_1032b60_1* m8;
    char _10[0xe0];
    unsigned char mf0;
    char _f1[0x1];
    unsigned char mf2;
    char _f3[0x1];
    float mf4;
    unsigned mf8;
};
struct C_1032b60_1 {
    C_1032b60_2* m0;
};
struct C_1032b60_2 {
    char _0[0x8];
    C_1032b60_3* m8;
    char _10[0x58];
    void* m68;
};
struct C_1032b60_3 {
    float m0;
    float m4;
    float m8;
    float mc;
    void* m10;
    void* m18;
};
void C_1032b60::f_1032b60() {
    C_1032b60_1* x8_1 = m8;
    if (x8_1) {
        C_1032b60_2* x8_2 = x8_1->m0;
        if (x8_2 && x8_2->m68 && mf0 == 0) {
            if (mf2 == 0) {
                C_1032b60_3* x20_1 = x8_2->m8;
                float s3_1 = x20_1->m0;
                float s1_1 = x20_1->m4;
                float s2_1 = x20_1->m8;
                float s0_2 = s3_1 + x20_1->mc;
                [&]() INLINE noexcept { x20_1->m0 = ((float (*)(unsigned long, float, float, float, float))x20_1->m10)((unsigned long)x20_1->m18, s0_2, s1_1, s2_1, s3_1); }();
                mf2 = 1;
            }
            if (mf4 > v10()) {
                mf8 = mf8 + 1;
            }
            mf4 = v10();
        }
    }
}
}

namespace at_1032c30 {
struct C_1032c30;
struct C_1032c30_1;
struct C_1032c30_2;
struct C_1032c30_3;
struct C_1032c30 {
    unsigned f_1032c30();
    char _0[0x8];
    C_1032c30_1* m8;
};
struct C_1032c30_1 {
    C_1032c30_2* m0;
};
struct C_1032c30_2 {
    char _0[0x8];
    C_1032c30_3* m8;
};
struct C_1032c30_3 {
    char _0[0x10];
    void* m10;
};
void sub_11273c0();
unsigned C_1032c30::f_1032c30() {
    C_1032c30_1* x8_1 = m8;
    if (x8_1) {
        return (void*)x8_1->m0->m8->m10 == (void*)(void*)sub_11273c0;
    }
    return 0;
}
}

namespace at_1032c60 {
struct C_1032c60;
struct C_1032c60_1;
struct C_1032c60_2;
struct C_1032c60_3;
struct C_1032c60 {
    void f_1032c60(unsigned p1);
    char _0[0x8];
    C_1032c60_1* m8;
};
struct C_1032c60_1 {
    C_1032c60_3* m0;
};
struct C_1032c60_2 {
    char _0[0x10];
    void* m10;
};
struct C_1032c60_3 {
    char _0[0x8];
    C_1032c60_2* m8;
};
void sub_11273a0();
void sub_11273c0();
void C_1032c60::f_1032c60(unsigned p1) {
    void* x10_2;
    C_1032c60_1* x8_1 = m8;
    if (x8_1) {
        C_1032c60_2* x8_3 = x8_1->m0->m8;
        void* x9_1 = x8_3->m10;
        if (!((unsigned long)p1 >> 0 & 1)) {
            x10_2 = (void*)sub_11273a0;
            if (x9_1 != x10_2) {
                x8_3->m10 = x10_2;
                return;
            }
            return;
        }
        x10_2 = (void*)sub_11273c0;
        if (x9_1 == x10_2) {
            return;
        }
        x8_3->m10 = x10_2;
        return;
    }
}
}

namespace at_1032d70 {
struct C_1032d70;
struct C_1032d70_1;
struct C_1032d70_2;
struct C_1032d70_3;
struct C_1032d70 {
    void f_1032d70() noexcept;
    char _0[0x8];
    C_1032d70_1* m8;
};
struct C_1032d70_1 {
    C_1032d70_3* m0;
};
struct C_1032d70_2 {
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1032d70_3 {
    char _0[0x8];
    C_1032d70_2* m8;
};
void C_1032d70::f_1032d70() noexcept {
    C_1032d70_1* x8_1 = m8;
    if (x8_1) {
        C_1032d70_2* x19_1 = x8_1->m0->m8;
        float s1_1 = x19_1->m4;
        float s2_1 = x19_1->m8;
        void* x8_3 = x19_1->m10;
        void* x0_1 = x19_1->m18;
        x19_1->m0 = ((float (*)(unsigned long, float, float, float))x8_3)((unsigned long)x0_1, fundef, s1_1, s2_1);
    }
}
}

namespace at_1032db0 {
struct C_1032db0;
struct C_1032db0_1;
struct C_1032db0_2;
struct C_1032db0_3;
struct C_1032db0 {
    float f_1032db0();
    char _0[0x8];
    C_1032db0_1* m8;
};
struct C_1032db0_1 {
    C_1032db0_2* m0;
};
struct C_1032db0_2 {
    char _0[0x8];
    C_1032db0_3* m8;
};
struct C_1032db0_3 {
    float m0;
};
float C_1032db0::f_1032db0() {
    C_1032db0_1* x8_1 = m8;
    if (x8_1) {
        return x8_1->m0->m8->m0;
    }
    return 0.0f;
}
}

namespace at_1032dd0 {
struct C_1032dd0;
struct C_1032dd0_1;
struct C_1032dd0_2;
struct C_1032dd0_3;
struct C_1032dd0 {
    float f_1032dd0();
    char _0[0x8];
    C_1032dd0_1* m8;
};
struct C_1032dd0_1 {
    C_1032dd0_2* m0;
};
struct C_1032dd0_2 {
    char _0[0x8];
    C_1032dd0_3* m8;
};
struct C_1032dd0_3 {
    char _0[0x8];
    float m8;
};
float C_1032dd0::f_1032dd0() {
    C_1032dd0_1* x8_1 = m8;
    if (x8_1) {
        return x8_1->m0->m8->m8;
    }
    return 0.0f;
}
}

namespace at_1032df0 {
struct C_1032df0;
struct C_1032df0_1;
struct C_1032df0_2;
struct C_1032df0_3;
struct C_1032df0 {
    void f_1032df0(float s0);
    char _0[0x8];
    C_1032df0_1* m8;
};
struct C_1032df0_1 {
    C_1032df0_2* m0;
};
struct C_1032df0_2 {
    char _0[0x8];
    C_1032df0_3* m8;
};
struct C_1032df0_3 {
    char _0[0xc];
    float mc;
};
void C_1032df0::f_1032df0(float s0) {
    C_1032df0_1* x8_1 = m8;
    if (x8_1) {
        x8_1->m0->m8->mc = s0;
    }
}
}

namespace at_1032e10 {
struct C_1032e10;
struct C_1032e10_1;
struct C_1032e10_2;
struct C_1032e10_3;
struct C_1032e10 {
    float f_1032e10();
    char _0[0x8];
    C_1032e10_1* m8;
};
struct C_1032e10_1 {
    C_1032e10_2* m0;
};
struct C_1032e10_2 {
    char _0[0x8];
    C_1032e10_3* m8;
};
struct C_1032e10_3 {
    char _0[0xc];
    float mc;
};
float C_1032e10::f_1032e10() {
    C_1032e10_1* x8_1 = m8;
    if (x8_1) {
        return x8_1->m0->m8->mc;
    }
    return 0.0f;
}
}

namespace at_1032e30 {
struct C_1032e30;
struct C_1032e30_1;
struct C_1032e30_2;
struct C_1032e30_3;
struct C_1032e30_4;
struct C_1032e30_6;
struct C_1032e30_5;
struct C_1032e30 {
    C_1032e30_1 f_1032e30();
    char _0[0x8];
    C_1032e30_2* m8;
};
struct C_1032e30_1 {
    C_1032e30_1() {}
    C_1032e30_1(const C_1032e30_1&);
    void* m0;
    void* m8;
};
struct C_1032e30_2 {
    C_1032e30_3* m0;
};
struct C_1032e30_3 {
    char _0[0x68];
    C_1032e30_4* m68;
};
struct C_1032e30_4 {
    char _0[0x8];
    C_1032e30_5* m8;
};
struct C_1032e30_6 {
};
struct C_1032e30_5 {
    char _0[0x2];
    C_1032e30_6 m2;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_1703a6c;
C_1032e30_1 C_1032e30::f_1032e30() {
    void* x0_2;
    void* x20_1;
    C_1032e30_1 result;
    C_1032e30_2* x8_1 = m8;
    if (x8_1) {
        x20_1 = &x8_1->m0->m68->m8->m2;
        x0_2 = (void*)(__builtin_strlen((char*)x20_1));
    } else {
        x0_2 = nullptr;
        x20_1 = &data_1703a6c;
    }
    result.m0 = x20_1;
    result.m8 = x0_2;
    return result;
}
}

namespace at_1032ef0 {
struct C_1032ef0;
struct C_1032ef0_1;
struct C_1032ef0 {
    void f_1032ef0(C_1032ef0_1* x1, float s0);
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    char _28[0x30];
    float m58;
    unsigned m5c;
    char _60[0x8];
    void* m68;
    Owner* m70;
    char _78[0x8];
    Wide m80;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    char _b0[0x34];
    unsigned char me4;
    char _e5[0xf];
    unsigned mf4;
    unsigned mf8;
};
struct C_1032ef0_1 {
    void* m0;
    Owner* m8;
};
void C_1032ef0::f_1032ef0(C_1032ef0_1* x1, float s0) {
    Owner* x20_2;
    Owner* x21_1;
    Owner* x21_2;
    Owner* x21_3;
    Owner* x8_1;
    void* x8_2;
    void* x9_1;
    if (s0 > 0.0f) {
        x9_1 = m8;
        x8_1 = m10;
        if (x8_1) {
            x8_1->__add_shared();
        }
        x21_1 = m20;
        m18 = x9_1;
        m20 = x8_1;
        if (x21_1) {
            x21_1->__release_shared();
        }
L1032f40:;
        x8_2 = x1->m0;
    } else {
        goto L1032f40;
    }
    x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = m10;
    m8 = x8_2;
    m10 = x20_2;
    if (x21_2) {
        x21_2->__release_shared();
        x8_2 = m8;
        x20_2 = m10;
    }
    m58 = s0;
    m5c = 0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    x21_3 = m70;
    m68 = x8_2;
    m70 = x20_2;
    if (x21_3) {
        x21_3->__release_shared();
    }
    put16(m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m98 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    m90 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    ma8 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    ma0 = *(void**)&nn::util::Vector3f::ConstantOne;
    me4 = 0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    mf4 = 0;
    mf8 = 0;
    *(unsigned short*)((char*)this + 241) = 256;
}
}

namespace at_1033110 {
struct C_1033110 {
    void f_1033110(unsigned p1);
    char _0[0x8];
    void* m8;
    Owner* m10;
    char _18[0x50];
    void* m68;
    Owner* m70;
    char _78[0x8];
    Wide m80;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    char _b0[0x34];
    unsigned char me4;
    char _e5[0x7];
    unsigned char mec;
};
void C_1033110::f_1033110(unsigned p1) {
    void* x8_1 = m8;
    Owner* x19_1 = m10;
    if (x19_1) {
        x19_1->__add_shared();
        mec = p1 & 1;
        x19_1->__add_shared();
        x19_1->__add_shared();
    } else {
        mec = p1 & 1;
    }
    Owner* x21_1 = m70;
    m68 = x8_1;
    m70 = x19_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    put16(m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m98 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    m90 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    ma8 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    ma0 = *(void**)&nn::util::Vector3f::ConstantOne;
    me4 = 0;
    if (x19_1) {
        x19_1->__release_shared();
        x19_1->__release_shared();
    }
}
}

namespace at_1034300 {
struct C_1034300;
struct C_1034300_1;
struct C_1034300 {
    void f_1034300() noexcept;
    char _0[0x18];
    C_1034300_1* m18;
};
struct C_1034300_1 {
    void sub_1034230();
};
void C_1034300::f_1034300() noexcept {
    m18->sub_1034230();
}
}

namespace at_1034330 {
struct C_1034330_2;
struct C_1034330;
struct C_1034330_1;
struct C_1034330_2 {
    void sub_1034c00() noexcept;
};
struct C_1034330 {
    void f_1034330() noexcept;
    void* m0;
    char _8[0x18];
    C_1034330_2 m20;
    char _21[0x27];
    C_1034330_1* m48;
};
struct C_1034330_1 {
    void sub_0fee220();
};
extern char data_1c47438;
void C_1034330::f_1034330() noexcept {
    C_1034330_1* x0_1;
    m0 = &data_1c47438;
    x0_1 = m48;
    auto cw_ = [&]() INLINE {
        m20.sub_1034c00();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->sub_0fee220();
        cw.on = false;
    }
    m20.sub_1034c00();
}
}

namespace at_10344e0 {
struct C_10344e0;
struct C_10344e0_1;
struct C_10344e0_2;
struct C_10344e0 {
    void f_10344e0();
    char _0[0x20];
    C_10344e0_1* m20;
    C_10344e0_1* m28;
};
struct C_10344e0_1 {
    C_10344e0_2* m0;
};
struct C_10344e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_10344e0::f_10344e0() {
    C_10344e0_1* x20_1 = m20;
    while (x20_1 != m28) {
        C_10344e0_2* x0_1 = x20_1->m0;
        x20_1 = x20_1 + 1;
        x0_1->v3();
    }
}
}

namespace at_1034530 {
struct C_1034530;
struct C_1034530_1;
struct C_1034530_2;
struct C_1034530 {
    unsigned f_1034530();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034530_2* m20;
};
struct C_1034530_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
struct C_1034530_2 {
    C_1034530_1* m0;
};
unsigned C_1034530::f_1034530() {
    if ((int)m18 >= 1) {
        C_1034530_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v4();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034560 {
struct C_1034560;
struct C_1034560_1;
struct C_1034560_2;
struct C_1034560 {
    unsigned f_1034560();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034560_2* m20;
};
struct C_1034560_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_1034560_2 {
    C_1034560_1* m0;
};
unsigned C_1034560::f_1034560() {
    if ((int)m18 >= 1) {
        C_1034560_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v5();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034590 {
struct C_1034590;
struct C_1034590_1;
struct C_1034590 {
    void f_1034590(unsigned p1);
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    unsigned long m20;
};
struct C_1034590_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
void C_1034590::f_1034590(unsigned p1) {
    unsigned x8_1 = m18;
    unsigned long x21_1 = 0;
    while ((long)x21_1 < (long)(int)x8_1) {
        C_1034590_1* x0_1 = *(C_1034590_1**)((char*)m20 + (x21_1 << 3));
        if (x0_1) {
            x0_1->v6(p1 & 1);
            x8_1 = m18;
        }
        x21_1 = x21_1 + 1;
    }
}
}

namespace at_1034600 {
struct C_1034600;
struct C_1034600_1;
struct C_1034600_2;
struct C_1034600 {
    unsigned f_1034600();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034600_2* m20;
};
struct C_1034600_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
};
struct C_1034600_2 {
    C_1034600_1* m0;
};
unsigned C_1034600::f_1034600() {
    if ((int)m18 >= 1) {
        C_1034600_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v7();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034630 {
struct C_1034630;
struct C_1034630_1;
struct C_1034630_2;
struct C_1034630 {
    unsigned f_1034630(void* x1);
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034630_2* m20;
};
struct C_1034630_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(void*);
};
struct C_1034630_2 {
    C_1034630_1* m0;
};
unsigned C_1034630::f_1034630(void* x1) {
    if ((int)m18 >= 1) {
        C_1034630_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v8(x1);
        }
        return 0;
    }
    return 0;
}
}

namespace at_10346d0 {
struct C_10346d0;
struct C_10346d0_1;
struct C_10346d0_2;
struct C_10346d0 {
    float f_10346d0();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_10346d0_2* m20;
};
struct C_10346d0_1 {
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
    virtual float v10();
};
struct C_10346d0_2 {
    C_10346d0_1* m0;
};
float C_10346d0::f_10346d0() {
    if ((int)m18 >= 1) {
        C_10346d0_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v10();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1034700 {
struct C_1034700;
struct C_1034700_1;
struct C_1034700_2;
struct C_1034700 {
    float f_1034700();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034700_2* m20;
};
struct C_1034700_1 {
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
    virtual float v11();
};
struct C_1034700_2 {
    C_1034700_1* m0;
};
float C_1034700::f_1034700() {
    if ((int)m18 >= 1) {
        C_1034700_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v11();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_10347a0 {
struct C_10347a0;
struct C_10347a0_1;
struct C_10347a0_2;
struct C_10347a0 {
    float f_10347a0();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_10347a0_2* m20;
};
struct C_10347a0_1 {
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
    virtual float v13();
};
struct C_10347a0_2 {
    C_10347a0_1* m0;
};
float C_10347a0::f_10347a0() {
    if ((int)m18 >= 1) {
        C_10347a0_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v13();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1034810 {
struct C_1034810;
struct C_1034810_1;
struct C_1034810 {
    void f_1034810();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    unsigned long m20;
    char _28[0x30];
    unsigned char m58;
};
struct C_1034810_1 {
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
};
void C_1034810::f_1034810() {
    m58 = 1;
    if ((int)m18 >= 1) {
        unsigned long x20_1 = 0;
        do {
            (*(C_1034810_1**)((char*)m20 + (x20_1 << 3)))->v15();
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)m18);
    }
}
}

namespace at_1034870 {
struct C_1034870;
struct C_1034870_1;
struct C_1034870 {
    void f_1034870();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    unsigned long m20;
    char _28[0x30];
    unsigned char m58;
};
struct C_1034870_1 {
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
};
void C_1034870::f_1034870() {
    unsigned t1 = m18;
    m58 = 0;
    if ((int)t1 >= 1) {
        unsigned long x20_1 = 0;
        do {
            (*(C_1034870_1**)((char*)m20 + (x20_1 << 3)))->v16();
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)m18);
    }
}
}

namespace at_10348e0 {
struct C_10348e0;
struct C_10348e0_1;
struct C_10348e0_2;
struct C_10348e0 {
    unsigned f_10348e0();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_10348e0_2* m20;
};
struct C_10348e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
};
struct C_10348e0_2 {
    C_10348e0_1* m0;
};
unsigned C_10348e0::f_10348e0() {
    if ((int)m18 >= 1) {
        C_10348e0_1* x0_1 = m20->m0;
        if (x0_1) {
            x0_1 = (C_10348e0_1*)(x0_1->v7() != 0);
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_1034ac0 {
struct C_1034ac0;
struct C_1034ac0_1;
struct C_1034ac0_2;
struct C_1034ac0 {
    unsigned f_1034ac0(void* x1);
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034ac0_2* m20;
};
struct C_1034ac0_1 {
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
    virtual unsigned v21(void*);
};
struct C_1034ac0_2 {
    C_1034ac0_1* m0;
};
unsigned C_1034ac0::f_1034ac0(void* x1) {
    if ((int)m18 >= 1) {
        C_1034ac0_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v21(x1);
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034af0 {
struct C_1034af0;
struct C_1034af0_1;
struct C_1034af0_2;
struct C_1034af0 {
    unsigned f_1034af0();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034af0_2* m20;
};
struct C_1034af0_1 {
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
    virtual unsigned v22();
};
struct C_1034af0_2 {
    C_1034af0_1* m0;
};
unsigned C_1034af0::f_1034af0() {
    if ((int)m18 >= 1) {
        C_1034af0_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v22();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034b20 {
struct C_1034b20;
struct C_1034b20_1;
struct C_1034b20_2;
struct C_1034b20 {
    void f_1034b20(unsigned p1);
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034b20_2* m20;
};
struct C_1034b20_1 {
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
    virtual void v23(unsigned);
};
struct C_1034b20_2 {
    C_1034b20_1* m0;
};
void C_1034b20::f_1034b20(unsigned p1) {
    if ((int)m18 >= 1) {
        C_1034b20_1* x0_1 = m20->m0;
        if (x0_1) {
            x0_1->v23(p1 & 1);
            return;
        }
        return;
    }
}
}

namespace at_1034b50 {
struct C_1034b50;
struct C_1034b50_1;
struct C_1034b50_2;
struct C_1034b50 {
    unsigned f_1034b50();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034b50_2* m20;
};
struct C_1034b50_1 {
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
    virtual unsigned v24();
};
struct C_1034b50_2 {
    C_1034b50_1* m0;
};
unsigned C_1034b50::f_1034b50() {
    if ((int)m18 >= 1) {
        C_1034b50_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v24();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1034b80 {
struct C_1034b80;
struct C_1034b80_1;
struct C_1034b80_2;
struct C_1034b80 {
    void f_1034b80();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034b80_2* m20;
};
struct C_1034b80_1 {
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
};
struct C_1034b80_2 {
    C_1034b80_1* m0;
};
void C_1034b80::f_1034b80() {
    if ((int)m18 >= 1) {
        C_1034b80_1* x0_1 = m20->m0;
        if (x0_1) {
            x0_1->v25();
            return;
        }
        return;
    }
}
}

namespace at_1034bb0 {
struct C_1034bb0;
struct C_1034bb0_1;
struct C_1034bb0_2;
struct C_1034bb0 {
    void* f_1034bb0();
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_1034bb0_2* m20;
};
struct C_1034bb0_1 {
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
    virtual void* v26();
};
struct C_1034bb0_2 {
    C_1034bb0_1* m0;
};
extern char data_1cc6e10;
LOCAL void* C_1034bb0::f_1034bb0() {
    if ((int)m18 >= 1) {
        C_1034bb0_1* x0_1 = m20->m0;
        if (x0_1) {
            return x0_1->v26();
        }
        return &data_1cc6e10;
    }
    return &data_1cc6e10;
}
}

namespace at_1034c00 {
struct C_1034c00;
struct C_1034c00_1;
struct C_1034c00_2;
struct C_1034c00 {
    void f_1034c00() noexcept;
    C_1034c00_1* m0;
    C_1034c00_1* m8;
};
struct C_1034c00_1 {
    C_1034c00_2* m0;
};
struct C_1034c00_2 {
    virtual void v0();
    void sub_0fee220();
};
void C_1034c00::f_1034c00() noexcept {
    C_1034c00_1* x21_1 = m0;
    if (x21_1) {
        C_1034c00_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = (C_1034c00_1*)((char*)x22_1 - 8);
            C_1034c00_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                x20_1->v0();
                x20_1->sub_0fee220();
            }
        }
        C_1034c00_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_10352e0 {
struct C_10352e0;
struct C_10352e0_1;
struct C_10352e0 {
    void f_10352e0() noexcept;
    void* m0;
    void* m8;
    void* m10;
};
struct C_10352e0_1 {
    virtual void v0();
    void sub_0fee220();
};
void C_10352e0::f_10352e0() noexcept {
    void* x21_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x21_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_10352e0_1* x20_1 = *(C_10352e0_1**)((char*)x8_1 - 8);
        *(C_10352e0_1**)((char*)x8_1 - 8) = nullptr;
        if (x20_1) {
            x20_1->v0();
            x20_1->sub_0fee220();
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_1035370 {
struct C_1035370;
struct C_1035370_1;
struct C_1035370_2;
struct C_1035370_3;
struct C_1035370 {
    void f_1035370(unsigned p1, C_1035370_3* x2);
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    unsigned long m20;
};
struct C_1035370_1 {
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
    virtual void v20(void*, void*);
};
struct C_1035370_2 {
    void* m0;
    Owner* m8;
};
struct C_1035370_3 {
    void* m0;
    Owner* m8;
};
void C_1035370::f_1035370(unsigned p1, C_1035370_3* x2) {
    C_1035370_1* x0_1;
    unsigned long x1;
    Owner* x19_1;
    Owner* x8_4;
    C_1035370_2 fr0;
    x1 = p1;
    if (!(x1 >> 31 & 1) && (int)m18 > (int)x1) {
        x0_1 = *(C_1035370_1**)((char*)m20 + ((long)(int)x1 << 3));
        fr0.m0 = x2->m0;
        x8_4 = x2->m8;
        fr0.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_1->v20(&fr0, x2);
        c4.on = false;
        }
        x19_1 = fr0.m8;
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_1035b60 {
struct C_1035b60_4;
struct C_1035b60;
struct C_1035b60_1;
struct C_1035b60_2;
struct C_1035b60_5;
struct C_1035b60_3;
struct C_1035b60_4 {
    void sub_1033440();
};
struct C_1035b60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    unsigned sub_10332b0();
    void f_1035b60();
    C_1035b60_1* m8;
    char _10[0x8];
    void* m18;
    char _20[0x8];
    C_1035b60_3* m28;
    char _30[0x30];
    C_1035b60_4 m60;
    char _61[0x91];
    unsigned char mf2;
    unsigned char mf3;
};
struct C_1035b60_1 {
    C_1035b60_2* m0;
};
struct C_1035b60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    char _8[0x60];
    void* m68;
};
struct C_1035b60_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_1035b60_3 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_1035b60_5 m280;
};
void C_1035b60::f_1035b60() {
    C_1035b60_1* x8_1 = m8;
    if (x8_1) {
        C_1035b60_2* x8_2 = x8_1->m0;
        if (x8_2 && x8_2->m68) {
            v3();
            if (mf2 != 0) {
                void* x8_7 = m18;
                mf3 = 0;
                if (!x8_7) {
                    m8->m0->v3();
                } else {
                    mf3 = sub_10332b0() & 1;
                }
                m60.sub_1033440();
                C_1035b60_3* x8_11 = m28;
                unsigned x9_1 = x8_11->m26d;
                x8_11->m26d = 1;
                if (x9_1 == 0) {
                    itself(x8_11->m280).v6(0);
                }
                *(unsigned short*)((char*)this + 241) = 1;
            }
        }
    }
}
}

namespace at_1035ee0 {
struct C_1035ee0;
struct C_1035ee0_1;
struct C_1035ee0_2;
struct C_1035ee0_3;
struct C_1035ee0 {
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
    virtual C_1035ee0_1* v19(unsigned, unsigned);
    void sub_1035f50(unsigned, unsigned);
    void f_1035ee0(unsigned long x1, unsigned p2);
};
struct C_1035ee0_1 {
    char _0[0x38];
    C_1035ee0_2* m38;
};
struct C_1035ee0_2 {
    C_1035ee0_3* m0;
};
struct C_1035ee0_3 {
    unsigned sub_0fddc00(unsigned long);
};
void C_1035ee0::f_1035ee0(unsigned long x1, unsigned p2) {
    unsigned long x2 = p2;
    unsigned x0_3 = v19((unsigned)x1, (unsigned)x2)->m38->m0->sub_0fddc00(x1);
    if (!(x0_3 >> 31 & 1)) {
        sub_1035f50(x0_3, (unsigned)x2 & 1);
        return;
    }
}
}

namespace at_1039890 {
struct C_1039890_0;
struct C_1039890_1;
struct C_1039890_0 {
    char _0[0x51];
    unsigned char m51;
    char _52[0x5];
    unsigned char m57;
    unsigned char m58;
};
struct C_1039890_1 {
    C_1039890_0* m0;
};
unsigned long f_1039890(void* x0, C_1039890_1* x1) {
    C_1039890_0* x8_1 = x1->m0;
    unsigned long x9_2 = x8_1->m51 != 0;
    unsigned long x8_3 = x8_1->m57 != 0;
    x8_3 = x8_1->m58 != 0;
    return (((x9_2 << 14 & 0xffffffffffffdffful | (x9_2 & 1) << 13) & 0xffffffffffbffffful | ((unsigned long)(x8_1->m57 != 0) & 1) << 22) & 0xffffffffffeffffful | (x8_3 & 1) << 20) & 0xffffffffffdffffful | (x8_3 & 1) << 21 | 121;
}
}

namespace at_103a210 {
struct C_103a210_0;
struct C_103a210_1;
struct C_103a210_0 {
    void sub_1031430(void*);
};
struct C_103a210_1 {
    char _0[0xc0];
    void* mc0;
};
void f_103a210(void* x0, C_103a210_0* x1, C_103a210_1* x2) {
    x1->sub_1031430(x2->mc0);
}
}

namespace at_103b300 {
struct C_103b300 {
    void* f_103b300(unsigned long x1);
    void* m0;
    void* m8;
    unsigned long m10;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv");
void* C_103b300::f_103b300(unsigned long x1) {
    if (!(x1 >> 63 & 1)) {
        unsigned long x20_1 = (unsigned long)(((unsigned long)((char*)x1 - 1) >> 6) + 1);
        void* x0_2 = ::operator new(x20_1 << 3);
        m0 = x0_2;
        m8 = nullptr;
        m10 = x20_1;
        return x0_2;
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(this);
}
}

namespace at_103bad0 {
struct C_103bad0;
struct C_103bad0_1;
struct C_103bad0_2;
struct C_103bad0 {
    void f_103bad0() noexcept;
    C_103bad0_1* m0;
    C_103bad0_1* m8;
};
struct C_103bad0_1 {
    C_103bad0_2* m0;
};
struct C_103bad0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_0fee220();
};
void C_103bad0::f_103bad0() noexcept {
    C_103bad0_1* x21_1 = m0;
    if (x21_1) {
        C_103bad0_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = (C_103bad0_1*)((char*)x22_1 - 8);
            C_103bad0_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                x20_1->v2();
                x20_1->sub_0fee220();
            }
        }
        C_103bad0_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_103bed0 {
struct C_103bed0 {
    void sub_0fdde10(unsigned, unsigned, void*);
    void f_103bed0(unsigned p1, void* x2);
    char _0[0x30];
    unsigned short m30;
};
void C_103bed0::f_103bed0(unsigned p1, void* x2) {
    unsigned x23_1 = m30;
    if (x23_1 != 0) {
        unsigned x22_1 = 0;
        do {
            sub_0fdde10(x22_1, p1, x2);
            x22_1 = x22_1 + 1;
        } while (x23_1 != x22_1);
    }
}
}

namespace at_103bf30 {
struct C_103bf30_2;
struct C_103bf30;
struct C_103bf30_3;
struct C_103bf30_1;
struct C_103bf30_2 {
    void sub_0057290(unsigned);
};
struct C_103bf30 {
    void f_103bf30(unsigned p1);
    char _0[0x1a8];
    C_103bf30_2 m1a8;
    char _1a9[0x7];
    C_103bf30_1* m1b0;
    C_103bf30_1* m1b8;
};
struct C_103bf30_3 {
};
struct C_103bf30_1 {
    unsigned m0;
    C_103bf30_3 m4;
};
LOCAL void C_103bf30::f_103bf30(unsigned p1) {
    unsigned long x1 = p1;
    C_103bf30_1* x8_1 = m1b0;
    if (x8_1 != m1b8) {
        x8_1->m0 = (unsigned)x1;
        m1b0 = (C_103bf30_1*)&m1b0->m4;
        return;
    }
    m1a8.sub_0057290((unsigned)x1);
}
}

namespace at_103c700 {
struct C_103c700;
struct C_103c700_1;
struct C_103c700 {
    void f_103c700();
    void* m0;
    char _8[0x18];
    C_103c700_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_103c700_1 {
    void sub_103c5e0();
};
extern char data_1c478c8;
void C_103c700::f_103c700() {
    m0 = &data_1c478c8;
    m38.~recursive_mutex();
    m20->sub_103c5e0();
    ::operator delete(this);
}
}

}
// family 0x1031f00 _ZN3per10at_1031f009C_1031f009f_1031f00EPNS0_11C_1031f00_1E
// family 0x1032030 _ZN3per10at_10320309C_10320309f_1032030Ev
// family 0x1032330 _ZN3per10at_10323309C_10323309f_1032330EPNS0_11C_1032330_3E
// family 0x10328e0 _ZN3per10at_10328e09C_10328e09f_10328e0Ev
// family 0x1032a40 _ZN3per10at_1032a409C_1032a409f_1032a40Ev
// family 0x1032b60 _ZN3per10at_1032b609C_1032b609f_1032b60Ev
// family 0x1032c30 _ZN3per10at_1032c309C_1032c309f_1032c30Ev
// family 0x1032c60 _ZN3per10at_1032c609C_1032c609f_1032c60Ej
// family 0x1032d70 _ZN3per10at_1032d709C_1032d709f_1032d70Ev
// family 0x1032db0 _ZN3per10at_1032db09C_1032db09f_1032db0Ev
// family 0x1032dd0 _ZN3per10at_1032dd09C_1032dd09f_1032dd0Ev
// family 0x1032df0 _ZN3per10at_1032df09C_1032df09f_1032df0Ef
// family 0x1032e10 _ZN3per10at_1032e109C_1032e109f_1032e10Ev
// family 0x1032e30 _ZN3per10at_1032e309C_1032e309f_1032e30Ev
// family 0x1032ef0 _ZN3per10at_1032ef09C_1032ef09f_1032ef0EPNS0_11C_1032ef0_1Ef
// family 0x1033110 _ZN3per10at_10331109C_10331109f_1033110Ej
// family 0x1034300 _ZN3per10at_10343009C_10343009f_1034300Ev
// family 0x1034330 _ZN3per10at_10343309C_10343309f_1034330Ev
// family 0x10344e0 _ZN3per10at_10344e09C_10344e09f_10344e0Ev
// family 0x1034530 _ZN3per10at_10345309C_10345309f_1034530Ev
// family 0x1034560 _ZN3per10at_10345609C_10345609f_1034560Ev
// family 0x1034590 _ZN3per10at_10345909C_10345909f_1034590Ej
// family 0x1034600 _ZN3per10at_10346009C_10346009f_1034600Ev
// family 0x1034630 _ZN3per10at_10346309C_10346309f_1034630EPv
// family 0x10346d0 _ZN3per10at_10346d09C_10346d09f_10346d0Ev
// family 0x1034700 _ZN3per10at_10347009C_10347009f_1034700Ev
// family 0x10347a0 _ZN3per10at_10347a09C_10347a09f_10347a0Ev
// family 0x1034810 _ZN3per10at_10348109C_10348109f_1034810Ev
// family 0x1034870 _ZN3per10at_10348709C_10348709f_1034870Ev
// family 0x10348e0 _ZN3per10at_10348e09C_10348e09f_10348e0Ev
// family 0x1034ac0 _ZN3per10at_1034ac09C_1034ac09f_1034ac0EPv
// family 0x1034af0 _ZN3per10at_1034af09C_1034af09f_1034af0Ev
// family 0x1034b20 _ZN3per10at_1034b209C_1034b209f_1034b20Ej
// family 0x1034b50 _ZN3per10at_1034b509C_1034b509f_1034b50Ev
// family 0x1034b80 _ZN3per10at_1034b809C_1034b809f_1034b80Ev
// family 0x1034bb0 _ZN3per10at_1034bb09C_1034bb09f_1034bb0Ev
// family 0x1034c00 _ZN3per10at_1034c009C_1034c009f_1034c00Ev
// family 0x10352e0 _ZN3per10at_10352e09C_10352e09f_10352e0Ev
// family 0x1035370 _ZN3per10at_10353709C_10353709f_1035370EjPNS0_11C_1035370_3E
// family 0x1035b60 _ZN3per10at_1035b609C_1035b609f_1035b60Ev
// family 0x1035ee0 _ZN3per10at_1035ee09C_1035ee09f_1035ee0Emj
// family 0x1039890 _ZN3per10at_10398909f_1039890EPvPNS0_11C_1039890_1E
// family 0x103a210 _ZN3per10at_103a2109f_103a210EPvPNS0_11C_103a210_0EPNS0_11C_103a210_1E
// family 0x103b300 _ZN3per10at_103b3009C_103b3009f_103b300Em
// family 0x103bad0 _ZN3per10at_103bad09C_103bad09f_103bad0Ev
// family 0x103bed0 _ZN3per10at_103bed09C_103bed09f_103bed0EjPv
// family 0x103bf30 _ZN3per10at_103bf309C_103bf309f_103bf30Ej
// family 0x103c700 _ZN3per10at_103c7009C_103c7009f_103c700Ev
