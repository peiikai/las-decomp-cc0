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
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_484e80 {
struct C_484e80_6;
struct C_484e80;
struct C_484e80_1;
struct C_484e80_2;
struct C_484e80_3;
struct C_484e80_4;
struct C_484e80_5;
struct C_484e80_6 {
};
struct C_484e80 {
    unsigned sub_047ae40();
    unsigned sub_047af40();
    void f_484e80(C_484e80_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_484e80_6 m130;
};
struct C_484e80_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_484e80_4* m20;
    char _28[0x8];
};
struct C_484e80_2 {
    char _0[0x20];
    C_484e80_3* m20;
};
struct C_484e80_3 {
    virtual void v0();
    virtual void v1();
    virtual C_484e80_4* v2();
    virtual void v3(void*);
};
struct C_484e80_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_484e80_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cafbd0;
void C_484e80::f_484e80(C_484e80_5* x1) {
    C_484e80_1 fr0;
    if (sub_047ae40() >> 0 & 1 && sub_047af40() >> 0 & 1) {
        m120 = 30;
        void* x19_2 = &m130;
        C_484e80_2* x8_3 = (C_484e80_2*)(!x1->m20 ? (char*)&data_1cafbd0 : (char*)x1);
        C_484e80_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_484e80_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_484e80_4* x0_6p = fr0.m20;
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

namespace at_4855b0 {
struct C_4855b0;
struct C_4855b0_4;
struct C_4855b0_1;
struct C_4855b0_2;
struct C_4855b0_5;
struct C_4855b0_3;
struct C_4855b0 {
    void f_4855b0(C_4855b0_3* x1);
    char _0[0x20];
    C_4855b0_1* m20;
};
struct C_4855b0_4 {
};
struct C_4855b0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    C_4855b0_4 m20;
    char _21[0x1f];
    C_4855b0_2* m40;
};
struct C_4855b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_4855b0_5 {
};
struct C_4855b0_3 {
    void* m0;
    void* m8;
    C_4855b0_5 m10;
    char _11[0x1f];
    C_4855b0_2* m30;
};
extern char data_1b8c0b8;
void C_4855b0::f_4855b0(C_4855b0_3* x1) {
    m20 = nullptr;
    C_4855b0_1* x0_2 = (C_4855b0_1*)::operator new(80);
    x0_2->m0 = &data_1b8c0b8;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    C_4855b0_2* x0_3 = x1->m30;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    if (!x0_3) {
        x0_2->m40 = nullptr;
    } else {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_4855b0_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_4859b0 {
struct C_4859b0;
struct C_4859b0_1;
struct C_4859b0_2;
struct C_4859b0_3;
struct C_4859b0_4;
struct C_4859b0_5;
struct C_4859b0_6;
struct C_4859b0_7;
struct C_4859b0_8;
struct C_4859b0 {
    bool f_4859b0(C_4859b0_7* x1, C_4859b0_8* x2);
    C_4859b0_7* m0;
    Owner* m8;
    char _10[0x20];
    C_4859b0_1* m30;
};
struct C_4859b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*, void*);
};
struct C_4859b0_2 {
    void* m0;
};
struct C_4859b0_3 {
    C_4859b0_5* m0;
    void* m8;
};
struct C_4859b0_4 {
    unsigned char m0;
};
struct C_4859b0_5 {
    unsigned char m0;
};
struct C_4859b0_6 {
    C_4859b0_7* m0;
    Owner* m8;
};
struct C_4859b0_7 {
    void sub_0485aa0(void*);
};
struct C_4859b0_8 {
    C_4859b0_3* m0;
};
C_4859b0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern C_4859b0_4 data_16d559b;
extern char data_16d55a9;
extern char data_1b50240;
extern char data_1b50260;
bool C_4859b0::f_4859b0(C_4859b0_7* x1, C_4859b0_8* x2) {
    C_4859b0_1* x0_1;
    bool x0_2;
    Owner* x0_5;
    C_4859b0_2* x0_7;
    C_4859b0_3* x10_1;
    C_4859b0_4* x10_4;
    unsigned x12_1;
    unsigned x13_1;
    C_4859b0_5* x9_1;
    Owner* x9_3;
    C_4859b0_6 fr0;
    x10_1 = x2->m0;
    x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 14) {
L485a00:;
        fr0.m0 = x1;
        x0_1 = m30;
        if (x0_1) {
            x0_2 = x0_1->v6(&fr0, x2);
            return x0_2;
        }
        x0_7 = lib___cxa_allocate_exception(8);
        x0_7->m0 = &data_1b50240;
        lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        __builtin_unreachable();
    }
    x10_4 = &data_16d559b;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16d55a9) {
            x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        fr0.m0 = m0;
        x9_3 = m8;
        fr0.m8 = x9_3;
        if (x9_3) {
            x9_3->__add_weak();
        }
        x1->sub_0485aa0(&fr0);
        x0_5 = fr0.m8;
        if (x0_5) {
            x0_5->__release_weak();
        }
        x0_2 = 1;
        return x0_2;
    } while (1);
    goto L485a00;
}
}

namespace at_486090 {
struct C_486090_0;
struct C_486090_1;
struct C_486090_0 {
    char _0[0x1590];
    unsigned char m1590;
};
struct C_486090_1 {
    C_486090_0* m0;
    Owner* m8;
};
void sub_0478bb0(void*);
LOCAL void f_486090(C_486090_1* x0) {
    Owner* x19_1;
    C_486090_0* x20_2;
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
        x20_2->m1590 = 1;
    }
    sub_0478bb0(x19_1);
}
}

namespace at_486a60 {
struct C_486a60_0;
struct C_486a60_1;
struct C_486a60_2;
struct C_486a60_3;
struct C_486a60_4;
struct C_486a60_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_486a60_1 {
    char _0[0x14e0];
    void* m14e0;
};
struct C_486a60_2 {
    void* m0;
    unsigned long m8;
};
struct C_486a60_3 {
    void* m0;
    char _8[0x18];
    C_486a60_0* m20;
    char _28[0x8];
};
struct C_486a60_4 {
    C_486a60_1* m0;
    Owner* m8;
};
void sub_0478bb0(void*) noexcept;
void sub_047a400(void*, void*, void*, unsigned);
void sub_0486bc0(void*);
extern char data_16e2e94;
extern char data_1b8c220;
void f_486a60(C_486a60_4* x0) {
    Owner* x0_1;
    void* x0_4;
    C_486a60_0* x0_5p;
    Owner* x19_1;
    C_486a60_1* x20_2;
    C_486a60_2 fr30;
    C_486a60_3 fr0;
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
        sub_0486bc0(x20_2);
        x0_4 = x20_2->m14e0;
        fr30.m0 = &data_16e2e94;
        fr30.m8 = 13;
        fr0.m0 = &data_1b8c220;
        fr0.m20 = (C_486a60_0*)&fr0;
        {
        auto c4_ = [&]() INLINE {
            C_486a60_0* x0_10e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_10e) {
                x0_10e->v4();
            } else {
                if (x0_10e) {
                    x0_10e->v5();
                }
            }
            sub_0478bb0(x19_1);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_047a400(x0_4, &fr30, &fr0, 0);
        c4.on = false;
        }
        x0_5p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
    }
    sub_0478bb0(x19_1);
}
}

namespace at_487910 {
struct C_487910_0;
struct C_487910_1;
struct C_487910_2;
struct C_487910_3;
struct C_487910_4;
struct C_487910_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_487910_1 {
    char _0[0x250];
    void* m250;
    char _258[0x1288];
    void* m14e0;
};
struct C_487910_2 {
    void* m0;
    void* m8;
};
struct C_487910_3 {
    void* m0;
    C_487910_1* m8;
    Owner* m10;
    char _18[0x8];
    C_487910_0* m20;
    char _28[0x8];
};
struct C_487910_4 {
    C_487910_1* m0;
    Owner* m8;
};
bool sub_0023660(void*, unsigned);
void sub_0478bb0(void*) noexcept;
void sub_047a400(void*, void*, void*, unsigned);
extern char data_16c22fc;
extern char data_16d8a28;
extern char data_1b8c2b0;
void f_487910(C_487910_4* x0) {
    bool t2;
    Owner* x0_1;
    C_487910_0* x0_6p;
    Owner* x19_1;
    void* x21_2;
    C_487910_1* x22_1;
    Owner* x8_7;
    C_487910_1* x9_7;
    C_487910_2 fr30;
    C_487910_3 fr0;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_1 = nullptr;
    } else {
        x22_1 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x19_1))) {
        x21_2 = x22_1->m14e0;
        t2 = sub_0023660(x22_1->m250, 1);
        fr30.m0 = (void*)(t2 != 0 ? (char*)&data_16c22fc : (char*)&data_16d8a28);
        fr30.m8 = (void*)(unsigned long)(t2 != 0 ? 12 : 11);
        x9_7 = x0->m0;
        x8_7 = x0->m8;
        if (x8_7) {
            x8_7->__add_weak();
        }
        fr0.m0 = &data_1b8c2b0;
        fr0.m8 = x9_7;
        fr0.m10 = x8_7;
        fr0.m20 = (C_487910_0*)&fr0;
        {
        auto c4_ = [&]() INLINE {
            C_487910_0* x0_11e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_11e) {
                x0_11e->v4();
            } else {
                if (x0_11e) {
                    x0_11e->v5();
                }
            }
            sub_0478bb0(x19_1);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_047a400(x21_2, &fr30, &fr0, 0);
        c4.on = false;
        }
        x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
    sub_0478bb0(x19_1);
}
}

namespace at_487c00 {
struct C_487c00_0;
struct C_487c00_1;
struct C_487c00_0 {
    char _0[0x250];
    void* m250;
};
struct C_487c00_1 {
    C_487c00_0* m0;
    Owner* m8;
};
void sub_0022df0(void*, unsigned);
void sub_0478bb0(void*) noexcept;
void sub_0487ce0(void*);
LOCAL void f_487c00(C_487c00_1* x0) {
    Owner* x0_1;
    Owner* x19_1;
    C_487c00_0* x20_2;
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
        sub_0478bb0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_0022df0(x20_2->m250, 1);
        cw.on = true;
        sub_0487ce0(x20_2);
        cw.on = false;
    }
    sub_0478bb0(x19_1);
}
}

namespace at_487ce0 {
struct C_487ce0_1;
struct C_487ce0;
struct C_487ce0_2;
struct C_487ce0_1 {
    void sub_047db50(unsigned);
};
struct C_487ce0 {
    void f_487ce0();
    char _0[0xff0];
    C_487ce0_1 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x482];
    C_487ce0_2* m1480;
    char _1488[0xf8];
    unsigned char m1580;
};
struct C_487ce0_2 {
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
void C_487ce0::f_487ce0() {
    m1580 = 0;
    m1480->v24();
    if (mffd != 0) {
        return;
    }
    mff0.sub_047db50(1);
}
}

namespace at_487da0 {
struct C_487da0_0;
struct C_487da0_1;
struct C_487da0_0 {
    void sub_0487db0(unsigned);
};
struct C_487da0_1 {
    unsigned char m0;
};
void f_487da0(void* x0, C_487da0_0* x1, C_487da0_1* x2) {
    x1->sub_0487db0(x2->m0);
}
}

namespace at_48d4d0 {
struct C_48d4d0;
struct C_48d4d0_3;
struct C_48d4d0_1;
struct C_48d4d0_2;
struct C_48d4d0 {
    void f_48d4d0();
    char _0[0x1410];
    C_48d4d0_2* m1410;
};
struct C_48d4d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_48d4d0_1 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_48d4d0_3 m280;
};
struct C_48d4d0_2 {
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
    char _8[0x140];
    C_48d4d0_1* m148;
};
void C_48d4d0::f_48d4d0() {
    C_48d4d0_1* x8_2 = m1410->m148;
    unsigned x9_1 = x8_2->m26d;
    x8_2->m26d = 1;
    if (x9_1 == 0) {
        itself(x8_2->m280).v6(0);
    }
    m1410->v16(0);
}
}

namespace at_48d540 {
struct C_48d540;
struct C_48d540_1;
struct C_48d540 {
    void f_48d540();
    char _0[0x1410];
    C_48d540_1* m1410;
};
struct C_48d540_1 {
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
void C_48d540::f_48d540() {
    m1410->v16(1);
}
}

namespace at_48d560 {
struct C_48d560;
struct C_48d560_1;
struct C_48d560_2;
struct C_48d560_3;
struct C_48d560_4;
struct C_48d560_5;
struct C_48d560_6;
struct C_48d560_7;
struct C_48d560 {
    void f_48d560();
    char _0[0x13a0];
    C_48d560_1* m13a0;
    char _13a8[0x8];
    C_48d560_2* m13b0;
    char _13b8[0x8];
    C_48d560_3* m13c0;
    char _13c8[0x8];
    C_48d560_4* m13d0;
    char _13d8[0x8];
    C_48d560_5* m13e0;
    char _13e8[0x8];
    C_48d560_6* m13f0;
    char _13f8[0x8];
    C_48d560_7* m1400;
    char _1408[0xe8];
    unsigned m14f0;
    float m14f4;
};
struct C_48d560_1 {
    void sub_048e320();
};
struct C_48d560_2 {
    void sub_048e320();
};
struct C_48d560_3 {
    void sub_048e320();
};
struct C_48d560_4 {
    void sub_048e320();
};
struct C_48d560_5 {
    void sub_048e320();
};
struct C_48d560_6 {
    void sub_048e320();
};
struct C_48d560_7 {
    void sub_048e320();
};
void C_48d560::f_48d560() {
    m14f0 = 0;
    m14f4 = (float)(int)(randomNext() % 3) + 1.0f;
    m13a0->sub_048e320();
    m13b0->sub_048e320();
    m13c0->sub_048e320();
    m13d0->sub_048e320();
    m13e0->sub_048e320();
    m13f0->sub_048e320();
    m1400->sub_048e320();
}
}

namespace at_48d610 {
struct C_48d610_2;
struct C_48d610;
struct C_48d610_1;
struct C_48d610_2 {
    void sub_047db50(unsigned);
};
struct C_48d610 {
    void f_48d610();
    char _0[0xff0];
    C_48d610_2 mff0;
    char _ff1[0x4ff];
    float m14f0;
    float m14f4;
    char _14f8[0x88];
    unsigned char m1580;
};
struct C_48d610_1 {
    float m0;
};
extern C_48d610_1 data_1cc6e88;
void C_48d610::f_48d610() {
    if (m1580 != 0) {
        mff0.sub_047db50(0);
        return;
    }
    float s0_2 = data_1cc6e88.m0 + m14f0;
    float t2 = m14f4;
    m14f0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    mff0.sub_047db50(2);
}
}

namespace at_48d760 {
struct C_48d760_3;
struct C_48d760;
struct C_48d760_1;
struct C_48d760_2;
struct C_48d760_3 {
    void sub_047db50(unsigned);
};
struct C_48d760 {
    void f_48d760();
    char _0[0xff0];
    C_48d760_3 mff0;
    char _ff1[0x4ff];
    float m14f0;
    char _14f4[0x8c];
    unsigned char m1580;
};
struct C_48d760_1 {
    float m0;
};
struct C_48d760_2 {
    float m0;
};
extern C_48d760_1 data_16af920;
extern C_48d760_2 data_1cc6e88;
void C_48d760::f_48d760() {
    if (m1580 != 0) {
        mff0.sub_047db50(0);
        return;
    }
    float s0_2 = data_1cc6e88.m0 + m14f0;
    float t2 = data_16af920.m0;
    m14f0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    mff0.sub_047db50(3);
}
}

namespace at_48d7b0 {
struct C_48d7b0;
struct C_48d7b0_1;
struct C_48d7b0_10;
struct C_48d7b0_2;
struct C_48d7b0_11;
struct C_48d7b0_3;
struct C_48d7b0_12;
struct C_48d7b0_4;
struct C_48d7b0_13;
struct C_48d7b0_5;
struct C_48d7b0_14;
struct C_48d7b0_6;
struct C_48d7b0_15;
struct C_48d7b0_7;
struct C_48d7b0_16;
struct C_48d7b0_8;
struct C_48d7b0_9;
struct C_48d7b0 {
    void f_48d7b0(unsigned char p1);
    char _0[0x13a0];
    C_48d7b0_3* m13a0;
    char _13a8[0x8];
    C_48d7b0_4* m13b0;
    char _13b8[0x8];
    C_48d7b0_5* m13c0;
    char _13c8[0x8];
    C_48d7b0_6* m13d0;
    char _13d8[0x8];
    C_48d7b0_7* m13e0;
    char _13e8[0x8];
    C_48d7b0_8* m13f0;
    char _13f8[0x8];
    C_48d7b0_2* m1400;
    char _1408[0x18];
    C_48d7b0_1* m1420;
    char _1428[0x8];
    void* m1430;
    Owner* m1438;
};
struct C_48d7b0_1 {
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
    virtual unsigned v19(void*);
};
struct C_48d7b0_10 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_2 {
    char _0[0x60];
    C_48d7b0_10 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_11 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_3 {
    char _0[0x60];
    C_48d7b0_11 m60;
    char _61[0x23f];
    unsigned m2a0;
};
struct C_48d7b0_12 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_4 {
    char _0[0x60];
    C_48d7b0_12 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_13 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_5 {
    char _0[0x60];
    C_48d7b0_13 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_14 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_6 {
    char _0[0x60];
    C_48d7b0_14 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_15 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_7 {
    char _0[0x60];
    C_48d7b0_15 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_16 {
    void sub_047db90(unsigned);
};
struct C_48d7b0_8 {
    char _0[0x60];
    C_48d7b0_16 m60;
    char _61[0x23f];
    float m2a0;
};
struct C_48d7b0_9 {
    void* m0;
    Owner* m8;
};
void C_48d7b0::f_48d7b0(unsigned char p1) {
    C_48d7b0_1* x0_1;
    C_48d7b0_1* x0_10;
    void* x1_1;
    Owner* x21_1;
    C_48d7b0_2* x8_10;
    Owner* x8_12;
    C_48d7b0_3* x8_4;
    C_48d7b0_4* x8_5;
    C_48d7b0_5* x8_6;
    C_48d7b0_6* x8_7;
    C_48d7b0_7* x8_8;
    C_48d7b0_8* x8_9;
    C_48d7b0_9 fr0;
    x0_1 = m1420;
    x1_1 = m1430;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_10 = m1420;
        fr0.m0 = m1430;
        x8_12 = m1438;
        fr0.m8 = x8_12;
        if (x8_12) {
            x8_12->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_10->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    if (p1 == 2) {
        x8_4 = m13a0;
        x8_4->m2a0 = 0;
        x8_4->m60.sub_047db90(1);
        x8_5 = m13b0;
        x8_5->m2a0 = 0.25714284f;
        x8_5->m60.sub_047db90(1);
        x8_6 = m13c0;
        x8_6->m2a0 = 0.5142857f;
        x8_6->m60.sub_047db90(1);
        x8_7 = m13d0;
        x8_7->m2a0 = 0.7714285f;
        x8_7->m60.sub_047db90(1);
        x8_8 = m13e0;
        x8_8->m2a0 = 1.0285714f;
        x8_8->m60.sub_047db90(1);
        x8_9 = m13f0;
        x8_9->m2a0 = 1.2857141f;
        x8_9->m60.sub_047db90(1);
        x8_10 = m1400;
        x8_10->m2a0 = 1.542857f;
        x8_10->m60.sub_047db90(1);
    }
}
}

namespace at_48e260 {
struct C_48e260_0;
struct C_48e260_1;
struct C_48e260_0 {
    unsigned char m0;
};
struct C_48e260_1 {
    unsigned m0;
};
extern C_48e260_0 data_1cafc48;
extern C_48e260_1 data_1cafc50;
float f_48e260() {
    if (!((unsigned long)__atomic_load_n(&data_1cafc48.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cafc48) != 0) {
        data_1cafc50.m0 = 1059648679;
        __cxa_guard_release(&data_1cafc48);
    }
    return *(float*)&data_1cafc50.m0;
}
}

namespace at_48e2c0 {
struct C_48e2c0_0;
struct C_48e2c0_1;
struct C_48e2c0_0 {
    unsigned char m0;
};
struct C_48e2c0_1 {
    unsigned m0;
};
extern C_48e2c0_0 data_1cafc38;
extern C_48e2c0_1 data_1cafc40;
float f_48e2c0() {
    if (!((unsigned long)__atomic_load_n(&data_1cafc38.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cafc38) != 0) {
        data_1cafc40.m0 = 1061180394;
        __cxa_guard_release(&data_1cafc38);
    }
    return *(float*)&data_1cafc40.m0;
}
}

namespace at_48e320 {
struct C_48e320;
struct C_48e320_1;
struct C_48e320_2;
struct C_48e320_3;
struct C_48e320 {
    void f_48e320();
    char _0[0x250];
    C_48e320_3* m250;
    char _258[0x30];
    C_48e320_2* m288;
    char _290[0x14];
    unsigned m2a4;
    unsigned m2a8;
    unsigned m2ac;
};
struct C_48e320_1 {
    V4 m0;
};
struct C_48e320_2 {
    V4 m0;
};
struct C_48e320_3 {
    void sub_0fb6e00(void*);
};
void C_48e320::f_48e320() {
    C_48e320_1 fr0;
    m2a4 = 0;
    m2a8 = 0;
    m2ac = 0;
    C_48e320_3* x0_1 = m250;
    C_48e320_2* x9_1 = m288;
    fr0.m0 = vAdd(x9_1->m0, vMake(0.0f, -2.3499999046325684f, 0.0f, 0.0f));
    x0_1->sub_0fb6e00(&fr0);
}
}

namespace at_48e690 {
struct C_48e690;
struct C_48e690_1;
struct C_48e690 {
    void f_48e690(C_48e690_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48e690_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c8d0;
void C_48e690::f_48e690(C_48e690_1* x1) {
    x1->m0 = &data_1b8c8d0;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48eb30 {
struct C_48eb30;
struct C_48eb30_1;
struct C_48eb30 {
    void f_48eb30(C_48eb30_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48eb30_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c888;
void C_48eb30::f_48eb30(C_48eb30_1* x1) {
    x1->m0 = &data_1b8c888;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48ed80 {
struct C_48ed80;
struct C_48ed80_1;
struct C_48ed80 {
    void f_48ed80(C_48ed80_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48ed80_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c840;
void C_48ed80::f_48ed80(C_48ed80_1* x1) {
    x1->m0 = &data_1b8c840;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48efd0 {
struct C_48efd0;
struct C_48efd0_1;
struct C_48efd0 {
    void f_48efd0(C_48efd0_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48efd0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c7f8;
void C_48efd0::f_48efd0(C_48efd0_1* x1) {
    x1->m0 = &data_1b8c7f8;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48f220 {
struct C_48f220;
struct C_48f220_1;
struct C_48f220 {
    void f_48f220(C_48f220_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48f220_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c7b0;
void C_48f220::f_48f220(C_48f220_1* x1) {
    x1->m0 = &data_1b8c7b0;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48f470 {
struct C_48f470;
struct C_48f470_1;
struct C_48f470 {
    void f_48f470(C_48f470_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48f470_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c768;
void C_48f470::f_48f470(C_48f470_1* x1) {
    x1->m0 = &data_1b8c768;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48f6c0 {
struct C_48f6c0;
struct C_48f6c0_1;
struct C_48f6c0 {
    void f_48f6c0(C_48f6c0_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_48f6c0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
extern char data_1b8c720;
void C_48f6c0::f_48f6c0(C_48f6c0_1* x1) {
    x1->m0 = &data_1b8c720;
    x1->m18 = m18;
    void* x8_4 = m28;
    x1->m38 = m38;
    x1->m28 = x8_4;
    void* x8_5 = m48;
    x1->m58 = m58;
    x1->m48 = x8_5;
    x1->m10 = m10;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
    void* x8_8 = m40;
    x1->m50 = m50;
    x1->m40 = x8_8;
}
}

namespace at_48fe70 {
struct C_48fe70 {
    void sub_0490030(unsigned long);
    void f_48fe70(void* x1, unsigned p2, void* x3);
};
void sub_048fee0(unsigned, void*, unsigned, void*);
void C_48fe70::f_48fe70(void* x1, unsigned p2, void* x3) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(688);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_048fee0((unsigned)x0_2, x1, p2, x3);
    cw.on = false;
    sub_0490030(x0_2);
}
}

namespace at_48fee0 {
struct C_48fee0;
struct C_48fee0_1;
struct C_48fee0 {
    void sub_0fab9d0(void*);
    void f_48fee0(C_48fee0_1* x1, unsigned p2, void* x3);
    void* m0;
    char _8[0x40];
    void* m48;
    Owner* m50;
    char _58[0x8];
    void* m60;
    unsigned m68;
    unsigned short m6c;
    unsigned char m6e;
    char _6f[0x21];
    void* m90;
    char _98[0x8];
    void* ma0;
    char _a8[0x150];
    void* m1f8;
    unsigned char m200;
    char _201[0x7];
    void* m208;
    void* m210;
    void* m218;
    void* m220;
    void* m228;
    void* m230;
    void* m238;
    void* m240;
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    void* m270;
    void* m278;
    unsigned m280;
    char _284[0x4];
    void* m288;
    Wide m290;
    void* m2a0;
    void* m2a8;
};
struct C_48fee0_1 {
    char _0[0x18];
    void* m18;
    Owner* m20;
};
extern char data_1b8c950;
extern char data_1b8c9e0;
extern char data_1b8ca10;
extern char data_1c31358;
void C_48fee0::f_48fee0(C_48fee0_1* x1, unsigned p2, void* x3) {
    sub_0fab9d0(x1);
    m0 = &data_1c31358;
    void* x9_1 = x1->m18;
    Owner* x22_2 = x1->m20;
    if (x22_2) {
        x22_2->__add_shared();
        m48 = x9_1;
        m50 = x22_2;
        x22_2->__add_weak();
        x22_2->__release_shared();
    } else {
        m48 = x9_1;
        m50 = nullptr;
    }
    m0 = &data_1b8c950;
    m6c = 65280;
    m6e = 255;
    m60 = &data_1b8c9e0;
    m68 = 0;
    m90 = nullptr;
    ma0 = nullptr;
    m1f8 = &data_1b8ca10;
    m200 = 0;
    m278 = nullptr;
    m270 = nullptr;
    m268 = nullptr;
    m260 = nullptr;
    m258 = nullptr;
    m250 = nullptr;
    m248 = nullptr;
    m240 = nullptr;
    m238 = nullptr;
    m230 = nullptr;
    m228 = nullptr;
    m220 = nullptr;
    m218 = nullptr;
    m210 = nullptr;
    m208 = nullptr;
    m280 = p2;
    m288 = x3;
    put16(m290, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m2a8 = nullptr;
    m2a0 = nullptr;
}
}

}
// family 0x0484e80 _ZN3per9at_484e808C_484e808f_484e80EPNS0_10C_484e80_5E
// family 0x04855b0 _ZN3per9at_4855b08C_4855b08f_4855b0EPNS0_10C_4855b0_3E
// family 0x04859b0 _ZN3per9at_4859b08C_4859b08f_4859b0EPNS0_10C_4859b0_7EPNS0_10C_4859b0_8E
// family 0x0486090 _ZN3per9at_4860908f_486090EPNS0_10C_486090_1E
// family 0x0486a60 _ZN3per9at_486a608f_486a60EPNS0_10C_486a60_4E
// family 0x0487910 _ZN3per9at_4879108f_487910EPNS0_10C_487910_4E
// family 0x0487c00 _ZN3per9at_487c008f_487c00EPNS0_10C_487c00_1E
// family 0x0487ce0 _ZN3per9at_487ce08C_487ce08f_487ce0Ev
// family 0x0487da0 _ZN3per9at_487da08f_487da0EPvPNS0_10C_487da0_0EPNS0_10C_487da0_1E
// family 0x048d4d0 _ZN3per9at_48d4d08C_48d4d08f_48d4d0Ev
// family 0x048d540 _ZN3per9at_48d5408C_48d5408f_48d540Ev
// family 0x048d560 _ZN3per9at_48d5608C_48d5608f_48d560Ev
// family 0x048d610 _ZN3per9at_48d6108C_48d6108f_48d610Ev
// family 0x048d760 _ZN3per9at_48d7608C_48d7608f_48d760Ev
// family 0x048d7b0 _ZN3per9at_48d7b08C_48d7b08f_48d7b0Eh
// family 0x048e260 _ZN3per9at_48e2608f_48e260Ev
// family 0x048e2c0 _ZN3per9at_48e2c08f_48e2c0Ev
// family 0x048e320 _ZN3per9at_48e3208C_48e3208f_48e320Ev
// family 0x048e690 _ZN3per9at_48e6908C_48e6908f_48e690EPNS0_10C_48e690_1E
// family 0x048eb30 _ZN3per9at_48eb308C_48eb308f_48eb30EPNS0_10C_48eb30_1E
// family 0x048ed80 _ZN3per9at_48ed808C_48ed808f_48ed80EPNS0_10C_48ed80_1E
// family 0x048efd0 _ZN3per9at_48efd08C_48efd08f_48efd0EPNS0_10C_48efd0_1E
// family 0x048f220 _ZN3per9at_48f2208C_48f2208f_48f220EPNS0_10C_48f220_1E
// family 0x048f470 _ZN3per9at_48f4708C_48f4708f_48f470EPNS0_10C_48f470_1E
// family 0x048f6c0 _ZN3per9at_48f6c08C_48f6c08f_48f6c0EPNS0_10C_48f6c0_1E
// family 0x048fe70 _ZN3per9at_48fe708C_48fe708f_48fe70EPvjS2_
// family 0x048fee0 _ZN3per9at_48fee08C_48fee08f_48fee0EPNS0_10C_48fee0_1EjPv
