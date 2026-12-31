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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_d2b10 {
struct C_d2b10_4;
struct C_d2b10;
struct C_d2b10_1;
struct C_d2b10_2;
struct C_d2b10_3;
struct C_d2b10_4 {
    void sub_00cec90() noexcept;
};
struct C_d2b10 {
    void f_d2b10() noexcept;
    unsigned char m0;
    char _1[0xf];
    void* m10;
    C_d2b10_4 m18;
    char _19[0x7];
    Owner* m20;
    C_d2b10_1* m28;
    C_d2b10_2* m30;
    char _38[0x40];
    C_d2b10_3* m78;
};
struct C_d2b10_1 {
    void sub_0fd4470();
};
struct C_d2b10_2 {
    void sub_00cec30() noexcept;
};
struct C_d2b10_3 {
    void sub_00cebd0() noexcept;
};
void lib__ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev");
void C_d2b10::f_d2b10() noexcept {
    C_d2b10_1* x0_1;
    C_d2b10_2* x20_1;
    C_d2b10_3* x20_2;
    C_d2b10_2* x20_3;
    Owner* x20_4;
    x0_1 = m28;
    if (x0_1) {
        auto cw_ = [&]() INLINE {
            m78->sub_00cebd0();
            m30->sub_00cec30();
            m18.sub_00cec90();
            lib__ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev(this);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->sub_0fd4470();
        cw.on = false;
        m28 = nullptr;
        x20_1 = m30;
        m30 = nullptr;
        if (x20_1) {
            ((Owner*)x20_1)->__release_shared();
        }
    }
    x20_2 = m78;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    x20_3 = m30;
    if (x20_3) {
        ((Owner*)x20_3)->__release_shared();
    }
    x20_4 = m20;
    if (x20_4) {
        x20_4->__release_shared();
    }
    if (!(m0 >> 0 & 1)) {
        return;
    }
    ::operator delete(m10);
}
}

namespace at_d2e70 {
struct C_d2e70;
struct C_d2e70_1;
struct C_d2e70 {
    void f_d2e70();
    void* m0;
    char _8[0x18];
    C_d2e70_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_d2e70_1 {
    void sub_00d2910();
};
extern char data_1b5b078;
void C_d2e70::f_d2e70() {
    m0 = &data_1b5b078;
    m38.~recursive_mutex();
    m20->sub_00d2910();
    ::operator delete(this);
}
}

namespace at_d4820 {
struct C_d4820 {
    bool sub_00d60b0();
    bool sub_10bafa0();
    void f_d4820();
    char _0[0x2c0];
    void* m2c0;
    void* m2c8;
    char _2d0[0xeda4];
    unsigned char mf074;
};
void C_d4820::f_d4820() {
    unsigned x0_2 = sub_10bafa0();
    if (mf074 == 0) {
        if (m2c8 != m2c0) {
            x0_2 = sub_00d60b0();
        }
        mf074 = 1;
    }
}
}

namespace at_d5960 {
struct C_d5960 {
    void sub_10bccc0();
    void f_d5960() noexcept;
    char _0[0x40];
    unsigned m40;
};
void C_d5960::f_d5960() noexcept {
    if ((m40 & 1073741847) == 23) {
        sub_10bccc0();
    }
}
}

namespace at_d6760 {
struct C_d6760;
struct C_d6760_1;
struct C_d6760_2;
struct C_d6760 {
    void f_d6760(C_d6760_2* x1, void* x2);
    char _0[0x8];
    C_d6760_1* m8;
};
struct C_d6760_1 {
    void sub_00d67d0(void*);
};
struct C_d6760_2 {
    char _0[0x8];
    Owner* m8;
};
void C_d6760::f_d6760(C_d6760_2* x1, void* x2) {
    Owner* x19_1 = x1->m8;
    if (x19_1) {
        x19_1->__add_weak();
        C_d6760_1* x0_1 = m8;
        x19_1->__add_weak();
        x0_1->sub_00d67d0(x2);
        x19_1->__release_weak();
        x19_1->__release_weak();
        return;
    }
    m8->sub_00d67d0(x2);
}
}

namespace at_d7c30 {
struct C_d7c30;
struct C_d7c30_1;
struct C_d7c30 {
    void f_d7c30();
    void* m0;
    char _8[0x18];
    C_d7c30_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_d7c30_1 {
    void sub_00d7b40();
};
extern char data_1b5b288;
void C_d7c30::f_d7c30() {
    m0 = &data_1b5b288;
    m38.~recursive_mutex();
    m20->sub_00d7b40();
    ::operator delete(this);
}
}

namespace at_da100 {
struct C_da100 {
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
    void f_da100() noexcept;
};
void C_da100::f_da100() noexcept {
    v18();
}
}

namespace at_da120 {
struct C_da120_0 {
    char _0[0x148];
    void* m148;
    Owner* m150;
    void* m158;
    Owner* m160;
    void* m168;
    Owner* m170;
    void* m178;
    Owner* m180;
    void* m188;
    Owner* m190;
    void* m198;
    Owner* m1a0;
};
void f_da120(C_da120_0* x0) {
    Owner* x20_1 = x0->m1a0;
    x0->m198 = nullptr;
    x0->m1a0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = x0->m190;
    x0->m188 = nullptr;
    x0->m190 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = x0->m180;
    x0->m178 = nullptr;
    x0->m180 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = x0->m170;
    x0->m168 = nullptr;
    x0->m170 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = x0->m150;
    x0->m148 = nullptr;
    x0->m150 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = x0->m160;
    x0->m158 = nullptr;
    x0->m160 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
}
}

namespace at_dae10 {
struct C_dae10;
struct C_dae10_1;
struct C_dae10_2;
struct C_dae10_3;
struct C_dae10_4;
struct C_dae10_5;
struct C_dae10_6;
struct C_dae10 {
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
    virtual void v25(void*);
    void f_dae10();
    char _8[0x160];
    C_dae10_2* m168;
};
struct C_dae10_1 {
    void* m0;
};
struct C_dae10_2 {
    void sub_10d3c20(void*);
    void sub_10d4410(void*, void*);
    char _0[0x10];
    void* m10;
    Owner* m18;
};
struct C_dae10_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    Owner* m40;
};
struct C_dae10_4 {
    void sub_10cfaf0(void*, void*, void*);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_dae10_5 {
    void sub_10cfaf0(void*, void*, void*);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_dae10_6 {
    void* m0;
    void* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, void*) __asm__("__builtin_memcpy");
C_dae10_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
void lib_placedv_24(void*, void*) __asm__("placedv:24");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16dc7b9;
extern char data_16e564e;
extern char data_1b50070;
void C_dae10::f_dae10() {
    C_dae10_1* x0_18;
    C_dae10_2* x0_3;
    C_dae10_2* x0_7;
    void* x1_1;
    void* x1_2;
    void* x1_6;
    C_dae10_3* x20_1;
    Owner* x21_1;
    Owner* x21_2;
    Owner* x22_1;
    Owner* x22_2;
    void* x23_1;
    void* x23_2;
    Owner* x2_1;
    Owner* x8_10;
    C_dae10_2* x8_13;
    void* x8_18;
    C_dae10_2* x8_5;
    C_dae10_3 fr78;
    C_dae10_4 fr30;
    C_dae10_5 fr18;
    C_dae10_6 fr8;
    if (m168) {
        put<24>(&fr30, this);
        x1_1 = fr30.m0;
        x2_1 = nullptr;
        fr78.m0 = nullptr;
        fr78.m38 = nullptr;
        fr78.m40 = nullptr;
        fr78.m28 = nullptr;
        fr78.m30 = nullptr;
        fr78.m18 = nullptr;
        fr78.m20 = nullptr;
        fr78.m8 = nullptr;
        fr78.m10 = nullptr;
        if (x1_1) {
            x2_1 = fr30.m8;
        }
        if ((unsigned long)x2_1 >= 64) {
            x0_18 = lib___cxa_allocate_exception(16);
            {
            auto c3_ = [&]() INLINE {
                lib___cxa_free_exception(x0_18);
            };
            Guard<decltype(c3_)> c3{c3_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_18, &data_16e564e);
            c3.on = false;
            }
            x0_18->m0 = ((char*)&lib__ZTVSt12length_error + 16);
            lib___cxa_throw(x0_18, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
        }
        x20_1 = &fr78;
        fr78.m40 = x2_1;
        if (x2_1) {
            (unsigned long)__builtin_memcpy(&fr78, x1_1, (unsigned long)x2_1);
            x20_1 = (C_dae10_3*)((char*)x20_1 + (unsigned long)fr78.m40);
        }
        *(unsigned char*)x20_1 = 0;
        x8_5 = m168;
        x1_2 = x8_5->m10;
        x21_1 = x8_5->m18;
        if (x21_1) {
            x21_1->__add_shared();
        }
        fr30.sub_10cfaf0(x1_2, &data_16dc7b9, &fr78);
        x22_1 = fr30.m8;
        x23_1 = fr30.m10;
        if (x22_1) {
            x22_1->__release_shared();
        }
        if (x21_1) {
            x21_1->__release_shared();
        }
        if (x23_1) {
            x0_3 = m168;
            fr30.m0 = &data_16dc7b9;
            fr30.m8 = (Owner*)5;
            x8_10 = fr78.m40;
            fr18.m0 = &fr78;
            fr18.m8 = x8_10;
            x0_3->sub_10d4410(&fr30, &fr18);
            m168->sub_10d3c20(&data_16dc7b9);
        }
        fr30.m38 = nullptr;
        fr30.m40 = nullptr;
        fr30.m28 = nullptr;
        fr30.m30 = nullptr;
        fr30.m0 = nullptr;
        fr30.m18 = nullptr;
        fr30.m20 = nullptr;
        fr30.m8 = nullptr;
        fr30.m10 = nullptr;
        v25(&fr30);
        x8_13 = m168;
        x1_6 = x8_13->m10;
        x21_2 = x8_13->m18;
        if (x21_2) {
            x21_2->__add_shared();
        }
        fr18.sub_10cfaf0(x1_6, &data_16dc7b9, &fr30);
        x22_2 = fr18.m8;
        x23_2 = fr18.m10;
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
            x21_2->__release_shared();
        }
        if (x23_2) {
            x0_7 = m168;
            fr18.m0 = &data_16dc7b9;
            fr18.m8 = (Owner*)5;
            x8_18 = fr30.m40;
            fr8.m0 = &fr30;
            fr8.m8 = x8_18;
            x0_7->sub_10d4410(&fr18, &fr8);
            m168->sub_10d3c20(&data_16dc7b9);
        }
        return;
    }
}
}

namespace at_db7f0 {
struct C_db7f0;
struct C_db7f0_1;
struct C_db7f0_2;
struct C_db7f0_3;
struct C_db7f0_4;
struct C_db7f0 {
    unsigned f_db7f0();
    char _0[0x148];
    C_db7f0_1* m148;
    char _150[0x8];
    void* m158;
    char _160[0x28];
    void* m188;
};
struct C_db7f0_1 {
    void sub_003dc20();
    char _0[0x38];
    void* m38;
    C_db7f0_2* m40;
    char _48[0x30];
    unsigned m78;
};
struct C_db7f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_db7f0_3 {
    char _0[0x43];
    unsigned char m43;
};
struct C_db7f0_4 {
    C_db7f0_3* m0;
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib_placedv_4(void*, void*) __asm__("placedv:4");
unsigned C_db7f0::f_db7f0() {
    void* x0_1;
    Owner* x19_1;
    Owner* x19_2;
    unsigned x20_2;
    C_db7f0_1* x21_1;
    C_db7f0_2* x21_2;
    C_db7f0_3* x8_3;
    C_db7f0_1* x8_5;
    void* x9_4;
    C_db7f0_4 fr0;
    x0_1 = m188;
    if (!x0_1) {
        goto Ldb96c;
    }
n1:;
    put<4>(&fr0, x0_1);
    x8_3 = fr0.m0;
    x19_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    if (!x8_3 || (unsigned long)x8_3->m43 >> 6 & 1) {
        goto Ldb8b0;
    }
n3:;
    x8_5 = m148;
    if (!x8_5) {
        goto Ldb850;
    }
n4:;
    if (__atomic_load_n(&x8_5->m78, __ATOMIC_ACQUIRE) != 0) {
        goto Ldb8b0;
    }
n5:;
    x21_1 = m148;
    if (x21_1) {
        goto Ldb8bc;
    }
Ldb850:;
    x20_2 = (m158 != nullptr);
Ldb85c:;
    if (!x19_1) {
        goto tail1;
    }
Ldb860:;
    x19_1->__release_shared();
    goto tail1;
Ldb898:;
    return x20_2;
Ldb8b0:;
    x20_2 = 0;
    if (x19_1) {
        goto Ldb860;
    }
    goto tail1;
Ldb8bc:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
        Owner* x19_3e = fr0.m8;
        if (x19_3e) {
            x19_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x21_1->sub_003dc20();
    c4.on = false;
    }
    x9_4 = x21_1->m38;
    x21_2 = x21_1->m40;
    if (!x21_2) {
        goto Ldb91c;
    }
n12:;
    ((Owner*)x21_2)->__add_shared();
    x20_2 = (x9_4 != nullptr);
    if (__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ldb85c;
    }
n13:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    if (x19_1) {
        goto Ldb860;
    }
    goto tail1;
Ldb91c:;
    x20_2 = (x9_4 != nullptr);
    if (x19_1) {
        goto Ldb860;
    }
    goto tail1;
Ldb92c:;
    x19_2->__release_shared();
    goto Ldb898;
tail1:;
    x19_2 = fr0.m8;
    if (x19_2) {
        goto Ldb92c;
    }
    goto Ldb898;
Ldb96c:;
    x20_2 = 0;
    goto Ldb898;
}
}

namespace at_dbd90 {
struct C_dbd90_0;
struct C_dbd90_1;
struct C_dbd90_0 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    Wide m30;
    Wide m40;
    void* m50;
    void* m58;
};
struct C_dbd90_1 {
    void* m0;
    C_dbd90_0* m8;
};
extern char data_1b5b498;
extern char data_1c26bf8;
void f_dbd90(C_dbd90_1* __restrict x0) {
    C_dbd90_0* x0_2 = (C_dbd90_0*)::operator new(96);
    x0_2->m0 = &data_1b5b498;
    x0_2->m10 = nullptr;
    x0_2->m28 = 0x977a7f3a;
    x0_2->m8 = nullptr;
    x0_2->m20 = &data_1c26bf8;
    put16(x0_2->m30, *(Wide*)&nn::util::Vector3f::ConstantZero);
    put16(x0_2->m40, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
    void* x8_6 = *(void**)&nn::util::Vector3f::ConstantOne;
    void* x9_8 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    x0->m0 = &x0_2->m20;
    x0->m8 = x0_2;
    x0_2->m50 = x8_6;
    x0_2->m58 = x9_8;
}
}

namespace at_dc060 {
struct C_dc060;
struct C_dc060_1;
struct C_dc060 {
    void f_dc060();
    char _0[0x8];
    C_dc060_1* m8;
};
struct C_dc060_1 {
    char _0[0x1bc];
    float m1bc;
    unsigned char m1c0;
};
void C_dc060::f_dc060() {
    m8->m1c0 = 1;
    m8->m1bc = 1.0f;
}
}

namespace at_dc2c0 {
struct C_dc2c0;
struct C_dc2c0_1;
struct C_dc2c0 {
    unsigned long f_dc2c0();
    char _0[0x8];
    C_dc2c0_1* m8;
    void* m10;
};
struct C_dc2c0_1 {
    char _0[0x1c0];
    unsigned char m1c0;
};
unsigned long C_dc2c0::f_dc2c0() {
    unsigned long x0_1;
    C_dc2c0_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x0_1 = 1;
    } else {
        x0_1 = m8->m1c0 != 0;
    }
    return x0_1;
}
}

namespace at_dc370 {
struct C_dc370 {
    void f_dc370();
    void* m0;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b5b498;
void C_dc370::f_dc370() {
    m0 = &data_1b5b498;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_dc830 {
struct C_dc830;
struct C_dc830_1;
struct C_dc830_2;
struct C_dc830 {
    C_dc830_1 f_dc830();
    char _0[0x8];
    C_dc830_2* m8;
};
struct C_dc830_1 {
    C_dc830_1() {}
    C_dc830_1(const C_dc830_1&);
    void* m0;
};
struct C_dc830_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_dc830_1 C_dc830::f_dc830() {
    C_dc830_1 result;
    C_dc830_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v19();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_dce80 {
struct C_dce80;
struct C_dce80_1;
struct C_dce80 {
    void f_dce80();
    C_dce80_1* m0;
};
struct C_dce80_1 {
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
    unsigned sub_00db7f0();
    void sub_0fac040();
};
void C_dce80::f_dce80() {
    unsigned x8_1 = m0->sub_00db7f0();
    C_dce80_1* x0_3 = m0;
    if (x8_1 >> 0 & 1) {
        x0_3->v26();
        return;
    }
    x0_3->sub_0fac040();
}
}

namespace at_dd2c0 {
struct C_dd2c0;
struct C_dd2c0_2;
struct C_dd2c0_1;
struct C_dd2c0 {
    void f_dd2c0();
    char _0[0x8];
    C_dd2c0_1* m8;
};
struct C_dd2c0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_dd2c0_1 {
    char _0[0x8];
    C_dd2c0_2 m8;
};
void C_dd2c0::f_dd2c0() {
    if ((int)__atomic_fetch_sub((unsigned*)((char*)m8 + 96), 1, __ATOMIC_ACQ_REL) > 1) {
        return;
    }
    itself(m8->m8).v6();
}
}

namespace at_dd560 {
struct C_dd560;
struct C_dd560_1;
struct C_dd560 {
    void f_dd560();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_dd560_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_dd560_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
void C_dd560::f_dd560() {
    m0 = &data_1b5b5d0;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_dd5c0 {
struct C_dd5c0;
struct C_dd5c0_1;
struct C_dd5c0 {
    void f_dd5c0();
    void* m0;
    void* m8;
    char _10[0x18];
    C_dd5c0_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_dd5c0_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b5b5d0;
void C_dd5c0::f_dd5c0() {
    m0 = &data_1b5b5d0;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_dd610 {
struct C_dd610 {
    unsigned long f_dd610();
    char _0[0x38];
    unsigned m38;
};
unsigned long C_dd610::f_dd610() {
    return (unsigned long)(__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_dd6e0 {
struct C_dd6e0;
struct C_dd6e0_1;
struct C_dd6e0 {
    void f_dd6e0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_dd6e0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_dd6e0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b598;
extern char data_1b5b5d0;
void C_dd6e0::f_dd6e0() {
    m0 = &data_1b5b598;
    m18 = &data_1b5b5d0;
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

namespace at_dda60 {
struct C_dda60;
struct C_dda60_3;
struct C_dda60_1;
struct C_dda60_2;
struct C_dda60 {
    void sub_10babe0();
    void f_dda60();
    C_dda60_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x128];
    Owner* m278;
    char _280[0x8];
    C_dda60_2* m288;
};
struct C_dda60_3 {
};
struct C_dda60_1 {
    char _0[0xf8];
    C_dda60_3 mf8;
};
struct C_dda60_2 {
    void sub_00defc0();
};
extern C_dda60_1 data_1b5b6c0;
void C_dda60::f_dda60() {
    m0 = &data_1b5b6c0;
    m148 = &data_1b5b6c0.mf8;
    m288->sub_00defc0();
    Owner* x20_1 = m278;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
}
}

namespace at_de650 {
V4 sub_00de6f0(unsigned);
V4 f_de650() {
    V4 q1_1 = vAllU(1051113220);
    V4 q1_4 = vAdd(vMul(sub_00de6f0(0), q1_1), vMake(0.0f, 0.0f, 0.0f, 0.0f));
    V4 q1_6 = vAdd(q1_4, vMul(sub_00de6f0(1), q1_1));
    V4 q1_8 = vAdd(q1_6, vMul(sub_00de6f0(2), q1_1));
    return vAdd(q1_8, vMul(sub_00de6f0(3), vAllU(1019064127)));
}
}

}
// family 0x00d2b10 _ZN3per8at_d2b107C_d2b107f_d2b10Ev
// family 0x00d2e70 _ZN3per8at_d2e707C_d2e707f_d2e70Ev
// family 0x00d4820 _ZN3per8at_d48207C_d48207f_d4820Ev
// family 0x00d5960 _ZN3per8at_d59607C_d59607f_d5960Ev
// family 0x00d6760 _ZN3per8at_d67607C_d67607f_d6760EPNS0_9C_d6760_2EPv
// family 0x00d7c30 _ZN3per8at_d7c307C_d7c307f_d7c30Ev
// family 0x00da100 _ZN3per8at_da1007C_da1007f_da100Ev
// family 0x00da120 _ZN3per8at_da1207f_da120EPNS0_9C_da120_0E
// family 0x00dae10 _ZN3per8at_dae107C_dae107f_dae10Ev
// family 0x00db7f0 _ZN3per8at_db7f07C_db7f07f_db7f0Ev
// family 0x00dbd90 _ZN3per8at_dbd907f_dbd90EPNS0_9C_dbd90_1E
// family 0x00dc060 _ZN3per8at_dc0607C_dc0607f_dc060Ev
// family 0x00dc2c0 _ZN3per8at_dc2c07C_dc2c07f_dc2c0Ev
// family 0x00dc370 _ZN3per8at_dc3707C_dc3707f_dc370Ev
// family 0x00dc830 _ZN3per8at_dc8307C_dc8307f_dc830Ev
// family 0x00dce80 _ZN3per8at_dce807C_dce807f_dce80Ev
// family 0x00dd2c0 _ZN3per8at_dd2c07C_dd2c07f_dd2c0Ev
// family 0x00dd560 _ZN3per8at_dd5607C_dd5607f_dd560Ev
// family 0x00dd5c0 _ZN3per8at_dd5c07C_dd5c07f_dd5c0Ev
// family 0x00dd610 _ZN3per8at_dd6107C_dd6107f_dd610Ev
// family 0x00dd6e0 _ZN3per8at_dd6e07C_dd6e07f_dd6e0Ev
// family 0x00dda60 _ZN3per8at_dda607C_dda607f_dda60Ev
// family 0x00de650 _ZN3per8at_de6507f_de650Ev
