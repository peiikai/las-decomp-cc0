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
struct IMPORT ios_base { void init(void*); };
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_e60c40 {
struct C_e60c40_1;
struct C_e60c40;
struct C_e60c40_1 {
    void sub_0e60c60(unsigned);
};
struct C_e60c40 {
    void f_e60c40();
    char _0[0x80];
    C_e60c40_1 m80;
};
void C_e60c40::f_e60c40() {
    m80.sub_0e60c60(1);
}
}

namespace at_e60fc0 {
struct C_e60fc0_7;
struct C_e60fc0_8;
struct C_e60fc0_9;
struct C_e60fc0_10;
struct C_e60fc0_6;
struct C_e60fc0;
struct C_e60fc0_1;
struct C_e60fc0_2;
struct C_e60fc0_3;
struct C_e60fc0_4;
struct C_e60fc0_5;
struct C_e60fc0_11;
struct C_e60fc0_12;
struct C_e60fc0_13;
struct C_e60fc0_14;
struct C_e60fc0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e60fc0_11* v9();
};
struct C_e60fc0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e60fc0_12* v9();
};
struct C_e60fc0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e60fc0_13* v9();
};
struct C_e60fc0_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e60fc0_14* v9();
};
struct C_e60fc0_6 {
    void sub_0e60c60(unsigned);
};
struct C_e60fc0 {
    void f_e60fc0();
    char _0[0x80];
    C_e60fc0_6 m80;
    char _81[0x8ef];
    C_e60fc0_1* m970;
    char _978[0x138];
    C_e60fc0_7 mab0;
    char _ab8[0x4078];
    C_e60fc0_8 m4b30;
    char _4b38[0x4078];
    C_e60fc0_9 m8bb0;
    char _8bb8[0x4078];
    C_e60fc0_10 mcc30;
};
struct C_e60fc0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e60fc0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e60fc0_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e60fc0_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e60fc0_5 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e60fc0_11 {
    char _0[0x18];
    C_e60fc0_2* m18;
};
struct C_e60fc0_12 {
    char _0[0x18];
    C_e60fc0_3* m18;
};
struct C_e60fc0_13 {
    char _0[0x18];
    C_e60fc0_4* m18;
};
struct C_e60fc0_14 {
    char _0[0x18];
    C_e60fc0_5* m18;
};
unsigned sub_0f8c520();
void C_e60fc0::f_e60fc0() {
    C_e60fc0_1* x0_1 = m970;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535) || sub_0f8c520() >> 0 & 1) {
        return;
    }
    C_e60fc0_2* x8_4 = itself(mab0).v9()->m18;
    x8_4->m58 = x8_4->m58 | 1;
    C_e60fc0_3* x8_8 = itself(m4b30).v9()->m18;
    x8_8->m58 = x8_8->m58 | 1;
    C_e60fc0_4* x8_12 = itself(m8bb0).v9()->m18;
    x8_12->m58 = x8_12->m58 | 1;
    C_e60fc0_5* x8_16 = itself(mcc30).v9()->m18;
    x8_16->m58 = x8_16->m58 | 1;
    m80.sub_0e60c60(3);
}
}

namespace at_e610b0 {
struct C_e610b0_0;
struct C_e610b0_1;
struct C_e610b0_3;
struct C_e610b0_2;
struct C_e610b0_0 {
    void* m0;
    unsigned long m8;
};
struct C_e610b0_1 {
    void sub_0f8c980(void*);
};
struct C_e610b0_3 {
};
struct C_e610b0_2 {
    char _0[0xa80];
    C_e610b0_3 ma80;
    char _a81[0x14f2f];
    unsigned char m159b0;
};
void sub_0f3df60(unsigned long);
extern char data_16d43fc;
void f_e610b0(C_e610b0_2* x0) {
    C_e610b0_0 fr0;
    sub_0f3df60((unsigned long)((unsigned long)((char*)x0 + (unsigned long)x0->m159b0 * 16512) + 2736));
    C_e610b0_1* x0_2 = (C_e610b0_1*)&x0->ma80;
    fr0.m0 = &data_16d43fc;
    fr0.m8 = 19;
    x0_2->sub_0f8c980(&fr0);
}
}

namespace at_e61650 {
struct C_e61650_4;
struct C_e61650;
struct C_e61650_1;
struct C_e61650_2;
struct C_e61650_3;
struct C_e61650_4 {
    void sub_0e60c60(unsigned);
};
struct C_e61650 {
    void f_e61650();
    char _0[0x80];
    C_e61650_4 m80;
    char _81[0x937];
    C_e61650_1* m9b8;
    char _9c0[0xa0];
    C_e61650_3* ma60;
    char _a68[0x10];
    C_e61650_2* ma78;
};
struct C_e61650_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e61650_2 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e61650_3 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e61650::f_e61650() {
    C_e61650_1* x0_1 = m9b8;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    C_e61650_2* x0_3 = ma78;
    if (x0_3->m20 == (float)(x0_3->sub_114c910() & 65535)) {
        m80.sub_0e60c60(5);
        return;
    }
    C_e61650_3* x0_6 = ma60;
    if (x0_6->m20 != (float)(x0_6->sub_114c910() & 65535)) {
        return;
    }
    m80.sub_0e60c60(5);
}
}

namespace at_e629a0 {
struct C_e629a0_1;
struct C_e629a0_0;
struct C_e629a0_2;
struct C_e629a0_1 {
};
struct C_e629a0_0 {
    char _0[0x80];
    C_e629a0_1 m80;
    char _81[0x937];
    C_e629a0_2* m9b8;
    char _9c0[0x14ff0];
    unsigned char m159b0;
};
struct C_e629a0_2 {
    char _0[0x20];
    float m20;
};
void sub_0e60c60(void*, unsigned);
void sub_0f3df60(unsigned long);
void f_e629a0(C_e629a0_0* x0) {
    if (x0->m9b8->m20 == 0.0f) {
        sub_0f3df60((unsigned long)x0->m159b0 * 16512 + (unsigned long)x0 + 2736);
        sub_0e60c60(&x0->m80, 2);
        return;
    }
}
}

namespace at_e62d70 {
struct C_e62d70_2;
struct C_e62d70;
struct C_e62d70_1;
struct C_e62d70_2 {
    void sub_0e60c60(unsigned);
};
struct C_e62d70 {
    void f_e62d70();
    char _0[0x80];
    C_e62d70_2 m80;
    char _81[0x967];
    C_e62d70_1* m9e8;
};
struct C_e62d70_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e62d70::f_e62d70() {
    C_e62d70_1* x0_1 = m9e8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0e60c60(9);
        return;
    }
}
}

namespace at_e62dd0 {
struct C_e62dd0_2;
struct C_e62dd0;
struct C_e62dd0_1;
struct C_e62dd0_2 {
    void sub_0f8c980(void*);
};
struct C_e62dd0 {
    void f_e62dd0();
    char _0[0xa80];
    C_e62dd0_2 ma80;
};
struct C_e62dd0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16d5eca;
void C_e62dd0::f_e62dd0() {
    C_e62dd0_1 fr0;
    C_e62dd0_2* x0_1 = &ma80;
    fr0.m0 = &data_16d5eca;
    fr0.m8 = 29;
    x0_1->sub_0f8c980(&fr0);
}
}

namespace at_e63140 {
struct C_e63140_0;
struct C_e63140_1;
struct C_e63140_6;
struct C_e63140_2;
struct C_e63140_3;
struct C_e63140_4;
struct C_e63140_5;
struct C_e63140_7;
struct C_e63140_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e63140_1 {
    char _0[0x40];
    unsigned long m40;
};
struct C_e63140_6 {
};
struct C_e63140_2 {
    char _0[0x80];
    C_e63140_6 m80;
    char _81[0x15931];
    unsigned char m159b2;
};
struct C_e63140_3 {
    void sub_001aa40(unsigned, void*, unsigned);
};
struct C_e63140_4 {
    void sub_0dfab90();
    char _0[0x6168];
    C_e63140_1* m6168;
};
struct C_e63140_5 {
    C_e63140_7* m0;
};
struct C_e63140_7 {
    char _0[0x120];
    unsigned char m120;
};
void sub_0e60c60(void*, unsigned);
extern C_e63140_3 data_16bf8af;
extern C_e63140_4 data_1cbb200;
extern C_e63140_5 data_1cc1368;
LOCAL void f_e63140(C_e63140_2* x0) {
    C_e63140_0* x0_1 = *(C_e63140_0**)((char*)((char*)x0 + (unsigned long)x0->m159b2 * 360) + 70096);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        data_1cbb200.sub_0dfab90();
        data_16bf8af.sub_001aa40(15, data_1cbb200.m6168, 64);
        C_e63140_1* x8_6 = data_1cbb200.m6168;
        x8_6->m40 = 0x676e696e65704ful;
        if (x0->m159b2 == 1) {
            data_1cc1368.m0->m120 = 1;
        }
        sub_0e60c60(&x0->m80, 31);
    }
}
}

namespace at_e63210 {
struct C_e63210_3;
struct C_e63210_4;
struct C_e63210;
struct C_e63210_1;
struct C_e63210_2;
struct C_e63210_5;
struct C_e63210_6;
struct C_e63210_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e63210_5* v9();
};
struct C_e63210_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e63210_6* v9();
};
struct C_e63210 {
    void sub_0e69970(unsigned, unsigned);
    void sub_0e6d370(float);
    void f_e63210();
    char _0[0x110e8];
    C_e63210_3 m110e8;
    char _110f0[0x160];
    C_e63210_4 m11250;
};
struct C_e63210_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e63210_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e63210_5 {
    char _0[0x18];
    C_e63210_1* m18;
};
struct C_e63210_6 {
    char _0[0x18];
    C_e63210_2* m18;
};
void C_e63210::f_e63210() {
    sub_0e6d370(-1.0f);
    sub_0e69970(0, 0);
    C_e63210_1* x8_5 = itself(m110e8).v9()->m18;
    x8_5->m58 = x8_5->m58 & 254;
    C_e63210_2* x8_10 = itself(m11250).v9()->m18;
    x8_10->m58 = x8_10->m58 & 254;
}
}

namespace at_e638d0 {
struct C_e638d0_0;
struct C_e638d0_2;
struct C_e638d0_1;
struct C_e638d0_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e638d0_2 {
};
struct C_e638d0_1 {
    char _0[0x80];
    C_e638d0_2 m80;
    char _81[0x15931];
    unsigned char m159b2;
};
void sub_0e60c60(void*, unsigned);
void f_e638d0(C_e638d0_1* x0) {
    C_e638d0_0* x0_1 = *(C_e638d0_0**)((char*)((unsigned long)x0->m159b2 * 360 + (unsigned long)x0) + 69016);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0e60c60(&x0->m80, 13);
        return;
    }
}
}

namespace at_e63cd0 {
struct C_e63cd0_2;
struct C_e63cd0;
struct C_e63cd0_1;
struct C_e63cd0_2 {
    void sub_0e60c60(unsigned);
};
struct C_e63cd0 {
    void f_e63cd0();
    char _0[0x80];
    C_e63cd0_2 m80;
    char _81[0x15943];
    unsigned char m159c4;
    char _159c5[0x3];
    float m159c8;
};
struct C_e63cd0_1 {
    float m0;
};
void sub_0f894a0();
extern C_e63cd0_1 data_1cc6e88;
void C_e63cd0::f_e63cd0() {
    if (m159c4 != 0 && m159c8 <= 0.0f) {
        sub_0f894a0();
        m80.sub_0e60c60(14);
    }
    float s0_2 = data_1cc6e88.m0;
    float s0_3 = m159c8 - s0_2;
    m159c8 = (s0_3 < 0.0f ? 0.0f : s0_3);
}
}

namespace at_e64e30 {
struct C_e64e30 {
    void sub_0e6b470(float);
    void f_e64e30();
};
void C_e64e30::f_e64e30() {
    sub_0e6b470(-1.0f);
}
}

namespace at_e64e40 {
struct C_e64e40_6;
struct C_e64e40_7;
struct C_e64e40_8;
struct C_e64e40_4;
struct C_e64e40;
struct C_e64e40_1;
struct C_e64e40_2;
struct C_e64e40_3;
struct C_e64e40_5;
struct C_e64e40_9;
struct C_e64e40_10;
struct C_e64e40_11;
struct C_e64e40_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e64e40_9* v9();
};
struct C_e64e40_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e64e40_10* v9();
};
struct C_e64e40_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e64e40_11* v9();
};
struct C_e64e40_4 {
    void sub_0e60c60(unsigned);
};
struct C_e64e40 {
    void f_e64e40();
    char _0[0x80];
    C_e64e40_4 m80;
    char _81[0x94f];
    C_e64e40_5* m9d0;
    char _9d8[0x102d8];
    C_e64e40_6 m10cb0;
    char _10cb8[0x160];
    C_e64e40_7 m10e18;
    char _10e20[0x160];
    C_e64e40_8 m10f80;
};
struct C_e64e40_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e64e40_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e64e40_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e64e40_5 {
    char _0[0x20];
    float m20;
};
struct C_e64e40_9 {
    char _0[0x18];
    C_e64e40_1* m18;
};
struct C_e64e40_10 {
    char _0[0x18];
    C_e64e40_2* m18;
};
struct C_e64e40_11 {
    char _0[0x18];
    C_e64e40_3* m18;
};
void C_e64e40::f_e64e40() {
    if (m9d0->m20 == 0.0f) {
        C_e64e40_1* x8_6 = itself(m10cb0).v9()->m18;
        x8_6->m58 = x8_6->m58 | 1;
        C_e64e40_2* x8_11 = itself(m10e18).v9()->m18;
        x8_11->m58 = x8_11->m58 | 1;
        C_e64e40_3* x9_5 = itself(m10f80).v9()->m18;
        x9_5->m58 = x9_5->m58 | 1;
        m80.sub_0e60c60(5);
        return;
    }
}
}

namespace at_e65280 {
struct C_e65280_2;
struct C_e65280;
struct C_e65280_1;
struct C_e65280_2 {
    void sub_0e60c60(unsigned);
};
struct C_e65280 {
    void f_e65280();
    char _0[0x80];
    C_e65280_2 m80;
    char _81[0x15943];
    unsigned char m159c4;
    char _159c5[0x3];
    float m159c8;
};
struct C_e65280_1 {
    float m0;
};
void sub_0f894a0();
extern C_e65280_1 data_1cc6e88;
void C_e65280::f_e65280() {
    if (m159c4 != 0 && m159c8 <= 0.0f) {
        sub_0f894a0();
        m80.sub_0e60c60(20);
    }
    float s0_2 = data_1cc6e88.m0;
    float s0_3 = m159c8 - s0_2;
    m159c8 = (s0_3 < 0.0f ? 0.0f : s0_3);
}
}

namespace at_e65810 {
struct C_e65810_0;
struct C_e65810_1;
struct C_e65810_4;
struct C_e65810_2;
struct C_e65810_3;
struct C_e65810_5;
struct C_e65810_0 {
    char _0[0x20];
    float m20;
};
struct C_e65810_1 {
    void* m0;
    unsigned long m8;
};
struct C_e65810_4 {
};
struct C_e65810_2 {
    char _0[0x80];
    C_e65810_4 m80;
    char _81[0x94f];
    C_e65810_5* m9d0;
    char _9d8[0x88];
    C_e65810_0* ma60;
    char _a68[0x14f4a];
    unsigned char m159b2;
};
struct C_e65810_3 {
    unsigned char m0;
};
struct C_e65810_5 {
    char _0[0x20];
    float m20;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d3b0(void*);
void sub_00a57e0(void*, void*, float, float);
void sub_0e60c60(void*, unsigned);
unsigned sub_0e6a570(void*);
void sub_0f35ce0(unsigned long);
unsigned sub_114c910(void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba72c;
extern char data_1b50000;
extern char data_1ca1d70;
extern C_e65810_3 data_1cab240;
void f_e65810(C_e65810_2* x0) {
    C_e65810_0* x0_1;
    C_e65810_1 fr0;
    if (x0->m9d0->m20 == 0.0f) {
        x0_1 = x0->ma60;
        if (x0_1->m20 == (float)(sub_114c910(x0_1) & 65535) && sub_0e6a570(x0) >> 0 & 1) {
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c4_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c4_)> c4{c4_, true};
                sub_009d3b0(&data_1ca1d70);
                c4.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16ba72c;
            fr0.m8 = 12;
            sub_00a57e0(&fr0, nullptr, 1.0f, 1.0f);
            sub_0f35ce0((unsigned long)((unsigned long)((char*)x0 + (unsigned long)x0->m159b2 * 360) + 68784));
            sub_0e60c60(&x0->m80, 21);
        }
    }
}
}

namespace at_e65940 {
struct C_e65940_0;
struct C_e65940_2;
struct C_e65940_1;
struct C_e65940_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e65940_2 {
};
struct C_e65940_1 {
    char _0[0x80];
    C_e65940_2 m80;
    char _81[0x15931];
    unsigned char m159b2;
};
void sub_0e60c60(void*, unsigned);
void sub_0e6a520(void*);
void f_e65940(C_e65940_1* x0) {
    C_e65940_0* x0_1 = *(C_e65940_0**)((char*)((unsigned long)x0->m159b2 * 360 + (unsigned long)x0) + 69016);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0e6a520(x0);
        sub_0e60c60(&x0->m80, 7);
        return;
    }
}
}

namespace at_e65ca0 {
struct C_e65ca0_0;
struct C_e65ca0_1;
struct C_e65ca0_2;
struct C_e65ca0_3;
struct C_e65ca0_4;
struct C_e65ca0_5;
struct C_e65ca0_9;
struct C_e65ca0_10;
struct C_e65ca0_6;
struct C_e65ca0_7;
struct C_e65ca0_8;
struct C_e65ca0_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e65ca0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e65ca0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e65ca0_3 {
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
struct C_e65ca0_4 {
    char _0[0xd0];
    C_e65ca0_2* md0;
    char _d8[0x10];
    C_e65ca0_3* me8;
    char _f0[0x10];
    C_e65ca0_1* m100;
};
struct C_e65ca0_5 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_e65ca0_9 {
    void sub_0e60c60(unsigned);
};
struct C_e65ca0_10 {
};
struct C_e65ca0_6 {
    unsigned sub_0e6a570();
    char _0[0x80];
    C_e65ca0_9 m80;
    char _81[0x97f];
    C_e65ca0_0* ma00;
    char _a08[0xa8];
    C_e65ca0_10 mab0;
    char _ab1[0x14eff];
    unsigned char m159b0;
    unsigned char m159b1;
    char _159b2[0x1052];
    unsigned m16a04;
};
struct C_e65ca0_7 {
    void sub_009d3b0();
};
struct C_e65ca0_8 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0e60c60(void*, unsigned);
unsigned sub_0e6a570(void*);
unsigned sub_0e6ad60();
unsigned sub_0e6b230(void*, void*, unsigned, unsigned);
float sub_0f3df60(unsigned long);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba72c;
extern char data_16de811;
extern char data_16e1c70;
extern char data_1b50000;
extern C_e65ca0_7 data_1ca1d70;
extern C_e65ca0_8 data_1cab240;
void f_e65ca0(C_e65ca0_6* x0) {
    C_e65ca0_0* x0_1;
    C_e65ca0_1* x0_11;
    C_e65ca0_2* x0_12;
    C_e65ca0_3* x0_13;
    C_e65ca0_3* x0_14;
    C_e65ca0_4* x22_1;
    C_e65ca0_5 fr0;
    x0_1 = x0->ma00;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (sub_0e6ad60() >> 0 & 1) {
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c13_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c13_)> c13{c13_, true};
                data_1ca1d70.sub_009d3b0();
                c13.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr0.m0 = &data_16de811;
            fr0.m8 = 12;
            fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
            sub_0e60c60(&x0->m80, 23);
        } else {
            if (sub_0e6a570(x0) >> 0 & 1) {
                if (*(unsigned char*)((char*)((char*)((unsigned long)x0->m159b0 * 16512) + (unsigned long)x0) + 18937) == 0) {
                    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                        {
                        auto c15_ = [&]() INLINE {
                            __cxa_guard_abort(&data_1cab240);
                        };
                        Guard<decltype(c15_)> c15{c15_, true};
                        data_1ca1d70.sub_009d3b0();
                        c15.on = false;
                        }
                        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                        __cxa_guard_release(&data_1cab240);
                    }
                    fr0.m0 = &data_16ba72c;
                    fr0.m8 = 12;
                    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
                    sub_0e60c60(&x0->m80, 24);
                }
            } else {
                if (sub_0e6b230(&x0->m159b1, &x0->m159b0, 1, x0->m16a04) >> 0 & 1) {
                    x22_1 = (C_e65ca0_4*)((unsigned long)x0->m159b1 * 16512 + (unsigned long)&x0->mab0);
                    x0_11 = x22_1->m100;
                    x0_11->v4(0);
                    x0_12 = x22_1->md0;
                    x0_12->v4(0);
                    x0_13 = x22_1->me8;
                    x0_13->v4(1);
                    x0_14 = x22_1->me8;
                    x0_14->v29();
                    sub_0f3df60((unsigned long)x0->m159b0 * 16512 + (unsigned long)&x0->mab0);
                    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                        {
                        auto c14_ = [&]() INLINE {
                            __cxa_guard_abort(&data_1cab240);
                        };
                        Guard<decltype(c14_)> c14{c14_, true};
                        data_1ca1d70.sub_009d3b0();
                        c14.on = false;
                        }
                        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                        __cxa_guard_release(&data_1cab240);
                    }
                    fr0.m0 = &data_16e1c70;
                    fr0.m8 = 17;
                    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
                }
            }
        }
    }
}
}

namespace at_e66100 {
struct C_e66100_6;
struct C_e66100_7;
struct C_e66100_8;
struct C_e66100_5;
struct C_e66100;
struct C_e66100_1;
struct C_e66100_2;
struct C_e66100_3;
struct C_e66100_4;
struct C_e66100_9;
struct C_e66100_10;
struct C_e66100_11;
struct C_e66100_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e66100_9* v9();
};
struct C_e66100_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e66100_10* v9();
};
struct C_e66100_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e66100_11* v9();
};
struct C_e66100_5 {
    void sub_0e60c60(unsigned);
};
struct C_e66100 {
    void f_e66100();
    char _0[0x80];
    C_e66100_5 m80;
    char _81[0x9f7];
    C_e66100_1* ma78;
    char _a80[0x10230];
    C_e66100_6 m10cb0;
    char _10cb8[0x160];
    C_e66100_7 m10e18;
    char _10e20[0x160];
    C_e66100_8 m10f80;
};
struct C_e66100_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e66100_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e66100_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e66100_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e66100_9 {
    char _0[0x18];
    C_e66100_2* m18;
};
struct C_e66100_10 {
    char _0[0x18];
    C_e66100_3* m18;
};
struct C_e66100_11 {
    char _0[0x18];
    C_e66100_4* m18;
};
void C_e66100::f_e66100() {
    C_e66100_1* x0_1 = ma78;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_e66100_2* x8_6 = itself(m10cb0).v9()->m18;
        x8_6->m58 = x8_6->m58 | 1;
        C_e66100_3* x8_11 = itself(m10e18).v9()->m18;
        x8_11->m58 = x8_11->m58 | 1;
        C_e66100_4* x9_5 = itself(m10f80).v9()->m18;
        x9_5->m58 = x9_5->m58 | 1;
        m80.sub_0e60c60(5);
        return;
    }
}
}

namespace at_e66750 {
struct C_e66750_3;
struct C_e66750;
struct C_e66750_1;
struct C_e66750_2;
struct C_e66750_3 {
    void sub_0e60c60(unsigned);
};
struct C_e66750 {
    void f_e66750();
    char _0[0x80];
    C_e66750_3 m80;
    char _81[0x997];
    C_e66750_1* ma18;
    char _a20[0x28];
    C_e66750_2* ma48;
};
struct C_e66750_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e66750_2 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e66750::f_e66750() {
    C_e66750_1* x0_1 = ma18;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_e66750_2* x0_3 = ma48;
        if (x0_3->m20 == (float)(x0_3->sub_114c910() & 65535)) {
            m80.sub_0e60c60(25);
            return;
        }
        return;
    }
}
}

namespace at_e667d0 {
struct C_e667d0 {
    void f_e667d0();
    char _0[0x159b2];
    unsigned char m159b2;
    char _159b3[0x5];
    unsigned long m159b8;
};
void C_e667d0::f_e667d0() {
    m159b2 = 0;
    m159b8 = 2;
}
}

namespace at_e66c10 {
struct C_e66c10_0 {
    char _0[0x159b2];
    unsigned char m159b2;
};
void sub_0f35ce0(unsigned long);
void f_e66c10(C_e66c10_0* x0) {
    sub_0f35ce0((unsigned long)x0->m159b2 * 360 + (unsigned long)x0 + 68784);
}
}

namespace at_e66c40 {
struct C_e66c40_0;
struct C_e66c40_2;
struct C_e66c40_1;
struct C_e66c40_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e66c40_2 {
};
struct C_e66c40_1 {
    char _0[0x80];
    C_e66c40_2 m80;
    char _81[0x15931];
    unsigned char m159b2;
};
void sub_0e60c60(void*, unsigned);
void f_e66c40(C_e66c40_1* x0) {
    C_e66c40_0* x0_1 = *(C_e66c40_0**)((char*)((unsigned long)x0->m159b2 * 360 + (unsigned long)x0) + 69016);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        unsigned x8_6 = x0->m159b2;
        if (x8_6 != 1) {
            if (x8_6 == 0) {
                sub_0e60c60(&x0->m80, 23);
                return;
            }
            return;
        }
        sub_0e60c60(&x0->m80, 27);
        return;
    }
}
}

namespace at_e67060 {
struct C_e67060_2;
struct C_e67060;
struct C_e67060_1;
struct C_e67060_2 {
    void sub_0e60c60(unsigned);
};
struct C_e67060 {
    void f_e67060();
    char _0[0x80];
    C_e67060_2 m80;
    char _81[0x15943];
    unsigned char m159c4;
    char _159c5[0x3];
    float m159c8;
};
struct C_e67060_1 {
    float m0;
};
extern C_e67060_1 data_1cc6e88;
void C_e67060::f_e67060() {
    if (m159c4 != 0) {
        m80.sub_0e60c60(28);
    }
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m159c8 - s0_1;
    m159c8 = (s0_2 < 0.0f ? 0.0f : s0_2);
}
}

namespace at_e678b0 {
struct C_e678b0_0;
struct C_e678b0_1;
struct C_e678b0_2;
struct C_e678b0_3;
struct C_e678b0_4;
struct C_e678b0_5;
struct C_e678b0_6;
struct C_e678b0_7;
struct C_e678b0_8;
struct C_e678b0_9;
struct C_e678b0_10;
struct C_e678b0_11;
struct C_e678b0_12;
struct C_e678b0_13;
struct C_e678b0_14;
struct C_e678b0_15;
struct C_e678b0_16;
struct C_e678b0_20;
struct C_e678b0_21;
struct C_e678b0_22;
struct C_e678b0_17;
struct C_e678b0_18;
struct C_e678b0_19;
struct C_e678b0_23;
struct C_e678b0_24;
struct C_e678b0_25;
struct C_e678b0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_3 {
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
struct C_e678b0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_7 {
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
struct C_e678b0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e678b0_10 {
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
struct C_e678b0_11 {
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
struct C_e678b0_12 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e678b0_13 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e678b0_14 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e678b0_15 {
    float sub_0e57100(unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e678b0_16 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_e678b0_20 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e678b0_23* v9();
};
struct C_e678b0_21 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e678b0_24* v9();
};
struct C_e678b0_22 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e678b0_25* v9();
};
struct C_e678b0_17 {
    void sub_0e6a760();
    void sub_0e6a7b0();
    char _0[0x10cb0];
    C_e678b0_20 m10cb0;
    char _10cb8[0x98];
    C_e678b0_9* m10d50;
    char _10d58[0x10];
    C_e678b0_10* m10d68;
    char _10d70[0x10];
    C_e678b0_11* m10d80;
    char _10d88[0x10];
    C_e678b0_8* m10d98;
    char _10da0[0x78];
    C_e678b0_21 m10e18;
    char _10e20[0x98];
    C_e678b0_2* m10eb8;
    char _10ec0[0x10];
    C_e678b0_3* m10ed0;
    char _10ed8[0x10];
    C_e678b0_0* m10ee8;
    char _10ef0[0x10];
    C_e678b0_1* m10f00;
    char _10f08[0x78];
    C_e678b0_22 m10f80;
    char _10f88[0x98];
    C_e678b0_6* m11020;
    char _11028[0x10];
    C_e678b0_7* m11038;
    char _11040[0x10];
    C_e678b0_4* m11050;
    char _11058[0x10];
    C_e678b0_5* m11068;
    char _11070[0x4940];
    unsigned char m159b0;
    char _159b1[0x1];
    unsigned char m159b2;
};
struct C_e678b0_18 {
    void sub_009d3b0();
};
struct C_e678b0_19 {
    unsigned char m0;
};
struct C_e678b0_23 {
    char _0[0x18];
    C_e678b0_14* m18;
};
struct C_e678b0_24 {
    char _0[0x18];
    C_e678b0_12* m18;
};
struct C_e678b0_25 {
    char _0[0x18];
    C_e678b0_13* m18;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_0e6a760(void*);
void sub_0e6a7b0(void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16d0ded;
extern char data_1b50000;
extern C_e678b0_18 data_1ca1d70;
extern C_e678b0_19 data_1cab240;
extern Single<88>* data_1cc2c48;
void f_e678b0(C_e678b0_17* x0) {
    C_e678b0_0* x0_10;
    C_e678b0_1* x0_11;
    C_e678b0_2* x0_12;
    C_e678b0_3* x0_13;
    C_e678b0_3* x0_14;
    C_e678b0_4* x0_17;
    C_e678b0_5* x0_18;
    C_e678b0_6* x0_19;
    C_e678b0_7* x0_20;
    C_e678b0_7* x0_21;
    C_e678b0_8* x0_22;
    C_e678b0_9* x0_23;
    C_e678b0_10* x0_24;
    C_e678b0_11* x0_25;
    C_e678b0_11* x0_26;
    C_e678b0_11* x0_3;
    C_e678b0_8* x0_4;
    C_e678b0_9* x0_5;
    C_e678b0_10* x0_6;
    C_e678b0_10* x0_7;
    Owner* x19_2;
    C_e678b0_12* x8_20;
    C_e678b0_13* x8_41;
    C_e678b0_14* x8_5;
    C_e678b0_15 fr10;
    C_e678b0_16 fr0;
    x8_5 = itself(x0->m10cb0).v9()->m18;
    x8_5->m58 = x8_5->m58 | 1;
    x0_3 = x0->m10d80;
    x0_3->v4(0);
    x0_4 = x0->m10d98;
    x0_4->v4(0);
    x0_5 = x0->m10d50;
    x0_5->v4(0);
    x0_6 = x0->m10d68;
    x0_6->v4(1);
    x0_7 = x0->m10d68;
    x0_7->v29();
    x8_20 = itself(x0->m10e18).v9()->m18;
    x8_20->m58 = x8_20->m58 | 1;
    x0_10 = x0->m10ee8;
    x0_10->v4(0);
    x0_11 = x0->m10f00;
    x0_11->v4(0);
    x0_12 = x0->m10eb8;
    x0_12->v4(0);
    x0_13 = x0->m10ed0;
    x0_13->v4(1);
    x0_14 = x0->m10ed0;
    x0_14->v29();
    x8_41 = itself(x0->m10f80).v9()->m18;
    x8_41->m58 = x8_41->m58 | 1;
    x0_17 = x0->m11050;
    x0_17->v4(0);
    x0_18 = x0->m11068;
    x0_18->v4(0);
    x0_19 = x0->m11020;
    x0_19->v4(0);
    x0_20 = x0->m11038;
    x0_20->v4(1);
    x0_21 = x0->m11038;
    x0_21->v29();
    x0->m159b2 = 0;
    x0_22 = x0->m10d98;
    x0_22->v4(0);
    x0_23 = x0->m10d50;
    x0_23->v4(0);
    x0_24 = x0->m10d68;
    x0_24->v4(0);
    x0_25 = x0->m10d80;
    (*(float (***)(void*, unsigned))x0_25)[4]((void*)x0_25, 1);
    x0_26 = x0->m10d80;
    x0_26->v24(1.0f);
    sub_0e6a760(x0);
    sub_0e6a7b0(x0);
    (void*)fresh<88,83>(data_1cc2c48);
    fr10.sub_0e57100(*(unsigned char*)((char*)((char*)x0 + (unsigned long)x0->m159b0 * 16512) + 18936));
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        cw.on = false;
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16d0ded;
    fr0.m8 = 19;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
}
}

namespace at_e67c90 {
struct C_e67c90_0;
struct C_e67c90_1;
struct C_e67c90_2;
struct C_e67c90_6;
struct C_e67c90_3;
struct C_e67c90_4;
struct C_e67c90_5;
struct C_e67c90_0 {
    C_e67c90_1* sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e67c90_1 {
    char _0[0x52];
    unsigned char m52;
};
struct C_e67c90_2 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_e67c90_6 {
};
struct C_e67c90_3 {
    void* sub_0e6a570();
    char _0[0x80];
    C_e67c90_6 m80;
    char _81[0x9af];
    C_e67c90_0* ma30;
    char _a38[0x14f7a];
    unsigned char m159b2;
};
struct C_e67c90_4 {
    void sub_009d3b0();
};
struct C_e67c90_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
C_e67c90_1* sub_0e60c60(void*, unsigned);
C_e67c90_1* sub_0e6a570(void*);
void sub_0f35ce0(unsigned long);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ba72c;
extern char data_1b50000;
extern C_e67c90_4 data_1ca1d70;
extern C_e67c90_5 data_1cab240;
extern Single<88>* data_1cc2c48;
void* f_e67c90(C_e67c90_3* x0) {
    float s8_1;
    C_e67c90_0* x0_1;
    C_e67c90_1* x0_2;
    C_e67c90_2 fr0;
    x0_1 = x0->ma30;
    s8_1 = x0_1->m20;
    x0_2 = x0_1->sub_114c910();
    if (s8_1 == (float)((unsigned)(unsigned long)x0_2 & 65535)) {
        x0_2 = (C_e67c90_1*)fresh<88,83>(data_1cc2c48);
        if (x0_2->m52 == 0) {
            x0_2 = sub_0e6a570(x0);
            if ((unsigned long)x0_2 >> 0 & 1) {
                if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                    {
                    auto c3_ = [&]() INLINE {
                        __cxa_guard_abort(&data_1cab240);
                    };
                    Guard<decltype(c3_)> c3{c3_, true};
                    data_1ca1d70.sub_009d3b0();
                    c3.on = false;
                    }
                    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                    __cxa_guard_release(&data_1cab240);
                }
                fr0.m0 = &data_16ba72c;
                fr0.m8 = 12;
                fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
                sub_0f35ce0((unsigned long)((unsigned long)((char*)x0 + (unsigned long)x0->m159b2 * 360) + 68784));
                x0_2 = sub_0e60c60(&x0->m80, 30);
            }
        }
    }
    return x0_2;
}
}

namespace at_e67e00 {
struct C_e67e00_0;
struct C_e67e00_1;
struct C_e67e00_4;
struct C_e67e00_3;
struct C_e67e00_2;
struct C_e67e00_5;
struct C_e67e00_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e67e00_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e67e00_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e67e00_5* v9();
};
struct C_e67e00_3 {
};
struct C_e67e00_2 {
    char _0[0x80];
    C_e67e00_3 m80;
    char _81[0x1133f];
    C_e67e00_4 m113c0;
    char _113c8[0x45ea];
    unsigned char m159b2;
};
struct C_e67e00_5 {
    char _0[0x18];
    C_e67e00_1* m18;
};
void sub_0e60c60(void*, unsigned);
void sub_0e69970(void*, unsigned, unsigned);
void sub_0e6a520(void*);
void f_e67e00(C_e67e00_2* x0) {
    C_e67e00_0* x0_1 = *(C_e67e00_0**)((char*)((char*)x0 + (unsigned long)x0->m159b2 * 360) + 69016);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0e69970(x0, 0, 0);
        sub_0e6a520(x0);
        C_e67e00_1* x8_10 = itself(x0->m113c0).v9()->m18;
        x8_10->m58 = x8_10->m58 & 254;
        sub_0e60c60(&x0->m80, 7);
        return;
    }
}
}

namespace at_e67ec0 {
struct C_e67ec0_4;
struct C_e67ec0;
struct C_e67ec0_1;
struct C_e67ec0_2;
struct C_e67ec0_3;
struct C_e67ec0_4 {
    void sub_0e60c60(unsigned);
};
struct C_e67ec0 {
    void f_e67ec0();
    char _0[0x80];
    C_e67ec0_4 m80;
};
struct C_e67ec0_1 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_e67ec0_2 {
    void sub_0ecc6e0();
};
struct C_e67ec0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_e67ec0_2 data_1c971c0;
extern C_e67ec0_3 data_1cab1d8;
void C_e67ec0::f_e67ec0() {
    Owner* x20_1;
    C_e67ec0_1 fr0;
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
    fr0.sub_0ed9c00(&data_1c971c0, 13);
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m80.sub_0e60c60(32);
}
}

namespace at_e68db0 {
struct C_e68db0_2;
struct C_e68db0;
struct C_e68db0_1;
struct C_e68db0_2 {
    void sub_0e60c60(unsigned);
};
struct C_e68db0 {
    void f_e68db0();
    char _0[0x80];
    C_e68db0_2 m80;
    char _81[0x15943];
    unsigned char m159c4;
    char _159c5[0x3];
    float m159c8;
};
struct C_e68db0_1 {
    float m0;
};
void sub_0f89af0();
extern C_e68db0_1 data_1cc6e88;
void C_e68db0::f_e68db0() {
    if (m159c4 != 0 && m159c8 <= 0.0f) {
        sub_0f89af0();
        m80.sub_0e60c60(38);
    }
    float s0_2 = data_1cc6e88.m0;
    float s0_3 = m159c8 - s0_2;
    m159c8 = (s0_3 < 0.0f ? 0.0f : s0_3);
}
}

namespace at_e68e20 {
struct C_e68e20_3;
struct C_e68e20;
struct C_e68e20_1;
struct C_e68e20_2;
struct C_e68e20_3 {
    void sub_0e60c60(unsigned);
};
struct C_e68e20 {
    void f_e68e20();
    char _0[0x80];
    C_e68e20_3 m80;
    char _81[0x1594c];
    unsigned char m159cd;
};
struct C_e68e20_1 {
    void sub_009d3b0();
};
struct C_e68e20_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00a6bb0(unsigned);
extern char data_1b50000;
extern C_e68e20_1 data_1ca1d70;
extern C_e68e20_2 data_1cab240;
void C_e68e20::f_e68e20() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_00a6bb0(0);
    m159cd = 0;
    m80.sub_0e60c60(15);
}
}

namespace at_e69170 {
struct C_e69170;
struct C_e69170_1;
struct C_e69170_2;
struct C_e69170_3;
struct C_e69170_4;
struct C_e69170_5;
struct C_e69170_6;
struct C_e69170_7;
struct C_e69170 {
    void f_e69170();
    char _0[0x9a0];
    C_e69170_1* m9a0;
    char _9a8[0x10];
    C_e69170_2* m9b8;
    char _9c0[0x10];
    C_e69170_3* m9d0;
    char _9d8[0x10];
    C_e69170_4* m9e8;
    char _9f0[0x10];
    C_e69170_5* ma00;
    char _a08[0x10];
    C_e69170_6* ma18;
    char _a20[0x10];
    C_e69170_7* ma30;
};
struct C_e69170_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e69170_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e69170::f_e69170() {
    m9a0->v4(0);
    m9b8->v4(0);
    m9d0->v4(0);
    m9e8->v4(0);
    ma00->v4(0);
    ma18->v4(0);
    ma30->v4(0);
}
}

namespace at_e695d0 {
struct C_e695d0;
struct C_e695d0_1;
struct C_e695d0_2;
struct C_e695d0_3;
struct C_e695d0 {
    void f_e695d0();
    char _0[0x8];
    C_e695d0_1* m8;
    char _10[0x8];
    C_e695d0_2* m18;
};
struct C_e695d0_1 {
    C_e695d0_3* m0;
};
struct C_e695d0_2 {
    char _0[0x159c4];
    unsigned char m159c4;
};
struct C_e695d0_3 {
    char _0[0x20];
    void* m20;
};
void C_e695d0::f_e695d0() {
    C_e695d0_1* x8_1 = m8;
    void* x9_2 = x8_1->m0->m20;
    C_e695d0_2* x19_1 = m18;
    x19_1->m159c4 = ((unsigned (*)(unsigned long))x9_2)((unsigned long)x8_1);
}
}

namespace at_e698d0 {
struct C_e698d0;
struct C_e698d0_1;
struct C_e698d0 {
    void f_e698d0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_e698d0_1* m20;
};
struct C_e698d0_1 {
    void sub_0e69870();
};
extern char data_1c275f8;
void C_e698d0::f_e698d0() {
    m0 = &data_1c275f8;
    m20->sub_0e69870();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_e69920 {
struct C_e69920;
struct C_e69920_1;
struct C_e69920 {
    void f_e69920();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_e69920_1* m20;
};
struct C_e69920_1 {
    void sub_0e69870();
};
extern char data_1c275f8;
void C_e69920::f_e69920() {
    m0 = &data_1c275f8;
    m20->sub_0e69870();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_e6a760 {
struct C_e6a760;
struct C_e6a760_1;
struct C_e6a760 {
    void sub_0e69170();
    void f_e6a760();
    char _0[0xa30];
    C_e6a760_1* ma30;
};
struct C_e6a760_1 {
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
void C_e6a760::f_e6a760() {
    sub_0e69170();
    ma30->v4(1);
    ma30->v24(1.0f);
}
}

namespace at_e6a7b0 {
struct C_e6a7b0;
struct C_e6a7b0_1;
struct C_e6a7b0 {
    void sub_0e6a800();
    void f_e6a7b0();
    char _0[0xa60];
    C_e6a7b0_1* ma60;
};
struct C_e6a7b0_1 {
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
void C_e6a7b0::f_e6a7b0() {
    sub_0e6a800();
    ma60->v4(1);
    ma60->v24(1.0f);
}
}

namespace at_e6a800 {
struct C_e6a800;
struct C_e6a800_1;
struct C_e6a800_2;
struct C_e6a800_3;
struct C_e6a800 {
    void f_e6a800();
    char _0[0xa48];
    C_e6a800_1* ma48;
    char _a50[0x10];
    C_e6a800_2* ma60;
    char _a68[0x10];
    C_e6a800_3* ma78;
};
struct C_e6a800_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6a800_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6a800_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e6a800::f_e6a800() {
    ma48->v4(0);
    ma60->v4(0);
    ma78->v4(0);
}
}

namespace at_e6b100 {
struct C_e6b100;
struct C_e6b100_1;
struct C_e6b100 {
    void sub_0e69170();
    void f_e6b100();
    char _0[0xa18];
    C_e6b100_1* ma18;
};
struct C_e6b100_1 {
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
void C_e6b100::f_e6b100() {
    sub_0e69170();
    ma18->v4(1);
    ma18->v24(1.0f);
}
}

namespace at_e6b150 {
struct C_e6b150;
struct C_e6b150_1;
struct C_e6b150 {
    void sub_0e6a800();
    void f_e6b150();
    char _0[0xa48];
    C_e6b150_1* ma48;
};
struct C_e6b150_1 {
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
void C_e6b150::f_e6b150() {
    sub_0e6a800();
    ma48->v4(1);
    ma48->v24(1.0f);
}
}

namespace at_e6b1a0 {
struct C_e6b1a0;
struct C_e6b1a0_1;
struct C_e6b1a0 {
    void sub_0e69170();
    void f_e6b1a0();
    char _0[0x9b8];
    C_e6b1a0_1* m9b8;
};
struct C_e6b1a0_1 {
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
void C_e6b1a0::f_e6b1a0() {
    sub_0e69170();
    m9b8->v4(1);
    m9b8->v29();
}
}

namespace at_e6b1e0 {
struct C_e6b1e0;
struct C_e6b1e0_1;
struct C_e6b1e0 {
    void sub_0e6a800();
    void f_e6b1e0();
    char _0[0xa78];
    C_e6b1e0_1* ma78;
};
struct C_e6b1e0_1 {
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
void C_e6b1e0::f_e6b1e0() {
    sub_0e6a800();
    ma78->v4(1);
    ma78->v24(1.0f);
}
}

namespace at_e6b420 {
struct C_e6b420;
struct C_e6b420_1;
struct C_e6b420 {
    void sub_0e69170();
    void f_e6b420();
    char _0[0xa00];
    C_e6b420_1* ma00;
};
struct C_e6b420_1 {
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
void C_e6b420::f_e6b420() {
    sub_0e69170();
    ma00->v4(1);
    ma00->v24(1.0f);
}
}

namespace at_e6b470 {
struct C_e6b470;
struct C_e6b470_1;
struct C_e6b470 {
    void sub_0e69170();
    void f_e6b470(float s0);
    char _0[0x9d0];
    C_e6b470_1* m9d0;
};
struct C_e6b470_1 {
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
void C_e6b470::f_e6b470(float s0) {
    sub_0e69170();
    C_e6b470_1* x0_1 = m9d0;
    x0_1->v4(1);
    m9d0->v24(s0);
}
}

namespace at_e6bda0 {
struct C_e6bda0;
struct C_e6bda0_1;
struct C_e6bda0 {
    void f_e6bda0(C_e6bda0_1* x1);
    void* m0;
    void* m8;
    char _10[0x8];
    unsigned long m18;
    unsigned long m20;
    void* m28;
    unsigned long m30;
    unsigned long m38;
    void* m40;
    unsigned char m48;
    char _49[0x7];
    C_e6bda0_1* m50;
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
struct C_e6bda0_1 {
    char _0[0xff];
    unsigned char mff;
    unsigned long m100;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27768;
extern char data_1c277a8;
extern char data_1c277d8;
extern char data_1c27820;
void C_e6bda0::f_e6bda0(C_e6bda0_1* x1) {
    unsigned long x24_1;
    unsigned long x9_2;
    m58 = ((char*)&data_1c277d8 + 40);
    m0 = &data_1c277d8;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    m0 = &data_1c27768;
    m58 = ((char*)&data_1c27768 + 40);
    x24_1 = x1->m100;
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c277a8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(&m8);
    c6.on = false;
    }
    m48 = 1;
    x1->mff = 0;
    x9_2 = (unsigned long)((unsigned long)((char*)x1 + x24_1));
    m28 = &x1->mff;
    m30 = x9_2;
    m38 = x9_2;
    m40 = &x1->mff;
    m8 = &data_1c27820;
    m50 = x1;
    m18 = x9_2;
    m20 = x9_2;
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c277a8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)this + 88)).init(&m8);
    c7.on = false;
    }
    me0 = nullptr;
    me8 = 0xffffffff;
}
}

namespace at_e6beb0 {
struct C_e6beb0;
struct C_e6beb0_1;
struct C_e6beb0_2;
struct C_e6beb0_3;
struct C_e6beb0_4;
struct C_e6beb0_5;
struct C_e6beb0_6;
struct C_e6beb0 {
    void sub_090c8f0(void*, void*, void*, void*, void*);
    void f_e6beb0(void* x1, C_e6beb0_6* x2, unsigned p3);
};
struct C_e6beb0_1 {
    char _0[0x60];
    void* m60;
    Owner* m68;
};
struct C_e6beb0_2 {
    void* m0;
    Owner* m8;
};
struct C_e6beb0_3 {
    void sub_10aa800(void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_e6beb0_4 {
    void sub_0e6c330(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    char _10[0x10];
};
struct C_e6beb0_5 {
    void sub_0e6c750(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    char _10[0x10];
};
struct C_e6beb0_6 {
    C_e6beb0_1* m0;
    Owner* m8;
};
void C_e6beb0::f_e6beb0(void* x1, C_e6beb0_6* x2, unsigned p3) {
    Owner* x0_1;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    C_e6beb0_1* x24_1;
    void* x8_2;
    C_e6beb0_2 fr60;
    C_e6beb0_3 fr48;
    C_e6beb0_4 fr28;
    C_e6beb0_5 fr8;
    x24_1 = x2->m0;
    x19_1 = x2->m8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    x0_1 = x24_1->m68;
    if (x0_1) {
        x0_1 = x0_1->lock();
        if (x0_1) {
            x8_2 = x24_1->m60;
        } else {
Le6c0b0:;
            x8_2 = nullptr;
        }
    } else {
        goto Le6c0b0;
    }
    fr60.m0 = x8_2;
    fr60.m8 = x0_1;
    {
    auto c01_ = [&]() INLINE {
        Owner* x21_5e = fr60.m8;
        if (x21_5e) {
            x21_5e->__release_shared();
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr48.sub_10aa800(x2);
    {
    auto c02_ = [&]() INLINE {
        Owner* x21_4e = fr48.m8;
        if (x21_4e) {
            x21_4e->__release_shared();
        }
    };
    Guard<decltype(c02_)> c02{c02_, true};
    fr28.sub_0e6c330(x2, p3);
    {
    auto c03_ = [&]() INLINE {
        Owner* x21_3e = fr28.m8;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
    };
    Guard<decltype(c03_)> c03{c03_, true};
    fr8.sub_0e6c750(x2, p3);
    {
    auto c25_ = [&]() INLINE {
        Owner* x21_2e = fr8.m8;
        if (x21_2e) {
            x21_2e->__release_shared();
        }
    };
    Guard<decltype(c25_)> c25{c25_, true};
    sub_090c8f0(x1, &fr60, &fr48, &fr28, &fr8);
    c25.on = false;
    }
    c03.on = false;
    }
    c02.on = false;
    }
    c01.on = false;
    }
    x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = fr28.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr48.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x20_5 = fr60.m8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_e6c230 {
struct C_e6c230_1;
struct C_e6c230;
struct C_e6c230_1 {
};
struct C_e6c230 {
    float f_e6c230() noexcept;
    void* m0;
    C_e6c230_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
float lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27768;
extern char data_1c277a8;
float C_e6c230::f_e6c230() noexcept {
    m0 = &data_1c27768;
    m58 = ((char*)&data_1c27768 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c277a8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c277a8);
    return lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
}
}

namespace at_e6cfa0 {
struct C_e6cfa0;
struct C_e6cfa0_1;
struct C_e6cfa0_2;
struct C_e6cfa0 {
    unsigned f_e6cfa0();
    char _0[0x30];
    C_e6cfa0_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_e6cfa0_2* m48;
};
struct C_e6cfa0_1 {
    unsigned char m0;
};
struct C_e6cfa0_2 {
    char _0[0x100];
    void* m100;
};
unsigned C_e6cfa0::f_e6cfa0() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_e6cfa0_1* x8_3 = m30;
    C_e6cfa0_2* x9_1 = m48;
    x9_1->m100 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_e6cfd0 {
struct C_e6cfd0_0;
struct C_e6cfd0_1;
struct C_e6cfd0_2;
struct C_e6cfd0_0 {
    char _0[0x100];
    void* m100;
};
struct C_e6cfd0_1 {
    C_e6cfd0_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_e6cfd0_0* m48;
};
struct C_e6cfd0_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_e6cfd0(C_e6cfd0_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_e6cfd0_0* x9_1 = x0->m48;
    x9_1->m100 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_e6d080 {
struct C_e6d080;
struct C_e6d080_1;
struct C_e6d080_2;
struct C_e6d080 {
    void f_e6d080();
    char _0[0x970];
    C_e6d080_1* m970;
    char _978[0x10];
    C_e6d080_2* m988;
};
struct C_e6d080_1 {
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
};
struct C_e6d080_2 {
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
void C_e6d080::f_e6d080() {
    m970->v28();
    m970->v4(0);
    m988->v4(1);
    m988->v24(1.0f);
}
}

namespace at_e6d370 {
struct C_e6d370;
struct C_e6d370_1;
struct C_e6d370 {
    void sub_0e69170();
    void f_e6d370(float s0);
    char _0[0x9e8];
    C_e6d370_1* m9e8;
};
struct C_e6d370_1 {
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
void C_e6d370::f_e6d370(float s0) {
    sub_0e69170();
    C_e6d370_1* x0_1 = m9e8;
    x0_1->v4(1);
    m9e8->v24(s0);
}
}

namespace at_e6d6a0 {
struct C_e6d6a0;
struct C_e6d6a0_1;
struct C_e6d6a0 {
    void sub_0e69170();
    void f_e6d6a0(float s0);
    char _0[0x9b8];
    C_e6d6a0_1* m9b8;
};
struct C_e6d6a0_1 {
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
void C_e6d6a0::f_e6d6a0(float s0) {
    sub_0e69170();
    C_e6d6a0_1* x0_1 = m9b8;
    x0_1->v4(1);
    m9b8->v24(s0);
}
}

namespace at_e6d6f0 {
struct C_e6d6f0;
struct C_e6d6f0_1;
struct C_e6d6f0_2;
struct C_e6d6f0 {
    void f_e6d6f0();
    char _0[0x970];
    C_e6d6f0_1* m970;
    char _978[0x10];
    C_e6d6f0_2* m988;
};
struct C_e6d6f0_1 {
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
struct C_e6d6f0_2 {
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
};
void C_e6d6f0::f_e6d6f0() {
    m988->v28();
    m988->v4(0);
    m970->v4(1);
    m970->v24(1.0f);
}
}

namespace at_e6dc50 {
struct C_e6dc50_1;
struct C_e6dc50_3;
struct C_e6dc50_6;
struct C_e6dc50_5;
struct C_e6dc50;
struct C_e6dc50_2;
struct C_e6dc50_4;
struct C_e6dc50_1 {
    Owner* m0;
    char _8[0x10];
};
struct C_e6dc50_3 {
    void sub_0e6da10();
    char _0[0xf0];
};
struct C_e6dc50_6 {
};
struct C_e6dc50_5 {
};
struct C_e6dc50 {
    void sub_0e59540();
    void f_e6dc50();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_e6dc50_5 m90;
    char _91[0x1f];
    C_e6dc50_4* mb0;
    char _b8[0x148];
    C_e6dc50_3 m200;
    char _2f0[0x1e8];
    Owner* m4d8;
    char _4e0[0x10];
    C_e6dc50_6 m4f0;
    char _4f1[0x1f];
    C_e6dc50_2* m510;
    char _518[0x10];
    C_e6dc50_1 m528;
    char _540[0x78];
    Owner* m5b8;
};
struct C_e6dc50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_e6dc50_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c278e8;
void C_e6dc50::f_e6dc50() {
    Owner* x20_1 = m5b8;
    m0 = &data_1c278e8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_e6dc50_1* ar0 = &m528;
    C_e6dc50_1* el0 = ar0 + 6;
    do {
        el0 = el0 - 1;
        Owner* x20_2 = el0->m0;
        if (x20_2) {
            x20_2->__release_shared();
        }
    } while (el0 != ar0);
    C_e6dc50_2* x0_1p = m510;
    if ((void*)&m4f0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x20_8 = m4d8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    C_e6dc50_3* ar1 = &m200;
    C_e6dc50_3* el1 = ar1 + 3;
    do {
        el1 = el1 - 1;
        el1->sub_0e6da10();
    } while (el1 != ar1);
    C_e6dc50_4* x0_5p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_0e59540();
}
}

namespace at_e6e850 {
struct C_e6e850_1;
struct C_e6e850_2;
struct C_e6e850_3;
struct C_e6e850;
struct C_e6e850_4;
struct C_e6e850_5;
struct C_e6e850_1 {
    void sub_0f39d80();
};
struct C_e6e850_2 {
    void sub_0f39d80();
};
struct C_e6e850_3 {
    void sub_0f39d80();
};
struct C_e6e850 {
    void f_e6e850();
    char _0[0x1f0];
    unsigned m1f0;
    char _1f4[0xc];
    C_e6e850_1 m200;
    char _201[0xef];
    C_e6e850_2 m2f0;
    char _2f1[0xef];
    C_e6e850_3 m3e0;
    char _3e1[0x14f];
    C_e6e850_4* m530;
    char _538[0x10];
    C_e6e850_5* m548;
};
struct C_e6e850_4 {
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
struct C_e6e850_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_e6e850::f_e6e850() {
    m530->v4(1);
    m548->v4(0);
    m530->v24(1.0f);
    m1f0 = 0xffffffff;
    m200.sub_0f39d80();
    m2f0.sub_0f39d80();
    m3e0.sub_0f39d80();
}
}

namespace at_e6e8d0 {
struct C_e6e8d0_2;
struct C_e6e8d0;
struct C_e6e8d0_1;
struct C_e6e8d0_2 {
    void sub_0e6e540(unsigned);
};
struct C_e6e8d0 {
    void f_e6e8d0();
    char _0[0x80];
    C_e6e8d0_2 m80;
    char _81[0x4af];
    C_e6e8d0_1* m530;
};
struct C_e6e8d0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_e6e8d0::f_e6e8d0() {
    C_e6e8d0_1* x0_1 = m530;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0e6e540(2);
        return;
    }
}
}

namespace at_e6ee60 {
struct C_e6ee60_0;
struct C_e6ee60_2;
struct C_e6ee60_1;
struct C_e6ee60_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e6ee60_2 {
};
struct C_e6ee60_1 {
    char _0[0x80];
    C_e6ee60_2 m80;
    char _81[0x173];
    int m1f4;
};
void sub_0e6e540(void*, unsigned);
void f_e6ee60(C_e6ee60_1* x0) {
    unsigned long x8_1 = (long)x0->m1f4;
    if (!(x8_1 >> 31 & 1)) {
        C_e6ee60_0* x0_1 = *(C_e6ee60_0**)((char*)(x8_1 * 240 + (unsigned long)x0) + 720);
        if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
            sub_0e6e540(&x0->m80, 4);
            return;
        }
        return;
    }
    sub_0e6e540(&x0->m80, 4);
}
}

namespace at_e6eed0 {
struct C_e6eed0;
struct C_e6eed0_1;
struct C_e6eed0_2;
struct C_e6eed0 {
    void f_e6eed0();
    char _0[0x530];
    C_e6eed0_1* m530;
    char _538[0x10];
    C_e6eed0_2* m548;
};
struct C_e6eed0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6eed0_2 {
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
void C_e6eed0::f_e6eed0() {
    m530->v4(0);
    m548->v4(1);
    m548->v24(1.0f);
}
}

namespace at_e6ef30 {
struct C_e6ef30_3;
struct C_e6ef30;
struct C_e6ef30_1;
struct C_e6ef30_2;
struct C_e6ef30_3 {
    void sub_0e6e540(unsigned);
};
struct C_e6ef30 {
    void f_e6ef30();
    char _0[0x80];
    C_e6ef30_3 m80;
    char _81[0x16f];
    unsigned m1f0;
    unsigned m1f4;
    char _1f8[0x318];
    C_e6ef30_2* m510;
    char _518[0x30];
    C_e6ef30_1* m548;
};
struct C_e6ef30_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_e6ef30_2 {
    void sub_0e6f970(unsigned);
};
void C_e6ef30::f_e6ef30() {
    C_e6ef30_1* x0_1 = m548;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_e6ef30_2* x0_3 = m510;
        unsigned x8_2 = m1f4;
        unsigned x1_1 = ((int)x8_2 < 0 ? 4 : x8_2);
        m1f0 = x1_1;
        if (x0_3) {
            x0_3->sub_0e6f970(x1_1);
        }
        m80.sub_0e6e540(0);
        return;
    }
}
}

namespace at_e6f2e0 {
struct C_e6f2e0 {
    void f_e6f2e0();
    void* m0;
    char _8[0x38];
    unsigned char m40;
    char _41[0xf];
    void* m50;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c27a50;
void C_e6f2e0::f_e6f2e0() {
    m0 = &data_1c27a50;
    if (m40 >> 0 & 1) {
        ::operator delete(m50);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(this);
}
}

namespace at_e6f320 {
struct C_e6f320 {
    void f_e6f320();
    void* m0;
    char _8[0x38];
    unsigned char m40;
    char _41[0xf];
    void* m50;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c27a50;
void C_e6f320::f_e6f320() {
    m0 = &data_1c27a50;
    if (m40 >> 0 & 1) {
        ::operator delete(m50);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(this);
    ::operator delete(this);
}
}

namespace at_e6f4c0 {
struct C_e6f4c0;
struct C_e6f4c0_1;
struct C_e6f4c0 {
    unsigned long f_e6f4c0();
    char _0[0x18];
    C_e6f4c0_1* m18;
    unsigned long m20;
    char _28[0x8];
    unsigned long m30;
    char _38[0x20];
    unsigned long m58;
    unsigned char m60;
};
struct C_e6f4c0_1 {
    unsigned char m0;
};
unsigned long C_e6f4c0::f_e6f4c0() {
    unsigned long x8_1 = m58;
    unsigned long x9_1 = m30;
    if (x8_1 < x9_1) {
        x8_1 = x9_1;
        m58 = x9_1;
    }
    if (!(m60 >> 3 & 1)) {
        return 0xffffffff;
    }
    unsigned long x9_3 = m20;
    if (x9_3 < x8_1) {
        x9_3 = x8_1;
        m20 = x8_1;
    }
    C_e6f4c0_1* x8_2 = m18;
    if (x8_2 < (__typeof__(x8_2))x9_3) {
        return (unsigned long)x8_2->m0;
    }
    return 0xffffffff;
}
}

namespace at_e6f740 {
struct C_e6f740 {
    void f_e6f740();
    void* m0;
    void* m8;
    char _10[0x38];
    unsigned char m48;
    char _49[0xf];
    void* m58;
    char _60[0x10];
    void* m70;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27988;
extern char data_1c27a08;
extern char data_1c27a50;
void C_e6f740::f_e6f740() {
    m0 = &data_1c27a08;
    m70 = ((char*)&data_1c27a08 + 40);
    m8 = &data_1c27a50;
    if (m48 >> 0 & 1) {
        ::operator delete(m58);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c27988);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m70);
}
}

namespace at_e6f7c0 {
struct C_e6f7c0 {
    void f_e6f7c0();
    void* m0;
    void* m8;
    char _10[0x38];
    unsigned char m48;
    char _49[0xf];
    void* m58;
    char _60[0x10];
    void* m70;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27988;
extern char data_1c27a08;
extern char data_1c27a50;
void C_e6f7c0::f_e6f7c0() {
    m0 = &data_1c27a08;
    m70 = ((char*)&data_1c27a08 + 40);
    m8 = &data_1c27a50;
    if (m48 >> 0 & 1) {
        ::operator delete(m58);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c27988);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m70);
    ::operator delete(this);
}
}

namespace at_e6f850 {
struct C_e6f850_0;
struct C_e6f850_1;
struct C_e6f850_0 {
    void* m0;
    void* m8;
    char _10[0x38];
    unsigned char m48;
    char _49[0xf];
    void* m58;
    char _60[0x10];
    void* m70;
};
struct C_e6f850_1 {
    void* m0;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27988;
extern char data_1c27a08;
extern char data_1c27a50;
void f_e6f850(C_e6f850_1* x0) {
    C_e6f850_0* x19_1 = (C_e6f850_0*)(unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m0 = &data_1c27a08;
    x19_1->m70 = ((char*)&data_1c27a08 + 40);
    x19_1->m8 = &data_1c27a50;
    if (x19_1->m48 >> 0 & 1) {
        ::operator delete(x19_1->m58);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x19_1->m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x19_1, &data_1c27988);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&x19_1->m70);
}
}

namespace at_e6f8e0 {
struct C_e6f8e0_0;
struct C_e6f8e0_1;
struct C_e6f8e0_0 {
    void* m0;
    void* m8;
    char _10[0x38];
    unsigned char m48;
    char _49[0xf];
    void* m58;
    char _60[0x10];
    void* m70;
};
struct C_e6f8e0_1 {
    void* m0;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c27988;
extern char data_1c27a08;
extern char data_1c27a50;
void f_e6f8e0(C_e6f8e0_1* x0) {
    C_e6f8e0_0* x19_1 = (C_e6f8e0_0*)(unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m0 = &data_1c27a08;
    x19_1->m70 = ((char*)&data_1c27a08 + 40);
    x19_1->m8 = &data_1c27a50;
    if (x19_1->m48 >> 0 & 1) {
        ::operator delete(x19_1->m58);
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x19_1->m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x19_1, &data_1c27988);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&x19_1->m70);
    ::operator delete(x19_1);
}
}

namespace at_e6f9d0 {
struct C_e6f9d0_1;
struct C_e6f9d0_2;
struct C_e6f9d0_3;
struct C_e6f9d0;
struct C_e6f9d0_1 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_e6f9d0_2 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_e6f9d0_3 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_e6f9d0 {
    void f_e6f9d0(unsigned p1);
    char _0[0x1f4];
    unsigned m1f4;
    char _1f8[0x8];
    C_e6f9d0_1 m200;
    char _201[0xef];
    C_e6f9d0_2 m2f0;
    char _2f1[0xef];
    C_e6f9d0_3 m3e0;
};
void C_e6f9d0::f_e6f9d0(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 <= 2) {
        m1f4 = (unsigned)x1;
        if ((unsigned)x1 != 0) {
            m200.sub_0f39d80();
            if ((unsigned)x1 == 1) {
                m2f0.sub_0f39d10();
                m3e0.sub_0f39d80();
                return;
            }
            m2f0.sub_0f39d80();
            m3e0.sub_0f39d10();
            return;
        }
        m200.sub_0f39d10();
        m2f0.sub_0f39d80();
        m3e0.sub_0f39d80();
        return;
    }
}
}

namespace at_e6fa50 {
struct C_e6fa50_0;
struct C_e6fa50_1;
struct C_e6fa50_2;
struct C_e6fa50_3;
struct C_e6fa50_0 {
    char _0[0x108];
};
struct C_e6fa50_1 {
    char _0[0xf0];
};
struct C_e6fa50_2 {
    char _0[0x5c0];
    void* m5c0;
};
struct C_e6fa50_3 {
    void* m0;
};
void sub_0908e90(void*, void*);
void sub_0e6bda0(void*, void*);
void sub_0e6c230(void*) noexcept;
void sub_10de6f0(void*, void*);
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void f_e6fa50(C_e6fa50_2* x0, C_e6fa50_3* x1) {
    C_e6fa50_0 frf8;
    C_e6fa50_1 fr8;
    if (x1->m0) {
        (unsigned long)__builtin_memset(&frf8, 0, 264);
        sub_0e6bda0(&fr8, &frf8);
        {
        auto c3_ = [&]() INLINE {
            sub_0e6c230(&fr8);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0908e90(&fr8, x1);
        sub_10de6f0(x0->m5c0, &frf8);
        c3.on = false;
        }
        sub_0e6c230(&fr8);
    }
}
}

namespace at_e6fae0 {
struct C_e6fae0;
struct C_e6fae0_1;
struct C_e6fae0_2;
struct C_e6fae0_3;
struct C_e6fae0_4;
struct C_e6fae0 {
    void f_e6fae0();
    char _0[0x560];
    C_e6fae0_1* m560;
    char _568[0x10];
    C_e6fae0_2* m578;
    char _580[0x10];
    C_e6fae0_3* m590;
    char _598[0x10];
    C_e6fae0_4* m5a8;
};
struct C_e6fae0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6fae0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6fae0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e6fae0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e6fae0::f_e6fae0() {
    m560->v4(0);
    m578->v4(0);
    m590->v4(0);
    m5a8->v4(0);
}
}

namespace at_e6fb50 {
struct C_e6fb50_4;
struct C_e6fb50_7;
struct C_e6fb50;
struct C_e6fb50_1;
struct C_e6fb50_2;
struct C_e6fb50_3;
struct C_e6fb50_5;
struct C_e6fb50_6;
struct C_e6fb50_4 {
    void sub_0e6e540(unsigned);
};
struct C_e6fb50_7 {
};
struct C_e6fb50 {
    void sub_0e6f9d0(unsigned);
    void sub_0e6fa50(unsigned);
    void sub_0e6fae0();
    void f_e6fb50(unsigned long x1, C_e6fb50_2* x2, C_e6fb50_3* x3);
    char _0[0x70];
    unsigned char m70;
    char _71[0xf];
    C_e6fb50_4 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x16a];
    unsigned m1f8;
    char _1fc[0xec];
    C_e6fb50_5* m2e8;
    char _2f0[0xe8];
    C_e6fb50_6* m3d8;
    char _3e0[0x170];
    C_e6fb50_7 m550;
};
struct C_e6fb50_1 {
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
struct C_e6fb50_2 {
    void* m0;
};
struct C_e6fb50_3 {
    void* m0;
};
struct C_e6fb50_5 {
    void sub_0f39e60(void*);
};
struct C_e6fb50_6 {
    void sub_0f39e60(void*);
};
void C_e6fb50::f_e6fb50(unsigned long x1, C_e6fb50_2* x2, C_e6fb50_3* x3) {
    m1f8 = 2;
    sub_0e6fa50((unsigned)x1);
    if (x2->m0) {
        m2e8->sub_0f39e60(x2);
    }
    if (x3->m0) {
        m3d8->sub_0f39e60(x3);
    }
    sub_0e6fae0();
    (*(C_e6fb50_1**)((char*)((long)(int)m1f8 * 24 + (unsigned long)&m550) + 16))->v4(1);
    (*(C_e6fb50_1**)((char*)((long)(int)m1f8 * 24 + (unsigned long)&m550) + 16))->v24(1.0f);
    if (m8d == 0) {
        m70 = 1;
        m80.sub_0e6e540(1);
    }
    sub_0e6f9d0(0);
}
}

namespace at_e6fc20 {
struct C_e6fc20_4;
struct C_e6fc20_7;
struct C_e6fc20;
struct C_e6fc20_1;
struct C_e6fc20_2;
struct C_e6fc20_3;
struct C_e6fc20_5;
struct C_e6fc20_6;
struct C_e6fc20_8;
struct C_e6fc20_4 {
    void sub_0e6e540(unsigned);
};
struct C_e6fc20_7 {
};
struct C_e6fc20 {
    void sub_0e6f9d0(unsigned);
    void sub_0e6fae0();
    void f_e6fc20(C_e6fc20_2* x1, C_e6fc20_3* x2);
    char _0[0x70];
    unsigned char m70;
    char _71[0xf];
    C_e6fc20_4 m80;
    char _81[0xc];
    unsigned char m8d;
    char _8e[0x16a];
    unsigned m1f8;
    char _1fc[0xec];
    C_e6fc20_5* m2e8;
    char _2f0[0xe8];
    C_e6fc20_6* m3d8;
    char _3e0[0x170];
    C_e6fc20_7 m550;
    char _551[0x6f];
    C_e6fc20_8* m5c0;
};
struct C_e6fc20_1 {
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
struct C_e6fc20_2 {
    void* m0;
};
struct C_e6fc20_3 {
    void* m0;
};
struct C_e6fc20_5 {
    void sub_0f39e60(void*);
};
struct C_e6fc20_6 {
    void sub_0f39e60(void*);
};
struct C_e6fc20_8 {
    void sub_10de6f0(void*);
};
extern char data_1703a6c;
void C_e6fc20::f_e6fc20(C_e6fc20_2* x1, C_e6fc20_3* x2) {
    m1f8 = 2;
    m5c0->sub_10de6f0(&data_1703a6c);
    if (x1->m0) {
        m2e8->sub_0f39e60(x1);
    }
    if (x2->m0) {
        m3d8->sub_0f39e60(x2);
    }
    sub_0e6fae0();
    (*(C_e6fc20_1**)((char*)((long)(int)m1f8 * 24 + (unsigned long)&m550) + 16))->v4(1);
    (*(C_e6fc20_1**)((char*)((long)(int)m1f8 * 24 + (unsigned long)&m550) + 16))->v24(1.0f);
    if (m8d == 0) {
        m70 = 1;
        m80.sub_0e6e540(1);
    }
    sub_0e6f9d0(0);
}
}

}
// family 0x0e60c40 _ZN3per9at_e60c408C_e60c408f_e60c40Ev
// family 0x0e60fc0 _ZN3per9at_e60fc08C_e60fc08f_e60fc0Ev
// family 0x0e610b0 _ZN3per9at_e610b08f_e610b0EPNS0_10C_e610b0_2E
// family 0x0e61650 _ZN3per9at_e616508C_e616508f_e61650Ev
// family 0x0e629a0 _ZN3per9at_e629a08f_e629a0EPNS0_10C_e629a0_0E
// family 0x0e62d70 _ZN3per9at_e62d708C_e62d708f_e62d70Ev
// family 0x0e62dd0 _ZN3per9at_e62dd08C_e62dd08f_e62dd0Ev
// family 0x0e63140 _ZN3per9at_e631408f_e63140EPNS0_10C_e63140_2E
// family 0x0e63210 _ZN3per9at_e632108C_e632108f_e63210Ev
// family 0x0e638d0 _ZN3per9at_e638d08f_e638d0EPNS0_10C_e638d0_1E
// family 0x0e63cd0 _ZN3per9at_e63cd08C_e63cd08f_e63cd0Ev
// family 0x0e64e30 _ZN3per9at_e64e308C_e64e308f_e64e30Ev
// family 0x0e64e40 _ZN3per9at_e64e408C_e64e408f_e64e40Ev
// family 0x0e65280 _ZN3per9at_e652808C_e652808f_e65280Ev
// family 0x0e65810 _ZN3per9at_e658108f_e65810EPNS0_10C_e65810_2E
// family 0x0e65940 _ZN3per9at_e659408f_e65940EPNS0_10C_e65940_1E
// family 0x0e65ca0 _ZN3per9at_e65ca08f_e65ca0EPNS0_10C_e65ca0_6E
// family 0x0e66100 _ZN3per9at_e661008C_e661008f_e66100Ev
// family 0x0e66750 _ZN3per9at_e667508C_e667508f_e66750Ev
// family 0x0e667d0 _ZN3per9at_e667d08C_e667d08f_e667d0Ev
// family 0x0e66c10 _ZN3per9at_e66c108f_e66c10EPNS0_10C_e66c10_0E
// family 0x0e66c40 _ZN3per9at_e66c408f_e66c40EPNS0_10C_e66c40_1E
// family 0x0e67060 _ZN3per9at_e670608C_e670608f_e67060Ev
// family 0x0e678b0 _ZN3per9at_e678b08f_e678b0EPNS0_11C_e678b0_17E
// family 0x0e67c90 _ZN3per9at_e67c908f_e67c90EPNS0_10C_e67c90_3E
// family 0x0e67e00 _ZN3per9at_e67e008f_e67e00EPNS0_10C_e67e00_2E
// family 0x0e67ec0 _ZN3per9at_e67ec08C_e67ec08f_e67ec0Ev
// family 0x0e68db0 _ZN3per9at_e68db08C_e68db08f_e68db0Ev
// family 0x0e68e20 _ZN3per9at_e68e208C_e68e208f_e68e20Ev
// family 0x0e69170 _ZN3per9at_e691708C_e691708f_e69170Ev
// family 0x0e695d0 _ZN3per9at_e695d08C_e695d08f_e695d0Ev
// family 0x0e698d0 _ZN3per9at_e698d08C_e698d08f_e698d0Ev
// family 0x0e69920 _ZN3per9at_e699208C_e699208f_e69920Ev
// family 0x0e6a760 _ZN3per9at_e6a7608C_e6a7608f_e6a760Ev
// family 0x0e6a7b0 _ZN3per9at_e6a7b08C_e6a7b08f_e6a7b0Ev
// family 0x0e6a800 _ZN3per9at_e6a8008C_e6a8008f_e6a800Ev
// family 0x0e6b100 _ZN3per9at_e6b1008C_e6b1008f_e6b100Ev
// family 0x0e6b150 _ZN3per9at_e6b1508C_e6b1508f_e6b150Ev
// family 0x0e6b1a0 _ZN3per9at_e6b1a08C_e6b1a08f_e6b1a0Ev
// family 0x0e6b1e0 _ZN3per9at_e6b1e08C_e6b1e08f_e6b1e0Ev
// family 0x0e6b420 _ZN3per9at_e6b4208C_e6b4208f_e6b420Ev
// family 0x0e6b470 _ZN3per9at_e6b4708C_e6b4708f_e6b470Ef
// family 0x0e6bda0 _ZN3per9at_e6bda08C_e6bda08f_e6bda0EPNS0_10C_e6bda0_1E
// family 0x0e6beb0 _ZN3per9at_e6beb08C_e6beb08f_e6beb0EPvPNS0_10C_e6beb0_6Ej
// family 0x0e6c230 _ZN3per9at_e6c2308C_e6c2308f_e6c230Ev
// family 0x0e6cfa0 _ZN3per9at_e6cfa08C_e6cfa08f_e6cfa0Ev
// family 0x0e6cfd0 _ZN3per9at_e6cfd08f_e6cfd0EPNS0_10C_e6cfd0_1E
// family 0x0e6d080 _ZN3per9at_e6d0808C_e6d0808f_e6d080Ev
// family 0x0e6d370 _ZN3per9at_e6d3708C_e6d3708f_e6d370Ef
// family 0x0e6d6a0 _ZN3per9at_e6d6a08C_e6d6a08f_e6d6a0Ef
// family 0x0e6d6f0 _ZN3per9at_e6d6f08C_e6d6f08f_e6d6f0Ev
// family 0x0e6dc50 _ZN3per9at_e6dc508C_e6dc508f_e6dc50Ev
// family 0x0e6e850 _ZN3per9at_e6e8508C_e6e8508f_e6e850Ev
// family 0x0e6e8d0 _ZN3per9at_e6e8d08C_e6e8d08f_e6e8d0Ev
// family 0x0e6ee60 _ZN3per9at_e6ee608f_e6ee60EPNS0_10C_e6ee60_1E
// family 0x0e6eed0 _ZN3per9at_e6eed08C_e6eed08f_e6eed0Ev
// family 0x0e6ef30 _ZN3per9at_e6ef308C_e6ef308f_e6ef30Ev
// family 0x0e6f2e0 _ZN3per9at_e6f2e08C_e6f2e08f_e6f2e0Ev
// family 0x0e6f320 _ZN3per9at_e6f3208C_e6f3208f_e6f320Ev
// family 0x0e6f4c0 _ZN3per9at_e6f4c08C_e6f4c08f_e6f4c0Ev
// family 0x0e6f740 _ZN3per9at_e6f7408C_e6f7408f_e6f740Ev
// family 0x0e6f7c0 _ZN3per9at_e6f7c08C_e6f7c08f_e6f7c0Ev
// family 0x0e6f850 _ZN3per9at_e6f8508f_e6f850EPNS0_10C_e6f850_1E
// family 0x0e6f8e0 _ZN3per9at_e6f8e08f_e6f8e0EPNS0_10C_e6f8e0_1E
// family 0x0e6f9d0 _ZN3per9at_e6f9d08C_e6f9d08f_e6f9d0Ej
// family 0x0e6fa50 _ZN3per9at_e6fa508f_e6fa50EPNS0_10C_e6fa50_2EPNS0_10C_e6fa50_3E
// family 0x0e6fae0 _ZN3per9at_e6fae08C_e6fae08f_e6fae0Ev
// family 0x0e6fb50 _ZN3per9at_e6fb508C_e6fb508f_e6fb50EmPNS0_10C_e6fb50_2EPNS0_10C_e6fb50_3E
// family 0x0e6fc20 _ZN3per9at_e6fc208C_e6fc208f_e6fc20EPNS0_10C_e6fc20_2EPNS0_10C_e6fc20_3E
