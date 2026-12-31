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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_a70360 {
struct C_a70360_3;
struct C_a70360_2;
struct C_a70360;
struct C_a70360_1;
struct C_a70360_3 {
    void sub_0a703c0(unsigned);
};
struct C_a70360_2 {
};
struct C_a70360 {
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
    void f_a70360();
    char _8[0x78];
    C_a70360_1* m80;
    char _88[0x1a];
    unsigned char ma2;
    char _a3[0x1bd];
    C_a70360_2 m260;
    char _261[0x4f];
    C_a70360_3 m2b0;
};
struct C_a70360_1 {
    void sub_0fb6e00(void*);
};
void C_a70360::f_a70360() {
    m2b0.sub_0a703c0(0);
    C_a70360_1* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb6e00(&m260);
    }
    if (!(ma2 >> 4 & 1)) {
        return;
    }
    v19();
}
}

namespace at_a70c90 {
struct C_a70c90;
struct C_a70c90_1;
struct C_a70c90_2;
struct C_a70c90_3;
struct C_a70c90_4;
struct C_a70c90 {
    void f_a70c90();
    char _0[0x460];
    C_a70c90_1* m460;
    unsigned m468;
    char _46c[0x4];
    C_a70c90_3* m470;
    unsigned m478;
};
struct C_a70c90_1 {
    char _0[0x8];
    C_a70c90_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a70c90_2 {
    void sub_10e98c0(unsigned);
};
struct C_a70c90_3 {
    char _0[0x8];
    C_a70c90_4* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_a70c90_4 {
    void sub_10e98c0(unsigned);
};
void C_a70c90::f_a70c90() {
    C_a70c90_1* x8_1 = m460;
    if (x8_1 && m468 == x8_1->m130) {
        x8_1->m58 = 8;
        C_a70c90_1* x8_2 = m460;
        C_a70c90_2* x0_1 = x8_2->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_2->m58);
        }
    }
    C_a70c90_3* x8_3 = m470;
    if (!x8_3 || m478 != x8_3->m130) {
        return;
    }
    x8_3->m58 = 8;
    C_a70c90_3* x8_4 = m470;
    C_a70c90_4* x0_2 = x8_4->m8;
    if (x0_2) {
        x0_2->sub_10e98c0(x8_4->m58);
        return;
    }
}
}

namespace at_a70d80 {
struct C_a70d80 {
    void sub_0a76850();
    void f_a70d80();
    char _0[0x420];
    Wide m420;
    unsigned char m430;
};
void C_a70d80::f_a70d80() {
    put16(m420, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m430 = 0;
    sub_0a76850();
}
}

namespace at_a70db0 {
struct C_a70db0 {
    void f_a70db0();
    char _0[0x420];
    Wide m420;
    unsigned char m430;
};
void C_a70db0::f_a70db0() {
    put16(m420, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m430 = 0;
}
}

namespace at_a70dd0 {
struct C_a70dd0_1;
struct C_a70dd0_2;
struct C_a70dd0;
struct C_a70dd0_1 {
};
struct C_a70dd0_2 {
};
struct C_a70dd0 {
    unsigned sub_0a766b0(void*, void*, V4, float);
    void f_a70dd0();
    char _0[0x260];
    C_a70dd0_1 m260;
    char _261[0x18f];
    V4 m3f0;
    char _400[0x10];
    C_a70dd0_2 m410;
    char _411[0x1f];
    unsigned char m430;
};
void C_a70dd0::f_a70dd0() {
    m430 = sub_0a766b0(&m260, &m410, m3f0, 0.27000001072883606f) & 1;
}
}

namespace at_a70e30 {
struct C_a70e30_2;
struct C_a70e30_1;
struct C_a70e30;
struct C_a70e30_2 {
};
struct C_a70e30_1 {
};
struct C_a70e30 {
    unsigned sub_0a766b0(void*, void*, V4, float);
    void f_a70e30();
    char _0[0x260];
    C_a70e30_1 m260;
    char _261[0x18f];
    V4 m3f0;
    char _400[0x10];
    C_a70e30_2 m410;
    char _411[0x1f];
    unsigned char m430;
};
void C_a70e30::f_a70e30() {
    auto v_1_ = m3f0;
    m430 = sub_0a766b0(&m410, &m260, vNeg(v_1_), 0.30000001192092896f) & 1;
}
}

namespace at_a71b40 {
struct C_a71b40 {
    void sub_0946ae0();
    void f_a71b40();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
};
void C_a71b40::f_a71b40() {
    Owner* x20_1 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0946ae0();
}
}

namespace at_a72480 {
struct C_a72480;
struct C_a72480_1;
struct C_a72480_2;
struct C_a72480_3;
struct C_a72480 {
    void sub_0957d80();
    void f_a72480();
};
struct C_a72480_1 {
    void sub_0a724e0(void*);
    C_a72480_2* m0;
    C_a72480_3* m8;
};
struct C_a72480_2 {
    void sub_0a725f0();
};
struct C_a72480_3 {
    void sub_0a6f0a0() noexcept;
};
void C_a72480::f_a72480() {
    C_a72480_1 fr0;
    sub_0957d80();
    fr0.sub_0a724e0(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_0a6f0a0();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.m0->sub_0a725f0();
    c3.on = false;
    }
    fr0.m8->sub_0a6f0a0();
}
}

namespace at_a732b0 {
struct C_a732b0_0;
struct C_a732b0_1;
struct C_a732b0_0 {
    char _0[0x3e0];
    void* m3e0;
};
struct C_a732b0_1 {
    C_a732b0_0* m0;
    Owner* m8;
};
void sub_0131560(void*, void*, void*);
void sub_0a6f0a0(void*) noexcept;
LOCAL void f_a732b0(C_a732b0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_a732b0_0* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0a6f0a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0131560(x22_2->m3e0, x1, x2);
        cw.on = false;
    }
    sub_0a6f0a0(x19_1);
}
}

namespace at_a75a70 {
struct C_a75a70_0 {
    void* m0;
    Owner* m8;
};
void sub_0a6f0a0(void*) noexcept;
void sub_0a75b60(void*, void*, unsigned);
LOCAL void f_a75a70(C_a75a70_0* x0, void* x1, unsigned p2) {
    Owner* x0_1;
    Owner* x19_1;
    void* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0a6f0a0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0a75b60(x22_2, x1, p2 & 1);
        cw.on = false;
    }
    sub_0a6f0a0(x19_1);
}
}

namespace at_a761c0 {
struct Own;
struct C_a761c0;
struct C_a761c0_1;
struct C_a761c0_2;
struct C_a761c0 {
    void f_a761c0(C_a761c0_2* x1);
    C_a761c0_1* m0;
    void* m8;
};
struct C_a761c0_1 {
    char _0[0x180];
    V4 m180;
};
struct C_a761c0_2 {
    V4 m0;
};
void C_a761c0::f_a761c0(C_a761c0_2* x1) {
    C_a761c0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        C_a761c0_1* x8_4 = m0;
        V4 q0_1 = x8_4->m180;
        V4 q1_1 = x1->m0;
        x8_4->m180 = vAdd(q0_1, q1_1);
    }
}
}

namespace at_a76850 {
struct C_a76850;
struct C_a76850_1;
struct C_a76850_2;
struct C_a76850_3;
struct C_a76850_4;
struct C_a76850 {
    void f_a76850();
    char _0[0x3c0];
    C_a76850_3* m3c0;
};
struct C_a76850_1 {
    void* m0;
    unsigned long m8;
};
struct C_a76850_2 {
    void* m0;
    unsigned long m8;
};
struct C_a76850_3 {
    char _0[0x58];
    C_a76850_4* m58;
};
struct C_a76850_4 {
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_a76850::f_a76850() {
    C_a76850_1 fr10;
    C_a76850_2 fr0;
    C_a76850_3* x8_1 = m3c0;
    fr10.m0 = &data_16d45e3;
    fr10.m8 = 4;
    C_a76850_4* x0_1 = x8_1->m58;
    if (x0_1 && x0_1->sub_10d5400(&data_16dc7b9, &fr10) >> 0 & 1) {
        C_a76850_3* x8_2 = m3c0;
        fr0.m0 = &data_16d45e3;
        fr0.m8 = 4;
        C_a76850_4* x0_3 = x8_2->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
        }
    }
}
}

namespace at_a768e0 {
struct C_a768e0;
struct C_a768e0_1;
struct C_a768e0_2;
struct C_a768e0_3;
struct C_a768e0_4;
struct C_a768e0 {
    void f_a768e0();
    char _0[0x3c0];
    C_a768e0_3* m3c0;
};
struct C_a768e0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a768e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a768e0_3 {
    char _0[0x58];
    C_a768e0_4* m58;
};
struct C_a768e0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16d45e3;
extern char data_16dc7b9;
void C_a768e0::f_a768e0() {
    C_a768e0_1 fr10;
    C_a768e0_2 fr0;
    C_a768e0_3* x8_1 = m3c0;
    fr10.m0 = &data_16d45e3;
    fr10.m8 = 4;
    C_a768e0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        if (!(x0_1->sub_10d5400(&data_16dc7b9, &fr10) >> 0 & 1)) {
            C_a768e0_3* x20_2 = m3c0;
            C_a768e0_4* x0_3 = x20_2->m58;
            fr0.m0 = &data_16d45e3;
            fr0.m8 = 4;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
                C_a768e0_4* x0_4 = x20_2->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_4->sub_10d4410(&fr10, &fr0);
            }
        }
    } else {
        fr0.m0 = &data_16d45e3;
        fr0.m8 = 4;
    }
}
}

namespace at_a77610 {
struct C_a77610 {
    void sub_001de40();
    void f_a77610();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
};
void C_a77610::f_a77610() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_001de40();
}
}

namespace at_a77f00 {
struct C_a77f00;
struct C_a77f00_3;
struct C_a77f00_1;
struct C_a77f00_2;
struct C_a77f00_4;
struct C_a77f00_5;
struct C_a77f00_6;
struct C_a77f00 {
    C_a77f00_4 f_a77f00() noexcept;
    char _0[0x8];
    C_a77f00_2* m8;
};
struct C_a77f00_3 {
    Wide m0;
};
struct C_a77f00_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_a77f00_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a77f00_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_a77f00_1* m80;
    char _88[0x248];
    V4 m2d0;
    unsigned char m2e0;
};
struct C_a77f00_4 {
    C_a77f00_4() {}
    C_a77f00_4(const C_a77f00_4&);
    void* m0;
};
struct C_a77f00_5 {
    Wide m0;
};
struct C_a77f00_6 {
    float m0;
};
extern C_a77f00_3 data_1cc6e10;
extern C_a77f00_6 data_1cc6e88;
C_a77f00_4 C_a77f00::f_a77f00() noexcept {
    V4 q0_3;
    V4 q2_1;
    C_a77f00_1* x0_1;
    C_a77f00_1* x20_1;
    C_a77f00_2* x21_1;
    C_a77f00_3* x8_6;
    C_a77f00_4 result;
    C_a77f00_5 fr10;
    x21_1 = m8;
    if ((x21_1->m40 & 1073742103) == 279 && x21_1->m2e0 == 0) {
        q2_1 = vOne(data_1cc6e88.m0);
        q0_3 = vAdd(x21_1->m2d0, vMul(vMake(0.0f, -9.800000190734863f, 0.0f, 0.0f), vFour(q2_1, 0)));
        x21_1->m2d0 = q0_3;
        x20_1 = x21_1->m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
                q0_3 = x21_1->m2d0;
                q2_1 = q2_1;
            }
            x0_1 = x21_1->m80;
            x8_6 = &x20_1->mb0;
        } else {
            x0_1 = nullptr;
            x8_6 = &data_1cc6e10;
        }
        put16(fr10.m0, x8_6->m0);
        *(V4*)&fr10.m0 = vAdd(vMul(vFour(q2_1, 0), q0_3), *(V4*)&fr10.m0);
        if (x0_1) {
            x0_1->sub_0fb6e00(&fr10);
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_a79560 {
struct C_a79560;
struct C_a79560_1;
struct C_a79560_2;
struct C_a79560_3;
struct C_a79560_4;
struct C_a79560 {
    unsigned sub_0cc4340(void*);
    unsigned f_a79560(C_a79560_2* x1);
    char _0[0x318];
    unsigned char m318;
};
struct C_a79560_1 {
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
    virtual bool v13(void*);
    char _8[0x38];
    unsigned m40;
};
struct C_a79560_2 {
    char _0[0x10];
    C_a79560_1* m10;
    Owner* m18;
};
struct C_a79560_3 {
    unsigned char m0;
};
struct C_a79560_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b518a8;
extern C_a79560_3 data_1cab518;
extern __attribute__((aligned(8))) C_a79560_4 data_1cab520;
unsigned C_a79560::f_a79560(C_a79560_2* x1) {
    Owner* x0_2;
    Owner* x0_3;
    bool x0_5;
    unsigned x0_6;
    C_a79560_1* x21_2;
    unsigned long x21_3;
    m318 = 0;
    x0_6 = 0;
    if (sub_0cc4340(x1) >> 0 & 1) {
        x0_2 = x1->m18;
        if (x0_2) {
            x0_3 = x0_2->lock();
        } else {
            x0_3 = nullptr;
        }
        if (!x0_3) {
            x21_2 = nullptr;
        } else {
            x21_2 = x1->m10;
        }
        if (x21_2) {
            if (!((unsigned long)__atomic_load_n(&data_1cab518.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab518) != 0) {
                data_1cab520.m0 = &data_1b518a8;
                __cxa_guard_release(&data_1cab518);
            }
            auto cw_ = [&]() INLINE {
                x0_3->__release_shared();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_5 = x21_2->v13(&data_1cab520);
            cw.on = false;
            if (x0_5) {
                x0_3->__add_shared();
                x0_3->__add_shared();
                x21_3 = x21_2->m40;
                x0_3->__release_shared();
                if (!(x21_3 >> 30 & 1)) {
La79614:;
                    m318 = 1;
                }
                if (x0_3) {
                    x0_3->__release_shared();
                }
            }
        }
        if (x0_3) {
            x0_3->__release_shared();
        }
        x0_6 = 1;
    }
    return x0_6;
}
}

namespace at_a7c780 {
struct C_a7c780_7;
struct C_a7c780_6;
struct C_a7c780;
struct C_a7c780_4;
struct C_a7c780_1;
struct C_a7c780_2;
struct C_a7c780_3;
struct C_a7c780_5;
struct C_a7c780_7 {
    void sub_0a7ca40(unsigned);
};
struct C_a7c780_6 {
};
struct C_a7c780 {
    void f_a7c780();
    char _0[0x80];
    C_a7c780_1* m80;
    char _88[0x1d8];
    C_a7c780_6 m260;
    char _261[0x4f];
    C_a7c780_7 m2b0;
    char _2b1[0x12f];
    C_a7c780_3* m3e0;
    char _3e8[0x18];
    C_a7c780_2* m400;
    char _408[0x8];
    void* m410;
    Owner* m418;
    char _420[0x10];
    unsigned m430;
    unsigned m434;
    unsigned char m438;
    char _439[0x2f];
    unsigned char m468;
};
struct C_a7c780_4 {
    char _0[0x10];
    V4 m10;
};
struct C_a7c780_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*);
    char _0[0xb0];
    C_a7c780_4 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_a7c780_2 {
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
    virtual void v18(void*, float);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
};
struct C_a7c780_3 {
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
struct C_a7c780_5 {
    void* m0;
    Owner* m8;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_a7c780_4 data_1cc6e10;
void C_a7c780::f_a7c780() {
    V4 q0_12;
    C_a7c780_1* x0_1;
    C_a7c780_2* x0_2;
    C_a7c780_2* x0_3;
    C_a7c780_3* x0_4;
    C_a7c780_1* x20_1;
    Owner* x20_2;
    Owner* x8_17;
    C_a7c780_4* x8_3;
    C_a7c780_5 fr0;
    x0_1 = m80;
    if (!x0_1) {
        goto La7c9e0;
    }
n1:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    m434 = 0;
    m438 = 1;
    if (!x20_1) {
        goto La7c9ec;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto La7c9a0;
    }
La7c7c0:;
    x8_3 = &x20_1->mb0;
La7c7c4:;
    q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_3->m10);
    m430 = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x0_2 = m400;
    fr0.m0 = m410;
    x8_17 = m418;
    fr0.m8 = x8_17;
    if (x8_17) {
        goto La7c988;
    }
La7c924:;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v18(&fr0, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        goto n6;
    }
La7c940:;
    x0_3 = m400;
    x0_3->v28();
    x0_4 = m3e0;
    x0_4->v21(1);
    m2b0.sub_0a7ca40(0);
    m468 = 255;
    return;
La7c988:;
    x8_17->__add_shared();
    goto La7c924;
La7c9a0:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto La7c7c0;
n6:;
    x20_2->__release_shared();
    goto La7c940;
La7c9e0:;
    m434 = 0;
    m438 = 1;
La7c9ec:;
    x8_3 = &data_1cc6e10;
    goto La7c7c4;
}
}

namespace at_a7e3d0 {
struct C_a7e3d0_2;
struct C_a7e3d0;
struct C_a7e3d0_1;
struct C_a7e3d0_2 {
    void sub_0a7ca40(unsigned);
};
struct C_a7e3d0 {
    void f_a7e3d0();
    char _0[0x2b0];
    C_a7e3d0_2 m2b0;
    char _2b1[0x183];
    float m434;
    unsigned char m438;
    char _439[0x3];
    float m43c;
    unsigned char m440;
};
struct C_a7e3d0_1 {
    float m0;
};
extern C_a7e3d0_1 data_1cc6e88;
void C_a7e3d0::f_a7e3d0() {
    float s0_1 = m43c;
    if (m440 == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        m434 = 0.05f;
        m438 = 1;
        m2b0.sub_0a7ca40(0);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m43c = s0_3;
    if (s0_3 <= 0.0f) {
        m434 = 0.05f;
        m438 = 1;
        m2b0.sub_0a7ca40(0);
        return;
    }
}
}

namespace at_a7e430 {
struct C_a7e430;
struct C_a7e430_1;
struct C_a7e430_2;
struct C_a7e430_3;
struct C_a7e430 {
    void f_a7e430();
    char _0[0x3e0];
    C_a7e430_3* m3e0;
    char _3e8[0x18];
    C_a7e430_1* m400;
    char _408[0x8];
    void* m410;
    Owner* m418;
};
struct C_a7e430_1 {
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
    virtual void v18(void*, float);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};
struct C_a7e430_2 {
    void* m0;
    Owner* m8;
};
struct C_a7e430_3 {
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
void C_a7e430::f_a7e430() {
    C_a7e430_1* x0_2;
    Owner* x20_1;
    Owner* x8_4;
    C_a7e430_2 fr0;
    m3e0->v21(0);
    x0_2 = m400;
    fr0.m0 = m410;
    x8_4 = m418;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v18(&fr0, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m400->v29();
}
}

namespace at_a7eb60 {
struct C_a7eb60_0;
struct C_a7eb60_1;
struct C_a7eb60_0 {
    void sub_0a7ebd0(void*);
};
struct C_a7eb60_1 {
    char _0[0x8];
    Owner* m8;
};
void f_a7eb60(void* x0, C_a7eb60_1* x1, void* x2) {
    C_a7eb60_0* ad0;
    Owner* x19_1;
    ad0 = (C_a7eb60_0*)((char*)x0 + 8);
    x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    ad0->sub_0a7ebd0(x2);
    cw.on = false;
    if (!x19_1) {
        return;
    }
    x19_1->__release_weak();
}
}

namespace at_a7eca0 {
struct Own;
struct C_a7eca0;
struct C_a7eca0_1;
struct C_a7eca0_2;
struct C_a7eca0_3;
struct C_a7eca0_4;
struct C_a7eca0 {
    void f_a7eca0(C_a7eca0_4* x1);
    char _0[0x3d0];
    C_a7eca0_2* m3d0;
    char _3d8[0x90];
    unsigned char m468;
};
struct C_a7eca0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a7eca0_2 {
    char _0[0x170];
    void* m170;
    C_a7eca0_1* m178;
};
struct C_a7eca0_3 {
    void sub_0146d70(void*);
    void* m0;
    Owner* m8;
};
struct C_a7eca0_4 {
    void* m0;
    char _8[0x8];
    void* m10;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_a7eca0::f_a7eca0(C_a7eca0_4* x1) {
    Owner* x20_2;
    C_a7eca0_1* x21_1;
    void* x22_1;
    void* x23_1;
    C_a7eca0_2* x8_1;
    void* x8_3;
    C_a7eca0_3 fr0;
    x8_1 = m3d0;
    x22_1 = x8_1->m170;
    x21_1 = x8_1->m178;
    if (x21_1) {
        ((Owner*)x21_1)->__add_shared();
        x23_1 = x1->m0;
        if (__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x23_1 != x22_1) {
La7ed00:;
                {
                auto c7_ = [&]() INLINE {
                };
                Guard<decltype(c7_)> c7{c7_, true};
                fr0.sub_0146d70(x1->m0);
                c7.on = false;
                }
            } else {
La7edc0:;
                {
                auto c8_ = [&]() INLINE {
                };
                Guard<decltype(c8_)> c8{c8_, true};
                fr0.sub_0146d70(x1->m10);
                c8.on = false;
                }
            }
        } else {
            x21_1->v2();
            ((Owner*)x21_1)->__release_weak();
            if (x23_1 == x22_1) {
                goto La7edc0;
            }
            goto La7ed00;
        }
    } else {
        if (x1->m0 == x22_1) {
            goto La7edc0;
        }
        goto La7ed00;
    }
    x8_3 = fr0.m0;
    x20_2 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_3, (Owner*)x20_2))) {
        m468 = 255;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_a7f0b0 {
struct Own;
struct C_a7f0b0;
struct C_a7f0b0_1;
struct C_a7f0b0_2;
struct C_a7f0b0_5;
struct C_a7f0b0_3;
struct C_a7f0b0_4;
struct C_a7f0b0_6;
struct C_a7f0b0_7;
struct C_a7f0b0_8;
struct C_a7f0b0 {
    void f_a7f0b0(C_a7f0b0_8* x1);
    char _0[0x80];
    C_a7f0b0_4* m80;
    char _88[0x348];
    C_a7f0b0_6* m3d0;
    char _3d8[0x90];
    unsigned char m468;
};
struct C_a7f0b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a7f0b0_2 {
    char _0[0x80];
    C_a7f0b0_3* m80;
};
struct C_a7f0b0_5 {
    V4 m0;
};
struct C_a7f0b0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a7f0b0_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a7f0b0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a7f0b0_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_a7f0b0_6 {
    char _0[0x170];
    void* m170;
    C_a7f0b0_1* m178;
};
struct C_a7f0b0_7 {
    void sub_0146d70(void*);
    C_a7f0b0_2* m0;
    Owner* m8;
};
struct C_a7f0b0_8 {
    void* m0;
    char _8[0x8];
    void* m10;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_a7f0b0_5 data_1cc6e10;
void C_a7f0b0::f_a7f0b0(C_a7f0b0_8* x1) {
    V4 q0_2;
    V4 q0_4;
    V4 q0_71;
    Owner* x20_2;
    C_a7f0b0_1* x21_1;
    C_a7f0b0_2* x21_2;
    C_a7f0b0_3* x21_3;
    C_a7f0b0_4* x21_4;
    void* x22_1;
    C_a7f0b0_5* x22_3;
    void* x23_1;
    C_a7f0b0_6* x8_1;
    C_a7f0b0_5* x8_8;
    C_a7f0b0_7 fr0;
    x8_1 = m3d0;
    x22_1 = x8_1->m170;
    x21_1 = x8_1->m178;
    if (x21_1) {
        ((Owner*)x21_1)->__add_shared();
        x23_1 = x1->m0;
        if (__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x23_1 != x22_1) {
La7f110:;
                {
                auto c7_ = [&]() INLINE {
                };
                Guard<decltype(c7_)> c7{c7_, true};
                fr0.sub_0146d70(x1->m0);
                c7.on = false;
                }
            } else {
La7f290:;
                {
                auto c8_ = [&]() INLINE {
                };
                Guard<decltype(c8_)> c8{c8_, true};
                fr0.sub_0146d70(x1->m10);
                c8.on = false;
                }
            }
        } else {
            x21_1->v2();
            ((Owner*)x21_1)->__release_weak();
            if (x23_1 == x22_1) {
                goto La7f290;
            }
            goto La7f110;
        }
    } else {
        if (x1->m0 == x22_1) {
            goto La7f290;
        }
        goto La7f110;
    }
    x21_2 = fr0.m0;
    x20_2 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2))) {
        x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x22_3 = &x21_3->mb0;
        } else {
            x22_3 = &data_1cc6e10;
        }
        x21_4 = m80;
        if (!x21_4) {
            x8_8 = &data_1cc6e10;
        } else {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
            }
            x8_8 = &x21_4->mb0;
        }
        q0_2 = vSub(x22_3->m0, x8_8->m0);
        q0_71 = vUnit(q0_2);
        if (vGet(vDot(q0_2, q0_2), 0) != 0.0f) {
            q0_4 = q0_71;
            m468 = (unsigned)(long)(atan2f(vGet(q0_4, 0), vGet(q0_4, 2)) * 2147483648.0f / 3.1415927410125732f) + 536870912 >> 30;
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

}
// family 0x0a70360 _ZN3per9at_a703608C_a703608f_a70360Ev
// family 0x0a70c90 _ZN3per9at_a70c908C_a70c908f_a70c90Ev
// family 0x0a70d80 _ZN3per9at_a70d808C_a70d808f_a70d80Ev
// family 0x0a70db0 _ZN3per9at_a70db08C_a70db08f_a70db0Ev
// family 0x0a70dd0 _ZN3per9at_a70dd08C_a70dd08f_a70dd0Ev
// family 0x0a70e30 _ZN3per9at_a70e308C_a70e308f_a70e30Ev
// family 0x0a71b40 _ZN3per9at_a71b408C_a71b408f_a71b40Ev
// family 0x0a72480 _ZN3per9at_a724808C_a724808f_a72480Ev
// family 0x0a732b0 _ZN3per9at_a732b08f_a732b0EPNS0_10C_a732b0_1EPvS3_
// family 0x0a75a70 _ZN3per9at_a75a708f_a75a70EPNS0_10C_a75a70_0EPvj
// family 0x0a761c0 _ZN3per9at_a761c08C_a761c08f_a761c0EPNS0_10C_a761c0_2E
// family 0x0a76850 _ZN3per9at_a768508C_a768508f_a76850Ev
// family 0x0a768e0 _ZN3per9at_a768e08C_a768e08f_a768e0Ev
// family 0x0a77610 _ZN3per9at_a776108C_a776108f_a77610Ev
// family 0x0a77f00 _ZN3per9at_a77f008C_a77f008f_a77f00Ev
// family 0x0a79560 _ZN3per9at_a795608C_a795608f_a79560EPNS0_10C_a79560_2E
// family 0x0a7c780 _ZN3per9at_a7c7808C_a7c7808f_a7c780Ev
// family 0x0a7e3d0 _ZN3per9at_a7e3d08C_a7e3d08f_a7e3d0Ev
// family 0x0a7e430 _ZN3per9at_a7e4308C_a7e4308f_a7e430Ev
// family 0x0a7eb60 _ZN3per9at_a7eb608f_a7eb60EPvPNS0_10C_a7eb60_1ES1_
// family 0x0a7eca0 _ZN3per9at_a7eca08C_a7eca08f_a7eca0EPNS0_10C_a7eca0_4E
// family 0x0a7f0b0 _ZN3per9at_a7f0b08C_a7f0b08f_a7f0b0EPNS0_10C_a7f0b0_8E
