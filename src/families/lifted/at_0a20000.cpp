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
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_a20850 {
struct C_a20850;
struct C_a20850_1;
struct C_a20850 {
    void f_a20850();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_a20850_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_a20850_1 {
    void sub_00a94a0();
};
extern char data_1b59008;
extern char data_1b59050;
extern char data_1b59098;
extern char data_1bea7e0;
void C_a20850::f_a20850() {
    m0 = &data_1bea7e0;
    m8 = &data_1b59008;
    m40.~recursive_mutex();
    m28->sub_00a94a0();
    m8 = &data_1b59050;
    m10 = &data_1b59098;
    m18 = nullptr;
}
}

namespace at_a21210 {
struct C_a21210;
struct C_a21210_1;
struct C_a21210_2;
struct C_a21210 {
    void f_a21210(C_a21210_2* x1, bool p2);
    C_a21210_1* m0;
    void* m8;
};
struct C_a21210_1 {
    void sub_0a212e0(bool, V4);
};
struct C_a21210_2 {
    char _0[0x20];
    V4 m20;
};
void C_a21210::f_a21210(C_a21210_2* x1, bool p2) {
    C_a21210_1* x8_1 = m0;
    void* x22_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x22_1))) {
        return;
    }
    V4 q0_1 = x1->m20;
    m0->sub_0a212e0(p2, q0_1);
}
}

namespace at_a212e0 {
struct C_a212e0_0;
struct C_a212e0_1;
struct C_a212e0_0 {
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
    virtual void v38(unsigned);
};
struct C_a212e0_1 {
    void sub_0a1eb60(void*);
    C_a212e0_0* m0;
    Owner* m8;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
void f_a212e0(void* x0, bool p1, V4 q0) {
    V4 q0_3;
    C_a212e0_0* x0_2;
    Owner* x19_2;
    unsigned x20_1;
    C_a212e0_1 fr0;
    q0_3 = (p1 ? -1 : 0) ? vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), q0) : q0;
    if (vGet(q0_3, 1) <= 0.5f) {
        x20_1 = (unsigned)(long)(atan2f(vGet(q0_3, 0), vGet(q0_3, 2)) * 2147483648.0f / 3.1415927410125732f) + 536870912 >> 30;
        fr0.sub_0a1eb60(x0);
        x0_2 = fr0.m0;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_2->v38(x20_1);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_a21720 {
struct C_a21720;
struct C_a21720_1;
struct C_a21720_2;
struct C_a21720 {
    void f_a21720();
    char _0[0x8];
    C_a21720_2* m8;
    char _10[0x10];
    void* m20;
    C_a21720_1* m28;
    void* m30;
    unsigned m38;
    char _3c[0x4];
    std::__1::recursive_mutex m40;
};
struct C_a21720_1 {
    void sub_00a94a0();
};
struct C_a21720_2 {
    char _0[0x30];
    void* m30;
};
void C_a21720::f_a21720() {
    void* x8_2 = m8->m30;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)&m8, 0);
    m40.lock();
    __atomic_store_n(&m38, 0, __ATOMIC_RELEASE);
    m28->sub_00a94a0();
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
    m40.unlock();
}
}

namespace at_a23190 {
struct C_a23190;
struct C_a23190_1;
struct C_a23190_2;
struct C_a23190 {
    void sub_0943e90(void*, void*, void*);
    void f_a23190(void* x1);
    void* m0;
};
struct C_a23190_1 {
    void* m0;
    unsigned long m8;
};
struct C_a23190_2 {
    void* m0;
    void* m8;
};
extern char data_16ba4f9;
extern char data_1beaa90;
void C_a23190::f_a23190(void* x1) {
    C_a23190_1 fr10;
    C_a23190_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ba4f9;
    fr10.m8 = 14;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1beaa90;
}
}

namespace at_a23f00 {
struct C_a23f00;
struct C_a23f00_1;
struct C_a23f00_2;
struct C_a23f00_3;
struct C_a23f00_4;
struct C_a23f00 {
    V4 f_a23f00(unsigned long x1, unsigned long x2);
    char _0[0x118];
    unsigned long m118;
    unsigned long m120;
};
struct C_a23f00_1 {
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_a23f00_4* m20;
};
struct C_a23f00_2 {
    char _0[0x30];
    unsigned short m30;
};
struct C_a23f00_3 {
    float m0;
    float m4;
    float m8;
};
struct C_a23f00_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned long v7(unsigned, unsigned long);
    virtual void v8();
    virtual C_a23f00_3* v9(unsigned);
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
V4 C_a23f00::f_a23f00(unsigned long x1, unsigned long x2) {
    unsigned long x8_1 = m118;
    if ((long)(m120 - x8_1) >> 3 > x1) {
        C_a23f00_1* x20_1 = *(C_a23f00_1**)((char*)x8_1 + (x1 << 3));
        C_a23f00_2* x8_4 = (C_a23f00_2*)(x20_1->m20->v7(x20_1->m18, x2) + (x2 << 1));
        C_a23f00_3* x0_4 = x20_1->m20->v9(x8_4->m30);
        return vSet(vSet(vSet(vMake(0.0f, 0.0f, 0.0f, 0.0f), 0, x0_4->m0), 1, x0_4->m4), 2, x0_4->m8);
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m118);
}
}

namespace at_a24980 {
struct C_a24980 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void f_a24980();
    char _8[0xb0];
    unsigned mb8;
    char _bc[0x27];
    unsigned char me3;
};
void C_a24980::f_a24980() {
    if (!(v3() >> 0 & 1) && !(v6() >> 0 & 1)) {
        me3 = 1;
        mb8 = 0;
    }
}
}

namespace at_a24a20 {
struct C_a24a20_0;
struct C_a24a20_1;
struct C_a24a20_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    char _8[0xb0];
    unsigned mb8;
    char _bc[0x27];
    unsigned char me3;
};
struct C_a24a20_1 {
    void* m0;
};
void f_a24a20(C_a24a20_1* x0) {
    C_a24a20_0* x19_1 = (C_a24a20_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (!(x19_1->v3() >> 0 & 1) && !(x19_1->v6() >> 0 & 1)) {
        x19_1->me3 = 1;
        x19_1->mb8 = 0;
    }
}
}

namespace at_a24a80 {
struct C_a24a80_0 {
    void* m0;
};
unsigned long f_a24a80(C_a24a80_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 227);
}
}

namespace at_a24aa0 {
struct C_a24aa0;
struct C_a24aa0_1;
struct C_a24aa0 {
    void f_a24aa0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x10];
    Owner* m38;
    void* m40;
    void* m48;
    void* m50;
    char _58[0x8];
    C_a24aa0_1* m60;
    char _68[0x10];
    std::__1::recursive_mutex m78;
    char _79[0x6f];
    void* me8;
    void* mf0;
};
struct C_a24aa0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1beae70;
void C_a24aa0::f_a24aa0() {
    m0 = &data_1beae70;
    me8 = ((char*)&data_1beae70 + 112);
    m40 = &data_1b59608;
    mf0 = ((char*)&data_1beae70 + 184);
    m78.~recursive_mutex();
    m60->sub_00b0b60();
    Owner* x20_1 = m38;
    m40 = &data_1b59650;
    m48 = &data_1b59698;
    m50 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m20;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a24bd0 {
struct C_a24bd0;
struct C_a24bd0_1;
struct C_a24bd0_2;
struct C_a24bd0_3;
struct C_a24bd0_4;
struct C_a24bd0 {
    unsigned f_a24bd0();
    char _0[0x18];
    C_a24bd0_2* m18;
    char _20[0x8];
    unsigned long m28;
    char _30[0x70];
    V4 ma0;
    char _b0[0x28];
    unsigned long md8;
    unsigned char me0;
    unsigned char me1;
};
struct C_a24bd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual C_a24bd0_4* v7(unsigned);
};
struct C_a24bd0_2 {
    V4 sub_0a23f00(unsigned long, unsigned long);
    char _0[0x118];
    unsigned long m118;
    unsigned long m120;
};
struct C_a24bd0_3 {
    char _0[0x18];
    unsigned m18;
    char _1c[0x4];
    C_a24bd0_1* m20;
};
struct C_a24bd0_4 {
    char _0[0x2c];
    unsigned short m2c;
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
unsigned C_a24bd0::f_a24bd0() {
    C_a24bd0_1* x0_1;
    C_a24bd0_2* x0_3;
    unsigned x0_4;
    unsigned long x10_1;
    unsigned long x10_2;
    unsigned long x1_2;
    unsigned long x2_1;
    unsigned long x8_1;
    C_a24bd0_3* x8_2;
    unsigned x8_5;
    C_a24bd0_2* x9_1;
    unsigned long x9_2;
    x9_1 = m18;
    x10_1 = x9_1->m118;
    x8_1 = m28;
    if ((long)(x9_1->m120 - x10_1) >> 3 <= x8_1) {
        goto La24cb0;
    }
n1:;
    x8_2 = *(C_a24bd0_3**)((char*)x10_1 + (x8_1 << 3));
    x0_1 = x8_2->m20;
    x10_2 = x0_1->v7(x8_2->m18)->m2c;
    x8_5 = me0;
    x9_2 = md8;
    if (x8_5 >> 0 & 1) {
        goto La24c38;
    }
n2:;
    if (x9_2 >= x10_2 - 1) {
        goto La24c64;
    }
n3:;
    x2_1 = x9_2 + 1;
    goto La24c40;
La24c38:;
    if (x9_2 == 0) {
        goto La24c70;
    }
La24c3c:;
    x2_1 = x9_2 - 1;
La24c40:;
    x0_3 = m18;
    x1_2 = m28;
    md8 = x2_1;
    x0_4 = 0;
    ma0 = x0_3->sub_0a23f00(x1_2, x2_1);
La24c58:;
    return x0_4;
La24c64:;
    if (x8_5 >> 1 & 1) {
        goto La24c84;
    }
La24c68:;
    x0_4 = 1;
    goto La24c58;
La24c70:;
    if (!(x8_5 >> 1 & 1)) {
        goto La24c68;
    }
n6:;
    if (me1 == 0) {
        goto La24ca0;
    }
n7:;
    x2_1 = x10_2 - 1;
    goto La24c40;
La24c84:;
    if (me1 == 0) {
        goto La24c94;
    }
n8:;
    x2_1 = 0;
    goto La24c40;
La24c94:;
    me0 = x8_5 ^ 1;
    goto La24c3c;
La24ca0:;
    me0 = x8_5 ^ 1;
    x2_1 = 1;
    goto La24c40;
La24cb0:;
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&x9_1->m118);
}
}

namespace at_a25970 {
struct C_a25970 {
    void sub_001de40();
    void f_a25970();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
};
void C_a25970::f_a25970() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_001de40();
}
}

namespace at_a26f20 {
struct C_a26f20;
struct C_a26f20_1;
struct C_a26f20_2;
struct C_a26f20 {
    void sub_0943e90(void*, void*, void*);
    void f_a26f20(void* x1);
    void* m0;
};
struct C_a26f20_1 {
    void* m0;
    unsigned long m8;
};
struct C_a26f20_2 {
    void* m0;
    void* m8;
};
extern char data_16de2b3;
extern char data_1beb198;
void C_a26f20::f_a26f20(void* x1) {
    C_a26f20_1 fr10;
    C_a26f20_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16de2b3;
    fr10.m8 = 10;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1beb198;
}
}

namespace at_a27600 {
struct C_a27600;
struct C_a27600_1;
struct C_a27600_2;
struct C_a27600_3;
struct C_a27600_4;
struct C_a27600_5;
struct C_a27600 {
    unsigned f_a27600(C_a27600_4* x1, C_a27600_5* x2);
    void* m0;
};
struct C_a27600_1 {
    void* m0;
};
struct C_a27600_2 {
    unsigned char m0;
};
struct C_a27600_3 {
    unsigned char m0;
};
struct C_a27600_4 {
    void sub_0a27690(void*);
};
struct C_a27600_5 {
    C_a27600_2* m0;
    void* m8;
};
extern C_a27600_3 data_16d0aac;
extern char data_16d0ab4;
unsigned C_a27600::f_a27600(C_a27600_4* x1, C_a27600_5* x2) {
    C_a27600_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 8) {
        return 0;
    }
    void* x10_2 = m0;
    C_a27600_3* x11_2 = &data_16d0aac;
    C_a27600_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16d0ab4) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_0a27690(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_a277b0 {
struct C_a277b0;
struct C_a277b0_1;
struct C_a277b0 {
    void sub_0a279d0(void*);
    void f_a277b0(void* x1);
};
struct C_a277b0_1 {
    void sub_0a27870(void*);
    void* m0;
    Owner* m8;
};
void C_a277b0::f_a277b0(void* x1) {
    Owner* x19_2;
    C_a277b0_1 fr0;
    fr0.sub_0a27870(x1);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0a279d0(fr0.m0);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a2abd0 {
struct C_a2abd0;
struct C_a2abd0_1;
struct C_a2abd0_2;
struct C_a2abd0 {
    void f_a2abd0();
    char _0[0x2a8];
    void* m2a8;
};
struct C_a2abd0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_a2abd0_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_24(void*, void*, void*, unsigned, float) __asm__("placedv:24");
extern char data_16d28f6;
void C_a2abd0::f_a2abd0() {
    C_a2abd0_1 fr10;
    C_a2abd0_2 fr0;
    void* x0_1 = m2a8;
    fr0.m0 = &data_16d28f6;
    fr0.m8 = 4;
    put<24, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 0, 0.10000000149011612f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_a2ac70 {
struct C_a2ac70_3;
struct C_a2ac70;
struct C_a2ac70_1;
struct C_a2ac70_2;
struct C_a2ac70_3 {
    void sub_0a29c40(unsigned);
};
struct C_a2ac70 {
    void f_a2ac70();
    char _0[0x2a8];
    C_a2ac70_2* m2a8;
    char _2b0[0x10];
    C_a2ac70_3 m2c0;
};
struct C_a2ac70_1 {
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
};
struct C_a2ac70_2 {
    char _0[0xe8];
    C_a2ac70_1* me8;
    Owner* mf0;
};
void C_a2ac70::f_a2ac70() {
    C_a2ac70_1* x0_1;
    bool x0_2;
    Owner* x19_1;
    C_a2ac70_2* x8_1;
    x8_1 = m2a8;
    x0_1 = x8_1->me8;
    x19_1 = x8_1->mf0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = x0_1->v23(0);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (!x0_2) {
        return;
    }
    m2c0.sub_0a29c40(0);
}
}

namespace at_a2d200 {
struct C_a2d200;
struct C_a2d200_1;
struct C_a2d200_2;
struct C_a2d200 {
    void sub_0943e90(void*, void*, void*);
    void f_a2d200(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_a2d200_1 {
    void* m0;
    unsigned long m8;
};
struct C_a2d200_2 {
    void* m0;
    void* m8;
};
extern char data_16e6d15;
extern char data_1bebe08;
void C_a2d200::f_a2d200(void* x1) {
    C_a2d200_1 fr10;
    C_a2d200_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16e6d15;
    fr10.m8 = 7;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bebe08;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

}
// family 0x0a20850 _ZN3per9at_a208508C_a208508f_a20850Ev
// family 0x0a21210 _ZN3per9at_a212108C_a212108f_a21210EPNS0_10C_a21210_2Eb
// family 0x0a212e0 _ZN3per9at_a212e08f_a212e0EPvbDv4_f
// family 0x0a21720 _ZN3per9at_a217208C_a217208f_a21720Ev
// family 0x0a23190 _ZN3per9at_a231908C_a231908f_a23190EPv
// family 0x0a23f00 _ZN3per9at_a23f008C_a23f008f_a23f00Emm
// family 0x0a24980 _ZN3per9at_a249808C_a249808f_a24980Ev
// family 0x0a24a20 _ZN3per9at_a24a208f_a24a20EPNS0_10C_a24a20_1E
// family 0x0a24a80 _ZN3per9at_a24a808f_a24a80EPNS0_10C_a24a80_0E
// family 0x0a24aa0 _ZN3per9at_a24aa08C_a24aa08f_a24aa0Ev
// family 0x0a24bd0 _ZN3per9at_a24bd08C_a24bd08f_a24bd0Ev
// family 0x0a25970 _ZN3per9at_a259708C_a259708f_a25970Ev
// family 0x0a26f20 _ZN3per9at_a26f208C_a26f208f_a26f20EPv
// family 0x0a27600 _ZN3per9at_a276008C_a276008f_a27600EPNS0_10C_a27600_4EPNS0_10C_a27600_5E
// family 0x0a277b0 _ZN3per9at_a277b08C_a277b08f_a277b0EPv
// family 0x0a2abd0 _ZN3per9at_a2abd08C_a2abd08f_a2abd0Ev
// family 0x0a2ac70 _ZN3per9at_a2ac708C_a2ac708f_a2ac70Ev
// family 0x0a2d200 _ZN3per9at_a2d2008C_a2d2008f_a2d200EPv
