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

namespace per {
namespace at_723a10 {
struct C_723a10_3;
struct C_723a10_2;
struct C_723a10;
struct C_723a10_1;
struct C_723a10_4;
struct C_723a10_3 {
    void sub_0724350(unsigned);
};
struct C_723a10_2 {
};
struct C_723a10 {
    void f_723a10();
    char _0[0x80];
    C_723a10_1* m80;
    char _88[0x1d8];
    C_723a10_2 m260;
    char _261[0xd8f];
    C_723a10_3 mff0;
    char _ff1[0x37f];
    C_723a10_4* m1370;
};
struct C_723a10_1 {
    void sub_0fb68e0(void*);
};
struct C_723a10_4 {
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
void C_723a10::f_723a10() {
    mff0.sub_0724350(0);
    m1370->v24();
    C_723a10_1* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb68e0(&m260);
        return;
    }
}
}

namespace at_725080 {
struct C_725080;
struct C_725080_1;
struct C_725080_2;
struct C_725080 {
    void f_725080();
    char _0[0x136a];
    unsigned char m136a;
    char _136b[0x105];
    C_725080_1* m1470;
    char _1478[0x28];
    void* m14a0;
    Owner* m14a8;
};
struct C_725080_1 {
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
struct C_725080_2 {
    void* m0;
    Owner* m8;
};
void C_725080::f_725080() {
    C_725080_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_725080_2 fr0;
    x0_1 = m1470;
    fr0.m0 = m14a0;
    x8_2 = m14a8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m136a = 0;
}
}

namespace at_725290 {
struct C_725290 {
    void f_725290();
    char _0[0x1460];
    unsigned m1460;
};
void C_725290::f_725290() {
    m1460 = m1460 & 0xfffffffe;
}
}

namespace at_7252a0 {
struct C_7252a0;
struct C_7252a0_1;
struct C_7252a0_2;
struct C_7252a0 {
    void f_7252a0();
    char _0[0x13d4];
    unsigned short m13d4;
    char _13d6[0x8a];
    unsigned m1460;
    char _1464[0x9c];
    C_7252a0_1* m1500;
    char _1508[0x8];
    void* m1510;
    Owner* m1518;
};
struct C_7252a0_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_7252a0_2 {
    void* m0;
    Owner* m8;
};
void C_7252a0::f_7252a0() {
    C_7252a0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_7252a0_2 fr0;
    x0_1 = m1500;
    fr0.m0 = m1510;
    x8_2 = m1518;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1500->v24(0.0f);
    m1460 = m1460 & 0xfffffff3 | 1;
    m13d4 = 120;
}
}

namespace at_7255e0 {
struct C_7255e0;
struct C_7255e0_1;
struct C_7255e0 {
    void sub_0fac040();
    void f_7255e0();
    char _0[0x1470];
    C_7255e0_1* m1470;
};
struct C_7255e0_1 {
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
void C_7255e0::f_7255e0() {
    if (m1470->v23(0) >> 0 & 1) {
        sub_0fac040();
        return;
    }
}
}

namespace at_726e00 {
struct C_726e00;
struct C_726e00_2;
struct C_726e00_1;
struct C_726e00 {
    void f_726e00(void* x1);
    char _0[0x8];
    C_726e00_1* m8;
};
struct C_726e00_2 {
    void sub_0f9ec50(void*);
};
struct C_726e00_1 {
    char _0[0x13a0];
    C_726e00_2 m13a0;
};
void C_726e00::f_726e00(void* x1) {
    m8->m13a0.sub_0f9ec50(x1);
}
}

namespace at_729fb0 {
struct C_729fb0;
struct C_729fb0_2;
struct C_729fb0_1;
struct C_729fb0 {
    void f_729fb0();
    C_729fb0_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_729fb0_2 {
};
struct C_729fb0_1 {
    char _0[0x48];
    C_729fb0_2 m48;
};
extern C_729fb0_1 data_1bb33b0;
void C_729fb0::f_729fb0() {
    m40 = nullptr;
    m0 = &data_1bb33b0;
    m8 = &data_1bb33b0.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (!x0_1) {
        return;
    }
    x0_1->__release_weak();
    Owner* x0_2 = m48;
    if (x0_2) {
        x0_2->__release_weak();
        return;
    }
}
}

namespace at_72b230 {
struct C_72b230 {
    V4 f_72b230(float s0);
    char _0[0x10];
    V4 m10;
    V4 m20;
    char _30[0x80];
    V4 mb0;
    V4 mc0;
};
V4 C_72b230::f_72b230(float s0) {
    V4 q0 = vOne(s0);
    V4 q1_2 = vOne(1.0f - vGet(q0, 0));
    V4 q2_1 = vOne(vGet(q1_2, 0) * vGet(q1_2, 0));
    V4 q4_2 = vMake(3.0f, 3.0f, 3.0f, 3.0f);
    V4 q3_4 = vOne(vGet(q0, 0) * vGet(q0, 0));
    V4 q1_5 = vAdd(vAdd(vMul(m10, vDup(vOne(vGet(q1_2, 0) * vGet(q2_1, 0)), 0)), vMul(vMul(vMul(mb0, q4_2), vDup(q2_1, 0)), vDup(q0, 0))), vMul(vMul(vMul(mc0, q4_2), vDup(q1_2, 0)), vDup(q3_4, 0)));
    return vAdd(vMul(m20, vDup(vOne(vGet(q3_4, 0) * vGet(q0, 0)), 0)), q1_5);
}
}

namespace at_72b7e0 {
struct C_72b7e0;
struct C_72b7e0_1;
struct C_72b7e0_2;
struct C_72b7e0 {
    void f_72b7e0(C_72b7e0_2* x1);
    char _0[0x40];
    C_72b7e0_1* m40;
    Owner* m48;
};
struct C_72b7e0_1 {
    char _0[0x160];
    unsigned char m160;
};
struct C_72b7e0_2 {
    void sub_07c7690();
};
void C_72b7e0::f_72b7e0(C_72b7e0_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x19_1;
    C_72b7e0_1* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m48;
    if (!x0_1) {
        goto L72b858;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L72b85c;
    }
n2:;
    x8_1 = m40;
    if (!x8_1 || x8_1->m160 == 0) {
        goto L72b85c;
    }
L72b81c:;
    x19_1->__release_shared();
    goto L72b868;
L72b858:;
    x19_1 = nullptr;
L72b85c:;
    cw.on = true;
    x1->sub_07c7690();
    cw.on = false;
    if (x19_1) {
        goto L72b81c;
    }
L72b868:;
}
}

namespace at_72bd90 {
struct C_72bd90;
struct C_72bd90_1;
struct C_72bd90_2;
struct C_72bd90_3;
struct C_72bd90_4;
struct C_72bd90_5;
struct C_72bd90 {
    unsigned sub_072bf50();
    void sub_072c0f0(void*, void*, unsigned);
    void f_72bd90(C_72bd90_5* x1);
    char _0[0x80];
    void* m80;
    void* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_72bd90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_72bd90_2 {
    virtual void v0();
    virtual void v1();
    virtual C_72bd90_1* v2();
    virtual void v3(void*);
    virtual void v4() noexcept;
    virtual void v5() noexcept;
    virtual void v6();
};
struct C_72bd90_3 {
    void sub_072bb10(void*, void*, void*, void*);
    char _0[0x20];
    C_72bd90_2* m20;
    char _28[0x8];
};
struct C_72bd90_4 {
    char _0[0x20];
    C_72bd90_1* m20;
    char _28[0x8];
};
struct C_72bd90_5 {
    void* m0;
    void* m8;
};
void C_72bd90::f_72bd90(C_72bd90_5* x1) {
    C_72bd90_1* x0_10;
    C_72bd90_2* x0_3;
    C_72bd90_2* x0_4p;
    C_72bd90_2* x0_6;
    C_72bd90_1* x0_8p;
    C_72bd90_2* x0_9p;
    C_72bd90_3 fr30;
    C_72bd90_4 fr0;
    if (sub_072bf50() >> 0 & 1) {
        fr30.sub_072bb10(m80, m88, x1->m0, x1->m8);
        x0_3 = fr30.m20;
        if (x0_3) {
            {
            auto c15_ = [&]() INLINE {
                C_72bd90_2* x0_12pe = fr30.m20;
                if ((void*)&fr30 == (void*)x0_12pe) {
                    x0_12pe->v4();
                } else {
                    if (x0_12pe) {
                        x0_12pe->v5();
                    }
                }
            };
            Guard<decltype(c15_)> c15{c15_, true};
            x0_3->v6();
            c15.on = false;
            }
            x0_4p = fr30.m20;
            if ((void*)&fr30 == (void*)x0_4p) {
                x0_4p->v4();
            } else {
                if (x0_4p) {
                    x0_4p->v5();
                }
            }
        }
        fr30.sub_072bb10(m98, ma0, x1->m0, x1->m8);
        x0_6 = fr30.m20;
        if (x0_6) {
            auto cw_ = [&]() INLINE {
                C_72bd90_2* x0_12pe = fr30.m20;
                if ((void*)&fr30 == (void*)x0_12pe) {
                    x0_12pe->v4();
                } else {
                    if (x0_12pe) {
                        x0_12pe->v5();
                    }
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            if ((void*)&fr30 == (void*)x0_6) {
                fr0.m20 = (C_72bd90_1*)&fr0;
                cw.on = true;
                x0_6->v3(&fr0);
                cw.on = false;
            } else {
                cw.on = true;
                x0_10 = x0_6->v2();
                cw.on = false;
                fr0.m20 = x0_10;
            }
        } else {
            fr0.m20 = nullptr;
        }
        {
        auto c16_ = [&]() INLINE {
            C_72bd90_1* x0_14e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_14e) {
                x0_14e->v4();
            } else {
                if (x0_14e) {
                    x0_14e->v5();
                }
            }
            C_72bd90_2* x0_12pe = fr30.m20;
            if ((void*)&fr30 == (void*)x0_12pe) {
                x0_12pe->v4();
            } else {
                if (x0_12pe) {
                    x0_12pe->v5();
                }
            }
        };
        Guard<decltype(c16_)> c16{c16_, true};
        sub_072c0f0(x1, &fr0, 3);
        c16.on = false;
        }
        x0_8p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8p) {
            x0_8p->v4();
        } else {
            if (x0_8p) {
                x0_8p->v5();
            }
        }
        x0_9p = fr30.m20;
        if ((void*)&fr30 == (void*)x0_9p) {
            x0_9p->v4();
        } else {
            if (x0_9p) {
                x0_9p->v5();
            }
        }
    }
}
}

namespace at_72d770 {
struct C_72d770_12;
struct C_72d770_2;
struct C_72d770_3;
struct C_72d770_4;
struct C_72d770_5;
struct C_72d770_6;
struct C_72d770_7;
struct C_72d770_8;
struct C_72d770_11;
struct C_72d770_13;
struct C_72d770_10;
struct C_72d770;
struct C_72d770_1;
struct C_72d770_9;
struct C_72d770_12 {
    void sub_0748ac0();
};
struct C_72d770_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_72d770_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_11 {
    void sub_0729fb0();
};
struct C_72d770_13 {
};
struct C_72d770_10 {
};
struct C_72d770 {
    void sub_072a010();
    void f_72d770();
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_72d770_10 m1000;
    char _1001[0x1f];
    C_72d770_9* m1020;
    char _1028[0x360];
    Owner* m1388;
    C_72d770_11 m1390;
    char _1391[0x5f];
    void* m13f0;
    char _13f8[0x28];
    C_72d770_8 m1420;
    char _1428[0x18];
    C_72d770_8* m1440;
    char _1448[0x18];
    void* m1460;
    char _1468[0x28];
    C_72d770_7 m1490;
    char _1498[0x18];
    C_72d770_7* m14b0;
    char _14b8[0x18];
    void* m14d0;
    char _14d8[0x28];
    C_72d770_6 m1500;
    char _1508[0x18];
    C_72d770_6* m1520;
    char _1528[0x38];
    void* m1560;
    char _1568[0x28];
    C_72d770_5 m1590;
    char _1598[0x18];
    C_72d770_5* m15b0;
    char _15b8[0x88];
    void* m1640;
    void* m1648;
    char _1650[0x10];
    void* m1660;
    char _1668[0x28];
    C_72d770_4 m1690;
    char _1698[0x18];
    C_72d770_4* m16b0;
    char _16b8[0x18];
    void* m16d0;
    char _16d8[0x28];
    C_72d770_3 m1700;
    char _1708[0x18];
    C_72d770_3* m1720;
    char _1728[0x28];
    Owner* m1750;
    char _1758[0x8];
    Owner* m1760;
    char _1768[0x8];
    Owner* m1770;
    char _1778[0x8];
    Owner* m1780;
    char _1788[0x8];
    Owner* m1790;
    char _1798[0x8];
    Owner* m17a0;
    C_72d770_2 m17a8;
    char _17b8[0x188];
    Owner* m1940;
    char _1948[0x8];
    Owner* m1950;
    char _1958[0x8];
    Owner* m1960;
    char _1968[0x8];
    Owner* m1970;
    char _1978[0x8];
    Owner* m1980;
    char _1988[0x8];
    Owner* m1990;
    char _1998[0x8];
    Owner* m19a0;
    char _19a8[0x8];
    Owner* m19b0;
    char _19b8[0x8];
    Owner* m19c0;
    char _19c8[0x8];
    Owner* m19d0;
    char _19d8[0x8];
    Owner* m19e0;
    char _19e8[0x8];
    Owner* m19f0;
    char _19f8[0x8];
    Owner* m1a00;
    char _1a08[0x8];
    Owner* m1a10;
    char _1a18[0x8];
    Owner* m1a20;
    char _1a28[0x8];
    Owner* m1a30;
    char _1a38[0x8];
    Owner* m1a40;
    char _1a48[0x8];
    Owner* m1a50;
    char _1a58[0x30];
    C_72d770_12 m1a88;
    char _1a89[0x17];
    void* m1aa0;
    char _1aa8[0x48];
    C_72d770_13 m1af0;
    char _1af1[0x1f];
    C_72d770_1* m1b10;
    char _1b18[0x70];
    Owner* m1b88;
};
struct C_72d770_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_72d770_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1b94ab0;
extern char data_1bb3220;
extern char data_1bb36b0;
void C_72d770::f_72d770() {
    Owner* x20_1 = m1b88;
    m0 = &data_1bb3220;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_72d770_1* x0_1 = m1b10;
    m1aa0 = &data_1bb36b0;
    if ((void*)&m1af0 == (void*)x0_1) {
        x0_1->v4();
    } else {
        if (x0_1) {
            x0_1->v5();
        }
    }
    m1a88.sub_0748ac0();
    Owner* x0_3 = m1a50;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x20_2 = m1a40;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1a30;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1a20;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1a10;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1a00;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m19f0;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m19e0;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m19d0;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m19c0;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m19b0;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m19a0;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m1990;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m1980;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m1970;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m1960;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m1950;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m1940;
    if (x20_18) {
        x20_18->__release_shared();
    }
    C_72d770_2* x21_1 = &m17a8;
    C_72d770_2* x22_1 = &(*(C_72d770_2*)((char*)this + 6456));
    do {
        Owner* x20_19 = x22_1[-1].m8;
        x22_1 = x22_1 - 1;
        if (x20_19) {
            x20_19->__release_shared();
        }
    } while (x22_1 != x21_1);
    Owner* x20_20 = m17a0;
    if (x20_20) {
        x20_20->__release_shared();
    }
    Owner* x20_21 = m1790;
    if (x20_21) {
        x20_21->__release_shared();
    }
    Owner* x20_22 = m1780;
    if (x20_22) {
        x20_22->__release_shared();
    }
    Owner* x20_23 = m1770;
    if (x20_23) {
        x20_23->__release_shared();
    }
    Owner* x20_24 = m1760;
    if (x20_24) {
        x20_24->__release_shared();
    }
    Owner* x20_25 = m1750;
    if (x20_25) {
        x20_25->__release_shared();
    }
    C_72d770_3* x0_6 = m1720;
    C_72d770_3* x8_20 = &m1700;
    m16d0 = &data_1b94ab0;
    if (x8_20 == x0_6) {
        x0_6->v4();
    } else {
        if (x0_6) {
            x0_6->v5();
        }
    }
    C_72d770_4* x0_7 = m16b0;
    C_72d770_4* x8_24 = &m1690;
    m1660 = &data_1b94ab0;
    if (x8_24 == x0_7) {
        x0_7->v4();
    } else {
        if (x0_7) {
            x0_7->v5();
        }
    }
    void* x0_8 = m1640;
    if (x0_8) {
        m1648 = x0_8;
        ::operator delete(x0_8);
    }
    C_72d770_5* x0_9 = m15b0;
    C_72d770_5* x8_28 = &m1590;
    m1560 = &data_1b94ab0;
    if (x8_28 == x0_9) {
        x0_9->v4();
    } else {
        if (x0_9) {
            x0_9->v5();
        }
    }
    C_72d770_6* x0_10 = m1520;
    C_72d770_6* x8_32 = &m1500;
    m14d0 = &data_1b94ab0;
    if (x8_32 == x0_10) {
        x0_10->v4();
    } else {
        if (x0_10) {
            x0_10->v5();
        }
    }
    C_72d770_7* x0_11 = m14b0;
    C_72d770_7* x8_36 = &m1490;
    m1460 = &data_1b94ab0;
    if (x8_36 == x0_11) {
        x0_11->v4();
    } else {
        if (x0_11) {
            x0_11->v5();
        }
    }
    C_72d770_8* x0_12 = m1440;
    C_72d770_8* x8_40 = &m1420;
    m13f0 = &data_1b94ab0;
    if (x8_40 == x0_12) {
        x0_12->v4();
    } else {
        if (x0_12) {
            x0_12->v5();
        }
    }
    m1390.sub_0729fb0();
    Owner* x20_28 = m1388;
    if (x20_28) {
        x20_28->__release_shared();
    }
    C_72d770_9* x0_14p = m1020;
    mff0 = &data_1b52ef0;
    if ((void*)&m1000 != (void*)x0_14p) {
        if (x0_14p) {
            x0_14p->v5();
        }
    } else {
        x0_14p->v4();
    }
    sub_072a010();
}
}

}
// family 0x0723a10 _ZN3per9at_723a108C_723a108f_723a10Ev
// family 0x0725080 _ZN3per9at_7250808C_7250808f_725080Ev
// family 0x0725290 _ZN3per9at_7252908C_7252908f_725290Ev
// family 0x07252a0 _ZN3per9at_7252a08C_7252a08f_7252a0Ev
// family 0x07255e0 _ZN3per9at_7255e08C_7255e08f_7255e0Ev
// family 0x0726e00 _ZN3per9at_726e008C_726e008f_726e00EPv
// family 0x0729fb0 _ZN3per9at_729fb08C_729fb08f_729fb0Ev
// family 0x072b230 _ZN3per9at_72b2308C_72b2308f_72b230Ef
// family 0x072b7e0 _ZN3per9at_72b7e08C_72b7e08f_72b7e0EPNS0_10C_72b7e0_2E
// family 0x072bd90 _ZN3per9at_72bd908C_72bd908f_72bd90EPNS0_10C_72bd90_5E
// family 0x072d770 _ZN3per9at_72d7708C_72d7708f_72d770Ev
