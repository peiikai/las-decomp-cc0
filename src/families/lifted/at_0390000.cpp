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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_390200 {
struct C_390200;
struct C_390200_1;
struct C_390200_2;
struct C_390200 {
    void f_390200(unsigned char p1);
    char _0[0x1160];
    C_390200_1* m1160;
    char _1168[0x8];
    C_390200_2* m1170;
};
struct C_390200_1 {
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
struct C_390200_2 {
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
void C_390200::f_390200(unsigned char p1) {
    if (p1 == 3) {
        return;
    }
    C_390200_1* x0_1 = m1160;
    x0_1->v21(1);
    m1170->v21(0);
}
}

namespace at_3905b0 {
struct C_3905b0;
struct C_3905b0_1;
struct C_3905b0_2;
struct C_3905b0 {
    void f_3905b0();
    char _0[0x1160];
    C_3905b0_1* m1160;
    char _1168[0x8];
    C_3905b0_2* m1170;
};
struct C_3905b0_1 {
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
struct C_3905b0_2 {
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
void C_3905b0::f_3905b0() {
    m1160->v21(1);
    m1170->v21(0);
}
}

namespace at_390730 {
struct C_390730_1;
struct C_390730;
struct C_390730_1 {
    void sub_038bf50(unsigned);
};
struct C_390730 {
    void f_390730();
    char _0[0x1200];
    C_390730_1 m1200;
    char _1201[0x3a3];
    short m15a4;
    short m15a6;
};
void C_390730::f_390730() {
    if ((int)m15a4 < (int)m15a6) {
        return;
    }
    m1200.sub_038bf50(5);
}
}

namespace at_390770 {
struct C_390770;
struct C_390770_1;
struct C_390770 {
    void sub_039a1f0();
    void f_390770();
    char _0[0x15a0];
    unsigned long m15a0;
};
struct C_390770_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern C_390770_1 data_1c341f8;
void C_390770::f_390770() {
    sub_039a1f0();
    unsigned x9_1 = data_1c341f8.m0;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    m15a0 = 0xb400003bb60b61ul;
}
}

namespace at_3907d0 {
struct C_3907d0_3;
struct C_3907d0_4;
struct C_3907d0;
struct C_3907d0_1;
struct C_3907d0_2;
struct C_3907d0_3 {
    void sub_038bf50(unsigned);
};
struct C_3907d0_4 {
};
struct C_3907d0 {
    unsigned sub_0399550(float);
    void sub_039a1f0();
    void f_3907d0();
    char _0[0x80];
    C_3907d0_1* m80;
    char _88[0x1178];
    C_3907d0_3 m1200;
    char _1201[0x3a3];
    short m15a4;
    short m15a6;
    char _15a8[0x10];
    unsigned m15b8;
    char _15bc[0x44];
    C_3907d0_4 m1600;
};
struct C_3907d0_1 {
    void sub_0fb6e00(void*);
};
struct C_3907d0_2 {
    float m0;
};
extern C_3907d0_2 data_16afd74;
void C_3907d0::f_3907d0() {
    if (sub_0399550(data_16afd74.m0) >> 0 & 1) {
        C_3907d0_1* x0_2 = m80;
        if (x0_2) {
            x0_2->sub_0fb6e00(&m1600);
        }
        m15b8 = -m15b8;
        sub_039a1f0();
    }
    if ((int)m15a4 < (int)m15a6) {
        return;
    }
    m1200.sub_038bf50(0);
}
}

namespace at_3909a0 {
struct C_3909a0_1;
struct C_3909a0;
struct C_3909a0_1 {
    void sub_038bf50(unsigned);
};
struct C_3909a0 {
    void f_3909a0();
    char _0[0x1200];
    C_3909a0_1 m1200;
    char _1201[0x3a3];
    short m15a4;
    short m15a6;
};
void C_3909a0::f_3909a0() {
    if ((int)m15a4 < (int)m15a6) {
        return;
    }
    m1200.sub_038bf50(7);
}
}

namespace at_3909e0 {
struct C_3909e0;
struct C_3909e0_1;
struct C_3909e0_2;
struct C_3909e0_3;
struct C_3909e0 {
    void f_3909e0();
    char _0[0x1000];
    C_3909e0_1* m1000;
    char _1008[0xa8];
    void* m10b0;
    Owner* m10b8;
    char _10c0[0xd0];
    C_3909e0_2* m1190;
    char _1198[0x408];
    unsigned long m15a0;
};
struct C_3909e0_1 {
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
struct C_3909e0_2 {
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
struct C_3909e0_3 {
    void* m0;
    Owner* m8;
};
void C_3909e0::f_3909e0() {
    C_3909e0_1* x0_1;
    C_3909e0_2* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_3909e0_3 fr0;
    x0_1 = m1000;
    fr0.m0 = m10b0;
    x8_2 = m10b8;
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
    x0_2 = m1190;
    m15a0 = 0x1400003d4ccccdul;
    x0_2->v21(1);
}
}

namespace at_390af0 {
struct C_390af0;
struct C_390af0_1;
struct C_390af0 {
    void sub_03998c0();
    void sub_0399a30();
    void f_390af0();
    char _0[0x1000];
    C_390af0_1* m1000;
    char _1008[0x59c];
    unsigned short m15a4;
};
struct C_390af0_1 {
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
void C_390af0::f_390af0() {
    if (m15a4 == 10) {
        sub_0399a30();
    }
    if (m1000->v23(0) >> 0 & 1) {
        sub_03998c0();
        return;
    }
}
}

namespace at_390b50 {
struct C_390b50;
struct C_390b50_1;
struct C_390b50 {
    void f_390b50();
    char _0[0x1190];
    C_390b50_1* m1190;
};
struct C_390b50_1 {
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
void C_390b50::f_390b50() {
    m1190->v21(0);
}
}

namespace at_390d20 {
struct C_390d20_2;
struct C_390d20;
struct C_390d20_1;
struct C_390d20_2 {
    void sub_038bf50(unsigned);
};
struct C_390d20 {
    void sub_03998c0();
    void f_390d20();
    char _0[0x1000];
    C_390d20_1* m1000;
    char _1008[0x1f8];
    C_390d20_2 m1200;
    char _1201[0x58a];
    unsigned char m178b;
};
struct C_390d20_1 {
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
void C_390d20::f_390d20() {
    if (m1000->v23(0) >> 0 & 1) {
        if (m178b != 0) {
            m1200.sub_038bf50(9);
            return;
        }
        sub_03998c0();
        return;
    }
}
}

namespace at_390f10 {
struct C_390f10 {
    void sub_03998c0();
    void f_390f10();
    char _0[0x15a4];
    short m15a4;
    short m15a6;
};
void C_390f10::f_390f10() {
    if ((int)m15a4 < (int)m15a6) {
        return;
    }
    sub_03998c0();
}
}

namespace at_390f30 {
struct C_390f30;
struct C_390f30_1;
struct C_390f30 {
    void f_390f30(unsigned char p1);
    char _0[0x11a0];
    C_390f30_1* m11a0;
    char _11a8[0x5e3];
    unsigned char m178b;
};
struct C_390f30_1 {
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
void C_390f30::f_390f30(unsigned char p1) {
    m11a0->v21(0);
    if (p1 != 8) {
        m178b = 1;
    }
}
}

namespace at_390f80 {
struct C_390f80;
struct C_390f80_1;
struct C_390f80_2;
struct C_390f80_3;
struct C_390f80 {
    void f_390f80();
    char _0[0x1000];
    C_390f80_1* m1000;
    char _1008[0x28];
    void* m1030;
    Owner* m1038;
    char _1040[0x568];
    C_390f80_3* m15a8;
    char _15b0[0x34];
    unsigned m15e4;
    float m15e8;
};
struct C_390f80_1 {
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
struct C_390f80_2 {
    void* m0;
    Owner* m8;
};
struct C_390f80_3 {
    char _0[0x1789];
    unsigned char m1789;
};
void C_390f80::f_390f80() {
    C_390f80_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_390f80_2 fr0;
    x0_1 = m1000;
    fr0.m0 = m1030;
    x8_2 = m1038;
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
    m15e4 = 0;
    m15e8 = 0.25f;
    m15a8->m1789 = 1;
}
}

namespace at_391090 {
struct C_391090_2;
struct C_391090;
struct C_391090_1;
struct C_391090_2 {
    void sub_038bf50(unsigned);
};
struct C_391090 {
    void f_391090();
    char _0[0x1000];
    C_391090_1* m1000;
    char _1008[0x1f8];
    C_391090_2 m1200;
};
struct C_391090_1 {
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
void C_391090::f_391090() {
    if (m1000->v23(0) >> 0 & 1) {
        m1200.sub_038bf50(14);
        return;
    }
}
}

namespace at_391270 {
struct C_391270 {
    void sub_03995f0(unsigned);
    void f_391270(unsigned p1);
};
void C_391270::f_391270(unsigned p1) {
    sub_03995f0((p1 & 255) != 13);
}
}

namespace at_391280 {
struct C_391280;
struct C_391280_1;
struct C_391280_2;
struct C_391280_3;
struct C_391280 {
    bool sub_0399550(float);
    void sub_03995f0(unsigned);
    void f_391280();
    char _0[0x80];
    C_391280_3* m80;
    char _88[0xf78];
    C_391280_2* m1000;
    char _1008[0x5b0];
    unsigned m15b8;
    char _15bc[0x24];
    float m15e0;
    float m15e4;
    float m15e8;
    char _15ec[0x14];
    V4 m1600;
};
struct C_391280_1 {
    V4 m0;
};
struct C_391280_2 {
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
struct C_391280_3 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_391280_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_391280_1 data_1cc6e10;
void C_391280::f_391280() {
    C_391280_1* x8_8;
    C_391280_2* x0_1 = m1000;
    x0_1->v27(m15e0 / 0.07500000298023224f);
    bool x0_3 = sub_0399550(m15e0);
    C_391280_3* x20_1 = m80;
    if (x0_3) {
        if (x20_1) {
            x20_1->sub_0fb6e00(&m1600);
        }
        m15b8 = -m15b8;
        sub_03995f0(0);
        return;
    }
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_8 = &x20_1->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    V4 q0_5 = vSub(m1600, x8_8->m0);
    if (vGet(vDot(q0_5, q0_5), 0) <= 1.440000057220459f) {
        m15e4 = 0.016667f;
        m15e8 = 0.05f;
    }
}
}

namespace at_3913a0 {
struct C_3913a0;
struct C_3913a0_1;
struct C_3913a0_2;
struct C_3913a0_3;
struct C_3913a0 {
    void sub_038c110(unsigned);
    void f_3913a0();
    char _0[0x11b0];
    C_3913a0_2* m11b0;
};
struct C_3913a0_1 {
    char _0[0x30];
    C_3913a0_3* m30;
    void* m38;
};
struct C_3913a0_2 {
    char _0[0x58];
    C_3913a0_1* m58;
};
struct C_3913a0_3 {
    void sub_10d4c00(void*);
};
void C_3913a0::f_3913a0() {
    C_3913a0_1* x8_2 = m11b0->m58;
    if (x8_2) {
        x8_2->m30->sub_10d4c00(x8_2->m38);
    }
    sub_038c110(0);
}
}

namespace at_392880 {
struct C_392880;
struct C_392880_1;
struct C_392880_2;
struct C_392880 {
    void sub_0392d40(void*, void*, void*, void*);
    void f_392880(C_392880_2* x1, void* x2, void* x3);
    void* m0;
    void* m8;
};
struct C_392880_1 {
    void* m0;
    Owner* m8;
};
struct C_392880_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    Owner* m88;
};
void C_392880::f_392880(C_392880_2* x1, void* x2, void* x3) {
    Owner* x19_1;
    C_392880_1 fr0;
    if (!(x1->m40 >> 31 & 1)) {
        x19_1 = x1->m88;
        fr0.m0 = x1->m80;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0392d40(x1, x2, &fr0, x3);
        c3.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_392d00 {
struct C_392d00_1;
struct C_392d00_0;
struct C_392d00_1 {
};
struct C_392d00_0 {
    char _0[0x1200];
    C_392d00_1 m1200;
    char _1201[0xc];
    unsigned char m120d;
};
void* sub_038bf50(void*, unsigned);
void* f_392d00(C_392d00_0* x0) {
    void* x0_1 = &x0->m1200;
    unsigned t1 = x0->m120d;
    if (t1 < 6) {
        return sub_038bf50(x0_1, 12);
    }
    if (t1 == 6) {
        return sub_038bf50(x0_1, 7);
    }
    return x0_1;
}
}

namespace at_393ce0 {
struct C_393ce0;
struct C_393ce0_1;
struct C_393ce0_2;
struct C_393ce0 {
    void f_393ce0();
    char _0[0x15a8];
    C_393ce0_1* m15a8;
    C_393ce0_2* m15b0;
    char _15b8[0x2c];
    unsigned m15e4;
    float m15e8;
};
struct C_393ce0_1 {
    void sub_0393db0();
};
struct C_393ce0_2 {
    void sub_0381990();
};
void sub_0381990(void*);
LOCAL void C_393ce0::f_393ce0() {
    m15e4 = 0;
    m15e8 = 0.25f;
    C_393ce0_1* x8_2 = m15a8;
    C_393ce0_2* x20_1 = m15b0;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        m15a8->sub_0393db0();
        m15a8 = nullptr;
        C_393ce0_2* x0_2 = m15b0;
        m15b0 = nullptr;
        x0_2->sub_0381990();
        sub_0381990(nullptr);
    }
}
}

namespace at_393db0 {
struct C_393db0;
struct C_393db0_1;
struct C_393db0 {
    void sub_0fac040();
    void f_393db0();
    char _0[0xa2];
    unsigned short ma2;
    char _a4[0x1504];
    void* m15a8;
    C_393db0_1* m15b0;
};
struct C_393db0_1 {
    void sub_0381990();
};
void sub_0381990(void*);
LOCAL void C_393db0::f_393db0() {
    m15a8 = nullptr;
    C_393db0_1* x0_1 = m15b0;
    m15b0 = nullptr;
    x0_1->sub_0381990();
    sub_0381990(nullptr);
    ma2 = ma2 | 4;
    sub_0fac040();
}
}

namespace at_394010 {
struct C_394010_2;
struct C_394010;
struct C_394010_3;
struct C_394010_1;
struct C_394010_2 {
    void sub_038bf50(unsigned);
};
struct C_394010 {
    void f_394010();
    char _0[0x1200];
    C_394010_2 m1200;
    char _1201[0x3a7];
    C_394010_1* m15a8;
    void* m15b0;
};
struct C_394010_3 {
    void sub_038bf50(unsigned);
};
struct C_394010_1 {
    char _0[0x1200];
    C_394010_3 m1200;
};
void C_394010::f_394010() {
    m1200.sub_038bf50(0);
    C_394010_1* x8_2 = m15a8;
    void* x20_1 = m15b0;
    if (!isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        return;
    }
    m15a8->m1200.sub_038bf50(0);
}
}

namespace at_399550 {
struct C_399550;
struct C_399550_1;
struct C_399550_2;
struct C_399550 {
    unsigned f_399550(float s0) noexcept;
    char _0[0x80];
    C_399550_2* m80;
    char _88[0x1530];
    float m15b8;
    char _15bc[0x44];
    V4 m1600;
};
struct C_399550_1 {
    V4 m0;
};
struct C_399550_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_399550_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_399550_1 data_1cc6e10;
unsigned C_399550::f_399550(float s0) noexcept {
    unsigned x0_1;
    C_399550_1* x8_2;
    C_399550_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m1600, x8_2->m0);
    if (!(vGet(vDot(q0_2, q0_2), 0) <= s0 * s0)) {
        x0_1 = (float)bits<int>(m15b8) * vGet(q0_2, 0) < 0.0f;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_39a420 {
struct C_39a420;
struct C_39a420_1;
struct C_39a420_4;
struct C_39a420_2;
struct C_39a420_3;
struct C_39a420 {
    unsigned f_39a420();
    char _0[0x268];
    float m268;
    char _26c[0x151c];
    unsigned char m1788;
    unsigned char m1789;
};
struct C_39a420_1 {
    char _0[0x4b8];
    C_39a420_3* m4b8;
    Owner* m4c0;
};
struct C_39a420_4 {
    char _0[0x8];
    float m8;
};
struct C_39a420_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_39a420_4 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_39a420_3 {
    char _0[0x80];
    C_39a420_2* m80;
};
void sub_0007370();
void sub_001bcf0();
extern C_39a420_4 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_39a420::f_39a420() {
    float s0_2;
    C_39a420_1* x19_1;
    Owner* x19_2;
    unsigned x20_2;
    C_39a420_2* x21_2;
    C_39a420_3* x8_1;
    C_39a420_4* x8_3;
    x19_1 = (C_39a420_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_1 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x8_1) {
        x21_2 = x8_1->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
            }
            x8_3 = &x21_2->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        s0_2 = x8_3->m8 - m268;
        if (!(s0_2 >= 0.0f)) {
L39a48c:;
            x20_2 = 2;
        } else {
            if (m1788 == 0 || m1789 == 0) {
                if (!(s0_2 <= 4.5f)) {
                    if (s0_2 <= 10.0f) {
                        x20_2 = 1;
                    } else {
                        goto L39a48c;
                    }
                } else {
L39a50c:;
                    x20_2 = 0;
                }
            } else {
                if (s0_2 <= 10.0f) {
                    goto L39a50c;
                }
                goto L39a48c;
            }
        }
    } else {
        goto L39a48c;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_39a6a0 {
struct C_39a6a0;
struct C_39a6a0_1;
struct C_39a6a0_2;
struct C_39a6a0_3;
struct C_39a6a0_4;
struct C_39a6a0_5;
struct C_39a6a0 {
    unsigned f_39a6a0();
    char _0[0x80];
    C_39a6a0_5* m80;
};
struct C_39a6a0_1 {
    V4 m0;
};
struct C_39a6a0_2 {
    char _0[0x4b8];
    C_39a6a0_3* m4b8;
    Owner* m4c0;
};
struct C_39a6a0_3 {
    char _0[0x80];
    C_39a6a0_4* m80;
};
struct C_39a6a0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_39a6a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_39a6a0_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_39a6a0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_39a6a0_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_39a6a0::f_39a6a0() {
    unsigned x20_3;
    C_39a6a0_1* x21_3;
    C_39a6a0_1* x8_4;
    C_39a6a0_2* x19_1 = (C_39a6a0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_39a6a0_3* x8_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    if (x8_1) {
        C_39a6a0_4* x21_2 = x8_1->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
            }
            x21_3 = &x21_2->mb0;
        } else {
            x21_3 = &data_1cc6e10;
        }
        C_39a6a0_5* x20_2 = m80;
        if (!x20_2) {
            x8_4 = &data_1cc6e10;
        } else {
            if (x20_2->me0 != 0) {
                [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
            }
            x8_4 = &x20_2->mb0;
        }
        x20_3 = vGet(vUnit(vMix(vSub(x21_3->m0, x8_4->m0), vOne(0.0f), 0, 4, 2, 3)), 2) >= 0.2588190734386444f;
    } else {
        x20_3 = 0;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
    return x20_3;
}
}

namespace at_39b7b0 {
struct C_39b7b0_1;
struct C_39b7b0;
struct C_39b7b0_1 {
    unsigned long sub_039b7d0(void*);
};
struct C_39b7b0 {
    unsigned long f_39b7b0(void* x1, void* x2);
    char _0[0x8];
    C_39b7b0_1 m8;
};
unsigned long C_39b7b0::f_39b7b0(void* x1, void* x2) {
    return m8.sub_039b7d0(x2) & 65535;
}
}

namespace at_39b7d0 {
struct C_39b7d0;
struct C_39b7d0_1;
struct C_39b7d0_2;
struct C_39b7d0_3;
struct C_39b7d0_4;
struct C_39b7d0_7;
struct C_39b7d0_5;
struct C_39b7d0_6;
struct C_39b7d0_8;
struct C_39b7d0 {
    unsigned long f_39b7d0(C_39b7d0_8* x1) noexcept;
    C_39b7d0_4* m0;
    Owner* m8;
};
struct C_39b7d0_1 {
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
    virtual unsigned v22();
};
struct C_39b7d0_2 {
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
    virtual unsigned v22();
};
struct C_39b7d0_3 {
    void sub_0381990() noexcept;
};
struct C_39b7d0_4 {
    char _0[0x80];
    C_39b7d0_5* m80;
    char _88[0x1108];
    C_39b7d0_1* m1190;
    char _1198[0x8];
    C_39b7d0_2* m11a0;
};
struct C_39b7d0_7 {
    V4 m0;
};
struct C_39b7d0_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_39b7d0_7 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_39b7d0_6 {
    char _0[0xd];
    unsigned char md;
};
struct C_39b7d0_8 {
    char _0[0x20];
    C_39b7d0_6* m20;
    void* m28;
    V4 m30;
};
unsigned sub_00b3d40(unsigned, void*) noexcept;
extern C_39b7d0_7 data_1cc6e10;
unsigned long C_39b7d0::f_39b7d0(C_39b7d0_8* x1) noexcept {
    Owner* x0_1;
    C_39b7d0_1* x0_5;
    C_39b7d0_2* x0_7;
    C_39b7d0_3* x19_1;
    void* x1_1;
    unsigned long x20_2;
    C_39b7d0_4* x21_2;
    C_39b7d0_5* x21_3;
    C_39b7d0_6* x8_1;
    C_39b7d0_7* x8_8;
    x0_1 = m8;
    if (!x0_1) {
        goto lock2z;
    }
n1:;
    x19_1 = (C_39b7d0_3*)x0_1->lock();
    goto lock2y;
lock2z:;
    x19_1 = nullptr;
lock2y:;
    if (!x19_1) {
        goto lock2o;
    }
lock2g:;
    x21_2 = m0;
    goto n2;
lock2o:;
    x21_2 = nullptr;
n2:;
    if (!x21_2) {
        goto L39b8cc;
    }
n3:;
    x8_1 = x1->m20;
    x1_1 = x1->m28;
    if ((sub_00b3d40(x8_1->md, x1_1) & 255) == 3) {
        goto L39b8cc;
    }
n4:;
    x0_5 = x21_2->m1190;
    if (x0_5->v22() >> 0 & 1) {
        goto L39b844;
    }
n5:;
    x0_7 = x21_2->m11a0;
    if (!(x0_7->v22() >> 0 & 1)) {
        goto L39b8c0;
    }
L39b844:;
    x21_3 = x21_2->m80;
    if (!x21_3) {
        goto L39b8f8;
    }
n7:;
    if (x21_3->me0 != 0) {
        goto L39b8ec;
    }
L39b854:;
    x8_8 = &x21_3->mb0;
L39b858:;
    if (vGet(vUnit(vMix(vSub(x1->m30, x8_8->m0), vOne(0.0f), 0, 4, 2, 3)), 2) >= 0.2588190734386444f) {
        goto L39b8cc;
    }
L39b8c0:;
    x20_2 = 1;
    goto L39b8d0;
    x19_1 = nullptr;
L39b8cc:;
    x20_2 = 3;
L39b8d0:;
    x19_1->sub_0381990();
    return x20_2;
L39b8ec:;
    x21_3->sub_0fb63e0();
    goto L39b854;
L39b8f8:;
    x8_8 = &data_1cc6e10;
    goto L39b858;
}
}

namespace at_39ba60 {
struct C_39ba60_3;
struct C_39ba60_0;
struct C_39ba60_1;
struct C_39ba60_2;
struct C_39ba60_3 {
};
struct C_39ba60_0 {
    char _0[0x1200];
    C_39ba60_3 m1200;
    char _1201[0xc];
    unsigned char m120d;
};
struct C_39ba60_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_39ba60_2 {
    C_39ba60_0* m0;
    Owner* m8;
};
void sub_0381990(void*) noexcept;
void sub_0383720(void*, void*, void*, void*);
void sub_038bf50(void*, unsigned);
void f_39ba60(C_39ba60_2* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    C_39ba60_0* x22_2;
    unsigned short fre4_; C_39ba60_1& fre4 = *(C_39ba60_1*)&fre4_;
    fre4.m0 = p1;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c3_ = [&]() INLINE {
            sub_0381990(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0383720(x22_2, &fre4, x2, x3);
        c3.on = false;
        }
        if (x22_2->m120d == 2) {
            sub_038bf50(&x22_2->m1200, 3);
        }
    }
    sub_0381990(x19_1);
}
}

namespace at_39ed70 {
struct C_39ed70_1;
struct C_39ed70;
struct C_39ed70_1 {
};
struct C_39ed70 {
    void sub_039ee30(unsigned);
    void f_39ed70(unsigned long x1);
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
    C_39ed70_1 m12b8;
    char _12b9[0x127];
    unsigned char m13e0;
    char _13e1[0xf];
    Wide m13f0;
    unsigned char m1400;
};
extern char data_1b6f7d0;
extern char data_1b7f630;
extern char data_1b7f790;
void C_39ed70::f_39ed70(unsigned long x1) {
    sub_039ee30((unsigned)x1);
    mffc = 65280;
    unsigned x8_2 = ma4;
    mffe = 255;
    m0 = &data_1b7f630;
    unsigned x9_5 = ma2;
    ma2 = x9_5 | 16;
    mff8 = 0;
    ma4 = x8_2 | 259;
    mff0 = &data_1b7f790;
    m12a8 = &data_1b6f7d0;
    m1020 = nullptr;
    m1030 = nullptr;
    m12b0 = 0;
    (unsigned long)__builtin_memset(&m12b8, 0, 296);
    m13e0 = 2;
    put16(m13f0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1400 = 0;
}
}

}
// family 0x0390200 _ZN3per9at_3902008C_3902008f_390200Eh
// family 0x03905b0 _ZN3per9at_3905b08C_3905b08f_3905b0Ev
// family 0x0390730 _ZN3per9at_3907308C_3907308f_390730Ev
// family 0x0390770 _ZN3per9at_3907708C_3907708f_390770Ev
// family 0x03907d0 _ZN3per9at_3907d08C_3907d08f_3907d0Ev
// family 0x03909a0 _ZN3per9at_3909a08C_3909a08f_3909a0Ev
// family 0x03909e0 _ZN3per9at_3909e08C_3909e08f_3909e0Ev
// family 0x0390af0 _ZN3per9at_390af08C_390af08f_390af0Ev
// family 0x0390b50 _ZN3per9at_390b508C_390b508f_390b50Ev
// family 0x0390d20 _ZN3per9at_390d208C_390d208f_390d20Ev
// family 0x0390f10 _ZN3per9at_390f108C_390f108f_390f10Ev
// family 0x0390f30 _ZN3per9at_390f308C_390f308f_390f30Eh
// family 0x0390f80 _ZN3per9at_390f808C_390f808f_390f80Ev
// family 0x0391090 _ZN3per9at_3910908C_3910908f_391090Ev
// family 0x0391270 _ZN3per9at_3912708C_3912708f_391270Ej
// family 0x0391280 _ZN3per9at_3912808C_3912808f_391280Ev
// family 0x03913a0 _ZN3per9at_3913a08C_3913a08f_3913a0Ev
// family 0x0392880 _ZN3per9at_3928808C_3928808f_392880EPNS0_10C_392880_2EPvS4_
// family 0x0392d00 _ZN3per9at_392d008f_392d00EPNS0_10C_392d00_0E
// family 0x0393ce0 _ZN3per9at_393ce08C_393ce08f_393ce0Ev
// family 0x0393db0 _ZN3per9at_393db08C_393db08f_393db0Ev
// family 0x0394010 _ZN3per9at_3940108C_3940108f_394010Ev
// family 0x0399550 _ZN3per9at_3995508C_3995508f_399550Ef
// family 0x039a420 _ZN3per9at_39a4208C_39a4208f_39a420Ev
// family 0x039a6a0 _ZN3per9at_39a6a08C_39a6a08f_39a6a0Ev
// family 0x039b7b0 _ZN3per9at_39b7b08C_39b7b08f_39b7b0EPvS2_
// family 0x039b7d0 _ZN3per9at_39b7d08C_39b7d08f_39b7d0EPNS0_10C_39b7d0_8E
// family 0x039ba60 _ZN3per9at_39ba608f_39ba60EPNS0_10C_39ba60_2EjPvS3_
// family 0x039ed70 _ZN3per9at_39ed708C_39ed708f_39ed70Em
