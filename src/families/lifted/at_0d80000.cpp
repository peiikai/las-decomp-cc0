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
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_d82860 {
struct C_d82860_8;
struct C_d82860;
struct C_d82860_1;
struct C_d82860_2;
struct C_d82860_3;
struct C_d82860_4;
struct C_d82860_5;
struct C_d82860_6;
struct C_d82860_7;
struct C_d82860_8 {
    void sub_0d7f930(unsigned);
};
struct C_d82860 {
    void f_d82860(C_d82860_7* x1);
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_d82860_3* m80;
    char _88[0x220];
    C_d82860_1* m2a8;
    char _2b0[0x8];
    C_d82860_2* m2b8;
    char _2c0[0x50];
    C_d82860_8 m310;
    char _311[0x18f];
    void* m4a0;
    void* m4a8;
    char _4b0[0x10];
    C_d82860_4* m4c0;
    Owner* m4c8;
};
struct C_d82860_1 {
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
};
struct C_d82860_2 {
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
    void sub_0fb6b70();
    void sub_0fb83f0(void*, unsigned, void*);
    char _8[0x38];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    void* m88;
};
struct C_d82860_3 {
    void sub_0fb6e00(void*);
};
struct C_d82860_4 {
    void* sub_0fd3c10();
};
struct C_d82860_5 {
    unsigned char m0;
    char _1[0x7];
};
struct C_d82860_6 {
    C_d82860_4* m0;
    Owner* m8;
};
struct C_d82860_7 {
    C_d82860_4* m0;
    Owner* m8;
};
void C_d82860::f_d82860(C_d82860_7* x1) {
    C_d82860_1* x0_1;
    C_d82860_2* x0_2;
    C_d82860_2* x0_3;
    C_d82860_2* x0_4;
    Owner* x0_6;
    C_d82860_3* x0_9;
    void* x1_3;
    Owner* x21_3;
    bool x8_10;
    Owner* x8_20;
    bool x8_6;
    C_d82860_4* x9_8;
    C_d82860_5 frh;
    C_d82860_6 fr0;
    if ((m40 & 1073741847) != 23 || (m2b8->m40 & 1073741847) != 23) {
        x0_1 = m2a8;
        x8_6 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_6 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
        x0_2 = m2b8;
        x8_10 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_10 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        x0_3 = m2b8;
        x21_3 = x1->m8;
        fr0.m0 = x1->m0;
        fr0.m8 = x21_3;
        if (x21_3) {
            x21_3->__add_shared();
        }
        frh.m0 = 1;
        {
        auto c3_ = [&]() INLINE {
            if (x21_3) {
                x21_3->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3->sub_0fb83f0(&fr0, 1, &frh);
        c3.on = false;
        }
        if (x21_3) {
            x21_3->__release_shared();
        }
        x0_4 = m2b8;
        x0_4->m88 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        x0_4->m80 = *(void**)&nn::util::Vector3f::ConstantZero;
        x0_4->sub_0fb6b70();
        m310.sub_0d7f930(0);
        x9_8 = x1->m0;
        x8_20 = x1->m8;
        if (x8_20) {
            x8_20->__add_weak();
        }
        x0_6 = m4c8;
        m4c0 = x9_8;
        m4c8 = x8_20;
        if (x0_6) {
            x0_6->__release_weak();
        }
        x1_3 = x1->m0->sub_0fd3c10();
        x0_9 = m80;
        if (x0_9) {
            x0_9->sub_0fb6e00(x1_3);
        }
        m4a8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m4a0 = *(void**)&nn::util::Vector3f::ConstantZero;
    }
}
}

namespace at_d83700 {
struct C_d83700;
struct C_d83700_1;
struct C_d83700 {
    void f_d83700(V4 q0);
    char _0[0x40];
    unsigned m40;
    char _44[0x274];
    C_d83700_1* m2b8;
    char _2c0[0x5d];
    unsigned char m31d;
    char _31e[0x182];
    V4 m4a0;
};
struct C_d83700_1 {
    char _0[0x40];
    unsigned m40;
};
void C_d83700::f_d83700(V4 q0) {
    if ((m40 & 1073741847) != 23 || (m2b8->m40 & 1073741847) != 23) {
        return;
    }
    unsigned x8_4 = m31d;
    if (x8_4 == 0 || x8_4 == 3) {
        return;
    }
    m4a0 = vAdd(m4a0, q0);
}
}

namespace at_d84140 {
struct C_d84140;
struct C_d84140_1;
struct C_d84140 {
    void sub_0d858b0();
    void f_d84140();
    char _0[0x4b4];
    unsigned m4b4;
};
struct C_d84140_1 {
    unsigned m0;
};
extern C_d84140_1 data_1cc6e88;
void C_d84140::f_d84140() {
    sub_0d858b0();
    m4b4 = data_1cc6e88.m0;
}
}

namespace at_d84170 {
struct C_d84170_2;
struct C_d84170;
struct C_d84170_1;
struct C_d84170_2 {
    void sub_0d84ea0(unsigned);
};
struct C_d84170 {
    void f_d84170();
    char _0[0x2e0];
    C_d84170_2 m2e0;
    char _2e1[0x1d3];
    float m4b4;
};
struct C_d84170_1 {
    float m0;
};
extern C_d84170_1 data_1cc6e88;
void C_d84170::f_d84170() {
    float s0_1 = m4b4;
    if (s0_1 <= 1.1920928955078125e-07f && s0_1 >= -1.1920928955078125e-07f) {
        m2e0.sub_0d84ea0(1);
        s0_1 = m4b4;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    m4b4 = (s0_2 < 0.0f ? 0.0f : s0_2);
}
}

namespace at_d841e0 {
struct Own;
struct C_d841e0;
struct C_d841e0_1;
struct C_d841e0_2;
struct C_d841e0_3;
struct C_d841e0 {
    void f_d841e0();
    char _0[0x2a8];
    C_d841e0_1* m2a8;
    char _2b0[0x18];
    C_d841e0_2* m2c8;
    void* m2d0;
    char _2d8[0x1d8];
    float m4b0;
    char _4b4[0x8];
    unsigned char m4bc;
    char _4bd[0x13];
    C_d841e0_3* m4d0;
    char _4d8[0x8];
    unsigned m4e0;
    unsigned m4e4;
    unsigned m4e8;
};
struct C_d841e0_1 {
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
    virtual void v21(unsigned, float);
};
struct C_d841e0_2 {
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
};
struct C_d841e0_3 {
    char _0[0xc];
    unsigned mc;
    char _10[0x4];
    unsigned m14;
};
extern char data_16b0310;
void C_d841e0::f_d841e0() {
    float s0_1 = *(float*)((char*)&data_16b0310 + ((unsigned long)(m4bc == 0) << 2));
    m4b0 = s0_1;
    C_d841e0_1* x0_1 = m2a8;
    if (x0_1) {
        x0_1->v21(1, s0_1);
    }
    C_d841e0_2* x8_5 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_5, (Owner*)x20_1))) {
        C_d841e0_2* x0_2 = m2c8;
        bool x8_8 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_8 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
    }
    C_d841e0_3* x8_12 = m4d0;
    m4e8 = 0;
    m4e0 = x8_12->mc;
    m4e4 = x8_12->m14;
}
}

namespace at_d847a0 {
struct C_d847a0;
struct C_d847a0_1;
struct C_d847a0 {
    void sub_0d85060();
    void sub_0d85150();
    void f_d847a0();
    char _0[0x2a8];
    C_d847a0_1* m2a8;
};
struct C_d847a0_1 {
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
void C_d847a0::f_d847a0() {
    C_d847a0_1* x0_1 = m2a8;
    if (x0_1) {
        x0_1->v21(0);
    }
    sub_0d85060();
    sub_0d85150();
}
}

namespace at_d847e0 {
struct C_d847e0_6;
struct C_d847e0;
struct C_d847e0_3;
struct C_d847e0_1;
struct C_d847e0_2;
struct C_d847e0_4;
struct C_d847e0_5;
struct C_d847e0_6 {
    void sub_0d84ea0(unsigned);
};
struct C_d847e0 {
    void f_d847e0();
    char _0[0x80];
    C_d847e0_1* m80;
    char _88[0x230];
    C_d847e0_4* m2b8;
    Owner* m2c0;
    char _2c8[0x18];
    C_d847e0_6 m2e0;
    char _2e1[0x1bf];
    V4 m4a0;
};
struct C_d847e0_3 {
    V4 m0;
};
struct C_d847e0_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_d847e0_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d847e0_2 {
    unsigned sub_10d5230(void*);
};
struct C_d847e0_4 {
    char _0[0x58];
    C_d847e0_2* m58;
};
struct C_d847e0_5 {
    V4 m0;
};
extern char data_16dc7b9;
extern C_d847e0_3 data_1cc6e10;
void C_d847e0::f_d847e0() {
    V4 q0_1;
    V4 q1_1;
    C_d847e0_1* x0_1;
    C_d847e0_2* x0_2;
    C_d847e0_1* x20_1;
    Owner* x20_2;
    bool x21_1;
    C_d847e0_3* x8_2;
    C_d847e0_4* x8_3;
    C_d847e0_5 fr0;
    x20_1 = m80;
    if (!x20_1) {
        goto Ld848f4;
    }
n1:;
    if (x20_1->me0 != 0) {
        goto Ld848b8;
    }
n2:;
    x0_1 = x20_1;
Ld8480c:;
    x8_2 = &x20_1->mb0;
Ld84810:;
    q0_1 = x8_2->m0;
    q1_1 = m4a0;
    fr0.m0 = vAdd(q0_1, q1_1);
    if (!x0_1) {
        goto Ld8482c;
    }
n3:;
    x0_1->sub_0fb6e00(&fr0);
Ld8482c:;
    x8_3 = m2b8;
    x20_2 = m2c0;
    if (!x20_2) {
        goto Ld8484c;
    }
n4:;
    x20_2->__add_shared();
Ld8484c:;
    x21_1 = isAlive((const void*)x8_3);
    if (x20_2) {
        goto Ld848d4;
    }
Ld84878:;
    if (!x21_1) {
        goto Ld84898;
    }
Ld8487c:;
    x0_2 = m2b8->m58;
    if (x0_2 && x0_2->sub_10d5230(&data_16dc7b9) >> 0 & 1) {
        goto Ld848a4;
    }
Ld84898:;
    m2e0.sub_0d84ea0(4);
Ld848a4:;
    return;
Ld848b8:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    x0_1 = m80;
    goto Ld8480c;
Ld848d4:;
    x20_2->__release_shared();
    goto Ld84878;
Ld848f4:;
    x0_1 = nullptr;
    x8_2 = &data_1cc6e10;
    goto Ld84810;
}
}

namespace at_d84910 {
struct Own;
struct C_d84910;
struct C_d84910_1;
struct C_d84910 {
    void sub_0d85060();
    void sub_0d853e0();
    void sub_0d854d0();
    void sub_0d857a0();
    void f_d84910();
    char _0[0x2a8];
    C_d84910_1* m2a8;
    void* m2b0;
};
struct C_d84910_1 {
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
void C_d84910::f_d84910() {
    C_d84910_1* x8_1 = m2a8;
    void* x20_1 = m2b0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_d84910_1* x0_1 = m2a8;
        x0_1->v21(0);
    }
    sub_0d85060();
    sub_0d853e0();
    sub_0d854d0();
    sub_0d857a0();
}
}

namespace at_d84c10 {
struct Own;
struct C_d84c10;
struct C_d84c10_1;
struct C_d84c10_2;
struct C_d84c10 {
    void sub_0d85060();
    void sub_0d853e0();
    void sub_0d854d0();
    void sub_0d855c0();
    void sub_0d856b0();
    void f_d84c10();
    char _0[0x2a8];
    C_d84c10_1* m2a8;
    char _2b0[0x18];
    C_d84c10_2* m2c8;
    void* m2d0;
};
struct C_d84c10_1 {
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
struct C_d84c10_2 {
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
};
void C_d84c10::f_d84c10() {
    C_d84c10_1* x0_1 = m2a8;
    if (x0_1) {
        x0_1->v21(0);
    }
    C_d84c10_2* x8_3 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_3, (Owner*)x20_1))) {
        C_d84c10_2* x0_2 = m2c8;
        bool x8_6 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x8_6 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
    }
    sub_0d85060();
    sub_0d853e0();
    sub_0d854d0();
    sub_0d855c0();
    sub_0d856b0();
}
}

namespace at_d84d40 {
struct C_d84d40;
struct C_d84d40_1;
struct C_d84d40_2;
struct C_d84d40 {
    void sub_0d85060();
    void sub_0d85150();
    void sub_0d852d0();
    void f_d84d40();
    char _0[0x2a8];
    void* m2a8;
    char _2b0[0x208];
    float m4b8;
};
struct C_d84d40_1 {
    void sub_073abd0(void*);
    char _0[0x20];
    C_d84d40_2* m20;
    char _28[0x8];
};
struct C_d84d40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_d84d40::f_d84d40() {
    C_d84d40_1 fr0;
    m4b8 = 0.7f;
    sub_0d85060();
    sub_0d85150();
    sub_0d852d0();
    void* x8_3 = m2a8;
    if (x8_3) {
        fr0.m20 = nullptr;
        fr0.sub_073abd0(((char*)x8_3 + 61696));
        C_d84d40_2* x0_4p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
    }
}
}

namespace at_d84dd0 {
struct C_d84dd0_5;
struct C_d84dd0;
struct C_d84dd0_2;
struct C_d84dd0_1;
struct C_d84dd0_3;
struct C_d84dd0_4;
struct C_d84dd0_5 {
    void sub_0d84ea0(unsigned) noexcept;
};
struct C_d84dd0 {
    void f_d84dd0() noexcept;
    char _0[0x80];
    C_d84dd0_1* m80;
    char _88[0x258];
    C_d84dd0_5 m2e0;
    char _2e1[0x1bf];
    V4 m4a0;
    char _4b0[0x8];
    float m4b8;
};
struct C_d84dd0_2 {
    V4 m0;
};
struct C_d84dd0_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_d84dd0_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d84dd0_3 {
    V4 m0;
};
struct C_d84dd0_4 {
    float m0;
};
extern C_d84dd0_2 data_1cc6e10;
extern C_d84dd0_4 data_1cc6e88;
void C_d84dd0::f_d84dd0() noexcept {
    C_d84dd0_1* x0_1;
    C_d84dd0_2* x8_2;
    C_d84dd0_3 fr0;
    C_d84dd0_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_1 = m80;
        x8_2 = &x20_1->mb0;
    } else {
        x0_1 = nullptr;
        x8_2 = &data_1cc6e10;
    }
    fr0.m0 = vAdd(x8_2->m0, m4a0);
    if (x0_1) {
        x0_1->sub_0fb6e00(&fr0);
    }
    float s0_4 = m4b8 - data_1cc6e88.m0;
    float s0_5 = (s0_4 < 0.0f ? 0.0f : s0_4);
    m4b8 = s0_5;
    if (s0_5 <= 1.1920928955078125e-07f && s0_5 >= -1.1920928955078125e-07f) {
        m2e0.sub_0d84ea0(4);
    }
}
}

namespace at_d85150 {
struct C_d85150;
struct C_d85150_1;
struct C_d85150_2;
struct C_d85150_3;
struct C_d85150_4;
struct C_d85150 {
    void f_d85150();
    char _0[0x2b8];
    C_d85150_3* m2b8;
    void* m2c0;
};
struct C_d85150_1 {
    void* m0;
    unsigned long m8;
};
struct C_d85150_2 {
    void* m0;
    unsigned long m8;
};
struct C_d85150_3 {
    char _0[0x58];
    C_d85150_4* m58;
};
struct C_d85150_4 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16bf791;
extern char data_16c0f14;
extern char data_16dc7b9;
void C_d85150::f_d85150() {
    C_d85150_1 fr10;
    C_d85150_2 fr0;
    C_d85150_3* x8_1 = m2b8;
    void* x20_1 = m2c0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_d85150_3* x20_2 = m2b8;
        fr0.m0 = &data_16c0f14;
        fr0.m8 = 3;
        C_d85150_4* x0_1 = x20_2->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_d85150_4* x0_2 = x20_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
            C_d85150_4* x0_3 = x20_2->m58;
            if (x0_3) {
                x0_3->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
        C_d85150_3* x19_2 = m2b8;
        fr0.m0 = &data_16bf791;
        fr0.m8 = 9;
        C_d85150_4* x0_4 = x19_2->m58;
        if (x0_4) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4ee0(&fr10, &fr0);
            C_d85150_4* x0_5 = x19_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_5->sub_10d4410(&fr10, &fr0);
            C_d85150_4* x0_6 = x19_2->m58;
            if (x0_6) {
                x0_6->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
    }
}
}

namespace at_d85ac0 {
struct C_d85ac0_4;
struct C_d85ac0_3;
struct C_d85ac0;
struct C_d85ac0_1;
struct C_d85ac0_2;
struct C_d85ac0_4 {
};
struct C_d85ac0_3 {
};
struct C_d85ac0 {
    void sub_001da50();
    void f_d85ac0();
    void* m0;
    char _8[0x2a8];
    Owner* m2b0;
    char _2b8[0x8];
    Owner* m2c0;
    char _2c8[0x8];
    Owner* m2d0;
    char _2d8[0x8];
    void* m2e0;
    char _2e8[0x8];
    C_d85ac0_3 m2f0;
    char _2f1[0x1f];
    C_d85ac0_2* m310;
    char _318[0x1b0];
    Owner* m4c8;
    char _4d0[0x20];
    C_d85ac0_4 m4f0;
    char _4f1[0x1f];
    C_d85ac0_1* m510;
};
struct C_d85ac0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d85ac0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1ae40;
void C_d85ac0::f_d85ac0() {
    m0 = &data_1c1ae40;
    void* x8_3 = &m4f0;
    C_d85ac0_1* x0_1p = m510;
    if ((void*)x8_3 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m4c8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    C_d85ac0_2* x0_3p = m310;
    m2e0 = &data_1b52ef0;
    if ((void*)&m2f0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    Owner* x20_1 = m2d0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2b0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001da50();
}
}

namespace at_d865d0 {
struct C_d865d0;
struct C_d865d0_1;
struct C_d865d0 {
    void f_d865d0();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    C_d865d0_1* m2c0;
};
struct C_d865d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_d865d0::f_d865d0() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_d865d0_1* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_d87090 {
struct C_d87090_2;
struct C_d87090;
struct C_d87090_1;
struct C_d87090_2 {
    void sub_0d87120();
};
struct C_d87090 {
    void f_d87090();
    char _0[0x40];
    unsigned m40;
    char _44[0x29c];
    C_d87090_2 m2e0;
    char _2e1[0xc];
    unsigned char m2ed;
    char _2ee[0x1b2];
    Wide m4a0;
    char _4b0[0x30];
    float m4e0;
    float m4e4;
};
struct C_d87090_1 {
    float m0;
};
extern C_d87090_1 data_1cc6e88;
void C_d87090::f_d87090() {
    if ((m40 & 1073741847) == 23 && m2ed != 4) {
        m2e0.sub_0d87120();
        float s0_1 = data_1cc6e88.m0;
        float s1_2 = m4e0 - s0_1;
        m4e0 = (s1_2 < 0.0f ? 0.0f : s1_2);
        float s0_2 = m4e4 - s0_1;
        m4e4 = (s0_2 < 0.0f ? 0.0f : s0_2);
        put16(m4a0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
}
}

namespace at_d87230 {
struct C_d87230_0;
struct C_d87230_1;
struct C_d87230_2;
struct C_d87230_0 {
    void sub_073abd0(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_d87230_1* m20;
    char _28[0x8];
};
struct C_d87230_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_d87230_2 {
    void* m0;
    void* m8;
};
extern char data_1c1b0c8;
void f_d87230(void* x0, C_d87230_2* x1) {
    C_d87230_0 fr0;
    void* x9_1 = x1->m0;
    void* x10_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c1b0c8;
    fr0.m8 = x9_1;
    fr0.m10 = x10_1;
    fr0.m20 = (C_d87230_1*)&fr0;
    fr0.sub_073abd0(x0);
    C_d87230_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_d87400 {
struct Own;
struct C_d87400 {
    void f_d87400();
    void* m0;
};
void sub_0d84ea0(unsigned long, unsigned) noexcept;
void sub_0d87530(unsigned long);
void C_d87400::f_d87400() {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x20_2 = (unsigned long)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        sub_0d87530(x20_2);
        sub_0d84ea0(x20_2 + 736, 4);
    }
}
}

namespace at_d87530 {
struct C_d87530;
struct C_d87530_1;
struct C_d87530_2;
struct C_d87530_3;
struct C_d87530_4;
struct C_d87530 {
    void f_d87530();
    char _0[0x2b8];
    C_d87530_3* m2b8;
    void* m2c0;
};
struct C_d87530_1 {
    void* m0;
    unsigned long m8;
};
struct C_d87530_2 {
    void* m0;
    unsigned long m8;
};
struct C_d87530_3 {
    char _0[0x58];
    C_d87530_4* m58;
};
struct C_d87530_4 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c8355;
extern char data_16cd29a;
extern char data_16dc7b9;
void C_d87530::f_d87530() {
    C_d87530_1 fr10;
    C_d87530_2 fr0;
    C_d87530_3* x8_1 = m2b8;
    void* x20_1 = m2c0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_d87530_3* x20_2 = m2b8;
        fr0.m0 = &data_16cd29a;
        fr0.m8 = 9;
        C_d87530_4* x0_1 = x20_2->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_d87530_4* x0_2 = x20_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
            C_d87530_4* x0_3 = x20_2->m58;
            if (x0_3) {
                x0_3->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
        C_d87530_3* x19_2 = m2b8;
        fr0.m0 = &data_16c8355;
        fr0.m8 = 15;
        C_d87530_4* x0_4 = x19_2->m58;
        if (x0_4) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4ee0(&fr10, &fr0);
            C_d87530_4* x0_5 = x19_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_5->sub_10d4410(&fr10, &fr0);
            C_d87530_4* x0_6 = x19_2->m58;
            if (x0_6) {
                x0_6->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
    }
}
}

namespace at_d87f60 {
struct C_d87f60_0;
struct C_d87f60_1;
struct C_d87f60_2;
struct C_d87f60_3;
struct C_d87f60_4;
struct C_d87f60_0 {
    void* m0;
};
struct C_d87f60_1 {
    C_d87f60_4* m0;
    char _8[0x68];
};
struct C_d87f60_2 {
    void* sub_0d84ea0(unsigned) noexcept;
    char _0[0xd];
    unsigned char md;
    char _e[0x2d2];
};
struct C_d87f60_3 {
    char _0[0x48];
    C_d87f60_1 m48;
    char _b8[0x308];
    unsigned m3c0;
};
struct C_d87f60_4 {
    char _0[0x7e];
    unsigned char m7e;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d87f60_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void* f_d87f60(C_d87f60_2* x0, unsigned p1, C_d87f60_3* x2) noexcept {
    C_d87f60_0* x0_2;
    C_d87f60_1* x10_1;
    unsigned x8_2;
    unsigned x8_3;
    unsigned long x9_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0[1].md != 1) {
        goto Ld87fc8;
    }
n1:;
    x8_2 = p1 & 255;
    x0 = x0 + 1;
    if (x8_2 == 2) {
        goto Ld87f94;
    }
n2:;
    if (x8_2 == 1) {
        goto Ld87fd4;
    }
n3:;
    if (x8_2 != 0) {
        goto Ld87fc8;
    }
Ld87f94:;
    x8_3 = x2->m3c0;
    if (x8_3 == 0) {
        goto Ld87fc8;
    }
n5:;
    x9_1 = 0;
    x10_1 = &x2->m48;
Ld87fa4:;
    if (x9_1 < 8) {
        goto n6;
    }
Ld87fe4:;
    x0_2 = lib___cxa_allocate_exception(16);
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16e02e0);
    cw.on = false;
    x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_2, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    __builtin_unreachable();
n6:;
    if (!((unsigned long)x10_1->m0->m7e >> 0 & 1)) {
        goto Ld87fd4;
    }
n7:;
    x9_1 = x9_1 + 1;
    x10_1 = x10_1 + 1;
    if (x8_3 > (unsigned)x9_1) {
        goto Ld87fa4;
    }
Ld87fc8:;
    return x0;
Ld87fd4:;
    return x0->sub_0d84ea0(2);
}
}

namespace at_d880d0 {
struct C_d880d0;
struct C_d880d0_1;
struct C_d880d0 {
    void f_d880d0(void* x1, void* x2);
    char _0[0x4c0];
    void* m4c0;
    Owner* m4c8;
};
struct C_d880d0_1 {
    void sub_0d5e000(void*, void*);
    void* m0;
    Owner* m8;
};
void C_d880d0::f_d880d0(void* x1, void* x2) {
    C_d880d0_1 fr0;
    fr0.sub_0d5e000(x1, x2);
    void* x8_1 = fr0.m0;
    Owner* x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    Owner* x0_2 = m4c8;
    m4c0 = x8_1;
    m4c8 = x19_1;
    if (x0_2) {
        x0_2->__release_weak();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_d89a60 {
struct C_d89a60;
struct C_d89a60_1;
struct C_d89a60_2;
struct C_d89a60_3;
struct C_d89a60_4;
struct C_d89a60_5;
struct C_d89a60 {
    void f_d89a60();
    char _0[0x2b8];
    C_d89a60_3* m2b8;
    void* m2c0;
    char _2c8[0x18c];
    unsigned m454;
};
struct C_d89a60_1 {
    void* m0;
    unsigned long m8;
};
struct C_d89a60_2 {
    void* m0;
    unsigned long m8;
};
struct C_d89a60_3 {
    char _0[0x58];
    C_d89a60_4* m58;
};
struct C_d89a60_4 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_d89a60_5 {
    unsigned m0;
};
extern char data_16d45e3;
extern char data_16dc7b9;
extern C_d89a60_5 data_1cc6e88;
void C_d89a60::f_d89a60() {
    C_d89a60_1 fr10;
    C_d89a60_2 fr0;
    C_d89a60_3* x8_1 = m2b8;
    void* x20_1 = m2c0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_d89a60_3* x20_2 = m2b8;
        fr0.m0 = &data_16d45e3;
        fr0.m8 = 4;
        C_d89a60_4* x0_1 = x20_2->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_d89a60_4* x0_2 = x20_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
            C_d89a60_4* x0_3 = x20_2->m58;
            if (x0_3) {
                x0_3->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
    }
    m454 = data_1cc6e88.m0;
}
}

namespace at_d89b80 {
struct C_d89b80_2;
struct C_d89b80;
struct C_d89b80_1;
struct C_d89b80_2 {
    void sub_0d8a580(unsigned);
};
struct C_d89b80 {
    void f_d89b80();
    char _0[0x2d0];
    C_d89b80_2 m2d0;
    char _2d1[0x183];
    float m454;
};
struct C_d89b80_1 {
    float m0;
};
extern C_d89b80_1 data_1cc6e88;
void C_d89b80::f_d89b80() {
    float s0_1 = m454;
    if (s0_1 <= 1.1920928955078125e-07f && s0_1 >= -1.1920928955078125e-07f) {
        m2d0.sub_0d8a580(2);
        s0_1 = m454;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    m454 = (s0_2 < 0.0f ? 0.0f : s0_2);
}
}

namespace at_d89bf0 {
struct C_d89bf0;
struct C_d89bf0_1;
struct C_d89bf0_2;
struct C_d89bf0 {
    void f_d89bf0();
    char _0[0x2a8];
    C_d89bf0_1* m2a8;
    char _2b0[0x1a0];
    float m450;
    char _454[0x1c];
    C_d89bf0_2* m470;
    char _478[0x8];
    unsigned m480;
    unsigned m484;
    unsigned m488;
};
struct C_d89bf0_1 {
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
struct C_d89bf0_2 {
    char _0[0xc];
    unsigned mc;
    char _10[0x4];
    unsigned m14;
};
void C_d89bf0::f_d89bf0() {
    m450 = 0.75f;
    C_d89bf0_1* x0_1 = m2a8;
    if (x0_1) {
        x0_1->v21(1);
    }
    C_d89bf0_2* x8_4 = m470;
    m488 = 0;
    m480 = x8_4->mc;
    m484 = x8_4->m14;
}
}

namespace at_d8a240 {
struct C_d8a240_4;
struct C_d8a240;
struct C_d8a240_1;
struct C_d8a240_2;
struct C_d8a240_3;
struct C_d8a240_4 {
    void sub_0d8a580(unsigned);
};
struct C_d8a240 {
    void f_d8a240();
    char _0[0x2b8];
    C_d8a240_1* m2b8;
    void* m2c0;
    char _2c8[0x8];
    C_d8a240_4 m2d0;
    char _2d1[0x187];
    float m458;
};
struct C_d8a240_1 {
    char _0[0x58];
    C_d8a240_2* m58;
};
struct C_d8a240_2 {
    unsigned sub_10d5230(void*);
};
struct C_d8a240_3 {
    float m0;
};
extern char data_16dc7b9;
extern C_d8a240_3 data_1cc6e88;
void C_d8a240::f_d8a240() {
    float s0_1 = m458;
    void* x20_1 = m2c0;
    float s1_1 = data_1cc6e88.m0;
    float s0_2 = s0_1 - s1_1;
    C_d8a240_1* x8_2 = m2b8;
    m458 = (s0_2 < 0.0f ? 0.0f : s0_2);
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        C_d8a240_2* x0_1 = m2b8->m58;
        if (!x0_1 || !(x0_1->sub_10d5230(&data_16dc7b9) >> 0 & 1)) {
            m2d0.sub_0d8a580(0);
            return;
        }
    } else {
        m2d0.sub_0d8a580(0);
    }
}
}

namespace at_d8c760 {
struct C_d8c760;
struct C_d8c760_1;
struct C_d8c760 {
    void f_d8c760(void* x1, void* x2);
    char _0[0x460];
    void* m460;
    Owner* m468;
};
struct C_d8c760_1 {
    void sub_0d5e000(void*, void*);
    void* m0;
    Owner* m8;
};
void C_d8c760::f_d8c760(void* x1, void* x2) {
    C_d8c760_1 fr0;
    fr0.sub_0d5e000(x1, x2);
    void* x8_1 = fr0.m0;
    Owner* x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    Owner* x0_2 = m468;
    m460 = x8_1;
    m468 = x19_1;
    if (x0_2) {
        x0_2->__release_weak();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_d8c800 {
struct C_d8c800;
struct C_d8c800_1;
struct C_d8c800 {
    void f_d8c800(C_d8c800_1* x1);
    void* m0;
    void* m8;
    unsigned m10;
    unsigned char m14;
    char _15[0x1f];
    unsigned char m34;
};
struct C_d8c800_1 {
    void* m0;
    void* m8;
    V4 m10;
};
float lib_atan2f(float, float) __asm__("atan2f");
void C_d8c800::f_d8c800(C_d8c800_1* x1) {
    m8 = x1->m8;
    m0 = x1->m0;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x1->m10);
    m10 = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m14 = 1;
    m34 = 0;
}
}

namespace at_d8c980 {
struct C_d8c980_1;
struct C_d8c980;
struct C_d8c980_1 {
    void sub_0d8c9e0();
};
struct C_d8c980 {
    void f_d8c980();
    char _0[0x8];
    void* m8;
    Owner* m10;
    C_d8c980_1 m18;
};
void C_d8c980::f_d8c980() {
    Owner* x20_1 = m10;
    m8 = nullptr;
    m10 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m18.sub_0d8c9e0();
}
}

namespace at_d8d240 {
struct C_d8d240;
struct C_d8d240_1;
struct C_d8d240_2;
struct C_d8d240_3;
struct C_d8d240_4;
struct C_d8d240 {
    void f_d8d240(unsigned p1, bool p2) noexcept;
    char _0[0x8];
    C_d8d240_1* m8;
    char _10[0x8];
    unsigned long m18;
    unsigned long m20;
};
struct C_d8d240_1 {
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
    virtual void v20(unsigned, unsigned);
};
struct C_d8d240_2 {
    C_d8d240_3* m0;
};
struct C_d8d240_3 {
    C_d8d240_3* m0;
    unsigned long m8;
    unsigned m10;
    char _14[0x4];
    C_d8d240_4* m18;
    C_d8d240_4* m20;
    char _28[0x8];
    unsigned char m30;
};
struct C_d8d240_4 {
    short m0;
};
void C_d8d240::f_d8d240(unsigned p1, bool p2) noexcept {
    C_d8d240_1* x0_1;
    C_d8d240_2* x10_2;
    C_d8d240_3* x10_3;
    unsigned long x11_1;
    unsigned long x11_2;
    unsigned long x12_1;
    unsigned long x12_2;
    unsigned x1_1;
    C_d8d240_4* x21_1;
    C_d8d240_4* x22_1;
    unsigned long x8_1;
    unsigned long x9_2;
    x11_1 = m20;
    if (x11_1 == 0) {
        goto Ld8d2f0;
    }
n1:;
    x12_1 = x11_1 - 1;
    x8_1 = (long)(int)p1;
    if ((x12_1 & x11_1) == 0) {
        goto Ld8d300;
    }
n2:;
    if (x11_1 > x8_1) {
        goto Ld8d308;
    }
n3:;
    x9_2 = x8_1 - x8_1 / x11_1 * x11_1;
Ld8d27c:;
    x10_2 = *(C_d8d240_2**)((char*)m18 + (x9_2 << 3));
    if (!x10_2) {
        goto Ld8d2f0;
    }
n4:;
    x10_3 = x10_2->m0;
    if (!x10_3) {
        goto Ld8d2f0;
    }
n5:;
    if ((x12_1 & x11_1) == 0) {
        goto Ld8d338;
    }
Ld8d294:;
    x12_2 = x10_3->m8;
    if (x12_2 != x8_1) {
        goto Ld8d310;
    }
n7:;
    if (x10_3->m10 != p1) {
        goto Ld8d328;
    }
Ld8d2ac:;
    x21_1 = x10_3->m18;
    x22_1 = x10_3->m20;
    x10_3->m30 = p2;
    if (x21_1 == x22_1) {
        goto Ld8d2f0;
    }
Ld8d2c4:;
    x1_1 = (unsigned)x21_1->m0;
    if (x1_1 == 0xffffffff) {
        goto Ld8d2e4;
    }
n10:;
    x0_1 = m8;
    x0_1->v20(x1_1, p2);
Ld8d2e4:;
    x21_1 = x21_1 + 1;
    if (x22_1 != x21_1) {
        goto Ld8d2c4;
    }
Ld8d2f0:;
    return;
Ld8d300:;
    x9_2 = x12_1 & x8_1;
    goto Ld8d27c;
Ld8d308:;
    x9_2 = x8_1;
    goto Ld8d27c;
Ld8d310:;
    if (x12_2 < x11_1) {
        goto Ld8d320;
    }
n12:;
    x12_2 = x12_2 - x12_2 / x11_1 * x11_1;
Ld8d320:;
    if (x12_2 != x9_2) {
        goto Ld8d2f0;
    }
Ld8d328:;
    x10_3 = x10_3->m0;
    if (x10_3) {
        goto Ld8d294;
    }
    goto Ld8d2f0;
Ld8d338:;
    x11_2 = x10_3->m8;
    if (x11_2 != x8_1 && (x11_2 & x12_1) != x9_2) {
        goto Ld8d2f0;
    }
n15:;
    if (x11_2 == x8_1 && x10_3->m10 == p1) {
        goto Ld8d2ac;
    }
Ld8d360:;
    x10_3 = x10_3->m0;
    if (x10_3) {
        goto Ld8d338;
    }
    goto Ld8d2f0;
}
}

namespace at_d8d430 {
struct C_d8d430;
struct C_d8d430_1;
struct C_d8d430_2;
struct C_d8d430 {
    void f_d8d430(C_d8d430_1* x1);
    C_d8d430_2* m0;
};
struct C_d8d430_1 {
    char _0[0x4ec];
    unsigned char m4ec;
};
struct C_d8d430_2 {
    char _0[0x30];
    void* m30;
};
void C_d8d430::f_d8d430(C_d8d430_1* x1) {
    void* x3_1 = m0->m30;
    ((void (*)(unsigned long, unsigned long, unsigned))x3_1)((unsigned long)this, (unsigned long)x1, x1->m4ec);
}
}

namespace at_d8d440 {
struct C_d8d440_1;
struct C_d8d440;
struct C_d8d440_1 {
    void sub_0d28640();
};
struct C_d8d440 {
    void f_d8d440();
    void* m0;
    char _8[0x8];
    C_d8d440_1 m10;
};
extern char data_1c1b3d0;
void C_d8d440::f_d8d440() {
    m0 = &data_1c1b3d0;
    m10.sub_0d28640();
}
}

namespace at_d8d450 {
struct C_d8d450_1;
struct C_d8d450;
struct C_d8d450_1 {
    void sub_0d28640();
};
struct C_d8d450 {
    void f_d8d450();
    void* m0;
    char _8[0x8];
    C_d8d450_1 m10;
};
extern char data_1c1b3d0;
void C_d8d450::f_d8d450() {
    m0 = &data_1c1b3d0;
    m10.sub_0d28640();
    ::operator delete(this);
}
}

namespace at_d8d480 {
struct C_d8d480;
struct C_d8d480_1;
struct C_d8d480_2;
struct C_d8d480_3;
struct C_d8d480_4;
struct C_d8d480_5;
struct C_d8d480 {
    unsigned f_d8d480(void* x1);
    char _0[0x10];
    C_d8d480_1* m10;
    C_d8d480_1* m18;
};
struct TC_d8d480_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_d8d480_1 {
    C_d8d480_5* m0;
    char _8[0x18];
    C_d8d480_1* m20;
    char _28[0x8];
};
struct C_d8d480_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
    virtual unsigned v6(void*);
};
struct C_d8d480_3 {
    void* m0;
};
struct C_d8d480_4 {
    char _0[0x20];
    C_d8d480_2* m20;
    char _28[0x8];
};
struct C_d8d480_5 {
    char _0[0x10];
    void* m10;
};
C_d8d480_3* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned C_d8d480::f_d8d480(void* x1) {
    C_d8d480_1* x0_1;
    C_d8d480_1* x0_2;
    C_d8d480_2* x0_3;
    unsigned x0_4;
    C_d8d480_2* x0_5p;
    unsigned x0_6;
    C_d8d480_3* x0_8;
    C_d8d480_1* x21_1;
    C_d8d480_1* x22_1;
    C_d8d480_4 fr0;
    x21_1 = m10;
    x22_1 = m18;
    if (x21_1 == x22_1) {
        goto Ld8d534;
    }
Ld8d4ac:;
    x0_1 = x21_1->m20;
    if (!x0_1) {
        goto Ld8d564;
    }
n2:;
    if (x21_1 != x0_1) {
        goto Ld8d54c;
    }
n3:;
    fr0.m20 = (C_d8d480_2*)&fr0;
    x0_2 = x21_1->m20;
    ((TC_d8d480_1*)x0_2)->v3(&fr0);
    x0_3 = fr0.m20;
    if (!x0_3) {
        goto Ld8d568;
    }
Ld8d4dc:;
    {
    auto c8_ = [&]() INLINE {
        C_d8d480_2* x0_10pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_10pe) {
            x0_10pe->v4();
        } else {
            if (x0_10pe) {
                x0_10pe->v5();
            }
        }
    };
    Guard<decltype(c8_)> c8{c8_, true};
    x0_4 = x0_3->v6(x1);
    c8.on = false;
    }
    x0_5p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_5p) {
        goto Ld8d53c;
    }
n5:;
    x0_5p->v4();
Ld8d508:;
    if (x0_4 >> 0 & 1) {
        goto Ld8d528;
    }
n6:;
    x0_6 = 0;
Ld8d510:;
    return x0_6;
Ld8d528:;
    x21_1 = x21_1 + 1;
    if (x22_1 != x21_1) {
        goto Ld8d4ac;
    }
Ld8d534:;
    x0_6 = 1;
    goto Ld8d510;
Ld8d53c:;
    if (!x0_5p) {
        goto Ld8d508;
    }
n8:;
    x0_5p->v5();
    goto Ld8d508;
Ld8d54c:;
    x0_3 = (C_d8d480_2*)((unsigned long (*)(unsigned))x0_1->m0->m10)((unsigned)(unsigned long)x0_1);
    fr0.m20 = x0_3;
    if (x0_3) {
        goto Ld8d4dc;
    }
    goto Ld8d568;
Ld8d564:;
    fr0.m20 = nullptr;
Ld8d568:;
    x0_8 = lib___cxa_allocate_exception(8);
    x0_8->m0 = &data_1b50240;
    {
    auto c9_ = [&]() INLINE {
        C_d8d480_2* x0_10pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_10pe) {
            x0_10pe->v4();
        } else {
            if (x0_10pe) {
                x0_10pe->v5();
            }
        }
    };
    Guard<decltype(c9_)> c9{c9_, true};
    lib___cxa_throw((unsigned)(unsigned long)x0_8, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    c9.on = false;
    }
}
}

namespace at_d8d840 {
struct C_d8d840_0;
struct C_d8d840_1;
struct C_d8d840_2;
struct C_d8d840_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
};
struct C_d8d840_1 {
    void* m0;
};
struct C_d8d840_2 {
    char _0[0x8];
    unsigned char m8;
    char _9[0x47];
    C_d8d840_0* m50;
};
unsigned sub_0d8d480(unsigned, void*);
C_d8d840_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_d8d840(C_d8d840_2* x0, void* x1) {
    unsigned x0_2;
    if (!(sub_0d8d480((unsigned)(unsigned long)x0, x1) >> 0 & 1)) {
        x0_2 = 0;
        return x0_2;
    }
    C_d8d840_0* x0_3 = x0->m50;
    if (x0_3) {
        x0->m8 = x0_3->v6(x1);
        x0_2 = 1;
        return x0_2;
    }
    C_d8d840_1* x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_d8d8c0 {
struct C_d8d8c0;
struct C_d8d8c0_2;
struct C_d8d8c0_1;
struct C_d8d8c0 {
    void f_d8d8c0();
    C_d8d8c0_1* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_d8d8c0_2 {
};
struct C_d8d8c0_1 {
    char _0[0xa8];
    C_d8d8c0_2 ma8;
};
extern C_d8d8c0_1 data_1c1b420;
void C_d8d8c0::f_d8d8c0() {
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    void* x8_3 = m10;
    if (x8_3) {
        m18 = x8_3;
        ::operator delete(x8_3);
        return;
    }
}
}

}
// family 0x0d82860 _ZN3per9at_d828608C_d828608f_d82860EPNS0_10C_d82860_7E
// family 0x0d83700 _ZN3per9at_d837008C_d837008f_d83700EDv4_f
// family 0x0d84140 _ZN3per9at_d841408C_d841408f_d84140Ev
// family 0x0d84170 _ZN3per9at_d841708C_d841708f_d84170Ev
// family 0x0d841e0 _ZN3per9at_d841e08C_d841e08f_d841e0Ev
// family 0x0d847a0 _ZN3per9at_d847a08C_d847a08f_d847a0Ev
// family 0x0d847e0 _ZN3per9at_d847e08C_d847e08f_d847e0Ev
// family 0x0d84910 _ZN3per9at_d849108C_d849108f_d84910Ev
// family 0x0d84c10 _ZN3per9at_d84c108C_d84c108f_d84c10Ev
// family 0x0d84d40 _ZN3per9at_d84d408C_d84d408f_d84d40Ev
// family 0x0d84dd0 _ZN3per9at_d84dd08C_d84dd08f_d84dd0Ev
// family 0x0d85150 _ZN3per9at_d851508C_d851508f_d85150Ev
// family 0x0d85ac0 _ZN3per9at_d85ac08C_d85ac08f_d85ac0Ev
// family 0x0d865d0 _ZN3per9at_d865d08C_d865d08f_d865d0Ev
// family 0x0d87090 _ZN3per9at_d870908C_d870908f_d87090Ev
// family 0x0d87230 _ZN3per9at_d872308f_d87230EPvPNS0_10C_d87230_2E
// family 0x0d87400 _ZN3per9at_d874008C_d874008f_d87400Ev
// family 0x0d87530 _ZN3per9at_d875308C_d875308f_d87530Ev
// family 0x0d87f60 _ZN3per9at_d87f608f_d87f60EPNS0_10C_d87f60_2EjPNS0_10C_d87f60_3E
// family 0x0d880d0 _ZN3per9at_d880d08C_d880d08f_d880d0EPvS2_
// family 0x0d89a60 _ZN3per9at_d89a608C_d89a608f_d89a60Ev
// family 0x0d89b80 _ZN3per9at_d89b808C_d89b808f_d89b80Ev
// family 0x0d89bf0 _ZN3per9at_d89bf08C_d89bf08f_d89bf0Ev
// family 0x0d8a240 _ZN3per9at_d8a2408C_d8a2408f_d8a240Ev
// family 0x0d8c760 _ZN3per9at_d8c7608C_d8c7608f_d8c760EPvS2_
// family 0x0d8c800 _ZN3per9at_d8c8008C_d8c8008f_d8c800EPNS0_10C_d8c800_1E
// family 0x0d8c980 _ZN3per9at_d8c9808C_d8c9808f_d8c980Ev
// family 0x0d8d240 _ZN3per9at_d8d2408C_d8d2408f_d8d240Ejb
// family 0x0d8d430 _ZN3per9at_d8d4308C_d8d4308f_d8d430EPNS0_10C_d8d430_1E
// family 0x0d8d440 _ZN3per9at_d8d4408C_d8d4408f_d8d440Ev
// family 0x0d8d450 _ZN3per9at_d8d4508C_d8d4508f_d8d450Ev
// family 0x0d8d480 _ZN3per9at_d8d4808C_d8d4808f_d8d480EPv
// family 0x0d8d840 _ZN3per9at_d8d8408f_d8d840EPNS0_10C_d8d840_2EPv
// family 0x0d8d8c0 _ZN3per9at_d8d8c08C_d8d8c08f_d8d8c0Ev
