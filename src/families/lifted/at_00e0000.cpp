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
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_e0e70 {
struct C_e0e70_2;
struct C_e0e70_3;
struct C_e0e70_4;
struct C_e0e70_5;
struct C_e0e70;
struct C_e0e70_1;
struct C_e0e70_2 {
};
struct C_e0e70_3 {
};
struct C_e0e70_4 {
};
struct C_e0e70_5 {
};
struct C_e0e70 {
    void f_e0e70(void* x1);
    unsigned char m0;
    C_e0e70_2 m1;
    char _2[0x6];
    unsigned long m8;
    void* m10;
    char _18[0x10];
    void* m28;
    Owner* m30;
    char _38[0x8];
    C_e0e70_3 m40;
    char _41[0xf];
    C_e0e70_4 m50;
    char _51[0xf];
    C_e0e70_5 m60;
};
struct C_e0e70_1 {
    void sub_105c140(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
void C_e0e70::f_e0e70(void* x1) {
    void* x2_1;
    unsigned long x9_1;
    C_e0e70_1 fr0;
    unsigned long x8_1 = m0;
    if (x8_1 >> 0 & 1) {
        x9_1 = m8;
    } else {
        x9_1 = x8_1 >> 1;
    }
    if (x1 && x9_1 != 0) {
        if (!(x8_1 >> 0 & 1)) {
            x2_1 = &m1;
        } else {
            x2_1 = m10;
        }
        fr0.sub_105c140(x1, x2_1, &m40, &m50, &m60);
        void* x8_2 = fr0.m0;
        Owner* x9_2 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        m28 = x8_2;
        Owner* x8_3 = m30;
        m30 = x9_2;
        if (x8_3) {
            x8_3->__release_shared();
        }
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_e1830 {
struct C_e1830_4;
struct C_e1830;
struct C_e1830_1;
struct C_e1830_2;
struct C_e1830_3;
struct C_e1830_4 {
    void sub_00cec90() noexcept;
};
struct C_e1830 {
    void f_e1830() noexcept;
    unsigned char m0;
    char _1[0xf];
    void* m10;
    C_e1830_4 m18;
    char _19[0x7];
    Owner* m20;
    C_e1830_1* m28;
    C_e1830_3* m30;
    char _38[0x40];
    C_e1830_2* m78;
};
struct C_e1830_1 {
    void sub_0fd4470();
};
struct C_e1830_2 {
    void sub_00e0e10() noexcept;
};
struct C_e1830_3 {
    void sub_00cec30() noexcept;
};
void lib__ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev");
void C_e1830::f_e1830() noexcept {
    C_e1830_1* x0_1;
    C_e1830_2* x20_1;
    C_e1830_3* x20_2;
    Owner* x20_3;
    C_e1830_3* x20_4;
    x0_1 = m28;
    if (x0_1) {
        auto cw_ = [&]() INLINE {
            m78->sub_00e0e10();
            m30->sub_00cec30();
            m18.sub_00cec90();
            lib__ZNSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev(this);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->sub_0fd4470();
        cw.on = false;
        m28 = nullptr;
        x20_4 = m30;
        m30 = nullptr;
        if (x20_4) {
            ((Owner*)x20_4)->__release_shared();
        }
    }
    x20_1 = m78;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    x20_2 = m30;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    x20_3 = m20;
    if (x20_3) {
        x20_3->__release_shared();
    }
    if (!(m0 >> 0 & 1)) {
        return;
    }
    ::operator delete(m10);
}
}

namespace at_e1a30 {
struct C_e1a30;
struct C_e1a30_1;
struct C_e1a30 {
    void f_e1a30();
    void* m0;
    char _8[0x18];
    C_e1a30_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_e1a30_1 {
    void sub_00e17c0();
};
extern char data_1b5ba30;
void C_e1a30::f_e1a30() {
    m0 = &data_1b5ba30;
    m38.~recursive_mutex();
    m20->sub_00e17c0();
    ::operator delete(this);
}
}

namespace at_e3350 {
struct C_e3350 {
    void sub_00e41d0();
    void sub_10bafa0();
    void f_e3350();
};
void C_e3350::f_e3350() {
    sub_10bafa0();
    sub_00e41d0();
}
}

namespace at_e5d50 {
struct C_e5d50_0;
struct C_e5d50_1;
struct C_e5d50_2;
struct C_e5d50_0 {
    void* m0;
};
struct C_e5d50_1 {
    C_e5d50_2* m0;
};
struct C_e5d50_2 {
    char _0[0x30];
    void* m30;
};
C_e5d50_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
V4 f_e5d50(C_e5d50_1* x0) {
    if (x0) {
        return ((V4 (*)(unsigned))x0->m0->m30)((unsigned)(unsigned long)x0);
    }
    C_e5d50_0* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_e6c60 {
struct C_e6c60 {
    void f_e6c60();
    char _0[0x78];
    void* m78;
    Owner* m80;
    void* m88;
    Owner* m90;
    char _98[0x8];
    Owner* ma0;
    char _a8[0x8];
    Owner* mb0;
    char _b8[0x8];
    Owner* mc0;
    char _c8[0x8];
    void* md0;
    Owner* md8;
};
void C_e6c60::f_e6c60() {
    Owner* x20_1 = m80;
    m78 = nullptr;
    m80 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m90;
    m88 = nullptr;
    m90 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = md8;
    md0 = nullptr;
    md8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = ma0;
    if (x20_4) {
        x20_4->__add_shared();
        x20_4->__release_shared();
    }
    Owner* x20_5 = mb0;
    if (x20_5) {
        x20_5->__add_shared();
        x20_5->__release_shared();
    }
    Owner* x19_2 = mc0;
    if (x19_2) {
        x19_2->__add_shared();
        x19_2->__release_shared();
    }
}
}

namespace at_e8950 {
struct C_e8950;
struct C_e8950_1;
struct C_e8950_2;
struct C_e8950_3;
struct C_e8950_4;
struct C_e8950_5;
struct C_e8950 {
    void f_e8950() noexcept;
    char _0[0x78];
    C_e8950_2* m78;
    char _80[0x8];
    C_e8950_1* m88;
    char _90[0x38];
    unsigned mc8;
};
struct C_e8950_1 {
    float sub_1055830(unsigned, void*, float);
};
struct C_e8950_2 {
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
    virtual float v18(void*, float);
};
struct C_e8950_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e8950_4 {
    void* m0;
    void* m8;
};
struct C_e8950_5 {
    void* m0;
    C_e8950_3* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_e8950::f_e8950() noexcept {
    float s0_2;
    C_e8950_1* x0_1;
    C_e8950_2* x0_2;
    C_e8950_3* x19_1;
    unsigned x1_1;
    C_e8950_4 fr10;
    C_e8950_5 fr0;
    x0_1 = m88;
    if (x0_1) {
        x1_1 = mc8;
        fr10.m0 = nullptr;
        fr10.m8 = nullptr;
        s0_2 = x0_1->sub_1055830(x1_1, &fr10, 0.0f);
    } else {
        x0_2 = m78;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        {
        auto c4_ = [&]() INLINE {
            C_e8950_3* x20_1e = fr0.m8;
            if (x20_1e) {
                ((Owner*)x20_1e)->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        s0_2 = x0_2->v18(&fr0, 0.0f);
        c4.on = false;
        }
        x19_1 = fr0.m8;
        if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            x19_1->v2();
            ((Owner*)x19_1)->__release_weak();
        }
    }
}
}

namespace at_e8a40 {
struct C_e8a40 {
    void f_e8a40();
    char _0[0x8];
    Owner* m8;
};
void C_e8a40::f_e8a40() {
    Owner* x0_1 = m8;
    if (!x0_1) {
        return;
    }
    x0_1->__release_weak();
}
}

namespace at_e8be0 {
struct C_e8be0_0;
struct C_e8be0_1;
struct C_e8be0_2;
struct C_e8be0_3;
struct C_e8be0_4;
struct C_e8be0_5;
struct C_e8be0_0 {
    C_e8be0_0() {}
    C_e8be0_0(const C_e8be0_0&);
    void* m0;
};
struct C_e8be0_1 {
    void* m0;
    Owner* m8;
};
struct C_e8be0_2 {
    void* m0;
    Owner* m8;
};
struct C_e8be0_3 {
    Owner* m0;
};
struct C_e8be0_4 {
    float m0;
};
struct C_e8be0_5 {
    float m0;
};
extern C_e8be0_1 data_1cacc68;
extern C_e8be0_2 data_1cacc78;
extern C_e8be0_3 data_1cacc80;
extern C_e8be0_4 data_1cacc88;
extern C_e8be0_5 data_1cc6e88;
C_e8be0_0 f_e8be0() {
    float s0_1;
    float s0_2;
    float s1_1;
    Owner* x0_1;
    void* x8_3;
    Owner* x8_4;
    C_e8be0_0 result;
    s0_1 = data_1cc6e88.m0;
    s1_1 = data_1cacc88.m0;
    s0_2 = s1_1 - s0_1;
    data_1cacc88.m0 = (s0_2 <= 0.0f ? 0.0f : s0_2);
    x8_3 = data_1cacc78.m0;
    x0_1 = data_1cacc78.m8;
    if (x0_1) {
        goto Le8c54;
    }
Le8c24:;
    data_1cacc68.m0 = x8_3;
    x8_4 = data_1cacc68.m8;
    data_1cacc68.m8 = x0_1;
    if (x8_4) {
        goto Le8c6c;
    }
n2:;
    data_1cacc78.m0 = nullptr;
    data_1cacc78.m8 = nullptr;
    if (x0_1) {
        goto Le8c84;
    }
Le8c44:;
    result.m0 = nullptr;
    return result;
Le8c54:;
    x0_1->__add_weak();
    goto Le8c24;
Le8c6c:;
    x8_4->__release_weak();
    x0_1 = data_1cacc80.m0;
    data_1cacc78.m0 = nullptr;
    data_1cacc78.m8 = nullptr;
    if (!x0_1) {
        goto Le8c44;
    }
Le8c84:;
    x0_1->__release_weak();
    goto Le8c44;
}
}

namespace at_e8c90 {
struct C_e8c90_0;
struct C_e8c90_1;
struct C_e8c90_2;
struct C_e8c90_0 {
    void* m0;
};
struct C_e8c90_1 {
    void sub_00e4670(void*) noexcept;
};
struct C_e8c90_2 {
    char _0[0x1f8];
    C_e8c90_1 m1f8;
};
void sub_00e8d40() noexcept;
void sub_0fac140();
void sub_0facb00();
extern char data_1cacc68;
extern std::unique_ptr<Single<1760>, void (*)(Single<1760>*)> data_1cc6d98;
void f_e8c90() {
    C_e8c90_0 frh;
    sub_00e8d40();
    C_e8c90_1* x0_1 = &((C_e8c90_2*)single<1760>(&data_1cc6d98, (void*)sub_0fac140, (void*)sub_0facb00))->m1f8;
    frh.m0 = &data_1cacc68;
    x0_1->sub_00e4670(&frh);
}
}

namespace at_e8d40 {
struct C_e8d40_0;
struct C_e8d40_1;
struct C_e8d40_0 {
    void* m0;
    Owner* m8;
};
struct C_e8d40_1 {
    void* m0;
    Owner* m8;
};
extern C_e8d40_0 data_1cacc68;
extern C_e8d40_1 data_1cacc78;
void f_e8d40() {
    Owner* x0_1 = data_1cacc68.m8;
    data_1cacc68.m0 = nullptr;
    data_1cacc68.m8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = data_1cacc78.m8;
    data_1cacc78.m0 = nullptr;
    data_1cacc78.m8 = nullptr;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_e8d90 {
struct C_e8d90;
struct C_e8d90_1;
struct C_e8d90_2;
struct C_e8d90_3;
struct C_e8d90_4;
struct C_e8d90 {
    void sub_00e8e90(void*, void*);
    void f_e8d90();
    void* m0;
    void* m8;
};
struct C_e8d90_1 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x28];
    unsigned m40;
};
struct C_e8d90_2 {
    C_e8d90_1* m0;
};
struct C_e8d90_3 {
    Owner* m0;
};
struct C_e8d90_4 {
    float m0;
};
extern C_e8d90_2 data_1cacc68;
extern C_e8d90_3 data_1cacc70;
extern C_e8d90_4 data_1cacc88;
void C_e8d90::f_e8d90() {
    Owner* x0_1;
    Owner* x0_2;
    C_e8d90_1* x8_3;
    auto cw_ = [&]() INLINE {
        x0_2->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = data_1cacc70.m0;
    if (x0_1) {
        goto Le8dbc;
    }
Le8dac:;
    m0 = nullptr;
    m8 = nullptr;
Le8db0:;
    return;
Le8dbc:;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto Le8dac;
    }
n2:;
    x8_3 = data_1cacc68.m0;
    if (!x8_3 || (x8_3->m40 & 1073741847) != 23 || data_1cacc88.m0 > 0.0f) {
        goto Le8e40;
    }
n5:;
    cw.on = true;
    sub_00e8e90(x8_3->m8, x8_3->m10);
    cw.on = false;
Le8e08:;
    x0_2->__release_shared();
    goto Le8db0;
Le8e40:;
    m0 = nullptr;
    m8 = nullptr;
    goto Le8e08;
}
}

namespace at_e90e0 {
struct C_e90e0;
struct C_e90e0_1;
struct C_e90e0 {
    void f_e90e0();
    void* m0;
    char _8[0x18];
    C_e90e0_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_e90e0_1 {
    void sub_00e8ff0();
};
extern char data_1b5bd28;
void C_e90e0::f_e90e0() {
    m0 = &data_1b5bd28;
    m38.~recursive_mutex();
    m20->sub_00e8ff0();
    ::operator delete(this);
}
}

namespace at_e9ca0 {
struct C_e9ca0;
struct C_e9ca0_1;
struct C_e9ca0 {
    void sub_00a9270();
    void f_e9ca0();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    char _160[0x8];
    C_e9ca0_1* m168;
    char _170[0x10];
    std::__1::recursive_mutex m180;
};
struct C_e9ca0_1 {
    void sub_00e8ff0();
};
extern char data_1b5bc70;
extern char data_1b5bd10;
extern char data_1b5bd28;
extern char data_1b5bd70;
void C_e9ca0::f_e9ca0() {
    m0 = &data_1b5bc70;
    m148 = &data_1b5bd28;
    m180.~recursive_mutex();
    m168->sub_00e8ff0();
    m148 = &data_1b5bd70;
    m150 = &data_1b5bd10;
    m158 = nullptr;
    sub_00a9270();
}
}

namespace at_e9d00 {
struct C_e9d00;
struct C_e9d00_1;
struct C_e9d00 {
    void sub_00a9270();
    void f_e9d00();
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    char _160[0x8];
    C_e9d00_1* m168;
    char _170[0x10];
    std::__1::recursive_mutex m180;
};
struct C_e9d00_1 {
    void sub_00e8ff0();
};
extern char data_1b5bc70;
extern char data_1b5bd10;
extern char data_1b5bd28;
extern char data_1b5bd70;
void C_e9d00::f_e9d00() {
    m0 = &data_1b5bc70;
    m148 = &data_1b5bd28;
    m180.~recursive_mutex();
    m168->sub_00e8ff0();
    m148 = &data_1b5bd70;
    m150 = &data_1b5bd10;
    m158 = nullptr;
    sub_00a9270();
    ::operator delete(this);
}
}

namespace at_eae40 {
struct C_eae40;
struct C_eae40_1;
struct C_eae40_2;
struct C_eae40 {
    C_eae40_1 f_eae40();
    char _0[0x8];
    C_eae40_2* m8;
};
struct C_eae40_1 {
    C_eae40_1() {}
    C_eae40_1(const C_eae40_1&);
    void* m0;
};
struct C_eae40_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_eae40_1 C_eae40::f_eae40() {
    C_eae40_1 result;
    C_eae40_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v16();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_ebbe0 {
struct C_ebbe0_2;
struct C_ebbe0;
struct C_ebbe0_1;
struct C_ebbe0_2 {
};
struct C_ebbe0 {
    void f_ebbe0();
    char _0[0x2b8];
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    char _2d8[0x8];
    C_ebbe0_2 m2e0;
    char _2e1[0x1f];
    C_ebbe0_1* m300;
};
struct C_ebbe0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_ebbe0::f_ebbe0() {
    Owner* x20_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_ebbe0_1* x0_1p = m300;
    m300 = nullptr;
    if ((void*)&m2e0 != (void*)x0_1p) {
        if (!x0_1p) {
            return;
        }
        x0_1p->v5();
        return;
    }
    x0_1p->v4();
}
}

namespace at_ec230 {
struct C_ec230;
struct C_ec230_1;
struct C_ec230 {
    float f_ec230();
    char _0[0x160];
    C_ec230_1* m160;
};
struct C_ec230_1 {
    char _0[0x4];
    float m4;
    float m8;
};
float C_ec230::f_ec230() {
    C_ec230_1* x8_1 = m160;
    float s0_2 = x8_1->m4 + x8_1->m8;
    return s0_2 + s0_2;
}
}

namespace at_ec290 {
struct C_ec290 {
    void f_ec290(unsigned p1);
    char _0[0x168];
    unsigned m168;
};
void C_ec290::f_ec290(unsigned p1) {
    m168 = m168 + p1;
}
}

namespace at_ec2a0 {
struct C_ec2a0 {
    void f_ec2a0(unsigned p1);
    char _0[0x168];
    unsigned m168;
};
void C_ec2a0::f_ec2a0(unsigned p1) {
    unsigned x8_2 = m168 - p1;
    m168 = x8_2 & ~(unsigned)((int)x8_2 >> 31);
}
}

namespace at_ec2c0 {
struct C_ec2c0 {
    unsigned long f_ec2c0();
    char _0[0x168];
    unsigned m168;
};
unsigned long C_ec2c0::f_ec2c0() {
    return (unsigned long)((int)m168 < 1);
}
}

namespace at_ec2d0 {
struct C_ec2d0 {
    void f_ec2d0();
    char _0[0x168];
    unsigned m168;
    unsigned short m16c;
};
void C_ec2d0::f_ec2d0() {
    m168 = m16c;
}
}

namespace at_ec2f0 {
struct C_ec2f0;
struct C_ec2f0_1;
struct C_ec2f0 {
    unsigned long f_ec2f0();
    char _0[0x160];
    C_ec2f0_1* m160;
};
struct C_ec2f0_1 {
    char _0[0x10];
    unsigned char m10;
};
unsigned long C_ec2f0::f_ec2f0() {
    return (unsigned long)m160->m10;
}
}

namespace at_ec300 {
struct C_ec300 {
    unsigned f_ec300();
    char _0[0x160];
    void* m160;
};
unsigned C_ec300::f_ec300() {
    return *(unsigned short*)((char*)m160 + 17) & 1;
}
}

namespace at_ecca0 {
struct C_ecca0 {
    void f_ecca0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x4];
    short mc4;
    short mc6;
    char _c8[0xa6];
    unsigned char m16e;
    char _16f[0xf5];
    unsigned char m264;
};
extern char data_16b0050;
void C_ecca0::f_ecca0() {
    V4 q0_1 = vOne(0.949999988079071f);
    if (m264 != 0 && (int)mc4 >= (int)mc6) {
        q0_1 = vOne(*(float*)((char*)&data_16b0050 + ((unsigned long)((m16e | 4) == 4) << 2)));
    }
    mb0 = vMul(mb0, vDup(q0_1, 0));
}
}

namespace at_ed860 {
struct C_ed860;
struct C_ed860_1;
struct C_ed860_2;
struct C_ed860_3;
struct C_ed860_4;
struct C_ed860_5;
struct C_ed860 {
    void f_ed860(unsigned p1);
    C_ed860_1* m0;
};
struct C_ed860_1 {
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
    virtual C_ed860_4* v24(unsigned);
};
struct C_ed860_2 {
    unsigned long m0;
    void* m8;
};
struct C_ed860_3 {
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
struct C_ed860_4 {
    C_ed860_5* m0;
};
struct C_ed860_5 {
    char _0[0x18];
    C_ed860_3* m18;
};
void C_ed860::f_ed860(unsigned p1) {
    C_ed860_1* x0_8;
    C_ed860_2 fr0;
    C_ed860_1* x0_1 = m0;
    if (x0_1 && x0_1->v23(p1) != 0) {
        unsigned x20_1 = 0;
        do {
            C_ed860_1* x0_3 = m0;
            C_ed860_3* x0_5 = x0_3->v24(x20_1)->m0->m18;
            Pair pr1;
            [&]() INLINE noexcept { pr1 = x0_5->v23(); }();
            unsigned long x0_6 = pairA(pr1);
            fr0.m0 = x0_6;
            fr0.m8 = (void*)pairB(pr1);
            *(unsigned*)&fr0 = p1 << 5 | (unsigned)x0_6;
            C_ed860_1* x0_7 = m0;
            x0_7->v19(x20_1, &fr0);
            x0_8 = m0;
            x20_1 = x20_1 + 1;
        } while (x20_1 < (*(unsigned (***)(void*))x0_8)[23]((void*)x0_8));
    }
}
}

namespace at_ed920 {
struct C_ed920_0;
struct C_ed920_1;
struct C_ed920_2;
struct C_ed920_3;
struct C_ed920_0 {
    unsigned short m0;
    char _2[0x2];
};
struct C_ed920_1 {
    void* m0;
};
struct C_ed920_2 {
    C_ed920_3* m0;
};
struct C_ed920_3 {
    char _0[0x30];
    void* m30;
};
C_ed920_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_ed920(C_ed920_2* x0, unsigned p1) {
    unsigned short frc_; C_ed920_0& frc = *(C_ed920_0*)&frc_;
    frc.m0 = p1;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc) & 1;
    }
    C_ed920_1* x0_4 = lib___cxa_allocate_exception(8);
    x0_4->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_4, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_edbc0 {
struct C_edbc0;
struct C_edbc0_1;
struct C_edbc0_2;
struct C_edbc0 {
    C_edbc0_1 f_edbc0();
    char _0[0x8];
    C_edbc0_2* m8;
};
struct C_edbc0_1 {
    C_edbc0_1() {}
    C_edbc0_1(const C_edbc0_1&);
    void* m0;
};
struct C_edbc0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_edbc0_1 C_edbc0::f_edbc0() {
    C_edbc0_1 result;
    C_edbc0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v28();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_ef8d0 {
struct C_ef8d0;
struct C_ef8d0_1;
struct C_ef8d0_2;
struct C_ef8d0_3;
struct C_ef8d0_4;
struct C_ef8d0_5;
struct C_ef8d0 {
    unsigned sub_00ef180(float) noexcept;
    unsigned f_ef8d0(C_ef8d0_4* x1, unsigned long x2, unsigned long x3, V4 q0) noexcept;
    char _0[0x278];
    C_ef8d0_5* m278;
    Owner* m280;
};
struct C_ef8d0_1 {
    V4 m0;
};
struct C_ef8d0_2 {
    void sub_00cbe70(float, float) noexcept;
    unsigned m0;
    char _4[0x4];
};
struct C_ef8d0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ef8d0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ef8d0_4 {
    V4 m0;
};
struct C_ef8d0_5 {
    char _0[0x80];
    C_ef8d0_3* m80;
};
extern C_ef8d0_1 data_1cc6e10;
unsigned C_ef8d0::f_ef8d0(C_ef8d0_4* x1, unsigned long x2, unsigned long x3, V4 q0) noexcept {
    float s0;
    unsigned x20_1;
    C_ef8d0_1* x8_3;
    C_ef8d0_2 fr8;
    unsigned x0_1 = sub_00ef180(s0);
    if ((x0_1 & 255) == 0) {
        x20_1 = 0;
    } else {
        Owner* x0_4 = m280->lock();
        C_ef8d0_3* x24_2 = m278->m80;
        if (x24_2) {
            if (x24_2->me0 != 0) {
                x24_2->sub_0fb63e0();
            }
            x8_3 = &x24_2->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        V4 q0_2 = vSub(x8_3->m0, x1->m0);
        fr8.m0 = 0;
        fr8.sub_00cbe70(vGet(q0_2, 0), vGet(q0_2, 2));
        unsigned t2 = fr8.m0;
        unsigned t3 = (unsigned)x2;
        unsigned x8_5 = t2 - t3;
        x20_1 = (((int)(t2 - t3) < 0 ? -x8_5 : x8_5) > (unsigned)x3 ? 0 : x0_1);
        if (x0_4) {
            x0_4->__release_shared();
        }
    }
    return x20_1;
}
}

namespace at_efd10 {
struct Own;
struct C_efd10;
struct C_efd10_1;
struct C_efd10_2;
struct C_efd10 {
    void f_efd10();
    char _0[0x2c8];
    void* m2c8;
    Owner* m2d0;
    unsigned m2d8;
};
struct C_efd10_1 {
    bool sub_00efeb0();
    void* m0;
    Owner* m8;
};
struct C_efd10_2 {
    void sub_00eff20(unsigned);
    void* m0;
    Owner* m8;
};
void sub_00efeb0();
void C_efd10::f_efd10() {
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    bool x21_2;
    void* x8_1;
    void* x8_4;
    void* x8_8;
    C_efd10_1 fr10;
    C_efd10_2 fr0;
    x8_1 = m2c8;
    x20_1 = m2d0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        x8_4 = m2c8;
        x20_2 = m2d0;
        fr10.m0 = x8_4;
        fr10.m8 = x20_2;
        if (x20_2) {
            x20_2->__add_shared();
            x21_2 = fr10.sub_00efeb0();
            x20_2->__release_shared();
            if (x21_2) {
Lefdc0:;
                x8_8 = m2c8;
                x20_3 = m2d0;
                fr0.m0 = x8_8;
                fr0.m8 = x20_3;
                if (x20_3) {
                    x20_3->__add_shared();
                    fr0.sub_00eff20(16);
                    x20_3->__release_shared();
                } else {
                    fr0.sub_00eff20(16);
                }
                m2d8 = 1;
            }
        } else {
            if (((unsigned (*)(unsigned long))sub_00efeb0)((unsigned long)&fr10) >> 0 & 1) {
                goto Lefdc0;
            }
        }
    }
}
}

}
// family 0x00e0e70 _ZN3per8at_e0e707C_e0e707f_e0e70EPv
// family 0x00e1830 _ZN3per8at_e18307C_e18307f_e1830Ev
// family 0x00e1a30 _ZN3per8at_e1a307C_e1a307f_e1a30Ev
// family 0x00e3350 _ZN3per8at_e33507C_e33507f_e3350Ev
// family 0x00e5d50 _ZN3per8at_e5d507f_e5d50EPNS0_9C_e5d50_1E
// family 0x00e6c60 _ZN3per8at_e6c607C_e6c607f_e6c60Ev
// family 0x00e8950 _ZN3per8at_e89507C_e89507f_e8950Ev
// family 0x00e8a40 _ZN3per8at_e8a407C_e8a407f_e8a40Ev
// family 0x00e8be0 _ZN3per8at_e8be07f_e8be0Ev
// family 0x00e8c90 _ZN3per8at_e8c907f_e8c90Ev
// family 0x00e8d40 _ZN3per8at_e8d407f_e8d40Ev
// family 0x00e8d90 _ZN3per8at_e8d907C_e8d907f_e8d90Ev
// family 0x00e90e0 _ZN3per8at_e90e07C_e90e07f_e90e0Ev
// family 0x00e9ca0 _ZN3per8at_e9ca07C_e9ca07f_e9ca0Ev
// family 0x00e9d00 _ZN3per8at_e9d007C_e9d007f_e9d00Ev
// family 0x00eae40 _ZN3per8at_eae407C_eae407f_eae40Ev
// family 0x00ebbe0 _ZN3per8at_ebbe07C_ebbe07f_ebbe0Ev
// family 0x00ec230 _ZN3per8at_ec2307C_ec2307f_ec230Ev
// family 0x00ec290 _ZN3per8at_ec2907C_ec2907f_ec290Ej
// family 0x00ec2a0 _ZN3per8at_ec2a07C_ec2a07f_ec2a0Ej
// family 0x00ec2c0 _ZN3per8at_ec2c07C_ec2c07f_ec2c0Ev
// family 0x00ec2d0 _ZN3per8at_ec2d07C_ec2d07f_ec2d0Ev
// family 0x00ec2f0 _ZN3per8at_ec2f07C_ec2f07f_ec2f0Ev
// family 0x00ec300 _ZN3per8at_ec3007C_ec3007f_ec300Ev
// family 0x00ecca0 _ZN3per8at_ecca07C_ecca07f_ecca0Ev
// family 0x00ed860 _ZN3per8at_ed8607C_ed8607f_ed860Ej
// family 0x00ed920 _ZN3per8at_ed9207f_ed920EPNS0_9C_ed920_2Ej
// family 0x00edbc0 _ZN3per8at_edbc07C_edbc07f_edbc0Ev
// family 0x00ef8d0 _ZN3per8at_ef8d07C_ef8d07f_ef8d0EPNS0_9C_ef8d0_4EmmDv4_f
// family 0x00efd10 _ZN3per8at_efd107C_efd107f_efd10Ev
