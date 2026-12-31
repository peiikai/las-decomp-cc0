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
#include "actor/random.h"

namespace per {
namespace at_b40930 {
struct C_b40930 {
    void* sub_001bdb0(void*);
    void* f_b40930(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    unsigned m2b8;
    unsigned m2bc;
    unsigned m2c0;
    unsigned m2c4;
    unsigned m2c8;
    char _2cc[0x4];
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    unsigned m2f0;
    char _2f4[0xc];
    void* m300;
    unsigned m308;
    unsigned char m30c;
    char _30d[0x23];
    void* m330;
    char _338[0x8];
    void* m340;
    char _348[0x60];
    void* m3a8;
    unsigned char m3b0;
    char _3b1[0x7];
    void* m3b8;
    void* m3c0;
    char _3c8[0x8];
    unsigned char m3d0;
    char _3d1[0x3];
    float m3d4;
    unsigned m3d8;
    char _3dc[0x4];
    void* m3e0;
    void* m3e8;
    void* m3f0;
    void* m3f8;
    unsigned long m400;
};
extern char data_1b53ce8;
extern char data_1bfe868;
extern char data_1bfe9a0;
void* C_b40930::f_b40930(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1bfe868;
    m2b0 = nullptr;
    m2a8 = nullptr;
    m2b8 = 0xffffffff;
    m308 = 0;
    m30c = 0;
    m2bc = 0;
    m2c0 = 0;
    m2c4 = 0;
    m2c8 = 0;
    m2f0 = 0;
    m2e8 = nullptr;
    m2e0 = nullptr;
    m2d8 = nullptr;
    m2d0 = nullptr;
    *(unsigned short*)((char*)this + 781) = 65535;
    m300 = &data_1bfe9a0;
    m3a8 = &data_1b53ce8;
    m3d0 = 2;
    m330 = nullptr;
    m340 = nullptr;
    m3b0 = 0;
    m3c0 = nullptr;
    m3b8 = nullptr;
    m3d4 = -1.0f;
    m3d8 = 0xffff0000;
    unsigned x8_11 = ma4;
    m400 = 0xffff0000bf800000ul;
    m3f8 = nullptr;
    m3f0 = nullptr;
    m3e8 = nullptr;
    m3e0 = nullptr;
    ma4 = x8_11 | 4097;
    return x0_1;
}
}

namespace at_b40cc0 {
struct C_b40cc0;
struct C_b40cc0_1;
struct C_b40cc0_2;
struct C_b40cc0_3;
struct C_b40cc0 {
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
    void sub_0b418d0();
    void sub_0b42440(void*);
    void sub_0b426a0();
    void sub_0b42cb0();
    void f_b40cc0();
    void* m8;
    void* m10;
    char _18[0x328];
    C_b40cc0* m340;
    void* m348;
    void* m350;
    Method m358;
    void* m368;
    void* m370;
    Method m378;
    Method m388;
    Method m398;
    char _3a8[0x8];
    unsigned char m3b0;
    char _3b1[0x7];
    void* m3b8;
    void* m3c0;
};
struct C_b40cc0_1 {
    void sub_0b40700();
};
struct C_b40cc0_2 {
    void sub_0b41310(void*, void*);
    void* m0;
    C_b40cc0_1* m8;
};
struct C_b40cc0_3 {
    void* m0;
    C_b40cc0_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
struct At { void sub_0b42a00(); void sub_0b42aa0(); void sub_0b42b30(); void sub_0b42c30(); };
extern char data_16d7904;
extern char data_16e18a7;
void C_b40cc0::f_b40cc0() {
    C_b40cc0_1* x19_1;
    C_b40cc0_1* x21_1;
    C_b40cc0_2 fr10;
    C_b40cc0_3 fr0;
    fr10.sub_0b41310(m8, m10);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_0b40700();
    sub_0b418d0();
    sub_0b42440(&fr0);
    sub_0b426a0();
    m340 = this;
    m348 = nullptr;
    m350 = nullptr;
    m358 = (Method)&At::sub_0b42a00;
    m368 = nullptr;
    m370 = nullptr;
    m3b8 = &data_16d7904;
    m378 = (Method)&At::sub_0b42aa0;
    m388 = (Method)&At::sub_0b42b30;
    m398 = (Method)&At::sub_0b42c30;
    m3b0 = 0;
    m3c0 = &data_16e18a7;
    sub_0b42cb0();
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_b40e40 {
struct C_b40e40 {
    void sub_001de40();
    void f_b40e40();
    char _0[0x3f0];
    void* m3f0;
    Owner* m3f8;
};
void C_b40e40::f_b40e40() {
    m3f0 = nullptr;
    Owner* x0_1 = m3f8;
    m3f8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_001de40();
}
}

namespace at_b410a0 {
struct C_b410a0_3;
struct C_b410a0_2;
struct C_b410a0_4;
struct C_b410a0;
struct C_b410a0_1;
struct C_b410a0_3 {
    void sub_0b41150(unsigned);
};
struct C_b410a0_2 {
};
struct C_b410a0_4 {
};
struct C_b410a0 {
    void f_b410a0();
    char _0[0x80];
    C_b410a0_1* m80;
    char _88[0x1d8];
    C_b410a0_2 m260;
    char _261[0x9f];
    C_b410a0_3 m300;
    char _301[0xcf];
    unsigned char m3d0;
    char _3d1[0x2f];
    C_b410a0_4 m400;
};
struct C_b410a0_1 {
    void sub_0fb68e0(void*);
};
void C_b410a0::f_b410a0() {
    C_b410a0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    timerStart(&m400, randomNext() % 61);
    m3d0 = 2;
    m300.sub_0b41150(0);
}
}

namespace at_b416d0 {
struct C_b416d0_2;
struct C_b416d0;
struct C_b416d0_1;
struct C_b416d0_2 {
    void sub_0b41150(unsigned);
    void sub_0b417b0();
};
struct C_b416d0 {
    void f_b416d0();
    char _0[0x2a8];
    C_b416d0_1* m2a8;
    void* m2b0;
    char _2b8[0x48];
    C_b416d0_2 m300;
    char _301[0xc];
    unsigned char m30d;
    char _30e[0xc2];
    unsigned char m3d0;
};
struct C_b416d0_1 {
    void sub_0fb6b70();
};
void C_b416d0::f_b416d0() {
    unsigned x1_1 = m3d0;
    if (x1_1 <= 1) {
        if (m30d != x1_1) {
            m300.sub_0b41150(x1_1);
        }
        m3d0 = 2;
    }
    m300.sub_0b417b0();
    C_b416d0_1* x8_3 = m2a8;
    void* x20_1 = m2b0;
    if (!isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
        return;
    }
    m2a8->sub_0fb6b70();
}
}

namespace at_b42a00 {
struct C_b42a00;
struct C_b42a00_1;
struct C_b42a00_2;
struct C_b42a00 {
    void sub_0b43d80(unsigned);
    void f_b42a00();
    char _0[0x250];
    C_b42a00_2* m250;
    char _258[0x178];
    unsigned char m3d0;
    char _3d1[0x1f];
    void* m3f0;
    Owner* m3f8;
    char _400[0x4];
    short m404;
    short m406;
};
struct C_b42a00_1 {
    void sub_0b44460();
};
struct C_b42a00_2 {
    unsigned sub_0023490(void*);
};
void sub_0b44460(void*);
unsigned sub_0b444c0();
LOCAL void C_b42a00::f_b42a00() {
    Owner* x0_4;
    C_b42a00_1* x0_5;
    unsigned x1_2;
    void* x20_1;
    unsigned x8_1;
    if (!(m250->sub_0023490(nullptr) >> 0 & 1) || !(sub_0b444c0() >> 0 & 1)) {
        goto Lb42a5c;
    }
n2:;
    x8_1 = (unsigned)m404;
    if ((int)x8_1 < (int)m406) {
        goto Lb42a88;
    }
n3:;
    x0_4 = m3f8;
    if (!x0_4) {
        goto Lb42a74;
    }
n4:;
    x0_5 = (C_b42a00_1*)x0_4->lock();
    if (!x0_5) {
        goto Lb42a74;
    }
n5:;
    x20_1 = m3f0;
    x0_5->sub_0b44460();
    if (!x20_1) {
        goto Lb42a7c;
    }
Lb42a54:;
    x1_2 = 1;
    goto Lb42a60;
Lb42a5c:;
    x1_2 = 0;
Lb42a60:;
    sub_0b43d80(x1_2);
    return;
Lb42a74:;
    sub_0b44460(nullptr);
Lb42a7c:;
    x1_2 = 1;
    m3d0 = x1_2;
    goto Lb42a60;
Lb42a88:;
    m404 = x8_1 + 1;
    goto Lb42a54;
}
}

namespace at_b42aa0 {
struct C_b42aa0;
struct C_b42aa0_1;
struct C_b42aa0_2;
struct C_b42aa0_3;
struct C_b42aa0_4;
struct C_b42aa0 {
    void f_b42aa0();
    char _0[0x3d4];
    float m3d4;
    unsigned m3d8;
    char _3dc[0x4];
    C_b42aa0_3* m3e0;
};
struct C_b42aa0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b42aa0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b42aa0_3 {
    char _0[0x58];
    C_b42aa0_4* m58;
};
struct C_b42aa0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c9dc9;
extern char data_16dc7b9;
void C_b42aa0::f_b42aa0() {
    C_b42aa0_1 fr10;
    C_b42aa0_2 fr0;
    m3d4 = 0.022222223f;
    m3d8 = 2949120;
    C_b42aa0_3* x19_1 = m3e0;
    fr0.m0 = &data_16c9dc9;
    fr0.m8 = 5;
    C_b42aa0_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b42aa0_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b42c30 {
struct C_b42c30_1;
struct C_b42c30;
struct C_b42c30_1 {
};
struct C_b42c30 {
    void f_b42c30();
    char _0[0x3d4];
    float m3d4;
    unsigned m3d8;
    char _3dc[0x24];
    C_b42c30_1 m400;
};
void C_b42c30::f_b42c30() {
    m3d4 = -1.0f;
    m3d8 = 0xffff0000;
    timerStart(&m400, randomNext() % 61 + 240);
}
}

namespace at_b42cb0 {
struct C_b42cb0_4;
struct C_b42cb0_5;
struct C_b42cb0;
struct C_b42cb0_1;
struct C_b42cb0_2;
struct C_b42cb0_3;
struct C_b42cb0_4 {
};
struct C_b42cb0_5 {
};
struct C_b42cb0 {
    void f_b42cb0() noexcept;
    char _0[0x1b0];
    C_b42cb0_4 m1b0;
    char _1b1[0x14f];
    C_b42cb0_5 m300;
    char _301[0xdf];
    C_b42cb0_1* m3e0;
    Owner* m3e8;
};
struct C_b42cb0_1 {
    void sub_0e3de50(void*);
};
struct C_b42cb0_2 {
    void sub_0e24ae0(void*, void*, void*);
    C_b42cb0_1* m0;
    Owner* m8;
};
struct C_b42cb0_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16ceb3c;
void C_b42cb0::f_b42cb0() noexcept {
    Owner* x19_2;
    C_b42cb0_1* x20_1;
    Owner* x20_2;
    void* x3_1;
    Owner* x8_4;
    C_b42cb0_2 fr10;
    C_b42cb0_3 fr0;
    fr0.m0 = &data_16ceb3c;
    x3_1 = &m1b0;
    fr0.m8 = 27;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    x20_1 = fr10.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_0e3de50(&m300);
    c4.on = false;
    }
    x8_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m3e0 = x20_1;
    x20_2 = m3e8;
    m3e8 = x8_4;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b444c0 {
struct C_b444c0_0 {
    char _0[0x4b8];
    void* m4b8;
    Owner* m4c0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
bool f_b444c0() noexcept {
    C_b444c0_0* x19_1 = (C_b444c0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    void* x8_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x20_2 = isAlive((const void*)x8_1);
    if (x19_2) {
        x19_2->__release_shared();
        x19_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_b45670 {
struct C_b45670_0;
struct C_b45670_1;
struct C_b45670_2;
struct C_b45670_3;
struct C_b45670_4;
struct C_b45670_5;
struct C_b45670_0 {
    char _0[0x58];
    void* m58;
};
struct C_b45670_1 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_b45670_2 {
    void* m0;
    Owner* m8;
};
struct C_b45670_3 {
    void* m0;
    Owner* m8;
};
struct C_b45670_4 {
    void* m0;
    unsigned long m8;
};
struct C_b45670_5 {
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
    char _18[0x290];
    C_b45670_1* m2a8;
    char _2b0[0x40];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0x1c];
    C_b45670_0* m318;
};
void sub_0b44460(void*);
void sub_0b45b40(void*, void*, void*);
void sub_0b45f00(void*, void*);
void sub_0b462f0(void*);
void sub_0cc5190(void*, unsigned);
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16d45e3;
extern char data_16dc7b9;
void f_b45670(C_b45670_5* x0) {
    void* x0_8;
    void* x0_9;
    Owner* x19_1;
    void* x1_1;
    C_b45670_0* x20_2;
    Owner* x21_1;
    void* x2_1;
    C_b45670_1* x8_3;
    C_b45670_2 fr20;
    C_b45670_3 fr10;
    C_b45670_4 fr0;
    x1_1 = x0->m8;
    x2_1 = x0->m10;
    sub_0b45b40(&fr20, x1_1, x2_1);
    x19_1 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    sub_0b44460(x19_1);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0cc5190(x0, 1);
    cw.on = false;
    cw.on = true;
    sub_0b45f00(x0, &fr10);
    cw.on = false;
    cw.on = true;
    sub_0b462f0(x0);
    cw.on = false;
    x8_3 = x0->m2a8;
    x0->m2f0 = 0;
    x0->m2f4 = x8_3->m24;
    x0->m2f8 = x8_3->m28;
    cw.on = true;
    put<21>(&fr20, x0);
    cw.on = false;
    x21_1 = fr20.m8;
    if (x21_1) {
        x21_1->__release_shared();
    }
    cw.on = true;
    x0->v18();
    cw.on = false;
    x20_2 = x0->m318;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    x0_8 = x20_2->m58;
    if (x0_8) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        {
        auto c10_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_weak();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        sub_10d4ee0(x0_8, &fr20, &fr0);
        x0_9 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        sub_10d4410(x0_9, &fr20, &fr0);
        c10.on = false;
        }
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_b45a60 {
struct C_b45a60 {
    void sub_0b45a70();
    void f_b45a60();
    char _0[0x305];
    unsigned char m305;
};
void C_b45a60::f_b45a60() {
    m305 = 1;
    sub_0b45a70();
}
}

namespace at_b46fe0 {
struct C_b46fe0 {
    void sub_001bdb0(void*);
    void f_b46fe0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    unsigned m2c8;
    char _2cc[0x4];
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    unsigned m308;
    unsigned char m30c;
    char _30d[0x23];
    void* m330;
    char _338[0x8];
    void* m340;
    char _348[0x90];
    void* m3d8;
    unsigned char m3e0;
    char _3e1[0x7];
    void* m3e8;
    void* m3f0;
    void* m3f8;
    unsigned char m400;
    char _401[0x3];
    float m404;
    unsigned m408;
    char _40c[0x4];
    void* m410;
    void* m418;
};
extern char data_1b537d0;
extern char data_1bfecd0;
extern char data_1bfee08;
void C_b46fe0::f_b46fe0(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bfecd0;
    m308 = 0;
    m30c = 0;
    m2c8 = 0;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    m2f8 = nullptr;
    m2f0 = nullptr;
    m2e8 = nullptr;
    m2e0 = nullptr;
    m2d8 = nullptr;
    m2d0 = nullptr;
    *(unsigned short*)((char*)this + 781) = 65535;
    m300 = &data_1bfee08;
    m3d8 = &data_1b537d0;
    m400 = 3;
    m330 = nullptr;
    m340 = nullptr;
    m3e0 = 0;
    m3f8 = nullptr;
    m3f0 = nullptr;
    m3e8 = nullptr;
    m404 = -1.0f;
    m408 = 0xffff0000;
    unsigned x8_11 = ma4 | 4097;
    m418 = nullptr;
    m410 = nullptr;
    ma4 = x8_11;
}
}

namespace at_b473d0 {
struct C_b473d0_0;
struct C_b473d0_1;
struct C_b473d0_2;
struct C_b473d0_0 {
    void* m0;
    Owner* m8;
};
struct C_b473d0_1 {
    void* m0;
    Owner* m8;
};
struct C_b473d0_2 {
    char _0[0x8];
    void* m8;
    void* m10;
};
void sub_0b46db0(void*);
void sub_0b47960(void*, void*, void*);
void sub_0b47e90(void*);
void sub_0b480e0(void*);
void sub_0b48730(void*, void*);
void sub_0b48bc0(void*);
void sub_0b48fa0(void*);
void sub_0b49050(void*);
void f_b473d0(C_b473d0_2* x0) {
    C_b473d0_0 fr10;
    C_b473d0_1 fr0;
    sub_0b47960(&fr0, x0->m8, x0->m10);
    Owner* x20_1 = fr0.m8;
    fr10.m0 = fr0.m0;
    fr10.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_weak();
        sub_0b46db0(x20_1);
        sub_0b47e90(x0);
        sub_0b480e0(x0);
        sub_0b48730(x0, &fr10);
        sub_0b48bc0(x0);
        sub_0b48fa0(x0);
        sub_0b49050(x0);
        x20_1->__release_weak();
    } else {
        sub_0b46db0(nullptr);
        sub_0b47e90(x0);
        sub_0b480e0(x0);
        sub_0b48730(x0, &fr10);
        sub_0b48bc0(x0);
        sub_0b48fa0(x0);
        sub_0b49050(x0);
    }
}
}

namespace at_b476f0 {
struct C_b476f0_1;
struct C_b476f0_2;
struct C_b476f0_0;
struct C_b476f0_1 {
};
struct C_b476f0_2 {
};
struct C_b476f0_0 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1c0];
    void* m250;
    char _258[0x8];
    C_b476f0_1 m260;
    char _261[0x9f];
    C_b476f0_2 m300;
    char _301[0xff];
    unsigned char m400;
};
bool sub_0023490(void*, void*);
void sub_0b477a0(void*, unsigned);
void sub_0fb68e0(void*, void*);
void f_b476f0(C_b476f0_0* x0) {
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
    x0->m400 = 3;
    sub_0b477a0(&x0->m300, ((sub_0023490(x0->m250, nullptr)) != 0 ? 2 : 0));
}
}

namespace at_b47d20 {
struct C_b47d20_1;
struct C_b47d20;
struct C_b47d20_1 {
    void sub_0b477a0(unsigned);
    void sub_0b47d70();
};
struct C_b47d20 {
    void f_b47d20();
    char _0[0x300];
    C_b47d20_1 m300;
    char _301[0xc];
    unsigned char m30d;
    char _30e[0xf2];
    unsigned char m400;
};
void C_b47d20::f_b47d20() {
    unsigned x1_1 = m400;
    if (x1_1 <= 2) {
        if (m30d != x1_1) {
            m300.sub_0b477a0(x1_1);
        }
        m400 = 3;
    }
    m300.sub_0b47d70();
}
}

namespace at_b48fa0 {
struct C_b48fa0 {
    void f_b48fa0();
    char _0[0x340];
    C_b48fa0* m340;
    Method m348;
    Method m358;
    Method m368;
    Method m378;
    Method m388;
    Method m398;
    Method m3a8;
    Method m3b8;
    Method m3c8;
    char _3d8[0x8];
    unsigned char m3e0;
    char _3e1[0x7];
    void* m3e8;
    void* m3f0;
    void* m3f8;
};
struct At { void sub_0b49190(); void sub_0b491b0(); void sub_0b491c0(); void sub_0b49210(); void sub_0b49240(); void sub_0b49260(); };
extern char data_16cd56b;
extern char data_16e6ea4;
extern char data_16e71a5;
void C_b48fa0::f_b48fa0() {
    m340 = this;
    m348 = (Method)&At::sub_0b49190;
    m358 = (Method)&At::sub_0b491b0;
    m368 = (Method)nullptr;
    m3e8 = &data_16cd56b;
    m378 = (Method)&At::sub_0b491c0;
    m388 = (Method)&At::sub_0b49210;
    m398 = (Method)nullptr;
    m3f0 = &data_16e6ea4;
    m3a8 = (Method)&At::sub_0b49240;
    m3e0 = 0;
    m3b8 = (Method)&At::sub_0b49260;
    m3c8 = (Method)nullptr;
    m3f8 = &data_16e71a5;
}
}

namespace at_b49050 {
struct C_b49050_4;
struct C_b49050_5;
struct C_b49050;
struct C_b49050_1;
struct C_b49050_2;
struct C_b49050_3;
struct C_b49050_4 {
};
struct C_b49050_5 {
};
struct C_b49050 {
    void f_b49050() noexcept;
    char _0[0x1b0];
    C_b49050_4 m1b0;
    char _1b1[0x14f];
    C_b49050_5 m300;
    char _301[0x10f];
    C_b49050_1* m410;
    Owner* m418;
};
struct C_b49050_1 {
    void sub_0e3de50(void*);
};
struct C_b49050_2 {
    void sub_0e24ae0(void*, void*, void*);
    C_b49050_1* m0;
    Owner* m8;
};
struct C_b49050_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16e18ad;
void C_b49050::f_b49050() noexcept {
    Owner* x19_2;
    C_b49050_1* x20_1;
    Owner* x20_2;
    void* x3_1;
    Owner* x8_4;
    C_b49050_2 fr10;
    C_b49050_3 fr0;
    fr0.m0 = &data_16e18ad;
    x3_1 = &m1b0;
    fr0.m8 = 30;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    x20_1 = fr10.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_0e3de50(&m300);
    c4.on = false;
    }
    x8_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    m410 = x20_1;
    x20_2 = m418;
    m418 = x8_4;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b49190 {
struct C_b49190;
struct C_b49190_1;
struct C_b49190 {
    void f_b49190();
    char _0[0x2e0];
    C_b49190_1* m2e0;
};
struct C_b49190_1 {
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
void C_b49190::f_b49190() {
    m2e0->v21(1);
}
}

namespace at_b491c0 {
struct C_b491c0;
struct C_b491c0_1;
struct C_b491c0_2;
struct C_b491c0 {
    void f_b491c0();
    char _0[0x250];
    C_b491c0_1* m250;
    char _258[0x88];
    C_b491c0_2* m2e0;
    char _2e8[0x11c];
    float m404;
    unsigned m408;
};
struct C_b491c0_1 {
    void sub_0022df0(void*);
};
struct C_b491c0_2 {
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
void C_b491c0::f_b491c0() {
    m250->sub_0022df0(nullptr);
    m404 = 0.11111111f;
    m408 = 589824;
    m2e0->v21(0);
}
}

namespace at_b49210 {
struct C_b49210 {
    void f_b49210();
    char _0[0x400];
    unsigned char m400;
    char _401[0x7];
    short m408;
    short m40a;
};
void C_b49210::f_b49210() {
    unsigned x8_1 = (unsigned)m408;
    if ((int)x8_1 >= (int)m40a) {
        m400 = 2;
        return;
    }
    m408 = x8_1 + 1;
}
}

namespace at_b49240 {
struct C_b49240;
struct C_b49240_1;
struct C_b49240 {
    void f_b49240();
    char _0[0x2e0];
    C_b49240_1* m2e0;
};
struct C_b49240_1 {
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
void C_b49240::f_b49240() {
    m2e0->v21(0);
}
}

namespace at_b49870 {
struct C_b49870_0 {
    void* m0;
    Owner* m8;
};
void sub_0b46db0(void*);
Two sub_0b49960(void*, void*, void*);
Two f_b49870(C_b49870_0* x0, void* x1, void* x2) {
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    Owner* x0_1 = x0->m8;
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
    if (!isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        new ((void*)&x21_2) Two(sub_0b49960(x22_2, x1, x2));
    }
    sub_0b46db0(x19_1);
    return x21_2;
}
}

namespace at_b4cae0 {
struct C_b4cae0 {
    void* sub_001bdb0(void*);
    void* f_b4cae0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0xc0];
    void* m3b8;
    unsigned char m3c0;
    char _3c1[0x7];
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    char _3e8[0x8];
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
    unsigned m410;
    char _414[0x1c];
    void* m430;
    void* m438;
    unsigned m440;
    char _444[0x4];
    void* m448;
    void* m450;
    void* m458;
    void* m460;
    void* m468;
    void* m470;
    void* m478;
    void* m480;
    void* m488;
    void* m490;
};
extern char data_1b52ed0;
extern char data_1bff138;
extern char data_1bff270;
void* C_b4cae0::f_b4cae0(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1bff138;
    m2b0 = &data_1bff270;
    m3b8 = &data_1b52ed0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m3c0 = 0;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3f0 = nullptr;
    m3f8 = nullptr;
    m400 = nullptr;
    m408 = nullptr;
    m410 = 0;
    m430 = nullptr;
    m438 = nullptr;
    m440 = 0;
    m448 = nullptr;
    m450 = nullptr;
    m458 = nullptr;
    m460 = nullptr;
    m468 = nullptr;
    m470 = nullptr;
    m478 = nullptr;
    m480 = nullptr;
    m488 = nullptr;
    m490 = nullptr;
    ma4 = x8_7 | 4097;
    return x0_1;
}
}

namespace at_b4df40 {
struct C_b4df40_0;
struct C_b4df40_2;
struct C_b4df40_1;
struct C_b4df40_0 {
    void* m0;
};
struct C_b4df40_2 {
    void sub_0b4df90();
};
struct C_b4df40_1 {
    void sub_0b4dfe0();
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_b4df40_2 m2b0;
};
void f_b4df40(C_b4df40_0* __restrict x0, C_b4df40_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->m2b0.sub_0b4df90();
        x1->sub_0b4dfe0();
    }
    x0->m0 = nullptr;
}
}

namespace at_b4e620 {
struct C_b4e620_1;
struct C_b4e620;
struct C_b4e620_1 {
    void sub_0b4e3e0(unsigned);
};
struct C_b4e620 {
    unsigned sub_0b4e9c0();
    void sub_0fac040();
    void f_b4e620();
    char _0[0x2b0];
    C_b4e620_1 m2b0;
    char _2b1[0x14f];
    unsigned m400;
};
void C_b4e620::f_b4e620() {
    if (sub_0b4e9c0() >> 0 & 1) {
        m2b0.sub_0b4e3e0(2);
        m400 = m400 + 1;
        return;
    }
    sub_0fac040();
}
}

namespace at_b4e670 {
struct C_b4e670_5;
struct C_b4e670;
struct C_b4e670_1;
struct C_b4e670_2;
struct C_b4e670_3;
struct C_b4e670_4;
struct C_b4e670_5 {
    void sub_0b4e3e0(unsigned);
};
struct C_b4e670 {
    void sub_0b4e8b0(unsigned);
    unsigned sub_0b4e9c0();
    void f_b4e670();
    char _0[0x2b0];
    C_b4e670_5 m2b0;
    char _2b1[0x14f];
    unsigned m400;
    char _404[0x84];
    C_b4e670_3* m488;
};
struct C_b4e670_1 {
    void* m0;
    unsigned long m8;
};
struct C_b4e670_2 {
    void* m0;
    unsigned long m8;
};
struct C_b4e670_3 {
    char _0[0x58];
    C_b4e670_4* m58;
};
struct C_b4e670_4 {
    void sub_10d4410(void*, void*);
};
extern char data_16d27e5;
extern char data_16dc7b9;
void C_b4e670::f_b4e670() {
    if (!(sub_0b4e9c0() >> 0 & 1)) {
        m2b0.sub_0b4e3e0(3);
        return;
    }
    m2b0.sub_0b4e3e0(2);
    m400 = m400 + 1;
    C_b4e670_3* x8_4 = m488;
    C_b4e670_1 fr10;
    C_b4e670_2 fr0;
    fr0.m0 = &data_16d27e5;
    fr0.m8 = 5;
    C_b4e670_4* x0_3 = x8_4->m58;
    if (x0_3) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4410(&fr10, &fr0);
    }
    sub_0b4e8b0(1);
}
}

}
// family 0x0b40930 _ZN3per9at_b409308C_b409308f_b40930EPv
// family 0x0b40cc0 _ZN3per9at_b40cc08C_b40cc08f_b40cc0Ev
// family 0x0b40e40 _ZN3per9at_b40e408C_b40e408f_b40e40Ev
// family 0x0b410a0 _ZN3per9at_b410a08C_b410a08f_b410a0Ev
// family 0x0b416d0 _ZN3per9at_b416d08C_b416d08f_b416d0Ev
// family 0x0b42a00 _ZN3per9at_b42a008C_b42a008f_b42a00Ev
// family 0x0b42aa0 _ZN3per9at_b42aa08C_b42aa08f_b42aa0Ev
// family 0x0b42c30 _ZN3per9at_b42c308C_b42c308f_b42c30Ev
// family 0x0b42cb0 _ZN3per9at_b42cb08C_b42cb08f_b42cb0Ev
// family 0x0b444c0 _ZN3per9at_b444c08f_b444c0Ev
// family 0x0b45670 _ZN3per9at_b456708f_b45670EPNS0_10C_b45670_5E
// family 0x0b45a60 _ZN3per9at_b45a608C_b45a608f_b45a60Ev
// family 0x0b46fe0 _ZN3per9at_b46fe08C_b46fe08f_b46fe0EPv
// family 0x0b473d0 _ZN3per9at_b473d08f_b473d0EPNS0_10C_b473d0_2E
// family 0x0b476f0 _ZN3per9at_b476f08f_b476f0EPNS0_10C_b476f0_0E
// family 0x0b47d20 _ZN3per9at_b47d208C_b47d208f_b47d20Ev
// family 0x0b48fa0 _ZN3per9at_b48fa08C_b48fa08f_b48fa0Ev
// family 0x0b49050 _ZN3per9at_b490508C_b490508f_b49050Ev
// family 0x0b49190 _ZN3per9at_b491908C_b491908f_b49190Ev
// family 0x0b491c0 _ZN3per9at_b491c08C_b491c08f_b491c0Ev
// family 0x0b49210 _ZN3per9at_b492108C_b492108f_b49210Ev
// family 0x0b49240 _ZN3per9at_b492408C_b492408f_b49240Ev
// family 0x0b49870 _ZN3per9at_b498708f_b49870EPNS0_10C_b49870_0EPvS3_
// family 0x0b4cae0 _ZN3per9at_b4cae08C_b4cae08f_b4cae0EPv
// family 0x0b4df40 _ZN3per9at_b4df408f_b4df40EPNS0_10C_b4df40_0EPNS0_10C_b4df40_1E
// family 0x0b4e620 _ZN3per9at_b4e6208C_b4e6208f_b4e620Ev
// family 0x0b4e670 _ZN3per9at_b4e6708C_b4e6708f_b4e670Ev
