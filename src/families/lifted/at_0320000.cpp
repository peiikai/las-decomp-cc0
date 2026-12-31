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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_320b20 {
struct C_320b20_0;
struct C_320b20_1;
struct C_320b20_2;
struct C_320b20_0 {
    void sub_0319a80(void*);
    C_320b20_1* m0;
    C_320b20_2* m8;
};
struct C_320b20_1 {
    char _0[0x14a1];
    unsigned char m14a1;
};
struct C_320b20_2 {
    void sub_0313e80();
};
void f_320b20(void* x0) {
    C_320b20_0 fr0;
    fr0.sub_0319a80(x0);
    C_320b20_1* x8_1 = fr0.m0;
    C_320b20_2* x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x19_1))) {
        fr0.m0->m14a1 = 2;
    }
    fr0.m8->sub_0313e80();
}
}

namespace at_325950 {
struct C_325950 {
    void sub_0328520(unsigned, float);
    void f_325950();
};
void C_325950::f_325950() {
    sub_0328520(11, 0.0f);
}
}

namespace at_325970 {
struct C_325970 {
    void sub_0328520(unsigned, float);
    unsigned sub_032a950();
    void f_325970();
    char _0[0x14a4];
    float m14a4;
    unsigned m14a8;
};
void C_325970::f_325970() {
    if (!(sub_032a950() >> 0 & 1)) {
        sub_0328520(11, 0.20000000298023224f);
    }
    m14a4 = 0.016666668f;
    m14a8 = 3932160;
}
}

namespace at_3259c0 {
struct C_3259c0_0 {
    char _0[0x14a0];
    unsigned char m14a0;
    unsigned char m14a1;
    char _14a2[0x6];
    short m14a8;
    short m14aa;
};
unsigned sub_0329b00(void*);
void f_3259c0(C_3259c0_0* x0) {
    unsigned x8_1 = (unsigned)x0->m14a8;
    if ((int)x8_1 >= (int)x0->m14aa) {
        unsigned x9_2 = x0->m14a0;
        if (x9_2 <= 12) {
            x0->m14a1 = x9_2;
            x0->m14a0 = 13;
        } else {
            x0->m14a1 = sub_0329b00(x0);
        }
    } else {
        x0->m14a8 = x8_1 + 1;
    }
}
}

namespace at_325a30 {
struct C_325a30 {
    void f_325a30(unsigned p1);
    char _0[0x16f8];
    unsigned char m16f8;
};
void C_325a30::f_325a30(unsigned p1) {
    if ((p1 & 255) != 3) {
        m16f8 = 0;
    }
}
}

namespace at_325a50 {
struct C_325a50;
struct C_325a50_1;
struct C_325a50_2;
struct C_325a50_3;
struct C_325a50 {
    void sub_0328520(unsigned, float);
    void sub_03294a0(unsigned long, unsigned);
    void f_325a50();
    char _0[0x80];
    C_325a50_3* m80;
    char _88[0xfc0];
    C_325a50_2* m1048;
    char _1050[0x460];
    short m14b0;
    short m14b2;
    char _14b4[0xc];
    unsigned char m14c0;
    char _14c1[0x237];
    unsigned char m16f8;
};
struct C_325a50_1 {
    char _0[0x10];
    V4 m10;
};
struct C_325a50_2 {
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
struct C_325a50_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_325a50_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_325a50_1 data_1cc6e10;
void C_325a50::f_325a50() {
    C_325a50_1* x8_10;
    sub_0328520(((int)m14b0 < (int)m14b2 ? 0 : 6), 0.20000000298023224f);
    if ((int)m14b0 >= (int)m14b2 || m14c0 != 0) {
        C_325a50_2* x0_1 = m1048;
        x0_1->v21(1);
    }
    C_325a50_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_10 = &x20_1->mb0;
    } else {
        x8_10 = &data_1cc6e10;
    }
    V4 q0_13 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_10->m10);
    sub_03294a0((unsigned long)((unsigned)(long)(atan2f(vGet(q0_13, 0), vGet(q0_13, 2)) * 2147483648.0f / 3.1415927410125732f) + 536870912) & 0xc0000000, 25);
    m16f8 = m16f8 + 1;
}
}

namespace at_325c90 {
struct C_325c90;
struct C_325c90_1;
struct C_325c90 {
    unsigned sub_0328810();
    void f_325c90();
    char _0[0x1048];
    C_325c90_1* m1048;
    char _1050[0x450];
    unsigned char m14a0;
};
struct C_325c90_1 {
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
void C_325c90::f_325c90() {
    if (!(sub_0328810() >> 0 & 1)) {
        m14a0 = 3;
    }
    m1048->v21(0);
}
}

namespace at_325cd0 {
struct C_325cd0;
struct C_325cd0_1;
struct C_325cd0_2;
struct C_325cd0_3;
struct C_325cd0 {
    void sub_0328520(unsigned, float);
    void sub_03294a0(unsigned long, unsigned);
    void f_325cd0();
    char _0[0x80];
    C_325cd0_3* m80;
    char _88[0xfc0];
    C_325cd0_2* m1048;
    char _1050[0x460];
    short m14b0;
    short m14b2;
    char _14b4[0xc];
    unsigned char m14c0;
};
struct C_325cd0_1 {
    char _0[0x10];
    V4 m10;
};
struct C_325cd0_2 {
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
struct C_325cd0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_325cd0_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_325cd0_1 data_1cc6e10;
void C_325cd0::f_325cd0() {
    C_325cd0_1* x8_10;
    sub_0328520(((int)m14b0 >= (int)m14b2 ? 9 : 1), 0.20000000298023224f);
    if ((int)m14b0 >= (int)m14b2 || m14c0 != 0) {
        C_325cd0_2* x0_1 = m1048;
        x0_1->v21(1);
    }
    C_325cd0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_10 = &x20_1->mb0;
    } else {
        x8_10 = &data_1cc6e10;
    }
    V4 q0_13 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_10->m10);
    sub_03294a0((unsigned long)((unsigned)(long)(atan2f(vGet(q0_13, 0), vGet(q0_13, 2)) * 2147483648.0f / 3.1415927410125732f) + 1610612736) & 0xc0000000, 23);
}
}

namespace at_325f00 {
struct C_325f00;
struct C_325f00_1;
struct C_325f00 {
    unsigned sub_0328810();
    void f_325f00();
    char _0[0x1048];
    C_325f00_1* m1048;
    char _1050[0x450];
    unsigned char m14a0;
};
struct C_325f00_1 {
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
void C_325f00::f_325f00() {
    if (!(sub_0328810() >> 0 & 1)) {
        m14a0 = 4;
    }
    m1048->v21(0);
}
}

namespace at_325f40 {
struct C_325f40;
struct C_325f40_1;
struct C_325f40_2;
struct C_325f40_3;
struct C_325f40 {
    void sub_0328520(unsigned, float);
    void sub_03294a0(unsigned long, unsigned);
    void f_325f40();
    char _0[0x80];
    C_325f40_3* m80;
    char _88[0xfc0];
    C_325f40_2* m1048;
    char _1050[0x460];
    short m14b0;
    short m14b2;
    char _14b4[0xc];
    unsigned char m14c0;
};
struct C_325f40_1 {
    char _0[0x10];
    V4 m10;
};
struct C_325f40_2 {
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
struct C_325f40_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_325f40_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_325f40_1 data_1cc6e10;
void C_325f40::f_325f40() {
    C_325f40_1* x8_10;
    sub_0328520(((int)m14b0 < (int)m14b2 ? 2 : 10), 0.20000000298023224f);
    if ((int)m14b0 >= (int)m14b2 || m14c0 != 0) {
        C_325f40_2* x0_1 = m1048;
        x0_1->v21(1);
    }
    C_325f40_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_10 = &x20_1->mb0;
    } else {
        x8_10 = &data_1cc6e10;
    }
    V4 q0_13 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_10->m10);
    sub_03294a0((unsigned long)((unsigned)(long)(atan2f(vGet(q0_13, 0), vGet(q0_13, 2)) * 2147483648.0f / 3.1415927410125732f) + 0xe0000000) & 0xc0000000, 23);
}
}

namespace at_326170 {
struct C_326170;
struct C_326170_1;
struct C_326170 {
    unsigned sub_0328810();
    void f_326170();
    char _0[0x1048];
    C_326170_1* m1048;
    char _1050[0x450];
    unsigned char m14a0;
};
struct C_326170_1 {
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
void C_326170::f_326170() {
    if (!(sub_0328810() >> 0 & 1)) {
        m14a0 = 5;
    }
    m1048->v21(0);
}
}

namespace at_326db0 {
struct C_326db0;
struct C_326db0_1;
struct C_326db0_2;
struct C_326db0 {
    void sub_0318b00();
    void f_326db0();
    char _0[0x1058];
    C_326db0_2* m1058;
    char _1060[0x478];
    C_326db0_1* m14d8;
    char _14e0[0x202];
    unsigned char m16e2;
    char _16e3[0xd];
    float m16f0;
    unsigned short m16f4;
};
struct C_326db0_1 {
    char _0[0xca];
    unsigned short mca;
};
struct C_326db0_2 {
    void sub_0328770(unsigned);
};
void C_326db0::f_326db0() {
    m1058->sub_0328770(0);
    sub_0318b00();
    m16e2 = 1;
    m16f0 = 0.033333335f;
    m16f4 = 7680;
    C_326db0_1* x8_5 = m14d8;
    x8_5->mca = x8_5->mca | 2;
}
}

namespace at_327e50 {
struct C_327e50;
struct C_327e50_1;
struct C_327e50 {
    void f_327e50();
    char _0[0x14b8];
    void* m14b8;
    char _14c0[0x1];
    unsigned char m14c1;
    char _14c2[0x25e];
    C_327e50_1* m1720;
    Owner* m1728;
};
struct C_327e50_1 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
void C_327e50::f_327e50() {
    C_327e50_1* x8_1 = m1720;
    Owner* x20_1 = m1728;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        m1720->sub_0fac040();
    }
    m1720 = nullptr;
    Owner* x20_2 = m1728;
    m1728 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m14c1 = 0;
    m14b8 = nullptr;
}
}

namespace at_327f50 {
struct C_327f50 {
    void sub_0328520(unsigned, float);
    void f_327f50();
    char _0[0x14c0];
    unsigned char m14c0;
};
void C_327f50::f_327f50() {
    sub_0328520(7, 0.20000000298023224f);
    m14c0 = 0;
}
}

namespace at_327f90 {
struct C_327f90;
struct C_327f90_1;
struct C_327f90 {
    void f_327f90() noexcept;
    char _0[0x1058];
    C_327f90_1* m1058;
    char _1060[0x441];
    unsigned char m14a1;
};
struct C_327f90_1 {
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
void C_327f90::f_327f90() noexcept {
    if (m1058->v23(0) >> 0 & 1) {
        m14a1 = 2;
    }
}
}

namespace at_327fe0 {
struct C_327fe0;
struct C_327fe0_1;
struct C_327fe0_2;
struct C_327fe0 {
    void f_327fe0();
    char _0[0x1550];
    C_327fe0_1* m1550;
    char _1558[0x8];
    void* m1560;
    Owner* m1568;
};
struct C_327fe0_1 {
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
struct C_327fe0_2 {
    void* m0;
    Owner* m8;
};
void C_327fe0::f_327fe0() {
    C_327fe0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_327fe0_2 fr0;
    x0_1 = m1550;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1550->v24(0.0f);
}
}

namespace at_3281f0 {
struct C_3281f0;
struct C_3281f0_1;
struct C_3281f0 {
    void f_3281f0();
    char _0[0x1148];
    C_3281f0_1* m1148;
    char _1150[0x35c];
    float m14ac;
    unsigned m14b0;
    char _14b4[0xc];
    unsigned char m14c0;
};
struct C_3281f0_1 {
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
void C_3281f0::f_3281f0() {
    m1148->v21(1);
    m14ac = 0.0020833334f;
    m14b0 = 31457280;
    m14c0 = 1;
}
}

namespace at_328240 {
struct C_328240 {
    void sub_0328520(unsigned, float);
    void f_328240();
};
void C_328240::f_328240() {
    sub_0328520(4, 0.0f);
}
}

namespace at_328250 {
struct C_328250;
struct C_328250_1;
struct C_328250 {
    void sub_03282a0() noexcept;
    void f_328250() noexcept;
    char _0[0x1058];
    C_328250_1* m1058;
};
struct C_328250_1 {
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
void C_328250::f_328250() noexcept {
    if (m1058->v23(0) >> 0 & 1) {
        sub_03282a0();
        return;
    }
}
}

namespace at_328680 {
struct C_328680;
struct C_328680_1;
struct C_328680_2;
struct C_328680_3;
struct C_328680_4;
struct C_328680 {
    void f_328680(void* x1);
    C_328680_4* m0;
};
struct C_328680_1 {
    void sub_0319a80(void*);
    C_328680_2* m0;
    C_328680_3* m8;
};
struct C_328680_2 {
    char _0[0x117d];
    unsigned char m117d;
    char _117e[0x323];
    unsigned char m14a1;
};
struct C_328680_3 {
    void sub_0313e80();
};
struct C_328680_4 {
    unsigned char m0;
};
void C_328680::f_328680(void* x1) {
    C_328680_1 fr0;
    fr0.sub_0319a80(x1);
    C_328680_2* x8_1 = fr0.m0;
    C_328680_3* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_328680_2* x8_4 = fr0.m0;
        if (x8_4->m117d <= 10 && x8_4->m14a1 - 11 >= 2u) {
            m0->m0 = 1;
        }
    }
    fr0.m8->sub_0313e80();
}
}

namespace at_328810 {
struct C_328810 {
    unsigned long f_328810();
    char _0[0x15c0];
    void* m15c0;
    void* m15c8;
    void* m15d0;
    void* m15d8;
    void* m15e0;
    void* m15e8;
    void* m15f0;
    void* m15f8;
    void* m1600;
    void* m1608;
    void* m1610;
    void* m1618;
    char _1620[0x10];
    unsigned char m1630;
    unsigned char m1631;
    char _1632[0x3e];
    void* m1670;
    void* m1678;
    void* m1680;
    void* m1688;
    void* m1690;
    void* m1698;
    void* m16a0;
    void* m16a8;
    void* m16b0;
    void* m16b8;
    void* m16c0;
    void* m16c8;
    char _16d0[0x10];
    unsigned char m16e0;
    unsigned char m16e1;
};
unsigned long C_328810::f_328810() {
    unsigned x8_2 = m1630;
    if (x8_2 != 0) {
        if (x8_2 == 4) {
            m15c8 = m15f8;
            m15c0 = m15f0;
            m15e8 = m1618;
            m15e0 = m1610;
            m15d8 = m1608;
            m15d0 = m1600;
            m1630 = 0;
            x8_2 = 0;
            m1631 = 0;
        } else {
            m1631 = x8_2;
            x8_2 = 3;
            m1630 = x8_2;
        }
    }
    unsigned x9_4 = m16e0;
    if (x9_4 != 0) {
        if (x9_4 == 4) {
            m1678 = m16a8;
            m1670 = m16a0;
            m1698 = m16c8;
            m1690 = m16c0;
            m1688 = m16b8;
            m1680 = m16b0;
            m16e0 = 0;
            x9_4 = 0;
            m16e1 = 0;
        } else {
            m16e1 = x9_4;
            x9_4 = 3;
            m16e0 = x9_4;
        }
    }
    return (unsigned long)((x9_4 | x8_2) == 0);
}
}

namespace at_328900 {
struct C_328900_7;
struct C_328900;
struct C_328900_1;
struct C_328900_2;
struct C_328900_3;
struct C_328900_4;
struct C_328900_5;
struct C_328900_6;
struct C_328900_7 {
};
struct C_328900 {
    unsigned sub_0328eb0() noexcept;
    void f_328900() noexcept;
    char _0[0x80];
    C_328900_3* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0x60];
    C_328900_4* m1058;
    char _1060[0x441];
    unsigned char m14a1;
    char _14a2[0xee];
    V4 m1590;
    C_328900_7 m15a0;
};
struct C_328900_1 {
    V4 m0;
};
struct C_328900_2 {
    V4 m0;
};
struct C_328900_3 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*);
    char _0[0xb0];
    C_328900_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_328900_4 {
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
struct C_328900_5 {
    char _0[0x8];
};
struct C_328900_6 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_328900_1 data_1cc6e10;
extern C_328900_6 data_1cc6e88;
void C_328900::f_328900() noexcept {
    C_328900_1* x8_2;
    C_328900_2 fr0;
    C_328900_5 frh;
    unsigned x0_1 = sub_0328eb0();
    C_328900_3* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_2 = &x21_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(m1590, x8_2->m0);
    float s1_2 = data_1cc6e88.m0;
    fr0.m0 = q0_2;
    put<26, unsigned long, float, float>(&frh, mff0, (unsigned long)&fr0, 0.0f, s1_2);
    C_328900_3* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb73c0(&m15a0);
    }
    C_328900_4* x0_4 = m1058;
    if (!((x0_1 | ~x0_4->v23(0)) >> 0 & 1)) {
        m14a1 = 2;
    }
}
}

namespace at_328eb0 {
struct C_328eb0_1;
struct C_328eb0_2;
struct C_328eb0;
struct C_328eb0_1 {
    void sub_0328f10();
};
struct C_328eb0_2 {
    void sub_0328f10();
};
struct C_328eb0 {
    unsigned long f_328eb0();
    char _0[0x1590];
    C_328eb0_1 m1590;
    char _1591[0x9f];
    unsigned char m1630;
    char _1631[0xf];
    C_328eb0_2 m1640;
    char _1641[0x9f];
    unsigned char m16e0;
};
unsigned long C_328eb0::f_328eb0() {
    m1590.sub_0328f10();
    m1640.sub_0328f10();
    return (unsigned long)((m1630 | 4) != 4 | (m16e0 | 4) != 4);
}
}

namespace at_32a880 {
struct C_32a880 {
    unsigned long f_32a880(unsigned p1, unsigned p2, unsigned p3);
    char _0[0x117d];
    unsigned char m117d;
    char _117e[0x322];
    unsigned char m14a0;
    unsigned char m14a1;
    char _14a2[0xd6];
    unsigned m1578;
    unsigned m157c;
    unsigned m1580;
};
unsigned long C_32a880::f_32a880(unsigned p1, unsigned p2, unsigned p3) {
    if (m117d != 2 || m14a1 != 13 || m14a0 != 13) {
        if (m1578 == p1) {
            if (m157c == p2) {
                return (unsigned long)(m1580 != p3);
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}

namespace at_32a950 {
struct C_32a950;
struct C_32a950_1;
struct C_32a950 {
    bool f_32a950() noexcept;
    char _0[0x1058];
    C_32a950_1* m1058;
    char _1060[0xb8];
    void* m1118;
};
struct C_32a950_1 {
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
    virtual bool v19(void*);
};
bool C_32a950::f_32a950() noexcept {
    bool x0_2;
    void* x1_1 = m1118;
    if (x1_1) {
        x0_2 = m1058->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_32b9f0 {
struct C_32b9f0_0 {
    void* m0;
    Owner* m8;
};
void sub_0313e80(void*);
void sub_032bab0(void*, void*);
LOCAL void f_32b9f0(C_32b9f0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        sub_032bab0(x21_2, x1);
    }
    sub_0313e80(x19_1);
}
}

}
// family 0x0320b20 _ZN3per9at_320b208f_320b20EPv
// family 0x0325950 _ZN3per9at_3259508C_3259508f_325950Ev
// family 0x0325970 _ZN3per9at_3259708C_3259708f_325970Ev
// family 0x03259c0 _ZN3per9at_3259c08f_3259c0EPNS0_10C_3259c0_0E
// family 0x0325a30 _ZN3per9at_325a308C_325a308f_325a30Ej
// family 0x0325a50 _ZN3per9at_325a508C_325a508f_325a50Ev
// family 0x0325c90 _ZN3per9at_325c908C_325c908f_325c90Ev
// family 0x0325cd0 _ZN3per9at_325cd08C_325cd08f_325cd0Ev
// family 0x0325f00 _ZN3per9at_325f008C_325f008f_325f00Ev
// family 0x0325f40 _ZN3per9at_325f408C_325f408f_325f40Ev
// family 0x0326170 _ZN3per9at_3261708C_3261708f_326170Ev
// family 0x0326db0 _ZN3per9at_326db08C_326db08f_326db0Ev
// family 0x0327e50 _ZN3per9at_327e508C_327e508f_327e50Ev
// family 0x0327f50 _ZN3per9at_327f508C_327f508f_327f50Ev
// family 0x0327f90 _ZN3per9at_327f908C_327f908f_327f90Ev
// family 0x0327fe0 _ZN3per9at_327fe08C_327fe08f_327fe0Ev
// family 0x03281f0 _ZN3per9at_3281f08C_3281f08f_3281f0Ev
// family 0x0328240 _ZN3per9at_3282408C_3282408f_328240Ev
// family 0x0328250 _ZN3per9at_3282508C_3282508f_328250Ev
// family 0x0328680 _ZN3per9at_3286808C_3286808f_328680EPv
// family 0x0328810 _ZN3per9at_3288108C_3288108f_328810Ev
// family 0x0328900 _ZN3per9at_3289008C_3289008f_328900Ev
// family 0x0328eb0 _ZN3per9at_328eb08C_328eb08f_328eb0Ev
// family 0x032a880 _ZN3per9at_32a8808C_32a8808f_32a880Ejjj
// family 0x032a950 _ZN3per9at_32a9508C_32a9508f_32a950Ev
// family 0x032b9f0 _ZN3per9at_32b9f08f_32b9f0EPNS0_10C_32b9f0_0EPv
