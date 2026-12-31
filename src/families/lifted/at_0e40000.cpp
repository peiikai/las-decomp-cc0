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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace mem {
struct IMPORT StandardAllocator { void Free(void*) noexcept; };
}}

namespace per {
namespace at_e40020 {
struct C_e40020;
struct C_e40020_1;
struct C_e40020_2;
struct C_e40020 {
    void sub_0e405b0();
    void sub_10ce5a0(void*, void*);
    void f_e40020(C_e40020_2* x1, void* x2);
};
struct C_e40020_1 {
    void* m0;
    Owner* m8;
};
struct C_e40020_2 {
    void* m0;
    Owner* m8;
};
void C_e40020::f_e40020(C_e40020_2* x1, void* x2) {
    C_e40020_1 fr0;
    Owner* x20_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_weak();
        sub_10ce5a0(&fr0, x2);
        x20_1->__release_weak();
    } else {
        sub_10ce5a0(&fr0, x2);
    }
    sub_0e405b0();
}
}

namespace at_e40240 {
struct C_e40240_0;
struct C_e40240_1;
struct C_e40240_2;
struct C_e40240_3;
struct C_e40240_4;
struct C_e40240_5;
struct C_e40240_6;
struct C_e40240_0 {
    unsigned m0;
};
struct C_e40240_1 {
    void sub_0e403f0(void*);
    char _0[0x8];
    Owner* m8;
    C_e40240_0* m10;
};
struct C_e40240_2 {
    void* m0;
    unsigned long m8;
};
struct C_e40240_3 {
    void* m0;
};
struct C_e40240_4 {
    void sub_10cf440(void*, unsigned);
    char _0[0x8];
    Owner* m8;
    void* m10;
};
struct C_e40240_5 {
    void sub_0e40500(void*, void*);
    void* m0;
    void* m8;
    unsigned char m10;
    unsigned char m11;
    char _12[0x2e];
    unsigned long m40;
};
struct C_e40240_6 {
    void* m0;
    void* m8;
};
extern char data_16b6f7f;
extern __attribute__((aligned(8))) C_e40240_6 data_16cede7;
void f_e40240(void* x0, C_e40240_5* x1) {
    Owner* x19_2;
    Owner* x19_3;
    C_e40240_0* x8_1;
    void* x8_7;
    void* x9_8;
    C_e40240_1 fr38;
    C_e40240_2 fr28;
    C_e40240_3 fr20;
    C_e40240_4 fr8;
    fr38.sub_0e403f0(x0);
    x8_1 = fr38.m10;
    if (x8_1) {
        fr28.m0 = &data_16b6f7f;
        fr28.m8 = 14;
        fr8.sub_10cf440(x0, x8_1->m0);
        fr20.m0 = fr8.m10;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr8.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
            Owner* x20_3e = fr38.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x1->sub_0e40500(&fr28, &fr20);
        c4.on = false;
        }
        x19_2 = fr8.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        x1->m40 = 17;
        x1->m10 = 97;
        x8_7 = data_16cede7.m0;
        x9_8 = data_16cede7.m8;
        x1->m11 = 0;
        x1->m0 = x8_7;
        x1->m8 = x9_8;
    }
    x19_3 = fr38.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
}
}

namespace at_e40a50 {
void sub_0e40a00();
void sub_0e46860();
extern char data_1cc1b10;
extern char data_1cc1b40;
unsigned long f_e40a50(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0e46860();
    if ((void*)x1 != (void*)&data_1cc1b40) {
        sub_0e40a00();
        x0_1 = (void*)x1 == (void*)&data_1cc1b10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_e40ac0 {
struct C_e40ac0_1;
struct C_e40ac0;
struct C_e40ac0_1 {
    void sub_107ddd0();
};
struct C_e40ac0 {
    void f_e40ac0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x18];
    Owner* m30;
    char _38[0x10];
    C_e40ac0_1 m48;
    char _49[0x7];
    void* m50;
    Owner* m58;
};
extern char data_1c263d8;
extern char data_1c513a8;
void C_e40ac0::f_e40ac0() {
    Owner* x20_1 = m58;
    m0 = &data_1c263d8;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
        Owner* x20_2 = m58;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    m48.sub_107ddd0();
    Owner* x0_2 = m30;
    m0 = &data_1c513a8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
        return;
    }
}
}

namespace at_e40ba0 {
struct C_e40ba0_1;
struct C_e40ba0;
struct C_e40ba0_1 {
    void sub_107ddd0();
};
struct C_e40ba0 {
    void f_e40ba0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x18];
    Owner* m30;
    char _38[0x10];
    C_e40ba0_1 m48;
    char _49[0x7];
    void* m50;
    Owner* m58;
};
extern char data_1c263d8;
extern char data_1c513a8;
void C_e40ba0::f_e40ba0() {
    Owner* x20_1 = m58;
    m0 = &data_1c263d8;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
        Owner* x20_2 = m58;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    m48.sub_107ddd0();
    Owner* x0_2 = m30;
    m0 = &data_1c513a8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_e426e0 {
struct C_e426e0;
struct C_e426e0_1;
struct C_e426e0_2;
struct C_e426e0_3;
struct C_e426e0_4;
struct C_e426e0 {
    unsigned f_e426e0();
    char _0[0x48];
    C_e426e0_1* m48;
    char _50[0x44];
    unsigned char m94;
    unsigned char m95;
    unsigned char m96;
};
struct C_e426e0_1 {
    C_e426e0_2* sub_1188d80();
    C_e426e0_3* sub_1188db0();
    C_e426e0_4* m0;
    unsigned m8;
    char _c[0xc];
    unsigned m18;
    unsigned m1c;
};
struct C_e426e0_2 {
    void sub_1188be0();
    char _0[0xa];
    unsigned char ma;
};
struct C_e426e0_3 {
    char _0[0xc];
    unsigned char mc;
    char _d[0x16f];
    unsigned m17c;
};
struct C_e426e0_4 {
    char _0[0x2c];
    unsigned m2c;
};
unsigned C_e426e0::f_e426e0() {
    C_e426e0_1* x0_1;
    C_e426e0_2* x0_11;
    C_e426e0_1* x0_12;
    C_e426e0_3* x0_13;
    C_e426e0_2* x0_15;
    C_e426e0_3* x0_2;
    C_e426e0_1* x0_3;
    C_e426e0_3* x0_4;
    C_e426e0_2* x0_6;
    C_e426e0_1* x0_8;
    C_e426e0_3* x0_9;
    C_e426e0_4* x8_1;
    C_e426e0_4* x8_12;
    C_e426e0_1* x8_17;
    unsigned x8_19;
    C_e426e0_4* x8_20;
    C_e426e0_4* x8_5;
    unsigned x9_1;
    unsigned x9_2;
    unsigned x9_3;
    unsigned x9_4;
    x0_1 = m48;
    if (!x0_1) {
        goto Le4278c;
    }
n1:;
    x8_1 = x0_1->m0;
    if (!x8_1) {
        goto Le4278c;
    }
n2:;
    x9_1 = x0_1->m8;
    if (x9_1 != x8_1->m2c) {
        goto Le4278c;
    }
n3:;
    x0_2 = x0_1->sub_1188db0();
    if (!x0_2 || (int)x0_2->m17c < 1 || x0_2->mc == 0) {
        goto Le4278c;
    }
n6:;
    x0_3 = m48;
    if (!x0_3) {
        goto Le4277c;
    }
n7:;
    x8_5 = x0_3->m0;
    if (!x8_5) {
        goto Le4277c;
    }
n8:;
    x9_2 = x0_3->m8;
    if (x9_2 != x8_5->m2c) {
        goto Le4277c;
    }
n9:;
    x0_4 = x0_3->sub_1188db0();
    if (!x0_4 || (int)x0_4->m17c < 1 || x0_4->mc == 0) {
        goto Le4277c;
    }
n12:;
    x0_6 = m48->sub_1188d80();
    if (x0_6 && x0_6->ma == 0) {
        goto Le4279c;
    }
Le4277c:;
    if (m95 == 0) {
        goto Le427fc;
    }
Le42784:;
    if (m96 != 0) {
        goto Le427fc;
    }
Le4278c:;
    return 0;
Le4279c:;
    x0_8 = m48;
    if (!x0_8) {
        goto Le4277c;
    }
n17:;
    x8_12 = x0_8->m0;
    if (!x8_12) {
        goto Le4277c;
    }
n18:;
    x9_3 = x0_8->m8;
    if (x9_3 != x8_12->m2c) {
        goto Le4277c;
    }
n19:;
    x0_9 = x0_8->sub_1188db0();
    if (!x0_9 || (int)x0_9->m17c < 1 || x0_9->mc == 0) {
        goto Le4277c;
    }
n22:;
    x0_11 = m48->sub_1188d80();
    if (!x0_11) {
        goto Le4277c;
    }
n23:;
    x0_11->ma = 1;
    x8_17 = m48;
    x8_17->m1c = 0;
    if (m95 != 0) {
        goto Le42784;
    }
Le427fc:;
    x8_19 = m94;
    x0_12 = m48;
    if (x8_19 == 0) {
        goto Le42854;
    }
n25:;
    if (!x0_12) {
        goto Le4278c;
    }
n26:;
    x8_20 = x0_12->m0;
    if (!x8_20) {
        goto Le4278c;
    }
n27:;
    x9_4 = x0_12->m8;
    if (x9_4 != x8_20->m2c) {
        goto Le4278c;
    }
n28:;
    x0_13 = x0_12->sub_1188db0();
    if (!x0_13 || (int)x0_13->m17c < 1 || x0_13->mc == 0) {
        goto Le4278c;
    }
n31:;
    x0_15 = m48->sub_1188d80();
    if (!x0_15) {
        goto Le4278c;
    }
n32:;
    x0_15->sub_1188be0();
    goto Le4278c;
Le42854:;
    if (!x0_12) {
        goto Le4278c;
    }
n33:;
    x0_12->m18 = x0_12->m18 | 1;
    goto Le4278c;
}
}

namespace at_e43540 {
struct C_e43540;
struct C_e43540_1;
struct C_e43540_2;
struct C_e43540 {
    bool f_e43540();
    char _0[0x96];
    unsigned char m96;
};
struct C_e43540_1 {
    void sub_10cf3a0(void*);
    C_e43540_2* m0;
    Owner* m8;
};
struct C_e43540_2 {
    char _0[0x41];
    unsigned char m41;
};
bool C_e43540::f_e43540() {
    bool x19_1;
    C_e43540_1 fr0;
    if (m96 != 0) {
        x19_1 = 1;
    } else {
        fr0.sub_10cf3a0(this);
        C_e43540_2* x8_2 = fr0.m0;
        x19_1 = x8_2 && x8_2->m41 == 0;
        Owner* x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    return x19_1;
}
}

namespace at_e45eb0 {
struct C_e45eb0_0;
struct C_e45eb0_1;
struct C_e45eb0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e45eb0_1 {
    void sub_0e457c0(void*);
    void sub_10cf5f0(void*);
    char _0[0x8];
    C_e45eb0_0* m8;
    void* m10;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void f_e45eb0(void* x0) {
    C_e45eb0_0* x19_1;
    C_e45eb0_0* x20_2;
    C_e45eb0_0* x21_1;
    C_e45eb0_1 fr8;
    fr8.sub_10cf5f0(x0);
    if (!fr8.m10) {
        goto Le46014;
    }
n1:;
    x19_1 = fr8.m8;
    if (!x19_1) {
        goto Le45f3c;
    }
n2:;
    ((Owner*)x19_1)->__add_shared();
    ((Owner*)x19_1)->__add_shared();
    ((Owner*)x19_1)->__release_shared();
    goto tail2;
Le45f3c:;
    fr8.sub_0e457c0(x0);
    x20_2 = fr8.m8;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le45f98;
    }
Le45f68:;
    if (!x19_1) {
        goto Le45f84;
    }
Le45f6c:;
    ((Owner*)x19_1)->__release_shared();
Le45f84:;
    return;
Le45f98:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x19_1) {
        goto Le45f6c;
    }
    goto Le45f84;
Le45fdc:;
    ((Owner*)x21_1)->__release_shared();
    goto Le45f3c;
Le46014:;
    x19_1 = nullptr;
tail2:;
    x21_1 = fr8.m8;
    if (x21_1) {
        goto Le45fdc;
    }
    goto Le45f3c;
}
}

namespace at_e468b0 {
void sub_0e40a00();
void sub_0e49a50();
extern char data_1cc1b10;
extern char data_1cc1b50;
unsigned long f_e468b0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0e49a50();
    if ((void*)x1 != (void*)&data_1cc1b50) {
        sub_0e40a00();
        x0_1 = (void*)x1 == (void*)&data_1cc1b10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_e46920 {
struct C_e46920;
struct C_e46920_1;
struct C_e46920 {
    void sub_0e47cf0();
    void sub_10ce540() noexcept;
    void f_e46920() noexcept;
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x18];
    Owner* m30;
    char _38[0x18];
    void* m50;
    C_e46920_1* m58;
};
struct C_e46920_1 {
    void sub_00cec30() noexcept;
};
extern char data_1c26470;
extern char data_1c513a8;
void C_e46920::f_e46920() noexcept {
    Owner* x0_2;
    Owner* x0_3;
    C_e46920_1* x20_1;
    C_e46920_1* x20_2;
    x20_1 = m58;
    m0 = &data_1c26470;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        m58->sub_00cec30();
        sub_10ce540();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0e47cf0();
    cw.on = false;
    x20_2 = m58;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    x0_2 = m30;
    m0 = &data_1c513a8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
        return;
    }
}
}

namespace at_e47330 {
struct C_e47330;
struct C_e47330_1;
struct C_e47330 {
    unsigned f_e47330();
    char _0[0x48];
    C_e47330_1* m48;
    char _50[0x18];
    float m68;
    unsigned m6c;
    V4 m70;
};
struct C_e47330_1 {
    char _0[0x10];
    float m10;
    float m14;
    float m18;
};
unsigned C_e47330::f_e47330() {
    C_e47330_1* x8_1 = m48;
    if (x8_1) {
        V4 q0_4 = vSet(vSet(vSet(vMake(1.0f, 1.0f, 1.0f, 1.0f), 0, x8_1->m10), 1, x8_1->m14), 2, x8_1->m18);
        m6c = 0;
        m70 = q0_4;
        return m68 > 0.0f;
    }
    return 0;
}
}

namespace at_e47540 {
struct C_e47540_0;
struct C_e47540_1;
struct C_e47540_0 {
    char _0[0x10];
    float m10;
    float m14;
    float m18;
};
struct C_e47540_1 {
    char _0[0x48];
    C_e47540_0* m48;
    void* m50;
    Owner* m58;
    char _60[0x8];
    float m68;
    unsigned m6c;
    V4 m70;
};
unsigned f_e47540(C_e47540_1* x0) {
    if (x0->m48) {
        x0->m50 = nullptr;
        Owner* x20_1 = x0->m58;
        x0->m58 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
        C_e47540_0* x8_2 = x0->m48;
        V4 q0_4 = vSet(vSet(vSet(vMake(1.0f, 1.0f, 1.0f, 1.0f), 0, x8_2->m10), 1, x8_2->m14), 2, x8_2->m18);
        x0->m6c = 0;
        x0->m70 = q0_4;
        return x0->m68 > 0.0f;
    }
    return 0;
}
}

namespace at_e49aa0 {
void sub_0e40a00();
void sub_0e4ba60();
extern char data_1cc1b10;
extern char data_1cc1b70;
unsigned long f_e49aa0(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0e4ba60();
    if ((void*)x1 != (void*)&data_1cc1b70) {
        sub_0e40a00();
        x0_1 = (void*)x1 == (void*)&data_1cc1b10;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_e4a750 {
struct C_e4a750;
struct C_e4a750_1;
struct C_e4a750_2;
struct C_e4a750 {
    void f_e4a750(void* x1);
    void* m0;
    C_e4a750_2* m8;
    void* m10;
};
struct C_e4a750_1 {
    float sub_10cf5f0(void*);
    void* m0;
    C_e4a750_2* m8;
    void* m10;
};
struct C_e4a750_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_e4a750::f_e4a750(void* x1) {
    C_e4a750_1 fr8;
    float s0_1 = fr8.sub_10cf5f0(x1);
    void* x8_1 = fr8.m10;
    if (x8_1) {
        void* x10_1 = fr8.m0;
        C_e4a750_2* x20_1 = fr8.m8;
        if (x20_1) {
            ((Owner*)x20_1)->__add_shared();
            m0 = x10_1;
            m8 = x20_1;
            ((Owner*)x20_1)->__add_shared();
            m10 = x8_1;
            if (!__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                x20_1->v2();
                ((Owner*)x20_1)->__release_weak();
            }
        } else {
            m0 = x10_1;
            m8 = nullptr;
            m10 = x8_1;
        }
    } else {
        m0 = nullptr;
        m10 = nullptr;
        m8 = nullptr;
    }
    C_e4a750_2* x19_2 = fr8.m8;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_2->v2();
        ((Owner*)x19_2)->__release_weak();
    }
}
}

namespace at_e4aac0 {
struct C_e4aac0;
struct C_e4aac0_1;
struct C_e4aac0_2;
struct C_e4aac0 {
    void sub_0e4b2c0(void*, void*);
    void f_e4aac0(void* x1);
};
struct C_e4aac0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e4aac0_2 {
    void* m0;
    char _8[0x18];
    C_e4aac0_1* m20;
    char _28[0x8];
};
extern char data_1c26600;
void C_e4aac0::f_e4aac0(void* x1) {
    C_e4aac0_1* x0_1p;
    C_e4aac0_2 fr0;
    fr0.m0 = &data_1c26600;
    fr0.m20 = (C_e4aac0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_e4aac0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e4b2c0(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_e4ab60 {
struct C_e4ab60;
struct C_e4ab60_1;
struct C_e4ab60_2;
struct C_e4ab60 {
    void sub_0e4ac00(void*, void*);
    void f_e4ab60(void* x1);
};
struct C_e4ab60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e4ab60_2 {
    void* m0;
    char _8[0x18];
    C_e4ab60_1* m20;
    char _28[0x8];
};
extern char data_1c26570;
void C_e4ab60::f_e4ab60(void* x1) {
    C_e4ab60_1* x0_1p;
    C_e4ab60_2 fr0;
    fr0.m0 = &data_1c26570;
    fr0.m20 = (C_e4ab60_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_e4ab60_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0e4ac00(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_e4b000 {
struct C_e4b000_2;
struct C_e4b000_0;
struct C_e4b000_3;
struct C_e4b000_1;
struct C_e4b000_2 {
    void sub_0e4add0(void*);
};
struct C_e4b000_0 {
    void* m0;
    char _8[0x8];
    C_e4b000_2 m10;
};
struct C_e4b000_3 {
};
struct C_e4b000_1 {
    char _0[0x10];
    C_e4b000_3 m10;
};
extern char data_1c265b8;
void* f_e4b000(C_e4b000_1* x0) {
    C_e4b000_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e4b000_0*)::operator new(64);
    x0_2->m0 = &data_1c265b8;
    cw.on = true;
    x0_2->m10.sub_0e4add0(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_e4b060 {
struct C_e4b060_2;
struct C_e4b060_0;
struct C_e4b060_3;
struct C_e4b060_1;
struct C_e4b060_2 {
};
struct C_e4b060_0 {
    char _0[0x10];
    C_e4b060_2 m10;
};
struct C_e4b060_3 {
    void sub_0e4add0(void*);
};
struct C_e4b060_1 {
    void* m0;
    char _8[0x8];
    C_e4b060_3 m10;
};
extern char data_1c265b8;
void f_e4b060(C_e4b060_0* x0, C_e4b060_1* x1) {
    x1->m0 = &data_1c265b8;
    x1->m10.sub_0e4add0(&x0->m10);
}
}

namespace at_e4b690 {
struct C_e4b690_2;
struct C_e4b690_0;
struct C_e4b690_3;
struct C_e4b690_1;
struct C_e4b690_2 {
    void sub_0e4b520(void*);
};
struct C_e4b690_0 {
    void* m0;
    char _8[0x8];
    C_e4b690_2 m10;
};
struct C_e4b690_3 {
};
struct C_e4b690_1 {
    char _0[0x10];
    C_e4b690_3 m10;
};
extern char data_1c26648;
void* f_e4b690(C_e4b690_1* x0) {
    C_e4b690_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_e4b690_0*)::operator new(64);
    x0_2->m0 = &data_1c26648;
    cw.on = true;
    x0_2->m10.sub_0e4b520(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_e4b6f0 {
struct C_e4b6f0_2;
struct C_e4b6f0_0;
struct C_e4b6f0_3;
struct C_e4b6f0_1;
struct C_e4b6f0_2 {
};
struct C_e4b6f0_0 {
    char _0[0x10];
    C_e4b6f0_2 m10;
};
struct C_e4b6f0_3 {
    void sub_0e4b520(void*);
};
struct C_e4b6f0_1 {
    void* m0;
    char _8[0x8];
    C_e4b6f0_3 m10;
};
extern char data_1c26648;
void f_e4b6f0(C_e4b6f0_0* x0, C_e4b6f0_1* x1) {
    x1->m0 = &data_1c26648;
    x1->m10.sub_0e4b520(&x0->m10);
}
}

namespace at_e4b7a0 {
struct C_e4b7a0;
struct C_e4b7a0_1;
struct C_e4b7a0_2;
struct C_e4b7a0_3;
struct C_e4b7a0_4;
struct C_e4b7a0_5;
struct C_e4b7a0_6;
struct C_e4b7a0 {
    unsigned f_e4b7a0(C_e4b7a0_3* x1);
    char _0[0x20];
    C_e4b7a0_6* m20;
};
struct C_e4b7a0_1 {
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
    virtual unsigned v13(void*);
};
struct C_e4b7a0_2 {
    C_e4b7a0_1* m0;
    Owner* m8;
};
struct C_e4b7a0_3 {
    C_e4b7a0_1* m0;
    Owner* m8;
};
struct C_e4b7a0_4 {
    unsigned char m0;
};
struct C_e4b7a0_5 {
    void* m0;
};
struct C_e4b7a0_6 {
    unsigned sub_0e4b900(void*);
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b511e0;
extern C_e4b7a0_4 data_1cab370;
extern __attribute__((aligned(8))) C_e4b7a0_5 data_1cab378;
unsigned C_e4b7a0::f_e4b7a0(C_e4b7a0_3* x1) {
    unsigned x0_5;
    unsigned x19_1;
    Owner* x20_2;
    C_e4b7a0_1* x21_1;
    Owner* x8_6;
    C_e4b7a0_2 fr0;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab370.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab370) != 0) {
        goto n7;
    }
Le4b7d0:;
    if (!x21_1) {
        goto Le4b7f0;
    }
Le4b7d4:;
    if (x21_1->v13(&data_1cab378) >> 0 & 1) {
        goto Le4b810;
    }
Le4b7f0:;
    x19_1 = 0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Le4b7f8:;
    return (unsigned long)(x19_1 & 1);
Le4b810:;
    x8_6 = x1->m8;
    fr0.m0 = x21_1;
    fr0.m8 = x8_6;
    if (!x8_6) {
        goto Le4b830;
    }
n4:;
    x8_6->__add_shared();
Le4b830:;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_5 = m20->sub_0e4b900(&fr0);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    x19_1 = x0_5;
    if (!x20_2) {
        goto Le4b7f8;
    }
n6:;
    x20_2->__release_shared();
    goto Le4b7f8;
n7:;
    data_1cab378.m0 = &data_1b511e0;
    __cxa_guard_release(&data_1cab370);
    if (x21_1) {
        goto Le4b7d4;
    }
    goto Le4b7f0;
}
}

namespace at_e4bb20 {
struct C_e4bb20;
struct C_e4bb20_1;
struct C_e4bb20 {
    void f_e4bb20();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
    char _38[0x8];
    Owner* m40;
    char _48[0x8];
    C_e4bb20_1* m50;
};
struct C_e4bb20_1 {
    void sub_0e4bc60();
};
void sub_10d0520();
extern nn::mem::StandardAllocator data_1cab190;
void C_e4bb20::f_e4bb20() {
    sub_10d0520();
    void* x1_1 = m0;
    if (x1_1) {
        data_1cab190.Free(x1_1);
    }
    m50->sub_0e4bc60();
    Owner* x20_1 = m40;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m30;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m20;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e4bcc0 {
struct C_e4bcc0_0;
struct C_e4bcc0_1;
struct C_e4bcc0_0 {
    void* m0;
};
struct C_e4bcc0_1 {
    void* m0;
};
extern C_e4bcc0_0 data_1cc1c28;
extern C_e4bcc0_1 data_1cc1c30;
void f_e4bcc0() noexcept {
    void* x0_1 = data_1cc1c28.m0;
    data_1cc1c28.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cc1c30.m0)((unsigned long)x0_1);
    }
}
}

namespace at_e4cad0 {
struct C_e4cad0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    unsigned char m48;
};
extern char data_1c26e08;
void* f_e4cad0(void* x0, C_e4cad0_0* x1) {
    x1->m20 = 0;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x1->m8 = nullptr;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x1->m0 = &data_1c26e08;
    x1->m38 = nullptr;
    x1->m40 = nullptr;
    x1->m48 = 0;
    return x1;
}
}

namespace at_e4cce0 {
struct C_e4cce0_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    void* m30;
    void* m38;
    unsigned m40;
    char _44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};
extern char data_1c264f0;
void* f_e4cce0(void* x0, C_e4cce0_0* x1) {
    x1->m20 = 0;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x1->m0 = &data_1c264f0;
    x1->m8 = nullptr;
    x1->m40 = 0;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    x1->m68 = nullptr;
    x1->m70 = nullptr;
    x1->m58 = nullptr;
    x1->m60 = nullptr;
    x1->m48 = nullptr;
    x1->m50 = nullptr;
    return x1;
}
}

namespace at_e4cf00 {
struct C_e4cf00_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    void* m30;
    void* m38;
    unsigned m40;
    char _44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    char _70[0x10];
    unsigned m80;
    char _84[0xc];
    void* m90;
    void* m98;
};
extern char data_1c26470;
void* f_e4cf00(void* x0, C_e4cf00_0* x1) {
    x1->m0 = &data_1c26470;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x1->m20 = 0;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    x1->m40 = 0;
    x1->m48 = nullptr;
    x1->m50 = nullptr;
    x1->m58 = nullptr;
    x1->m60 = nullptr;
    x1->m68 = nullptr;
    x1->m80 = 1;
    x1->m90 = nullptr;
    x1->m98 = nullptr;
    return x1;
}
}

namespace at_e4d120 {
struct C_e4d120_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    void* m30;
    void* m38;
    unsigned m40;
};
extern char data_1c26340;
void* f_e4d120(void* x0, C_e4d120_0* x1) {
    x1->m20 = 0;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x1->m0 = &data_1c26340;
    x1->m8 = nullptr;
    x1->m40 = 0;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    return x1;
}
}

namespace at_e4d330 {
struct C_e4d330_2;
struct C_e4d330_0;
struct C_e4d330_3;
struct C_e4d330_1;
struct C_e4d330_2 {
    void sub_10e0670();
    C_e4d330_1* m0;
};
struct C_e4d330_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    void* m30;
    void* m38;
    unsigned m40;
    char _44[0xc];
    C_e4d330_2 m50;
    char _58[0xc8];
    void* m120;
    char _128[0x3b];
    unsigned char m163;
    unsigned m164;
    char _168[0x8];
    void* m170;
    void* m178;
    void* m180;
    unsigned m188;
    char _18c[0x4];
    void* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
    void* m1b0;
    void* m1b8;
    void* m1c0;
    void* m1c8;
    void* m1d0;
    unsigned m1d8;
    unsigned char m1dc;
};
struct C_e4d330_3 {
};
struct C_e4d330_1 {
    char _0[0x58];
    C_e4d330_3 m58;
};
extern char data_1c269c8;
extern C_e4d330_1 data_1c30ab0;
void* f_e4d330(void* x0, C_e4d330_0* x1) {
    x1->m0 = &data_1c269c8;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x1->m20 = 0;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    x1->m40 = 0;
    x1->m50.sub_10e0670();
    x1->m50.m0 = &data_1c30ab0;
    x1->m170 = nullptr;
    x1->m190 = nullptr;
    x1->m120 = &data_1c30ab0.m58;
    x1->m163 = 0;
    x1->m164 = 0;
    x1->m178 = nullptr;
    x1->m180 = nullptr;
    x1->m188 = 0xffffffff;
    x1->m198 = nullptr;
    x1->m1a0 = nullptr;
    x1->m1a8 = nullptr;
    x1->m1b0 = nullptr;
    x1->m1b8 = nullptr;
    x1->m1c0 = nullptr;
    x1->m1c8 = nullptr;
    x1->m1d0 = nullptr;
    x1->m1d8 = 0xffffffff;
    x1->m1dc = 1;
    return x1;
}
}

namespace at_e4d6a0 {
struct C_e4d6a0;
struct C_e4d6a0_1;
struct C_e4d6a0_2;
struct C_e4d6a0 {
    void f_e4d6a0(C_e4d6a0_2* x1);
    void* m0;
    Owner* m8;
};
struct C_e4d6a0_1 {
    void sub_0e4d790();
    void* m0;
    Owner* m8;
};
struct C_e4d6a0_2 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void C_e4d6a0::f_e4d6a0(C_e4d6a0_2* x1) {
    C_e4d6a0_1 fr0;
    fr0.sub_0e4d790();
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x21_1 = x1->m10;
    x1->m8 = x8_1;
    x1->m10 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr0.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m0 = x1->m8;
    Owner* x8_3 = x1->m10;
    m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
}
}

namespace at_e4e9b0 {
struct C_e4e9b0 {
    void f_e4e9b0();
    void* m0;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c26990;
void C_e4e9b0::f_e4e9b0() {
    m0 = &data_1c26990;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_e4eb40 {
struct C_e4eb40;
struct C_e4eb40_1;
struct C_e4eb40_2;
struct C_e4eb40_3;
struct C_e4eb40_4;
struct C_e4eb40 {
    void f_e4eb40();
    char _0[0x18];
    C_e4eb40_2* m18;
    char _20[0x18];
    C_e4eb40_1* m38;
};
struct C_e4eb40_1 {
    char _0[0x30];
    C_e4eb40_3* m30;
    void* m38;
};
struct C_e4eb40_2 {
    char _0[0x30];
    C_e4eb40_4* m30;
    void* m38;
};
struct C_e4eb40_3 {
    void sub_10d4c00(void*);
};
struct C_e4eb40_4 {
    void sub_10d4c00(void*);
};
void C_e4eb40::f_e4eb40() {
    C_e4eb40_1* x8_1 = m38;
    x8_1->m30->sub_10d4c00(x8_1->m38);
    C_e4eb40_2* x8_2 = m18;
    x8_2->m30->sub_10d4c00(x8_2->m38);
}
}

namespace at_e4ebe0 {
struct C_e4ebe0_4;
struct C_e4ebe0;
struct C_e4ebe0_1;
struct C_e4ebe0_2;
struct C_e4ebe0_3;
struct C_e4ebe0_4 {
    void sub_10e0700() noexcept;
    void sub_10e0780() noexcept;
    void sub_10e20c0(unsigned) noexcept;
    unsigned sub_10e2180(unsigned) noexcept;
};
struct C_e4ebe0 {
    void sub_10ce540() noexcept;
    void f_e4ebe0() noexcept;
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x18];
    Owner* m30;
    char _38[0x18];
    C_e4ebe0_4 m50;
    char _51[0x11f];
    void* m170;
    C_e4ebe0_1* m178;
    char _180[0x58];
    unsigned m1d8;
};
struct C_e4ebe0_1 {
    void sub_00cec30() noexcept;
};
struct C_e4ebe0_2 {
    void sub_009d3b0();
};
struct C_e4ebe0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*) noexcept;
void sub_0099020(unsigned);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c269c8;
extern char data_1c513a8;
extern C_e4ebe0_2 data_1ca1d70;
extern C_e4ebe0_3 data_1cab240;
void C_e4ebe0::f_e4ebe0() noexcept {
    Owner* x0_5;
    Owner* x0_6;
    C_e4ebe0_1* x20_2;
    C_e4ebe0_1* x21_1;
    m0 = &data_1c269c8;
    if (m170) {
        m170 = nullptr;
        x20_2 = m178;
        m178 = nullptr;
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    }
    if (m1d8 != 0xffffffff) {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            {
            auto c14_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cab240);
                m178->sub_00cec30();
                m50.sub_10e0700();
                sub_10ce540();
            };
            Guard<decltype(c14_)> c14{c14_, true};
            data_1ca1d70.sub_009d3b0();
            c14.on = false;
            }
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        auto cw_ = [&]() INLINE {
            m178->sub_00cec30();
            m50.sub_10e0700();
            sub_10ce540();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        sub_0099020(m1d8);
        cw.on = false;
    }
    if (m50.sub_10e2180(0) != 0) {
        m50.sub_10e20c0(0);
    }
    m50.sub_10e0780();
    x21_1 = m178;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    m50.sub_10e0700();
    x0_5 = m30;
    m0 = &data_1c513a8;
    if (x0_5) {
        x0_5->__release_weak();
    }
    x0_6 = m10;
    if (x0_6) {
        x0_6->__release_weak();
        return;
    }
}
}

namespace at_e4edd0 {
struct C_e4edd0_3;
struct C_e4edd0;
struct C_e4edd0_1;
struct C_e4edd0_2;
struct C_e4edd0_3 {
    void sub_0fa2460();
};
struct C_e4edd0 {
    void sub_0e4fe90();
    void sub_10ce5a0(void*, void*);
    void f_e4edd0(C_e4edd0_2* x1, void* x2);
    char _0[0x50];
    C_e4edd0_3 m50;
};
struct C_e4edd0_1 {
    void* m0;
    Owner* m8;
};
struct C_e4edd0_2 {
    void* m0;
    Owner* m8;
};
void C_e4edd0::f_e4edd0(C_e4edd0_2* x1, void* x2) {
    C_e4edd0_1 fr0;
    Owner* x20_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_weak();
        sub_10ce5a0(&fr0, x2);
        x20_1->__release_weak();
    } else {
        sub_10ce5a0(&fr0, x2);
    }
    m50.sub_0fa2460();
    sub_0e4fe90();
}
}

namespace at_e4f930 {
struct C_e4f930_1;
struct C_e4f930;
struct C_e4f930_1 {
    void sub_10e20c0(unsigned);
};
struct C_e4f930 {
    unsigned f_e4f930();
    char _0[0x50];
    C_e4f930_1 m50;
};
unsigned C_e4f930::f_e4f930() {
    m50.sub_10e20c0(0);
    return 0;
}
}

}
// family 0x0e40020 _ZN3per9at_e400208C_e400208f_e40020EPNS0_10C_e40020_2EPv
// family 0x0e40240 _ZN3per9at_e402408f_e40240EPvPNS0_10C_e40240_5E
// family 0x0e40a50 _ZN3per9at_e40a508f_e40a50EPvS1_
// family 0x0e40ac0 _ZN3per9at_e40ac08C_e40ac08f_e40ac0Ev
// family 0x0e40ba0 _ZN3per9at_e40ba08C_e40ba08f_e40ba0Ev
// family 0x0e426e0 _ZN3per9at_e426e08C_e426e08f_e426e0Ev
// family 0x0e43540 _ZN3per9at_e435408C_e435408f_e43540Ev
// family 0x0e45eb0 _ZN3per9at_e45eb08f_e45eb0EPv
// family 0x0e468b0 _ZN3per9at_e468b08f_e468b0EPvS1_
// family 0x0e46920 _ZN3per9at_e469208C_e469208f_e46920Ev
// family 0x0e47330 _ZN3per9at_e473308C_e473308f_e47330Ev
// family 0x0e47540 _ZN3per9at_e475408f_e47540EPNS0_10C_e47540_1E
// family 0x0e49aa0 _ZN3per9at_e49aa08f_e49aa0EPvS1_
// family 0x0e4a750 _ZN3per9at_e4a7508C_e4a7508f_e4a750EPv
// family 0x0e4aac0 _ZN3per9at_e4aac08C_e4aac08f_e4aac0EPv
// family 0x0e4ab60 _ZN3per9at_e4ab608C_e4ab608f_e4ab60EPv
// family 0x0e4b000 _ZN3per9at_e4b0008f_e4b000EPNS0_10C_e4b000_1E
// family 0x0e4b060 _ZN3per9at_e4b0608f_e4b060EPNS0_10C_e4b060_0EPNS0_10C_e4b060_1E
// family 0x0e4b690 _ZN3per9at_e4b6908f_e4b690EPNS0_10C_e4b690_1E
// family 0x0e4b6f0 _ZN3per9at_e4b6f08f_e4b6f0EPNS0_10C_e4b6f0_0EPNS0_10C_e4b6f0_1E
// family 0x0e4b7a0 _ZN3per9at_e4b7a08C_e4b7a08f_e4b7a0EPNS0_10C_e4b7a0_3E
// family 0x0e4bb20 _ZN3per9at_e4bb208C_e4bb208f_e4bb20Ev
// family 0x0e4bcc0 _ZN3per9at_e4bcc08f_e4bcc0Ev
// family 0x0e4cad0 _ZN3per9at_e4cad08f_e4cad0EPvPNS0_10C_e4cad0_0E
// family 0x0e4cce0 _ZN3per9at_e4cce08f_e4cce0EPvPNS0_10C_e4cce0_0E
// family 0x0e4cf00 _ZN3per9at_e4cf008f_e4cf00EPvPNS0_10C_e4cf00_0E
// family 0x0e4d120 _ZN3per9at_e4d1208f_e4d120EPvPNS0_10C_e4d120_0E
// family 0x0e4d330 _ZN3per9at_e4d3308f_e4d330EPvPNS0_10C_e4d330_0E
// family 0x0e4d6a0 _ZN3per9at_e4d6a08C_e4d6a08f_e4d6a0EPNS0_10C_e4d6a0_2E
// family 0x0e4e9b0 _ZN3per9at_e4e9b08C_e4e9b08f_e4e9b0Ev
// family 0x0e4eb40 _ZN3per9at_e4eb408C_e4eb408f_e4eb40Ev
// family 0x0e4ebe0 _ZN3per9at_e4ebe08C_e4ebe08f_e4ebe0Ev
// family 0x0e4edd0 _ZN3per9at_e4edd08C_e4edd08f_e4edd0EPNS0_10C_e4edd0_2EPv
// family 0x0e4f930 _ZN3per9at_e4f9308C_e4f9308f_e4f930Ev
