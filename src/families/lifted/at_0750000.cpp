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
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_750660 {
struct C_750660;
struct C_750660_1;
struct C_750660_2;
struct C_750660_3;
struct C_750660 {
    void sub_0744a20(unsigned);
    void sub_07460b0();
    void f_750660();
    char _0[0x1360];
    float m1360;
    unsigned short m1364;
    unsigned short m1366;
    unsigned char m1368;
    char _1369[0x17];
    C_750660_1* m1380;
    char _1388[0x5c];
    unsigned m13e4;
    char _13e8[0x380];
    C_750660_3* m1768;
};
struct C_750660_1 {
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
};
struct C_750660_2 {
    float m0;
};
struct C_750660_3 {
    char _0[0x31c];
    float m31c;
};
void sub_074d600();
extern char data_16f7ad4;
extern C_750660_2 data_1cc6e80;
void C_750660::f_750660() {
    float s0_2;
    unsigned long x8_5 = *(unsigned short*)((char*)(m1368 > 1 ? (char*)((char*)&data_16f7ad4 + 404) : (char*)&data_16f7ad4) + 240);
    m1366 = (unsigned)x8_5;
    if ((unsigned)x8_5 != 0) {
        s0_2 = 1.0f / (float)(int)(short)x8_5;
    } else {
        s0_2 = 0.0f;
    }
    m1360 = s0_2;
    m1364 = 0;
    sub_07460b0();
    sub_0744a20((m1368 > 1 ? 15 : 12));
    C_750660_1* x0_3 = m1380;
    m13e4 = x0_3->v17();
    auto* p_15_ = m1768;
    p_15_->m31c = data_1cc6e80.m0 * 10.0f;
    sub_074d600();
}
}

namespace at_750720 {
struct C_750720_3;
struct C_750720;
struct C_750720_1;
struct C_750720_2;
struct C_750720_3 {
    void sub_07320e0(unsigned);
};
struct C_750720 {
    void sub_0744a20(unsigned);
    void f_750720();
    char _0[0xff0];
    C_750720_3 mff0;
    char _ff1[0xb];
    unsigned char mffc;
    char _ffd[0x367];
    short m1364;
    short m1366;
    unsigned char m1368;
    char _1369[0x17];
    C_750720_2* m1380;
    char _1388[0x5c];
    unsigned m13e4;
    char _13e8[0x3b0];
    C_750720_1* m1798;
};
struct C_750720_1 {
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
struct C_750720_2 {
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
};
extern char data_16f7ad4;
void C_750720::f_750720() {
    if (mffc == 0) {
        C_750720_1* x0_4 = m1798;
        if (x0_4->v23(0) >> 0 & 1) {
            sub_0744a20((m1368 > 1 ? 16 : 13));
            mffc = 1;
        }
    }
    if ((int)m1364 < (int)m1366) {
        C_750720_2* x0_1 = m1380;
        unsigned t4 = x0_1->v17();
        if ((int)t4 < (int)(m13e4 - *(unsigned short*)((char*)(m1368 > 1 ? (char*)((char*)&data_16f7ad4 + 404) : (char*)&data_16f7ad4) + 242))) {
            mff0.sub_07320e0(10);
            return;
        }
        return;
    }
    mff0.sub_07320e0(10);
}
}

namespace at_7507f0 {
struct C_7507f0;
struct C_7507f0_1;
struct C_7507f0_2;
struct C_7507f0_3;
struct C_7507f0_4;
struct C_7507f0_5;
struct C_7507f0 {
    void f_7507f0();
    char _0[0x1768];
    C_7507f0_2* m1768;
    char _1770[0x198];
    C_7507f0_4* m1908;
};
struct C_7507f0_1 {
    char _0[0x8];
    float m8;
};
struct C_7507f0_2 {
    char _0[0x31c];
    float m31c;
};
struct C_7507f0_3 {
    float m0;
};
struct C_7507f0_4 {
    C_7507f0_5* m0;
};
struct C_7507f0_5 {
    char _0[0x8];
    C_7507f0_1* m8;
};
extern C_7507f0_3 data_1cc6e80;
void C_7507f0::f_7507f0() {
    C_7507f0_1* x8_3 = m1908->m0->m8;
    float s0_1 = x8_3->m8;
    C_7507f0_2* x8_4 = m1768;
    x8_4->m31c = s0_1 * data_1cc6e80.m0;
}
}

namespace at_750ab0 {
struct C_750ab0_1;
struct C_750ab0;
struct C_750ab0_1 {
    void sub_07320e0(unsigned);
};
struct C_750ab0 {
    void f_750ab0();
    char _0[0xff0];
    C_750ab0_1 mff0;
    char _ff1[0x40f];
    float m1400;
    char _1404[0x4];
    float m1408;
    char _140c[0x64];
    float m1470;
    char _1474[0x4];
    float m1478;
    char _147c[0x64];
    float m14e0;
    char _14e4[0x4];
    float m14e8;
};
void C_750ab0::f_750ab0() {
    if (!(m1400 >= m1408) || !(m1470 >= m1478) || !(m14e0 >= m14e8)) {
        return;
    }
    mff0.sub_07320e0(6);
}
}

namespace at_750c40 {
struct C_750c40_1;
struct C_750c40;
struct C_750c40_2;
struct C_750c40_1 {
    void sub_07320e0(unsigned);
};
struct C_750c40 {
    void sub_0744a20(unsigned);
    void f_750c40();
    char _0[0xff0];
    C_750c40_1 mff0;
    char _ff1[0xb];
    unsigned char mffc;
    char _ffd[0x36b];
    unsigned char m1368;
    char _1369[0x97];
    float m1400;
    char _1404[0x4];
    float m1408;
    char _140c[0x64];
    float m1470;
    char _1474[0x4];
    float m1478;
    char _147c[0x64];
    float m14e0;
    char _14e4[0x4];
    float m14e8;
    char _14ec[0x2ac];
    C_750c40_2* m1798;
};
struct C_750c40_2 {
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
void C_750c40::f_750c40() {
    if (mffc == 0 && m1798->v23(0) >> 0 & 1) {
        sub_0744a20(m1368 > 1);
        mffc = 1;
    }
    if (!(m1400 >= m1408) || !(m1470 >= m1478) || !(m14e0 >= m14e8)) {
        return;
    }
    mff0.sub_07320e0(6);
}
}

namespace at_750cf0 {
struct C_750cf0 {
    void sub_073caf0(unsigned, unsigned);
    void sub_0744a20(unsigned);
    void sub_07460b0();
    void sub_074acf0(unsigned);
    void f_750cf0();
    char _0[0x13e0];
    unsigned char m13e0;
};
void C_750cf0::f_750cf0() {
    m13e0 = 0;
    sub_07460b0();
    sub_074acf0(0);
    sub_073caf0(4, 1);
    sub_0744a20(19);
}
}

namespace at_750d40 {
struct C_750d40_5;
struct C_750d40_6;
struct C_750d40;
struct C_750d40_1;
struct C_750d40_2;
struct C_750d40_9;
struct C_750d40_3;
struct C_750d40_4;
struct C_750d40_7;
struct C_750d40_8;
struct C_750d40_5 {
    void sub_07320e0(unsigned);
};
struct C_750d40_6 {
};
struct C_750d40 {
    void sub_07322a0(void*, void*, void*);
    void sub_0744a20(unsigned);
    void sub_074b820(unsigned);
    void sub_074ce30(void*);
    float sub_074d0b0(unsigned, unsigned);
    void f_750d40();
    char _0[0x80];
    C_750d40_3* m80;
    char _88[0xf68];
    C_750d40_5 mff0;
    char _ff1[0xb];
    unsigned char mffc;
    char _ffd[0x36b];
    unsigned char m1368;
    char _1369[0x97];
    float m1400;
    char _1404[0x4];
    float m1408;
    char _140c[0x64];
    float m1470;
    char _1474[0x4];
    float m1478;
    char _147c[0x64];
    float m14e0;
    char _14e4[0x4];
    float m14e8;
    char _14ec[0x144];
    C_750d40_6 m1630;
    char _1631[0x137];
    C_750d40_7* m1768;
    char _1770[0x8];
    C_750d40_8* m1778;
    char _1780[0x18];
    C_750d40_2* m1798;
    char _17a0[0x288];
    C_750d40_4* m1a28;
};
struct C_750d40_1 {
    void* m0;
    unsigned long m8;
};
struct C_750d40_2 {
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
struct C_750d40_9 {
};
struct C_750d40_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_750d40_9 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_750d40_4 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_750d40_7 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_750d40_8 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16c97c4;
extern char data_16f79c4;
extern char data_16f7d64;
extern char data_1cc6e10;
void C_750d40::f_750d40() {
    void* x1_3;
    unsigned x8_1 = mffc;
    if (x8_1 != 1) {
        if (x8_1 == 0) {
            C_750d40_2* x0_1 = m1798;
            if (x0_1->v23(0) >> 0 & 1) {
                sub_074b820(2);
                C_750d40_3* x20_1 = m80;
                if (x20_1) {
                    if (x20_1->me0 != 0) {
                        [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
                    }
                    x1_3 = &x20_1->mb0;
                } else {
                    x1_3 = &data_1cc6e10;
                }
                sub_07322a0(x1_3, &m1630, &data_16f79c4);
                sub_074ce30(&data_16f79c4);
                sub_074d0b0(120, 3);
                C_750d40_4* x0_7 = m1a28;
                C_750d40_1 fr0;
                fr0.m0 = &data_16c97c4;
                fr0.m8 = 21;
                x0_7->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
                sub_0744a20(20);
                mffc = 1;
            }
        }
        return;
    }
    if (!(m1400 >= m1408) || !(m1470 >= m1478) || !(m14e0 >= m14e8)) {
        return;
    }
    C_750d40_5* x0_9 = &mff0;
    m1368 = 2;
    m1778->m2b8 = &data_16f7d64;
    m1768->m2c0 = ((char*)&data_16f7d64 + 20);
    x0_9->sub_07320e0(5);
}
}

namespace at_752780 {
struct C_752780_3;
struct C_752780_2;
struct C_752780;
struct C_752780_1;
struct C_752780_3 {
    void sub_02b5000();
};
struct C_752780_2 {
};
struct C_752780 {
    void sub_075a470();
    void f_752780();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_752780_2 m1000;
    char _1001[0x1f];
    C_752780_1* m1020;
    char _1028[0x3e8];
    Owner* m1410;
    char _1418[0x8];
    Owner* m1420;
    char _1428[0x8];
    Owner* m1430;
    char _1438[0x8];
    Owner* m1440;
    char _1448[0x8];
    Owner* m1450;
    char _1458[0x8];
    Owner* m1460;
    char _1468[0x8];
    Owner* m1470;
    char _1478[0x8];
    Owner* m1480;
    char _1488[0x8];
    Owner* m1490;
    char _1498[0x8];
    Owner* m14a0;
    C_752780_3 m14a8;
    char _14a9[0x97];
    Owner* m1540;
};
struct C_752780_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1bb4a18;
void C_752780::f_752780() {
    Owner* x20_1 = m1540;
    m0 = &data_1bb4a18;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m14a8.sub_02b5000();
    Owner* x20_2 = m14a0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1490;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1480;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1470;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1460;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1450;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1440;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1430;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1420;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1410;
    if (x20_11) {
        x20_11->__release_shared();
    }
    C_752780_1* x0_2p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_075a470();
}
}

namespace at_754ec0 {
struct C_754ec0_10;
struct C_754ec0_9;
struct C_754ec0;
struct C_754ec0_1;
struct C_754ec0_2;
struct C_754ec0_3;
struct C_754ec0_4;
struct C_754ec0_5;
struct C_754ec0_6;
struct C_754ec0_7;
struct C_754ec0_8;
struct C_754ec0_11;
struct C_754ec0_12;
struct C_754ec0_10 {
    void sub_0755ae0(unsigned);
};
struct C_754ec0_9 {
};
struct C_754ec0 {
    void sub_07559b0();
    void f_754ec0();
    char _0[0x80];
    C_754ec0_2* m80;
    char _88[0x1d8];
    C_754ec0_9 m260;
    char _261[0xd8f];
    C_754ec0_10 mff0;
    char _ff1[0x437];
    C_754ec0_4* m1428;
    Owner* m1430;
    char _1438[0x10];
    C_754ec0_6* m1448;
    char _1450[0x8];
    C_754ec0_7* m1458;
    char _1460[0x8];
    C_754ec0_8* m1468;
    char _1470[0x18];
    C_754ec0_3* m1488;
    char _1490[0xa4];
    unsigned char m1534;
};
struct C_754ec0_1 {
    unsigned long m0;
    void* m8;
};
struct C_754ec0_2 {
    void sub_0fb68e0(void*);
};
struct C_754ec0_3 {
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
};
struct C_754ec0_4 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_754ec0_11* v24(unsigned);
};
struct C_754ec0_5 {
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
    virtual Pair v23();
};
struct C_754ec0_6 {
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
struct C_754ec0_7 {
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
struct C_754ec0_8 {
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
struct C_754ec0_11 {
    C_754ec0_12* m0;
};
struct C_754ec0_12 {
    char _0[0x18];
    C_754ec0_5* m18;
};
void C_754ec0::f_754ec0() {
    C_754ec0_1 fr0;
    C_754ec0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1534 = 3;
    sub_07559b0();
    C_754ec0_3* x0_3 = m1488;
    x0_3->v16();
    C_754ec0_4* x21_1 = m1428;
    Owner* x20_1 = m1430;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x21_1 && x21_1->v23() != 0) {
        C_754ec0_5* x0_12 = x21_1->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_12->v23(); }();
        unsigned long x0_13 = pairA(pr1);
        fr0.m0 = x0_13;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_13 & 0xfffff7ff;
        x21_1->v19(0, &fr0);
        if (x21_1->v23() >= 2) {
            unsigned x22_1 = 1;
            do {
                C_754ec0_5* x0_19 = x21_1->v24(x22_1)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_19->v23(); }();
                unsigned long x0_20 = pairA(pr3);
                fr0.m0 = x0_20;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_20 & 0xfffff7ff;
                x21_1->v19(x22_1, &fr0);
                x22_1 = x22_1 + 1;
            } while (x22_1 < x21_1->v23());
        }
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_754ec0_6* x0_6 = m1448;
    x0_6->v21(1);
    C_754ec0_7* x0_7 = m1458;
    x0_7->v21(0);
    C_754ec0_8* x8_12 = m1468;
    x8_12->mca = x8_12->mca | 128;
    C_754ec0_8* x0_8 = m1468;
    x0_8->v24();
    mff0.sub_0755ae0(0);
}
}

namespace at_756060 {
struct C_756060_5;
struct C_756060;
struct C_756060_1;
struct C_756060_2;
struct C_756060_3;
struct C_756060_4;
struct C_756060_5 {
    void sub_0755ae0(unsigned);
    void sub_07561c0();
};
struct C_756060 {
    V4 sub_0756210();
    void f_756060();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_756060_5 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x406];
    short m1404;
    short m1406;
    char _1408[0x20];
    void* m1428;
    char _1430[0x38];
    C_756060_1* m1468;
    char _1470[0xe0];
    Wide m1550;
};
struct C_756060_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_756060_2 {
    V4 m0;
};
struct C_756060_3 {
    char _0[0x8];
};
struct C_756060_4 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_756060_4 data_1cc6e80;
void C_756060::f_756060() {
    float s8_1;
    C_756060_1* x0_1;
    unsigned x0_2;
    unsigned char x8_2;
    unsigned x8_4;
    C_756060_2 fr10;
    C_756060_3 fr8;
    x0_1 = m1468;
    x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb >= x8_2) {
        goto L7560d8;
    }
n11:;
    x0_2 = x0_1->sub_01310e0(mffd);
    if (mffd == (unsigned char)x0_2) {
        goto L7560d8;
    }
n12:;
    mff0.sub_0755ae0(x0_2);
L7560d8:;
    mff0.sub_07561c0();
    x8_4 = (unsigned)m1404;
    if ((int)x8_4 < (int)m1406) {
        goto L756154;
    }
n13:;
    if (m40 >> 31 & 1) {
        goto L756140;
    }
L7560f8:;
    s8_1 = data_1cc6e80.m0;
    fr10.m0 = sub_0756210();
    put<26, unsigned long, float, float>(&fr8, m1428, (unsigned long)&fr10, 0.0f, s8_1);
    put16(m1550, *(Wide*)&nn::util::Vector3f::ConstantZero);
L756140:;
    return;
L756154:;
    m1404 = x8_4 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L7560f8;
    }
    goto L756140;
}
}

namespace at_756a60 {
struct C_756a60;
struct C_756a60_1;
struct C_756a60_2;
struct C_756a60_3;
struct C_756a60_4;
struct C_756a60_5;
struct C_756a60_6;
struct C_756a60_7;
struct C_756a60_8;
struct C_756a60_9;
struct C_756a60 {
    void sub_07559b0();
    void sub_0758080();
    void f_756a60();
    char _0[0x1428];
    C_756a60_6* m1428;
    Owner* m1430;
    C_756a60_2* m1438;
    char _1440[0x8];
    C_756a60_3* m1448;
    char _1450[0x8];
    C_756a60_4* m1458;
    char _1460[0x8];
    C_756a60_5* m1468;
    char _1470[0xb8];
    unsigned char m1528;
    char _1529[0x3];
    float m152c;
    unsigned m1530;
    char _1534[0x14];
    unsigned char m1548;
};
struct C_756a60_1 {
    unsigned long m0;
    void* m8;
};
struct C_756a60_2 {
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
struct C_756a60_3 {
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
struct C_756a60_4 {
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
struct C_756a60_5 {
    char _0[0xca];
    unsigned short mca;
};
struct C_756a60_6 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_756a60_8* v24(unsigned);
};
struct C_756a60_7 {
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
    virtual Pair v23();
};
struct C_756a60_8 {
    C_756a60_9* m0;
};
struct C_756a60_9 {
    char _0[0x18];
    C_756a60_7* m18;
};
void C_756a60::f_756a60() {
    C_756a60_1 fr0;
    m1528 = 0;
    m1548 = 4;
    m152c = 0.033333335f;
    m1530 = 1966080;
    sub_07559b0();
    sub_0758080();
    C_756a60_2* x0_2 = m1438;
    x0_2->v21(1);
    C_756a60_3* x0_3 = m1448;
    x0_3->v21(1);
    C_756a60_4* x0_4 = m1458;
    x0_4->v21(0);
    C_756a60_5* x8_10 = m1468;
    x8_10->mca = x8_10->mca | 128;
    C_756a60_6* x20_1 = m1428;
    Owner* x19_2 = m1430;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x20_1 && x20_1->v23() != 0) {
        C_756a60_7* x0_9 = x20_1->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_9->v23(); }();
        unsigned long x0_10 = pairA(pr1);
        fr0.m0 = x0_10;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_10 & 0xfffff7ff;
        x20_1->v19(0, &fr0);
        if (x20_1->v23() >= 2) {
            unsigned x21_1 = 1;
            do {
                C_756a60_7* x0_16 = x20_1->v24(x21_1)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_16->v23(); }();
                unsigned long x0_17 = pairA(pr3);
                fr0.m0 = x0_17;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_17 & 0xfffff7ff;
                x20_1->v19(x21_1, &fr0);
                x21_1 = x21_1 + 1;
            } while (x21_1 < x20_1->v23());
        }
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_756c60 {
struct C_756c60_1;
struct C_756c60;
struct C_756c60_1 {
    void sub_0755ae0(unsigned);
};
struct C_756c60 {
    void sub_0757dc0();
    void f_756c60();
    char _0[0xff0];
    C_756c60_1 mff0;
    char _ff1[0x413];
    short m1404;
    short m1406;
};
void C_756c60::f_756c60() {
    sub_0757dc0();
    if ((int)m1404 < (int)m1406) {
        return;
    }
    mff0.sub_0755ae0(5);
}
}

namespace at_756cb0 {
struct C_756cb0;
struct C_756cb0_1;
struct C_756cb0_2;
struct C_756cb0_3;
struct C_756cb0_4;
struct C_756cb0_5;
struct C_756cb0_6;
struct C_756cb0_7;
struct C_756cb0_8;
struct C_756cb0_9;
struct C_756cb0_10;
struct C_756cb0 {
    void f_756cb0();
    char _0[0x1418];
    C_756cb0_1* m1418;
    char _1420[0x8];
    void* m1428;
    Owner* m1430;
    C_756cb0_2* m1438;
    char _1440[0x8];
    C_756cb0_3* m1448;
    char _1450[0x8];
    C_756cb0_4* m1458;
    char _1460[0x48];
    void* m14a8;
    Owner* m14b0;
};
struct C_756cb0_1 {
    C_756cb0_7* m0;
};
struct C_756cb0_2 {
    C_756cb0_8* m0;
};
struct C_756cb0_3 {
    C_756cb0_9* m0;
};
struct C_756cb0_4 {
    C_756cb0_10* m0;
};
struct C_756cb0_5 {
    void* m0;
    Owner* m8;
};
struct C_756cb0_6 {
    void sub_0757e40(unsigned);
    void* m0;
    Owner* m8;
};
struct C_756cb0_7 {
    char _0[0x88];
    void* m88;
};
struct C_756cb0_8 {
    char _0[0xa8];
    void* ma8;
};
struct C_756cb0_9 {
    char _0[0xa8];
    void* ma8;
};
struct C_756cb0_10 {
    char _0[0xa8];
    void* ma8;
};
void C_756cb0::f_756cb0() {
    C_756cb0_1* x0_1;
    C_756cb0_2* x0_2;
    C_756cb0_3* x0_3;
    C_756cb0_4* x0_4;
    Owner* x19_2;
    Owner* x20_1;
    void* x8_1;
    void* x8_11;
    void* x8_12;
    Owner* x8_2;
    void* x8_5;
    void* x8_7;
    void* x8_9;
    C_756cb0_5 fr10;
    C_756cb0_6 fr0;
    x0_1 = m1418;
    x8_1 = m14a8;
    fr10.m0 = x8_1;
    x8_2 = m14b0;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x8_5 = x0_1->m0->m88;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    ((void (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x0_1, (unsigned long)&fr10, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1438;
    x8_7 = x0_2->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_7)((unsigned long)x0_2, 0);
    x0_3 = m1448;
    x8_9 = x0_3->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_9)((unsigned long)x0_3, 0);
    x0_4 = m1458;
    x8_11 = x0_4->m0->ma8;
    ((void (*)(unsigned long, unsigned))x8_11)((unsigned long)x0_4, 1);
    x8_12 = m1428;
    x19_2 = m1430;
    fr0.m0 = x8_12;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
        fr0.sub_0757e40(64);
        x19_2->__release_shared();
    } else {
        fr0.sub_0757e40(64);
    }
}
}

namespace at_756e50 {
struct C_756e50_6;
struct C_756e50;
struct C_756e50_1;
struct C_756e50_2;
struct C_756e50_7;
struct C_756e50_3;
struct C_756e50_4;
struct C_756e50_5;
struct C_756e50_6 {
    void sub_0755ae0(unsigned);
};
struct C_756e50 {
    C_756e50_5* sub_0022780(unsigned long);
    void f_756e50();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0xee0];
    C_756e50_6 mff0;
    char _ff1[0x427];
    C_756e50_1* m1418;
    char _1420[0x108];
    unsigned char m1528;
};
struct C_756e50_1 {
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
struct C_756e50_2 {
    void sub_0751b00();
};
struct C_756e50_7 {
    void sub_0755ae0(unsigned);
};
struct C_756e50_3 {
    char _0[0xff0];
    C_756e50_7 mff0;
    char _ff1[0x537];
    unsigned char m1528;
};
struct C_756e50_4 {
    void sub_0757f70(void*);
    C_756e50_3* m0;
    C_756e50_2* m8;
};
struct C_756e50_5 {
    void* m0;
};
void C_756e50::f_756e50() {
    unsigned long t1;
    unsigned long t13;
    unsigned long t9;
    C_756e50_1* x0_1;
    C_756e50_2* x0_19;
    void* x1_13;
    void* x1_3;
    void* x1_5;
    void* x1_8;
    unsigned long x20_1;
    unsigned long x20_2;
    unsigned long x20_3;
    unsigned long x20_4;
    unsigned long x21_1;
    C_756e50_3* x8_11;
    unsigned long x8_12;
    C_756e50_3* x8_14;
    unsigned long x8_3;
    C_756e50_3* x8_5;
    C_756e50_3* x8_7;
    unsigned long x8_8;
    unsigned long x8_9;
    C_756e50_4 fr0;
    x0_1 = m1418;
    if (!(x0_1->v23(0) >> 0 & 1)) {
        goto L756f88;
    }
n1:;
    x8_3 = m100;
    t1 = m108;
    if (t1 == x8_3) {
        goto L756f28;
    }
n2:;
    x20_1 = 0;
    x21_1 = (long)(t1 - x8_3) >> 3;
L756e9c:;
    x1_3 = sub_0022780(x20_1)->m0;
    fr0.sub_0757f70(x1_3);
    x8_5 = fr0.m0;
    if (x8_5 && x8_5->m1528 == 0) {
        goto L756fa0;
    }
L756ec4:;
    fr0.m8->sub_0751b00();
    x20_1 = x20_1 + 1;
    if (x21_1 > x20_1) {
        goto L756e9c;
    }
n5:;
    x20_2 = 0;
L756ee4:;
    x1_5 = sub_0022780(x20_2)->m0;
    fr0.sub_0757f70(x1_5);
    x8_7 = fr0.m0;
    if (!x8_7) {
        goto L756f14;
    }
n6:;
    x8_8 = x8_7->m1528;
    if ((unsigned)x8_8 != m1528) {
        goto L756fb8;
    }
L756f14:;
    fr0.m8->sub_0751b00();
    x20_2 = x20_2 + 1;
    if (x21_1 > x20_2) {
        goto L756ee4;
    }
L756f28:;
    mff0.sub_0755ae0(2);
    x8_9 = m100;
    t9 = m108;
    if (t9 == x8_9) {
        goto L756f88;
    }
n9:;
    x20_3 = 0;
L756f48:;
    x1_8 = sub_0022780(x20_3)->m0;
    fr0.sub_0757f70(x1_8);
    x8_11 = fr0.m0;
    if (!x8_11) {
        goto L756f74;
    }
n10:;
    x8_11->mff0.sub_0755ae0(2);
L756f74:;
    fr0.m8->sub_0751b00();
    x20_3 = x20_3 + 1;
    if ((long)(t9 - x8_9) >> 3 > x20_3) {
        goto L756f48;
    }
L756f88:;
    return;
L756fa0:;
    fr0.m8->sub_0751b00();
    mff0.sub_0755ae0(4);
    goto L756f88;
L756fb8:;
    x0_19 = fr0.m8;
    x0_19->sub_0751b00();
    mff0.sub_0755ae0(3);
    x8_12 = m100;
    t13 = m108;
    if (t13 == x8_12) {
        goto L756f88;
    }
n12:;
    x20_4 = 0;
L756fe0:;
    x1_13 = sub_0022780(x20_4)->m0;
    fr0.sub_0757f70(x1_13);
    x8_14 = fr0.m0;
    if (!x8_14) {
        goto L75700c;
    }
n13:;
    x8_14->mff0.sub_0755ae0(3);
L75700c:;
    fr0.m8->sub_0751b00();
    x20_4 = x20_4 + 1;
    if ((long)(t13 - x8_12) >> 3 > x20_4) {
        goto L756fe0;
    }
    goto L756f88;
}
}

namespace at_757030 {
struct C_757030;
struct C_757030_1;
struct C_757030_2;
struct C_757030_3;
struct C_757030_4;
struct C_757030_5;
struct C_757030_6;
struct C_757030_7;
struct C_757030_8;
struct C_757030_9;
struct C_757030_10;
struct C_757030 {
    void f_757030();
    char _0[0x1418];
    C_757030_1* m1418;
    char _1420[0x8];
    void* m1428;
    Owner* m1430;
    char _1438[0x10];
    C_757030_3* m1448;
    char _1450[0x8];
    C_757030_4* m1458;
    char _1460[0x8];
    C_757030_6* m1468;
    char _1470[0x8];
    C_757030_5* m1478;
    char _1480[0x38];
    void* m14b8;
    Owner* m14c0;
};
struct C_757030_1 {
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
struct C_757030_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_757030_3 {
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
struct C_757030_4 {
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
struct C_757030_5 {
    char _0[0x58];
    C_757030_2* m58;
};
struct C_757030_6 {
    char _0[0xca];
    unsigned short mca;
};
struct C_757030_7 {
    void* m0;
    unsigned long m8;
};
struct C_757030_8 {
    void* m0;
    unsigned long m8;
};
struct C_757030_9 {
    void* m0;
    Owner* m8;
};
struct C_757030_10 {
    void sub_0757e40(unsigned);
    void* m0;
    Owner* m8;
};
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_757030::f_757030() {
    C_757030_1* x0_1;
    C_757030_2* x0_2;
    C_757030_2* x0_3;
    C_757030_3* x0_5;
    C_757030_4* x0_6;
    Owner* x20_1;
    C_757030_5* x20_2;
    Owner* x20_3;
    C_757030_6* x8_17;
    Owner* x8_2;
    void* x8_801;
    C_757030_7 fr30;
    C_757030_8 fr20;
    C_757030_9 fr10;
    C_757030_10 fr0;
    x0_1 = m1418;
    fr10.m0 = m14b8;
    x8_2 = m14c0;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m1478;
    fr20.m0 = &data_16dc7a6;
    fr20.m8 = 8;
    x0_2 = x20_2->m58;
    if (x0_2) {
        fr30.m0 = &data_16dc7b9;
        fr30.m8 = 5;
        x0_2->sub_10d4ee0(&fr30, &fr20);
        x0_3 = x20_2->m58;
        fr30.m0 = &data_16dc7b9;
        fr30.m8 = 5;
        x0_3->sub_10d4410(&fr30, &fr20);
    }
    x8_801 = m1428;
    x20_3 = m1430;
    fr0.m0 = x8_801;
    fr0.m8 = x20_3;
    if (x20_3) {
        x20_3->__add_shared();
        fr0.sub_0757e40(64);
        x20_3->__release_shared();
    } else {
        fr0.sub_0757e40(64);
    }
    x0_5 = m1448;
    x0_5->v21(1);
    x0_6 = m1458;
    x0_6->v21(0);
    x8_17 = m1468;
    x8_17->mca = x8_17->mca | 128;
}
}

namespace at_7577d0 {
struct C_7577d0_1;
struct C_7577d0;
struct C_7577d0_1 {
    void sub_0755ae0(unsigned);
};
struct C_7577d0 {
    void f_7577d0();
    char _0[0xff0];
    C_7577d0_1 mff0;
    char _ff1[0x413];
    short m1404;
    short m1406;
};
void C_7577d0::f_7577d0() {
    if ((int)m1404 < (int)m1406) {
        return;
    }
    mff0.sub_0755ae0(0);
}
}

namespace at_757970 {
struct C_757970;
struct C_757970_1;
struct C_757970_2;
struct C_757970_3;
struct C_757970_4;
struct C_757970_5;
struct C_757970_6;
struct C_757970_7;
struct C_757970 {
    void f_757970();
    char _0[0x1400];
    unsigned long m1400;
    char _1408[0x10];
    C_757970_1* m1418;
    char _1420[0x8];
    C_757970_3* m1428;
    Owner* m1430;
    char _1438[0xa0];
    void* m14d8;
    Owner* m14e0;
};
struct C_757970_1 {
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
struct C_757970_2 {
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
    virtual Pair v23();
};
struct C_757970_3 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_757970_6* v24(unsigned);
};
struct C_757970_4 {
    unsigned long m0;
    void* m8;
};
struct C_757970_5 {
    void* m0;
    Owner* m8;
};
struct C_757970_6 {
    C_757970_7* m0;
};
struct C_757970_7 {
    char _0[0x18];
    C_757970_2* m18;
};
void C_757970::f_757970() {
    Pair pr1;
    Pair pr3;
    C_757970_1* x0_1;
    C_757970_2* x0_13;
    unsigned long x0_14;
    C_757970_2* x0_6;
    unsigned long x0_7;
    Owner* x20_1;
    Owner* x20_2;
    C_757970_3* x21_1;
    unsigned x22_1;
    Owner* x8_2;
    C_757970_4 fr10;
    C_757970_5 fr0;
    x0_1 = m1418;
    fr0.m0 = m14d8;
    x8_2 = m14e0;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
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
    x21_1 = m1428;
    x20_2 = m1430;
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x21_1 && x21_1->v23() != 0) {
        x0_6 = x21_1->v24(0)->m0->m18;
        [&]() INLINE noexcept { pr1 = x0_6->v23(); }();
        x0_7 = pairA(pr1);
        fr10.m0 = x0_7;
        fr10.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr10 = (unsigned)x0_7 & 0xfffff7ff;
        x21_1->v19(0, &fr10);
        if (x21_1->v23() >= 2) {
            x22_1 = 1;
            do {
                x0_13 = x21_1->v24(x22_1)->m0->m18;
                [&]() INLINE noexcept { pr3 = x0_13->v23(); }();
                x0_14 = pairA(pr3);
                fr10.m0 = x0_14;
                fr10.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr10 = (unsigned)x0_14 & 0xfffff7ff;
                x21_1->v19(x22_1, &fr10);
                x22_1 = x22_1 + 1;
            } while (x22_1 < x21_1->v23());
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    m1400 = 0x1e00003d088889ul;
}
}

namespace at_757bc0 {
struct C_757bc0_1;
struct C_757bc0;
struct C_757bc0_1 {
    void sub_0755ae0(unsigned);
};
struct C_757bc0 {
    void sub_0757dc0();
    void f_757bc0();
    char _0[0xff0];
    C_757bc0_1 mff0;
    char _ff1[0x413];
    short m1404;
    short m1406;
};
void C_757bc0::f_757bc0() {
    sub_0757dc0();
    if ((int)m1404 < (int)m1406) {
        return;
    }
    mff0.sub_0755ae0(0);
}
}

namespace at_757dc0 {
struct C_757dc0 {
    void sub_07559b0();
    void f_757dc0();
    char _0[0x152c];
    float m152c;
    short m1530;
    short m1532;
    unsigned char m1534;
};
void C_757dc0::f_757dc0() {
    unsigned x8_1 = (unsigned)m1530;
    unsigned x9_1 = (unsigned)m1532;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1530 = x8_1;
    }
    if ((int)(short)x8_1 >= (int)x9_1) {
        unsigned x9_2 = m1534;
        m1534 = (x9_2 > 3 ? 1 : x9_2 + 1);
        sub_07559b0();
        m152c = 0.033333335f;
        *(unsigned*)((char*)this + 5424) = 1966080;
    }
}
}

namespace at_757e40 {
struct C_757e40;
struct C_757e40_1;
struct C_757e40_2;
struct C_757e40_3;
struct C_757e40_4;
struct C_757e40_5;
struct C_757e40 {
    void f_757e40(unsigned p1);
    C_757e40_1* m0;
};
struct C_757e40_1 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_757e40_4* v24(unsigned);
};
struct C_757e40_2 {
    unsigned long m0;
    void* m8;
};
struct C_757e40_3 {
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
    virtual Pair v23();
};
struct C_757e40_4 {
    C_757e40_5* m0;
};
struct C_757e40_5 {
    char _0[0x18];
    C_757e40_3* m18;
};
void C_757e40::f_757e40(unsigned p1) {
    C_757e40_1* x0_15;
    C_757e40_2 fr0;
    C_757e40_1* x0_1 = m0;
    if (x0_1 && x0_1->v23(p1) != 0) {
        C_757e40_1* x0_3 = m0;
        C_757e40_3* x0_5 = x0_3->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
        unsigned long x0_6 = pairA(pr1);
        unsigned x21_1 = p1 << 5;
        fr0.m0 = x0_6;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = x21_1 | (unsigned)x0_6;
        C_757e40_1* x0_7 = m0;
        x0_7->v19(0, &fr0);
        C_757e40_1* x0_8 = m0;
        if ((*(unsigned (***)(void*))x0_8)[23]((void*)x0_8) >= 2) {
            unsigned x20_2 = 1;
            do {
                C_757e40_1* x0_10 = m0;
                C_757e40_3* x0_12 = x0_10->v24(x20_2)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_12->v23(); }();
                unsigned long x0_13 = pairA(pr3);
                fr0.m0 = x0_13;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = x21_1 | (unsigned)x0_13;
                C_757e40_1* x0_14 = m0;
                x0_14->v19(x20_2, &fr0);
                x0_15 = m0;
                x20_2 = x20_2 + 1;
            } while (x20_2 < (*(unsigned (***)(void*))x0_15)[23]((void*)x0_15));
        }
    }
}
}

namespace at_758830 {
struct C_758830;
struct C_758830_1;
struct C_758830_2;
struct C_758830 {
    unsigned f_758830();
    C_758830_2* m0;
    C_758830_1* m8;
};
struct C_758830_1 {
    void sub_0751b00();
};
struct C_758830_2 {
    char _0[0xffd];
    unsigned char mffd;
};
unsigned C_758830::f_758830() {
    C_758830_1* x0_1;
    unsigned x19_2;
    C_758830_2* x8_1;
    x0_1 = m8;
    if (!x0_1) {
        goto L75886c;
    }
n1:;
    x0_1 = (C_758830_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto L75886c;
    }
n2:;
    x8_1 = m0;
    if (!x8_1) {
        goto L75886c;
    }
n3:;
    x19_2 = x8_1->mffd - 1 < 4u;
    goto L758870;
L75886c:;
    x19_2 = 0;
L758870:;
    x0_1->sub_0751b00();
    return x19_2;
}
}

namespace at_75e0c0 {
struct C_75e0c0_18;
struct C_75e0c0_16;
struct C_75e0c0_15;
struct C_75e0c0_14;
struct C_75e0c0_13;
struct C_75e0c0_12;
struct C_75e0c0_11;
struct C_75e0c0_10;
struct C_75e0c0_9;
struct C_75e0c0;
struct C_75e0c0_1;
struct C_75e0c0_2;
struct C_75e0c0_3;
struct C_75e0c0_4;
struct C_75e0c0_5;
struct C_75e0c0_6;
struct C_75e0c0_7;
struct C_75e0c0_8;
struct C_75e0c0_17;
struct C_75e0c0_18 {
    void sub_034b5b0();
};
struct C_75e0c0_16 {
};
struct C_75e0c0_15 {
};
struct C_75e0c0_14 {
};
struct C_75e0c0_13 {
};
struct C_75e0c0_12 {
};
struct C_75e0c0_11 {
};
struct C_75e0c0_10 {
};
struct C_75e0c0_9 {
};
struct C_75e0c0 {
    void sub_075ce70();
    void f_75e0c0();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_75e0c0_9 m1000;
    char _1001[0x1f];
    C_75e0c0_8* m1020;
    char _1028[0x3f8];
    void* m1420;
    char _1428[0x28];
    C_75e0c0_10 m1450;
    char _1451[0x1f];
    C_75e0c0_7* m1470;
    char _1478[0x18];
    void* m1490;
    char _1498[0x28];
    C_75e0c0_11 m14c0;
    char _14c1[0x1f];
    C_75e0c0_6* m14e0;
    char _14e8[0x18];
    void* m1500;
    char _1508[0x28];
    C_75e0c0_12 m1530;
    char _1531[0x1f];
    C_75e0c0_5* m1550;
    char _1558[0x38];
    void* m1590;
    char _1598[0x28];
    C_75e0c0_13 m15c0;
    char _15c1[0x1f];
    C_75e0c0_4* m15e0;
    char _15e8[0x18];
    void* m1600;
    char _1608[0x28];
    C_75e0c0_14 m1630;
    char _1631[0x1f];
    C_75e0c0_3* m1650;
    char _1658[0x28];
    void* m1680;
    char _1688[0x28];
    C_75e0c0_15 m16b0;
    char _16b1[0x1f];
    C_75e0c0_2* m16d0;
    char _16d8[0x18];
    void* m16f0;
    char _16f8[0x28];
    C_75e0c0_16 m1720;
    char _1721[0x1f];
    C_75e0c0_1* m1740;
    char _1748[0x50];
    Owner* m1798;
    char _17a0[0x38];
    Owner* m17d8;
    char _17e0[0x8];
    C_75e0c0_17* m17e8;
    char _17f0[0x8];
    Owner* m17f8;
    char _1800[0x8];
    Owner* m1808;
    char _1810[0x8];
    Owner* m1818;
    char _1820[0x8];
    Owner* m1828;
    char _1830[0x8];
    Owner* m1838;
    C_75e0c0_18 m1840;
    char _1841[0x67];
    Owner* m18a8;
    char _18b0[0x8];
    Owner* m18b8;
    char _18c0[0x8];
    Owner* m18c8;
};
struct C_75e0c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_75e0c0_17 {
    void sub_07632f0();
};
extern char data_1b52ef0;
extern char data_1b94ab0;
extern char data_1bb5698;
void C_75e0c0::f_75e0c0() {
    Owner* x20_1 = m18c8;
    m0 = &data_1bb5698;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m18b8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m18a8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m1840.sub_034b5b0();
    Owner* x20_4 = m1838;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1828;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1818;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1808;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m17f8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    m17e8->sub_07632f0();
    Owner* x20_9 = m17d8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x0_3 = m1798;
    if (x0_3) {
        x0_3->__release_weak();
    }
    C_75e0c0_1* x0_4 = m1740;
    m16f0 = &data_1b94ab0;
    if ((void*)&m1720 == (void*)x0_4) {
        x0_4->v4();
    } else {
        if (x0_4) {
            x0_4->v5();
        }
    }
    C_75e0c0_2* x0_5 = m16d0;
    m1680 = &data_1b94ab0;
    if ((void*)&m16b0 == (void*)x0_5) {
        x0_5->v4();
    } else {
        if (x0_5) {
            x0_5->v5();
        }
    }
    C_75e0c0_3* x0_6 = m1650;
    m1600 = &data_1b94ab0;
    if ((void*)&m1630 == (void*)x0_6) {
        x0_6->v4();
    } else {
        if (x0_6) {
            x0_6->v5();
        }
    }
    C_75e0c0_4* x0_7 = m15e0;
    m1590 = &data_1b94ab0;
    if ((void*)&m15c0 == (void*)x0_7) {
        x0_7->v4();
    } else {
        if (x0_7) {
            x0_7->v5();
        }
    }
    C_75e0c0_5* x0_8 = m1550;
    m1500 = &data_1b94ab0;
    if ((void*)&m1530 == (void*)x0_8) {
        x0_8->v4();
    } else {
        if (x0_8) {
            x0_8->v5();
        }
    }
    C_75e0c0_6* x0_9 = m14e0;
    m1490 = &data_1b94ab0;
    if ((void*)&m14c0 == (void*)x0_9) {
        x0_9->v4();
    } else {
        if (x0_9) {
            x0_9->v5();
        }
    }
    C_75e0c0_7* x0_10 = m1470;
    m1420 = &data_1b94ab0;
    if ((void*)&m1450 == (void*)x0_10) {
        x0_10->v4();
    } else {
        if (x0_10) {
            x0_10->v5();
        }
    }
    C_75e0c0_8* x0_11p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_11p) {
        if (x0_11p) {
            x0_11p->v5();
        }
    } else {
        x0_11p->v4();
    }
    sub_075ce70();
}
}

namespace at_75fdb0 {
struct C_75fdb0;
struct C_75fdb0_1;
struct C_75fdb0_2;
struct C_75fdb0_3;
struct C_75fdb0_4;
struct C_75fdb0_5;
struct C_75fdb0 {
    void sub_001de40() noexcept;
    void f_75fdb0() noexcept;
    char _0[0x17d0];
    void* m17d0;
    Owner* m17d8;
    void* m17e0;
    C_75fdb0_2* m17e8;
    void* m17f0;
    Owner* m17f8;
    void* m1800;
    Owner* m1808;
    void* m1810;
    Owner* m1818;
    void* m1820;
    Owner* m1828;
    void* m1830;
    Owner* m1838;
    char _1840[0x60];
    void* m18a0;
    Owner* m18a8;
    void* m18b0;
    Owner* m18b8;
    void* m18c0;
    Owner* m18c8;
    unsigned m18d0;
};
struct C_75fdb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_75fdb0_2 {
    void sub_07632f0() noexcept;
};
struct C_75fdb0_3 {
    char _0[0x2d0];
    C_75fdb0_1* m2d0;
};
struct C_75fdb0_4 {
    void sub_001b730(void*);
    C_75fdb0_3* m0;
    Owner* m8;
};
struct C_75fdb0_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
void sub_07632f0(void*) noexcept;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_75fdb0::f_75fdb0() noexcept {
    C_75fdb0_1* x0_2;
    C_75fdb0_2* x0_3;
    unsigned x1_2;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    C_75fdb0_3* x8_3;
    C_75fdb0_4 fr10;
    if (m18d0 != 0) {
        fr10.sub_001b730(((C_75fdb0_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
        x8_3 = fr10.m0;
        if (x8_3) {
            x0_2 = x8_3->m2d0;
            x1_2 = m18d0;
            auto cw_ = [&]() INLINE {
                Owner* x20_12e = fr10.m8;
                if (x20_12e) {
                    x20_12e->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->v5(x1_2);
            cw.on = false;
        }
        m18d0 = 0;
        x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x20_3 = m18c8;
    m18c0 = nullptr;
    m18c8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = m18b8;
    m18b0 = nullptr;
    m18b8 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x20_5 = m18a8;
    m18a0 = nullptr;
    m18a8 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = m1838;
    m1830 = nullptr;
    m1838 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    x20_7 = m1808;
    m1800 = nullptr;
    m1808 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = m17f8;
    m17f0 = nullptr;
    m17f8 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    x20_9 = m1818;
    m1810 = nullptr;
    m1818 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x0_3 = m17e8;
    m17e0 = nullptr;
    m17e8 = nullptr;
    x0_3->sub_07632f0();
    sub_07632f0(nullptr);
    x20_10 = m17d8;
    m17d0 = nullptr;
    m17d8 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    x20_11 = m1828;
    m1820 = nullptr;
    m1828 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    sub_001de40();
}
}

}
// family 0x0750660 _ZN3per9at_7506608C_7506608f_750660Ev
// family 0x0750720 _ZN3per9at_7507208C_7507208f_750720Ev
// family 0x07507f0 _ZN3per9at_7507f08C_7507f08f_7507f0Ev
// family 0x0750ab0 _ZN3per9at_750ab08C_750ab08f_750ab0Ev
// family 0x0750c40 _ZN3per9at_750c408C_750c408f_750c40Ev
// family 0x0750cf0 _ZN3per9at_750cf08C_750cf08f_750cf0Ev
// family 0x0750d40 _ZN3per9at_750d408C_750d408f_750d40Ev
// family 0x0752780 _ZN3per9at_7527808C_7527808f_752780Ev
// family 0x0754ec0 _ZN3per9at_754ec08C_754ec08f_754ec0Ev
// family 0x0756060 _ZN3per9at_7560608C_7560608f_756060Ev
// family 0x0756a60 _ZN3per9at_756a608C_756a608f_756a60Ev
// family 0x0756c60 _ZN3per9at_756c608C_756c608f_756c60Ev
// family 0x0756cb0 _ZN3per9at_756cb08C_756cb08f_756cb0Ev
// family 0x0756e50 _ZN3per9at_756e508C_756e508f_756e50Ev
// family 0x0757030 _ZN3per9at_7570308C_7570308f_757030Ev
// family 0x07577d0 _ZN3per9at_7577d08C_7577d08f_7577d0Ev
// family 0x0757970 _ZN3per9at_7579708C_7579708f_757970Ev
// family 0x0757bc0 _ZN3per9at_757bc08C_757bc08f_757bc0Ev
// family 0x0757dc0 _ZN3per9at_757dc08C_757dc08f_757dc0Ev
// family 0x0757e40 _ZN3per9at_757e408C_757e408f_757e40Ej
// family 0x0758830 _ZN3per9at_7588308C_7588308f_758830Ev
// family 0x075e0c0 _ZN3per9at_75e0c08C_75e0c08f_75e0c0Ev
// family 0x075fdb0 _ZN3per9at_75fdb08C_75fdb08f_75fdb0Ev
