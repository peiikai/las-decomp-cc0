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
namespace at_ad07a0 {
struct C_ad07a0;
struct C_ad07a0_1;
struct C_ad07a0_2;
struct C_ad07a0 {
    unsigned f_ad07a0(C_ad07a0_2* x1);
    char _0[0x440];
    unsigned char m440;
};
struct C_ad07a0_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x5c];
    unsigned short ma0;
};
struct C_ad07a0_2 {
    C_ad07a0_1* m0;
    Owner* m8;
};
unsigned C_ad07a0::f_ad07a0(C_ad07a0_2* x1) {
    unsigned x0_3;
    Owner* x21_1;
    bool x22_1;
    C_ad07a0_1* x8_1;
    unsigned x8_4;
    x8_1 = x1->m0;
    x21_1 = x1->m8;
    if (!x21_1) {
        goto Lad07d4;
    }
n1:;
    x21_1->__add_shared();
Lad07d4:;
    x22_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x21_1) {
        goto Lad0868;
    }
Lad0800:;
    if (!x22_1) {
        goto Lad0884;
    }
Lad0804:;
    x8_4 = m440;
    if (x8_4 == 2) {
        goto Lad083c;
    }
n5:;
    if (x8_4 == 1) {
        goto Lad0850;
    }
n6:;
    if (x8_4 == 0 && x1->m0->ma0 == 77) {
        goto Lad0860;
    }
    goto Lad0884;
Lad083c:;
    if (x1->m0->ma0 == 79) {
        goto Lad0860;
    }
    goto Lad0884;
Lad0850:;
    if (x1->m0->ma0 != 78) {
        goto Lad0884;
    }
Lad0860:;
    x0_3 = 1;
    goto Lad0888;
Lad0868:;
    x21_1->__release_shared();
    goto Lad0800;
Lad0884:;
    x0_3 = 0;
Lad0888:;
    return x0_3;
}
}

namespace at_ad17f0 {
struct C_ad17f0_0;
struct C_ad17f0_1;
struct C_ad17f0_0 {
    char _0[0xffd];
    unsigned char mffd;
};
struct C_ad17f0_1 {
    char _0[0x448];
    C_ad17f0_0* m448;
    Owner* m450;
};
void sub_043eb30(void*);
unsigned f_ad17f0(C_ad17f0_1* x0) {
    Owner* x19_1;
    C_ad17f0_0* x20_2;
    unsigned x20_3;
    Owner* x0_1 = x0->m450;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m448;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = x20_2->mffd - 7 < 6u;
    }
    sub_043eb30(x19_1);
    return x20_3;
}
}

namespace at_ad3b40 {
struct C_ad3b40_4;
struct C_ad3b40;
struct C_ad3b40_1;
struct C_ad3b40_2;
struct C_ad3b40_3;
struct C_ad3b40_4 {
    void sub_0ad3db0(unsigned) noexcept;
};
struct C_ad3b40 {
    void sub_0ad3ca0() noexcept;
    void f_ad3b40() noexcept;
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x1e3];
    unsigned char m2a4;
    char _2a5[0xb];
    C_ad3b40_4 m2b0;
    char _2b1[0x24f];
    unsigned char m500;
    char _501[0x7];
    C_ad3b40_2* m508;
    char _510[0x8];
    C_ad3b40_1* m518;
    char _520[0x28];
    C_ad3b40_3* m548;
    void* m550;
};
struct C_ad3b40_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_ad3b40_2 {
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
struct C_ad3b40_3 {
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
void C_ad3b40::f_ad3b40() noexcept {
    C_ad3b40_1* x0_2;
    C_ad3b40_2* x0_3;
    C_ad3b40_3* x0_4;
    void* x20_1;
    unsigned x8_1;
    C_ad3b40_3* x8_10;
    unsigned char x8_2;
    bool x8_4;
    x8_1 = mc0;
    m500 = 0;
    if (x8_1 == 3) {
        x8_2 = mbc;
        m2a4 = x8_2;
    } else {
        x8_2 = m2a4;
    }
    m2a4 = ((x8_2 & 255) < 2 ? x8_2 : 2);
    sub_0ad3ca0();
    x0_2 = m518;
    x8_4 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_4 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
    x0_3 = m508;
    x0_3->v21(1);
    x8_10 = m548;
    x20_1 = m550;
    if (isAlive(Copy((const void*)x8_10, (Owner*)x20_1))) {
        x0_4 = m548;
        x0_4->v21(0);
    }
    m2b0.sub_0ad3db0(0);
}
}

namespace at_ad4320 {
struct C_ad4320;
struct C_ad4320_1;
struct C_ad4320_3;
struct C_ad4320_2;
struct C_ad4320 {
    C_ad4320_1 f_ad4320();
    char _0[0x8];
    C_ad4320_2* m8;
};
struct C_ad4320_1 {
    C_ad4320_1() {}
    C_ad4320_1(const C_ad4320_1&);
    void* m0;
};
struct C_ad4320_3 {
    void sub_0ad4370();
};
struct C_ad4320_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_ad4320_3 m2b0;
    char _2b1[0x24f];
    unsigned char m500;
};
C_ad4320_1 C_ad4320::f_ad4320() {
    C_ad4320_1 result;
    C_ad4320_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        x20_1->m2b0.sub_0ad4370();
        x20_1->m500 = 0;
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_ad4490 {
struct C_ad4490;
struct C_ad4490_1;
struct C_ad4490_2;
struct C_ad4490 {
    void f_ad4490();
    char _0[0x490];
    void* m490;
    Owner* m498;
    char _4a0[0x60];
    unsigned char m500;
    char _501[0x27];
    C_ad4490_1* m528;
};
struct C_ad4490_1 {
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
    virtual void v17(void*, float, float);
};
struct C_ad4490_2 {
    void* m0;
    Owner* m8;
};
void C_ad4490::f_ad4490() {
    C_ad4490_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_ad4490_2 fr0;
    x0_1 = m528;
    fr0.m0 = m490;
    x8_2 = m498;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m500 = 0;
}
}

namespace at_ad4680 {
struct C_ad4680_1;
struct C_ad4680;
struct C_ad4680_2;
struct C_ad4680_1 {
    void sub_0ad3db0(unsigned);
};
struct C_ad4680 {
    void f_ad4680();
    char _0[0x2b0];
    C_ad4680_1 m2b0;
    char _2b1[0x277];
    C_ad4680_2* m528;
};
struct C_ad4680_2 {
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
    virtual unsigned v23(unsigned);
};
void C_ad4680::f_ad4680() {
    if (m528->v23(0) >> 0 & 1) {
        m2b0.sub_0ad3db0(2);
        return;
    }
}
}

namespace at_ad47c0 {
struct C_ad47c0_1;
struct C_ad47c0;
struct C_ad47c0_1 {
    void sub_0ad3db0(unsigned);
};
struct C_ad47c0 {
    void f_ad47c0();
    char _0[0x2b0];
    C_ad47c0_1 m2b0;
    char _2b1[0x24f];
    unsigned char m500;
};
void C_ad47c0::f_ad47c0() {
    if (m500 != 0) {
        return;
    }
    m2b0.sub_0ad3db0(3);
}
}

namespace at_ad48d0 {
struct C_ad48d0_1;
struct C_ad48d0;
struct C_ad48d0_2;
struct C_ad48d0_1 {
    void sub_0ad3db0(unsigned);
};
struct C_ad48d0 {
    void f_ad48d0();
    char _0[0x2b0];
    C_ad48d0_1 m2b0;
    char _2b1[0x277];
    C_ad48d0_2* m528;
};
struct C_ad48d0_2 {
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
    virtual unsigned v23(unsigned);
};
void C_ad48d0::f_ad48d0() {
    if (m528->v23(0) >> 0 & 1) {
        m2b0.sub_0ad3db0(0);
        return;
    }
}
}

namespace at_ad4b10 {
struct C_ad4b10;
struct C_ad4b10_1;
struct C_ad4b10_2;
struct C_ad4b10_3;
struct C_ad4b10 {
    void f_ad4b10();
    char _0[0x508];
    C_ad4b10_2* m508;
    char _510[0x8];
    C_ad4b10_1* m518;
    char _520[0x28];
    C_ad4b10_3* m548;
    void* m550;
};
struct C_ad4b10_1 {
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
    char _8[0x38];
    unsigned m40;
};
struct C_ad4b10_2 {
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
struct C_ad4b10_3 {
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
void C_ad4b10::f_ad4b10() {
    C_ad4b10_1* x0_1 = m518;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_ad4b10_2* x0_2 = m508;
    x0_2->v21(0);
    C_ad4b10_3* x8_5 = m548;
    void* x20_1 = m550;
    if (!isAlive(Copy((const void*)x8_5, (Owner*)x20_1))) {
        return;
    }
    m548->v21(1);
}
}

namespace at_ad4e10 {
struct C_ad4e10;
struct C_ad4e10_1;
struct C_ad4e10_2;
struct C_ad4e10_3;
struct C_ad4e10 {
    void sub_0ad4e60(void*);
    void sub_0ad5030(void*);
    void f_ad4e10(C_ad4e10_1* x1);
    char _0[0x2bd];
    unsigned char m2bd;
};
struct C_ad4e10_1 {
    C_ad4e10_2* m0;
};
struct C_ad4e10_2 {
    char _0[0x158];
    C_ad4e10_3* m158;
};
struct C_ad4e10_3 {
    char _0[0x38];
    void* m38;
};
void C_ad4e10::f_ad4e10(C_ad4e10_1* x1) {
    if (m2bd == 5) {
        return;
    }
    sub_0ad4e60(x1->m0->m158->m38);
    sub_0ad5030(x1->m0);
}
}

namespace at_ad5da0 {
struct C_ad5da0_12;
struct C_ad5da0_6;
struct C_ad5da0_3;
struct C_ad5da0;
struct C_ad5da0_1;
struct C_ad5da0_2;
struct C_ad5da0_4;
struct C_ad5da0_5;
struct C_ad5da0_7;
struct C_ad5da0_8;
struct C_ad5da0_9;
struct C_ad5da0_10;
struct C_ad5da0_11;
struct C_ad5da0_12 {
    void sub_0058f20();
};
struct C_ad5da0_6 {
};
struct C_ad5da0_3 {
};
struct C_ad5da0 {
    void sub_001da50();
    void f_ad5da0();
    void* m0;
    char _8[0x2a8];
    void* m2b0;
    char _2b8[0x8];
    C_ad5da0_3 m2c0;
    char _2c1[0x1f];
    C_ad5da0_2* m2e0;
    char _2e8[0x2d0];
    C_ad5da0_4* m5b8;
    char _5c0[0x8];
    Owner* m5c8;
    char _5d0[0x8];
    C_ad5da0_5* m5d8;
    C_ad5da0_6 m5e0;
    char _5e1[0x1f];
    C_ad5da0_1* m600;
    char _608[0x10];
    C_ad5da0_7* m618;
    char _620[0x8];
    C_ad5da0_8* m628;
    char _630[0x8];
    C_ad5da0_9* m638;
    char _640[0x8];
    C_ad5da0_10* m648;
    char _650[0x8];
    Owner* m658;
    char _660[0x8];
    Owner* m668;
    char _670[0x8];
    Owner* m678;
    char _680[0x8];
    Owner* m688;
    char _690[0x18];
    C_ad5da0_11* m6a8;
    char _6b0[0x8];
    Owner* m6b8;
    char _6c0[0x10];
    C_ad5da0_12 m6d0;
};
struct C_ad5da0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ad5da0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_ad5da0_4 {
    void sub_0ad8ba0();
};
struct C_ad5da0_5 {
    void sub_0ad8ce0();
};
struct C_ad5da0_7 {
    void sub_00de550();
};
struct C_ad5da0_8 {
    void sub_00de550();
};
struct C_ad5da0_9 {
    void sub_00de550();
};
struct C_ad5da0_10 {
    void sub_00de550();
};
struct C_ad5da0_11 {
    void sub_0adaef0();
};
extern char data_1b52ef0;
extern char data_1bf8518;
void C_ad5da0::f_ad5da0() {
    m0 = &data_1bf8518;
    m6d0.sub_0058f20();
    Owner* x0_2 = m6b8;
    if (x0_2) {
        x0_2->__release_weak();
    }
    m6a8->sub_0adaef0();
    Owner* x20_1 = m688;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m678;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m668;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m658;
    if (x20_4) {
        x20_4->__release_shared();
    }
    m648->sub_00de550();
    m638->sub_00de550();
    m628->sub_00de550();
    m618->sub_00de550();
    C_ad5da0_1* x0_8p = m600;
    if ((void*)&m5e0 == (void*)x0_8p) {
        x0_8p->v4();
    } else {
        if (x0_8p) {
            x0_8p->v5();
        }
    }
    m5d8->sub_0ad8ce0();
    Owner* x20_5 = m5c8;
    if (x20_5) {
        x20_5->__release_shared();
    }
    m5b8->sub_0ad8ba0();
    C_ad5da0_2* x0_11p = m2e0;
    m2b0 = &data_1b52ef0;
    if ((void*)&m2c0 != (void*)x0_11p) {
        if (x0_11p) {
            x0_11p->v5();
        }
    } else {
        x0_11p->v4();
    }
    sub_001da50();
}
}

namespace at_ad7ed0 {
struct C_ad7ed0;
struct C_ad7ed0_1;
struct C_ad7ed0_2;
struct C_ad7ed0 {
    void sub_001de40();
    void f_ad7ed0();
    char _0[0x690];
    C_ad7ed0_1* m690;
    unsigned m698;
};
struct C_ad7ed0_1 {
    char _0[0x8];
    C_ad7ed0_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_ad7ed0_2 {
    void sub_10e98c0(unsigned);
};
void C_ad7ed0::f_ad7ed0() {
    C_ad7ed0_1* x8_1 = m690;
    if (x8_1 && m698 == x8_1->m130) {
        C_ad7ed0_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    sub_001de40();
}
}

namespace at_ad8550 {
struct C_ad8550_4;
struct C_ad8550;
struct C_ad8550_1;
struct C_ad8550_6;
struct C_ad8550_2;
struct C_ad8550_3;
struct C_ad8550_5;
struct C_ad8550_4 {
    void sub_0ad85e0();
};
struct C_ad8550 {
    void f_ad8550();
    char _0[0x2b0];
    C_ad8550_4 m2b0;
    char _2b1[0x34f];
    C_ad8550_1* m600;
    char _608[0x48];
    C_ad8550_5* m650;
    char _658[0x99];
    unsigned char m6f1;
};
struct C_ad8550_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_ad8550_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_ad8550_2 {
    char _0[0x26d];
    unsigned char m26d;
    char _26e[0x12];
    C_ad8550_6 m280;
};
struct C_ad8550_3 {
    void* m0;
};
struct C_ad8550_5 {
    char _0[0x148];
    C_ad8550_2* m148;
};
C_ad8550_3* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_ad8550::f_ad8550() {
    m2b0.sub_0ad85e0();
    C_ad8550_1* x0_2 = m600;
    if (x0_2) {
        x0_2->v6();
        C_ad8550_2* x8_4 = m650->m148;
        unsigned x9_1 = x8_4->m26d;
        x8_4->m26d = 1;
        if (x9_1 == 0) {
            itself(x8_4->m280).v6(0);
        }
        m6f1 = 0;
        return;
    }
    C_ad8550_3* x0_5 = lib___cxa_allocate_exception(8);
    x0_5->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_5, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_ad8c00 {
struct C_ad8c00;
struct C_ad8c00_1;
struct C_ad8c00_2;
struct C_ad8c00 {
    void sub_0053640(void*, void*, void*, void*, void*, void*);
    void f_ad8c00(C_ad8c00_2* x1, void* x2, void* x3, void* x4, void* x5);
    void* m0;
    void* m8;
};
struct C_ad8c00_1 {
    void* m0;
    Owner* m8;
};
struct C_ad8c00_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    Owner* m88;
};
void C_ad8c00::f_ad8c00(C_ad8c00_2* x1, void* x2, void* x3, void* x4, void* x5) {
    Owner* x19_1;
    C_ad8c00_1 fr0;
    if (!(x1->m40 >> 31 & 1)) {
        x19_1 = x1->m88;
        fr0.m0 = x1->m80;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
        }
        {
        auto c5_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c5_)> c5{c5_, true};
        sub_0053640(x1, x2, &fr0, x3, x4, x5);
        c5.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_ad9400 {
struct C_ad9400_2;
struct C_ad9400;
struct C_ad9400_1;
struct C_ad9400_2 {
    void sub_0ad8630(unsigned);
};
struct C_ad9400 {
    void f_ad9400();
    char _0[0x2b0];
    C_ad9400_2 m2b0;
    char _2b1[0x437];
    float m6e8;
};
struct C_ad9400_1 {
    float m0;
};
extern C_ad9400_1 data_1cc6e88;
void C_ad9400::f_ad9400() {
    float s0_2 = data_1cc6e88.m0 + m6e8;
    m6e8 = s0_2;
    if (s0_2 < 0.5f) {
        return;
    }
    m2b0.sub_0ad8630(2);
}
}

namespace at_ad9430 {
struct C_ad9430;
struct C_ad9430_1;
struct C_ad9430_2;
struct C_ad9430_3;
struct C_ad9430 {
    void f_ad9430();
    char _0[0x670];
    C_ad9430_1* m670;
    char _678[0x28];
    C_ad9430_3* m6a0;
};
struct C_ad9430_1 {
    char _0[0x150];
    C_ad9430_2* m150;
    char _158[0x8];
    unsigned char m160;
};
struct C_ad9430_2 {
    char _0[0x4];
    unsigned m4;
};
struct C_ad9430_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_ad9430::f_ad9430() {
    C_ad9430_1* x9_1 = m670;
    x9_1->m160 = 1;
    C_ad9430_2* x9_2 = x9_1->m150;
    if (x9_2) {
        x9_2->m4 = 1;
    }
    m6a0->v2();
}
}

namespace at_ad9460 {
struct C_ad9460_1;
struct C_ad9460;
struct C_ad9460_2;
struct C_ad9460_1 {
    void sub_0ad8630(unsigned);
};
struct C_ad9460 {
    void f_ad9460();
    char _0[0x2b0];
    C_ad9460_1 m2b0;
    char _2b1[0x3ef];
    C_ad9460_2* m6a0;
};
struct C_ad9460_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
void C_ad9460::f_ad9460() {
    m6a0->v3();
    if (m6a0->v4() >> 0 & 1) {
        m2b0.sub_0ad8630(3);
        return;
    }
}
}

namespace at_ad94c0 {
struct C_ad94c0;
struct C_ad94c0_1;
struct C_ad94c0_2;
struct C_ad94c0 {
    float sub_0adad30();
    void f_ad94c0();
    char _0[0x680];
    C_ad94c0_2* m680;
    char _688[0x60];
    unsigned m6e8;
    char _6ec[0x4];
    unsigned char m6f0;
};
struct C_ad94c0_1 {
    void* m0;
    void* m8;
};
struct C_ad94c0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16ba23f;
extern char data_16bd8bb;
void C_ad94c0::f_ad94c0() {
    C_ad94c0_1 fr0;
    m6e8 = 0;
    sub_0adad30();
    C_ad94c0_2* x0_1 = m680;
    unsigned t1 = m6f0;
    fr0.m0 = (void*)(t1 == 0 ? (char*)&data_16bd8bb : (char*)&data_16ba23f);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 21 : 27);
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_ad9540 {
struct C_ad9540_2;
struct C_ad9540;
struct C_ad9540_1;
struct C_ad9540_2 {
    void sub_0ad8630(unsigned);
};
struct C_ad9540 {
    void f_ad9540();
    char _0[0x2b0];
    C_ad9540_2 m2b0;
    char _2b1[0x437];
    float m6e8;
};
struct C_ad9540_1 {
    float m0;
};
extern C_ad9540_1 data_1cc6e88;
void C_ad9540::f_ad9540() {
    float s0_2 = data_1cc6e88.m0 + m6e8;
    m6e8 = s0_2;
    if (s0_2 < 1.5f) {
        return;
    }
    m2b0.sub_0ad8630(4);
}
}

namespace at_ad9570 {
struct C_ad9570_3;
struct C_ad9570_4;
struct C_ad9570;
struct C_ad9570_1;
struct C_ad9570_2;
struct C_ad9570_3 {
    float sub_0adc9a0(void*);
};
struct C_ad9570_4 {
};
struct C_ad9570 {
    void f_ad9570();
    char _0[0x5e0];
    C_ad9570_3 m5e0;
    char _5e1[0x9f];
    C_ad9570_2* m680;
    char _688[0x8];
    C_ad9570_4 m690;
    char _691[0x57];
    unsigned m6e8;
    char _6ec[0x4];
    unsigned char m6f0;
};
struct C_ad9570_1 {
    C_ad9570* m0;
    void* m8;
};
struct C_ad9570_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16c29f6;
extern char data_16cd06e;
void C_ad9570::f_ad9570() {
    C_ad9570_1 fr0;
    m6e8 = 0;
    fr0.m0 = this;
    m5e0.sub_0adc9a0(&fr0);
    C_ad9570_2* x0_2 = m680;
    unsigned t1 = m6f0;
    fr0.m0 = (C_ad9570*)(t1 == 0 ? (char*)&data_16c29f6 : (char*)&data_16cd06e);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 18 : 24);
    x0_2->sub_00aa9e0(&fr0, &m690, 1.0f, 1.0f);
}
}

namespace at_ad97d0 {
struct C_ad97d0_2;
struct C_ad97d0;
struct C_ad97d0_1;
struct C_ad97d0_2 {
    void sub_0ad8630(unsigned);
};
struct C_ad97d0 {
    void f_ad97d0();
    char _0[0x2b0];
    C_ad97d0_2 m2b0;
    char _2b1[0x437];
    float m6e8;
};
struct C_ad97d0_1 {
    float m0;
};
extern C_ad97d0_1 data_1cc6e88;
void C_ad97d0::f_ad97d0() {
    float s0_2 = data_1cc6e88.m0 + m6e8;
    m6e8 = s0_2;
    if (s0_2 < 2.0f) {
        return;
    }
    m2b0.sub_0ad8630(6);
}
}

namespace at_ad98b0 {
struct C_ad98b0_7;
struct C_ad98b0;
struct C_ad98b0_1;
struct C_ad98b0_8;
struct C_ad98b0_2;
struct C_ad98b0_5;
struct C_ad98b0_3;
struct C_ad98b0_4;
struct C_ad98b0_6;
struct C_ad98b0_7 {
    void sub_0ad8630(unsigned);
};
struct C_ad98b0 {
    void f_ad98b0();
    char _0[0x2b0];
    C_ad98b0_7 m2b0;
    char _2b1[0x30f];
    C_ad98b0_4* m5c0;
    char _5c8[0xe8];
    C_ad98b0_2* m6b0;
    Owner* m6b8;
    V4 m6c0;
    char _6d0[0x18];
    float m6e8;
    char _6ec[0x6];
    unsigned char m6f2;
};
struct C_ad98b0_1 {
    void sub_09b5280();
};
struct C_ad98b0_8 {
    void sub_09b6c20(unsigned);
};
struct C_ad98b0_2 {
    char _0[0x80];
    C_ad98b0_3* m80;
    char _88[0x268];
    C_ad98b0_8 m2f0;
};
struct C_ad98b0_5 {
    V4 m0;
};
struct C_ad98b0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ad98b0_5 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ad98b0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ad98b0_6 {
    float m0;
};
extern C_ad98b0_5 data_1cc6e10;
extern C_ad98b0_6 data_1cc6e88;
LOCAL void C_ad98b0::f_ad98b0() {
    V4 q0_4;
    V4 q1_3;
    float s0_1;
    float s0_3;
    float s1_1;
    Owner* x0_1;
    C_ad98b0_1* x20_1;
    C_ad98b0_2* x21_1;
    C_ad98b0_3* x21_2;
    C_ad98b0_4* x21_3;
    C_ad98b0_5* x22_1;
    s0_1 = data_1cc6e88.m0;
    s1_1 = m6e8;
    m6e8 = s0_1 + s1_1;
    x0_1 = m6b8;
    if (!x0_1) {
        goto lock2z;
    }
n1:;
    x20_1 = (C_ad98b0_1*)x0_1->lock();
    goto lock2y;
lock2z:;
    x20_1 = nullptr;
lock2y:;
    if (!x20_1) {
        goto lock2o;
    }
lock2g:;
    x21_1 = m6b0;
    goto n2;
lock2o:;
    x21_1 = nullptr;
n2:;
    if (!x21_1) {
        goto Lad995c;
    }
n3:;
    s0_3 = m6e8;
    if (!(s0_3 >= 0.30000001192092896f)) {
        goto Lad9960;
    }
n4:;
    if (m6f2 != 0) {
        goto Lad995c;
    }
n5:;
    x21_1->m2f0.sub_09b6c20(2);
    x21_2 = x21_1->m80;
    if (!x21_2) {
        goto Lad99a8;
    }
n6:;
    if (x21_2->me0 != 0) {
        goto Lad999c;
    }
Lad992c:;
    x22_1 = &x21_2->mb0;
Lad9930:;
    x21_3 = m5c0;
    if (x21_3->me0 != 0) {
        goto Lad9990;
    }
Lad993c:;
    q0_4 = x22_1->m0;
    q1_3 = x21_3->mb0;
    m6f2 = 1;
    m6c0 = vSub(q0_4, q1_3);
    goto Lad995c;
    x20_1 = nullptr;
Lad995c:;
    s0_3 = m6e8;
Lad9960:;
    if (s0_3 < 2.0f) {
        goto Lad9978;
    }
n9:;
    m2b0.sub_0ad8630(7);
Lad9978:;
    x20_1->sub_09b5280();
    return;
Lad9990:;
    [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
    goto Lad993c;
Lad999c:;
    [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
    goto Lad992c;
Lad99a8:;
    x22_1 = &data_1cc6e10;
    goto Lad9930;
}
}

namespace at_ad99c0 {
struct C_ad99c0_3;
struct C_ad99c0_4;
struct C_ad99c0;
struct C_ad99c0_1;
struct C_ad99c0_2;
struct C_ad99c0_3 {
    float sub_0ad8d40(void*);
};
struct C_ad99c0_4 {
};
struct C_ad99c0 {
    void f_ad99c0();
    char _0[0x5e0];
    C_ad99c0_3 m5e0;
    char _5e1[0x9f];
    C_ad99c0_2* m680;
    char _688[0x8];
    C_ad99c0_4 m690;
    char _691[0x5f];
    unsigned char m6f0;
};
struct C_ad99c0_1 {
    C_ad99c0* m0;
    void* m8;
};
struct C_ad99c0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16bba40;
extern char data_16d412b;
void C_ad99c0::f_ad99c0() {
    C_ad99c0_1 fr0;
    fr0.m0 = this;
    m5e0.sub_0ad8d40(&fr0);
    C_ad99c0_2* x0_2 = m680;
    unsigned t1 = m6f0;
    fr0.m0 = (C_ad99c0*)(t1 == 0 ? (char*)&data_16d412b : (char*)&data_16bba40);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 18 : 24);
    x0_2->sub_00aa9e0(&fr0, &m690, 1.0f, 1.0f);
}
}

namespace at_ad9cf0 {
struct C_ad9cf0_7;
struct C_ad9cf0;
struct C_ad9cf0_1;
struct C_ad9cf0_2;
struct C_ad9cf0_3;
struct C_ad9cf0_4;
struct C_ad9cf0_5;
struct C_ad9cf0_6;
struct C_ad9cf0_7 {
    void sub_0ad8630(unsigned);
};
struct C_ad9cf0 {
    void f_ad9cf0();
    char _0[0x2b0];
    C_ad9cf0_7 m2b0;
    char _2b1[0x30f];
    C_ad9cf0_4* m5c0;
    char _5c8[0xd8];
    C_ad9cf0_1* m6a0;
    char _6a8[0x8];
    C_ad9cf0_5* m6b0;
    Owner* m6b8;
    V4 m6c0;
};
struct C_ad9cf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4();
};
struct C_ad9cf0_2 {
    void sub_0fb6e00(void*);
};
struct C_ad9cf0_3 {
    void sub_09b5280() noexcept;
};
struct C_ad9cf0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ad9cf0_5 {
    char _0[0x80];
    C_ad9cf0_2* m80;
};
struct C_ad9cf0_6 {
    V4 m0;
};
void C_ad9cf0::f_ad9cf0() {
    C_ad9cf0_1* x0_1;
    Owner* x0_2;
    C_ad9cf0_2* x0_4;
    C_ad9cf0_1* x0_5;
    C_ad9cf0_3* x20_1;
    C_ad9cf0_4* x21_1;
    C_ad9cf0_5* x22_1;
    C_ad9cf0_6 fr0;
    x0_1 = m6a0;
    x0_1->v3();
    x0_2 = m6b8;
    if (x0_2) {
        x20_1 = (C_ad9cf0_3*)x0_2->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x22_1 = nullptr;
    } else {
        x22_1 = m6b0;
    }
    if (x22_1) {
        x21_1 = m5c0;
        if (x21_1->me0 != 0) {
            [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
        }
        fr0.m0 = vAdd(x21_1->mb0, m6c0);
        x0_4 = x22_1->m80;
        if (x0_4) {
            {
            auto c4_ = [&]() INLINE {
                x20_1->sub_09b5280();
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_4->sub_0fb6e00(&fr0);
            c4.on = false;
            }
        }
    }
    x0_5 = m6a0;
    if (x0_5->v4() >> 0 & 1) {
        m2b0.sub_0ad8630(9);
    }
    x20_1->sub_09b5280();
}
}

namespace at_ad9dd0 {
struct C_ad9dd0;
struct C_ad9dd0_1;
struct C_ad9dd0_2;
struct C_ad9dd0_3;
struct C_ad9dd0_4;
struct C_ad9dd0 {
    void f_ad9dd0();
    char _0[0x680];
    C_ad9dd0_4* m680;
    char _688[0x8];
    C_ad9dd0_2* m690;
    unsigned m698;
    char _69c[0x54];
    unsigned char m6f0;
};
struct C_ad9dd0_1 {
    void* m0;
    void* m8;
};
struct C_ad9dd0_2 {
    char _0[0x8];
    C_ad9dd0_3* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_ad9dd0_3 {
    float sub_10e98c0(unsigned);
};
struct C_ad9dd0_4 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16de2ff;
extern char data_16dfdde;
void C_ad9dd0::f_ad9dd0() {
    C_ad9dd0_1 fr0;
    C_ad9dd0_2* x8_1 = m690;
    if (x8_1 && m698 == x8_1->m130) {
        C_ad9dd0_3* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    C_ad9dd0_4* x0_2 = m680;
    unsigned t3 = m6f0;
    fr0.m0 = (void*)(t3 == 0 ? (char*)&data_16dfdde : (char*)&data_16de2ff);
    fr0.m8 = (void*)(unsigned long)(t3 == 0 ? 16 : 22);
    x0_2->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_ad9e80 {
struct C_ad9e80_2;
struct C_ad9e80;
struct C_ad9e80_1;
struct C_ad9e80_2 {
    void sub_0ad8630(unsigned);
};
struct C_ad9e80 {
    void f_ad9e80();
    char _0[0x2b0];
    C_ad9e80_2 m2b0;
    char _2b1[0x437];
    float m6e8;
};
struct C_ad9e80_1 {
    float m0;
};
extern C_ad9e80_1 data_1cc6e88;
void C_ad9e80::f_ad9e80() {
    float s0_2 = data_1cc6e88.m0 + m6e8;
    m6e8 = s0_2;
    if (s0_2 < 0.5f) {
        return;
    }
    m2b0.sub_0ad8630(10);
}
}

namespace at_ad9eb0 {
struct C_ad9eb0;
struct C_ad9eb0_1;
struct C_ad9eb0_2;
struct C_ad9eb0 {
    float sub_0adad30();
    void f_ad9eb0();
    char _0[0x680];
    C_ad9eb0_2* m680;
    char _688[0x60];
    unsigned m6e8;
    char _6ec[0x4];
    unsigned char m6f0;
    char _6f1[0x2];
    unsigned char m6f3;
};
struct C_ad9eb0_1 {
    void* m0;
    void* m8;
};
struct C_ad9eb0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16ba23f;
extern char data_16bd8bb;
void C_ad9eb0::f_ad9eb0() {
    C_ad9eb0_1 fr0;
    m6e8 = 0;
    m6f3 = 0;
    sub_0adad30();
    C_ad9eb0_2* x0_1 = m680;
    unsigned t1 = m6f0;
    fr0.m0 = (void*)(t1 == 0 ? (char*)&data_16bd8bb : (char*)&data_16ba23f);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 21 : 27);
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_ad9f30 {
struct C_ad9f30_5;
struct C_ad9f30;
struct C_ad9f30_1;
struct C_ad9f30_6;
struct C_ad9f30_2;
struct C_ad9f30_3;
struct C_ad9f30_4;
struct C_ad9f30_5 {
    void sub_0ad8630(unsigned);
};
struct C_ad9f30 {
    void f_ad9f30();
    char _0[0x2b0];
    C_ad9f30_5 m2b0;
    char _2b1[0x3ff];
    C_ad9f30_2* m6b0;
    Owner* m6b8;
    char _6c0[0x28];
    float m6e8;
    char _6ec[0x7];
    unsigned char m6f3;
};
struct C_ad9f30_1 {
    void sub_09b5280();
};
struct C_ad9f30_6 {
    void sub_09b6c20(unsigned);
};
struct C_ad9f30_2 {
    char _0[0x2f0];
    C_ad9f30_6 m2f0;
};
struct C_ad9f30_3 {
    float m0;
};
struct C_ad9f30_4 {
    float m0;
};
extern C_ad9f30_3 data_16b0008;
extern C_ad9f30_4 data_1cc6e88;
LOCAL void C_ad9f30::f_ad9f30() {
    float s0_3;
    Owner* x0_1;
    C_ad9f30_1* x0_2;
    C_ad9f30_1* x20_1;
    C_ad9f30_2* x8_2;
    m6e8 = data_1cc6e88.m0 + m6e8;
    x0_1 = m6b8;
    if (!x0_1) {
        goto Lad9fa4;
    }
n1:;
    x0_2 = (C_ad9f30_1*)x0_1->lock();
    x20_1 = x0_2;
    if (!x0_2) {
        goto Lad9fa8;
    }
n2:;
    x8_2 = m6b0;
    if (!x8_2) {
        goto Lad9fa8;
    }
n3:;
    s0_3 = m6e8;
    if (!(s0_3 >= data_16b0008.m0)) {
        goto Lad9fac;
    }
n4:;
    if (m6f3 != 0) {
        goto Lad9fa8;
    }
n5:;
    x8_2->m2f0.sub_09b6c20(3);
    m6f3 = 1;
    goto Lad9fa8;
Lad9fa4:;
    x20_1 = nullptr;
Lad9fa8:;
    s0_3 = m6e8;
Lad9fac:;
    if (s0_3 < 1.5f) {
        goto Lad9fc4;
    }
n6:;
    m2b0.sub_0ad8630(11);
Lad9fc4:;
    x20_1->sub_09b5280();
}
}

namespace at_ad9fe0 {
struct C_ad9fe0;
struct C_ad9fe0_1;
struct C_ad9fe0_2;
struct C_ad9fe0 {
    float sub_0ad8db0(float, float);
    void f_ad9fe0();
    char _0[0x680];
    C_ad9fe0_2* m680;
    char _688[0x60];
    unsigned m6e8;
    char _6ec[0x4];
    unsigned char m6f0;
};
struct C_ad9fe0_1 {
    void* m0;
    void* m8;
};
struct C_ad9fe0_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16d7417;
extern char data_16e505d;
void C_ad9fe0::f_ad9fe0() {
    C_ad9fe0_1 fr0;
    m6e8 = 0;
    sub_0ad8db0(5.0f, 5.0f);
    unsigned x8_1 = m6f0;
    C_ad9fe0_2* x0_1 = m680;
    fr0.m0 = (void*)(x8_1 == 0 ? (char*)&data_16e505d : (char*)&data_16d7417);
    fr0.m8 = (void*)(unsigned long)(x8_1 == 0 ? 23 : 29);
    x0_1->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_adad30 {
struct C_adad30;
struct C_adad30_1;
struct C_adad30_2;
struct C_adad30_3;
struct C_adad30_4;
struct C_adad30_5;
struct C_adad30_6;
struct C_adad30_7;
struct C_adad30_8;
struct C_adad30_9;
struct C_adad30_10;
struct C_adad30_11;
struct C_adad30_12;
struct C_adad30 {
    void f_adad30();
    char _0[0x610];
    C_adad30_1* m610;
    char _618[0x8];
    C_adad30_2* m620;
    char _628[0x8];
    C_adad30_3* m630;
    char _638[0x8];
    C_adad30_4* m640;
};
struct C_adad30_1 {
    char _0[0x280];
    C_adad30_5* m280;
};
struct C_adad30_2 {
    char _0[0x280];
    C_adad30_6* m280;
};
struct C_adad30_3 {
    char _0[0x280];
    C_adad30_7* m280;
};
struct C_adad30_4 {
    char _0[0x280];
    C_adad30_8* m280;
};
struct C_adad30_5 {
    char _0[0x38];
    C_adad30_9* m38;
};
struct C_adad30_6 {
    char _0[0x38];
    C_adad30_10* m38;
};
struct C_adad30_7 {
    char _0[0x38];
    C_adad30_11* m38;
};
struct C_adad30_8 {
    char _0[0x38];
    C_adad30_12* m38;
};
struct C_adad30_9 {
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
    virtual void v34(float);
    virtual void v35();
    virtual float v36(float);
};
struct C_adad30_10 {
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
    virtual void v34(float);
    virtual void v35();
    virtual float v36(float);
};
struct C_adad30_11 {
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
    virtual void v34(float);
    virtual void v35();
    virtual float v36(float);
};
struct C_adad30_12 {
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
    virtual void v34(float);
    virtual void v35();
    virtual float v36(float);
};
LOCAL void C_adad30::f_adad30() {
    [&]() INLINE noexcept { m610->m280->m38->v34(5.0f); }();
    [&]() INLINE noexcept { m610->m280->m38->v36(100.0f); }();
    [&]() INLINE noexcept { m620->m280->m38->v34(5.0f); }();
    [&]() INLINE noexcept { m620->m280->m38->v36(100.0f); }();
    [&]() INLINE noexcept { m630->m280->m38->v34(5.0f); }();
    [&]() INLINE noexcept { m630->m280->m38->v36(100.0f); }();
    [&]() INLINE noexcept { m640->m280->m38->v34(5.0f); }();
    [&]() INLINE noexcept { m640->m280->m38->v36(100.0f); }();
}
}

namespace at_adb350 {
struct C_adb350_1;
struct C_adb350_2;
struct C_adb350;
struct C_adb350_1 {
    void sub_0adb640();
};
struct C_adb350_2 {
    void sub_0adb480(unsigned);
};
struct C_adb350 {
    void f_adb350();
    char _0[0x30];
    C_adb350_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_adb350_2 m1f0;
};
void C_adb350::f_adb350() {
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0adb480(2);
}
}

namespace at_adb440 {
struct C_adb440_1;
struct C_adb440_2;
struct C_adb440;
struct C_adb440_1 {
    void sub_0adb640();
};
struct C_adb440_2 {
    void sub_0adb480(unsigned);
};
struct C_adb440 {
    void f_adb440();
    char _0[0x30];
    C_adb440_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_adb440_2 m1f0;
};
void C_adb440::f_adb440() {
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0adb480(0);
}
}

namespace at_adba70 {
struct C_adba70_1;
struct C_adba70;
struct C_adba70_1 {
    void sub_0adb480(unsigned);
};
struct C_adba70 {
    void f_adba70();
    char _0[0x1f0];
    C_adba70_1 m1f0;
};
void C_adba70::f_adba70() {
    m1f0.sub_0adb480(1);
}
}

namespace at_adba90 {
struct C_adba90 {
    unsigned long f_adba90();
    char _0[0x1fd];
    unsigned char m1fd;
};
unsigned long C_adba90::f_adba90() {
    return (unsigned long)(m1fd == 0);
}
}

namespace at_adc420 {
struct C_adc420;
struct C_adc420_1;
struct C_adc420_2;
struct C_adc420_3;
struct C_adc420_4;
struct C_adc420_5;
struct C_adc420 {
    void f_adc420();
    char _0[0x8];
    C_adc420_2* m8;
};
struct C_adc420_1 {
    void* m0;
    void* m8;
};
struct C_adc420_2 {
    char _0[0x680];
    C_adc420_5* m680;
    char _688[0x8];
    C_adc420_3* m690;
    char _698[0x58];
    unsigned char m6f0;
};
struct C_adc420_3 {
    char _0[0x8];
    C_adc420_4* m8;
    char _10[0x48];
    unsigned m58;
};
struct C_adc420_4 {
    float sub_10e98c0(unsigned);
};
struct C_adc420_5 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16de2ff;
extern char data_16dfdde;
void C_adc420::f_adc420() {
    C_adc420_1 fr0;
    C_adc420_2* x19_1 = m8;
    C_adc420_3* x8_1 = x19_1->m690;
    C_adc420_4* x0_1 = x8_1->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_1->m58);
    }
    C_adc420_5* x0_2 = x19_1->m680;
    unsigned t1 = x19_1->m6f0;
    fr0.m0 = (void*)(t1 == 0 ? (char*)&data_16dfdde : (char*)&data_16de2ff);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 16 : 22);
    x0_2->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
}
}

namespace at_adc530 {
struct C_adc530;
struct C_adc530_1;
struct C_adc530_4;
struct C_adc530_2;
struct C_adc530_3;
struct C_adc530 {
    void f_adc530();
    char _0[0x8];
    C_adc530_2* m8;
};
struct C_adc530_1 {
    void* m0;
    void* m8;
};
struct C_adc530_4 {
};
struct C_adc530_2 {
    char _0[0x680];
    C_adc530_3* m680;
    char _688[0x8];
    C_adc530_4 m690;
    char _691[0x5f];
    unsigned char m6f0;
};
struct C_adc530_3 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16d8f2b;
extern char data_16de316;
void C_adc530::f_adc530() {
    C_adc530_1 fr0;
    C_adc530_2* x11_1 = m8;
    C_adc530_3* x0_1 = x11_1->m680;
    unsigned t1 = x11_1->m6f0;
    fr0.m0 = (void*)(t1 == 0 ? (char*)&data_16d8f2b : (char*)&data_16de316);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 18 : 24);
    x0_1->sub_00aa9e0(&fr0, &x11_1->m690, 1.0f, 1.0f);
}
}

namespace at_adc630 {
struct C_adc630;
struct C_adc630_1;
struct C_adc630_4;
struct C_adc630_2;
struct C_adc630_3;
struct C_adc630 {
    void f_adc630();
    char _0[0x8];
    C_adc630_2* m8;
};
struct C_adc630_1 {
    void* m0;
    void* m8;
};
struct C_adc630_4 {
};
struct C_adc630_2 {
    char _0[0x680];
    C_adc630_3* m680;
    char _688[0x8];
    C_adc630_4 m690;
    char _691[0x5f];
    unsigned char m6f0;
};
struct C_adc630_3 {
    void sub_00aa9e0(void*, void*, float, float);
};
extern char data_16e5075;
extern char data_16e6dd6;
void C_adc630::f_adc630() {
    C_adc630_1 fr0;
    C_adc630_2* x11_1 = m8;
    C_adc630_3* x0_1 = x11_1->m680;
    unsigned t1 = x11_1->m6f0;
    fr0.m0 = (void*)(t1 == 0 ? (char*)&data_16e6dd6 : (char*)&data_16e5075);
    fr0.m8 = (void*)(unsigned long)(t1 == 0 ? 18 : 24);
    x0_1->sub_00aa9e0(&fr0, &x11_1->m690, 1.0f, 1.0f);
}
}

namespace at_ade2a0 {
struct C_ade2a0;
struct C_ade2a0_1;
struct C_ade2a0 {
    void sub_0ade330(void*);
    void f_ade2a0(void* x1, void* x2);
};
struct C_ade2a0_1 {
    void* m0;
    char _8[0x140];
    void* m148;
    char _150[0x120];
    void* m270;
    void* m278;
    void* m280;
    void* m288;
};
void sub_10b9b20(unsigned, void*, void*);
extern char data_1b5b6c0;
void C_ade2a0::f_ade2a0(void* x1, void* x2) {
    C_ade2a0_1* x0_2;
    x0_2 = (C_ade2a0_1*)::operator new(656);
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_10b9b20((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m0 = &data_1b5b6c0;
    x0_2->m148 = ((char*)&data_1b5b6c0 + 248);
    x0_2->m270 = nullptr;
    x0_2->m278 = nullptr;
    x0_2->m280 = nullptr;
    x0_2->m288 = nullptr;
    sub_0ade330(x0_2);
}
}

namespace at_ade7e0 {
struct C_ade7e0;
struct C_ade7e0_1;
struct C_ade7e0_2;
struct C_ade7e0_3;
struct C_ade7e0 {
    void f_ade7e0(C_ade7e0_2* x1);
    char _0[0x8];
    C_ade7e0_3* m8;
};
struct C_ade7e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_ade7e0_2 {
    void* m0;
    C_ade7e0_1* m8;
};
struct C_ade7e0_3 {
    char _0[0x6f1];
    unsigned char m6f1;
};
void C_ade7e0::f_ade7e0(C_ade7e0_2* x1) {
    C_ade7e0_1* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    m8->m6f1 = 1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_adeb80 {
struct C_adeb80;
struct C_adeb80_1;
struct C_adeb80_4;
struct C_adeb80_2;
struct C_adeb80_3;
struct C_adeb80 {
    void sub_0adec40(void*);
    void f_adeb80(void* x1, void* x2, unsigned p3);
};
struct C_adeb80_1 {
    C_adeb80_2* m0;
    char _8[0x140];
    void* m148;
    char _150[0x120];
    void* m270;
    void* m278;
    void* m280;
    void* m288;
    void* m290;
    void* m298;
    unsigned char m2a0;
};
struct C_adeb80_4 {
};
struct C_adeb80_2 {
    char _0[0xf8];
    C_adeb80_4 mf8;
};
struct C_adeb80_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void sub_10b9b20(unsigned, void*, void*);
extern C_adeb80_2 data_1c4fc00;
extern C_adeb80_3 data_1cc6e10;
void C_adeb80::f_adeb80(void* x1, void* x2, unsigned p3) {
    C_adeb80_1* x0_2;
    void* x10_2;
    void* x11_2;
    void* x8_4;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_adeb80_1*)::operator new(688);
    cw.on = true;
    sub_10b9b20((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m0 = &data_1c4fc00;
    x0_2->m2a0 = (p3 & 255) != 0;
    x0_2->m148 = &data_1c4fc00.mf8;
    x8_4 = data_1cc6e10.m0;
    x0_2->m278 = data_1cc6e10.m8;
    x10_2 = data_1cc6e10.m20;
    x0_2->m298 = data_1cc6e10.m28;
    x11_2 = data_1cc6e10.m10;
    x0_2->m288 = data_1cc6e10.m18;
    x0_2->m270 = x8_4;
    x0_2->m290 = x10_2;
    x0_2->m280 = x11_2;
    sub_0adec40(x0_2);
}
}

namespace at_adf310 {
struct C_adf310 {
    void f_adf310();
    char _0[0x3a0];
    float m3a0;
    unsigned short m3a4;
};
void C_adf310::f_adf310() {
    m3a0 = 1.0f;
    m3a4 = 0;
}
}

namespace at_adfb40 {
struct C_adfb40_1;
struct C_adfb40_2;
struct C_adfb40;
struct C_adfb40_1 {
    void sub_0adb640();
    void sub_0adb690(unsigned);
};
struct C_adfb40_2 {
    void sub_0adfe80(unsigned);
};
struct C_adfb40 {
    void f_adfb40();
    char _0[0x30];
    C_adfb40_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_adfb40_2 m1f0;
    char _1f1[0x1b3];
    unsigned char m3a4;
};
bool sub_0ae0200();
void C_adfb40::f_adfb40() {
    unsigned x8_2 = !sub_0ae0200();
    unsigned x8_3 = m3a4 | x8_2;
    m3a4 = x8_3;
    if (x8_3 != 0 && m3d == 1) {
        m30.sub_0adb690(2);
    }
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0adfe80(3);
}
}

namespace at_adfbc0 {
struct C_adfbc0;
struct C_adfbc0_1;
struct C_adfbc0_2;
struct C_adfbc0 {
    void f_adfbc0();
    char _0[0x1e0];
    C_adfbc0_1* m1e0;
};
struct C_adfbc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_adfbc0_2 {
    void* m0;
};
C_adfbc0_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_adfbc0::f_adfbc0() {
    C_adfbc0_1* x0_1 = m1e0;
    if (x0_1) {
        x0_1->v6();
        return;
    }
    C_adfbc0_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_adfc10 {
struct C_adfc10_1;
struct C_adfc10;
struct C_adfc10_1 {
    void sub_0adfe80(unsigned);
};
struct C_adfc10 {
    void f_adfc10();
    char _0[0x1f0];
    C_adfc10_1 m1f0;
    char _1f1[0x1b3];
    unsigned char m3a4;
};
bool sub_0ae0200();
void C_adfc10::f_adfc10() {
    unsigned x8_2 = !sub_0ae0200();
    unsigned x8_3 = m3a4 | x8_2;
    m3a4 = x8_3;
    if (x8_3 != 0) {
        m1f0.sub_0adfe80(1);
        return;
    }
}
}

namespace at_adfd60 {
struct C_adfd60_1;
struct C_adfd60_2;
struct C_adfd60;
struct C_adfd60_1 {
    void sub_0adb640();
    void sub_0adb690(unsigned);
};
struct C_adfd60_2 {
    void sub_0adfe80(unsigned);
};
struct C_adfd60 {
    void f_adfd60();
    char _0[0x30];
    C_adfd60_1 m30;
    char _31[0xc];
    unsigned char m3d;
    char _3e[0x1b2];
    C_adfd60_2 m1f0;
    char _1f1[0x1b4];
    unsigned char m3a5;
};
bool sub_0ae0040();
void C_adfd60::f_adfd60() {
    unsigned x8_2 = !sub_0ae0040();
    unsigned x8_3 = m3a5 | x8_2;
    m3a5 = x8_3;
    if (x8_3 != 0 && m3d == 1) {
        m30.sub_0adb690(2);
    }
    m30.sub_0adb640();
    if (m3d != 0) {
        return;
    }
    m1f0.sub_0adfe80(5);
}
}

namespace at_adfe30 {
struct C_adfe30_1;
struct C_adfe30;
struct C_adfe30_1 {
    void sub_0adfe80(unsigned);
};
struct C_adfe30 {
    void f_adfe30();
    char _0[0x1f0];
    C_adfe30_1 m1f0;
    char _1f1[0x1b4];
    unsigned char m3a5;
};
bool sub_0ae0040();
void C_adfe30::f_adfe30() {
    unsigned x8_2 = !sub_0ae0040();
    unsigned x8_3 = m3a5 | x8_2;
    m3a5 = x8_3;
    if (x8_3 != 0) {
        m1f0.sub_0adfe80(1);
        return;
    }
}
}

}
// family 0x0ad07a0 _ZN3per9at_ad07a08C_ad07a08f_ad07a0EPNS0_10C_ad07a0_2E
// family 0x0ad17f0 _ZN3per9at_ad17f08f_ad17f0EPNS0_10C_ad17f0_1E
// family 0x0ad3b40 _ZN3per9at_ad3b408C_ad3b408f_ad3b40Ev
// family 0x0ad4320 _ZN3per9at_ad43208C_ad43208f_ad4320Ev
// family 0x0ad4490 _ZN3per9at_ad44908C_ad44908f_ad4490Ev
// family 0x0ad4680 _ZN3per9at_ad46808C_ad46808f_ad4680Ev
// family 0x0ad47c0 _ZN3per9at_ad47c08C_ad47c08f_ad47c0Ev
// family 0x0ad48d0 _ZN3per9at_ad48d08C_ad48d08f_ad48d0Ev
// family 0x0ad4b10 _ZN3per9at_ad4b108C_ad4b108f_ad4b10Ev
// family 0x0ad4e10 _ZN3per9at_ad4e108C_ad4e108f_ad4e10EPNS0_10C_ad4e10_1E
// family 0x0ad5da0 _ZN3per9at_ad5da08C_ad5da08f_ad5da0Ev
// family 0x0ad7ed0 _ZN3per9at_ad7ed08C_ad7ed08f_ad7ed0Ev
// family 0x0ad8550 _ZN3per9at_ad85508C_ad85508f_ad8550Ev
// family 0x0ad8c00 _ZN3per9at_ad8c008C_ad8c008f_ad8c00EPNS0_10C_ad8c00_2EPvS4_S4_S4_
// family 0x0ad9400 _ZN3per9at_ad94008C_ad94008f_ad9400Ev
// family 0x0ad9430 _ZN3per9at_ad94308C_ad94308f_ad9430Ev
// family 0x0ad9460 _ZN3per9at_ad94608C_ad94608f_ad9460Ev
// family 0x0ad94c0 _ZN3per9at_ad94c08C_ad94c08f_ad94c0Ev
// family 0x0ad9540 _ZN3per9at_ad95408C_ad95408f_ad9540Ev
// family 0x0ad9570 _ZN3per9at_ad95708C_ad95708f_ad9570Ev
// family 0x0ad97d0 _ZN3per9at_ad97d08C_ad97d08f_ad97d0Ev
// family 0x0ad98b0 _ZN3per9at_ad98b08C_ad98b08f_ad98b0Ev
// family 0x0ad99c0 _ZN3per9at_ad99c08C_ad99c08f_ad99c0Ev
// family 0x0ad9cf0 _ZN3per9at_ad9cf08C_ad9cf08f_ad9cf0Ev
// family 0x0ad9dd0 _ZN3per9at_ad9dd08C_ad9dd08f_ad9dd0Ev
// family 0x0ad9e80 _ZN3per9at_ad9e808C_ad9e808f_ad9e80Ev
// family 0x0ad9eb0 _ZN3per9at_ad9eb08C_ad9eb08f_ad9eb0Ev
// family 0x0ad9f30 _ZN3per9at_ad9f308C_ad9f308f_ad9f30Ev
// family 0x0ad9fe0 _ZN3per9at_ad9fe08C_ad9fe08f_ad9fe0Ev
// family 0x0adad30 _ZN3per9at_adad308C_adad308f_adad30Ev
// family 0x0adb350 _ZN3per9at_adb3508C_adb3508f_adb350Ev
// family 0x0adb440 _ZN3per9at_adb4408C_adb4408f_adb440Ev
// family 0x0adba70 _ZN3per9at_adba708C_adba708f_adba70Ev
// family 0x0adba90 _ZN3per9at_adba908C_adba908f_adba90Ev
// family 0x0adc420 _ZN3per9at_adc4208C_adc4208f_adc420Ev
// family 0x0adc530 _ZN3per9at_adc5308C_adc5308f_adc530Ev
// family 0x0adc630 _ZN3per9at_adc6308C_adc6308f_adc630Ev
// family 0x0ade2a0 _ZN3per9at_ade2a08C_ade2a08f_ade2a0EPvS2_
// family 0x0ade7e0 _ZN3per9at_ade7e08C_ade7e08f_ade7e0EPNS0_10C_ade7e0_2E
// family 0x0adeb80 _ZN3per9at_adeb808C_adeb808f_adeb80EPvS2_j
// family 0x0adf310 _ZN3per9at_adf3108C_adf3108f_adf310Ev
// family 0x0adfb40 _ZN3per9at_adfb408C_adfb408f_adfb40Ev
// family 0x0adfbc0 _ZN3per9at_adfbc08C_adfbc08f_adfbc0Ev
// family 0x0adfc10 _ZN3per9at_adfc108C_adfc108f_adfc10Ev
// family 0x0adfd60 _ZN3per9at_adfd608C_adfd608f_adfd60Ev
// family 0x0adfe30 _ZN3per9at_adfe308C_adfe308f_adfe30Ev
