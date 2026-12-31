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
#include "actor/copies.h"
#include "actor/steps.h"
#include "actor/holds.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_cf0c10 {
struct C_cf0c10_3;
struct C_cf0c10;
struct C_cf0c10_1;
struct C_cf0c10_2;
struct C_cf0c10_3 {
};
struct C_cf0c10 {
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
    void sub_0cf25d0();
    void sub_0cf2970();
    void sub_0cf2c40();
    void sub_0cf2d80();
    void sub_0cf38d0();
    void sub_0cf3e70();
    void sub_0cf4010();
    void sub_0cf4270();
    void sub_0cf46a0();
    void sub_0cf49b0();
    void sub_0cf4c00();
    void sub_0cf4df0();
    void f_cf0c10();
    char _8[0x78];
    C_cf0c10_2* m80;
    char _88[0x1d8];
    C_cf0c10_3 m260;
    char _261[0x1477];
    unsigned m16d8;
};
struct C_cf0c10_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_cf0c10_2 {
    void sub_0fb68e0(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_cf0c10::f_cf0c10() {
    C_cf0c10_1 fr0;
    sub_0cf25d0();
    sub_0cf2970();
    sub_0cf2c40();
    sub_0cf2d80();
    sub_0cf38d0();
    sub_0cf3e70();
    sub_0cf4010();
    sub_0cf4270();
    sub_0cf46a0();
    sub_0cf49b0();
    sub_0cf4c00();
    sub_0cf4df0();
    C_cf0c10_2* x0_12 = m80;
    if (x0_12) {
        x0_12->sub_0fb68e0(&m260);
    }
    m16d8 = 0;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_cf0d40 {
struct C_cf0d40;
struct C_cf0d40_1;
struct C_cf0d40_2;
struct C_cf0d40 {
    void sub_001de40() noexcept;
    void f_cf0d40() noexcept;
};
struct C_cf0d40_1 {
    char _0[0x4b8];
    C_cf0d40_2* m4b8;
    Owner* m4c0;
};
struct C_cf0d40_2 {
    void sub_0d54df0(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_cf0d40::f_cf0d40() noexcept {
    sub_001de40();
    C_cf0d40_1* x19_1 = (C_cf0d40_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_cf0d40_2* x0_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    HOLDS((unsigned long)x19_2);
    x0_1->sub_0d54df0(0);
}
}

namespace at_cf1f00 {
struct C_cf1f00_4;
struct C_cf1f00;
struct C_cf1f00_1;
struct C_cf1f00_2;
struct C_cf1f00_3;
struct C_cf1f00_4 {
    void sub_0cf2020(unsigned);
    void sub_0cf2060();
};
struct C_cf1f00 {
    void f_cf1f00();
    char _0[0x40];
    unsigned m40;
    char _44[0xfac];
    C_cf1f00_4 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x4b2];
    void* m14b0;
    char _14b8[0x48];
    C_cf1f00_1* m1500;
    char _1508[0x1b8];
    Wide m16c0;
};
struct C_cf1f00_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_cf1f00_2 {
    char _0[0x8];
};
struct C_cf1f00_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_cf1f00_3 data_1cc6e88;
void C_cf1f00::f_cf1f00() {
    C_cf1f00_2 frh;
    C_cf1f00_1* x0_1 = m1500;
    unsigned char x8_2 = topStep(x0_1->mcc);
    if (x0_1->mdb < x8_2) {
        unsigned x0_2 = x0_1->sub_01310e0(mffd);
        if (mffd != (unsigned char)x0_2) {
            mff0.sub_0cf2020(x0_2);
        }
    }
    mff0.sub_0cf2060();
    if (!(m40 >> 31 & 1)) {
        void* x0_5 = m14b0;
        void* x1_3 = &m16c0;
        float s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&frh, x0_5, (unsigned long)x1_3, 0.0f, s1_1);
        put16(m16c0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    }
}
}

namespace at_cf3e70 {
struct C_cf3e70_3;
struct C_cf3e70;
struct C_cf3e70_1;
struct C_cf3e70_2;
struct C_cf3e70_3 {
};
struct C_cf3e70 {
    void f_cf3e70();
    char _0[0x14c0];
    C_cf3e70_3 m14c0;
    char _14c1[0x1f];
    void* m14e0;
    Owner* m14e8;
    void* m14f0;
    Owner* m14f8;
};
struct C_cf3e70_1 {
    void sub_01769b0(void*, void*, void*);
    void sub_01771b0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_cf3e70_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c9f69;
extern char data_16ea51c;
void C_cf3e70::f_cf3e70() {
    C_cf3e70_1 fr10;
    C_cf3e70_2 fr0;
    fr0.m0 = &data_16ea51c;
    fr0.m8 = 27;
    fr10.sub_01769b0(this, &fr0, &m14c0);
    void* x20_1 = &m14e0;
    void* x8_5 = fr10.m0;
    Owner* x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x21_1 = m14e8;
    m14e0 = x8_5;
    m14e8 = x9_2;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr10.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr0.m0 = &data_16c9f69;
    fr0.m8 = 27;
    fr10.sub_01771b0(this, &fr0, x20_1);
    void* x8_9 = fr10.m0;
    Owner* x9_3 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_2 = m14f8;
    m14f0 = x8_9;
    m14f8 = x9_3;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_cf53e0 {
struct C_cf53e0;
struct C_cf53e0_1;
struct C_cf53e0_2;
struct C_cf53e0_3;
struct C_cf53e0_4;
struct C_cf53e0_5;
struct C_cf53e0_6;
struct C_cf53e0_7;
struct C_cf53e0 {
    unsigned f_cf53e0(C_cf53e0_6* x1, C_cf53e0_7* x2);
    char _0[0x8];
    void* m8;
    Owner* m10;
};
struct C_cf53e0_1 {
    unsigned char m0;
};
struct C_cf53e0_2 {
    unsigned char m0;
};
struct C_cf53e0_3 {
    C_cf53e0_1* m0;
    void* m8;
};
struct C_cf53e0_4 {
    unsigned char m0;
};
struct C_cf53e0_5 {
    void* m0;
    Owner* m8;
};
struct C_cf53e0_6 {
    unsigned long m0;
};
struct C_cf53e0_7 {
    C_cf53e0_3* m0;
};
void sub_0cf54f0(unsigned, void*);
void sub_0cf5570(unsigned long, void*);
extern C_cf53e0_2 data_16b6e1e;
extern char data_16b6e34;
extern C_cf53e0_4 data_16d282e;
extern char data_16d2836;
unsigned C_cf53e0::f_cf53e0(C_cf53e0_6* x1, C_cf53e0_7* x2) {
    unsigned long x0_2;
    Owner* x0_3;
    C_cf53e0_1* x10_1;
    C_cf53e0_2* x11_4;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    Owner* x8_2;
    Owner* x8_4;
    C_cf53e0_3* x9_1;
    void* x9_2;
    C_cf53e0_4* x9_4;
    unsigned x9_5;
    C_cf53e0_5 fr0;
    x9_1 = x2->m0;
    x10_1 = x9_1->m0;
    if (x10_1) {
        x9_2 = x9_1->m8;
        x0_2 = x1->m0;
        if ((unsigned long)x9_2 == 8) {
            x9_4 = &data_16d282e;
            do {
                if (x9_4 < (__typeof__(x9_4))&data_16d2836) {
                    x12_1 = x10_1->m0;
                    x10_1 = x10_1 + 1;
                    x13_1 = x9_4->m0;
                    x9_4 = x9_4 + 1;
                    if (x12_1 != x13_1) {
                        break;
                    }
                    continue;
                }
                x8_2 = m10;
                fr0.m0 = m8;
                fr0.m8 = x8_2;
                if (x8_2) {
                    x8_2->__add_weak();
                }
                sub_0cf54f0((unsigned)x0_2, &fr0);
tail1:;
                x0_3 = fr0.m8;
                if (x0_3) {
                    x0_3->__release_weak();
                }
                x9_5 = 1;
                return x9_5;
            } while (1);
        } else {
            if ((unsigned long)x9_2 == 22) {
                x11_4 = &data_16b6e1e;
                do {
                    if (x11_4 < (__typeof__(x11_4))&data_16b6e34) {
                        x13_2 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x9_5 = 0;
                        x14_1 = x11_4->m0;
                        x11_4 = x11_4 + 1;
                        if (x13_2 == x14_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x9_5;
                } while (1);
                x8_4 = m10;
                fr0.m0 = m8;
                fr0.m8 = x8_4;
                if (x8_4) {
                    x8_4->__add_weak();
                }
                sub_0cf5570(x0_2, &fr0);
                goto tail1;
            }
        }
    }
    x9_5 = 0;
    return x9_5;
}
}

namespace at_cf6040 {
struct C_cf6040_0;
struct C_cf6040_1;
struct C_cf6040_0 {
    char _0[0xff8];
    unsigned mff8;
    char _ffc[0x6e4];
    unsigned m16e0;
};
struct C_cf6040_1 {
    C_cf6040_0* m0;
    Owner* m8;
};
void sub_0ce3290(void*);
LOCAL void f_cf6040(C_cf6040_1* x0) {
    Owner* x19_1;
    C_cf6040_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->mff8 = x20_2->m16e0;
    }
    sub_0ce3290(x19_1);
}
}

namespace at_cf6970 {
struct C_cf6970;
struct C_cf6970_1;
struct C_cf6970_2;
struct C_cf6970_3;
struct C_cf6970_4;
struct C_cf6970_5;
struct C_cf6970 {
    void f_cf6970();
    char _0[0x8];
    C_cf6970_5* m8;
};
struct C_cf6970_1 {
    void* m0;
    unsigned long m8;
};
struct C_cf6970_2 {
    void* m0;
    unsigned long m8;
};
struct C_cf6970_3 {
    char _0[0x58];
    C_cf6970_4* m58;
};
struct C_cf6970_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_cf6970_5 {
    char _0[0x1550];
    C_cf6970_3* m1550;
};
extern char data_16d7590;
extern char data_16dc7b9;
void C_cf6970::f_cf6970() {
    C_cf6970_1 fr10;
    C_cf6970_2 fr0;
    C_cf6970_3* x20_1 = m8->m1550;
    fr0.m0 = &data_16d7590;
    fr0.m8 = 12;
    C_cf6970_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_cf6970_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_cf6970_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_cf6a10 {
struct C_cf6a10 {
    void sub_0cf83b0(unsigned, unsigned);
    void f_cf6a10();
};
void C_cf6a10::f_cf6a10() {
    sub_0cf83b0(0, 0);
}
}

namespace at_cf6a20 {
struct C_cf6a20_4;
struct C_cf6a20;
struct C_cf6a20_1;
struct C_cf6a20_2;
struct C_cf6a20_3;
struct C_cf6a20_4 {
    void sub_0cf2020(unsigned);
};
struct C_cf6a20 {
    void f_cf6a20();
    char _0[0xff0];
    C_cf6a20_4 mff0;
    char _ff1[0x6e7];
    float m16d8;
    char _16dc[0x22];
    unsigned char m16fe;
};
struct C_cf6a20_1 {
    void sub_085a4c0();
};
struct C_cf6a20_2 {
    char _0[0x18b8];
    void* m18b8;
    Owner* m18c0;
};
struct C_cf6a20_3 {
    float m0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern C_cf6a20_3 data_1cc6e88;
extern Single<6432>* data_1cb9fb8;
LOCAL void C_cf6a20::f_cf6a20() {
    C_cf6a20_1* x20_2;
    void* x8_7;
    C_cf6a20_2* x21_1 = (C_cf6a20_2*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    Owner* x0_1 = x21_1->m18c0;
    if (!x0_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = (C_cf6a20_1*)x0_1->lock();
    }
    if (!x20_2) {
        x8_7 = nullptr;
    } else {
        x8_7 = x21_1->m18b8;
    }
    if (!isAlive(Copy((const void*)x8_7, (Owner*)x20_2))) {
        float s0_1 = m16d8;
        if (s0_1 > 0.0f) {
            float s0_2 = s0_1 - data_1cc6e88.m0;
            float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
            m16d8 = s0_3;
            if (s0_3 <= 1.1920928955078125e-07f && s0_3 >= -1.1920928955078125e-07f) {
                if (m16fe != 0) {
                    mff0.sub_0cf2020(2);
                } else {
                    mff0.sub_0cf2020(1);
                }
            }
        }
    }
    x20_2->sub_085a4c0();
}
}

namespace at_cf7720 {
struct C_cf7720_4;
struct C_cf7720_5;
struct C_cf7720;
struct C_cf7720_1;
struct C_cf7720_6;
struct C_cf7720_2;
struct C_cf7720_3;
struct C_cf7720_4 {
    void sub_0cf2020(unsigned);
};
struct C_cf7720_5 {
};
struct C_cf7720 {
    void sub_0cf87c0();
    void sub_0cf8df0(void*);
    void sub_0cf92d0(void*, void*, float);
    unsigned sub_0cf9490();
    void f_cf7720();
    char _0[0xff0];
    C_cf7720_4 mff0;
    char _ff1[0x7];
    unsigned mff8;
    char _ffc[0x6b4];
    C_cf7720_5 m16b0;
    char _16b1[0x4d];
    unsigned char m16fe;
};
struct C_cf7720_1 {
    char _0[0x4b8];
    C_cf7720_3* m4b8;
    Owner* m4c0;
};
struct C_cf7720_6 {
};
struct C_cf7720_2 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_cf7720_6 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_cf7720_3 {
    char _0[0x80];
    C_cf7720_2* m80;
};
void sub_0007370();
void sub_001bcf0();
extern char data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_cf7720::f_cf7720() {
    C_cf7720_1* x20_1;
    Owner* x20_2;
    C_cf7720_2* x21_2;
    void* x2_1;
    C_cf7720_3* x8_1;
    x20_1 = (C_cf7720_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_1 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    x21_2 = x8_1->m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
        }
        x2_1 = &x21_2->mb0;
    } else {
        x2_1 = &data_1cc6e10;
    }
    {
    auto c10_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_0cf92d0(&m16b0, x2_1, 15.0f);
    c10.on = false;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0cf8df0(&m16b0);
    sub_0cf87c0();
    if (m16fe == 0 || mff8 < 220 || !(sub_0cf9490() >> 0 & 1)) {
        return;
    }
    mff0.sub_0cf2020(4);
}
}

namespace at_cf78e0 {
struct C_cf78e0;
struct C_cf78e0_1;
struct C_cf78e0_2;
struct C_cf78e0 {
    void sub_0cf8610(unsigned, float);
    void f_cf78e0();
    char _0[0x1540];
    C_cf78e0_2* m1540;
};
struct C_cf78e0_1 {
    float m0;
};
struct C_cf78e0_2 {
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
extern C_cf78e0_1 data_16af9b4;
void C_cf78e0::f_cf78e0() {
    m1540->v21(0);
    sub_0cf8610(3, data_16af9b4.m0);
}
}

namespace at_cf7d30 {
struct C_cf7d30;
struct C_cf7d30_1;
struct C_cf7d30_2;
struct C_cf7d30_3;
struct C_cf7d30_4;
struct C_cf7d30 {
    void f_cf7d30();
    char _0[0x14c0];
    C_cf7d30_1* m14c0;
    char _14c8[0x8];
    C_cf7d30_2* m14d0;
    char _14d8[0x38];
    C_cf7d30_3* m1510;
    char _1518[0x18];
    C_cf7d30_4* m1530;
};
struct C_cf7d30_1 {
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
    virtual float v31(unsigned);
};
struct C_cf7d30_2 {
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
struct C_cf7d30_3 {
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
struct C_cf7d30_4 {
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
void C_cf7d30::f_cf7d30() {
    m14c0->v31(0);
    m14d0->v27(1.0f);
    m1510->v21(0);
    m1530->v21(0);
}
}

namespace at_cf7e90 {
struct C_cf7e90_1;
struct C_cf7e90;
struct C_cf7e90_2;
struct C_cf7e90_3;
struct C_cf7e90_4;
struct C_cf7e90_5;
struct C_cf7e90_1 {
    void sub_0cf2020(unsigned);
};
struct C_cf7e90 {
    void f_cf7e90();
    char _0[0xff0];
    C_cf7e90_1 mff0;
    char _ff1[0x7];
    unsigned mff8;
    char _ffc[0x514];
    C_cf7e90_2* m1510;
    char _1518[0x8];
    C_cf7e90_3* m1520;
    char _1528[0x8];
    C_cf7e90_4* m1530;
    char _1538[0x8];
    C_cf7e90_5* m1540;
    char _1548[0x1a8];
    unsigned m16f0;
    char _16f4[0xb];
    unsigned char m16ff;
};
struct C_cf7e90_2 {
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
struct C_cf7e90_3 {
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
struct C_cf7e90_4 {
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
struct C_cf7e90_5 {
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
void C_cf7e90::f_cf7e90() {
    if (mff8 >= 2) {
        m1510->v21(0);
        m1530->v21(0);
        m1540->v21(1);
        m1520->v21(1);
    }
    unsigned x8_10 = m16f0;
    m16f0 = x8_10 + 1;
    if ((int)x8_10 < 59 || m16ff != 0) {
        return;
    }
    mff0.sub_0cf2020(8);
}
}

namespace at_cf7f40 {
struct C_cf7f40;
struct C_cf7f40_1;
struct C_cf7f40_2;
struct C_cf7f40_3;
struct C_cf7f40 {
    void f_cf7f40(unsigned p1);
    char _0[0x1510];
    C_cf7f40_1* m1510;
    char _1518[0x8];
    C_cf7f40_2* m1520;
    char _1528[0x8];
    C_cf7f40_3* m1530;
};
struct C_cf7f40_1 {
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
struct C_cf7f40_2 {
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
struct C_cf7f40_3 {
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
void C_cf7f40::f_cf7f40(unsigned p1) {
    if ((p1 & 255) != 11) {
        m1520->v21(0);
    }
    m1510->v21(0);
    m1530->v21(0);
}
}

namespace at_cf7fc0 {
struct C_cf7fc0;
struct C_cf7fc0_1;
struct C_cf7fc0 {
    void sub_0cf83b0(unsigned, unsigned);
    void f_cf7fc0();
    char _0[0x14c0];
    C_cf7fc0_1* m14c0;
};
struct C_cf7fc0_1 {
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
    virtual void v31(unsigned);
};
void C_cf7fc0::f_cf7fc0() {
    sub_0cf83b0(0, 1);
    m14c0->v31(0);
}
}

namespace at_cf95c0 {
struct C_cf95c0_1;
struct C_cf95c0;
struct C_cf95c0_1 {
    unsigned long sub_0cf9630(unsigned long);
};
struct C_cf95c0 {
    unsigned f_cf95c0(unsigned p1, unsigned p2);
    char _0[0x1630];
    C_cf95c0_1 m1630;
};
unsigned C_cf95c0::f_cf95c0(unsigned p1, unsigned p2) {
    unsigned x0_3 = 1;
    if (p1 <= 7 && p2 <= 5) {
        x0_3 = (*(unsigned char*)((char*)((char*)m1630.sub_0cf9630((long)(int)p2) + (unsigned long)(p1 >> 3)) + 8) & (unsigned)(1ul << (p1 & 7))) != 0;
    }
    return x0_3;
}
}

namespace at_cfa0d0 {
struct C_cfa0d0_0;
struct C_cfa0d0_1;
struct C_cfa0d0_2;
struct C_cfa0d0_0 {
    void sub_0120150(void*);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_cfa0d0_1* m20;
    char _28[0x8];
};
struct C_cfa0d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_cfa0d0_2 {
    void* m0;
    Owner* m8;
};
extern char data_1c15980;
void f_cfa0d0(void* x0, C_cfa0d0_2* x1) {
    C_cfa0d0_0 fr0;
    void* x10_1 = x1->m0;
    Owner* x9_1 = x1->m8;
    if (x9_1) {
        x9_1->__add_weak();
    }
    fr0.m0 = &data_1c15980;
    fr0.m8 = x10_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_cfa0d0_1*)&fr0;
    fr0.sub_0120150(x0);
    C_cfa0d0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
}
}

namespace at_cfb0e0 {
struct C_cfb0e0;
struct C_cfb0e0_1;
struct C_cfb0e0_2;
struct C_cfb0e0 {
    unsigned f_cfb0e0();
    C_cfb0e0_2* m0;
    C_cfb0e0_1* m8;
};
struct C_cfb0e0_1 {
    void sub_0ce3290();
};
struct C_cfb0e0_2 {
    char _0[0x16e8];
    unsigned m16e8;
};
unsigned C_cfb0e0::f_cfb0e0() {
    C_cfb0e0_1* x0_1;
    unsigned x19_2;
    C_cfb0e0_2* x8_1;
    x0_1 = m8;
    if (!x0_1) {
        goto Lcfb11c;
    }
n1:;
    x0_1 = (C_cfb0e0_1*)((Owner*)x0_1)->lock();
    if (!x0_1) {
        goto Lcfb11c;
    }
n2:;
    x8_1 = m0;
    if (!x8_1) {
        goto Lcfb11c;
    }
n3:;
    x19_2 = 0;
    x8_1->m16e8 = x8_1->m16e8 + 1;
    goto Lcfb120;
Lcfb11c:;
    x19_2 = 1;
Lcfb120:;
    x0_1->sub_0ce3290();
    return x19_2;
}
}

namespace at_cfc690 {
struct C_cfc690;
struct C_cfc690_1;
struct C_cfc690_2;
struct C_cfc690_3;
struct C_cfc690_4;
struct C_cfc690 {
    void f_cfc690(unsigned p1);
    C_cfc690_1* m0;
    Owner* m8;
};
struct C_cfc690_1 {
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
struct C_cfc690_2 {
    void sub_0829e50(void*, unsigned);
    C_cfc690_1* m0;
    Owner* m8;
};
struct C_cfc690_3 {
    unsigned char m0;
};
struct C_cfc690_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_170101c;
extern char data_1b511c8;
extern C_cfc690_3 data_1cab3b0;
extern C_cfc690_4 data_1cab3b8;
void C_cfc690::f_cfc690(unsigned p1) {
    Owner* x19_2;
    C_cfc690_1* x21_1;
    C_cfc690_2 fr0;
    x21_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
Lcfc6c0:;
    if (!x21_1) {
        goto Lcfc734;
    }
Lcfc6c4:;
    if (!(x21_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto Lcfc734;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x21_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto Lcfc73c;
    }
n4:;
    x19_2->__add_shared();
    goto Lcfc73c;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x21_1) {
        goto Lcfc6c4;
    }
Lcfc734:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
Lcfc73c:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(&data_170101c, p1);
    c4.on = false;
    }
    if (x19_2) {
        goto Lcfc780;
    }
Lcfc76c:;
    return;
Lcfc780:;
    x19_2->__release_shared();
    goto Lcfc76c;
}
}

namespace at_cfca10 {
struct C_cfca10_2;
struct C_cfca10;
struct C_cfca10_1;
struct C_cfca10_2 {
    void sub_0cf2020(unsigned);
};
struct C_cfca10 {
    void f_cfca10(C_cfca10_1* x1, bool p2);
    char _0[0xff0];
    C_cfca10_2 mff0;
    char _ff1[0x6c3];
    float m16b4;
    char _16b8[0x47];
    unsigned char m16ff;
    char _1700[0x1];
    unsigned char m1701;
};
struct C_cfca10_1 {
    char _0[0x14];
    float m14;
    char _18[0x8];
    V4 m20;
};
void C_cfca10::f_cfca10(C_cfca10_1* x1, bool p2) {
    if (m1701 == 0 || m16ff != 0) {
        return;
    }
    m1701 = 0;
    V4 q0_1 = x1->m20;
    if (vGet((p2 ? vNeg(q0_1) : q0_1), 1) <= 0.5f || !(x1->m14 - m16b4 >= 1.0f)) {
        return;
    }
    mff0.sub_0cf2020(7);
}
}

namespace at_cff0a0 {
struct C_cff0a0;
struct C_cff0a0_1;
struct C_cff0a0_2;
struct C_cff0a0 {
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
    void f_cff0a0();
    char _8[0x38];
    unsigned m40;
};
struct C_cff0a0_1 {
    char _0[0x4b8];
    C_cff0a0_2* m4b8;
    Owner* m4c0;
};
struct C_cff0a0_2 {
    void sub_0d54df0(unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_cff0a0::f_cff0a0() {
    bool x8_1 = isActive((const void*)this);
    m40 = m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)this)) {
        [&]() INLINE noexcept { v10(); }();
    }
    C_cff0a0_1* x19_1 = (C_cff0a0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_cff0a0_2* x0_1 = x19_1->m4b8;
    Owner* x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    HOLDS((unsigned long)x19_2);
    x0_1->sub_0d54df0(0);
}
}

namespace at_cffbf0 {
struct Own;
struct C_cffbf0;
struct C_cffbf0_1;
struct C_cffbf0_2;
struct C_cffbf0_3;
struct C_cffbf0 {
    void sub_001f090(void*, void*);
    bool sub_0d00570(unsigned);
    void f_cffbf0(C_cffbf0_2* x1, C_cffbf0_3* x2);
    char _0[0xb0];
    unsigned mb0;
};
struct C_cffbf0_1 {
    char _0[0x18c8];
    void* m18c8;
};
struct C_cffbf0_2 {
    unsigned m0;
};
struct C_cffbf0_3 {
    unsigned m0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void sub_0ce3290(unsigned long) noexcept;
void sub_0cff0a0(unsigned long);
extern Single<6432>* data_1cb9fb8;
LOCAL void C_cffbf0::f_cffbf0(C_cffbf0_2* x1, C_cffbf0_3* x2) {
    bool x0_4;
    unsigned long x22_2;
    C_cffbf0_1* x23_1;
    unsigned long x23_2;
    x23_1 = (C_cffbf0_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    Held<Own, 0> x23_2_s((void*)&x23_1->m18c8);
    x23_2 = (unsigned long)x23_2_s.p.get();
    x22_2 = (unsigned long)x23_2_s.raw[1];
    auto cw_ = [&]() INLINE {
        sub_0ce3290(x22_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (isAlive<Own, 0>(x23_2_s)) {
        if (!x1 || !x2) {
            if (!x1) {
                cw.on = true;
                sub_0cff0a0(x23_2);
                cw.on = false;
            }
        } else {
            if (x2->m0 == mb0) {
                cw.on = true;
                x0_4 = sub_0d00570(x1->m0);
                cw.on = false;
                if (!x0_4) {
                    cw.on = true;
                    sub_0cff0a0(x23_2);
                    cw.on = false;
                }
            }
        }
    }
    cw.on = true;
    sub_001f090(x1, x2);
    cw.on = false;
    sub_0ce3290(x22_2);
}
}

}
// family 0x0cf0c10 _ZN3per9at_cf0c108C_cf0c108f_cf0c10Ev
// family 0x0cf0d40 _ZN3per9at_cf0d408C_cf0d408f_cf0d40Ev
// family 0x0cf1f00 _ZN3per9at_cf1f008C_cf1f008f_cf1f00Ev
// family 0x0cf3e70 _ZN3per9at_cf3e708C_cf3e708f_cf3e70Ev
// family 0x0cf53e0 _ZN3per9at_cf53e08C_cf53e08f_cf53e0EPNS0_10C_cf53e0_6EPNS0_10C_cf53e0_7E
// family 0x0cf6040 _ZN3per9at_cf60408f_cf6040EPNS0_10C_cf6040_1E
// family 0x0cf6970 _ZN3per9at_cf69708C_cf69708f_cf6970Ev
// family 0x0cf6a10 _ZN3per9at_cf6a108C_cf6a108f_cf6a10Ev
// family 0x0cf6a20 _ZN3per9at_cf6a208C_cf6a208f_cf6a20Ev
// family 0x0cf7720 _ZN3per9at_cf77208C_cf77208f_cf7720Ev
// family 0x0cf78e0 _ZN3per9at_cf78e08C_cf78e08f_cf78e0Ev
// family 0x0cf7d30 _ZN3per9at_cf7d308C_cf7d308f_cf7d30Ev
// family 0x0cf7e90 _ZN3per9at_cf7e908C_cf7e908f_cf7e90Ev
// family 0x0cf7f40 _ZN3per9at_cf7f408C_cf7f408f_cf7f40Ej
// family 0x0cf7fc0 _ZN3per9at_cf7fc08C_cf7fc08f_cf7fc0Ev
// family 0x0cf95c0 _ZN3per9at_cf95c08C_cf95c08f_cf95c0Ejj
// family 0x0cfa0d0 _ZN3per9at_cfa0d08f_cfa0d0EPvPNS0_10C_cfa0d0_2E
// family 0x0cfb0e0 _ZN3per9at_cfb0e08C_cfb0e08f_cfb0e0Ev
// family 0x0cfc690 _ZN3per9at_cfc6908C_cfc6908f_cfc690Ej
// family 0x0cfca10 _ZN3per9at_cfca108C_cfca108f_cfca10EPNS0_10C_cfca10_1Eb
// family 0x0cff0a0 _ZN3per9at_cff0a08C_cff0a08f_cff0a0Ev
// family 0x0cffbf0 _ZN3per9at_cffbf08C_cffbf08f_cffbf0EPNS0_10C_cffbf0_2EPNS0_10C_cffbf0_3E
