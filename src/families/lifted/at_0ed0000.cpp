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
#include "actor/vec_set.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_ed0dc0 {
struct C_ed0dc0;
struct C_ed0dc0_2;
struct C_ed0dc0_1;
struct C_ed0dc0 {
    void f_ed0dc0();
    char _0[0x8];
    C_ed0dc0_1* m8;
};
struct C_ed0dc0_2 {
    void sub_1121320();
};
struct C_ed0dc0_1 {
    char _0[0x9e8];
    C_ed0dc0_2 m9e8;
    char _9e9[0x1ecb];
    unsigned m28b4;
};
void C_ed0dc0::f_ed0dc0() {
    C_ed0dc0_1* x19_1 = m8;
    x19_1->m9e8.sub_1121320();
    __atomic_store_n(&x19_1->m28b4, 2, __ATOMIC_RELEASE);
}
}

namespace at_ed0e00 {
struct C_ed0e00_0;
struct C_ed0e00_3;
struct C_ed0e00_1;
struct C_ed0e00_2;
struct C_ed0e00_0 {
    unsigned m0;
    unsigned m4;
};
struct C_ed0e00_3 {
    float sub_1121ee0(unsigned);
};
struct C_ed0e00_1 {
    char _0[0x9e8];
    C_ed0e00_3 m9e8;
    char _9e9[0x1f4f];
    unsigned m2938;
    char _293c[0x40c];
    unsigned m2d48;
    char _2d4c[0x40c];
    unsigned m3158;
    char _315c[0x40c];
    unsigned m3568;
    char _356c[0x40c];
    unsigned m3978;
    char _397c[0x40c];
    unsigned m3d88;
    char _3d8c[0x40c];
    C_ed0e00_0 m4198;
    char _41a0[0x408];
    C_ed0e00_0 m45a8;
    char _45b0[0x408];
    C_ed0e00_0 m49b8;
    char _49c0[0x408];
    C_ed0e00_0 m4dc8;
    char _4dd0[0x408];
    C_ed0e00_0 m51d8;
    char _51e0[0x408];
    C_ed0e00_0 m55e8;
    char _55f0[0x408];
    C_ed0e00_0 m59f8;
    char _5a00[0x408];
    C_ed0e00_0 m5e08;
    char _5e10[0x408];
    C_ed0e00_0 m6218;
    char _6220[0x408];
    C_ed0e00_0 m6628;
    char _6630[0x408];
    C_ed0e00_0 m6a38;
    char _6a40[0x408];
    C_ed0e00_0 m6e48;
    char _6e50[0x408];
    C_ed0e00_0 m7258;
    char _7260[0x408];
    C_ed0e00_0 m7668;
    char _7670[0x408];
    C_ed0e00_0 m7a78;
    char _7a80[0x408];
    C_ed0e00_0 m7e88;
    char _7e90[0x408];
    C_ed0e00_0 m8298;
    char _82a0[0x408];
    C_ed0e00_0 m86a8;
    char _86b0[0x408];
    C_ed0e00_0 m8ab8;
    char _8ac0[0x408];
    C_ed0e00_0 m8ec8;
    char _8ed0[0x408];
    C_ed0e00_0 m92d8;
    char _92e0[0x408];
    C_ed0e00_0 m96e8;
    char _96f0[0x408];
    C_ed0e00_0 m9af8;
    char _9b00[0x408];
    C_ed0e00_0 m9f08;
    char _9f10[0x408];
    C_ed0e00_0 ma318;
    char _a320[0x408];
    C_ed0e00_0 ma728;
};
struct C_ed0e00_2 {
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
    virtual unsigned v12(unsigned);
};
float sub_1121ee0(void*, unsigned);
float f_ed0e00(C_ed0e00_1* x0, C_ed0e00_2* x1) {
    float s0;
    unsigned x0_2;
    C_ed0e00_0* x20_1;
    unsigned long x8_61;
    if (x1) {
        x0_2 = x1->v12((unsigned)(unsigned long)x1);
        if (x0->m2938 != x0_2) {
            if (x0->m2d48 != x0_2) {
                if (x0->m3158 != x0_2) {
                    if (x0->m3568 != x0_2) {
                        if (x0->m3978 != x0_2) {
                            if (x0->m3d88 != x0_2) {
                                x20_1 = &x0->m4198;
                                if (x20_1->m0 != x0_2) {
                                    x20_1 = &x0->m45a8;
                                    if (x20_1->m0 != x0_2) {
                                        x20_1 = &x0->m49b8;
                                        if (x20_1->m0 != x0_2) {
                                            x20_1 = &x0->m4dc8;
                                            if (x20_1->m0 != x0_2) {
                                                x20_1 = &x0->m51d8;
                                                if (x20_1->m0 != x0_2) {
                                                    x20_1 = &x0->m55e8;
                                                    if (x20_1->m0 != x0_2) {
                                                        x20_1 = &x0->m59f8;
                                                        if (x20_1->m0 != x0_2) {
                                                            x20_1 = &x0->m5e08;
                                                            if (x20_1->m0 != x0_2) {
                                                                x20_1 = &x0->m6218;
                                                                if (x20_1->m0 != x0_2) {
                                                                    x20_1 = &x0->m6628;
                                                                    if (x20_1->m0 != x0_2) {
                                                                        x20_1 = &x0->m6a38;
                                                                        if (x20_1->m0 != x0_2) {
                                                                            x20_1 = &x0->m6e48;
                                                                            if (x20_1->m0 != x0_2) {
                                                                                x20_1 = &x0->m7258;
                                                                                if (x20_1->m0 != x0_2) {
                                                                                    x20_1 = &x0->m7668;
                                                                                    if (x20_1->m0 != x0_2) {
                                                                                        x20_1 = &x0->m7a78;
                                                                                        if (x20_1->m0 != x0_2) {
                                                                                            x20_1 = &x0->m7e88;
                                                                                            if (x20_1->m0 != x0_2) {
                                                                                                x20_1 = &x0->m8298;
                                                                                                if (x20_1->m0 != x0_2) {
                                                                                                    x20_1 = &x0->m86a8;
                                                                                                    if (x20_1->m0 != x0_2) {
                                                                                                        x20_1 = &x0->m8ab8;
                                                                                                        if (x20_1->m0 != x0_2) {
                                                                                                            x20_1 = &x0->m8ec8;
                                                                                                            if (x20_1->m0 != x0_2) {
                                                                                                                x20_1 = &x0->m92d8;
                                                                                                                if (x20_1->m0 != x0_2) {
                                                                                                                    x20_1 = &x0->m96e8;
                                                                                                                    if (x20_1->m0 != x0_2) {
                                                                                                                        x20_1 = &x0->m9af8;
                                                                                                                        if (x20_1->m0 != x0_2) {
                                                                                                                            x20_1 = &x0->m9f08;
                                                                                                                            if (x20_1->m0 != x0_2) {
                                                                                                                                x20_1 = &x0->ma318;
                                                                                                                                if (x20_1->m0 != x0_2) {
                                                                                                                                    x20_1 = &x0->ma728;
                                                                                                                                    if (x20_1->m0 == x0_2) {
Led10a8:;
                                                                                                                                        s0 = sub_1121ee0(&x0->m9e8, x20_1->m4);
                                                                                                                                        x20_1->m0 = 0xffffffff;
                                                                                                                                    }
                                                                                                                                } else {
                                                                                                                                    goto Led10a8;
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                goto Led10a8;
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            goto Led10a8;
                                                                                                                        }
                                                                                                                    } else {
                                                                                                                        goto Led10a8;
                                                                                                                    }
                                                                                                                } else {
                                                                                                                    goto Led10a8;
                                                                                                                }
                                                                                                            } else {
                                                                                                                goto Led10a8;
                                                                                                            }
                                                                                                        } else {
                                                                                                            goto Led10a8;
                                                                                                        }
                                                                                                    } else {
                                                                                                        goto Led10a8;
                                                                                                    }
                                                                                                } else {
                                                                                                    goto Led10a8;
                                                                                                }
                                                                                            } else {
                                                                                                goto Led10a8;
                                                                                            }
                                                                                        } else {
                                                                                            goto Led10a8;
                                                                                        }
                                                                                    } else {
                                                                                        goto Led10a8;
                                                                                    }
                                                                                } else {
                                                                                    goto Led10a8;
                                                                                }
                                                                            } else {
                                                                                goto Led10a8;
                                                                            }
                                                                        } else {
                                                                            goto Led10a8;
                                                                        }
                                                                    } else {
                                                                        goto Led10a8;
                                                                    }
                                                                } else {
                                                                    goto Led10a8;
                                                                }
                                                            } else {
                                                                goto Led10a8;
                                                            }
                                                        } else {
                                                            goto Led10a8;
                                                        }
                                                    } else {
                                                        goto Led10a8;
                                                    }
                                                } else {
                                                    goto Led10a8;
                                                }
                                            } else {
                                                goto Led10a8;
                                            }
                                        } else {
                                            goto Led10a8;
                                        }
                                    } else {
                                        goto Led10a8;
                                    }
                                } else {
                                    goto Led10a8;
                                }
                            } else {
                                x8_61 = 15752;
Led10a4:;
                                x20_1 = (C_ed0e00_0*)((char*)x0 + x8_61);
                                goto Led10a8;
                            }
                        } else {
                            x8_61 = 14712;
                            goto Led10a4;
                        }
                    } else {
                        x8_61 = 13672;
                        goto Led10a4;
                    }
                } else {
                    x8_61 = 12632;
                    goto Led10a4;
                }
            } else {
                x8_61 = 11592;
                goto Led10a4;
            }
        } else {
            x8_61 = 10552;
            goto Led10a4;
        }
    }
    return s0;
}
}

namespace at_ed1150 {
struct C_ed1150_0;
struct C_ed1150_1;
struct C_ed1150_2;
struct C_ed1150_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ed1150_1 {
    void* m0;
};
struct C_ed1150_2 {
    char _0[0x180];
    C_ed1150_0* m180;
};
C_ed1150_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_ed1150(void* x0, C_ed1150_2* x1) {
    C_ed1150_0* x0_1 = x1->m180;
    if (x0_1) {
        x0_1->v6();
        return;
    }
    C_ed1150_1* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_ed9e10 {
struct C_ed9e10;
struct C_ed9e10_1;
struct C_ed9e10 {
    void f_ed9e10();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_ed9e10_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
};
struct C_ed9e10_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2a250;
void C_ed9e10::f_ed9e10() {
    Owner* x20_1 = m68;
    m0 = &data_1c2a250;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_ed9f70 {
struct C_ed9f70;
struct C_ed9f70_1;
struct C_ed9f70 {
    C_ed9f70_1 f_ed9f70();
    char _0[0x60];
    void* m60;
    Owner* m68;
};
struct C_ed9f70_1 {
    C_ed9f70_1() {}
    C_ed9f70_1(const C_ed9f70_1&);
    void* m0;
    Owner* m8;
};
C_ed9f70_1 C_ed9f70::f_ed9f70() {
    C_ed9f70_1 result;
    result.m0 = m60;
    Owner* x9_2 = m68;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
    }
    return result;
}
}

namespace at_ed9fa0 {
struct C_ed9fa0;
struct C_ed9fa0_1;
struct C_ed9fa0 {
    void f_ed9fa0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_ed9fa0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
};
struct C_ed9fa0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2a1f8;
extern char data_1c2a250;
void C_ed9fa0::f_ed9fa0() {
    m0 = &data_1c2a1f8;
    m18 = &data_1c2a250;
    Owner* x20_1 = m80;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_eda050 {
struct C_eda050;
struct C_eda050_1;
struct C_eda050 {
    void f_eda050();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_eda050_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
};
struct C_eda050_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2a1f8;
extern char data_1c2a250;
void C_eda050::f_eda050() {
    m0 = &data_1c2a1f8;
    m18 = &data_1c2a250;
    Owner* x20_1 = m80;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_eda100 {
struct C_eda100;
struct C_eda100_1;
struct C_eda100 {
    void f_eda100();
    char _0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_eda100_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
};
struct C_eda100_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2a250;
void C_eda100::f_eda100() {
    Owner* x20_1 = m80;
    m18 = &data_1c2a250;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
}
}

namespace at_edbf20 {
struct C_edbf20;
struct C_edbf20_13;
struct C_edbf20_12;
struct C_edbf20_11;
struct C_edbf20_10;
struct C_edbf20_9;
struct C_edbf20_8;
struct C_edbf20_1;
struct C_edbf20_2;
struct C_edbf20_3;
struct C_edbf20_4;
struct C_edbf20_5;
struct C_edbf20_6;
struct C_edbf20_7;
struct C_edbf20 {
    void f_edbf20();
    C_edbf20_1* m0;
};
struct C_edbf20_13 {
};
struct C_edbf20_12 {
};
struct C_edbf20_11 {
};
struct C_edbf20_10 {
};
struct C_edbf20_9 {
};
struct C_edbf20_8 {
};
struct C_edbf20_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0xc0];
    C_edbf20_8 md0;
    char _d1[0x1f];
    C_edbf20_7* mf0;
    char _f8[0x8];
    C_edbf20_9 m100;
    char _101[0x1f];
    C_edbf20_6* m120;
    char _128[0x8];
    C_edbf20_10 m130;
    char _131[0x1f];
    C_edbf20_5* m150;
    char _158[0x8];
    C_edbf20_11 m160;
    char _161[0x1f];
    C_edbf20_4* m180;
    char _188[0x8];
    C_edbf20_12 m190;
    char _191[0x1f];
    C_edbf20_3* m1b0;
    char _1b8[0x8];
    C_edbf20_13 m1c0;
    char _1c1[0x1f];
    C_edbf20_2* m1e0;
};
struct C_edbf20_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_edbf20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_edbf20_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_edbf20_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_edbf20_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_edbf20_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_edbf20::f_edbf20() {
    C_edbf20_1* x19_1 = m0;
    m0 = nullptr;
    if (!x19_1) {
        return;
    }
    C_edbf20_2* x0_1p = x19_1->m1e0;
    if ((void*)&x19_1->m1c0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    C_edbf20_3* x0_2p = x19_1->m1b0;
    if ((void*)&x19_1->m190 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    C_edbf20_4* x0_3p = x19_1->m180;
    if ((void*)&x19_1->m160 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_edbf20_5* x0_4p = x19_1->m150;
    if ((void*)&x19_1->m130 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_edbf20_6* x0_5p = x19_1->m120;
    if ((void*)&x19_1->m100 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    C_edbf20_7* x0_6p = x19_1->mf0;
    if ((void*)&x19_1->md0 == (void*)x0_6p) {
        x0_6p->v4();
    } else {
        if (x0_6p) {
            x0_6p->v5();
        }
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_edcf00 {
struct C_edcf00;
struct C_edcf00_1;
struct C_edcf00_2;
struct C_edcf00 {
    void f_edcf00(C_edcf00_1* x1, C_edcf00_2* x2);
    char _0[0x8];
    unsigned long m8;
};
struct C_edcf00_1 {
    signed char m0;
};
struct C_edcf00_2 {
    unsigned char m0;
};
void C_edcf00::f_edcf00(C_edcf00_1* x1, C_edcf00_2* x2) {
    unsigned long x8_1 = m8;
    unsigned long x9_1 = (long)x1->m0;
    *(unsigned char*)((char*)(x8_1 + x9_1) + 188) = x2->m0;
}
}

namespace at_edd310 {
struct C_edd310;
struct C_edd310_1;
struct C_edd310 {
    unsigned long f_edd310(C_edd310_1* x1);
    char _0[0x8];
    unsigned long m8;
};
struct C_edd310_1 {
    signed char m0;
};
unsigned long C_edd310::f_edd310(C_edd310_1* x1) {
    return (unsigned long)*(unsigned char*)((char*)(m8 + (long)x1->m0) + 188);
}
}

namespace at_edd510 {
struct C_edd510;
struct C_edd510_1;
struct C_edd510_2;
struct C_edd510 {
    V4 f_edd510(C_edd510_2* x1);
    char _0[0x8];
    unsigned long m8;
};
struct C_edd510_1 {
    char _0[0x1c];
    float m1c;
    float m20;
};
struct C_edd510_2 {
    signed char m0;
};
V4 C_edd510::f_edd510(C_edd510_2* x1) {
    C_edd510_1* x8_2 = (C_edd510_1*)((char*)m8 + ((long)x1->m0 << 3));
    return vSet(vOne(x8_2->m1c), 1, x8_2->m20);
}
}

namespace at_edd640 {
struct C_edd640;
struct C_edd640_1;
struct C_edd640_2;
struct C_edd640_3;
struct C_edd640 {
    unsigned long f_edd640();
    char _0[0x8];
    C_edd640_1* m8;
};
struct C_edd640_1 {
    char _0[0x8];
    Owner* m8;
    C_edd640_2* m10;
    unsigned char m18;
};
struct C_edd640_2 {
    C_edd640_3* m0;
};
struct C_edd640_3 {
    unsigned sub_0edd6d0(unsigned);
};
unsigned long C_edd640::f_edd640() {
    C_edd640_1* x8_1 = m8;
    Owner* x19_1 = x8_1->m8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    unsigned x20_1 = x8_1->m10->m0->sub_0edd6d0(x8_1->m18);
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)x20_1;
}
}

namespace at_eddb00 {
struct C_eddb00;
struct C_eddb00_1;
struct C_eddb00_2;
struct C_eddb00_3;
struct C_eddb00_4;
struct C_eddb00 {
    V4 f_eddb00(C_eddb00_4* x1);
    char _0[0x8];
    C_eddb00_1* m8;
};
struct C_eddb00_1 {
    char _0[0x10];
    C_eddb00_2* m10;
    unsigned char m18;
};
struct C_eddb00_2 {
    unsigned long m0;
};
struct C_eddb00_3 {
    char _0[0xf0];
    float mf0;
    float mf4;
};
struct C_eddb00_4 {
    unsigned char m0;
};
V4 C_eddb00::f_eddb00(C_eddb00_4* x1) {
    C_eddb00_1* x8_1 = m8;
    unsigned long x9_1 = x1->m0;
    C_eddb00_2* x10_1 = x8_1->m10;
    unsigned long x8_2 = x8_1->m18;
    unsigned long x8_4 = (unsigned long)((unsigned long)((char*)x9_1 + (unsigned long)((unsigned)x8_2 == 9 ? 8 : (unsigned)x8_2) * 20));
    unsigned long x9_2 = x10_1->m0;
    C_eddb00_3* x8_5 = (C_eddb00_3*)((char*)x9_2 + (x8_4 << 3));
    return vPut(vOne(x8_5->mf0), 1, x8_5->mf4);
}
}

namespace at_edded0 {
struct C_edded0;
struct C_edded0_1;
struct C_edded0_2;
struct C_edded0_3;
struct C_edded0_4;
struct C_edded0 {
    void f_edded0(C_edded0_2* x1, C_edded0_3* x2);
    char _0[0x8];
    C_edded0_4* m8;
};
struct C_edded0_1 {
    unsigned long m0;
};
struct C_edded0_2 {
    unsigned char m0;
};
struct C_edded0_3 {
    unsigned char m0;
};
struct C_edded0_4 {
    char _0[0x10];
    C_edded0_1* m10;
};
void C_edded0::f_edded0(C_edded0_2* x1, C_edded0_3* x2) {
    C_edded0_1* x8_2 = m8->m10;
    unsigned long x9_1 = x1->m0;
    unsigned long x8_3 = x8_2->m0;
    *(unsigned char*)((char*)(x8_3 + x9_1) + 1680) = x2->m0;
}
}

namespace at_ede050 {
struct C_ede050;
struct C_ede050_1;
struct C_ede050_2;
struct C_ede050_3;
struct C_ede050 {
    unsigned long f_ede050(C_ede050_2* x1);
    char _0[0x8];
    C_ede050_3* m8;
};
struct C_ede050_1 {
    unsigned long m0;
};
struct C_ede050_2 {
    unsigned char m0;
};
struct C_ede050_3 {
    char _0[0x10];
    C_ede050_1* m10;
};
unsigned long C_ede050::f_ede050(C_ede050_2* x1) {
    C_ede050_1* x8_2 = m8->m10;
    unsigned long x9_1 = x1->m0;
    return (unsigned long)((unsigned long)*(unsigned char*)((char*)((char*)x8_2->m0 + x9_1) + 1680));
}
}

namespace at_ede100 {
struct C_ede100;
struct C_ede100_1;
struct C_ede100_2;
struct C_ede100_3;
struct C_ede100_4;
struct C_ede100 {
    V4 f_ede100(C_ede100_3* x1);
    char _0[0x8];
    C_ede100_4* m8;
};
struct C_ede100_1 {
    unsigned long m0;
};
struct C_ede100_2 {
    float m0;
    float m4;
};
struct C_ede100_3 {
    unsigned char m0;
};
struct C_ede100_4 {
    char _0[0x10];
    C_ede100_1* m10;
};
V4 C_ede100::f_ede100(C_ede100_3* x1) {
    C_ede100_1* x8_2 = m8->m10;
    unsigned long x9_1 = x1->m0;
    unsigned long x8_3 = x8_2->m0;
    C_ede100_2* x8_4 = (C_ede100_2*)((char*)x8_3 + (x9_1 << 3));
    return vSet(vOne(x8_4->m0), 1, x8_4->m4);
}
}

namespace at_ede1e0 {
struct C_ede1e0_0;
struct C_ede1e0_1;
struct C_ede1e0_2;
struct C_ede1e0_3;
struct C_ede1e0_4;
struct C_ede1e0_0 {
    unsigned char m0;
    char _1[0x3];
};
struct C_ede1e0_1 {
    unsigned char m0;
    char _1[0x3];
};
struct C_ede1e0_2 {
    void* m0;
};
struct C_ede1e0_3 {
    C_ede1e0_4* m0;
};
struct C_ede1e0_4 {
    char _0[0x30];
    void* m30;
};
C_ede1e0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_ede1e0(C_ede1e0_3* x0, unsigned p1, unsigned p2) {
    unsigned char frc_; C_ede1e0_0& frc = *(C_ede1e0_0*)&frc_;
    unsigned char fr8_; C_ede1e0_1& fr8 = *(C_ede1e0_1*)&fr8_;
    frc.m0 = p1;
    fr8.m0 = p2;
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc, (unsigned long)&fr8);
        return;
    }
    C_ede1e0_2* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_ede680 {
struct C_ede680;
struct C_ede680_1;
struct C_ede680_2;
struct C_ede680_3;
struct C_ede680 {
    void f_ede680();
    char _0[0x78];
    void* m78;
    Owner* m80;
    C_ede680_3* m88;
    void* m90;
    Owner* m98;
    C_ede680_3* ma0;
    void* ma8;
    Owner* mb0;
    C_ede680_3* mb8;
    void* mc0;
    Owner* mc8;
    C_ede680_3* md0;
    void* md8;
    Owner* me0;
    C_ede680_3* me8;
};
struct C_ede680_1 {
    void* m0;
    Owner* m8;
    C_ede680_3* m10;
};
struct C_ede680_2 {
    void* m0;
    unsigned long m8;
};
struct C_ede680_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
void lib_placedv_11(void*, void*, void*) __asm__("placedv:11");
extern char data_16bc054;
extern char data_16bf944;
extern char data_16c2ee2;
extern char data_16ca1fd;
extern char data_16d6136;
void C_ede680::f_ede680() {
    C_ede680_1 fr18;
    C_ede680_2 fr8;
    fr8.m0 = &data_16c2ee2;
    fr8.m8 = 2;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_6 = fr18.m0;
    Owner* x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_1 = m80;
    m78 = x8_6;
    m80 = x9_2;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr18.m8;
    m88 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16bf944;
    fr8.m8 = 6;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_15 = fr18.m0;
    Owner* x9_6 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_3 = m98;
    m90 = x8_15;
    m98 = x9_6;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16ca1fd;
    fr8.m8 = 8;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_24 = fr18.m0;
    Owner* x9_10 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_5 = mb0;
    ma8 = x8_24;
    mb0 = x9_10;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16bc054;
    fr8.m8 = 2;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_33 = fr18.m0;
    Owner* x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_7 = mc8;
    mc0 = x8_33;
    mc8 = x9_14;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr8.m0 = &data_16d6136;
    fr8.m8 = 3;
    put<11, unsigned long>(&fr18, this, (unsigned long)&fr8);
    void* x8_42 = fr18.m0;
    Owner* x9_18 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    Owner* x20_9 = me0;
    md8 = x8_42;
    me0 = x9_18;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    me8->v4(0);
    (*(float (***)(void*, unsigned))md0)[4]((void*)md0, 1);
    md0->v24(1.0f);
}
}

namespace at_edea90 {
struct C_edea90;
struct C_edea90_1;
struct C_edea90_2;
struct C_edea90 {
    void f_edea90();
    char _0[0xd0];
    C_edea90_1* md0;
    char _d8[0x10];
    C_edea90_2* me8;
};
struct C_edea90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_edea90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_edea90::f_edea90() {
    md0->v4(0);
    me8->v4(1);
    me8->v24(1.0f);
}
}

}
// family 0x0ed0dc0 _ZN3per9at_ed0dc08C_ed0dc08f_ed0dc0Ev
// family 0x0ed0e00 _ZN3per9at_ed0e008f_ed0e00EPNS0_10C_ed0e00_1EPNS0_10C_ed0e00_2E
// family 0x0ed1150 _ZN3per9at_ed11508f_ed1150EPvPNS0_10C_ed1150_2E
// family 0x0ed9e10 _ZN3per9at_ed9e108C_ed9e108f_ed9e10Ev
// family 0x0ed9f70 _ZN3per9at_ed9f708C_ed9f708f_ed9f70Ev
// family 0x0ed9fa0 _ZN3per9at_ed9fa08C_ed9fa08f_ed9fa0Ev
// family 0x0eda050 _ZN3per9at_eda0508C_eda0508f_eda050Ev
// family 0x0eda100 _ZN3per9at_eda1008C_eda1008f_eda100Ev
// family 0x0edbf20 _ZN3per9at_edbf208C_edbf208f_edbf20Ev
// family 0x0edcf00 _ZN3per9at_edcf008C_edcf008f_edcf00EPNS0_10C_edcf00_1EPNS0_10C_edcf00_2E
// family 0x0edd310 _ZN3per9at_edd3108C_edd3108f_edd310EPNS0_10C_edd310_1E
// family 0x0edd510 _ZN3per9at_edd5108C_edd5108f_edd510EPNS0_10C_edd510_2E
// family 0x0edd640 _ZN3per9at_edd6408C_edd6408f_edd640Ev
// family 0x0eddb00 _ZN3per9at_eddb008C_eddb008f_eddb00EPNS0_10C_eddb00_4E
// family 0x0edded0 _ZN3per9at_edded08C_edded08f_edded0EPNS0_10C_edded0_2EPNS0_10C_edded0_3E
// family 0x0ede050 _ZN3per9at_ede0508C_ede0508f_ede050EPNS0_10C_ede050_2E
// family 0x0ede100 _ZN3per9at_ede1008C_ede1008f_ede100EPNS0_10C_ede100_3E
// family 0x0ede1e0 _ZN3per9at_ede1e08f_ede1e0EPNS0_10C_ede1e0_3Ejj
// family 0x0ede680 _ZN3per9at_ede6808C_ede6808f_ede680Ev
// family 0x0edea90 _ZN3per9at_edea908C_edea908f_edea90Ev
