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
namespace at_2e0220 {
struct C_2e0220_3;
struct C_2e0220;
struct C_2e0220_1;
struct C_2e0220_2;
struct C_2e0220_3 {
    void sub_02d7140(unsigned);
};
struct C_2e0220 {
    void f_2e0220();
    char _0[0xff0];
    C_2e0220_3 mff0;
    char _ff1[0x40f];
    C_2e0220_2* m1400;
    char _1408[0x528];
    float m1930;
};
struct C_2e0220_1 {
    V4 m0;
};
struct C_2e0220_2 {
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
    virtual void v29(void*);
    char _8[0x280];
    unsigned char m288;
};
void C_2e0220::f_2e0220() {
    C_2e0220_1 fr0;
    C_2e0220_2* x0_1 = m1400;
    if (x0_1->m288 != 0) {
        fr0.m0 = vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 1, m1930);
        x0_1->v29(&fr0);
        mff0.sub_02d7140(9);
    }
}
}

namespace at_2e0280 {
struct C_2e0280;
struct C_2e0280_1;
struct C_2e0280_2;
struct C_2e0280_3;
struct C_2e0280_4;
struct C_2e0280_5;
struct C_2e0280_6;
struct C_2e0280_7;
struct C_2e0280_8;
struct C_2e0280 {
    void f_2e0280();
    char _0[0x1420];
    C_2e0280_1* m1420;
    char _1428[0x18];
    void* m1440;
    Owner* m1448;
    char _1450[0x390];
    C_2e0280_4* m17e0;
    char _17e8[0x38];
    C_2e0280_3* m1820;
    Owner* m1828;
};
struct C_2e0280_1 {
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
struct C_2e0280_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_2e0280_3 {
    void sub_02c9a20();
};
struct C_2e0280_4 {
    char _0[0x58];
    C_2e0280_2* m58;
};
struct C_2e0280_5 {
    void sub_02b75a0();
};
struct C_2e0280_6 {
    void* m0;
    unsigned long m8;
};
struct C_2e0280_7 {
    void* m0;
    Owner* m8;
};
struct C_2e0280_8 {
    void* m0;
    unsigned long m8;
};
extern char data_16dc7b9;
extern char data_16e2d69;
void C_2e0280::f_2e0280() {
    C_2e0280_1* x0_1;
    C_2e0280_2* x0_2;
    C_2e0280_2* x0_3;
    Owner* x0_4;
    C_2e0280_3* x19_2;
    Owner* x20_1;
    C_2e0280_4* x20_2;
    C_2e0280_5* x20_3;
    Owner* x8_2;
    C_2e0280_6 fr20;
    C_2e0280_7 fr10;
    C_2e0280_8 fr0;
    x0_1 = m1420;
    fr10.m0 = m1440;
    x8_2 = m1448;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m17e0;
    fr0.m0 = &data_16e2d69;
    fr0.m8 = 15;
    x0_2 = x20_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr0);
        x0_3 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr0);
    }
    x0_4 = m1828;
    if (x0_4) {
        x20_3 = (C_2e0280_5*)x0_4->lock();
    } else {
        x20_3 = nullptr;
    }
    if (!x20_3) {
        x19_2 = nullptr;
    } else {
        x19_2 = m1820;
    }
    if (isAlive(Copy((const void*)x19_2, (Owner*)x20_3))) {
        x19_2->sub_02c9a20();
    }
    x20_3->sub_02b75a0();
}
}

namespace at_2e0460 {
struct C_2e0460_1;
struct C_2e0460;
struct C_2e0460_2;
struct C_2e0460_1 {
    void sub_02d7140(unsigned);
};
struct C_2e0460 {
    void f_2e0460();
    char _0[0xff0];
    C_2e0460_1 mff0;
    char _ff1[0x42f];
    C_2e0460_2* m1420;
};
struct C_2e0460_2 {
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
void C_2e0460::f_2e0460() {
    if (m1420->v23(0) >> 0 & 1) {
        mff0.sub_02d7140(10);
        return;
    }
}
}

namespace at_2e0810 {
struct C_2e0810_2;
struct C_2e0810;
struct C_2e0810_1;
struct C_2e0810_2 {
    void sub_02d7140(unsigned);
};
struct C_2e0810 {
    void f_2e0810();
    char _0[0xff0];
    C_2e0810_2 mff0;
    char _ff1[0x92f];
    float m1920;
    float m1924;
};
struct C_2e0810_1 {
    float m0;
};
extern C_2e0810_1 data_1cc6e88;
void C_2e0810::f_2e0810() {
    if (!(m1924 >= 2.5f)) {
        float s0_3 = data_1cc6e88.m0 + m1920;
        m1920 = s0_3;
        if (!(s0_3 >= 0.5f)) {
            return;
        }
        mff0.sub_02d7140(11);
        return;
    }
    mff0.sub_02d7140(13);
}
}

namespace at_2e0fe0 {
struct C_2e0fe0_2;
struct C_2e0fe0;
struct C_2e0fe0_1;
struct C_2e0fe0_2 {
    void sub_02d7140(unsigned);
};
struct C_2e0fe0 {
    void f_2e0fe0();
    char _0[0xff0];
    C_2e0fe0_2 mff0;
    char _ff1[0x92f];
    float m1920;
    char _1924[0x1c];
    V4 m1940;
    V4 m1950;
};
struct C_2e0fe0_1 {
    float m0;
};
extern C_2e0fe0_1 data_1cc6e88;
void C_2e0fe0::f_2e0fe0() {
    V4 q0_1 = vOne(data_1cc6e88.m0);
    m1950 = vMul(m1940, vDup(q0_1, 0));
    float s0_2 = vGet(q0_1, 0) + m1920;
    m1920 = s0_2;
    if (!(s0_2 >= 0.75f)) {
        return;
    }
    mff0.sub_02d7140(10);
}
}

namespace at_2e14f0 {
struct C_2e14f0 {
    void sub_02ea810(unsigned);
    void f_2e14f0();
    char _0[0x1924];
    unsigned m1924;
    char _1928[0x58];
    unsigned m1980;
};
void C_2e14f0::f_2e14f0() {
    sub_02ea810(m1980 + 1);
    m1924 = 0;
}
}

namespace at_2e18d0 {
struct C_2e18d0_1;
struct C_2e18d0;
struct C_2e18d0_2;
struct C_2e18d0_1 {
    void sub_02d7140(unsigned);
};
struct C_2e18d0 {
    void f_2e18d0();
    char _0[0xff0];
    C_2e18d0_1 mff0;
    char _ff1[0x42f];
    C_2e18d0_2* m1420;
};
struct C_2e18d0_2 {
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
    virtual float v25();
};
void C_2e18d0::f_2e18d0() {
    if (!(m1420->v25() <= 0.0f)) {
        return;
    }
    mff0.sub_02d7140(10);
}
}

namespace at_2e1920 {
struct C_2e1920;
struct C_2e1920_1;
struct C_2e1920 {
    void sub_02ea810(unsigned);
    void f_2e1920();
    char _0[0x1420];
    C_2e1920_1* m1420;
    char _1428[0x4fc];
    unsigned m1924;
    char _1928[0x58];
    unsigned m1980;
};
struct C_2e1920_1 {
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
void C_2e1920::f_2e1920() {
    m1420->v27(1.0f);
    sub_02ea810(m1980 - 1);
    m1924 = 0;
}
}

namespace at_2e1970 {
struct C_2e1970;
struct C_2e1970_1;
struct C_2e1970_2;
struct C_2e1970_3;
struct C_2e1970_4;
struct C_2e1970_5;
struct C_2e1970_6;
struct C_2e1970_7;
struct C_2e1970_8;
struct C_2e1970_9;
struct C_2e1970_10;
struct C_2e1970_11;
struct C_2e1970 {
    void f_2e1970();
    char _0[0x1420];
    C_2e1970_9* m1420;
    char _1428[0x128];
    void* m1550;
    Owner* m1558;
    char _1560[0x140];
    C_2e1970_1* m16a0;
    char _16a8[0x8];
    C_2e1970_3* m16b0;
    char _16b8[0x8];
    C_2e1970_4* m16c0;
    char _16c8[0x38];
    C_2e1970_5* m1700;
    char _1708[0x8];
    C_2e1970_6* m1710;
    char _1718[0x8];
    C_2e1970_7* m1720;
    char _1728[0x88];
    C_2e1970_8* m17b0;
    char _17b8[0x128];
    C_2e1970_10* m18e0;
    char _18e8[0xa2];
    unsigned char m198a;
};
struct C_2e1970_1 {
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
struct C_2e1970_2 {
    void* m0;
};
struct C_2e1970_3 {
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
struct C_2e1970_4 {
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
struct C_2e1970_5 {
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
struct C_2e1970_6 {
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
struct C_2e1970_7 {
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
struct C_2e1970_8 {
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
struct C_2e1970_9 {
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
struct C_2e1970_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_2e1970_11 {
    void* m0;
    Owner* m8;
};
C_2e1970_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_2e1970::f_2e1970() {
    C_2e1970_1* x0_1;
    C_2e1970_2* x0_13;
    C_2e1970_3* x0_2;
    C_2e1970_4* x0_3;
    C_2e1970_5* x0_4;
    C_2e1970_6* x0_5;
    C_2e1970_7* x0_6;
    C_2e1970_8* x0_7;
    C_2e1970_9* x0_8;
    C_2e1970_10* x0_9;
    Owner* x20_1;
    Owner* x8_16;
    C_2e1970_11 fr0;
    x0_1 = m16a0;
    x0_1->v21(0);
    x0_2 = m16b0;
    x0_2->v21(0);
    x0_3 = m16c0;
    x0_3->v21(0);
    x0_4 = m1700;
    x0_4->v21(0);
    x0_5 = m1710;
    x0_5->v21(0);
    x0_6 = m1720;
    x0_6->v21(0);
    x0_7 = m17b0;
    x0_7->v21(1);
    x0_8 = m1420;
    fr0.m0 = m1550;
    x8_16 = m1558;
    fr0.m8 = x8_16;
    if (x8_16) {
        x8_16->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_8->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m198a = 1;
    x0_9 = m18e0;
    if (x0_9) {
        x0_9->v6();
        return;
    }
    x0_13 = lib___cxa_allocate_exception(8);
    x0_13->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_13, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_2e1b30 {
struct C_2e1b30_2;
struct C_2e1b30;
struct C_2e1b30_1;
struct C_2e1b30_2 {
    void sub_02d7140(unsigned);
};
struct C_2e1b30 {
    void f_2e1b30();
    char _0[0xff0];
    C_2e1b30_2 mff0;
    char _ff1[0x993];
    float m1984;
    char _1988[0x2];
    unsigned char m198a;
};
struct C_2e1b30_1 {
    float m0;
};
extern C_2e1b30_1 data_16af8d0;
void C_2e1b30::f_2e1b30() {
    if (m198a != 0) {
        float s0_1 = m1984;
        if (!((s0_1 > 0.0f ? s0_1 : -s0_1) >= data_16af8d0.m0)) {
            return;
        }
        mff0.sub_02d7140(12);
        return;
    }
    mff0.sub_02d7140(10);
}
}

namespace at_2e1b80 {
struct C_2e1b80;
struct C_2e1b80_1;
struct C_2e1b80_2;
struct C_2e1b80_3;
struct C_2e1b80_4;
struct C_2e1b80_5;
struct C_2e1b80_6;
struct C_2e1b80_7;
struct C_2e1b80 {
    void f_2e1b80(unsigned p1);
    char _0[0x16a0];
    C_2e1b80_1* m16a0;
    char _16a8[0x8];
    C_2e1b80_2* m16b0;
    char _16b8[0x8];
    C_2e1b80_3* m16c0;
    char _16c8[0x38];
    C_2e1b80_4* m1700;
    char _1708[0x8];
    C_2e1b80_5* m1710;
    char _1718[0x8];
    C_2e1b80_6* m1720;
    char _1728[0x88];
    C_2e1b80_7* m17b0;
};
struct C_2e1b80_1 {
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
struct C_2e1b80_2 {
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
struct C_2e1b80_3 {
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
struct C_2e1b80_4 {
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
struct C_2e1b80_5 {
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
struct C_2e1b80_6 {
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
struct C_2e1b80_7 {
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
void C_2e1b80::f_2e1b80(unsigned p1) {
    if ((p1 & 255) != 12) {
        m16a0->v21(1);
        m16b0->v21(1);
        m16c0->v21(1);
        m1700->v21(1);
        m1710->v21(1);
        m1720->v21(1);
    }
    m17b0->v21(0);
}
}

namespace at_2e41e0 {
struct C_2e41e0;
struct C_2e41e0_4;
struct C_2e41e0_1;
struct C_2e41e0_2;
struct C_2e41e0_5;
struct C_2e41e0_3;
struct C_2e41e0 {
    void f_2e41e0(C_2e41e0_3* x1);
    char _0[0x20];
    C_2e41e0_1* m20;
};
struct C_2e41e0_4 {
};
struct C_2e41e0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_2e41e0_4 m30;
    char _31[0x1f];
    C_2e41e0_2* m50;
};
struct C_2e41e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_2e41e0_5 {
};
struct C_2e41e0_3 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_2e41e0_5 m20;
    char _21[0x1f];
    C_2e41e0_2* m40;
};
extern char data_1b75ce0;
void C_2e41e0::f_2e41e0(C_2e41e0_3* x1) {
    m20 = nullptr;
    C_2e41e0_1* x0_2 = (C_2e41e0_1*)::operator new(96);
    x0_2->m0 = &data_1b75ce0;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    x0_2->m20 = x1->m10;
    C_2e41e0_2* x0_3 = x1->m40;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    if (!x0_3) {
        x0_2->m50 = nullptr;
    } else {
        if ((void*)&x1->m20 != (void*)x0_3) {
            x0_2->m50 = x0_3;
            x1->m40 = nullptr;
        } else {
            x0_2->m50 = (C_2e41e0_2*)&x0_2->m30;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m30); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_2e4290 {
struct C_2e4290;
struct C_2e4290_2;
struct C_2e4290_1;
struct C_2e4290_4;
struct C_2e4290_3;
struct C_2e4290 {
    void f_2e4290(C_2e4290_3* x1);
    char _0[0x20];
    C_2e4290_1* m20;
};
struct C_2e4290_2 {
    void sub_02e46d0(void*);
};
struct C_2e4290_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_2e4290_2 m30;
};
struct C_2e4290_4 {
};
struct C_2e4290_3 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_2e4290_4 m20;
};
extern char data_1b75c98;
void C_2e4290::f_2e4290(C_2e4290_3* x1) {
    m20 = nullptr;
    C_2e4290_1* x0_2 = (C_2e4290_1*)::operator new(96);
    x0_2->m0 = &data_1b75c98;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    void* x1_1 = &x1->m20;
    x0_2->m20 = x1->m10;
    C_2e4290_2* x0_3 = &x0_2->m30;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x0_3->sub_02e46d0(x1_1);
    m20 = x0_2;
}
}

namespace at_2e45c0 {
struct C_2e45c0_0;
struct C_2e45c0_1;
struct C_2e45c0_2;
struct C_2e45c0_0 {
    char _0[0x1410];
    C_2e45c0_1* m1410;
};
struct C_2e45c0_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_2e45c0_2 {
    C_2e45c0_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
LOCAL void f_2e45c0(C_2e45c0_2* x0, bool p1) {
    Owner* x19_1;
    C_2e45c0_0* x22_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x22_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        C_2e45c0_1* x0_3 = x22_1->m1410;
        bool x8_2 = isActive((const void*)x0_3);
        x0_3->m40 = (p1 == 0 ? x0_3->m40 & 0xfffffffe : x0_3->m40 | 1);
        if (x8_2 != isActive((const void*)x0_3)) {
            [&]() INLINE noexcept { x0_3->v10(); }();
        }
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2e4a10 {
struct C_2e4a10_2;
struct C_2e4a10;
struct C_2e4a10_1;
struct C_2e4a10_2 {
};
struct C_2e4a10 {
    void f_2e4a10();
    char _0[0x20];
    Owner* m20;
    char _28[0x8];
    C_2e4a10_2 m30;
    char _31[0x1f];
    C_2e4a10_1* m50;
};
struct C_2e4a10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_2e4a10::f_2e4a10() {
    void* x8_1 = &m30;
    C_2e4a10_1* x0_1p = m50;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m20;
    if (x0_2) {
        x0_2->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_2e4a80 {
struct C_2e4a80_2;
struct C_2e4a80;
struct C_2e4a80_1;
struct C_2e4a80_2 {
    void sub_02e4a90(void*, void*);
};
struct C_2e4a80 {
    void f_2e4a80(C_2e4a80_1* x1, void* x2);
    char _0[0x10];
    C_2e4a80_2 m10;
};
struct C_2e4a80_1 {
    void* m0;
};
void C_2e4a80::f_2e4a80(C_2e4a80_1* x1, void* x2) {
    m10.sub_02e4a90(x1->m0, x2);
}
}

namespace at_2e4e90 {
struct C_2e4e90_2;
struct C_2e4e90;
struct C_2e4e90_1;
struct C_2e4e90_2 {
};
struct C_2e4e90 {
    void f_2e4e90();
    void* m0;
    char _8[0x18];
    Owner* m20;
    char _28[0x8];
    C_2e4e90_2 m30;
    char _31[0x1f];
    C_2e4e90_1* m50;
};
struct C_2e4e90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b75ce0;
void C_2e4e90::f_2e4e90() {
    m0 = &data_1b75ce0;
    void* x8_3 = &m30;
    C_2e4e90_1* x0_1p = m50;
    if ((void*)x8_3 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m20;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_2e56f0 {
struct C_2e56f0_0;
struct C_2e56f0_1;
struct C_2e56f0_2;
struct C_2e56f0_0 {
    void sub_0108f90(void*);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    C_2e56f0_1* m20;
    char _28[0x8];
};
struct C_2e56f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2e56f0_2 {
    void* m0;
    void* m8;
    void* m10;
};
extern char data_1b75d28;
void f_2e56f0(void* x0, C_2e56f0_2* x1) {
    C_2e56f0_0 fr0;
    void* x11_1 = x1->m8;
    void* x9_1 = x1->m10;
    void* x10_1 = x1->m0;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    fr0.m0 = &data_1b75d28;
    fr0.m8 = x10_1;
    fr0.m10 = x11_1;
    fr0.m18 = x9_1;
    fr0.m20 = (C_2e56f0_1*)&fr0;
    fr0.sub_0108f90(x0);
    C_2e56f0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_2e58e0 {
struct C_2e58e0_2;
struct C_2e58e0_0;
struct C_2e58e0_1;
struct C_2e58e0_2 {
};
struct C_2e58e0_0 {
    char _0[0xff0];
    C_2e58e0_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
};
struct C_2e58e0_1 {
    C_2e58e0_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02d7140(void*, unsigned);
LOCAL void f_2e58e0(C_2e58e0_1* x0) {
    Owner* x19_1;
    C_2e58e0_0* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        unsigned x8_2 = x21_1->mffd;
        if (x8_2 <= 3 && x8_2 != 2) {
            sub_02d7140(&x21_1->mff0, 2);
        }
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2ebc10 {
struct C_2ebc10_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02d7140(void*, unsigned);
LOCAL void f_2ebc10(C_2ebc10_0* x0) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02d7140(((char*)x21_1 + 4080), 10);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2ec560 {
struct C_2ec560_0;
struct C_2ec560_1;
struct C_2ec560_0 {
    void sub_02ec5c0(void*);
};
struct C_2ec560_1 {
    char _0[0x8];
    Owner* m8;
};
void f_2ec560(void* x0, C_2ec560_1* x1, void* x2) {
    C_2ec560_0* ad0 = (C_2ec560_0*)((char*)x0 + 8);
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
        ad0->sub_02ec5c0(x2);
        x19_1->__release_weak();
        return;
    }
    ad0->sub_02ec5c0(x2);
}
}

namespace at_2ec5c0 {
struct C_2ec5c0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*);
void sub_02ec690(void*, void*);
LOCAL void f_2ec5c0(C_2ec5c0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02ec690(x21_1, x1);
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2ed5d0 {
struct C_2ed5d0_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
void sub_02d6990(void*, void*, void*);
LOCAL void f_2ed5d0(C_2ed5d0_0* x0, void* x1, void* x2) {
    void* undef;
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_02d6990(x21_2, undef, x2);
        cw.on = false;
    }
    sub_02bbca0(x19_1);
}
}

namespace at_2ed7d0 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2ed7d0_0;
struct C_2ed7d0_1;
struct C_2ed7d0_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2ed7d0_1 {
    C_2ed7d0_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2ed7d0(C_2ed7d0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2ed7d0_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 5;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2ede60 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2ede60_0;
struct C_2ede60_1;
struct C_2ede60_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2ede60_1 {
    C_2ede60_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2ede60(C_2ede60_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2ede60_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 4;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2ee4f0 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2ee4f0_0;
struct C_2ee4f0_1;
struct C_2ee4f0_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2ee4f0_1 {
    C_2ee4f0_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2ee4f0(C_2ee4f0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2ee4f0_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 3;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2eeb80 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2eeb80_0;
struct C_2eeb80_1;
struct C_2eeb80_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2eeb80_1 {
    C_2eeb80_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2eeb80(C_2eeb80_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2eeb80_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 2;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2ef210 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2ef210_0;
struct C_2ef210_1;
struct C_2ef210_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2ef210_1 {
    C_2ef210_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2ef210(C_2ef210_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2ef210_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 1;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2ef8a0 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_2ef8a0_0;
struct C_2ef8a0_1;
struct C_2ef8a0_0 {
    char _0[0x197c];
    unsigned m197c;
};
struct C_2ef8a0_1 {
    C_2ef8a0_0* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
Two sub_02d5e10(void*, void*, void*);
Two f_2ef8a0(C_2ef8a0_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    Two x21_2;
    void* x22_2;
    C_2ef8a0_0* x23_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x23_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x22_2, (Owner*)x19_1)) {
        x21_2.b = 0; x21_2.a = 3;
    } else {
        x23_1->m197c = 0;
        new ((void*)&x21_2) Two(sub_02d5e10(x22_2, x1, x2));
    }
    return x21_2;
}
}

namespace at_2efcf0 {
struct C_2efcf0_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02bbca0(void*) noexcept;
bool sub_02d5a90(void*, void*);
void sub_02efde0(void*, void*);
bool f_2efcf0(C_2efcf0_0* x0, void* x1) {
    Owner* x0_1;
    bool x0_5;
    Owner* x19_1;
    bool x20_2;
    void* x21_1;
    void* x9_1;
    x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_02bbca0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        x20_2 = 0;
    } else {
        sub_02efde0(x21_1, x1);
        cw.on = true;
        x0_5 = sub_02d5a90(x21_1, x1);
        cw.on = false;
        x20_2 = x0_5;
    }
    sub_02bbca0(x19_1);
    return x20_2;
}
}

}
// family 0x02e0220 _ZN3per9at_2e02208C_2e02208f_2e0220Ev
// family 0x02e0280 _ZN3per9at_2e02808C_2e02808f_2e0280Ev
// family 0x02e0460 _ZN3per9at_2e04608C_2e04608f_2e0460Ev
// family 0x02e0810 _ZN3per9at_2e08108C_2e08108f_2e0810Ev
// family 0x02e0fe0 _ZN3per9at_2e0fe08C_2e0fe08f_2e0fe0Ev
// family 0x02e14f0 _ZN3per9at_2e14f08C_2e14f08f_2e14f0Ev
// family 0x02e18d0 _ZN3per9at_2e18d08C_2e18d08f_2e18d0Ev
// family 0x02e1920 _ZN3per9at_2e19208C_2e19208f_2e1920Ev
// family 0x02e1970 _ZN3per9at_2e19708C_2e19708f_2e1970Ev
// family 0x02e1b30 _ZN3per9at_2e1b308C_2e1b308f_2e1b30Ev
// family 0x02e1b80 _ZN3per9at_2e1b808C_2e1b808f_2e1b80Ej
// family 0x02e41e0 _ZN3per9at_2e41e08C_2e41e08f_2e41e0EPNS0_10C_2e41e0_3E
// family 0x02e4290 _ZN3per9at_2e42908C_2e42908f_2e4290EPNS0_10C_2e4290_3E
// family 0x02e45c0 _ZN3per9at_2e45c08f_2e45c0EPNS0_10C_2e45c0_2Eb
// family 0x02e4a10 _ZN3per9at_2e4a108C_2e4a108f_2e4a10Ev
// family 0x02e4a80 _ZN3per9at_2e4a808C_2e4a808f_2e4a80EPNS0_10C_2e4a80_1EPv
// family 0x02e4e90 _ZN3per9at_2e4e908C_2e4e908f_2e4e90Ev
// family 0x02e56f0 _ZN3per9at_2e56f08f_2e56f0EPvPNS0_10C_2e56f0_2E
// family 0x02e58e0 _ZN3per9at_2e58e08f_2e58e0EPNS0_10C_2e58e0_1E
// family 0x02ebc10 _ZN3per9at_2ebc108f_2ebc10EPNS0_10C_2ebc10_0E
// family 0x02ec560 _ZN3per9at_2ec5608f_2ec560EPvPNS0_10C_2ec560_1ES1_
// family 0x02ec5c0 _ZN3per9at_2ec5c08f_2ec5c0EPNS0_10C_2ec5c0_0EPv
// family 0x02ed5d0 _ZN3per9at_2ed5d08f_2ed5d0EPNS0_10C_2ed5d0_0EPvS3_
// family 0x02ed7d0 _ZN3per9at_2ed7d08f_2ed7d0EPNS0_10C_2ed7d0_1EPvS3_
// family 0x02ede60 _ZN3per9at_2ede608f_2ede60EPNS0_10C_2ede60_1EPvS3_
// family 0x02ee4f0 _ZN3per9at_2ee4f08f_2ee4f0EPNS0_10C_2ee4f0_1EPvS3_
// family 0x02eeb80 _ZN3per9at_2eeb808f_2eeb80EPNS0_10C_2eeb80_1EPvS3_
// family 0x02ef210 _ZN3per9at_2ef2108f_2ef210EPNS0_10C_2ef210_1EPvS3_
// family 0x02ef8a0 _ZN3per9at_2ef8a08f_2ef8a0EPNS0_10C_2ef8a0_1EPvS3_
// family 0x02efcf0 _ZN3per9at_2efcf08f_2efcf0EPNS0_10C_2efcf0_0EPv
