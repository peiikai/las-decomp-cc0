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
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_c004f0 {
struct C_c004f0 {
    void sub_0c03130(unsigned);
    void f_c004f0();
    char _0[0x401];
    unsigned char m401;
};
void C_c004f0::f_c004f0() {
    if (m401 != 0) {
        sub_0c03130(1);
        return;
    }
}
}

namespace at_c00560 {
struct C_c00560 {
    void sub_0c03130(unsigned);
    void f_c00560();
    char _0[0x401];
    unsigned char m401;
};
void C_c00560::f_c00560() {
    sub_0c03130((m401 == 0 ? 0 : 2));
}
}

namespace at_c00580 {
struct C_c00580;
struct C_c00580_1;
struct C_c00580 {
    void sub_0c02490();
    void f_c00580();
    char _0[0x3f0];
    C_c00580_1* m3f0;
    char _3f8[0x8];
    unsigned char m400;
};
struct C_c00580_1 {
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
void C_c00580::f_c00580() {
    if (m400 == 3 || m3f0->v23(0) >> 0 & 1) {
        sub_0c02490();
        return;
    }
}
}

namespace at_c00e80 {
struct C_c00e80;
struct C_c00e80_1;
struct C_c00e80_2;
struct C_c00e80 {
    void sub_0943e90(void*, void*, void*);
    void f_c00e80(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_c00e80_1 {
    void* m0;
    unsigned long m8;
};
struct C_c00e80_2 {
    void* m0;
    void* m8;
};
extern char data_16c9e63;
extern char data_1c076d8;
void C_c00e80::f_c00e80(void* x1) {
    C_c00e80_1 fr10;
    C_c00e80_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c9e63;
    fr10.m8 = 11;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c076d8;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_c01950 {
struct C_c01950_7;
struct C_c01950;
struct C_c01950_1;
struct C_c01950_2;
struct C_c01950_3;
struct C_c01950_4;
struct C_c01950_5;
struct C_c01950_6;
struct C_c01950_7 {
};
struct C_c01950 {
    void sub_0c01ca0();
    void sub_0c02490();
    void f_c01950();
    char _0[0x250];
    C_c01950_1* m250;
    char _258[0x18];
    V4 m270;
    char _280[0x30];
    C_c01950_7 m2b0;
    char _2b1[0x12f];
    C_c01950_3* m3e0;
    char _3e8[0x8];
    void* m3f0;
    Owner* m3f8;
    char _400[0x1];
    unsigned char m401;
};
struct C_c01950_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
struct C_c01950_2 {
    void sub_0e3d4f0(void*);
    void sub_0e3de50(void*);
};
struct C_c01950_3 {
    char _0[0x158];
    C_c01950_2* m158;
    Owner* m160;
};
struct C_c01950_4 {
    void* m0;
    Owner* m8;
};
struct C_c01950_5 {
    unsigned char m0;
};
struct C_c01950_6 {
    V4 m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_c01950_5 data_1cb94b0;
extern C_c01950_6 data_1cb94c0;
void C_c01950::f_c01950() {
    V4 q1_1;
    C_c01950_1* x0_3;
    Owner* x20_1;
    C_c01950_2* x21_1;
    Owner* x22_1;
    C_c01950_3* x8_1;
    void* x8_802;
    C_c01950_4 fr0;
    sub_0c01ca0();
    x8_1 = m3e0;
    x21_1 = x8_1->m158;
    x20_1 = x8_1->m160;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x21_1) {
        x8_802 = m3f0;
        x22_1 = m3f8;
        fr0.m0 = x8_802;
        fr0.m8 = x22_1;
        if (x22_1) {
            x22_1->__add_shared();
        }
        {
        auto c01_ = [&]() INLINE {
            if (x20_1) {
                x20_1->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        {
        auto c10_ = [&]() INLINE {
            if (x22_1) {
                x22_1->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x21_1->sub_0e3d4f0(&fr0);
        c10.on = false;
        }
        if (x22_1) {
            x22_1->__release_shared();
        }
        x21_1->sub_0e3de50(&m2b0);
        c01.on = false;
        }
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cb94b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb94b0) != 0) {
        data_1cb94c0.m0 = vNeg(*(V4*)&nn::util::Vector3f::ConstantUnitZ);
        __cxa_guard_release(&data_1cb94b0);
    }
    q1_1 = m270;
    if (vGet(vDot(data_1cb94c0.m0, vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, q1_1)), 0) >= 0.8660253882408142f) {
        m401 = 1;
    }
    x0_3 = m250;
    if (!x0_3 || x0_3->m78 == 4 || x0_3->sub_0023490(nullptr) >> 0 & 1) {
        sub_0c02490();
    }
}
}

namespace at_c02490 {
struct C_c02490_1;
struct C_c02490;
struct C_c02490_2;
struct C_c02490_1 {
    void sub_0c00200(unsigned);
};
struct C_c02490 {
    void f_c02490();
    char _0[0x2b0];
    C_c02490_1 m2b0;
    char _2b1[0x12f];
    C_c02490_2* m3e0;
};
struct C_c02490_2 {
    void sub_0c024c0();
};
void C_c02490::f_c02490() {
    m2b0.sub_0c00200(2);
    m3e0->sub_0c024c0();
}
}

namespace at_c029e0 {
struct C_c029e0_2;
struct C_c029e0;
struct C_c029e0_1;
struct C_c029e0_2 {
};
struct C_c029e0 {
    void f_c029e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_c029e0_1* m28;
    void* m30;
    unsigned long m38;
    C_c029e0_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_c029e0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c07b68;
void C_c029e0::f_c029e0() {
    m0 = &data_1c07b68;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1c07b68 + 88);
    m8 = &data_1b59608;
    m18 = &m8;
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
    m38 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m28->sub_00b0b60();
        m8 = &data_1b59650;
        m10 = &data_1b59698;
        m18 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m40);
    cw.on = false;
    m8 = &data_1b596b0;
    m60 = 0;
}
}

namespace at_c02be0 {
struct C_c02be0;
struct C_c02be0_3;
struct C_c02be0_1;
struct C_c02be0_2;
struct C_c02be0 {
    void f_c02be0();
    C_c02be0_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_c02be0_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_c02be0_3 {
};
struct C_c02be0_1 {
    char _0[0x58];
    C_c02be0_3 m58;
};
struct C_c02be0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_c02be0_1 data_1c07b68;
void C_c02be0::f_c02be0() {
    m68 = &data_1c07b68.m58;
    m0 = &data_1c07b68;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_c03d80 {
struct C_c03d80;
struct C_c03d80_1;
struct C_c03d80_2;
struct C_c03d80 {
    C_c03d80_1 f_c03d80();
    char _0[0x8];
    C_c03d80_2* m8;
};
struct C_c03d80_1 {
    C_c03d80_1() {}
    C_c03d80_1(const C_c03d80_1&);
    void* m0;
};
struct C_c03d80_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_c03d80_1 C_c03d80::f_c03d80() {
    C_c03d80_1 result;
    C_c03d80_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v16();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_c05670 {
struct C_c05670;
struct C_c05670_1;
struct C_c05670_2;
struct C_c05670 {
    void sub_0943e90(void*, void*, void*);
    void f_c05670(void* x1);
    void* m0;
};
struct C_c05670_1 {
    void* m0;
    unsigned long m8;
};
struct C_c05670_2 {
    void* m0;
    void* m8;
};
extern char data_16e1931;
extern char data_1c07f28;
void C_c05670::f_c05670(void* x1) {
    C_c05670_1 fr10;
    C_c05670_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e1931;
    fr10.m8 = 11;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c07f28;
}
}

namespace at_c0a930 {
struct C_c0a930;
struct C_c0a930_1;
struct C_c0a930_2;
struct C_c0a930_3;
struct C_c0a930_4;
struct C_c0a930 {
    void sub_0c0a990(void*, V4);
    void f_c0a930(C_c0a930_3* x1, C_c0a930_4* x2);
};
struct C_c0a930_1 {
    V4 sub_109fba0(void*);
    void* m0;
};
struct C_c0a930_2 {
    void* m0;
    unsigned long m8;
};
struct C_c0a930_3 {
    void* m0;
};
struct C_c0a930_4 {
    void* m0;
};
extern char data_16cb862;
void C_c0a930::f_c0a930(C_c0a930_3* x1, C_c0a930_4* x2) {
    V4 q0_1;
    C_c0a930_1 fr18;
    C_c0a930_2 fr8;
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16cb862;
    fr8.m8 = 5;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    q0_1 = fr18.sub_109fba0(&fr8);
    cw.on = false;
    sub_0c0a990(x1->m0, q0_1);
}
}

namespace at_c0b970 {
struct C_c0b970;
struct C_c0b970_1;
struct C_c0b970 {
    void f_c0b970();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
};
struct C_c0b970_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
};
extern char data_1c08a98;
void C_c0b970::f_c0b970() {
    C_c0b970_1* x0_2 = (C_c0b970_1*)::operator new(48);
    x0_2->m0 = &data_1c08a98;
    x0_2->m10 = m10;
    Owner* x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m28 = m28;
    x0_2->m20 = m20;
}
}

namespace at_c0b9e0 {
struct C_c0b9e0;
struct C_c0b9e0_1;
struct C_c0b9e0 {
    void f_c0b9e0(C_c0b9e0_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
};
struct C_c0b9e0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
};
extern char data_1c08a98;
void C_c0b9e0::f_c0b9e0(C_c0b9e0_1* x1) {
    x1->m0 = &data_1c08a98;
    x1->m10 = m10;
    Owner* x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m28 = m28;
    x1->m20 = m20;
}
}

namespace at_c0bb00 {
struct C_c0bb00_3;
struct C_c0bb00;
struct C_c0bb00_1;
struct C_c0bb00_2;
struct C_c0bb00_4;
struct C_c0bb00_3 {
};
struct C_c0bb00 {
    void f_c0bb00();
    void* m0;
    void* m8;
    C_c0bb00_3 m10;
};
struct C_c0bb00_1 {
    void sub_0fb6e00(void*);
};
struct C_c0bb00_2 {
    void sub_0c0b2a0(void*);
    C_c0bb00_4* m0;
    Owner* m8;
};
struct C_c0bb00_4 {
    char _0[0x80];
    C_c0bb00_1* m80;
};
void C_c0bb00::f_c0bb00() {
    C_c0bb00_1* x0_2;
    Owner* x19_2;
    void* x20_1;
    void* x8_1;
    C_c0bb00_2 fr0;
    x8_1 = m0;
    x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        fr0.sub_0c0b2a0(m0);
        x0_2 = fr0.m0->m80;
        if (x0_2) {
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_2e = fr0.m8;
                if (x20_2e) {
                    x20_2e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_2->sub_0fb6e00(&m10);
            c4.on = false;
            }
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_c0bdb0 {
struct C_c0bdb0;
struct C_c0bdb0_1;
struct C_c0bdb0 {
    void f_c0bdb0();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    void* m38;
    unsigned m40;
};
struct C_c0bdb0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    void* m38;
    unsigned m40;
};
extern char data_1c08a50;
void C_c0bdb0::f_c0bdb0() {
    C_c0bdb0_1* x0_2 = (C_c0bdb0_1*)::operator new(80);
    x0_2->m0 = &data_1c08a50;
    x0_2->m10 = m10;
    Owner* x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    Owner* x8_7 = m28;
    x0_2->m28 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    unsigned x8_9 = m40;
    x0_2->m38 = m38;
    void* x9_6 = m30;
    x0_2->m40 = x8_9;
    x0_2->m30 = x9_6;
}
}

namespace at_c0be50 {
struct C_c0be50;
struct C_c0be50_1;
struct C_c0be50 {
    void f_c0be50(C_c0be50_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    void* m38;
    unsigned m40;
};
struct C_c0be50_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    void* m38;
    unsigned m40;
};
extern char data_1c08a50;
void C_c0be50::f_c0be50(C_c0be50_1* x1) {
    x1->m0 = &data_1c08a50;
    x1->m10 = m10;
    Owner* x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    Owner* x8_7 = m28;
    x1->m28 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    unsigned x8_9 = m40;
    x1->m38 = m38;
    void* x9_6 = m30;
    x1->m40 = x8_9;
    x1->m30 = x9_6;
}
}

namespace at_c0c5b0 {
struct C_c0c5b0;
struct C_c0c5b0_1;
struct C_c0c5b0 {
    void f_c0c5b0();
    char _0[0xd8];
    C_c0c5b0_1* md8;
    Owner* me0;
};
struct C_c0c5b0_1 {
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
    virtual void v19(void*, unsigned);
};
extern char data_16ea48a;
void C_c0c5b0::f_c0c5b0() {
    Owner* x19_1;
    C_c0c5b0_1* x20_1;
    bool x21_1;
    x20_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        cw.on = true;
        x20_1->v19(&data_16ea48a, 1);
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_c0cf80 {
struct C_c0cf80 {
    void sub_001bdb0(void*);
    void f_c0cf80(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0xf0];
    void* m3e8;
    unsigned char m3f0;
    char _3f1[0x7];
    void* m3f8;
    void* m400;
    void* m408;
    void* m410;
    void* m418;
    unsigned long m420;
    void* m428;
    void* m430;
    void* m438;
    void* m440;
    void* m448;
    void* m450;
    void* m458;
    void* m460;
    void* m468;
    void* m470;
    void* m478;
    void* m480;
    void* m488;
    void* m490;
    void* m498;
    void* m4a0;
    void* m4a8;
    void* m4b0;
    void* m4b8;
    unsigned m4c0;
    char _4c4[0x4];
    void* m4c8;
    void* m4d0;
    unsigned char m4d8;
};
extern char data_1b55ee0;
extern char data_1c08ba8;
extern char data_1c08ce0;
void C_c0cf80::f_c0cf80(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c08ba8;
    m2b0 = &data_1c08ce0;
    m3e8 = &data_1b55ee0;
    m420 = 0xffff0000bf800000ul;
    unsigned x8_9 = ma4;
    m2bc = 65280;
    m2be = 255;
    m2b8 = 0;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m3f0 = 0;
    m418 = nullptr;
    m410 = nullptr;
    m408 = nullptr;
    m400 = nullptr;
    m3f8 = nullptr;
    m4c0 = 0;
    m4b8 = nullptr;
    m4b0 = nullptr;
    m4a8 = nullptr;
    m4a0 = nullptr;
    m498 = nullptr;
    m490 = nullptr;
    m488 = nullptr;
    m480 = nullptr;
    m478 = nullptr;
    m470 = nullptr;
    m468 = nullptr;
    m460 = nullptr;
    m458 = nullptr;
    m450 = nullptr;
    m448 = nullptr;
    m440 = nullptr;
    m438 = nullptr;
    m430 = nullptr;
    m428 = nullptr;
    m4d8 = 0;
    m4d0 = nullptr;
    m4c8 = nullptr;
    ma4 = x8_9 | 4097;
}
}

namespace at_c0d920 {
struct C_c0d920_0 {
    char _0[0x428];
    void* m428;
    Owner* m430;
    void* m438;
    Owner* m440;
    void* m448;
    Owner* m450;
    void* m458;
    Owner* m460;
    void* m468;
    Owner* m470;
    void* m478;
    Owner* m480;
    void* m488;
    Owner* m490;
    void* m498;
    Owner* m4a0;
    char _4a8[0x20];
    void* m4c8;
    Owner* m4d0;
};
void sub_001de40(void*);
void f_c0d920(C_c0d920_0* x0) {
    Owner* x20_1 = x0->m4d0;
    x0->m4c8 = nullptr;
    x0->m4d0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x0->m450;
    x0->m448 = nullptr;
    x0->m450 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x0->m460;
    x0->m458 = nullptr;
    x0->m460 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x0->m470;
    x0->m468 = nullptr;
    x0->m470 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = x0->m480;
    x0->m478 = nullptr;
    x0->m480 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = x0->m490;
    x0->m488 = nullptr;
    x0->m490 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = x0->m4a0;
    x0->m498 = nullptr;
    x0->m4a0 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = x0->m440;
    x0->m438 = nullptr;
    x0->m440 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = x0->m430;
    x0->m428 = nullptr;
    x0->m430 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    sub_001de40(x0);
}
}

namespace at_c0dca0 {
struct C_c0dca0_0;
struct C_c0dca0_2;
struct C_c0dca0_1;
struct C_c0dca0_0 {
    char _0[0x28];
    unsigned char m28;
};
struct C_c0dca0_2 {
};
struct C_c0dca0_1 {
    char _0[0x4a8];
    void* m4a8;
    Owner* m4b0;
    C_c0dca0_2 m4b8;
};
void sub_0078170(void*);
C_c0dca0_0* sub_00797b0(void*, void*);
LOCAL void f_c0dca0(C_c0dca0_1* x0) {
    Owner* x19_1;
    void* x21_1;
    Owner* x0_1 = x0->m4b0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m4a8;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        C_c0dca0_0* x0_4 = sub_00797b0(x21_1, &x0->m4b8);
        if (x0_4) {
            x0_4->m28 = 0;
        }
    }
    sub_0078170(x19_1);
}
}

namespace at_c0e260 {
struct C_c0e260 {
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
    void f_c0e260();
    char _8[0x4d0];
    unsigned char m4d8;
};
void C_c0e260::f_c0e260() {
    if (m4d8 != 0) {
        v25();
        m4d8 = 0;
    }
}
}

namespace at_c0ece0 {
struct C_c0ece0;
struct C_c0ece0_1;
struct C_c0ece0_2;
struct C_c0ece0 {
    void f_c0ece0();
    char _0[0x420];
    unsigned long m420;
    char _428[0x10];
    C_c0ece0_1* m438;
    char _440[0x8];
    void* m448;
    Owner* m450;
};
struct C_c0ece0_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21(unsigned);
};
struct C_c0ece0_2 {
    void* m0;
    Owner* m8;
};
void C_c0ece0::f_c0ece0() {
    C_c0ece0_1* x0_1;
    Owner* x20_1;
    Owner* x8_5;
    C_c0ece0_2 fr0;
    m420 = 0x1e00003d088889ul;
    x0_1 = m438;
    fr0.m0 = m448;
    x8_5 = m450;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m438->v21(0);
}
}

namespace at_c0edf0 {
struct C_c0edf0_3;
struct C_c0edf0;
struct C_c0edf0_1;
struct C_c0edf0_2;
struct C_c0edf0_3 {
    void sub_0c0e2b0(unsigned);
};
struct C_c0edf0 {
    void f_c0edf0();
    char _0[0x2b0];
    C_c0edf0_3 m2b0;
    char _2b1[0x173];
    short m424;
    short m426;
    char _428[0x10];
    C_c0edf0_1* m438;
    char _440[0x18];
    void* m458;
    Owner* m460;
};
struct C_c0edf0_1 {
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
    virtual void v19();
    virtual unsigned v20();
    virtual void v21(unsigned);
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_c0edf0_2 {
    void* m0;
    Owner* m8;
};
void C_c0edf0::f_c0edf0() {
    C_c0edf0_1* x0_5;
    Owner* x20_1;
    unsigned x8_1;
    Owner* x8_7;
    C_c0edf0_2 fr0;
    x8_1 = (unsigned)m424;
    if ((int)x8_1 < (int)m426) {
        m424 = x8_1 + 1;
    }
    if (!(m438->v20() >> 0 & 1) && m438->v23(0) >> 0 & 1) {
        x0_5 = m438;
        fr0.m0 = m458;
        x8_7 = m460;
        fr0.m8 = x8_7;
        if (x8_7) {
            x8_7->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        m438->v21(1);
    }
    if ((int)m424 >= (int)m426) {
        m2b0.sub_0c0e2b0(2);
    }
}
}

namespace at_c0ef50 {
struct C_c0ef50;
struct C_c0ef50_1;
struct C_c0ef50_2;
struct C_c0ef50 {
    void f_c0ef50();
    char _0[0x438];
    C_c0ef50_1* m438;
    char _440[0x28];
    void* m468;
    Owner* m470;
};
struct C_c0ef50_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21(unsigned);
};
struct C_c0ef50_2 {
    void* m0;
    Owner* m8;
};
void C_c0ef50::f_c0ef50() {
    C_c0ef50_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_c0ef50_2 fr0;
    x0_1 = m438;
    fr0.m0 = m468;
    x8_2 = m470;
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
    m438->v21(0);
}
}

namespace at_c0f050 {
struct C_c0f050_1;
struct C_c0f050;
struct C_c0f050_2;
struct C_c0f050_1 {
    void sub_0c0e2b0(unsigned);
};
struct C_c0f050 {
    void f_c0f050();
    char _0[0x2b0];
    C_c0f050_1 m2b0;
    char _2b1[0x187];
    C_c0f050_2* m438;
};
struct C_c0f050_2 {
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
void C_c0f050::f_c0f050() {
    if (m438->v23(0) >> 0 & 1) {
        m2b0.sub_0c0e2b0(3);
        return;
    }
}
}

namespace at_c0f0a0 {
struct C_c0f0a0_5;
struct C_c0f0a0;
struct C_c0f0a0_1;
struct C_c0f0a0_2;
struct C_c0f0a0_3;
struct C_c0f0a0_4;
struct C_c0f0a0_5 {
};
struct C_c0f0a0 {
    void f_c0f0a0();
    char _0[0x438];
    C_c0f0a0_1* m438;
    char _440[0x38];
    void* m478;
    Owner* m480;
    char _488[0x20];
    C_c0f0a0_3* m4a8;
    Owner* m4b0;
    C_c0f0a0_5 m4b8;
};
struct C_c0f0a0_1 {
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
struct C_c0f0a0_2 {
    void sub_0078170();
};
struct C_c0f0a0_3 {
    void sub_007dc80(void*, unsigned);
};
struct C_c0f0a0_4 {
    void* m0;
    Owner* m8;
};
void C_c0f0a0::f_c0f0a0() {
    C_c0f0a0_1* x0_1;
    Owner* x0_2;
    Owner* x20_1;
    C_c0f0a0_2* x20_2;
    C_c0f0a0_3* x21_1;
    Owner* x8_2;
    C_c0f0a0_4 fr0;
    x0_1 = m438;
    fr0.m0 = m478;
    x8_2 = m480;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m4b0;
    if (!x0_2) {
        x20_2 = nullptr;
    } else {
        x20_2 = (C_c0f0a0_2*)x0_2->lock();
    }
    if (!x20_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m4a8;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_2))) {
        x21_1->sub_007dc80(&m4b8, 0);
    }
    x20_2->sub_0078170();
}
}

namespace at_c0f460 {
struct C_c0f460_1;
struct C_c0f460;
struct C_c0f460_2;
struct C_c0f460_1 {
    void sub_0c0e2b0(unsigned);
};
struct C_c0f460 {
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
    void f_c0f460();
    char _8[0x38];
    unsigned m40;
    char _44[0x26c];
    C_c0f460_1 m2b0;
    char _2b1[0x187];
    C_c0f460_2* m438;
};
struct C_c0f460_2 {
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
void C_c0f460::f_c0f460() {
    if (m438->v23(0) >> 0 & 1) {
        m2b0.sub_0c0e2b0(0);
        bool x8_3 = isActive((const void*)this);
        m40 = m40 & 0xfffffffe;
        if (x8_3 != isActive((const void*)this)) {
            [&]() INLINE noexcept { v10(); }();
        }
    }
}
}

namespace at_c0f570 {
struct C_c0f570_1;
struct C_c0f570;
struct C_c0f570_1 {
    void sub_0c0e2b0(unsigned) noexcept;
};
struct C_c0f570 {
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
    void f_c0f570() noexcept;
    char _8[0x38];
    unsigned m40;
    char _44[0x26c];
    C_c0f570_1 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
void C_c0f570::f_c0f570() noexcept {
    if (m2bd != 0) {
        return;
    }
    bool x8_2 = isActive((const void*)this);
    m40 = m40 | 1;
    if (x8_2 != isActive((const void*)this)) {
        v10();
    }
    m2b0.sub_0c0e2b0(1);
}
}

}
// family 0x0c004f0 _ZN3per9at_c004f08C_c004f08f_c004f0Ev
// family 0x0c00560 _ZN3per9at_c005608C_c005608f_c00560Ev
// family 0x0c00580 _ZN3per9at_c005808C_c005808f_c00580Ev
// family 0x0c00e80 _ZN3per9at_c00e808C_c00e808f_c00e80EPv
// family 0x0c01950 _ZN3per9at_c019508C_c019508f_c01950Ev
// family 0x0c02490 _ZN3per9at_c024908C_c024908f_c02490Ev
// family 0x0c029e0 _ZN3per9at_c029e08C_c029e08f_c029e0Ev
// family 0x0c02be0 _ZN3per9at_c02be08C_c02be08f_c02be0Ev
// family 0x0c03d80 _ZN3per9at_c03d808C_c03d808f_c03d80Ev
// family 0x0c05670 _ZN3per9at_c056708C_c056708f_c05670EPv
// family 0x0c0a930 _ZN3per9at_c0a9308C_c0a9308f_c0a930EPNS0_10C_c0a930_3EPNS0_10C_c0a930_4E
// family 0x0c0b970 _ZN3per9at_c0b9708C_c0b9708f_c0b970Ev
// family 0x0c0b9e0 _ZN3per9at_c0b9e08C_c0b9e08f_c0b9e0EPNS0_10C_c0b9e0_1E
// family 0x0c0bb00 _ZN3per9at_c0bb008C_c0bb008f_c0bb00Ev
// family 0x0c0bdb0 _ZN3per9at_c0bdb08C_c0bdb08f_c0bdb0Ev
// family 0x0c0be50 _ZN3per9at_c0be508C_c0be508f_c0be50EPNS0_10C_c0be50_1E
// family 0x0c0c5b0 _ZN3per9at_c0c5b08C_c0c5b08f_c0c5b0Ev
// family 0x0c0cf80 _ZN3per9at_c0cf808C_c0cf808f_c0cf80EPv
// family 0x0c0d920 _ZN3per9at_c0d9208f_c0d920EPNS0_10C_c0d920_0E
// family 0x0c0dca0 _ZN3per9at_c0dca08f_c0dca0EPNS0_10C_c0dca0_1E
// family 0x0c0e260 _ZN3per9at_c0e2608C_c0e2608f_c0e260Ev
// family 0x0c0ece0 _ZN3per9at_c0ece08C_c0ece08f_c0ece0Ev
// family 0x0c0edf0 _ZN3per9at_c0edf08C_c0edf08f_c0edf0Ev
// family 0x0c0ef50 _ZN3per9at_c0ef508C_c0ef508f_c0ef50Ev
// family 0x0c0f050 _ZN3per9at_c0f0508C_c0f0508f_c0f050Ev
// family 0x0c0f0a0 _ZN3per9at_c0f0a08C_c0f0a08f_c0f0a0Ev
// family 0x0c0f460 _ZN3per9at_c0f4608C_c0f4608f_c0f460Ev
// family 0x0c0f570 _ZN3per9at_c0f5708C_c0f5708f_c0f570Ev
