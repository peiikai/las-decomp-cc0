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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantUnitY; static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_9e3a50 {
struct C_9e3a50 {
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
    void f_9e3a50();
    char _8[0x6cb];
    unsigned char m6d3;
};
void C_9e3a50::f_9e3a50() {
    if (m6d3 == 0) {
        return;
    }
    v25();
}
}

namespace at_9e3a70 {
struct C_9e3a70 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void sub_001f090(unsigned, void*);
    void sub_09e4ce0(unsigned);
    void f_9e3a70(unsigned long x1, void* x2);
};
void C_9e3a70::f_9e3a70(unsigned long x1, void* x2) {
    sub_001f090((unsigned)x1, x2);
    unsigned x0_2 = v44();
    if (x1 == 0 || x2 || !(x0_2 >> 0 & 1)) {
        return;
    }
    sub_09e4ce0(1);
}
}

namespace at_9e6e40 {
struct C_9e6e40;
struct C_9e6e40_1;
struct C_9e6e40_2;
struct C_9e6e40_3;
struct C_9e6e40_4;
struct C_9e6e40_5;
struct C_9e6e40_6;
struct C_9e6e40_7;
struct C_9e6e40_8;
struct C_9e6e40 {
    void f_9e6e40();
    char _0[0x80];
    C_9e6e40_6* m80;
    char _88[0x628];
    void* m6b0;
    unsigned m6b8;
};
struct C_9e6e40_1 {
    Pair sub_091d1d0();
};
struct C_9e6e40_2 {
    float sub_001b730(void*);
    C_9e6e40_7* m0;
    C_9e6e40_4* m8;
};
struct C_9e6e40_3 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_9e6e40_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9e6e40_5 {
    unsigned sub_08e91d0(void*);
    unsigned sub_08e9780(void*);
    char _0[0x28];
    void* m28;
    void* m30;
};
struct C_9e6e40_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9e6e40_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_9e6e40_7 {
    char _0[0x208];
    C_9e6e40_8* m208;
};
struct C_9e6e40_8 {
    char _0[0x228];
    C_9e6e40_5* m228;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_9e6e40_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_9e6e40::f_9e6e40() {
    C_9e6e40_1* x0_6;
    C_9e6e40_1* x1_2;
    C_9e6e40_1* x1_3;
    C_9e6e40_2 fr0;
    float s0_1 = fr0.sub_001b730(((C_9e6e40_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    C_9e6e40_4* x21_2 = fr0.m8;
    C_9e6e40_5* x20_2 = fr0.m0->m208->m228;
    if (x21_2 && !__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x21_2->v2();
        ((Owner*)x21_2)->__release_weak();
    }
    if (x20_2->m28 != x20_2->m30) {
        C_9e6e40_6* x21_3 = m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x1_2 = &x21_3->mb0;
        } else {
            x1_2 = &data_1cc6e10;
        }
        if ((x20_2->sub_08e9780(x1_2) & 255) == 0) {
            C_9e6e40_6* x21_4 = m80;
            if (x21_4) {
                if (x21_4->me0 != 0) {
                    [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
                }
                x1_3 = &x21_4->mb0;
            } else {
                x1_3 = &data_1cc6e10;
            }
            if (x20_2->sub_08e91d0(x1_3) >> 0 & 1) {
                C_9e6e40_6* x20_3 = m80;
                if (x20_3) {
                    if (x20_3->me0 != 0) {
                        [&]() INLINE noexcept { x20_3->sub_0fb63e0(); }();
                    }
                    x0_6 = &x20_3->mb0;
                } else {
                    x0_6 = &data_1cc6e10;
                }
                Pair pr4 = x0_6->sub_091d1d0();
                m6b0 = (void*)pairA(pr4);
                m6b8 = (unsigned)pairB(pr4);
            }
        }
    }
}
}

namespace at_9e8490 {
struct C_9e8490;
struct C_9e8490_1;
struct C_9e8490_2;
struct C_9e8490 {
    void f_9e8490() noexcept;
    char _0[0x2b0];
    C_9e8490_1* m2b0;
};
struct C_9e8490_1 {
    char _0[0x138];
    C_9e8490_2* m138;
    Owner* m140;
};
struct C_9e8490_2 {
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
void C_9e8490::f_9e8490() noexcept {
    C_9e8490_1* x9_1 = m2b0;
    C_9e8490_2* x0_1 = x9_1->m138;
    Owner* x19_1 = x9_1->m140;
    if (x19_1) {
        x19_1->__add_shared();
        bool x9_4 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x9_4 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
        x19_1->__release_shared();
    } else {
        bool x9_7 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x9_7 != isActive((const void*)x0_1)) {
            x0_1->v10();
        }
    }
}
}

namespace at_9e9330 {
struct C_9e9330;
struct C_9e9330_1;
struct C_9e9330_4;
struct C_9e9330_2;
struct C_9e9330_3;
struct C_9e9330_5;
struct C_9e9330_6;
struct C_9e9330_7;
struct C_9e9330 {
    void f_9e9330() noexcept;
    char _0[0x80];
    C_9e9330_2* m80;
    char _88[0x228];
    C_9e9330_1* m2b0;
    char _2b8[0x3a8];
    V4 m660;
    V4 m670;
    char _680[0x44];
    unsigned m6c4;
};
struct C_9e9330_1 {
    void sub_09e5d50(void*) noexcept;
    char _0[0x1a8];
    C_9e9330_3* m1a8;
    Owner* m1b0;
};
struct C_9e9330_4 {
    V4 m0;
};
struct C_9e9330_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9e9330_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_9e9330_3 {
    char _0[0xf4];
    unsigned char mf4;
};
struct C_9e9330_5 {
    void sub_09e51f0(void*) noexcept;
    C_9e9330_7* m0;
    Owner* m8;
};
struct C_9e9330_6 {
    char _0[0x8];
    Owner* m8;
};
struct C_9e9330_7 {
    char _0[0x1b0];
    V4 m1b0;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern C_9e9330_7 data_16d28f6;
extern C_9e9330_7 data_16dfffb;
extern C_9e9330_4 data_1cc6e10;
void C_9e9330::f_9e9330() noexcept {
    V4 q0_3;
    V4 q0_6;
    V4 q1_7;
    C_9e9330_1* x0_2;
    Owner* x19_2;
    C_9e9330_2* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    C_9e9330_3* x20_4;
    bool x21_1;
    C_9e9330_1* x8_16;
    C_9e9330_4* x8_2;
    C_9e9330_5 fr10;
    C_9e9330_6 fr0;
    x20_1 = m80;
    m6c4 = 0;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    q0_3 = vMix(vSub(m660, x8_2->m0), vOne(0.0f), 0, 4, 2, 3);
    q1_7 = vSqrt(vDots(q0_3, q0_3));
    if (vGet(q1_7, 0) > 1.1920928955078125e-07f) {
        q0_6 = vAnd(vMul(q0_3, vFour(vOne(1.0f / vGet(q1_7, 0)), 0)), vMakeU(0xffffffff, 0xffffffff, 0xffffffff, 0));
    } else {
        q0_6 = vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), *(V4*)&nn::util::Vector3f::ConstantUnitZ);
    }
    m670 = vMul(q0_6, vFour(vOne(vGet(q1_7, 0) + vGet(q1_7, 0)), 0));
    fr10.sub_09e51f0(this);
    x20_2 = fr10.m8;
    fr10.m0->m1b0 = vMake(0.0f, 2.700000047683716f, 0.0f, 0.0f);
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_2 = m2b0;
    fr10.m0 = &data_16d28f6;
    fr10.m8 = (Owner*)4;
    put<25, unsigned long, unsigned, float>(&fr0, x0_2, (unsigned long)&fr10, 1, -1.0f);
    x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr10.m0 = &data_16dfffb;
    fr10.m8 = (Owner*)6;
    m2b0->sub_09e5d50(&fr10);
    x8_16 = m2b0;
    x20_4 = x8_16->m1a8;
    x19_2 = x8_16->m1b0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_4);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        x20_4->mf4 = 0;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9e9860 {
struct C_9e9860;
struct C_9e9860_1;
struct C_9e9860_2;
struct C_9e9860_3;
struct C_9e9860_4;
struct C_9e9860 {
    void f_9e9860(unsigned char p1);
    char _0[0x2b0];
    C_9e9860_3* m2b0;
    char _2b8[0x3b8];
    Wide m670;
    char _680[0x44];
    unsigned m6c4;
};
struct C_9e9860_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9e9860_2 {
    void* m0;
    unsigned long m8;
};
struct C_9e9860_3 {
    void sub_09e5d50(void*);
    char _0[0x1a8];
    C_9e9860_4* m1a8;
    Owner* m1b0;
};
struct C_9e9860_4 {
    char _0[0xf4];
    unsigned char mf4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c4a22;
extern char data_16e36dd;
void C_9e9860::f_9e9860(unsigned char p1) {
    C_9e9860_1 fr10;
    C_9e9860_2 fr0;
    unsigned x8_1 = p1;
    m6c4 = 0;
    if (x8_1 != 2 && x8_1 != 5) {
        put16(m670, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    C_9e9860_3* x0_1 = m2b0;
    fr0.m0 = &data_16e36dd;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, (x8_1 == 2 ? 0.0f : -1.0f));
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16c4a22;
    fr0.m8 = 5;
    m2b0->sub_09e5d50(&fr0);
    C_9e9860_3* x8_7 = m2b0;
    C_9e9860_4* x20_2 = x8_7->m1a8;
    Owner* x19_2 = x8_7->m1b0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        x20_2->mf4 = 0;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9e9b90 {
struct C_9e9b90 {
    void f_9e9b90(unsigned p1);
    char _0[0x6d3];
    unsigned char m6d3;
};
void C_9e9b90::f_9e9b90(unsigned p1) {
    if ((p1 & 255) != 6) {
        m6d3 = 0;
    }
}
}

namespace at_9e9bb0 {
struct C_9e9bb0;
struct C_9e9bb0_1;
struct C_9e9bb0_2;
struct C_9e9bb0_3;
struct C_9e9bb0_4;
struct C_9e9bb0_5;
struct C_9e9bb0_6;
struct C_9e9bb0 {
    void f_9e9bb0();
    char _0[0x80];
    C_9e9bb0_6* m80;
    char _88[0x228];
    C_9e9bb0_4* m2b0;
    char _2b8[0x3a8];
    V4 m660;
};
struct C_9e9bb0_1 {
    void sub_09e51f0(void*);
    C_9e9bb0_3* m0;
    Owner* m8;
};
struct C_9e9bb0_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_9e9bb0_3 {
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
struct C_9e9bb0_4 {
    void sub_09e5d50(void*);
    char _0[0x1a8];
    C_9e9bb0_5* m1a8;
    Owner* m1b0;
};
struct C_9e9bb0_5 {
    char _0[0xf4];
    unsigned char mf4;
};
struct C_9e9bb0_6 {
    V4 sub_09ee5c0();
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern C_9e9bb0_3 data_16b6bbc;
extern C_9e9bb0_3 data_16c4a22;
void C_9e9bb0::f_9e9bb0() {
    C_9e9bb0_1 fr10;
    C_9e9bb0_2 fr0;
    fr10.sub_09e51f0(this);
    Owner* x20_1 = fr10.m8;
    fr10.m0->m1c4 = 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr10.sub_09e51f0(this);
    C_9e9bb0_3* x0_3 = fr10.m0;
    x0_3->v21(0);
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    V4 q0_1 = m80->sub_09ee5c0();
    C_9e9bb0_4* x0_5 = m2b0;
    m660 = q0_1;
    fr10.m0 = &data_16b6bbc;
    fr10.m8 = (Owner*)9;
    put<25, unsigned long, unsigned, float>(&fr0, x0_5, (unsigned long)&fr10, 1, -1.0f);
    Owner* x20_3 = fr0.m8;
    if (x20_3) {
        x20_3->__release_shared();
    }
    fr10.m0 = &data_16c4a22;
    fr10.m8 = (Owner*)5;
    m2b0->sub_09e5d50(&fr10);
    C_9e9bb0_4* x8_12 = m2b0;
    C_9e9bb0_5* x20_4 = x8_12->m1a8;
    Owner* x19_2 = x8_12->m1b0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x21_1 = isAlive((const void*)x20_4);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        x20_4->mf4 = 0;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9e9df0 {
struct C_9e9df0;
struct C_9e9df0_1;
struct C_9e9df0_4;
struct C_9e9df0_2;
struct C_9e9df0_3;
struct C_9e9df0_5;
struct C_9e9df0_6;
struct C_9e9df0_7;
struct C_9e9df0 {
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
    void sub_09e4ce0(unsigned);
    void f_9e9df0();
    char _8[0x38];
    unsigned m40;
    char _44[0x3c];
    C_9e9df0_2* m80;
    char _88[0x228];
    C_9e9df0_6* m2b0;
    char _2b8[0x3a8];
    V4 m660;
};
struct C_9e9df0_1 {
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
struct C_9e9df0_4 {
    V4 m0;
};
struct C_9e9df0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9e9df0_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_9e9df0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9e9df0_5 {
    char _0[0x180];
    V4 m180;
};
struct C_9e9df0_6 {
    char _0[0xe8];
    C_9e9df0_1* me8;
    C_9e9df0_3* mf0;
};
struct C_9e9df0_7 {
    V4 sub_09e51f0(void*, V4);
    C_9e9df0_5* m0;
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_9e9df0_4 data_1cc6e10;
void C_9e9df0::f_9e9df0() {
    V4 q0_2;
    C_9e9df0_1* x0_2;
    unsigned x0_3;
    C_9e9df0_2* x20_1;
    Owner* x20_2;
    C_9e9df0_3* x20_3;
    C_9e9df0_4* x8_2;
    C_9e9df0_5* x8_3;
    C_9e9df0_6* x8_4;
    bool x8_8;
    C_9e9df0_7 fr10;
    x20_1 = m80;
    if (!x20_1) {
        goto L9e9f60;
    }
n1:;
    if (x20_1->me0 != 0) {
        goto L9e9f0c;
    }
L9e9e18:;
    x8_2 = &x20_1->mb0;
L9e9e1c:;
    q0_2 = vSub(m660, x8_2->m0);
    fr10.sub_09e51f0(this, q0_2);
    x8_3 = fr10.m0;
    x20_2 = fr10.m8;
    x8_3->m180 = vAdd(vMul(q0_2, vMake(0.25f, 0.25f, 0.25f, 0.25f)), x8_3->m180);
    if (x20_2) {
        goto n10;
    }
L9e9e58:;
    x8_4 = m2b0;
    x0_2 = x8_4->me8;
    x20_3 = x8_4->mf0;
    if (!x20_3) {
        goto L9e9e78;
    }
n4:;
    ((Owner*)x20_3)->__add_shared();
L9e9e78:;
    {
    auto c4_ = [&]() INLINE {
        if (x20_3) {
            ((Owner*)x20_3)->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_3 = x0_2->v23(0);
    c4.on = false;
    }
    if (x20_3 && !__atomic_fetch_sub((unsigned long*)((char*)x20_3 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n8;
    }
L9e9e90:;
    if (!(x0_3 >> 0 & 1)) {
        goto L9e9ec0;
    }
L9e9e94:;
    sub_09e4ce0(1);
    x8_8 = isActive((const void*)this);
    m40 = m40 & 0xfffffffe;
    if (x8_8 != isActive((const void*)this)) {
        goto L9e9f4c;
    }
L9e9ec0:;
    return;
n8:;
    x20_3->v2();
    ((Owner*)x20_3)->__release_weak();
    if (x0_3 >> 0 & 1) {
        goto L9e9e94;
    }
    goto L9e9ec0;
L9e9f0c:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto L9e9e18;
n10:;
    x20_2->__release_shared();
    goto L9e9e58;
L9e9f4c:;
    [&]() INLINE noexcept { v10(); }();
    goto L9e9ec0;
L9e9f60:;
    x8_2 = &data_1cc6e10;
    goto L9e9e1c;
}
}

namespace at_9e9fc0 {
struct C_9e9fc0_0;
struct C_9e9fc0_1;
struct C_9e9fc0_0 {
    void sub_09e51f0(void*);
    C_9e9fc0_1* m0;
    Owner* m8;
};
struct C_9e9fc0_1 {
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
void f_9e9fc0(void* x0) {
    C_9e9fc0_0 fr0;
    fr0.sub_09e51f0(x0);
    Owner* x20_1 = fr0.m8;
    fr0.m0->m1c4 = 1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.sub_09e51f0(x0);
    fr0.m0->v21(1);
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9ea870 {
struct C_9ea870;
struct C_9ea870_1;
struct C_9ea870_2;
struct C_9ea870_3;
struct C_9ea870_4;
struct C_9ea870 {
    void f_9ea870();
    char _0[0x2b0];
    C_9ea870_3* m2b0;
    char _2b8[0x40c];
    unsigned m6c4;
};
struct C_9ea870_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9ea870_2 {
    void* m0;
    unsigned long m8;
};
struct C_9ea870_3 {
    void sub_09e5d50(void*);
    char _0[0x1a8];
    C_9ea870_4* m1a8;
    Owner* m1b0;
};
struct C_9ea870_4 {
    char _0[0xf4];
    unsigned char mf4;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c4a22;
extern char data_16c4a28;
void C_9ea870::f_9ea870() {
    C_9ea870_1 fr10;
    C_9ea870_2 fr0;
    m6c4 = 0;
    C_9ea870_3* x0_1 = m2b0;
    fr0.m0 = &data_16c4a28;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16c4a22;
    fr0.m8 = 5;
    m2b0->sub_09e5d50(&fr0);
    C_9ea870_3* x8_9 = m2b0;
    C_9ea870_4* x20_2 = x8_9->m1a8;
    Owner* x19_2 = x8_9->m1b0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__add_shared();
    }
    bool x21_1 = isAlive((const void*)x20_2);
    if (x19_2) {
        x19_2->__release_shared();
    }
    if (x21_1) {
        x20_2->mf4 = 0;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9eacd0 {
struct C_9eacd0;
struct C_9eacd0_1;
struct C_9eacd0_2;
struct C_9eacd0_3;
struct C_9eacd0 {
    void sub_09ee180();
    void f_9eacd0();
    char _0[0x2b0];
    C_9eacd0_3* m2b0;
    char _2b8[0x40c];
    unsigned m6c4;
    unsigned m6c8;
    unsigned m6cc;
};
struct C_9eacd0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9eacd0_2 {
    void* m0;
    unsigned long m8;
};
struct C_9eacd0_3 {
    void sub_09e5d50(void*);
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c6668;
extern char data_16dfffb;
void C_9eacd0::f_9eacd0() {
    C_9eacd0_1 fr10;
    C_9eacd0_2 fr0;
    m6c4 = 0;
    m6c8 = 0;
    m6cc = 0;
    C_9eacd0_3* x0_1 = m2b0;
    fr0.m0 = &data_16c6668;
    fr0.m8 = 8;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16dfffb;
    fr0.m8 = 6;
    m2b0->sub_09e5d50(&fr0);
    sub_09ee180();
}
}

namespace at_9eafc0 {
struct C_9eafc0;
struct C_9eafc0_1;
struct C_9eafc0_2;
struct C_9eafc0_3;
struct C_9eafc0_4;
struct C_9eafc0_5;
struct C_9eafc0_6;
struct C_9eafc0_7;
struct C_9eafc0 {
    void f_9eafc0();
    char _0[0x2b0];
    C_9eafc0_6* m2b0;
    char _2b8[0x8];
    C_9eafc0_4* m2c0;
};
struct C_9eafc0_1 {
    void sub_09e51f0(void*);
    void* m0;
    Owner* m8;
};
struct C_9eafc0_2 {
    void sub_09eddf0(void*);
    void* m0;
    Owner* m8;
};
struct C_9eafc0_3 {
    unsigned m0;
    char _4[0x4];
};
struct C_9eafc0_4 {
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
    char _44[0x1c];
    C_9eafc0_5* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_9eafc0_5 {
    void sub_0915ed0(unsigned);
    char _0[0x38];
    unsigned m38;
};
struct C_9eafc0_6 {
    void sub_09e5d50(void*);
    char _0[0x1a8];
    C_9eafc0_7* m1a8;
    Owner* m1b0;
};
struct C_9eafc0_7 {
    char _0[0xf4];
    unsigned char mf4;
};
extern char data_16cea0b;
void C_9eafc0::f_9eafc0() {
    C_9eafc0_1 fr20;
    C_9eafc0_4* x0_1 = m2c0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_9eafc0_4* x20_1 = m2c0;
    C_9eafc0_5* x8_3 = x20_1->m60;
    if (x8_3 && __atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) != 0) {
        C_9eafc0_5* x0_5 = x20_1->m60;
        if (__atomic_load_n(&x0_5->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_5->sub_0915ed0(2);
        }
    }
    x20_1->m170 = x20_1->m168;
    unsigned x8_5 = x20_1->m160;
    x20_1->m80 = 0;
    x20_1->m180 = 0;
    x20_1->m188 = nullptr;
    if (x8_5 != 0) {
        x20_1->m160 = 0;
    }
    fr20.m0 = &data_16cea0b;
    fr20.m8 = (Owner*)6;
    m2b0->sub_09e5d50(&fr20);
    C_9eafc0_6* x8_9 = m2b0;
    C_9eafc0_7* x21_1 = x8_9->m1a8;
    Owner* x20_2 = x8_9->m1b0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_1);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x22_1) {
        x21_1->mf4 = 1;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr20.sub_09e51f0(this);
    void* x8_14 = fr20.m0;
    Owner* x19_2 = fr20.m8;
    if (isAlive(Copy((const void*)x8_14, (Owner*)x19_2))) {
        Owner* x19_3 = fr20.m8;
        C_9eafc0_2 fr10;
        fr10.m0 = fr20.m0;
        fr10.m8 = x19_3;
        if (x19_3) {
            x19_3->__add_shared();
        }
        C_9eafc0_3 fr8;
        fr8.m0 = 448;
        fr10.sub_09eddf0(&fr8);
        if (x19_3) {
            x19_3->__release_shared();
        }
    }
    Owner* x19_4 = fr20.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_9eb390 {
struct Own;
struct C_9eb390;
struct C_9eb390_1;
struct C_9eb390_2;
struct C_9eb390_3;
struct C_9eb390_4;
struct C_9eb390_5;
struct C_9eb390_6;
struct C_9eb390 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void f_9eb390();
    char _8[0xa0];
    unsigned ma8;
    char _ac[0x204];
    C_9eb390_2* m2b0;
    char _2b8[0x8];
    C_9eb390_1* m2c0;
};
struct C_9eb390_1 {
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
    char _44[0x1c];
    C_9eb390_3* m60;
    char _68[0x18];
    unsigned char m80;
    char _81[0xdf];
    unsigned char m160;
    char _161[0x7];
    void* m168;
    void* m170;
    char _178[0x8];
    unsigned m180;
    char _184[0x4];
    void* m188;
};
struct C_9eb390_2 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual unsigned v37();
};
struct C_9eb390_3 {
    void sub_0915ed0(unsigned);
    char _0[0x38];
    unsigned m38;
};
struct C_9eb390_4 {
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
};
struct C_9eb390_5 {
    void sub_09e51f0(void*);
    C_9eb390_4* m0;
    Owner* m8;
};
struct C_9eb390_6 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
void C_9eb390::f_9eb390() {
    C_9eb390_1* x0_2;
    C_9eb390_2* x0_4;
    unsigned x0_5;
    C_9eb390_3* x0_9;
    Owner* x19_2;
    C_9eb390_1* x20_1;
    Owner* x20_2;
    C_9eb390_4* x20_3;
    C_9eb390_4* x8_10;
    unsigned x8_15;
    bool x8_3;
    C_9eb390_3* x8_7;
    unsigned x8_9;
    C_9eb390_5 fr10;
    C_9eb390_6 fr0;
    if (v44() >> 0 & 1) {
        x0_2 = m2c0;
        x8_3 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_3 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        x20_1 = m2c0;
        x8_7 = x20_1->m60;
        if (x8_7 && __atomic_load_n(&x8_7->m38, __ATOMIC_ACQUIRE) != 0) {
            x0_9 = x20_1->m60;
            if (__atomic_load_n(&x0_9->m38, __ATOMIC_ACQUIRE) != 0) {
                x0_9->sub_0915ed0(2);
            }
        }
        x20_1->m170 = x20_1->m168;
        x8_9 = x20_1->m160;
        x20_1->m80 = 0;
        x20_1->m180 = 0;
        x20_1->m188 = nullptr;
        if (x8_9 != 0) {
            x20_1->m160 = 0;
        }
    }
    fr10.sub_09e51f0(this);
    x8_10 = fr10.m0;
    x20_2 = fr10.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_10, (Owner*)x20_2))) {
        x0_4 = m2b0;
        x20_3 = fr10.m0;
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_4e = fr10.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_5 = x0_4->v37();
        c3.on = false;
        }
        x8_15 = ma8;
        fr0.m0 = x0_5;
        fr0.m4 = x8_15;
        fr0.m8 = nullptr;
        x20_3->v18(&fr0);
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_9eb5b0 {
struct C_9eb5b0;
struct C_9eb5b0_1;
struct C_9eb5b0_2;
struct C_9eb5b0_3;
struct C_9eb5b0 {
    float sub_09edc30();
    void f_9eb5b0();
    char _0[0x2b0];
    C_9eb5b0_3* m2b0;
};
struct C_9eb5b0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9eb5b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_9eb5b0_3 {
    void sub_09e5d50(void*);
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c8099;
extern char data_16cea0b;
void C_9eb5b0::f_9eb5b0() {
    C_9eb5b0_1 fr10;
    C_9eb5b0_2 fr0;
    sub_09edc30();
    C_9eb5b0_3* x0_1 = m2b0;
    fr0.m0 = &data_16c8099;
    fr0.m8 = 11;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16cea0b;
    fr0.m8 = 6;
    m2b0->sub_09e5d50(&fr0);
}
}

namespace at_9eb670 {
struct C_9eb670_1;
struct C_9eb670;
struct C_9eb670_1 {
    void sub_09e5610(unsigned);
};
struct C_9eb670 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void sub_09ec790();
    void f_9eb670();
    char _8[0x2e8];
    C_9eb670_1 m2f0;
};
void C_9eb670::f_9eb670() {
    sub_09ec790();
    if (v44() >> 0 & 1) {
        m2f0.sub_09e5610(11);
        return;
    }
}
}

namespace at_9eb6c0 {
struct C_9eb6c0 {
    void sub_09ec600();
    void f_9eb6c0(unsigned p1);
};
void C_9eb6c0::f_9eb6c0(unsigned p1) {
    if ((p1 & 255) == 11) {
        return;
    }
    sub_09ec600();
}
}

namespace at_9eb6e0 {
struct C_9eb6e0;
struct C_9eb6e0_1;
struct C_9eb6e0_2;
struct C_9eb6e0_3;
struct C_9eb6e0_4;
struct C_9eb6e0 {
    float sub_09edc30();
    void f_9eb6e0();
    char _0[0x80];
    C_9eb6e0_3* m80;
    char _88[0x228];
    C_9eb6e0_4* m2b0;
};
struct C_9eb6e0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9eb6e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_9eb6e0_3 {
    void sub_0fb73c0(void*);
};
struct C_9eb6e0_4 {
    void sub_09e5d50(void*);
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c4a22;
extern char data_16d0a95;
void C_9eb6e0::f_9eb6e0() {
    C_9eb6e0_1 fr10;
    C_9eb6e0_2 fr0;
    C_9eb6e0_3* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb73c0(&nn::util::Quaternion::ConstantIdentity);
    }
    sub_09edc30();
    C_9eb6e0_4* x0_3 = m2b0;
    fr0.m0 = &data_16d0a95;
    fr0.m8 = 12;
    put<25, unsigned long, unsigned, float>(&fr10, x0_3, (unsigned long)&fr0, 0, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16c4a22;
    fr0.m8 = 5;
    m2b0->sub_09e5d50(&fr0);
}
}

namespace at_9eb7b0 {
struct C_9eb7b0_4;
struct C_9eb7b0;
struct C_9eb7b0_1;
struct C_9eb7b0_2;
struct C_9eb7b0_3;
struct C_9eb7b0_4 {
    void sub_09e5610(unsigned);
};
struct C_9eb7b0 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void sub_09ec790();
    void f_9eb7b0();
    char _8[0x2a8];
    C_9eb7b0_3* m2b0;
    char _2b8[0x38];
    C_9eb7b0_4 m2f0;
};
struct C_9eb7b0_1 {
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
struct C_9eb7b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9eb7b0_3 {
    char _0[0xe8];
    C_9eb7b0_1* me8;
    C_9eb7b0_2* mf0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_9eb7b0::f_9eb7b0() {
    C_9eb7b0_1* x0_1;
    unsigned x0_2;
    C_9eb7b0_2* x19_1;
    C_9eb7b0_3* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    sub_09ec790();
    x8_1 = m2b0;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (!x19_1) {
        goto L9eb7e8;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
L9eb7e8:;
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n5;
    }
L9eb800:;
    if (!(x0_2 >> 0 & 1)) {
        goto L9eb864;
    }
L9eb804:;
    if (!(v44() >> 0 & 1)) {
        goto L9eb864;
    }
n4:;
    m2f0.sub_09e5610(11);
    return;
n5:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x0_2 >> 0 & 1) {
        goto L9eb804;
    }
L9eb864:;
}
}

namespace at_9eb8e0 {
struct C_9eb8e0;
struct C_9eb8e0_1;
struct C_9eb8e0_2;
struct C_9eb8e0 {
    void f_9eb8e0();
    char _0[0x2b0];
    void* m2b0;
};
struct C_9eb8e0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9eb8e0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16c8099;
void C_9eb8e0::f_9eb8e0() {
    C_9eb8e0_1 fr10;
    C_9eb8e0_2 fr0;
    void* x0_1 = m2b0;
    fr0.m0 = &data_16c8099;
    fr0.m8 = 11;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9ebec0 {
struct C_9ebec0 {
    void sub_09ec600();
    void f_9ebec0(unsigned p1);
};
void C_9ebec0::f_9ebec0(unsigned p1) {
    if ((p1 & 254) == 12) {
        return;
    }
    sub_09ec600();
}
}

namespace at_9ebee0 {
struct C_9ebee0;
struct C_9ebee0_1;
struct C_9ebee0_2;
struct C_9ebee0_3;
struct C_9ebee0 {
    void f_9ebee0();
    char _0[0x2b0];
    C_9ebee0_3* m2b0;
};
struct C_9ebee0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9ebee0_2 {
    void* m0;
    unsigned long m8;
};
struct C_9ebee0_3 {
    void sub_09e5d50(void*);
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16bd7fe;
extern char data_16d8e8a;
void C_9ebee0::f_9ebee0() {
    C_9ebee0_1 fr10;
    C_9ebee0_2 fr0;
    C_9ebee0_3* x0_1 = m2b0;
    fr0.m0 = &data_16bd7fe;
    fr0.m8 = 12;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16d8e8a;
    fr0.m8 = 12;
    m2b0->sub_09e5d50(&fr0);
}
}

namespace at_9ebfa0 {
struct C_9ebfa0_4;
struct C_9ebfa0;
struct C_9ebfa0_1;
struct C_9ebfa0_2;
struct C_9ebfa0_3;
struct C_9ebfa0_4 {
    void sub_09e5610(unsigned);
};
struct C_9ebfa0 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void f_9ebfa0();
    char _8[0x2a8];
    C_9ebfa0_3* m2b0;
    char _2b8[0x38];
    C_9ebfa0_4 m2f0;
};
struct C_9ebfa0_1 {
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
struct C_9ebfa0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9ebfa0_3 {
    char _0[0xe8];
    C_9ebfa0_1* me8;
    C_9ebfa0_2* mf0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_9ebfa0::f_9ebfa0() {
    C_9ebfa0_1* x0_1;
    unsigned x0_2;
    C_9ebfa0_2* x19_1;
    C_9ebfa0_3* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m2b0;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (!x19_1) {
        goto L9ebfd4;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
L9ebfd4:;
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n5;
    }
L9ebfec:;
    if (!(x0_2 >> 0 & 1)) {
        goto L9ec050;
    }
L9ebff0:;
    if (!(v44() >> 0 & 1)) {
        goto L9ec050;
    }
n4:;
    m2f0.sub_09e5610(0);
    return;
n5:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x0_2 >> 0 & 1) {
        goto L9ebff0;
    }
L9ec050:;
}
}

namespace at_9ec0b0 {
struct C_9ec0b0;
struct C_9ec0b0_1;
struct C_9ec0b0_2;
struct C_9ec0b0_3;
struct C_9ec0b0 {
    void f_9ec0b0();
    char _0[0x2b0];
    C_9ec0b0_3* m2b0;
};
struct C_9ec0b0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_9ec0b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_9ec0b0_3 {
    void sub_09e5d50(void*);
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16cea0b;
extern char data_16e7031;
void C_9ec0b0::f_9ec0b0() {
    C_9ec0b0_1 fr10;
    C_9ec0b0_2 fr0;
    C_9ec0b0_3* x0_1 = m2b0;
    fr0.m0 = &data_16e7031;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, -1.0f);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_16cea0b;
    fr0.m8 = 6;
    m2b0->sub_09e5d50(&fr0);
}
}

namespace at_9ec170 {
struct C_9ec170_1;
struct C_9ec170;
struct C_9ec170_1 {
    void sub_09e5610(unsigned);
};
struct C_9ec170 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44();
    void f_9ec170();
    char _8[0x2e8];
    C_9ec170_1 m2f0;
};
void C_9ec170::f_9ec170() {
    if (v44() >> 0 & 1) {
        m2f0.sub_09e5610(0);
        return;
    }
}
}

namespace at_9ec540 {
struct Own;
struct C_9ec540;
struct C_9ec540_1;
struct C_9ec540_2;
struct C_9ec540 {
    void f_9ec540();
    char _0[0x8];
    C_9ec540_1* m8;
    void* m10;
    C_9ec540_2* m18;
};
struct C_9ec540_1 {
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
};
struct C_9ec540_2 {
    char _0[0x58];
    unsigned char m58;
};
void C_9ec540::f_9ec540() {
    C_9ec540_1* x8_1 = m8;
    void* x20_1 = m10;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_9ec540_1* x0_1 = m8;
        x0_1->v18();
        m18->m58 = 1;
    }
}
}

namespace at_9ee5c0 {
struct C_9ee5c0_0;
struct C_9ee5c0_1;
struct C_9ee5c0_2;
struct C_9ee5c0_0 {
    Pair sub_091d1d0() noexcept;
};
struct C_9ee5c0_1 {
    V4 sub_091d300() noexcept;
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_9ee5c0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9ee5c0_0 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_9ee5c0_0 data_1cc6e10;
V4 f_9ee5c0(C_9ee5c0_2* x0) noexcept {
    C_9ee5c0_0* x0_2;
    C_9ee5c0_1 fr0;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x0_2 = &x0->mb0;
    } else {
        x0_2 = &data_1cc6e10;
    }
    Pair pr1 = x0_2->sub_091d1d0();
    fr0.m0 = (void*)pairA(pr1);
    fr0.m8 = (unsigned)pairB(pr1);
    return fr0.sub_091d300();
}
}

namespace at_9ee950 {
struct C_9ee950;
struct C_9ee950_1;
struct C_9ee950_2;
struct C_9ee950_3;
struct C_9ee950_4;
struct C_9ee950_10;
struct C_9ee950_5;
struct C_9ee950_6;
struct C_9ee950_7;
struct C_9ee950_8;
struct C_9ee950_9;
struct C_9ee950 {
    bool f_9ee950(void* x1) noexcept;
    char _0[0x80];
    C_9ee950_5* m80;
    char _88[0x20];
    unsigned ma8;
    char _ac[0x204];
    C_9ee950_2* m2b0;
};
struct C_9ee950_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_9ee950_2 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual unsigned v37();
};
struct C_9ee950_3 {
    bool sub_10cda90(void*, void*, void*, void*, float) noexcept;
};
struct C_9ee950_4 {
    C_9ee950_3* m0;
};
struct C_9ee950_10 {
};
struct C_9ee950_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9ee950_10 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_9ee950_6 {
    V4 m0;
};
struct C_9ee950_7 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_9ee950_8 {
    void* m0;
};
struct C_9ee950_9 {
    Owner* m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1cc6e10;
extern __attribute__((aligned(8))) C_9ee950_8 data_1ccf6b0;
extern __attribute__((aligned(8))) C_9ee950_9 data_1ccf6b8;
extern C_9ee950_4 data_1ccf6c8;
bool C_9ee950::f_9ee950(void* x1) noexcept {
    Owner* x0_1;
    C_9ee950_1* x0_2;
    C_9ee950_2* x0_3;
    unsigned x0_4;
    bool x0_6;
    C_9ee950_3* x21_1;
    C_9ee950_4* x23_1;
    C_9ee950_5* x23_2;
    void* x2_1;
    unsigned x8_11;
    void* x8_3;
    C_9ee950_6 fr10;
    C_9ee950_7 fr0;
    x0_1 = data_1ccf6b8.m0;
    if (x0_1) {
        x0_2 = (C_9ee950_1*)x0_1->lock();
        if (x0_2) {
            x8_3 = data_1ccf6b0.m0;
            x23_1 = (C_9ee950_4*)(!x8_3 ? (char*)&data_1ccf6c8 : (char*)((char*)x8_3 + 56));
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                if (x23_1->m0) {
L9ee9c4:;
                    x0_3 = m2b0;
                    x0_4 = x0_3->v37();
                    x21_1 = x23_1->m0;
                    x23_2 = m80;
                    if (x23_2) {
                        if (x23_2->me0 != 0) {
                            x23_2->sub_0fb63e0();
                        }
                        x2_1 = &x23_2->mb0;
                    } else {
                        x2_1 = &data_1cc6e10;
                    }
                    fr10.m0 = vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), *(V4*)&nn::util::Vector3f::ConstantUnitY);
                    x8_11 = ma8;
                    fr0.m0 = x0_4;
                    fr0.m4 = x8_11;
                    fr0.m8 = nullptr;
                    x0_6 = x21_1->sub_10cda90(x1, x2_1, &fr10, &fr0, 0.25f);
                } else {
L9eea74:;
                    x0_6 = 0;
                }
            } else {
                x0_2->v2();
                ((Owner*)x0_2)->__release_weak();
                if (!x23_1->m0) {
                    goto L9eea74;
                }
                goto L9ee9c4;
            }
        } else {
L9eea88:;
            x23_1 = &data_1ccf6c8;
            if (!x23_1->m0) {
                goto L9eea74;
            }
            goto L9ee9c4;
        }
    } else {
        goto L9eea88;
    }
    return x0_6;
}
}

namespace at_9ef230 {
struct C_9ef230;
struct C_9ef230_1;
struct C_9ef230 {
    void f_9ef230();
    char _0[0x8];
    C_9ef230_1* m8;
};
struct C_9ef230_1 {
    char _0[0x6d4];
    unsigned char m6d4;
};
void C_9ef230::f_9ef230() {
    m8->m6d4 = 0;
}
}

namespace at_9ef2d0 {
struct C_9ef2d0;
struct C_9ef2d0_1;
struct C_9ef2d0 {
    void f_9ef2d0();
    char _0[0x8];
    C_9ef2d0_1* m8;
};
struct C_9ef2d0_1 {
    char _0[0x6d4];
    unsigned char m6d4;
    unsigned char m6d5;
    char _6d6[0x2];
    unsigned m6d8;
};
void C_9ef2d0::f_9ef2d0() {
    C_9ef2d0_1* x8_1 = m8;
    unsigned x10_1 = x8_1->m6d8;
    x8_1->m6d4 = 1;
    if ((int)x10_1 >= 1) {
        x8_1->m6d5 = 1;
    }
}
}

namespace at_9ef530 {
struct C_9ef530;
struct C_9ef530_1;
struct C_9ef530_2;
struct C_9ef530 {
    void f_9ef530(C_9ef530_2* x1);
    char _0[0x8];
    C_9ef530_1* m8;
};
struct C_9ef530_1 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual unsigned v44(void*);
    char _8[0x6c0];
    float m6c8;
    float m6cc;
};
struct C_9ef530_2 {
    unsigned char m0;
};
void C_9ef530::f_9ef530(C_9ef530_2* x1) {
    unsigned x20_1 = x1->m0;
    unsigned x0_2 = m8->v44(x1);
    if (x20_1 == 0 && x0_2 >> 0 & 1) {
        C_9ef530_1* x8_3 = m8;
        if (!(x8_3->m6cc > 0.0f)) {
            x8_3->m6c8 = 2.0f;
        }
    }
}
}

namespace at_9effb0 {
struct C_9effb0 {
    void sub_0946ae0();
    void f_9effb0();
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    void* m300;
    Owner* m308;
    void* m310;
    Owner* m318;
};
void C_9effb0::f_9effb0() {
    Owner* x20_1 = m2f8;
    m2f0 = nullptr;
    m2f8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2e8;
    m2e0 = nullptr;
    m2e8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m308;
    m300 = nullptr;
    m308 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m318;
    m310 = nullptr;
    m318 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    sub_0946ae0();
}
}

}
// family 0x09e3a50 _ZN3per9at_9e3a508C_9e3a508f_9e3a50Ev
// family 0x09e3a70 _ZN3per9at_9e3a708C_9e3a708f_9e3a70EmPv
// family 0x09e6e40 _ZN3per9at_9e6e408C_9e6e408f_9e6e40Ev
// family 0x09e8490 _ZN3per9at_9e84908C_9e84908f_9e8490Ev
// family 0x09e9330 _ZN3per9at_9e93308C_9e93308f_9e9330Ev
// family 0x09e9860 _ZN3per9at_9e98608C_9e98608f_9e9860Eh
// family 0x09e9b90 _ZN3per9at_9e9b908C_9e9b908f_9e9b90Ej
// family 0x09e9bb0 _ZN3per9at_9e9bb08C_9e9bb08f_9e9bb0Ev
// family 0x09e9df0 _ZN3per9at_9e9df08C_9e9df08f_9e9df0Ev
// family 0x09e9fc0 _ZN3per9at_9e9fc08f_9e9fc0EPv
// family 0x09ea870 _ZN3per9at_9ea8708C_9ea8708f_9ea870Ev
// family 0x09eacd0 _ZN3per9at_9eacd08C_9eacd08f_9eacd0Ev
// family 0x09eafc0 _ZN3per9at_9eafc08C_9eafc08f_9eafc0Ev
// family 0x09eb390 _ZN3per9at_9eb3908C_9eb3908f_9eb390Ev
// family 0x09eb5b0 _ZN3per9at_9eb5b08C_9eb5b08f_9eb5b0Ev
// family 0x09eb670 _ZN3per9at_9eb6708C_9eb6708f_9eb670Ev
// family 0x09eb6c0 _ZN3per9at_9eb6c08C_9eb6c08f_9eb6c0Ej
// family 0x09eb6e0 _ZN3per9at_9eb6e08C_9eb6e08f_9eb6e0Ev
// family 0x09eb7b0 _ZN3per9at_9eb7b08C_9eb7b08f_9eb7b0Ev
// family 0x09eb8e0 _ZN3per9at_9eb8e08C_9eb8e08f_9eb8e0Ev
// family 0x09ebec0 _ZN3per9at_9ebec08C_9ebec08f_9ebec0Ej
// family 0x09ebee0 _ZN3per9at_9ebee08C_9ebee08f_9ebee0Ev
// family 0x09ebfa0 _ZN3per9at_9ebfa08C_9ebfa08f_9ebfa0Ev
// family 0x09ec0b0 _ZN3per9at_9ec0b08C_9ec0b08f_9ec0b0Ev
// family 0x09ec170 _ZN3per9at_9ec1708C_9ec1708f_9ec170Ev
// family 0x09ec540 _ZN3per9at_9ec5408C_9ec5408f_9ec540Ev
// family 0x09ee5c0 _ZN3per9at_9ee5c08f_9ee5c0EPNS0_10C_9ee5c0_2E
// family 0x09ee950 _ZN3per9at_9ee9508C_9ee9508f_9ee950EPv
// family 0x09ef230 _ZN3per9at_9ef2308C_9ef2308f_9ef230Ev
// family 0x09ef2d0 _ZN3per9at_9ef2d08C_9ef2d08f_9ef2d0Ev
// family 0x09ef530 _ZN3per9at_9ef5308C_9ef5308f_9ef530EPNS0_10C_9ef530_2E
// family 0x09effb0 _ZN3per9at_9effb08C_9effb08f_9effb0Ev
