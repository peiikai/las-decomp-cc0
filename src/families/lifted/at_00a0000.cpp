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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void* Allocate(unsigned long, unsigned long) noexcept; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { ~mutex(); };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
IMPORT void __libcpp_thread_yield();
}}

namespace per {
namespace at_a0810 {
struct C_a0810;
struct C_a0810_1;
struct C_a0810 {
    void f_a0810();
    char _0[0x8];
    C_a0810_1* m8;
};
struct C_a0810_1 {
    void sub_0099e70(unsigned, unsigned, float);
};
void C_a0810::f_a0810() {
    m8->sub_0099e70(1, 0, 0.0f);
}
}

namespace at_a6180 {
struct C_a6180;
struct C_a6180_1;
struct C_a6180_2;
struct C_a6180_3;
struct C_a6180_4;
struct C_a6180_5;
struct C_a6180_6;
struct C_a6180_23;
struct C_a6180_7;
struct C_a6180_24;
struct C_a6180_8;
struct C_a6180_9;
struct C_a6180_10;
struct C_a6180_11;
struct C_a6180_12;
struct C_a6180_13;
struct C_a6180_14;
struct C_a6180_15;
struct C_a6180_16;
struct C_a6180_17;
struct C_a6180_18;
struct C_a6180_19;
struct C_a6180_20;
struct C_a6180_21;
struct C_a6180_22;
struct C_a6180 {
    void f_a6180(C_a6180_9* x1);
    void* m0;
    unsigned long m8;
};
struct C_a6180_1 {
    void* m0;
};
struct C_a6180_2 {
    unsigned char m0;
};
struct C_a6180_3 {
    unsigned char m0;
};
struct C_a6180_4 {
    unsigned char m0;
};
struct C_a6180_5 {
    unsigned char m0;
};
struct C_a6180_6 {
    unsigned char m0;
};
struct C_a6180_23 {
};
struct C_a6180_7 {
    unsigned char m0;
    char _1[0x3f];
    unsigned long m40;
    char _48[0xa8];
    C_a6180_23 mf0;
    char _f1[0x3f];
    unsigned long m130;
};
struct C_a6180_24 {
};
struct C_a6180_8 {
    unsigned char m0;
    char _1[0x3f];
    unsigned long m40;
    char _48[0xa8];
    C_a6180_24 mf0;
    char _f1[0x3f];
    unsigned long m130;
};
struct C_a6180_9 {
    C_a6180_3* m0;
    unsigned long m8;
};
struct C_a6180_10 {
    char _0[0x9320];
    unsigned long m9320;
};
struct C_a6180_11 {
    void sub_00a8a80(void*, unsigned, void*, unsigned, float);
};
struct C_a6180_12 {
    void* m0;
};
struct C_a6180_13 {
    unsigned char m0;
};
struct C_a6180_14 {
    void* m0;
};
struct C_a6180_15 {
    unsigned char m0;
};
struct C_a6180_16 {
    void* m0;
};
struct C_a6180_17 {
    unsigned char m0;
};
struct C_a6180_18 {
    void* m0;
};
struct C_a6180_19 {
    unsigned char m0;
};
struct C_a6180_20 {
    unsigned long m0;
};
struct C_a6180_21 {
    unsigned long m0;
};
struct C_a6180_22 {
    unsigned long m0;
};
void sub_009f980(void*, void*, unsigned, float);
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_a6180_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern __attribute__((aligned(8))) C_a6180_10 data_1ca1d70;
extern C_a6180_11 data_1caa920;
extern C_a6180_4 data_1caa988;
extern __attribute__((aligned(8))) C_a6180_12 data_1caa9c8;
extern C_a6180_13 data_1caaa19;
extern C_a6180_5 data_1caaa80;
extern __attribute__((aligned(8))) C_a6180_14 data_1caaac0;
extern C_a6180_15 data_1caab11;
extern C_a6180_6 data_1caab78;
extern __attribute__((aligned(8))) C_a6180_16 data_1caabb8;
extern C_a6180_17 data_1caac09;
extern C_a6180_2 data_1caac70;
extern __attribute__((aligned(8))) C_a6180_18 data_1caacb0;
extern C_a6180_19 data_1caad01;
extern __attribute__((aligned(8))) C_a6180_7 data_1cab008;
extern __attribute__((aligned(8))) C_a6180_20 data_1cab048;
extern __attribute__((aligned(8))) C_a6180_8 data_1cab050;
extern __attribute__((aligned(8))) C_a6180_21 data_1cab138;
extern __attribute__((aligned(8))) C_a6180_22 data_1cab180;
void C_a6180::f_a6180(C_a6180_9* x1) {
    C_a6180_1* x0_10;
    C_a6180_1* x0_12;
    C_a6180_1* x0_14;
    C_a6180_1* x0_16;
    unsigned long x10_1;
    C_a6180_2* x10_3;
    unsigned x11_12;
    C_a6180_3* x11_3;
    C_a6180_3* x11_6;
    C_a6180_3* x11_9;
    C_a6180_4* x12_2;
    C_a6180_5* x12_4;
    C_a6180_6* x12_6;
    unsigned x12_7;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x13_3;
    unsigned x14_1;
    unsigned x14_2;
    unsigned x14_3;
    C_a6180_1* x20_2;
    C_a6180_7* x21_6;
    C_a6180_8* x21_8;
    unsigned long x2_1;
    unsigned long x2_2;
    unsigned long x2_3;
    unsigned long x2_4;
    C_a6180_3* x8_11;
    unsigned long x8_3;
    unsigned long x8_7;
    unsigned long x9_3;
    x2_1 = data_1cab048.m0;
    if (x2_1 >= 64) {
        x0_10 = lib___cxa_allocate_exception(16);
        x20_2 = x0_10;
        {
        auto c36_ = [&]() INLINE {
            lib___cxa_free_exception(x20_2);
        };
        Guard<decltype(c36_)> c36{c36_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_10, &data_16e564e);
        c36.on = false;
        }
        x20_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x20_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        data_1cab138.m0 = x2_1;
        if (x2_1 != 0) {
            __builtin_memcpy(&data_1cab008.mf0, &data_1cab008, x2_1);
            x8_3 = data_1cab008.m130;
        } else {
            x8_3 = 0;
        }
        *(unsigned char*)((char*)((char*)&data_1ca1d70 + x8_3) + 37768) = 0;
        x2_2 = data_1ca1d70.m9320;
        if (x2_2 >= 64) {
            x0_12 = lib___cxa_allocate_exception(16);
            x20_2 = x0_12;
            {
            auto c37_ = [&]() INLINE {
                lib___cxa_free_exception(x20_2);
            };
            Guard<decltype(c37_)> c37{c37_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_12, &data_16e564e);
            c37.on = false;
            }
            x20_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
            lib___cxa_throw(x20_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
        } else {
            data_1cab180.m0 = x2_2;
            if (x2_2 != 0) {
                __builtin_memcpy(&data_1cab050.mf0, &data_1cab050, x2_2);
                x8_7 = data_1cab050.m130;
            } else {
                x8_7 = 0;
            }
            *(unsigned char*)((char*)((char*)&data_1ca1d70 + x8_7) + 37840) = 0;
            x2_3 = m8;
            if (x2_3 >= 64) {
                x0_14 = lib___cxa_allocate_exception(16);
                x20_2 = x0_14;
                {
                auto c38_ = [&]() INLINE {
                    lib___cxa_free_exception(x20_2);
                };
                Guard<decltype(c38_)> c38{c38_, true};
                lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_14, &data_16e564e);
                c38.on = false;
                }
                x20_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
                lib___cxa_throw(x20_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
            } else {
                x21_6 = &data_1cab008;
                x21_6->m40 = x2_3;
                if (x2_3 != 0) {
                    __builtin_memcpy(x21_6, m0, x2_3);
                    x21_6 = (C_a6180_7*)((char*)x21_6 + x21_6->m40);
                }
                x21_6->m0 = 0;
                x2_4 = x1->m8;
                if (x2_4 >= 64) {
                    x0_16 = lib___cxa_allocate_exception(16);
                    x20_2 = x0_16;
                    {
                    auto c39_ = [&]() INLINE {
                        lib___cxa_free_exception(x20_2);
                    };
                    Guard<decltype(c39_)> c39{c39_, true};
                    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_16, &data_16e564e);
                    c39.on = false;
                    }
                    x20_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
                    lib___cxa_throw(x20_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
                } else {
                    x21_8 = &data_1cab050;
                    x21_8->m40 = x2_4;
                    if (x2_4 != 0) {
                        __builtin_memcpy(x21_8, x1->m0, x2_4);
                        x21_8 = (C_a6180_8*)((char*)x21_8 + x21_8->m40);
                    }
                    x21_8->m0 = 0;
                    x8_11 = x1->m0;
                    if (x8_11) {
                        x10_1 = x1->m8;
                        x9_3 = (unsigned long)((unsigned long)((char*)x8_11 + x10_1));
                        if ((unsigned long)data_1caa9c8.m0 == x10_1) {
                            x11_3 = x8_11;
                            x12_2 = &data_1caa988;
                            do {
                                if (x11_3 < (__typeof__(x11_3))x9_3) {
                                    x13_1 = x12_2->m0;
                                    x12_2 = x12_2 + 1;
                                    x14_1 = x11_3->m0;
                                    x11_3 = x11_3 + 1;
                                    if (x13_1 != x14_1) {
                                        break;
                                    }
                                    continue;
                                }
                                if (data_1caaa19.m0 == 2) {
                                    sub_009f980(&data_1ca1d70, this, 0, 1.0f);
                                    return;
                                }
                                break;
                            } while (1);
La62cc:;
                            if ((unsigned long)data_1caaac0.m0 == x10_1) {
                                x11_6 = x8_11;
                                x12_4 = &data_1caaa80;
                                do {
                                    if (x11_6 < (__typeof__(x11_6))x9_3) {
                                        x13_2 = x12_4->m0;
                                        x12_4 = x12_4 + 1;
                                        x14_2 = x11_6->m0;
                                        x11_6 = x11_6 + 1;
                                        if (x13_2 != x14_2) {
                                            break;
                                        }
                                        continue;
                                    }
                                    if (data_1caab11.m0 != 2) {
                                        break;
                                    }
                                    sub_009f980(&data_1ca1d70, this, 0, 1.0f);
                                    return;
                                } while (1);
La6300:;
                                if ((unsigned long)data_1caabb8.m0 == x10_1) {
                                    x11_9 = x8_11;
                                    x12_6 = &data_1caab78;
                                    do {
                                        if (x11_9 < (__typeof__(x11_9))x9_3) {
                                            x13_3 = x12_6->m0;
                                            x12_6 = x12_6 + 1;
                                            x14_3 = x11_9->m0;
                                            x11_9 = x11_9 + 1;
                                            if (x13_3 != x14_3) {
                                                break;
                                            }
                                            continue;
                                        }
                                        if (data_1caac09.m0 != 2) {
                                            break;
                                        }
                                        sub_009f980(&data_1ca1d70, this, 0, 1.0f);
                                        return;
                                    } while (1);
La6334:;
                                    if ((unsigned long)data_1caacb0.m0 == x10_1) {
                                        x10_3 = &data_1caac70;
                                        do {
                                            if (x8_11 >= (__typeof__(x8_11))x9_3) {
                                                break;
                                            }
                                            x11_12 = x10_3->m0;
                                            x10_3 = x10_3 + 1;
                                            x12_7 = x8_11->m0;
                                            x8_11 = x8_11 + 1;
                                            if (x11_12 != x12_7) {
                                                data_1caa920.sub_00a8a80(x1, 2, this, 0, 1.0f);
                                                return;
                                            }
                                            continue;
                                        } while (1);
                                        if (data_1caad01.m0 != 2) {
                                            data_1caa920.sub_00a8a80(x1, 2, this, 0, 1.0f);
                                            return;
                                        }
                                        sub_009f980(&data_1ca1d70, this, 0, 1.0f);
                                        return;
                                    }
                                    data_1caa920.sub_00a8a80(x1, 2, this, 0, 1.0f);
                                    return;
                                }
                                goto La6334;
                            }
                            goto La6300;
                        }
                        goto La62cc;
                    }
                    data_1caa920.sub_00a8a80(x1, 2, this, 0, 1.0f);
                }
            }
        }
    }
}
}

namespace at_a64d0 {
void sub_00ad630(unsigned, unsigned);
void f_a64d0(unsigned p0) {
    sub_00ad630(3, p0);
    sub_00ad630(4, p0);
    sub_00ad630(5, p0);
}
}

namespace at_a6510 {
struct C_a6510_0;
struct C_a6510_1;
struct C_a6510_2;
struct C_a6510_3;
struct C_a6510_4;
struct C_a6510_0 {
    unsigned sub_009ba40();
    void* m0;
    unsigned long m8;
};
struct C_a6510_1 {
    C_a6510_2* m0;
};
struct C_a6510_2 {
    char _0[0x8];
    C_a6510_3* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0x94];
    unsigned char mf0;
};
struct C_a6510_3 {
    float sub_10e98c0(unsigned);
};
struct C_a6510_4 {
    C_a6510_1* m0;
    C_a6510_1* m8;
};
unsigned long lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16d8e72;
extern C_a6510_4 data_1ca7ff0;
extern char data_1cab0b0;
void f_a6510() {
    float s0_1;
    C_a6510_0 fr0;
    fr0.m0 = &data_1cab0b0;
    fr0.m8 = __builtin_strlen((char*)&data_1cab0b0);
    if (!(fr0.sub_009ba40() >> 0 & 1)) {
        fr0.m0 = &data_16d8e72;
        fr0.m8 = 23;
        if (!(fr0.sub_009ba40() >> 0 & 1)) {
            C_a6510_1* x20_1 = data_1ca7ff0.m0;
            C_a6510_1* x19_1 = data_1ca7ff0.m8;
            if (x20_1 != x19_1) {
                C_a6510_2* x8_6 = x20_1->m0;
                if (x8_6->m8 && x8_6->mf0 == 1) {
                    x8_6->m58 = 90;
                    C_a6510_2* x8_7 = x20_1->m0;
                    C_a6510_3* x0_8 = x8_7->m8;
                    if (x0_8) {
                        s0_1 = x0_8->sub_10e98c0(x8_7->m58);
                    }
                }
                C_a6510_1* x20_2 = x20_1 + 1;
                if (x20_2 != x19_1) {
                    do {
                        C_a6510_2* x8_8 = x20_2->m0;
                        if (x8_8->m8 && x8_8->mf0 == 1) {
                            x8_8->m58 = 90;
                            C_a6510_2* x8_9 = x20_2->m0;
                            C_a6510_3* x0_9 = x8_9->m8;
                            if (x0_9) {
                                s0_1 = x0_9->sub_10e98c0(x8_9->m58);
                            }
                        }
                        x20_2 = x20_2 + 1;
                    } while (x19_1 != x20_2);
                }
            }
        }
    }
}
}

namespace at_a6b60 {
struct C_a6b60_0;
struct C_a6b60_1;
struct C_a6b60_0 {
    void sub_00998e0(void*);
};
struct C_a6b60_1 {
    C_a6b60_0* sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
extern C_a6b60_1 data_1ca1d70;
void f_a6b60(void* x0, void* x1) {
    C_a6b60_0* x0_3 = data_1ca1d70.sub_009fd60(x0, 0, 0, 0, 0.0f);
    if (x0_3) {
        x0_3->sub_00998e0(x1);
        return;
    }
}
}

namespace at_a7040 {
struct C_a7040_0;
struct C_a7040_1;
struct C_a7040_0 {
    void* m0;
    unsigned long m8;
};
struct C_a7040_1 {
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
void sub_009b550(unsigned);
float sub_00ad510(unsigned);
extern char data_16c041c;
extern C_a7040_1 data_1ca1d70;
void f_a7040() {
    C_a7040_0 fr0;
    sub_009b550(8);
    sub_00ad510(8);
    fr0.m0 = &data_16c041c;
    fr0.m8 = 12;
    data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
}
}

namespace at_a7760 {
struct C_a7760_6;
struct C_a7760_2;
struct C_a7760_5;
struct C_a7760_4;
struct C_a7760_3;
struct C_a7760_7;
struct C_a7760;
struct C_a7760_1;
struct C_a7760_6 {
    void sub_0007b80();
};
struct C_a7760_2 {
    void sub_0fa2b40();
    void sub_10e5180();
};
struct C_a7760_5 {
    void sub_0fa2b40();
    void sub_10e5180();
};
struct C_a7760_4 {
    void sub_0fa2b40();
    void sub_10e5180();
};
struct C_a7760_3 {
    void sub_0fa2b40();
    void sub_10e5180();
};
struct C_a7760_7 {
};
struct C_a7760 {
    void sub_00a7830();
    void f_a7760();
    char _0[0x8];
    C_a7760_2 m8;
    char _9[0xf7];
    C_a7760_3 m100;
    char _101[0xf7];
    C_a7760_4 m1f8;
    char _1f9[0xf7];
    C_a7760_5 m2f0;
    char _2f1[0xf7];
    void* m3e8;
    void* m3f0;
    char _3f8[0x8];
    C_a7760_6 m400;
    char _401[0x77];
    std::__1::mutex m478;
    char _479[0x27];
    void* m4a0;
    char _4a8[0x8];
    C_a7760_7 m4b0;
    char _4b1[0x1f];
    C_a7760_1* m4d0;
};
struct C_a7760_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
void C_a7760::f_a7760() {
    sub_00a7830();
    C_a7760_1* x0_1p = m4d0;
    m4a0 = &data_1b52ef0;
    if ((void*)&m4b0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m478.~mutex();
    m400.sub_0007b80();
    void* x0_4 = m3e8;
    if (x0_4) {
        m3f0 = x0_4;
        ::operator delete(x0_4);
    }
    C_a7760_2* x20_1 = &m8;
    m2f0.sub_0fa2b40();
    m2f0.sub_10e5180();
    m1f8.sub_0fa2b40();
    m1f8.sub_10e5180();
    m100.sub_0fa2b40();
    m100.sub_10e5180();
    x20_1->sub_0fa2b40();
    x20_1->sub_10e5180();
}
}

namespace at_a7830 {
struct C_a7830_1;
struct C_a7830_2;
struct C_a7830_3;
struct C_a7830_4;
struct C_a7830;
struct C_a7830_1 {
    void sub_0fa2b40() noexcept;
};
struct C_a7830_2 {
    void sub_0fa2b40() noexcept;
};
struct C_a7830_3 {
    void sub_0fa2b40() noexcept;
};
struct C_a7830_4 {
    void sub_0fa2b40() noexcept;
};
struct C_a7830 {
    void f_a7830() noexcept;
    char _0[0x8];
    C_a7830_1 m8;
    char _9[0xf7];
    C_a7830_2 m100;
    char _101[0xf7];
    C_a7830_3 m1f8;
    char _1f9[0xf7];
    C_a7830_4 m2f0;
    char _2f1[0xf7];
    void* m3e8;
    void* m3f0;
    char _3f8[0xa0];
    unsigned char m498;
    unsigned char m499;
};
void C_a7830::f_a7830() noexcept {
    if (m498 != 0) {
        do {
            if (m499 != 0) {
                std::__1::__libcpp_thread_yield();
                continue;
            }
            break;
        } while (1);
        m8.sub_0fa2b40();
        m100.sub_0fa2b40();
        m1f8.sub_0fa2b40();
        m2f0.sub_0fa2b40();
        m3f0 = m3e8;
        m498 = 0;
    }
}
}

namespace at_a78a0 {
struct C_a78a0_0;
struct C_a78a0_1;
struct C_a78a0_2;
struct C_a78a0_3;
struct C_a78a0_4;
struct C_a78a0_5;
struct C_a78a0_6;
struct C_a78a0_7;
struct C_a78a0_8;
struct C_a78a0_0 {
    char _0[0x3e0];
    unsigned short m3e0;
    unsigned char m3e2;
    char _3e3[0x5];
    void* m3e8;
    void* m3f0;
    char _3f8[0xa0];
    unsigned char m498;
    char _499[0x47];
    C_a78a0_0* m4e0;
    Method m4e8;
    void* m4f8;
    void* m500;
    Method m508;
    Method m518;
    Method m528;
    Method m538;
    char _548[0x8];
    unsigned char m550;
    char _551[0x7];
    void* m558;
    void* m560;
};
struct C_a78a0_1 {
    void sub_10e52b0(void*, unsigned long);
    char _0[0x50];
    void* m50;
    unsigned char m58;
};
struct C_a78a0_2 {
    unsigned char m0;
};
struct C_a78a0_3 {
    unsigned short m0;
    unsigned char m2;
    char _3[0x5d];
    unsigned char m60;
};
struct C_a78a0_4 {
    void sub_10e52b0(void*, unsigned);
    char _0[0x50];
    void* m50;
    unsigned char m58;
};
struct C_a78a0_5 {
    unsigned short m0;
    unsigned char m2;
    char _3[0x5d];
    unsigned char m60;
};
struct C_a78a0_6 {
    void sub_10e52b0(void*, unsigned);
    char _0[0x50];
    void* m50;
    unsigned char m58;
};
struct C_a78a0_7 {
    unsigned short m0;
    unsigned char m2;
    char _3[0x5d];
    unsigned char m60;
};
struct C_a78a0_8 {
    void sub_10e52b0(void*, unsigned);
    char _0[0x50];
    void* m50;
    unsigned char m58;
};
void sub_00a7a80();
struct At { void sub_00a7e40(); };
extern char data_16d7904;
extern char data_16de401;
extern __attribute__((aligned(8))) C_a78a0_0 data_1caa920;
extern __attribute__((aligned(8))) C_a78a0_1 data_1caa928;
extern C_a78a0_2 data_1caa980;
extern C_a78a0_3 data_1caaa18;
extern __attribute__((aligned(8))) C_a78a0_4 data_1caaa20;
extern C_a78a0_5 data_1caab10;
extern __attribute__((aligned(8))) C_a78a0_6 data_1caab18;
extern C_a78a0_7 data_1caac08;
extern __attribute__((aligned(8))) C_a78a0_8 data_1caac10;
extern nn::mem::StandardAllocator data_1cc3d00;
void f_a78a0() {
    if (data_1caa980.m0 == 0) {
        void* x0_3 = data_1cc3d00.Allocate(167772160, 4);
        data_1caa928.m50 = x0_3;
        data_1caa928.sub_10e52b0(x0_3, 167772160);
        data_1caa928.m58 = 1;
    }
    data_1caaa18.m0 = 0;
    data_1caaa18.m2 = 0;
    if (data_1caaa18.m60 == 0) {
        void* x0_7 = data_1cc3d00.Allocate(12582912, 4);
        data_1caaa20.m50 = x0_7;
        data_1caaa20.sub_10e52b0(x0_7, 12582912);
        data_1caaa20.m58 = 1;
    }
    data_1caab10.m0 = 2;
    data_1caab10.m2 = 0;
    if (data_1caab10.m60 == 0) {
        void* x0_11 = data_1cc3d00.Allocate(12582912, 4);
        data_1caab18.m50 = x0_11;
        data_1caab18.sub_10e52b0(x0_11, 12582912);
        data_1caab18.m58 = 1;
    }
    data_1caac08.m0 = 2;
    data_1caac08.m2 = 0;
    if (data_1caac08.m60 == 0) {
        void* x0_15 = data_1cc3d00.Allocate(12582912, 4);
        data_1caac10.m50 = x0_15;
        data_1caac10.sub_10e52b0(x0_15, 12582912);
        data_1caac10.m58 = 1;
    }
    data_1caa920.m3e0 = 2;
    data_1caa920.m4f8 = (void*)sub_00a7a80;
    data_1caa920.m3f0 = data_1caa920.m3e8;
    data_1caa920.m3e2 = 0;
    data_1caa920.m4e0 = &data_1caa920;
    data_1caa920.m500 = nullptr;
    data_1caa920.m4e8 = (Method)nullptr;
    data_1caa920.m508 = (Method)nullptr;
    data_1caa920.m558 = &data_16d7904;
    data_1caa920.m518 = (Method)nullptr;
    data_1caa920.m528 = (Method)&At::sub_00a7e40;
    data_1caa920.m550 = 0;
    data_1caa920.m538 = (Method)nullptr;
    data_1caa920.m560 = &data_16de401;
    data_1caa920.m498 = 1;
}
}

namespace at_a89e0 {
struct C_a89e0_2;
struct C_a89e0;
struct C_a89e0_3;
struct C_a89e0_1;
struct C_a89e0_2 {
};
struct C_a89e0 {
    void f_a89e0(C_a89e0_1* x1);
    char _0[0x8];
    void* m8;
    C_a89e0_2 m10;
};
struct C_a89e0_3 {
    void sub_00a8420(void*);
};
struct C_a89e0_1 {
    void* m0;
    void* m8;
    C_a89e0_3 m10;
};
extern char data_1b58ef0;
void C_a89e0::f_a89e0(C_a89e0_1* x1) {
    x1->m0 = &data_1b58ef0;
    x1->m8 = m8;
    x1->m10.sub_00a8420(&m10);
}
}

namespace at_a8a30 {
struct C_a8a30_3;
struct C_a8a30;
struct C_a8a30_1;
struct C_a8a30_2;
struct C_a8a30_3 {
};
struct C_a8a30 {
    void f_a8a30();
    char _0[0x8];
    C_a8a30_2* m8;
    char _10[0x48];
    C_a8a30_3 m58;
    char _59[0x4b];
    unsigned char ma4;
};
struct C_a8a30_1 {
    void* m0;
    void* m8;
};
struct C_a8a30_2 {
    void sub_00a8580(void*, unsigned);
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
void C_a8a30::f_a8a30() {
    C_a8a30_1 fr0;
    C_a8a30_2* x20_1 = m8;
    fr0.m0 = &m58;
    fr0.m8 = (void*)(__builtin_strlen((char*)&m58));
    x20_1->sub_00a8580(&fr0, ma4);
}
}

namespace at_a91b0 {
struct C_a91b0_1;
struct C_a91b0_2;
struct C_a91b0_0;
struct C_a91b0_1 {
    void sub_10e5510(unsigned);
};
struct C_a91b0_2 {
    void sub_10e5510(unsigned);
};
struct C_a91b0_0 {
    void sub_10e5510(unsigned);
    char _0[0x60];
    unsigned char m60;
    char _61[0x3f];
    void* ma0;
    char _a8[0x50];
    C_a91b0_1 mf8;
    char _f9[0x5f];
    unsigned char m158;
    char _159[0x3f];
    void* m198;
    char _1a0[0x50];
    C_a91b0_2 m1f0;
    char _1f1[0x5f];
    unsigned char m250;
    char _251[0x3f];
    void* m290;
};
extern C_a91b0_0 data_1caaa20;
void f_a91b0() {
    data_1caaa20.sub_10e5510(0);
    data_1caaa20.ma0 = nullptr;
    data_1caaa20.m60 = 0;
    *(unsigned short*)((char*)&data_1caaa20 + 241) = 0;
    data_1caaa20.mf8.sub_10e5510(0);
    data_1caaa20.m198 = nullptr;
    data_1caaa20.m158 = 0;
    *(unsigned short*)((char*)&data_1caaa20 + 489) = 0;
    data_1caaa20.m1f0.sub_10e5510(0);
    data_1caaa20.m290 = nullptr;
    data_1caaa20.m250 = 0;
    *(unsigned short*)((char*)&data_1caaa20 + 737) = 0;
}
}

namespace at_a9220 {
struct C_a9220_0;
struct C_a9220_1;
struct C_a9220_0 {
    char _0[0x94];
    unsigned char m94;
    char _95[0x9];
    unsigned char m9e;
    char _9f[0x1];
};
struct C_a9220_1 {
    char _0[0x94];
    unsigned char m94;
    char _95[0x9];
    unsigned char m9e;
    char _9f[0x1];
    C_a9220_0 ma0;
};
void f_a9220(C_a9220_1* x0, C_a9220_0* x1) {
    if ((void*)x0 != (void*)x1) {
        if (x0->m94 != 0) {
            x0->m9e = 1;
        }
        C_a9220_0* x8_3 = &x0->ma0;
        if ((void*)x8_3 != (void*)x1) {
            do {
                if (x8_3->m94 != 0) {
                    x8_3->m9e = 1;
                }
                x8_3 = x8_3 + 1;
            } while ((void*)x1 != (void*)x8_3);
        }
    }
}
}

namespace at_a95a0 {
struct C_a95a0;
struct C_a95a0_1;
struct C_a95a0 {
    void f_a95a0();
    void* m0;
    char _8[0x18];
    C_a95a0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_a95a0_1 {
    void sub_00a94a0();
};
extern char data_1b59008;
void C_a95a0::f_a95a0() {
    m0 = &data_1b59008;
    m38.~recursive_mutex();
    m20->sub_00a94a0();
    ::operator delete(this);
}
}

namespace at_aa0b0 {
struct C_aa0b0_1;
struct C_aa0b0;
struct C_aa0b0_1 {
    void sub_0fa2460();
};
struct C_aa0b0 {
    void f_aa0b0();
    char _0[0x150];
    C_aa0b0_1 m150;
    char _151[0x11f];
    unsigned char m270;
};
void C_aa0b0::f_aa0b0() {
    if (m270 == 0) {
        m150.sub_0fa2460();
        m270 = 1;
    }
}
}

namespace at_aa0f0 {
struct C_aa0f0_1;
struct C_aa0f0;
struct C_aa0f0_1 {
    void sub_10e0780();
    void sub_10e20c0(unsigned);
    unsigned sub_10e2180(unsigned);
};
struct C_aa0f0 {
    void f_aa0f0();
    char _0[0x150];
    C_aa0f0_1 m150;
    char _151[0x11f];
    unsigned char m270;
};
void C_aa0f0::f_aa0f0() {
    if (m270 != 0) {
        if (m150.sub_10e2180(0) != 0) {
            m150.sub_10e20c0(0);
        }
        m150.sub_10e0780();
        m270 = 0;
    }
}
}

namespace at_aa900 {
struct C_aa900;
struct C_aa900_1;
struct C_aa900_2;
struct C_aa900_3;
struct C_aa900_4;
struct C_aa900_7;
struct C_aa900_5;
struct C_aa900_6;
struct C_aa900 {
    C_aa900_3 f_aa900();
    char _0[0x8];
    C_aa900_5* m8;
};
struct C_aa900_1 {
    char _0[0x80];
    C_aa900_6* m80;
};
struct C_aa900_2 {
    Wide m0;
};
struct C_aa900_3 {
    C_aa900_3() {}
    C_aa900_3(const C_aa900_3&);
    void* m0;
};
struct C_aa900_4 {
    Wide m0;
};
struct C_aa900_7 {
    void sub_10e0dd0(void*);
};
struct C_aa900_5 {
    char _0[0x40];
    unsigned m40;
    char _44[0x4];
    C_aa900_1* m48;
    Owner* m50;
    char _58[0xf8];
    C_aa900_7 m150;
};
struct C_aa900_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_aa900_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_aa900_2 data_1cc6e10;
C_aa900_3 C_aa900::f_aa900() {
    Owner* x0_2;
    C_aa900_1* x8_3;
    C_aa900_2* x8_5;
    C_aa900_3 result;
    C_aa900_4 fr0;
    C_aa900_5* x22_1 = m8;
    if ((x22_1->m40 & 1073742359) == 535) {
        Owner* x0_1 = x22_1->m50;
        if (x0_1) {
            x0_2 = x0_1->lock();
        } else {
            x0_2 = nullptr;
        }
        if (!x0_2) {
            x8_3 = nullptr;
        } else {
            x8_3 = x22_1->m48;
        }
        if (x8_3) {
            C_aa900_6* x21_1 = x8_3->m80;
            if (x21_1) {
                if (x21_1->me0 != 0) {
                    [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
                }
                x8_5 = &x21_1->mb0;
            } else {
                x8_5 = &data_1cc6e10;
            }
            put16(fr0.m0, x8_5->m0);
            x22_1->m150.sub_10e0dd0(&fr0);
        }
        if (x0_2) {
            x0_2->__release_shared();
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_ab190 {
struct C_ab190;
struct C_ab190_1;
struct C_ab190_2;
struct C_ab190_3;
struct C_ab190_4;
struct C_ab190_5;
struct C_ab190 {
    void f_ab190();
    char _0[0x8];
    C_ab190_2* m8;
};
struct C_ab190_1 {
    void sub_10ea990(unsigned, float);
};
struct C_ab190_2 {
    char _0[0x8];
    C_ab190_1* m8;
    char _10[0x138];
    float m148;
    char _14c[0x4];
    float m150;
};
struct C_ab190_3 {
    void sub_009d3b0();
};
struct C_ab190_4 {
    unsigned char m0;
};
struct C_ab190_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_1b50000;
extern C_ab190_3 data_1ca1d70;
extern C_ab190_4 data_1cab189;
extern C_ab190_5 data_1cab240;
void C_ab190::f_ab190() {
    C_ab190_1* x0_1;
    C_ab190_2* x19_1;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = m8;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    if (data_1cab189.m0 == 0) {
        x0_1 = x19_1->m8;
        if (x0_1) {
            x0_1->sub_10ea990(0, x19_1->m148 * x19_1->m150);
            return;
        }
        return;
    }
}
}

namespace at_ab450 {
struct C_ab450;
struct C_ab450_2;
struct C_ab450_1;
struct C_ab450 {
    void f_ab450();
    char _0[0x8];
    C_ab450_1* m8;
};
struct C_ab450_2 {
    void sub_00ab460();
};
struct C_ab450_1 {
    char _0[0xd0];
    C_ab450_2 md0;
};
void C_ab450::f_ab450() {
    m8->md0.sub_00ab460();
}
}

namespace at_ab460 {
struct C_ab460;
struct C_ab460_1;
struct C_ab460 {
    void f_ab460();
    char _0[0x20];
    C_ab460_1* m20;
    char _28[0x8];
    unsigned m30;
    float m34;
    float m38;
    float m3c;
    float m40;
};
struct C_ab460_1 {
    void sub_00ab4c0(float);
};
void C_ab460::f_ab460() {
    float s0_1;
    float s0_2;
    float s1_1;
    float t2;
    float t4;
    C_ab460_1* x0_1;
    unsigned x8_1;
    unsigned x8_2;
    s1_1 = m38;
    s0_1 = m34;
    x8_1 = m30;
    if (x8_1 == 0) {
        goto Lab494;
    }
n1:;
    s0_2 = s0_1 - s1_1;
    t2 = m40;
    m34 = s0_2;
    if (!(s0_2 < t2)) {
        goto Lab488;
    }
n2:;
    x8_2 = x8_1 ^ 1;
Lab484:;
    m30 = x8_2;
Lab488:;
    x0_1 = m20;
    if (!x0_1) {
        goto Lab4b0;
    }
n3:;
    x0_1->sub_00ab4c0(s0_2);
    return;
Lab494:;
    s0_2 = s1_1 + s0_1;
    t4 = m3c;
    m34 = s0_2;
    if (!(s0_2 > t4)) {
        goto Lab488;
    }
n4:;
    x8_2 = 1;
    goto Lab484;
Lab4b0:;
}
}

namespace at_ab5a0 {
struct C_ab5a0;
struct C_ab5a0_1;
struct C_ab5a0_2;
struct C_ab5a0_3;
struct C_ab5a0 {
    void f_ab5a0(C_ab5a0_2* x1);
    char _0[0x8];
    C_ab5a0_3* m8;
};
struct C_ab5a0_1 {
    void sub_10ea9f0(float);
};
struct C_ab5a0_2 {
    float m0;
};
struct C_ab5a0_3 {
    char _0[0x8];
    C_ab5a0_1* m8;
};
void C_ab5a0::f_ab5a0(C_ab5a0_2* x1) {
    C_ab5a0_1* x0_1 = m8->m8;
    if (x0_1) {
        x0_1->sub_10ea9f0(x1->m0);
        return;
    }
}
}

namespace at_ac620 {
struct C_ac620_7;
struct C_ac620_6;
struct C_ac620_5;
struct C_ac620;
struct C_ac620_1;
struct C_ac620_2;
struct C_ac620_3;
struct C_ac620_4;
struct C_ac620_7 {
};
struct C_ac620_6 {
};
struct C_ac620_5 {
};
struct C_ac620 {
    void sub_0fa21c0();
    void f_ac620();
    void* m0;
    char _8[0x60];
    C_ac620_4* m68;
    C_ac620_5 m70;
    char _71[0x1f];
    C_ac620_3* m90;
    char _98[0x8];
    C_ac620_6 ma0;
    char _a1[0x1f];
    C_ac620_2* mc0;
    char _c8[0x8];
    C_ac620_7 md0;
    char _d1[0x1f];
    C_ac620_1* mf0;
};
struct C_ac620_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ac620_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ac620_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ac620_4 {
    virtual void v0();
    virtual void v1();
};
extern char data_1b59260;
void C_ac620::f_ac620() {
    m0 = &data_1b59260;
    void* x8_3 = &md0;
    C_ac620_1* x0_1p = mf0;
    if ((void*)x8_3 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    C_ac620_2* x0_2p = mc0;
    if ((void*)&ma0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    C_ac620_3* x0_3p = m90;
    if ((void*)&m70 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    C_ac620_4* x0_4 = m68;
    m68 = nullptr;
    if (x0_4) {
        x0_4->v1();
    }
    sub_0fa21c0();
}
}

namespace at_ac720 {
struct C_ac720_1;
struct C_ac720_64;
struct C_ac720_63;
struct C_ac720_62;
struct C_ac720_61;
struct C_ac720_60;
struct C_ac720_59;
struct C_ac720_58;
struct C_ac720_57;
struct C_ac720_56;
struct C_ac720_55;
struct C_ac720_54;
struct C_ac720_53;
struct C_ac720_52;
struct C_ac720_51;
struct C_ac720_50;
struct C_ac720_49;
struct C_ac720_48;
struct C_ac720_47;
struct C_ac720_46;
struct C_ac720_45;
struct C_ac720_44;
struct C_ac720_43;
struct C_ac720_42;
struct C_ac720_41;
struct C_ac720_40;
struct C_ac720_39;
struct C_ac720_38;
struct C_ac720_37;
struct C_ac720_36;
struct C_ac720_35;
struct C_ac720_34;
struct C_ac720_33;
struct C_ac720_32;
struct C_ac720_31;
struct C_ac720_30;
struct C_ac720_29;
struct C_ac720_28;
struct C_ac720_27;
struct C_ac720_26;
struct C_ac720_25;
struct C_ac720_24;
struct C_ac720_23;
struct C_ac720_22;
struct C_ac720_21;
struct C_ac720_20;
struct C_ac720_19;
struct C_ac720_18;
struct C_ac720_17;
struct C_ac720_16;
struct C_ac720_15;
struct C_ac720_14;
struct C_ac720_13;
struct C_ac720_12;
struct C_ac720_11;
struct C_ac720_10;
struct C_ac720_9;
struct C_ac720_8;
struct C_ac720_7;
struct C_ac720_6;
struct C_ac720_5;
struct C_ac720_4;
struct C_ac720_3;
struct C_ac720_2;
struct C_ac720;
struct C_ac720_1 {
    void sub_00ac620();
};
struct C_ac720_64 {
    void sub_00ac620();
};
struct C_ac720_63 {
    void sub_00ac620();
};
struct C_ac720_62 {
    void sub_00ac620();
};
struct C_ac720_61 {
    void sub_00ac620();
};
struct C_ac720_60 {
    void sub_00ac620();
};
struct C_ac720_59 {
    void sub_00ac620();
};
struct C_ac720_58 {
    void sub_00ac620();
};
struct C_ac720_57 {
    void sub_00ac620();
};
struct C_ac720_56 {
    void sub_00ac620();
};
struct C_ac720_55 {
    void sub_00ac620();
};
struct C_ac720_54 {
    void sub_00ac620();
};
struct C_ac720_53 {
    void sub_00ac620();
};
struct C_ac720_52 {
    void sub_00ac620();
};
struct C_ac720_51 {
    void sub_00ac620();
};
struct C_ac720_50 {
    void sub_00ac620();
};
struct C_ac720_49 {
    void sub_00ac620();
};
struct C_ac720_48 {
    void sub_00ac620();
};
struct C_ac720_47 {
    void sub_00ac620();
};
struct C_ac720_46 {
    void sub_00ac620();
};
struct C_ac720_45 {
    void sub_00ac620();
};
struct C_ac720_44 {
    void sub_00ac620();
};
struct C_ac720_43 {
    void sub_00ac620();
};
struct C_ac720_42 {
    void sub_00ac620();
};
struct C_ac720_41 {
    void sub_00ac620();
};
struct C_ac720_40 {
    void sub_00ac620();
};
struct C_ac720_39 {
    void sub_00ac620();
};
struct C_ac720_38 {
    void sub_00ac620();
};
struct C_ac720_37 {
    void sub_00ac620();
};
struct C_ac720_36 {
    void sub_00ac620();
};
struct C_ac720_35 {
    void sub_00ac620();
};
struct C_ac720_34 {
    void sub_00ac620();
};
struct C_ac720_33 {
    void sub_00ac620();
};
struct C_ac720_32 {
    void sub_00ac620();
};
struct C_ac720_31 {
    void sub_00ac620();
};
struct C_ac720_30 {
    void sub_00ac620();
};
struct C_ac720_29 {
    void sub_00ac620();
};
struct C_ac720_28 {
    void sub_00ac620();
};
struct C_ac720_27 {
    void sub_00ac620();
};
struct C_ac720_26 {
    void sub_00ac620();
};
struct C_ac720_25 {
    void sub_00ac620();
};
struct C_ac720_24 {
    void sub_00ac620();
};
struct C_ac720_23 {
    void sub_00ac620();
};
struct C_ac720_22 {
    void sub_00ac620();
};
struct C_ac720_21 {
    void sub_00ac620();
};
struct C_ac720_20 {
    void sub_00ac620();
};
struct C_ac720_19 {
    void sub_00ac620();
};
struct C_ac720_18 {
    void sub_00ac620();
};
struct C_ac720_17 {
    void sub_00ac620();
};
struct C_ac720_16 {
    void sub_00ac620();
};
struct C_ac720_15 {
    void sub_00ac620();
};
struct C_ac720_14 {
    void sub_00ac620();
};
struct C_ac720_13 {
    void sub_00ac620();
};
struct C_ac720_12 {
    void sub_00ac620();
};
struct C_ac720_11 {
    void sub_00ac620();
};
struct C_ac720_10 {
    void sub_00ac620();
};
struct C_ac720_9 {
    void sub_00ac620();
};
struct C_ac720_8 {
    void sub_00ac620();
};
struct C_ac720_7 {
    void sub_00ac620();
};
struct C_ac720_6 {
    void sub_00ac620();
};
struct C_ac720_5 {
    void sub_00ac620();
};
struct C_ac720_4 {
    void sub_00ac620();
};
struct C_ac720_3 {
    void sub_00ac620();
};
struct C_ac720_2 {
    void sub_00ac620();
};
struct C_ac720 {
    void sub_00aca40();
    void f_ac720();
    char _0[0x10];
    C_ac720_1 m10;
    char _11[0x15f];
    C_ac720_2 m170;
    char _171[0x15f];
    C_ac720_3 m2d0;
    char _2d1[0x15f];
    C_ac720_4 m430;
    char _431[0x15f];
    C_ac720_5 m590;
    char _591[0x15f];
    C_ac720_6 m6f0;
    char _6f1[0x15f];
    C_ac720_7 m850;
    char _851[0x15f];
    C_ac720_8 m9b0;
    char _9b1[0x15f];
    C_ac720_9 mb10;
    char _b11[0x15f];
    C_ac720_10 mc70;
    char _c71[0x15f];
    C_ac720_11 mdd0;
    char _dd1[0x15f];
    C_ac720_12 mf30;
    char _f31[0x15f];
    C_ac720_13 m1090;
    char _1091[0x15f];
    C_ac720_14 m11f0;
    char _11f1[0x15f];
    C_ac720_15 m1350;
    char _1351[0x15f];
    C_ac720_16 m14b0;
    char _14b1[0x15f];
    C_ac720_17 m1610;
    char _1611[0x15f];
    C_ac720_18 m1770;
    char _1771[0x15f];
    C_ac720_19 m18d0;
    char _18d1[0x15f];
    C_ac720_20 m1a30;
    char _1a31[0x15f];
    C_ac720_21 m1b90;
    char _1b91[0x15f];
    C_ac720_22 m1cf0;
    char _1cf1[0x15f];
    C_ac720_23 m1e50;
    char _1e51[0x15f];
    C_ac720_24 m1fb0;
    char _1fb1[0x15f];
    C_ac720_25 m2110;
    char _2111[0x15f];
    C_ac720_26 m2270;
    char _2271[0x15f];
    C_ac720_27 m23d0;
    char _23d1[0x15f];
    C_ac720_28 m2530;
    char _2531[0x15f];
    C_ac720_29 m2690;
    char _2691[0x15f];
    C_ac720_30 m27f0;
    char _27f1[0x15f];
    C_ac720_31 m2950;
    char _2951[0x15f];
    C_ac720_32 m2ab0;
    char _2ab1[0x15f];
    C_ac720_33 m2c10;
    char _2c11[0x15f];
    C_ac720_34 m2d70;
    char _2d71[0x15f];
    C_ac720_35 m2ed0;
    char _2ed1[0x15f];
    C_ac720_36 m3030;
    char _3031[0x15f];
    C_ac720_37 m3190;
    char _3191[0x15f];
    C_ac720_38 m32f0;
    char _32f1[0x15f];
    C_ac720_39 m3450;
    char _3451[0x15f];
    C_ac720_40 m35b0;
    char _35b1[0x15f];
    C_ac720_41 m3710;
    char _3711[0x15f];
    C_ac720_42 m3870;
    char _3871[0x15f];
    C_ac720_43 m39d0;
    char _39d1[0x15f];
    C_ac720_44 m3b30;
    char _3b31[0x15f];
    C_ac720_45 m3c90;
    char _3c91[0x15f];
    C_ac720_46 m3df0;
    char _3df1[0x15f];
    C_ac720_47 m3f50;
    char _3f51[0x15f];
    C_ac720_48 m40b0;
    char _40b1[0x15f];
    C_ac720_49 m4210;
    char _4211[0x15f];
    C_ac720_50 m4370;
    char _4371[0x15f];
    C_ac720_51 m44d0;
    char _44d1[0x15f];
    C_ac720_52 m4630;
    char _4631[0x15f];
    C_ac720_53 m4790;
    char _4791[0x15f];
    C_ac720_54 m48f0;
    char _48f1[0x15f];
    C_ac720_55 m4a50;
    char _4a51[0x15f];
    C_ac720_56 m4bb0;
    char _4bb1[0x15f];
    C_ac720_57 m4d10;
    char _4d11[0x15f];
    C_ac720_58 m4e70;
    char _4e71[0x15f];
    C_ac720_59 m4fd0;
    char _4fd1[0x15f];
    C_ac720_60 m5130;
    char _5131[0x15f];
    C_ac720_61 m5290;
    char _5291[0x15f];
    C_ac720_62 m53f0;
    char _53f1[0x15f];
    C_ac720_63 m5550;
    char _5551[0x15f];
    C_ac720_64 m56b0;
    char _56b1[0x15f];
    void* m5810;
    void* m5818;
    char _5820[0x8];
    void* m5828;
    void* m5830;
    char _5838[0x8];
    void* m5840;
    void* m5848;
};
void C_ac720::f_ac720() {
    sub_00aca40();
    void* x0_1 = m5840;
    if (x0_1) {
        m5848 = x0_1;
        ::operator delete(x0_1);
    }
    void* x0_2 = m5828;
    if (x0_2) {
        m5830 = x0_2;
        ::operator delete(x0_2);
    }
    void* x0_3 = m5810;
    if (x0_3) {
        m5818 = x0_3;
        ::operator delete(x0_3);
    }
    C_ac720_1* x20_1 = &m10;
    m56b0.sub_00ac620();
    m5550.sub_00ac620();
    m53f0.sub_00ac620();
    m5290.sub_00ac620();
    m5130.sub_00ac620();
    m4fd0.sub_00ac620();
    m4e70.sub_00ac620();
    m4d10.sub_00ac620();
    m4bb0.sub_00ac620();
    m4a50.sub_00ac620();
    m48f0.sub_00ac620();
    m4790.sub_00ac620();
    m4630.sub_00ac620();
    m44d0.sub_00ac620();
    m4370.sub_00ac620();
    m4210.sub_00ac620();
    m40b0.sub_00ac620();
    m3f50.sub_00ac620();
    m3df0.sub_00ac620();
    m3c90.sub_00ac620();
    m3b30.sub_00ac620();
    m39d0.sub_00ac620();
    m3870.sub_00ac620();
    m3710.sub_00ac620();
    m35b0.sub_00ac620();
    m3450.sub_00ac620();
    m32f0.sub_00ac620();
    m3190.sub_00ac620();
    m3030.sub_00ac620();
    m2ed0.sub_00ac620();
    m2d70.sub_00ac620();
    m2c10.sub_00ac620();
    m2ab0.sub_00ac620();
    m2950.sub_00ac620();
    m27f0.sub_00ac620();
    m2690.sub_00ac620();
    m2530.sub_00ac620();
    m23d0.sub_00ac620();
    m2270.sub_00ac620();
    m2110.sub_00ac620();
    m1fb0.sub_00ac620();
    m1e50.sub_00ac620();
    m1cf0.sub_00ac620();
    m1b90.sub_00ac620();
    m1a30.sub_00ac620();
    m18d0.sub_00ac620();
    m1770.sub_00ac620();
    m1610.sub_00ac620();
    m14b0.sub_00ac620();
    m1350.sub_00ac620();
    m11f0.sub_00ac620();
    m1090.sub_00ac620();
    mf30.sub_00ac620();
    mdd0.sub_00ac620();
    mc70.sub_00ac620();
    mb10.sub_00ac620();
    m9b0.sub_00ac620();
    m850.sub_00ac620();
    m6f0.sub_00ac620();
    m590.sub_00ac620();
    m430.sub_00ac620();
    m2d0.sub_00ac620();
    m170.sub_00ac620();
    x20_1->sub_00ac620();
}
}

namespace at_aca40 {
struct C_aca40;
struct C_aca40_1;
struct C_aca40_2;
struct C_aca40_3;
struct C_aca40 {
    void f_aca40();
    char _0[0x5810];
    void* m5810;
    void* m5818;
    char _5820[0x8];
    C_aca40_1* m5828;
    C_aca40_1* m5830;
    char _5838[0x8];
    void* m5840;
    void* m5848;
};
struct C_aca40_1 {
    C_aca40_2* m0;
};
struct C_aca40_2 {
    void sub_00ac2c0();
    char _0[0x8];
    C_aca40_3* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_aca40_3 {
    void sub_10e98c0(unsigned);
};
void C_aca40::f_aca40() {
    C_aca40_1* x20_1 = m5828;
    C_aca40_1* x8_1 = m5830;
    if ((void*)x20_1 != (void*)x8_1) {
        do {
            C_aca40_2* x9_1 = x20_1->m0;
            C_aca40_3* x0_1 = x9_1->m8;
            if (x0_1) {
                x0_1->sub_10e98c0(x9_1->m58);
                x20_1->m0->sub_00ac2c0();
                x8_1 = m5830;
            }
            x20_1 = x20_1 + 1;
        } while ((void*)x20_1 != (void*)x8_1);
        x20_1 = m5828;
    }
    m5818 = m5810;
    void* x8_3 = m5840;
    m5830 = x20_1;
    m5848 = x8_3;
}
}

namespace at_ad510 {
struct C_ad510_0;
struct C_ad510_1;
struct C_ad510_2;
struct C_ad510_3;
struct C_ad510_0 {
    C_ad510_1* m0;
};
struct C_ad510_1 {
    char _0[0x8];
    C_ad510_2* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_ad510_2 {
    void sub_10e98c0(unsigned);
};
struct C_ad510_3 {
    C_ad510_0* m0;
    C_ad510_0* m8;
};
float sub_00ad580();
extern C_ad510_3 data_1ca75e8;
float f_ad510(unsigned p0) {
    C_ad510_0* x20_1 = data_1ca75e8.m0;
    C_ad510_0* x21_1 = data_1ca75e8.m8;
    if (x20_1 != x21_1) {
        do {
            C_ad510_1* x8_3 = x20_1->m0;
            if (x8_3->m8) {
                x8_3->m58 = p0;
                C_ad510_1* x8_4 = x20_1->m0;
                C_ad510_2* x0_1 = x8_4->m8;
                if (x0_1) {
                    x0_1->sub_10e98c0(x8_4->m58);
                }
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
    }
    return sub_00ad580();
}
}

namespace at_ad580 {
struct C_ad580_0;
struct C_ad580_7;
struct C_ad580_1;
struct C_ad580_2;
struct C_ad580_3;
struct C_ad580_4;
struct C_ad580_5;
struct C_ad580_6;
struct C_ad580_0 {
    C_ad580_2* m0;
};
struct C_ad580_7 {
};
struct C_ad580_1 {
    C_ad580_2* m0;
    C_ad580_7 m8;
};
struct C_ad580_2 {
    float sub_00ac2c0();
};
struct C_ad580_3 {
    float sub_00acd10(void*);
};
struct C_ad580_4 {
    C_ad580_1* m0;
    C_ad580_1* m8;
};
struct C_ad580_5 {
    C_ad580_0* m0;
    C_ad580_0* m8;
};
struct C_ad580_6 {
    C_ad580_0* m0;
};
extern C_ad580_3 data_1ca75d0;
extern C_ad580_4 data_1ca75d8;
extern C_ad580_5 data_1ca7600;
extern C_ad580_6 data_1ca7608;
void f_ad580() {
    C_ad580_0* x19_1 = data_1ca7600.m0;
    C_ad580_0* x21_1 = data_1ca7600.m8;
    if (x19_1 != x21_1) {
        do {
            float s0 = x19_1->m0->sub_00ac2c0();
            C_ad580_1* x8_3 = data_1ca75d8.m0;
            if (x8_3 != data_1ca75d8.m8) {
                x8_3->m0 = x19_1->m0;
                data_1ca75d8.m0 = (C_ad580_1*)&data_1ca75d8.m0->m8;
            } else {
                s0 = data_1ca75d0.sub_00acd10(x19_1);
            }
            x19_1 = x19_1 + 1;
        } while (x21_1 != x19_1);
        x19_1 = data_1ca7600.m0;
    }
    data_1ca7608.m0 = x19_1;
}
}

namespace at_ad630 {
struct C_ad630_1;
struct C_ad630_0;
struct C_ad630_2;
struct C_ad630_3;
struct C_ad630_4;
struct C_ad630_5;
struct C_ad630_6;
struct C_ad630_7;
struct C_ad630_8;
struct C_ad630_9;
struct C_ad630_10;
struct C_ad630_1 {
    C_ad630_8* m0;
};
struct C_ad630_0 {
    C_ad630_2* m0;
    C_ad630_4* m8;
    C_ad630_6* m10;
    C_ad630_1 m18;
};
struct C_ad630_2 {
    char _0[0x8];
    C_ad630_3* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xdc];
    unsigned char m138;
};
struct C_ad630_3 {
    void sub_10e98c0(unsigned);
};
struct C_ad630_4 {
    char _0[0x8];
    C_ad630_5* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xdc];
    unsigned char m138;
};
struct C_ad630_5 {
    void sub_10e98c0(unsigned);
};
struct C_ad630_6 {
    char _0[0x8];
    C_ad630_7* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xdc];
    unsigned char m138;
};
struct C_ad630_7 {
    void sub_10e98c0(unsigned);
};
struct C_ad630_8 {
    char _0[0x8];
    C_ad630_9* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xdc];
    unsigned char m138;
};
struct C_ad630_9 {
    void sub_10e98c0(unsigned);
};
struct C_ad630_10 {
    C_ad630_0* m0;
    C_ad630_1* m8;
};
void sub_00ad770(unsigned);
extern C_ad630_10 data_1ca75e8;
void f_ad630(unsigned p0, unsigned p1) {
    C_ad630_0* x22_1 = data_1ca75e8.m0;
    C_ad630_1* x21_1 = data_1ca75e8.m8;
    if ((void*)x22_1 != (void*)x21_1) {
        C_ad630_2* x8_3 = x22_1->m0;
        if (x8_3->m8 && x8_3->m138 == (unsigned char)p0) {
            x8_3->m58 = p1;
            C_ad630_2* x8_4 = x22_1->m0;
            C_ad630_3* x0_1 = x8_4->m8;
            if (x0_1) {
                x0_1->sub_10e98c0(x8_4->m58);
            }
        }
        if ((void*)&x22_1->m8 != (void*)x21_1) {
            C_ad630_4* x9_3 = x22_1->m8;
            if (x9_3->m8 && x9_3->m138 == (unsigned char)p0) {
                x9_3->m58 = p1;
                C_ad630_4* x8_6 = x22_1->m8;
                C_ad630_5* x0_2 = x8_6->m8;
                if (x0_2) {
                    x0_2->sub_10e98c0(x8_6->m58);
                }
            }
            if ((void*)&x22_1->m10 != (void*)x21_1) {
                C_ad630_6* x9_4 = x22_1->m10;
                if (x9_4->m8 && x9_4->m138 == (unsigned char)p0) {
                    x9_4->m58 = p1;
                    C_ad630_6* x8_8 = x22_1->m10;
                    C_ad630_7* x0_4 = x8_8->m8;
                    if (x0_4) {
                        x0_4->sub_10e98c0(x8_8->m58);
                    }
                }
                C_ad630_1* x22_2 = &x22_1->m18;
                if (x22_2 != x21_1) {
                    do {
                        C_ad630_8* x8_9 = x22_2->m0;
                        if (x8_9->m8 && x8_9->m138 == (unsigned char)p0) {
                            x8_9->m58 = p1;
                            C_ad630_8* x8_10 = x22_2->m0;
                            C_ad630_9* x0_5 = x8_10->m8;
                            if (x0_5) {
                                x0_5->sub_10e98c0(x8_10->m58);
                            }
                        }
                        x22_2 = x22_2 + 1;
                    } while (x21_1 != x22_2);
                }
            }
        }
    }
    sub_00ad770(p0);
}
}

namespace at_ad8f0 {
struct C_ad8f0;
struct C_ad8f0_2;
struct C_ad8f0_1;
struct C_ad8f0_3;
struct C_ad8f0_4;
struct C_ad8f0_5;
struct C_ad8f0_6;
struct C_ad8f0_7;
struct C_ad8f0_8;
struct C_ad8f0_9;
struct C_ad8f0_10;
struct C_ad8f0_11;
struct C_ad8f0_14;
struct C_ad8f0_12;
struct C_ad8f0_13;
struct C_ad8f0 {
    void f_ad8f0(C_ad8f0_11* x1, unsigned p2);
    char _0[0x5828];
    C_ad8f0_1* m5828;
    C_ad8f0_2* m5830;
};
struct C_ad8f0_2 {
    C_ad8f0_9* m0;
};
struct C_ad8f0_1 {
    C_ad8f0_3* m0;
    C_ad8f0_5* m8;
    C_ad8f0_7* m10;
    C_ad8f0_2 m18;
};
struct C_ad8f0_3 {
    char _0[0x8];
    C_ad8f0_4* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_ad8f0_4 {
    void sub_10e98c0(unsigned);
    char _0[0x110];
    unsigned m110;
};
struct C_ad8f0_5 {
    char _0[0x8];
    C_ad8f0_6* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_ad8f0_6 {
    void sub_10e98c0(unsigned);
    char _0[0x110];
    unsigned m110;
};
struct C_ad8f0_7 {
    char _0[0x8];
    C_ad8f0_8* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_ad8f0_8 {
    void sub_10e98c0(unsigned);
    char _0[0x110];
    unsigned m110;
};
struct C_ad8f0_9 {
    char _0[0x8];
    C_ad8f0_10* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_ad8f0_10 {
    void sub_10e98c0(unsigned);
    char _0[0x110];
    unsigned m110;
};
struct C_ad8f0_11 {
    void* m0;
};
struct C_ad8f0_14 {
    void sub_10e4ae0();
};
struct C_ad8f0_12 {
    void sub_10dfde0();
    unsigned sub_10e24a0(void*);
    char _0[0x610];
    C_ad8f0_14 m610;
    char _611[0x23f];
    void* m850;
    void* m858;
    void* m860;
    unsigned char m868;
};
struct C_ad8f0_13 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0fa2590();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_ad8f0_12 data_1caba28;
extern C_ad8f0_13 data_1cac378;
void C_ad8f0::f_ad8f0(C_ad8f0_11* x1, unsigned p2) {
    if (!((unsigned long)__atomic_load_n(&data_1cac378.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cac378) != 0) {
        data_1caba28.sub_10dfde0();
        data_1caba28.m610.sub_10e4ae0();
        data_1caba28.m868 = 0;
        data_1caba28.m860 = nullptr;
        data_1caba28.m858 = nullptr;
        data_1caba28.m850 = nullptr;
        sub_00001c0((void*)sub_0fa2590, &data_1caba28, &data_1b50000);
        __cxa_guard_release(&data_1cac378);
    }
    unsigned x0_3 = data_1caba28.sub_10e24a0(x1->m0);
    C_ad8f0_1* x22_1 = m5828;
    C_ad8f0_2* x21_2 = m5830;
    if ((void*)x22_1 != (void*)x21_2) {
        C_ad8f0_3* x8_4 = x22_1->m0;
        C_ad8f0_4* x9_1 = x8_4->m8;
        if (x9_1 && x9_1->m110 == x0_3) {
            x8_4->m58 = p2;
            C_ad8f0_3* x8_5 = x22_1->m0;
            C_ad8f0_4* x0_4 = x8_5->m8;
            if (x0_4) {
                x0_4->sub_10e98c0(x8_5->m58);
            }
        }
        if ((void*)&x22_1->m8 != (void*)x21_2) {
            C_ad8f0_5* x9_3 = x22_1->m8;
            C_ad8f0_6* x10_1 = x9_3->m8;
            if (x10_1 && x10_1->m110 == x0_3) {
                x9_3->m58 = p2;
                C_ad8f0_5* x8_7 = x22_1->m8;
                C_ad8f0_6* x0_5 = x8_7->m8;
                if (x0_5) {
                    x0_5->sub_10e98c0(x8_7->m58);
                }
            }
            if ((void*)&x22_1->m10 != (void*)x21_2) {
                C_ad8f0_7* x9_4 = x22_1->m10;
                C_ad8f0_8* x10_3 = x9_4->m8;
                if (x10_3 && x10_3->m110 == x0_3) {
                    x9_4->m58 = p2;
                    C_ad8f0_7* x8_9 = x22_1->m10;
                    C_ad8f0_8* x0_15 = x8_9->m8;
                    if (x0_15) {
                        x0_15->sub_10e98c0(x8_9->m58);
                    }
                }
                C_ad8f0_2* x22_4 = &x22_1->m18;
                if (x22_4 != x21_2) {
                    do {
                        C_ad8f0_9* x8_10 = x22_4->m0;
                        C_ad8f0_10* x9_5 = x8_10->m8;
                        if (x9_5 && x9_5->m110 == x0_3) {
                            x8_10->m58 = p2;
                            C_ad8f0_9* x8_11 = x22_4->m0;
                            C_ad8f0_10* x0_16 = x8_11->m8;
                            if (x0_16) {
                                x0_16->sub_10e98c0(x8_11->m58);
                            }
                        }
                        x22_4 = x22_4 + 1;
                    } while (x21_2 != x22_4);
                }
            }
        }
    }
}
}

namespace at_adab0 {
struct C_adab0_0;
struct C_adab0_1;
struct C_adab0_2;
struct C_adab0_3;
struct C_adab0_0 {
    C_adab0_1* m0;
};
struct C_adab0_1 {
    char _0[0x8];
    C_adab0_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xdc];
    unsigned char m138;
};
struct C_adab0_2 {
    void sub_10e98c0(unsigned);
};
struct C_adab0_3 {
    C_adab0_0* m0;
    C_adab0_0* m8;
};
extern C_adab0_3 data_1ca75e8;
void f_adab0(unsigned p0) {
    C_adab0_0* x20_1 = data_1ca75e8.m0;
    C_adab0_0* x21_1 = data_1ca75e8.m8;
    if (x20_1 != x21_1) {
        do {
            C_adab0_1* x8_3 = x20_1->m0;
            if (x8_3->m8 && x8_3->m138 != 1) {
                x8_3->m58 = p0;
                C_adab0_1* x8_4 = x20_1->m0;
                C_adab0_2* x0_1 = x8_4->m8;
                if (x0_1) {
                    x0_1->sub_10e98c0(x8_4->m58);
                }
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
    }
}
}

namespace at_adb30 {
struct C_adb30_0;
struct C_adb30_1;
struct C_adb30_2;
struct C_adb30_3;
struct C_adb30_4;
struct C_adb30_5;
struct C_adb30_6;
struct C_adb30_7;
struct C_adb30_8;
struct C_adb30_9;
struct C_adb30_10;
struct C_adb30_11;
struct C_adb30_0 {
    char _0[0x8];
    C_adb30_1* m8;
    char _10[0x12c];
    unsigned m13c;
};
struct C_adb30_1 {
    void sub_10e99e0(bool, unsigned);
};
struct C_adb30_2 {
    char _0[0x8];
    C_adb30_3* m8;
    char _10[0x12c];
    unsigned m13c;
};
struct C_adb30_3 {
    void sub_10e99e0(bool, unsigned);
};
struct C_adb30_4 {
    char _0[0x8];
    C_adb30_5* m8;
    char _10[0x12c];
    unsigned m13c;
};
struct C_adb30_5 {
    void sub_10e99e0(bool, unsigned);
};
struct C_adb30_6 {
    char _0[0x8];
    C_adb30_7* m8;
    char _10[0x12c];
    unsigned m13c;
};
struct C_adb30_7 {
    void sub_10e99e0(bool, unsigned);
};
struct C_adb30_8 {
    C_adb30_9* m0;
};
struct C_adb30_9 {
    char _0[0x8];
    C_adb30_10* m8;
    char _10[0x12c];
    unsigned m13c;
};
struct C_adb30_10 {
    void sub_10e99e0(bool, unsigned);
};
struct C_adb30_11 {
    C_adb30_0* m0;
    C_adb30_2* m8;
    C_adb30_4* m10;
    C_adb30_6* m18;
    C_adb30_8 m20;
};
void f_adb30(C_adb30_11* x0, C_adb30_8* x1, bool p2) {
    if ((unsigned long)x1 != (unsigned long)x0) {
        C_adb30_0* x8_1 = x0->m0;
        C_adb30_1* x0_1 = x8_1->m8;
        if (x0_1) {
            unsigned long x8_2 = x8_1->m13c;
            if (!(x8_2 >> 9 & 1) && ((unsigned)x8_2 & 8389632) != 0) {
                x0_1->sub_10e99e0(p2, 8);
            }
        }
        if ((void*)&x0->m8 != (void*)x1) {
            C_adb30_2* x8_5 = x0->m8;
            C_adb30_3* x0_2 = x8_5->m8;
            if (x0_2) {
                unsigned long x8_6 = x8_5->m13c;
                if (!(x8_6 >> 9 & 1) && ((unsigned)x8_6 & 8389632) != 0) {
                    x0_2->sub_10e99e0(p2, 8);
                }
            }
            if ((void*)&x0->m10 != (void*)x1) {
                C_adb30_4* x8_9 = x0->m10;
                C_adb30_5* x0_3 = x8_9->m8;
                if (x0_3) {
                    unsigned long x8_10 = x8_9->m13c;
                    if (!(x8_10 >> 9 & 1) && ((unsigned)x8_10 & 8389632) != 0) {
                        x0_3->sub_10e99e0(p2, 8);
                    }
                }
                if ((void*)&x0->m18 != (void*)x1) {
                    C_adb30_6* x8_13 = x0->m18;
                    C_adb30_7* x0_4 = x8_13->m8;
                    if (x0_4) {
                        unsigned long x8_14 = x8_13->m13c;
                        if (!(x8_14 >> 9 & 1) && ((unsigned)x8_14 & 8389632) != 0) {
                            x0_4->sub_10e99e0(p2, 8);
                        }
                    }
                    C_adb30_8* x21_2 = &x0->m20;
                    if (x21_2 != x1) {
                        do {
                            C_adb30_9* x8_16 = x21_2->m0;
                            C_adb30_10* x0_5 = x8_16->m8;
                            if (x0_5) {
                                unsigned long x8_17 = x8_16->m13c;
                                if (!(x8_17 >> 9 & 1) && ((unsigned)x8_17 & 8389632) != 0) {
                                    x0_5->sub_10e99e0(p2, 8);
                                }
                            }
                            x21_2 = x21_2 + 1;
                        } while (x1 != x21_2);
                    }
                }
            }
        }
    }
}
}

namespace at_adc80 {
struct C_adc80_0;
struct C_adc80_1;
struct C_adc80_2;
struct C_adc80_3;
struct C_adc80_4;
struct C_adc80_5;
struct C_adc80_6;
struct C_adc80_7;
struct C_adc80_8;
struct C_adc80_9;
struct C_adc80_10;
struct C_adc80_11;
struct C_adc80_0 {
    char _0[0x8];
    C_adc80_1* m8;
    char _10[0x12c];
    unsigned m13c;
    char _140[0x8];
    float m148;
};
struct C_adc80_1 {
    void sub_10ea990(unsigned, float);
};
struct C_adc80_2 {
    char _0[0x8];
    C_adc80_3* m8;
    char _10[0x12c];
    unsigned m13c;
    char _140[0x8];
    float m148;
};
struct C_adc80_3 {
    void sub_10ea990(unsigned, float);
};
struct C_adc80_4 {
    char _0[0x8];
    C_adc80_5* m8;
    char _10[0x12c];
    unsigned m13c;
    char _140[0x8];
    float m148;
};
struct C_adc80_5 {
    void sub_10ea990(unsigned, float);
};
struct C_adc80_6 {
    char _0[0x8];
    C_adc80_7* m8;
    char _10[0x12c];
    unsigned m13c;
    char _140[0x8];
    float m148;
};
struct C_adc80_7 {
    float sub_10ea990(unsigned, float);
};
struct C_adc80_8 {
    C_adc80_9* m0;
};
struct C_adc80_9 {
    char _0[0x8];
    C_adc80_10* m8;
    char _10[0x12c];
    unsigned m13c;
    char _140[0x8];
    float m148;
};
struct C_adc80_10 {
    float sub_10ea990(unsigned, float);
};
struct C_adc80_11 {
    C_adc80_0* m0;
    C_adc80_2* m8;
    C_adc80_4* m10;
    C_adc80_6* m18;
    C_adc80_8 m20;
};
void sub_10ea990();
void f_adc80(C_adc80_11* x0, C_adc80_8* x1, unsigned p2) {
    if ((void*)x1 != (void*)x0) {
        C_adc80_0* x8_1 = x0->m0;
        C_adc80_1* x0_1 = x8_1->m8;
        if ((unsigned long)p2 >> 0 & 1) {
            if (x0_1 && (x8_1->m13c & 2099200) == 2048) {
                x0_1->sub_10ea990(8, 0.20000000298023224f);
            }
            if ((void*)x1 != (void*)&x0->m8) {
                C_adc80_2* x8_6 = x0->m8;
                C_adc80_3* x0_2 = x8_6->m8;
                if (x0_2 && (x8_6->m13c & 2099200) == 2048) {
                    x0_2->sub_10ea990(8, 0.20000000298023224f);
                }
                if ((void*)x1 != (void*)&x0->m10) {
                    C_adc80_4* x8_11 = x0->m10;
                    C_adc80_5* x0_3 = x8_11->m8;
                    if (x0_3 && (x8_11->m13c & 2099200) == 2048) {
                        x0_3->sub_10ea990(8, 0.20000000298023224f);
                    }
                    if ((void*)x1 != (void*)&x0->m18) {
                        C_adc80_6* x8_16 = x0->m18;
                        C_adc80_7* x0_4 = x8_16->m8;
                        if (x0_4 && (x8_16->m13c & 2099200) == 2048) {
                            x0_4->sub_10ea990(8, 0.20000000298023224f);
                        }
                        C_adc80_8* x20_2 = &x0->m20;
                        if (x1 != x20_2) {
                            do {
                                C_adc80_9* x8_21 = x20_2->m0;
                                C_adc80_10* x0_5 = x8_21->m8;
                                if (x0_5 && (x8_21->m13c & 2099200) == 2048) {
                                    x0_5->sub_10ea990(8, 0.20000000298023224f);
                                }
                                x20_2 = x20_2 + 1;
                            } while (x20_2 != x1);
                        }
                    }
                }
            }
        } else {
            if (x0_1 && (x8_1->m13c & 2099200) == 2048) {
                x0_1->sub_10ea990(8, x8_1->m148);
            }
            if ((void*)x1 != (void*)&x0->m8) {
                C_adc80_2* x8_25 = x0->m8;
                C_adc80_3* x0_6 = x8_25->m8;
                if (x0_6 && (x8_25->m13c & 2099200) == 2048) {
                    x0_6->sub_10ea990(8, x8_25->m148);
                }
                if ((void*)x1 != (void*)&x0->m10) {
                    C_adc80_4* x8_27 = x0->m10;
                    C_adc80_5* x0_7 = x8_27->m8;
                    if (x0_7 && (x8_27->m13c & 2099200) == 2048) {
                        x0_7->sub_10ea990(8, x8_27->m148);
                    }
                    if ((void*)x1 != (void*)&x0->m18) {
                        C_adc80_6* x8_29 = x0->m18;
                        C_adc80_7* x0_8 = x8_29->m8;
                        if (x0_8 && (x8_29->m13c & 2099200) == 2048) {
                            ((void (*)(unsigned long, unsigned, float))sub_10ea990)((unsigned long)x0_8, 8, x8_29->m148);
                        }
                        C_adc80_8* x20_3 = &x0->m20;
                        if (x1 != x20_3) {
                            do {
                                C_adc80_9* x8_30 = x20_3->m0;
                                C_adc80_10* x0_9 = x8_30->m8;
                                if (x0_9 && (x8_30->m13c & 2099200) == 2048) {
                                    ((void (*)(unsigned long, unsigned, float))sub_10ea990)((unsigned long)x0_9, 8, x8_30->m148);
                                }
                                x20_3 = x20_3 + 1;
                            } while (x20_3 != x1);
                        }
                    }
                }
            }
        }
    }
}
}

namespace at_af560 {
struct C_af560_7;
struct C_af560_0;
struct C_af560_1;
struct C_af560_2;
struct C_af560_3;
struct C_af560_4;
struct C_af560_5;
struct C_af560_6;
struct C_af560_7 {
};
struct C_af560_0 {
    char _0[0x90];
    C_af560_7 m90;
    char _91[0x5f];
    unsigned char mf0;
};
struct C_af560_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_af560_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_af560_3 {
    void sub_00999c0(void*);
    void sub_009b7b0(unsigned);
    void* m0;
    C_af560_0* m8;
    char _10[0x10];
    C_af560_1* m20;
    char _28[0x8];
};
struct C_af560_4 {
    void* m0;
    C_af560_0* m8;
    char _10[0x10];
    C_af560_2* m20;
    char _28[0x8];
};
struct C_af560_5 {
    void sub_009d3b0();
    C_af560_0* sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_af560_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009b420(unsigned);
void sub_009b7b0();
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16c40cb;
extern char data_16caefd;
extern char data_1b50000;
extern char data_1b59280;
extern C_af560_5 data_1ca1d70;
extern C_af560_6 data_1cab240;
void f_af560(unsigned p0) {
    C_af560_0* x0_39;
    C_af560_0* x0_5;
    C_af560_1* x0_8p;
    C_af560_2* x0_9p;
    C_af560_3 fr30;
    C_af560_4 fr0;
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c22_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c22_)> c22{c22_, true};
        data_1ca1d70.sub_009d3b0();
        c22.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr30.m0 = &data_16caefd;
    fr30.m8 = (C_af560_0*)8;
    fr30.sub_009b7b0(0);
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c23_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c23_)> c23{c23_, true};
        data_1ca1d70.sub_009d3b0();
        c23.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr30.m0 = &data_16c40cb;
    fr30.m8 = (C_af560_0*)14;
    ((float (*)(unsigned long, unsigned))sub_009b7b0)((unsigned long)&fr30, 0);
    if (__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab240) == 0) {
        if (p0 >> 0 & 1) {
Laf5d4:;
            fr30.m0 = &data_16c40cb;
            fr30.m8 = (C_af560_0*)14;
            x0_5 = data_1ca1d70.sub_009fd60(&fr30, 0, 0, 1, 1.0f);
            if (x0_5) {
                x0_5->mf0 = 3;
                if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                    {
                    auto c25_ = [&]() INLINE {
                        __cxa_guard_abort(&data_1cab240);
                    };
                    Guard<decltype(c25_)> c25{c25_, true};
                    data_1ca1d70.sub_009d3b0();
                    c25.on = false;
                    }
                    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                    __cxa_guard_release(&data_1cab240);
                }
                sub_009b420(8);
                fr0.m0 = &data_1b59280;
                fr0.m8 = x0_5;
                fr0.m20 = (C_af560_2*)&fr0;
                fr30.m20 = (C_af560_1*)&fr30;
                fr30.m0 = &data_1b59280;
                fr30.m8 = x0_5;
                fr30.sub_00999c0(&x0_5->m90);
                x0_8p = fr30.m20;
                if ((void*)&fr30 == (void*)x0_8p) {
                    x0_8p->v4();
                } else {
                    if (x0_8p) {
                        x0_8p->v5();
                    }
                }
                x0_9p = fr0.m20;
                if ((void*)&fr0 == (void*)x0_9p) {
                    x0_9p->v4();
                } else {
                    if (x0_9p) {
                        x0_9p->v5();
                    }
                }
            }
        } else {
Laf778:;
            fr30.m0 = &data_16caefd;
            fr30.m8 = (C_af560_0*)8;
            x0_39 = data_1ca1d70.sub_009fd60(&fr30, 0, 0, 1, 0.8999999761581421f);
            if (x0_39) {
                x0_39->mf0 = 3;
            }
        }
    } else {
        {
        auto c24_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c24_)> c24{c24_, true};
        data_1ca1d70.sub_009d3b0();
        c24.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
        if (!(p0 >> 0 & 1)) {
            goto Laf778;
        }
        goto Laf5d4;
    }
}
}

namespace at_afa60 {
struct C_afa60_0;
struct C_afa60_1;
struct C_afa60_2;
struct C_afa60_3;
struct C_afa60_4;
struct C_afa60_5;
struct C_afa60_0 {
    void sub_10e98c0(unsigned);
};
struct C_afa60_1 {
    C_afa60_2* m0;
};
struct C_afa60_2 {
    char _0[0x8];
    C_afa60_0* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0x94];
    unsigned char mf0;
};
struct C_afa60_3 {
    void sub_009d3b0();
};
struct C_afa60_4 {
    C_afa60_1* m0;
    C_afa60_1* m8;
};
struct C_afa60_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009c030();
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_afa60_3 data_1ca1d70;
extern __attribute__((aligned(8))) C_afa60_4 data_1ca7ff0;
extern C_afa60_5 data_1cab240;
void f_afa60() {
    C_afa60_0* x0_1;
    C_afa60_0* x0_2;
    C_afa60_1* x20_1;
    C_afa60_1* x21_1;
    C_afa60_1* x21_2;
    C_afa60_2* x8_5;
    C_afa60_2* x8_6;
    C_afa60_2* x8_7;
    C_afa60_2* x8_8;
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c10_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        data_1ca1d70.sub_009d3b0();
        c10.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    x21_1 = data_1ca7ff0.m0;
    x20_1 = data_1ca7ff0.m8;
    if (x21_1 != x20_1) {
        x8_5 = x21_1->m0;
        if (x8_5->m8 && x8_5->mf0 == 3) {
            x8_5->m58 = 8;
            x8_6 = x21_1->m0;
            x0_1 = x8_6->m8;
            if (x0_1) {
                x0_1->sub_10e98c0(x8_6->m58);
            }
        }
        x21_2 = x21_1 + 1;
        if (x21_2 != x20_1) {
            do {
                x8_7 = x21_2->m0;
                if (x8_7->m8 && x8_7->mf0 == 3) {
                    x8_7->m58 = 8;
                    x8_8 = x21_2->m0;
                    x0_2 = x8_8->m8;
                    if (x0_2) {
                        x0_2->sub_10e98c0(x8_8->m58);
                    }
                }
                x21_2 = x21_2 + 1;
            } while (x20_1 != x21_2);
        }
    }
    if (!(__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c11_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        data_1ca1d70.sub_009d3b0();
        c11.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_009c030();
}
}

namespace at_afbe0 {
struct C_afbe0;
struct C_afbe0_1;
struct C_afbe0_2;
struct C_afbe0 {
    void sub_00afc00(unsigned, unsigned);
    void f_afbe0(unsigned p1);
};
struct C_afbe0_1 {
    C_afbe0_2* m0;
};
struct C_afbe0_2 {
    char _0[0xac];
    unsigned mac;
};
extern C_afbe0_1 data_1cc1368;
void C_afbe0::f_afbe0(unsigned p1) {
    sub_00afc00(data_1cc1368.m0->mac >> 7, p1 & 1);
}
}

}
// family 0x00a0810 _ZN3per8at_a08107C_a08107f_a0810Ev
// family 0x00a6180 _ZN3per8at_a61807C_a61807f_a6180EPNS0_9C_a6180_9E
// family 0x00a64d0 _ZN3per8at_a64d07f_a64d0Ej
// family 0x00a6510 _ZN3per8at_a65107f_a6510Ev
// family 0x00a6b60 _ZN3per8at_a6b607f_a6b60EPvS1_
// family 0x00a7040 _ZN3per8at_a70407f_a7040Ev
// family 0x00a7760 _ZN3per8at_a77607C_a77607f_a7760Ev
// family 0x00a7830 _ZN3per8at_a78307C_a78307f_a7830Ev
// family 0x00a78a0 _ZN3per8at_a78a07f_a78a0Ev
// family 0x00a89e0 _ZN3per8at_a89e07C_a89e07f_a89e0EPNS0_9C_a89e0_1E
// family 0x00a8a30 _ZN3per8at_a8a307C_a8a307f_a8a30Ev
// family 0x00a91b0 _ZN3per8at_a91b07f_a91b0Ev
// family 0x00a9220 _ZN3per8at_a92207f_a9220EPNS0_9C_a9220_1EPNS0_9C_a9220_0E
// family 0x00a95a0 _ZN3per8at_a95a07C_a95a07f_a95a0Ev
// family 0x00aa0b0 _ZN3per8at_aa0b07C_aa0b07f_aa0b0Ev
// family 0x00aa0f0 _ZN3per8at_aa0f07C_aa0f07f_aa0f0Ev
// family 0x00aa900 _ZN3per8at_aa9007C_aa9007f_aa900Ev
// family 0x00ab190 _ZN3per8at_ab1907C_ab1907f_ab190Ev
// family 0x00ab450 _ZN3per8at_ab4507C_ab4507f_ab450Ev
// family 0x00ab460 _ZN3per8at_ab4607C_ab4607f_ab460Ev
// family 0x00ab5a0 _ZN3per8at_ab5a07C_ab5a07f_ab5a0EPNS0_9C_ab5a0_2E
// family 0x00ac620 _ZN3per8at_ac6207C_ac6207f_ac620Ev
// family 0x00ac720 _ZN3per8at_ac7207C_ac7207f_ac720Ev
// family 0x00aca40 _ZN3per8at_aca407C_aca407f_aca40Ev
// family 0x00ad510 _ZN3per8at_ad5107f_ad510Ej
// family 0x00ad580 _ZN3per8at_ad5807f_ad580Ev
// family 0x00ad630 _ZN3per8at_ad6307f_ad630Ejj
// family 0x00ad8f0 _ZN3per8at_ad8f07C_ad8f07f_ad8f0EPNS0_10C_ad8f0_11Ej
// family 0x00adab0 _ZN3per8at_adab07f_adab0Ej
// family 0x00adb30 _ZN3per8at_adb307f_adb30EPNS0_10C_adb30_11EPNS0_9C_adb30_8Eb
// family 0x00adc80 _ZN3per8at_adc807f_adc80EPNS0_10C_adc80_11EPNS0_9C_adc80_8Ej
// family 0x00af560 _ZN3per8at_af5607f_af560Ej
// family 0x00afa60 _ZN3per8at_afa607f_afa60Ev
// family 0x00afbe0 _ZN3per8at_afbe07C_afbe07f_afbe0Ej
