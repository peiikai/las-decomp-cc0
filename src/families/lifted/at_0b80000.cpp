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
#include "actor/single.h"
#include "actor/vec_set.h"

namespace per {
namespace at_b80490 {
struct C_b80490_1;
struct C_b80490;
struct C_b80490_1 {
    void sub_0b804a0(unsigned);
};
struct C_b80490 {
    void f_b80490();
    char _0[0x2d0];
    C_b80490_1 m2d0;
};
void C_b80490::f_b80490() {
    m2d0.sub_0b804a0(0);
}
}

namespace at_b80a20 {
struct C_b80a20_1;
struct C_b80a20;
struct C_b80a20_1 {
    void sub_0b80a70();
};
struct C_b80a20 {
    void sub_0b80ac0();
    void f_b80a20();
    char _0[0x2d0];
    C_b80a20_1 m2d0;
    char _2d1[0xd3];
    short m3a4;
    short m3a6;
};
void C_b80a20::f_b80a20() {
    m2d0.sub_0b80a70();
    unsigned x8_1 = (unsigned)m3a4;
    if ((int)x8_1 < (int)m3a6) {
        m3a4 = x8_1 + 1;
    }
    sub_0b80ac0();
}
}

namespace at_b80f90 {
struct C_b80f90_2;
struct C_b80f90;
struct C_b80f90_1;
struct C_b80f90_2 {
    void sub_0b804a0(unsigned);
};
struct C_b80f90 {
    void f_b80f90();
    char _0[0x250];
    C_b80f90_1* m250;
    char _258[0x78];
    C_b80f90_2 m2d0;
};
struct C_b80f90_1 {
    unsigned sub_0023490(void*);
};
void C_b80f90::f_b80f90() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        m2d0.sub_0b804a0(1);
        return;
    }
}
}

namespace at_b80fe0 {
struct C_b80fe0;
struct C_b80fe0_1;
struct C_b80fe0_2;
struct C_b80fe0_3;
struct C_b80fe0_4;
struct C_b80fe0 {
    void sub_0b81150();
    void f_b80fe0();
    char _0[0x2b8];
    C_b80fe0_3* m2b8;
    char _2c0[0xe8];
    unsigned long m3a8;
};
struct C_b80fe0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b80fe0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b80fe0_3 {
    char _0[0x58];
    C_b80fe0_4* m58;
};
struct C_b80fe0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16dfe89;
void C_b80fe0::f_b80fe0() {
    C_b80fe0_1 fr10;
    C_b80fe0_2 fr0;
    m3a8 = 0x1400003d4ccccdul;
    sub_0b81150();
    C_b80fe0_3* x19_2 = m2b8;
    fr0.m0 = &data_16dfe89;
    fr0.m8 = 6;
    C_b80fe0_4* x0_1 = x19_2->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b80fe0_4* x0_2 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_b81070 {
struct C_b81070;
struct C_b81070_1;
struct C_b81070_2;
struct C_b81070_3;
struct C_b81070_4;
struct C_b81070 {
    void sub_0b81150();
    void sub_0b81730();
    void sub_0b818f0();
    void f_b81070();
    char _0[0x2b8];
    C_b81070_3* m2b8;
    char _2c0[0xe8];
    unsigned long m3a8;
};
struct C_b81070_1 {
    void* m0;
    unsigned long m8;
};
struct C_b81070_2 {
    void* m0;
    unsigned long m8;
};
struct C_b81070_3 {
    char _0[0x58];
    C_b81070_4* m58;
};
struct C_b81070_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
extern char data_16dfe89;
void C_b81070::f_b81070() {
    C_b81070_1 fr10;
    C_b81070_2 fr0;
    unsigned x8_1 = (unsigned)*(short*)((char*)this + 940);
    unsigned x9_1 = (unsigned)*(short*)((char*)this + 942);
    if ((int)x8_1 < (int)x9_1) {
        x8_1 = x8_1 + 1;
        *(unsigned short*)((char*)this + 940) = x8_1;
    }
    if ((int)(short)x8_1 >= (int)x9_1) {
        m3a8 = 0x1400003d4ccccdul;
        sub_0b81150();
        C_b81070_3* x20_1 = m2b8;
        fr0.m0 = &data_16dfe89;
        fr0.m8 = 6;
        C_b81070_4* x0_2 = x20_1->m58;
        if (x0_2) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4ee0(&fr10, &fr0);
            C_b81070_4* x0_3 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4410(&fr10, &fr0);
        }
    }
    sub_0b81730();
    sub_0b818f0();
}
}

namespace at_b81730 {
struct C_b81730;
struct C_b81730_1;
struct C_b81730_5;
struct C_b81730_2;
struct C_b81730_3;
struct C_b81730_4;
struct C_b81730_6;
struct C_b81730 {
    unsigned sub_0b81f20(void*);
    void f_b81730();
};
struct C_b81730_1 {
    char _0[0x4b8];
    C_b81730_3* m4b8;
    Owner* m4c0;
};
struct C_b81730_5 {
};
struct C_b81730_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b81730_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_b81730_3 {
    char _0[0x80];
    C_b81730_2* m80;
    char _88[0x1b04];
    unsigned m1b8c;
    char _1b90[0x3a0];
    unsigned m1f30;
};
struct C_b81730_4 {
    C_b81730_6* m0;
};
struct C_b81730_6 {
    char _0[0x9c];
    unsigned char m9c;
};
void sub_0007370();
void sub_001bcf0();
extern __attribute__((aligned(8))) C_b81730_4 data_1cc1368;
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_b81730::f_b81730() {
    void* x1_1;
    C_b81730_1* x20_1;
    Owner* x20_2;
    bool x21_2;
    C_b81730_2* x21_3;
    C_b81730_3* x22_1;
    x20_1 = (C_b81730_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x22_1 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (!x20_2) {
        goto Lb81780;
    }
n2:;
    x20_2->__add_shared();
    x20_2->__add_shared();
Lb81780:;
    x21_2 = isAlive((const void*)x22_1);
    if (x20_2) {
        goto Lb81864;
    }
Lb817ac:;
    if (x21_2 && (unsigned long)data_1cc1368.m0->m9c >> 1 & 1) {
        goto Lb817ec;
    }
Lb817c0:;
    if (!x20_2) {
        goto Lb817dc;
    }
Lb817c4:;
    x20_2->__release_shared();
Lb817dc:;
    return;
Lb817ec:;
    x21_3 = x22_1->m80;
    if (!x21_3) {
        goto Lb81884;
    }
n9:;
    if (x21_3->me0 != 0) {
        goto Lb81834;
    }
Lb817fc:;
    x1_1 = &x21_3->mb0;
Lb81800:;
    if (!(sub_0b81f20(x1_1) >> 0 & 1)) {
        goto Lb817c0;
    }
n11:;
    x22_1->m1f30 = 1610612736;
    x22_1->m1b8c = x22_1->m1b8c | 4096;
    if (x20_2) {
        goto Lb817c4;
    }
    goto Lb817dc;
Lb81834:;
    [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
    goto Lb817fc;
Lb81864:;
    x20_2->__release_shared();
    goto Lb817ac;
Lb81884:;
    x1_1 = &data_1cc6e10;
    goto Lb81800;
}
}

namespace at_b81f20 {
struct C_b81f20;
struct C_b81f20_2;
struct C_b81f20_1;
struct C_b81f20_3;
struct C_b81f20 {
    unsigned f_b81f20(C_b81f20_3* x1);
    char _0[0x80];
    C_b81f20_1* m80;
};
struct C_b81f20_2 {
    V4 m0;
};
struct C_b81f20_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b81f20_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_b81f20_3 {
    V4 m0;
};
extern C_b81f20_2 data_1cc6e10;
unsigned C_b81f20::f_b81f20(C_b81f20_3* x1) {
    V4 q0_1;
    V4 q0_2;
    V4 q1_2;
    V4 q2_2;
    float s2_3;
    float s3_1;
    unsigned x0_1;
    C_b81f20_1* x20_1;
    C_b81f20_2* x8_2;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 == 0) {
Lb81f44:;
            x8_2 = &x20_1->mb0;
        } else {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            x20_1 = m80;
            if (x20_1) {
                if (x20_1->me0 != 0) {
                    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
                    x20_1 = m80;
                    if (x20_1) {
                        if (x20_1->me0 != 0) {
                            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
                        }
                        goto Lb81f44;
                    }
Lb82000:;
                    x8_2 = &data_1cc6e10;
                } else {
                    goto Lb81f44;
                }
            } else {
                goto Lb82000;
            }
        }
    } else {
        goto Lb82000;
    }
    q0_1 = x8_2->m0;
    q1_2 = vAdd(q0_1, vMake(-1.0f, -0.10000000149011612f, 0.0f, 0.0f));
    q0_2 = vAdd(q0_1, vMake(1.0f, 1.5f, 2.5f, 0.0f));
    q2_2 = x1->m0;
    if (vGet(q2_2, 0) < vGet(q1_2, 0) || vGet(q2_2, 0) > vGet(q0_2, 0)) {
Lb81f74:;
        x0_1 = 0;
    } else {
        s3_1 = vGet(q2_2, 1);
        if (!(s3_1 < vGet(q1_2, 1)) && !(s3_1 > vGet(q0_2, 1))) {
            s2_3 = vGet(q2_2, 2);
            if (!(s2_3 < vGet(q1_2, 2))) {
                x0_1 = !(s2_3 > vGet(q0_2, 2));
            } else {
                goto Lb81f74;
            }
        } else {
            goto Lb81f74;
        }
    }
    return x0_1;
}
}

namespace at_b83160 {
struct C_b83160_0 {
    char _0[0x304];
    unsigned char m304;
};
unsigned sub_0cc4340(unsigned, void*);
unsigned long f_b83160(C_b83160_0* x0, void* x1) {
    unsigned x0_1 = sub_0cc4340((unsigned)(unsigned long)x0, x1);
    x0->m304 = 0;
    return (unsigned long)(x0_1 & 1);
}
}

namespace at_b83830 {
struct C_b83830_0;
struct C_b83830_1;
struct C_b83830_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_b83830_1 {
    unsigned short m0;
};
void sub_0b82070(void*) noexcept;
void sub_0b83920(void*, unsigned long, void*);
LOCAL void f_b83830(C_b83830_0* x0, C_b83830_1* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    unsigned long x21_1;
    void* x22_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x1->m0;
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
        sub_0b82070(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0b83920(x22_2, x21_1, x2);
        cw.on = false;
    }
    sub_0b82070(x19_1);
}
}

namespace at_b873b0 {
struct C_b873b0_3;
struct C_b873b0;
struct C_b873b0_1;
struct C_b873b0_2;
struct C_b873b0_3 {
    void sub_0b874a0(unsigned);
};
struct C_b873b0 {
    void f_b873b0();
    char _0[0x250];
    C_b873b0_1* m250;
    char _258[0x58];
    C_b873b0_3 m2b0;
};
struct C_b873b0_1 {
    void sub_0022df0(unsigned);
    unsigned sub_0023490(void*);
    char _0[0x79];
    unsigned char m79;
};
struct C_b873b0_2 {
    char _0[0x15e0];
    unsigned char m15e0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_b873b0::f_b873b0() {
    if (!(m250->sub_0023490(nullptr) >> 0 & 1)) {
        m2b0.sub_0b874a0(0);
        return;
    }
    if (((C_b873b0_2*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        C_b873b0_1* x0_4 = m250;
        if (x0_4 && x0_4->m79 != 4) {
            x0_4->sub_0022df0(1);
        }
    }
    m2b0.sub_0b874a0(4);
}
}

namespace at_b87480 {
struct C_b87480 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    void f_b87480();
    char _8[0x98];
    unsigned short ma0;
};
void C_b87480::f_b87480() {
    if (ma0 != 411) {
        return;
    }
    v32();
}
}

namespace at_b87ab0 {
struct C_b87ab0;
struct C_b87ab0_1;
struct C_b87ab0_2;
struct C_b87ab0_3;
struct C_b87ab0_4;
struct C_b87ab0_5;
struct C_b87ab0_6;
struct C_b87ab0 {
    void sub_0b885f0(unsigned);
    void sub_0b88780(unsigned);
    void f_b87ab0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x386];
    C_b87ab0_3* m428;
    char _430[0x8];
    C_b87ab0_2* m438;
    char _440[0x48];
    C_b87ab0_4* m488;
    char _490[0x8];
    void* m498;
    Owner* m4a0;
    C_b87ab0_5* m4a8;
    char _4b0[0x30];
    C_b87ab0_1* m4e0;
};
struct C_b87ab0_1 {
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
struct C_b87ab0_2 {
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
struct C_b87ab0_3 {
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
    virtual void v20(unsigned, unsigned);
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(void*);
    char _8[0x38];
    unsigned m40;
};
struct C_b87ab0_4 {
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
    virtual void v18(void*, float);
};
struct C_b87ab0_5 {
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
struct C_b87ab0_6 {
    void* m0;
    Owner* m8;
};
extern char data_16c2aee;
void C_b87ab0::f_b87ab0() {
    C_b87ab0_1* x0_1;
    C_b87ab0_2* x0_2;
    C_b87ab0_3* x0_4;
    C_b87ab0_3* x0_5;
    C_b87ab0_3* x0_7;
    C_b87ab0_4* x0_8;
    C_b87ab0_5* x0_9;
    unsigned x1_5;
    Owner* x20_1;
    Owner* x8_19;
    bool x9_1;
    bool x9_3;
    C_b87ab0_6 fr0;
    x0_1 = m4e0;
    if (x0_1) {
        x9_1 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x9_1 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
    } else {
        x0_4 = m428;
        x9_3 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 | 1;
        if (x9_3 != isActive((const void*)x0_4)) {
            [&]() INLINE noexcept { x0_4->v10(); }();
        }
    }
    x0_2 = m438;
    x0_2->v21(1);
    if (ma0 == 411) {
        x0_5 = m428;
        x1_5 = x0_5->v23(&data_16c2aee);
        x0_7 = m428;
        x0_7->v20(x1_5, 1);
        x0_8 = m488;
        fr0.m0 = m498;
        x8_19 = m4a0;
        fr0.m8 = x8_19;
        if (x8_19) {
            x8_19->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_8->v18(&fr0, 0.0f);
        c3.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_9 = m4a8;
        x0_9->v21(1);
        sub_0b88780(1);
    }
    sub_0b885f0(1);
}
}

namespace at_b87d60 {
struct C_b87d60;
struct C_b87d60_1;
struct C_b87d60_2;
struct C_b87d60_3;
struct C_b87d60 {
    void f_b87d60();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x37e];
    unsigned long m420;
    C_b87d60_3* m428;
    char _430[0x38];
    C_b87d60_1* m468;
    char _470[0x8];
    void* m478;
    Owner* m480;
};
struct C_b87d60_1 {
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
struct C_b87d60_2 {
    void* m0;
    Owner* m8;
};
struct C_b87d60_3 {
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
    virtual void v20(unsigned, unsigned);
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(void*);
};
extern char data_16c2aee;
void C_b87d60::f_b87d60() {
    C_b87d60_1* x0_4;
    Owner* x19_2;
    unsigned x1_3;
    Owner* x8_7;
    C_b87d60_2 fr0;
    if (ma0 == 411) {
        x1_3 = m428->v23(&data_16c2aee);
        m428->v20(x1_3, 0);
        x0_4 = m468;
        fr0.m0 = m478;
        x8_7 = m480;
        fr0.m8 = x8_7;
        if (x8_7) {
            x8_7->__add_shared();
        }
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_4->v17(&fr0, 0.0f, 0.0f);
        c3.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        m420 = 0x1e00003d088889ul;
    }
}
}

namespace at_b87ea0 {
struct C_b87ea0_8;
struct C_b87ea0;
struct C_b87ea0_1;
struct C_b87ea0_2;
struct C_b87ea0_3;
struct C_b87ea0_4;
struct C_b87ea0_5;
struct C_b87ea0_6;
struct C_b87ea0_7;
struct C_b87ea0_8 {
    void sub_0b874a0(unsigned);
};
struct C_b87ea0 {
    void sub_0b88780(unsigned);
    void f_b87ea0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x20e];
    C_b87ea0_8 m2b0;
    char _2b1[0x173];
    short m424;
    short m426;
    C_b87ea0_5* m428;
    char _430[0x18];
    C_b87ea0_6* m448;
    char _450[0x18];
    C_b87ea0_3* m468;
    char _470[0x70];
    C_b87ea0_4* m4e0;
};
struct C_b87ea0_1 {
    unsigned m0;
};
struct C_b87ea0_2 {
    void* m0;
    unsigned long m8;
};
struct C_b87ea0_3 {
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
struct C_b87ea0_4 {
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
struct C_b87ea0_5 {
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
struct C_b87ea0_6 {
    char _0[0x58];
    C_b87ea0_7* m58;
};
struct C_b87ea0_7 {
    unsigned sub_10d5400(void*, void*);
};
extern char data_16bf990;
extern char data_16ea8b1;
void C_b87ea0::f_b87ea0() {
    C_b87ea0_1* x9_4;
    if (ma0 == 411) {
        C_b87ea0_3* x0_1 = m468;
        if (x0_1->v23(0) >> 0 & 1) {
            C_b87ea0_4* x0_3 = m4e0;
            if (x0_3) {
                bool x8_4 = isActive((const void*)x0_3);
                x0_3->m40 = x0_3->m40 & 0xfffffffe;
                if (x8_4 != isActive((const void*)x0_3)) {
                    [&]() INLINE noexcept { x0_3->v10(); }();
                }
            } else {
                C_b87ea0_5* x0_10 = m428;
                bool x8_13 = isActive((const void*)x0_10);
                x0_10->m40 = x0_10->m40 & 0xfffffffe;
                if (x8_13 != isActive((const void*)x0_10)) {
                    [&]() INLINE noexcept { x0_10->v10(); }();
                }
            }
            sub_0b88780(0);
            m2b0.sub_0b874a0(4);
            return;
        }
        return;
    }
    C_b87ea0_4* x0_6 = m4e0;
    if (x0_6) {
        x9_4 = &(*(C_b87ea0_1*)((char*)x0_6 + 64));
    } else {
        x9_4 = &(*(C_b87ea0_1*)((char*)m428 + 64));
    }
    if ((x9_4->m0 & 1073741847) == 23 && (int)m424 >= (int)m426) {
        if (x0_6) {
            bool x9_11 = isActive((const void*)x0_6);
            x0_6->m40 = x0_6->m40 & 0xfffffffe;
            if (x9_11 != isActive((const void*)x0_6)) {
                [&]() INLINE noexcept { x0_6->v10(); }();
            }
        } else {
            C_b87ea0_5* x0_11 = m428;
            bool x9_16 = isActive((const void*)x0_11);
            x0_11->m40 = x0_11->m40 & 0xfffffffe;
            if (x9_16 != isActive((const void*)x0_11)) {
                [&]() INLINE noexcept { x0_11->v10(); }();
            }
        }
    }
    C_b87ea0_6* x8_8 = m448;
    C_b87ea0_2 fr0;
    fr0.m0 = &data_16bf990;
    fr0.m8 = 4;
    C_b87ea0_7* x0_7 = x8_8->m58;
    if (!x0_7 || !(x0_7->sub_10d5400(&data_16ea8b1, &fr0) >> 0 & 1)) {
        m2b0.sub_0b874a0(4);
    }
}
}

namespace at_b88070 {
struct C_b88070_4;
struct C_b88070;
struct C_b88070_1;
struct C_b88070_2;
struct C_b88070_3;
struct C_b88070_4 {
    void sub_0b874a0(unsigned) noexcept;
};
struct C_b88070 {
    void sub_0b87ea0() noexcept;
    void f_b88070() noexcept;
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x20e];
    C_b88070_4 m2b0;
    char _2b1[0x173];
    short m424;
    short m426;
    C_b88070_3* m428;
    char _430[0xb0];
    C_b88070_2* m4e0;
};
struct C_b88070_1 {
    unsigned m0;
};
struct C_b88070_2 {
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
struct C_b88070_3 {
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
void C_b88070::f_b88070() noexcept {
    C_b88070_1* x9_1;
    if (ma0 == 411) {
        sub_0b87ea0();
        return;
    }
    C_b88070_2* x0_2 = m4e0;
    if (x0_2) {
        x9_1 = &(*(C_b88070_1*)((char*)x0_2 + 64));
    } else {
        x9_1 = &(*(C_b88070_1*)((char*)m428 + 64));
    }
    if ((x9_1->m0 & 1073741847) == 23) {
        unsigned x9_4 = (unsigned)m424;
        if ((int)x9_4 < (int)m426) {
            return;
        }
        if (x0_2) {
            bool x9_5 = isActive((const void*)x0_2);
            x0_2->m40 = x0_2->m40 & 0xfffffffe;
            if (x9_5 != isActive((const void*)x0_2)) {
                x0_2->v10();
            }
        } else {
            C_b88070_3* x0_4 = m428;
            bool x9_7 = isActive((const void*)x0_4);
            x0_4->m40 = x0_4->m40 & 0xfffffffe;
            if (x9_7 != isActive((const void*)x0_4)) {
                x0_4->v10();
            }
        }
        m2b0.sub_0b874a0(4);
        return;
    }
}
}

namespace at_b884e0 {
struct C_b884e0;
struct C_b884e0_1;
struct C_b884e0_2;
struct C_b884e0_3;
struct C_b884e0_4;
struct C_b884e0 {
    void sub_0b885f0(unsigned);
    void f_b884e0();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x386];
    C_b884e0_2* m428;
    char _430[0x8];
    C_b884e0_3* m438;
    char _440[0x68];
    C_b884e0_4* m4a8;
    char _4b0[0x30];
    C_b884e0_1* m4e0;
};
struct C_b884e0_1 {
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
struct C_b884e0_2 {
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
struct C_b884e0_3 {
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
struct C_b884e0_4 {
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
void C_b884e0::f_b884e0() {
    C_b884e0_1* x0_1 = m4e0;
    if (x0_1) {
        bool x9_1 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x9_1 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
    } else {
        C_b884e0_2* x0_5 = m428;
        bool x9_3 = isActive((const void*)x0_5);
        x0_5->m40 = x0_5->m40 & 0xfffffffe;
        if (x9_3 != isActive((const void*)x0_5)) {
            [&]() INLINE noexcept { x0_5->v10(); }();
        }
    }
    C_b884e0_3* x0_2 = m438;
    x0_2->v21(0);
    if (ma0 == 411) {
        C_b884e0_4* x0_3 = m4a8;
        x0_3->v21(0);
    }
    sub_0b885f0(0);
}
}

namespace at_b885b0 {
struct C_b885b0_2;
struct C_b885b0;
struct C_b885b0_1;
struct C_b885b0_2 {
    void sub_0b874a0(unsigned);
};
struct C_b885b0 {
    void f_b885b0();
    char _0[0x250];
    C_b885b0_1* m250;
    char _258[0x58];
    C_b885b0_2 m2b0;
};
struct C_b885b0_1 {
    unsigned sub_0023660(void*);
};
void C_b885b0::f_b885b0() {
    if (m250->sub_0023660(nullptr) >> 0 & 1) {
        m2b0.sub_0b874a0(0);
        return;
    }
}
}

namespace at_b88780 {
struct C_b88780_0;
struct C_b88780_1;
struct C_b88780_2;
struct C_b88780_3;
struct C_b88780_4;
struct C_b88780_5;
struct C_b88780_6;
struct C_b88780_7;
struct C_b88780_0 {
    bool sub_08e8520(void*, void*, void*, void*);
    void sub_08e9670(unsigned, unsigned, unsigned, bool);
};
struct C_b88780_1 {
    char _0[0x208];
    C_b88780_2* m208;
};
struct C_b88780_2 {
    char _0[0x228];
    C_b88780_0* m228;
};
struct C_b88780_3 {
    unsigned short m0;
    char _2[0x2];
};
struct C_b88780_4 {
    unsigned short m0;
    char _2[0x2];
};
struct C_b88780_5 {
    void sub_001b730(void*);
    C_b88780_1* m0;
    Owner* m8;
};
struct C_b88780_6 {
    unsigned short m0;
    char _2[0x2];
};
struct C_b88780_7 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_b88780(void* x0, bool p1) {
    bool x0_3;
    bool x19_2;
    Owner* x19_3;
    unsigned x20_2;
    C_b88780_0* x21_2;
    unsigned x22_2;
    unsigned x23_1;
    C_b88780_1* x8_1;
    C_b88780_2* x8_2;
    unsigned short fre4_; C_b88780_3& fre4 = *(C_b88780_3*)&fre4_;
    unsigned short fre0_; C_b88780_4& fre0 = *(C_b88780_4*)&fre0_;
    C_b88780_5 fr10;
    unsigned short frc_; C_b88780_6& frc = *(C_b88780_6*)&frc_;
    fr10.sub_001b730(((C_b88780_7*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_1 = fr10.m0;
    if (x8_1) {
        x8_2 = x8_1->m208;
        if (x8_2) {
            x21_2 = x8_2->m228;
            if (x21_2) {
                fre4.m0 = 0;
                fre0.m0 = 0;
                frc.m0 = 0;
                auto cw_ = [&]() INLINE {
                    Owner* x20_3e = fr10.m8;
                    if (x20_3e) {
                        x20_3e->__release_shared();
                    }
                };
                Guard<decltype(cw_)> cw{cw_, false};
                cw.on = true;
                x0_3 = x21_2->sub_08e8520(&fre4, &fre0, &frc, ((char*)x0 + 608));
                cw.on = false;
                if (x0_3) {
                    x20_2 = fre4.m0;
                    x23_1 = fre0.m0;
                    x22_2 = frc.m0;
                    x19_2 = p1;
                    cw.on = true;
                    x21_2->sub_08e9670(x20_2, x23_1, x22_2, x19_2);
                    cw.on = false;
                    cw.on = true;
                    x21_2->sub_08e9670(x20_2, x23_1 - 1, x22_2, x19_2);
                    cw.on = false;
                }
            }
        }
    }
    x19_3 = fr10.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_b894a0 {
struct C_b894a0_4;
struct C_b894a0;
struct C_b894a0_1;
struct C_b894a0_2;
struct C_b894a0_3;
struct C_b894a0_5;
struct C_b894a0_4 {
};
struct C_b894a0 {
    void f_b894a0();
    C_b894a0_2* m0;
    void* m8;
    C_b894a0_4 m10;
};
struct C_b894a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_b894a0_2 {
    char _0[0x448];
    C_b894a0_5* m448;
};
struct C_b894a0_3 {
    void sub_10d4ee0(void*, void*);
};
struct C_b894a0_5 {
    char _0[0x58];
    C_b894a0_3* m58;
};
extern char data_16dc7b9;
void C_b894a0::f_b894a0() {
    C_b894a0_1 fr0;
    C_b894a0_2* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_b894a0_3* x0_1 = m0->m448->m58;
        if (x0_1) {
            void* x2_1 = &m10;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x2_1);
        }
    }
}
}

namespace at_b89ad0 {
struct C_b89ad0;
struct C_b89ad0_1;
struct C_b89ad0_2;
struct C_b89ad0_3;
struct C_b89ad0_4;
struct C_b89ad0_5;
struct C_b89ad0_6;
struct C_b89ad0 {
    unsigned f_b89ad0(C_b89ad0_5* x1, C_b89ad0_6* x2);
    char _0[0x8];
    void* m8;
};
struct C_b89ad0_1 {
    void* m0;
};
struct C_b89ad0_2 {
    C_b89ad0_3* m0;
    void* m8;
};
struct C_b89ad0_3 {
    unsigned char m0;
};
struct C_b89ad0_4 {
    unsigned char m0;
};
struct C_b89ad0_5 {
    unsigned long m0;
};
struct C_b89ad0_6 {
    C_b89ad0_2* m0;
};
void sub_0b89b60(unsigned, void*);
extern C_b89ad0_4 data_16e3574;
extern char data_16e3586;
unsigned C_b89ad0::f_b89ad0(C_b89ad0_5* x1, C_b89ad0_6* x2) {
    C_b89ad0_2* x10_1 = x2->m0;
    C_b89ad0_3* x9_1 = x10_1->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x10_1->m8 != 18) {
        return 0;
    }
    unsigned long x0_2 = x1->m0;
    void* x8_2 = m8;
    C_b89ad0_4* x10_4 = &data_16e3574;
    C_b89ad0_1 fr8;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16e3586) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x8_2;
        sub_0b89b60((unsigned)x0_2, &fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_b8b420 {
struct C_b8b420_1;
struct C_b8b420_2;
struct C_b8b420;
struct C_b8b420_1 {
    void* m0;
};
struct C_b8b420_2 {
    void* m0;
};
struct C_b8b420 {
    void* sub_001bdb0(void*);
    void* f_b8b420(void* x1);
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
    C_b8b420_1 m3c8;
    char _3d0[0x20];
    unsigned long m3f0;
    char _3f8[0x18];
    unsigned m410;
    unsigned char m414;
    char _415[0x3];
    unsigned m418;
    char _41c[0x4];
    C_b8b420_2 m420;
};
extern char data_1b52ed0;
extern char data_1c01b78;
extern char data_1c01cb0;
void* C_b8b420::f_b8b420(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1c01b78;
    m2b0 = &data_1c01cb0;
    m3b8 = &data_1b52ed0;
    m3f0 = 0xffff0000bf800000ul;
    unsigned x8_9 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m3c0 = 0;
    C_b8b420_1* ar0 = &m3c8;
    C_b8b420_1* el0 = ar0;
    do {
        el0->m0 = nullptr;
        el0 = el0 + 1;
    } while ((void*)el0 != (void*)(ar0 + 4));
    m410 = 0;
    m414 = 0;
    m418 = 0;
    C_b8b420_2* ar1 = &m420;
    C_b8b420_2* el1 = ar1;
    do {
        el1->m0 = nullptr;
        el1 = el1 + 1;
    } while ((void*)el1 != (void*)(ar1 + 10));
    ma4 = x8_9 | 4097;
    return x0_1;
}
}

namespace at_b8cfb0 {
struct C_b8cfb0 {
    void sub_001de40();
    void f_b8cfb0();
    char _0[0x420];
    void* m420;
    Owner* m428;
    void* m430;
    Owner* m438;
    void* m440;
    Owner* m448;
    void* m450;
    Owner* m458;
    void* m460;
    Owner* m468;
};
void C_b8cfb0::f_b8cfb0() {
    Owner* x20_1 = m468;
    m460 = nullptr;
    m468 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m458;
    m450 = nullptr;
    m458 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m448;
    m440 = nullptr;
    m448 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m438;
    m430 = nullptr;
    m438 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m428;
    m420 = nullptr;
    m428 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    sub_001de40();
}
}

namespace at_b8d350 {
struct C_b8d350_3;
struct C_b8d350_2;
struct C_b8d350;
struct C_b8d350_1;
struct C_b8d350_3 {
    void sub_0b8d390(unsigned);
};
struct C_b8d350_2 {
};
struct C_b8d350 {
    void f_b8d350();
    char _0[0x80];
    C_b8d350_1* m80;
    char _88[0x1d8];
    C_b8d350_2 m260;
    char _261[0x4f];
    C_b8d350_3 m2b0;
    char _2b1[0x15f];
    unsigned m410;
};
struct C_b8d350_1 {
    void sub_0fb68e0(void*);
};
void C_b8d350::f_b8d350() {
    C_b8d350_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m410 = 0;
    m2b0.sub_0b8d390(0);
}
}

namespace at_b8d910 {
struct C_b8d910_0;
struct C_b8d910_2;
struct C_b8d910_1;
struct C_b8d910_0 {
    void* m0;
};
struct C_b8d910_2 {
    void sub_0b8d970();
};
struct C_b8d910_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_b8d910_2 m2b0;
    char _2b1[0x143];
    short m3f4;
    short m3f6;
};
void f_b8d910(C_b8d910_0* __restrict x0, C_b8d910_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->m2b0.sub_0b8d970();
        unsigned x8_3 = (unsigned)x1->m3f4;
        if ((int)x8_3 < (int)x1->m3f6) {
            x1->m3f4 = x8_3 + 1;
        }
    }
    x0->m0 = nullptr;
}
}

namespace at_b8dee0 {
struct C_b8dee0_1;
struct C_b8dee0;
struct C_b8dee0_1 {
    void sub_0b8d390(unsigned);
};
struct C_b8dee0 {
    void f_b8dee0();
    char _0[0x2b0];
    C_b8dee0_1 m2b0;
    char _2b1[0x143];
    short m3f4;
    short m3f6;
};
void C_b8dee0::f_b8dee0() {
    unsigned x8_1 = (unsigned)m3f6;
    if (x8_1 >> 31 & 1 || (int)m3f4 < (int)x8_1) {
        return;
    }
    m2b0.sub_0b8d390(1);
}
}

namespace at_b8df10 {
struct C_b8df10;
struct C_b8df10_1;
struct C_b8df10_2;
struct C_b8df10_3;
struct C_b8df10_4;
struct C_b8df10_5;
struct C_b8df10_6;
struct C_b8df10_7;
struct C_b8df10 {
    void sub_0b8eed0() noexcept;
    void sub_0b8ef50() noexcept;
    void f_b8df10() noexcept;
    char _0[0x80];
    C_b8df10_5* m80;
    char _88[0x18];
    unsigned short ma0;
    char _a2[0x22];
    unsigned mc4;
    unsigned char mc8;
    char _c9[0x3];
    unsigned mcc;
    unsigned char md0;
    char _d1[0x31f];
    float m3f0;
    unsigned short m3f4;
    unsigned short m3f6;
    char _3f8[0x38];
    C_b8df10_1* m430;
    Owner* m438;
    C_b8df10_3* m440;
    char _448[0x8];
    C_b8df10_2* m450;
};
struct C_b8df10_1 {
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
    virtual void v18(void*);
    void sub_10b3dc0(void*) noexcept;
};
struct C_b8df10_2 {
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
struct C_b8df10_3 {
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
struct C_b8df10_4 {
    void sub_002c060(unsigned) noexcept;
};
struct C_b8df10_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b8df10_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_b8df10_6 {
    char _0[0x1c];
    float m1c;
    char _20[0x1c];
    float m3c;
};
struct C_b8df10_7 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
extern char data_16ff014;
extern char data_16ff9e4;
extern C_b8df10_4 data_1cc6e10;
void C_b8df10::f_b8df10() noexcept {
    V4 q0_3;
    float s0_2;
    C_b8df10_1* x0_2;
    C_b8df10_1* x0_3;
    C_b8df10_2* x0_4;
    C_b8df10_3* x0_5;
    C_b8df10_4* x0_7;
    C_b8df10_5* x19_2;
    Owner* x20_1;
    unsigned long x8_3;
    unsigned x8_5;
    C_b8df10_6* x8_9;
    C_b8df10_7 fr0;
    x8_3 = *(unsigned short*)((char*)(ma0 == 490 ? (char*)&data_16ff9e4 : (char*)&data_16ff014) + 64);
    m3f6 = (unsigned)x8_3;
    if ((unsigned)x8_3 != 0) {
        s0_2 = 1.0f / (float)(int)(short)x8_3;
    } else {
        s0_2 = 0.0f;
    }
    m3f0 = s0_2;
    m3f4 = 0;
    sub_0b8eed0();
    x8_5 = 0;
    if (md0 == 4) {
        x8_5 = mcc;
    }
    x0_2 = m430;
    x20_1 = m438;
    if (x20_1) {
        x20_1->__add_shared();
    }
    if (x0_2) {
        fr0.m0 = 0x818208c2;
        fr0.m4 = x8_5;
        fr0.m8 = nullptr;
        x0_2->v18(&fr0);
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_9 = (C_b8df10_6*)(ma0 == 490 ? (char*)&data_16ff9e4 : (char*)&data_16ff014);
    q0_3 = vOne(x8_9->m3c);
    x0_3 = m430;
    *(V4*)&fr0 = vMix(vPut(vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), q0_3, 4, 1, 2, 3), 1, x8_9->m1c), q0_3, 0, 1, 4, 3);
    x0_3->sub_10b3dc0(&fr0);
    x0_4 = m450;
    x0_4->v21(1);
    x0_5 = m440;
    x0_5->v21(1);
    if (mc8 == 3 && mc4 != 0) {
        sub_0b8ef50();
        x19_2 = m80;
        if (x19_2) {
            if (x19_2->me0 != 0) {
                x19_2->sub_0fb63e0();
            }
            x0_7 = &x19_2->mb0;
        } else {
            x0_7 = &data_1cc6e10;
        }
        x0_7->sub_002c060(1);
    }
}
}

namespace at_b8ee40 {
struct C_b8ee40;
struct C_b8ee40_1;
struct C_b8ee40_2;
struct C_b8ee40_3;
struct C_b8ee40_4;
struct C_b8ee40_5;
struct C_b8ee40 {
    void f_b8ee40(C_b8ee40_3* x1, void* x2);
    char _0[0x450];
    C_b8ee40_1* m450;
};
struct C_b8ee40_1 {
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
    virtual unsigned v23(void*, void*);
    virtual C_b8ee40_4* v24(unsigned);
    char _8[0x2b0];
    void* m2b8;
};
struct C_b8ee40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void*);
};
struct C_b8ee40_3 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
};
struct C_b8ee40_4 {
    C_b8ee40_5* m0;
};
struct C_b8ee40_5 {
    char _0[0x18];
    C_b8ee40_2* m18;
};
void C_b8ee40::f_b8ee40(C_b8ee40_3* x1, void* x2) {
    C_b8ee40_1* x0_1 = m450;
    if (x0_1 && x0_1->v23(x1, x2) != 0) {
        C_b8ee40_1* x0_3 = m450;
        C_b8ee40_2* x22_1 = x0_3->v24(0)->m0->m18;
        C_b8ee40_2* tmp = x22_1;
void* arg = x1->v2();
[&]() INLINE noexcept { tmp->v8(arg); }();
        m450->m2b8 = x2;
    }
}
}

namespace at_b8f660 {
struct C_b8f660;
struct C_b8f660_1;
struct C_b8f660_2;
struct C_b8f660_3;
struct C_b8f660_4;
struct C_b8f660 {
    void f_b8f660(C_b8f660_3* x1);
    C_b8f660_2* m0;
    Owner* m8;
};
struct C_b8f660_1 {
    void sub_007b5e0();
};
struct C_b8f660_2 {
    void sub_0b8f6c0(unsigned);
};
struct C_b8f660_3 {
    char _0[0x40];
    C_b8f660_4* m40;
};
struct C_b8f660_4 {
    char _0[0xd];
    unsigned char md;
};
LOCAL void C_b8f660::f_b8f660(C_b8f660_3* x1) {
    C_b8f660_1* x19_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        C_b8f660_1* x0_2 = (C_b8f660_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            C_b8f660_2* x0_3 = m0;
            if (x0_3) {
                x0_3->sub_0b8f6c0(x1->m40->md);
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_007b5e0();
}
}

namespace at_b8f7f0 {
struct C_b8f7f0;
struct C_b8f7f0_1;
struct C_b8f7f0 {
    unsigned long f_b8f7f0();
    char _0[0x8];
    void* m8;
    C_b8f7f0_1* m10;
};
struct C_b8f7f0_1 {
    void sub_007b5e0();
};
unsigned long C_b8f7f0::f_b8f7f0() {
    C_b8f7f0_1* x0_1;
    unsigned long x19_2;
    x0_1 = m10;
    if (!x0_1) {
        goto Lb8f824;
    }
n1:;
    x0_1 = (C_b8f7f0_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto Lb8f824;
    }
n2:;
    x19_2 = (!m8 ? 3 : 0);
    goto Lb8f828;
Lb8f824:;
    x19_2 = 3;
Lb8f828:;
    x0_1->sub_007b5e0();
    return x19_2;
}
}

namespace at_b8f980 {
struct C_b8f980;
struct C_b8f980_1;
struct C_b8f980_4;
struct C_b8f980_2;
struct C_b8f980_3;
struct C_b8f980 {
    void f_b8f980(C_b8f980_3* x1);
    char _0[0x8];
    C_b8f980_2* m8;
    Owner* m10;
};
struct C_b8f980_1 {
    void sub_007b5e0();
};
struct C_b8f980_4 {
    void sub_0b8d390(unsigned);
};
struct C_b8f980_2 {
    char _0[0x2b0];
    C_b8f980_4 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0x156];
    unsigned char m414;
};
struct C_b8f980_3 {
    char _0[0x8];
    Owner* m8;
};
LOCAL void C_b8f980::f_b8f980(C_b8f980_3* x1) {
    Owner* x0_1;
    Owner* x19_1;
    C_b8f980_1* x20_1;
    C_b8f980_2* x8_2;
    x19_1 = x1->m8;
    if (!x19_1) {
        goto Lb8f9b0;
    }
n1:;
    x19_1->__add_weak();
Lb8f9b0:;
    x0_1 = m10;
    if (!x0_1) {
        goto lock1z;
    }
n2:;
    x20_1 = (C_b8f980_1*)x0_1->lock();
    goto lock1y;
lock1z:;
    x20_1 = nullptr;
lock1y:;
    if (!x20_1) {
        goto lock1o;
    }
lock1g:;
    x8_2 = m8;
    goto n3;
lock1o:;
    x8_2 = nullptr;
n3:;
    if (!x8_2) {
        goto Lb8fa14;
    }
n4:;
    if (!x19_1) {
        goto Lb8f9e4;
    }
n5:;
    x19_1->__add_weak();
Lb8f9e4:;
    if (x8_2->m2bd != 2) {
        goto Lb8fa00;
    }
n6:;
    x8_2->m414 = 0;
    x8_2->m2b0.sub_0b8d390(3);
Lb8fa00:;
    if (x19_1) {
        goto Lb8fa38;
    }
n7:;
    x20_1->sub_007b5e0();
    goto Lb8fa28;
    x20_1 = nullptr;
Lb8fa14:;
    x20_1->sub_007b5e0();
    if (!x19_1) {
        goto Lb8fa28;
    }
Lb8fa20:;
    x19_1->__release_weak();
Lb8fa28:;
    return;
Lb8fa38:;
    x19_1->__release_weak();
    x20_1->sub_007b5e0();
    goto Lb8fa20;
}
}

namespace at_b8fc20 {
struct C_b8fc20_1;
struct C_b8fc20;
struct C_b8fc20_1 {
    void sub_0b8d390(unsigned);
};
struct C_b8fc20 {
    void f_b8fc20();
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x1ef];
    C_b8fc20_1 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0x156];
    unsigned char m414;
};
void C_b8fc20::f_b8fc20() {
    if (m2bd != 0) {
        m414 = 0;
        m2b0.sub_0b8d390(3);
        return;
    }
    mc0 = 3;
    mbc = 0xffffffff;
    m2b0.sub_0b8d390(0);
}
}

}
// family 0x0b80490 _ZN3per9at_b804908C_b804908f_b80490Ev
// family 0x0b80a20 _ZN3per9at_b80a208C_b80a208f_b80a20Ev
// family 0x0b80f90 _ZN3per9at_b80f908C_b80f908f_b80f90Ev
// family 0x0b80fe0 _ZN3per9at_b80fe08C_b80fe08f_b80fe0Ev
// family 0x0b81070 _ZN3per9at_b810708C_b810708f_b81070Ev
// family 0x0b81730 _ZN3per9at_b817308C_b817308f_b81730Ev
// family 0x0b81f20 _ZN3per9at_b81f208C_b81f208f_b81f20EPNS0_10C_b81f20_3E
// family 0x0b83160 _ZN3per9at_b831608f_b83160EPNS0_10C_b83160_0EPv
// family 0x0b83830 _ZN3per9at_b838308f_b83830EPNS0_10C_b83830_0EPNS0_10C_b83830_1EPv
// family 0x0b873b0 _ZN3per9at_b873b08C_b873b08f_b873b0Ev
// family 0x0b87480 _ZN3per9at_b874808C_b874808f_b87480Ev
// family 0x0b87ab0 _ZN3per9at_b87ab08C_b87ab08f_b87ab0Ev
// family 0x0b87d60 _ZN3per9at_b87d608C_b87d608f_b87d60Ev
// family 0x0b87ea0 _ZN3per9at_b87ea08C_b87ea08f_b87ea0Ev
// family 0x0b88070 _ZN3per9at_b880708C_b880708f_b88070Ev
// family 0x0b884e0 _ZN3per9at_b884e08C_b884e08f_b884e0Ev
// family 0x0b885b0 _ZN3per9at_b885b08C_b885b08f_b885b0Ev
// family 0x0b88780 _ZN3per9at_b887808f_b88780EPvb
// family 0x0b894a0 _ZN3per9at_b894a08C_b894a08f_b894a0Ev
// family 0x0b89ad0 _ZN3per9at_b89ad08C_b89ad08f_b89ad0EPNS0_10C_b89ad0_5EPNS0_10C_b89ad0_6E
// family 0x0b8b420 _ZN3per9at_b8b4208C_b8b4208f_b8b420EPv
// family 0x0b8cfb0 _ZN3per9at_b8cfb08C_b8cfb08f_b8cfb0Ev
// family 0x0b8d350 _ZN3per9at_b8d3508C_b8d3508f_b8d350Ev
// family 0x0b8d910 _ZN3per9at_b8d9108f_b8d910EPNS0_10C_b8d910_0EPNS0_10C_b8d910_1E
// family 0x0b8dee0 _ZN3per9at_b8dee08C_b8dee08f_b8dee0Ev
// family 0x0b8df10 _ZN3per9at_b8df108C_b8df108f_b8df10Ev
// family 0x0b8ee40 _ZN3per9at_b8ee408C_b8ee408f_b8ee40EPNS0_10C_b8ee40_3EPv
// family 0x0b8f660 _ZN3per9at_b8f6608C_b8f6608f_b8f660EPNS0_10C_b8f660_3E
// family 0x0b8f7f0 _ZN3per9at_b8f7f08C_b8f7f08f_b8f7f0Ev
// family 0x0b8f980 _ZN3per9at_b8f9808C_b8f9808f_b8f980EPNS0_10C_b8f980_3E
// family 0x0b8fc20 _ZN3per9at_b8fc208C_b8fc208f_b8fc20Ev
