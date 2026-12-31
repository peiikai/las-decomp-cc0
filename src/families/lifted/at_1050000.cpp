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
struct IMPORT mutex { ~mutex(); };
}}

namespace per {
namespace at_1050130 {
struct C_1050130;
struct C_1050130_1;
struct C_1050130_2;
struct C_1050130 {
    C_1050130_1 f_1050130();
    char _0[0x8];
    C_1050130_2* m8;
};
struct C_1050130_1 {
    C_1050130_1() {}
    C_1050130_1(const C_1050130_1&);
    void* m0;
};
struct C_1050130_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x2b5];
    unsigned char m2f9;
};
C_1050130_1 C_1050130::f_1050130() {
    C_1050130_1 result;
    C_1050130_2* x9_1 = m8;
    if ((x9_1->m40 & 1073745943) != 4119) {
        result.m0 = nullptr;
        return result;
    }
    x9_1->m2f9 = 0;
    result.m0 = nullptr;
    return result;
}
}

namespace at_1050910 {
struct C_1050910;
struct C_1050910_1;
struct C_1050910_2;
struct C_1050910_3;
struct C_1050910_4;
struct C_1050910 {
    void f_1050910();
    char _0[0x148];
    C_1050910_2* m148;
    C_1050910_3* m150;
    unsigned m158;
};
struct C_1050910_1 {
    void sub_1051620(unsigned);
    C_1050910_2* m0;
    C_1050910_3* m8;
};
struct TC_1050910_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_1050910_2 {
    C_1050910_4* m0;
};
struct C_1050910_3 {
    void sub_1050980();
};
struct C_1050910_4 {
    char _0[0x28];
    void* m28;
};
void sub_1050980(void*);
void C_1050910::f_1050910() {
    C_1050910_1 fr0;
    unsigned x1_1 = m158;
    fr0.sub_1051620(x1_1);
    C_1050910_2* x8_1 = fr0.m0;
    C_1050910_3* x9_1 = fr0.m8;
    C_1050910_3* x0_2 = m150;
    m148 = x8_1;
    m150 = x9_1;
    x0_2->sub_1050980();
    sub_1050980(nullptr);
    C_1050910_2* x0_4 = m148;
    void* x8_3 = x0_4->m0->m28;
    ((void (*)(unsigned long, unsigned))x8_3)((unsigned long)x0_4, 1);
    ((TC_1050910_2*)m148)->v5(100);
}
}

namespace at_10509f0 {
struct C_10509f0;
struct C_10509f0_1;
struct C_10509f0 {
    void sub_0fb63e0();
    void f_10509f0() noexcept;
    char _0[0xb0];
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    unsigned char me0;
    char _e1[0x67];
    C_10509f0_1* m148;
    char _150[0xc];
    unsigned char m15c;
};
struct C_10509f0_1 {
    char _0[0x120];
    void* m120;
    void* m128;
    void* m130;
    void* m138;
    void* m140;
    void* m148;
};
void C_10509f0::f_10509f0() noexcept {
    void* x10_1;
    C_10509f0_1* x20_1;
    void* x8_6;
    void* x9_1;
    if (m15c != 0) {
        x20_1 = m148;
        if (me0 != 0) {
            sub_0fb63e0();
        }
        x20_1->m128 = mb8;
        x20_1->m120 = mb0;
        x9_1 = mc8;
        x20_1->m148 = md8;
        x8_6 = mc0;
        x10_1 = md0;
        x20_1->m140 = x10_1;
        x20_1->m138 = x9_1;
        x20_1->m130 = x8_6;
        m15c = 0;
    }
}
}

namespace at_1050c20 {
struct C_1050c20;
struct C_1050c20_1;
struct C_1050c20_2;
struct C_1050c20_3;
struct C_1050c20 {
    void sub_0fb63e0();
    void f_1050c20();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    unsigned char me0;
    char _e1[0x67];
    C_1050c20_2* m148;
    Owner* m150;
    char _158[0x8];
    C_1050c20_1* m160;
    Owner* m168;
};
struct C_1050c20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_1050c20_2 {
    char _0[0x120];
    void* m120;
    void* m128;
    void* m130;
    void* m138;
    void* m140;
    void* m148;
};
struct C_1050c20_3 {
    C_1050c20_2* m0;
    Owner* m8;
};
void C_1050c20::f_1050c20() {
    Owner* x0_1;
    Owner* x0_2;
    void* x10_1;
    C_1050c20_1* x20_1;
    Owner* x20_2;
    C_1050c20_2* x22_1;
    void* x8_4;
    Owner* x8_6;
    void* x9_2;
    C_1050c20_3 fr0;
    x0_1 = m168;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x20_1 = nullptr;
    } else {
        x20_1 = m160;
    }
    if (x20_1) {
        x22_1 = m148;
        if (me0 != 0) {
            [&]() INLINE noexcept { sub_0fb63e0(); }();
        }
        x22_1->m128 = mb8;
        x22_1->m120 = mb0;
        x8_4 = mc8;
        x22_1->m148 = md8;
        x9_2 = mc0;
        x10_1 = md0;
        x22_1->m140 = x10_1;
        x22_1->m138 = x8_4;
        x22_1->m130 = x9_2;
        fr0.m0 = m148;
        x8_6 = m150;
        fr0.m8 = x8_6;
        if (x8_6) {
            x8_6->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x21_2e = fr0.m8;
            if (x21_2e) {
                x21_2e->__release_shared();
            }
            x0_2->__release_shared();
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x20_1->v2(&fr0);
        c4.on = false;
        }
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_1052230 {
struct C_1052230_0;
struct C_1052230_1;
struct C_1052230_2;
struct C_1052230_3;
struct C_1052230_4;
struct C_1052230_5;
struct C_1052230_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(unsigned);
    virtual void v10(unsigned);
    virtual void v11();
    virtual void v12();
    virtual void v13(unsigned);
};
struct C_1052230_1 {
    char _0[0x48];
    int m48;
};
struct C_1052230_2 {
    char _0[0x8];
    C_1052230_4* m8;
    char _10[0x8];
    C_1052230_5* m18;
};
struct C_1052230_3 {
    char _0[0x110];
    C_1052230_1* m110;
    char _118[0x39];
    unsigned char m151;
    char _152[0x2];
    unsigned m154;
};
struct C_1052230_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_1052230_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void sub_0ff3ea0(void*, unsigned, unsigned);
C_1052230_0* sub_10528c0(void*);
void f_1052230(C_1052230_3* x0, unsigned p1) {
    C_1052230_0* x0_2 = sub_10528c0(x0->m110);
    x0_2->v9(x0->m151);
    x0_2->v10(1);
    sub_0ff3ea0(x0_2, 7, 1);
    x0_2->v13(x0->m154);
    C_1052230_1* x8_7 = x0->m110;
    C_1052230_2* x20_2 = (C_1052230_2*)((char*)x8_7 + ((long)x8_7->m48 << 5));
    x20_2->m8->v5(p1);
    x20_2->m18->v5(p1);
}
}

namespace at_1052460 {
struct C_1052460 {
    void f_1052460();
    void* m0;
    char _8[0x30];
    std::__1::mutex m38;
};
extern char data_1c49770;
void C_1052460::f_1052460() {
    m0 = &data_1c49770;
    m38.~mutex();
}
}

namespace at_1052470 {
struct C_1052470 {
    void f_1052470();
    void* m0;
    char _8[0x30];
    std::__1::mutex m38;
};
extern char data_1c49770;
void C_1052470::f_1052470() {
    m0 = &data_1c49770;
    m38.~mutex();
    ::operator delete(this);
}
}

namespace at_1052820 {
struct C_1052820_0;
struct C_1052820_1;
struct C_1052820_2;
struct C_1052820_3;
struct C_1052820_0 {
    virtual bool v0(void*);
};
struct C_1052820_1 {
    char _0[0x48];
    int m48;
};
struct C_1052820_2 {
    unsigned char m0;
};
struct C_1052820_3 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50908;
extern C_1052820_2 data_1cc6eb8;
extern __attribute__((aligned(8))) C_1052820_3 data_1cc6ec0;
unsigned long f_1052820(unsigned long x0, unsigned p1) {
    unsigned long x0_3;
    C_1052820_0* x19_1;
    C_1052820_1* x8_2;
    x8_2 = *(C_1052820_1**)((char*)((char*)x0 + ((long)(int)p1 << 3)) + 272);
    x19_1 = *(C_1052820_0**)((char*)((char*)x8_2 + ((long)x8_2->m48 << 5)) + 24);
    if (!((unsigned long)__atomic_load_n(&data_1cc6eb8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc6eb8) != 0) {
        goto n3;
    }
L1052850:;
    if (!x19_1) {
        goto L10528b0;
    }
L1052854:;
    x0_3 = (unsigned long)((unsigned long)(((x19_1->v0(&data_1cc6ec0)) != 0 ? (char*)x19_1 : (char*)0)));
L1052874:;
    return x0_3;
n3:;
    data_1cc6ec0.m0 = &data_1b50908;
    __cxa_guard_release(&data_1cc6eb8);
    if (x19_1) {
        goto L1052854;
    }
L10528b0:;
    x0_3 = 0;
    goto L1052874;
}
}

namespace at_10528c0 {
struct C_10528c0_0;
struct C_10528c0_1;
struct C_10528c0_2;
struct C_10528c0_3;
struct C_10528c0_0 {
    virtual bool v0(void*);
};
struct C_10528c0_1 {
    char _0[0x48];
    int m48;
};
struct C_10528c0_2 {
    unsigned char m0;
};
struct C_10528c0_3 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c458a8;
extern C_10528c0_2 data_1cc8b70;
extern __attribute__((aligned(8))) C_10528c0_3 data_1cc8b78;
unsigned long f_10528c0(C_10528c0_1* x0) {
    unsigned long x0_3;
    C_10528c0_0* x19_1;
    x19_1 = *(C_10528c0_0**)((char*)((char*)x0 + ((long)x0->m48 << 5)) + 24);
    if (!((unsigned long)__atomic_load_n(&data_1cc8b70.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cc8b70) != 0) {
        goto n3;
    }
L10528e8:;
    if (!x19_1) {
        goto L1052948;
    }
L10528ec:;
    x0_3 = (unsigned long)((unsigned long)(((x19_1->v0(&data_1cc8b78)) != 0 ? (char*)x19_1 : (char*)0)));
L105290c:;
    return x0_3;
n3:;
    data_1cc8b78.m0 = &data_1c458a8;
    __cxa_guard_release(&data_1cc8b70);
    if (x19_1) {
        goto L10528ec;
    }
L1052948:;
    x0_3 = 0;
    goto L105290c;
}
}

namespace at_1052ce0 {
struct C_1052ce0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
void f_1052ce0(void* x0, C_1052ce0_0* x1) {
    x1->v5(x0);
}
}

namespace at_1052f40 {
struct C_1052f40;
struct C_1052f40_1;
struct C_1052f40_4;
struct C_1052f40_2;
struct C_1052f40_3;
struct C_1052f40 {
    void f_1052f40(void* x1, C_1052f40_1* x2);
    char _0[0xa0];
    C_1052f40_2* ma0;
};
struct C_1052f40_1 {
    char _0[0x4];
    unsigned m4;
    char _8[0x20];
    C_1052f40_3* m28;
};
struct C_1052f40_4 {
    void sub_0fd8db0(void*, unsigned);
};
struct C_1052f40_2 {
    char _0[0x60];
    C_1052f40_4 m60;
};
struct C_1052f40_3 {
    char _0[0x8];
    void* m8;
};
void C_1052f40::f_1052f40(void* x1, C_1052f40_1* x2) {
    ma0->m60.sub_0fd8db0(x2->m28->m8, x2->m4);
}
}

namespace at_1052f60 {
void sub_0fd9580();
void sub_1052fb0();
extern char data_1cc6f10;
extern char data_1cc8ee0;
unsigned long f_1052f60(void* x0, void* x1) {
    unsigned long x0_1;
    sub_1052fb0();
    if ((void*)x1 != (void*)&data_1cc8ee0) {
        sub_0fd9580();
        x0_1 = (void*)x1 == (void*)&data_1cc6f10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_1053050 {
struct C_1053050;
struct C_1053050_1;
struct C_1053050_2;
struct C_1053050_3;
struct C_1053050_5;
struct C_1053050_4;
struct C_1053050_6;
struct C_1053050 {
    void sub_1030670(void*, unsigned, void*, unsigned long, void*);
    void f_1053050(void* x1, C_1053050_6* x2);
    char _0[0x8];
    C_1053050_4* m8;
    C_1053050_5* m10;
};
struct C_1053050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void*, unsigned, unsigned long);
    C_1053050_2* m8;
    char _10[0x18];
    unsigned long m28;
};
struct C_1053050_2 {
    C_1053050_3* m0;
};
struct C_1053050_3 {
    char _0[0x88];
    unsigned long m88;
    char _90[0x50];
    int me0;
};
struct C_1053050_5 {
    void* m0;
};
struct C_1053050_4 {
    void* m0;
    void* m8;
    C_1053050_5 m10;
};
struct C_1053050_6 {
    char _0[0x4];
    unsigned m4;
    char _8[0x18];
    C_1053050_1* m20;
};
void sub_113c000(unsigned long, void*);
void C_1053050::f_1053050(void* x1, C_1053050_6* x2) {
    C_1053050_1* x8_1 = x2->m20;
    C_1053050_2* x23_1 = x8_1->m8;
    unsigned long x21_1 = x8_1->m28;
    if (x21_1 == 0) {
        C_1053050_3* x8_4 = x23_1->m0;
        unsigned long x9_1 = (long)x8_4->me0;
        if ((unsigned)x9_1 != 0xffffffff) {
            x21_1 = (unsigned long)((unsigned long)((char*)x8_4->m88 + (x9_1 << 6)));
        } else {
            x21_1 = 0;
        }
    }
    sub_113c000(x21_1, x1);
    x2->m20->v8(x1, x2->m4, x21_1);
    C_1053050_4* x25_1 = m8;
    C_1053050_5* x24_1 = m10;
    if ((void*)x25_1 != (void*)x24_1) {
        unsigned long x22_2 = x2->m4;
        C_1053050_3* x23_2 = x23_1->m0;
        sub_1030670(x1, (unsigned)x22_2, x25_1->m0, x21_1, x23_2);
        if ((void*)&x25_1->m8 != (void*)x24_1) {
            sub_1030670(x1, (unsigned)x22_2, x25_1->m8, x21_1, x23_2);
            C_1053050_5* x25_2 = &x25_1->m10;
            while ((unsigned long)x25_2 != (unsigned long)x24_1) {
                void* x3_4 = x25_2->m0;
                x25_2 = x25_2 + 1;
                sub_1030670(x1, (unsigned)x22_2, x3_4, x21_1, x23_2);
            }
        }
    }
}
}

namespace at_1053390 {
struct C_1053390;
struct C_1053390_1;
struct C_1053390_2;
struct C_1053390_3;
struct C_1053390_4;
struct C_1053390 {
    void f_1053390();
    char _0[0x70];
    void* m70;
    char _78[0x18];
    C_1053390_2* m90;
    Owner* m98;
};
struct C_1053390_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1053390_2 {
    char _0[0x148];
    C_1053390_3* m148;
};
struct C_1053390_3 {
    char _0[0x60];
    C_1053390_4* m60;
};
struct C_1053390_4 {
    char _0[0x10];
    void* m10;
};
void C_1053390::f_1053390() {
    Owner* x0_1 = m98;
    if (x0_1) {
        C_1053390_1* x0_2 = (C_1053390_1*)x0_1->lock();
        if (x0_2) {
            C_1053390_2* x8_1 = m90;
            if (x8_1) {
                m70 = x8_1->m148->m60->m10;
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

namespace at_1053bf0 {
struct C_1053bf0;
struct C_1053bf0_1;
struct C_1053bf0_2;
struct C_1053bf0 {
    void f_1053bf0();
    char _0[0x60];
    C_1053bf0_2* m60;
    char _68[0x8];
    void* m70;
    char _78[0x1];
    unsigned char m79;
    char _7a[0xe];
    unsigned char m88;
    char _89[0x7];
    void* m90;
    Owner* m98;
};
struct C_1053bf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1053bf0_2 {
    virtual void v0();
    virtual void v1();
    virtual unsigned v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
void C_1053bf0::f_1053bf0() {
    Owner* x0_1;
    C_1053bf0_1* x0_2;
    C_1053bf0_2* x0_3;
    unsigned x0_4;
    C_1053bf0_2* x0_6;
    unsigned x0_7;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m98;
    if (x0_1) {
        x0_2 = (C_1053bf0_1*)x0_1->lock();
        if (x0_2) {
            if (m90 && m88 == 0) {
                x0_3 = m60;
                if (x0_3) {
                    cw.on = true;
                    x0_4 = x0_3->v2();
                    cw.on = false;
                    if (x0_4 >> 0 & 1) {
                        cw.on = true;
                        m60->v4();
                        cw.on = false;
                        m79 = 1;
                    }
                    x0_6 = m60;
                    if (x0_6) {
                        cw.on = true;
                        x0_7 = x0_6->v2();
                        cw.on = false;
                        if (x0_7 >> 0 & 1) {
                            cw.on = true;
                            m60->v5(m70);
                            cw.on = false;
                        }
                    }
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

namespace at_1053e20 {
struct C_1053e20 {
    unsigned long f_1053e20(void* x1);
    char _0[0x60];
    void* m60;
};
unsigned long C_1053e20::f_1053e20(void* x1) {
    return (unsigned long)((void*)m60 == (void*)x1);
}
}

namespace at_1053e30 {
struct C_1053e30;
struct C_1053e30_1;
struct C_1053e30 {
    void f_1053e30();
    char _0[0x60];
    C_1053e30_1* m60;
};
struct C_1053e30_1 {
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
};
void C_1053e30::f_1053e30() {
    C_1053e30_1* x0_1 = m60;
    if (!x0_1) {
        return;
    }
    x0_1->v9();
}
}

namespace at_1053e50 {
struct C_1053e50;
struct C_1053e50_1;
struct C_1053e50 {
    void f_1053e50(unsigned p1);
    char _0[0x60];
    C_1053e50_1* m60;
};
struct C_1053e50_1 {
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
    virtual void v11(unsigned);
};
void C_1053e50::f_1053e50(unsigned p1) {
    C_1053e50_1* x0_1 = m60;
    if (x0_1) {
        x0_1->v11(p1 & 1);
        return;
    }
}
}

namespace at_1053f10 {
struct C_1053f10;
struct C_1053f10_1;
struct C_1053f10 {
    void f_1053f10();
    char _0[0x60];
    C_1053f10_1* m60;
};
struct C_1053f10_1 {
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
};
void C_1053f10::f_1053f10() {
    C_1053f10_1* x0_1 = m60;
    if (x0_1) {
        x0_1->v12();
        return;
    }
}
}

namespace at_1053f30 {
struct C_1053f30;
struct C_1053f30_1;
struct C_1053f30 {
    float f_1053f30();
    char _0[0x60];
    C_1053f30_1* m60;
};
struct C_1053f30_1 {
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
    virtual float v13();
};
float C_1053f30::f_1053f30() {
    C_1053f30_1* x0_1 = m60;
    if (x0_1) {
        return x0_1->v13();
    }
    return 0.0f;
}
}

namespace at_1053f50 {
struct C_1053f50;
struct C_1053f50_1;
struct C_1053f50 {
    float f_1053f50();
    char _0[0x60];
    C_1053f50_1* m60;
};
struct C_1053f50_1 {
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
    virtual float v10();
};
float C_1053f50::f_1053f50() {
    C_1053f50_1* x0_1 = m60;
    if (x0_1) {
        return x0_1->v10();
    }
    return 0.0f;
}
}

namespace at_1053f70 {
struct C_1053f70;
struct C_1053f70_1;
struct C_1053f70 {
    void f_1053f70();
    char _0[0x60];
    C_1053f70_1* m60;
};
struct C_1053f70_1 {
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
};
void C_1053f70::f_1053f70() {
    C_1053f70_1* x0_1 = m60;
    if (x0_1) {
        x0_1->v14();
        return;
    }
}
}

namespace at_1053f90 {
struct C_1053f90;
struct C_1053f90_1;
struct C_1053f90 {
    float f_1053f90();
    char _0[0x60];
    C_1053f90_1* m60;
};
struct C_1053f90_1 {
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
    virtual float v15();
};
float C_1053f90::f_1053f90() {
    C_1053f90_1* x0_1 = m60;
    if (x0_1) {
        return x0_1->v15();
    }
    return 0.0f;
}
}

namespace at_1054230 {
struct C_1054230;
struct C_1054230_1;
struct C_1054230_2;
struct C_1054230 {
    C_1054230_1 f_1054230();
    char _0[0x8];
    C_1054230_2* m8;
};
struct C_1054230_1 {
    C_1054230_1() {}
    C_1054230_1(const C_1054230_1&);
    void* m0;
};
struct C_1054230_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_1054230_1 C_1054230::f_1054230() {
    C_1054230_1 result;
    C_1054230_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742359) == 535) {
        x0_1->v17();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_1054510 {
struct C_1054510;
struct C_1054510_1;
struct C_1054510_2;
struct C_1054510 {
    void f_1054510();
    char _0[0x90];
    C_1054510_2* m90;
    Owner* m98;
};
struct C_1054510_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1054510_2 {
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
};
void C_1054510::f_1054510() {
    Owner* x0_1;
    C_1054510_1* x0_2;
    C_1054510_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m98;
    if (x0_1) {
        x0_2 = (C_1054510_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m90;
            if (x0_3) {
                cw.on = true;
                x0_3->v27();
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

namespace at_10553a0 {
struct C_10553a0;
struct C_10553a0_1;
struct C_10553a0_2;
struct C_10553a0_3;
struct C_10553a0 {
    void f_10553a0();
    char _0[0x88];
    unsigned char m88;
    char _89[0x7];
    void* m90;
    Owner* m98;
    C_10553a0_2* ma0;
    C_10553a0_2* ma8;
};
struct C_10553a0_1 {
    virtual void v0();
    virtual void v1();
    virtual bool v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
struct C_10553a0_2 {
    C_10553a0_3* m0;
};
struct C_10553a0_3 {
    char _0[0x8];
    C_10553a0_1* m8;
    char _10[0x8];
    void* m18;
    char _20[0x1];
    unsigned char m21;
};
void C_10553a0::f_10553a0() {
    C_10553a0_1* x0_4;
    bool x0_5;
    C_10553a0_1* x0_6;
    C_10553a0_1* x0_7;
    bool x0_8;
    C_10553a0_1* x0_9;
    Owner* x19_1;
    void* x1_1;
    Owner* x21_1;
    C_10553a0_2* x21_2;
    void* x22_1;
    C_10553a0_3* x23_1;
    x21_1 = m98;
    auto cw_ = [&]() INLINE {
        x19_1->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        x22_1 = m90;
        x21_1->__add_weak();
        x19_1 = x21_1->lock();
        x21_1->__release_weak();
        if (x19_1) {
            if (x22_1 && m88 == 0) {
                x21_2 = ma0;
                while (x21_2 != ma8) {
                    x23_1 = x21_2->m0;
                    x0_4 = x23_1->m8;
                    if (x0_4) {
                        cw.on = true;
                        x0_5 = x0_4->v2();
                        cw.on = false;
                        if (x0_5) {
                            x0_6 = x23_1->m8;
                            cw.on = true;
                            x0_6->v4();
                            cw.on = false;
                            x23_1->m21 = 1;
                        }
                        x0_7 = x23_1->m8;
                        if (x0_7) {
                            cw.on = true;
                            x0_8 = x0_7->v2();
                            cw.on = false;
                            if (x0_8) {
                                x0_9 = x23_1->m8;
                                x1_1 = x23_1->m18;
                                cw.on = true;
                                x0_9->v5(x1_1);
                                cw.on = false;
                            }
                        }
                    }
                    x21_2 = x21_2 + 1;
                }
            }
            x19_1->__release_shared();
        }
    }
}
}

namespace at_10555e0 {
struct C_10555e0;
struct C_10555e0_1;
struct C_10555e0_2;
struct C_10555e0 {
    void f_10555e0(void* x1);
    char _0[0xa0];
    C_10555e0_1* ma0;
};
struct C_10555e0_1 {
    C_10555e0_2* m0;
};
struct C_10555e0_2 {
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
    virtual void v20(void*);
};
void C_10555e0::f_10555e0(void* x1) {
    ma0->m0->v20(x1);
}
}

namespace at_1055600 {
struct C_1055600;
struct C_1055600_1;
struct C_1055600_2;
struct C_1055600 {
    unsigned f_1055600();
    char _0[0xa0];
    C_1055600_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055600_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_1055600_2 {
    C_1055600_1* m0;
};
unsigned C_1055600::f_1055600() {
    if ((int)mb8 >= 1) {
        C_1055600_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v5();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1055630 {
struct C_1055630;
struct C_1055630_1;
struct C_1055630_2;
struct C_1055630 {
    void f_1055630(unsigned p1);
    char _0[0xa0];
    C_1055630_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055630_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_1055630_2 {
    C_1055630_1* m0;
};
void C_1055630::f_1055630(unsigned p1) {
    if ((int)mb8 >= 1) {
        C_1055630_1* x0_1 = ma0->m0;
        if (x0_1) {
            x0_1->v6(p1 & 1);
            return;
        }
        return;
    }
}
}

namespace at_1055660 {
struct C_1055660;
struct C_1055660_1;
struct C_1055660_2;
struct C_1055660 {
    unsigned f_1055660();
    char _0[0xa0];
    C_1055660_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055660_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_1055660_2 {
    C_1055660_1* m0;
};
unsigned C_1055660::f_1055660() {
    if ((int)mb8 >= 1) {
        C_1055660_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v8(0);
        }
        return 0;
    }
    return 0;
}
}

namespace at_1055690 {
struct C_1055690;
struct C_1055690_1;
struct C_1055690_2;
struct C_1055690 {
    void f_1055690();
    char _0[0xa0];
    C_1055690_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055690_1 {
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
};
struct C_1055690_2 {
    C_1055690_1* m0;
};
void C_1055690::f_1055690() {
    if ((int)mb8 >= 1) {
        C_1055690_1* x0_1 = ma0->m0;
        if (x0_1) {
            x0_1->v9();
            return;
        }
        return;
    }
}
}

namespace at_10556c0 {
struct C_10556c0;
struct C_10556c0_1;
struct C_10556c0_2;
struct C_10556c0 {
    float f_10556c0();
    char _0[0xa0];
    C_10556c0_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_10556c0_1 {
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
    virtual float v10();
};
struct C_10556c0_2 {
    C_10556c0_1* m0;
};
float C_10556c0::f_10556c0() {
    if ((int)mb8 >= 1) {
        C_10556c0_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v10();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_10556f0 {
struct C_10556f0;
struct C_10556f0_1;
struct C_10556f0_2;
struct C_10556f0 {
    float f_10556f0();
    char _0[0xa0];
    C_10556f0_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_10556f0_1 {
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
    virtual float v11();
};
struct C_10556f0_2 {
    C_10556f0_1* m0;
};
float C_10556f0::f_10556f0() {
    if ((int)mb8 >= 1) {
        C_10556f0_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v11();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1055720 {
struct C_1055720;
struct C_1055720_1;
struct C_1055720_2;
struct C_1055720 {
    void f_1055720();
    char _0[0xa0];
    C_1055720_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055720_1 {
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
};
struct C_1055720_2 {
    C_1055720_1* m0;
};
void C_1055720::f_1055720() {
    if ((int)mb8 >= 1) {
        C_1055720_1* x0_1 = ma0->m0;
        if (x0_1) {
            x0_1->v12();
            return;
        }
        return;
    }
}
}

namespace at_1055750 {
struct C_1055750;
struct C_1055750_1;
struct C_1055750_2;
struct C_1055750 {
    float f_1055750();
    char _0[0xa0];
    C_1055750_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055750_1 {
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
    virtual float v13();
};
struct C_1055750_2 {
    C_1055750_1* m0;
};
float C_1055750::f_1055750() {
    if ((int)mb8 >= 1) {
        C_1055750_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v13();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1055780 {
struct C_1055780;
struct C_1055780_1;
struct C_1055780_2;
struct C_1055780 {
    void f_1055780();
    char _0[0xa0];
    C_1055780_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055780_1 {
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
};
struct C_1055780_2 {
    C_1055780_1* m0;
};
void C_1055780::f_1055780() {
    if ((int)mb8 >= 1) {
        C_1055780_1* x0_1 = ma0->m0;
        if (x0_1) {
            x0_1->v15();
            return;
        }
        return;
    }
}
}

namespace at_10557b0 {
struct C_10557b0;
struct C_10557b0_1;
struct C_10557b0_2;
struct C_10557b0 {
    void f_10557b0();
    char _0[0xa0];
    C_10557b0_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_10557b0_1 {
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
};
struct C_10557b0_2 {
    C_10557b0_1* m0;
};
void C_10557b0::f_10557b0() {
    if ((int)mb8 >= 1) {
        C_10557b0_1* x0_1 = ma0->m0;
        if (x0_1) {
            x0_1->v16();
            return;
        }
        return;
    }
}
}

namespace at_10557e0 {
struct C_10557e0;
struct C_10557e0_1;
struct C_10557e0_2;
struct C_10557e0 {
    unsigned f_10557e0();
    char _0[0xa0];
    C_10557e0_2* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_10557e0_1 {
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
    virtual unsigned v17();
};
struct C_10557e0_2 {
    C_10557e0_1* m0;
};
unsigned C_10557e0::f_10557e0() {
    if ((int)mb8 >= 1) {
        C_10557e0_1* x0_1 = ma0->m0;
        if (x0_1) {
            return x0_1->v17();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1055810 {
struct C_1055810;
struct C_1055810_1;
struct C_1055810 {
    void* f_1055810();
    char _0[0xa0];
    C_1055810_1* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_1055810_1 {
    void* m0;
};
void* C_1055810::f_1055810() {
    if ((int)mb8 >= 1) {
        return ma0->m0;
    }
    return nullptr;
}
}

namespace at_1056990 {
struct C_1056990;
struct C_1056990_1;
struct C_1056990_2;
struct C_1056990 {
    C_1056990_1* sub_1056840();
    void f_1056990(C_1056990_2* x1);
    char _0[0x70];
    unsigned char m70;
};
struct C_1056990_1 {
    char _0[0x580];
    unsigned m580;
    unsigned m584;
    unsigned m588;
    unsigned m58c;
    unsigned m590;
    unsigned m594;
    unsigned m598;
    unsigned m59c;
    char _5a0[0x18];
    unsigned m5b8;
    char _5bc[0x3c];
    unsigned m5f8;
    char _5fc[0x34];
    V4 m630;
    unsigned m640;
    unsigned m644;
    unsigned m648;
    unsigned m64c;
    char _650[0x40];
    unsigned m690;
    unsigned m694;
    char _698[0x8];
    unsigned m6a0;
    unsigned m6a4;
    unsigned m6a8;
    float m6ac;
    char _6b0[0x2a0];
    unsigned m950;
};
struct C_1056990_2 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    float m24;
    float m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    float m50;
    unsigned m54;
};
void C_1056990::f_1056990(C_1056990_2* x1) {
    if (m70 == 0) {
        C_1056990_1* x0_1 = sub_1056840();
        if (x0_1) {
            unsigned x8_2 = x1->m0;
            x0_1->m950 = x8_2;
            unsigned x8_3 = x1->m4;
            x0_1->m580 = x8_3;
            unsigned x8_4 = x1->m8;
            x0_1->m584 = x8_4;
            unsigned x8_5 = x1->mc;
            x0_1->m588 = x8_5;
            unsigned x8_6 = x1->m10;
            x0_1->m58c = x8_6;
            unsigned x8_7 = x1->m14;
            x0_1->m590 = x8_7;
            unsigned x8_8 = x1->m18;
            x0_1->m594 = x8_8;
            unsigned x8_9 = x1->m1c;
            x0_1->m598 = x8_9;
            unsigned x8_10 = x1->m20;
            V4 q0_1 = x0_1->m630;
            x0_1->m59c = x8_10;
            V4 q0_2 = vPut(q0_1, 0, x1->m24);
            x0_1->m630 = q0_2;
            V4 q0_3 = vPut(q0_2, 1, x1->m28);
            x0_1->m630 = q0_3;
            unsigned x8_13 = x1->m2c;
            x0_1->m690 = x8_13;
            unsigned x8_14 = x1->m30;
            x0_1->m694 = x8_14;
            unsigned x8_15 = x1->m34;
            x0_1->m640 = x8_15;
            unsigned x8_16 = x1->m38;
            x0_1->m644 = x8_16;
            unsigned x8_17 = x1->m3c;
            x0_1->m648 = x8_17;
            unsigned x8_18 = x1->m40;
            x0_1->m64c = x8_18;
            unsigned x8_19 = x1->m44;
            x0_1->m6a0 = x8_19;
            unsigned x8_20 = x1->m48;
            x0_1->m6a4 = x8_20;
            unsigned x8_21 = x1->m4c;
            x0_1->m6a8 = x8_21;
            float s0 = x1->m50;
            if (!(s0 > 0.009999999776482582f)) {
                s0 = 0.009999999776482582f;
            }
            x0_1->m6ac = s0;
            unsigned x8_23 = x1->m54;
            x0_1->m5b8 = x8_23;
            x0_1->m5f8 = x1->m54;
        }
    }
}
}

namespace at_1056cd0 {
struct C_1056cd0;
struct C_1056cd0_1;
struct C_1056cd0_2;
struct C_1056cd0_3;
struct C_1056cd0_4;
struct C_1056cd0 {
    void* f_1056cd0();
    char _0[0x58];
    C_1056cd0_1* m58;
    Owner* m60;
};
struct C_1056cd0_1 {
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
    virtual C_1056cd0_2* v14(unsigned);
};
struct C_1056cd0_2 {
    virtual bool v0(void*);
};
struct C_1056cd0_3 {
    unsigned char m0;
};
struct C_1056cd0_4 {
    void* m0;
};
void* sub_0ffc760(unsigned long, unsigned);
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c29fa8;
extern C_1056cd0_3 data_1cc8c80;
extern __attribute__((aligned(8))) C_1056cd0_4 data_1cc8c88;
void* C_1056cd0::f_1056cd0() {
    Owner* x0_1;
    Owner* x0_2;
    C_1056cd0_1* x0_3;
    C_1056cd0_2* x0_4;
    bool x0_6;
    unsigned long x0_7;
    void* x0_8;
    void* x20_3;
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m60;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m58;
    }
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->v14(7);
        cw.on = false;
        if ((unsigned long)__atomic_load_n(&data_1cc8c80.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cc8c80) == 0) {
            if (x0_4) {
L1056d24:;
                cw.on = true;
                x0_6 = x0_4->v0(&data_1cc8c88);
                cw.on = false;
                x0_7 = (unsigned long)((x0_6 != 0 ? (char*)x0_4 : (char*)0));
            } else {
L1056dc8:;
                x0_7 = 0;
            }
        } else {
            data_1cc8c88.m0 = &data_1c29fa8;
            __cxa_guard_release(&data_1cc8c80);
            if (!x0_4) {
                goto L1056dc8;
            }
            goto L1056d24;
        }
        cw.on = true;
        x0_8 = sub_0ffc760(x0_7, 38);
        cw.on = false;
        x20_3 = x0_8;
    } else {
        x20_3 = nullptr;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_3;
}
}

namespace at_1057120 {
struct C_1057120;
struct C_1057120_1;
struct C_1057120_2;
struct C_1057120_3;
struct C_1057120_4;
struct C_1057120 {
    void* f_1057120();
    char _0[0x58];
    C_1057120_1* m58;
    Owner* m60;
};
struct C_1057120_1 {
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
    virtual C_1057120_2* v14(unsigned);
};
struct C_1057120_2 {
    virtual bool v0(void*);
};
struct C_1057120_3 {
    unsigned char m0;
};
struct C_1057120_4 {
    void* m0;
};
void* sub_0ffc760(unsigned long, unsigned);
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1c29fa8;
extern C_1057120_3 data_1cc8c80;
extern __attribute__((aligned(8))) C_1057120_4 data_1cc8c88;
void* C_1057120::f_1057120() {
    Owner* x0_1;
    Owner* x0_2;
    C_1057120_1* x0_3;
    C_1057120_2* x0_4;
    bool x0_6;
    unsigned long x0_7;
    void* x0_8;
    void* x20_3;
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m60;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m58;
    }
    if (x0_3) {
        cw.on = true;
        x0_4 = x0_3->v14(7);
        cw.on = false;
        if ((unsigned long)__atomic_load_n(&data_1cc8c80.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cc8c80) == 0) {
            if (x0_4) {
L1057174:;
                cw.on = true;
                x0_6 = x0_4->v0(&data_1cc8c88);
                cw.on = false;
                x0_7 = (unsigned long)((x0_6 != 0 ? (char*)x0_4 : (char*)0));
            } else {
L1057218:;
                x0_7 = 0;
            }
        } else {
            data_1cc8c88.m0 = &data_1c29fa8;
            __cxa_guard_release(&data_1cc8c80);
            if (!x0_4) {
                goto L1057218;
            }
            goto L1057174;
        }
        cw.on = true;
        x0_8 = sub_0ffc760(x0_7, 34);
        cw.on = false;
        x20_3 = x0_8;
    } else {
        x20_3 = nullptr;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_3;
}
}

namespace at_1057270 {
struct C_1057270;
struct C_1057270_1;
struct C_1057270_2;
struct C_1057270 {
    void sub_0fab9d0(void*);
    void f_1057270(C_1057270_1* x1, C_1057270_2* x2);
    void* m0;
    char _8[0x40];
    void* m48;
    Owner* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    unsigned long mb0;
    unsigned short mb8;
    unsigned char mba;
    char _bb[0x1];
    unsigned mbc;
    unsigned mc0;
    char _c4[0x4];
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    unsigned char me8;
    char _e9[0x3];
    unsigned mec;
    void* mf0;
    Owner* mf8;
};
struct C_1057270_1 {
    char _0[0x18];
    void* m18;
    Owner* m20;
};
struct C_1057270_2 {
    void* m0;
    Owner* m8;
};
extern char data_1c31358;
extern char data_1c47078;
extern char data_1c49c20;
void C_1057270::f_1057270(C_1057270_1* x1, C_1057270_2* x2) {
    sub_0fab9d0(x1);
    m0 = &data_1c31358;
    void* x9_1 = x1->m18;
    Owner* x21_2 = x1->m20;
    if (x21_2) {
        x21_2->__add_shared();
        m48 = x9_1;
        m50 = x21_2;
        x21_2->__add_weak();
        x21_2->__release_shared();
    } else {
        m48 = x9_1;
        m50 = nullptr;
    }
    m0 = &data_1c49c20;
    m58 = &data_1c47078;
    mb8 = 0;
    m60 = nullptr;
    ma8 = nullptr;
    mb0 = 0xfffffffffffffffful;
    mba = 0;
    mbc = 0;
    mc0 = 0;
    me8 = 0;
    mc8 = nullptr;
    md0 = nullptr;
    *(unsigned short*)((char*)this + 200) = 1;
    *(unsigned char*)((char*)this + 202) = 0;
    mec = 1024;
    m98 = nullptr;
    ma0 = nullptr;
    m88 = nullptr;
    m90 = nullptr;
    m78 = nullptr;
    m80 = nullptr;
    m68 = nullptr;
    m70 = nullptr;
    md8 = nullptr;
    me0 = nullptr;
    mf0 = x2->m0;
    Owner* x8_12 = x2->m8;
    mf8 = x8_12;
    if (x8_12) {
        x8_12->__add_weak();
    }
}
}

namespace at_1057510 {
struct C_1057510_3;
struct C_1057510;
struct C_1057510_1;
struct C_1057510_2;
struct C_1057510_4;
struct C_1057510_5;
struct C_1057510_3 {
    void sub_102b970(void*);
};
struct C_1057510 {
    void f_1057510();
    char _0[0x58];
    C_1057510_3 m58;
    char _59[0x97];
    C_1057510_2* mf0;
    Owner* mf8;
};
struct C_1057510_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_1057510_2 {
    char _0[0x148];
    C_1057510_4* m148;
};
struct C_1057510_4 {
    char _0[0x60];
    C_1057510_5* m60;
};
struct C_1057510_5 {
    char _0[0x10];
    void* m10;
};
void C_1057510::f_1057510() {
    Owner* x0_1;
    C_1057510_1* x0_2;
    C_1057510_2* x8_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = mf8;
    if (x0_1) {
        x0_2 = (C_1057510_1*)x0_1->lock();
        if (x0_2) {
            x8_1 = mf0;
            if (x8_1) {
                cw.on = true;
                m58.sub_102b970(x8_1->m148->m60->m10);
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

namespace at_10575d0 {
struct C_10575d0_1;
struct C_10575d0;
struct C_10575d0_1 {
    void sub_102e800();
};
struct C_10575d0 {
    void f_10575d0() noexcept;
    char _0[0x58];
    C_10575d0_1 m58;
};
void C_10575d0::f_10575d0() noexcept {
    m58.sub_102e800();
}
}

namespace at_10578c0 {
struct C_10578c0_1;
struct C_10578c0;
struct C_10578c0_1 {
    void sub_102abe0();
    void sub_102acd0();
};
struct C_10578c0 {
    void f_10578c0();
    char _0[0x58];
    C_10578c0_1 m58;
    char _59[0x8f];
    unsigned char me8;
    char _e9[0x7];
    void* mf0;
    Owner* mf8;
};
void C_10578c0::f_10578c0() {
    Owner* x0_1;
    Owner* x0_2;
    void* x8_901;
    x0_1 = mf8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x8_901 = nullptr;
    } else {
        x8_901 = mf0;
    }
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_901) {
        if (me8 != 0) {
            cw.on = true;
            m58.sub_102acd0();
            cw.on = false;
        } else {
            cw.on = true;
            m58.sub_102abe0();
            cw.on = false;
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_1057a30 {
struct C_1057a30_1;
struct C_1057a30;
struct C_1057a30_1 {
    void sub_102b250(unsigned);
};
struct C_1057a30 {
    void f_1057a30(unsigned p1);
    char _0[0x58];
    C_1057a30_1 m58;
};
void C_1057a30::f_1057a30(unsigned p1) {
    m58.sub_102b250(p1 & 1);
}
}

namespace at_1057a40 {
struct C_1057a40_1;
struct C_1057a40;
struct C_1057a40_1 {
    void sub_102ae40(unsigned);
};
struct C_1057a40 {
    void f_1057a40();
    char _0[0x58];
    C_1057a40_1 m58;
};
void C_1057a40::f_1057a40() {
    m58.sub_102ae40(0);
}
}

namespace at_1058c60 {
struct C_1058c60 {
    unsigned long f_1058c60(void* x1);
    char _0[0x68];
    void* m68;
};
unsigned long C_1058c60::f_1058c60(void* x1) {
    return (unsigned long)((void*)m68 == (void*)x1);
}
}

namespace at_1058c70 {
struct C_1058c70;
struct C_1058c70_1;
struct C_1058c70_2;
struct C_1058c70_3;
struct C_1058c70 {
    unsigned f_1058c70();
    char _0[0x68];
    C_1058c70_1* m68;
};
struct C_1058c70_1 {
    C_1058c70_2* m0;
};
struct C_1058c70_2 {
    char _0[0x8];
    C_1058c70_3* m8;
};
struct C_1058c70_3 {
    char _0[0x10];
    void* m10;
};
void sub_11273c0();
unsigned C_1058c70::f_1058c70() {
    C_1058c70_1* x8_1 = m68;
    if (x8_1) {
        return (void*)x8_1->m0->m8->m10 == (void*)(void*)sub_11273c0;
    }
    return 0;
}
}

namespace at_1058ca0 {
struct C_1058ca0;
struct C_1058ca0_1;
struct C_1058ca0_2;
struct C_1058ca0_3;
struct C_1058ca0 {
    void f_1058ca0(unsigned p1);
    char _0[0x68];
    C_1058ca0_1* m68;
};
struct C_1058ca0_1 {
    C_1058ca0_3* m0;
};
struct C_1058ca0_2 {
    char _0[0x10];
    void* m10;
};
struct C_1058ca0_3 {
    char _0[0x8];
    C_1058ca0_2* m8;
};
void sub_11273a0();
void sub_11273c0();
void C_1058ca0::f_1058ca0(unsigned p1) {
    void* x10_2;
    C_1058ca0_1* x8_1 = m68;
    if (x8_1) {
        C_1058ca0_2* x8_3 = x8_1->m0->m8;
        void* x9_1 = x8_3->m10;
        if (!((unsigned long)p1 >> 0 & 1)) {
            x10_2 = (void*)sub_11273a0;
            if (x9_1 != x10_2) {
                x8_3->m10 = x10_2;
                return;
            }
            return;
        }
        x10_2 = (void*)sub_11273c0;
        if (x9_1 == x10_2) {
            return;
        }
        x8_3->m10 = x10_2;
        return;
    }
}
}

namespace at_1058db0 {
struct C_1058db0;
struct C_1058db0_1;
struct C_1058db0_2;
struct C_1058db0_3;
struct C_1058db0 {
    void f_1058db0() noexcept;
    char _0[0x68];
    C_1058db0_1* m68;
};
struct C_1058db0_1 {
    C_1058db0_3* m0;
};
struct C_1058db0_2 {
    float m0;
    float m4;
    float m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1058db0_3 {
    char _0[0x8];
    C_1058db0_2* m8;
};
void C_1058db0::f_1058db0() noexcept {
    C_1058db0_1* x8_1 = m68;
    if (x8_1) {
        C_1058db0_2* x19_1 = x8_1->m0->m8;
        float s1_1 = x19_1->m4;
        float s2_1 = x19_1->m8;
        void* x8_3 = x19_1->m10;
        void* x0_1 = x19_1->m18;
        x19_1->m0 = ((float (*)(unsigned long, float, float, float))x8_3)((unsigned long)x0_1, fundef, s1_1, s2_1);
    }
}
}

namespace at_1058df0 {
struct C_1058df0;
struct C_1058df0_1;
struct C_1058df0_2;
struct C_1058df0_3;
struct C_1058df0 {
    float f_1058df0();
    char _0[0x68];
    C_1058df0_1* m68;
};
struct C_1058df0_1 {
    C_1058df0_2* m0;
};
struct C_1058df0_2 {
    char _0[0x8];
    C_1058df0_3* m8;
};
struct C_1058df0_3 {
    float m0;
};
float C_1058df0::f_1058df0() {
    C_1058df0_1* x8_1 = m68;
    if (x8_1) {
        return x8_1->m0->m8->m0;
    }
    return 0.0f;
}
}

namespace at_1058e10 {
struct C_1058e10;
struct C_1058e10_1;
struct C_1058e10_2;
struct C_1058e10_3;
struct C_1058e10 {
    float f_1058e10();
    char _0[0x68];
    C_1058e10_1* m68;
};
struct C_1058e10_1 {
    C_1058e10_2* m0;
};
struct C_1058e10_2 {
    char _0[0x8];
    C_1058e10_3* m8;
};
struct C_1058e10_3 {
    char _0[0x8];
    float m8;
};
float C_1058e10::f_1058e10() {
    C_1058e10_1* x8_1 = m68;
    if (x8_1) {
        return x8_1->m0->m8->m8;
    }
    return 0.0f;
}
}

namespace at_1058e30 {
struct C_1058e30;
struct C_1058e30_1;
struct C_1058e30_2;
struct C_1058e30_3;
struct C_1058e30 {
    void f_1058e30(float s0);
    char _0[0x68];
    C_1058e30_1* m68;
};
struct C_1058e30_1 {
    C_1058e30_2* m0;
};
struct C_1058e30_2 {
    char _0[0x8];
    C_1058e30_3* m8;
};
struct C_1058e30_3 {
    char _0[0xc];
    float mc;
};
void C_1058e30::f_1058e30(float s0) {
    C_1058e30_1* x8_1 = m68;
    if (x8_1) {
        x8_1->m0->m8->mc = s0;
    }
}
}

namespace at_1058e50 {
struct C_1058e50;
struct C_1058e50_1;
struct C_1058e50_2;
struct C_1058e50_3;
struct C_1058e50 {
    float f_1058e50();
    char _0[0x68];
    C_1058e50_1* m68;
};
struct C_1058e50_1 {
    C_1058e50_2* m0;
};
struct C_1058e50_2 {
    char _0[0x8];
    C_1058e50_3* m8;
};
struct C_1058e50_3 {
    char _0[0xc];
    float mc;
};
float C_1058e50::f_1058e50() {
    C_1058e50_1* x8_1 = m68;
    if (x8_1) {
        return x8_1->m0->m8->mc;
    }
    return 0.0f;
}
}

namespace at_1058f80 {
struct C_1058f80_2;
struct C_1058f80;
struct C_1058f80_1;
struct C_1058f80_2 {
    void sub_1032a40();
};
struct C_1058f80 {
    void f_1058f80();
    char _0[0x60];
    C_1058f80_2 m60;
    char _61[0x107];
    void* m168;
    Owner* m170;
};
struct C_1058f80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_1058f80::f_1058f80() {
    Owner* x0_1;
    C_1058f80_1* x0_2;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m170;
    if (x0_1) {
        x0_2 = (C_1058f80_1*)x0_1->lock();
        if (x0_2) {
            if (m168) {
                cw.on = true;
                m60.sub_1032a40();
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

namespace at_1059280 {
struct C_1059280;
struct C_1059280_1;
struct C_1059280_2;
struct C_1059280 {
    C_1059280_1 f_1059280();
    char _0[0x8];
    C_1059280_2* m8;
};
struct C_1059280_1 {
    C_1059280_1() {}
    C_1059280_1(const C_1059280_1&);
    void* m0;
};
struct C_1059280_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_1059280_1 C_1059280::f_1059280() {
    C_1059280_1 result;
    C_1059280_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v35();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_10595b0 {
struct C_10595b0_3;
struct C_10595b0;
struct C_10595b0_1;
struct C_10595b0_2;
struct C_10595b0_3 {
    void sub_1034c90(unsigned, void*);
};
struct C_10595b0 {
    void f_10595b0();
    char _0[0x168];
    C_10595b0_2* m168;
    Owner* m170;
    char _178[0x38];
    C_10595b0_3 m1b0;
    char _1b1[0x17];
    unsigned m1c8;
    char _1cc[0x44];
    unsigned m210;
};
struct C_10595b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_10595b0_2 {
    char _0[0x148];
    void* m148;
};
void C_10595b0::f_10595b0() {
    C_10595b0_1* x19_1;
    Owner* x21_1;
    C_10595b0_2* x22_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x19_1)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x21_1 = m170;
    if (x21_1) {
        x22_1 = m168;
        x21_1->__add_weak();
        x19_1 = (C_10595b0_1*)x21_1->lock();
        x21_1->__release_weak();
        if (x19_1) {
            if (x22_1) {
                cw.on = true;
                m1b0.sub_1034c90(m210, x22_1->m148);
                cw.on = false;
                m210 = m1c8;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x19_1->v2();
            ((Owner*)x19_1)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_1059a90 {
struct C_1059a90;
struct C_1059a90_1;
struct C_1059a90_2;
struct C_1059a90 {
    unsigned f_1059a90();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059a90_2* m1d0;
};
struct C_1059a90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
struct C_1059a90_2 {
    C_1059a90_1* m0;
};
unsigned C_1059a90::f_1059a90() {
    if ((int)m1c8 >= 1) {
        C_1059a90_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v4();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1059ac0 {
struct C_1059ac0;
struct C_1059ac0_1;
struct C_1059ac0_2;
struct C_1059ac0 {
    unsigned f_1059ac0(void* x1);
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059ac0_2* m1d0;
};
struct C_1059ac0_1 {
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
    virtual unsigned v21(void*);
};
struct C_1059ac0_2 {
    C_1059ac0_1* m0;
};
unsigned C_1059ac0::f_1059ac0(void* x1) {
    if ((int)m1c8 >= 1) {
        C_1059ac0_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v21(x1);
        }
        return 0;
    }
    return 0;
}
}

namespace at_1059af0 {
struct C_1059af0;
struct C_1059af0_1;
struct C_1059af0_2;
struct C_1059af0 {
    unsigned f_1059af0();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059af0_2* m1d0;
};
struct C_1059af0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_1059af0_2 {
    C_1059af0_1* m0;
};
unsigned C_1059af0::f_1059af0() {
    if ((int)m1c8 >= 1) {
        C_1059af0_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v5();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1059b20 {
struct C_1059b20_1;
struct C_1059b20;
struct C_1059b20_1 {
    void sub_1034590(unsigned);
};
struct C_1059b20 {
    void f_1059b20(unsigned p1);
    char _0[0x1b0];
    C_1059b20_1 m1b0;
};
void C_1059b20::f_1059b20(unsigned p1) {
    m1b0.sub_1034590(p1 & 1);
}
}

namespace at_1059b30 {
struct C_1059b30;
struct C_1059b30_1;
struct C_1059b30_2;
struct C_1059b30 {
    unsigned f_1059b30();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059b30_2* m1d0;
};
struct C_1059b30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
};
struct C_1059b30_2 {
    C_1059b30_1* m0;
};
unsigned C_1059b30::f_1059b30() {
    if ((int)m1c8 >= 1) {
        C_1059b30_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v7();
        }
        return 0;
    }
    return 0;
}
}

namespace at_1059b60 {
struct C_1059b60;
struct C_1059b60_1;
struct C_1059b60_2;
struct C_1059b60 {
    unsigned f_1059b60(void* x1);
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059b60_2* m1d0;
};
struct C_1059b60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(void*);
};
struct C_1059b60_2 {
    C_1059b60_1* m0;
};
unsigned C_1059b60::f_1059b60(void* x1) {
    if ((int)m1c8 >= 1) {
        C_1059b60_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v8(x1);
        }
        return 0;
    }
    return 0;
}
}

namespace at_1059ba0 {
struct C_1059ba0;
struct C_1059ba0_1;
struct C_1059ba0_2;
struct C_1059ba0 {
    float f_1059ba0();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059ba0_2* m1d0;
};
struct C_1059ba0_1 {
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
    virtual float v10();
};
struct C_1059ba0_2 {
    C_1059ba0_1* m0;
};
float C_1059ba0::f_1059ba0() {
    if ((int)m1c8 >= 1) {
        C_1059ba0_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v10();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1059bd0 {
struct C_1059bd0;
struct C_1059bd0_1;
struct C_1059bd0_2;
struct C_1059bd0 {
    float f_1059bd0();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059bd0_2* m1d0;
};
struct C_1059bd0_1 {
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
    virtual float v11();
};
struct C_1059bd0_2 {
    C_1059bd0_1* m0;
};
float C_1059bd0::f_1059bd0() {
    if ((int)m1c8 >= 1) {
        C_1059bd0_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v11();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1059c10 {
struct C_1059c10;
struct C_1059c10_1;
struct C_1059c10_2;
struct C_1059c10 {
    float f_1059c10();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059c10_2* m1d0;
};
struct C_1059c10_1 {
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
    virtual float v13();
};
struct C_1059c10_2 {
    C_1059c10_1* m0;
};
float C_1059c10::f_1059c10() {
    if ((int)m1c8 >= 1) {
        C_1059c10_1* x0_1 = m1d0->m0;
        if (x0_1) {
            return x0_1->v13();
        }
        return 0.0f;
    }
    return 0.0f;
}
}

namespace at_1059c40 {
struct C_1059c40;
struct C_1059c40_1;
struct C_1059c40 {
    void f_1059c40();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    unsigned long m1d0;
    char _1d8[0x30];
    unsigned char m208;
};
struct C_1059c40_1 {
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
};
void C_1059c40::f_1059c40() {
    m208 = 1;
    if ((int)m1c8 >= 1) {
        unsigned long x20_1 = 0;
        do {
            (*(C_1059c40_1**)((char*)m1d0 + (x20_1 << 3)))->v15();
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)m1c8);
    }
}
}

namespace at_1059ca0 {
struct C_1059ca0;
struct C_1059ca0_1;
struct C_1059ca0 {
    void f_1059ca0();
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    unsigned long m1d0;
    char _1d8[0x30];
    unsigned char m208;
};
struct C_1059ca0_1 {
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
};
void C_1059ca0::f_1059ca0() {
    unsigned t1 = m1c8;
    m208 = 0;
    if ((int)t1 >= 1) {
        unsigned long x20_1 = 0;
        do {
            (*(C_1059ca0_1**)((char*)m1d0 + (x20_1 << 3)))->v16();
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)m1c8);
    }
}
}

namespace at_1059d10 {
struct C_1059d10_0;
struct C_1059d10_1;
struct C_1059d10_2;
struct C_1059d10_3;
struct C_1059d10_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
    virtual unsigned v8(unsigned);
};
struct C_1059d10_1 {
    C_1059d10_2* m0;
    char _8[0x1c0];
    unsigned m1c8;
    char _1cc[0x4];
    C_1059d10_3* m1d0;
};
struct C_1059d10_2 {
    char _0[0xa0];
    void* ma0;
};
struct C_1059d10_3 {
    C_1059d10_0* m0;
};
unsigned f_1059d10(C_1059d10_1* x0) {
    unsigned t1;
    unsigned x0_1;
    C_1059d10_0* x0_2;
    x0_1 = ((unsigned (*)(unsigned))x0->m0->ma0)((unsigned)(unsigned long)x0);
    t1 = x0->m1c8;
    if (!(x0_1 >> 0 & 1)) {
        goto L1059d68;
    }
n1:;
    if ((int)t1 < 1) {
        goto L1059d90;
    }
n2:;
    x0_2 = x0->m1d0->m0;
    if (!x0_2) {
        goto L1059d5c;
    }
n3:;
    x0_2 = (C_1059d10_0*)((int)x0_2->v7() > 0);
L1059d5c:;
    return (unsigned)(unsigned long)x0_2;
L1059d68:;
    if ((int)t1 < 1) {
        goto L1059d90;
    }
n4:;
    x0_2 = x0->m1d0->m0;
    if (!x0_2) {
        goto L1059d5c;
    }
n5:;
    return x0_2->v8(0);
L1059d90:;
    x0_2 = nullptr;
    goto L1059d5c;
}
}

namespace at_1059dc0 {
struct C_1059dc0_2;
struct C_1059dc0;
struct C_1059dc0_1;
struct C_1059dc0_2 {
    void sub_10343b0();
};
struct C_1059dc0 {
    void f_1059dc0();
    char _0[0x168];
    void* m168;
    Owner* m170;
    char _178[0x38];
    C_1059dc0_2 m1b0;
};
struct C_1059dc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_1059dc0::f_1059dc0() {
    C_1059dc0_1* x19_1;
    Owner* x21_1;
    void* x22_1;
    auto cw_ = [&]() INLINE {
        ((Owner*)x19_1)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x21_1 = m170;
    if (x21_1) {
        x22_1 = m168;
        x21_1->__add_weak();
        x19_1 = (C_1059dc0_1*)x21_1->lock();
        x21_1->__release_weak();
        if (x19_1) {
            if (x22_1) {
                cw.on = true;
                m1b0.sub_10343b0();
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x19_1->v2();
            ((Owner*)x19_1)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_105a5a0 {
struct C_105a5a0;
struct C_105a5a0_1;
struct C_105a5a0_2;
struct C_105a5a0 {
    C_105a5a0_1 f_105a5a0();
    char _0[0x8];
    C_105a5a0_2* m8;
};
struct C_105a5a0_1 {
    C_105a5a0_1() {}
    C_105a5a0_1(const C_105a5a0_1&);
    void* m0;
};
struct C_105a5a0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_105a5a0_1 C_105a5a0::f_105a5a0() {
    C_105a5a0_1 result;
    C_105a5a0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v35();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_105afa0 {
struct C_105afa0;
struct C_105afa0_1;
struct C_105afa0_2;
struct C_105afa0_3;
struct C_105afa0 {
    void sub_0fb63e0();
    void f_105afa0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    unsigned char me0;
    char _e1[0x67];
    C_105afa0_2* m148;
    Owner* m150;
    C_105afa0_1* m158;
    Owner* m160;
    char _168[0x184];
    unsigned char m2ec;
};
struct C_105afa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_105afa0_2 {
    char _0[0x80];
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    char _b0[0x1be];
    unsigned char m26e;
};
struct C_105afa0_3 {
    C_105afa0_2* m0;
    Owner* m8;
};
void C_105afa0::f_105afa0() {
    Owner* x0_1;
    Owner* x0_2;
    void* x10_1;
    C_105afa0_1* x20_1;
    Owner* x20_2;
    C_105afa0_2* x22_1;
    void* x8_4;
    C_105afa0_2* x8_6;
    Owner* x8_7;
    void* x9_2;
    C_105afa0_3 fr0;
    x0_1 = m160;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x20_1 = nullptr;
    } else {
        x20_1 = m158;
    }
    if (x20_1) {
        x22_1 = m148;
        if (me0 != 0) {
            [&]() INLINE noexcept { sub_0fb63e0(); }();
        }
        x22_1->m88 = mb8;
        x22_1->m80 = mb0;
        x8_4 = mc8;
        x22_1->ma8 = md8;
        x9_2 = mc0;
        x10_1 = md0;
        x22_1->ma0 = x10_1;
        x22_1->m98 = x8_4;
        x22_1->m90 = x9_2;
        x22_1->m26e = 1;
        x8_6 = m148;
        m2ec = 0;
        fr0.m0 = x8_6;
        x8_7 = m150;
        fr0.m8 = x8_7;
        if (x8_7) {
            x8_7->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x21_2e = fr0.m8;
            if (x21_2e) {
                x21_2e->__release_shared();
            }
            x0_2->__release_shared();
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x20_1->v2(&fr0);
        c4.on = false;
        }
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_105b890 {
struct C_105b890;
struct C_105b890_1;
struct C_105b890 {
    unsigned long f_105b890();
    char _0[0x148];
    C_105b890_1* m148;
};
struct C_105b890_1 {
    char _0[0x370];
    unsigned char m370;
};
unsigned long C_105b890::f_105b890() {
    return (unsigned long)m148->m370;
}
}

namespace at_105b920 {
struct C_105b920;
struct C_105b920_1;
struct C_105b920_2;
struct C_105b920 {
    void f_105b920(unsigned p1);
    char _0[0x148];
    C_105b920_1* m148;
};
struct C_105b920_1 {
    C_105b920_2* m0;
};
struct C_105b920_2 {
    char _0[0x48];
    void* m48;
    void* m50;
};
void C_105b920::f_105b920(unsigned p1) {
    C_105b920_1* x0_1 = m148;
    C_105b920_2* x8_1 = x0_1->m0;
    if ((unsigned long)p1 >> 0 & 1) {
        ((void (*)(unsigned long, unsigned))x8_1->m48)((unsigned long)x0_1, 1);
        return;
    }
    ((void (*)(unsigned long, unsigned))x8_1->m50)((unsigned long)x0_1, 1);
}
}

namespace at_105b950 {
struct C_105b950;
struct C_105b950_1;
struct C_105b950 {
    void f_105b950(unsigned p1);
    char _0[0x148];
    C_105b950_1* m148;
};
struct C_105b950_1 {
    char _0[0x269];
    unsigned char m269;
    char _26a[0x6];
    unsigned m270;
};
void C_105b950::f_105b950(unsigned p1) {
    C_105b950_1* x8_1 = m148;
    x8_1->m269 = p1 & 1;
    x8_1->m270 = 2147483647;
}
}

namespace at_105b970 {
struct C_105b970;
struct C_105b970_1;
struct C_105b970 {
    void f_105b970(unsigned p1);
    char _0[0x148];
    C_105b970_1* m148;
};
struct C_105b970_1 {
    char _0[0x26a];
    unsigned char m26a;
};
void C_105b970::f_105b970(unsigned p1) {
    C_105b970_1* x8_1 = m148;
    x8_1->m26a = p1 & 1;
}
}

namespace at_105b980 {
struct C_105b980;
struct C_105b980_1;
struct C_105b980 {
    void f_105b980(unsigned p1);
    char _0[0x148];
    C_105b980_1* m148;
};
struct C_105b980_1 {
    char _0[0x26b];
    unsigned char m26b;
};
void C_105b980::f_105b980(unsigned p1) {
    C_105b980_1* x8_1 = m148;
    x8_1->m26b = p1 & 1;
}
}

namespace at_105b990 {
struct C_105b990;
struct C_105b990_1;
struct C_105b990 {
    void f_105b990(unsigned p1);
    char _0[0x148];
    C_105b990_1* m148;
};
struct C_105b990_1 {
    char _0[0x26f];
    unsigned char m26f;
    unsigned m270;
};
void C_105b990::f_105b990(unsigned p1) {
    C_105b990_1* x8_1 = m148;
    x8_1->m26f = p1 & 1;
    x8_1->m270 = 2147483647;
}
}

namespace at_105b9d0 {
struct C_105b9d0;
struct C_105b9d0_1;
struct C_105b9d0 {
    unsigned long f_105b9d0();
    char _0[0x148];
    C_105b9d0_1* m148;
};
struct C_105b9d0_1 {
    char _0[0x266];
    unsigned char m266;
};
unsigned long C_105b9d0::f_105b9d0() {
    return (unsigned long)m148->m266;
}
}

namespace at_105b9e0 {
struct C_105b9e0;
struct C_105b9e0_1;
struct C_105b9e0 {
    void f_105b9e0(unsigned p1);
    char _0[0x148];
    C_105b9e0_1* m148;
};
struct C_105b9e0_1 {
    char _0[0x266];
    unsigned char m266;
};
void C_105b9e0::f_105b9e0(unsigned p1) {
    C_105b9e0_1* x8_1 = m148;
    x8_1->m266 = p1 & 1;
}
}

namespace at_105b9f0 {
struct C_105b9f0;
struct C_105b9f0_1;
struct C_105b9f0 {
    unsigned long f_105b9f0();
    char _0[0x148];
    C_105b9f0_1* m148;
};
struct C_105b9f0_1 {
    char _0[0x279];
    unsigned char m279;
};
unsigned long C_105b9f0::f_105b9f0() {
    return (unsigned long)m148->m279;
}
}

namespace at_105c130 {
struct C_105c130;
struct C_105c130_1;
struct C_105c130 {
    void f_105c130();
    char _0[0x8];
    C_105c130_1* m8;
};
struct C_105c130_1 {
    char _0[0x2ec];
    unsigned char m2ec;
};
void C_105c130::f_105c130() {
    m8->m2ec = 1;
}
}

}
// family 0x1050130 _ZN3per10at_10501309C_10501309f_1050130Ev
// family 0x1050910 _ZN3per10at_10509109C_10509109f_1050910Ev
// family 0x10509f0 _ZN3per10at_10509f09C_10509f09f_10509f0Ev
// family 0x1050c20 _ZN3per10at_1050c209C_1050c209f_1050c20Ev
// family 0x1052230 _ZN3per10at_10522309f_1052230EPNS0_11C_1052230_3Ej
// family 0x1052460 _ZN3per10at_10524609C_10524609f_1052460Ev
// family 0x1052470 _ZN3per10at_10524709C_10524709f_1052470Ev
// family 0x1052820 _ZN3per10at_10528209f_1052820Emj
// family 0x10528c0 _ZN3per10at_10528c09f_10528c0EPNS0_11C_10528c0_1E
// family 0x1052ce0 _ZN3per10at_1052ce09f_1052ce0EPvPNS0_11C_1052ce0_0E
// family 0x1052f40 _ZN3per10at_1052f409C_1052f409f_1052f40EPvPNS0_11C_1052f40_1E
// family 0x1052f60 _ZN3per10at_1052f609f_1052f60EPvS1_
// family 0x1053050 _ZN3per10at_10530509C_10530509f_1053050EPvPNS0_11C_1053050_6E
// family 0x1053390 _ZN3per10at_10533909C_10533909f_1053390Ev
// family 0x1053bf0 _ZN3per10at_1053bf09C_1053bf09f_1053bf0Ev
// family 0x1053e20 _ZN3per10at_1053e209C_1053e209f_1053e20EPv
// family 0x1053e30 _ZN3per10at_1053e309C_1053e309f_1053e30Ev
// family 0x1053e50 _ZN3per10at_1053e509C_1053e509f_1053e50Ej
// family 0x1053f10 _ZN3per10at_1053f109C_1053f109f_1053f10Ev
// family 0x1053f30 _ZN3per10at_1053f309C_1053f309f_1053f30Ev
// family 0x1053f50 _ZN3per10at_1053f509C_1053f509f_1053f50Ev
// family 0x1053f70 _ZN3per10at_1053f709C_1053f709f_1053f70Ev
// family 0x1053f90 _ZN3per10at_1053f909C_1053f909f_1053f90Ev
// family 0x1054230 _ZN3per10at_10542309C_10542309f_1054230Ev
// family 0x1054510 _ZN3per10at_10545109C_10545109f_1054510Ev
// family 0x10553a0 _ZN3per10at_10553a09C_10553a09f_10553a0Ev
// family 0x10555e0 _ZN3per10at_10555e09C_10555e09f_10555e0EPv
// family 0x1055600 _ZN3per10at_10556009C_10556009f_1055600Ev
// family 0x1055630 _ZN3per10at_10556309C_10556309f_1055630Ej
// family 0x1055660 _ZN3per10at_10556609C_10556609f_1055660Ev
// family 0x1055690 _ZN3per10at_10556909C_10556909f_1055690Ev
// family 0x10556c0 _ZN3per10at_10556c09C_10556c09f_10556c0Ev
// family 0x10556f0 _ZN3per10at_10556f09C_10556f09f_10556f0Ev
// family 0x1055720 _ZN3per10at_10557209C_10557209f_1055720Ev
// family 0x1055750 _ZN3per10at_10557509C_10557509f_1055750Ev
// family 0x1055780 _ZN3per10at_10557809C_10557809f_1055780Ev
// family 0x10557b0 _ZN3per10at_10557b09C_10557b09f_10557b0Ev
// family 0x10557e0 _ZN3per10at_10557e09C_10557e09f_10557e0Ev
// family 0x1055810 _ZN3per10at_10558109C_10558109f_1055810Ev
// family 0x1056990 _ZN3per10at_10569909C_10569909f_1056990EPNS0_11C_1056990_2E
// family 0x1056cd0 _ZN3per10at_1056cd09C_1056cd09f_1056cd0Ev
// family 0x1057120 _ZN3per10at_10571209C_10571209f_1057120Ev
// family 0x1057270 _ZN3per10at_10572709C_10572709f_1057270EPNS0_11C_1057270_1EPNS0_11C_1057270_2E
// family 0x1057510 _ZN3per10at_10575109C_10575109f_1057510Ev
// family 0x10575d0 _ZN3per10at_10575d09C_10575d09f_10575d0Ev
// family 0x10578c0 _ZN3per10at_10578c09C_10578c09f_10578c0Ev
// family 0x1057a30 _ZN3per10at_1057a309C_1057a309f_1057a30Ej
// family 0x1057a40 _ZN3per10at_1057a409C_1057a409f_1057a40Ev
// family 0x1058c60 _ZN3per10at_1058c609C_1058c609f_1058c60EPv
// family 0x1058c70 _ZN3per10at_1058c709C_1058c709f_1058c70Ev
// family 0x1058ca0 _ZN3per10at_1058ca09C_1058ca09f_1058ca0Ej
// family 0x1058db0 _ZN3per10at_1058db09C_1058db09f_1058db0Ev
// family 0x1058df0 _ZN3per10at_1058df09C_1058df09f_1058df0Ev
// family 0x1058e10 _ZN3per10at_1058e109C_1058e109f_1058e10Ev
// family 0x1058e30 _ZN3per10at_1058e309C_1058e309f_1058e30Ef
// family 0x1058e50 _ZN3per10at_1058e509C_1058e509f_1058e50Ev
// family 0x1058f80 _ZN3per10at_1058f809C_1058f809f_1058f80Ev
// family 0x1059280 _ZN3per10at_10592809C_10592809f_1059280Ev
// family 0x10595b0 _ZN3per10at_10595b09C_10595b09f_10595b0Ev
// family 0x1059a90 _ZN3per10at_1059a909C_1059a909f_1059a90Ev
// family 0x1059ac0 _ZN3per10at_1059ac09C_1059ac09f_1059ac0EPv
// family 0x1059af0 _ZN3per10at_1059af09C_1059af09f_1059af0Ev
// family 0x1059b20 _ZN3per10at_1059b209C_1059b209f_1059b20Ej
// family 0x1059b30 _ZN3per10at_1059b309C_1059b309f_1059b30Ev
// family 0x1059b60 _ZN3per10at_1059b609C_1059b609f_1059b60EPv
// family 0x1059ba0 _ZN3per10at_1059ba09C_1059ba09f_1059ba0Ev
// family 0x1059bd0 _ZN3per10at_1059bd09C_1059bd09f_1059bd0Ev
// family 0x1059c10 _ZN3per10at_1059c109C_1059c109f_1059c10Ev
// family 0x1059c40 _ZN3per10at_1059c409C_1059c409f_1059c40Ev
// family 0x1059ca0 _ZN3per10at_1059ca09C_1059ca09f_1059ca0Ev
// family 0x1059d10 _ZN3per10at_1059d109f_1059d10EPNS0_11C_1059d10_1E
// family 0x1059dc0 _ZN3per10at_1059dc09C_1059dc09f_1059dc0Ev
// family 0x105a5a0 _ZN3per10at_105a5a09C_105a5a09f_105a5a0Ev
// family 0x105afa0 _ZN3per10at_105afa09C_105afa09f_105afa0Ev
// family 0x105b890 _ZN3per10at_105b8909C_105b8909f_105b890Ev
// family 0x105b920 _ZN3per10at_105b9209C_105b9209f_105b920Ej
// family 0x105b950 _ZN3per10at_105b9509C_105b9509f_105b950Ej
// family 0x105b970 _ZN3per10at_105b9709C_105b9709f_105b970Ej
// family 0x105b980 _ZN3per10at_105b9809C_105b9809f_105b980Ej
// family 0x105b990 _ZN3per10at_105b9909C_105b9909f_105b990Ej
// family 0x105b9d0 _ZN3per10at_105b9d09C_105b9d09f_105b9d0Ev
// family 0x105b9e0 _ZN3per10at_105b9e09C_105b9e09f_105b9e0Ej
// family 0x105b9f0 _ZN3per10at_105b9f09C_105b9f09f_105b9f0Ev
// family 0x105c130 _ZN3per10at_105c1309C_105c1309f_105c130Ev
