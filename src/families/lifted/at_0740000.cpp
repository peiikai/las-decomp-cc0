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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_7460b0 {
struct C_7460b0;
struct C_7460b0_3;
struct C_7460b0_1;
struct C_7460b0_2;
struct C_7460b0 {
    void sub_07322a0(void*, void*, void*);
    void f_7460b0();
    char _0[0x80];
    C_7460b0_1* m80;
};
struct C_7460b0_3 {
};
struct C_7460b0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7460b0_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_7460b0_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
    char _1c[0x4];
};
extern char data_1cc6e10;
void C_7460b0::f_7460b0() {
    void* x20_1;
    C_7460b0_1* x21_1;
    C_7460b0_1* x22_1;
    void* x2_1;
    C_7460b0_2 fr0;
    x22_1 = m80;
    if (!x22_1) {
        goto L746144;
    }
n1:;
    if (x22_1->me0 != 0) {
        goto L74611c;
    }
n2:;
    x20_1 = &x22_1->mb0;
    x21_1 = x22_1;
L7460e0:;
    x2_1 = &x21_1->mb0;
L7460e4:;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.m18 = 0;
    fr0.m10 = nullptr;
    *(unsigned short*)((char*)&fr0 + 2) = 65535;
    sub_07322a0(x20_1, x2_1, &fr0);
    return;
L74611c:;
    [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
    x21_1 = m80;
    x20_1 = &x22_1->mb0;
    if (!x21_1) {
        goto L746154;
    }
n3:;
    if (x21_1->me0 == 0) {
        goto L7460e0;
    }
n4:;
    [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
    goto L7460e0;
L746144:;
    x20_1 = &data_1cc6e10;
    x2_1 = x20_1;
    goto L7460e4;
L746154:;
    x2_1 = &data_1cc6e10;
    goto L7460e4;
}
}

namespace at_7468f0 {
struct Own;
struct C_7468f0;
struct C_7468f0_1;
struct C_7468f0_2;
struct C_7468f0 {
    void f_7468f0(void* x1, void* x2);
    void* m0;
};
struct C_7468f0_1 {
    char _0[0x1380];
    C_7468f0_2* m1380;
};
struct C_7468f0_2 {
    char _0[0xc0];
    void* mc0;
};
void sub_07316b0(void*, void*, void*);
void C_7468f0::f_7468f0(void* x1, void* x2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_7468f0_1* x22_2 = (C_7468f0_1*)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        x22_2->m1380->mc0 = nullptr;
        sub_07316b0(x22_2, x1, x2);
    }
}
}

namespace at_74a930 {
struct C_74a930 {
    virtual V4 v0(float);
    V4 f_74a930(float s0);
    char _8[0x2c];
    float m34;
    float m38;
    float m3c;
};
V4 C_74a930::f_74a930(float s0) {
    float s2_1 = m38;
    float s0_2 = s2_1 - m34;
    float s0_3 = 0.0f;
    if (!((s0_2 > 0.0f ? s0_2 : -s0_2) < 1.1920928955078125e-07f)) {
        if (s2_1 <= s0) {
            s0_3 = 1.0f;
        } else {
            float s1_2 = m3c * s0;
            if (!(s1_2 < 0.0f)) {
                s0_3 = s1_2;
                if (s1_2 > 1.0f) {
                    s0_3 = 1.0f;
                }
            }
        }
    }
    return v0(s0_3);
}
}

namespace at_74a9a0 {
struct C_74a9a0_3;
struct C_74a9a0;
struct C_74a9a0_1;
struct C_74a9a0_4;
struct C_74a9a0_2;
struct C_74a9a0_3 {
    void sub_074aa30(void*, void*) noexcept;
};
struct C_74a9a0 {
    void f_74a9a0() noexcept;
    char _0[0x80];
    C_74a9a0_2* m80;
    char _88[0x1598];
    V4 m1620;
    char _1630[0x470];
    C_74a9a0_3 m1aa0;
};
struct C_74a9a0_1 {
    V4 m0;
};
struct C_74a9a0_4 {
};
struct C_74a9a0_2 {
    V4 sub_0fb63e0();
    char _0[0xb0];
    C_74a9a0_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void C_74a9a0::f_74a9a0() noexcept {
    void* x1_1;
    C_74a9a0_1 fr10;
    V4 q1_1 = *(V4*)&nn::util::Vector3f::ConstantUnitZ;
    C_74a9a0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
            q1_1 = q1_1;
        }
        x1_1 = &x20_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    fr10.m0 = vSub(m1620, vMul(q1_1, vMake(0.0f, 0.0f, 0.0f, 0.0f)));
    m1aa0.sub_074aa30(x1_1, &fr10);
}
}

namespace at_74aa30 {
struct C_74aa30;
struct C_74aa30_1;
struct C_74aa30_2;
struct C_74aa30 {
    virtual V4 v0(void*, void*, float);
    void sub_074aad0(float);
    void f_74aa30(C_74aa30_1* x1, C_74aa30_2* x2);
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    char _30[0x14];
    float m44;
    char _48[0x38];
    V4 m80;
    V4 m90;
    V4 ma0;
};
struct C_74aa30_1 {
    void* m0;
    void* m8;
};
struct C_74aa30_2 {
    void* m0;
    void* m8;
};
void C_74aa30::f_74aa30(C_74aa30_1* x1, C_74aa30_2* x2) {
    m18 = x1->m8;
    m10 = x1->m0;
    m80 = v0(x1, x2, m44);
    m28 = x2->m8;
    float s0_3 = m44;
    m20 = x2->m0;
    m80 = (*(V4 (***)(void*, float))this)[0]((void*)this, s0_3);
    sub_074aad0(60.0f);
    m90 = vMake(-0.33333298563957214f, 0.0f, 0.0f, 0.0f);
    ma0 = vMake(0.0f, 0.0f, 0.33333298563957214f, 0.0f);
}
}

namespace at_74aad0 {
struct C_74aad0 {
    virtual V4 v0(float);
    void f_74aad0(float s0);
    char _8[0x28];
    void* m30;
    float m38;
    float m3c;
    char _40[0x4];
    float m44;
    char _48[0x38];
    V4 m80;
};
void C_74aad0::f_74aad0(float s0) {
    float t2 = (s0 > 0.0f ? s0 : -s0);
    float s0_3 = 0.0f;
    float s3_2 = (t2 < 1.1920928955078125e-07f ? s0_3 : 1.0f / s0);
    m38 = s0;
    m3c = s3_2;
    m30 = nullptr;
    if (!(t2 < 1.1920928955078125e-07f)) {
        s0_3 = 1.0f;
        if (!(s0 <= 0.0f)) {
            s0_3 = s3_2 * 0.0f;
        }
    }
    m44 = s0_3;
    m80 = v0(s0_3);
}
}

namespace at_74d5a0 {
struct C_74d5a0;
struct C_74d5a0_1;
struct C_74d5a0 {
    unsigned f_74d5a0(C_74d5a0_1* x1);
    char _0[0x1640];
    unsigned long m1640;
    unsigned long m1648;
};
struct C_74d5a0_1 {
    V4 m0;
};
unsigned C_74d5a0::f_74d5a0(C_74d5a0_1* x1) {
    unsigned long x9_1 = m1648;
    unsigned long x8_1 = m1640;
    if (x9_1 == x8_1) {
        return 0;
    }
    V4 q0_1 = x1->m0;
    float s1_1 = 0.0f;
    unsigned long x9_2 = 0;
    unsigned x0_2 = 0;
    do {
        V4 q2_2 = vSub(*(V4*)((char*)x8_1 + (x9_2 << 4)), q0_1);
        V4 q2_5 = vDot(q2_2, q2_2);
        float t3 = vGet(q2_5, 0);
        float t4 = s1_1;
        s1_1 = (t3 > t4 ? vGet(q2_5, 0) : s1_1);
        x0_2 = (t3 > t4 ? (unsigned)x9_2 : x0_2);
        x9_2 = x9_2 + 1;
    } while ((long)(x9_1 - x8_1) >> 4 > x9_2);
    return x0_2;
}
}

namespace at_74dbc0 {
struct C_74dbc0;
struct C_74dbc0_2;
struct C_74dbc0_34;
struct C_74dbc0_33;
struct C_74dbc0_32;
struct C_74dbc0_31;
struct C_74dbc0_1;
struct C_74dbc0_3;
struct C_74dbc0_4;
struct C_74dbc0_5;
struct C_74dbc0_6;
struct C_74dbc0_7;
struct C_74dbc0_8;
struct C_74dbc0_9;
struct C_74dbc0_10;
struct C_74dbc0_11;
struct C_74dbc0_12;
struct C_74dbc0_13;
struct C_74dbc0_14;
struct C_74dbc0_15;
struct C_74dbc0_16;
struct C_74dbc0_17;
struct C_74dbc0_18;
struct C_74dbc0_19;
struct C_74dbc0_20;
struct C_74dbc0_21;
struct C_74dbc0_22;
struct C_74dbc0_23;
struct C_74dbc0_24;
struct C_74dbc0_25;
struct C_74dbc0_26;
struct C_74dbc0_27;
struct C_74dbc0_28;
struct C_74dbc0_29;
struct C_74dbc0_30;
struct C_74dbc0 {
    void sub_073caf0(unsigned, unsigned);
    void sub_074acf0(unsigned);
    void sub_074b820(unsigned);
    void f_74dbc0();
    char _0[0x1368];
    unsigned char m1368;
    char _1369[0x2f4];
    unsigned char m165d;
    char _165e[0xea];
    C_74dbc0_27* m1748;
    char _1750[0x8];
    C_74dbc0_28* m1758;
    char _1760[0x8];
    C_74dbc0_29* m1768;
    char _1770[0x8];
    C_74dbc0_30* m1778;
    char _1780[0x308];
    C_74dbc0_1* m1a88;
    C_74dbc0_2* m1a90;
};
struct C_74dbc0_2 {
    char _0[0x30];
    C_74dbc0_23* m30;
    char _38[0x8];
    C_74dbc0_25* m40;
    char _48[0x8];
    C_74dbc0_24* m50;
    char _58[0x8];
    C_74dbc0_26* m60;
    char _68[0x8];
};
struct C_74dbc0_34 {
};
struct C_74dbc0_33 {
};
struct C_74dbc0_32 {
};
struct C_74dbc0_31 {
};
struct C_74dbc0_1 {
    char _0[0x30];
    C_74dbc0_3* m30;
    char _38[0x8];
    C_74dbc0_5* m40;
    char _48[0x8];
    C_74dbc0_4* m50;
    char _58[0x8];
    C_74dbc0_6* m60;
    char _68[0x8];
    C_74dbc0_31 m70;
    char _71[0x2f];
    C_74dbc0_7* ma0;
    char _a8[0x8];
    C_74dbc0_9* mb0;
    char _b8[0x8];
    C_74dbc0_8* mc0;
    char _c8[0x8];
    C_74dbc0_10* md0;
    char _d8[0x8];
    C_74dbc0_32 me0;
    char _e1[0x2f];
    C_74dbc0_11* m110;
    char _118[0x8];
    C_74dbc0_13* m120;
    char _128[0x8];
    C_74dbc0_12* m130;
    char _138[0x8];
    C_74dbc0_14* m140;
    char _148[0x8];
    C_74dbc0_33 m150;
    char _151[0x2f];
    C_74dbc0_15* m180;
    char _188[0x8];
    C_74dbc0_17* m190;
    char _198[0x8];
    C_74dbc0_16* m1a0;
    char _1a8[0x8];
    C_74dbc0_18* m1b0;
    char _1b8[0x8];
    C_74dbc0_34 m1c0;
    char _1c1[0x2f];
    C_74dbc0_19* m1f0;
    char _1f8[0x8];
    C_74dbc0_21* m200;
    char _208[0x8];
    C_74dbc0_20* m210;
    char _218[0x8];
    C_74dbc0_22* m220;
    char _228[0x8];
    C_74dbc0_2 m230;
};
struct C_74dbc0_3 {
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
struct C_74dbc0_4 {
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
struct C_74dbc0_5 {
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
struct C_74dbc0_6 {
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
struct C_74dbc0_7 {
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
struct C_74dbc0_8 {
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
struct C_74dbc0_9 {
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
struct C_74dbc0_10 {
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
struct C_74dbc0_11 {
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
struct C_74dbc0_12 {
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
struct C_74dbc0_13 {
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
struct C_74dbc0_14 {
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
struct C_74dbc0_15 {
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
struct C_74dbc0_16 {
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
struct C_74dbc0_17 {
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
struct C_74dbc0_18 {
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
struct C_74dbc0_19 {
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
struct C_74dbc0_20 {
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
struct C_74dbc0_21 {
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
struct C_74dbc0_22 {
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
struct C_74dbc0_23 {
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
struct C_74dbc0_24 {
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
struct C_74dbc0_25 {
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
struct C_74dbc0_26 {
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
struct C_74dbc0_27 {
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
struct C_74dbc0_28 {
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
struct C_74dbc0_29 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_74dbc0_30 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16f7bd0;
void C_74dbc0::f_74dbc0() {
    sub_074b820(0);
    C_74dbc0_1* x21_1 = m1a88;
    C_74dbc0_2* x20_1 = m1a90;
    if ((void*)x21_1 != (void*)x20_1) {
        C_74dbc0_3* x0_1 = x21_1->m30;
        x0_1->v21(0);
        C_74dbc0_4* x0_2 = x21_1->m50;
        x0_2->v21(0);
        C_74dbc0_5* x0_3 = x21_1->m40;
        x0_3->v21(0);
        C_74dbc0_6* x0_4 = x21_1->m60;
        x0_4->v16(0);
        if ((void*)&x21_1->m70 != (void*)x20_1) {
            C_74dbc0_7* x0_5 = x21_1->ma0;
            x0_5->v21(0);
            C_74dbc0_8* x0_6 = x21_1->mc0;
            x0_6->v21(0);
            C_74dbc0_9* x0_7 = x21_1->mb0;
            x0_7->v21(0);
            C_74dbc0_10* x0_8 = x21_1->md0;
            x0_8->v16(0);
            if ((void*)&x21_1->me0 != (void*)x20_1) {
                C_74dbc0_11* x0_13 = x21_1->m110;
                x0_13->v21(0);
                C_74dbc0_12* x0_14 = x21_1->m130;
                x0_14->v21(0);
                C_74dbc0_13* x0_15 = x21_1->m120;
                x0_15->v21(0);
                C_74dbc0_14* x0_16 = x21_1->m140;
                x0_16->v16(0);
                if ((void*)&x21_1->m150 != (void*)x20_1) {
                    C_74dbc0_15* x0_17 = x21_1->m180;
                    x0_17->v21(0);
                    C_74dbc0_16* x0_18 = x21_1->m1a0;
                    x0_18->v21(0);
                    C_74dbc0_17* x0_19 = x21_1->m190;
                    x0_19->v21(0);
                    C_74dbc0_18* x0_20 = x21_1->m1b0;
                    x0_20->v16(0);
                    if ((void*)&x21_1->m1c0 != (void*)x20_1) {
                        C_74dbc0_19* x0_21 = x21_1->m1f0;
                        x0_21->v21(0);
                        C_74dbc0_20* x0_22 = x21_1->m210;
                        x0_22->v21(0);
                        C_74dbc0_21* x0_23 = x21_1->m200;
                        x0_23->v21(0);
                        C_74dbc0_22* x0_24 = x21_1->m220;
                        x0_24->v16(0);
                        C_74dbc0_2* x21_2 = &x21_1->m230;
                        while ((unsigned long)x21_2 != (unsigned long)x20_1) {
                            C_74dbc0_23* x0_25 = x21_2->m30;
                            x0_25->v21(0);
                            C_74dbc0_24* x0_26 = x21_2->m50;
                            x0_26->v21(0);
                            C_74dbc0_25* x0_27 = x21_2->m40;
                            x0_27->v21(0);
                            C_74dbc0_26* x0_28 = x21_2->m60;
                            x0_28->v16(0);
                            x21_2 = x21_2 + 1;
                        }
                    }
                }
            }
        }
    }
    sub_073caf0(0, 0);
    unsigned t7 = m1368;
    m1778->m2b8 = (void*)(t7 == 2 ? (char*)((char*)&data_16f7bd0 + 404) : (char*)&data_16f7bd0);
    m1768->m2c0 = (void*)(t7 == 2 ? (char*)((char*)&data_16f7bd0 + 424) : (char*)((char*)&data_16f7bd0 + 20));
    m165d = 0;
    C_74dbc0_27* x0_10 = m1748;
    x0_10->v21(0);
    C_74dbc0_28* x0_11 = m1758;
    x0_11->v21(1);
    sub_074acf0(0);
}
}

namespace at_74dec0 {
struct C_74dec0;
struct C_74dec0_1;
struct C_74dec0_2;
struct C_74dec0_3;
struct C_74dec0_4;
struct C_74dec0_5;
struct C_74dec0 {
    void sub_07322a0(void*, void*, void*);
    void sub_073caf0(unsigned, unsigned);
    void sub_074acf0(unsigned);
    void sub_074b820(unsigned);
    void f_74dec0();
    char _0[0x260];
    V4 m260;
    char _270[0x10f8];
    unsigned char m1368;
    char _1369[0x17];
    C_74dec0_3* m1380;
    char _1388[0x2d5];
    unsigned char m165d;
    char _165e[0x10a];
    C_74dec0_4* m1768;
    char _1770[0x8];
    C_74dec0_5* m1778;
};
struct C_74dec0_1 {
    V4 m0;
};
struct C_74dec0_2 {
    void* m0;
    void* m8;
    void* m10;
    unsigned m18;
    char _1c[0x4];
};
struct C_74dec0_3 {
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
struct C_74dec0_4 {
    char _0[0x2c0];
    void* m2c0;
};
struct C_74dec0_5 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16f7bd0;
void C_74dec0::f_74dec0() {
    C_74dec0_1 fr20;
    C_74dec0_2 fr0;
    sub_074b820(0);
    V4 q0_2 = vAdd(m260, vMake(0.0f, 0.0f, -4.0f, 0.0f));
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.m18 = 0;
    fr0.m10 = nullptr;
    *(unsigned short*)((char*)&fr0 + 2) = 65535;
    fr20.m0 = q0_2;
    sub_07322a0(&fr20, &fr20, &fr0);
    C_74dec0_3* x0_2 = m1380;
    x0_2->v24();
    m1368 = 1;
    sub_073caf0(1, 0);
    unsigned t1 = m1368;
    m1778->m2b8 = (void*)(t1 == 2 ? (char*)((char*)&data_16f7bd0 + 404) : (char*)&data_16f7bd0);
    m1768->m2c0 = (void*)(t1 == 2 ? (char*)((char*)&data_16f7bd0 + 424) : (char*)((char*)&data_16f7bd0 + 20));
    m165d = 0;
    sub_074acf0(0);
}
}

namespace at_74ea70 {
struct C_74ea70_1;
struct C_74ea70;
struct C_74ea70_1 {
    void sub_07320e0(unsigned);
};
struct C_74ea70 {
    void f_74ea70();
    char _0[0xff0];
    C_74ea70_1 mff0;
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
void C_74ea70::f_74ea70() {
    if (!(m1400 >= m1408) || !(m1470 >= m1478) || !(m14e0 >= m14e8)) {
        return;
    }
    mff0.sub_07320e0(5);
}
}

namespace at_74eab0 {
struct C_74eab0;
struct C_74eab0_1;
struct C_74eab0_2;
struct C_74eab0_4;
struct C_74eab0_3;
struct C_74eab0 {
    void sub_07322a0(void*, void*, void*) noexcept;
    void sub_0744a20(unsigned) noexcept;
    void sub_074acf0(unsigned) noexcept;
    void sub_074ce30(void*) noexcept;
    void sub_074d330(unsigned, unsigned) noexcept;
    void f_74eab0() noexcept;
    char _0[0x80];
    C_74eab0_3* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0x10f8];
    unsigned char m1368;
};
struct C_74eab0_1 {
    V4 m0;
};
struct C_74eab0_2 {
    char _0[0x24];
    float m24;
    unsigned short m28;
    unsigned short m2a;
};
struct C_74eab0_4 {
};
struct C_74eab0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_74eab0_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_16f79a4;
extern char data_16f7ad4;
extern char data_1cc6e10;
void C_74eab0::f_74eab0() noexcept {
    void* x1_2;
    C_74eab0_1 fr0;
    sub_0744a20(18);
    unsigned long x8_2 = m1368;
    C_74eab0_2* x21_1 = (C_74eab0_2*)((unsigned)x8_2 > 1 ? (char*)((char*)&data_16f7ad4 + 404) : (char*)&data_16f7ad4);
    float s0_1 = x21_1->m24;
    V4 q0_3 = m260;
    fr0.m0 = vAdd(q0_3, vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(-s0_1), 0, 1, 4, 3));
    C_74eab0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x1_2 = &x20_1->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    sub_07322a0(x1_2, &fr0, &x21_1->m28);
    sub_074ce30(&data_16f79a4);
    unsigned x2_2 = x21_1->m2a;
    sub_074d330(x21_1->m28, x2_2);
    sub_074acf0(0);
}
}

namespace at_74eed0 {
struct C_74eed0;
struct C_74eed0_1;
struct C_74eed0 {
    void sub_0744a20(unsigned);
    void sub_074acf0(unsigned);
    void f_74eed0();
    char _0[0x1360];
    void* m1360;
    unsigned char m1368;
};
struct C_74eed0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_74eed0_1 data_1c341f8;
void C_74eed0::f_74eed0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    m1360 = nullptr;
    sub_0744a20(m1368 > 1);
    sub_074acf0(1);
}
}

namespace at_74ef40 {
struct C_74ef40_1;
struct C_74ef40;
struct C_74ef40_1 {
    void sub_07320e0(unsigned);
};
struct C_74ef40 {
    void f_74ef40();
    char _0[0xff0];
    C_74ef40_1 mff0;
    char _ff1[0x373];
    short m1364;
    short m1366;
};
void C_74ef40::f_74ef40() {
    if ((int)m1364 < (int)m1366) {
        return;
    }
    mff0.sub_07320e0(6);
}
}

namespace at_74f640 {
struct C_74f640 {
    void f_74f640();
    char _0[0x136c];
    float m136c;
    unsigned m1370;
};
void C_74f640::f_74f640() {
    m136c = -1.0f;
    m1370 = 0xffff0000;
}
}

}
// family 0x07460b0 _ZN3per9at_7460b08C_7460b08f_7460b0Ev
// family 0x07468f0 _ZN3per9at_7468f08C_7468f08f_7468f0EPvS2_
// family 0x074a930 _ZN3per9at_74a9308C_74a9308f_74a930Ef
// family 0x074a9a0 _ZN3per9at_74a9a08C_74a9a08f_74a9a0Ev
// family 0x074aa30 _ZN3per9at_74aa308C_74aa308f_74aa30EPNS0_10C_74aa30_1EPNS0_10C_74aa30_2E
// family 0x074aad0 _ZN3per9at_74aad08C_74aad08f_74aad0Ef
// family 0x074d5a0 _ZN3per9at_74d5a08C_74d5a08f_74d5a0EPNS0_10C_74d5a0_1E
// family 0x074dbc0 _ZN3per9at_74dbc08C_74dbc08f_74dbc0Ev
// family 0x074dec0 _ZN3per9at_74dec08C_74dec08f_74dec0Ev
// family 0x074ea70 _ZN3per9at_74ea708C_74ea708f_74ea70Ev
// family 0x074eab0 _ZN3per9at_74eab08C_74eab08f_74eab0Ev
// family 0x074eed0 _ZN3per9at_74eed08C_74eed08f_74eed0Ev
// family 0x074ef40 _ZN3per9at_74ef408C_74ef408f_74ef40Ev
// family 0x074f640 _ZN3per9at_74f6408C_74f6408f_74f640Ev
