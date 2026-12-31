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
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_d10220 {
struct C_d10220;
struct C_d10220_1;
struct C_d10220_2;
struct C_d10220 {
    V4 f_d10220();
    char _0[0x8];
    C_d10220_2* m8;
};
struct C_d10220_1 {
    float m0;
};
struct C_d10220_2 {
    char _0[0x1720];
    V4 m1720;
};
extern C_d10220_1 data_1cc6e80;
V4 C_d10220::f_d10220() {
    return vAnd(vMul(m8->m1720, vDup(vOne(1.0f / data_1cc6e80.m0), 0)), vMakeU(0xffffffff, 0xffffffff, 0xffffffff, 0));
}
}

namespace at_d10320 {
struct C_d10320;
struct C_d10320_1;
struct C_d10320_2;
struct C_d10320_3;
struct C_d10320 {
    void sub_0d14820(unsigned);
    void f_d10320();
    char _0[0x1690];
    C_d10320_1* m1690;
    char _1698[0x8];
    C_d10320_2* m16a0;
    char _16a8[0x38];
    C_d10320_3* m16e0;
};
struct C_d10320_1 {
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
struct C_d10320_2 {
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
struct C_d10320_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d10320::f_d10320() {
    sub_0d14820(1);
    m16a0->v21(1);
    m1690->v21(1);
    m16e0->sub_0deca80(103, 0, 0.0f);
}
}

namespace at_d10380 {
struct C_d10380_3;
struct C_d10380;
struct C_d10380_1;
struct C_d10380_2;
struct C_d10380_3 {
    void sub_0d0a3f0(unsigned);
};
struct C_d10380 {
    void f_d10380();
    char _0[0x80];
    C_d10380_2* m80;
    char _88[0xf68];
    C_d10380_3 mff0;
    char _ff1[0x717];
    float m1708;
};
struct C_d10380_1 {
    float m0;
};
struct C_d10380_2 {
    unsigned sub_0d14d70();
    unsigned sub_0d150d0();
};
extern C_d10380_1 data_1cc6e88;
void C_d10380::f_d10380() {
    if (m80->sub_0d14d70() >> 0 & 1) {
        mff0.sub_0d0a3f0(9);
        return;
    }
    if (m80->sub_0d150d0() >> 0 & 1) {
        mff0.sub_0d0a3f0(14);
        return;
    }
    float s0_2 = m1708 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1708 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    mff0.sub_0d0a3f0(7);
}
}

namespace at_d10f00 {
struct C_d10f00;
struct C_d10f00_1;
struct C_d10f00_2;
struct C_d10f00_3;
struct C_d10f00_4;
struct C_d10f00 {
    void f_d10f00();
    char _0[0x16f8];
    C_d10f00_4* m16f8;
};
struct C_d10f00_1 {
    char _0[0x30];
    C_d10f00_2* m30;
    char _38[0x8];
    C_d10f00_3* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d10f00_2 {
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
struct C_d10f00_3 {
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
struct C_d10f00_4 {
    char _0[0x1c0];
    C_d10f00_1* m1c0;
};
void C_d10f00::f_d10f00() {
    C_d10f00_1* x20_1 = m16f8->m1c0;
    if (x20_1->m91 == 0) {
        return;
    }
    C_d10f00_2* x0_1 = x20_1->m30;
    x20_1->m91 = 0;
    x0_1->v21(0);
    C_d10f00_3* x8_5 = x20_1->m40;
    void* x19_1 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_5, (Owner*)x19_1))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_d10fe0 {
struct Own;
struct C_d10fe0;
struct C_d10fe0_1;
struct C_d10fe0_2;
struct C_d10fe0_3;
struct C_d10fe0_4;
struct C_d10fe0_5;
struct C_d10fe0 {
    void sub_0d0b0c0();
    void sub_0d14820(unsigned);
    void f_d10fe0();
    char _0[0x1670];
    C_d10fe0_5* m1670;
    char _1678[0x48];
    C_d10fe0_2* m16c0;
    char _16c8[0x40];
    float m1708;
    char _170c[0x2a4];
    void* m19b0;
};
struct C_d10fe0_1 {
    void sub_10d4ee0(void*, void*);
};
struct C_d10fe0_2 {
    char _0[0x58];
    C_d10fe0_1* m58;
};
struct C_d10fe0_3 {
    void* m0;
    unsigned long m8;
};
struct C_d10fe0_4 {
    void* m0;
    unsigned long m8;
};
struct C_d10fe0_5 {
    void sub_00e87f0();
};
void sub_0d15d20(unsigned long) noexcept;
void sub_0e2f640(unsigned long, float);
extern char data_16c9fab;
extern char data_16dc7b9;
void C_d10fe0::f_d10fe0() {
    C_d10fe0_1* x0_2;
    unsigned long x20_1;
    unsigned long x21_1;
    C_d10fe0_2* x8_1;
    C_d10fe0_3 fr10;
    C_d10fe0_4 fr0;
    sub_0d14820(0);
    sub_0d0b0c0();
    x8_1 = m16c0;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    x0_2 = x8_1->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
    }
    m1670->sub_00e87f0();
    Held<Own, 0> x21_1_s((void*)&m19b0);
    x21_1 = (unsigned long)x21_1_s.p.get();
    x20_1 = (unsigned long)x21_1_s.raw[1];
    if (isAlive<Own, 0>(x21_1_s)) {
        {
        auto c3_ = [&]() INLINE {
            sub_0d15d20(x20_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0e2f640(x21_1, m1708);
        c3.on = false;
        }
    }
    sub_0d15d20(x20_1);
}
}

namespace at_d11420 {
struct C_d11420;
struct C_d11420_1;
struct C_d11420_2;
struct C_d11420_3;
struct C_d11420_4;
struct C_d11420 {
    void sub_0d14820(unsigned);
    void sub_0d15ae0();
    void f_d11420();
    char _0[0x1640];
    C_d11420_1* m1640;
    char _1648[0x48];
    C_d11420_2* m1690;
    char _1698[0x8];
    C_d11420_3* m16a0;
    char _16a8[0x38];
    C_d11420_4* m16e0;
    char _16e8[0x20];
    float m1708;
};
struct C_d11420_1 {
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
struct C_d11420_2 {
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
struct C_d11420_3 {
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
struct C_d11420_4 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d11420::f_d11420() {
    sub_0d15ae0();
    sub_0d14820(1);
    m16a0->v21(0);
    m1690->v21(0);
    m1640->v16(2);
    m1708 = 1.0f;
    m16e0->sub_0deca80(103, 0, 0.0f);
}
}

namespace at_d114a0 {
struct C_d114a0_2;
struct C_d114a0;
struct C_d114a0_1;
struct C_d114a0_2 {
    void sub_0d0a3f0(unsigned);
};
struct C_d114a0 {
    void f_d114a0();
    char _0[0xff0];
    C_d114a0_2 mff0;
    char _ff1[0x713];
    unsigned char m1704;
    char _1705[0x3];
    float m1708;
};
struct C_d114a0_1 {
    float m0;
};
extern C_d114a0_1 data_1cc6e88;
void C_d114a0::f_d114a0() {
    if (m1704 != 0) {
        return;
    }
    float s0_2 = m1708 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1708 = s0_3;
    if (!(s0_3 <= 1.1920928955078125e-07f) || !(s0_3 >= -1.1920928955078125e-07f)) {
        return;
    }
    mff0.sub_0d0a3f0(4);
}
}

namespace at_d11600 {
struct C_d11600_5;
struct C_d11600;
struct C_d11600_1;
struct C_d11600_2;
struct C_d11600_3;
struct C_d11600_4;
struct C_d11600_6;
struct C_d11600_7;
struct C_d11600_5 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d11600 {
    void f_d11600() noexcept;
    char _0[0xff0];
    C_d11600_5 mff0;
    char _ff1[0x6ef];
    C_d11600_2* m16e0;
    char _16e8[0x1c];
    unsigned char m1704;
};
struct C_d11600_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d11600_2 {
    char _0[0x8];
    C_d11600_3* m8;
    char _10[0x68];
    C_d11600_6* m78;
};
struct C_d11600_3 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d11600_7* m1d0;
};
struct C_d11600_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_d11600_6 {
    char _0[0x10];
    C_d11600_4* m10;
};
struct C_d11600_7 {
    C_d11600_1* m0;
};
void C_d11600::f_d11600() noexcept {
    C_d11600_1* x0_1;
    C_d11600_1* x0_3;
    C_d11600_2* x20_1;
    C_d11600_3* x8_10;
    C_d11600_3* x8_3;
    C_d11600_4* x8_8;
    if (m1704 == 0) {
        goto Ld11624;
    }
Ld11618:;
    return;
Ld11624:;
    x20_1 = m16e0;
    x8_3 = x20_1->m8;
    if ((int)x8_3->m1c8 < 1) {
        goto Ld11658;
    }
n2:;
    x0_1 = x8_3->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld11618;
    }
Ld11658:;
    x8_8 = x20_1->m78->m10;
    if (x8_8 && x8_8->m20 != 0xffffffff) {
        goto Ld11618;
    }
Ld11670:;
    x8_10 = x20_1->m8;
    if ((int)x8_10->m1c8 < 1) {
        goto Ld11618;
    }
n7:;
    x0_3 = x8_10->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld11618;
    }
n9:;
    mff0.sub_0d0a3f0(7);
}
}

namespace at_d116c0 {
struct C_d116c0;
struct C_d116c0_1;
struct C_d116c0_2;
struct C_d116c0_3;
struct C_d116c0 {
    void sub_0d14820(unsigned);
    void f_d116c0();
    char _0[0x1640];
    C_d116c0_1* m1640;
    char _1648[0x48];
    C_d116c0_2* m1690;
    char _1698[0x8];
    C_d116c0_3* m16a0;
};
struct C_d116c0_1 {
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
struct C_d116c0_2 {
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
struct C_d116c0_3 {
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
void C_d116c0::f_d116c0() {
    sub_0d14820(1);
    m16a0->v21(0);
    m1690->v21(0);
    m1640->v16(2);
}
}

namespace at_d11720 {
struct C_d11720_3;
struct C_d11720;
struct C_d11720_1;
struct C_d11720_2;
struct C_d11720_3 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d11720 {
    void sub_0d157f0() noexcept;
    void f_d11720() noexcept;
    char _0[0x80];
    C_d11720_2* m80;
    char _88[0xf68];
    C_d11720_3 mff0;
    char _ff1[0x712];
    unsigned char m1703;
    unsigned char m1704;
};
struct C_d11720_1 {
    unsigned sub_0d14980(float) noexcept;
};
struct C_d11720_2 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_d11720_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_d11720_1 data_1cc6e10;
void C_d11720::f_d11720() noexcept {
    C_d11720_1* x0_1;
    if (m1703 != 0) {
        if (m1704 != 0) {
            return;
        }
        mff0.sub_0d0a3f0(4);
        return;
    }
    C_d11720_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_1 = &x20_1->mb0;
    } else {
        x0_1 = &data_1cc6e10;
    }
    if (!(x0_1->sub_0d14980(3.0f) >> 0 & 1)) {
        sub_0d157f0();
        return;
    }
}
}

namespace at_d117c0 {
struct C_d117c0;
struct C_d117c0_1;
struct C_d117c0_2;
struct C_d117c0_3;
struct C_d117c0_4;
struct C_d117c0 {
    void sub_0d0b0c0();
    void sub_0d14820(unsigned);
    void f_d117c0();
    char _0[0x1680];
    C_d117c0_1* m1680;
    char _1688[0x8];
    C_d117c0_2* m1690;
    char _1698[0x8];
    C_d117c0_3* m16a0;
    char _16a8[0x38];
    C_d117c0_4* m16e0;
};
struct C_d117c0_1 {
    char _0[0xca];
    unsigned short mca;
};
struct C_d117c0_2 {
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
struct C_d117c0_3 {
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
struct C_d117c0_4 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d117c0::f_d117c0() {
    sub_0d14820(1);
    m16a0->v21(0);
    m1690->v21(0);
    sub_0d0b0c0();
    m16e0->sub_0deca80(332, 0, 0.0f);
    C_d117c0_1* x8_5 = m1680;
    x8_5->mca = x8_5->mca | 512;
}
}

namespace at_d11840 {
struct C_d11840_5;
struct C_d11840;
struct C_d11840_1;
struct C_d11840_2;
struct C_d11840_3;
struct C_d11840_4;
struct C_d11840_6;
struct C_d11840_7;
struct C_d11840_5 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d11840 {
    void f_d11840() noexcept;
    char _0[0xff0];
    C_d11840_5 mff0;
    char _ff1[0x6ef];
    C_d11840_2* m16e0;
    char _16e8[0x20];
    float m1708;
};
struct C_d11840_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d11840_2 {
    void sub_0deca80(unsigned, unsigned, float) noexcept;
    char _0[0x8];
    C_d11840_3* m8;
    char _10[0x68];
    C_d11840_6* m78;
};
struct C_d11840_3 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d11840_7* m1d0;
};
struct C_d11840_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_d11840_6 {
    char _0[0x10];
    C_d11840_4* m10;
};
struct C_d11840_7 {
    C_d11840_1* m0;
};
void C_d11840::f_d11840() noexcept {
    C_d11840_1* x0_1;
    C_d11840_1* x0_3;
    C_d11840_2* x0_5;
    C_d11840_2* x20_1;
    C_d11840_3* x8_1;
    C_d11840_4* x8_6;
    C_d11840_3* x8_8;
    x20_1 = m16e0;
    x8_1 = x20_1->m8;
    if ((int)x8_1->m1c8 < 1) {
        goto Ld11880;
    }
n1:;
    x0_1 = x8_1->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld118f8;
    }
Ld11880:;
    x8_6 = x20_1->m78->m10;
    if (x8_6 && x8_6->m20 != 0xffffffff) {
        goto Ld118f8;
    }
Ld11898:;
    x8_8 = x20_1->m8;
    if ((int)x8_8->m1c8 < 1) {
        goto Ld118f8;
    }
n6:;
    x0_3 = x8_8->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld118f8;
    }
n8:;
    x0_5 = m16e0;
    m1708 = 0.5f;
    x0_5->sub_0deca80(333, 0, 0.0f);
    mff0.sub_0d0a3f0(2);
    return;
Ld118f8:;
}
}

namespace at_d11910 {
struct C_d11910;
struct C_d11910_1;
struct C_d11910 {
    void f_d11910();
    char _0[0x1680];
    C_d11910_1* m1680;
};
struct C_d11910_1 {
    char _0[0xcc];
    unsigned short mcc;
};
void C_d11910::f_d11910() {
    C_d11910_1* x8_1 = m1680;
    x8_1->mcc = 0;
    *(unsigned short*)((char*)x8_1 + 219) = 0;
}
}

namespace at_d120f0 {
struct C_d120f0;
struct C_d120f0_1;
struct C_d120f0_2;
struct C_d120f0_3;
struct C_d120f0 {
    void sub_0d14820(unsigned);
    void f_d120f0();
    char _0[0x1690];
    C_d120f0_1* m1690;
    char _1698[0x8];
    C_d120f0_2* m16a0;
    char _16a8[0x38];
    C_d120f0_3* m16e0;
};
struct C_d120f0_1 {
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
struct C_d120f0_2 {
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
struct C_d120f0_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d120f0::f_d120f0() {
    sub_0d14820(1);
    m16a0->v21(0);
    m1690->v21(0);
    m16e0->sub_0deca80(331, 0, 0.0f);
}
}

namespace at_d12660 {
struct C_d12660_7;
struct C_d12660;
struct C_d12660_1;
struct C_d12660_2;
struct C_d12660_3;
struct C_d12660_4;
struct C_d12660_5;
struct C_d12660_6;
struct C_d12660_8;
struct C_d12660_9;
struct C_d12660_10;
struct C_d12660_7 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d12660 {
    void f_d12660() noexcept;
    char _0[0xff0];
    C_d12660_7 mff0;
    char _ff1[0x6ef];
    C_d12660_2* m16e0;
};
struct C_d12660_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d12660_2 {
    char _0[0x8];
    C_d12660_5* m8;
    char _10[0x68];
    C_d12660_8* m78;
};
struct C_d12660_3 {
    char _0[0x4b8];
    C_d12660_4* m4b8;
    Owner* m4c0;
};
struct C_d12660_4 {
    char _0[0x1ba8];
    C_d12660_9* m1ba8;
};
struct C_d12660_5 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d12660_10* m1d0;
};
struct C_d12660_6 {
    char _0[0x20];
    unsigned m20;
};
struct C_d12660_8 {
    char _0[0x10];
    C_d12660_6* m10;
};
struct C_d12660_9 {
    unsigned char m0;
};
struct C_d12660_10 {
    C_d12660_1* m0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_d12660::f_d12660() noexcept {
    C_d12660_1* x0_1;
    C_d12660_1* x0_3;
    C_d12660_2* x20_1;
    C_d12660_3* x20_2;
    Owner* x20_3;
    C_d12660_4* x21_2;
    bool x22_1;
    C_d12660_5* x8_1;
    C_d12660_6* x8_6;
    C_d12660_5* x8_8;
    x20_1 = m16e0;
    x8_1 = x20_1->m8;
    if ((int)x8_1->m1c8 < 1) {
        goto Ld126a4;
    }
n1:;
    x0_1 = x8_1->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld127c8;
    }
Ld126a4:;
    x8_6 = x20_1->m78->m10;
    if (x8_6 && x8_6->m20 != 0xffffffff) {
        goto Ld127c8;
    }
Ld126bc:;
    x8_8 = x20_1->m8;
    if ((int)x8_8->m1c8 < 1) {
        goto Ld127c8;
    }
n6:;
    x0_3 = x8_8->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld127c8;
    }
n8:;
    x20_2 = (C_d12660_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x20_2->m4b8;
    x20_3 = x20_2->m4c0;
    if (!x20_3) {
        goto Ld12728;
    }
n10:;
    x20_3->__add_shared();
    x20_3->__add_shared();
Ld12728:;
    x22_1 = isAlive((const void*)x21_2);
    if (x20_3) {
        goto Ld12784;
    }
Ld12754:;
    if (!x22_1 || x21_2->m1ba8->m0 == 0) {
        goto Ld127a0;
    }
n14:;
    mff0.sub_0d0a3f0(11);
    if (x20_3) {
        goto Ld127b0;
    }
    goto Ld127c8;
Ld12784:;
    x20_3->__release_shared();
    goto Ld12754;
Ld127a0:;
    mff0.sub_0d0a3f0(7);
    if (!x20_3) {
        goto Ld127c8;
    }
Ld127b0:;
    x20_3->__release_shared();
Ld127c8:;
}
}

namespace at_d12940 {
struct C_d12940;
struct C_d12940_1;
struct C_d12940_2;
struct C_d12940 {
    void sub_0d14820(unsigned);
    void f_d12940();
    char _0[0x1690];
    C_d12940_1* m1690;
    char _1698[0x8];
    C_d12940_2* m16a0;
};
struct C_d12940_1 {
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
struct C_d12940_2 {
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
void C_d12940::f_d12940() {
    sub_0d14820(1);
    m16a0->v21(1);
    m1690->v21(1);
}
}

namespace at_d12990 {
struct C_d12990_1;
struct C_d12990;
struct C_d12990_1 {
    void sub_0d0a3f0(unsigned);
};
struct C_d12990 {
    void f_d12990();
    char _0[0xff0];
    C_d12990_1 mff0;
    char _ff1[0x717];
    float m1708;
};
void C_d12990::f_d12990() {
    m1708 = 1.0f;
    mff0.sub_0d0a3f0(0);
}
}

namespace at_d131e0 {
struct C_d131e0;
struct C_d131e0_1;
struct C_d131e0_2;
struct C_d131e0_3;
struct C_d131e0_4;
struct C_d131e0_5;
struct C_d131e0 {
    void sub_0d14820(unsigned);
    void f_d131e0();
    char _0[0x1690];
    C_d131e0_1* m1690;
    char _1698[0x8];
    C_d131e0_2* m16a0;
    char _16a8[0x38];
    C_d131e0_3* m16e0;
    char _16e8[0x10];
    C_d131e0_4* m16f8;
};
struct C_d131e0_1 {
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
struct C_d131e0_2 {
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
struct C_d131e0_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
struct C_d131e0_4 {
    char _0[0x1e8];
    C_d131e0_5* m1e8;
};
struct C_d131e0_5 {
    void sub_0d1e360();
};
void C_d131e0::f_d131e0() {
    sub_0d14820(1);
    m16a0->v21(1);
    m1690->v21(1);
    m16f8->m1e8->sub_0d1e360();
    m16e0->sub_0deca80(81, 0, 0.0f);
}
}

namespace at_d13250 {
struct C_d13250_5;
struct C_d13250;
struct C_d13250_1;
struct C_d13250_2;
struct C_d13250_3;
struct C_d13250_4;
struct C_d13250_6;
struct C_d13250_7;
struct C_d13250_5 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d13250 {
    void f_d13250() noexcept;
    char _0[0xff0];
    C_d13250_5 mff0;
    char _ff1[0x6ef];
    C_d13250_2* m16e0;
    char _16e8[0x20];
    float m1708;
};
struct C_d13250_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d13250_2 {
    char _0[0x8];
    C_d13250_3* m8;
    char _10[0x68];
    C_d13250_6* m78;
};
struct C_d13250_3 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d13250_7* m1d0;
};
struct C_d13250_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_d13250_6 {
    char _0[0x10];
    C_d13250_4* m10;
};
struct C_d13250_7 {
    C_d13250_1* m0;
};
void C_d13250::f_d13250() noexcept {
    C_d13250_1* x0_1;
    C_d13250_1* x0_3;
    C_d13250_2* x20_1;
    C_d13250_3* x8_1;
    C_d13250_4* x8_6;
    C_d13250_3* x8_8;
    x20_1 = m16e0;
    x8_1 = x20_1->m8;
    if ((int)x8_1->m1c8 < 1) {
        goto Ld13290;
    }
n1:;
    x0_1 = x8_1->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld132f4;
    }
Ld13290:;
    x8_6 = x20_1->m78->m10;
    if (x8_6 && x8_6->m20 != 0xffffffff) {
        goto Ld132f4;
    }
Ld132a8:;
    x8_8 = x20_1->m8;
    if ((int)x8_8->m1c8 < 1) {
        goto Ld132f4;
    }
n6:;
    x0_3 = x8_8->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld132f4;
    }
n8:;
    m1708 = 1.0f;
    mff0.sub_0d0a3f0(0);
    return;
Ld132f4:;
}
}

namespace at_d13310 {
struct C_d13310;
struct C_d13310_1;
struct C_d13310_2;
struct C_d13310_3;
struct C_d13310_4;
struct C_d13310 {
    void f_d13310();
    char _0[0x16f8];
    C_d13310_4* m16f8;
};
struct C_d13310_1 {
    char _0[0x30];
    C_d13310_2* m30;
    char _38[0x8];
    C_d13310_3* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d13310_2 {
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
struct C_d13310_3 {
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
struct C_d13310_4 {
    char _0[0x1e8];
    C_d13310_1* m1e8;
};
void C_d13310::f_d13310() {
    C_d13310_1* x20_1 = m16f8->m1e8;
    if (x20_1->m91 == 0) {
        return;
    }
    C_d13310_2* x0_1 = x20_1->m30;
    x20_1->m91 = 0;
    x0_1->v21(0);
    C_d13310_3* x8_5 = x20_1->m40;
    void* x19_1 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_5, (Owner*)x19_1))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_d133f0 {
struct C_d133f0;
struct C_d133f0_1;
struct C_d133f0_2;
struct C_d133f0_3;
struct C_d133f0_4;
struct C_d133f0_5;
struct C_d133f0 {
    void sub_0d14820(unsigned);
    void f_d133f0();
    char _0[0x1690];
    C_d133f0_1* m1690;
    char _1698[0x8];
    C_d133f0_2* m16a0;
    char _16a8[0x38];
    C_d133f0_3* m16e0;
    char _16e8[0x10];
    C_d133f0_4* m16f8;
};
struct C_d133f0_1 {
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
struct C_d133f0_2 {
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
struct C_d133f0_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
struct C_d133f0_4 {
    char _0[0x1e0];
    C_d133f0_5* m1e0;
};
struct C_d133f0_5 {
    void sub_0d1e360();
};
void C_d133f0::f_d133f0() {
    sub_0d14820(1);
    m16a0->v21(1);
    m1690->v21(1);
    m16f8->m1e0->sub_0d1e360();
    m16e0->sub_0deca80(55, 0, 0.0f);
}
}

namespace at_d13460 {
struct C_d13460_5;
struct C_d13460;
struct C_d13460_1;
struct C_d13460_2;
struct C_d13460_3;
struct C_d13460_4;
struct C_d13460_6;
struct C_d13460_7;
struct C_d13460_5 {
    void sub_0d0a3f0(unsigned) noexcept;
};
struct C_d13460 {
    void f_d13460() noexcept;
    char _0[0xff0];
    C_d13460_5 mff0;
    char _ff1[0x6ef];
    C_d13460_2* m16e0;
};
struct C_d13460_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_d13460_2 {
    char _0[0x8];
    C_d13460_3* m8;
    char _10[0x68];
    C_d13460_6* m78;
};
struct C_d13460_3 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_d13460_7* m1d0;
};
struct C_d13460_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_d13460_6 {
    char _0[0x10];
    C_d13460_4* m10;
};
struct C_d13460_7 {
    C_d13460_1* m0;
};
void C_d13460::f_d13460() noexcept {
    C_d13460_1* x0_1;
    C_d13460_1* x0_3;
    C_d13460_2* x20_1;
    C_d13460_3* x8_1;
    C_d13460_4* x8_6;
    C_d13460_3* x8_8;
    x20_1 = m16e0;
    x8_1 = x20_1->m8;
    if ((int)x8_1->m1c8 < 1) {
        goto Ld134a0;
    }
n1:;
    x0_1 = x8_1->m1d0->m0;
    if (x0_1 && x0_1->v5() >> 0 & 1) {
        goto Ld134fc;
    }
Ld134a0:;
    x8_6 = x20_1->m78->m10;
    if (x8_6 && x8_6->m20 != 0xffffffff) {
        goto Ld134fc;
    }
Ld134b8:;
    x8_8 = x20_1->m8;
    if ((int)x8_8->m1c8 < 1) {
        goto Ld134fc;
    }
n6:;
    x0_3 = x8_8->m1d0->m0;
    if (!x0_3 || !(x0_3->v8(1) >> 0 & 1)) {
        goto Ld134fc;
    }
n8:;
    mff0.sub_0d0a3f0(11);
    return;
Ld134fc:;
}
}

namespace at_d13510 {
struct C_d13510;
struct C_d13510_1;
struct C_d13510_2;
struct C_d13510_3;
struct C_d13510_4;
struct C_d13510 {
    void f_d13510();
    char _0[0x16f8];
    C_d13510_4* m16f8;
};
struct C_d13510_1 {
    char _0[0x30];
    C_d13510_2* m30;
    char _38[0x8];
    C_d13510_3* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_d13510_2 {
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
struct C_d13510_3 {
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
struct C_d13510_4 {
    char _0[0x1e0];
    C_d13510_1* m1e0;
};
void C_d13510::f_d13510() {
    C_d13510_1* x20_1 = m16f8->m1e0;
    if (x20_1->m91 == 0) {
        return;
    }
    C_d13510_2* x0_1 = x20_1->m30;
    x20_1->m91 = 0;
    x0_1->v21(0);
    C_d13510_3* x8_5 = x20_1->m40;
    void* x19_1 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_5, (Owner*)x19_1))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_d135f0 {
struct C_d135f0;
struct C_d135f0_1;
struct C_d135f0_2;
struct C_d135f0_3;
struct C_d135f0 {
    void sub_0d14820(unsigned);
    void f_d135f0();
    char _0[0x1690];
    C_d135f0_1* m1690;
    char _1698[0x8];
    C_d135f0_2* m16a0;
    char _16a8[0x38];
    C_d135f0_3* m16e0;
};
struct C_d135f0_1 {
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
struct C_d135f0_2 {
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
struct C_d135f0_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d135f0::f_d135f0() {
    sub_0d14820(1);
    m16a0->v21(1);
    m1690->v21(1);
    m16e0->sub_0deca80(75, 0, 0.0f);
}
}

namespace at_d14000 {
struct C_d14000 {
    void sub_0d148c0();
    void f_d14000(unsigned p1);
    char _0[0x1714];
    unsigned m1714;
};
void C_d14000::f_d14000(unsigned p1) {
    if ((p1 & 255) != 7) {
        sub_0d148c0();
    }
    m1714 = 0;
}
}

namespace at_d14040 {
struct C_d14040 {
    void sub_0d14820(unsigned);
    void f_d14040();
    char _0[0x170c];
    unsigned m170c;
    char _1710[0x8];
    unsigned char m1718;
};
void C_d14040::f_d14040() {
    sub_0d14820(0);
    m1718 = 0;
    m170c = 0;
}
}

namespace at_d148c0 {
struct C_d148c0;
struct C_d148c0_1;
struct C_d148c0_2;
struct C_d148c0 {
    void f_d148c0() noexcept;
    char _0[0x16b0];
    C_d148c0_1* m16b0;
    char _16b8[0x68];
    Wide m1720;
};
struct C_d148c0_1 {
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
    char _8[0x38];
    unsigned m40;
    char _44[0x1c];
    C_d148c0_2* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_d148c0_2 {
    void sub_0915ed0(unsigned) noexcept;
    char _0[0x38];
    unsigned m38;
};
void C_d148c0::f_d148c0() noexcept {
    C_d148c0_1* x0_1;
    C_d148c0_2* x0_2;
    C_d148c0_1* x20_1;
    C_d148c0_2* x8_4;
    unsigned x8_6;
    bool x8_7;
    put16(m1720, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x20_1 = m16b0;
    x8_4 = x20_1->m60;
    if (x8_4 && __atomic_load_n(&x8_4->m38, __ATOMIC_ACQUIRE) != 0) {
        x0_2 = x20_1->m60;
        if (__atomic_load_n(&x0_2->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_2->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    x8_6 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_6 != 0) {
        x20_1->m160 = 0;
    }
    x0_1 = m16b0;
    x8_7 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_7 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_d14980 {
struct C_d14980;
struct C_d14980_1;
struct C_d14980_2;
struct C_d14980_3;
struct C_d14980_4;
struct C_d14980 {
    unsigned f_d14980(float s0) noexcept;
    V4 m0;
};
struct C_d14980_1 {
    V4 m0;
};
struct C_d14980_2 {
    char _0[0x4b8];
    C_d14980_3* m4b8;
    Owner* m4c0;
};
struct C_d14980_3 {
    char _0[0x80];
    C_d14980_4* m80;
};
struct C_d14980_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_d14980_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_d14980_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_d14980::f_d14980(float s0) noexcept {
    unsigned x19_2;
    C_d14980_1* x8_5;
    C_d14980_2* x20_1 = (C_d14980_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_d14980_3* x21_2 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (!x22_1) {
        x19_2 = 0;
    } else {
        C_d14980_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                x21_3->sub_0fb63e0();
            }
            x8_5 = &x21_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q0_2 = vSub(x8_5->m0, m0);
        x19_2 = vGet(vDot(q0_2, q0_2), 0) < s0 * s0;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_d15ae0 {
struct C_d15ae0;
struct C_d15ae0_1;
struct C_d15ae0_2;
struct C_d15ae0 {
    void f_d15ae0();
    char _0[0x80];
    C_d15ae0_2* m80;
};
struct C_d15ae0_1 {
    V4 m0;
};
struct C_d15ae0_2 {
    void sub_0fb6e00(void*);
};
V4 sub_0d15b20();
void C_d15ae0::f_d15ae0() {
    C_d15ae0_1 fr0;
    fr0.m0 = sub_0d15b20();
    C_d15ae0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00(&fr0);
    }
}
}

namespace at_d16e50 {
struct C_d16e50_0 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*);
void sub_0d0a3f0(void*, unsigned);
LOCAL void f_d16e50(C_d16e50_0* x0) {
    Owner* x19_1;
    void* x20_2;
    Owner* x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_0d0a3f0(((char*)x20_2 + 4080), 15);
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d175a0 {
struct C_d175a0_0 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*) noexcept;
void sub_0d094e0(void*, void*, void*, unsigned);
LOCAL void f_d175a0(C_d175a0_0* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_085a4c0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0d094e0(x22_2, x1, x2, 0);
        cw.on = false;
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d177e0 {
struct C_d177e0_0 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*) noexcept;
void sub_0d09320(void*, void*, void*);
LOCAL void f_d177e0(C_d177e0_0* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_085a4c0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0d09320(x22_2, x1, x2);
        cw.on = false;
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d18600 {
struct C_d18600_0;
struct C_d18600_1;
struct C_d18600_2;
struct C_d18600_0 {
    void* m0;
    unsigned long m8;
};
struct C_d18600_1 {
    void* m0;
    Owner* m8;
};
struct C_d18600_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d3b0(void*);
void sub_00a5c70(void*, void*, void*, float, float);
void sub_085a4c0(void*) noexcept;
void sub_0d09320(void*, void*, void*);
void sub_0d0a3f0(void*, unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16b6e7c;
extern char data_1b50000;
extern char data_1ca1d70;
extern C_d18600_2 data_1cab240;
void f_d18600(C_d18600_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    C_d18600_0 fr0;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c15_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
                sub_085a4c0(x19_1);
            };
            Guard<decltype(c15_)> c15{c15_, true};
            sub_009d3b0(&data_1ca1d70);
            c15.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16b6e7c;
        fr0.m8 = 24;
        {
        auto c13_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c13_)> c13{c13_, true};
        sub_00a5c70(&fr0, ((char*)x2 + 48), nullptr, 1.0f, 1.0f);
        c13.on = false;
        }
        sub_0d0a3f0(((char*)x22_2 + 4080), 13);
        {
        auto c14_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c14_)> c14{c14_, true};
        sub_0d09320(x22_2, x1, x2);
        c14.on = false;
        }
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d188f0 {
struct C_d188f0_0;
struct C_d188f0_1;
struct C_d188f0_0 {
    unsigned short m0;
    char _2[0x2];
};
struct C_d188f0_1 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*) noexcept;
void sub_0d08fb0(void*, void*, void*, void*);
void sub_0d0a3f0(void*, unsigned);
void f_d188f0(C_d188f0_1* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    unsigned short fre4_; C_d188f0_0& fre4 = *(C_d188f0_0*)&fre4_;
    fre4.m0 = p1;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        if (*(unsigned char*)&fre4 != 3) {
            sub_0d0a3f0(((char*)x22_2 + 4080), 13);
        }
        {
        auto c3_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0d08fb0(x22_2, &fre4, x2, x3);
        c3.on = false;
        }
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d18b50 {
struct C_d18b50_0;
struct C_d18b50_1;
struct C_d18b50_2;
struct C_d18b50_0 {
    void* m0;
    unsigned long m8;
};
struct C_d18b50_1 {
    void* m0;
    Owner* m8;
};
struct C_d18b50_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d3b0(void*);
void sub_00a5c70(void*, void*, void*, float, float);
void sub_085a4c0(void*) noexcept;
void sub_0d09320(void*, void*, void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16b6e7c;
extern char data_1b50000;
extern char data_1ca1d70;
extern C_d18b50_2 data_1cab240;
void f_d18b50(C_d18b50_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    C_d18b50_0 fr0;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c15_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
                sub_085a4c0(x19_1);
            };
            Guard<decltype(c15_)> c15{c15_, true};
            sub_009d3b0(&data_1ca1d70);
            c15.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        fr0.m0 = &data_16b6e7c;
        fr0.m8 = 24;
        {
        auto c13_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c13_)> c13{c13_, true};
        sub_00a5c70(&fr0, ((char*)x2 + 48), nullptr, 1.0f, 1.0f);
        c13.on = false;
        }
        {
        auto c14_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c14_)> c14{c14_, true};
        sub_0d09320(x22_2, x1, x2);
        c14.on = false;
        }
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d18d40 {
struct C_d18d40_0 {
    unsigned long sub_0d18d60();
};
unsigned long f_d18d40(void* x0, void* x1, C_d18d40_0* x2) {
    return x2->sub_0d18d60() & 65535;
}
}

namespace at_d18ea0 {
struct C_d18ea0_0;
struct C_d18ea0_1;
struct C_d18ea0_0 {
    C_d18ea0_1* m0;
};
struct C_d18ea0_1 {
    char _0[0x9c];
    unsigned char m9c;
};
extern C_d18ea0_0 data_1cc1368;
unsigned f_d18ea0() {
    return data_1cc1368.m0->m9c >> 6 & 1;
}
}

namespace at_d18ec0 {
struct C_d18ec0;
struct C_d18ec0_1;
struct C_d18ec0_2;
struct C_d18ec0_3;
struct C_d18ec0_4;
struct C_d18ec0_5;
struct C_d18ec0_6;
struct C_d18ec0_7;
struct C_d18ec0_8;
struct C_d18ec0_9;
struct C_d18ec0_10;
struct C_d18ec0_11;
struct C_d18ec0_12;
struct C_d18ec0_13;
struct C_d18ec0_14;
struct C_d18ec0_15;
struct C_d18ec0_16;
struct C_d18ec0_17;
struct C_d18ec0_18;
struct C_d18ec0 {
    void f_d18ec0();
    C_d18ec0_18* m0;
    C_d18ec0_17* m8;
    C_d18ec0_16* m10;
    C_d18ec0_15* m18;
    C_d18ec0_14* m20;
    C_d18ec0_13* m28;
    C_d18ec0_12* m30;
    C_d18ec0_11* m38;
    C_d18ec0_10* m40;
    C_d18ec0_9* m48;
    C_d18ec0_8* m50;
    C_d18ec0_7* m58;
    C_d18ec0_6* m60;
    C_d18ec0_5* m68;
    C_d18ec0_4* m70;
    C_d18ec0_3* m78;
    C_d18ec0_2* m80;
    C_d18ec0_1* m88;
};
struct C_d18ec0_1 {
    void sub_0d198c0();
};
struct C_d18ec0_2 {
    void sub_0d198c0();
};
struct C_d18ec0_3 {
    void sub_0d198c0();
};
struct C_d18ec0_4 {
    void sub_0d198c0();
};
struct C_d18ec0_5 {
    void sub_0d198c0();
};
struct C_d18ec0_6 {
    void sub_0d198c0();
};
struct C_d18ec0_7 {
    void sub_0d198c0();
};
struct C_d18ec0_8 {
    void sub_0d198c0();
};
struct C_d18ec0_9 {
    void sub_0d198c0();
};
struct C_d18ec0_10 {
    void sub_0d198c0();
};
struct C_d18ec0_11 {
    void sub_0d198c0();
};
struct C_d18ec0_12 {
    void sub_0d198c0();
};
struct C_d18ec0_13 {
    void sub_0d198c0();
};
struct C_d18ec0_14 {
    void sub_0d198c0();
};
struct C_d18ec0_15 {
    void sub_0d198c0();
};
struct C_d18ec0_16 {
    void sub_0d198c0();
};
struct C_d18ec0_17 {
    void sub_0d198c0();
};
struct C_d18ec0_18 {
    void sub_0d198c0();
};
void C_d18ec0::f_d18ec0() {
    C_d18ec0_1* x20_1 = m88;
    m88 = nullptr;
    if (x20_1) {
        x20_1->sub_0d198c0();
        ::operator delete(x20_1);
    }
    C_d18ec0_2* x20_2 = m80;
    m80 = nullptr;
    if (x20_2) {
        x20_2->sub_0d198c0();
        ::operator delete(x20_2);
    }
    C_d18ec0_3* x20_3 = m78;
    m78 = nullptr;
    if (x20_3) {
        x20_3->sub_0d198c0();
        ::operator delete(x20_3);
    }
    C_d18ec0_4* x20_4 = m70;
    m70 = nullptr;
    if (x20_4) {
        x20_4->sub_0d198c0();
        ::operator delete(x20_4);
    }
    C_d18ec0_5* x20_5 = m68;
    m68 = nullptr;
    if (x20_5) {
        x20_5->sub_0d198c0();
        ::operator delete(x20_5);
    }
    C_d18ec0_6* x20_6 = m60;
    m60 = nullptr;
    if (x20_6) {
        x20_6->sub_0d198c0();
        ::operator delete(x20_6);
    }
    C_d18ec0_7* x20_7 = m58;
    m58 = nullptr;
    if (x20_7) {
        x20_7->sub_0d198c0();
        ::operator delete(x20_7);
    }
    C_d18ec0_8* x20_8 = m50;
    m50 = nullptr;
    if (x20_8) {
        x20_8->sub_0d198c0();
        ::operator delete(x20_8);
    }
    C_d18ec0_9* x20_9 = m48;
    m48 = nullptr;
    if (x20_9) {
        x20_9->sub_0d198c0();
        ::operator delete(x20_9);
    }
    C_d18ec0_10* x20_10 = m40;
    m40 = nullptr;
    if (x20_10) {
        x20_10->sub_0d198c0();
        ::operator delete(x20_10);
    }
    C_d18ec0_11* x20_11 = m38;
    m38 = nullptr;
    if (x20_11) {
        x20_11->sub_0d198c0();
        ::operator delete(x20_11);
    }
    C_d18ec0_12* x20_12 = m30;
    m30 = nullptr;
    if (x20_12) {
        x20_12->sub_0d198c0();
        ::operator delete(x20_12);
    }
    C_d18ec0_13* x20_13 = m28;
    m28 = nullptr;
    if (x20_13) {
        x20_13->sub_0d198c0();
        ::operator delete(x20_13);
    }
    C_d18ec0_14* x20_14 = m20;
    m20 = nullptr;
    if (x20_14) {
        x20_14->sub_0d198c0();
        ::operator delete(x20_14);
    }
    C_d18ec0_15* x20_15 = m18;
    m18 = nullptr;
    if (x20_15) {
        x20_15->sub_0d198c0();
        ::operator delete(x20_15);
    }
    C_d18ec0_16* x20_16 = m10;
    m10 = nullptr;
    if (x20_16) {
        x20_16->sub_0d198c0();
        ::operator delete(x20_16);
    }
    C_d18ec0_17* x20_17 = m8;
    m8 = nullptr;
    if (x20_17) {
        x20_17->sub_0d198c0();
        ::operator delete(x20_17);
    }
    C_d18ec0_18* x20_18 = m0;
    m0 = nullptr;
    if (!x20_18) {
        return;
    }
    x20_18->sub_0d198c0();
    ::operator delete(x20_18);
}
}

namespace at_d19b60 {
struct C_d19b60_0;
struct C_d19b60_1;
struct C_d19b60_0 {
    unsigned short m0;
    char _2[0x2];
};
struct C_d19b60_1 {
    void* m0;
    Owner* m8;
};
void sub_085a4c0(void*) noexcept;
void sub_0d08fb0(void*, void*, void*, void*);
void f_d19b60(C_d19b60_1* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    unsigned short fre4_; C_d19b60_0& fre4 = *(C_d19b60_0*)&fre4_;
    fre4.m0 = p1;
    x0_1 = x0->m8;
    if (!x0_1) {
        x19_1 = nullptr;
    } else {
        x19_1 = x0_1->lock();
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c4_ = [&]() INLINE {
            sub_085a4c0(x19_1);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_0d08fb0(x22_2, &fre4, x2, x3);
        c4.on = false;
        }
    }
    sub_085a4c0(x19_1);
}
}

namespace at_d19f60 {
struct C_d19f60;
struct C_d19f60_2;
struct C_d19f60_1;
struct C_d19f60_3;
struct C_d19f60_4;
struct C_d19f60_5;
struct C_d19f60_6;
struct C_d19f60_7;
struct C_d19f60 {
    void f_d19f60(C_d19f60_6* x1, C_d19f60_7* x2);
    C_d19f60_2* m0;
    C_d19f60_1* m8;
};
struct C_d19f60_2 {
    void sub_0deb320(void*, void*, void*);
};
struct C_d19f60_1 {
    void* m0;
    void* m8;
    void* m10;
    C_d19f60_2 m18;
};
struct C_d19f60_3 {
    void* m0;
    Owner* m8;
};
struct C_d19f60_4 {
    void* m0;
    Owner* m8;
};
struct C_d19f60_5 {
    void* m0;
    Owner* m8;
};
struct C_d19f60_6 {
    void* m0;
    Owner* m8;
};
struct C_d19f60_7 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c171e8;
void C_d19f60::f_d19f60(C_d19f60_6* x1, C_d19f60_7* x2) {
    C_d19f60_1* x0_2;
    Owner* x0_4;
    C_d19f60_2* x21_1;
    Owner* x22_2;
    Owner* x22_3;
    Owner* x8_4;
    C_d19f60_3 fr20;
    C_d19f60_4 fr10;
    C_d19f60_5 fr0;
    x0_2 = (C_d19f60_1*)::operator new(176);
    x0_2->m0 = &data_1c171e8;
    x21_1 = &x0_2->m18;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    fr20.m0 = x1->m0;
    x8_4 = x1->m8;
    fr20.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x22_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x22_2;
    if (x22_2) {
        x22_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x22_2) {
            x22_2->__release_shared();
        }
        Owner* x21_2e = fr10.m8;
        if (x21_2e) {
            x21_2e->__release_shared();
        }
        Owner* x0_12e = fr20.m8;
        if (x0_12e) {
            x0_12e->__release_weak();
        }
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x21_1->sub_0deb320(&fr20, &fr10, &fr0);
    c4.on = false;
    }
    if (x22_2) {
        x22_2->__release_shared();
    }
    x22_3 = fr10.m8;
    if (x22_3) {
        x22_3->__release_shared();
    }
    x0_4 = fr20.m8;
    if (x0_4) {
        x0_4->__release_weak();
    }
    m0 = x21_1;
    m8 = x0_2;
}
}

namespace at_d1a1e0 {
struct C_d1a1e0_3;
struct C_d1a1e0_2;
struct C_d1a1e0_1;
struct C_d1a1e0;
struct C_d1a1e0_3 {
    void sub_0d1a2f0();
};
struct C_d1a1e0_2 {
    void sub_0410080();
};
struct C_d1a1e0_1 {
    void sub_0d1a3a0();
};
struct C_d1a1e0 {
    void f_d1a1e0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
    C_d1a1e0_1 m38;
    char _39[0x27];
    C_d1a1e0_2 m60;
    char _61[0x17];
    C_d1a1e0_3 m78;
};
extern char data_1c17220;
void C_d1a1e0::f_d1a1e0() {
    m0 = &data_1c17220;
    m78.sub_0d1a2f0();
    m60.sub_0410080();
    m38.sub_0d1a3a0();
    Owner* x20_1 = m30;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m20;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_d1a3e0 {
struct C_d1a3e0 {
    void f_d1a3e0();
    C_d1a3e0* m0;
    char _8[0x18];
    Owner* m20;
    char _28[0x10];
    Owner* m38;
};
void C_d1a3e0::f_d1a3e0() {
    C_d1a3e0* x19_1 = this;
    while (x19_1) {
        C_d1a3e0* x20_1 = x19_1;
        x19_1 = x19_1->m0;
        Owner* x21_1 = x20_1->m38;
        if (x21_1) {
            x21_1->__release_shared();
        }
        Owner* x21_2 = x20_1->m20;
        if (x21_2) {
            x21_2->__release_shared();
        }
        ::operator delete(x20_1);
    }
}
}

namespace at_d1b1d0 {
struct C_d1b1d0;
struct C_d1b1d0_1;
struct C_d1b1d0_2;
struct C_d1b1d0_3;
struct C_d1b1d0_4;
struct C_d1b1d0 {
    void f_d1b1d0(unsigned p1);
    C_d1b1d0_1* m0;
    Owner* m8;
};
struct C_d1b1d0_1 {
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
    virtual unsigned v13(void*);
};
struct C_d1b1d0_2 {
    void sub_0829e50(void*, unsigned);
    C_d1b1d0_1* m0;
    Owner* m8;
};
struct C_d1b1d0_3 {
    unsigned char m0;
};
struct C_d1b1d0_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1701114;
extern char data_1b511c8;
extern C_d1b1d0_3 data_1cab3b0;
extern C_d1b1d0_4 data_1cab3b8;
void C_d1b1d0::f_d1b1d0(unsigned p1) {
    Owner* x19_2;
    C_d1b1d0_1* x21_1;
    C_d1b1d0_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
Ld1b200:;
    if (!x21_1) {
        goto Ld1b274;
    }
Ld1b204:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto Ld1b274;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto Ld1b27c;
    }
n4:;
    x19_2->__add_shared();
    goto Ld1b27c;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto Ld1b204;
    }
Ld1b274:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Ld1b27c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_1701114, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto Ld1b2c0;
    }
Ld1b2ac:;
    return;
Ld1b2c0:;
    x19_2->__release_shared();
    goto Ld1b2ac;
}
}

namespace at_d1d160 {
struct C_d1d160_5;
struct C_d1d160;
struct C_d1d160_1;
struct C_d1d160_2;
struct C_d1d160_3;
struct C_d1d160_4;
struct C_d1d160_6;
struct C_d1d160_5 {
    void sub_0d0a3f0(unsigned);
};
struct C_d1d160 {
    void f_d1d160(C_d1d160_3* x1, C_d1d160_4* x2);
    char _0[0x80];
    C_d1d160_1* m80;
    char _88[0x1d8];
    void* m260;
    void* m268;
    char _270[0xd80];
    C_d1d160_5 mff0;
    char _ff1[0x68f];
    C_d1d160_2* m1680;
    char _1688[0x58];
    C_d1d160_6* m16e0;
    char _16e8[0x20];
    float m1708;
    char _170c[0x2a4];
    void* m19b0;
    Owner* m19b8;
};
struct C_d1d160_1 {
    void sub_0fb6e00(void*);
};
struct C_d1d160_2 {
    char _0[0xcc];
    unsigned short mcc;
};
struct C_d1d160_3 {
    void* m0;
    void* m8;
};
struct C_d1d160_4 {
    void* m0;
    Owner* m8;
};
struct C_d1d160_6 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_d1d160::f_d1d160(C_d1d160_3* x1, C_d1d160_4* x2) {
    m19b0 = nullptr;
    Owner* x0_1 = m19b8;
    m19b8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    C_d1d160_1* x0_2 = m80;
    m1708 = 1.5f;
    if (x0_2) {
        x0_2->sub_0fb6e00(x1);
    }
    m268 = x1->m8;
    m260 = x1->m0;
    mff0.sub_0d0a3f0(2);
    m16e0->sub_0deca80(103, 0, 0.0f);
    C_d1d160_2* x8_4 = m1680;
    x8_4->mcc = 0;
    *(unsigned short*)((char*)x8_4 + 219) = 0;
    void* x9_1 = x2->m0;
    Owner* x8_5 = x2->m8;
    if (x8_5) {
        x8_5->__add_weak();
    }
    Owner* x0_5 = m19b8;
    m19b0 = x9_1;
    m19b8 = x8_5;
    if (x0_5) {
        x0_5->__release_weak();
        return;
    }
}
}

namespace at_d1d230 {
struct C_d1d230;
struct C_d1d230_1;
struct C_d1d230 {
    void f_d1d230(C_d1d230_1* x1);
    void* m0;
    Owner* m8;
    char _10[0x2c];
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    char _48[0xa8];
    unsigned char mf0;
};
struct C_d1d230_1 {
    void* m0;
    Owner* m8;
};
void C_d1d230::f_d1d230(C_d1d230_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x20_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m44 = 0xeaaaaaa0;
    m3c = 715827882;
    m40 = 357913952;
    mf0 = 1;
}
}

namespace at_d1d2e0 {
struct C_d1d2e0;
struct C_d1d2e0_1;
struct C_d1d2e0 {
    void f_d1d2e0();
    void* m0;
    C_d1d2e0_1* m8;
};
struct C_d1d2e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_d1d2e0::f_d1d2e0() {
    C_d1d2e0_1* x19_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_d1ddf0 {
struct C_d1ddf0;
struct C_d1ddf0_1;
struct C_d1ddf0_2;
struct C_d1ddf0_3;
struct C_d1ddf0 {
    void f_d1ddf0(float s0, float s1);
    char _0[0x8];
    float m8;
    float mc;
    char _10[0x20];
    C_d1ddf0_1* m30;
    char _38[0x28];
    C_d1ddf0_2* m60;
    char _68[0x28];
    C_d1ddf0_3* m90;
};
struct C_d1ddf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_d1ddf0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_d1ddf0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
void C_d1ddf0::f_d1ddf0(float s0, float s1) {
    float s0_1 = m8;
    if (s0_1 <= s0) {
        if (s0_1 + s1 > s0) {
            C_d1ddf0_1* x0_2 = m30;
            if (x0_2) {
                x0_2->v6();
            }
        }
        float s0_3 = mc;
        if (s0_3 >= s0) {
            C_d1ddf0_2* x0_1 = m60;
            if (x0_1) {
                x0_1->v6();
                s0_3 = mc;
            }
            if (!(s0_3 - s1 < s0)) {
                return;
            }
            C_d1ddf0_3* x0_3 = m90;
            if (x0_3) {
                x0_3->v6();
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_d1df30 {
struct C_d1df30;
struct C_d1df30_1;
struct C_d1df30_2;
struct C_d1df30_3;
struct C_d1df30 {
    void f_d1df30();
    char _0[0x8];
    C_d1df30_1* m8;
};
struct C_d1df30_1 {
    char _0[0x30];
    C_d1df30_2* m30;
    char _38[0x8];
    C_d1df30_3* m40;
    void* m48;
};
struct C_d1df30_2 {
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
struct C_d1df30_3 {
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
void C_d1df30::f_d1df30() {
    C_d1df30_1* x20_1 = m8;
    C_d1df30_2* x0_1 = x20_1->m30;
    x0_1->v21(0);
    C_d1df30_3* x8_3 = x20_1->m40;
    void* x19_1 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_3, (Owner*)x19_1))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_d1e090 {
struct C_d1e090;
struct C_d1e090_1;
struct C_d1e090_2;
struct C_d1e090_3;
struct C_d1e090 {
    void f_d1e090();
    char _0[0x8];
    C_d1e090_1* m8;
};
struct C_d1e090_1 {
    char _0[0x30];
    C_d1e090_2* m30;
    char _38[0x8];
    C_d1e090_3* m40;
    void* m48;
};
struct C_d1e090_2 {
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
struct C_d1e090_3 {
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
void C_d1e090::f_d1e090() {
    C_d1e090_1* x20_1 = m8;
    C_d1e090_2* x0_1 = x20_1->m30;
    x0_1->v21(1);
    C_d1e090_3* x8_3 = x20_1->m40;
    void* x19_1 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_3, (Owner*)x19_1))) {
        return;
    }
    x20_1->m40->v21(1);
}
}

namespace at_d1e9b0 {
struct C_d1e9b0_1;
struct C_d1e9b0;
struct C_d1e9b0_1 {
    void sub_0d1e9d0(void*);
};
struct C_d1e9b0 {
    void f_d1e9b0(void* x1) noexcept;
    char _0[0x60];
    C_d1e9b0_1 m60;
};
void C_d1e9b0::f_d1e9b0(void* x1) noexcept {
    m60.sub_0d1e9d0(x1);
}
}

namespace at_d1e9d0 {
struct C_d1e9d0_0;
struct C_d1e9d0_1;
struct C_d1e9d0_0 {
    void sub_0d1ea40(void*);
    void sub_0d1eab0(void*);
    char _0[0x20];
    C_d1e9d0_1* m20;
    char _28[0x8];
};
struct C_d1e9d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* f_d1e9d0(void* x0, void* x1) {
    C_d1e9d0_0 fr0;
    fr0.sub_0d1ea40(x1);
    fr0.sub_0d1eab0(x0);
    C_d1e9d0_1* x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    return x0;
}
}

namespace at_d1f580 {
struct C_d1f580_0;
struct C_d1f580_1;
struct C_d1f580_0 {
    C_d1f580_1* m0;
};
struct C_d1f580_1 {
    char _0[0x9c];
    unsigned char m9c;
};
unsigned long sub_08d1a30(unsigned, unsigned, unsigned);
extern C_d1f580_0 data_1cc1368;
unsigned long f_d1f580() {
    if ((unsigned long)data_1cc1368.m0->m9c >> 6 & 1) {
        return 1;
    }
    return sub_08d1a30(112, 1, 0xffffffff);
}
}

namespace at_d1f5b0 {
struct C_d1f5b0 {
    void f_d1f5b0();
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    Owner* m58;
    void* m60;
    Owner* m68;
    void* m70;
    Owner* m78;
    void* m80;
    Owner* m88;
    void* m90;
    Owner* m98;
    void* ma0;
    Owner* ma8;
    void* mb0;
    Owner* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
    Owner* md8;
    void* me0;
    Owner* me8;
    void* mf0;
    Owner* mf8;
    void* m100;
    Owner* m108;
    void* m110;
    Owner* m118;
    void* m120;
    Owner* m128;
    void* m130;
    Owner* m138;
    void* m140;
    Owner* m148;
    void* m150;
    Owner* m158;
    void* m160;
    Owner* m168;
    void* m170;
    Owner* m178;
    void* m180;
    Owner* m188;
    void* m190;
    Owner* m198;
    void* m1a0;
    Owner* m1a8;
    void* m1b0;
    Owner* m1b8;
    char _1c0[0x90];
    void* m250;
    Owner* m258;
};
void C_d1f5b0::f_d1f5b0() {
    Owner* x20_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m28;
    m20 = nullptr;
    m28 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m58;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m68;
    m60 = nullptr;
    m68 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m88;
    m80 = nullptr;
    m88 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m98;
    m90 = nullptr;
    m98 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = ma8;
    ma0 = nullptr;
    ma8 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = mb8;
    mb0 = nullptr;
    mb8 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = mc8;
    mc0 = nullptr;
    mc8 = nullptr;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = md8;
    md0 = nullptr;
    md8 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = me8;
    me0 = nullptr;
    me8 = nullptr;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = mf8;
    mf0 = nullptr;
    mf8 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m108;
    m100 = nullptr;
    m108 = nullptr;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m118;
    m110 = nullptr;
    m118 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m128;
    m120 = nullptr;
    m128 = nullptr;
    if (x20_19) {
        x20_19->__release_shared();
    }
    Owner* x20_20 = m138;
    m130 = nullptr;
    m138 = nullptr;
    if (x20_20) {
        x20_20->__release_shared();
    }
    Owner* x20_21 = m148;
    m140 = nullptr;
    m148 = nullptr;
    if (x20_21) {
        x20_21->__release_shared();
    }
    Owner* x20_22 = m158;
    m150 = nullptr;
    m158 = nullptr;
    if (x20_22) {
        x20_22->__release_shared();
    }
    Owner* x20_23 = m168;
    m160 = nullptr;
    m168 = nullptr;
    if (x20_23) {
        x20_23->__release_shared();
    }
    Owner* x20_24 = m178;
    m170 = nullptr;
    m178 = nullptr;
    if (x20_24) {
        x20_24->__release_shared();
    }
    Owner* x20_25 = m188;
    m180 = nullptr;
    m188 = nullptr;
    if (x20_25) {
        x20_25->__release_shared();
    }
    Owner* x20_26 = m198;
    m190 = nullptr;
    m198 = nullptr;
    if (x20_26) {
        x20_26->__release_shared();
    }
    Owner* x20_27 = m1a8;
    m1a0 = nullptr;
    m1a8 = nullptr;
    if (x20_27) {
        x20_27->__release_shared();
    }
    Owner* x20_28 = m1b8;
    m1b0 = nullptr;
    m1b8 = nullptr;
    if (x20_28) {
        x20_28->__release_shared();
    }
    Owner* x20_29 = m258;
    m250 = nullptr;
    m258 = nullptr;
    if (x20_29) {
        x20_29->__release_shared();
    }
}
}

}
// family 0x0d10220 _ZN3per9at_d102208C_d102208f_d10220Ev
// family 0x0d10320 _ZN3per9at_d103208C_d103208f_d10320Ev
// family 0x0d10380 _ZN3per9at_d103808C_d103808f_d10380Ev
// family 0x0d10f00 _ZN3per9at_d10f008C_d10f008f_d10f00Ev
// family 0x0d10fe0 _ZN3per9at_d10fe08C_d10fe08f_d10fe0Ev
// family 0x0d11420 _ZN3per9at_d114208C_d114208f_d11420Ev
// family 0x0d114a0 _ZN3per9at_d114a08C_d114a08f_d114a0Ev
// family 0x0d11600 _ZN3per9at_d116008C_d116008f_d11600Ev
// family 0x0d116c0 _ZN3per9at_d116c08C_d116c08f_d116c0Ev
// family 0x0d11720 _ZN3per9at_d117208C_d117208f_d11720Ev
// family 0x0d117c0 _ZN3per9at_d117c08C_d117c08f_d117c0Ev
// family 0x0d11840 _ZN3per9at_d118408C_d118408f_d11840Ev
// family 0x0d11910 _ZN3per9at_d119108C_d119108f_d11910Ev
// family 0x0d120f0 _ZN3per9at_d120f08C_d120f08f_d120f0Ev
// family 0x0d12660 _ZN3per9at_d126608C_d126608f_d12660Ev
// family 0x0d12940 _ZN3per9at_d129408C_d129408f_d12940Ev
// family 0x0d12990 _ZN3per9at_d129908C_d129908f_d12990Ev
// family 0x0d131e0 _ZN3per9at_d131e08C_d131e08f_d131e0Ev
// family 0x0d13250 _ZN3per9at_d132508C_d132508f_d13250Ev
// family 0x0d13310 _ZN3per9at_d133108C_d133108f_d13310Ev
// family 0x0d133f0 _ZN3per9at_d133f08C_d133f08f_d133f0Ev
// family 0x0d13460 _ZN3per9at_d134608C_d134608f_d13460Ev
// family 0x0d13510 _ZN3per9at_d135108C_d135108f_d13510Ev
// family 0x0d135f0 _ZN3per9at_d135f08C_d135f08f_d135f0Ev
// family 0x0d14000 _ZN3per9at_d140008C_d140008f_d14000Ej
// family 0x0d14040 _ZN3per9at_d140408C_d140408f_d14040Ev
// family 0x0d148c0 _ZN3per9at_d148c08C_d148c08f_d148c0Ev
// family 0x0d14980 _ZN3per9at_d149808C_d149808f_d14980Ef
// family 0x0d15ae0 _ZN3per9at_d15ae08C_d15ae08f_d15ae0Ev
// family 0x0d16e50 _ZN3per9at_d16e508f_d16e50EPNS0_10C_d16e50_0E
// family 0x0d175a0 _ZN3per9at_d175a08f_d175a0EPNS0_10C_d175a0_0EPvS3_
// family 0x0d177e0 _ZN3per9at_d177e08f_d177e0EPNS0_10C_d177e0_0EPvS3_
// family 0x0d18600 _ZN3per9at_d186008f_d18600EPNS0_10C_d18600_1EPvS3_
// family 0x0d188f0 _ZN3per9at_d188f08f_d188f0EPNS0_10C_d188f0_1EjPvS3_
// family 0x0d18b50 _ZN3per9at_d18b508f_d18b50EPNS0_10C_d18b50_1EPvS3_
// family 0x0d18d40 _ZN3per9at_d18d408f_d18d40EPvS1_PNS0_10C_d18d40_0E
// family 0x0d18ea0 _ZN3per9at_d18ea08f_d18ea0Ev
// family 0x0d18ec0 _ZN3per9at_d18ec08C_d18ec08f_d18ec0Ev
// family 0x0d19b60 _ZN3per9at_d19b608f_d19b60EPNS0_10C_d19b60_1EjPvS3_
// family 0x0d19f60 _ZN3per9at_d19f608C_d19f608f_d19f60EPNS0_10C_d19f60_6EPNS0_10C_d19f60_7E
// family 0x0d1a1e0 _ZN3per9at_d1a1e08C_d1a1e08f_d1a1e0Ev
// family 0x0d1a3e0 _ZN3per9at_d1a3e08C_d1a3e08f_d1a3e0Ev
// family 0x0d1b1d0 _ZN3per9at_d1b1d08C_d1b1d08f_d1b1d0Ej
// family 0x0d1d160 _ZN3per9at_d1d1608C_d1d1608f_d1d160EPNS0_10C_d1d160_3EPNS0_10C_d1d160_4E
// family 0x0d1d230 _ZN3per9at_d1d2308C_d1d2308f_d1d230EPNS0_10C_d1d230_1E
// family 0x0d1d2e0 _ZN3per9at_d1d2e08C_d1d2e08f_d1d2e0Ev
// family 0x0d1ddf0 _ZN3per9at_d1ddf08C_d1ddf08f_d1ddf0Eff
// family 0x0d1df30 _ZN3per9at_d1df308C_d1df308f_d1df30Ev
// family 0x0d1e090 _ZN3per9at_d1e0908C_d1e0908f_d1e090Ev
// family 0x0d1e9b0 _ZN3per9at_d1e9b08C_d1e9b08f_d1e9b0EPv
// family 0x0d1e9d0 _ZN3per9at_d1e9d08f_d1e9d0EPvS1_
// family 0x0d1f580 _ZN3per9at_d1f5808f_d1f580Ev
// family 0x0d1f5b0 _ZN3per9at_d1f5b08C_d1f5b08f_d1f5b0Ev
