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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_1f0e50 {
struct C_1f0e50;
struct C_1f0e50_2;
struct C_1f0e50_1;
struct C_1f0e50 {
    void f_1f0e50();
    char _0[0x8];
    C_1f0e50_1* m8;
};
struct C_1f0e50_2 {
    void sub_01ed8c0(unsigned);
};
struct C_1f0e50_1 {
    char _0[0x1030];
    C_1f0e50_2 m1030;
};
void C_1f0e50::f_1f0e50() {
    m8->m1030.sub_01ed8c0(0);
}
}

namespace at_1f6090 {
struct C_1f6090;
struct C_1f6090_2;
struct C_1f6090_1;
struct C_1f6090 {
    void f_1f6090();
    C_1f6090_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_1f6090_2 {
};
struct C_1f6090_1 {
    char _0[0x48];
    C_1f6090_2 m48;
};
extern C_1f6090_1 data_1b69418;
void C_1f6090::f_1f6090() {
    m40 = nullptr;
    m0 = &data_1b69418;
    m8 = &data_1b69418.m48;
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

namespace at_1f83b0 {
struct C_1f83b0_6;
struct C_1f83b0_2;
struct C_1f83b0;
struct C_1f83b0_1;
struct C_1f83b0_3;
struct C_1f83b0_4;
struct C_1f83b0_5;
struct C_1f83b0_6 {
    void sub_01f6090();
};
struct C_1f83b0_2 {
};
struct C_1f83b0 {
    void sub_01f4f40();
    void f_1f83b0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_1f83b0_2 m1000;
    char _1001[0x1f];
    C_1f83b0_1* m1020;
    char _1028[0x660];
    Owner* m1688;
    char _1690[0x8];
    Owner* m1698;
    char _16a0[0x8];
    C_1f83b0_3* m16a8;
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
    Owner* m1808;
    char _1810[0x40];
    Owner* m1850;
    char _1858[0x8];
    C_1f83b0_4* m1860;
    char _1868[0x8];
    Owner* m1870;
    char _1878[0xf0];
    C_1f83b0_5* m1968;
    C_1f83b0_6 m1970;
};
struct C_1f83b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_1f83b0_3 {
    void sub_01fe110();
};
struct C_1f83b0_4 {
    void sub_02078e0();
};
struct C_1f83b0_5 {
    void sub_01f6610();
};
extern char data_1b52ef0;
extern char data_1b69248;
void C_1f83b0::f_1f83b0() {
    m0 = &data_1b69248;
    m1970.sub_01f6090();
    m1968->sub_01f6610();
    Owner* x20_1 = m1870;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1860->sub_02078e0();
    Owner* x20_2 = m1850;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1808;
    if (x20_3) {
        x20_3->__release_shared();
    }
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
    m16a8->sub_01fe110();
    Owner* x20_25 = m1698;
    if (x20_25) {
        x20_25->__release_shared();
    }
    Owner* x20_26 = m1688;
    if (x20_26) {
        x20_26->__release_shared();
    }
    C_1f83b0_1* x0_5p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_01f4f40();
}
}

namespace at_1fb8a0 {
struct C_1fb8a0_4;
struct C_1fb8a0;
struct C_1fb8a0_1;
struct C_1fb8a0_2;
struct C_1fb8a0_3;
struct C_1fb8a0_4 {
    void sub_01fc0c0(unsigned);
};
struct C_1fb8a0 {
    void f_1fb8a0();
    char _0[0xff0];
    C_1fb8a0_4 mff0;
    char _ff1[0x96f];
    C_1fb8a0_1* m1960;
};
struct C_1fb8a0_1 {
    unsigned sub_01fd5a0(void*);
};
struct C_1fb8a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1fb8a0_3 {
    void* m0;
    C_1fb8a0* m8;
    char _10[0x10];
    C_1fb8a0_2* m20;
    char _28[0x8];
};
extern char data_1b69730;
void C_1fb8a0::f_1fb8a0() {
    C_1fb8a0_1* x0_1;
    unsigned x0_2;
    C_1fb8a0_2* x0_3p;
    C_1fb8a0_3 fr0;
    x0_1 = m1960;
    fr0.m0 = &data_1b69730;
    fr0.m20 = (C_1fb8a0_2*)&fr0;
    fr0.m8 = this;
    {
    auto c4_ = [&]() INLINE {
        C_1fb8a0_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2 = x0_1->sub_01fd5a0(&fr0);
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
        mff0.sub_01fc0c0(1);
    }
}
}

namespace at_1fb960 {
struct C_1fb960;
struct C_1fb960_1;
struct C_1fb960_2;
struct C_1fb960 {
    void sub_001de40();
    void f_1fb960();
    char _0[0x1960];
    C_1fb960_1* m1960;
    C_1fb960_2* m1968;
};
struct C_1fb960_1 {
    void sub_01fcec0();
};
struct C_1fb960_2 {
    void sub_01f6610();
};
LOCAL void C_1fb960::f_1fb960() {
    C_1fb960_1* x0_1 = m1960;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_01fcec0(); }();
        m1960 = nullptr;
        C_1fb960_2* x0_2 = m1968;
        m1968 = nullptr;
        x0_2->sub_01f6610();
    }
    sub_001de40();
}
}

namespace at_1fbe70 {
struct C_1fbe70;
struct C_1fbe70_1;
struct C_1fbe70_2;
struct C_1fbe70_3;
struct C_1fbe70_4;
struct C_1fbe70 {
    void f_1fbe70();
    char _0[0x16e0];
    C_1fbe70_3* m16e0;
};
struct C_1fbe70_1 {
    void* m0;
    unsigned long m8;
};
struct C_1fbe70_2 {
    void* m0;
    unsigned long m8;
};
struct C_1fbe70_3 {
    char _0[0x58];
    C_1fbe70_4* m58;
};
struct C_1fbe70_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dbfb9;
extern char data_16dc7b9;
void C_1fbe70::f_1fbe70() {
    C_1fbe70_1 fr10;
    C_1fbe70_2 fr0;
    C_1fbe70_3* x8_1 = m16e0;
    fr0.m0 = &data_16dbfb9;
    fr0.m8 = 6;
    C_1fbe70_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_1fca10 {
struct C_1fca10_5;
struct C_1fca10;
struct C_1fca10_1;
struct C_1fca10_2;
struct C_1fca10_3;
struct C_1fca10_4;
struct C_1fca10_5 {
    void sub_01fc0c0(unsigned char);
};
struct C_1fca10 {
    void f_1fca10(unsigned char p1);
    char _0[0xff0];
    C_1fca10_5 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x6e2];
    C_1fca10_3* m16e0;
};
struct C_1fca10_1 {
    void* m0;
    unsigned long m8;
};
struct C_1fca10_2 {
    void* m0;
    unsigned long m8;
};
struct C_1fca10_3 {
    char _0[0x58];
    C_1fca10_4* m58;
};
struct C_1fca10_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dbfb9;
extern char data_16dc7b9;
void C_1fca10::f_1fca10(unsigned char p1) {
    C_1fca10_1 fr10;
    C_1fca10_2 fr0;
    unsigned char x1 = p1;
    if (x1 == 19) {
        C_1fca10_3* x8_2 = m16e0;
        fr0.m0 = &data_16dbfb9;
        fr0.m8 = 6;
        C_1fca10_4* x0_1 = x8_2->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
        }
        x1 = 15;
    }
    if (mffd != (unsigned long)x1) {
        mff0.sub_01fc0c0(x1);
    }
}
}

namespace at_1fddd0 {
struct C_1fddd0;
struct C_1fddd0_2;
struct C_1fddd0_1;
struct C_1fddd0 {
    void f_1fddd0();
    char _0[0x8];
    C_1fddd0_1* m8;
};
struct C_1fddd0_2 {
    void sub_01fc0c0(unsigned);
};
struct C_1fddd0_1 {
    char _0[0xff0];
    C_1fddd0_2 mff0;
};
void C_1fddd0::f_1fddd0() {
    m8->mff0.sub_01fc0c0(14);
}
}

namespace at_1febc0 {
struct C_1febc0;
struct C_1febc0_1;
struct C_1febc0_2;
struct C_1febc0 {
    void f_1febc0();
    char _0[0x1650];
    void* m1650;
    char _1658[0x38];
    C_1febc0_1* m1690;
    char _1698[0x168];
    void* m1800;
    Owner* m1808;
    char _1810[0x20];
    Wide m1830;
};
struct C_1febc0_1 {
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
struct C_1febc0_2 {
    void* m0;
    Owner* m8;
};
void C_1febc0::f_1febc0() {
    C_1febc0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1febc0_2 fr0;
    x0_1 = m1690;
    fr0.m0 = m1800;
    x8_2 = m1808;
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
    m1650 = nullptr;
    put16(m1830, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_1fefd0 {
struct C_1fefd0;
struct C_1fefd0_1;
struct C_1fefd0_2;
struct C_1fefd0 {
    void sub_0208500();
    void f_1fefd0(unsigned char p1);
    char _0[0x1650];
    void* m1650;
    char _1658[0x38];
    C_1fefd0_1* m1690;
    char _1698[0x118];
    void* m17b0;
    Owner* m17b8;
    char _17c0[0xf4];
    unsigned short m18b4;
    char _18b6[0x8a];
    unsigned m1940;
};
struct C_1fefd0_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_1fefd0_2 {
    void* m0;
    Owner* m8;
};
void C_1fefd0::f_1fefd0(unsigned char p1) {
    C_1fefd0_1* x0_1;
    C_1fefd0_1* x0_4;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_9;
    C_1fefd0_2 fr0;
    x0_1 = m1690;
    x1_1 = m17b0;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_4 = m1690;
        fr0.m0 = m17b0;
        x8_9 = m17b8;
        fr0.m8 = x8_9;
        if (x8_9) {
            x8_9->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    m1650 = nullptr;
    if (p1 != 13) {
        sub_0208500();
    }
    m1940 = m1940 & 0xfffffff3 | 1;
    m18b4 = 120;
}
}

namespace at_1ff110 {
struct C_1ff110_1;
struct C_1ff110_0;
struct C_1ff110_2;
struct C_1ff110_1 {
};
struct C_1ff110_0 {
    unsigned sub_0208240();
    char _0[0xff0];
    C_1ff110_1 mff0;
    char _ff1[0x683];
    short m1674;
    short m1676;
    char _1678[0x28];
    C_1ff110_2* m16a0;
    char _16a8[0x168];
    int m1810;
};
struct C_1ff110_2 {
    char _0[0x288];
    unsigned char m288;
};
void sub_01fc0c0(void*, unsigned);
unsigned sub_0207f40(void*);
unsigned sub_0208240(void*);
void sub_0208500(void*);
void f_1ff110(C_1ff110_0* x0) {
    unsigned x8_1 = (unsigned)x0->m1674;
    unsigned x9_1 = (unsigned)x0->m1676;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        x0->m1674 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1 || x0->m16a0->m288 == 0 || sub_0208240(x0) >> 0 & 1) {
        return;
    }
    unsigned long x8_6 = (long)x0->m1810 << 2;
    *(unsigned*)((char*)((char*)x0 + 6164) + x8_6) = *(unsigned*)((char*)((char*)x0 + 6164) + x8_6) - 1;
    unsigned long x8_7 = (long)x0->m1810;
    if ((int)*(unsigned*)((char*)((char*)x0 + 6164) + (x8_7 << 2)) <= 0) {
        unsigned long x9_6 = *(unsigned char*)((char*)((char*)x0 + x8_7) + 6180);
        x0->m1810 = (unsigned)(x8_7 + 1);
        if ((int)x8_7 > 2 || *(unsigned*)((char*)((char*)x0 + (x8_7 + 1 << 2)) + 6164) == 0) {
            if (sub_0207f40(x0) >> 0 & 1) {
                sub_01fc0c0(&x0->mff0, 2);
                return;
            }
            sub_01fc0c0(&x0->mff0, 1);
            return;
        }
        if ((unsigned)x9_6 != 0) {
            sub_01fc0c0(&x0->mff0, 10);
            return;
        }
        sub_0208500(x0);
    } else {
        sub_0208500(x0);
    }
}
}

namespace at_1ff210 {
struct C_1ff210;
struct C_1ff210_1;
struct C_1ff210_2;
struct C_1ff210 {
    void f_1ff210();
    char _0[0x1650];
    void* m1650;
    char _1658[0x38];
    C_1ff210_1* m1690;
    char _1698[0x158];
    void* m17f0;
    Owner* m17f8;
    char _1800[0x30];
    Wide m1830;
    char _1840[0x100];
    unsigned m1940;
    char _1944[0x1b];
    unsigned char m195f;
};
struct C_1ff210_1 {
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
struct C_1ff210_2 {
    void* m0;
    Owner* m8;
};
void C_1ff210::f_1ff210() {
    C_1ff210_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1ff210_2 fr0;
    x0_1 = m1690;
    fr0.m0 = m17f0;
    x8_2 = m17f8;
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
    m1650 = nullptr;
    put16(m1830, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m195f = 0;
    m1940 = m1940 & 0xfffffffe;
}
}

namespace at_1ff330 {
struct C_1ff330_2;
struct C_1ff330;
struct C_1ff330_1;
struct C_1ff330_2 {
    void sub_01fc0c0(unsigned);
};
struct C_1ff330 {
    unsigned sub_0207f40();
    void f_1ff330();
    char _0[0xff0];
    C_1ff330_2 mff0;
    char _ff1[0x69f];
    C_1ff330_1* m1690;
    char _1698[0x2c7];
    unsigned char m195f;
};
struct C_1ff330_1 {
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
    virtual void v24();
    virtual float v25();
};
unsigned sub_019e660(unsigned);
void C_1ff330::f_1ff330() {
    unsigned x8_8;
    C_1ff330_1* x0_1 = m1690;
    if (x0_1->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(3);
        return;
    }
    if (m195f == 0) {
        C_1ff330_1* x0_4 = m1690;
        if (x0_4->v25() >= 30.0f) {
            if (sub_0207f40() >> 0 & 1) {
                x8_8 = ((sub_019e660(25) & 1) != 0 ? 3 : 1);
            } else {
                x8_8 = 2;
            }
            m195f = x8_8;
        }
    }
}
}

namespace at_1ff3e0 {
struct C_1ff3e0;
struct C_1ff3e0_1;
struct C_1ff3e0_2;
struct C_1ff3e0_3;
struct C_1ff3e0_4;
struct C_1ff3e0 {
    void f_1ff3e0();
    char _0[0x1650];
    float m1650;
    float m1654;
    char _1658[0x18];
    unsigned long m1670;
    char _1678[0x18];
    C_1ff3e0_1* m1690;
    char _1698[0x58];
    C_1ff3e0_2* m16f0;
    char _16f8[0xd8];
    void* m17d0;
    Owner* m17d8;
    char _17e0[0x50];
    void* m1830;
    void* m1838;
};
struct C_1ff3e0_1 {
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
struct C_1ff3e0_2 {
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
    virtual void v21(unsigned, float, float);
};
struct C_1ff3e0_3 {
    void* m0;
    Owner* m8;
};
struct C_1ff3e0_4 {
    float m0;
};
extern C_1ff3e0_4 data_1cc6e80;
void C_1ff3e0::f_1ff3e0() {
    float s0_3;
    C_1ff3e0_1* x0_1;
    C_1ff3e0_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    void* x9_3;
    C_1ff3e0_3 fr0;
    x0_1 = m1690;
    fr0.m0 = m17d0;
    x8_2 = m17d8;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    s0_3 = data_1cc6e80.m0 * 10.0f;
    m1650 = s0_3;
    m1654 = s0_3;
    x0_2 = m16f0;
    x9_3 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1838 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1830 = x9_3;
    m1670 = 0x7800003c088889ul;
    x0_2->v21(1, s0_3, 10.0f);
}
}

namespace at_1ff580 {
struct C_1ff580;
struct C_1ff580_1;
struct C_1ff580 {
    void f_1ff580();
    char _0[0x16f0];
    C_1ff580_1* m16f0;
};
struct C_1ff580_1 {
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
void C_1ff580::f_1ff580() {
    m16f0->v21(0);
}
}

namespace at_1ff5a0 {
struct C_1ff5a0;
struct C_1ff5a0_1;
struct C_1ff5a0_2;
struct C_1ff5a0 {
    void f_1ff5a0();
    char _0[0x1650];
    void* m1650;
    char _1658[0x38];
    C_1ff5a0_1* m1690;
    char _1698[0x148];
    void* m17e0;
    Owner* m17e8;
    char _17f0[0x40];
    Wide m1830;
};
struct C_1ff5a0_1 {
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
struct C_1ff5a0_2 {
    void* m0;
    Owner* m8;
};
void C_1ff5a0::f_1ff5a0() {
    C_1ff5a0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1ff5a0_2 fr0;
    x0_1 = m1690;
    fr0.m0 = m17e0;
    x8_2 = m17e8;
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
    x0_1->v17(&fr0, 0.05000000074505806f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1650 = nullptr;
    put16(m1830, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_1ff6b0 {
struct C_1ff6b0_1;
struct C_1ff6b0;
struct C_1ff6b0_2;
struct C_1ff6b0_1 {
    void sub_01fc0c0(unsigned);
};
struct C_1ff6b0 {
    void f_1ff6b0();
    char _0[0xff0];
    C_1ff6b0_1 mff0;
    char _ff1[0x69f];
    C_1ff6b0_2* m1690;
};
struct C_1ff6b0_2 {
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
void C_1ff6b0::f_1ff6b0() {
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(1);
        return;
    }
}
}

namespace at_1ffa40 {
struct C_1ffa40_5;
struct C_1ffa40;
struct C_1ffa40_1;
struct C_1ffa40_2;
struct C_1ffa40_3;
struct C_1ffa40_4;
struct C_1ffa40_6;
struct C_1ffa40_5 {
    void sub_01fc0c0(unsigned);
};
struct C_1ffa40 {
    void f_1ffa40();
    char _0[0xff0];
    C_1ffa40_5 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x692];
    C_1ffa40_6* m1690;
    char _1698[0x48];
    C_1ffa40_3* m16e0;
};
struct C_1ffa40_1 {
    void* m0;
    unsigned long m8;
};
struct C_1ffa40_2 {
    void* m0;
    unsigned long m8;
};
struct C_1ffa40_3 {
    char _0[0x58];
    C_1ffa40_4* m58;
};
struct C_1ffa40_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_1ffa40_6 {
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
    virtual void v24();
    virtual float v25();
};
extern char data_16dbfb9;
extern char data_16dc7b9;
void C_1ffa40::f_1ffa40() {
    C_1ffa40_1 fr10;
    C_1ffa40_2 fr0;
    unsigned x8_1 = mffd;
    if (x8_1 == 6 || x8_1 == 5 && m1690->v25() >= 10.0f) {
        C_1ffa40_3* x21_1 = m16e0;
        fr0.m0 = &data_16dbfb9;
        fr0.m8 = 6;
        C_1ffa40_4* x0_2 = x21_1->m58;
        if (x0_2 && !(x0_2->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
            C_1ffa40_4* x0_4 = x21_1->m58;
            if (x0_4) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_4->sub_10d4ee0(&fr10, &fr0);
                C_1ffa40_4* x0_5 = x21_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_5->sub_10d4410(&fr10, &fr0);
            }
        }
    }
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(6);
    }
}
}

namespace at_1ffb30 {
struct C_1ffb30;
struct C_1ffb30_1;
struct C_1ffb30 {
    void f_1ffb30();
    char _0[0x16d0];
    C_1ffb30_1* m16d0;
};
struct C_1ffb30_1 {
    char _0[0xca];
    unsigned short mca;
};
void C_1ffb30::f_1ffb30() {
    C_1ffb30_1* x8_1 = m16d0;
    x8_1->mca = x8_1->mca & 0xffffffbf;
}
}

namespace at_1ffc80 {
struct C_1ffc80_1;
struct C_1ffc80;
struct C_1ffc80_1 {
    void sub_01fc0c0(unsigned);
};
struct C_1ffc80 {
    void f_1ffc80();
    char _0[0xff0];
    C_1ffc80_1 mff0;
    char _ff1[0x68b];
    short m167c;
    short m167e;
};
void C_1ffc80::f_1ffc80() {
    if ((int)m167c < (int)m167e) {
        return;
    }
    mff0.sub_01fc0c0(7);
}
}

namespace at_1ffdf0 {
struct C_1ffdf0_1;
struct C_1ffdf0;
struct C_1ffdf0_2;
struct C_1ffdf0_1 {
    void sub_01fc0c0(unsigned);
};
struct C_1ffdf0 {
    void f_1ffdf0();
    char _0[0xff0];
    C_1ffdf0_1 mff0;
    char _ff1[0x69f];
    C_1ffdf0_2* m1690;
};
struct C_1ffdf0_2 {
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
void C_1ffdf0::f_1ffdf0() {
    if (m1690->v23(0) >> 0 & 1) {
        mff0.sub_01fc0c0(8);
        return;
    }
}
}

namespace at_1ffe40 {
struct C_1ffe40;
struct C_1ffe40_1;
struct C_1ffe40_2;
struct C_1ffe40 {
    void f_1ffe40();
    char _0[0x1650];
    void* m1650;
    char _1658[0x38];
    C_1ffe40_1* m1690;
    char _1698[0x108];
    void* m17a0;
    Owner* m17a8;
    char _17b0[0x80];
    Wide m1830;
};
struct C_1ffe40_1 {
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
struct C_1ffe40_2 {
    void* m0;
    Owner* m8;
};
void C_1ffe40::f_1ffe40() {
    C_1ffe40_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1ffe40_2 fr0;
    x0_1 = m1690;
    fr0.m0 = m17a0;
    x8_2 = m17a8;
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
    m1650 = nullptr;
    put16(m1830, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

}
// family 0x01f0e50 _ZN3per9at_1f0e508C_1f0e508f_1f0e50Ev
// family 0x01f6090 _ZN3per9at_1f60908C_1f60908f_1f6090Ev
// family 0x01f83b0 _ZN3per9at_1f83b08C_1f83b08f_1f83b0Ev
// family 0x01fb8a0 _ZN3per9at_1fb8a08C_1fb8a08f_1fb8a0Ev
// family 0x01fb960 _ZN3per9at_1fb9608C_1fb9608f_1fb960Ev
// family 0x01fbe70 _ZN3per9at_1fbe708C_1fbe708f_1fbe70Ev
// family 0x01fca10 _ZN3per9at_1fca108C_1fca108f_1fca10Eh
// family 0x01fddd0 _ZN3per9at_1fddd08C_1fddd08f_1fddd0Ev
// family 0x01febc0 _ZN3per9at_1febc08C_1febc08f_1febc0Ev
// family 0x01fefd0 _ZN3per9at_1fefd08C_1fefd08f_1fefd0Eh
// family 0x01ff110 _ZN3per9at_1ff1108f_1ff110EPNS0_10C_1ff110_0E
// family 0x01ff210 _ZN3per9at_1ff2108C_1ff2108f_1ff210Ev
// family 0x01ff330 _ZN3per9at_1ff3308C_1ff3308f_1ff330Ev
// family 0x01ff3e0 _ZN3per9at_1ff3e08C_1ff3e08f_1ff3e0Ev
// family 0x01ff580 _ZN3per9at_1ff5808C_1ff5808f_1ff580Ev
// family 0x01ff5a0 _ZN3per9at_1ff5a08C_1ff5a08f_1ff5a0Ev
// family 0x01ff6b0 _ZN3per9at_1ff6b08C_1ff6b08f_1ff6b0Ev
// family 0x01ffa40 _ZN3per9at_1ffa408C_1ffa408f_1ffa40Ev
// family 0x01ffb30 _ZN3per9at_1ffb308C_1ffb308f_1ffb30Ev
// family 0x01ffc80 _ZN3per9at_1ffc808C_1ffc808f_1ffc80Ev
// family 0x01ffdf0 _ZN3per9at_1ffdf08C_1ffdf08f_1ffdf0Ev
// family 0x01ffe40 _ZN3per9at_1ffe408C_1ffe408f_1ffe40Ev
