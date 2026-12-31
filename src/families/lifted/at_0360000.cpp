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
struct IMPORT Vector2f { static char ConstantOne; };
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_3685f0 {
struct C_3685f0;
struct C_3685f0_1;
struct C_3685f0_2;
struct C_3685f0_3;
struct C_3685f0_4;
struct C_3685f0_5;
struct C_3685f0 {
    C_3685f0_4* sub_0022780(unsigned long);
    void sub_03636a0(void*, void*, unsigned);
    unsigned long f_3685f0(void* x1, void* x2, unsigned p3);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0x1300];
    C_3685f0_2* m1410;
    char _1418[0x78];
    unsigned char m1490;
    char _1491[0xaf];
    unsigned m1540;
    unsigned char m1544;
    char _1545[0x3];
    unsigned m1548;
    unsigned char m154c;
    char _154d[0x2b];
    C_3685f0_5* m1578;
};
struct C_3685f0_1 {
    void sub_0368700(void*);
    C_3685f0_3* m0;
    Owner* m8;
};
struct C_3685f0_2 {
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
    virtual unsigned v23();
};
struct C_3685f0_3 {
    void sub_0c88080();
};
struct C_3685f0_4 {
    void* m0;
};
struct C_3685f0_5 {
    char _0[0xb4];
    unsigned mb4;
};
unsigned long C_3685f0::f_3685f0(void* x1, void* x2, unsigned p3) {
    C_3685f0_1 fr0;
    sub_03636a0(x1, x2, p3 & 1);
    m1490 = 3;
    if (m1544 != 0) {
        unsigned long x9_4 = m1578->mb4;
        m1548 = 0;
        m1540 = (unsigned)x9_4;
        m154c = 0;
        m1544 = 0;
    }
    C_3685f0_2* x0_1 = m1410;
    if (x0_1->v23() >> 0 & 1 && m108 != m100) {
        unsigned long x20_1 = 0;
        do {
            fr0.sub_0368700(sub_0022780(x20_1)->m0);
            C_3685f0_3* x0_7 = fr0.m0;
            if (x0_7) {
                x0_7->sub_0c88080();
            }
            Owner* x21_1 = fr0.m8;
            if (x21_1) {
                x21_1->__release_shared();
            }
            x20_1 = x20_1 + 1;
        } while (x20_1 < (unsigned long)((long)(m108 - m100) >> 3));
    }
    return 1;
}
}

namespace at_369670 {
struct C_369670;
struct C_369670_1;
struct C_369670_2;
struct C_369670_3;
struct C_369670_4;
struct C_369670 {
    void sub_036d450(unsigned, float);
    void sub_036d690(float);
    void f_369670();
    char _0[0x13d0];
    C_369670_1* m13d0;
    char _13d8[0x18];
    C_369670_2* m13f0;
    char _13f8[0x8];
    C_369670_3* m1400;
    char _1408[0x6c];
    unsigned m1474;
    float m1478;
    char _147c[0x54];
    unsigned m14d0;
};
struct C_369670_1 {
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
    virtual C_369670_4* v33();
};
struct C_369670_2 {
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
struct C_369670_3 {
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
struct C_369670_4 {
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
    virtual void v23(unsigned);
};
void C_369670::f_369670() {
    m13f0->v21(0);
    m1400->v21(0);
    m1474 = 0;
    m1478 = 0.1f;
    sub_036d450(0, 0.10000000149011612f);
    m13d0->v33()->v23(1);
    m14d0 = 0;
    sub_036d690(0.0f);
}
}

namespace at_369840 {
struct C_369840;
struct C_369840_1;
struct C_369840_2;
struct C_369840_3;
struct C_369840_4;
struct C_369840 {
    void sub_036d690(float);
    void f_369840();
    char _0[0x13d0];
    C_369840_3* m13d0;
    char _13d8[0x18];
    C_369840_1* m13f0;
    char _13f8[0x8];
    C_369840_2* m1400;
    char _1408[0xb8];
    void* m14c0;
    void* m14c8;
};
struct C_369840_1 {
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
struct C_369840_2 {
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
struct C_369840_3 {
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
    virtual C_369840_4* v33();
};
struct C_369840_4 {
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
void C_369840::f_369840() {
    C_369840_1* x0_1 = m13f0;
    x0_1->v21(1);
    C_369840_2* x0_2 = m1400;
    x0_2->v21(1);
    C_369840_3* x0_3 = m13d0;
    x0_3->v33()->v23(0);
    m14c8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m14c0 = *(void**)&nn::util::Vector3f::ConstantZero;
    sub_036d690(1.0f);
}
}

namespace at_3698c0 {
struct C_3698c0;
struct C_3698c0_1;
struct C_3698c0_2;
struct C_3698c0_3;
struct C_3698c0_4;
struct C_3698c0 {
    void sub_036d450(unsigned, float);
    void f_3698c0(unsigned char p1);
    char _0[0x13d0];
    C_3698c0_2* m13d0;
    char _13d8[0x18];
    C_3698c0_3* m13f0;
    char _13f8[0x7c];
    unsigned m1474;
    float m1478;
    char _147c[0x8];
    unsigned m1484;
    unsigned m1488;
    char _148c[0x4];
    unsigned char m1490;
    char _1491[0xc7];
    unsigned m1558;
    unsigned char m155c;
    char _155d[0x1b];
    C_3698c0_1* m1578;
};
struct C_3698c0_1 {
    char _0[0x4];
    float m4;
    unsigned m8;
};
struct C_3698c0_2 {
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
    virtual C_3698c0_4* v33();
};
struct C_3698c0_3 {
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
struct C_3698c0_4 {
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
    virtual void v23(unsigned);
};
void C_3698c0::f_3698c0(unsigned char p1) {
    C_3698c0_1* x8_1 = m1578;
    float s0_1 = x8_1->m4;
    m1484 = (unsigned)(int)s0_1;
    m1488 = x8_1->m8;
    m13f0->v21(1, s0_1);
    if (m1490 != 1) {
        float s0_2 = *(float*)((char*)m1578 + (unsigned long)(p1 == 12 ? 148 : 128));
        m1474 = 0;
        m1478 = 0.1f;
        sub_036d450(1, s0_2);
    }
    m1558 = 0;
    m155c = 1;
    m13d0->v33()->v23(0);
}
}

namespace at_369d20 {
struct C_369d20;
struct C_369d20_1;
struct C_369d20_2;
struct C_369d20_3;
struct C_369d20_4;
struct C_369d20 {
    void sub_036d450(unsigned, float);
    void f_369d20();
    char _0[0x13d0];
    C_369d20_2* m13d0;
    char _13d8[0x18];
    C_369d20_3* m13f0;
    char _13f8[0x7c];
    unsigned m1474;
    float m1478;
    char _147c[0x8];
    unsigned m1484;
    unsigned m1488;
    char _148c[0x4];
    unsigned char m1490;
    char _1491[0xe7];
    C_369d20_1* m1578;
};
struct C_369d20_1 {
    char _0[0x4];
    float m4;
    unsigned m8;
    char _c[0x74];
    float m80;
};
struct C_369d20_2 {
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
    virtual C_369d20_4* v33();
};
struct C_369d20_3 {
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
struct C_369d20_4 {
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
    virtual void v23(unsigned);
};
void C_369d20::f_369d20() {
    C_369d20_1* x8_1 = m1578;
    float s0_1 = x8_1->m4;
    m1484 = (unsigned)(int)s0_1;
    m1488 = x8_1->m8;
    m13f0->v21(1, s0_1);
    if (m1490 != 1) {
        float s0_2 = m1578->m80;
        m1474 = 0;
        m1478 = 0.1f;
        sub_036d450(1, s0_2);
    }
    m13d0->v33()->v23(0);
}
}

namespace at_36a1c0 {
struct C_36a1c0;
struct C_36a1c0_1;
struct C_36a1c0_2;
struct C_36a1c0_3;
struct C_36a1c0_4;
struct C_36a1c0_5;
struct C_36a1c0_6;
struct C_36a1c0 {
    void sub_036d450(unsigned, float);
    void f_36a1c0();
    char _0[0x13f0];
    C_36a1c0_5* m13f0;
    char _13f8[0x8];
    C_36a1c0_6* m1400;
    char _1408[0x18];
    C_36a1c0_3* m1420;
    char _1428[0x4c];
    unsigned m1474;
    float m1478;
};
struct C_36a1c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_36a1c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_36a1c0_3 {
    char _0[0x58];
    C_36a1c0_4* m58;
};
struct C_36a1c0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_36a1c0_5 {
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
struct C_36a1c0_6 {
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
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_36a1c0::f_36a1c0() {
    C_36a1c0_1 fr10;
    C_36a1c0_2 fr0;
    m13f0->v21(0);
    m1400->v21(0);
    m1474 = 0;
    m1478 = 0.1f;
    sub_036d450(2, 0.10000000149011612f);
    C_36a1c0_3* x19_2 = m1420;
    fr0.m0 = &data_16dc7a6;
    fr0.m8 = 8;
    C_36a1c0_4* x0_4 = x19_2->m58;
    if (x0_4) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_4->sub_10d4ee0(&fr10, &fr0);
        C_36a1c0_4* x0_5 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_5->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_36c650 {
struct C_36c650;
struct C_36c650_1;
struct C_36c650 {
    Two f_36c650(void* x1, void* x2);
    C_36c650_1* m0;
    Owner* m8;
};
struct C_36c650_1 {
    Two sub_0363350(void*, void*);
};
Two C_36c650::f_36c650(void* x1, void* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_36c650_1* x0_3;
    Two x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        new ((void*)&x20_2) Two(x0_3->sub_0363350(x1, x2));
        cw.on = false;
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_36c880 {
struct C_36c880;
struct C_36c880_1;
struct C_36c880_2;
struct C_36c880_3;
struct C_36c880 {
    void f_36c880(C_36c880_3* x1, void* x2, void* x3);
    char _0[0x8];
    C_36c880_1* m8;
    Owner* m10;
};
struct C_36c880_1 {
    void sub_0363170(void*, void*, void*);
};
struct C_36c880_2 {
    unsigned short m0;
    char _2[0x2];
};
struct C_36c880_3 {
    unsigned short m0;
};
void C_36c880::f_36c880(C_36c880_3* x1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x0_2;
    C_36c880_1* x0_3;
    unsigned short frc_; C_36c880_2& frc = *(C_36c880_2*)&frc_;
    frc.m0 = x1->m0;
    x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    if (x0_3) {
        {
        auto c4_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->sub_0363170(&frc, x2, x3);
        c4.on = false;
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_36caa0 {
struct C_36caa0;
struct C_36caa0_1;
struct C_36caa0 {
    bool f_36caa0(void* x1);
    char _0[0x8];
    C_36caa0_1* m8;
    Owner* m10;
};
struct C_36caa0_1 {
    bool sub_0362fd0(void*);
};
bool C_36caa0::f_36caa0(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_36caa0_1* x0_3;
    bool x0_4;
    bool x20_2;
    x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->sub_0362fd0(x1);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_36d5e0 {
struct C_36d5e0;
struct C_36d5e0_1;
struct C_36d5e0_2;
struct C_36d5e0_4;
struct C_36d5e0_3;
struct C_36d5e0 {
    unsigned f_36d5e0() noexcept;
    char _0[0x80];
    C_36d5e0_3* m80;
    char _88[0x1388];
    C_36d5e0_2* m1410;
    char _1418[0x64];
    unsigned m147c;
    char _1480[0xf8];
    C_36d5e0_1* m1578;
};
struct C_36d5e0_1 {
    char _0[0xc];
    float mc;
    float m10;
};
struct C_36d5e0_2 {
    unsigned sub_00ef8d0(void*, unsigned, unsigned long, V4) noexcept;
};
struct C_36d5e0_4 {
};
struct C_36d5e0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_36d5e0_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
unsigned C_36d5e0::f_36d5e0() noexcept {
    void* x1_1;
    C_36d5e0_1* x8_1 = m1578;
    float s8_1 = x8_1->m10;
    C_36d5e0_2* x19_1 = m1410;
    C_36d5e0_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
            x8_1 = m1578;
        }
        x1_1 = &x21_1->mb0;
    } else {
        x1_1 = &data_1cc6e10;
    }
    return (x19_1->sub_00ef8d0(x1_1, m147c, (long)(s8_1 * 2147483648.0f / 180.0f) & 0xffffffff, vOne(x8_1->mc)) & 255) == 1;
}
}

namespace at_36f6b0 {
struct C_36f6b0 {
    void sub_036f7b0(void*);
    void f_36f6b0(void* x1);
    void* m0;
    char _8[0x9a];
    unsigned short ma2;
    unsigned short ma4;
    char _a6[0xf4a];
    void* mff0;
    void* mff8;
    void* m1000;
    void* m1008;
    void* m1010;
    void* m1018;
    void* m1020;
    void* m1028;
    void* m1030;
    void* m1038;
    void* m1040;
    void* m1048;
    void* m1050;
    unsigned m1058;
    unsigned char m105c;
    char _105d[0x23];
    void* m1080;
    char _1088[0x8];
    void* m1090;
    char _1098[0x60];
    void* m10f8;
    unsigned char m1100;
    char _1101[0x7];
    void* m1108;
    void* m1110;
    char _1118[0x8];
    unsigned char m1120;
    char _1121[0x7];
    void* m1128;
    void* m1130;
    void* m1138;
    void* m1140;
    void* m1148;
    unsigned m1150;
    unsigned short m1154;
};
extern char data_1b53ce8;
extern char data_1b7ca30;
extern char data_1b7cb90;
void C_36f6b0::f_36f6b0(void* x1) {
    sub_036f7b0(x1);
    unsigned x9_1 = ma2;
    m0 = &data_1b7ca30;
    unsigned x8_3 = ma4;
    ma2 = x9_1 | 16;
    ma4 = x8_3 | 259;
    m1058 = 0;
    m105c = 0;
    m1048 = nullptr;
    m1040 = nullptr;
    m1038 = nullptr;
    m1030 = nullptr;
    m1028 = nullptr;
    m1020 = nullptr;
    m1018 = nullptr;
    m1010 = nullptr;
    m1008 = nullptr;
    m1000 = nullptr;
    mff8 = nullptr;
    mff0 = nullptr;
    *(unsigned short*)((char*)this + 4189) = 65535;
    m1050 = &data_1b7cb90;
    m10f8 = &data_1b53ce8;
    m1080 = nullptr;
    m1090 = nullptr;
    m1100 = 0;
    m1110 = nullptr;
    m1108 = nullptr;
    m1120 = 2;
    m1140 = nullptr;
    m1138 = nullptr;
    m1130 = nullptr;
    m1128 = nullptr;
    m1148 = *(void**)&nn::util::Vector2f::ConstantOne;
    m1150 = 0;
    m1154 = 0;
}
}

}
// family 0x03685f0 _ZN3per9at_3685f08C_3685f08f_3685f0EPvS2_j
// family 0x0369670 _ZN3per9at_3696708C_3696708f_369670Ev
// family 0x0369840 _ZN3per9at_3698408C_3698408f_369840Ev
// family 0x03698c0 _ZN3per9at_3698c08C_3698c08f_3698c0Eh
// family 0x0369d20 _ZN3per9at_369d208C_369d208f_369d20Ev
// family 0x036a1c0 _ZN3per9at_36a1c08C_36a1c08f_36a1c0Ev
// family 0x036c650 _ZN3per9at_36c6508C_36c6508f_36c650EPvS2_
// family 0x036c880 _ZN3per9at_36c8808C_36c8808f_36c880EPNS0_10C_36c880_3EPvS4_
// family 0x036caa0 _ZN3per9at_36caa08C_36caa08f_36caa0EPv
// family 0x036d5e0 _ZN3per9at_36d5e08C_36d5e08f_36d5e0Ev
// family 0x036f6b0 _ZN3per9at_36f6b08C_36f6b08f_36f6b0EPv
