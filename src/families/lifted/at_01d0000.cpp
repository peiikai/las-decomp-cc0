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
namespace at_1d4190 {
struct C_1d4190_6;
struct C_1d4190_5;
struct C_1d4190_4;
struct C_1d4190_3;
struct C_1d4190;
struct C_1d4190_1;
struct C_1d4190_2;
struct C_1d4190_6 {
    void sub_015c960();
};
struct C_1d4190_5 {
    void sub_0fd3b20();
};
struct C_1d4190_4 {
    void sub_01d2690();
};
struct C_1d4190_3 {
};
struct C_1d4190 {
    void sub_01d29e0();
    void f_1d4190();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_1d4190_3 m1000;
    char _1001[0x1f];
    C_1d4190_2* m1020;
    char _1028[0x288];
    C_1d4190_4 m12b0;
    char _12b1[0x127];
    Owner* m13d8;
    char _13e0[0x8];
    Owner* m13e8;
    char _13f0[0x8];
    Owner* m13f8;
    char _1400[0x8];
    Owner* m1408;
    char _1410[0x8];
    Owner* m1418;
    char _1420[0x8];
    Owner* m1428;
    char _1430[0x8];
    Owner* m1438;
    char _1440[0x8];
    Owner* m1448;
    char _1450[0x8];
    void* m1458;
    char _1460[0x8];
    Owner* m1468;
    C_1d4190_1* m1470;
    C_1d4190_1* m1478;
    char _1480[0x60];
    Owner* m14e0;
    char _14e8[0x8];
    C_1d4190_5 m14f0;
    char _14f1[0x15f];
    C_1d4190_6 m1650;
};
struct C_1d4190_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_1d4190_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b609c8;
extern char data_1b670c8;
void C_1d4190::f_1d4190() {
    m0 = &data_1b670c8;
    m1650.sub_015c960();
    m14f0.sub_0fd3b20();
    Owner* x0_3 = m14e0;
    if (x0_3) {
        x0_3->__release_weak();
    }
    C_1d4190_1* x21_1 = m1470;
    m1458 = &data_1b609c8;
    if (x21_1) {
        C_1d4190_1* x22_1 = m1478;
        while (x22_1 != x21_1) {
            Owner* x20_10 = x22_1[-1].m8;
            x22_1 = x22_1 - 1;
            if (x20_10) {
                x20_10->__release_shared();
            }
        }
        C_1d4190_1* x0_7 = m1470;
        m1478 = x21_1;
        ::operator delete(x0_7);
    }
    Owner* x20_1 = m1468;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1448;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1438;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1428;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1418;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1408;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m13f8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m13e8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m13d8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    m12b0.sub_01d2690();
    C_1d4190_2* x0_5p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_01d29e0();
}
}

namespace at_1d6680 {
struct C_1d6680_1;
struct C_1d6680;
struct C_1d6680_1 {
    void sub_0fd4470();
};
struct C_1d6680 {
    void sub_001de40() noexcept;
    void sub_01d7b30();
    void f_1d6680() noexcept;
    char _0[0x14f0];
    C_1d6680_1 m14f0;
};
void C_1d6680::f_1d6680() noexcept {
    sub_01d7b30();
    m14f0.sub_0fd4470();
    sub_001de40();
}
}

namespace at_1d6ba0 {
struct C_1d6ba0_3;
struct C_1d6ba0_2;
struct C_1d6ba0;
struct C_1d6ba0_1;
struct C_1d6ba0_4;
struct C_1d6ba0_3 {
    void sub_01d6f00(unsigned);
};
struct C_1d6ba0_2 {
};
struct C_1d6ba0 {
    void f_1d6ba0();
    char _0[0x80];
    C_1d6ba0_1* m80;
    char _88[0x1d8];
    C_1d6ba0_2 m260;
    char _261[0xd8f];
    C_1d6ba0_3 mff0;
    char _ff1[0x41f];
    C_1d6ba0_4* m1410;
    char _1418[0xb8];
    unsigned m14d0;
    char _14d4[0x1c4];
    unsigned m1698;
    unsigned char m169c;
};
struct C_1d6ba0_1 {
    void sub_0fb68e0(void*);
};
struct C_1d6ba0_4 {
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
void C_1d6ba0::f_1d6ba0() {
    C_1d6ba0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m1410->v24();
    m14d0 = 12;
    m1698 = 0;
    m169c = 0;
    mff0.sub_01d6f00(0);
}
}

namespace at_1d7e40 {
struct C_1d7e40_2;
struct C_1d7e40;
struct C_1d7e40_1;
struct C_1d7e40_3;
struct C_1d7e40_2 {
    bool sub_01d6f00(unsigned);
};
struct C_1d7e40 {
    void f_1d7e40();
    char _0[0xff0];
    C_1d7e40_2 mff0;
    char _ff1[0x41f];
    C_1d7e40_1* m1410;
    char _1418[0xb9];
    unsigned char m14d1;
    char _14d2[0x1c6];
    float m1698;
    unsigned char m169c;
};
struct C_1d7e40_1 {
    char _0[0x160];
    C_1d7e40_3* m160;
    char _168[0x128];
    float m290;
};
struct C_1d7e40_3 {
    char _0[0x4];
    float m4;
};
void C_1d7e40::f_1d7e40() {
    if (m14d1 == 0) {
        C_1d7e40_1* x9_2 = m1410;
        float s0_1 = x9_2->m160->m4;
        if (!(x9_2->m290 <= s0_1 * s0_1)) {
            return;
        }
        m14d1 = 1;
        m169c = 1;
        return;
    }
    if (m1698 <= 0.0f) {
        mff0.sub_01d6f00(4);
        return;
    }
}
}

namespace at_1d8000 {
struct C_1d8000_1;
struct C_1d8000;
struct C_1d8000_2;
struct C_1d8000_1 {
    void sub_01d6f00(unsigned);
};
struct C_1d8000 {
    void f_1d8000();
    char _0[0xff0];
    C_1d8000_1 mff0;
    char _ff1[0x3ef];
    C_1d8000_2* m13e0;
    char _13e8[0xe8];
    unsigned char m14d0;
};
struct C_1d8000_2 {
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
void C_1d8000::f_1d8000() {
    if (m14d0 == 12 || m13e0->v23(0) >> 0 & 1) {
        mff0.sub_01d6f00(0);
        return;
    }
}
}

namespace at_1d8060 {
struct C_1d8060 {
    void sub_01d7b30();
    void sub_01da9b0(unsigned, float);
    void f_1d8060();
    char _0[0x1698];
    float m1698;
    unsigned char m169c;
};
float sub_01dab40(float, float);
void C_1d8060::f_1d8060() {
    sub_01da9b0(4, 0.0f);
    m1698 = sub_01dab40(0.6666669845581055f, 1.3333330154418945f);
    m169c = 1;
    sub_01d7b30();
}
}

namespace at_1d80b0 {
struct C_1d80b0_2;
struct C_1d80b0;
struct C_1d80b0_1;
struct C_1d80b0_3;
struct C_1d80b0_2 {
    void sub_01d6f00(unsigned);
};
struct C_1d80b0 {
    void f_1d80b0();
    char _0[0xff0];
    C_1d80b0_2 mff0;
    char _ff1[0x41f];
    C_1d80b0_1* m1410;
    char _1418[0xb9];
    unsigned char m14d1;
    char _14d2[0x1];
    unsigned char m14d3;
    char _14d4[0x1c4];
    float m1698;
};
struct C_1d80b0_1 {
    char _0[0x160];
    C_1d80b0_3* m160;
    char _168[0x128];
    float m290;
};
struct C_1d80b0_3 {
    char _0[0x4];
    float m4;
};
void C_1d80b0::f_1d80b0() {
    float s0_1;
    C_1d80b0_1* x8_1;
    x8_1 = m1410;
    s0_1 = x8_1->m160->m4;
    if (x8_1->m290 <= s0_1 * s0_1) {
        goto L1d80f4;
    }
n1:;
    if (m14d1 != 0) {
        goto L1d80fc;
    }
n2:;
    if (m14d3 != 0) {
        goto L1d8108;
    }
n3:;
    mff0.sub_01d6f00(1);
    return;
L1d80f4:;
    m14d1 = 1;
L1d80fc:;
    if (m1698 <= 0.0f) {
        goto L1d810c;
    }
L1d8108:;
    return;
L1d810c:;
    mff0.sub_01d6f00(3);
}
}

namespace at_1d8550 {
struct C_1d8550 {
    void sub_01da9b0(unsigned, float);
    void f_1d8550();
    char _0[0x14d2];
    unsigned char m14d2;
};
void C_1d8550::f_1d8550() {
    sub_01da9b0((m14d2 == 0 ? 3 : 8), 0.10000000149011612f);
}
}

namespace at_1d8580 {
struct C_1d8580_1;
struct C_1d8580;
struct C_1d8580_2;
struct C_1d8580_1 {
    void sub_01d6f00(unsigned);
};
struct C_1d8580 {
    void f_1d8580();
    char _0[0xff0];
    C_1d8580_1 mff0;
    char _ff1[0x3ef];
    C_1d8580_2* m13e0;
    char _13e8[0xe8];
    unsigned char m14d0;
};
struct C_1d8580_2 {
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
void C_1d8580::f_1d8580() {
    if (m14d0 == 12 || m13e0->v23(0) >> 0 & 1) {
        mff0.sub_01d6f00(2);
        return;
    }
}
}

namespace at_1d85e0 {
struct C_1d85e0 {
    void sub_01da9b0(unsigned, float);
    void f_1d85e0();
};
void C_1d85e0::f_1d85e0() {
    sub_01da9b0(2, 0.10000000149011612f);
}
}

namespace at_1d8650 {
struct C_1d8650;
struct C_1d8650_1;
struct C_1d8650_2;
struct C_1d8650 {
    void f_1d8650();
    char _0[0x14d0];
    unsigned char m14d0;
    char _14d1[0x19f];
    C_1d8650_1* m1670;
    char _1678[0x8];
    void* m1680;
    Owner* m1688;
    char _1690[0x8];
    float m1698;
    unsigned char m169c;
};
struct C_1d8650_1 {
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
struct C_1d8650_2 {
    void* m0;
    Owner* m8;
};
float sub_01dab40(float, float);
void C_1d8650::f_1d8650() {
    C_1d8650_1* x0_1;
    C_1d8650_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_1d8650_2 fr0;
    x0_1 = m1670;
    fr0.m0 = m1680;
    x8_2 = m1688;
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
    x0_2 = m1670;
    x0_2->v24(0.0f);
    m14d0 = 7;
    m1698 = sub_01dab40(0.016666999086737633f, 0.03333299979567528f);
    m169c = 0;
}
}

namespace at_1d88b0 {
struct C_1d88b0;
struct C_1d88b0_1;
struct C_1d88b0_2;
struct C_1d88b0 {
    void sub_01da9b0(unsigned, float);
    void f_1d88b0();
    char _0[0x13f0];
    C_1d88b0_1* m13f0;
    char _13f8[0x8];
    C_1d88b0_2* m1400;
    char _1408[0xc9];
    unsigned char m14d1;
    unsigned char m14d2;
    unsigned char m14d3;
};
struct C_1d88b0_1 {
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
struct C_1d88b0_2 {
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
void C_1d88b0::f_1d88b0() {
    sub_01da9b0((m14d2 == 0 ? 10 : 9), 0.10000000149011612f);
    m13f0->v21(0);
    m1400->v21(0);
    m14d3 = m14d1 ^ 1;
}
}

namespace at_1d8930 {
struct C_1d8930_1;
struct C_1d8930;
struct C_1d8930_2;
struct C_1d8930_1 {
    void sub_01d6f00(unsigned);
};
struct C_1d8930 {
    void f_1d8930();
    char _0[0xff0];
    C_1d8930_1 mff0;
    char _ff1[0x3ef];
    C_1d8930_2* m13e0;
    char _13e8[0xe8];
    unsigned char m14d0;
};
struct C_1d8930_2 {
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
void C_1d8930::f_1d8930() {
    if (m14d0 == 12 || m13e0->v23(0) >> 0 & 1) {
        mff0.sub_01d6f00(4);
        return;
    }
}
}

namespace at_1d8a50 {
struct C_1d8a50_1;
struct C_1d8a50;
struct C_1d8a50_2;
struct C_1d8a50_1 {
    void sub_01d6f00(unsigned);
};
struct C_1d8a50 {
    void f_1d8a50();
    char _0[0xff0];
    C_1d8a50_1 mff0;
    char _ff1[0x3ef];
    C_1d8a50_2* m13e0;
    char _13e8[0xe8];
    unsigned char m14d0;
};
struct C_1d8a50_2 {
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
void C_1d8a50::f_1d8a50() {
    if (m14d0 == 12 || m13e0->v23(0) >> 0 & 1) {
        mff0.sub_01d6f00(9);
        return;
    }
}
}

namespace at_1d90a0 {
struct C_1d90a0;
struct C_1d90a0_1;
struct C_1d90a0 {
    void f_1d90a0();
    C_1d90a0_1* m0;
    Owner* m8;
};
struct C_1d90a0_1 {
    void sub_01d9180();
};
void C_1d90a0::f_1d90a0() {
    Owner* x0_2;
    C_1d90a0_1* x20_2;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x20_2 = nullptr;
    } else {
        x20_2 = m0;
    }
    if (isAlive(RareCopy((const void*)x20_2, (Owner*)x0_2))) {
        x20_2->sub_01d9180();
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_1da8b0 {
struct C_1da8b0_0;
struct C_1da8b0_1;
struct C_1da8b0_2;
struct C_1da8b0_3;
struct C_1da8b0_0 {
    V4 sub_0899f40(unsigned, unsigned, unsigned);
};
struct C_1da8b0_1 {
    unsigned char m0;
};
struct C_1da8b0_2 {
    unsigned m0;
};
struct C_1da8b0_3 {
    unsigned m0;
};
V4 f_1da8b0(void* x0, C_1da8b0_0* x1, C_1da8b0_1* x2, C_1da8b0_2* x3, C_1da8b0_3* x4) {
    unsigned x8_1 = x3->m0;
    unsigned x3_1 = x4->m0;
    return vAdd(x1->sub_0899f40(x2->m0, x8_1, x3_1), vMake(0.0f, 0.5f, 0.0f, 0.0f));
}
}

namespace at_1da960 {
struct C_1da960;
struct C_1da960_1;
struct C_1da960_2;
struct C_1da960_3;
struct C_1da960_4;
struct C_1da960_5;
struct C_1da960 {
    V4 f_1da960(C_1da960_1* x1, C_1da960_2* x2, C_1da960_3* x3, C_1da960_4* x4);
    char _0[0x8];
    C_1da960_5* m8;
};
struct C_1da960_1 {
    V4 sub_089a190(unsigned, unsigned, unsigned);
};
struct C_1da960_2 {
    unsigned char m0;
};
struct C_1da960_3 {
    unsigned m0;
};
struct C_1da960_4 {
    unsigned m0;
};
struct C_1da960_5 {
    V4 m0;
};
V4 C_1da960::f_1da960(C_1da960_1* x1, C_1da960_2* x2, C_1da960_3* x3, C_1da960_4* x4) {
    unsigned x8_1 = x3->m0;
    unsigned x3_1 = x4->m0;
    unsigned x1_1 = x2->m0;
    V4 q0_1 = x1->sub_089a190(x1_1, x8_1, x3_1);
    return vAdd(q0_1, m8->m0);
}
}

namespace at_1dab40 {
struct C_1dab40_0 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_1dab40_0 data_1c341f8;
float f_1dab40(float s0, float s1) {
    unsigned x9_1 = data_1c341f8.m0;
    float s0_1 = (s0 > s1 ? s1 : s0);
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    return s0_1 + (s1 - s0_1) * ((float)x9_5 * 2.3283064365386963e-10f);
}
}

}
// family 0x01d4190 _ZN3per9at_1d41908C_1d41908f_1d4190Ev
// family 0x01d6680 _ZN3per9at_1d66808C_1d66808f_1d6680Ev
// family 0x01d6ba0 _ZN3per9at_1d6ba08C_1d6ba08f_1d6ba0Ev
// family 0x01d7e40 _ZN3per9at_1d7e408C_1d7e408f_1d7e40Ev
// family 0x01d8000 _ZN3per9at_1d80008C_1d80008f_1d8000Ev
// family 0x01d8060 _ZN3per9at_1d80608C_1d80608f_1d8060Ev
// family 0x01d80b0 _ZN3per9at_1d80b08C_1d80b08f_1d80b0Ev
// family 0x01d8550 _ZN3per9at_1d85508C_1d85508f_1d8550Ev
// family 0x01d8580 _ZN3per9at_1d85808C_1d85808f_1d8580Ev
// family 0x01d85e0 _ZN3per9at_1d85e08C_1d85e08f_1d85e0Ev
// family 0x01d8650 _ZN3per9at_1d86508C_1d86508f_1d8650Ev
// family 0x01d88b0 _ZN3per9at_1d88b08C_1d88b08f_1d88b0Ev
// family 0x01d8930 _ZN3per9at_1d89308C_1d89308f_1d8930Ev
// family 0x01d8a50 _ZN3per9at_1d8a508C_1d8a508f_1d8a50Ev
// family 0x01d90a0 _ZN3per9at_1d90a08C_1d90a08f_1d90a0Ev
// family 0x01da8b0 _ZN3per9at_1da8b08f_1da8b0EPvPNS0_10C_1da8b0_0EPNS0_10C_1da8b0_1EPNS0_10C_1da8b0_2EPNS0_10C_1da8b0_3E
// family 0x01da960 _ZN3per9at_1da9608C_1da9608f_1da960EPNS0_10C_1da960_1EPNS0_10C_1da960_2EPNS0_10C_1da960_3EPNS0_10C_1da960_4E
// family 0x01dab40 _ZN3per9at_1dab408f_1dab40Eff
