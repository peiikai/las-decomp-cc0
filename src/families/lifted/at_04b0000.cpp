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
#include "actor/length.h"
#include "actor/random.h"

namespace per {
namespace at_4b0bb0 {
struct C_4b0bb0;
struct C_4b0bb0_2;
struct C_4b0bb0_1;
struct C_4b0bb0 {
    void f_4b0bb0();
    C_4b0bb0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_4b0bb0_2 {
};
struct C_4b0bb0_1 {
    char _0[0x48];
    C_4b0bb0_2 m48;
};
extern C_4b0bb0_1 data_1b8eb98;
void C_4b0bb0::f_4b0bb0() {
    m40 = nullptr;
    m0 = &data_1b8eb98;
    m8 = &data_1b8eb98.m48;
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

namespace at_4b2ea0 {
struct C_4b2ea0_5;
struct C_4b2ea0_3;
struct C_4b2ea0;
struct C_4b2ea0_1;
struct C_4b2ea0_2;
struct C_4b2ea0_4;
struct C_4b2ea0_5 {
    void sub_04b0bb0();
};
struct C_4b2ea0_3 {
};
struct C_4b2ea0 {
    void sub_04afa60();
    void f_4b2ea0();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    char _1010[0x8];
    Owner* m1018;
    char _1020[0x8];
    Owner* m1028;
    char _1030[0x8];
    Owner* m1038;
    char _1040[0x8];
    Owner* m1048;
    char _1050[0x8];
    Owner* m1058;
    char _1060[0x8];
    Owner* m1068;
    char _1070[0x8];
    Owner* m1078;
    char _1080[0x8];
    Owner* m1088;
    char _1090[0x8];
    Owner* m1098;
    char _10a0[0x8];
    Owner* m10a8;
    char _10b0[0x8];
    Owner* m10b8;
    char _10c0[0x8];
    Owner* m10c8;
    char _10d0[0x8];
    Owner* m10d8;
    char _10e0[0x8];
    Owner* m10e8;
    char _10f0[0x8];
    Owner* m10f8;
    char _1100[0x8];
    Owner* m1108;
    char _1110[0x8];
    Owner* m1118;
    char _1120[0x8];
    Owner* m1128;
    char _1130[0x8];
    Owner* m1138;
    char _1140[0x8];
    Owner* m1148;
    char _1150[0x8];
    Owner* m1158;
    char _1160[0x8];
    C_4b2ea0_2* m1168;
    char _1170[0x8];
    Owner* m1178;
    char _1180[0x8];
    Owner* m1188;
    char _1190[0x8];
    Owner* m1198;
    char _11a0[0x8];
    Owner* m11a8;
    char _11b0[0x8];
    Owner* m11b8;
    char _11c0[0x8];
    Owner* m11c8;
    char _11d0[0x8];
    Owner* m11d8;
    char _11e0[0x8];
    Owner* m11e8;
    char _11f0[0x8];
    Owner* m11f8;
    char _1200[0x8];
    Owner* m1208;
    char _1210[0x8];
    Owner* m1218;
    char _1220[0x8];
    Owner* m1228;
    void* m1230;
    char _1238[0x8];
    C_4b2ea0_3 m1240;
    char _1241[0x1f];
    C_4b2ea0_1* m1260;
    char _1268[0x410];
    Owner* m1678;
    char _1680[0xa0];
    C_4b2ea0_4* m1720;
    C_4b2ea0_5 m1728;
};
struct C_4b2ea0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_4b2ea0_2 {
    void sub_04afa00();
};
struct C_4b2ea0_4 {
    void sub_04b1140();
};
extern char data_1b52ef0;
extern char data_1b8ea08;
void C_4b2ea0::f_4b2ea0() {
    m0 = &data_1b8ea08;
    m1728.sub_04b0bb0();
    m1720->sub_04b1140();
    Owner* x20_1 = m1678;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_4b2ea0_1* x0_3 = m1260;
    m1230 = &data_1b52ef0;
    if ((void*)&m1240 != (void*)x0_3) {
        if (x0_3) {
            x0_3->v5();
        }
    } else {
        x0_3->v4();
    }
    Owner* x20_2 = m1228;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1218;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1208;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m11f8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m11e8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m11d8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m11c8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m11b8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m11a8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1198;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1188;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1178;
    if (x20_13) {
        x20_13->__release_shared();
    }
    m1168->sub_04afa00();
    Owner* x20_14 = m1158;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m1148;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m1138;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m1128;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m1118;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m1108;
    if (x20_19) {
        x20_19->__release_shared();
    }
    Owner* x20_20 = m10f8;
    if (x20_20) {
        x20_20->__release_shared();
    }
    Owner* x20_21 = m10e8;
    if (x20_21) {
        x20_21->__release_shared();
    }
    Owner* x20_22 = m10d8;
    if (x20_22) {
        x20_22->__release_shared();
    }
    Owner* x20_23 = m10c8;
    if (x20_23) {
        x20_23->__release_shared();
    }
    Owner* x20_24 = m10b8;
    if (x20_24) {
        x20_24->__release_shared();
    }
    Owner* x20_25 = m10a8;
    if (x20_25) {
        x20_25->__release_shared();
    }
    Owner* x20_26 = m1098;
    if (x20_26) {
        x20_26->__release_shared();
    }
    Owner* x20_27 = m1088;
    if (x20_27) {
        x20_27->__release_shared();
    }
    Owner* x20_28 = m1078;
    if (x20_28) {
        x20_28->__release_shared();
    }
    Owner* x20_29 = m1068;
    if (x20_29) {
        x20_29->__release_shared();
    }
    Owner* x20_30 = m1058;
    if (x20_30) {
        x20_30->__release_shared();
    }
    Owner* x20_31 = m1048;
    if (x20_31) {
        x20_31->__release_shared();
    }
    Owner* x20_32 = m1038;
    if (x20_32) {
        x20_32->__release_shared();
    }
    Owner* x20_33 = m1028;
    if (x20_33) {
        x20_33->__release_shared();
    }
    Owner* x20_34 = m1018;
    if (x20_34) {
        x20_34->__release_shared();
    }
    Owner* x20_35 = m1008;
    if (x20_35) {
        x20_35->__release_shared();
    }
    Owner* x20_36 = mff8;
    if (x20_36) {
        x20_36->__release_shared();
    }
    sub_04afa60();
}
}

namespace at_4b8a10 {
struct C_4b8a10_1;
struct C_4b8a10;
struct C_4b8a10_1 {
    void sub_04b9be0(unsigned);
};
struct C_4b8a10 {
    void sub_04afe60();
    void f_4b8a10();
    char _0[0x1230];
    C_4b8a10_1 m1230;
};
void C_4b8a10::f_4b8a10() {
    m1230.sub_04b9be0(12);
    sub_04afe60();
}
}

namespace at_4b8a40 {
struct C_4b8a40;
struct C_4b8a40_1;
struct C_4b8a40_2;
struct C_4b8a40 {
    void sub_001de40();
    void f_4b8a40();
    char _0[0x1718];
    C_4b8a40_1* m1718;
    C_4b8a40_2* m1720;
};
struct C_4b8a40_1 {
    void sub_04bb980();
};
struct C_4b8a40_2 {
    void sub_04b1140();
};
void sub_04b1140(void*);
LOCAL void C_4b8a40::f_4b8a40() {
    C_4b8a40_1* x0_1 = m1718;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_04bb980(); }();
        m1718 = nullptr;
        C_4b8a40_2* x0_2 = m1720;
        m1720 = nullptr;
        x0_2->sub_04b1140();
        sub_04b1140(nullptr);
    }
    sub_001de40();
}
}

namespace at_4ba9e0 {
struct C_4ba9e0_1;
struct C_4ba9e0;
struct C_4ba9e0_2;
struct C_4ba9e0_1 {
    void sub_04b9be0(unsigned);
};
struct C_4ba9e0 {
    void f_4ba9e0();
    char _0[0x1230];
    C_4ba9e0_1 m1230;
    char _1231[0x4df];
    int m1710;
    char _1714[0x4];
    C_4ba9e0_2* m1718;
};
struct C_4ba9e0_2 {
    void sub_04b1570(unsigned long, unsigned);
};
extern char data_1b8eeb8;
void C_4ba9e0::f_4ba9e0() {
    m1230.sub_04b9be0(13);
    m1718->sub_04b1570((unsigned long)&data_1b8eeb8 + ((long)m1710 << 4), 0);
}
}

namespace at_4bc8f0 {
struct C_4bc8f0;
struct C_4bc8f0_1;
struct C_4bc8f0_2;
struct C_4bc8f0 {
    void f_4bc8f0();
    char _0[0x1000];
    C_4bc8f0_1* m1000;
    char _1008[0x138];
    void* m1140;
    Owner* m1148;
    char _1150[0x484];
    unsigned short m15d4;
    char _15d6[0x8a];
    unsigned m1660;
    char _1664[0x1c];
    unsigned long m1680;
    char _1688[0x2c];
    unsigned m16b4;
    float m16b8;
    unsigned m16bc;
    unsigned m16c0;
};
struct C_4bc8f0_1 {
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
struct C_4bc8f0_2 {
    void* m0;
    Owner* m8;
};
void C_4bc8f0::f_4bc8f0() {
    C_4bc8f0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_4bc8f0_2 fr0;
    x0_1 = m1000;
    fr0.m0 = m1140;
    x8_2 = m1148;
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
    m16b4 = 0;
    m16b8 = 0.25f;
    m16c0 = m16bc;
    randomNext();
    m1680 = 0xa00003dcccccdul;
    m1660 = m1660 & 0xfffffff3 | 1;
    m15d4 = 120;
}
}

namespace at_4bca50 {
struct C_4bca50_1;
struct C_4bca50;
struct C_4bca50_1 {
    void sub_04b9be0(unsigned);
};
struct C_4bca50 {
    unsigned sub_04c64f0();
    unsigned sub_04c6790();
    void f_4bca50();
    char _0[0x1230];
    C_4bca50_1 m1230;
    char _1231[0x453];
    short m1684;
    short m1686;
};
void C_4bca50::f_4bca50() {
    if (sub_04c64f0() >> 0 & 1 || (int)m1684 < (int)m1686) {
        return;
    }
    if (sub_04c6790() >> 0 & 1) {
        m1230.sub_04b9be0(2);
        return;
    }
    m1230.sub_04b9be0(1);
}
}

namespace at_4bd830 {
struct C_4bd830;
struct C_4bd830_1;
struct C_4bd830_2;
struct C_4bd830 {
    void f_4bd830();
    char _0[0x1000];
    C_4bd830_1* m1000;
    char _1008[0xc8];
    void* m10d0;
    Owner* m10d8;
    char _10e0[0x580];
    unsigned m1660;
    char _1664[0x1c];
    unsigned long m1680;
    char _1688[0x2c];
    unsigned m16b4;
    float m16b8;
    char _16bc[0x8];
    unsigned m16c4;
};
struct C_4bd830_1 {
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
struct C_4bd830_2 {
    void* m0;
    Owner* m8;
};
void C_4bd830::f_4bd830() {
    C_4bd830_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_4bd830_2 fr0;
    x0_1 = m1000;
    fr0.m0 = m10d0;
    x8_2 = m10d8;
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
    m16b4 = 0;
    m16b8 = 0.25f;
    m16c4 = 49710272;
    m1660 = m1660 & 0xfffffffe;
    m1680 = 0x1500003d430c31ul;
}
}

namespace at_4bd950 {
struct C_4bd950_4;
struct C_4bd950;
struct C_4bd950_1;
struct C_4bd950_2;
struct C_4bd950_3;
struct C_4bd950_4 {
    V4 sub_04b9be0(unsigned) noexcept;
};
struct C_4bd950 {
    float sub_04c7fc0() noexcept;
    V4 f_4bd950() noexcept;
    char _0[0x80];
    C_4bd950_3* m80;
    char _88[0x11a8];
    C_4bd950_4 m1230;
    char _1231[0x453];
    short m1684;
    short m1686;
    char _1688[0x34];
    unsigned m16bc;
    unsigned m16c0;
    char _16c4[0xb8];
    unsigned char m177c;
};
struct C_4bd950_1 {
    V4 m0;
};
struct C_4bd950_2 {
    V4 sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_4bd950_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4bd950_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_4bd950_1 data_1cc6e10;
V4 C_4bd950::f_4bd950() noexcept {
    V4 q0;
    C_4bd950_1* x20_2;
    unsigned x8_6;
    if (m177c == 0) {
        C_4bd950_3* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x20_2 = &x20_1->mb0;
        } else {
            x20_2 = &data_1cc6e10;
        }
        V4 q0_1 = vOne(sub_04c7fc0());
        q0 = vSub(q0_1, x20_2->m0);
        if (vGet(vDot(q0, q0), 0) > 0.0f) {
            C_4bd950_2 fr8;
            fr8.m0 = 0;
            q0 = fr8.sub_00cbe70(vGet(q0, 0), vGet(q0, 2));
            x8_6 = fr8.m0;
        } else {
            x8_6 = m16bc;
        }
        m16c0 = x8_6;
    }
    if ((int)m1684 >= (int)m1686) {
        q0 = m1230.sub_04b9be0(4);
    }
    return q0;
}
}

namespace at_4bded0 {
struct C_4bded0;
struct C_4bded0_1;
struct C_4bded0 {
    void f_4bded0();
    char _0[0x1160];
    C_4bded0_1* m1160;
    char _1168[0x630];
    unsigned char m1798;
};
struct C_4bded0_1 {
    char _0[0x1c4];
    unsigned char m1c4;
    char _1c5[0xcf];
    unsigned char m294;
};
void C_4bded0::f_4bded0() {
    m1160->m1c4 = 1;
    m1160->m294 = 0;
    m1798 = 1;
}
}

namespace at_4bdef0 {
struct C_4bdef0;
struct C_4bdef0_1;
struct C_4bdef0_2;
struct C_4bdef0_3;
struct C_4bdef0 {
    void f_4bdef0();
    char _0[0x1000];
    C_4bdef0_1* m1000;
    char _1008[0xa8];
    void* m10b0;
    Owner* m10b8;
    char _10c0[0xa0];
    C_4bdef0_3* m1160;
    char _1168[0x4f8];
    unsigned m1660;
    char _1664[0x4c];
    float m16b0;
    unsigned m16b4;
    float m16b8;
    char _16bc[0x14];
    V4 m16d0;
};
struct C_4bdef0_1 {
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
struct C_4bdef0_2 {
    void* m0;
    Owner* m8;
};
struct C_4bdef0_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_4bdef0::f_4bdef0() {
    V4 q0_3;
    C_4bdef0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_4bdef0_2 fr0;
    x0_1 = m1000;
    fr0.m0 = m10b0;
    x8_2 = m10b8;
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
    m1160->m1c4 = 1;
    q0_3 = vMix(m16d0, vOne(0.0f), 0, 4, 2, 3);
    m16d0 = q0_3;
    m16b0 = vGet(vSqrt(vDots(q0_3, q0_3)), 0);
    m16b4 = 0;
    m16b8 = 0.15f;
    m1660 = m1660 & 0xfffffffe;
}
}

namespace at_4be030 {
struct C_4be030_2;
struct C_4be030;
struct C_4be030_1;
struct C_4be030_2 {
    void sub_04b9be0(unsigned);
};
struct C_4be030 {
    void f_4be030();
    char _0[0x1000];
    C_4be030_1* m1000;
    char _1008[0x228];
    C_4be030_2 m1230;
};
struct C_4be030_1 {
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
void C_4be030::f_4be030() {
    if (m1000->v23(0) >> 0 & 1) {
        m1230.sub_04b9be0(0);
        return;
    }
}
}

namespace at_4be080 {
struct C_4be080;
struct C_4be080_1;
struct C_4be080 {
    void f_4be080();
    char _0[0x1160];
    C_4be080_1* m1160;
};
struct C_4be080_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_4be080::f_4be080() {
    m1160->m1c4 = 1;
}
}

namespace at_4be4a0 {
struct C_4be4a0;
struct C_4be4a0_1;
struct C_4be4a0_2;
struct C_4be4a0 {
    void f_4be4a0();
    char _0[0x1190];
    C_4be4a0_1* m1190;
    char _1198[0x8];
    C_4be4a0_2* m11a0;
};
struct C_4be4a0_1 {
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
struct C_4be4a0_2 {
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
void C_4be4a0::f_4be4a0() {
    m1190->v21(0);
    m11a0->v21(0);
}
}

namespace at_4be8c0 {
struct C_4be8c0;
struct C_4be8c0_1;
struct C_4be8c0_2;
struct C_4be8c0_3;
struct C_4be8c0_4;
struct C_4be8c0_5;
struct C_4be8c0_6;
struct C_4be8c0_7;
struct C_4be8c0 {
    void f_4be8c0();
    char _0[0x1000];
    C_4be8c0_1* m1000;
    char _1008[0x58];
    void* m1060;
    Owner* m1068;
    char _1070[0x100];
    C_4be8c0_3* m1170;
    char _1178[0x8];
    C_4be8c0_5* m1180;
    char _1188[0x28];
    C_4be8c0_6* m11b0;
    char _11b8[0x18];
    C_4be8c0_2* m11d0;
    char _11d8[0x8];
    C_4be8c0_7* m11e0;
    char _11e8[0x478];
    unsigned m1660;
    char _1664[0x1c];
    unsigned long m1680;
    char _1688[0x2c];
    unsigned m16b4;
    float m16b8;
    unsigned m16bc;
    unsigned m16c0;
};
struct C_4be8c0_1 {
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
struct C_4be8c0_2 {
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
struct C_4be8c0_3 {
    void sub_10b4b00(float, float);
};
struct C_4be8c0_4 {
    void* m0;
    Owner* m8;
};
struct C_4be8c0_5 {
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
struct C_4be8c0_6 {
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
    virtual float v21(unsigned);
};
struct C_4be8c0_7 {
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
void C_4be8c0::f_4be8c0() {
    C_4be8c0_1* x0_1;
    C_4be8c0_2* x0_2;
    C_4be8c0_3* x0_6;
    Owner* x20_1;
    Owner* x8_2;
    C_4be8c0_4 fr0;
    x0_1 = m1000;
    fr0.m0 = m1060;
    x8_2 = m1068;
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
    m16b4 = 0;
    m16b8 = 0.25f;
    x0_2 = m11d0;
    m16c0 = m16bc;
    m1680 = 0x16800003b360b61ul;
    x0_2->v21(0);
    m11e0->v21(1);
    m1180->v21(0);
    m11b0->v21(0);
    x0_6 = m1170;
    m1660 = m1660 & 0xfffffffe;
    x0_6->sub_10b4b00(0.5f, 0.75f);
}
}

namespace at_4bea40 {
struct C_4bea40_3;
struct C_4bea40;
struct C_4bea40_1;
struct C_4bea40_2;
struct C_4bea40_3 {
    void sub_04b9be0(unsigned);
};
struct C_4bea40 {
    void f_4bea40();
    char _0[0x1000];
    C_4bea40_1* m1000;
    char _1008[0x48];
    void* m1050;
    Owner* m1058;
    char _1060[0x1d0];
    C_4bea40_3 m1230;
    char _1231[0x453];
    short m1684;
    short m1686;
};
struct C_4bea40_1 {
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
    virtual void v19();
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_4bea40_2 {
    void* m0;
    Owner* m8;
};
void C_4bea40::f_4bea40() {
    C_4bea40_1* x0_5;
    Owner* x20_1;
    Owner* x8_6;
    C_4bea40_2 fr0;
    if (!(m1000->v20() >> 0 & 1) && m1000->v23(0) >> 0 & 1) {
        x0_5 = m1000;
        fr0.m0 = m1050;
        x8_6 = m1058;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    if ((int)m1684 >= (int)m1686) {
        m1230.sub_04b9be0(9);
    }
}
}

namespace at_4beb80 {
struct C_4beb80;
struct C_4beb80_1;
struct C_4beb80_2;
struct C_4beb80_3;
struct C_4beb80_4;
struct C_4beb80_5;
struct C_4beb80 {
    void f_4beb80();
    char _0[0x1170];
    C_4beb80_1* m1170;
    char _1178[0x8];
    C_4beb80_2* m1180;
    char _1188[0x28];
    C_4beb80_3* m11b0;
    char _11b8[0x18];
    C_4beb80_4* m11d0;
    char _11d8[0x8];
    C_4beb80_5* m11e0;
};
struct C_4beb80_1 {
    void sub_10b4b00(float, float);
};
struct C_4beb80_2 {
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
struct C_4beb80_3 {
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
    virtual float v21(unsigned);
};
struct C_4beb80_4 {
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
struct C_4beb80_5 {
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
void C_4beb80::f_4beb80() {
    m11d0->v21(1);
    m11e0->v21(0);
    m1180->v21(1);
    m11b0->v21(1);
    m1170->sub_10b4b00(1.0f, 0.75f);
}
}

namespace at_4bec00 {
struct C_4bec00;
struct C_4bec00_1;
struct C_4bec00_2;
struct C_4bec00_3;
struct C_4bec00_4;
struct C_4bec00_5;
struct C_4bec00 {
    void f_4bec00();
    char _0[0x1000];
    C_4bec00_1* m1000;
    char _1008[0x38];
    void* m1040;
    Owner* m1048;
    char _1050[0x130];
    C_4bec00_4* m1180;
    char _1188[0x28];
    C_4bec00_5* m11b0;
    char _11b8[0x18];
    C_4bec00_2* m11d0;
    char _11d8[0x488];
    unsigned m1660;
    char _1664[0x1c];
    unsigned long m1680;
    char _1688[0x2c];
    unsigned m16b4;
    float m16b8;
};
struct C_4bec00_1 {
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
struct C_4bec00_2 {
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
struct C_4bec00_3 {
    void* m0;
    Owner* m8;
};
struct C_4bec00_4 {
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
struct C_4bec00_5 {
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
void C_4bec00::f_4bec00() {
    C_4bec00_1* x0_1;
    C_4bec00_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_4bec00_3 fr0;
    x0_1 = m1000;
    fr0.m0 = m1040;
    x8_2 = m1048;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c6_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c6.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m16b4 = 0;
    m16b8 = 0.25f;
    x0_2 = m11d0;
    m1680 = 0x3c00003c888889ul;
    x0_2->v21(0);
    m1180->v21(0);
    m11b0->v21(0);
    m1660 = m1660 & 0xfffffffe;
}
}

namespace at_4bef50 {
struct C_4bef50;
struct C_4bef50_1;
struct C_4bef50_2;
struct C_4bef50_3;
struct C_4bef50 {
    void f_4bef50();
    char _0[0x1180];
    C_4bef50_1* m1180;
    char _1188[0x28];
    C_4bef50_2* m11b0;
    char _11b8[0x18];
    C_4bef50_3* m11d0;
};
struct C_4bef50_1 {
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
struct C_4bef50_2 {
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
struct C_4bef50_3 {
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
void C_4bef50::f_4bef50() {
    m11d0->v21(1);
    m1180->v21(1);
    m11b0->v21(1);
}
}

namespace at_4befb0 {
struct C_4befb0;
struct C_4befb0_1;
struct C_4befb0_2;
struct C_4befb0_3;
struct C_4befb0_4;
struct C_4befb0_5;
struct C_4befb0 {
    void f_4befb0();
    char _0[0x1000];
    C_4befb0_1* m1000;
    char _1008[0x8];
    void* m1010;
    Owner* m1018;
    char _1020[0x160];
    C_4befb0_3* m1180;
    char _1188[0x28];
    C_4befb0_4* m11b0;
    char _11b8[0x58];
    C_4befb0_2* m1210;
    char _1218[0x448];
    unsigned m1660;
    char _1664[0x50];
    unsigned m16b4;
    float m16b8;
    unsigned m16bc;
    unsigned m16c0;
    char _16c4[0xcc];
    unsigned long m1790;
};
struct C_4befb0_1 {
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
struct C_4befb0_2 {
    void sub_00e84b0(unsigned, unsigned);
};
struct C_4befb0_3 {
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
struct C_4befb0_4 {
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
struct C_4befb0_5 {
    void* m0;
    Owner* m8;
};
void C_4befb0::f_4befb0() {
    C_4befb0_1* x0_1;
    C_4befb0_2* x0_2;
    C_4befb0_3* x0_3;
    C_4befb0_4* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x8_9;
    C_4befb0_5 fr0;
    x0_1 = m1000;
    fr0.m0 = m1010;
    x8_2 = m1018;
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
    m16b4 = 0;
    m16b8 = 0.25f;
    m16c0 = m16bc;
    x0_2 = m1210;
    x0_2->sub_00e84b0(0, 0);
    x8_9 = m1660 & 0xfffffffe;
    x0_3 = m1180;
    m1660 = x8_9;
    m1790 = 0x12c00003b5a740eul;
    x0_3->v21(0);
    x0_4 = m11b0;
    x0_4->v21(0);
}
}

namespace at_4bf100 {
struct C_4bf100_2;
struct C_4bf100;
struct C_4bf100_1;
struct C_4bf100_2 {
    void sub_04b9be0(unsigned);
};
struct C_4bf100 {
    void f_4bf100();
    char _0[0x1000];
    C_4bf100_1* m1000;
    char _1008[0x228];
    C_4bf100_2 m1230;
};
struct C_4bf100_1 {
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
void C_4bf100::f_4bf100() {
    if (m1000->v23(0) >> 0 & 1) {
        m1230.sub_04b9be0(9);
        return;
    }
}
}

namespace at_4bf150 {
struct C_4bf150;
struct C_4bf150_1;
struct C_4bf150_2;
struct C_4bf150 {
    void f_4bf150();
    char _0[0x1180];
    C_4bf150_1* m1180;
    char _1188[0x28];
    C_4bf150_2* m11b0;
};
struct C_4bf150_1 {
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
struct C_4bf150_2 {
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
void C_4bf150::f_4bf150() {
    m1180->v21(1);
    m11b0->v21(1);
}
}

namespace at_4bf190 {
struct C_4bf190;
struct C_4bf190_1;
struct C_4bf190_2;
struct C_4bf190_3;
struct C_4bf190 {
    void f_4bf190();
    char _0[0xff0];
    C_4bf190_3* mff0;
    char _ff8[0x8];
    C_4bf190_1* m1000;
    char _1008[0x138];
    void* m1140;
    Owner* m1148;
    char _1150[0x510];
    unsigned m1660;
    char _1664[0x50];
    unsigned m16b4;
    float m16b8;
    unsigned m16bc;
    unsigned m16c0;
};
struct C_4bf190_1 {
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
struct C_4bf190_2 {
    void* m0;
    Owner* m8;
};
struct C_4bf190_3 {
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
    virtual void v16(unsigned);
};
void C_4bf190::f_4bf190() {
    C_4bf190_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_4bf190_2 fr0;
    x0_1 = m1000;
    fr0.m0 = m1140;
    x8_2 = m1148;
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
    mff0->v16(0);
    m1660 = m1660 & 0xfffffffe;
    m16b4 = 0;
    m16b8 = 0.25f;
    m16c0 = m16bc;
}
}

namespace at_4bf2d0 {
struct C_4bf2d0 {
    void f_4bf2d0();
    char _0[0x1660];
    unsigned m1660;
};
void C_4bf2d0::f_4bf2d0() {
    m1660 = m1660 & 0xfffffffe;
}
}

namespace at_4bf2e0 {
struct C_4bf2e0;
struct C_4bf2e0_1;
struct C_4bf2e0_2;
struct C_4bf2e0_3;
struct C_4bf2e0 {
    void f_4bf2e0();
    char _0[0xff0];
    C_4bf2e0_3* mff0;
    char _ff8[0x8];
    C_4bf2e0_1* m1000;
    char _1008[0xe8];
    void* m10f0;
    Owner* m10f8;
};
struct C_4bf2e0_1 {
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
struct C_4bf2e0_2 {
    void* m0;
    Owner* m8;
};
struct C_4bf2e0_3 {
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
    virtual void v16(unsigned);
    virtual unsigned v17();
};
void C_4bf2e0::f_4bf2e0() {
    C_4bf2e0_1* x0_3;
    Owner* x20_1;
    Owner* x8_5;
    C_4bf2e0_2 fr0;
    if ((mff0->v17() & 255) != 1) {
        x0_3 = m1000;
        fr0.m0 = m10f0;
        x8_5 = m10f8;
        fr0.m8 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        mff0->v16(1);
    }
}
}

}
// family 0x04b0bb0 _ZN3per9at_4b0bb08C_4b0bb08f_4b0bb0Ev
// family 0x04b2ea0 _ZN3per9at_4b2ea08C_4b2ea08f_4b2ea0Ev
// family 0x04b8a10 _ZN3per9at_4b8a108C_4b8a108f_4b8a10Ev
// family 0x04b8a40 _ZN3per9at_4b8a408C_4b8a408f_4b8a40Ev
// family 0x04ba9e0 _ZN3per9at_4ba9e08C_4ba9e08f_4ba9e0Ev
// family 0x04bc8f0 _ZN3per9at_4bc8f08C_4bc8f08f_4bc8f0Ev
// family 0x04bca50 _ZN3per9at_4bca508C_4bca508f_4bca50Ev
// family 0x04bd830 _ZN3per9at_4bd8308C_4bd8308f_4bd830Ev
// family 0x04bd950 _ZN3per9at_4bd9508C_4bd9508f_4bd950Ev
// family 0x04bded0 _ZN3per9at_4bded08C_4bded08f_4bded0Ev
// family 0x04bdef0 _ZN3per9at_4bdef08C_4bdef08f_4bdef0Ev
// family 0x04be030 _ZN3per9at_4be0308C_4be0308f_4be030Ev
// family 0x04be080 _ZN3per9at_4be0808C_4be0808f_4be080Ev
// family 0x04be4a0 _ZN3per9at_4be4a08C_4be4a08f_4be4a0Ev
// family 0x04be8c0 _ZN3per9at_4be8c08C_4be8c08f_4be8c0Ev
// family 0x04bea40 _ZN3per9at_4bea408C_4bea408f_4bea40Ev
// family 0x04beb80 _ZN3per9at_4beb808C_4beb808f_4beb80Ev
// family 0x04bec00 _ZN3per9at_4bec008C_4bec008f_4bec00Ev
// family 0x04bef50 _ZN3per9at_4bef508C_4bef508f_4bef50Ev
// family 0x04befb0 _ZN3per9at_4befb08C_4befb08f_4befb0Ev
// family 0x04bf100 _ZN3per9at_4bf1008C_4bf1008f_4bf100Ev
// family 0x04bf150 _ZN3per9at_4bf1508C_4bf1508f_4bf150Ev
// family 0x04bf190 _ZN3per9at_4bf1908C_4bf1908f_4bf190Ev
// family 0x04bf2d0 _ZN3per9at_4bf2d08C_4bf2d08f_4bf2d0Ev
// family 0x04bf2e0 _ZN3per9at_4bf2e08C_4bf2e08f_4bf2e0Ev
