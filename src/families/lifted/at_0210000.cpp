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
#include "actor/steps.h"

namespace per {
namespace at_211450 {
struct C_211450_5;
struct C_211450_2;
struct C_211450;
struct C_211450_1;
struct C_211450_3;
struct C_211450_4;
struct C_211450_5 {
    void sub_020df90();
};
struct C_211450_2 {
};
struct C_211450 {
    void sub_020e0b0();
    void f_211450();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_211450_2 m1000;
    char _1001[0x1f];
    C_211450_1* m1020;
    char _1028[0x650];
    C_211450_3* m1678;
    char _1680[0x8];
    Owner* m1688;
    char _1690[0x8];
    Owner* m1698;
    char _16a0[0x8];
    Owner* m16a8;
    char _16b0[0x8];
    Owner* m16b8;
    char _16c0[0x8];
    Owner* m16c8;
    char _16d0[0x8];
    Owner* m16d8;
    char _16e0[0x8];
    Owner* m16e8;
    char _16f0[0x8];
    Owner* m16f8;
    char _1700[0x8];
    Owner* m1708;
    char _1710[0x8];
    Owner* m1718;
    char _1720[0x8];
    Owner* m1728;
    char _1730[0x8];
    Owner* m1738;
    char _1740[0x8];
    Owner* m1748;
    char _1750[0x8];
    Owner* m1758;
    char _1760[0x8];
    Owner* m1768;
    char _1770[0x8];
    Owner* m1778;
    char _1780[0x8];
    Owner* m1788;
    char _1790[0x8];
    Owner* m1798;
    char _17a0[0x8];
    Owner* m17a8;
    char _17b0[0x8];
    Owner* m17b8;
    char _17c0[0x8];
    Owner* m17c8;
    char _17d0[0x8];
    Owner* m17d8;
    char _17e0[0x8];
    Owner* m17e8;
    char _17f0[0x8];
    Owner* m17f8;
    char _1800[0x8];
    C_211450_4* m1808;
    C_211450_5 m1810;
    char _1811[0x57];
    Owner* m1868;
    char _1870[0x8];
    Owner* m1878;
    char _1880[0x8];
    Owner* m1888;
};
struct C_211450_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_211450_3 {
    void sub_020e050();
};
struct C_211450_4 {
    void sub_020dff0();
};
extern char data_1b52ef0;
extern char data_1b6a780;
void C_211450::f_211450() {
    Owner* x20_1 = m1888;
    m0 = &data_1b6a780;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1878;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1868;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m1810.sub_020df90();
    m1808->sub_020dff0();
    Owner* x20_4 = m17f8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m17e8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m17d8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m17c8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m17b8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m17a8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1798;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1788;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1778;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1768;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m1758;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m1748;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m1738;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m1728;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m1718;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m1708;
    if (x20_19) {
        x20_19->__release_shared();
    }
    Owner* x20_20 = m16f8;
    if (x20_20) {
        x20_20->__release_shared();
    }
    Owner* x20_21 = m16e8;
    if (x20_21) {
        x20_21->__release_shared();
    }
    Owner* x20_22 = m16d8;
    if (x20_22) {
        x20_22->__release_shared();
    }
    Owner* x20_23 = m16c8;
    if (x20_23) {
        x20_23->__release_shared();
    }
    Owner* x20_24 = m16b8;
    if (x20_24) {
        x20_24->__release_shared();
    }
    Owner* x20_25 = m16a8;
    if (x20_25) {
        x20_25->__release_shared();
    }
    Owner* x20_26 = m1698;
    if (x20_26) {
        x20_26->__release_shared();
    }
    Owner* x20_27 = m1688;
    if (x20_27) {
        x20_27->__release_shared();
    }
    m1678->sub_020e050();
    C_211450_1* x0_4p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    sub_020e0b0();
}
}

namespace at_211bd0 {
struct C_211bd0;
struct C_211bd0_1;
struct C_211bd0_2;
struct C_211bd0_3;
struct C_211bd0_4;
struct C_211bd0 {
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
    void sub_0214350();
    void sub_02146c0();
    void sub_0214b40();
    void sub_02160a0();
    void sub_0216460(void*);
    void sub_0216df0(void*);
    void sub_02173f0();
    void sub_0217760(void*);
    void sub_0218000();
    void sub_0218470();
    void sub_0fac040();
    void f_211bd0();
    char _8[0x248];
    C_211bd0_4* m250;
};
struct C_211bd0_1 {
    void sub_020d340();
};
struct C_211bd0_2 {
    void sub_0212940(void*);
    void* m0;
    C_211bd0_1* m8;
};
struct C_211bd0_3 {
    void* m0;
    C_211bd0_1* m8;
};
struct C_211bd0_4 {
    unsigned sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_211bd0::f_211bd0() {
    C_211bd0_1* x20_1;
    C_211bd0_1* x21_1;
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        sub_0fac040();
        return;
    }
    C_211bd0_2 fr10;
    C_211bd0_3 fr0;
    fr10.sub_0212940(this);
    x20_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_weak();
    }
    x20_1->sub_020d340();
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            ((Owner*)x20_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0214350();
    cw.on = false;
    cw.on = true;
    sub_02146c0();
    cw.on = false;
    cw.on = true;
    sub_0214b40();
    cw.on = false;
    cw.on = true;
    sub_02160a0();
    cw.on = false;
    cw.on = true;
    sub_0216460(&fr0);
    cw.on = false;
    cw.on = true;
    sub_0216df0(&fr0);
    cw.on = false;
    cw.on = true;
    sub_02173f0();
    cw.on = false;
    cw.on = true;
    sub_0217760(&fr0);
    cw.on = false;
    cw.on = true;
    sub_0218000();
    cw.on = false;
    cw.on = true;
    sub_0218470();
    cw.on = false;
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x20_1) {
        ((Owner*)x20_1)->__release_weak();
    }
}
}

namespace at_211d40 {
struct C_211d40;
struct C_211d40_1;
struct C_211d40_2;
struct C_211d40 {
    void sub_001de40();
    void f_211d40();
    char _0[0x1800];
    C_211d40_1* m1800;
    C_211d40_2* m1808;
};
struct C_211d40_1 {
    void sub_0213dd0();
};
struct C_211d40_2 {
    void sub_020dff0();
};
void sub_020dff0(void*);
LOCAL void C_211d40::f_211d40() {
    C_211d40_1* x0_1 = m1800;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0213dd0(); }();
    }
    m1800 = nullptr;
    C_211d40_2* x0_2 = m1808;
    m1808 = nullptr;
    x0_2->sub_020dff0();
    sub_020dff0(nullptr);
    sub_001de40();
}
}

namespace at_2139b0 {
struct C_2139b0_5;
struct C_2139b0;
struct C_2139b0_1;
struct C_2139b0_2;
struct C_2139b0_3;
struct C_2139b0_4;
struct C_2139b0_5 {
    void sub_0212780(unsigned);
    void sub_0213b70();
};
struct C_2139b0 {
    void f_2139b0();
    char _0[0xff0];
    C_2139b0_5 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x7e2];
    C_2139b0_4* m17e0;
    char _17e8[0x18];
    C_2139b0_3* m1800;
    char _1808[0x78];
    C_2139b0_2* m1880;
    char _1888[0x7c];
    short m1904;
    short m1906;
    char _1908[0xc];
    short m1914;
    short m1916;
    char _1918[0x4];
    short m191c;
    short m191e;
    char _1920[0x38];
    unsigned char m1958;
    char _1959[0x1];
    unsigned char m195a;
};
struct C_2139b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_2139b0_2 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_2139b0_3 {
    void sub_020fb00(void*, unsigned);
};
struct C_2139b0_4 {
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
    virtual unsigned v22();
};
extern char data_16df66b;
void C_2139b0::f_2139b0() {
    C_2139b0_1 fr0;
    C_2139b0_2* x0_1 = m1880;
    unsigned char x8_3 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_3) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0212780(x0_2);
        }
    }
    if (m1958 == 0) {
        mff0.sub_0213b70();
        unsigned x8_6 = (unsigned)m1904;
        if ((int)x8_6 < (int)m1906) {
            m1904 = x8_6 + 1;
        }
    }
    if (m195a != 0) {
        unsigned x8_8 = (unsigned)m191c;
        unsigned x9_3 = (unsigned)m191e;
        if ((int)x8_8 < (int)x9_3) {
            x8_8 = x8_8 + 1;
            m191c = x8_8;
        }
        if ((int)(short)x8_8 >= (int)x9_3) {
            m195a = 0;
            m1958 = 1;
            C_2139b0_3* x0_5 = m1800;
            fr0.m0 = &data_16df66b;
            fr0.m8 = 16;
            x0_5->sub_020fb00(&fr0, 0);
        }
    }
    C_2139b0_4* x0_6 = m17e0;
    if (x0_6->v22() >> 0 & 1) {
        unsigned x8_16 = (unsigned)m1914;
        unsigned x9_4 = (unsigned)m1916;
        if ((int)x8_16 < (int)x9_4) {
            x8_16 = x8_16 + 1;
            m1914 = x8_16;
        }
        if ((int)(short)x8_16 >= (int)x9_4) {
            C_2139b0_4* x0_8 = m17e0;
            x0_8->v21(0);
        }
    }
}
}

namespace at_218850 {
struct C_218850;
struct C_218850_1;
struct C_218850_2;
struct C_218850 {
    void sub_021d020();
    void sub_021d400();
    void f_218850();
    char _0[0x1690];
    C_218850_1* m1690;
    char _1698[0x18];
    void* m16b0;
    Owner* m16b8;
    char _16c0[0x1f4];
    float m18b4;
    unsigned m18b8;
    char _18bc[0x8];
    unsigned m18c4;
    char _18c8[0x38];
    unsigned long m1900;
    char _1908[0x2c];
    unsigned m1934;
    char _1938[0x24];
    unsigned m195c;
};
struct C_218850_1 {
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
    virtual void v17(void*, float, float);
};
struct C_218850_2 {
    void* m0;
    Owner* m8;
};
void C_218850::f_218850() {
    C_218850_1* x0_1;
    Owner* x20_1;
    void* x8_7;
    Owner* x8_8;
    C_218850_2 fr0;
    sub_021d020();
    m18b8 = m195c;
    m18c4 = 178956976;
    m1900 = 0xb400003bb60b61ul;
    x8_7 = m16b0;
    m18b4 = 0.06f;
    m1934 = 0;
    x0_1 = m1690;
    fr0.m0 = x8_7;
    x8_8 = m16b8;
    fr0.m8 = x8_8;
    if (x8_8) {
        x8_8->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_021d400();
}
}

namespace at_218cc0 {
struct C_218cc0 {
    void sub_021d020();
    void f_218cc0();
    char _0[0x1900];
    unsigned long m1900;
};
void C_218cc0::f_218cc0() {
    sub_021d020();
    m1900 = 0xb400003bb60b61ul;
}
}

namespace at_219000 {
struct C_219000;
struct C_219000_1;
struct C_219000_2;
struct C_219000_3;
struct C_219000_4;
struct C_219000_5;
struct C_219000_6;
struct C_219000 {
    void f_219000();
    char _0[0x1690];
    C_219000_1* m1690;
    char _1698[0x28];
    void* m16c0;
    Owner* m16c8;
    char _16d0[0x1a0];
    C_219000_3* m1870;
};
struct C_219000_1 {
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
    virtual void v17(void*, float, float);
};
struct C_219000_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_219000_3 {
    char _0[0x58];
    C_219000_2* m58;
};
struct C_219000_4 {
    void* m0;
    unsigned long m8;
};
struct C_219000_5 {
    void* m0;
    unsigned long m8;
};
struct C_219000_6 {
    void* m0;
    Owner* m8;
};
extern char data_16c79fa;
extern char data_16dc7b9;
void C_219000::f_219000() {
    C_219000_1* x0_1;
    C_219000_2* x0_2;
    C_219000_2* x0_3;
    C_219000_3* x19_2;
    Owner* x20_1;
    Owner* x8_2;
    C_219000_4 fr20;
    C_219000_5 fr10;
    C_219000_6 fr0;
    x0_1 = m1690;
    fr0.m0 = m16c0;
    x8_2 = m16c8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr0.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_2 = m1870;
    fr10.m0 = &data_16c79fa;
    fr10.m8 = 9;
    x0_2 = x19_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr10);
        x0_3 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr10);
    }
}
}

namespace at_219150 {
struct C_219150_1;
struct C_219150;
struct C_219150_2;
struct C_219150_1 {
    void sub_0212780(unsigned);
};
struct C_219150 {
    void f_219150();
    char _0[0xff0];
    C_219150_1 mff0;
    char _ff1[0x69f];
    C_219150_2* m1690;
};
struct C_219150_2 {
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
    virtual unsigned v23(unsigned);
};
void C_219150::f_219150() {
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_0212780(4);
        return;
    }
}
}

namespace at_2191a0 {
struct C_2191a0;
struct C_2191a0_1;
struct C_2191a0_2;
struct C_2191a0 {
    void sub_021d020();
    void f_2191a0();
    char _0[0x1690];
    C_2191a0_1* m1690;
    char _1698[0x38];
    void* m16d0;
    Owner* m16d8;
    char _16e0[0x220];
    unsigned long m1900;
};
struct C_2191a0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_2191a0_2 {
    void* m0;
    Owner* m8;
};
void C_2191a0::f_2191a0() {
    C_2191a0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_2191a0_2 fr0;
    sub_021d020();
    x0_1 = m1690;
    fr0.m0 = m16d0;
    x8_2 = m16d8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1900 = 0x1e00003d088889ul;
}
}

namespace at_21a140 {
struct C_21a140_1;
struct C_21a140;
struct C_21a140_1 {
    void sub_0212780(unsigned);
};
struct C_21a140 {
    void f_21a140();
    char _0[0xff0];
    C_21a140_1 mff0;
    char _ff1[0x913];
    short m1904;
    short m1906;
};
void C_21a140::f_21a140() {
    if ((int)m1904 < (int)m1906) {
        return;
    }
    mff0.sub_0212780(7);
}
}

namespace at_21a390 {
struct C_21a390_1;
struct C_21a390;
struct C_21a390_2;
struct C_21a390_1 {
    void sub_0212780(unsigned);
};
struct C_21a390 {
    void sub_021c390();
    void f_21a390();
    char _0[0xff0];
    C_21a390_1 mff0;
    char _ff1[0x69f];
    C_21a390_2* m1690;
};
struct C_21a390_2 {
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
    virtual unsigned v23(unsigned);
};
void C_21a390::f_21a390() {
    sub_021c390();
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_0212780(8);
        return;
    }
}
}

namespace at_21a3e0 {
struct C_21a3e0;
struct C_21a3e0_1;
struct C_21a3e0_2;
struct C_21a3e0 {
    void sub_021c390();
    void f_21a3e0();
    char _0[0x1690];
    C_21a3e0_1* m1690;
    char _1698[0x78];
    void* m1710;
    Owner* m1718;
    char _1720[0x1e0];
    unsigned long m1900;
};
struct C_21a3e0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_21a3e0_2 {
    void* m0;
    Owner* m8;
};
void C_21a3e0::f_21a3e0() {
    C_21a3e0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_21a3e0_2 fr0;
    sub_021c390();
    x0_1 = m1690;
    fr0.m0 = m1710;
    x8_2 = m1718;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1900 = 0x3000003caaaaabul;
}
}

namespace at_21a4e0 {
struct C_21a4e0_1;
struct C_21a4e0;
struct C_21a4e0_1 {
    void sub_0212780(unsigned);
};
struct C_21a4e0 {
    void sub_021c390();
    void f_21a4e0();
    char _0[0xff0];
    C_21a4e0_1 mff0;
    char _ff1[0x913];
    short m1904;
    short m1906;
};
void C_21a4e0::f_21a4e0() {
    sub_021c390();
    if ((int)m1904 < (int)m1906) {
        return;
    }
    mff0.sub_0212780(9);
}
}

namespace at_21a620 {
struct C_21a620_2;
struct C_21a620;
struct C_21a620_1;
struct C_21a620_2 {
    void sub_0212780(unsigned);
};
struct C_21a620 {
    void f_21a620();
    char _0[0xff0];
    C_21a620_2 mff0;
    char _ff1[0x69f];
    C_21a620_1* m1690;
    char _1698[0x2c3];
    unsigned char m195b;
};
struct C_21a620_1 {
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
    virtual bool v23(unsigned);
};
bool sub_019e660(unsigned);
void C_21a620::f_21a620() {
    C_21a620_1* x0_1 = m1690;
    if (x0_1->v23(0)) {
        if (m195b != 0) {
            if (sub_019e660(60)) {
                mff0.sub_0212780(5);
                return;
            }
            mff0.sub_0212780(6);
            return;
        }
        mff0.sub_0212780(1);
        return;
    }
}
}

namespace at_21aa60 {
struct C_21aa60_1;
struct C_21aa60;
struct C_21aa60_2;
struct C_21aa60_1 {
    void sub_0212780(unsigned);
};
struct C_21aa60 {
    void f_21aa60();
    char _0[0xff0];
    C_21aa60_1 mff0;
    char _ff1[0x69f];
    C_21aa60_2* m1690;
};
struct C_21aa60_2 {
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
    virtual unsigned v23(unsigned);
};
void C_21aa60::f_21aa60() {
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_0212780(12);
        return;
    }
}
}

namespace at_21aab0 {
struct C_21aab0;
struct C_21aab0_1;
struct C_21aab0_2;
struct C_21aab0_3;
struct C_21aab0 {
    void sub_021bcb0();
    void f_21aab0();
    char _0[0x1670];
    C_21aab0_2* m1670;
    char _1678[0x18];
    C_21aab0_1* m1690;
    char _1698[0xd8];
    void* m1770;
    Owner* m1778;
    char _1780[0x1b8];
    unsigned m1938;
};
struct C_21aab0_1 {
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
    virtual void v17(void*, float, float);
};
struct C_21aab0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_21aab0_3 {
    void* m0;
    Owner* m8;
};
void C_21aab0::f_21aab0() {
    C_21aab0_1* x0_1;
    Owner* x19_2;
    C_21aab0_2* x8_1;
    Owner* x8_3;
    C_21aab0_3 fr0;
    sub_021bcb0();
    x8_1 = m1670;
    m1938 = 0;
    x8_1->m1c4 = 0;
    x0_1 = m1690;
    fr0.m0 = m1770;
    x8_3 = m1778;
    fr0.m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_21b2c0 {
struct C_21b2c0_1;
struct C_21b2c0;
struct C_21b2c0_2;
struct C_21b2c0_1 {
    void sub_0212780(unsigned);
};
struct C_21b2c0 {
    void f_21b2c0();
    char _0[0xff0];
    C_21b2c0_1 mff0;
    char _ff1[0x69f];
    C_21b2c0_2* m1690;
    char _1698[0x26c];
    short m1904;
    short m1906;
    char _1908[0x34];
    unsigned m193c;
};
struct C_21b2c0_2 {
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
    virtual unsigned v23(unsigned);
};
void C_21b2c0::f_21b2c0() {
    if (m1690->v23(0) >> 0 & 1) {
        if ((int)m193c > 2 || (int)m1904 >= (int)m1906) {
            mff0.sub_0212780(15);
            return;
        }
        mff0.sub_0212780(11);
        return;
    }
}
}

namespace at_21c390 {
struct C_21c390 {
    void sub_021c430(unsigned, float);
    void f_21c390();
    char _0[0x192c];
    unsigned m192c;
    unsigned m1930;
    char _1934[0x10];
    unsigned m1944;
    unsigned m1948;
    unsigned m194c;
    unsigned m1950;
};
void C_21c390::f_21c390() {
    unsigned x8_1 = m192c;
    if ((int)x8_1 > 0) {
        return;
    }
    unsigned x9_1 = m1930;
    m1930 = x9_1 + 1;
    if ((int)x9_1 >= 2) {
        unsigned x1_1 = m1944;
        m1930 = 0;
        m192c = x8_1 + 1;
        sub_021c430(x1_1, 0.0f);
        sub_021c430(m1948, 180.0f);
        sub_021c430(m194c, 270.0f);
        sub_021c430(m1950, 90.0f);
        return;
    }
}
}

namespace at_21d400 {
struct C_21d400;
struct C_21d400_1;
struct C_21d400_2;
struct C_21d400_3;
struct C_21d400_4;
struct C_21d400_5;
struct C_21d400 {
    float f_21d400();
    char _0[0x1870];
    C_21d400_3* m1870;
    char _1878[0x90];
    float m1908;
    unsigned short m190c;
    unsigned short m190e;
};
struct C_21d400_1 {
    void* m0;
    unsigned long m8;
};
struct C_21d400_2 {
    void* m0;
    unsigned long m8;
};
struct C_21d400_3 {
    char _0[0x58];
    C_21d400_4* m58;
};
struct C_21d400_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_21d400_5 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern char data_16d1d3a;
extern char data_16dc7b9;
extern C_21d400_5 data_1c341f8;
float C_21d400::f_21d400() {
    C_21d400_1 fr10;
    C_21d400_2 fr0;
    C_21d400_3* x20_1 = m1870;
    fr0.m0 = &data_16d1d3a;
    fr0.m8 = 4;
    C_21d400_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_21d400_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    unsigned long x8_9 = (unsigned long)x9_5 * 138547333 >> 32;
    unsigned x8_11 = (unsigned)x8_9 + (x9_5 - (unsigned)x8_9 >> 1) >> 4;
    unsigned x8_14 = 60 + x9_5 + (x8_11 - (x8_11 << 5));
    float s0_2 = 1.0f / (float)(int)(short)x8_14;
    m190e = x8_14;
    m1908 = s0_2;
    m190c = 0;
    return s0_2;
}
}

namespace at_21ea00 {
struct C_21ea00;
struct C_21ea00_1;
struct C_21ea00_2;
struct C_21ea00_3;
struct C_21ea00 {
    void f_21ea00(void* x1, C_21ea00_1* x2, C_21ea00_2* x3, C_21ea00_3* x4);
    char _0[0x8];
    void* m8;
};
struct C_21ea00_1 {
    unsigned char m0;
};
struct C_21ea00_2 {
    unsigned m0;
};
struct C_21ea00_3 {
    unsigned m0;
};
void C_21ea00::f_21ea00(void* x1, C_21ea00_1* x2, C_21ea00_2* x3, C_21ea00_3* x4) {
    unsigned x8_1 = x3->m0;
    void* x5_1 = m8;
    unsigned x3_1 = x4->m0;
    ((void (*)(unsigned long, unsigned, unsigned, unsigned, unsigned long))x5_1)((unsigned long)x1, x2->m0, x8_1, x3_1, (unsigned long)x4);
}
}

namespace at_21eb80 {
struct C_21eb80_0;
struct C_21eb80_1;
struct C_21eb80_2;
struct C_21eb80_0 {
    char _0[0x1680];
    C_21eb80_1* m1680;
};
struct C_21eb80_1 {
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
struct C_21eb80_2 {
    C_21eb80_0* m0;
    Owner* m8;
};
void sub_020d340(void*);
LOCAL void f_21eb80(C_21eb80_2* x0, bool p1) {
    Owner* x19_1;
    C_21eb80_0* x21_2;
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
        C_21eb80_1* x0_3 = x21_2->m1680;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    sub_020d340(x19_1);
}
}

namespace at_21ede0 {
struct C_21ede0_0;
struct C_21ede0_1;
struct C_21ede0_2;
struct C_21ede0_3;
struct C_21ede0_0 {
    char _0[0x17d0];
    C_21ede0_1* m17d0;
    char _17d8[0x18];
    C_21ede0_2* m17f0;
};
struct C_21ede0_1 {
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
struct C_21ede0_2 {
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
struct C_21ede0_3 {
    C_21ede0_0* m0;
    Owner* m8;
};
void sub_020d340(void*);
LOCAL void f_21ede0(C_21ede0_3* x0) {
    Owner* x19_1;
    C_21ede0_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        C_21ede0_1* x0_3 = x20_2->m17d0;
        x0_3->v21(0);
        C_21ede0_2* x0_4 = x20_2->m17f0;
        x0_4->v21(0);
    }
    sub_020d340(x19_1);
}
}

namespace at_21f010 {
struct C_21f010_0;
struct C_21f010_1;
struct C_21f010_0 {
    char _0[0x1958];
    unsigned short m1958;
};
struct C_21f010_1 {
    C_21f010_0* m0;
    Owner* m8;
};
void sub_020d340(void*);
LOCAL void f_21f010(C_21f010_1* x0) {
    Owner* x19_1;
    C_21f010_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m1958 = 256;
    }
    sub_020d340(x19_1);
}
}

}
// family 0x0211450 _ZN3per9at_2114508C_2114508f_211450Ev
// family 0x0211bd0 _ZN3per9at_211bd08C_211bd08f_211bd0Ev
// family 0x0211d40 _ZN3per9at_211d408C_211d408f_211d40Ev
// family 0x02139b0 _ZN3per9at_2139b08C_2139b08f_2139b0Ev
// family 0x0218850 _ZN3per9at_2188508C_2188508f_218850Ev
// family 0x0218cc0 _ZN3per9at_218cc08C_218cc08f_218cc0Ev
// family 0x0219000 _ZN3per9at_2190008C_2190008f_219000Ev
// family 0x0219150 _ZN3per9at_2191508C_2191508f_219150Ev
// family 0x02191a0 _ZN3per9at_2191a08C_2191a08f_2191a0Ev
// family 0x021a140 _ZN3per9at_21a1408C_21a1408f_21a140Ev
// family 0x021a390 _ZN3per9at_21a3908C_21a3908f_21a390Ev
// family 0x021a3e0 _ZN3per9at_21a3e08C_21a3e08f_21a3e0Ev
// family 0x021a4e0 _ZN3per9at_21a4e08C_21a4e08f_21a4e0Ev
// family 0x021a620 _ZN3per9at_21a6208C_21a6208f_21a620Ev
// family 0x021aa60 _ZN3per9at_21aa608C_21aa608f_21aa60Ev
// family 0x021aab0 _ZN3per9at_21aab08C_21aab08f_21aab0Ev
// family 0x021b2c0 _ZN3per9at_21b2c08C_21b2c08f_21b2c0Ev
// family 0x021c390 _ZN3per9at_21c3908C_21c3908f_21c390Ev
// family 0x021d400 _ZN3per9at_21d4008C_21d4008f_21d400Ev
// family 0x021ea00 _ZN3per9at_21ea008C_21ea008f_21ea00EPvPNS0_10C_21ea00_1EPNS0_10C_21ea00_2EPNS0_10C_21ea00_3E
// family 0x021eb80 _ZN3per9at_21eb808f_21eb80EPNS0_10C_21eb80_2Eb
// family 0x021ede0 _ZN3per9at_21ede08f_21ede0EPNS0_10C_21ede0_3E
// family 0x021f010 _ZN3per9at_21f0108f_21f010EPNS0_10C_21f010_1E
