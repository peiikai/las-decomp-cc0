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
#include "actor/random.h"

namespace per {
namespace at_9c0870 {
struct C_9c0870;
struct C_9c0870_1;
struct C_9c0870_2;
struct C_9c0870 {
    void sub_09c0900(void*);
    void f_9c0870(void* x1, void* x2);
};
struct C_9c0870_1 {
    void* m0;
};
struct C_9c0870_2 {
    void* m0;
    unsigned long m8;
};
void sub_0943e90(unsigned, void*, void*, void*);
extern char data_16ebdf4;
extern char data_1be3ad8;
void C_9c0870::f_9c0870(void* x1, void* x2) {
    C_9c0870_1* x0_2;
    C_9c0870_2 fr0;
    x0_2 = (C_9c0870_1*)::operator new(736);
    fr0.m0 = &data_16ebdf4;
    fr0.m8 = 8;
    {
    auto c3_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0943e90((unsigned)(unsigned long)x0_2, x1, &fr0, x2);
    c3.on = false;
    }
    x0_2->m0 = &data_1be3ad8;
    sub_09c0900(x0_2);
}
}

namespace at_9c11b0 {
struct C_9c11b0_0;
struct C_9c11b0_1;
struct C_9c11b0_2;
struct C_9c11b0_3;
struct C_9c11b0_0 {
    C_9c11b0_0() {}
    C_9c11b0_0(const C_9c11b0_0&);
    void* m0;
    void* m8;
};
struct C_9c11b0_1 {
    void sub_09c12e0(void*);
    C_9c11b0_2* m0;
    C_9c11b0_3* m8;
};
struct C_9c11b0_2 {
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
    virtual void v44();
    virtual void v45();
    virtual unsigned v46();
};
struct C_9c11b0_3 {
    void sub_0864bf0() noexcept;
};
C_9c11b0_0 f_9c11b0(void* x0) {
    unsigned x0_3;
    C_9c11b0_0 result;
    C_9c11b0_1 fr0;
    fr0.sub_09c12e0(x0);
    {
    auto c14_ = [&]() INLINE {
        fr0.m8->sub_0864bf0();
    };
    Guard<decltype(c14_)> c14{c14_, true};
    x0_3 = fr0.m0->v46();
    c14.on = false;
    }
    fr0.m8->sub_0864bf0();
    if (x0_3 >> 0 & 1) {
        fr0.sub_09c12e0(x0);
        {
        auto c15_ = [&]() INLINE {
            fr0.m8->sub_0864bf0();
        };
        Guard<decltype(c15_)> c15{c15_, true};
        fr0.m0->v42();
        c15.on = false;
        }
        fr0.m8->sub_0864bf0();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_9c1490 {
struct C_9c1490;
struct C_9c1490_1;
struct C_9c1490_2;
struct C_9c1490_3;
struct C_9c1490_4;
struct C_9c1490_5;
struct C_9c1490_6;
struct C_9c1490 {
    unsigned f_9c1490(C_9c1490_5* x1, C_9c1490_6* x2);
    void* m0;
};
struct C_9c1490_1 {
    unsigned char m0;
};
struct C_9c1490_2 {
    unsigned char m0;
};
struct C_9c1490_3 {
    unsigned char m0;
};
struct C_9c1490_4 {
    void* m0;
};
struct C_9c1490_5 {
    void sub_09c15b0(void*);
    void sub_09c1630(void*);
    void sub_09c16b0(void*);
};
struct C_9c1490_6 {
    C_9c1490_1* m0;
    void* m8;
};
extern C_9c1490_2 data_16cec25;
extern char data_16cec3a;
extern C_9c1490_3 data_16d4224;
extern char data_16d423f;
unsigned C_9c1490::f_9c1490(C_9c1490_5* x1, C_9c1490_6* x2) {
    unsigned x0_3;
    C_9c1490_1* x10_1;
    void* x11_1;
    C_9c1490_2* x11_6;
    C_9c1490_3* x11_8;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    void* x9_1;
    C_9c1490_4 fr8;
    x10_1 = x2->m0;
    if (x10_1) {
        x11_1 = x2->m8;
        x9_1 = m0;
        if ((unsigned long)x11_1 == 4) {
            if (x10_1->m0 != 74 || x10_1[1].m0 != 111 || x10_1[2].m0 != 105 || x10_1[3].m0 != 110) {
L9c1584:;
                x0_3 = 0;
            } else {
                fr8.m0 = x9_1;
                x1->sub_09c16b0(&fr8);
L9c14f8:;
                x0_3 = 1;
            }
        } else {
            if ((unsigned long)x11_1 == 21) {
                x11_6 = &data_16cec25;
                do {
                    if (x11_6 < (__typeof__(x11_6))&data_16cec3a) {
                        x13_1 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x0_3 = 0;
                        x14_1 = x11_6->m0;
                        x11_6 = x11_6 + 1;
                        if (x13_1 == x14_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x0_3;
                } while (1);
                fr8.m0 = x9_1;
                x1->sub_09c15b0(&fr8);
                goto L9c14f8;
            }
            if ((unsigned long)x11_1 == 27) {
                x11_8 = &data_16d4224;
                do {
                    if (x11_8 < (__typeof__(x11_8))&data_16d423f) {
                        x13_2 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x0_3 = 0;
                        x14_2 = x11_8->m0;
                        x11_8 = x11_8 + 1;
                        if (x13_2 == x14_2) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x0_3;
                } while (1);
                fr8.m0 = x9_1;
                x1->sub_09c1630(&fr8);
                goto L9c14f8;
            }
            goto L9c1584;
        }
    } else {
        goto L9c1584;
    }
    return x0_3;
}
}

namespace at_9c1ac0 {
struct C_9c1ac0;
struct C_9c1ac0_1;
struct C_9c1ac0_2;
struct C_9c1ac0_3;
struct C_9c1ac0_4;
struct C_9c1ac0 {
    void sub_09c1b30(void*, void*, unsigned);
    void f_9c1ac0(void* x1, C_9c1ac0_4* x2);
};
struct C_9c1ac0_1 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_9c1ac0_2 {
    void* m0;
};
struct C_9c1ac0_3 {
    void* m0;
    unsigned long m8;
};
struct C_9c1ac0_4 {
    void* m0;
};
extern char data_16c9e6f;
void C_9c1ac0::f_9c1ac0(void* x1, C_9c1ac0_4* x2) {
    C_9c1ac0_1 fr20;
    C_9c1ac0_2 fr18;
    C_9c1ac0_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16c9e6f;
    fr8.m8 = 4;
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    sub_09c1b30(x1, &fr20, 1);
}
}

namespace at_9c2d30 {
struct C_9c2d30;
struct C_9c2d30_1;
struct C_9c2d30_2;
struct C_9c2d30_3;
struct C_9c2d30_4;
struct C_9c2d30 {
    void sub_09c1b30(void*, void*, unsigned);
    void f_9c2d30(void* x1, C_9c2d30_4* x2);
};
struct C_9c2d30_1 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_9c2d30_2 {
    void* m0;
};
struct C_9c2d30_3 {
    void* m0;
    unsigned long m8;
};
struct C_9c2d30_4 {
    void* m0;
};
extern char data_16c9e6f;
void C_9c2d30::f_9c2d30(void* x1, C_9c2d30_4* x2) {
    C_9c2d30_1 fr20;
    C_9c2d30_2 fr18;
    C_9c2d30_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = x2->m0;
    fr8.m0 = &data_16c9e6f;
    fr8.m8 = 4;
    cw.on = true;
    fr20.sub_109fc50(&fr18, &fr8);
    cw.on = false;
    sub_09c1b30(x1, &fr20, 0);
}
}

namespace at_9c2f20 {
struct C_9c2f20_1;
struct C_9c2f20;
struct C_9c2f20_1 {
    void sub_001da50();
    void* m0;
};
struct C_9c2f20 {
    void f_9c2f20();
    void* m0;
    char _8[0x18];
    C_9c2f20_1 m20;
    char _28[0x2a0];
    void* m2c8;
    char _2d0[0x8];
    Owner* m2d8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1be3788;
extern char data_1be37c0;
void C_9c2f20::f_9c2f20() {
    m0 = &data_1be3788;
    m20.m0 = &data_1be37c0;
    Owner* x21_1 = m2d8;
    m2c8 = ((char*)&data_1be37c0 + 392);
    if (x21_1) {
        x21_1->__release_shared();
    }
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_9c2fb0 {
struct C_9c2fb0_1;
struct C_9c2fb0;
struct C_9c2fb0_1 {
    void sub_001da50();
    void* m0;
};
struct C_9c2fb0 {
    void f_9c2fb0();
    void* m0;
    char _8[0x18];
    C_9c2fb0_1 m20;
    char _28[0x2a0];
    void* m2c8;
    char _2d0[0x8];
    Owner* m2d8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1be3788;
extern char data_1be37c0;
void C_9c2fb0::f_9c2fb0() {
    m0 = &data_1be3788;
    m20.m0 = &data_1be37c0;
    Owner* x21_1 = m2d8;
    m2c8 = ((char*)&data_1be37c0 + 392);
    if (x21_1) {
        x21_1->__release_shared();
    }
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_9c4950 {
struct C_9c4950;
struct C_9c4950_1;
struct C_9c4950_2;
struct C_9c4950 {
    void sub_0943e90(void*, void*, void*);
    void f_9c4950(void* x1);
    void* m0;
};
struct C_9c4950_1 {
    void* m0;
    unsigned long m8;
};
struct C_9c4950_2 {
    void* m0;
    void* m8;
};
extern char data_16ba190;
extern char data_1be4250;
void C_9c4950::f_9c4950(void* x1) {
    C_9c4950_1 fr10;
    C_9c4950_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ba190;
    fr10.m8 = 9;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be4250;
}
}

namespace at_9c5300 {
struct C_9c5300;
struct C_9c5300_1;
struct C_9c5300_2;
struct C_9c5300_3;
struct C_9c5300_4;
struct C_9c5300_5;
struct C_9c5300_6;
struct C_9c5300_7;
struct C_9c5300 {
    unsigned f_9c5300(C_9c5300_6* x1, C_9c5300_7* x2);
    void* m0;
    C_9c5300_4* m8;
};
struct C_9c5300_1 {
    unsigned char m0;
};
struct C_9c5300_2 {
    unsigned char m0;
};
struct C_9c5300_3 {
    unsigned char m0;
};
struct C_9c5300_4 {
    void sub_09c4320();
};
struct C_9c5300_5 {
    void* m0;
    C_9c5300_4* m8;
};
struct C_9c5300_6 {
    void sub_09c5420(void*);
    void sub_09c54b0(void*);
};
struct C_9c5300_7 {
    C_9c5300_1* m0;
    void* m8;
};
extern C_9c5300_3 data_16b8535;
extern char data_16b8547;
extern C_9c5300_2 data_16e4f8d;
extern char data_16e4f9c;
unsigned C_9c5300::f_9c5300(C_9c5300_6* x1, C_9c5300_7* x2) {
    C_9c5300_1* x10_1;
    C_9c5300_2* x11_5;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    void* x9_1;
    C_9c5300_3* x9_3;
    C_9c5300_4* x9_5;
    unsigned x9_7;
    C_9c5300_4* x9_9;
    C_9c5300_5 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto L9c534c;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 18) {
        goto L9c53a4;
    }
n2:;
    x9_3 = &data_16b8535;
L9c5334:;
    if (x9_3 >= (__typeof__(x9_3))&data_16b8547) {
        goto L9c5354;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto L9c5334;
    }
L9c534c:;
    x9_7 = 0;
    goto L9c5394;
L9c5354:;
    fr0.m0 = m0;
    x9_5 = m8;
    fr0.m8 = x9_5;
    if (!x9_5) {
        goto L9c537c;
    }
n5:;
    ((Owner*)x9_5)->__add_shared();
L9c537c:;
    x1->sub_09c5420(&fr0);
L9c5388:;
    fr0.m8->sub_09c4320();
    x9_7 = 1;
L9c5394:;
    return x9_7;
L9c53a4:;
    if ((unsigned long)x9_1 != 15) {
        goto L9c534c;
    }
n6:;
    x11_5 = &data_16e4f8d;
L9c53bc:;
    if (x11_5 >= (__typeof__(x11_5))&data_16e4f9c) {
        goto L9c53dc;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_7 = 0;
    x14_1 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_1) {
        goto L9c53bc;
    }
    goto L9c5394;
L9c53dc:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto L9c5404;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
L9c5404:;
    x1->sub_09c54b0(&fr0);
    goto L9c5388;
}
}

namespace at_9c5420 {
struct C_9c5420_0;
struct C_9c5420_1;
struct C_9c5420_2;
struct C_9c5420_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_9c5420_1* m20;
    char _28[0x8];
};
struct C_9c5420_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9c5420_2 {
    void* m0;
    void* m8;
};
void sub_09c4320(void*);
extern char data_1be46c8;
void* f_9c5420(void* x0, C_9c5420_2* x1) {
    C_9c5420_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1be46c8;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_9c5420_1*)&fr0;
    fr0.sub_011b350(x0);
    C_9c5420_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_09c4320(nullptr);
    return x0;
}
}

namespace at_9c54b0 {
struct C_9c54b0_0;
struct C_9c54b0_1;
struct C_9c54b0_2;
struct C_9c54b0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_9c54b0_1* m20;
    char _28[0x8];
};
struct C_9c54b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9c54b0_2 {
    void* m0;
    void* m8;
};
void sub_09c4320(void*);
extern char data_1be4680;
void* f_9c54b0(void* x0, C_9c54b0_2* x1) {
    C_9c54b0_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1be4680;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_9c54b0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_9c54b0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_09c4320(nullptr);
    return x0;
}
}

namespace at_9c5680 {
struct C_9c5680_0;
struct C_9c5680_1;
struct C_9c5680_0 {
    C_9c5680_1* m0;
};
struct C_9c5680_1 {
    char _0[0xc3];
    unsigned char mc3;
};
extern C_9c5680_0 data_1cc1368;
unsigned long f_9c5680() {
    return (unsigned long)data_1cc1368.m0->mc3;
}
}

namespace at_9c5980 {
struct C_9c5980;
struct C_9c5980_1;
struct C_9c5980_2;
struct C_9c5980_3;
struct C_9c5980_4;
struct C_9c5980_5;
struct C_9c5980_6;
struct C_9c5980_7;
struct C_9c5980 {
    unsigned f_9c5980(C_9c5980_6* x1, C_9c5980_7* x2);
    void* m0;
    C_9c5980_4* m8;
};
struct C_9c5980_1 {
    unsigned char m0;
};
struct C_9c5980_2 {
    unsigned char m0;
};
struct C_9c5980_3 {
    unsigned char m0;
};
struct C_9c5980_4 {
    void sub_09c4320();
};
struct C_9c5980_5 {
    void* m0;
    C_9c5980_4* m8;
};
struct C_9c5980_6 {
    void sub_09c5aa0(void*);
    void sub_09c5b30(void*);
};
struct C_9c5980_7 {
    C_9c5980_1* m0;
    void* m8;
};
extern C_9c5980_2 data_16bb9b9;
extern char data_16bb9c3;
extern C_9c5980_3 data_16ebdfd;
extern char data_16ebe05;
unsigned C_9c5980::f_9c5980(C_9c5980_6* x1, C_9c5980_7* x2) {
    C_9c5980_1* x10_1;
    C_9c5980_2* x11_5;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    void* x9_1;
    C_9c5980_3* x9_3;
    C_9c5980_4* x9_5;
    unsigned x9_7;
    C_9c5980_4* x9_9;
    C_9c5980_5 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto L9c59cc;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 8) {
        goto L9c5a24;
    }
n2:;
    x9_3 = &data_16ebdfd;
L9c59b4:;
    if (x9_3 >= (__typeof__(x9_3))&data_16ebe05) {
        goto L9c59d4;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto L9c59b4;
    }
L9c59cc:;
    x9_7 = 0;
    goto L9c5a14;
L9c59d4:;
    fr0.m0 = m0;
    x9_5 = m8;
    fr0.m8 = x9_5;
    if (!x9_5) {
        goto L9c59fc;
    }
n5:;
    ((Owner*)x9_5)->__add_shared();
L9c59fc:;
    x1->sub_09c5aa0(&fr0);
L9c5a08:;
    fr0.m8->sub_09c4320();
    x9_7 = 1;
L9c5a14:;
    return x9_7;
L9c5a24:;
    if ((unsigned long)x9_1 != 10) {
        goto L9c59cc;
    }
n6:;
    x11_5 = &data_16bb9b9;
L9c5a3c:;
    if (x11_5 >= (__typeof__(x11_5))&data_16bb9c3) {
        goto L9c5a5c;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_7 = 0;
    x14_1 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_1) {
        goto L9c5a3c;
    }
    goto L9c5a14;
L9c5a5c:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto L9c5a84;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
L9c5a84:;
    x1->sub_09c5b30(&fr0);
    goto L9c5a08;
}
}

namespace at_9c5d30 {
struct C_9c5d30;
struct C_9c5d30_1;
struct C_9c5d30_2;
struct C_9c5d30 {
    void f_9c5d30();
    void* m0;
};
struct C_9c5d30_1 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_9c5d30_2 {
    void* m0;
    unsigned long m8;
};
void sub_09c5d80(unsigned);
extern char data_16d4098;
void C_9c5d30::f_9c5d30() {
    unsigned x0_2;
    C_9c5d30_1 fr18;
    C_9c5d30_2 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = m0;
    fr8.m0 = &data_16d4098;
    fr8.m8 = 9;
    cw.on = true;
    x0_2 = fr18.sub_109f7b0(&fr8);
    cw.on = false;
    sub_09c5d80(x0_2 & 1);
}
}

namespace at_9c5fe0 {
struct C_9c5fe0;
struct C_9c5fe0_1;
struct C_9c5fe0_2;
struct C_9c5fe0_3;
struct C_9c5fe0 {
    void f_9c5fe0();
    void* m0;
};
struct C_9c5fe0_1 {
    void sub_09c6030();
};
struct C_9c5fe0_2 {
    C_9c5fe0_1* sub_109f860(void*);
    void* m0;
};
struct C_9c5fe0_3 {
    void* m0;
    unsigned long m8;
};
extern char data_16e17b1;
void C_9c5fe0::f_9c5fe0() {
    C_9c5fe0_1* x0_2;
    C_9c5fe0_2 fr18;
    C_9c5fe0_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = m0;
    fr8.m0 = &data_16e17b1;
    fr8.m8 = 9;
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    x0_2->sub_09c6030();
}
}

namespace at_9c8490 {
struct C_9c8490;
struct C_9c8490_1;
struct C_9c8490 {
    void f_9c8490(unsigned p1);
    char _0[0xd8];
    C_9c8490_1* md8;
    Owner* me0;
};
struct C_9c8490_1 {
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
    virtual void v19(void*, unsigned);
};
extern char data_16c4a06;
extern char data_16ccfc5;
void C_9c8490::f_9c8490(unsigned p1) {
    Owner* x19_1;
    C_9c8490_1* x20_1;
    unsigned x21_2;
    bool x22_1;
    x20_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x22_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x22_1) {
        x21_2 = p1 & 1;
        cw.on = true;
        x20_1->v19(&data_16ccfc5, x21_2);
        cw.on = false;
        cw.on = true;
        x20_1->v19(&data_16c4a06, x21_2);
        cw.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_9c8d30 {
struct C_9c8d30;
struct C_9c8d30_1;
struct C_9c8d30_8;
struct C_9c8d30_2;
struct C_9c8d30_3;
struct C_9c8d30_4;
struct C_9c8d30_5;
struct C_9c8d30_6;
struct C_9c8d30_7;
struct C_9c8d30 {
    void f_9c8d30(C_9c8d30_7* x1);
    C_9c8d30_2* m0;
};
struct C_9c8d30_1 {
    void* m0;
};
struct C_9c8d30_8 {
};
struct C_9c8d30_2 {
    char _0[0x2e0];
    C_9c8d30_8 m2e0;
    char _2e1[0x1f];
    unsigned long m300;
};
struct C_9c8d30_3 {
    float sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_9c8d30_4 {
    void* m0;
};
struct C_9c8d30_5 {
    void* m0;
    unsigned long m8;
};
struct C_9c8d30_6 {
    char _0[0x8];
    Owner* m8;
};
struct C_9c8d30_7 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_9c8d30_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
void lib_placedv_27(void*, void*, float) __asm__("placedv:27");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16c9e6f;
extern char data_16e564e;
extern char data_1b50070;
void C_9c8d30::f_9c8d30(C_9c8d30_7* x1) {
    C_9c8d30_1* x0_7;
    Owner* x19_2;
    C_9c8d30_2* x20_1;
    unsigned long x2_2;
    unsigned long x8_3;
    C_9c8d30_3 fr30;
    C_9c8d30_4 fr28;
    C_9c8d30_5 fr18;
    C_9c8d30_6 fr8;
    fr28.m0 = x1->m0;
    fr18.m0 = &data_16c9e6f;
    fr18.m8 = 4;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr30.sub_109fc50(&fr28, &fr18);
    cw.on = false;
    x2_2 = fr30.m8;
    if (x2_2 >= 32) {
        x0_7 = lib___cxa_allocate_exception(16);
        {
        auto c10_ = [&]() INLINE {
            lib___cxa_free_exception(x0_7);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_7, &data_16e564e);
        c10.on = false;
        }
        x0_7->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        cw.on = true;
        lib___cxa_throw(x0_7, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
        cw.on = false;
    } else {
        x20_1 = m0;
        x20_1->m300 = x2_2;
        if (x2_2 != 0) {
            __builtin_memcpy(&x20_1->m2e0, fr30.m0, x2_2);
            x8_3 = x20_1->m300;
        } else {
            x8_3 = 0;
        }
        *(unsigned char*)((char*)((char*)x20_1 + x8_3) + 736) = 0;
        put<27, float>(&fr8, m0, -1.0f);
        x19_2 = fr8.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_9cd700 {
struct C_9cd700;
struct C_9cd700_1;
struct C_9cd700_2;
struct C_9cd700 {
    void sub_0943e90(void*, void*, void*);
    void f_9cd700(void* x1);
    void* m0;
};
struct C_9cd700_1 {
    void* m0;
    unsigned long m8;
};
struct C_9cd700_2 {
    void* m0;
    void* m8;
};
extern char data_16c0c56;
extern char data_1be51f8;
void C_9cd700::f_9cd700(void* x1) {
    C_9cd700_1 fr10;
    C_9cd700_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c0c56;
    fr10.m8 = 13;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1be51f8;
}
}

namespace at_9cdfa0 {
struct C_9cdfa0;
struct C_9cdfa0_1;
struct C_9cdfa0_2;
struct C_9cdfa0_3;
struct C_9cdfa0_4;
struct C_9cdfa0_5;
struct C_9cdfa0_6;
struct C_9cdfa0 {
    unsigned f_9cdfa0(C_9cdfa0_5* x1, C_9cdfa0_6* x2);
    void* m0;
    C_9cdfa0_4* m8;
};
struct C_9cdfa0_1 {
    void* m0;
    C_9cdfa0_4* m8;
};
struct C_9cdfa0_2 {
    unsigned char m0;
};
struct C_9cdfa0_3 {
    unsigned char m0;
};
struct C_9cdfa0_4 {
    void sub_09cd0d0();
};
struct C_9cdfa0_5 {
    void sub_09ce050(void*);
};
struct C_9cdfa0_6 {
    C_9cdfa0_2* m0;
    void* m8;
};
extern C_9cdfa0_3 data_16d8e67;
extern char data_16d8e71;
unsigned C_9cdfa0::f_9cdfa0(C_9cdfa0_5* x1, C_9cdfa0_6* x2) {
    C_9cdfa0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 10) {
        return 0;
    }
    C_9cdfa0_3* x10_3 = &data_16d8e67;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16d8e71) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_9cdfa0_1 fr0;
    fr0.m0 = m0;
    C_9cdfa0_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_09ce050(&fr0);
    fr0.m8->sub_09cd0d0();
    return 1;
}
}

namespace at_9ce050 {
struct C_9ce050_0;
struct C_9ce050_1;
struct C_9ce050_2;
struct C_9ce050_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_9ce050_1* m20;
    char _28[0x8];
};
struct C_9ce050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9ce050_2 {
    void* m0;
    void* m8;
};
void sub_09cd0d0(void*);
extern char data_1be55e0;
void* f_9ce050(void* x0, C_9ce050_2* x1) {
    C_9ce050_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1be55e0;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_9ce050_1*)&fr0;
    fr0.sub_011b350(x0);
    C_9ce050_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_09cd0d0(nullptr);
    return x0;
}
}

namespace at_9ce230 {
unsigned f_9ce230() {
    if ((randomNext() & 63) != 0) {
        return 0;
    }
    return (randomNext() & 1) + 1;
}
}

}
// family 0x09c0870 _ZN3per9at_9c08708C_9c08708f_9c0870EPvS2_
// family 0x09c11b0 _ZN3per9at_9c11b08f_9c11b0EPv
// family 0x09c1490 _ZN3per9at_9c14908C_9c14908f_9c1490EPNS0_10C_9c1490_5EPNS0_10C_9c1490_6E
// family 0x09c1ac0 _ZN3per9at_9c1ac08C_9c1ac08f_9c1ac0EPvPNS0_10C_9c1ac0_4E
// family 0x09c2d30 _ZN3per9at_9c2d308C_9c2d308f_9c2d30EPvPNS0_10C_9c2d30_4E
// family 0x09c2f20 _ZN3per9at_9c2f208C_9c2f208f_9c2f20Ev
// family 0x09c2fb0 _ZN3per9at_9c2fb08C_9c2fb08f_9c2fb0Ev
// family 0x09c4950 _ZN3per9at_9c49508C_9c49508f_9c4950EPv
// family 0x09c5300 _ZN3per9at_9c53008C_9c53008f_9c5300EPNS0_10C_9c5300_6EPNS0_10C_9c5300_7E
// family 0x09c5420 _ZN3per9at_9c54208f_9c5420EPvPNS0_10C_9c5420_2E
// family 0x09c54b0 _ZN3per9at_9c54b08f_9c54b0EPvPNS0_10C_9c54b0_2E
// family 0x09c5680 _ZN3per9at_9c56808f_9c5680Ev
// family 0x09c5980 _ZN3per9at_9c59808C_9c59808f_9c5980EPNS0_10C_9c5980_6EPNS0_10C_9c5980_7E
// family 0x09c5d30 _ZN3per9at_9c5d308C_9c5d308f_9c5d30Ev
// family 0x09c5fe0 _ZN3per9at_9c5fe08C_9c5fe08f_9c5fe0Ev
// family 0x09c8490 _ZN3per9at_9c84908C_9c84908f_9c8490Ej
// family 0x09c8d30 _ZN3per9at_9c8d308C_9c8d308f_9c8d30EPNS0_10C_9c8d30_7E
// family 0x09cd700 _ZN3per9at_9cd7008C_9cd7008f_9cd700EPv
// family 0x09cdfa0 _ZN3per9at_9cdfa08C_9cdfa08f_9cdfa0EPNS0_10C_9cdfa0_5EPNS0_10C_9cdfa0_6E
// family 0x09ce050 _ZN3per9at_9ce0508f_9ce050EPvPNS0_10C_9ce050_2E
// family 0x09ce230 _ZN3per9at_9ce2308f_9ce230Ev
