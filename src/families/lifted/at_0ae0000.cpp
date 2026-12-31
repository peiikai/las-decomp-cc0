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

namespace per {
namespace at_ae0760 {
struct C_ae0760_1;
struct C_ae0760;
struct C_ae0760_1 {
    void sub_0adfe80(unsigned);
};
struct C_ae0760 {
    void f_ae0760();
    char _0[0x1f0];
    C_ae0760_1 m1f0;
    char _1f1[0x1b5];
    unsigned short m3a6;
};
void C_ae0760::f_ae0760() {
    m3a6 = 0;
    m1f0.sub_0adfe80(1);
}
}

namespace at_ae0790 {
struct C_ae0790 {
    unsigned f_ae0790();
    char _0[0x1fd];
    unsigned char m1fd;
    char _1fe[0x1a8];
    unsigned char m3a6;
};
unsigned C_ae0790::f_ae0790() {
    if (m1fd != 0) {
        return m3a6 == 0;
    }
    return 0;
}
}

namespace at_ae07b0 {
struct C_ae07b0 {
    unsigned f_ae07b0();
    char _0[0x1fd];
    unsigned char m1fd;
    char _1fe[0x1a9];
    unsigned char m3a7;
};
unsigned C_ae07b0::f_ae07b0() {
    if (m1fd != 0) {
        return m3a7 == 0;
    }
    return 0;
}
}

namespace at_ae07d0 {
struct C_ae07d0 {
    unsigned f_ae07d0();
    char _0[0x1fd];
    unsigned char m1fd;
};
unsigned sub_0ae0200();
unsigned C_ae07d0::f_ae07d0() {
    if ((m1fd & 254) == 2) {
        return sub_0ae0200();
    }
    return 0;
}
}

namespace at_ae07f0 {
struct C_ae07f0 {
    unsigned f_ae07f0();
    char _0[0x1fd];
    unsigned char m1fd;
};
unsigned sub_0ae0040();
unsigned C_ae07f0::f_ae07f0() {
    if ((m1fd & 254) == 4) {
        return sub_0ae0040();
    }
    return 0;
}
}

namespace at_ae0f20 {
struct C_ae0f20_3;
struct C_ae0f20;
struct C_ae0f20_1;
struct C_ae0f20_2;
struct C_ae0f20_3 {
    void sub_0ae14c0(unsigned);
};
struct C_ae0f20 {
    void f_ae0f20();
    char _0[0x1f0];
    C_ae0f20_3 m1f0;
    char _1f1[0x1bf];
    float m3b0;
};
struct C_ae0f20_1 {
    float m0;
};
struct C_ae0f20_2 {
    float m0;
};
extern C_ae0f20_1 data_16afea8;
extern C_ae0f20_2 data_1cc6e88;
void C_ae0f20::f_ae0f20() {
    float s0_2 = data_1cc6e88.m0 + m3b0;
    float t2 = data_16afea8.m0;
    m3b0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m1f0.sub_0ae14c0(2);
}
}

namespace at_ae1150 {
struct C_ae1150_1;
struct C_ae1150_2;
struct C_ae1150;
struct C_ae1150_1 {
    void sub_0adb640();
};
struct C_ae1150_2 {
    void sub_0ae14c0(unsigned);
};
struct C_ae1150 {
    void f_ae1150();
    char _0[0x30];
    C_ae1150_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_ae1150_2 m1f0;
};
void C_ae1150::f_ae1150() {
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0ae14c0(3);
}
}

namespace at_ae11f0 {
struct C_ae11f0_3;
struct C_ae11f0;
struct C_ae11f0_1;
struct C_ae11f0_2;
struct C_ae11f0_3 {
    void sub_0ae14c0(unsigned);
};
struct C_ae11f0 {
    void f_ae11f0();
    char _0[0x1f0];
    C_ae11f0_3 m1f0;
    char _1f1[0x1bf];
    float m3b0;
};
struct C_ae11f0_1 {
    float m0;
};
struct C_ae11f0_2 {
    float m0;
};
extern C_ae11f0_1 data_16afde8;
extern C_ae11f0_2 data_1cc6e88;
void C_ae11f0::f_ae11f0() {
    float s0_2 = data_1cc6e88.m0 + m3b0;
    float t2 = data_16afde8.m0;
    m3b0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m1f0.sub_0ae14c0(4);
}
}

namespace at_ae13e0 {
struct C_ae13e0_1;
struct C_ae13e0_2;
struct C_ae13e0;
struct C_ae13e0_1 {
    void sub_0adb640();
};
struct C_ae13e0_2 {
    void sub_0ae14c0(unsigned);
};
struct C_ae13e0 {
    void f_ae13e0();
    char _0[0x30];
    C_ae13e0_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_ae13e0_2 m1f0;
};
void C_ae13e0::f_ae13e0() {
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0ae14c0(5);
}
}

namespace at_ae1480 {
struct C_ae1480_3;
struct C_ae1480;
struct C_ae1480_1;
struct C_ae1480_2;
struct C_ae1480_3 {
    void sub_0ae14c0(unsigned);
};
struct C_ae1480 {
    void f_ae1480();
    char _0[0x1f0];
    C_ae1480_3 m1f0;
    char _1f1[0x1bf];
    float m3b0;
};
struct C_ae1480_1 {
    float m0;
};
struct C_ae1480_2 {
    float m0;
};
extern C_ae1480_1 data_16afea8;
extern C_ae1480_2 data_1cc6e88;
void C_ae1480::f_ae1480() {
    float s0_2 = data_1cc6e88.m0 + m3b0;
    float t2 = data_16afea8.m0;
    m3b0 = s0_2;
    if (s0_2 < t2) {
        return;
    }
    m1f0.sub_0ae14c0(0);
}
}

namespace at_ae1860 {
struct C_ae1860 {
    unsigned long f_ae1860();
    char _0[0x1fd];
    unsigned char m1fd;
};
unsigned long C_ae1860::f_ae1860() {
    return (unsigned long)(m1fd == 1);
}
}

namespace at_ae1870 {
struct C_ae1870 {
    unsigned f_ae1870();
    char _0[0x1fd];
    unsigned char m1fd;
};
unsigned C_ae1870::f_ae1870() {
    return (unsigned long)(m1fd - 1 < 3u);
}
}

namespace at_ae1890 {
struct C_ae1890 {
    unsigned f_ae1890();
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0x1bf];
    unsigned char m1fd;
};
unsigned C_ae1890::f_ae1890() {
    if (m1fd == 2) {
        return m3d == 1;
    }
    return 0;
}
}

namespace at_ae18c0 {
struct C_ae18c0 {
    unsigned f_ae18c0();
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0x1bf];
    unsigned char m1fd;
};
unsigned C_ae18c0::f_ae18c0() {
    if (m1fd == 4) {
        return m3d == 1;
    }
    return 0;
}
}

namespace at_ae2190 {
struct C_ae2190 {
    void sub_001bdb0(void*);
    void f_ae2190(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x60];
    void* m358;
    unsigned char m360;
    char _361[0x7];
    void* m368;
    void* m370;
    char _378[0x8];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    void* m3a0;
    void* m3a8;
    unsigned short m3b0;
};
extern char data_1b53ce8;
extern char data_1bf8e38;
extern char data_1bf8f70;
void C_ae2190::f_ae2190(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bf8e38;
    m2b0 = &data_1bf8f70;
    m358 = &data_1b53ce8;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m360 = 0;
    m368 = nullptr;
    m370 = nullptr;
    m380 = nullptr;
    m388 = nullptr;
    m390 = nullptr;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = 0;
    ma4 = x8_7 | 4097;
}
}

namespace at_ae3470 {
struct C_ae3470;
struct C_ae3470_1;
struct C_ae3470 {
    void f_ae3470() noexcept;
    char _0[0x390];
    C_ae3470_1* m390;
    char _398[0x18];
    unsigned short m3b0;
};
struct C_ae3470_1 {
    void sub_0fb6b70();
    char _0[0x80];
    V4 m80;
};
void C_ae3470::f_ae3470() noexcept {
    m3b0 = 0;
    C_ae3470_1* x0_1 = m390;
    x0_1->m80 = vMix(x0_1->m80, vOne(0.0f), 0, 4, 2, 3);
    x0_1->sub_0fb6b70();
}
}

namespace at_ae3970 {
struct C_ae3970;
struct C_ae3970_1;
struct C_ae3970_2;
struct C_ae3970 {
    void f_ae3970() noexcept;
    char _0[0x3a0];
    C_ae3970_2* m3a0;
    char _3a8[0x8];
    unsigned short m3b0;
};
struct C_ae3970_1 {
    void* m0;
    unsigned long m8;
};
struct C_ae3970_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c4a9c;
void C_ae3970::f_ae3970() noexcept {
    C_ae3970_1 fr0;
    m3b0 = 257;
    C_ae3970_2* x0_1 = m3a0;
    fr0.m0 = &data_16c4a9c;
    fr0.m8 = 21;
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_ae39c0 {
struct C_ae39c0;
struct C_ae39c0_1;
struct C_ae39c0_2;
struct C_ae39c0 {
    void f_ae39c0() noexcept;
    char _0[0x3a0];
    C_ae39c0_2* m3a0;
    char _3a8[0x8];
    unsigned short m3b0;
};
struct C_ae39c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_ae39c0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16e6e14;
void C_ae39c0::f_ae39c0() noexcept {
    C_ae39c0_1 fr0;
    m3b0 = 256;
    C_ae39c0_2* x0_1 = m3a0;
    fr0.m0 = &data_16e6e14;
    fr0.m8 = 22;
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_ae4020 {
struct C_ae4020;
struct C_ae4020_2;
struct C_ae4020_3;
struct C_ae4020_1;
struct C_ae4020 {
    void f_ae4020(void* x1);
    void* m0;
    C_ae4020_1* m8;
};
struct C_ae4020_2 {
    void sub_001bdb0(void*);
    void* m0;
};
struct C_ae4020_3 {
};
struct C_ae4020_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_ae4020_2 m20;
    void* m28;
    C_ae4020_1* m30;
    char _38[0x8c];
    unsigned short mc4;
    char _c6[0x202];
    C_ae4020_3 m2c8;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_1bf8fe8;
extern char data_1bf9020;
void C_ae4020::f_ae4020(void* x1) {
    C_ae4020_1* x0_2;
    C_ae4020_1* x0_5;
    unsigned x8_5;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_ae4020_1*)::operator new(1120);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1bf8fe8;
    cw.on = true;
    x0_2->m20.sub_001bdb0(x1);
    cw.on = false;
    x0_2->m20.m0 = &data_1bf9020;
    (unsigned long)__builtin_memset(&x0_2->m2c8, 0, 407);
    x8_5 = x0_2->mc4;
    x0_5 = x0_2->m30;
    m0 = &x0_2->m20;
    m8 = x0_2;
    x0_2->mc4 = x8_5 | 4097;
    if (x0_5) {
        goto Lae4120;
    }
n1:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
Lae40d0:;
    ((Owner*)x0_2)->__release_shared();
Lae40e4:;
    return;
Lae4120:;
    if ((unsigned long)x0_5->m8 != 0xfffffffffffffffful) {
        goto Lae40e4;
    }
n3:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m28 = &x0_2->m20;
    x0_2->m30 = x0_2;
    ((Owner*)x0_5)->__release_weak();
    goto Lae40d0;
}
}

namespace at_ae4a70 {
struct C_ae4a70_0;
struct C_ae4a70_1;
struct C_ae4a70_0 {
    void* m0;
    Owner* m8;
};
struct C_ae4a70_1 {
    char _0[0x408];
    void* m408;
    Owner* m410;
    void* m418;
    Owner* m420;
};
void sub_00546c0(void*);
void sub_09b5280(void*);
void sub_0ae6770(void*, void*);
void sub_0ae6870(void*, void*);
void f_ae4a70(C_ae4a70_1* x0) {
    C_ae4a70_0 fr0;
    sub_0ae6770(&fr0, x0);
    void* x8_1 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__add_weak();
    }
    Owner* x0_2 = x0->m410;
    x0->m408 = x8_1;
    x0->m410 = x20_1;
    if (x0_2) {
        x0_2->__release_weak();
    }
    sub_09b5280(x20_1);
    sub_0ae6870(&fr0, x0);
    void* x8_2 = fr0.m0;
    Owner* x0_5 = fr0.m8;
    if (x0_5) {
        x0_5->__add_weak();
    }
    x0->m418 = x8_2;
    Owner* x8_3 = x0->m420;
    x0->m420 = x0_5;
    if (x8_3) {
        x8_3->__release_weak();
        x0_5 = fr0.m8;
    }
    sub_00546c0(x0_5);
}
}

namespace at_ae4b20 {
struct C_ae4b20 {
    void sub_001de40();
    void f_ae4b20();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    void* m2d8;
    Owner* m2e0;
    void* m2e8;
    Owner* m2f0;
    void* m2f8;
    Owner* m300;
    void* m308;
    Owner* m310;
    void* m318;
    Owner* m320;
    void* m328;
    Owner* m330;
    void* m338;
    Owner* m340;
    void* m348;
    Owner* m350;
    void* m358;
    Owner* m360;
    void* m368;
    Owner* m370;
    void* m378;
    Owner* m380;
    char _388[0x30];
    void* m3b8;
    Owner* m3c0;
    void* m3c8;
    Owner* m3d0;
    void* m3d8;
    Owner* m3e0;
    void* m3e8;
    Owner* m3f0;
    void* m3f8;
    Owner* m400;
};
void C_ae4b20::f_ae4b20() {
    Owner* x20_1 = m400;
    m3f8 = nullptr;
    m400 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3f0;
    m3e8 = nullptr;
    m3f0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m3e0;
    m3d8 = nullptr;
    m3e0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m3d0;
    m3c8 = nullptr;
    m3d0 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m3c0;
    m3b8 = nullptr;
    m3c0 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m300;
    m2f8 = nullptr;
    m300 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m310;
    m308 = nullptr;
    m310 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m320;
    m318 = nullptr;
    m320 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m330;
    m328 = nullptr;
    m330 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m340;
    m338 = nullptr;
    m340 = nullptr;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m350;
    m348 = nullptr;
    m350 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m360;
    m358 = nullptr;
    m360 = nullptr;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m370;
    m368 = nullptr;
    m370 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m380;
    m378 = nullptr;
    m380 = nullptr;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x20_18 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_18) {
        x20_18->__release_shared();
    }
    Owner* x20_19 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_19) {
        x20_19->__release_shared();
    }
    sub_001de40();
}
}

namespace at_ae5680 {
struct C_ae5680 {
    void sub_0ae56c0();
    void sub_0ae5d90();
    void sub_0ae60e0();
    void sub_0ae6210();
    void f_ae5680();
};
void C_ae5680::f_ae5680() {
    sub_0ae56c0();
    sub_0ae5d90();
    sub_0ae60e0();
    sub_0ae6210();
}
}

namespace at_ae60e0 {
struct C_ae60e0;
struct C_ae60e0_1;
struct C_ae60e0_2;
struct C_ae60e0_3;
struct C_ae60e0_4;
struct C_ae60e0_5;
struct C_ae60e0_6;
struct C_ae60e0 {
    bool sub_0ae63d0();
    bool sub_0ae64c0();
    void f_ae60e0();
    char _0[0x2a8];
    C_ae60e0_3* m2a8;
    void* m2b0;
    char _2b8[0x170];
    unsigned m428;
    unsigned m42c;
};
struct C_ae60e0_1 {
    V4 m0;
};
struct C_ae60e0_2 {
    V4 m0;
};
struct C_ae60e0_3 {
    char _0[0x148];
    C_ae60e0_4* m148;
};
struct C_ae60e0_4 {
    char _0[0x60];
    C_ae60e0_5* m60;
};
struct C_ae60e0_5 {
    char _0[0x10];
    C_ae60e0_6* m10;
};
struct C_ae60e0_6 {
    void sub_0fdde10(unsigned, unsigned, unsigned long);
};
void C_ae60e0::f_ae60e0() {
    C_ae60e0_1 fr10;
    C_ae60e0_2 fr0;
    C_ae60e0_3* x8_1 = m2a8;
    void* x20_1 = m2b0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        fr10.m0 = vMake(1.0f, 1.0f, 1.0f, 1.0f);
        fr0.m0 = vMake(0.5f, 0.5f, 0.5f, 1.0f);
        C_ae60e0_3* x21_2 = m2a8;
        unsigned x20_2 = m428;
        unsigned long x3_1 = (unsigned long)((unsigned long)(((sub_0ae63d0()) != 0 ? (char*)&fr0 : (char*)&fr10)));
        x21_2->m148->m60->m10->sub_0fdde10(x20_2, 0, x3_1);
        C_ae60e0_3* x21_3 = m2a8;
        unsigned x20_3 = m42c;
        unsigned long x3_2 = (unsigned long)((unsigned long)(((sub_0ae64c0()) != 0 ? (char*)&fr0 : (char*)&fr10)));
        x21_3->m148->m60->m10->sub_0fdde10(x20_3, 0, x3_2);
    }
}
}

namespace at_ae63d0 {
struct C_ae63d0_0;
struct C_ae63d0_1;
struct C_ae63d0_2;
struct C_ae63d0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
};
struct C_ae63d0_1 {
    char _0[0x6a0];
    C_ae63d0_0* m6a0;
};
struct C_ae63d0_2 {
    char _0[0x418];
    C_ae63d0_1* m418;
    Owner* m420;
    char _428[0x14];
    unsigned char m43c;
    unsigned char m43d;
};
void sub_00546c0(void*);
unsigned f_ae63d0(C_ae63d0_2* x0) {
    Owner* x0_2;
    C_ae63d0_0* x0_4;
    Owner* x19_1;
    unsigned x20_2;
    C_ae63d0_1* x20_3;
    if (x0->m43c == 0) {
        goto Lae640c;
    }
n1:;
    x20_2 = x0->m43d != 0;
Lae63f8:;
    return x20_2 & 1;
Lae640c:;
    x0_2 = x0->m420;
    if (!x0_2) {
        goto lock1z;
    }
n2:;
    x19_1 = x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x20_3 = x0->m418;
    goto n3;
lock1o:;
    x20_3 = nullptr;
n3:;
    if (!isAlive(Copy((const void*)x20_3, (Owner*)x19_1))) {
        goto Lae6480;
    }
Lae6460:;
    x0_4 = x20_3->m6a0;
    if (!x0_4) {
        goto Lae6480;
    }
n6:;
    x20_2 = x0_4->v7();
    goto Lae6484;
    x19_1 = nullptr;
Lae6480:;
    x20_2 = 0;
Lae6484:;
    sub_00546c0(x19_1);
    goto Lae63f8;
}
}

namespace at_ae64c0 {
struct C_ae64c0_0;
struct C_ae64c0_1;
struct C_ae64c0_2;
struct C_ae64c0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8();
};
struct C_ae64c0_1 {
    char _0[0x6a0];
    C_ae64c0_0* m6a0;
};
struct C_ae64c0_2 {
    char _0[0x418];
    C_ae64c0_1* m418;
    Owner* m420;
    char _428[0x14];
    unsigned char m43c;
    char _43d[0x1];
    unsigned char m43e;
};
void sub_00546c0(void*);
unsigned f_ae64c0(C_ae64c0_2* x0) {
    Owner* x0_2;
    C_ae64c0_0* x0_4;
    Owner* x19_1;
    unsigned x20_2;
    C_ae64c0_1* x20_3;
    if (x0->m43c == 0) {
        goto Lae64fc;
    }
n1:;
    x20_2 = x0->m43e != 0;
Lae64e8:;
    return x20_2 & 1;
Lae64fc:;
    x0_2 = x0->m420;
    if (!x0_2) {
        goto lock1z;
    }
n2:;
    x19_1 = x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x20_3 = x0->m418;
    goto n3;
lock1o:;
    x20_3 = nullptr;
n3:;
    if (!isAlive(Copy((const void*)x20_3, (Owner*)x19_1))) {
        goto Lae6570;
    }
Lae6550:;
    x0_4 = x20_3->m6a0;
    if (!x0_4) {
        goto Lae6570;
    }
n6:;
    x20_2 = x0_4->v8();
    goto Lae6574;
    x19_1 = nullptr;
Lae6570:;
    x20_2 = 0;
Lae6574:;
    sub_00546c0(x19_1);
    goto Lae64e8;
}
}

namespace at_ae65b0 {
struct C_ae65b0_0;
struct C_ae65b0_1;
struct C_ae65b0_2;
struct C_ae65b0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_ae65b0_1 {
    char _0[0x6a0];
    C_ae65b0_0* m6a0;
};
struct C_ae65b0_2 {
    char _0[0x418];
    C_ae65b0_1* m418;
    Owner* m420;
    char _428[0x14];
    unsigned char m43c;
};
void sub_00546c0(void*);
unsigned f_ae65b0(C_ae65b0_2* x0) {
    Owner* x0_2;
    C_ae65b0_0* x0_4;
    Owner* x19_1;
    unsigned x20_1;
    C_ae65b0_1* x20_3;
    if (x0->m43c == 0) {
        goto Lae65e0;
    }
n1:;
    x20_1 = 1;
Lae65cc:;
    return x20_1 & 1;
Lae65e0:;
    x0_2 = x0->m420;
    if (!x0_2) {
        goto lock1z;
    }
n2:;
    x19_1 = x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x20_3 = x0->m418;
    goto n3;
lock1o:;
    x20_3 = nullptr;
n3:;
    if (!isAlive(Copy((const void*)x20_3, (Owner*)x19_1))) {
        goto Lae6658;
    }
Lae6638:;
    x0_4 = x20_3->m6a0;
    if (!x0_4) {
        goto Lae6658;
    }
n6:;
    x20_1 = x0_4->v5();
    goto Lae665c;
    x19_1 = nullptr;
Lae6658:;
    x20_1 = 0;
Lae665c:;
    sub_00546c0(x19_1);
    goto Lae65cc;
}
}

namespace at_ae6690 {
struct C_ae6690_0;
struct C_ae6690_1;
struct C_ae6690_2;
struct C_ae6690_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_ae6690_1 {
    char _0[0x6a0];
    C_ae6690_0* m6a0;
};
struct C_ae6690_2 {
    char _0[0x418];
    C_ae6690_1* m418;
    Owner* m420;
    char _428[0x14];
    unsigned char m43c;
};
void sub_00546c0(void*);
unsigned f_ae6690(C_ae6690_2* x0) {
    Owner* x0_2;
    C_ae6690_0* x0_4;
    Owner* x19_1;
    unsigned x20_1;
    C_ae6690_1* x20_3;
    if (x0->m43c == 0) {
        goto Lae66c0;
    }
n1:;
    x20_1 = 1;
Lae66ac:;
    return x20_1 & 1;
Lae66c0:;
    x0_2 = x0->m420;
    if (!x0_2) {
        goto lock1z;
    }
n2:;
    x19_1 = x0_2->lock();
    goto lock1y;
lock1z:;
    x19_1 = nullptr;
lock1y:;
    if (!x19_1) {
        goto lock1o;
    }
lock1g:;
    x20_3 = x0->m418;
    goto n3;
lock1o:;
    x20_3 = nullptr;
n3:;
    if (!isAlive(Copy((const void*)x20_3, (Owner*)x19_1))) {
        goto Lae6738;
    }
Lae6718:;
    x0_4 = x20_3->m6a0;
    if (!x0_4) {
        goto Lae6738;
    }
n6:;
    x20_1 = x0_4->v6();
    goto Lae673c;
    x19_1 = nullptr;
Lae6738:;
    x20_1 = 0;
Lae673c:;
    sub_00546c0(x19_1);
    goto Lae66ac;
}
}

namespace at_ae73e0 {
struct C_ae73e0;
struct C_ae73e0_1;
struct C_ae73e0 {
    void f_ae73e0();
    char _0[0x2a8];
    C_ae73e0_1* m2a8;
    char _2b0[0x178];
    unsigned m428;
    unsigned m42c;
};
struct C_ae73e0_1 {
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
    virtual unsigned v23(void*);
};
extern char data_16c2a26;
extern char data_16d8f4d;
void C_ae73e0::f_ae73e0() {
    C_ae73e0_1* x0_1 = m2a8;
    if (x0_1) {
        m428 = x0_1->v23(&data_16d8f4d);
        m42c = m2a8->v23(&data_16c2a26);
    }
}
}

namespace at_ae7690 {
struct C_ae7690;
struct C_ae7690_1;
struct C_ae7690_2;
struct C_ae7690_3;
struct C_ae7690_4;
struct C_ae7690_5;
struct C_ae7690 {
    void f_ae7690();
    char _0[0x3c8];
    void* m3c8;
    C_ae7690* m3d0;
};
struct C_ae7690_1 {
    void sub_016bc80(void*);
    void sub_0ae7e80(void*, void*);
    void* m0;
    C_ae7690* m8;
    char _10[0x10];
    C_ae7690_5* m20;
    char _28[0x8];
};
struct C_ae7690_2 {
    void* m0;
    unsigned long m8;
};
struct C_ae7690_3 {
    void* m0;
    C_ae7690* m8;
    char _10[0x10];
    C_ae7690_4* m20;
    char _28[0x8];
};
struct C_ae7690_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ae7690_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_16de579;
extern char data_1bf9230;
void C_ae7690::f_ae7690() {
    C_ae7690_1 fr40;
    C_ae7690_2 fr30;
    C_ae7690_3 fr0;
    fr30.m0 = &data_16de579;
    fr30.m8 = 10;
    fr40.sub_0ae7e80(this, &fr30);
    void* x8_4 = fr40.m0;
    C_ae7690* x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    m3c8 = x8_4;
    C_ae7690* x20_1 = m3d0;
    m3d0 = x9_1;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    C_ae7690* x20_2 = fr40.m8;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    void* x8_7 = m3c8;
    if (x8_7) {
        fr0.m0 = &data_1bf9230;
        fr0.m20 = (C_ae7690_4*)&fr0;
        fr0.m8 = this;
        fr40.m20 = (C_ae7690_5*)&fr40;
        fr40.m0 = &data_1bf9230;
        fr40.m8 = this;
        fr40.sub_016bc80(((char*)x8_7 + 1024));
        C_ae7690_5* x0_3p = fr40.m20;
        if ((void*)&fr40 != (void*)x0_3p) {
            if (x0_3p) {
                x0_3p->v5();
            }
        } else {
            x0_3p->v4();
        }
        C_ae7690_4* x0_4p = fr0.m20;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
    }
}
}

namespace at_ae7d90 {
struct C_ae7d90_4;
struct C_ae7d90;
struct C_ae7d90_1;
struct C_ae7d90_2;
struct C_ae7d90_3;
struct C_ae7d90_5;
struct C_ae7d90_4 {
};
struct C_ae7d90 {
    void f_ae7d90();
    C_ae7d90_1* m0;
    C_ae7d90_4 m8;
    char _9[0x1f];
    C_ae7d90_5* m28;
};
struct C_ae7d90_1 {
    void sub_0fac040();
    char _0[0x3d8];
    void* m3d8;
    C_ae7d90_2* m3e0;
};
struct C_ae7d90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_ae7d90_3 {
    void sub_003d9f0(void*);
    void* m0;
    C_ae7d90_2* m8;
};
struct C_ae7d90_5 {
    char _0[0x58];
    unsigned char m58;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_ae7d90::f_ae7d90() {
    C_ae7d90_1* x20_1;
    C_ae7d90_2* x21_1;
    C_ae7d90_2* x21_2;
    void* x8_1;
    C_ae7d90_2* x9_1;
    C_ae7d90_3 fr0;
    x20_1 = m0;
    fr0.sub_003d9f0(&m8);
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x21_1 = x20_1->m3e0;
    x20_1->m3d8 = x8_1;
    x20_1->m3e0 = x9_1;
    if (x21_1) {
        goto n4;
    }
    goto tail1;
Lae7dd8:;
    if (!x20_1->m3d8) {
        goto Lae7e70;
    }
Lae7de0:;
    m28->m58 = 1;
Lae7dec:;
    return;
n4:;
    ((Owner*)x21_1)->__release_shared();
tail1:;
    x21_2 = fr0.m8;
    if (!x21_2 || __atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lae7dd8;
    }
n6:;
    x21_2->v2();
    ((Owner*)x21_2)->__release_weak();
    if (x20_1->m3d8) {
        goto Lae7de0;
    }
Lae7e70:;
    x20_1->sub_0fac040();
    goto Lae7dec;
}
}

namespace at_ae81c0 {
struct C_ae81c0;
struct C_ae81c0_1;
struct C_ae81c0_2;
struct C_ae81c0_3;
struct C_ae81c0_4;
struct C_ae81c0_5;
struct C_ae81c0_6;
struct C_ae81c0 {
    unsigned f_ae81c0(C_ae81c0_5* x1, C_ae81c0_6* x2);
    char _0[0x8];
    void* m8;
};
struct C_ae81c0_1 {
    void* m0;
};
struct C_ae81c0_2 {
    C_ae81c0_3* m0;
    void* m8;
};
struct C_ae81c0_3 {
    unsigned char m0;
};
struct C_ae81c0_4 {
    unsigned char m0;
};
struct C_ae81c0_5 {
    unsigned long m0;
};
struct C_ae81c0_6 {
    C_ae81c0_2* m0;
};
void sub_0ae8250(unsigned, void*);
extern C_ae81c0_4 data_16e6e2b;
extern char data_16e6e3a;
unsigned C_ae81c0::f_ae81c0(C_ae81c0_5* x1, C_ae81c0_6* x2) {
    C_ae81c0_2* x10_1 = x2->m0;
    C_ae81c0_3* x9_1 = x10_1->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x10_1->m8 != 15) {
        return 0;
    }
    unsigned long x0_2 = x1->m0;
    void* x8_2 = m8;
    C_ae81c0_4* x10_4 = &data_16e6e2b;
    C_ae81c0_1 fr8;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16e6e3a) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x8_2;
        sub_0ae8250((unsigned)x0_2, &fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_ae9940 {
struct C_ae9940_0;
struct C_ae9940_1;
struct C_ae9940_2;
struct C_ae9940_3;
struct C_ae9940_4;
struct C_ae9940_5;
struct C_ae9940_0 {
    char _0[0x58];
    void* m58;
};
struct C_ae9940_1 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_ae9940_2 {
    void* m0;
    Owner* m8;
};
struct C_ae9940_3 {
    void* m0;
    Owner* m8;
};
struct C_ae9940_4 {
    void* m0;
    unsigned long m8;
};
struct C_ae9940_5 {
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
    void* m8;
    void* m10;
    char _18[0x290];
    C_ae9940_1* m2a8;
    char _2b0[0x40];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0x2c];
    C_ae9940_0* m328;
};
void sub_0336290(void*);
void sub_0ae9e20(void*, void*, void*);
void sub_0aea870(void*);
void sub_0aeae60(void*, void*);
void sub_0aeb210(void*);
void sub_0cc4ac0(void*);
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16d45e3;
extern char data_16dc7b9;
void f_ae9940(C_ae9940_5* x0) {
    void* x0_10;
    void* x0_9;
    Owner* x19_1;
    void* x1_1;
    C_ae9940_0* x20_2;
    Owner* x21_1;
    void* x2_1;
    C_ae9940_1* x8_3;
    C_ae9940_2 fr20;
    C_ae9940_3 fr10;
    C_ae9940_4 fr0;
    x1_1 = x0->m8;
    x2_1 = x0->m10;
    sub_0ae9e20(&fr20, x1_1, x2_1);
    x19_1 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
    }
    sub_0336290(x19_1);
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0cc4ac0(x0);
    cw.on = false;
    cw.on = true;
    sub_0aea870(x0);
    cw.on = false;
    cw.on = true;
    sub_0aeae60(x0, &fr10);
    cw.on = false;
    cw.on = true;
    sub_0aeb210(x0);
    cw.on = false;
    x8_3 = x0->m2a8;
    x0->m2f0 = 0;
    x0->m2f4 = x8_3->m24;
    x0->m2f8 = x8_3->m28;
    cw.on = true;
    put<21>(&fr20, x0);
    cw.on = false;
    x21_1 = fr20.m8;
    if (x21_1) {
        x21_1->__release_shared();
    }
    cw.on = true;
    x0->v18();
    cw.on = false;
    x20_2 = x0->m328;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    x0_9 = x20_2->m58;
    if (x0_9) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        {
        auto c10_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_weak();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        sub_10d4ee0(x0_9, &fr20, &fr0);
        x0_10 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        sub_10d4410(x0_10, &fr20, &fr0);
        c10.on = false;
        }
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_aeb590 {
struct C_aeb590;
struct C_aeb590_1;
struct C_aeb590_2;
struct C_aeb590 {
    void f_aeb590(C_aeb590_2* x1);
    char _0[0x8];
    C_aeb590_1* m8;
};
struct C_aeb590_1 {
    char _0[0x348];
    unsigned char m348;
};
struct C_aeb590_2 {
    unsigned char m0;
};
void C_aeb590::f_aeb590(C_aeb590_2* x1) {
    C_aeb590_1* x8_1 = m8;
    x8_1->m348 = x1->m0 < 2;
}
}

namespace at_aeb6c0 {
struct C_aeb6c0;
struct C_aeb6c0_1;
struct C_aeb6c0 {
    bool f_aeb6c0(void* x1);
    C_aeb6c0_1* m0;
    Owner* m8;
};
struct C_aeb6c0_1 {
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
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual bool v41(void*);
};
bool C_aeb6c0::f_aeb6c0(void* x1) {
    Owner* x0_1;
    Owner* x0_2;
    C_aeb6c0_1* x0_3;
    bool x0_4;
    bool x20_2;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        auto cw_ = [&]() INLINE {
            x0_2->__release_shared();
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_4 = x0_3->v41(x1);
        cw.on = false;
        x20_2 = x0_4;
    } else {
        x20_2 = 0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
    return x20_2;
}
}

namespace at_aed360 {
struct C_aed360_1;
struct C_aed360;
struct C_aed360_1 {
    void sub_0aed460(unsigned);
};
struct C_aed360 {
    void sub_0aed3a0(unsigned);
    void f_aed360();
    char _0[0x2b0];
    C_aed360_1 m2b0;
    char _2b1[0x13f];
    unsigned char m3f0;
    unsigned char m3f1;
    char _3f2[0x6];
    unsigned m3f8;
    unsigned char m3fc;
};
void C_aed360::f_aed360() {
    unsigned x1_1 = m3f0;
    m3f1 = 0;
    sub_0aed3a0(x1_1);
    m3f8 = 0;
    m3fc = 0;
    m2b0.sub_0aed460(0);
}
}

namespace at_aed3a0 {
struct C_aed3a0;
struct C_aed3a0_1;
struct C_aed3a0_2;
struct C_aed3a0_3;
struct C_aed3a0_4;
struct C_aed3a0 {
    void sub_0aed620(unsigned, unsigned);
    void f_aed3a0(unsigned char p1);
    char _0[0x3d0];
    C_aed3a0_3* m3d0;
    char _3d8[0x18];
    unsigned char m3f0;
    unsigned char m3f1;
    unsigned char m3f2;
};
struct C_aed3a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_aed3a0_2 {
    void* m0;
    void* m8;
};
struct C_aed3a0_3 {
    char _0[0x58];
    C_aed3a0_4* m58;
};
struct C_aed3a0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16bba71;
extern char data_16dc7b9;
extern char data_16ea3a6;
void C_aed3a0::f_aed3a0(unsigned char p1) {
    C_aed3a0_1 fr10;
    C_aed3a0_2 fr0;
    sub_0aed620(p1 != 0, m3f2);
    if (m3f1 != 0 && m3f2 == 0) {
        C_aed3a0_3* x20_1 = m3d0;
        unsigned t2 = m3f0;
        fr0.m0 = (void*)(t2 == 0 ? (char*)&data_16bba71 : (char*)&data_16ea3a6);
        fr0.m8 = (void*)(unsigned long)(t2 != 0 ? 6 : 5);
        C_aed3a0_4* x0_1 = x20_1->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_aed3a0_4* x0_2 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
    }
    m3f2 = 0;
}
}

namespace at_aedbc0 {
struct C_aedbc0_2;
struct C_aedbc0;
struct C_aedbc0_1;
struct C_aedbc0_2 {
    void sub_0aedc10();
};
struct C_aedbc0 {
    void f_aedbc0();
    char _0[0x2b0];
    C_aedbc0_2 m2b0;
    char _2b1[0x147];
    float m3f8;
    unsigned char m3fc;
};
struct C_aedbc0_1 {
    float m0;
};
extern C_aedbc0_1 data_1cc6e88;
void C_aedbc0::f_aedbc0() {
    m2b0.sub_0aedc10();
    if (m3fc != 0) {
        float s0_2 = m3f8 - data_1cc6e88.m0;
        m3f8 = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
}
}

namespace at_aedd30 {
struct C_aedd30_0;
struct C_aedd30_1;
struct C_aedd30_2;
struct C_aedd30_3;
struct C_aedd30_0 {
    void* m0;
};
struct C_aedd30_1 {
    C_aedd30_3* m0;
};
struct C_aedd30_2 {
    unsigned m0;
};
struct C_aedd30_3 {
    char _0[0x1];
    unsigned char m1;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_aedd30_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_aedd30_1 data_1cc1198;
extern C_aedd30_2 data_1cc11a0;
unsigned f_aedd30() noexcept {
    C_aedd30_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc11a0.m0 <= 1) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc1198.m0->m1 >> 1 & 1;
}
}

namespace at_aeddc0 {
struct C_aeddc0_1;
struct C_aeddc0;
struct C_aeddc0_1 {
    void sub_0aed460(unsigned);
};
struct C_aeddc0 {
    void f_aeddc0();
    char _0[0x2b0];
    C_aeddc0_1 m2b0;
    char _2b1[0x13f];
    unsigned char m3f0;
    unsigned char m3f1;
};
unsigned sub_0aedd30();
void C_aeddc0::f_aeddc0() {
    if (sub_0aedd30() >> 0 & 1 && m3f0 == 0) {
        goto Laeddfc;
    }
Laedde0:;
    if (sub_0aedd30() >> 0 & 1 || m3f0 != 1) {
        goto Laede10;
    }
n4:;
    m3f0 = 0;
    goto Laede04;
Laeddfc:;
    m3f0 = 1;
Laede04:;
    m2b0.sub_0aed460(1);
Laede10:;
    m3f1 = 1;
}
}

namespace at_aede30 {
struct C_aede30 {
    void sub_0aed3a0(unsigned);
    void f_aede30();
    char _0[0x3f0];
    unsigned char m3f0;
};
void C_aede30::f_aede30() {
    sub_0aed3a0(m3f0);
}
}

namespace at_aede40 {
struct C_aede40_1;
struct C_aede40;
struct C_aede40_1 {
    void sub_0aed460(unsigned);
};
struct C_aede40 {
    void f_aede40();
    char _0[0x2b0];
    C_aede40_1 m2b0;
};
void C_aede40::f_aede40() {
    m2b0.sub_0aed460(0);
}
}

namespace at_aede50 {
struct C_aede50_0;
struct C_aede50_1;
struct C_aede50_2;
struct C_aede50_3;
struct C_aede50_0 {
    void* m0;
};
struct C_aede50_1 {
    C_aede50_3* m0;
};
struct C_aede50_2 {
    unsigned m0;
};
struct C_aede50_3 {
    char _0[0x1];
    unsigned char m1;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_aede50_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_aede50_1 data_1cc1198;
extern C_aede50_2 data_1cc11a0;
unsigned f_aede50() noexcept {
    C_aede50_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc11a0.m0 <= 1) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16d2cb5);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return data_1cc1198.m0->m1 & 1;
}
}

namespace at_aedee0 {
struct C_aedee0_0;
struct C_aedee0_1;
struct C_aedee0_2;
struct C_aedee0_3;
struct C_aedee0_0 {
    void* m0;
};
struct C_aedee0_1 {
    char _0[0x1];
    unsigned char m1;
};
struct C_aedee0_2 {
    C_aedee0_1* m0;
};
struct C_aedee0_3 {
    unsigned m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_aedee0_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16d2cb5;
extern char data_1b50ee0;
extern __attribute__((aligned(8))) C_aedee0_2 data_1cc1198;
extern C_aedee0_3 data_1cc11a0;
void f_aedee0() noexcept {
    C_aedee0_0* x0_2;
    C_aedee0_1* x8_4;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if ((int)data_1cc11a0.m0 <= 1) {
        x0_2 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_2, &data_16d2cb5);
        cw.on = false;
        x0_2->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_2, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    x8_4 = data_1cc1198.m0;
    x8_4->m1 = x8_4->m1 | 1;
}
}

namespace at_aeec30 {
struct C_aeec30_0;
struct C_aeec30_1;
struct C_aeec30_2;
struct C_aeec30_3;
struct C_aeec30_0 {
    char _0[0x3f8];
    float m3f8;
};
struct C_aeec30_1 {
    char _0[0x8];
    C_aeec30_0* m8;
    Owner* m10;
};
struct C_aeec30_2 {
    char _0[0x20];
    C_aeec30_3* m20;
    void* m28;
};
struct C_aeec30_3 {
    char _0[0xd];
    unsigned char md;
};
Two sub_00b3d40(unsigned, void*);
void sub_0aebda0(void*);
Two f_aeec30(C_aeec30_1* x0, void* x1, C_aeec30_2* x2) {
    Owner* x19_1;
    C_aeec30_0* x21_2;
    Two x21_3;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        if (!(x21_2->m3f8 <= 0.0f)) {
            x21_3.b = 0; x21_3.a = 1;
        } else {
            new ((void*)&x21_3) Two(sub_00b3d40(x2->m20->md, x2->m28));
        }
    }
    sub_0aebda0(x19_1);
    return x21_3;
}
}

}
// family 0x0ae0760 _ZN3per9at_ae07608C_ae07608f_ae0760Ev
// family 0x0ae0790 _ZN3per9at_ae07908C_ae07908f_ae0790Ev
// family 0x0ae07b0 _ZN3per9at_ae07b08C_ae07b08f_ae07b0Ev
// family 0x0ae07d0 _ZN3per9at_ae07d08C_ae07d08f_ae07d0Ev
// family 0x0ae07f0 _ZN3per9at_ae07f08C_ae07f08f_ae07f0Ev
// family 0x0ae0f20 _ZN3per9at_ae0f208C_ae0f208f_ae0f20Ev
// family 0x0ae1150 _ZN3per9at_ae11508C_ae11508f_ae1150Ev
// family 0x0ae11f0 _ZN3per9at_ae11f08C_ae11f08f_ae11f0Ev
// family 0x0ae13e0 _ZN3per9at_ae13e08C_ae13e08f_ae13e0Ev
// family 0x0ae1480 _ZN3per9at_ae14808C_ae14808f_ae1480Ev
// family 0x0ae1860 _ZN3per9at_ae18608C_ae18608f_ae1860Ev
// family 0x0ae1870 _ZN3per9at_ae18708C_ae18708f_ae1870Ev
// family 0x0ae1890 _ZN3per9at_ae18908C_ae18908f_ae1890Ev
// family 0x0ae18c0 _ZN3per9at_ae18c08C_ae18c08f_ae18c0Ev
// family 0x0ae2190 _ZN3per9at_ae21908C_ae21908f_ae2190EPv
// family 0x0ae3470 _ZN3per9at_ae34708C_ae34708f_ae3470Ev
// family 0x0ae3970 _ZN3per9at_ae39708C_ae39708f_ae3970Ev
// family 0x0ae39c0 _ZN3per9at_ae39c08C_ae39c08f_ae39c0Ev
// family 0x0ae4020 _ZN3per9at_ae40208C_ae40208f_ae4020EPv
// family 0x0ae4a70 _ZN3per9at_ae4a708f_ae4a70EPNS0_10C_ae4a70_1E
// family 0x0ae4b20 _ZN3per9at_ae4b208C_ae4b208f_ae4b20Ev
// family 0x0ae5680 _ZN3per9at_ae56808C_ae56808f_ae5680Ev
// family 0x0ae60e0 _ZN3per9at_ae60e08C_ae60e08f_ae60e0Ev
// family 0x0ae63d0 _ZN3per9at_ae63d08f_ae63d0EPNS0_10C_ae63d0_2E
// family 0x0ae64c0 _ZN3per9at_ae64c08f_ae64c0EPNS0_10C_ae64c0_2E
// family 0x0ae65b0 _ZN3per9at_ae65b08f_ae65b0EPNS0_10C_ae65b0_2E
// family 0x0ae6690 _ZN3per9at_ae66908f_ae6690EPNS0_10C_ae6690_2E
// family 0x0ae73e0 _ZN3per9at_ae73e08C_ae73e08f_ae73e0Ev
// family 0x0ae7690 _ZN3per9at_ae76908C_ae76908f_ae7690Ev
// family 0x0ae7d90 _ZN3per9at_ae7d908C_ae7d908f_ae7d90Ev
// family 0x0ae81c0 _ZN3per9at_ae81c08C_ae81c08f_ae81c0EPNS0_10C_ae81c0_5EPNS0_10C_ae81c0_6E
// family 0x0ae9940 _ZN3per9at_ae99408f_ae9940EPNS0_10C_ae9940_5E
// family 0x0aeb590 _ZN3per9at_aeb5908C_aeb5908f_aeb590EPNS0_10C_aeb590_2E
// family 0x0aeb6c0 _ZN3per9at_aeb6c08C_aeb6c08f_aeb6c0EPv
// family 0x0aed360 _ZN3per9at_aed3608C_aed3608f_aed360Ev
// family 0x0aed3a0 _ZN3per9at_aed3a08C_aed3a08f_aed3a0Eh
// family 0x0aedbc0 _ZN3per9at_aedbc08C_aedbc08f_aedbc0Ev
// family 0x0aedd30 _ZN3per9at_aedd308f_aedd30Ev
// family 0x0aeddc0 _ZN3per9at_aeddc08C_aeddc08f_aeddc0Ev
// family 0x0aede30 _ZN3per9at_aede308C_aede308f_aede30Ev
// family 0x0aede40 _ZN3per9at_aede408C_aede408f_aede40Ev
// family 0x0aede50 _ZN3per9at_aede508f_aede50Ev
// family 0x0aedee0 _ZN3per9at_aedee08f_aedee0Ev
// family 0x0aeec30 _ZN3per9at_aeec308f_aeec30EPNS0_10C_aeec30_1EPvPNS0_10C_aeec30_2E
