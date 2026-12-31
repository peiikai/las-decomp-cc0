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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_7f1930 {
struct C_7f1930_0 {
    char _0[0x18f8];
    unsigned m18f8;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
unsigned f_7f1930() {
    return (unsigned long)(((C_7f1930_0*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m18f8 != 0xffffffff);
}
}

namespace at_7f20c0 {
struct C_7f20c0;
struct C_7f20c0_1;
struct C_7f20c0 {
    void f_7f20c0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7f20c0_1* m20;
};
struct C_7f20c0_1 {
    void sub_07f2060();
};
extern char data_1bbceb8;
void C_7f20c0::f_7f20c0() {
    m0 = &data_1bbceb8;
    m20->sub_07f2060();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_7f2110 {
struct C_7f2110;
struct C_7f2110_1;
struct C_7f2110 {
    void f_7f2110();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7f2110_1* m20;
};
struct C_7f2110_1 {
    void sub_07f2060();
};
extern char data_1bbceb8;
void C_7f2110::f_7f2110() {
    m0 = &data_1bbceb8;
    m20->sub_07f2060();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_7f2b00 {
struct C_7f2b00_0;
struct C_7f2b00_1;
struct C_7f2b00_2;
struct C_7f2b00_3;
struct C_7f2b00_4;
struct C_7f2b00_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7f2b00_1 {
    char _0[0x476c];
    float m476c;
    char _4770[0x8];
    float m4778;
};
struct C_7f2b00_2 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7f2b00_1* m18;
    C_7f2b00_0* m20;
};
struct C_7f2b00_3 {
    void sub_0ecc6e0();
};
struct C_7f2b00_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbbf40;
extern C_7f2b00_3 data_1c971c0;
extern C_7f2b00_4 data_1cab1d8;
void f_7f2b00() {
    C_7f2b00_0* x19_1;
    C_7f2b00_0* x19_2;
    C_7f2b00_1* x8_4;
    C_7f2b00_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L7f2b20:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    x8_4 = fr8.m18;
    x19_1 = fr8.m20;
    if (!x19_1) {
        goto L7f2b94;
    }
n2:;
    ((Owner*)x19_1)->__add_shared();
    x8_4->m4778 = (float)bits<int>(x8_4->m476c);
    ((Owner*)x19_1)->__release_shared();
    goto L7f2ba8;
L7f2b94:;
    x8_4->m4778 = (float)bits<int>(x8_4->m476c);
L7f2ba8:;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7f2bf4;
    }
L7f2bd4:;
    if (fr8.m10 == 0) {
        goto L7f2be4;
    }
L7f2bdc:;
    fr8.m8->unlock();
L7f2be4:;
    return;
L7f2bf4:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L7f2bdc;
    }
    goto L7f2be4;
n8:;
    {
    auto c4_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    data_1c971c0.sub_0ecc6e0();
    c4.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L7f2b20;
}
}

namespace at_7f3050 {
struct C_7f3050;
struct C_7f3050_1;
struct C_7f3050_2;
struct C_7f3050_3;
struct C_7f3050_4;
struct C_7f3050_5;
struct C_7f3050_6;
struct C_7f3050_7;
struct C_7f3050 {
    void f_7f3050(C_7f3050_5* x1);
    void* m0;
    void* m8;
};
struct C_7f3050_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7f3050_2 {
    char _0[0x61c4];
    unsigned char m61c4;
};
struct C_7f3050_3 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_7f3050_4 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7f3050_2* m18;
    C_7f3050_1* m20;
};
struct C_7f3050_5 {
    void* m0;
};
struct C_7f3050_6 {
    void sub_0ecc6e0();
};
struct C_7f3050_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e1a62;
extern char data_1b50000;
extern char data_1bbbf40;
extern C_7f3050_6 data_1c971c0;
extern C_7f3050_7 data_1cab1d8;
void C_7f3050::f_7f3050(C_7f3050_5* x1) {
    unsigned x0_2;
    C_7f3050_1* x19_2;
    C_7f3050_1* x21_1;
    C_7f3050_2* x8_6;
    C_7f3050_3 frh;
    C_7f3050_4 fr8;
    frh.m0 = x1->m0;
    fr8.m0 = &data_16e1a62;
    fr8.m8 = (std::__1::recursive_mutex*)6;
    {
    auto c9_ = [&]() INLINE {
    };
    Guard<decltype(c9_)> c9{c9_, true};
    x0_2 = frh.sub_109f7b0(&fr8);
    c9.on = false;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L7f30a0:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    x8_6 = fr8.m18;
    x21_1 = fr8.m20;
    if (!x21_1) {
        goto L7f310c;
    }
n2:;
    ((Owner*)x21_1)->__add_shared();
    x8_6->m61c4 = x0_2 & 1;
    ((Owner*)x21_1)->__release_shared();
    goto L7f3118;
L7f310c:;
    x8_6->m61c4 = x0_2 & 1;
L7f3118:;
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7f316c;
    }
L7f3148:;
    if (fr8.m10 == 0) {
        goto L7f3158;
    }
L7f3150:;
    fr8.m8->unlock();
L7f3158:;
    return;
L7f316c:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L7f3150;
    }
    goto L7f3158;
n8:;
    {
    auto c10_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    data_1c971c0.sub_0ecc6e0();
    c10.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L7f30a0;
}
}

namespace at_7f3200 {
struct C_7f3200;
struct C_7f3200_1;
struct C_7f3200_6;
struct C_7f3200_2;
struct C_7f3200_3;
struct C_7f3200_4;
struct C_7f3200_5;
struct C_7f3200 {
    void f_7f3200();
    void* m0;
    void* m8;
};
struct C_7f3200_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7f3200_6 {
    void sub_07f3380(unsigned);
};
struct C_7f3200_2 {
    char _0[0x80];
    C_7f3200_6 m80;
};
struct C_7f3200_3 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7f3200_2* m18;
    C_7f3200_1* m20;
};
struct C_7f3200_4 {
    void sub_0ecc6e0();
};
struct C_7f3200_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbbf40;
extern C_7f3200_4 data_1c971c0;
extern C_7f3200_5 data_1cab1d8;
void C_7f3200::f_7f3200() {
    C_7f3200_1* x19_2;
    C_7f3200_1* x20_1;
    C_7f3200_2* x8_4;
    C_7f3200_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L7f3228:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    x8_4 = fr8.m18;
    x20_1 = fr8.m20;
    if (!x20_1) {
        goto L7f3294;
    }
n2:;
    ((Owner*)x20_1)->__add_shared();
    x8_4->m80.sub_07f3380(4);
    ((Owner*)x20_1)->__release_shared();
    goto L7f32a0;
L7f3294:;
    x8_4->m80.sub_07f3380(4);
L7f32a0:;
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7f32f4;
    }
L7f32d0:;
    if (fr8.m10 == 0) {
        goto L7f32e0;
    }
L7f32d8:;
    fr8.m8->unlock();
L7f32e0:;
    return;
L7f32f4:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L7f32d8;
    }
    goto L7f32e0;
n8:;
    {
    auto c4_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    data_1c971c0.sub_0ecc6e0();
    c4.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L7f3228;
}
}

namespace at_7f3500 {
struct C_7f3500;
struct C_7f3500_1;
struct C_7f3500_6;
struct C_7f3500_2;
struct C_7f3500_3;
struct C_7f3500_4;
struct C_7f3500_5;
struct C_7f3500 {
    void f_7f3500();
    void* m0;
    void* m8;
};
struct C_7f3500_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7f3500_6 {
    void sub_07f3380(unsigned);
};
struct C_7f3500_2 {
    char _0[0x80];
    C_7f3500_6 m80;
};
struct C_7f3500_3 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7f3500_2* m18;
    C_7f3500_1* m20;
};
struct C_7f3500_4 {
    void sub_0ecc6e0();
};
struct C_7f3500_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbbf40;
extern C_7f3500_4 data_1c971c0;
extern C_7f3500_5 data_1cab1d8;
void C_7f3500::f_7f3500() {
    C_7f3500_1* x19_2;
    C_7f3500_1* x20_1;
    C_7f3500_2* x8_4;
    C_7f3500_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L7f3528:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    x8_4 = fr8.m18;
    x20_1 = fr8.m20;
    if (!x20_1) {
        goto L7f3594;
    }
n2:;
    ((Owner*)x20_1)->__add_shared();
    x8_4->m80.sub_07f3380(5);
    ((Owner*)x20_1)->__release_shared();
    goto L7f35a0;
L7f3594:;
    x8_4->m80.sub_07f3380(5);
L7f35a0:;
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7f35f4;
    }
L7f35d0:;
    if (fr8.m10 == 0) {
        goto L7f35e0;
    }
L7f35d8:;
    fr8.m8->unlock();
L7f35e0:;
    return;
L7f35f4:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L7f35d8;
    }
    goto L7f35e0;
n8:;
    {
    auto c4_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    data_1c971c0.sub_0ecc6e0();
    c4.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L7f3528;
}
}

namespace at_7f3a80 {
struct C_7f3a80;
struct C_7f3a80_1;
struct C_7f3a80_2;
struct C_7f3a80_3;
struct C_7f3a80_4;
struct C_7f3a80_5;
struct C_7f3a80_6;
struct C_7f3a80_7;
struct C_7f3a80 {
    void f_7f3a80(C_7f3a80_5* x1);
    void* m0;
    void* m8;
};
struct C_7f3a80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7f3a80_2 {
    char _0[0x64c9];
    unsigned char m64c9;
};
struct C_7f3a80_3 {
    unsigned sub_109f7b0(void*);
    void* m0;
};
struct C_7f3a80_4 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7f3a80_2* m18;
    C_7f3a80_1* m20;
};
struct C_7f3a80_5 {
    void* m0;
};
struct C_7f3a80_6 {
    void sub_0ecc6e0();
};
struct C_7f3a80_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e1a62;
extern char data_1b50000;
extern char data_1bbbf40;
extern C_7f3a80_6 data_1c971c0;
extern C_7f3a80_7 data_1cab1d8;
void C_7f3a80::f_7f3a80(C_7f3a80_5* x1) {
    unsigned x0_2;
    C_7f3a80_1* x19_2;
    C_7f3a80_1* x21_1;
    C_7f3a80_2* x8_6;
    C_7f3a80_3 frh;
    C_7f3a80_4 fr8;
    frh.m0 = x1->m0;
    fr8.m0 = &data_16e1a62;
    fr8.m8 = (std::__1::recursive_mutex*)6;
    {
    auto c9_ = [&]() INLINE {
    };
    Guard<decltype(c9_)> c9{c9_, true};
    x0_2 = frh.sub_109f7b0(&fr8);
    c9.on = false;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n8;
    }
L7f3ad0:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    x8_6 = fr8.m18;
    x21_1 = fr8.m20;
    if (!x21_1) {
        goto L7f3b3c;
    }
n2:;
    ((Owner*)x21_1)->__add_shared();
    x8_6->m64c9 = x0_2 & 1;
    ((Owner*)x21_1)->__release_shared();
    goto L7f3b48;
L7f3b3c:;
    x8_6->m64c9 = x0_2 & 1;
L7f3b48:;
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7f3b9c;
    }
L7f3b78:;
    if (fr8.m10 == 0) {
        goto L7f3b88;
    }
L7f3b80:;
    fr8.m8->unlock();
L7f3b88:;
    return;
L7f3b9c:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L7f3b80;
    }
    goto L7f3b88;
n8:;
    {
    auto c10_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    data_1c971c0.sub_0ecc6e0();
    c10.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L7f3ad0;
}
}

namespace at_7f3c30 {
struct C_7f3c30;
struct C_7f3c30_1;
struct C_7f3c30_2;
struct C_7f3c30_3;
struct C_7f3c30 {
    void sub_07f3c90(float);
    void f_7f3c30(C_7f3c30_3* x1);
};
struct C_7f3c30_1 {
    float sub_109fba0(void*);
    void* m0;
};
struct C_7f3c30_2 {
    void* m0;
    unsigned long m8;
};
struct C_7f3c30_3 {
    void* m0;
};
extern char data_16d8b1c;
void C_7f3c30::f_7f3c30(C_7f3c30_3* x1) {
    float s0_1;
    C_7f3c30_1 frh;
    C_7f3c30_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16d8b1c;
    fr0.m8 = 4;
    cw.on = true;
    s0_1 = frh.sub_109fba0(&fr0);
    cw.on = false;
    sub_07f3c90(s0_1);
}
}

namespace at_7f3f30 {
struct C_7f3f30;
struct C_7f3f30_3;
struct C_7f3f30_4;
struct C_7f3f30_1;
struct C_7f3f30_2;
struct C_7f3f30 {
    void f_7f3f30();
    C_7f3f30_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_7f3f30_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_7f3f30_3 {
};
struct C_7f3f30_4 {
};
struct C_7f3f30_1 {
    char _0[0x70];
    C_7f3f30_3 m70;
    char _71[0x47];
    C_7f3f30_4 mb8;
};
struct C_7f3f30_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_7f3f30_1 data_1bbcfe0;
void C_7f3f30::f_7f3f30() {
    m68 = &data_1bbcfe0.m70;
    m70 = &data_1bbcfe0.mb8;
    m0 = &data_1bbcfe0;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_7f3f90 {
struct C_7f3f90;
struct C_7f3f90_3;
struct C_7f3f90_4;
struct C_7f3f90_1;
struct C_7f3f90_2;
struct C_7f3f90 {
    void f_7f3f90();
    C_7f3f90_1* m0;
    void* m8;
    char _10[0x18];
    C_7f3f90_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_7f3f90_3 {
};
struct C_7f3f90_4 {
};
struct C_7f3f90_1 {
    char _0[0x70];
    C_7f3f90_3 m70;
    char _71[0x47];
    C_7f3f90_4 mb8;
};
struct C_7f3f90_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern C_7f3f90_1 data_1bbcfe0;
void C_7f3f90::f_7f3f90() {
    m68 = &data_1bbcfe0.m70;
    m70 = &data_1bbcfe0.mb8;
    m0 = &data_1bbcfe0;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_7f4010 {
struct C_7f4010;
struct C_7f4010_1;
struct C_7f4010_2;
struct C_7f4010 {
    void f_7f4010();
    char _0[0x8];
    C_7f4010_1* m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    float m60;
};
struct C_7f4010_1 {
    char _0[0x30];
    void* m30;
};
struct C_7f4010_2 {
    float m0;
};
extern C_7f4010_2 data_1cc6e88;
void C_7f4010::f_7f4010() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) != 0) {
        float s0_1 = data_1cc6e88.m0;
        float s1_1 = m60;
        float s0_2 = s1_1 - s0_1;
        m60 = s0_2;
        if (!(s0_2 <= 0.0f)) {
            return;
        }
        C_7f4010_1* x8_4 = m8;
        m60 = 0;
        ((void (*)(unsigned long, float, float))x8_4->m30)((unsigned long)&m8, s0_2, s1_1);
        return;
    }
}
}

namespace at_7f4050 {
struct C_7f4050 {
    void f_7f4050();
    char _0[0x38];
    unsigned m38;
    char _3c[0x24];
    unsigned m60;
    unsigned char m64;
};
void C_7f4050::f_7f4050() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || m64 != 0) {
        return;
    }
    m64 = 1;
    m60 = 0;
}
}

namespace at_7f4090 {
struct C_7f4090_0;
struct C_7f4090_1;
struct C_7f4090_2;
struct C_7f4090_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_7f4090_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_7f4090_1 {
    void* m0;
};
struct C_7f4090_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbcfe0;
void f_7f4090(C_7f4090_1* x0) {
    C_7f4090_0* x19_1 = (C_7f4090_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m68 = ((char*)&data_1bbcfe0 + 112);
    x19_1->m70 = ((char*)&data_1bbcfe0 + 184);
    x19_1->m0 = &data_1bbcfe0;
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    x19_1->m8 = &data_1b59650;
    x19_1->m10 = &data_1b59698;
    x19_1->m18 = nullptr;
}
}

namespace at_7f4100 {
struct C_7f4100_0;
struct C_7f4100_1;
struct C_7f4100_2;
struct C_7f4100_0 {
    void* m0;
    void* m8;
    char _10[0x18];
    C_7f4100_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
    void* m70;
};
struct C_7f4100_1 {
    void* m0;
};
struct C_7f4100_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bbcfe0;
void f_7f4100(C_7f4100_1* x0) {
    C_7f4100_0* x19_1 = (C_7f4100_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    x19_1->m68 = ((char*)&data_1bbcfe0 + 112);
    x19_1->m70 = ((char*)&data_1bbcfe0 + 184);
    x19_1->m0 = &data_1bbcfe0;
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    ::operator delete(x19_1);
}
}

namespace at_7f4160 {
struct C_7f4160_0;
struct C_7f4160_1;
struct C_7f4160_0 {
    char _0[0x38];
    unsigned m38;
    char _3c[0x24];
    unsigned m60;
    unsigned char m64;
};
struct C_7f4160_1 {
    void* m0;
};
void f_7f4160(C_7f4160_1* x0) {
    C_7f4160_0* x8_3 = (C_7f4160_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (__atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) == 0 || x8_3->m64 != 0) {
        return;
    }
    x8_3->m64 = 1;
    x8_3->m60 = 0;
}
}

namespace at_7f41a0 {
struct C_7f41a0_0 {
    void* m0;
};
unsigned long f_7f41a0(C_7f41a0_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 100);
}
}

namespace at_7f41c0 {
struct C_7f41c0;
struct C_7f41c0_1;
struct C_7f41c0 {
    void f_7f41c0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_7f41c0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    void* m80;
    void* m88;
};
struct C_7f41c0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbcf68;
extern char data_1bbcfe0;
void C_7f41c0::f_7f41c0() {
    m0 = &data_1bbcf68;
    m80 = ((char*)&data_1bbcfe0 + 112);
    m88 = ((char*)&data_1bbcfe0 + 184);
    m18 = &data_1bbcfe0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_7f4240 {
struct C_7f4240;
struct C_7f4240_1;
struct C_7f4240 {
    void f_7f4240();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_7f4240_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    void* m80;
    void* m88;
};
struct C_7f4240_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbcf68;
extern char data_1bbcfe0;
void C_7f4240::f_7f4240() {
    m0 = &data_1bbcf68;
    m80 = ((char*)&data_1bbcfe0 + 112);
    m88 = ((char*)&data_1bbcfe0 + 184);
    m18 = &data_1bbcfe0;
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

namespace at_7f42c0 {
struct C_7f42c0;
struct C_7f42c0_3;
struct C_7f42c0_4;
struct C_7f42c0_1;
struct C_7f42c0_2;
struct C_7f42c0 {
    void f_7f42c0();
    char _0[0x18];
    C_7f42c0_1* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_7f42c0_2* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    void* m80;
    void* m88;
};
struct C_7f42c0_3 {
};
struct C_7f42c0_4 {
};
struct C_7f42c0_1 {
    char _0[0x70];
    C_7f42c0_3 m70;
    char _71[0x47];
    C_7f42c0_4 mb8;
};
struct C_7f42c0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_7f42c0_1 data_1bbcfe0;
void C_7f42c0::f_7f42c0() {
    m80 = &data_1bbcfe0.m70;
    m88 = &data_1bbcfe0.mb8;
    m18 = &data_1bbcfe0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
}
}

namespace at_7f4ce0 {
struct C_7f4ce0;
struct C_7f4ce0_2;
struct C_7f4ce0_1;
struct C_7f4ce0 {
    void f_7f4ce0();
    char _0[0x8];
    C_7f4ce0_1* m8;
};
struct C_7f4ce0_2 {
    void sub_00c1a80();
};
struct C_7f4ce0_1 {
    char _0[0x2c0];
    C_7f4ce0_2 m2c0;
};
void C_7f4ce0::f_7f4ce0() {
    m8->m2c0.sub_00c1a80();
}
}

namespace at_7f4f30 {
struct C_7f4f30;
struct C_7f4f30_1;
struct C_7f4f30 {
    unsigned long f_7f4f30();
    char _0[0x8];
    C_7f4f30_1* m8;
};
struct C_7f4f30_1 {
    char _0[0x2e0];
    void* m2e0;
    char _2e8[0x224];
    unsigned char m50c;
};
unsigned long C_7f4f30::f_7f4f30() {
    C_7f4f30_1* x8_1 = m8;
    if (x8_1->m2e0) {
        return (unsigned long)(x8_1->m50c != 0);
    }
    return 1;
}
}

namespace at_7fc090 {
struct C_7fc090;
struct C_7fc090_1;
struct C_7fc090 {
    void f_7fc090();
    char _0[0x8];
    C_7fc090_1* m8;
};
struct C_7fc090_1 {
    unsigned char m0;
};
void C_7fc090::f_7fc090() {
    m8->m0 = 1;
}
}

namespace at_7fc420 {
struct C_7fc420;
struct C_7fc420_1;
struct C_7fc420_2;
struct C_7fc420 {
    unsigned long f_7fc420();
    char _0[0x8];
    C_7fc420_1* m8;
    char _10[0x8];
    C_7fc420_2* m18;
};
struct C_7fc420_1 {
    char _0[0x507];
    unsigned char m507;
};
struct C_7fc420_2 {
    unsigned char m0;
};
unsigned long C_7fc420::f_7fc420() {
    if (m18->m0 != 0) {
        return 1;
    }
    return (unsigned long)(m8->m507 != 0);
}
}

namespace at_7fcc50 {
struct C_7fcc50_3;
struct C_7fcc50;
struct C_7fcc50_1;
struct C_7fcc50_2;
struct C_7fcc50_3 {
};
struct C_7fcc50 {
    void f_7fcc50();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_7fcc50_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x2f];
    C_7fcc50_3 m70;
    char _71[0x1f];
    C_7fcc50_1* m90;
    char _98[0x10];
    void* ma8;
    void* mb0;
};
struct C_7fcc50_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7fcc50_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbd400;
void C_7fcc50::f_7fcc50() {
    m0 = &data_1bbd400;
    ma8 = ((char*)&data_1bbd400 + 112);
    mb0 = ((char*)&data_1bbd400 + 184);
    void* x8_4 = &m70;
    C_7fcc50_1* x0_1p = m90;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_7fccf0 {
struct C_7fccf0_3;
struct C_7fccf0;
struct C_7fccf0_1;
struct C_7fccf0_2;
struct C_7fccf0_3 {
};
struct C_7fccf0 {
    void f_7fccf0();
    void* m0;
    void* m8;
    char _10[0x18];
    C_7fccf0_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x2f];
    C_7fccf0_3 m70;
    char _71[0x1f];
    C_7fccf0_1* m90;
    char _98[0x10];
    void* ma8;
    void* mb0;
};
struct C_7fccf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7fccf0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bbd400;
void C_7fccf0::f_7fccf0() {
    m0 = &data_1bbd400;
    ma8 = ((char*)&data_1bbd400 + 112);
    mb0 = ((char*)&data_1bbd400 + 184);
    void* x8_4 = &m70;
    C_7fccf0_1* x0_1p = m90;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_7fce60 {
struct C_7fce60 {
    void f_7fce60();
    char _0[0x38];
    unsigned m38;
    char _3c[0x2c];
    unsigned m68;
    unsigned m6c;
    char _70[0x30];
    unsigned char ma0;
};
void C_7fce60::f_7fce60() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || ma0 != 0) {
        return;
    }
    ma0 = 1;
    m6c = m68;
}
}

namespace at_7fcfd0 {
struct C_7fcfd0_0;
struct C_7fcfd0_1;
struct C_7fcfd0_0 {
    char _0[0x38];
    unsigned m38;
    char _3c[0x2c];
    unsigned m68;
    unsigned m6c;
    char _70[0x30];
    unsigned char ma0;
};
struct C_7fcfd0_1 {
    void* m0;
};
void f_7fcfd0(C_7fcfd0_1* x0) {
    C_7fcfd0_0* x8_3 = (C_7fcfd0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (__atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) == 0 || x8_3->ma0 != 0) {
        return;
    }
    x8_3->ma0 = 1;
    x8_3->m6c = x8_3->m68;
}
}

namespace at_7fd010 {
struct C_7fd010_0 {
    void* m0;
};
unsigned long f_7fd010(C_7fd010_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 160);
}
}

namespace at_7fd170 {
struct C_7fd170_2;
struct C_7fd170;
struct C_7fd170_1;
struct C_7fd170_2 {
    void sub_07fd180(float);
};
struct C_7fd170 {
    void f_7fd170(C_7fd170_1* x1);
    char _0[0x8];
    C_7fd170_2 m8;
};
struct C_7fd170_1 {
    float m0;
};
void C_7fd170::f_7fd170(C_7fd170_1* x1) {
    m8.sub_07fd180(x1->m0);
}
}

namespace at_7fd300 {
struct C_7fd300_3;
struct C_7fd300;
struct C_7fd300_1;
struct C_7fd300_2;
struct C_7fd300_3 {
};
struct C_7fd300 {
    void f_7fd300();
    void* m0;
    char _8[0x18];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_7fd300_2* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x2f];
    C_7fd300_3 m90;
    char _91[0x1f];
    C_7fd300_1* mb0;
    char _b8[0x10];
    void* mc8;
    void* md0;
};
struct C_7fd300_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7fd300_2 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbd340;
extern char data_1bbd400;
void C_7fd300::f_7fd300() {
    m0 = &data_1bbd340;
    m20 = &data_1bbd400;
    mc8 = ((char*)&data_1bbd400 + 112);
    md0 = ((char*)&data_1bbd400 + 184);
    void* x8_4 = &m90;
    C_7fd300_1* x0_1p = mb0;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_7fd3b0 {
struct C_7fd3b0_3;
struct C_7fd3b0;
struct C_7fd3b0_1;
struct C_7fd3b0_2;
struct C_7fd3b0_3 {
};
struct C_7fd3b0 {
    void f_7fd3b0();
    void* m0;
    char _8[0x18];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_7fd3b0_2* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x2f];
    C_7fd3b0_3 m90;
    char _91[0x1f];
    C_7fd3b0_1* mb0;
    char _b8[0x10];
    void* mc8;
    void* md0;
};
struct C_7fd3b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7fd3b0_2 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbd340;
extern char data_1bbd400;
void C_7fd3b0::f_7fd3b0() {
    m0 = &data_1bbd340;
    m20 = &data_1bbd400;
    mc8 = ((char*)&data_1bbd400 + 112);
    md0 = ((char*)&data_1bbd400 + 184);
    void* x8_4 = &m90;
    C_7fd3b0_1* x0_1p = mb0;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_7fd460 {
struct C_7fd460_3;
struct C_7fd460;
struct C_7fd460_1;
struct C_7fd460_2;
struct C_7fd460_3 {
};
struct C_7fd460 {
    void f_7fd460();
    char _0[0x20];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_7fd460_2* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x2f];
    C_7fd460_3 m90;
    char _91[0x1f];
    C_7fd460_1* mb0;
    char _b8[0x10];
    void* mc8;
    void* md0;
};
struct C_7fd460_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_7fd460_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbd400;
void C_7fd460::f_7fd460() {
    m20 = &data_1bbd400;
    mc8 = ((char*)&data_1bbd400 + 112);
    md0 = ((char*)&data_1bbd400 + 184);
    void* x8_4 = &m90;
    C_7fd460_1* x0_1p = mb0;
    if ((void*)x8_4 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
}
}

namespace at_7fe0f0 {
struct C_7fe0f0;
struct C_7fe0f0_1;
struct C_7fe0f0_2;
struct C_7fe0f0_3;
struct C_7fe0f0_4;
struct C_7fe0f0 {
    void sub_07f3c90(float);
    void f_7fe0f0(C_7fe0f0_4* x1);
};
struct C_7fe0f0_1 {
    float sub_109fba0(void*);
    void* m0;
};
struct C_7fe0f0_2 {
    void sub_07fe1a0(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_7fe0f0_3 {
    void* m0;
    unsigned long m8;
};
struct C_7fe0f0_4 {
    void* m0;
};
extern char data_16ec1cc;
void C_7fe0f0::f_7fe0f0(C_7fe0f0_4* x1) {
    float s0_1;
    Owner* x21_1;
    C_7fe0f0_1 frh;
    C_7fe0f0_2 fr10;
    C_7fe0f0_3 fr0;
    fr10.sub_07fe1a0(x1);
    x21_1 = fr10.m8;
    if (x21_1) {
        x21_1->__release_shared();
    }
    frh.m0 = x1->m0;
    fr0.m0 = &data_16ec1cc;
    fr0.m8 = 8;
    {
    auto c4_ = [&]() INLINE {
    };
    Guard<decltype(c4_)> c4{c4_, true};
    s0_1 = frh.sub_109fba0(&fr0);
    c4.on = false;
    }
    sub_07f3c90(s0_1);
}
}

namespace at_7fead0 {
struct C_7fead0;
struct C_7fead0_8;
struct C_7fead0_1;
struct C_7fead0_2;
struct C_7fead0_3;
struct C_7fead0_4;
struct C_7fead0_5;
struct C_7fead0_6;
struct C_7fead0_7;
struct C_7fead0 {
    void f_7fead0(C_7fead0_6* x1);
    void* m0;
    void* m8;
};
struct C_7fead0_8 {
    void sub_07db450(unsigned);
};
struct C_7fead0_1 {
    char _0[0x510];
    C_7fead0_8 m510;
};
struct C_7fead0_2 {
    float sub_109fba0(void*);
    void* m0;
};
struct C_7fead0_3 {
    void sub_0011b70(void*);
    C_7fead0_1* m0;
    Owner* m8;
};
struct C_7fead0_4 {
    void* m0;
    unsigned long m8;
};
struct C_7fead0_5 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_7fead0_6 {
    void* m0;
};
struct C_7fead0_7 {
    float m0;
};
void sub_0007370();
void sub_001bcf0();
extern char data_16ec1cc;
extern C_7fead0_7 data_1cc6e7c;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_7fead0::f_7fead0(C_7fead0_6* x1) {
    float s0_1;
    Owner* x20_2;
    C_7fead0_1* x21_1;
    C_7fead0_2 frh;
    C_7fead0_3 fr20;
    C_7fead0_4 fr10;
    fr20.sub_0011b70(((C_7fead0_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x21_1 = fr20.m0;
    if (x21_1) {
        frh.m0 = x1->m0;
        fr10.m0 = &data_16ec1cc;
        fr10.m8 = 8;
        {
        auto c01_ = [&]() INLINE {
            Owner* x20_3e = fr20.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        s0_1 = frh.sub_109fba0(&fr10);
        {
        auto c19_ = [&]() INLINE {
        };
        Guard<decltype(c19_)> c19{c19_, true};
        x21_1->m510.sub_07db450((unsigned)(s0_1 * data_1cc6e7c.m0));
        c19.on = false;
        }
        c01.on = false;
        }
    }
    x20_2 = fr20.m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_7ff580 {
struct C_7ff580;
struct C_7ff580_1;
struct C_7ff580 {
    void sub_07ff2d0(void*);
    void sub_07ff430(void*);
    void f_7ff580(void* x1);
};
struct C_7ff580_1 {
    void sub_0ce34b0();
    char _0[0x15e0];
    unsigned char m15e0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_7ff580::f_7ff580(void* x1) {
    C_7ff580_1* x21_1 = (C_7ff580_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    if (x21_1->m15e0 != 0) {
        x21_1 = (C_7ff580_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
        x21_1->sub_0ce34b0();
        sub_07ff2d0(x1);
        return;
    }
    sub_07ff430(x1);
}
}

namespace at_7ff710 {
struct C_7ff710;
struct C_7ff710_1;
struct C_7ff710_2;
struct C_7ff710_3;
struct C_7ff710_4;
struct C_7ff710_5;
struct C_7ff710_6;
struct C_7ff710_7;
struct C_7ff710_8;
struct C_7ff710_9;
struct C_7ff710 {
    void f_7ff710(C_7ff710_5* x1);
    void* m0;
    void* m8;
};
struct C_7ff710_1 {
    void sub_081b950(void*, void*, void*);
};
struct C_7ff710_2 {
    void sub_108c140(void*);
    C_7ff710_4* m0;
    Owner* m8;
};
struct C_7ff710_3 {
    void* m0;
    unsigned long m8;
};
struct C_7ff710_4 {
    char _0[0x1c0];
    C_7ff710_1* m1c0;
};
struct C_7ff710_5 {
    C_7ff710_9* m0;
};
struct C_7ff710_6 {
    void sub_009d3b0();
};
struct C_7ff710_7 {
    unsigned char m0;
};
struct C_7ff710_8 {
    unsigned char m0;
};
struct C_7ff710_9 {
    char _0[0x28];
    void* m28;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16bb572;
extern char data_1b50000;
extern C_7ff710_6 data_1ca1d70;
extern C_7ff710_7 data_1cab18b;
extern C_7ff710_8 data_1cab240;
void C_7ff710::f_7ff710(C_7ff710_5* x1) {
    C_7ff710_1* x20_1;
    Owner* x21_1;
    C_7ff710_2 fr10;
    C_7ff710_3 fr0;
    fr10.sub_108c140(x1->m0->m28);
    x21_1 = fr10.m8;
    x20_1 = fr10.m0->m1c0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1ca1d70.sub_009d3b0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    data_1cab18b.m0 = 1;
    if (x20_1) {
        fr0.m0 = &data_16bb572;
        fr10.m0 = nullptr;
        fr10.m8 = nullptr;
        fr0.m8 = 6;
        x20_1->sub_081b950(&fr10, &fr0, &nn::util::Vector3f::ConstantZero);
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_7ff840 {
struct C_7ff840;
struct C_7ff840_1;
struct C_7ff840_2;
struct C_7ff840_3;
struct C_7ff840_4;
struct C_7ff840_5;
struct C_7ff840_6;
struct C_7ff840_7;
struct C_7ff840 {
    void f_7ff840(C_7ff840_6* x1);
    void* m0;
    void* m8;
};
struct C_7ff840_1 {
    void sub_081b950(void*, void*, void*);
};
struct C_7ff840_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7ff840_3 {
    void sub_108c140(void*);
    C_7ff840_5* m0;
    C_7ff840_2* m8;
};
struct C_7ff840_4 {
    void* m0;
    unsigned long m8;
};
struct C_7ff840_5 {
    char _0[0x1c0];
    C_7ff840_1* m1c0;
};
struct C_7ff840_6 {
    C_7ff840_7* m0;
};
struct C_7ff840_7 {
    char _0[0x28];
    void* m28;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_16d0729;
void C_7ff840::f_7ff840(C_7ff840_6* x1) {
    C_7ff840_1* x20_1;
    C_7ff840_2* x21_1;
    C_7ff840_3 fr10;
    C_7ff840_4 fr0;
    fr10.sub_108c140(x1->m0->m28);
    x21_1 = fr10.m8;
    x20_1 = fr10.m0->m1c0;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7ff8d8;
    }
L7ff88c:;
    if (!x20_1) {
        goto L7ff8c0;
    }
L7ff890:;
    fr0.m0 = &data_16d0729;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    fr0.m8 = 5;
    x20_1->sub_081b950(&fr10, &fr0, &nn::util::Vector3f::ConstantZero);
L7ff8c0:;
    m0 = nullptr;
    m8 = nullptr;
    return;
L7ff8d8:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (x20_1) {
        goto L7ff890;
    }
    goto L7ff8c0;
}
}

namespace at_7ff900 {
struct C_7ff900;
struct C_7ff900_1;
struct C_7ff900_2;
struct C_7ff900_3;
struct C_7ff900_4;
struct C_7ff900_5;
struct C_7ff900_6;
struct C_7ff900_7;
struct C_7ff900 {
    void f_7ff900(C_7ff900_6* x1);
    void* m0;
    void* m8;
};
struct C_7ff900_1 {
    void sub_081b950(void*, void*, void*);
};
struct C_7ff900_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_7ff900_3 {
    void sub_108c140(void*);
    C_7ff900_5* m0;
    C_7ff900_2* m8;
};
struct C_7ff900_4 {
    void* m0;
    unsigned long m8;
};
struct C_7ff900_5 {
    char _0[0x1c0];
    C_7ff900_1* m1c0;
};
struct C_7ff900_6 {
    C_7ff900_7* m0;
};
struct C_7ff900_7 {
    char _0[0x28];
    void* m28;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern char data_16c98b3;
void C_7ff900::f_7ff900(C_7ff900_6* x1) {
    C_7ff900_1* x20_1;
    C_7ff900_2* x21_1;
    C_7ff900_3 fr10;
    C_7ff900_4 fr0;
    fr10.sub_108c140(x1->m0->m28);
    x21_1 = fr10.m8;
    x20_1 = fr10.m0->m1c0;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L7ff998;
    }
L7ff94c:;
    if (!x20_1) {
        goto L7ff980;
    }
L7ff950:;
    fr0.m0 = &data_16c98b3;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    fr0.m8 = 7;
    x20_1->sub_081b950(&fr10, &fr0, &nn::util::Vector3f::ConstantZero);
L7ff980:;
    m0 = nullptr;
    m8 = nullptr;
    return;
L7ff998:;
    x21_1->v2();
    ((Owner*)x21_1)->__release_weak();
    if (x20_1) {
        goto L7ff950;
    }
    goto L7ff980;
}
}

namespace at_7ff9c0 {
struct C_7ff9c0;
struct C_7ff9c0_4;
struct C_7ff9c0_1;
struct C_7ff9c0_2;
struct C_7ff9c0_3;
struct C_7ff9c0 {
    void f_7ff9c0();
    void* m0;
    void* m8;
};
struct C_7ff9c0_4 {
    void sub_0e0b430(unsigned, unsigned);
};
struct C_7ff9c0_1 {
    char _0[0x90];
    C_7ff9c0_4 m90;
};
struct C_7ff9c0_2 {
    void sub_0011b70(void*);
    C_7ff9c0_1* m0;
    Owner* m8;
};
struct C_7ff9c0_3 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_7ff9c0::f_7ff9c0() {
    Owner* x19_2;
    C_7ff9c0_1* x8_2;
    C_7ff9c0_2 fr10;
    fr10.sub_0011b70(((C_7ff9c0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (x8_2) {
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x8_2->m90.sub_0e0b430(2, 0);
        c11.on = false;
        }
    }
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7ffb10 {
struct C_7ffb10;
struct C_7ffb10_4;
struct C_7ffb10_1;
struct C_7ffb10_2;
struct C_7ffb10_3;
struct C_7ffb10 {
    void f_7ffb10();
    void* m0;
    void* m8;
};
struct C_7ffb10_4 {
    void sub_0e0b520(unsigned);
};
struct C_7ffb10_1 {
    char _0[0x90];
    C_7ffb10_4 m90;
};
struct C_7ffb10_2 {
    void sub_0011b70(void*);
    C_7ffb10_1* m0;
    Owner* m8;
};
struct C_7ffb10_3 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_7ffb10::f_7ffb10() {
    Owner* x19_2;
    C_7ffb10_1* x8_2;
    C_7ffb10_2 fr10;
    fr10.sub_0011b70(((C_7ffb10_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (x8_2) {
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x8_2->m90.sub_0e0b520(2);
        c11.on = false;
        }
    }
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

}
// family 0x07f1930 _ZN3per9at_7f19308f_7f1930Ev
// family 0x07f20c0 _ZN3per9at_7f20c08C_7f20c08f_7f20c0Ev
// family 0x07f2110 _ZN3per9at_7f21108C_7f21108f_7f2110Ev
// family 0x07f2b00 _ZN3per9at_7f2b008f_7f2b00Ev
// family 0x07f3050 _ZN3per9at_7f30508C_7f30508f_7f3050EPNS0_10C_7f3050_5E
// family 0x07f3200 _ZN3per9at_7f32008C_7f32008f_7f3200Ev
// family 0x07f3500 _ZN3per9at_7f35008C_7f35008f_7f3500Ev
// family 0x07f3a80 _ZN3per9at_7f3a808C_7f3a808f_7f3a80EPNS0_10C_7f3a80_5E
// family 0x07f3c30 _ZN3per9at_7f3c308C_7f3c308f_7f3c30EPNS0_10C_7f3c30_3E
// family 0x07f3f30 _ZN3per9at_7f3f308C_7f3f308f_7f3f30Ev
// family 0x07f3f90 _ZN3per9at_7f3f908C_7f3f908f_7f3f90Ev
// family 0x07f4010 _ZN3per9at_7f40108C_7f40108f_7f4010Ev
// family 0x07f4050 _ZN3per9at_7f40508C_7f40508f_7f4050Ev
// family 0x07f4090 _ZN3per9at_7f40908f_7f4090EPNS0_10C_7f4090_1E
// family 0x07f4100 _ZN3per9at_7f41008f_7f4100EPNS0_10C_7f4100_1E
// family 0x07f4160 _ZN3per9at_7f41608f_7f4160EPNS0_10C_7f4160_1E
// family 0x07f41a0 _ZN3per9at_7f41a08f_7f41a0EPNS0_10C_7f41a0_0E
// family 0x07f41c0 _ZN3per9at_7f41c08C_7f41c08f_7f41c0Ev
// family 0x07f4240 _ZN3per9at_7f42408C_7f42408f_7f4240Ev
// family 0x07f42c0 _ZN3per9at_7f42c08C_7f42c08f_7f42c0Ev
// family 0x07f4ce0 _ZN3per9at_7f4ce08C_7f4ce08f_7f4ce0Ev
// family 0x07f4f30 _ZN3per9at_7f4f308C_7f4f308f_7f4f30Ev
// family 0x07fc090 _ZN3per9at_7fc0908C_7fc0908f_7fc090Ev
// family 0x07fc420 _ZN3per9at_7fc4208C_7fc4208f_7fc420Ev
// family 0x07fcc50 _ZN3per9at_7fcc508C_7fcc508f_7fcc50Ev
// family 0x07fccf0 _ZN3per9at_7fccf08C_7fccf08f_7fccf0Ev
// family 0x07fce60 _ZN3per9at_7fce608C_7fce608f_7fce60Ev
// family 0x07fcfd0 _ZN3per9at_7fcfd08f_7fcfd0EPNS0_10C_7fcfd0_1E
// family 0x07fd010 _ZN3per9at_7fd0108f_7fd010EPNS0_10C_7fd010_0E
// family 0x07fd170 _ZN3per9at_7fd1708C_7fd1708f_7fd170EPNS0_10C_7fd170_1E
// family 0x07fd300 _ZN3per9at_7fd3008C_7fd3008f_7fd300Ev
// family 0x07fd3b0 _ZN3per9at_7fd3b08C_7fd3b08f_7fd3b0Ev
// family 0x07fd460 _ZN3per9at_7fd4608C_7fd4608f_7fd460Ev
// family 0x07fe0f0 _ZN3per9at_7fe0f08C_7fe0f08f_7fe0f0EPNS0_10C_7fe0f0_4E
// family 0x07fead0 _ZN3per9at_7fead08C_7fead08f_7fead0EPNS0_10C_7fead0_6E
// family 0x07ff580 _ZN3per9at_7ff5808C_7ff5808f_7ff580EPv
// family 0x07ff710 _ZN3per9at_7ff7108C_7ff7108f_7ff710EPNS0_10C_7ff710_5E
// family 0x07ff840 _ZN3per9at_7ff8408C_7ff8408f_7ff840EPNS0_10C_7ff840_6E
// family 0x07ff900 _ZN3per9at_7ff9008C_7ff9008f_7ff900EPNS0_10C_7ff900_6E
// family 0x07ff9c0 _ZN3per9at_7ff9c08C_7ff9c08f_7ff9c0Ev
// family 0x07ffb10 _ZN3per9at_7ffb108C_7ffb108f_7ffb10Ev
