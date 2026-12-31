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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_6c2b30 {
struct C_6c2b30;
struct C_6c2b30_1;
struct C_6c2b30_2;
struct C_6c2b30_3;
struct C_6c2b30_4;
struct C_6c2b30 {
    void sub_0fac040();
    void f_6c2b30() noexcept;
    char _0[0x1610];
    C_6c2b30_3* m1610;
};
struct C_6c2b30_1 {
    void* m0;
    unsigned long m8;
};
struct C_6c2b30_2 {
    void* m0;
    unsigned long m8;
};
struct C_6c2b30_3 {
    char _0[0x58];
    C_6c2b30_4* m58;
};
struct C_6c2b30_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16e801c;
void C_6c2b30::f_6c2b30() noexcept {
    C_6c2b30_1 fr10;
    C_6c2b30_2 fr0;
    C_6c2b30_3* x20_1 = m1610;
    fr0.m0 = &data_16e801c;
    fr0.m8 = 13;
    C_6c2b30_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_6c2b30_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    sub_0fac040();
}
}

namespace at_6c71c0 {
struct C_6c71c0_1;
struct C_6c71c0;
struct C_6c71c0_1 {
};
struct C_6c71c0 {
    void sub_06c71f0(void*);
    void f_6c71c0();
    char _0[0x260];
    C_6c71c0_1 m260;
};
void C_6c71c0::f_6c71c0() {
    sub_06c71f0(&m260);
}
}

namespace at_6c71d0 {
struct C_6c71d0 {
    void sub_0fac040();
    void f_6c71d0();
    char _0[0x1664];
    unsigned char m1664;
};
void C_6c71d0::f_6c71d0() {
    if (m1664 != 0) {
        sub_0fac040();
        return;
    }
}
}

namespace at_6c71f0 {
struct C_6c71f0_4;
struct C_6c71f0;
struct C_6c71f0_3;
struct C_6c71f0_1;
struct C_6c71f0_2;
struct C_6c71f0_4 {
    void sub_06c74f0(unsigned) noexcept;
};
struct C_6c71f0 {
    void sub_06c73d0() noexcept;
    void f_6c71f0(unsigned long x1) noexcept;
    char _0[0x80];
    C_6c71f0_1* m80;
    char _88[0xf68];
    C_6c71f0_4 mff0;
    char _ff1[0x4bb];
    unsigned m14ac;
    unsigned m14b0;
    char _14b4[0x5c];
    C_6c71f0_2* m1510;
    char _1518[0x134];
    unsigned m164c;
    char _1650[0x16];
    unsigned char m1666;
};
struct C_6c71f0_3 {
    char _0[0x10];
    V4 m10;
};
struct C_6c71f0_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(unsigned) noexcept;
    char _0[0xb0];
    C_6c71f0_3 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_6c71f0_2 {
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
    char _8[0x268];
    unsigned char m270;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern C_6c71f0_3 data_1cc6e10;
void C_6c71f0::f_6c71f0(unsigned long x1) noexcept {
    V4 q0_12;
    C_6c71f0_1* x0_1;
    C_6c71f0_2* x0_2;
    C_6c71f0_1* x20_1;
    unsigned long x8_14;
    C_6c71f0_3* x8_2;
    x0_1 = m80;
    if (!x0_1) {
        goto L6c73b8;
    }
n1:;
    x0_1->sub_0fb68e0((unsigned)x1);
    x20_1 = m80;
    if (!x20_1) {
        goto L6c73b8;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto L6c73ac;
    }
L6c721c:;
    x8_2 = &x20_1->mb0;
L6c7220:;
    q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    x8_14 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x0_2 = m1510;
    m14ac = (unsigned)x8_14;
    m14b0 = (unsigned)x8_14;
    m164c = 0;
    x0_2->v24();
    m1510->m270 = 1;
    sub_06c73d0();
    mff0.sub_06c74f0(m1666);
    return;
L6c73ac:;
    x20_1->sub_0fb63e0();
    goto L6c721c;
L6c73b8:;
    x8_2 = &data_1cc6e10;
    goto L6c7220;
}
}

namespace at_6c73d0 {
struct C_6c73d0;
struct C_6c73d0_1;
struct C_6c73d0_2;
struct C_6c73d0_3;
struct C_6c73d0_4;
struct C_6c73d0 {
    void f_6c73d0();
    char _0[0x1530];
    C_6c73d0_1* m1530;
    char _1538[0x18];
    void* m1550;
    Owner* m1558;
    char _1560[0x105];
    unsigned char m1665;
};
struct C_6c73d0_1 {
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
    void sub_1055830(unsigned, void*, float);
    char _8[0x98];
    C_6c73d0_4* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_6c73d0_2 {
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
};
struct C_6c73d0_3 {
    void* m0;
    Owner* m8;
};
struct C_6c73d0_4 {
    char _0[0x8];
    C_6c73d0_2* m8;
};
void C_6c73d0::f_6c73d0() {
    float s0_2;
    C_6c73d0_1* x0_1;
    C_6c73d0_1* x0_2;
    Owner* x20_1;
    C_6c73d0_2* x8_5;
    void* x8_801;
    C_6c73d0_3 fr0;
    s0_2 = (float)m1665;
    x0_1 = m1530;
    x8_801 = m1550;
    x20_1 = m1558;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->sub_1055830(1, &fr0, s0_2);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1530;
    if ((int)x0_2->mb8 >= 2) {
        x8_5 = x0_2->ma0->m8;
        if (x8_5) {
            x8_5->v15();
            x0_2 = m1530;
        }
    }
    x0_2->v16();
}
}

namespace at_6c7d80 {
struct C_6c7d80_3;
struct C_6c7d80;
struct C_6c7d80_1;
struct C_6c7d80_2;
struct C_6c7d80_3 {
    void sub_06c74f0(unsigned);
};
struct C_6c7d80 {
    void f_6c7d80(unsigned p1);
    char _0[0x80];
    C_6c7d80_2* m80;
    char _88[0xf68];
    C_6c7d80_3 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x4ae];
    unsigned m14ac;
    unsigned m14b0;
};
struct C_6c7d80_1 {
    V4 m0;
};
struct C_6c7d80_2 {
    void sub_0fb73c0(void*);
};
V4 sub_07c58a0(unsigned);
void C_6c7d80::f_6c7d80(unsigned p1) {
    C_6c7d80_1 fr0;
    unsigned long x1 = p1;
    unsigned x20_1 = (unsigned)x1;
    if (mffd != (unsigned char)x1) {
        mff0.sub_06c74f0(x20_1);
    }
    if ((x20_1 & 255) == 16) {
        unsigned x0_2 = m14b0;
        m14ac = x0_2;
        fr0.m0 = sub_07c58a0(x0_2);
        C_6c7d80_2* x0_3 = m80;
        if (x0_3) {
            x0_3->sub_0fb73c0(&fr0);
        }
    }
}
}

namespace at_6c7e40 {
struct C_6c7e40;
struct C_6c7e40_1;
struct C_6c7e40 {
    V4 f_6c7e40();
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x492];
    V4 m1490;
    char _14a0[0x70];
    C_6c7e40_1* m1510;
    char _1518[0x134];
    float m164c;
};
struct C_6c7e40_1 {
    char _0[0xb0];
    V4 mb0;
};
V4 C_6c7e40::f_6c7e40() {
    V4 q0_1 = m1510->mb0;
    unsigned x8_2 = mffd;
    if (x8_2 == 6 || x8_2 == 3) {
        q0_1 = vAdd(q0_1, m1490);
        if (x8_2 == 3) {
            q0_1 = vAdd(q0_1, vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m164c));
        }
    }
    return q0_1;
}
}

namespace at_6c8420 {
struct C_6c8420_0;
struct C_6c8420_1;
struct C_6c8420_2;
struct C_6c8420_3;
struct C_6c8420_0 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_6c8420_1 {
    C_6c8420_2* m0;
    Owner* m8;
};
struct C_6c8420_2 {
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
};
struct C_6c8420_3 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x1434];
    C_6c8420_2* m14e0;
    Owner* m14e8;
};
void sub_06c83c0(void*);
void sub_06cc0c0(void*);
void f_6c8420(C_6c8420_3* x0, unsigned p1) {
    C_6c8420_0 fr10;
    C_6c8420_1 fr0;
    C_6c8420_2* x0_1 = x0->m14e0;
    Owner* x21_1 = x0->m14e8;
    if (x21_1) {
        x21_1->__add_shared();
    }
    if (x0_1) {
        unsigned x8_2 = x0->ma8;
        fr10.m0 = 0x91f737c8;
        fr10.m4 = x8_2;
        fr10.m8 = nullptr;
        x0_1->v18(&fr10);
    }
    sub_06c83c0(x21_1);
    if ((p1 & 255) == 1) {
        C_6c8420_2* x8_6 = x0->m14e0;
        Owner* x19_2 = x0->m14e8;
        fr0.m0 = x8_6;
        fr0.m8 = x19_2;
        if (x19_2) {
            x19_2->__add_shared();
        }
        sub_06cc0c0(&fr0);
        sub_06c83c0(x19_2);
    }
}
}

namespace at_6c8560 {
struct C_6c8560;
struct C_6c8560_1;
struct C_6c8560_2;
struct C_6c8560_3;
struct C_6c8560_4;
struct C_6c8560_5;
struct C_6c8560 {
    void sub_06c8420(unsigned);
    void f_6c8560();
    char _0[0x1470];
    unsigned long m1470;
    char _1478[0x58];
    C_6c8560_1* m14d0;
    char _14d8[0x8];
    C_6c8560_5* m14e0;
    char _14e8[0x18];
    C_6c8560_2* m1500;
    char _1508[0x8];
    C_6c8560_3* m1510;
    char _1518[0x108];
    void* m1620;
    Owner* m1628;
    char _1630[0x1c];
    unsigned m164c;
};
struct C_6c8560_1 {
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
struct C_6c8560_2 {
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
struct C_6c8560_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c8560_4 {
    void* m0;
    Owner* m8;
};
struct C_6c8560_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6c8560::f_6c8560() {
    C_6c8560_1* x0_1;
    C_6c8560_2* x0_2;
    Owner* x20_1;
    C_6c8560_3* x8_11;
    Owner* x8_2;
    C_6c8560_4 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1620;
    x8_2 = m1628;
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
    x0_2 = m1500;
    m1470 = 0x100003f800000ul;
    x0_2->v21(1);
    m14e0->m1c4 = 1;
    m164c = 0;
    sub_06c8420(0);
    x8_11 = m1510;
    x8_11->mca = x8_11->mca & 0xfffffff7;
}
}

namespace at_6c86a0 {
struct C_6c86a0_1;
struct C_6c86a0;
struct C_6c86a0_1 {
    void sub_06c74f0(unsigned);
};
struct C_6c86a0 {
    void f_6c86a0();
    char _0[0xff0];
    C_6c86a0_1 mff0;
    char _ff1[0x483];
    short m1474;
    short m1476;
};
void C_6c86a0::f_6c86a0() {
    if ((int)m1474 < (int)m1476) {
        return;
    }
    mff0.sub_06c74f0(6);
}
}

namespace at_6c86c0 {
struct C_6c86c0;
struct C_6c86c0_1;
struct C_6c86c0_2;
struct C_6c86c0_3;
struct C_6c86c0_4;
struct C_6c86c0 {
    void sub_06c8420(unsigned);
    void sub_06caf70();
    void sub_06cb560();
    void f_6c86c0();
    char _0[0x14a0];
    void* m14a0;
    char _14a8[0x28];
    C_6c86c0_1* m14d0;
    char _14d8[0x28];
    C_6c86c0_2* m1500;
    char _1508[0x8];
    C_6c86c0_3* m1510;
    char _1518[0x78];
    void* m1590;
    Owner* m1598;
};
struct C_6c86c0_1 {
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
struct C_6c86c0_2 {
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
struct C_6c86c0_3 {
    char _0[0xca];
    unsigned short mca;
    char _cc[0x1a4];
    unsigned char m270;
};
struct C_6c86c0_4 {
    void* m0;
    Owner* m8;
};
void C_6c86c0::f_6c86c0() {
    C_6c86c0_1* x0_1;
    C_6c86c0_2* x0_2;
    Owner* x20_1;
    Owner* x8_3;
    C_6c86c0_3* x8_9;
    C_6c86c0_4 fr0;
    m1510->m270 = 0;
    sub_06cb560();
    x0_1 = m14d0;
    fr0.m0 = m1590;
    x8_3 = m1598;
    fr0.m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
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
    x0_2 = m1500;
    m14a0 = nullptr;
    x0_2->v21(0);
    sub_06caf70();
    sub_06c8420(0);
    x8_9 = m1510;
    x8_9->mca = x8_9->mca | 8;
}
}

namespace at_6c8850 {
struct C_6c8850;
struct C_6c8850_1;
struct C_6c8850_2;
struct C_6c8850_4;
struct C_6c8850_3;
struct C_6c8850_5;
struct C_6c8850_6;
struct C_6c8850_7;
struct C_6c8850 {
    void sub_06c8420(unsigned);
    void f_6c8850();
    char _0[0x80];
    C_6c8850_3* m80;
    char _88[0x13e8];
    unsigned long m1470;
    char _1478[0x28];
    unsigned long m14a0;
    char _14a8[0x28];
    C_6c8850_1* m14d0;
    char _14d8[0x8];
    C_6c8850_7* m14e0;
    char _14e8[0x18];
    C_6c8850_2* m1500;
    char _1508[0x8];
    C_6c8850_5* m1510;
    char _1518[0x68];
    void* m1580;
    Owner* m1588;
    char _1590[0xb4];
    unsigned m1644;
    float m1648;
    unsigned m164c;
    unsigned m1650;
    char _1654[0xc];
    float m1660;
};
struct C_6c8850_1 {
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
struct C_6c8850_2 {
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
struct C_6c8850_4 {
    V4 m0;
};
struct C_6c8850_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6c8850_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6c8850_5 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c8850_6 {
    void* m0;
    Owner* m8;
};
struct C_6c8850_7 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern C_6c8850_4 data_1cc6e10;
void C_6c8850::f_6c8850() {
    C_6c8850_1* x0_1;
    C_6c8850_2* x0_2;
    Owner* x20_1;
    C_6c8850_3* x20_2;
    C_6c8850_4* x8_19;
    Owner* x8_2;
    C_6c8850_5* x8_20;
    C_6c8850_6 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1580;
    x8_2 = m1588;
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
    x0_2 = m1500;
    m1470 = 0x1e00003d088889ul;
    x0_2->v21(0);
    m14e0->m1c4 = 0;
    m1644 = 0;
    m1648 = 6.0f;
    m164c = 0;
    m1650 = 0;
    x20_2 = m80;
    m14a0 = 0xbe088889be088889ul;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
        }
        x8_19 = &x20_2->mb0;
    } else {
        x8_19 = &data_1cc6e10;
    }
    m1660 = vGet(x8_19->m0, 1);
    sub_06c8420(1);
    x8_20 = m1510;
    x8_20->mca = x8_20->mca | 8;
}
}

namespace at_6c8a90 {
struct C_6c8a90;
struct C_6c8a90_1;
struct C_6c8a90_2;
struct C_6c8a90_3;
struct C_6c8a90_4;
struct C_6c8a90_5;
struct C_6c8a90 {
    void sub_06c8420(unsigned);
    void sub_06cb560();
    void f_6c8a90();
    char _0[0x14a0];
    void* m14a0;
    char _14a8[0x28];
    C_6c8a90_1* m14d0;
    char _14d8[0x8];
    C_6c8a90_5* m14e0;
    char _14e8[0x18];
    C_6c8a90_2* m1500;
    char _1508[0x8];
    C_6c8a90_3* m1510;
    char _1518[0x58];
    void* m1570;
    Owner* m1578;
    char _1580[0xcc];
    unsigned m164c;
};
struct C_6c8a90_1 {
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
    virtual unsigned v19(void*);
};
struct C_6c8a90_2 {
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
struct C_6c8a90_3 {
    char _0[0xca];
    unsigned short mca;
    char _cc[0x1a4];
    unsigned char m270;
};
struct C_6c8a90_4 {
    void* m0;
    Owner* m8;
};
struct C_6c8a90_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6c8a90::f_6c8a90() {
    C_6c8a90_1* x0_1;
    C_6c8a90_1* x0_3;
    C_6c8a90_2* x0_4;
    void* x1_1;
    Owner* x20_1;
    C_6c8a90_3* x8_12;
    Owner* x8_5;
    C_6c8a90_4 fr0;
    sub_06cb560();
    m1510->m270 = 1;
    x0_1 = m14d0;
    x1_1 = m1570;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m14d0;
        fr0.m0 = m1570;
        x8_5 = m1578;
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
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_4 = m1500;
        x0_4->v21(0);
        m14e0->m1c4 = 1;
        m164c = 0;
        m14a0 = nullptr;
    }
    sub_06c8420(0);
    x8_12 = m1510;
    x8_12->mca = x8_12->mca | 8;
}
}

namespace at_6c8bf0 {
struct C_6c8bf0_3;
struct C_6c8bf0;
struct C_6c8bf0_1;
struct C_6c8bf0_2;
struct C_6c8bf0_3 {
    void sub_06c74f0(unsigned);
};
struct C_6c8bf0 {
    void f_6c8bf0();
    char _0[0xff0];
    C_6c8bf0_3 mff0;
    char _ff1[0x4df];
    C_6c8bf0_2* m14d0;
    char _14d8[0x28];
    C_6c8bf0_1* m1500;
    char _1508[0x154];
    unsigned char m165c;
};
struct C_6c8bf0_1 {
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
    virtual unsigned v22();
};
struct C_6c8bf0_2 {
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
    virtual void v24();
    virtual float v25();
};
unsigned sub_019e660(unsigned);
void C_6c8bf0::f_6c8bf0() {
    C_6c8bf0_1* x0_1 = m1500;
    if (!(x0_1->v22() >> 0 & 1)) {
        C_6c8bf0_2* x0_3 = m14d0;
        if (x0_3->v25() >= 5.0f) {
            C_6c8bf0_1* x0_4 = m1500;
            x0_4->v21(1);
        }
    }
    C_6c8bf0_2* x0_5 = m14d0;
    if (x0_5->v23(0) >> 0 & 1) {
        if (m165c != 0) {
            if (sub_019e660(99) >> 0 & 1) {
                mff0.sub_06c74f0(1);
                return;
            }
            mff0.sub_06c74f0(0);
            return;
        }
        mff0.sub_06c74f0(0);
        return;
    }
}
}

namespace at_6c8cb0 {
struct C_6c8cb0;
struct C_6c8cb0_1;
struct C_6c8cb0_2;
struct C_6c8cb0_3;
struct C_6c8cb0_4;
struct C_6c8cb0 {
    void sub_06c8420(unsigned);
    void sub_06cb240();
    void f_6c8cb0(unsigned char p1);
    char _0[0x14d0];
    C_6c8cb0_1* m14d0;
    char _14d8[0x28];
    C_6c8cb0_2* m1500;
    char _1508[0x8];
    C_6c8cb0_3* m1510;
    char _1518[0xe8];
    void* m1600;
    Owner* m1608;
    char _1610[0x3c];
    unsigned m164c;
    char _1650[0xd];
    unsigned char m165d;
};
struct C_6c8cb0_1 {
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
    virtual unsigned v19(void*);
};
struct C_6c8cb0_2 {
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
struct C_6c8cb0_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c8cb0_4 {
    void* m0;
    Owner* m8;
};
void C_6c8cb0::f_6c8cb0(unsigned char p1) {
    C_6c8cb0_1* x0_1;
    C_6c8cb0_2* x0_4;
    C_6c8cb0_1* x0_6;
    void* x1_1;
    Owner* x21_1;
    C_6c8cb0_3* x8_7;
    Owner* x8_9;
    C_6c8cb0_4 fr0;
    x0_1 = m14d0;
    x1_1 = m1600;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_6 = m14d0;
        fr0.m0 = m1600;
        x8_9 = m1608;
        fr0.m8 = x8_9;
        if (x8_9) {
            x8_9->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_6->v17(&fr0, 0.10000000149011612f, 0.0f);
        cw.on = false;
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if (p1 <= 7) {
        sub_06cb240();
    }
    x0_4 = m1500;
    x0_4->v21(1);
    m164c = 0;
    m165d = 0;
    sub_06c8420(0);
    x8_7 = m1510;
    x8_7->mca = x8_7->mca & 0xfffffff7;
}
}

namespace at_6c8e10 {
struct C_6c8e10_1;
struct C_6c8e10_0;
struct C_6c8e10_2;
struct C_6c8e10_1 {
};
struct C_6c8e10_0 {
    void* sub_06cb2c0();
    char _0[0xff0];
    C_6c8e10_1 mff0;
    char _ff1[0x483];
    short m1474;
    short m1476;
    char _1478[0x68];
    C_6c8e10_2* m14e0;
    char _14e8[0x175];
    unsigned char m165d;
};
struct C_6c8e10_2 {
    char _0[0x288];
    unsigned char m288;
};
C_6c8e10_0* sub_019e660(unsigned);
C_6c8e10_0* sub_06c74f0(void*, unsigned);
void* sub_06cb240(void*);
C_6c8e10_0* sub_06cb2c0(void*);
void f_6c8e10(C_6c8e10_0* x0) {
    C_6c8e10_0* x19_1 = x0;
    if ((int)x0->m1474 < (int)x0->m1476) {
        if (x19_1->m14e0->m288 != 0) {
            x0 = sub_06cb2c0(x19_1);
            unsigned x20_1 = (unsigned)(unsigned long)x0 & 1;
            if (x19_1->m165d == 0 && (unsigned long)x0 >> 0 & 1) {
                x0 = sub_019e660(100);
                if ((unsigned long)x0 >> 0 & 1) {
                    x0 = sub_06c74f0(&x19_1->mff0, 2);
                }
            }
            x19_1->m165d = x20_1;
        }
        return;
    }
    sub_06cb240(x19_1);
}
}

namespace at_6c8ea0 {
struct C_6c8ea0;
struct C_6c8ea0_1;
struct C_6c8ea0_2;
struct C_6c8ea0_3;
struct C_6c8ea0_4;
struct C_6c8ea0_5;
struct C_6c8ea0 {
    void sub_06c8420(unsigned);
    void f_6c8ea0();
    char _0[0x14a0];
    void* m14a0;
    char _14a8[0x28];
    C_6c8ea0_1* m14d0;
    char _14d8[0x8];
    C_6c8ea0_5* m14e0;
    char _14e8[0x18];
    C_6c8ea0_2* m1500;
    char _1508[0x8];
    C_6c8ea0_3* m1510;
    char _1518[0xf8];
    void* m1610;
    Owner* m1618;
    char _1620[0x2c];
    unsigned m164c;
};
struct C_6c8ea0_1 {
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
struct C_6c8ea0_2 {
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
struct C_6c8ea0_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c8ea0_4 {
    void* m0;
    Owner* m8;
};
struct C_6c8ea0_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6c8ea0::f_6c8ea0() {
    C_6c8ea0_1* x0_1;
    C_6c8ea0_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_6c8ea0_3* x8_9;
    C_6c8ea0_4 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1610;
    x8_2 = m1618;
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
    x0_2 = m1500;
    m14a0 = nullptr;
    x0_2->v21(0);
    m14e0->m1c4 = 1;
    m164c = 0;
    sub_06c8420(0);
    x8_9 = m1510;
    x8_9->mca = x8_9->mca | 8;
}
}

namespace at_6c8fd0 {
struct C_6c8fd0_2;
struct C_6c8fd0;
struct C_6c8fd0_1;
struct C_6c8fd0_3;
struct C_6c8fd0_2 {
    void sub_06c74f0(unsigned);
};
struct C_6c8fd0 {
    void f_6c8fd0();
    char _0[0xff0];
    C_6c8fd0_2 mff0;
    char _ff1[0x51f];
    C_6c8fd0_3* m1510;
};
struct C_6c8fd0_1 {
    float m0;
};
struct C_6c8fd0_3 {
    char _0[0x28c];
    float m28c;
};
extern C_6c8fd0_1 data_16afe14;
void C_6c8fd0::f_6c8fd0() {
    if (!(m1510->m28c <= data_16afe14.m0)) {
        return;
    }
    mff0.sub_06c74f0(7);
}
}

namespace at_6c9000 {
struct C_6c9000;
struct C_6c9000_1;
struct C_6c9000_2;
struct C_6c9000_3;
struct C_6c9000_4;
struct C_6c9000_5;
struct C_6c9000 {
    void sub_06c8420(unsigned);
    void f_6c9000();
    char _0[0x14a0];
    void* m14a0;
    char _14a8[0x28];
    C_6c9000_1* m14d0;
    char _14d8[0x8];
    C_6c9000_5* m14e0;
    char _14e8[0x18];
    C_6c9000_2* m1500;
    char _1508[0x8];
    C_6c9000_3* m1510;
    char _1518[0x118];
    void* m1630;
    Owner* m1638;
    char _1640[0xc];
    unsigned m164c;
};
struct C_6c9000_1 {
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
struct C_6c9000_2 {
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
struct C_6c9000_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c9000_4 {
    void* m0;
    Owner* m8;
};
struct C_6c9000_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6c9000::f_6c9000() {
    C_6c9000_1* x0_1;
    C_6c9000_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_6c9000_3* x8_9;
    C_6c9000_4 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1630;
    x8_2 = m1638;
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
    x0_2 = m1500;
    m14a0 = nullptr;
    x0_2->v21(0);
    m14e0->m1c4 = 1;
    m164c = 0;
    sub_06c8420(0);
    x8_9 = m1510;
    x8_9->mca = x8_9->mca | 8;
}
}

namespace at_6c9130 {
struct C_6c9130_1;
struct C_6c9130;
struct C_6c9130_2;
struct C_6c9130_1 {
    void sub_06c74f0(unsigned);
};
struct C_6c9130 {
    void f_6c9130();
    char _0[0xff0];
    C_6c9130_1 mff0;
    char _ff1[0x4df];
    C_6c9130_2* m14d0;
};
struct C_6c9130_2 {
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
void C_6c9130::f_6c9130() {
    if (m14d0->v23(0) >> 0 & 1) {
        mff0.sub_06c74f0(0);
        return;
    }
}
}

namespace at_6c9180 {
struct C_6c9180;
struct C_6c9180_1;
struct C_6c9180_2;
struct C_6c9180_3;
struct C_6c9180_4;
struct C_6c9180 {
    void sub_06c8420(unsigned);
    void sub_06caf70();
    void f_6c9180();
    char _0[0x14a0];
    void* m14a0;
    char _14a8[0x28];
    C_6c9180_1* m14d0;
    char _14d8[0x8];
    C_6c9180_2* m14e0;
    char _14e8[0x28];
    C_6c9180_3* m1510;
    char _1518[0x48];
    void* m1560;
    Owner* m1568;
    char _1570[0xdc];
    unsigned m164c;
    char _1650[0x4];
    unsigned char m1654;
};
struct C_6c9180_1 {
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
struct C_6c9180_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_6c9180_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6c9180_4 {
    void* m0;
    Owner* m8;
};
void C_6c9180::f_6c9180() {
    C_6c9180_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_6c9180_2* x8_6;
    C_6c9180_3* x8_8;
    C_6c9180_4 fr0;
    x0_1 = m14d0;
    fr0.m0 = m1560;
    x8_2 = m1568;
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
    x8_6 = m14e0;
    m14a0 = nullptr;
    x8_6->m1c4 = 1;
    m164c = 0;
    sub_06caf70();
    m1654 = 0;
    sub_06c8420(0);
    x8_8 = m1510;
    x8_8->mca = x8_8->mca & 0xfffffff7;
}
}

namespace at_6cf3a0 {
struct C_6cf3a0;
struct C_6cf3a0_2;
struct C_6cf3a0_1;
struct C_6cf3a0 {
    void f_6cf3a0();
    C_6cf3a0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_6cf3a0_2 {
};
struct C_6cf3a0_1 {
    char _0[0x48];
    C_6cf3a0_2 m48;
};
extern C_6cf3a0_1 data_1baddf0;
void C_6cf3a0::f_6cf3a0() {
    m40 = nullptr;
    m0 = &data_1baddf0;
    m8 = &data_1baddf0.m48;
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

}
// family 0x06c2b30 _ZN3per9at_6c2b308C_6c2b308f_6c2b30Ev
// family 0x06c71c0 _ZN3per9at_6c71c08C_6c71c08f_6c71c0Ev
// family 0x06c71d0 _ZN3per9at_6c71d08C_6c71d08f_6c71d0Ev
// family 0x06c71f0 _ZN3per9at_6c71f08C_6c71f08f_6c71f0Em
// family 0x06c73d0 _ZN3per9at_6c73d08C_6c73d08f_6c73d0Ev
// family 0x06c7d80 _ZN3per9at_6c7d808C_6c7d808f_6c7d80Ej
// family 0x06c7e40 _ZN3per9at_6c7e408C_6c7e408f_6c7e40Ev
// family 0x06c8420 _ZN3per9at_6c84208f_6c8420EPNS0_10C_6c8420_3Ej
// family 0x06c8560 _ZN3per9at_6c85608C_6c85608f_6c8560Ev
// family 0x06c86a0 _ZN3per9at_6c86a08C_6c86a08f_6c86a0Ev
// family 0x06c86c0 _ZN3per9at_6c86c08C_6c86c08f_6c86c0Ev
// family 0x06c8850 _ZN3per9at_6c88508C_6c88508f_6c8850Ev
// family 0x06c8a90 _ZN3per9at_6c8a908C_6c8a908f_6c8a90Ev
// family 0x06c8bf0 _ZN3per9at_6c8bf08C_6c8bf08f_6c8bf0Ev
// family 0x06c8cb0 _ZN3per9at_6c8cb08C_6c8cb08f_6c8cb0Eh
// family 0x06c8e10 _ZN3per9at_6c8e108f_6c8e10EPNS0_10C_6c8e10_0E
// family 0x06c8ea0 _ZN3per9at_6c8ea08C_6c8ea08f_6c8ea0Ev
// family 0x06c8fd0 _ZN3per9at_6c8fd08C_6c8fd08f_6c8fd0Ev
// family 0x06c9000 _ZN3per9at_6c90008C_6c90008f_6c9000Ev
// family 0x06c9130 _ZN3per9at_6c91308C_6c91308f_6c9130Ev
// family 0x06c9180 _ZN3per9at_6c91808C_6c91808f_6c9180Ev
// family 0x06cf3a0 _ZN3per9at_6cf3a08C_6cf3a08f_6cf3a0Ev
