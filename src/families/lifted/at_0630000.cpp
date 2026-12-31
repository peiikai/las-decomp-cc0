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
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_630090 {
struct C_630090_4;
struct C_630090_3;
struct C_630090;
struct C_630090_1;
struct C_630090_2;
struct C_630090_4 {
    void sub_0630a40(unsigned);
};
struct C_630090_3 {
};
struct C_630090 {
    void f_630090();
    char _0[0x80];
    C_630090_1* m80;
    Owner* m88;
    char _90[0x1d0];
    C_630090_3 m260;
    char _261[0xddf];
    C_630090_4 m1040;
    char _1041[0x40f];
    Wide m1450;
    char _1460[0x8];
    unsigned m1468;
    char _146c[0x64];
    C_630090_2* m14d0;
};
struct C_630090_1 {
    void sub_0fb68e0(void*);
};
struct C_630090_2 {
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
void C_630090::f_630090() {
    C_630090_1* x0_1;
    C_630090_2* x0_2;
    Owner* x20_1;
    C_630090_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
L6300d4:;
        if (x21_1) {
L6300d8:;
            x0_1 = m80;
            if (x0_1) {
                x0_1->sub_0fb68e0(&m260);
            }
        }
    } else {
        goto L6300d4;
    }
    x0_2 = m14d0;
    x0_2->v24();
    m1040.sub_0630a40(0);
    put16(m1450, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1468 = 0;
}
}

namespace at_631f70 {
struct C_631f70;
struct C_631f70_1;
struct C_631f70_2;
struct C_631f70_3;
struct C_631f70 {
    void f_631f70();
    char _0[0xff0];
    void* mff0;
    Owner* mff8;
    char _1000[0x450];
    Wide m1450;
    char _1460[0x4];
    float m1464;
    char _1468[0x28];
    C_631f70_1* m1490;
};
struct C_631f70_1 {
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
struct C_631f70_2 {
    void* m0;
    Owner* m8;
};
struct C_631f70_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_631f70_3 data_1c341f8;
void C_631f70::f_631f70() {
    C_631f70_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x9_5;
    unsigned x9_6;
    unsigned x9_9;
    C_631f70_2 fr0;
    x0_1 = m1490;
    fr0.m0 = mff0;
    x8_2 = mff8;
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
    put16(m1450, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x9_5 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_6 = x9_5 ^ x9_5 << 11;
    x9_9 = x9_6 ^ x9_6 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_9;
    m1464 = (float)x9_9 * 2.3283064365386963e-10f * 0.5f + 0.5f;
}
}

namespace at_6320c0 {
struct C_6320c0_2;
struct C_6320c0;
struct C_6320c0_1;
struct C_6320c0_2 {
    void sub_0630a40(unsigned);
};
struct C_6320c0 {
    void f_6320c0();
    char _0[0x1040];
    C_6320c0_2 m1040;
    char _1041[0x423];
    float m1464;
};
struct C_6320c0_1 {
    float m0;
};
extern C_6320c0_1 data_1cc6e88;
void C_6320c0::f_6320c0() {
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m1464 - s0_1;
    m1464 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        return;
    }
    m1040.sub_0630a40(1);
}
}

namespace at_632230 {
struct C_632230_2;
struct C_632230;
struct C_632230_1;
struct C_632230_2 {
    void sub_0630a40(unsigned);
};
struct C_632230 {
    void f_632230();
    char _0[0x1040];
    C_632230_2 m1040;
    char _1041[0x41f];
    float m1460;
    char _1464[0x4];
    float m1468;
};
struct C_632230_1 {
    float m0;
};
extern C_632230_1 data_1cc6e88;
void C_632230::f_632230() {
    float s1_1 = m1468;
    float s0_1 = m1460;
    float s2_1 = s1_1 - s0_1;
    float s2_2 = s2_1 + (s2_1 > 180.0f ? -360.0f : 0.0f);
    float s3_6 = s2_2 + (s2_2 < -180.0f ? 360.0f : 0.0f);
    float s2_4 = data_1cc6e88.m0 * 360.0f;
    if ((s3_6 > 0.0f ? s3_6 : -s3_6) < s2_4) {
        m1460 = s1_1;
        m1040.sub_0630a40(2);
        return;
    }
    m1460 = s0_1 + s2_4 * (s3_6 < 0.0f ? -1.0f : 1.0f);
}
}

namespace at_6322d0 {
struct C_6322d0;
struct C_6322d0_1;
struct C_6322d0_2;
struct C_6322d0_3;
struct C_6322d0 {
    float f_6322d0();
    char _0[0x1000];
    void* m1000;
    Owner* m1008;
    char _1010[0x45c];
    float m146c;
    char _1470[0x20];
    C_6322d0_1* m1490;
};
struct C_6322d0_1 {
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
struct C_6322d0_2 {
    void* m0;
    Owner* m8;
};
struct C_6322d0_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_6322d0_3 data_1c341f8;
float C_6322d0::f_6322d0() {
    float s0_4;
    C_6322d0_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x9_4;
    unsigned x9_5;
    unsigned x9_8;
    C_6322d0_2 fr0;
    x0_1 = m1490;
    fr0.m0 = m1000;
    x8_2 = m1008;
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
    x9_4 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_5 = x9_4 ^ x9_4 << 11;
    x9_8 = x9_5 ^ x9_5 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_8;
    s0_4 = (float)x9_8 * 2.3283064365386963e-10f * 3.0f + 1.0f;
    m146c = s0_4;
    return s0_4;
}
}

namespace at_632660 {
struct C_632660_3;
struct C_632660;
struct C_632660_1;
struct C_632660_2;
struct C_632660_3 {
    void sub_0630a40(unsigned);
};
struct C_632660 {
    void f_632660();
    char _0[0x1040];
    C_632660_3 m1040;
    char _1041[0x41f];
    float m1460;
    char _1464[0x10];
    unsigned m1474;
    float m1478;
    char _147c[0x14];
    C_632660_1* m1490;
};
struct C_632660_1 {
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
struct C_632660_2 {
    float m0;
};
extern C_632660_2 data_1cc6e88;
void C_632660::f_632660() {
    float s0_2 = m1478 * data_1cc6e88.m0;
    m1460 = m1460 + s0_2;
    C_632660_1* x0_1 = m1490;
    if (x0_1->v23(0) >> 0 & 1) {
        *(unsigned*)&m1460 = m1474;
        m1040.sub_0630a40(4);
        return;
    }
}
}

namespace at_6326d0 {
struct C_6326d0;
struct C_6326d0_1;
struct C_6326d0_2;
struct C_6326d0 {
    void f_6326d0();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x44c];
    float m147c;
    char _1480[0x10];
    C_6326d0_1* m1490;
};
struct C_6326d0_1 {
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
struct C_6326d0_2 {
    void* m0;
    Owner* m8;
};
void C_6326d0::f_6326d0() {
    C_6326d0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_6326d0_2 fr0;
    x0_1 = m1490;
    fr0.m0 = m1020;
    x8_2 = m1028;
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
    m147c = 4.5f;
}
}

namespace at_6328b0 {
struct C_6328b0;
struct C_6328b0_1;
struct C_6328b0_2;
struct C_6328b0 {
    void f_6328b0();
    char _0[0x1030];
    void* m1030;
    Owner* m1038;
    char _1040[0x410];
    Wide m1450;
    char _1460[0x30];
    C_6328b0_1* m1490;
};
struct C_6328b0_1 {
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
struct C_6328b0_2 {
    void* m0;
    Owner* m8;
};
void C_6328b0::f_6328b0() {
    C_6328b0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_6328b0_2 fr0;
    x0_1 = m1490;
    fr0.m0 = m1030;
    x8_2 = m1038;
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
    put16(m1450, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_6329b0 {
struct C_6329b0_1;
struct C_6329b0;
struct C_6329b0_2;
struct C_6329b0_1 {
    void sub_0630a40(unsigned);
};
struct C_6329b0 {
    void f_6329b0();
    char _0[0x1040];
    C_6329b0_1 m1040;
    char _1041[0x44f];
    C_6329b0_2* m1490;
};
struct C_6329b0_2 {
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
void C_6329b0::f_6329b0() {
    if (m1490->v23(0) >> 0 & 1) {
        m1040.sub_0630a40(0);
        return;
    }
}
}

namespace at_633970 {
struct C_633970;
struct C_633970_1;
struct C_633970_2;
struct C_633970 {
    void f_633970(void* x1, void* x2);
    char _0[0x8];
    C_633970_1* m8;
};
struct C_633970_1 {
    char _0[0x14d0];
    C_633970_2* m14d0;
};
struct C_633970_2 {
    void sub_0131c80(void*, void*, unsigned);
};
void C_633970::f_633970(void* x1, void* x2) {
    m8->m14d0->sub_0131c80(x1, x2, 0);
}
}

namespace at_633a10 {
struct C_633a10;
struct C_633a10_1;
struct C_633a10_2;
struct C_633a10 {
    void f_633a10(void* x1, void* x2);
    char _0[0x8];
    C_633a10_1* m8;
};
struct C_633a10_1 {
    char _0[0x14d0];
    C_633a10_2* m14d0;
};
struct C_633a10_2 {
    void sub_0131560(void*, void*);
};
void C_633a10::f_633a10(void* x1, void* x2) {
    m8->m14d0->sub_0131560(x1, x2);
}
}

namespace at_633b40 {
struct C_633b40;
struct C_633b40_1;
struct C_633b40_2;
struct C_633b40_3;
struct C_633b40_4;
struct C_633b40 {
    void f_633b40(C_633b40_3* x1, void* x2, void* x3);
    char _0[0x8];
    C_633b40_4* m8;
};
struct C_633b40_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_633b40_2 {
    void sub_0131230(void*, void*, void*);
};
struct C_633b40_3 {
    unsigned short m0;
};
struct C_633b40_4 {
    char _0[0x14d0];
    C_633b40_2* m14d0;
};
void C_633b40::f_633b40(C_633b40_3* x1, void* x2, void* x3) {
    unsigned short frc_; C_633b40_1& frc = *(C_633b40_1*)&frc_;
    C_633b40_2* x0_1 = m8->m14d0;
    frc.m0 = x1->m0;
    x0_1->sub_0131230(&frc, x2, x3);
}
}

namespace at_633be0 {
struct C_633be0;
struct C_633be0_1;
struct C_633be0_2;
struct C_633be0 {
    unsigned long f_633be0();
    char _0[0x8];
    C_633be0_1* m8;
};
struct C_633be0_1 {
    char _0[0x14d0];
    C_633be0_2* m14d0;
};
struct C_633be0_2 {
    char _0[0xdb];
    unsigned char mdb;
};
unsigned long C_633be0::f_633be0() {
    return (unsigned long)(m8->m14d0->mdb == 0);
}
}

namespace at_633d50 {
struct C_633d50_0;
struct C_633d50_1;
struct C_633d50_0 {
    void* m0;
    Owner* m8;
};
struct C_633d50_1 {
    void* m0;
};
void sub_062ceb0(void*) noexcept;
void sub_0633e30(void*, void*);
LOCAL void f_633d50(C_633d50_0* x0, C_633d50_1* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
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
        sub_062ceb0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0633e30(x21_2, x1->m0);
        cw.on = false;
    }
    sub_062ceb0(x19_1);
}
}

namespace at_633e30 {
struct C_633e30_3;
struct C_633e30;
struct C_633e30_1;
struct C_633e30_2;
struct C_633e30_4;
struct C_633e30_3 {
    void sub_0630a40(unsigned);
};
struct C_633e30 {
    void f_633e30(C_633e30_2* x1);
    char _0[0x1040];
    C_633e30_3 m1040;
    char _1041[0xc];
    unsigned char m104d;
    char _104e[0x42e];
    unsigned m147c;
};
struct C_633e30_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
struct C_633e30_2 {
    char _0[0x158];
    C_633e30_4* m158;
};
struct C_633e30_4 {
    char _0[0x38];
    void* m38;
};
void C_633e30::f_633e30(C_633e30_2* x1) {
    C_633e30_1 fr0;
    if (m104d == 4) {
        fr0.sub_003ed00(x1->m158->m38);
        void* x8_4 = fr0.m0;
        Owner* x20_1 = fr0.m8;
        if (!isAlive(Copy((const void*)x8_4, (Owner*)x20_1))) {
            m147c = 0;
            m1040.sub_0630a40(5);
        }
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_634180 {
struct C_634180_1;
struct C_634180;
struct C_634180_1 {
    void sub_0630a40(unsigned);
};
struct C_634180 {
    void f_634180(bool p1, V4 q0);
    char _0[0x1040];
    C_634180_1 m1040;
    char _1041[0xc];
    unsigned char m104d;
    char _104e[0x42e];
    unsigned m147c;
};
void C_634180::f_634180(bool p1, V4 q0) {
    if (m104d != 4 || !(vGet((p1 ? vNeg(q0) : q0), 1) <= 0.5f)) {
        return;
    }
    C_634180_1* x8_5 = &m1040;
    m147c = 0;
    x8_5->sub_0630a40(5);
}
}

namespace at_6384d0 {
struct C_6384d0;
struct C_6384d0_1;
struct C_6384d0_2;
struct C_6384d0 {
    void sub_001de40();
    void sub_063a8f0();
    void f_6384d0();
    char _0[0x1450];
    C_6384d0_1* m1450;
    unsigned m1458;
};
struct C_6384d0_1 {
    char _0[0x8];
    C_6384d0_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_6384d0_2 {
    void sub_10e98c0(unsigned);
};
void C_6384d0::f_6384d0() {
    sub_063a8f0();
    C_6384d0_1* x8_1 = m1450;
    if (x8_1 && m1458 == x8_1->m130) {
        C_6384d0_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    sub_001de40();
}
}

namespace at_638af0 {
struct C_638af0_4;
struct C_638af0_3;
struct C_638af0;
struct C_638af0_1;
struct C_638af0_2;
struct C_638af0_5;
struct C_638af0_4 {
    void sub_0639440(unsigned);
};
struct C_638af0_3 {
};
struct C_638af0 {
    void f_638af0();
    char _0[0x80];
    C_638af0_1* m80;
    char _88[0x1d8];
    C_638af0_3 m260;
    char _261[0xd8f];
    C_638af0_4 mff0;
    char _ff1[0x337];
    C_638af0_2* m1328;
    char _1330[0x130];
    unsigned short m1460;
    unsigned short m1462;
    unsigned short m1464;
};
struct C_638af0_1 {
    void sub_0fb68e0(void*);
};
struct C_638af0_2 {
    C_638af0_5* m0;
};
struct C_638af0_5 {
    char _0[0xc0];
    void* mc0;
};
void sub_002c3a0(unsigned, unsigned, unsigned, unsigned);
void C_638af0::f_638af0() {
    C_638af0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    mff0.sub_0639440(0);
    C_638af0_2* x0_3 = m1328;
    void* x8_2 = x0_3->m0->mc0;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0_3);
    unsigned x2_1 = m1464;
    unsigned x1_3 = m1462;
    sub_002c3a0(m1460, x1_3, x2_1, 2);
}
}

namespace at_63a450 {
struct C_63a450_4;
struct C_63a450;
struct C_63a450_1;
struct C_63a450_2;
struct C_63a450_3;
struct C_63a450_5;
struct C_63a450_4 {
};
struct C_63a450 {
    void f_63a450() noexcept;
    char _0[0x1440];
    C_63a450_2* m1440;
    char _1448[0x8];
    C_63a450_4 m1450;
    char _1451[0x23];
    unsigned char m1474;
};
struct C_63a450_1 {
    void* m0;
    void* m8;
};
struct C_63a450_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_63a450_3 {
    C_63a450_5* sub_063a4d0(unsigned);
};
struct C_63a450_5 {
    void* m0;
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern C_63a450_3 data_1ba52a0;
void C_63a450::f_63a450() noexcept {
    C_63a450_1 fr0;
    C_63a450_2* x19_1 = m1440;
    void* x0_4 = data_1ba52a0.sub_063a4d0(m1474)->m0;
    fr0.m0 = x0_4;
    if (x0_4) {
        x0_4 = (void*)(__builtin_strlen((char*)x0_4));
    }
    fr0.m8 = x0_4;
    x19_1->sub_00aa9e0(&fr0, &m1450, 1.0f, 1.0f);
}
}

namespace at_63a8f0 {
struct C_63a8f0 {
    void f_63a8f0() noexcept;
    char _0[0x1460];
    unsigned short m1460;
    unsigned short m1462;
    unsigned short m1464;
    unsigned char m1466;
};
void sub_002c3a0(unsigned, unsigned, unsigned, unsigned);
void C_63a8f0::f_63a8f0() noexcept {
    unsigned x3_1 = m1466;
    unsigned x2_1 = m1464;
    unsigned x1_1 = m1462;
    sub_002c3a0(m1460, x1_1, x2_1, x3_1);
}
}

namespace at_63b050 {
struct C_63b050;
struct C_63b050_1;
struct C_63b050_2;
struct C_63b050_3;
struct C_63b050_4;
struct C_63b050_5;
struct C_63b050 {
    void f_63b050();
    char _0[0x130];
    void* m130;
    Owner* m138;
    char _140[0x1208];
    C_63b050_1* m1348;
    char _1350[0x18];
    void* m1368;
    Owner* m1370;
    void* m1378;
    Owner* m1380;
    void* m1388;
    Owner* m1390;
};
struct C_63b050_1 {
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* v33();
};
struct C_63b050_2 {
    void sub_1033cd0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_63b050_3 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_63b050_4 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_63b050_5 {
    void sub_1046550(void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
extern char data_16e7031;
extern char data_16e7fa8;
extern char data_16eb9c4;
void C_63b050::f_63b050() {
    C_63b050_1* x0_10;
    C_63b050_1* x0_2;
    C_63b050_1* x0_6;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x20_3;
    void* x21_1;
    Owner* x21_2;
    Owner* x22_1;
    Owner* x22_2;
    Owner* x22_3;
    Owner* x22_4;
    Owner* x22_5;
    Owner* x22_6;
    void* x8_11;
    void* x8_3;
    void* x8_7;
    Owner* x9_1;
    Owner* x9_3;
    Owner* x9_5;
    C_63b050_2 fr50;
    C_63b050_3 fr38;
    C_63b050_4 fr20;
    C_63b050_5 fr8;
    x21_1 = m130;
    x19_1 = m138;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c01_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr38.sub_1046550(x21_1, &data_16eb9c4);
    x0_2 = m1348;
    {
    auto c35_ = [&]() INLINE {
        Owner* x21_3e = fr38.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c35_)> c35{c35_, true};
    fr50.sub_1033cd0(&fr38, x0_2->v33());
    c35.on = false;
    }
    x8_3 = fr50.m0;
    x9_1 = fr50.m8;
    fr50.m0 = nullptr;
    fr50.m8 = nullptr;
    x22_1 = m1370;
    m1368 = x8_3;
    m1370 = x9_1;
    if (x22_1) {
        x22_1->__release_shared();
    }
    x22_2 = fr50.m8;
    if (x22_2) {
        x22_2->__release_shared();
    }
    x22_3 = fr38.m8;
    if (x22_3) {
        x22_3->__release_shared();
    }
    {
    auto c36_ = [&]() INLINE {
    };
    Guard<decltype(c36_)> c36{c36_, true};
    fr20.sub_1046550(x21_1, &data_16e7fa8);
    c36.on = false;
    }
    x0_6 = m1348;
    {
    auto c37_ = [&]() INLINE {
        Owner* x21_3e = fr20.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c37_)> c37{c37_, true};
    fr50.sub_1033cd0(&fr20, x0_6->v33());
    c37.on = false;
    }
    x8_7 = fr50.m0;
    x9_3 = fr50.m8;
    fr50.m0 = nullptr;
    fr50.m8 = nullptr;
    x22_4 = m1380;
    m1378 = x8_7;
    m1380 = x9_3;
    if (x22_4) {
        x22_4->__release_shared();
    }
    x22_5 = fr50.m8;
    if (x22_5) {
        x22_5->__release_shared();
    }
    x22_6 = fr20.m8;
    if (x22_6) {
        x22_6->__release_shared();
    }
    {
    auto c38_ = [&]() INLINE {
    };
    Guard<decltype(c38_)> c38{c38_, true};
    fr8.sub_1046550(x21_1, &data_16e7031);
    c38.on = false;
    }
    x0_10 = m1348;
    {
    auto c39_ = [&]() INLINE {
        Owner* x21_3e = fr8.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c39_)> c39{c39_, true};
    fr50.sub_1033cd0(&fr8, x0_10->v33());
    c39.on = false;
    }
    c01.on = false;
    }
    x8_11 = fr50.m0;
    x9_5 = fr50.m8;
    fr50.m0 = nullptr;
    fr50.m8 = nullptr;
    x21_2 = m1390;
    m1388 = x8_11;
    m1390 = x9_5;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x20_2 = fr50.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr8.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_63b4d0 {
struct C_63b4d0_3;
struct C_63b4d0;
struct C_63b4d0_1;
struct C_63b4d0_2;
struct C_63b4d0_3 {
};
struct C_63b4d0 {
    void f_63b4d0();
    char _0[0x1338];
    C_63b4d0_3 m1338;
    char _1339[0x5f];
    void* m1398;
    Owner* m13a0;
};
struct C_63b4d0_1 {
    void sub_01769b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_63b4d0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c81f8;
void C_63b4d0::f_63b4d0() {
    C_63b4d0_1 fr10;
    C_63b4d0_2 fr0;
    fr0.m0 = &data_16c81f8;
    fr0.m8 = 17;
    fr10.sub_01769b0(this, &fr0, &m1338);
    void* x8_4 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m13a0;
    m1398 = x8_4;
    m13a0 = x9_2;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_63c4a0 {
struct C_63c4a0_0;
struct C_63c4a0_1;
struct C_63c4a0_0 {
    void sub_063f6f0(void*);
    void sub_063f760(void*);
    char _0[0x20];
    C_63c4a0_1* m20;
    char _28[0x8];
};
struct C_63c4a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* f_63c4a0(void* x0, void* x1) {
    C_63c4a0_0 fr0;
    fr0.sub_063f6f0(x1);
    fr0.sub_063f760(x0);
    C_63c4a0_1* x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    return x0;
}
}

namespace at_63cc80 {
struct C_63cc80_6;
struct C_63cc80_7;
struct C_63cc80;
struct C_63cc80_1;
struct C_63cc80_2;
struct C_63cc80_3;
struct C_63cc80_4;
struct C_63cc80_5;
struct C_63cc80_6 {
};
struct C_63cc80_7 {
};
struct C_63cc80 {
    void sub_0e3ecc0(void*, unsigned, unsigned, void*, void*, float, float);
    void f_63cc80();
    char _0[0x138];
    Owner* m138;
    char _140[0x70];
    C_63cc80_6 m1b0;
    char _1b1[0xe3f];
    C_63cc80_7 mff0;
    char _ff1[0x357];
    void* m1348;
    Owner* m1350;
    char _1358[0x50];
    C_63cc80_1* m13a8;
    char _13b0[0x38];
    void* m13e8;
    Owner* m13f0;
};
struct C_63cc80_1 {
    char _0[0xd0];
    void* md0;
    Owner* md8;
};
struct C_63cc80_2 {
    float sub_0e3ea00(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_63cc80_3 {
    void* m0;
    Owner* m8;
};
struct C_63cc80_4 {
    void* m0;
    unsigned long m8;
};
struct C_63cc80_5 {
    void* m0;
    Owner* m8;
};
extern char data_16cedd5;
extern char data_16d9154;
extern char data_16dffb7;
void C_63cc80::f_63cc80() {
    Owner* x19_1;
    Owner* x20_2;
    Owner* x21_1;
    Owner* x21_1a;
    Owner* x21_2;
    Owner* x21_3;
    Owner* x21_4;
    Owner* x21_5;
    void* x2_1;
    void* x4_1;
    void* x8_1;
    C_63cc80_1* x8_17;
    void* x8_6;
    void* x8_9;
    void* x9_11;
    Owner* x9_3;
    C_63cc80_2 fr30;
    C_63cc80_3 fr20;
    C_63cc80_4 fr10;
    C_63cc80_5 fr0;
    x19_1 = m138;
    if (x19_1) {
        x19_1->__add_shared();
    }
    x8_1 = m1348;
    x21_1 = m1350;
    x2_1 = &m1b0;
    fr20.m0 = x8_1;
    fr20.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    fr10.m0 = &data_16cedd5;
    x4_1 = &mff0;
    fr10.m8 = 17;
    {
    auto c01_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    {
    auto c10_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr30.sub_0e3ea00(this, x2_1, &fr20, x4_1, &fr10);
    c10.on = false;
    }
    x8_6 = fr30.m0;
    x9_3 = fr30.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    x21_2 = m13f0;
    m13e8 = x8_6;
    m13f0 = x9_3;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x21_3 = fr30.m8;
    if (x21_3) {
        x21_3->__release_shared();
    }
    x21_4 = fr20.m8;
    if (x21_4) {
        x21_4->__release_shared();
    }
    x8_9 = m13e8;
    x21_1a = m13f0;
    fr0.m0 = x8_9;
    fr0.m8 = x21_1a;
    if (x21_1a) {
        x21_1a->__add_shared();
    }
    fr30.m0 = &data_16dffb7;
    fr30.m8 = (Owner*)10;
    fr10.m0 = &data_16d9154;
    fr10.m8 = 18;
    {
    auto c11_ = [&]() INLINE {
        if (x21_1a) {
            x21_1a->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0e3ecc0(&fr0, 1, 0, &fr30, &fr10, 1.0f, 0.10000000149011612f);
    c11.on = false;
    }
    c01.on = false;
    }
    if (x21_1a) {
        x21_1a->__release_shared();
    }
    x8_17 = m13a8;
    x9_11 = m13e8;
    x20_2 = m13f0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    x21_5 = x8_17->md8;
    x8_17->md0 = x9_11;
    x8_17->md8 = x20_2;
    if (x21_5) {
        x21_5->__release_shared();
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_63d020 {
struct C_63d020_0;
struct C_63d020_1;
struct C_63d020_2;
struct C_63d020_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_63d020_1* m20;
    char _28[0x8];
};
struct C_63d020_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_63d020_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba5578;
void f_63d020(void* x0, C_63d020_2* x1) {
    C_63d020_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba5578;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_63d020_1*)&fr0;
    fr0.sub_0120150(x0);
    C_63d020_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_63d0e0 {
struct C_63d0e0_0;
struct C_63d0e0_1;
struct C_63d0e0_2;
struct C_63d0e0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_63d0e0_1* m20;
    char _28[0x8];
};
struct C_63d0e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_63d0e0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba5530;
void f_63d0e0(void* x0, C_63d0e0_2* x1) {
    C_63d0e0_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba5530;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_63d0e0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_63d0e0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_63d1a0 {
struct C_63d1a0_0;
struct C_63d1a0_1;
struct C_63d1a0_2;
struct C_63d1a0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_63d1a0_1* m20;
    char _28[0x8];
};
struct C_63d1a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_63d1a0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba54e8;
void f_63d1a0(void* x0, C_63d1a0_2* x1) {
    C_63d1a0_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba54e8;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_63d1a0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_63d1a0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_63d2a0 {
struct C_63d2a0_0;
struct C_63d2a0_1;
struct C_63d2a0_2;
struct C_63d2a0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_63d2a0_1 {
    void sub_063e1a0(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_63d2a0_0* m20;
    char _28[0x8];
};
struct C_63d2a0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba54a0;
void f_63d2a0(void* x0, C_63d2a0_2* x1) {
    C_63d2a0_0* x0_2p;
    Owner* x19_1;
    void* x9_1;
    C_63d2a0_1 fr0;
    x9_1 = x1->m0;
    x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba54a0;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_63d2a0_0*)&fr0;
    fr0.sub_063e1a0(x0);
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_63e740 {
struct C_63e740_3;
struct C_63e740_0;
struct C_63e740_1;
struct C_63e740_2;
struct C_63e740_3 {
};
struct C_63e740_0 {
    char _0[0xff0];
    C_63e740_3 mff0;
    char _ff1[0x407];
    C_63e740_1* m13f8;
};
struct C_63e740_1 {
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
struct C_63e740_2 {
    C_63e740_0* m0;
    Owner* m8;
};
void sub_0636d60(void*);
void sub_0639440(void*, unsigned);
LOCAL void f_63e740(C_63e740_2* x0, unsigned p1) {
    Owner* x19_1;
    C_63e740_0* x21_2;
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
        sub_0639440(&x21_2->mff0, p1);
        if ((p1 & 255) == 8) {
            C_63e740_1* x0_4 = x21_2->m13f8;
            bool x8_3 = isActive((const void*)x0_4);
            x0_4->m40 = x0_4->m40 & 0xfffffffe;
            if (x8_3 != isActive((const void*)x0_4)) {
                [&]() INLINE noexcept { x0_4->v10(); }();
            }
        }
    }
    sub_0636d60(x19_1);
}
}

namespace at_63eff0 {
struct C_63eff0_0;
struct C_63eff0_1;
struct C_63eff0_2;
struct C_63eff0_3;
struct C_63eff0_0 {
    char _0[0x13b8];
    C_63eff0_1* m13b8;
    char _13c0[0x70];
    void* m1430;
    void* m1438;
    char _1440[0x30];
    short m1470;
    short m1472;
};
struct C_63eff0_1 {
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
struct C_63eff0_2 {
    C_63eff0_0* m0;
    Owner* m8;
};
struct C_63eff0_3 {
    void* m0;
    void* m8;
};
void sub_0636d60(void*);
LOCAL void f_63eff0(C_63eff0_2* x0, C_63eff0_3* x1) {
    Owner* x19_1;
    C_63eff0_0* x21_2;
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
        x21_2->m1438 = x1->m8;
        x21_2->m1430 = x1->m0;
        unsigned x8_4 = (unsigned)x21_2->m1470;
        unsigned x9_5 = (unsigned)x21_2->m1472;
        if ((int)x8_4 < (int)x9_5) {
            x8_4 = x8_4 + 1;
            x21_2->m1470 = x8_4;
        }
        if ((int)(short)x8_4 >= (int)x9_5) {
            C_63eff0_1* x0_3 = x21_2->m13b8;
            x0_3->v21(0);
        }
    }
    sub_0636d60(x19_1);
}
}

}
// family 0x0630090 _ZN3per9at_6300908C_6300908f_630090Ev
// family 0x0631f70 _ZN3per9at_631f708C_631f708f_631f70Ev
// family 0x06320c0 _ZN3per9at_6320c08C_6320c08f_6320c0Ev
// family 0x0632230 _ZN3per9at_6322308C_6322308f_632230Ev
// family 0x06322d0 _ZN3per9at_6322d08C_6322d08f_6322d0Ev
// family 0x0632660 _ZN3per9at_6326608C_6326608f_632660Ev
// family 0x06326d0 _ZN3per9at_6326d08C_6326d08f_6326d0Ev
// family 0x06328b0 _ZN3per9at_6328b08C_6328b08f_6328b0Ev
// family 0x06329b0 _ZN3per9at_6329b08C_6329b08f_6329b0Ev
// family 0x0633970 _ZN3per9at_6339708C_6339708f_633970EPvS2_
// family 0x0633a10 _ZN3per9at_633a108C_633a108f_633a10EPvS2_
// family 0x0633b40 _ZN3per9at_633b408C_633b408f_633b40EPNS0_10C_633b40_3EPvS4_
// family 0x0633be0 _ZN3per9at_633be08C_633be08f_633be0Ev
// family 0x0633d50 _ZN3per9at_633d508f_633d50EPNS0_10C_633d50_0EPNS0_10C_633d50_1E
// family 0x0633e30 _ZN3per9at_633e308C_633e308f_633e30EPNS0_10C_633e30_2E
// family 0x0634180 _ZN3per9at_6341808C_6341808f_634180EbDv4_f
// family 0x06384d0 _ZN3per9at_6384d08C_6384d08f_6384d0Ev
// family 0x0638af0 _ZN3per9at_638af08C_638af08f_638af0Ev
// family 0x063a450 _ZN3per9at_63a4508C_63a4508f_63a450Ev
// family 0x063a8f0 _ZN3per9at_63a8f08C_63a8f08f_63a8f0Ev
// family 0x063b050 _ZN3per9at_63b0508C_63b0508f_63b050Ev
// family 0x063b4d0 _ZN3per9at_63b4d08C_63b4d08f_63b4d0Ev
// family 0x063c4a0 _ZN3per9at_63c4a08f_63c4a0EPvS1_
// family 0x063cc80 _ZN3per9at_63cc808C_63cc808f_63cc80Ev
// family 0x063d020 _ZN3per9at_63d0208f_63d020EPvPNS0_10C_63d020_2E
// family 0x063d0e0 _ZN3per9at_63d0e08f_63d0e0EPvPNS0_10C_63d0e0_2E
// family 0x063d1a0 _ZN3per9at_63d1a08f_63d1a0EPvPNS0_10C_63d1a0_2E
// family 0x063d2a0 _ZN3per9at_63d2a08f_63d2a0EPvPNS0_10C_63d2a0_2E
// family 0x063e740 _ZN3per9at_63e7408f_63e740EPNS0_10C_63e740_2Ej
// family 0x063eff0 _ZN3per9at_63eff08f_63eff0EPNS0_10C_63eff0_2EPNS0_10C_63eff0_3E
