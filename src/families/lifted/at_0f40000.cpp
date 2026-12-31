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

namespace per {
namespace at_f408d0 {
struct C_f408d0;
struct C_f408d0_1;
struct C_f408d0 {
    void f_f408d0();
    char _0[0x2a8];
    C_f408d0_1* m2a8;
};
struct C_f408d0_1 {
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
    char _8[0x1c];
    unsigned char m24;
};
void C_f408d0::f_f408d0() {
    C_f408d0_1* x0_1 = m2a8;
    if (x0_1->m24 != 0) {
        x0_1->v29();
        return;
    }
}
}

namespace at_f408f0 {
struct C_f408f0_1;
struct C_f408f0;
struct C_f408f0_2;
struct C_f408f0_3;
struct C_f408f0_1 {
    void sub_0f406c0(unsigned);
};
struct C_f408f0 {
    void f_f408f0();
    char _0[0x90];
    C_f408f0_1 m90;
    char _91[0x1ff];
    C_f408f0_2* m290;
    char _298[0x10];
    C_f408f0_3* m2a8;
};
struct C_f408f0_2 {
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
struct C_f408f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f408f0::f_f408f0() {
    m290->v4(1);
    m2a8->v4(0);
    m290->v24(1.0f);
    m90.sub_0f406c0(0);
}
}

namespace at_f41080 {
struct C_f41080;
struct C_f41080_1;
struct C_f41080_2;
struct C_f41080 {
    void f_f41080();
    char _0[0x290];
    C_f41080_1* m290;
    char _298[0x10];
    C_f41080_2* m2a8;
};
struct C_f41080_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f41080_2 {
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
void C_f41080::f_f41080() {
    m290->v4(0);
    m2a8->v4(1);
    m2a8->v24(1.0f);
}
}

namespace at_f41720 {
struct C_f41720;
struct C_f41720_1;
struct C_f41720_2;
struct C_f41720_3;
struct C_f41720_4;
struct C_f41720 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f41720_2* v9();
    void f_f41720();
    char _8[0x98];
    C_f41720_3* ma0;
    char _a8[0x10];
    C_f41720_4* mb8;
};
struct C_f41720_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f41720_2 {
    char _0[0x18];
    C_f41720_1* m18;
};
struct C_f41720_3 {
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
struct C_f41720_4 {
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
void C_f41720::f_f41720() {
    ma0->v28();
    mb8->v28();
    ma0->v4(0);
    mb8->v4(0);
    C_f41720_1* x8_11 = v9()->m18;
    x8_11->m58 = x8_11->m58 & 254;
}
}

namespace at_f42690 {
struct C_f42690 {
    void sub_0f43050();
    void f_f42690(unsigned char p1);
};
void C_f42690::f_f42690(unsigned char p1) {
    if ((p1 == 3 || p1 == 4)) {
        sub_0f43050();
        return;
    }
}
}

namespace at_f426b0 {
struct C_f426b0_2;
struct C_f426b0;
struct C_f426b0_1;
struct C_f426b0_2 {
    void sub_0ea9850(unsigned);
};
struct C_f426b0 {
    void f_f426b0();
    char _0[0x90];
    C_f426b0_2 m90;
    char _91[0x1d7];
    C_f426b0_1* m268;
};
struct C_f426b0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f426b0::f_f426b0() {
    C_f426b0_1* x0_1 = m268;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0ea9850(1);
        return;
    }
}
}

namespace at_f42b20 {
struct C_f42b20_2;
struct C_f42b20;
struct C_f42b20_1;
struct C_f42b20_2 {
    void sub_0ea9850(unsigned);
};
struct C_f42b20 {
    void f_f42b20();
    char _0[0x90];
    C_f42b20_2 m90;
    char _91[0x207];
    C_f42b20_1* m298;
    char _2a0[0x49];
    unsigned char m2e9;
};
struct C_f42b20_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f42b20::f_f42b20() {
    if (m2e9 != 0) {
        return;
    }
    C_f42b20_1* x0_1 = m298;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0ea9850(3);
        return;
    }
}
}

namespace at_f42b90 {
struct C_f42b90_2;
struct C_f42b90;
struct C_f42b90_1;
struct C_f42b90_2 {
    void sub_0ea9850(unsigned);
};
struct C_f42b90 {
    void f_f42b90();
    char _0[0x90];
    C_f42b90_2 m90;
    char _91[0x21f];
    C_f42b90_1* m2b0;
};
struct C_f42b90_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f42b90::f_f42b90() {
    C_f42b90_1* x0_1 = m2b0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0ea9850(4);
        return;
    }
}
}

namespace at_f42c60 {
struct C_f42c60_3;
struct C_f42c60;
struct C_f42c60_1;
struct C_f42c60_2;
struct C_f42c60_3 {
    void sub_0ea9850(unsigned);
};
struct C_f42c60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f42c60_2* v9();
    void f_f42c60();
    char _8[0x88];
    C_f42c60_3 m90;
    char _91[0x258];
    unsigned char m2e9;
};
struct C_f42c60_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f42c60_2 {
    char _0[0x18];
    C_f42c60_1* m18;
};
void C_f42c60::f_f42c60() {
    unsigned x20_1 = m2e9;
    C_f42c60_1* x8_3 = v9()->m18;
    unsigned x9_1 = x8_3->m58;
    if (x20_1 == 0) {
        x8_3->m58 = x9_1 & 254;
        return;
    }
    x8_3->m58 = x9_1 | 1;
    m90.sub_0ea9850(5);
}
}

namespace at_f42e10 {
struct C_f42e10;
struct C_f42e10_1;
struct C_f42e10_2;
struct C_f42e10_3;
struct C_f42e10_4;
struct C_f42e10_5;
struct C_f42e10_6;
struct C_f42e10 {
    void f_f42e10();
    char _0[0x268];
    C_f42e10_1* m268;
    char _270[0x10];
    C_f42e10_2* m280;
    char _288[0x10];
    C_f42e10_3* m298;
    char _2a0[0x10];
    C_f42e10_4* m2b0;
    char _2b8[0x10];
    C_f42e10_5* m2c8;
    char _2d0[0x10];
    C_f42e10_6* m2e0;
};
struct C_f42e10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
};
struct C_f42e10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f42e10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f42e10_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f42e10_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f42e10_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f42e10::f_f42e10() {
    m268->v4(0);
    m2b0->v4(0);
    m280->v4(0);
    m298->v4(0);
    m2c8->v4(0);
    m2e0->v4(0);
    m268->v4(1);
    C_f42e10_1* x19_2 = m268;
    x19_2->m20 = (float)(x19_2->sub_114c910() & 65535);
}
}

namespace at_f43110 {
struct C_f43110;
struct C_f43110_1;
struct C_f43110_2;
struct C_f43110_3;
struct C_f43110_4;
struct C_f43110_5;
struct C_f43110_6;
struct C_f43110 {
    void f_f43110();
    char _0[0x268];
    C_f43110_1* m268;
    char _270[0x10];
    C_f43110_2* m280;
    char _288[0x10];
    C_f43110_3* m298;
    char _2a0[0x10];
    C_f43110_4* m2b0;
    char _2b8[0x10];
    C_f43110_5* m2c8;
    char _2d0[0x10];
    C_f43110_6* m2e0;
};
struct C_f43110_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f43110_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f43110_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f43110_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f43110_5 {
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
struct C_f43110_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f43110::f_f43110() {
    m268->v4(0);
    m2b0->v4(0);
    m280->v4(0);
    m298->v4(0);
    m2c8->v4(0);
    m2e0->v4(0);
    m2c8->v4(1);
    m2c8->v29();
}
}

namespace at_f431d0 {
struct C_f431d0;
struct C_f431d0_1;
struct C_f431d0_2;
struct C_f431d0_3;
struct C_f431d0_4;
struct C_f431d0_5;
struct C_f431d0_6;
struct C_f431d0_7;
struct C_f431d0_8;
struct C_f431d0_9;
struct C_f431d0_10;
struct C_f431d0_11;
struct C_f431d0_12;
struct C_f431d0_13;
struct C_f431d0_14;
struct C_f431d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f431d0_8* v9();
    void f_f431d0();
    char _8[0x260];
    C_f431d0_3* m268;
    char _270[0x10];
    C_f431d0_5* m280;
    char _288[0x10];
    C_f431d0_6* m298;
    char _2a0[0x10];
    C_f431d0_4* m2b0;
    char _2b8[0x10];
    C_f431d0_1* m2c8;
    char _2d0[0x10];
    C_f431d0_7* m2e0;
};
struct TC_f431d0_1 {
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
struct C_f431d0_1 {
    unsigned sub_114c910();
    C_f431d0_9* m0;
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f431d0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f431d0_3 {
    C_f431d0_10* m0;
};
struct C_f431d0_4 {
    C_f431d0_11* m0;
};
struct C_f431d0_5 {
    C_f431d0_12* m0;
};
struct C_f431d0_6 {
    C_f431d0_13* m0;
};
struct C_f431d0_7 {
    C_f431d0_14* m0;
};
struct C_f431d0_8 {
    char _0[0x18];
    C_f431d0_2* m18;
};
struct C_f431d0_9 {
    char _0[0x20];
    void* m20;
};
struct C_f431d0_10 {
    char _0[0x20];
    void* m20;
};
struct C_f431d0_11 {
    char _0[0x20];
    void* m20;
};
struct C_f431d0_12 {
    char _0[0x20];
    void* m20;
};
struct C_f431d0_13 {
    char _0[0x20];
    void* m20;
};
struct C_f431d0_14 {
    char _0[0x20];
    void* m20;
};
void C_f431d0::f_f431d0() {
    C_f431d0_1* x0_1 = m2c8;
    if (x0_1->m24 == 0 || x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        C_f431d0_2* x8_4 = v9()->m18;
        unsigned x9_1 = x8_4->m58;
        x8_4->m58 = x9_1 | 1;
        C_f431d0_3* x0_4 = m268;
        void* x8_6 = x0_4->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_4, 0);
        C_f431d0_4* x0_5 = m2b0;
        void* x8_8 = x0_5->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_5, 0);
        C_f431d0_5* x0_6 = m280;
        void* x8_10 = x0_6->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_6, 0);
        C_f431d0_6* x0_7 = m298;
        void* x8_12 = x0_7->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_12)((unsigned long)x0_7, 0);
        C_f431d0_1* x0_8 = m2c8;
        void* x8_14 = x0_8->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_14)((unsigned long)x0_8, 0);
        C_f431d0_7* x0_9 = m2e0;
        void* x8_16 = x0_9->m0->m20;
        ((void (*)(unsigned long, unsigned))x8_16)((unsigned long)x0_9, 0);
        C_f431d0_1* x0_10 = m2c8;
        void* x8_18 = x0_10->m0->m20;
        ((float (*)(unsigned long, unsigned))x8_18)((unsigned long)x0_10, 1);
        ((TC_f431d0_1*)m2c8)->v24(1.0f);
        return;
    }
}
}

namespace at_f433b0 {
struct C_f433b0 {
    void f_f433b0();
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
    unsigned m70;
    char _74[0x4];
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
    char _d8[0xf0];
    void* m1c8;
    unsigned char m1d0;
    char _1d1[0x7];
    void* m1d8;
    void* m1e0;
    void* m1e8;
    void* m1f0;
    void* m1f8;
    void* m200;
    void* m208;
    void* m210;
    void* m218;
    void* m220;
    void* m228;
    void* m230;
    void* m238;
    void* m240;
    unsigned m248;
};
extern char data_1b55ee0;
extern char data_1c2d508;
extern char data_1c2d580;
void C_f433b0::f_f433b0() {
    m0 = &data_1c2d508;
    m8 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m30 = nullptr;
    m38 = nullptr;
    m40 = nullptr;
    m48 = nullptr;
    m50 = nullptr;
    m58 = nullptr;
    m60 = nullptr;
    m68 = nullptr;
    m70 = 65537;
    m78 = nullptr;
    m80 = nullptr;
    m88 = nullptr;
    m98 = 0;
    m9c = 65280;
    m9e = 255;
    m90 = &data_1c2d580;
    mc0 = nullptr;
    md0 = nullptr;
    m1c8 = &data_1b55ee0;
    m1d0 = 0;
    m1d8 = nullptr;
    m1e0 = nullptr;
    m1e8 = nullptr;
    m1f0 = nullptr;
    m1f8 = nullptr;
    m200 = nullptr;
    m208 = nullptr;
    m210 = nullptr;
    m218 = nullptr;
    m220 = nullptr;
    m228 = nullptr;
    m230 = nullptr;
    m238 = nullptr;
    m240 = nullptr;
    m248 = 5;
}
}

namespace at_f43b50 {
struct C_f43b50_2;
struct C_f43b50;
struct C_f43b50_1;
struct C_f43b50_2 {
    void sub_0f43980(unsigned);
};
struct C_f43b50 {
    void f_f43b50();
    char _0[0x90];
    C_f43b50_2 m90;
    char _91[0x17f];
    C_f43b50_1* m210;
};
struct C_f43b50_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f43b50::f_f43b50() {
    C_f43b50_1* x0_1 = m210;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f43980(2);
        return;
    }
}
}

namespace at_f43bc0 {
struct C_f43bc0_2;
struct C_f43bc0;
struct C_f43bc0_1;
struct C_f43bc0_2 {
    void sub_0f43980(unsigned);
};
struct C_f43bc0 {
    void f_f43bc0();
    char _0[0x90];
    C_f43bc0_2 m90;
    char _91[0x197];
    C_f43bc0_1* m228;
};
struct C_f43bc0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f43bc0::f_f43bc0() {
    C_f43bc0_1* x0_1 = m228;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f43980(3);
        return;
    }
}
}

namespace at_f43c30 {
struct C_f43c30_2;
struct C_f43c30;
struct C_f43c30_1;
struct C_f43c30_2 {
    void sub_0f43980(unsigned);
};
struct C_f43c30 {
    void f_f43c30();
    char _0[0x90];
    C_f43c30_2 m90;
    char _91[0x1af];
    C_f43c30_1* m240;
};
struct C_f43c30_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f43c30::f_f43c30() {
    C_f43c30_1* x0_1 = m240;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f43980(1);
        return;
    }
}
}

namespace at_f43c90 {
struct C_f43c90;
struct C_f43c90_1;
struct C_f43c90_2;
struct C_f43c90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f43c90_2* v9();
    void f_f43c90();
};
struct C_f43c90_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f43c90_2 {
    char _0[0x18];
    C_f43c90_1* m18;
};
void C_f43c90::f_f43c90() {
    C_f43c90_1* x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 & 254;
}
}

namespace at_f43cc0 {
struct C_f43cc0_3;
struct C_f43cc0;
struct C_f43cc0_1;
struct C_f43cc0_2;
struct C_f43cc0_3 {
    void sub_0f43980(unsigned);
};
struct C_f43cc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f43cc0_2* v9();
    void f_f43cc0();
    char _8[0x88];
    C_f43cc0_3 m90;
    char _91[0x1b7];
    unsigned m248;
};
struct C_f43cc0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f43cc0_2 {
    char _0[0x18];
    C_f43cc0_1* m18;
};
void C_f43cc0::f_f43cc0() {
    unsigned x8_1 = m248;
    if (x8_1 != 3) {
        if (x8_1 == 2) {
            m90.sub_0f43980(2);
            return;
        }
        return;
    }
    C_f43cc0_1* x8_4 = v9()->m18;
    x8_4->m58 = x8_4->m58 | 1;
    m90.sub_0f43980(0);
}
}

namespace at_f43e80 {
struct C_f43e80_11;
struct C_f43e80;
struct C_f43e80_1;
struct C_f43e80_2;
struct C_f43e80_3;
struct C_f43e80_4;
struct C_f43e80_5;
struct C_f43e80_6;
struct C_f43e80_7;
struct C_f43e80_8;
struct C_f43e80_9;
struct C_f43e80_10;
struct C_f43e80_11 {
    void sub_0ea6190() noexcept;
};
struct C_f43e80 {
    void sub_0e5ada0() noexcept;
    void f_f43e80() noexcept;
    void* m0;
    char _8[0x90];
    C_f43e80_10* m98;
    char _a0[0x10];
    C_f43e80_9* mb0;
    char _b8[0x10];
    C_f43e80_8* mc8;
    char _d0[0x10];
    C_f43e80_7* me0;
    C_f43e80_1* me8;
    char _f0[0x8];
    C_f43e80_6* mf8;
    C_f43e80_2* m100;
    char _108[0x8];
    C_f43e80_5* m110;
    char _118[0x8];
    C_f43e80_11 m120;
    char _121[0x137];
    C_f43e80_4* m258;
    char _260[0x8];
    void* m268;
    C_f43e80_3* m270;
    void* m278;
};
struct C_f43e80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f43e80_2 {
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
struct C_f43e80_3 {
    void sub_0e88830() noexcept;
};
struct C_f43e80_4 {
    void sub_0e88830() noexcept;
};
struct C_f43e80_5 {
    void sub_0e88890() noexcept;
};
struct C_f43e80_6 {
    void sub_0e88890() noexcept;
};
struct C_f43e80_7 {
    void sub_0e88890() noexcept;
};
struct C_f43e80_8 {
    void sub_0e88890() noexcept;
};
struct C_f43e80_9 {
    void sub_0e88890() noexcept;
};
struct C_f43e80_10 {
    void sub_0e88890() noexcept;
};
extern char data_1c2d5b0;
void C_f43e80::f_f43e80() noexcept {
    C_f43e80_1* x0_3;
    C_f43e80_2* x0_4;
    C_f43e80_2* x0_5;
    C_f43e80_3* x20_1;
    C_f43e80_4* x20_2;
    C_f43e80_5* x20_3;
    C_f43e80_6* x20_4;
    C_f43e80_7* x20_5;
    C_f43e80_8* x20_6;
    C_f43e80_9* x20_7;
    C_f43e80_10* x20_8;
    C_f43e80_3* x20_9;
    m0 = &data_1c2d5b0;
    if (m278) {
        m268 = nullptr;
        x20_9 = m270;
        m270 = nullptr;
        if (x20_9) {
            ((Owner*)x20_9)->__release_shared();
        }
        x0_3 = me8;
        m278 = nullptr;
        auto cw_ = [&]() INLINE {
            m270->sub_0e88830();
            m258->sub_0e88830();
            m120.sub_0ea6190();
            m110->sub_0e88890();
            mf8->sub_0e88890();
            me0->sub_0e88890();
            mc8->sub_0e88890();
            mb0->sub_0e88890();
            m98->sub_0e88890();
            sub_0e5ada0();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_3->v4(0);
        cw.on = false;
        x0_4 = m100;
        cw.on = true;
        x0_4->v4(1);
        cw.on = false;
        x0_5 = m100;
        cw.on = true;
        x0_5->v24(1.0f);
        cw.on = false;
    }
    x20_1 = m270;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    x20_2 = m258;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    m120.sub_0ea6190();
    x20_3 = m110;
    if (x20_3) {
        ((Owner*)x20_3)->__release_shared();
    }
    x20_4 = mf8;
    if (x20_4) {
        ((Owner*)x20_4)->__release_shared();
    }
    x20_5 = me0;
    if (x20_5) {
        ((Owner*)x20_5)->__release_shared();
    }
    x20_6 = mc8;
    if (x20_6) {
        ((Owner*)x20_6)->__release_shared();
    }
    x20_7 = mb0;
    if (x20_7) {
        ((Owner*)x20_7)->__release_shared();
    }
    x20_8 = m98;
    if (x20_8) {
        ((Owner*)x20_8)->__release_shared();
    }
    sub_0e5ada0();
}
}

namespace at_f44d90 {
struct C_f44d90;
struct C_f44d90_1;
struct C_f44d90_2;
struct C_f44d90_3;
struct C_f44d90 {
    void f_f44d90();
    char _0[0xa0];
    C_f44d90_1* ma0;
    char _a8[0x10];
    C_f44d90_2* mb8;
    char _c0[0x10];
    C_f44d90_3* md0;
    char _d8[0x18];
    unsigned char mf0;
};
struct C_f44d90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f44d90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f44d90_3 {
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
void C_f44d90::f_f44d90() {
    if (mf0 != 0) {
        ma0->v4(0);
    }
    mb8->v4(0);
    md0->v4(1);
    md0->v24(1.0f);
}
}

namespace at_f451d0 {
struct C_f451d0;
struct C_f451d0_1;
struct C_f451d0_2;
struct C_f451d0 {
    void f_f451d0();
    char _0[0xd0];
    C_f451d0_1* md0;
    char _d8[0x10];
    C_f451d0_2* me8;
};
struct C_f451d0_1 {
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
struct C_f451d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f451d0::f_f451d0() {
    md0->v4(1);
    me8->v4(0);
    md0->v24(1.0f);
}
}

namespace at_f45450 {
struct C_f45450;
struct C_f45450_1;
struct C_f45450_2;
struct C_f45450_3;
struct C_f45450_4;
struct C_f45450_5;
struct C_f45450 {
    void f_f45450();
    char _0[0x90];
    void* m90;
    Owner* m98;
    C_f45450_3* ma0;
};
struct C_f45450_1 {
    void* m0;
    Owner* m8;
    C_f45450_3* m10;
};
struct C_f45450_2 {
    void* m0;
    unsigned long m8;
};
struct C_f45450_3 {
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
    virtual void v26(float);
};
struct C_f45450_4 {
    C_f45450_5* m0;
};
struct C_f45450_5 {
    char _0[0x90];
    unsigned long m90;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16ea8b1;
extern C_f45450_4 data_1cc1368;
void C_f45450::f_f45450() {
    C_f45450_1 fr18;
    C_f45450_2 fr8;
    fr8.m0 = &data_16ea8b1;
    fr8.m8 = 5;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = m98;
    m90 = x8_6;
    m98 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    unsigned long x8_12 = data_1cc1368.m0->m90;
    unsigned long x8_15 = (x8_12 & 0x5555555555555555ul) + (x8_12 >> 1 & 0x5555555555555555ul);
    unsigned long x8_18 = (x8_15 & 0x3333333333333333ul) + (x8_15 >> 2 & 0x3333333333333333ul);
    unsigned long x8_21 = (x8_18 & 0x707070707070707ul) + (x8_18 >> 4 & 0x707070707070707ul);
    unsigned long x8_24 = (x8_21 & 0xf000f000f000ful) + (x8_21 >> 8 & 0xf000f000f000ful);
    unsigned long x8_27 = (x8_24 & 0x1f0000001ful) + (x8_24 >> 16 & 0x1f0000001ful);
    ma0->v26((float)((unsigned)x8_27 + (unsigned)(x8_27 >> 32) & 3));
}
}

namespace at_f46720 {
struct C_f46720;
struct C_f46720_1;
struct C_f46720_2;
struct C_f46720_3;
struct C_f46720_4;
struct C_f46720 {
    void f_f46720();
    char _0[0xa0];
    C_f46720_1* ma0;
    char _a8[0x10];
    C_f46720_2* mb8;
    char _c0[0x10];
    C_f46720_3* md0;
    char _d8[0x10];
    C_f46720_4* me8;
};
struct C_f46720_1 {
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
struct C_f46720_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f46720_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f46720_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f46720::f_f46720() {
    ma0->v4(1);
    mb8->v4(0);
    md0->v4(0);
    me8->v4(0);
    ma0->v24(1.0f);
}
}

namespace at_f47910 {
struct C_f47910;
struct C_f47910_1;
struct C_f47910_2;
struct C_f47910_3;
struct C_f47910_4;
struct C_f47910_5;
struct C_f47910_6;
struct C_f47910_7;
struct C_f47910_8;
struct C_f47910_9;
struct C_f47910_10;
struct C_f47910 {
    void f_f47910();
    char _0[0xa0];
    C_f47910_1* ma0;
    char _a8[0x10];
    C_f47910_2* mb8;
    char _c0[0x10];
    C_f47910_3* md0;
    char _d8[0x10];
    C_f47910_4* me8;
    char _f0[0x10];
    C_f47910_5* m100;
};
struct TC_f47910_1 {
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
struct C_f47910_1 {
    C_f47910_6* m0;
};
struct C_f47910_2 {
    C_f47910_7* m0;
};
struct C_f47910_3 {
    C_f47910_8* m0;
};
struct C_f47910_4 {
    C_f47910_9* m0;
};
struct C_f47910_5 {
    C_f47910_10* m0;
};
struct C_f47910_6 {
    char _0[0x20];
    void* m20;
};
struct C_f47910_7 {
    char _0[0x20];
    void* m20;
};
struct C_f47910_8 {
    char _0[0x20];
    void* m20;
};
struct C_f47910_9 {
    char _0[0x20];
    void* m20;
};
struct C_f47910_10 {
    char _0[0x20];
    void* m20;
};
void C_f47910::f_f47910() {
    C_f47910_1* x0_1 = ma0;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f47910_2* x0_2 = mb8;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f47910_3* x0_3 = md0;
    void* x8_6 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 0);
    C_f47910_4* x0_4 = me8;
    void* x8_8 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_4, 0);
    C_f47910_5* x0_5 = m100;
    void* x8_10 = x0_5->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_5, 0);
    C_f47910_1* x0_6 = ma0;
    void* x8_12 = x0_6->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_12)((unsigned long)x0_6, 1);
    ((TC_f47910_1*)ma0)->v24(1.0f);
}
}

namespace at_f48090 {
struct C_f48090_4;
struct C_f48090_5;
struct C_f48090_6;
struct C_f48090_7;
struct C_f48090_8;
struct C_f48090_9;
struct C_f48090_10;
struct C_f48090_17;
struct C_f48090;
struct C_f48090_1;
struct C_f48090_2;
struct C_f48090_3;
struct C_f48090_11;
struct C_f48090_12;
struct C_f48090_13;
struct C_f48090_14;
struct C_f48090_15;
struct C_f48090_16;
struct C_f48090_18;
struct C_f48090_4 {
    void sub_0f48e90();
};
struct C_f48090_5 {
    void sub_0f48e90();
};
struct C_f48090_6 {
    void sub_0f48e90();
};
struct C_f48090_7 {
    void sub_0f48e90();
};
struct C_f48090_8 {
    void sub_0f48e90();
};
struct C_f48090_9 {
    void sub_0f48e90();
};
struct C_f48090_10 {
    void sub_0f48e90();
};
struct C_f48090_17 {
    void sub_0f48e90();
};
struct C_f48090 {
    void f_f48090();
    char _0[0xe8];
    C_f48090_2* me8;
    char _f0[0x10];
    C_f48090_1* m100;
    char _108[0x1b8];
    C_f48090_4 m2c0;
    char _2c1[0x117];
    C_f48090_3* m3d8;
    char _3e0[0x18];
    unsigned char m3f8;
    char _3f9[0x7];
    C_f48090_5 m400;
    char _401[0x117];
    C_f48090_11* m518;
    char _520[0x18];
    unsigned char m538;
    char _539[0x7];
    C_f48090_6 m540;
    char _541[0x117];
    C_f48090_12* m658;
    char _660[0x18];
    unsigned char m678;
    char _679[0x7];
    C_f48090_7 m680;
    char _681[0x117];
    C_f48090_13* m798;
    char _7a0[0x18];
    unsigned char m7b8;
    char _7b9[0x7];
    C_f48090_8 m7c0;
    char _7c1[0x117];
    C_f48090_14* m8d8;
    char _8e0[0x18];
    unsigned char m8f8;
    char _8f9[0x7];
    C_f48090_9 m900;
    char _901[0x117];
    C_f48090_15* ma18;
    char _a20[0x18];
    unsigned char ma38;
    char _a39[0x7];
    C_f48090_10 ma40;
    char _a41[0x117];
    C_f48090_16* mb58;
    char _b60[0x18];
    unsigned char mb78;
    char _b79[0x7];
    C_f48090_17 mb80;
    char _b81[0x117];
    C_f48090_18* mc98;
    char _ca0[0x18];
    unsigned char mcb8;
};
struct C_f48090_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f48090_2 {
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
struct C_f48090_3 {
    char _0[0x20];
    unsigned m20;
};
struct C_f48090_11 {
    char _0[0x20];
    float m20;
};
struct C_f48090_12 {
    char _0[0x20];
    float m20;
};
struct C_f48090_13 {
    char _0[0x20];
    float m20;
};
struct C_f48090_14 {
    char _0[0x20];
    float m20;
};
struct C_f48090_15 {
    char _0[0x20];
    float m20;
};
struct C_f48090_16 {
    char _0[0x20];
    float m20;
};
struct C_f48090_18 {
    char _0[0x20];
    float m20;
};
void C_f48090::f_f48090() {
    C_f48090_1* x0_1 = m100;
    x0_1->v4(0);
    C_f48090_2* x0_2 = me8;
    x0_2->v4(1);
    C_f48090_2* x0_3 = me8;
    x0_3->v24(1.0f);
    C_f48090_3* x8_7 = m3d8;
    C_f48090_4* x0_4 = &m2c0;
    m3f8 = 1;
    x8_7->m20 = 0;
    x0_4->sub_0f48e90();
    m538 = 2;
    C_f48090_5* x0_5 = &m400;
    m518->m20 = 1.0f;
    x0_5->sub_0f48e90();
    m678 = 3;
    C_f48090_6* x0_6 = &m540;
    m658->m20 = 2.0f;
    x0_6->sub_0f48e90();
    m7b8 = 4;
    C_f48090_7* x0_7 = &m680;
    m798->m20 = 3.0f;
    x0_7->sub_0f48e90();
    m8f8 = 5;
    C_f48090_8* x0_8 = &m7c0;
    m8d8->m20 = 4.0f;
    x0_8->sub_0f48e90();
    ma38 = 6;
    C_f48090_9* x0_9 = &m900;
    ma18->m20 = 5.0f;
    x0_9->sub_0f48e90();
    mb78 = 7;
    C_f48090_10* x0_10 = &ma40;
    mb58->m20 = 6.0f;
    x0_10->sub_0f48e90();
    mcb8 = 8;
    mc98->m20 = 7.0f;
    mb80.sub_0f48e90();
}
}

namespace at_f481c0 {
struct C_f481c0_4;
struct C_f481c0_5;
struct C_f481c0_6;
struct C_f481c0_7;
struct C_f481c0_8;
struct C_f481c0_9;
struct C_f481c0_10;
struct C_f481c0_17;
struct C_f481c0;
struct C_f481c0_1;
struct C_f481c0_2;
struct C_f481c0_3;
struct C_f481c0_11;
struct C_f481c0_12;
struct C_f481c0_13;
struct C_f481c0_14;
struct C_f481c0_15;
struct C_f481c0_16;
struct C_f481c0_18;
struct C_f481c0_4 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_5 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_6 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_7 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_8 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_9 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_10 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0_17 {
    void sub_0f48e90();
    void sub_0f49100();
};
struct C_f481c0 {
    void f_f481c0(unsigned p1);
    char _0[0xe8];
    C_f481c0_1* me8;
    char _f0[0x10];
    C_f481c0_2* m100;
    char _108[0x1b8];
    C_f481c0_4 m2c0;
    char _2c1[0x117];
    C_f481c0_3* m3d8;
    char _3e0[0x18];
    unsigned char m3f8;
    char _3f9[0x7];
    C_f481c0_5 m400;
    char _401[0x117];
    C_f481c0_11* m518;
    char _520[0x18];
    unsigned char m538;
    char _539[0x7];
    C_f481c0_6 m540;
    char _541[0x117];
    C_f481c0_12* m658;
    char _660[0x18];
    unsigned char m678;
    char _679[0x7];
    C_f481c0_7 m680;
    char _681[0x117];
    C_f481c0_13* m798;
    char _7a0[0x18];
    unsigned char m7b8;
    char _7b9[0x7];
    C_f481c0_8 m7c0;
    char _7c1[0x117];
    C_f481c0_14* m8d8;
    char _8e0[0x18];
    unsigned char m8f8;
    char _8f9[0x7];
    C_f481c0_9 m900;
    char _901[0x117];
    C_f481c0_15* ma18;
    char _a20[0x18];
    unsigned char ma38;
    char _a39[0x7];
    C_f481c0_10 ma40;
    char _a41[0x117];
    C_f481c0_16* mb58;
    char _b60[0x18];
    unsigned char mb78;
    char _b79[0x7];
    C_f481c0_17 mb80;
    char _b81[0x117];
    C_f481c0_18* mc98;
    char _ca0[0x18];
    unsigned char mcb8;
};
struct C_f481c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f481c0_2 {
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
struct C_f481c0_3 {
    char _0[0x20];
    unsigned m20;
};
struct C_f481c0_11 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_12 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_13 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_14 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_15 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_16 {
    char _0[0x20];
    float m20;
};
struct C_f481c0_18 {
    char _0[0x20];
    float m20;
};
void C_f481c0::f_f481c0(unsigned p1) {
    C_f481c0_1* x0_1 = me8;
    x0_1->v4(0);
    C_f481c0_2* x0_2 = m100;
    x0_2->v4(1);
    C_f481c0_2* x0_3 = m100;
    x0_3->v24(1.0f);
    C_f481c0_3* x8_7 = m3d8;
    C_f481c0_4* x0_4 = &m2c0;
    m3f8 = 1;
    x8_7->m20 = 0;
    if (p1 >> 0 & 1) {
        x0_4->sub_0f49100();
        m538 = 2;
        C_f481c0_5* x0_5 = &m400;
        m518->m20 = 1.0f;
        x0_5->sub_0f49100();
        m678 = 3;
        C_f481c0_6* x0_6 = &m540;
        m658->m20 = 2.0f;
        x0_6->sub_0f49100();
        m7b8 = 4;
        C_f481c0_7* x0_7 = &m680;
        m798->m20 = 3.0f;
        x0_7->sub_0f49100();
        m8f8 = 5;
        C_f481c0_8* x0_8 = &m7c0;
        m8d8->m20 = 4.0f;
        x0_8->sub_0f49100();
        ma38 = 6;
        C_f481c0_9* x0_9 = &m900;
        ma18->m20 = 5.0f;
        x0_9->sub_0f49100();
        mb78 = 7;
        C_f481c0_10* x0_10 = &ma40;
        mb58->m20 = 6.0f;
        x0_10->sub_0f49100();
        mcb8 = 8;
        mc98->m20 = 7.0f;
        mb80.sub_0f49100();
        return;
    }
    x0_4->sub_0f48e90();
    m538 = 2;
    C_f481c0_5* x0_12 = &m400;
    m518->m20 = 1.0f;
    x0_12->sub_0f48e90();
    m678 = 3;
    C_f481c0_6* x0_13 = &m540;
    m658->m20 = 2.0f;
    x0_13->sub_0f48e90();
    m7b8 = 4;
    C_f481c0_7* x0_14 = &m680;
    m798->m20 = 3.0f;
    x0_14->sub_0f48e90();
    m8f8 = 5;
    C_f481c0_8* x0_15 = &m7c0;
    m8d8->m20 = 4.0f;
    x0_15->sub_0f48e90();
    ma38 = 6;
    C_f481c0_9* x0_16 = &m900;
    ma18->m20 = 5.0f;
    x0_16->sub_0f48e90();
    mb78 = 7;
    C_f481c0_10* x0_17 = &ma40;
    mb58->m20 = 6.0f;
    x0_17->sub_0f48e90();
    mcb8 = 8;
    mc98->m20 = 7.0f;
    mb80.sub_0f48e90();
}
}

namespace at_f48890 {
struct C_f48890;
struct C_f48890_1;
struct C_f48890_2;
struct C_f48890_3;
struct C_f48890_4;
struct C_f48890_5;
struct C_f48890_6;
struct C_f48890_7;
struct C_f48890_8;
struct C_f48890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f48890_8* v9();
    void sub_0f48e90();
    void sub_0f48f00();
    void f_f48890();
    char _8[0x88];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    void* mc0;
    Owner* mc8;
    void* md0;
    void* md8;
    Owner* me0;
    void* me8;
    void* mf0;
    Owner* mf8;
    void* m100;
    void* m108;
    Owner* m110;
    void* m118;
    void* m120;
    Owner* m128;
    void* m130;
};
struct C_f48890_1 {
    void sub_10db040(void*, void*);
};
struct C_f48890_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f48890_3 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f48890_4 {
    void* m0;
    unsigned long m8;
};
struct C_f48890_5 {
    void sub_0ecc6e0();
};
struct C_f48890_6 {
    C_f48890_1* m0;
};
struct C_f48890_7 {
    unsigned char m0;
};
struct C_f48890_8 {
    char _0[0x18];
    C_f48890_2* m18;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16c1102;
extern char data_16c2ee2;
extern char data_16d611d;
extern char data_16d9501;
extern char data_16db071;
extern char data_16ec48a;
extern char data_16ec491;
extern char data_1b50000;
extern C_f48890_5 data_1c971c0;
extern __attribute__((aligned(8))) C_f48890_6 data_1c972c8;
extern C_f48890_7 data_1cab1d8;
void C_f48890::f_f48890() {
    C_f48890_1* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_13;
    Owner* x20_14;
    Owner* x20_15;
    Owner* x20_16;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    void* x8_14;
    void* x8_22;
    C_f48890_2* x8_3;
    void* x8_30;
    void* x8_38;
    void* x8_46;
    void* x8_54;
    void* x8_62;
    Owner* x9_10;
    Owner* x9_13;
    Owner* x9_16;
    Owner* x9_19;
    Owner* x9_22;
    Owner* x9_4;
    Owner* x9_7;
    C_f48890_3 fr18;
    C_f48890_4 fr8;
    x8_3 = v9()->m18;
    x8_3->m58 = x8_3->m58 | 1;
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
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x20_1->sub_10db040(fr18.m0, fr18.m8);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16c2ee2;
    fr8.m8 = 2;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_14 = fr18.m0;
    x9_4 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = m98;
    m90 = x8_14;
    m98 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16d9501;
    fr8.m8 = 4;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_22 = fr18.m0;
    x9_7 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = mb0;
    ma8 = x8_22;
    mb0 = x9_7;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16d611d;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_30 = fr18.m0;
    x9_10 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_7 = mc8;
    mc0 = x8_30;
    mc8 = x9_10;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr8.m0 = &data_16ec48a;
    fr8.m8 = 6;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_38 = fr18.m0;
    x9_13 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_9 = me0;
    md8 = x8_38;
    me0 = x9_13;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr8.m0 = &data_16ec491;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_46 = fr18.m0;
    x9_16 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_11 = mf8;
    mf0 = x8_46;
    mf8 = x9_16;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = fr18.m8;
    m100 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    fr8.m0 = &data_16c1102;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_54 = fr18.m0;
    x9_19 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_13 = m110;
    m108 = x8_54;
    m110 = x9_19;
    if (x20_13) {
        x20_13->__release_shared();
    }
    x20_14 = fr18.m8;
    m118 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    fr8.m0 = &data_16db071;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_62 = fr18.m0;
    x9_22 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_15 = m128;
    m120 = x8_62;
    m128 = x9_22;
    if (x20_15) {
        x20_15->__release_shared();
    }
    x20_16 = fr18.m8;
    m130 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    sub_0f48e90();
    sub_0f48f00();
}
}

namespace at_f48f00 {
struct C_f48f00;
struct C_f48f00_1;
struct C_f48f00 {
    void sub_0f48f50();
    void f_f48f00();
    char _0[0xd0];
    C_f48f00_1* md0;
};
struct C_f48f00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
};
void C_f48f00::f_f48f00() {
    sub_0f48f50();
    md0->v4(1);
    C_f48f00_1* x19_2 = md0;
    x19_2->m20 = (float)(x19_2->sub_114c910() & 65535);
}
}

namespace at_f49060 {
struct C_f49060;
struct C_f49060_1;
struct C_f49060 {
    void sub_0f48f50();
    void f_f49060();
    char _0[0xa0];
    C_f49060_1* ma0;
};
struct C_f49060_1 {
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
void C_f49060::f_f49060() {
    sub_0f48f50();
    ma0->v4(1);
    ma0->v24(1.0f);
}
}

namespace at_f490b0 {
struct C_f490b0;
struct C_f490b0_1;
struct C_f490b0 {
    void sub_0f48f50();
    void f_f490b0();
    char _0[0xd0];
    C_f490b0_1* md0;
};
struct C_f490b0_1 {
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
void C_f490b0::f_f490b0() {
    sub_0f48f50();
    md0->v4(1);
    md0->v24(1.0f);
}
}

namespace at_f498a0 {
struct C_f498a0 {
    void sub_0f498e0();
    void sub_0f49a60();
    void f_f498a0(unsigned p1);
};
void C_f498a0::f_f498a0(unsigned p1) {
    unsigned x8_1 = p1 & 255;
    if (x8_1 != 2) {
        if (x8_1 == 1) {
            sub_0f498e0();
            return;
        }
        return;
    }
    sub_0f49a60();
}
}

namespace at_f4a110 {
struct C_f4a110;
struct C_f4a110_1;
struct C_f4a110 {
    unsigned f_f4a110();
    char _0[0x80];
    Owner* m80;
    C_f4a110_1* m88;
};
struct C_f4a110_1 {
    char _0[0x18];
    void* m18;
};
unsigned C_f4a110::f_f4a110() {
    Owner* x19_1 = m80;
    if (x19_1) {
        x19_1->__add_shared();
    }
    unsigned x20_1 = (m88->m18 != nullptr);
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_f4cb50 {
struct C_f4cb50_1;
struct C_f4cb50;
struct C_f4cb50_1 {
    void sub_0f4dc40(unsigned);
};
struct C_f4cb50 {
    void f_f4cb50();
    char _0[0xa0];
    C_f4cb50_1 ma0;
};
void C_f4cb50::f_f4cb50() {
    ma0.sub_0f4dc40(1);
}
}

namespace at_f4cb60 {
struct C_f4cb60_1;
struct C_f4cb60;
struct C_f4cb60_1 {
    void sub_0f4dc40(unsigned);
};
struct C_f4cb60 {
    void f_f4cb60();
    char _0[0xa0];
    C_f4cb60_1 ma0;
};
void C_f4cb60::f_f4cb60() {
    ma0.sub_0f4dc40(0);
}
}

namespace at_f4cbf0 {
struct C_f4cbf0 {
    unsigned long f_f4cbf0();
    char _0[0x4488];
    unsigned char m4488;
    unsigned char m4489;
    unsigned char m448a;
};
unsigned long C_f4cbf0::f_f4cbf0() {
    return ((unsigned long)m4488 & 0xffffffffffff00fful | ((unsigned long)m4489 & 255) << 8) & 0xffffffffff00fffful | ((unsigned long)m448a & 255) << 16;
}
}

namespace at_f4e5a0 {
struct C_f4e5a0_0 {
    char _0[0x4488];
    signed char m4488;
};
void sub_0f50fe0(unsigned long);
void f_f4e5a0(C_f4e5a0_0* x0) {
    sub_0f50fe0((long)x0->m4488 * 1456 + (unsigned long)x0 + 416);
}
}

namespace at_f4e5d0 {
struct C_f4e5d0_2;
struct C_f4e5d0_3;
struct C_f4e5d0;
struct C_f4e5d0_1;
struct C_f4e5d0_4;
struct C_f4e5d0_2 {
    void sub_0f4e680(void*, void*);
    unsigned long m0;
};
struct C_f4e5d0_3 {
    void sub_0f77e10(unsigned long, unsigned, unsigned);
};
struct C_f4e5d0 {
    void sub_0f4d1d0();
    void f_f4e5d0(C_f4e5d0_1* x1);
    char _0[0x4030];
    C_f4e5d0_2 m4030;
    unsigned long m4038;
    char _4040[0x1f0];
    C_f4e5d0_3 m4230;
    char _4231[0x1d7];
    C_f4e5d0_4* m4408;
    char _4410[0x7a];
    signed char m448a;
    char _448b[0x5];
    unsigned long m4490;
    void* m4498;
    unsigned char m44a0;
    unsigned char m44a1;
};
struct C_f4e5d0_1 {
    void* m0;
    void* m8;
};
struct C_f4e5d0_4 {
    char _0[0x20];
    unsigned m20;
};
void C_f4e5d0::f_f4e5d0(C_f4e5d0_1* x1) {
    m4408->m20 = 0;
    if ((void*)&m4030 != (void*)x1) {
        m4030.sub_0f4e680(x1->m0, x1->m8);
    }
    unsigned long x1_2 = ((long)(m4038 - m4030.m0) >> 3) * 0xaaaaaaaaaaaaaaabul;
    m4498 = (void*)(x1_2 < 7 ? x1_2 : 7);
    m4490 = x1_2;
    m4230.sub_0f77e10(x1_2, 7, (unsigned)m448a);
    sub_0f4d1d0();
    m44a0 = m4490 != 0;
    m44a1 = 0;
}
}

namespace at_f4f080 {
struct C_f4f080 {
    unsigned long f_f4f080(unsigned long x1);
    unsigned long m0;
    unsigned long m8;
    void* m10;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv");
unsigned long C_f4f080::f_f4f080(unsigned long x1) {
    if (x1 >= 0xaaaaaaaaaaaaaabul) {
        lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_length_errorEv(this);
        __builtin_unreachable();
    }
    unsigned long x20_1 = (unsigned long)((unsigned long)((char*)x1 + (x1 << 1)) << 3);
    unsigned long x0_2 = (unsigned long)::operator new(x20_1);
    m0 = x0_2;
    m8 = x0_2;
    m10 = (void*)((char*)x0_2 + x20_1);
    return x0_2;
}
}

namespace at_f4f5b0 {
struct C_f4f5b0;
struct C_f4f5b0_1;
struct C_f4f5b0_2;
struct C_f4f5b0_3;
struct C_f4f5b0_4;
struct C_f4f5b0 {
    void f_f4f5b0();
    char _0[0x28];
    C_f4f5b0_1* m28;
    char _30[0x4000];
    C_f4f5b0_2* m4030;
    C_f4f5b0_2* m4038;
};
struct C_f4f5b0_1 {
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
};
struct C_f4f5b0_2 {
    char _0[0x10];
    void* m10;
};
struct C_f4f5b0_3 {
    void sub_0ecc6e0();
    void sub_0edb530(void*, unsigned);
};
struct C_f4f5b0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_f4f5b0_3 data_1c971c0;
extern C_f4f5b0_4 data_1cab1d8;
void C_f4f5b0::f_f4f5b0() {
    C_f4f5b0_1* x0_1;
    C_f4f5b0_2* x25_1;
    C_f4f5b0_2* x26_1;
    void* x8_2;
    x25_1 = m4030;
    x26_1 = m4038;
    while (x25_1 != (__typeof__(x25_1))x26_1) {
        if (!(__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            {
            auto c3_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab1d8);
            };
            Guard<decltype(c3_)> c3{c3_, true};
            data_1c971c0.sub_0ecc6e0();
            c3.on = false;
            }
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        x8_2 = x25_1->m10;
        x0_1 = m28;
        data_1c971c0.sub_0edb530(((char*)x8_2 + 8), x0_1->v12());
        x25_1 = x25_1 + 1;
    }
}
}

}
// family 0x0f408d0 _ZN3per9at_f408d08C_f408d08f_f408d0Ev
// family 0x0f408f0 _ZN3per9at_f408f08C_f408f08f_f408f0Ev
// family 0x0f41080 _ZN3per9at_f410808C_f410808f_f41080Ev
// family 0x0f41720 _ZN3per9at_f417208C_f417208f_f41720Ev
// family 0x0f42690 _ZN3per9at_f426908C_f426908f_f42690Eh
// family 0x0f426b0 _ZN3per9at_f426b08C_f426b08f_f426b0Ev
// family 0x0f42b20 _ZN3per9at_f42b208C_f42b208f_f42b20Ev
// family 0x0f42b90 _ZN3per9at_f42b908C_f42b908f_f42b90Ev
// family 0x0f42c60 _ZN3per9at_f42c608C_f42c608f_f42c60Ev
// family 0x0f42e10 _ZN3per9at_f42e108C_f42e108f_f42e10Ev
// family 0x0f43110 _ZN3per9at_f431108C_f431108f_f43110Ev
// family 0x0f431d0 _ZN3per9at_f431d08C_f431d08f_f431d0Ev
// family 0x0f433b0 _ZN3per9at_f433b08C_f433b08f_f433b0Ev
// family 0x0f43b50 _ZN3per9at_f43b508C_f43b508f_f43b50Ev
// family 0x0f43bc0 _ZN3per9at_f43bc08C_f43bc08f_f43bc0Ev
// family 0x0f43c30 _ZN3per9at_f43c308C_f43c308f_f43c30Ev
// family 0x0f43c90 _ZN3per9at_f43c908C_f43c908f_f43c90Ev
// family 0x0f43cc0 _ZN3per9at_f43cc08C_f43cc08f_f43cc0Ev
// family 0x0f43e80 _ZN3per9at_f43e808C_f43e808f_f43e80Ev
// family 0x0f44d90 _ZN3per9at_f44d908C_f44d908f_f44d90Ev
// family 0x0f451d0 _ZN3per9at_f451d08C_f451d08f_f451d0Ev
// family 0x0f45450 _ZN3per9at_f454508C_f454508f_f45450Ev
// family 0x0f46720 _ZN3per9at_f467208C_f467208f_f46720Ev
// family 0x0f47910 _ZN3per9at_f479108C_f479108f_f47910Ev
// family 0x0f48090 _ZN3per9at_f480908C_f480908f_f48090Ev
// family 0x0f481c0 _ZN3per9at_f481c08C_f481c08f_f481c0Ej
// family 0x0f48890 _ZN3per9at_f488908C_f488908f_f48890Ev
// family 0x0f48f00 _ZN3per9at_f48f008C_f48f008f_f48f00Ev
// family 0x0f49060 _ZN3per9at_f490608C_f490608f_f49060Ev
// family 0x0f490b0 _ZN3per9at_f490b08C_f490b08f_f490b0Ev
// family 0x0f498a0 _ZN3per9at_f498a08C_f498a08f_f498a0Ej
// family 0x0f4a110 _ZN3per9at_f4a1108C_f4a1108f_f4a110Ev
// family 0x0f4cb50 _ZN3per9at_f4cb508C_f4cb508f_f4cb50Ev
// family 0x0f4cb60 _ZN3per9at_f4cb608C_f4cb608f_f4cb60Ev
// family 0x0f4cbf0 _ZN3per9at_f4cbf08C_f4cbf08f_f4cbf0Ev
// family 0x0f4e5a0 _ZN3per9at_f4e5a08f_f4e5a0EPNS0_10C_f4e5a0_0E
// family 0x0f4e5d0 _ZN3per9at_f4e5d08C_f4e5d08f_f4e5d0EPNS0_10C_f4e5d0_1E
// family 0x0f4f080 _ZN3per9at_f4f0808C_f4f0808f_f4f080Em
// family 0x0f4f5b0 _ZN3per9at_f4f5b08C_f4f5b08f_f4f5b0Ev
