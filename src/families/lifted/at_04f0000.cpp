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
namespace at_4f00c0 {
struct C_4f00c0;
struct C_4f00c0_1;
struct C_4f00c0 {
    void sub_04ecc70();
    void sub_04f6d80();
    void f_4f00c0();
    char _0[0x1000];
    C_4f00c0_1* m1000;
};
struct C_4f00c0_1 {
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
void C_4f00c0::f_4f00c0() {
    if (m1000->v23(0) >> 0 & 1) {
        sub_04ecc70();
        sub_04f6d80();
        return;
    }
}
}

namespace at_4f0120 {
struct C_4f0120;
struct C_4f0120_1;
struct C_4f0120_2;
struct C_4f0120_3;
struct C_4f0120_4;
struct C_4f0120 {
    void f_4f0120();
    char _0[0x1000];
    C_4f0120_1* m1000;
    char _1008[0x18];
    void* m1020;
    Owner* m1028;
    char _1030[0x50];
    void* m1080;
    char _1088[0xf8];
    C_4f0120_3* m1180;
    char _1188[0x36c];
    unsigned m14f4;
    float m14f8;
};
struct C_4f0120_1 {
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
    virtual C_4f0120_4* v33();
    void sub_04f6d40(void*);
};
struct C_4f0120_2 {
    void* m0;
    Owner* m8;
};
struct C_4f0120_3 {
    void sub_00e84b0(unsigned, unsigned);
};
struct C_4f0120_4 {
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
void C_4f0120::f_4f0120() {
    C_4f0120_1* x0_1;
    C_4f0120_1* x0_3;
    C_4f0120_1* x20_1;
    Owner* x20_2;
    Owner* x8_2;
    C_4f0120_2 fr0;
    x20_1 = m1000;
    fr0.m0 = m1020;
    x8_2 = m1028;
    x0_1 = x20_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(0);
    m14f4 = 0;
    m14f8 = 0.15f;
    m1180->sub_00e84b0(0, 0);
}
}

namespace at_4f1b10 {
struct C_4f1b10_0;
struct C_4f1b10_1;
struct C_4f1b10_2;
struct C_4f1b10_3;
struct C_4f1b10_0 {
    char _0[0x1100];
    C_4f1b10_1* m1100;
    char _1108[0x38];
    C_4f1b10_2* m1140;
    char _1148[0x3ac];
    unsigned m14f4;
    float m14f8;
};
struct C_4f1b10_1 {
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
struct C_4f1b10_2 {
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
struct C_4f1b10_3 {
    C_4f1b10_0* m0;
    Owner* m8;
};
void sub_04e3340(void*);
LOCAL void f_4f1b10(C_4f1b10_3* x0) {
    Owner* x19_1;
    C_4f1b10_0* x20_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m14f4 = 0;
        x20_2->m14f8 = 0.15f;
        C_4f1b10_1* x0_3 = x20_2->m1100;
        x0_3->v21(0);
        C_4f1b10_2* x0_4 = x20_2->m1140;
        x0_4->v21(0);
    }
    sub_04e3340(x19_1);
}
}

namespace at_4f1d50 {
struct C_4f1d50_0 {
    void* m0;
    Owner* m8;
};
void sub_04e3340(void*);
void sub_04ec6c0(void*, unsigned);
LOCAL void f_4f1d50(C_4f1d50_0* x0) {
    Owner* x19_1;
    void* x20_2;
    Owner* x0_1 = x0->m8;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_04ec6c0(((char*)x20_2 + 4512), 1);
    }
    sub_04e3340(x19_1);
}
}

namespace at_4f6d40 {
struct C_4f6d40 {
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
    virtual bool v19();
    float f_4f6d40() noexcept;
};
float C_4f6d40::f_4f6d40() noexcept {
    return ((v19()) != 0 ? 0.0f : 0.05000000074505806f);
}
}

namespace at_4f6d80 {
struct C_4f6d80_1;
struct C_4f6d80;
struct C_4f6d80_1 {
    void sub_04ec6c0(unsigned);
};
struct C_4f6d80 {
    bool sub_04ec9e0();
    void f_4f6d80();
    char _0[0x11a0];
    C_4f6d80_1 m11a0;
};
void C_4f6d80::f_4f6d80() {
    if (sub_04ec9e0()) {
        m11a0.sub_04ec6c0(2);
        return;
    }
    m11a0.sub_04ec6c0(1);
}
}

namespace at_4f6dc0 {
struct C_4f6dc0;
struct C_4f6dc0_1;
struct C_4f6dc0_2;
struct C_4f6dc0_3;
struct C_4f6dc0 {
    void f_4f6dc0(unsigned p1, unsigned p2, C_4f6dc0_1* x3);
    char _0[0x1000];
    C_4f6dc0_2* m1000;
    char _1008[0x1a5];
    unsigned char m11ad;
    char _11ae[0x393];
    unsigned char m1541;
};
struct C_4f6dc0_1 {
    C_4f6dc0_3* m0;
};
struct C_4f6dc0_2 {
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
    virtual void v24();
    virtual float v25();
};
struct C_4f6dc0_3 {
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
void C_4f6dc0::f_4f6dc0(unsigned p1, unsigned p2, C_4f6dc0_1* x3) {
    if (!(m1000->v25() >= (float)(int)p2)) {
        if (m1000->v25() >= (float)(int)p1) {
            x3->m0->v21(1);
        }
    } else {
        x3->m0->v21(0);
        if (m11ad == 5) {
            m1541 = 1;
        }
    }
    m1000->v23(0);
}
}

namespace at_4f7300 {
struct C_4f7300;
struct C_4f7300_1;
struct C_4f7300 {
    unsigned f_4f7300();
    char _0[0x1000];
    C_4f7300_1* m1000;
    char _1008[0x460];
    short m1468;
    char _146a[0x8a];
    unsigned m14f4;
    float m14f8;
};
struct C_4f7300_1 {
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
    virtual bool v23(unsigned);
    virtual void v24();
    virtual float v25();
};
unsigned C_4f7300::f_4f7300() {
    C_4f7300_1* x0_1;
    C_4f7300_1* x0_2;
    unsigned x0_4;
    unsigned long x8_1;
    x8_1 = (unsigned)m1468;
    if (x8_1 == 1) {
        goto L4f7358;
    }
n1:;
    if (x8_1 != 0) {
        goto L4f7378;
    }
n2:;
    x0_1 = m1000;
    if (!(x0_1->v25() >= 13.0f)) {
        goto L4f7378;
    }
n3:;
    m14f4 = 0;
    m14f8 = 0.15f;
    m1468 = 1;
    goto L4f7378;
L4f7358:;
    x0_2 = m1000;
    if (!x0_2->v23(0)) {
        goto L4f7378;
    }
n4:;
    x0_4 = 1;
    goto L4f737c;
L4f7378:;
    x0_4 = 0;
L4f737c:;
    return x0_4;
}
}

namespace at_4f77d0 {
struct C_4f77d0;
struct C_4f77d0_1;
struct C_4f77d0_2;
struct C_4f77d0_3;
struct C_4f77d0 {
    V4 sub_04f7890() noexcept;
    void f_4f77d0() noexcept;
    char _0[0x80];
    C_4f77d0_3* m80;
    char _88[0x13e0];
    unsigned short m1468;
    char _146a[0x8a];
    float m14f4;
    float m14f8;
    unsigned m14fc;
    unsigned m1500;
};
struct C_4f77d0_1 {
    V4 m0;
};
struct C_4f77d0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_4f77d0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4f77d0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_4f77d0_1 data_1cc6e10;
void C_4f77d0::f_4f77d0() noexcept {
    C_4f77d0_1* x8_3;
    unsigned x8_4;
    C_4f77d0_2 fr18;
    m1468 = 0;
    m14f4 = 0.15f;
    m14f8 = 0.15f;
    V4 q0_1 = sub_04f7890();
    C_4f77d0_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
            q0_1 = q0_1;
        }
        x8_3 = &x20_1->mb0;
    } else {
        x8_3 = &data_1cc6e10;
    }
    V4 q0_2 = vSub(q0_1, x8_3->m0);
    if (vGet(vDot(q0_2, q0_2), 0) > 0.0f) {
        fr18.m0 = 0;
        fr18.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        x8_4 = fr18.m0;
    } else {
        x8_4 = m14fc;
    }
    m14fc = x8_4;
    m1500 = x8_4;
}
}

namespace at_4f8620 {
struct C_4f8620_0 {
    void* m0;
    Owner* m8;
};
void sub_04e3340(void*) noexcept;
void sub_04f8710(void*, unsigned long, void*, void*);
LOCAL void f_4f8620(C_4f8620_0* x0, unsigned long x1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    void* x23_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x23_2 = nullptr;
    } else {
        x23_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_04e3340(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x23_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_04f8710(x23_2, x1 & 65535, x2, x3);
        cw.on = false;
    }
    sub_04e3340(x19_1);
}
}

namespace at_4fc230 {
struct C_4fc230_1;
struct C_4fc230;
struct C_4fc230_1 {
};
struct C_4fc230 {
    void sub_04fc2f0(unsigned);
    void f_4fc230(unsigned long x1);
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
    C_4fc230_1 m12b8;
    char _12b9[0x147];
    unsigned short m1400;
    unsigned char m1402;
    char _1403[0xd];
    Wide m1410;
    unsigned short m1420;
};
extern char data_1b6f7d0;
extern char data_1b92888;
extern char data_1b929e8;
void C_4fc230::f_4fc230(unsigned long x1) {
    sub_04fc2f0((unsigned)x1);
    mffc = 65280;
    unsigned x8_2 = ma4;
    mffe = 255;
    m0 = &data_1b92888;
    unsigned x9_5 = ma2;
    ma2 = x9_5 | 16;
    mff8 = 0;
    ma4 = x8_2 | 259;
    mff0 = &data_1b929e8;
    m12a8 = &data_1b6f7d0;
    m1020 = nullptr;
    m1030 = nullptr;
    m12b0 = 0;
    (unsigned long)__builtin_memset(&m12b8, 0, 328);
    m1400 = 4;
    m1402 = 0;
    put16(m1410, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1420 = 0;
}
}

namespace at_4fea90 {
struct C_4fea90_4;
struct C_4fea90_3;
struct C_4fea90;
struct C_4fea90_1;
struct C_4fea90_2;
struct C_4fea90_4 {
    void sub_04ff750(unsigned);
};
struct C_4fea90_3 {
};
struct C_4fea90 {
    void sub_04ff710();
    void f_4fea90();
    char _0[0x80];
    C_4fea90_1* m80;
    char _88[0x1d8];
    C_4fea90_3 m260;
    char _261[0xd8f];
    C_4fea90_4 mff0;
    char _ff1[0x3bf];
    C_4fea90_2* m13b0;
    char _13b8[0x48];
    unsigned char m1400;
    char _1401[0xf];
    Wide m1410;
    unsigned char m1420;
};
struct C_4fea90_1 {
    void sub_0fb68e0(void*);
};
struct C_4fea90_2 {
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
void C_4fea90::f_4fea90() {
    C_4fea90_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_4fea90_2* x0_2 = m13b0;
    x0_2->v24();
    sub_04ff710();
    m1400 = 4;
    put16(m1410, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1420 = 0;
    mff0.sub_04ff750(0);
}
}

namespace at_4ffe60 {
unsigned sub_04ffea0(void*, unsigned);
unsigned long f_4ffe60(void* x0) {
    if (sub_04ffea0(x0, 2) >> 0 & 1) {
        return 1;
    }
    return ((unsigned long (*)(unsigned long, unsigned))sub_04ffea0)((unsigned long)x0, 3);
}
}

namespace at_4ffea0 {
struct C_4ffea0_0;
struct C_4ffea0_1;
struct C_4ffea0_2;
struct C_4ffea0_0 {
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
struct C_4ffea0_1 {
    char _0[0x1320];
    void* m1320;
    Owner* m1328;
};
struct C_4ffea0_2 {
    char _0[0x1370];
    C_4ffea0_0* m1370;
};
bool f_4ffea0(C_4ffea0_2* x0, unsigned char p1) {
    C_4ffea0_0* x0_1;
    bool x0_2;
    Owner* x19_1;
    void* x1_1;
    bool x20_1;
    C_4ffea0_1* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = (C_4ffea0_1*)((char*)x0 + ((unsigned long)p1 << 4));
    x1_1 = x8_1->m1320;
    x19_1 = x8_1->m1328;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (x1_1) {
        x0_1 = x0->m1370;
        cw.on = true;
        x0_2 = x0_1->v19(x1_1);
        cw.on = false;
        x20_1 = x0_2;
        if (x19_1) {
L4ffeec:;
            x19_1->__release_shared();
        }
    } else {
        x20_1 = 0;
        if (x19_1) {
            goto L4ffeec;
        }
    }
    return x20_1;
}
}

}
// family 0x04f00c0 _ZN3per9at_4f00c08C_4f00c08f_4f00c0Ev
// family 0x04f0120 _ZN3per9at_4f01208C_4f01208f_4f0120Ev
// family 0x04f1b10 _ZN3per9at_4f1b108f_4f1b10EPNS0_10C_4f1b10_3E
// family 0x04f1d50 _ZN3per9at_4f1d508f_4f1d50EPNS0_10C_4f1d50_0E
// family 0x04f6d40 _ZN3per9at_4f6d408C_4f6d408f_4f6d40Ev
// family 0x04f6d80 _ZN3per9at_4f6d808C_4f6d808f_4f6d80Ev
// family 0x04f6dc0 _ZN3per9at_4f6dc08C_4f6dc08f_4f6dc0EjjPNS0_10C_4f6dc0_1E
// family 0x04f7300 _ZN3per9at_4f73008C_4f73008f_4f7300Ev
// family 0x04f77d0 _ZN3per9at_4f77d08C_4f77d08f_4f77d0Ev
// family 0x04f8620 _ZN3per9at_4f86208f_4f8620EPNS0_10C_4f8620_0EmPvS3_
// family 0x04fc230 _ZN3per9at_4fc2308C_4fc2308f_4fc230Em
// family 0x04fea90 _ZN3per9at_4fea908C_4fea908f_4fea90Ev
// family 0x04ffe60 _ZN3per9at_4ffe608f_4ffe60EPv
// family 0x04ffea0 _ZN3per9at_4ffea08f_4ffea0EPNS0_10C_4ffea0_2Eh
