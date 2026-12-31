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
namespace at_5e1f00 {
struct C_5e1f00;
struct C_5e1f00_1;
struct C_5e1f00_2;
struct C_5e1f00 {
    void f_5e1f00();
    char _0[0x8];
    C_5e1f00_1* m8;
};
struct C_5e1f00_1 {
    char _0[0x1be8];
    C_5e1f00_2* m1be8;
};
struct C_5e1f00_2 {
    void sub_05e1f10();
};
void C_5e1f00::f_5e1f00() {
    m8->m1be8->sub_05e1f10();
}
}

namespace at_5e1f10 {
struct C_5e1f10;
struct C_5e1f10_1;
struct C_5e1f10 {
    void sub_05db5f0(void*, unsigned);
    void f_5e1f10() noexcept;
};
struct C_5e1f10_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c2399;
void C_5e1f10::f_5e1f10() noexcept {
    C_5e1f10_1 fr0;
    fr0.m0 = &data_16c2399;
    fr0.m8 = 13;
    sub_05db5f0(&fr0, 0);
}
}

namespace at_5e2130 {
struct C_5e2130;
struct C_5e2130_1;
struct C_5e2130_2;
struct C_5e2130 {
    void sub_05f06a0(unsigned, void*);
    void f_5e2130();
};
struct C_5e2130_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_5e2130_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_5e2130_1* m20;
    char _28[0x8];
};
extern char data_1ba13d0;
void C_5e2130::f_5e2130() {
    C_5e2130_1* x0_1p;
    C_5e2130_2 fr0;
    fr0.m0 = &data_1ba13d0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_5e2130_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_5e2130_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_05f06a0(35, &fr0);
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

namespace at_5e8270 {
struct C_5e8270_0;
struct C_5e8270_1;
struct C_5e8270_2;
struct C_5e8270_0 {
    char _0[0x1310];
    C_5e8270_1* m1310;
};
struct C_5e8270_1 {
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
struct C_5e8270_2 {
    C_5e8270_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5e8270(C_5e8270_2* x0) {
    Owner* x19_1;
    C_5e8270_0* x20_2;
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
        C_5e8270_1* x0_3 = x20_2->m1310;
        x0_3->v21(0);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5e8450 {
struct C_5e8450_0;
struct C_5e8450_1;
struct C_5e8450_2;
struct C_5e8450_0 {
    char _0[0x1310];
    C_5e8450_1* m1310;
};
struct C_5e8450_1 {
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
struct C_5e8450_2 {
    C_5e8450_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5e8450(C_5e8450_2* x0) {
    Owner* x19_1;
    C_5e8450_0* x20_2;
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
        C_5e8450_1* x0_3 = x20_2->m1310;
        x0_3->v21(1);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5e8630 {
struct C_5e8630_0;
struct C_5e8630_1;
struct C_5e8630_2;
struct C_5e8630_0 {
    char _0[0x1300];
    C_5e8630_1* m1300;
};
struct C_5e8630_1 {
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
struct C_5e8630_2 {
    C_5e8630_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5e8630(C_5e8630_2* x0) {
    Owner* x19_1;
    C_5e8630_0* x20_2;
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
        C_5e8630_1* x0_3 = x20_2->m1300;
        x0_3->v21(0);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5e8810 {
struct C_5e8810_0;
struct C_5e8810_1;
struct C_5e8810_2;
struct C_5e8810_0 {
    char _0[0x1300];
    C_5e8810_1* m1300;
};
struct C_5e8810_1 {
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
struct C_5e8810_2 {
    C_5e8810_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5e8810(C_5e8810_2* x0) {
    Owner* x19_1;
    C_5e8810_0* x20_2;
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
        C_5e8810_1* x0_3 = x20_2->m1300;
        x0_3->v21(1);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5e8bb0 {
struct C_5e8bb0;
struct C_5e8bb0_1;
struct C_5e8bb0 {
    void sub_05e8bf0(void*);
    void f_5e8bb0();
    char _0[0x1a70];
    void* m1a70;
    C_5e8bb0_1* m1a78;
};
struct C_5e8bb0_1 {
    void sub_05e12f0();
};
LOCAL void C_5e8bb0::f_5e8bb0() {
    sub_05e8bf0(&m1a70);
    C_5e8bb0_1* x0_1 = m1a78;
    m1a70 = nullptr;
    m1a78 = nullptr;
    x0_1->sub_05e12f0();
}
}

namespace at_5e9a50 {
struct C_5e9a50;
struct C_5e9a50_1;
struct C_5e9a50 {
    void sub_05e8bf0(void*);
    void f_5e9a50();
    char _0[0x1a60];
    void* m1a60;
    C_5e9a50_1* m1a68;
};
struct C_5e9a50_1 {
    void sub_05e12f0();
};
LOCAL void C_5e9a50::f_5e9a50() {
    sub_05e8bf0(&m1a60);
    C_5e9a50_1* x0_1 = m1a68;
    m1a60 = nullptr;
    m1a68 = nullptr;
    x0_1->sub_05e12f0();
}
}

namespace at_5e9f70 {
struct C_5e9f70_0 {
    void* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05ea030(void*, unsigned, unsigned);
LOCAL void f_5e9f70(C_5e9f70_0* x0) {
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
        sub_05ea030(x20_2, 2, 0);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ea2a0 {
struct C_5ea2a0_0 {
    void* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05ea030(void*, unsigned, unsigned);
LOCAL void f_5ea2a0(C_5ea2a0_0* x0) {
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
        sub_05ea030(x20_2, 1, 0);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ea470 {
struct C_5ea470_0 {
    void* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05ea030(void*, unsigned, unsigned);
LOCAL void f_5ea470(C_5ea470_0* x0) {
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
        sub_05ea030(x20_2, 0, 0);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ea700 {
struct C_5ea700_5;
struct C_5ea700;
struct C_5ea700_1;
struct C_5ea700_2;
struct C_5ea700_3;
struct C_5ea700_4;
struct C_5ea700_5 {
    void sub_07cbe20(void*);
};
struct C_5ea700 {
    void f_5ea700(C_5ea700_4* x1);
    char _0[0x10];
    C_5ea700_5 m10;
    char _11[0x137];
    void* m148;
    Owner* m150;
    void* m158;
    C_5ea700_3* m160;
};
struct C_5ea700_1 {
    void* m0;
    Owner* m8;
};
struct C_5ea700_2 {
    void* m0;
    C_5ea700_3* m8;
};
struct C_5ea700_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_5ea700_4 {
    void* m0;
    C_5ea700_1* m8;
    C_5ea700_2* m10;
};
void C_5ea700::f_5ea700(C_5ea700_4* x1) {
    m10.sub_07cbe20(x1->m0);
    C_5ea700_1* x8_1 = x1->m8;
    void* x9_1 = x8_1->m0;
    Owner* x8_2 = x8_1->m8;
    if (x8_2) {
        x8_2->__add_shared();
    }
    Owner* x21_1 = m150;
    m148 = x9_1;
    m150 = x8_2;
    if (x21_1) {
        x21_1->__release_shared();
    }
    C_5ea700_2* x8_4 = x1->m10;
    void* x9_3 = x8_4->m0;
    C_5ea700_3* x8_5 = x8_4->m8;
    if (x8_5) {
        ((Owner*)x8_5)->__add_shared();
    }
    C_5ea700_3* x20_2 = m160;
    m158 = x9_3;
    m160 = x8_5;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_5ea800 {
struct C_5ea800;
struct C_5ea800_1;
struct C_5ea800_2;
struct C_5ea800 {
    void sub_05ea890(void*, void*);
    void f_5ea800(C_5ea800_2* x1, void* x2);
    char _0[0x50];
    void* m50;
    Owner* m58;
};
struct C_5ea800_1 {
    void* m0;
    Owner* m8;
};
struct C_5ea800_2 {
    void* m0;
    C_5ea800_1* m8;
};
void C_5ea800::f_5ea800(C_5ea800_2* x1, void* x2) {
    sub_05ea890(x1->m0, x2);
    C_5ea800_1* x8_1 = x1->m8;
    void* x9_1 = x8_1->m0;
    Owner* x8_2 = x8_1->m8;
    if (x8_2) {
        x8_2->__add_shared();
    }
    m50 = x9_1;
    Owner* x20_2 = m58;
    m58 = x8_2;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_5ea9c0 {
struct C_5ea9c0;
struct C_5ea9c0_1;
struct C_5ea9c0_2;
struct C_5ea9c0_3;
struct C_5ea9c0 {
    void f_5ea9c0(C_5ea9c0_1* x1, C_5ea9c0_2* x2, C_5ea9c0_3* x3);
    void* m0;
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    void* m38;
    void* m40;
    unsigned m48;
    char _4c[0x4];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    unsigned short m70;
};
struct C_5ea9c0_1 {
    void* m0;
    Owner* m8;
};
struct C_5ea9c0_2 {
    void* m0;
    Owner* m8;
};
struct C_5ea9c0_3 {
    void* m0;
    Owner* m8;
};
extern char data_1b51778;
void C_5ea9c0::f_5ea9c0(C_5ea9c0_1* x1, C_5ea9c0_2* x2, C_5ea9c0_3* x3) {
    m0 = &data_1b51778;
    m8 = x1->m0;
    Owner* x8_4 = x1->m8;
    m10 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    m18 = x2->m0;
    Owner* x8_7 = x2->m8;
    m20 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    m28 = x3->m0;
    Owner* x8_10 = x3->m8;
    m30 = x8_10;
    if (x8_10) {
        x8_10->__add_shared();
    }
    m38 = nullptr;
    m48 = 0;
    m40 = nullptr;
    m50 = nullptr;
    m60 = nullptr;
    m68 = nullptr;
    m70 = 0;
    m58 = nullptr;
    *(unsigned char*)((char*)this + 112) = (void*)x2->m0 == (void*)x3->m0;
}
}

namespace at_5eab80 {
struct C_5eab80_0;
struct C_5eab80_1;
struct C_5eab80_0 {
    char _0[0x1330];
    unsigned char m1330;
    char _1331[0x45f];
    unsigned char m1790;
};
struct C_5eab80_1 {
    C_5eab80_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5eab80(C_5eab80_1* x0, unsigned char p1, unsigned p2) {
    Owner* x19_1;
    C_5eab80_0* x22_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        x22_2->m1790 = (x22_2->m1330 == 1 && p1 == 6 ? 8 : p2);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ebc30 {
struct C_5ebc30;
struct C_5ebc30_1;
struct C_5ebc30_2;
struct C_5ebc30 {
    void sub_05ec550(void*);
    void f_5ebc30();
};
struct C_5ebc30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_5ebc30_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_5ebc30_1* m20;
    char _28[0x8];
};
extern char data_1ba0ae0;
void C_5ebc30::f_5ebc30() {
    C_5ebc30_1* x0_1p;
    C_5ebc30_2 fr0;
    fr0.m0 = &data_1ba0ae0;
    fr0.m8 = nullptr;
    fr0.m20 = (C_5ebc30_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_5ebc30_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_05ec550(&fr0);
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

namespace at_5ebcd0 {
struct C_5ebcd0;
struct C_5ebcd0_4;
struct C_5ebcd0_1;
struct C_5ebcd0_2;
struct C_5ebcd0_5;
struct C_5ebcd0_3;
struct C_5ebcd0 {
    void f_5ebcd0(C_5ebcd0_3* x1);
    char _0[0x20];
    C_5ebcd0_1* m20;
};
struct C_5ebcd0_4 {
};
struct C_5ebcd0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    C_5ebcd0_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_5ebcd0_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_5ebcd0_5 {
};
struct C_5ebcd0_3 {
    void* m0;
    Owner* m8;
    C_5ebcd0_5 m10;
    char _11[0x1f];
    C_5ebcd0_2* m30;
};
extern char data_1ba0a50;
void C_5ebcd0::f_5ebcd0(C_5ebcd0_3* x1) {
    C_5ebcd0_1* x0_2;
    C_5ebcd0_2* x0_3;
    void* x0_4;
    Owner* x8_4;
    auto cw_ = [&]() INLINE {
        Owner* x0_6e = x0_2->m18;
        if (x0_6e) {
            x0_6e->__release_weak();
        }
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m20 = nullptr;
    x0_2 = (C_5ebcd0_1*)::operator new(80);
    x0_2->m0 = &data_1ba0a50;
    x0_2->m10 = x1->m0;
    x8_4 = x1->m8;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_weak();
    }
    x0_3 = x1->m30;
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_4 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_5ec110 {
struct C_5ec110;
struct C_5ec110_1;
struct C_5ec110_2;
struct C_5ec110_3;
struct C_5ec110_4;
struct C_5ec110_5;
struct C_5ec110_6;
struct C_5ec110_7;
struct C_5ec110_8;
struct C_5ec110 {
    bool f_5ec110(C_5ec110_7* x1, C_5ec110_8* x2);
    C_5ec110_7* m0;
    Owner* m8;
    char _10[0x20];
    C_5ec110_1* m30;
};
struct C_5ec110_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*, void*);
};
struct C_5ec110_2 {
    void* m0;
};
struct C_5ec110_3 {
    C_5ec110_5* m0;
    void* m8;
};
struct C_5ec110_4 {
    unsigned char m0;
};
struct C_5ec110_5 {
    unsigned char m0;
};
struct C_5ec110_6 {
    C_5ec110_7* m0;
    Owner* m8;
};
struct C_5ec110_7 {
    void sub_05ec210(void*);
};
struct C_5ec110_8 {
    C_5ec110_3* m0;
};
C_5ec110_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern C_5ec110_4 data_16c9729;
extern char data_16c9736;
extern char data_1b50240;
extern char data_1b50260;
bool C_5ec110::f_5ec110(C_5ec110_7* x1, C_5ec110_8* x2) {
    C_5ec110_1* x0_1;
    bool x0_2;
    C_5ec110_2* x0_8;
    C_5ec110_3* x10_1;
    C_5ec110_4* x10_4;
    unsigned x12_1;
    unsigned x13_1;
    Owner* x19_1;
    C_5ec110_5* x9_1;
    C_5ec110_6 fr0;
    x10_1 = x2->m0;
    x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 13) {
L5ec164:;
        fr0.m0 = x1;
        x0_1 = m30;
        if (x0_1) {
            x0_2 = x0_1->v6(&fr0, x2);
            return x0_2;
        }
        x0_8 = lib___cxa_allocate_exception(8);
        x0_8->m0 = &data_1b50240;
        lib___cxa_throw((unsigned)(unsigned long)x0_8, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        __builtin_unreachable();
    }
    x10_4 = &data_16c9729;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16c9736) {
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
            x1->sub_05ec210(&fr0);
            x19_1->__release_weak();
        } else {
            x1->sub_05ec210(&fr0);
        }
        x0_2 = 1;
        return x0_2;
    } while (1);
    goto L5ec164;
}
}

namespace at_5ec440 {
struct C_5ec440_0;
struct C_5ec440_1;
struct C_5ec440_2;
struct C_5ec440_3;
struct C_5ec440_0 {
    void* m0;
};
struct C_5ec440_1 {
    void* m0;
    unsigned long m8;
};
struct C_5ec440_2 {
    void* m0;
    Owner* m8;
};
struct C_5ec440_3 {
    void* m0;
};
void sub_05d86a0(void*) noexcept;
void sub_05ea030(void*, unsigned, unsigned);
unsigned sub_109f860(void*, void*);
extern char data_16c23a7;
void f_5ec440(C_5ec440_2* x0, C_5ec440_3* x1) {
    Owner* x0_1;
    unsigned x0_4;
    Owner* x19_1;
    void* x20_2;
    C_5ec440_0 fr18;
    C_5ec440_1 fr8;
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
        fr8.m0 = &data_16c23a7;
        fr8.m8 = 11;
        {
        auto c4_ = [&]() INLINE {
            sub_05d86a0(x19_1);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_4 = sub_109f860(&fr18, &fr8);
        c4.on = false;
        }
        sub_05ea030(x20_2, x0_4, 1);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ec550 {
struct C_5ec550_6;
struct C_5ec550;
struct C_5ec550_1;
struct C_5ec550_2;
struct C_5ec550_3;
struct C_5ec550_4;
struct C_5ec550_5;
struct C_5ec550_6 {
};
struct C_5ec550 {
    unsigned sub_05dc320();
    unsigned sub_05dc420();
    void f_5ec550(C_5ec550_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_5ec550_6 m130;
};
struct C_5ec550_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_5ec550_4* m20;
    char _28[0x8];
};
struct C_5ec550_2 {
    char _0[0x20];
    C_5ec550_3* m20;
};
struct C_5ec550_3 {
    virtual void v0();
    virtual void v1();
    virtual C_5ec550_4* v2();
    virtual void v3(void*);
};
struct C_5ec550_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_5ec550_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cb0750;
void C_5ec550::f_5ec550(C_5ec550_5* x1) {
    C_5ec550_1 fr0;
    if (sub_05dc320() >> 0 & 1 && sub_05dc420() >> 0 & 1) {
        m120 = 35;
        void* x19_2 = &m130;
        C_5ec550_2* x8_3 = (C_5ec550_2*)(!x1->m20 ? (char*)&data_1cb0750 : (char*)x1);
        C_5ec550_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_5ec550_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_5ec550_4* x0_6p = fr0.m20;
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

namespace at_5ecdf0 {
struct C_5ecdf0_0;
struct C_5ecdf0_1;
struct C_5ecdf0_0 {
    char _0[0x134c];
    unsigned char m134c;
};
struct C_5ecdf0_1 {
    C_5ecdf0_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05eced0(void*, unsigned, unsigned, float);
LOCAL void f_5ecdf0(C_5ecdf0_1* x0) {
    Owner* x19_1;
    C_5ecdf0_0* x20_2;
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
        x20_2->m134c = 2;
        sub_05eced0(x20_2, 13, 0, 0.20000000298023224f);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5ed1c0 {
struct C_5ed1c0;
struct C_5ed1c0_1;
struct C_5ed1c0 {
    void f_5ed1c0();
    char _0[0x1790];
    unsigned char m1790;
    char _1791[0x447];
    C_5ed1c0_1* m1bd8;
    void* m1be0;
    char _1be8[0x7a];
    unsigned char m1c62;
};
struct C_5ed1c0_1 {
    char _0[0x1561];
    unsigned char m1561;
};
void C_5ed1c0::f_5ed1c0() {
    m1790 = 1;
    C_5ed1c0_1* x8_2 = m1bd8;
    void* x20_1 = m1be0;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        m1bd8->m1561 = 1;
    }
    m1c62 = 1;
}
}

namespace at_5ed4a0 {
struct C_5ed4a0;
struct C_5ed4a0_1;
struct C_5ed4a0 {
    void f_5ed4a0();
    char _0[0x1bd8];
    C_5ed4a0_1* m1bd8;
    void* m1be0;
    char _1be8[0x79];
    unsigned char m1c61;
};
struct C_5ed4a0_1 {
    char _0[0x115c];
    unsigned char m115c;
};
void C_5ed4a0::f_5ed4a0() {
    C_5ed4a0_1* x8_1 = m1bd8;
    void* x20_1 = m1be0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m1bd8->m115c = 1;
    }
    m1c61 = 1;
}
}

namespace at_5ed6b0 {
struct C_5ed6b0_0;
struct C_5ed6b0_1;
struct C_5ed6b0_0 {
    char _0[0x134c];
    unsigned char m134c;
};
struct C_5ed6b0_1 {
    C_5ed6b0_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
LOCAL void f_5ed6b0(C_5ed6b0_1* x0) {
    Owner* x19_1;
    C_5ed6b0_0* x20_2;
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
        x20_2->m134c = 1;
    }
    sub_05d86a0(x19_1);
}
}

}
// family 0x05e1f00 _ZN3per9at_5e1f008C_5e1f008f_5e1f00Ev
// family 0x05e1f10 _ZN3per9at_5e1f108C_5e1f108f_5e1f10Ev
// family 0x05e2130 _ZN3per9at_5e21308C_5e21308f_5e2130Ev
// family 0x05e8270 _ZN3per9at_5e82708f_5e8270EPNS0_10C_5e8270_2E
// family 0x05e8450 _ZN3per9at_5e84508f_5e8450EPNS0_10C_5e8450_2E
// family 0x05e8630 _ZN3per9at_5e86308f_5e8630EPNS0_10C_5e8630_2E
// family 0x05e8810 _ZN3per9at_5e88108f_5e8810EPNS0_10C_5e8810_2E
// family 0x05e8bb0 _ZN3per9at_5e8bb08C_5e8bb08f_5e8bb0Ev
// family 0x05e9a50 _ZN3per9at_5e9a508C_5e9a508f_5e9a50Ev
// family 0x05e9f70 _ZN3per9at_5e9f708f_5e9f70EPNS0_10C_5e9f70_0E
// family 0x05ea2a0 _ZN3per9at_5ea2a08f_5ea2a0EPNS0_10C_5ea2a0_0E
// family 0x05ea470 _ZN3per9at_5ea4708f_5ea470EPNS0_10C_5ea470_0E
// family 0x05ea700 _ZN3per9at_5ea7008C_5ea7008f_5ea700EPNS0_10C_5ea700_4E
// family 0x05ea800 _ZN3per9at_5ea8008C_5ea8008f_5ea800EPNS0_10C_5ea800_2EPv
// family 0x05ea9c0 _ZN3per9at_5ea9c08C_5ea9c08f_5ea9c0EPNS0_10C_5ea9c0_1EPNS0_10C_5ea9c0_2EPNS0_10C_5ea9c0_3E
// family 0x05eab80 _ZN3per9at_5eab808f_5eab80EPNS0_10C_5eab80_1Ehj
// family 0x05ebc30 _ZN3per9at_5ebc308C_5ebc308f_5ebc30Ev
// family 0x05ebcd0 _ZN3per9at_5ebcd08C_5ebcd08f_5ebcd0EPNS0_10C_5ebcd0_3E
// family 0x05ec110 _ZN3per9at_5ec1108C_5ec1108f_5ec110EPNS0_10C_5ec110_7EPNS0_10C_5ec110_8E
// family 0x05ec440 _ZN3per9at_5ec4408f_5ec440EPNS0_10C_5ec440_2EPNS0_10C_5ec440_3E
// family 0x05ec550 _ZN3per9at_5ec5508C_5ec5508f_5ec550EPNS0_10C_5ec550_5E
// family 0x05ecdf0 _ZN3per9at_5ecdf08f_5ecdf0EPNS0_10C_5ecdf0_1E
// family 0x05ed1c0 _ZN3per9at_5ed1c08C_5ed1c08f_5ed1c0Ev
// family 0x05ed4a0 _ZN3per9at_5ed4a08C_5ed4a08f_5ed4a0Ev
// family 0x05ed6b0 _ZN3per9at_5ed6b08f_5ed6b0EPNS0_10C_5ed6b0_1E
