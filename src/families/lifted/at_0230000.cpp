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
namespace at_2331f0 {
struct C_2331f0_0;
struct C_2331f0_3;
struct C_2331f0_2;
struct C_2331f0_1;
struct C_2331f0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2331f0_3 {
};
struct C_2331f0_2 {
};
struct C_2331f0_1 {
    void* m0;
    char _8[0xfe8];
    void* mff0;
    char _ff8[0x8];
    C_2331f0_2 m1000;
    char _1001[0x1f];
    C_2331f0_0* m1020;
    char _1028[0x420];
    Owner* m1448;
    char _1450[0x8];
    Owner* m1458;
    char _1460[0x8];
    Owner* m1468;
    C_2331f0_3 m1470;
    char _1471[0x97];
    Owner* m1508;
    char _1510[0x8];
    Owner* m1518;
    char _1520[0x8];
    Owner* m1528;
    char _1530[0x8];
    Owner* m1538;
    char _1540[0x8];
    Owner* m1548;
    char _1550[0x8];
    Owner* m1558;
    char _1560[0x8];
    Owner* m1568;
    char _1570[0x8];
    Owner* m1578;
    char _1580[0x20];
    Owner* m15a0;
};
void sub_0231f50(void*);
void sub_023be40(void*);
extern char data_1b52ef0;
extern char data_1b6c7e8;
void f_2331f0(C_2331f0_1* x0) {
    Owner* x20_1 = x0->m15a0;
    x0->m0 = &data_1b6c7e8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x0->m1578;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x0->m1568;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x0->m1558;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = x0->m1548;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = x0->m1538;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = x0->m1528;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = x0->m1518;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = x0->m1508;
    if (x20_9) {
        x20_9->__release_shared();
    }
    sub_023be40(&x0->m1470);
    Owner* x20_10 = x0->m1468;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = x0->m1458;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = x0->m1448;
    if (x20_12) {
        x20_12->__release_shared();
    }
    C_2331f0_0* x0_2p = x0->m1020;
    x0->mff0 = &data_1b52ef0;
    if ((void*)&x0->m1000 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0231f50(x0);
}
}

namespace at_238040 {
struct C_238040_12;
struct C_238040_11;
struct C_238040;
struct C_238040_1;
struct C_238040_2;
struct C_238040_3;
struct C_238040_4;
struct C_238040_5;
struct C_238040_6;
struct C_238040_7;
struct C_238040_8;
struct C_238040_9;
struct C_238040_10;
struct C_238040_12 {
    void sub_0238810(unsigned);
};
struct C_238040_11 {
};
struct C_238040 {
    void f_238040();
    char _0[0x80];
    C_238040_9* m80;
    char _88[0x1d8];
    C_238040_11 m260;
    char _261[0xd8f];
    C_238040_12 mff0;
    char _ff1[0x44f];
    C_238040_8* m1440;
    char _1448[0xc8];
    C_238040_5* m1510;
    char _1518[0x8];
    C_238040_6* m1520;
    char _1528[0x8];
    C_238040_7* m1530;
    char _1538[0x8];
    C_238040_3* m1540;
    char _1548[0x39];
    unsigned char m1581;
    char _1582[0xa];
    float m158c;
    unsigned short m1590;
    unsigned short m1592;
};
struct C_238040_1 {
    void* m0;
    unsigned long m8;
};
struct C_238040_2 {
    void* m0;
    unsigned long m8;
};
struct C_238040_3 {
    char _0[0x58];
    C_238040_4* m58;
};
struct C_238040_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_238040_5 {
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
    char _8[0x2b0];
    void* m2b8;
};
struct C_238040_6 {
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
struct C_238040_7 {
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
struct C_238040_8 {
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
struct C_238040_9 {
    void sub_0fb68e0(void*);
};
struct C_238040_10 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
extern char data_16d1d3a;
extern char data_16dc7b9;
extern char data_16efe94;
extern C_238040_10 data_1c341f8;
void C_238040::f_238040() {
    C_238040_1 fr10;
    C_238040_2 fr0;
    m1581 = 1;
    C_238040_3* x20_1 = m1540;
    fr0.m0 = &data_16d1d3a;
    fr0.m8 = 4;
    C_238040_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_238040_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    unsigned x9_2 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_3 = x9_2 ^ x9_2 << 11;
    unsigned x9_6 = x9_3 ^ x9_3 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_6;
    unsigned long x8_10 = (unsigned long)x9_6 * 138547333 >> 32;
    unsigned x8_12 = (unsigned)x8_10 + (x9_6 - (unsigned)x8_10 >> 1) >> 4;
    unsigned x8_15 = 60 + x9_6 + (x8_12 - (x8_12 << 5));
    C_238040_5* x0_3 = m1510;
    m158c = 1.0f / (float)(int)(short)x8_15;
    m1592 = x8_15;
    m1590 = 0;
    x0_3->v21(1);
    m1510->m2b8 = &data_16efe94;
    C_238040_6* x0_4 = m1520;
    x0_4->v21(0);
    C_238040_7* x0_5 = m1530;
    x0_5->v21(1);
    C_238040_8* x0_6 = m1440;
    x0_6->v24();
    C_238040_9* x0_7 = m80;
    if (x0_7) {
        x0_7->sub_0fb68e0(&m260);
    }
    mff0.sub_0238810(1);
}
}

namespace at_239620 {
struct C_239620_1;
struct C_239620;
struct C_239620_1 {
    void sub_0238810(unsigned);
};
struct C_239620 {
    void f_239620();
    char _0[0xff0];
    C_239620_1 mff0;
    char _ff1[0x3e3];
    short m13d4;
    short m13d6;
};
void C_239620::f_239620() {
    if ((int)m13d4 < (int)m13d6) {
        return;
    }
    mff0.sub_0238810(2);
}
}

namespace at_239cd0 {
struct C_239cd0_3;
struct C_239cd0;
struct C_239cd0_1;
struct C_239cd0_2;
struct C_239cd0_3 {
    void sub_0238810(unsigned);
};
struct C_239cd0 {
    void f_239cd0();
    char _0[0xff0];
    C_239cd0_3 mff0;
    char _ff1[0x3e3];
    short m13d4;
    short m13d6;
    char _13d8[0x88];
    C_239cd0_1* m1460;
    char _1468[0x8];
    void* m1470;
    Owner* m1478;
};
struct C_239cd0_1 {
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
    virtual unsigned v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_239cd0_2 {
    void* m0;
    Owner* m8;
};
void C_239cd0::f_239cd0() {
    C_239cd0_1* x0_5;
    Owner* x20_1;
    Owner* x8_6;
    C_239cd0_2 fr0;
    if (!(m1460->v20() >> 0 & 1) && m1460->v23(0) >> 0 & 1) {
        x0_5 = m1460;
        fr0.m0 = m1470;
        x8_6 = m1478;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    if ((int)m13d4 >= (int)m13d6) {
        mff0.sub_0238810(1);
    }
}
}

namespace at_239e10 {
struct C_239e10;
struct C_239e10_1;
struct C_239e10_2;
struct C_239e10_3;
struct C_239e10_4;
struct C_239e10_5;
struct C_239e10 {
    void f_239e10();
    char _0[0x1404];
    unsigned m1404;
    float m1408;
    char _140c[0x54];
    C_239e10_1* m1460;
    char _1468[0x68];
    void* m14d0;
    Owner* m14d8;
    char _14e0[0x30];
    C_239e10_2* m1510;
    char _1518[0x8];
    C_239e10_3* m1520;
    char _1528[0x8];
    C_239e10_4* m1530;
};
struct C_239e10_1 {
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
struct C_239e10_2 {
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
struct C_239e10_3 {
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
struct C_239e10_4 {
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
struct C_239e10_5 {
    void* m0;
    Owner* m8;
};
void C_239e10::f_239e10() {
    C_239e10_1* x0_1;
    C_239e10_2* x0_2;
    C_239e10_3* x0_3;
    C_239e10_4* x0_4;
    Owner* x20_1;
    Owner* x8_2;
    C_239e10_5 fr0;
    x0_1 = m1460;
    fr0.m0 = m14d0;
    x8_2 = m14d8;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1404 = 0;
    m1408 = 0.25f;
    x0_2 = m1510;
    x0_2->v21(0);
    x0_3 = m1520;
    x0_3->v21(0);
    x0_4 = m1530;
    x0_4->v21(0);
}
}

namespace at_23a4e0 {
struct C_23a4e0;
struct C_23a4e0_1;
struct C_23a4e0_2;
struct C_23a4e0_3;
struct C_23a4e0 {
    void f_23a4e0();
    C_23a4e0_2* m0;
    Owner* m8;
};
struct C_23a4e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_23a4e0_2 {
    char _0[0x250];
    C_23a4e0_3* m250;
};
struct C_23a4e0_3 {
    void sub_0022df0(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_23a4e0::f_23a4e0() {
    Owner* x0_1 = m8;
    if (x0_1) {
        C_23a4e0_1* x0_2 = (C_23a4e0_1*)x0_1->lock();
        if (x0_2) {
            C_23a4e0_2* x8_1 = m0;
            if (x8_1) {
                C_23a4e0_3* x0_3 = x8_1->m250;
                if (x0_3 && x0_3->m78 != 4) {
                    x0_3->sub_0022df0(nullptr);
                }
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

namespace at_23a980 {
struct C_23a980;
struct C_23a980_1;
struct C_23a980_2;
struct C_23a980 {
    void f_23a980(void* x1, void* x2);
    C_23a980_2* m0;
    Owner* m8;
};
struct C_23a980_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_23a980_2 {
    void sub_0238550(void*, void*);
};
void C_23a980::f_23a980(void* x1, void* x2) {
    Owner* x0_1;
    C_23a980_1* x0_2;
    C_23a980_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_23a980_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0238550(x1, x2);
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

namespace at_23abb0 {
struct C_23abb0;
struct C_23abb0_1;
struct C_23abb0 {
    Two f_23abb0(void* x1, void* x2);
    C_23abb0_1* m0;
    Owner* m8;
};
struct C_23abb0_1 {
    Two sub_02381b0(void*, void*);
};
Two C_23abb0::f_23abb0(void* x1, void* x2) {
    Owner* x0_1;
    Owner* x0_2;
    C_23abb0_1* x0_3;
    Two x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        new ((void*)&x20_2) Two(x0_3->sub_02381b0(x1, x2));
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

namespace at_23b400 {
struct Own;
struct C_23b400;
struct C_23b400_2;
struct C_23b400_1;
struct C_23b400 {
    unsigned f_23b400(void* x1);
    void* m0;
};
struct C_23b400_2 {
};
struct C_23b400_1 {
    char _0[0xff0];
    C_23b400_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x583];
    unsigned char m1581;
};
bool sub_0232420(void*, void*);
void sub_0238810(void*, unsigned) noexcept;
unsigned C_23b400::f_23b400(void* x1) {
    bool x0_4;
    C_23b400_1* x20_2;
    unsigned x20_3;
    {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x20_2 = (C_23b400_1*)x20_2_s.get();
    if (!isAlive<Own, 0>(x20_2_s)) {
L23b4e8:;
        x20_3 = 0;
    } else {
        x0_4 = sub_0232420(x20_2, x1);
        if (x0_4) {
            if (x20_2->m1581 != 0 && x20_2->mffd - 3 >= 2u) {
                sub_0238810(&x20_2->mff0, 3);
            }
            x20_3 = 1;
        } else {
            goto L23b4e8;
        }
    }
    }
    return x20_3;
}
}

}
// family 0x02331f0 _ZN3per9at_2331f08f_2331f0EPNS0_10C_2331f0_1E
// family 0x0238040 _ZN3per9at_2380408C_2380408f_238040Ev
// family 0x0239620 _ZN3per9at_2396208C_2396208f_239620Ev
// family 0x0239cd0 _ZN3per9at_239cd08C_239cd08f_239cd0Ev
// family 0x0239e10 _ZN3per9at_239e108C_239e108f_239e10Ev
// family 0x023a4e0 _ZN3per9at_23a4e08C_23a4e08f_23a4e0Ev
// family 0x023a980 _ZN3per9at_23a9808C_23a9808f_23a980EPvS2_
// family 0x023abb0 _ZN3per9at_23abb08C_23abb08f_23abb0EPvS2_
// family 0x023b400 _ZN3per9at_23b4008C_23b4008f_23b400EPv
