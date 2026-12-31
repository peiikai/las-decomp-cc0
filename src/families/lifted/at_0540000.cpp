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
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_5402a0 {
struct C_5402a0;
struct C_5402a0_2;
struct C_5402a0_1;
struct C_5402a0 {
    void f_5402a0(void* x1);
    char _0[0x8];
    C_5402a0_1* m8;
};
struct C_5402a0_2 {
    void sub_0f9ec50(void*);
};
struct C_5402a0_1 {
    char _0[0x1690];
    C_5402a0_2 m1690;
};
void C_5402a0::f_5402a0(void* x1) {
    m8->m1690.sub_0f9ec50(x1);
}
}

namespace at_547c50 {
struct C_547c50_6;
struct C_547c50;
struct C_547c50_1;
struct C_547c50_2;
struct C_547c50_3;
struct C_547c50_4;
struct C_547c50_5;
struct C_547c50_6 {
    void sub_0547da0(unsigned);
};
struct C_547c50 {
    void f_547c50();
    char _0[0x80];
    C_547c50_2* m80;
    char _88[0x3c];
    float mc4;
    char _c8[0x4];
    float mcc;
    char _d0[0x4];
    float md4;
    char _d8[0xfa8];
    C_547c50_3* m1080;
    char _1088[0x8];
    C_547c50_4* m1090;
    char _1098[0x18];
    C_547c50_5* m10b0;
    char _10b8[0x38];
    C_547c50_6 m10f0;
};
struct C_547c50_1 {
    V4 m0;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_547c50_2 {
    void sub_0fb68e0(void*);
};
struct C_547c50_3 {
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
struct C_547c50_4 {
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
    virtual V4 v21(unsigned);
};
struct C_547c50_5 {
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
void C_547c50::f_547c50() {
    C_547c50_1 fr0;
    m1080->v21(1);
    m1090->v21(1);
    fr0.m0 = vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, mc4), 1, mcc), 2, md4);
    void* x9_1 = *(void**)&nn::util::Quaternion::ConstantIdentity;
    fr0.m18 = *(void**)((char*)&nn::util::Quaternion::ConstantIdentity + 8);
    fr0.m10 = x9_1;
    void* x8_13 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m20 = *(void**)&nn::util::Vector3f::ConstantOne;
    fr0.m28 = x8_13;
    C_547c50_2* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb68e0(&fr0);
    }
    m10b0->v24();
    m10f0.sub_0547da0(0);
}
}

namespace at_547d10 {
struct C_547d10;
struct C_547d10_1;
struct C_547d10_2;
struct C_547d10_3;
struct C_547d10 {
    unsigned long sub_0544150(void*, void*) noexcept;
    unsigned long f_547d10(void* x1, C_547d10_2* x2) noexcept;
    char _0[0x14d0];
    C_547d10_1* m14d0;
};
struct C_547d10_1 {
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
struct C_547d10_2 {
    char _0[0x20];
    C_547d10_3* m20;
};
struct C_547d10_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned long C_547d10::f_547d10(void* x1, C_547d10_2* x2) noexcept {
    if (x2->m20->md == 8) {
        C_547d10_1* x0_1 = m14d0;
        bool x8_3 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_3 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
    }
    return sub_0544150(x1, x2) & 65535;
}
}

namespace at_548e00 {
struct C_548e00_4;
struct C_548e00;
struct C_548e00_1;
struct C_548e00_2;
struct C_548e00_3;
struct C_548e00_4 {
};
struct C_548e00 {
    void f_548e00();
    char _0[0x1000];
    C_548e00_1* m1000;
    char _1008[0x48];
    void* m1050;
    Owner* m1058;
    char _1060[0x400];
    C_548e00_4 m1460;
    char _1461[0x33];
    unsigned m1494;
    float m1498;
    char _149c[0x34];
    C_548e00_2* m14d0;
};
struct C_548e00_1 {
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
    virtual bool v19(void*);
};
struct C_548e00_2 {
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
struct C_548e00_3 {
    void* m0;
    Owner* m8;
};
void C_548e00::f_548e00() {
    C_548e00_1* x0_1;
    C_548e00_2* x0_3;
    C_548e00_1* x0_4;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_10;
    unsigned x9_11;
    unsigned x9_12;
    unsigned x9_13;
    C_548e00_3 fr0;
    x0_1 = m1000;
    x1_1 = m1050;
    if (!x0_1->v19(x1_1)) {
        x0_4 = m1000;
        fr0.m0 = m1050;
        x8_10 = m1058;
        fr0.m8 = x8_10;
        if (x8_10) {
            x8_10->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    m1494 = 0;
    m1498 = 0.25f;
    x9_11 = randomNext() % 121 + 60;
    x0_3 = m14d0;
    timerStart(&m1460, x9_11);
    x9_12 = x0_3->m40;
    if ((x9_12 & 1073741847) != 23) {
        x9_13 = x9_12 | 1;
        x0_3->m40 = x9_13;
        if ((x9_13 & 1073741847) == 23) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
}
}

namespace at_548fd0 {
struct C_548fd0_1;
struct C_548fd0;
struct C_548fd0_1 {
    void sub_0547da0(unsigned);
};
struct C_548fd0 {
    void f_548fd0();
    char _0[0x10f0];
    C_548fd0_1 m10f0;
    char _10f1[0x373];
    short m1464;
    short m1466;
};
void C_548fd0::f_548fd0() {
    if ((int)m1464 < (int)m1466) {
        return;
    }
    m10f0.sub_0547da0(1);
}
}

namespace at_549010 {
struct C_549010_4;
struct C_549010;
struct C_549010_1;
struct C_549010_2;
struct C_549010_3;
struct C_549010_4 {
};
struct C_549010 {
    void sub_054b690();
    void f_549010();
    char _0[0x1000];
    C_549010_1* m1000;
    char _1008[0x58];
    void* m1060;
    Owner* m1068;
    char _1070[0x3f0];
    C_549010_4 m1460;
    char _1461[0x33];
    float m1494;
    float m1498;
    char _149c[0x8];
    unsigned m14a4;
    float m14a8;
    char _14ac[0x24];
    C_549010_2* m14d0;
};
struct C_549010_1 {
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
    virtual bool v19(void*);
};
struct C_549010_2 {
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
struct C_549010_3 {
    void* m0;
    Owner* m8;
};
void C_549010::f_549010() {
    C_549010_1* x0_1;
    C_549010_2* x0_4;
    C_549010_1* x0_5;
    void* x1_1;
    Owner* x20_3;
    unsigned x8_12;
    unsigned x8_13;
    unsigned x8_14;
    Owner* x8_17;
    C_549010_3 fr0;
    x0_1 = m1000;
    x1_1 = m1060;
    if (!x0_1->v19(x1_1)) {
        x0_5 = m1000;
        fr0.m0 = m1060;
        x8_17 = m1068;
        fr0.m8 = x8_17;
        if (x8_17) {
            x8_17->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_4e = fr0.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_3 = fr0.m8;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    sub_054b690();
    m1494 = 0.03f;
    m1498 = 0.15f;
    m14a4 = 238609280;
    m14a8 = 0.5f;
    x8_12 = randomNext() % 41 + 300;
    x0_4 = m14d0;
    timerStart(&m1460, x8_12);
    x8_13 = x0_4->m40;
    if ((x8_13 & 1073741847) != 23) {
        x8_14 = x8_13 | 1;
        x0_4->m40 = x8_14;
        if ((x8_14 & 1073741847) == 23) {
            [&]() INLINE noexcept { x0_4->v10(); }();
        }
    }
}
}

namespace at_5491f0 {
struct C_5491f0_4;
struct C_5491f0;
struct C_5491f0_1;
struct C_5491f0_2;
struct C_5491f0_3;
struct C_5491f0_4 {
    void sub_0547da0(unsigned) noexcept;
};
struct C_5491f0 {
    unsigned sub_054b610() noexcept;
    void sub_054b690() noexcept;
    void f_5491f0() noexcept;
    char _0[0x80];
    C_5491f0_3* m80;
    char _88[0x1068];
    C_5491f0_4 m10f0;
    char _10f1[0x373];
    short m1464;
    short m1466;
    char _1468[0x34];
    unsigned m149c;
    unsigned m14a0;
    char _14a4[0x1c];
    V4 m14c0;
};
struct C_5491f0_1 {
    V4 m0;
};
struct C_5491f0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_5491f0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5491f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_5491f0_1 data_1cc6e10;
void C_5491f0::f_5491f0() noexcept {
    C_5491f0_1* x8_2;
    unsigned x8_3;
    C_5491f0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m14c0, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_5491f0_2 fr8;
        fr8.m0 = 0;
        fr8.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = fr8.m0;
    } else {
        x8_3 = m149c;
    }
    m14a0 = x8_3;
    if ((int)m1464 < (int)m1466) {
        if (sub_054b610() >> 0 & 1) {
            sub_054b690();
        }
    } else {
        m10f0.sub_0547da0(0);
    }
}
}

namespace at_5492d0 {
struct C_5492d0;
struct C_5492d0_1;
struct C_5492d0_2;
struct C_5492d0 {
    void f_5492d0();
    char _0[0x1000];
    C_5492d0_1* m1000;
    char _1008[0x48];
    void* m1050;
    Owner* m1058;
    char _1060[0x434];
    unsigned m1494;
    float m1498;
};
struct C_5492d0_1 {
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
struct C_5492d0_2 {
    void* m0;
    Owner* m8;
};
void C_5492d0::f_5492d0() {
    C_5492d0_1* x0_1;
    C_5492d0_1* x0_3;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_5;
    C_5492d0_2 fr0;
    x0_1 = m1000;
    x1_1 = m1050;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1000;
        fr0.m0 = m1050;
        x8_5 = m1058;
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
    }
    m1494 = 0;
    m1498 = 0.25f;
}
}

namespace at_549440 {
struct C_549440 {
    void f_549440();
    char _0[0x14f0];
    void* m14f0;
    Owner* m14f8;
    char _1500[0x18];
    void* m1518;
    Owner* m1520;
    unsigned m1528;
};
void C_549440::f_549440() {
    Owner* x20_1 = m1520;
    m1518 = nullptr;
    m1520 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m14f8;
    m14f0 = nullptr;
    m14f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    unsigned x8_1 = m1528;
    m1528 = x8_1 + 1 - (((int)(x8_1 + 1) < 0 ? x8_1 + 4 : x8_1 + 1) & 0xfffffffc);
}
}

namespace at_54a360 {
struct C_54a360_0;
struct C_54a360_1;
struct C_54a360_2;
struct C_54a360_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_54a360_1* m20;
    char _28[0x8];
};
struct C_54a360_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_54a360_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b96dc8;
void f_54a360(void* x0, C_54a360_2* x1) {
    C_54a360_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1b96dc8;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_54a360_1*)&fr0;
    fr0.sub_0120150(x0);
    C_54a360_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_54b510 {
struct C_54b510;
struct C_54b510_1;
struct C_54b510_2;
struct C_54b510_3;
struct C_54b510 {
    void f_54b510();
    C_54b510_2* m0;
    Owner* m8;
};
struct C_54b510_1 {
    void sub_0542ad0();
};
struct C_54b510_2 {
    char _0[0x250];
    C_54b510_3* m250;
};
struct C_54b510_3 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
LOCAL void C_54b510::f_54b510() {
    C_54b510_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_54b510_1* x0_2 = (C_54b510_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_54b510_2* x8_1 = m0;
            if (x8_1) {
                C_54b510_3* x0_3 = x8_1->m250;
                if (x0_3 && x0_3->m78 != 4) {
                    x0_3->sub_0022df0(nullptr);
                }
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0542ad0();
}
}

namespace at_54b5f0 {
struct C_54b5f0;
struct C_54b5f0_1;
struct C_54b5f0_3;
struct C_54b5f0_2;
struct C_54b5f0 {
    void f_54b5f0(void* x1, C_54b5f0_1* x2);
    char _0[0x8];
    C_54b5f0_2* m8;
};
struct C_54b5f0_1 {
    unsigned char m0;
};
struct C_54b5f0_3 {
    void sub_0547da0(unsigned);
};
struct C_54b5f0_2 {
    char _0[0x10f0];
    C_54b5f0_3 m10f0;
};
void C_54b5f0::f_54b5f0(void* x1, C_54b5f0_1* x2) {
    m8->m10f0.sub_0547da0(x2->m0);
}
}

namespace at_54b610 {
struct C_54b610;
struct C_54b610_1;
struct C_54b610_2;
struct C_54b610 {
    unsigned f_54b610() noexcept;
    char _0[0x80];
    C_54b610_2* m80;
    char _88[0x1438];
    V4 m14c0;
};
struct C_54b610_1 {
    V4 m0;
};
struct C_54b610_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_54b610_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_54b610_1 data_1cc6e10;
unsigned C_54b610::f_54b610() noexcept {
    C_54b610_1* x8_2;
    C_54b610_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m14c0);
    return vGet(vDot(q0_2, q0_2), 0) < 0.5625f;
}
}

}
// family 0x05402a0 _ZN3per9at_5402a08C_5402a08f_5402a0EPv
// family 0x0547c50 _ZN3per9at_547c508C_547c508f_547c50Ev
// family 0x0547d10 _ZN3per9at_547d108C_547d108f_547d10EPvPNS0_10C_547d10_2E
// family 0x0548e00 _ZN3per9at_548e008C_548e008f_548e00Ev
// family 0x0548fd0 _ZN3per9at_548fd08C_548fd08f_548fd0Ev
// family 0x0549010 _ZN3per9at_5490108C_5490108f_549010Ev
// family 0x05491f0 _ZN3per9at_5491f08C_5491f08f_5491f0Ev
// family 0x05492d0 _ZN3per9at_5492d08C_5492d08f_5492d0Ev
// family 0x0549440 _ZN3per9at_5494408C_5494408f_549440Ev
// family 0x054a360 _ZN3per9at_54a3608f_54a360EPvPNS0_10C_54a360_2E
// family 0x054b510 _ZN3per9at_54b5108C_54b5108f_54b510Ev
// family 0x054b5f0 _ZN3per9at_54b5f08C_54b5f08f_54b5f0EPvPNS0_10C_54b5f0_1E
// family 0x054b610 _ZN3per9at_54b6108C_54b6108f_54b610Ev
