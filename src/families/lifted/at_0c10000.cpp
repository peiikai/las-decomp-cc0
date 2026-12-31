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

namespace per {
namespace at_c146b0 {
struct C_c146b0_3;
struct C_c146b0;
struct C_c146b0_1;
struct C_c146b0_2;
struct C_c146b0_3 {
    void sub_0c14710();
};
struct C_c146b0 {
    void f_c146b0();
    char _0[0x2b0];
    C_c146b0_3 m2b0;
    char _2b1[0x12f];
    C_c146b0_1* m3e0;
};
struct C_c146b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_c146b0_2 {
    void* m0;
};
C_c146b0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_c146b0::f_c146b0() {
    m2b0.sub_0c14710();
    C_c146b0_1* x0_2 = m3e0;
    if (x0_2) {
        x0_2->v6();
        return;
    }
    C_c146b0_2* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_c14fa0 {
struct C_c14fa0_2;
struct C_c14fa0;
struct C_c14fa0_1;
struct C_c14fa0_2 {
    void sub_0c15380(void*);
};
struct C_c14fa0 {
    void f_c14fa0();
    char _0[0x3c0];
    C_c14fa0_2 m3c0;
    char _3c1[0x2f];
    unsigned m3f0;
};
struct C_c14fa0_1 {
    C_c14fa0* m0;
};
void C_c14fa0::f_c14fa0() {
    C_c14fa0_1 fr8;
    m3f0 = 0;
    fr8.m0 = this;
    m3c0.sub_0c15380(&fr8);
}
}

namespace at_c14fd0 {
struct C_c14fd0_3;
struct C_c14fd0;
struct C_c14fd0_1;
struct C_c14fd0_2;
struct C_c14fd0_3 {
    void sub_0c14760(unsigned);
};
struct C_c14fd0 {
    void f_c14fd0();
    char _0[0x2b0];
    C_c14fd0_3 m2b0;
    char _2b1[0x13f];
    float m3f0;
};
struct C_c14fd0_1 {
    float m0;
};
struct C_c14fd0_2 {
    float m0;
};
extern C_c14fd0_1 data_16af8f8;
extern C_c14fd0_2 data_1cc6e88;
void C_c14fd0::f_c14fd0() {
    float s0_2 = data_1cc6e88.m0 + m3f0;
    float t2 = data_16af8f8.m0;
    m3f0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m2b0.sub_0c14760(1);
}
}

namespace at_c15040 {
struct C_c15040_3;
struct C_c15040;
struct C_c15040_1;
struct C_c15040_2;
struct C_c15040_3 {
    void sub_0c14760(unsigned);
};
struct C_c15040 {
    void f_c15040();
    char _0[0x2b0];
    C_c15040_3 m2b0;
    char _2b1[0x13f];
    float m3f0;
};
struct C_c15040_1 {
    float m0;
};
struct C_c15040_2 {
    float m0;
};
extern C_c15040_1 data_16af8f8;
extern C_c15040_2 data_1cc6e88;
void C_c15040::f_c15040() {
    float s0_2 = data_1cc6e88.m0 + m3f0;
    float t2 = data_16af8f8.m0;
    m3f0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m2b0.sub_0c14760(0);
}
}

namespace at_c17680 {
struct C_c17680_4;
struct C_c17680;
struct C_c17680_1;
struct C_c17680_2;
struct C_c17680_3;
struct C_c17680_4 {
    void sub_0c17d30();
};
struct C_c17680 {
    float sub_0c177a0();
    void f_c17680();
    char _0[0x2c8];
    C_c17680_3* m2c8;
    char _2d0[0x10];
    C_c17680_4 m2e0;
    char _2e1[0xe3];
    unsigned m3c4;
    signed char m3c8;
    signed char m3c9;
    char _3ca[0x2];
    unsigned char m3cc;
    unsigned char m3cd;
    char _3ce[0xa];
    C_c17680_2* m3d8;
};
struct C_c17680_1 {
    void* m0;
    unsigned long m8;
};
struct C_c17680_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_c17680_3 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
float lib_sinf(float) __asm__("sinf");
extern char data_16bf67c;
void C_c17680::f_c17680() {
    C_c17680_1 fr10;
    sub_0c177a0();
    unsigned x9_1 = m3cd;
    unsigned x8_1 = m3cc;
    if (x9_1 != x8_1) {
        m3cd = x8_1;
        unsigned x8_2 = (unsigned)m3c8;
        if ((int)x8_2 >= (int)m3c9) {
            m3c4 = 1040187392;
            *(unsigned short*)((char*)this + 968) = 2048;
        }
        C_c17680_2* x0_1 = m3d8;
        fr10.m0 = &data_16bf67c;
        fr10.m8 = 20;
        x0_1->sub_00aa9e0(&fr10, nullptr, 1.0f, 1.0f);
    }
    m2e0.sub_0c17d30();
    m3cc = 0;
    unsigned x9_3 = (unsigned)m3c8;
    unsigned x8_8 = (unsigned)m3c9;
    if ((int)x9_3 < (int)x8_8) {
        C_c17680_3* x10_1 = m2c8;
        m3c8 = x9_3 + 1;
        V4 sp0q = x10_1->m80;
        float s0_4 = 0.0f;
        if (x8_8 != 0) {
            unsigned x9_5 = (unsigned)(signed char)(x9_3 + 1);
            if (x9_5 != 0) {
                if ((int)x9_5 < (int)x8_8) {
                    s0_4 = (float)(int)x9_5 * *(float*)&m3c4 * 3.1415927410125732f;
                } else {
                    s0_4 = 3.1415927410125732f;
                }
            }
        }
        V4 q1_6 = vMix(sp0q, vOne(sinf(s0_4) * -0.07999999821186066f), 0, 4, 2, 3);
        C_c17680_3* x0_3 = m2c8;
        x0_3->m80 = q1_6;
        x0_3->sub_0fb6b70();
    }
}
}

namespace at_c18120 {
struct C_c18120_1;
struct C_c18120;
struct C_c18120_1 {
    void sub_0c17d80(unsigned);
};
struct C_c18120 {
    void f_c18120();
    char _0[0x2e0];
    C_c18120_1 m2e0;
    char _2e1[0x7];
    unsigned m2e8;
    char _2ec[0x1];
    unsigned char m2ed;
    char _2ee[0xe0];
    unsigned char m3ce;
};
void C_c18120::f_c18120() {
    if (m2e8 < 60) {
        return;
    }
    m3ce = m3ce == 0;
    if (m2ed != 0) {
        m2e0.sub_0c17d80(0);
        return;
    }
}
}

namespace at_c181f0 {
struct C_c181f0;
struct C_c181f0_1;
struct C_c181f0_2;
struct C_c181f0 {
    void f_c181f0(C_c181f0_1* x1);
    char _0[0x8];
    C_c181f0_2* m8;
};
struct C_c181f0_1 {
    char _0[0x24];
    float m24;
};
struct C_c181f0_2 {
    char _0[0x3cc];
    unsigned char m3cc;
};
void C_c181f0::f_c181f0(C_c181f0_1* x1) {
    if (!(x1->m24 <= 0.5f)) {
        m8->m3cc = 1;
    }
}
}

namespace at_c18d60 {
struct C_c18d60_1;
struct C_c18d60_2;
struct C_c18d60;
struct C_c18d60_1 {
    void* m0;
};
struct C_c18d60_2 {
    void* m0;
};
struct C_c18d60 {
    void sub_001bdb0(void*);
    void f_c18d60(void* x1);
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
    char _2f8[0xc0];
    void* m3b8;
    unsigned char m3c0;
    char _3c1[0x7];
    C_c18d60_1 m3c8;
    char _3d0[0x20];
    C_c18d60_2 m3f0;
    char _3f8[0x58];
    unsigned char m450;
    char _451[0x3];
    unsigned m454;
    unsigned char m458;
};
extern char data_1b52ed0;
extern char data_1c096c8;
extern char data_1c09800;
void C_c18d60::f_c18d60(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c096c8;
    m2b0 = &data_1c09800;
    m3b8 = &data_1b52ed0;
    m450 = 3;
    unsigned x8_8 = ma4;
    m2bc = 65280;
    m2be = 255;
    m2b8 = 0;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m3c0 = 0;
    C_c18d60_1* ar0 = &m3c8;
    C_c18d60_1* el0 = ar0 + 4;
    do {
        el0 = el0 - 1;
        el0->m0 = nullptr;
    } while (el0 != ar0);
    C_c18d60_2* ar1 = &m3f0;
    C_c18d60_2* el1 = ar1 + 12;
    do {
        el1 = el1 - 1;
        el1->m0 = nullptr;
    } while (el1 != ar1);
    m454 = 0;
    m458 = 0;
    ma4 = x8_8 | 4097;
}
}

namespace at_c18f30 {
struct C_c18f30_2;
struct C_c18f30;
struct C_c18f30_1;
struct C_c18f30_3;
struct C_c18f30_2 {
};
struct C_c18f30 {
    void sub_001da50();
    void f_c18f30();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_c18f30_2 m2c0;
    char _2c1[0x1f];
    C_c18f30_1* m2e0;
    char _2e8[0x110];
    Owner* m3f8;
    char _400[0x8];
    Owner* m408;
    char _410[0x8];
    Owner* m418;
    char _420[0x8];
    C_c18f30_3* m428;
    char _430[0x8];
    Owner* m438;
    char _440[0x8];
    Owner* m448;
};
struct C_c18f30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_c18f30_3 {
    void sub_0c1a180();
};
extern char data_1b52ef0;
extern char data_1c096c8;
void C_c18f30::f_c18f30() {
    Owner* x20_1 = m448;
    m0 = &data_1c096c8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m438;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m428->sub_0c1a180();
    Owner* x20_3 = m418;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m408;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m3f8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    C_c18f30_1* x0_2p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_001da50();
}
}

namespace at_c1a6c0 {
struct C_c1a6c0_1;
struct C_c1a6c0;
struct C_c1a6c0_2;
struct C_c1a6c0_1 {
    void sub_0c19ef0(unsigned);
};
struct C_c1a6c0 {
    void f_c1a6c0();
    char _0[0x2b0];
    C_c1a6c0_1 m2b0;
    char _2b1[0x18f];
    C_c1a6c0_2* m440;
    char _448[0x8];
    unsigned char m450;
};
struct C_c1a6c0_2 {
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
void C_c1a6c0::f_c1a6c0() {
    if (m450 == 3 || m440->v23(0) >> 0 & 1) {
        m2b0.sub_0c19ef0(3);
        return;
    }
}
}

namespace at_c1a730 {
struct C_c1a730_1;
struct C_c1a730;
struct C_c1a730_2;
struct C_c1a730_1 {
    void sub_0c19ef0(unsigned);
};
struct C_c1a730 {
    void f_c1a730();
    char _0[0x2b0];
    C_c1a730_1 m2b0;
    char _2b1[0x18f];
    C_c1a730_2* m440;
    char _448[0x8];
    unsigned char m450;
};
struct C_c1a730_2 {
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
void C_c1a730::f_c1a730() {
    if (m450 == 3 || m440->v23(0) >> 0 & 1) {
        m2b0.sub_0c19ef0(0);
        return;
    }
}
}

namespace at_c1b030 {
struct C_c1b030;
struct C_c1b030_1;
struct C_c1b030_2;
struct C_c1b030 {
    void sub_0943e90(void*, void*, void*);
    void f_c1b030(void* x1);
    void* m0;
};
struct C_c1b030_1 {
    void* m0;
    unsigned long m8;
};
struct C_c1b030_2 {
    void* m0;
    void* m8;
};
extern char data_16cec3b;
extern char data_1c098f8;
void C_c1b030::f_c1b030(void* x1) {
    C_c1b030_1 fr10;
    C_c1b030_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16cec3b;
    fr10.m8 = 14;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c098f8;
}
}

namespace at_c1cd20 {
struct C_c1cd20_0 {
    void sub_0c1cd30(void*);
};
void f_c1cd20(void* x0, C_c1cd20_0* x1, void* x2) {
    x1->sub_0c1cd30(x2);
}
}

namespace at_c1cee0 {
struct C_c1cee0_2;
struct C_c1cee0;
struct C_c1cee0_1;
struct C_c1cee0_2 {
};
struct C_c1cee0 {
    void sub_0c1cf20(unsigned);
    void f_c1cee0(unsigned long x1);
    char _0[0x2b0];
    C_c1cee0_2 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
struct C_c1cee0_1 {
    void sub_0c19ef0(unsigned);
};
void C_c1cee0::f_c1cee0(unsigned long x1) {
    C_c1cee0_1* ad0 = (C_c1cee0_1*)&m2b0;
    if (m2bd != 0) {
        return;
    }
    sub_0c1cf20((unsigned)x1);
    ad0->sub_0c19ef0(2);
}
}

namespace at_c1d4e0 {
struct C_c1d4e0_3;
struct C_c1d4e0;
struct C_c1d4e0_1;
struct C_c1d4e0_5;
struct C_c1d4e0_2;
struct C_c1d4e0_4;
struct C_c1d4e0_3 {
};
struct C_c1d4e0 {
    void sub_0c1cf20(void*);
    void f_c1d4e0(C_c1d4e0_2* x1);
    char _0[0x2b0];
    C_c1d4e0_3 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
struct C_c1d4e0_1 {
    void sub_0c19ef0(unsigned);
};
struct C_c1d4e0_5 {
};
struct C_c1d4e0_2 {
    char _0[0x40];
    C_c1d4e0_4* m40;
    char _48[0x8];
    C_c1d4e0_5 m50;
};
struct C_c1d4e0_4 {
    char _0[0xd];
    unsigned char md;
};
void C_c1d4e0::f_c1d4e0(C_c1d4e0_2* x1) {
    C_c1d4e0_1* ad0 = (C_c1d4e0_1*)&m2b0;
    if (m2bd != 0 || x1->m40->md == 3) {
        return;
    }
    sub_0c1cf20(&x1->m50);
    ad0->sub_0c19ef0(2);
}
}

namespace at_c1d650 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_c1d650_0;
struct C_c1d650_1;
struct C_c1d650_0 {
    char _0[0x2bd];
    unsigned char m2bd;
};
struct C_c1d650_1 {
    C_c1d650_0* m0;
    Owner* m8;
};
void sub_0c18b30(void*) noexcept;
Two sub_0c1d740(unsigned, void*);
Two f_c1d650(C_c1d650_1* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_c1d650_0* x21_2;
    Two x21_3;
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
        sub_0c18b30(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x21_2, (Owner*)x19_1)) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        new ((void*)&x21_3) Two(sub_0c1d740(x21_2->m2bd, x1));
    }
    return x21_3;
}
}

namespace at_c1da80 {
struct C_c1da80;
struct C_c1da80_1;
struct C_c1da80_2;
struct C_c1da80_3;
struct C_c1da80_4;
struct C_c1da80 {
    void f_c1da80(void* x1);
    C_c1da80_1* m0;
    Owner* m8;
};
struct C_c1da80_1 {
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
struct C_c1da80_2 {
    void sub_0829e50(void*, unsigned);
    C_c1da80_1* m0;
    Owner* m8;
};
struct C_c1da80_3 {
    unsigned char m0;
};
struct C_c1da80_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b511c8;
extern C_c1da80_3 data_1cab3b0;
extern __attribute__((aligned(8))) C_c1da80_4 data_1cab3b8;
void C_c1da80::f_c1da80(void* x1) {
    Owner* x19_2;
    C_c1da80_1* x21_1;
    C_c1da80_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
Lc1dab0:;
    if (!x21_1) {
        goto Lc1db24;
    }
Lc1dab4:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto Lc1db24;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto Lc1db2c;
    }
n4:;
    x19_2->__add_shared();
    goto Lc1db2c;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto Lc1dab4;
    }
Lc1db24:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Lc1db2c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(x1, 0);
    c4.on = false;
    }
    if (x19_2) {
        goto Lc1db6c;
    }
Lc1db58:;
    return;
Lc1db6c:;
    x19_2->__release_shared();
    goto Lc1db58;
}
}

}
// family 0x0c146b0 _ZN3per9at_c146b08C_c146b08f_c146b0Ev
// family 0x0c14fa0 _ZN3per9at_c14fa08C_c14fa08f_c14fa0Ev
// family 0x0c14fd0 _ZN3per9at_c14fd08C_c14fd08f_c14fd0Ev
// family 0x0c15040 _ZN3per9at_c150408C_c150408f_c15040Ev
// family 0x0c17680 _ZN3per9at_c176808C_c176808f_c17680Ev
// family 0x0c18120 _ZN3per9at_c181208C_c181208f_c18120Ev
// family 0x0c181f0 _ZN3per9at_c181f08C_c181f08f_c181f0EPNS0_10C_c181f0_1E
// family 0x0c18d60 _ZN3per9at_c18d608C_c18d608f_c18d60EPv
// family 0x0c18f30 _ZN3per9at_c18f308C_c18f308f_c18f30Ev
// family 0x0c1a6c0 _ZN3per9at_c1a6c08C_c1a6c08f_c1a6c0Ev
// family 0x0c1a730 _ZN3per9at_c1a7308C_c1a7308f_c1a730Ev
// family 0x0c1b030 _ZN3per9at_c1b0308C_c1b0308f_c1b030EPv
// family 0x0c1cd20 _ZN3per9at_c1cd208f_c1cd20EPvPNS0_10C_c1cd20_0ES1_
// family 0x0c1cee0 _ZN3per9at_c1cee08C_c1cee08f_c1cee0Em
// family 0x0c1d4e0 _ZN3per9at_c1d4e08C_c1d4e08f_c1d4e0EPNS0_10C_c1d4e0_2E
// family 0x0c1d650 _ZN3per9at_c1d6508f_c1d650EPNS0_10C_c1d650_1EPv
// family 0x0c1da80 _ZN3per9at_c1da808C_c1da808f_c1da80EPv
