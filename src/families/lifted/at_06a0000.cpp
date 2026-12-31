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

namespace per {
namespace at_6a1eb0 {
struct C_6a1eb0;
struct C_6a1eb0_1;
struct C_6a1eb0_2;
struct C_6a1eb0 {
    void sub_06a2530(unsigned, float);
    void f_6a1eb0();
    char _0[0x14d0];
    C_6a1eb0_1* m14d0;
    char _14d8[0x8];
    C_6a1eb0_2* m14e0;
    char _14e8[0xa8];
    void* m1590;
};
struct C_6a1eb0_1 {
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
struct C_6a1eb0_2 {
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
void C_6a1eb0::f_6a1eb0() {
    m14d0->v21(1);
    m14e0->v21(1);
    m1590 = nullptr;
    sub_06a2530(0, 0.10000000149011612f);
}
}

namespace at_6a1f20 {
struct C_6a1f20;
struct C_6a1f20_1;
struct C_6a1f20_2;
struct C_6a1f20 {
    void sub_06a2530(unsigned, float);
    void f_6a1f20();
    char _0[0x14d0];
    C_6a1f20_1* m14d0;
    char _14d8[0x8];
    C_6a1f20_2* m14e0;
    char _14e8[0xa8];
    void* m1590;
    char _1598[0xc];
    unsigned m15a4;
    float m15a8;
    char _15ac[0x4];
    unsigned char m15b0;
    unsigned char m15b1;
};
struct C_6a1f20_1 {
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
struct C_6a1f20_2 {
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
void C_6a1f20::f_6a1f20() {
    C_6a1f20_1* x0_1 = m14d0;
    x0_1->v21(1);
    C_6a1f20_2* x0_2 = m14e0;
    x0_2->v21(1);
    m15a4 = 238609280;
    m15a8 = 0.5f;
    m1590 = nullptr;
    m15b1 = randomNext() % 3 + 3;
    sub_06a2530(1, 0.10000000149011612f);
    m15b0 = 0;
}
}

namespace at_6a2190 {
struct C_6a2190;
struct C_6a2190_1;
struct C_6a2190_2;
struct C_6a2190 {
    void sub_06a2530(unsigned, float);
    V4 sub_06a2820();
    void sub_06a2a90(void*);
    void f_6a2190();
    char _0[0x80];
    C_6a2190_2* m80;
    char _88[0x1508];
    void* m1590;
    char _1598[0x38];
    unsigned char m15d0;
};
struct C_6a2190_1 {
    V4 m0;
};
struct C_6a2190_2 {
    void sub_0fb6e00(void*);
};
extern char data_16c9fab;
void C_6a2190::f_6a2190() {
    C_6a2190_1 fr0;
    m1590 = nullptr;
    if (m15d0 != 0) {
        fr0.m0 = sub_06a2820();
        C_6a2190_2* x0_2 = m80;
        if (x0_2) {
            x0_2->sub_0fb6e00(&fr0);
        }
    } else {
        m15d0 = 1;
    }
    sub_06a2530(2, 0.0f);
    *(void**)&fr0 = &data_16c9fab;
    *(unsigned long*)((char*)&fr0 + 8) = 11;
    sub_06a2a90(&fr0);
}
}

namespace at_6a2220 {
struct C_6a2220_1;
struct C_6a2220;
struct C_6a2220_2;
struct C_6a2220_3;
struct C_6a2220_4;
struct C_6a2220_1 {
    void sub_069bca0(unsigned);
};
struct C_6a2220 {
    void f_6a2220();
    char _0[0xff0];
    C_6a2220_1 mff0;
    char _ff1[0x41f];
    C_6a2220_2* m1410;
    char _1418[0xb8];
    C_6a2220_3* m14d0;
    char _14d8[0x8];
    C_6a2220_4* m14e0;
    char _14e8[0x78];
    unsigned char m1560;
};
struct C_6a2220_2 {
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
    virtual void v24();
    virtual float v25();
};
struct C_6a2220_3 {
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
    virtual unsigned v22();
};
struct C_6a2220_4 {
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
void C_6a2220::f_6a2220() {
    if (!(m14d0->v22() >> 0 & 1) && m1410->v25() >= 25.0f) {
        m14d0->v21(1);
        m14e0->v21(1);
    }
    if (m1560 == 6 || m1410->v23(0) >> 0 & 1) {
        mff0.sub_069bca0(1);
        return;
    }
}
}

namespace at_6a22d0 {
struct C_6a22d0;
struct C_6a22d0_1;
struct C_6a22d0 {
    void sub_069bce0(void*);
    void sub_06a2530(unsigned, float);
    void f_6a22d0();
    char _0[0x1590];
    void* m1590;
};
struct C_6a22d0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c9fab;
void C_6a22d0::f_6a22d0() {
    C_6a22d0_1 fr0;
    m1590 = nullptr;
    sub_06a2530(3, 0.10000000149011612f);
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    sub_069bce0(&fr0);
}
}

namespace at_6a2330 {
struct C_6a2330_1;
struct C_6a2330;
struct C_6a2330_2;
struct C_6a2330_3;
struct C_6a2330_4;
struct C_6a2330_1 {
    void sub_069bca0(unsigned);
};
struct C_6a2330 {
    void f_6a2330();
    char _0[0xff0];
    C_6a2330_1 mff0;
    char _ff1[0x41f];
    C_6a2330_2* m1410;
    char _1418[0xb8];
    C_6a2330_3* m14d0;
    char _14d8[0x8];
    C_6a2330_4* m14e0;
    char _14e8[0x78];
    unsigned char m1560;
};
struct C_6a2330_2 {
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
    virtual void v24();
    virtual float v25();
};
struct C_6a2330_3 {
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
    virtual unsigned v22();
};
struct C_6a2330_4 {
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
void C_6a2330::f_6a2330() {
    if (m14d0->v22() >> 0 & 1 && m1410->v25() >= 8.0f) {
        m14d0->v21(0);
        m14e0->v21(0);
    }
    if (m1560 == 6 || m1410->v23(0) >> 0 & 1) {
        mff0.sub_069bca0(4);
        return;
    }
}
}

namespace at_6a23e0 {
struct C_6a23e0;
struct C_6a23e0_1;
struct C_6a23e0_2;
struct C_6a23e0 {
    void sub_06a2530(unsigned, float);
    void f_6a23e0();
    char _0[0x14d0];
    C_6a23e0_1* m14d0;
    char _14d8[0x8];
    C_6a23e0_2* m14e0;
    char _14e8[0xec];
    float m15d4;
    unsigned char m15d8;
};
struct C_6a23e0_1 {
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
struct C_6a23e0_2 {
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
void C_6a23e0::f_6a23e0() {
    m14d0->v21(0);
    m14e0->v21(0);
    sub_06a2530(4, 0.0f);
    m15d4 = 1.0f;
    m15d8 = 1;
}
}

namespace at_6a2450 {
struct C_6a2450_1;
struct C_6a2450;
struct C_6a2450_1 {
    void sub_069bca0(unsigned);
};
struct C_6a2450 {
    void f_6a2450();
    char _0[0xff0];
    C_6a2450_1 mff0;
    char _ff1[0x5e3];
    float m15d4;
};
void C_6a2450::f_6a2450() {
    if (!(m15d4 <= 0.0f)) {
        return;
    }
    mff0.sub_069bca0(2);
}
}

namespace at_6a2470 {
struct C_6a2470;
struct C_6a2470_1;
struct C_6a2470_2;
struct C_6a2470 {
    void sub_06a2530(unsigned, float);
    void f_6a2470();
    char _0[0x14d0];
    C_6a2470_1* m14d0;
    char _14d8[0x8];
    C_6a2470_2* m14e0;
};
struct C_6a2470_1 {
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
struct C_6a2470_2 {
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
void C_6a2470::f_6a2470() {
    m14d0->v21(0);
    m14e0->v21(0);
    sub_06a2530(5, 0.10000000149011612f);
}
}

namespace at_6a24d0 {
struct C_6a24d0;
struct C_6a24d0_1;
struct C_6a24d0_2;
struct C_6a24d0 {
    void f_6a24d0();
    char _0[0x1410];
    C_6a24d0_1* m1410;
    char _1418[0xd8];
    C_6a24d0_2* m14f0;
    char _14f8[0x68];
    unsigned char m1560;
};
struct C_6a24d0_1 {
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
struct C_6a24d0_2 {
    void sub_00f0980();
};
void C_6a24d0::f_6a24d0() {
    if (m1560 == 6 || m1410->v23(0) >> 0 & 1) {
        m14f0->sub_00f0980();
        return;
    }
}
}

namespace at_6a2a90 {
struct C_6a2a90;
struct C_6a2a90_1;
struct C_6a2a90_2;
struct C_6a2a90_3;
struct C_6a2a90 {
    void f_6a2a90(void* x1);
    char _0[0x14a0];
    C_6a2a90_2* m14a0;
    void* m14a8;
};
struct C_6a2a90_1 {
    void* m0;
    unsigned long m8;
};
struct C_6a2a90_2 {
    char _0[0x58];
    C_6a2a90_3* m58;
};
struct C_6a2a90_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_6a2a90::f_6a2a90(void* x1) {
    C_6a2a90_1 fr0;
    C_6a2a90_2* x8_1 = m14a0;
    void* x21_1 = m14a8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_6a2a90_2* x20_2 = m14a0;
        C_6a2a90_3* x0_1 = x20_2->m58;
        if (x0_1) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
            C_6a2a90_3* x0_2 = x20_2->m58;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_2->sub_10d4410(&fr0, x1);
        }
    }
}
}

namespace at_6a2b80 {
struct C_6a2b80;
struct C_6a2b80_1;
struct C_6a2b80_2;
struct C_6a2b80_3;
struct C_6a2b80_4;
struct C_6a2b80 {
    void f_6a2b80(C_6a2b80_4* x1) noexcept;
    char _0[0x80];
    C_6a2b80_3* m80;
    char _88[0x1514];
    unsigned m159c;
    unsigned m15a0;
};
struct C_6a2b80_1 {
    V4 m0;
};
struct C_6a2b80_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_6a2b80_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6a2b80_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6a2b80_4 {
    V4 m0;
};
extern C_6a2b80_1 data_1cc6e10;
void C_6a2b80::f_6a2b80(C_6a2b80_4* x1) noexcept {
    C_6a2b80_1* x8_2;
    unsigned x8_3;
    C_6a2b80_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x1->m0, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_6a2b80_2 frh;
        frh.m0 = 0;
        frh.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = frh.m0;
    } else {
        x8_3 = m159c;
    }
    m15a0 = x8_3;
}
}

namespace at_6a8210 {
struct C_6a8210 {
    void sub_001de40() noexcept;
    void sub_06a92d0();
    void f_6a8210() noexcept;
};
void C_6a8210::f_6a8210() noexcept {
    sub_06a92d0();
    sub_001de40();
}
}

namespace at_6a8380 {
struct C_6a8380_5;
struct C_6a8380_4;
struct C_6a8380;
struct C_6a8380_1;
struct C_6a8380_2;
struct C_6a8380_6;
struct C_6a8380_3;
struct C_6a8380_5 {
    void sub_06a8800(unsigned);
};
struct C_6a8380_4 {
};
struct C_6a8380 {
    void sub_06a86b0();
    void sub_06a87d0();
    void f_6a8380();
    char _0[0x80];
    C_6a8380_1* m80;
    char _88[0x1d8];
    C_6a8380_4 m260;
    char _261[0xd8f];
    C_6a8380_5 mff0;
    char _ff1[0x51f];
    unsigned m1510;
    char _1514[0x14];
    unsigned char m1528;
    char _1529[0x57];
    C_6a8380_2* m1580;
    char _1588[0xf8];
    C_6a8380_3* m1680;
};
struct C_6a8380_1 {
    void sub_0fb68e0(void*);
};
struct C_6a8380_2 {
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
    char _8[0xc2];
    unsigned short mca;
};
struct C_6a8380_6 {
    void sub_0abc020(unsigned);
};
struct C_6a8380_3 {
    char _0[0x460];
    C_6a8380_6 m460;
    char _461[0x17b];
    float m5dc;
    float m5e0;
    float m5e4;
    unsigned m5e8;
    char _5ec[0x54];
    unsigned long m640;
};
void C_6a8380::f_6a8380() {
    C_6a8380_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    sub_06a86b0();
    sub_06a87d0();
    C_6a8380_2* x0_4 = m1580;
    x0_4->v24();
    C_6a8380_2* x8_3 = m1580;
    x8_3->mca = x8_3->mca & 0xffffffbf;
    m1528 = 0;
    mff0.sub_06a8800(0);
    m1510 = 0;
    C_6a8380_3* x8_4 = m1680;
    x8_4->m5dc = 0.06981317f;
    x8_4->m5e0 = 0.06981317f;
    x8_4->m5e4 = 0.10471976f;
    x8_4->m5e8 = 0;
    x8_4->m640 = 0x600003e2aaaabul;
    x8_4->m460.sub_0abc020(1);
}
}

namespace at_6a86b0 {
struct C_6a86b0;
struct C_6a86b0_1;
struct C_6a86b0_2;
struct C_6a86b0_3;
struct C_6a86b0_6;
struct C_6a86b0_4;
struct C_6a86b0_5;
struct C_6a86b0 {
    void f_6a86b0();
    char _0[0x1530];
    C_6a86b0_5* m1530;
    char _1538[0x88];
    C_6a86b0_3* m15c0;
    char _15c8[0xb8];
    C_6a86b0_2* m1680;
    Owner* m1688;
};
struct C_6a86b0_1 {
    void* m0;
    void* m8;
};
struct C_6a86b0_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x5cc];
    void* m610;
    void* m618;
};
struct C_6a86b0_3 {
    C_6a86b0_1* sub_0fd3c10();
};
struct C_6a86b0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_6a86b0_4 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_6a86b0_6 m280;
};
struct C_6a86b0_5 {
    char _0[0x148];
    C_6a86b0_4* m148;
};
void C_6a86b0::f_6a86b0() {
    C_6a86b0_1* x0_3;
    Owner* x20_1;
    C_6a86b0_2* x20_2;
    C_6a86b0_3* x21_1;
    C_6a86b0_2* x8_1;
    C_6a86b0_4* x8_5;
    unsigned x9_3;
    void* x9_4;
    x8_1 = m1680;
    x20_1 = m1688;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        if (x20_1) {
            x20_1->__release_shared();
        }
    } else {
        x21_1 = m15c0;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (x21_1) {
L6a8714:;
            x8_5 = m1530->m148;
            x9_3 = x8_5->m26d;
            x8_5->m26d = 1;
            if (x9_3 == 0) {
                itself(x8_5->m280).v6(0);
            }
            x20_2 = m1680;
            x0_3 = m15c0->sub_0fd3c10();
            x9_4 = x0_3->m8;
            x20_2->m610 = x0_3->m0;
            x20_2->m618 = x9_4;
        }
    }
}
}

namespace at_6a87d0 {
struct C_6a87d0;
struct C_6a87d0_2;
struct C_6a87d0_1;
struct C_6a87d0 {
    void f_6a87d0();
    char _0[0x1680];
    C_6a87d0_1* m1680;
};
struct C_6a87d0_2 {
    void sub_0abc020(unsigned);
};
struct C_6a87d0_1 {
    void sub_0abddd0();
    char _0[0x460];
    C_6a87d0_2 m460;
};
void C_6a87d0::f_6a87d0() {
    m1680->sub_0abddd0();
    m1680->m460.sub_0abc020(0);
}
}

namespace at_6a92d0 {
struct C_6a92d0;
struct C_6a92d0_1;
struct C_6a92d0_2;
struct C_6a92d0_3;
struct C_6a92d0 {
    void f_6a92d0();
    char _0[0x15c0];
    C_6a92d0_1* m15c0;
    Owner* m15c8;
    char _15d0[0xb0];
    C_6a92d0_2* m1680;
    C_6a92d0_3* m1688;
};
struct C_6a92d0_1 {
    void sub_0fd4470();
};
struct C_6a92d0_2 {
    void sub_0fac040();
};
struct C_6a92d0_3 {
    void sub_06a9360();
};
LOCAL void C_6a92d0::f_6a92d0() {
    C_6a92d0_1* x0_1 = m15c0;
    if (x0_1) {
        x0_1->sub_0fd4470();
        m15c0 = nullptr;
        Owner* x20_1 = m15c8;
        m15c8 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    C_6a92d0_2* x0_2 = m1680;
    if (x0_2) {
        x0_2->sub_0fac040();
        m1680 = nullptr;
        C_6a92d0_3* x0_3 = m1688;
        m1688 = nullptr;
        x0_3->sub_06a9360();
    }
}
}

namespace at_6a9900 {
struct C_6a9900_1;
struct C_6a9900;
struct C_6a9900_2;
struct C_6a9900_1 {
    void sub_06a8800(unsigned);
};
struct C_6a9900 {
    unsigned sub_06ab740();
    void f_6a9900();
    char _0[0xff0];
    C_6a9900_1 mff0;
    char _ff1[0x533];
    short m1524;
    short m1526;
    unsigned char m1528;
    char _1529[0x57];
    C_6a9900_2* m1580;
};
struct C_6a9900_2 {
    char _0[0x28c];
    float m28c;
};
void C_6a9900::f_6a9900() {
    unsigned x8_1 = (unsigned)m1524;
    unsigned x9_1 = (unsigned)m1526;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1524 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        if (sub_06ab740() >> 0 & 1 || m1528 == 0 || !(m1580->m28c <= 12.25f)) {
            return;
        }
        mff0.sub_06a8800(3);
        return;
    }
    mff0.sub_06a8800(1);
}
}

namespace at_6a99a0 {
struct C_6a99a0;
struct C_6a99a0_1;
struct C_6a99a0_2;
struct C_6a99a0_3;
struct C_6a99a0_4;
struct C_6a99a0_5;
struct C_6a99a0_6;
struct C_6a99a0_7;
struct C_6a99a0_8;
struct C_6a99a0 {
    void sub_06abda0(unsigned, void*);
    void f_6a99a0();
    char _0[0x80];
    C_6a99a0_2* m80;
    Owner* m88;
    char _90[0x1480];
    unsigned m1510;
    char _1514[0x14];
    unsigned char m1528;
    char _1529[0x57];
    C_6a99a0_4* m1580;
};
struct C_6a99a0_1 {
    char _0[0x4b8];
    C_6a99a0_5* m4b8;
    Owner* m4c0;
};
struct C_6a99a0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6a99a0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6a99a0_4 {
    char _0[0x160];
    C_6a99a0_6* m160;
    char _168[0x124];
    float m28c;
};
struct C_6a99a0_5 {
    char _0[0x80];
    C_6a99a0_3* m80;
    Owner* m88;
};
struct C_6a99a0_6 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_6a99a0_7 {
    unsigned m0;
    char _4[0x4];
};
struct C_6a99a0_8 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
void sub_0007370();
void sub_001bcf0();
unsigned sub_019e660(unsigned);
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_6a99a0_8 data_1c341f8;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_6a99a0::f_6a99a0() {
    V4 q0_7;
    float s0_2;
    unsigned x11_1;
    C_6a99a0_1* x20_1;
    Owner* x20_2;
    unsigned x21_1;
    C_6a99a0_2* x21_2;
    C_6a99a0_3* x22_2;
    Owner* x23_1;
    bool x23_2;
    Owner* x23_3;
    C_6a99a0_4* x8_3;
    C_6a99a0_5* x8_7;
    unsigned x9_1;
    unsigned x9_2;
    unsigned x9_5;
    C_6a99a0_6* x9_6;
    C_6a99a0_7 frh;
    x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_2 = x9_1 ^ x9_1 << 11;
    x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    x8_3 = m1580;
    x21_1 = x9_5 & 7;
    x9_6 = x8_3->m160;
    s0_2 = x9_6->m4 + x9_6->m8;
    if (x8_3->m28c <= s0_2 * s0_2) {
        x20_1 = (C_6a99a0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        x8_7 = x20_1->m4b8;
        x23_1 = x20_1->m4c0;
        if (x23_1) {
            x23_1->__add_shared();
        }
        x22_2 = x8_7->m80;
        x20_2 = x8_7->m88;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x23_1) {
            x23_1->__release_shared();
        }
        if (x20_2) {
L6a9ab8:;
            x20_2->__add_shared();
        }
        x23_2 = isAlive((const void*)x22_2);
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x23_2) {
            if (x22_2->me0 != 0) {
                [&]() INLINE noexcept { x22_2->sub_0fb63e0(); }();
            }
            x21_2 = m80;
            x23_3 = m88;
            if (x23_3) {
                x23_3->__add_shared();
            }
            if (x21_2->me0 != 0) {
                [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
            }
            if (x23_3) {
                x23_3->__release_shared();
            }
            q0_7 = vUnit(vSub(x22_2->mb0, x21_2->mb0));
            x21_1 = (unsigned)(long)(atan2f(vGet(q0_7, 0), vGet(q0_7, 2)) * 2147483648.0f / 3.1415927410125732f) + 268435456 >> 29;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    frh.m0 = x21_1 << 29;
    sub_06abda0(x21_1, &frh);
    m1510 = frh.m0;
    m1528 = sub_019e660(100) & 1;
}
}

namespace at_6a9ce0 {
struct C_6a9ce0_1;
struct C_6a9ce0;
struct C_6a9ce0_2;
struct C_6a9ce0_1 {
    void sub_06a8800(unsigned);
};
struct C_6a9ce0 {
    bool sub_06ab740();
    void f_6a9ce0();
    char _0[0xff0];
    C_6a9ce0_1 mff0;
    char _ff1[0x51b];
    unsigned m150c;
    unsigned m1510;
    unsigned m1514;
    char _1518[0x10];
    unsigned char m1528;
    char _1529[0x57];
    C_6a9ce0_2* m1580;
};
struct C_6a9ce0_2 {
    char _0[0x28c];
    float m28c;
};
LOCAL void C_6a9ce0::f_6a9ce0() {
    unsigned x8_1 = m1510;
    unsigned t2 = m150c;
    unsigned x9_2 = x8_1 - t2;
    unsigned x10_1 = m1514;
    if (((int)(x8_1 - t2) < 0 ? -x9_2 : x9_2) <= ((int)(x10_1 - 0) < 0 ? -x10_1 : x10_1)) {
        m150c = x8_1;
        mff0.sub_06a8800(2);
    } else {
        if (!sub_06ab740() && m1528 != 0 && m1580->m28c <= 12.25f) {
            mff0.sub_06a8800(3);
        }
    }
}
}

namespace at_6a9d70 {
struct C_6a9d70;
struct C_6a9d70_1;
struct C_6a9d70_2;
struct C_6a9d70_3;
struct C_6a9d70 {
    void f_6a9d70();
    char _0[0x1500];
    float m1500;
    float m1504;
    char _1508[0x18];
    unsigned long m1520;
    unsigned char m1528;
    char _1529[0x17];
    C_6a9d70_1* m1540;
    char _1548[0x128];
    void* m1670;
    Owner* m1678;
};
struct C_6a9d70_1 {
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
struct C_6a9d70_2 {
    void* m0;
    Owner* m8;
};
struct C_6a9d70_3 {
    float m0;
};
unsigned sub_019e660(unsigned);
extern C_6a9d70_3 data_1cc6e80;
void C_6a9d70::f_6a9d70() {
    float s0_2;
    float s0_3;
    C_6a9d70_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_6a9d70_2 fr0;
    x0_1 = m1540;
    fr0.m0 = m1670;
    x8_2 = m1678;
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
    x0_1->v17(&fr0, 0.05000000074505806f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    s0_2 = data_1cc6e80.m0;
    s0_3 = s0_2 + s0_2;
    m1500 = s0_3;
    m1504 = s0_3;
    m1528 = sub_019e660(75) & 1;
    m1520 = 0x1e00003d088889ul;
}
}

namespace at_6a9ea0 {
struct C_6a9ea0_2;
struct C_6a9ea0;
struct C_6a9ea0_4;
struct C_6a9ea0_1;
struct C_6a9ea0_3;
struct C_6a9ea0_2 {
    void sub_06a8800(unsigned) noexcept;
};
struct C_6a9ea0 {
    unsigned sub_06ab740() noexcept;
    unsigned sub_06aba50(void*) noexcept;
    void f_6a9ea0() noexcept;
    char _0[0x80];
    C_6a9ea0_1* m80;
    char _88[0xf68];
    C_6a9ea0_2 mff0;
    char _ff1[0x533];
    short m1524;
    short m1526;
    unsigned char m1528;
    char _1529[0x57];
    C_6a9ea0_3* m1580;
};
struct C_6a9ea0_4 {
};
struct C_6a9ea0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_6a9ea0_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_6a9ea0_3 {
    char _0[0x28c];
    float m28c;
};
extern char data_1cc6e10;
void C_6a9ea0::f_6a9ea0() noexcept {
    void* x8_4;
    unsigned x8_1 = (unsigned)m1524;
    unsigned x9_1 = (unsigned)m1526;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1524 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        C_6a9ea0_1* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_4 = &x20_1->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        if (sub_06aba50(((char*)x8_4 + 16)) >> 0 & 1) {
            mff0.sub_06a8800(1);
            return;
        }
        if (sub_06ab740() >> 0 & 1 || m1528 == 0 || !(m1580->m28c <= 12.25f)) {
            return;
        }
        mff0.sub_06a8800(3);
        return;
    }
    mff0.sub_06a8800(0);
}
}

namespace at_6aa440 {
struct C_6aa440;
struct C_6aa440_1;
struct C_6aa440_2;
struct C_6aa440_3;
struct C_6aa440_4;
struct C_6aa440_5;
struct C_6aa440 {
    void f_6aa440();
    char _0[0x150c];
    unsigned m150c;
    char _1510[0x30];
    C_6aa440_1* m1540;
    char _1548[0x38];
    C_6aa440_3* m1580;
    char _1588[0xc8];
    void* m1650;
    Owner* m1658;
    char _1660[0x20];
    C_6aa440_2* m1680;
};
struct C_6aa440_1 {
    C_6aa440_5* m0;
};
struct C_6aa440_2 {
    void sub_0abde50(unsigned);
};
struct C_6aa440_3 {
    char _0[0xca];
    unsigned short mca;
};
struct C_6aa440_4 {
    void* m0;
    Owner* m8;
};
struct C_6aa440_5 {
    char _0[0x88];
    void* m88;
};
void C_6aa440::f_6aa440() {
    C_6aa440_1* x0_1;
    C_6aa440_2* x0_2;
    unsigned x1_2;
    Owner* x20_1;
    void* x8_1;
    Owner* x8_2;
    void* x8_5;
    C_6aa440_3* x8_6;
    C_6aa440_4 fr0;
    x0_1 = m1540;
    x8_1 = m1650;
    fr0.m0 = x8_1;
    x8_2 = m1658;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x8_5 = x0_1->m0->m88;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    ((void (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x0_1, (unsigned long)&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x1_2 = m150c;
    x0_2 = m1680;
    x0_2->sub_0abde50(x1_2);
    x8_6 = m1580;
    x8_6->mca = x8_6->mca | 64;
}
}

namespace at_6aa550 {
struct C_6aa550_1;
struct C_6aa550;
struct C_6aa550_2;
struct C_6aa550_1 {
    void sub_06a8800(unsigned);
};
struct C_6aa550 {
    void f_6aa550();
    char _0[0xff0];
    C_6aa550_1 mff0;
    char _ff1[0x54f];
    C_6aa550_2* m1540;
};
struct C_6aa550_2 {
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
void C_6aa550::f_6aa550() {
    if (m1540->v23(0) >> 0 & 1) {
        mff0.sub_06a8800(5);
        return;
    }
}
}

namespace at_6aa6a0 {
struct C_6aa6a0_2;
struct C_6aa6a0;
struct C_6aa6a0_1;
struct C_6aa6a0_2 {
    void sub_06a8800(unsigned);
};
struct C_6aa6a0 {
    void f_6aa6a0();
    char _0[0xff0];
    C_6aa6a0_2 mff0;
    char _ff1[0x533];
    short m1524;
    short m1526;
    char _1528[0x158];
    C_6aa6a0_1* m1680;
};
struct C_6aa6a0_1 {
    char _0[0x46d];
    unsigned char m46d;
    char _46e[0x1d6];
    short m644;
    short m646;
};
void C_6aa6a0::f_6aa6a0() {
    C_6aa6a0_1* x11_1 = m1680;
    unsigned x8_1 = x11_1->m46d;
    if (x8_1 != 4 || (int)x11_1->m644 < (int)x11_1->m646) {
        unsigned x10_2 = (unsigned)m1524;
        unsigned x9_2 = (unsigned)m1526;
        if ((int)x10_2 < (int)x9_2) {
            x10_2 = x10_2 + 1;
            m1524 = x10_2;
            x8_1 = x11_1->m46d;
        }
        if (x8_1 != 3 || (int)(short)x10_2 < (int)x9_2) {
            return;
        }
        mff0.sub_06a8800(6);
        return;
    }
    mff0.sub_06a8800(7);
}
}

namespace at_6aa9f0 {
struct C_6aa9f0_2;
struct C_6aa9f0;
struct C_6aa9f0_4;
struct C_6aa9f0_1;
struct C_6aa9f0_3;
struct C_6aa9f0_2 {
    void sub_06a8800(unsigned);
};
struct C_6aa9f0 {
    void f_6aa9f0();
    char _0[0xff0];
    C_6aa9f0_2 mff0;
    char _ff1[0x54f];
    C_6aa9f0_3* m1540;
    char _1548[0x138];
    C_6aa9f0_1* m1680;
};
struct C_6aa9f0_4 {
    void sub_0abc020(unsigned);
};
struct C_6aa9f0_1 {
    char _0[0x460];
    C_6aa9f0_4 m460;
    char _461[0xc];
    unsigned char m46d;
};
struct C_6aa9f0_3 {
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
void C_6aa9f0::f_6aa9f0() {
    if (m1540->v23(0) >> 0 & 1) {
        C_6aa9f0_1* x8_3 = m1680;
        if (x8_3->m46d == 4) {
            x8_3->m460.sub_0abc020(3);
        }
        mff0.sub_06a8800(6);
        return;
    }
}
}

namespace at_6aac70 {
struct C_6aac70_0;
struct C_6aac70_1;
struct C_6aac70_2;
struct C_6aac70_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_6aac70_1* m20;
    char _28[0x8];
};
struct C_6aac70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_6aac70_2 {
    void* m0;
    Owner* m8;
};
extern char data_1bab428;
void f_6aac70(void* x0, C_6aac70_2* x1) {
    C_6aac70_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1bab428;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_6aac70_1*)&fr0;
    fr0.sub_0120150(x0);
    C_6aac70_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_6ab3b0 {
struct C_6ab3b0;
struct C_6ab3b0_1;
struct C_6ab3b0_2;
struct C_6ab3b0 {
    bool f_6ab3b0();
    C_6ab3b0_1* m0;
    Owner* m8;
};
struct C_6ab3b0_1 {
    bool sub_06ab420();
};
struct C_6ab3b0_2 {
    void sub_06a41b0() noexcept;
};
bool C_6ab3b0::f_6ab3b0() {
    Owner* x0_1;
    C_6ab3b0_1* x0_3;
    bool x0_4;
    C_6ab3b0_2* x19_1;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_6ab3b0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_06a41b0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->sub_06ab420();
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 1;
    }
    x19_1->sub_06a41b0();
    return x20_2;
}
}

namespace at_6ab6e0 {
struct C_6ab6e0_1;
struct C_6ab6e0;
struct C_6ab6e0_3;
struct C_6ab6e0_2;
struct C_6ab6e0_1 {
    void sub_06a8800(unsigned);
};
struct C_6ab6e0 {
    void f_6ab6e0(unsigned p1, unsigned p2);
    char _0[0xff0];
    C_6ab6e0_1 mff0;
    char _ff1[0x68f];
    C_6ab6e0_2* m1680;
};
struct C_6ab6e0_3 {
    void sub_0abc020(unsigned);
};
struct C_6ab6e0_2 {
    char _0[0x460];
    C_6ab6e0_3 m460;
};
void C_6ab6e0::f_6ab6e0(unsigned p1, unsigned p2) {
    unsigned x19_1;
    unsigned x8_1 = p1 & 255;
    if (x8_1 != 11) {
        x19_1 = p2;
        if (x8_1 == 6) {
            m1680->m460.sub_0abc020(1);
            x19_1 = ((x19_1 & 255) != 2 ? x19_1 : 1);
        }
    } else {
        x19_1 = 9;
    }
    mff0.sub_06a8800(x19_1);
}
}

namespace at_6ac280 {
struct C_6ac280;
struct C_6ac280_1;
struct C_6ac280 {
    unsigned sub_06a5aa0(unsigned, unsigned, unsigned);
    void f_6ac280(unsigned long x1, unsigned long x2);
    char _0[0xffd];
    unsigned char mffd;
    char _ffe[0x5b2];
    C_6ac280_1* m15b0;
};
struct C_6ac280_1 {
    void sub_00e84b0(unsigned, unsigned);
};
void C_6ac280::f_6ac280(unsigned long x1, unsigned long x2) {
    if (sub_06a5aa0((unsigned)x1, (unsigned)x2, 0) >> 0 & 1 || (mffd & 252) != 4) {
        return;
    }
    m15b0->sub_00e84b0(0, 1);
}
}

namespace at_6af090 {
struct C_6af090_1;
struct C_6af090;
struct C_6af090_1 {
};
struct C_6af090 {
    void sub_06af130(unsigned);
    void f_6af090(unsigned long x1);
    void* m0;
    char _8[0x9a];
    unsigned short ma2;
    unsigned short ma4;
    char _a6[0xf4a];
    void* mff0;
    unsigned mff8;
    unsigned short mffc;
    unsigned char mffe;
    char _fff[0x21];
    void* m1020;
    char _1028[0x8];
    void* m1030;
    char _1038[0x270];
    void* m12a8;
    unsigned short m12b0;
    char _12b2[0x6];
    C_6af090_1 m12b8;
};
extern char data_1b6f7d0;
extern char data_1baba78;
extern char data_1babbd8;
LOCAL void C_6af090::f_6af090(unsigned long x1) {
    sub_06af130((unsigned)x1);
    mffc = 65280;
    unsigned x8_2 = ma4;
    mffe = 255;
    m0 = &data_1baba78;
    unsigned x9_5 = ma2;
    ma2 = x9_5 | 16;
    mff8 = 0;
    ma4 = x8_2 | 259;
    mff0 = &data_1babbd8;
    m1020 = nullptr;
    m1030 = nullptr;
    m12a8 = &data_1b6f7d0;
    m12b0 = 0;
    (unsigned long)__builtin_memset(&m12b8, 0, 280);
}
}

}
// family 0x06a1eb0 _ZN3per9at_6a1eb08C_6a1eb08f_6a1eb0Ev
// family 0x06a1f20 _ZN3per9at_6a1f208C_6a1f208f_6a1f20Ev
// family 0x06a2190 _ZN3per9at_6a21908C_6a21908f_6a2190Ev
// family 0x06a2220 _ZN3per9at_6a22208C_6a22208f_6a2220Ev
// family 0x06a22d0 _ZN3per9at_6a22d08C_6a22d08f_6a22d0Ev
// family 0x06a2330 _ZN3per9at_6a23308C_6a23308f_6a2330Ev
// family 0x06a23e0 _ZN3per9at_6a23e08C_6a23e08f_6a23e0Ev
// family 0x06a2450 _ZN3per9at_6a24508C_6a24508f_6a2450Ev
// family 0x06a2470 _ZN3per9at_6a24708C_6a24708f_6a2470Ev
// family 0x06a24d0 _ZN3per9at_6a24d08C_6a24d08f_6a24d0Ev
// family 0x06a2a90 _ZN3per9at_6a2a908C_6a2a908f_6a2a90EPv
// family 0x06a2b80 _ZN3per9at_6a2b808C_6a2b808f_6a2b80EPNS0_10C_6a2b80_4E
// family 0x06a8210 _ZN3per9at_6a82108C_6a82108f_6a8210Ev
// family 0x06a8380 _ZN3per9at_6a83808C_6a83808f_6a8380Ev
// family 0x06a86b0 _ZN3per9at_6a86b08C_6a86b08f_6a86b0Ev
// family 0x06a87d0 _ZN3per9at_6a87d08C_6a87d08f_6a87d0Ev
// family 0x06a92d0 _ZN3per9at_6a92d08C_6a92d08f_6a92d0Ev
// family 0x06a9900 _ZN3per9at_6a99008C_6a99008f_6a9900Ev
// family 0x06a99a0 _ZN3per9at_6a99a08C_6a99a08f_6a99a0Ev
// family 0x06a9ce0 _ZN3per9at_6a9ce08C_6a9ce08f_6a9ce0Ev
// family 0x06a9d70 _ZN3per9at_6a9d708C_6a9d708f_6a9d70Ev
// family 0x06a9ea0 _ZN3per9at_6a9ea08C_6a9ea08f_6a9ea0Ev
// family 0x06aa440 _ZN3per9at_6aa4408C_6aa4408f_6aa440Ev
// family 0x06aa550 _ZN3per9at_6aa5508C_6aa5508f_6aa550Ev
// family 0x06aa6a0 _ZN3per9at_6aa6a08C_6aa6a08f_6aa6a0Ev
// family 0x06aa9f0 _ZN3per9at_6aa9f08C_6aa9f08f_6aa9f0Ev
// family 0x06aac70 _ZN3per9at_6aac708f_6aac70EPvPNS0_10C_6aac70_2E
// family 0x06ab3b0 _ZN3per9at_6ab3b08C_6ab3b08f_6ab3b0Ev
// family 0x06ab6e0 _ZN3per9at_6ab6e08C_6ab6e08f_6ab6e0Ejj
// family 0x06ac280 _ZN3per9at_6ac2808C_6ac2808f_6ac280Emm
// family 0x06af090 _ZN3per9at_6af0908C_6af0908f_6af090Em
