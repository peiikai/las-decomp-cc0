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

namespace per {
namespace at_523bb0 {
struct C_523bb0_1;
struct C_523bb0;
struct C_523bb0_1 {
    void sub_0522d30(unsigned);
};
struct C_523bb0 {
    void f_523bb0();
    char _0[0xff0];
    C_523bb0_1 mff0;
    char _ff1[0x48f];
    short m1480;
    short m1482;
};
void C_523bb0::f_523bb0() {
    if ((int)m1480 < (int)m1482) {
        return;
    }
    mff0.sub_0522d30(3);
}
}

namespace at_5242e0 {
struct C_5242e0;
struct C_5242e0_1;
struct C_5242e0 {
    void f_5242e0();
    char _0[0x17c0];
    C_5242e0_1* m17c0;
};
struct C_5242e0_1 {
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
    virtual void v27(float);
};
void C_5242e0::f_5242e0() {
    m17c0->v27(1.0f);
}
}

namespace at_524520 {
struct C_524520_2;
struct C_524520;
struct C_524520_1;
struct C_524520_3;
struct C_524520_2 {
    void sub_0522d30(unsigned);
};
struct C_524520 {
    void f_524520();
    char _0[0xff0];
    C_524520_2 mff0;
    char _ff1[0x47f];
    C_524520_3* m1470;
    char _1478[0x44];
    unsigned m14bc;
    unsigned m14c0;
    char _14c4[0x2fc];
    C_524520_1* m17c0;
};
struct C_524520_1 {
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
struct C_524520_3 {
    char _0[0x100];
    float m100;
};
void C_524520::f_524520() {
    float s0_1 = m1470->m100;
    unsigned x8_2 = m14c0;
    unsigned x9_1 = m14bc;
    unsigned x10_1 = x8_2 - x9_1;
    unsigned x12_1 = (unsigned)(int)(s0_1 * (float)(int)x10_1);
    unsigned x12_2 = ((int)(x12_1 - 0) < 0 ? -x12_1 : x12_1);
    unsigned x12_3 = (x12_2 > 21474 ? x12_2 : 2147483647);
    unsigned x11_3 = (x12_3 > 11930464 ? x12_3 : 11930464);
    if (x11_3 != 2147483647) {
        if ((int)x10_1 <= (int)x11_3) {
            x8_2 = ((int)x10_1 < (int)-x11_3 ? x9_1 - x11_3 : x8_2);
        } else {
            x8_2 = x11_3 + x9_1;
        }
    }
    C_524520_1* x0_1 = m17c0;
    m14bc = x8_2;
    if (!(x0_1->v23(0) >> 0 & 1)) {
        return;
    }
    mff0.sub_0522d30(6);
}
}

namespace at_5249f0 {
struct C_5249f0 {
    void f_5249f0();
    char _0[0x15b0];
    unsigned m15b0;
};
void C_5249f0::f_5249f0() {
    m15b0 = m15b0 & 0xfffffffe;
}
}

namespace at_526360 {
struct C_526360;
struct C_526360_1;
struct C_526360_2;
struct C_526360 {
    void f_526360();
    char _0[0x14bc];
    unsigned m14bc;
    unsigned m14c0;
    char _14c4[0x10];
    unsigned m14d4;
    char _14d8[0xd8];
    unsigned m15b0;
    char _15b4[0x1dc];
    C_526360_2* m1790;
    char _1798[0x28];
    C_526360_1* m17c0;
};
struct C_526360_1 {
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
    virtual void v27(float);
};
struct C_526360_2 {
    char _0[0x171];
    unsigned char m171;
};
void C_526360::f_526360() {
    unsigned x8_1 = m14d4;
    m14bc = x8_1;
    m14c0 = x8_1;
    C_526360_1* x0_1 = m17c0;
    x0_1->v27(1.0f);
    m15b0 = m15b0 & 0xfffffffe;
    m1790->m171 = 1;
}
}

namespace at_526c60 {
struct C_526c60;
struct C_526c60_1;
struct C_526c60_2;
struct C_526c60_3;
struct C_526c60 {
    void f_526c60();
    char _0[0x8];
    C_526c60_2* m8;
};
struct C_526c60_1 {
    void sub_0522740(void*);
};
struct C_526c60_2 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x1888];
    C_526c60_1 m18a0;
};
struct C_526c60_3 {
    void sub_05225e0(void*, void*);
    char _0[0x8];
    Owner* m8;
};
void C_526c60::f_526c60() {
    C_526c60_1* x19_1;
    Owner* x19_2;
    C_526c60_2* x8_1;
    C_526c60_3 fr0;
    x8_1 = m8;
    x19_1 = &x8_1->m18a0;
    fr0.sub_05225e0(x8_1->m8, x8_1->m10);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x19_1->sub_0522740(&fr0);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_527430 {
struct C_527430;
struct C_527430_1;
struct C_527430_2;
struct C_527430 {
    unsigned long f_527430();
    char _0[0x8];
    C_527430_1* m8;
    Owner* m10;
};
struct C_527430_1 {
    char _0[0xc4];
    unsigned mc4;
    unsigned char mc8;
    char _c9[0x187];
    C_527430_2* m250;
};
struct C_527430_2 {
    char _0[0x78];
    unsigned char m78;
};
void sub_0022df0(unsigned, void*);
unsigned long C_527430::f_527430() {
    Owner* x0_1 = m10;
    if (x0_1) {
        Owner* x0_2 = x0_1->lock();
        if (x0_2) {
            C_527430_1* x8_1 = m8;
            if (x8_1 && (x8_1->mc8 != 3 || x8_1->mc4 == 0)) {
                C_527430_2* x0_3 = x8_1->m250;
                if (x0_3 && x0_3->m78 != 4) {
                    sub_0022df0((unsigned)(unsigned long)x0_3, nullptr);
                }
            }
            x0_2->__release_shared();
        }
    }
    return 1;
}
}

namespace at_527820 {
struct C_527820;
struct C_527820_1;
struct C_527820 {
    void f_527820(C_527820_1* x1);
    char _0[0x8];
    void* m8;
};
struct C_527820_1 {
    float m0;
};
void C_527820::f_527820(C_527820_1* x1) {
    ((void (*)(float))m8)(x1->m0);
}
}

namespace at_527f50 {
struct C_527f50;
struct C_527f50_1;
struct C_527f50_2;
struct C_527f50 {
    void f_527f50(void* x1, void* x2);
    char _0[0x8];
    C_527f50_2* m8;
    Owner* m10;
};
struct C_527f50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_527f50_2 {
    void sub_051c910(void*, void*, unsigned);
};
void C_527f50::f_527f50(void* x1, void* x2) {
    Owner* x0_1;
    C_527f50_1* x0_2;
    C_527f50_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m10;
    if (x0_1) {
        x0_2 = (C_527f50_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m8;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_051c910(x1, x2, 0);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_528380 {
struct C_528380;
struct C_528380_1;
struct C_528380 {
    Two f_528380(void* x1, void* x2);
    char _0[0x8];
    C_528380_1* m8;
    Owner* m10;
};
struct C_528380_1 {
    Two sub_051c5c0(void*, void*);
};
Two C_528380::f_528380(void* x1, void* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_528380_1* x0_3;
    Two x20_2;
    x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        new ((void*)&x20_2) Two(x0_3->sub_051c5c0(x1, x2));
        cw.on = false;
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_528830 {
struct C_528830;
struct C_528830_1;
struct C_528830_2;
struct C_528830 {
    unsigned f_528830(void* x1);
    char _0[0x8];
    C_528830_2* m8;
    Owner* m10;
};
struct C_528830_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2() noexcept;
};
struct C_528830_2 {
    unsigned sub_051c240(void*);
    char _0[0x43];
    unsigned char m43;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_528830::f_528830(void* x1) {
    Owner* x0_1;
    C_528830_1* x0_2;
    unsigned x0_4;
    unsigned x20_2;
    C_528830_2* x21_2;
    bool x23_1;
    auto cw_ = [&]() INLINE {
        if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m10;
    if (!x0_1) {
        goto L5288ec;
    }
n1:;
    x0_2 = (C_528830_1*)x0_1->lock();
    if (!x0_2) {
        goto L5288ec;
    }
n2:;
    x21_2 = m8;
    ((Owner*)x0_2)->__add_shared();
    x23_1 = x21_2 && (x21_2->m43 & 64) == 0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L5288f4;
    }
n3:;
    if (x23_1 == 0) {
        goto L5288e4;
    }
L5288a0:;
    cw.on = true;
    x0_4 = x21_2->sub_051c240(x1);
    cw.on = false;
    x20_2 = x0_4;
L5288b0:;
    ((Owner*)x0_2)->__release_shared();
L5288c4:;
    return (unsigned long)(x20_2 & 1);
L5288e4:;
    x20_2 = 0;
    goto L5288b0;
L5288ec:;
    x20_2 = 0;
    goto L5288c4;
L5288f4:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x23_1) {
        goto L5288a0;
    }
n6:;
    x20_2 = 0;
    goto L5288b0;
}
}

namespace at_528a00 {
struct C_528a00;
struct C_528a00_2;
struct C_528a00_1;
struct C_528a00 {
    void f_528a00(void* x1);
    char _0[0x8];
    C_528a00_1* m8;
};
struct C_528a00_2 {
    void sub_0f9ec50(void*);
};
struct C_528a00_1 {
    char _0[0x14f0];
    C_528a00_2 m14f0;
};
void C_528a00::f_528a00(void* x1) {
    m8->m14f0.sub_0f9ec50(x1);
}
}

}
// family 0x0523bb0 _ZN3per9at_523bb08C_523bb08f_523bb0Ev
// family 0x05242e0 _ZN3per9at_5242e08C_5242e08f_5242e0Ev
// family 0x0524520 _ZN3per9at_5245208C_5245208f_524520Ev
// family 0x05249f0 _ZN3per9at_5249f08C_5249f08f_5249f0Ev
// family 0x0526360 _ZN3per9at_5263608C_5263608f_526360Ev
// family 0x0526c60 _ZN3per9at_526c608C_526c608f_526c60Ev
// family 0x0527430 _ZN3per9at_5274308C_5274308f_527430Ev
// family 0x0527820 _ZN3per9at_5278208C_5278208f_527820EPNS0_10C_527820_1E
// family 0x0527f50 _ZN3per9at_527f508C_527f508f_527f50EPvS2_
// family 0x0528380 _ZN3per9at_5283808C_5283808f_528380EPvS2_
// family 0x0528830 _ZN3per9at_5288308C_5288308f_528830EPv
// family 0x0528a00 _ZN3per9at_528a008C_528a008f_528a00EPv
