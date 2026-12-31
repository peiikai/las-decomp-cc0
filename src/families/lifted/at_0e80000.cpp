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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_e80610 {
struct C_e80610;
struct C_e80610_1;
struct C_e80610_2;
struct C_e80610 {
    void f_e80610();
    char _0[0x6c8];
    C_e80610_1* m6c8;
    char _6d0[0x10];
    C_e80610_2* m6e0;
};
struct C_e80610_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_e80610_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e80610::f_e80610() {
    m6e0->v4(0);
    m6c8->v4(1);
    m6c8->v24(1.0f);
}
}

namespace at_e80670 {
struct C_e80670;
struct C_e80670_1;
struct C_e80670_2;
struct C_e80670 {
    void f_e80670();
    char _0[0x6c8];
    C_e80670_1* m6c8;
    char _6d0[0x10];
    C_e80670_2* m6e0;
};
struct C_e80670_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e80670_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_e80670::f_e80670() {
    m6c8->v4(0);
    m6e0->v4(1);
    m6e0->v24(1.0f);
}
}

namespace at_e806d0 {
struct C_e806d0;
struct C_e806d0_1;
struct C_e806d0_2;
struct C_e806d0 {
    void sub_0823120(void*);
    void f_e806d0(C_e806d0_2* x1) noexcept;
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
};
struct C_e806d0_1 {
    C_e806d0_2* m0;
    void* m8;
};
struct C_e806d0_2 {
    char _0[0x50];
    void* m50;
};
void C_e806d0::f_e806d0(C_e806d0_2* x1) noexcept {
    C_e806d0_1 fr0;
    m0 = nullptr;
    m80 = nullptr;
    m8 = nullptr;
    m18 = nullptr;
    m70 = nullptr;
    m28 = nullptr;
    m60 = nullptr;
    m38 = nullptr;
    m50 = nullptr;
    m48 = nullptr;
    m40 = nullptr;
    m58 = nullptr;
    m30 = nullptr;
    m68 = nullptr;
    m20 = nullptr;
    m78 = nullptr;
    m10 = nullptr;
    void* x8_1 = x1->m50;
    fr0.m0 = x1;
    fr0.m8 = x8_1;
    sub_0823120(&fr0);
}
}

namespace at_e807a0 {
struct C_e807a0;
struct C_e807a0_4;
struct C_e807a0_1;
struct C_e807a0_2;
struct C_e807a0_3;
struct C_e807a0 {
    void f_e807a0(C_e807a0_3* x1);
    void* m0;
    C_e807a0_1* m8;
};
struct C_e807a0_4 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_e807a0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e807a0_4 m18;
    void* m20;
    C_e807a0_1* m28;
    char _30[0x60];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
};
struct C_e807a0_2 {
    C_e807a0_3* m0;
    void* m8;
};
struct C_e807a0_3 {
    char _0[0x20];
    void* m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c27e80;
extern char data_1c2ccd0;
void C_e807a0::f_e807a0(C_e807a0_3* x1) {
    C_e807a0_1* x0_2;
    C_e807a0_1* x0_4;
    void* x8_3;
    C_e807a0_2 fr0;
    x0_2 = (C_e807a0_1*)::operator new(184);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c27e80;
    x8_3 = x1->m20;
    fr0.m0 = x1;
    fr0.m8 = x8_3;
    {
    auto c4_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->m18.sub_0e591d0(&fr0, 0xffffffff, 0, 1);
    c4.on = false;
    }
    x0_4 = x0_2->m28;
    x0_2->m90 = nullptr;
    x0_2->m98 = nullptr;
    x0_2->m18.m0 = &data_1c2ccd0;
    x0_2->ma0 = nullptr;
    x0_2->mb0 = nullptr;
    x0_2->ma8 = nullptr;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (x0_4) {
        goto Le8089c;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Le80854:;
    ((Owner*)x0_2)->__release_shared();
Le80868:;
    return;
Le8089c:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Le80868;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Le80854;
}
}

namespace at_e82970 {
struct C_e82970;
struct C_e82970_3;
struct C_e82970_1;
struct C_e82970_2;
struct C_e82970 {
    void f_e82970(void* x1);
    void* m0;
    C_e82970_1* m8;
};
struct C_e82970_3 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_e82970_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e82970_3 m18;
    void* m20;
    C_e82970_1* m28;
    char _30[0x60];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    void* m130;
    void* m138;
    void* m140;
    void* m148;
    unsigned char m150;
};
struct C_e82970_2 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_1c27c50;
extern char data_1c2da60;
void C_e82970::f_e82970(void* x1) {
    C_e82970_1* x0_2;
    C_e82970_1* x0_6;
    C_e82970_2 fr0;
    x0_2 = (C_e82970_1*)::operator new(344);
    fr0.m0 = x1;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c27c50;
    fr0.m8 = (void*)(__builtin_strlen((char*)x1));
    {
    auto c4_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->m18.sub_0e591d0(&fr0, 0xffffffff, 0, 1);
    c4.on = false;
    }
    x0_6 = x0_2->m28;
    x0_2->m90 = nullptr;
    x0_2->m98 = nullptr;
    x0_2->m18.m0 = &data_1c2da60;
    x0_2->ma0 = nullptr;
    x0_2->m148 = nullptr;
    x0_2->m150 = 1;
    x0_2->mb0 = nullptr;
    x0_2->m138 = nullptr;
    x0_2->mc0 = nullptr;
    x0_2->m128 = nullptr;
    x0_2->md0 = nullptr;
    x0_2->m118 = nullptr;
    x0_2->me0 = nullptr;
    x0_2->m108 = nullptr;
    x0_2->mf0 = nullptr;
    x0_2->mf8 = nullptr;
    x0_2->m100 = nullptr;
    x0_2->me8 = nullptr;
    x0_2->m110 = nullptr;
    x0_2->md8 = nullptr;
    x0_2->m120 = nullptr;
    x0_2->mc8 = nullptr;
    x0_2->m130 = nullptr;
    x0_2->mb8 = nullptr;
    x0_2->m140 = nullptr;
    x0_2->ma8 = nullptr;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (x0_6) {
        goto Le82aa0;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Le82a58:;
    ((Owner*)x0_2)->__release_shared();
Le82a6c:;
    return;
Le82aa0:;
    if ((unsigned long)x0_6->m8 != 0xfffffffffffffffful) {
        goto Le82a6c;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_6)->__release_weak();
    goto Le82a58;
}
}

namespace at_e838b0 {
struct C_e838b0 {
    unsigned f_e838b0(void* x1, unsigned long x2);
    void* m0;
    unsigned long m8;
};
void lib___builtin_memcmp(void*, void*, unsigned long) __asm__("__builtin_memcmp");
unsigned C_e838b0::f_e838b0(void* x1, unsigned long x2) {
    void* x0_1;
    unsigned x0_2;
    unsigned long x20_1;
    unsigned long x2_1;
    x0_1 = m0;
    if (x0_1) {
        if (x1) {
            x20_1 = m8;
            if (x20_1 < x2) {
                x2_1 = x20_1;
                if (x20_1 != 0) {
Le838e4:;
                    x0_2 = (unsigned long)__builtin_memcmp(x0_1, x1, x2_1);
                    if (x0_2 == 0) {
Le838ec:;
                        x0_2 = (x20_1 == x2 ? 0 : (x20_1 >= x2 ? 0xffffffff00000001ul : 0xffffffff));
                    }
                } else {
                    goto Le838ec;
                }
            } else {
                x2_1 = x2;
                if (x2 == 0) {
                    goto Le838ec;
                }
                goto Le838e4;
            }
        } else {
            x0_2 = 1;
        }
    } else {
        x0_2 = (unsigned)(x1 ? -1 : 0);
    }
    return x0_2;
}
}

namespace at_e83e10 {
struct C_e83e10;
struct C_e83e10_3;
struct C_e83e10_1;
struct C_e83e10_2;
struct C_e83e10 {
    void f_e83e10(void* x1);
    void* m0;
    C_e83e10_1* m8;
};
struct C_e83e10_3 {
    void sub_0f37a70(void*);
};
struct C_e83e10_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e83e10_3 m18;
    char _19[0x7];
    void* m20;
    C_e83e10_1* m28;
};
struct C_e83e10_2 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_1c27cf8;
void C_e83e10::f_e83e10(void* x1) {
    C_e83e10_1* x0_2;
    C_e83e10_1* x0_6;
    C_e83e10_2 fr0;
    x0_2 = (C_e83e10_1*)::operator new(232);
    fr0.m0 = x1;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c27cf8;
    fr0.m8 = (void*)(__builtin_strlen((char*)x1));
    {
    auto c4_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->m18.sub_0f37a70(&fr0);
    c4.on = false;
    }
    x0_6 = x0_2->m28;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (x0_6) {
        goto Le83ef0;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Le83ea8:;
    ((Owner*)x0_2)->__release_shared();
Le83ebc:;
    return;
Le83ef0:;
    if ((unsigned long)x0_6->m8 != 0xfffffffffffffffful) {
        goto Le83ebc;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_6)->__release_weak();
    goto Le83ea8;
}
}

namespace at_e84ac0 {
struct C_e84ac0;
struct C_e84ac0_4;
struct C_e84ac0_1;
struct C_e84ac0_2;
struct C_e84ac0_3;
struct C_e84ac0 {
    void f_e84ac0(C_e84ac0_3* x1);
    void* m0;
    C_e84ac0_1* m8;
};
struct C_e84ac0_4 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void* m0;
};
struct C_e84ac0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_e84ac0_4 m18;
    void* m20;
    C_e84ac0_1* m28;
    char _30[0x60];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    char _d8[0x8];
    unsigned me0;
    unsigned char me4;
};
struct C_e84ac0_2 {
    C_e84ac0_3* m0;
    void* m8;
};
struct C_e84ac0_3 {
    char _0[0x20];
    void* m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c27c88;
extern char data_1c2c638;
void C_e84ac0::f_e84ac0(C_e84ac0_3* x1) {
    C_e84ac0_1* x0_2;
    C_e84ac0_1* x0_4;
    void* x8_3;
    C_e84ac0_2 fr0;
    x0_2 = (C_e84ac0_1*)::operator new(232);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c27c88;
    x8_3 = x1->m20;
    fr0.m0 = x1;
    fr0.m8 = x8_3;
    {
    auto c4_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->m18.sub_0e591d0(&fr0, 0xffffffff, 0, 1);
    c4.on = false;
    }
    x0_4 = x0_2->m28;
    x0_2->m90 = nullptr;
    x0_2->m98 = nullptr;
    x0_2->m18.m0 = &data_1c2c638;
    x0_2->ma0 = nullptr;
    x0_2->ma8 = nullptr;
    x0_2->mb8 = nullptr;
    x0_2->mc8 = nullptr;
    *(void**)((char*)x0_2 + 215) = nullptr;
    x0_2->md0 = nullptr;
    x0_2->me0 = 0;
    x0_2->mc0 = nullptr;
    x0_2->me4 = 0;
    x0_2->mb0 = nullptr;
    m0 = &x0_2->m18;
    m8 = x0_2;
    if (x0_4) {
        goto Le84bd0;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
Le84b88:;
    ((Owner*)x0_2)->__release_shared();
Le84b9c:;
    return;
Le84bd0:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto Le84b9c;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto Le84b88;
}
}

namespace at_e858b0 {
struct C_e858b0 {
    void f_e858b0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    Owner* m20;
};
extern char data_1c27eb8;
void C_e858b0::f_e858b0() {
    Owner* x20_1 = m20;
    m0 = &data_1c27eb8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_e85930 {
struct C_e85930;
struct C_e85930_1;
struct C_e85930 {
    void f_e85930();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_e85930_1* m20;
};
struct C_e85930_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_1c27eb8;
void C_e85930::f_e85930() {
    C_e85930_1* x20_1;
    x20_1 = m20;
    m0 = &data_1c27eb8;
    if (x20_1 && !__atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n3;
    }
Le85954:;
    if (m10 == 0) {
        goto Le85964;
    }
Le8595c:;
    m8->unlock();
Le85964:;
    ::operator delete(this);
    return;
n3:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (m10 != 0) {
        goto Le8595c;
    }
    goto Le85964;
}
}

namespace at_e859b0 {
struct C_e859b0;
struct C_e859b0_1;
struct C_e859b0_2;
struct C_e859b0 {
    void f_e859b0();
    char _0[0x6f8];
    C_e859b0_1* m6f8;
    char _700[0x10];
    C_e859b0_2* m710;
};
struct C_e859b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_e859b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_e859b0::f_e859b0() {
    m6f8->v4(0);
    m710->v4(1);
    m710->v24(1.0f);
}
}

namespace at_e86150 {
struct C_e86150;
struct C_e86150_1;
struct C_e86150_2;
struct C_e86150 {
    void f_e86150();
    char _0[0x6f8];
    C_e86150_1* m6f8;
    char _700[0x10];
    C_e86150_2* m710;
};
struct C_e86150_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_e86150_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_e86150::f_e86150() {
    m710->v4(0);
    m6f8->v4(1);
    m6f8->v24(1.0f);
}
}

namespace at_e881f0 {
struct C_e881f0;
struct C_e881f0_1;
struct C_e881f0_2;
struct C_e881f0_3;
struct C_e881f0_4;
struct C_e881f0_5;
struct C_e881f0_6;
struct C_e881f0 {
    unsigned f_e881f0();
    char _0[0x2cee];
    unsigned char m2cee;
};
struct C_e881f0_1 {
    virtual void v0();
    virtual void v1();
    virtual C_e881f0_2* v2();
};
struct C_e881f0_2 {
    unsigned char m0;
};
struct C_e881f0_3 {
    char _0[0x518];
    C_e881f0_6* m518;
    C_e881f0_4* m520;
};
struct C_e881f0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_e881f0_5 {
    char _0[0x10];
    C_e881f0_1* m10;
    char _18[0x21c];
    unsigned char m234;
};
struct C_e881f0_6 {
    C_e881f0_5* m0;
    Owner* m8;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_e881f0::f_e881f0() {
    C_e881f0_1* x0_2;
    C_e881f0_2* x0_3;
    C_e881f0_3* x19_1;
    Owner* x19_2;
    unsigned x20_2;
    C_e881f0_4* x21_2;
    C_e881f0_5* x22_1;
    C_e881f0_6* x8_1;
    x19_1 = (C_e881f0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_1 = x19_1->m518;
    x21_2 = x19_1->m520;
    if (!x21_2) {
        goto Le88230;
    }
n2:;
    ((Owner*)x21_2)->__add_shared();
Le88230:;
    x22_1 = x8_1->m0;
    x19_2 = x8_1->m8;
    if (!x19_2) {
        goto Le8824c;
    }
n3:;
    x19_2->__add_shared();
Le8824c:;
    if (x21_2 && !__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Le882d8;
    }
Le88268:;
    if (!x22_1) {
        goto Le88278;
    }
Le8826c:;
    if (m2cee == 0 && x22_1->m234 == 0) {
        goto n10;
    }
Le88278:;
    x20_2 = 0;
    if (!x19_2) {
        goto Le88298;
    }
Le88280:;
    x19_2->__release_shared();
Le88298:;
    return x20_2;
n10:;
    x0_2 = x22_1->m10;
    if (!x0_2) {
        goto Le88278;
    }
n11:;
    {
    auto c11_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_3 = x0_2->v2();
    c11.on = false;
    }
    x20_2 = x0_3->m0 >> 3 & 1;
    if (x19_2) {
        goto Le88280;
    }
    goto Le88298;
Le882d8:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    if (x22_1) {
        goto Le8826c;
    }
    goto Le88278;
}
}

namespace at_e88750 {
struct C_e88750;
struct C_e88750_1;
struct C_e88750 {
    void f_e88750();
    char _0[0x8];
    C_e88750_1* m8;
    char _10[0x8];
};
struct C_e88750_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_e88750::f_e88750() {
    C_e88750* x21_1 = this + 64;
    do {
        C_e88750_1* x20_1 = x21_1[-1].m8;
        x21_1 = x21_1 - 1;
        if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            if (x21_1 == this) {
                break;
            }
            continue;
        }
        x20_1->v2();
        ((Owner*)x20_1)->__release_weak();
        if (x21_1 == this) {
            break;
        }
    } while (1);
}
}

namespace at_e889a0 {
struct C_e889a0_2;
struct C_e889a0;
struct C_e889a0_1;
struct C_e889a0_3;
struct C_e889a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e889a0_3* v9(void*, unsigned);
    void sub_0f39440(void*);
};
struct C_e889a0 {
    void f_e889a0(void* x1, unsigned p2);
    char _0[0x2b78];
    C_e889a0_2 m2b78;
};
struct C_e889a0_1 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e889a0_3 {
    char _0[0x18];
    C_e889a0_1* m18;
};
void C_e889a0::f_e889a0(void* x1, unsigned p2) {
    unsigned long x2 = p2;
    C_e889a0_1* x8_4 = itself(m2b78).v9(x1, (unsigned)x2)->m18;
    x8_4->m58 = (unsigned)(x8_4->m58 & 0xfffffffffffffffeul | (unsigned)x2 >> 0 & 1);
    m2b78.sub_0f39440(x1);
}
}

namespace at_e88a00 {
struct C_e88a00;
struct C_e88a00_1;
struct C_e88a00 {
    void sub_0e591d0(void*, unsigned, unsigned, unsigned);
    void f_e88a00();
    void* m0;
    char _8[0x78];
    void* m80;
    unsigned m88;
    unsigned short m8c;
    unsigned char m8e;
    char _8f[0x21];
    void* mb0;
    char _b8[0x8];
    void* mc0;
    char _c8[0x120];
    void* m1e8;
    unsigned char m1f0;
    char _1f1[0x7];
    void* m1f8;
    void* m200;
    void* m208;
    void* m210;
    void* m218;
    void* m220;
    char _228[0x8];
    void* m230;
    void* m238;
    void* m240;
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    void* m270;
    void* m278;
    void* m280;
};
struct C_e88a00_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16ea6c6;
extern char data_1be2fe8;
extern char data_1c27f40;
extern char data_1c27fb8;
void C_e88a00::f_e88a00() {
    C_e88a00_1 fr0;
    m0 = &data_1c27f40;
    fr0.m0 = &data_16ea6c6;
    fr0.m8 = 15;
    sub_0e591d0(&fr0, 30, 1, 0);
    m8c = 65280;
    m1f8 = nullptr;
    m200 = nullptr;
    m8e = 255;
    m80 = &data_1c27fb8;
    m0 = &data_1c27f40;
    m88 = 0;
    mb0 = nullptr;
    mc0 = nullptr;
    m1e8 = &data_1be2fe8;
    m1f0 = 0;
    m220 = nullptr;
    m218 = nullptr;
    m210 = nullptr;
    m208 = nullptr;
    m280 = nullptr;
    m278 = nullptr;
    m270 = nullptr;
    m268 = nullptr;
    m260 = nullptr;
    m258 = nullptr;
    m250 = nullptr;
    m248 = nullptr;
    m240 = nullptr;
    m238 = nullptr;
    m230 = nullptr;
}
}

namespace at_e898e0 {
struct C_e898e0;
struct C_e898e0_1;
struct C_e898e0_2;
struct C_e898e0_3;
struct C_e898e0_4;
struct C_e898e0_5;
struct C_e898e0_6;
struct C_e898e0 {
    void f_e898e0();
    char _0[0x240];
    C_e898e0_2* m240;
};
struct C_e898e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_e898e0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_e898e0_3 {
    void sub_0e6fd70(void*, void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_e898e0_4 {
    void* m0;
    unsigned long m8;
};
struct C_e898e0_5 {
    void* m0;
    unsigned long m8;
};
struct C_e898e0_6 {
    void* m0;
    C_e898e0* m8;
    char _10[0x10];
    C_e898e0_1* m20;
    char _28[0x8];
};
extern char data_16b6fec;
extern char data_16c4de5;
extern char data_16dc803;
extern char data_1c28078;
void C_e898e0::f_e898e0() {
    C_e898e0_1* x0_2p;
    C_e898e0_2* x8_1;
    C_e898e0_3 fr50;
    C_e898e0_4 fr40;
    C_e898e0_5 fr30;
    C_e898e0_6 fr0;
    x8_1 = m240;
    x8_1->m58 = x8_1->m58 & 254;
    fr50.m0 = &data_16c4de5;
    fr50.m8 = 19;
    fr40.m0 = &data_16b6fec;
    fr40.m8 = 16;
    fr30.m0 = &data_16dc803;
    fr30.m8 = 15;
    fr0.m0 = &data_1c28078;
    fr0.m20 = (C_e898e0_1*)&fr0;
    fr0.m8 = this;
    {
    auto c6_ = [&]() INLINE {
        C_e898e0_1* x0_4pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4pe) {
            x0_4pe->v4();
        } else {
            if (x0_4pe) {
                x0_4pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr50.sub_0e6fd70(&fr40, &fr30, &fr0);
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
}
}

namespace at_e899e0 {
struct C_e899e0_0;
struct C_e899e0_1;
struct C_e899e0_0 {
    void sub_0e58840();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    unsigned short m50;
    unsigned char m52;
};
struct C_e899e0_1 {
    C_e899e0_0* m0;
};
extern C_e899e0_1 data_1cc2c48;
void f_e899e0() {
    C_e899e0_0* x0_1 = data_1cc2c48.m0;
    if (!x0_1) {
        x0_1 = (C_e899e0_0*)::operator new(88);
        x0_1->m52 = 0;
        x0_1->m50 = 0;
        data_1cc2c48.m0 = x0_1;
        x0_1->m40 = nullptr;
        x0_1->m48 = nullptr;
        x0_1->m30 = nullptr;
        x0_1->m38 = nullptr;
        x0_1->m20 = nullptr;
        x0_1->m28 = nullptr;
        x0_1->m10 = nullptr;
        x0_1->m18 = nullptr;
        x0_1->m0 = nullptr;
        x0_1->m8 = nullptr;
    }
    x0_1->sub_0e58840();
}
}

namespace at_e89a30 {
struct C_e89a30_2;
struct C_e89a30;
struct C_e89a30_1;
struct C_e89a30_2 {
    void* sub_082d9d0(unsigned);
};
struct C_e89a30 {
    void* f_e89a30();
    char _0[0x80];
    C_e89a30_2 m80;
};
struct C_e89a30_1 {
    char _0[0x50];
    unsigned char m50;
};
extern Single<88>* data_1cc2c48;
void* C_e89a30::f_e89a30() {
    C_e89a30_1* x0_1 = (C_e89a30_1*)fresh<88,83>(data_1cc2c48);
    if (x0_1->m50 == 15) {
        return m80.sub_082d9d0(4);
    }
    return x0_1;
}
}

namespace at_e8a910 {
struct C_e8a910;
struct C_e8a910_3;
struct C_e8a910_1;
struct C_e8a910_2;
struct C_e8a910 {
    void f_e8a910(C_e8a910_2* x1);
    char _0[0x8];
    C_e8a910_1* m8;
};
struct C_e8a910_3 {
    void sub_082d9d0(unsigned);
};
struct C_e8a910_1 {
    char _0[0x80];
    C_e8a910_3 m80;
};
struct C_e8a910_2 {
    unsigned m0;
};
void C_e8a910::f_e8a910(C_e8a910_2* x1) {
    unsigned x9_1 = x1->m0;
    C_e8a910_1* x8_1 = m8;
    if (x9_1 != 1) {
        if (x9_1 == 0) {
            x8_1->m80.sub_082d9d0(5);
            return;
        }
        return;
    }
    x8_1->m80.sub_082d9d0(2);
}
}

namespace at_e8a9f0 {
struct C_e8a9f0_1;
struct C_e8a9f0;
struct C_e8a9f0_1 {
    void sub_082d9d0(unsigned);
};
struct C_e8a9f0 {
    void f_e8a9f0(unsigned p1);
    char _0[0x80];
    C_e8a9f0_1 m80;
};
void C_e8a9f0::f_e8a9f0(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 1) {
        if ((unsigned)x1 == 0) {
            m80.sub_082d9d0(3);
            return;
        }
        return;
    }
    m80.sub_082d9d0(5);
}
}

namespace at_e8ab70 {
struct C_e8ab70_1;
struct C_e8ab70;
struct C_e8ab70_1 {
    void sub_0e8ade0();
};
struct C_e8ab70 {
    void sub_0e59540();
    void f_e8ab70();
    void* m0;
    char _8[0x70];
    C_e8ab70_1 m78;
};
extern char data_1c280c0;
void C_e8ab70::f_e8ab70() {
    m0 = &data_1c280c0;
    m78.sub_0e8ade0();
    sub_0e59540();
}
}

namespace at_e8aba0 {
struct C_e8aba0_1;
struct C_e8aba0;
struct C_e8aba0_1 {
    void sub_0e8ade0();
};
struct C_e8aba0 {
    void sub_0e59540();
    void f_e8aba0();
    void* m0;
    char _8[0x70];
    C_e8aba0_1 m78;
};
extern char data_1c280c0;
void C_e8aba0::f_e8aba0() {
    m0 = &data_1c280c0;
    m78.sub_0e8ade0();
    sub_0e59540();
    ::operator delete(this);
}
}

namespace at_e8abe0 {
struct C_e8abe0_3;
struct C_e8abe0;
struct C_e8abe0_1;
struct C_e8abe0_2;
struct C_e8abe0_4;
struct C_e8abe0_5;
struct C_e8abe0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_e8abe0_4* v9();
};
struct C_e8abe0 {
    void f_e8abe0();
    char _0[0x78];
    C_e8abe0_3 m78;
    char _80[0xd0];
    double m150;
};
struct C_e8abe0_1 {
    void* m0;
    unsigned long m8;
};
struct C_e8abe0_2 {
    void sub_0f34470(void*, void*);
};
struct C_e8abe0_4 {
    char _0[0x18];
    C_e8abe0_5* m18;
};
struct C_e8abe0_5 {
    char _0[0x30];
    float m30;
    float m34;
};
extern char data_16dc813;
void C_e8abe0::f_e8abe0() {
    C_e8abe0_1 fr10;
    C_e8abe0_2* ad0 = (C_e8abe0_2*)&m78;
    fr10.m0 = &data_16dc813;
    fr10.m8 = 14;
    ad0->sub_0f34470(this, &fr10);
    V4 q0_1 = vOne(itself(m78).v9()->m18->m30);
    m150 = vGetD(vSet(q0_1, 1, (*(C_e8abe0_4* (***)(void*, float))&m78)[9]((void*)&m78, vGet(q0_1, 0))->m18->m34));
}
}

namespace at_e8b040 {
struct C_e8b040;
struct C_e8b040_1;
struct C_e8b040 {
    void f_e8b040();
    char _0[0x78];
    void* m78;
    Owner* m80;
    void* m88;
};
struct C_e8b040_1 {
    void sub_0e7ff40(void*, void*, unsigned);
    void* m0;
    Owner* m8;
    void* m10;
};
extern char data_16ea6d6;
void C_e8b040::f_e8b040() {
    C_e8b040_1 fr8;
    fr8.sub_0e7ff40(this, &data_16ea6d6, 8);
    void* x8_1 = fr8.m0;
    Owner* x9_1 = fr8.m8;
    fr8.m0 = nullptr;
    fr8.m8 = nullptr;
    Owner* x20_1 = m80;
    m78 = x8_1;
    m80 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m88 = fr8.m10;
    Owner* x19_2 = fr8.m8;
    fr8.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_e8b5d0 {
struct C_e8b5d0;
struct C_e8b5d0_1;
struct C_e8b5d0 {
    void f_e8b5d0(float s0, float s1, float s2);
    char _0[0x78];
    void* m78;
    Owner* m80;
    void* m88;
    char _90[0x34];
    float mc4;
    float mc8;
    float mcc;
};
struct C_e8b5d0_1 {
    void sub_0f8c820(float, float, float);
    void* m0;
    Owner* m8;
    void* m10;
};
void C_e8b5d0::f_e8b5d0(float s0, float s1, float s2) {
    Owner* x19_1;
    void* x8_1;
    C_e8b5d0_1 fr8;
    x8_1 = m88;
    mc4 = s0;
    mc8 = s1;
    mcc = s2;
    if (x8_1) {
        x19_1 = m80;
        fr8.m0 = m78;
        fr8.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
            s0 = mc4;
            s1 = mc8;
            s2 = mcc;
            x8_1 = m88;
        }
        fr8.m10 = x8_1;
        {
        auto c5_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c5_)> c5{c5_, true};
        fr8.sub_0f8c820(s0, s1, s2);
        c5.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

}
// family 0x0e80610 _ZN3per9at_e806108C_e806108f_e80610Ev
// family 0x0e80670 _ZN3per9at_e806708C_e806708f_e80670Ev
// family 0x0e806d0 _ZN3per9at_e806d08C_e806d08f_e806d0EPNS0_10C_e806d0_2E
// family 0x0e807a0 _ZN3per9at_e807a08C_e807a08f_e807a0EPNS0_10C_e807a0_3E
// family 0x0e82970 _ZN3per9at_e829708C_e829708f_e82970EPv
// family 0x0e838b0 _ZN3per9at_e838b08C_e838b08f_e838b0EPvm
// family 0x0e83e10 _ZN3per9at_e83e108C_e83e108f_e83e10EPv
// family 0x0e84ac0 _ZN3per9at_e84ac08C_e84ac08f_e84ac0EPNS0_10C_e84ac0_3E
// family 0x0e858b0 _ZN3per9at_e858b08C_e858b08f_e858b0Ev
// family 0x0e85930 _ZN3per9at_e859308C_e859308f_e85930Ev
// family 0x0e859b0 _ZN3per9at_e859b08C_e859b08f_e859b0Ev
// family 0x0e86150 _ZN3per9at_e861508C_e861508f_e86150Ev
// family 0x0e881f0 _ZN3per9at_e881f08C_e881f08f_e881f0Ev
// family 0x0e88750 _ZN3per9at_e887508C_e887508f_e88750Ev
// family 0x0e889a0 _ZN3per9at_e889a08C_e889a08f_e889a0EPvj
// family 0x0e88a00 _ZN3per9at_e88a008C_e88a008f_e88a00Ev
// family 0x0e898e0 _ZN3per9at_e898e08C_e898e08f_e898e0Ev
// family 0x0e899e0 _ZN3per9at_e899e08f_e899e0Ev
// family 0x0e89a30 _ZN3per9at_e89a308C_e89a308f_e89a30Ev
// family 0x0e8a910 _ZN3per9at_e8a9108C_e8a9108f_e8a910EPNS0_10C_e8a910_2E
// family 0x0e8a9f0 _ZN3per9at_e8a9f08C_e8a9f08f_e8a9f0Ej
// family 0x0e8ab70 _ZN3per9at_e8ab708C_e8ab708f_e8ab70Ev
// family 0x0e8aba0 _ZN3per9at_e8aba08C_e8aba08f_e8aba0Ev
// family 0x0e8abe0 _ZN3per9at_e8abe08C_e8abe08f_e8abe0Ev
// family 0x0e8b040 _ZN3per9at_e8b0408C_e8b0408f_e8b040Ev
// family 0x0e8b5d0 _ZN3per9at_e8b5d08C_e8b5d08f_e8b5d0Efff
