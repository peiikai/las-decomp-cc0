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
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_5600b0 {
struct C_5600b0_3;
struct C_5600b0;
struct C_5600b0_1;
struct C_5600b0_2;
struct C_5600b0_3 {
};
struct C_5600b0 {
    void f_5600b0() noexcept;
    char _0[0x1010];
    C_5600b0_3 m1010;
    char _1011[0x9f];
    void* m10b0;
    Owner* m10b8;
    void* m10c0;
    Owner* m10c8;
};
struct C_5600b0_1 {
    void sub_01769b0(void*, void*, void*);
    void sub_01771b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_5600b0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c0784;
extern char data_16dddf2;
void C_5600b0::f_5600b0() noexcept {
    C_5600b0_1 fr10;
    C_5600b0_2 fr0;
    fr0.m0 = &data_16dddf2;
    fr0.m8 = 18;
    fr10.sub_01769b0(this, &fr0, &m1010);
    void* x20_1 = &m10b0;
    void* x8_5 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x21_1 = m10b8;
    m10b0 = x8_5;
    m10b8 = x9_2;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr10.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr0.m0 = &data_16c0784;
    fr0.m8 = 17;
    fr10.sub_01771b0(this, &fr0, x20_1);
    void* x8_9 = fr10.m0;
    Owner* x9_3 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_2 = m10c8;
    m10c0 = x8_9;
    m10c8 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_5612c0 {
struct C_5612c0_8;
struct C_5612c0;
struct C_5612c0_1;
struct C_5612c0_2;
struct C_5612c0_3;
struct C_5612c0_9;
struct C_5612c0_4;
struct C_5612c0_5;
struct C_5612c0_6;
struct C_5612c0_7;
struct C_5612c0_8 {
};
struct C_5612c0 {
    void sub_05616c0(void*, void*);
    void f_5612c0(C_5612c0_7* x1);
    char _0[0x1060];
    C_5612c0_8 m1060;
    char _1061[0x5f];
    void* m10c0;
    Owner* m10c8;
    char _10d0[0x558];
    C_5612c0_4* m1628;
    Owner* m1630;
};
struct C_5612c0_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_5612c0_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_5612c0_6* m20;
    char _28[0x8];
};
struct C_5612c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_5612c0_3 {
    C_5612c0_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_5612c0_5* m20;
    char _28[0x8];
};
struct C_5612c0_9 {
};
struct C_5612c0_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_5612c0_9 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
    unsigned char mcf;
    unsigned char md0;
    unsigned char md1;
    unsigned char md2;
    unsigned char md3;
    unsigned char md4;
    unsigned char md5;
    unsigned char md6;
    unsigned char md7;
    unsigned char md8;
    unsigned char md9;
};
struct C_5612c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_5612c0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_5612c0_7 {
    Owner* m0;
    Owner* m8;
};
extern C_5612c0_4 data_16bf89c;
extern char data_16e4923;
extern char data_16f4578;
extern C_5612c0_4 data_1b983a8;
void C_5612c0::f_5612c0(C_5612c0_7* x1) {
    Owner* x11_4;
    C_5612c0_1 fr40;
    C_5612c0_2 fr30;
    C_5612c0_3 fr0;
    fr30.m0 = &data_16e4923;
    fr30.m8 = 19;
    [&]() INLINE noexcept { fr40.sub_0169080(this, &fr30, &data_16f4578); }();
    C_5612c0_4* x8_2 = fr40.m0;
    Owner* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    Owner* x21_1 = m1630;
    m1628 = x8_2;
    m1630 = x9_3;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr40.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    C_5612c0_4* x8_3 = m1628;
    x8_3->md1 = 4;
    x8_3->mca = x8_3->mca & 0xfffffff7;
    C_5612c0_4* x8_4 = m1628;
    x8_4->md6 = 5;
    x8_4->mca = x8_4->mca & 0xfffffeff;
    C_5612c0_4* x8_5 = m1628;
    x8_5->md4 = 6;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_5612c0_4* x8_6 = m1628;
    x8_6->md9 = 7;
    x8_6->mca = x8_6->mca & 0xfffff7ff;
    C_5612c0_4* x8_7 = m1628;
    x8_7->md5 = 8;
    x8_7->mca = x8_7->mca & 0xffffff7f;
    C_5612c0_4* x8_8 = m1628;
    x8_8->md0 = 9;
    x8_8->mca = x8_8->mca & 0xfffffffb;
    C_5612c0_4* x8_9 = m1628;
    x8_9->md7 = 10;
    x8_9->mca = x8_9->mca & 0xfffffdff;
    C_5612c0_4* x8_10 = m1628;
    x8_10->md2 = 11;
    x8_10->mca = x8_10->mca & 0xffffffef;
    C_5612c0_4* x8_11 = m1628;
    x8_11->md3 = 12;
    x8_11->mca = x8_11->mca & 0xffffffdf;
    C_5612c0_4* x8_12 = m1628;
    x8_12->mcf = 13;
    x8_12->mca = x8_12->mca & 0xfffffffd;
    C_5612c0_4* x8_13 = m1628;
    x8_13->md8 = 14;
    x8_13->mca = x8_13->mca & 0xfffffbff;
    C_5612c0_4* x8_14 = m1628;
    x8_14->mca = x8_14->mca | 8;
    C_5612c0_4* x8_15 = m1628;
    x8_15->mca = x8_15->mca | 32;
    C_5612c0_4* x8_16 = m1628;
    x8_16->mca = x8_16->mca | 128;
    C_5612c0_4* x8_17 = m1628;
    x8_17->mca = x8_17->mca | 512;
    C_5612c0_4* x8_18 = m1628;
    x8_18->mca = x8_18->mca | 1024;
    C_5612c0_4* x8_19 = m1628;
    Owner* x9_47 = x1->m0;
    Owner* x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b983a8;
    fr0.m8 = x9_47;
    fr0.m10 = x20_2;
    if (x20_2) {
        x20_2->__add_weak();
        x11_4 = fr0.m10;
    } else {
        x11_4 = nullptr;
    }
    fr0.m20 = (C_5612c0_5*)&fr0;
    fr40.m20 = (C_5612c0_6*)&fr40;
    fr40.m0 = &data_1b983a8;
    fr40.m8 = x9_47;
    fr40.m10 = x11_4;
    if (x11_4) {
        x11_4->__add_weak();
    }
    fr40.sub_0169730(&x8_19->m80);
    C_5612c0_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_5612c0_5* x0_4p = fr0.m20;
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
    C_5612c0_4* x8_25 = m1628;
    void* x10_6 = m10c0;
    Owner* x9_49 = m10c8;
    if (x9_49) {
        x9_49->__add_shared();
    }
    Owner* x20_3 = x8_25->m60;
    x8_25->m58 = x10_6;
    x8_25->m60 = x9_49;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr40.m0 = &data_16bf89c;
    fr40.m8 = (Owner*)6;
    [&]() INLINE noexcept { sub_05616c0(&fr40, &m1060); }();
}
}

namespace at_5626c0 {
struct C_5626c0_3;
struct C_5626c0;
struct C_5626c0_1;
struct C_5626c0_2;
struct C_5626c0_3 {
    void sub_055e380(unsigned);
};
struct C_5626c0 {
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_5626c0();
    char _0[0x10d0];
    C_5626c0_1* m10d0;
    char _10d8[0x8];
    C_5626c0_2* m10e0;
    char _10e8[0x3b8];
    C_5626c0_3 m14a0;
    char _14a1[0xc];
    unsigned char m14ad;
};
struct C_5626c0_1 {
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
struct C_5626c0_2 {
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
void C_5626c0::f_5626c0() {
    if (m14ad != 0) {
        m14a0.sub_055e380(0);
    }
    if (!(sub_0562ed0(1) >> 0 & 1)) {
        sub_0562f10(1, 0.0f);
    }
    m10d0->v21(0);
    m10e0->v21(0);
}
}

namespace at_562750 {
struct C_562750_3;
struct C_562750;
struct C_562750_1;
struct C_562750_2;
struct C_562750_3 {
    void sub_055e380(unsigned);
};
struct C_562750 {
    float sub_0562d70();
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_562750();
    char _0[0x10d0];
    C_562750_1* m10d0;
    char _10d8[0x8];
    C_562750_2* m10e0;
    char _10e8[0x3b8];
    C_562750_3 m14a0;
    char _14a1[0xc];
    unsigned char m14ad;
};
struct C_562750_1 {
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
struct C_562750_2 {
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
void C_562750::f_562750() {
    if (m14ad != 2) {
        m14a0.sub_055e380(2);
    }
    unsigned x20_1 = (sub_0562d70() >= -2.0f ? 2 : 1);
    if (!(sub_0562ed0(x20_1) >> 0 & 1)) {
        sub_0562f10(x20_1, 0.20000000298023224f);
    }
    C_562750_1* x0_6 = m10d0;
    x0_6->v21(1);
    m10e0->v21(1);
}
}

namespace at_5627f0 {
struct C_5627f0 {
    float sub_0562d70();
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_5627f0();
};
void C_5627f0::f_5627f0() {
    if (!(sub_0562ed0(1) >> 0 & 1) || !(sub_0562d70() >= -2.0f)) {
        return;
    }
    sub_0562f10(2, 0.20000000298023224f);
}
}

namespace at_562850 {
struct C_562850_1;
struct C_562850;
struct C_562850_1 {
    void sub_055e380(unsigned);
};
struct C_562850 {
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_562850();
    char _0[0x14a0];
    C_562850_1 m14a0;
    char _14a1[0xc];
    unsigned char m14ad;
};
void C_562850::f_562850() {
    if (m14ad != 1) {
        m14a0.sub_055e380(1);
    }
    if (sub_0562ed0(3) >> 0 & 1) {
        return;
    }
    sub_0562f10(3, 0.20000000298023224f);
}
}

namespace at_5628d0 {
struct C_5628d0_1;
struct C_5628d0;
struct C_5628d0_1 {
    void sub_055e380(unsigned);
};
struct C_5628d0 {
    float sub_0562d70();
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_5628d0();
    char _0[0x14a0];
    C_5628d0_1 m14a0;
    char _14a1[0xc];
    unsigned char m14ad;
};
void C_5628d0::f_5628d0() {
    if (m14ad != 3) {
        m14a0.sub_055e380(3);
    }
    unsigned x20_1 = !(sub_0562d70() >= -2.0f);
    if (sub_0562ed0(x20_1) >> 0 & 1) {
        return;
    }
    sub_0562f10(x20_1, 0.20000000298023224f);
}
}

namespace at_562950 {
struct C_562950 {
    float sub_0562d70();
    unsigned sub_0562ed0(unsigned);
    void sub_0562f10(unsigned, float);
    void f_562950();
};
void C_562950::f_562950() {
    if (!(sub_0562ed0(0) >> 0 & 1) || sub_0562d70() >= -2.0f) {
        return;
    }
    sub_0562f10(1, 0.20000000298023224f);
}
}

namespace at_5629b0 {
struct C_5629b0 {
    void f_5629b0(unsigned char p1);
    char _0[0x1610];
    unsigned long m1610;
    char _1618[0x20];
    unsigned long m1638;
};
void C_5629b0::f_5629b0(unsigned char p1) {
    m1638 = 0x3f19999a3f19999aul;
    if (p1 != 4) {
        m1610 = 0xb400003bb60b61ul;
    }
}
}

namespace at_562bb0 {
struct C_562bb0 {
    void f_562bb0(unsigned char p1);
    char _0[0x1610];
    unsigned long m1610;
    char _1618[0x20];
    unsigned long m1638;
};
void C_562bb0::f_562bb0(unsigned char p1) {
    m1638 = 0x3f8000003f800000ul;
    if (p1 != 4) {
        m1610 = 0x7800003c088889ul;
    }
}
}

namespace at_562c20 {
struct C_562c20 {
    void f_562c20(unsigned p1);
    char _0[0x1610];
    unsigned long m1610;
};
void C_562c20::f_562c20(unsigned p1) {
    if ((p1 & 255) != 4) {
        m1610 = 0x3c00003c888889ul;
    }
}
}

namespace at_562c40 {
struct C_562c40 {
    unsigned sub_0562cf0();
    void f_562c40();
    char _0[0x10fd];
    unsigned char m10fd;
    char _10fe[0x392];
    unsigned char m1490;
};
void C_562c40::f_562c40() {
    if (!(sub_0562cf0() >> 0 & 1) && m10fd == 1) {
        m1490 = 2;
    }
}
}

namespace at_562ca0 {
struct C_562ca0 {
    unsigned sub_0562cf0();
    void f_562ca0();
    char _0[0x10fd];
    unsigned char m10fd;
    char _10fe[0x392];
    unsigned char m1490;
};
void C_562ca0::f_562ca0() {
    if (!(sub_0562cf0() >> 0 & 1) && m10fd == 3) {
        m1490 = 0;
    }
}
}

namespace at_562cf0 {
struct C_562cf0_0;
struct C_562cf0_1;
struct C_562cf0_0 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
struct C_562cf0_1 {
    char _0[0xff0];
    C_562cf0_0* mff0;
    char _ff8[0x61c];
    short m1614;
    short m1616;
};
V4 sub_0562d70(unsigned) noexcept;
void sub_0562df0(void*, float) noexcept;
unsigned f_562cf0(C_562cf0_1* x0) noexcept {
    unsigned x0_1;
    unsigned x8_1 = (unsigned)x0->m1614;
    if ((int)x8_1 >= (int)x0->m1616) {
        x0_1 = 0;
    } else {
        x0->m1614 = x8_1 + 1;
        V4 q0_1 = sub_0562d70((unsigned)(unsigned long)x0);
        C_562cf0_0* x0_2 = x0->mff0;
        x0_2->m80 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), q0_1, 0, 4, 2, 3);
        x0_2->sub_0fb6b70();
        sub_0562df0(x0, vGet(q0_1, 0));
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_562df0 {
struct C_562df0 {
    void f_562df0(float s0);
    char _0[0x1638];
    float m1638;
    unsigned m163c;
};
void C_562df0::f_562df0(float s0) {
    float s0_2;
    float s1_5;
    unsigned x8_7;
    if (s0 >= -0.4350000023841858f) {
        goto L562e58;
    }
n1:;
    if (s0 <= -0.8349999785423279f) {
        goto L562ea8;
    }
n2:;
    s1_5 = (s0 + 0.8349999785423279f) / 0.3999999761581421f;
    m1638 = s1_5 + (1.0f - s1_5) * 0.6000000238418579f;
    if (!(s0 >= 0.0f)) {
        goto L562e68;
    }
L562e4c:;
    m163c = 1065353216;
    return;
L562e58:;
    x8_7 = 1065353216;
L562e5c:;
    *(unsigned*)&m1638 = x8_7;
    if (s0 >= 0.0f) {
        goto L562e4c;
    }
L562e68:;
    if (s0 <= -0.4000000059604645f) {
        goto L562eb4;
    }
n5:;
    s0_2 = (s0 + 0.4000000059604645f) / 0.4000000059604645f;
    *(float*)&m163c = s0_2 + (1.0f - s0_2) * 0.6000000238418579f;
    return;
L562ea8:;
    x8_7 = 1058642330;
    goto L562e5c;
L562eb4:;
    m163c = 1058642330;
}
}

namespace at_562ed0 {
struct C_562ed0_0;
struct C_562ed0_1;
struct C_562ed0_0 {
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
    virtual bool v19(void*);
};
struct C_562ed0_1 {
    char _0[0x1060];
    C_562ed0_0* m1060;
};
bool f_562ed0(C_562ed0_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 4208);
    if (x1_1) {
        C_562ed0_0* x0_1 = x0->m1060;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_563d30 {
struct C_563d30;
struct C_563d30_1;
struct C_563d30_2;
struct C_563d30 {
    void f_563d30(void* x1) noexcept;
    char _0[0x1640];
    unsigned char m1640;
};
struct C_563d30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_563d30_2 {
    void sub_003ed00(void*);
    void* m0;
    C_563d30_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_563d30::f_563d30(void* x1) noexcept {
    C_563d30_1* x20_1;
    void* x21_1;
    C_563d30_2 fr0;
    fr0.sub_003ed00(x1);
    x21_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L563d90;
    }
L563d70:;
    if (!x21_1) {
        goto L563d7c;
    }
L563d74:;
    m1640 = 0;
L563d7c:;
    return;
L563d90:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L563d74;
    }
    goto L563d7c;
}
}

namespace at_563fd0 {
struct C_563fd0;
struct C_563fd0_1;
struct C_563fd0_2;
struct C_563fd0 {
    void f_563fd0(void* x1) noexcept;
    char _0[0x1640];
    unsigned char m1640;
};
struct C_563fd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_563fd0_2 {
    void sub_003ed00(void*);
    void* m0;
    C_563fd0_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_563fd0::f_563fd0(void* x1) noexcept {
    C_563fd0_1* x20_1;
    void* x21_1;
    C_563fd0_2 fr0;
    fr0.sub_003ed00(x1);
    x21_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L564034;
    }
L564010:;
    if (!x21_1) {
        goto L564020;
    }
L564014:;
    m1640 = 1;
L564020:;
    return;
L564034:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L564014;
    }
    goto L564020;
}
}

namespace at_5641f0 {
struct C_5641f0_0;
struct C_5641f0_1;
struct C_5641f0_0 {
    char _0[0x1638];
    float m1638;
};
struct C_5641f0_1 {
    C_5641f0_0* m0;
    Owner* m8;
};
void sub_055b420(void*);
void sub_05642b0(void*, V4);
LOCAL void f_5641f0(C_5641f0_1* x0, void* x1) {
    Owner* x19_1;
    C_5641f0_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_05642b0(x1, vOne(x21_2->m1638));
    }
    sub_055b420(x19_1);
}
}

namespace at_564450 {
struct C_564450_0;
struct C_564450_1;
struct C_564450_0 {
    char _0[0x163c];
    float m163c;
};
struct C_564450_1 {
    C_564450_0* m0;
    Owner* m8;
};
void sub_055b420(void*);
void sub_05642b0(void*, V4);
LOCAL void f_564450(C_564450_1* x0, void* x1) {
    Owner* x19_1;
    C_564450_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_05642b0(x1, vOne(x21_2->m163c));
    }
    sub_055b420(x19_1);
}
}

namespace at_569680 {
struct C_569680_4;
struct C_569680_3;
struct C_569680;
struct C_569680_1;
struct C_569680_2;
struct C_569680_4 {
    void sub_0569840(unsigned);
};
struct C_569680_3 {
};
struct C_569680 {
    void f_569680();
    char _0[0x80];
    C_569680_1* m80;
    char _88[0x1d8];
    C_569680_3 m260;
    char _261[0xf];
    V4 m270;
    char _280[0xd70];
    C_569680_4 mff0;
    char _ff1[0x39f];
    C_569680_2* m1390;
    char _1398[0x68];
    void* m1400;
    char _1408[0x4];
    unsigned m140c;
    unsigned m1410;
    char _1414[0xd];
    unsigned char m1421;
    char _1422[0x2];
    unsigned m1424;
    unsigned m1428;
    unsigned char m142c;
    char _142d[0x3];
    unsigned m1430;
    unsigned char m1434;
};
struct C_569680_1 {
    void sub_0fb68e0(void*);
};
struct C_569680_2 {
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
float lib_atan2f(float, float) __asm__("atan2f");
void C_569680::f_569680() {
    C_569680_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1400 = nullptr;
    m1424 = 0;
    m1428 = 0;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, m270);
    unsigned long x8_15 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    C_569680_2* x0_2 = m1390;
    m140c = (unsigned)x8_15;
    m1410 = (unsigned)x8_15;
    x0_2->v24();
    m1421 = 2;
    m142c = 0;
    m1430 = 0;
    m1434 = 0;
    mff0.sub_0569840(0);
}
}

namespace at_569dc0 {
struct C_569dc0_6;
struct C_569dc0_7;
struct C_569dc0;
struct C_569dc0_1;
struct C_569dc0_2;
struct C_569dc0_3;
struct C_569dc0_4;
struct C_569dc0_5;
struct C_569dc0_6 {
    void sub_0569840(unsigned);
    void sub_0569f40();
};
struct C_569dc0_7 {
    void sub_07c5b80(void*);
};
struct C_569dc0 {
    void sub_0569f90();
    void f_569dc0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_569dc0_4* m80;
    char _88[0xf68];
    C_569dc0_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x362];
    void* m1360;
    char _1368[0x28];
    C_569dc0_3* m1390;
    char _1398[0x48];
    C_569dc0_7 m13e0;
    char _13e1[0xf];
    V4 m13f0;
    char _1400[0xc];
    unsigned m140c;
    char _1410[0x20];
    float m1430;
    unsigned char m1434;
};
struct C_569dc0_1 {
    V4 m0;
};
struct C_569dc0_2 {
    V4 m0;
};
struct C_569dc0_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_569dc0_4 {
    void sub_0fb73c0(void*);
};
struct C_569dc0_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_569dc0_5 data_1cc6e88;
void C_569dc0::f_569dc0() {
    C_569dc0_1 fr10;
    C_569dc0_2 fr0;
    C_569dc0_3* x0_1 = m1390;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0569840(x0_2);
        }
    }
    mff0.sub_0569f40();
    sub_0569f90();
    if (!(m40 >> 31 & 1)) {
        m13e0.sub_07c5b80(&m1390);
        V4 q0_2 = vAdd(m13f0, m1390->mb0);
        float s1_2 = data_1cc6e88.m0;
        fr10.m0 = q0_2;
        put<26, unsigned long, float, float>(&fr0, m1360, (unsigned long)&fr10, 0.0f, s1_2);
        fr0.m0 = sub_07c58a0(m140c);
        C_569dc0_4* x0_9 = m80;
        if (x0_9) {
            x0_9->sub_0fb73c0(&fr0);
        }
    }
    if (m1434 != 0) {
        float s0_6 = m1430 - data_1cc6e88.m0;
        m1430 = (s0_6 < 0.0f ? 0.0f : s0_6);
    }
}
}

namespace at_56a390 {
struct C_56a390;
struct C_56a390_1;
struct C_56a390_2;
struct C_56a390_3;
struct C_56a390 {
    void sub_056e0d0(unsigned);
    void f_56a390();
    char _0[0x270];
    V4 m270;
    char _280[0x10e0];
    C_56a390_1* m1360;
    char _1368[0x8];
    C_56a390_2* m1370;
    char _1378[0x8];
    C_56a390_3* m1380;
    char _1388[0x88];
    unsigned m1410;
    unsigned m1414;
    float m1418;
    char _141c[0xc];
    unsigned m1428;
    unsigned char m142c;
};
struct C_56a390_1 {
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
    char _44[0x180];
    unsigned char m1c4;
};
struct C_56a390_2 {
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
struct C_56a390_3 {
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
float lib_atan2f(float, float) __asm__("atan2f");
void C_56a390::f_56a390() {
    C_56a390_1* x0_1 = m1360;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_56a390_2* x0_2 = m1370;
    x0_2->v21(1);
    C_56a390_3* x0_3 = m1380;
    bool x8_7 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 | 1;
    if (x8_7 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
    m1360->m1c4 = 1;
    m1428 = 0;
    m1414 = 95443712;
    m1418 = 0.3f;
    V4 q6_1 = *(V4*)&nn::util::Vector3f::ConstantUnitZ;
    V4 q1_1 = m270;
    V4 q0_12 = vRotate(q6_1, q1_1);
    m1410 = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    sub_056e0d0(0);
    m142c = 0;
}
}

namespace at_56a5e0 {
struct C_56a5e0_2;
struct C_56a5e0;
struct C_56a5e0_1;
struct C_56a5e0_3;
struct C_56a5e0_2 {
    void sub_0569840(unsigned);
};
struct C_56a5e0 {
    bool sub_056dfb0();
    void f_56a5e0();
    char _0[0xff0];
    C_56a5e0_2 mff0;
    char _ff1[0x39f];
    C_56a5e0_1* m1390;
};
struct C_56a5e0_1 {
    char _0[0x160];
    C_56a5e0_3* m160;
    char _168[0x120];
    float m288;
    char _28c[0x4];
    float m290;
};
struct C_56a5e0_3 {
    char _0[0x4];
    float m4;
};
void C_56a5e0::f_56a5e0() {
    if (sub_056dfb0()) {
        C_56a5e0_1* x8_1 = m1390;
        float s0_1 = x8_1->m160->m4;
        auto v_5_ = x8_1->m290;
        float s0_2 = s0_1 * s0_1;
        if (v_5_ <= s0_2 || !(x8_1->m288 > s0_2)) {
            mff0.sub_0569840(1);
            return;
        }
        return;
    }
}
}

namespace at_56a640 {
struct C_56a640 {
    void sub_056e0d0(unsigned);
    void f_56a640();
    char _0[0x1430];
    float m1430;
    unsigned char m1434;
};
void C_56a640::f_56a640() {
    sub_056e0d0(1);
    m1430 = 1.0f;
    m1434 = 1;
}
}

namespace at_56c810 {
struct C_56c810;
struct C_56c810_1;
struct C_56c810_2;
struct C_56c810 {
    void f_56c810(void* x1, void* x2);
    C_56c810_1* m0;
    Owner* m8;
};
struct C_56c810_1 {
    void sub_05673a0(void*, void*, unsigned);
    char _0[0x1424];
    float m1424;
};
struct C_56c810_2 {
    void sub_0565aa0() noexcept;
};
LOCAL void C_56c810::f_56c810(void* x1, void* x2) {
    Owner* x0_1;
    C_56c810_1* x0_3;
    C_56c810_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_56c810_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0565aa0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        x0_3->m1424 = x0_3->m1424 * 0.5f;
        cw.on = true;
        x0_3->sub_05673a0(x1, x2, 0);
        cw.on = false;
    }
    x19_1->sub_0565aa0();
}
}

namespace at_56d0f0 {
struct C_56d0f0_0;
struct C_56d0f0_1;
struct C_56d0f0_2;
struct C_56d0f0_0 {
    char _0[0x1424];
    float m1424;
};
struct C_56d0f0_1 {
    C_56d0f0_0* m0;
    Owner* m8;
};
struct C_56d0f0_2 {
    float m0;
};
void sub_0565aa0(void*) noexcept;
unsigned sub_0566cd0(void*, void*);
extern C_56d0f0_2 data_16b0008;
unsigned f_56d0f0(C_56d0f0_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x0_4;
    Owner* x19_1;
    C_56d0f0_0* x20_2;
    auto cw_ = [&]() INLINE {
        sub_0565aa0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x0->m8;
    if (!x0_1) {
        goto L56d150;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L56d154;
    }
n2:;
    x20_2 = x0->m0;
    if (!x20_2) {
        goto L56d158;
    }
n3:;
    cw.on = true;
    x0_4 = sub_0566cd0(x20_2, x1);
    cw.on = false;
    if (!(x0_4 >> 0 & 1)) {
        goto L56d154;
    }
n4:;
    x20_2->m1424 = x20_2->m1424 * data_16b0008.m0;
    x20_2 = (C_56d0f0_0*)1;
    goto L56d158;
L56d150:;
    x19_1 = nullptr;
L56d154:;
    x20_2 = nullptr;
L56d158:;
    sub_0565aa0(x19_1);
    return (unsigned)(unsigned long)x20_2;
}
}

namespace at_56dfb0 {
struct C_56dfb0;
struct C_56dfb0_1;
struct C_56dfb0_3;
struct C_56dfb0_2;
struct C_56dfb0 {
    unsigned f_56dfb0() noexcept;
    char _0[0x80];
    C_56dfb0_2* m80;
    char _88[0x1308];
    C_56dfb0_1* m1390;
    char _1398[0x74];
    unsigned m140c;
};
struct C_56dfb0_1 {
    unsigned sub_00ef8d0(void*, unsigned, unsigned, float) noexcept;
};
struct C_56dfb0_3 {
};
struct C_56dfb0_2 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_56dfb0_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
unsigned C_56dfb0::f_56dfb0() noexcept {
    C_56dfb0_1* x19_1;
    void* x1_1;
    C_56dfb0_2* x21_1;
    x19_1 = m1390;
    x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    return (x19_1->sub_00ef8d0(x1_1, m140c, 0x80000000, 10.0f) & 255) == 1;
}
}

namespace at_56e030 {
struct C_56e030;
struct C_56e030_1;
struct C_56e030_2;
struct C_56e030_3;
struct C_56e030_4;
struct C_56e030 {
    void f_56e030(C_56e030_4* x1) noexcept;
    char _0[0x80];
    C_56e030_3* m80;
    char _88[0x1384];
    unsigned m140c;
    unsigned m1410;
};
struct C_56e030_1 {
    V4 m0;
};
struct C_56e030_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_56e030_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_56e030_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_56e030_4 {
    V4 m0;
};
extern C_56e030_1 data_1cc6e10;
void C_56e030::f_56e030(C_56e030_4* x1) noexcept {
    C_56e030_1* x8_2;
    unsigned x8_3;
    C_56e030_3* x21_1 = m80;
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
        C_56e030_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m140c;
    }
    m1410 = x8_3;
}
}

}
// family 0x05600b0 _ZN3per9at_5600b08C_5600b08f_5600b0Ev
// family 0x05612c0 _ZN3per9at_5612c08C_5612c08f_5612c0EPNS0_10C_5612c0_7E
// family 0x05626c0 _ZN3per9at_5626c08C_5626c08f_5626c0Ev
// family 0x0562750 _ZN3per9at_5627508C_5627508f_562750Ev
// family 0x05627f0 _ZN3per9at_5627f08C_5627f08f_5627f0Ev
// family 0x0562850 _ZN3per9at_5628508C_5628508f_562850Ev
// family 0x05628d0 _ZN3per9at_5628d08C_5628d08f_5628d0Ev
// family 0x0562950 _ZN3per9at_5629508C_5629508f_562950Ev
// family 0x05629b0 _ZN3per9at_5629b08C_5629b08f_5629b0Eh
// family 0x0562bb0 _ZN3per9at_562bb08C_562bb08f_562bb0Eh
// family 0x0562c20 _ZN3per9at_562c208C_562c208f_562c20Ej
// family 0x0562c40 _ZN3per9at_562c408C_562c408f_562c40Ev
// family 0x0562ca0 _ZN3per9at_562ca08C_562ca08f_562ca0Ev
// family 0x0562cf0 _ZN3per9at_562cf08f_562cf0EPNS0_10C_562cf0_1E
// family 0x0562df0 _ZN3per9at_562df08C_562df08f_562df0Ef
// family 0x0562ed0 _ZN3per9at_562ed08f_562ed0EPNS0_10C_562ed0_1Eh
// family 0x0563d30 _ZN3per9at_563d308C_563d308f_563d30EPv
// family 0x0563fd0 _ZN3per9at_563fd08C_563fd08f_563fd0EPv
// family 0x05641f0 _ZN3per9at_5641f08f_5641f0EPNS0_10C_5641f0_1EPv
// family 0x0564450 _ZN3per9at_5644508f_564450EPNS0_10C_564450_1EPv
// family 0x0569680 _ZN3per9at_5696808C_5696808f_569680Ev
// family 0x0569dc0 _ZN3per9at_569dc08C_569dc08f_569dc0Ev
// family 0x056a390 _ZN3per9at_56a3908C_56a3908f_56a390Ev
// family 0x056a5e0 _ZN3per9at_56a5e08C_56a5e08f_56a5e0Ev
// family 0x056a640 _ZN3per9at_56a6408C_56a6408f_56a640Ev
// family 0x056c810 _ZN3per9at_56c8108C_56c8108f_56c810EPvS2_
// family 0x056d0f0 _ZN3per9at_56d0f08f_56d0f0EPNS0_10C_56d0f0_1EPv
// family 0x056dfb0 _ZN3per9at_56dfb08C_56dfb08f_56dfb0Ev
// family 0x056e030 _ZN3per9at_56e0308C_56e0308f_56e030EPNS0_10C_56e030_4E
