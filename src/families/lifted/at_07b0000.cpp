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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_7b1f20 {
struct C_7b1f20 {
    void sub_001de40();
    void f_7b1f20();
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
};
void C_7b1f20::f_7b1f20() {
    Owner* x20_1 = m1018;
    m1010 = nullptr;
    m1018 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

namespace at_7b34e0 {
struct C_7b34e0;
struct C_7b34e0_1;
struct C_7b34e0_2;
struct C_7b34e0_3;
struct C_7b34e0_4;
struct C_7b34e0_5;
struct C_7b34e0_6;
struct C_7b34e0 {
    void f_7b34e0();
    char _0[0xff0];
    C_7b34e0_6* mff0;
    char _ff8[0x4ec];
    float m14e4;
    unsigned m14e8;
    char _14ec[0x4];
    C_7b34e0_3* m14f0;
    char _14f8[0x8];
    C_7b34e0_5* m1500;
};
struct C_7b34e0_1 {
    void* m0;
    unsigned long m8;
};
struct C_7b34e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_7b34e0_3 {
    char _0[0x58];
    C_7b34e0_4* m58;
};
struct C_7b34e0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_7b34e0_5 {
    char _0[0xca];
    unsigned short mca;
};
struct C_7b34e0_6 {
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
extern char data_16da7cd;
extern char data_16dc7b9;
void C_7b34e0::f_7b34e0() {
    C_7b34e0_1 fr10;
    C_7b34e0_2 fr0;
    C_7b34e0_3* x20_1 = m14f0;
    fr0.m0 = &data_16da7cd;
    fr0.m8 = 6;
    C_7b34e0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_7b34e0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    mff0->v21(1);
    mff0->m1c4 = 1;
    m14e4 = 0.008333334f;
    m14e8 = 7864320;
    C_7b34e0_5* x8_8 = m1500;
    x8_8->mca = x8_8->mca | 2;
}
}

namespace at_7b3770 {
struct C_7b3770;
struct C_7b3770_1;
struct C_7b3770_2;
struct C_7b3770_3;
struct C_7b3770_4;
struct C_7b3770 {
    void f_7b3770();
    char _0[0x14f0];
    C_7b3770_3* m14f0;
};
struct C_7b3770_1 {
    void* m0;
    unsigned long m8;
};
struct C_7b3770_2 {
    void* m0;
    unsigned long m8;
};
struct C_7b3770_3 {
    char _0[0x58];
    C_7b3770_4* m58;
};
struct C_7b3770_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16da7cd;
extern char data_16dc7b9;
void C_7b3770::f_7b3770() {
    C_7b3770_1 fr10;
    C_7b3770_2 fr0;
    C_7b3770_3* x8_1 = m14f0;
    fr0.m0 = &data_16da7cd;
    fr0.m8 = 6;
    C_7b3770_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_7b37d0 {
struct C_7b37d0;
struct C_7b37d0_1;
struct C_7b37d0_2;
struct C_7b37d0_3;
struct C_7b37d0_4;
struct C_7b37d0_5;
struct C_7b37d0_6;
struct C_7b37d0_7;
struct C_7b37d0_8;
struct C_7b37d0 {
    unsigned sub_07b5920();
    void f_7b37d0();
    char _0[0x1020];
    C_7b37d0_1* m1020;
    char _1028[0x38];
    void* m1060;
    C_7b37d0_5* m1068;
    char _1070[0x40];
    C_7b37d0_3* m10b0;
    char _10b8[0x8];
    C_7b37d0_4* m10c0;
    char _10c8[0x428];
    C_7b37d0_6* m14f0;
    char _14f8[0xa4];
    unsigned m159c;
    unsigned m15a0;
    unsigned m15a4;
    float m15a8;
    char _15ac[0x4];
    unsigned m15b0;
};
struct C_7b37d0_1 {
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
struct C_7b37d0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    bool sub_10d5400(void*, void*);
};
struct C_7b37d0_3 {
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
struct C_7b37d0_4 {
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
struct C_7b37d0_5 {
    void sub_0173170() noexcept;
};
struct C_7b37d0_6 {
    char _0[0x58];
    C_7b37d0_2* m58;
};
struct C_7b37d0_7 {
    void* m0;
    C_7b37d0_5* m8;
};
struct C_7b37d0_8 {
    void* m0;
    unsigned long m8;
};
void sub_0173170(void*) noexcept;
extern char data_16dc7b9;
extern char data_16eba8e;
void C_7b37d0::f_7b37d0() {
    unsigned t1;
    C_7b37d0_1* x0_1;
    unsigned x0_3;
    C_7b37d0_2* x0_4;
    C_7b37d0_2* x0_6;
    C_7b37d0_2* x0_7;
    C_7b37d0_3* x0_8;
    C_7b37d0_4* x0_9;
    C_7b37d0_5* x20_1;
    C_7b37d0_6* x21_1;
    void* x8_1;
    C_7b37d0_5* x8_2;
    unsigned x8_7;
    unsigned x8_9;
    C_7b37d0_7 fr10;
    C_7b37d0_8 fr0;
    x8_1 = m1060;
    if (x8_1) {
        x0_1 = m1020;
        fr10.m0 = x8_1;
        x8_2 = m1068;
        fr10.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            sub_0173170(fr10.m8);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->v17(&fr10, 0.20000000298023224f, 0.0f);
        cw.on = false;
        x20_1 = fr10.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    x0_3 = sub_07b5920();
    t1 = m159c;
    x8_7 = t1 - x0_3;
    x8_9 = ((int)(t1 - x0_3) < 0 ? -x8_7 : x8_7) / m15b0;
    m15a4 = (x8_9 < 2147483647 ? x8_9 : 2147483647);
    m15a8 = 0.5f;
    x21_1 = m14f0;
    m15a0 = x0_3;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    x0_4 = x21_1->m58;
    if (x0_4 && !x0_4->sub_10d5400(&data_16dc7b9, &fr0)) {
        x0_6 = x21_1->m58;
        if (x0_6) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = (C_7b37d0_5*)5;
            x0_6->sub_10d4ee0(&fr10, &fr0);
            x0_7 = x21_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = (C_7b37d0_5*)5;
            x0_7->sub_10d4410(&fr10, &fr0);
        }
    }
    x0_8 = m10b0;
    x0_8->v21(1);
    x0_9 = m10c0;
    x0_9->v21(1);
}
}

namespace at_7b3a40 {
struct C_7b3a40;
struct C_7b3a40_1;
struct C_7b3a40_2;
struct C_7b3a40_3;
struct C_7b3a40_4;
struct C_7b3a40 {
    void f_7b3a40(unsigned p1);
    char _0[0x14f0];
    C_7b3a40_3* m14f0;
    char _14f8[0xac];
    unsigned m15a4;
    unsigned m15a8;
};
struct C_7b3a40_1 {
    void* m0;
    unsigned long m8;
};
struct C_7b3a40_2 {
    void* m0;
    unsigned long m8;
};
struct C_7b3a40_3 {
    char _0[0x58];
    C_7b3a40_4* m58;
};
struct C_7b3a40_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16eba8e;
void C_7b3a40::f_7b3a40(unsigned p1) {
    m15a4 = 0;
    m15a8 = 0;
    unsigned x8_2 = p1 & 255;
    if (x8_2 == 3 || x8_2 == 5) {
        return;
    }
    C_7b3a40_3* x8_3 = m14f0;
    C_7b3a40_1 fr10;
    C_7b3a40_2 fr0;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    C_7b3a40_4* x0_1 = x8_3->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_7b3dc0 {
struct C_7b3dc0;
struct C_7b3dc0_1;
struct C_7b3dc0_2;
struct C_7b3dc0_3;
struct C_7b3dc0_4;
struct C_7b3dc0 {
    void f_7b3dc0(unsigned char p1);
    char _0[0x14f0];
    C_7b3dc0_3* m14f0;
    char _14f8[0xac];
    unsigned m15a4;
    unsigned m15a8;
};
struct C_7b3dc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_7b3dc0_2 {
    void* m0;
    unsigned long m8;
};
struct C_7b3dc0_3 {
    char _0[0x58];
    C_7b3dc0_4* m58;
};
struct C_7b3dc0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16eba8e;
void C_7b3dc0::f_7b3dc0(unsigned char p1) {
    m15a4 = 0;
    m15a8 = 0;
    if (p1 == 4) {
        return;
    }
    C_7b3dc0_3* x8_2 = m14f0;
    C_7b3dc0_1 fr10;
    C_7b3dc0_2 fr0;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    C_7b3dc0_4* x0_1 = x8_2->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_7b3e30 {
struct C_7b3e30_0;
struct C_7b3e30_1;
struct C_7b3e30_2;
struct C_7b3e30_3;
struct C_7b3e30_4;
struct C_7b3e30_0 {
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
struct C_7b3e30_1 {
    char _0[0x58];
    void* m58;
};
struct C_7b3e30_2 {
    void* m0;
    Owner* m8;
};
struct C_7b3e30_3 {
    void* m0;
    unsigned long m8;
};
struct C_7b3e30_4 {
    char _0[0x1020];
    C_7b3e30_0* m1020;
    char _1028[0x8];
    void* m1030;
    Owner* m1038;
    char _1040[0x4a4];
    float m14e4;
    unsigned m14e8;
    char _14ec[0x4];
    C_7b3e30_1* m14f0;
};
void sub_0173170(void*) noexcept;
void sub_10d4410(void*, void*, void*) noexcept;
void sub_10d4ee0(void*, void*, void*) noexcept;
unsigned sub_10d5400(void*, void*, void*) noexcept;
extern char data_16dc7b9;
extern char data_16eba8e;
void f_7b3e30(C_7b3e30_4* x0) noexcept {
    C_7b3e30_0* x0_1;
    void* x0_2;
    void* x0_4;
    void* x0_5;
    Owner* x20_1;
    C_7b3e30_1* x20_2;
    void* x8_1;
    Owner* x8_2;
    C_7b3e30_2 fr10;
    C_7b3e30_3 fr0;
    x8_1 = x0->m1030;
    auto cw_ = [&]() INLINE {
        sub_0173170(fr10.m8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        x0_1 = x0->m1020;
        fr10.m0 = x8_1;
        x8_2 = x0->m1038;
        fr10.m8 = x8_2;
        if (x8_2) {
            x8_2->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr10, 0.20000000298023224f, 0.0f);
        cw.on = false;
        x20_1 = fr10.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    x0->m14e4 = 0.008333334f;
    x0->m14e8 = 7864320;
    x20_2 = x0->m14f0;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    x0_2 = x20_2->m58;
    if (x0_2 && !(sub_10d5400(x0_2, &data_16dc7b9, &fr0) >> 0 & 1)) {
        x0_4 = x20_2->m58;
        if (x0_4) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = (Owner*)5;
            sub_10d4ee0(x0_4, &fr10, &fr0);
            x0_5 = x20_2->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = (Owner*)5;
            sub_10d4410(x0_5, &fr10, &fr0);
        }
    }
}
}

namespace at_7b3f80 {
struct C_7b3f80;
struct C_7b3f80_1;
struct C_7b3f80_2;
struct C_7b3f80_3;
struct C_7b3f80_4;
struct C_7b3f80 {
    void f_7b3f80();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x4e8];
    unsigned char m14e0;
    char _14e1[0x7];
    short m14e8;
    short m14ea;
    char _14ec[0x14];
    C_7b3f80_1* m1500;
};
struct C_7b3f80_1 {
    unsigned sub_00ef180(V4);
    char _0[0x160];
    C_7b3f80_2* m160;
};
struct C_7b3f80_2 {
    char _0[0x4];
    float m4;
    float m8;
};
struct C_7b3f80_3 {
    char _0[0x8];
};
struct C_7b3f80_4 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_7b3f80_4 data_1cc6e88;
void C_7b3f80::f_7b3f80() {
    C_7b3f80_1* x0_2;
    C_7b3f80_2* x8_4;
    unsigned x8_5;
    C_7b3f80_3 frh;
    put<26, unsigned long, float, float>(&frh, mff0, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, data_1cc6e88.m0);
    x0_2 = m1500;
    x8_4 = x0_2->m160;
    if ((x0_2->sub_00ef180(vOne(x8_4->m4 + x8_4->m8)) & 255) == 0) {
        goto L7b3fe4;
    }
n1:;
    x8_5 = (unsigned)m14e8;
    if ((int)x8_5 < (int)m14ea) {
        goto L7b3ffc;
    }
L7b3fe4:;
    m14e0 = 5;
L7b3ff0:;
    return;
L7b3ffc:;
    m14e8 = x8_5 + 1;
    goto L7b3ff0;
}
}

namespace at_7b4010 {
struct C_7b4010;
struct C_7b4010_1;
struct C_7b4010_2;
struct C_7b4010_3;
struct C_7b4010_4;
struct C_7b4010 {
    void f_7b4010(unsigned p1);
    char _0[0x14f0];
    C_7b4010_3* m14f0;
};
struct C_7b4010_1 {
    void* m0;
    unsigned long m8;
};
struct C_7b4010_2 {
    void* m0;
    unsigned long m8;
};
struct C_7b4010_3 {
    char _0[0x58];
    C_7b4010_4* m58;
};
struct C_7b4010_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16eba8e;
void C_7b4010::f_7b4010(unsigned p1) {
    if ((p1 & 255) == 5) {
        return;
    }
    C_7b4010_3* x8_2 = m14f0;
    C_7b4010_1 fr10;
    C_7b4010_2 fr0;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    C_7b4010_4* x0_1 = x8_2->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_7b4080 {
struct C_7b4080;
struct C_7b4080_1;
struct C_7b4080_2;
struct C_7b4080_3;
struct C_7b4080_4;
struct C_7b4080_5;
struct C_7b4080_6;
struct C_7b4080_7;
struct C_7b4080_8;
struct C_7b4080 {
    void f_7b4080();
    char _0[0x1020];
    C_7b4080_1* m1020;
    char _1028[0x18];
    void* m1040;
    C_7b4080_5* m1048;
    char _1050[0x60];
    C_7b4080_3* m10b0;
    char _10b8[0x8];
    C_7b4080_4* m10c0;
    char _10c8[0x428];
    C_7b4080_6* m14f0;
};
struct C_7b4080_1 {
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
struct C_7b4080_2 {
    void sub_10d4ee0(void*, void*);
};
struct C_7b4080_3 {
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
struct C_7b4080_4 {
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
struct C_7b4080_5 {
    void sub_0173170() noexcept;
};
struct C_7b4080_6 {
    char _0[0x58];
    C_7b4080_2* m58;
};
struct C_7b4080_7 {
    void* m0;
    C_7b4080_5* m8;
};
struct C_7b4080_8 {
    void* m0;
    unsigned long m8;
};
void sub_0173170(void*) noexcept;
extern char data_16dc7b9;
extern char data_16eba8e;
void C_7b4080::f_7b4080() {
    C_7b4080_1* x0_1;
    C_7b4080_2* x0_2;
    C_7b4080_3* x0_3;
    C_7b4080_4* x0_4;
    C_7b4080_5* x20_1;
    void* x8_1;
    C_7b4080_5* x8_2;
    C_7b4080_6* x8_6;
    C_7b4080_7 fr10;
    C_7b4080_8 fr0;
    x8_1 = m1040;
    if (x8_1) {
        x0_1 = m1020;
        fr10.m0 = x8_1;
        x8_2 = m1048;
        fr10.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            sub_0173170(fr10.m8);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->v17(&fr10, 0.20000000298023224f, 0.0f);
        cw.on = false;
        x20_1 = fr10.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    x8_6 = m14f0;
    fr0.m0 = &data_16eba8e;
    fr0.m8 = 9;
    x0_2 = x8_6->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = (C_7b4080_5*)5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
    }
    x0_3 = m10b0;
    x0_3->v21(0);
    x0_4 = m10c0;
    x0_4->v21(0);
}
}

namespace at_7b50c0 {
struct C_7b50c0;
struct C_7b50c0_1;
struct C_7b50c0_2;
struct C_7b50c0_3;
struct C_7b50c0_4;
struct C_7b50c0 {
    void f_7b50c0();
    char _0[0x1500];
    C_7b50c0_2* m1500;
    char _1508[0x58];
    void* m1560;
    void* m1568;
};
struct C_7b50c0_1 {
    char _0[0x3e0];
    C_7b50c0_4* m3e0;
};
struct C_7b50c0_2 {
    char _0[0x278];
    C_7b50c0_1* m278;
    Owner* m280;
};
struct C_7b50c0_3 {
    void* m0;
    void* m8;
};
struct C_7b50c0_4 {
    C_7b50c0_3* sub_0fd3c10();
};
void C_7b50c0::f_7b50c0() {
    Owner* x0_2;
    C_7b50c0_1* x22_1;
    C_7b50c0_2* x21_1 = m1500;
    Owner* x0_1 = x21_1->m280;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x22_1 = nullptr;
    } else {
        x22_1 = x21_1->m278;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_2))) {
        C_7b50c0_3* x0_4 = x22_1->m3e0->sub_0fd3c10();
        void* x9_3 = x0_4->m8;
        m1560 = x0_4->m0;
        m1568 = x9_3;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_7b5310 {
struct C_7b5310;
struct C_7b5310_1;
struct C_7b5310 {
    void f_7b5310();
    C_7b5310_1* m0;
    Owner* m8;
};
struct C_7b5310_1 {
    char _0[0x159c];
    unsigned m159c;
    unsigned m15a0;
};
void C_7b5310::f_7b5310() {
    Owner* x0_2;
    C_7b5310_1* x21_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m0;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
        x21_1->m15a0 = x21_1->m159c;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_7b5620 {
struct C_7b5620;
struct C_7b5620_1;
struct C_7b5620_2;
struct C_7b5620_3;
struct C_7b5620 {
    void sub_07b50c0() noexcept;
    void f_7b5620() noexcept;
    char _0[0x80];
    C_7b5620_3* m80;
    char _88[0x14d8];
    V4 m1560;
    char _1570[0x2c];
    unsigned m159c;
    unsigned m15a0;
};
struct C_7b5620_1 {
    V4 m0;
};
struct C_7b5620_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_7b5620_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7b5620_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_7b5620_1 data_1cc6e10;
void C_7b5620::f_7b5620() noexcept {
    C_7b5620_1* x8_2;
    unsigned x8_3;
    sub_07b50c0();
    C_7b5620_3* x20_1 = m80;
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
        C_7b5620_2 fr8;
        fr8.m0 = 0;
        fr8.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_3 = fr8.m0;
    } else {
        x8_3 = m159c;
    }
    m15a0 = x8_3;
}
}

namespace at_7b5800 {
struct Own;
struct C_7b5800;
struct C_7b5800_1;
struct C_7b5800_2;
struct C_7b5800_3;
struct C_7b5800 {
    void f_7b5800(C_7b5800_2* x1, C_7b5800_3* x2);
    char _0[0x8];
    void* m8;
};
struct C_7b5800_1 {
    char _0[0x14e0];
    unsigned char m14e0;
};
struct C_7b5800_2 {
    unsigned char m0;
};
struct C_7b5800_3 {
    unsigned char m0;
};
void C_7b5800::f_7b5800(C_7b5800_2* x1, C_7b5800_3* x2) {
    unsigned x22_1 = x1->m0;
    unsigned x21_1 = x2->m0;
    std::shared_ptr<Item<Own, 0>> x23_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m8)->lock();
    C_7b5800_1* x23_1 = (C_7b5800_1*)x23_1_s.get();
    if (isAlive<Own, 0>(x23_1_s)) {
        if (x22_1 <= 1) {
            x23_1->m14e0 = 0;
        } else {
            if (x22_1 == 3) {
                x23_1->m14e0 = 5;
            } else {
                x23_1->m14e0 = x21_1;
            }
        }
    }
}
}

namespace at_7b5ff0 {
struct C_7b5ff0_4;
struct C_7b5ff0;
struct C_7b5ff0_1;
struct C_7b5ff0_2;
struct C_7b5ff0_3;
struct C_7b5ff0_5;
struct C_7b5ff0_4 {
};
struct C_7b5ff0 {
    void f_7b5ff0(void* x1);
    C_7b5ff0_3* m0;
    C_7b5ff0_4 m8;
};
struct C_7b5ff0_1 {
    void sub_07b6100(void*);
    C_7b5ff0_2* m0;
    Owner* m8;
};
struct C_7b5ff0_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x3c];
    C_7b5ff0_5* m80;
};
struct C_7b5ff0_3 {
    unsigned char m0;
};
struct C_7b5ff0_5 {
    unsigned sub_07b6260(void*);
};
void C_7b5ff0::f_7b5ff0(void* x1) {
    C_7b5ff0_1 fr0;
    fr0.sub_07b6100(x1);
    C_7b5ff0_2* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1 && !(fr0.m0->m80->sub_07b6260(&m8) >> 0 & 1)) {
        m0->m0 = 0;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7b6260 {
struct C_7b6260_0;
struct C_7b6260_1;
struct C_7b6260_2;
struct C_7b6260_0 {
    Pair sub_091d1d0() noexcept;
};
struct C_7b6260_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_7b6260_0 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_7b6260_2 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
extern C_7b6260_0 data_1cc6e10;
unsigned f_7b6260(C_7b6260_1* x0, C_7b6260_2* x1) noexcept {
    C_7b6260_0* x0_2;
    unsigned x0_4;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x0_2 = &x0->mb0;
    } else {
        x0_2 = &data_1cc6e10;
    }
    Pair pr1 = x0_2->sub_091d1d0();
    unsigned long x0_3 = pairA(pr1);
    if ((unsigned)x0_3 != x1->m0 || (unsigned)(x0_3 >> 32) != x1->m4) {
        x0_4 = 1;
    } else {
        x0_4 = (unsigned)pairB(pr1) != x1->m8;
    }
    return x0_4;
}
}

namespace at_7b6960 {
struct Own;
struct C_7b6960 {
    Two f_7b6960(void* x1, void* x2);
    void* m0;
};
Two sub_07ad960(unsigned long, void*, void*);
Two C_7b6960::f_7b6960(void* x1, void* x2) {
    Two x20_2;
    unsigned long x22_2;
    {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        new ((void*)&x20_2) Two(sub_07ad960(x22_2, x1, x2));
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    }
    return x20_2;
}
}

namespace at_7ba120 {
struct C_7ba120_2;
struct C_7ba120_3;
struct C_7ba120;
struct C_7ba120_1;
struct C_7ba120_2 {
    void sub_015c960();
};
struct C_7ba120_3 {
};
struct C_7ba120 {
    void sub_07c1830();
    void f_7ba120();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    char _1010[0x8];
    Owner* m1018;
    char _1020[0x8];
    Owner* m1028;
    C_7ba120_2 m1030;
    char _1031[0x4f];
    void* m1080;
    char _1088[0x8];
    C_7ba120_3 m1090;
    char _1091[0x1f];
    C_7ba120_1* m10b0;
    char _10b8[0x3f0];
    Owner* m14a8;
    char _14b0[0x8];
    Owner* m14b8;
    char _14c0[0x8];
    Owner* m14c8;
    char _14d0[0x8];
    Owner* m14d8;
    char _14e0[0x8];
    Owner* m14e8;
    char _14f0[0x8];
    Owner* m14f8;
    char _1500[0x8];
    Owner* m1508;
    char _1510[0x8];
    Owner* m1518;
    char _1520[0x8];
    Owner* m1528;
    char _1530[0x8];
    Owner* m1538;
};
struct C_7ba120_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1bbaa00;
void C_7ba120::f_7ba120() {
    Owner* x20_1 = m1538;
    m0 = &data_1bbaa00;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1528;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1518;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1508;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m14f8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m14e8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m14d8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m14c8;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m14b8;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m14a8;
    if (x20_10) {
        x20_10->__release_shared();
    }
    C_7ba120_1* x0_1 = m10b0;
    m1080 = &data_1b52ef0;
    if ((void*)&m1090 != (void*)x0_1) {
        if (x0_1) {
            x0_1->v5();
        }
    } else {
        x0_1->v4();
    }
    m1030.sub_015c960();
    Owner* x20_11 = m1028;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1018;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1008;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = mff8;
    if (x20_14) {
        x20_14->__release_shared();
    }
    sub_07c1830();
}
}

namespace at_7be7c0 {
struct C_7be7c0;
struct C_7be7c0_1;
struct C_7be7c0_2;
struct C_7be7c0_3;
struct C_7be7c0_4;
struct C_7be7c0_5;
struct C_7be7c0_6;
struct C_7be7c0 {
    void f_7be7c0();
    char _0[0x1000];
    void* m1000;
    Owner* m1008;
    char _1010[0x488];
    unsigned m1498;
    char _149c[0x4];
    C_7be7c0_3* m14a0;
    char _14a8[0x18];
    C_7be7c0_1* m14c0;
    char _14c8[0x8];
    C_7be7c0_2* m14d0;
};
struct C_7be7c0_1 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual C_7be7c0_6* v33();
};
struct C_7be7c0_2 {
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
struct C_7be7c0_3 {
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
struct C_7be7c0_4 {
    void* m0;
    Owner* m8;
};
struct C_7be7c0_5 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_7be7c0_6 {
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
    virtual void v23(unsigned);
};
extern C_7be7c0_5 data_1c341f8;
void C_7be7c0::f_7be7c0() {
    C_7be7c0_1* x0_1;
    C_7be7c0_2* x0_4;
    C_7be7c0_3* x0_5;
    unsigned x11_1;
    Owner* x20_1;
    bool x8_10;
    bool x8_14;
    Owner* x8_2;
    unsigned x9_11;
    unsigned x9_7;
    unsigned x9_8;
    C_7be7c0_4 fr0;
    x0_1 = m14c0;
    fr0.m0 = m1000;
    x8_2 = m1008;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr0.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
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
    m14c0->v33()->v23(1);
    x0_4 = m14d0;
    x8_10 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 | 1;
    if (x8_10 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
    x0_5 = m14a0;
    x8_14 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 | 1;
    if (x8_14 != isActive((const void*)x0_5)) {
        [&]() INLINE noexcept { x0_5->v10(); }();
    }
    x9_7 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_8 = x9_7 ^ x9_7 << 11;
    x9_11 = x9_8 ^ x9_8 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_11;
    m1498 = 2 | x9_11 >> 0 & 1;
}
}

namespace at_7bec40 {
struct C_7bec40;
struct C_7bec40_1;
struct C_7bec40_2;
struct C_7bec40_3;
struct C_7bec40_4;
struct C_7bec40 {
    void f_7bec40();
    char _0[0x14d0];
    C_7bec40_1* m14d0;
    char _14d8[0x8];
    C_7bec40_2* m14e0;
    char _14e8[0x8];
    C_7bec40_3* m14f0;
    char _14f8[0x8];
    C_7bec40_4* m1500;
};
struct C_7bec40_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_7bec40_2 {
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
struct C_7bec40_3 {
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
struct C_7bec40_4 {
    char _0[0x172];
    unsigned char m172;
};
void C_7bec40::f_7bec40() {
    m14d0->m1c4 = 1;
    m14e0->v21(1);
    m14f0->v21(1);
    m1500->m172 = 1;
}
}

namespace at_7beca0 {
struct C_7beca0;
struct C_7beca0_1;
struct C_7beca0_2;
struct C_7beca0_3;
struct C_7beca0_4;
struct C_7beca0 {
    void f_7beca0();
    char _0[0x1010];
    void* m1010;
    Owner* m1018;
    char _1020[0x440];
    unsigned m1460;
    char _1464[0x1c];
    V4 m1480;
    char _1490[0x8];
    unsigned m1498;
    char _149c[0x24];
    C_7beca0_1* m14c0;
};
struct C_7beca0_1 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual C_7beca0_4* v33();
};
struct C_7beca0_2 {
    void* m0;
    Owner* m8;
};
struct C_7beca0_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_7beca0_4 {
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
    virtual V4 v23(unsigned);
};
extern C_7beca0_3 data_1c341f8;
void C_7beca0::f_7beca0() {
    C_7beca0_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x9_4;
    unsigned x9_5;
    unsigned x9_8;
    C_7beca0_2 fr0;
    x0_1 = m14c0;
    fr0.m0 = m1010;
    x8_2 = m1018;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c6_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c6.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m14c0->v33()->v23(0);
    m1480 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
    x9_4 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_5 = x9_4 ^ x9_4 << 11;
    x9_8 = x9_5 ^ x9_5 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_8;
    m1498 = 2 | x9_8 >> 0 & 1;
    m1460 = 0;
}
}

namespace at_7bedf0 {
struct C_7bedf0_2;
struct C_7bedf0;
struct C_7bedf0_1;
struct C_7bedf0_2 {
    void sub_07bdc10(unsigned);
};
struct C_7bedf0 {
    void f_7bedf0();
    char _0[0x1080];
    C_7bedf0_2 m1080;
    char _1081[0x3df];
    float m1460;
};
struct C_7bedf0_1 {
    float m0;
};
extern C_7bedf0_1 data_1cc6e80;
void C_7bedf0::f_7bedf0() {
    float s0_2 = data_1cc6e80.m0 + m1460;
    m1460 = s0_2;
    if (!(s0_2 >= 2.0f)) {
        return;
    }
    m1080.sub_07bdc10(3);
}
}

namespace at_7bee30 {
struct C_7bee30;
struct C_7bee30_1;
struct C_7bee30_2;
struct C_7bee30_3;
struct C_7bee30_4;
struct C_7bee30_5;
struct C_7bee30_6;
struct C_7bee30_7;
struct C_7bee30 {
    void f_7bee30();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x430];
    unsigned m1460;
    char _1464[0x1c];
    V4 m1480;
    unsigned m1490;
    float m1494;
    char _1498[0x28];
    C_7bee30_1* m14c0;
};
struct C_7bee30_1 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual C_7bee30_7* v33();
};
struct C_7bee30_2 {
    void* m0;
    Owner* m8;
};
struct C_7bee30_3 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_7bee30_4 {
    unsigned char m0;
};
struct C_7bee30_5 {
    V4 m0;
    V4 m10;
    V4 m20;
    V4 m30;
};
struct C_7bee30_6 {
    float m0;
};
struct C_7bee30_7 {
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
    virtual void v23(unsigned);
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern C_7bee30_3 data_1c341f8;
extern C_7bee30_4 data_1cb1990;
extern C_7bee30_5 data_1cb19a0;
extern C_7bee30_6 data_1cc6e88;
void C_7bee30::f_7bee30() {
    C_7bee30_1* x0_1;
    unsigned x11_1;
    Owner* x20_1;
    Owner* x8_2;
    unsigned x9_10;
    unsigned x9_6;
    unsigned x9_7;
    C_7bee30_2 fr0;
    x0_1 = m14c0;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m14c0->v33()->v23(0);
    if (!((unsigned long)__atomic_load_n(&data_1cb1990.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb1990) != 0) {
        data_1cb19a0.m0 = vMake(-1.0f, 0.0f, 0.0f, 0.0f);
        data_1cb19a0.m10 = vMake(1.0f, 0.0f, 0.0f, 0.0f);
        data_1cb19a0.m20 = vMake(0.0f, 0.0f, -1.0f, 0.0f);
        data_1cb19a0.m30 = vMake(0.0f, 0.0f, 1.0f, 0.0f);
        __cxa_guard_release(&data_1cb1990);
    }
    m1480 = vMul(vMul(*(V4*)((char*)&data_1cb19a0 + ((unsigned long)m1490 << 4)), vMake(3.0f, 3.0f, 3.0f, 3.0f)), vDup(vOne(data_1cc6e88.m0), 0));
    x9_6 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    x11_1 = data_1c341f8.mc;
    x9_7 = x9_6 ^ x9_6 << 11;
    x9_10 = x9_7 ^ x9_7 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_10;
    m1494 = (float)x9_10 * 2.3283064365386963e-10f * 0.5f + 1.0f;
    m1460 = 0;
}
}

namespace at_7bf280 {
struct C_7bf280;
struct C_7bf280_1;
struct C_7bf280_2;
struct C_7bf280 {
    void f_7bf280();
    char _0[0x1020];
    void* m1020;
    Owner* m1028;
    char _1030[0x450];
    V4 m1480;
    char _1490[0x30];
    C_7bf280_1* m14c0;
};
struct C_7bf280_1 {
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
};
struct C_7bf280_2 {
    void* m0;
    Owner* m8;
};
void C_7bf280::f_7bf280() {
    C_7bf280_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_7bf280_2 fr0;
    x0_1 = m14c0;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1480 = vMake(0.0f, 0.0f, 0.0f, 0.0f);
}
}

}
// family 0x07b1f20 _ZN3per9at_7b1f208C_7b1f208f_7b1f20Ev
// family 0x07b34e0 _ZN3per9at_7b34e08C_7b34e08f_7b34e0Ev
// family 0x07b3770 _ZN3per9at_7b37708C_7b37708f_7b3770Ev
// family 0x07b37d0 _ZN3per9at_7b37d08C_7b37d08f_7b37d0Ev
// family 0x07b3a40 _ZN3per9at_7b3a408C_7b3a408f_7b3a40Ej
// family 0x07b3dc0 _ZN3per9at_7b3dc08C_7b3dc08f_7b3dc0Eh
// family 0x07b3e30 _ZN3per9at_7b3e308f_7b3e30EPNS0_10C_7b3e30_4E
// family 0x07b3f80 _ZN3per9at_7b3f808C_7b3f808f_7b3f80Ev
// family 0x07b4010 _ZN3per9at_7b40108C_7b40108f_7b4010Ej
// family 0x07b4080 _ZN3per9at_7b40808C_7b40808f_7b4080Ev
// family 0x07b50c0 _ZN3per9at_7b50c08C_7b50c08f_7b50c0Ev
// family 0x07b5310 _ZN3per9at_7b53108C_7b53108f_7b5310Ev
// family 0x07b5620 _ZN3per9at_7b56208C_7b56208f_7b5620Ev
// family 0x07b5800 _ZN3per9at_7b58008C_7b58008f_7b5800EPNS0_10C_7b5800_2EPNS0_10C_7b5800_3E
// family 0x07b5ff0 _ZN3per9at_7b5ff08C_7b5ff08f_7b5ff0EPv
// family 0x07b6260 _ZN3per9at_7b62608f_7b6260EPNS0_10C_7b6260_1EPNS0_10C_7b6260_2E
// family 0x07b6960 _ZN3per9at_7b69608C_7b69608f_7b6960EPvS2_
// family 0x07ba120 _ZN3per9at_7ba1208C_7ba1208f_7ba120Ev
// family 0x07be7c0 _ZN3per9at_7be7c08C_7be7c08f_7be7c0Ev
// family 0x07bec40 _ZN3per9at_7bec408C_7bec408f_7bec40Ev
// family 0x07beca0 _ZN3per9at_7beca08C_7beca08f_7beca0Ev
// family 0x07bedf0 _ZN3per9at_7bedf08C_7bedf08f_7bedf0Ev
// family 0x07bee30 _ZN3per9at_7bee308C_7bee308f_7bee30Ev
// family 0x07bf280 _ZN3per9at_7bf2808C_7bf2808f_7bf280Ev
