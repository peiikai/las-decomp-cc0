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
namespace at_652330 {
struct C_652330_3;
struct C_652330_2;
struct C_652330_6;
struct C_652330;
struct C_652330_1;
struct C_652330_4;
struct C_652330_5;
struct C_652330_7;
struct C_652330_3 {
    void sub_0650f40();
};
struct C_652330_2 {
    void sub_01aecb0();
};
struct C_652330_6 {
};
struct C_652330 {
    void sub_06510e0();
    void f_652330();
    void* m0;
    char _8[0xff0];
    Owner* mff8;
    char _1000[0x8];
    Owner* m1008;
    C_652330_2 m1010;
    char _1011[0x77];
    Owner* m1088;
    C_652330_3 m1090;
    char _1091[0x67];
    C_652330_4* m10f8;
    char _1100[0x8];
    Owner* m1108;
    char _1110[0x8];
    Owner* m1118;
    char _1120[0x8];
    Owner* m1128;
    char _1130[0x8];
    C_652330_5* m1138;
    void* m1140;
    char _1148[0x8];
    C_652330_6 m1150;
    char _1151[0x1f];
    C_652330_1* m1170;
    char _1178[0x280];
    C_652330_7* m13f8;
};
struct C_652330_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_652330_4 {
    void sub_0650ee0();
};
struct C_652330_5 {
    void sub_00f06e0();
};
struct C_652330_7 {
    void sub_06577a0();
};
extern char data_1b52ef0;
extern char data_1ba6a30;
void C_652330::f_652330() {
    m0 = &data_1ba6a30;
    m13f8->sub_06577a0();
    C_652330_1* x0_2 = m1170;
    m1140 = &data_1b52ef0;
    if ((void*)&m1150 != (void*)x0_2) {
        if (x0_2) {
            x0_2->v5();
        }
    } else {
        x0_2->v4();
    }
    m1138->sub_00f06e0();
    Owner* x20_1 = m1128;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1118;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1108;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m10f8->sub_0650ee0();
    m1090.sub_0650f40();
    Owner* x20_4 = m1088;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m1010.sub_01aecb0();
    Owner* x20_5 = m1008;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = mff8;
    if (x20_6) {
        x20_6->__release_shared();
    }
    sub_06510e0();
}
}

namespace at_654920 {
struct C_654920;
struct C_654920_1;
struct C_654920_2;
struct C_654920 {
    void sub_001de40();
    void f_654920();
    char _0[0x13f0];
    C_654920_1* m13f0;
    C_654920_2* m13f8;
};
struct C_654920_1 {
    void sub_0657450();
};
struct C_654920_2 {
    void sub_06577a0();
};
void sub_06577a0(void*);
LOCAL void C_654920::f_654920() {
    C_654920_1* x0_1 = m13f0;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_0657450(); }();
        m13f0 = nullptr;
        C_654920_2* x0_2 = m13f8;
        m13f8 = nullptr;
        x0_2->sub_06577a0();
        sub_06577a0(nullptr);
    }
    sub_001de40();
}
}

namespace at_655d80 {
struct C_655d80_0;
struct C_655d80_1;
struct C_655d80_2;
struct C_655d80_0 {
    char _0[0x13f0];
    void* m13f0;
};
struct C_655d80_1 {
    void* m0;
    unsigned long m8;
};
struct C_655d80_2 {
    C_655d80_0* m0;
    Owner* m8;
};
void sub_0650360(void*) noexcept;
void sub_0655e70(void*, void*);
extern char data_16e9eb6;
void f_655d80(C_655d80_2* x0) {
    Owner* x0_1;
    void* x0_3;
    Owner* x19_1;
    C_655d80_0* x20_2;
    C_655d80_1 fr0;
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
        x0_3 = x20_2->m13f0;
        fr0.m0 = &data_16e9eb6;
        fr0.m8 = 11;
        {
        auto c4_ = [&]() INLINE {
            sub_0650360(x19_1);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_0655e70(x0_3, &fr0);
        c4.on = false;
        }
    }
    sub_0650360(x19_1);
}
}

namespace at_655e70 {
struct C_655e70;
struct C_655e70_1;
struct C_655e70_2;
struct C_655e70_3;
struct C_655e70_4;
struct C_655e70_5;
struct C_655e70 {
    unsigned sub_0656030();
    void sub_0656260(void*, void*);
    void f_655e70(C_655e70_5* x1);
    char _0[0x80];
    void* m80;
    void* m88;
    char _90[0x8];
    void* m98;
    void* ma0;
};
struct C_655e70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_655e70_2 {
    virtual void v0();
    virtual void v1();
    virtual C_655e70_1* v2();
    virtual void v3(void*);
    virtual void v4() noexcept;
    virtual void v5() noexcept;
    virtual void v6();
};
struct C_655e70_3 {
    void sub_0656160(void*, void*, void*, void*);
    char _0[0x20];
    C_655e70_2* m20;
    char _28[0x8];
};
struct C_655e70_4 {
    char _0[0x20];
    C_655e70_1* m20;
    char _28[0x8];
};
struct C_655e70_5 {
    void* m0;
    void* m8;
};
void C_655e70::f_655e70(C_655e70_5* x1) {
    C_655e70_1* x0_10;
    C_655e70_2* x0_3;
    C_655e70_2* x0_4p;
    C_655e70_2* x0_6;
    C_655e70_1* x0_8p;
    C_655e70_2* x0_9p;
    C_655e70_3 fr30;
    C_655e70_4 fr0;
    if (sub_0656030() >> 0 & 1) {
        fr30.sub_0656160(m80, m88, x1->m0, x1->m8);
        x0_3 = fr30.m20;
        if (x0_3) {
            {
            auto c15_ = [&]() INLINE {
                C_655e70_2* x0_12pe = fr30.m20;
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
        fr30.sub_0656160(m98, ma0, x1->m0, x1->m8);
        x0_6 = fr30.m20;
        if (x0_6) {
            auto cw_ = [&]() INLINE {
                C_655e70_2* x0_12pe = fr30.m20;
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
                fr0.m20 = (C_655e70_1*)&fr0;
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
            C_655e70_1* x0_14e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_14e) {
                x0_14e->v4();
            } else {
                if (x0_14e) {
                    x0_14e->v5();
                }
            }
            C_655e70_2* x0_12pe = fr30.m20;
            if ((void*)&fr30 == (void*)x0_12pe) {
                x0_12pe->v4();
            } else {
                if (x0_12pe) {
                    x0_12pe->v5();
                }
            }
        };
        Guard<decltype(c16_)> c16{c16_, true};
        sub_0656260(x1, &fr0);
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

namespace at_657160 {
struct C_657160_4;
struct C_657160_5;
struct C_657160_3;
struct C_657160_6;
struct C_657160;
struct C_657160_1;
struct C_657160_2;
struct C_657160_4 {
    void sub_06571f0();
};
struct C_657160_5 {
    void sub_07c5b80(void*);
};
struct C_657160_3 {
};
struct C_657160_6 {
};
struct C_657160 {
    void f_657160();
    char _0[0x40];
    unsigned m40;
    char _44[0x10ac];
    void* m10f0;
    char _10f8[0x18];
    C_657160_3 m1110;
    char _1111[0x2f];
    C_657160_4 m1140;
    char _1141[0x24f];
    C_657160_5 m1390;
    char _1391[0xf];
    C_657160_6 m13a0;
    char _13a1[0x33];
    short m13d4;
    short m13d6;
};
struct C_657160_1 {
    char _0[0x8];
};
struct C_657160_2 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_657160_2 data_1cc6e80;
void C_657160::f_657160() {
    unsigned x8_2;
    C_657160_1 frh;
    m1140.sub_06571f0();
    x8_2 = (unsigned)m13d4;
    if ((int)x8_2 < (int)m13d6) {
        goto L6571dc;
    }
n1:;
    if (m40 >> 31 & 1) {
        goto L6571d0;
    }
L657194:;
    m1390.sub_07c5b80(&m1110);
    put<26, unsigned long, float, float>(&frh, m10f0, (unsigned long)&m13a0, 0.0f, data_1cc6e80.m0);
L6571d0:;
    return;
L6571dc:;
    m13d4 = x8_2 + 1;
    if (!(m40 >> 31 & 1)) {
        goto L657194;
    }
    goto L6571d0;
}
}

namespace at_657e80 {
struct C_657e80_5;
struct C_657e80;
struct C_657e80_1;
struct C_657e80_2;
struct C_657e80_3;
struct C_657e80_4;
struct C_657e80_5 {
    void sub_0655380(unsigned);
};
struct C_657e80 {
    void f_657e80();
    char _0[0x1000];
    C_657e80_4* m1000;
    char _1008[0x128];
    C_657e80_1* m1130;
    char _1138[0x8];
    C_657e80_5 m1140;
};
struct C_657e80_1 {
    char _0[0x68];
    C_657e80_2* m68;
    C_657e80_3* m70;
};
struct C_657e80_2 {
    void sub_0e31610();
};
struct C_657e80_3 {
    void sub_00f0920();
};
struct C_657e80_4 {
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
LOCAL void C_657e80::f_657e80() {
    if (m1000->v23(0) >> 0 & 1) {
        C_657e80_1* x8_3 = m1130;
        C_657e80_2* x0_3 = x8_3->m68;
        C_657e80_3* x20_1 = x8_3->m70;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
        }
        x0_3->sub_0e31610();
        x20_1->sub_00f0920();
        m1140.sub_0655380(8);
    }
}
}

namespace at_657f00 {
struct C_657f00;
struct C_657f00_1;
struct C_657f00_2;
struct C_657f00_3;
struct C_657f00_4;
struct C_657f00_5;
struct C_657f00_6;
struct C_657f00_7;
struct C_657f00 {
    void f_657f00();
    char _0[0x1000];
    C_657f00_1* m1000;
    char _1008[0x8];
    void* m1010;
    Owner* m1018;
    char _1020[0xe0];
    C_657f00_7* m1100;
    char _1108[0x18];
    C_657f00_3* m1120;
    char _1128[0x2a8];
    void* m13d0;
    unsigned char m13d8;
};
struct C_657f00_1 {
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
struct C_657f00_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_657f00_3 {
    char _0[0x58];
    C_657f00_2* m58;
};
struct C_657f00_4 {
    void* m0;
    unsigned long m8;
};
struct C_657f00_5 {
    void* m0;
    Owner* m8;
};
struct C_657f00_6 {
    void* m0;
    unsigned long m8;
};
struct C_657f00_7 {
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
extern char data_16c9fab;
extern char data_16dc7b9;
void C_657f00::f_657f00() {
    C_657f00_1* x0_1;
    C_657f00_2* x0_3;
    C_657f00_2* x0_4;
    C_657f00_3* x19_2;
    Owner* x20_1;
    Owner* x8_2;
    C_657f00_4 fr20;
    C_657f00_5 fr10;
    C_657f00_6 fr0;
    x0_1 = m1000;
    fr10.m0 = m1010;
    x8_2 = m1018;
    fr10.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr10.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr10, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m13d0 = nullptr;
    m13d8 = 1;
    m1100->v21(1);
    x19_2 = m1120;
    fr0.m0 = &data_16c9fab;
    fr0.m8 = 11;
    x0_3 = x19_2->m58;
    if (x0_3) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4ee0(&fr20, &fr0);
        x0_4 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_4->sub_10d4410(&fr20, &fr0);
    }
}
}

namespace at_6585a0 {
struct C_6585a0_4;
struct C_6585a0;
struct C_6585a0_1;
struct C_6585a0_2;
struct C_6585a0_3;
struct C_6585a0_4 {
    void sub_0655380(unsigned);
};
struct C_6585a0 {
    unsigned sub_0660210();
    void f_6585a0();
    char _0[0x1130];
    C_6585a0_1* m1130;
    char _1138[0x8];
    C_6585a0_4 m1140;
};
struct C_6585a0_1 {
    char _0[0x68];
    C_6585a0_2* m68;
    C_6585a0_3* m70;
};
struct C_6585a0_2 {
    void sub_0e317b0();
};
struct C_6585a0_3 {
    void sub_00f0920();
};
LOCAL void C_6585a0::f_6585a0() {
    if (sub_0660210() >> 0 & 1) {
        C_6585a0_1* x8_1 = m1130;
        C_6585a0_2* x0_2 = x8_1->m68;
        C_6585a0_3* x20_1 = x8_1->m70;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
        }
        x0_2->sub_0e317b0();
        x20_1->sub_00f0920();
        m1140.sub_0655380(8);
    }
}
}

namespace at_658ae0 {
struct C_658ae0;
struct C_658ae0_1;
struct C_658ae0_2;
struct C_658ae0_3;
struct C_658ae0 {
    void sub_06607d0();
    void f_658ae0();
};
struct C_658ae0_1 {
    void sub_009b7b0(unsigned);
    void* m0;
    unsigned long m8;
};
struct C_658ae0_2 {
    void sub_009d3b0();
};
struct C_658ae0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_16e2f72;
extern char data_1b50000;
extern C_658ae0_2 data_1ca1d70;
extern C_658ae0_3 data_1cab240;
void C_658ae0::f_658ae0() {
    C_658ae0_1 fr0;
    sub_06607d0();
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1ca1d70.sub_009d3b0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16e2f72;
    fr0.m8 = 19;
    fr0.sub_009b7b0(60);
}
}

namespace at_658ba0 {
struct C_658ba0;
struct C_658ba0_1;
struct C_658ba0_2;
struct C_658ba0_3;
struct C_658ba0 {
    unsigned sub_0660210();
    void f_658ba0();
    char _0[0x1130];
    C_658ba0_3* m1130;
};
struct C_658ba0_1 {
    void sub_0e31e60();
};
struct C_658ba0_2 {
    void sub_00f0920() noexcept;
};
struct C_658ba0_3 {
    void sub_00f0980();
    char _0[0x68];
    C_658ba0_1* m68;
    C_658ba0_2* m70;
};
LOCAL void C_658ba0::f_658ba0() {
    C_658ba0_1* x0_2;
    C_658ba0_2* x20_1;
    C_658ba0_3* x8_1;
    auto cw_ = [&]() INLINE {
        x20_1->sub_00f0920();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (sub_0660210() >> 0 & 1) {
        x8_1 = m1130;
        x0_2 = x8_1->m68;
        x20_1 = x8_1->m70;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
        }
        cw.on = true;
        x0_2->sub_0e31e60();
        cw.on = false;
        x20_1->sub_00f0920();
        m1130->sub_00f0980();
    }
}
}

namespace at_65ac30 {
struct C_65ac30_0 {
    void* m0;
    Owner* m8;
};
void sub_0650360(void*);
void sub_0655380(void*, unsigned);
LOCAL void f_65ac30(C_65ac30_0* x0) {
    Owner* x19_1;
    void* x20_2;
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
        sub_0655380(((char*)x20_2 + 4416), 1);
    }
    sub_0650360(x19_1);
}
}

namespace at_65fb50 {
struct C_65fb50;
struct C_65fb50_2;
struct C_65fb50_1;
struct C_65fb50 {
    unsigned long f_65fb50();
    char _0[0x10];
    Owner* m10;
};
struct C_65fb50_2 {
};
struct C_65fb50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_0650360();
    C_65fb50_2 m8;
};
unsigned long C_65fb50::f_65fb50() {
    C_65fb50_1* x19_1;
    Owner* x0_1 = m10;
    if (x0_1) {
        C_65fb50_1* x0_2 = (C_65fb50_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            void* x8_1 = &x19_1->m8;
            __atomic_fetch_add((unsigned long*)x8_1, 1, __ATOMIC_RELAXED);
            if (!__atomic_fetch_sub((unsigned long*)x8_1, 1, __ATOMIC_ACQ_REL)) {
                x19_1->v2();
                ((Owner*)x19_1)->__release_weak();
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0650360();
    return 3;
}
}

namespace at_65fce0 {
struct C_65fce0_0 {
    void* m0;
    Owner* m8;
};
void sub_0650360(void*) noexcept;
void sub_065fdc0(void*, void*);
LOCAL void f_65fce0(C_65fce0_0* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0650360(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_065fdc0(x21_2, x1);
        cw.on = false;
    }
    sub_0650360(x19_1);
}
}

}
// family 0x0652330 _ZN3per9at_6523308C_6523308f_652330Ev
// family 0x0654920 _ZN3per9at_6549208C_6549208f_654920Ev
// family 0x0655d80 _ZN3per9at_655d808f_655d80EPNS0_10C_655d80_2E
// family 0x0655e70 _ZN3per9at_655e708C_655e708f_655e70EPNS0_10C_655e70_5E
// family 0x0657160 _ZN3per9at_6571608C_6571608f_657160Ev
// family 0x0657e80 _ZN3per9at_657e808C_657e808f_657e80Ev
// family 0x0657f00 _ZN3per9at_657f008C_657f008f_657f00Ev
// family 0x06585a0 _ZN3per9at_6585a08C_6585a08f_6585a0Ev
// family 0x0658ae0 _ZN3per9at_658ae08C_658ae08f_658ae0Ev
// family 0x0658ba0 _ZN3per9at_658ba08C_658ba08f_658ba0Ev
// family 0x065ac30 _ZN3per9at_65ac308f_65ac30EPNS0_10C_65ac30_0E
// family 0x065fb50 _ZN3per9at_65fb508C_65fb508f_65fb50Ev
// family 0x065fce0 _ZN3per9at_65fce08f_65fce0EPNS0_10C_65fce0_0EPv
