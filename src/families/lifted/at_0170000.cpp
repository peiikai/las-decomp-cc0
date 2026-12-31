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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantUnitY; };
}}

namespace per {
namespace at_170930 {
struct C_170930;
struct C_170930_1;
struct C_170930_2;
struct C_170930 {
    void f_170930();
    C_170930_2* m0;
    char _8[0x28];
    C_170930_1* m30;
};
struct C_170930_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_170930_2 {
    unsigned sub_015e2a0();
};
void C_170930::f_170930() {
    if (m0->sub_015e2a0() >> 0 & 1) {
        C_170930_1* x0_3 = m30;
        if (x0_3) {
            x0_3->v6();
            return;
        }
        return;
    }
}
}

namespace at_171ba0 {
struct C_171ba0 {
    void f_171ba0();
    char _0[0x14a0];
    unsigned char m14a0;
};
void C_171ba0::f_171ba0() {
    m14a0 = 5;
}
}

namespace at_171bb0 {
struct C_171bb0;
struct C_171bb0_1;
struct C_171bb0_2;
struct C_171bb0 {
    void sub_01606f0(unsigned);
    void sub_016b890(unsigned);
    void f_171bb0();
    char _0[0xff0];
    C_171bb0_1* mff0;
    char _ff8[0x198];
    C_171bb0_2* m1190;
    char _1198[0x499];
    unsigned char m1631;
};
struct C_171bb0_1 {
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
struct C_171bb0_2 {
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
void C_171bb0::f_171bb0() {
    sub_016b890(1);
    mff0->v21(1);
    sub_01606f0(1);
    m1190->v21(1);
    m1631 = 1;
}
}

namespace at_171c20 {
struct C_171c20 {
    void sub_0172fe0(unsigned);
    void f_171c20();
    char _0[0x1584];
    float m1584;
    float m1588;
};
void C_171c20::f_171c20() {
    sub_0172fe0(10);
    m1584 = 0.2f;
    m1588 = 0.05f;
}
}

namespace at_171c60 {
struct C_171c60_3;
struct C_171c60_2;
struct C_171c60;
struct C_171c60_1;
struct C_171c60_3 {
    void sub_07c5b80(void*);
};
struct C_171c60_2 {
};
struct C_171c60 {
    unsigned sub_0173110();
    unsigned sub_0173d40();
    void f_171c60();
    char _0[0xff0];
    C_171c60_1* mff0;
    char _ff8[0x4a8];
    unsigned char m14a0;
    char _14a1[0x27];
    C_171c60_2 m14c8;
    char _14c9[0x97];
    C_171c60_3 m1560;
    char _1561[0x1f];
    float m1580;
};
struct C_171c60_1 {
    void sub_0172f90(float, V4, float);
};
void C_171c60::f_171c60() {
    unsigned x8_5;
    m1560.sub_07c5b80(&m14c8);
    mff0->sub_0172f90(m1580, *(V4*)&nn::util::Vector3f::ConstantUnitY, 1.0f);
    if (!(sub_0173d40() >> 0 & 1)) {
        goto L171cc4;
    }
n1:;
    x8_5 = 10;
L171cb0:;
    m14a0 = x8_5;
L171cb8:;
    return;
L171cc4:;
    if (!(sub_0173110() >> 0 & 1)) {
        goto L171cb8;
    }
n2:;
    x8_5 = 3;
    goto L171cb0;
}
}

namespace at_171cf0 {
struct C_171cf0 {
    void f_171cf0();
    char _0[0x14a4];
    float m14a4;
    unsigned m14a8;
};
void C_171cf0::f_171cf0() {
    m14a4 = 0.016666668f;
    m14a8 = 3932160;
}
}

namespace at_171d70 {
struct C_171d70 {
    unsigned sub_0173300(float);
    void sub_0175560();
    void f_171d70();
    char _0[0x14a0];
    unsigned char m14a0;
};
void C_171d70::f_171d70() {
    if (sub_0173300(-0.75f) >> 0 & 1) {
        sub_0175560();
        return;
    }
    m14a0 = 10;
}
}

namespace at_171fc0 {
struct C_171fc0;
struct C_171fc0_1;
struct C_171fc0_2;
struct C_171fc0_3;
struct C_171fc0_4;
struct C_171fc0_5;
struct C_171fc0_6;
struct C_171fc0 {
    void sub_01606f0(unsigned);
    void f_171fc0();
    char _0[0x1000];
    C_171fc0_3* m1000;
    char _1008[0x158];
    C_171fc0_4* m1160;
    char _1168[0x350];
    C_171fc0_5* m14b8;
    char _14c0[0xc0];
    void* m1580;
    char _1588[0xa9];
    unsigned char m1631;
};
struct C_171fc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_171fc0_2 {
    void* m0;
    unsigned long m8;
};
struct C_171fc0_3 {
    void sub_0fb6b70();
    char _0[0x90];
    Wide m90;
};
struct C_171fc0_4 {
    char _0[0x2b8];
    void* m2b8;
};
struct C_171fc0_5 {
    char _0[0x58];
    C_171fc0_6* m58;
};
struct C_171fc0_6 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c41b5;
extern char data_16dc7b9;
extern char data_16eeb2c;
void C_171fc0::f_171fc0() {
    C_171fc0_1 fr10;
    C_171fc0_2 fr0;
    C_171fc0_3* x0_1 = m1000;
    put16(x0_1->m90, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
    x0_1->sub_0fb6b70();
    C_171fc0_4* x8_4 = m1160;
    m1580 = nullptr;
    x8_4->m2b8 = &data_16eeb2c;
    sub_01606f0(1);
    C_171fc0_5* x8_5 = m14b8;
    fr0.m0 = &data_16c41b5;
    fr0.m8 = 8;
    C_171fc0_6* x0_3 = x8_5->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4ee0(&fr10, &fr0);
    }
    m1631 = 0;
}
}

namespace at_172070 {
struct C_172070 {
    void sub_01606f0(unsigned);
    void sub_0172fe0(unsigned);
    void f_172070();
};
void C_172070::f_172070() {
    sub_0172fe0(8);
    sub_01606f0(0);
}
}

namespace at_1720a0 {
struct C_1720a0;
struct C_1720a0_1;
struct C_1720a0 {
    void f_1720a0() noexcept;
    char _0[0x1030];
    C_1720a0_1* m1030;
    char _1038[0x468];
    unsigned char m14a0;
};
struct C_1720a0_1 {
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
void C_1720a0::f_1720a0() noexcept {
    if (m1030->v23(0) >> 0 & 1) {
        m14a0 = 2;
    }
}
}

namespace at_1720f0 {
struct C_1720f0 {
    void sub_01606f0(unsigned);
    void f_1720f0();
};
void C_1720f0::f_1720f0() {
    sub_01606f0(1);
}
}

namespace at_1722c0 {
struct C_1722c0;
struct C_1722c0_1;
struct C_1722c0 {
    void f_1722c0();
    char _0[0x1180];
    C_1722c0_1* m1180;
    char _1188[0x3f8];
    void* m1580;
};
struct C_1722c0_1 {
    char _0[0x2b8];
    void* m2b8;
};
extern char data_16eeb54;
void C_1722c0::f_1722c0() {
    C_1722c0_1* x8_1 = m1180;
    m1580 = nullptr;
    x8_1->m2b8 = &data_16eeb54;
}
}

namespace at_172490 {
struct C_172490;
struct C_172490_1;
struct C_172490_2;
struct C_172490_3;
struct C_172490_4;
struct C_172490_5;
struct C_172490 {
    void f_172490();
    char _0[0x14b8];
    C_172490_3* m14b8;
    char _14c0[0xc0];
    void* m1580;
    char _1588[0x78];
    C_172490_5* m1600;
};
struct C_172490_1 {
    void* m0;
    unsigned long m8;
};
struct C_172490_2 {
    void* m0;
    unsigned long m8;
};
struct C_172490_3 {
    char _0[0x58];
    C_172490_4* m58;
};
struct C_172490_4 {
    void sub_10d4ee0(void*, void*);
};
struct C_172490_5 {
    void sub_0031f00();
};
extern char data_16b98c0;
extern char data_16dc7b9;
void C_172490::f_172490() {
    C_172490_1 fr10;
    C_172490_2 fr0;
    C_172490_3* x8_1 = m14b8;
    m1580 = nullptr;
    fr0.m0 = &data_16b98c0;
    fr0.m8 = 12;
    C_172490_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
    m1600->sub_0031f00();
}
}

namespace at_172500 {
struct C_172500 {
    void sub_01606f0(unsigned);
    void sub_0172fe0(unsigned);
    void f_172500();
};
void C_172500::f_172500() {
    sub_0172fe0(7);
    sub_01606f0(0);
}
}

namespace at_172890 {
struct C_172890 {
    void sub_0172910();
    void sub_0172990();
    unsigned sub_0172d80();
    void f_172890();
    char _0[0x11ac];
    unsigned char m11ac;
    char _11ad[0x2f3];
    unsigned char m14a0;
};
void C_172890::f_172890() {
    unsigned long x8_2 = m11ac;
    if ((unsigned)x8_2 != 2) {
        if ((unsigned)x8_2 != 1) {
            if ((unsigned)x8_2 == 0) {
                sub_0172910();
                return;
            }
            return;
        }
        sub_0172990();
        return;
    }
    if (!(sub_0172d80() >> 0 & 1)) {
        m14a0 = 3;
    }
}
}

namespace at_172910 {
struct C_172910_3;
struct C_172910_2;
struct C_172910;
struct C_172910_1;
struct C_172910_3 {
    void sub_07c5b80(void*);
};
struct C_172910_2 {
};
struct C_172910 {
    void sub_0172fe0(unsigned);
    unsigned sub_0173c20();
    void f_172910();
    char _0[0xff0];
    C_172910_1* mff0;
    char _ff8[0x1b4];
    unsigned char m11ac;
    char _11ad[0x31b];
    C_172910_2 m14c8;
    char _14c9[0x97];
    C_172910_3 m1560;
    char _1561[0x1f];
    float m1580;
    unsigned m1584;
    float m1588;
    char _158c[0x14];
    V4 m15a0;
};
struct C_172910_1 {
    void sub_0172f90(float, V4, float);
};
void C_172910::f_172910() {
    m1560.sub_07c5b80(&m14c8);
    float q0_1 = m1580;
    V4 q1_1 = m15a0;
    mff0->sub_0172f90(q0_1, q1_1, 1.0f);
    if (sub_0173c20() >> 0 & 1) {
        m11ac = 1;
        sub_0172fe0(6);
        m1584 = 0;
        m1588 = 0.1f;
    }
}
}

namespace at_172f00 {
struct C_172f00_0;
struct C_172f00_1;
struct C_172f00_0 {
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
    virtual bool v19(void*);
};
struct C_172f00_1 {
    char _0[0x1030];
    C_172f00_0* m1030;
};
bool f_172f00(C_172f00_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 4160);
    if (x1_1) {
        C_172f00_0* x0_1 = x0->m1030;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_172f90 {
struct C_172f90_0;
struct C_172f90_1;
struct C_172f90_2;
struct C_172f90_0 {
    V4 m0;
};
struct C_172f90_1 {
    char _0[0x8];
};
struct C_172f90_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_172f90_2 data_1cc6e88;
void f_172f90(void* x0, V4 q0, V4 q1, V4 q2) noexcept {
    float q1_2;
    C_172f90_0 fr10;
    C_172f90_1 fr8;
    q1_2 = data_1cc6e88.m0;
    fr10.m0 = vMul(vMul(q1, vDup(q2, 0)), vDup(q0, 0));
    put<26, unsigned long, float, float>(&fr8, x0, (unsigned long)&fr10, 0.0f, q1_2);
}
}

namespace at_1730b0 {
struct C_1730b0_0;
struct C_1730b0_1;
struct C_1730b0_0 {
    unsigned char m0;
};
struct C_1730b0_1 {
    V4 m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_1730b0_0 data_1cadf80;
extern C_1730b0_1 data_1cadf90;
V4 f_1730b0() {
    if (!((unsigned long)__atomic_load_n(&data_1cadf80.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadf80) != 0) {
        data_1cadf90.m0 = vMake(0.7071068286895752f, 0.7071067690849304f, 0.0f, 0.0f);
        __cxa_guard_release(&data_1cadf80);
    }
    return data_1cadf90.m0;
}
}

namespace at_173110 {
struct C_173110;
struct C_173110_1;
struct C_173110_2;
struct C_173110 {
    unsigned f_173110() noexcept;
    char _0[0x80];
    C_173110_2* m80;
    char _88[0x14cc];
    float m1554;
};
struct C_173110_1 {
    char _0[0x4];
    float m4;
};
struct C_173110_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_173110_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_173110_1 data_1cc6e10;
unsigned C_173110::f_173110() noexcept {
    C_173110_1* x8_2;
    C_173110_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return x8_2->m4 > m1554;
}
}

namespace at_173c20 {
struct C_173c20;
struct C_173c20_1;
struct C_173c20_2;
struct C_173c20 {
    unsigned f_173c20() noexcept;
    char _0[0x80];
    C_173c20_1* m80;
    char _88[0x14b8];
    float m1540;
    char _1544[0xc];
    float m1550;
    char _1554[0x38];
    unsigned m158c;
};
struct C_173c20_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    float mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_173c20_2 {
    float m0;
};
extern C_173c20_2 data_1cc6e10;
unsigned C_173c20::f_173c20() noexcept {
    float s0_1;
    unsigned x0_1;
    unsigned x21_1 = m158c;
    C_173c20_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        s0_1 = x20_1->mb0;
    } else {
        s0_1 = data_1cc6e10.m0;
    }
    if (!(x21_1 >> 31 & 1)) {
        x0_1 = s0_1 > m1540 + 0.0f;
    } else {
        x0_1 = s0_1 < m1550;
    }
    return x0_1;
}
}

namespace at_173cb0 {
struct C_173cb0_0;
struct C_173cb0_1;
struct C_173cb0_0 {
    unsigned char m0;
};
struct C_173cb0_1 {
    V4 m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_173cb0_0 data_1cadfc0;
extern C_173cb0_1 data_1cadfd0;
V4 f_173cb0() {
    if (!((unsigned long)__atomic_load_n(&data_1cadfc0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadfc0) != 0) {
        V4 q0_2 = vMake(4.0f, 4.0f, 4.0f, 4.0f);
        V4 q0_3 = vPair2(q0_2, q0_2);
        V4 q0_4 = vMix(q0_3, q0_3, 0, 1, 4, 5);
        V4 q1_1 = vRsqrte(q0_4);
        V4 q1_2 = vMul(q1_1, vRsqrts(q1_1, vMul(q1_1, q0_4)));
        data_1cadfd0.m0 = vAnd(vMul(vMul(q1_2, vRsqrts(q1_2, vMul(q0_4, q1_2))), vMake(2.0f, -2.0f, 0.0f, 0.0f)), vNot(vEq(q0_4, vMake(0.0f, 0.0f, 0.0f, 0.0f))));
        __cxa_guard_release(&data_1cadfc0);
    }
    return data_1cadfd0.m0;
}
}

namespace at_173d40 {
struct C_173d40 {
    unsigned sub_0173300(float);
    unsigned sub_0174250();
    unsigned f_173d40();
};
unsigned C_173d40::f_173d40() {
    if (sub_0173300(-0.75f) >> 0 & 1) {
        return 0;
    }
    return sub_0174250();
}
}

namespace at_173d80 {
struct C_173d80_3;
struct C_173d80_2;
struct C_173d80;
struct C_173d80_1;
struct C_173d80_3 {
    void sub_07c5b80(void*);
};
struct C_173d80_2 {
};
struct C_173d80 {
    void sub_0172fe0(unsigned);
    unsigned sub_0173300(float);
    unsigned sub_0173c20();
    unsigned f_173d80();
    char _0[0xff0];
    C_173d80_1* mff0;
    char _ff8[0x1b4];
    unsigned char m11ac;
    char _11ad[0x31b];
    C_173d80_2 m14c8;
    char _14c9[0x97];
    C_173d80_3 m1560;
    char _1561[0x1f];
    float m1580;
    unsigned m1584;
    float m1588;
    char _158c[0x14];
    V4 m15a0;
};
struct C_173d80_1 {
    void sub_0172f90(float, V4, float);
};
unsigned C_173d80::f_173d80() {
    unsigned x20_1;
    m1560.sub_07c5b80(&m14c8);
    float q0_1 = m1580;
    V4 q1_1 = m15a0;
    mff0->sub_0172f90(q0_1, q1_1, 1.0f);
    if (sub_0173c20() >> 0 & 1) {
        if (sub_0173300(-0.75f) >> 0 & 1) {
            x20_1 = 1;
            m11ac = x20_1;
            sub_0172fe0(6);
            m1584 = 0;
            m1588 = 0.1f;
        } else {
            x20_1 = 0;
        }
    } else {
        x20_1 = 1;
    }
    return x20_1;
}
}

namespace at_174880 {
struct C_174880_4;
struct C_174880_3;
struct C_174880;
struct C_174880_1;
struct C_174880_2;
struct C_174880_4 {
    void sub_07c5b80(void*) noexcept;
};
struct C_174880_3 {
};
struct C_174880 {
    unsigned sub_0172f00(unsigned) noexcept;
    void sub_0172fe0(unsigned) noexcept;
    unsigned sub_0173110() noexcept;
    unsigned f_174880() noexcept;
    char _0[0xff0];
    C_174880_2* mff0;
    char _ff8[0x38];
    C_174880_1* m1030;
    char _1038[0x490];
    C_174880_3 m14c8;
    char _14c9[0x97];
    C_174880_4 m1560;
    char _1561[0x1f];
    float m1580;
    char _1584[0x1c];
    V4 m15a0;
};
struct C_174880_1 {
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
struct C_174880_2 {
    void sub_0172f90(float, V4, float) noexcept;
};
unsigned C_174880::f_174880() noexcept {
    float q0_1;
    V4 q1_1;
    unsigned x0_12;
    C_174880_1* x0_5;
    m1560.sub_07c5b80(&m14c8);
    q0_1 = m1580;
    q1_1 = m15a0;
    mff0->sub_0172f90(q0_1, q1_1, 1.0f);
    if (!(sub_0172f00(1) >> 0 & 1)) {
        goto L1748f0;
    }
n1:;
    x0_5 = m1030;
    if (!(x0_5->v23(0) >> 0 & 1)) {
        goto L174914;
    }
n2:;
    sub_0172fe0(10);
    goto L174914;
L1748f0:;
    if (!(sub_0172f00(10) >> 0 & 1) || !(sub_0173110() >> 0 & 1)) {
        goto L174914;
    }
n4:;
    x0_12 = 0;
    goto L174918;
L174914:;
    x0_12 = 1;
L174918:;
    return x0_12;
}
}

namespace at_174930 {
struct C_174930_0;
struct C_174930_1;
struct C_174930_0 {
    unsigned char m0;
};
struct C_174930_1 {
    V4 m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_174930_0 data_1cadfe0;
extern C_174930_1 data_1cadff0;
V4 f_174930() {
    if (!((unsigned long)__atomic_load_n(&data_1cadfe0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cadfe0) != 0) {
        data_1cadff0.m0 = vMake(0.25881919264793396f, 0.9659258127212524f, 0.0f, 0.0f);
        __cxa_guard_release(&data_1cadfe0);
    }
    return data_1cadff0.m0;
}
}

namespace at_174990 {
struct C_174990;
struct C_174990_1;
struct C_174990_2;
struct C_174990 {
    unsigned f_174990() noexcept;
    char _0[0x80];
    C_174990_2* m80;
    char _88[0x14cc];
    float m1554;
};
struct C_174990_1 {
    char _0[0x4];
    float m4;
};
struct C_174990_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_174990_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_174990_1 data_1cc6e10;
unsigned C_174990::f_174990() noexcept {
    C_174990_1* x8_2;
    C_174990_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return x8_2->m4 < m1554 + -5.5f;
}
}

namespace at_175270 {
struct C_175270_0;
struct C_175270_1;
struct C_175270_0 {
    unsigned char m0;
};
struct C_175270_1 {
    V4 m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_175270_0 data_1cae010;
extern C_175270_1 data_1cae020;
V4 f_175270() {
    if (!((unsigned long)__atomic_load_n(&data_1cae010.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cae010) != 0) {
        data_1cae020.m0 = vMake(0.9396926164627075f, 0.3420201241970062f, 0.0f, 0.0f);
        __cxa_guard_release(&data_1cae010);
    }
    return data_1cae020.m0;
}
}

namespace at_1752d0 {
struct C_1752d0;
struct C_1752d0_1;
struct C_1752d0_2;
struct C_1752d0 {
    unsigned f_1752d0() noexcept;
    char _0[0x80];
    C_1752d0_1* m80;
    char _88[0x14b8];
    float m1540;
    char _1544[0xc];
    float m1550;
    char _1554[0x38];
    unsigned m158c;
};
struct C_1752d0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    float mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_1752d0_2 {
    float m0;
};
extern C_1752d0_2 data_1cc6e10;
unsigned C_1752d0::f_1752d0() noexcept {
    float s0_1;
    unsigned x0_1;
    unsigned x21_1 = m158c;
    C_1752d0_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        s0_1 = x20_1->mb0;
    } else {
        s0_1 = data_1cc6e10.m0;
    }
    if (!(x21_1 >> 31 & 1)) {
        x0_1 = s0_1 > m1550 + 2.0f;
    } else {
        x0_1 = s0_1 < m1540 + -2.0f;
    }
    return x0_1;
}
}

namespace at_175480 {
float f_175480() {
    return 5.5f;
}
}

namespace at_175490 {
struct C_175490_0 {
    float m0;
};
extern C_175490_0 data_16afcc0;
float f_175490() {
    return data_16afcc0.m0;
}
}

namespace at_1754a0 {
float f_1754a0() {
    return 0.0f;
}
}

namespace at_175550 {
struct C_175550 {
    void f_175550();
    char _0[0x8];
    void* m8;
};
void C_175550::f_175550() {
    ((void (*)())m8)();
}
}

namespace at_176020 {
struct C_176020_0;
struct C_176020_1;
struct C_176020_0 {
    char _0[0x11ad];
    unsigned char m11ad;
};
struct C_176020_1 {
    C_176020_0* m0;
    Owner* m8;
};
void sub_0159170(void*) noexcept;
Two sub_015bc90(void*, void*, void*);
Two f_176020(C_176020_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    C_176020_0* x22_2;
    unsigned long x8_3;
    auto cw_ = [&]() INLINE {
        sub_0159170(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x0->m8;
    if (!x0_1) {
        goto lock1z;
    }
n1:;
    x19_1 = x0_1->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x22_2 = x0->m0;
    goto n2;
lock1o:;
    x22_2 = nullptr;
n2:;
    if (!isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        goto L1760d8;
    }
L176094:;
    x8_3 = x22_2->m11ad;
    if ((unsigned)x8_3 <= 11 && (1 << (unsigned)x8_3 & 2073) != 0) {
        goto L1760d8;
    }
L1760b8:;
    cw.on = true;
    new ((void*)&x21_2) Two(sub_015bc90(x22_2, x1, x2));
    cw.on = false;
    goto L1760e0;
    x19_1 = nullptr;
L1760d8:;
    x21_2.b = 0; x21_2.a = 3;
L1760e0:;
    sub_0159170(x19_1);
    return x21_2;
}
}

namespace at_176330 {
struct C_176330;
struct C_176330_1;
struct C_176330_2;
struct C_176330_3;
struct C_176330_4;
struct C_176330 {
    void sub_00cdd00(void*, void*, void*);
    void f_176330(unsigned long x1);
};
struct C_176330_1 {
    void* m0;
    unsigned char m8;
    char _9[0x7];
    void* m10;
    void* m18;
};
struct C_176330_2 {
    V4 m0;
    void* m10;
    void* m18;
    Wide m20;
};
struct C_176330_3 {
    float m0;
    float m4;
    float m8;
};
struct C_176330_4 {
    unsigned m0;
};
C_176330_4* sub_0161e40(unsigned);
C_176330_3* sub_01757c0(unsigned);
extern char data_1701ca4;
extern char data_1b616a0;
extern char data_1c50b98;
void C_176330::f_176330(unsigned long x1) {
    C_176330_1 fr30;
    C_176330_2 fr0;
    unsigned long x21_1 = x1 & 255;
    unsigned x20_1 = *(unsigned char*)((char*)&data_1701ca4 + x21_1);
    unsigned x8_3 = sub_0161e40(x20_1)->m0;
    fr30.m0 = &data_1c50b98;
    fr30.m8 = 0;
    fr30.m10 = &fr30.m18;
    fr30.m18 = nullptr;
    *(unsigned*)((char*)&fr30 + 28) = x8_3;
    C_176330_3* x0_4 = sub_01757c0(x20_1);
    V4 q0_4 = vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_4->m0), 1, x0_4->m4), 2, x0_4->m8);
    void* x8_5 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    fr0.m0 = q0_4;
    fr0.m18 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m10 = x8_5;
    put16(fr0.m20, *(Wide*)&nn::util::Vector3f::ConstantOne);
    sub_00cdd00(&fr30, *(void**)((char*)&data_1b616a0 + (x21_1 << 3)), &fr0);
}
}

namespace at_1766c0 {
struct C_1766c0_2;
struct C_1766c0;
struct C_1766c0_1;
struct C_1766c0_2 {
    void sub_01766d0(unsigned, void*, void*);
};
struct C_1766c0 {
    void f_1766c0(C_1766c0_1* x1, void* x2, void* x3);
    char _0[0x8];
    C_1766c0_2 m8;
};
struct C_1766c0_1 {
    unsigned short m0;
};
void C_1766c0::f_1766c0(C_1766c0_1* x1, void* x2, void* x3) {
    m8.sub_01766d0(x1->m0, x2, x3);
}
}

}
// family 0x0170930 _ZN3per9at_1709308C_1709308f_170930Ev
// family 0x0171ba0 _ZN3per9at_171ba08C_171ba08f_171ba0Ev
// family 0x0171bb0 _ZN3per9at_171bb08C_171bb08f_171bb0Ev
// family 0x0171c20 _ZN3per9at_171c208C_171c208f_171c20Ev
// family 0x0171c60 _ZN3per9at_171c608C_171c608f_171c60Ev
// family 0x0171cf0 _ZN3per9at_171cf08C_171cf08f_171cf0Ev
// family 0x0171d70 _ZN3per9at_171d708C_171d708f_171d70Ev
// family 0x0171fc0 _ZN3per9at_171fc08C_171fc08f_171fc0Ev
// family 0x0172070 _ZN3per9at_1720708C_1720708f_172070Ev
// family 0x01720a0 _ZN3per9at_1720a08C_1720a08f_1720a0Ev
// family 0x01720f0 _ZN3per9at_1720f08C_1720f08f_1720f0Ev
// family 0x01722c0 _ZN3per9at_1722c08C_1722c08f_1722c0Ev
// family 0x0172490 _ZN3per9at_1724908C_1724908f_172490Ev
// family 0x0172500 _ZN3per9at_1725008C_1725008f_172500Ev
// family 0x0172890 _ZN3per9at_1728908C_1728908f_172890Ev
// family 0x0172910 _ZN3per9at_1729108C_1729108f_172910Ev
// family 0x0172f00 _ZN3per9at_172f008f_172f00EPNS0_10C_172f00_1Eh
// family 0x0172f90 _ZN3per9at_172f908f_172f90EPvDv4_fS2_S2_
// family 0x01730b0 _ZN3per9at_1730b08f_1730b0Ev
// family 0x0173110 _ZN3per9at_1731108C_1731108f_173110Ev
// family 0x0173c20 _ZN3per9at_173c208C_173c208f_173c20Ev
// family 0x0173cb0 _ZN3per9at_173cb08f_173cb0Ev
// family 0x0173d40 _ZN3per9at_173d408C_173d408f_173d40Ev
// family 0x0173d80 _ZN3per9at_173d808C_173d808f_173d80Ev
// family 0x0174880 _ZN3per9at_1748808C_1748808f_174880Ev
// family 0x0174930 _ZN3per9at_1749308f_174930Ev
// family 0x0174990 _ZN3per9at_1749908C_1749908f_174990Ev
// family 0x0175270 _ZN3per9at_1752708f_175270Ev
// family 0x01752d0 _ZN3per9at_1752d08C_1752d08f_1752d0Ev
// family 0x0175480 _ZN3per9at_1754808f_175480Ev
// family 0x0175490 _ZN3per9at_1754908f_175490Ev
// family 0x01754a0 _ZN3per9at_1754a08f_1754a0Ev
// family 0x0175550 _ZN3per9at_1755508C_1755508f_175550Ev
// family 0x0176020 _ZN3per9at_1760208f_176020EPNS0_10C_176020_1EPvS3_
// family 0x0176330 _ZN3per9at_1763308C_1763308f_176330Em
// family 0x01766c0 _ZN3per9at_1766c08C_1766c08f_1766c0EPNS0_10C_1766c0_1EPvS4_
