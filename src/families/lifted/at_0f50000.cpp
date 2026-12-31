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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_f50840 {
struct C_f50840;
struct C_f50840_1;
struct C_f50840_2;
struct C_f50840_3;
struct C_f50840_4;
struct C_f50840_5;
struct C_f50840_6;
struct C_f50840_7;
struct C_f50840_8;
struct C_f50840 {
    void f_f50840();
    char _0[0x500];
    C_f50840_1* m500;
    char _508[0x10];
    C_f50840_2* m518;
    char _520[0x10];
    C_f50840_3* m530;
    char _538[0x10];
    C_f50840_4* m548;
};
struct TC_f50840_1 {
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
struct C_f50840_1 {
    C_f50840_5* m0;
};
struct C_f50840_2 {
    C_f50840_6* m0;
};
struct C_f50840_3 {
    C_f50840_7* m0;
};
struct C_f50840_4 {
    C_f50840_8* m0;
};
struct C_f50840_5 {
    char _0[0x20];
    void* m20;
};
struct C_f50840_6 {
    char _0[0x20];
    void* m20;
};
struct C_f50840_7 {
    char _0[0x20];
    void* m20;
};
struct C_f50840_8 {
    char _0[0x20];
    void* m20;
};
void C_f50840::f_f50840() {
    C_f50840_1* x0_1 = m500;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f50840_2* x0_2 = m518;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f50840_3* x0_3 = m530;
    void* x8_6 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 0);
    C_f50840_4* x0_4 = m548;
    void* x8_8 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_4, 0);
    C_f50840_1* x0_5 = m500;
    void* x8_10 = x0_5->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_5, 1);
    ((TC_f50840_1*)m500)->v24(1.0f);
}
}

namespace at_f508d0 {
struct C_f508d0_2;
struct C_f508d0;
struct C_f508d0_1;
struct C_f508d0_2 {
    void sub_0f506a0(unsigned);
};
struct C_f508d0 {
    void f_f508d0();
    char _0[0x90];
    C_f508d0_2 m90;
    char _91[0x46f];
    C_f508d0_1* m500;
};
struct C_f508d0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f508d0::f_f508d0() {
    C_f508d0_1* x0_1 = m500;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m90.sub_0f506a0(2);
}
}

namespace at_f50930 {
struct C_f50930;
struct C_f50930_1;
struct C_f50930_2;
struct C_f50930_3;
struct C_f50930_4;
struct C_f50930_5;
struct C_f50930_6;
struct C_f50930_7;
struct C_f50930_8;
struct C_f50930 {
    void f_f50930();
    char _0[0x500];
    C_f50930_1* m500;
    char _508[0x10];
    C_f50930_2* m518;
    char _520[0x10];
    C_f50930_3* m530;
    char _538[0x10];
    C_f50930_4* m548;
};
struct C_f50930_1 {
    C_f50930_5* m0;
};
struct TC_f50930_2 {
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
struct C_f50930_2 {
    C_f50930_6* m0;
};
struct C_f50930_3 {
    C_f50930_7* m0;
};
struct C_f50930_4 {
    C_f50930_8* m0;
};
struct C_f50930_5 {
    char _0[0x20];
    void* m20;
};
struct C_f50930_6 {
    char _0[0x20];
    void* m20;
};
struct C_f50930_7 {
    char _0[0x20];
    void* m20;
};
struct C_f50930_8 {
    char _0[0x20];
    void* m20;
};
void C_f50930::f_f50930() {
    C_f50930_1* x0_1 = m500;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f50930_2* x0_2 = m518;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f50930_3* x0_3 = m530;
    void* x8_6 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 0);
    C_f50930_4* x0_4 = m548;
    void* x8_8 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_4, 0);
    C_f50930_2* x0_5 = m518;
    void* x8_10 = x0_5->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_5, 1);
    ((TC_f50930_2*)m518)->v24(1.0f);
}
}

namespace at_f509d0 {
struct C_f509d0;
struct C_f509d0_1;
struct C_f509d0_2;
struct C_f509d0_3;
struct C_f509d0_4;
struct C_f509d0_5;
struct C_f509d0_6;
struct C_f509d0_7;
struct C_f509d0_8;
struct C_f509d0 {
    void f_f509d0();
    char _0[0x500];
    C_f509d0_1* m500;
    char _508[0x10];
    C_f509d0_2* m518;
    char _520[0x10];
    C_f509d0_3* m530;
    char _538[0x10];
    C_f509d0_4* m548;
};
struct C_f509d0_1 {
    C_f509d0_5* m0;
};
struct C_f509d0_2 {
    C_f509d0_6* m0;
};
struct TC_f509d0_3 {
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
struct C_f509d0_3 {
    C_f509d0_7* m0;
};
struct C_f509d0_4 {
    C_f509d0_8* m0;
};
struct C_f509d0_5 {
    char _0[0x20];
    void* m20;
};
struct C_f509d0_6 {
    char _0[0x20];
    void* m20;
};
struct C_f509d0_7 {
    char _0[0x20];
    void* m20;
};
struct C_f509d0_8 {
    char _0[0x20];
    void* m20;
};
void C_f509d0::f_f509d0() {
    C_f509d0_1* x0_1 = m500;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f509d0_2* x0_2 = m518;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f509d0_3* x0_3 = m530;
    void* x8_6 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 0);
    C_f509d0_4* x0_4 = m548;
    void* x8_8 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_4, 0);
    C_f509d0_3* x0_5 = m530;
    void* x8_10 = x0_5->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_5, 1);
    ((TC_f509d0_3*)m530)->v24(1.0f);
}
}

namespace at_f50a60 {
struct C_f50a60_2;
struct C_f50a60;
struct C_f50a60_1;
struct C_f50a60_2 {
    void sub_0f506a0(unsigned);
};
struct C_f50a60 {
    void f_f50a60();
    char _0[0x90];
    C_f50a60_2 m90;
    char _91[0x49f];
    C_f50a60_1* m530;
};
struct C_f50a60_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f50a60::f_f50a60() {
    C_f50a60_1* x0_1 = m530;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m90.sub_0f506a0(0);
}
}

namespace at_f50ac0 {
struct C_f50ac0_13;
struct C_f50ac0_12;
struct C_f50ac0_1;
struct C_f50ac0;
struct C_f50ac0_2;
struct C_f50ac0_3;
struct C_f50ac0_4;
struct C_f50ac0_5;
struct C_f50ac0_6;
struct C_f50ac0_7;
struct C_f50ac0_8;
struct C_f50ac0_9;
struct C_f50ac0_10;
struct C_f50ac0_11;
struct C_f50ac0_14;
struct C_f50ac0_15;
struct C_f50ac0_16;
struct C_f50ac0_17;
struct C_f50ac0_18;
struct C_f50ac0_13 {
    void sub_0f8c980(void*);
};
struct C_f50ac0_12 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f50ac0_18* v9();
};
struct C_f50ac0_1 {
    void sub_0f51bb0(void*);
};
struct C_f50ac0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f50ac0_11* v9(void*);
    void f_f50ac0(C_f50ac0_10* x1);
    char _8[0x1c8];
    C_f50ac0_1 m1d0;
    char _1d1[0x22f];
    C_f50ac0_12 m400;
    char _408[0xa0];
    C_f50ac0_13 m4a8;
    char _4a9[0x27];
    C_f50ac0_7* m4d0;
    char _4d8[0x88];
    C_f50ac0_2* m560;
    char _568[0x10];
    C_f50ac0_3* m578;
    char _580[0x10];
    C_f50ac0_4* m590;
    char _598[0x10];
    C_f50ac0_5* m5a8;
};
struct C_f50ac0_2 {
    C_f50ac0_14* m0;
};
struct C_f50ac0_3 {
    C_f50ac0_15* m0;
};
struct C_f50ac0_4 {
    C_f50ac0_16* m0;
};
struct C_f50ac0_5 {
    C_f50ac0_17* m0;
};
struct C_f50ac0_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f50ac0_7 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f50ac0_8 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f50ac0_9 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f50ac0_10 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f50ac0_11 {
    char _0[0x18];
    C_f50ac0_8* m18;
};
struct C_f50ac0_14 {
    char _0[0x20];
    void* m20;
};
struct C_f50ac0_15 {
    char _0[0x20];
    void* m20;
};
struct C_f50ac0_16 {
    char _0[0x20];
    void* m20;
    char _28[0x98];
    void* mc0;
};
struct C_f50ac0_17 {
    char _0[0x20];
    void* m20;
};
struct C_f50ac0_18 {
    char _0[0x18];
    C_f50ac0_6* m18;
};
void C_f50ac0::f_f50ac0(C_f50ac0_10* x1) {
    C_f50ac0_1* x0_11;
    C_f50ac0_2* x0_2;
    C_f50ac0_3* x0_3;
    C_f50ac0_4* x0_4;
    C_f50ac0_5* x0_5;
    C_f50ac0_4* x0_6;
    C_f50ac0_4* x0_7;
    Owner* x20_2;
    void* x8_11;
    void* x8_13;
    void* x8_15;
    void* x8_16;
    C_f50ac0_6* x8_19;
    C_f50ac0_7* x8_20;
    void* x8_21;
    C_f50ac0_8* x8_3;
    void* x8_5;
    void* x8_7;
    void* x8_9;
    unsigned x9_1;
    unsigned x9_3;
    unsigned x9_5;
    C_f50ac0_9 fr8;
    x8_3 = v9(x1)->m18;
    x9_1 = x8_3->m58;
    x8_3->m58 = x9_1 | 1;
    x0_2 = m560;
    x8_5 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_5)((unsigned long)x0_2, 0);
    x0_3 = m578;
    x8_7 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_7)((unsigned long)x0_3, 0);
    x0_4 = m590;
    x8_9 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_9)((unsigned long)x0_4, 0);
    x0_5 = m5a8;
    x8_11 = x0_5->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_11)((unsigned long)x0_5, 0);
    x0_6 = m590;
    x8_13 = x0_6->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_13)((unsigned long)x0_6, 1);
    x0_7 = m590;
    x8_15 = x0_7->m0->mc0;
    ((void (*)(unsigned long, float))x8_15)((unsigned long)x0_7, 1.0f);
    x8_16 = x1->m10;
    m4a8.sub_0f8c980(((char*)x8_16 + 8));
    x8_19 = itself(m400).v9()->m18;
    x0_11 = &m1d0;
    x9_3 = x8_19->m58;
    x8_19->m58 = x9_3 & 254;
    x8_20 = m4d0;
    x9_5 = x8_20->m58;
    x8_20->m58 = x9_5 & 254;
    x8_21 = x1->m0;
    x20_2 = x1->m8;
    fr8.m0 = x8_21;
    fr8.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    fr8.m10 = x1->m10;
    {
    auto c4_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_11->sub_0f51bb0(&fr8);
    c4.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_f50ed0 {
struct C_f50ed0_2;
struct C_f50ed0_1;
struct C_f50ed0;
struct C_f50ed0_3;
struct C_f50ed0_4;
struct C_f50ed0_5;
struct C_f50ed0_6;
struct C_f50ed0_7;
struct C_f50ed0_8;
struct C_f50ed0_9;
struct C_f50ed0_2 {
    void sub_0f517c0(unsigned);
};
struct C_f50ed0_1 {
    void sub_0f506a0(unsigned);
};
struct C_f50ed0 {
    void f_f50ed0();
    char _0[0x90];
    C_f50ed0_1 m90;
    char _91[0x1cf];
    C_f50ed0_2 m260;
    char _261[0x14f];
    C_f50ed0_3* m3b0;
    char _3b8[0x10];
    C_f50ed0_4* m3c8;
    char _3d0[0x10];
    C_f50ed0_5* m3e0;
    char _3e8[0x118];
    C_f50ed0_6* m500;
    char _508[0x10];
    C_f50ed0_7* m518;
    char _520[0x10];
    C_f50ed0_8* m530;
    char _538[0x10];
    C_f50ed0_9* m548;
};
struct C_f50ed0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f50ed0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f50ed0_5 {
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
struct C_f50ed0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f50ed0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f50ed0_8 {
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
struct C_f50ed0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f50ed0::f_f50ed0() {
    m500->v4(0);
    m518->v4(0);
    m530->v4(0);
    m548->v4(0);
    m530->v4(1);
    m530->v29();
    m3b0->v4(0);
    m3c8->v4(0);
    m3e0->v4(0);
    m3e0->v4(1);
    m3e0->v29();
    m260.sub_0f517c0(0);
    m90.sub_0f506a0(0);
}
}

namespace at_f50fe0 {
struct C_f50fe0;
struct C_f50fe0_1;
struct C_f50fe0_2;
struct C_f50fe0_3;
struct C_f50fe0_4;
struct C_f50fe0_5;
struct C_f50fe0_6;
struct C_f50fe0_7;
struct C_f50fe0_8;
struct C_f50fe0 {
    void f_f50fe0();
    char _0[0x500];
    C_f50fe0_1* m500;
    char _508[0x10];
    C_f50fe0_2* m518;
    char _520[0x10];
    C_f50fe0_3* m530;
    char _538[0x10];
    C_f50fe0_4* m548;
};
struct C_f50fe0_1 {
    C_f50fe0_5* m0;
};
struct C_f50fe0_2 {
    C_f50fe0_6* m0;
};
struct C_f50fe0_3 {
    C_f50fe0_7* m0;
};
struct TC_f50fe0_4 {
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
struct C_f50fe0_4 {
    C_f50fe0_8* m0;
};
struct C_f50fe0_5 {
    char _0[0x20];
    void* m20;
};
struct C_f50fe0_6 {
    char _0[0x20];
    void* m20;
};
struct C_f50fe0_7 {
    char _0[0x20];
    void* m20;
};
struct C_f50fe0_8 {
    char _0[0x20];
    void* m20;
};
void C_f50fe0::f_f50fe0() {
    C_f50fe0_1* x0_1 = m500;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f50fe0_2* x0_2 = m518;
    void* x8_4 = x0_2->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f50fe0_3* x0_3 = m530;
    void* x8_6 = x0_3->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_6)((unsigned long)x0_3, 0);
    C_f50fe0_4* x0_4 = m548;
    void* x8_8 = x0_4->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_4, 0);
    C_f50fe0_4* x0_5 = m548;
    void* x8_10 = x0_5->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_10)((unsigned long)x0_5, 1);
    ((TC_f50fe0_4*)m548)->v24(1.0f);
}
}

namespace at_f519e0 {
struct C_f519e0_2;
struct C_f519e0;
struct C_f519e0_1;
struct C_f519e0_2 {
    void sub_0f517c0(unsigned);
};
struct C_f519e0 {
    void f_f519e0();
    char _0[0x90];
    C_f519e0_2 m90;
    char _91[0x14f];
    C_f519e0_1* m1e0;
};
struct C_f519e0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f519e0::f_f519e0() {
    C_f519e0_1* x0_1 = m1e0;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m90.sub_0f517c0(2);
}
}

namespace at_f51b50 {
struct C_f51b50_2;
struct C_f51b50;
struct C_f51b50_1;
struct C_f51b50_2 {
    void sub_0f517c0(unsigned);
};
struct C_f51b50 {
    void f_f51b50();
    char _0[0x90];
    C_f51b50_2 m90;
    char _91[0x17f];
    C_f51b50_1* m210;
};
struct C_f51b50_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f51b50::f_f51b50() {
    C_f51b50_1* x0_1 = m210;
    if (x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    m90.sub_0f517c0(0);
}
}

namespace at_f52cf0 {
struct C_f52cf0_1;
struct C_f52cf0;
struct C_f52cf0_2;
struct C_f52cf0_3;
struct C_f52cf0_4;
struct C_f52cf0_5;
struct C_f52cf0_6;
struct C_f52cf0_7;
struct C_f52cf0_1 {
    void sub_0f52840(unsigned);
};
struct C_f52cf0 {
    void f_f52cf0();
    char _0[0x90];
    C_f52cf0_1 m90;
    char _91[0x14f];
    C_f52cf0_2* m1e0;
    char _1e8[0x10];
    C_f52cf0_3* m1f8;
    char _200[0x10];
    C_f52cf0_4* m210;
    char _218[0x10];
    C_f52cf0_5* m228;
    char _230[0x10];
    C_f52cf0_6* m240;
    char _248[0x10];
    C_f52cf0_7* m258;
};
struct C_f52cf0_2 {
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
struct C_f52cf0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f52cf0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f52cf0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f52cf0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f52cf0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f52cf0::f_f52cf0() {
    m1e0->v4(0);
    m1f8->v4(0);
    m210->v4(0);
    m240->v4(0);
    m228->v4(0);
    m258->v4(0);
    m1e0->v4(1);
    m1e0->v29();
    m90.sub_0f52840(2);
}
}

namespace at_f53720 {
struct C_f53720;
struct C_f53720_1;
struct C_f53720_2;
struct C_f53720 {
    void f_f53720(unsigned p1);
    char _0[0xa0];
    C_f53720_1* ma0;
    char _a8[0x10];
    C_f53720_2* mb8;
};
struct C_f53720_1 {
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
    unsigned sub_114c910();
};
struct C_f53720_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f53720::f_f53720(unsigned p1) {
    float s0_1;
    ma0->v4(1);
    mb8->v4(0);
    if ((int)p1 < 1) {
        s0_1 = 1.0f;
    } else {
        s0_1 = (float)(ma0->sub_114c910() & 65535) / 60.0f / ((float)(int)p1 * 0.0010000000474974513f);
    }
    ma0->v24(s0_1);
}
}

namespace at_f537c0 {
struct C_f537c0;
struct C_f537c0_1;
struct C_f537c0_2;
struct C_f537c0_3;
struct C_f537c0_4;
struct C_f537c0_5;
struct C_f537c0_6;
struct C_f537c0 {
    void f_f537c0(unsigned p1);
    char _0[0xa0];
    C_f537c0_1* ma0;
    char _a8[0x10];
    C_f537c0_2* mb8;
    char _c0[0x160];
    C_f537c0_3* m220;
    char _228[0x10];
    C_f537c0_4* m238;
    char _240[0x10];
    C_f537c0_5* m250;
    char _258[0x10];
    C_f537c0_6* m268;
    unsigned char m270;
    char _271[0x23];
    unsigned char m294;
};
struct C_f537c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f537c0_2 {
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
    unsigned sub_114c910();
};
struct C_f537c0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f537c0_4 {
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
struct C_f537c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f537c0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f537c0::f_f537c0(unsigned p1) {
    float s0_1;
    C_f537c0_1* x0_1 = ma0;
    x0_1->v4(0);
    C_f537c0_2* x0_2 = mb8;
    x0_2->v4(1);
    if ((int)p1 < 1) {
        s0_1 = 1.0f;
    } else {
        s0_1 = (float)(mb8->sub_114c910() & 65535) / 60.0f / ((float)(int)p1 * 0.0010000000474974513f);
    }
    C_f537c0_2* x0_3 = mb8;
    x0_3->v24(s0_1);
    if (m294 != 0 && m270 != 0) {
        C_f537c0_3* x0_4 = m220;
        x0_4->v4(0);
        C_f537c0_4* x0_5 = m238;
        x0_5->v4(1);
        C_f537c0_5* x0_6 = m250;
        x0_6->v4(0);
        C_f537c0_6* x0_7 = m268;
        x0_7->v4(0);
        C_f537c0_4* x0_8 = m238;
        x0_8->v24(1.0f);
        m270 = 0;
    }
}
}

namespace at_f538d0 {
struct C_f538d0;
struct C_f538d0_1;
struct C_f538d0 {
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
    virtual void v14(unsigned);
    void f_f538d0();
    char _8[0xb0];
    C_f538d0_1* mb8;
};
struct C_f538d0_1 {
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
};
void C_f538d0::f_f538d0() {
    v14(0);
    mb8->v29();
}
}

namespace at_f53910 {
struct C_f53910;
struct C_f53910_1;
struct C_f53910 {
    void f_f53910(void* x1, unsigned p2);
    char _0[0x130];
    C_f53910_1* m130;
    char _138[0x140];
    unsigned short m278;
    char _27a[0x6];
    float m280;
};
struct C_f53910_1 {
    float sub_10de6f0(void*);
};
void C_f53910::f_f53910(void* x1, unsigned p2) {
    float s0_3;
    unsigned x20_1 = p2 & 65535;
    m130->sub_10de6f0(x1);
    if (x20_1 != 0) {
        s0_3 = (float)m278 / (float)x20_1;
    } else {
        s0_3 = 0.0f;
    }
    m280 = s0_3;
}
}

namespace at_f53990 {
struct C_f53990;
struct C_f53990_1;
struct C_f53990 {
    void f_f53990(unsigned p1);
    char _0[0x130];
    C_f53990_1* m130;
};
struct C_f53990_1 {
    char _0[0x59];
    unsigned char m59;
};
void C_f53990::f_f53990(unsigned p1) {
    m130->m59 = p1;
}
}

namespace at_f539a0 {
struct C_f539a0;
struct C_f539a0_1;
struct C_f539a0 {
    unsigned long f_f539a0();
    char _0[0x130];
    C_f539a0_1* m130;
};
struct C_f539a0_1 {
    char _0[0x59];
    unsigned char m59;
};
unsigned long C_f539a0::f_f539a0() {
    return (unsigned long)m130->m59;
}
}

namespace at_f54260 {
struct C_f54260;
struct C_f54260_1;
struct C_f54260_2;
struct C_f54260_3;
struct C_f54260 {
    void f_f54260();
    char _0[0xe8];
    C_f54260_2* me8;
    char _f0[0x10];
    C_f54260_3* m100;
    void* m108;
    Owner* m110;
    C_f54260_1* m118;
    void* m120;
    Owner* m128;
    C_f54260_1* m130;
};
struct C_f54260_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f54260_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f54260_3 {
    char _0[0x58];
    unsigned char m58;
};
void C_f54260::f_f54260() {
    C_f54260_1* x21_1 = m118;
    if (x21_1) {
        void* x9_1 = m108;
        Owner* x8_1 = m110;
        if (x8_1) {
            x8_1->__add_shared();
        }
        Owner* x20_1 = m128;
        m120 = x9_1;
        m128 = x8_1;
        if (x20_1) {
            x20_1->__release_shared();
        }
        C_f54260_1* x8_3 = m118;
        m130 = x21_1;
        x8_3->m58 = x8_3->m58 | 1;
        C_f54260_2* x8_4 = me8;
        x8_4->m58 = x8_4->m58 & 254;
        C_f54260_3* x8_5 = m100;
        if (x8_5) {
            x8_5->m58 = x8_5->m58 & 254;
        }
    }
}
}

namespace at_f54780 {
struct C_f54780;
struct C_f54780_1;
struct C_f54780_2;
struct C_f54780 {
    void f_f54780();
    char _0[0xa0];
    C_f54780_1* ma0;
    char _a8[0x28];
    C_f54780_2* md0;
};
struct C_f54780_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f54780_2 {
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
void C_f54780::f_f54780() {
    C_f54780_1* x0_1 = ma0;
    if (x0_1->m24 == 0) {
        return;
    }
    float s8_1 = x0_1->m20;
    float s0_1 = (float)(x0_1->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        ma0->v4(0, s0_1);
        md0->v4(1);
        md0->v24(1.0f);
        return;
    }
}
}

namespace at_f54810 {
struct C_f54810;
struct C_f54810_1;
struct C_f54810_2;
struct C_f54810_3;
struct C_f54810_4;
struct C_f54810 {
    void f_f54810();
    char _0[0xa0];
    C_f54810_1* ma0;
    char _a8[0x10];
    C_f54810_2* mb8;
    char _c0[0x10];
    C_f54810_3* md0;
    char _d8[0x10];
    C_f54810_4* me8;
    char _f0[0x18];
    unsigned short m108;
};
struct C_f54810_1 {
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
struct C_f54810_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f54810_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f54810_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f54810::f_f54810() {
    ma0->v4(1);
    mb8->v4(0);
    md0->v4(0);
    me8->v4(0);
    ma0->v24(1.0f);
    m108 = 1;
}
}

namespace at_f548a0 {
struct C_f548a0;
struct C_f548a0_1;
struct C_f548a0_2;
struct C_f548a0_3;
struct C_f548a0_4;
struct C_f548a0 {
    void f_f548a0();
    char _0[0xa0];
    C_f548a0_1* ma0;
    char _a8[0x10];
    C_f548a0_2* mb8;
    char _c0[0x10];
    C_f548a0_3* md0;
    char _d8[0x10];
    C_f548a0_4* me8;
    char _f0[0x18];
    unsigned char m108;
    unsigned char m109;
};
struct C_f548a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f548a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f548a0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f548a0_4 {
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
void C_f548a0::f_f548a0() {
    if (m108 != 0) {
        ma0->v4(0);
        mb8->v4(0);
        md0->v4(0);
        me8->v4(1);
        me8->v24(1.0f);
        m109 = 1;
    }
}
}

namespace at_f54930 {
struct C_f54930;
struct C_f54930_1;
struct C_f54930 {
    void f_f54930();
    char _0[0xa0];
    C_f54930_1* ma0;
    char _a8[0x10];
    C_f54930_1* mb8;
    char _c0[0x48];
    unsigned char m108;
};
struct C_f54930_1 {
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
void C_f54930::f_f54930() {
    C_f54930_1* x0_1;
    if (m108 != 0) {
        x0_1 = ma0;
        if (x0_1->m24 == 0) {
            return;
        }
        x0_1->v29();
        return;
    }
    x0_1 = mb8;
    x0_1->v29();
}
}

namespace at_f54de0 {
struct C_f54de0;
struct C_f54de0_1;
struct C_f54de0_3;
struct C_f54de0_7;
struct C_f54de0_5;
struct C_f54de0_2;
struct C_f54de0_4;
struct C_f54de0_6;
struct C_f54de0_8;
struct C_f54de0_9;
struct C_f54de0_10;
struct C_f54de0 {
    void sub_0f52de0();
    void sub_0f53e30(void*);
    void f_f54de0();
    char _0[0x168];
    C_f54de0_2* m168;
    C_f54de0_3* m170;
};
struct C_f54de0_1 {
    void* m0;
    unsigned long m8;
};
struct C_f54de0_3 {
    char _0[0x10];
    C_f54de0_9* m10;
};
struct C_f54de0_7 {
};
struct C_f54de0_5 {
};
struct C_f54de0_2 {
    char _0[0x10];
    C_f54de0_4* m10;
    C_f54de0_5 m18;
    char _19[0xf];
    C_f54de0_6* m28;
    C_f54de0_7 m30;
    char _31[0xf];
    C_f54de0_8* m40;
    C_f54de0_3 m48;
};
struct TC_f54de0_4 {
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
struct C_f54de0_4 {
    C_f54de0_10* m0;
};
struct C_f54de0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f54de0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f54de0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f54de0_10 {
    char _0[0x20];
    void* m20;
};
extern char data_16bf973;
extern char data_16e38ef;
void C_f54de0::f_f54de0() {
    C_f54de0_1 fr0;
    sub_0f52de0();
    fr0.m0 = &data_16e38ef;
    fr0.m8 = 7;
    sub_0f53e30(&fr0);
    fr0.m0 = &data_16bf973;
    fr0.m8 = 10;
    sub_0f53e30(&fr0);
    C_f54de0_2* x21_1 = m168;
    C_f54de0_3* x20_1 = m170;
    if ((void*)x21_1 != (void*)x20_1) {
        ((TC_f54de0_4*)x21_1->m10)->v4(0);
        if ((void*)&x21_1->m18 != (void*)x20_1) {
            x21_1->m28->v4(0);
            if ((void*)&x21_1->m30 != (void*)x20_1) {
                x21_1->m40->v4(0);
                C_f54de0_3* x21_2 = &x21_1->m48;
                if ((void*)x21_2 != (void*)x20_1) {
                    do {
                        x21_2->m10->v4(0);
                        x21_2 = x21_2 + 1;
                    } while ((void*)x20_1 != (void*)x21_2);
                }
            }
        }
        x21_1 = m168;
    }
    C_f54de0_4* x0_6 = x21_1->m10;
    void* x8_16 = x0_6->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_16)((unsigned long)x0_6, 1);
    ((TC_f54de0_4*)m168->m10)->v24(1.0f);
}
}

namespace at_f55190 {
struct C_f55190;
struct C_f55190_1;
struct C_f55190_2;
struct C_f55190 {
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
    virtual void v18(unsigned);
    void f_f55190(C_f55190_1* x1);
    char _8[0x2a0];
    C_f55190_2* m2a8;
};
struct C_f55190_1 {
    unsigned char m0;
};
struct C_f55190_2 {
    void sub_10de6f0(void*);
};
void C_f55190::f_f55190(C_f55190_1* x1) {
    if (!x1 || x1->m0 == 0) {
        v18(0);
        return;
    }
    v18(1);
    m2a8->sub_10de6f0(x1);
}
}

namespace at_f55200 {
struct C_f55200;
struct C_f55200_1;
struct C_f55200 {
    void f_f55200(unsigned p1);
    char _0[0x2a8];
    C_f55200_1* m2a8;
};
struct C_f55200_1 {
    char _0[0x58];
    unsigned char m58;
};
void C_f55200::f_f55200(unsigned p1) {
    C_f55200_1* x8_1 = m2a8;
    x8_1->m58 = (unsigned)(x8_1->m58 & 0xfffffffffffffffeul | p1 >> 0 & 1);
}
}

namespace at_f55220 {
struct C_f55220;
struct C_f55220_1;
struct C_f55220 {
    unsigned f_f55220();
    char _0[0x2a8];
    C_f55220_1* m2a8;
};
struct C_f55220_1 {
    char _0[0x58];
    unsigned char m58;
};
unsigned C_f55220::f_f55220() {
    return m2a8->m58 & 1;
}
}

namespace at_f555e0 {
struct C_f555e0;
struct C_f555e0_1;
struct C_f555e0 {
    void f_f555e0(unsigned p1);
    char _0[0x2c0];
    C_f555e0_1* m2c0;
};
struct C_f555e0_1 {
    char _0[0x58];
    unsigned char m58;
};
void C_f555e0::f_f555e0(unsigned p1) {
    C_f555e0_1* x8_1 = m2c0;
    x8_1->m58 = (unsigned)(x8_1->m58 & 0xfffffffffffffffeul | p1 >> 0 & 1);
}
}

namespace at_f55600 {
struct C_f55600;
struct C_f55600_1;
struct C_f55600 {
    unsigned f_f55600();
    char _0[0x2c0];
    C_f55600_1* m2c0;
};
struct C_f55600_1 {
    char _0[0x58];
    unsigned char m58;
};
unsigned C_f55600::f_f55600() {
    return m2c0->m58 & 1;
}
}

namespace at_f55df0 {
struct C_f55df0_2;
struct C_f55df0;
struct C_f55df0_1;
struct C_f55df0_2 {
    void sub_0f55ba0(unsigned);
};
struct C_f55df0 {
    void f_f55df0();
    char _0[0x90];
    C_f55df0_2 m90;
    char _91[0x127];
    C_f55df0_1* m1b8;
};
struct C_f55df0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f55df0::f_f55df0() {
    C_f55df0_1* x0_1 = m1b8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f55ba0(0);
        return;
    }
}
}

namespace at_f55e50 {
struct C_f55e50_2;
struct C_f55e50;
struct C_f55e50_1;
struct C_f55e50_2 {
    void sub_0f55ba0(unsigned);
};
struct C_f55e50 {
    void f_f55e50();
    char _0[0x90];
    C_f55e50_2 m90;
    char _91[0x10f];
    C_f55e50_1* m1a0;
};
struct C_f55e50_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f55e50::f_f55e50() {
    C_f55e50_1* x0_1 = m1a0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m90.sub_0f55ba0(0);
        return;
    }
}
}

namespace at_f55eb0 {
struct C_f55eb0_1;
struct C_f55eb0;
struct C_f55eb0_2;
struct C_f55eb0_3;
struct C_f55eb0_1 {
    void sub_0f55ba0(unsigned);
};
struct C_f55eb0 {
    void f_f55eb0();
    char _0[0x90];
    C_f55eb0_1 m90;
    char _91[0x10f];
    C_f55eb0_2* m1a0;
    char _1a8[0x10];
    C_f55eb0_3* m1b8;
};
struct C_f55eb0_2 {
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
struct C_f55eb0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f55eb0::f_f55eb0() {
    m1a0->v4(1);
    m1b8->v4(0);
    m1a0->v24(1.0f);
    m90.sub_0f55ba0(2);
}
}

namespace at_f55f10 {
struct C_f55f10_1;
struct C_f55f10;
struct C_f55f10_2;
struct C_f55f10_3;
struct C_f55f10_1 {
    void sub_0f55ba0(unsigned);
};
struct C_f55f10 {
    void f_f55f10();
    char _0[0x90];
    C_f55f10_1 m90;
    char _91[0x10f];
    C_f55f10_2* m1a0;
    char _1a8[0x10];
    C_f55f10_3* m1b8;
};
struct C_f55f10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f55f10_3 {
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
void C_f55f10::f_f55f10() {
    m1a0->v4(0);
    m1b8->v4(1);
    m1b8->v24(1.0f);
    m90.sub_0f55ba0(1);
}
}

namespace at_f569c0 {
struct C_f569c0_3;
struct C_f569c0_4;
struct C_f569c0_5;
struct C_f569c0_6;
struct C_f569c0_7;
struct C_f569c0_8;
struct C_f569c0_9;
struct C_f569c0_10;
struct C_f569c0_11;
struct C_f569c0;
struct C_f569c0_1;
struct C_f569c0_2;
struct C_f569c0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f569c0 {
    void sub_0f56b60();
    void sub_0f56d00();
    void f_f569c0();
    char _0[0x90];
    C_f569c0_3 m90;
    char _98[0x108];
    C_f569c0_4 m1a0;
    char _1a8[0x108];
    C_f569c0_5 m2b0;
    char _2b8[0x108];
    C_f569c0_6 m3c0;
    char _3c8[0x108];
    C_f569c0_7 m4d0;
    char _4d8[0x108];
    C_f569c0_8 m5e0;
    char _5e8[0x108];
    C_f569c0_9 m6f0;
    char _6f8[0x108];
    C_f569c0_10 m800;
    char _808[0x108];
    C_f569c0_11 m910;
    char _918[0x1d8];
    C_f569c0_1* maf0;
    char _af8[0x10];
    C_f569c0_2* mb08;
    char _b10[0x400];
    unsigned char mf10;
    unsigned char mf11;
    char _f12[0x1];
    unsigned char mf13;
};
struct C_f569c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
    char _25[0x17];
    float m3c;
};
struct C_f569c0_2 {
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
    char _8[0x1c];
    unsigned char m24;
    char _25[0x17];
    float m3c;
};
void C_f569c0::f_f569c0() {
    C_f569c0_1* x0_10;
    C_f569c0_1* x0_12;
    C_f569c0_2* x0_13;
    C_f569c0_2* x0_14;
    C_f569c0_1* x8_31;
    C_f569c0_2* x9_1;
    itself(m90).v5();
    itself(m1a0).v5();
    itself(m2b0).v5();
    itself(m3c0).v5();
    itself(m4d0).v5();
    itself(m5e0).v5();
    itself(m6f0).v5();
    itself(m800).v5();
    itself(m910).v5();
    if (mf11 != 0) {
        x0_10 = maf0;
        if (x0_10 && x0_10->m24 != 0 && x0_10->m20 == (float)(x0_10->sub_114c910() & 65535)) {
            x0_12 = maf0;
            if (x0_12->m3c >= 0.0f) {
                x0_12->v4(0);
                x0_13 = mb08;
                x0_13->v4(1);
                x0_14 = mb08;
                x0_14->v24(1.0f);
            }
        }
    }
    if (mf13 != 0) {
        x8_31 = maf0;
        if (x8_31) {
            x9_1 = mb08;
            if ((x9_1->m24 == 0 || x9_1->m3c == 0.0f) && (x8_31->m24 == 0 || x8_31->m3c == 0.0f)) {
Lf56b3c:;
                sub_0f56b60();
                mf13 = 0;
            }
        } else {
            goto Lf56b3c;
        }
    }
    if (mf10 != 0) {
        sub_0f56d00();
        mf10 = 0;
    }
}
}

namespace at_f56d00 {
struct C_f56d00_1;
struct C_f56d00;
struct C_f56d00_2;
struct C_f56d00_3;
struct C_f56d00_4;
struct C_f56d00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f56d00_4* v9();
    char _8[0xf8];
    void* m100;
};
struct C_f56d00 {
    void f_f56d00();
    char _0[0x90];
    C_f56d00_1 m90;
    char _198[0x8];
    C_f56d00_1 m1a0;
    char _2a8[0x8];
    C_f56d00_1 m2b0;
    char _3b8[0x8];
    C_f56d00_1 m3c0;
    char _4c8[0x8];
    C_f56d00_1 m4d0;
    char _5d8[0x8];
    C_f56d00_1 m5e0;
    char _6e8[0x8];
    C_f56d00_1 m6f0;
    char _7f8[0x8];
    C_f56d00_1 m800;
    char _908[0x8];
    C_f56d00_1 m910;
    char _a18[0x8];
    C_f56d00_1 ma20;
    char _b28[0x10];
    float mb38;
    char _b3c[0x3cc];
    float mf08;
    unsigned mf0c;
    char _f10[0x2];
    unsigned char mf12;
};
struct C_f56d00_2 {
    char _0[0x30];
    float m30;
    unsigned m34;
    unsigned m38;
    char _3c[0x1c];
    unsigned char m58;
};
struct C_f56d00_3 {
    float m0;
    char _4[0x4];
    float m8;
    char _c[0x4];
};
struct C_f56d00_4 {
    char _0[0x18];
    C_f56d00_2* m18;
};
void lib_placedv_36(void*, void*) __asm__("placedv:36");
void C_f56d00::f_f56d00() {
    float s8_1;
    float s8_10;
    float s8_2;
    float s8_3;
    float s8_4;
    float s8_5;
    float s8_6;
    float s8_7;
    float s8_8;
    float s8_9;
    C_f56d00_1* x19_1;
    C_f56d00_1* x21_1;
    C_f56d00_1* x21_2;
    C_f56d00_1* x21_3;
    C_f56d00_1* x21_4;
    C_f56d00_1* x21_5;
    C_f56d00_1* x21_6;
    C_f56d00_1* x21_7;
    C_f56d00_1* x21_8;
    C_f56d00_2* x8_106;
    C_f56d00_2* x8_50;
    C_f56d00_2* x8_57;
    C_f56d00_2* x8_64;
    C_f56d00_2* x8_71;
    C_f56d00_2* x8_78;
    C_f56d00_2* x8_85;
    C_f56d00_2* x8_92;
    C_f56d00_2* x8_99;
    unsigned x9_12;
    unsigned x9_15;
    unsigned x9_18;
    unsigned x9_21;
    unsigned x9_24;
    unsigned x9_27;
    unsigned x9_3;
    unsigned x9_6;
    unsigned x9_9;
    C_f56d00_3 fr0;
    s8_1 = mb38;
    x19_1 = &ma20;
    if (mf12 == 0) {
Lf56d2c:;
        x21_1 = &m910;
    } else {
        x21_1 = x19_1;
        if (mf0c != 8) {
            goto Lf56d2c;
        }
    }
    if (!((unsigned long)x21_1->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56d54:;
            x21_2 = &m800;
        } else {
Lf56f00:;
            x21_2 = x19_1;
            if (mf0c != 7) {
                goto Lf56d54;
            }
        }
    } else {
        put<36>(&fr0, x21_1->m100);
        s8_2 = s8_1 - (fr0.m8 - fr0.m0);
        x8_50 = x21_1->v9()->m18;
        x9_3 = x8_50->m58 | 16;
        x8_50->m30 = s8_2;
        x8_50->m34 = 0;
        x8_50->m38 = 0;
        x8_50->m58 = x9_3;
        s8_1 = s8_2 - mf08;
        if (mf12 != 0) {
            goto Lf56f00;
        }
        goto Lf56d54;
    }
    if (!((unsigned long)x21_2->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56d7c:;
            x21_3 = &m6f0;
        } else {
Lf56f70:;
            x21_3 = x19_1;
            if (mf0c != 6) {
                goto Lf56d7c;
            }
        }
    } else {
        put<36>(&fr0, x21_2->m100);
        s8_3 = s8_1 - (fr0.m8 - fr0.m0);
        x8_57 = x21_2->v9()->m18;
        x9_6 = x8_57->m58 | 16;
        x8_57->m30 = s8_3;
        x8_57->m34 = 0;
        x8_57->m38 = 0;
        x8_57->m58 = x9_6;
        s8_1 = s8_3 - mf08;
        if (mf12 != 0) {
            goto Lf56f70;
        }
        goto Lf56d7c;
    }
    if (!((unsigned long)x21_3->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56da4:;
            x21_4 = &m5e0;
        } else {
Lf56fe0:;
            x21_4 = x19_1;
            if (mf0c != 5) {
                goto Lf56da4;
            }
        }
    } else {
        put<36>(&fr0, x21_3->m100);
        s8_4 = s8_1 - (fr0.m8 - fr0.m0);
        x8_64 = x21_3->v9()->m18;
        x9_9 = x8_64->m58 | 16;
        x8_64->m30 = s8_4;
        x8_64->m34 = 0;
        x8_64->m38 = 0;
        x8_64->m58 = x9_9;
        s8_1 = s8_4 - mf08;
        if (mf12 != 0) {
            goto Lf56fe0;
        }
        goto Lf56da4;
    }
    if (!((unsigned long)x21_4->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56dcc:;
            x21_5 = &m4d0;
        } else {
Lf57050:;
            x21_5 = x19_1;
            if (mf0c != 4) {
                goto Lf56dcc;
            }
        }
    } else {
        put<36>(&fr0, x21_4->m100);
        s8_5 = s8_1 - (fr0.m8 - fr0.m0);
        x8_71 = x21_4->v9()->m18;
        x9_12 = x8_71->m58 | 16;
        x8_71->m30 = s8_5;
        x8_71->m34 = 0;
        x8_71->m38 = 0;
        x8_71->m58 = x9_12;
        s8_1 = s8_5 - mf08;
        if (mf12 != 0) {
            goto Lf57050;
        }
        goto Lf56dcc;
    }
    if (!((unsigned long)x21_5->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56df4:;
            x21_6 = &m3c0;
        } else {
Lf570c0:;
            x21_6 = x19_1;
            if (mf0c != 3) {
                goto Lf56df4;
            }
        }
    } else {
        put<36>(&fr0, x21_5->m100);
        s8_6 = s8_1 - (fr0.m8 - fr0.m0);
        x8_78 = x21_5->v9()->m18;
        x9_15 = x8_78->m58 | 16;
        x8_78->m30 = s8_6;
        x8_78->m34 = 0;
        x8_78->m38 = 0;
        x8_78->m58 = x9_15;
        s8_1 = s8_6 - mf08;
        if (mf12 != 0) {
            goto Lf570c0;
        }
        goto Lf56df4;
    }
    if (!((unsigned long)x21_6->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56e1c:;
            x21_7 = &m2b0;
        } else {
Lf57130:;
            x21_7 = x19_1;
            if (mf0c != 2) {
                goto Lf56e1c;
            }
        }
    } else {
        put<36>(&fr0, x21_6->m100);
        s8_7 = s8_1 - (fr0.m8 - fr0.m0);
        x8_85 = x21_6->v9()->m18;
        x9_18 = x8_85->m58 | 16;
        x8_85->m30 = s8_7;
        x8_85->m34 = 0;
        x8_85->m38 = 0;
        x8_85->m58 = x9_18;
        s8_1 = s8_7 - mf08;
        if (mf12 != 0) {
            goto Lf57130;
        }
        goto Lf56e1c;
    }
    if (!((unsigned long)x21_7->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56e44:;
            x21_8 = &m1a0;
        } else {
Lf571a0:;
            x21_8 = x19_1;
            if (mf0c != 1) {
                goto Lf56e44;
            }
        }
    } else {
        put<36>(&fr0, x21_7->m100);
        s8_8 = s8_1 - (fr0.m8 - fr0.m0);
        x8_92 = x21_7->v9()->m18;
        x9_21 = x8_92->m58 | 16;
        x8_92->m30 = s8_8;
        x8_92->m34 = 0;
        x8_92->m38 = 0;
        x8_92->m58 = x9_21;
        s8_1 = s8_8 - mf08;
        if (mf12 != 0) {
            goto Lf571a0;
        }
        goto Lf56e44;
    }
    if (!((unsigned long)x21_8->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf56e6c:;
            x19_1 = &m90;
        } else {
Lf57210:;
            if (mf0c != 0) {
                goto Lf56e6c;
            }
        }
    } else {
        put<36>(&fr0, x21_8->m100);
        s8_9 = s8_1 - (fr0.m8 - fr0.m0);
        x8_99 = x21_8->v9()->m18;
        x9_24 = x8_99->m58 | 16;
        x8_99->m30 = s8_9;
        x8_99->m34 = 0;
        x8_99->m38 = 0;
        x8_99->m58 = x9_24;
        s8_1 = s8_9 - mf08;
        if (mf12 != 0) {
            goto Lf57210;
        }
        goto Lf56e6c;
    }
    if ((unsigned long)x19_1->v9()->m18->m58 >> 0 & 1) {
        put<36>(&fr0, x19_1->m100);
        s8_10 = s8_1 - (fr0.m8 - fr0.m0);
        x8_106 = x19_1->v9()->m18;
        x9_27 = x8_106->m58 | 16;
        x8_106->m30 = s8_10;
        x8_106->m34 = 0;
        x8_106->m38 = 0;
        x8_106->m58 = x9_27;
    }
}
}

namespace at_f57bb0 {
struct C_f57bb0_1;
struct C_f57bb0;
struct C_f57bb0_2;
struct C_f57bb0_3;
struct C_f57bb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f57bb0_3* v9();
};
struct C_f57bb0 {
    void f_f57bb0();
    char _0[0x90];
    C_f57bb0_1 m90;
    char _98[0x108];
    C_f57bb0_1 m1a0;
    char _1a8[0x108];
    C_f57bb0_1 m2b0;
    char _2b8[0x108];
    C_f57bb0_1 m3c0;
    char _3c8[0x108];
    C_f57bb0_1 m4d0;
    char _4d8[0x108];
    C_f57bb0_1 m5e0;
    char _5e8[0x108];
    C_f57bb0_1 m6f0;
    char _6f8[0x108];
    C_f57bb0_1 m800;
    char _808[0x108];
    C_f57bb0_1 m910;
    char _918[0x108];
    C_f57bb0_1 ma20;
    char _a28[0x4e4];
    unsigned mf0c;
    unsigned char mf10;
    char _f11[0x1];
    unsigned char mf12;
};
struct C_f57bb0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f57bb0_3 {
    char _0[0x18];
    C_f57bb0_2* m18;
};
void C_f57bb0::f_f57bb0() {
    C_f57bb0_1* x20_1;
    C_f57bb0_1* x21_1;
    C_f57bb0_1* x21_2;
    C_f57bb0_1* x21_3;
    C_f57bb0_1* x21_4;
    C_f57bb0_1* x21_5;
    C_f57bb0_1* x21_6;
    C_f57bb0_1* x21_7;
    C_f57bb0_1* x21_8;
    C_f57bb0_2* x8_48;
    C_f57bb0_2* x8_54;
    C_f57bb0_2* x8_60;
    C_f57bb0_2* x8_66;
    C_f57bb0_2* x8_72;
    C_f57bb0_2* x8_78;
    C_f57bb0_2* x8_84;
    C_f57bb0_2* x8_90;
    C_f57bb0_2* x8_96;
    x20_1 = &ma20;
    if (mf12 == 0) {
Lf57bd0:;
        x21_1 = &m90;
    } else {
        x21_1 = x20_1;
        if (mf0c != 0) {
            goto Lf57bd0;
        }
    }
    if (!((unsigned long)x21_1->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57bf8:;
            x21_2 = &m1a0;
        } else {
Lf57d70:;
            x21_2 = x20_1;
            if (mf0c != 1) {
                goto Lf57bf8;
            }
        }
    } else {
        x8_48 = x21_1->v9()->m18;
        x8_48->m58 = x8_48->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57d70;
        }
        goto Lf57bf8;
    }
    if (!((unsigned long)x21_2->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57c20:;
            x21_3 = &m2b0;
        } else {
Lf57db4:;
            x21_3 = x20_1;
            if (mf0c != 2) {
                goto Lf57c20;
            }
        }
    } else {
        x8_54 = x21_2->v9()->m18;
        x8_54->m58 = x8_54->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57db4;
        }
        goto Lf57c20;
    }
    if (!((unsigned long)x21_3->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57c48:;
            x21_4 = &m3c0;
        } else {
Lf57df8:;
            x21_4 = x20_1;
            if (mf0c != 3) {
                goto Lf57c48;
            }
        }
    } else {
        x8_60 = x21_3->v9()->m18;
        x8_60->m58 = x8_60->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57df8;
        }
        goto Lf57c48;
    }
    if (!((unsigned long)x21_4->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57c70:;
            x21_5 = &m4d0;
        } else {
Lf57e3c:;
            x21_5 = x20_1;
            if (mf0c != 4) {
                goto Lf57c70;
            }
        }
    } else {
        x8_66 = x21_4->v9()->m18;
        x8_66->m58 = x8_66->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57e3c;
        }
        goto Lf57c70;
    }
    if (!((unsigned long)x21_5->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57c98:;
            x21_6 = &m5e0;
        } else {
Lf57e80:;
            x21_6 = x20_1;
            if (mf0c != 5) {
                goto Lf57c98;
            }
        }
    } else {
        x8_72 = x21_5->v9()->m18;
        x8_72->m58 = x8_72->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57e80;
        }
        goto Lf57c98;
    }
    if (!((unsigned long)x21_6->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57cc0:;
            x21_7 = &m6f0;
        } else {
Lf57ec4:;
            x21_7 = x20_1;
            if (mf0c != 6) {
                goto Lf57cc0;
            }
        }
    } else {
        x8_78 = x21_6->v9()->m18;
        x8_78->m58 = x8_78->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57ec4;
        }
        goto Lf57cc0;
    }
    if (!((unsigned long)x21_7->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57ce8:;
            x21_8 = &m800;
        } else {
Lf57f08:;
            x21_8 = x20_1;
            if (mf0c != 7) {
                goto Lf57ce8;
            }
        }
    } else {
        x8_84 = x21_7->v9()->m18;
        x8_84->m58 = x8_84->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57f08;
        }
        goto Lf57ce8;
    }
    if (!((unsigned long)x21_8->v9()->m18->m58 >> 0 & 1)) {
        if (mf12 == 0) {
Lf57d10:;
            x20_1 = &m910;
        } else {
Lf57f4c:;
            if (mf0c != 8) {
                goto Lf57d10;
            }
        }
    } else {
        x8_90 = x21_8->v9()->m18;
        x8_90->m58 = x8_90->m58 & 254;
        mf10 = 1;
        if (mf12 != 0) {
            goto Lf57f4c;
        }
        goto Lf57d10;
    }
    if ((unsigned long)x20_1->v9()->m18->m58 >> 0 & 1) {
        x8_96 = x20_1->v9()->m18;
        x8_96->m58 = x8_96->m58 & 254;
        mf10 = 1;
    }
}
}

namespace at_f58220 {
struct C_f58220_1;
struct C_f58220;
struct C_f58220_1 {
    void sub_0f58810();
};
struct C_f58220 {
    void f_f58220();
    char _0[0xa20];
    C_f58220_1 ma20;
    char _a21[0x4f0];
    unsigned char mf11;
    unsigned char mf12;
    unsigned char mf13;
};
void C_f58220::f_f58220() {
    if (mf11 != 0 && mf12 != 0 && mf13 == 0) {
        ma20.sub_0f58810();
        mf13 = 1;
    }
}
}

namespace at_f58520 {
struct C_f58520;
struct C_f58520_1;
struct C_f58520_2;
struct C_f58520 {
    void f_f58520();
    char _0[0xd0];
    C_f58520_1* md0;
    char _d8[0x10];
    C_f58520_2* me8;
};
struct C_f58520_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
    char _25[0x17];
    float m3c;
};
struct C_f58520_2 {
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
void C_f58520::f_f58520() {
    C_f58520_1* x8_1 = md0;
    if (!x8_1 || x8_1->m24 == 0 || x8_1->m20 != (float)(x8_1->sub_114c910() & 65535)) {
        return;
    }
    C_f58520_1* x0_3 = md0;
    if (x0_3->m3c >= 0.0f) {
        x0_3->v4(0);
        C_f58520_2* x0_4 = me8;
        x0_4->v4(1);
        me8->v24(1.0f);
        return;
    }
}
}

namespace at_f585e0 {
struct C_f585e0;
struct C_f585e0_1;
struct C_f585e0_2;
struct C_f585e0_3;
struct C_f585e0 {
    void f_f585e0();
    char _0[0xc0];
    void* mc0;
    Owner* mc8;
    C_f585e0_3* md0;
    void* md8;
    Owner* me0;
    C_f585e0_3* me8;
};
struct C_f585e0_1 {
    void* m0;
    Owner* m8;
    C_f585e0_3* m10;
};
struct C_f585e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_f585e0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16ba698;
extern char data_16d60ac;
void C_f585e0::f_f585e0() {
    C_f585e0_1 fr18;
    C_f585e0_2 fr8;
    fr8.m0 = &data_16d60ac;
    fr8.m8 = 14;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = mc8;
    mc0 = x8_6;
    mc8 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16ba698;
    fr8.m8 = 13;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_15 = fr18.m0;
    Owner* x9_6 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_3 = me0;
    md8 = x8_15;
    me0 = x9_6;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    md0->v4(0);
    me8->v4(0);
}
}

namespace at_f587a0 {
struct C_f587a0;
struct C_f587a0_1;
struct C_f587a0_2;
struct C_f587a0 {
    void f_f587a0();
    char _0[0xd0];
    C_f587a0_1* md0;
    char _d8[0x10];
    C_f587a0_2* me8;
    char _f0[0x19];
    unsigned char m109;
};
struct C_f587a0_1 {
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
struct C_f587a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f587a0::f_f587a0() {
    C_f587a0_1* x0_1 = md0;
    if (x0_1 && m109 == 0) {
        x0_1->v4(1);
        me8->v4(0);
        md0->v24(1.0f);
        m109 = 1;
    }
}
}

namespace at_f58810 {
struct C_f58810;
struct C_f58810_1;
struct C_f58810_2;
struct C_f58810 {
    void f_f58810();
    char _0[0xd0];
    C_f58810_1* md0;
    char _d8[0x10];
    C_f58810_2* me8;
    char _f0[0x19];
    unsigned char m109;
};
struct C_f58810_1 {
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
struct C_f58810_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f58810::f_f58810() {
    C_f58810_1* x0_1 = md0;
    if (x0_1 && m109 != 0) {
        x0_1->v4(1);
        me8->v4(0);
        md0->v24(-1.0f);
        m109 = 0;
    }
}
}

namespace at_f58b00 {
struct C_f58b00;
struct C_f58b00_1;
struct C_f58b00_2;
struct C_f58b00_3;
struct C_f58b00 {
    void f_f58b00();
    char _0[0xa0];
    C_f58b00_1* ma0;
    char _a8[0x10];
    C_f58b00_2* mb8;
    char _c0[0x10];
    C_f58b00_3* md0;
};
struct C_f58b00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
struct C_f58b00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
struct C_f58b00_3 {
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
void C_f58b00::f_f58b00() {
    C_f58b00_1* x0_1 = ma0;
    if (x0_1->m24 != 0 || mb8->m24 != 0) {
        x0_1->v4(0);
        mb8->v4(0);
        md0->v4(1);
        md0->v24(1.0f);
        return;
    }
}
}

namespace at_f58b90 {
struct C_f58b90;
struct C_f58b90_1;
struct C_f58b90_2;
struct C_f58b90_3;
struct C_f58b90 {
    void f_f58b90();
    char _0[0xa0];
    C_f58b90_1* ma0;
    char _a8[0x10];
    C_f58b90_2* mb8;
    char _c0[0x10];
    C_f58b90_3* md0;
};
struct C_f58b90_1 {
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
struct C_f58b90_2 {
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
struct C_f58b90_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
void C_f58b90::f_f58b90() {
    if (md0->m24 == 0) {
        return;
    }
    ma0->v4(1);
    mb8->v4(1);
    md0->v4(0);
    ma0->v24(1.0f);
    mb8->v24(1.0f);
}
}

namespace at_f594b0 {
struct C_f594b0;
struct C_f594b0_1;
struct C_f594b0_2;
struct C_f594b0 {
    void f_f594b0();
    char _0[0xa0];
    C_f594b0_1* ma0;
    char _a8[0x10];
    C_f594b0_2* mb8;
};
struct C_f594b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f594b0_2 {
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
void C_f594b0::f_f594b0() {
    C_f594b0_1* x0_1 = ma0;
    if (x0_1->m24 != 0) {
        float s8_1 = x0_1->m20;
        float s0_1 = (float)(x0_1->sub_114c910() & 65535);
        if (s8_1 == s0_1) {
            ma0->v4(0, s0_1);
            mb8->v4(1);
            mb8->v24(1.0f);
            return;
        }
        return;
    }
}
}

namespace at_f595d0 {
struct C_f595d0;
struct C_f595d0_1;
struct C_f595d0_2;
struct C_f595d0_3;
struct C_f595d0 {
    void f_f595d0();
    char _0[0xa0];
    C_f595d0_1* ma0;
    char _a8[0x10];
    C_f595d0_2* mb8;
    char _c0[0x10];
    C_f595d0_3* md0;
};
struct C_f595d0_1 {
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
struct C_f595d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f595d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
void C_f595d0::f_f595d0() {
    if (md0->m24 != 0) {
        ma0->v4(1);
        mb8->v4(0);
        md0->v4(0);
        ma0->v24(1.0f);
        return;
    }
}
}

namespace at_f59650 {
struct C_f59650;
struct C_f59650_1;
struct C_f59650_2;
struct C_f59650_3;
struct C_f59650_4;
struct C_f59650_5;
struct C_f59650_6;
struct C_f59650_7;
struct C_f59650_8;
struct C_f59650_9;
struct C_f59650_10;
struct C_f59650_11;
struct C_f59650_12;
struct C_f59650_13;
struct C_f59650 {
    void sub_0e5ada0() noexcept;
    void f_f59650() noexcept;
    void* m0;
    char _8[0x90];
    C_f59650_6* m98;
    char _a0[0x10];
    C_f59650_13* mb0;
    char _b8[0x10];
    C_f59650_12* mc8;
    char _d0[0x10];
    C_f59650_11* me0;
    C_f59650_5* me8;
    char _f0[0x8];
    C_f59650_10* mf8;
    C_f59650_9* m100;
    C_f59650_1* m108;
    C_f59650_8* m110;
    C_f59650_3* m118;
    C_f59650_7* m120;
};
struct C_f59650_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f59650_2* v9();
};
struct C_f59650_2 {
    char _0[0x18];
    void* m18;
};
struct C_f59650_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f59650_4* v9();
};
struct C_f59650_4 {
    char _0[0x18];
    void* m18;
};
struct C_f59650_5 {
    void sub_1166d10(void*);
};
struct C_f59650_6 {
    void sub_0e88890() noexcept;
};
struct C_f59650_7 {
    void sub_0f59ee0() noexcept;
};
struct C_f59650_8 {
    void sub_0f59ee0() noexcept;
};
struct C_f59650_9 {
    void sub_1166d10(void*);
};
struct C_f59650_10 {
    void sub_0e88830() noexcept;
};
struct C_f59650_11 {
    void sub_0e88830() noexcept;
};
struct C_f59650_12 {
    void sub_0e88890() noexcept;
};
struct C_f59650_13 {
    void sub_0e88890() noexcept;
};
extern char data_1c2e800;
void C_f59650::f_f59650() noexcept {
    C_f59650_1* x0_1;
    C_f59650_2* x0_2;
    C_f59650_3* x0_4;
    C_f59650_4* x0_5;
    C_f59650_5* x20_1;
    C_f59650_6* x20_10;
    C_f59650_7* x20_11;
    C_f59650_8* x20_2;
    C_f59650_9* x20_3;
    C_f59650_7* x20_4;
    C_f59650_8* x20_5;
    C_f59650_10* x20_6;
    C_f59650_11* x20_7;
    C_f59650_12* x20_8;
    C_f59650_13* x20_9;
    auto cw_ = [&]() INLINE {
        m120->sub_0f59ee0();
        m110->sub_0f59ee0();
        mf8->sub_0e88830();
        me0->sub_0e88830();
        mc8->sub_0e88890();
        mb0->sub_0e88890();
        m98->sub_0e88890();
        sub_0e5ada0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = &data_1c2e800;
    x0_1 = m108;
    if (x0_1) {
        x20_1 = me8;
        cw.on = true;
        x0_2 = x0_1->v9();
        cw.on = false;
        cw.on = true;
        x20_1->sub_1166d10(x0_2->m18);
        cw.on = false;
        m108 = nullptr;
        x20_2 = m110;
        m110 = nullptr;
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    }
    x0_4 = m118;
    if (!x0_4) {
tail4:;
        x20_11 = m120;
        if (x20_11) {
            ((Owner*)x20_11)->__release_shared();
        }
    } else {
        x20_3 = m100;
        cw.on = true;
        x0_5 = x0_4->v9();
        cw.on = false;
        cw.on = true;
        x20_3->sub_1166d10(x0_5->m18);
        cw.on = false;
        m118 = nullptr;
        x20_4 = m120;
        m120 = nullptr;
        if (x20_4) {
            ((Owner*)x20_4)->__release_shared();
            goto tail4;
        }
    }
    x20_5 = m110;
    if (x20_5) {
        ((Owner*)x20_5)->__release_shared();
    }
    x20_6 = mf8;
    if (x20_6) {
        ((Owner*)x20_6)->__release_shared();
    }
    x20_7 = me0;
    if (x20_7) {
        ((Owner*)x20_7)->__release_shared();
    }
    x20_8 = mc8;
    if (x20_8) {
        ((Owner*)x20_8)->__release_shared();
    }
    x20_9 = mb0;
    if (x20_9) {
        ((Owner*)x20_9)->__release_shared();
    }
    x20_10 = m98;
    if (x20_10) {
        ((Owner*)x20_10)->__release_shared();
    }
    sub_0e5ada0();
}
}

namespace at_f599b0 {
struct C_f599b0;
struct C_f599b0_1;
struct C_f599b0_2;
struct C_f599b0_3;
struct C_f599b0_4;
struct C_f599b0_5;
struct C_f599b0 {
    void f_f599b0();
    char _0[0x90];
    void* m90;
    Owner* m98;
    C_f599b0_1* ma0;
    void* ma8;
    Owner* mb0;
    C_f599b0_1* mb8;
    void* mc0;
    Owner* mc8;
    C_f599b0_1* md0;
    void* md8;
    Owner* me0;
    C_f599b0_1* me8;
    void* mf0;
    Owner* mf8;
    C_f599b0_1* m100;
};
struct C_f599b0_1 {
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
struct C_f599b0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f599b0_3 {
    void sub_0e7ff40(void*, void*, unsigned);
    char _0[0x8];
    Owner* m8;
    C_f599b0_2* m10;
};
struct C_f599b0_4 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    C_f599b0_1* m10;
};
struct C_f599b0_5 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16b8a37;
extern char data_16cd5a6;
extern char data_16cd5b1;
extern char data_16d1009;
extern char data_16d94cc;
extern char data_16d9501;
extern char data_16ea802;
void C_f599b0::f_f599b0() {
    C_f599b0_1* x0_8;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x20_1;
    Owner* x20_10;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    C_f599b0_2* x8_1;
    void* x8_14;
    void* x8_23;
    void* x8_27;
    void* x8_31;
    void* x8_5;
    Owner* x9_12;
    Owner* x9_15;
    Owner* x9_18;
    Owner* x9_4;
    Owner* x9_8;
    C_f599b0_3 fr28;
    C_f599b0_4 fr10;
    C_f599b0_5 fr0;
    fr28.sub_0e7ff40(this, &data_16d1009, 16);
    x8_1 = fr28.m10;
    x8_1->m58 = x8_1->m58 & 254;
    fr0.m0 = &data_16b8a37;
    fr0.m8 = 9;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_12e = fr28.m8;
        if (x20_12e) {
            x20_12e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    put<11, unsigned long>(&fr10, this, (unsigned long)&fr0);
    x8_5 = fr10.m0;
    x9_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_1 = m98;
    m90 = x8_5;
    m98 = x9_4;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = fr10.m8;
    ma0 = fr10.m10;
    fr10.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.m0 = &data_16cd5a6;
    fr0.m8 = 10;
    {
    auto c47_ = [&]() INLINE {
    };
    Guard<decltype(c47_)> c47{c47_, true};
    put<11, unsigned long>(&fr10, this, (unsigned long)&fr0);
    c47.on = false;
    }
    x8_14 = fr10.m0;
    x9_8 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_3 = mb0;
    ma8 = x8_14;
    mb0 = x9_8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr10.m8;
    mb8 = fr10.m10;
    fr10.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr0.m0 = &data_16d94cc;
    fr0.m8 = 10;
    {
    auto c48_ = [&]() INLINE {
    };
    Guard<decltype(c48_)> c48{c48_, true};
    put<11, unsigned long>(&fr10, this, (unsigned long)&fr0);
    c48.on = false;
    }
    x8_23 = fr10.m0;
    x9_12 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_5 = mc8;
    mc0 = x8_23;
    mc8 = x9_12;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr10.m8;
    md0 = fr10.m10;
    fr10.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    {
    auto c49_ = [&]() INLINE {
    };
    Guard<decltype(c49_)> c49{c49_, true};
    fr10.sub_0e7ff40(this, &data_16cd5b1, 11);
    c49.on = false;
    }
    x8_27 = fr10.m0;
    x9_15 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_7 = me0;
    md8 = x8_27;
    me0 = x9_15;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr10.m8;
    me8 = fr10.m10;
    fr10.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    {
    auto c50_ = [&]() INLINE {
    };
    Guard<decltype(c50_)> c50{c50_, true};
    fr10.sub_0e7ff40(this, &data_16ea802, 11);
    c50.on = false;
    }
    x8_31 = fr10.m0;
    x9_18 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_9 = mf8;
    mf0 = x8_31;
    mf8 = x9_18;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr10.m8;
    m100 = fr10.m10;
    fr10.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr0.m0 = &data_16d9501;
    fr0.m8 = 4;
    {
    auto c51_ = [&]() INLINE {
    };
    Guard<decltype(c51_)> c51{c51_, true};
    put<11, unsigned long>(&fr10, this, (unsigned long)&fr0);
    c51.on = false;
    }
    x0_8 = fr10.m10;
    {
    auto c52_ = [&]() INLINE {
        Owner* x20_11e = fr10.m8;
        if (x20_11e) {
            x20_11e->__release_shared();
        }
    };
    Guard<decltype(c52_)> c52{c52_, true};
    x0_8->v24(1.0f);
    c52.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr28.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_f59f40 {
struct C_f59f40;
struct C_f59f40_1;
struct C_f59f40_2;
struct C_f59f40_3;
struct C_f59f40_4;
struct C_f59f40 {
    void f_f59f40(C_f59f40_3* x1, C_f59f40_4* x2);
    char _0[0xe8];
    void* me8;
    char _f0[0x10];
    void* m100;
    C_f59f40_1* m108;
    Owner* m110;
    C_f59f40_2* m118;
    Owner* m120;
};
struct C_f59f40_1 {
    void sub_0e59e10(void*, void*);
};
struct C_f59f40_2 {
    void sub_0e59e10(void*, void*);
};
struct C_f59f40_3 {
    C_f59f40_1* m0;
    Owner* m8;
};
struct C_f59f40_4 {
    C_f59f40_2* m0;
    Owner* m8;
};
void C_f59f40::f_f59f40(C_f59f40_3* x1, C_f59f40_4* x2) {
    C_f59f40_1* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m110;
    m108 = x9_1;
    m110 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    C_f59f40_2* x9_2 = x2->m0;
    Owner* x8_2 = x2->m8;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x20_2 = m120;
    m118 = x9_2;
    m120 = x8_2;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m108->sub_0e59e10(this, me8);
    m118->sub_0e59e10(this, m100);
}
}

namespace at_f5a050 {
struct C_f5a050;
struct C_f5a050_1;
struct C_f5a050_2;
struct C_f5a050 {
    void f_f5a050();
    char _0[0x108];
    C_f5a050_1* m108;
    Owner* m110;
    C_f5a050_2* m118;
    Owner* m120;
};
struct C_f5a050_1 {
    void sub_0e59b90();
};
struct C_f5a050_2 {
    void sub_0e59b90();
};
void C_f5a050::f_f5a050() {
    m108->sub_0e59b90();
    m118->sub_0e59b90();
    m108 = nullptr;
    Owner* x20_1 = m110;
    m110 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m118 = nullptr;
    Owner* x20_2 = m120;
    m120 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_f5ad20 {
struct C_f5ad20;
struct C_f5ad20_1;
struct C_f5ad20_2;
struct C_f5ad20 {
    void f_f5ad20(unsigned p1);
    char _0[0xa0];
    C_f5ad20_1* ma0;
    char _a8[0x10];
    C_f5ad20_2* mb8;
    char _c0[0x1cc];
    unsigned char m28c;
};
struct C_f5ad20_1 {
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
struct C_f5ad20_2 {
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
void C_f5ad20::f_f5ad20(unsigned p1) {
    if (m28c != 0) {
        ma0->v4(0);
        mb8->v4(1);
        mb8->v24(1.0f);
        if (p1 >> 0 & 1) {
            ma0->v29();
        }
        m28c = 0;
    }
}
}

namespace at_f5b260 {
struct C_f5b260;
struct C_f5b260_1;
struct C_f5b260_2;
struct C_f5b260_3;
struct C_f5b260 {
    void f_f5b260(unsigned p1);
    char _0[0x130];
    C_f5b260_1* m130;
    char _138[0x10];
    C_f5b260_2* m148;
    char _150[0x10];
    C_f5b260_3* m160;
    char _168[0x120];
    unsigned m288;
};
struct C_f5b260_1 {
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
struct C_f5b260_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
struct C_f5b260_3 {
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
    virtual void v26(float, float);
};
void C_f5b260::f_f5b260(unsigned p1) {
    unsigned long x1 = p1;
    m288 = (unsigned)x1;
    m130->v4(1);
    m148->v4(0);
    m130->v24(1.0f);
    float s1_1 = -1.0f;
    m160->v26((float)(unsigned)x1 + s1_1, s1_1);
}
}

namespace at_f5b2e0 {
struct C_f5b2e0;
struct C_f5b2e0_1;
struct C_f5b2e0_2;
struct C_f5b2e0 {
    void f_f5b2e0();
    char _0[0x130];
    C_f5b2e0_1* m130;
    char _138[0x10];
    C_f5b2e0_2* m148;
    char _150[0x138];
    unsigned m288;
};
struct C_f5b2e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f5b2e0_2 {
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
void C_f5b2e0::f_f5b2e0() {
    if (m288 != 0) {
        m288 = 0;
        m130->v4(0);
        m148->v4(1);
        m148->v24(1.0f);
        return;
    }
}
}

namespace at_f5b350 {
struct C_f5b350;
struct C_f5b350_1;
struct C_f5b350_2;
struct C_f5b350 {
    void f_f5b350(unsigned p1);
    char _0[0xa0];
    C_f5b350_1* ma0;
    char _a8[0x10];
    C_f5b350_2* mb8;
    char _c0[0x1cc];
    unsigned char m28c;
};
struct C_f5b350_1 {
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
};
struct C_f5b350_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f5b350::f_f5b350(unsigned p1) {
    if (m28c != 0) {
        return;
    }
    ma0->v4(1);
    mb8->v4(0);
    ma0->v24(1.0f);
    if (p1 >> 0 & 1) {
        ma0->v29();
    }
    m28c = 1;
}
}

namespace at_f5b4c0 {
struct C_f5b4c0;
struct C_f5b4c0_1;
struct C_f5b4c0_2;
struct C_f5b4c0_3;
struct C_f5b4c0_4;
struct C_f5b4c0_5;
struct C_f5b4c0_6;
struct C_f5b4c0 {
    void f_f5b4c0();
    char _0[0x90];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
    float mc0;
};
struct C_f5b4c0_1 {
    void sub_10db040(void*, void*);
};
struct C_f5b4c0_2 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f5b4c0_3 {
    void* m0;
    unsigned long m8;
};
struct C_f5b4c0_4 {
    void sub_0ecc6e0();
};
struct C_f5b4c0_5 {
    C_f5b4c0_1* m0;
};
struct C_f5b4c0_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16bdd3b;
extern char data_16e01b4;
extern char data_1b50000;
extern C_f5b4c0_4 data_1c971c0;
extern __attribute__((aligned(8))) C_f5b4c0_5 data_1c972c8;
extern C_f5b4c0_6 data_1cab1d8;
void C_f5b4c0::f_f5b4c0() {
    void* x1_1;
    C_f5b4c0_1* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x2_1;
    void* x8_11;
    void* x8_15;
    Owner* x9_2;
    Owner* x9_5;
    C_f5b4c0_2 fr18;
    C_f5b4c0_3 fr8;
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
    x1_1 = fr18.m0;
    x2_1 = fr18.m8;
    x20_1->sub_10db040(x1_1, x2_1);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16bdd3b;
    fr8.m8 = 8;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_11 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = m98;
    m90 = x8_11;
    m98 = x9_2;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr18.sub_0e7ff40(this, &data_16e01b4, 12);
    x8_15 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = mb0;
    ma8 = x8_15;
    mb0 = x9_5;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    mc0 = 0.125f;
}
}

namespace at_f5be80 {
struct C_f5be80_1;
struct C_f5be80_2;
struct C_f5be80;
struct C_f5be80_1 {
    void sub_0f5bed0();
};
struct C_f5be80_2 {
    void sub_0f5bf20();
};
struct C_f5be80 {
    void sub_0f5bf90();
    void f_f5be80();
    char _0[0x70];
    unsigned char m70;
    char _71[0x9f];
    C_f5be80_1 m110;
    char _111[0x16f];
    C_f5be80_2 m280;
    char _281[0x297];
    unsigned char m518;
};
void C_f5be80::f_f5be80() {
    if (m70 != 0) {
        m110.sub_0f5bed0();
        m280.sub_0f5bf20();
        if (m518 != 0) {
            return;
        }
        sub_0f5bf90();
        return;
    }
}
}

namespace at_f5c330 {
struct C_f5c330;
struct C_f5c330_1;
struct C_f5c330_2;
struct C_f5c330_3;
struct C_f5c330_4;
struct C_f5c330_5;
struct C_f5c330_6;
struct C_f5c330 {
    void f_f5c330(C_f5c330_3* x1);
    char _0[0x8];
    C_f5c330_1* m8;
};
struct C_f5c330_1 {
    char _0[0x518];
    unsigned char m518;
};
struct C_f5c330_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f5c330_3 {
    C_f5c330_4* m0;
};
struct C_f5c330_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f5c330_5* v9(void*);
    char _8[0xe0];
    C_f5c330_2* me8;
};
struct C_f5c330_5 {
    char _0[0x18];
    C_f5c330_6* m18;
};
struct C_f5c330_6 {
    char _0[0x59];
    unsigned char m59;
};
void C_f5c330::f_f5c330(C_f5c330_3* x1) {
    C_f5c330_1* x20_1 = m8;
    if (x1->m0->v9(x1)->m18->m59 != 0) {
        C_f5c330_2* x8_6 = x1->m0->me8;
        x8_6->m58 = x20_1->m518 | x8_6->m58 & 254;
    }
}
}

namespace at_f5ca90 {
struct C_f5ca90_2;
struct C_f5ca90;
struct C_f5ca90_1;
struct C_f5ca90_2 {
    void sub_0f5c390(unsigned);
};
struct C_f5ca90 {
    void f_f5ca90();
    char _0[0xa0];
    C_f5ca90_1* ma0;
    char _a8[0x68];
    C_f5ca90_2 m110;
};
struct C_f5ca90_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f5ca90::f_f5ca90() {
    C_f5ca90_1* x0_1 = ma0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m110.sub_0f5c390(2);
        return;
    }
}
}

namespace at_f5d0f0 {
struct C_f5d0f0_6;
struct C_f5d0f0;
struct C_f5d0f0_1;
struct C_f5d0f0_2;
struct C_f5d0f0_3;
struct C_f5d0f0_4;
struct C_f5d0f0_5;
struct C_f5d0f0_6 {
    void sub_0f5c390(unsigned);
};
struct C_f5d0f0 {
    void f_f5d0f0();
    char _0[0x110];
    C_f5d0f0_6 m110;
};
struct C_f5d0f0_1 {
    void sub_07f2060();
};
struct C_f5d0f0_2 {
    char _0[0x8d];
    unsigned char m8d;
};
struct C_f5d0f0_3 {
    void sub_07f1e00();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_f5d0f0_2* m18;
    C_f5d0f0_1* m20;
};
struct C_f5d0f0_4 {
    void sub_0ecc6e0();
};
struct C_f5d0f0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbceb8;
extern C_f5d0f0_4 data_1c971c0;
extern C_f5d0f0_5 data_1cab1d8;
void C_f5d0f0::f_f5d0f0() {
    C_f5d0f0_1* x0_2;
    C_f5d0f0_1* x0_4;
    unsigned x20_1;
    C_f5d0f0_2* x8_4;
    C_f5d0f0_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n6;
    }
Lf5d114:;
    fr8.sub_07f1e00();
    x8_4 = fr8.m18;
    if (!x8_4) {
        goto Lf5d14c;
    }
n2:;
    x0_2 = fr8.m20;
    if (!x0_2) {
        goto Lf5d140;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
Lf5d140:;
    x20_1 = x8_4->m8d;
    x0_2->sub_07f2060();
    if (x20_1 != 0) {
        goto Lf5d158;
    }
Lf5d14c:;
    m110.sub_0f5c390(2);
Lf5d158:;
    x0_4 = fr8.m20;
    fr8.m0 = &data_1bbceb8;
    x0_4->sub_07f2060();
    if (fr8.m10 == 0) {
        goto Lf5d17c;
    }
n5:;
    fr8.m8->unlock();
Lf5d17c:;
    return;
n6:;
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
    goto Lf5d114;
}
}

namespace at_f5d260 {
struct C_f5d260_2;
struct C_f5d260;
struct C_f5d260_1;
struct C_f5d260_2 {
    void sub_0f5c390(unsigned);
};
struct C_f5d260 {
    void f_f5d260();
    char _0[0xb8];
    C_f5d260_1* mb8;
    char _c0[0x50];
    C_f5d260_2 m110;
};
struct C_f5d260_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f5d260::f_f5d260() {
    C_f5d260_1* x0_1 = mb8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m110.sub_0f5c390(0);
        return;
    }
}
}

namespace at_f5db40 {
struct C_f5db40;
struct C_f5db40_1;
struct C_f5db40_2;
struct C_f5db40_3;
struct C_f5db40 {
    void f_f5db40(unsigned p1);
    C_f5db40_1* m0;
};
struct C_f5db40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f5db40_3* v9(unsigned);
    void sub_0f5ee30(unsigned);
};
struct C_f5db40_2 {
    char _0[0x58];
    unsigned char m58;
    unsigned char m59;
};
struct C_f5db40_3 {
    char _0[0x18];
    C_f5db40_2* m18;
};
void C_f5db40::f_f5db40(unsigned p1) {
    unsigned long x1 = p1;
    C_f5db40_1* x21_1 = m0;
    C_f5db40_2* x8_3 = x21_1->v9((unsigned)x1)->m18;
    x8_3->m58 = x8_3->m58 | 2;
    (*(C_f5db40_3* (***)(void*))x21_1)[9]((void*)x21_1)->m18->m59 = 255;
    m0->sub_0f5ee30((unsigned)x1);
}
}

namespace at_f5dcf0 {
struct C_f5dcf0;
struct C_f5dcf0_5;
struct C_f5dcf0_4;
struct C_f5dcf0_1;
struct C_f5dcf0_2;
struct C_f5dcf0_3;
struct C_f5dcf0 {
    void f_f5dcf0(C_f5dcf0_2* x1, C_f5dcf0_3* x2);
    char _0[0x8];
    C_f5dcf0_1* m8;
};
struct C_f5dcf0_5 {
    void sub_0f5db40(unsigned);
};
struct C_f5dcf0_4 {
    void sub_0f5db40(unsigned);
};
struct C_f5dcf0_1 {
    char _0[0x2b0];
    C_f5dcf0_4 m2b0;
    char _2b1[0xf];
    C_f5dcf0_5 m2c0;
    char _2c1[0x23f];
    unsigned long m500;
    unsigned long m508;
};
struct C_f5dcf0_2 {
    int m0;
};
struct C_f5dcf0_3 {
    int m0;
};
void C_f5dcf0::f_f5dcf0(C_f5dcf0_2* x1, C_f5dcf0_3* x2) {
    C_f5dcf0_1* x8_1 = m8;
    unsigned long x10_1 = (long)x1->m0;
    unsigned long x9_1 = (long)x2->m0;
    if (!(x10_1 >> 31 & 1)) {
        unsigned long x12_1 = x8_1->m508;
        unsigned long x11_1 = x8_1->m500;
        if ((long)(x12_1 - x11_1) >> 2 > x10_1) {
            return;
        }
        x8_1->m2c0.sub_0f5db40(*(unsigned*)((char*)x11_1 + (x9_1 << 2)));
        return;
    }
    x8_1->m2b0.sub_0f5db40(*(unsigned*)((char*)x8_1->m500 + (x9_1 << 2)));
}
}

namespace at_f5f990 {
struct C_f5f990_0;
struct C_f5f990_1;
struct C_f5f990_2;
struct C_f5f990_3;
struct C_f5f990_4;
struct C_f5f990_6;
struct C_f5f990_5;
struct C_f5f990_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f5f990_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f5f990_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f5f990_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_f5f990_4 {
    C_f5f990_0* m0;
    Owner* m8;
};
struct C_f5f990_6 {
};
struct C_f5f990_5 {
    char _0[0x1d0];
    C_f5f990_2* m1d0;
    char _1d8[0x8];
    C_f5f990_3* m1e0;
    char _1e8[0x8];
    C_f5f990_4 m1f0;
    char _200[0x3f0];
    C_f5f990_6 m5f0;
};
void sub_0f5fa60(void*) noexcept;
LOCAL void f_f5f990(C_f5f990_5* x0) {
    C_f5f990_0* x0_1;
    C_f5f990_1* x0_3;
    C_f5f990_2* x0_4;
    C_f5f990_3* x0_5;
    Owner* x20_1;
    unsigned long x20_2;
    C_f5f990_4* x21_1;
    x21_1 = &x0->m1f0;
    do {
        x0_1 = x21_1->m0;
        x20_1 = x21_1->m8;
        if (x20_1) {
            x20_1->__add_shared();
        }
        if (x0_1) {
            auto cw_ = [&]() INLINE {
                sub_0f5fa60(x20_1);
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v5();
            cw.on = false;
        }
        sub_0f5fa60(x20_1);
        x21_1 = x21_1 + 1;
    } while ((char*)x21_1 - (char*)&x0->m5f0 != 0);
    x20_2 = 0;
    do {
        x0_3 = *(C_f5f990_1**)((char*)((char*)x0 + 1520) + x20_2);
        x0_3->v5();
        x20_2 = x20_2 + 16;
    } while (x20_2 != 1024);
    x0_4 = x0->m1d0;
    x0_4->v5();
    x0_5 = x0->m1e0;
    x0_5->v5();
}
}

}
// family 0x0f50840 _ZN3per9at_f508408C_f508408f_f50840Ev
// family 0x0f508d0 _ZN3per9at_f508d08C_f508d08f_f508d0Ev
// family 0x0f50930 _ZN3per9at_f509308C_f509308f_f50930Ev
// family 0x0f509d0 _ZN3per9at_f509d08C_f509d08f_f509d0Ev
// family 0x0f50a60 _ZN3per9at_f50a608C_f50a608f_f50a60Ev
// family 0x0f50ac0 _ZN3per9at_f50ac08C_f50ac08f_f50ac0EPNS0_11C_f50ac0_10E
// family 0x0f50ed0 _ZN3per9at_f50ed08C_f50ed08f_f50ed0Ev
// family 0x0f50fe0 _ZN3per9at_f50fe08C_f50fe08f_f50fe0Ev
// family 0x0f519e0 _ZN3per9at_f519e08C_f519e08f_f519e0Ev
// family 0x0f51b50 _ZN3per9at_f51b508C_f51b508f_f51b50Ev
// family 0x0f52cf0 _ZN3per9at_f52cf08C_f52cf08f_f52cf0Ev
// family 0x0f53720 _ZN3per9at_f537208C_f537208f_f53720Ej
// family 0x0f537c0 _ZN3per9at_f537c08C_f537c08f_f537c0Ej
// family 0x0f538d0 _ZN3per9at_f538d08C_f538d08f_f538d0Ev
// family 0x0f53910 _ZN3per9at_f539108C_f539108f_f53910EPvj
// family 0x0f53990 _ZN3per9at_f539908C_f539908f_f53990Ej
// family 0x0f539a0 _ZN3per9at_f539a08C_f539a08f_f539a0Ev
// family 0x0f54260 _ZN3per9at_f542608C_f542608f_f54260Ev
// family 0x0f54780 _ZN3per9at_f547808C_f547808f_f54780Ev
// family 0x0f54810 _ZN3per9at_f548108C_f548108f_f54810Ev
// family 0x0f548a0 _ZN3per9at_f548a08C_f548a08f_f548a0Ev
// family 0x0f54930 _ZN3per9at_f549308C_f549308f_f54930Ev
// family 0x0f54de0 _ZN3per9at_f54de08C_f54de08f_f54de0Ev
// family 0x0f55190 _ZN3per9at_f551908C_f551908f_f55190EPNS0_10C_f55190_1E
// family 0x0f55200 _ZN3per9at_f552008C_f552008f_f55200Ej
// family 0x0f55220 _ZN3per9at_f552208C_f552208f_f55220Ev
// family 0x0f555e0 _ZN3per9at_f555e08C_f555e08f_f555e0Ej
// family 0x0f55600 _ZN3per9at_f556008C_f556008f_f55600Ev
// family 0x0f55df0 _ZN3per9at_f55df08C_f55df08f_f55df0Ev
// family 0x0f55e50 _ZN3per9at_f55e508C_f55e508f_f55e50Ev
// family 0x0f55eb0 _ZN3per9at_f55eb08C_f55eb08f_f55eb0Ev
// family 0x0f55f10 _ZN3per9at_f55f108C_f55f108f_f55f10Ev
// family 0x0f569c0 _ZN3per9at_f569c08C_f569c08f_f569c0Ev
// family 0x0f56d00 _ZN3per9at_f56d008C_f56d008f_f56d00Ev
// family 0x0f57bb0 _ZN3per9at_f57bb08C_f57bb08f_f57bb0Ev
// family 0x0f58220 _ZN3per9at_f582208C_f582208f_f58220Ev
// family 0x0f58520 _ZN3per9at_f585208C_f585208f_f58520Ev
// family 0x0f585e0 _ZN3per9at_f585e08C_f585e08f_f585e0Ev
// family 0x0f587a0 _ZN3per9at_f587a08C_f587a08f_f587a0Ev
// family 0x0f58810 _ZN3per9at_f588108C_f588108f_f58810Ev
// family 0x0f58b00 _ZN3per9at_f58b008C_f58b008f_f58b00Ev
// family 0x0f58b90 _ZN3per9at_f58b908C_f58b908f_f58b90Ev
// family 0x0f594b0 _ZN3per9at_f594b08C_f594b08f_f594b0Ev
// family 0x0f595d0 _ZN3per9at_f595d08C_f595d08f_f595d0Ev
// family 0x0f59650 _ZN3per9at_f596508C_f596508f_f59650Ev
// family 0x0f599b0 _ZN3per9at_f599b08C_f599b08f_f599b0Ev
// family 0x0f59f40 _ZN3per9at_f59f408C_f59f408f_f59f40EPNS0_10C_f59f40_3EPNS0_10C_f59f40_4E
// family 0x0f5a050 _ZN3per9at_f5a0508C_f5a0508f_f5a050Ev
// family 0x0f5ad20 _ZN3per9at_f5ad208C_f5ad208f_f5ad20Ej
// family 0x0f5b260 _ZN3per9at_f5b2608C_f5b2608f_f5b260Ej
// family 0x0f5b2e0 _ZN3per9at_f5b2e08C_f5b2e08f_f5b2e0Ev
// family 0x0f5b350 _ZN3per9at_f5b3508C_f5b3508f_f5b350Ej
// family 0x0f5b4c0 _ZN3per9at_f5b4c08C_f5b4c08f_f5b4c0Ev
// family 0x0f5be80 _ZN3per9at_f5be808C_f5be808f_f5be80Ev
// family 0x0f5c330 _ZN3per9at_f5c3308C_f5c3308f_f5c330EPNS0_10C_f5c330_3E
// family 0x0f5ca90 _ZN3per9at_f5ca908C_f5ca908f_f5ca90Ev
// family 0x0f5d0f0 _ZN3per9at_f5d0f08C_f5d0f08f_f5d0f0Ev
// family 0x0f5d260 _ZN3per9at_f5d2608C_f5d2608f_f5d260Ev
// family 0x0f5db40 _ZN3per9at_f5db408C_f5db408f_f5db40Ej
// family 0x0f5dcf0 _ZN3per9at_f5dcf08C_f5dcf08f_f5dcf0EPNS0_10C_f5dcf0_2EPNS0_10C_f5dcf0_3E
// family 0x0f5f990 _ZN3per9at_f5f9908f_f5f990EPNS0_10C_f5f990_5E
