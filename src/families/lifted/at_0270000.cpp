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
#include "actor/steps.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_270590 {
struct C_270590_6;
struct C_270590;
struct C_270590_1;
struct C_270590_2;
struct C_270590_3;
struct C_270590_4;
struct C_270590_5;
struct C_270590_6 {
};
struct C_270590 {
    unsigned sub_02672c0();
    unsigned sub_02673c0();
    void f_270590(C_270590_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_270590_6 m130;
};
struct C_270590_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_270590_4* m20;
    char _28[0x8];
};
struct C_270590_2 {
    char _0[0x20];
    C_270590_3* m20;
};
struct C_270590_3 {
    virtual void v0();
    virtual void v1();
    virtual C_270590_4* v2();
    virtual void v3(void*);
};
struct C_270590_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_270590_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cae950;
void C_270590::f_270590(C_270590_5* x1) {
    C_270590_1 fr0;
    if (sub_02672c0() >> 0 & 1 && sub_02673c0() >> 0 & 1) {
        m120 = 31;
        void* x19_2 = &m130;
        C_270590_2* x8_3 = (C_270590_2*)(!x1->m20 ? (char*)&data_1cae950 : (char*)x1);
        C_270590_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_270590_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_270590_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_270c40 {
struct C_270c40;
struct C_270c40_1;
struct C_270c40_2;
struct C_270c40_3;
struct C_270c40 {
    void f_270c40();
    char _0[0x1450];
    C_270c40_2* m1450;
    char _1458[0x18];
    C_270c40_3* m1470;
    char _1478[0x8];
    C_270c40_1* m1480;
    char _1488[0x6c];
    unsigned m14f4;
    float m14f8;
};
struct C_270c40_1 {
    char _0[0xca];
    unsigned short mca;
};
struct C_270c40_2 {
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
struct C_270c40_3 {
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
void C_270c40::f_270c40() {
    m14f4 = 0;
    m14f8 = 0.5f;
    m1450->v21(0);
    m1470->v21(0);
    C_270c40_1* x8_6 = m1480;
    x8_6->mca = x8_6->mca | 2;
}
}

namespace at_277f00 {
struct C_277f00;
struct C_277f00_1;
struct C_277f00_2;
struct C_277f00_3;
struct C_277f00_4;
struct C_277f00 {
    void f_277f00(C_277f00_4* x1) noexcept;
    char _0[0x80];
    C_277f00_3* m80;
    char _88[0x1474];
    unsigned m14fc;
    unsigned m1500;
};
struct C_277f00_1 {
    V4 m0;
};
struct C_277f00_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_277f00_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_277f00_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_277f00_4 {
    V4 m0;
};
extern C_277f00_1 data_1cc6e10;
void C_277f00::f_277f00(C_277f00_4* x1) noexcept {
    C_277f00_1* x8_2;
    unsigned x8_3;
    C_277f00_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x1->m0, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_277f00_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m14fc;
    }
    m1500 = x8_3;
}
}

namespace at_27b770 {
struct C_27b770;
struct C_27b770_2;
struct C_27b770_1;
struct C_27b770 {
    void f_27b770();
    C_27b770_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_27b770_2 {
};
struct C_27b770_1 {
    char _0[0x48];
    C_27b770_2 m48;
};
extern C_27b770_1 data_1b70ad0;
void C_27b770::f_27b770() {
    m40 = nullptr;
    m0 = &data_1b70ad0;
    m8 = &data_1b70ad0.m48;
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

namespace at_27e0b0 {
struct C_27e0b0;
struct C_27e0b0_1;
struct C_27e0b0_2;
struct C_27e0b0 {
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
    void sub_027ea00(unsigned);
    void sub_0280e10();
    void sub_0280eb0();
    void sub_0281260();
    void sub_0282460();
    void sub_0282a40();
    void sub_0282ee0();
    void sub_0283190();
    void sub_02835f0();
    void sub_0fac040();
    void f_27e0b0();
    char _8[0x248];
    C_27e0b0_2* m250;
    char _258[0x1498];
    unsigned char m16f0;
};
struct C_27e0b0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_27e0b0_2 {
    unsigned sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_27e0b0::f_27e0b0() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        sub_0280e10();
        sub_0fac040();
        return;
    }
    sub_0280eb0();
    sub_0281260();
    sub_0282460();
    sub_0282a40();
    sub_0282ee0();
    sub_0283190();
    sub_02835f0();
    m16f0 = 0;
    sub_027ea00(0);
    C_27e0b0_1 fr0;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_27e1b0 {
struct C_27e1b0_4;
struct C_27e1b0;
struct C_27e1b0_1;
struct C_27e1b0_2;
struct C_27e1b0_3;
struct C_27e1b0_4 {
    void sub_027eff0(unsigned);
};
struct C_27e1b0 {
    void sub_027aa20();
    void f_27e1b0();
    char _0[0xff0];
    C_27e1b0_4 mff0;
    char _ff1[0x737];
    C_27e1b0_1* m1728;
};
struct C_27e1b0_1 {
    unsigned sub_02805d0(void*);
};
struct C_27e1b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_27e1b0_3 {
    void* m0;
    C_27e1b0* m8;
    char _10[0x10];
    C_27e1b0_2* m20;
    char _28[0x8];
};
extern char data_1b70de8;
void C_27e1b0::f_27e1b0() {
    C_27e1b0_1* x0_1;
    unsigned x0_2;
    C_27e1b0_2* x0_3p;
    C_27e1b0_3 fr0;
    sub_027aa20();
    x0_1 = m1728;
    fr0.m0 = &data_1b70de8;
    fr0.m8 = this;
    fr0.m20 = (C_27e1b0_2*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_27e1b0_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2 = x0_1->sub_02805d0(&fr0);
    c4.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    if (!(x0_2 >> 0 & 1)) {
        mff0.sub_027eff0(1);
    }
}
}

namespace at_27e270 {
struct C_27e270;
struct C_27e270_1;
struct C_27e270_2;
struct C_27e270 {
    void sub_001de40();
    void f_27e270();
    char _0[0x1728];
    C_27e270_1* m1728;
    C_27e270_2* m1730;
};
struct C_27e270_1 {
    void sub_027fef0();
};
struct C_27e270_2 {
    void sub_027bcf0();
};
LOCAL void C_27e270::f_27e270() {
    C_27e270_1* x0_1 = m1728;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_027fef0(); }();
        m1728 = nullptr;
        C_27e270_2* x0_2 = m1730;
        m1730 = nullptr;
        x0_2->sub_027bcf0();
    }
    sub_001de40();
}
}

namespace at_27e780 {
struct C_27e780_0;
struct C_27e780_2;
struct C_27e780_3;
struct C_27e780_1;
struct C_27e780_0 {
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
    char _8[0xc2];
    unsigned short mca;
};
struct C_27e780_2 {
};
struct C_27e780_3 {
};
struct C_27e780_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1d0];
    C_27e780_2 m260;
    char _261[0xd8f];
    C_27e780_3 mff0;
    char _ff1[0x69f];
    C_27e780_0* m1690;
    char _1698[0x58];
    unsigned char m16f0;
    char _16f1[0x9f];
    void* m1790;
    void* m1798;
};
void sub_027ea00(void*, unsigned);
void sub_027eff0(void*, unsigned);
void sub_0fb68e0(void*, void*);
void f_27e780(C_27e780_1* x0) {
    C_27e780_0* x0_1 = x0->m1690;
    x0_1->v24();
    void* x21_1 = x0->m80;
    Owner* x20_1 = x0->m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
    }
    if (x21_1) {
        void* x0_2 = x0->m80;
        if (x0_2) {
            sub_0fb68e0(x0_2, &x0->m260);
        }
    }
    x0->m16f0 = 0;
    sub_027ea00(x0, 0);
    x0->m1798 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    C_27e780_0* x9_5 = x0->m1690;
    void* x8_7 = *(void**)&nn::util::Vector3f::ConstantZero;
    x0->m1790 = x8_7;
    x9_5->mca = x9_5->mca & 0xffffff7f;
    sub_027eff0(&x0->mff0, 0);
}
}

namespace at_27e940 {
struct C_27e940;
struct C_27e940_1;
struct C_27e940_2;
struct C_27e940_3;
struct C_27e940 {
    void f_27e940(C_27e940_3* x1) noexcept;
    char _0[0x80];
    C_27e940_2* m80;
    char _88[0x1708];
    V4 m1790;
};
struct C_27e940_1 {
    V4 m0;
};
struct C_27e940_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_27e940_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_27e940_3 {
    char _0[0x10];
    V4 m10;
};
extern C_27e940_1 data_1cc6e10;
void C_27e940::f_27e940(C_27e940_3* x1) noexcept {
    C_27e940_1* x8_2;
    C_27e940_2* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    m1790 = vLongV(vMix(vSub(x8_2->m0, x1->m10), vOne(0.0f), 0, 4, 2, 3), vAllU(1053609165));
}
}

namespace at_27f530 {
struct C_27f530_6;
struct C_27f530_7;
struct C_27f530;
struct C_27f530_1;
struct C_27f530_2;
struct C_27f530_3;
struct C_27f530_4;
struct C_27f530_5;
struct C_27f530_6 {
    void sub_027f8c0();
};
struct C_27f530_7 {
    void sub_07c5b80(void*);
};
struct C_27f530 {
    void sub_027f680(unsigned);
    V4 sub_027f910();
    void f_27f530();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_27f530_4* m80;
    char _88[0xf68];
    C_27f530_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x472];
    void* m1470;
    char _1478[0x218];
    C_27f530_3* m1690;
    char _1698[0x8];
    C_27f530_7 m16a0;
    char _16a1[0x2b];
    unsigned m16cc;
};
struct C_27f530_1 {
    V4 m0;
};
struct C_27f530_2 {
    V4 m0;
};
struct C_27f530_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_27f530_4 {
    void sub_0fb73c0(void*);
};
struct C_27f530_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_27f530_5 data_1cc6e80;
void C_27f530::f_27f530() {
    C_27f530_1 fr10;
    C_27f530_2 fr0;
    C_27f530_3* x0_1 = m1690;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        sub_027f680(x0_1->sub_01310e0(mffd));
    }
    mff0.sub_027f8c0();
    if (!(m40 >> 31 & 1)) {
        float s8_1 = data_1cc6e80.m0;
        m16a0.sub_07c5b80(&m1690);
        fr10.m0 = sub_027f910();
        put<26, unsigned long, float, float>(&fr0, m1470, (unsigned long)&fr10, 0.0f, s8_1);
        fr0.m0 = sub_07c58a0(m16cc);
        C_27f530_4* x0_9 = m80;
        if (x0_9) {
            x0_9->sub_0fb73c0(&fr0);
        }
    }
}
}

namespace at_27f9a0 {
struct C_27f9a0;
struct C_27f9a0_1;
struct C_27f9a0 {
    V4 f_27f9a0() noexcept;
    char _0[0x1470];
    C_27f9a0_1* m1470;
};
struct C_27f9a0_1 {
    void sub_0fb63e0();
    char _0[0xb4];
    float mb4;
    char _b8[0x28];
    unsigned char me0;
};
V4 C_27f9a0::f_27f9a0() noexcept {
    C_27f9a0_1* x19_1 = m1470;
    if (x19_1->me0 != 0) {
        x19_1->sub_0fb63e0();
    }
    return vOne(-(x19_1->mb4 + -0.5f));
}
}

}
// family 0x0270590 _ZN3per9at_2705908C_2705908f_270590EPNS0_10C_270590_5E
// family 0x0270c40 _ZN3per9at_270c408C_270c408f_270c40Ev
// family 0x0277f00 _ZN3per9at_277f008C_277f008f_277f00EPNS0_10C_277f00_4E
// family 0x027b770 _ZN3per9at_27b7708C_27b7708f_27b770Ev
// family 0x027e0b0 _ZN3per9at_27e0b08C_27e0b08f_27e0b0Ev
// family 0x027e1b0 _ZN3per9at_27e1b08C_27e1b08f_27e1b0Ev
// family 0x027e270 _ZN3per9at_27e2708C_27e2708f_27e270Ev
// family 0x027e780 _ZN3per9at_27e7808f_27e780EPNS0_10C_27e780_1E
// family 0x027e940 _ZN3per9at_27e9408C_27e9408f_27e940EPNS0_10C_27e940_3E
// family 0x027f530 _ZN3per9at_27f5308C_27f5308f_27f530Ev
// family 0x027f9a0 _ZN3per9at_27f9a08C_27f9a08f_27f9a0Ev
