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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitY; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_de0b70 {
struct C_de0b70 {
    unsigned long f_de0b70();
    char _0[0x1b4];
    float m1b4;
};
unsigned long C_de0b70::f_de0b70() {
    return (unsigned long)!(m1b4 > 0.0f);
}
}

namespace at_de0b80 {
struct C_de0b80;
struct C_de0b80_1;
struct C_de0b80_2;
struct C_de0b80 {
    void f_de0b80(C_de0b80_1* x1);
    char _0[0x1c9];
    unsigned char m1c9;
};
struct C_de0b80_1 {
    char _0[0x1ba8];
    C_de0b80_2* m1ba8;
};
struct C_de0b80_2 {
    unsigned char m0;
};
void C_de0b80::f_de0b80(C_de0b80_1* x1) {
    if (x1->m1ba8->m0 != 0) {
        m1c9 = 1;
    }
}
}

namespace at_de1a40 {
struct C_de1a40;
struct C_de1a40_1;
struct C_de1a40 {
    unsigned f_de1a40();
    char _0[0x8];
    C_de1a40_1* m8;
};
struct C_de1a40_1 {
    char _0[0xca];
    unsigned char mca;
};
unsigned C_de1a40::f_de1a40() {
    return (m8->mca == 0 ? 0 : 30);
}
}

namespace at_de1a60 {
struct C_de1a60_3;
struct C_de1a60_2;
struct C_de1a60;
struct C_de1a60_1;
struct C_de1a60_3 {
};
struct C_de1a60_2 {
    void sub_0d285d0();
};
struct C_de1a60 {
    void f_de1a60();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_de1a60_2 m30;
    char _31[0x5f];
    C_de1a60_3 m90;
    char _91[0x1f];
    C_de1a60_1* mb0;
};
struct C_de1a60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b420;
extern char data_1c1eba8;
void C_de1a60::f_de1a60() {
    m0 = &data_1c1eba8;
    m8 = ((char*)&data_1c1eba8 + 168);
    void* x8_3 = &m90;
    C_de1a60_1* x0_1p = mb0;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m30.sub_0d285d0();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_de46d0 {
struct C_de46d0;
struct C_de46d0_1;
struct C_de46d0 {
    unsigned f_de46d0();
    char _0[0x8];
    C_de46d0_1* m8;
};
struct C_de46d0_1 {
    char _0[0xc1];
    unsigned char mc1;
};
unsigned C_de46d0::f_de46d0() {
    return (m8->mc1 == 0 ? 0 : 30);
}
}

namespace at_de46f0 {
struct C_de46f0_3;
struct C_de46f0_2;
struct C_de46f0;
struct C_de46f0_1;
struct C_de46f0_3 {
};
struct C_de46f0_2 {
    void sub_0d285d0();
};
struct C_de46f0 {
    void f_de46f0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_de46f0_2 m30;
    char _31[0x5f];
    C_de46f0_3 m90;
    char _91[0x1f];
    C_de46f0_1* mb0;
};
struct C_de46f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b420;
extern char data_1c1ed40;
void C_de46f0::f_de46f0() {
    m0 = &data_1c1ed40;
    m8 = ((char*)&data_1c1ed40 + 168);
    void* x8_3 = &m90;
    C_de46f0_1* x0_1p = mb0;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m30.sub_0d285d0();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_de5720 {
struct C_de5720;
struct C_de5720_1;
struct C_de5720 {
    unsigned f_de5720();
    char _0[0x8];
    C_de5720_1* m8;
};
struct C_de5720_1 {
    char _0[0x90];
    unsigned char m90;
};
unsigned C_de5720::f_de5720() {
    return (m8->m90 == 2 ? 30 : 0);
}
}

namespace at_de5740 {
struct C_de5740_2;
struct C_de5740;
struct C_de5740_3;
struct C_de5740_1;
struct C_de5740_2 {
    void sub_0d285d0();
};
struct C_de5740 {
    void f_de5740();
    C_de5740_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_de5740_2 m30;
};
struct C_de5740_3 {
};
struct C_de5740_1 {
    char _0[0xa8];
    C_de5740_3 ma8;
};
extern C_de5740_1 data_1c1b420;
extern C_de5740_1 data_1c1eed8;
void C_de5740::f_de5740() {
    m0 = &data_1c1eed8;
    m8 = &data_1c1eed8.ma8;
    m30.sub_0d285d0();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_de5980 {
struct C_de5980;
struct C_de5980_1;
struct C_de5980 {
    void* f_de5980(C_de5980_1* x1) noexcept;
    char _0[0x90];
    unsigned char m90;
};
struct C_de5980_1 {
    void* sub_0de5cf0(unsigned);
    char _0[0x1ad4];
    unsigned m1ad4;
    unsigned m1ad8;
    unsigned m1adc;
    unsigned m1ae0;
    unsigned m1ae4;
    unsigned m1ae8;
    unsigned m1aec;
    unsigned m1af0;
    char _1af4[0x40];
    unsigned m1b34;
};
void* C_de5980::f_de5980(C_de5980_1* x1) noexcept {
    unsigned x8_1 = x1->m1ad4;
    unsigned x1_1 = ((int)(x8_1 << 24) > 33554432 ? 0 : x8_1);
    m90 = x1_1;
    void* x0_2 = x1->sub_0de5cf0(x1_1);
    x1->m1b34 = 0;
    x1->m1ad4 = 0;
    x1->m1ad8 = 0;
    x1->m1aec = 0;
    x1->m1af0 = 0;
    x1->m1adc = 0;
    x1->m1ae0 = 0;
    x1->m1ae4 = 0;
    x1->m1ae8 = 0;
    return x0_2;
}
}

namespace at_de5bd0 {
struct C_de5bd0;
struct C_de5bd0_1;
struct C_de5bd0_2;
struct C_de5bd0_3;
struct C_de5bd0_4;
struct C_de5bd0 {
    void sub_0d38e70();
    unsigned sub_0d3e1d0();
    void f_de5bd0();
    char _0[0x3a8];
    C_de5bd0_4* m3a8;
    char _3b0[0x17dc];
    unsigned m1b8c;
};
struct C_de5bd0_1 {
    char _0[0x30];
    C_de5bd0_2* m30;
    char _38[0x8];
    C_de5bd0_3* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_de5bd0_2 {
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
struct C_de5bd0_3 {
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
struct C_de5bd0_4 {
    char _0[0x1e0];
    C_de5bd0_1* m1e0;
};
void C_de5bd0::f_de5bd0() {
    if ((sub_0d3e1d0() & 255) == 2 || (sub_0d3e1d0() & 255) == 4) {
        m1b8c = m1b8c | 2;
        sub_0d38e70();
    }
    C_de5bd0_1* x20_1 = m3a8->m1e0;
    if (x20_1->m91 == 0) {
        return;
    }
    C_de5bd0_2* x0_5 = x20_1->m30;
    x20_1->m91 = 0;
    x0_5->v21(0);
    C_de5bd0_3* x8_9 = x20_1->m40;
    void* x19_2 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_9, (Owner*)x19_2))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_de7150 {
struct C_de7150_0 {
    char _0[0x1b8c];
    unsigned char m1b8c;
};
bool f_de7150(void* x0, C_de7150_0* x1) {
    return (bool)((x1->m1b8c & 1) == 0 & 1);
}
}

namespace at_de7170 {
struct C_de7170_1;
struct C_de7170;
struct C_de7170_1 {
    void sub_0d28640();
};
struct C_de7170 {
    void f_de7170();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_de7170_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1f028;
void C_de7170::f_de7170() {
    m0 = &data_1c1f028;
    m8 = ((char*)&data_1c1f028 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_de75d0 {
struct C_de75d0;
struct C_de75d0_1;
struct C_de75d0 {
    unsigned long f_de75d0();
    char _0[0x8];
    C_de75d0_1* m8;
};
struct C_de75d0_1 {
    char _0[0x75];
    unsigned char m75;
};
unsigned long C_de75d0::f_de75d0() {
    return (unsigned long)(m8->m75 != 0);
}
}

namespace at_de75f0 {
struct C_de75f0_1;
struct C_de75f0;
struct C_de75f0_1 {
    void sub_0d28640();
};
struct C_de75f0 {
    void f_de75f0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_de75f0_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1f130;
void C_de75f0::f_de75f0() {
    m0 = &data_1c1f130;
    m8 = ((char*)&data_1c1f130 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_de7f60 {
struct C_de7f60_0 {
    void sub_0d347e0(unsigned) noexcept;
    void sub_0d38e70();
    char _0[0x1b8c];
    unsigned m1b8c;
};
void f_de7f60(void* x0, C_de7f60_0* x1) noexcept {
    x1->m1b8c = x1->m1b8c | 2;
    x1->sub_0d38e70();
    if (!((unsigned long)*(unsigned char*)((char*)x1 + 7052) >> 2 & 1)) {
        return;
    }
    x1->sub_0d347e0(0);
}
}

namespace at_de8be0 {
struct C_de8be0_1;
struct C_de8be0;
struct C_de8be0_1 {
    void sub_0d28640();
};
struct C_de8be0 {
    void f_de8be0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_de8be0_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1f238;
void C_de8be0::f_de8be0() {
    m0 = &data_1c1f238;
    m8 = ((char*)&data_1c1f238 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_de8ea0 {
struct C_de8ea0_0;
struct C_de8ea0_1;
struct C_de8ea0_0 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_de8ea0_1 {
    char _0[0x2d8];
    C_de8ea0_0* m2d8;
};
void f_de8ea0(void* x0, C_de8ea0_1* x1) {
    C_de8ea0_0* x8_1 = x1->m2d8;
    if (x8_1) {
        x8_1->m1c4 = 1;
    }
}
}

namespace at_de97f0 {
struct C_de97f0;
struct C_de97f0_1;
struct C_de97f0_2;
struct C_de97f0_3;
struct C_de97f0_4;
struct C_de97f0 {
    void f_de97f0(C_de97f0_4* x1);
    void* m0;
    void* m8;
};
struct C_de97f0_1 {
    void* m0;
};
struct C_de97f0_2 {
    void sub_0de9c90();
    C_de97f0_1* m0;
    Owner* m8;
};
struct C_de97f0_3 {
    void* m0;
    void* m8;
};
struct C_de97f0_4 {
    C_de97f0_1* m0;
    Owner* m8;
};
void lib_placedv_4(void*, void*) __asm__("placedv:4");
void C_de97f0::f_de97f0(C_de97f0_4* x1) {
    Owner* x19_1;
    C_de97f0_1* x8_1;
    void* x8_802;
    void* x9_6;
    C_de97f0_2 fr10;
    C_de97f0_3 fr0;
    x8_1 = x1->m0;
    if (x8_1) {
        x8_1 = (C_de97f0_1*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 48));
    }
    x19_1 = x1->m8;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c01_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr10.sub_0de9c90();
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    put<4>(&fr0, x1->m0);
    c12.on = false;
    }
    c01.on = false;
    }
    x8_802 = fr0.m0;
    x9_6 = fr0.m8;
    m0 = x8_802;
    m8 = x9_6;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_de9c20 {
struct C_de9c20 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_de9c20();
    void* m0;
};
extern char data_1c1f340;
void C_de9c20::f_de9c20() {
    m0 = &data_1c1f340;
    sub_0d8c980();
    sub_0c99e00();
}
}

namespace at_de9c50 {
struct C_de9c50 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_de9c50();
    void* m0;
};
extern char data_1c1f340;
void C_de9c50::f_de9c50() {
    m0 = &data_1c1f340;
    sub_0d8c980();
    sub_0c99e00();
    ::operator delete(this);
}
}

namespace at_dea2b0 {
struct Own;
struct C_dea2b0;
struct C_dea2b0_1;
struct C_dea2b0_2;
struct C_dea2b0_3;
struct C_dea2b0_4;
struct C_dea2b0 {
    void f_dea2b0(C_dea2b0_3* x1);
    char _0[0x8];
    C_dea2b0_1* m8;
    Owner* m10;
    C_dea2b0_2* m18;
};
struct C_dea2b0_1 {
    void sub_0fac040();
};
struct C_dea2b0_2 {
    virtual void v0();
    virtual void v1();
};
struct C_dea2b0_3 {
    char _0[0x1568];
    C_dea2b0_4* m1568;
};
struct C_dea2b0_4 {
    void sub_0ded260();
};
void C_dea2b0::f_dea2b0(C_dea2b0_3* x1) {
    C_dea2b0_1* x8_1 = m8;
    Owner* x21_1 = m10;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        x1->m1568->sub_0ded260();
        [&]() INLINE noexcept { m8->sub_0fac040(); }();
        m8 = nullptr;
        Owner* x20_2 = m10;
        m10 = nullptr;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    C_dea2b0_2* x0_1 = m18;
    m18 = nullptr;
    if (!x0_1) {
        return;
    }
    x0_1->v1();
}
}

namespace at_dea5f0 {
struct C_dea5f0;
struct C_dea5f0_1;
struct C_dea5f0_2;
struct C_dea5f0_3;
struct C_dea5f0_4;
struct C_dea5f0_5;
struct C_dea5f0_6;
struct C_dea5f0_7;
struct C_dea5f0_8;
struct C_dea5f0_9;
struct C_dea5f0_10;
struct C_dea5f0_11;
struct C_dea5f0 {
    void sub_0dea780(void*);
    void sub_0deae80(void*);
    void f_dea5f0(C_dea5f0_8* x1);
    char _0[0x19];
    unsigned char m19;
};
struct C_dea5f0_1 {
    void sub_0d66590(void*);
};
struct C_dea5f0_2 {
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
struct C_dea5f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_dea5f0_4 {
    void sub_0ded260();
    char _0[0x8];
    C_dea5f0_5* m8;
    char _10[0x68];
    C_dea5f0_9* m78;
};
struct C_dea5f0_5 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_dea5f0_10* m1d0;
};
struct C_dea5f0_6 {
    char _0[0x20];
    unsigned m20;
};
struct C_dea5f0_7 {
    char _0[0x8];
    C_dea5f0_1* m8;
    void* m10;
};
struct C_dea5f0_8 {
    void sub_0d3e390(unsigned, unsigned);
    char _0[0x1568];
    C_dea5f0_4* m1568;
    char _1570[0x61c];
    unsigned m1b8c;
    char _1b90[0x20];
    C_dea5f0_11* m1bb0;
};
struct C_dea5f0_9 {
    char _0[0x28];
    C_dea5f0_6* m28;
};
struct C_dea5f0_10 {
    C_dea5f0_2* m0;
    C_dea5f0_3* m8;
};
struct C_dea5f0_11 {
    char _0[0x8];
    C_dea5f0_7* m8;
};
void C_dea5f0::f_dea5f0(C_dea5f0_8* x1) {
    C_dea5f0_1* x0_10;
    C_dea5f0_2* x0_3;
    C_dea5f0_3* x0_5;
    C_dea5f0_3* x0_7;
    void* x1_5;
    C_dea5f0_4* x21_1;
    unsigned x8_1;
    C_dea5f0_5* x8_12;
    C_dea5f0_6* x8_17;
    C_dea5f0_5* x8_19;
    unsigned x8_23;
    C_dea5f0_7* x8_25;
    C_dea5f0_5* x8_7;
    x8_1 = m19;
    if (!(x8_1 >> 0 & 1)) {
        goto Ldea618;
    }
Ldea608:;
    return;
Ldea618:;
    if (x8_1 >> 2 & 1) {
        goto Ldea660;
    }
n2:;
    x1->m1b8c = x1->m1b8c & 0xfffffffd;
    [&]() INLINE noexcept { x1->sub_0d3e390(0, 0); }();
    if ((unsigned long)*(unsigned char*)((char*)x1 + 7052) >> 1 & 1) {
        goto Ldea65c;
    }
n3:;
    [&]() INLINE noexcept { x1->sub_0d3e390(1, 0); }();
Ldea65c:;
    x8_1 = m19;
Ldea660:;
    if (x8_1 >> 1 & 1) {
        goto Ldea6a8;
    }
n4:;
    x8_7 = x1->m1568->m8;
    if ((int)x8_7->m1c8 < 1) {
        goto Ldea6a8;
    }
n5:;
    x0_3 = x8_7->m1d0->m0;
    if (!x0_3 || !(x0_3->v10() >= 18.0f)) {
        goto Ldea6a8;
    }
n7:;
    [&]() INLINE noexcept { sub_0dea780(x1); }();
Ldea6a8:;
    if (m19 >> 1 & 1) {
        goto Ldea75c;
    }
n8:;
    x21_1 = x1->m1568;
    x8_12 = x21_1->m8;
    if ((int)x8_12->m1c8 < 2) {
        goto Ldea6e0;
    }
n9:;
    x0_5 = x8_12->m1d0->m8;
    if (x0_5 && x0_5->v5() >> 0 & 1) {
        goto Ldea608;
    }
Ldea6e0:;
    x8_17 = x21_1->m78->m28;
    if (x8_17 && x8_17->m20 != 0xffffffff) {
        goto Ldea608;
    }
Ldea6f8:;
    x8_19 = x21_1->m8;
    if ((int)x8_19->m1c8 < 2) {
        goto Ldea608;
    }
n14:;
    x0_7 = x8_19->m1d0->m8;
    if (!x0_7 || !(x0_7->v8(1) >> 0 & 1)) {
        goto Ldea608;
    }
n16:;
    x8_23 = m19;
    if (x8_23 >> 0 & 1) {
        goto Ldea608;
    }
n17:;
    if (x8_23 >> 2 & 1) {
        goto Ldea73c;
    }
n18:;
    x1->m1568->sub_0ded260();
Ldea73c:;
    x8_25 = x1->m1bb0->m8;
    x0_10 = x8_25->m8;
    x1_5 = x8_25->m10;
    [&]() INLINE noexcept { x0_10->sub_0d66590(x1_5); }();
    m19 = m19 | 1;
    goto Ldea608;
Ldea75c:;
    [&]() INLINE noexcept { sub_0deae80(x1); }();
    goto Ldea608;
}
}

namespace at_debdc0 {
struct C_debdc0_5;
struct C_debdc0;
struct C_debdc0_1;
struct C_debdc0_2;
struct C_debdc0_3;
struct C_debdc0_4;
struct C_debdc0_5 {
    void sub_0debf60();
};
struct C_debdc0 {
    void f_debdc0();
    char _0[0x8];
    void* m8;
    Owner* m10;
    void* m18;
    Owner* m20;
    void* m28;
    Owner* m30;
    C_debdc0_5 m38;
    char _39[0x27];
    C_debdc0_3* m60;
    C_debdc0_3* m68;
    char _70[0x8];
    C_debdc0_4* m78;
    C_debdc0_4* m80;
};
struct C_debdc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_debdc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_debdc0_3 {
    char _0[0x8];
    C_debdc0_1* m8;
};
struct C_debdc0_4 {
    char _0[0x8];
    C_debdc0_2* m8;
    char _10[0x8];
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_debdc0::f_debdc0() {
    Owner* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    C_debdc0_1* x20_4;
    C_debdc0_2* x20_5;
    C_debdc0_3* x21_1;
    C_debdc0_4* x21_2;
    C_debdc0_3* x22_1;
    C_debdc0_4* x22_2;
    x20_1 = m10;
    m8 = nullptr;
    m10 = nullptr;
    if (x20_1) {
        goto Ldebf1c;
    }
Ldebdf8:;
    x20_2 = m20;
    m18 = nullptr;
    m20 = nullptr;
    if (x20_2) {
        goto Ldebf38;
    }
Ldebe1c:;
    x20_3 = m30;
    m28 = nullptr;
    m30 = nullptr;
    if (x20_3) {
        goto n14;
    }
Ldebe28:;
    m38.sub_0debf60();
    x21_1 = m60;
    x22_1 = m68;
Ldebe34:;
    if (x22_1 == x21_1) {
        goto Ldebe80;
    }
Ldebe3c:;
    x20_4 = x22_1[-1].m8;
    x22_1 = x22_1 - 1;
    if (!x20_4 || __atomic_fetch_sub((unsigned long*)((char*)x20_4 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ldebe34;
    }
n8:;
    x20_4->v2();
    ((Owner*)x20_4)->__release_weak();
    if (x22_1 != x21_1) {
        goto Ldebe3c;
    }
Ldebe80:;
    m68 = x21_1;
    x21_2 = m78;
    x22_2 = m80;
Ldebe88:;
    if (x22_2 == x21_2) {
        goto Ldebed4;
    }
Ldebe90:;
    x20_5 = x22_2[-1].m8;
    x22_2 = x22_2 - 1;
    if (!x20_5 || __atomic_fetch_sub((unsigned long*)((char*)x20_5 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Ldebe88;
    }
n12:;
    x20_5->v2();
    ((Owner*)x20_5)->__release_weak();
    if (x22_2 != x21_2) {
        goto Ldebe90;
    }
Ldebed4:;
    m80 = x21_2;
    return;
n14:;
    x20_3->__release_shared();
    goto Ldebe28;
Ldebf1c:;
    x20_1->__release_shared();
    goto Ldebdf8;
Ldebf38:;
    x20_2->__release_shared();
    goto Ldebe1c;
}
}

namespace at_dec6e0 {
struct C_dec6e0_0 {
    void sub_0dec9d0(void*, void*);
    char _0[0x208];
};
void lib__ZNSt13runtime_errorC1EPKc(void*, void*) __asm__("_ZNSt13runtime_errorC1EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void f_dec6e0(void* x0, void* x1, void* x2) {
    C_dec6e0_0 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_0dec9d0(x1, x2);
    lib__ZNSt13runtime_errorC1EPKc(x0, &fr8);
}
}

namespace at_ded210 {
struct C_ded210;
struct C_ded210_1;
struct C_ded210 {
    unsigned sub_0decfa0(unsigned);
    void sub_0ded130(unsigned, unsigned, float);
    void f_ded210(unsigned long x1);
};
struct C_ded210_1 {
    float m0;
};
extern C_ded210_1 data_16afc44;
void C_ded210::f_ded210(unsigned long x1) {
    unsigned x0_1 = sub_0decfa0((unsigned)x1);
    if (x0_1 != 0xffffffff) {
        sub_0ded130(x0_1, 0, data_16afc44.m0);
        return;
    }
}
}

namespace at_ded430 {
struct C_ded430;
struct C_ded430_1;
struct C_ded430_2;
struct C_ded430_3;
struct C_ded430_4;
struct C_ded430_5;
struct C_ded430 {
    float f_ded430(unsigned p1);
    char _0[0x38];
    unsigned long m38;
    unsigned long m40;
};
struct C_ded430_1 {
    C_ded430_2* m0;
};
struct C_ded430_2 {
    C_ded430_2* m0;
    unsigned long m8;
    unsigned m10;
    char _14[0x1c];
    C_ded430_3* m30;
};
struct C_ded430_3 {
    C_ded430_4* m0;
};
struct C_ded430_4 {
    char _0[0x8];
    C_ded430_5* m8;
};
struct C_ded430_5 {
    char _0[0x8];
    float m8;
};
float C_ded430::f_ded430(unsigned p1) {
    float s0_1;
    unsigned long x10_1;
    unsigned long x10_2;
    C_ded430_1* x11_2;
    C_ded430_2* x11_3;
    unsigned long x12_1;
    unsigned long x12_2;
    unsigned long x8_1;
    unsigned long x9_2;
    x10_1 = m40;
    s0_1 = 0.0f;
    if (x10_1 == 0) {
        goto Lded4a0;
    }
n1:;
    x12_1 = x10_1 - 1;
    x8_1 = p1;
    if ((x12_1 & x10_1) == 0) {
        goto Lded4a4;
    }
n2:;
    x9_2 = x8_1;
    if (x10_1 > x8_1) {
        goto Lded460;
    }
n3:;
    x9_2 = x8_1 - x8_1 / x10_1 * x10_1;
Lded460:;
    x11_2 = *(C_ded430_1**)((char*)m38 + (x9_2 << 3));
    if (!x11_2) {
        goto Lded4a0;
    }
n4:;
    x11_3 = x11_2->m0;
    if (!x11_3) {
        goto Lded4a0;
    }
n5:;
    if ((x12_1 & x10_1) == 0) {
        goto Lded4d0;
    }
Lded478:;
    x12_2 = x11_3->m8;
    if (x12_2 != x8_1) {
        goto Lded4ac;
    }
n7:;
    if (x11_3->m10 != p1) {
        goto Lded4c4;
    }
Lded490:;
    s0_1 = x11_3->m30->m0->m8->m8;
Lded4a0:;
    return s0_1;
Lded4a4:;
    x9_2 = x12_1 & x8_1;
    goto Lded460;
Lded4ac:;
    if (x12_2 < x10_1) {
        goto Lded4bc;
    }
n9:;
    x12_2 = x12_2 - x12_2 / x10_1 * x10_1;
Lded4bc:;
    if (x12_2 != x9_2) {
        goto Lded4a0;
    }
Lded4c4:;
    x11_3 = x11_3->m0;
    if (x11_3) {
        goto Lded478;
    }
    goto Lded4a0;
Lded4d0:;
    x10_2 = x11_3->m8;
    if (x10_2 != x8_1 && (x10_2 & x12_1) != x9_2) {
        goto Lded4a0;
    }
n12:;
    if (x10_2 == x8_1 && x11_3->m10 == p1) {
        goto Lded490;
    }
Lded4f8:;
    x11_3 = x11_3->m0;
    if (x11_3) {
        goto Lded4d0;
    }
    goto Lded4a0;
}
}

namespace at_ded510 {
struct C_ded510;
struct C_ded510_1;
struct C_ded510_2;
struct C_ded510 {
    void f_ded510() noexcept;
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_ded510_2* m1d0;
};
struct C_ded510_1 {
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
struct C_ded510_2 {
    C_ded510_1* m0;
};
void C_ded510::f_ded510() noexcept {
    if ((int)m1c8 >= 1) {
        C_ded510_1* x0_1 = m1d0->m0;
        if (x0_1) {
            x0_1->v9();
        }
    }
}
}

namespace at_ded550 {
struct C_ded550;
struct C_ded550_1;
struct C_ded550_2;
struct C_ded550 {
    unsigned f_ded550() noexcept;
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_ded550_2* m1d0;
};
struct C_ded550_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_ded550_2 {
    C_ded550_1* m0;
};
unsigned C_ded550::f_ded550() noexcept {
    if ((int)m1c8 >= 1) {
        C_ded550_1* x0_1 = m1d0->m0;
        if (x0_1) {
            x0_1 = (C_ded550_1*)(x0_1->v5() & 1);
        }
        return (unsigned)(unsigned long)x0_1;
    }
    return 0;
}
}

namespace at_ded5a0 {
struct C_ded5a0_2;
struct C_ded5a0;
struct C_ded5a0_1;
struct C_ded5a0_2 {
    C_ded5a0_1* sub_0121590(unsigned, void*);
};
struct C_ded5a0 {
    void sub_0120a30(unsigned);
    void f_ded5a0(unsigned long x1, void* x2);
    char _0[0xf8];
    C_ded5a0_2 mf8;
};
struct C_ded5a0_1 {
    char _0[0x20];
    unsigned m20;
};
void C_ded5a0::f_ded5a0(unsigned long x1, void* x2) {
    unsigned x1_1;
    C_ded5a0_1* x0_2 = mf8.sub_0121590((unsigned)x1, x2);
    if (x0_2) {
        x1_1 = x0_2->m20;
    } else {
        x1_1 = 0xffffffff;
    }
    sub_0120a30(x1_1);
}
}

namespace at_ded900 {
struct C_ded900 {
    unsigned f_ded900();
    char _0[0x30];
    float m30;
    float m34;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
unsigned C_ded900::f_ded900() {
    float s1_1 = m34;
    if (s1_1 > 0.32499998807907104f) {
        unsigned long x8_4 = (long)(atan2f(m30, -s1_1) * 2147483648.0f / 3.1415927410125732f);
        if ((int)((unsigned)x8_4 == 2147483647 ? (unsigned)x8_4 + 0x80000001 : 2147483647 - (unsigned)x8_4) < 536870912) {
            return 1;
        }
    }
    return 0;
}
}

namespace at_dedde0 {
struct C_dedde0_1;
struct C_dedde0;
struct C_dedde0_2;
struct C_dedde0_1 {
    char _0[0x10];
    V4 m10;
};
struct C_dedde0 {
    V4 f_dedde0() noexcept;
    C_dedde0_2* m0;
    Owner* m8;
    char _10[0x10];
    C_dedde0_1 m20;
};
struct C_dedde0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_dedde0_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
V4 C_dedde0::f_dedde0() noexcept {
    C_dedde0_1* x20_3;
    C_dedde0_2* x8_1 = m0;
    Owner* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_dedde0_2* x20_2 = m0;
        Owner* x19_2 = m8;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x20_3 = &x20_2->mb0;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        x20_3 = &m20;
    }
    return vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitY, x20_3->m10);
}
}

namespace at_dee060 {
struct C_dee060_1;
struct C_dee060;
struct C_dee060_2;
struct C_dee060_3;
struct C_dee060_4;
struct C_dee060_5;
struct C_dee060_1 {
    void sub_0dee140();
};
struct C_dee060 {
    void f_dee060();
    char _0[0x30];
    Owner* m30;
    char _38[0x8];
    Owner* m40;
    C_dee060_1 m48;
    char _49[0x27];
    void* m70;
    void* m78;
    void* m80;
    char _88[0x8];
    C_dee060_2* m90;
    char _98[0x10];
    std::__1::recursive_mutex ma8;
    char _a9[0x1f];
    void* mc8;
    void* md0;
    void* md8;
    char _e0[0x8];
    C_dee060_3* me8;
    char _f0[0x10];
    std::__1::recursive_mutex m100;
    char _101[0x1f];
    void* m120;
    void* m128;
    void* m130;
    char _138[0x8];
    C_dee060_4* m140;
    char _148[0x10];
    std::__1::recursive_mutex m158;
    char _159[0x1f];
    void* m178;
    void* m180;
    void* m188;
    char _190[0x8];
    C_dee060_5* m198;
    char _1a0[0x10];
    std::__1::recursive_mutex m1b0;
};
struct C_dee060_2 {
    void sub_00b0b60();
};
struct C_dee060_3 {
    void sub_00b0b60();
};
struct C_dee060_4 {
    void sub_00b0b60();
};
struct C_dee060_5 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void C_dee060::f_dee060() {
    m178 = &data_1b59608;
    m1b0.~recursive_mutex();
    m198->sub_00b0b60();
    m178 = &data_1b59650;
    m180 = &data_1b59698;
    m188 = nullptr;
    m120 = &data_1b59608;
    m158.~recursive_mutex();
    m140->sub_00b0b60();
    m120 = &data_1b59650;
    m128 = &data_1b59698;
    m130 = nullptr;
    mc8 = &data_1b59608;
    m100.~recursive_mutex();
    me8->sub_00b0b60();
    mc8 = &data_1b59650;
    md0 = &data_1b59698;
    md8 = nullptr;
    m70 = &data_1b59608;
    ma8.~recursive_mutex();
    m90->sub_00b0b60();
    m70 = &data_1b59650;
    m78 = &data_1b59698;
    m80 = nullptr;
    m48.sub_0dee140();
    Owner* x0_10 = m40;
    if (x0_10) {
        x0_10->__release_weak();
    }
    Owner* x0_11 = m30;
    if (x0_11) {
        x0_11->__release_weak();
        return;
    }
}
}

namespace at_dee620 {
struct C_dee620 {
    void sub_0dee140() noexcept;
    void sub_0df1ce0(unsigned);
    void f_dee620();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    float m20;
};
void C_dee620::f_dee620() {
    auto cw_ = [&]() INLINE {
        sub_0dee140();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m20 = 1.0f;
    m0 = nullptr;
    m18 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    cw.on = true;
    sub_0df1ce0(64);
    cw.on = false;
}
}

namespace at_defd40 {
struct C_defd40;
struct C_defd40_1;
struct C_defd40 {
    void f_defd40();
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_defd40_1* m30;
    char _38[0x10];
    std::__1::recursive_mutex m48;
};
struct C_defd40_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c1f568;
void C_defd40::f_defd40() {
    m0 = &data_1c1f568;
    m10 = &data_1b59608;
    m48.~recursive_mutex();
    m30->sub_00b0b60();
    m10 = &data_1b59650;
    m18 = &data_1b59698;
    m20 = nullptr;
}
}

namespace at_defed0 {
struct C_defed0_2;
struct C_defed0;
struct C_defed0_1;
struct C_defed0_2 {
};
struct C_defed0 {
    void f_defed0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_defed0_1* m28;
    void* m30;
    unsigned long m38;
    C_defed0_2 m40;
};
struct C_defed0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1c1f5f8;
void C_defed0::f_defed0() {
    m0 = &data_1c1f5f8;
    m8 = &data_1b59608;
    m10 = &data_1b59698;
    m18 = &m8;
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
    m38 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m28->sub_00b0b60();
        m8 = &data_1b59650;
        m10 = &data_1b59698;
        m18 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m40);
    cw.on = false;
    m8 = &data_1b596b0;
}
}

}
// family 0x0de0b70 _ZN3per9at_de0b708C_de0b708f_de0b70Ev
// family 0x0de0b80 _ZN3per9at_de0b808C_de0b808f_de0b80EPNS0_10C_de0b80_1E
// family 0x0de1a40 _ZN3per9at_de1a408C_de1a408f_de1a40Ev
// family 0x0de1a60 _ZN3per9at_de1a608C_de1a608f_de1a60Ev
// family 0x0de46d0 _ZN3per9at_de46d08C_de46d08f_de46d0Ev
// family 0x0de46f0 _ZN3per9at_de46f08C_de46f08f_de46f0Ev
// family 0x0de5720 _ZN3per9at_de57208C_de57208f_de5720Ev
// family 0x0de5740 _ZN3per9at_de57408C_de57408f_de5740Ev
// family 0x0de5980 _ZN3per9at_de59808C_de59808f_de5980EPNS0_10C_de5980_1E
// family 0x0de5bd0 _ZN3per9at_de5bd08C_de5bd08f_de5bd0Ev
// family 0x0de7150 _ZN3per9at_de71508f_de7150EPvPNS0_10C_de7150_0E
// family 0x0de7170 _ZN3per9at_de71708C_de71708f_de7170Ev
// family 0x0de75d0 _ZN3per9at_de75d08C_de75d08f_de75d0Ev
// family 0x0de75f0 _ZN3per9at_de75f08C_de75f08f_de75f0Ev
// family 0x0de7f60 _ZN3per9at_de7f608f_de7f60EPvPNS0_10C_de7f60_0E
// family 0x0de8be0 _ZN3per9at_de8be08C_de8be08f_de8be0Ev
// family 0x0de8ea0 _ZN3per9at_de8ea08f_de8ea0EPvPNS0_10C_de8ea0_1E
// family 0x0de97f0 _ZN3per9at_de97f08C_de97f08f_de97f0EPNS0_10C_de97f0_4E
// family 0x0de9c20 _ZN3per9at_de9c208C_de9c208f_de9c20Ev
// family 0x0de9c50 _ZN3per9at_de9c508C_de9c508f_de9c50Ev
// family 0x0dea2b0 _ZN3per9at_dea2b08C_dea2b08f_dea2b0EPNS0_10C_dea2b0_3E
// family 0x0dea5f0 _ZN3per9at_dea5f08C_dea5f08f_dea5f0EPNS0_10C_dea5f0_8E
// family 0x0debdc0 _ZN3per9at_debdc08C_debdc08f_debdc0Ev
// family 0x0dec6e0 _ZN3per9at_dec6e08f_dec6e0EPvS1_S1_
// family 0x0ded210 _ZN3per9at_ded2108C_ded2108f_ded210Em
// family 0x0ded430 _ZN3per9at_ded4308C_ded4308f_ded430Ej
// family 0x0ded510 _ZN3per9at_ded5108C_ded5108f_ded510Ev
// family 0x0ded550 _ZN3per9at_ded5508C_ded5508f_ded550Ev
// family 0x0ded5a0 _ZN3per9at_ded5a08C_ded5a08f_ded5a0EmPv
// family 0x0ded900 _ZN3per9at_ded9008C_ded9008f_ded900Ev
// family 0x0dedde0 _ZN3per9at_dedde08C_dedde08f_dedde0Ev
// family 0x0dee060 _ZN3per9at_dee0608C_dee0608f_dee060Ev
// family 0x0dee620 _ZN3per9at_dee6208C_dee6208f_dee620Ev
// family 0x0defd40 _ZN3per9at_defd408C_defd408f_defd40Ev
// family 0x0defed0 _ZN3per9at_defed08C_defed08f_defed0Ev
