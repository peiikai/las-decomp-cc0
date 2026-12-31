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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}

namespace per {
namespace at_610280 {
struct C_610280_3;
struct C_610280;
struct C_610280_1;
struct C_610280_2;
struct C_610280_3 {
};
struct C_610280 {
    void f_610280() noexcept;
    char _0[0x1008];
    C_610280_3 m1008;
    char _1009[0x9f];
    void* m10a8;
    Owner* m10b0;
    void* m10b8;
    Owner* m10c0;
};
struct C_610280_1 {
    void sub_01769b0(void*, void*, void*);
    void sub_01771b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_610280_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c6167;
extern char data_16d1fb9;
void C_610280::f_610280() noexcept {
    C_610280_1 fr10;
    C_610280_2 fr0;
    fr0.m0 = &data_16d1fb9;
    fr0.m8 = 20;
    fr10.sub_01769b0(this, &fr0, &m1008);
    void* x20_1 = &m10a8;
    void* x8_5 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x21_1 = m10b0;
    m10a8 = x8_5;
    m10b0 = x9_2;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr10.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr0.m0 = &data_16c6167;
    fr0.m8 = 19;
    fr10.sub_01771b0(this, &fr0, x20_1);
    void* x8_9 = fr10.m0;
    Owner* x9_3 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_2 = m10c0;
    m10b8 = x8_9;
    m10c0 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_611b90 {
struct C_611b90_8;
struct C_611b90;
struct C_611b90_1;
struct C_611b90_2;
struct C_611b90_3;
struct C_611b90_4;
struct C_611b90_5;
struct C_611b90_6;
struct C_611b90_7;
struct C_611b90_8 {
};
struct C_611b90 {
    void f_611b90();
    char _0[0x1018];
    void* m1018;
    Owner* m1020;
    char _1028[0x10];
    void* m1038;
    Owner* m1040;
    void* m1048;
    Owner* m1050;
    void* m1058;
    Owner* m1060;
    void* m1068;
    Owner* m1070;
    char _1078[0x578];
    C_611b90_8 m15f0;
    char _15f1[0x1fb];
    unsigned m17ec;
    float m17f0;
    unsigned m17f4;
    float m17f8;
    unsigned m17fc;
    unsigned m1800;
};
struct C_611b90_1 {
    void* m0;
    Owner* m8;
};
struct C_611b90_2 {
    void* m0;
    Owner* m8;
};
struct C_611b90_3 {
    void* m0;
    Owner* m8;
};
struct C_611b90_4 {
    void* m0;
    Owner* m8;
};
struct C_611b90_5 {
    void* m0;
    Owner* m8;
};
struct C_611b90_6 {
    void* m0;
    Owner* m8;
};
struct C_611b90_7 {
    void sub_07c3910(void*, void*, void*, void*, void*, void*);
};
void C_611b90::f_611b90() {
    C_611b90_1 fr50;
    C_611b90_2 fr40;
    C_611b90_3 fr30;
    C_611b90_4 fr20;
    C_611b90_5 fr10;
    C_611b90_6 fr0;
    C_611b90_7* ad0 = (C_611b90_7*)&m15f0;
    fr50.m0 = m1018;
    Owner* x8_2 = m1020;
    fr50.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    fr30.m0 = m1068;
    Owner* x9_4 = m1070;
    fr30.m8 = x9_4;
    if (x9_4) {
        x9_4->__add_shared();
    }
    fr20.m0 = m1048;
    Owner* x9_7 = m1050;
    fr20.m8 = x9_7;
    if (x9_7) {
        x9_7->__add_shared();
    }
    fr10.m0 = m1058;
    Owner* x8_6 = m1060;
    fr10.m8 = x8_6;
    if (x8_6) {
        x8_6->__add_shared();
    }
    void* x8_801 = m1038;
    Owner* x20_1 = m1040;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
        ad0->sub_07c3910(&fr50, &fr40, &fr30, &fr20, &fr10, &fr0);
        x20_1->__release_shared();
    } else {
        ad0->sub_07c3910(&fr50, &fr40, &fr30, &fr20, &fr10, &fr0);
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = fr20.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr30.m8;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = fr40.m8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = fr50.m8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    m17ec = 0;
    m17f0 = 0.2f;
    m17f4 = 0;
    m17f8 = 0.1f;
    m17fc = 0;
    m1800 = 0;
}
}

namespace at_612df0 {
struct C_612df0_0;
struct C_612df0_1;
struct C_612df0_0 {
    char _0[0x1580];
    unsigned char m1580;
};
struct C_612df0_1 {
    C_612df0_0* m0;
    Owner* m8;
};
void sub_060bec0(void*);
LOCAL void f_612df0(C_612df0_1* x0, unsigned p1) {
    Owner* x19_1;
    C_612df0_0* x21_2;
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
        x21_2->m1580 = ((p1 & 255) == 5 ? 6 : p1);
    }
    sub_060bec0(x19_1);
}
}

namespace at_612ed0 {
struct C_612ed0 {
    void sub_0613b70(unsigned, float);
    void f_612ed0();
    char _0[0x1584];
    float m1584;
    unsigned m1588;
};
void C_612ed0::f_612ed0() {
    sub_0613b70(6, 0.20000000298023224f);
    m1584 = 0.016666668f;
    m1588 = 3932160;
}
}

namespace at_612f10 {
struct C_612f10;
struct C_612f10_1;
struct C_612f10_2;
struct C_612f10 {
    void f_612f10();
    char _0[0xff8];
    void* mff8;
    char _1000[0x580];
    unsigned char m1580;
    char _1581[0x7];
    short m1588;
    short m158a;
};
struct C_612f10_1 {
    char _0[0x8];
};
struct C_612f10_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_612f10_2 data_1cc6e88;
void C_612f10::f_612f10() {
    C_612f10_1 frh;
    put<26, unsigned long, float, float>(&frh, mff8, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    unsigned x8_4 = (unsigned)m1588;
    if ((int)x8_4 >= (int)m158a) {
        m1580 = 2;
    } else {
        m1588 = x8_4 + 1;
    }
}
}

namespace at_612f80 {
struct C_612f80 {
    unsigned sub_060efc0(unsigned, unsigned);
    unsigned sub_0613b30(unsigned);
    void sub_0613b70(unsigned, float);
    void f_612f80();
    char _0[0x15d4];
    float m15d4;
    float m15d8;
    unsigned m15dc;
    unsigned m15e0;
    char _15e4[0x254];
    unsigned short m1838;
    char _183a[0x6];
    unsigned long m1840;
    unsigned short m1848;
    char _184a[0x2];
    unsigned char m184c;
};
void C_612f80::f_612f80() {
    if (!(sub_0613b30(7) >> 0 & 1)) {
        sub_0613b70(7, 0.20000000298023224f);
    }
    unsigned x2_1 = m15dc;
    unsigned x0_4 = sub_060efc0(m1838, x2_1);
    m15dc = x0_4;
    m15e0 = x0_4;
    m15d4 = 0.05f;
    m15d8 = 0.78f;
    m1840 = 0xbf80000000000000ul;
    m1848 = 65280;
    m184c = 0;
}
}

namespace at_613010 {
struct C_613010_6;
struct C_613010_5;
struct C_613010;
struct C_613010_1;
struct C_613010_2;
struct C_613010_3;
struct C_613010_4;
struct C_613010_6 {
    void sub_07c5b80(void*);
};
struct C_613010_5 {
};
struct C_613010 {
    bool sub_0613da0(void*);
    void f_613010();
    char _0[0x80];
    C_613010_2* m80;
    char _88[0xf70];
    void* mff8;
    char _1000[0x580];
    unsigned char m1580;
    char _1581[0x1f];
    C_613010_5 m15a0;
    char _15a1[0xf];
    C_613010_6 m15b0;
    char _15b1[0x2b];
    unsigned m15dc;
    char _15e0[0x258];
    unsigned short m1838;
    char _183a[0x13];
    unsigned char m184d;
};
struct C_613010_1 {
    void* m0;
    void* m8;
};
struct C_613010_2 {
    void sub_0fb73c0(void*);
};
struct C_613010_3 {
    char _0[0x8];
};
struct C_613010_4 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_613010_4 data_1cc6e88;
void C_613010::f_613010() {
    unsigned x8_13;
    C_613010_1 fr10;
    C_613010_3 fr8;
    m15b0.sub_07c5b80(&m15a0);
    void* x8_5 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    fr10.m0 = *(void**)&nn::util::Vector3f::ConstantZero;
    fr10.m8 = x8_5;
    bool x20_1 = sub_0613da0(&fr10);
    put<26, unsigned long, float, float>(&fr8, mff8, (unsigned long)&fr10, 0.0f, data_1cc6e88.m0);
    *(V4*)&fr10 = sub_07c58a0(m15dc);
    C_613010_2* x0_6 = m80;
    if (x0_6) {
        x0_6->sub_0fb73c0(&fr10);
    }
    if (x20_1) {
        if (m184d != 0) {
            m1838 = m1838 == 0;
            x8_13 = 1;
        } else {
            x8_13 = 4;
        }
        m1580 = x8_13;
    }
}
}

namespace at_613360 {
struct C_613360 {
    unsigned sub_060efc0(unsigned, unsigned);
    unsigned sub_0613b30(unsigned);
    void sub_0613b70(unsigned, float);
    void f_613360();
    char _0[0x15dc];
    unsigned m15dc;
    unsigned m15e0;
    unsigned m15e4;
    float m15e8;
    char _15ec[0x24c];
    unsigned short m1838;
};
void C_613360::f_613360() {
    if (!(sub_0613b30(7) >> 0 & 1)) {
        sub_0613b70(7, 0.20000000298023224f);
    }
    m15e4 = 35791392;
    m15e8 = 0.5f;
    unsigned x2_1 = m15dc;
    unsigned x1_3 = m1838 == 0;
    m1838 = x1_3;
    m15e0 = sub_060efc0(x1_3, x2_1);
}
}

namespace at_6133d0 {
struct C_6133d0_5;
struct C_6133d0_4;
struct C_6133d0;
struct C_6133d0_1;
struct C_6133d0_2;
struct C_6133d0_3;
struct C_6133d0_5 {
    unsigned sub_07c5b80(void*);
};
struct C_6133d0_4 {
};
struct C_6133d0 {
    void f_6133d0();
    char _0[0x80];
    C_6133d0_2* m80;
    char _88[0xf68];
    unsigned char mff0;
    char _ff1[0x7];
    void* mff8;
    char _1000[0x580];
    unsigned char m1580;
    char _1581[0x1f];
    C_6133d0_4 m15a0;
    char _15a1[0xf];
    C_6133d0_5 m15b0;
    char _15b1[0x2b];
    unsigned m15dc;
};
struct C_6133d0_1 {
    V4 m0;
};
struct C_6133d0_2 {
    void sub_0fb73c0(void*);
};
struct C_6133d0_3 {
    float m0;
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_6133d0_3 data_1cc6e88;
void C_6133d0::f_6133d0() {
    C_6133d0_1 fr0;
    if (m15b0.sub_07c5b80(&m15a0) >> 0 & 1) {
        m1580 = (mff0 == 1 ? 3 : 2);
    }
    put<26, unsigned long, float, float>(&fr0, mff8, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    fr0.m0 = sub_07c58a0(m15dc);
    C_6133d0_2* x0_5 = m80;
    if (x0_5) {
        x0_5->sub_0fb73c0(&fr0);
    }
}
}

namespace at_613470 {
struct C_613470 {
    void f_613470();
    char _0[0x15e4];
    unsigned m15e4;
    unsigned m15e8;
};
void C_613470::f_613470() {
    m15e4 = 0;
    m15e8 = 0;
}
}

namespace at_613710 {
struct C_613710_1;
struct C_613710;
struct C_613710_1 {
    void sub_07c4500(unsigned);
};
struct C_613710 {
    void sub_0613c30();
    void f_613710();
    char _0[0x1600];
    C_613710_1 m1600;
    char _1601[0x1cf];
    unsigned char m17d0;
    char _17d1[0x33];
    unsigned short m1804;
    char _1806[0x2];
    unsigned m1808;
    char _180c[0x8];
    unsigned char m1814;
    char _1815[0x3];
    unsigned m1818;
    char _181c[0x10];
    unsigned char m182c;
};
void C_613710::f_613710() {
    m182c = 0;
    m1808 = 0;
    m17d0 = 5;
    m1814 = 0;
    m1818 = 0;
    m1804 = 1;
    m1600.sub_07c4500(3);
    sub_0613c30();
}
}

namespace at_613930 {
struct C_613930;
struct C_613930_1;
struct C_613930_2;
struct C_613930_3;
struct C_613930 {
    void sub_0613b70(unsigned, float);
    void f_613930();
    char _0[0xff8];
    C_613930_3* mff8;
    char _1000[0xc8];
    C_613930_1* m10c8;
    char _10d0[0x8];
    C_613930_2* m10d8;
};
struct C_613930_1 {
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
struct C_613930_2 {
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
struct C_613930_3 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
void C_613930::f_613930() {
    sub_0613b70(0, 0.20000000298023224f);
    mff8->m1c4 = 1;
    mff8->v21(0);
    C_613930_1* x0_2 = m10c8;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_5 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { x0_2->v10(); }();
    }
    C_613930_2* x0_3 = m10d8;
    bool x8_7 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 & 0xfffffffe;
    if (x8_7 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
}
}

namespace at_613b30 {
struct C_613b30_0;
struct C_613b30_1;
struct C_613b30_0 {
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
struct C_613b30_1 {
    char _0[0x1018];
    C_613b30_0* m1018;
};
bool f_613b30(C_613b30_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 4136);
    if (x1_1) {
        C_613b30_0* x0_1 = x0->m1018;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_613c30 {
struct C_613c30;
struct C_613c30_1;
struct C_613c30_2;
struct C_613c30_3;
struct C_613c30_4;
struct C_613c30_5;
struct C_613c30 {
    void f_613c30();
    char _0[0xff8];
    void* mff8;
    C_613c30_3* m1000;
};
struct C_613c30_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_613c30_2 {
    void sub_0613ce0(void*);
    void* m0;
    C_613c30_3* m8;
};
struct C_613c30_3 {
    void sub_060cc10();
};
struct C_613c30_4 {
    unsigned char m0;
};
struct C_613c30_5 {
    unsigned m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_613c30_4 data_1cb08e8;
extern C_613c30_5 data_1cb08f0;
void C_613c30::f_613c30() {
    C_613c30_1 frh;
    C_613c30_2 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cb08e8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb08e8) != 0) {
        data_1cb08f0.m0 = 67639334;
        __cxa_guard_release(&data_1cb08e8);
    }
    void* x8_4 = mff8;
    C_613c30_3* x19_2 = m1000;
    fr0.m0 = x8_4;
    fr0.m8 = x19_2;
    if (x19_2) {
        ((Owner*)x19_2)->__add_shared();
    }
    frh.m0 = data_1cb08f0.m0;
    fr0.sub_0613ce0(&frh);
    x19_2->sub_060cc10();
}
}

namespace at_614320 {
struct C_614320;
struct C_614320_1;
struct C_614320_2;
struct C_614320_3;
struct C_614320_4;
struct C_614320_5;
struct C_614320_6;
struct C_614320 {
    void f_614320(C_614320_6* x1) noexcept;
    char _0[0x1590];
    C_614320_2* m1590;
};
struct C_614320_1 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_614320_2 {
    char _0[0x58];
    C_614320_1* m58;
    char _60[0x8];
    C_614320_3* m68;
};
struct C_614320_3 {
    char _0[0x30];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_614320_4 {
    void* m0;
    unsigned long m8;
};
struct C_614320_5 {
    void* m0;
    unsigned long m8;
};
struct C_614320_6 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern char data_16b6d64;
extern char data_16dc7b9;
void C_614320::f_614320(C_614320_6* x1) noexcept {
    C_614320_1* x0_1;
    C_614320_1* x0_2;
    C_614320_1* x0_3;
    void* x10_1;
    void* x11_1;
    void* x12_1;
    C_614320_2* x19_1;
    C_614320_2* x8_1;
    C_614320_3* x8_2;
    void* x9_3;
    C_614320_4 fr10;
    C_614320_5 fr0;
    x8_1 = m1590;
    if (x8_1->m58) {
        x8_2 = x8_1->m68;
        x10_1 = x1->m8;
        x8_2->m30 = x1->m0;
        x9_3 = x1->m20;
        x11_1 = x1->m28;
        x12_1 = x1->m10;
        x8_2->m48 = x1->m18;
        x8_2->m38 = x10_1;
        x8_2->m40 = x12_1;
        x8_2->m58 = x11_1;
        x8_2->m50 = x9_3;
        x19_1 = m1590;
        x0_1 = x19_1->m58;
        fr0.m0 = &data_16b6d64;
        fr0.m8 = 8;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            x0_2 = x19_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
            x0_3 = x19_1->m58;
            if (x0_3) {
                x0_3->sub_10d3850(&data_16dc7b9, &fr0);
            }
        }
    } else {
        fr0.m0 = &data_16b6d64;
        fr0.m8 = 8;
    }
}
}

namespace at_614540 {
struct C_614540_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_060bec0(void*);
void sub_0614600(void*);
LOCAL void f_614540(C_614540_0* x0) {
    Owner* x19_1;
    void* x20_2;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m8;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_0614600(x20_2);
    }
    sub_060bec0(x19_1);
}
}

namespace at_614600 {
struct C_614600_1;
struct C_614600_0;
struct C_614600_2;
struct C_614600_3;
struct C_614600_4;
struct C_614600_1 {
    V4 m0;
};
struct C_614600_0 {
    char _0[0xb0];
    C_614600_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_614600_2 {
    char _0[0x151];
    unsigned char m151;
    char _152[0x2];
    float m154;
};
struct C_614600_3 {
    V4 m0;
    Wide m10;
    Wide m20;
};
struct C_614600_4 {
    char _0[0x80];
    C_614600_0* m80;
    char _88[0xf68];
    unsigned char mff0;
    char _ff1[0xf7];
    C_614600_2* m10e8;
    char _10f0[0x1d];
    unsigned char m110d;
    char _110e[0x4ff];
    unsigned char m160d;
    char _160e[0x1f6];
    unsigned char m1804;
};
void sub_0614320(void*, void*) noexcept;
void sub_0fb63e0(void*);
extern C_614600_1 data_1cc6e10;
void f_614600(C_614600_4* x0) noexcept {
    V4 q0_1;
    C_614600_0* x20_1;
    C_614600_1* x8_10;
    C_614600_2* x8_11;
    C_614600_3 fr0;
    if (x0->mff0 == 1 && x0->m110d - 5 <= 1u && x0->m160d == 3 && x0->m1804 != 0) {
        x20_1 = x0->m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                sub_0fb63e0(x20_1);
            }
            x8_10 = &x20_1->mb0;
        } else {
            x8_10 = &data_1cc6e10;
        }
        q0_1 = x8_10->m0;
        x8_11 = x0->m10e8;
        if (x8_11->m151 != 0) {
            q0_1 = vSet(q0_1, 1, x8_11->m154);
        }
        fr0.m0 = q0_1;
        put16(fr0.m10, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
        put16(fr0.m20, *(Wide*)&nn::util::Vector3f::ConstantOne);
        sub_0614320(x0, &fr0);
    }
}
}

namespace at_6199d0 {
struct C_6199d0;
struct C_6199d0_2;
struct C_6199d0_1;
struct C_6199d0 {
    void f_6199d0();
    C_6199d0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_6199d0_2 {
};
struct C_6199d0_1 {
    char _0[0x48];
    C_6199d0_2 m48;
};
extern C_6199d0_1 data_1ba3458;
void C_6199d0::f_6199d0() {
    m40 = nullptr;
    m0 = &data_1ba3458;
    m8 = &data_1ba3458.m48;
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

namespace at_61e300 {
struct C_61e300;
struct C_61e300_1;
struct C_61e300_2;
struct C_61e300 {
    void sub_001de40();
    void f_61e300();
    char _0[0x1608];
    void* m1608;
    Owner* m1610;
    char _1618[0x58];
    C_61e300_1* m1670;
    C_61e300_2* m1678;
};
struct C_61e300_1 {
    void sub_0620d10();
};
struct C_61e300_2 {
    void sub_0619f60();
};
void sub_0619f60(void*);
LOCAL void C_61e300::f_61e300() {
    C_61e300_1* x0_1 = m1670;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0620d10(); }();
    }
    m1670 = nullptr;
    C_61e300_2* x0_2 = m1678;
    m1678 = nullptr;
    x0_2->sub_0619f60();
    sub_0619f60(nullptr);
    m1608 = nullptr;
    Owner* x0_4 = m1610;
    m1610 = nullptr;
    if (x0_4) {
        x0_4->__release_weak();
    }
    sub_001de40();
}
}

}
// family 0x0610280 _ZN3per9at_6102808C_6102808f_610280Ev
// family 0x0611b90 _ZN3per9at_611b908C_611b908f_611b90Ev
// family 0x0612df0 _ZN3per9at_612df08f_612df0EPNS0_10C_612df0_1Ej
// family 0x0612ed0 _ZN3per9at_612ed08C_612ed08f_612ed0Ev
// family 0x0612f10 _ZN3per9at_612f108C_612f108f_612f10Ev
// family 0x0612f80 _ZN3per9at_612f808C_612f808f_612f80Ev
// family 0x0613010 _ZN3per9at_6130108C_6130108f_613010Ev
// family 0x0613360 _ZN3per9at_6133608C_6133608f_613360Ev
// family 0x06133d0 _ZN3per9at_6133d08C_6133d08f_6133d0Ev
// family 0x0613470 _ZN3per9at_6134708C_6134708f_613470Ev
// family 0x0613710 _ZN3per9at_6137108C_6137108f_613710Ev
// family 0x0613930 _ZN3per9at_6139308C_6139308f_613930Ev
// family 0x0613b30 _ZN3per9at_613b308f_613b30EPNS0_10C_613b30_1Eh
// family 0x0613c30 _ZN3per9at_613c308C_613c308f_613c30Ev
// family 0x0614320 _ZN3per9at_6143208C_6143208f_614320EPNS0_10C_614320_6E
// family 0x0614540 _ZN3per9at_6145408f_614540EPNS0_10C_614540_0E
// family 0x0614600 _ZN3per9at_6146008f_614600EPNS0_10C_614600_4E
// family 0x06199d0 _ZN3per9at_6199d08C_6199d08f_6199d0Ev
// family 0x061e300 _ZN3per9at_61e3008C_61e3008f_61e300Ev
