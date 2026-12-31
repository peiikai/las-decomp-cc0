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
#include "actor/copies.h"
#include "actor/steps.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_6b1bc0 {
struct C_6b1bc0_2;
struct C_6b1bc0;
struct C_6b1bc0_1;
struct C_6b1bc0_3;
struct C_6b1bc0_4;
struct C_6b1bc0_5;
struct C_6b1bc0_6;
struct C_6b1bc0_2 {
    void sub_06b2530(unsigned);
};
struct C_6b1bc0 {
    void f_6b1bc0();
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0xf2f];
    C_6b1bc0_2 mff0;
    char _ff1[0x32f];
    C_6b1bc0_3* m1320;
    char _1328[0x48];
    C_6b1bc0_4* m1370;
    char _1378[0x8];
    C_6b1bc0_5* m1380;
};
struct C_6b1bc0_1 {
    char _0[0x30];
    C_6b1bc0_6* m30;
    void* m38;
};
struct C_6b1bc0_3 {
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
    virtual void v17(unsigned);
};
struct C_6b1bc0_4 {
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
};
struct C_6b1bc0_5 {
    char _0[0x58];
    C_6b1bc0_1* m58;
};
struct C_6b1bc0_6 {
    void sub_10d5990(void*, unsigned, void*);
};
void C_6b1bc0::f_6b1bc0() {
    unsigned x1_1;
    if (mc0 == 3) {
        x1_1 = mbc;
    } else {
        x1_1 = 0;
    }
    m1320->v17(x1_1);
    C_6b1bc0_1* x8_5 = m1380->m58;
    if (x8_5) {
        x8_5->m30->sub_10d5990(x8_5->m38, 4, nullptr);
    }
    m1370->v24();
    mff0.sub_06b2530(0);
}
}

namespace at_6b2ab0 {
struct C_6b2ab0_3;
struct C_6b2ab0;
struct C_6b2ab0_1;
struct C_6b2ab0_2;
struct C_6b2ab0_3 {
    void sub_06b2530(unsigned);
    void sub_06b2bb0();
};
struct C_6b2ab0 {
    void f_6b2ab0();
    char _0[0x250];
    C_6b2ab0_2* m250;
    char _258[0xd98];
    C_6b2ab0_3 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x372];
    C_6b2ab0_1* m1370;
};
struct C_6b2ab0_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_6b2ab0_2 {
    unsigned sub_0023490(void*);
};
void C_6b2ab0::f_6b2ab0() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        if (mffd != 1) {
            mff0.sub_06b2530(1);
        }
    } else {
        C_6b2ab0_1* x0_5 = m1370;
        unsigned char x8_3 = topStep(x0_5->mcc);
        if (x0_5->mdb < x8_3) {
            unsigned x0_6 = x0_5->sub_01310e0(mffd);
            if (mffd != (unsigned char)x0_6) {
                mff0.sub_06b2530(x0_6);
            }
        }
    }
    mff0.sub_06b2bb0();
}
}

namespace at_6b3680 {
struct C_6b3680;
struct C_6b3680_1;
struct C_6b3680_2;
struct C_6b3680 {
    void f_6b3680();
    char _0[0x1340];
    C_6b3680_1* m1340;
    char _1348[0x68];
    void* m13b0;
    Owner* m13b8;
};
struct C_6b3680_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_6b3680_2 {
    void* m0;
    Owner* m8;
};
void C_6b3680::f_6b3680() {
    C_6b3680_1* x0_3;
    Owner* x19_2;
    Owner* x8_4;
    C_6b3680_2 fr0;
    if (!(m1340->v19(m13b0) >> 0 & 1)) {
        x0_3 = m1340;
        fr0.m0 = m13b0;
        x8_4 = m13b8;
        fr0.m8 = x8_4;
        if (x8_4) {
            x8_4->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_1e = fr0.m8;
            if (x20_1e) {
                x20_1e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3->v17(&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_6b3780 {
struct C_6b3780;
struct C_6b3780_1;
struct C_6b3780 {
    void f_6b3780();
    char _0[0x40];
    unsigned m40;
    char _44[0x12dc];
    C_6b3780_1* m1320;
};
struct C_6b3780_1 {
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
};
void C_6b3780::f_6b3780() {
    if (!(m40 >> 31 & 1)) {
        m1320->v16();
        return;
    }
}
}

namespace at_6b37a0 {
struct C_6b37a0;
struct C_6b37a0_1;
struct C_6b37a0_2;
struct C_6b37a0_3;
struct C_6b37a0_4;
struct C_6b37a0_5;
struct C_6b37a0_6;
struct C_6b37a0_7;
struct C_6b37a0_8;
struct C_6b37a0 {
    void f_6b37a0();
    char _0[0x1340];
    C_6b37a0_1* m1340;
    char _1348[0x8];
    C_6b37a0_7* m1350;
    char _1358[0x8];
    C_6b37a0_8* m1360;
    char _1368[0x18];
    C_6b37a0_3* m1380;
    char _1388[0x38];
    void* m13c0;
    Owner* m13c8;
};
struct C_6b37a0_1 {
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
struct C_6b37a0_2 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_6b37a0_3 {
    char _0[0x58];
    C_6b37a0_2* m58;
};
struct C_6b37a0_4 {
    void* m0;
    unsigned long m8;
};
struct C_6b37a0_5 {
    void* m0;
    unsigned long m8;
};
struct C_6b37a0_6 {
    void* m0;
    Owner* m8;
};
struct C_6b37a0_7 {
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
struct C_6b37a0_8 {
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
extern char data_16dc7a6;
extern char data_16dc7b9;
void C_6b37a0::f_6b37a0() {
    C_6b37a0_1* x0_1;
    C_6b37a0_2* x0_2;
    C_6b37a0_2* x0_3;
    Owner* x20_1;
    C_6b37a0_3* x20_2;
    Owner* x8_2;
    C_6b37a0_4 fr20;
    C_6b37a0_5 fr10;
    C_6b37a0_6 fr0;
    x0_1 = m1340;
    fr0.m0 = m13c0;
    x8_2 = m13c8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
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
    x20_2 = m1380;
    fr10.m0 = &data_16dc7a6;
    fr10.m8 = 8;
    x0_2 = x20_2->m58;
    if (x0_2) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_2->sub_10d4ee0(&fr20, &fr10);
        x0_3 = x20_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = 5;
        x0_3->sub_10d4410(&fr20, &fr10);
    }
    m1350->v21(0);
    m1360->v21(0);
}
}

namespace at_6b3ed0 {
struct C_6b3ed0_0;
struct C_6b3ed0_1;
struct C_6b3ed0_2;
struct C_6b3ed0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_6b3ed0_1* m20;
    char _28[0x8];
};
struct C_6b3ed0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_6b3ed0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1babe50;
void f_6b3ed0(void* x0, C_6b3ed0_2* x1) {
    C_6b3ed0_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1babe50;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_6b3ed0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_6b3ed0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_6b40b0 {
struct C_6b40b0;
struct C_6b40b0_1;
struct C_6b40b0_2;
struct C_6b40b0 {
    unsigned f_6b40b0();
    C_6b40b0_2* m0;
    Owner* m8;
};
struct C_6b40b0_1 {
    void sub_06aee60() noexcept;
};
struct C_6b40b0_2 {
    unsigned sub_06b3d10();
    void sub_0fac040();
};
unsigned C_6b40b0::f_6b40b0() {
    Owner* x0_1;
    C_6b40b0_1* x0_2;
    C_6b40b0_1* x19_1;
    C_6b40b0_2* x20_2;
    unsigned x20_3;
    auto cw_ = [&]() INLINE {
        x19_1->sub_06aee60();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (!x0_1) {
        goto L6b40f8;
    }
n1:;
    x0_2 = (C_6b40b0_1*)x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L6b40fc;
    }
n2:;
    x20_2 = m0;
    if (!x20_2 || !(x20_2->sub_06b3d10() >> 0 & 1)) {
        goto L6b40fc;
    }
n4:;
    cw.on = true;
    x20_2->sub_0fac040();
    cw.on = false;
    x20_3 = 0;
    goto L6b4100;
L6b40f8:;
    x19_1 = nullptr;
L6b40fc:;
    x20_3 = 1;
L6b4100:;
    x19_1->sub_06aee60();
    return x20_3;
}
}

namespace at_6b48a0 {
struct C_6b48a0_0;
struct C_6b48a0_1;
struct C_6b48a0_2;
struct C_6b48a0_0 {
    void* m0;
    Owner* m8;
};
struct C_6b48a0_1 {
    char _0[0x20];
    C_6b48a0_2* m20;
    void* m28;
};
struct C_6b48a0_2 {
    char _0[0xd];
    unsigned char md;
};
Two sub_00b3d40(unsigned, void*);
void sub_06aee60(void*);
Two f_6b48a0(C_6b48a0_0* x0, C_6b48a0_1* x1) {
    Owner* x19_1;
    Two x21_3;
    void* x9_1;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        x21_3.b = 0; x21_3.a = 3;
    } else {
        new ((void*)&x21_3) Two(sub_00b3d40(x1->m20->md, x1->m28));
    }
    sub_06aee60(x19_1);
    return x21_3;
}
}

namespace at_6b50d0 {
struct C_6b50d0;
struct C_6b50d0_1;
struct C_6b50d0 {
    void sub_06b5160(void*);
    void f_6b50d0(void* x1, void* x2);
};
struct C_6b50d0_1 {
    void* m0;
    char _8[0x180];
    void* m188;
    void* m190;
    char _198[0x8];
    void* m1a0;
    void* m1a8;
    unsigned m1b0;
    unsigned char m1b4;
};
void sub_0135e90(unsigned, void*, void*);
extern char data_1b5f318;
void C_6b50d0::f_6b50d0(void* x1, void* x2) {
    C_6b50d0_1* x0_2;
    void* x8_3;
    void* x9_3;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_6b50d0_1*)::operator new(448);
    cw.on = true;
    sub_0135e90((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m188 = nullptr;
    x0_2->m190 = nullptr;
    x0_2->m0 = &data_1b5f318;
    x8_3 = *(void**)&nn::util::Vector3f::ConstantZero;
    x9_3 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0_2->m1b0 = 0;
    x0_2->m1b4 = 0;
    x0_2->m1a0 = x8_3;
    x0_2->m1a8 = x9_3;
    sub_06b5160(x0_2);
}
}

namespace at_6b5610 {
struct C_6b5610;
struct C_6b5610_1;
struct C_6b5610 {
    void sub_06b56a0(void*);
    void f_6b5610(void* x1, void* x2);
};
struct C_6b5610_1 {
    void* m0;
    char _8[0x180];
    void* m188;
    void* m190;
    unsigned m198;
    char _19c[0x4];
    void* m1a0;
    void* m1a8;
    unsigned m1b0;
    unsigned char m1b4;
};
void sub_0135e90(unsigned, void*, void*);
extern char data_1b5f208;
void C_6b5610::f_6b5610(void* x1, void* x2) {
    C_6b5610_1* x0_2;
    void* x8_3;
    void* x9_3;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_6b5610_1*)::operator new(448);
    cw.on = true;
    sub_0135e90((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m188 = nullptr;
    x0_2->m198 = 0;
    x0_2->m190 = nullptr;
    x0_2->m0 = &data_1b5f208;
    x8_3 = *(void**)&nn::util::Vector3f::ConstantZero;
    x9_3 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0_2->m1b0 = 0;
    x0_2->m1a0 = x8_3;
    x0_2->m1a8 = x9_3;
    x0_2->m1b4 = 0;
    sub_06b56a0(x0_2);
}
}

namespace at_6bb880 {
struct C_6bb880_5;
struct C_6bb880_4;
struct C_6bb880;
struct C_6bb880_3;
struct C_6bb880_1;
struct C_6bb880_2;
struct C_6bb880_5 {
    void sub_06bba70(unsigned) noexcept;
};
struct C_6bb880_4 {
};
struct C_6bb880 {
    void f_6bb880() noexcept;
    char _0[0x80];
    C_6bb880_1* m80;
    char _88[0x1d8];
    C_6bb880_4 m260;
    char _261[0xd8f];
    C_6bb880_5 mff0;
    char _ff1[0x59b];
    unsigned m158c;
    unsigned m1590;
    char _1594[0x6c];
    C_6bb880_2* m1600;
    char _1608[0xf8];
    void* m1700;
    void* m1708;
    char _1710[0x20];
    unsigned char m1730;
};
struct C_6bb880_3 {
    char _0[0x10];
    V4 m10;
};
struct C_6bb880_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*) noexcept;
    char _0[0xb0];
    C_6bb880_3 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_6bb880_2 {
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
    char _8[0x268];
    unsigned char m270;
};
float lib_atan2f(float, float) __asm__("atan2f");
extern C_6bb880_3 data_1cc6e10;
void C_6bb880::f_6bb880() noexcept {
    V4 q0_12;
    C_6bb880_1* x0_1;
    C_6bb880_2* x0_2;
    C_6bb880_1* x20_1;
    unsigned long x8_14;
    C_6bb880_3* x8_2;
    void* x9_3;
    x0_1 = m80;
    if (!x0_1) {
        goto L6bba5c;
    }
n1:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    if (!x20_1) {
        goto L6bba5c;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto L6bba50;
    }
L6bb8b0:;
    x8_2 = &x20_1->mb0;
L6bb8b4:;
    q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_2->m10);
    x8_14 = (long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
    m158c = (unsigned)x8_14;
    m1590 = (unsigned)x8_14;
    x9_3 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1708 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1700 = x9_3;
    *(unsigned short*)((char*)this + 5909) = 0;
    x0_2 = m1600;
    x0_2->v24();
    m1600->m270 = 1;
    mff0.sub_06bba70(m1730);
    return;
L6bba50:;
    x20_1->sub_0fb63e0();
    goto L6bb8b0;
L6bba5c:;
    x8_2 = &data_1cc6e10;
    goto L6bb8b4;
}
}

namespace at_6bc950 {
struct C_6bc950_0;
struct C_6bc950_1;
struct C_6bc950_2;
struct C_6bc950_3;
struct C_6bc950_0 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_6bc950_1 {
    C_6bc950_2* m0;
    Owner* m8;
};
struct C_6bc950_2 {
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
    virtual void v18(void*);
};
struct C_6bc950_3 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x1514];
    C_6bc950_2* m15c0;
    Owner* m15c8;
};
void sub_06bc8f0(void*);
void sub_06c0c40(void*);
void f_6bc950(C_6bc950_3* x0, unsigned p1) {
    C_6bc950_0 fr10;
    C_6bc950_1 fr0;
    C_6bc950_2* x0_1 = x0->m15c0;
    Owner* x21_1 = x0->m15c8;
    if (x21_1) {
        x21_1->__add_shared();
    }
    if (x0_1) {
        unsigned x8_2 = x0->ma8;
        fr10.m0 = 0x91f737c8;
        fr10.m4 = x8_2;
        fr10.m8 = nullptr;
        x0_1->v18(&fr10);
    }
    sub_06bc8f0(x21_1);
    if ((p1 & 255) == 1) {
        C_6bc950_2* x8_6 = x0->m15c0;
        Owner* x19_2 = x0->m15c8;
        fr0.m0 = x8_6;
        fr0.m8 = x19_2;
        if (x19_2) {
            x19_2->__add_shared();
        }
        sub_06c0c40(&fr0);
        sub_06bc8f0(x19_2);
    }
}
}

namespace at_6bcad0 {
struct C_6bcad0;
struct C_6bcad0_1;
struct C_6bcad0_2;
struct C_6bcad0_3;
struct C_6bcad0_4;
struct C_6bcad0_5;
struct C_6bcad0 {
    void sub_06bc950(unsigned);
    void f_6bcad0();
    char _0[0x1580];
    void* m1580;
    char _1588[0x28];
    C_6bcad0_1* m15b0;
    char _15b8[0x8];
    C_6bcad0_5* m15c0;
    char _15c8[0x18];
    C_6bcad0_3* m15e0;
    char _15e8[0x8];
    C_6bcad0_2* m15f0;
    char _15f8[0xd8];
    void* m16d0;
    Owner* m16d8;
    char _16e0[0x20];
    Wide m1700;
};
struct C_6bcad0_1 {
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
struct C_6bcad0_2 {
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
struct C_6bcad0_3 {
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
struct C_6bcad0_4 {
    void* m0;
    Owner* m8;
};
struct C_6bcad0_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6bcad0::f_6bcad0() {
    C_6bcad0_1* x0_1;
    C_6bcad0_2* x0_2;
    C_6bcad0_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_6bcad0_4 fr0;
    x0_1 = m15b0;
    fr0.m0 = m16d0;
    x8_2 = m16d8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m15f0;
    m1580 = nullptr;
    x0_2->v21(1);
    m15c0->m1c4 = 1;
    x0_3 = m15e0;
    x0_3->v21(0);
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
}
}

namespace at_6bcc20 {
struct C_6bcc20_2;
struct C_6bcc20;
struct C_6bcc20_1;
struct C_6bcc20_3;
struct C_6bcc20_2 {
    void sub_06bba70(unsigned);
};
struct C_6bcc20 {
    void f_6bcc20();
    char _0[0xff0];
    C_6bcc20_2 mff0;
    char _ff1[0x60f];
    C_6bcc20_1* m1600;
};
struct C_6bcc20_1 {
    char _0[0x160];
    C_6bcc20_3* m160;
    char _168[0x124];
    float m28c;
};
struct C_6bcc20_3 {
    char _0[0x4];
    float m4;
};
void C_6bcc20::f_6bcc20() {
    C_6bcc20_1* x8_1 = m1600;
    float s0_1 = x8_1->m160->m4;
    if (!(x8_1->m28c <= s0_1 * s0_1)) {
        return;
    }
    mff0.sub_06bba70(3);
}
}

namespace at_6bcc50 {
struct C_6bcc50;
struct C_6bcc50_1;
struct C_6bcc50_2;
struct C_6bcc50_3;
struct C_6bcc50_4;
struct C_6bcc50_5;
struct C_6bcc50 {
    void sub_06bc950(unsigned);
    void f_6bcc50();
    char _0[0x1580];
    void* m1580;
    char _1588[0x28];
    C_6bcc50_1* m15b0;
    char _15b8[0x8];
    C_6bcc50_5* m15c0;
    char _15c8[0x18];
    C_6bcc50_3* m15e0;
    char _15e8[0x8];
    C_6bcc50_2* m15f0;
    char _15f8[0xc8];
    void* m16c0;
    Owner* m16c8;
    char _16d0[0x30];
    Wide m1700;
};
struct C_6bcc50_1 {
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
struct C_6bcc50_2 {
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
struct C_6bcc50_3 {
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
struct C_6bcc50_4 {
    void* m0;
    Owner* m8;
};
struct C_6bcc50_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6bcc50::f_6bcc50() {
    C_6bcc50_1* x0_1;
    C_6bcc50_2* x0_2;
    C_6bcc50_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_6bcc50_4 fr0;
    x0_1 = m15b0;
    fr0.m0 = m16c0;
    x8_2 = m16c8;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m15f0;
    m1580 = nullptr;
    x0_2->v21(0);
    x0_3 = m15e0;
    x0_3->v21(0);
    m15c0->m1c4 = 1;
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
}
}

namespace at_6bcda0 {
struct C_6bcda0_2;
struct C_6bcda0;
struct C_6bcda0_1;
struct C_6bcda0_3;
struct C_6bcda0_2 {
    void sub_06bba70(unsigned);
};
struct C_6bcda0 {
    void f_6bcda0();
    char _0[0xff0];
    C_6bcda0_2 mff0;
    char _ff1[0x60f];
    C_6bcda0_3* m1600;
};
struct C_6bcda0_1 {
    float m0;
};
struct C_6bcda0_3 {
    char _0[0x28c];
    float m28c;
};
extern C_6bcda0_1 data_16afe14;
void C_6bcda0::f_6bcda0() {
    if (!(m1600->m28c <= data_16afe14.m0)) {
        return;
    }
    mff0.sub_06bba70(4);
}
}

namespace at_6bcdd0 {
struct C_6bcdd0;
struct C_6bcdd0_1;
struct C_6bcdd0_2;
struct C_6bcdd0_3;
struct C_6bcdd0_4;
struct C_6bcdd0_5;
struct C_6bcdd0 {
    void sub_06bc950(unsigned);
    void f_6bcdd0();
    char _0[0x1580];
    void* m1580;
    char _1588[0x28];
    C_6bcdd0_1* m15b0;
    char _15b8[0x8];
    C_6bcdd0_5* m15c0;
    char _15c8[0x18];
    C_6bcdd0_3* m15e0;
    char _15e8[0x8];
    C_6bcdd0_2* m15f0;
    char _15f8[0xa8];
    void* m16a0;
    Owner* m16a8;
    char _16b0[0x50];
    Wide m1700;
};
struct C_6bcdd0_1 {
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
struct C_6bcdd0_2 {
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
struct C_6bcdd0_3 {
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
struct C_6bcdd0_4 {
    void* m0;
    Owner* m8;
};
struct C_6bcdd0_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6bcdd0::f_6bcdd0() {
    C_6bcdd0_1* x0_1;
    C_6bcdd0_2* x0_2;
    C_6bcdd0_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_6bcdd0_4 fr0;
    x0_1 = m15b0;
    fr0.m0 = m16a0;
    x8_2 = m16a8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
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
    x0_2 = m15f0;
    m1580 = nullptr;
    x0_2->v21(1);
    m15c0->m1c4 = 1;
    x0_3 = m15e0;
    x0_3->v21(0);
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
}
}

namespace at_6bcf10 {
struct C_6bcf10_5;
struct C_6bcf10;
struct C_6bcf10_1;
struct C_6bcf10_2;
struct C_6bcf10_3;
struct C_6bcf10_4;
struct C_6bcf10_6;
struct C_6bcf10_5 {
    void sub_06bba70(unsigned);
};
struct C_6bcf10 {
    void f_6bcf10();
    char _0[0xff0];
    C_6bcf10_5 mff0;
    char _ff1[0x5cf];
    C_6bcf10_6* m15c0;
    char _15c8[0x48];
    C_6bcf10_3* m1610;
};
struct C_6bcf10_1 {
    void* m0;
    unsigned long m8;
};
struct C_6bcf10_2 {
    void* m0;
    unsigned long m8;
};
struct C_6bcf10_3 {
    char _0[0x58];
    C_6bcf10_4* m58;
};
struct C_6bcf10_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_6bcf10_6 {
    char _0[0x288];
    unsigned char m288;
};
extern char data_16b8148;
extern char data_16dc7b9;
void C_6bcf10::f_6bcf10() {
    C_6bcf10_1 fr10;
    C_6bcf10_2 fr0;
    if (m15c0->m288 != 0) {
        C_6bcf10_3* x20_1 = m1610;
        fr0.m0 = &data_16b8148;
        fr0.m8 = 12;
        C_6bcf10_4* x0_1 = x20_1->m58;
        if (x0_1) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_1->sub_10d4ee0(&fr10, &fr0);
            C_6bcf10_4* x0_2 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_2->sub_10d4410(&fr10, &fr0);
        }
        mff0.sub_06bba70(0);
    }
}
}

namespace at_6bd350 {
struct C_6bd350;
struct C_6bd350_1;
struct C_6bd350_2;
struct C_6bd350_3;
struct C_6bd350_4;
struct C_6bd350_5;
struct C_6bd350 {
    void sub_06bc950(unsigned);
    void f_6bd350();
    char _0[0x1580];
    void* m1580;
    char _1588[0x28];
    C_6bd350_1* m15b0;
    char _15b8[0x8];
    C_6bd350_5* m15c0;
    char _15c8[0x18];
    C_6bd350_3* m15e0;
    char _15e8[0x8];
    C_6bd350_2* m15f0;
    char _15f8[0xe8];
    void* m16e0;
    Owner* m16e8;
    char _16f0[0x10];
    Wide m1700;
};
struct C_6bd350_1 {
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
struct C_6bd350_2 {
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
struct C_6bd350_3 {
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
struct C_6bd350_4 {
    void* m0;
    Owner* m8;
};
struct C_6bd350_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6bd350::f_6bd350() {
    C_6bd350_1* x0_1;
    C_6bd350_2* x0_2;
    C_6bd350_3* x0_3;
    Owner* x20_1;
    Owner* x8_2;
    C_6bd350_4 fr0;
    x0_1 = m15b0;
    fr0.m0 = m16e0;
    x8_2 = m16e8;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m15f0;
    m1580 = nullptr;
    x0_2->v21(0);
    x0_3 = m15e0;
    x0_3->v21(0);
    m15c0->m1c4 = 1;
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
}
}

namespace at_6bd4a0 {
struct C_6bd4a0_1;
struct C_6bd4a0;
struct C_6bd4a0_2;
struct C_6bd4a0_1 {
    void sub_06bba70(unsigned);
};
struct C_6bd4a0 {
    void f_6bd4a0();
    char _0[0xff0];
    C_6bd4a0_1 mff0;
    char _ff1[0x5bf];
    C_6bd4a0_2* m15b0;
};
struct C_6bd4a0_2 {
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
void C_6bd4a0::f_6bd4a0() {
    if (m15b0->v23(0) >> 0 & 1) {
        mff0.sub_06bba70(0);
        return;
    }
}
}

namespace at_6bd4f0 {
struct C_6bd4f0;
struct C_6bd4f0_1;
struct C_6bd4f0_2;
struct C_6bd4f0_3;
struct C_6bd4f0 {
    void sub_06bc950(unsigned);
    void f_6bd4f0();
    char _0[0x1580];
    void* m1580;
    char _1588[0x28];
    C_6bd4f0_1* m15b0;
    char _15b8[0x38];
    C_6bd4f0_2* m15f0;
    char _15f8[0x88];
    void* m1680;
    Owner* m1688;
    char _1690[0x70];
    Wide m1700;
};
struct C_6bd4f0_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_6bd4f0_2 {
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
struct C_6bd4f0_3 {
    void* m0;
    Owner* m8;
};
void C_6bd4f0::f_6bd4f0() {
    C_6bd4f0_1* x0_1;
    C_6bd4f0_2* x0_3;
    C_6bd4f0_1* x0_5;
    void* x1_1;
    Owner* x20_1;
    Owner* x8_9;
    C_6bd4f0_3 fr0;
    x0_1 = m15b0;
    x1_1 = m1680;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_5 = m15b0;
        fr0.m0 = m1680;
        x8_9 = m1688;
        fr0.m8 = x8_9;
        if (x8_9) {
            x8_9->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    x0_3 = m15f0;
    m1580 = nullptr;
    x0_3->v21(1);
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
}
}

namespace at_6bd630 {
struct C_6bd630_1;
struct C_6bd630;
struct C_6bd630_2;
struct C_6bd630_1 {
    void sub_06bba70(unsigned);
};
struct C_6bd630 {
    void sub_06bf6e0(unsigned);
    void f_6bd630();
    char _0[0xff0];
    C_6bd630_1 mff0;
    char _ff1[0x5bf];
    C_6bd630_2* m15b0;
};
struct C_6bd630_2 {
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
void C_6bd630::f_6bd630() {
    if (m15b0->v23(0) >> 0 & 1) {
        mff0.sub_06bba70(6);
    }
    sub_06bf6e0(0);
}
}

namespace at_6bd680 {
struct C_6bd680;
struct C_6bd680_1;
struct C_6bd680_2;
struct C_6bd680_3;
struct C_6bd680 {
    void sub_06bc950(unsigned);
    void f_6bd680(unsigned char p1);
    char _0[0x1550];
    unsigned long m1550;
    char _1558[0x28];
    void* m1580;
    char _1588[0x28];
    C_6bd680_1* m15b0;
    char _15b8[0x38];
    C_6bd680_2* m15f0;
    char _15f8[0x78];
    void* m1670;
    Owner* m1678;
    char _1680[0x80];
    Wide m1700;
};
struct C_6bd680_1 {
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
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_6bd680_2 {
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
struct C_6bd680_3 {
    void* m0;
    Owner* m8;
};
void C_6bd680::f_6bd680(unsigned char p1) {
    C_6bd680_1* x0_1;
    C_6bd680_2* x0_3;
    C_6bd680_1* x0_5;
    void* x1_1;
    Owner* x21_1;
    Owner* x8_13;
    C_6bd680_3 fr0;
    x0_1 = m15b0;
    x1_1 = m1670;
    if (!(x0_1->v19(x1_1) >> 0 & 1)) {
        x0_5 = m15b0;
        fr0.m0 = m1670;
        x8_13 = m1678;
        fr0.m8 = x8_13;
        if (x8_13) {
            x8_13->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_5->v17(&fr0, 0.05000000074505806f, 0.0f);
        c4.on = false;
        }
        x21_1 = fr0.m8;
        if (x21_1) {
            x21_1->__release_shared();
        }
    }
    x0_3 = m15f0;
    m1580 = nullptr;
    x0_3->v21(1);
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    sub_06bc950(0);
    if (p1 <= 11) {
        m1550 = 0x300003eaaaaabul;
    }
}
}

namespace at_6bd7f0 {
struct C_6bd7f0_1;
struct C_6bd7f0;
struct C_6bd7f0_1 {
    void sub_06bba70(unsigned);
};
struct C_6bd7f0 {
    void sub_06bf6e0(unsigned);
    void f_6bd7f0();
    char _0[0xff0];
    C_6bd7f0_1 mff0;
    char _ff1[0x563];
    short m1554;
    short m1556;
};
void C_6bd7f0::f_6bd7f0() {
    if ((int)m1554 >= (int)m1556) {
        mff0.sub_06bba70(7);
    }
    sub_06bf6e0(0);
}
}

namespace at_6bdd10 {
struct C_6bdd10_2;
struct C_6bdd10;
struct C_6bdd10_1;
struct C_6bdd10_2 {
    void sub_06bba70(unsigned);
};
struct C_6bdd10 {
    void sub_06bf590();
    void f_6bdd10();
    char _0[0xff0];
    C_6bdd10_2 mff0;
    char _ff1[0x563];
    short m1554;
    short m1556;
    char _1558[0x58];
    C_6bdd10_1* m15b0;
    char _15b8[0x15d];
    unsigned char m1715;
    unsigned char m1716;
};
struct C_6bdd10_1 {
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
    virtual bool v23(unsigned);
};
void C_6bdd10::f_6bdd10() {
    if ((unsigned long)m1715 >> 2 & 1 || !((unsigned long)m1716 >> 2 & 1)) {
        if ((int)m1554 < (int)m1556) {
            sub_06bf590();
            C_6bdd10_1* x0_2 = m15b0;
            if (x0_2->v23(0)) {
                mff0.sub_06bba70(8);
                return;
            }
            return;
        }
        mff0.sub_06bba70(9);
        return;
    }
    mff0.sub_06bba70(11);
}
}

namespace at_6bdda0 {
struct C_6bdda0;
struct C_6bdda0_1;
struct C_6bdda0_2;
struct C_6bdda0 {
    void sub_06bc950(unsigned);
    void f_6bdda0();
    char _0[0x15b0];
    C_6bdda0_1* m15b0;
    char _15b8[0xa8];
    void* m1660;
    Owner* m1668;
};
struct C_6bdda0_1 {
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
struct C_6bdda0_2 {
    void* m0;
    Owner* m8;
};
void C_6bdda0::f_6bdda0() {
    C_6bdda0_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_6bdda0_2 fr0;
    x0_1 = m15b0;
    fr0.m0 = m1660;
    x8_2 = m1668;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_06bc950(1);
}
}

namespace at_6bdea0 {
struct C_6bdea0_1;
struct C_6bdea0;
struct C_6bdea0_1 {
    void sub_06bba70(unsigned);
};
struct C_6bdea0 {
    void sub_06bf590();
    void f_6bdea0();
    char _0[0xff0];
    C_6bdea0_1 mff0;
    char _ff1[0x563];
    short m1554;
    short m1556;
    char _1558[0x1bd];
    unsigned char m1715;
    unsigned char m1716;
};
void C_6bdea0::f_6bdea0() {
    if ((unsigned long)m1715 >> 2 & 1 || !((unsigned long)m1716 >> 2 & 1)) {
        if ((int)m1554 < (int)m1556) {
            sub_06bf590();
            return;
        }
        mff0.sub_06bba70(9);
        return;
    }
    mff0.sub_06bba70(11);
}
}

namespace at_6bdef0 {
struct C_6bdef0;
struct C_6bdef0_1;
struct C_6bdef0_2;
struct C_6bdef0 {
    void sub_06bc950(unsigned);
    void f_6bdef0(unsigned char p1);
    char _0[0x1550];
    unsigned long m1550;
    char _1558[0x58];
    C_6bdef0_1* m15b0;
    char _15b8[0xa8];
    void* m1660;
    Owner* m1668;
    char _1670[0x90];
    Wide m1700;
};
struct C_6bdef0_1 {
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
struct C_6bdef0_2 {
    void* m0;
    Owner* m8;
};
void C_6bdef0::f_6bdef0(unsigned char p1) {
    C_6bdef0_1* x0_2;
    Owner* x20_1;
    Owner* x8_9;
    C_6bdef0_2 fr0;
    if (p1 != 8) {
        x0_2 = m15b0;
        fr0.m0 = m1660;
        x8_9 = m1668;
        fr0.m8 = x8_9;
        if (x8_9) {
            x8_9->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_2->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
    put16(m1700, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1550 = 0xc00003daaaaabul;
    sub_06bc950(1);
}
}

namespace at_6be020 {
struct C_6be020_1;
struct C_6be020;
struct C_6be020_1 {
    void sub_06bba70(unsigned);
};
struct C_6be020 {
    void f_6be020();
    char _0[0xff0];
    C_6be020_1 mff0;
    char _ff1[0x563];
    short m1554;
    short m1556;
    char _1558[0x1be];
    unsigned char m1716;
};
void C_6be020::f_6be020() {
    if (!((unsigned long)m1716 >> 2 & 1)) {
        if ((int)m1554 < (int)m1556) {
            return;
        }
        mff0.sub_06bba70(10);
        return;
    }
    mff0.sub_06bba70(11);
}
}

namespace at_6be060 {
struct C_6be060;
struct C_6be060_1;
struct C_6be060_2;
struct C_6be060_3;
struct C_6be060_4;
struct C_6be060_5;
struct C_6be060 {
    void sub_06bc950(unsigned);
    void f_6be060();
    char _0[0x1550];
    unsigned long m1550;
    char _1558[0x58];
    C_6be060_1* m15b0;
    char _15b8[0x8];
    C_6be060_5* m15c0;
    char _15c8[0x18];
    C_6be060_3* m15e0;
    char _15e8[0x8];
    C_6be060_2* m15f0;
    char _15f8[0x58];
    void* m1650;
    Owner* m1658;
    char _1660[0xa0];
    void* m1700;
    void* m1708;
};
struct C_6be060_1 {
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
struct C_6be060_2 {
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
struct C_6be060_3 {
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
struct C_6be060_4 {
    void* m0;
    Owner* m8;
};
struct C_6be060_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_6be060::f_6be060() {
    C_6be060_1* x0_1;
    C_6be060_2* x0_2;
    C_6be060_3* x0_3;
    Owner* x20_1;
    void* x8_11;
    Owner* x8_2;
    void* x9_4;
    C_6be060_4 fr0;
    x0_1 = m15b0;
    fr0.m0 = m1650;
    x8_2 = m1658;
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
    x0_1->v17(&fr0, 0.10000000149011612f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m15f0;
    x0_2->v21(0);
    m15c0->m1c4 = 0;
    x9_4 = *(void**)&nn::util::Vector3f::ConstantZero;
    x8_11 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0_3 = m15e0;
    m1708 = x8_11;
    m1700 = x9_4;
    m1550 = 0x400003e800000ul;
    x0_3->v21(0);
    sub_06bc950(1);
}
}

namespace at_6be270 {
struct C_6be270;
struct C_6be270_1;
struct C_6be270_2;
struct C_6be270_3;
struct C_6be270_4;
struct C_6be270_5;
struct C_6be270_6;
struct C_6be270 {
    void sub_06bc950(unsigned);
    void sub_06bf500();
    void f_6be270(unsigned char p1);
    char _0[0x15b0];
    C_6be270_3* m15b0;
    char _15b8[0x8];
    C_6be270_5* m15c0;
    char _15c8[0x18];
    C_6be270_2* m15e0;
    char _15e8[0x8];
    C_6be270_1* m15f0;
    char _15f8[0x8];
    C_6be270_6* m1600;
    char _1608[0x48];
    void* m1650;
    Owner* m1658;
    char _1660[0xa0];
    void* m1700;
    void* m1708;
    char _1710[0x4];
    unsigned char m1714;
};
struct C_6be270_1 {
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
struct C_6be270_2 {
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
struct C_6be270_3 {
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
struct C_6be270_4 {
    void* m0;
    Owner* m8;
};
struct C_6be270_5 {
    char _0[0x1c4];
    unsigned char m1c4;
};
struct C_6be270_6 {
    char _0[0x270];
    unsigned char m270;
};
void C_6be270::f_6be270(unsigned char p1) {
    C_6be270_1* x0_1;
    C_6be270_2* x0_2;
    C_6be270_3* x0_4;
    Owner* x20_2;
    Owner* x8_12;
    void* x8_7;
    C_6be270_4 fr0;
    sub_06bf500();
    m1600->m270 = 1;
    if (p1 != 10) {
        x0_4 = m15b0;
        fr0.m0 = m1650;
        x8_12 = m1658;
        fr0.m8 = x8_12;
        if (x8_12) {
            x8_12->__add_shared();
        }
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_3e = fr0.m8;
            if (x20_3e) {
                x20_3e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_4->v17(&fr0, 0.10000000149011612f, 0.0f);
        c4.on = false;
        }
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    x0_1 = m15f0;
    x0_1->v21(1);
    m15c0->m1c4 = 1;
    x8_7 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    x0_2 = m15e0;
    m1700 = *(void**)&nn::util::Vector3f::ConstantZero;
    m1708 = x8_7;
    x0_2->v21(1);
    sub_06bc950(0);
    m1714 = 0;
}
}

namespace at_6be3e0 {
struct C_6be3e0_1;
struct C_6be3e0;
struct C_6be3e0_2;
struct C_6be3e0_1 {
    void sub_06bba70(unsigned);
};
struct C_6be3e0 {
    void f_6be3e0();
    char _0[0xff0];
    C_6be3e0_1 mff0;
    char _ff1[0x5bf];
    C_6be3e0_2* m15b0;
};
struct C_6be3e0_2 {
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
void C_6be3e0::f_6be3e0() {
    if (m15b0->v23(0) >> 0 & 1) {
        mff0.sub_06bba70(3);
        return;
    }
}
}

namespace at_6bf2a0 {
struct C_6bf2a0;
struct C_6bf2a0_1;
struct C_6bf2a0_2;
struct C_6bf2a0_3;
struct C_6bf2a0 {
    void f_6bf2a0() noexcept;
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x14df];
    C_6bf2a0_1* m15a0;
    char _15a8[0x98];
    C_6bf2a0_3* m1640;
    char _1648[0xe8];
    unsigned char m1730;
};
struct C_6bf2a0_1 {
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
    virtual void v28(unsigned);
};
struct C_6bf2a0_2 {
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
struct C_6bf2a0_3 {
    char _0[0x58];
    C_6bf2a0_2* m58;
    char _60[0x88];
    unsigned char me8;
};
void C_6bf2a0::f_6bf2a0() noexcept {
    C_6bf2a0_1* x0_1;
    C_6bf2a0_2* x0_2;
    C_6bf2a0_1* x0_3;
    bool x8_11;
    C_6bf2a0_3* x8_5;
    unsigned x8_7;
    m1730 = 1;
    x0_1 = m15a0;
    x0_1->v28(1);
    x8_5 = m1640;
    x0_2 = x8_5->m58;
    x8_5->me8 = 0;
    if (x0_2) {
        x8_11 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 & 0xfffffffe;
        if (x8_11 != isActive((const void*)x0_2)) {
            x0_2->v10();
        }
    }
    if (mc0 == 3) {
        x8_7 = mbc;
        if (x8_7 != 2) {
            if (x8_7 == 1) {
                m1730 = 0;
            }
        } else {
            m1730 = x8_7;
            x0_3 = m15a0;
            x0_3->v28(0);
            m1640->me8 = 1;
        }
    }
}
}

namespace at_6bf9d0 {
struct Own;
struct C_6bf9d0;
struct C_6bf9d0_1;
struct C_6bf9d0_2;
struct C_6bf9d0_3;
struct C_6bf9d0_4;
struct C_6bf9d0_5;
struct C_6bf9d0_6;
struct C_6bf9d0 {
    void f_6bf9d0();
    char _0[0x80];
    C_6bf9d0_4* m80;
    Owner* m88;
    char _90[0x14c0];
    unsigned long m1550;
    char _1558[0x28];
    float m1580;
    float m1584;
    char _1588[0x8];
    unsigned m1590;
    char _1594[0x15c];
    unsigned char m16f0;
};
struct C_6bf9d0_1 {
    char _0[0x4b8];
    C_6bf9d0_2* m4b8;
    Owner* m4c0;
};
struct C_6bf9d0_2 {
    char _0[0x80];
    C_6bf9d0_3* m80;
    Owner* m88;
};
struct C_6bf9d0_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6bf9d0_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    V4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_6bf9d0_5 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_6bf9d0_6 {
    float m0;
};
void sub_0007370();
void sub_001bcf0();
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_6bf9d0_5 data_1c341f8;
extern C_6bf9d0_6 data_1cc6e80;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_6bf9d0::f_6bf9d0() {
    unsigned x9_1 = data_1c341f8.m0;
    data_1c341f8.m0 = data_1c341f8.m4;
    unsigned x11_1 = data_1c341f8.mc;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    data_1c341f8.m4 = data_1c341f8.m8;
    data_1c341f8.m8 = x11_1;
    data_1c341f8.mc = x9_5;
    m16f0 = x9_5 & 7;
    C_6bf9d0_1* x20_1 = (C_6bf9d0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_6bf9d0_2* x8_4 = x20_1->m4b8;
    Owner* x22_1 = x20_1->m4c0;
    if (x22_1) {
        x22_1->__add_shared();
    }
    C_6bf9d0_3* x21_2 = x8_4->m80;
    Owner* x20_2 = x8_4->m88;
    if (x20_2) {
        x20_2->__add_shared();
    }
    if (x22_1) {
        x22_1->__release_shared();
    }
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x21_2, (Owner*)x20_2))) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
        }
        C_6bf9d0_4* x22_3 = m80;
        Owner* x23_1 = m88;
        if (x23_1) {
            x23_1->__add_shared();
        }
        if (x22_3->me0 != 0) {
            [&]() INLINE noexcept { x22_3->sub_0fb63e0(); }();
        }
        if (x23_1) {
            x23_1->__release_shared();
        }
        V4 q0_3 = vMix(vSub(x21_2->mb0, x22_3->mb0), vOne(0.0f), 0, 4, 2, 3);
        if (vGet(vSqrt(vDots(q0_3, q0_3)), 0) <= 4.0f) {
            V4 q0_5 = vUnit(q0_3);
            m16f0 = (unsigned)(long)(atan2f(vGet(q0_5, 0), vGet(q0_5, 2)) * 2147483648.0f / 3.1415927410125732f) + 268435456 >> 29;
        }
    }
    float s0_10 = data_1cc6e80.m0 * 3.0f;
    m1580 = s0_10;
    m1584 = s0_10;
    m1590 = m16f0 << 29;
    m1550 = 0x3c00003c888889ul;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

}
// family 0x06b1bc0 _ZN3per9at_6b1bc08C_6b1bc08f_6b1bc0Ev
// family 0x06b2ab0 _ZN3per9at_6b2ab08C_6b2ab08f_6b2ab0Ev
// family 0x06b3680 _ZN3per9at_6b36808C_6b36808f_6b3680Ev
// family 0x06b3780 _ZN3per9at_6b37808C_6b37808f_6b3780Ev
// family 0x06b37a0 _ZN3per9at_6b37a08C_6b37a08f_6b37a0Ev
// family 0x06b3ed0 _ZN3per9at_6b3ed08f_6b3ed0EPvPNS0_10C_6b3ed0_2E
// family 0x06b40b0 _ZN3per9at_6b40b08C_6b40b08f_6b40b0Ev
// family 0x06b48a0 _ZN3per9at_6b48a08f_6b48a0EPNS0_10C_6b48a0_0EPNS0_10C_6b48a0_1E
// family 0x06b50d0 _ZN3per9at_6b50d08C_6b50d08f_6b50d0EPvS2_
// family 0x06b5610 _ZN3per9at_6b56108C_6b56108f_6b5610EPvS2_
// family 0x06bb880 _ZN3per9at_6bb8808C_6bb8808f_6bb880Ev
// family 0x06bc950 _ZN3per9at_6bc9508f_6bc950EPNS0_10C_6bc950_3Ej
// family 0x06bcad0 _ZN3per9at_6bcad08C_6bcad08f_6bcad0Ev
// family 0x06bcc20 _ZN3per9at_6bcc208C_6bcc208f_6bcc20Ev
// family 0x06bcc50 _ZN3per9at_6bcc508C_6bcc508f_6bcc50Ev
// family 0x06bcda0 _ZN3per9at_6bcda08C_6bcda08f_6bcda0Ev
// family 0x06bcdd0 _ZN3per9at_6bcdd08C_6bcdd08f_6bcdd0Ev
// family 0x06bcf10 _ZN3per9at_6bcf108C_6bcf108f_6bcf10Ev
// family 0x06bd350 _ZN3per9at_6bd3508C_6bd3508f_6bd350Ev
// family 0x06bd4a0 _ZN3per9at_6bd4a08C_6bd4a08f_6bd4a0Ev
// family 0x06bd4f0 _ZN3per9at_6bd4f08C_6bd4f08f_6bd4f0Ev
// family 0x06bd630 _ZN3per9at_6bd6308C_6bd6308f_6bd630Ev
// family 0x06bd680 _ZN3per9at_6bd6808C_6bd6808f_6bd680Eh
// family 0x06bd7f0 _ZN3per9at_6bd7f08C_6bd7f08f_6bd7f0Ev
// family 0x06bdd10 _ZN3per9at_6bdd108C_6bdd108f_6bdd10Ev
// family 0x06bdda0 _ZN3per9at_6bdda08C_6bdda08f_6bdda0Ev
// family 0x06bdea0 _ZN3per9at_6bdea08C_6bdea08f_6bdea0Ev
// family 0x06bdef0 _ZN3per9at_6bdef08C_6bdef08f_6bdef0Eh
// family 0x06be020 _ZN3per9at_6be0208C_6be0208f_6be020Ev
// family 0x06be060 _ZN3per9at_6be0608C_6be0608f_6be060Ev
// family 0x06be270 _ZN3per9at_6be2708C_6be2708f_6be270Eh
// family 0x06be3e0 _ZN3per9at_6be3e08C_6be3e08f_6be3e0Ev
// family 0x06bf2a0 _ZN3per9at_6bf2a08C_6bf2a08f_6bf2a0Ev
// family 0x06bf9d0 _ZN3per9at_6bf9d08C_6bf9d08f_6bf9d0Ev
