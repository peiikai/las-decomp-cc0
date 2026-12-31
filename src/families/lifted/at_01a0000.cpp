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

namespace per {
namespace at_1a0000 {
struct C_1a0000_0;
struct C_1a0000_1;
struct C_1a0000_0 {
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
    virtual Two v39(void*, void*);
};
struct C_1a0000_1 {
    C_1a0000_0* m0;
    Owner* m8;
};
void sub_0187ec0(void*) noexcept;
Two f_1a0000(C_1a0000_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    C_1a0000_0* x22_2;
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
    if (!isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        cw.on = true;
        new ((void*)&x21_2) Two(x22_2->v39(x1, x2));
        cw.on = false;
    }
    sub_0187ec0(x19_1);
    return x21_2;
}
}

namespace at_1aa150 {
struct C_1aa150 {
    void sub_001de40() noexcept;
    void f_1aa150() noexcept;
    char _0[0x16c0];
    unsigned short m16c0;
    unsigned short m16c2;
    unsigned short m16c4;
    unsigned char m16c6;
};
void sub_002c3a0(unsigned, unsigned, unsigned, unsigned);
void C_1aa150::f_1aa150() noexcept {
    unsigned x2_1 = m16c4;
    unsigned x3_1 = m16c6;
    unsigned x1_1 = m16c2;
    sub_002c3a0(m16c0, x1_1, x2_1, x3_1);
    sub_001de40();
}
}

namespace at_1aa560 {
struct C_1aa560_5;
struct C_1aa560_4;
struct C_1aa560;
struct C_1aa560_1;
struct C_1aa560_2;
struct C_1aa560_3;
struct C_1aa560_6;
struct C_1aa560_5 {
    void sub_01aa730(unsigned);
};
struct C_1aa560_4 {
};
struct C_1aa560 {
    void f_1aa560();
    char _0[0x80];
    C_1aa560_2* m80;
    char _88[0x1c8];
    C_1aa560_3* m250;
    char _258[0x8];
    C_1aa560_4 m260;
    char _261[0xd8f];
    C_1aa560_5 mff0;
    char _ff1[0x4ff];
    C_1aa560_1* m14f0;
    char _14f8[0x1c8];
    unsigned short m16c0;
    unsigned short m16c2;
    unsigned short m16c4;
};
struct C_1aa560_1 {
    C_1aa560_6* m0;
};
struct C_1aa560_2 {
    void sub_0fb68e0(void*);
};
struct C_1aa560_3 {
    char _0[0x78];
    unsigned char m78;
};
struct C_1aa560_6 {
    char _0[0xc0];
    void* mc0;
};
void sub_0022fd0(void*, void*);
unsigned sub_0023490(unsigned, void*);
void sub_002c3a0(unsigned, unsigned, unsigned, unsigned);
void C_1aa560::f_1aa560() {
    mff0.sub_01aa730(0);
    C_1aa560_1* x0_2 = m14f0;
    void* x8_2 = x0_2->m0->mc0;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0_2);
    C_1aa560_2* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb68e0(&m260);
    }
    C_1aa560_3* x0_4 = m250;
    if (x0_4 && x0_4->m78 != 4 && sub_0023490((unsigned)(unsigned long)x0_4, nullptr) >> 0 & 1) {
        sub_0022fd0(m250, nullptr);
    }
    unsigned x2_1 = m16c4;
    unsigned x1_3 = m16c2;
    sub_002c3a0(m16c0, x1_3, x2_1, 2);
}
}

namespace at_1ab440 {
struct C_1ab440;
struct C_1ab440_1;
struct C_1ab440_2;
struct C_1ab440 {
    void f_1ab440() noexcept;
    char _0[0x80];
    C_1ab440_2* m80;
    char _88[0x1448];
    void* m14d0;
    void* m14d8;
};
struct C_1ab440_1 {
    void* m0;
    void* m8;
};
struct C_1ab440_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_1ab440_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_1ab440_1 data_1cc6e10;
void C_1ab440::f_1ab440() noexcept {
    C_1ab440_1* x8_2;
    C_1ab440_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    m14d8 = x8_2->m8;
    m14d0 = x8_2->m0;
}
}

namespace at_1ab4a0 {
struct C_1ab4a0;
struct C_1ab4a0_1;
struct C_1ab4a0_2;
struct C_1ab4a0_3;
struct C_1ab4a0 {
    void f_1ab4a0();
    char _0[0x1510];
    C_1ab4a0_1* m1510;
    char _1518[0x18];
    void* m1530;
    Owner* m1538;
    char _1540[0x60];
    C_1ab4a0_3* m15a0;
    char _15a8[0x78];
    unsigned m1620;
};
struct C_1ab4a0_1 {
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
struct C_1ab4a0_2 {
    void* m0;
    Owner* m8;
};
struct C_1ab4a0_3 {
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
void C_1ab4a0::f_1ab4a0() {
    C_1ab4a0_1* x0_2;
    Owner* x20_1;
    Owner* x8_4;
    C_1ab4a0_2 fr0;
    m15a0->v21(0);
    x0_2 = m1510;
    fr0.m0 = m1530;
    x8_4 = m1538;
    fr0.m8 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1620 = 0;
}
}

namespace at_1ab7e0 {
struct C_1ab7e0_7;
struct C_1ab7e0_4;
struct C_1ab7e0_5;
struct C_1ab7e0;
struct C_1ab7e0_1;
struct C_1ab7e0_2;
struct C_1ab7e0_3;
struct C_1ab7e0_6;
struct C_1ab7e0_7 {
};
struct C_1ab7e0_4 {
    void sub_07cbe20(void*);
};
struct C_1ab7e0_5 {
    void sub_01aa730(unsigned);
};
struct C_1ab7e0 {
    void f_1ab7e0();
    char _0[0x8b0];
    C_1ab7e0_4 m8b0;
    char _8b1[0x123];
    unsigned char m9d4;
    char _9d5[0xf];
    unsigned char m9e4;
    char _9e5[0x60b];
    C_1ab7e0_5 mff0;
    char _ff1[0x51f];
    C_1ab7e0_1* m1510;
    char _1518[0x48];
    void* m1560;
    Owner* m1568;
    char _1570[0x40];
    C_1ab7e0_2* m15b0;
    char _15b8[0x18];
    C_1ab7e0_3* m15d0;
    char _15d8[0x50];
    C_1ab7e0_7 m1628;
    char _1629[0x6f];
    unsigned char m1698;
    char _1699[0x7];
    unsigned char m16a0;
};
struct C_1ab7e0_1 {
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
    virtual bool v23(unsigned);
};
struct C_1ab7e0_2 {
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
struct C_1ab7e0_3 {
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
struct C_1ab7e0_6 {
    void* m0;
    Owner* m8;
};
void C_1ab7e0::f_1ab7e0() {
    C_1ab7e0_1* x0_1;
    C_1ab7e0_2* x0_3;
    C_1ab7e0_3* x0_4;
    C_1ab7e0_1* x0_5;
    C_1ab7e0_4* x0_6;
    C_1ab7e0_5* x0_7;
    void* x1_5;
    Owner* x20_1;
    unsigned x8_14;
    Owner* x8_8;
    C_1ab7e0_6 fr0;
    x0_1 = m1510;
    if (x0_1->v23(0)) {
        x0_3 = m15b0;
        x0_3->v21(1);
        x0_4 = m15d0;
        x0_4->v21(1);
        x0_5 = m1510;
        fr0.m0 = m1560;
        x8_8 = m1568;
        fr0.m8 = x8_8;
        if (x8_8) {
            x8_8->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_3e = fr0.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x1_5 = &m1628;
        m1698 = 1;
        x0_6 = &m8b0;
        x0_6->sub_07cbe20(x1_5);
        x8_14 = m9d4 & 0xfffffffd;
        x0_7 = &mff0;
        m9e4 = 0;
        m9d4 = x8_14;
        x0_7->sub_01aa730(4);
        m16a0 = 1;
    }
}
}

namespace at_1ab950 {
struct C_1ab950;
struct C_1ab950_1;
struct C_1ab950_2;
struct C_1ab950_3;
struct C_1ab950 {
    void f_1ab950();
    char _0[0x1470];
    float m1470;
    unsigned short m1474;
    unsigned short m1476;
    char _1478[0x2c];
    unsigned m14a4;
    float m14a8;
    char _14ac[0x64];
    C_1ab950_1* m1510;
    char _1518[0x48];
    void* m1560;
    Owner* m1568;
    char _1570[0x133];
    unsigned char m16a3;
};
struct C_1ab950_1 {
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
struct C_1ab950_2 {
    void* m0;
    Owner* m8;
};
struct C_1ab950_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_1ab950_3 data_1c341f8;
void C_1ab950::f_1ab950() {
    float s0_2;
    C_1ab950_1* x0_1;
    unsigned x10_5;
    unsigned x11_2;
    Owner* x20_1;
    unsigned x8_13;
    unsigned x8_14;
    Owner* x8_2;
    unsigned x8_9;
    C_1ab950_2 fr0;
    x0_1 = m1510;
    fr0.m0 = m1560;
    x8_2 = m1568;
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
    m14a4 = 0;
    m14a8 = 0.25f;
    if (m16a3 != 0) {
        s0_2 = 0.06666667014360428f;
        x8_9 = 15;
    } else {
        x8_13 = data_1c341f8.m0;
        data_1c341f8.m0 = data_1c341f8.m4;
        x11_2 = data_1c341f8.mc;
        x8_14 = x8_13 ^ x8_13 << 11;
        data_1c341f8.m4 = data_1c341f8.m8;
        data_1c341f8.m8 = x11_2;
        x10_5 = x8_14 ^ x8_14 >> 8 ^ x11_2 ^ x11_2 >> 19;
        x8_9 = (x10_5 & 15) + 15;
        s0_2 = 1.0f / (float)(int)x8_9;
        data_1c341f8.mc = x10_5;
    }
    m1476 = x8_9;
    m1470 = s0_2;
    m1474 = 0;
}
}

namespace at_1abab0 {
struct C_1abab0_1;
struct C_1abab0;
struct C_1abab0_1 {
    void sub_01aa730(unsigned);
};
struct C_1abab0 {
    unsigned sub_01ac5a0();
    void f_1abab0();
    char _0[0xff0];
    C_1abab0_1 mff0;
    char _ff1[0x483];
    short m1474;
    short m1476;
};
void C_1abab0::f_1abab0() {
    if (sub_01ac5a0() >> 0 & 1) {
        mff0.sub_01aa730(6);
        return;
    }
    if ((int)m1474 < (int)m1476) {
        return;
    }
    mff0.sub_01aa730(4);
}
}

namespace at_1abb10 {
struct C_1abb10 {
    void sub_01ac810();
    void f_1abb10();
    char _0[0x14a4];
    unsigned m14a4;
    float m14a8;
};
void C_1abb10::f_1abb10() {
    sub_01ac810();
    m14a4 = 0;
    m14a8 = 0.25f;
}
}

namespace at_1abdc0 {
struct C_1abdc0;
struct C_1abdc0_1;
struct C_1abdc0_2;
struct C_1abdc0 {
    void f_1abdc0();
    char _0[0x1470];
    unsigned long m1470;
    char _1478[0x2c];
    float m14a4;
    float m14a8;
    char _14ac[0x8];
    unsigned m14b4;
    float m14b8;
    char _14bc[0x54];
    C_1abdc0_1* m1510;
    char _1518[0x38];
    void* m1550;
    Owner* m1558;
    char _1560[0xc0];
    unsigned m1620;
};
struct C_1abdc0_1 {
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
struct C_1abdc0_2 {
    void* m0;
    Owner* m8;
};
void C_1abdc0::f_1abdc0() {
    C_1abdc0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_1abdc0_2 fr0;
    x0_1 = m1510;
    fr0.m0 = m1550;
    x8_2 = m1558;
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
    m14a4 = 0.032f;
    m14a8 = 0.25f;
    m14b4 = 268435440;
    m14b8 = 0.5f;
    m1620 = 0;
    m1470 = 0x10400003b7c0fc1ul;
}
}

namespace at_1ac080 {
struct C_1ac080;
struct C_1ac080_1;
struct C_1ac080 {
    void f_1ac080();
    char _0[0x1510];
    C_1ac080_1* m1510;
};
struct C_1ac080_1 {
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
    virtual void v27(float);
};
void C_1ac080::f_1ac080() {
    m1510->v27(1.0f);
}
}

namespace at_1ac0a0 {
struct C_1ac0a0 {
    void f_1ac0a0();
    char _0[0x14a4];
    unsigned m14a4;
    float m14a8;
};
void C_1ac0a0::f_1ac0a0() {
    m14a4 = 0;
    m14a8 = 0.25f;
}
}

namespace at_1ac450 {
struct C_1ac450_5;
struct C_1ac450_3;
struct C_1ac450_4;
struct C_1ac450;
struct C_1ac450_1;
struct C_1ac450_2;
struct C_1ac450_5 {
};
struct C_1ac450_3 {
    void sub_07cbe20(void*);
};
struct C_1ac450_4 {
    void sub_01aa730(unsigned);
};
struct C_1ac450 {
    void f_1ac450();
    char _0[0x8b0];
    C_1ac450_3 m8b0;
    char _8b1[0x123];
    unsigned char m9d4;
    char _9d5[0xf];
    unsigned char m9e4;
    char _9e5[0x60b];
    C_1ac450_4 mff0;
    char _ff1[0x51f];
    C_1ac450_1* m1510;
    char _1518[0x98];
    C_1ac450_2* m15b0;
    char _15b8[0x70];
    C_1ac450_5 m1628;
    char _1629[0x6f];
    unsigned char m1698;
};
struct C_1ac450_1 {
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
    virtual bool v23(unsigned);
};
struct C_1ac450_2 {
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
void C_1ac450::f_1ac450() {
    C_1ac450_1* x0_1 = m1510;
    if (x0_1->v23(0)) {
        C_1ac450_2* x0_3 = m15b0;
        x0_3->v21(0);
        void* x1_3 = &m1628;
        m1698 = 2;
        C_1ac450_3* x0_4 = &m8b0;
        x0_4->sub_07cbe20(x1_3);
        unsigned x8_7 = m9d4 & 0xfffffffd;
        m9e4 = 0;
        C_1ac450_4* x0_5 = &mff0;
        m9d4 = x8_7;
        x0_5->sub_01aa730(0);
        return;
    }
}
}

namespace at_1ac570 {
struct C_1ac570;
struct C_1ac570_4;
struct C_1ac570_1;
struct C_1ac570_2;
struct C_1ac570_3;
struct C_1ac570 {
    void f_1ac570(C_1ac570_2* x1, C_1ac570_3* x2);
    char _0[0x8];
    C_1ac570_1* m8;
};
struct C_1ac570_4 {
    void sub_01aa730(unsigned);
};
struct C_1ac570_1 {
    char _0[0xff0];
    C_1ac570_4 mff0;
};
struct C_1ac570_2 {
    unsigned char m0;
};
struct C_1ac570_3 {
    unsigned char m0;
};
void C_1ac570::f_1ac570(C_1ac570_2* x1, C_1ac570_3* x2) {
    C_1ac570_1* x8_1 = m8;
    unsigned x9_1 = x1->m0;
    unsigned x1_1 = x2->m0;
    if (x9_1 < 2 || x1_1 != 5) {
        x8_1->mff0.sub_01aa730(x1_1);
        return;
    }
    x8_1->mff0.sub_01aa730(3);
}
}

namespace at_1ac5a0 {
struct C_1ac5a0;
struct C_1ac5a0_1;
struct C_1ac5a0_2;
struct C_1ac5a0_3;
struct C_1ac5a0_4;
struct C_1ac5a0_5;
struct C_1ac5a0 {
    unsigned f_1ac5a0();
    char _0[0x80];
    C_1ac5a0_5* m80;
};
struct C_1ac5a0_1 {
    V4 m0;
};
struct C_1ac5a0_2 {
    char _0[0x4b8];
    C_1ac5a0_3* m4b8;
    Owner* m4c0;
};
struct C_1ac5a0_3 {
    char _0[0x80];
    C_1ac5a0_4* m80;
};
struct C_1ac5a0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_1ac5a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_1ac5a0_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_1ac5a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_1ac5a0_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_1ac5a0::f_1ac5a0() {
    unsigned x20_3;
    C_1ac5a0_1* x21_4;
    C_1ac5a0_1* x8_6;
    C_1ac5a0_2* x19_1 = (C_1ac5a0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_1ac5a0_3* x21_2 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (!x22_1) {
        x20_3 = 1;
    } else {
        C_1ac5a0_4* x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x21_4 = &x21_3->mb0;
        } else {
            x21_4 = &data_1cc6e10;
        }
        C_1ac5a0_5* x20_2 = m80;
        if (!x20_2) {
            x8_6 = &data_1cc6e10;
        } else {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x8_6 = &x20_2->mb0;
        }
        V4 q0_2 = vSub(x21_4->m0, x8_6->m0);
        x20_3 = vGet(vDot(q0_2, q0_2), 0) > 90.25f;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_3;
}
}

namespace at_1ac790 {
struct C_1ac790;
struct C_1ac790_1;
struct C_1ac790_2;
struct C_1ac790 {
    unsigned f_1ac790() noexcept;
    char _0[0x80];
    C_1ac790_2* m80;
    char _88[0x1458];
    V4 m14e0;
};
struct C_1ac790_1 {
    V4 m0;
};
struct C_1ac790_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_1ac790_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_1ac790_1 data_1cc6e10;
unsigned C_1ac790::f_1ac790() noexcept {
    C_1ac790_1* x8_2;
    C_1ac790_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m14e0);
    V4 q0_3 = vMul(q0_2, q0_2);
    V4 q0_4 = vMix2(q0_3, q0_3, 0, 2);
    return vGet(vPair2(q0_4, q0_4), 0) < 0.5625f;
}
}

namespace at_1ad6a0 {
struct C_1ad6a0;
struct C_1ad6a0_1;
struct C_1ad6a0_2;
struct C_1ad6a0 {
    void f_1ad6a0(void* x1, void* x2);
    C_1ad6a0_2* m0;
    Owner* m8;
};
struct C_1ad6a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1ad6a0_2 {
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
void C_1ad6a0::f_1ad6a0(void* x1, void* x2) {
    Owner* x0_1;
    C_1ad6a0_1* x0_2;
    C_1ad6a0_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_1ad6a0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->v41(x1, x2, 0);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_1ad8d0 {
struct C_1ad8d0;
struct C_1ad8d0_1;
struct C_1ad8d0_2;
struct C_1ad8d0 {
    void f_1ad8d0(void* x1, void* x2);
    C_1ad8d0_2* m0;
    Owner* m8;
};
struct C_1ad8d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1ad8d0_2 {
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
void C_1ad8d0::f_1ad8d0(void* x1, void* x2) {
    Owner* x0_1;
    C_1ad8d0_1* x0_2;
    C_1ad8d0_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_1ad8d0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->v40(x1, x2);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_1ada30 {
struct C_1ada30_0;
struct C_1ada30_1;
struct C_1ada30_0 {
    char _0[0x20];
    C_1ada30_1* m20;
    void* m28;
};
struct C_1ada30_1 {
    char _0[0xd];
    unsigned char md;
};
unsigned long sub_00b3d40(unsigned, void*);
unsigned long f_1ada30(void* x0, void* x1, C_1ada30_0* x2) {
    return sub_00b3d40(x2->m20->md, x2->m28) & 65535;
}
}

namespace at_1adaf0 {
struct C_1adaf0;
struct C_1adaf0_1;
struct C_1adaf0_2;
struct C_1adaf0_3;
struct C_1adaf0_4;
struct C_1adaf0 {
    void f_1adaf0(C_1adaf0_1* x1);
    char _0[0x8];
    C_1adaf0_2* m8;
};
struct C_1adaf0_1 {
    C_1adaf0_3* m0;
};
struct C_1adaf0_2 {
    void sub_01adb10(void*);
};
struct C_1adaf0_3 {
    char _0[0x158];
    C_1adaf0_4* m158;
};
struct C_1adaf0_4 {
    char _0[0x38];
    void* m38;
};
void C_1adaf0::f_1adaf0(C_1adaf0_1* x1) {
    m8->sub_01adb10(x1->m0->m158->m38);
}
}

namespace at_1adb10 {
struct C_1adb10_2;
struct C_1adb10;
struct C_1adb10_1;
struct C_1adb10_2 {
    void sub_01aa730(unsigned);
};
struct C_1adb10 {
    void f_1adb10(unsigned long x1);
    char _0[0xff0];
    C_1adb10_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_1adb10_1 {
    void sub_003ed00(unsigned);
    void* m0;
    Owner* m8;
};
void C_1adb10::f_1adb10(unsigned long x1) {
    Owner* x19_2;
    Owner* x20_1;
    Owner* x20_2;
    unsigned x21_2;
    void* x8_1;
    C_1adb10_1 fr0;
    fr0.sub_003ed00((unsigned)x1);
    x8_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x21_2 = mffd;
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x21_2 == 0) {
L1adba4:;
            mff0.sub_01aa730(1);
        }
    } else {
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_1adda0 {
struct C_1adda0;
struct C_1adda0_1;
struct C_1adda0_2;
struct C_1adda0 {
    void f_1adda0(unsigned p1, void* x2, void* x3);
    C_1adda0_1* m0;
    Owner* m8;
};
struct C_1adda0_1 {
    void sub_01ade80(void*, void*, void*);
};
struct C_1adda0_2 {
    unsigned short m0;
    char _2[0x2];
};
void C_1adda0::f_1adda0(unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x0_2;
    C_1adda0_1* x0_3;
    unsigned short frc_; C_1adda0_2& frc = *(C_1adda0_2*)&frc_;
    frc.m0 = p1;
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
    if (x0_3) {
        {
        auto c4_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->sub_01ade80(&frc, x2, x3);
        c4.on = false;
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_1ade80 {
struct C_1ade80_6;
struct C_1ade80;
struct C_1ade80_1;
struct C_1ade80_2;
struct C_1ade80_3;
struct C_1ade80_4;
struct C_1ade80_5;
struct C_1ade80_6 {
    void sub_07d4cd0();
};
struct C_1ade80 {
    void sub_01a47b0(void*, void*, void*);
    void f_1ade80(C_1ade80_3* x1, C_1ade80_4* x2, void* x3);
    char _0[0xbd0];
    C_1ade80_6 mbd0;
    char _bd1[0x91f];
    C_1ade80_2* m14f0;
};
struct C_1ade80_1 {
    char _0[0xa0];
    unsigned short ma0;
};
struct C_1ade80_2 {
    char _0[0xb0];
    V4 mb0;
};
struct C_1ade80_3 {
    unsigned char m0;
};
struct C_1ade80_4 {
    char _0[0x10];
    C_1ade80_1* m10;
    Owner* m18;
};
struct C_1ade80_5 {
    float m0;
};
extern C_1ade80_5 data_1cc6e88;
void C_1ade80::f_1ade80(C_1ade80_3* x1, C_1ade80_4* x2, void* x3) {
    sub_01a47b0(x1, x2, x3);
    if (x1->m0 != 3) {
        Owner* x0_1 = x2->m18;
        if (x0_1) {
            Owner* x0_2 = x0_1->lock();
            if (x0_2) {
                C_1ade80_1* x8_2 = x2->m10;
                if (x8_2 && x8_2->ma0 - 21 <= 1u) {
                    C_1ade80_2* x8_5 = m14f0;
                    float s8_1 = data_1cc6e88.m0;
                    float s9_1 = *(float*)((char*)x8_5 + 180);
                    mbd0.sub_07d4cd0();
                    m14f0->mb0 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s9_1 + s8_1 * -9.800000190734863f), 0, 4, 2, 3);
                }
                x0_2->__release_shared();
            }
        }
    }
}
}

namespace at_1ae0c0 {
struct C_1ae0c0;
struct C_1ae0c0_1;
struct C_1ae0c0_2;
struct C_1ae0c0 {
    void f_1ae0c0(unsigned p1, void* x2, void* x3);
    C_1ae0c0_1* m0;
    Owner* m8;
};
struct C_1ae0c0_1 {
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
    virtual void v38(void*, void*, void*);
};
struct C_1ae0c0_2 {
    unsigned short m0;
    char _2[0x2];
};
void C_1ae0c0::f_1ae0c0(unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x0_2;
    C_1ae0c0_1* x0_3;
    unsigned short frc_; C_1ae0c0_2& frc = *(C_1ae0c0_2*)&frc_;
    frc.m0 = p1;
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
    if (x0_3) {
        {
        auto c4_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v38(&frc, x2, x3);
        c4.on = false;
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_1ae2f0 {
struct C_1ae2f0;
struct C_1ae2f0_1;
struct C_1ae2f0 {
    bool f_1ae2f0(void* x1);
    C_1ae2f0_1* m0;
    Owner* m8;
};
struct C_1ae2f0_1 {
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
    virtual bool v37(void*);
};
bool C_1ae2f0::f_1ae2f0(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_1ae2f0_1* x0_3;
    bool x0_4;
    bool x20_2;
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
        x0_4 = x0_3->v37(x1);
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

namespace at_1ae750 {
struct C_1ae750;
struct C_1ae750_1;
struct C_1ae750 {
    C_1ae750_1 f_1ae750(void* x1, float s0, float s1);
    char _0[0x28c];
    float m28c;
    float m290;
    unsigned char m294;
    unsigned char m295;
};
struct C_1ae750_1 {
    void sub_01ae7b0(void*, void*, unsigned, unsigned, V4, V4, V4, V4);
    C_1ae750_1() {}
    C_1ae750_1(const C_1ae750_1&);
};
C_1ae750_1 C_1ae750::f_1ae750(void* x1, float s0, float s1) {
    C_1ae750_1 result;
    result.sub_01ae7b0(this, x1, m294, m295, vOne(s0), vOne(s1), vOne(m28c), vOne(m290));
    return result;
}
}

}
// family 0x01a0000 _ZN3per9at_1a00008f_1a0000EPNS0_10C_1a0000_1EPvS3_
// family 0x01aa150 _ZN3per9at_1aa1508C_1aa1508f_1aa150Ev
// family 0x01aa560 _ZN3per9at_1aa5608C_1aa5608f_1aa560Ev
// family 0x01ab440 _ZN3per9at_1ab4408C_1ab4408f_1ab440Ev
// family 0x01ab4a0 _ZN3per9at_1ab4a08C_1ab4a08f_1ab4a0Ev
// family 0x01ab7e0 _ZN3per9at_1ab7e08C_1ab7e08f_1ab7e0Ev
// family 0x01ab950 _ZN3per9at_1ab9508C_1ab9508f_1ab950Ev
// family 0x01abab0 _ZN3per9at_1abab08C_1abab08f_1abab0Ev
// family 0x01abb10 _ZN3per9at_1abb108C_1abb108f_1abb10Ev
// family 0x01abdc0 _ZN3per9at_1abdc08C_1abdc08f_1abdc0Ev
// family 0x01ac080 _ZN3per9at_1ac0808C_1ac0808f_1ac080Ev
// family 0x01ac0a0 _ZN3per9at_1ac0a08C_1ac0a08f_1ac0a0Ev
// family 0x01ac450 _ZN3per9at_1ac4508C_1ac4508f_1ac450Ev
// family 0x01ac570 _ZN3per9at_1ac5708C_1ac5708f_1ac570EPNS0_10C_1ac570_2EPNS0_10C_1ac570_3E
// family 0x01ac5a0 _ZN3per9at_1ac5a08C_1ac5a08f_1ac5a0Ev
// family 0x01ac790 _ZN3per9at_1ac7908C_1ac7908f_1ac790Ev
// family 0x01ad6a0 _ZN3per9at_1ad6a08C_1ad6a08f_1ad6a0EPvS2_
// family 0x01ad8d0 _ZN3per9at_1ad8d08C_1ad8d08f_1ad8d0EPvS2_
// family 0x01ada30 _ZN3per9at_1ada308f_1ada30EPvS1_PNS0_10C_1ada30_0E
// family 0x01adaf0 _ZN3per9at_1adaf08C_1adaf08f_1adaf0EPNS0_10C_1adaf0_1E
// family 0x01adb10 _ZN3per9at_1adb108C_1adb108f_1adb10Em
// family 0x01adda0 _ZN3per9at_1adda08C_1adda08f_1adda0EjPvS2_
// family 0x01ade80 _ZN3per9at_1ade808C_1ade808f_1ade80EPNS0_10C_1ade80_3EPNS0_10C_1ade80_4EPv
// family 0x01ae0c0 _ZN3per9at_1ae0c08C_1ae0c08f_1ae0c0EjPvS2_
// family 0x01ae2f0 _ZN3per9at_1ae2f08C_1ae2f08f_1ae2f0EPv
// family 0x01ae750 _ZN3per9at_1ae7508C_1ae7508f_1ae750EPvff
