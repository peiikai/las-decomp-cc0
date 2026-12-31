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
namespace at_c31a60 {
struct C_c31a60 {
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
    void f_c31a60();
    char _8[0xc4];
    unsigned char mcc;
};
void C_c31a60::f_c31a60() {
    if (mcc != 0) {
        return;
    }
    v24();
}
}

namespace at_c31a80 {
struct C_c31a80 {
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
    void f_c31a80();
    char _8[0xc4];
    unsigned char mcc;
};
void C_c31a80::f_c31a80() {
    if (mcc != 0) {
        return;
    }
    v25();
}
}

namespace at_c31b90 {
struct C_c31b90_0 {
    char _0[0x32d];
    unsigned char m32d;
    char _32e[0xfe];
    unsigned char m42c;
};
unsigned sub_0cc4340(unsigned, void*);
unsigned f_c31b90(C_c31b90_0* x0, void* x1) {
    unsigned x0_2;
    if (x0->m32d == 0 || !(sub_0cc4340((unsigned)(unsigned long)x0, x1) >> 0 & 1)) {
        x0_2 = 0;
    } else {
        x0_2 = 1;
        x0->m42c = x0_2;
    }
    return x0_2;
}
}

namespace at_c31c80 {
struct C_c31c80;
struct C_c31c80_1;
struct C_c31c80 {
    void f_c31c80();
    char _0[0x308];
    C_c31c80_1* m308;
    char _310[0x8];
    unsigned char m318;
};
struct C_c31c80_1 {
    void sub_0c31ca0(void*);
};
extern char data_1c0afe8;
void C_c31c80::f_c31c80() {
    m308->sub_0c31ca0(*(void**)((char*)&data_1c0afe8 + ((unsigned long)m318 << 3)));
}
}

namespace at_c31d10 {
struct C_c31d10;
struct C_c31d10_1;
struct C_c31d10_2;
struct C_c31d10_3;
struct C_c31d10 {
    void f_c31d10(void* x1);
    char _0[0x58];
    C_c31d10_3* m58;
};
struct C_c31d10_1 {
    void* m0;
    unsigned long m8;
};
struct C_c31d10_2 {
    void* m0;
    void* m8;
};
struct C_c31d10_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16dc7b9;
void C_c31d10::f_c31d10(void* x1) {
    void* x0_1;
    C_c31d10_1 fr10;
    C_c31d10_2 fr0;
    fr0.m0 = x1;
    if (!x1) {
        x0_1 = nullptr;
    } else {
        x0_1 = (void*)(__builtin_strlen((char*)x1));
    }
    fr0.m8 = x0_1;
    C_c31d10_3* x0_2 = m58;
    if (x0_2 && !(x0_2->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_c31d10_3* x0_4 = m58;
        if (x0_4) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4ee0(&fr10, &fr0);
            C_c31d10_3* x0_5 = m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_5->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_c321a0 {
struct C_c321a0_2;
struct C_c321a0;
struct C_c321a0_1;
struct C_c321a0_2 {
};
struct C_c321a0 {
    void f_c321a0();
    char _0[0x320];
    C_c321a0_2 m320;
    char _321[0xff];
    unsigned char m420;
};
struct C_c321a0_1 {
    void sub_0c321e0(unsigned);
    void sub_0c32220();
};
void C_c321a0::f_c321a0() {
    C_c321a0_1* ad0 = (C_c321a0_1*)&m320;
    unsigned x1_1 = m420;
    if (x1_1 <= 2) {
        ad0->sub_0c321e0(x1_1);
        m420 = 3;
    }
    ad0->sub_0c32220();
}
}

namespace at_c32470 {
struct C_c32470 {
    void* f_c32470();
    char _0[0x360];
    C_c32470* m360;
    void* m368;
    void* m370;
    void* m378;
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    void* m3f0;
    char _3f8[0x8];
    unsigned char m400;
    char _401[0x7];
    void* m408;
    void* m410;
    void* m418;
    unsigned char m420;
};
void sub_0c32530();
void sub_0c32550();
void sub_0c32600();
void sub_0c32620();
void sub_0c32690();
void sub_0c32e20();
void sub_0c32e40();
void sub_0c32e80();
extern char data_16cb879;
extern char data_16cec6a;
extern char data_16de3e1;
void* C_c32470::f_c32470() {
    m368 = (void*)sub_0c32530;
    m378 = (void*)sub_0c32550;
    m388 = (void*)sub_0c32600;
    m408 = &data_16de3e1;
    m398 = (void*)sub_0c32620;
    m3a8 = (void*)sub_0c32690;
    m3b8 = (void*)sub_0c32e20;
    m410 = &data_16cec6a;
    m3c8 = (void*)sub_0c32e40;
    m3d8 = (void*)sub_0c32e80;
    m360 = this;
    m370 = nullptr;
    m380 = nullptr;
    m390 = nullptr;
    m3a0 = nullptr;
    m3b0 = nullptr;
    m3c0 = nullptr;
    m3d0 = nullptr;
    m400 = 0;
    m3f0 = nullptr;
    m3e8 = nullptr;
    m3e0 = nullptr;
    m418 = &data_16cb879;
    m420 = 0;
    return this;
}
}

namespace at_c32550 {
struct C_c32550;
struct C_c32550_1;
struct C_c32550 {
    void f_c32550();
    char _0[0x80];
    C_c32550_1* m80;
    Owner* m88;
    char _90[0x390];
    unsigned char m420;
};
struct C_c32550_1 {
    char _0[0x140];
    void* m140;
};
void C_c32550::f_c32550() {
    C_c32550_1* x8_1 = m80;
    Owner* x20_1 = m88;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && x8_1->m140;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!x21_1) {
        m420 = 1;
    }
}
}

namespace at_c32620 {
struct C_c32620;
struct C_c32620_1;
struct C_c32620 {
    void f_c32620();
    char _0[0x308];
    C_c32620_1* m308;
    char _310[0x8];
    unsigned char m318;
    char _319[0x10b];
    float m424;
    unsigned m428;
};
struct C_c32620_1 {
    void sub_0c31d10(void*);
};
extern char data_1c0aff8;
extern char data_1c0b0c8;
void C_c32620::f_c32620() {
    unsigned long x8_1 = m318;
    if (x8_1 == 1) {
        m424 = 0.008333334f;
        m428 = 7864320;
    }
    m308->sub_0c31d10(*(void**)((char*)&data_1c0b0c8 + (x8_1 << 3)));
    m308->sub_0c31d10(*(void**)((char*)&data_1c0aff8 + ((unsigned long)m318 << 3)));
}
}

namespace at_c32e20 {
struct C_c32e20;
struct C_c32e20_1;
struct C_c32e20 {
    void f_c32e20();
    char _0[0x308];
    C_c32e20_1* m308;
    char _310[0x8];
    unsigned char m318;
};
struct C_c32e20_1 {
    void sub_0c31ca0(void*);
};
extern char data_1c0aff8;
void C_c32e20::f_c32e20() {
    m308->sub_0c31ca0(*(void**)((char*)&data_1c0aff8 + ((unsigned long)m318 << 3)));
}
}

namespace at_c32e80 {
struct C_c32e80 {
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
    void sub_0fac040();
    void f_c32e80();
    char _8[0x420];
    short m428;
    short m42a;
};
void C_c32e80::f_c32e80() {
    v37();
    unsigned x8_3 = (unsigned)m428;
    if ((int)x8_3 >= (int)m42a) {
        sub_0fac040();
        return;
    }
    m428 = x8_3 + 1;
}
}

namespace at_c33e80 {
struct C_c33e80;
struct C_c33e80_1;
struct C_c33e80 {
    void sub_001de40();
    void f_c33e80();
    char _0[0x2a8];
    void* m2a8;
    C_c33e80_1* m2b0;
    void* m2b8;
    Owner* m2c0;
};
struct C_c33e80_1 {
    void sub_0c345f0();
};
void sub_0c345f0(void*);
LOCAL void C_c33e80::f_c33e80() {
    Owner* x20_1 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_c33e80_1* x0_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    x0_1->sub_0c345f0();
    sub_0c345f0(nullptr);
    sub_001de40();
}
}

namespace at_c34ee0 {
struct C_c34ee0;
struct C_c34ee0_1;
struct C_c34ee0_2;
struct C_c34ee0 {
    void sub_0943e90(void*, void*, void*);
    void f_c34ee0(void* x1);
    void* m0;
};
struct C_c34ee0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c34ee0_2 {
    void* m0;
    void* m8;
};
extern char data_16dc617;
extern char data_1c0b2d8;
void C_c34ee0::f_c34ee0(void* x1) {
    C_c34ee0_1 fr10;
    C_c34ee0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16dc617;
    fr10.m8 = 15;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0b2d8;
}
}

namespace at_c361d0 {
struct C_c361d0;
struct C_c361d0_1;
struct C_c361d0_2;
struct C_c361d0 {
    void f_c361d0();
    char _0[0x2c8];
    void* m2c8;
    Owner* m2d0;
};
struct C_c361d0_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_c361d0_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16e5173;
void C_c361d0::f_c361d0() {
    C_c361d0_1 fr10;
    C_c361d0_2 fr0;
    fr0.m0 = &data_16e5173;
    fr0.m8 = 24;
    fr10.sub_0a668b0(this, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m2d0;
    m2c8 = x8_4;
    m2d0 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c364c0 {
struct C_c364c0_8;
struct C_c364c0;
struct C_c364c0_1;
struct C_c364c0_2;
struct C_c364c0_3;
struct C_c364c0_4;
struct C_c364c0_5;
struct C_c364c0_6;
struct C_c364c0_7;
struct C_c364c0_8 {
    void sub_002c060(unsigned) noexcept;
};
struct C_c364c0 {
    void sub_002bb80(void*) noexcept;
    void f_c364c0() noexcept;
    char _0[0x260];
    C_c364c0_8 m260;
    char _261[0x47];
    C_c364c0_5* m2a8;
    char _2b0[0x8];
    C_c364c0_3* m2b8;
    char _2c0[0x18];
    unsigned char m2d8;
};
struct C_c364c0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c364c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_c364c0_3 {
    char _0[0x58];
    C_c364c0_4* m58;
};
struct C_c364c0_4 {
    void sub_10d4410(void*, void*) noexcept;
    void sub_10d4ee0(void*, void*) noexcept;
};
struct C_c364c0_5 {
    char _0[0xd8];
    C_c364c0_6* md8;
    Owner* me0;
    char _e8[0x10];
    C_c364c0_7* mf8;
    Owner* m100;
};
struct C_c364c0_6 {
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
struct C_c364c0_7 {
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
extern char data_16dc7b9;
extern char data_16ea4f7;
void C_c364c0::f_c364c0() noexcept {
    C_c364c0_1 fr10;
    C_c364c0_2 fr0;
    C_c364c0_3* x20_1 = m2b8;
    fr0.m0 = &data_16ea4f7;
    fr0.m8 = 5;
    C_c364c0_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_c364c0_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    C_c364c0_5* x8_4 = m2a8;
    C_c364c0_6* x0_3 = x8_4->md8;
    Owner* x20_2 = x8_4->me0;
    if (x20_2) {
        x20_2->__add_shared();
        bool x8_7 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_7 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
        x20_2->__release_shared();
    } else {
        bool x8_29 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_29 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
    }
    C_c364c0_5* x8_10 = m2a8;
    C_c364c0_7* x0_4 = x8_10->mf8;
    Owner* x20_3 = x8_10->m100;
    if (x20_3) {
        x20_3->__add_shared();
        bool x8_13 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 & 0xfffffffe;
        if (x8_13 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
        x20_3->__release_shared();
    } else {
        bool x8_21 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 & 0xfffffffe;
        if (x8_21 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
    }
    m260.sub_002c060(m2d8);
    *(unsigned*)&fr10 = 1;
    sub_002bb80(&fr10);
}
}

namespace at_c36810 {
struct C_c36810_0;
struct C_c36810_1;
struct C_c36810_0 {
    char _0[0x2c8];
    void* m2c8;
};
struct C_c36810_1 {
    C_c36810_0* m0;
    Owner* m8;
};
void sub_0131560(void*, void*, void*);
void sub_0c336f0(void*) noexcept;
LOCAL void f_c36810(C_c36810_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_c36810_0* x22_2;
    x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    auto cw_ = [&]() INLINE {
        sub_0c336f0(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0131560(x22_2->m2c8, x1, x2);
        cw.on = false;
    }
    sub_0c336f0(x19_1);
}
}

namespace at_c37db0 {
struct C_c37db0 {
    void sub_001de40();
    void f_c37db0();
    char _0[0x450];
    void* m450;
    Owner* m458;
    void* m460;
    Owner* m468;
    void* m470;
    Owner* m478;
    void* m480;
    Owner* m488;
    void* m490;
    Owner* m498;
    void* m4a0;
    Owner* m4a8;
    void* m4b0;
    Owner* m4b8;
    void* m4c0;
    Owner* m4c8;
    char _4d0[0x8];
    void* m4d8;
    Owner* m4e0;
    void* m4e8;
    Owner* m4f0;
};
void C_c37db0::f_c37db0() {
    Owner* x20_1 = m468;
    m460 = nullptr;
    m468 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m478;
    m470 = nullptr;
    m478 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m488;
    m480 = nullptr;
    m488 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m4a8;
    m4a0 = nullptr;
    m4a8 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m4b8;
    m4b0 = nullptr;
    m4b8 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m4c8;
    m4c0 = nullptr;
    m4c8 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m458;
    m450 = nullptr;
    m458 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m498;
    m490 = nullptr;
    m498 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m4f0;
    m4e8 = nullptr;
    m4f0 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x0_1 = m4e0;
    m4d8 = nullptr;
    m4e0 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_001de40();
}
}

namespace at_c3db80 {
struct C_c3db80;
struct C_c3db80_2;
struct C_c3db80_1;
struct C_c3db80 {
    void sub_10babe0();
    void f_c3db80();
    C_c3db80_1* m0;
    char _8[0x140];
    void* m148;
    char _150[0x1c8];
    Owner* m318;
};
struct C_c3db80_2 {
};
struct C_c3db80_1 {
    char _0[0xf8];
    C_c3db80_2 mf8;
};
extern C_c3db80_1 data_1c4fd68;
void C_c3db80::f_c3db80() {
    Owner* x20_1 = m318;
    m0 = &data_1c4fd68;
    m148 = &data_1c4fd68.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_10babe0();
    ::operator delete(this);
}
}

namespace at_c3dc00 {
struct C_c3dc00 {
    void sub_10bb340();
    void f_c3dc00();
    char _0[0x320];
    unsigned char m320;
};
void C_c3dc00::f_c3dc00() {
    if (m320 == 0) {
        sub_10bb340();
        return;
    }
}
}

namespace at_c3e010 {
struct C_c3e010;
struct C_c3e010_1;
struct C_c3e010_3;
struct C_c3e010_2;
struct C_c3e010 {
    void f_c3e010();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_c3e010_1 {
    void sub_10babe0();
    C_c3e010_2* m0;
};
struct C_c3e010_3 {
};
struct C_c3e010_2 {
    char _0[0xf8];
    C_c3e010_3 mf8;
};
extern C_c3e010_2 data_1c4fd68;
void C_c3e010::f_c3e010() {
    C_c3e010_1* x19_1 = (C_c3e010_1*)((char*)this - 328);
    x19_1->m0 = &data_1c4fd68;
    Owner* x20_1 = m1d0;
    m0 = &data_1c4fd68.mf8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
}
}

namespace at_c3e080 {
struct C_c3e080;
struct C_c3e080_1;
struct C_c3e080 {
    void f_c3e080();
    void* m0;
    char _8[0x1c8];
    Owner* m1d0;
};
struct C_c3e080_1 {
    void sub_10babe0();
    void* m0;
};
extern char data_1c4fd68;
void C_c3e080::f_c3e080() {
    C_c3e080_1* x19_1 = (C_c3e080_1*)((char*)this - 328);
    x19_1->m0 = &data_1c4fd68;
    Owner* x20_1 = m1d0;
    m0 = ((char*)&data_1c4fd68 + 248);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->sub_10babe0();
    ::operator delete(x19_1);
}
}

namespace at_c3e360 {
struct C_c3e360;
struct C_c3e360_1;
struct C_c3e360_2;
struct C_c3e360_3;
struct C_c3e360_4;
struct C_c3e360_5;
struct C_c3e360_6;
struct C_c3e360 {
    unsigned f_c3e360(C_c3e360_5* x1, C_c3e360_6* x2);
    char _0[0x8];
    void* m8;
};
struct C_c3e360_1 {
    void* m0;
};
struct C_c3e360_2 {
    C_c3e360_3* m0;
    void* m8;
};
struct C_c3e360_3 {
    unsigned char m0;
};
struct C_c3e360_4 {
    unsigned char m0;
};
struct C_c3e360_5 {
    unsigned long m0;
};
struct C_c3e360_6 {
    C_c3e360_2* m0;
};
void sub_0c3e3f0(unsigned, void*);
extern C_c3e360_4 data_16e194c;
extern char data_16e1960;
unsigned C_c3e360::f_c3e360(C_c3e360_5* x1, C_c3e360_6* x2) {
    C_c3e360_2* x10_1 = x2->m0;
    C_c3e360_3* x9_1 = x10_1->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x10_1->m8 != 20) {
        return 0;
    }
    unsigned long x0_2 = x1->m0;
    void* x8_2 = m8;
    C_c3e360_4* x10_4 = &data_16e194c;
    C_c3e360_1 fr8;
    do {
        if (x10_4 < (__typeof__(x10_4))&data_16e1960) {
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
        sub_0c3e3f0((unsigned)x0_2, &fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_c3e4f0 {
struct C_c3e4f0;
struct C_c3e4f0_1;
struct C_c3e4f0_4;
struct C_c3e4f0_2;
struct C_c3e4f0_3;
struct C_c3e4f0 {
    C_c3e4f0_1 f_c3e4f0();
    char _0[0x8];
    C_c3e4f0_2* m8;
};
struct C_c3e4f0_1 {
    C_c3e4f0_1() {}
    C_c3e4f0_1(const C_c3e4f0_1&);
    void* m0;
    void* m8;
};
struct C_c3e4f0_4 {
};
struct C_c3e4f0_2 {
    char _0[0x80];
    C_c3e4f0_3* m80;
    char _88[0x1d8];
    C_c3e4f0_4 m260;
};
struct C_c3e4f0_3 {
    void sub_0fb68e0(void*);
};
C_c3e4f0_1 C_c3e4f0::f_c3e4f0() {
    C_c3e4f0_1 result;
    C_c3e4f0_2* x8_1 = m8;
    C_c3e4f0_3* x0_1 = x8_1->m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&x8_1->m260);
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_c3e530 {
struct C_c3e530;
struct C_c3e530_1;
struct C_c3e530_2;
struct C_c3e530_3;
struct C_c3e530_4;
struct C_c3e530_5;
struct C_c3e530 {
    unsigned f_c3e530(C_c3e530_4* x1) noexcept;
    char _0[0x80];
    C_c3e530_3* m80;
};
struct C_c3e530_1 {
    float m0;
    char _4[0x4];
    float m8;
};
struct C_c3e530_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_c3e530_1 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_c3e530_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_c3e530_1 mb0;
    char _bc[0x24];
    unsigned char me0;
};
struct C_c3e530_4 {
    C_c3e530_5* m0;
};
struct C_c3e530_5 {
    char _0[0x80];
    C_c3e530_2* m80;
};
extern C_c3e530_1 data_1cc6e10;
unsigned C_c3e530::f_c3e530(C_c3e530_4* x1) noexcept {
    C_c3e530_1* x8_10;
    C_c3e530_1* x8_3;
    C_c3e530_1* x8_5;
    C_c3e530_1* x8_8;
    C_c3e530_2* x21_1 = x1->m0->m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            x21_1->sub_0fb63e0();
        }
        x8_3 = &x21_1->mb0;
    } else {
        x8_3 = &data_1cc6e10;
    }
    float s8_1 = x8_3->m0;
    C_c3e530_3* x21_2 = m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            x21_2->sub_0fb63e0();
        }
        x8_5 = &x21_2->mb0;
    } else {
        x8_5 = &data_1cc6e10;
    }
    float s9_1 = x8_5->m0;
    C_c3e530_2* x20_2 = x1->m0->m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            x20_2->sub_0fb63e0();
        }
        x8_8 = &x20_2->mb0;
    } else {
        x8_8 = &data_1cc6e10;
    }
    float s10_1 = x8_8->m8;
    C_c3e530_3* x19_2 = m80;
    if (x19_2) {
        if (x19_2->me0 != 0) {
            x19_2->sub_0fb63e0();
        }
        x8_10 = &x19_2->mb0;
    } else {
        x8_10 = &data_1cc6e10;
    }
    return vabds_f32(s9_1, s8_1) < 0.009999999776482582f & vabds_f32(x8_10->m8, s10_1) < 0.009999999776482582f;
}
}

namespace at_c3e670 {
struct C_c3e670;
struct C_c3e670_1;
struct C_c3e670_2;
struct C_c3e670_3;
struct C_c3e670_4;
struct C_c3e670 {
    void sub_0c3e730(unsigned, float);
    void f_c3e670(bool p1, unsigned p2);
    char _0[0x4a0];
    C_c3e670_3* m4a0;
    char _4a8[0x50];
    bool m4f8;
    unsigned char m4f9;
};
struct C_c3e670_1 {
    void* m0;
    unsigned long m8;
};
struct C_c3e670_2 {
    void* m0;
    unsigned long m8;
};
struct C_c3e670_3 {
    char _0[0x58];
    C_c3e670_4* m58;
};
struct C_c3e670_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16d42a3;
extern char data_16dc7b9;
void C_c3e670::f_c3e670(bool p1, unsigned p2) {
    C_c3e670_1 fr10;
    C_c3e670_2 fr0;
    unsigned x8_1 = m4f8;
    bool x21_1 = p1;
    if (x8_1 != 0 && x8_1 != x21_1) {
        sub_0c3e730(2, 0.06666667014360428f);
        C_c3e670_3* x22_1 = m4a0;
        fr0.m0 = &data_16d42a3;
        fr0.m8 = 14;
        C_c3e670_4* x0_2 = x22_1->m58;
        if (x0_2) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4ee0(&fr10, &fr0);
            C_c3e670_4* x0_3 = x22_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4410(&fr10, &fr0);
        }
    }
    m4f8 = x21_1;
    m4f9 = p2;
}
}

namespace at_c3e8c0 {
struct C_c3e8c0;
struct C_c3e8c0_1;
struct C_c3e8c0 {
    void sub_0c3e730(unsigned, float);
    void f_c3e8c0();
    char _0[0x4d0];
    unsigned char m4d0;
    char _4d1[0x27];
    unsigned char m4f8;
    unsigned char m4f9;
};
struct C_c3e8c0_1 {
    unsigned char m0;
};
C_c3e8c0_1* sub_0c3ea60(unsigned);
void C_c3e8c0::f_c3e8c0() {
    if (m4f8 != 0) {
        unsigned x1_1 = sub_0c3ea60(m4f9)->m0;
        if (m4d0 != x1_1) {
            sub_0c3e730(x1_1, 0.06666667014360428f);
            return;
        }
        return;
    }
}
}

namespace at_c3e920 {
struct C_c3e920;
struct C_c3e920_1;
struct C_c3e920 {
    void sub_0c3e730(unsigned, float);
    void f_c3e920();
    char _0[0x4c0];
    C_c3e920_1* m4c0;
    char _4c8[0x8];
    unsigned char m4d0;
};
struct C_c3e920_1 {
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
void C_c3e920::f_c3e920() {
    if (m4d0 != 2 || !(m4c0->v23(0) >> 0 & 1)) {
        return;
    }
    sub_0c3e730(1, 0.06666667014360428f);
}
}

namespace at_c3ea60 {
struct C_c3ea60_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_c3ea60_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1702168;
extern char data_1b50ee0;
unsigned long f_c3ea60(unsigned long x0) {
    C_c3ea60_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0 >= 8) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)&data_1702168 + x0));
}
}

}
// family 0x0c31a60 _ZN3per9at_c31a608C_c31a608f_c31a60Ev
// family 0x0c31a80 _ZN3per9at_c31a808C_c31a808f_c31a80Ev
// family 0x0c31b90 _ZN3per9at_c31b908f_c31b90EPNS0_10C_c31b90_0EPv
// family 0x0c31c80 _ZN3per9at_c31c808C_c31c808f_c31c80Ev
// family 0x0c31d10 _ZN3per9at_c31d108C_c31d108f_c31d10EPv
// family 0x0c321a0 _ZN3per9at_c321a08C_c321a08f_c321a0Ev
// family 0x0c32470 _ZN3per9at_c324708C_c324708f_c32470Ev
// family 0x0c32550 _ZN3per9at_c325508C_c325508f_c32550Ev
// family 0x0c32620 _ZN3per9at_c326208C_c326208f_c32620Ev
// family 0x0c32e20 _ZN3per9at_c32e208C_c32e208f_c32e20Ev
// family 0x0c32e80 _ZN3per9at_c32e808C_c32e808f_c32e80Ev
// family 0x0c33e80 _ZN3per9at_c33e808C_c33e808f_c33e80Ev
// family 0x0c34ee0 _ZN3per9at_c34ee08C_c34ee08f_c34ee0EPv
// family 0x0c361d0 _ZN3per9at_c361d08C_c361d08f_c361d0Ev
// family 0x0c364c0 _ZN3per9at_c364c08C_c364c08f_c364c0Ev
// family 0x0c36810 _ZN3per9at_c368108f_c36810EPNS0_10C_c36810_1EPvS3_
// family 0x0c37db0 _ZN3per9at_c37db08C_c37db08f_c37db0Ev
// family 0x0c3db80 _ZN3per9at_c3db808C_c3db808f_c3db80Ev
// family 0x0c3dc00 _ZN3per9at_c3dc008C_c3dc008f_c3dc00Ev
// family 0x0c3e010 _ZN3per9at_c3e0108C_c3e0108f_c3e010Ev
// family 0x0c3e080 _ZN3per9at_c3e0808C_c3e0808f_c3e080Ev
// family 0x0c3e360 _ZN3per9at_c3e3608C_c3e3608f_c3e360EPNS0_10C_c3e360_5EPNS0_10C_c3e360_6E
// family 0x0c3e4f0 _ZN3per9at_c3e4f08C_c3e4f08f_c3e4f0Ev
// family 0x0c3e530 _ZN3per9at_c3e5308C_c3e5308f_c3e530EPNS0_10C_c3e530_4E
// family 0x0c3e670 _ZN3per9at_c3e6708C_c3e6708f_c3e670Ebj
// family 0x0c3e8c0 _ZN3per9at_c3e8c08C_c3e8c08f_c3e8c0Ev
// family 0x0c3e920 _ZN3per9at_c3e9208C_c3e9208f_c3e920Ev
// family 0x0c3ea60 _ZN3per9at_c3ea608f_c3ea60Em
