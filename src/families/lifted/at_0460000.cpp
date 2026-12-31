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
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_461470 {
struct C_461470;
struct C_461470_1;
struct C_461470_4;
struct C_461470_2;
struct C_461470_5;
struct C_461470_3;
struct C_461470 {
    void sub_0461500(void*);
    void f_461470(void* x1, void* x2, C_461470_2* x3);
};
struct C_461470_1 {
    C_461470_3* m0;
    char _8[0x140];
    void* m148;
};
struct C_461470_4 {
};
struct C_461470_2 {
    char _0[0x10];
    C_461470_4 m10;
};
struct C_461470_5 {
};
struct C_461470_3 {
    char _0[0x100];
    C_461470_5 m100;
};
void sub_0225c20(unsigned, void*, void*, void*);
extern C_461470_3 data_1b89e60;
void C_461470::f_461470(void* x1, void* x2, C_461470_2* x3) {
    C_461470_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_461470_1*)::operator new(496);
    cw.on = true;
    sub_0225c20((unsigned)(unsigned long)x0_2, x1, x2, &x3->m10);
    cw.on = false;
    x0_2->m0 = &data_1b89e60;
    x0_2->m148 = &data_1b89e60.m100;
    sub_0461500(x0_2);
}
}

namespace at_465900 {
struct C_465900_4;
struct C_465900;
struct C_465900_1;
struct C_465900_2;
struct C_465900_3;
struct C_465900_4 {
    unsigned sub_002b4c0();
};
struct C_465900 {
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
    void sub_0466d80();
    void sub_0466f80();
    void sub_0467230(void*);
    void sub_04675f0();
    void sub_0467b10();
    void sub_0467cc0(void*);
    void sub_0468210(void*);
    void sub_0468810();
    void sub_04689f0();
    void sub_0468d00(void*);
    void f_465900();
    void* m8;
    void* m10;
    char _18[0x248];
    C_465900_4 m260;
    char _261[0x1263];
    unsigned char m14c4;
};
struct C_465900_1 {
    void sub_0463670();
};
struct C_465900_2 {
    void sub_0466450(void*, void*);
    void* m0;
    C_465900_1* m8;
};
struct C_465900_3 {
    void* m0;
    C_465900_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_465900::f_465900() {
    void* x1_1;
    C_465900_1* x20_1;
    C_465900_1* x21_1;
    void* x2_1;
    C_465900_2 fr10;
    C_465900_3 fr0;
    m14c4 = m260.sub_002b4c0() & 1;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_0466450(x1_1, x2_1);
    x20_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_weak();
    }
    x20_1->sub_0463670();
    sub_0466d80();
    sub_0466f80();
    sub_0467230(&fr0);
    sub_04675f0();
    sub_0467b10();
    sub_0467cc0(&fr0);
    sub_0468210(&fr0);
    sub_0468810();
    sub_04689f0();
    sub_0468d00(&fr0);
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

namespace at_465ba0 {
struct C_465ba0_7;
struct C_465ba0_6;
struct C_465ba0;
struct C_465ba0_1;
struct C_465ba0_2;
struct C_465ba0_3;
struct C_465ba0_4;
struct C_465ba0_5;
struct C_465ba0_7 {
    void sub_0466290(unsigned);
};
struct C_465ba0_6 {
};
struct C_465ba0 {
    void sub_0466230();
    void f_465ba0();
    char _0[0x80];
    C_465ba0_3* m80;
    Owner* m88;
    char _90[0x1d0];
    C_465ba0_6 m260;
    char _261[0xd8f];
    C_465ba0_5* mff0;
    char _ff8[0x98];
    C_465ba0_1* m1090;
    char _1098[0x8];
    C_465ba0_2* m10a0;
    char _10a8[0x8];
    C_465ba0_7 m10b0;
    char _10b1[0x39f];
    unsigned char m1450;
    char _1451[0x5b];
    unsigned m14ac;
    unsigned m14b0;
    char _14b4[0x10];
    unsigned char m14c4;
};
struct C_465ba0_1 {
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
struct C_465ba0_2 {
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
struct C_465ba0_3 {
    void sub_0fb68e0(void*);
    void sub_0fb73c0(void*);
};
struct C_465ba0_4 {
    V4 m0;
};
struct C_465ba0_5 {
    char _0[0x295];
    unsigned char m295;
};
V4 sub_07c58a0(unsigned);
void C_465ba0::f_465ba0() {
    C_465ba0_1* x0_1;
    C_465ba0_2* x0_2;
    C_465ba0_3* x0_3;
    C_465ba0_3* x0_5;
    unsigned x0_7;
    C_465ba0_4* x1_5;
    Owner* x20_1;
    C_465ba0_3* x22_1;
    C_465ba0_5* x8_1;
    C_465ba0_4 fr0;
    x8_1 = mff0;
    x8_1->m295 = m14c4;
    x0_1 = m1090;
    x0_1->v21(1);
    x0_2 = m10a0;
    x0_2->v21(1);
    x22_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
L465c24:;
        if (x22_1) {
L465c28:;
            x0_3 = m80;
            if (x0_3) {
                x0_3->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto L465c24;
    }
    sub_0466230();
    if (m14c4 != 0) {
        x0_5 = m80;
        if (x0_5) {
            x1_5 = (C_465ba0_4*)(&nn::util::Quaternion::ConstantIdentity);
L465c58:;
            x0_5->sub_0fb73c0(x1_5);
        }
    } else {
        x0_7 = m14b0;
        m14ac = x0_7;
        fr0.m0 = sub_07c58a0(x0_7);
        x0_5 = m80;
        if (x0_5) {
            x1_5 = &fr0;
            goto L465c58;
        }
    }
    m1450 = 15;
    m10b0.sub_0466290(0);
}
}

namespace at_466030 {
struct C_466030_0;
struct C_466030_1;
struct C_466030_2;
struct C_466030_0 {
    char _0[0x1450];
    unsigned char m1450;
};
struct C_466030_1 {
    char _0[0x20];
    C_466030_2* m20;
};
struct C_466030_2 {
    char _0[0xd];
    unsigned char md;
};
void sub_0465010(unsigned, void*, void*, unsigned);
unsigned long f_466030(C_466030_0* x0, void* x1, C_466030_1* x2, unsigned p3) {
    sub_0465010((unsigned)(unsigned long)x0, x1, x2, p3 & 1);
    if (x2->m20->md == 18) {
        x0->m1450 = 3;
    }
    return 1;
}
}

namespace at_466230 {
struct C_466230;
struct C_466230_1;
struct C_466230 {
    void f_466230();
    char _0[0x14ac];
    unsigned m14ac;
    unsigned m14b0;
    char _14b4[0x10];
    unsigned char m14c4;
};
struct C_466230_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_466230_1 data_1c341f8;
void C_466230::f_466230() {
    if (m14c4 != 0) {
        unsigned x8_5 = m14ac & 0x80000000 ^ 0xc0000000;
        m14ac = x8_5;
        m14b0 = x8_5;
        return;
    }
    unsigned x9_1 = data_1c341f8.m0;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    m14b0 = x9_5 << 30;
}
}

namespace at_466810 {
struct C_466810_2;
struct C_466810_3;
struct C_466810;
struct C_466810_1;
struct C_466810_4;
struct C_466810_5;
struct C_466810_2 {
    void sub_0466290(unsigned);
    void sub_0466990();
};
struct C_466810_3 {
    unsigned char m0;
};
struct C_466810 {
    void sub_04669e0();
    void f_466810();
    char _0[0xff0];
    void* mff0;
    char _ff8[0xb8];
    C_466810_2 m10b0;
    char _10b1[0xc];
    C_466810_3 m10bd;
    char _10be[0x392];
    unsigned char m1450;
    char _1451[0xf];
    C_466810_1* m1460;
};
struct C_466810_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_466810_4 {
    char _0[0x8];
};
struct C_466810_5 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_466810_5 data_1cc6e88;
void C_466810::f_466810() {
    float s1_1;
    void* x0_3;
    C_466810_1* x0_5;
    unsigned x0_6;
    unsigned x1_1;
    C_466810_2* x20_1;
    C_466810_3* x22_1;
    unsigned x8_3;
    unsigned char x9_4;
    C_466810_4 fr8;
    x20_1 = &m10b0;
    x22_1 = &m10bd;
    x8_3 = x22_1->m0;
    x1_1 = m1450;
    if (x8_3 != 7) {
        if (x1_1 != 3) {
            if (x8_3 != 3) {
                x0_5 = m1460;
                x9_4 = topStep(x0_5->mcc);
                if (x0_5->mdb < x9_4) {
                    x0_6 = x0_5->sub_01310e0(x8_3);
                    x1_1 = x0_6;
                    m1450 = x0_6;
                }
            }
            goto L466850;
        }
        goto L466860;
    }
L466850:;
    if ((x1_1 & 255) <= 14) {
        x8_3 = x22_1->m0;
L466860:;
        if (x8_3 != (unsigned char)x1_1) {
            x20_1->sub_0466290(x1_1);
        }
        m1450 = 15;
    }
    x20_1->sub_0466990();
    if (m1460->mdb != 0) {
        x0_3 = mff0;
        s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr8, x0_3, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, s1_1);
    }
    sub_04669e0();
}
}

namespace at_46a100 {
struct C_46a100 {
    void sub_046aab0(unsigned, float);
    unsigned sub_046ab70(unsigned);
    void f_46a100();
    char _0[0x1454];
    float m1454;
    unsigned short m1458;
    unsigned short m145a;
    char _145c[0x68];
    unsigned char m14c4;
};
void C_46a100::f_46a100() {
    if (!(sub_046ab70(1) >> 0 & 1)) {
        sub_046aab0(1, 0.20000000298023224f);
    }
    unsigned long x8_3 = m14c4;
    m1458 = 0;
    unsigned x8_5 = ((unsigned)x8_3 == 0 ? 15 : 0xffffffff);
    m145a = x8_5;
    m1454 = 1.0f / (float)(int)x8_5;
}
}

namespace at_46a170 {
struct C_46a170;
struct C_46a170_1;
struct C_46a170_2;
struct C_46a170 {
    void f_46a170();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x458];
    unsigned char m1450;
    char _1451[0x7];
    short m1458;
    short m145a;
};
struct C_46a170_1 {
    char _0[0x8];
};
struct C_46a170_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_46a170_2 data_1cc6e88;
void C_46a170::f_46a170() {
    C_46a170_1 frh;
    put<26, unsigned long, float, float>(&frh, mff0, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    unsigned x8_4 = (unsigned)m1458;
    if ((int)x8_4 >= (int)m145a) {
        m1450 = 1;
    } else {
        m1458 = x8_4 + 1;
    }
}
}

namespace at_46a1e0 {
struct C_46a1e0 {
    void sub_046aab0(unsigned, float);
    unsigned sub_046ab70(unsigned);
    void f_46a1e0();
    char _0[0x1454];
    float m1454;
    unsigned m1458;
    char _145c[0x48];
    float m14a4;
    float m14a8;
    char _14ac[0x18];
    unsigned char m14c4;
};
void C_46a1e0::f_46a1e0() {
    if (!(sub_046ab70(2) >> 0 & 1)) {
        sub_046aab0(2, 0.20000000298023224f);
    }
    m14a4 = 0.04f;
    m14a8 = 0.5f;
    if (m14c4 == 0) {
        m1454 = 0.016666668f;
        m1458 = 3932160;
    }
}
}

namespace at_46a360 {
struct C_46a360 {
    void f_46a360();
    char _0[0x1490];
    Wide m1490;
    void* m14a0;
};
void C_46a360::f_46a360() {
    m14a0 = nullptr;
    put16(m1490, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_46a380 {
struct C_46a380 {
    void sub_0466230();
    void f_46a380();
    char _0[0x14b4];
    unsigned m14b4;
    float m14b8;
};
void C_46a380::f_46a380() {
    sub_0466230();
    m14b4 = 268435440;
    m14b8 = 1.0f;
}
}

namespace at_46a3b0 {
struct C_46a3b0_4;
struct C_46a3b0_6;
struct C_46a3b0;
struct C_46a3b0_1;
struct C_46a3b0_2;
struct C_46a3b0_3;
struct C_46a3b0_5;
struct C_46a3b0_4 {
    unsigned sub_07c5b80(void*);
};
struct C_46a3b0_6 {
};
struct C_46a3b0 {
    void f_46a3b0();
    char _0[0x80];
    C_46a3b0_3* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0x458];
    unsigned char m1450;
    char _1451[0xf];
    C_46a3b0_6 m1460;
    char _1461[0x1f];
    C_46a3b0_4 m1480;
    char _1481[0x2b];
    unsigned m14ac;
};
struct C_46a3b0_1 {
    char _0[0x10];
    V4 m10;
};
struct C_46a3b0_2 {
    V4 m0;
};
struct C_46a3b0_3 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*);
    char _0[0xb0];
    C_46a3b0_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_46a3b0_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_46a3b0_1 data_1cc6e10;
extern C_46a3b0_5 data_1cc6e88;
void C_46a3b0::f_46a3b0() {
    C_46a3b0_1* x8_2;
    C_46a3b0_2 fr0;
    C_46a3b0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    C_46a3b0_4* x20_2 = &m1480;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    m14ac = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    if (x20_2->sub_07c5b80(&m1460) >> 0 & 1) {
        m1450 = 0;
    }
    put<26, unsigned long, float, float>(&fr0, mff0, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    fr0.m0 = sub_07c58a0(m14ac);
    C_46a3b0_3* x0_5 = m80;
    if (x0_5) {
        x0_5->sub_0fb73c0(&fr0);
    }
}
}

namespace at_46a5c0 {
struct C_46a5c0 {
    void f_46a5c0();
    char _0[0x14b4];
    unsigned m14b4;
    float m14b8;
};
void C_46a5c0::f_46a5c0() {
    m14b4 = 0;
    m14b8 = 1.0f;
}
}

namespace at_46a5d0 {
struct C_46a5d0;
struct C_46a5d0_1;
struct C_46a5d0 {
    void sub_046aab0(unsigned, float);
    void f_46a5d0();
    char _0[0x1460];
    C_46a5d0_1* m1460;
};
struct C_46a5d0_1 {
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
    virtual void v25();
    char _8[0xc2];
    unsigned short mca;
};
void C_46a5d0::f_46a5d0() {
    sub_046aab0(0, 0.0f);
    m1460->v25();
    C_46a5d0_1* x8_3 = m1460;
    x8_3->mca = x8_3->mca | 2048;
}
}

namespace at_46ad40 {
struct C_46ad40_0;
struct C_46ad40_1;
struct C_46ad40_2;
struct C_46ad40_3;
struct C_46ad40_0 {
    char _0[0x1450];
    unsigned char m1450;
};
struct C_46ad40_1 {
    C_46ad40_0* m0;
    Owner* m8;
};
struct C_46ad40_2 {
    char _0[0x20];
    C_46ad40_3* m20;
};
struct C_46ad40_3 {
    char _0[0xd];
    unsigned char md;
};
void sub_0463670(void*) noexcept;
void sub_0465010(void*, void*, void*, unsigned);
LOCAL void f_46ad40(C_46ad40_1* x0, void* x1, C_46ad40_2* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_46ad40_0* x21_2;
    x0_1 = x0->m8;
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
    auto cw_ = [&]() INLINE {
        sub_0463670(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0465010(x21_2, x1, x2, 0);
        cw.on = false;
        if (x2->m20->md == 18) {
            x21_2->m1450 = 3;
        }
    }
    sub_0463670(x19_1);
}
}

namespace at_46b8b0 {
struct C_46b8b0_0;
struct C_46b8b0_1;
struct C_46b8b0_0 {
    char _0[0x14c0];
    float m14c0;
};
struct C_46b8b0_1 {
    C_46b8b0_0* m0;
    Owner* m8;
};
void sub_0463670(void*);
void sub_046b990(void*, void*, unsigned long);
LOCAL void f_46b8b0(C_46b8b0_1* x0, void* x1) {
    Owner* x19_1;
    C_46b8b0_0* x21_2;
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
        sub_046b990(x21_2, x1, (unsigned long)(x21_2->m14c0 < 0.0f ? 0xfb05b060 : 41756624));
    }
    sub_0463670(x19_1);
}
}

namespace at_46be40 {
struct C_46be40_0;
struct C_46be40_1;
struct C_46be40_0 {
    char _0[0x14c0];
    float m14c0;
};
struct C_46be40_1 {
    C_46be40_0* m0;
    Owner* m8;
};
void sub_0463670(void*);
void sub_046b990(void*, void*, unsigned long);
LOCAL void f_46be40(C_46be40_1* x0, void* x1) {
    Owner* x19_1;
    C_46be40_0* x21_2;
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
        sub_046b990(x21_2, x1, (unsigned long)(x21_2->m14c0 < 0.0f ? 0xfd82d830 : 83513248));
    }
    sub_0463670(x19_1);
}
}

}
// family 0x0461470 _ZN3per9at_4614708C_4614708f_461470EPvS2_PNS0_10C_461470_2E
// family 0x0465900 _ZN3per9at_4659008C_4659008f_465900Ev
// family 0x0465ba0 _ZN3per9at_465ba08C_465ba08f_465ba0Ev
// family 0x0466030 _ZN3per9at_4660308f_466030EPNS0_10C_466030_0EPvPNS0_10C_466030_1Ej
// family 0x0466230 _ZN3per9at_4662308C_4662308f_466230Ev
// family 0x0466810 _ZN3per9at_4668108C_4668108f_466810Ev
// family 0x046a100 _ZN3per9at_46a1008C_46a1008f_46a100Ev
// family 0x046a170 _ZN3per9at_46a1708C_46a1708f_46a170Ev
// family 0x046a1e0 _ZN3per9at_46a1e08C_46a1e08f_46a1e0Ev
// family 0x046a360 _ZN3per9at_46a3608C_46a3608f_46a360Ev
// family 0x046a380 _ZN3per9at_46a3808C_46a3808f_46a380Ev
// family 0x046a3b0 _ZN3per9at_46a3b08C_46a3b08f_46a3b0Ev
// family 0x046a5c0 _ZN3per9at_46a5c08C_46a5c08f_46a5c0Ev
// family 0x046a5d0 _ZN3per9at_46a5d08C_46a5d08f_46a5d0Ev
// family 0x046ad40 _ZN3per9at_46ad408f_46ad40EPNS0_10C_46ad40_1EPvPNS0_10C_46ad40_2E
// family 0x046b8b0 _ZN3per9at_46b8b08f_46b8b0EPNS0_10C_46b8b0_1EPv
// family 0x046be40 _ZN3per9at_46be408f_46be40EPNS0_10C_46be40_1EPv
