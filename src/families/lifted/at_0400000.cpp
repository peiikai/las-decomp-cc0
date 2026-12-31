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

namespace per {
namespace at_402130 {
struct C_402130;
struct C_402130_1;
struct C_402130_2;
struct C_402130_3;
struct C_402130 {
    void f_402130();
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x2bf0];
    void* m2c80;
    Owner* m2c88;
};
struct C_402130_1 {
    void sub_0035e00(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_402130_2 {
    void* m0;
    unsigned long m8;
};
struct C_402130_3 {
    void* m0;
    Owner* m8;
};
extern char data_16d1e0a;
void C_402130::f_402130() {
    Owner* x19_1;
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    void* x8_6;
    Owner* x9_3;
    C_402130_1 fr20;
    C_402130_2 fr10;
    C_402130_3 fr0;
    fr10.m0 = &data_16d1e0a;
    fr10.m8 = 22;
    x19_1 = m88;
    fr0.m0 = m80;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_0035e00(this, &fr10, &fr0);
    c4.on = false;
    }
    x8_6 = fr20.m0;
    x9_3 = fr20.m8;
    fr20.m0 = nullptr;
    fr20.m8 = nullptr;
    x19_2 = m2c88;
    m2c80 = x8_6;
    m2c88 = x9_3;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr0.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_402400 {
struct C_402400_0;
struct C_402400_1;
struct C_402400_2;
struct C_402400_0 {
    void* m0;
    Owner* m8;
};
struct C_402400_1 {
    bool sub_04024c0(void*);
};
struct C_402400_2 {
    void* m0;
    Owner* m8;
};
bool f_402400(C_402400_1* p0, C_402400_2* x1) {
    bool x0_1;
    Owner* x19_1;
    C_402400_0 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1 = p0->sub_04024c0(&fr0);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x0_1;
}
}

namespace at_402f70 {
struct C_402f70;
struct C_402f70_1;
struct C_402f70 {
    float f_402f70();
    char _0[0x8];
    C_402f70_1* m8;
    void* m10;
};
struct C_402f70_1 {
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
    virtual float v25();
};
float C_402f70::f_402f70() {
    C_402f70_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return 0.0f;
    }
    return m8->v25();
}
}

namespace at_4038b0 {
struct C_4038b0;
struct C_4038b0_1;
struct C_4038b0_2;
struct C_4038b0 {
    void sub_0403960(void*);
    void f_4038b0(C_4038b0_2* x1);
};
struct C_4038b0_1 {
    void* m0;
    Owner* m8;
};
struct C_4038b0_2 {
    void* m0;
    Owner* m8;
};
void C_4038b0::f_4038b0(C_4038b0_2* x1) {
    Owner* x19_1;
    C_4038b0_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0403960(&fr0);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_403960 {
struct C_403960_3;
struct C_403960_0;
struct C_403960_1;
struct C_403960_2;
struct C_403960_4;
struct C_403960_3 {
};
struct C_403960_0 {
    char _0[0xb0];
    C_403960_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_403960_1 {
    void* m0;
    Owner* m8;
};
struct C_403960_2 {
    C_403960_4* m0;
};
struct C_403960_4 {
    char _0[0x80];
    C_403960_0* m80;
};
void sub_03f5950(void*) noexcept;
void sub_0403a70(void*, void*);
void sub_0fb63e0(void*);
extern char data_1cc6e10;
LOCAL void f_403960(C_403960_1* x0, C_403960_2* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x1_1;
    void* x20_2;
    C_403960_0* x21_2;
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
        sub_03f5950(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x21_2 = x1->m0->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                [&]() INLINE noexcept { sub_0fb63e0(x21_2); }();
            }
            x1_1 = &x21_2->mb0;
        } else {
            x1_1 = &data_1cc6e10;
        }
        cw.on = true;
        sub_0403a70(x20_2, x1_1);
        cw.on = false;
    }
    sub_03f5950(x19_1);
}
}

namespace at_403a70 {
struct C_403a70;
struct C_403a70_2;
struct C_403a70_1;
struct C_403a70_3;
struct C_403a70_4;
struct C_403a70 {
    void f_403a70(C_403a70_4* x1) noexcept;
    char _0[0x80];
    C_403a70_1* m80;
    char _88[0x1808];
    unsigned char m1890;
};
struct C_403a70_2 {
    Wide m0;
};
struct C_403a70_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_403a70_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_403a70_3 {
    Wide m0;
};
struct C_403a70_4 {
    char _0[0x8];
    float m8;
};
extern C_403a70_2 data_1cc6e10;
void C_403a70::f_403a70(C_403a70_4* x1) noexcept {
    C_403a70_1* x0_1;
    C_403a70_2* x8_2;
    C_403a70_3 fr0;
    C_403a70_1* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x0_1 = m80;
        x8_2 = &x21_1->mb0;
    } else {
        x0_1 = nullptr;
        x8_2 = &data_1cc6e10;
    }
    put16(fr0.m0, x8_2->m0);
    V4 q0_2 = vOne(x1->m8 + (m1890 < 2 ? -0.75f : 0.75f));
    *(V4*)&fr0.m0 = vMix(vMix(*(V4*)&fr0.m0, q0_2, 0, 1, 4, 3), vOne(0.0f), 0, 1, 2, 4);
    if (x0_1) {
        x0_1->sub_0fb6e00(&fr0);
    }
}
}

namespace at_403fe0 {
struct C_403fe0;
struct C_403fe0_1;
struct C_403fe0 {
    void f_403fe0(C_403fe0_1* x1);
    void* m0;
    Owner* m8;
};
struct C_403fe0_1 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void C_403fe0::f_403fe0(C_403fe0_1* x1) {
    void* x8_1 = x1->m8;
    Owner* x21_1 = x1->m10;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        m0 = x1->m8;
        Owner* x8_5 = x1->m10;
        m8 = x8_5;
        if (x8_5) {
            x8_5->__add_shared();
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_404ee0 {
struct C_404ee0;
struct C_404ee0_1;
struct C_404ee0_2;
struct C_404ee0 {
    void sub_0406240(void*);
    void f_404ee0();
};
struct C_404ee0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_404ee0_2 {
    void* m0;
    unsigned long m8;
    char _10[0x10];
    C_404ee0_1* m20;
    char _28[0x8];
};
extern char data_1b84ca0;
void C_404ee0::f_404ee0() {
    C_404ee0_1* x0_1p;
    C_404ee0_2 fr0;
    fr0.m0 = &data_1b84ca0;
    fr0.m8 = 1;
    fr0.m20 = (C_404ee0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_404ee0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0406240(&fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_4050b0 {
struct C_4050b0;
struct C_4050b0_4;
struct C_4050b0_1;
struct C_4050b0_2;
struct C_4050b0_5;
struct C_4050b0_3;
struct C_4050b0 {
    void f_4050b0(C_4050b0_3* x1);
    char _0[0x20];
    C_4050b0_1* m20;
};
struct C_4050b0_4 {
};
struct C_4050b0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    C_4050b0_4 m20;
    char _21[0x1f];
    C_4050b0_2* m40;
};
struct C_4050b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_4050b0_5 {
};
struct C_4050b0_3 {
    void* m0;
    Owner* m8;
    C_4050b0_5 m10;
    char _11[0x1f];
    C_4050b0_2* m30;
};
extern char data_1b84bc8;
void C_4050b0::f_4050b0(C_4050b0_3* x1) {
    m20 = nullptr;
    C_4050b0_1* x0_2 = (C_4050b0_1*)::operator new(80);
    x0_2->m0 = &data_1b84bc8;
    x0_2->m10 = x1->m0;
    Owner* x8_4 = x1->m8;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    C_4050b0_2* x0_3 = x1->m30;
    if (!x0_3) {
        x0_2->m40 = nullptr;
    } else {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_4050b0_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_405440 {
struct C_405440_2;
struct C_405440;
struct C_405440_1;
struct C_405440_2 {
};
struct C_405440 {
    void f_405440();
    char _0[0x18];
    Owner* m18;
    C_405440_2 m20;
    char _21[0x1f];
    C_405440_1* m40;
};
struct C_405440_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_405440::f_405440() {
    void* x8_1 = &m20;
    C_405440_1* x0_1p = m40;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m18;
    if (x0_2) {
        x0_2->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_4054c0 {
struct C_4054c0;
struct C_4054c0_1;
struct C_4054c0_2;
struct C_4054c0_3;
struct C_4054c0_4;
struct C_4054c0_5;
struct C_4054c0_6;
struct C_4054c0_7;
struct C_4054c0_8;
struct C_4054c0_9;
struct C_4054c0 {
    bool f_4054c0(C_4054c0_8* x1, C_4054c0_9* x2);
    C_4054c0_8* m0;
    Owner* m8;
    char _10[0x20];
    C_4054c0_1* m30;
};
struct C_4054c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*, void*);
};
struct C_4054c0_2 {
    void* m0;
};
struct C_4054c0_3 {
    C_4054c0_6* m0;
    void* m8;
};
struct C_4054c0_4 {
    unsigned char m0;
};
struct C_4054c0_5 {
    unsigned char m0;
};
struct C_4054c0_6 {
    unsigned char m0;
};
struct C_4054c0_7 {
    C_4054c0_8* m0;
    Owner* m8;
};
struct C_4054c0_8 {
    void sub_0405630(void*);
    void sub_04056f0(void*);
};
struct C_4054c0_9 {
    C_4054c0_3* m0;
};
C_4054c0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern C_4054c0_5 data_16b9abb;
extern char data_16b9ac4;
extern C_4054c0_4 data_16da552;
extern char data_16da55c;
extern char data_1b50240;
extern char data_1b50260;
bool C_4054c0::f_4054c0(C_4054c0_8* x1, C_4054c0_9* x2) {
    C_4054c0_1* x0_1;
    C_4054c0_2* x0_10;
    bool x0_2;
    C_4054c0_3* x10_1;
    void* x10_2;
    C_4054c0_4* x10_4;
    C_4054c0_5* x10_8;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x13_1;
    unsigned x13_2;
    Owner* x19_1;
    C_4054c0_6* x9_1;
    C_4054c0_7 fr0;
    x10_1 = x2->m0;
    x9_1 = x10_1->m0;
    if (x9_1) {
        x10_2 = x10_1->m8;
        if ((unsigned long)x10_2 == 10) {
            x10_4 = &data_16da552;
            do {
                if (x10_4 < (__typeof__(x10_4))&data_16da55c) {
                    x12_1 = x9_1->m0;
                    x9_1 = x9_1 + 1;
                    x13_1 = x10_4->m0;
                    x10_4 = x10_4 + 1;
                    if (x12_1 != x13_1) {
                        break;
                    }
                    continue;
                }
                x19_1 = m8;
                fr0.m0 = m0;
                fr0.m8 = x19_1;
                if (x19_1) {
                    x19_1->__add_weak();
                    x1->sub_0405630(&fr0);
L405570:;
                    x19_1->__release_weak();
                } else {
                    x1->sub_0405630(&fr0);
                }
L405578:;
                x0_2 = 1;
                return x0_2;
            } while (1);
L405514:;
            fr0.m0 = x1;
            x0_1 = m30;
            if (x0_1) {
                x0_2 = x0_1->v6(&fr0, x2);
                return x0_2;
            }
            x0_10 = lib___cxa_allocate_exception(8);
            x0_10->m0 = &data_1b50240;
            lib___cxa_throw((unsigned)(unsigned long)x0_10, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
            __builtin_unreachable();
        }
        if ((unsigned long)x10_2 == 9) {
            x10_8 = &data_16b9abb;
            do {
                if (x10_8 < (__typeof__(x10_8))&data_16b9ac4) {
                    x12_2 = x9_1->m0;
                    x9_1 = x9_1 + 1;
                    x13_2 = x10_8->m0;
                    x10_8 = x10_8 + 1;
                    if (x12_2 != x13_2) {
                        break;
                    }
                    continue;
                }
                x19_1 = m8;
                fr0.m0 = m0;
                fr0.m8 = x19_1;
                if (x19_1) {
                    x19_1->__add_weak();
                    x1->sub_04056f0(&fr0);
                    goto L405570;
                }
                x1->sub_04056f0(&fr0);
                goto L405578;
            } while (1);
            goto L405514;
        }
        goto L405514;
    }
    goto L405514;
}
}

namespace at_405920 {
struct C_405920_0;
struct C_405920_1;
struct C_405920_2;
struct C_405920_3;
struct C_405920_0 {
    void* m0;
};
struct C_405920_1 {
    void* m0;
    unsigned long m8;
};
struct C_405920_2 {
    void* m0;
    Owner* m8;
};
struct C_405920_3 {
    void* m0;
};
void sub_03f5950(void*) noexcept;
void sub_0405a30(void*, unsigned);
unsigned sub_109f860(void*, void*);
extern char data_16c4395;
void f_405920(C_405920_2* x0, C_405920_3* x1) {
    Owner* x0_1;
    unsigned x0_4;
    Owner* x19_1;
    void* x20_2;
    C_405920_0 fr18;
    C_405920_1 fr8;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        fr18.m0 = x1->m0;
        fr8.m0 = &data_16c4395;
        fr8.m8 = 13;
        {
        auto c10_ = [&]() INLINE {
            sub_03f5950(x19_1);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        x0_4 = sub_109f860(&fr18, &fr8);
        c10.on = false;
        }
        {
        auto c11_ = [&]() INLINE {
            sub_03f5950(x19_1);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0405a30(x20_2, x0_4);
        c11.on = false;
        }
    }
    sub_03f5950(x19_1);
}
}

namespace at_405a30 {
struct Own;
struct C_405a30;
struct C_405a30_1;
struct C_405a30_5;
struct C_405a30_2;
struct C_405a30_3;
struct C_405a30_4;
struct C_405a30 {
    C_405a30_4* sub_0022780(unsigned long);
    void f_405a30(unsigned p1);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_405a30_1 {
    void sub_0405b50(void*);
    C_405a30_2* m0;
    C_405a30_3* m8;
};
struct C_405a30_5 {
    void sub_0aad9c0(unsigned);
};
struct C_405a30_2 {
    char _0[0x2b0];
    C_405a30_5 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0x132];
    unsigned m3f0;
};
struct C_405a30_3 {
    void sub_0405c60();
};
struct C_405a30_4 {
    void* m0;
};
void C_405a30::f_405a30(unsigned p1) {
    unsigned long x8_6;
    C_405a30_1 fr0;
    unsigned long t2 = m100;
    if (m108 != t2) {
        unsigned long x21_1 = 0;
        do {
            fr0.sub_0405b50(sub_0022780(x21_1)->m0);
            C_405a30_2* x8_2 = fr0.m0;
            C_405a30_3* x22_1 = fr0.m8;
            if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x22_1))) {
                C_405a30_2* x8_5 = fr0.m0;
                if (x8_5->m3f0 == p1 && x8_5->m2bd != 1) {
                    x8_5->m2b0.sub_0aad9c0(1);
                }
            }
            fr0.m8->sub_0405c60();
            x8_6 = m100;
            x21_1 = x21_1 + 1;
        } while (x21_1 < (unsigned long)((long)(m108 - x8_6) >> 3));
    }
}
}

namespace at_405f50 {
struct Own;
struct C_405f50;
struct C_405f50_1;
struct C_405f50_5;
struct C_405f50_2;
struct C_405f50_3;
struct C_405f50_4;
struct C_405f50 {
    C_405f50_4* sub_0022780(unsigned long);
    void f_405f50();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0x2b4c];
    float m2c5c;
    unsigned m2c60;
    char _2c64[0x4d];
    unsigned char m2cb1;
};
struct C_405f50_1 {
    void sub_0406080(void*);
    C_405f50_2* m0;
    C_405f50_3* m8;
};
struct C_405f50_5 {
    void sub_0aabc20(unsigned);
};
struct C_405f50_2 {
    char _0[0x2b0];
    C_405f50_5 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
struct C_405f50_3 {
    void sub_0406190();
};
struct C_405f50_4 {
    void* m0;
};
void C_405f50::f_405f50() {
    unsigned long x8_6;
    C_405f50_1 fr0;
    unsigned long t2 = m100;
    if (m108 != t2) {
        unsigned long x20_1 = 0;
        do {
            fr0.sub_0406080(sub_0022780(x20_1)->m0);
            C_405f50_2* x8_2 = fr0.m0;
            C_405f50_3* x21_1 = fr0.m8;
            if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x21_1))) {
                C_405f50_2* x8_5 = fr0.m0;
                if (x8_5->m2bd != 1) {
                    x8_5->m2b0.sub_0aabc20(1);
                }
            }
            fr0.m8->sub_0406190();
            x8_6 = m100;
            x20_1 = x20_1 + 1;
        } while (x20_1 < (unsigned long)((long)(m108 - x8_6) >> 3));
    }
    m2cb1 = 1;
    m2c5c = 0.016666668f;
    m2c60 = 3932190;
}
}

namespace at_406240 {
struct C_406240_6;
struct C_406240;
struct C_406240_1;
struct C_406240_2;
struct C_406240_3;
struct C_406240_4;
struct C_406240_5;
struct C_406240_6 {
};
struct C_406240 {
    unsigned sub_03f7f70();
    unsigned sub_03f8070();
    void f_406240(C_406240_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_406240_6 m130;
};
struct C_406240_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_406240_4* m20;
    char _28[0x8];
};
struct C_406240_2 {
    char _0[0x20];
    C_406240_3* m20;
};
struct C_406240_3 {
    virtual void v0();
    virtual void v1();
    virtual C_406240_4* v2();
    virtual void v3(void*);
};
struct C_406240_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_406240_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1caf6c0;
void C_406240::f_406240(C_406240_5* x1) {
    C_406240_1 fr0;
    if (sub_03f7f70() >> 0 & 1 && sub_03f8070() >> 0 & 1) {
        m120 = 38;
        void* x19_2 = &m130;
        C_406240_2* x8_3 = (C_406240_2*)(!x1->m20 ? (char*)&data_1caf6c0 : (char*)x1);
        C_406240_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_406240_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_406240_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_4068c0 {
struct C_4068c0;
struct C_4068c0_1;
struct C_4068c0_2;
struct C_4068c0 {
    void f_4068c0(unsigned p1, unsigned p2);
    C_4068c0_1* m0;
    Owner* m8;
};
struct C_4068c0_1 {
    void sub_0406940(unsigned, unsigned);
};
struct C_4068c0_2 {
    void sub_03f5950() noexcept;
};
LOCAL void C_4068c0::f_4068c0(unsigned p1, unsigned p2) {
    Owner* x0_1;
    C_4068c0_1* x0_3;
    C_4068c0_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_4068c0_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_03f5950();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0406940(p1, p2 & 1);
        cw.on = false;
    }
    x19_1->sub_03f5950();
}
}

}
// family 0x0402130 _ZN3per9at_4021308C_4021308f_402130Ev
// family 0x0402400 _ZN3per9at_4024008f_402400EPNS0_10C_402400_1EPNS0_10C_402400_2E
// family 0x0402f70 _ZN3per9at_402f708C_402f708f_402f70Ev
// family 0x04038b0 _ZN3per9at_4038b08C_4038b08f_4038b0EPNS0_10C_4038b0_2E
// family 0x0403960 _ZN3per9at_4039608f_403960EPNS0_10C_403960_1EPNS0_10C_403960_2E
// family 0x0403a70 _ZN3per9at_403a708C_403a708f_403a70EPNS0_10C_403a70_4E
// family 0x0403fe0 _ZN3per9at_403fe08C_403fe08f_403fe0EPNS0_10C_403fe0_1E
// family 0x0404ee0 _ZN3per9at_404ee08C_404ee08f_404ee0Ev
// family 0x04050b0 _ZN3per9at_4050b08C_4050b08f_4050b0EPNS0_10C_4050b0_3E
// family 0x0405440 _ZN3per9at_4054408C_4054408f_405440Ev
// family 0x04054c0 _ZN3per9at_4054c08C_4054c08f_4054c0EPNS0_10C_4054c0_8EPNS0_10C_4054c0_9E
// family 0x0405920 _ZN3per9at_4059208f_405920EPNS0_10C_405920_2EPNS0_10C_405920_3E
// family 0x0405a30 _ZN3per9at_405a308C_405a308f_405a30Ej
// family 0x0405f50 _ZN3per9at_405f508C_405f508f_405f50Ev
// family 0x0406240 _ZN3per9at_4062408C_4062408f_406240EPNS0_10C_406240_5E
// family 0x04068c0 _ZN3per9at_4068c08C_4068c08f_4068c0Ejj
