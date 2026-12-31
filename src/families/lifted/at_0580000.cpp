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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_585950 {
struct C_585950 {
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
    void sub_001de40() noexcept;
    void f_585950() noexcept;
    char _8[0x162e];
    unsigned char m1636;
};
void C_585950::f_585950() noexcept {
    if (m1636 != 0) {
        v25();
        m1636 = 0;
    }
    sub_001de40();
}
}

namespace at_585ae0 {
struct C_585ae0 {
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
    void f_585ae0();
    char _8[0x162e];
    unsigned char m1636;
};
void C_585ae0::f_585ae0() {
    m1636 = 1;
    v24();
}
}

namespace at_585b00 {
struct C_585b00 {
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
    void f_585b00();
    char _8[0x162e];
    unsigned char m1636;
};
void C_585b00::f_585b00() {
    m1636 = 0;
    v25();
}
}

namespace at_585b20 {
struct C_585b20_4;
struct C_585b20_3;
struct C_585b20;
struct C_585b20_1;
struct C_585b20_2;
struct C_585b20_4 {
    void sub_0585c00(unsigned);
};
struct C_585b20_3 {
};
struct C_585b20 {
    void f_585b20();
    char _0[0x80];
    C_585b20_1* m80;
    char _88[0x1d8];
    C_585b20_3 m260;
    char _261[0xdff];
    C_585b20_4 m1060;
    char _1061[0x55f];
    C_585b20_2* m15c0;
    char _15c8[0x58];
    void* m1620;
    void* m1628;
    unsigned m1630;
    char _1634[0x2];
    unsigned char m1636;
};
struct C_585b20_1 {
    void sub_0fb68e0(void*);
};
struct C_585b20_2 {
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
void C_585b20::f_585b20() {
    m1636 = 0;
    C_585b20_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    void* x8_4 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1620 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1628 = x8_4;
    m1630 = 0;
    m15c0->v24();
    m1060.sub_0585c00(0);
}
}

namespace at_585b90 {
struct C_585b90_1;
struct C_585b90;
struct C_585b90_1 {
    void sub_0585c00(unsigned);
};
struct C_585b90 {
    unsigned long sub_0582f60(void*, void*);
    unsigned long f_585b90(void* x1, void* x2);
    char _0[0x1060];
    C_585b90_1 m1060;
    char _1061[0xc];
    unsigned char m106d;
    char _106e[0x4be];
    short m152c;
    short m152e;
};
unsigned long C_585b90::f_585b90(void* x1, void* x2) {
    void* undef;
    unsigned long x19_1;
    unsigned long x8_4;
    if (m106d != 2 || (int)m152c < (int)m152e) {
        unsigned long x0_1 = sub_0582f60(undef, x2);
        x8_4 = x0_1 & 65280;
        x19_1 = x0_1 & 255;
    } else {
        x19_1 = 3;
        m1060.sub_0585c00(3);
        x8_4 = 0;
    }
    return x19_1 | x8_4;
}
}

namespace at_586180 {
struct C_586180_6;
struct C_586180_7;
struct C_586180;
struct C_586180_1;
struct C_586180_2;
struct C_586180_3;
struct C_586180_4;
struct C_586180_5;
struct C_586180_6 {
    void sub_0585c00(unsigned);
    void sub_05862f0();
};
struct C_586180_7 {
    void sub_07c5b80(void*);
};
struct C_586180 {
    void f_586180();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_586180_4* m80;
    char _88[0xfd8];
    C_586180_6 m1060;
    char _1061[0xc];
    unsigned char m106d;
    char _106e[0x4c2];
    C_586180_7 m1530;
    char _1531[0xf];
    V4 m1540;
    char _1550[0xc];
    unsigned m155c;
    char _1560[0x30];
    void* m1590;
    char _1598[0x28];
    C_586180_3* m15c0;
    char _15c8[0x58];
    V4 m1620;
};
struct C_586180_1 {
    V4 m0;
};
struct C_586180_2 {
    V4 m0;
};
struct C_586180_3 {
    unsigned sub_01310e0(unsigned);
    char _0[0xb0];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_586180_4 {
    void sub_0fb73c0(void*);
};
struct C_586180_5 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_586180_5 data_1cc6e80;
void C_586180::f_586180() {
    C_586180_1 fr10;
    C_586180_2 fr0;
    C_586180_3* x0_1 = m15c0;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(m106d);
        if (m106d != (unsigned char)x0_2) {
            m1060.sub_0585c00(x0_2);
        }
    }
    m1060.sub_05862f0();
    if (!(m40 >> 31 & 1)) {
        m1530.sub_07c5b80(&m15c0);
        V4 q0_1 = m15c0->mb0;
        if (m106d <= 8) {
            q0_1 = vAdd(q0_1, vAdd(m1540, m1620));
        }
        fr10.m0 = q0_1;
        void* x0_6 = m1590;
        float s1_3 = data_1cc6e80.m0;
        put<26, unsigned long, float, float>(&fr0, x0_6, (unsigned long)&fr10, 0.0f, s1_3);
        fr0.m0 = sub_07c58a0(m155c);
        C_586180_4* x0_8 = m80;
        if (x0_8) {
            x0_8->sub_0fb73c0(&fr0);
        }
    }
}
}

namespace at_586b60 {
struct C_586b60_8;
struct C_586b60;
struct C_586b60_1;
struct C_586b60_2;
struct C_586b60_3;
struct C_586b60_4;
struct C_586b60_5;
struct C_586b60_6;
struct C_586b60_7;
struct C_586b60_8 {
};
struct C_586b60 {
    void f_586b60();
    char _0[0x80];
    C_586b60_3* m80;
    char _88[0x1d8];
    C_586b60_8 m260;
    char _261[0x12bf];
    unsigned long m1520;
    unsigned long m1528;
    char _1530[0x20];
    void* m1550;
    char _1558[0x4];
    unsigned m155c;
    unsigned m1560;
    char _1564[0xc];
    C_586b60_1* m1570;
    char _1578[0x8];
    C_586b60_2* m1580;
    char _1588[0x8];
    C_586b60_4* m1590;
    char _1598[0x8];
    C_586b60_5* m15a0;
    char _15a8[0x8];
    C_586b60_6* m15b0;
    char _15b8[0x8];
    C_586b60_7* m15c0;
    char _15c8[0x58];
    void* m1620;
    void* m1628;
    unsigned m1630;
};
struct C_586b60_1 {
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
struct C_586b60_2 {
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
struct C_586b60_3 {
    void sub_0fb68e0(void*);
};
struct C_586b60_4 {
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
struct C_586b60_5 {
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
struct C_586b60_6 {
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
struct C_586b60_7 {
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
void C_586b60::f_586b60() {
    C_586b60_1* x0_1 = m1570;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_586b60_2* x0_2 = m1580;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_586b60_3* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb68e0(&m260);
    }
    void* x9_5 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1628 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1620 = x9_5;
    m1630 = 0;
    m1550 = nullptr;
    m155c = 0;
    m1560 = 0;
    C_586b60_4* x0_4 = m1590;
    x0_4->v21(0);
    C_586b60_5* x0_5 = m15a0;
    x0_5->v21(0);
    C_586b60_6* x0_6 = m15b0;
    x0_6->v21(0);
    C_586b60_7* x0_7 = m15c0;
    m1520 = 0xffff0000bf800000ul;
    m1528 = 0xffff0000bf800000ul;
    x0_7->v24();
}
}

namespace at_586cb0 {
struct C_586cb0;
struct C_586cb0_1;
struct C_586cb0_2;
struct C_586cb0_3;
struct C_586cb0_4;
struct C_586cb0_5;
struct C_586cb0_6;
struct C_586cb0_7;
struct C_586cb0 {
    void f_586cb0();
    char _0[0x80];
    C_586cb0_6* m80;
    Owner* m88;
    char _90[0xfb0];
    void* m1040;
    Owner* m1048;
    char _1050[0x4d0];
    unsigned long m1520;
    char _1528[0x28];
    void* m1550;
    char _1558[0x4];
    unsigned m155c;
    unsigned m1560;
    char _1564[0xc];
    C_586cb0_1* m1570;
    char _1578[0x8];
    C_586cb0_2* m1580;
    char _1588[0x8];
    C_586cb0_5* m1590;
    char _1598[0x8];
    C_586cb0_3* m15a0;
    char _15a8[0x8];
    C_586cb0_4* m15b0;
    char _15b8[0x48];
    void* m1600;
    void* m1608;
    char _1610[0x10];
    Wide m1620;
    unsigned m1630;
};
struct C_586cb0_1 {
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
struct C_586cb0_2 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_586cb0_3 {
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
struct C_586cb0_4 {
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
struct C_586cb0_5 {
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
struct C_586cb0_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_586cb0_7 {
    void* m0;
    Owner* m8;
};
void C_586cb0::f_586cb0() {
    C_586cb0_1* x0_1;
    C_586cb0_2* x0_2;
    C_586cb0_2* x0_3;
    C_586cb0_3* x0_4;
    C_586cb0_4* x0_5;
    C_586cb0_5* x0_6;
    Owner* x20_3;
    Owner* x20_4;
    C_586cb0_6* x21_1;
    bool x8_1;
    Owner* x8_10;
    bool x8_5;
    C_586cb0_7 fr0;
    x0_1 = m1570;
    x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    x0_2 = m1580;
    x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    x0_3 = m1580;
    fr0.m0 = m1040;
    x8_10 = m1048;
    fr0.m8 = x8_10;
    if (x8_10) {
        x8_10->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_5e = fr0.m8;
        if (x20_5e) {
            x20_5e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m1550 = nullptr;
    m155c = 0;
    m1560 = 0;
    x0_4 = m15a0;
    x0_4->v21(0);
    x0_5 = m15b0;
    x0_5->v21(0);
    x0_6 = m1590;
    x0_6->v21(0);
    x21_1 = m80;
    x20_4 = m88;
    if (x20_4) {
        x20_4->__add_shared();
    }
    if (x21_1->me0 != 0) {
        [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
    }
    m1608 = x21_1->mb8;
    m1600 = x21_1->mb0;
    if (x20_4) {
        x20_4->__release_shared();
    }
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1630 = 0;
    m1520 = 0x5a00003c360b61ul;
}
}

namespace at_586f20 {
struct C_586f20_1;
struct C_586f20;
struct C_586f20_1 {
    void sub_0585c00(unsigned);
};
struct C_586f20 {
    void sub_0588300(float);
    void f_586f20();
    char _0[0x1060];
    C_586f20_1 m1060;
    char _1061[0x4c3];
    short m1524;
    short m1526;
};
void C_586f20::f_586f20() {
    unsigned x9_1 = (unsigned)m1524;
    unsigned x8_1 = (unsigned)m1526;
    if ((int)x9_1 < (int)x8_1) {
        m1524 = x9_1 + 1;
    }
    sub_0588300(1.0f / (float)(int)x8_1);
    if ((int)m1524 < (int)m1526) {
        return;
    }
    m1060.sub_0585c00(2);
}
}

namespace at_586fa0 {
struct C_586fa0;
struct C_586fa0_1;
struct C_586fa0_2;
struct C_586fa0_3;
struct C_586fa0_4;
struct C_586fa0_5;
struct C_586fa0 {
    void f_586fa0();
    char _0[0x1050];
    void* m1050;
    Owner* m1058;
    char _1060[0x4f0];
    void* m1550;
    char _1558[0x4];
    unsigned m155c;
    unsigned m1560;
    char _1564[0x1c];
    C_586fa0_1* m1580;
    char _1588[0x8];
    C_586fa0_4* m1590;
    char _1598[0x8];
    C_586fa0_2* m15a0;
    char _15a8[0x8];
    C_586fa0_3* m15b0;
    char _15b8[0x68];
    Wide m1620;
};
struct C_586fa0_1 {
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
struct C_586fa0_2 {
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
struct C_586fa0_3 {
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
struct C_586fa0_4 {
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
struct C_586fa0_5 {
    void* m0;
    Owner* m8;
};
void C_586fa0::f_586fa0() {
    C_586fa0_1* x0_1;
    C_586fa0_2* x0_2;
    C_586fa0_3* x0_3;
    C_586fa0_4* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_586fa0_5 fr0;
    x0_1 = m1580;
    fr0.m0 = m1050;
    x8_2 = m1058;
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
    m1550 = nullptr;
    m155c = 0;
    m1560 = 0;
    x0_2 = m15a0;
    x0_2->v21(0);
    x0_3 = m15b0;
    x0_3->v21(1);
    x0_4 = m1590;
    x0_4->v21(0);
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
}
}

namespace at_5870f0 {
struct C_5870f0 {
    void f_5870f0();
    char _0[0x152c];
    short m152c;
    short m152e;
};
void C_5870f0::f_5870f0() {
    unsigned x8_1 = (unsigned)m152c;
    if ((int)x8_1 >= (int)m152e) {
        return;
    }
    m152c = x8_1 + 1;
}
}

namespace at_587110 {
struct C_587110;
struct C_587110_1;
struct C_587110_2;
struct C_587110_3;
struct C_587110_4;
struct C_587110_5;
struct C_587110_6;
struct C_587110 {
    void f_587110();
    char _0[0x1030];
    void* m1030;
    Owner* m1038;
    char _1040[0x4e0];
    unsigned long m1520;
    char _1528[0x28];
    void* m1550;
    char _1558[0x4];
    unsigned m155c;
    unsigned m1560;
    char _1564[0x1c];
    C_587110_1* m1580;
    char _1588[0x8];
    C_587110_4* m1590;
    char _1598[0x8];
    C_587110_2* m15a0;
    char _15a8[0x8];
    C_587110_3* m15b0;
    char _15b8[0x68];
    Wide m1620;
};
struct C_587110_1 {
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
struct C_587110_2 {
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
struct C_587110_3 {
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
struct C_587110_4 {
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
struct C_587110_5 {
    void* m0;
    Owner* m8;
};
struct C_587110_6 {
    float m0;
};
extern C_587110_6 data_16afadc;
void C_587110::f_587110() {
    V4 q0_3;
    C_587110_1* x0_1;
    C_587110_2* x0_2;
    C_587110_3* x0_3;
    C_587110_4* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_587110_5 fr0;
    x0_1 = m1580;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1550 = nullptr;
    m155c = 0;
    m1560 = 0;
    x0_2 = m15a0;
    x0_2->v21(0);
    x0_3 = m15b0;
    x0_3->v21(0);
    x0_4 = m1590;
    x0_4->v21(0);
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
    q0_3 = vSet(*(V4*)&m1620, 1, data_16afadc.m0);
    m1520 = 0x1200003d638e39ul;
    *(V4*)&m1620 = q0_3;
}
}

namespace at_587280 {
struct C_587280_1;
struct C_587280;
struct C_587280_1 {
    void sub_0585c00(unsigned);
};
struct C_587280 {
    void f_587280();
    char _0[0x1060];
    C_587280_1 m1060;
    char _1061[0x4c3];
    short m1524;
    short m1526;
};
void C_587280::f_587280() {
    unsigned x8_1 = (unsigned)m1524;
    unsigned x9_1 = (unsigned)m1526;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1524 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m1060.sub_0585c00(4);
}
}

namespace at_5872c0 {
struct C_5872c0;
struct C_5872c0_1;
struct C_5872c0_2;
struct C_5872c0_3;
struct C_5872c0 {
    void f_5872c0();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x4f0];
    unsigned long m1520;
    char _1528[0x58];
    C_5872c0_1* m1580;
    char _1588[0x98];
    Wide m1620;
};
struct C_5872c0_1 {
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
struct C_5872c0_2 {
    void* m0;
    Owner* m8;
};
struct C_5872c0_3 {
    float m0;
};
extern C_5872c0_3 data_16aff08;
void C_5872c0::f_5872c0() {
    V4 q0_3;
    C_5872c0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_5872c0_2 fr0;
    x0_1 = m1580;
    fr0.m0 = m1020;
    x8_2 = m1028;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
    q0_3 = vSet(*(V4*)&m1620, 1, data_16aff08.m0);
    m1520 = 0x200003f000000ul;
    *(V4*)&m1620 = q0_3;
}
}

namespace at_5873e0 {
struct C_5873e0_1;
struct C_5873e0;
struct C_5873e0_1 {
    void sub_0585c00(unsigned);
};
struct C_5873e0 {
    void f_5873e0();
    char _0[0x1060];
    C_5873e0_1 m1060;
    char _1061[0x4c3];
    short m1524;
    short m1526;
};
void C_5873e0::f_5873e0() {
    unsigned x8_1 = (unsigned)m1524;
    unsigned x9_1 = (unsigned)m1526;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1524 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m1060.sub_0585c00(5);
}
}

namespace at_587420 {
struct C_587420;
struct C_587420_1;
struct C_587420_2;
struct C_587420 {
    void f_587420();
    char _0[0x1520];
    unsigned long m1520;
    char _1528[0x88];
    C_587420_1* m15b0;
    char _15b8[0x68];
    Wide m1620;
};
struct C_587420_1 {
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
struct C_587420_2 {
    float m0;
};
extern C_587420_2 data_16afa1c;
void C_587420::f_587420() {
    C_587420_1* x0_1 = m15b0;
    x0_1->v21(1);
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
    V4 q0_2 = vSet(*(V4*)&m1620, 1, data_16afa1c.m0);
    m1520 = 0x200003f000000ul;
    *(V4*)&m1620 = q0_2;
}
}

namespace at_587490 {
struct C_587490_1;
struct C_587490;
struct C_587490_1 {
    void sub_0585c00(unsigned);
};
struct C_587490 {
    void f_587490();
    char _0[0x1060];
    C_587490_1 m1060;
    char _1061[0x4c3];
    short m1524;
    short m1526;
};
void C_587490::f_587490() {
    unsigned x8_1 = (unsigned)m1524;
    unsigned x9_1 = (unsigned)m1526;
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        m1524 = x8_1;
    }
    if ((int)(short)x8_1 < (int)x9_1) {
        return;
    }
    m1060.sub_0585c00(6);
}
}

namespace at_587670 {
struct C_587670_1;
struct C_587670;
struct C_587670_1 {
    void sub_0585c00(unsigned);
};
struct C_587670 {
    void sub_0588300(float);
    void f_587670();
    char _0[0x1060];
    C_587670_1 m1060;
    char _1061[0x4c3];
    short m1524;
    short m1526;
    unsigned long m1528;
};
void C_587670::f_587670() {
    unsigned x9_1 = (unsigned)m1524;
    unsigned x8_1 = (unsigned)m1526;
    if ((int)x9_1 < (int)x8_1) {
        m1524 = x9_1 + 1;
    }
    sub_0588300(1.0f / (float)(int)x8_1);
    if ((int)m1524 < (int)m1526) {
        return;
    }
    m1528 = 0x1e00003d088889ul;
    m1060.sub_0585c00(2);
}
}

namespace at_587a20 {
struct C_587a20;
struct C_587a20_1;
struct C_587a20 {
    void f_587a20();
    char _0[0x1590];
    C_587a20_1* m1590;
};
struct C_587a20_1 {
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
void C_587a20::f_587a20() {
    m1590->v21(0);
}
}

namespace at_587b80 {
struct C_587b80_0;
struct C_587b80_1;
struct C_587b80_2;
struct C_587b80_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_587b80_1* m20;
    char _28[0x8];
};
struct C_587b80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_587b80_2 {
    void* m0;
    Owner* m8;
};
extern char data_1b9b2e0;
void f_587b80(void* x0, C_587b80_2* x1) {
    C_587b80_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1b9b2e0;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_587b80_1*)&fr0;
    fr0.sub_0120150(x0);
    C_587b80_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_587d60 {
struct C_587d60;
struct C_587d60_1;
struct C_587d60_2;
struct C_587d60 {
    unsigned f_587d60();
    C_587d60_2* m0;
    Owner* m8;
};
struct C_587d60_1 {
    void sub_0581950() noexcept;
};
struct C_587d60_2 {
    void sub_0587dd0();
};
unsigned C_587d60::f_587d60() {
    Owner* x0_1;
    C_587d60_1* x0_2;
    C_587d60_2* x0_3;
    C_587d60_1* x19_1;
    unsigned x20_2;
    auto cw_ = [&]() INLINE {
        x19_1->sub_0581950();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto L587d98;
    }
n1:;
    x0_2 = (C_587d60_1*)x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L587d9c;
    }
n2:;
    x0_3 = m0;
    if (!x0_3) {
        goto L587d9c;
    }
n3:;
    cw.on = true;
    x0_3->sub_0587dd0();
    cw.on = false;
    x20_2 = 0;
    goto L587da0;
L587d98:;
    x19_1 = nullptr;
L587d9c:;
    x20_2 = 1;
L587da0:;
    x19_1->sub_0581950();
    return x20_2;
}
}

namespace at_587dd0 {
struct C_587dd0;
struct C_587dd0_1;
struct C_587dd0_5;
struct C_587dd0_2;
struct C_587dd0_3;
struct C_587dd0_4;
struct C_587dd0 {
    void sub_089b7e0(void*);
    void f_587dd0();
    char _0[0x15c0];
    C_587dd0_2* m15c0;
};
struct C_587dd0_1 {
    void* m0;
    void* m8;
};
struct C_587dd0_5 {
};
struct C_587dd0_2 {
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
    char _8[0x178];
    C_587dd0_5 m180;
    char _181[0xf];
    void* m190;
};
struct C_587dd0_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_587dd0_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_089a300();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_587dd0_3 data_1cab410;
extern C_587dd0_4 data_1cab430;
void C_587dd0::f_587dd0() {
    C_587dd0_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab430.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab430) != 0) {
        data_1cab410.m0 = nullptr;
        data_1cab410.m18 = nullptr;
        data_1cab410.m8 = nullptr;
        data_1cab410.m10 = nullptr;
        sub_00001c0((void*)sub_089a300, &data_1cab410, &data_1b50000);
        __cxa_guard_release(&data_1cab430);
    }
    C_587dd0_2* x8_4 = m15c0;
    void* x9_1 = &x8_4->m180;
    void* x8_5 = x8_4->m190;
    fr0.m0 = x9_1;
    fr0.m8 = x8_5;
    sub_089b7e0(&fr0);
    m15c0->v24();
}
}

namespace at_588000 {
struct C_588000_1;
struct C_588000;
struct C_588000_1 {
    void sub_0585c00(unsigned);
};
struct C_588000 {
    void f_588000(unsigned p1, unsigned p2);
    char _0[0x1060];
    C_588000_1 m1060;
};
void C_588000::f_588000(unsigned p1, unsigned p2) {
    if ((p1 & 255) == 11) {
        m1060.sub_0585c00(8);
        return;
    }
    m1060.sub_0585c00(p2);
}
}

namespace at_589090 {
struct C_589090_0 {
    void* m0;
    Owner* m8;
};
void sub_0581950(void*);
void sub_0589160(void*, void*, unsigned);
LOCAL void f_589090(C_589090_0* x0, void* x1, unsigned p2) {
    Owner* x19_1;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        sub_0589160(x22_2, x1, p2 & 1);
    }
    sub_0581950(x19_1);
}
}

namespace at_5896e0 {
struct C_5896e0;
struct C_5896e0_1;
struct C_5896e0_4;
struct C_5896e0_2;
struct C_5896e0_5;
struct C_5896e0_3;
struct C_5896e0 {
    void sub_0589770(void*);
    void f_5896e0(void* x1, void* x2, C_5896e0_2* x3);
};
struct C_5896e0_1 {
    C_5896e0_3* m0;
    char _8[0x140];
    void* m148;
};
struct C_5896e0_4 {
};
struct C_5896e0_2 {
    char _0[0x10];
    C_5896e0_4 m10;
};
struct C_5896e0_5 {
};
struct C_5896e0_3 {
    char _0[0x100];
    C_5896e0_5 m100;
};
void sub_0225c20(unsigned, void*, void*, void*);
extern C_5896e0_3 data_1b9b328;
void C_5896e0::f_5896e0(void* x1, void* x2, C_5896e0_2* x3) {
    C_5896e0_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_5896e0_1*)::operator new(496);
    cw.on = true;
    sub_0225c20((unsigned)(unsigned long)x0_2, x1, x2, &x3->m10);
    cw.on = false;
    x0_2->m0 = &data_1b9b328;
    x0_2->m148 = &data_1b9b328.m100;
    sub_0589770(x0_2);
}
}

namespace at_58c650 {
struct C_58c650;
struct C_58c650_2;
struct C_58c650_1;
struct C_58c650 {
    void f_58c650();
    C_58c650_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_58c650_2 {
};
struct C_58c650_1 {
    char _0[0x48];
    C_58c650_2 m48;
};
extern C_58c650_1 data_1b9bb28;
void C_58c650::f_58c650() {
    m40 = nullptr;
    m0 = &data_1b9bb28;
    m8 = &data_1b9bb28.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_58fa30 {
struct C_58fa30_4;
struct C_58fa30;
struct C_58fa30_1;
struct C_58fa30_2;
struct C_58fa30_3;
struct C_58fa30_4 {
    void sub_0591180(unsigned);
};
struct C_58fa30 {
    void f_58fa30();
    char _0[0xff0];
    C_58fa30_4 mff0;
    char _ff1[0x2b7];
    C_58fa30_1* m12a8;
};
struct C_58fa30_1 {
    unsigned sub_05923d0(void*);
};
struct C_58fa30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_58fa30_3 {
    void* m0;
    C_58fa30* m8;
    char _10[0x10];
    C_58fa30_2* m20;
    char _28[0x8];
};
extern char data_1b9bd18;
void C_58fa30::f_58fa30() {
    C_58fa30_1* x0_1;
    unsigned x0_2;
    C_58fa30_2* x0_3p;
    C_58fa30_3 fr0;
    x0_1 = m12a8;
    fr0.m0 = &data_1b9bd18;
    fr0.m20 = (C_58fa30_2*)&fr0;
    fr0.m8 = this;
    {
    auto c6_ = [&]() INLINE {
        C_58fa30_2* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_2 = x0_1->sub_05923d0(&fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    if (!(x0_2 >> 0 & 1)) {
        mff0.sub_0591180(1);
    }
}
}

}
// family 0x0585950 _ZN3per9at_5859508C_5859508f_585950Ev
// family 0x0585ae0 _ZN3per9at_585ae08C_585ae08f_585ae0Ev
// family 0x0585b00 _ZN3per9at_585b008C_585b008f_585b00Ev
// family 0x0585b20 _ZN3per9at_585b208C_585b208f_585b20Ev
// family 0x0585b90 _ZN3per9at_585b908C_585b908f_585b90EPvS2_
// family 0x0586180 _ZN3per9at_5861808C_5861808f_586180Ev
// family 0x0586b60 _ZN3per9at_586b608C_586b608f_586b60Ev
// family 0x0586cb0 _ZN3per9at_586cb08C_586cb08f_586cb0Ev
// family 0x0586f20 _ZN3per9at_586f208C_586f208f_586f20Ev
// family 0x0586fa0 _ZN3per9at_586fa08C_586fa08f_586fa0Ev
// family 0x05870f0 _ZN3per9at_5870f08C_5870f08f_5870f0Ev
// family 0x0587110 _ZN3per9at_5871108C_5871108f_587110Ev
// family 0x0587280 _ZN3per9at_5872808C_5872808f_587280Ev
// family 0x05872c0 _ZN3per9at_5872c08C_5872c08f_5872c0Ev
// family 0x05873e0 _ZN3per9at_5873e08C_5873e08f_5873e0Ev
// family 0x0587420 _ZN3per9at_5874208C_5874208f_587420Ev
// family 0x0587490 _ZN3per9at_5874908C_5874908f_587490Ev
// family 0x0587670 _ZN3per9at_5876708C_5876708f_587670Ev
// family 0x0587a20 _ZN3per9at_587a208C_587a208f_587a20Ev
// family 0x0587b80 _ZN3per9at_587b808f_587b80EPvPNS0_10C_587b80_2E
// family 0x0587d60 _ZN3per9at_587d608C_587d608f_587d60Ev
// family 0x0587dd0 _ZN3per9at_587dd08C_587dd08f_587dd0Ev
// family 0x0588000 _ZN3per9at_5880008C_5880008f_588000Ejj
// family 0x0589090 _ZN3per9at_5890908f_589090EPNS0_10C_589090_0EPvj
// family 0x05896e0 _ZN3per9at_5896e08C_5896e08f_5896e0EPvS2_PNS0_10C_5896e0_2E
// family 0x058c650 _ZN3per9at_58c6508C_58c6508f_58c650Ev
// family 0x058fa30 _ZN3per9at_58fa308C_58fa308f_58fa30Ev
