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
#include "actor/steps.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_692fa0 {
struct C_692fa0_0;
struct C_692fa0_1;
struct C_692fa0_2;
struct C_692fa0_8;
struct C_692fa0_3;
struct C_692fa0_10;
struct C_692fa0_9;
struct C_692fa0_4;
struct C_692fa0_5;
struct C_692fa0_6;
struct C_692fa0_7;
struct C_692fa0_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_692fa0_3* m0;
    C_692fa0_4* m8;
    char _10[0x10];
    C_692fa0_6* m20;
    char _28[0x8];
};
struct C_692fa0_1 {
    void* m0;
    unsigned long m8;
};
struct C_692fa0_2 {
    C_692fa0_3* m0;
    C_692fa0_4* m8;
    char _10[0x10];
    C_692fa0_5* m20;
    char _28[0x8];
};
struct C_692fa0_8 {
};
struct C_692fa0_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_692fa0_8 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
    unsigned char mcf;
    unsigned char md0;
    unsigned char md1;
    unsigned char md2;
    unsigned char md3;
    unsigned char md4;
    unsigned char md5;
    unsigned char md6;
    unsigned char md7;
    unsigned char md8;
    unsigned char md9;
};
struct C_692fa0_10 {
};
struct C_692fa0_9 {
};
struct C_692fa0_4 {
    char _0[0x840];
    C_692fa0_9 m840;
    char _841[0xbcf];
    C_692fa0_10 m1410;
    char _1411[0x15f];
    void* m1570;
    Owner* m1578;
    char _1580[0x80];
    C_692fa0_3* m1600;
    C_692fa0_4* m1608;
};
struct C_692fa0_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_692fa0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_692fa0_7 {
    C_692fa0_3* m0;
    C_692fa0_4* m8;
};
void sub_0693fb0(void*, void*, void*);
void sub_0694de0(void*, void*);
extern C_692fa0_3 data_16bd37f;
extern char data_16e341d;
extern char data_16f6224;
extern C_692fa0_3 data_1ba9b80;
void f_692fa0(C_692fa0_4* x0, C_692fa0_7* x1) {
    C_692fa0_0 fr40;
    C_692fa0_1 fr30;
    C_692fa0_2 fr0;
    fr30.m0 = &data_16e341d;
    fr30.m8 = 22;
    fr40.sub_0169080(x0, &fr30, &data_16f6224);
    C_692fa0_3* x8_2 = fr40.m0;
    C_692fa0_4* x9_3 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_692fa0_4* x21_1 = x0->m1608;
    x0->m1600 = x8_2;
    x0->m1608 = x9_3;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    C_692fa0_4* x21_2 = fr40.m8;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
    C_692fa0_3* x8_3 = x0->m1600;
    x8_3->md1 = 4;
    unsigned x9_5 = x8_3->mca;
    x8_3->mca = x9_5 & 0xfffffff7;
    C_692fa0_3* x8_4 = x0->m1600;
    x8_4->md6 = 5;
    unsigned x9_8 = x8_4->mca;
    x8_4->mca = x9_8 & 0xfffffeff;
    C_692fa0_3* x8_5 = x0->m1600;
    x8_5->md4 = 6;
    unsigned x9_11 = x8_5->mca;
    x8_5->mca = x9_11 & 0xffffffbf;
    C_692fa0_3* x8_6 = x0->m1600;
    x8_6->md9 = 7;
    unsigned x9_14 = x8_6->mca;
    x8_6->mca = x9_14 & 0xfffff7ff;
    C_692fa0_3* x8_7 = x0->m1600;
    x8_7->md5 = 8;
    unsigned x9_17 = x8_7->mca;
    x8_7->mca = x9_17 & 0xffffff7f;
    C_692fa0_3* x8_8 = x0->m1600;
    x8_8->md0 = 9;
    unsigned x9_20 = x8_8->mca;
    x8_8->mca = x9_20 & 0xfffffffb;
    C_692fa0_3* x8_9 = x0->m1600;
    x8_9->md7 = 10;
    unsigned x9_23 = x8_9->mca;
    x8_9->mca = x9_23 & 0xfffffdff;
    C_692fa0_3* x8_10 = x0->m1600;
    x8_10->md2 = 11;
    unsigned x9_26 = x8_10->mca;
    x8_10->mca = x9_26 & 0xffffffef;
    C_692fa0_3* x8_11 = x0->m1600;
    x8_11->md3 = 12;
    unsigned x9_29 = x8_11->mca;
    x8_11->mca = x9_29 & 0xffffffdf;
    C_692fa0_3* x8_12 = x0->m1600;
    x8_12->mcf = 13;
    unsigned x9_32 = x8_12->mca;
    x8_12->mca = x9_32 & 0xfffffffd;
    C_692fa0_3* x8_13 = x0->m1600;
    x8_13->md8 = 14;
    unsigned x9_35 = x8_13->mca;
    x8_13->mca = x9_35 & 0xfffffbff;
    C_692fa0_3* x8_14 = x0->m1600;
    fr0.m0 = &data_1ba9b80;
    fr0.m8 = x0;
    fr0.m20 = (C_692fa0_5*)&fr0;
    fr40.m20 = (C_692fa0_6*)&fr40;
    fr40.m0 = &data_1ba9b80;
    fr40.m8 = x0;
    fr40.sub_0169730(&x8_14->m80);
    C_692fa0_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_692fa0_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_692fa0_3* x8_20 = x0->m1600;
    void* x10_2 = x0->m1570;
    Owner* x9_39 = x0->m1578;
    if (x9_39) {
        x9_39->__add_shared();
    }
    Owner* x21_4 = x8_20->m60;
    x8_20->m58 = x10_2;
    x8_20->m60 = x9_39;
    if (x21_4) {
        x21_4->__release_shared();
    }
    fr40.m0 = &data_16bd37f;
    fr40.m8 = (C_692fa0_4*)13;
    sub_0693fb0(x0, &fr40, &x0->m1410);
    C_692fa0_3* x8_24 = x1->m0;
    C_692fa0_4* x20_2 = x1->m8;
    fr40.m0 = x8_24;
    fr40.m8 = x20_2;
    if (x20_2) {
        ((Owner*)x20_2)->__add_weak();
        sub_0694de0(&x0->m840, &fr40);
        ((Owner*)x20_2)->__release_weak();
    } else {
        sub_0694de0(&x0->m840, &fr40);
    }
}
}

namespace at_694de0 {
struct C_694de0_0;
struct C_694de0_1;
struct C_694de0_2;
struct C_694de0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_694de0_1* m20;
    char _28[0x8];
};
struct C_694de0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_694de0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1ba9bc8;
void f_694de0(void* x0, C_694de0_2* x1) {
    C_694de0_0 fr0;
    void* x9_1 = x1->m0;
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = nullptr;
    fr0.m0 = &data_1ba9bc8;
    fr0.m8 = x9_1;
    fr0.m10 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m20 = (C_694de0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_694de0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_695000 {
struct C_695000_0;
struct C_695000_1;
struct C_695000_0 {
    char _0[0x1640];
    void* m1640;
};
struct C_695000_1 {
    C_695000_0* m0;
    Owner* m8;
};
void sub_00f0980(void*);
void sub_068ce00(void*) noexcept;
LOCAL void f_695000(C_695000_1* x0) {
    Owner* x0_1;
    Owner* x19_1;
    C_695000_0* x20_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_068ce00(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_00f0980(x20_2->m1640);
        cw.on = false;
    }
    sub_068ce00(x19_1);
}
}

namespace at_695140 {
struct C_695140;
struct C_695140_1;
struct C_695140_2;
struct C_695140_3;
struct C_695140 {
    void f_695140(C_695140_2* x1, C_695140_3* x2);
    char _0[0x8];
    C_695140_1* m8;
};
struct C_695140_1 {
    void sub_0695150(unsigned, unsigned);
};
struct C_695140_2 {
    unsigned char m0;
};
struct C_695140_3 {
    unsigned char m0;
};
void C_695140::f_695140(C_695140_2* x1, C_695140_3* x2) {
    C_695140_1* x0_1 = m8;
    unsigned long x2_1 = x2->m0;
    x0_1->sub_0695150(x1->m0, (unsigned)x2_1);
}
}

namespace at_695150 {
struct C_695150_1;
struct C_695150;
struct C_695150_1 {
    void sub_068f430(unsigned);
};
struct C_695150 {
    void f_695150(unsigned p1, unsigned p2);
    char _0[0xff0];
    C_695150_1 mff0;
};
void C_695150::f_695150(unsigned p1, unsigned p2) {
    if ((p1 & 255) == 6) {
        mff0.sub_068f430(2);
        return;
    }
    mff0.sub_068f430(p2);
}
}

namespace at_695170 {
struct C_695170;
struct C_695170_1;
struct C_695170_2;
struct C_695170 {
    void sub_0695a70(unsigned, float);
    void f_695170();
    char _0[0x14e0];
    C_695170_1* m14e0;
    char _14e8[0x78];
    void* m1560;
    Owner* m1568;
};
struct C_695170_1 {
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
struct C_695170_2 {
    void* m0;
    Owner* m8;
};
void C_695170::f_695170() {
    C_695170_1* x0_1;
    Owner* x19_2;
    Owner* x8_2;
    C_695170_2 fr0;
    sub_0695a70(7, 0.0f);
    x0_1 = m14e0;
    fr0.m0 = m1560;
    x8_2 = m1568;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v18(&fr0, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_695270 {
struct C_695270_1;
struct C_695270;
struct C_695270_2;
struct C_695270_1 {
    void sub_068f430(unsigned);
};
struct C_695270 {
    void f_695270();
    char _0[0xff0];
    C_695270_1 mff0;
    char _ff1[0x41f];
    C_695270_2* m1410;
};
struct C_695270_2 {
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
    virtual unsigned v32();
};
void C_695270::f_695270() {
    if (m1410->v32() >> 0 & 1) {
        mff0.sub_068f430(1);
        return;
    }
}
}

namespace at_695540 {
struct Own;
struct C_695540_9;
struct C_695540;
struct C_695540_1;
struct C_695540_2;
struct C_695540_5;
struct C_695540_3;
struct C_695540_4;
struct C_695540_6;
struct C_695540_7;
struct C_695540_8;
struct C_695540_10;
struct C_695540_9 {
    void sub_068f430(unsigned);
};
struct C_695540 {
    unsigned sub_0696900();
    void f_695540();
    char _0[0x80];
    C_695540_4* m80;
    char _88[0xf68];
    C_695540_9 mff0;
    char _ff1[0x3a3];
    short m1394;
    short m1396;
    char _1398[0x8];
    V4 m13a0;
    void* m13b0;
    void* m13b8;
    char _13c0[0x250];
    void* m1610;
    char _1618[0x38];
    C_695540_10* m1650;
};
struct C_695540_1 {
    char _0[0x4b8];
    C_695540_2* m4b8;
    Owner* m4c0;
};
struct C_695540_2 {
    char _0[0x80];
    C_695540_3* m80;
};
struct C_695540_5 {
    void* m0;
    void* m8;
};
struct C_695540_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_695540_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_695540_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_695540_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_695540_6 {
    V4 m0;
};
struct C_695540_7 {
    char _0[0x8];
};
struct C_695540_8 {
    float m0;
};
struct C_695540_10 {
    char _0[0x204];
    float m204;
};
void sub_0007370();
void sub_001bcf0();
void lib_placedv_26(void*, void*, void*, float) __asm__("placedv:26");
extern C_695540_5 data_1cc6e10;
extern C_695540_8 data_1cc6e80;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_695540::f_695540() {
    V4 q0_11;
    V4 q0_3;
    V4 q0_7;
    V4 q1_12;
    V4 q1_5;
    V4 q2_10;
    V4 q2_4;
    V4 q3_1;
    V4 q3_2;
    V4 q3_4;
    V4 q3_5;
    float s1_18;
    float s2_13;
    void* x0_3;
    C_695540_1* x20_1;
    Owner* x20_2;
    C_695540_2* x21_2;
    C_695540_3* x21_3;
    C_695540_4* x21_4;
    bool x22_1;
    C_695540_5* x8_5;
    C_695540_5* x8_8;
    C_695540_6 fr10;
    C_695540_7 fr8;
    x20_1 = (C_695540_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x22_1 = isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2));
    if (x22_1 && sub_0696900() >> 0 & 1) {
        x21_3 = x21_2->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x8_5 = &x21_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        m13b8 = x8_5->m8;
        m13b0 = x8_5->m0;
    }
    x21_4 = m80;
    if (x21_4) {
        if (x21_4->me0 != 0) {
            [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
        }
        x8_8 = &x21_4->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    q0_3 = vMix(vSub(*(V4*)((char*)this + 5040), *(V4*)x8_8), vOne(0.0f), 0, 4, 2, 3);
    q1_5 = vDot(q0_3, q0_3);
    if (vGet(q1_5, 0) < 4.0f) {
        q2_4 = vMix(q1_5, q1_5, 0, 1, 4, 5);
        q3_1 = vRsqrte(q2_4);
        q3_2 = vMul(q3_1, vRsqrts(q3_1, vMul(q2_4, q3_1)));
        q0_3 = vAnd(vMul(q0_3, vMul(q3_2, vRsqrts(q3_2, vMul(q2_4, q3_2)))), vNot(vEq(q2_4, vMake(0.0f, 0.0f, 0.0f, 0.0f))));
        if (vGet(q1_5, 0) != 0.0f) {
            q0_3 = vMul(q0_3, vMake(4.0f, 4.0f, 4.0f, 4.0f));
        }
    }
    q0_7 = vMul(vAdd(m13a0, vMul(q0_3, vAllU(1034147594))), vAllU(1065185444));
    m13a0 = q0_7;
    q1_12 = vDot(q0_7, q0_7);
    if (vGet(q1_12, 0) > 225.0f) {
        q2_10 = vMix(q1_12, q1_12, 0, 1, 4, 5);
        q3_4 = vRsqrte(q2_10);
        q3_5 = vMul(q3_4, vRsqrts(q3_4, vMul(q2_10, q3_4)));
        q0_7 = vAnd(vMul(q0_7, vMul(q3_5, vRsqrts(q3_5, vMul(q2_10, q3_5)))), vNot(vEq(q2_10, vMake(0.0f, 0.0f, 0.0f, 0.0f))));
        m13a0 = q0_7;
        if (vGet(q1_12, 0) != 0.0f) {
            q0_7 = vMul(q0_7, vMake(15.0f, 15.0f, 15.0f, 15.0f));
            m13a0 = q0_7;
        }
    }
    x0_3 = m1610;
    fr10.m0 = vMul(q0_7, vDup(vOne(data_1cc6e80.m0), 0));
    {
    auto c11_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    put<26, unsigned long, float>(&fr8, x0_3, (unsigned long)&fr10, 0.0f);
    c11.on = false;
    }
    if ((int)m1394 >= (int)m1396) {
        mff0.sub_068f430(2);
    }
    q0_11 = m13a0;
    s2_13 = vGet(vSqrt(vDots(q0_11, q0_11)), 0) / 15.0f * 1.2000000476837158f;
    s1_18 = 0.800000011920929f;
    if (!(s2_13 < s1_18)) {
        s1_18 = s2_13;
        if (s2_13 > 1.2000000476837158f) {
            s1_18 = 1.2000000476837158f;
        }
    }
    m1650->m204 = s1_18;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_695910 {
struct C_695910;
struct C_695910_2;
struct C_695910_1;
struct C_695910 {
    void f_695910();
    char _0[0x1650];
    C_695910_1* m1650;
};
struct C_695910_2 {
    void sub_10e20c0(unsigned);
};
struct C_695910_1 {
    char _0[0x150];
    C_695910_2 m150;
};
void C_695910::f_695910() {
    m1650->m150.sub_10e20c0(10);
}
}

namespace at_695920 {
struct C_695920;
struct C_695920_1;
struct C_695920_2;
struct C_695920 {
    void sub_06907e0(unsigned);
    void sub_0695a70(unsigned, float);
    void sub_0696890(unsigned);
    void f_695920();
    char _0[0x1390];
    unsigned long m1390;
    char _1398[0x288];
    C_695920_1* m1620;
    char _1628[0x8];
    C_695920_2* m1630;
};
struct C_695920_1 {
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
struct C_695920_2 {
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
void C_695920::f_695920() {
    sub_0695a70(2, 0.0f);
    sub_0696890(0);
    sub_06907e0(0);
    m1620->v21(0);
    m1630->v21(0);
    m1390 = 0x1e00003d088889ul;
}
}

namespace at_6959a0 {
struct C_6959a0_1;
struct C_6959a0;
struct C_6959a0_2;
struct C_6959a0_1 {
    void sub_068f430(unsigned);
};
struct C_6959a0 {
    void sub_0695a70(unsigned, float);
    void sub_0695bf0();
    void f_6959a0();
    char _0[0xff0];
    C_6959a0_1 mff0;
    char _ff1[0x3a3];
    short m1394;
    short m1396;
    char _1398[0x78];
    C_6959a0_2* m1410;
};
struct C_6959a0_2 {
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
    virtual unsigned v32();
};
void C_6959a0::f_6959a0() {
    if (m1410->v32() >> 0 & 1) {
        sub_0695a70(3, 0.0f);
    }
    if ((int)m1394 < (int)m1396) {
        return;
    }
    sub_0695bf0();
    mff0.sub_068f430(3);
}
}

namespace at_695a10 {
struct C_695a10 {
    void sub_0695a70(unsigned, float);
    void f_695a10();
    char _0[0x1390];
    unsigned long m1390;
};
void C_695a10::f_695a10() {
    sub_0695a70(4, 0.0f);
    m1390 = 0xa00003dcccccdul;
}
}

namespace at_695a50 {
struct C_695a50_1;
struct C_695a50;
struct C_695a50_1 {
    void sub_068f430(unsigned);
};
struct C_695a50 {
    void f_695a50();
    char _0[0xff0];
    C_695a50_1 mff0;
    char _ff1[0x3a3];
    short m1394;
    short m1396;
};
void C_695a50::f_695a50() {
    if ((int)m1394 < (int)m1396) {
        return;
    }
    mff0.sub_068f430(1);
}
}

namespace at_696890 {
struct C_696890;
struct C_696890_1;
struct C_696890_2;
struct C_696890_3;
struct C_696890_4;
struct C_696890 {
    void f_696890(unsigned p1);
    char _0[0x13d0];
    C_696890_1* m13d0;
    char _13d8[0x8];
    C_696890_2* m13e0;
    char _13e8[0x8];
    C_696890_3* m13f0;
    char _13f8[0x8];
    C_696890_4* m1400;
};
struct C_696890_1 {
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
    virtual void v16(unsigned);
};
struct C_696890_2 {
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
    virtual void v16(unsigned);
};
struct C_696890_3 {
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
    virtual void v16(unsigned);
};
struct C_696890_4 {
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
    virtual void v16(unsigned);
};
void C_696890::f_696890(unsigned p1) {
    unsigned x20_1 = p1 & 1;
    m13d0->v16(x20_1);
    m13e0->v16(x20_1);
    m13f0->v16(x20_1);
    m1400->v16(x20_1);
}
}

namespace at_696900 {
struct C_696900;
struct C_696900_1;
struct C_696900_2;
struct C_696900 {
    unsigned f_696900() noexcept;
    char _0[0x80];
    C_696900_2* m80;
    char _88[0x1328];
    V4 m13b0;
};
struct C_696900_1 {
    V4 m0;
};
struct C_696900_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_696900_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_696900_1 data_1cc6e10;
unsigned C_696900::f_696900() noexcept {
    C_696900_1* x8_2;
    C_696900_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(x8_2->m0, m13b0);
    return vGet(vDot(q0_2, q0_2), 0) < 2.25f;
}
}

namespace at_698cd0 {
struct C_698cd0_2;
struct C_698cd0;
struct C_698cd0_1;
struct C_698cd0_2 {
    void sub_068f430(unsigned);
};
struct C_698cd0 {
    void f_698cd0(unsigned long x1);
    char _0[0x80];
    C_698cd0_1* m80;
    char _88[0xf68];
    C_698cd0_2 mff0;
};
struct C_698cd0_1 {
    void sub_0fb6e00(unsigned);
};
void C_698cd0::f_698cd0(unsigned long x1) {
    C_698cd0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00((unsigned)x1);
    }
    mff0.sub_068f430(0);
}
}

namespace at_69b710 {
struct C_69b710_0;
struct C_69b710_2;
struct C_69b710_3;
struct C_69b710_1;
struct C_69b710_0 {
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
struct C_69b710_2 {
};
struct C_69b710_3 {
};
struct C_69b710_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1d0];
    C_69b710_2 m260;
    char _261[0xf];
    V4 m270;
    char _280[0xd70];
    C_69b710_3 mff0;
    char _ff1[0x4bf];
    C_69b710_0* m14b0;
    char _14b8[0xa8];
    unsigned char m1560;
    char _1561[0x2f];
    void* m1590;
    char _1598[0x4];
    unsigned m159c;
    unsigned m15a0;
    char _15a4[0xc];
    unsigned short m15b0;
    unsigned char m15b2;
    char _15b3[0x1d];
    unsigned char m15d0;
    char _15d1[0x3];
    unsigned m15d4;
    unsigned char m15d8;
};
void sub_069bca0(void*, unsigned);
void sub_0fb68e0(void*, void*);
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void f_69b710(C_69b710_1* x0) {
    C_69b710_0* x0_1 = x0->m14b0;
    x0_1->v24();
    void* x21_1 = x0->m80;
    Owner* x20_1 = x0->m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
    }
    if (x21_1) {
        void* x0_2 = x0->m80;
        if (x0_2) {
            sub_0fb68e0(x0_2, &x0->m260);
        }
    }
    x0->m1590 = nullptr;
    V4 q1_1 = x0->m270;
    V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, q1_1);
    unsigned long x8_17 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    x0->m1590 = nullptr;
    x0->m15b0 = 0;
    x0->m159c = (unsigned)x8_17;
    x0->m15a0 = (unsigned)x8_17;
    x0->m15b2 = 0;
    x0->m1560 = 6;
    x0->m15d0 = 0;
    x0->m15d4 = 0;
    x0->m15d8 = 0;
    sub_069bca0(&x0->mff0, 4);
}
}

namespace at_69b980 {
struct C_69b980_7;
struct C_69b980;
struct C_69b980_1;
struct C_69b980_2;
struct C_69b980_3;
struct C_69b980_4;
struct C_69b980_5;
struct C_69b980_9;
struct C_69b980_6;
struct C_69b980_8;
struct C_69b980_7 {
    void sub_069bca0(unsigned);
};
struct C_69b980 {
    void sub_069ab90(void*, void*, unsigned);
    void sub_069bb50(void*, void*);
    void sub_069bce0(void*);
    unsigned f_69b980(void* x1, C_69b980_6* x2);
    char _0[0xff0];
    C_69b980_7 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x4b2];
    C_69b980_2* m14b0;
    char _14b8[0x18];
    C_69b980_3* m14d0;
    char _14d8[0x8];
    C_69b980_4* m14e0;
    char _14e8[0xa8];
    void* m1590;
    char _1598[0x19];
    unsigned char m15b1;
    unsigned char m15b2;
};
struct C_69b980_1 {
    void* m0;
    unsigned long m8;
};
struct C_69b980_2 {
    char _0[0x58];
    C_69b980_5* m58;
    void* m60;
    char _68[0x58];
    unsigned long mc0;
    char _c8[0x4];
    unsigned short mcc;
};
struct C_69b980_3 {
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
struct C_69b980_4 {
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
struct C_69b980_5 {
    void sub_00e84b0(unsigned, unsigned);
};
struct C_69b980_9 {
};
struct C_69b980_6 {
    char _0[0x20];
    C_69b980_8* m20;
    char _28[0x8];
    C_69b980_9 m30;
};
struct C_69b980_8 {
    char _0[0xd];
    unsigned char md;
};
extern char data_16c9fab;
extern char data_16d0dc8;
unsigned C_69b980::f_69b980(void* x1, C_69b980_6* x2) {
    unsigned x0_8;
    C_69b980_1 fr0;
    C_69b980_2* x8_1 = m14b0;
    if ((int)*(short*)((char*)x8_1 + 196) < (int)*(short*)((char*)x8_1 + 198)) {
        x0_8 = 0;
    } else {
        if (x2->m20->md != 3) {
            x8_1->mc0 = 0xa00003dcccccdul;
            fr0.m0 = &data_16d0dc8;
            fr0.m8 = 7;
            sub_069bb50(&fr0, &x2->m30);
            m15b1 = 0;
            if (mffd != 1) {
                mff0.sub_069bca0(3);
            }
        } else {
            C_69b980_3* x0_1 = m14d0;
            x0_1->v21(0);
            C_69b980_4* x0_2 = m14e0;
            x0_2->v21(0);
            m1590 = nullptr;
            sub_069ab90(x1, x2, 1);
            C_69b980_2* x21_2 = m14b0;
            C_69b980_5* x8_6 = x21_2->m58;
            void* x20_2 = x21_2->m60;
            if (isAlive(Copy((const void*)x8_6, (Owner*)x20_2))) {
                x21_2->m58->sub_00e84b0(0, 0);
            }
            fr0.m0 = &data_16c9fab;
            fr0.m8 = 11;
            sub_069bce0(&fr0);
            unsigned x9_7 = m15b2 + 1;
            m15b2 = x9_7;
            if ((x9_7 & 255) >= 3) {
                m14b0->mcc = 0;
                mff0.sub_069bca0(5);
            }
        }
        x0_8 = 1;
    }
    return x0_8;
}
}

namespace at_69bce0 {
struct C_69bce0;
struct C_69bce0_1;
struct C_69bce0_2;
struct C_69bce0_3;
struct C_69bce0 {
    void f_69bce0(void* x1);
    char _0[0x14a0];
    C_69bce0_2* m14a0;
    void* m14a8;
};
struct C_69bce0_1 {
    void* m0;
    unsigned long m8;
};
struct C_69bce0_2 {
    char _0[0x58];
    C_69bce0_3* m58;
};
struct C_69bce0_3 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_69bce0::f_69bce0(void* x1) {
    C_69bce0_1 fr0;
    C_69bce0_2* x8_1 = m14a0;
    void* x21_1 = m14a8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        C_69bce0_3* x0_1 = m14a0->m58;
        if (x0_1) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x1);
        }
    }
}
}

namespace at_69c300 {
struct C_69c300_6;
struct C_69c300_8;
struct C_69c300;
struct C_69c300_1;
struct C_69c300_2;
struct C_69c300_3;
struct C_69c300_4;
struct C_69c300_5;
struct C_69c300_7;
struct C_69c300_6 {
    void sub_069bca0(unsigned);
    void sub_069c4a0();
};
struct C_69c300_8 {
    void sub_07c5b80(void*);
};
struct C_69c300 {
    void f_69c300();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_69c300_4* m80;
    char _88[0xf68];
    C_69c300_6 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x4b2];
    C_69c300_3* m14b0;
    char _14b8[0x8];
    void* m14c0;
    char _14c8[0x28];
    C_69c300_7* m14f0;
    char _14f8[0x78];
    C_69c300_8 m1570;
    char _1571[0xf];
    V4 m1580;
    char _1590[0xc];
    unsigned m159c;
    char _15a0[0x34];
    float m15d4;
    unsigned char m15d8;
};
struct C_69c300_1 {
    V4 m0;
};
struct C_69c300_2 {
    V4 m0;
};
struct C_69c300_3 {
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
    virtual unsigned v23();
    unsigned sub_01310e0(unsigned);
    char _8[0xa8];
    V4 mb0;
    char _c0[0xc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_69c300_4 {
    void sub_0fb73c0(void*);
};
struct C_69c300_5 {
    float m0;
};
struct C_69c300_7 {
    void sub_00f0980();
};
V4 sub_07c58a0(unsigned);
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_69c300_5 data_1cc6e88;
void C_69c300::f_69c300() {
    C_69c300_1 fr10;
    C_69c300_2 fr0;
    C_69c300_3* x0_1 = m14b0;
    unsigned char x9_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x9_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_069bca0(x0_2);
        }
    }
    mff0.sub_069c4a0();
    if (!(m40 >> 31 & 1)) {
        m1570.sub_07c5b80(&m14b0);
        V4 q0_2 = vAdd(m1580, m14b0->mb0);
        float s1_2 = data_1cc6e88.m0;
        fr10.m0 = q0_2;
        put<26, unsigned long, float, float>(&fr0, m14c0, (unsigned long)&fr10, 0.0f, s1_2);
        fr0.m0 = sub_07c58a0(m159c);
        C_69c300_4* x0_8 = m80;
        if (x0_8) {
            x0_8->sub_0fb73c0(&fr0);
        }
    }
    if (m15d8 != 0) {
        float s0_6 = m15d4 - data_1cc6e88.m0;
        m15d4 = (s0_6 < 0.0f ? 0.0f : s0_6);
    }
    C_69c300_3* x0_9 = m14b0;
    if (x0_9->v23() >> 0 & 1) {
        m14f0->sub_00f0980();
    }
}
}

namespace at_69e520 {
struct C_69e520_0;
struct C_69e520_1;
struct C_69e520_2;
struct C_69e520_7;
struct C_69e520_3;
struct C_69e520_8;
struct C_69e520_4;
struct C_69e520_5;
struct C_69e520_6;
struct C_69e520_0 {
    void sub_0169080(void*, void*, void*);
    void sub_0169730(void*);
    C_69e520_3* m0;
    C_69e520_4* m8;
    char _10[0x10];
    C_69e520_6* m20;
    char _28[0x8];
};
struct C_69e520_1 {
    void* m0;
    unsigned long m8;
};
struct C_69e520_2 {
    C_69e520_3* m0;
    C_69e520_4* m8;
    char _10[0x10];
    C_69e520_5* m20;
    char _28[0x8];
};
struct C_69e520_7 {
};
struct C_69e520_3 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    C_69e520_7 m80;
    char _81[0x49];
    unsigned short mca;
    char _cc[0x3];
    unsigned char mcf;
    unsigned char md0;
    unsigned char md1;
    unsigned char md2;
    unsigned char md3;
    unsigned char md4;
    unsigned char md5;
    unsigned char md6;
    unsigned char md7;
    unsigned char md8;
    unsigned char md9;
    char _da[0x97];
    unsigned char m171;
};
struct C_69e520_8 {
};
struct C_69e520_4 {
    char _0[0x1410];
    C_69e520_8 m1410;
    char _1411[0x7f];
    void* m1490;
    Owner* m1498;
    char _14a0[0x10];
    C_69e520_3* m14b0;
    C_69e520_4* m14b8;
};
struct C_69e520_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_69e520_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void sub_069f350(void*, void*, void*);
extern C_69e520_3 data_16b813e;
extern char data_16d8aa5;
extern char data_16f62d8;
extern C_69e520_3 data_1baa6e0;
void f_69e520(C_69e520_4* x0) {
    C_69e520_0 fr40;
    C_69e520_1 fr30;
    C_69e520_2 fr0;
    fr30.m0 = &data_16d8aa5;
    fr30.m8 = 26;
    fr40.sub_0169080(x0, &fr30, &data_16f62d8);
    C_69e520_3* x8_4 = fr40.m0;
    C_69e520_4* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    C_69e520_4* x20_1 = x0->m14b8;
    x0->m14b0 = x8_4;
    x0->m14b8 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_69e520_4* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    C_69e520_3* x8_5 = x0->m14b0;
    x8_5->md1 = 6;
    x8_5->mca = x8_5->mca & 0xfffffff7;
    C_69e520_3* x8_6 = x0->m14b0;
    x8_6->md6 = 7;
    x8_6->mca = x8_6->mca & 0xfffffeff;
    C_69e520_3* x8_7 = x0->m14b0;
    x8_7->md4 = 8;
    x8_7->mca = x8_7->mca & 0xffffffbf;
    C_69e520_3* x8_8 = x0->m14b0;
    x8_8->md9 = 9;
    x8_8->mca = x8_8->mca & 0xfffff7ff;
    C_69e520_3* x8_9 = x0->m14b0;
    x8_9->md5 = 10;
    x8_9->mca = x8_9->mca & 0xffffff7f;
    C_69e520_3* x8_10 = x0->m14b0;
    x8_10->md0 = 11;
    x8_10->mca = x8_10->mca & 0xfffffffb;
    C_69e520_3* x8_11 = x0->m14b0;
    x8_11->md7 = 12;
    x8_11->mca = x8_11->mca & 0xfffffdff;
    C_69e520_3* x8_12 = x0->m14b0;
    x8_12->md2 = 13;
    x8_12->mca = x8_12->mca & 0xffffffef;
    C_69e520_3* x8_13 = x0->m14b0;
    x8_13->md3 = 14;
    x8_13->mca = x8_13->mca & 0xffffffdf;
    C_69e520_3* x8_14 = x0->m14b0;
    x8_14->mcf = 15;
    x8_14->mca = x8_14->mca & 0xfffffffd;
    C_69e520_3* x8_15 = x0->m14b0;
    x8_15->md8 = 16;
    x8_15->mca = x8_15->mca & 0xfffffbff;
    C_69e520_3* x8_16 = x0->m14b0;
    x8_16->mca = x8_16->mca | 8;
    C_69e520_3* x8_17 = x0->m14b0;
    x8_17->mca = x8_17->mca | 128;
    C_69e520_3* x8_18 = x0->m14b0;
    x8_18->mca = x8_18->mca | 32;
    C_69e520_3* x8_19 = x0->m14b0;
    x8_19->mca = x8_19->mca | 16;
    C_69e520_3* x8_20 = x0->m14b0;
    x8_20->mca = x8_20->mca | 256;
    C_69e520_3* x8_21 = x0->m14b0;
    x8_21->mca = x8_21->mca | 1024;
    C_69e520_3* x8_22 = x0->m14b0;
    x8_22->mca = x8_22->mca | 512;
    C_69e520_3* x8_23 = x0->m14b0;
    x8_23->mca = x8_23->mca | 2048;
    x0->m14b0->m171 = 0;
    C_69e520_3* x8_25 = x0->m14b0;
    fr0.m0 = &data_1baa6e0;
    fr0.m8 = x0;
    fr0.m20 = (C_69e520_5*)&fr0;
    fr40.m20 = (C_69e520_6*)&fr40;
    fr40.m0 = &data_1baa6e0;
    fr40.m8 = x0;
    fr40.sub_0169730(&x8_25->m80);
    C_69e520_6* x0_3p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_69e520_5* x0_4p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_69e520_3* x8_31 = x0->m14b0;
    void* x10_2 = x0->m1490;
    Owner* x9_53 = x0->m1498;
    if (x9_53) {
        x9_53->__add_shared();
    }
    Owner* x20_4 = x8_31->m60;
    x8_31->m58 = x10_2;
    x8_31->m60 = x9_53;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr40.m0 = &data_16b813e;
    fr40.m8 = (C_69e520_4*)9;
    sub_069f350(x0, &fr40, &x0->m1410);
}
}

}
// family 0x0692fa0 _ZN3per9at_692fa08f_692fa0EPNS0_10C_692fa0_4EPNS0_10C_692fa0_7E
// family 0x0694de0 _ZN3per9at_694de08f_694de0EPvPNS0_10C_694de0_2E
// family 0x0695000 _ZN3per9at_6950008f_695000EPNS0_10C_695000_1E
// family 0x0695140 _ZN3per9at_6951408C_6951408f_695140EPNS0_10C_695140_2EPNS0_10C_695140_3E
// family 0x0695150 _ZN3per9at_6951508C_6951508f_695150Ejj
// family 0x0695170 _ZN3per9at_6951708C_6951708f_695170Ev
// family 0x0695270 _ZN3per9at_6952708C_6952708f_695270Ev
// family 0x0695540 _ZN3per9at_6955408C_6955408f_695540Ev
// family 0x0695910 _ZN3per9at_6959108C_6959108f_695910Ev
// family 0x0695920 _ZN3per9at_6959208C_6959208f_695920Ev
// family 0x06959a0 _ZN3per9at_6959a08C_6959a08f_6959a0Ev
// family 0x0695a10 _ZN3per9at_695a108C_695a108f_695a10Ev
// family 0x0695a50 _ZN3per9at_695a508C_695a508f_695a50Ev
// family 0x0696890 _ZN3per9at_6968908C_6968908f_696890Ej
// family 0x0696900 _ZN3per9at_6969008C_6969008f_696900Ev
// family 0x0698cd0 _ZN3per9at_698cd08C_698cd08f_698cd0Em
// family 0x069b710 _ZN3per9at_69b7108f_69b710EPNS0_10C_69b710_1E
// family 0x069b980 _ZN3per9at_69b9808C_69b9808f_69b980EPvPNS0_10C_69b980_6E
// family 0x069bce0 _ZN3per9at_69bce08C_69bce08f_69bce0EPv
// family 0x069c300 _ZN3per9at_69c3008C_69c3008f_69c300Ev
// family 0x069e520 _ZN3per9at_69e5208f_69e520EPNS0_10C_69e520_4E
