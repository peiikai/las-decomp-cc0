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
namespace at_3507e0 {
struct C_3507e0_3;
struct C_3507e0_2;
struct C_3507e0;
struct C_3507e0_1;
struct C_3507e0_4;
struct C_3507e0_3 {
    void sub_0350850(unsigned);
};
struct C_3507e0_2 {
};
struct C_3507e0 {
    void f_3507e0();
    char _0[0x80];
    C_3507e0_1* m80;
    char _88[0x1d8];
    C_3507e0_2 m260;
    char _261[0xd8f];
    C_3507e0_3 mff0;
    char _ff1[0x457];
    C_3507e0_4* m1448;
    char _1450[0x330];
    unsigned char m1780;
    char _1781[0x33];
    unsigned short m17b4;
    char _17b6[0x2];
    unsigned m17b8;
    char _17bc[0x8];
    unsigned char m17c4;
    char _17c5[0x3];
    unsigned m17c8;
    char _17cc[0x10];
    unsigned char m17dc;
};
struct C_3507e0_1 {
    void sub_0fb68e0(void*);
};
struct C_3507e0_4 {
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
void C_3507e0::f_3507e0() {
    m1448->v24();
    C_3507e0_1* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb68e0(&m260);
    }
    m17b4 = 0;
    m17dc = 0;
    m17b8 = 0;
    m1780 = 5;
    m17c4 = 0;
    m17c8 = 0;
    mff0.sub_0350850(0);
}
}

namespace at_351cd0 {
struct C_351cd0;
struct C_351cd0_1;
struct C_351cd0_2;
struct C_351cd0_3;
struct C_351cd0 {
    float f_351cd0();
    char _0[0x1440];
    float m1440;
    unsigned short m1444;
    unsigned short m1446;
    char _1448[0x20];
    C_351cd0_1* m1468;
    char _1470[0x28];
    void* m1498;
    Owner* m14a0;
    char _14a8[0xbc];
    unsigned m1564;
    float m1568;
};
struct C_351cd0_1 {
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
struct C_351cd0_2 {
    void* m0;
    Owner* m8;
};
struct C_351cd0_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_351cd0_3 data_1c341f8;
float C_351cd0::f_351cd0() {
    float s0_3;
    C_351cd0_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    unsigned x8_10;
    Owner* x8_2;
    unsigned x9_10;
    unsigned x9_6;
    unsigned x9_7;
    C_351cd0_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m1498;
    x8_2 = m14a0;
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
    m1564 = 0;
    m1568 = 0.15f;
    x9_6 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_7 = x9_6 ^ x9_6 << 11;
    x9_10 = x9_7 ^ x9_7 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_10;
    x8_10 = (x9_10 & 15) + 45;
    s0_3 = 1.0f / (float)(int)x8_10;
    m1446 = x8_10;
    m1440 = s0_3;
    m1444 = 0;
    return s0_3;
}
}

namespace at_351e20 {
struct C_351e20_2;
struct C_351e20;
struct C_351e20_1;
struct C_351e20_3;
struct C_351e20_2 {
    void sub_0350850(unsigned);
};
struct C_351e20 {
    void f_351e20();
    char _0[0xff0];
    C_351e20_2 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
    C_351e20_3* m1448;
};
struct C_351e20_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_351e20_3 {
    unsigned sub_00ef660(unsigned, float);
};
extern C_351e20_1 data_1c341f8;
void C_351e20::f_351e20() {
    if ((int)m1444 < (int)m1446) {
        unsigned x8_2 = m1448->sub_00ef660(1372003360, 4.5f) & 255;
        if (x8_2 != 2) {
            if (x8_2 != 1) {
                return;
            }
            mff0.sub_0350850(3);
            return;
        }
        if ((int)m1444 >= 46) {
            mff0.sub_0350850(2);
            return;
        }
        return;
    }
    unsigned x9_2 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_3 = x9_2 ^ x9_2 << 11;
    unsigned x9_6 = x9_3 ^ x9_3 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_6;
    mff0.sub_0350850(((x9_6 & 7) == 0 ? 4 : 1));
}
}

namespace at_3529a0 {
struct C_3529a0_1;
struct C_3529a0;
struct C_3529a0_1 {
    void sub_0350850(unsigned);
};
struct C_3529a0 {
    void f_3529a0();
    char _0[0xff0];
    C_3529a0_1 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
    char _1448[0x124];
    unsigned m156c;
    unsigned m1570;
};
LOCAL void C_3529a0::f_3529a0() {
    unsigned t1 = m156c;
    unsigned t2 = m1570;
    unsigned x8_2 = t1 - t2;
    if (((int)(t1 - t2) < 0 ? -x8_2 : x8_2) < 59652324 || (int)m1444 >= (int)m1446) {
        mff0.sub_0350850(4);
        return;
    }
}
}

namespace at_3529f0 {
struct C_3529f0 {
    void f_3529f0();
    char _0[0x157c];
    unsigned char m157c;
};
void C_3529f0::f_3529f0() {
    m157c = 1;
}
}

namespace at_352a00 {
struct C_352a00;
struct C_352a00_1;
struct C_352a00_2;
struct C_352a00 {
    void f_352a00();
    char _0[0x1468];
    C_352a00_1* m1468;
    char _1470[0x8];
    void* m1478;
    Owner* m1480;
    char _1488[0xdc];
    unsigned m1564;
    float m1568;
};
struct C_352a00_1 {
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
struct C_352a00_2 {
    void* m0;
    Owner* m8;
};
void C_352a00::f_352a00() {
    C_352a00_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_352a00_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m1478;
    x8_2 = m1480;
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
    m1564 = 0;
    m1568 = 0.5f;
}
}

namespace at_353d40 {
struct C_353d40;
struct C_353d40_1;
struct C_353d40_2;
struct C_353d40_3;
struct C_353d40_4;
struct C_353d40 {
    void f_353d40();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x142c];
    C_353d40_2* m14d8;
    Owner* m14e0;
    C_353d40_3* m14e8;
    char _14f0[0x8];
    C_353d40_4* m14f8;
    char _1500[0x94];
    float m1594;
    unsigned char m1598;
};
struct C_353d40_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_353d40_2 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_353d40_3 {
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
struct C_353d40_4 {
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
void C_353d40::f_353d40() {
    C_353d40_1 fr0;
    m14e8->v21(1);
    m14f8->v21(1);
    m14d8->m1c4 = 1;
    C_353d40_2* x0_3 = m14d8;
    Owner* x20_2 = m14e0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x0_3) {
        unsigned x8_7 = ma8;
        fr0.m0 = 0x91f737c8;
        fr0.m4 = x8_7;
        fr0.m8 = nullptr;
        x0_3->v18(&fr0);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1594 = 0.1f;
    m1598 = 1;
}
}

namespace at_359040 {
struct C_359040_4;
struct C_359040_3;
struct C_359040;
struct C_359040_1;
struct C_359040_2;
struct C_359040_4 {
    void sub_015c960();
};
struct C_359040_3 {
};
struct C_359040 {
    void sub_0357df0();
    void f_359040();
    void* m0;
    char _8[0xff0];
    C_359040_2* mff8;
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
    void* m1090;
    char _1098[0x8];
    C_359040_3 m10a0;
    char _10a1[0x1f];
    C_359040_1* m10c0;
    char _10c8[0x310];
    Owner* m13d8;
    char _13e0[0x8];
    Owner* m13e8;
    C_359040_4 m13f0;
};
struct C_359040_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_359040_2 {
    void sub_0357d90();
};
extern char data_1b52ef0;
extern char data_1b7b1f0;
void C_359040::f_359040() {
    m0 = &data_1b7b1f0;
    m13f0.sub_015c960();
    Owner* x20_1 = m13e8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m13d8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_359040_1* x0_2 = m10c0;
    m1090 = &data_1b52ef0;
    if ((void*)&m10a0 != (void*)x0_2) {
        if (x0_2) {
            x0_2->v5();
        }
    } else {
        x0_2->v4();
    }
    Owner* x20_3 = m1088;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1078;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1068;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1058;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1048;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1038;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1028;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1018;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1008;
    if (x20_11) {
        x20_11->__release_shared();
    }
    mff8->sub_0357d90();
    sub_0357df0();
}
}

namespace at_3593c0 {
struct C_3593c0;
struct C_3593c0_1;
struct C_3593c0_2;
struct C_3593c0_3;
struct C_3593c0 {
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
    void sub_035a230();
    void sub_035a430();
    void sub_035a6e0();
    void sub_035aa10();
    void sub_035abc0(void*);
    void sub_035b140(void*);
    void sub_035b780(void*);
    void sub_035bac0();
    void sub_035bc30();
    void sub_035be70(void*);
    void sub_035c240(void*);
    void f_3593c0();
    void* m8;
    void* m10;
};
struct C_3593c0_1 {
    void sub_0357180();
};
struct C_3593c0_2 {
    void sub_0359980(void*, void*);
    void* m0;
    C_3593c0_1* m8;
};
struct C_3593c0_3 {
    void* m0;
    C_3593c0_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_3593c0::f_3593c0() {
    C_3593c0_1* x19_1;
    void* x1_1;
    C_3593c0_1* x21_1;
    void* x2_1;
    C_3593c0_2 fr10;
    C_3593c0_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_0359980(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_0357180();
    sub_035a230();
    sub_035a430();
    sub_035a6e0();
    sub_035aa10();
    sub_035abc0(&fr0);
    sub_035b140(&fr0);
    sub_035b780(&fr0);
    sub_035bac0();
    sub_035bc30();
    sub_035be70(&fr0);
    sub_035c240(&fr0);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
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
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_359650 {
struct C_359650_7;
struct C_359650_6;
struct C_359650;
struct C_359650_1;
struct C_359650_2;
struct C_359650_3;
struct C_359650_4;
struct C_359650_5;
struct C_359650_7 {
    void sub_03597c0(unsigned);
};
struct C_359650_6 {
};
struct C_359650 {
    void f_359650();
    char _0[0x80];
    C_359650_4* m80;
    Owner* m88;
    char _90[0x1d0];
    C_359650_6 m260;
    char _261[0xd8f];
    C_359650_5* mff0;
    char _ff8[0x68];
    C_359650_1* m1060;
    char _1068[0x8];
    C_359650_2* m1070;
    char _1078[0x18];
    C_359650_7 m1090;
    char _1091[0x32f];
    unsigned char m13c0;
    char _13c1[0x1f];
    C_359650_3* m13e0;
    char _13e8[0xa8];
    unsigned char m1490;
};
struct C_359650_1 {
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
struct C_359650_2 {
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
struct C_359650_3 {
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
struct C_359650_4 {
    void sub_0fb68e0(void*);
};
struct C_359650_5 {
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
    char _1c5[0xd0];
    unsigned char m295;
};
void C_359650::f_359650() {
    C_359650_1* x0_1;
    C_359650_2* x0_2;
    C_359650_3* x0_3;
    C_359650_4* x0_4;
    Owner* x20_1;
    C_359650_4* x21_1;
    C_359650_5* x8_3;
    mff0->m295 = 1;
    mff0->m1c4 = 0;
    x8_3 = mff0;
    put16(x8_3->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x0_1 = m1060;
    x0_1->v21(1);
    x0_2 = m1070;
    x0_2->v21(1);
    x0_3 = m13e0;
    x0_3->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
L3596f4:;
        if (x21_1) {
L3596f8:;
            x0_4 = m80;
            if (x0_4) {
                x0_4->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto L3596f4;
    }
    m1490 = 1;
    m13c0 = 13;
    m1090.sub_03597c0(0);
}
}

namespace at_359780 {
struct C_359780 {
    unsigned long sub_03587f0(void*, void*);
    unsigned long f_359780(void* x1, void* x2);
};
unsigned long C_359780::f_359780(void* x1, void* x2) {
    void* undef;
    return sub_03587f0(undef, x2) & 65535;
}
}

namespace at_3597b0 {
struct C_3597b0 {
    void sub_0358b40(void*, void*, unsigned);
    void f_3597b0(void* x1, void* x2, unsigned p3);
};
void C_3597b0::f_3597b0(void* x1, void* x2, unsigned p3) {
    sub_0358b40(x1, x2, p3 & 1);
}
}

namespace at_35be70 {
struct C_35be70_8;
struct C_35be70;
struct C_35be70_1;
struct C_35be70_2;
struct C_35be70_3;
struct C_35be70_9;
struct C_35be70_4;
struct C_35be70_5;
struct C_35be70_6;
struct C_35be70_7;
struct C_35be70_10;
struct C_35be70_8 {
};
struct C_35be70 {
    void sub_035c7f0(void*, void*);
    void f_35be70(C_35be70_7* x1);
    char _0[0x1010];
    C_35be70_8 m1010;
    char _1011[0x3f];
    void* m1050;
    Owner* m1058;
    char _1060[0x380];
    C_35be70_4* m13e0;
    Owner* m13e8;
};
struct C_35be70_1 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_35be70_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_35be70_6* m20;
    char _28[0x8];
};
struct C_35be70_2 {
    void* m0;
    unsigned long m8;
};
struct C_35be70_3 {
    C_35be70_4* m0;
    Owner* m8;
    Owner* m10;
    char _18[0x8];
    C_35be70_5* m20;
    char _28[0x8];
};
struct C_35be70_9 {
};
struct C_35be70_4 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_35be70_9 m80;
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
    char _da[0x86];
    C_35be70_10* m160;
    char _168[0x9];
    unsigned char m171;
    char _172[0x122];
    unsigned m294;
};
struct C_35be70_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_35be70_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_35be70_7 {
    Owner* m0;
    Owner* m8;
};
struct C_35be70_10 {
    char _0[0x4];
    unsigned m4;
};
extern char data_16c068c;
extern C_35be70_4 data_16cd409;
extern char data_16f1114;
extern C_35be70_4 data_1b7b5a0;
void C_35be70::f_35be70(C_35be70_7* x1) {
    Owner* x11_4;
    C_35be70_1 fr40;
    C_35be70_2 fr30;
    C_35be70_3 fr0;
    fr30.m0 = &data_16c068c;
    fr30.m8 = 18;
    [&]() INLINE noexcept { fr40.sub_0169080(this, &fr30, &data_16f1114); }();
    C_35be70_4* x8_2 = fr40.m0;
    Owner* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    Owner* x21_1 = m13e8;
    m13e0 = x8_2;
    m13e8 = x9_3;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr40.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m13e0->m171 = 0;
    C_35be70_4* x8_4 = m13e0;
    x8_4->m294 = x8_4->m160->m4;
    C_35be70_4* x8_5 = m13e0;
    x8_5->md1 = 2;
    x8_5->mca = x8_5->mca & 0xfffffff7;
    C_35be70_4* x8_6 = m13e0;
    x8_6->md6 = 3;
    x8_6->mca = x8_6->mca & 0xfffffeff;
    C_35be70_4* x8_7 = m13e0;
    x8_7->md4 = 4;
    x8_7->mca = x8_7->mca & 0xffffffbf;
    C_35be70_4* x8_8 = m13e0;
    x8_8->md9 = 5;
    x8_8->mca = x8_8->mca & 0xfffff7ff;
    C_35be70_4* x8_9 = m13e0;
    x8_9->md5 = 6;
    x8_9->mca = x8_9->mca & 0xffffff7f;
    C_35be70_4* x8_10 = m13e0;
    x8_10->md0 = 7;
    x8_10->mca = x8_10->mca & 0xfffffffb;
    C_35be70_4* x8_11 = m13e0;
    x8_11->md7 = 8;
    x8_11->mca = x8_11->mca & 0xfffffdff;
    C_35be70_4* x8_12 = m13e0;
    x8_12->md2 = 9;
    x8_12->mca = x8_12->mca & 0xffffffef;
    C_35be70_4* x8_13 = m13e0;
    x8_13->md3 = 10;
    x8_13->mca = x8_13->mca & 0xffffffdf;
    C_35be70_4* x8_14 = m13e0;
    x8_14->mcf = 11;
    x8_14->mca = x8_14->mca & 0xfffffffd;
    C_35be70_4* x8_15 = m13e0;
    x8_15->md8 = 12;
    x8_15->mca = x8_15->mca & 0xfffffbff;
    C_35be70_4* x8_16 = m13e0;
    x8_16->mca = x8_16->mca | 32;
    C_35be70_4* x8_17 = m13e0;
    x8_17->mca = x8_17->mca | 128;
    C_35be70_4* x8_18 = m13e0;
    x8_18->mca = x8_18->mca | 512;
    C_35be70_4* x8_19 = m13e0;
    x8_19->mca = x8_19->mca | 1024;
    C_35be70_4* x8_20 = m13e0;
    Owner* x9_47 = x1->m0;
    Owner* x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1b7b5a0;
    fr0.m8 = x9_47;
    fr0.m10 = x20_2;
    if (x20_2) {
        x20_2->__add_weak();
        x11_4 = fr0.m10;
    } else {
        x11_4 = nullptr;
    }
    fr0.m20 = (C_35be70_5*)&fr0;
    fr40.m20 = (C_35be70_6*)&fr40;
    fr40.m0 = &data_1b7b5a0;
    fr40.m8 = x9_47;
    fr40.m10 = x11_4;
    if (x11_4) {
        x11_4->__add_weak();
    }
    fr40.sub_0169730(&x8_20->m80);
    C_35be70_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_35be70_5* x0_4p = fr0.m20;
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
    C_35be70_4* x8_26 = m13e0;
    void* x10_6 = m1050;
    Owner* x9_49 = m1058;
    if (x9_49) {
        x9_49->__add_shared();
    }
    Owner* x20_3 = x8_26->m60;
    x8_26->m58 = x10_6;
    x8_26->m60 = x9_49;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr40.m0 = &data_16cd409;
    fr40.m8 = (Owner*)5;
    [&]() INLINE noexcept { sub_035c7f0(&fr40, &m1010); }();
}
}

namespace at_35c6f0 {
struct C_35c6f0_0;
struct C_35c6f0_1;
struct C_35c6f0_0 {
    char _0[0x1464];
    unsigned m1464;
    float m1468;
};
struct C_35c6f0_1 {
    C_35c6f0_0* m0;
    Owner* m8;
};
void sub_0357180(void*);
LOCAL void f_35c6f0(C_35c6f0_1* x0) {
    Owner* x19_1;
    C_35c6f0_0* x20_2;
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
        x20_2->m1464 = 0;
        x20_2->m1468 = 0.1f;
    }
    sub_0357180(x19_1);
}
}

namespace at_35d7f0 {
struct C_35d7f0 {
    void sub_035df00();
    void f_35d7f0();
    char _0[0x13c4];
    float m13c4;
    unsigned m13c8;
    char _13cc[0x98];
    float m1464;
    float m1468;
};
void C_35d7f0::f_35d7f0() {
    sub_035df00();
    m1464 = 0.015f;
    m1468 = 0.78f;
    m13c4 = 0.016666668f;
    m13c8 = 3932160;
}
}

namespace at_35dec0 {
struct C_35dec0_0 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_35dec0_0 data_1c341f8;
float f_35dec0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    return (float)(int)((x9_5 & 2) - 1);
}
}

namespace at_35df00 {
struct C_35df00;
struct C_35df00_1;
struct C_35df00_2;
struct C_35df00_3;
struct C_35df00 {
    void f_35df00() noexcept;
    char _0[0x1010];
    C_35df00_1* m1010;
    char _1018[0x8];
    void* m1020;
    C_35df00_2* m1028;
};
struct C_35df00_1 {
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
struct C_35df00_2 {
    void sub_0173170() noexcept;
};
struct C_35df00_3 {
    void* m0;
    C_35df00_2* m8;
};
void C_35df00::f_35df00() noexcept {
    C_35df00_1* x0_1;
    C_35df00_2* x19_1;
    C_35df00_2* x8_2;
    void* x9_1;
    C_35df00_3 fr0;
    x9_1 = m1020;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x9_1) {
        x0_1 = m1010;
        x8_2 = m1028;
        fr0.m0 = x9_1;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.20000000298023224f, 0.0f);
        cw.on = false;
        x19_1 = fr0.m8;
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    }
}
}

namespace at_35eaf0 {
struct C_35eaf0_0;
struct C_35eaf0_1;
struct C_35eaf0_0 {
    char _0[0x1490];
    unsigned char m1490;
};
struct C_35eaf0_1 {
    C_35eaf0_0* m0;
    Owner* m8;
};
void sub_0357180(void*);
LOCAL void f_35eaf0(C_35eaf0_1* x0) {
    Owner* x19_1;
    C_35eaf0_0* x20_2;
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
        x20_2->m1490 = 0;
    }
    sub_0357180(x19_1);
}
}

namespace at_35ecf0 {
struct C_35ecf0_0;
struct C_35ecf0_1;
struct C_35ecf0_0 {
    char _0[0x1490];
    unsigned char m1490;
};
struct C_35ecf0_1 {
    char _0[0x8];
    C_35ecf0_0* m8;
    Owner* m10;
};
void sub_0357180(void*);
LOCAL void f_35ecf0(C_35ecf0_1* x0) {
    Owner* x19_1;
    C_35ecf0_0* x20_2;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m8;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m1490 = 1;
    }
    sub_0357180(x19_1);
}
}

namespace at_35ee20 {
struct C_35ee20_0 {
    C_35ee20_0() {}
    C_35ee20_0(const C_35ee20_0&);
    unsigned m0;
};
C_35ee20_0 f_35ee20() {
    C_35ee20_0 result;
    result.m0 = 472;
    return result;
}
}

}
// family 0x03507e0 _ZN3per9at_3507e08C_3507e08f_3507e0Ev
// family 0x0351cd0 _ZN3per9at_351cd08C_351cd08f_351cd0Ev
// family 0x0351e20 _ZN3per9at_351e208C_351e208f_351e20Ev
// family 0x03529a0 _ZN3per9at_3529a08C_3529a08f_3529a0Ev
// family 0x03529f0 _ZN3per9at_3529f08C_3529f08f_3529f0Ev
// family 0x0352a00 _ZN3per9at_352a008C_352a008f_352a00Ev
// family 0x0353d40 _ZN3per9at_353d408C_353d408f_353d40Ev
// family 0x0359040 _ZN3per9at_3590408C_3590408f_359040Ev
// family 0x03593c0 _ZN3per9at_3593c08C_3593c08f_3593c0Ev
// family 0x0359650 _ZN3per9at_3596508C_3596508f_359650Ev
// family 0x0359780 _ZN3per9at_3597808C_3597808f_359780EPvS2_
// family 0x03597b0 _ZN3per9at_3597b08C_3597b08f_3597b0EPvS2_j
// family 0x035be70 _ZN3per9at_35be708C_35be708f_35be70EPNS0_10C_35be70_7E
// family 0x035c6f0 _ZN3per9at_35c6f08f_35c6f0EPNS0_10C_35c6f0_1E
// family 0x035d7f0 _ZN3per9at_35d7f08C_35d7f08f_35d7f0Ev
// family 0x035dec0 _ZN3per9at_35dec08f_35dec0Ev
// family 0x035df00 _ZN3per9at_35df008C_35df008f_35df00Ev
// family 0x035eaf0 _ZN3per9at_35eaf08f_35eaf0EPNS0_10C_35eaf0_1E
// family 0x035ecf0 _ZN3per9at_35ecf08f_35ecf0EPNS0_10C_35ecf0_1E
// family 0x035ee20 _ZN3per9at_35ee208f_35ee20Ev
