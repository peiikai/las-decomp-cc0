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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_f80140 {
struct C_f80140;
struct C_f80140_1;
struct C_f80140_2;
struct C_f80140_3;
struct C_f80140_4;
struct C_f80140 {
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
    virtual unsigned v12();
    void f_f80140();
    char _8[0x410];
    C_f80140_1* m418;
    char _420[0x14610];
    C_f80140_2* m14a30;
    char _14a38[0x8];
    unsigned m14a40;
};
struct C_f80140_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f80140_2 {
    void sub_0f82360(unsigned);
};
struct C_f80140_3 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f80140_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
unsigned sub_0f8c520();
extern char data_1b50000;
extern C_f80140_3 data_1c971c0;
extern C_f80140_4 data_1cab1d8;
void C_f80140::f_f80140() {
    C_f80140_1* x0_1;
    C_f80140_2* x0_3;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m418;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535) || !(sub_0f8c520() >> 0 & 1)) {
        x0_3 = m14a30;
        if (x0_3) {
            x0_3->sub_0f82360(m14a40);
        }
        if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            cw.on = true;
            data_1c971c0.sub_0ecc6e0();
            cw.on = false;
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        data_1c971c0.sub_0eda1b0(v12());
        return;
    }
}
}

namespace at_f806f0 {
struct C_f806f0_0;
struct C_f806f0_1;
struct C_f806f0_2;
struct C_f806f0_3;
struct C_f806f0_4;
struct C_f806f0_0 {
    char _0[0x108b8];
    C_f806f0_1* m108b8;
    char _108c0[0x10];
    C_f806f0_2* m108d0;
    char _108d8[0x10];
    C_f806f0_3* m108e8;
    char _108f0[0x10];
    C_f806f0_4* m10900;
    char _10908[0x40fa];
    unsigned char m14a02;
    unsigned char m14a03;
};
struct C_f806f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f806f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_f806f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f806f0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void sub_0f35ce0(unsigned long);
void f_f806f0(C_f806f0_0* x0) {
    unsigned long x8_3 = x0->m14a02;
    if ((unsigned)x8_3 == 1) {
        x0->m14a03 = 1;
        x0->m14a02 = 0;
        x0->m108e8->v4(0);
        x0->m10900->v4(0);
        x0->m108b8->v4(0);
        x0->m108d0->v4(1);
        x0->m108d0->v29();
        x8_3 = x0->m14a02;
    }
    sub_0f35ce0((unsigned long)x0 + (unsigned long)(unsigned)x8_3 * 360 + 67248);
}
}

namespace at_f807e0 {
struct C_f807e0_0;
struct C_f807e0_2;
struct C_f807e0_1;
struct C_f807e0_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f807e0_2 {
};
struct C_f807e0_1 {
    char _0[0x80];
    C_f807e0_2 m80;
    char _81[0x14981];
    unsigned char m14a02;
};
void sub_0f7f6d0(void*, unsigned);
void f_f807e0(C_f807e0_1* x0) {
    C_f807e0_0* x0_1 = *(C_f807e0_0**)((char*)((unsigned long)x0->m14a02 * 360 + (unsigned long)x0) + 67480);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0f7f6d0(&x0->m80, 7);
        return;
    }
}
}

namespace at_f80860 {
struct C_f80860_2;
struct C_f80860_7;
struct C_f80860_8;
struct C_f80860_9;
struct C_f80860;
struct C_f80860_1;
struct C_f80860_3;
struct C_f80860_4;
struct C_f80860_5;
struct C_f80860_6;
struct C_f80860_10;
struct C_f80860_11;
struct C_f80860_12;
struct C_f80860_2 {
    void sub_0f8c980(void*);
};
struct C_f80860_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f80860_10* v9();
};
struct C_f80860_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f80860_11* v9();
};
struct C_f80860_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f80860_12* v9();
};
struct C_f80860 {
    void f_f80860();
    char _0[0x448];
    C_f80860_1* m448;
    char _450[0x48];
    C_f80860_2 m498;
    char _499[0x17];
    C_f80860_7 m4b0;
    char _4b8[0x4078];
    C_f80860_8 m4530;
    char _4538[0x4078];
    C_f80860_9 m85b0;
    char _85b8[0xc448];
    unsigned char m14a00;
};
struct C_f80860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f80860_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f80860_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f80860_5 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f80860_6 {
    void* m0;
    unsigned long m8;
};
struct C_f80860_10 {
    char _0[0x18];
    C_f80860_3* m18;
};
struct C_f80860_11 {
    char _0[0x18];
    C_f80860_4* m18;
};
struct C_f80860_12 {
    char _0[0x18];
    C_f80860_5* m18;
};
extern char data_16ca28a;
void C_f80860::f_f80860() {
    C_f80860_1* x0_1;
    C_f80860_1* x0_2;
    C_f80860_2* x0_3;
    C_f80860_3* x8_13;
    C_f80860_4* x8_18;
    C_f80860_5* x8_23;
    C_f80860_6 fr0;
    x0_1 = m448;
    x0_1->v4(1);
    x0_2 = m448;
    x0_2->v24(-1.0f);
    x0_3 = &m498;
    fr0.m0 = &data_16ca28a;
    fr0.m8 = 24;
    x0_3->sub_0f8c980(&fr0);
    if (m14a00 == 0) {
        goto Lf808fc;
    }
n1:;
    x8_13 = itself(m4b0).v9()->m18;
    x8_13->m58 = x8_13->m58 | 1;
    if (m14a00 == 1) {
        goto Lf8092c;
    }
Lf808fc:;
    x8_18 = itself(m4530).v9()->m18;
    x8_18->m58 = x8_18->m58 | 1;
    if (m14a00 == 2) {
        goto Lf80950;
    }
Lf8092c:;
    x8_23 = itself(m85b0).v9()->m18;
    x8_23->m58 = x8_23->m58 | 1;
Lf80950:;
}
}

namespace at_f80960 {
struct C_f80960_0;
struct C_f80960_2;
struct C_f80960_1;
struct C_f80960_3;
struct C_f80960_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    char _8[0x18];
    float m20;
};
struct C_f80960_2 {
};
struct C_f80960_1 {
    char _0[0x80];
    C_f80960_2 m80;
    char _81[0x3af];
    C_f80960_3* m430;
    char _438[0x10];
    C_f80960_0* m448;
    char _450[0x145b0];
    unsigned char m14a00;
};
struct C_f80960_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
void sub_0f3df60(unsigned long);
void sub_0f7f6d0(void*, unsigned);
void f_f80960(C_f80960_1* x0) {
    C_f80960_0* x0_1 = x0->m448;
    float s0_1 = x0_1->m20;
    if (s0_1 == 0.0f) {
        x0_1->v4(0, s0_1);
        x0->m430->v4(1);
        x0->m430->v29();
        sub_0f3df60((unsigned long)x0->m14a00 * 16512 + (unsigned long)x0 + 1200);
        sub_0f7f6d0(&x0->m80, 2);
        return;
    }
}
}

namespace at_f809f0 {
struct C_f809f0_0 {
    char _0[0x14a02];
    unsigned char m14a02;
};
void sub_0f35ce0(unsigned long);
void f_f809f0(C_f809f0_0* x0) {
    sub_0f35ce0((unsigned long)x0->m14a02 * 360 + (unsigned long)x0 + 67248);
}
}

namespace at_f80a20 {
struct C_f80a20_0;
struct C_f80a20_1;
struct C_f80a20_7;
struct C_f80a20_2;
struct C_f80a20_3;
struct C_f80a20_4;
struct C_f80a20_5;
struct C_f80a20_6;
struct C_f80a20_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f80a20_1 {
    char _0[0x10750];
    C_f80a20_3* m10750;
    char _10758[0x10];
    C_f80a20_4* m10768;
    char _10770[0x10];
    C_f80a20_5* m10780;
    char _10788[0x10];
    C_f80a20_6* m10798;
};
struct C_f80a20_7 {
};
struct C_f80a20_2 {
    char _0[0x80];
    C_f80a20_7 m80;
    char _81[0x14981];
    unsigned char m14a02;
};
struct C_f80a20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f80a20_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f80a20_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f80a20_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
};
void sub_0f7f6d0(void*, unsigned);
void f_f80a20(C_f80a20_2* x0) {
    C_f80a20_0* x0_1 = *(C_f80a20_0**)((char*)((unsigned long)x0->m14a02 * 360 + (unsigned long)x0) + 67480);
    float s8_1 = x0_1->m20;
    float s0_1 = (float)(x0_1->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        C_f80a20_1* x20_2 = (C_f80a20_1*)((unsigned long)x0->m14a02 * 360 + (unsigned long)x0);
        x20_2->m10798->v4(0, s0_1);
        x20_2->m10750->v4(0);
        x20_2->m10768->v4(0);
        x20_2->m10780->v4(1);
        x20_2->m10780->v24(1.0f);
        sub_0f7f6d0(&x0->m80, 9);
        return;
    }
}
}

namespace at_f80fa0 {
struct C_f80fa0_2;
struct C_f80fa0;
struct C_f80fa0_1;
struct C_f80fa0_2 {
    void sub_0f7f6d0(unsigned);
};
struct C_f80fa0 {
    void f_f80fa0();
    char _0[0x80];
    C_f80fa0_2 m80;
    char _81[0x14983];
    unsigned char m14a04;
    char _14a05[0x3];
    float m14a08;
};
struct C_f80fa0_1 {
    float m0;
};
extern C_f80fa0_1 data_1cc6e88;
void C_f80fa0::f_f80fa0() {
    if (m14a04 != 0 && m14a08 <= 0.0f) {
        m80.sub_0f7f6d0(11);
    }
    float s0_2 = data_1cc6e88.m0;
    float s0_3 = m14a08 - s0_2;
    m14a08 = (s0_3 < 0.0f ? 0.0f : s0_3);
}
}

namespace at_f81130 {
struct C_f81130_2;
struct C_f81130;
struct C_f81130_1;
struct C_f81130_2 {
    void sub_0f7f6d0(unsigned);
};
struct C_f81130 {
    void f_f81130();
    char _0[0x80];
    C_f81130_2 m80;
    char _81[0x14987];
    float m14a08;
};
struct C_f81130_1 {
    float m0;
};
extern C_f81130_1 data_1cc6e88;
void C_f81130::f_f81130() {
    float s0_1 = m14a08;
    if (s0_1 <= 0.0f) {
        m80.sub_0f7f6d0(12);
        s0_1 = m14a08;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    m14a08 = (s0_2 < 0.0f ? 0.0f : s0_2);
}
}

namespace at_f81190 {
struct C_f81190;
struct C_f81190_1;
struct C_f81190 {
    void f_f81190();
    char _0[0x14a00];
    unsigned char m14a00;
};
struct C_f81190_1 {
    void sub_0e57100(unsigned);
    char _0[0x8];
    Owner* m8;
};
extern Single<88>* data_1cc2c48;
void C_f81190::f_f81190() {
    C_f81190_1 fr0;
    (void*)fresh<88,83>(data_1cc2c48);
    fr0.sub_0e57100(m14a00);
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f81820 {
struct C_f81820_5;
struct C_f81820;
struct C_f81820_1;
struct C_f81820_2;
struct C_f81820_3;
struct C_f81820_4;
struct C_f81820_5 {
    float sub_0f7f6d0(unsigned);
};
struct C_f81820 {
    void f_f81820();
    char _0[0x80];
    C_f81820_5 m80;
    char _81[0x3df];
    C_f81820_1* m460;
};
struct C_f81820_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f81820_2 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_f81820_3 {
    void sub_009d3b0();
};
struct C_f81820_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
unsigned sub_0f81b80();
unsigned sub_0f81d40();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba72c;
extern char data_16de811;
extern char data_1b50000;
extern C_f81820_3 data_1ca1d70;
extern C_f81820_4 data_1cab240;
void C_f81820::f_f81820() {
    C_f81820_1* x0_1;
    C_f81820_2 fr0;
    x0_1 = m460;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (sub_0f81b80() >> 0 & 1) {
            m80.sub_0f7f6d0(13);
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c17_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c17_)> c17{c17_, true};
                data_1ca1d70.sub_009d3b0();
                c17.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16de811;
            fr0.m8 = 12;
            fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
        }
        if (sub_0f81d40() >> 0 & 1) {
            m80.sub_0f7f6d0(13);
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c18_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c18_)> c18{c18_, true};
                data_1ca1d70.sub_009d3b0();
                c18.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16ba72c;
            fr0.m8 = 12;
            fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
        }
    }
}
}

namespace at_f819b0 {
struct C_f819b0_1;
struct C_f819b0;
struct C_f819b0_1 {
    void sub_0f35ce0();
};
struct C_f819b0 {
    void f_f819b0();
    char _0[0x106b0];
    C_f819b0_1 m106b0;
};
void C_f819b0::f_f819b0() {
    m106b0.sub_0f35ce0();
}
}

namespace at_f819c0 {
struct C_f819c0_2;
struct C_f819c0;
struct C_f819c0_1;
struct C_f819c0_2 {
    void sub_0f7f6d0(unsigned);
};
struct C_f819c0 {
    void f_f819c0();
    char _0[0x80];
    C_f819c0_2 m80;
    char _81[0x10717];
    C_f819c0_1* m10798;
};
struct C_f819c0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f819c0::f_f819c0() {
    C_f819c0_1* x0_1 = m10798;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7f6d0(4);
        return;
    }
}
}

namespace at_f82140 {
struct C_f82140;
struct C_f82140_1;
struct C_f82140_2;
struct C_f82140_3;
struct C_f82140 {
    void f_f82140();
    char _0[0x8];
    C_f82140_1* m8;
    char _10[0x8];
    C_f82140_2* m18;
};
struct C_f82140_1 {
    C_f82140_3* m0;
};
struct C_f82140_2 {
    char _0[0x14a04];
    unsigned char m14a04;
};
struct C_f82140_3 {
    char _0[0x20];
    void* m20;
};
void C_f82140::f_f82140() {
    C_f82140_1* x8_1 = m8;
    void* x9_2 = x8_1->m0->m20;
    C_f82140_2* x19_1 = m18;
    x19_1->m14a04 = ((unsigned (*)(unsigned long))x9_2)((unsigned long)x8_1);
}
}

namespace at_f823c0 {
struct C_f823c0;
struct C_f823c0_1;
struct C_f823c0_2;
struct C_f823c0 {
    void f_f823c0();
    char _0[0x400];
    C_f823c0_1* m400;
    char _408[0x10];
    C_f823c0_2* m418;
};
struct C_f823c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f823c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f823c0::f_f823c0() {
    m400->v4(0);
    m418->v4(1);
    m418->v24(1.0f);
}
}

namespace at_f82610 {
struct C_f82610;
struct C_f82610_1;
struct C_f82610 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void f_f82610();
    void* m0;
    char _8[0x70];
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    unsigned char ma8;
};
struct C_f82610_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16b70d9;
extern char data_1c2fdd8;
void C_f82610::f_f82610() {
    C_f82610_1 fr0;
    m0 = &data_1c2fdd8;
    fr0.m0 = &data_16b70d9;
    fr0.m8 = 14;
    sub_0e591d0(&fr0, 43, 1, 0);
    m0 = &data_1c2fdd8;
    ma8 = 0;
    m98 = nullptr;
    ma0 = nullptr;
    m88 = nullptr;
    m90 = nullptr;
    m78 = nullptr;
    m80 = nullptr;
}
}

namespace at_f826b0 {
struct C_f826b0;
struct C_f826b0_1;
struct C_f826b0_2;
struct C_f826b0_3;
struct C_f826b0_4;
struct C_f826b0_5;
struct C_f826b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f826b0_5* v9();
    void f_f826b0();
    char _8[0x70];
    void* m78;
    Owner* m80;
    C_f826b0_3* m88;
    void* m90;
    Owner* m98;
    C_f826b0_3* ma0;
};
struct C_f826b0_1 {
    void* m0;
    Owner* m8;
    C_f826b0_3* m10;
};
struct C_f826b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_f826b0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f826b0_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f826b0_5 {
    char _0[0x18];
    C_f826b0_4* m18;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16bc054;
extern char data_16d6136;
void C_f826b0::f_f826b0() {
    C_f826b0_1 fr18;
    C_f826b0_2 fr8;
    fr8.m0 = &data_16bc054;
    fr8.m8 = 2;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = m80;
    m78 = x8_6;
    m80 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    m88 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16d6136;
    fr8.m8 = 3;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_15 = fr18.m0;
    Owner* x9_6 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_3 = m98;
    m90 = x8_15;
    m98 = x9_6;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m88->v4(0);
    ma0->v4(0);
    C_f826b0_4* x8_25 = v9()->m18;
    x8_25->m58 = x8_25->m58 & 254;
}
}

namespace at_f82890 {
struct C_f82890;
struct C_f82890_1;
struct C_f82890_2;
struct C_f82890_3;
struct C_f82890_4;
struct C_f82890_5;
struct C_f82890_6;
struct C_f82890_7;
struct C_f82890_8;
struct C_f82890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f82890_7* v9();
    virtual void v10();
    virtual void v11();
    virtual unsigned v12();
    void sub_0f82ab0();
    void sub_0f82b10();
    void f_f82890();
    char _8[0x80];
    C_f82890_8* m88;
    char _90[0x10];
    C_f82890_1* ma0;
    unsigned char ma8;
};
struct C_f82890_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    unsigned char m24;
};
struct C_f82890_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f82890_3 {
    char _0[0x120];
    unsigned char m120;
};
struct C_f82890_4 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f82890_5 {
    unsigned char m0;
};
struct C_f82890_6 {
    C_f82890_3* m0;
};
struct C_f82890_7 {
    char _0[0x18];
    C_f82890_2* m18;
};
struct C_f82890_8 {
    char _0[0x24];
    unsigned char m24;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f82890_4 data_1c971c0;
extern C_f82890_5 data_1cab1d8;
extern __attribute__((aligned(8))) C_f82890_6 data_1cc1368;
void C_f82890::f_f82890() {
    C_f82890_1* x0_16;
    C_f82890_1* x0_2;
    C_f82890_2* x8_22;
    C_f82890_3* x8_24;
    unsigned x8_25;
    C_f82890_2* x8_29;
    unsigned x8_4;
    unsigned long x8_8;
    unsigned x9_1;
    unsigned x9_2;
    unsigned x9_5;
    x9_1 = v9()->m18->m58;
    x8_4 = ma8;
    if (x9_1 >> 0 & 1) {
        goto Lf828f4;
    }
n1:;
    if (x8_4 != 0) {
        goto Lf82944;
    }
n2:;
    x9_2 = data_1cc1368.m0->m120;
    x8_8 = m88->m24;
    if (x9_2 == 1) {
        goto Lf82984;
    }
n3:;
    if ((unsigned)x8_8 != 0) {
        goto Lf8299c;
    }
Lf828e4:;
    return;
Lf828f4:;
    if (x8_4 == 0) {
        goto Lf829d0;
    }
n5:;
    x0_2 = ma0;
    if (x0_2->m20 != (float)(x0_2->sub_114c910() & 65535)) {
        goto Lf828e4;
    }
n6:;
    if ((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab1d8) == 0) {
        goto Lf82954;
    }
n8:;
    {
    auto c8_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c8_)> c8{c8_, true};
    data_1c971c0.sub_0ecc6e0();
    c8.on = false;
    }
    goto Lf82a4c;
Lf82944:;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n15;
    }
Lf82954:;
    data_1c971c0.sub_0eda1b0(v12());
    return;
Lf82984:;
    if ((unsigned)x8_8 != 0) {
        goto Lf828e4;
    }
Lf82988:;
    sub_0f82b10();
    return;
Lf8299c:;
    x8_22 = v9()->m18;
    x8_22->m58 = x8_22->m58 | 1;
Lf829bc:;
    sub_0f82ab0();
    return;
Lf829d0:;
    x8_24 = data_1cc1368.m0;
    x0_16 = ma0;
    x9_5 = x8_24->m120;
    x8_25 = x0_16->m24;
    if (x9_5 == 0) {
        goto Lf829f0;
    }
n11:;
    if (x8_25 != 0) {
        goto Lf82988;
    }
    goto Lf828e4;
Lf829f0:;
    if (x8_25 == 0) {
        goto Lf829bc;
    }
n13:;
    if (x0_16->m20 != (float)(x0_16->sub_114c910() & 65535)) {
        goto Lf828e4;
    }
n14:;
    x8_29 = v9()->m18;
    x8_29->m58 = x8_29->m58 & 254;
    goto Lf828e4;
n15:;
    {
    auto c9_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c9_)> c9{c9_, true};
    data_1c971c0.sub_0ecc6e0();
    c9.on = false;
    }
Lf82a4c:;
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto Lf82954;
}
}

namespace at_f82b10 {
struct C_f82b10;
struct C_f82b10_1;
struct C_f82b10_2;
struct C_f82b10_3;
struct C_f82b10_4;
struct C_f82b10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f82b10_2* v9();
    void f_f82b10();
    char _8[0x80];
    C_f82b10_3* m88;
    char _90[0x10];
    C_f82b10_4* ma0;
};
struct C_f82b10_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f82b10_2 {
    char _0[0x18];
    C_f82b10_1* m18;
};
struct C_f82b10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f82b10_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f82b10::f_f82b10() {
    C_f82b10_1* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
    m88->v4(1);
    ma0->v4(0);
    m88->v24(1.0f);
}
}

namespace at_f82b80 {
struct C_f82b80;
struct C_f82b80_1;
struct C_f82b80_2;
struct C_f82b80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f82b80_1* v9();
    void sub_0f82ab0();
    void f_f82b80();
    char _8[0xa0];
    unsigned char ma8;
};
struct C_f82b80_1 {
    char _0[0x18];
    C_f82b80_2* m18;
};
struct C_f82b80_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_f82b80::f_f82b80() {
    if ((unsigned long)v9()->m18->m58 >> 0 & 1) {
        sub_0f82ab0();
    }
    ma8 = 1;
}
}

namespace at_f837d0 {
struct C_f837d0_1;
struct C_f837d0;
struct C_f837d0_1 {
    void sub_0f83820(unsigned);
};
struct C_f837d0 {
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
    void f_f837d0();
    char _8[0xe8];
    C_f837d0_1 mf0;
};
void C_f837d0::f_f837d0() {
    mf0.sub_0f83820(1);
    v13();
}
}

namespace at_f83a60 {
struct C_f83a60_1;
struct C_f83a60;
struct C_f83a60_1 {
    void sub_0f83820(unsigned);
};
struct C_f83a60 {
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
    virtual unsigned v19();
    void f_f83a60();
    char _8[0xe8];
    C_f83a60_1 mf0;
};
void sub_0f84280(unsigned);
void C_f83a60::f_f83a60() {
    if (!(v19() >> 0 & 1)) {
        return;
    }
    sub_0f84280(1);
    mf0.sub_0f83820(2);
}
}

namespace at_f83d10 {
struct C_f83d10_0 {
    char _0[0x6e1];
    unsigned char m6e1;
};
void sub_0f35ce0(unsigned long);
void f_f83d10(C_f83d10_0* x0) {
    sub_0f35ce0((unsigned long)x0->m6e1 * 360 + (unsigned long)x0 + 680);
}
}

namespace at_f840a0 {
struct C_f840a0_2;
struct C_f840a0;
struct C_f840a0_1;
struct C_f840a0_2 {
    void sub_0f83820(unsigned);
};
struct C_f840a0 {
    void f_f840a0();
    char _0[0xf0];
    C_f840a0_2 mf0;
    char _f1[0x5cf];
    C_f840a0_1* m6c0;
};
struct C_f840a0_1 {
    char _0[0x44];
    unsigned char m44;
};
void C_f840a0::f_f840a0() {
    C_f840a0_1* x8_1 = m6c0;
    if (!x8_1 || !((unsigned long)x8_1->m44 >> 0 & 1)) {
        return;
    }
    mf0.sub_0f83820(2);
}
}

namespace at_f84280 {
struct C_f84280_0;
struct C_f84280_1;
struct C_f84280_2;
struct C_f84280_3;
struct C_f84280_0 {
    char _0[0x70];
    unsigned char m70;
    char _71[0x12d0];
    unsigned char m1341;
};
struct C_f84280_1 {
    void sub_0e855f0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_f84280_0* m18;
    Owner* m20;
};
struct C_f84280_2 {
    void sub_0ecc6e0();
};
struct C_f84280_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c27eb8;
extern C_f84280_2 data_1c971c0;
extern C_f84280_3 data_1cab1d8;
void f_f84280(unsigned p0) {
    Owner* x19_2;
    Owner* x19_3;
    Owner* x20_1;
    C_f84280_0* x8_4;
    C_f84280_0* x8_9;
    C_f84280_1 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1c971c0.sub_0ecc6e0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_0e855f0();
    x8_4 = fr8.m18;
    if (x8_4) {
        x20_1 = fr8.m20;
        if (x20_1) {
            x20_1->__add_shared();
            x8_4->m70 = p0 & 1;
            x20_1->__release_shared();
        } else {
            x8_4->m70 = p0 & 1;
        }
        if (!(p0 >> 0 & 1)) {
            x19_3 = fr8.m20;
            x8_9 = fr8.m18;
            if (x19_3) {
                x19_3->__add_shared();
                x8_9->m1341 = 0;
                x19_3->__release_shared();
            } else {
                x8_9->m1341 = 0;
            }
        }
    }
    x19_2 = fr8.m20;
    fr8.m0 = &data_1c27eb8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_f84630 {
struct C_f84630;
struct C_f84630_1;
struct C_f84630 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void f_f84630();
    void* m0;
    char _8[0x70];
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    unsigned m98;
    unsigned short m9c;
    unsigned char m9e;
    char _9f[0x21];
    void* mc0;
    char _c8[0x8];
    void* md0;
    char _d8[0xc0];
    void* m198;
    unsigned char m1a0;
    char _1a1[0x7];
    void* m1a8;
    void* m1b0;
    void* m1b8;
    void* m1c0;
    char _1c8[0x8];
    void* m1d0;
    void* m1d8;
};
struct C_f84630_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16bc02e;
extern char data_1b52ed0;
extern char data_1c2ff48;
extern char data_1c2ffc0;
void C_f84630::f_f84630() {
    C_f84630_1 fr0;
    m0 = &data_1c2ff48;
    fr0.m0 = &data_16bc02e;
    fr0.m8 = 15;
    sub_0e591d0(&fr0, 35, 1, 0);
    m9c = 65280;
    m78 = nullptr;
    m80 = nullptr;
    m9e = 255;
    m0 = &data_1c2ff48;
    m88 = nullptr;
    m98 = 0;
    mc0 = nullptr;
    md0 = nullptr;
    m1a0 = 0;
    m90 = &data_1c2ffc0;
    m198 = &data_1b52ed0;
    m1a8 = nullptr;
    m1c0 = nullptr;
    m1b8 = nullptr;
    m1b0 = nullptr;
    m1d0 = nullptr;
    m1d8 = nullptr;
}
}

namespace at_f84c60 {
struct C_f84c60_4;
struct C_f84c60;
struct C_f84c60_1;
struct C_f84c60_2;
struct C_f84c60_3;
struct C_f84c60_4 {
    void sub_0f84a10(unsigned);
};
struct C_f84c60 {
    void f_f84c60();
    char _0[0x88];
    C_f84c60_3* m88;
    C_f84c60_4 m90;
    char _91[0x13f];
    float m1d0;
    char _1d4[0x8];
    float m1dc;
};
struct C_f84c60_1 {
    float m0;
};
struct C_f84c60_2 {
    float m0;
};
struct C_f84c60_3 {
    char _0[0x59];
    unsigned char m59;
};
extern C_f84c60_1 data_16afbb8;
extern C_f84c60_2 data_1cc6e88;
void C_f84c60::f_f84c60() {
    float s0_2 = data_1cc6e88.m0 + m1dc;
    float s1_2 = m1d0;
    m1dc = s0_2;
    if (s1_2 <= s0_2) {
        m1dc = s1_2;
        m90.sub_0f84a10(2);
        s0_2 = m1dc;
        s1_2 = m1d0;
    }
    m88->m59 = (unsigned)(int)(s0_2 / s1_2 * data_16afbb8.m0);
}
}

namespace at_f84cd0 {
struct C_f84cd0_2;
struct C_f84cd0;
struct C_f84cd0_1;
struct C_f84cd0_2 {
    void sub_0f84a10(unsigned);
};
struct C_f84cd0 {
    void f_f84cd0();
    char _0[0x90];
    C_f84cd0_2 m90;
    char _91[0x143];
    float m1d4;
    unsigned m1d8;
    unsigned m1dc;
};
struct C_f84cd0_1 {
    float m0;
};
extern C_f84cd0_1 data_1cc6e88;
void C_f84cd0::f_f84cd0() {
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m1d4 - s0_1;
    m1d4 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        return;
    }
    m1dc = m1d8;
    m90.sub_0f84a10(3);
}
}

namespace at_f84d10 {
struct C_f84d10_3;
struct C_f84d10;
struct C_f84d10_1;
struct C_f84d10_2;
struct C_f84d10_3 {
    void sub_0f84a10(unsigned);
};
struct C_f84d10 {
    float f_f84d10();
    char _0[0x88];
    C_f84d10_1* m88;
    C_f84d10_3 m90;
    char _91[0x147];
    float m1d8;
    float m1dc;
};
struct C_f84d10_1 {
    char _0[0x59];
    unsigned char m59;
};
struct C_f84d10_2 {
    float m0;
};
extern C_f84d10_2 data_1cc6e88;
float C_f84d10::f_f84d10() {
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m1dc - s0_1;
    m1dc = s0_2;
    if (s0_2 <= 0.0f) {
        m1dc = 0;
        m90.sub_0f84a10(0);
        s0_2 = m1dc;
    }
    float s0_4 = s0_2 / m1d8 * 255.0f;
    C_f84d10_1* x9_1 = m88;
    x9_1->m59 = (unsigned)(int)s0_4;
    return s0_4;
}
}

namespace at_f84d80 {
struct C_f84d80;
struct C_f84d80_1;
struct C_f84d80 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void f_f84d80();
    void* m0;
    char _8[0x78];
    void* m80;
    unsigned m88;
    unsigned short m8c;
    unsigned char m8e;
    char _8f[0x21];
    void* mb0;
    char _b8[0x8];
    void* mc0;
    char _c8[0xc0];
    void* m188;
    unsigned char m190;
    char _191[0x7];
    void* m198;
    void* m1a0;
    void* m1a8;
    void* m1b0;
    char _1b8[0x8];
    void* m1c0;
    void* m1c8;
    void* m1d0;
    void* m1d8;
    void* m1e0;
    void* m1e8;
    void* m1f0;
    void* m1f8;
    void* m200;
};
struct C_f84d80_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16dc9c2;
extern char data_1b52ed0;
extern char data_1c2fff0;
extern char data_1c30068;
void C_f84d80::f_f84d80() {
    C_f84d80_1 fr0;
    m0 = &data_1c2fff0;
    fr0.m0 = &data_16dc9c2;
    fr0.m8 = 17;
    sub_0e591d0(&fr0, 41, 1, 0);
    m8c = 65280;
    m1a8 = nullptr;
    m1b0 = nullptr;
    m8e = 255;
    m80 = &data_1c30068;
    m0 = &data_1c2fff0;
    m88 = 0;
    mb0 = nullptr;
    mc0 = nullptr;
    m188 = &data_1b52ed0;
    m190 = 0;
    m1c0 = nullptr;
    m198 = nullptr;
    m1a0 = nullptr;
    m1f8 = nullptr;
    m200 = nullptr;
    m1e8 = nullptr;
    m1f0 = nullptr;
    m1d8 = nullptr;
    m1e0 = nullptr;
    m1c8 = nullptr;
    m1d0 = nullptr;
}
}

namespace at_f854b0 {
struct C_f854b0;
struct C_f854b0_1;
struct C_f854b0_2;
struct C_f854b0_3;
struct C_f854b0_4;
struct C_f854b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f854b0_2* v9();
    void f_f854b0();
    char _8[0x1c8];
    C_f854b0_3* m1d0;
    char _1d8[0x28];
    C_f854b0_4* m200;
};
struct C_f854b0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f854b0_2 {
    char _0[0x18];
    C_f854b0_1* m18;
};
struct C_f854b0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f854b0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f854b0::f_f854b0() {
    C_f854b0_1* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
    m1d0->v4(1);
    m200->v4(0);
    m1d0->v24(1.0f);
}
}

namespace at_f85520 {
struct C_f85520_2;
struct C_f85520;
struct C_f85520_1;
struct C_f85520_2 {
    void sub_0f85300(unsigned);
};
struct C_f85520 {
    void f_f85520();
    char _0[0x80];
    C_f85520_2 m80;
    char _81[0x14f];
    C_f85520_1* m1d0;
};
struct C_f85520_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f85520::f_f85520() {
    C_f85520_1* x0_1 = m1d0;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_0f85300(2);
}
}

namespace at_f85580 {
struct C_f85580;
struct C_f85580_1;
struct C_f85580_2;
struct C_f85580_3;
struct C_f85580 {
    void f_f85580();
    char _0[0x1d0];
    C_f85580_1* m1d0;
    char _1d8[0x10];
    C_f85580_2* m1e8;
    char _1f0[0x10];
    C_f85580_3* m200;
};
struct C_f85580_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f85580_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v25(unsigned, float);
};
struct C_f85580_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f85580::f_f85580() {
    m1d0->v4(0);
    m200->v4(0);
    m1e8->v4(1);
    m1e8->v25(1, 1.0f);
}
}

namespace at_f85600 {
struct C_f85600;
struct C_f85600_1;
struct C_f85600_2;
struct C_f85600 {
    void f_f85600();
    char _0[0x1d0];
    C_f85600_1* m1d0;
    char _1d8[0x28];
    C_f85600_2* m200;
};
struct C_f85600_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f85600_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f85600::f_f85600() {
    m1d0->v4(0);
    m200->v4(1);
    m200->v24(1.0f);
}
}

namespace at_f85660 {
struct C_f85660_2;
struct C_f85660;
struct C_f85660_1;
struct C_f85660_2 {
    void sub_0f85300(unsigned);
};
struct C_f85660 {
    void f_f85660();
    char _0[0x80];
    C_f85660_2 m80;
    char _81[0x17f];
    C_f85660_1* m200;
};
struct C_f85660_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f85660::f_f85660() {
    C_f85660_1* x0_1 = m200;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_0f85300(0);
}
}

namespace at_f856c0 {
struct C_f856c0;
struct C_f856c0_1;
struct C_f856c0 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void f_f856c0();
    void* m0;
    char _8[0x78];
    void* m80;
    unsigned m88;
    unsigned short m8c;
    unsigned char m8e;
    char _8f[0x21];
    void* mb0;
    char _b8[0x8];
    void* mc0;
    char _c8[0x120];
    void* m1e8;
    unsigned char m1f0;
    char _1f1[0x7];
    void* m1f8;
    void* m200;
    void* m208;
    void* m210;
    void* m218;
    void* m220;
    char _228[0x8];
    void* m230;
    void* m238;
    void* m240;
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    void* m270;
    void* m278;
    void* m280;
    void* m288;
    unsigned m290;
};
struct C_f856c0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16bc03e;
extern char data_1be2fe8;
extern char data_1c30098;
extern char data_1c30110;
void C_f856c0::f_f856c0() {
    C_f856c0_1 fr0;
    m0 = &data_1c30098;
    fr0.m0 = &data_16bc03e;
    fr0.m8 = 21;
    sub_0e591d0(&fr0, 42, 1, 0);
    m8c = 65280;
    m1f8 = nullptr;
    m200 = nullptr;
    m8e = 255;
    m80 = &data_1c30110;
    m0 = &data_1c30098;
    m88 = 0;
    mb0 = nullptr;
    mc0 = nullptr;
    m1e8 = &data_1be2fe8;
    m1f0 = 0;
    m220 = nullptr;
    m218 = nullptr;
    m210 = nullptr;
    m208 = nullptr;
    m290 = 0;
    m288 = nullptr;
    m280 = nullptr;
    m278 = nullptr;
    m270 = nullptr;
    m268 = nullptr;
    m260 = nullptr;
    m258 = nullptr;
    m250 = nullptr;
    m248 = nullptr;
    m240 = nullptr;
    m238 = nullptr;
    m230 = nullptr;
}
}

namespace at_f85fa0 {
struct C_f85fa0;
struct C_f85fa0_1;
struct C_f85fa0_2;
struct C_f85fa0_3;
struct C_f85fa0_4;
struct C_f85fa0_5;
struct C_f85fa0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f85fa0_2* v9();
    void f_f85fa0();
    char _8[0x238];
    C_f85fa0_3* m240;
    char _248[0x10];
    C_f85fa0_4* m258;
    char _260[0x10];
    C_f85fa0_5* m270;
};
struct C_f85fa0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f85fa0_2 {
    char _0[0x18];
    C_f85fa0_1* m18;
};
struct C_f85fa0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f85fa0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
struct C_f85fa0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f85fa0::f_f85fa0() {
    C_f85fa0_1* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
    m240->v4(1);
    m270->v4(0);
    m258->v4(0);
    m240->v24(1.0f);
}
}

namespace at_f86030 {
struct C_f86030_2;
struct C_f86030;
struct C_f86030_1;
struct C_f86030_2 {
    void sub_0f85df0(unsigned);
};
struct C_f86030 {
    void f_f86030();
    char _0[0x80];
    C_f86030_2 m80;
    char _81[0x1bf];
    C_f86030_1* m240;
};
struct C_f86030_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f86030::f_f86030() {
    C_f86030_1* x0_1 = m240;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f85df0(2);
        return;
    }
}
}

namespace at_f86090 {
struct C_f86090;
struct C_f86090_1;
struct C_f86090_2;
struct C_f86090 {
    void f_f86090();
    char _0[0x240];
    C_f86090_1* m240;
    char _248[0x10];
    C_f86090_2* m258;
};
struct C_f86090_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f86090_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f86090::f_f86090() {
    m240->v4(0);
    m258->v4(1);
    m258->v24(1.0f);
}
}

namespace at_f86170 {
struct C_f86170_2;
struct C_f86170;
struct C_f86170_1;
struct C_f86170_2 {
    void sub_0f85df0(unsigned);
};
struct C_f86170 {
    void f_f86170();
    char _0[0x80];
    C_f86170_2 m80;
    char _81[0x1ef];
    C_f86170_1* m270;
};
struct C_f86170_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f86170::f_f86170() {
    C_f86170_1* x0_1 = m270;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_0f85df0(0);
}
}

namespace at_f86260 {
struct C_f86260_2;
struct C_f86260;
struct C_f86260_1;
struct C_f86260_2 {
    void sub_0f85df0(unsigned);
};
struct C_f86260 {
    void f_f86260();
    char _0[0x80];
    C_f86260_2 m80;
    char _81[0x1bf];
    C_f86260_1* m240;
};
struct C_f86260_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f86260::f_f86260() {
    C_f86260_1* x0_1 = m240;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_0f85df0(5);
}
}

namespace at_f86320 {
struct C_f86320_5;
struct C_f86320;
struct C_f86320_1;
struct C_f86320_2;
struct C_f86320_3;
struct C_f86320_4;
struct C_f86320_5 {
    void sub_0f85df0(unsigned) noexcept;
};
struct C_f86320 {
    void f_f86320();
    char _0[0x80];
    C_f86320_5 m80;
    char _81[0x20f];
    float m290;
};
struct C_f86320_1 {
    void sub_0011b70(void*) noexcept;
    C_f86320_3* m0;
    Owner* m8;
};
struct C_f86320_2 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_f86320_3 {
    char _0[0xad];
    unsigned char mad;
};
struct C_f86320_4 {
    float m0;
};
void sub_0007370();
void sub_001bcf0();
extern C_f86320_4 data_1cc6e88;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_f86320::f_f86320() {
    C_f86320_1 fr0;
    fr0.sub_0011b70(((C_f86320_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    C_f86320_3* x8_3 = fr0.m0;
    if (x8_3) {
        float s0_1 = data_1cc6e88.m0;
        float s0_2 = m290 - s0_1;
        float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
        m290 = s0_3;
        if (s0_3 <= 0.0f && x8_3->mad != 3) {
            m80.sub_0f85df0(3);
        }
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f868c0 {
struct C_f868c0_3;
struct C_f868c0_2;
struct C_f868c0;
struct C_f868c0_1;
struct C_f868c0_3 {
    void sub_111f2b0();
    void* m0;
};
struct C_f868c0_2 {
};
struct C_f868c0 {
    void sub_0e59540();
    void f_f868c0();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_f868c0_2 m90;
    char _91[0x1f];
    C_f868c0_1* mb0;
    char _b8[0x180];
    Owner* m238;
    char _240[0x8];
    void* m248;
    Owner* m250;
    void* m258;
    Owner* m260;
    void* m268;
    Owner* m270;
    void* m278;
    Owner* m280;
    char _288[0x8];
    Owner* m290;
    char _298[0x10];
    Owner* m2a8;
    char _2b0[0x10];
    Owner* m2c0;
    char _2c8[0x8];
    C_f868c0_3 m2d0;
    char _2d8[0x10];
    Owner* m2e8;
    char _2f0[0x10];
    Owner* m300;
};
struct C_f868c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1bda908;
extern char data_1c30140;
void C_f868c0::f_f868c0() {
    m0 = &data_1c30140;
    m248 = nullptr;
    Owner* x20_1 = m250;
    m250 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m258 = nullptr;
    Owner* x20_2 = m260;
    m260 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m268 = nullptr;
    Owner* x20_3 = m270;
    m270 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m278 = nullptr;
    Owner* x20_4 = m280;
    m280 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m2d0.m0 = &data_1bda908;
    Owner* x21_1 = m300;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = m2e8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m2d0.sub_111f2b0();
    Owner* x20_6 = m2c0;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m2a8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m290;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m280;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m270;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m260;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m250;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m238;
    if (x20_13) {
        x20_13->__release_shared();
    }
    C_f868c0_1* x0_2p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0e59540();
}
}

namespace at_f87e30 {
struct C_f87e30;
struct C_f87e30_1;
struct C_f87e30_2;
struct C_f87e30_3;
struct C_f87e30 {
    void f_f87e30();
    char _0[0x298];
    C_f87e30_1* m298;
    char _2a0[0x10];
    C_f87e30_2* m2b0;
    char _2b8[0x10];
    C_f87e30_3* m2c8;
};
struct C_f87e30_1 {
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
};
struct C_f87e30_2 {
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
};
struct C_f87e30_3 {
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
};
void C_f87e30::f_f87e30() {
    m298->v28();
    m2b0->v28();
    m2c8->v28();
}
}

namespace at_f87e90 {
struct C_f87e90;
struct C_f87e90_1;
struct C_f87e90 {
    void f_f87e90();
    char _0[0x298];
    C_f87e90_1* m298;
};
struct C_f87e90_1 {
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
    virtual void v24(float);
};
void C_f87e90::f_f87e90() {
    m298->v24(1.0f);
}
}

namespace at_f87eb0 {
struct C_f87eb0_2;
struct C_f87eb0;
struct C_f87eb0_1;
struct C_f87eb0_2 {
    void sub_087f1b0(unsigned);
};
struct C_f87eb0 {
    void f_f87eb0();
    char _0[0x80];
    C_f87eb0_2 m80;
    char _81[0x217];
    C_f87eb0_1* m298;
};
struct C_f87eb0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f87eb0::f_f87eb0() {
    C_f87eb0_1* x0_1 = m298;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_087f1b0(2);
}
}

namespace at_f87f10 {
struct C_f87f10;
struct C_f87f10_1;
struct C_f87f10 {
    void f_f87f10();
    char _0[0x2b0];
    C_f87f10_1* m2b0;
};
struct C_f87f10_1 {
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
    virtual void v24(float);
};
void C_f87f10::f_f87f10() {
    m2b0->v24(1.0f);
}
}

namespace at_f87f30 {
struct C_f87f30_2;
struct C_f87f30;
struct C_f87f30_1;
struct C_f87f30_2 {
    void sub_087f1b0(unsigned);
};
struct C_f87f30 {
    void f_f87f30();
    char _0[0x80];
    C_f87f30_2 m80;
    char _81[0x22f];
    C_f87f30_1* m2b0;
};
struct C_f87f30_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f87f30::f_f87f30() {
    C_f87f30_1* x0_1 = m2b0;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_087f1b0(3);
}
}

namespace at_f88180 {
struct C_f88180;
struct C_f88180_1;
struct C_f88180_2;
struct C_f88180_3;
struct C_f88180_4;
struct C_f88180 {
    void f_f88180();
    char _0[0x2c8];
    C_f88180_4* m2c8;
};
struct C_f88180_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_f88180_2 {
    void sub_009d3b0();
};
struct C_f88180_3 {
    unsigned char m0;
};
struct C_f88180_4 {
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
    virtual float v24(float);
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c85ed;
extern char data_1b50000;
extern C_f88180_2 data_1ca1d70;
extern C_f88180_3 data_1cab240;
void C_f88180::f_f88180() {
    C_f88180_1 fr0;
    m2c8->v24(1.0f);
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1ca1d70.sub_009d3b0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16c85ed;
    fr0.m8 = 14;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_f88250 {
struct C_f88250_2;
struct C_f88250;
struct C_f88250_1;
struct C_f88250_2 {
    void sub_087f1b0(unsigned);
};
struct C_f88250 {
    void f_f88250();
    char _0[0x80];
    C_f88250_2 m80;
    char _81[0x247];
    C_f88250_1* m2c8;
};
struct C_f88250_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f88250::f_f88250() {
    C_f88250_1* x0_1 = m2c8;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_087f1b0(5);
}
}

namespace at_f88970 {
struct C_f88970;
struct C_f88970_1;
struct C_f88970_4;
struct C_f88970_5;
struct C_f88970_2;
struct C_f88970_3;
struct C_f88970 {
    void sub_0f88b60(void*);
    void sub_0f88c80(void*, unsigned long, unsigned long);
    void f_f88970(C_f88970_3* x1, unsigned p2);
};
struct C_f88970_1 {
    void sub_0f88a60(void*);
    char _0[0x88];
};
struct C_f88970_4 {
};
struct C_f88970_5 {
};
struct C_f88970_2 {
    char _0[0x1];
    C_f88970_4 m1;
    char _2[0x4];
    C_f88970_5 m6;
};
struct C_f88970_3 {
    C_f88970_2* sub_0f88ad0(void*);
    void* sub_0f88bb0(void*, void*, unsigned);
    char _0[0x80];
    void* m80;
};
extern char data_16ba703;
extern char data_16ba81c;
extern char data_16cbc6b;
void C_f88970::f_f88970(C_f88970_3* x1, unsigned p2) {
    void* x1_7;
    C_f88970_1 fr8;
    fr8.sub_0f88a60(&data_16ba703);
    C_f88970_2* x21_1 = x1->sub_0f88ad0(&fr8);
    fr8.sub_0f88a60(&data_16ba81c);
    C_f88970_2* x0_6 = x1->sub_0f88ad0(&fr8);
    if ((unsigned long)x21_1 == 0xfffffffffffffffful || (unsigned long)x0_6 == 0xfffffffffffffffful) {
        sub_0f88b60(x1);
    } else {
        unsigned long x24_1 = (unsigned long)&x21_1->m1;
        if (!(p2 >> 0 & 1)) {
            if (!x1) {
                x1_7 = nullptr;
            } else {
                x1_7 = x1->m80;
            }
            x24_1 = (unsigned long)(((unsigned long)x1->sub_0f88bb0(x1_7, &data_16cbc6b, 5) == 0xfffffffffffffffful ? (char*)x24_1 : (char*)&x21_1->m6));
        }
        sub_0f88c80(x1, x24_1, (unsigned long)x0_6 - x24_1);
    }
}
}

namespace at_f88ad0 {
struct C_f88ad0_0;
struct C_f88ad0_1;
struct C_f88ad0_2;
struct C_f88ad0_0 {
    unsigned char m0;
};
struct C_f88ad0_1 {
    char _0[0x80];
    void* m80;
};
struct C_f88ad0_2 {
    char _0[0x80];
    unsigned long m80;
};
unsigned long f_f88ad0(C_f88ad0_1* x0, C_f88ad0_2* x1) {
    unsigned long x8_5;
    auto v_2_ = x0->m80;
    C_f88ad0_0* x9_1 = (C_f88ad0_0*)((unsigned long)((char*)x0 + (unsigned long)(!x0 ? 0 : v_2_)) - 1);
    if (x9_1 >= (__typeof__(x9_1))x0) {
        unsigned long x10_1 = x1->m80;
        if (x10_1 != 0) {
            x8_5 = 0xfffffffffffffffful;
            do {
                unsigned x12_1 = x9_1->m0;
                unsigned long x11_1 = 0;
                do {
                    if (*(unsigned char*)((char*)x1 + x11_1) != x12_1) {
                        x11_1 = x11_1 + 1;
                        if (x11_1 >= x10_1) {
                            break;
                        }
                        continue;
                    }
                    return (unsigned long)x9_1 - (unsigned long)x0;
                } while (1);
                x9_1 = x9_1 - 1;
                if (x9_1 < (__typeof__(x9_1))x0) {
                    return x8_5;
                }
            } while (1);
            return (unsigned long)x9_1 - (unsigned long)x0;
        }
        x8_5 = 0xfffffffffffffffful;
        do {
            x9_1 = x9_1 - 1;
        } while (x9_1 >= (__typeof__(x9_1))x0);
        return x8_5;
    }
    return 0xfffffffffffffffful;
}
}

namespace at_f88b60 {
struct C_f88b60;
struct C_f88b60_1;
struct C_f88b60_2;
struct C_f88b60 {
    void sub_0823120(void*);
    void f_f88b60(C_f88b60_2* x1) noexcept;
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
};
struct C_f88b60_1 {
    C_f88b60_2* m0;
    void* m8;
};
struct C_f88b60_2 {
    char _0[0x80];
    void* m80;
};
void C_f88b60::f_f88b60(C_f88b60_2* x1) noexcept {
    C_f88b60_1 fr0;
    m0 = nullptr;
    m80 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m70 = nullptr;
    m28 = nullptr;
    m60 = nullptr;
    m38 = nullptr;
    m50 = nullptr;
    m48 = nullptr;
    m40 = nullptr;
    m58 = nullptr;
    m30 = nullptr;
    m68 = nullptr;
    m20 = nullptr;
    m78 = nullptr;
    m10 = nullptr;
    void* x8_1 = x1->m80;
    fr0.m0 = x1;
    fr0.m8 = x8_1;
    sub_0823120(&fr0);
}
}

namespace at_f89a50 {
struct C_f89a50;
struct C_f89a50_1;
struct C_f89a50 {
    void f_f89a50();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f89a50_1* m20;
};
struct C_f89a50_1 {
    void sub_0ec5a70();
};
extern char data_1c30278;
void C_f89a50::f_f89a50() {
    m0 = &data_1c30278;
    m20->sub_0ec5a70();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_f89aa0 {
struct C_f89aa0;
struct C_f89aa0_1;
struct C_f89aa0 {
    void f_f89aa0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_f89aa0_1* m20;
};
struct C_f89aa0_1 {
    void sub_0ec5a70();
};
extern char data_1c30278;
void C_f89aa0::f_f89aa0() {
    m0 = &data_1c30278;
    m20->sub_0ec5a70();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_f8adb0 {
struct C_f8adb0;
struct C_f8adb0_1;
struct C_f8adb0 {
    void f_f8adb0();
    unsigned char m0;
    char _1[0xf];
    void* m10;
    unsigned char m18;
    char _19[0xf];
    void* m28;
    C_f8adb0_1* m30;
};
struct C_f8adb0_1 {
    virtual void v0();
    virtual void v1();
};
void C_f8adb0::f_f8adb0() {
    C_f8adb0_1* x0_1 = m30;
    if (x0_1) {
        x0_1->v1();
    }
    if (m18 >> 0 & 1) {
        ::operator delete(m28);
    }
    if (!(m0 >> 0 & 1)) {
        return;
    }
    ::operator delete(m10);
}
}

namespace at_f8b060 {
struct C_f8b060_0 {
    unsigned char m0;
    char _1[0x7];
    unsigned long m8;
    unsigned long m10;
};
void sub_0f8bc40(void*, unsigned long);
LOCAL void f_f8b060(C_f8b060_0* x0, unsigned long x1) {
    unsigned long x9_1;
    unsigned long x8_1 = x0->m0;
    if (!(x8_1 >> 0 & 1)) {
        x9_1 = x8_1 >> 1;
    } else {
        x9_1 = x0->m8;
    }
    if (x9_1 >= x1) {
        if (!(x8_1 >> 0 & 1)) {
            *(unsigned*)((char*)((char*)x0 + (x1 << 2)) + 4) = 0;
            x0->m0 = (unsigned)x1 << 1;
            return;
        }
        *(unsigned*)((char*)x0->m10 + (x1 << 2)) = 0;
        x0->m8 = x1;
        return;
    }
    sub_0f8bc40(x0, x1 - x9_1);
}
}

namespace at_f8c820 {
struct C_f8c820;
struct C_f8c820_1;
struct C_f8c820 {
    void f_f8c820(float s0, float s1, float s2);
    char _0[0x10];
    C_f8c820_1* m10;
};
struct C_f8c820_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(unsigned, unsigned, float, float, float, float);
};
void C_f8c820::f_f8c820(float s0, float s1, float s2) {
    C_f8c820_1* x0_1 = m10;
    unsigned x22_1 = (unsigned)(int)(s0 * 255.0f);
    float s0_2 = s2 * 255.0f;
    unsigned x21_1 = (unsigned)(int)(s1 * 255.0f);
    unsigned x20_1 = (unsigned)(int)s0_2;
    x0_1->v7(0, x22_1, s0_2, s1, s2, 255.0f);
    C_f8c820_1* x0_2 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_2)[7]((void*)x0_2, 4, x22_1);
    C_f8c820_1* x0_3 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_3)[7]((void*)x0_3, 8, x22_1);
    C_f8c820_1* x0_4 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_4)[7]((void*)x0_4, 12, x22_1);
    C_f8c820_1* x0_5 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_5)[7]((void*)x0_5, 1, x21_1);
    C_f8c820_1* x0_6 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_6)[7]((void*)x0_6, 5, x21_1);
    C_f8c820_1* x0_7 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_7)[7]((void*)x0_7, 9, x21_1);
    C_f8c820_1* x0_8 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_8)[7]((void*)x0_8, 13, x21_1);
    C_f8c820_1* x0_9 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_9)[7]((void*)x0_9, 2, x20_1);
    C_f8c820_1* x0_10 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_10)[7]((void*)x0_10, 6, x20_1);
    C_f8c820_1* x0_11 = m10;
    (*(void (***)(void*, unsigned, unsigned))x0_11)[7]((void*)x0_11, 10, x20_1);
    (*(void (***)(void*, unsigned, unsigned))m10)[7]((void*)m10, 14, x20_1);
}
}

namespace at_f8ea80 {
struct C_f8ea80;
struct C_f8ea80_4;
struct C_f8ea80_5;
struct C_f8ea80_1;
struct C_f8ea80_2;
struct C_f8ea80_3;
struct C_f8ea80 {
    void f_f8ea80(C_f8ea80_3* x1);
    char _0[0x20];
    void* m20;
};
struct C_f8ea80_4 {
};
struct C_f8ea80_5 {
};
struct C_f8ea80_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_f8ea80_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_f8ea80_5 m60;
    char _61[0x97];
};
struct C_f8ea80_2 {
    void sub_080d2b0(void*, void*);
    void* m0;
};
struct C_f8ea80_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_f8ea80::f_f8ea80(C_f8ea80_3* x1) {
    void* at1;
    C_f8ea80_1 fr8;
    C_f8ea80_2 fr0;
    fr8.sub_0023f80(this, 32);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_080d2b0(x1->m0, x1->m8);
    c2.on = false;
    }
    m20 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_f8ef90 {
struct C_f8ef90;
struct C_f8ef90_1;
struct C_f8ef90_2;
struct C_f8ef90 {
    void sub_0e6df40();
    void f_f8ef90();
    char _0[0x5d0];
    void* m5d0;
    Owner* m5d8;
    void* m5e0;
};
struct C_f8ef90_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f8ef90_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16bf9e2;
void C_f8ef90::f_f8ef90() {
    C_f8ef90_1 fr18;
    C_f8ef90_2 fr8;
    sub_0e6df40();
    fr8.m0 = &data_16bf9e2;
    fr8.m8 = 7;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = m5d8;
    m5d0 = x8_6;
    m5d8 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m5e0 = fr18.m10;
    Owner* x19_2 = fr18.m8;
    fr18.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f8f090 {
struct C_f8f090;
struct C_f8f090_1;
struct C_f8f090 {
    void sub_0e6fae0();
    void f_f8f090();
    char _0[0x5e0];
    C_f8f090_1* m5e0;
};
struct C_f8f090_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f8f090::f_f8f090() {
    sub_0e6fae0();
    m5e0->v4(1);
    m5e0->v24(1.0f);
}
}

namespace at_f8f780 {
struct C_f8f780_2;
struct C_f8f780;
struct C_f8f780_3;
struct C_f8f780_1;
struct C_f8f780_2 {
};
struct C_f8f780 {
    void* f_f8f780();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned char m40;
    char _41[0xf];
    C_f8f780_2 m50;
};
struct C_f8f780_3 {
    void sub_0e6fd00(void*);
};
struct C_f8f780_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned char m40;
    char _41[0xf];
    C_f8f780_3 m50;
};
extern char data_1c30490;
void* C_f8f780::f_f8f780() {
    C_f8f780_1* x0_2;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = x0_2->m18;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_f8f780_1*)::operator new(128);
    x0_2->m0 = &data_1c30490;
    x0_2->m10 = m10;
    x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x0_2->m20 = m20;
    x0_2->m28 = m28;
    x0_2->m30 = m30;
    x0_2->m38 = m38;
    x0_2->m40 = m40;
    cw.on = true;
    x0_2->m50.sub_0e6fd00(&m50);
    cw.on = false;
    return x0_2;
}
}

namespace at_f8f870 {
struct C_f8f870_2;
struct C_f8f870;
struct C_f8f870_3;
struct C_f8f870_1;
struct C_f8f870_2 {
};
struct C_f8f870 {
    void f_f8f870(C_f8f870_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned char m40;
    char _41[0xf];
    C_f8f870_2 m50;
};
struct C_f8f870_3 {
    void sub_0e6fd00(void*);
};
struct C_f8f870_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    unsigned char m40;
    char _41[0xf];
    C_f8f870_3 m50;
};
extern char data_1c30490;
LOCAL void C_f8f870::f_f8f870(C_f8f870_1* x1) {
    Owner* x8_4;
    x1->m0 = &data_1c30490;
    x1->m10 = m10;
    x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    x1->m20 = m20;
    x1->m28 = m28;
    x1->m30 = m30;
    x1->m38 = m38;
    x1->m40 = m40;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = x1->m18;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x1->m50.sub_0e6fd00(&m50);
    cw.on = false;
}
}

namespace at_f8feb0 {
struct C_f8feb0;
struct C_f8feb0_1;
struct C_f8feb0_2;
struct C_f8feb0_3;
struct C_f8feb0_4;
struct C_f8feb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f8feb0_3* v9();
    void sub_0f904a0(void*);
    void f_f8feb0();
};
struct C_f8feb0_1 {
    void sub_0f90430();
    char _0[0x8];
    C_f8feb0_4* m8;
};
struct C_f8feb0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f8feb0_3 {
    char _0[0x18];
    C_f8feb0_2* m18;
};
struct C_f8feb0_4 {
    void sub_07ea110();
};
void C_f8feb0::f_f8feb0() {
    C_f8feb0_1 fr0;
    fr0.sub_0f90430();
    sub_0f904a0(&fr0);
    fr0.m8->sub_07ea110();
    C_f8feb0_2* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
}
}

}
// family 0x0f80140 _ZN3per9at_f801408C_f801408f_f80140Ev
// family 0x0f806f0 _ZN3per9at_f806f08f_f806f0EPNS0_10C_f806f0_0E
// family 0x0f807e0 _ZN3per9at_f807e08f_f807e0EPNS0_10C_f807e0_1E
// family 0x0f80860 _ZN3per9at_f808608C_f808608f_f80860Ev
// family 0x0f80960 _ZN3per9at_f809608f_f80960EPNS0_10C_f80960_1E
// family 0x0f809f0 _ZN3per9at_f809f08f_f809f0EPNS0_10C_f809f0_0E
// family 0x0f80a20 _ZN3per9at_f80a208f_f80a20EPNS0_10C_f80a20_2E
// family 0x0f80fa0 _ZN3per9at_f80fa08C_f80fa08f_f80fa0Ev
// family 0x0f81130 _ZN3per9at_f811308C_f811308f_f81130Ev
// family 0x0f81190 _ZN3per9at_f811908C_f811908f_f81190Ev
// family 0x0f81820 _ZN3per9at_f818208C_f818208f_f81820Ev
// family 0x0f819b0 _ZN3per9at_f819b08C_f819b08f_f819b0Ev
// family 0x0f819c0 _ZN3per9at_f819c08C_f819c08f_f819c0Ev
// family 0x0f82140 _ZN3per9at_f821408C_f821408f_f82140Ev
// family 0x0f823c0 _ZN3per9at_f823c08C_f823c08f_f823c0Ev
// family 0x0f82610 _ZN3per9at_f826108C_f826108f_f82610Ev
// family 0x0f826b0 _ZN3per9at_f826b08C_f826b08f_f826b0Ev
// family 0x0f82890 _ZN3per9at_f828908C_f828908f_f82890Ev
// family 0x0f82b10 _ZN3per9at_f82b108C_f82b108f_f82b10Ev
// family 0x0f82b80 _ZN3per9at_f82b808C_f82b808f_f82b80Ev
// family 0x0f837d0 _ZN3per9at_f837d08C_f837d08f_f837d0Ev
// family 0x0f83a60 _ZN3per9at_f83a608C_f83a608f_f83a60Ev
// family 0x0f83d10 _ZN3per9at_f83d108f_f83d10EPNS0_10C_f83d10_0E
// family 0x0f840a0 _ZN3per9at_f840a08C_f840a08f_f840a0Ev
// family 0x0f84280 _ZN3per9at_f842808f_f84280Ej
// family 0x0f84630 _ZN3per9at_f846308C_f846308f_f84630Ev
// family 0x0f84c60 _ZN3per9at_f84c608C_f84c608f_f84c60Ev
// family 0x0f84cd0 _ZN3per9at_f84cd08C_f84cd08f_f84cd0Ev
// family 0x0f84d10 _ZN3per9at_f84d108C_f84d108f_f84d10Ev
// family 0x0f84d80 _ZN3per9at_f84d808C_f84d808f_f84d80Ev
// family 0x0f854b0 _ZN3per9at_f854b08C_f854b08f_f854b0Ev
// family 0x0f85520 _ZN3per9at_f855208C_f855208f_f85520Ev
// family 0x0f85580 _ZN3per9at_f855808C_f855808f_f85580Ev
// family 0x0f85600 _ZN3per9at_f856008C_f856008f_f85600Ev
// family 0x0f85660 _ZN3per9at_f856608C_f856608f_f85660Ev
// family 0x0f856c0 _ZN3per9at_f856c08C_f856c08f_f856c0Ev
// family 0x0f85fa0 _ZN3per9at_f85fa08C_f85fa08f_f85fa0Ev
// family 0x0f86030 _ZN3per9at_f860308C_f860308f_f86030Ev
// family 0x0f86090 _ZN3per9at_f860908C_f860908f_f86090Ev
// family 0x0f86170 _ZN3per9at_f861708C_f861708f_f86170Ev
// family 0x0f86260 _ZN3per9at_f862608C_f862608f_f86260Ev
// family 0x0f86320 _ZN3per9at_f863208C_f863208f_f86320Ev
// family 0x0f868c0 _ZN3per9at_f868c08C_f868c08f_f868c0Ev
// family 0x0f87e30 _ZN3per9at_f87e308C_f87e308f_f87e30Ev
// family 0x0f87e90 _ZN3per9at_f87e908C_f87e908f_f87e90Ev
// family 0x0f87eb0 _ZN3per9at_f87eb08C_f87eb08f_f87eb0Ev
// family 0x0f87f10 _ZN3per9at_f87f108C_f87f108f_f87f10Ev
// family 0x0f87f30 _ZN3per9at_f87f308C_f87f308f_f87f30Ev
// family 0x0f88180 _ZN3per9at_f881808C_f881808f_f88180Ev
// family 0x0f88250 _ZN3per9at_f882508C_f882508f_f88250Ev
// family 0x0f88970 _ZN3per9at_f889708C_f889708f_f88970EPNS0_10C_f88970_3Ej
// family 0x0f88ad0 _ZN3per9at_f88ad08f_f88ad0EPNS0_10C_f88ad0_1EPNS0_10C_f88ad0_2E
// family 0x0f88b60 _ZN3per9at_f88b608C_f88b608f_f88b60EPNS0_10C_f88b60_2E
// family 0x0f89a50 _ZN3per9at_f89a508C_f89a508f_f89a50Ev
// family 0x0f89aa0 _ZN3per9at_f89aa08C_f89aa08f_f89aa0Ev
// family 0x0f8adb0 _ZN3per9at_f8adb08C_f8adb08f_f8adb0Ev
// family 0x0f8b060 _ZN3per9at_f8b0608f_f8b060EPNS0_10C_f8b060_0Em
// family 0x0f8c820 _ZN3per9at_f8c8208C_f8c8208f_f8c820Efff
// family 0x0f8ea80 _ZN3per9at_f8ea808C_f8ea808f_f8ea80EPNS0_10C_f8ea80_3E
// family 0x0f8ef90 _ZN3per9at_f8ef908C_f8ef908f_f8ef90Ev
// family 0x0f8f090 _ZN3per9at_f8f0908C_f8f0908f_f8f090Ev
// family 0x0f8f780 _ZN3per9at_f8f7808C_f8f7808f_f8f780Ev
// family 0x0f8f870 _ZN3per9at_f8f8708C_f8f8708f_f8f870EPNS0_10C_f8f870_1E
// family 0x0f8feb0 _ZN3per9at_f8feb08C_f8feb08f_f8feb0Ev
