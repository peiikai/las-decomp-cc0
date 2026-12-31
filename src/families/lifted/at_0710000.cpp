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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_712050 {
struct C_712050;
struct C_712050_1;
struct C_712050_2;
struct C_712050_3;
struct C_712050 {
    void sub_0712160(void*);
    void f_712050(void* x1, C_712050_3* x2);
};
struct C_712050_1 {
    void sub_1057270(void*, void*);
};
struct C_712050_2 {
    void* m0;
    Owner* m8;
};
struct C_712050_3 {
    void* m0;
    Owner* m8;
};
void C_712050::f_712050(void* x1, C_712050_3* x2) {
    C_712050_1* x0_2;
    Owner* x19_2;
    HIDDEN bool x23_1;
    C_712050_2 fr0;
    x0_2 = (C_712050_1*)::operator new(256);
    x19_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_1 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x23_1 != 0) {
            ::operator delete(x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_1057270(x1, &fr0);
    x23_1 = 0;
    sub_0712160(x0_2);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_716cb0 {
struct C_716cb0_8;
struct C_716cb0_6;
struct C_716cb0_4;
struct C_716cb0_7;
struct C_716cb0_3;
struct C_716cb0;
struct C_716cb0_1;
struct C_716cb0_2;
struct C_716cb0_5;
struct C_716cb0_8 {
    void sub_027a450();
};
struct C_716cb0_6 {
    void sub_017cb80();
};
struct C_716cb0_4 {
    void sub_0188c60();
};
struct C_716cb0_7 {
};
struct C_716cb0_3 {
};
struct C_716cb0 {
    void sub_0715a60();
    void f_716cb0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_716cb0_3 m1000;
    char _1001[0x1f];
    C_716cb0_2* m1020;
    char _1028[0x2f8];
    C_716cb0_4 m1320;
    char _1321[0xb7];
    Owner* m13d8;
    char _13e0[0x8];
    Owner* m13e8;
    char _13f0[0x8];
    C_716cb0_5* m13f8;
    char _1400[0x8];
    Owner* m1408;
    char _1410[0x8];
    Owner* m1418;
    char _1420[0x8];
    Owner* m1428;
    char _1430[0x8];
    Owner* m1438;
    char _1440[0x8];
    Owner* m1448;
    char _1450[0x8];
    Owner* m1458;
    char _1460[0x50];
    C_716cb0_6 m14b0;
    char _14b1[0x1a7];
    Owner* m1658;
    char _1660[0x8];
    Owner* m1668;
    char _1670[0x8];
    Owner* m1678;
    char _1680[0x10];
    void* m1690;
    char _1698[0x8];
    C_716cb0_7 m16a0;
    char _16a1[0x1f];
    C_716cb0_1* m16c0;
    char _16c8[0x138];
    C_716cb0_8 m1800;
    char _1801[0x57];
    Owner* m1858;
};
struct C_716cb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_716cb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_716cb0_5 {
    void sub_0715a00();
};
extern char data_1b52ef0;
extern char data_1bb1d40;
void C_716cb0::f_716cb0() {
    Owner* x20_1 = m1858;
    m0 = &data_1bb1d40;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1800.sub_027a450();
    C_716cb0_1* x0_2 = m16c0;
    m1690 = &data_1b52ef0;
    if ((void*)&m16a0 != (void*)x0_2) {
        if (x0_2) {
            x0_2->v5();
        }
    } else {
        x0_2->v4();
    }
    Owner* x20_2 = m1678;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1668;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1658;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m14b0.sub_017cb80();
    Owner* x20_5 = m1458;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1448;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1438;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1428;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1418;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1408;
    if (x20_10) {
        x20_10->__release_shared();
    }
    m13f8->sub_0715a00();
    Owner* x20_11 = m13e8;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m13d8;
    if (x20_12) {
        x20_12->__release_shared();
    }
    m1320.sub_0188c60();
    C_716cb0_2* x0_6p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    sub_0715a60();
}
}

namespace at_718a40 {
struct C_718a40_6;
struct C_718a40_4;
struct C_718a40_3;
struct C_718a40;
struct C_718a40_1;
struct C_718a40_2;
struct C_718a40_5;
struct C_718a40_6 {
    void sub_07c3440(unsigned);
};
struct C_718a40_4 {
    void sub_0718e90(unsigned);
};
struct C_718a40_3 {
};
struct C_718a40 {
    void f_718a40();
    char _0[0x80];
    C_718a40_1* m80;
    char _88[0x1d8];
    C_718a40_3 m260;
    char _261[0xf];
    V4 m270;
    char _280[0xd70];
    C_718a40_4 mff0;
    char _ff1[0x41f];
    C_718a40_5* m1410;
    char _1418[0x8];
    C_718a40_2* m1420;
    char _1428[0x58];
    void* m1480;
    char _1488[0x4];
    unsigned m148c;
    unsigned m1490;
    char _1494[0xc];
    unsigned short m14a0;
    char _14a2[0x1e];
    C_718a40_6 m14c0;
    char _14c1[0x17f];
    unsigned char m1640;
    char _1641[0x7];
    unsigned char m1648;
    char _1649[0x217];
    unsigned char m1860;
    char _1861[0x33];
    unsigned short m1894;
    char _1896[0x2];
    unsigned m1898;
    char _189c[0x8];
    unsigned char m18a4;
    char _18a5[0x3];
    unsigned m18a8;
    char _18ac[0x10];
    unsigned char m18bc;
    char _18bd[0x3];
    Wide m18c0;
    void* m18d0;
    unsigned char m18d8;
    char _18d9[0x3];
    unsigned m18dc;
    unsigned m18e0;
    char _18e4[0x8];
    unsigned m18ec;
    unsigned char m18f0;
};
struct C_718a40_1 {
    void sub_0fb68e0(void*);
};
struct C_718a40_2 {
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
struct C_718a40_5 {
    char _0[0x2c0];
    void* m2c0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern char data_16f7654;
void C_718a40::f_718a40() {
    C_718a40_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_718a40_2* x0_2 = m1420;
    x0_2->v24();
    m1480 = nullptr;
    V4 q1_1 = m270;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, q1_1);
    unsigned long x8_16 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m148c = (unsigned)x8_16;
    m1490 = (unsigned)x8_16;
    m14a0 = 2816;
    if (m1648 != 0) {
        m1640 = 0;
        m14c0.sub_07c3440(0);
    }
    m1894 = 0;
    m18bc = 0;
    m1898 = 0;
    m1860 = 5;
    m18a4 = 0;
    m18a8 = 0;
    put16(m18c0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m18ec = 0;
    m18f0 = 0;
    m18d8 = 0;
    m18d0 = nullptr;
    *(void**)((char*)this + 6369) = nullptr;
    m18dc = 0;
    m18e0 = 0;
    m1410->m2c0 = &data_16f7654;
    mff0.sub_0718e90(0);
}
}

namespace at_719dc0 {
struct C_719dc0_1;
struct C_719dc0;
struct C_719dc0_2;
struct C_719dc0_1 {
    void sub_0718e90(unsigned);
};
struct C_719dc0 {
    void f_719dc0();
    char _0[0xff0];
    C_719dc0_1 mff0;
    char _ff1[0x3ef];
    C_719dc0_2* m13e0;
    char _13e8[0xb9];
    unsigned char m14a1;
};
struct C_719dc0_2 {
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
void C_719dc0::f_719dc0() {
    if (m14a1 != 11) {
        unsigned x0_2 = m13e0->v20();
        if (m13e0->v23(x0_2 & 1) >> 0 & 1) {
            mff0.sub_0718e90(3);
            return;
        }
        return;
    }
    mff0.sub_0718e90(3);
}
}

namespace at_719e30 {
struct C_719e30_1;
struct C_719e30_2;
struct C_719e30;
struct C_719e30_1 {
    void sub_07c35c0(void*, float);
};
struct C_719e30_2 {
};
struct C_719e30 {
    void f_719e30();
    char _0[0x14a0];
    unsigned short m14a0;
    char _14a2[0xe];
    C_719e30_1 m14b0;
    char _14b1[0x19f];
    C_719e30_2 m1650;
    char _1651[0x29b];
    float m18ec;
    unsigned char m18f0;
};
void C_719e30::f_719e30() {
    m14b0.sub_07c35c0(&m1650, 0.10000000149011612f);
    m14a0 = 2816;
    m18ec = 3.0000002f;
    m18f0 = 1;
}
}

namespace at_719e90 {
struct C_719e90_3;
struct C_719e90_2;
struct C_719e90_1;
struct C_719e90;
struct C_719e90_3 {
    void sub_07c3840();
};
struct C_719e90_2 {
    void sub_07c37f0(float);
};
struct C_719e90_1 {
    void sub_0718e90(unsigned);
};
struct C_719e90 {
    void f_719e90();
    char _0[0xff0];
    C_719e90_1 mff0;
    char _ff1[0x493];
    float m1484;
    float m1488;
    unsigned m148c;
    unsigned m1490;
    unsigned m1494;
    char _1498[0x8];
    unsigned char m14a0;
    char _14a1[0xf];
    C_719e90_2 m14b0;
    char _14b1[0xf];
    C_719e90_3 m14c0;
    char _14c1[0x17f];
    unsigned char m1640;
    char _1641[0x7];
    unsigned char m1648;
    char _1649[0x2a3];
    float m18ec;
    unsigned char m18f0;
};
void C_719e90::f_719e90() {
    if (m1648 != 0) {
        m14c0.sub_07c3840();
        if (m1640 != 0) {
            if (!((unsigned long)m14a0 >> 0 & 1)) {
                unsigned x8_8 = m1490;
                unsigned t2 = m148c;
                unsigned x8_9 = x8_8 - t2;
                if ((int)((int)(x8_8 - t2) < 0 ? -x8_9 : x8_9) <= (int)m1494) {
                    m1484 = 0.15f;
                    m1488 = 0.1f;
                }
            } else {
                if (m18ec > 0.5f) {
                    m18ec = 0.5f;
                    m18f0 = 1;
                }
            }
            if (m18ec <= 0.0f) {
                m14b0.sub_07c37f0(0.10000000149011612f);
                m1484 = 0.0f;
                m1488 = 0.1f;
            }
            return;
        }
        mff0.sub_0718e90(0);
        return;
    }
    mff0.sub_0718e90(0);
}
}

namespace at_719f80 {
struct C_719f80_8;
struct C_719f80;
struct C_719f80_1;
struct C_719f80_2;
struct C_719f80_3;
struct C_719f80_4;
struct C_719f80_5;
struct C_719f80_6;
struct C_719f80_7;
struct C_719f80_8 {
    void sub_07c4500(unsigned) noexcept;
};
struct C_719f80 {
    void f_719f80() noexcept;
    char _0[0x80];
    C_719f80_5* m80;
    char _88[0x1368];
    C_719f80_3* m13f0;
    C_719f80_4* m13f8;
    char _1400[0x10];
    C_719f80_7* m1410;
    char _1418[0x6c];
    unsigned m1484;
    float m1488;
    char _148c[0x15];
    unsigned char m14a1;
    char _14a2[0x1ee];
    C_719f80_8 m1690;
    char _1691[0x1cf];
    unsigned char m1860;
    char _1861[0x3];
    unsigned m1864;
    float m1868;
    float m186c;
    float m1870;
    float m1874;
    unsigned m1878;
    char _187c[0x18];
    unsigned short m1894;
    char _1896[0x2];
    unsigned m1898;
    char _189c[0x8];
    unsigned char m18a4;
    char _18a5[0x3];
    unsigned m18a8;
    float m18ac;
    float m18b0;
    unsigned m18b4;
    float m18b8;
    unsigned char m18bc;
    char _18bd[0x17];
    float m18d4;
};
struct C_719f80_1 {
    V4 m0;
};
struct C_719f80_2 {
    void sub_071d930() noexcept;
    C_719f80_3* m0;
    C_719f80_4* m8;
};
struct C_719f80_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_719f80_4 {
    void sub_0715a00() noexcept;
};
struct C_719f80_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_719f80_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_719f80_6 {
    float m0;
};
struct C_719f80_7 {
    char _0[0x2c0];
    void* m2c0;
};
extern char data_16f76d8;
extern C_719f80_1 data_1cc6e10;
extern C_719f80_6 data_1cc6e7c;
void C_719f80::f_719f80() noexcept {
    C_719f80_1* x8_7;
    C_719f80_2 fr0;
    m1410->m2c0 = &data_16f76d8;
    C_719f80_3* x8_801 = m13f0;
    C_719f80_4* x20_1 = m13f8;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    fr0.sub_071d930();
    x20_1->sub_0715a00();
    m13f0->m1c4 = 0;
    C_719f80_5* x20_2 = m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x8_7 = &x20_2->mb0;
    } else {
        x8_7 = &data_1cc6e10;
    }
    m18d4 = vGet(x8_7->m0, 1);
    m1864 = 0;
    m1868 = 30.f;
    m186c = 1.0f;
    m1870 = 3.2f;
    m1874 = 1.0f;
    m1878 = 0;
    m1484 = 0;
    m1488 = 1.0f;
    m1898 = 0;
    m1860 = 5;
    m1894 = 1;
    m18bc = 1;
    m18ac = 30.f;
    m18b0 = 1.0f;
    float s1_1 = data_1cc6e7c.m0;
    m18b4 = 0;
    m18b8 = 30.0f / s1_1;
    m18a4 = 1;
    m18a8 = 0;
    m1690.sub_07c4500(1);
    m14a1 = 11;
}
}

namespace at_71a0d0 {
struct C_71a0d0_5;
struct C_71a0d0_3;
struct C_71a0d0;
struct C_71a0d0_1;
struct C_71a0d0_2;
struct C_71a0d0_4;
struct C_71a0d0_5 {
};
struct C_71a0d0_3 {
};
struct C_71a0d0 {
    void f_71a0d0();
    char _0[0xff0];
    C_71a0d0_3 mff0;
    char _ff1[0x3ff];
    C_71a0d0_4* m13f0;
    char _13f8[0x288];
    C_71a0d0_5 m1680;
    char _1681[0x1c];
    unsigned char m169d;
    char _169e[0x1f6];
    unsigned char m1894;
    unsigned char m1895;
    char _1896[0x2];
    unsigned m1898;
    char _189c[0x8];
    unsigned char m18a4;
    char _18a5[0x3];
    unsigned m18a8;
};
struct C_71a0d0_1 {
    unsigned sub_07c4680();
};
struct C_71a0d0_2 {
    void sub_0718e90(unsigned);
};
struct C_71a0d0_4 {
    char _0[0x288];
    unsigned char m288;
};
void C_71a0d0::f_71a0d0() {
    C_71a0d0_1* ad0 = (C_71a0d0_1*)&m1680;
    C_71a0d0_2* ad1 = (C_71a0d0_2*)&mff0;
    if (m169d == 3 && m1894 != 0 && m13f0->m288 != 0) {
        m1895 = 1;
        m1898 = 0;
        m18a4 = 0;
        m18a8 = 0;
    }
    if (ad0->sub_07c4680() >> 0 & 1) {
        return;
    }
    ad1->sub_0718e90(5);
}
}

namespace at_71a160 {
struct C_71a160;
struct C_71a160_1;
struct C_71a160_2;
struct C_71a160 {
    void sub_071d790(unsigned, float);
    void f_71a160();
    char _0[0x13f0];
    C_71a160_1* m13f0;
    char _13f8[0x18];
    C_71a160_2* m1410;
    char _1418[0x6c];
    unsigned m1484;
    float m1488;
    char _148c[0x458];
    float m18e4;
    unsigned char m18e8;
};
struct C_71a160_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_71a160_2 {
    char _0[0x2c0];
    void* m2c0;
};
extern char data_16f76d8;
void C_71a160::f_71a160() {
    m1410->m2c0 = &data_16f76d8;
    m13f0->m1c4 = 1;
    m1484 = 0;
    m1488 = 0.5f;
    sub_071d790(8, 0.10000000149011612f);
    if (m18e4 <= 0.0f) {
        m18e4 = 2.0f;
        m18e8 = 1;
    }
}
}

namespace at_71a1d0 {
struct C_71a1d0_2;
struct C_71a1d0;
struct C_71a1d0_1;
struct C_71a1d0_3;
struct C_71a1d0_2 {
    void sub_0718e90(unsigned);
};
struct C_71a1d0 {
    void f_71a1d0();
    char _0[0xff0];
    C_71a1d0_2 mff0;
    char _ff1[0x42f];
    C_71a1d0_3* m1420;
    char _1428[0x4bc];
    float m18e4;
    unsigned char m18e8;
};
struct C_71a1d0_1 {
    float m0;
};
struct C_71a1d0_3 {
    char _0[0xcc];
    unsigned short mcc;
};
extern C_71a1d0_1 data_1cc6e88;
void C_71a1d0::f_71a1d0() {
    float s0_1 = m18e4;
    if (!(s0_1 <= 0.0f)) {
        if (m18e8 == 0) {
            return;
        }
        float s0_2 = s0_1 - data_1cc6e88.m0;
        m18e4 = (s0_2 < 0.0f ? 0.0f : s0_2);
        return;
    }
    m1420->mcc = 0;
    mff0.sub_0718e90(6);
}
}

namespace at_71a220 {
struct C_71a220;
struct C_71a220_1;
struct C_71a220 {
    void f_71a220();
    char _0[0x1420];
    C_71a220_1* m1420;
};
struct C_71a220_1 {
    char _0[0xcc];
    unsigned short mcc;
};
void C_71a220::f_71a220() {
    m1420->mcc = 0;
}
}

namespace at_71a230 {
struct C_71a230;
struct C_71a230_1;
struct C_71a230_2;
struct C_71a230_3;
struct C_71a230_4;
struct C_71a230 {
    void sub_071d790(unsigned, float);
    void f_71a230();
    char _0[0x13f0];
    C_71a230_3* m13f0;
    C_71a230_4* m13f8;
    char _1400[0x10];
    C_71a230_2* m1410;
    char _1418[0x6c];
    unsigned m1484;
    float m1488;
};
struct C_71a230_1 {
    void sub_071d6e0();
    C_71a230_3* m0;
    C_71a230_4* m8;
};
struct C_71a230_2 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_71a230_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_71a230_4 {
    void sub_0715a00();
};
extern char data_16f7654;
void C_71a230::f_71a230() {
    C_71a230_1 fr0;
    C_71a230_2* x9_1 = m1410;
    x9_1->m2c0 = &data_16f7654;
    C_71a230_3* x8_3 = m13f0;
    C_71a230_4* x20_1 = m13f8;
    fr0.m0 = x8_3;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    fr0.sub_071d6e0();
    x20_1->sub_0715a00();
    m13f0->m1c4 = 1;
    m1484 = 0;
    m1488 = 0.5f;
    sub_071d790(9, 0.10000000149011612f);
}
}

namespace at_71a2d0 {
struct C_71a2d0_1;
struct C_71a2d0;
struct C_71a2d0_2;
struct C_71a2d0_1 {
    void sub_0718e90(unsigned);
};
struct C_71a2d0 {
    void f_71a2d0();
    char _0[0xff0];
    C_71a2d0_1 mff0;
    char _ff1[0x3ef];
    C_71a2d0_2* m13e0;
    char _13e8[0xb9];
    unsigned char m14a1;
};
struct C_71a2d0_2 {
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
void C_71a2d0::f_71a2d0() {
    if (m14a1 != 11) {
        unsigned x0_2 = m13e0->v20();
        if (m13e0->v23(x0_2 & 1) >> 0 & 1) {
            mff0.sub_0718e90(0);
            return;
        }
        return;
    }
    mff0.sub_0718e90(0);
}
}

namespace at_71ac40 {
struct C_71ac40_0;
struct C_71ac40_1;
struct C_71ac40_2;
struct C_71ac40_7;
struct C_71ac40_3;
struct C_71ac40_8;
struct C_71ac40_4;
struct C_71ac40_5;
struct C_71ac40_6;
struct C_71ac40_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_71ac40_3* m0;
    C_71ac40_4* m8;
    char _10[0x10];
    C_71ac40_6* m20;
    char _28[0x8];
};
struct C_71ac40_1 {
    void* m0;
    unsigned long m8;
};
struct C_71ac40_2 {
    C_71ac40_3* m0;
    C_71ac40_4* m8;
    char _10[0x10];
    C_71ac40_5* m20;
    char _28[0x8];
};
struct C_71ac40_7 {
};
struct C_71ac40_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_71ac40_7 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
    unsigned char mcf;
    char _d0[0x4];
    unsigned char md4;
    char _d5[0x1];
    unsigned char md6;
    unsigned char md7;
    unsigned char md8;
    unsigned char md9;
    char _da[0x97];
    unsigned char m171;
};
struct C_71ac40_8 {
};
struct C_71ac40_4 {
    char _0[0x13e0];
    C_71ac40_8 m13e0;
    char _13e1[0x3f];
    C_71ac40_3* m1420;
    C_71ac40_4* m1428;
    char _1430[0x10];
    void* m1440;
    Owner* m1448;
};
struct C_71ac40_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_71ac40_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void sub_071af20(void*, void*, void*);
extern C_71ac40_3 data_16b8951;
extern char data_16e3017;
extern char data_16f762c;
extern C_71ac40_3 data_1bb2210;
void f_71ac40(C_71ac40_4* x0) {
    C_71ac40_0 fr40;
    C_71ac40_1 fr30;
    C_71ac40_2 fr0;
    fr30.m0 = &data_16e3017;
    fr30.m8 = 23;
    fr40.sub_0169080(x0, &fr30, &data_16f762c);
    C_71ac40_3* x8_4 = fr40.m0;
    C_71ac40_4* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_71ac40_4* x20_1 = x0->m1428;
    x0->m1420 = x8_4;
    x0->m1428 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_71ac40_4* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    C_71ac40_3* x8_5 = x0->m1420;
    x8_5->md4 = 7;
    x8_5->mca = x8_5->mca & 0xffffffbf;
    C_71ac40_3* x8_6 = x0->m1420;
    x8_6->md6 = 8;
    x8_6->mca = x8_6->mca & 0xfffffeff;
    C_71ac40_3* x8_7 = x0->m1420;
    x8_7->md9 = 9;
    x8_7->mca = x8_7->mca & 0xfffff7ff;
    C_71ac40_3* x8_8 = x0->m1420;
    x8_8->md7 = 10;
    x8_8->mca = x8_8->mca & 0xfffffdff;
    C_71ac40_3* x8_9 = x0->m1420;
    x8_9->md8 = 11;
    x8_9->mca = x8_9->mca & 0xfffffbff;
    C_71ac40_3* x8_10 = x0->m1420;
    x8_10->mcf = 12;
    x8_10->mca = x8_10->mca & 0xfffffffd;
    C_71ac40_3* x8_11 = x0->m1420;
    x8_11->mca = x8_11->mca | 8;
    C_71ac40_3* x8_12 = x0->m1420;
    x8_12->mca = x8_12->mca | 16;
    C_71ac40_3* x8_13 = x0->m1420;
    x8_13->mca = x8_13->mca | 128;
    C_71ac40_3* x8_14 = x0->m1420;
    x8_14->mca = x8_14->mca | 32;
    x0->m1420->m171 = 0;
    void* x1_2 = &x0->m1420->m80;
    fr0.m0 = &data_1bb2210;
    fr0.m8 = x0;
    fr0.m20 = (C_71ac40_5*)&fr0;
    fr40.m20 = (C_71ac40_6*)&fr40;
    fr40.m0 = &data_1bb2210;
    fr40.m8 = x0;
    fr40.sub_0169730(x1_2);
    C_71ac40_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_71ac40_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_71ac40_3* x8_22 = x0->m1420;
    void* x10_2 = x0->m1440;
    Owner* x9_30 = x0->m1448;
    if (x9_30) {
        x9_30->__add_shared();
    }
    Owner* x20_4 = x8_22->m60;
    x8_22->m58 = x10_2;
    x8_22->m60 = x9_30;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr40.m0 = &data_16b8951;
    fr40.m8 = (C_71ac40_4*)6;
    sub_071af20(x0, &fr40, &x0->m13e0);
}
}

namespace at_71d9e0 {
struct C_71d9e0;
struct C_71d9e0_1;
struct C_71d9e0_2;
struct C_71d9e0_3;
struct C_71d9e0_4;
struct C_71d9e0 {
    void f_71d9e0(C_71d9e0_4* x1) noexcept;
    char _0[0x80];
    C_71d9e0_3* m80;
    char _88[0x1404];
    unsigned m148c;
    unsigned m1490;
};
struct C_71d9e0_1 {
    V4 m0;
};
struct C_71d9e0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_71d9e0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_71d9e0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_71d9e0_4 {
    V4 m0;
};
extern C_71d9e0_1 data_1cc6e10;
void C_71d9e0::f_71d9e0(C_71d9e0_4* x1) noexcept {
    C_71d9e0_1* x8_2;
    unsigned x8_3;
    C_71d9e0_3* x21_1 = m80;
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
        C_71d9e0_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m148c;
    }
    m1490 = x8_3;
}
}

namespace at_71da80 {
struct C_71da80;
struct C_71da80_1;
struct C_71da80_4;
struct C_71da80_2;
struct C_71da80_3;
struct C_71da80_5;
struct C_71da80 {
    unsigned f_71da80();
    char _0[0x80];
    C_71da80_2* m80;
    char _88[0x28];
    unsigned mb0;
};
struct C_71da80_1 {
    char _0[0x4b8];
    C_71da80_5* m4b8;
    Owner* m4c0;
};
struct C_71da80_4 {
    V4 m0;
};
struct C_71da80_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_71da80_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_71da80_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_71da80_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_71da80_5 {
    char _0[0x80];
    C_71da80_3* m80;
    char _88[0x28];
    unsigned mb0;
};
void sub_0007370();
void sub_001bcf0();
extern C_71da80_4 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_71da80::f_71da80() {
    V4 q0_2;
    float s1_2;
    float s2_1;
    float s3_1;
    C_71da80_1* x19_1;
    Owner* x19_2;
    C_71da80_2* x20_2;
    unsigned x20_3;
    C_71da80_3* x21_2;
    C_71da80_4* x21_3;
    C_71da80_5* x8_1;
    C_71da80_4* x8_4;
    unsigned x9_2;
    x19_1 = (C_71da80_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_1 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x8_1) {
        x9_2 = mb0;
        if (x9_2 == 0xffffffff || x9_2 == x8_1->mb0) {
            x21_2 = x8_1->m80;
            if (x21_2) {
                if (x21_2->me0 != 0) {
                    [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
                }
                x21_3 = &x21_2->mb0;
            } else {
                x21_3 = &data_1cc6e10;
            }
            x20_2 = m80;
            if (!x20_2) {
                x8_4 = &data_1cc6e10;
            } else {
                if (x20_2->me0 != 0) {
                    [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
                }
                x8_4 = &x20_2->mb0;
            }
            q0_2 = vSub(x21_3->m0, x8_4->m0);
            s2_1 = __builtin_fabsf(vGet(q0_2, 0));
            s1_2 = vGet(q0_2, 2);
            s3_1 = __builtin_fabsf(s1_2);
            if (!(s2_1 <= s3_1)) {
                if (s3_1 <= 0.8999999761581421f) {
                    x20_3 = (vGet(q0_2, 0) < 0.0f ? 2 : 1);
                } else {
L71db54:;
                    x20_3 = 0;
                }
            } else {
                if (!(s2_1 <= 0.8999999761581421f)) {
                    goto L71db54;
                }
                x20_3 = (s1_2 < 0.0f ? 4 : 3);
            }
        } else {
            goto L71db54;
        }
    } else {
        goto L71db54;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_3;
}
}

}
// family 0x0712050 _ZN3per9at_7120508C_7120508f_712050EPvPNS0_10C_712050_3E
// family 0x0716cb0 _ZN3per9at_716cb08C_716cb08f_716cb0Ev
// family 0x0718a40 _ZN3per9at_718a408C_718a408f_718a40Ev
// family 0x0719dc0 _ZN3per9at_719dc08C_719dc08f_719dc0Ev
// family 0x0719e30 _ZN3per9at_719e308C_719e308f_719e30Ev
// family 0x0719e90 _ZN3per9at_719e908C_719e908f_719e90Ev
// family 0x0719f80 _ZN3per9at_719f808C_719f808f_719f80Ev
// family 0x071a0d0 _ZN3per9at_71a0d08C_71a0d08f_71a0d0Ev
// family 0x071a160 _ZN3per9at_71a1608C_71a1608f_71a160Ev
// family 0x071a1d0 _ZN3per9at_71a1d08C_71a1d08f_71a1d0Ev
// family 0x071a220 _ZN3per9at_71a2208C_71a2208f_71a220Ev
// family 0x071a230 _ZN3per9at_71a2308C_71a2308f_71a230Ev
// family 0x071a2d0 _ZN3per9at_71a2d08C_71a2d08f_71a2d0Ev
// family 0x071ac40 _ZN3per9at_71ac408f_71ac40EPNS0_10C_71ac40_4E
// family 0x071d9e0 _ZN3per9at_71d9e08C_71d9e08f_71d9e0EPNS0_10C_71d9e0_4E
// family 0x071da80 _ZN3per9at_71da808C_71da808f_71da80Ev
