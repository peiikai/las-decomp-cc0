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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_da0460 {
struct C_da0460;
struct C_da0460_1;
struct C_da0460 {
    unsigned long f_da0460();
    char _0[0x8];
    C_da0460_1* m8;
};
struct C_da0460_1 {
    char _0[0x156];
    unsigned char m156;
};
unsigned long C_da0460::f_da0460() {
    return (unsigned long)(m8->m156 != 0);
}
}

namespace at_da0510 {
struct C_da0510;
struct C_da0510_1;
struct C_da0510_2;
struct C_da0510 {
    unsigned f_da0510(C_da0510_1* x1);
    char _0[0x8];
    C_da0510_2* m8;
};
struct C_da0510_1 {
    unsigned sub_0d8e250();
};
struct C_da0510_2 {
    char _0[0x156];
    unsigned char m156;
};
unsigned C_da0510::f_da0510(C_da0510_1* x1) {
    if (m8->m156 == 0) {
        return 0;
    }
    return x1->sub_0d8e250();
}
}

namespace at_da0530 {
struct C_da0530;
struct C_da0530_1;
struct C_da0530_2;
struct C_da0530_3;
struct C_da0530_4;
struct C_da0530 {
    void sub_03acce0(void*, void*);
    void f_da0530(C_da0530_4* x1) noexcept;
    void* m0;
    void* m8;
};
struct C_da0530_1 {
    void sub_00e5bb0() noexcept;
};
struct C_da0530_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_da0530_3 {
    void* m0;
    char _8[0x18];
    C_da0530_2* m20;
    char _28[0x8];
};
struct C_da0530_4 {
    char _0[0x118];
    void* m118;
    Owner* m120;
};
extern char data_1b80370;
void C_da0530::f_da0530(C_da0530_4* x1) noexcept {
    Owner* x0_1;
    C_da0530_1* x0_2;
    C_da0530_2* x0_4p;
    void* x1_1;
    C_da0530_3 fr0;
    x0_1 = x1->m120;
    if (x0_1) {
        x0_2 = (C_da0530_1*)x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x1_1 = nullptr;
    } else {
        x1_1 = x1->m118;
    }
    auto cw_ = [&]() INLINE {
        C_da0530_2* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
        x0_2->sub_00e5bb0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1_1) {
        fr0.m0 = &data_1b80370;
        fr0.m20 = (C_da0530_2*)&fr0;
        cw.on = true;
        sub_03acce0(x1_1, &fr0);
        cw.on = false;
        x0_4p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4p) {
            x0_4p->v4();
        } else {
            if (x0_4p) {
                x0_4p->v5();
            }
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
    if (x0_2) {
        ((Owner*)x0_2)->__release_shared();
    }
}
}

namespace at_da0720 {
struct C_da0720;
struct C_da0720_1;
struct C_da0720_2;
struct C_da0720 {
    void sub_00d9070(unsigned, void*, unsigned);
    void f_da0720(C_da0720_2* x1);
};
struct C_da0720_1 {
    void* m0;
    Owner* m8;
};
struct C_da0720_2 {
    void* m0;
    Owner* m8;
};
void C_da0720::f_da0720(C_da0720_2* x1) {
    Owner* x19_1;
    C_da0720_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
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
    sub_00d9070(2, &fr0, 1);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_da0910 {
struct C_da0910_4;
struct C_da0910_3;
struct C_da0910_2;
struct C_da0910;
struct C_da0910_1;
struct C_da0910_4 {
    void sub_0d28640();
};
struct C_da0910_3 {
    void sub_0d28640();
};
struct C_da0910_2 {
};
struct C_da0910 {
    void f_da0910();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_da0910_2 m40;
    char _41[0x1f];
    C_da0910_1* m60;
    char _68[0x60];
    void* mc8;
    char _d0[0x8];
    C_da0910_3 md8;
    char _d9[0x17];
    void* mf0;
    char _f8[0x8];
    C_da0910_4 m100;
    char _101[0x1f];
    Owner* m120;
};
struct C_da0910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1bd90;
void C_da0910::f_da0910() {
    m0 = &data_1c1bd90;
    m8 = ((char*)&data_1c1bd90 + 168);
    Owner* x0_1 = m120;
    if (x0_1) {
        x0_1->__release_weak();
    }
    mf0 = &data_1c1b3d0;
    m100.sub_0d28640();
    mc8 = &data_1c1b3d0;
    md8.sub_0d28640();
    C_da0910_1* x0_4p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    void* x0_5 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_5) {
        m18 = x0_5;
        ::operator delete(x0_5);
        return;
    }
}
}

namespace at_da1730 {
struct C_da1730;
struct C_da1730_1;
struct C_da1730_4;
struct C_da1730_2;
struct C_da1730_3;
struct C_da1730_5;
struct C_da1730 {
    unsigned f_da1730(C_da1730_5* x1);
    char _0[0x8];
    C_da1730_3* m8;
};
struct C_da1730_1 {
    unsigned sub_01274b0(V4);
    char _0[0x5a];
    unsigned short m5a;
};
struct C_da1730_4 {
    char _0[0x10];
    V4 m10;
};
struct C_da1730_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_da1730_4 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_da1730_3 {
    char _0[0x108];
    unsigned char m108;
    char _109[0x1b];
    float m124;
};
struct C_da1730_5 {
    char _0[0x80];
    C_da1730_2* m80;
    char _88[0x310];
    C_da1730_1* m398;
    Owner* m3a0;
    char _3a8[0x123c];
    float m15e4;
    char _15e8[0x551];
    unsigned char m1b39;
    char _1b3a[0x52];
    unsigned char m1b8c;
};
extern C_da1730_4 data_1cc6e10;
unsigned C_da1730::f_da1730(C_da1730_5* x1) {
    float s0_1;
    float s0_2;
    Owner* x19_1;
    unsigned x20_1;
    C_da1730_1* x21_1;
    C_da1730_2* x22_1;
    C_da1730_3* x23_1;
    unsigned x8_4;
    C_da1730_4* x8_8;
    unsigned x9_3;
    x23_1 = m8;
    if (x23_1->m108 == 2) {
        goto Lda1770;
    }
n1:;
    x20_1 = 0;
Lda1758:;
    return x20_1;
Lda1770:;
    x21_1 = x1->m398;
    x19_1 = x1->m3a0;
    if (!x19_1) {
        goto Lda1794;
    }
n2:;
    x19_1->__add_shared();
Lda1794:;
    x9_3 = x1->m1b39;
    x8_4 = x21_1->m5a;
    if (x9_3 == 0) {
        goto Lda17dc;
    }
n3:;
    if (x8_4 != 3) {
        goto Lda1824;
    }
n4:;
    s0_1 = x1->m15e4;
    s0_2 = (s0_1 > 0.0f ? s0_1 : -s0_1);
Lda17bc:;
    if (!(s0_2 > 0.5f)) {
        goto Lda1824;
    }
n5:;
    x20_1 = x23_1->m124 < 0.0f;
    if (x19_1) {
        goto Lda182c;
    }
    goto Lda1758;
Lda17dc:;
    if (x8_4 == 0 || (unsigned long)x1->m1b8c >> 2 & 1) {
        goto Lda1824;
    }
n8:;
    x22_1 = x1->m80;
    if (!x22_1) {
        goto Lda186c;
    }
n9:;
    if (x22_1->me0 != 0) {
        goto Lda1860;
    }
Lda17fc:;
    x8_8 = &x22_1->mb0;
Lda1800:;
    if (!(x21_1->sub_01274b0(x8_8->m10) >> 0 & 1) || x21_1->m5a != 3) {
        goto Lda1824;
    }
n12:;
    s0_2 = x1->m15e4;
    goto Lda17bc;
Lda1824:;
    x20_1 = 0;
    if (!x19_1) {
        goto Lda1758;
    }
Lda182c:;
    x19_1->__release_shared();
    goto Lda1758;
Lda1860:;
    [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
    goto Lda17fc;
Lda186c:;
    x8_8 = &data_1cc6e10;
    goto Lda1800;
}
}

namespace at_da1910 {
struct C_da1910;
struct C_da1910_1;
struct C_da1910 {
    unsigned long f_da1910();
    char _0[0x8];
    C_da1910_1* m8;
};
struct C_da1910_1 {
    char _0[0x18c];
    unsigned char m18c;
};
unsigned long C_da1910::f_da1910() {
    return (unsigned long)(m8->m18c != 0);
}
}

namespace at_da1c40 {
struct C_da1c40;
struct C_da1c40_1;
struct C_da1c40 {
    unsigned long f_da1c40();
    char _0[0x8];
    C_da1c40_1* m8;
};
struct C_da1c40_1 {
    char _0[0x18d];
    unsigned char m18d;
};
unsigned long C_da1c40::f_da1c40() {
    return (unsigned long)(m8->m18d != 0);
}
}

namespace at_da1e80 {
struct C_da1e80_4;
struct C_da1e80_3;
struct C_da1e80_2;
struct C_da1e80_1;
struct C_da1e80;
struct C_da1e80_4 {
    void sub_0d28640();
};
struct C_da1e80_3 {
    void sub_0d28640();
};
struct C_da1e80_2 {
    void sub_0d28640();
};
struct C_da1e80_1 {
    void sub_0d285d0();
};
struct C_da1e80 {
    void f_da1e80();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_da1e80_1 m30;
    char _31[0x5f];
    void* m90;
    char _98[0x8];
    C_da1e80_2 ma0;
    char _a1[0x17];
    void* mb8;
    char _c0[0x8];
    C_da1e80_3 mc8;
    char _c9[0x17];
    void* me0;
    char _e8[0x8];
    C_da1e80_4 mf0;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1bf30;
void C_da1e80::f_da1e80() {
    m0 = &data_1c1bf30;
    m8 = ((char*)&data_1c1bf30 + 168);
    me0 = &data_1c1b3d0;
    mf0.sub_0d28640();
    mb8 = &data_1c1b3d0;
    mc8.sub_0d28640();
    m90 = &data_1c1b3d0;
    ma0.sub_0d28640();
    m30.sub_0d285d0();
    void* x0_5 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_5) {
        m18 = x0_5;
        ::operator delete(x0_5);
        return;
    }
}
}

namespace at_da3670 {
struct C_da3670 {
    bool f_da3670();
    char _0[0x108];
    unsigned char m108;
};
bool C_da3670::f_da3670() {
    switch (m108) {
    case 3: case 4: case 6: case 7: case 8: goto s1_entry;
    case 5: goto s2_entry;
    default: goto Lda3690;
    }
s1_entry:;
    return 0;
s2_entry:;
    return 1;
Lda3690:;
    return 1;
}
}

namespace at_da36a0 {
struct C_da36a0 {
    bool f_da36a0(void* x1, unsigned char p2);
    char _0[0x108];
    unsigned char m108;
};
bool C_da36a0::f_da36a0(void* x1, unsigned char p2) {
    if (p2 == 11) {
        goto Lda36b4;
    }
Lda36ac:;
    return 1;
Lda36b4:;
    switch (m108) {
    case 3: case 4: case 6: case 8: case 10: goto s1_Lda36b4;
    case 5: case 7: case 9: goto s2_Lda36b4;
    default: goto Lda36ac;
    }
s1_Lda36b4:;
    return 0;
s2_Lda36b4:;
    return 1;
}
}

namespace at_da36e0 {
struct C_da36e0;
struct C_da36e0_1;
struct C_da36e0_2;
struct C_da36e0_3;
struct C_da36e0_4;
struct C_da36e0_5;
struct C_da36e0 {
    void sub_0d6d690();
    void f_da36e0();
    char _0[0x1568];
    C_da36e0_4* m1568;
    char _1570[0x638];
    C_da36e0_1* m1ba8;
};
struct C_da36e0_1 {
    unsigned short m0;
    char _2[0x2];
    unsigned m4;
};
struct C_da36e0_2 {
    float m0;
};
struct C_da36e0_3 {
    C_da36e0_5* m0;
};
struct C_da36e0_4 {
    void sub_0ded130(unsigned, unsigned, float);
};
struct C_da36e0_5 {
    char _0[0x84];
    short m84;
};
extern C_da36e0_2 data_16afc44;
extern C_da36e0_3 data_1cc1368;
void C_da36e0::f_da36e0() {
    m1568->sub_0ded130(20, 0, data_16afc44.m0);
    C_da36e0_1* x8_2 = m1ba8;
    x8_2->m0 = 0;
    x8_2->m4 = 0;
    if ((int)data_1cc1368.m0->m84 > 0) {
        return;
    }
    sub_0d6d690();
}
}

namespace at_da3cb0 {
struct C_da3cb0;
struct C_da3cb0_1;
struct C_da3cb0_2;
struct C_da3cb0_3;
struct C_da3cb0_4;
struct C_da3cb0_5;
struct C_da3cb0 {
    V4 sub_0d6d690() noexcept;
    void f_da3cb0() noexcept;
    char _0[0x80];
    C_da3cb0_2* m80;
    char _88[0x14e0];
    C_da3cb0_1* m1568;
    char _1570[0xe0];
    V4 m1650;
    char _1660[0x20];
    unsigned char m1680;
    char _1681[0x7];
    C_da3cb0_3* m1688;
};
struct C_da3cb0_1 {
    void sub_0ded130(unsigned, unsigned, float) noexcept;
};
struct C_da3cb0_2 {
    V4 sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_da3cb0_3 {
    char _0[0x18];
    float m18;
    float m1c;
    float m20;
};
struct C_da3cb0_4 {
    void* m0;
    void* m8;
};
struct C_da3cb0_5 {
    void* m0;
    void* m8;
};
extern __attribute__((aligned(8))) C_da3cb0_5 data_1cc6e10;
void C_da3cb0::f_da3cb0() noexcept {
    V4 q0_2;
    V4 q1_1;
    float s0_39;
    C_da3cb0_1* x0_1;
    C_da3cb0_2* x0_3;
    void* x10_1;
    C_da3cb0_2* x20_1;
    unsigned x8_3;
    C_da3cb0_3* x8_5;
    void* x9_2;
    void* x9_4;
    void* x9_8;
    C_da3cb0_4 fr0;
    x0_1 = m1568;
    x0_1->sub_0ded130(399, 0, 0.06666667014360428f);
    sub_0d6d690();
    x8_3 = m1680;
    if (!(x8_3 >> 0 & 1)) {
        goto Lda3d40;
    }
n1:;
    x20_1 = m80;
    if (!x20_1) {
        goto Lda3d7c;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lda3d54;
    }
n3:;
    x9_2 = x20_1->mb8;
    fr0.m8 = x9_2;
    fr0.m0 = x20_1->mb0;
Lda3d18:;
    if (!(x8_3 >> 3 & 1)) {
        goto Lda3d90;
    }
Lda3d1c:;
    q0_2 = m1650;
Lda3d20:;
    s0_39 = vGet(q0_2, 1);
Lda3d24:;
    q1_1 = *(V4*)&fr0;
    *(V4*)&fr0 = vMix(q1_1, vOne(s0_39), 0, 4, 2, 3);
    x0_3 = m80;
    if (!x0_3) {
        goto Lda3d40;
    }
n5:;
    x0_3->sub_0fb6e00(&fr0);
Lda3d40:;
    return;
Lda3d54:;
    x20_1->sub_0fb63e0();
    x9_4 = x20_1->mb8;
    x8_3 = m1680;
    fr0.m8 = x9_4;
    fr0.m0 = x20_1->mb0;
    if (x8_3 >> 0 & 1) {
        goto Lda3d18;
    }
n6:;
    s0_39 = 0.0f;
    goto Lda3d24;
Lda3d7c:;
    x10_1 = data_1cc6e10.m0;
    x9_8 = data_1cc6e10.m8;
    fr0.m0 = x10_1;
    fr0.m8 = x9_8;
    if (x8_3 >> 3 & 1) {
        goto Lda3d1c;
    }
Lda3d90:;
    m1680 = x8_3 | 8;
    x8_5 = m1688;
    q0_2 = vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x8_5->m18), 1, x8_5->m1c), 2, x8_5->m20);
    m1650 = q0_2;
    goto Lda3d20;
}
}

namespace at_da3dd0 {
struct C_da3dd0;
struct C_da3dd0_1;
struct C_da3dd0_2;
struct C_da3dd0_3;
struct C_da3dd0_4;
struct C_da3dd0 {
    void f_da3dd0(C_da3dd0_2* x1);
    char _0[0x160];
    float m160;
    char _164[0x1c];
    unsigned m180;
    char _184[0xd];
    unsigned char m191;
};
struct C_da3dd0_1 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_da3dd0_2 {
    void sub_0d6d690();
    char _0[0x2d8];
    C_da3dd0_1* m2d8;
    char _2e0[0x1288];
    C_da3dd0_4* m1568;
};
struct C_da3dd0_3 {
    float m0;
};
struct C_da3dd0_4 {
    void sub_0ded130(unsigned, unsigned, float);
};
extern C_da3dd0_3 data_16afc44;
void C_da3dd0::f_da3dd0(C_da3dd0_2* x1) {
    C_da3dd0_1* x21_1 = x1->m2d8;
    if (x21_1) {
        x21_1->v21(0);
        x21_1->m1c4 = 0;
    }
    x1->m1568->sub_0ded130(226, 0, data_16afc44.m0);
    m180 = 0;
    m191 = 0;
    m160 = 5.0f;
    x1->sub_0d6d690();
}
}

namespace at_da4100 {
struct C_da4100;
struct C_da4100_1;
struct C_da4100_2;
struct C_da4100_3;
struct C_da4100_4;
struct C_da4100_5;
struct C_da4100_6;
struct C_da4100_7;
struct C_da4100_8;
struct C_da4100 {
    void f_da4100(C_da4100_5* x1);
    char _0[0x108];
    unsigned char m108;
    char _109[0x67];
    unsigned long m170;
    unsigned m178;
    char _17c[0x11];
    unsigned char m18d;
};
struct C_da4100_1 {
    void* m0;
    unsigned long m8;
};
struct C_da4100_2 {
    void* m0;
    unsigned long m8;
};
struct C_da4100_3 {
    char _0[0x58];
    C_da4100_4* m58;
};
struct C_da4100_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_da4100_5 {
    char _0[0x1568];
    C_da4100_7* m1568;
    char _1570[0x918];
    C_da4100_3* m1e88;
};
struct C_da4100_6 {
    C_da4100_8* m0;
};
struct C_da4100_7 {
    void sub_0ded130(unsigned, unsigned, float);
};
struct C_da4100_8 {
    char _0[0x84];
    short m84;
};
extern char data_16dc7b9;
extern char data_16de584;
extern __attribute__((aligned(8))) C_da4100_6 data_1cc1368;
void C_da4100::f_da4100(C_da4100_5* x1) {
    C_da4100_1 fr10;
    C_da4100_2 fr0;
    if ((int)data_1cc1368.m0->m84 <= 0) {
        m18d = 1;
        m108 = 11;
    } else {
        x1->m1568->sub_0ded130(318, 0, 0.06666667014360428f);
        C_da4100_3* x20_2 = x1->m1e88;
        if (x20_2) {
            fr0.m0 = &data_16de584;
            fr0.m8 = 9;
            C_da4100_4* x0_2 = x20_2->m58;
            if (x0_2) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_2->sub_10d4ee0(&fr10, &fr0);
                C_da4100_4* x0_3 = x20_2->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4410(&fr10, &fr0);
            }
        }
        m170 = 1065353216;
        m178 = 0;
    }
}
}

namespace at_da5430 {
struct C_da5430;
struct C_da5430_1;
struct C_da5430_2;
struct C_da5430_3;
struct C_da5430 {
    void f_da5430(C_da5430_1* x1, C_da5430_2* x2, float s0);
    float m0;
};
struct C_da5430_1 {
    float m0;
};
struct C_da5430_2 {
    float m0;
};
struct C_da5430_3 {
    float m0;
};
extern C_da5430_3 data_1cc6e7c;
void C_da5430::f_da5430(C_da5430_1* x1, C_da5430_2* x2, float s0) {
    float s1_1 = x1->m0;
    if (s1_1 > 0.0f) {
        float s0_2 = s1_1 - data_1cc6e7c.m0 * s0;
        x1->m0 = s0_2;
        if (s0_2 <= 0.0f) {
            x1->m0 = 0;
            x2->m0 = 10.0f;
            return;
        }
        return;
    }
    float s1_2 = *(float*)&x2->m0;
    if (s1_2 > 0.0f) {
        float s0_4 = s1_2 - data_1cc6e7c.m0 * s0;
        *(float*)&x2->m0 = s0_4;
        if (s0_4 <= 0.0f) {
            x2->m0 = 0;
            m0 = 1.0f;
            return;
        }
        m0 = s0_4 / 10.0f + 1.0f;
        return;
    }
}
}

namespace at_da5b90 {
struct C_da5b90;
struct C_da5b90_1;
struct C_da5b90_2;
struct C_da5b90_3;
struct C_da5b90_4;
struct C_da5b90 {
    void f_da5b90();
    char _0[0x1e0];
    C_da5b90_4* m1e0;
    char _1e8[0x118];
    void* m300;
    unsigned m308;
    char _30c[0xe];
    unsigned char m31a;
};
struct C_da5b90_1 {
    char _0[0xa8];
    unsigned char ma8;
};
struct C_da5b90_2 {
    void sub_0ded130(unsigned, unsigned, float);
};
struct C_da5b90_3 {
    C_da5b90_1* m0;
};
struct C_da5b90_4 {
    char _0[0x1568];
    C_da5b90_2* m1568;
};
extern C_da5b90_3 data_1cc1368;
void C_da5b90::f_da5b90() {
    unsigned x8_1 = m31a;
    m300 = nullptr;
    m308 = 0;
    if (x8_1 == 0) {
        C_da5b90_1* x8_3 = data_1cc1368.m0;
        C_da5b90_2* x0_1 = m1e0->m1568;
        if ((unsigned long)x8_3->ma8 >> 0 & 1) {
            x0_1->sub_0ded130(10, 0, 0.06666667014360428f);
            return;
        }
        x0_1->sub_0ded130(353, 0, 0.06666667014360428f);
        return;
    }
    m1e0->m1568->sub_0ded130(78, 0, 0.06666667014360428f);
}
}

namespace at_da8ab0 {
struct C_da8ab0 {
    void f_da8ab0();
    char _0[0x300];
    void* m300;
    unsigned m308;
};
void C_da8ab0::f_da8ab0() {
    m300 = nullptr;
    m308 = 0;
}
}

namespace at_da8ac0 {
struct C_da8ac0_5;
struct C_da8ac0;
struct C_da8ac0_1;
struct C_da8ac0_2;
struct C_da8ac0_3;
struct C_da8ac0_4;
struct C_da8ac0_6;
struct C_da8ac0_7;
struct C_da8ac0_8;
struct C_da8ac0_5 {
    void sub_0da9680(unsigned) noexcept;
};
struct C_da8ac0 {
    unsigned sub_0da9390(void*) noexcept;
    void f_da8ac0() noexcept;
    char _0[0x30];
    C_da8ac0_5 m30;
    char _31[0x1af];
    C_da8ac0_2* m1e0;
    char _1e8[0x135];
    unsigned char m31d;
};
struct C_da8ac0_1 {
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
    virtual C_da8ac0_6* v33();
};
struct C_da8ac0_2 {
    char _0[0x1568];
    C_da8ac0_7* m1568;
};
struct C_da8ac0_3 {
    void sub_0d57260(void*, void*, void*, float, float) noexcept;
    char _0[0x8];
};
struct C_da8ac0_4 {
    float m0;
};
struct C_da8ac0_6 {
    C_da8ac0_8* m0;
};
struct C_da8ac0_7 {
    char _0[0x8];
    C_da8ac0_1* m8;
};
struct C_da8ac0_8 {
    char _0[0xd0];
    void* md0;
};
extern C_da8ac0_4 data_1cc6e88;
void C_da8ac0::f_da8ac0() noexcept {
    float q8_1;
    C_da8ac0_1* x0_1;
    C_da8ac0_2* x20_1;
    C_da8ac0_3 frh;
    x20_1 = m1e0;
    q8_1 = data_1cc6e88.m0;
    x0_1 = x20_1->m1568->m8;
    frh.sub_0d57260(x20_1, (void*)(&nn::util::Vector3f::ConstantZero), ((char*)((unsigned long (*)())x0_1->v33()->m0->md0)() + 16), 0.0f, q8_1);
    if (sub_0da9390(m1e0) >> 0 & 1) {
        m30.sub_0da9680(2);
    } else {
        if (m31d == 0) {
            m30.sub_0da9680(1);
        }
    }
}
}

namespace at_da8db0 {
struct C_da8db0;
struct C_da8db0_1;
struct C_da8db0 {
    unsigned f_da8db0();
    char _0[0x8];
    C_da8db0_1* m8;
};
struct C_da8db0_1 {
    char _0[0x3d];
    unsigned char m3d;
};
unsigned C_da8db0::f_da8db0() {
    return (unsigned long)(m8->m3d - 3 > 1u);
}
}

namespace at_da9370 {
struct C_da9370;
struct C_da9370_1;
struct C_da9370 {
    unsigned long f_da9370();
    char _0[0x8];
    C_da9370_1* m8;
};
struct C_da9370_1 {
    char _0[0x318];
    unsigned char m318;
};
unsigned long C_da9370::f_da9370() {
    return (unsigned long)(m8->m318 != 0);
}
}

namespace at_da9900 {
struct C_da9900_7;
struct C_da9900_6;
struct C_da9900_5;
struct C_da9900_4;
struct C_da9900_8;
struct C_da9900_3;
struct C_da9900;
struct C_da9900_1;
struct C_da9900_2;
struct C_da9900_7 {
    void sub_0d28640();
};
struct C_da9900_6 {
    void sub_0d28640();
};
struct C_da9900_5 {
    void sub_0d28640();
};
struct C_da9900_4 {
    void sub_0d28640();
};
struct C_da9900_8 {
};
struct C_da9900_3 {
};
struct C_da9900 {
    void f_da9900();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_da9900_3 m40;
    char _41[0x1f];
    C_da9900_2* m60;
    char _68[0x180];
    void* m1e8;
    char _1f0[0x8];
    C_da9900_4 m1f8;
    char _1f9[0x17];
    void* m210;
    char _218[0x8];
    C_da9900_5 m220;
    char _221[0x17];
    void* m238;
    char _240[0x8];
    C_da9900_6 m248;
    char _249[0x17];
    void* m260;
    char _268[0x8];
    C_da9900_7 m270;
    char _271[0x1f];
    C_da9900_8 m290;
    char _291[0x1f];
    C_da9900_1* m2b0;
    char _2b8[0x28];
    Owner* m2e0;
};
struct C_da9900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_da9900_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1c158;
void C_da9900::f_da9900() {
    m0 = &data_1c1c158;
    m8 = ((char*)&data_1c1c158 + 168);
    Owner* x0_1 = m2e0;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_da9900_1* x0_2p = m2b0;
    if ((void*)&m290 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    m260 = &data_1c1b3d0;
    m270.sub_0d28640();
    m238 = &data_1c1b3d0;
    m248.sub_0d28640();
    m210 = &data_1c1b3d0;
    m220.sub_0d28640();
    m1e8 = &data_1c1b3d0;
    m1f8.sub_0d28640();
    C_da9900_2* x0_7p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_7p) {
        if (x0_7p) {
            x0_7p->v5();
        }
    } else {
        x0_7p->v4();
    }
    void* x0_8 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_8) {
        m18 = x0_8;
        ::operator delete(x0_8);
        return;
    }
}
}

namespace at_daa0b0 {
struct Own;
struct C_daa0b0;
struct C_daa0b0_1;
struct C_daa0b0_2;
struct C_daa0b0_3;
struct C_daa0b0_4;
struct C_daa0b0_5;
struct C_daa0b0_6;
struct C_daa0b0_7;
struct C_daa0b0 {
    void f_daa0b0(C_daa0b0_7* x1);
    char _0[0x1e0];
    C_daa0b0_5* m1e0;
    char _1e8[0xe8];
    C_daa0b0_2* m2d0;
    void* m2d8;
    Owner* m2e0;
};
struct C_daa0b0_1 {
    void sub_0da8be0(void*);
    char _0[0x20];
    C_daa0b0_6* m20;
    char _28[0x8];
};
struct C_daa0b0_2 {
    char _0[0x30];
    C_daa0b0_3* m30;
    char _38[0x8];
    C_daa0b0_4* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_daa0b0_3 {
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
struct C_daa0b0_4 {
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
struct C_daa0b0_5 {
    char _0[0x17c0];
    unsigned char m17c0;
    char _17c1[0x3f];
    unsigned char m1800;
};
struct C_daa0b0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_daa0b0_7 {
    void sub_0d38e70();
    unsigned sub_0d3e1d0();
    void sub_0d58770(unsigned);
    char _0[0x1580];
    void* m1580;
    char _1588[0x240];
    void* m17c8;
    Owner* m17d0;
    char _17d8[0x28];
    unsigned char m1800;
    char _1801[0x38b];
    unsigned m1b8c;
};
void C_daa0b0::f_daa0b0(C_daa0b0_7* x1) {
    C_daa0b0_1 fr0;
    if ((x1->sub_0d3e1d0() & 255) == 2) {
        x1->m1b8c = x1->m1b8c | 2;
        [&]() INLINE noexcept { x1->sub_0d38e70(); }();
    }
    C_daa0b0_2* x22_1 = m2d0;
    if (x22_1 && x22_1->m91 != 0) {
        C_daa0b0_3* x0_8 = x22_1->m30;
        x22_1->m91 = 0;
        x0_8->v21(0);
        C_daa0b0_4* x8_12 = x22_1->m40;
        void* x21_1 = x22_1->m48;
        if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_12, (Owner*)x21_1))) {
            C_daa0b0_4* x0_9 = x22_1->m40;
            x0_9->v21(0);
        }
    }
    Owner* x0_3 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    C_daa0b0_5* x8_3 = m1e0;
    if (x8_3->m1800 != 0 && x8_3->m17c0 == 1) {
        x1->m1800 = 0;
        Owner* x0_7 = x1->m17d0;
        x1->m17c8 = nullptr;
        x1->m17d0 = nullptr;
        if (x0_7) {
            x0_7->__release_weak();
        }
    }
    void* x1_1 = x1->m1580;
    fr0.m20 = nullptr;
    fr0.sub_0da8be0(x1_1);
    C_daa0b0_6* x0_5p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    x1->m1b8c = x1->m1b8c & 0xffffffbf;
    x1->sub_0d58770(0);
}
}

namespace at_daad40 {
struct C_daad40_0 {
    char _0[0x1784];
    unsigned char m1784;
};
unsigned long f_daad40(void* x0, C_daad40_0* x1, unsigned p2) {
    unsigned x8_1 = p2 & 255;
    if (x8_1 == 26 || x8_1 == 12) {
        return (unsigned long)(x1->m1784 != 0);
    }
    return 1;
}
}

namespace at_daad70 {
struct C_daad70 {
    bool f_daad70();
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0x2dc];
    unsigned char m31a;
};
bool C_daad70::f_daad70() {
    if (m31a != 0) {
        goto Ldaad80;
    }
Ldaad78:;
    return 0;
Ldaad80:;
    switch (m3d) {
    case 0: case 1: case 4: goto s1_Ldaad80;
    case 2: case 3: goto s2_Ldaad80;
    default: goto Ldaad78;
    }
s1_Ldaad80:;
    return 1;
s2_Ldaad80:;
    return 0;
}
}

namespace at_daadf0 {
struct C_daadf0;
struct C_daadf0_2;
struct C_daadf0_1;
struct C_daadf0 {
    void f_daadf0();
    C_daadf0_1* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_daadf0_2 {
};
struct C_daadf0_1 {
    char _0[0xa8];
    C_daadf0_2 ma8;
};
extern C_daadf0_1 data_1c1b420;
void C_daadf0::f_daadf0() {
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    void* x0_1 = m10;
    if (x0_1) {
        m18 = x0_1;
        ::operator delete(x0_1);
    }
    ::operator delete(this);
}
}

namespace at_daae30 {
struct C_daae30;
struct C_daae30_1;
struct C_daae30_2;
struct C_daae30_3;
struct C_daae30_4;
struct C_daae30_5;
struct C_daae30_6;
struct C_daae30_7;
struct C_daae30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*);
    void f_daae30(C_daae30_3* x1) noexcept;
};
struct C_daae30_1 {
    void sub_0d57260(void*, void*, void*, float, float);
    char _0[0x8];
};
struct C_daae30_2 {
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
    virtual C_daae30_5* v33();
};
struct C_daae30_3 {
    void sub_0d343e0() noexcept;
    char _0[0x1568];
    C_daae30_6* m1568;
    char _1570[0x90];
    void* m1600;
    void* m1608;
    char _1610[0x8];
    void* m1618;
    void* m1620;
};
struct C_daae30_4 {
    float m0;
};
struct C_daae30_5 {
    C_daae30_7* m0;
};
struct C_daae30_6 {
    char _0[0x8];
    C_daae30_2* m8;
};
struct C_daae30_7 {
    char _0[0xd0];
    void* md0;
};
extern C_daae30_4 data_1cc6e88;
void C_daae30::f_daae30(C_daae30_3* x1) noexcept {
    C_daae30_1 fr8;
    auto v_2_ = x1->m1608;
    auto v_3_ = x1->m1600;
    auto v_4_ = x1->m1618;
    auto v_5_ = x1->m1620;
    if (v_2_ != v_3_ || (unsigned long)v_5_ != (unsigned long)v_4_) {
        v7(&x1->m1600, &x1->m1618);
        x1->sub_0d343e0();
    }
    float q8_1 = data_1cc6e88.m0;
    C_daae30_2* x0_2 = x1->m1568->m8;
    fr8.sub_0d57260(x1, (void*)(&nn::util::Vector3f::ConstantZero), ((char*)((unsigned long (*)())x0_2->v33()->m0->md0)() + 16), 0.0f, q8_1);
}
}

namespace at_dabb10 {
struct C_dabb10_0;
struct C_dabb10_1;
struct C_dabb10_2;
struct C_dabb10_3;
struct C_dabb10_4;
struct C_dabb10_5;
struct C_dabb10_6;
struct C_dabb10_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_dabb10_1 {
    char _0[0x8];
    C_dabb10_2* m8;
    char _10[0x68];
    C_dabb10_5* m78;
};
struct C_dabb10_2 {
    unsigned sub_0ded550() noexcept;
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_dabb10_6* m1d0;
};
struct C_dabb10_3 {
    char _0[0x20];
    unsigned m20;
};
struct C_dabb10_4 {
    char _0[0x1568];
    C_dabb10_1* m1568;
    char _1570[0x78];
    float m15e8;
    char _15ec[0x5a0];
    unsigned char m1b8c;
};
struct C_dabb10_5 {
    char _0[0x10];
    C_dabb10_3* m10;
};
struct C_dabb10_6 {
    C_dabb10_0* m0;
};
unsigned f_dabb10(unsigned p0, C_dabb10_4* x1) noexcept {
    unsigned x0_1;
    C_dabb10_0* x0_4;
    C_dabb10_0* x0_6;
    C_dabb10_1* x20_1;
    C_dabb10_2* x8_10;
    C_dabb10_2* x8_3;
    C_dabb10_3* x8_8;
    if (!((unsigned long)x1->m1b8c >> 0 & 1)) {
        goto Ldabb38;
    }
n1:;
    x0_1 = 0;
Ldabb2c:;
    return x0_1;
Ldabb38:;
    x20_1 = x1->m1568;
    if (x20_1->m8->sub_0ded550() != 0) {
        goto Ldabbd8;
    }
n2:;
    x8_3 = x20_1->m8;
    if ((int)x8_3->m1c8 < 1) {
        goto Ldabb78;
    }
n3:;
    x0_4 = x8_3->m1d0->m0;
    if (x0_4 && x0_4->v5() >> 0 & 1) {
        goto Ldabbc0;
    }
Ldabb78:;
    x8_8 = x20_1->m78->m10;
    if (x8_8 && x8_8->m20 != 0xffffffff) {
        goto Ldabbc0;
    }
Ldabb90:;
    x8_10 = x20_1->m8;
    if ((int)x8_10->m1c8 < 1) {
        goto Ldabbc0;
    }
n8:;
    x0_6 = x8_10->m1d0->m0;
    if (x0_6 && x0_6->v8(1) >> 0 & 1) {
        goto Ldabbd8;
    }
Ldabbc0:;
    x0_1 = x1->m15e8 >= 0.20000000298023224f;
    goto Ldabb2c;
Ldabbd8:;
    x0_1 = 1;
    goto Ldabb2c;
}
}

namespace at_dabe30 {
struct C_dabe30_3;
struct C_dabe30;
struct C_dabe30_1;
struct C_dabe30_4;
struct C_dabe30_2;
struct C_dabe30_3 {
    void sub_0d285d0();
};
struct C_dabe30 {
    void f_dabe30();
    C_dabe30_2* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_dabe30_3 m30;
    char _31[0x67];
    C_dabe30_1* m98;
};
struct C_dabe30_1 {
    virtual void v0();
    virtual void v1();
};
struct C_dabe30_4 {
};
struct C_dabe30_2 {
    char _0[0xa8];
    C_dabe30_4 ma8;
};
extern C_dabe30_2 data_1c1b420;
extern C_dabe30_2 data_1c1c470;
void C_dabe30::f_dabe30() {
    m0 = &data_1c1c470;
    m8 = &data_1c1c470.ma8;
    C_dabe30_1* x0_1 = m98;
    m98 = nullptr;
    if (x0_1) {
        x0_1->v1();
    }
    m30.sub_0d285d0();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_dad140 {
struct C_dad140_1;
struct C_dad140;
struct C_dad140_1 {
    void sub_0d28640();
};
struct C_dad140 {
    void f_dad140();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dad140_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1c5c0;
void C_dad140::f_dad140() {
    m0 = &data_1c1c5c0;
    m8 = ((char*)&data_1c1c5c0 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dad1e0 {
struct C_dad1e0;
struct C_dad1e0_1;
struct C_dad1e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*);
    void f_dad1e0(C_dad1e0_1* x1);
};
struct C_dad1e0_1 {
    void sub_0d343e0();
    char _0[0x1600];
    void* m1600;
    void* m1608;
    char _1610[0x8];
    void* m1618;
    void* m1620;
};
LOCAL void C_dad1e0::f_dad1e0(C_dad1e0_1* x1) {
    auto v_1_ = x1->m1608;
    auto v_2_ = x1->m1600;
    auto v_3_ = x1->m1618;
    auto v_4_ = x1->m1620;
    if (v_1_ != v_2_ || (unsigned long)v_4_ != (unsigned long)v_3_) {
        v7(&x1->m1600, &x1->m1618);
        x1->sub_0d343e0();
    }
}
}

namespace at_daeb90 {
struct C_daeb90;
struct C_daeb90_1;
struct C_daeb90_2;
struct C_daeb90 {
    void f_daeb90();
    char _0[0x130];
    C_daeb90_1* m130;
    char _138[0x138];
    void* m270;
    void* m278;
    char _280[0x20];
    float m2a0;
};
struct C_daeb90_1 {
    char _0[0x1568];
    C_daeb90_2* m1568;
};
struct C_daeb90_2 {
    void sub_0ded130(unsigned, unsigned, float);
    void sub_0ded260();
};
void C_daeb90::f_daeb90() {
    void* x9_1 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m278 = x9_1;
    m270 = *(void**)&nn::util::Vector3f::ConstantZero;
    m2a0 = 4.5f;
    m130->m1568->sub_0ded130(231, 0, 0.0f);
    m130->m1568->sub_0ded260();
}
}

namespace at_daf060 {
struct C_daf060_2;
struct C_daf060;
struct C_daf060_1;
struct C_daf060_2 {
    V4 sub_0d959e0(unsigned, unsigned);
    V4 m0;
};
struct C_daf060 {
    void f_daf060() noexcept;
    char _0[0x130];
    C_daf060_1* m130;
    char _138[0x138];
    C_daf060_2 m270;
};
struct C_daf060_1 {
    char _0[0x1b39];
    unsigned char m1b39;
};
void C_daf060::f_daf060() noexcept {
    V4 q0_1 = m270.sub_0d959e0(0, m130->m1b39);
    V4 q1_1 = m270.m0;
    m270.m0 = vMix(vMix(vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(vGet(q0_1, 0) * vGet(q1_1, 0)), 4, 1, 2, 3), vOne(vGet(q0_1, 1) * vGet(q1_1, 1)), 0, 4, 2, 3), vOne(vGet(q0_1, 2) * vGet(q1_1, 2)), 0, 1, 4, 3);
}
}

namespace at_daf960 {
struct C_daf960;
struct C_daf960_1;
struct C_daf960_4;
struct C_daf960_2;
struct C_daf960_3;
struct C_daf960_5;
struct C_daf960 {
    unsigned f_daf960(C_daf960_5* x1) noexcept;
    char _0[0x8];
    C_daf960_3* m8;
};
struct C_daf960_1 {
    unsigned sub_01274b0(V4) noexcept;
    char _0[0x5a];
    unsigned short m5a;
};
struct C_daf960_4 {
    char _0[0x10];
    V4 m10;
};
struct C_daf960_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_daf960_4 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_daf960_3 {
    char _0[0x274];
    float m274;
    char _278[0x36];
    unsigned char m2ae;
};
struct C_daf960_5 {
    char _0[0x80];
    C_daf960_2* m80;
    char _88[0x310];
    C_daf960_1* m398;
    Owner* m3a0;
    char _3a8[0x123c];
    float m15e4;
    char _15e8[0x551];
    unsigned char m1b39;
    char _1b3a[0x52];
    unsigned char m1b8c;
};
extern C_daf960_4 data_1cc6e10;
unsigned C_daf960::f_daf960(C_daf960_5* x1) noexcept {
    float s0_1;
    float s0_2;
    Owner* x19_1;
    unsigned x20_2;
    C_daf960_1* x21_1;
    C_daf960_2* x22_1;
    C_daf960_3* x23_1;
    unsigned x8_3;
    C_daf960_4* x8_8;
    unsigned x9_3;
    x23_1 = m8;
    x21_1 = x1->m398;
    x19_1 = x1->m3a0;
    if (!x19_1) {
        goto Ldaf99c;
    }
n1:;
    x19_1->__add_shared();
Ldaf99c:;
    x9_3 = x1->m1b39;
    x8_3 = x21_1->m5a;
    if (x9_3 == 0) {
        goto Ldaf9e8;
    }
n2:;
    if (x8_3 != 3) {
        goto Ldafa38;
    }
n3:;
    s0_1 = x1->m15e4;
    s0_2 = (s0_1 > 0.0f ? s0_1 : -s0_1);
Ldaf9c4:;
    if (!(s0_2 > 0.5f)) {
        goto Ldafa38;
    }
n4:;
    if (!(x23_1->m274 < 0.0f)) {
        goto Ldafa70;
    }
n5:;
    x20_2 = 1;
    if (x19_1) {
        goto Ldafa40;
    }
    goto Ldafa58;
Ldaf9e8:;
    if (x8_3 == 0 || (unsigned long)x1->m1b8c >> 2 & 1 && x23_1->m2ae == 0) {
        goto Ldafa38;
    }
Ldafa00:;
    x22_1 = x1->m80;
    if (!x22_1) {
        goto Ldafaac;
    }
n10:;
    if (x22_1->me0 != 0) {
        goto Ldafa84;
    }
Ldafa10:;
    x8_8 = &x22_1->mb0;
Ldafa14:;
    if (!(x21_1->sub_01274b0(x8_8->m10) >> 0 & 1) || x21_1->m5a != 3) {
        goto Ldafa38;
    }
n13:;
    s0_2 = x1->m15e4;
    goto Ldaf9c4;
Ldafa38:;
    x20_2 = 0;
    if (!x19_1) {
        goto Ldafa58;
    }
Ldafa40:;
    x19_1->__release_shared();
Ldafa58:;
    return x20_2;
Ldafa70:;
    x20_2 = x23_1->m2ae != 0;
    if (x19_1) {
        goto Ldafa40;
    }
    goto Ldafa58;
Ldafa84:;
    x22_1->sub_0fb63e0();
    goto Ldafa10;
Ldafaac:;
    x8_8 = &data_1cc6e10;
    goto Ldafa14;
}
}

namespace at_dafb50 {
struct C_dafb50;
struct C_dafb50_1;
struct C_dafb50 {
    unsigned long f_dafb50();
    char _0[0x8];
    C_dafb50_1* m8;
};
struct C_dafb50_1 {
    char _0[0x2ad];
    unsigned char m2ad;
};
unsigned long C_dafb50::f_dafb50() {
    return (unsigned long)(m8->m2ad != 0);
}
}

namespace at_dafcb0 {
struct C_dafcb0;
struct C_dafcb0_1;
struct C_dafcb0_2;
struct C_dafcb0 {
    unsigned f_dafcb0(C_dafcb0_1* x1);
    char _0[0x8];
    C_dafcb0_2* m8;
};
struct C_dafcb0_1 {
    char _0[0x1ad4];
    unsigned m1ad4;
};
struct C_dafcb0_2 {
    char _0[0x2b1];
    unsigned char m2b1;
};
unsigned C_dafcb0::f_dafcb0(C_dafcb0_1* x1) {
    if (m8->m2b1 != 0) {
        x1->m1ad4 = 2;
        return 1;
    }
    return 0;
}
}

namespace at_dafff0 {
struct C_dafff0_8;
struct C_dafff0_7;
struct C_dafff0_6;
struct C_dafff0_5;
struct C_dafff0_4;
struct C_dafff0_3;
struct C_dafff0;
struct C_dafff0_1;
struct C_dafff0_2;
struct C_dafff0_8 {
};
struct C_dafff0_7 {
    void sub_0d28640();
};
struct C_dafff0_6 {
    void sub_0d28640();
};
struct C_dafff0_5 {
    void sub_0d28640();
};
struct C_dafff0_4 {
    void sub_0d28640();
};
struct C_dafff0_3 {
};
struct C_dafff0 {
    void f_dafff0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dafff0_3 m40;
    char _41[0x1f];
    C_dafff0_2* m60;
    char _68[0xd0];
    void* m138;
    char _140[0x8];
    C_dafff0_4 m148;
    char _149[0x17];
    void* m160;
    char _168[0x8];
    C_dafff0_5 m170;
    char _171[0x17];
    void* m188;
    char _190[0x8];
    C_dafff0_6 m198;
    char _199[0x17];
    void* m1b0;
    char _1b8[0x8];
    C_dafff0_7 m1c0;
    char _1c1[0x1f];
    C_dafff0_8 m1e0;
    char _1e1[0x1f];
    C_dafff0_1* m200;
};
struct C_dafff0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_dafff0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1c6c8;
void C_dafff0::f_dafff0() {
    m0 = &data_1c1c6c8;
    m8 = ((char*)&data_1c1c6c8 + 168);
    void* x8_3 = &m1e0;
    C_dafff0_1* x0_1p = m200;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m1b0 = &data_1c1b3d0;
    m1c0.sub_0d28640();
    m188 = &data_1c1b3d0;
    m198.sub_0d28640();
    m160 = &data_1c1b3d0;
    m170.sub_0d28640();
    m138 = &data_1c1b3d0;
    m148.sub_0d28640();
    C_dafff0_2* x0_6p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    void* x0_7 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_7) {
        m18 = x0_7;
        ::operator delete(x0_7);
        return;
    }
}
}

}
// family 0x0da0460 _ZN3per9at_da04608C_da04608f_da0460Ev
// family 0x0da0510 _ZN3per9at_da05108C_da05108f_da0510EPNS0_10C_da0510_1E
// family 0x0da0530 _ZN3per9at_da05308C_da05308f_da0530EPNS0_10C_da0530_4E
// family 0x0da0720 _ZN3per9at_da07208C_da07208f_da0720EPNS0_10C_da0720_2E
// family 0x0da0910 _ZN3per9at_da09108C_da09108f_da0910Ev
// family 0x0da1730 _ZN3per9at_da17308C_da17308f_da1730EPNS0_10C_da1730_5E
// family 0x0da1910 _ZN3per9at_da19108C_da19108f_da1910Ev
// family 0x0da1c40 _ZN3per9at_da1c408C_da1c408f_da1c40Ev
// family 0x0da1e80 _ZN3per9at_da1e808C_da1e808f_da1e80Ev
// family 0x0da3670 _ZN3per9at_da36708C_da36708f_da3670Ev
// family 0x0da36a0 _ZN3per9at_da36a08C_da36a08f_da36a0EPvh
// family 0x0da36e0 _ZN3per9at_da36e08C_da36e08f_da36e0Ev
// family 0x0da3cb0 _ZN3per9at_da3cb08C_da3cb08f_da3cb0Ev
// family 0x0da3dd0 _ZN3per9at_da3dd08C_da3dd08f_da3dd0EPNS0_10C_da3dd0_2E
// family 0x0da4100 _ZN3per9at_da41008C_da41008f_da4100EPNS0_10C_da4100_5E
// family 0x0da5430 _ZN3per9at_da54308C_da54308f_da5430EPNS0_10C_da5430_1EPNS0_10C_da5430_2Ef
// family 0x0da5b90 _ZN3per9at_da5b908C_da5b908f_da5b90Ev
// family 0x0da8ab0 _ZN3per9at_da8ab08C_da8ab08f_da8ab0Ev
// family 0x0da8ac0 _ZN3per9at_da8ac08C_da8ac08f_da8ac0Ev
// family 0x0da8db0 _ZN3per9at_da8db08C_da8db08f_da8db0Ev
// family 0x0da9370 _ZN3per9at_da93708C_da93708f_da9370Ev
// family 0x0da9900 _ZN3per9at_da99008C_da99008f_da9900Ev
// family 0x0daa0b0 _ZN3per9at_daa0b08C_daa0b08f_daa0b0EPNS0_10C_daa0b0_7E
// family 0x0daad40 _ZN3per9at_daad408f_daad40EPvPNS0_10C_daad40_0Ej
// family 0x0daad70 _ZN3per9at_daad708C_daad708f_daad70Ev
// family 0x0daadf0 _ZN3per9at_daadf08C_daadf08f_daadf0Ev
// family 0x0daae30 _ZN3per9at_daae308C_daae308f_daae30EPNS0_10C_daae30_3E
// family 0x0dabb10 _ZN3per9at_dabb108f_dabb10EjPNS0_10C_dabb10_4E
// family 0x0dabe30 _ZN3per9at_dabe308C_dabe308f_dabe30Ev
// family 0x0dad140 _ZN3per9at_dad1408C_dad1408f_dad140Ev
// family 0x0dad1e0 _ZN3per9at_dad1e08C_dad1e08f_dad1e0EPNS0_10C_dad1e0_1E
// family 0x0daeb90 _ZN3per9at_daeb908C_daeb908f_daeb90Ev
// family 0x0daf060 _ZN3per9at_daf0608C_daf0608f_daf060Ev
// family 0x0daf960 _ZN3per9at_daf9608C_daf9608f_daf960EPNS0_10C_daf960_5E
// family 0x0dafb50 _ZN3per9at_dafb508C_dafb508f_dafb50Ev
// family 0x0dafcb0 _ZN3per9at_dafcb08C_dafcb08f_dafcb0EPNS0_10C_dafcb0_1E
// family 0x0dafff0 _ZN3per9at_dafff08C_dafff08f_dafff0Ev
