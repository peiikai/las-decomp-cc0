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
#include "actor/copies.h"
#include "actor/steps.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_572680 {
struct C_572680_5;
struct C_572680_4;
struct C_572680;
struct C_572680_1;
struct C_572680_2;
struct C_572680_3;
struct C_572680_5 {
    void sub_0573020(unsigned);
};
struct C_572680_4 {
};
struct C_572680 {
    void f_572680();
    char _0[0x80];
    C_572680_1* m80;
    C_572680_3* m88;
    char _90[0x1d0];
    C_572680_4 m260;
    char _261[0xdcf];
    C_572680_5 m1030;
    char _1031[0x48f];
    C_572680_2* m14c0;
};
struct C_572680_1 {
    void sub_0fb68e0(void*);
};
struct C_572680_2 {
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
struct C_572680_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_572680::f_572680() {
    C_572680_1* x0_1;
    C_572680_2* x0_2;
    C_572680_3* x20_1;
    C_572680_1* x21_1;
    x21_1 = m80;
    x20_1 = m88;
    if (!x20_1) {
        goto L5726c4;
    }
n1:;
    ((Owner*)x20_1)->__add_shared();
    if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L572704;
    }
L5726c4:;
    if (!x21_1) {
        goto L5726d8;
    }
L5726c8:;
    x0_1 = m80;
    if (!x0_1) {
        goto L5726d8;
    }
n4:;
    x0_1->sub_0fb68e0(&m260);
L5726d8:;
    x0_2 = m14c0;
    x0_2->v24();
    m1030.sub_0573020(0);
    return;
L572704:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x21_1) {
        goto L5726c8;
    }
    goto L5726d8;
}
}

namespace at_5735a0 {
struct C_5735a0_5;
struct C_5735a0_6;
struct C_5735a0;
struct C_5735a0_1;
struct C_5735a0_2;
struct C_5735a0_3;
struct C_5735a0_4;
struct C_5735a0_5 {
    void sub_0573020(unsigned);
    void sub_0573710();
};
struct C_5735a0_6 {
};
struct C_5735a0 {
    void f_5735a0();
    char _0[0x40];
    unsigned m40;
    char _44[0xfec];
    C_5735a0_5 m1030;
    char _1031[0xc];
    unsigned char m103d;
    char _103e[0x412];
    C_5735a0_6 m1450;
    char _1451[0x1b];
    unsigned m146c;
    char _1470[0x20];
    C_5735a0_2* m1490;
    char _1498[0x28];
    C_5735a0_1* m14c0;
};
struct C_5735a0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_5735a0_2 {
    void sub_0fb6b70();
    char _0[0x90];
    Wide m90;
    char _a0[0x1ec];
    unsigned m28c;
    unsigned m290;
    unsigned char m294;
};
struct C_5735a0_3 {
    char _0[0x8];
};
struct C_5735a0_4 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5735a0_4 data_1cc6e80;
void C_5735a0::f_5735a0() {
    C_5735a0_3 fr8;
    C_5735a0_1* x0_1 = m14c0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(m103d);
        if (m103d != (unsigned char)x0_2) {
            m1030.sub_0573020(x0_2);
        }
    }
    m1030.sub_0573710();
    if (!(m40 >> 31 & 1)) {
        unsigned long x8_8 = m103d;
        C_5735a0_2* x9_2 = m1490;
        x9_2->m294 = (unsigned)x8_8 - 2 < 3;
        C_5735a0_2* x8_11 = m1490;
        x8_11->m28c = m146c;
        C_5735a0_2* x8_12 = m1490;
        x8_12->m290 = 1050253722;
        C_5735a0_2* x0_5 = m1490;
        void* x1_3 = &m1450;
        float s1_1 = data_1cc6e80.m0;
        put<26, unsigned long, float, float>(&fr8, x0_5, (unsigned long)x1_3, 0.0f, s1_1);
        C_5735a0_2* x0_6 = m1490;
        put16(x0_6->m90, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
        x0_6->sub_0fb6b70();
    }
}
}

namespace at_573ed0 {
struct C_573ed0;
struct C_573ed0_1;
struct C_573ed0_2;
struct C_573ed0_3;
struct C_573ed0_4;
struct C_573ed0_5;
struct C_573ed0 {
    void f_573ed0();
    char _0[0x3c0];
    unsigned m3c0;
    char _3c4[0x14c];
    unsigned m510;
    char _514[0x19c];
    unsigned m6b0;
    char _6b4[0x14c];
    unsigned m800;
    char _804[0x1ac];
    unsigned m9b0;
    char _9b4[0x63c];
    void* mff0;
    Owner* mff8;
    char _1000[0x440];
    float m1440;
    char _1444[0xc];
    V4 m1450;
    char _1460[0x20];
    C_573ed0_1* m1480;
    char _1488[0x8];
    C_573ed0_2* m1490;
};
struct C_573ed0_1 {
    C_573ed0_5* m0;
};
struct C_573ed0_2 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_573ed0_3 {
    void* m0;
    Owner* m8;
};
struct C_573ed0_4 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_573ed0_5 {
    char _0[0x88];
    void* m88;
};
extern C_573ed0_4 data_1c341f8;
void C_573ed0::f_573ed0() {
    C_573ed0_1* x0_1;
    unsigned x11_1;
    unsigned x12_1;
    Owner* x20_1;
    void* x8_1;
    unsigned x8_11;
    Owner* x8_2;
    void* x8_5;
    C_573ed0_2* x8_6;
    unsigned x8_7;
    unsigned x8_8;
    unsigned x9_5;
    C_573ed0_3 fr0;
    x0_1 = m1480;
    x8_1 = mff0;
    fr0.m0 = x8_1;
    x8_2 = mff8;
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
    ((V4 (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x0_1, (unsigned long)&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_6 = m1490;
    x8_6->m1c4 = 1;
    m1450 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    x8_7 = data_1c341f8.m0;
    x9_5 = data_1c341f8.m4;
    x8_8 = x8_7 ^ x8_7 << 11;
    x12_1 = data_1c341f8.m8;
    x11_1 = data_1c341f8.mc;
    data_1c341f8.m0 = x9_5;
    data_1c341f8.m4 = x12_1;
    x8_11 = x8_8 ^ x8_8 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x8_11;
    m3c0 = 0;
    m510 = 0;
    m1440 = ((float)x8_11 * 2.3283064365386963e-10f * 120.0f + 60.0f) / 60.0f;
    m6b0 = 0;
    m800 = 0;
    m9b0 = 0;
}
}

namespace at_574040 {
struct C_574040_2;
struct C_574040;
struct C_574040_1;
struct C_574040_2 {
    void sub_0573020(unsigned);
};
struct C_574040 {
    void f_574040();
    char _0[0x1030];
    C_574040_2 m1030;
    char _1031[0x40f];
    float m1440;
};
struct C_574040_1 {
    float m0;
};
extern C_574040_1 data_1cc6e88;
void C_574040::f_574040() {
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m1440 - s0_1;
    m1440 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        return;
    }
    m1030.sub_0573020(1);
}
}

namespace at_574070 {
struct C_574070;
struct C_574070_1;
struct C_574070_2;
struct C_574070 {
    void f_574070();
    char _0[0x3c0];
    unsigned m3c0;
    char _3c4[0x14c];
    unsigned m510;
    char _514[0x19c];
    unsigned m6b0;
    char _6b4[0x14c];
    unsigned m800;
    char _804[0x1ac];
    unsigned m9b0;
    char _9b4[0x64c];
    void* m1000;
    Owner* m1008;
    char _1010[0x440];
    V4 m1450;
    char _1460[0x20];
    C_574070_1* m1480;
};
struct C_574070_1 {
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
    virtual V4 v17(void*, float, float);
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_574070_2 {
    void* m0;
    Owner* m8;
};
void C_574070::f_574070() {
    C_574070_1* x0_1;
    C_574070_1* x0_3;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_5;
    C_574070_2 fr0;
    x0_1 = m1480;
    x1_1 = m1000;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1480;
        fr0.m0 = m1000;
        x8_5 = m1008;
        fr0.m8 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    m3c0 = 8388608;
    m510 = 8388608;
    m6b0 = 8388608;
    m800 = 8388608;
    m9b0 = 8388608;
    m1450 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

namespace at_5741a0 {
struct C_5741a0_1;
struct C_5741a0;
struct C_5741a0_2;
struct C_5741a0_1 {
    void sub_0573020(unsigned);
};
struct C_5741a0 {
    void f_5741a0();
    char _0[0x1030];
    C_5741a0_1 m1030;
    char _1031[0x44f];
    C_5741a0_2* m1480;
};
struct C_5741a0_2 {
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
void C_5741a0::f_5741a0() {
    if (m1480->v23(0) >> 0 & 1) {
        m1030.sub_0573020(2);
        return;
    }
}
}

namespace at_5741f0 {
struct C_5741f0;
struct C_5741f0_1;
struct C_5741f0_3;
struct C_5741f0_2;
struct C_5741f0_4;
struct C_5741f0_5;
struct C_5741f0 {
    void f_5741f0(unsigned char p1);
    char _0[0x80];
    C_5741f0_2* m80;
    char _88[0xf88];
    void* m1010;
    Owner* m1018;
    char _1020[0x420];
    float m1440;
    char _1444[0x28];
    float m146c;
    char _1470[0x10];
    C_5741f0_1* m1480;
    char _1488[0x8];
    C_5741f0_5* m1490;
};
struct C_5741f0_1 {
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
    virtual unsigned v19(void*);
};
struct C_5741f0_3 {
    V4 m0;
};
struct C_5741f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5741f0_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_5741f0_4 {
    void* m0;
    Owner* m8;
};
struct C_5741f0_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
extern C_5741f0_3 data_1cc6e10;
void C_5741f0::f_5741f0(unsigned char p1) {
    C_5741f0_1* x0_1;
    C_5741f0_1* x0_3;
    void* x1_1;
    C_5741f0_2* x20_2;
    Owner* x21_1;
    C_5741f0_3* x8_7;
    Owner* x8_9;
    C_5741f0_4 fr0;
    x0_1 = m1480;
    x1_1 = m1010;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1480;
        fr0.m0 = m1010;
        x8_9 = m1018;
        fr0.m8 = x8_9;
        if (x8_9) {
            x8_9->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_3e = fr0.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    m1490->m1c4 = 0;
    if (p1 == 1) {
        x20_2 = m80;
        m1440 = 2.0f;
        if (x20_2) {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x8_7 = &x20_2->mb0;
        } else {
            x8_7 = &data_1cc6e10;
        }
        m146c = vGet(x8_7->m0, 1);
    }
}
}

namespace at_574360 {
struct C_574360_2;
struct C_574360;
struct C_574360_1;
struct C_574360_2 {
    void sub_0573020(unsigned);
};
struct C_574360 {
    void f_574360();
    char _0[0x1030];
    C_574360_2 m1030;
    char _1031[0x40f];
    float m1440;
    char _1444[0xc];
    V4 m1450;
};
struct C_574360_1 {
    float m0;
};
extern C_574360_1 data_1cc6e88;
void C_574360::f_574360() {
    float s0_1 = data_1cc6e88.m0;
    m1450 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s0_1 * 0.8999999761581421f), 0, 4, 2, 3);
    float s0_2 = m1440 - s0_1;
    m1440 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        return;
    }
    if (randomNext() % 100 <= 79) {
        m1030.sub_0573020(3);
        return;
    }
    m1030.sub_0573020(4);
}
}

namespace at_574400 {
struct C_574400;
struct C_574400_1;
struct C_574400_2;
struct C_574400 {
    void f_574400(unsigned char p1);
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
    char _1020[0x420];
    float m1440;
    char _1444[0x1c];
    float m1460;
    float m1464;
    float m1468;
    char _146c[0x14];
    C_574400_1* m1480;
};
struct C_574400_1 {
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
    virtual bool v19(void*);
};
struct C_574400_2 {
    void* m0;
    Owner* m8;
};
unsigned sub_0373570();
void C_574400::f_574400(unsigned char p1) {
    float s0_4;
    C_574400_1* x0_1;
    C_574400_1* x0_4;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_21;
    C_574400_2 fr0;
    x0_1 = m1480;
    x1_1 = m1010;
    if (!x0_1->v19(x1_1)) {
        x0_4 = m1480;
        fr0.m0 = m1010;
        x8_21 = m1018;
        fr0.m8 = x8_21;
        if (x8_21) {
            x8_21->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_4e = fr0.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if (p1 == 2) {
        m1460 = (float)randomNext() * 2.3283064365386963e-10f * 360.0f + 0.0f;
        s0_4 = (float)(int)sub_0373570();
        m1468 = 2.8333333f;
        m1464 = s0_4;
        m1440 = ((float)randomNext() * 2.3283064365386963e-10f * 180.0f + 180.0f) / 60.0f;
    }
}
}

namespace at_574700 {
struct C_574700;
struct C_574700_1;
struct C_574700_2;
struct C_574700 {
    void f_574700(unsigned p1);
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
    char _1020[0x420];
    float m1440;
    char _1444[0x3c];
    C_574700_1* m1480;
};
struct C_574700_1 {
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
    virtual unsigned v19(void*);
};
struct C_574700_2 {
    void* m0;
    Owner* m8;
};
void C_574700::f_574700(unsigned p1) {
    C_574700_1* x0_3;
    Owner* x21_1;
    Owner* x8_6;
    C_574700_2 fr0;
    if (!(m1480->v19(m1010) >> 0 & 1)) {
        x0_3 = m1480;
        fr0.m0 = m1010;
        x8_6 = m1018;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if ((p1 & 255) == 3) {
        m1440 = 1.5f;
    }
}
}

namespace at_574830 {
struct C_574830_2;
struct C_574830;
struct C_574830_1;
struct C_574830_2 {
    void sub_0573020(unsigned);
};
struct C_574830 {
    void f_574830();
    char _0[0x1030];
    C_574830_2 m1030;
    char _1031[0x40f];
    float m1440;
    char _1444[0xc];
    V4 m1450;
};
struct C_574830_1 {
    float m0;
};
extern C_574830_1 data_1cc6e88;
void C_574830::f_574830() {
    float s0_1 = data_1cc6e88.m0;
    m1450 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(s0_1 * -1.1999999284744263f), 0, 4, 2, 3);
    float s0_2 = m1440 - s0_1;
    m1440 = s0_2;
    if (!(s0_2 <= 0.0f)) {
        return;
    }
    m1030.sub_0573020(5);
}
}

namespace at_574880 {
struct C_574880;
struct C_574880_1;
struct C_574880_2;
struct C_574880_3;
struct C_574880 {
    void f_574880(unsigned char p1);
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x420];
    V4 m1450;
    char _1460[0x20];
    C_574880_1* m1480;
    char _1488[0x8];
    C_574880_3* m1490;
};
struct C_574880_1 {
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
    virtual V4 v17(void*, float, float);
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_574880_2 {
    void* m0;
    Owner* m8;
};
struct C_574880_3 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_574880::f_574880(unsigned char p1) {
    C_574880_1* x0_1;
    C_574880_1* x0_3;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_6;
    C_574880_2 fr0;
    x0_1 = m1480;
    x1_1 = m1020;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_3 = m1480;
        fr0.m0 = m1020;
        x8_6 = m1028;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    m1490->m1c4 = 1;
    if (p1 == 4) {
        m1450 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
}

namespace at_5749b0 {
struct C_5749b0_3;
struct C_5749b0;
struct C_5749b0_1;
struct C_5749b0_2;
struct C_5749b0_3 {
    void sub_0573020(unsigned);
};
struct C_5749b0 {
    void f_5749b0();
    char _0[0x1030];
    C_5749b0_3 m1030;
    char _1031[0x41f];
    V4 m1450;
    char _1460[0x20];
    C_5749b0_1* m1480;
};
struct C_5749b0_1 {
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
struct C_5749b0_2 {
    float m0;
};
extern C_5749b0_2 data_1cc6e88;
void C_5749b0::f_5749b0() {
    m1450 = vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne(data_1cc6e88.m0 * -1.1999999284744263f), 0, 4, 2, 3);
    C_5749b0_1* x0_1 = m1480;
    if (x0_1->v23(0) >> 0 & 1) {
        m1030.sub_0573020(0);
        return;
    }
}
}

namespace at_575870 {
struct C_575870;
struct C_575870_1;
struct C_575870_2;
struct C_575870 {
    void f_575870(C_575870_2* x1);
    char _0[0x18];
    void* m18;
    C_575870_1* m20;
};
struct C_575870_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_575870_2 {
    void* m0;
    C_575870_1* m8;
};
void C_575870::f_575870(C_575870_2* x1) {
    void* x9_1 = x1->m0;
    C_575870_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_575870_1* x19_1 = m20;
    m18 = x9_1;
    m20 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_575960 {
struct C_575960;
struct C_575960_1;
struct C_575960_3;
struct C_575960_2;
struct C_575960 {
    void f_575960(void* x1, C_575960_1* x2);
    char _0[0x8];
    C_575960_2* m8;
};
struct C_575960_1 {
    unsigned char m0;
};
struct C_575960_3 {
    void sub_0573020(unsigned);
};
struct C_575960_2 {
    char _0[0x1030];
    C_575960_3 m1030;
};
void C_575960::f_575960(void* x1, C_575960_1* x2) {
    m8->m1030.sub_0573020(x2->m0);
}
}

namespace at_575c10 {
struct C_575c10;
struct C_575c10_1;
struct C_575c10_2;
struct C_575c10_3;
struct C_575c10 {
    void f_575c10(C_575c10_2* x1, void* x2, void* x3);
    char _0[0x8];
    C_575c10_3* m8;
};
struct C_575c10_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_575c10_2 {
    unsigned short m0;
};
struct C_575c10_3 {
    void sub_05728d0(void*, void*, void*);
};
void C_575c10::f_575c10(C_575c10_2* x1, void* x2, void* x3) {
    unsigned short frc_; C_575c10_1& frc = *(C_575c10_1*)&frc_;
    frc.m0 = x1->m0;
    m8->sub_05728d0(&frc, x2, x3);
}
}

namespace at_57ca00 {
struct C_57ca00_0;
struct C_57ca00_2;
struct C_57ca00_3;
struct C_57ca00_1;
struct C_57ca00_0 {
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
struct C_57ca00_2 {
};
struct C_57ca00_3 {
};
struct C_57ca00_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1d0];
    C_57ca00_2 m260;
    char _261[0xdff];
    C_57ca00_3 m1060;
    char _1061[0x39f];
    unsigned m1400;
    float m1404;
    char _1408[0x8];
    void* m1410;
    void* m1418;
    unsigned char m1420;
    char _1421[0x57];
    C_57ca00_0* m1478;
};
unsigned sub_057d420(void*);
void sub_057d650(void*, unsigned);
void sub_0fb68e0(void*, void*);
void f_57ca00(C_57ca00_1* x0) {
    void* x21_1 = x0->m80;
    Owner* x20_1 = x0->m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
    }
    if (x21_1) {
        void* x0_1 = x0->m80;
        if (x0_1) {
            sub_0fb68e0(x0_1, &x0->m260);
        }
    }
    C_57ca00_0* x0_2 = x0->m1478;
    x0_2->v24();
    x0->m1400 = 0;
    x0->m1404 = (float)randomNext() * 2.3283064365386963e-10f * 3.0f + 1.0f;
    x0->m1418 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0->m1410 = *(void**)&nn::util::Vector3f::ConstantZero;
    x0->m1420 = 0;
    sub_057d650(&x0->m1060, sub_057d420(x0));
}
}

namespace at_57e8c0 {
struct C_57e8c0_2;
struct C_57e8c0;
struct C_57e8c0_1;
struct C_57e8c0_2 {
    void sub_057d650(unsigned);
};
struct C_57e8c0 {
    unsigned sub_057d420();
    void f_57e8c0();
    char _0[0x1060];
    C_57e8c0_2 m1060;
    char _1061[0x39f];
    float m1400;
    float m1404;
    char _1408[0x8];
    void* m1410;
    void* m1418;
    unsigned char m1420;
};
struct C_57e8c0_1 {
    float m0;
};
extern C_57e8c0_1 data_1cc6e88;
void C_57e8c0::f_57e8c0() {
    float s0_2 = data_1cc6e88.m0 + m1400;
    float t2 = m1404;
    m1400 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m1400 = 0;
    m1404 = (float)randomNext() * 2.3283064365386963e-10f * 3.0f + 1.0f;
    m1418 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1410 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1420 = 0;
    m1060.sub_057d650(sub_057d420());
}
}

namespace at_57ed70 {
struct C_57ed70;
struct C_57ed70_1;
struct C_57ed70_2;
struct C_57ed70 {
    void f_57ed70(C_57ed70_2* x1);
    char _0[0x8];
    C_57ed70_1* m8;
};
struct C_57ed70_1 {
    char _0[0x1420];
    unsigned char m1420;
};
struct C_57ed70_2 {
    char _0[0x24];
    float m24;
};
void C_57ed70::f_57ed70(C_57ed70_2* x1) {
    C_57ed70_1* x8_1 = m8;
    x8_1->m1420 = x1->m24 <= 0.5f | x8_1->m1420;
}
}

}
// family 0x0572680 _ZN3per9at_5726808C_5726808f_572680Ev
// family 0x05735a0 _ZN3per9at_5735a08C_5735a08f_5735a0Ev
// family 0x0573ed0 _ZN3per9at_573ed08C_573ed08f_573ed0Ev
// family 0x0574040 _ZN3per9at_5740408C_5740408f_574040Ev
// family 0x0574070 _ZN3per9at_5740708C_5740708f_574070Ev
// family 0x05741a0 _ZN3per9at_5741a08C_5741a08f_5741a0Ev
// family 0x05741f0 _ZN3per9at_5741f08C_5741f08f_5741f0Eh
// family 0x0574360 _ZN3per9at_5743608C_5743608f_574360Ev
// family 0x0574400 _ZN3per9at_5744008C_5744008f_574400Eh
// family 0x0574700 _ZN3per9at_5747008C_5747008f_574700Ej
// family 0x0574830 _ZN3per9at_5748308C_5748308f_574830Ev
// family 0x0574880 _ZN3per9at_5748808C_5748808f_574880Eh
// family 0x05749b0 _ZN3per9at_5749b08C_5749b08f_5749b0Ev
// family 0x0575870 _ZN3per9at_5758708C_5758708f_575870EPNS0_10C_575870_2E
// family 0x0575960 _ZN3per9at_5759608C_5759608f_575960EPvPNS0_10C_575960_1E
// family 0x0575c10 _ZN3per9at_575c108C_575c108f_575c10EPNS0_10C_575c10_2EPvS4_
// family 0x057ca00 _ZN3per9at_57ca008f_57ca00EPNS0_10C_57ca00_1E
// family 0x057e8c0 _ZN3per9at_57e8c08C_57e8c08f_57e8c0Ev
// family 0x057ed70 _ZN3per9at_57ed708C_57ed708f_57ed70EPNS0_10C_57ed70_2E
