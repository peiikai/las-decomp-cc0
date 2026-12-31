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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_280e00 {
struct C_280e00;
struct C_280e00_2;
struct C_280e00_1;
struct C_280e00 {
    void f_280e00();
    char _0[0x8];
    C_280e00_1* m8;
};
struct C_280e00_2 {
    void sub_027eff0(unsigned);
};
struct C_280e00_1 {
    char _0[0xff0];
    C_280e00_2 mff0;
};
void C_280e00::f_280e00() {
    m8->mff0.sub_027eff0(6);
}
}

namespace at_280e10 {
struct C_280e10;
struct C_280e10_1;
struct C_280e10_2;
struct C_280e10 {
    void sub_0288820(unsigned, void*);
    void f_280e10();
};
struct C_280e10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_280e10_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_280e10_1* m20;
    char _28[0x8];
};
extern char data_1b71a48;
void C_280e10::f_280e10() {
    C_280e10_1* x0_1p;
    C_280e10_2 fr0;
    fr0.m0 = &data_1b71a48;
    fr0.m8 = nullptr;
    fr0.m20 = (C_280e10_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_280e10_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0288820(41, &fr0);
    c4.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_284e70 {
struct C_284e70;
struct C_284e70_1;
struct C_284e70_2;
struct C_284e70 {
    void sub_0285040(void*);
    void f_284e70();
};
struct C_284e70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_284e70_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_284e70_1* m20;
    char _28[0x8];
};
extern char data_1b70fe0;
void C_284e70::f_284e70() {
    C_284e70_1* x0_1p;
    C_284e70_2 fr0;
    fr0.m0 = &data_1b70fe0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_284e70_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_284e70_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0285040(&fr0);
    c4.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_285040 {
struct C_285040_6;
struct C_285040;
struct C_285040_1;
struct C_285040_2;
struct C_285040_3;
struct C_285040_4;
struct C_285040_5;
struct C_285040_6 {
};
struct C_285040 {
    unsigned sub_027ce50();
    unsigned sub_027cf50();
    void f_285040(C_285040_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_285040_6 m130;
};
struct C_285040_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_285040_4* m20;
    char _28[0x8];
};
struct C_285040_2 {
    char _0[0x20];
    C_285040_3* m20;
};
struct C_285040_3 {
    virtual void v0();
    virtual void v1();
    virtual C_285040_4* v2();
    virtual void v3(void*);
};
struct C_285040_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_285040_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1caeb70;
void C_285040::f_285040(C_285040_5* x1) {
    C_285040_1 fr0;
    if (sub_027ce50() >> 0 & 1 && sub_027cf50() >> 0 & 1) {
        m120 = 41;
        void* x19_2 = &m130;
        C_285040_2* x8_3 = (C_285040_2*)(!x1->m20 ? (char*)&data_1caeb70 : (char*)x1);
        C_285040_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_285040_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_285040_4* x0_6p = fr0.m20;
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

namespace at_285830 {
struct C_285830;
struct C_285830_1;
struct C_285830_2;
struct C_285830_3;
struct C_285830 {
    void f_285830(bool p1);
    C_285830_2* m0;
    Owner* m8;
};
struct C_285830_1 {
    void sub_0279890();
};
struct C_285830_2 {
    char _0[0x16f0];
    unsigned char m16f0;
};
struct C_285830_3 {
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
LOCAL void C_285830::f_285830(bool p1) {
    C_285830_1* x19_1;
    C_285830_2* x8_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_285830_1*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x8_1 = nullptr;
    } else {
        x8_1 = m0;
    }
    if (x8_1) {
        C_285830_3* x0_3 = *(C_285830_3**)((char*)((char*)x8_1 + ((unsigned long)x8_1->m16f0 << 4)) + 5248);
        bool x8_3 = isActive((const void*)x0_3);
        x0_3->m40 = (!p1 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_3 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    x19_1->sub_0279890();
}
}

namespace at_28a750 {
struct C_28a750_0;
struct C_28a750_1;
struct C_28a750_0 {
    void sub_028a770(void*, void*, V4);
    C_28a750_0() {}
    C_28a750_0(const C_28a750_0&);
};
struct C_28a750_1 {
    float m0;
};
C_28a750_0 f_28a750(void* x0, void* x1, C_28a750_1* x2) {
    C_28a750_0 result;
    result.sub_028a770(((char*)x0 + 8), x1, vOne(x2->m0));
    return result;
}
}

namespace at_28beb0 {
struct C_28beb0;
struct C_28beb0_1;
struct C_28beb0 {
    void f_28beb0();
    C_28beb0_1* m0;
    void* m8;
};
struct C_28beb0_1 {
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
};
void C_28beb0::f_28beb0() {
    C_28beb0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    C_28beb0_1* x19_2 = m0;
    x19_2->v26();
    x19_2->v24();
}
}

namespace at_28c760 {
struct C_28c760_0;
struct C_28c760_1;
struct C_28c760_0 {
    void sub_028c780(void*, void*, unsigned);
    C_28c760_0() {}
    C_28c760_0(const C_28c760_0&);
};
struct C_28c760_1 {
    unsigned char m0;
};
C_28c760_0 f_28c760(void* x0, void* x1, C_28c760_1* x2) {
    C_28c760_0 result;
    result.sub_028c780(((char*)x0 + 8), x1, x2->m0 != 0);
    return result;
}
}

namespace at_28c780 {
struct C_28c780_0;
struct C_28c780_1;
struct C_28c780_0 {
    void* m0;
    void* m8;
};
struct C_28c780_1 {
    void* m0;
    Owner* m8;
};
void sub_0279890(void*) noexcept;
void sub_028c870(void*, void*, void*, unsigned);
LOCAL void f_28c780(C_28c780_0* x0, C_28c780_1* x1, void* x2, unsigned p3) {
    Owner* x0_1;
    Owner* x19_1;
    void* x23_2;
    x0_1 = x1->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x23_2 = nullptr;
    } else {
        x23_2 = x1->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0279890(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!isAlive(Copy((const void*)x23_2, (Owner*)x19_1))) {
        x0->m0 = nullptr;
        x0->m8 = nullptr;
    } else {
        cw.on = true;
        sub_028c870(x0, x23_2, x2, p3 & 1);
        cw.on = false;
    }
    sub_0279890(x19_1);
}
}

namespace at_28d0d0 {
struct C_28d0d0_1;
struct C_28d0d0;
struct C_28d0d0_1 {
    void sub_027eff0(unsigned);
};
struct C_28d0d0 {
    void sub_027ea00(unsigned);
    void f_28d0d0(unsigned p1, unsigned p2);
    char _0[0xff0];
    C_28d0d0_1 mff0;
    char _ff1[0x6ef];
    unsigned long m16e0;
    char _16e8[0x8];
    unsigned char m16f0;
};
void C_28d0d0::f_28d0d0(unsigned p1, unsigned p2) {
    unsigned long x2 = p2;
    if ((p1 & 255) == 7 && m16f0 == 0) {
        m16f0 = 1;
        sub_027ea00(1);
        x2 = 3;
        m16e0 = 0xffff0000bf800000ul;
    }
    mff0.sub_027eff0((unsigned)x2);
}
}

namespace at_28d850 {
struct C_28d850_1;
struct C_28d850;
struct C_28d850_1 {
    void sub_027eff0(unsigned);
};
struct C_28d850 {
    void sub_027ea00(unsigned);
    unsigned sub_028f840();
    void sub_028fa40();
    void f_28d850();
    char _0[0xff0];
    C_28d850_1 mff0;
    char _ff1[0x6f3];
    short m16e4;
    short m16e6;
    char _16e8[0x8];
    unsigned char m16f0;
    char _16f1[0x30];
    unsigned char m1721;
};
void C_28d850::f_28d850() {
    if (m1721 != 2 && sub_028f840() >> 0 & 1) {
        if (m1721 == 1) {
            sub_028fa40();
        }
        m1721 = 2;
    }
    unsigned x8_5 = (unsigned)m16e4;
    unsigned x9_1 = (unsigned)m16e6;
    if ((int)x8_5 < (int)x9_1) {
        x8_5 = x8_5 + 1;
        m16e4 = x8_5;
    }
    if ((int)(short)x8_5 < (int)x9_1) {
        return;
    }
    if (m16f0 == 1) {
        m16f0 = 0;
        sub_027ea00(0);
    }
    mff0.sub_027eff0(2);
}
}

namespace at_28e020 {
struct C_28e020;
struct C_28e020_1;
struct C_28e020 {
    void f_28e020();
    char _0[0x1690];
    C_28e020_1* m1690;
};
struct C_28e020_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_28e020::f_28e020() {
    C_28e020_1* x8_1 = m1690;
    x8_1->mca = x8_1->mca & 0xffffff7f;
}
}

namespace at_28e1e0 {
struct C_28e1e0_1;
struct C_28e1e0;
struct C_28e1e0_1 {
    void sub_027eff0(unsigned);
};
struct C_28e1e0 {
    void f_28e1e0();
    char _0[0xff0];
    C_28e1e0_1 mff0;
    char _ff1[0x6f3];
    short m16e4;
    short m16e6;
};
void C_28e1e0::f_28e1e0() {
    unsigned x8_1 = (unsigned)m16e4;
    unsigned x9_1 = (unsigned)m16e6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m16e4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_027eff0(4);
}
}

namespace at_28e8c0 {
struct C_28e8c0;
struct C_28e8c0_1;
struct C_28e8c0 {
    void f_28e8c0();
    char _0[0x1690];
    C_28e8c0_1* m1690;
    char _1698[0xf8];
    Wide m1790;
};
struct C_28e8c0_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_28e8c0::f_28e8c0() {
    C_28e8c0_1* x8_1 = m1690;
    x8_1->mca = x8_1->mca & 0xffffffbf;
    put16(m1790, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_28ebd0 {
struct C_28ebd0_1;
struct C_28ebd0;
struct C_28ebd0_1 {
    void sub_027eff0(unsigned);
};
struct C_28ebd0 {
    void f_28ebd0();
    char _0[0xff0];
    C_28ebd0_1 mff0;
    char _ff1[0x6f3];
    short m16e4;
    short m16e6;
};
void C_28ebd0::f_28ebd0() {
    unsigned x8_1 = (unsigned)m16e4;
    unsigned x9_1 = (unsigned)m16e6;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m16e4 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    mff0.sub_027eff0(1);
}
}

namespace at_28ec10 {
struct C_28ec10;
struct C_28ec10_1;
struct C_28ec10_2;
struct C_28ec10_3;
struct C_28ec10_4;
struct C_28ec10 {
    void f_28ec10();
    char _0[0x1728];
    C_28ec10_2* m1728;
};
struct C_28ec10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_28ec10_2 {
    void sub_027c410(void*, void*, unsigned);
};
struct C_28ec10_3 {
    void* m0;
    unsigned long m8;
};
struct C_28ec10_4 {
    void* m0;
    C_28ec10* m8;
    char _10[0x10];
    C_28ec10_1* m20;
    char _28[0x8];
};
extern char data_16c5fd0;
extern char data_1b715b8;
void C_28ec10::f_28ec10() {
    C_28ec10_1* x0_2p;
    C_28ec10_2* x8_1;
    C_28ec10_3 fr30;
    C_28ec10_4 fr0;
    x8_1 = m1728;
    fr30.m0 = &data_16c5fd0;
    fr30.m8 = 14;
    fr0.m0 = &data_1b715b8;
    fr0.m8 = this;
    fr0.m20 = (C_28ec10_1*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_28ec10_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x8_1->sub_027c410(&fr30, &fr0, 0);
    c4.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_28ed80 {
struct C_28ed80_0;
struct C_28ed80_1;
struct C_28ed80_4;
struct C_28ed80_2;
struct C_28ed80_3;
struct C_28ed80_0 {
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
struct C_28ed80_1 {
    char _0[0x15e0];
    unsigned char m15e0;
};
struct C_28ed80_4 {
};
struct C_28ed80_2 {
    char _0[0x250];
    C_28ed80_3* m250;
    char _258[0xd98];
    C_28ed80_4 mff0;
    char _ff1[0x6ff];
    unsigned char m16f0;
};
struct C_28ed80_3 {
    unsigned sub_0023490(unsigned);
};
void sub_027eff0(void*, unsigned);
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void f_28ed80(C_28ed80_2* x0) {
    C_28ed80_0* x0_1 = *(C_28ed80_0**)((char*)((char*)x0 + ((unsigned long)x0->m16f0 << 4)) + 5248);
    bool x8_4 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_4 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    if (x0->m250->sub_0023490(1) >> 0 & 1 || ((C_28ed80_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        sub_027eff0(&x0->mff0, 2);
        return;
    }
    sub_027eff0(&x0->mff0, 1);
}
}

namespace at_28ee90 {
struct C_28ee90;
struct C_28ee90_1;
struct C_28ee90 {
    unsigned f_28ee90();
    char _0[0x1690];
    C_28ee90_1* m1690;
};
struct C_28ee90_1 {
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
    virtual unsigned v17();
    virtual void v18();
    virtual unsigned v19();
};
unsigned C_28ee90::f_28ee90() {
    unsigned x20_1 = m1690->v17();
    float s0_2 = (float)(int)m1690->v19() * 0.375f;
    unsigned x8_5 = (unsigned)(int)s0_2;
    return (int)x20_1 <= (int)(x8_5 - (s0_2 != (float)(int)x8_5 & !(s0_2 >= 0.0f)));
}
}

}
// family 0x0280e00 _ZN3per9at_280e008C_280e008f_280e00Ev
// family 0x0280e10 _ZN3per9at_280e108C_280e108f_280e10Ev
// family 0x0284e70 _ZN3per9at_284e708C_284e708f_284e70Ev
// family 0x0285040 _ZN3per9at_2850408C_2850408f_285040EPNS0_10C_285040_5E
// family 0x0285830 _ZN3per9at_2858308C_2858308f_285830Eb
// family 0x028a750 _ZN3per9at_28a7508f_28a750EPvS1_PNS0_10C_28a750_1E
// family 0x028beb0 _ZN3per9at_28beb08C_28beb08f_28beb0Ev
// family 0x028c760 _ZN3per9at_28c7608f_28c760EPvS1_PNS0_10C_28c760_1E
// family 0x028c780 _ZN3per9at_28c7808f_28c780EPNS0_10C_28c780_0EPNS0_10C_28c780_1EPvj
// family 0x028d0d0 _ZN3per9at_28d0d08C_28d0d08f_28d0d0Ejj
// family 0x028d850 _ZN3per9at_28d8508C_28d8508f_28d850Ev
// family 0x028e020 _ZN3per9at_28e0208C_28e0208f_28e020Ev
// family 0x028e1e0 _ZN3per9at_28e1e08C_28e1e08f_28e1e0Ev
// family 0x028e8c0 _ZN3per9at_28e8c08C_28e8c08f_28e8c0Ev
// family 0x028ebd0 _ZN3per9at_28ebd08C_28ebd08f_28ebd0Ev
// family 0x028ec10 _ZN3per9at_28ec108C_28ec108f_28ec10Ev
// family 0x028ed80 _ZN3per9at_28ed808f_28ed80EPNS0_10C_28ed80_2E
// family 0x028ee90 _ZN3per9at_28ee908C_28ee908f_28ee90Ev
