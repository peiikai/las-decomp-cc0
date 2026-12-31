// build: lto ../actor/angles.cpp ../actor/held.cpp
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
#include "actor/angle_calls.h"
#include "actor/length.h"
#include "actor/random.h"
#include "actor/held.h"
#include "actor/place_of.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_247e80 {
struct C_247e80;
struct C_247e80_1;
struct C_247e80_2;
struct C_247e80_3;
struct C_247e80_4;
struct C_247e80_5;
struct C_247e80_6;
struct C_247e80 {
    unsigned f_247e80() noexcept;
    char _0[0x14b0];
    C_247e80_5* m14b0;
    char _14b8[0x50];
    C_247e80_3* m1508;
};
struct C_247e80_1 {
    char _0[0x4];
    float m4;
};
struct C_247e80_2 {
    char _0[0x80];
    C_247e80_6* m80;
};
struct C_247e80_3 {
    virtual void v0();
    virtual void v1();
    virtual C_247e80_4* v2();
};
struct C_247e80_4 {
    char _0[0x4];
    float m4;
};
struct C_247e80_5 {
    char _0[0x278];
    C_247e80_2* m278;
    Owner* m280;
};
struct C_247e80_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_247e80_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_247e80_1 data_1cc6e10;
__attribute__((used)) unsigned C_247e80::f_247e80() noexcept {
    Owner* x0_4;
    C_247e80_1* x20_3;
    C_247e80_2* x8_3;
    C_247e80_3* x0_1 = m1508;
    C_247e80_4* x0_2 = x0_1->v2();
    C_247e80_5* x20_1 = m14b0;
    float s8_1 = x0_2->m4;
    Owner* x0_3 = x20_1->m280;
    if (x0_3) {
        x0_4 = x0_3->lock();
    } else {
        x0_4 = nullptr;
    }
    if (!x0_4) {
        x8_3 = nullptr;
    } else {
        x8_3 = x20_1->m278;
    }
    if (!x8_3) {
        x20_3 = (C_247e80_1*)(&nn::util::Vector3f::ConstantZero);
    } else {
        C_247e80_6* x20_5 = x8_3->m80;
        x20_3 = (decltype(x20_3))&placeOf(x20_5);
    }
    if (x0_4) {
        x0_4->__release_shared();
    }
    return s8_1 > x20_3->m4;
}
}

namespace at_25b750 {
struct C_25b750;
struct C_25b750_2;
struct C_25b750_1;
struct C_25b750_3;
struct C_25b750_4;
struct C_25b750_5;
struct C_25b750_6;
struct C_25b750 {
    void f_25b750(C_25b750_4* x1, C_25b750_5* x2, float s0) noexcept;
    char _0[0x80];
    C_25b750_1* m80;
    char _88[0x1124];
    unsigned char m11ac;
};
struct C_25b750_2 {
    V4 m0;
};
struct C_25b750_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25b750_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25b750_3 {
    V4 m0;
};
struct C_25b750_4 {
    V4 m0;
};
struct C_25b750_5 {
    C_25b750_6* m0;
};
struct C_25b750_6 {
    void sub_0d57e60(void*) noexcept;
};
extern C_25b750_2 data_1cc6e10;
__attribute__((used)) void C_25b750::f_25b750(C_25b750_4* x1, C_25b750_5* x2, float s0) noexcept {
    V4 q1_2;
    C_25b750_1* x22_1;
    C_25b750_2* x8_2;
    C_25b750_3 fr0;
    x22_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x22_1);
    q1_2 = vOne(0.0f);
    fr0.m0 = vMix(vMul(vUnit(vMix(vSub(x8_2->m0, x1->m0), q1_2, 0, 4, 2, 3)), vDup(vOne((m11ac == 0 ? s0 : -s0)), 0)), q1_2, 0, 4, 2, 3);
    x2->m0->sub_0d57e60(&fr0);
}
}

namespace at_25c930 {
struct C_25c930;
struct C_25c930_2;
struct C_25c930_1;
struct C_25c930_3;
struct C_25c930_4;
struct C_25c930_5;
struct C_25c930_6;
struct C_25c930 {
    void f_25c930(C_25c930_4* x1, C_25c930_5* x2, float s0, V4 q1) noexcept;
    char _0[0x80];
    C_25c930_1* m80;
    char _88[0x1124];
    unsigned char m11ac;
};
struct C_25c930_2 {
    V4 m0;
};
struct C_25c930_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25c930_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25c930_3 {
    V4 m0;
};
struct C_25c930_4 {
    V4 m0;
};
struct C_25c930_5 {
    C_25c930_6* m0;
};
struct C_25c930_6 {
    void sub_0a908a0(void*) noexcept;
};
extern C_25c930_2 data_1cc6e10;
__attribute__((used)) void C_25c930::f_25c930(C_25c930_4* x1, C_25c930_5* x2, float s0, V4 q1) noexcept {
    C_25c930_1* x22_1;
    C_25c930_2* x8_2;
    C_25c930_3 fr10;
    x22_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x22_1);
    fr10.m0 = vMix(vMul(vUnit(vMix(vSub(x8_2->m0, x1->m0), vOne(0.0f), 0, 4, 2, 3)), vDup(vOne((m11ac == 0 ? s0 : -s0)), 0)), q1, 0, 4, 2, 3);
    x2->m0->sub_0a908a0(&fr10);
}
}

namespace at_25d300 {
struct C_25d300;
struct C_25d300_2;
struct C_25d300_1;
struct C_25d300_3;
struct C_25d300_4;
struct C_25d300_5;
struct C_25d300 {
    void f_25d300(C_25d300_4* x1, C_25d300_5* x2, float s0, V4 q1) noexcept;
    char _0[0x80];
    C_25d300_1* m80;
    char _88[0x1124];
    unsigned char m11ac;
};
struct C_25d300_2 {
    V4 m0;
};
struct C_25d300_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_25d300_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_25d300_3 {
    char _0[0x180];
    V4 m180;
};
struct C_25d300_4 {
    V4 m0;
};
struct C_25d300_5 {
    C_25d300_3* m0;
};
extern C_25d300_2 data_1cc6e10;
__attribute__((used)) void C_25d300::f_25d300(C_25d300_4* x1, C_25d300_5* x2, float s0, V4 q1) noexcept {
    V4 q0_7;
    C_25d300_1* x22_1;
    C_25d300_2* x8_2;
    C_25d300_3* x8_5;
    x22_1 = m80;
    x8_2 = (decltype(x8_2))&placeOf(x22_1);
    x8_5 = x2->m0;
    q0_7 = vMix(vMul(vUnit(vMix(vSub(x8_2->m0, x1->m0), vOne(0.0f), 0, 4, 2, 3)), vDup(vOne((m11ac == 0 ? s0 : -s0)), 0)), q1, 0, 4, 2, 3);
    x8_5->m180 = vAdd(x8_5->m180, q0_7);
}
}

namespace at_29e4c0 {
struct C_29e4c0;
struct C_29e4c0_1;
struct C_29e4c0_2;
struct C_29e4c0_3;
struct C_29e4c0_4;
struct C_29e4c0 {
    void sub_001de40() noexcept;
    void f_29e4c0() noexcept;
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2c16];
    C_29e4c0_1* m2cb8;
    C_29e4c0_2* m2cc0;
};
struct C_29e4c0_1 {
    void sub_02a3f70();
};
struct C_29e4c0_2 {
    void sub_0295590() noexcept;
};
struct C_29e4c0_3 {
    char _0[0x4b8];
    C_29e4c0_4* m4b8;
    Owner* m4c0;
};
struct C_29e4c0_4 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
__attribute__((used)) void C_29e4c0::f_29e4c0() noexcept {
    C_29e4c0_1* x0_1;
    C_29e4c0_2* x0_2;
    C_29e4c0_3* x20_1;
    Owner* x20_2;
    C_29e4c0_4* x21_2;
    bool x22_1;
    x20_1 = (C_29e4c0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    HeldPlayer held = heldPlayer(x20_1);
    x21_2 = (C_29e4c0_4*)held.mObject;
    x20_2 = (Owner*)held.mOwner;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        x21_2->m1b8c = x21_2->m1b8c & 0xff7fffff;
    }
    if (ma0 != 109) {
        x0_1 = m2cb8;
        if (x0_1) {
            auto cw_ = [&]() INLINE {
                if (x20_2) {
                    x20_2->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->sub_02a3f70();
            cw.on = false;
            m2cb8 = nullptr;
            x0_2 = m2cc0;
            m2cc0 = nullptr;
            x0_2->sub_0295590();
        }
    }
    sub_001de40();
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_2b2b60 {
struct C_2b2b60;
struct C_2b2b60_1;
struct C_2b2b60_2;
struct C_2b2b60 {
    void sub_02b2fa0(unsigned);
    void sub_02b3030(unsigned);
    void f_2b2b60(bool p1, V4 q0);
    char _0[0x80];
    C_2b2b60_2* m80;
    char _88[0x18];
    unsigned short ma0;
    char _a2[0x13ea];
    unsigned m148c;
    char _1490[0x16f0];
    unsigned char m2b80;
};
struct C_2b2b60_1 {
    V4 m0;
};
struct C_2b2b60_2 {
    void sub_0fb73c0(void*);
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
__attribute__((used)) void C_2b2b60::f_2b2b60(bool p1, V4 q0) {
    C_2b2b60_1 fr10;
    V4 q2_2 = (p1 ? vNeg(q0) : q0);
    if (vGet(q2_2, 1) <= 0.5f) {
        float s8_1 = vGet(q2_2, 2);
        unsigned long x8_4 = (long)(atan2f(vGet(q2_2, 0), s8_1) * 2147483648.0f / 3.1415927410125732f);
        unsigned t4 = m148c + 0x80000001;
        unsigned t5 = (unsigned)x8_4;
        unsigned x8_5 = t4 - t5;
        if (((int)(t4 - t5) < 0 ? -x8_5 : x8_5) <= 715827903) {
            unsigned long x9_7 = (long)(atan2f(vGet(q2_2, 0), s8_1) * 2147483648.0f / 3.1415927410125732f);
            unsigned x8_14 = ((randomNext() & 1) != 0 ? 0xffffffff20000000ul : 0xe0000000) + (unsigned)x9_7;
            m148c = x8_14;
            fr10.m0 = vFromAngles(0.0f, (float)x8_14 * 1.462918119976564e-09f, 0.0f);
            C_2b2b60_2* x0_1 = m80;
            if (x0_1) {
                x0_1->sub_0fb73c0(&fr10);
            }
            if (ma0 != 109) {
                sub_02b2fa0(m2b80);
            }
            sub_02b3030(randomNext() & 1);
        }
    }
}
}

namespace at_2d8700 {
struct C_2d8700;
struct C_2d8700_1;
struct C_2d8700_2;
struct C_2d8700 {
    void f_2d8700();
    char _0[0x80];
    void* m80;
    char _88[0x1e0];
    float m268;
    char _26c[0x16bc];
    float m1928;
};
struct C_2d8700_1 {
    char _0[0x8];
    float m8;
};
struct C_2d8700_2 {
    float m0;
};
extern C_2d8700_2 data_1cc6e88;
__attribute__((used)) void C_2d8700::f_2d8700() {
    float t2 = m268 + 0.75f;
    if (!(((C_2d8700_1*)&placeOf(m80))->m8 <= t2)) {
        m1928 = data_1cc6e88.m0 + m1928;
    } else {
        m1928 = 0;
    }
}
}

}
// family 0x0247e80 _ZN3per9at_247e808C_247e808f_247e80Ev
// family 0x025b750 _ZN3per9at_25b7508C_25b7508f_25b750EPNS0_10C_25b750_4EPNS0_10C_25b750_5Ef
// family 0x025c930 _ZN3per9at_25c9308C_25c9308f_25c930EPNS0_10C_25c930_4EPNS0_10C_25c930_5EfDv4_f
// family 0x025d300 _ZN3per9at_25d3008C_25d3008f_25d300EPNS0_10C_25d300_4EPNS0_10C_25d300_5EfDv4_f
// family 0x029e4c0 _ZN3per9at_29e4c08C_29e4c08f_29e4c0Ev
// family 0x02b2b60 _ZN3per9at_2b2b608C_2b2b608f_2b2b60EbDv4_f
// family 0x02d8700 _ZN3per9at_2d87008C_2d87008f_2d8700Ev
