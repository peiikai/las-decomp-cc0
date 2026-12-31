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

namespace per {
namespace at_3e49c0 {
struct C_3e49c0;
struct C_3e49c0_1;
struct C_3e49c0_2;
struct C_3e49c0_3;
struct C_3e49c0 {
    void sub_001de40();
    void f_3e49c0();
    char _0[0x1778];
    C_3e49c0_1* m1778;
    C_3e49c0_2* m1780;
    char _1788[0x60];
    void* m17e8;
    C_3e49c0_3* m17f0;
};
struct C_3e49c0_1 {
    void sub_03e6fe0();
};
struct C_3e49c0_2 {
    void sub_03dfc50();
};
struct C_3e49c0_3 {
    void sub_03e7330();
};
void sub_03dfc50(void*);
void sub_03e7330(void*);
LOCAL void C_3e49c0::f_3e49c0() {
    C_3e49c0_1* x0_1 = m1778;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_03e6fe0(); }();
    }
    m1778 = nullptr;
    C_3e49c0_2* x0_2 = m1780;
    m1780 = nullptr;
    x0_2->sub_03dfc50();
    sub_03dfc50(nullptr);
    m17e8 = nullptr;
    C_3e49c0_3* x0_4 = m17f0;
    m17f0 = nullptr;
    x0_4->sub_03e7330();
    sub_03e7330(nullptr);
    sub_001de40();
}
}

namespace at_3e5270 {
struct C_3e5270_2;
struct C_3e5270;
struct C_3e5270_1;
struct C_3e5270_2 {
    void sub_03e59a0(unsigned);
};
struct C_3e5270 {
    void sub_03ded90(unsigned, void*, void*);
    void f_3e5270(C_3e5270_1* x1, void* x2, void* x3);
    char _0[0xff0];
    C_3e5270_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_3e5270_1 {
    unsigned char m0;
};
void C_3e5270::f_3e5270(C_3e5270_1* x1, void* x2, void* x3) {
    sub_03ded90((unsigned)(unsigned long)x1, x2, x3);
    if (x1->m0 == 3 || mffd != 2) {
        return;
    }
    mff0.sub_03e59a0(5);
}
}

namespace at_3e5650 {
struct C_3e5650;
struct C_3e5650_1;
struct C_3e5650_3;
struct C_3e5650_2;
struct C_3e5650 {
    void f_3e5650(void* x1, C_3e5650_2* x2);
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x142e];
    C_3e5650_1* m14d0;
};
struct C_3e5650_1 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_3e5650_3 {
    void sub_0154460(unsigned);
};
struct C_3e5650_2 {
    char _0[0x20];
    C_3e5650_3 m20;
};
void C_3e5650::f_3e5650(void* x1, C_3e5650_2* x2) {
    C_3e5650_1* x8_1 = m14d0;
    if ((int)*(short*)((char*)x8_1 + 196) < (int)*(short*)((char*)x8_1 + 198)) {
        return;
    }
    x8_1->mc0 = 0xa00003dcccccdul;
    x2->m20.sub_0154460(ma0);
}
}

namespace at_3e6bd0 {
struct C_3e6bd0_7;
struct C_3e6bd0_8;
struct C_3e6bd0;
struct C_3e6bd0_1;
struct C_3e6bd0_2;
struct C_3e6bd0_3;
struct C_3e6bd0_4;
struct C_3e6bd0_5;
struct C_3e6bd0_6;
struct C_3e6bd0_7 {
    void sub_03e59a0(unsigned);
    void sub_03e6d80();
};
struct C_3e6bd0_8 {
    void sub_07c5b80(void*);
};
struct C_3e6bd0 {
    void f_3e6bd0();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_3e6bd0_4* m80;
    char _88[0xf68];
    C_3e6bd0_7 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x472];
    void* m1470;
    char _1478[0x58];
    C_3e6bd0_3* m14d0;
    char _14d8[0x38];
    C_3e6bd0_8 m1510;
    char _1511[0xf];
    void* m1520;
    void* m1528;
    char _1530[0xc];
    unsigned m153c;
    char _1540[0x10];
    unsigned char m1550;
    char _1551[0x28f];
    float m17e0;
    unsigned char m17e4;
    char _17e5[0x3];
    C_3e6bd0_5* m17e8;
};
struct C_3e6bd0_1 {
    void* m0;
    void* m8;
};
struct C_3e6bd0_2 {
    unsigned char m0;
    char _1[0xf];
};
struct C_3e6bd0_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_3e6bd0_4 {
    void sub_0fb73c0(void*);
};
struct C_3e6bd0_5 {
    void sub_0156f20();
};
struct C_3e6bd0_6 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_3e6bd0_6 data_1cc6e88;
void C_3e6bd0::f_3e6bd0() {
    C_3e6bd0_1 fr10;
    C_3e6bd0_2 fr0;
    C_3e6bd0_3* x0_1 = m14d0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_03e59a0(x0_2);
        }
    }
    mff0.sub_03e6d80();
    if (!(m40 >> 31 & 1)) {
        m1510.sub_07c5b80(&m14d0);
        fr10.m8 = m1528;
        fr10.m0 = m1520;
        if (mffd - 6 <= 3u) {
            *(V4*)&fr10 = vNeg(*(V4*)&fr10);
        }
        void* x0_6 = m1470;
        float s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr0, x0_6, (unsigned long)&fr10, 0.0f, s1_1);
        m1550 = fr0.m0;
        *(V4*)&fr0 = sub_07c58a0(m153c);
        C_3e6bd0_4* x0_8 = m80;
        if (x0_8) {
            x0_8->sub_0fb73c0(&fr0);
        }
    }
    if (m17e4 != 0) {
        float s0_6 = m17e0 - data_1cc6e88.m0;
        m17e0 = (s0_6 < 0.0f ? 0.0f : s0_6);
    }
    C_3e6bd0_5* x0_9 = m17e8;
    if (x0_9) {
        x0_9->sub_0156f20();
    }
}
}

namespace at_3e6d80 {
struct C_3e6d80 {
    void sub_03e59a0(unsigned);
    void sub_03e6dd0();
    void f_3e6d80();
    char _0[0x8];
    unsigned m8;
    char _c[0x1];
    unsigned char md;
};
void C_3e6d80::f_3e6d80() {
    if (md == 255) {
        sub_03e59a0(0);
    }
    sub_03e6dd0();
    m8 = m8 + 1;
}
}

namespace at_3e76c0 {
struct C_3e76c0 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void f_3e76c0();
};
void C_3e76c0::f_3e76c0() {
    sub_03f30d0(0, 0.0f);
    sub_03f32f0(0);
}
}

namespace at_3e7700 {
struct C_3e7700 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void f_3e7700();
    char _0[0x17e0];
    float m17e0;
    unsigned char m17e4;
};
void C_3e7700::f_3e7700() {
    sub_03f30d0(1, 0.0f);
    sub_03f32f0(1);
    m17e0 = 0.166667f;
    m17e4 = 1;
}
}

namespace at_3e7750 {
struct C_3e7750_1;
struct C_3e7750;
struct C_3e7750_1 {
    void sub_03e59a0(unsigned);
};
struct C_3e7750 {
    void f_3e7750();
    char _0[0xff0];
    C_3e7750_1 mff0;
    char _ff1[0x7ef];
    float m17e0;
};
void C_3e7750::f_3e7750() {
    if (!(m17e0 <= 0.0f)) {
        return;
    }
    mff0.sub_03e59a0(2);
}
}

namespace at_3e7770 {
struct C_3e7770_2;
struct C_3e7770_3;
struct C_3e7770;
struct C_3e7770_1;
struct C_3e7770_2 {
    void sub_03e59a0(unsigned);
};
struct C_3e7770_3 {
};
struct C_3e7770 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void sub_03f4100(void*, unsigned);
    void f_3e7770();
    char _0[0xff0];
    C_3e7770_2 mff0;
    char _ff1[0x543];
    float m1534;
    float m1538;
    char _153c[0x8];
    unsigned m1544;
    float m1548;
    char _154c[0x1e4];
    unsigned char m1730;
    char _1731[0x1f];
    C_3e7770_3 m1750;
};
struct C_3e7770_1 {
    float m0;
};
extern C_3e7770_1 data_1cc6e7c;
void C_3e7770::f_3e7770() {
    if (m1730 != 0) {
        sub_03f30d0(2, 0.08333300054073334f);
        sub_03f32f0(2);
        float s0_3 = 7.0f / data_1cc6e7c.m0;
        m1534 = s0_3;
        m1538 = 0.5f;
        sub_03f4100(&m1750, 0);
        m1544 = 167026496;
        m1548 = 0.5f;
        return;
    }
    mff0.sub_03e59a0(1);
}
}

namespace at_3e7810 {
struct C_3e7810_1;
struct C_3e7810;
struct C_3e7810_1 {
    void sub_03e59a0(unsigned);
};
struct C_3e7810 {
    unsigned sub_03f4050();
    void f_3e7810();
    char _0[0xff0];
    C_3e7810_1 mff0;
};
void C_3e7810::f_3e7810() {
    if (sub_03f4050() >> 0 & 1) {
        mff0.sub_03e59a0(3);
        return;
    }
}
}

namespace at_3e7850 {
struct C_3e7850_1;
struct C_3e7850_2;
struct C_3e7850;
struct C_3e7850_1 {
    void sub_07c35c0(void*, float);
};
struct C_3e7850_2 {
};
struct C_3e7850 {
    void sub_03f32f0(unsigned);
    void f_3e7850();
    char _0[0x1534];
    unsigned m1534;
    float m1538;
    char _153c[0x15];
    unsigned char m1551;
    char _1552[0xe];
    C_3e7850_1 m1560;
    char _1561[0x19f];
    C_3e7850_2 m1700;
    char _1701[0xdf];
    float m17e0;
    unsigned char m17e4;
};
void C_3e7850::f_3e7850() {
    m1560.sub_07c35c0(&m1700, 0.016666999086737633f);
    m1551 = 11;
    sub_03f32f0(1);
    m1534 = 0;
    m1538 = 0.5f;
    m17e0 = 0.25f;
    m17e4 = 0;
}
}

namespace at_3e7b20 {
struct C_3e7b20_1;
struct C_3e7b20;
struct C_3e7b20_1 {
    void sub_03e59a0(unsigned);
};
struct C_3e7b20 {
    unsigned sub_03f3470();
    void f_3e7b20();
    char _0[0xff0];
    C_3e7b20_1 mff0;
};
void C_3e7b20::f_3e7b20() {
    if (sub_03f3470() >> 0 & 1) {
        return;
    }
    mff0.sub_03e59a0(2);
}
}

namespace at_3e7f40 {
struct C_3e7f40_1;
struct C_3e7f40;
struct C_3e7f40_1 {
    void sub_03e59a0(unsigned);
};
struct C_3e7f40 {
    unsigned sub_03f3470();
    void f_3e7f40();
    char _0[0xff0];
    C_3e7f40_1 mff0;
};
void C_3e7f40::f_3e7f40() {
    if (sub_03f3470() >> 0 & 1) {
        return;
    }
    mff0.sub_03e59a0(7);
}
}

namespace at_3e7f80 {
struct C_3e7f80_2;
struct C_3e7f80_3;
struct C_3e7f80;
struct C_3e7f80_1;
struct C_3e7f80_2 {
    void sub_03e59a0(unsigned);
};
struct C_3e7f80_3 {
};
struct C_3e7f80 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void sub_03f4100(void*, unsigned);
    void f_3e7f80();
    char _0[0xff0];
    C_3e7f80_2 mff0;
    char _ff1[0x543];
    float m1534;
    float m1538;
    char _153c[0x8];
    unsigned m1544;
    float m1548;
    char _154c[0x1e4];
    unsigned char m1730;
    char _1731[0x1f];
    C_3e7f80_3 m1750;
};
struct C_3e7f80_1 {
    float m0;
};
extern C_3e7f80_1 data_1cc6e7c;
void C_3e7f80::f_3e7f80() {
    if (m1730 != 0) {
        sub_03f30d0(6, 0.06666699796915054f);
        sub_03f32f0(3);
        float s0_3 = 7.0f / data_1cc6e7c.m0;
        m1534 = s0_3;
        m1538 = 0.5f;
        sub_03f4100(&m1750, 1);
        m1544 = 167026496;
        m1548 = 0.5f;
        return;
    }
    mff0.sub_03e59a0(1);
}
}

namespace at_3e8020 {
struct C_3e8020_2;
struct C_3e8020;
struct C_3e8020_1;
struct C_3e8020_2 {
    void sub_03e59a0(unsigned);
};
struct C_3e8020 {
    unsigned sub_03f4050();
    void f_3e8020();
    char _0[0xff0];
    C_3e8020_2 mff0;
    char _ff1[0x7e7];
    float m17d8;
    unsigned char m17dc;
};
struct C_3e8020_1 {
    float m0;
};
extern C_3e8020_1 data_1cc6e88;
void C_3e8020::f_3e8020() {
    if (!(m17d8 <= 0.0f)) {
        if (sub_03f4050() >> 0 & 1) {
            mff0.sub_03e59a0(8);
        }
        if (m17dc != 0) {
            float s0_3 = m17d8 - data_1cc6e88.m0;
            m17d8 = (s0_3 < 0.0f ? 0.0f : s0_3);
        }
        return;
    }
    mff0.sub_03e59a0(9);
}
}

namespace at_3e81b0 {
struct C_3e81b0 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void f_3e81b0();
    char _0[0x1534];
    unsigned m1534;
    float m1538;
};
void C_3e81b0::f_3e81b0() {
    sub_03f30d0(8, 0.06666699796915054f);
    sub_03f32f0(1);
    m1534 = 0;
    m1538 = 0.02f;
}
}

namespace at_3e8200 {
struct C_3e8200_4;
struct C_3e8200_5;
struct C_3e8200;
struct C_3e8200_1;
struct C_3e8200_2;
struct C_3e8200_3;
struct C_3e8200_4 {
    void sub_03e59a0(unsigned);
};
struct C_3e8200_5 {
};
struct C_3e8200 {
    bool sub_03f33f0();
    void f_3e8200();
    char _0[0xff0];
    C_3e8200_4 mff0;
    char _ff1[0x41f];
    C_3e8200_5 m1410;
    char _1411[0x4f];
    C_3e8200_1* m1460;
    char _1468[0xe9];
    unsigned char m1551;
    char _1552[0x1df];
    unsigned char m1731;
    char _1732[0xe];
    void* m1740;
    void* m1748;
    void* m1750;
    void* m1758;
    unsigned char m1760;
};
struct C_3e8200_1 {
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
struct C_3e8200_2 {
    void* m0;
    void* m8;
};
struct C_3e8200_3 {
    void* m0;
    void* m8;
};
void C_3e8200::f_3e8200() {
    unsigned t2;
    C_3e8200_1* x0_1;
    unsigned char x8_5;
    C_3e8200_2* x8_6;
    C_3e8200_3* x8_8;
    unsigned char x9_5;
    if (m1551 == 11) {
        goto L3e8238;
    }
n1:;
    x0_1 = m1460;
    if (!x0_1->v23(0)) {
        goto L3e82d0;
    }
L3e8238:;
    if (!sub_03f33f0()) {
        goto L3e82bc;
    }
n3:;
    x8_5 = m1760;
    t2 = m1731;
    x9_5 = ((t2 == 0 ? 3 : 0) == (unsigned)x8_5 ? (t2 == 0 ? 0 : 3) : (t2 != 0 ? -1 : 1) + (unsigned)x8_5);
    m1760 = x9_5;
    if ((x9_5 | x8_5) > 3) {
        goto L3e82bc;
    }
n4:;
    x8_6 = (C_3e8200_2*)((unsigned long)&m1410 + (x8_5 << 4));
    m1748 = x8_6->m8;
    m1740 = x8_6->m0;
    x8_8 = (C_3e8200_3*)((unsigned long)&m1410 + ((unsigned long)x9_5 << 4));
    m1758 = x8_8->m8;
    m1750 = x8_8->m0;
L3e82bc:;
    mff0.sub_03e59a0(4);
    return;
L3e82d0:;
}
}

namespace at_3e82e0 {
struct C_3e82e0 {
    void sub_03f30d0(unsigned, float);
    void sub_03f32f0(unsigned);
    void f_3e82e0();
    char _0[0x1534];
    unsigned m1534;
    float m1538;
    char _153c[0x2a4];
    float m17e0;
    unsigned char m17e4;
};
void C_3e82e0::f_3e82e0() {
    sub_03f30d0(9, 0.0f);
    sub_03f32f0(1);
    m1534 = 0;
    m1538 = 0.5f;
    m17e0 = 0.8f;
    m17e4 = 1;
}
}

namespace at_3ea1d0 {
struct C_3ea1d0;
struct C_3ea1d0_1;
struct C_3ea1d0_2;
struct C_3ea1d0 {
    void f_3ea1d0(C_3ea1d0_2* x1);
    void* m0;
    C_3ea1d0_1* m8;
};
struct C_3ea1d0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    Owner* m28;
    void* m30;
    char _38[0x8];
    void* m40;
    char _48[0x8];
    void* m50;
    char _58[0x8];
    void* m60;
    char _68[0x8];
    void* m70;
};
struct C_3ea1d0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b601d8;
extern char data_1b838e0;
void C_3ea1d0::f_3ea1d0(C_3ea1d0_2* x1) {
    C_3ea1d0_1* x0_2 = (C_3ea1d0_1*)::operator new(120);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1b838e0;
    void* x8_3 = x1->m0;
    Owner* x21_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = &data_1b601d8;
    x0_2->m20 = x8_3;
    x0_2->m28 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    x0_2->m30 = nullptr;
    x0_2->m40 = nullptr;
    x0_2->m50 = nullptr;
    x0_2->m60 = nullptr;
    x0_2->m70 = nullptr;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m0 = &x0_2->m18;
    m8 = x0_2;
}
}

namespace at_3ea7d0 {
struct C_3ea7d0;
struct C_3ea7d0_1;
struct C_3ea7d0_2;
struct C_3ea7d0_3;
struct C_3ea7d0_4;
struct C_3ea7d0_5;
struct C_3ea7d0_6;
struct C_3ea7d0 {
    void f_3ea7d0();
    char _0[0x1480];
    C_3ea7d0_2* m1480;
    char _1488[0x8];
    C_3ea7d0_3* m1490;
    char _1498[0x8];
    C_3ea7d0_4* m14a0;
    char _14a8[0x8];
    C_3ea7d0_5* m14b0;
    char _14b8[0x8];
    C_3ea7d0_6* m14c0;
    char _14c8[0x320];
    C_3ea7d0_1* m17e8;
};
struct C_3ea7d0_1 {
    void sub_01583a0(unsigned);
};
struct C_3ea7d0_2 {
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
struct C_3ea7d0_3 {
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
struct C_3ea7d0_4 {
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
struct C_3ea7d0_5 {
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
struct C_3ea7d0_6 {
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
void C_3ea7d0::f_3ea7d0() {
    m1480->v21(0);
    m1490->v21(0);
    m14a0->v21(0);
    m14b0->v21(0);
    m14c0->v21(0);
    C_3ea7d0_1* x0_6 = m17e8;
    if (x0_6) {
        x0_6->sub_01583a0(5);
        return;
    }
}
}

namespace at_3ea9c0 {
struct C_3ea9c0_0 {
    void* m0;
    Owner* m8;
};
void sub_03dd7d0(void*);
void sub_03e59a0(void*, unsigned);
LOCAL void f_3ea9c0(C_3ea9c0_0* x0) {
    Owner* x19_1;
    void* x20_2;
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
        sub_03e59a0(((char*)x20_2 + 4080), 1);
    }
    sub_03dd7d0(x19_1);
}
}

}
// family 0x03e49c0 _ZN3per9at_3e49c08C_3e49c08f_3e49c0Ev
// family 0x03e5270 _ZN3per9at_3e52708C_3e52708f_3e5270EPNS0_10C_3e5270_1EPvS4_
// family 0x03e5650 _ZN3per9at_3e56508C_3e56508f_3e5650EPvPNS0_10C_3e5650_2E
// family 0x03e6bd0 _ZN3per9at_3e6bd08C_3e6bd08f_3e6bd0Ev
// family 0x03e6d80 _ZN3per9at_3e6d808C_3e6d808f_3e6d80Ev
// family 0x03e76c0 _ZN3per9at_3e76c08C_3e76c08f_3e76c0Ev
// family 0x03e7700 _ZN3per9at_3e77008C_3e77008f_3e7700Ev
// family 0x03e7750 _ZN3per9at_3e77508C_3e77508f_3e7750Ev
// family 0x03e7770 _ZN3per9at_3e77708C_3e77708f_3e7770Ev
// family 0x03e7810 _ZN3per9at_3e78108C_3e78108f_3e7810Ev
// family 0x03e7850 _ZN3per9at_3e78508C_3e78508f_3e7850Ev
// family 0x03e7b20 _ZN3per9at_3e7b208C_3e7b208f_3e7b20Ev
// family 0x03e7f40 _ZN3per9at_3e7f408C_3e7f408f_3e7f40Ev
// family 0x03e7f80 _ZN3per9at_3e7f808C_3e7f808f_3e7f80Ev
// family 0x03e8020 _ZN3per9at_3e80208C_3e80208f_3e8020Ev
// family 0x03e81b0 _ZN3per9at_3e81b08C_3e81b08f_3e81b0Ev
// family 0x03e8200 _ZN3per9at_3e82008C_3e82008f_3e8200Ev
// family 0x03e82e0 _ZN3per9at_3e82e08C_3e82e08f_3e82e0Ev
// family 0x03ea1d0 _ZN3per9at_3ea1d08C_3ea1d08f_3ea1d0EPNS0_10C_3ea1d0_2E
// family 0x03ea7d0 _ZN3per9at_3ea7d08C_3ea7d08f_3ea7d0Ev
// family 0x03ea9c0 _ZN3per9at_3ea9c08f_3ea9c0EPNS0_10C_3ea9c0_0E
