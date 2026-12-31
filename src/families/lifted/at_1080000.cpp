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
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
}}

namespace per {
namespace at_1084320 {
struct C_1084320;
struct C_1084320_2;
struct C_1084320_3;
struct C_1084320_1;
struct C_1084320 {
    void sub_0fb9120(void*);
    void f_1084320();
    C_1084320_1* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    void* m80;
    void* m88;
};
struct C_1084320_2 {
};
struct C_1084320_3 {
};
struct C_1084320_1 {
    char _0[0x88];
    C_1084320_2 m88;
    char _89[0x47];
    C_1084320_3 md0;
};
extern char data_1c4bbb8;
extern C_1084320_1 data_1c4bca0;
void C_1084320::f_1084320() {
    Owner* x20_1 = m68;
    m0 = &data_1c4bca0;
    m80 = &data_1c4bca0.m88;
    m88 = &data_1c4bca0.md0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1c4bbb8);
}
}

namespace at_10843a0 {
struct C_10843a0_3;
struct C_10843a0_0;
struct C_10843a0_1;
struct C_10843a0_2;
struct C_10843a0_3 {
    void sub_0fb8f10(void*, void*);
    void* m0;
};
struct C_10843a0_0 {
    void* m0;
    void* m8;
    void* m10;
    C_10843a0_3 m18;
    void* m20;
    C_10843a0_0* m28;
    char _30[0x48];
    void* m78;
    Owner* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
};
struct C_10843a0_1 {
    C_10843a0_1() {}
    C_10843a0_1(const C_10843a0_1&);
    void* m0;
    C_10843a0_0* m8;
};
struct C_10843a0_2 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c4baf8;
extern char data_1c4bbb8;
extern char data_1c4bca0;
extern char data_1c4c060;
C_10843a0_1 f_10843a0(void* x0, C_10843a0_2* x1) {
    C_10843a0_0* x0_2;
    C_10843a0_0* x0_4;
    void* x8_11;
    void* x8_12;
    void* x8_8;
    Owner* x8_9;
    C_10843a0_1 result;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_10843a0_0*)::operator new(168);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c4c060;
    x0_2->m18.m0 = ((char*)&data_1c4baf8 + 72);
    x0_2->m98 = &data_1c4baf8;
    x0_2->ma0 = ((char*)&data_1c4baf8 + 144);
    cw.on = true;
    x0_2->m18.sub_0fb8f10(&data_1c4bbb8, x1);
    cw.on = false;
    x0_2->m18.m0 = &data_1c4bca0;
    x0_2->m98 = ((char*)&data_1c4bca0 + 136);
    x0_2->ma0 = ((char*)&data_1c4bca0 + 208);
    x8_8 = x1->m40;
    x0_2->m78 = x8_8;
    x8_9 = x1->m48;
    x0_2->m80 = x8_9;
    if (!x8_9) {
        goto L1084454;
    }
n1:;
    x8_9->__add_shared();
L1084454:;
    x8_11 = x1->m50;
    x0_2->m88 = x8_11;
    x8_12 = x1->m58;
    x0_4 = x0_2->m28;
    x0_2->m90 = x8_12;
    if (x0_4) {
        goto L10844d8;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
L1084490:;
    ((Owner*)x0_2)->__release_shared();
L10844a4:;
    result.m0 = &x0_2->m18;
    result.m8 = x0_2;
    return result;
L10844d8:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L10844a4;
    }
n4:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20 = &x0_2->m18;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L1084490;
}
}

namespace at_10845e0 {
struct C_10845e0_0 {
    C_10845e0_0() {}
    C_10845e0_0(const C_10845e0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16cf235;
C_10845e0_0 f_10845e0() {
    C_10845e0_0 result;
    result.m0 = &data_16cf235;
    result.m8 = 5;
    return result;
}
}

namespace at_1085c30 {
struct C_1085c30 {
    void f_1085c30() noexcept;
    char _0[0x18];
    void* m18;
    void* m20;
};
void C_1085c30::f_1085c30() noexcept {
    ((void (*)(unsigned long))m20)((unsigned long)m18);
}
}

namespace at_1087860 {
struct C_1087860_0;
struct C_1087860_1;
struct C_1087860_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087860_1 {
    unsigned char m0;
};
void sub_1088310();
extern __attribute__((aligned(8))) C_1087860_0 data_1cceff8;
extern __attribute__((aligned(8))) C_1087860_1 data_1ccf530;
void f_1087860() {
    if (!(data_1ccf530.m0 >> 0 & 1)) {
        data_1cceff8.m0 = nullptr;
        data_1cceff8.m8 = 0;
        data_1cceff8.m10 = nullptr;
        data_1cceff8.m18 = nullptr;
        sub_1088310();
        *(void**)&data_1ccf530 = (void*)1;
    }
}
}

namespace at_10878b0 {
struct C_10878b0_0;
struct C_10878b0_1;
struct C_10878b0_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_10878b0_1 {
    unsigned char m0;
};
void sub_10881f0();
extern __attribute__((aligned(8))) C_10878b0_0 data_1ccf018;
extern __attribute__((aligned(8))) C_10878b0_1 data_1ccf450;
void f_10878b0() {
    if (!(data_1ccf450.m0 >> 0 & 1)) {
        data_1ccf018.m0 = nullptr;
        data_1ccf018.m8 = 0;
        data_1ccf018.m10 = nullptr;
        data_1ccf018.m18 = nullptr;
        sub_10881f0();
        *(void**)&data_1ccf450 = (void*)1;
    }
}
}

namespace at_1087900 {
struct C_1087900_0;
struct C_1087900_1;
struct C_1087900_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087900_1 {
    unsigned char m0;
};
void sub_1088130();
extern __attribute__((aligned(8))) C_1087900_0 data_1ccf038;
extern __attribute__((aligned(8))) C_1087900_1 data_1ccf3f0;
void f_1087900() {
    if (!(data_1ccf3f0.m0 >> 0 & 1)) {
        data_1ccf038.m0 = nullptr;
        data_1ccf038.m8 = 0;
        data_1ccf038.m10 = nullptr;
        data_1ccf038.m18 = nullptr;
        sub_1088130();
        *(void**)&data_1ccf3f0 = (void*)1;
    }
}
}

namespace at_1087950 {
struct C_1087950_0;
struct C_1087950_1;
struct C_1087950_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
struct C_1087950_1 {
    unsigned char m0;
};
void sub_1088000();
extern __attribute__((aligned(8))) C_1087950_0 data_1ccf058;
extern __attribute__((aligned(8))) C_1087950_1 data_1ccf348;
void f_1087950() {
    if (!(data_1ccf348.m0 >> 0 & 1)) {
        data_1ccf058.m0 = nullptr;
        data_1ccf058.m8 = 0;
        data_1ccf058.m10 = nullptr;
        data_1ccf058.m28 = nullptr;
        data_1ccf058.m20 = nullptr;
        data_1ccf058.m18 = nullptr;
        sub_1088000();
        *(void**)&data_1ccf348 = (void*)1;
    }
}
}

namespace at_10879a0 {
struct C_10879a0_0;
struct C_10879a0_1;
struct C_10879a0_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_10879a0_1 {
    unsigned char m0;
};
void sub_1087f40();
extern __attribute__((aligned(8))) C_10879a0_0 data_1ccf088;
extern __attribute__((aligned(8))) C_10879a0_1 data_1ccf2e8;
void f_10879a0() {
    if (!(data_1ccf2e8.m0 >> 0 & 1)) {
        data_1ccf088.m0 = nullptr;
        data_1ccf088.m8 = 0;
        data_1ccf088.m10 = nullptr;
        data_1ccf088.m18 = nullptr;
        sub_1087f40();
        *(void**)&data_1ccf2e8 = (void*)1;
    }
}
}

namespace at_10879f0 {
struct C_10879f0_0;
struct C_10879f0_1;
struct C_10879f0_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_10879f0_1 {
    unsigned char m0;
};
void sub_1087e80();
extern __attribute__((aligned(8))) C_10879f0_0 data_1ccf0a8;
extern __attribute__((aligned(8))) C_10879f0_1 data_1ccf288;
void f_10879f0() {
    if (!(data_1ccf288.m0 >> 0 & 1)) {
        data_1ccf0a8.m0 = nullptr;
        data_1ccf0a8.m8 = 0;
        data_1ccf0a8.m10 = nullptr;
        data_1ccf0a8.m18 = nullptr;
        sub_1087e80();
        *(void**)&data_1ccf288 = (void*)1;
    }
}
}

namespace at_1087a40 {
struct C_1087a40_0;
struct C_1087a40_1;
struct C_1087a40_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087a40_1 {
    unsigned char m0;
};
void sub_1087dd0();
extern __attribute__((aligned(8))) C_1087a40_0 data_1ccf0c8;
extern __attribute__((aligned(8))) C_1087a40_1 data_1ccf258;
void f_1087a40() {
    if (!(data_1ccf258.m0 >> 0 & 1)) {
        data_1ccf0c8.m0 = nullptr;
        data_1ccf0c8.m8 = 0;
        data_1ccf0c8.m10 = nullptr;
        data_1ccf0c8.m18 = nullptr;
        sub_1087dd0();
        *(void**)&data_1ccf258 = (void*)1;
    }
}
}

namespace at_1087a90 {
struct C_1087a90_0;
struct C_1087a90_1;
struct C_1087a90_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087a90_1 {
    unsigned char m0;
};
void sub_1087d00();
extern __attribute__((aligned(8))) C_1087a90_0 data_1ccf0e8;
extern __attribute__((aligned(8))) C_1087a90_1 data_1ccf1e8;
void f_1087a90() {
    if (!(data_1ccf1e8.m0 >> 0 & 1)) {
        data_1ccf0e8.m0 = nullptr;
        data_1ccf0e8.m8 = 0;
        data_1ccf0e8.m10 = nullptr;
        data_1ccf0e8.m18 = nullptr;
        sub_1087d00();
        *(void**)&data_1ccf1e8 = (void*)1;
    }
}
}

namespace at_1087ae0 {
struct C_1087ae0_0;
struct C_1087ae0_1;
struct C_1087ae0_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087ae0_1 {
    unsigned char m0;
};
void sub_1087c40();
extern __attribute__((aligned(8))) C_1087ae0_0 data_1ccf108;
extern __attribute__((aligned(8))) C_1087ae0_1 data_1ccf198;
void f_1087ae0() {
    if (!(data_1ccf198.m0 >> 0 & 1)) {
        data_1ccf108.m0 = nullptr;
        data_1ccf108.m8 = 0;
        data_1ccf108.m10 = nullptr;
        data_1ccf108.m18 = nullptr;
        sub_1087c40();
        *(void**)&data_1ccf198 = (void*)1;
    }
}
}

namespace at_1087b30 {
struct C_1087b30_0;
struct C_1087b30_1;
struct C_1087b30_0 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
};
struct C_1087b30_1 {
    unsigned char m0;
};
void sub_1087b80();
extern __attribute__((aligned(8))) C_1087b30_0 data_1ccf128;
extern __attribute__((aligned(8))) C_1087b30_1 data_1ccf148;
void f_1087b30() {
    if (!(data_1ccf148.m0 >> 0 & 1)) {
        data_1ccf128.m0 = nullptr;
        data_1ccf128.m8 = 0;
        data_1ccf128.m10 = nullptr;
        data_1ccf128.m18 = nullptr;
        sub_1087b80();
        *(void**)&data_1ccf148 = (void*)1;
    }
}
}

namespace at_1087b80 {
struct C_1087b80_3;
struct C_1087b80_0;
struct C_1087b80_1;
struct C_1087b80_2;
struct C_1087b80_3 {
};
struct C_1087b80_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    C_1087b80_3 m40;
};
struct C_1087b80_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087b80_0* m10;
    void* m18;
};
struct C_1087b80_2 {
    unsigned char m0;
};
extern char data_16d113c;
extern char data_16ea88c;
extern C_1087b80_1 data_1ccf128;
extern C_1087b80_2 data_1ccf150;
extern C_1087b80_0 data_1ccf158;
void f_1087b80() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf150.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf150) != 0) {
        data_1ccf158.m0 = nullptr;
        data_1ccf158.m8 = 0;
        data_1ccf158.m10 = nullptr;
        data_1ccf158.m18 = 0;
        data_1ccf158.m20 = nullptr;
        data_1ccf158.m28 = 0;
        data_1ccf158.m30 = nullptr;
        data_1ccf158.m38 = 0;
        __cxa_guard_release(&data_1ccf150);
    }
    data_1ccf158.sub_10885a0(&data_1ccf158.m40, &data_16ea88c, 36);
    data_1ccf128.m0 = &data_16d113c;
    data_1ccf128.m8 = 13;
    data_1ccf128.m10 = &data_1ccf158;
    data_1ccf128.m18 = &data_1ccf158.m40;
}
}

namespace at_1087c40 {
struct C_1087c40_3;
struct C_1087c40_0;
struct C_1087c40_1;
struct C_1087c40_2;
struct C_1087c40_3 {
};
struct C_1087c40_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    C_1087c40_3 m40;
};
struct C_1087c40_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087c40_0* m10;
    void* m18;
};
struct C_1087c40_2 {
    unsigned char m0;
};
extern char data_16d467a;
extern char data_16dca81;
extern C_1087c40_1 data_1ccf108;
extern C_1087c40_2 data_1ccf1a0;
extern C_1087c40_0 data_1ccf1a8;
void f_1087c40() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf1a0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf1a0) != 0) {
        data_1ccf1a8.m0 = nullptr;
        data_1ccf1a8.m8 = 0;
        data_1ccf1a8.m10 = nullptr;
        data_1ccf1a8.m18 = 0;
        data_1ccf1a8.m20 = nullptr;
        data_1ccf1a8.m28 = 0;
        data_1ccf1a8.m30 = nullptr;
        data_1ccf1a8.m38 = 0;
        __cxa_guard_release(&data_1ccf1a0);
    }
    data_1ccf1a8.sub_10885a0(&data_1ccf1a8.m40, &data_16dca81, 71);
    data_1ccf108.m0 = &data_16d467a;
    data_1ccf108.m8 = 15;
    data_1ccf108.m10 = &data_1ccf1a8;
    data_1ccf108.m18 = &data_1ccf1a8.m40;
}
}

namespace at_1087d00 {
struct C_1087d00_3;
struct C_1087d00_0;
struct C_1087d00_1;
struct C_1087d00_2;
struct C_1087d00_3 {
};
struct C_1087d00_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    void* m50;
    unsigned m58;
    char _5c[0x4];
    C_1087d00_3 m60;
};
struct C_1087d00_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087d00_0* m10;
    void* m18;
};
struct C_1087d00_2 {
    unsigned char m0;
};
extern char data_16dcac9;
extern char data_16ea8b1;
extern C_1087d00_1 data_1ccf0e8;
extern C_1087d00_2 data_1ccf1f0;
extern C_1087d00_0 data_1ccf1f8;
void f_1087d00() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf1f0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf1f0) != 0) {
        data_1ccf1f8.m0 = nullptr;
        data_1ccf1f8.m8 = 0;
        data_1ccf1f8.m10 = nullptr;
        data_1ccf1f8.m18 = 0;
        data_1ccf1f8.m20 = nullptr;
        data_1ccf1f8.m28 = 0;
        data_1ccf1f8.m30 = nullptr;
        data_1ccf1f8.m38 = 0;
        data_1ccf1f8.m40 = nullptr;
        data_1ccf1f8.m48 = 0;
        data_1ccf1f8.m50 = nullptr;
        data_1ccf1f8.m58 = 0;
        __cxa_guard_release(&data_1ccf1f0);
    }
    data_1ccf1f8.sub_10885a0(&data_1ccf1f8.m60, &data_16dcac9, 55);
    data_1ccf0e8.m0 = &data_16ea8b1;
    data_1ccf0e8.m8 = 5;
    data_1ccf0e8.m10 = &data_1ccf1f8;
    data_1ccf0e8.m18 = &data_1ccf1f8.m60;
}
}

namespace at_1087dd0 {
struct C_1087dd0_3;
struct C_1087dd0_0;
struct C_1087dd0_1;
struct C_1087dd0_2;
struct C_1087dd0_3 {
};
struct C_1087dd0_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    C_1087dd0_3 m20;
};
struct C_1087dd0_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087dd0_0* m10;
    void* m18;
};
struct C_1087dd0_2 {
    unsigned char m0;
};
extern char data_16cbd85;
extern char data_16e1dd0;
extern C_1087dd0_1 data_1ccf0c8;
extern C_1087dd0_2 data_1ccf260;
extern C_1087dd0_0 data_1ccf268;
void f_1087dd0() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf260.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf260) != 0) {
        data_1ccf268.m0 = nullptr;
        data_1ccf268.m8 = 0;
        data_1ccf268.m10 = nullptr;
        data_1ccf268.m18 = 0;
        __cxa_guard_release(&data_1ccf260);
    }
    data_1ccf268.sub_10885a0(&data_1ccf268.m20, &data_16e1dd0, 14);
    data_1ccf0c8.m0 = &data_16cbd85;
    data_1ccf0c8.m8 = 19;
    data_1ccf0c8.m10 = &data_1ccf268;
    data_1ccf0c8.m18 = &data_1ccf268.m20;
}
}

namespace at_1087e80 {
struct C_1087e80_3;
struct C_1087e80_0;
struct C_1087e80_1;
struct C_1087e80_2;
struct C_1087e80_3 {
};
struct C_1087e80_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    C_1087e80_3 m50;
};
struct C_1087e80_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087e80_0* m10;
    void* m18;
};
struct C_1087e80_2 {
    unsigned char m0;
};
extern char data_16de8bf;
extern char data_16e8abf;
extern C_1087e80_1 data_1ccf0a8;
extern C_1087e80_2 data_1ccf290;
extern C_1087e80_0 data_1ccf298;
void f_1087e80() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf290.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf290) != 0) {
        data_1ccf298.m0 = nullptr;
        data_1ccf298.m8 = 0;
        data_1ccf298.m10 = nullptr;
        data_1ccf298.m18 = 0;
        data_1ccf298.m20 = nullptr;
        data_1ccf298.m28 = 0;
        data_1ccf298.m30 = nullptr;
        data_1ccf298.m38 = 0;
        data_1ccf298.m40 = nullptr;
        data_1ccf298.m48 = 0;
        __cxa_guard_release(&data_1ccf290);
    }
    data_1ccf298.sub_10885a0(&data_1ccf298.m50, &data_16e8abf, 40);
    data_1ccf0a8.m0 = &data_16de8bf;
    data_1ccf0a8.m8 = 9;
    data_1ccf0a8.m10 = &data_1ccf298;
    data_1ccf0a8.m18 = &data_1ccf298.m50;
}
}

namespace at_1087f40 {
struct C_1087f40_3;
struct C_1087f40_0;
struct C_1087f40_1;
struct C_1087f40_2;
struct C_1087f40_3 {
};
struct C_1087f40_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    C_1087f40_3 m50;
};
struct C_1087f40_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1087f40_0* m10;
    void* m18;
};
struct C_1087f40_2 {
    unsigned char m0;
};
extern char data_16d79b9;
extern char data_16dcb01;
extern C_1087f40_1 data_1ccf088;
extern C_1087f40_2 data_1ccf2f0;
extern C_1087f40_0 data_1ccf2f8;
void f_1087f40() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf2f0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf2f0) != 0) {
        data_1ccf2f8.m0 = nullptr;
        data_1ccf2f8.m8 = 0;
        data_1ccf2f8.m10 = nullptr;
        data_1ccf2f8.m18 = 0;
        data_1ccf2f8.m20 = nullptr;
        data_1ccf2f8.m28 = 0;
        data_1ccf2f8.m30 = nullptr;
        data_1ccf2f8.m38 = 0;
        data_1ccf2f8.m40 = nullptr;
        data_1ccf2f8.m48 = 0;
        __cxa_guard_release(&data_1ccf2f0);
    }
    data_1ccf2f8.sub_10885a0(&data_1ccf2f8.m50, &data_16dcb01, 38);
    data_1ccf088.m0 = &data_16d79b9;
    data_1ccf088.m8 = 8;
    data_1ccf088.m10 = &data_1ccf2f8;
    data_1ccf088.m18 = &data_1ccf2f8.m50;
}
}

namespace at_1088000 {
struct C_1088000_5;
struct C_1088000_0;
struct C_1088000_6;
struct C_1088000_1;
struct C_1088000_2;
struct C_1088000_3;
struct C_1088000_4;
struct C_1088000_5 {
};
struct C_1088000_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    void* m50;
    unsigned m58;
    char _5c[0x4];
    void* m60;
    unsigned m68;
    char _6c[0x4];
    C_1088000_5 m70;
};
struct C_1088000_6 {
};
struct C_1088000_1 {
    unsigned long m0;
    unsigned long m8;
    unsigned long m10;
    unsigned m18;
    C_1088000_6 m1c;
};
struct C_1088000_2 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1088000_0* m10;
    void* m18;
    C_1088000_1* m20;
    void* m28;
};
struct C_1088000_3 {
    unsigned char m0;
};
struct C_1088000_4 {
    unsigned char m0;
};
extern char data_16de8c9;
extern char data_16e1ddf;
extern C_1088000_2 data_1ccf058;
extern C_1088000_3 data_1ccf350;
extern C_1088000_1 data_1ccf358;
extern C_1088000_4 data_1ccf378;
extern C_1088000_0 data_1ccf380;
void f_1088000() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf350.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf350) != 0) {
        data_1ccf358.m0 = 0x100000000ul;
        data_1ccf358.m8 = 0x300000002ul;
        data_1ccf358.m10 = 0x100000000ul;
        data_1ccf358.m18 = 2;
        __cxa_guard_release(&data_1ccf350);
    }
    if (!((unsigned long)__atomic_load_n(&data_1ccf378.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf378) != 0) {
        data_1ccf380.m0 = nullptr;
        data_1ccf380.m8 = 0;
        data_1ccf380.m10 = nullptr;
        data_1ccf380.m18 = 0;
        data_1ccf380.m20 = nullptr;
        data_1ccf380.m28 = 0;
        data_1ccf380.m30 = nullptr;
        data_1ccf380.m38 = 0;
        data_1ccf380.m40 = nullptr;
        data_1ccf380.m48 = 0;
        data_1ccf380.m50 = nullptr;
        data_1ccf380.m58 = 0;
        data_1ccf380.m60 = nullptr;
        data_1ccf380.m68 = 0;
        __cxa_guard_release(&data_1ccf378);
    }
    data_1ccf380.sub_10885a0(&data_1ccf380.m70, &data_16de8c9, 97);
    data_1ccf058.m0 = &data_16e1ddf;
    data_1ccf058.m8 = 11;
    data_1ccf058.m10 = &data_1ccf380;
    data_1ccf058.m18 = &data_1ccf380.m70;
    data_1ccf058.m20 = &data_1ccf358;
    data_1ccf058.m28 = &data_1ccf358.m1c;
}
}

namespace at_1088130 {
struct C_1088130_3;
struct C_1088130_0;
struct C_1088130_1;
struct C_1088130_2;
struct C_1088130_3 {
};
struct C_1088130_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    C_1088130_3 m50;
};
struct C_1088130_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1088130_0* m10;
    void* m18;
};
struct C_1088130_2 {
    unsigned char m0;
};
extern char data_16dcb28;
extern char data_16dcb4d;
extern C_1088130_1 data_1ccf038;
extern C_1088130_2 data_1ccf3f8;
extern C_1088130_0 data_1ccf400;
void f_1088130() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf3f8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf3f8) != 0) {
        data_1ccf400.m0 = nullptr;
        data_1ccf400.m8 = 0;
        data_1ccf400.m10 = nullptr;
        data_1ccf400.m18 = 0;
        data_1ccf400.m20 = nullptr;
        data_1ccf400.m28 = 0;
        data_1ccf400.m30 = nullptr;
        data_1ccf400.m38 = 0;
        data_1ccf400.m40 = nullptr;
        data_1ccf400.m48 = 0;
        __cxa_guard_release(&data_1ccf3f8);
    }
    data_1ccf400.sub_10885a0(&data_1ccf400.m50, &data_16dcb28, 36);
    data_1ccf038.m0 = &data_16dcb4d;
    data_1ccf038.m8 = 14;
    data_1ccf038.m10 = &data_1ccf400;
    data_1ccf038.m18 = &data_1ccf400.m50;
}
}

namespace at_10881f0 {
struct C_10881f0_0;
struct C_10881f0_4;
struct C_10881f0_1;
struct C_10881f0_2;
struct C_10881f0_3;
struct C_10881f0_0 {
    char _0[0x1];
    unsigned char m1;
};
struct C_10881f0_4 {
};
struct C_10881f0_1 {
    void sub_10885a0(void*, unsigned long, unsigned long);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    void* m50;
    unsigned m58;
    char _5c[0x4];
    void* m60;
    unsigned m68;
    char _6c[0x4];
    void* m70;
    unsigned m78;
    char _7c[0x4];
    void* m80;
    unsigned m88;
    char _8c[0x4];
    void* m90;
    unsigned m98;
    char _9c[0x4];
    void* ma0;
    unsigned ma8;
    char _ac[0x4];
    void* mb0;
    unsigned mb8;
    char _bc[0x4];
    void* mc0;
    unsigned mc8;
    char _cc[0x4];
    C_10881f0_4 md0;
};
struct C_10881f0_2 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_10881f0_1* m10;
    void* m18;
};
struct C_10881f0_3 {
    unsigned char m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ca3c6;
extern char data_16d79b9;
extern C_10881f0_2 data_1ccf018;
extern C_10881f0_3 data_1ccf458;
extern C_10881f0_1 data_1ccf460;
void f_10881f0() {
    C_10881f0_0* x9_1;
    if (!((unsigned long)__atomic_load_n(&data_1ccf458.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf458) != 0) {
        data_1ccf460.m0 = nullptr;
        data_1ccf460.m8 = 0;
        data_1ccf460.m10 = nullptr;
        data_1ccf460.m18 = 0;
        data_1ccf460.m20 = nullptr;
        data_1ccf460.m28 = 0;
        data_1ccf460.m30 = nullptr;
        data_1ccf460.m38 = 0;
        data_1ccf460.m40 = nullptr;
        data_1ccf460.m48 = 0;
        data_1ccf460.m50 = nullptr;
        data_1ccf460.m58 = 0;
        data_1ccf460.m60 = nullptr;
        data_1ccf460.m68 = 0;
        data_1ccf460.m70 = nullptr;
        data_1ccf460.m78 = 0;
        data_1ccf460.m80 = nullptr;
        data_1ccf460.m88 = 0;
        data_1ccf460.m90 = nullptr;
        data_1ccf460.m98 = 0;
        data_1ccf460.ma0 = nullptr;
        data_1ccf460.ma8 = 0;
        data_1ccf460.mb0 = nullptr;
        data_1ccf460.mb8 = 0;
        data_1ccf460.mc0 = nullptr;
        data_1ccf460.mc8 = 0;
        __cxa_guard_release(&data_1ccf458);
    }
    unsigned long x3_1 = 0;
    do {
        x9_1 = (C_10881f0_0*)(unsigned long)((char*)&data_16ca3c6 + x3_1);
        x3_1 = x3_1 + 1;
    } while (x9_1->m1 != 0);
    data_1ccf460.sub_10885a0(&data_1ccf460.md0, (unsigned long)(&data_16ca3c6), x3_1);
    data_1ccf018.m0 = &data_16d79b9;
    data_1ccf018.m8 = 8;
    data_1ccf018.m10 = &data_1ccf460;
    data_1ccf018.m18 = &data_1ccf460.md0;
}
}

namespace at_1088310 {
struct C_1088310_3;
struct C_1088310_0;
struct C_1088310_1;
struct C_1088310_2;
struct C_1088310_3 {
};
struct C_1088310_0 {
    void sub_10885a0(void*, void*, unsigned);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    unsigned m18;
    char _1c[0x4];
    void* m20;
    unsigned m28;
    char _2c[0x4];
    void* m30;
    unsigned m38;
    char _3c[0x4];
    void* m40;
    unsigned m48;
    char _4c[0x4];
    C_1088310_3 m50;
};
struct C_1088310_1 {
    void* m0;
    unsigned m8;
    char _c[0x4];
    C_1088310_0* m10;
    void* m18;
};
struct C_1088310_2 {
    unsigned char m0;
};
extern char data_16d79b9;
extern char data_16dcb5c;
extern C_1088310_1 data_1cceff8;
extern C_1088310_2 data_1ccf538;
extern C_1088310_0 data_1ccf540;
void f_1088310() {
    if (!((unsigned long)__atomic_load_n(&data_1ccf538.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1ccf538) != 0) {
        data_1ccf540.m0 = nullptr;
        data_1ccf540.m8 = 0;
        data_1ccf540.m10 = nullptr;
        data_1ccf540.m18 = 0;
        data_1ccf540.m20 = nullptr;
        data_1ccf540.m28 = 0;
        data_1ccf540.m30 = nullptr;
        data_1ccf540.m38 = 0;
        data_1ccf540.m40 = nullptr;
        data_1ccf540.m48 = 0;
        __cxa_guard_release(&data_1ccf538);
    }
    data_1ccf540.sub_10885a0(&data_1ccf540.m50, &data_16dcb5c, 40);
    data_1cceff8.m0 = &data_16d79b9;
    data_1cceff8.m8 = 8;
    data_1cceff8.m10 = &data_1ccf540;
    data_1cceff8.m18 = &data_1ccf540.m50;
}
}

namespace at_10883d0 {
struct C_10883d0_0;
struct C_10883d0_1;
struct C_10883d0_2;
struct C_10883d0_0 {
    unsigned long m0;
};
struct C_10883d0_1 {
    void* m0;
};
struct C_10883d0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
void sub_0fb9660(unsigned);
void sub_0fba110(unsigned long, void*);
void sub_1088490();
void sub_10884f0();
extern char data_1c4c420;
extern C_10883d0_0 data_1cc6db8;
extern C_10883d0_1 data_1ccf590;
extern C_10883d0_2 data_1ccf598;
void f_10883d0(void* x0) {
    unsigned long x0_5;
    unsigned long x19_1;
    std::__1::mutex* x20_2;
    x19_1 = data_1cc6db8.m0;
    data_1ccf590.m0 = x0;
    data_1ccf598.m0 = (void*)sub_1088490;
    data_1ccf598.m8 = (void*)sub_10884f0;
    data_1ccf598.m10 = nullptr;
    data_1ccf598.m18 = nullptr;
    if (x19_1 == 0) {
        x0_5 = (unsigned long)::operator new(1208);
        x19_1 = x0_5;
        {
        auto c11_ = [&]() INLINE {
            ::operator delete((void*)x19_1);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_0fb9660((unsigned)x0_5);
        c11.on = false;
        }
        data_1cc6db8.m0 = x19_1;
    }
    x20_2 = (std::__1::mutex*)(x19_1 + 1136);
    x20_2->lock();
    {
    auto c10_ = [&]() INLINE {
        x20_2->unlock();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_0fba110(x19_1, &data_1c4c420);
    c10.on = false;
    }
    x20_2->unlock();
}
}

namespace at_10884f0 {
struct C_10884f0_0;
struct C_10884f0_1;
struct C_10884f0_0 {
    C_10884f0_1* m0;
};
struct C_10884f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
extern C_10884f0_0 data_1ccf590;
void f_10884f0(void* x0) {
    if (x0) {
        void* x1_1 = *(void**)((char*)x0 - 8);
        if (x1_1) {
            data_1ccf590.m0->v3(x1_1);
            return;
        }
        return;
    }
}
}

namespace at_1088520 {
struct C_1088520_0;
struct C_1088520_1;
struct C_1088520_0 {
    void sub_0fc6520(void*);
};
struct C_1088520_1 {
    void* m0;
};
void sub_0fb9660();
extern char data_1703a7c;
extern __attribute__((aligned(8))) C_1088520_1 data_1ccf590;
extern Single<1208>* data_1cc6db8;
void f_1088520() {
    if (data_1ccf590.m0) {
        ((C_1088520_0*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660))->sub_0fc6520(&data_1703a7c);
        data_1ccf590.m0 = nullptr;
    }
}
}

namespace at_1089340 {
struct C_1089340_0;
struct C_1089340_1;
struct C_1089340_2;
struct C_1089340_3;
struct C_1089340_4;
struct C_1089340_5;
struct C_1089340_6;
struct C_1089340_7;
struct C_1089340_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1089340_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1089340_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_1089340_3 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_1089340_2* m20;
    char _28[0x8];
};
struct C_1089340_4 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_1089340_1* m20;
    char _28[0x8];
};
struct C_1089340_5 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_1089340_0* m20;
    char _28[0x8];
};
struct C_1089340_6 {
    C_1089340_7* m0;
};
struct C_1089340_7 {
    void sub_108c230(void*, void*, void*);
};
extern char data_1c4c438;
extern char data_1c4c480;
extern char data_1c4c4c8;
void f_1089340(void* x0, C_1089340_6* x1) {
    C_1089340_0* x0_2p;
    C_1089340_1* x0_3p;
    C_1089340_2* x0_4p;
    C_1089340_3 fr60;
    C_1089340_4 fr30;
    C_1089340_5 fr0;
    fr60.m0 = &data_1c4c438;
    fr60.m8 = x0;
    fr60.m20 = (C_1089340_2*)&fr60;
    fr30.m0 = &data_1c4c480;
    fr30.m8 = x0;
    fr30.m20 = (C_1089340_1*)&fr30;
    fr0.m0 = &data_1c4c4c8;
    fr0.m8 = x0;
    fr0.m20 = (C_1089340_0*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_1089340_0* x0_6pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6pe) {
            x0_6pe->v4();
        } else {
            if (x0_6pe) {
                x0_6pe->v5();
            }
        }
        C_1089340_1* x0_7pe = fr30.m20;
        if ((void*)&fr30 == (void*)x0_7pe) {
            x0_7pe->v4();
        } else {
            if (x0_7pe) {
                x0_7pe->v5();
            }
        }
        C_1089340_2* x0_8pe = fr60.m20;
        if ((void*)&fr60 == (void*)x0_8pe) {
            x0_8pe->v4();
        } else {
            if (x0_8pe) {
                x0_8pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x1->m0->sub_108c230(&fr60, &fr30, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x0_3p = fr30.m20;
    if ((void*)&fr30 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    x0_4p = fr60.m20;
    if ((void*)&fr60 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
}
}

namespace at_108a0c0 {
struct C_108a0c0;
struct C_108a0c0_1;
struct C_108a0c0 {
    void* f_108a0c0(C_108a0c0_1* x1);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_108a0c0_1 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void* C_108a0c0::f_108a0c0(C_108a0c0_1* x1) {
    void* x8_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    Owner* x21_1 = m8;
    m0 = x8_1;
    m8 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m10 = x1->m10;
    m18 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    return this;
}
}

namespace at_108a150 {
struct C_108a150;
struct C_108a150_1;
struct C_108a150 {
    void* f_108a150(C_108a150_1* x1);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_108a150_1 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void* C_108a150::f_108a150(C_108a150_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m10 = x1->m10;
    m18 = x1->m18;
    return this;
}
}

namespace at_108a5b0 {
struct C_108a5b0_4;
struct C_108a5b0_5;
struct C_108a5b0;
struct C_108a5b0_1;
struct C_108a5b0_6;
struct C_108a5b0_2;
struct C_108a5b0_7;
struct C_108a5b0_3;
struct C_108a5b0_4 {
    void sub_108a490(void*);
};
struct C_108a5b0_5 {
    void sub_108a490(void*);
};
struct C_108a5b0 {
    void f_108a5b0(C_108a5b0_2* x1, C_108a5b0_3* x2);
    void* m0;
    char _8[0x8];
    C_108a5b0_4 m10;
    char _11[0x1f];
    C_108a5b0_1* m30;
    char _38[0x8];
    void* m40;
    char _48[0x8];
    C_108a5b0_5 m50;
};
struct C_108a5b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_108a5b0_6 {
};
struct C_108a5b0_2 {
    void* m0;
    char _8[0x8];
    C_108a5b0_6 m10;
};
struct C_108a5b0_7 {
};
struct C_108a5b0_3 {
    void* m0;
    char _8[0x8];
    C_108a5b0_7 m10;
};
void C_108a5b0::f_108a5b0(C_108a5b0_2* x1, C_108a5b0_3* x2) {
    auto cw_ = [&]() INLINE {
        C_108a5b0_1* x0_4e = m30;
        if ((void*)&m10 == (void*)x0_4e) {
            x0_4e->v4();
        } else {
            if (x0_4e) {
                x0_4e->v5();
            }
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = x1->m0;
    m10.sub_108a490(&x1->m10);
    m40 = x2->m0;
    cw.on = true;
    m50.sub_108a490(&x2->m10);
    cw.on = false;
}
}

namespace at_108a6e0 {
struct C_108a6e0;
struct C_108a6e0_1;
struct C_108a6e0_2;
struct C_108a6e0 {
    C_108a6e0_1 f_108a6e0(C_108a6e0_2* x1);
    char _0[0x8];
    void* m8;
};
struct C_108a6e0_1 {
    void sub_108a700(void*, unsigned);
    C_108a6e0_1() {}
    C_108a6e0_1(const C_108a6e0_1&);
};
struct C_108a6e0_2 {
    unsigned m0;
};
C_108a6e0_1 C_108a6e0::f_108a6e0(C_108a6e0_2* x1) {
    C_108a6e0_1 result;
    result.sub_108a700(m8, x1->m0);
    return result;
}
}

namespace at_108be30 {
struct C_108be30;
struct C_108be30_1;
struct C_108be30_2;
struct C_108be30_3;
struct C_108be30_4;
struct C_108be30 {
    C_108be30_1 f_108be30(C_108be30_4* x1);
    char _0[0x8];
    C_108be30_2* m8;
};
struct C_108be30_1 {
    void sub_108be80();
    C_108be30_1() {}
    C_108be30_1(const C_108be30_1&);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_108be30_2 {
    void* m0;
    Owner* m8;
    C_108be30_3* m10;
};
struct C_108be30_3 {
    char _0[0x28];
    unsigned long m28;
};
struct C_108be30_4 {
    int m0;
};
C_108be30_1 C_108be30::f_108be30(C_108be30_4* x1) {
    C_108be30_1 result;
    C_108be30_2* x11_1 = m8;
    unsigned long x9_1 = (long)x1->m0;
    C_108be30_3* x10_1 = x11_1->m10;
    unsigned long x10_3 = (unsigned long)((unsigned long)((char*)x10_1->m28 + x9_1 * 56));
    void* x9_2 = x11_1->m0;
    Owner* x11_2 = x11_1->m8;
    result.m0 = x9_2;
    result.m8 = x11_2;
    if (x11_2) {
        x11_2->__add_shared();
    }
    result.m10 = x10_3;
    if (x9_2) {
        return result;
    }
    result.sub_108be80();
    return result;
}
}

namespace at_108be80 {
struct C_108be80 {
    void f_108be80();
    void* m0;
    Owner* m8;
    void* m10;
};
void C_108be80::f_108be80() {
    Owner* x20_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m10 = nullptr;
}
}

namespace at_108c140 {
struct C_108c140;
struct C_108c140_1;
struct C_108c140_2;
struct C_108c140_3;
struct C_108c140 {
    void f_108c140(C_108c140_3* x1);
    void* m0;
    Owner* m8;
};
struct C_108c140_1 {
    void* m0;
};
struct C_108c140_2 {
    void* m0;
    Owner* m8;
};
struct C_108c140_3 {
    char _0[0x78];
    C_108c140_2* m78;
};
C_108c140_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt3__112bad_weak_ptrD1Ev __asm__("_ZNSt3__112bad_weak_ptrD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVNSt3__112bad_weak_ptrE __asm__("_ZTVNSt3__112bad_weak_ptrE");
extern char data_1b51340;
void C_108c140::f_108c140(C_108c140_3* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_108c140_1* x0_6;
    void* x20_1;
    Owner* x20_2;
    C_108c140_2* x8_1;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = nullptr;
    m8 = nullptr;
    x8_1 = x1->m78;
    x0_1 = x8_1->m8;
    if (!x0_1) {
        goto L108c1c0;
    }
n1:;
    x20_1 = x8_1->m0;
    x0_2 = x0_1->lock();
    if (!x0_2) {
        goto L108c1c0;
    }
n2:;
    m0 = x20_1;
    x20_2 = m8;
    m8 = x0_2;
    if (x20_2) {
        goto L108c1a0;
    }
L108c194:;
    return;
L108c1a0:;
    x20_2->__release_shared();
    goto L108c194;
L108c1c0:;
    x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = ((char*)&lib__ZTVNSt3__112bad_weak_ptrE + 16);
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b51340, &lib__ZNSt3__112bad_weak_ptrD1Ev);
    cw.on = false;
}
}

namespace at_108dd10 {
struct C_108dd10;
struct C_108dd10_2;
struct C_108dd10_1;
struct C_108dd10_4;
struct C_108dd10_3;
struct C_108dd10 {
    void f_108dd10(C_108dd10_3* x1, void* x2, unsigned p3, void* x4);
    C_108dd10_1* m0;
    void* m8;
    unsigned char m10;
};
struct C_108dd10_2 {
    void sub_108e360(void*);
};
struct C_108dd10_1 {
    void* m0;
    void* m8;
    unsigned m10;
    char _14[0xc];
    C_108dd10_2 m20;
};
struct C_108dd10_4 {
};
struct C_108dd10_3 {
    char _0[0x10];
    C_108dd10_4 m10;
};
void C_108dd10::f_108dd10(C_108dd10_3* x1, void* x2, unsigned p3, void* x4) {
    C_108dd10_1* x0_2;
    C_108dd10_2* x0_3;
    void* x24_1;
    x24_1 = &x1->m10;
    x0_2 = (C_108dd10_1*)::operator new(80);
    m0 = x0_2;
    m8 = x24_1;
    x0_3 = &x0_2->m20;
    m10 = 0;
    x0_2->m10 = p3;
    {
    auto c2_ = [&]() INLINE {
        m0 = nullptr;
        ::operator delete(x0_2);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    x0_3->sub_108e360(x4);
    c2.on = false;
    }
    m10 = 1;
    x0_2->m0 = nullptr;
    x0_2->m8 = x2;
}
}

namespace at_108fcb0 {
struct C_108fcb0;
struct C_108fcb0_1;
struct C_108fcb0_2;
struct C_108fcb0_3;
struct C_108fcb0 {
    unsigned long f_108fcb0(C_108fcb0_3* x1);
    unsigned long m0;
    unsigned long m8;
};
struct C_108fcb0_1 {
    C_108fcb0_2* m0;
};
struct C_108fcb0_2 {
    C_108fcb0_2* m0;
    unsigned long m8;
    void* m10;
};
struct C_108fcb0_3 {
    unsigned long m0;
};
unsigned long C_108fcb0::f_108fcb0(C_108fcb0_3* x1) {
    unsigned long x0_1;
    unsigned long x10_1;
    unsigned long x10_2;
    unsigned long x11_4;
    unsigned long x11_6;
    C_108fcb0_1* x12_6;
    C_108fcb0_2* x12_7;
    unsigned long x13_1;
    unsigned long x13_2;
    unsigned long x8_1;
    unsigned long x9_1;
    unsigned long x9_4;
    unsigned long x9_6;
    x10_1 = m8;
    if (x10_1 == 0) {
        goto L108fd50;
    }
n1:;
    x8_1 = x1->m0;
    x9_1 = x8_1 >> 32;
    x11_4 = (((x8_1 & 536870911) << 3) + 8 ^ x9_1) * 0x9ddfea08eb382d69ul;
    x9_4 = (x11_4 ^ x9_1 ^ x11_4 >> 47) * 0x9ddfea08eb382d69ul;
    x9_6 = (x9_4 ^ x9_4 >> 47) * 0x9ddfea08eb382d69ul;
    x13_1 = x10_1 - 1;
    if ((x13_1 & x10_1) == 0) {
        goto L108fd88;
    }
n2:;
    if (x9_6 < x10_1) {
        goto L108fdd0;
    }
n3:;
    x11_6 = x9_6 - x9_6 / x10_1 * x10_1;
L108fd10:;
    x12_6 = *(C_108fcb0_1**)((char*)m0 + (x11_6 << 3));
    if (!x12_6) {
        goto L108fd58;
    }
n4:;
    x12_7 = x12_6->m0;
    if (!x12_7) {
        goto L108fd60;
    }
n5:;
    if ((x13_1 & x10_1) == 0) {
        goto L108fd90;
    }
L108fd28:;
    x13_2 = x12_7->m8;
    if (x13_2 != x9_6) {
        goto L108fd68;
    }
n7:;
    if ((unsigned long)x12_7->m10 == x8_1) {
        goto L108fdc8;
    }
L108fd40:;
    x12_7 = x12_7->m0;
    x0_1 = 0;
    if (x12_7) {
        goto L108fd28;
    }
L108fd4c:;
    return x0_1;
L108fd50:;
    return 0;
L108fd58:;
    return 0;
L108fd60:;
    return 0;
L108fd68:;
    if (x13_2 < x10_1) {
        goto L108fd78;
    }
n10:;
    x13_2 = x13_2 - x13_2 / x10_1 * x10_1;
L108fd78:;
    if (x13_2 == x11_6) {
        goto L108fd40;
    }
n11:;
    return 0;
L108fd88:;
    x11_6 = x9_6 & x13_1;
    goto L108fd10;
L108fd90:;
    x10_2 = x12_7->m8;
    if (x10_2 != x9_6 && (x10_2 & x13_1) != x11_6) {
        goto L108fdd8;
    }
n12:;
    if (x10_2 == x9_6 && (unsigned long)x12_7->m10 == x8_1) {
        goto L108fdc8;
    }
L108fdb8:;
    x12_7 = x12_7->m0;
    x0_1 = 0;
    if (x12_7) {
        goto L108fd90;
    }
    goto L108fd4c;
L108fdc8:;
    return (unsigned long)x12_7;
L108fdd0:;
    x11_6 = x9_6;
    goto L108fd10;
L108fdd8:;
    return 0;
}
}

namespace at_108fde0 {
struct C_108fde0;
struct C_108fde0_1;
struct C_108fde0_2;
struct C_108fde0 {
    void f_108fde0();
    void* m0;
    char _8[0x10];
    C_108fde0_2* m18;
    C_108fde0_1* m20;
    void* m28;
    unsigned long m30;
    void* m38;
    unsigned short m40;
};
struct C_108fde0_1 {
    C_108fde0_2* m0;
};
struct C_108fde0_2 {
    char _0[0x8];
    C_108fde0_1* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c4c6c0;
void C_108fde0::f_108fde0() {
    C_108fde0_1* x8_1 = m20;
    m0 = &data_1c4c6c0;
    C_108fde0_2* x9_3 = x8_1->m0;
    m18->m8 = x8_1;
    x8_1->m0 = m18;
    x9_3->m8 = (C_108fde0_1*)&m18;
    m18 = x9_3;
    C_108fde0_1* x8_2 = m20;
    m28 = nullptr;
    m30 = 0xfffffffffffffffful;
    m38 = nullptr;
    m40 = 256;
    C_108fde0_2* x11_5 = x8_2->m0;
    x9_3->m8 = x8_2;
    x8_2->m0 = m18;
    x11_5->m8 = (C_108fde0_1*)&m18;
    m18 = x11_5;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_108fe50 {
struct C_108fe50;
struct C_108fe50_1;
struct C_108fe50_2;
struct C_108fe50 {
    void f_108fe50();
    void* m0;
    char _8[0x10];
    C_108fe50_2* m18;
    C_108fe50_1* m20;
    void* m28;
    unsigned long m30;
    void* m38;
    unsigned short m40;
};
struct C_108fe50_1 {
    C_108fe50_2* m0;
};
struct C_108fe50_2 {
    char _0[0x8];
    C_108fe50_1* m8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c4c6c0;
void C_108fe50::f_108fe50() {
    m0 = &data_1c4c6c0;
    C_108fe50_1* x8_3 = m20;
    C_108fe50_2* x9_1 = x8_3->m0;
    m18->m8 = x8_3;
    x8_3->m0 = m18;
    x9_1->m8 = (C_108fe50_1*)&m18;
    m18 = x9_1;
    m28 = nullptr;
    m30 = 0xfffffffffffffffful;
    m38 = nullptr;
    m40 = 256;
    C_108fe50_1* x8_6 = m20;
    C_108fe50_2* x11_3 = x8_6->m0;
    x9_1->m8 = x8_6;
    x8_6->m0 = m18;
    x11_3->m8 = (C_108fe50_1*)&m18;
    m18 = x11_3;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_108fee0 {
struct C_108fee0;
struct C_108fee0_1;
struct C_108fee0_2;
struct C_108fee0 {
    void f_108fee0();
    char _0[0x18];
    C_108fee0_2* m18;
    C_108fee0_1* m20;
    void* m28;
    unsigned long m30;
    void* m38;
    unsigned short m40;
};
struct C_108fee0_1 {
    C_108fee0_2* m0;
};
struct C_108fee0_2 {
    char _0[0x8];
    C_108fee0_1* m8;
};
void C_108fee0::f_108fee0() {
    C_108fee0_1* x9_1 = m20;
    C_108fee0_2* x10_1 = x9_1->m0;
    m18->m8 = x9_1;
    x9_1->m0 = m18;
    x10_1->m8 = (C_108fee0_1*)&m18;
    m18 = x10_1;
    m28 = nullptr;
    m30 = 0xfffffffffffffffful;
    m40 = 256;
    C_108fee0_1* x8_5 = m20;
    m38 = nullptr;
    C_108fee0_2* x9_2 = x8_5->m0;
    x10_1->m8 = x8_5;
    x8_5->m0 = m18;
    x9_2->m8 = (C_108fee0_1*)&m18;
    m18 = x9_2;
}
}

}
// family 0x1084320 _ZN3per10at_10843209C_10843209f_1084320Ev
// family 0x10843a0 _ZN3per10at_10843a09f_10843a0EPvPNS0_11C_10843a0_2E
// family 0x10845e0 _ZN3per10at_10845e09f_10845e0Ev
// family 0x1085c30 _ZN3per10at_1085c309C_1085c309f_1085c30Ev
// family 0x1087860 _ZN3per10at_10878609f_1087860Ev
// family 0x10878b0 _ZN3per10at_10878b09f_10878b0Ev
// family 0x1087900 _ZN3per10at_10879009f_1087900Ev
// family 0x1087950 _ZN3per10at_10879509f_1087950Ev
// family 0x10879a0 _ZN3per10at_10879a09f_10879a0Ev
// family 0x10879f0 _ZN3per10at_10879f09f_10879f0Ev
// family 0x1087a40 _ZN3per10at_1087a409f_1087a40Ev
// family 0x1087a90 _ZN3per10at_1087a909f_1087a90Ev
// family 0x1087ae0 _ZN3per10at_1087ae09f_1087ae0Ev
// family 0x1087b30 _ZN3per10at_1087b309f_1087b30Ev
// family 0x1087b80 _ZN3per10at_1087b809f_1087b80Ev
// family 0x1087c40 _ZN3per10at_1087c409f_1087c40Ev
// family 0x1087d00 _ZN3per10at_1087d009f_1087d00Ev
// family 0x1087dd0 _ZN3per10at_1087dd09f_1087dd0Ev
// family 0x1087e80 _ZN3per10at_1087e809f_1087e80Ev
// family 0x1087f40 _ZN3per10at_1087f409f_1087f40Ev
// family 0x1088000 _ZN3per10at_10880009f_1088000Ev
// family 0x1088130 _ZN3per10at_10881309f_1088130Ev
// family 0x10881f0 _ZN3per10at_10881f09f_10881f0Ev
// family 0x1088310 _ZN3per10at_10883109f_1088310Ev
// family 0x10883d0 _ZN3per10at_10883d09f_10883d0EPv
// family 0x10884f0 _ZN3per10at_10884f09f_10884f0EPv
// family 0x1088520 _ZN3per10at_10885209f_1088520Ev
// family 0x1089340 _ZN3per10at_10893409f_1089340EPvPNS0_11C_1089340_6E
// family 0x108a0c0 _ZN3per10at_108a0c09C_108a0c09f_108a0c0EPNS0_11C_108a0c0_1E
// family 0x108a150 _ZN3per10at_108a1509C_108a1509f_108a150EPNS0_11C_108a150_1E
// family 0x108a5b0 _ZN3per10at_108a5b09C_108a5b09f_108a5b0EPNS0_11C_108a5b0_2EPNS0_11C_108a5b0_3E
// family 0x108a6e0 _ZN3per10at_108a6e09C_108a6e09f_108a6e0EPNS0_11C_108a6e0_2E
// family 0x108be30 _ZN3per10at_108be309C_108be309f_108be30EPNS0_11C_108be30_4E
// family 0x108be80 _ZN3per10at_108be809C_108be809f_108be80Ev
// family 0x108c140 _ZN3per10at_108c1409C_108c1409f_108c140EPNS0_11C_108c140_3E
// family 0x108dd10 _ZN3per10at_108dd109C_108dd109f_108dd10EPNS0_11C_108dd10_3EPvjS4_
// family 0x108fcb0 _ZN3per10at_108fcb09C_108fcb09f_108fcb0EPNS0_11C_108fcb0_3E
// family 0x108fde0 _ZN3per10at_108fde09C_108fde09f_108fde0Ev
// family 0x108fe50 _ZN3per10at_108fe509C_108fe509f_108fe50Ev
// family 0x108fee0 _ZN3per10at_108fee09C_108fee09f_108fee0Ev
