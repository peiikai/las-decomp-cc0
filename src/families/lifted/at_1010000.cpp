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
namespace at_1010010 {
struct C_1010010;
struct C_1010010_1;
struct C_1010010 {
    C_1010010_1 f_1010010();
    char _0[0x40];
    void* m40;
    Owner* m48;
};
struct C_1010010_1 {
    C_1010010_1() {}
    C_1010010_1(const C_1010010_1&);
    void* m0;
    Owner* m8;
};
C_1010010_1 C_1010010::f_1010010() {
    C_1010010_1 result;
    result.m0 = m40;
    Owner* x9_2 = m48;
    result.m8 = x9_2;
    if (x9_2) {
        x9_2->__add_weak();
    }
    return result;
}
}

namespace at_1010070 {
struct C_1010070;
struct C_1010070_1;
struct C_1010070 {
    void f_1010070(C_1010070_1* x1);
    char _0[0x8];
    unsigned m8;
};
struct C_1010070_1 {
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
    virtual void v17(unsigned);
};
void C_1010070::f_1010070(C_1010070_1* x1) {
    x1->v17(m8);
}
}

namespace at_1010090 {
struct C_1010090;
struct C_1010090_1;
struct C_1010090 {
    void f_1010090(C_1010090_1* x1);
    char _0[0x8];
    unsigned m8;
};
struct C_1010090_1 {
    void sub_0fd6b20(unsigned);
};
void C_1010090::f_1010090(C_1010090_1* x1) {
    x1->sub_0fd6b20(m8);
}
}

namespace at_10104f0 {
struct C_10104f0;
struct C_10104f0_1;
struct C_10104f0 {
    void f_10104f0(C_10104f0_1* x1);
    char _0[0x8];
    void* m8;
};
struct C_10104f0_1 {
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
    virtual void v18(void*);
};
void C_10104f0::f_10104f0(C_10104f0_1* x1) {
    x1->v18(m8);
}
}

namespace at_1010520 {
struct C_1010520;
struct C_1010520_1;
struct C_1010520 {
    void f_1010520(C_1010520_1* x1);
    char _0[0x8];
    void* m8;
};
struct C_1010520_1 {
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
    virtual void v19(void*);
};
void C_1010520::f_1010520(C_1010520_1* x1) {
    x1->v19(m8);
}
}

namespace at_1011570 {
struct C_1011570_2;
struct C_1011570_3;
struct C_1011570;
struct C_1011570_1;
struct C_1011570_2 {
    void sub_100f660() noexcept;
    void sub_10116e0() noexcept;
    void sub_1011810() noexcept;
};
struct C_1011570_3 {
    void sub_1011630() noexcept;
};
struct TC_1011570 {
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
};
struct C_1011570 {
    void f_1011570() noexcept;
    void* m0;
    C_1011570_2 m8;
    char _9[0x17];
    C_1011570_3 m20;
    char _21[0x27];
    C_1011570_1* m48;
};
struct C_1011570_1 {
    void sub_10117b0() noexcept;
};
extern char data_1c466c0;
void C_1011570::f_1011570() noexcept {
    C_1011570_1* x21_1;
    m0 = &data_1c466c0;
    m8.sub_100f660();
    auto cw_ = [&]() INLINE {
        m48->sub_10117b0();
        m20.sub_1011630();
        m8.sub_1011810();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    ((TC_1011570*)this)->v11();
    cw.on = false;
    x21_1 = m48;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    m20.sub_1011630();
    m8.sub_10116e0();
}
}

namespace at_1016d50 {
struct C_1016d50_3;
struct C_1016d50_2;
struct C_1016d50;
struct C_1016d50_1;
struct C_1016d50_3 {
};
struct C_1016d50_2 {
};
struct C_1016d50 {
    void f_1016d50();
    C_1016d50* m0;
    char _8[0x18];
    C_1016d50_2 m20;
    char _21[0x1f];
    C_1016d50_1* m40;
    char _48[0x8];
    C_1016d50_3 m50;
};
struct C_1016d50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void lib__ZNSt3__16futureIvED1Ev(void*) __asm__("_ZNSt3__16futureIvED1Ev");
void lib_operator_delete(void*) __asm__("operator delete");
void C_1016d50::f_1016d50() {
    C_1016d50* x19_1 = this;
    while (x19_1) {
        C_1016d50* x20_1 = x19_1;
        x19_1 = x19_1->m0;
        lib__ZNSt3__16futureIvED1Ev(&x20_1->m50);
        C_1016d50_1* x0_1p = x20_1->m40;
        if ((void*)&x20_1->m20 == (void*)x0_1p) {
            x0_1p->v4();
        } else {
            if (x0_1p) {
                x0_1p->v5();
            }
        }
        ::operator delete(x20_1);
    }
}
}

namespace at_1017aa0 {
struct C_1017aa0;
struct C_1017aa0_1;
struct C_1017aa0_2;
struct C_1017aa0 {
    void f_1017aa0();
    C_1017aa0_1* m0;
    C_1017aa0_1* m8;
};
struct C_1017aa0_1 {
    char _0[0x30];
    C_1017aa0_2* m30;
    char _38[0x8];
};
struct C_1017aa0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_1017aa0::f_1017aa0() {
    C_1017aa0_1* x20_1 = m0;
    if (x20_1) {
        C_1017aa0_1* x21_1 = m8;
        while (x21_1 != x20_1) {
            C_1017aa0_2* x0_1 = x21_1[-1].m30;
            C_1017aa0_2* x8_1 = (C_1017aa0_2*)((char*)x21_1 - 48);
            x21_1 = x21_1 - 1;
            if (x0_1 == x8_1) {
                x0_1->v4();
            } else {
                if (x0_1) {
                    x0_1->v5();
                }
            }
        }
        C_1017aa0_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_1017c60 {
struct C_1017c60_4;
struct C_1017c60_5;
struct C_1017c60_3;
struct C_1017c60_2;
struct C_1017c60;
struct C_1017c60_1;
struct C_1017c60_6;
struct C_1017c60_4 {
    void sub_11471a0(void*);
};
struct C_1017c60_5 {
    void sub_0fe23d0();
};
struct C_1017c60_3 {
    void sub_1144ab0(void*);
};
struct C_1017c60_2 {
};
struct C_1017c60 {
    void sub_1017d30();
    void sub_1017d70();
    void sub_1017dd0();
    void sub_1017e50();
    void sub_1017ed0();
    void f_1017c60();
    C_1017c60_1* m0;
    char _8[0x10];
    C_1017c60_2 m18;
    char _19[0x3017];
    C_1017c60_3 m3030;
    char _3031[0x2027];
    C_1017c60_4 m5058;
    char _5059[0x627];
    void* m5680;
    void* m5688;
    char _5690[0x2a10];
    C_1017c60_5 m80a0;
    char _80a1[0x7f];
    void* m8120;
    char _8128[0x38];
    C_1017c60_6* m8160;
};
struct C_1017c60_1 {
    void sub_11485a0();
};
struct C_1017c60_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
void sub_1148470();
void C_1017c60::f_1017c60() {
    m8160->v6(m5680);
    m8160->v6(m5688);
    m5058.sub_11471a0(m0);
    m8160->v6(m8120);
    m80a0.sub_0fe23d0();
    sub_1017d30();
    sub_1017d70();
    sub_1017dd0();
    sub_1017e50();
    sub_1017ed0();
    m3030.sub_1144ab0(m0);
    C_1017c60_1* x0_12p = m0;
    if ((void*)x0_12p == (void*)&m18) {
        x0_12p->sub_11485a0();
        m0 = nullptr;
    }
    sub_1148470();
}
}

namespace at_1017d30 {
struct C_1017d30_1;
struct C_1017d30_2;
struct C_1017d30_3;
struct C_1017d30;
struct C_1017d30_1 {
    void sub_1024140();
};
struct C_1017d30_2 {
    void sub_1024140();
};
struct C_1017d30_3 {
    void sub_1024140();
};
struct C_1017d30 {
    void f_1017d30();
    char _0[0x7950];
    C_1017d30_1 m7950;
    char _7951[0x137];
    C_1017d30_2 m7a88;
    char _7a89[0x137];
    C_1017d30_3 m7bc0;
};
void C_1017d30::f_1017d30() {
    m7950.sub_1024140();
    m7a88.sub_1024140();
    m7bc0.sub_1024140();
}
}

namespace at_1017d70 {
struct C_1017d70_1;
struct C_1017d70_2;
struct C_1017d70_3;
struct C_1017d70_4;
struct C_1017d70_5;
struct C_1017d70_6;
struct C_1017d70;
struct C_1017d70_1 {
    void sub_0fe0c80();
};
struct C_1017d70_2 {
    void sub_0fe0c80();
};
struct C_1017d70_3 {
    void sub_0fe0c80();
};
struct C_1017d70_4 {
    void sub_0fe0c80();
};
struct C_1017d70_5 {
    void sub_0fe0c80();
};
struct C_1017d70_6 {
    void sub_0fe0c80();
};
struct C_1017d70 {
    void f_1017d70();
    char _0[0x6e70];
    C_1017d70_1 m6e70;
    char _6e71[0x1cf];
    C_1017d70_2 m7040;
    char _7041[0x1cf];
    C_1017d70_3 m7210;
    char _7211[0x1cf];
    C_1017d70_4 m73e0;
    char _73e1[0x1cf];
    C_1017d70_5 m75b0;
    char _75b1[0x1cf];
    C_1017d70_6 m7780;
};
void C_1017d70::f_1017d70() {
    m6e70.sub_0fe0c80();
    m7040.sub_0fe0c80();
    m7210.sub_0fe0c80();
    m73e0.sub_0fe0c80();
    m75b0.sub_0fe0c80();
    m7780.sub_0fe0c80();
}
}

namespace at_1017dd0 {
struct C_1017dd0;
struct C_1017dd0_1;
struct C_1017dd0 {
    void f_1017dd0();
    void* m0;
    char _8[0x5698];
    unsigned long m56a0;
    char _56a8[0x17a8];
    unsigned m6e50;
    char _6e54[0x130c];
    C_1017dd0_1* m8160;
};
struct C_1017dd0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned long);
};
void sub_1147550(unsigned long, void*);
void C_1017dd0::f_1017dd0() {
    if ((int)m6e50 >= 1) {
        unsigned long x22_1 = 0;
        do {
            sub_1147550((unsigned long)((unsigned long)((char*)m56a0 + x22_1 * 88)), m0);
            x22_1 = x22_1 + 1;
        } while ((long)x22_1 < (long)(int)m6e50);
    }
    m8160->v6(m56a0);
}
}

namespace at_1017e50 {
struct C_1017e50;
struct C_1017e50_1;
struct C_1017e50 {
    void f_1017e50();
    void* m0;
    char _8[0x5690];
    unsigned long m5698;
    char _56a0[0x17b0];
    unsigned m6e50;
    char _6e54[0x130c];
    C_1017e50_1* m8160;
};
struct C_1017e50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned long);
};
void sub_1147460(unsigned long, void*);
void C_1017e50::f_1017e50() {
    if ((int)m6e50 >= 1) {
        unsigned long x22_1 = 0;
        do {
            sub_1147460((unsigned long)((unsigned long)((char*)m5698 + x22_1 * 88)), m0);
            x22_1 = x22_1 + 1;
        } while ((long)x22_1 < (long)(int)m6e50);
    }
    m8160->v6(m5698);
}
}

namespace at_1017ed0 {
struct C_1017ed0;
struct C_1017ed0_1;
struct C_1017ed0 {
    void f_1017ed0();
    void* m0;
    char _8[0x5688];
    unsigned long m5690;
    char _5698[0x17b8];
    unsigned m6e50;
    char _6e54[0x130c];
    C_1017ed0_1* m8160;
};
struct C_1017ed0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned long);
};
void sub_1147460(unsigned long, void*);
void C_1017ed0::f_1017ed0() {
    if ((int)m6e50 >= 1) {
        unsigned long x22_1 = 0;
        do {
            sub_1147460((unsigned long)((unsigned long)((char*)m5690 + x22_1 * 88)), m0);
            x22_1 = x22_1 + 1;
        } while ((long)x22_1 < (long)(int)m6e50);
    }
    m8160->v6(m5690);
}
}

namespace at_1019c00 {
struct C_1019c00_1;
struct C_1019c00;
struct C_1019c00_1 {
};
struct C_1019c00 {
    void f_1019c00();
    char _0[0x8];
    void* m8;
    C_1019c00_1 m10;
};
void lib__ZN2nn2vi10InitializeEv(void*) __asm__("_ZN2nn2vi10InitializeEv");
void lib__ZN2nn2vi11CreateLayerEPPNS0_5LayerEPNS0_7DisplayE(void*, void*) __asm__("_ZN2nn2vi11CreateLayerEPPNS0_5LayerEPNS0_7DisplayE");
void lib__ZN2nn2vi18OpenDefaultDisplayEPPNS0_7DisplayE(void*) __asm__("_ZN2nn2vi18OpenDefaultDisplayEPPNS0_7DisplayE");
void C_1019c00::f_1019c00() {
    lib__ZN2nn2vi10InitializeEv(this);
    lib__ZN2nn2vi18OpenDefaultDisplayEPPNS0_7DisplayE(&m8);
    lib__ZN2nn2vi11CreateLayerEPPNS0_5LayerEPNS0_7DisplayE(&m10, m8);
}
}

namespace at_1019c30 {
struct C_1019c30;
struct C_1019c30_1;
struct C_1019c30_2;
struct C_1019c30_3;
struct C_1019c30 {
    void sub_101d4d0();
    void sub_101d520();
    void sub_101d640();
    void sub_101d760();
    void sub_101d880(void*);
    void sub_101d9d0(void*);
    void sub_101dac0();
    void sub_101dba0(void*);
    void sub_101dcc0();
    void f_1019c30(C_1019c30_2* x1);
    C_1019c30_3* m0;
    char _8[0x6e20];
    unsigned m6e28;
    unsigned m6e2c;
};
struct C_1019c30_1 {
    void sub_113ded0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_1019c30_2 {
    unsigned m0;
    unsigned m4;
    char _8[0x78];
    unsigned m80;
};
struct C_1019c30_3 {
    void sub_11484d0(void*);
};
void sub_1148460();
void C_1019c30::f_1019c30(C_1019c30_2* x1) {
    C_1019c30_1 fr0;
    sub_1148460();
    fr0.m30 = nullptr;
    fr0.m38 = nullptr;
    fr0.m20 = nullptr;
    fr0.m28 = nullptr;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr0.sub_113ded0();
    *(unsigned*)((char*)&fr0 + 4) = 0;
    *(unsigned char*)&fr0 = x1->m80;
    m0->sub_11484d0(&fr0);
    m6e28 = x1->m0;
    m6e2c = x1->m4;
    sub_101d4d0();
    sub_101d520();
    sub_101d640();
    sub_101d760();
    sub_101d880(x1);
    sub_101d9d0(x1);
    sub_101dac0();
    sub_101dba0(x1);
    sub_101dcc0();
}
}

namespace at_1019f20 {
struct C_1019f20;
struct C_1019f20_1;
struct C_1019f20_2;
struct C_1019f20_3;
struct C_1019f20 {
    void f_1019f20(unsigned p1) noexcept;
    C_1019f20_3* m0;
    char _8[0x8120];
    unsigned m8128;
};
struct C_1019f20_1 {
    unsigned m0;
};
struct C_1019f20_2 {
    void* m0;
};
struct C_1019f20_3 {
    void* m0;
};
extern C_1019f20_2 data_1cd7448;
void C_1019f20::f_1019f20(unsigned p1) noexcept {
    unsigned frc_; C_1019f20_1& frc = *(C_1019f20_1*)&frc_;
    void* x0_1 = m0->m0;
    void* x8_3 = data_1cd7448.m0;
    ((void (*)(unsigned long, unsigned, unsigned long))x8_3)((unsigned long)x0_1, 26, (unsigned long)&frc);
    unsigned x8_4 = frc.m0;
    m8128 = p1 + x8_4 - 1 & -x8_4;
}
}

namespace at_101d490 {
struct C_101d490;
struct C_101d490_1;
struct C_101d490_2;
struct C_101d490 {
    void f_101d490() noexcept;
    char _0[0x18];
    void* m18;
    C_101d490_1* m20;
};
struct C_101d490_1 {
    char _0[0x8160];
    C_101d490_2* m8160;
};
struct C_101d490_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*);
};
void C_101d490::f_101d490() noexcept {
    m20->m8160->v6(m18);
}
}

namespace at_101d880 {
struct C_101d880_2;
struct C_101d880_3;
struct C_101d880_4;
struct C_101d880_5;
struct C_101d880_6;
struct C_101d880_7;
struct C_101d880;
struct C_101d880_1;
struct C_101d880_2 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880_3 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880_4 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880_5 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880_6 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880_7 {
    void sub_0fe0cf0(unsigned long, unsigned, void*, void*);
    void sub_1148a50(void*);
};
struct C_101d880 {
    void f_101d880(C_101d880_1* x1);
    void* m0;
    char _8[0x6e68];
    C_101d880_2 m6e70;
    char _6e71[0x1cf];
    C_101d880_3 m7040;
    char _7041[0x1cf];
    C_101d880_4 m7210;
    char _7211[0x1cf];
    C_101d880_5 m73e0;
    char _73e1[0x1cf];
    C_101d880_6 m75b0;
    char _75b1[0x1cf];
    C_101d880_7 m7780;
    char _7781[0x9df];
    void* m8160;
};
struct C_101d880_1 {
    char _0[0x10];
    int m10;
    char _14[0x4];
    int m18;
    char _1c[0x4];
    int m20;
    char _24[0x4];
    int m28;
    char _2c[0x4];
    int m30;
    char _34[0x4];
    int m38;
};
extern char data_16b8b38;
extern char data_16cbd3b;
extern char data_16cf1c1;
extern char data_16d7950;
extern char data_16db0e1;
extern char data_16e7318;
void C_101d880::f_101d880(C_101d880_1* x1) {
    m6e70.sub_0fe0cf0((long)x1->m10, 18, m0, m8160);
    m6e70.sub_1148a50(&data_16b8b38);
    m7040.sub_0fe0cf0((long)x1->m18, 161, m0, m8160);
    m7040.sub_1148a50(&data_16d7950);
    m7210.sub_0fe0cf0((long)x1->m20, 34, m0, m8160);
    m7210.sub_1148a50(&data_16cbd3b);
    m73e0.sub_0fe0cf0((long)x1->m28, 100, m0, m8160);
    m73e0.sub_1148a50(&data_16cf1c1);
    m75b0.sub_0fe0cf0((long)x1->m30, 36, m0, m8160);
    m75b0.sub_1148a50(&data_16db0e1);
    m7780.sub_0fe0cf0((long)x1->m38, 228, m0, m8160);
    m7780.sub_1148a50(&data_16e7318);
}
}

namespace at_101dcc0 {
struct C_101dcc0_1;
struct C_101dcc0;
struct C_101dcc0_2;
struct C_101dcc0_1 {
    void sub_1147240(void*, unsigned);
    void sub_11472e0(void*, unsigned);
};
struct C_101dcc0 {
    void f_101dcc0();
    char _0[0x5058];
    C_101dcc0_1 m5058;
    char _5059[0x627];
    void* m5680;
    void* m5688;
    char _5690[0x17c4];
    int m6e54;
    char _6e58[0x1308];
    C_101dcc0_2* m8160;
};
struct C_101dcc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4(unsigned long, unsigned);
};
void C_101dcc0::f_101dcc0() {
    unsigned long x20_1 = (long)m6e54;
    unsigned long x21_1 = x20_1 << 3;
    m5680 = m8160->v4(x21_1, 8);
    void* x0_4 = m8160->v4(x21_1, 8);
    void* x1_3 = m5680;
    m5688 = x0_4;
    m5058.sub_1147240(x1_3, (unsigned)x20_1);
    m5058.sub_11472e0(m5688, (unsigned)x20_1);
}
}

}
// family 0x1010010 _ZN3per10at_10100109C_10100109f_1010010Ev
// family 0x1010070 _ZN3per10at_10100709C_10100709f_1010070EPNS0_11C_1010070_1E
// family 0x1010090 _ZN3per10at_10100909C_10100909f_1010090EPNS0_11C_1010090_1E
// family 0x10104f0 _ZN3per10at_10104f09C_10104f09f_10104f0EPNS0_11C_10104f0_1E
// family 0x1010520 _ZN3per10at_10105209C_10105209f_1010520EPNS0_11C_1010520_1E
// family 0x1011570 _ZN3per10at_10115709C_10115709f_1011570Ev
// family 0x1016d50 _ZN3per10at_1016d509C_1016d509f_1016d50Ev
// family 0x1017aa0 _ZN3per10at_1017aa09C_1017aa09f_1017aa0Ev
// family 0x1017c60 _ZN3per10at_1017c609C_1017c609f_1017c60Ev
// family 0x1017d30 _ZN3per10at_1017d309C_1017d309f_1017d30Ev
// family 0x1017d70 _ZN3per10at_1017d709C_1017d709f_1017d70Ev
// family 0x1017dd0 _ZN3per10at_1017dd09C_1017dd09f_1017dd0Ev
// family 0x1017e50 _ZN3per10at_1017e509C_1017e509f_1017e50Ev
// family 0x1017ed0 _ZN3per10at_1017ed09C_1017ed09f_1017ed0Ev
// family 0x1019c00 _ZN3per10at_1019c009C_1019c009f_1019c00Ev
// family 0x1019c30 _ZN3per10at_1019c309C_1019c309f_1019c30EPNS0_11C_1019c30_2E
// family 0x1019f20 _ZN3per10at_1019f209C_1019f209f_1019f20Ej
// family 0x101d490 _ZN3per10at_101d4909C_101d4909f_101d490Ev
// family 0x101d880 _ZN3per10at_101d8809C_101d8809f_101d880EPNS0_11C_101d880_1E
// family 0x101dcc0 _ZN3per10at_101dcc09C_101dcc09f_101dcc0Ev
