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
namespace at_7d02a0 {
struct Own;
struct C_7d02a0;
struct C_7d02a0_1;
struct C_7d02a0 {
    void f_7d02a0();
    char _0[0x1c];
    unsigned char m1c;
    char _1d[0x263];
    C_7d02a0_1* m280;
    void* m288;
    char _290[0x84];
    unsigned m314;
    unsigned m318;
};
struct C_7d02a0_1 {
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
void C_7d02a0::f_7d02a0() {
    C_7d02a0_1* x8_1 = m280;
    void* x20_1 = m288;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_7d02a0_1* x0_1 = m280;
        x0_1->v21(0);
    }
    unsigned x8_6 = m314;
    if ((int)x8_6 >= (int)m318) {
        m1c = 1;
    }
}
}

namespace at_7d0370 {
struct C_7d0370_2;
struct C_7d0370_1;
struct C_7d0370;
struct C_7d0370_2 {
    unsigned sub_07c6490();
};
struct C_7d0370_1 {
    void sub_07d07d0(unsigned);
};
struct C_7d0370 {
    void sub_07d0e40();
    void f_7d0370();
    char _0[0x10];
    C_7d0370_1 m10;
    char _11[0xb];
    unsigned char m1c;
    char _1d[0x2a3];
    C_7d0370_2 m2c0;
    char _2c1[0x53];
    unsigned m314;
    unsigned m318;
    char _31c[0x2];
    unsigned char m31e;
    char _31f[0x2];
    unsigned char m321;
};
void C_7d0370::f_7d0370() {
    if (m1c != 0) {
        if (m321 != 0 && !(m2c0.sub_07c6490() >> 0 & 1) || m31e != 0) {
            return;
        }
        m10.sub_07d07d0(4);
        return;
    }
    if ((int)m314 >= (int)m318) {
        if (m321 != 0) {
            sub_07d0e40();
        }
        m1c = 1;
    }
}
}

namespace at_7d03f0 {
struct C_7d03f0;
struct C_7d03f0_1;
struct C_7d03f0 {
    void f_7d03f0();
    char _0[0x2c8];
    C_7d03f0_1* m2c8;
    void* m2d0;
    char _2d8[0xc];
    unsigned m2e4;
};
struct C_7d03f0_1 {
    void sub_07c6380(void*, void*);
};
void C_7d03f0::f_7d03f0() {
    m2e4 = 0;
    m2c8->sub_07c6380(m2d0, &nn::util::Vector3f::ConstantZero);
}
}

namespace at_7d0420 {
struct C_7d0420_2;
struct C_7d0420;
struct C_7d0420_1;
struct C_7d0420_2 {
    unsigned sub_07c6490();
};
struct C_7d0420 {
    void sub_07d0e40();
    void f_7d0420();
    char _0[0x1c];
    unsigned char m1c;
    char _1d[0x213];
    C_7d0420_1* m230;
    char _238[0x88];
    C_7d0420_2 m2c0;
    char _2c1[0x53];
    unsigned m314;
    unsigned m318;
    char _31c[0x5];
    unsigned char m321;
};
struct C_7d0420_1 {
    char _0[0x250];
    unsigned char m250;
};
void C_7d0420::f_7d0420() {
    if (m1c != 0) {
        if (m2c0.sub_07c6490() >> 0 & 1) {
            m230->m250 = 1;
        }
    } else {
        if ((int)m314 >= (int)m318) {
            if (m321 != 0) {
                sub_07d0e40();
            }
            m1c = 1;
        }
    }
}
}

namespace at_7d04b0 {
struct Own;
struct C_7d04b0;
struct C_7d04b0_1;
struct C_7d04b0_2;
struct C_7d04b0_3;
struct C_7d04b0 {
    void f_7d04b0();
    char _0[0x280];
    C_7d04b0_1* m280;
    void* m288;
    C_7d04b0_2* m290;
    C_7d04b0_2* m298;
    char _2a0[0x67];
    unsigned char m307;
    char _308[0x4];
    unsigned m30c;
};
struct C_7d04b0_1 {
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
struct C_7d04b0_2 {
    C_7d04b0_3* m0;
};
struct C_7d04b0_3 {
    void sub_07d0c70();
};
void C_7d04b0::f_7d04b0() {
    C_7d04b0_1* x8_1 = m280;
    void* x20_1 = m288;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_7d04b0_1* x0_1 = m280;
        x0_1->v21(1);
    } else {
        C_7d04b0_2* x20_2 = m290;
        C_7d04b0_2* x21_2 = m298;
        while (x20_2 != (__typeof__(x20_2))x21_2) {
            C_7d04b0_3* x0_4 = x20_2->m0;
            x20_2 = x20_2 + 1;
            x0_4->sub_07d0c70();
        }
    }
    m307 = 0;
    m30c = 0;
}
}

namespace at_7d0c70 {
struct Own;
struct C_7d0c70;
struct C_7d0c70_1;
struct C_7d0c70_2;
struct C_7d0c70 {
    void f_7d0c70();
    C_7d0c70_2* m0;
    Owner* m8;
};
struct C_7d0c70_1 {
    void sub_07d0d90();
    C_7d0c70_2* m0;
    Owner* m8;
};
struct C_7d0c70_2 {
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
void C_7d0c70::f_7d0c70() {
    C_7d0c70_1 fr0;
    C_7d0c70_2* x8_1 = m0;
    Owner* x20_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_7d0c70_2* x0_1 = m0;
        x0_1->v21(1);
        C_7d0c70_2* x8_801 = m0;
        Owner* x19_2 = m8;
        fr0.m0 = x8_801;
        fr0.m8 = x19_2;
        if (x19_2) {
            x19_2->__add_shared();
            fr0.sub_07d0d90();
            x19_2->__release_shared();
        } else {
            fr0.sub_07d0d90();
        }
    }
}
}

namespace at_7d0d90 {
struct C_7d0d90;
struct C_7d0d90_1;
struct C_7d0d90_2;
struct C_7d0d90_3;
struct C_7d0d90_4;
struct C_7d0d90_5;
struct C_7d0d90 {
    void f_7d0d90();
    C_7d0d90_1* m0;
};
struct C_7d0d90_1 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
    virtual C_7d0d90_4* v24(unsigned);
};
struct C_7d0d90_2 {
    unsigned long m0;
    void* m8;
};
struct C_7d0d90_3 {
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
    virtual Pair v23();
};
struct C_7d0d90_4 {
    C_7d0d90_5* m0;
};
struct C_7d0d90_5 {
    char _0[0x18];
    C_7d0d90_3* m18;
};
void C_7d0d90::f_7d0d90() {
    C_7d0d90_1* x0_8;
    C_7d0d90_2 fr0;
    C_7d0d90_1* x0_1 = m0;
    if (x0_1 && x0_1->v23() != 0) {
        unsigned x20_1 = 0;
        do {
            C_7d0d90_1* x0_3 = m0;
            C_7d0d90_3* x0_5 = x0_3->v24(x20_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
            unsigned long x0_6 = pairA(pr1);
            fr0.m0 = x0_6;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (unsigned)x0_6 & 0xffffffe0 | 1;
            C_7d0d90_1* x0_7 = m0;
            x0_7->v19(x20_1, &fr0);
            x0_8 = m0;
            x20_1 = x20_1 + 1;
        } while (x20_1 < x0_8->v23());
    }
}
}

namespace at_7d21e0 {
struct C_7d21e0;
struct C_7d21e0_1;
struct C_7d21e0_2;
struct C_7d21e0 {
    void f_7d21e0(C_7d21e0_2* x1);
    unsigned char m0;
};
struct C_7d21e0_1 {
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
struct C_7d21e0_2 {
    C_7d21e0_1* m0;
    void* m8;
};
void C_7d21e0::f_7d21e0(C_7d21e0_2* x1) {
    C_7d21e0_1* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    x1->m0->v21(m0);
}
}

namespace at_7d2b60 {
struct C_7d2b60;
struct C_7d2b60_1;
struct C_7d2b60_2;
struct C_7d2b60 {
    void f_7d2b60(C_7d2b60_2* x1);
    C_7d2b60_1* m0;
};
struct C_7d2b60_1 {
    char _0[0x31e];
    unsigned char m31e;
};
struct C_7d2b60_2 {
    void* m0;
    Owner* m8;
};
void C_7d2b60::f_7d2b60(C_7d2b60_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_7d2b60_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m31e = 0;
        x19_1->__release_shared();
        x19_1->__release_shared();
    } else {
        x8_1->m31e = 0;
    }
}
}

namespace at_7d3070 {
struct C_7d3070;
struct C_7d3070_1;
struct C_7d3070_2;
struct C_7d3070 {
    void f_7d3070(C_7d3070_2* x1);
    C_7d3070_1* m0;
};
struct C_7d3070_1 {
    char _0[0x31e];
    unsigned char m31e;
};
struct C_7d3070_2 {
    void* m0;
    Owner* m8;
};
void C_7d3070::f_7d3070(C_7d3070_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_7d3070_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m31e = 1;
        x19_1->__release_shared();
        x19_1->__release_shared();
    } else {
        x8_1->m31e = 1;
    }
}
}

namespace at_7d31c0 {
struct C_7d31c0;
struct C_7d31c0_1;
struct C_7d31c0_2;
struct C_7d31c0_3;
struct C_7d31c0 {
    void f_7d31c0(C_7d31c0_2* x1, void* x2, C_7d31c0_3* x3);
    char _0[0x8];
    C_7d31c0_1* m8;
};
struct C_7d31c0_1 {
    void sub_07d31f0(unsigned, V4, V4);
    char _0[0x1d];
    unsigned char m1d;
};
struct C_7d31c0_2 {
    unsigned short m0;
};
struct C_7d31c0_3 {
    char _0[0x30];
    V4 m30;
    char _40[0x20];
    V4 m60;
};
void C_7d31c0::f_7d31c0(C_7d31c0_2* x1, void* x2, C_7d31c0_3* x3) {
    C_7d31c0_1* x0_1 = m8;
    if (x0_1->m1d == 3) {
        x0_1->sub_07d31f0(x1->m0, x3->m30, x3->m60);
        return;
    }
}
}

namespace at_7d31f0 {
struct C_7d31f0 {
    void f_7d31f0(unsigned char p1, V4 q0, V4 q1);
    char _0[0x2f0];
    V4 m2f0;
};
void C_7d31f0::f_7d31f0(unsigned char p1, V4 q0, V4 q1) {
    if (p1 == 1) {
        V4 q0_1 = vSub(q0, q1);
        V4 q0_71 = vLong(q0_1, 5.0f);
        if (vGet(vDot(q0_1, q0_1), 0) != 0.0f) {
            m2f0 = q0_71;
        }
    }
}
}

namespace at_7d3ca0 {
struct C_7d3ca0;
struct C_7d3ca0_1;
struct C_7d3ca0 {
    unsigned f_7d3ca0();
    char _0[0x210];
    C_7d3ca0_1* m210;
    Owner* m218;
    void* m220;
};
struct C_7d3ca0_1 {
    char _0[0x43];
    unsigned char m43;
};
unsigned C_7d3ca0::f_7d3ca0() {
    Owner* x19_1;
    unsigned x20_1;
    C_7d3ca0_1* x8_1;
    x8_1 = m210;
    x19_1 = m218;
    if (!x19_1) {
        goto L7d3ccc;
    }
n1:;
    x19_1->__add_shared();
L7d3ccc:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto L7d3cec;
    }
n3:;
    x20_1 = (m220 != nullptr);
    if (x19_1) {
        goto L7d3cf4;
    }
    goto L7d3d0c;
L7d3cec:;
    x20_1 = 0;
    if (!x19_1) {
        goto L7d3d0c;
    }
L7d3cf4:;
    x19_1->__release_shared();
L7d3d0c:;
    return x20_1;
}
}

namespace at_7d3dd0 {
struct C_7d3dd0;
struct C_7d3dd0_5;
struct C_7d3dd0_1;
struct C_7d3dd0_6;
struct C_7d3dd0_2;
struct C_7d3dd0_3;
struct C_7d3dd0_4;
struct C_7d3dd0 {
    unsigned long f_7d3dd0(C_7d3dd0_4* x1);
    char _0[0x8];
    C_7d3dd0_1* m8;
};
struct C_7d3dd0_5 {
    void sub_07cd600(void*);
};
struct C_7d3dd0_1 {
    char _0[0x2a8];
    C_7d3dd0_5 m2a8;
    char _2a9[0x7];
    C_7d3dd0_2* m2b0;
    C_7d3dd0_2* m2b8;
};
struct C_7d3dd0_6 {
};
struct C_7d3dd0_2 {
    C_7d3dd0_3* m0;
    Owner* m8;
    C_7d3dd0_6 m10;
};
struct C_7d3dd0_3 {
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
    virtual unsigned v22(void*);
};
struct C_7d3dd0_4 {
    C_7d3dd0_3* m0;
    Owner* m8;
};
unsigned long C_7d3dd0::f_7d3dd0(C_7d3dd0_4* x1) {
    C_7d3dd0_1* x20_1 = m8;
    if (x1->m0->v22(x1) >> 0 & 1) {
        C_7d3dd0_2* x8_3 = x20_1->m2b0;
        if (x8_3 == x20_1->m2b8) {
            x20_1->m2a8.sub_07cd600(x1);
        } else {
            x8_3->m0 = x1->m0;
            Owner* x9_3 = x1->m8;
            x8_3->m8 = x9_3;
            if (x9_3) {
                x9_3->__add_shared();
            }
            x20_1->m2b0 = (C_7d3dd0_2*)&x20_1->m2b0->m10;
        }
    }
    return 1;
}
}

namespace at_7d4450 {
struct C_7d4450;
struct C_7d4450_1;
struct C_7d4450 {
    void f_7d4450();
    void* m0;
    void* m8;
    void* m10;
};
struct C_7d4450_1 {
    char _0[0x8];
    Owner* m8;
};
void C_7d4450::f_7d4450() {
    void* x22_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x22_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_7d4450_1* x20_1 = *(C_7d4450_1**)((char*)x8_1 - 8);
        *(C_7d4450_1**)((char*)x8_1 - 8) = nullptr;
        if (x20_1) {
            Owner* x21_1 = x20_1->m8;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_7d4f90 {
struct C_7d4f90;
struct C_7d4f90_1;
struct C_7d4f90_2;
struct C_7d4f90_3;
struct C_7d4f90_4;
struct C_7d4f90_5;
struct C_7d4f90 {
    void f_7d4f90(unsigned p1);
    C_7d4f90_1* m0;
};
struct C_7d4f90_1 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_7d4f90_4* v24(unsigned);
};
struct C_7d4f90_2 {
    unsigned long m0;
    void* m8;
};
struct C_7d4f90_3 {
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
    virtual Pair v23();
};
struct C_7d4f90_4 {
    C_7d4f90_5* m0;
};
struct C_7d4f90_5 {
    char _0[0x18];
    C_7d4f90_3* m18;
};
void C_7d4f90::f_7d4f90(unsigned p1) {
    C_7d4f90_1* x0_8;
    C_7d4f90_2 fr0;
    C_7d4f90_1* x0_1 = m0;
    if (x0_1 && x0_1->v23(p1) != 0) {
        unsigned x8_5 = (p1 & -p1) - 1;
        unsigned x8_8 = (x8_5 & 1431655765) + (x8_5 >> 1 & 1431655765);
        unsigned x8_11 = (x8_8 & 858993459) + (x8_8 >> 2 & 858993459);
        unsigned x8_14 = (x8_11 & 117901063) + (x8_11 >> 4 & 117901063);
        unsigned x8_17 = (x8_14 & 983055) + (x8_14 >> 8 & 983055);
        unsigned x20_1 = 0;
        do {
            C_7d4f90_1* x0_3 = m0;
            C_7d4f90_3* x0_5 = x0_3->v24(x20_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
            unsigned long x0_6 = pairA(pr1);
            fr0.m0 = x0_6;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = (x8_17 >> 16) + x8_17 & 63 | (unsigned)x0_6 & 0xffffffe0;
            C_7d4f90_1* x0_7 = m0;
            x0_7->v19(x20_1, &fr0);
            x0_8 = m0;
            x20_1 = x20_1 + 1;
        } while (x20_1 < (*(unsigned (***)(void*))x0_8)[23]((void*)x0_8));
    }
}
}

namespace at_7d50a0 {
struct C_7d50a0_2;
struct C_7d50a0;
struct C_7d50a0_1;
struct C_7d50a0_3;
struct C_7d50a0_2 {
    void sub_07d07d0(unsigned);
};
struct C_7d50a0 {
    void f_7d50a0();
    char _0[0x10];
    C_7d50a0_2 m10;
    char _11[0x25f];
    C_7d50a0_1* m270;
    void* m278;
    char _280[0x48];
    C_7d50a0_3* m2c8;
    void* m2d0;
    char _2d8[0xc];
    float m2e4;
    char _2e8[0x28];
    float m310;
    unsigned m314;
    unsigned m318;
    unsigned short m31c;
    char _31e[0x2];
    unsigned char m320;
};
struct C_7d50a0_1 {
    float sub_0e3e210();
};
struct C_7d50a0_3 {
    float sub_07c6380(void*, void*);
};
void C_7d50a0::f_7d50a0() {
    if (!(m2e4 <= 1.1754943508222875e-38f)) {
        m2e4 = 0;
        m2c8->sub_07c6380(m2d0, (void*)(&nn::util::Vector3f::ConstantZero));
        if (m320 != 0) {
            C_7d50a0_1* x8_3 = m270;
            void* x20_1 = m278;
            if (isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
                m270->sub_0e3e210();
            }
        }
        unsigned x8_6 = m31c;
        unsigned x8_7 = (x8_6 == 0 ? 360 : x8_6);
        m314 = 0;
        m310 = 1.0f / (float)x8_7;
        m318 = x8_7;
        m10.sub_07d07d0(1);
        return;
    }
}
}

namespace at_7d55f0 {
struct C_7d55f0_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_7d55f0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern char data_1bbbb28;
unsigned long f_7d55f0(unsigned long x0) {
    C_7d55f0_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 9) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)&data_1bbbb28 + (x0 << 3);
}
}

namespace at_7d5670 {
struct Own;
struct C_7d5670_4;
struct C_7d5670;
struct C_7d5670_1;
struct C_7d5670_2;
struct C_7d5670_3;
struct C_7d5670_4 {
};
struct C_7d5670 {
    void f_7d5670(C_7d5670_3* x1);
    char _0[0x280];
    C_7d5670_1* m280;
    Owner* m288;
    char _290[0xa0];
    C_7d5670_4 m330;
    char _331[0x2f];
    unsigned m360;
};
struct C_7d5670_1 {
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
    char _8[0xf080];
    C_7d5670_2* mf088;
};
struct C_7d5670_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
    virtual void v5(unsigned);
};
struct C_7d5670_3 {
    C_7d5670_1* m0;
    Owner* m8;
};
void C_7d5670::f_7d5670(C_7d5670_3* x1) {
    C_7d5670_1* x0_1;
    C_7d5670_2* x0_2;
    C_7d5670_2* x0_6;
    unsigned x1_3;
    Owner* x20_2;
    Owner* x21_1;
    Owner* x21_2;
    bool x21_3;
    C_7d5670_1* x8_1;
    C_7d5670_1* x8_4;
    x8_1 = m280;
    x21_1 = m288;
    if (!isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
L7d56c4:;
        x8_4 = x1->m0;
    } else {
        x1_3 = m360;
        if (x1_3 != 0) {
            x0_6 = m280->mf088;
            x0_6->v5(x1_3);
            m360 = 0;
            x8_4 = x1->m0;
        } else {
            goto L7d56c4;
        }
    }
    x20_2 = x1->m8;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = m288;
    m280 = x8_4;
    m288 = x20_2;
    if (!x21_2) {
        if (x20_2) {
L7d578c:;
            x20_2->__add_shared();
        }
    } else {
        x21_2->__release_shared();
        x20_2 = m288;
        x8_4 = m280;
        if (x20_2) {
            goto L7d578c;
        }
    }
    x21_3 = isAlive((const void*)x8_4);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (x21_3) {
        x0_1 = m280;
        x0_1->v21(0);
        x0_2 = m280->mf088;
        m360 = x0_2->v4(&m330);
    }
}
}

namespace at_7d5860 {
struct C_7d5860;
struct C_7d5860_1;
struct C_7d5860 {
    void f_7d5860();
    char _0[0x230];
    C_7d5860_1* m230;
    void* m238;
};
struct C_7d5860_1 {
    char _0[0x251];
    unsigned char m251;
};
void C_7d5860::f_7d5860() {
    C_7d5860_1* x8_1 = m230;
    void* x20_1 = m238;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m230->m251 = 1;
    }
}
}

namespace at_7d5910 {
struct C_7d5910;
struct C_7d5910_1;
struct C_7d5910_2;
struct C_7d5910_3;
struct C_7d5910_4;
struct C_7d5910_5;
struct C_7d5910 {
    void f_7d5910(C_7d5910_5* x1);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_7d5910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_7d5910_2 {
    void* m0;
    char _8[0x18];
    C_7d5910_1* m20;
    char _28[0x8];
};
struct C_7d5910_3 {
    void* m0;
    C_7d5910* m8;
    char _10[0x10];
    C_7d5910_1* m20;
    char _28[0x8];
};
struct C_7d5910_4 {
    void sub_00296f0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_7d5910_5 {
    void sub_0fa8f20(void*);
};
extern char data_1b51818;
extern char data_1bbbb80;
void C_7d5910::f_7d5910(C_7d5910_5* x1) {
    C_7d5910_1* x0_2p;
    C_7d5910_1* x0_4p;
    Owner* x19_2;
    Owner* x20_2;
    void* x8_9;
    Owner* x9_1;
    C_7d5910_2 fr40;
    C_7d5910_3 fr10;
    C_7d5910_4 fr0;
    fr10.m0 = &data_1bbbb80;
    fr10.m8 = this;
    fr10.m20 = (C_7d5910_1*)&fr10;
    {
    auto c10_ = [&]() INLINE {
        C_7d5910_1* x0_10e = fr10.m20;
        if ((void*)&fr10 == (void*)x0_10e) {
            x0_10e->v4();
        } else {
            if (x0_10e) {
                x0_10e->v5();
            }
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    x1->sub_0fa8f20(&fr10);
    c10.on = false;
    }
    x0_2p = fr10.m20;
    if ((void*)&fr10 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    fr40.m0 = &data_1b51818;
    fr40.m20 = (C_7d5910_1*)&fr40;
    {
    auto c11_ = [&]() INLINE {
        C_7d5910_1* x0_10e = fr40.m20;
        if ((void*)&fr40 != (void*)x0_10e) {
            if (x0_10e) {
                x0_10e->v5();
            }
        } else {
            x0_10e->v4();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr0.sub_00296f0(x1, &fr40);
    c11.on = false;
    }
    x0_4p = fr40.m20;
    if ((void*)&fr40 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    x8_9 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x20_2 = m10;
    m8 = x8_9;
    m10 = x9_1;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7d5f60 {
struct Own;
struct C_7d5f60;
struct C_7d5f60_1;
struct C_7d5f60_2;
struct C_7d5f60_3;
struct C_7d5f60 {
    void f_7d5f60();
    char _0[0x18];
    C_7d5f60_3* m18;
    C_7d5f60_3* m20;
};
struct C_7d5f60_1 {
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
struct C_7d5f60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7d5f60_3 {
    C_7d5f60_1* m0;
    C_7d5f60_2* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_7d5f60::f_7d5f60() {
    C_7d5f60_1* x0_1;
    C_7d5f60_2* x20_1;
    C_7d5f60_2* x20_2;
    C_7d5f60_3* x21_1;
    C_7d5f60_3* x22_1;
    C_7d5f60_3* x22_2;
    C_7d5f60_1* x8_1;
    bool x8_4;
    x21_1 = m18;
    x22_1 = m20;
    if (x21_1 != x22_1) {
        do {
            x8_1 = x21_1->m0;
            x20_1 = x21_1->m8;
            if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
                x0_1 = x21_1->m0;
                x8_4 = isActive((const void*)x0_1);
                x0_1->m40 = x0_1->m40 | 4;
                if (x8_4 != isActive((const void*)x0_1)) {
                    [&]() INLINE noexcept { x0_1->v10(); }();
                }
            }
            x21_1 = x21_1 + 1;
        } while (x21_1 != x22_1);
        x21_1 = m18;
        x22_2 = m20;
        do {
L7d6034:;
            if (x22_2 != x21_1) {
                do {
                    x20_2 = x22_2[-1].m8;
                    x22_2 = x22_2 - 1;
                    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                        break;
                    }
                    x20_2->v2();
                    ((Owner*)x20_2)->__release_weak();
                    if (x22_2 != x21_1) {
                        continue;
                    }
                    m20 = x21_1;
                    return;
                } while (1);
                goto L7d6034;
            }
            break;
        } while (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL));
    }
    m20 = x21_1;
}
}

namespace at_7d6f30 {
struct C_7d6f30;
struct C_7d6f30_1;
struct C_7d6f30_2;
struct C_7d6f30 {
    void f_7d6f30();
    void* m0;
    char _8[0x8];
    C_7d6f30_2* m10;
};
struct C_7d6f30_1 {
    C_7d6f30_1* m0;
};
struct C_7d6f30_2 {
    C_7d6f30_1* m0;
};
void C_7d6f30::f_7d6f30() {
    C_7d6f30_1* x21_1;
    C_7d6f30_2* x0_1 = m10;
    if (x0_1) {
        C_7d6f30_1* x20_1 = x0_1->m0;
        ::operator delete(x0_1);
        if (x20_1) {
            do {
                x21_1 = x20_1->m0;
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1);
        }
    }
    void* x0_3 = m0;
    m0 = nullptr;
    if (x0_3) {
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_7d6ff0 {
struct C_7d6ff0;
struct C_7d6ff0_1;
struct C_7d6ff0_4;
struct C_7d6ff0_2;
struct C_7d6ff0_3;
struct C_7d6ff0_5;
struct C_7d6ff0 {
    void f_7d6ff0();
    char _0[0x4];
    unsigned m4;
    char _8[0x88];
    int m90;
};
struct C_7d6ff0_1 {
    void* m0;
};
struct C_7d6ff0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
struct C_7d6ff0_2 {
    char _0[0x1390];
    unsigned m1390;
    char _1394[0x5c];
    C_7d6ff0_4 m13f0;
};
struct C_7d6ff0_3 {
    char _0[0x590];
    C_7d6ff0_5* m590;
};
struct C_7d6ff0_5 {
    char _0[0x10];
    C_7d6ff0_2* m10;
};
void sub_0007370();
void sub_001bcf0();
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_7d6ff0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_7d6ff0::f_7d6ff0() {
    C_7d6ff0_1* x0_6;
    C_7d6ff0_2* x20_2;
    C_7d6ff0_3* x8_1;
    unsigned long x9_1;
    x8_1 = (C_7d6ff0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x9_1 = (long)m90;
    if ((unsigned)x9_1 >= 32) {
        x0_6 = lib___cxa_allocate_exception(16);
        {
        auto c12_ = [&]() INLINE {
            lib___cxa_free_exception(x0_6);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16e02e0);
        c12.on = false;
        }
        x0_6->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_6, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x20_2 = x8_1->m590->m10;
    if ((unsigned long)((char*)x20_2 + x9_1 * 156) + 16 == (unsigned long)this) {
        itself(x20_2->m13f0).v6(this);
        m90 = 0xffffffff;
        m4 = 0;
        x20_2->m1390 = x20_2->m1390 - 1;
    }
}
}

namespace at_7d80a0 {
struct C_7d80a0;
struct C_7d80a0_1;
struct C_7d80a0_2;
struct C_7d80a0 {
    void f_7d80a0(C_7d80a0_2* x1);
    char _0[0x8];
    C_7d80a0_1* m8;
};
struct C_7d80a0_1 {
    void sub_07d80b0(void*, unsigned);
    char _0[0xf0];
    unsigned mf0;
};
struct C_7d80a0_2 {
    void* m0;
};
void C_7d80a0::f_7d80a0(C_7d80a0_2* x1) {
    C_7d80a0_1* x0_1 = m8;
    x0_1->sub_07d80b0(x1->m0, x0_1->mf0);
}
}

namespace at_7d8620 {
struct C_7d8620;
struct C_7d8620_8;
struct C_7d8620_1;
struct C_7d8620_9;
struct C_7d8620_2;
struct C_7d8620_10;
struct C_7d8620_3;
struct C_7d8620_4;
struct C_7d8620_5;
struct C_7d8620_6;
struct C_7d8620_7;
struct C_7d8620 {
    void f_7d8620(C_7d8620_5* x1, C_7d8620_6* x2, C_7d8620_7* x3);
    char _0[0x8];
    C_7d8620_2* m8;
};
struct C_7d8620_8 {
};
struct C_7d8620_1 {
    char _0[0xf0];
    C_7d8620_8 mf0;
    char _f1[0x1f];
    void* m110;
};
struct C_7d8620_9 {
    C_7d8620_4* sub_07d86c0(void*, void*);
};
struct C_7d8620_2 {
    void sub_07d88a0(void*, void*, unsigned, float);
    void sub_07d9fc0(void*, void*, unsigned);
    char _0[0x58];
    C_7d8620_9 m58;
};
struct C_7d8620_10 {
};
struct C_7d8620_3 {
    char _0[0xf0];
    C_7d8620_10 mf0;
    char _f1[0x1f];
    void* m110;
};
struct C_7d8620_4 {
    char _0[0x20];
    void* m20;
};
struct C_7d8620_5 {
    C_7d8620_1* m0;
};
struct C_7d8620_6 {
    C_7d8620_3* m0;
};
struct C_7d8620_7 {
    float m0;
};
LOCAL void C_7d8620::f_7d8620(C_7d8620_5* x1, C_7d8620_6* x2, C_7d8620_7* x3) {
    C_7d8620_1* x8_1 = x1->m0;
    if (x8_1) {
        C_7d8620_2* x19_1 = m8;
        C_7d8620_3* x22_1 = x2->m0;
        void* x1_1 = &x8_1->mf0;
        void* x2_1 = x8_1->m110;
        if (x22_1) {
            float s8_1 = x3->m0;
            C_7d8620_4* x0_2 = x19_1->m58.sub_07d86c0(x1_1, x2_1);
            if (x0_2) {
                C_7d8620_4* x0_4 = x19_1->m58.sub_07d86c0(&x22_1->mf0, x22_1->m110);
                if (x0_4) {
                    x19_1->sub_07d88a0(x0_2->m20, x0_4->m20, 10, s8_1);
                }
            }
        } else {
            x19_1->sub_07d9fc0(x1_1, x2_1, 10);
        }
    }
}
}

namespace at_7d9fc0 {
struct C_7d9fc0_2;
struct C_7d9fc0;
struct C_7d9fc0_1;
struct C_7d9fc0_2 {
    C_7d9fc0_1* sub_07d86c0(void*, void*);
};
struct C_7d9fc0 {
    void sub_07d88a0(void*, void*, unsigned, float);
    void f_7d9fc0(void* x1, void* x2, unsigned p3);
    char _0[0x58];
    C_7d9fc0_2 m58;
};
struct C_7d9fc0_1 {
    char _0[0x20];
    void* m20;
};
void C_7d9fc0::f_7d9fc0(void* x1, void* x2, unsigned p3) {
    C_7d9fc0_1* x0_2 = m58.sub_07d86c0(x1, x2);
    if (!x0_2) {
        return;
    }
    void* x1_1 = x0_2->m20;
    sub_07d88a0(x1_1, x1_1, p3, 1.0f);
}
}

namespace at_7db8e0 {
struct C_7db8e0;
struct C_7db8e0_2;
struct C_7db8e0_3;
struct C_7db8e0_4;
struct C_7db8e0_5;
struct C_7db8e0_6;
struct C_7db8e0_7;
struct C_7db8e0_8;
struct C_7db8e0_9;
struct C_7db8e0_10;
struct C_7db8e0_11;
struct C_7db8e0_12;
struct C_7db8e0_13;
struct C_7db8e0_14;
struct C_7db8e0_15;
struct C_7db8e0_16;
struct C_7db8e0_17;
struct C_7db8e0_18;
struct C_7db8e0_19;
struct C_7db8e0_20;
struct C_7db8e0_21;
struct C_7db8e0_22;
struct C_7db8e0_23;
struct C_7db8e0_24;
struct C_7db8e0_25;
struct C_7db8e0_26;
struct C_7db8e0_27;
struct C_7db8e0_28;
struct C_7db8e0_29;
struct C_7db8e0_30;
struct C_7db8e0_31;
struct C_7db8e0_32;
struct C_7db8e0_33;
struct C_7db8e0_1;
struct C_7db8e0 {
    void f_7db8e0(C_7db8e0_1* x1);
    C_7db8e0_1* m0;
    C_7db8e0_1* m8;
    unsigned m10;
};
struct C_7db8e0_2 {
};
struct C_7db8e0_3 {
};
struct C_7db8e0_4 {
};
struct C_7db8e0_5 {
};
struct C_7db8e0_6 {
};
struct C_7db8e0_7 {
};
struct C_7db8e0_8 {
};
struct C_7db8e0_9 {
};
struct C_7db8e0_10 {
};
struct C_7db8e0_11 {
};
struct C_7db8e0_12 {
};
struct C_7db8e0_13 {
};
struct C_7db8e0_14 {
};
struct C_7db8e0_15 {
};
struct C_7db8e0_16 {
};
struct C_7db8e0_17 {
};
struct C_7db8e0_18 {
};
struct C_7db8e0_19 {
};
struct C_7db8e0_20 {
};
struct C_7db8e0_21 {
};
struct C_7db8e0_22 {
};
struct C_7db8e0_23 {
};
struct C_7db8e0_24 {
};
struct C_7db8e0_25 {
};
struct C_7db8e0_26 {
};
struct C_7db8e0_27 {
};
struct C_7db8e0_28 {
};
struct C_7db8e0_29 {
};
struct C_7db8e0_30 {
};
struct C_7db8e0_31 {
};
struct C_7db8e0_32 {
};
struct C_7db8e0_33 {
};
struct C_7db8e0_1 {
    char _0[0x90];
    unsigned m90;
    char _94[0x8];
    C_7db8e0_2 m9c;
    char _9d[0x8f];
    unsigned m12c;
    char _130[0x8];
    C_7db8e0_3 m138;
    char _139[0x8f];
    unsigned m1c8;
    char _1cc[0x8];
    C_7db8e0_4 m1d4;
    char _1d5[0x8f];
    unsigned m264;
    char _268[0x8];
    C_7db8e0_5 m270;
    char _271[0x8f];
    unsigned m300;
    char _304[0x8];
    C_7db8e0_6 m30c;
    char _30d[0x8f];
    unsigned m39c;
    char _3a0[0x8];
    C_7db8e0_7 m3a8;
    char _3a9[0x8f];
    unsigned m438;
    char _43c[0x8];
    C_7db8e0_8 m444;
    char _445[0x8f];
    unsigned m4d4;
    char _4d8[0x8];
    C_7db8e0_9 m4e0;
    char _4e1[0x8f];
    unsigned m570;
    char _574[0x8];
    C_7db8e0_10 m57c;
    char _57d[0x8f];
    unsigned m60c;
    char _610[0x8];
    C_7db8e0_11 m618;
    char _619[0x8f];
    unsigned m6a8;
    char _6ac[0x8];
    C_7db8e0_12 m6b4;
    char _6b5[0x8f];
    unsigned m744;
    char _748[0x8];
    C_7db8e0_13 m750;
    char _751[0x8f];
    unsigned m7e0;
    char _7e4[0x8];
    C_7db8e0_14 m7ec;
    char _7ed[0x8f];
    unsigned m87c;
    char _880[0x8];
    C_7db8e0_15 m888;
    char _889[0x8f];
    unsigned m918;
    char _91c[0x8];
    C_7db8e0_16 m924;
    char _925[0x8f];
    unsigned m9b4;
    char _9b8[0x8];
    C_7db8e0_17 m9c0;
    char _9c1[0x8f];
    unsigned ma50;
    char _a54[0x8];
    C_7db8e0_18 ma5c;
    char _a5d[0x8f];
    unsigned maec;
    char _af0[0x8];
    C_7db8e0_19 maf8;
    char _af9[0x8f];
    unsigned mb88;
    char _b8c[0x8];
    C_7db8e0_20 mb94;
    char _b95[0x8f];
    unsigned mc24;
    char _c28[0x8];
    C_7db8e0_21 mc30;
    char _c31[0x8f];
    unsigned mcc0;
    char _cc4[0x8];
    C_7db8e0_22 mccc;
    char _ccd[0x8f];
    unsigned md5c;
    char _d60[0x8];
    C_7db8e0_23 md68;
    char _d69[0x8f];
    unsigned mdf8;
    char _dfc[0x8];
    C_7db8e0_24 me04;
    char _e05[0x8f];
    unsigned me94;
    char _e98[0x8];
    C_7db8e0_25 mea0;
    char _ea1[0x8f];
    unsigned mf30;
    char _f34[0x8];
    C_7db8e0_26 mf3c;
    char _f3d[0x8f];
    unsigned mfcc;
    char _fd0[0x8];
    C_7db8e0_27 mfd8;
    char _fd9[0x8f];
    unsigned m1068;
    char _106c[0x8];
    C_7db8e0_28 m1074;
    char _1075[0x8f];
    unsigned m1104;
    char _1108[0x8];
    C_7db8e0_29 m1110;
    char _1111[0x8f];
    unsigned m11a0;
    char _11a4[0x8];
    C_7db8e0_30 m11ac;
    char _11ad[0x8f];
    unsigned m123c;
    char _1240[0x8];
    C_7db8e0_31 m1248;
    char _1249[0x8f];
    unsigned m12d8;
    char _12dc[0x8];
    C_7db8e0_32 m12e4;
    char _12e5[0x8f];
    unsigned m1374;
    char _1378[0x8];
    C_7db8e0_33 m1380;
};
void C_7db8e0::f_7db8e0(C_7db8e0_1* x1) {
    m0 = x1;
    m8 = x1;
    m10 = 0;
    if (x1->m90 != 0xffffffff) {
        return;
    }
    m8 = (C_7db8e0_1*)&x1->m9c;
    if (x1->m12c == 0xffffffff) {
        m8 = (C_7db8e0_1*)&x1->m138;
        if (x1->m1c8 == 0xffffffff) {
            m8 = (C_7db8e0_1*)&x1->m1d4;
            if (x1->m264 == 0xffffffff) {
                m8 = (C_7db8e0_1*)&x1->m270;
                if (x1->m300 == 0xffffffff) {
                    m8 = (C_7db8e0_1*)&x1->m30c;
                    if (x1->m39c == 0xffffffff) {
                        m8 = (C_7db8e0_1*)&x1->m3a8;
                        if (x1->m438 == 0xffffffff) {
                            m8 = (C_7db8e0_1*)&x1->m444;
                            if (x1->m4d4 == 0xffffffff) {
                                m8 = (C_7db8e0_1*)&x1->m4e0;
                                if (x1->m570 == 0xffffffff) {
                                    m8 = (C_7db8e0_1*)&x1->m57c;
                                    if (x1->m60c == 0xffffffff) {
                                        m8 = (C_7db8e0_1*)&x1->m618;
                                        if (x1->m6a8 == 0xffffffff) {
                                            m8 = (C_7db8e0_1*)&x1->m6b4;
                                            if (x1->m744 == 0xffffffff) {
                                                m8 = (C_7db8e0_1*)&x1->m750;
                                                if (x1->m7e0 == 0xffffffff) {
                                                    m8 = (C_7db8e0_1*)&x1->m7ec;
                                                    if (x1->m87c == 0xffffffff) {
                                                        m8 = (C_7db8e0_1*)&x1->m888;
                                                        if (x1->m918 == 0xffffffff) {
                                                            m8 = (C_7db8e0_1*)&x1->m924;
                                                            if (x1->m9b4 == 0xffffffff) {
                                                                m8 = (C_7db8e0_1*)&x1->m9c0;
                                                                if (x1->ma50 == 0xffffffff) {
                                                                    m8 = (C_7db8e0_1*)&x1->ma5c;
                                                                    if (x1->maec == 0xffffffff) {
                                                                        m8 = (C_7db8e0_1*)&x1->maf8;
                                                                        if (x1->mb88 == 0xffffffff) {
                                                                            m8 = (C_7db8e0_1*)&x1->mb94;
                                                                            if (x1->mc24 == 0xffffffff) {
                                                                                m8 = (C_7db8e0_1*)&x1->mc30;
                                                                                if (x1->mcc0 == 0xffffffff) {
                                                                                    m8 = (C_7db8e0_1*)&x1->mccc;
                                                                                    if (x1->md5c == 0xffffffff) {
                                                                                        m8 = (C_7db8e0_1*)&x1->md68;
                                                                                        if (x1->mdf8 == 0xffffffff) {
                                                                                            m8 = (C_7db8e0_1*)&x1->me04;
                                                                                            if (x1->me94 == 0xffffffff) {
                                                                                                m8 = (C_7db8e0_1*)&x1->mea0;
                                                                                                if (x1->mf30 == 0xffffffff) {
                                                                                                    m8 = (C_7db8e0_1*)&x1->mf3c;
                                                                                                    if (x1->mfcc == 0xffffffff) {
                                                                                                        m8 = (C_7db8e0_1*)&x1->mfd8;
                                                                                                        if (x1->m1068 == 0xffffffff) {
                                                                                                            m8 = (C_7db8e0_1*)&x1->m1074;
                                                                                                            if (x1->m1104 == 0xffffffff) {
                                                                                                                m8 = (C_7db8e0_1*)&x1->m1110;
                                                                                                                if (x1->m11a0 == 0xffffffff) {
                                                                                                                    m8 = (C_7db8e0_1*)&x1->m11ac;
                                                                                                                    if (x1->m123c == 0xffffffff) {
                                                                                                                        m8 = (C_7db8e0_1*)&x1->m1248;
                                                                                                                        if (x1->m12d8 == 0xffffffff) {
                                                                                                                            m8 = (C_7db8e0_1*)&x1->m12e4;
                                                                                                                            if (x1->m1374 == 0xffffffff) {
                                                                                                                                m8 = (C_7db8e0_1*)&x1->m1380;
                                                                                                                                return;
                                                                                                                            }
                                                                                                                            return;
                                                                                                                        }
                                                                                                                        return;
                                                                                                                    }
                                                                                                                    return;
                                                                                                                }
                                                                                                                return;
                                                                                                            }
                                                                                                            return;
                                                                                                        }
                                                                                                        return;
                                                                                                    }
                                                                                                    return;
                                                                                                }
                                                                                                return;
                                                                                            }
                                                                                            return;
                                                                                        }
                                                                                        return;
                                                                                    }
                                                                                    return;
                                                                                }
                                                                                return;
                                                                            }
                                                                            return;
                                                                        }
                                                                        return;
                                                                    }
                                                                    return;
                                                                }
                                                                return;
                                                            }
                                                            return;
                                                        }
                                                        return;
                                                    }
                                                    return;
                                                }
                                                return;
                                            }
                                            return;
                                        }
                                        return;
                                    }
                                    return;
                                }
                                return;
                            }
                            return;
                        }
                        return;
                    }
                    return;
                }
                return;
            }
            return;
        }
        return;
    }
}
}

}
// family 0x07d02a0 _ZN3per9at_7d02a08C_7d02a08f_7d02a0Ev
// family 0x07d0370 _ZN3per9at_7d03708C_7d03708f_7d0370Ev
// family 0x07d03f0 _ZN3per9at_7d03f08C_7d03f08f_7d03f0Ev
// family 0x07d0420 _ZN3per9at_7d04208C_7d04208f_7d0420Ev
// family 0x07d04b0 _ZN3per9at_7d04b08C_7d04b08f_7d04b0Ev
// family 0x07d0c70 _ZN3per9at_7d0c708C_7d0c708f_7d0c70Ev
// family 0x07d0d90 _ZN3per9at_7d0d908C_7d0d908f_7d0d90Ev
// family 0x07d21e0 _ZN3per9at_7d21e08C_7d21e08f_7d21e0EPNS0_10C_7d21e0_2E
// family 0x07d2b60 _ZN3per9at_7d2b608C_7d2b608f_7d2b60EPNS0_10C_7d2b60_2E
// family 0x07d3070 _ZN3per9at_7d30708C_7d30708f_7d3070EPNS0_10C_7d3070_2E
// family 0x07d31c0 _ZN3per9at_7d31c08C_7d31c08f_7d31c0EPNS0_10C_7d31c0_2EPvPNS0_10C_7d31c0_3E
// family 0x07d31f0 _ZN3per9at_7d31f08C_7d31f08f_7d31f0EhDv4_fS2_
// family 0x07d3ca0 _ZN3per9at_7d3ca08C_7d3ca08f_7d3ca0Ev
// family 0x07d3dd0 _ZN3per9at_7d3dd08C_7d3dd08f_7d3dd0EPNS0_10C_7d3dd0_4E
// family 0x07d4450 _ZN3per9at_7d44508C_7d44508f_7d4450Ev
// family 0x07d4f90 _ZN3per9at_7d4f908C_7d4f908f_7d4f90Ej
// family 0x07d50a0 _ZN3per9at_7d50a08C_7d50a08f_7d50a0Ev
// family 0x07d55f0 _ZN3per9at_7d55f08f_7d55f0Em
// family 0x07d5670 _ZN3per9at_7d56708C_7d56708f_7d5670EPNS0_10C_7d5670_3E
// family 0x07d5860 _ZN3per9at_7d58608C_7d58608f_7d5860Ev
// family 0x07d5910 _ZN3per9at_7d59108C_7d59108f_7d5910EPNS0_10C_7d5910_5E
// family 0x07d5f60 _ZN3per9at_7d5f608C_7d5f608f_7d5f60Ev
// family 0x07d6f30 _ZN3per9at_7d6f308C_7d6f308f_7d6f30Ev
// family 0x07d6ff0 _ZN3per9at_7d6ff08C_7d6ff08f_7d6ff0Ev
// family 0x07d80a0 _ZN3per9at_7d80a08C_7d80a08f_7d80a0EPNS0_10C_7d80a0_2E
// family 0x07d8620 _ZN3per9at_7d86208C_7d86208f_7d8620EPNS0_10C_7d8620_5EPNS0_10C_7d8620_6EPNS0_10C_7d8620_7E
// family 0x07d9fc0 _ZN3per9at_7d9fc08C_7d9fc08f_7d9fc0EPvS2_j
// family 0x07db8e0 _ZN3per9at_7db8e08C_7db8e08f_7db8e0EPNS0_10C_7db8e0_1E
