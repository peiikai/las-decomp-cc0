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
#include "actor/length.h"
#include "actor/random.h"
#include "actor/holds.h"

namespace per {
namespace at_b52120 {
struct C_b52120 {
    void sub_001bdb0(void*);
    void f_b52120(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    void* m2f0;
    unsigned char m2f8;
    char _2f9[0x7];
    void* m300;
    unsigned m308;
    unsigned char m30c;
    char _30d[0x23];
    void* m330;
    char _338[0x8];
    void* m340;
    char _348[0x90];
    void* m3d8;
    unsigned char m3e0;
    char _3e1[0x7];
    void* m3e8;
    void* m3f0;
    void* m3f8;
    unsigned m400;
};
extern char data_1b537d0;
extern char data_1bff8b0;
extern char data_1bff9e8;
void C_b52120::f_b52120(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bff8b0;
    m308 = 0;
    m30c = 0;
    m2f8 = 0;
    m2f0 = nullptr;
    m2e8 = nullptr;
    m2e0 = nullptr;
    m2d8 = nullptr;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    *(unsigned short*)((char*)this + 781) = 65535;
    m300 = &data_1bff9e8;
    m3d8 = &data_1b537d0;
    unsigned x8_9 = ma4 | 4097;
    m330 = nullptr;
    m340 = nullptr;
    m3e0 = 0;
    m400 = 0;
    m3f8 = nullptr;
    m3f0 = nullptr;
    m3e8 = nullptr;
    ma4 = x8_9;
}
}

namespace at_b53280 {
struct C_b53280_3;
struct C_b53280_2;
struct C_b53280;
struct C_b53280_1;
struct C_b53280_3 {
    void sub_0b532d0(unsigned);
};
struct C_b53280_2 {
};
struct C_b53280 {
    void f_b53280();
    char _0[0x80];
    C_b53280_1* m80;
    char _88[0x1d8];
    C_b53280_2 m260;
    char _261[0x97];
    unsigned char m2f8;
    char _2f9[0x7];
    C_b53280_3 m300;
};
struct C_b53280_1 {
    void sub_0fb68e0(void*);
};
void C_b53280::f_b53280() {
    if (m2f8 != 0) {
        m300.sub_0b532d0(2);
    } else {
        m300.sub_0b532d0(0);
    }
    C_b53280_1* x0_2 = m80;
    if (x0_2) {
        x0_2->sub_0fb68e0(&m260);
        return;
    }
}
}

namespace at_b53880 {
struct C_b53880_2;
struct C_b53880;
struct C_b53880_1;
struct C_b53880_2 {
    void sub_0b53950();
};
struct C_b53880 {
    void sub_0fac040();
    void f_b53880();
    char _0[0x250];
    C_b53880_1* m250;
    char _258[0x90];
    void* m2e8;
    void* m2f0;
    unsigned char m2f8;
    char _2f9[0x7];
    C_b53880_2 m300;
};
struct C_b53880_1 {
    void sub_0022df0(void*);
};
void C_b53880::f_b53880() {
    m300.sub_0b53950();
    if (m2f8 != 0) {
        void* x8_2 = m2e8;
        void* x20_1 = m2f0;
        if (!isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
            m250->sub_0022df0(nullptr);
            sub_0fac040();
            return;
        }
        return;
    }
}
}

namespace at_b53e40 {
struct C_b53e40;
struct C_b53e40_1;
struct C_b53e40_2;
struct C_b53e40_3;
struct C_b53e40_4;
struct C_b53e40_5;
struct C_b53e40 {
    void f_b53e40();
    char _0[0x2c8];
    C_b53e40_5* m2c8;
    char _2d0[0x8];
    C_b53e40_3* m2d8;
};
struct C_b53e40_1 {
    void* m0;
    unsigned long m8;
};
struct C_b53e40_2 {
    void* m0;
    unsigned long m8;
};
struct C_b53e40_3 {
    char _0[0x58];
    C_b53e40_4* m58;
};
struct C_b53e40_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_b53e40_5 {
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
extern char data_16dc7b9;
extern char data_16ea4f7;
void C_b53e40::f_b53e40() {
    C_b53e40_1 fr10;
    C_b53e40_2 fr0;
    C_b53e40_3* x20_1 = m2d8;
    fr0.m0 = &data_16ea4f7;
    fr0.m8 = 5;
    C_b53e40_4* x0_1 = x20_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_b53e40_4* x0_2 = x20_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
    m2c8->v21(0);
}
}

namespace at_b55670 {
struct C_b55670;
struct C_b55670_1;
struct C_b55670_2;
struct C_b55670_3;
struct C_b55670_4;
struct C_b55670_5;
struct C_b55670_6;
struct C_b55670 {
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
    void sub_0b564a0(void*);
    void sub_0b568d0();
    void sub_0cc5190(unsigned);
    void f_b55670();
    void* m8;
    void* m10;
    char _18[0x290];
    C_b55670_3* m2a8;
    char _2b0[0x40];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0x1c];
    C_b55670_2* m318;
};
struct C_b55670_1 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_b55670_2 {
    char _0[0x58];
    C_b55670_1* m58;
};
struct C_b55670_3 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_b55670_4 {
    void sub_0b55d30(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_b55670_5 {
    void* m0;
    Owner* m8;
};
struct C_b55670_6 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16cd120;
extern char data_16dc7b9;
void C_b55670::f_b55670() {
    C_b55670_1* x0_7;
    C_b55670_1* x0_8;
    Owner* x0_9;
    C_b55670_2* x19_2;
    void* x1_1;
    Owner* x20_1;
    Owner* x20_2;
    void* x2_1;
    C_b55670_3* x8_4;
    C_b55670_4 fr20;
    C_b55670_5 fr10;
    C_b55670_6 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr20.sub_0b55d30(x1_1, x2_1);
    x20_1 = fr20.m8;
    fr10.m0 = fr20.m0;
    fr10.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_weak();
        x20_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        Owner* x0_15e = fr10.m8;
        if (x0_15e) {
            x0_15e->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0cc5190(1);
    cw.on = false;
    cw.on = true;
    sub_0b564a0(&fr10);
    cw.on = false;
    cw.on = true;
    sub_0b568d0();
    cw.on = false;
    x8_4 = m2a8;
    m2f0 = 0;
    m2f4 = x8_4->m24;
    m2f8 = x8_4->m28;
    cw.on = true;
    put<21>(&fr20, this);
    cw.on = false;
    x20_2 = fr20.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    x19_2 = m318;
    fr0.m0 = &data_16cd120;
    fr0.m8 = 4;
    x0_7 = x19_2->m58;
    if (x0_7) {
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        {
        auto c13_ = [&]() INLINE {
            Owner* x0_15e = fr10.m8;
            if (x0_15e) {
                x0_15e->__release_weak();
            }
        };
        Guard<decltype(c13_)> c13{c13_, true};
        x0_7->sub_10d4ee0(&fr20, &fr0);
        x0_8 = x19_2->m58;
        fr20.m0 = &data_16dc7b9;
        fr20.m8 = (Owner*)5;
        x0_8->sub_10d4410(&fr20, &fr0);
        c13.on = false;
        }
    }
    x0_9 = fr10.m8;
    if (x0_9) {
        x0_9->__release_weak();
    }
}
}

namespace at_b56230 {
struct C_b56230;
struct C_b56230_1;
struct C_b56230_2;
struct C_b56230_3;
struct C_b56230_4;
struct C_b56230_5;
struct C_b56230_6;
struct C_b56230_7;
struct C_b56230 {
    C_b56230_2 f_b56230();
    char _0[0x8];
    C_b56230_3* m8;
};
struct C_b56230_1 {
    char _0[0x4];
    float m4;
};
struct C_b56230_2 {
    C_b56230_2() {}
    C_b56230_2(const C_b56230_2&);
    void* m0;
};
struct C_b56230_3 {
    void sub_0b55c60();
    void sub_0cc6af0();
    void sub_0fac040();
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_b56230_6* m80;
    char _88[0x25c];
    float m2e4;
};
struct C_b56230_4 {
    char _0[0x4b8];
    C_b56230_5* m4b8;
    Owner* m4c0;
};
struct C_b56230_5 {
    char _0[0x80];
    C_b56230_7* m80;
};
struct C_b56230_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b56230_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
struct C_b56230_7 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b56230_1 mb0;
    char _b8[0x28];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
extern C_b56230_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
C_b56230_2 C_b56230::f_b56230() {
    C_b56230_1* x8_7;
    C_b56230_1* x8_9;
    C_b56230_2 result;
    C_b56230_3* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        x20_1->sub_0cc6af0();
        if (x20_1->m2e4 > 0.0f) {
            C_b56230_4* x21_1 = (C_b56230_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
            C_b56230_5* x23_1 = x21_1->m4b8;
            Owner* x21_2 = x21_1->m4c0;
            if (x21_2) {
                x21_2->__add_shared();
                x21_2->__add_shared();
            }
            bool x22_2 = isAlive((const void*)x23_1);
            if (x21_2) {
                x21_2->__release_shared();
            }
            HOLDS((unsigned long)x21_2);
            if (x22_2) {
                C_b56230_6* x22_3 = x20_1->m80;
                if (x22_3) {
                    if (x22_3->me0 != 0) {
                        [&]() INLINE noexcept { x22_3->sub_0fb63e0(); }();
                    }
                    x8_7 = &x22_3->mb0;
                } else {
                    x8_7 = &data_1cc6e10;
                }
                float s8_1 = x8_7->m4;
                C_b56230_7* x22_4 = x23_1->m80;
                if (x22_4) {
                    if (x22_4->me0 != 0) {
                        [&]() INLINE noexcept { x22_4->sub_0fb63e0(); }();
                    }
                    x8_9 = &x22_4->mb0;
                } else {
                    x8_9 = &data_1cc6e10;
                }
                if (s8_1 - x8_9->m4 >= 2.25f) {
                    x20_1->sub_0b55c60();
                    x20_1->sub_0fac040();
                }
            }
        }
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_b578d0 {
struct C_b578d0;
struct C_b578d0_2;
struct C_b578d0_1;
struct C_b578d0 {
    void* f_b578d0() noexcept;
    char _0[0x80];
    C_b578d0_1* m80;
};
struct C_b578d0_2 {
};
struct C_b578d0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b578d0_2 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void* C_b578d0::f_b578d0() noexcept {
    void* x0_1;
    C_b578d0_1* x19_1 = m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
        }
        x0_1 = &x19_1->mb0;
    } else {
        x0_1 = &data_1cc6e10;
    }
    return x0_1;
}
}

namespace at_b58f90 {
struct C_b58f90;
struct C_b58f90_1;
struct C_b58f90_2;
struct C_b58f90_3;
struct C_b58f90 {
    void f_b58f90(void* x1);
    char _0[0x2d8];
    C_b58f90_2* m2d8;
};
struct C_b58f90_1 {
    void* m0;
    unsigned long m8;
};
struct C_b58f90_2 {
    char _0[0x58];
    C_b58f90_3* m58;
};
struct C_b58f90_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16dc7b9;
void C_b58f90::f_b58f90(void* x1) {
    C_b58f90_1 fr0;
    C_b58f90_2* x21_1 = m2d8;
    C_b58f90_3* x0_1 = x21_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, x1) >> 0 & 1)) {
        C_b58f90_3* x0_3 = x21_1->m58;
        if (x0_3) {
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_3->sub_10d4ee0(&fr0, x1);
            C_b58f90_3* x0_4 = x21_1->m58;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_4->sub_10d4410(&fr0, x1);
        }
    }
}
}

namespace at_b59010 {
struct C_b59010 {
    unsigned long f_b59010();
    char _0[0x40d];
    unsigned char m40d;
};
unsigned long C_b59010::f_b59010() {
    return (unsigned long)(m40d == 10);
}
}

namespace at_b59020 {
struct C_b59020 {
    unsigned long f_b59020();
    char _0[0x40d];
    unsigned char m40d;
};
unsigned long C_b59020::f_b59020() {
    return (unsigned long)(m40d == 8);
}
}

namespace at_b59060 {
struct C_b59060;
struct C_b59060_2;
struct C_b59060_1;
struct C_b59060 {
    void* f_b59060() noexcept;
    char _0[0x80];
    C_b59060_1* m80;
};
struct C_b59060_2 {
};
struct C_b59060_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b59060_2 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void* C_b59060::f_b59060() noexcept {
    void* x8_2;
    C_b59060_1* x19_1 = m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
        }
        x8_2 = &x19_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return ((char*)x8_2 + 16);
}
}

namespace at_b590b0 {
struct C_b590b0;
struct C_b590b0_1;
struct C_b590b0 {
    void f_b590b0(void* x1);
    char _0[0x80];
    C_b590b0_1* m80;
};
struct C_b590b0_1 {
    void sub_0fb73c0(void*);
};
void C_b590b0::f_b590b0(void* x1) {
    C_b590b0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb73c0(x1);
        return;
    }
}
}

namespace at_b59450 {
struct C_b59450;
struct C_b59450_1;
struct C_b59450 {
    bool sub_0b5bb50();
    void f_b59450();
    char _0[0x968];
    C_b59450_1* m968;
    char _970[0x10];
    void* m980;
    void* m988;
    void* m990;
    void* m998;
};
struct C_b59450_1 {
    char _0[0xa0];
    float ma0;
    float ma4;
};
void C_b59450::f_b59450() {
    m998 = m988;
    m990 = m980;
    bool x0_1 = sub_0b5bb50();
    C_b59450_1* x8_3 = m968;
    float s0_1 = x8_3->ma0;
    *(V4*)((char*)this + 2448) = vAdd(*(V4*)((char*)this + 2448), vSet(vMix(vMake(0.0f, 0.0f, 0.0f, 0.0f), vOne((x0_1 != 0 ? s0_1 : -s0_1)), 4, 1, 2, 3), 1, x8_3->ma4));
}
}

namespace at_b594b0 {
struct C_b594b0 {
    unsigned long f_b594b0();
    char _0[0x40d];
    unsigned char m40d;
};
unsigned long C_b594b0::f_b594b0() {
    return (unsigned long)(m40d == 5);
}
}

namespace at_b59720 {
struct C_b59720;
struct C_b59720_1;
struct C_b59720_2;
struct C_b59720_3;
struct C_b59720_4;
struct C_b59720_5;
struct C_b59720 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    bool sub_0b5bb50();
    void f_b59720();
    char _8[0x78];
    C_b59720_3* m80;
    char _88[0x240];
    C_b59720_5* m2c8;
    char _2d0[0x654];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b59720_4* m968;
};
struct C_b59720_1 {
    Wide m0;
};
struct C_b59720_2 {
    Wide m0;
};
struct C_b59720_3 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*);
    char _0[0xb0];
    C_b59720_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_b59720_4 {
    char _0[0x18];
    unsigned m18;
    char _1c[0xc];
    unsigned m28;
};
struct C_b59720_5 {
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
extern C_b59720_1 data_1cc6e10;
void C_b59720::f_b59720() {
    C_b59720_1* x8_4;
    C_b59720_2 fr0;
    v73(0, 1, -1.0f);
    C_b59720_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x8_4 = &x20_1->mb0;
    } else {
        x8_4 = &data_1cc6e10;
    }
    put16(fr0.m0, x8_4->m0);
    V4 q0_3 = vOne(((sub_0b5bb50()) != 0 ? -10.0f : 16.0f));
    *(V4*)&fr0.m0 = vMix(*(V4*)&fr0.m0, q0_3, 4, 1, 2, 3);
    C_b59720_3* x0_3 = m80;
    if (x0_3) {
        x0_3->sub_0fb6e00(&fr0);
    }
    C_b59720_4* x8_6 = m968;
    unsigned x9_2 = x8_6->m28;
    unsigned long x8_7 = x8_6->m18;
    C_b59720_5* x0_4 = m2c8;
    m924 = x9_2;
    m928 = (unsigned)x8_7;
    x0_4->v21(0);
}
}

namespace at_b597f0 {
struct C_b597f0;
struct C_b597f0_1;
struct C_b597f0_3;
struct C_b597f0_2;
struct C_b597f0 {
    void sub_0b5b140();
    unsigned sub_0b5bb50();
    void f_b597f0();
    char _0[0x80];
    C_b597f0_2* m80;
    char _88[0x1d8];
    float m260;
    char _264[0x64];
    C_b597f0_1* m2c8;
    char _2d0[0x620];
    unsigned m8f0;
};
struct C_b597f0_1 {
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
struct C_b597f0_3 {
    float m0;
};
struct C_b597f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b597f0_3 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
extern C_b597f0_3 data_1cc6e10;
void C_b597f0::f_b597f0() {
    float s0_1;
    float s0_2;
    C_b597f0_1* x0_5;
    C_b597f0_2* x20_1;
    C_b597f0_2* x20_2;
    C_b597f0_3* x8_2;
    C_b597f0_3* x8_4;
    sub_0b5b140();
    if (!(sub_0b5bb50() >> 0 & 1)) {
        goto Lb59834;
    }
n1:;
    x20_1 = m80;
    if (!x20_1) {
        goto Lb598a4;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lb5988c;
    }
Lb59820:;
    x8_2 = &x20_1->mb0;
Lb59824:;
    s0_1 = x8_2->m0;
    if (s0_1 >= m260) {
        goto Lb59864;
    }
Lb59834:;
    if (sub_0b5bb50() >> 0 & 1) {
        goto Lb59880;
    }
n5:;
    x20_2 = m80;
    if (!x20_2) {
        goto Lb598b0;
    }
n6:;
    if (x20_2->me0 != 0) {
        goto Lb59898;
    }
Lb59850:;
    x8_4 = &x20_2->mb0;
Lb59854:;
    s0_2 = x8_4->m0;
    if (!(s0_2 <= m260)) {
        goto Lb59880;
    }
Lb59864:;
    x0_5 = m2c8;
    x0_5->v21(1);
    m8f0 = 1;
Lb59880:;
    return;
Lb5988c:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto Lb59820;
Lb59898:;
    [&]() INLINE noexcept { x20_2->sub_0fb63e0(); }();
    goto Lb59850;
Lb598a4:;
    x8_2 = &data_1cc6e10;
    goto Lb59824;
Lb598b0:;
    x8_4 = &data_1cc6e10;
    goto Lb59854;
}
}

namespace at_b598d0 {
struct C_b598d0;
struct C_b598d0_1;
struct C_b598d0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b598d0();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b598d0_1* m968;
    char _970[0x60];
    unsigned m9d0;
};
struct C_b598d0_1 {
    char _0[0x28];
    unsigned m28;
    unsigned m2c;
    char _30[0x4a];
    short m7a;
};
void C_b598d0::f_b598d0() {
    v73(0, 1, -1.0f);
    C_b598d0_1* x8_3 = m968;
    unsigned x10_1 = x8_3->m2c;
    m924 = x8_3->m28;
    m928 = x10_1;
    m9d0 = (unsigned)x8_3->m7a;
}
}

namespace at_b59920 {
struct C_b59920;
struct C_b59920_1;
struct C_b59920 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual unsigned v49();
    void sub_0b5b140();
    unsigned sub_0b5b790();
    void sub_0b5b9c0();
    unsigned sub_0b5cf80();
    void sub_0b5d040();
    void f_b59920();
    char _8[0x400];
    unsigned m408;
    char _40c[0x4e4];
    unsigned m8f0;
    char _8f4[0x74];
    C_b59920_1* m968;
    char _970[0x60];
    unsigned m9d0;
    unsigned m9d4;
};
struct C_b59920_1 {
    char _0[0x7c];
    short m7c;
};
void C_b59920::f_b59920() {
    unsigned x8_3;
    sub_0b5b140();
    if (!(v49() >> 0 & 1)) {
        goto Lb5995c;
    }
n1:;
    x8_3 = 11;
Lb5994c:;
    m8f0 = x8_3;
Lb59950:;
    return;
Lb5995c:;
    if (!(sub_0b5cf80() >> 0 & 1)) {
        goto Lb59978;
    }
n2:;
    sub_0b5d040();
    return;
Lb59978:;
    if (!(sub_0b5b790() >> 0 & 1)) {
        goto Lb59994;
    }
n3:;
    sub_0b5b9c0();
    return;
Lb59994:;
    if (m408 < m9d0) {
        goto Lb59950;
    }
n4:;
    m9d4 = (unsigned)m968->m7c;
    x8_3 = 1;
    goto Lb5994c;
}
}

namespace at_b5a3d0 {
struct C_b5a3d0;
struct C_b5a3d0_1;
struct C_b5a3d0_2;
struct C_b5a3d0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b5a3d0();
    char _8[0x300];
    C_b5a3d0_2* m308;
    char _310[0x600];
    V4 m910;
    char _920[0x4];
    float m924;
    unsigned m928;
    char _92c[0x3c];
    C_b5a3d0_1* m968;
};
struct C_b5a3d0_1 {
    char _0[0x2c];
    unsigned m2c;
    char _30[0x24];
    float m54;
    char _58[0x8];
    float m60;
};
struct C_b5a3d0_2 {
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
    virtual void v27(float, float, float, float);
};
void C_b5a3d0::f_b5a3d0() {
    float s8_1 = -1.0f;
    v73(1, 1, s8_1);
    C_b5a3d0_1* x8_3 = m968;
    float s0_2 = x8_3->m54;
    m928 = x8_3->m2c;
    m924 = s0_2;
    float s1_2 = x8_3->m60 + s8_1;
    C_b5a3d0_2* x0_1 = m308;
    float s3_9 = 1.0f;
    if (!(s0_2 < 1.1920928955078125e-07f)) {
        V4 q3_2 = m910;
        s3_9 = vGet(vSqrt(vDots(q3_2, q3_2)), 0) / s0_2 + 0.0f;
    }
    x0_1->v27(s1_2 * s3_9 + 1.0f, s1_2, 1.0f, s3_9);
}
}

namespace at_b5a5a0 {
struct C_b5a5a0;
struct C_b5a5a0_1;
struct C_b5a5a0 {
    void f_b5a5a0();
    char _0[0x308];
    C_b5a5a0_1* m308;
};
struct C_b5a5a0_1 {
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
    virtual void v27(float);
};
void C_b5a5a0::f_b5a5a0() {
    m308->v27(1.0f);
}
}

namespace at_b5a5c0 {
struct C_b5a5c0;
struct C_b5a5c0_1;
struct C_b5a5c0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b5a5c0();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b5a5c0_1* m968;
};
struct C_b5a5c0_1 {
    char _0[0x28];
    unsigned m28;
    unsigned m2c;
};
void C_b5a5c0::f_b5a5c0() {
    v73(1, 1, -1.0f);
    C_b5a5c0_1* x8_3 = m968;
    unsigned long x8_4 = x8_3->m2c;
    m924 = x8_3->m28;
    m928 = (unsigned)x8_4;
}
}

namespace at_b5a610 {
struct C_b5a610_1;
struct C_b5a610;
struct C_b5a610_1 {
};
struct C_b5a610 {
    unsigned sub_0b5b5e0(void*);
    unsigned sub_0b5b790();
    void sub_0b5b9c0();
    void f_b5a610();
    char _0[0x260];
    C_b5a610_1 m260;
    char _261[0x68f];
    unsigned m8f0;
    char _8f4[0x54];
    unsigned m948;
    unsigned m94c;
};
void C_b5a610::f_b5a610() {
    unsigned x8_1 = m948;
    unsigned x9_4 = m94c + (unsigned)(int)((float)(int)-x8_1 * 0.15000000596046448f);
    m948 = x9_4 + x8_1;
    m94c = (unsigned)(int)((float)(int)x9_4 * 0.30000001192092896f);
    if (sub_0b5b790() >> 0 & 1) {
        sub_0b5b9c0();
        return;
    }
    if (sub_0b5b5e0(&m260) >> 0 & 1) {
        m8f0 = 1;
    }
}
}

namespace at_b5a6b0 {
struct C_b5a6b0;
struct C_b5a6b0_1;
struct C_b5a6b0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b5a6b0();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b5a6b0_1* m968;
};
struct C_b5a6b0_1 {
    char _0[0xcc];
    unsigned mcc;
};
void C_b5a6b0::f_b5a6b0() {
    v73(0, 1, -1.0f);
    unsigned long x8_4 = m968->mcc;
    m924 = (unsigned)x8_4;
    m928 = (unsigned)x8_4;
}
}

namespace at_b5ae30 {
struct C_b5ae30;
struct C_b5ae30_1;
struct C_b5ae30_2;
struct C_b5ae30_3;
struct C_b5ae30_4;
struct C_b5ae30 {
    void f_b5ae30();
    char _0[0x2d8];
    C_b5ae30_3* m2d8;
};
struct C_b5ae30_1 {
    void* m0;
    unsigned long m8;
};
struct C_b5ae30_2 {
    void* m0;
    unsigned long m8;
};
struct C_b5ae30_3 {
    char _0[0x58];
    C_b5ae30_4* m58;
};
struct C_b5ae30_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c0dde;
extern char data_16dc7b9;
void C_b5ae30::f_b5ae30() {
    C_b5ae30_1 fr10;
    C_b5ae30_2 fr0;
    C_b5ae30_3* x8_1 = m2d8;
    fr0.m0 = &data_16c0dde;
    fr0.m8 = 11;
    C_b5ae30_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_b5ae90 {
struct C_b5ae90;
struct C_b5ae90_1;
struct C_b5ae90 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b5ae90();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    char _92c[0x3c];
    C_b5ae90_1* m968;
};
struct C_b5ae90_1 {
    char _0[0xe0];
    unsigned me0;
    unsigned me4;
};
void C_b5ae90::f_b5ae90() {
    v73(1, 1, -1.0f);
    C_b5ae90_1* x8_3 = m968;
    unsigned long x8_4 = x8_3->me4;
    m924 = x8_3->me0;
    m928 = (unsigned)x8_4;
}
}

namespace at_b5aee0 {
struct C_b5aee0;
struct C_b5aee0_1;
struct C_b5aee0_2;
struct C_b5aee0_3;
struct C_b5aee0 {
    void sub_0b5b140() noexcept;
    void f_b5aee0() noexcept;
    char _0[0x80];
    C_b5aee0_2* m80;
    char _88[0x380];
    unsigned m408;
    char _40c[0x4e4];
    unsigned m8f0;
    char _8f4[0x74];
    C_b5aee0_3* m968;
    char _970[0x50];
    V4 m9c0;
};
struct C_b5aee0_1 {
    V4 m0;
};
struct C_b5aee0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b5aee0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_b5aee0_3 {
    char _0[0xe8];
    float me8;
    unsigned mec;
};
extern C_b5aee0_1 data_1cc6e10;
void C_b5aee0::f_b5aee0() noexcept {
    C_b5aee0_1* x8_2;
    sub_0b5b140();
    C_b5aee0_2* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    C_b5aee0_3* x8_3 = m968;
    V4 q0_2 = vSub(m9c0, x8_2->m0);
    float s0_71 = vGet(vDot(q0_2, q0_2), 0);
    float s1_3 = x8_3->me8;
    if (s0_71 >= s1_3 * s1_3 || m408 >= x8_3->mec) {
        m8f0 = 20;
    }
}
}

namespace at_b5b0f0 {
struct C_b5b0f0;
struct C_b5b0f0_1;
struct C_b5b0f0 {
    float f_b5b0f0();
    char _0[0x968];
    C_b5b0f0_1* m968;
};
struct C_b5b0f0_1 {
    char _0[0xac];
    float mac;
};
float C_b5b0f0::f_b5b0f0() {
    return m968->mac;
}
}

namespace at_b5b100 {
struct C_b5b100_0;
struct C_b5b100_1;
struct C_b5b100_0 {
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
    virtual bool v19(void*);
};
struct C_b5b100_1 {
    char _0[0x308];
    C_b5b100_0* m308;
};
bool f_b5b100(C_b5b100_1* x0, unsigned char p1) noexcept {
    bool x0_2;
    void* x1_1 = *(void**)((char*)((char*)x0 + ((unsigned long)p1 << 4)) + 792);
    if (x1_1) {
        C_b5b100_0* x0_1 = x0->m308;
        x0_2 = x0_1->v19(x1_1);
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_b5b1c0 {
struct C_b5b1c0_0;
struct C_b5b1c0_1;
struct C_b5b1c0_0 {
    char _0[0x7d0];
    unsigned m7d0;
};
struct C_b5b1c0_1 {
    char _0[0x2a8];
    C_b5b1c0_0* m2a8;
    Owner* m2b0;
    char _2b8[0x690];
    unsigned m948;
    unsigned m94c;
};
void sub_0b5b390(void*);
LOCAL void f_b5b1c0(C_b5b1c0_1* x0) {
    Owner* x19_1;
    C_b5b1c0_0* x21_1;
    Owner* x0_1 = x0->m2b0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m2a8;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        unsigned x8_2 = x21_1->m7d0;
        unsigned x9_5 = x0->m948;
        unsigned x8_6 = x0->m94c + (unsigned)(int)((float)(int)(x8_2 - x9_5) * 0.15000000596046448f);
        x0->m948 = x8_6 + x9_5;
        x0->m94c = (unsigned)(int)((float)(int)x8_6 * 0.30000001192092896f);
    }
    sub_0b5b390(x19_1);
}
}

namespace at_b5b2c0 {
struct C_b5b2c0_0;
struct C_b5b2c0_1;
struct C_b5b2c0_2;
struct C_b5b2c0_0 {
    char _0[0x7a0];
    void* m7a0;
    void* m7a8;
};
struct C_b5b2c0_1 {
    char _0[0x2a8];
    C_b5b2c0_0* m2a8;
    Owner* m2b0;
};
struct C_b5b2c0_2 {
    void* m0;
    void* m8;
};
void sub_0b5b390(void*);
unsigned f_b5b2c0(C_b5b2c0_1* x0, C_b5b2c0_2* x1) {
    Owner* x19_1;
    unsigned x20_2;
    C_b5b2c0_0* x21_2;
    Owner* x0_1 = x0->m2b0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m2a8;
    }
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x20_2 = 0;
    } else {
        x1->m8 = x21_2->m7a8;
        x1->m0 = x21_2->m7a0;
        x20_2 = 1;
    }
    sub_0b5b390(x19_1);
    return x20_2;
}
}

namespace at_b5bf60 {
struct C_b5bf60;
struct C_b5bf60_1;
struct C_b5bf60_2;
struct C_b5bf60 {
    unsigned sub_0b5bb50() noexcept;
    unsigned f_b5bf60() noexcept;
    char _0[0x80];
    C_b5bf60_2* m80;
    char _88[0x18];
    unsigned short ma0;
};
struct C_b5bf60_1 {
    float m0;
};
struct C_b5bf60_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b5bf60_1 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
extern C_b5bf60_1 data_1cc6e10;
unsigned C_b5bf60::f_b5bf60() noexcept {
    unsigned x0_2;
    C_b5bf60_1* x8_3;
    C_b5bf60_1* x8_5;
    if (!(sub_0b5bb50() >> 0 & 1) || ma0 == 557) {
        C_b5bf60_2* x19_2 = m80;
        if (x19_2) {
            if (x19_2->me0 != 0) {
                x19_2->sub_0fb63e0();
            }
            x8_3 = &x19_2->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        x0_2 = x8_3->m0 <= -10.0f;
    } else {
        C_b5bf60_2* x19_3 = m80;
        if (x19_3) {
            if (x19_3->me0 != 0) {
                x19_3->sub_0fb63e0();
            }
            x8_5 = &x19_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        x0_2 = x8_5->m0 >= 16.0f;
    }
    return x0_2;
}
}

namespace at_b5c110 {
struct C_b5c110;
struct C_b5c110_1;
struct C_b5c110_2;
struct C_b5c110_3;
struct C_b5c110 {
    float f_b5c110();
    char _0[0x80];
    C_b5c110_1* m80;
    char _88[0x44];
    float mcc;
    char _d0[0x898];
    C_b5c110_2* m968;
};
struct C_b5c110_1 {
    C_b5c110_3* sub_0b5cd80();
};
struct C_b5c110_2 {
    char _0[0x1c];
    float m1c;
};
struct C_b5c110_3 {
    float m0;
};
float C_b5c110::f_b5c110() {
    float s8_1 = m968->m1c;
    float s0_1 = m80->sub_0b5cd80()->m0;
    return s8_1 * (s0_1 / mcc + -1.0f) + 1.0f;
}
}

namespace at_b5c830 {
struct C_b5c830_0;
struct C_b5c830_1;
struct C_b5c830_0 {
    char _0[0x32d];
    unsigned char m32d;
    char _32e[0x432];
    unsigned m760;
};
struct C_b5c830_1 {
    char _0[0x2a8];
    C_b5c830_0* m2a8;
    Owner* m2b0;
};
void sub_0b5b390(void*);
unsigned f_b5c830(C_b5c830_1* x0) {
    Owner* x19_1;
    C_b5c830_0* x20_2;
    unsigned x20_3;
    Owner* x0_1 = x0->m2b0;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m2a8;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        if (x20_2->m32d == 14) {
            x20_3 = 1;
        } else {
            x20_3 = x20_2->m760 == 14;
        }
    }
    sub_0b5b390(x19_1);
    return x20_3;
}
}

namespace at_b5c910 {
struct C_b5c910 {
    bool sub_0b5bb50();
    void sub_0b5c970();
    void f_b5c910();
    char _0[0x8f0];
    unsigned m8f0;
    char _8f4[0x38];
    float m92c;
    float m930;
    char _934[0xb8];
    unsigned m9ec;
    unsigned m9f0;
};
void C_b5c910::f_b5c910() {
    unsigned x8_4;
    sub_0b5c970();
    bool x0_2 = sub_0b5bb50();
    if (x0_2) {
        m92c = 2.0f;
        m930 = 2.0f;
        m9ec = 8;
        m9f0 = 10;
        x8_4 = 2;
    } else {
        x8_4 = 8;
    }
    m8f0 = x8_4;
}
}

namespace at_b5cd80 {
struct C_b5cd80_1;
struct C_b5cd80_0;
struct C_b5cd80_1 {
};
struct C_b5cd80_0 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b5cd80_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void* f_b5cd80(C_b5cd80_0* x0) noexcept {
    void* x8_2;
    if (x0) {
        if (x0->me0 != 0) {
            x0->sub_0fb63e0();
        }
        x8_2 = &x0->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return ((char*)x8_2 + 32);
}
}

namespace at_b5cdd0 {
unsigned f_b5cdd0(unsigned p0, unsigned p1) {
    return randomNext() % (1 - (unsigned)(short)(unsigned long)p0 + (unsigned)(short)(unsigned long)p1) + p0;
}
}

namespace at_b5d290 {
struct C_b5d290;
struct C_b5d290_1;
struct C_b5d290_2;
struct C_b5d290_3;
struct C_b5d290 {
    float f_b5d290();
    char _0[0x80];
    C_b5d290_1* m80;
    char _88[0x44];
    float mcc;
    char _d0[0x898];
    C_b5d290_2* m968;
};
struct C_b5d290_1 {
    C_b5d290_3* sub_0b5cd80();
};
struct C_b5d290_2 {
    char _0[0x3c];
    float m3c;
};
struct C_b5d290_3 {
    float m0;
};
float C_b5d290::f_b5d290() {
    float s8_1 = m968->m3c;
    float s0_1 = m80->sub_0b5cd80()->m0;
    return s8_1 * (s0_1 / mcc + -1.0f + 1.0f);
}
}

namespace at_b5d430 {
struct C_b5d430_0;
struct C_b5d430_1;
struct C_b5d430_0 {
    char _0[0x7e];
    short m7e;
};
struct C_b5d430_1 {
    char _0[0x968];
    C_b5d430_0* m968;
    char _970[0x6c];
    unsigned m9dc;
};
bool sub_0b5d4a0(unsigned);
unsigned f_b5d430(C_b5d430_1* x0) {
    if (!(x0->m9dc >> 31 & 1)) {
        unsigned x8_3 = ((sub_0b5d4a0((unsigned)(unsigned long)x0)) != 0 ? 40 : 20);
        unsigned x8_4 = x0->m9dc + x8_3;
        C_b5d430_0* x9_3 = x0->m968;
        x0->m9dc = x8_4;
        unsigned long x9_4 = (unsigned)x9_3->m7e;
        unsigned t3 = (unsigned)x9_4;
        x0->m9dc = ((int)x8_4 < (int)t3 ? x8_4 : (unsigned)x9_4);
        return (int)x8_4 >= (int)t3;
    }
    return 0;
}
}

namespace at_b5d840 {
struct C_b5d840_1;
struct C_b5d840;
struct C_b5d840_1 {
    void sub_0b5e870(unsigned);
    void sub_0b5e8b0();
};
struct C_b5d840 {
    void sub_0b5d8a0();
    void f_b5d840();
    char _0[0x400];
    C_b5d840_1 m400;
    char _401[0xc];
    unsigned char m40d;
    char _40e[0x4e2];
    unsigned m8f0;
    char _8f4[0xe8];
    unsigned m9dc;
};
void C_b5d840::f_b5d840() {
    sub_0b5d8a0();
    unsigned x1_1 = m8f0;
    if ((int)x1_1 <= 20) {
        if (m40d != (unsigned char)x1_1) {
            m400.sub_0b5e870(x1_1);
        }
        m8f0 = 21;
    }
    m400.sub_0b5e8b0();
    unsigned x8_3 = m9dc;
    if (x8_3 >> 31 & 1) {
        m9dc = x8_3 + 1;
    }
}
}

namespace at_b5f7f0 {
struct C_b5f7f0;
struct C_b5f7f0_1;
struct C_b5f7f0 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(float, float, float);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(unsigned, unsigned, float);
    void f_b5f7f0();
    char _8[0x91c];
    unsigned m924;
    unsigned m928;
    float m92c;
    char _930[0x18];
    float m948;
    char _94c[0x1c];
    C_b5f7f0_1* m968;
    char _970[0x60];
    unsigned m9d0;
    unsigned m9d4;
};
struct C_b5f7f0_1 {
    char _0[0x18];
    unsigned m18;
    char _1c[0x5c];
    short m78;
};
void C_b5f7f0::f_b5f7f0() {
    v73(0, 1, -1.0f);
    C_b5f7f0_1* x9_1 = m968;
    unsigned x8_3 = x9_1->m18;
    m924 = 0;
    m928 = x8_3;
    unsigned x8_4 = m9d4;
    if (x8_4 != 0) {
        m9d4 = 0;
    } else {
        x8_4 = (unsigned)x9_1->m78;
    }
    float s0_2 = m92c;
    float s2_1 = m948;
    m9d0 = x8_4;
    v45((float)bits<unsigned>(s0_2) * 1.462918119976564e-09f, (float)bits<unsigned>(s2_1) * 1.462918119976564e-09f, 0.0f);
}
}

namespace at_b5f880 {
struct C_b5f880;
struct C_b5f880_2;
struct C_b5f880_1;
struct C_b5f880 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual unsigned v49();
    void sub_0b5b140() noexcept;
    unsigned sub_0b5b790() noexcept;
    void sub_0b5b9c0() noexcept;
    unsigned sub_0b5cf80() noexcept;
    void sub_0b5d040() noexcept;
    void sub_0b62a30() noexcept;
    void f_b5f880() noexcept;
    char _8[0x78];
    C_b5f880_1* m80;
    char _88[0x1d8];
    V4 m260;
    char _270[0x198];
    unsigned m408;
    char _40c[0x4e4];
    unsigned m8f0;
    char _8f4[0xdc];
    unsigned m9d0;
};
struct C_b5f880_2 {
    V4 m0;
};
struct C_b5f880_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_b5f880_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_b5f880_2 data_1cc6e10;
void C_b5f880::f_b5f880() noexcept {
    V4 q0_2;
    C_b5f880_1* x20_1;
    unsigned x8_3;
    C_b5f880_2* x8_5;
    sub_0b5b140();
    if (!(v49() >> 0 & 1)) {
        goto Lb5f8bc;
    }
n1:;
    x8_3 = 11;
Lb5f8ac:;
    m8f0 = x8_3;
Lb5f8b0:;
    return;
Lb5f8bc:;
    if (!(sub_0b5cf80() >> 0 & 1)) {
        goto Lb5f8d8;
    }
n2:;
    sub_0b5d040();
    return;
Lb5f8d8:;
    if (!(sub_0b5b790() >> 0 & 1)) {
        goto Lb5f8f4;
    }
n3:;
    sub_0b5b9c0();
    return;
Lb5f8f4:;
    x20_1 = m80;
    if (!x20_1) {
        goto Lb5f95c;
    }
n4:;
    if (x20_1->me0 != 0) {
        goto Lb5f950;
    }
Lb5f904:;
    x8_5 = &x20_1->mb0;
Lb5f908:;
    q0_2 = vSub(m260, x8_5->m0);
    if (!(vGet(vDot(q0_2, q0_2), 0) >= 25.0f)) {
        goto Lb5f938;
    }
n6:;
    sub_0b62a30();
Lb5f938:;
    if (m408 < m9d0) {
        goto Lb5f8b0;
    }
n7:;
    x8_3 = 2;
    goto Lb5f8ac;
Lb5f950:;
    x20_1->sub_0fb63e0();
    goto Lb5f904;
Lb5f95c:;
    x8_5 = &data_1cc6e10;
    goto Lb5f908;
}
}

namespace at_b5fb40 {
struct C_b5fb40;
struct C_b5fb40_1;
struct C_b5fb40_2;
struct C_b5fb40 {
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
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual float v44(void*);
    void f_b5fb40();
    char _8[0x300];
    C_b5fb40_2* m308;
    char _310[0x61c];
    unsigned m92c;
    char _930[0x4];
    unsigned m934;
    float m938;
    char _93c[0xb0];
    unsigned m9ec;
};
struct C_b5fb40_1 {
    V4 m0;
};
struct C_b5fb40_2 {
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
    virtual void v27(float);
};
V4 sub_07c58a0(unsigned);
void C_b5fb40::f_b5fb40() {
    C_b5fb40_1 fr0;
    m934 = 0;
    m938 = 1.0f;
    fr0.m0 = sub_07c58a0(m92c);
    v44(&fr0);
    C_b5fb40_2* x0_3 = m308;
    m9ec = 21;
    x0_3->v27(1.0f);
}
}

}
// family 0x0b52120 _ZN3per9at_b521208C_b521208f_b52120EPv
// family 0x0b53280 _ZN3per9at_b532808C_b532808f_b53280Ev
// family 0x0b53880 _ZN3per9at_b538808C_b538808f_b53880Ev
// family 0x0b53e40 _ZN3per9at_b53e408C_b53e408f_b53e40Ev
// family 0x0b55670 _ZN3per9at_b556708C_b556708f_b55670Ev
// family 0x0b56230 _ZN3per9at_b562308C_b562308f_b56230Ev
// family 0x0b578d0 _ZN3per9at_b578d08C_b578d08f_b578d0Ev
// family 0x0b58f90 _ZN3per9at_b58f908C_b58f908f_b58f90EPv
// family 0x0b59010 _ZN3per9at_b590108C_b590108f_b59010Ev
// family 0x0b59020 _ZN3per9at_b590208C_b590208f_b59020Ev
// family 0x0b59060 _ZN3per9at_b590608C_b590608f_b59060Ev
// family 0x0b590b0 _ZN3per9at_b590b08C_b590b08f_b590b0EPv
// family 0x0b59450 _ZN3per9at_b594508C_b594508f_b59450Ev
// family 0x0b594b0 _ZN3per9at_b594b08C_b594b08f_b594b0Ev
// family 0x0b59720 _ZN3per9at_b597208C_b597208f_b59720Ev
// family 0x0b597f0 _ZN3per9at_b597f08C_b597f08f_b597f0Ev
// family 0x0b598d0 _ZN3per9at_b598d08C_b598d08f_b598d0Ev
// family 0x0b59920 _ZN3per9at_b599208C_b599208f_b59920Ev
// family 0x0b5a3d0 _ZN3per9at_b5a3d08C_b5a3d08f_b5a3d0Ev
// family 0x0b5a5a0 _ZN3per9at_b5a5a08C_b5a5a08f_b5a5a0Ev
// family 0x0b5a5c0 _ZN3per9at_b5a5c08C_b5a5c08f_b5a5c0Ev
// family 0x0b5a610 _ZN3per9at_b5a6108C_b5a6108f_b5a610Ev
// family 0x0b5a6b0 _ZN3per9at_b5a6b08C_b5a6b08f_b5a6b0Ev
// family 0x0b5ae30 _ZN3per9at_b5ae308C_b5ae308f_b5ae30Ev
// family 0x0b5ae90 _ZN3per9at_b5ae908C_b5ae908f_b5ae90Ev
// family 0x0b5aee0 _ZN3per9at_b5aee08C_b5aee08f_b5aee0Ev
// family 0x0b5b0f0 _ZN3per9at_b5b0f08C_b5b0f08f_b5b0f0Ev
// family 0x0b5b100 _ZN3per9at_b5b1008f_b5b100EPNS0_10C_b5b100_1Eh
// family 0x0b5b1c0 _ZN3per9at_b5b1c08f_b5b1c0EPNS0_10C_b5b1c0_1E
// family 0x0b5b2c0 _ZN3per9at_b5b2c08f_b5b2c0EPNS0_10C_b5b2c0_1EPNS0_10C_b5b2c0_2E
// family 0x0b5bf60 _ZN3per9at_b5bf608C_b5bf608f_b5bf60Ev
// family 0x0b5c110 _ZN3per9at_b5c1108C_b5c1108f_b5c110Ev
// family 0x0b5c830 _ZN3per9at_b5c8308f_b5c830EPNS0_10C_b5c830_1E
// family 0x0b5c910 _ZN3per9at_b5c9108C_b5c9108f_b5c910Ev
// family 0x0b5cd80 _ZN3per9at_b5cd808f_b5cd80EPNS0_10C_b5cd80_0E
// family 0x0b5cdd0 _ZN3per9at_b5cdd08f_b5cdd0Ejj
// family 0x0b5d290 _ZN3per9at_b5d2908C_b5d2908f_b5d290Ev
// family 0x0b5d430 _ZN3per9at_b5d4308f_b5d430EPNS0_10C_b5d430_1E
// family 0x0b5d840 _ZN3per9at_b5d8408C_b5d8408f_b5d840Ev
// family 0x0b5f7f0 _ZN3per9at_b5f7f08C_b5f7f08f_b5f7f0Ev
// family 0x0b5f880 _ZN3per9at_b5f8808C_b5f8808f_b5f880Ev
// family 0x0b5fb40 _ZN3per9at_b5fb408C_b5fb408f_b5fb40Ev
