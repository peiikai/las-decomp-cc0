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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace fs { struct DirectoryEntryType; }}
namespace nn { namespace fs {
IMPORT void* GetEntryType(nn::fs::DirectoryEntryType*, char const*) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT ios_base { void init(void*); };
struct IMPORT mutex { void lock(); void unlock() noexcept; ~mutex(); };
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; };
}}

namespace per {
namespace at_fc2f90 {
struct C_fc2f90;
struct C_fc2f90_1;
struct C_fc2f90_2;
struct C_fc2f90_3;
struct C_fc2f90 {
    void sub_0fc30e0();
    void sub_0fc3170(void*);
    unsigned long f_fc2f90(unsigned long x1);
    char _0[0xf8];
    C_fc2f90_3* mf8;
};
struct C_fc2f90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_fc2f90_2 {
    void* m0;
    C_fc2f90* m8;
    unsigned long m10;
    char _18[0x8];
    C_fc2f90_1* m20;
    char _28[0x8];
};
struct C_fc2f90_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned long v4();
};
extern char data_1c328e0;
unsigned long C_fc2f90::f_fc2f90(unsigned long x1) {
    C_fc2f90_1* x0_2p;
    unsigned long x0_5;
    C_fc2f90_2 fr0;
    if (mf8) {
        fr0.m0 = &data_1c328e0;
        fr0.m8 = this;
        fr0.m10 = x1;
        fr0.m20 = (C_fc2f90_1*)&fr0;
        {
        auto c6_ = [&]() INLINE {
            C_fc2f90_1* x0_8e = fr0.m20;
            if ((void*)&fr0 == (void*)x0_8e) {
                x0_8e->v4();
            } else {
                if (x0_8e) {
                    x0_8e->v5();
                }
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        sub_0fc3170(&fr0);
        c6.on = false;
        }
        x0_2p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_2p) {
            if (x0_2p) {
                x0_2p->v5();
            }
        } else {
            x0_2p->v4();
        }
        x0_5 = mf8->v4() >= x1;
    } else {
        sub_0fc30e0();
        x0_5 = 1;
    }
    return x0_5;
}
}

namespace at_fc30a0 {
struct C_fc30a0;
struct C_fc30a0_1;
struct C_fc30a0 {
    void f_fc30a0();
    char _0[0x18];
    void* m18;
    C_fc30a0_1* m20;
};
struct C_fc30a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_fc30a0::f_fc30a0() {
    void* x1_1 = m18;
    C_fc30a0_1* x0_1 = m20;
    if (x0_1) {
        x0_1->v3(x1_1);
        return;
    }
    if (x1_1) {
        delete[] (char*)x1_1;
        return;
    }
}
}

namespace at_fc30e0 {
struct C_fc30e0;
struct C_fc30e0_1;
struct C_fc30e0_2;
struct C_fc30e0 {
    void sub_0fc3170(void*);
    void f_fc30e0();
};
struct C_fc30e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_fc30e0_2 {
    char _0[0x20];
    C_fc30e0_1* m20;
    char _28[0x8];
};
void C_fc30e0::f_fc30e0() {
    C_fc30e0_1* x0_1p;
    C_fc30e0_2 fr0;
    fr0.m20 = nullptr;
    {
    auto c6_ = [&]() INLINE {
        C_fc30e0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0fc3170(&fr0);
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

namespace at_fc3170 {
struct C_fc3170_5;
struct C_fc3170;
struct C_fc3170_1;
struct C_fc3170_2;
struct C_fc3170_3;
struct C_fc3170_4;
struct C_fc3170_5 {
};
struct C_fc3170 {
    void sub_0fc3280(void*);
    void f_fc3170(C_fc3170_4* x1);
    char _0[0x2f0];
    C_fc3170_5 m2f0;
    char _2f1[0x157];
    C_fc3170_2* m448;
};
struct C_fc3170_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_fc3170_2 {
    char _0[0x8];
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_fc3170_3 {
    void* m0;
    void* m8;
};
struct C_fc3170_4 {
    char _0[0x20];
    C_fc3170_1* m20;
};
void C_fc3170::f_fc3170(C_fc3170_4* x1) {
    C_fc3170_1* x0_1;
    Owner* x21_1;
    C_fc3170_2* x8_1;
    C_fc3170_2* x8_1p;
    C_fc3170_2* x8_1pa;
    void* x8_4;
    C_fc3170_3 fr0;
    x8_1p = m448;
    x8_1 = x8_1p;
    if ((void*)x8_1p == (void*)&m2f0) {
        goto Lfc3210;
    }
Lfc319c:;
    x0_1 = x1->m20;
    if (!x0_1) {
        goto Lfc31b8;
    }
n2:;
    if (x0_1->v6() >> 0 & 1) {
        goto Lfc3210;
    }
n3:;
    x8_1 = m448;
Lfc31b8:;
    x21_1 = x8_1->m8;
    if (!x21_1) {
        goto Lfc31d4;
    }
n4:;
    x21_1->__add_shared();
Lfc31d4:;
    x8_4 = x8_1->m18;
    fr0.m0 = x8_1->m10;
    fr0.m8 = x8_4;
    {
    auto c3_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0fc3280(&fr0);
    c3.on = false;
    }
    if (x21_1) {
        goto Lfc3224;
    }
Lfc3204:;
    x8_1pa = m448;
    x8_1 = x8_1pa;
    if ((void*)x8_1pa != (void*)&m2f0) {
        goto Lfc319c;
    }
Lfc3210:;
    return;
Lfc3224:;
    x21_1->__release_shared();
    goto Lfc3204;
}
}

namespace at_fc3630 {
struct C_fc3630;
struct C_fc3630_1;
struct C_fc3630_2;
struct C_fc3630 {
    unsigned long f_fc3630();
    char _0[0x8];
    C_fc3630_1* m8;
    unsigned long m10;
};
struct C_fc3630_1 {
    char _0[0xf8];
    C_fc3630_2* mf8;
};
struct C_fc3630_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned long v4();
};
unsigned long C_fc3630::f_fc3630() {
    unsigned long t1 = m8->mf8->v4();
    return (unsigned long)(t1 >= m10);
}
}

namespace at_fc4810 {
struct C_fc4810_1;
struct C_fc4810_2;
struct C_fc4810;
struct C_fc4810_1 {
    void sub_0fce2e0();
};
struct C_fc4810_2 {
};
struct C_fc4810 {
    void f_fc4810();
    void* m0;
    char _8[0x10];
    C_fc4810_1 m18;
    char _19[0x3f];
    C_fc4810_2 m58;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c329b0;
void C_fc4810::f_fc4810() {
    m0 = &data_1c329b0;
    m18.sub_0fce2e0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m58);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_fc4850 {
struct C_fc4850_1;
struct C_fc4850_2;
struct C_fc4850;
struct C_fc4850_1 {
    void sub_0fce2e0();
};
struct C_fc4850_2 {
};
struct C_fc4850 {
    void f_fc4850();
    void* m0;
    char _8[0x10];
    C_fc4850_1 m18;
    char _19[0x3f];
    C_fc4850_2 m58;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c329b0;
void C_fc4850::f_fc4850() {
    m0 = &data_1c329b0;
    m18.sub_0fce2e0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m58);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_fc48a0 {
struct C_fc48a0_1;
struct C_fc48a0_2;
struct C_fc48a0;
struct C_fc48a0_1 {
    void sub_0fce2e0();
};
struct C_fc48a0_2 {
};
struct C_fc48a0 {
    void f_fc48a0();
    char _0[0x18];
    C_fc48a0_1 m18;
    char _19[0x3f];
    C_fc48a0_2 m58;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_fc48a0::f_fc48a0() {
    m18.sub_0fce2e0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m58);
}
}

namespace at_fc4bf0 {
struct C_fc4bf0;
struct C_fc4bf0_1;
struct C_fc4bf0_2;
struct C_fc4bf0 {
    void f_fc4bf0();
    char _0[0x8];
    C_fc4bf0_1* m8;
};
struct C_fc4bf0_1 {
    void sub_0fbfd00(void*);
    char _0[0x78];
    unsigned m78;
};
struct C_fc4bf0_2 {
    void* m0;
    void* m8;
};
void C_fc4bf0::f_fc4bf0() {
    C_fc4bf0_1* x0_1;
    C_fc4bf0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (__atomic_load_n(&m8->m78, __ATOMIC_ACQUIRE) != 0) {
        x0_1 = m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        cw.on = true;
        x0_1->sub_0fbfd00(&fr0);
        cw.on = false;
    }
}
}

namespace at_fc6450 {
struct C_fc6450 {
    void sub_0fc30e0();
    void f_fc6450();
    char _0[0x490];
    std::__1::recursive_mutex m490;
};
void C_fc6450::f_fc6450() {
    m490.lock();
    auto cw_ = [&]() INLINE {
        m490.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fc30e0();
    cw.on = false;
    m490.unlock();
}
}

namespace at_fc6d40 {
struct C_fc6d40;
struct C_fc6d40_1;
struct C_fc6d40_7;
struct C_fc6d40_2;
struct C_fc6d40_3;
struct C_fc6d40_4;
struct C_fc6d40_5;
struct C_fc6d40_6;
struct C_fc6d40 {
    void f_fc6d40(C_fc6d40_6* x1);
    void* m0;
    C_fc6d40_1* m8;
};
struct C_fc6d40_1 {
    void sub_0fc7a80(void*, void*);
    char _0[0x38];
    void* m38;
    Owner* m40;
    void* m48;
    void* m50;
};
struct C_fc6d40_7 {
};
struct C_fc6d40_2 {
    void sub_0fc7160(void*);
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
    C_fc6d40_7 m60;
    char _61[0x77];
    void* md8;
    Owner* me0;
    void* me8;
    void* mf0;
};
struct C_fc6d40_3 {
    void sub_0fc6f80(void*, void*, void*);
    char _0[0x8];
    Owner* m8;
    char _10[0x10];
};
struct C_fc6d40_4 {
    void sub_0fc4c30(void*, void*);
    void sub_0fc7910(void*);
    C_fc6d40_2* m0;
    Owner* m8;
};
struct C_fc6d40_5 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_fc6d40_6 {
    char _0[0x10];
    void* m10;
    Owner* m18;
};
extern char data_16c120d;
void C_fc6d40::f_fc6d40(C_fc6d40_6* x1) {
    C_fc6d40_1* x0_4;
    void* x19_1;
    C_fc6d40_2* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    C_fc6d40_1* x1_1;
    Owner* x20_2;
    Owner* x20_3;
    C_fc6d40_2* x21_2;
    void* x22_1;
    C_fc6d40_1* x8_6;
    void* x8_7;
    Owner* x8_9;
    void* x9_5;
    C_fc6d40_3 fr30;
    C_fc6d40_4 fr20;
    C_fc6d40_5 fr0;
    x19_1 = m0;
    x1_1 = m8;
    fr0.m0 = &data_16c120d;
    fr0.m8 = (Owner*)7;
    fr20.sub_0fc7910(x1_1);
    fr30.sub_0fc6f80(&fr0, &fr20, x1);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_4e = fr30.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr20.sub_0fc4c30(x19_1, &fr30);
    c4.on = false;
    }
    x19_2 = fr20.m0;
    x0_4 = m8;
    fr0.m0 = x1->m10;
    fr0.m8 = x1->m18;
    x0_4->sub_0fc7a80(&x19_2->m60, &fr0);
    x8_6 = m8;
    x20_2 = x8_6->m40;
    fr0.m0 = x8_6->m38;
    fr0.m8 = x20_2;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x8_7 = x8_6->m50;
    fr0.m10 = x8_6->m48;
    fr0.m18 = x8_7;
    x19_2->sub_0fc7160(&fr0);
    if (x20_2) {
        x20_2->__release_shared();
    }
    x21_2 = fr20.m0;
    x22_1 = x19_2->me8;
    x8_9 = x19_2->me0;
    x9_5 = x19_2->md8;
    if (x8_9) {
        x8_9->__add_shared();
    }
    x21_2->m40 = x9_5;
    x20_3 = x21_2->m48;
    x21_2->m48 = x8_9;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x21_2->m50 = x22_1;
    x21_2->m58 = x19_2->mf0;
    x19_3 = fr20.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr30.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
}
}

namespace at_fc7160 {
struct C_fc7160;
struct C_fc7160_1;
struct C_fc7160 {
    void f_fc7160(C_fc7160_1* x1);
    char _0[0x138];
    void* m138;
    Owner* m140;
    void* m148;
    void* m150;
};
struct C_fc7160_1 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void C_fc7160::f_fc7160(C_fc7160_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m140;
    m138 = x9_1;
    m140 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m148 = x1->m10;
    m150 = x1->m18;
}
}

namespace at_fc7690 {
struct C_fc7690;
struct C_fc7690_1;
struct C_fc7690 {
    void sub_0fb8f10(void*, void*);
    void f_fc7690(C_fc7690_1* x1, void* x2);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
};
struct C_fc7690_1 {
    void* m0;
    Owner* m8;
};
extern char data_1c32b68;
extern char data_1c32c28;
extern char data_1c32d10;
void C_fc7690::f_fc7690(C_fc7690_1* x1, void* x2) {
    m0 = ((char*)&data_1c32b68 + 72);
    m70 = &data_1c32b68;
    m78 = ((char*)&data_1c32b68 + 144);
    sub_0fb8f10(&data_1c32c28, x2);
    m0 = &data_1c32d10;
    m70 = ((char*)&data_1c32d10 + 136);
    m78 = ((char*)&data_1c32d10 + 208);
    m60 = x1->m0;
    Owner* x8_7 = x1->m8;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
}
}

namespace at_fc7860 {
struct C_fc7860;
struct C_fc7860_3;
struct C_fc7860_4;
struct C_fc7860_1;
struct C_fc7860_2;
struct C_fc7860 {
    void sub_0fb9120(void*);
    void f_fc7860();
    C_fc7860_1* m0;
    char _8[0x60];
    C_fc7860_2* m68;
    void* m70;
    void* m78;
};
struct C_fc7860_3 {
};
struct C_fc7860_4 {
};
struct C_fc7860_1 {
    char _0[0x88];
    C_fc7860_3 m88;
    char _89[0x47];
    C_fc7860_4 md0;
};
struct C_fc7860_2 {
    void sub_0fc78b0();
};
extern char data_1c32c28;
extern C_fc7860_1 data_1c32d10;
void C_fc7860::f_fc7860() {
    m0 = &data_1c32d10;
    m70 = &data_1c32d10.m88;
    m78 = &data_1c32d10.md0;
    m68->sub_0fc78b0();
    sub_0fb9120(&data_1c32c28);
}
}

namespace at_fc7910 {
struct C_fc7910;
struct C_fc7910_1;
struct C_fc7910_2;
struct C_fc7910_3;
struct C_fc7910 {
    void sub_0025340(void*, void*, unsigned long);
    void f_fc7910(C_fc7910_3* x1);
};
struct C_fc7910_1 {
    unsigned long m0;
    void* m8;
};
struct C_fc7910_2 {
    void sub_0fc79c0(void*);
    unsigned long m0;
    char _8[0x8];
};
struct C_fc7910_3 {
    char _0[0x40];
    Owner* m40;
    unsigned long m48;
    void* m50;
};
void C_fc7910::f_fc7910(C_fc7910_3* x1) {
    C_fc7910_1 fr10;
    C_fc7910_2 fr0;
    Owner* x20_1 = x1->m40;
    if (x20_1) {
        x20_1->__add_shared();
        void* x10_2 = x1->m50;
        fr10.m0 = x1->m48;
        fr10.m8 = x10_2;
        x20_1->__release_shared();
    } else {
        void* x9_6 = x1->m50;
        fr10.m0 = x1->m48;
        fr10.m8 = x9_6;
    }
    fr0.sub_0fc79c0(&fr10);
    sub_0025340(&fr10, nullptr, fr0.m0 - fr10.m0);
}
}

namespace at_fc79c0 {
struct C_fc79c0;
struct C_fc79c0_1;
struct C_fc79c0 {
    void sub_0025340(void*, unsigned long, unsigned long);
    void f_fc79c0(C_fc79c0_1* x1);
};
struct C_fc79c0_1 {
    void sub_0fc7a40(void*);
    unsigned long m0;
    unsigned long m8;
};
void C_fc79c0::f_fc79c0(C_fc79c0_1* x1) {
    C_fc79c0* x0_2;
    C_fc79c0_1* x1_1;
    unsigned long x2_1;
    unsigned long x3_1;
    C_fc79c0_1 fr0;
    fr0.sub_0fc7a40(x1);
    unsigned long x8_1 = fr0.m0;
    unsigned long x9_1 = fr0.m8;
    do {
        if (x9_1 != 0) {
            x2_1 = x9_1 - 1;
            unsigned t1 = *(unsigned char*)((char*)((char*)x8_1 + x9_1) - 1);
            x9_1 = x2_1;
            if (t1 == 46) {
                break;
            }
            continue;
        }
        x2_1 = x1->m8;
        x0_2 = this;
        x1_1 = x1;
        x3_1 = 0;
        x0_2->sub_0025340(x1_1, x2_1, x3_1);
        return;
    } while (1);
    x3_1 = x1->m8 - x2_1;
    x1_1 = &fr0;
    x0_2 = this;
    x0_2->sub_0025340(x1_1, x2_1, x3_1);
}
}

namespace at_fc7a40 {
struct C_fc7a40;
struct C_fc7a40_1;
struct C_fc7a40 {
    void sub_0025340(void*, unsigned long, unsigned long);
    void f_fc7a40(C_fc7a40_1* x1);
    unsigned long m0;
    unsigned long m8;
};
struct C_fc7a40_1 {
    unsigned long m0;
    unsigned long m8;
};
void C_fc7a40::f_fc7a40(C_fc7a40_1* x1) {
    unsigned long x10_1 = x1->m0;
    unsigned long x9_1 = x1->m8;
    unsigned long x8_1 = 0;
    do {
        if (x9_1 + x8_1 != 0) {
            unsigned x12_1 = *(unsigned char*)((char*)((char*)((char*)x10_1 + x9_1) - 1) + x8_1);
            x8_1 = x8_1 - 1;
            if (x12_1 == 47) {
                break;
            }
            continue;
        }
        m0 = x10_1;
        m8 = x9_1;
        return;
    } while (1);
    sub_0025340(x1, x9_1 + (x8_1 + 1), ~x8_1);
}
}

namespace at_fc7a80 {
struct C_fc7a80;
struct C_fc7a80_1;
struct C_fc7a80_2;
struct C_fc7a80 {
    void f_fc7a80(void* x1, void* x2);
    char _0[0x60];
    C_fc7a80_1* m60;
    C_fc7a80_2* m68;
};
struct C_fc7a80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0fc9120(void*, void*);
};
struct C_fc7a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_fc7a80::f_fc7a80(void* x1, void* x2) {
    C_fc7a80_1* x20_1 = m60;
    C_fc7a80_2* x19_1 = m68;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        ((Owner*)x19_1)->__add_shared();
    }
    if (x20_1) {
        x20_1->v2();
    }
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
    m60->sub_0fc9120(x1, x2);
    if (x20_1) {
        x20_1->v3();
    }
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_fc7ba0 {
struct C_fc7ba0;
struct C_fc7ba0_1;
struct C_fc7ba0_4;
struct C_fc7ba0_2;
struct C_fc7ba0_3;
struct C_fc7ba0_5;
struct C_fc7ba0 {
    void f_fc7ba0(C_fc7ba0_3* x1);
    char _0[0x60];
    C_fc7ba0_1* m60;
    Owner* m68;
};
struct C_fc7ba0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3() noexcept;
    char _8[0x48];
    C_fc7ba0_2* m50;
};
struct C_fc7ba0_4 {
};
struct C_fc7ba0_2 {
    C_fc7ba0_2* m0;
    char _8[0x8];
    C_fc7ba0_4 m10;
};
struct C_fc7ba0_3 {
    char _0[0x20];
    C_fc7ba0_5* m20;
};
struct C_fc7ba0_5 {
    unsigned sub_0fc9c30(void*);
};
void C_fc7ba0::f_fc7ba0(C_fc7ba0_3* x1) {
    unsigned x0_3;
    Owner* x19_1;
    C_fc7ba0_1* x20_1;
    C_fc7ba0_2* x22_2;
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->v3();
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x20_1 = m60;
    x19_1 = m68;
    if (!x19_1) {
        goto Lfc7be4;
    }
n1:;
    x19_1->__add_shared();
    x19_1->__add_shared();
Lfc7be4:;
    if (!x20_1) {
        goto Lfc7bf8;
    }
n2:;
    x20_1->v2();
Lfc7bf8:;
    if (x19_1) {
        goto Lfc7c78;
    }
Lfc7c14:;
    x22_2 = m60->m50;
    if (!x22_2) {
        goto Lfc7c38;
    }
Lfc7c20:;
    cw.on = true;
    x0_3 = x1->m20->sub_0fc9c30(&x22_2->m10);
    cw.on = false;
    if (!(x0_3 >> 0 & 1)) {
        goto Lfc7c38;
    }
n6:;
    x22_2 = x22_2->m0;
    if (x22_2) {
        goto Lfc7c20;
    }
Lfc7c38:;
    if (!x20_1) {
        goto Lfc7c4c;
    }
n8:;
    x20_1->v3();
Lfc7c4c:;
    if (x19_1) {
        goto Lfc7c94;
    }
Lfc7c68:;
    return;
Lfc7c78:;
    x19_1->__release_shared();
    goto Lfc7c14;
Lfc7c94:;
    x19_1->__release_shared();
    goto Lfc7c68;
}
}

namespace at_fc8640 {
struct C_fc8640;
struct C_fc8640_1;
struct C_fc8640_2;
struct C_fc8640_3;
struct C_fc8640 {
    void f_fc8640(C_fc8640_2* x1, C_fc8640_3* x2);
    unsigned m0;
    char _4[0x6];
    unsigned short ma;
};
struct C_fc8640_1 {
    void* m0;
};
struct C_fc8640_2 {
    unsigned long m0;
    unsigned long m8;
};
struct C_fc8640_3 {
    char _0[0x10];
    unsigned short m10;
    char _12[0x2];
    unsigned m14;
    void* m18;
    unsigned long m20;
    void* m28;
};
void* sub_0fc8da0(unsigned long, unsigned long, void*);
void* sub_0fc8e70(unsigned long, unsigned long, void*);
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_fc8640_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d107d;
extern char data_16e1caa;
extern char data_1b50ee0;
void C_fc8640::f_fc8640(C_fc8640_2* x1, C_fc8640_3* x2) {
    C_fc8640_1* x0_6;
    C_fc8640_1* x0_8;
    C_fc8640_1* x19_2;
    void* x2_1;
    void* x2_2;
    unsigned long x8_3;
    if (x2->m10 < ma) {
        if (m0 == 1918986072) {
            x8_3 = x2->m20;
            if (x8_3 + (unsigned long)x2->m14 <= x1->m8) {
                x2->m20 = x1->m0 + x8_3;
                x2_1 = x2->m18;
                x2->m18 = sub_0fc8da0(x1->m0, x1->m8, x2_1);
                x2_2 = x2->m28;
                x2->m28 = sub_0fc8e70(x1->m0, x1->m8, x2_2);
                return;
            }
            x0_8 = lib___cxa_allocate_exception(16);
            x19_2 = x0_8;
            {
            auto c9_ = [&]() INLINE {
                lib___cxa_free_exception(x19_2);
            };
            Guard<decltype(c9_)> c9{c9_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_8, &data_16e1caa);
            c9.on = false;
            }
            x19_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
            lib___cxa_throw(x19_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
            return;
        }
        return;
    }
    x0_6 = lib___cxa_allocate_exception(16);
    x19_2 = x0_6;
    {
    auto c8_ = [&]() INLINE {
        lib___cxa_free_exception(x19_2);
    };
    Guard<decltype(c8_)> c8{c8_, true};
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16d107d);
    c8.on = false;
    }
    x19_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x19_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_fc8740 {
struct C_fc8740;
struct C_fc8740_4;
struct C_fc8740_1;
struct C_fc8740_2;
struct C_fc8740_3;
struct C_fc8740 {
    void f_fc8740(C_fc8740_2* x1, C_fc8740_3* x2);
    void* m0;
    Owner* m8;
    void* m10;
    unsigned long m18;
};
struct C_fc8740_4 {
};
struct C_fc8740_1 {
    unsigned char m0;
    C_fc8740_4 m1;
};
struct C_fc8740_2 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_fc8740_3 {
    char _0[0x18];
    C_fc8740_1* m18;
};
void C_fc8740::f_fc8740(C_fc8740_2* x1, C_fc8740_3* x2) {
    C_fc8740_1* x8_1 = x2->m18;
    void* x10_1 = x1->m8;
    Owner* x19_1 = x1->m10;
    if (x19_1) {
        x19_1->__add_shared();
        unsigned long x11_3 = x8_1->m0;
        void* x8_2 = &x8_1->m1;
        m0 = x10_1;
        m8 = x19_1;
        x19_1->__add_shared();
        m10 = x8_2;
        m18 = x11_3;
        x19_1->__release_shared();
    } else {
        unsigned long x9_2 = x8_1->m0;
        void* x8_4 = &x8_1->m1;
        m0 = x10_1;
        m8 = nullptr;
        m10 = x8_4;
        m18 = x9_2;
    }
}
}

namespace at_fc9060 {
struct C_fc9060_2;
struct C_fc9060;
struct C_fc9060_1;
struct C_fc9060_2 {
    void sub_0fc8960();
};
struct C_fc9060 {
    void f_fc9060();
    void* m0;
    char _8[0x8];
    C_fc9060_1* m10;
    char _18[0x28];
    C_fc9060_2 m40;
};
struct C_fc9060_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern char data_1c330d0;
void C_fc9060::f_fc9060() {
    m0 = &data_1c330d0;
    m40.sub_0fc8960();
    C_fc9060_1* x19_2 = m10;
    if (!x19_2 || __atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
}
}

namespace at_fc9620 {
struct C_fc9620_0;
struct C_fc9620_1;
struct C_fc9620_2;
struct C_fc9620_3;
struct C_fc9620_4;
struct C_fc9620_0 {
    void sub_0fc97b0() noexcept;
};
struct C_fc9620_1 {
    C_fc9620_1() {}
    C_fc9620_1(const C_fc9620_1&);
    void* m0;
    void* m8;
};
struct C_fc9620_2 {
    void sub_0fc96e0(void*, void*) noexcept;
    char _0[0x8];
    C_fc9620_0* m8;
    char _10[0x10];
};
struct C_fc9620_3 {
    void sub_0fc4730(void*);
    void* m0;
    void* m8;
};
struct C_fc9620_4 {
    char _0[0x30];
    void* m30;
    void* m38;
};
void sub_0fc47b0(void*) noexcept;
C_fc9620_1 f_fc9620(void* x0, C_fc9620_4* x1) noexcept {
    C_fc9620_0* x19_2;
    void* x8_1;
    void* x8_2;
    void* x8_3;
    void* x9_2;
    C_fc9620_1 result;
    C_fc9620_2 fr10;
    C_fc9620_3 fr0;
    x8_1 = x1->m30;
    fr0.m0 = x8_1;
    x8_2 = x1->m38;
    fr0.m8 = x8_2;
    fr10.sub_0fc96e0(x0, &fr0);
    auto cw_ = [&]() INLINE {
        fr10.m8->sub_0fc97b0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr0.sub_0fc4730(&fr10);
    cw.on = false;
    x8_3 = fr0.m0;
    x9_2 = fr0.m8;
    result.m0 = x8_3;
    result.m8 = x9_2;
    sub_0fc47b0(nullptr);
    x19_2 = fr10.m8;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
    return result;
}
}

namespace at_fc9c80 {
struct C_fc9c80_0;
struct C_fc9c80_1;
struct C_fc9c80_0 {
    char _0[0x10];
    C_fc9c80_1* m10;
};
struct C_fc9c80_1 {
    char _0[0x8];
    unsigned short m8;
};
unsigned long f_fc9c80(void* x0, C_fc9c80_0* x1) {
    unsigned long x8_4 = (long)(int)(1 << x1->m10->m8);
    return (x8_4 > 32 ? x8_4 : 32);
}
}

namespace at_fc9dc0 {
struct C_fc9dc0;
struct C_fc9dc0_2;
struct C_fc9dc0_1;
struct C_fc9dc0_3;
struct C_fc9dc0_4;
struct C_fc9dc0 {
    void f_fc9dc0(C_fc9dc0_4* x1);
    C_fc9dc0_2* m0;
    C_fc9dc0_1* m8;
};
struct C_fc9dc0_2 {
    void sub_0fc7d10(void*);
};
struct C_fc9dc0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_fc9dc0_2 m18;
};
struct C_fc9dc0_3 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_fc9dc0_4 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c33148;
void C_fc9dc0::f_fc9dc0(C_fc9dc0_4* x1) {
    C_fc9dc0_1* x0_2;
    Owner* x20_1;
    C_fc9dc0_2* x22_1;
    C_fc9dc0_3 fr0;
    x0_2 = (C_fc9dc0_1*)::operator new(128);
    x0_2->m0 = &data_1c33148;
    x22_1 = &x0_2->m18;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x20_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    fr0.m10 = x1->m10;
    fr0.m18 = x1->m18;
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x22_1->sub_0fc7d10(&fr0);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    m0 = x22_1;
    m8 = x0_2;
}
}

namespace at_fca160 {
struct C_fca160_0 {
    C_fca160_0() {}
    C_fca160_0(const C_fca160_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c2f0f;
C_fca160_0 f_fca160() {
    C_fca160_0 result;
    result.m0 = &data_16c2f0f;
    result.m8 = 5;
    return result;
}
}

namespace at_fca3e0 {
struct C_fca3e0;
struct C_fca3e0_2;
struct C_fca3e0_3;
struct C_fca3e0_1;
struct C_fca3e0 {
    void sub_0fb9120(void*);
    void f_fca3e0();
    C_fca3e0_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    void* m80;
    void* m88;
};
struct C_fca3e0_2 {
};
struct C_fca3e0_3 {
};
struct C_fca3e0_1 {
    char _0[0x88];
    C_fca3e0_2 m88;
    char _89[0x47];
    C_fca3e0_3 md0;
};
extern char data_1c33218;
extern C_fca3e0_1 data_1c33300;
void C_fca3e0::f_fca3e0() {
    Owner* x20_1 = m68;
    m0 = &data_1c33300;
    m80 = &data_1c33300.m88;
    m88 = &data_1c33300.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1c33218);
}
}

namespace at_fca610 {
struct C_fca610_0 {
    C_fca610_0() {}
    C_fca610_0(const C_fca610_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16ca45f;
C_fca610_0 f_fca610() {
    C_fca610_0 result;
    result.m0 = &data_16ca45f;
    result.m8 = 4;
    return result;
}
}

namespace at_fca630 {
struct C_fca630;
struct C_fca630_1;
struct C_fca630 {
    void sub_0fb8f10(void*, void*);
    void f_fca630(C_fca630_1* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
};
struct C_fca630_1 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
extern char data_1c33218;
extern char data_1c33300;
extern char data_1c336e8;
void C_fca630::f_fca630(C_fca630_1* x1) {
    m0 = ((char*)&data_1c336e8 + 72);
    m80 = &data_1c336e8;
    m88 = ((char*)&data_1c336e8 + 144);
    sub_0fb8f10(&data_1c33218, x1);
    m0 = &data_1c33300;
    m80 = ((char*)&data_1c33300 + 136);
    m88 = ((char*)&data_1c33300 + 208);
    m60 = x1->m40;
    Owner* x8_7 = x1->m48;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    m70 = x1->m50;
    m78 = x1->m58;
}
}

namespace at_fca6d0 {
struct C_fca6d0 {
    void f_fca6d0();
    void* m0;
    void* m8;
    char _10[0x8];
    std::__1::mutex m18;
};
extern char data_1c33808;
void C_fca6d0::f_fca6d0() {
    m0 = &data_1c33808;
    m18.~mutex();
    void* x0_2 = m8;
    m8 = nullptr;
    if (x0_2) {
        delete[] (char*)x0_2;
        return;
    }
}
}

namespace at_fca750 {
struct C_fca750 {
    void f_fca750() noexcept;
    char _0[0x18];
    std::__1::mutex m18;
};
void C_fca750::f_fca750() noexcept {
    if (__atomic_fetch_add((unsigned*)((char*)this + 56), 1, __ATOMIC_ACQ_REL) == 0) {
        m18.lock();
    }
}
}

namespace at_fca790 {
struct C_fca790 {
    void f_fca790();
    char _0[0x18];
    std::__1::mutex m18;
};
void C_fca790::f_fca790() {
    if (__atomic_fetch_sub((unsigned*)((char*)this + 56), 1, __ATOMIC_ACQ_REL) == 1) {
        m18.unlock();
        return;
    }
}
}

namespace at_fcc570 {
struct C_fcc570_1;
struct C_fcc570;
struct C_fcc570_1 {
    void sub_0fcb9e0();
};
struct C_fcc570 {
    void f_fcc570();
    void* m0;
    char _8[0x8];
    C_fcc570_1 m10;
    char _11[0xa7];
    void* mb8;
};
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33878;
extern char data_1c338f8;
void C_fcc570::f_fcc570() {
    m0 = &data_1c338f8;
    mb8 = ((char*)&data_1c338f8 + 40);
    m10.sub_0fcb9e0();
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&mb8);
}
}

namespace at_fcc5c0 {
struct C_fcc5c0_1;
struct C_fcc5c0;
struct C_fcc5c0_1 {
    void sub_0fcb9e0();
};
struct C_fcc5c0 {
    void f_fcc5c0();
    void* m0;
    char _8[0x8];
    C_fcc5c0_1 m10;
    char _11[0xa7];
    void* mb8;
};
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33878;
extern char data_1c338f8;
void C_fcc5c0::f_fcc5c0() {
    m0 = &data_1c338f8;
    mb8 = ((char*)&data_1c338f8 + 40);
    m10.sub_0fcb9e0();
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&mb8);
    ::operator delete(this);
}
}

namespace at_fcc620 {
struct C_fcc620_2;
struct C_fcc620_0;
struct C_fcc620_1;
struct C_fcc620_2 {
};
struct C_fcc620_0 {
    void* m0;
    char _8[0x8];
    C_fcc620_2 m10;
    char _11[0xa7];
    void* mb8;
};
struct C_fcc620_1 {
    void* m0;
};
void sub_0fcb9e0(void*);
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33878;
extern char data_1c338f8;
void f_fcc620(C_fcc620_1* x0) {
    C_fcc620_0* x19_1 = (C_fcc620_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m0 = &data_1c338f8;
    x19_1->mb8 = ((char*)&data_1c338f8 + 40);
    sub_0fcb9e0(&x19_1->m10);
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(x19_1, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&x19_1->mb8);
}
}

namespace at_fcc680 {
struct C_fcc680_2;
struct C_fcc680_0;
struct C_fcc680_1;
struct C_fcc680_2 {
};
struct C_fcc680_0 {
    void* m0;
    char _8[0x8];
    C_fcc680_2 m10;
    char _11[0xa7];
    void* mb8;
};
struct C_fcc680_1 {
    void* m0;
};
void sub_0fcb9e0(void*);
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33878;
extern char data_1c338f8;
void f_fcc680(C_fcc680_1* x0) {
    C_fcc680_0* x19_1 = (C_fcc680_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m0 = &data_1c338f8;
    x19_1->mb8 = ((char*)&data_1c338f8 + 40);
    sub_0fcb9e0(&x19_1->m10);
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(x19_1, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&x19_1->mb8);
    ::operator delete(x19_1);
}
}

namespace at_fcc6e0 {
struct C_fcc6e0_1;
struct C_fcc6e0;
struct C_fcc6e0_1 {
    void sub_0fcb9e0();
};
struct C_fcc6e0 {
    void f_fcc6e0();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    C_fcc6e0_1 m28;
    char _29[0xa7];
    void* md0;
};
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33848;
extern char data_1c33878;
extern char data_1c338f8;
void C_fcc6e0::f_fcc6e0() {
    m0 = &data_1c33848;
    m18 = &data_1c338f8;
    md0 = ((char*)&data_1c338f8 + 40);
    m28.sub_0fcb9e0();
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(&m18, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&md0);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_fcc750 {
struct C_fcc750_1;
struct C_fcc750;
struct C_fcc750_1 {
    void sub_0fcb9e0();
};
struct C_fcc750 {
    void f_fcc750();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    C_fcc750_1 m28;
    char _29[0xa7];
    void* md0;
};
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33848;
extern char data_1c33878;
extern char data_1c338f8;
void C_fcc750::f_fcc750() {
    m0 = &data_1c33848;
    m18 = &data_1c338f8;
    md0 = ((char*)&data_1c338f8 + 40);
    m28.sub_0fcb9e0();
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(&m18, &data_1c33878);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&md0);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_fcc890 {
struct C_fcc890_0 {
    unsigned m0;
};
unsigned f_fcc890(void* x0, void* x1) {
    unsigned frc_; C_fcc890_0& frc = *(C_fcc890_0*)&frc_;
    unsigned x8_2 = ((unsigned long)nn::fs::GetEntryType((nn::fs::DirectoryEntryType*)&frc, (char const*)x1) & 4194303) != 514;
    return (unsigned long)(frc.m0 == 1 & x8_2);
}
}

namespace at_fccb00 {
struct C_fccb00_0;
struct C_fccb00_1;
struct C_fccb00_0 {
    void* m0;
};
struct C_fccb00_1 {
    char _0[0x108];
    unsigned long m108;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memmove(unsigned long, unsigned long, unsigned long) __asm__("__builtin_memmove");
C_fccb00_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d10b2;
extern char data_1b50ee0;
void* f_fccb00(C_fccb00_1* x0, unsigned long x1) {
    unsigned long t1;
    unsigned long x0_1;
    C_fccb00_0* x0_4;
    unsigned long x20_1;
    unsigned long x8_1;
    unsigned long x8_2;
    unsigned long x9_1;
    x8_1 = x0->m108;
    t1 = x8_1;
    x9_1 = t1 - x1;
    if (t1 > x1) {
        x20_1 = x9_1 != 0;
        if (x9_1 != x20_1) {
            x0_1 = (unsigned long)((unsigned long)((char*)x0 + x1));
            (unsigned long)__builtin_memmove((void*)x0_1, (void*)((char*)x0_1 + x20_1), x9_1 - x20_1);
            x8_1 = x0->m108;
        }
        x8_2 = x8_1 - x20_1;
        x0->m108 = x8_2;
        *(unsigned char*)((char*)x0 + x8_2) = 0;
        return x0;
    }
    x0_4 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16d10b2);
    cw.on = false;
    x0_4->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
    lib___cxa_throw(x0_4, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
}
}

namespace at_fcce30 {
struct C_fcce30;
struct C_fcce30_1;
struct C_fcce30 {
    void f_fcce30();
    void* m0;
    char _8[0x8];
    C_fcce30_1* m10;
    char _18[0x60];
    std::__1::mutex m78;
};
struct C_fcce30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern char data_1c33a20;
void C_fcce30::f_fcce30() {
    m0 = &data_1c33a20;
    m78.~mutex();
    C_fcce30_1* x19_2 = m10;
    if (!x19_2 || __atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
}
}

namespace at_fcced0 {
struct C_fcced0;
struct C_fcced0_1;
struct C_fcced0 {
    void f_fcced0();
    char _0[0x8];
    C_fcced0_1* m8;
    char _10[0x68];
    std::__1::mutex m78;
};
struct C_fcced0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_fcced0::f_fcced0() {
    if (__atomic_fetch_add((unsigned*)((char*)this + 152), 1, __ATOMIC_ACQ_REL) == 0) {
        [&]() INLINE noexcept { m78.lock(); }();
    }
    m8->v2();
}
}

namespace at_fccf20 {
struct C_fccf20;
struct C_fccf20_1;
struct C_fccf20 {
    void f_fccf20();
    char _0[0x8];
    C_fccf20_1* m8;
    char _10[0x68];
    std::__1::mutex m78;
};
struct C_fccf20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
void C_fccf20::f_fccf20() {
    m8->v3();
    if (__atomic_fetch_sub((unsigned*)((char*)this + 152), 1, __ATOMIC_ACQ_REL) == 1) {
        m78.unlock();
        return;
    }
}
}

namespace at_fcd5e0 {
struct C_fcd5e0;
struct C_fcd5e0_1;
struct C_fcd5e0 {
    Ret f_fcd5e0(void* x1);
    char _0[0x8];
    C_fcd5e0_1* m8;
};
struct C_fcd5e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual Ret v5(void*);
};
Ret C_fcd5e0::f_fcd5e0(void* x1) {
    return m8->v5(x1);
}
}

namespace at_fcdb20 {
struct C_fcdb20_0;
struct C_fcdb20_1;
struct C_fcdb20_5;
struct C_fcdb20_6;
struct C_fcdb20_2;
struct C_fcdb20_3;
struct C_fcdb20_4;
struct C_fcdb20_0 {
    void* m0;
};
struct C_fcdb20_1 {
    void sub_0fc6410();
};
struct C_fcdb20_5 {
};
struct C_fcdb20_6 {
};
struct C_fcdb20_2 {
    char _0[0x48];
    C_fcdb20_5 m48;
    char _49[0xf];
    unsigned long m58;
    C_fcdb20_6 m60;
    char _61[0xf];
    unsigned long m70;
};
struct C_fcdb20_3 {
    void* m0;
    unsigned long m8;
};
struct C_fcdb20_4 {
    void* m0;
    unsigned long m8;
};
void sub_0fb9660();
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_fcdb20_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern Single<1208>* data_1cc6db8;
void f_fcdb20(C_fcdb20_2* x0, C_fcdb20_3* x1, C_fcdb20_4* x2) {
    C_fcdb20_0* x0_7;
    C_fcdb20_0* x0_9;
    C_fcdb20_0* x20_3;
    unsigned long x2_1;
    unsigned long x2_2;
    unsigned long x8_1;
    unsigned long x8_3;
    x2_1 = x1->m8;
    if (x2_1 >= 16) {
        x0_7 = lib___cxa_allocate_exception(16);
        x20_3 = x0_7;
        {
        auto c17_ = [&]() INLINE {
            lib___cxa_free_exception(x20_3);
        };
        Guard<decltype(c17_)> c17{c17_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_7, &data_16e564e);
        c17.on = false;
        }
        x20_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x20_3, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x0->m58 = x2_1;
        if (x2_1 != 0) {
            (unsigned long)__builtin_memcpy(&x0->m48, x1->m0, x2_1);
            x8_1 = x0->m58;
        } else {
            x8_1 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_1) + 72) = 0;
        x2_2 = x2->m8;
        if (x2_2 >= 16) {
            x0_9 = lib___cxa_allocate_exception(16);
            x20_3 = x0_9;
            {
            auto c18_ = [&]() INLINE {
                lib___cxa_free_exception(x20_3);
            };
            Guard<decltype(c18_)> c18{c18_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_9, &data_16e564e);
            c18.on = false;
            }
            x20_3->m0 = ((char*)&lib__ZTVSt12length_error + 16);
            lib___cxa_throw(x20_3, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
        }
        x0->m70 = x2_2;
        if (x2_2 != 0) {
            (unsigned long)__builtin_memcpy(&x0->m60, x2->m0, x2_2);
            x8_3 = x0->m70;
        } else {
            x8_3 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_3) + 96) = 0;
        ((C_fcdb20_1*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660))->sub_0fc6410();
    }
}
}

namespace at_fcdc60 {
struct C_fcdc60;
struct C_fcdc60_1;
struct C_fcdc60_2;
struct C_fcdc60 {
    void f_fcdc60(C_fcdc60_2* x1);
    C_fcdc60_1* m0;
    char _8[0x38];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
struct C_fcdc60_1 {
    char _0[0x18];
    void* m18;
};
struct C_fcdc60_2 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern C_fcdc60_1 data_1c33a60;
void C_fcdc60::f_fcdc60(C_fcdc60_2* x1) {
    C_fcdc60_1* x8_2;
    Owner* x9_2;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = m48;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(this);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    x8_2 = &data_1c33a60;
    m0 = x8_2;
    m40 = x1->m0;
    x9_2 = x1->m8;
    m48 = x9_2;
    if (x9_2) {
        x9_2->__add_shared();
        x8_2 = m0;
    }
    m50 = x1->m10;
    m58 = x1->m18;
    cw.on = true;
    ((void (*)(unsigned long, unsigned long, unsigned long))x8_2->m18)((unsigned long)this, (unsigned long)x1->m10, (unsigned long)x1->m18);
    cw.on = false;
}
}

namespace at_fcde10 {
struct C_fcde10 {
    void f_fcde10(unsigned long x1, unsigned long x2);
    char _0[0x10];
    unsigned long m10;
    unsigned long m18;
    void* m20;
};
void C_fcde10::f_fcde10(unsigned long x1, unsigned long x2) {
    m10 = x1;
    m18 = x1;
    m20 = (void*)((char*)x1 + x2);
}
}

namespace at_fcde20 {
struct C_fcde20;
struct C_fcde20_1;
struct C_fcde20 {
    void sub_0fcdef0(void*, unsigned long, unsigned);
    void f_fcde20(unsigned long x1, unsigned p2, unsigned p3);
    char _0[0x18];
    unsigned long m18;
    char _20[0x30];
    unsigned long m50;
    unsigned long m58;
};
struct C_fcde20_1 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE7seekoffExNS_8ios_base7seekdirEj(void*, unsigned long) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE7seekoffExNS_8ios_base7seekdirEj");
C_fcde20_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt16invalid_argumentD1Ev __asm__("_ZNSt16invalid_argumentD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
extern char data_16dc9f2;
extern char data_1b50ec0;
void C_fcde20::f_fcde20(unsigned long x1, unsigned p2, unsigned p3) {
    C_fcde20_1* x0_2;
    unsigned long x10_1;
    unsigned long x2_1a;
    unsigned long x9_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)p3 >> 4 & 1)) {
        if (p2 != 2) {
            if (p2 != 1) {
                if (p2 == 0) {
                    sub_0fcdef0(nullptr, x1, p3);
                    return;
                }
                x0_2 = lib___cxa_allocate_exception(16);
                cw.on = true;
                lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16dc9f2);
                cw.on = false;
                x0_2->m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
                lib___cxa_throw(x0_2, &data_1b50ec0, &lib__ZNSt16invalid_argumentD1Ev);
                return;
            }
            x9_1 = m50;
            x10_1 = m18;
            x2_1a = x1 - x9_1 + x10_1;
            sub_0fcdef0(nullptr, x2_1a, p3);
            return;
        }
        x2_1a = m58 + x1;
        sub_0fcdef0(nullptr, x2_1a, p3);
        return;
    }
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE7seekoffExNS_8ios_base7seekdirEj(this, x1);
}
}

namespace at_fcdf70 {
struct C_fcdf70;
struct C_fcdf70_1;
struct C_fcdf70_2;
struct C_fcdf70 {
    void f_fcdf70(C_fcdf70_2* x1);
    C_fcdf70_2* m0;
    C_fcdf70_1* m8;
};
struct C_fcdf70_1 {
    void* m0;
    void* m8;
    void* m10;
    C_fcdf70_2* m18;
};
struct C_fcdf70_2 {
    virtual void v0();
    virtual void v1() noexcept;
};
extern char data_1c33ae0;
void C_fcdf70::f_fcdf70(C_fcdf70_2* x1) {
    C_fcdf70_1* x0_2;
    auto cw_ = [&]() INLINE {
        if (x1) {
            x1->v1();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = x1;
    cw.on = true;
    x0_2 = (C_fcdf70_1*)::operator new(32);
    cw.on = false;
    x0_2->m0 = &data_1c33ae0;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m18 = x1;
    m8 = x0_2;
}
}

namespace at_fce210 {
struct C_fce210_1;
struct C_fce210;
struct C_fce210_1 {
};
struct C_fce210 {
    void sub_0fce2e0();
    void f_fce210();
    char _0[0x40];
    C_fce210_1 m40;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_fce210::f_fce210() {
    sub_0fce2e0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m40);
}
}

namespace at_fce240 {
struct C_fce240_1;
struct C_fce240;
struct C_fce240_1 {
};
struct C_fce240 {
    void sub_0fce2e0();
    void f_fce240();
    char _0[0x40];
    C_fce240_1 m40;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
void C_fce240::f_fce240() {
    sub_0fce2e0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&m40);
    ::operator delete(this);
}
}

namespace at_fce270 {
struct C_fce270_0 {
    void* m0;
};
void sub_0fce2e0(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_fce270(C_fce270_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0fce2e0(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 64);
}
}

namespace at_fce2a0 {
struct C_fce2a0_0 {
    void* m0;
};
void sub_0fce2e0(unsigned long);
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(unsigned long) __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void f_fce2a0(C_fce2a0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0fce2e0(x19_1);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_1 + 64);
    ::operator delete((void*)x19_1);
}
}

namespace at_fce2e0 {
struct C_fce2e0;
struct C_fce2e0_1;
struct C_fce2e0_2;
struct C_fce2e0 {
    void f_fce2e0() noexcept;
    void* m0;
    char _8[0x10];
    C_fce2e0_2* m18;
    char _20[0x18];
    C_fce2e0_1* m38;
    void* m40;
    char _48[0x80];
    void* mc8;
    unsigned md0;
};
struct C_fce2e0_1 {
    void sub_0fce030() noexcept;
};
struct C_fce2e0_2 {
    void sub_0fc97b0() noexcept;
};
void lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev");
extern char data_1c33b18;
extern char data_1c33b98;
void C_fce2e0::f_fce2e0() noexcept {
    C_fce2e0_1* x0_2;
    C_fce2e0_2* x20_1;
    m0 = &data_1c33b98;
    m40 = ((char*)&data_1c33b98 + 40);
    auto cw_ = [&]() INLINE {
        m38->sub_0fce030();
        m18->sub_0fc97b0();
        lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c33b18);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 64)).init(nullptr);
    cw.on = false;
    x0_2 = m38;
    mc8 = nullptr;
    md0 = 0xffffffff;
    x0_2->sub_0fce030();
    x20_1 = m18;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    lib__ZNSt3__113basic_istreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c33b18);
}
}

namespace at_fce560 {
struct C_fce560;
struct C_fce560_2;
struct C_fce560_1;
struct C_fce560_3;
struct C_fce560_4;
struct C_fce560 {
    void f_fce560(C_fce560_4* x1, void* x2);
    C_fce560_2* m0;
    C_fce560_1* m8;
};
struct C_fce560_2 {
    void sub_0fceb50(void*, void*);
};
struct C_fce560_1 {
    void* m0;
    void* m8;
    void* m10;
    C_fce560_2 m18;
    char _19[0x7];
    C_fce560_2* m20;
    C_fce560_1* m28;
};
struct C_fce560_3 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_fce560_4 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c33be0;
void C_fce560::f_fce560(C_fce560_4* x1, void* x2) {
    C_fce560_1* x0_2;
    C_fce560_1* x0_4;
    C_fce560_2* x20_2;
    Owner* x21_1;
    C_fce560_3 fr0;
    x0_2 = (C_fce560_1*)::operator new(200);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c33be0;
    x20_2 = &x0_2->m18;
    x21_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x21_1;
    if (x21_1) {
        x21_1->__add_shared();
    }
    fr0.m10 = x1->m10;
    fr0.m18 = x1->m18;
    {
    auto c4_ = [&]() INLINE {
        if (x21_1) {
            x21_1->__release_shared();
        }
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_2->sub_0fceb50(&fr0, x2);
    c4.on = false;
    }
    if (x21_1) {
        x21_1->__release_shared();
    }
    x0_4 = x0_2->m28;
    m0 = x20_2;
    m8 = x0_2;
    if (!x0_4) {
        ((Owner*)x0_2)->__add_shared();
        ((Owner*)x0_2)->__add_weak();
        x0_2->m20 = x20_2;
        x0_2->m28 = x0_2;
Lfce640:;
        ((Owner*)x0_2)->__release_shared();
    } else {
        if ((unsigned long)x0_4->m8 == 0xfffffffffffffffful) {
            ((Owner*)x0_2)->__add_shared();
            ((Owner*)x0_2)->__add_weak();
            x0_2->m20 = x20_2;
            x0_2->m28 = x0_2;
            ((Owner*)x0_4)->__release_weak();
            goto Lfce640;
        }
    }
}
}

namespace at_fce820 {
struct C_fce820;
struct C_fce820_2;
struct C_fce820_3;
struct C_fce820_1;
struct C_fce820 {
    void sub_0fb9120(void*);
    void f_fce820();
    C_fce820_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x18];
    Owner* m88;
    char _90[0x10];
    void* ma0;
    void* ma8;
};
struct C_fce820_2 {
};
struct C_fce820_3 {
};
struct C_fce820_1 {
    char _0[0x88];
    C_fce820_2 m88;
    char _89[0x47];
    C_fce820_3 md0;
};
extern char data_1c33c18;
extern C_fce820_1 data_1c33d00;
void C_fce820::f_fce820() {
    Owner* x20_1 = m88;
    m0 = &data_1c33d00;
    ma0 = &data_1c33d00.m88;
    ma8 = &data_1c33d00.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(&data_1c33c18);
}
}

namespace at_fcea90 {
struct C_fcea90_0 {
    C_fcea90_0() {}
    C_fcea90_0(const C_fcea90_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16ec513;
C_fcea90_0 f_fcea90() {
    C_fcea90_0 result;
    result.m0 = &data_16ec513;
    result.m8 = 4;
    return result;
}
}

namespace at_fceab0 {
struct C_fceab0;
struct C_fceab0_1;
struct C_fceab0 {
    void f_fceab0(C_fceab0_1* x1, void* x2, void* x3);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_fceab0_1 {
    void* m0;
    Owner* m8;
};
void C_fceab0::f_fceab0(C_fceab0_1* x1, void* x2, void* x3) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x22_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x22_1) {
        x22_1->__release_shared();
    }
    m10 = x2;
    m18 = (void*)(unsigned long)(!x2 ? 0 : x3);
}
}

namespace at_fcec80 {
struct C_fcec80;
struct C_fcec80_2;
struct C_fcec80_3;
struct C_fcec80_4;
struct C_fcec80_1;
struct C_fcec80 {
    void f_fcec80();
    C_fcec80_1* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};
struct C_fcec80_2 {
};
struct C_fcec80_3 {
};
struct C_fcec80_4 {
};
struct C_fcec80_1 {
    char _0[0x90];
    C_fcec80_2 m90;
    char _91[0x5f];
    C_fcec80_3 mf0;
    char _f1[0x47];
    C_fcec80_4 m138;
};
extern char data_1b59650;
extern char data_1b59698;
extern C_fcec80_1 data_1c34270;
void C_fcec80::f_fcec80() {
    m20 = &data_1c34270.m90;
    m28 = &data_1c34270.mf0;
    m30 = &data_1c34270.m138;
    m0 = &data_1c34270;
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_fced30 {
struct C_fced30_0;
struct C_fced30_1;
struct C_fced30_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};
struct C_fced30_1 {
    void* m0;
};
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c34270;
void f_fced30(C_fced30_1* x0) {
    C_fced30_0* x8_3 = (C_fced30_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x8_3->m20 = ((char*)&data_1c34270 + 144);
    x8_3->m28 = ((char*)&data_1c34270 + 240);
    x8_3->m30 = ((char*)&data_1c34270 + 312);
    x8_3->m0 = &data_1c34270;
    x8_3->m8 = &data_1b59650;
    x8_3->m10 = &data_1b59698;
    x8_3->m18 = nullptr;
}
}

namespace at_fced80 {
struct C_fced80_0;
struct C_fced80_1;
struct C_fced80_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};
struct C_fced80_1 {
    void* m0;
};
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c34270;
void f_fced80(C_fced80_1* x0) {
    C_fced80_0* x0_1 = (C_fced80_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x0_1->m20 = ((char*)&data_1c34270 + 144);
    x0_1->m28 = ((char*)&data_1c34270 + 240);
    x0_1->m30 = ((char*)&data_1c34270 + 312);
    x0_1->m0 = &data_1c34270;
    x0_1->m8 = &data_1b59650;
    x0_1->m10 = &data_1b59698;
    x0_1->m18 = nullptr;
    ::operator delete(x0_1);
}
}

namespace at_fcf050 {
struct C_fcf050_0;
struct C_fcf050_1;
struct C_fcf050_2;
struct C_fcf050_0 {
    C_fcf050_1* m0;
    C_fcf050_2* m8;
    char _10[0x20];
    Owner* m30;
    char _38[0x18];
    Owner* m50;
};
struct C_fcf050_1 {
    void sub_0fcf050();
};
struct C_fcf050_2 {
    void sub_0fcf050();
};
void f_fcf050(C_fcf050_0* x0) {
    if (x0) {
        x0->m0->sub_0fcf050();
        x0->m8->sub_0fcf050();
        Owner* x20_1 = x0->m50;
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = x0->m30;
        if (x20_2) {
            x20_2->__release_shared();
        }
        ::operator delete(x0);
        return;
    }
}
}

}
// family 0x0fc2f90 _ZN3per9at_fc2f908C_fc2f908f_fc2f90Em
// family 0x0fc30a0 _ZN3per9at_fc30a08C_fc30a08f_fc30a0Ev
// family 0x0fc30e0 _ZN3per9at_fc30e08C_fc30e08f_fc30e0Ev
// family 0x0fc3170 _ZN3per9at_fc31708C_fc31708f_fc3170EPNS0_10C_fc3170_4E
// family 0x0fc3630 _ZN3per9at_fc36308C_fc36308f_fc3630Ev
// family 0x0fc4810 _ZN3per9at_fc48108C_fc48108f_fc4810Ev
// family 0x0fc4850 _ZN3per9at_fc48508C_fc48508f_fc4850Ev
// family 0x0fc48a0 _ZN3per9at_fc48a08C_fc48a08f_fc48a0Ev
// family 0x0fc4bf0 _ZN3per9at_fc4bf08C_fc4bf08f_fc4bf0Ev
// family 0x0fc6450 _ZN3per9at_fc64508C_fc64508f_fc6450Ev
// family 0x0fc6d40 _ZN3per9at_fc6d408C_fc6d408f_fc6d40EPNS0_10C_fc6d40_6E
// family 0x0fc7160 _ZN3per9at_fc71608C_fc71608f_fc7160EPNS0_10C_fc7160_1E
// family 0x0fc7690 _ZN3per9at_fc76908C_fc76908f_fc7690EPNS0_10C_fc7690_1EPv
// family 0x0fc7860 _ZN3per9at_fc78608C_fc78608f_fc7860Ev
// family 0x0fc7910 _ZN3per9at_fc79108C_fc79108f_fc7910EPNS0_10C_fc7910_3E
// family 0x0fc79c0 _ZN3per9at_fc79c08C_fc79c08f_fc79c0EPNS0_10C_fc79c0_1E
// family 0x0fc7a40 _ZN3per9at_fc7a408C_fc7a408f_fc7a40EPNS0_10C_fc7a40_1E
// family 0x0fc7a80 _ZN3per9at_fc7a808C_fc7a808f_fc7a80EPvS2_
// family 0x0fc7ba0 _ZN3per9at_fc7ba08C_fc7ba08f_fc7ba0EPNS0_10C_fc7ba0_3E
// family 0x0fc8640 _ZN3per9at_fc86408C_fc86408f_fc8640EPNS0_10C_fc8640_2EPNS0_10C_fc8640_3E
// family 0x0fc8740 _ZN3per9at_fc87408C_fc87408f_fc8740EPNS0_10C_fc8740_2EPNS0_10C_fc8740_3E
// family 0x0fc9060 _ZN3per9at_fc90608C_fc90608f_fc9060Ev
// family 0x0fc9620 _ZN3per9at_fc96208f_fc9620EPvPNS0_10C_fc9620_4E
// family 0x0fc9c80 _ZN3per9at_fc9c808f_fc9c80EPvPNS0_10C_fc9c80_0E
// family 0x0fc9dc0 _ZN3per9at_fc9dc08C_fc9dc08f_fc9dc0EPNS0_10C_fc9dc0_4E
// family 0x0fca160 _ZN3per9at_fca1608f_fca160Ev
// family 0x0fca3e0 _ZN3per9at_fca3e08C_fca3e08f_fca3e0Ev
// family 0x0fca610 _ZN3per9at_fca6108f_fca610Ev
// family 0x0fca630 _ZN3per9at_fca6308C_fca6308f_fca630EPNS0_10C_fca630_1E
// family 0x0fca6d0 _ZN3per9at_fca6d08C_fca6d08f_fca6d0Ev
// family 0x0fca750 _ZN3per9at_fca7508C_fca7508f_fca750Ev
// family 0x0fca790 _ZN3per9at_fca7908C_fca7908f_fca790Ev
// family 0x0fcc570 _ZN3per9at_fcc5708C_fcc5708f_fcc570Ev
// family 0x0fcc5c0 _ZN3per9at_fcc5c08C_fcc5c08f_fcc5c0Ev
// family 0x0fcc620 _ZN3per9at_fcc6208f_fcc620EPNS0_10C_fcc620_1E
// family 0x0fcc680 _ZN3per9at_fcc6808f_fcc680EPNS0_10C_fcc680_1E
// family 0x0fcc6e0 _ZN3per9at_fcc6e08C_fcc6e08f_fcc6e0Ev
// family 0x0fcc750 _ZN3per9at_fcc7508C_fcc7508f_fcc750Ev
// family 0x0fcc890 _ZN3per9at_fcc8908f_fcc890EPvS1_
// family 0x0fccb00 _ZN3per9at_fccb008f_fccb00EPNS0_10C_fccb00_1Em
// family 0x0fcce30 _ZN3per9at_fcce308C_fcce308f_fcce30Ev
// family 0x0fcced0 _ZN3per9at_fcced08C_fcced08f_fcced0Ev
// family 0x0fccf20 _ZN3per9at_fccf208C_fccf208f_fccf20Ev
// family 0x0fcd5e0 _ZN3per9at_fcd5e08C_fcd5e08f_fcd5e0EPv
// family 0x0fcdb20 _ZN3per9at_fcdb208f_fcdb20EPNS0_10C_fcdb20_2EPNS0_10C_fcdb20_3EPNS0_10C_fcdb20_4E
// family 0x0fcdc60 _ZN3per9at_fcdc608C_fcdc608f_fcdc60EPNS0_10C_fcdc60_2E
// family 0x0fcde10 _ZN3per9at_fcde108C_fcde108f_fcde10Emm
// family 0x0fcde20 _ZN3per9at_fcde208C_fcde208f_fcde20Emjj
// family 0x0fcdf70 _ZN3per9at_fcdf708C_fcdf708f_fcdf70EPNS0_10C_fcdf70_2E
// family 0x0fce210 _ZN3per9at_fce2108C_fce2108f_fce210Ev
// family 0x0fce240 _ZN3per9at_fce2408C_fce2408f_fce240Ev
// family 0x0fce270 _ZN3per9at_fce2708f_fce270EPNS0_10C_fce270_0E
// family 0x0fce2a0 _ZN3per9at_fce2a08f_fce2a0EPNS0_10C_fce2a0_0E
// family 0x0fce2e0 _ZN3per9at_fce2e08C_fce2e08f_fce2e0Ev
// family 0x0fce560 _ZN3per9at_fce5608C_fce5608f_fce560EPNS0_10C_fce560_4EPv
// family 0x0fce820 _ZN3per9at_fce8208C_fce8208f_fce820Ev
// family 0x0fcea90 _ZN3per9at_fcea908f_fcea90Ev
// family 0x0fceab0 _ZN3per9at_fceab08C_fceab08f_fceab0EPNS0_10C_fceab0_1EPvS4_
// family 0x0fcec80 _ZN3per9at_fcec808C_fcec808f_fcec80Ev
// family 0x0fced30 _ZN3per9at_fced308f_fced30EPNS0_10C_fced30_1E
// family 0x0fced80 _ZN3per9at_fced808f_fced80EPNS0_10C_fced80_1E
// family 0x0fcf050 _ZN3per9at_fcf0508f_fcf050EPNS0_10C_fcf050_0E
