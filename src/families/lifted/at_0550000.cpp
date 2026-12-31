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
namespace at_555420 {
struct C_555420;
struct C_555420_1;
struct C_555420_2;
struct C_555420_3;
struct C_555420 {
    float f_555420();
    char _0[0x1440];
    float m1440;
    unsigned short m1444;
    unsigned short m1446;
    char _1448[0x20];
    C_555420_1* m1468;
    char _1470[0x28];
    void* m1498;
    Owner* m14a0;
    char _14a8[0x9c];
    unsigned m1544;
    float m1548;
};
struct C_555420_1 {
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
struct C_555420_2 {
    void* m0;
    Owner* m8;
};
struct C_555420_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_555420_3 data_1c341f8;
float C_555420::f_555420() {
    float s0_3;
    C_555420_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    unsigned x8_10;
    Owner* x8_2;
    unsigned x9_10;
    unsigned x9_6;
    unsigned x9_7;
    C_555420_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m1498;
    x8_2 = m14a0;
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
    m1544 = 0;
    m1548 = 0.15f;
    x9_6 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_7 = x9_6 ^ x9_6 << 11;
    x9_10 = x9_7 ^ x9_7 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_10;
    x8_10 = (x9_10 & 15) + 45;
    s0_3 = 1.0f / (float)(int)x8_10;
    m1446 = x8_10;
    m1440 = s0_3;
    m1444 = 0;
    return s0_3;
}
}

namespace at_555630 {
struct C_555630_3;
struct C_555630;
struct C_555630_1;
struct C_555630_2;
struct C_555630_3 {
};
struct C_555630 {
    void sub_05581b0();
    void f_555630();
    char _0[0x1440];
    C_555630_3 m1440;
    char _1441[0x27];
    C_555630_1* m1468;
    char _1470[0x38];
    void* m14a8;
    Owner* m14b0;
    char _14b8[0x8c];
    float m1544;
    float m1548;
    char _154c[0x8];
    unsigned m1554;
};
struct C_555630_1 {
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
struct C_555630_2 {
    void* m0;
    Owner* m8;
};
void C_555630::f_555630() {
    C_555630_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_555630_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m14a8;
    x8_2 = m14b0;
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
    sub_05581b0();
    m1544 = 0.03f;
    m1548 = 0.05f;
    m1554 = 268435440;
    timerStart(&m1440, randomNext() % 91 + 60);
}
}

namespace at_5557c0 {
struct C_5557c0_4;
struct C_5557c0;
struct C_5557c0_1;
struct C_5557c0_2;
struct C_5557c0_3;
struct C_5557c0_5;
struct C_5557c0_4 {
    void sub_0554a20(unsigned) noexcept;
};
struct C_5557c0 {
    unsigned sub_0558130() noexcept;
    void f_5557c0() noexcept;
    char _0[0x80];
    C_5557c0_3* m80;
    char _88[0xf68];
    C_5557c0_4 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
    C_5557c0_5* m1448;
    char _1450[0xfc];
    unsigned m154c;
    unsigned m1550;
    char _1554[0xc];
    V4 m1560;
};
struct C_5557c0_1 {
    V4 m0;
};
struct C_5557c0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_5557c0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5557c0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_5557c0_5 {
    unsigned sub_00ef660(unsigned, float) noexcept;
};
extern C_5557c0_1 data_1cc6e10;
void C_5557c0::f_5557c0() noexcept {
    C_5557c0_1* x8_2;
    unsigned x8_3;
    C_5557c0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m1560, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_5557c0_2 fr8;
        fr8.m0 = 0;
        fr8.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = fr8.m0;
    } else {
        x8_3 = m154c;
    }
    m1550 = x8_3;
    if ((int)m1444 >= (int)m1446 || sub_0558130() >> 0 & 1) {
        mff0.sub_0554a20(0);
    } else {
        unsigned x8_5 = m1448->sub_00ef660(1372003360, 4.5f) & 255;
        if (x8_5 != 1) {
            if (x8_5 == 2 && (int)m1444 >= 60) {
                mff0.sub_0554a20(2);
            }
        } else {
            mff0.sub_0554a20(3);
        }
    }
}
}

namespace at_555f10 {
struct C_555f10_1;
struct C_555f10;
struct C_555f10_1 {
    void sub_0554a20(unsigned);
};
struct C_555f10 {
    void f_555f10();
    char _0[0xff0];
    C_555f10_1 mff0;
    char _ff1[0x453];
    short m1444;
    short m1446;
    char _1448[0x104];
    unsigned m154c;
    unsigned m1550;
};
LOCAL void C_555f10::f_555f10() {
    unsigned t1 = m154c;
    unsigned t2 = m1550;
    unsigned x8_2 = t1 - t2;
    if (((int)(t1 - t2) < 0 ? -x8_2 : x8_2) < 59652324 || (int)m1444 >= (int)m1446) {
        mff0.sub_0554a20(4);
    }
}
}

namespace at_555f60 {
struct C_555f60 {
    void f_555f60();
    char _0[0x155c];
    unsigned char m155c;
};
void C_555f60::f_555f60() {
    m155c = 1;
}
}

namespace at_555f70 {
struct C_555f70;
struct C_555f70_1;
struct C_555f70_2;
struct C_555f70 {
    void f_555f70();
    char _0[0x1468];
    C_555f70_1* m1468;
    char _1470[0x8];
    void* m1478;
    Owner* m1480;
    char _1488[0xbc];
    unsigned m1544;
    float m1548;
};
struct C_555f70_1 {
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
struct C_555f70_2 {
    void* m0;
    Owner* m8;
};
void C_555f70::f_555f70() {
    C_555f70_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_555f70_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m1478;
    x8_2 = m1480;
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
    m1544 = 0;
    m1548 = 0.5f;
}
}

namespace at_556cb0 {
struct C_556cb0;
struct C_556cb0_1;
struct C_556cb0_2;
struct C_556cb0 {
    void f_556cb0();
    char _0[0x1468];
    C_556cb0_1* m1468;
    char _1470[0x28];
    void* m1498;
    Owner* m14a0;
    char _14a8[0x9c];
    unsigned m1544;
    float m1548;
};
struct C_556cb0_1 {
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
struct C_556cb0_2 {
    void* m0;
    Owner* m8;
};
void C_556cb0::f_556cb0() {
    C_556cb0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_556cb0_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m1498;
    x8_2 = m14a0;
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
    m1544 = 0;
    m1548 = 0.15f;
}
}

namespace at_556dc0 {
struct C_556dc0;
struct C_556dc0_1;
struct C_556dc0_2;
struct C_556dc0 {
    void f_556dc0();
    char _0[0x1468];
    C_556dc0_1* m1468;
    char _1470[0x38];
    void* m14a8;
    Owner* m14b0;
    char _14b8[0x8c];
    float m1544;
    float m1548;
    char _154c[0x8];
    unsigned m1554;
};
struct C_556dc0_1 {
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
struct C_556dc0_2 {
    void* m0;
    Owner* m8;
};
void C_556dc0::f_556dc0() {
    C_556dc0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_556dc0_2 fr0;
    x0_1 = m1468;
    fr0.m0 = m14a8;
    x8_2 = m14b0;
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
    m1544 = 0.03f;
    m1548 = 0.05f;
    m1554 = 268435440;
}
}

namespace at_556ed0 {
struct C_556ed0_4;
struct C_556ed0;
struct C_556ed0_1;
struct C_556ed0_2;
struct C_556ed0_3;
struct C_556ed0_4 {
    void sub_0554a20(unsigned) noexcept;
};
struct C_556ed0 {
    unsigned sub_0558130() noexcept;
    void f_556ed0() noexcept;
    char _0[0x80];
    C_556ed0_3* m80;
    char _88[0xf68];
    C_556ed0_4 mff0;
    char _ff1[0x55b];
    unsigned m154c;
    unsigned m1550;
    char _1554[0xc];
    V4 m1560;
};
struct C_556ed0_1 {
    V4 m0;
};
struct C_556ed0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_556ed0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_556ed0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_556ed0_1 data_1cc6e10;
void C_556ed0::f_556ed0() noexcept {
    C_556ed0_1* x8_2;
    unsigned x8_3;
    C_556ed0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m1560, x8_2->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        C_556ed0_2 fr8;
        fr8.m0 = 0;
        fr8.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = fr8.m0;
    } else {
        x8_3 = m154c;
    }
    m1550 = x8_3;
    if (sub_0558130() >> 0 & 1) {
        mff0.sub_0554a20(5);
    }
}
}

namespace at_557370 {
struct C_557370;
struct C_557370_1;
struct C_557370_2;
struct C_557370_3;
struct C_557370_4;
struct C_557370_5;
struct C_557370_6;
struct C_557370_7;
struct C_557370 {
    unsigned f_557370(C_557370_6* x1, C_557370_7* x2);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_557370_1 {
    C_557370_4* m0;
    void* m8;
};
struct C_557370_2 {
    unsigned char m0;
};
struct C_557370_3 {
    unsigned char m0;
};
struct C_557370_4 {
    unsigned char m0;
};
struct C_557370_5 {
    void* m0;
    Owner* m8;
};
struct C_557370_6 {
    unsigned long m0;
};
struct C_557370_7 {
    C_557370_1* m0;
};
void sub_0557470(unsigned, void*);
void sub_05574f0(unsigned, void*);
extern C_557370_2 data_16c4474;
extern char data_16c447f;
extern C_557370_3 data_16d563a;
extern char data_16d5645;
unsigned C_557370::f_557370(C_557370_6* x1, C_557370_7* x2) {
    unsigned long x0_1;
    Owner* x0_2;
    unsigned x0_3;
    C_557370_1* x10_1;
    C_557370_2* x10_4;
    C_557370_3* x10_6;
    C_557370_4* x11_1;
    unsigned x12_3;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    Owner* x8_2;
    Owner* x8_4;
    C_557370_4* x9_1;
    C_557370_5 fr0;
    x10_1 = x2->m0;
    x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 11) {
        goto L5573f0;
    }
n2:;
    x0_1 = x1->m0;
    x10_4 = &data_16c4474;
    x11_1 = x9_1;
L5573b0:;
    if ((unsigned long)x10_4 >= (unsigned long)&data_16c447f) {
        goto L5573f8;
    }
n3:;
    x13_1 = x11_1->m0;
    x11_1 = x11_1 + 1;
    x14_1 = x10_4->m0;
    x10_4 = x10_4 + 1;
    if (x13_1 == x14_1) {
        goto L5573b0;
    }
n4:;
    x10_6 = &data_16d563a;
L5573d8:;
    if ((unsigned long)x10_6 >= (unsigned long)&data_16d5645) {
        goto L55743c;
    }
n5:;
    x12_3 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x13_2 = x10_6->m0;
    x10_6 = x10_6 + 1;
    if (x12_3 == x13_2) {
        goto L5573d8;
    }
L5573f0:;
    x0_3 = 0;
    goto L557430;
L5573f8:;
    x8_2 = m10;
    fr0.m0 = m8;
    fr0.m8 = x8_2;
    if (!x8_2) {
        goto L557418;
    }
n7:;
    x8_2->__add_weak();
L557418:;
    sub_0557470((unsigned)x0_1, &fr0);
    goto tail18;
L557428:;
    x0_2->__release_weak();
L55742c:;
    x0_3 = 1;
L557430:;
    return x0_3;
L55743c:;
    x8_4 = m10;
    fr0.m0 = m8;
    fr0.m8 = x8_4;
    if (!x8_4) {
        goto L55745c;
    }
n9:;
    x8_4->__add_weak();
L55745c:;
    sub_05574f0((unsigned)x0_1, &fr0);
tail18:;
    x0_2 = fr0.m8;
    if (x0_2) {
        goto L557428;
    }
    goto L55742c;
}
}

namespace at_557a90 {
struct Own;
struct C_557a90 {
    void f_557a90();
    void* m0;
};
void sub_0554a20(unsigned long, unsigned) noexcept;
void C_557a90::f_557a90() {
    std::shared_ptr<Item<Own, 0>> x21_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x21_1 = (unsigned long)x21_1_s.get();
    if (isAlive<Own, 0>(x21_1_s)) {
        sub_0554a20(x21_1 + 4080, 5);
    }
}
}

namespace at_558130 {
struct C_558130;
struct C_558130_1;
struct C_558130_2;
struct C_558130 {
    unsigned f_558130() noexcept;
    char _0[0x80];
    C_558130_2* m80;
    char _88[0x14d8];
    V4 m1560;
};
struct C_558130_1 {
    V4 m0;
};
struct C_558130_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_558130_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_558130_1 data_1cc6e10;
unsigned C_558130::f_558130() noexcept {
    C_558130_1* x8_2;
    C_558130_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m1560);
    return vGet(vDot(q0_2, q0_2), 0) < 0.5625f;
}
}

namespace at_55d3a0 {
struct C_55d3a0_4;
struct C_55d3a0_3;
struct C_55d3a0;
struct C_55d3a0_1;
struct C_55d3a0_2;
struct C_55d3a0_4 {
};
struct C_55d3a0_3 {
};
struct C_55d3a0 {
    void sub_055c050();
    void f_55d3a0();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    char _1010[0x8];
    Owner* m1018;
    char _1020[0x8];
    Owner* m1028;
    char _1030[0x8];
    Owner* m1038;
    char _1040[0x28];
    Owner* m1068;
    char _1070[0x8];
    Owner* m1078;
    char _1080[0x8];
    Owner* m1088;
    char _1090[0x8];
    Owner* m1098;
    char _10a0[0x8];
    Owner* m10a8;
    char _10b0[0x8];
    Owner* m10b8;
    char _10c0[0x8];
    Owner* m10c8;
    char _10d0[0x8];
    Owner* m10d8;
    char _10e0[0x8];
    Owner* m10e8;
    void* m10f0;
    char _10f8[0x8];
    C_55d3a0_3 m1100;
    char _1101[0x1f];
    C_55d3a0_2* m1120;
    char _1128[0x378];
    void* m14a0;
    char _14a8[0x8];
    C_55d3a0_4 m14b0;
    char _14b1[0x1f];
    C_55d3a0_1* m14d0;
    char _14d8[0x148];
    Owner* m1620;
    char _1628[0x8];
    Owner* m1630;
};
struct C_55d3a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_55d3a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b98010;
void C_55d3a0::f_55d3a0() {
    Owner* x20_1 = m1630;
    m0 = &data_1b98010;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1620;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_55d3a0_1* x0_1 = m14d0;
    m14a0 = &data_1b52ef0;
    if ((void*)&m14b0 != (void*)x0_1) {
        if (x0_1) {
            x0_1->v5();
        }
    } else {
        x0_1->v4();
    }
    C_55d3a0_2* x0_2 = m1120;
    m10f0 = &data_1b52ef0;
    if ((void*)&m1100 != (void*)x0_2) {
        if (x0_2) {
            x0_2->v5();
        }
    } else {
        x0_2->v4();
    }
    Owner* x20_5 = m10e8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m10d8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m10c8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m10b8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m10a8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1098;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1088;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1078;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1068;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m1038;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m1028;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m1018;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m1008;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = mff8;
    if (x20_18) {
        x20_18->__release_shared();
    }
    sub_055c050();
}
}

namespace at_55d880 {
struct C_55d880_0;
struct C_55d880_1;
struct C_55d880_2;
struct C_55d880_3;
struct C_55d880_0 {
    void* m0;
    Owner* m8;
};
struct C_55d880_1 {
    void* m0;
    Owner* m8;
};
struct C_55d880_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_55d880_3 {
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
    void* m8;
    void* m10;
};
void sub_001e6f0();
void sub_055b420(void*);
void sub_055de50(void*, void*, void*);
void sub_055e9b0(void*);
void sub_055eb10(void*);
void sub_055ed60(void*);
void sub_055ef60(void*, void*);
void sub_055f5b0(void*, void*);
void sub_055fb90(void*);
void sub_05600b0(void*);
void sub_0560260(void*, void*);
void sub_05607b0(void*, void*);
void sub_0560db0(void*);
void sub_0561080(void*);
void sub_05612c0(void*, void*);
void lib_placed_sub_001e6f0(void*, void*) __asm__("placed:sub_001e6f0");
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void f_55d880(C_55d880_3* x0) {
    Owner* x0_18;
    Owner* x0_2;
    Owner* x20_1;
    Owner* x20_2;
    C_55d880_0 fr20;
    C_55d880_1 fr10;
    C_55d880_2 fr0;
    sub_055de50(&fr20, x0->m8, x0->m10);
    x0_2 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x0_2;
    if (x0_2) {
        x0_2->__add_weak();
    }
    sub_055b420(x0_2);
    {
    auto c7_ = [&]() INLINE {
        Owner* x0_24e = fr10.m8;
        if (x0_24e) {
            x0_24e->__release_weak();
        }
    };
    new (&fr0) Ret(((Ret (*)(unsigned long))sub_001e6f0)((unsigned long)x0));
    Guard<decltype(c7_)> c7{c7_, true};
    c7.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    {
    auto c8_ = [&]() INLINE {
        Owner* x0_24e = fr10.m8;
        if (x0_24e) {
            x0_24e->__release_weak();
        }
    };
    Guard<decltype(c8_)> c8{c8_, true};
    sub_055e9b0(x0);
    sub_055eb10(x0);
    sub_055ed60(x0);
    sub_055ef60(x0, &fr10);
    sub_055f5b0(x0, &fr10);
    sub_055fb90(x0);
    sub_05600b0(x0);
    sub_0560260(x0, &fr10);
    sub_05607b0(x0, &fr10);
    sub_0560db0(x0);
    sub_0561080(x0);
    sub_05612c0(x0, &fr10);
    put<21>(&fr20, x0);
    c8.on = false;
    }
    x20_2 = fr20.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    {
    auto c9_ = [&]() INLINE {
        Owner* x0_24e = fr10.m8;
        if (x0_24e) {
            x0_24e->__release_weak();
        }
    };
    x0->v18();
    Guard<decltype(c9_)> c9{c9_, true};
    c9.on = false;
    }
    x0_18 = fr10.m8;
    if (x0_18) {
        x0_18->__release_weak();
    }
}
}

namespace at_55db60 {
struct C_55db60_6;
struct C_55db60_5;
struct C_55db60;
struct C_55db60_1;
struct C_55db60_2;
struct C_55db60_3;
struct C_55db60_4;
struct C_55db60_6 {
    void sub_055dc90(unsigned);
};
struct C_55db60_5 {
};
struct C_55db60 {
    void f_55db60();
    char _0[0x80];
    C_55db60_2* m80;
    C_55db60_4* m88;
    char _90[0x1d0];
    C_55db60_5 m260;
    char _261[0xd8f];
    C_55db60_3* mff0;
    char _ff8[0xf8];
    C_55db60_6 m10f0;
    char _10f1[0x39f];
    unsigned char m1490;
    char _1491[0x197];
    C_55db60_1* m1628;
    char _1630[0x8];
    unsigned long m1638;
    unsigned char m1640;
};
struct C_55db60_1 {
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
struct C_55db60_2 {
    void sub_0fb68e0(void*);
};
struct C_55db60_3 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
struct C_55db60_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
LOCAL void C_55db60::f_55db60() {
    C_55db60_1* x0_1;
    C_55db60_2* x0_2;
    C_55db60_3* x0_3;
    C_55db60_4* x20_1;
    C_55db60_2* x21_1;
    x0_1 = m1628;
    x0_1->v24();
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L55dbb4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L55dc24;
    }
L55dbb4:;
    if (!x21_1) {
        goto L55dbc8;
    }
L55dbb8:;
    x0_2 = m80;
    if (!x0_2) {
        goto L55dbc8;
    }
n4:;
    x0_2->sub_0fb68e0(&m260);
L55dbc8:;
    x0_3 = mff0;
    x0_3->m80 = vMake(0.0f, -3.0f, 0.0f, 0.0f);
    x0_3->sub_0fb6b70();
    m1638 = 0x3f19999a3f19999aul;
    m1640 = 0;
    m1490 = 15;
    m10f0.sub_055dc90(0);
    return;
L55dc24:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L55dbb8;
    }
    goto L55dbc8;
}
}

namespace at_55e9b0 {
struct C_55e9b0;
struct C_55e9b0_1;
struct C_55e9b0_2;
struct C_55e9b0_3;
struct C_55e9b0_4;
struct C_55e9b0 {
    void f_55e9b0() noexcept;
    char _0[0x80];
    void* m80;
    C_55e9b0_1* m88;
    char _90[0xf60];
    void* mff0;
    Owner* mff8;
};
struct C_55e9b0_1 {
    void sub_00b9c40() noexcept;
};
struct C_55e9b0_2 {
    void sub_0020d10(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_55e9b0_3 {
    void* m0;
    unsigned long m8;
};
struct C_55e9b0_4 {
    void* m0;
    C_55e9b0_1* m8;
};
extern char data_16d0576;
void C_55e9b0::f_55e9b0() noexcept {
    Owner* x19_2;
    C_55e9b0_1* x19_3;
    C_55e9b0_1* x20_1;
    Owner* x20_2;
    void* x8_6;
    Owner* x9_3;
    C_55e9b0_2 fr20;
    C_55e9b0_3 fr10;
    C_55e9b0_4 fr0;
    fr10.m0 = &data_16d0576;
    fr10.m8 = 16;
    x20_1 = m88;
    fr0.m0 = m80;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        x20_1->sub_00b9c40();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr20.sub_0020d10(this, &fr10, &fr0);
    cw.on = false;
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x20_2 = mff8;
    mff0 = x8_6;
    mff8 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr20.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr0.m8;
    if (x19_3) {
        ((Owner*)x19_3)->__release_shared();
    }
}
}

}
// family 0x0555420 _ZN3per9at_5554208C_5554208f_555420Ev
// family 0x0555630 _ZN3per9at_5556308C_5556308f_555630Ev
// family 0x05557c0 _ZN3per9at_5557c08C_5557c08f_5557c0Ev
// family 0x0555f10 _ZN3per9at_555f108C_555f108f_555f10Ev
// family 0x0555f60 _ZN3per9at_555f608C_555f608f_555f60Ev
// family 0x0555f70 _ZN3per9at_555f708C_555f708f_555f70Ev
// family 0x0556cb0 _ZN3per9at_556cb08C_556cb08f_556cb0Ev
// family 0x0556dc0 _ZN3per9at_556dc08C_556dc08f_556dc0Ev
// family 0x0556ed0 _ZN3per9at_556ed08C_556ed08f_556ed0Ev
// family 0x0557370 _ZN3per9at_5573708C_5573708f_557370EPNS0_10C_557370_6EPNS0_10C_557370_7E
// family 0x0557a90 _ZN3per9at_557a908C_557a908f_557a90Ev
// family 0x0558130 _ZN3per9at_5581308C_5581308f_558130Ev
// family 0x055d3a0 _ZN3per9at_55d3a08C_55d3a08f_55d3a0Ev
// family 0x055d880 _ZN3per9at_55d8808f_55d880EPNS0_10C_55d880_3E
// family 0x055db60 _ZN3per9at_55db608C_55db608f_55db60Ev
// family 0x055e9b0 _ZN3per9at_55e9b08C_55e9b08f_55e9b0Ev
