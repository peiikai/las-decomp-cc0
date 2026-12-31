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
namespace at_7c02f0 {
struct C_7c02f0;
struct C_7c02f0_1;
struct C_7c02f0_3;
struct C_7c02f0_2;
struct C_7c02f0 {
    void f_7c02f0(void* x1, C_7c02f0_1* x2);
    char _0[0x8];
    C_7c02f0_2* m8;
};
struct C_7c02f0_1 {
    unsigned char m0;
};
struct C_7c02f0_3 {
    void sub_07bdc10(unsigned);
};
struct C_7c02f0_2 {
    char _0[0x1080];
    C_7c02f0_3 m1080;
};
void C_7c02f0::f_7c02f0(void* x1, C_7c02f0_1* x2) {
    m8->m1080.sub_07bdc10(x2->m0);
}
}

namespace at_7c0420 {
struct C_7c0420;
struct C_7c0420_1;
struct C_7c0420_2;
struct C_7c0420_3;
struct C_7c0420 {
    void f_7c0420();
    C_7c0420_1* m0;
    Owner* m8;
};
struct C_7c0420_1 {
    char _0[0x14e0];
    C_7c0420_2* m14e0;
    char _14e8[0x8];
    C_7c0420_3* m14f0;
};
struct C_7c0420_2 {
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
struct C_7c0420_3 {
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
void C_7c0420::f_7c0420() {
    Owner* x0_2;
    C_7c0420_1* x21_1;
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
        C_7c0420_2* x0_3 = x21_1->m14e0;
        x0_3->v21(1);
        C_7c0420_3* x0_4 = x21_1->m14f0;
        x0_4->v21(1);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_7c3070 {
struct C_7c3070;
struct C_7c3070_1;
struct C_7c3070_2;
struct C_7c3070 {
    void f_7c3070();
    char _0[0x150];
    C_7c3070_1* m150;
    char _158[0x8];
    void* m160;
    Owner* m168;
    char _170[0x24];
    float m194;
};
struct C_7c3070_1 {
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
struct C_7c3070_2 {
    void* m0;
    Owner* m8;
};
void C_7c3070::f_7c3070() {
    C_7c3070_1* x0_1;
    Owner* x19_1;
    Owner* x9_2;
    C_7c3070_2 fr0;
    x0_1 = m150;
    fr0.m0 = m160;
    x9_2 = m168;
    fr0.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, m194, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_7c3160 {
struct C_7c3160_1;
struct C_7c3160;
struct C_7c3160_2;
struct C_7c3160_1 {
    void sub_07c3440(unsigned);
};
struct C_7c3160 {
    void f_7c3160();
    char _0[0x10];
    C_7c3160_1 m10;
    char _11[0x13f];
    C_7c3160_2* m150;
    char _158[0x18];
    void* m170;
    char _178[0x8];
    void* m180;
    char _188[0x8];
    unsigned char m190;
    char _191[0x7];
    unsigned char m198;
};
struct C_7c3160_2 {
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
void C_7c3160::f_7c3160() {
    unsigned x1_2;
    if (!(m150->v23(0) >> 0 & 1) || m198 == 0) {
        return;
    }
    if (m170) {
        x1_2 = 2;
    } else {
        if (m180) {
            x1_2 = 3;
        } else {
            x1_2 = 0;
            m190 = 0;
        }
    }
    m10.sub_07c3440(x1_2);
}
}

namespace at_7c32f0 {
struct C_7c32f0;
struct C_7c32f0_1;
struct C_7c32f0_2;
struct C_7c32f0 {
    void f_7c32f0();
    char _0[0x150];
    C_7c32f0_1* m150;
    char _158[0x28];
    void* m180;
    Owner* m188;
    char _190[0x4];
    float m194;
};
struct C_7c32f0_1 {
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
struct C_7c32f0_2 {
    void* m0;
    Owner* m8;
};
void C_7c32f0::f_7c32f0() {
    C_7c32f0_1* x0_1;
    Owner* x19_1;
    Owner* x9_2;
    C_7c32f0_2 fr0;
    x0_1 = m150;
    fr0.m0 = m180;
    x9_2 = m188;
    fr0.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, m194, 0.0f);
    c4.on = false;
    }
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_7c33e0 {
struct C_7c33e0_1;
struct C_7c33e0;
struct C_7c33e0_2;
struct C_7c33e0_1 {
    void sub_07c3440(unsigned);
};
struct C_7c33e0 {
    void f_7c33e0();
    char _0[0x10];
    C_7c33e0_1 m10;
    char _11[0x13f];
    C_7c33e0_2* m150;
    char _158[0x38];
    unsigned char m190;
    char _191[0x7];
    unsigned char m198;
};
struct C_7c33e0_2 {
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
void C_7c33e0::f_7c33e0() {
    if (!(m150->v23(0) >> 0 & 1) || m198 == 0) {
        return;
    }
    m190 = 0;
    m10.sub_07c3440(0);
}
}

namespace at_7c35c0 {
struct C_7c35c0_2;
struct C_7c35c0;
struct C_7c35c0_1;
struct C_7c35c0_2 {
    void sub_07c3440(unsigned);
};
struct C_7c35c0 {
    void f_7c35c0(C_7c35c0_1* x1, float s0);
    char _0[0x10];
    C_7c35c0_2 m10;
    char _11[0x14f];
    void* m160;
    Owner* m168;
    void* m170;
    Owner* m178;
    void* m180;
    Owner* m188;
    unsigned char m190;
    char _191[0x3];
    float m194;
    unsigned char m198;
};
struct C_7c35c0_1 {
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
};
void C_7c35c0::f_7c35c0(C_7c35c0_1* x1, float s0) {
    unsigned x1_1;
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m168;
    m160 = x9_1;
    m168 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    void* x9_2 = x1->m10;
    Owner* x8_2 = x1->m18;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x21_2 = m178;
    m170 = x9_2;
    m178 = x8_2;
    if (x21_2) {
        x21_2->__release_shared();
    }
    void* x9_3 = x1->m20;
    Owner* x8_3 = x1->m28;
    if (x8_3) {
        x8_3->__add_shared();
    }
    Owner* x20_2 = m188;
    m180 = x9_3;
    m188 = x8_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m190 = 1;
    unsigned x8_5 = m198;
    m194 = s0;
    if (x8_5 == 0) {
        return;
    }
    if (m160) {
        x1_1 = 1;
    } else {
        if (m170) {
            x1_1 = 2;
        } else {
            if (m180) {
                x1_1 = 3;
            } else {
                x1_1 = 0;
                m190 = 0;
            }
        }
    }
    m10.sub_07c3440(x1_1);
}
}

namespace at_7c3780 {
struct C_7c3780_1;
struct C_7c3780;
struct C_7c3780_1 {
    void sub_07c3440(unsigned);
};
struct C_7c3780 {
    void f_7c3780();
    char _0[0x10];
    C_7c3780_1 m10;
    char _11[0xc];
    unsigned char m1d;
    char _1e[0x152];
    void* m170;
    char _178[0x8];
    void* m180;
    char _188[0x8];
    unsigned char m190;
    char _191[0x3];
    float m194;
    unsigned char m198;
};
void C_7c3780::f_7c3780() {
    if (m190 == 0 || m198 == 0 || m1d != 1) {
        return;
    }
    m194 = 0.166667f;
    unsigned arg;
    if (m170) {
        arg = 2;
    } else if (m180) {
        arg = 3;
    } else {
        arg = 0;
        m190 = 0;
    }
    m10.sub_07c3440(arg);
}
}

namespace at_7c4130 {
struct C_7c4130_1;
struct C_7c4130;
struct C_7c4130_1 {
    float sub_07c4500(unsigned);
};
struct C_7c4130 {
    float f_7c4130();
    char _0[0x10];
    C_7c4130_1 m10;
    char _11[0x213];
    unsigned char m224;
    char _225[0xf];
    float m234;
    float m238;
};
float C_7c4130::f_7c4130() {
    if (m224 != 0) {
        float s0_1 = m234;
        if (s0_1 < m238 * 0.5f) {
            return s0_1;
        }
        return m10.sub_07c4500(3);
    }
    return m10.sub_07c4500(3);
}
}

namespace at_7c4380 {
struct C_7c4380_1;
struct C_7c4380;
struct C_7c4380_1 {
    void sub_07c4500(unsigned);
};
struct C_7c4380 {
    void f_7c4380();
    char _0[0x10];
    C_7c4380_1 m10;
    char _11[0x204];
    unsigned char m215;
};
void C_7c4380::f_7c4380() {
    if (m215 == 0) {
        return;
    }
    m10.sub_07c4500(4);
}
}

namespace at_7c44a0 {
struct C_7c44a0;
struct C_7c44a0_1;
struct C_7c44a0 {
    void f_7c44a0();
    char _0[0x1d0];
    C_7c44a0_1* m1d0;
    char _1d8[0x8];
    unsigned char m1e0;
    char _1e1[0x33];
    unsigned char m214;
};
struct C_7c44a0_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
void C_7c44a0::f_7c44a0() {
    unsigned x0_2;
    if (m1e0 == 5) {
        goto L7c44f4;
    }
n1:;
    x0_2 = m1d0->v20();
    if (m1d0->v23(x0_2 & 1) >> 0 & 1) {
        goto L7c44f4;
    }
L7c44e8:;
    return;
L7c44f4:;
    m214 = 0;
    goto L7c44e8;
}
}

namespace at_7c4b40 {
struct C_7c4b40;
struct C_7c4b40_1;
struct C_7c4b40 {
    void sub_07cdea0();
    void f_7c4b40();
    char _0[0x70];
    C_7c4b40_1* m70;
    void* m78;
    char _80[0xb4];
    unsigned char m134;
};
struct C_7c4b40_1 {
    char _0[0xb0];
    Wide mb0;
};
void C_7c4b40::f_7c4b40() {
    sub_07cdea0();
    C_7c4b40_1* x8_1 = m70;
    void* x20_1 = m78;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_7c4b40_1* x8_4 = m70;
        put16(x8_4->mb0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    m134 = 0;
}
}

namespace at_7c4c00 {
struct C_7c4c00_0;
struct C_7c4c00_1;
struct C_7c4c00_0 {
    char _0[0xb0];
    Wide mb0;
};
struct C_7c4c00_1 {
    char _0[0x70];
    C_7c4c00_0* m70;
    void* m78;
    char _80[0xb4];
    unsigned char m134;
};
void sub_07cdea0(void*, void*);
unsigned sub_07cf410(unsigned, void*);
unsigned f_7c4c00(C_7c4c00_1* x0, void* x1) {
    unsigned x0_1;
    if (x0->m134 == 0 || sub_07cf410((unsigned)(unsigned long)x0, x1) >> 0 & 1) {
        x0_1 = 1;
    } else {
        sub_07cdea0(x0, x1);
        C_7c4c00_0* x8_2 = x0->m70;
        void* x20_2 = x0->m78;
        if (isAlive(Copy((const void*)x8_2, (Owner*)x20_2))) {
            C_7c4c00_0* x8_4 = x0->m70;
            put16(x8_4->mb0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        }
        x0_1 = 0;
        x0->m134 = 0;
    }
    return x0_1;
}
}

namespace at_7c5790 {
struct C_7c5790;
struct C_7c5790_1;
struct C_7c5790 {
    unsigned f_7c5790(C_7c5790_1* x1, V4 q0);
    char _0[0x10];
    V4 m10;
};
struct C_7c5790_1 {
    V4 m0;
};
unsigned C_7c5790::f_7c5790(C_7c5790_1* x1, V4 q0) {
    V4 q0_71 = vUnit(q0);
    if (0.0f != vGet(vDot(q0, q0), 0)) {
        return vGet(vDot(q0_71, vSub(m10, x1->m0)), 0) < 0.0f;
    }
    return 0;
}
}

namespace at_7c6380 {
struct C_7c6380_0;
struct C_7c6380_1;
struct C_7c6380_2;
struct C_7c6380_3;
struct C_7c6380_4;
struct C_7c6380_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7c6380_1 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
struct C_7c6380_2 {
    C_7c6380_3* m0;
};
struct C_7c6380_3 {
    C_7c6380_1* m0;
    Owner* m8;
    V4 m10;
};
struct C_7c6380_4 {
    V4 m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void f_7c6380(C_7c6380_2* x0, C_7c6380_2* x1, C_7c6380_4* x2) {
    Owner* x0_3;
    C_7c6380_0* x0_4;
    C_7c6380_1* x0_5;
    C_7c6380_2* x21_1;
    C_7c6380_3* x23_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_4)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 == x1) {
        goto L7c643c;
    }
n1:;
    x21_1 = x0;
    goto L7c63e0;
L7c63ac:;
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_4 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7c6430;
    }
L7c63c4:;
    x0_4->v2();
    ((Owner*)x0_4)->__release_weak();
    goto L7c6430;
L7c63e0:;
    x23_1 = x21_1->m0;
    x0_3 = x23_1->m8;
    if (!x0_3) {
        goto L7c6430;
    }
n3:;
    x0_4 = (C_7c6380_0*)x0_3->lock();
    if (!x0_4) {
        goto L7c6430;
    }
n4:;
    x0_5 = x23_1->m0;
    if (!x0_5) {
        goto L7c63ac;
    }
n5:;
    x0_5->m80 = vAdd(x21_1->m0->m10, x2->m0);
    cw.on = true;
    x0_5->sub_0fb6b70();
    cw.on = false;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_4 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7c63c4;
    }
L7c6430:;
    x21_1 = x21_1 + 1;
    if (x21_1 != x1) {
        goto L7c63e0;
    }
L7c643c:;
}
}

namespace at_7c6570 {
struct C_7c6570 {
    void sub_07cc330(void*);
    void sub_07cc630();
    unsigned sub_07cef40(void*);
    void sub_07cf0a0(unsigned, unsigned, unsigned);
    void f_7c6570(void* x1);
    char _0[0x78];
    Owner* m78;
};
void C_7c6570::f_7c6570(void* x1) {
    sub_07cc630();
    unsigned x0_2 = sub_07cef40(x1);
    Owner* x22_1 = m78;
    if (x22_1) {
        x22_1->__add_shared();
        x22_1->__release_shared();
    }
    sub_07cf0a0(3, x0_2 & 1, 0);
    sub_07cc330(x1);
}
}

namespace at_7c6620 {
struct Own;
struct C_7c6620;
struct C_7c6620_1;
struct C_7c6620_2;
struct C_7c6620_3;
struct C_7c6620_4;
struct C_7c6620 {
    void sub_07cc330(void*);
    void sub_07cc630();
    bool sub_07ce390(void*, unsigned);
    void sub_07cf0a0(unsigned, unsigned, unsigned);
    void f_7c6620(void* x1);
    char _0[0x78];
    Owner* m78;
    char _80[0xb8];
    C_7c6620_2* m138;
    Owner* m140;
    char _148[0x38];
    unsigned char m180;
};
struct C_7c6620_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7c6620_2 {
    void sub_0e3e310();
};
struct C_7c6620_3 {
    void* m0;
    char _8[0x18];
    C_7c6620_1* m20;
    char _28[0x8];
};
struct C_7c6620_4 {
    void sub_00edca0(void*, void*);
    C_7c6620_2* m0;
    Owner* m8;
};
extern char data_1b5bf68;
void C_7c6620::f_7c6620(void* x1) {
    bool x0_2;
    C_7c6620_1* x0_5p;
    Owner* x21_3;
    C_7c6620_2* x21_4;
    Owner* x21_5;
    Owner* x21_6;
    Owner* x22_1;
    C_7c6620_2* x8_6;
    Owner* x8_9;
    C_7c6620_3 fr10;
    C_7c6620_4 fr0;
    sub_07cc630();
    x0_2 = sub_07ce390(x1, 1);
    x22_1 = m78;
    if (x22_1) {
        x22_1->__add_shared();
        x22_1->__release_shared();
    }
    sub_07cf0a0(7, x0_2, 0);
    fr10.m0 = &data_1b5bf68;
    fr10.m20 = (C_7c6620_1*)&fr10;
    {
    auto c10_ = [&]() INLINE {
        C_7c6620_1* x0_20e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_20e) {
            x0_20e->v4();
        } else {
            if (x0_20e) {
                x0_20e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr0.sub_00edca0(x1, &fr10);
    c10.on = false;
    }
    x0_5p = fr10.m20;
    if ((void*)&fr10 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    x8_6 = fr0.m0;
    x21_3 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_6, (Owner*)x21_3))) {
        x21_4 = fr0.m0;
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x21_4->sub_0e3e310();
        c11.on = false;
        }
        x8_9 = fr0.m8;
        if (x8_9) {
            x8_9->__add_shared();
        }
        m138 = x21_4;
        x21_5 = m140;
        m140 = x8_9;
        if (x21_5) {
            x21_5->__release_shared();
        }
    }
    x21_6 = fr0.m8;
    if (x21_6) {
        x21_6->__release_shared();
    }
    m180 = 0;
    sub_07cc330(x1);
}
}

namespace at_7c68d0 {
struct C_7c68d0 {
    unsigned sub_07cf410(void*);
    unsigned f_7c68d0(void* x1);
    char _0[0x180];
    unsigned char m180;
    char _181[0x3];
    float m184;
    signed char m188;
    signed char m189;
};
unsigned C_7c68d0::f_7c68d0(void* x1) {
    unsigned x0_1;
    unsigned x8_2;
    unsigned x8_4;
    if (m180 != 0) {
        x8_2 = (unsigned)m188;
        if ((int)x8_2 >= (int)m189) {
            x0_1 = 0;
        } else {
            m188 = x8_2 + 1;
L7c6934:;
            x0_1 = 1;
        }
    } else {
        if (!(sub_07cf410(x1) >> 0 & 1)) {
            x8_4 = m180 + 1;
            m184 = 0.1f;
            m180 = x8_4;
            *(unsigned short*)((char*)this + 392) = 2560;
        }
        goto L7c6934;
    }
    return x0_1;
}
}

namespace at_7c7420 {
struct C_7c7420 {
    unsigned sub_07cf410(void*);
    unsigned long sub_07cfb70();
    unsigned long f_7c7420(void* x1);
};
unsigned long C_7c7420::f_7c7420(void* x1) {
    if (sub_07cf410(x1) >> 0 & 1) {
        return 1;
    }
    return sub_07cfb70();
}
}

namespace at_7c7630 {
struct C_7c7630_0;
struct C_7c7630_1;
struct C_7c7630_2;
struct C_7c7630_0 {
    C_7c7630_2* m0;
    char _8[0x29];
    unsigned char m31;
};
struct C_7c7630_1 {
    void sub_0fac040();
    char _0[0xa2];
    unsigned short ma2;
};
struct C_7c7630_2 {
    char _0[0x8];
    void* m8;
};
unsigned long f_7c7630(C_7c7630_0* x0, C_7c7630_1* x1) {
    if (x0->m31 != 0) {
        x1->ma2 = x1->ma2 | 4;
        ((void (*)(unsigned, unsigned long))x0->m0->m8)((unsigned)(unsigned long)x0, (unsigned long)x1);
        x1->sub_0fac040();
        return (unsigned long)(x0->m31 == 0);
    }
    return 1;
}
}

namespace at_7c8950 {
struct C_7c8950 {
    void sub_07cc330(void*);
    void sub_07cc630();
    unsigned sub_07ce390(void*, unsigned);
    void sub_07cf0a0(unsigned, unsigned, unsigned);
    void f_7c8950(void* x1);
    char _0[0x78];
    Owner* m78;
    char _80[0xb4];
    unsigned char m134;
};
void C_7c8950::f_7c8950(void* x1) {
    sub_07cc630();
    unsigned x0_2 = sub_07ce390(x1, 0);
    Owner* x22_1 = m78;
    if (x22_1) {
        x22_1->__add_shared();
        x22_1->__release_shared();
    }
    sub_07cf0a0(3, x0_2 & 1, m134);
    m134 = 0;
    sub_07cc330(x1);
}
}

namespace at_7c8ee0 {
struct C_7c8ee0;
struct C_7c8ee0_1;
struct C_7c8ee0 {
    unsigned f_7c8ee0();
    C_7c8ee0_1* m0;
    Owner* m8;
    void* m10;
};
struct C_7c8ee0_1 {
    char _0[0x43];
    unsigned char m43;
};
unsigned C_7c8ee0::f_7c8ee0() {
    Owner* x19_1;
    unsigned x20_1;
    C_7c8ee0_1* x8_1;
    x8_1 = m0;
    x19_1 = m8;
    if (!x19_1) {
        goto L7c8f08;
    }
n1:;
    x19_1->__add_shared();
L7c8f08:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto L7c8f28;
    }
n3:;
    x20_1 = (m10 != nullptr);
    if (x19_1) {
        goto L7c8f30;
    }
    goto L7c8f48;
L7c8f28:;
    x20_1 = 0;
    if (!x19_1) {
        goto L7c8f48;
    }
L7c8f30:;
    x19_1->__release_shared();
L7c8f48:;
    return x20_1;
}
}

namespace at_7c8f80 {
struct C_7c8f80_0;
struct C_7c8f80_1;
struct C_7c8f80_2;
struct C_7c8f80_3;
struct C_7c8f80_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7c8f80_1 {
    void sub_0e3e5d0();
};
struct C_7c8f80_2 {
    void* m0;
    char _8[0x18];
    C_7c8f80_0* m20;
    char _28[0x8];
};
struct C_7c8f80_3 {
    void sub_00edca0(void*, void*);
    C_7c8f80_1* m0;
    Owner* m8;
};
extern char data_1b5bf68;
void f_7c8f80(void* x0) {
    C_7c8f80_0* x0_2p;
    Owner* x19_1;
    Owner* x19_2;
    C_7c8f80_1* x8_5;
    C_7c8f80_2 fr10;
    C_7c8f80_3 fr0;
    fr10.m0 = &data_1b5bf68;
    fr10.m20 = (C_7c8f80_0*)&fr10;
    {
    auto c10_ = [&]() INLINE {
        C_7c8f80_0* x0_12e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_12e) {
            x0_12e->v4();
        } else {
            if (x0_12e) {
                x0_12e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr0.sub_00edca0(x0, &fr10);
    c10.on = false;
    }
    x0_2p = fr10.m20;
    if ((void*)&fr10 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x8_5 = fr0.m0;
    x19_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_5, (Owner*)x19_1))) {
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_3e = fr0.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        fr0.m0->sub_0e3e5d0();
        c11.on = false;
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7c9550 {
struct C_7c9550_0;
struct C_7c9550_1;
struct C_7c9550_0 {
    C_7c9550_1* m0;
};
struct C_7c9550_1 {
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
unsigned long f_7c9550(void* x0, C_7c9550_0* x1) {
    x1->m0->v21(0);
    return 1;
}
}

namespace at_7c9cc0 {
struct C_7c9cc0_0;
struct C_7c9cc0_1;
struct C_7c9cc0_2;
struct C_7c9cc0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7c9cc0_1 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_7c9cc0_0* m20;
    char _28[0x8];
};
struct C_7c9cc0_2 {
    void sub_07c8d40(void*);
};
extern char data_1bbb6d0;
void f_7c9cc0(void* x0, C_7c9cc0_2* x1) {
    C_7c9cc0_0* x0_2p;
    C_7c9cc0_1 fr0;
    fr0.m0 = &data_1bbb6d0;
    fr0.m8 = x0;
    fr0.m20 = (C_7c9cc0_0*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_7c9cc0_0* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x1->sub_07c8d40(&fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_7c9e00 {
struct C_7c9e00;
struct C_7c9e00_5;
struct C_7c9e00_1;
struct C_7c9e00_6;
struct C_7c9e00_2;
struct C_7c9e00_3;
struct C_7c9e00_4;
struct C_7c9e00 {
    unsigned long f_7c9e00(C_7c9e00_4* x1);
    char _0[0x8];
    C_7c9e00_1* m8;
};
struct C_7c9e00_5 {
    void sub_07c9e90(void*);
};
struct C_7c9e00_1 {
    char _0[0x20];
    C_7c9e00_5 m20;
    char _21[0x7];
    C_7c9e00_2* m28;
    C_7c9e00_2* m30;
};
struct C_7c9e00_6 {
};
struct C_7c9e00_2 {
    C_7c9e00_3* m0;
    Owner* m8;
    C_7c9e00_6 m10;
};
struct C_7c9e00_3 {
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
struct C_7c9e00_4 {
    C_7c9e00_3* m0;
    Owner* m8;
};
unsigned long C_7c9e00::f_7c9e00(C_7c9e00_4* x1) {
    C_7c9e00_1* x20_1 = m8;
    x1->m0->v21(0);
    x1->m0->m1c4 = 0;
    C_7c9e00_2* x8_4 = x20_1->m28;
    if (x8_4 == x20_1->m30) {
        x20_1->m20.sub_07c9e90(x1);
    } else {
        x8_4->m0 = x1->m0;
        Owner* x9_3 = x1->m8;
        x8_4->m8 = x9_3;
        if (x9_3) {
            x9_3->__add_shared();
        }
        x20_1->m28 = (C_7c9e00_2*)&x20_1->m28->m10;
    }
    return 1;
}
}

namespace at_7ca5c0 {
struct Own;
struct C_7ca5c0;
struct C_7ca5c0_1;
struct C_7ca5c0_2;
struct C_7ca5c0_3;
struct C_7ca5c0_4;
struct C_7ca5c0 {
    void sub_07ca740();
    void f_7ca5c0(void* x1);
};
struct C_7ca5c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7ca5c0_2 {
    char _0[0xb0];
    Wide mb0;
};
struct C_7ca5c0_3 {
    void* m0;
    char _8[0x18];
    C_7ca5c0_1* m20;
    char _28[0x8];
};
struct C_7ca5c0_4 {
    void sub_00296f0(void*, void*);
    C_7ca5c0_2* m0;
    Owner* m8;
};
extern char data_1b51818;
void C_7ca5c0::f_7ca5c0(void* x1) {
    C_7ca5c0_1* x0_2p;
    Owner* x19_2;
    Owner* x20_2;
    C_7ca5c0_2* x8_5;
    C_7ca5c0_2* x8_8;
    C_7ca5c0_3 fr10;
    C_7ca5c0_4 fr0;
    fr10.m0 = &data_1b51818;
    fr10.m20 = (C_7ca5c0_1*)&fr10;
    {
    auto c4_ = [&]() INLINE {
        C_7ca5c0_1* x0_9e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_9e) {
            x0_9e->v4();
        } else {
            if (x0_9e) {
                x0_9e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_00296f0(x1, &fr10);
    c4.on = false;
    }
    x0_2p = fr10.m20;
    if ((void*)&fr10 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x8_5 = fr0.m0;
    x20_2 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_5, (Owner*)x20_2))) {
        x8_8 = fr0.m0;
        put16(x8_8->mb0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
    sub_07ca740();
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7ca740 {
struct C_7ca740;
struct C_7ca740_1;
struct C_7ca740_2;
struct C_7ca740_3;
struct C_7ca740 {
    void f_7ca740();
    char _0[0x20];
    C_7ca740_2* m20;
    C_7ca740_2* m28;
};
struct C_7ca740_1 {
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
struct C_7ca740_2 {
    C_7ca740_1* m0;
    C_7ca740_3* m8;
};
struct C_7ca740_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_7ca740::f_7ca740() {
    C_7ca740_1* x0_1;
    C_7ca740_2* x20_1;
    C_7ca740_3* x20_2;
    C_7ca740_2* x21_1;
    C_7ca740_2* x22_2;
    C_7ca740_1* x8_3;
    x21_1 = m20;
    x20_1 = m28;
    if (x21_1 == x20_1) {
        goto L7ca7d8;
    }
L7ca764:;
    x0_1 = x21_1->m0;
    x0_1->v21(1);
    x8_3 = x21_1->m0;
    x21_1 = x21_1 + 1;
    x8_3->m1c4 = 1;
    if (x20_1 != x21_1) {
        goto L7ca764;
    }
n2:;
    x21_1 = m20;
    x22_2 = m28;
L7ca78c:;
    if (x22_2 == x21_1) {
        goto L7ca7d8;
    }
L7ca794:;
    x20_2 = x22_2[-1].m8;
    x22_2 = x22_2 - 1;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7ca78c;
    }
n5:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x22_2 != x21_1) {
        goto L7ca794;
    }
L7ca7d8:;
    m28 = x21_1;
}
}

namespace at_7ca7f0 {
struct C_7ca7f0_0;
struct C_7ca7f0_1;
struct C_7ca7f0_0 {
    void sub_07ca860(void*);
    void sub_07ca8d0(void*);
    char _0[0x20];
    C_7ca7f0_1* m20;
    char _28[0x8];
};
struct C_7ca7f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* f_7ca7f0(void* x0, void* x1) {
    C_7ca7f0_0 fr0;
    fr0.sub_07ca860(x1);
    fr0.sub_07ca8d0(x0);
    C_7ca7f0_1* x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    return x0;
}
}

namespace at_7caa20 {
struct C_7caa20_5;
struct C_7caa20;
struct C_7caa20_1;
struct C_7caa20_2;
struct C_7caa20_3;
struct C_7caa20_4;
struct C_7caa20_5 {
};
struct C_7caa20 {
    void f_7caa20(C_7caa20_4* x1);
    char _0[0xb0];
    C_7caa20_5 mb0;
};
struct C_7caa20_1 {
    void sub_07caad0(void*);
    char _0[0x20];
    C_7caa20_3* m20;
    char _28[0x8];
};
struct C_7caa20_2 {
    virtual void v0();
    virtual void v1();
    virtual C_7caa20_3* v2();
    virtual void v3(void*);
};
struct C_7caa20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7caa20_4 {
    char _0[0x20];
    C_7caa20_2* m20;
};
void C_7caa20::f_7caa20(C_7caa20_4* x1) {
    C_7caa20_1 fr0;
    void* x19_1 = &mb0;
    C_7caa20_2* x0_1 = x1->m20;
    if (x0_1) {
        if ((void*)x1 == (void*)x0_1) {
            fr0.m20 = (C_7caa20_3*)&fr0;
            x0_1->v3(&fr0);
        } else {
            fr0.m20 = x0_1->v2();
        }
    } else {
        fr0.m20 = nullptr;
    }
    fr0.sub_07caad0(x19_1);
    C_7caa20_3* x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_7cac10 {
struct C_7cac10;
struct C_7cac10_1;
struct C_7cac10 {
    void f_7cac10(C_7cac10_1* x1);
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    char _30[0x10];
    void* m40;
    Owner* m48;
    unsigned m50;
};
struct C_7cac10_1 {
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    unsigned m30;
    char _34[0x4];
    void* m38;
    Owner* m40;
};
void C_7cac10::f_7cac10(C_7cac10_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    void* x9_2 = x1->m10;
    Owner* x8_2 = x1->m18;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x21_2 = m18;
    m10 = x9_2;
    m18 = x8_2;
    if (x21_2) {
        x21_2->__release_shared();
    }
    void* x9_3 = x1->m20;
    Owner* x8_3 = x1->m28;
    if (x8_3) {
        x8_3->__add_shared();
    }
    Owner* x21_3 = m28;
    m20 = x9_3;
    m28 = x8_3;
    if (x21_3) {
        x21_3->__release_shared();
    }
    m50 = x1->m30;
    void* x9_5 = x1->m38;
    Owner* x8_6 = x1->m40;
    if (x8_6) {
        x8_6->__add_shared();
    }
    Owner* x20_2 = m48;
    m40 = x9_5;
    m48 = x8_6;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_7cb410 {
struct C_7cb410;
struct C_7cb410_1;
struct C_7cb410 {
    unsigned f_7cb410();
    char _0[0x20];
    C_7cb410_1* m20;
    Owner* m28;
    char _30[0x10];
    void* m40;
};
struct C_7cb410_1 {
    char _0[0x43];
    unsigned char m43;
};
unsigned C_7cb410::f_7cb410() {
    Owner* x19_1;
    unsigned x20_1;
    C_7cb410_1* x8_1;
    x8_1 = m20;
    x19_1 = m28;
    if (!x19_1) {
        goto L7cb438;
    }
n1:;
    x19_1->__add_shared();
L7cb438:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto L7cb458;
    }
n3:;
    x20_1 = (m40 != nullptr);
    if (x19_1) {
        goto L7cb460;
    }
    goto L7cb478;
L7cb458:;
    x20_1 = 0;
    if (!x19_1) {
        goto L7cb478;
    }
L7cb460:;
    x19_1->__release_shared();
L7cb478:;
    return x20_1;
}
}

namespace at_7cb4b0 {
struct C_7cb4b0_0;
struct C_7cb4b0_1;
struct C_7cb4b0_2;
struct C_7cb4b0_3;
struct C_7cb4b0_4;
struct C_7cb4b0_5;
struct C_7cb4b0_0 {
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
    virtual C_7cb4b0_4* v24(unsigned);
};
struct C_7cb4b0_1 {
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
    virtual unsigned long v23();
};
struct C_7cb4b0_2 {
    unsigned m0;
};
struct C_7cb4b0_3 {
    C_7cb4b0_0* m0;
};
struct C_7cb4b0_4 {
    C_7cb4b0_5* m0;
};
struct C_7cb4b0_5 {
    char _0[0x18];
    C_7cb4b0_1* m18;
};
void f_7cb4b0(C_7cb4b0_2* __restrict x0, C_7cb4b0_3* x1) noexcept {
    C_7cb4b0_0* x0_1;
    C_7cb4b0_0* x0_3;
    C_7cb4b0_1* x0_5;
    unsigned long x8_8;
    x0_1 = x1->m0;
    if (!x0_1 || x0_1->v23((unsigned)(unsigned long)x1) == 0) {
        x8_8 = 0;
    } else {
        x0_3 = x1->m0;
        x0_5 = x0_3->v24(0)->m0->m18;
        x8_8 = x0_5->v23() >> 5 & 134217727;
    }
    x0->m0 = (unsigned)x8_8;
}
}

namespace at_7cb780 {
struct Own;
struct C_7cb780_0;
struct C_7cb780_1;
struct C_7cb780_2;
struct C_7cb780_3;
struct C_7cb780_4;
struct C_7cb780_5;
struct C_7cb780_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7cb780_1 {
    void sub_10d4ee0(void*, void*);
};
struct C_7cb780_2 {
    char _0[0x58];
    C_7cb780_1* m58;
};
struct C_7cb780_3 {
    void* m0;
    unsigned long m8;
};
struct C_7cb780_4 {
    void* m0;
    unsigned long m8;
    char _10[0x10];
    C_7cb780_0* m20;
    char _28[0x8];
};
struct C_7cb780_5 {
    void sub_00edca0(void*, void*);
    C_7cb780_2* m0;
    Owner* m8;
};
extern char data_16dc7b9;
extern char data_16de584;
extern char data_1b5bf68;
void f_7cb780(void* x0) {
    C_7cb780_0* x0_2p;
    C_7cb780_1* x0_3;
    Owner* x19_1;
    Owner* x19_2;
    C_7cb780_2* x8_5;
    C_7cb780_2* x8_8;
    C_7cb780_3 fr40;
    C_7cb780_4 fr10;
    C_7cb780_5 fr0;
    fr10.m0 = &data_1b5bf68;
    fr10.m20 = (C_7cb780_0*)&fr10;
    {
    auto c10_ = [&]() INLINE {
        C_7cb780_0* x0_12e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_12e) {
            x0_12e->v4();
        } else {
            if (x0_12e) {
                x0_12e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr0.sub_00edca0(x0, &fr10);
    c10.on = false;
    }
    x0_2p = fr10.m20;
    if ((void*)&fr10 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x8_5 = fr0.m0;
    x19_1 = fr0.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_5, (Owner*)x19_1))) {
        x8_8 = fr0.m0;
        fr40.m0 = &data_16de584;
        fr40.m8 = 9;
        x0_3 = x8_8->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            {
            auto c11_ = [&]() INLINE {
                Owner* x20_3e = fr0.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c11_)> c11{c11_, true};
            x0_3->sub_10d4ee0(&fr10, &fr40);
            c11.on = false;
            }
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7cbdb0 {
struct C_7cbdb0;
struct C_7cbdb0_1;
struct C_7cbdb0_2;
struct C_7cbdb0 {
    void f_7cbdb0(C_7cbdb0_1* x1);
    char _0[0x54];
    float m54;
    unsigned m58;
    unsigned m5c;
    char _60[0x8];
    C_7cbdb0_2* m68;
    void* m70;
    char _78[0xc];
    float m84;
    char _88[0xc];
    unsigned char m94;
};
struct C_7cbdb0_1 {
    void sub_07cb530();
};
struct C_7cbdb0_2 {
    void sub_07c6380(void*, void*);
};
void C_7cbdb0::f_7cbdb0(C_7cbdb0_1* x1) {
    if (!(m84 <= 1.1754943508222875e-38f)) {
        m84 = 0;
        m68->sub_07c6380(m70, &nn::util::Vector3f::ConstantZero);
        x1->sub_07cb530();
        m5c = 120;
        m94 = 0;
        m54 = 0.008333334f;
        m58 = 0;
    }
}
}

namespace at_7cc630 {
struct Own;
struct C_7cc630;
struct C_7cc630_1;
struct C_7cc630_2;
struct C_7cc630_3;
struct C_7cc630_4;
struct C_7cc630_5;
struct C_7cc630 {
    void f_7cc630() noexcept;
    char _0[0x70];
    C_7cc630_2* m70;
    void* m78;
    char _80[0xa8];
    unsigned char m128;
    char _129[0x3];
    unsigned m12c;
    unsigned char m130;
    unsigned char m131;
    unsigned char m132;
    unsigned char m133;
};
struct C_7cc630_1 {
    void* m0;
};
struct C_7cc630_2 {
    char _0[0x68];
    C_7cc630_3* m68;
    unsigned m70;
};
struct C_7cc630_3 {
    C_7cc630_4* m0;
    C_7cc630_5* m8;
    char _10[0x50];
    unsigned m60;
};
struct C_7cc630_4 {
    char _0[0xa];
    unsigned char ma;
    unsigned char mb;
    unsigned char mc;
};
struct C_7cc630_5 {
    char _0[0x76];
    unsigned char m76;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_7cc630_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void C_7cc630::f_7cc630() noexcept {
    C_7cc630_1* x0_4;
    void* x20_1;
    C_7cc630_2* x8_1;
    C_7cc630_3* x8_4;
    C_7cc630_2* x9_3;
    unsigned long x9_4;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m70;
    x20_1 = m78;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        return;
    }
    x9_3 = m70;
    x8_4 = x9_3->m68;
    if (x8_4) {
        x9_4 = x9_3->m70;
        if ((unsigned)x9_4 >= 8) {
            x0_4 = lib___cxa_allocate_exception(16);
            cw.on = true;
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e02e0);
            cw.on = false;
            x0_4->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x0_4, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
        }
        x8_4 = (C_7cc630_3*)((unsigned long)((char*)x8_4 + x9_4 * 944) + 64);
L7cc6b4:;
        m128 = 1;
        m12c = x8_4->m60;
        m130 = x8_4->m0->ma;
        m131 = x8_4->m0->mb;
        m132 = x8_4->m0->mc;
        m133 = x8_4->m8->m76;
        return;
    }
    goto L7cc6b4;
}
}

namespace at_7cd560 {
struct C_7cd560;
struct C_7cd560_5;
struct C_7cd560_1;
struct C_7cd560_6;
struct C_7cd560_2;
struct C_7cd560_3;
struct C_7cd560_4;
struct C_7cd560 {
    unsigned long f_7cd560(C_7cd560_4* x1);
    char _0[0x8];
    C_7cd560_1* m8;
};
struct C_7cd560_5 {
    void sub_07cd600(void*);
};
struct C_7cd560_1 {
    char _0[0xb0];
    C_7cd560_5 mb0;
    char _b1[0x7];
    C_7cd560_2* mb8;
    C_7cd560_2* mc0;
};
struct C_7cd560_6 {
};
struct C_7cd560_2 {
    C_7cd560_3* m0;
    Owner* m8;
    C_7cd560_6 m10;
};
struct C_7cd560_3 {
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
    virtual unsigned v22(void*);
};
struct C_7cd560_4 {
    C_7cd560_3* m0;
    Owner* m8;
};
unsigned long C_7cd560::f_7cd560(C_7cd560_4* x1) {
    C_7cd560_1* x20_1 = m8;
    if (x1->m0->v22(x1) >> 0 & 1) {
        x1->m0->v21(0);
        C_7cd560_2* x8_5 = x20_1->mb8;
        if (x8_5 == x20_1->mc0) {
            x20_1->mb0.sub_07cd600(x1);
        } else {
            x8_5->m0 = x1->m0;
            Owner* x9_3 = x1->m8;
            x8_5->m8 = x9_3;
            if (x9_3) {
                x9_3->__add_shared();
            }
            x20_1->mb8 = (C_7cd560_2*)&x20_1->mb8->m10;
        }
    }
    return 1;
}
}

}
// family 0x07c02f0 _ZN3per9at_7c02f08C_7c02f08f_7c02f0EPvPNS0_10C_7c02f0_1E
// family 0x07c0420 _ZN3per9at_7c04208C_7c04208f_7c0420Ev
// family 0x07c3070 _ZN3per9at_7c30708C_7c30708f_7c3070Ev
// family 0x07c3160 _ZN3per9at_7c31608C_7c31608f_7c3160Ev
// family 0x07c32f0 _ZN3per9at_7c32f08C_7c32f08f_7c32f0Ev
// family 0x07c33e0 _ZN3per9at_7c33e08C_7c33e08f_7c33e0Ev
// family 0x07c35c0 _ZN3per9at_7c35c08C_7c35c08f_7c35c0EPNS0_10C_7c35c0_1Ef
// family 0x07c3780 _ZN3per9at_7c37808C_7c37808f_7c3780Ev
// family 0x07c4130 _ZN3per9at_7c41308C_7c41308f_7c4130Ev
// family 0x07c4380 _ZN3per9at_7c43808C_7c43808f_7c4380Ev
// family 0x07c44a0 _ZN3per9at_7c44a08C_7c44a08f_7c44a0Ev
// family 0x07c4b40 _ZN3per9at_7c4b408C_7c4b408f_7c4b40Ev
// family 0x07c4c00 _ZN3per9at_7c4c008f_7c4c00EPNS0_10C_7c4c00_1EPv
// family 0x07c5790 _ZN3per9at_7c57908C_7c57908f_7c5790EPNS0_10C_7c5790_1EDv4_f
// family 0x07c6380 _ZN3per9at_7c63808f_7c6380EPNS0_10C_7c6380_2ES2_PNS0_10C_7c6380_4E
// family 0x07c6570 _ZN3per9at_7c65708C_7c65708f_7c6570EPv
// family 0x07c6620 _ZN3per9at_7c66208C_7c66208f_7c6620EPv
// family 0x07c68d0 _ZN3per9at_7c68d08C_7c68d08f_7c68d0EPv
// family 0x07c7420 _ZN3per9at_7c74208C_7c74208f_7c7420EPv
// family 0x07c7630 _ZN3per9at_7c76308f_7c7630EPNS0_10C_7c7630_0EPNS0_10C_7c7630_1E
// family 0x07c8950 _ZN3per9at_7c89508C_7c89508f_7c8950EPv
// family 0x07c8ee0 _ZN3per9at_7c8ee08C_7c8ee08f_7c8ee0Ev
// family 0x07c8f80 _ZN3per9at_7c8f808f_7c8f80EPv
// family 0x07c9550 _ZN3per9at_7c95508f_7c9550EPvPNS0_10C_7c9550_0E
// family 0x07c9cc0 _ZN3per9at_7c9cc08f_7c9cc0EPvPNS0_10C_7c9cc0_2E
// family 0x07c9e00 _ZN3per9at_7c9e008C_7c9e008f_7c9e00EPNS0_10C_7c9e00_4E
// family 0x07ca5c0 _ZN3per9at_7ca5c08C_7ca5c08f_7ca5c0EPv
// family 0x07ca740 _ZN3per9at_7ca7408C_7ca7408f_7ca740Ev
// family 0x07ca7f0 _ZN3per9at_7ca7f08f_7ca7f0EPvS1_
// family 0x07caa20 _ZN3per9at_7caa208C_7caa208f_7caa20EPNS0_10C_7caa20_4E
// family 0x07cac10 _ZN3per9at_7cac108C_7cac108f_7cac10EPNS0_10C_7cac10_1E
// family 0x07cb410 _ZN3per9at_7cb4108C_7cb4108f_7cb410Ev
// family 0x07cb4b0 _ZN3per9at_7cb4b08f_7cb4b0EPNS0_10C_7cb4b0_2EPNS0_10C_7cb4b0_3E
// family 0x07cb780 _ZN3per9at_7cb7808f_7cb780EPv
// family 0x07cbdb0 _ZN3per9at_7cbdb08C_7cbdb08f_7cbdb0EPNS0_10C_7cbdb0_1E
// family 0x07cc630 _ZN3per9at_7cc6308C_7cc6308f_7cc630Ev
// family 0x07cd560 _ZN3per9at_7cd5608C_7cd5608f_7cd560EPNS0_10C_7cd560_4E
