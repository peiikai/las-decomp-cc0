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
#include "actor/vec_set.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_4428a0 {
struct C_4428a0_7;
struct C_4428a0_8;
struct C_4428a0;
struct C_4428a0_1;
struct C_4428a0_2;
struct C_4428a0_3;
struct C_4428a0_4;
struct C_4428a0_5;
struct C_4428a0_6;
struct C_4428a0_7 {
    void sub_0442320(unsigned);
    void sub_0442a60();
};
struct C_4428a0_8 {
    void sub_07c5b80(void*);
};
struct C_4428a0 {
    void f_4428a0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_4428a0_5* m80;
    char _88[0xf68];
    C_4428a0_7 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x662];
    C_4428a0_4* m1660;
    char _1668[0x48];
    C_4428a0_3* m16b0;
    char _16b8[0x58];
    C_4428a0_8 m1710;
    char _1711[0xf];
    V4 m1720;
    char _1730[0xc];
    unsigned m173c;
    char _1740[0x10];
    unsigned char m1750;
    char _1751[0x2f];
    V4 m1780;
    float m1790;
    char _1794[0x34];
    float m17c8;
    unsigned char m17cc;
};
struct C_4428a0_1 {
    V4 m0;
};
struct C_4428a0_2 {
    unsigned char m0;
    char _1[0xf];
};
struct C_4428a0_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_4428a0_4 {
    char _0[0x28c];
    unsigned m28c;
    unsigned m290;
    unsigned char m294;
};
struct C_4428a0_5 {
    void sub_0fb73c0(void*);
};
struct C_4428a0_6 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_4428a0_6 data_1cc6e88;
void C_4428a0::f_4428a0() {
    V4 q0_2;
    C_4428a0_1 fr10;
    C_4428a0_2 fr0;
    C_4428a0_3* x0_1 = m16b0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0442320(x0_2);
        }
    }
    mff0.sub_0442a60();
    if (!(m40 >> 31 & 1)) {
        m1710.sub_07c5b80(&m16b0);
        m1660->m294 = 0;
        m1660->m28c = 0;
        m1660->m290 = 0;
        if (mffd - 7 <= 4u) {
            V4 q0_1 = vOne(m1790);
            q0_2 = vMul(m1780, vFour(q0_1, 0));
        } else {
            q0_2 = m1720;
        }
        fr10.m0 = q0_2;
        C_4428a0_4* x0_6 = m1660;
        float s1_2 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr0, x0_6, (unsigned long)&fr10, 0.0f, s1_2);
        m1750 = fr0.m0;
        if (m16b0->mdb == 0) {
            *(V4*)&fr0 = sub_07c58a0(m173c);
            C_4428a0_5* x0_8 = m80;
            if (x0_8) {
                x0_8->sub_0fb73c0(&fr0);
            }
        }
    }
    if (m17cc != 0) {
        float s0_6 = m17c8 - data_1cc6e88.m0;
        m17c8 = (s0_6 < 0.0f ? 0.0f : s0_6);
    }
}
}

namespace at_442e00 {
struct C_442e00_0;
struct C_442e00_1;
struct C_442e00_2;
struct C_442e00_3;
struct C_442e00_0 {
    char _0[0x448];
    void* m448;
    Owner* m450;
    unsigned char m458;
};
struct C_442e00_1 {
    C_442e00_2* m0;
    Owner* m8;
};
struct C_442e00_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_442e00_3 {
    char _0[0x1660];
    C_442e00_2* m1660;
    Owner* m1668;
    char _1670[0xc0];
    void* m1730;
    char _1738[0x60];
    C_442e00_0* m1798;
    Owner* m17a0;
    char _17a8[0x20];
    float m17c8;
    unsigned char m17cc;
};
void sub_043f740(void*);
void sub_0442270(void*);
void sub_04495d0(void*);
void sub_0449630(void*, unsigned);
float sub_0449680(void*, unsigned, float);
float sub_0449bf0(float, float);
void f_442e00(C_442e00_3* x0) {
    Owner* x20_1;
    C_442e00_0* x21_1;
    C_442e00_1 fr0;
    Owner* x0_1 = x0->m17a0;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m1798;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        Owner* x0_3 = x21_1->m450;
        x21_1->m448 = nullptr;
        x21_1->m450 = nullptr;
        if (x0_3) {
            x0_3->__release_weak();
        }
        x21_1->m458 = 0;
    }
    sub_04495d0(x20_1);
    C_442e00_2* x8_2 = x0->m1660;
    x8_2->m1c4 = 1;
    sub_0449630(x0, 1);
    C_442e00_2* x8_3 = x0->m1660;
    Owner* x20_2 = x0->m1668;
    fr0.m0 = x8_3;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    sub_0442270(&fr0);
    sub_043f740(x20_2);
    x0->m1730 = nullptr;
    sub_0449680(x0, 0, 0.10000000149011612f);
    x0->m17c8 = sub_0449bf0(0.25f, 0.33333298563957214f);
    x0->m17cc = 1;
}
}

namespace at_443060 {
struct C_443060;
struct C_443060_1;
struct C_443060 {
    void sub_0449630(unsigned);
    void sub_0449680(unsigned, float);
    void f_443060();
    char _0[0x1660];
    C_443060_1* m1660;
    char _1668[0xcc];
    float m1734;
    float m1738;
    char _173c[0x4];
    unsigned m1740;
    unsigned m1744;
    float m1748;
    char _174c[0x7c];
    float m17c8;
    unsigned char m17cc;
};
struct C_443060_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
float sub_0449bf0(float, float);
void C_443060::f_443060() {
    m1660->m1c4 = 1;
    sub_0449630(1);
    m1740 = (unsigned)(long)((float)(int)(randomNext() & 3) * 90.0f * 2147483648.0f / 180.0f);
    m1734 = 0.033333335f;
    m1738 = 0.1f;
    m1744 = 89478480;
    m1748 = 0.5f;
    sub_0449680(1, 0.10000000149011612f);
    m17c8 = sub_0449bf0(0.8333330154418945f, 1.0f);
    m17cc = 1;
}
}

namespace at_443260 {
struct C_443260_4;
struct C_443260;
struct C_443260_1;
struct C_443260_2;
struct C_443260_3;
struct C_443260_4 {
};
struct C_443260 {
    void sub_0449630(unsigned);
    void sub_0449680(unsigned, float);
    void sub_0449ad0(void*);
    void f_443260();
    char _0[0x1650];
    C_443260_2* m1650;
    char _1658[0x8];
    C_443260_3* m1660;
    char _1668[0xc8];
    void* m1730;
    char _1738[0xc];
    unsigned m1744;
    float m1748;
    char _174c[0x14];
    C_443260_4 m1760;
    char _1761[0x67];
    float m17c8;
    unsigned char m17cc;
};
struct C_443260_1 {
    float m0;
};
struct C_443260_2 {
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
struct C_443260_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern C_443260_1 data_16afba8;
void C_443260::f_443260() {
    m1660->m1c4 = 1;
    sub_0449630(1);
    m1730 = nullptr;
    m1744 = 89478480;
    m1748 = 0.5f;
    sub_0449ad0(&m1760);
    sub_0449680(2, data_16afba8.m0);
    m1650->v21(1);
    m17c8 = 0.25f;
    m17cc = 1;
}
}

namespace at_4432f0 {
struct C_4432f0_1;
struct C_4432f0;
struct C_4432f0_1 {
    void sub_0442320(unsigned);
};
struct C_4432f0 {
    void f_4432f0();
    char _0[0xff0];
    C_4432f0_1 mff0;
    char _ff1[0x7d7];
    float m17c8;
};
void C_4432f0::f_4432f0() {
    if (!(m17c8 <= 0.0f)) {
        return;
    }
    mff0.sub_0442320(3);
}
}

namespace at_443310 {
struct C_443310;
struct C_443310_1;
struct C_443310 {
    void sub_0449630(unsigned);
    void f_443310();
    char _0[0x1660];
    C_443310_1* m1660;
    char _1668[0xcc];
    float m1734;
    float m1738;
    char _173c[0x8c];
    float m17c8;
    unsigned char m17cc;
};
struct C_443310_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_443310::f_443310() {
    m1660->m1c4 = 1;
    sub_0449630(1);
    m1734 = 0.15f;
    m1738 = 0.2f;
    m17c8 = 0.33333334f;
    m17cc = 1;
}
}

namespace at_443370 {
struct C_443370_1;
struct C_443370;
struct C_443370_1 {
    void sub_0442320(unsigned);
};
struct C_443370 {
    void f_443370();
    char _0[0xff0];
    C_443370_1 mff0;
    char _ff1[0x7d7];
    float m17c8;
};
void C_443370::f_443370() {
    if (!(m17c8 <= 0.0f)) {
        return;
    }
    mff0.sub_0442320(4);
}
}

namespace at_443390 {
struct C_443390;
struct C_443390_1;
struct C_443390_2;
struct C_443390 {
    void sub_0449630(unsigned);
    void f_443390();
    char _0[0x1650];
    C_443390_1* m1650;
    char _1658[0x8];
    C_443390_2* m1660;
    char _1668[0xc8];
    void* m1730;
    char _1738[0x90];
    float m17c8;
    unsigned char m17cc;
};
struct C_443390_1 {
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
struct C_443390_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_443390::f_443390() {
    m1660->m1c4 = 1;
    sub_0449630(1);
    C_443390_1* x0_1 = m1650;
    m1730 = nullptr;
    x0_1->v21(0);
    m17c8 = 0.133333f;
    m17cc = 1;
}
}

namespace at_4433f0 {
struct C_4433f0_1;
struct C_4433f0;
struct C_4433f0_2;
struct C_4433f0_1 {
    void sub_0442320(unsigned);
};
struct C_4433f0 {
    void f_4433f0();
    char _0[0xff0];
    C_4433f0_1 mff0;
    char _ff1[0x65f];
    C_4433f0_2* m1650;
    char _1658[0xf9];
    unsigned char m1751;
    char _1752[0x76];
    float m17c8;
};
struct C_4433f0_2 {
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
    virtual unsigned v20(float);
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_4433f0::f_4433f0() {
    float s0_1 = m17c8;
    if (!(s0_1 <= 0.0f)) {
        return;
    }
    if (m1751 != 11) {
        unsigned x0_2 = m1650->v20(s0_1);
        if (m1650->v23(x0_2 & 1) >> 0 & 1) {
            mff0.sub_0442320(0);
            return;
        }
        return;
    }
    mff0.sub_0442320(0);
}
}

namespace at_443470 {
struct C_443470;
struct C_443470_1;
struct C_443470_2;
struct C_443470 {
    void sub_0449630(unsigned);
    void sub_0449830(unsigned);
    void f_443470();
    char _0[0x1660];
    C_443470_2* m1660;
    char _1668[0x48];
    C_443470_1* m16b0;
    char _16b8[0x78];
    void* m1730;
};
struct C_443470_1 {
    char _0[0xca];
    unsigned char mca;
    char _cb[0x1];
    unsigned short mcc;
    char _ce[0x5];
    unsigned char md3;
    char _d4[0x7];
    unsigned char mdb;
};
struct C_443470_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_443470::f_443470() {
    m1660->m1c4 = 1;
    sub_0449630(1);
    sub_0449830(0);
    C_443470_1* x8_2 = m16b0;
    m1730 = nullptr;
    x8_2->mcc = 0;
    *(unsigned short*)((char*)x8_2 + 219) = 0;
    C_443470_1* x8_3 = m16b0;
    if (x8_3->mdb <= 4 && !(x8_3->mca >> 5 & 1) && x8_3->md3 != 255) {
        unsigned x9_5 = x8_3->mcc;
        if ((x9_5 & 4032) == 0) {
            x8_3->mcc = x9_5 | 32;
        }
    }
}
}

namespace at_443510 {
struct C_443510;
struct C_443510_1;
struct C_443510_2;
struct C_443510_3;
struct C_443510 {
    void sub_0449630(unsigned) noexcept;
    void sub_0449680(unsigned, float) noexcept;
    void f_443510() noexcept;
    char _0[0x80];
    C_443510_2* m80;
    char _88[0x15d8];
    C_443510_3* m1660;
    char _1668[0xc8];
    void* m1730;
    char _1738[0x4];
    unsigned m173c;
    unsigned m1740;
};
struct C_443510_1 {
    char _0[0x10];
    V4 m10;
};
struct C_443510_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_443510_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_443510_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern C_443510_1 data_1cc6e10;
void C_443510::f_443510() noexcept {
    C_443510_1* x8_3;
    m1660->m1c4 = 1;
    sub_0449630(1);
    C_443510_2* x20_1 = m80;
    m1730 = nullptr;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_3 = &x20_1->mb0;
    } else {
        x8_3 = &data_1cc6e10;
    }
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_3->m10);
    unsigned long x8_16 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m173c = (unsigned)x8_16;
    m1740 = (unsigned)x8_16;
    sub_0449680(5, 0.05000000074505806f);
}
}

namespace at_4436d0 {
struct C_4436d0_1;
struct C_4436d0;
struct C_4436d0_2;
struct C_4436d0_1 {
    void sub_0442320(unsigned);
};
struct C_4436d0 {
    void f_4436d0();
    char _0[0xff0];
    C_4436d0_1 mff0;
    char _ff1[0x65f];
    C_4436d0_2* m1650;
    char _1658[0xf9];
    unsigned char m1751;
};
struct C_4436d0_2 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_4436d0::f_4436d0() {
    if (m1751 != 11) {
        unsigned x0_2 = m1650->v20();
        if (m1650->v23(x0_2 & 1) >> 0 & 1) {
            mff0.sub_0442320(0);
            return;
        }
        return;
    }
    mff0.sub_0442320(0);
}
}

namespace at_443a30 {
struct C_443a30_3;
struct C_443a30;
struct C_443a30_1;
struct C_443a30_2;
struct C_443a30_3 {
};
struct C_443a30 {
    void sub_0449630(unsigned);
    void f_443a30();
    char _0[0x80];
    C_443a30_1* m80;
    char _88[0x15d8];
    C_443a30_2* m1660;
    char _1668[0x108];
    C_443a30_3 m1770;
    char _1771[0x1f];
    unsigned m1790;
};
struct C_443a30_1 {
    void sub_0fb6e00(void*);
};
struct C_443a30_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_443a30::f_443a30() {
    m1660->m1c4 = 0;
    sub_0449630(0);
    C_443a30_1* x0_1 = m80;
    m1790 = 0;
    if (x0_1) {
        x0_1->sub_0fb6e00(&m1770);
        return;
    }
}
}

namespace at_443a80 {
struct C_443a80_1;
struct C_443a80;
struct C_443a80_2;
struct C_443a80_1 {
    void sub_0442320(unsigned);
};
struct C_443a80 {
    void f_443a80();
    char _0[0xff0];
    C_443a80_1 mff0;
    char _ff1[0x65f];
    C_443a80_2* m1650;
    char _1658[0xf9];
    unsigned char m1751;
    char _1752[0x56];
    unsigned char m17a8;
};
struct C_443a80_2 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_443a80::f_443a80() {
    unsigned x0_2;
    if (m1751 == 11) {
        goto L443acc;
    }
n1:;
    x0_2 = m1650->v20();
    if (!(m1650->v23(x0_2 & 1) >> 0 & 1)) {
        goto L443af4;
    }
L443acc:;
    if (m17a8 == 0) {
        goto L443aec;
    }
n3:;
    mff0.sub_0442320(9);
    return;
L443aec:;
    mff0.sub_0442320(10);
    return;
L443af4:;
}
}

namespace at_443b00 {
struct C_443b00_0;
struct C_443b00_1;
struct C_443b00_0 {
    char _0[0x1660];
    C_443b00_1* m1660;
    char _1668[0x130];
    void* m1798;
    Owner* m17a0;
};
struct C_443b00_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void sub_04495d0(void*);
void sub_0449630(void*, unsigned);
void sub_0449680(void*, unsigned, float);
void sub_0acefc0(void*, unsigned);
LOCAL void f_443b00(C_443b00_0* x0) {
    Owner* x20_1;
    void* x21_1;
    Owner* x0_1 = x0->m17a0;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m1798;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        sub_0acefc0(((char*)x21_1 + 688), 2);
    }
    sub_04495d0(x20_1);
    x0->m1660->m1c4 = 0;
    sub_0449630(x0, 0);
    sub_0449680(x0, 7, 0.05000000074505806f);
}
}

namespace at_443bf0 {
struct C_443bf0_2;
struct C_443bf0;
struct C_443bf0_1;
struct C_443bf0_2 {
    void sub_0442320(unsigned);
};
struct C_443bf0 {
    void f_443bf0();
    char _0[0x250];
    C_443bf0_1* m250;
    char _258[0xd98];
    C_443bf0_2 mff0;
};
struct C_443bf0_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_443bf0::f_443bf0() {
    C_443bf0_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || !(x0_1->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    mff0.sub_0442320(12);
}
}

namespace at_443c40 {
struct C_443c40;
struct C_443c40_1;
struct C_443c40_2;
struct C_443c40 {
    void sub_0449630(unsigned);
    void sub_0449680(unsigned, float);
    void f_443c40();
    char _0[0x1660];
    C_443c40_2* m1660;
    char _1668[0x160];
    float m17c8;
    unsigned char m17cc;
};
struct C_443c40_1 {
    float m0;
};
struct C_443c40_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern C_443c40_1 data_16afba8;
void C_443c40::f_443c40() {
    m1660->m1c4 = 0;
    sub_0449630(0);
    sub_0449680(8, data_16afba8.m0);
    m17c8 = 2.0f;
    m17cc = 1;
}
}

namespace at_443f80 {
struct C_443f80_0;
struct C_443f80_1;
struct C_443f80_2;
struct C_443f80_0 {
    C_443f80_1* m0;
    Owner* m8;
};
struct C_443f80_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_443f80_2 {
    char _0[0x1660];
    C_443f80_1* m1660;
    Owner* m1668;
};
void sub_043f740(void*);
void sub_0442270(void*);
void sub_0449630(void*, unsigned);
void f_443f80(C_443f80_2* x0) {
    C_443f80_0 fr0;
    C_443f80_1* x8_1 = x0->m1660;
    x8_1->m1c4 = 1;
    sub_0449630(x0, 1);
    C_443f80_1* x8_2 = x0->m1660;
    Owner* x19_2 = x0->m1668;
    fr0.m0 = x8_2;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    sub_0442270(&fr0);
    sub_043f740(x19_2);
}
}

namespace at_443ff0 {
struct C_443ff0_0;
struct C_443ff0_1;
struct C_443ff0_2;
struct C_443ff0_3;
struct C_443ff0_4;
struct C_443ff0_0 {
    void* m0;
    unsigned long m8;
};
struct C_443ff0_1 {
    void* m0;
    unsigned long m8;
};
struct C_443ff0_2 {
    char _0[0x58];
    void* m58;
};
struct C_443ff0_3 {
    char _0[0xa2];
    unsigned short ma2;
    char _a4[0x15bc];
    C_443ff0_4* m1660;
    char _1668[0x58];
    C_443ff0_2* m16c0;
    char _16c8[0xd0];
    void* m1798;
    Owner* m17a0;
};
struct C_443ff0_4 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void sub_04495d0(void*);
void sub_0449630(void*, unsigned);
void sub_0449680(void*, unsigned, float);
void sub_0acefc0(void*, unsigned);
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
extern char data_16bbaf2;
extern char data_16dc7b9;
void f_443ff0(C_443ff0_3* x0) {
    Owner* x20_1;
    void* x21_1;
    C_443ff0_0 fr10;
    C_443ff0_1 fr0;
    Owner* x0_1 = x0->m17a0;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m1798;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        sub_0acefc0(((char*)x21_1 + 688), 3);
    }
    sub_04495d0(x20_1);
    x0->m1660->m1c4 = 0;
    sub_0449630(x0, 0);
    sub_0449680(x0, 10, 0.05000000074505806f);
    C_443ff0_2* x20_2 = x0->m16c0;
    fr0.m0 = &data_16bbaf2;
    fr0.m8 = 4;
    void* x0_7 = x20_2->m58;
    if (x0_7) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4ee0(x0_7, &fr10, &fr0);
        void* x0_8 = x20_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        sub_10d4410(x0_8, &fr10, &fr0);
    }
    x0->ma2 = x0->ma2 | 4;
}
}

namespace at_444140 {
struct C_444140;
struct C_444140_1;
struct C_444140 {
    void sub_0fac040();
    void f_444140();
    char _0[0x1650];
    C_444140_1* m1650;
    char _1658[0xf9];
    unsigned char m1751;
};
struct C_444140_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_444140::f_444140() {
    if (m1751 != 11) {
        unsigned x0_2 = m1650->v20();
        if (m1650->v23(x0_2 & 1) >> 0 & 1) {
            sub_0fac040();
            return;
        }
        return;
    }
    sub_0fac040();
}
}

namespace at_446a80 {
struct C_446a80;
struct C_446a80_1;
struct C_446a80_2;
struct C_446a80_3;
struct C_446a80_4;
struct C_446a80 {
    void f_446a80() noexcept;
    char _0[0x80];
    C_446a80_4* m80;
    char _88[0xf75];
    unsigned char mffd;
    char _ffe[0x662];
    void* m1660;
    C_446a80_3* m1668;
    char _1670[0xcc];
    unsigned m173c;
    unsigned m1740;
};
struct C_446a80_1 {
    char _0[0x10];
    V4 m10;
};
struct C_446a80_2 {
    void sub_0446c60() noexcept;
    void* m0;
    C_446a80_3* m8;
};
struct C_446a80_3 {
    void sub_043f740() noexcept;
};
struct C_446a80_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_446a80_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_446a80_1 data_1cc6e10;
void C_446a80::f_446a80() noexcept {
    C_446a80_1* x8_5;
    C_446a80_2 fr0;
    if (mffd == 21) {
        void* x8_2 = m1660;
        C_446a80_3* x20_1 = m1668;
        fr0.m0 = x8_2;
        fr0.m8 = x20_1;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
        }
        fr0.sub_0446c60();
        x20_1->sub_043f740();
        C_446a80_4* x20_2 = m80;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                x20_2->sub_0fb63e0();
            }
            x8_5 = &x20_2->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_5->m10);
        unsigned long x8_17 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
        m173c = (unsigned)x8_17;
        m1740 = (unsigned)x8_17;
    }
}
}

namespace at_447830 {
struct C_447830_0;
struct C_447830_1;
struct C_447830_0 {
    char _0[0x9e4];
    unsigned char m9e4;
    char _9e5[0x618];
    unsigned char mffd;
};
struct C_447830_1 {
    C_447830_0* m0;
    Owner* m8;
};
void sub_043eb30(void*) noexcept;
void sub_0440330(void*, void*, void*);
LOCAL void f_447830(C_447830_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_447830_0* x22_2;
    unsigned x9_5;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_043eb30(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        x9_5 = x22_2->mffd;
        if (x9_5 <= 21 && (1 << x9_5 & 2228256) != 0) {
            x22_2->m9e4 = 1;
        }
        cw.on = true;
        sub_0440330(x22_2, x1, x2);
        cw.on = false;
    }
    sub_043eb30(x19_1);
}
}

namespace at_449630 {
struct C_449630;
struct C_449630_1;
struct C_449630 {
    void sub_0449830(unsigned);
    void sub_0449870(unsigned);
    void f_449630(unsigned p1);
    char _0[0x1660];
    C_449630_1* m1660;
};
struct C_449630_1 {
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
void C_449630::f_449630(unsigned p1) {
    unsigned x20_1 = p1 & 1;
    m1660->v21(x20_1);
    sub_0449830(x20_1);
    sub_0449870(x20_1);
}
}

namespace at_449830 {
struct C_449830 {
    void sub_04499c0(unsigned, unsigned);
    void f_449830(unsigned p1);
};
void C_449830::f_449830(unsigned p1) {
    unsigned x20_1 = p1 & 1;
    sub_04499c0(0, x20_1);
    sub_04499c0(1, x20_1);
}
}

namespace at_4498b0 {
struct C_4498b0_0;
struct C_4498b0_1;
struct C_4498b0_0 {
    char _0[0x1690];
    C_4498b0_1* m1690;
    Owner* m1698;
};
struct C_4498b0_1 {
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
void f_4498b0(unsigned long x0, unsigned char p1, unsigned p2) {
    C_4498b0_0* x8_1 = (C_4498b0_0*)((char*)x0 + ((unsigned long)p1 << 4));
    C_4498b0_1* x21_1 = x8_1->m1690;
    Owner* x19_1 = x8_1->m1698;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x22_1) {
        x21_1->v21(p2 & 1);
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_4499c0 {
struct C_4499c0_0;
struct C_4499c0_1;
struct C_4499c0_0 {
    char _0[0x1670];
    C_4499c0_1* m1670;
    Owner* m1678;
};
struct C_4499c0_1 {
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
void f_4499c0(unsigned long x0, unsigned char p1, unsigned p2) {
    C_4499c0_0* x8_1 = (C_4499c0_0*)((char*)x0 + ((unsigned long)p1 << 4));
    C_4499c0_1* x21_1 = x8_1->m1670;
    Owner* x19_1 = x8_1->m1678;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x22_1) {
        x21_1->v21(p2 & 1);
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_449ad0 {
struct C_449ad0;
struct C_449ad0_1;
struct C_449ad0_2;
struct C_449ad0_3;
struct C_449ad0_4;
struct C_449ad0 {
    void f_449ad0(C_449ad0_4* x1) noexcept;
    char _0[0x80];
    C_449ad0_3* m80;
    char _88[0x16b4];
    unsigned m173c;
    unsigned m1740;
};
struct C_449ad0_1 {
    V4 m0;
};
struct C_449ad0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_449ad0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_449ad0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_449ad0_4 {
    V4 m0;
};
extern C_449ad0_1 data_1cc6e10;
void C_449ad0::f_449ad0(C_449ad0_4* x1) noexcept {
    C_449ad0_1* x8_2;
    unsigned x8_3;
    C_449ad0_3* x21_1 = m80;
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
        C_449ad0_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m173c;
    }
    m1740 = x8_3;
}
}

namespace at_449b70 {
struct C_449b70;
struct C_449b70_1;
struct C_449b70_3;
struct C_449b70_2;
struct C_449b70 {
    unsigned f_449b70() noexcept;
    char _0[0x80];
    C_449b70_2* m80;
    char _88[0x1628];
    C_449b70_1* m16b0;
    char _16b8[0x84];
    unsigned m173c;
};
struct C_449b70_1 {
    unsigned sub_00ef8d0(void*, unsigned, unsigned, float) noexcept;
};
struct C_449b70_3 {
};
struct C_449b70_2 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_449b70_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
unsigned C_449b70::f_449b70() noexcept {
    C_449b70_1* x19_1;
    void* x1_1;
    C_449b70_2* x21_1;
    x19_1 = m16b0;
    x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    return (x19_1->sub_00ef8d0(x1_1, m173c, 0x80000000, 3.0f) & 255) == 1;
}
}

namespace at_44f070 {
struct C_44f070_4;
struct C_44f070_3;
struct C_44f070;
struct C_44f070_1;
struct C_44f070_2;
struct C_44f070_4 {
    void sub_044f210(unsigned);
};
struct C_44f070_3 {
};
struct C_44f070 {
    void sub_044f120(unsigned);
    void f_44f070();
    char _0[0x80];
    C_44f070_1* m80;
    char _88[0x4c];
    unsigned md4;
    unsigned char md8;
    char _d9[0x187];
    C_44f070_3 m260;
    char _261[0xdff];
    C_44f070_4 m1060;
    char _1061[0x3ef];
    unsigned char m1450;
    char _1451[0x7];
    unsigned m1458;
    unsigned char m145c;
    char _145d[0x53];
    C_44f070_2* m14b0;
};
struct C_44f070_1 {
    void sub_0fb68e0(void*);
};
struct C_44f070_2 {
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
};
void C_44f070::f_44f070() {
    unsigned x8_8;
    C_44f070_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1450 = 0;
    C_44f070_2* x0_2 = m14b0;
    m1458 = 0;
    x0_2->v24();
    if (md8 != 3 || md4 == 0) {
        sub_044f120(1);
    } else {
        sub_044f120(0);
    }
    if (md8 == 3 && md4 != 0) {
        x8_8 = 1;
    } else {
        x8_8 = 0;
    }
    m145c = x8_8;
    m1060.sub_044f210(0);
}
}

namespace at_44f120 {
struct C_44f120_0;
struct C_44f120_1;
struct C_44f120_2;
struct C_44f120_3;
struct C_44f120_0 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_44f120_1 {
    C_44f120_2* m0;
    Owner* m8;
};
struct C_44f120_2 {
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
};
struct C_44f120_3 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x13d4];
    C_44f120_2* m1480;
    Owner* m1488;
};
void sub_044f3d0(void*);
void sub_044f430(void*);
void f_44f120(C_44f120_3* x0, unsigned p1) {
    C_44f120_0 fr10;
    C_44f120_1 fr0;
    C_44f120_2* x0_1 = x0->m1480;
    Owner* x19_1 = x0->m1488;
    if ((unsigned long)p1 >> 0 & 1) {
        if (x19_1) {
            x19_1->__add_shared();
        }
        if (x0_1) {
            unsigned x8_2 = x0->ma8;
            fr10.m0 = 0x91f737c8;
            fr10.m4 = x8_2;
            fr10.m8 = nullptr;
            x0_1->v18(&fr10);
        }
        sub_044f3d0(x19_1);
        C_44f120_2* x8_5 = x0->m1480;
        x19_1 = x0->m1488;
        fr0.m0 = x8_5;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
        }
        sub_044f430(&fr0);
    } else {
        if (x19_1) {
            x19_1->__add_shared();
        }
        if (x0_1) {
            unsigned x8_8 = x0->ma8;
            fr10.m0 = 0x8706389a;
            fr10.m4 = x8_8;
            fr10.m8 = nullptr;
            x0_1->v18(&fr10);
        }
    }
    sub_044f3d0(x19_1);
}
}

namespace at_44f8a0 {
struct C_44f8a0_6;
struct C_44f8a0_7;
struct C_44f8a0;
struct C_44f8a0_1;
struct C_44f8a0_2;
struct C_44f8a0_3;
struct C_44f8a0_4;
struct C_44f8a0_5;
struct C_44f8a0_6 {
    void sub_044f210(unsigned);
    void sub_044fa30();
};
struct C_44f8a0_7 {
    void sub_07c5b80(void*);
};
struct C_44f8a0 {
    void f_44f8a0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_44f8a0_4* m80;
    char _88[0xfd8];
    C_44f8a0_6 m1060;
    char _1061[0xc];
    unsigned char m106d;
    char _106e[0x3a2];
    C_44f8a0_7 m1410;
    char _1411[0xf];
    V4 m1420;
    char _1430[0xc];
    unsigned m143c;
    char _1440[0x10];
    unsigned char m1450;
    char _1451[0x7];
    float m1458;
    char _145c[0x24];
    void* m1480;
    char _1488[0x28];
    C_44f8a0_3* m14b0;
};
struct C_44f8a0_1 {
    V4 m0;
};
struct C_44f8a0_2 {
    unsigned char m0;
    char _1[0xf];
};
struct C_44f8a0_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_44f8a0_4 {
    void sub_0fb73c0(void*);
};
struct C_44f8a0_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_44f8a0_5 data_1cc6e80;
void C_44f8a0::f_44f8a0() {
    C_44f8a0_1 fr10;
    C_44f8a0_2 fr0;
    C_44f8a0_3* x0_1 = m14b0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(m106d);
        if (m106d != (unsigned char)x0_2) {
            m1060.sub_044f210(x0_2);
        }
    }
    m1060.sub_044fa30();
    if (!(m40 >> 31 & 1)) {
        m1410.sub_07c5b80(&m14b0);
        V4 q0_1 = m14b0->mb0;
        if (m106d == 2) {
            V4 q1_2 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1458);
            q0_1 = vAdd(q0_1, vAdd(m1420, q1_2));
        }
        fr10.m0 = q0_1;
        void* x0_6 = m1480;
        float s1_4 = data_1cc6e80.m0;
        put<26, unsigned long, float, float>(&fr0, x0_6, (unsigned long)&fr10, 0.0f, s1_4);
        m1450 = fr0.m0;
        *(V4*)&fr0 = sub_07c58a0(m143c);
        C_44f8a0_4* x0_8 = m80;
        if (x0_8) {
            x0_8->sub_0fb73c0(&fr0);
        }
    }
}
}

}
// family 0x04428a0 _ZN3per9at_4428a08C_4428a08f_4428a0Ev
// family 0x0442e00 _ZN3per9at_442e008f_442e00EPNS0_10C_442e00_3E
// family 0x0443060 _ZN3per9at_4430608C_4430608f_443060Ev
// family 0x0443260 _ZN3per9at_4432608C_4432608f_443260Ev
// family 0x04432f0 _ZN3per9at_4432f08C_4432f08f_4432f0Ev
// family 0x0443310 _ZN3per9at_4433108C_4433108f_443310Ev
// family 0x0443370 _ZN3per9at_4433708C_4433708f_443370Ev
// family 0x0443390 _ZN3per9at_4433908C_4433908f_443390Ev
// family 0x04433f0 _ZN3per9at_4433f08C_4433f08f_4433f0Ev
// family 0x0443470 _ZN3per9at_4434708C_4434708f_443470Ev
// family 0x0443510 _ZN3per9at_4435108C_4435108f_443510Ev
// family 0x04436d0 _ZN3per9at_4436d08C_4436d08f_4436d0Ev
// family 0x0443a30 _ZN3per9at_443a308C_443a308f_443a30Ev
// family 0x0443a80 _ZN3per9at_443a808C_443a808f_443a80Ev
// family 0x0443b00 _ZN3per9at_443b008f_443b00EPNS0_10C_443b00_0E
// family 0x0443bf0 _ZN3per9at_443bf08C_443bf08f_443bf0Ev
// family 0x0443c40 _ZN3per9at_443c408C_443c408f_443c40Ev
// family 0x0443f80 _ZN3per9at_443f808f_443f80EPNS0_10C_443f80_2E
// family 0x0443ff0 _ZN3per9at_443ff08f_443ff0EPNS0_10C_443ff0_3E
// family 0x0444140 _ZN3per9at_4441408C_4441408f_444140Ev
// family 0x0446a80 _ZN3per9at_446a808C_446a808f_446a80Ev
// family 0x0447830 _ZN3per9at_4478308f_447830EPNS0_10C_447830_1EPvS3_
// family 0x0449630 _ZN3per9at_4496308C_4496308f_449630Ej
// family 0x0449830 _ZN3per9at_4498308C_4498308f_449830Ej
// family 0x04498b0 _ZN3per9at_4498b08f_4498b0Emhj
// family 0x04499c0 _ZN3per9at_4499c08f_4499c0Emhj
// family 0x0449ad0 _ZN3per9at_449ad08C_449ad08f_449ad0EPNS0_10C_449ad0_4E
// family 0x0449b70 _ZN3per9at_449b708C_449b708f_449b70Ev
// family 0x044f070 _ZN3per9at_44f0708C_44f0708f_44f070Ev
// family 0x044f120 _ZN3per9at_44f1208f_44f120EPNS0_10C_44f120_3Ej
// family 0x044f8a0 _ZN3per9at_44f8a08C_44f8a08f_44f8a0Ev
