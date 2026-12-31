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
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_260280 {
struct C_260280;
struct C_260280_1;
struct C_260280_2;
struct C_260280_3;
struct C_260280_7;
struct C_260280_4;
struct C_260280_5;
struct C_260280_6;
struct C_260280 {
    void f_260280();
    char _0[0x1180];
    C_260280_4* m1180;
    C_260280* m1188;
    char _1190[0x28];
    void* m11b8;
};
struct C_260280_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_260280_4* m0;
    C_260280* m8;
    char _10[0x10];
    C_260280_6* m20;
    char _28[0x8];
};
struct C_260280_2 {
    void* m0;
    unsigned long m8;
};
struct C_260280_3 {
    C_260280_4* m0;
    C_260280* m8;
    char _10[0x10];
    C_260280_5* m20;
    char _28[0x8];
};
struct C_260280_7 {
};
struct C_260280_4 {
    char _0[0x80];
    C_260280_7 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0xa5];
    unsigned char m171;
};
struct C_260280_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_260280_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_16bd041;
extern C_260280_4 data_1b6efa8;
void C_260280::f_260280() {
    C_260280_1 fr40;
    C_260280_2 fr30;
    C_260280_3 fr0;
    fr30.m0 = &data_16bd041;
    fr30.m8 = 26;
    fr40.sub_0169080(this, &fr30, m11b8);
    C_260280_4* x8_4 = fr40.m0;
    C_260280* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_260280* x20_1 = m1188;
    m1180 = x8_4;
    m1188 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_260280* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    C_260280_4* x8_5 = m1180;
    x8_5->mca = x8_5->mca | 8;
    C_260280_4* x8_6 = m1180;
    x8_6->mca = x8_6->mca | 16;
    C_260280_4* x8_7 = m1180;
    x8_7->mca = x8_7->mca | 32;
    C_260280_4* x8_8 = m1180;
    x8_8->mca = x8_8->mca | 64;
    C_260280_4* x8_9 = m1180;
    x8_9->mca = x8_9->mca | 128;
    C_260280_4* x8_10 = m1180;
    x8_10->mca = x8_10->mca | 256;
    C_260280_4* x8_11 = m1180;
    x8_11->mca = x8_11->mca | 512;
    C_260280_4* x8_12 = m1180;
    x8_12->mca = x8_12->mca | 1024;
    C_260280_4* x8_13 = m1180;
    x8_13->mca = x8_13->mca | 2048;
    C_260280_4* x8_14 = m1180;
    x8_14->mca = x8_14->mca | 2;
    m1180->m171 = 0;
    void* x1_2 = &m1180->m80;
    fr0.m0 = &data_1b6efa8;
    fr0.m8 = this;
    fr0.m20 = (C_260280_5*)&fr0;
    fr40.m20 = (C_260280_6*)&fr40;
    fr40.m0 = &data_1b6efa8;
    fr40.m8 = this;
    fr40.sub_0169730(x1_2);
    C_260280_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_260280_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
}
}

namespace at_260670 {
struct C_260670;
struct C_260670_1;
struct C_260670_3;
struct C_260670_2;
struct C_260670 {
    void f_260670();
    char _0[0x8];
    C_260670_2* m8;
    Owner* m10;
};
struct C_260670_1 {
    void sub_02572d0();
};
struct C_260670_3 {
    void sub_0259ed0(unsigned);
};
struct C_260670_2 {
    char _0[0xff0];
    C_260670_3 mff0;
};
LOCAL void C_260670::f_260670() {
    C_260670_1* x19_1;
    Owner* x0_1 = m10;
    if (x0_1) {
        C_260670_1* x0_2 = (C_260670_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_260670_2* x8_1 = m8;
            if (x8_1) {
                x8_1->mff0.sub_0259ed0(3);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_02572d0();
}
}

namespace at_260d90 {
struct C_260d90;
struct C_260d90_1;
struct C_260d90_2;
struct C_260d90_3;
struct C_260d90_4;
struct C_260d90 {
    void f_260d90();
    char _0[0x1190];
    C_260d90_3* m1190;
    char _1198[0x8];
    unsigned char m11a0;
    char _11a1[0x7];
    unsigned m11a8;
};
struct C_260d90_1 {
    void* m0;
    unsigned long m8;
};
struct C_260d90_2 {
    void* m0;
    unsigned long m8;
};
struct C_260d90_3 {
    char _0[0x58];
    C_260d90_4* m58;
};
struct C_260d90_4 {
    void sub_10d4ee0(void*, void*);
};
void sub_025f2c0(unsigned);
extern char data_16c0f14;
extern char data_16dc7b9;
void C_260d90::f_260d90() {
    C_260d90_1 fr10;
    C_260d90_2 fr0;
    C_260d90_3* x8_1 = m1190;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    C_260d90_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m11a8 = 0;
    sub_025f2c0(m11a0);
}
}

namespace at_260e10 {
struct C_260e10_1;
struct C_260e10;
struct C_260e10_1 {
    void sub_0259ed0(unsigned);
};
struct C_260e10 {
    void sub_0260e60();
    void f_260e10();
    char _0[0xff0];
    C_260e10_1 mff0;
    char _ff1[0x1b0];
    unsigned char m11a1;
    char _11a2[0xe];
    float m11b0;
};
void C_260e10::f_260e10() {
    if (m11a1 != 0) {
        sub_0260e60();
        if (!(m11b0 <= 0.0f)) {
            return;
        }
        mff0.sub_0259ed0(0);
        return;
    }
}
}

namespace at_261290 {
struct C_261290_0;
struct C_261290_1;
struct C_261290_2;
struct C_261290_3;
struct C_261290_4;
struct C_261290_5;
struct C_261290_0 {
    void* m0;
    unsigned long m8;
};
struct C_261290_1 {
    void* m0;
    unsigned long m8;
};
struct C_261290_2 {
    char _0[0x8];
    unsigned m8;
    char _c[0x4];
    unsigned m10;
};
struct C_261290_3 {
    char _0[0x58];
    C_261290_4* m58;
};
struct C_261290_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_261290_5 {
    char _0[0x1190];
    C_261290_3* m1190;
    char _1198[0x8];
    unsigned char m11a0;
    char _11a1[0x7];
    unsigned m11a8;
    char _11ac[0x4];
    unsigned m11b0;
    unsigned char m11b4;
    char _11b5[0x1b];
    C_261290_2* m11d0;
};
void sub_0260e60(unsigned);
void sub_0261340(unsigned);
extern char data_16c0f14;
extern char data_16dc7b9;
void f_261290(C_261290_5* x0) {
    C_261290_0 fr10;
    C_261290_1 fr0;
    C_261290_2* x8_1 = x0->m11d0;
    x0->m11b0 = x8_1->m8;
    x0->m11b4 = 1;
    x0->m11a8 = x8_1->m10;
    sub_0260e60((unsigned)(unsigned long)x0);
    C_261290_3* x20_1 = x0->m1190;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    C_261290_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_261290_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    sub_0261340(x0->m11a0);
}
}

namespace at_261340 {
struct C_261340_0;
struct C_261340_1;
struct C_261340_2;
struct C_261340_3;
struct C_261340_0 {
    char _0[0x4b8];
    C_261340_1* m4b8;
    Owner* m4c0;
};
struct C_261340_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_261340_2 {
    C_261340_0* m0;
};
struct C_261340_3 {
    void* m0;
};
void sub_0007370(unsigned);
void sub_001bcf0();
extern __attribute__((aligned(8))) C_261340_2 data_1c97188;
extern __attribute__((aligned(8))) C_261340_3 data_1c97190;
void f_261340(unsigned char p0) {
    C_261340_0* x0_6;
    C_261340_0* x0_7;
    C_261340_0* x19_1;
    Owner* x19_2;
    C_261340_1* x20_2;
    bool x21_1;
    void* x8_12;
    if (p0 != 0) {
        x19_1 = data_1c97188.m0;
        if (!x19_1) {
            x0_6 = (C_261340_0*)::operator new(1728);
            x19_1 = x0_6;
            auto cw_ = [&]() INLINE {
                ::operator delete(x19_1);
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            sub_0007370((unsigned)(unsigned long)x0_6);
            cw.on = false;
            x0_7 = data_1c97188.m0;
            data_1c97188.m0 = x19_1;
            if (x0_7) {
                auto v_23_ = data_1c97190.m0;
                x8_12 = v_23_;
                ((void (*)(unsigned long))x8_12)((unsigned long)x0_7);
                x19_1 = data_1c97188.m0;
            }
            data_1c97190.m0 = (void*)sub_001bcf0;
        }
        x20_2 = x19_1->m4b8;
        x19_2 = x19_1->m4c0;
        if (x19_2) {
            x19_2->__add_shared();
            x19_2->__add_shared();
        }
        x21_1 = isAlive((const void*)x20_2);
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x21_1) {
            x20_2->m1b8c = x20_2->m1b8c | 8;
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_261920 {
struct C_261920;
struct C_261920_1;
struct C_261920 {
    void f_261920();
    char _0[0x10];
    C_261920_1* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
    char _38[0x8];
    Owner* m40;
};
struct C_261920_1 {
    void sub_02572d0();
};
void C_261920::f_261920() {
    Owner* x20_1 = m40;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m30;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m20;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m10->sub_02572d0();
    ::operator delete(this);
}
}

namespace at_261a20 {
struct C_261a20_3;
struct C_261a20;
struct C_261a20_1;
struct C_261a20_2;
struct C_261a20_4;
struct C_261a20_3 {
};
struct C_261a20 {
    void f_261a20();
    C_261a20_2* m0;
    char _8[0x8];
    C_261a20_3 m10;
    char _11[0x1f];
    C_261a20_4* m30;
};
struct C_261a20_1 {
    void sub_003d9f0(void*);
    void* m0;
    Owner* m8;
};
struct C_261a20_2 {
    void sub_0fac040();
    char _0[0x11d8];
    void* m11d8;
    Owner* m11e0;
};
struct C_261a20_4 {
    char _0[0x58];
    unsigned char m58;
};
void C_261a20::f_261a20() {
    C_261a20_1 fr0;
    fr0.sub_003d9f0(&m10);
    C_261a20_2* x8_1 = m0;
    void* x9_1 = fr0.m0;
    Owner* x10_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_1 = x8_1->m11e0;
    x8_1->m11d8 = x9_1;
    x8_1->m11e0 = x10_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_261a20_2* x0_2 = m0;
    if (x0_2->m11d8) {
        m30->m58 = 1;
    } else {
        x0_2->sub_0fac040();
    }
}
}

namespace at_265bd0 {
struct C_265bd0;
struct C_265bd0_2;
struct C_265bd0_1;
struct C_265bd0 {
    void f_265bd0();
    C_265bd0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_265bd0_2 {
};
struct C_265bd0_1 {
    char _0[0x48];
    C_265bd0_2 m48;
};
extern C_265bd0_1 data_1b6f7f0;
void C_265bd0::f_265bd0() {
    m40 = nullptr;
    m0 = &data_1b6f7f0;
    m8 = &data_1b6f7f0.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_26a680 {
struct C_26a680;
struct C_26a680_1;
struct C_26a680_2;
struct C_26a680 {
    void sub_001de40();
    void f_26a680();
    char _0[0x1768];
    C_26a680_1* m1768;
    C_26a680_2* m1770;
};
struct C_26a680_1 {
    void sub_026d780();
};
struct C_26a680_2 {
    void sub_0266160();
};
void sub_0266160(void*);
LOCAL void C_26a680::f_26a680() {
    C_26a680_1* x0_1 = m1768;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_026d780(); }();
    }
    m1768 = nullptr;
    C_26a680_2* x0_2 = m1770;
    m1770 = nullptr;
    x0_2->sub_0266160();
    sub_0266160(nullptr);
    sub_001de40();
}
}

namespace at_26b2b0 {
struct C_26b2b0;
struct C_26b2b0_1;
struct C_26b2b0_2;
struct C_26b2b0 {
    void sub_0265610(void*, void*);
    void sub_026c210(void*);
    void f_26b2b0(void* x1, C_26b2b0_1* x2);
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x442];
    C_26b2b0_2* m1440;
    char _1448[0xac];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x4];
    unsigned m1500;
};
struct C_26b2b0_1 {
    char _0[0x70];
    V4 m70;
};
struct C_26b2b0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
V4 sub_026b6f0(V4);
float lib_atan2f(float, float) __asm__("atan2f");
void C_26b2b0::f_26b2b0(void* x1, C_26b2b0_1* x2) {
    if (mffd - 2 <= 4u) {
        sub_026c210(x2);
        return;
    }
    m1440->m1c4 = 1;
    m14f4 = 0;
    m14f8 = 0.5f;
    V4 q0_2 = sub_026b6f0(x2->m70);
    m1500 = (unsigned)(long)(atan2f(vGet(q0_2, 0), vGet(q0_2, 2)) * 2147483648.0f / 3.1415927410125732f);
    sub_0265610(x1, x2);
}
}

namespace at_26b950 {
struct C_26b950;
struct C_26b950_1;
struct C_26b950_2;
struct C_26b950_3;
struct C_26b950 {
    void f_26b950(void* x1);
    char _0[0x1490];
    C_26b950_2* m1490;
    void* m1498;
};
struct C_26b950_1 {
    void* m0;
    unsigned long m8;
};
struct C_26b950_2 {
    char _0[0x58];
    C_26b950_3* m58;
};
struct C_26b950_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_26b950::f_26b950(void* x1) {
    C_26b950_1 fr0;
    C_26b950_2* x8_1 = m1490;
    void* x21_1 = m1498;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_26b950_2* x20_2 = m1490;
        C_26b950_3* x0_1 = x20_2->m58;
        if (x0_1) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
            C_26b950_3* x0_2 = x20_2->m58;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_2->sub_10d4410(&fr0, x1);
        }
    }
}
}

namespace at_26c210 {
struct C_26c210;
struct C_26c210_1;
struct C_26c210_3;
struct C_26c210_2;
struct C_26c210 {
    void f_26c210(C_26c210_2* x1);
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x13de];
    C_26c210_1* m1480;
};
struct C_26c210_1 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_26c210_3 {
    void sub_0154460(unsigned);
};
struct C_26c210_2 {
    char _0[0x20];
    C_26c210_3 m20;
};
void C_26c210::f_26c210(C_26c210_2* x1) {
    C_26c210_1* x8_1 = m1480;
    if ((int)*(short*)((char*)x8_1 + 196) < (int)*(short*)((char*)x8_1 + 198)) {
        return;
    }
    x8_1->mc0 = 0xa00003dcccccdul;
    x1->m20.sub_0154460(ma0);
}
}

namespace at_26dd00 {
struct C_26dd00;
struct C_26dd00_1;
struct C_26dd00 {
    void sub_0277fa0(unsigned, float);
    void f_26dd00();
    char _0[0x1450];
    C_26dd00_1* m1450;
};
struct C_26dd00_1 {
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
void C_26dd00::f_26dd00() {
    m1450->v21(0);
    sub_0277fa0(0, 0.0f);
}
}

namespace at_26e0a0 {
struct C_26e0a0_3;
struct C_26e0a0_5;
struct C_26e0a0_4;
struct C_26e0a0;
struct C_26e0a0_1;
struct C_26e0a0_2;
struct C_26e0a0_3 {
    void sub_07c35c0(unsigned long, float);
};
struct C_26e0a0_5 {
};
struct C_26e0a0_4 {
};
struct C_26e0a0 {
    void f_26e0a0();
    char _0[0x1440];
    C_26e0a0_2* m1440;
    char _1448[0x8];
    C_26e0a0_1* m1450;
    char _1458[0x9c];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x18];
    unsigned char m1514;
    char _1515[0xb];
    C_26e0a0_3 m1520;
    char _1521[0x19f];
    C_26e0a0_4 m16c0;
    char _16c1[0x2f];
    C_26e0a0_5 m16f0;
    char _16f1[0x3b];
    unsigned char m172c;
    char _172d[0x23];
    Wide m1750;
};
struct C_26e0a0_1 {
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
    char _8[0x2b0];
    void* m2b8;
};
struct C_26e0a0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern char data_16f0364;
void C_26e0a0::f_26e0a0() {
    m1440->m1c4 = 1;
    C_26e0a0_1* x0_1 = m1450;
    x0_1->v21(1);
    m1450->m2b8 = &data_16f0364;
    m14f4 = 0;
    m14f8 = 0.5f;
    put16(m1750, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1520.sub_07c35c0((unsigned long)((unsigned long)((m172c != 0 ? (char*)&m16c0 : (char*)&m16f0))), 0.16666699945926666f);
    m1514 = 16;
}
}

namespace at_26e150 {
struct C_26e150_4;
struct C_26e150_2;
struct C_26e150;
struct C_26e150_1;
struct C_26e150_3;
struct C_26e150_4 {
    void sub_07c3840();
};
struct C_26e150_2 {
    void sub_026b750(unsigned);
};
struct C_26e150 {
    void f_26e150();
    char _0[0xff0];
    C_26e150_2 mff0;
    char _ff1[0x43f];
    C_26e150_3* m1430;
    char _1438[0xf8];
    C_26e150_4 m1530;
    char _1531[0xc];
    unsigned char m153d;
    char _153e[0x17a];
    unsigned char m16b8;
};
struct C_26e150_1 {
    float m0;
};
struct C_26e150_3 {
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
    virtual float v25();
};
extern C_26e150_1 data_16af6e8;
void C_26e150::f_26e150() {
    if (m16b8 != 0) {
        m1530.sub_07c3840();
        if (m16b8 == 0 || m153d != 1) {
            mff0.sub_026b750(3);
            return;
        }
        float t2 = m1430->v25();
        if (!(t2 >= data_16af6e8.m0)) {
            return;
        }
        mff0.sub_026b750(3);
        return;
    }
    mff0.sub_026b750(3);
}
}

namespace at_26e2a0 {
struct C_26e2a0_2;
struct C_26e2a0_3;
struct C_26e2a0_1;
struct C_26e2a0;
struct C_26e2a0_2 {
    float sub_07c3840();
};
struct C_26e2a0_3 {
    void sub_07c5d80(float);
    unsigned char m0;
};
struct C_26e2a0_1 {
    void sub_026b750(unsigned);
};
struct C_26e2a0 {
    void f_26e2a0();
    char _0[0xff0];
    C_26e2a0_1 mff0;
    char _ff1[0x53f];
    C_26e2a0_2 m1530;
    char _1531[0x187];
    unsigned char m16b8;
    char _16b9[0x77];
    C_26e2a0_3 m1730;
    char _1731[0x3];
    float m1734;
    char _1738[0x18];
    V4 m1750;
    char _1760[0x78];
    float m17d8;
};
void C_26e2a0::f_26e2a0() {
    if (m16b8 != 0) {
        m1530.sub_07c3840();
    }
    m1730.sub_07c5d80(1.0f);
    m1750 = vSet(m1750, 1, m1734);
    if (!(m17d8 <= 0.0f)) {
        return;
    }
    m1730.m0 = 0;
    m1734 = 0;
    mff0.sub_026b750(4);
}
}

namespace at_26e330 {
struct C_26e330;
struct C_26e330_1;
struct C_26e330 {
    void f_26e330();
    char _0[0x1440];
    C_26e330_1* m1440;
    char _1448[0xac];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x231];
    unsigned char m172d;
    char _172e[0x22];
    Wide m1750;
    char _1760[0x78];
    float m17d8;
    unsigned char m17dc;
};
struct C_26e330_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_26e330::f_26e330() {
    m1440->m1c4 = 0;
    m14f4 = 0;
    m14f8 = 0.5f;
    put16(m1750, *(Wide*)&nn::util::Vector3f::ConstantZero);
    float s0_2 = (m172d < 3 ? 0.25f : 0.0f);
    m17d8 = s0_2;
    m17dc = 1;
}
}

namespace at_26e390 {
struct C_26e390_2;
struct C_26e390_1;
struct C_26e390;
struct C_26e390_2 {
    void sub_07c3840();
};
struct C_26e390_1 {
    void sub_026b750(unsigned);
};
struct C_26e390 {
    void f_26e390();
    char _0[0xff0];
    C_26e390_1 mff0;
    char _ff1[0x53f];
    C_26e390_2 m1530;
    char _1531[0x187];
    unsigned char m16b8;
    char _16b9[0x11f];
    float m17d8;
};
void C_26e390::f_26e390() {
    if (m16b8 != 0) {
        m1530.sub_07c3840();
    }
    if (!(m17d8 <= 0.0f)) {
        return;
    }
    mff0.sub_026b750(5);
}
}

namespace at_26e3f0 {
struct C_26e3f0;
struct C_26e3f0_1;
struct C_26e3f0_2;
struct C_26e3f0 {
    void f_26e3f0();
    char _0[0x1440];
    C_26e3f0_2* m1440;
    char _1448[0x2e5];
    unsigned char m172d;
    char _172e[0x2];
    unsigned char m1730;
    char _1731[0x3];
    unsigned m1734;
    float m1738;
    float m173c;
    float m1740;
    float m1744;
};
struct C_26e3f0_1 {
    float m0;
};
struct C_26e3f0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern C_26e3f0_1 data_1cc6e7c;
void C_26e3f0::f_26e3f0() {
    m1440->m1c4 = 0;
    unsigned t1 = m172d;
    float s1_2 = (t1 < 3 ? 12.0f : 0.0f);
    m1738 = s1_2;
    m173c = (t1 < 3 ? 3.0f : 0.0f);
    float s0_3 = data_1cc6e7c.m0;
    m1740 = s1_2 * 0.5f / s0_3;
    m1744 = s1_2 / s0_3;
    m1730 = 1;
    m1734 = 0;
}
}

namespace at_26e460 {
struct C_26e460_3;
struct C_26e460_4;
struct C_26e460_2;
struct C_26e460;
struct C_26e460_1;
struct C_26e460_3 {
    float sub_07c3840();
};
struct C_26e460_4 {
    void sub_07c5d80(float);
    unsigned char m0;
};
struct C_26e460_2 {
    void sub_026b750(unsigned);
};
struct C_26e460 {
    void f_26e460();
    char _0[0xff0];
    C_26e460_2 mff0;
    char _ff1[0x44f];
    C_26e460_1* m1440;
    char _1448[0xe8];
    C_26e460_3 m1530;
    char _1531[0x187];
    unsigned char m16b8;
    char _16b9[0x77];
    C_26e460_4 m1730;
    char _1731[0x3];
    float m1734;
    char _1738[0x18];
    V4 m1750;
};
struct C_26e460_1 {
    char _0[0x288];
    unsigned char m288;
};
void C_26e460::f_26e460() {
    if (m16b8 != 0) {
        m1530.sub_07c3840();
    }
    m1730.sub_07c5d80(1.0f);
    C_26e460_1* x8_7 = m1440;
    m1750 = vSet(m1750, 1, m1734);
    if (x8_7->m288 != 0) {
        m1730.m0 = 0;
        m1734 = 0;
        mff0.sub_026b750(6);
        return;
    }
}
}

namespace at_26e5e0 {
struct C_26e5e0_2;
struct C_26e5e0_1;
struct C_26e5e0;
struct C_26e5e0_2 {
    void sub_07c3840();
};
struct C_26e5e0_1 {
    void sub_026b750(unsigned);
};
struct C_26e5e0 {
    void f_26e5e0();
    char _0[0xff0];
    C_26e5e0_1 mff0;
    char _ff1[0x53f];
    C_26e5e0_2 m1530;
    char _1531[0x17f];
    unsigned char m16b0;
    char _16b1[0x7];
    unsigned char m16b8;
    char _16b9[0x11f];
    float m17d8;
};
void C_26e5e0::f_26e5e0() {
    if (m16b8 == 0) {
        goto L26e620;
    }
n1:;
    m1530.sub_07c3840();
    if (m16b8 != 0 && m16b0 != 0) {
        goto L26e62c;
    }
L26e620:;
    if (m17d8 <= 0.0f) {
        goto L26e638;
    }
L26e62c:;
    return;
L26e638:;
    mff0.sub_026b750(1);
}
}

namespace at_26e650 {
struct C_26e650;
struct C_26e650_1;
struct C_26e650_2;
struct C_26e650 {
    void f_26e650();
    char _0[0x1450];
    C_26e650_1* m1450;
    char _1458[0x8];
    C_26e650_2* m1460;
};
struct C_26e650_1 {
    char _0[0x2b8];
    void* m2b8;
};
struct C_26e650_2 {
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
extern char data_16f0364;
void C_26e650::f_26e650() {
    m1450->m2b8 = &data_16f0364;
    m1460->v21(0);
}
}

namespace at_26e680 {
struct C_26e680_5;
struct C_26e680_7;
struct C_26e680_6;
struct C_26e680;
struct C_26e680_1;
struct C_26e680_2;
struct C_26e680_3;
struct C_26e680_4;
struct C_26e680_5 {
    void sub_07c35c0(unsigned long, float);
    void sub_07c3780();
};
struct C_26e680_7 {
};
struct C_26e680_6 {
};
struct C_26e680 {
    void f_26e680();
    char _0[0x1440];
    C_26e680_3* m1440;
    char _1448[0x8];
    C_26e680_4* m1450;
    char _1458[0x8];
    C_26e680_1* m1460;
    char _1468[0xac];
    unsigned char m1514;
    char _1515[0xb];
    C_26e680_5 m1520;
    char _1521[0x19f];
    C_26e680_6 m16c0;
    char _16c1[0x2f];
    C_26e680_7 m16f0;
    char _16f1[0x3b];
    unsigned char m172c;
    unsigned char m172d;
    char _172e[0x2];
    unsigned char m1730;
    char _1731[0x3];
    unsigned m1734;
    float m1738;
    float m173c;
    float m1740;
    float m1744;
};
struct C_26e680_1 {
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
struct C_26e680_2 {
    float m0;
};
struct C_26e680_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_26e680_4 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16f0364;
extern C_26e680_2 data_1cc6e7c;
void C_26e680::f_26e680() {
    m1450->m2b8 = &data_16f0364;
    C_26e680_1* x0_1 = m1460;
    x0_1->v21(0);
    m1440->m1c4 = 0;
    m1520.sub_07c35c0((unsigned long)((unsigned long)((m172c != 0 ? (char*)&m16c0 : (char*)&m16f0))), 0.16666699945926666f);
    m1520.sub_07c3780();
    m1514 = 16;
    unsigned t2 = m172d;
    float s1_2 = (t2 < 3 ? 12.0f : 0.0f);
    m1738 = s1_2;
    m173c = (t2 < 3 ? 3.0f : 0.0f);
    float s0_4 = data_1cc6e7c.m0;
    m1740 = s1_2 * 0.5f / s0_4;
    m1744 = s1_2 / s0_4;
    m1730 = 1;
    m1734 = 0;
}
}

namespace at_26e770 {
struct C_26e770_3;
struct C_26e770_4;
struct C_26e770_2;
struct C_26e770;
struct C_26e770_1;
struct C_26e770_3 {
    float sub_07c3840();
};
struct C_26e770_4 {
    void sub_07c5d80(float);
};
struct C_26e770_2 {
    void sub_026b750(unsigned);
};
struct C_26e770 {
    void f_26e770();
    char _0[0xff0];
    C_26e770_2 mff0;
    char _ff1[0x44f];
    C_26e770_1* m1440;
    char _1448[0xe8];
    C_26e770_3 m1530;
    char _1531[0x187];
    unsigned char m16b8;
    char _16b9[0x77];
    C_26e770_4 m1730;
    char _1731[0x3];
    float m1734;
    char _1738[0x18];
    V4 m1750;
};
struct C_26e770_1 {
    char _0[0x288];
    unsigned char m288;
};
void C_26e770::f_26e770() {
    if (m16b8 != 0) {
        m1530.sub_07c3840();
    }
    m1730.sub_07c5d80(1.0f);
    C_26e770_1* x8_7 = m1440;
    m1750 = vSet(m1750, 1, m1734);
    if (x8_7->m288 != 0) {
        mff0.sub_026b750(8);
        return;
    }
}
}

namespace at_26e7f0 {
struct C_26e7f0_2;
struct C_26e7f0;
struct C_26e7f0_1;
struct C_26e7f0_2 {
    void sub_07c37f0(float);
};
struct C_26e7f0 {
    void f_26e7f0();
    char _0[0x1440];
    C_26e7f0_1* m1440;
    char _1448[0xd8];
    C_26e7f0_2 m1520;
    char _1521[0x20c];
    unsigned char m172d;
    char _172e[0xaa];
    float m17d8;
    unsigned char m17dc;
};
struct C_26e7f0_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_26e7f0::f_26e7f0() {
    V4 q8_1 = vOne(0.0f);
    m1440->m1c4 = 1;
    m1520.sub_07c37f0(vGet(q8_1, 0));
    m17d8 = (m172d < 3 ? 0.10000000149011612f : vGet(q8_1, 0));
    m17dc = 1;
}
}

namespace at_26f2d0 {
struct C_26f2d0;
struct C_26f2d0_1;
struct C_26f2d0_2;
struct C_26f2d0_3;
struct C_26f2d0_8;
struct C_26f2d0_4;
struct C_26f2d0_5;
struct C_26f2d0_6;
struct C_26f2d0_7;
struct C_26f2d0 {
    void f_26f2d0(C_26f2d0_7* x1);
    char _0[0x1480];
    C_26f2d0_4* m1480;
    Owner* m1488;
    char _1490[0x20];
    void* m14b0;
    Owner* m14b8;
};
struct C_26f2d0_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_26f2d0_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_26f2d0_6* m20;
    char _28[0x8];
};
struct C_26f2d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_26f2d0_3 {
    C_26f2d0_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_26f2d0_5* m20;
    char _28[0x8];
};
struct C_26f2d0_8 {
};
struct C_26f2d0_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_26f2d0_8 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
    unsigned char mcf;
    char _d0[0x4];
    unsigned char md4;
    unsigned char md5;
    char _d6[0x9b];
    unsigned char m171;
};
struct C_26f2d0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_26f2d0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_26f2d0_7 {
    Owner* m0;
    Owner* m8;
};
extern char data_16d53dd;
extern char data_16f0350;
extern C_26f2d0_4 data_1b70290;
void C_26f2d0::f_26f2d0(C_26f2d0_7* x1) {
    Owner* x11_4;
    C_26f2d0_1 fr40;
    C_26f2d0_2 fr30;
    C_26f2d0_3 fr0;
    fr30.m0 = &data_16d53dd;
    fr30.m8 = 26;
    fr40.sub_0169080(this, &fr30, &data_16f0350);
    C_26f2d0_4* x8_2 = fr40.m0;
    Owner* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    Owner* x21_1 = m1488;
    m1480 = x8_2;
    m1488 = x9_3;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr40.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m1480->m171 = 0;
    C_26f2d0_4* x8_4 = m1480;
    x8_4->md5 = 11;
    x8_4->mca = x8_4->mca & 0xffffff7f;
    C_26f2d0_4* x8_5 = m1480;
    x8_5->md4 = 10;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_26f2d0_4* x8_6 = m1480;
    x8_6->mcf = 12;
    x8_6->mca = x8_6->mca & 0xfffffffd;
    C_26f2d0_4* x8_7 = m1480;
    x8_7->mca = x8_7->mca | 8;
    C_26f2d0_4* x8_8 = m1480;
    x8_8->mca = x8_8->mca | 16;
    C_26f2d0_4* x8_9 = m1480;
    x8_9->mca = x8_9->mca | 32;
    C_26f2d0_4* x8_10 = m1480;
    x8_10->mca = x8_10->mca | 256;
    C_26f2d0_4* x8_11 = m1480;
    x8_11->mca = x8_11->mca | 512;
    C_26f2d0_4* x8_12 = m1480;
    x8_12->mca = x8_12->mca | 1024;
    C_26f2d0_4* x8_13 = m1480;
    x8_13->mca = x8_13->mca | 2048;
    C_26f2d0_4* x8_14 = m1480;
    Owner* x9_27 = x1->m0;
    Owner* x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b70290;
    fr0.m8 = x9_27;
    fr0.m10 = x20_2;
    if (x20_2) {
        x20_2->__add_weak();
        x11_4 = fr0.m10;
    } else {
        x11_4 = nullptr;
    }
    fr0.m20 = (C_26f2d0_5*)&fr0;
    fr40.m20 = (C_26f2d0_6*)&fr40;
    fr40.m0 = &data_1b70290;
    fr40.m8 = x9_27;
    fr40.m10 = x11_4;
    if (x11_4) {
        x11_4->__add_weak();
    }
    fr40.sub_0169730(&x8_14->m80);
    C_26f2d0_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_26f2d0_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    if (x20_2) {
        x20_2->__release_weak();
    }
    C_26f2d0_4* x8_20 = m1480;
    void* x10_6 = m14b0;
    Owner* x9_29 = m14b8;
    if (x9_29) {
        x9_29->__add_shared();
    }
    Owner* x19_2 = x8_20->m60;
    x8_20->m58 = x10_6;
    x8_20->m60 = x9_29;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

}
// family 0x0260280 _ZN3per9at_2602808C_2602808f_260280Ev
// family 0x0260670 _ZN3per9at_2606708C_2606708f_260670Ev
// family 0x0260d90 _ZN3per9at_260d908C_260d908f_260d90Ev
// family 0x0260e10 _ZN3per9at_260e108C_260e108f_260e10Ev
// family 0x0261290 _ZN3per9at_2612908f_261290EPNS0_10C_261290_5E
// family 0x0261340 _ZN3per9at_2613408f_261340Eh
// family 0x0261920 _ZN3per9at_2619208C_2619208f_261920Ev
// family 0x0261a20 _ZN3per9at_261a208C_261a208f_261a20Ev
// family 0x0265bd0 _ZN3per9at_265bd08C_265bd08f_265bd0Ev
// family 0x026a680 _ZN3per9at_26a6808C_26a6808f_26a680Ev
// family 0x026b2b0 _ZN3per9at_26b2b08C_26b2b08f_26b2b0EPvPNS0_10C_26b2b0_1E
// family 0x026b950 _ZN3per9at_26b9508C_26b9508f_26b950EPv
// family 0x026c210 _ZN3per9at_26c2108C_26c2108f_26c210EPNS0_10C_26c210_2E
// family 0x026dd00 _ZN3per9at_26dd008C_26dd008f_26dd00Ev
// family 0x026e0a0 _ZN3per9at_26e0a08C_26e0a08f_26e0a0Ev
// family 0x026e150 _ZN3per9at_26e1508C_26e1508f_26e150Ev
// family 0x026e2a0 _ZN3per9at_26e2a08C_26e2a08f_26e2a0Ev
// family 0x026e330 _ZN3per9at_26e3308C_26e3308f_26e330Ev
// family 0x026e390 _ZN3per9at_26e3908C_26e3908f_26e390Ev
// family 0x026e3f0 _ZN3per9at_26e3f08C_26e3f08f_26e3f0Ev
// family 0x026e460 _ZN3per9at_26e4608C_26e4608f_26e460Ev
// family 0x026e5e0 _ZN3per9at_26e5e08C_26e5e08f_26e5e0Ev
// family 0x026e650 _ZN3per9at_26e6508C_26e6508f_26e650Ev
// family 0x026e680 _ZN3per9at_26e6808C_26e6808f_26e680Ev
// family 0x026e770 _ZN3per9at_26e7708C_26e7708f_26e770Ev
// family 0x026e7f0 _ZN3per9at_26e7f08C_26e7f08f_26e7f0Ev
// family 0x026f2d0 _ZN3per9at_26f2d08C_26f2d08f_26f2d0EPNS0_10C_26f2d0_7E
