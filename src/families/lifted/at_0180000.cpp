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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_181070 {
struct C_181070_1;
struct C_181070_2;
struct C_181070_3;
struct C_181070;
struct C_181070_1 {
    void sub_07c5ec0(void*);
};
struct C_181070_2 {
    void sub_07c5ec0(void*);
};
struct C_181070_3 {
    void sub_07c5ec0(void*);
};
struct C_181070 {
    void f_181070();
    char _0[0xb88];
    C_181070_1 mb88;
    char _b89[0x307];
    C_181070_2 me90;
    char _e91[0x7ef];
    C_181070_3 m1680;
};
void C_181070::f_181070() {
    mb88.sub_07c5ec0(this);
    me90.sub_07c5ec0(this);
    m1680.sub_07c5ec0(this);
}
}

namespace at_181f70 {
struct C_181f70_5;
struct C_181f70_3;
struct C_181f70_2;
struct C_181f70;
struct C_181f70_1;
struct C_181f70_4;
struct C_181f70_6;
struct C_181f70_5 {
    void sub_07c3440(unsigned);
};
struct C_181f70_3 {
    void sub_01826d0(unsigned);
};
struct C_181f70_2 {
};
struct C_181f70 {
    void sub_0182980(unsigned);
    void f_181f70();
    char _0[0x80];
    C_181f70_1* m80;
    char _88[0x1d8];
    C_181f70_2 m260;
    char _261[0xd8f];
    C_181f70_3 mff0;
    char _ff1[0x3ff];
    C_181f70_4* m13f0;
    char _13f8[0x88];
    C_181f70_5 m1480;
    char _1481[0x17f];
    unsigned char m1600;
    char _1601[0x7];
    unsigned char m1608;
    char _1609[0x67];
    unsigned char m1670;
    unsigned char m1671;
    char _1672[0xa];
    unsigned char m167c;
    unsigned char m167d;
    char _167e[0xa];
    C_181f70_6* m1688;
    void* m1690;
    char _1698[0xc];
    unsigned m16a4;
    char _16a8[0x18];
    unsigned m16c0;
    unsigned char m16c4;
    char _16c5[0x3];
    unsigned m16c8;
    unsigned char m16cc;
    char _16cd[0x3];
    unsigned m16d0;
    unsigned char m16d4;
};
struct C_181f70_1 {
    void sub_0fb68e0(void*);
};
struct C_181f70_4 {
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
struct C_181f70_6 {
    void sub_07c6380(void*, void*);
};
void C_181f70::f_181f70() {
    C_181f70_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m13f0->v24();
    if (m1608 != 0) {
        m1600 = 0;
        m1480.sub_07c3440(0);
    }
    m1670 = 10;
    m167c = 1;
    m16a4 = 0;
    m1688->sub_07c6380(m1690, &nn::util::Vector3f::ConstantZero);
    m167d = 0;
    m1671 = 0;
    m16c0 = 0;
    m16c4 = 0;
    m16c8 = 0;
    m16cc = 0;
    m16d0 = 0;
    m16d4 = 0;
    sub_0182980(2);
    mff0.sub_01826d0(1);
}
}

namespace at_182850 {
struct C_182850_2;
struct C_182850;
struct C_182850_1;
struct C_182850_3;
struct C_182850_4;
struct C_182850_2 {
    void sub_01826d0(unsigned);
};
struct C_182850 {
    void f_182850(unsigned char p1, unsigned short p2, unsigned p3, unsigned p4);
    char _0[0xff0];
    C_182850_2 mff0;
    char _ff1[0x3ff];
    C_182850_1* m13f0;
    char _13f8[0x8];
    C_182850_3* m1400;
    char _1408[0x8];
    C_182850_4* m1410;
    char _1418[0x264];
    unsigned char m167c;
};
struct C_182850_1 {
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
    virtual void v22(unsigned);
    virtual bool v23();
};
struct C_182850_3 {
    void sub_0e3e310();
};
struct C_182850_4 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_182850::f_182850(unsigned char p1, unsigned short p2, unsigned p3, unsigned p4) {
    unsigned x8_1 = p1;
    if (x8_1 == 4) {
        return;
    }
    if ((unsigned long)p3 >> 0 & 1 || x8_1 == 3) {
        m1400->sub_0e3e310();
    }
    if (p2 != 0) {
        unsigned x8_2 = p1;
        if (x8_2 <= 3 && x8_2 != 1) {
            m1410->sub_00e84b0(0, 0);
            C_182850_1* x0_3 = m13f0;
            x0_3->v22(p2);
        }
    }
    C_182850_1* x0_4 = m13f0;
    if (x0_4->v23()) {
        if (p1 == 3) {
            mff0.sub_01826d0(10);
            return;
        }
        mff0.sub_01826d0(8);
        return;
    }
    if ((p1 == 1 || p1 == 2)) {
        mff0.sub_01826d0(4);
        return;
    }
    if (p2 != 0) {
        if (p1 == 3) {
            mff0.sub_01826d0(7);
        } else {
            mff0.sub_01826d0(3);
        }
        m167c = p4;
    }
}
}

namespace at_183250 {
struct C_183250;
struct C_183250_1;
struct C_183250_2;
struct C_183250_3;
struct C_183250_4;
struct C_183250_5;
struct C_183250_6;
struct C_183250_7;
struct C_183250 {
    void sub_0186140(unsigned, float);
    void f_183250();
    char _0[0x13c0];
    C_183250_5* m13c0;
    char _13c8[0x8];
    C_183250_6* m13d0;
    char _13d8[0x8];
    C_183250_7* m13e0;
    char _13e8[0x18];
    C_183250_3* m1400;
    char _1408[0x274];
    unsigned short m167c;
    char _167e[0x42];
    unsigned m16c0;
    unsigned char m16c4;
};
struct C_183250_1 {
    void* m0;
    unsigned long m8;
};
struct C_183250_2 {
    void* m0;
    unsigned long m8;
};
struct C_183250_3 {
    char _0[0x58];
    C_183250_4* m58;
};
struct C_183250_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_183250_5 {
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
struct C_183250_6 {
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
struct C_183250_7 {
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
extern char data_16dc7b9;
extern char data_16de584;
void C_183250::f_183250() {
    C_183250_1 fr10;
    C_183250_2 fr0;
    m13c0->v21(1);
    m13d0->v21(1);
    m13e0->v21(0);
    sub_0186140(0, 0.10000000149011612f);
    m16c0 = 0;
    m16c4 = 0;
    C_183250_3* x8_9 = m1400;
    m167c = 1;
    fr0.m0 = &data_16de584;
    fr0.m8 = 9;
    C_183250_4* x0_5 = x8_9->m58;
    if (x0_5) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_5->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_183320 {
struct C_183320_2;
struct C_183320;
struct C_183320_1;
struct C_183320_3;
struct C_183320_2 {
    void sub_01826d0(unsigned);
};
struct C_183320 {
    void f_183320();
    char _0[0xff0];
    C_183320_2 mff0;
    char _ff1[0x3ff];
    C_183320_1* m13f0;
    char _13f8[0x2d0];
    float m16c8;
};
struct C_183320_1 {
    char _0[0x160];
    C_183320_3* m160;
    char _168[0x128];
    float m290;
};
struct C_183320_3 {
    char _0[0x4];
    float m4;
};
void C_183320::f_183320() {
    if (m16c8 <= 0.0f) {
        C_183320_1* x8_1 = m13f0;
        float s0_2 = x8_1->m160->m4;
        if (!(x8_1->m290 <= s0_2 * s0_2)) {
            return;
        }
        mff0.sub_01826d0(2);
        return;
    }
}
}

namespace at_183360 {
struct C_183360_1;
struct C_183360_2;
struct C_183360;
struct C_183360_1 {
    void sub_07c35c0(void*, float);
};
struct C_183360_2 {
};
struct C_183360 {
    void f_183360();
    char _0[0x1470];
    C_183360_1 m1470;
    char _1471[0x19f];
    C_183360_2 m1610;
    char _1611[0x5f];
    unsigned short m1670;
    char _1672[0x56];
    float m16c8;
    unsigned char m16cc;
};
void C_183360::f_183360() {
    m1470.sub_07c35c0(&m1610, 0.10000000149011612f);
    m1670 = 10;
    m16c8 = 3.0f;
    m16cc = 1;
}
}

namespace at_1833c0 {
struct C_1833c0_2;
struct C_1833c0_1;
struct C_1833c0;
struct C_1833c0_2 {
    void sub_07c3840();
};
struct C_1833c0_1 {
    void sub_01826d0(unsigned);
};
struct C_1833c0 {
    void sub_01862d0();
    void f_1833c0();
    char _0[0xff0];
    C_1833c0_1 mff0;
    char _ff1[0x48f];
    C_1833c0_2 m1480;
    char _1481[0xc];
    unsigned char m148d;
    char _148e[0x172];
    unsigned char m1600;
    char _1601[0x7];
    unsigned char m1608;
    char _1609[0x68];
    unsigned char m1671;
};
void C_1833c0::f_1833c0() {
    if (m1608 == 0) {
        goto L1833fc;
    }
n1:;
    m1480.sub_07c3840();
    if (m1600 != 0) {
        goto L183408;
    }
L1833fc:;
    mff0.sub_01826d0(1);
L183408:;
    if (m1671 == 0 && m1608 != 0 && m148d == 3) {
        goto n5;
    }
L183418:;
    return;
n5:;
    sub_01862d0();
    m1671 = 1;
    goto L183418;
}
}

namespace at_183470 {
struct C_183470_1;
struct C_183470;
struct C_183470_2;
struct C_183470_1 {
    void sub_01826d0(unsigned);
};
struct C_183470 {
    void f_183470();
    char _0[0xff0];
    C_183470_1 mff0;
    char _ff1[0x3af];
    C_183470_2* m13a0;
    char _13a8[0x2c8];
    unsigned char m1670;
    char _1671[0xb];
    unsigned char m167c;
};
struct C_183470_2 {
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
void C_183470::f_183470() {
    if (m1670 == 10 || m13a0->v23(0) >> 0 & 1) {
        mff0.sub_01826d0(m167c);
        return;
    }
}
}

namespace at_1834d0 {
struct C_1834d0_5;
struct C_1834d0_6;
struct C_1834d0;
struct C_1834d0_1;
struct C_1834d0_2;
struct C_1834d0_3;
struct C_1834d0_4;
struct C_1834d0_5 {
    void sub_07c35c0(void*, float);
};
struct C_1834d0_6 {
};
struct C_1834d0 {
    void f_1834d0(unsigned char p1);
    char _0[0x13c0];
    C_1834d0_1* m13c0;
    char _13c8[0x8];
    C_1834d0_2* m13d0;
    char _13d8[0x8];
    C_1834d0_3* m13e0;
    char _13e8[0x18];
    C_1834d0_4* m1400;
    char _1408[0x68];
    C_1834d0_5 m1470;
    char _1471[0x1cf];
    C_1834d0_6 m1640;
    char _1641[0x2f];
    unsigned char m1670;
    char _1671[0x4f];
    float m16c0;
    unsigned char m16c4;
};
struct C_1834d0_1 {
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
struct C_1834d0_2 {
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
struct C_1834d0_3 {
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
struct C_1834d0_4 {
    void sub_0e3e550();
};
void C_1834d0::f_1834d0(unsigned char p1) {
    m13c0->v21(0);
    m13d0->v21(0);
    m13e0->v21(1);
    m1470.sub_07c35c0(&m1640, 0.10000000149011612f);
    m1670 = 10;
    if (p1 - 3 < 2u) {
        return;
    }
    m16c0 = 2.0f;
    m16c4 = 1;
    m1400->sub_0e3e550();
}
}

namespace at_1835a0 {
struct C_1835a0_2;
struct C_1835a0_1;
struct C_1835a0;
struct C_1835a0_2 {
    void sub_07c3840();
};
struct C_1835a0_1 {
    void sub_01826d0(unsigned);
};
struct C_1835a0 {
    void f_1835a0();
    char _0[0xff0];
    C_1835a0_1 mff0;
    char _ff1[0x48f];
    C_1835a0_2 m1480;
    char _1481[0x187];
    unsigned char m1608;
    char _1609[0xb7];
    float m16c0;
};
void C_1835a0::f_1835a0() {
    if (m1608 != 0) {
        m1480.sub_07c3840();
    }
    if (!(m16c0 <= 0.0f)) {
        return;
    }
    mff0.sub_01826d0(6);
}
}

namespace at_183600 {
struct C_183600_6;
struct C_183600;
struct C_183600_1;
struct C_183600_2;
struct C_183600_3;
struct C_183600_4;
struct C_183600_5;
struct C_183600_6 {
    void sub_07c37f0(float);
};
struct C_183600 {
    void f_183600();
    char _0[0x1400];
    C_183600_3* m1400;
    char _1408[0x68];
    C_183600_6 m1470;
};
struct C_183600_1 {
    void* m0;
    unsigned long m8;
};
struct C_183600_2 {
    void* m0;
    unsigned long m8;
};
struct C_183600_3 {
    char _0[0x58];
    C_183600_4* m58;
};
struct C_183600_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_183600_5 {
    float m0;
};
extern C_183600_5 data_16af96c;
extern char data_16dc7b9;
extern char data_16de584;
void C_183600::f_183600() {
    C_183600_1 fr10;
    C_183600_2 fr0;
    m1470.sub_07c37f0(data_16af96c.m0);
    C_183600_3* x8_3 = m1400;
    fr0.m0 = &data_16de584;
    fr0.m8 = 9;
    C_183600_4* x0_2 = x8_3->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_183680 {
struct C_183680_2;
struct C_183680_1;
struct C_183680;
struct C_183680_2 {
    void sub_07c3840();
};
struct C_183680_1 {
    void sub_01826d0(unsigned);
};
struct C_183680 {
    void f_183680();
    char _0[0xff0];
    C_183680_1 mff0;
    char _ff1[0x48f];
    C_183680_2 m1480;
    char _1481[0x17f];
    unsigned char m1600;
    char _1601[0x7];
    unsigned char m1608;
};
void C_183680::f_183680() {
    if (m1608 != 0) {
        m1480.sub_07c3840();
        if (m1600 != 0) {
            return;
        }
        mff0.sub_01826d0(1);
        return;
    }
    mff0.sub_01826d0(1);
}
}

namespace at_1836e0 {
struct C_1836e0_2;
struct C_1836e0;
struct C_1836e0_3;
struct C_1836e0_1;
struct C_1836e0_2 {
    void sub_07c62b0(void*) noexcept;
};
struct C_1836e0 {
    void f_1836e0() noexcept;
    char _0[0x80];
    C_1836e0_1* m80;
    char _88[0x15f8];
    C_1836e0_2 m1680;
};
struct C_1836e0_3 {
};
struct C_1836e0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_1836e0_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_1836e0::f_1836e0() noexcept {
    void* x1_1;
    C_1836e0_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x1_1 = &x20_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    m1680.sub_07c62b0(x1_1);
}
}

namespace at_183740 {
struct C_183740_5;
struct C_183740_7;
struct C_183740_8;
struct C_183740_6;
struct C_183740;
struct C_183740_1;
struct C_183740_2;
struct C_183740_3;
struct C_183740_4;
struct C_183740_5 {
    void sub_01826d0(unsigned);
};
struct C_183740_7 {
    void sub_07c3840();
};
struct C_183740_8 {
    unsigned sub_07c6490();
};
struct C_183740_6 {
    void sub_07c37f0(float);
};
struct C_183740 {
    void f_183740();
    char _0[0xff0];
    C_183740_5 mff0;
    char _ff1[0x40f];
    C_183740_3* m1400;
    char _1408[0x68];
    C_183740_6 m1470;
    char _1471[0xf];
    C_183740_7 m1480;
    char _1481[0xc];
    unsigned char m148d;
    char _148e[0x172];
    unsigned char m1600;
    char _1601[0x7];
    unsigned char m1608;
    char _1609[0x77];
    C_183740_8 m1680;
};
struct C_183740_1 {
    void* m0;
    unsigned long m8;
};
struct C_183740_2 {
    void* m0;
    unsigned long m8;
};
struct C_183740_3 {
    char _0[0x58];
    C_183740_4* m58;
};
struct C_183740_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16de584;
void C_183740::f_183740() {
    if (m1608 == 0) {
        mff0.sub_01826d0(1);
        return;
    }
    m1480.sub_07c3840();
    if (m1600 == 0) {
        mff0.sub_01826d0(1);
        return;
    }
    C_183740_1 fr10;
    C_183740_2 fr0;
    if (m1608 != 0 && m148d == 2 && m1680.sub_07c6490() >> 0 & 1) {
        m1470.sub_07c37f0(0.06666699796915054f);
        C_183740_3* x8_12 = m1400;
        fr0.m0 = &data_16de584;
        fr0.m8 = 9;
        C_183740_4* x0_5 = x8_12->m58;
        if (x0_5) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_5->sub_10d4ee0(&fr10, &fr0);
        }
    }
}
}

namespace at_1838a0 {
struct C_1838a0 {
    void sub_0186140(unsigned, float);
    void f_1838a0();
};
void C_1838a0::f_1838a0() {
    sub_0186140(4, 0.05000000074505806f);
}
}

namespace at_183a30 {
struct C_183a30_1;
struct C_183a30;
struct C_183a30_2;
struct C_183a30_1 {
    void sub_01826d0(unsigned);
};
struct C_183a30 {
    void f_183a30();
    char _0[0xff0];
    C_183a30_1 mff0;
    char _ff1[0x3af];
    C_183a30_2* m13a0;
    char _13a8[0x2c8];
    unsigned char m1670;
};
struct C_183a30_2 {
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
void C_183a30::f_183a30() {
    if (m1670 == 10 || m13a0->v23(0) >> 0 & 1) {
        mff0.sub_01826d0(11);
        return;
    }
}
}

namespace at_183bc0 {
struct C_183bc0_3;
struct C_183bc0;
struct C_183bc0_1;
struct C_183bc0_2;
struct C_183bc0_4;
struct C_183bc0_5;
struct C_183bc0_3 {
    void sub_01826d0(unsigned);
};
struct C_183bc0 {
    void f_183bc0();
    char _0[0xff0];
    C_183bc0_3 mff0;
    char _ff1[0x39f];
    C_183bc0_1* m1390;
    char _1398[0x8];
    C_183bc0_4* m13a0;
    char _13a8[0x8];
    C_183bc0_5* m13b0;
    char _13b8[0x2b8];
    unsigned char m1670;
    char _1671[0x3];
    unsigned m1674;
    unsigned m1678;
    char _167c[0x54];
    float m16d0;
};
struct C_183bc0_1 {
    C_183bc0_2* m0;
};
struct C_183bc0_2 {
    char _0[0xa0];
    void* ma0;
};
struct C_183bc0_4 {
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
struct C_183bc0_5 {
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
void C_183bc0::f_183bc0() {
    float s0_1 = m16d0;
    if (s0_1 <= 0.0f) {
        C_183bc0_1* x0_1 = m1390;
        C_183bc0_2* x8_1 = x0_1->m0;
        unsigned x1_1 = m1674;
        void* x8_2 = x8_1->ma0;
        ((void (*)(unsigned long, unsigned, unsigned, float))x8_2)((unsigned long)x0_1, x1_1, 0, s0_1);
        C_183bc0_1* x0_2 = m1390;
        C_183bc0_2* x8_3 = x0_2->m0;
        unsigned x1_2 = m1678;
        void* x8_4 = x8_3->ma0;
        ((void (*)(unsigned long, unsigned, unsigned))x8_4)((unsigned long)x0_2, x1_2, 0);
        m13b0->v21(0);
    }
    if (m1670 == 10 || m13a0->v23(0) >> 0 & 1) {
        mff0.sub_01826d0(11);
        return;
    }
}
}

namespace at_184a20 {
struct C_184a20;
struct C_184a20_1;
struct C_184a20_2;
struct C_184a20_3;
struct C_184a20_4;
struct C_184a20 {
    void f_184a20(C_184a20_2* x1, C_184a20_3* x2, C_184a20_4* x3);
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    C_184a20_1* m28;
};
struct C_184a20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_184a20_2 {
    void* m0;
    Owner* m8;
};
struct C_184a20_3 {
    void* m0;
    Owner* m8;
};
struct C_184a20_4 {
    void* m0;
    C_184a20_1* m8;
};
void C_184a20::f_184a20(C_184a20_2* x1, C_184a20_3* x2, C_184a20_4* x3) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x22_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x22_1) {
        x22_1->__release_shared();
    }
    void* x9_2 = x2->m0;
    Owner* x8_2 = x2->m8;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x21_2 = m18;
    m10 = x9_2;
    m18 = x8_2;
    if (x21_2) {
        x21_2->__release_shared();
    }
    void* x9_3 = x3->m0;
    C_184a20_1* x8_3 = x3->m8;
    if (x8_3) {
        ((Owner*)x8_3)->__add_shared();
    }
    C_184a20_1* x20_2 = m28;
    m20 = x9_3;
    m28 = x8_3;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_184c10 {
struct C_184c10;
struct C_184c10_1;
struct C_184c10_3;
struct C_184c10_2;
struct C_184c10 {
    void f_184c10(void* x1, C_184c10_1* x2);
    char _0[0x8];
    C_184c10_2* m8;
};
struct C_184c10_1 {
    unsigned char m0;
};
struct C_184c10_3 {
    void sub_01826d0(unsigned);
};
struct C_184c10_2 {
    char _0[0xff0];
    C_184c10_3 mff0;
};
void C_184c10::f_184c10(void* x1, C_184c10_1* x2) {
    m8->mff0.sub_01826d0(x2->m0);
}
}

namespace at_184d70 {
struct Own;
struct C_184d70 {
    void f_184d70(void* x1, void* x2);
    void* m0;
};
void sub_0182190(unsigned long, void*, void*, unsigned);
void C_184d70::f_184d70(void* x1, void* x2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        sub_0182190(x22_2, x1, x2, 0);
    }
}
}

namespace at_188ba0 {
struct C_188ba0;
struct C_188ba0_2;
struct C_188ba0_1;
struct C_188ba0 {
    void f_188ba0();
    C_188ba0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_188ba0_2 {
};
struct C_188ba0_1 {
    char _0[0x48];
    C_188ba0_2 m48;
};
extern C_188ba0_1 data_1b62de8;
void C_188ba0::f_188ba0() {
    m40 = nullptr;
    m0 = &data_1b62de8;
    m8 = &data_1b62de8.m48;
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

namespace at_18c710 {
struct C_18c710;
struct C_18c710_1;
struct C_18c710_2;
struct C_18c710_3;
struct C_18c710_4;
struct C_18c710 {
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
    void sub_0190b50();
    void sub_0190bf0();
    void sub_0190e30();
    void sub_01910f0();
    void sub_0191420();
    void sub_0191690();
    void sub_0191840(void*);
    void sub_0191db0(void*);
    void sub_01927a0();
    void sub_0192b30();
    void sub_0192d70(void*);
    void sub_01934e0(void*);
    void sub_0193780();
    void sub_0193b30();
    void sub_0193d30(void*);
    void sub_0fac040();
    void f_18c710();
    void* m8;
    void* m10;
    char _18[0x238];
    C_18c710_4* m250;
};
struct C_18c710_1 {
    void sub_0187ec0();
};
struct C_18c710_2 {
    void sub_018ddf0(void*, void*);
    void* m0;
    C_18c710_1* m8;
};
struct C_18c710_3 {
    void* m0;
    C_18c710_1* m8;
};
struct C_18c710_4 {
    unsigned sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_18c710::f_18c710() {
    void* x1_2;
    C_18c710_1* x20_1;
    C_18c710_1* x21_1;
    void* x2_1;
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        sub_0190b50();
        sub_0fac040();
        return;
    }
    x1_2 = m8;
    x2_1 = m10;
    C_18c710_2 fr10;
    C_18c710_3 fr0;
    fr10.sub_018ddf0(x1_2, x2_1);
    x20_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_weak();
    }
    x20_1->sub_0187ec0();
    sub_0190bf0();
    sub_0190e30();
    sub_01910f0();
    sub_0191420();
    sub_0191690();
    sub_0191840(&fr0);
    sub_0191db0(&fr0);
    sub_01927a0();
    sub_0192b30();
    sub_0192d70(&fr0);
    sub_01934e0(&fr0);
    sub_0193780();
    sub_0193b30();
    sub_0193d30(&fr0);
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            ((Owner*)x20_1)->__release_weak();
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
    if (x20_1) {
        ((Owner*)x20_1)->__release_weak();
    }
}
}

namespace at_18ca30 {
struct C_18ca30;
struct C_18ca30_1;
struct C_18ca30_2;
struct C_18ca30 {
    void sub_001de40();
    void sub_018ea50(unsigned);
    void sub_018ec60(unsigned);
    void f_18ca30();
    char _0[0x1560];
    C_18ca30_1* m1560;
    C_18ca30_2* m1568;
};
struct C_18ca30_1 {
    void sub_018ee50();
};
struct C_18ca30_2 {
    void sub_0188c00();
};
LOCAL void C_18ca30::f_18ca30() {
    sub_018ea50(0);
    sub_018ec60(0);
    C_18ca30_1* x0_2 = m1560;
    if (x0_2) {
        [&]() INLINE noexcept { x0_2->sub_018ee50(); }();
        m1560 = nullptr;
        C_18ca30_2* x0_3 = m1568;
        m1568 = nullptr;
        x0_3->sub_0188c00();
    }
    sub_001de40();
}
}

namespace at_18d6b0 {
struct C_18d6b0;
struct C_18d6b0_1;
struct C_18d6b0 {
    void sub_0189b60(void*, void*);
    void f_18d6b0(void* x1, void* x2);
    char _0[0x1550];
    C_18d6b0_1* m1550;
};
struct C_18d6b0_1 {
    char _0[0xc0];
    void* mc0;
};
void C_18d6b0::f_18d6b0(void* x1, void* x2) {
    m1550->mc0 = nullptr;
    sub_0189b60(x1, x2);
}
}

namespace at_18dbc0 {
struct C_18dbc0;
struct C_18dbc0_1;
struct C_18dbc0 {
    unsigned f_18dbc0() noexcept;
    char _0[0x1140];
    unsigned char m1140;
    char _1141[0x40f];
    C_18dbc0_1* m1550;
};
struct C_18dbc0_1 {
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
unsigned C_18dbc0::f_18dbc0() noexcept {
    unsigned long x91;
    unsigned long x8_2 = m1140;
    if ((unsigned)x8_2 != 1) {
        if ((unsigned)x8_2 == 0) {
            x91 = (unsigned long)((int)m1550->v17() < 81);
            return x91 != 0;
        }
        return 0;
    }
    x91 = (unsigned long)((int)m1550->v17() < 51);
    return x91 != 0;
}
}

namespace at_18ec60 {
struct C_18ec60;
struct C_18ec60_1;
struct C_18ec60_2;
struct C_18ec60_3;
struct C_18ec60_4;
struct C_18ec60 {
    void f_18ec60(unsigned p1) noexcept;
    char _0[0x1700];
    C_18ec60_2* m1700;
    C_18ec60_2* m1708;
};
struct C_18ec60_1 {
    void sub_018f530() noexcept;
};
struct C_18ec60_2 {
    C_18ec60_4* m0;
    Owner* m8;
};
struct C_18ec60_3 {
    void sub_018f530() noexcept;
};
struct C_18ec60_4 {
    void sub_0a68110() noexcept;
    void sub_0fac040();
    char _0[0x410];
    unsigned char m410;
};
void C_18ec60::f_18ec60(unsigned p1) noexcept {
    Owner* x0_1;
    Owner* x0_7;
    Owner* x0_8;
    C_18ec60_1* x20_1;
    C_18ec60_2* x20_2;
    C_18ec60_3* x20_3;
    C_18ec60_4* x21_1;
    C_18ec60_2* x21_2;
    C_18ec60_4* x21_3;
    C_18ec60_2* x22_1;
    C_18ec60_2* x23_1;
    C_18ec60_2* x8_6;
    auto cw_ = [&]() INLINE {
        x20_3->sub_018f530();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x22_1 = m1700;
    x23_1 = m1708;
    if (x22_1 == x23_1) {
        goto L18ed70;
    }
n1:;
    if (!((unsigned long)p1 >> 0 & 1)) {
        goto L18ed88;
    }
L18ec94:;
    x0_1 = x22_1->m8;
    if (!x0_1) {
        goto lock1z;
    }
n3:;
    x20_1 = (C_18ec60_1*)x0_1->lock();
    goto lock1y;
lock1z:;
    x20_1 = nullptr;
lock1y:;
    if (!x20_1) {
        goto lock1o;
    }
lock1g:;
    x21_1 = x22_1->m0;
    goto n4;
lock1o:;
    x21_1 = nullptr;
n4:;
    if (!isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        goto L18ecf8;
    }
L18ecec:;
    x21_1->m410 = 1;
    x21_1->sub_0a68110();
L18ecf8:;
    x20_1->sub_018f530();
    x22_1 = x22_1 + 1;
    if (x22_1 != x23_1) {
        goto L18ec94;
    }
    goto L18ed40;
    x20_1 = nullptr;
    goto L18ecf8;
L18ed40:;
    x20_2 = m1700;
    x8_6 = m1708;
    if (x8_6 == x20_2) {
        goto L18ed6c;
    }
L18ed50:;
    x0_7 = x8_6[-1].m8;
    x21_2 = x8_6 - 1;
    if (!x0_7) {
        goto L18ed60;
    }
n10:;
    x0_7->__release_weak();
L18ed60:;
    x8_6 = x21_2;
    if (x20_2 != x21_2) {
        goto L18ed50;
    }
L18ed6c:;
    m1708 = x20_2;
L18ed70:;
    return;
L18ed88:;
    x0_8 = x22_1->m8;
    if (!x0_8) {
        goto lock2z;
    }
n12:;
    x20_3 = (C_18ec60_3*)x0_8->lock();
    goto lock2y;
lock2z:;
    x20_3 = nullptr;
lock2y:;
    if (!x20_3) {
        goto lock2o;
    }
lock2g:;
    x21_3 = x22_1->m0;
    goto n13;
lock2o:;
    x21_3 = nullptr;
n13:;
    if (!isAlive(Copy((const void*)x21_3, (Owner*)x20_3))) {
        goto L18ede8;
    }
L18ede0:;
    cw.on = true;
    x21_3->sub_0fac040();
    cw.on = false;
L18ede8:;
    x20_3->sub_018f530();
    x22_1 = x22_1 + 1;
    if (x22_1 != x23_1) {
        goto L18ed88;
    }
    goto L18ed40;
    x20_3 = nullptr;
    goto L18ede8;
}
}

namespace at_18fa90 {
struct C_18fa90;
struct C_18fa90_1;
struct C_18fa90_5;
struct C_18fa90_2;
struct C_18fa90_6;
struct C_18fa90_3;
struct C_18fa90_4;
struct C_18fa90 {
    void f_18fa90(void* x1);
    char _0[0x8];
    C_18fa90_2* m8;
};
struct C_18fa90_1 {
    void sub_018f590() noexcept;
};
struct C_18fa90_5 {
    void sub_018fcc0(void*);
};
struct C_18fa90_2 {
    char _0[0x16b0];
    C_18fa90_5 m16b0;
    char _16b1[0x7];
    C_18fa90_3* m16b8;
    unsigned long m16c0;
};
struct C_18fa90_6 {
};
struct C_18fa90_3 {
    void* m0;
    C_18fa90_1* m8;
    C_18fa90_6 m10;
};
struct C_18fa90_4 {
    void sub_018fbb0(void*);
    void* m0;
    C_18fa90_1* m8;
};
void C_18fa90::f_18fa90(void* x1) {
    C_18fa90_1* x19_1;
    C_18fa90_2* x20_1;
    void* x8_1;
    C_18fa90_3* x8_4;
    C_18fa90_1* x9_5;
    C_18fa90_4 fr0;
    x20_1 = m8;
    fr0.sub_018fbb0(x1);
    x8_1 = fr0.m0;
    x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        x8_4 = x20_1->m16b8;
        if (x8_4 < *(__typeof__(x8_4)*)&x20_1->m16c0) {
            x8_4->m0 = fr0.m0;
            x9_5 = fr0.m8;
            x8_4->m8 = x9_5;
            if (x9_5) {
                ((Owner*)x9_5)->__add_weak();
            }
            x20_1->m16b8 = (C_18fa90_3*)&x20_1->m16b8->m10;
        } else {
            {
            auto c4_ = [&]() INLINE {
                fr0.m8->sub_018f590();
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x20_1->m16b0.sub_018fcc0(&fr0);
            c4.on = false;
            }
        }
    }
    fr0.m8->sub_018f590();
}
}

}
// family 0x0181070 _ZN3per9at_1810708C_1810708f_181070Ev
// family 0x0181f70 _ZN3per9at_181f708C_181f708f_181f70Ev
// family 0x0182850 _ZN3per9at_1828508C_1828508f_182850Ehtjj
// family 0x0183250 _ZN3per9at_1832508C_1832508f_183250Ev
// family 0x0183320 _ZN3per9at_1833208C_1833208f_183320Ev
// family 0x0183360 _ZN3per9at_1833608C_1833608f_183360Ev
// family 0x01833c0 _ZN3per9at_1833c08C_1833c08f_1833c0Ev
// family 0x0183470 _ZN3per9at_1834708C_1834708f_183470Ev
// family 0x01834d0 _ZN3per9at_1834d08C_1834d08f_1834d0Eh
// family 0x01835a0 _ZN3per9at_1835a08C_1835a08f_1835a0Ev
// family 0x0183600 _ZN3per9at_1836008C_1836008f_183600Ev
// family 0x0183680 _ZN3per9at_1836808C_1836808f_183680Ev
// family 0x01836e0 _ZN3per9at_1836e08C_1836e08f_1836e0Ev
// family 0x0183740 _ZN3per9at_1837408C_1837408f_183740Ev
// family 0x01838a0 _ZN3per9at_1838a08C_1838a08f_1838a0Ev
// family 0x0183a30 _ZN3per9at_183a308C_183a308f_183a30Ev
// family 0x0183bc0 _ZN3per9at_183bc08C_183bc08f_183bc0Ev
// family 0x0184a20 _ZN3per9at_184a208C_184a208f_184a20EPNS0_10C_184a20_2EPNS0_10C_184a20_3EPNS0_10C_184a20_4E
// family 0x0184c10 _ZN3per9at_184c108C_184c108f_184c10EPvPNS0_10C_184c10_1E
// family 0x0184d70 _ZN3per9at_184d708C_184d708f_184d70EPvS2_
// family 0x0188ba0 _ZN3per9at_188ba08C_188ba08f_188ba0Ev
// family 0x018c710 _ZN3per9at_18c7108C_18c7108f_18c710Ev
// family 0x018ca30 _ZN3per9at_18ca308C_18ca308f_18ca30Ev
// family 0x018d6b0 _ZN3per9at_18d6b08C_18d6b08f_18d6b0EPvS2_
// family 0x018dbc0 _ZN3per9at_18dbc08C_18dbc08f_18dbc0Ev
// family 0x018ec60 _ZN3per9at_18ec608C_18ec608f_18ec60Ej
// family 0x018fa90 _ZN3per9at_18fa908C_18fa908f_18fa90EPv
