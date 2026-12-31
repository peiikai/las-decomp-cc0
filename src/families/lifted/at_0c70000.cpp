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
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_c720d0 {
struct C_c720d0;
struct C_c720d0_1;
struct C_c720d0_2;
struct C_c720d0 {
    void sub_0943e90(void*, void*, void*);
    void f_c720d0(void* x1);
    void* m0;
};
struct C_c720d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c720d0_2 {
    void* m0;
    void* m8;
};
extern char data_16cec93;
extern char data_1c0ef58;
void C_c720d0::f_c720d0(void* x1) {
    C_c720d0_1 fr10;
    C_c720d0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16cec93;
    fr10.m8 = 8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0ef58;
}
}

namespace at_c72970 {
struct C_c72970;
struct C_c72970_1;
struct C_c72970_2;
struct C_c72970_3;
struct C_c72970_4;
struct C_c72970_5;
struct C_c72970_6;
struct C_c72970_7;
struct C_c72970 {
    unsigned f_c72970(C_c72970_6* x1, C_c72970_7* x2);
    void* m0;
    C_c72970_4* m8;
};
struct C_c72970_1 {
    unsigned char m0;
};
struct C_c72970_2 {
    unsigned char m0;
};
struct C_c72970_3 {
    unsigned char m0;
};
struct C_c72970_4 {
    void sub_0c717e0();
};
struct C_c72970_5 {
    void* m0;
    C_c72970_4* m8;
};
struct C_c72970_6 {
    void sub_0c72a80(void*);
    void sub_0c72b10(void*);
};
struct C_c72970_7 {
    C_c72970_3* m0;
    void* m8;
};
extern C_c72970_1 data_16ba3a1;
extern char data_16ba3ac;
extern C_c72970_2 data_16d5d0a;
extern char data_16d5d15;
unsigned C_c72970::f_c72970(C_c72970_6* x1, C_c72970_7* x2) {
    unsigned x0_4;
    C_c72970_1* x10_3;
    C_c72970_2* x10_5;
    C_c72970_3* x11_1;
    unsigned x12_3;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    C_c72970_3* x9_1;
    C_c72970_4* x9_3;
    C_c72970_4* x9_6;
    C_c72970_5 fr0;
    x9_1 = x2->m0;
    if (!x9_1 || (unsigned long)x2->m8 != 11) {
        goto Lc729e8;
    }
n2:;
    x10_3 = &data_16ba3a1;
    x11_1 = x9_1;
Lc729a8:;
    if ((unsigned long)x10_3 >= (unsigned long)&data_16ba3ac) {
        goto Lc729f0;
    }
n3:;
    x13_1 = x11_1->m0;
    x11_1 = x11_1 + 1;
    x14_1 = x10_3->m0;
    x10_3 = x10_3 + 1;
    if (x13_1 == x14_1) {
        goto Lc729a8;
    }
n4:;
    x10_5 = &data_16d5d0a;
Lc729d0:;
    if ((unsigned long)x10_5 >= (unsigned long)&data_16d5d15) {
        goto Lc72a28;
    }
n5:;
    x12_3 = x9_1->m0;
    x9_1 = x9_1 + 1;
    x13_2 = x10_5->m0;
    x10_5 = x10_5 + 1;
    if (x12_3 == x13_2) {
        goto Lc729d0;
    }
Lc729e8:;
    x0_4 = 0;
    goto Lc72a68;
Lc729f0:;
    fr0.m0 = m0;
    x9_3 = m8;
    fr0.m8 = x9_3;
    if (!x9_3) {
        goto Lc72a18;
    }
n7:;
    ((Owner*)x9_3)->__add_shared();
Lc72a18:;
    x1->sub_0c72a80(&fr0);
    goto Lc72a5c;
Lc72a28:;
    fr0.m0 = m0;
    x9_6 = m8;
    fr0.m8 = x9_6;
    if (!x9_6) {
        goto Lc72a50;
    }
n8:;
    ((Owner*)x9_6)->__add_shared();
Lc72a50:;
    x1->sub_0c72b10(&fr0);
Lc72a5c:;
    fr0.m8->sub_0c717e0();
    x0_4 = 1;
Lc72a68:;
    return x0_4;
}
}

namespace at_c72d10 {
struct C_c72d10_0;
struct C_c72d10_5;
struct C_c72d10_1;
struct C_c72d10_2;
struct C_c72d10_3;
struct C_c72d10_4;
struct C_c72d10_0 {
    void sub_0990250();
};
struct C_c72d10_5 {
    void sub_0f7b130(unsigned);
};
struct C_c72d10_1 {
    char _0[0x680];
    C_c72d10_5 m680;
};
struct C_c72d10_2 {
    void sub_098ff90(unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_c72d10_1* m18;
    C_c72d10_0* m20;
};
struct C_c72d10_3 {
    void sub_0ecc6e0();
};
struct C_c72d10_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern char data_1be0b68;
extern C_c72d10_3 data_1c971c0;
extern C_c72d10_4 data_1cab1d8;
void f_c72d10() {
    C_c72d10_0* x19_1;
    C_c72d10_1* x8_4;
    C_c72d10_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1c971c0.sub_0ecc6e0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_098ff90(22);
    x8_4 = fr8.m18;
    x19_1 = fr8.m20;
    if (x8_4) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        x8_4->m680.sub_0f7b130(3);
        x19_1->sub_0990250();
    }
    fr8.m0 = &data_1be0b68;
    x19_1->sub_0990250();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_c72f80 {
struct C_c72f80_0;
struct C_c72f80_1;
struct C_c72f80_2;
struct C_c72f80_0 {
    void sub_0ed9c00(void*, unsigned);
    char _0[0x8];
    Owner* m8;
};
struct C_c72f80_1 {
    void sub_0ecc6e0();
};
struct C_c72f80_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_c72f80_1 data_1c971c0;
extern C_c72f80_2 data_1cab1d8;
void f_c72f80() {
    Owner* x19_1;
    C_c72f80_0 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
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
    }
    fr0.sub_0ed9c00(&data_1c971c0, 22);
    x19_1 = fr0.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_c76270 {
struct C_c76270;
struct C_c76270_1;
struct C_c76270 {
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
    void sub_0c76930();
    void sub_0c77140();
    void f_c76270();
};
struct C_c76270_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_c76270::f_c76270() {
    C_c76270_1 fr0;
    sub_0c76930();
    sub_0c77140();
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_c768d0 {
struct C_c768d0_0 {
    C_c768d0_0() {}
    C_c768d0_0(const C_c768d0_0&);
    void* m0;
};
C_c768d0_0 f_c768d0() {
    C_c768d0_0 result;
    result.m0 = nullptr;
    return result;
}
}

namespace at_c78230 {
struct C_c78230;
struct C_c78230_1;
struct C_c78230 {
    void sub_001de40();
    void f_c78230();
    char _0[0x2a8];
    void* m2a8;
    C_c78230_1* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
struct C_c78230_1 {
    void sub_0c78680();
};
void sub_0c78680(void*);
LOCAL void C_c78230::f_c78230() {
    Owner* x20_1 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_c78230_1* x0_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    x0_1->sub_0c78680();
    sub_0c78680(nullptr);
    sub_001de40();
}
}

namespace at_c79150 {
struct C_c79150 {
    void sub_0c79230(unsigned long);
    void f_c79150(void* x1);
};
void sub_0c791b0(unsigned, void*, void*);
extern char data_16cd1e2;
void C_c79150::f_c79150(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0c791b0((unsigned)x0_2, x1, &data_16cd1e2);
    cw.on = false;
    sub_0c79230(x0_2);
}
}

namespace at_c796a0 {
struct C_c796a0_0;
struct C_c796a0_1;
struct C_c796a0_2;
struct C_c796a0_0 {
    void sub_0c7b0b0(void*);
    C_c796a0_1* m0;
    C_c796a0_2* m8;
};
struct C_c796a0_1 {
    char _0[0xa0];
    unsigned short ma0;
};
struct C_c796a0_2 {
    void sub_0c7b1c0();
};
extern char data_16fde58;
extern char data_1700614;
unsigned long f_c796a0(void* x0) {
    C_c796a0_0 fr0;
    fr0.sub_0c7b0b0(x0);
    unsigned x19_1 = fr0.m0->ma0;
    fr0.m8->sub_0c7b1c0();
    return (unsigned long)((x19_1 == 424 ? (char*)&data_1700614 : (char*)&data_16fde58));
}
}

namespace at_c7a360 {
struct C_c7a360;
struct C_c7a360_1;
struct C_c7a360_2;
struct C_c7a360 {
    void f_c7a360();
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x216];
    void* m2b8;
    Owner* m2c0;
};
struct C_c7a360_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_c7a360_2 {
    void* m0;
    void* m8;
};
extern char data_16c82a1;
extern char data_16e364d;
void C_c7a360::f_c7a360() {
    C_c7a360_1 fr10;
    C_c7a360_2 fr0;
    unsigned t1 = ma0;
    fr0.m0 = (void*)(t1 == 424 ? (char*)&data_16e364d : (char*)&data_16c82a1);
    fr0.m8 = (void*)(unsigned long)(t1 == 424 ? 25 : 24);
    fr10.sub_0a668b0(this, &fr0);
    void* x8_6 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m2c0;
    m2b8 = x8_6;
    m2c0 = x9_2;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c7a5d0 {
struct C_c7a5d0_0 {
    char _0[0x8];
    void* m8;
    Owner* m10;
};
void sub_0c77a70(void*) noexcept;
void sub_0c7a6b0(void*, void*);
LOCAL void f_c7a5d0(C_c7a5d0_0* x0, void* x1) {
    Owner* x0_1;
    Owner* x19_1;
    void* x21_2;
    x0_1 = x0->m10;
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
    auto cw_ = [&]() INLINE {
        sub_0c77a70(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0c7a6b0(x21_2, x1);
        cw.on = false;
    }
    sub_0c77a70(x19_1);
}
}

namespace at_c7ab20 {
struct C_c7ab20_0;
struct C_c7ab20_1;
struct C_c7ab20_0 {
    char _0[0x2b8];
    void* m2b8;
};
struct C_c7ab20_1 {
    C_c7ab20_0* m0;
    Owner* m8;
};
void sub_0131560(void*, void*, void*);
void sub_0c77a70(void*) noexcept;
LOCAL void f_c7ab20(C_c7ab20_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_c7ab20_0* x22_2;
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
        sub_0c77a70(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        cw.on = true;
        sub_0131560(x22_2->m2b8, x1, x2);
        cw.on = false;
    }
    sub_0c77a70(x19_1);
}
}

namespace at_c7b0b0 {
struct C_c7b0b0;
struct C_c7b0b0_1;
struct C_c7b0b0_2;
struct C_c7b0b0 {
    void f_c7b0b0(C_c7b0b0_2* x1);
    C_c7b0b0_1* m0;
    Owner* m8;
};
struct C_c7b0b0_1 {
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
    virtual unsigned v13(void*);
};
struct C_c7b0b0_2 {
    char _0[0x48];
    C_c7b0b0_1* m48;
    Owner* m50;
};
void sub_0c78630();
extern char data_1cb9a10;
void C_c7b0b0::f_c7b0b0(C_c7b0b0_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x0_4;
    Owner* x19_1;
    C_c7b0b0_1* x21_2;
    auto cw_ = [&]() INLINE {
        x19_1->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x1->m50;
    if (!x0_1) {
        goto Lc7b120;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto Lc7b124;
    }
n2:;
    x21_2 = x1->m48;
    sub_0c78630();
    if (!x21_2) {
        goto Lc7b128;
    }
n3:;
    cw.on = true;
    x0_4 = x21_2->v13(&data_1cb9a10);
    cw.on = false;
    if (!(x0_4 >> 0 & 1)) {
        goto Lc7b128;
    }
n4:;
    m0 = x21_2;
    m8 = x19_1;
    x19_1->__add_shared();
    goto Lc7b134;
Lc7b120:;
    x19_1 = nullptr;
Lc7b124:;
    sub_0c78630();
Lc7b128:;
    m0 = nullptr;
    m8 = nullptr;
    if (!x19_1) {
        goto Lc7b148;
    }
Lc7b134:;
    x19_1->__release_shared();
Lc7b148:;
}
}

namespace at_c7b6c0 {
struct C_c7b6c0 {
    void sub_0c79230(unsigned long);
    void f_c7b6c0(void* x1);
};
void sub_0c791b0(unsigned, void*, void*);
extern char data_16de442;
void C_c7b6c0::f_c7b6c0(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0c791b0((unsigned)x0_2, x1, &data_16de442);
    cw.on = false;
    sub_0c79230(x0_2);
}
}

namespace at_c7d270 {
struct C_c7d270_3;
struct C_c7d270;
struct C_c7d270_1;
struct C_c7d270_2;
struct C_c7d270_3 {
    void sub_002c060(unsigned);
};
struct C_c7d270 {
    void sub_001de40() noexcept;
    void f_c7d270() noexcept;
    char _0[0x260];
    C_c7d270_3 m260;
    char _261[0x18f];
    void* m3f0;
    Owner* m3f8;
    void* m400;
    Owner* m408;
    void* m410;
    Owner* m418;
    char _420[0x18];
    C_c7d270_1* m438;
    unsigned m440;
    char _444[0x19];
    unsigned char m45d;
};
struct C_c7d270_1 {
    char _0[0x8];
    C_c7d270_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c7d270_2 {
    void sub_10e98c0(unsigned) noexcept;
};
void C_c7d270::f_c7d270() noexcept {
    m260.sub_002c060(m45d);
    C_c7d270_1* x8_1 = m438;
    if (x8_1 && m440 == x8_1->m130) {
        C_c7d270_2* x0_2 = x8_1->m8;
        if (x0_2) {
            x0_2->sub_10e98c0(x8_1->m58);
        }
    }
    Owner* x0_3 = m418;
    m410 = nullptr;
    m418 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x20_1 = m408;
    m400 = nullptr;
    m408 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m3f8;
    m3f0 = nullptr;
    m3f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c7dcd0 {
struct C_c7dcd0_2;
struct C_c7dcd0;
struct C_c7dcd0_1;
struct C_c7dcd0_2 {
};
struct C_c7dcd0 {
    void f_c7dcd0();
    char _0[0x80];
    C_c7dcd0_1* m80;
    char _88[0x1d8];
    C_c7dcd0_2 m260;
    char _261[0x1fb];
    unsigned char m45c;
};
struct C_c7dcd0_1 {
    void sub_0fb68e0(void*);
};
void C_c7dcd0::f_c7dcd0() {
    if (m45c != 0) {
        C_c7dcd0_1* x8_2 = m80;
        if (x8_2) {
            x8_2->sub_0fb68e0(&m260);
            return;
        }
        return;
    }
}
}

namespace at_c7ea70 {
struct C_c7ea70_3;
struct C_c7ea70;
struct C_c7ea70_1;
struct C_c7ea70_2;
struct C_c7ea70_3 {
    void sub_002c060(unsigned);
};
struct C_c7ea70 {
    void f_c7ea70();
    char _0[0x260];
    C_c7ea70_3 m260;
    char _261[0x1d7];
    C_c7ea70_1* m438;
    unsigned m440;
};
struct C_c7ea70_1 {
    char _0[0x8];
    C_c7ea70_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c7ea70_2 {
    void sub_10e98c0(unsigned);
};
void C_c7ea70::f_c7ea70() {
    m260.sub_002c060(2);
    C_c7ea70_1* x8_1 = m438;
    if (!x8_1 || m440 != x8_1->m130) {
        return;
    }
    C_c7ea70_2* x0_2 = x8_1->m8;
    if (x0_2) {
        x0_2->sub_10e98c0(x8_1->m58);
        return;
    }
}
}

namespace at_c7eae0 {
struct C_c7eae0_6;
struct C_c7eae0;
struct C_c7eae0_7;
struct C_c7eae0_1;
struct C_c7eae0_2;
struct C_c7eae0_3;
struct C_c7eae0_4;
struct C_c7eae0_5;
struct C_c7eae0_6 {
};
struct C_c7eae0 {
    void f_c7eae0();
    char _0[0x80];
    C_c7eae0_1* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0x1c6];
    unsigned char m436;
    char _437[0x1];
    C_c7eae0_6 m438;
    char _439[0x1b];
    unsigned m454;
};
struct C_c7eae0_7 {
};
struct C_c7eae0_1 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_c7eae0_7 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_c7eae0_2 {
    void sub_002c060(unsigned);
    float sub_002c520();
    void sub_00a5a20(void*, void*, void*, float, float);
    V4 m0;
};
struct C_c7eae0_3 {
    V4 m0;
};
struct C_c7eae0_4 {
    void sub_009d3b0();
};
struct C_c7eae0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
C_c7eae0_3* sub_0c7e4a0(unsigned);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e51a3;
extern char data_1b50000;
extern C_c7eae0_4 data_1ca1d70;
extern C_c7eae0_5 data_1cab240;
extern char data_1cc6e10;
void C_c7eae0::f_c7eae0() {
    V4 q0_2;
    void* x1_2;
    C_c7eae0_1* x20_1;
    C_c7eae0_2 fr0;
    q0_2 = vMul(sub_0c7e4a0(m436)->m0, vMake(1.5f, 1.5f, 1.5f, 1.5f));
    fr0.m0 = vAdd(m260, q0_2);
    fr0.sub_002c060(2);
    fr0.sub_002c520();
    m454 = 0;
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
    *(void**)&fr0 = &data_16e51a3;
    *(unsigned long*)((char*)&fr0 + 8) = 24;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x1_2 = &x20_1->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    fr0.sub_00a5a20(x1_2, nullptr, &m438, 1.0f, 1.0f);
}
}

namespace at_c7f300 {
struct C_c7f300_1;
struct C_c7f300;
struct C_c7f300_1 {
    void sub_002c060(unsigned);
};
struct C_c7f300 {
    void f_c7f300();
    char _0[0x260];
    C_c7f300_1 m260;
    char _261[0x1fc];
    unsigned char m45d;
};
void C_c7f300::f_c7f300() {
    m260.sub_002c060(m45d);
}
}

}
// family 0x0c720d0 _ZN3per9at_c720d08C_c720d08f_c720d0EPv
// family 0x0c72970 _ZN3per9at_c729708C_c729708f_c72970EPNS0_10C_c72970_6EPNS0_10C_c72970_7E
// family 0x0c72d10 _ZN3per9at_c72d108f_c72d10Ev
// family 0x0c72f80 _ZN3per9at_c72f808f_c72f80Ev
// family 0x0c76270 _ZN3per9at_c762708C_c762708f_c76270Ev
// family 0x0c768d0 _ZN3per9at_c768d08f_c768d0Ev
// family 0x0c78230 _ZN3per9at_c782308C_c782308f_c78230Ev
// family 0x0c79150 _ZN3per9at_c791508C_c791508f_c79150EPv
// family 0x0c796a0 _ZN3per9at_c796a08f_c796a0EPv
// family 0x0c7a360 _ZN3per9at_c7a3608C_c7a3608f_c7a360Ev
// family 0x0c7a5d0 _ZN3per9at_c7a5d08f_c7a5d0EPNS0_10C_c7a5d0_0EPv
// family 0x0c7ab20 _ZN3per9at_c7ab208f_c7ab20EPNS0_10C_c7ab20_1EPvS3_
// family 0x0c7b0b0 _ZN3per9at_c7b0b08C_c7b0b08f_c7b0b0EPNS0_10C_c7b0b0_2E
// family 0x0c7b6c0 _ZN3per9at_c7b6c08C_c7b6c08f_c7b6c0EPv
// family 0x0c7d270 _ZN3per9at_c7d2708C_c7d2708f_c7d270Ev
// family 0x0c7dcd0 _ZN3per9at_c7dcd08C_c7dcd08f_c7dcd0Ev
// family 0x0c7ea70 _ZN3per9at_c7ea708C_c7ea708f_c7ea70Ev
// family 0x0c7eae0 _ZN3per9at_c7eae08C_c7eae08f_c7eae0Ev
// family 0x0c7f300 _ZN3per9at_c7f3008C_c7f3008f_c7f300Ev
