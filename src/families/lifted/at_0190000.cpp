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
#include "actor/single.h"
#include "actor/vec_set.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitX; static char ConstantZero; };
}}

namespace per {
namespace at_1901b0 {
struct C_1901b0;
struct C_1901b0_1;
struct C_1901b0_2;
struct C_1901b0_3;
struct C_1901b0 {
    void f_1901b0(void* x1);
    C_1901b0_2* m0;
};
struct C_1901b0_1 {
    void sub_018fbb0(void*);
    void* m0;
    C_1901b0_3* m8;
};
struct C_1901b0_2 {
    unsigned long m0;
};
struct C_1901b0_3 {
    void sub_018f590();
};
void C_1901b0::f_1901b0(void* x1) {
    C_1901b0_1 fr0;
    fr0.sub_018fbb0(x1);
    if (fr0.m0) {
        C_1901b0_2* x8_2 = m0;
        x8_2->m0 = x8_2->m0 + 1;
    }
    fr0.m8->sub_018f590();
}
}

namespace at_190970 {
struct C_190970_0;
struct C_190970_1;
struct C_190970_2;
struct C_190970_3;
struct C_190970_0 {
    void sub_0190a40(void*);
    C_190970_1* m0;
    C_190970_2* m8;
};
struct C_190970_1 {
    char _0[0x2a8];
    C_190970_3* m2a8;
};
struct C_190970_2 {
    void sub_00410b0();
};
struct C_190970_3 {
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
void f_190970(void* x0) {
    C_190970_0 fr0;
    fr0.sub_0190a40(x0);
    C_190970_1* x8_1 = fr0.m0;
    C_190970_2* x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        C_190970_3* x0_2 = fr0.m0->m2a8;
        x0_2->v21(1);
    }
    fr0.m8->sub_00410b0();
}
}

namespace at_190b50 {
struct C_190b50;
struct C_190b50_1;
struct C_190b50_2;
struct C_190b50 {
    void sub_0199d30(unsigned, void*);
    void f_190b50();
};
struct C_190b50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_190b50_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_190b50_1* m20;
    char _28[0x8];
};
extern char data_1b63cb0;
void C_190b50::f_190b50() {
    C_190b50_1* x0_1p;
    C_190b50_2 fr0;
    fr0.m0 = &data_1b63cb0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_190b50_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_190b50_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0199d30(37, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_193b30 {
struct C_193b30_6;
struct C_193b30;
struct C_193b30_1;
struct C_193b30_2;
struct C_193b30_3;
struct C_193b30_4;
struct C_193b30_5;
struct C_193b30_6 {
};
struct C_193b30 {
    void sub_01943e0() noexcept;
    void sub_0194440() noexcept;
    void f_193b30() noexcept;
    char _0[0x260];
    C_193b30_6 m260;
    char _261[0x7];
    float m268;
    char _26c[0xec4];
    V4 m1130;
};
struct C_193b30_1 {
    char _0[0x208];
    void* m208;
};
struct C_193b30_2 {
    char _0[0x20];
    V4 m20;
    V4 m30;
};
struct C_193b30_3 {
    void sub_001b730(void*);
    C_193b30_1* m0;
    Owner* m8;
};
struct C_193b30_4 {
    C_193b30_2* m0;
    Owner* m8;
};
struct C_193b30_5 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
void lib_placedv_4(void*, void*, void*) __asm__("placedv:4");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_193b30::f_193b30() noexcept {
    V4 q0_1;
    V4 q1_1;
    void* x0_2;
    Owner* x20_2;
    Owner* x20_3;
    C_193b30_1* x8_2;
    C_193b30_2* x8_5;
    C_193b30_3 fr20;
    C_193b30_4 fr10;
    fr20.sub_001b730(((C_193b30_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr20.m0;
    if (x8_2) {
        x0_2 = x8_2->m208;
        if (x0_2) {
            auto cw_ = [&]() INLINE {
                Owner* x20_4e = fr20.m8;
                if (x20_4e) {
                    x20_4e->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            put<4, unsigned long>(&fr10, x0_2, (unsigned long)&m260);
            cw.on = false;
            x8_5 = fr10.m0;
            if (x8_5) {
                q0_1 = x8_5->m20;
                q1_1 = x8_5->m30;
                m1130 = vPut(vMix(vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne((vGet(q0_1, 0) + vGet(q1_1, 0)) * 0.5f), 4, 1, 2, 3), vOne((vGet(q0_1, 1) + vGet(q1_1, 1)) * 0.5f), 0, 4, 2, 3), 2, m268);
            }
        } else {
            fr10.m0 = nullptr;
            fr10.m8 = nullptr;
        }
        x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x20_3 = fr20.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_01943e0();
    sub_0194440();
}
}

namespace at_1943e0 {
struct C_1943e0_1;
struct C_1943e0_2;
struct C_1943e0;
struct C_1943e0_1 {
    void sub_018f990(unsigned);
};
struct C_1943e0_2 {
    void sub_0194850();
};
struct C_1943e0 {
    void f_1943e0() noexcept;
    char _0[0x1134];
    float m1134;
    char _1138[0x590];
    C_1943e0_1 m16c8;
    char _16c9[0x17];
    float m16e0;
    float m16e4;
    C_1943e0_2 m16e8;
};
void C_1943e0::f_1943e0() noexcept {
    m16c8.sub_018f990(2);
    m16e8.sub_0194850();
    float s0_1 = m1134;
    m16e0 = s0_1 + 3.0f;
    m16e4 = s0_1 + -3.5f;
}
}

namespace at_194440 {
struct C_194440_1;
struct C_194440_2;
struct C_194440;
struct C_194440_1 {
    void sub_01944a0();
};
struct C_194440_2 {
    void sub_0194520();
};
struct C_194440 {
    void f_194440() noexcept;
    char _0[0x1130];
    void* m1130;
    void* m1138;
    char _1140[0x5c0];
    C_194440_1 m1700;
    char _1701[0x17];
    C_194440_2 m1718;
    char _1719[0x17];
    void* m1730;
    void* m1738;
};
void C_194440::f_194440() noexcept {
    m1700.sub_01944a0();
    m1718.sub_0194520();
    m1738 = m1138;
    m1730 = m1130;
    *(V4*)((char*)this + 5936) = vAdd(*(V4*)((char*)this + 5936), vMake(-8.0f, 8.0f, 0.0f, 0.0f));
}
}

namespace at_195bf0 {
struct C_195bf0;
struct C_195bf0_1;
struct C_195bf0_2;
struct C_195bf0 {
    void sub_0195c90(void*);
    void f_195bf0();
};
struct C_195bf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_195bf0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_195bf0_1* m20;
    char _28[0x8];
};
extern char data_1b63448;
void C_195bf0::f_195bf0() {
    C_195bf0_1* x0_1p;
    C_195bf0_2 fr0;
    fr0.m0 = &data_1b63448;
    fr0.m8 = nullptr;
    fr0.m20 = (C_195bf0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_195bf0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0195c90(&fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_195c90 {
struct C_195c90_6;
struct C_195c90;
struct C_195c90_1;
struct C_195c90_2;
struct C_195c90_3;
struct C_195c90_4;
struct C_195c90_5;
struct C_195c90_6 {
};
struct C_195c90 {
    unsigned sub_018b750();
    unsigned sub_018b850();
    void f_195c90(C_195c90_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_195c90_6 m130;
};
struct C_195c90_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_195c90_4* m20;
    char _28[0x8];
};
struct C_195c90_2 {
    char _0[0x20];
    C_195c90_3* m20;
};
struct C_195c90_3 {
    virtual void v0();
    virtual void v1();
    virtual C_195c90_4* v2();
    virtual void v3(void*);
};
struct C_195c90_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_195c90_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cae1a0;
void C_195c90::f_195c90(C_195c90_5* x1) {
    C_195c90_1 fr0;
    if (sub_018b750() >> 0 & 1 && sub_018b850() >> 0 & 1) {
        m120 = 37;
        void* x19_2 = &m130;
        C_195c90_2* x8_3 = (C_195c90_2*)(!x1->m20 ? (char*)&data_1cae1a0 : (char*)x1);
        C_195c90_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_195c90_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_195c90_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_1962f0 {
struct C_1962f0_2;
struct C_1962f0;
struct C_1962f0_1;
struct C_1962f0_2 {
    void sub_0196310(unsigned);
};
struct C_1962f0 {
    void f_1962f0(void* x1, C_1962f0_1* x2);
    char _0[0x8];
    C_1962f0_2 m8;
};
struct C_1962f0_1 {
    unsigned char m0;
};
void C_1962f0::f_1962f0(void* x1, C_1962f0_1* x2) {
    m8.sub_0196310(x2->m0 != 0);
}
}

namespace at_196310 {
struct C_196310_0;
struct C_196310_1;
struct C_196310_2;
struct C_196310_0 {
    char _0[0x1000];
    C_196310_1* m1000;
};
struct C_196310_1 {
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
struct C_196310_2 {
    C_196310_0* m0;
    Owner* m8;
};
void sub_0187ec0(void*);
LOCAL void f_196310(C_196310_2* x0, unsigned p1) {
    Owner* x19_1;
    C_196310_0* x21_2;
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
        C_196310_1* x0_3 = x21_2->m1000;
        [&]() INLINE noexcept { x0_3->v16(p1 & 1); }();
    }
    sub_0187ec0(x19_1);
}
}

namespace at_1966d0 {
struct C_1966d0_0;
struct C_1966d0_1;
struct C_1966d0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_1966d0_1 {
    char _0[0x20];
    C_1966d0_0* m20;
};
void f_1966d0(C_1966d0_1* x0) {
    C_1966d0_0* x0_1 = x0->m20;
    if ((void*)x0 == (void*)x0_1) {
        x0_1->v4();
        return;
    }
    if (x0_1) {
        x0_1->v5();
        return;
    }
}
}

namespace at_196780 {
struct C_196780_0;
struct C_196780_1;
struct C_196780_2;
struct C_196780_3;
struct C_196780_0 {
    void sub_0190a40(void*);
    C_196780_1* m0;
    C_196780_2* m8;
};
struct C_196780_1 {
    char _0[0x2a8];
    C_196780_3* m2a8;
};
struct C_196780_2 {
    void sub_00410b0();
};
struct C_196780_3 {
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
void f_196780(void* x0) {
    C_196780_0 fr0;
    fr0.sub_0190a40(x0);
    C_196780_1* x8_1 = fr0.m0;
    C_196780_2* x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        C_196780_3* x0_2 = fr0.m0->m2a8;
        x0_2->v21(0);
    }
    fr0.m8->sub_00410b0();
}
}

namespace at_196a60 {
struct C_196a60 {
    void sub_018ea50(unsigned);
    void sub_018ec60(unsigned);
    void f_196a60();
    char _0[0x15ec];
    unsigned m15ec;
    unsigned m15f0;
    unsigned m15f4;
    float m15f8;
};
void C_196a60::f_196a60() {
    sub_018ea50(1);
    sub_018ec60(1);
    if (m15ec != m15f0) {
        m15f4 = 35791392;
        m15f8 = 0.5f;
    }
}
}

namespace at_196cd0 {
struct C_196cd0;
struct C_196cd0_1;
struct C_196cd0_2;
struct C_196cd0_3;
struct C_196cd0_4;
struct C_196cd0_5;
struct C_196cd0_6;
struct C_196cd0_7;
struct C_196cd0_8;
struct C_196cd0_9;
struct C_196cd0_10;
struct C_196cd0 {
    void f_196cd0();
    char _0[0xff0];
    C_196cd0_3* mff0;
    char _ff8[0x8];
    C_196cd0_8* m1000;
    char _1008[0x8];
    C_196cd0_4* m1010;
    char _1018[0xe8];
    C_196cd0_5* m1100;
    char _1108[0x8];
    C_196cd0_6* m1110;
    char _1118[0x8];
    C_196cd0_7* m1120;
    char _1128[0x408];
    unsigned char m1530;
    char _1531[0xf];
    C_196cd0_9* m1540;
};
struct C_196cd0_1 {
    void* m0;
    unsigned long m8;
};
struct C_196cd0_2 {
    void* m0;
    unsigned long m8;
};
struct C_196cd0_3 {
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
struct C_196cd0_4 {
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
struct C_196cd0_5 {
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
struct C_196cd0_6 {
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
struct C_196cd0_7 {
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
struct C_196cd0_8 {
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
struct C_196cd0_9 {
    char _0[0x58];
    C_196cd0_10* m58;
};
struct C_196cd0_10 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    bool sub_10d5400(void*, void*);
};
extern char data_16d399b;
extern char data_16dc7b9;
void C_196cd0::f_196cd0() {
    C_196cd0_1 fr10;
    C_196cd0_2 fr0;
    C_196cd0_3* x0_1 = mff0;
    x0_1->v21(1);
    C_196cd0_4* x0_2 = m1010;
    x0_2->v21(1);
    C_196cd0_5* x0_3 = m1100;
    x0_3->v21(1);
    C_196cd0_6* x0_4 = m1110;
    x0_4->v21(1);
    C_196cd0_7* x0_5 = m1120;
    x0_5->v21(1);
    C_196cd0_8* x0_6 = m1000;
    x0_6->v16(1);
    C_196cd0_9* x21_1 = m1540;
    fr0.m0 = &data_16d399b;
    fr0.m8 = 5;
    C_196cd0_10* x0_7 = x21_1->m58;
    if (x0_7 && !x0_7->sub_10d5400(&data_16dc7b9, &fr0)) {
        C_196cd0_10* x0_9 = x21_1->m58;
        if (x0_9) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            [&]() INLINE noexcept { x0_9->sub_10d4ee0(&fr10, &fr0); }();
            C_196cd0_10* x0_10 = x21_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            [&]() INLINE noexcept { x0_10->sub_10d4410(&fr10, &fr0); }();
        }
    }
    m1530 = 2;
}
}

namespace at_19bb60 {
struct C_19bb60;
struct C_19bb60_1;
struct C_19bb60_2;
struct C_19bb60_3;
struct C_19bb60_4;
struct C_19bb60_5;
struct C_19bb60_6;
struct C_19bb60_7;
struct C_19bb60 {
    void sub_019dac0(unsigned, float);
    void f_19bb60();
    char _0[0x250];
    C_19bb60_7* m250;
    char _258[0xda8];
    C_19bb60_3* m1000;
    char _1008[0x538];
    C_19bb60_4* m1540;
};
struct C_19bb60_1 {
    void* m0;
    unsigned long m8;
};
struct C_19bb60_2 {
    void* m0;
    unsigned long m8;
};
struct C_19bb60_3 {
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
struct C_19bb60_4 {
    char _0[0x58];
    C_19bb60_5* m58;
};
struct C_19bb60_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_19bb60_6 {
    char _0[0x15e0];
    unsigned char m15e0;
};
struct C_19bb60_7 {
    unsigned sub_0023490(unsigned);
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern char data_16d399b;
extern char data_16dc7b9;
extern Single<6432>* data_1cb9fb8;
void C_19bb60::f_19bb60() {
    C_19bb60_1 fr10;
    C_19bb60_2 fr0;
    if (m250->sub_0023490(1) >> 0 & 1 || ((C_19bb60_6*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        sub_019dac0(10, 0.0f);
        C_19bb60_3* x0_4 = m1000;
        [&]() INLINE noexcept { x0_4->v16(1); }();
        C_19bb60_4* x20_1 = m1540;
        fr0.m0 = &data_16d399b;
        fr0.m8 = 5;
        C_19bb60_5* x0_5 = x20_1->m58;
        if (x0_5 && !(x0_5->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
            C_19bb60_5* x0_7 = x20_1->m58;
            if (x0_7) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_7->sub_10d4ee0(&fr10, &fr0);
                C_19bb60_5* x0_8 = x20_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_8->sub_10d4410(&fr10, &fr0);
            }
        }
    } else {
        C_19bb60_3* x0_9 = m1000;
        [&]() INLINE noexcept { x0_9->v16(0); }();
        C_19bb60_4* x8_10 = m1540;
        fr0.m0 = &data_16d399b;
        fr0.m8 = 5;
        C_19bb60_5* x0_10 = x8_10->m58;
        if (x0_10) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_10->sub_10d4ee0(&fr10, &fr0);
        }
    }
}
}

namespace at_19c030 {
struct C_19c030_0;
struct C_19c030_1;
struct C_19c030_0 {
    unsigned short m0;
};
struct C_19c030_1 {
    char _0[0x1140];
    unsigned char m1140;
    char _1141[0x3f3];
    float m1534;
    unsigned short m1538;
    unsigned short m153a;
    char _153c[0x10a];
    unsigned char m1646;
};
void sub_019dac0(unsigned, unsigned, float);
unsigned sub_019e660(unsigned);
extern C_19c030_0 data_16ef0fc;
extern C_19c030_0 data_16ef0fe;
void f_19c030(C_19c030_1* x0) {
    float s0_3;
    unsigned x0_2;
    C_19c030_0* x8_8;
    unsigned long x8_9;
    sub_019dac0((unsigned)(unsigned long)x0, 8, 0.15000000596046448f);
    if (x0->m1140 > 1) {
        goto n1;
    }
L19c084:;
    x0->m1646 = 0;
    goto L19c08c;
n1:;
    x0_2 = sub_019e660(30);
    x0->m1646 = x0_2 & 1;
    if (!(x0_2 >> 0 & 1)) {
        goto L19c08c;
    }
n2:;
    x8_8 = &data_16ef0fe;
    goto L19c094;
L19c08c:;
    x8_8 = &data_16ef0fc;
L19c094:;
    x8_9 = x8_8->m0;
    x0->m153a = (unsigned)x8_9;
    if ((unsigned)x8_9 == 0) {
        goto L19c0c4;
    }
n3:;
    s0_3 = 1.0f / (float)(int)(short)x8_9;
L19c0b0:;
    x0->m1534 = s0_3;
    x0->m1538 = 0;
    return;
L19c0c4:;
    s0_3 = 0.0f;
    goto L19c0b0;
}
}

namespace at_19c0d0 {
struct C_19c0d0;
struct C_19c0d0_1;
struct C_19c0d0_2;
struct C_19c0d0_3;
struct C_19c0d0 {
    void f_19c0d0();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x538];
    unsigned char m1530;
    char _1531[0x7];
    short m1538;
    short m153a;
    char _153c[0xd4];
    V4 m1610;
};
struct C_19c0d0_1 {
    V4 m0;
};
struct C_19c0d0_2 {
    char _0[0x8];
};
struct C_19c0d0_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_19c0d0_3 data_1cc6e88;
void C_19c0d0::f_19c0d0() {
    C_19c0d0_1 fr10;
    C_19c0d0_2 fr8;
    unsigned x8_1 = (unsigned)m1538;
    if ((int)x8_1 >= (int)m153a) {
        m1530 = 3;
    } else {
        m1538 = x8_1 + 1;
    }
    void* x9_3 = mff0;
    V4 q0_2 = vAdd(*(V4*)&nn::util::Vector3f::ConstantZero, m1610);
    fr10.m0 = q0_2;
    put<26, unsigned long, float, float>(&fr8, x9_3, (unsigned long)&fr10, 0.0f, data_1cc6e88.m0);
}
}

namespace at_19c1e0 {
struct C_19c1e0_3;
struct C_19c1e0_2;
struct C_19c1e0;
struct C_19c1e0_1;
struct C_19c1e0_3 {
    void sub_07c5b80(void*);
};
struct C_19c1e0_2 {
};
struct C_19c1e0 {
    void f_19c1e0();
    char _0[0xff0];
    C_19c1e0_1* mff0;
    char _ff8[0x538];
    unsigned char m1530;
    char _1531[0x1f];
    C_19c1e0_2 m1550;
    char _1551[0x6f];
    C_19c1e0_3 m15c0;
    char _15c1[0x1f];
    float m15e0;
    char _15e4[0x8];
    unsigned m15ec;
    char _15f0[0x20];
    V4 m1610;
};
struct C_19c1e0_1 {
    void sub_019dc30(float, V4, V4, float, float);
    char _0[0x289];
    unsigned char m289;
};
void C_19c1e0::f_19c1e0() {
    m15c0.sub_07c5b80(&m1550);
    float q3_1 = (float)(int)(!((int)m15ec < 0) ? 1 : -1);
    C_19c1e0_1* x0_2 = mff0;
    float s0_1 = m15e0;
    x0_2->sub_019dc30(s0_1, m1610, *(V4*)&nn::util::Vector3f::ConstantUnitX, q3_1, -1.0f);
    if (mff0->m289 != 0) {
        m1530 = 4;
    }
}
}

namespace at_19c620 {
struct C_19c620;
struct C_19c620_1;
struct C_19c620 {
    void f_19c620();
    char _0[0x1020];
    C_19c620_1* m1020;
};
struct C_19c620_1 {
    void sub_019db80(float);
    void sub_019dbc0(unsigned);
};
void C_19c620::f_19c620() {
    m1020->sub_019db80(0.0f);
    m1020->sub_019dbc0(0);
}
}

namespace at_19caa0 {
struct C_19caa0;
struct C_19caa0_1;
struct C_19caa0 {
    unsigned sub_019da80(unsigned);
    void f_19caa0();
    char _0[0x1020];
    C_19caa0_1* m1020;
    char _1028[0x5b8];
    void* m15e0;
    char _15e8[0x68];
    short m1650;
};
struct C_19caa0_1 {
    void sub_019db80(float);
    void sub_019dbc0(unsigned);
};
void C_19caa0::f_19caa0() {
    if (sub_019da80(9) >> 0 & 1) {
        m1020->sub_019db80(0.0f);
        m1020->sub_019dbc0(0);
    }
    m15e0 = nullptr;
    if ((unsigned)m1650 >> 31 & 1) {
        m1650 = 12;
    }
}
}

namespace at_19cb00 {
struct C_19cb00;
struct C_19cb00_1;
struct C_19cb00 {
    void sub_019dac0(unsigned, float);
    void f_19cb00();
    char _0[0x1020];
    C_19cb00_1* m1020;
    char _1028[0x5c4];
    unsigned m15ec;
    unsigned m15f0;
};
struct C_19cb00_1 {
    void sub_019db80(float);
    float sub_019dbc0(unsigned);
};
void C_19cb00::f_19cb00() {
    sub_019dac0(9, 0.10000000149011612f);
    m1020->sub_019dbc0(1);
    m1020->sub_019db80(1.0f);
    m15f0 = -(m15ec & 0x80000000 | 1073741824);
}
}

namespace at_19cdc0 {
struct C_19cdc0 {
    void sub_019dd20();
    void f_19cdc0();
    char _0[0x15e4];
    float m15e4;
    float m15e8;
};
void C_19cdc0::f_19cdc0() {
    sub_019dd20();
    m15e4 = 0.1f;
    m15e8 = 0.075f;
}
}

namespace at_19ce00 {
struct C_19ce00_3;
struct C_19ce00_2;
struct C_19ce00;
struct C_19ce00_1;
struct C_19ce00_3 {
    void sub_07c5b80(void*);
};
struct C_19ce00_2 {
};
struct C_19ce00 {
    bool sub_019dc90();
    void f_19ce00();
    char _0[0xff0];
    C_19ce00_1* mff0;
    char _ff8[0x538];
    unsigned char m1530;
    char _1531[0x1f];
    C_19ce00_2 m1550;
    char _1551[0x6f];
    C_19ce00_3 m15c0;
    char _15c1[0x1f];
    float m15e0;
    char _15e4[0x8];
    unsigned m15ec;
    char _15f0[0x20];
    V4 m1610;
    char _1620[0x25];
    unsigned char m1645;
};
struct C_19ce00_1 {
    void sub_019dc30(float, V4, V4, float, float);
};
void C_19ce00::f_19ce00() {
    m15c0.sub_07c5b80(&m1550);
    float q3_1 = (float)(int)(!((int)m15ec < 0) ? 1 : -1);
    C_19ce00_1* x0_2 = mff0;
    float s0_1 = m15e0;
    x0_2->sub_019dc30(s0_1, m1610, *(V4*)&nn::util::Vector3f::ConstantUnitX, q3_1, -1.0f);
    if (sub_019dc90()) {
        m1530 = (m1645 == 0 ? 5 : 8);
    }
}
}

namespace at_19cea0 {
struct C_19cea0;
struct C_19cea0_1;
struct C_19cea0 {
    void sub_019dac0(unsigned, float);
    void f_19cea0();
    char _0[0x1020];
    C_19cea0_1* m1020;
    char _1028[0x5c4];
    unsigned m15ec;
    unsigned m15f0;
    char _15f4[0x52];
    unsigned char m1646;
};
struct C_19cea0_1 {
    void sub_019db80(float);
    float sub_019dbc0(unsigned);
};
void C_19cea0::f_19cea0() {
    sub_019dac0(9, 0.10000000149011612f);
    m1020->sub_019dbc0(1);
    m1020->sub_019db80(1.0f);
    m15f0 = -(m15ec & 0x80000000 | 1073741824);
    m1646 = 0;
}
}

namespace at_19d120 {
struct C_19d120;
struct C_19d120_1;
struct C_19d120 {
    void f_19d120();
    char _0[0x1020];
    C_19d120_1* m1020;
    char _1028[0x628];
    short m1650;
};
struct C_19d120_1 {
    void sub_019db80(float);
    void sub_019dbc0(unsigned);
};
void C_19d120::f_19d120() {
    m1020->sub_019db80(0.0f);
    m1020->sub_019dbc0(0);
    if ((unsigned)m1650 >> 31 & 1) {
        m1650 = 12;
    }
}
}

namespace at_19d170 {
struct C_19d170 {
    void sub_019dac0(unsigned, float);
    void f_19d170();
    char _0[0x1645];
    unsigned char m1645;
};
void C_19d170::f_19d170() {
    sub_019dac0(0, 0.0f);
    m1645 = 1;
}
}

namespace at_19d240 {
struct C_19d240;
struct C_19d240_1;
struct C_19d240 {
    void sub_019dac0(unsigned, float);
    void f_19d240();
    char _0[0x1020];
    C_19d240_1* m1020;
    char _1028[0x5b8];
    unsigned long m15e0;
    float m15e8;
    unsigned m15ec;
    unsigned m15f0;
    unsigned m15f4;
    float m15f8;
    char _15fc[0x54];
    unsigned long m1650;
    unsigned m1658;
};
struct C_19d240_1 {
    void sub_019db80(float);
    float sub_019dbc0(unsigned);
};
void C_19d240::f_19d240() {
    sub_019dac0(4, 0.0f);
    m1020->sub_019dbc0(1);
    m1020->sub_019db80(1.0f);
    m15e0 = 0x3d75c28f00000000ul;
    m15e8 = 0.05f;
    if (m15ec != m15f0) {
        m15f4 = 35791392;
        m15f8 = 0.5f;
    }
    m1658 = 39321600;
    m1650 = 0x3ada740e000cfffful;
}
}

namespace at_19d430 {
struct C_19d430 {
    void sub_019dac0(unsigned, float);
    void f_19d430();
};
void C_19d430::f_19d430() {
    sub_019dac0(1, 0.10000000149011612f);
}
}

namespace at_19d440 {
struct C_19d440_4;
struct C_19d440_3;
struct C_19d440;
struct C_19d440_1;
struct C_19d440_2;
struct C_19d440_4 {
    void sub_07c5b80(void*);
};
struct C_19d440_3 {
};
struct C_19d440 {
    void sub_019d980(V4);
    void f_19d440();
    char _0[0x80];
    C_19d440_2* m80;
    char _88[0x14a8];
    unsigned char m1530;
    char _1531[0x1f];
    C_19d440_3 m1550;
    char _1551[0x6f];
    C_19d440_4 m15c0;
    char _15c1[0x2b];
    unsigned m15ec;
    char _15f0[0x62];
    short m1652;
    char _1654[0x4];
    short m1658;
    short m165a;
};
struct C_19d440_1 {
    V4 m0;
};
struct C_19d440_2 {
    void sub_0fb73c0(void*);
};
V4 sub_07c58a0(unsigned);
void C_19d440::f_19d440() {
    C_19d440_1 fr0;
    m15c0.sub_07c5b80(&m1550);
    sub_019d980(*(V4*)&nn::util::Vector3f::ConstantZero);
    fr0.m0 = sub_07c58a0(m15ec);
    C_19d440_2* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb73c0(&fr0);
    }
    unsigned x8_5 = (unsigned)m1658;
    unsigned x9_1 = (unsigned)m165a;
    if ((int)x8_5 < (int)x9_1) {
        x8_5 = x8_5 + 1;
        m1658 = x8_5;
    }
    if ((int)(short)x8_5 >= (int)x9_1 || (int)m1652 <= 0) {
        m1530 = 13;
    }
}
}

namespace at_19d4f0 {
struct C_19d4f0 {
    void sub_019dac0(unsigned, float);
    void f_19d4f0();
};
void C_19d4f0::f_19d4f0() {
    sub_019dac0(2, 0.0f);
}
}

namespace at_19d500 {
struct C_19d500_5;
struct C_19d500_4;
struct C_19d500;
struct C_19d500_1;
struct C_19d500_2;
struct C_19d500_3;
struct C_19d500_5 {
    void sub_07c5b80(void*) noexcept;
};
struct C_19d500_4 {
};
struct C_19d500 {
    void sub_019d980(V4) noexcept;
    void f_19d500() noexcept;
    char _0[0x80];
    C_19d500_2* m80;
    char _88[0xf98];
    C_19d500_3* m1020;
    char _1028[0x508];
    unsigned char m1530;
    char _1531[0x1f];
    C_19d500_4 m1550;
    char _1551[0x6f];
    C_19d500_5 m15c0;
    char _15c1[0x2b];
    unsigned m15ec;
    char _15f0[0x62];
    short m1652;
    char _1654[0x4];
    short m1658;
    short m165a;
};
struct C_19d500_1 {
    V4 m0;
};
struct C_19d500_2 {
    void sub_0fb73c0(void*) noexcept;
};
struct C_19d500_3 {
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
V4 sub_07c58a0(unsigned) noexcept;
void C_19d500::f_19d500() noexcept {
    C_19d500_1 fr0;
    m15c0.sub_07c5b80(&m1550);
    sub_019d980(*(V4*)&nn::util::Vector3f::ConstantZero);
    fr0.m0 = sub_07c58a0(m15ec);
    C_19d500_2* x0_4 = m80;
    if (x0_4) {
        x0_4->sub_0fb73c0(&fr0);
    }
    unsigned x8_5 = (unsigned)m1658;
    if ((int)x8_5 < (int)m165a) {
        m1658 = x8_5 + 1;
    }
    C_19d500_3* x0_5 = m1020;
    if (x0_5->v23(0) >> 0 & 1) {
        unsigned x8_8 = 13;
        if ((int)m1658 < (int)m165a) {
            x8_8 = ((int)m1652 < 1 ? x8_8 : 11);
        }
        m1530 = x8_8;
    }
}
}

namespace at_19d5d0 {
struct C_19d5d0 {
    unsigned sub_018dbc0();
    void sub_019dac0(unsigned, float);
    void f_19d5d0();
    char _0[0x1140];
    unsigned char m1140;
    char _1141[0x511];
    unsigned short m1652;
};
void C_19d5d0::f_19d5d0() {
    unsigned x9_1;
    unsigned x9_2;
    sub_019dac0(3, 0.10000000149011612f);
    m1652 = 65535;
    if (!(sub_018dbc0() >> 0 & 1)) {
        goto L19d62c;
    }
n1:;
    x9_1 = m1140;
    if (x9_1 == 1) {
        goto L19d624;
    }
n2:;
    if (x9_1 != 0) {
        goto L19d62c;
    }
n3:;
    x9_2 = 1;
    goto L19d628;
L19d624:;
    x9_2 = 2;
L19d628:;
    m1140 = x9_2;
L19d62c:;
}
}

namespace at_19d640 {
struct C_19d640_5;
struct C_19d640_4;
struct C_19d640;
struct C_19d640_1;
struct C_19d640_2;
struct C_19d640_3;
struct C_19d640_5 {
    unsigned sub_07c5b80(void*) noexcept;
};
struct C_19d640_4 {
};
struct C_19d640 {
    void sub_019d980(V4) noexcept;
    unsigned sub_019da80(unsigned) noexcept;
    void sub_019dac0(unsigned, float) noexcept;
    void f_19d640() noexcept;
    char _0[0x80];
    C_19d640_1* m80;
    char _88[0xf98];
    C_19d640_3* m1020;
    char _1028[0x508];
    unsigned char m1530;
    char _1531[0x1f];
    C_19d640_4 m1550;
    char _1551[0x6f];
    C_19d640_5 m15c0;
    char _15c1[0x2b];
    unsigned m15ec;
};
struct C_19d640_1 {
    void sub_0fb73c0(void*) noexcept;
};
struct C_19d640_2 {
    V4 m0;
};
struct C_19d640_3 {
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
V4 sub_07c58a0(unsigned) noexcept;
void C_19d640::f_19d640() noexcept {
    C_19d640_1* x0_5;
    unsigned x0_9;
    unsigned x20_1;
    C_19d640_2 fr0;
    x20_1 = m15c0.sub_07c5b80(&m1550);
    sub_019d980(*(V4*)&nn::util::Vector3f::ConstantZero);
    fr0.m0 = sub_07c58a0(m15ec);
    x0_5 = m80;
    if (!x0_5) {
        goto L19d69c;
    }
n1:;
    x0_5->sub_0fb73c0(&fr0);
L19d69c:;
    if (!(sub_019da80(3) >> 0 & 1)) {
        goto L19d6d8;
    }
n2:;
    x0_9 = m1020->v23(0);
    if ((x20_1 | ~x0_9) >> 0 & 1) {
        goto L19d6dc;
    }
n3:;
    sub_019dac0(10, 0.0f);
L19d6d8:;
    x0_9 = 1;
L19d6dc:;
    if (!((x20_1 & x0_9) >> 0 & 1)) {
        goto L19d6f0;
    }
n4:;
    m1530 = 7;
L19d6f0:;
}
}

namespace at_19d710 {
struct C_19d710 {
    void f_19d710();
    char _0[0x15e0];
    void* m15e0;
    char _15e8[0xc];
    unsigned m15f4;
    float m15f8;
};
void C_19d710::f_19d710() {
    m15e0 = nullptr;
    m15f4 = 0;
    m15f8 = 1.0f;
}
}

namespace at_19d730 {
struct C_19d730;
struct C_19d730_1;
struct C_19d730_2;
struct C_19d730 {
    void f_19d730();
    char _0[0x1688];
    C_19d730_1* m1688;
    char _1690[0x8];
    void* m1698;
    Owner* m16a0;
};
struct C_19d730_1 {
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_19d730_2 {
    void* m0;
    Owner* m8;
};
void C_19d730::f_19d730() {
    C_19d730_1* x0_1;
    C_19d730_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_19d730_2 fr0;
    x0_1 = m1688;
    fr0.m0 = m1698;
    x8_2 = m16a0;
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
    x0_2 = m1688;
    x0_2->v24(0.0f);
}
}

namespace at_19da80 {
struct C_19da80_0;
struct C_19da80_1;
struct C_19da80_0 {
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
struct C_19da80_1 {
    char _0[0x1020];
    C_19da80_0* m1020;
};
bool f_19da80(C_19da80_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 4144);
    if (x1_1) {
        C_19da80_0* x0_1 = x0->m1020;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_19db80 {
struct C_19db80;
struct C_19db80_1;
struct C_19db80_2;
struct C_19db80 {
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
    virtual C_19db80_1* v33();
    void f_19db80(float s0) noexcept;
};
struct C_19db80_1 {
    C_19db80_2* m0;
};
struct C_19db80_2 {
    char _0[0xc8];
    void* mc8;
};
void C_19db80::f_19db80(float s0) noexcept {
    ((void (*)(float))v33()->m0->mc8)(s0);
}
}

namespace at_19dbc0 {
struct C_19dbc0;
struct C_19dbc0_1;
struct C_19dbc0 {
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
    virtual C_19dbc0_1* v33(unsigned);
    float f_19dbc0(unsigned p1) noexcept;
};
struct C_19dbc0_1 {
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
    virtual float v23(unsigned);
};
float C_19dbc0::f_19dbc0(unsigned p1) noexcept {
    unsigned long x1 = p1;
    return v33((unsigned)x1)->v23((unsigned)x1 & 1);
}
}

namespace at_19dc00 {
struct C_19dc00;
struct C_19dc00_1;
struct C_19dc00_2;
struct C_19dc00 {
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
    virtual void v33();
    virtual C_19dc00_1* v34();
    void* f_19dc00() noexcept;
};
struct C_19dc00_1 {
    C_19dc00_2* m0;
};
struct C_19dc00_2 {
    char _0[0xd0];
    void* md0;
};
void* C_19dc00::f_19dc00() noexcept {
    return (void*)((unsigned long (*)())v34()->m0->md0)();
}
}

namespace at_19dd20 {
struct C_19dd20;
struct C_19dd20_1;
struct C_19dd20_2;
struct C_19dd20 {
    void f_19dd20() noexcept;
    char _0[0x1020];
    C_19dd20_1* m1020;
    char _1028[0xa8];
    void* m10d0;
    Owner* m10d8;
};
struct C_19dd20_1 {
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
struct C_19dd20_2 {
    void* m0;
    Owner* m8;
};
void C_19dd20::f_19dd20() noexcept {
    C_19dd20_1* x0_1;
    C_19dd20_1* x0_3;
    Owner* x19_2;
    void* x1_1;
    Owner* x8_4;
    C_19dd20_2 fr0;
    x1_1 = m10d0;
    auto cw_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1_1) {
        x0_1 = m1020;
        if (!(x0_1->v19(x1_1) >> 0 & 1)) {
            x0_3 = m1020;
            fr0.m0 = m10d0;
            x8_4 = m10d8;
            fr0.m8 = x8_4;
            if (x8_4) {
                x8_4->__add_shared();
            }
            cw.on = true;
            x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
            cw.on = false;
            x19_2 = fr0.m8;
            if (x19_2) {
                x19_2->__release_shared();
            }
        }
    }
}
}

namespace at_19e660 {
unsigned f_19e660(unsigned p0) {
    return randomNext() % 100 < p0;
}
}

namespace at_19f530 {
struct C_19f530;
struct C_19f530_1;
struct C_19f530_2;
struct C_19f530 {
    unsigned f_19f530(C_19f530_2* x1);
    void* m0;
};
struct C_19f530_1 {
    void sub_018f590();
};
struct C_19f530_2 {
    void* m0;
    C_19f530_1* m8;
};
unsigned C_19f530::f_19f530(C_19f530_2* x1) {
    C_19f530_1* x0_1;
    unsigned x19_2;
    void* x8_1;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L19f55c;
    }
n1:;
    x0_1 = (C_19f530_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto L19f55c;
    }
n2:;
    x8_1 = x1->m0;
    goto L19f560;
L19f55c:;
    x8_1 = nullptr;
L19f560:;
    x19_2 = m0 == x8_1;
    x0_1->sub_018f590();
    return x19_2;
}
}

namespace at_19fbb0 {
struct C_19fbb0_0;
struct C_19fbb0_1;
struct C_19fbb0_0 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(void*, void*, unsigned);
};
struct C_19fbb0_1 {
    C_19fbb0_0* m0;
    Owner* m8;
};
void sub_0187ec0(void*) noexcept;
LOCAL void f_19fbb0(C_19fbb0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_19fbb0_0* x22_2;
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
        sub_0187ec0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        x22_2->v41(x1, x2, 0);
        cw.on = false;
    }
    sub_0187ec0(x19_1);
}
}

namespace at_19fdf0 {
struct C_19fdf0_0;
struct C_19fdf0_1;
struct C_19fdf0_0 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40(void*, void*);
};
struct C_19fdf0_1 {
    C_19fdf0_0* m0;
    Owner* m8;
};
void sub_0187ec0(void*) noexcept;
LOCAL void f_19fdf0(C_19fdf0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_19fdf0_0* x22_2;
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
        sub_0187ec0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        x22_2->v40(x1, x2);
        cw.on = false;
    }
    sub_0187ec0(x19_1);
}
}

}
// family 0x01901b0 _ZN3per9at_1901b08C_1901b08f_1901b0EPv
// family 0x0190970 _ZN3per9at_1909708f_190970EPv
// family 0x0190b50 _ZN3per9at_190b508C_190b508f_190b50Ev
// family 0x0193b30 _ZN3per9at_193b308C_193b308f_193b30Ev
// family 0x01943e0 _ZN3per9at_1943e08C_1943e08f_1943e0Ev
// family 0x0194440 _ZN3per9at_1944408C_1944408f_194440Ev
// family 0x0195bf0 _ZN3per9at_195bf08C_195bf08f_195bf0Ev
// family 0x0195c90 _ZN3per9at_195c908C_195c908f_195c90EPNS0_10C_195c90_5E
// family 0x01962f0 _ZN3per9at_1962f08C_1962f08f_1962f0EPvPNS0_10C_1962f0_1E
// family 0x0196310 _ZN3per9at_1963108f_196310EPNS0_10C_196310_2Ej
// family 0x01966d0 _ZN3per9at_1966d08f_1966d0EPNS0_10C_1966d0_1E
// family 0x0196780 _ZN3per9at_1967808f_196780EPv
// family 0x0196a60 _ZN3per9at_196a608C_196a608f_196a60Ev
// family 0x0196cd0 _ZN3per9at_196cd08C_196cd08f_196cd0Ev
// family 0x019bb60 _ZN3per9at_19bb608C_19bb608f_19bb60Ev
// family 0x019c030 _ZN3per9at_19c0308f_19c030EPNS0_10C_19c030_1E
// family 0x019c0d0 _ZN3per9at_19c0d08C_19c0d08f_19c0d0Ev
// family 0x019c1e0 _ZN3per9at_19c1e08C_19c1e08f_19c1e0Ev
// family 0x019c620 _ZN3per9at_19c6208C_19c6208f_19c620Ev
// family 0x019caa0 _ZN3per9at_19caa08C_19caa08f_19caa0Ev
// family 0x019cb00 _ZN3per9at_19cb008C_19cb008f_19cb00Ev
// family 0x019cdc0 _ZN3per9at_19cdc08C_19cdc08f_19cdc0Ev
// family 0x019ce00 _ZN3per9at_19ce008C_19ce008f_19ce00Ev
// family 0x019cea0 _ZN3per9at_19cea08C_19cea08f_19cea0Ev
// family 0x019d120 _ZN3per9at_19d1208C_19d1208f_19d120Ev
// family 0x019d170 _ZN3per9at_19d1708C_19d1708f_19d170Ev
// family 0x019d240 _ZN3per9at_19d2408C_19d2408f_19d240Ev
// family 0x019d430 _ZN3per9at_19d4308C_19d4308f_19d430Ev
// family 0x019d440 _ZN3per9at_19d4408C_19d4408f_19d440Ev
// family 0x019d4f0 _ZN3per9at_19d4f08C_19d4f08f_19d4f0Ev
// family 0x019d500 _ZN3per9at_19d5008C_19d5008f_19d500Ev
// family 0x019d5d0 _ZN3per9at_19d5d08C_19d5d08f_19d5d0Ev
// family 0x019d640 _ZN3per9at_19d6408C_19d6408f_19d640Ev
// family 0x019d710 _ZN3per9at_19d7108C_19d7108f_19d710Ev
// family 0x019d730 _ZN3per9at_19d7308C_19d7308f_19d730Ev
// family 0x019da80 _ZN3per9at_19da808f_19da80EPNS0_10C_19da80_1Eh
// family 0x019db80 _ZN3per9at_19db808C_19db808f_19db80Ef
// family 0x019dbc0 _ZN3per9at_19dbc08C_19dbc08f_19dbc0Ej
// family 0x019dc00 _ZN3per9at_19dc008C_19dc008f_19dc00Ev
// family 0x019dd20 _ZN3per9at_19dd208C_19dd208f_19dd20Ev
// family 0x019e660 _ZN3per9at_19e6608f_19e660Ej
// family 0x019f530 _ZN3per9at_19f5308C_19f5308f_19f530EPNS0_10C_19f530_2E
// family 0x019fbb0 _ZN3per9at_19fbb08f_19fbb0EPNS0_10C_19fbb0_1EPvS3_
// family 0x019fdf0 _ZN3per9at_19fdf08f_19fdf0EPNS0_10C_19fdf0_1EPvS3_
