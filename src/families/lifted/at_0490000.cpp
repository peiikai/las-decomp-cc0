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

namespace per {
namespace at_491fe0 {
struct C_491fe0;
struct C_491fe0_1;
struct C_491fe0_2;
struct C_491fe0_3;
struct C_491fe0 {
    void f_491fe0();
    char _0[0x250];
    C_491fe0_1* m250;
    char _258[0x8];
    C_491fe0_2* m260;
    char _268[0x8];
    C_491fe0_3* m270;
};
struct C_491fe0_1 {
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
struct C_491fe0_2 {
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
struct C_491fe0_3 {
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
void C_491fe0::f_491fe0() {
    m250->v21(0);
    m260->v21(0);
    m270->v21(0);
}
}

namespace at_492050 {
struct C_492050;
struct C_492050_1;
struct C_492050_2;
struct C_492050_3;
struct C_492050_4;
struct C_492050_5;
struct C_492050 {
    void f_492050();
    char _0[0x250];
    C_492050_2* m250;
    char _258[0x8];
    C_492050_3* m260;
    char _268[0x8];
    C_492050_4* m270;
    char _278[0x10];
    C_492050_5* m288;
    char _290[0x14];
    unsigned m2a4;
    float m2a8;
    float m2ac;
};
struct C_492050_1 {
    V4 m0;
};
struct C_492050_2 {
    void sub_0fb6e00(void*);
};
struct C_492050_3 {
    void sub_0fb6e00(void*);
};
struct C_492050_4 {
    void sub_0fb6e00(void*);
};
struct C_492050_5 {
    char _0[0x10];
    V4 m10;
    V4 m20;
};
float sub_048e2c0();
void C_492050::f_492050() {
    C_492050_1 fr10;
    m2a8 = 1.0f;
    m2a4 = 0;
    m2ac = -0.85f;
    V4 q0_4 = vMul(m288->m20, vFour(vOne(2.3499999046325684f / sub_048e2c0()), 0));
    fr10.m0 = vSub(m288->m10, q0_4);
    m250->sub_0fb6e00(&fr10);
    m260->sub_0fb6e00(&fr10);
    m270->sub_0fb6e00(&fr10);
}
}

namespace at_4920f0 {
struct C_4920f0_2;
struct C_4920f0;
struct C_4920f0_1;
struct C_4920f0_2 {
    void sub_047db90(unsigned);
};
struct C_4920f0 {
    void f_4920f0();
    char _0[0x60];
    C_4920f0_2 m60;
    char _61[0x23f];
    float m2a0;
    float m2a4;
};
struct C_4920f0_1 {
    float m0;
};
extern C_4920f0_1 data_1cc6e88;
void C_4920f0::f_4920f0() {
    float s0_1 = data_1cc6e88.m0;
    float s0_2 = m2a0 - s0_1;
    m2a0 = s0_2;
    if (s0_2 > 0.0f) {
        return;
    }
    m2a4 = m2a4 - s0_2;
    m60.sub_047db90(2);
}
}

namespace at_4923c0 {
struct C_4923c0_4;
struct C_4923c0;
struct C_4923c0_1;
struct C_4923c0_2;
struct C_4923c0_3;
struct C_4923c0_5;
struct C_4923c0_4 {
    void sub_047db90(unsigned) noexcept;
};
struct C_4923c0 {
    void f_4923c0() noexcept;
    char _0[0x60];
    C_4923c0_4 m60;
    char _61[0x1ef];
    C_4923c0_2* m250;
    char _258[0x30];
    C_4923c0_5* m288;
};
struct C_4923c0_1 {
    V4 m0;
};
struct C_4923c0_2 {
    float sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_4923c0_3 {
    float m0;
};
struct C_4923c0_5 {
    char _0[0x14];
    float m14;
    char _18[0x8];
    V4 m20;
};
void sub_0fb63e0();
extern C_4923c0_3 data_1cc6e88;
void C_4923c0::f_4923c0() noexcept {
    C_4923c0_1 fr10;
    C_4923c0_2* x20_1 = m250;
    V4 q1_1 = m288->m20;
    float s8_1 = data_1cc6e88.m0;
    if (x20_1->me0 != 0) {
        x20_1->sub_0fb63e0();
        q1_1 = q1_1;
    }
    fr10.m0 = vAdd(vMul(q1_1, vDup(vOne(s8_1 * 3.5f), 0)), x20_1->mb0);
    x20_1->sub_0fb6e00(&fr10);
    C_4923c0_2* x20_2 = m250;
    if (x20_2->me0 != 0) {
        ((void (*)(unsigned long))sub_0fb63e0)((unsigned long)x20_2);
    }
    if (*(float*)((char*)x20_2 + 180) > m288->m14) {
        m60.sub_047db90(3);
    }
}
}

namespace at_492480 {
struct C_492480_0;
struct C_492480_1;
struct C_492480_2;
struct C_492480_3;
struct C_492480_4;
struct C_492480_5;
struct C_492480_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_492480_1 {
    char _0[0x58];
    void* m58;
};
struct C_492480_2 {
    void* m0;
    unsigned long m8;
    char _10[0x10];
    C_492480_0* m20;
    char _28[0x8];
};
struct C_492480_3 {
    C_492480_1* m0;
    Owner* m8;
};
struct C_492480_4 {
    void* m0;
    unsigned long m8;
};
struct C_492480_5 {
    char _0[0x240];
    void* m240;
    Owner* m248;
    char _250[0x30];
    unsigned m280;
};
void sub_00edca0(void*, void*, void*);
void sub_0478bb0(void*) noexcept;
void sub_10d4ee0(void*, void*, void*);
extern char data_16ba418;
extern char data_16dc7b9;
extern char data_1b5bf68;
void f_492480(C_492480_5* x0) {
    Owner* x0_1;
    C_492480_0* x0_4p;
    void* x0_5;
    Owner* x19_1;
    void* x1_1;
    Owner* x20_2;
    C_492480_1* x8_6;
    C_492480_2 fr20;
    C_492480_3 fr10;
    C_492480_4 fr0;
    if (x0->m280 == 6) {
        x0_1 = x0->m248;
        if (x0_1) {
            x19_1 = x0_1->lock();
        } else {
            x19_1 = nullptr;
        }
        if (!x19_1) {
            x1_1 = nullptr;
        } else {
            x1_1 = x0->m240;
        }
        if (x1_1) {
            fr20.m0 = &data_1b5bf68;
            fr20.m20 = (C_492480_0*)&fr20;
            {
            auto c10_ = [&]() INLINE {
                C_492480_0* x0_13e = fr20.m20;
                if ((void*)&fr20 == (void*)x0_13e) {
                    x0_13e->v4();
                } else {
                    if (x0_13e) {
                        x0_13e->v5();
                    }
                }
                sub_0478bb0(x19_1);
            };
            Guard<decltype(c10_)> c10{c10_, true};
            sub_00edca0(&fr10, x1_1, &fr20);
            c10.on = false;
            }
            x0_4p = fr20.m20;
            if ((void*)&fr20 == (void*)x0_4p) {
                x0_4p->v4();
            } else {
                if (x0_4p) {
                    x0_4p->v5();
                }
            }
            x8_6 = fr10.m0;
            if (x8_6) {
                fr0.m0 = &data_16ba418;
                fr0.m8 = 3;
                x0_5 = x8_6->m58;
                if (x0_5) {
                    fr20.m0 = &data_16dc7b9;
                    fr20.m8 = 5;
                    {
                    auto c11_ = [&]() INLINE {
                        Owner* x21_2e = fr10.m8;
                        if (x21_2e) {
                            x21_2e->__release_shared();
                        }
                        sub_0478bb0(x19_1);
                    };
                    Guard<decltype(c11_)> c11{c11_, true};
                    sub_10d4ee0(x0_5, &fr20, &fr0);
                    c11.on = false;
                    }
                }
            }
            x20_2 = fr10.m8;
            if (x20_2) {
                x20_2->__release_shared();
            }
        }
        sub_0478bb0(x19_1);
    }
}
}

namespace at_492890 {
struct C_492890 {
    void f_492890();
    char _0[0x2a4];
    float m2a4;
    float m2a8;
    float m2ac;
};
void C_492890::f_492890() {
    m2a4 = 1.5707964f;
    m2a8 = 1.0f;
    m2ac = 0.85f;
}
}

namespace at_492c70 {
struct C_492c70_0;
struct C_492c70_1;
struct C_492c70_2;
struct C_492c70_3;
struct C_492c70_4;
struct C_492c70_5;
struct C_492c70_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_492c70_1 {
    char _0[0x58];
    void* m58;
};
struct C_492c70_2 {
    void* m0;
    unsigned long m8;
    char _10[0x10];
    C_492c70_0* m20;
    char _28[0x8];
};
struct C_492c70_3 {
    C_492c70_1* m0;
    Owner* m8;
};
struct C_492c70_4 {
    void* m0;
    unsigned long m8;
};
struct C_492c70_5 {
    char _0[0x240];
    void* m240;
    Owner* m248;
    char _250[0x30];
    unsigned m280;
};
void sub_00edca0(void*, void*, void*);
void sub_0478bb0(void*) noexcept;
void sub_10d4ee0(void*, void*, void*);
extern char data_16d5772;
extern char data_16dc7b9;
extern char data_1b5bf68;
void f_492c70(C_492c70_5* x0) {
    Owner* x0_1;
    C_492c70_0* x0_4p;
    void* x0_5;
    Owner* x19_1;
    void* x1_1;
    Owner* x20_2;
    C_492c70_1* x8_6;
    C_492c70_2 fr20;
    C_492c70_3 fr10;
    C_492c70_4 fr0;
    if (x0->m280 == 6) {
        x0_1 = x0->m248;
        if (x0_1) {
            x19_1 = x0_1->lock();
        } else {
            x19_1 = nullptr;
        }
        if (!x19_1) {
            x1_1 = nullptr;
        } else {
            x1_1 = x0->m240;
        }
        if (x1_1) {
            fr20.m0 = &data_1b5bf68;
            fr20.m20 = (C_492c70_0*)&fr20;
            {
            auto c10_ = [&]() INLINE {
                C_492c70_0* x0_13e = fr20.m20;
                if ((void*)&fr20 == (void*)x0_13e) {
                    x0_13e->v4();
                } else {
                    if (x0_13e) {
                        x0_13e->v5();
                    }
                }
                sub_0478bb0(x19_1);
            };
            Guard<decltype(c10_)> c10{c10_, true};
            sub_00edca0(&fr10, x1_1, &fr20);
            c10.on = false;
            }
            x0_4p = fr20.m20;
            if ((void*)&fr20 == (void*)x0_4p) {
                x0_4p->v4();
            } else {
                if (x0_4p) {
                    x0_4p->v5();
                }
            }
            x8_6 = fr10.m0;
            if (x8_6) {
                fr0.m0 = &data_16d5772;
                fr0.m8 = 4;
                x0_5 = x8_6->m58;
                if (x0_5) {
                    fr20.m0 = &data_16dc7b9;
                    fr20.m8 = 5;
                    {
                    auto c11_ = [&]() INLINE {
                        Owner* x21_2e = fr10.m8;
                        if (x21_2e) {
                            x21_2e->__release_shared();
                        }
                        sub_0478bb0(x19_1);
                    };
                    Guard<decltype(c11_)> c11{c11_, true};
                    sub_10d4ee0(x0_5, &fr20, &fr0);
                    c11.on = false;
                    }
                }
            }
            x20_2 = fr10.m8;
            if (x20_2) {
                x20_2->__release_shared();
            }
        }
        sub_0478bb0(x19_1);
    }
}
}

namespace at_492e20 {
struct C_492e20;
struct C_492e20_1;
struct C_492e20 {
    void f_492e20();
    char _0[0x250];
    C_492e20_1* m250;
};
struct C_492e20_1 {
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
void C_492e20::f_492e20() {
    m250->v21(0);
}
}

namespace at_492e50 {
struct C_492e50_0;
struct C_492e50_1;
struct C_492e50_2;
struct C_492e50_0 {
    float m0;
};
struct C_492e50_1 {
    unsigned char m0;
};
struct C_492e50_2 {
    unsigned m0;
};
extern C_492e50_0 data_16af7e8;
extern C_492e50_1 data_1cafc68;
extern C_492e50_2 data_1cafc70;
float f_492e50() {
    if (!((unsigned long)__atomic_load_n(&data_1cafc68.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cafc68) != 0) {
        atanf(data_16af7e8.m0);
        data_1cafc70.m0 = 1051484324;
        __cxa_guard_release(&data_1cafc68);
    }
    return *(float*)&data_1cafc70.m0;
}
}

namespace at_493470 {
struct C_493470;
struct C_493470_1;
struct C_493470_2;
struct C_493470_3;
struct C_493470 {
    unsigned long f_493470(void* x1, void* x2);
    C_493470_1* m0;
    Owner* m8;
};
struct C_493470_1 {
    unsigned long sub_047d200(void*, void*);
    char _0[0x1480];
    C_493470_3* m1480;
};
struct C_493470_2 {
    void sub_0478bb0() noexcept;
};
struct C_493470_3 {
    char _0[0xc0];
    void* mc0;
};
unsigned long C_493470::f_493470(void* x1, void* x2) {
    Owner* x0_1;
    C_493470_1* x0_3;
    unsigned long x0_4;
    C_493470_2* x19_1;
    unsigned long x21_2;
    unsigned long x20_2;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_493470_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        x0_3->m1480->mc0 = nullptr;
        auto cw_ = [&]() INLINE {
            x19_1->sub_0478bb0();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->sub_047d200(x1, x2);
        cw.on = false;
        x20_2 = x0_4 & 65280;
        x21_2 = x0_4 & 255;
    } else {
        x20_2 = 0;
        x21_2 = 3;
    }
    x19_1->sub_0478bb0();
    return x20_2 | x21_2;
}
}

namespace at_4940b0 {
struct C_4940b0;
struct C_4940b0_1;
struct C_4940b0_2;
struct C_4940b0_3;
struct C_4940b0_4;
struct C_4940b0_5;
struct C_4940b0 {
    void f_4940b0(unsigned p1);
    C_4940b0_1* m0;
};
struct C_4940b0_1 {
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
    virtual C_4940b0_4* v24(unsigned);
};
struct C_4940b0_2 {
    unsigned long m0;
    void* m8;
};
struct C_4940b0_3 {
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
struct C_4940b0_4 {
    C_4940b0_5* m0;
};
struct C_4940b0_5 {
    char _0[0x18];
    C_4940b0_3* m18;
};
void C_4940b0::f_4940b0(unsigned p1) {
    C_4940b0_1* x0_15;
    C_4940b0_2 fr0;
    C_4940b0_1* x0_1 = m0;
    if (x0_1 && x0_1->v23(p1) != 0) {
        C_4940b0_1* x0_3 = m0;
        C_4940b0_3* x0_5 = x0_3->v24(0)->m0->m18;
        Pair pr1;
        unsigned x21_1 = 0xffffffff ^ p1 << 5;
        [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
        unsigned long x0_6 = pairA(pr1);
        fr0.m0 = x0_6;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_6 & x21_1;
        C_4940b0_1* x0_7 = m0;
        x0_7->v19(0, &fr0);
        C_4940b0_1* x0_8 = m0;
        if ((*(unsigned (***)(void*))x0_8)[23]((void*)x0_8) >= 2) {
            unsigned x20_2 = 1;
            do {
                C_4940b0_1* x0_10 = m0;
                C_4940b0_3* x0_12 = x0_10->v24(x20_2)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_12->v23(); }();
                unsigned long x0_13 = pairA(pr3);
                fr0.m0 = x0_13;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_13 & x21_1;
                C_4940b0_1* x0_14 = m0;
                x0_14->v19(x20_2, &fr0);
                x0_15 = m0;
                x20_2 = x20_2 + 1;
            } while (x20_2 < (*(unsigned (***)(void*))x0_15)[23]((void*)x0_15));
        }
    }
}
}

namespace at_4980d0 {
struct C_4980d0_2;
struct C_4980d0;
struct C_4980d0_1;
struct C_4980d0_2 {
};
struct C_4980d0 {
    void sub_0496e30();
    void f_4980d0();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    char _1010[0x8];
    Owner* m1018;
    char _1020[0x8];
    Owner* m1028;
    char _1030[0x8];
    Owner* m1038;
    char _1040[0x8];
    Owner* m1048;
    char _1050[0x8];
    Owner* m1058;
    char _1060[0x8];
    Owner* m1068;
    char _1070[0x8];
    Owner* m1078;
    char _1080[0x8];
    Owner* m1088;
    char _1090[0x8];
    Owner* m1098;
    void* m10a0;
    char _10a8[0x8];
    C_4980d0_2 m10b0;
    char _10b1[0x1f];
    C_4980d0_1* m10d0;
    char _10d8[0x380];
    Owner* m1458;
    char _1460[0x8];
    Owner* m1468;
};
struct C_4980d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b8d210;
void C_4980d0::f_4980d0() {
    Owner* x20_1 = m1468;
    m0 = &data_1b8d210;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1458;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_4980d0_1* x0_1 = m10d0;
    m10a0 = &data_1b52ef0;
    if ((void*)&m10b0 != (void*)x0_1) {
        if (x0_1) {
            x0_1->v5();
        }
    } else {
        x0_1->v4();
    }
    Owner* x20_3 = m1098;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1088;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1078;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1068;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1058;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1048;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1038;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1028;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1018;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m1008;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = mff8;
    if (x20_13) {
        x20_13->__release_shared();
    }
    sub_0496e30();
}
}

namespace at_49bc60 {
struct C_49bc60_5;
struct C_49bc60_2;
struct C_49bc60;
struct C_49bc60_1;
struct C_49bc60_3;
struct C_49bc60_4;
struct C_49bc60_5 {
    void sub_049bd40(unsigned);
};
struct C_49bc60_2 {
};
struct C_49bc60 {
    void f_49bc60();
    char _0[0x80];
    C_49bc60_1* m80;
    char _88[0x1d8];
    C_49bc60_2 m260;
    char _261[0xe1f];
    C_49bc60_3* m1080;
    char _1088[0x8];
    C_49bc60_4* m1090;
    char _1098[0x8];
    C_49bc60_5 m10a0;
    char _10a1[0x39f];
    unsigned char m1440;
    char _1441[0x4f];
    void* m1490;
    char _1498[0xc];
    unsigned m14a4;
    float m14a8;
};
struct C_49bc60_1 {
    void sub_0fb68e0(void*);
};
struct C_49bc60_3 {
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
struct C_49bc60_4 {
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
void C_49bc60::f_49bc60() {
    m1080->v21(0);
    m1090->v21(0);
    C_49bc60_1* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb68e0(&m260);
    }
    m14a4 = 0;
    m14a8 = 1.0f;
    m1490 = nullptr;
    m1440 = 15;
    m10a0.sub_049bd40(0);
}
}

namespace at_49c7a0 {
struct C_49c7a0;
struct C_49c7a0_1;
struct C_49c7a0_2;
struct C_49c7a0 {
    void f_49c7a0();
    char _0[0x1440];
    unsigned char m1440;
    char _1441[0x7];
    short m1448;
    short m144a;
    char _144c[0x14];
    C_49c7a0_1* m1460;
};
struct C_49c7a0_1 {
    unsigned sub_00ef180(float);
    char _0[0x160];
    C_49c7a0_2* m160;
};
struct C_49c7a0_2 {
    char _0[0x4];
    float m4;
};
void C_49c7a0::f_49c7a0() {
    unsigned x8_1 = (unsigned)m1448;
    if ((int)x8_1 >= (int)m144a) {
        C_49c7a0_1* x0_1 = m1460;
        if ((x0_1->sub_00ef180(x0_1->m160->m4) & 255) != 0) {
            m1440 = 1;
        }
    } else {
        m1448 = x8_1 + 1;
    }
}
}

namespace at_49c800 {
struct C_49c800;
struct C_49c800_1;
struct C_49c800_2;
struct C_49c800_3;
struct C_49c800_4;
struct C_49c800_5;
struct C_49c800 {
    void f_49c800() noexcept;
    char _0[0xff0];
    C_49c800_2* mff0;
    char _ff8[0x8];
    C_49c800_3* m1000;
    char _1008[0x8];
    C_49c800_1* m1010;
    char _1018[0x18];
    void* m1030;
    C_49c800_4* m1038;
};
struct C_49c800_1 {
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
struct C_49c800_2 {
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
struct C_49c800_3 {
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
struct C_49c800_4 {
    void sub_0173170() noexcept;
};
struct C_49c800_5 {
    void* m0;
    C_49c800_4* m8;
};
void C_49c800::f_49c800() noexcept {
    C_49c800_1* x0_1;
    C_49c800_2* x0_2;
    C_49c800_3* x0_3;
    C_49c800_4* x20_1;
    void* x8_1;
    C_49c800_4* x8_2;
    bool x8_9;
    C_49c800_5 fr0;
    x8_1 = m1030;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_1) {
        x0_1 = m1010;
        fr0.m0 = x8_1;
        x8_2 = m1038;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        cw.on = true;
        x0_1->v17(&fr0, 0.0f, 0.0f);
        cw.on = false;
        x20_1 = fr0.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    x0_2 = mff0;
    x0_2->v21(1);
    mff0->m1c4 = 1;
    x0_3 = m1000;
    x8_9 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 | 1;
    if (x8_9 != isActive((const void*)x0_3)) {
        x0_3->v10();
    }
}
}

namespace at_49c9a0 {
struct C_49c9a0;
struct C_49c9a0_1;
struct C_49c9a0_2;
struct C_49c9a0_3;
struct C_49c9a0_4;
struct C_49c9a0_5;
struct C_49c9a0_8;
struct C_49c9a0_6;
struct C_49c9a0_7;
struct C_49c9a0 {
    unsigned sub_049d460();
    void f_49c9a0();
    char _0[0x80];
    C_49c9a0_6* m80;
    char _88[0xf88];
    C_49c9a0_1* m1010;
    char _1018[0x38];
    void* m1050;
    C_49c9a0_4* m1058;
    char _1060[0x20];
    C_49c9a0_2* m1080;
    char _1088[0x8];
    C_49c9a0_3* m1090;
    char _1098[0x3ac];
    float m1444;
    unsigned m1448;
    char _144c[0x14];
    C_49c9a0_5* m1460;
    char _1468[0x2c];
    float m1494;
    float m1498;
    unsigned m149c;
    unsigned m14a0;
    unsigned m14a4;
    float m14a8;
};
struct C_49c9a0_1 {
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
struct C_49c9a0_2 {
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
struct C_49c9a0_3 {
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
struct C_49c9a0_4 {
    void sub_0173170() noexcept;
};
struct C_49c9a0_5 {
    unsigned sub_00ef010(void*, unsigned);
};
struct C_49c9a0_8 {
};
struct C_49c9a0_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_49c9a0_8 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_49c9a0_7 {
    void* m0;
    C_49c9a0_4* m8;
};
extern char data_1cc6e10;
void C_49c9a0::f_49c9a0() {
    C_49c9a0_1* x0_2;
    C_49c9a0_2* x0_5;
    C_49c9a0_3* x0_6;
    void* x1_2;
    C_49c9a0_4* x20_1;
    C_49c9a0_5* x20_2;
    C_49c9a0_6* x21_1;
    void* x8_1;
    C_49c9a0_4* x8_2;
    C_49c9a0_7 fr0;
    if (!(sub_049d460() >> 0 & 1)) {
        x8_1 = m1050;
        if (x8_1) {
            x0_2 = m1010;
            fr0.m0 = x8_1;
            x8_2 = m1058;
            fr0.m8 = x8_2;
            if (x8_2) {
                ((Owner*)x8_2)->__add_shared();
            }
            auto cw_ = [&]() INLINE {
                fr0.m8->sub_0173170();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->v17(&fr0, 0.10000000149011612f, 0.0f);
            cw.on = false;
            x20_1 = fr0.m8;
            if (x20_1) {
                ((Owner*)x20_1)->__release_shared();
            }
        }
    }
    m14a4 = 19088742;
    m14a8 = 0.5f;
    m1494 = 0.05f;
    m1498 = 0.08f;
    x20_2 = m1460;
    x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
        }
        x1_2 = &x21_1->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    m14a0 = x20_2->sub_00ef010(x1_2, m149c);
    m1444 = 0.0033333334f;
    m1448 = 19660800;
    x0_5 = m1080;
    x0_5->v21(1);
    x0_6 = m1090;
    x0_6->v21(1);
}
}

namespace at_49ce70 {
struct C_49ce70;
struct C_49ce70_1;
struct C_49ce70_2;
struct C_49ce70_3;
struct C_49ce70_4;
struct C_49ce70_5;
struct C_49ce70 {
    void f_49ce70();
    char _0[0x1010];
    C_49ce70_1* m1010;
    char _1018[0x8];
    void* m1020;
    C_49ce70_4* m1028;
    char _1030[0x50];
    C_49ce70_2* m1080;
    char _1088[0x8];
    C_49ce70_3* m1090;
    char _1098[0x3fc];
    unsigned m1494;
    float m1498;
    char _149c[0x8];
    unsigned m14a4;
    unsigned m14a8;
};
struct C_49ce70_1 {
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
struct C_49ce70_2 {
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
struct C_49ce70_3 {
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
struct C_49ce70_4 {
    void sub_0173170() noexcept;
};
struct C_49ce70_5 {
    void* m0;
    C_49ce70_4* m8;
};
void C_49ce70::f_49ce70() {
    C_49ce70_1* x0_1;
    C_49ce70_2* x0_2;
    C_49ce70_3* x0_3;
    C_49ce70_4* x20_1;
    void* x8_1;
    C_49ce70_4* x8_2;
    C_49ce70_5 fr0;
    x8_1 = m1020;
    if (x8_1) {
        x0_1 = m1010;
        fr0.m0 = x8_1;
        x8_2 = m1028;
        fr0.m8 = x8_2;
        if (x8_2) {
            ((Owner*)x8_2)->__add_shared();
        }
        auto cw_ = [&]() INLINE {
            fr0.m8->sub_0173170();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->v17(&fr0, 0.25f, 0.0f);
        cw.on = false;
        x20_1 = fr0.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    m14a4 = 0;
    m14a8 = 0;
    m1494 = 0;
    m1498 = 0.5f;
    x0_2 = m1080;
    x0_2->v21(0);
    x0_3 = m1090;
    x0_3->v21(0);
}
}

namespace at_49d2f0 {
struct Own;
struct C_49d2f0;
struct C_49d2f0_1;
struct C_49d2f0 {
    void f_49d2f0(unsigned p1);
    void* m0;
};
struct C_49d2f0_1 {
    char _0[0x1440];
    unsigned char m1440;
};
void C_49d2f0::f_49d2f0(unsigned p1) {
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_49d2f0_1* x22_1 = (C_49d2f0_1*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s)) {
        x22_1->m1440 = p1;
    }
}
}

namespace at_49d460 {
struct C_49d460;
struct C_49d460_1;
struct C_49d460 {
    bool f_49d460() noexcept;
    char _0[0x1010];
    C_49d460_1* m1010;
    char _1018[0x38];
    void* m1050;
};
struct C_49d460_1 {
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
bool C_49d460::f_49d460() noexcept {
    bool x0_2;
    void* x1_1 = m1050;
    if (x1_1) {
        x0_2 = m1010->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

}
// family 0x0491fe0 _ZN3per9at_491fe08C_491fe08f_491fe0Ev
// family 0x0492050 _ZN3per9at_4920508C_4920508f_492050Ev
// family 0x04920f0 _ZN3per9at_4920f08C_4920f08f_4920f0Ev
// family 0x04923c0 _ZN3per9at_4923c08C_4923c08f_4923c0Ev
// family 0x0492480 _ZN3per9at_4924808f_492480EPNS0_10C_492480_5E
// family 0x0492890 _ZN3per9at_4928908C_4928908f_492890Ev
// family 0x0492c70 _ZN3per9at_492c708f_492c70EPNS0_10C_492c70_5E
// family 0x0492e20 _ZN3per9at_492e208C_492e208f_492e20Ev
// family 0x0492e50 _ZN3per9at_492e508f_492e50Ev
// family 0x0493470 _ZN3per9at_4934708C_4934708f_493470EPvS2_
// family 0x04940b0 _ZN3per9at_4940b08C_4940b08f_4940b0Ej
// family 0x04980d0 _ZN3per9at_4980d08C_4980d08f_4980d0Ev
// family 0x049bc60 _ZN3per9at_49bc608C_49bc608f_49bc60Ev
// family 0x049c7a0 _ZN3per9at_49c7a08C_49c7a08f_49c7a0Ev
// family 0x049c800 _ZN3per9at_49c8008C_49c8008f_49c800Ev
// family 0x049c9a0 _ZN3per9at_49c9a08C_49c9a08f_49c9a0Ev
// family 0x049ce70 _ZN3per9at_49ce708C_49ce708f_49ce70Ev
// family 0x049d2f0 _ZN3per9at_49d2f08C_49d2f08f_49d2f0Ej
// family 0x049d460 _ZN3per9at_49d4608C_49d4608f_49d460Ev
