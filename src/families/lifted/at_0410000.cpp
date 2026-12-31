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
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_410420 {
struct C_410420;
struct C_410420_5;
struct C_410420_4;
struct C_410420_1;
struct C_410420_2;
struct C_410420_3;
struct C_410420 {
    void f_410420(C_410420_3* x1, void* x2, void* x3);
    char _0[0x28];
    void* m28;
};
struct C_410420_5 {
};
struct C_410420_4 {
};
struct C_410420_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_410420_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_410420_5 m60;
    char _61[0x97];
};
struct C_410420_2 {
    void sub_04111d0(void*, void*, void*, void*);
    void* m0;
};
struct C_410420_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_410420::f_410420(C_410420_3* x1, void* x2, void* x3) {
    void* x19_2;
    C_410420_1 fr8;
    C_410420_2 fr0;
    fr8.sub_0023f80(this, 33);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_04111d0(x1->m0, x1->m8, x2, x3);
    c2.on = false;
    }
    m28 = (void*)(fr8.m48 - fr8.m40);
    x19_2 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(x19_2);
}
}

namespace at_410770 {
struct C_410770;
struct C_410770_1;
struct C_410770_2;
struct C_410770_3;
struct C_410770 {
    void f_410770(void* x1, void* x2);
    C_410770_1* m0;
    Owner* m8;
};
struct C_410770_1 {
    void sub_03fa310(void*, void*, unsigned);
    char _0[0x14c0];
    C_410770_3* m14c0;
};
struct C_410770_2 {
    void sub_03f5950() noexcept;
};
struct C_410770_3 {
    char _0[0xc0];
    void* mc0;
};
LOCAL void C_410770::f_410770(void* x1, void* x2) {
    Owner* x0_1;
    C_410770_1* x0_3;
    C_410770_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_410770_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_03f5950();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        x0_3->m14c0->mc0 = nullptr;
        cw.on = true;
        x0_3->sub_03fa310(x1, x2, 0);
        cw.on = false;
    }
    x19_1->sub_03f5950();
}
}

namespace at_411060 {
struct C_411060;
struct C_411060_1;
struct C_411060_2;
struct C_411060 {
    void f_411060(C_411060_2* x1);
    C_411060_1* m0;
    C_411060_1* m8;
    void* m10;
};
struct C_411060_1 {
    void* m0;
    void* m8;
};
struct C_411060_2 {
    C_411060_1* m0;
    C_411060_1* m8;
    C_411060_1* m10;
    void* m18;
};
void C_411060::f_411060(C_411060_2* x1) {
    C_411060_1* x10_1;
    C_411060_1* x8_1 = m0;
    C_411060_1* x9_1 = m8;
    if (x9_1 == x8_1) {
        x10_1 = x1->m8;
    } else {
        C_411060_1* x10_2 = x1->m8;
        C_411060_1* x9_4 = (C_411060_1*)((char*)x9_1 - 16);
        *(void**)((char*)x10_2 - 16) = x9_4->m0;
        *(void**)((char*)x10_2 - 8) = x9_4->m8;
        x9_4->m0 = nullptr;
        x9_4->m8 = nullptr;
        x10_1 = (C_411060_1*)((char*)x1->m8 - 16);
        x1->m8 = x10_1;
        if (x9_4 != x8_1) {
            do {
                x9_4 = (C_411060_1*)((char*)x9_4 - 16);
                *(void**)((char*)x10_1 - 16) = x9_4->m0;
                *(void**)((char*)x10_1 - 8) = x9_4->m8;
                x9_4->m0 = nullptr;
                x9_4->m8 = nullptr;
                x10_1 = (C_411060_1*)((char*)x1->m8 - 16);
                x1->m8 = x10_1;
            } while (x8_1 != x9_4);
        }
        x8_1 = m0;
    }
    m0 = x10_1;
    x1->m8 = x8_1;
    C_411060_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_411100 {
struct C_411100 {
    void f_411100();
    void* m0;
    void* m8;
    void* m10;
};
void C_411100::f_411100() {
    void* x21_1 = m8;
    void* x8_1 = m10;
    if (x8_1 != x21_1) {
        m10 = ((char*)x8_1 - 16);
        Owner* x20_1 = *(Owner**)((char*)x8_1 - 8);
        do {
            if (x20_1) {
                x20_1->__release_shared();
            }
            void* x8_2 = m10;
            if (x8_2 == x21_1) {
                break;
            }
            m10 = ((char*)x8_2 - 16);
            x20_1 = *(Owner**)((char*)x8_2 - 8);
        } while (1);
    }
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_413600 {
struct C_413600;
struct C_413600_1;
struct C_413600_4;
struct C_413600_5;
struct C_413600_2;
struct C_413600_3;
struct C_413600 {
    void f_413600(C_413600_3* x1, void* x2);
    char _0[0x28];
    void* m28;
};
struct C_413600_1 {
    void sub_014a7c0(void*, void*, void*);
    void* m0;
};
struct C_413600_4 {
};
struct C_413600_5 {
};
struct C_413600_2 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_413600_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_413600_5 m60;
    char _61[0x97];
};
struct C_413600_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_413600::f_413600(C_413600_3* x1, void* x2) {
    void* at1;
    C_413600_1 frh;
    C_413600_2 fr8;
    fr8.sub_0023f80(this, 33);
    frh.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    frh.sub_014a7c0(x1->m0, x1->m8, x2);
    c2.on = false;
    }
    m28 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_413840 {
struct C_413840_0;
struct C_413840_1;
struct C_413840_2;
struct C_413840_0 {
    char _0[0x14c0];
    void* m14c0;
};
struct C_413840_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_413840_2 {
    C_413840_0* m0;
    Owner* m8;
};
void sub_0131230(void*, void*, void*, void*);
void sub_03f5950(void*) noexcept;
void f_413840(C_413840_2* x0, unsigned p1, void* x2, void* x3) {
    Owner* x0_1;
    Owner* x19_1;
    C_413840_0* x22_2;
    unsigned short fre4_; C_413840_1& fre4 = *(C_413840_1*)&fre4_;
    fre4.m0 = p1;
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
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        {
        auto c3_ = [&]() INLINE {
            sub_03f5950(x19_1);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0131230(x22_2->m14c0, &fre4, x2, x3);
        c3.on = false;
        }
    }
    sub_03f5950(x19_1);
}
}

namespace at_413a40 {
struct C_413a40_0;
struct C_413a40_1;
struct C_413a40_2;
struct C_413a40_0 {
    char _0[0x14c0];
    C_413a40_2* m14c0;
};
struct C_413a40_1 {
    C_413a40_0* m0;
    Owner* m8;
};
struct C_413a40_2 {
    char _0[0xdb];
    unsigned char mdb;
};
void sub_03f5950(void*);
unsigned f_413a40(C_413a40_1* x0) {
    Owner* x19_1;
    C_413a40_0* x20_2;
    unsigned x20_3;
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
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = x20_2->m14c0->mdb == 0;
    }
    sub_03f5950(x19_1);
    return x20_3;
}
}

namespace at_413b80 {
struct C_413b80;
struct C_413b80_4;
struct C_413b80_1;
struct C_413b80_2;
struct C_413b80_3;
struct C_413b80_5;
struct C_413b80_6;
struct C_413b80_7;
struct C_413b80 {
    void f_413b80(C_413b80_3* x1);
    char _0[0x8];
    C_413b80_1* m8;
};
struct C_413b80_4 {
};
struct C_413b80_1 {
    char _0[0xd0];
    C_413b80_4 md0;
};
struct C_413b80_2 {
    char _0[0x20];
    unsigned long m20;
};
struct C_413b80_3 {
    C_413b80_5* m0;
    int m8;
};
struct C_413b80_5 {
    char _0[0x60];
    C_413b80_6* m60;
};
struct C_413b80_6 {
    char _0[0x10];
    C_413b80_7* m10;
};
struct C_413b80_7 {
    char _0[0x38];
    C_413b80_2* m38;
};
void lib___builtin_memmove(void*, unsigned long, unsigned long) __asm__("__builtin_memmove");
LOCAL void C_413b80::f_413b80(C_413b80_3* x1) {
    C_413b80_1* x8_1 = m8;
    void* x0_1 = &x8_1->md0;
    C_413b80_2* x8_5 = x1->m0->m60->m10->m38;
    unsigned long x9_1 = (long)x1->m8;
    (unsigned long)__builtin_memmove(x0_1, (void*)((char*)x8_5->m20 + (x9_1 << 6)), 64);
}
}

namespace at_416440 {
struct C_416440 {
    void f_416440();
    char _0[0x1938];
    float m1938;
    unsigned char m193c;
};
void C_416440::f_416440() {
    m1938 = 1.5f;
    m193c = 1;
}
}

namespace at_416460 {
struct C_416460_2;
struct C_416460;
struct C_416460_1;
struct C_416460_2 {
    void sub_03fa760(unsigned);
};
struct C_416460 {
    void f_416460();
    char _0[0xff0];
    C_416460_2 mff0;
    char _ff1[0x947];
    float m1938;
    unsigned char m193c;
};
struct C_416460_1 {
    float m0;
};
extern C_416460_1 data_1cc6e88;
void C_416460::f_416460() {
    auto v_2_ = m193c;
    float s0_1 = m1938;
    if (v_2_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        mff0.sub_03fa760(1);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1938 = s0_3;
    if (s0_3 <= 0.0f) {
        mff0.sub_03fa760(1);
        return;
    }
}
}

namespace at_416850 {
struct C_416850_1;
struct C_416850;
struct C_416850_1 {
    void sub_03fa760(unsigned);
};
struct C_416850 {
    void sub_03fd480();
    void f_416850();
    char _0[0xff0];
    C_416850_1 mff0;
    char _ff1[0x1c87];
    unsigned char m2c78;
};
void C_416850::f_416850() {
    sub_03fd480();
    mff0.sub_03fa760(m2c78);
}
}

namespace at_416880 {
struct C_416880_1;
struct C_416880;
struct C_416880_2;
struct C_416880_3;
struct C_416880_4;
struct C_416880_5;
struct C_416880_6;
struct C_416880_7;
struct C_416880_8;
struct C_416880_9;
struct C_416880_10;
struct C_416880_11;
struct C_416880_1 {
    void sub_041b660(unsigned);
    C_416880_11* m0;
};
struct C_416880 {
    void f_416880();
    char _0[0x1898];
    C_416880_1 m1898;
    C_416880_2* m18a0;
    C_416880_3* m18a8;
    C_416880_4* m18b0;
    C_416880_5* m18b8;
    C_416880_6* m18c0;
    C_416880_7* m18c8;
    C_416880_8* m18d0;
    C_416880_9* m18d8;
    C_416880_10* m18e0;
};
struct C_416880_2 {
    void sub_03fa530(unsigned);
};
struct C_416880_3 {
    void sub_03fa530(unsigned);
};
struct C_416880_4 {
    void sub_03fa530(unsigned);
};
struct C_416880_5 {
    void sub_03fa530(unsigned);
};
struct C_416880_6 {
    void sub_03fa530(unsigned);
};
struct C_416880_7 {
    void sub_03fa530(unsigned);
};
struct C_416880_8 {
    void sub_03fa530(unsigned);
};
struct C_416880_9 {
    void sub_03fa530(unsigned);
};
struct C_416880_10 {
    void sub_03fa530(unsigned);
};
struct C_416880_11 {
    void sub_03fa530(unsigned);
};
void C_416880::f_416880() {
    m1898.sub_041b660(0);
    m1898.m0->sub_03fa530(1);
    m18a0->sub_03fa530(1);
    m18a8->sub_03fa530(1);
    m18b0->sub_03fa530(1);
    m18b8->sub_03fa530(1);
    m18c0->sub_03fa530(1);
    m18c8->sub_03fa530(0);
    m18d0->sub_03fa530(0);
    m18d8->sub_03fa530(0);
    m18e0->sub_03fa530(0);
}
}

namespace at_416920 {
struct C_416920_1;
struct C_416920;
struct C_416920_2;
struct C_416920_1 {
    void sub_03fa760(unsigned);
};
struct C_416920 {
    void sub_03fd480();
    void f_416920();
    char _0[0xff0];
    C_416920_1 mff0;
    char _ff1[0x8a7];
    C_416920_2* m1898;
};
struct C_416920_2 {
    unsigned sub_041b530();
};
void C_416920::f_416920() {
    sub_03fd480();
    if (m1898->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(3);
        return;
    }
}
}

namespace at_416960 {
struct C_416960;
struct C_416960_1;
struct C_416960_2;
struct C_416960_3;
struct C_416960_4;
struct C_416960_5;
struct C_416960_6;
struct C_416960 {
    void f_416960();
    char _0[0x1898];
    C_416960_1* m1898;
    C_416960_2* m18a0;
    C_416960_3* m18a8;
    C_416960_4* m18b0;
    C_416960_5* m18b8;
    C_416960_6* m18c0;
    char _18c8[0x78];
    float m1940;
    unsigned char m1944;
};
struct C_416960_1 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416960_2 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416960_3 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416960_4 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416960_5 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416960_6 {
    void sub_03fa5c0(unsigned, float);
};
void C_416960::f_416960() {
    m1940 = 0.5f;
    m1944 = 1;
    m1898->sub_03fa5c0(0, 0.0f);
    m18a0->sub_03fa5c0(0, 0.0f);
    m18a8->sub_03fa5c0(0, 0.0f);
    m18b0->sub_03fa5c0(0, 0.0f);
    m18b8->sub_03fa5c0(0, 0.0f);
    m18c0->sub_03fa5c0(0, 0.0f);
}
}

namespace at_416a00 {
struct C_416a00_2;
struct C_416a00;
struct C_416a00_1;
struct C_416a00_2 {
    void sub_03fa760(unsigned);
};
struct C_416a00 {
    void f_416a00();
    char _0[0xff0];
    C_416a00_2 mff0;
    char _ff1[0x94f];
    float m1940;
    unsigned char m1944;
};
struct C_416a00_1 {
    float m0;
};
extern C_416a00_1 data_1cc6e88;
void C_416a00::f_416a00() {
    auto v_2_ = m1944;
    float s0_1 = m1940;
    if (v_2_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        mff0.sub_03fa760(4);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1940 = s0_3;
    if (s0_3 <= 0.0f) {
        mff0.sub_03fa760(4);
        return;
    }
}
}

namespace at_416b10 {
struct C_416b10_1;
struct C_416b10;
struct C_416b10_2;
struct C_416b10_1 {
    void sub_03fa760(unsigned);
};
struct C_416b10 {
    void f_416b10();
    char _0[0xff0];
    C_416b10_1 mff0;
    char _ff1[0x8a7];
    C_416b10_2* m1898;
};
struct C_416b10_2 {
    unsigned sub_041b530();
};
void C_416b10::f_416b10() {
    if (m1898->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(5);
        return;
    }
}
}

namespace at_416bf0 {
struct C_416bf0;
struct C_416bf0_1;
struct C_416bf0_2;
struct C_416bf0 {
    void f_416bf0();
    char _0[0x1898];
    C_416bf0_2* m1898;
};
struct C_416bf0_1 {
    float m0;
};
struct C_416bf0_2 {
    void sub_03fa5c0(unsigned, float);
};
extern C_416bf0_1 data_16afba8;
void C_416bf0::f_416bf0() {
    m1898->sub_03fa5c0(10, data_16afba8.m0);
}
}

namespace at_416c10 {
struct C_416c10_1;
struct C_416c10;
struct C_416c10_2;
struct C_416c10_1 {
    void sub_03fa760(unsigned);
};
struct C_416c10 {
    void sub_03fd480();
    void f_416c10();
    char _0[0xff0];
    C_416c10_1 mff0;
    char _ff1[0x8a7];
    C_416c10_2* m1898;
};
struct C_416c10_2 {
    unsigned sub_041b530();
};
void C_416c10::f_416c10() {
    sub_03fd480();
    if (m1898->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(0);
        return;
    }
}
}

namespace at_416c50 {
struct C_416c50_13;
struct C_416c50;
struct C_416c50_1;
struct C_416c50_2;
struct C_416c50_3;
struct C_416c50_4;
struct C_416c50_5;
struct C_416c50_6;
struct C_416c50_7;
struct C_416c50_8;
struct C_416c50_9;
struct C_416c50_10;
struct C_416c50_11;
struct C_416c50_12;
struct C_416c50_13 {
    void sub_041b660(unsigned) noexcept;
    C_416c50_9* m0;
};
struct C_416c50 {
    void f_416c50() noexcept;
    char _0[0x1898];
    C_416c50_13 m1898;
    C_416c50_10* m18a0;
    C_416c50_11* m18a8;
    C_416c50_12* m18b0;
    C_416c50_7* m18b8;
    C_416c50_8* m18c0;
};
struct C_416c50_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_416c50_7 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_5* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_416c50_8 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_6* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_416c50_9 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_1* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_416c50_10 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_2* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_416c50_11 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_3* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_416c50_12 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_416c50_4* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
void C_416c50::f_416c50() noexcept {
    void* x10_1;
    void* x10_2;
    void* x10_3;
    void* x10_4;
    void* x10_5;
    void* x10_6;
    C_416c50_1* x21_1;
    C_416c50_2* x21_2;
    C_416c50_3* x21_3;
    C_416c50_4* x21_4;
    C_416c50_5* x21_5;
    C_416c50_6* x21_6;
    C_416c50_7* x8_10;
    C_416c50_7* x8_11;
    C_416c50_8* x8_12;
    C_416c50_8* x8_13;
    C_416c50_9* x8_2;
    C_416c50_9* x8_3;
    C_416c50_10* x8_4;
    C_416c50_10* x8_5;
    C_416c50_11* x8_6;
    C_416c50_11* x8_7;
    C_416c50_12* x8_8;
    C_416c50_12* x8_9;
    m1898.m0->sub_03fa5c0(2, 0.0f);
    x8_2 = m1898.m0;
    x21_1 = x8_2->m18;
    if (x21_1->me0 != 0) {
        x21_1->sub_0fb63e0();
        x8_2 = m1898.m0;
    }
    x8_2->m98 = x21_1->mb8;
    x8_2->m90 = x21_1->mb0;
    x8_3 = m1898.m0;
    x10_1 = x8_3->m98;
    x8_3->ma0 = x8_3->m90;
    x8_3->ma8 = x10_1;
    m18a0->sub_03fa5c0(2, 0.0f);
    x8_4 = m18a0;
    x21_2 = x8_4->m18;
    if (x21_2->me0 != 0) {
        x21_2->sub_0fb63e0();
        x8_4 = m18a0;
    }
    x8_4->m98 = x21_2->mb8;
    x8_4->m90 = x21_2->mb0;
    x8_5 = m18a0;
    x10_2 = x8_5->m98;
    x8_5->ma0 = x8_5->m90;
    x8_5->ma8 = x10_2;
    m18a8->sub_03fa5c0(2, 0.0f);
    x8_6 = m18a8;
    x21_3 = x8_6->m18;
    if (x21_3->me0 != 0) {
        x21_3->sub_0fb63e0();
        x8_6 = m18a8;
    }
    x8_6->m98 = x21_3->mb8;
    x8_6->m90 = x21_3->mb0;
    x8_7 = m18a8;
    x10_3 = x8_7->m98;
    x8_7->ma0 = x8_7->m90;
    x8_7->ma8 = x10_3;
    m18b0->sub_03fa5c0(2, 0.0f);
    x8_8 = m18b0;
    x21_4 = x8_8->m18;
    if (x21_4->me0 != 0) {
        x21_4->sub_0fb63e0();
        x8_8 = m18b0;
    }
    x8_8->m98 = x21_4->mb8;
    x8_8->m90 = x21_4->mb0;
    x8_9 = m18b0;
    x10_4 = x8_9->m98;
    x8_9->ma0 = x8_9->m90;
    x8_9->ma8 = x10_4;
    m18b8->sub_03fa5c0(2, 0.0f);
    x8_10 = m18b8;
    x21_5 = x8_10->m18;
    if (x21_5->me0 != 0) {
        x21_5->sub_0fb63e0();
        x8_10 = m18b8;
    }
    x8_10->m98 = x21_5->mb8;
    x8_10->m90 = x21_5->mb0;
    x8_11 = m18b8;
    x10_5 = x8_11->m98;
    x8_11->ma0 = x8_11->m90;
    x8_11->ma8 = x10_5;
    m18c0->sub_03fa5c0(2, 0.0f);
    x8_12 = m18c0;
    x21_6 = x8_12->m18;
    if (x21_6->me0 != 0) {
        x21_6->sub_0fb63e0();
        x8_12 = m18c0;
    }
    x8_12->m98 = x21_6->mb8;
    x8_12->m90 = x21_6->mb0;
    x8_13 = m18c0;
    x10_6 = x8_13->m98;
    x8_13->ma0 = x8_13->m90;
    x8_13->ma8 = x10_6;
    m1898.sub_041b660(1);
}
}

namespace at_416e50 {
struct C_416e50 {
    void sub_041b7d0(void*, void*);
    void f_416e50();
    char _0[0x1898];
    void* m1898;
};
void C_416e50::f_416e50() {
    sub_041b7d0(m1898, &m1898);
}
}

namespace at_416e60 {
struct C_416e60;
struct C_416e60_1;
struct C_416e60_2;
struct C_416e60_3;
struct C_416e60_4;
struct C_416e60_5;
struct C_416e60_6;
struct C_416e60_7;
struct C_416e60_8;
struct C_416e60_9;
struct C_416e60_10;
struct C_416e60 {
    void f_416e60();
    char _0[0x14c0];
    C_416e60_3* m14c0;
    char _14c8[0x3d0];
    C_416e60_4* m1898;
    C_416e60_5* m18a0;
    C_416e60_6* m18a8;
    C_416e60_7* m18b0;
    C_416e60_8* m18b8;
    C_416e60_9* m18c0;
    char _18c8[0x60];
    unsigned char m1928;
    char _1929[0x3];
    float m192c;
    float m1930;
    unsigned m1934;
    char _1938[0x10];
    float m1948;
    unsigned char m194c;
};
struct C_416e60_1 {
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
struct C_416e60_2 {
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
struct C_416e60_3 {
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
    virtual unsigned v17();
};
struct C_416e60_4 {
    float sub_03fa5c0(unsigned, float);
    char _0[0x40];
    C_416e60_10* m40;
};
struct C_416e60_5 {
    float sub_03fa5c0(unsigned, float);
    char _0[0x50];
    C_416e60_1* m50;
    char _58[0x60];
    C_416e60_2* mb8;
};
struct C_416e60_6 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416e60_7 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416e60_8 {
    float sub_03fa5c0(unsigned, float);
};
struct C_416e60_9 {
    void sub_03fa5c0(unsigned, float);
};
struct C_416e60_10 {
    void sub_041b790();
};
void C_416e60::f_416e60() {
    if (m1928 == 0) {
        C_416e60_1* x0_1 = m18a0->m50;
        x0_1->v21(0);
        C_416e60_2* x0_2 = m18a0->mb8;
        x0_2->v21(1);
        m1948 = 1.0f;
        m194c = 1;
        m1934 = 1310720;
        m192c = 0.75f;
        m1930 = 0.05f;
    }
    C_416e60_3* x0_3 = m14c0;
    unsigned t1 = x0_3->v17();
    float s8_1 = ((int)t1 > 24 ? 0.05000000074505806f : 0.0f);
    unsigned x20_2 = (!((int)t1 <= 24) ? 3 : 4);
    m1898->sub_03fa5c0(x20_2, s8_1);
    m18a0->sub_03fa5c0(x20_2, s8_1);
    m18a8->sub_03fa5c0(x20_2, s8_1);
    m18b0->sub_03fa5c0(x20_2, s8_1);
    m18b8->sub_03fa5c0(x20_2, s8_1);
    m18c0->sub_03fa5c0(x20_2, s8_1);
    m1928 = 1;
    m1898->m40->sub_041b790();
}
}

namespace at_4170d0 {
struct C_4170d0_7;
struct C_4170d0;
struct C_4170d0_1;
struct C_4170d0_2;
struct C_4170d0_3;
struct C_4170d0_4;
struct C_4170d0_5;
struct C_4170d0_6;
struct C_4170d0_8;
struct C_4170d0_9;
struct C_4170d0_10;
struct C_4170d0_11;
struct C_4170d0_7 {
    void sub_041b480(unsigned);
    C_4170d0_11* m0;
};
struct C_4170d0 {
    void f_4170d0();
    char _0[0x1898];
    C_4170d0_1* m1898;
    C_4170d0_2* m18a0;
    C_4170d0_3* m18a8;
    C_4170d0_4* m18b0;
    C_4170d0_5* m18b8;
    C_4170d0_6* m18c0;
    C_4170d0_7 m18c8;
    C_4170d0_8* m18d0;
    C_4170d0_9* m18d8;
    C_4170d0_10* m18e0;
};
struct C_4170d0_1 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_2 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_3 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_4 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_5 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_6 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_8 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_9 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_10 {
    void sub_03fa530(unsigned);
};
struct C_4170d0_11 {
    void sub_03fa530(unsigned);
};
void C_4170d0::f_4170d0() {
    m18c8.sub_041b480(0);
    m1898->sub_03fa530(0);
    m18a0->sub_03fa530(0);
    m18a8->sub_03fa530(0);
    m18b0->sub_03fa530(0);
    m18b8->sub_03fa530(0);
    m18c0->sub_03fa530(0);
    m18c8.m0->sub_03fa530(1);
    m18d0->sub_03fa530(1);
    m18d8->sub_03fa530(1);
    m18e0->sub_03fa530(1);
}
}

namespace at_417170 {
struct C_417170_1;
struct C_417170;
struct C_417170_2;
struct C_417170_1 {
    void sub_03fa760(unsigned);
};
struct C_417170 {
    void sub_03fd480();
    void f_417170();
    char _0[0xff0];
    C_417170_1 mff0;
    char _ff1[0x8d7];
    C_417170_2* m18c8;
};
struct C_417170_2 {
    unsigned sub_041b530();
};
void C_417170::f_417170() {
    sub_03fd480();
    if (m18c8->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(9);
        return;
    }
}
}

namespace at_4171b0 {
struct C_4171b0;
struct C_4171b0_1;
struct C_4171b0_2;
struct C_4171b0_3;
struct C_4171b0_4;
struct C_4171b0 {
    void f_4171b0();
    char _0[0x18c8];
    C_4171b0_1* m18c8;
    C_4171b0_2* m18d0;
    C_4171b0_3* m18d8;
    C_4171b0_4* m18e0;
    char _18e8[0x58];
    float m1940;
    unsigned char m1944;
};
struct C_4171b0_1 {
    float sub_03fa5c0(unsigned, float);
};
struct C_4171b0_2 {
    float sub_03fa5c0(unsigned, float);
};
struct C_4171b0_3 {
    float sub_03fa5c0(unsigned, float);
};
struct C_4171b0_4 {
    void sub_03fa5c0(unsigned, float);
};
void C_4171b0::f_4171b0() {
    m1940 = 0.5f;
    m1944 = 1;
    m18c8->sub_03fa5c0(0, 0.0f);
    m18d0->sub_03fa5c0(0, 0.0f);
    m18d8->sub_03fa5c0(0, 0.0f);
    m18e0->sub_03fa5c0(0, 0.0f);
}
}

namespace at_417230 {
struct C_417230_2;
struct C_417230;
struct C_417230_1;
struct C_417230_2 {
    void sub_03fa760(unsigned);
};
struct C_417230 {
    void f_417230();
    char _0[0xff0];
    C_417230_2 mff0;
    char _ff1[0x94f];
    float m1940;
    unsigned char m1944;
};
struct C_417230_1 {
    float m0;
};
extern C_417230_1 data_1cc6e88;
void C_417230::f_417230() {
    auto v_2_ = m1944;
    float s0_1 = m1940;
    if (v_2_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        mff0.sub_03fa760(10);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1940 = s0_3;
    if (s0_3 <= 0.0f) {
        mff0.sub_03fa760(10);
        return;
    }
}
}

namespace at_417340 {
struct C_417340_1;
struct C_417340;
struct C_417340_2;
struct C_417340_1 {
    void sub_03fa760(unsigned);
};
struct C_417340 {
    void f_417340();
    char _0[0xff0];
    C_417340_1 mff0;
    char _ff1[0x8d7];
    C_417340_2* m18c8;
};
struct C_417340_2 {
    unsigned sub_041b530();
};
void C_417340::f_417340() {
    if (m18c8->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(11);
        return;
    }
}
}

namespace at_417420 {
struct C_417420;
struct C_417420_1;
struct C_417420_2;
struct C_417420 {
    void f_417420();
    char _0[0x18c8];
    C_417420_2* m18c8;
};
struct C_417420_1 {
    float m0;
};
struct C_417420_2 {
    void sub_03fa5c0(unsigned, float);
};
extern C_417420_1 data_16afba8;
void C_417420::f_417420() {
    m18c8->sub_03fa5c0(5, data_16afba8.m0);
}
}

namespace at_417440 {
struct C_417440_1;
struct C_417440;
struct C_417440_2;
struct C_417440_1 {
    void sub_03fa760(unsigned);
};
struct C_417440 {
    void sub_03fd480();
    void f_417440();
    char _0[0xff0];
    C_417440_1 mff0;
    char _ff1[0x8d7];
    C_417440_2* m18c8;
};
struct C_417440_2 {
    unsigned sub_041b530();
};
void C_417440::f_417440() {
    sub_03fd480();
    if (m18c8->sub_041b530() >> 0 & 1) {
        mff0.sub_03fa760(0);
        return;
    }
}
}

namespace at_417480 {
struct C_417480_9;
struct C_417480;
struct C_417480_1;
struct C_417480_2;
struct C_417480_3;
struct C_417480_4;
struct C_417480_5;
struct C_417480_6;
struct C_417480_7;
struct C_417480_8;
struct C_417480_9 {
    void sub_041b480(unsigned) noexcept;
    C_417480_5* m0;
};
struct C_417480 {
    void f_417480() noexcept;
    char _0[0x18c8];
    C_417480_9 m18c8;
    C_417480_6* m18d0;
    C_417480_7* m18d8;
    C_417480_8* m18e0;
};
struct C_417480_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_417480_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_417480_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_417480_4 {
    void sub_0fb63e0();
    char _0[0xb0];
    void* mb0;
    void* mb8;
    char _c0[0x20];
    unsigned char me0;
};
struct C_417480_5 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_417480_1* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_417480_6 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_417480_2* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_417480_7 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_417480_3* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
struct C_417480_8 {
    void sub_03fa5c0(unsigned, float) noexcept;
    char _0[0x18];
    C_417480_4* m18;
    char _20[0x70];
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
};
void C_417480::f_417480() noexcept {
    void* x10_1;
    void* x10_2;
    void* x10_3;
    void* x10_4;
    C_417480_1* x21_1;
    C_417480_2* x21_2;
    C_417480_3* x21_3;
    C_417480_4* x21_4;
    C_417480_5* x8_2;
    C_417480_5* x8_3;
    C_417480_6* x8_4;
    C_417480_6* x8_5;
    C_417480_7* x8_6;
    C_417480_7* x8_7;
    C_417480_8* x8_8;
    C_417480_8* x8_9;
    m18c8.m0->sub_03fa5c0(2, 0.0f);
    x8_2 = m18c8.m0;
    x21_1 = x8_2->m18;
    if (x21_1->me0 != 0) {
        x21_1->sub_0fb63e0();
        x8_2 = m18c8.m0;
    }
    x8_2->m98 = x21_1->mb8;
    x8_2->m90 = x21_1->mb0;
    x8_3 = m18c8.m0;
    x10_1 = x8_3->m98;
    x8_3->ma0 = x8_3->m90;
    x8_3->ma8 = x10_1;
    m18d0->sub_03fa5c0(2, 0.0f);
    x8_4 = m18d0;
    x21_2 = x8_4->m18;
    if (x21_2->me0 != 0) {
        x21_2->sub_0fb63e0();
        x8_4 = m18d0;
    }
    x8_4->m98 = x21_2->mb8;
    x8_4->m90 = x21_2->mb0;
    x8_5 = m18d0;
    x10_2 = x8_5->m98;
    x8_5->ma0 = x8_5->m90;
    x8_5->ma8 = x10_2;
    m18d8->sub_03fa5c0(2, 0.0f);
    x8_6 = m18d8;
    x21_3 = x8_6->m18;
    if (x21_3->me0 != 0) {
        x21_3->sub_0fb63e0();
        x8_6 = m18d8;
    }
    x8_6->m98 = x21_3->mb8;
    x8_6->m90 = x21_3->mb0;
    x8_7 = m18d8;
    x10_3 = x8_7->m98;
    x8_7->ma0 = x8_7->m90;
    x8_7->ma8 = x10_3;
    m18e0->sub_03fa5c0(2, 0.0f);
    x8_8 = m18e0;
    x21_4 = x8_8->m18;
    if (x21_4->me0 != 0) {
        x21_4->sub_0fb63e0();
        x8_8 = m18e0;
    }
    x8_8->m98 = x21_4->mb8;
    x8_8->m90 = x21_4->mb0;
    x8_9 = m18e0;
    x10_4 = x8_9->m98;
    x8_9->ma0 = x8_9->m90;
    x8_9->ma8 = x10_4;
    m18c8.sub_041b480(1);
}
}

namespace at_418c90 {
struct C_418c90_3;
struct C_418c90;
struct C_418c90_1;
struct C_418c90_2;
struct C_418c90_3 {
    void sub_03fa760(unsigned);
};
struct C_418c90 {
    void sub_04194b0(void*, unsigned);
    V4 sub_041b010();
    void f_418c90();
    char _0[0xff0];
    C_418c90_3 mff0;
    char _ff1[0x95f];
    float m1950;
    unsigned char m1954;
    char _1955[0x17];
    unsigned m196c;
};
struct C_418c90_1 {
    V4 m0;
};
struct C_418c90_2 {
    float m0;
};
extern C_418c90_2 data_1cc6e88;
void C_418c90::f_418c90() {
    float s0_2;
    float s0_3;
    float s0_4;
    C_418c90_1 fr0;
    fr0.m0 = sub_041b010();
    sub_04194b0(&fr0, m196c);
    auto v_8_ = m1954;
    s0_2 = m1950;
    if (v_8_ != 0) {
        goto L418cf0;
    }
n1:;
    if (!(s0_2 <= 0.0f)) {
        goto L418ce0;
    }
L418cd4:;
    mff0.sub_03fa760(15);
L418ce0:;
    return;
L418cf0:;
    s0_3 = s0_2 - data_1cc6e88.m0;
    s0_4 = (s0_3 < 0.0f ? 0.0f : s0_3);
    m1950 = s0_4;
    if (s0_4 <= 0.0f) {
        goto L418cd4;
    }
    goto L418ce0;
}
}

namespace at_419050 {
struct C_419050_2;
struct C_419050;
struct C_419050_1;
struct C_419050_2 {
    void sub_03fa760(unsigned);
};
struct C_419050 {
    void sub_04194b0(void*, void*);
    void f_419050();
    char _0[0xff0];
    C_419050_2 mff0;
    char _ff1[0x967];
    float m1958;
    unsigned char m195c;
};
struct C_419050_1 {
    float m0;
};
extern C_419050_1 data_1cc6e88;
void C_419050::f_419050() {
    sub_04194b0((void*)(&nn::util::Vector3f::ConstantZero), nullptr);
    auto v_3_ = m195c;
    float s0_1 = m1958;
    if (v_3_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        mff0.sub_03fa760(16);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1958 = s0_3;
    if (s0_3 <= 0.0f) {
        mff0.sub_03fa760(16);
        return;
    }
}
}

namespace at_419420 {
struct C_419420_3;
struct C_419420;
struct C_419420_1;
struct C_419420_2;
struct C_419420_4;
struct C_419420_3 {
    void sub_03fa760(unsigned);
};
struct C_419420 {
    void f_419420();
    char _0[0xff0];
    C_419420_3 mff0;
    char _ff1[0x8d7];
    C_419420_4* m18c8;
    char _18d0[0x90];
    float m1960;
    unsigned char m1964;
};
struct C_419420_1 {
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
struct C_419420_2 {
    float m0;
};
struct C_419420_4 {
    char _0[0x110];
    C_419420_1* m110;
};
extern C_419420_2 data_1cc6e88;
void C_419420::f_419420() {
    C_419420_1* x0_1;
    auto v_3_ = m1964;
    float s0_1 = m1960;
    if (v_3_ == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        x0_1 = m18c8->m110;
        x0_1->v21(0);
        mff0.sub_03fa760(0);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m1960 = s0_3;
    if (s0_3 <= 0.0f) {
        x0_1 = m18c8->m110;
        x0_1->v21(0);
        mff0.sub_03fa760(0);
        return;
    }
}
}

namespace at_4194a0 {
struct C_4194a0_1;
struct C_4194a0;
struct C_4194a0_1 {
    void sub_03fa760(unsigned);
};
struct C_4194a0 {
    void f_4194a0();
    char _0[0xff0];
    C_4194a0_1 mff0;
};
void C_4194a0::f_4194a0() {
    mff0.sub_03fa760(18);
}
}

namespace at_41af10 {
struct C_41af10_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_41af10_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_41af10(unsigned long x0, unsigned long x1) {
    C_41af10_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1));
}
}

namespace at_41af90 {
struct C_41af90_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_41af90_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_41af90(unsigned long x0, unsigned long x1) {
    C_41af90_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 100) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1 * 48));
}
}

namespace at_41b0b0 {
struct C_41b0b0;
struct C_41b0b0_1;
struct C_41b0b0 {
    V4 f_41b0b0() noexcept;
    char _0[0x264];
    float m264;
    char _268[0x1248];
    C_41b0b0_1* m14b0;
};
struct C_41b0b0_1 {
    void sub_0fb63e0();
    char _0[0xb4];
    float mb4;
    char _b8[0x28];
    unsigned char me0;
};
V4 C_41b0b0::f_41b0b0() noexcept {
    C_41b0b0_1* x20_1 = m14b0;
    if (x20_1->me0 != 0) {
        x20_1->sub_0fb63e0();
    }
    float s0_2 = x20_1->mb4 - m264;
    return vOne((s0_2 > 0.0f ? -s0_2 : 0.0f));
}
}

namespace at_41b480 {
struct C_41b480;
struct C_41b480_1;
struct C_41b480_2;
struct C_41b480_3;
struct C_41b480_4;
struct C_41b480_5;
struct C_41b480_6;
struct C_41b480_7;
struct C_41b480_8;
struct C_41b480 {
    void f_41b480(unsigned p1);
    C_41b480_1* m0;
    C_41b480_2* m8;
    C_41b480_3* m10;
    C_41b480_4* m18;
};
struct C_41b480_1 {
    char _0[0x50];
    C_41b480_5* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b480_2 {
    char _0[0x50];
    C_41b480_6* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b480_3 {
    char _0[0x50];
    C_41b480_7* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b480_4 {
    char _0[0x50];
    C_41b480_8* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b480_5 {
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
struct C_41b480_6 {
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
struct C_41b480_7 {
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
struct C_41b480_8 {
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
void C_41b480::f_41b480(unsigned p1) {
    C_41b480_1* x8_1 = m0;
    if (x8_1->mb0) {
        x8_1->m50->v21(p1 & 1);
    }
    C_41b480_2* x8_4 = m8;
    if (x8_4->mb0) {
        x8_4->m50->v21(p1 & 1);
    }
    C_41b480_3* x8_7 = m10;
    if (x8_7->mb0) {
        x8_7->m50->v21(p1 & 1);
    }
    C_41b480_4* x8_10 = m18;
    if (x8_10->mb0) {
        x8_10->m50->v21(p1 & 1);
        return;
    }
}
}

namespace at_41b530 {
struct C_41b530;
struct C_41b530_1;
struct C_41b530 {
    unsigned f_41b530();
    char _0[0x8];
    C_41b530_1* m8;
    void* m10;
};
struct C_41b530_1 {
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
unsigned C_41b530::f_41b530() {
    C_41b530_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return 1;
    }
    return m8->v23(0);
}
}

namespace at_41b660 {
struct C_41b660;
struct C_41b660_1;
struct C_41b660_2;
struct C_41b660_3;
struct C_41b660_4;
struct C_41b660_5;
struct C_41b660_6;
struct C_41b660_7;
struct C_41b660_8;
struct C_41b660_9;
struct C_41b660_10;
struct C_41b660_11;
struct C_41b660_12;
struct C_41b660 {
    void f_41b660(unsigned p1);
    C_41b660_1* m0;
    C_41b660_2* m8;
    C_41b660_3* m10;
    C_41b660_4* m18;
    C_41b660_5* m20;
    C_41b660_6* m28;
};
struct C_41b660_1 {
    char _0[0x50];
    C_41b660_7* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_2 {
    char _0[0x50];
    C_41b660_8* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_3 {
    char _0[0x50];
    C_41b660_9* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_4 {
    char _0[0x50];
    C_41b660_10* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_5 {
    char _0[0x50];
    C_41b660_11* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_6 {
    char _0[0x50];
    C_41b660_12* m50;
    char _58[0x58];
    void* mb0;
};
struct C_41b660_7 {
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
struct C_41b660_8 {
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
struct C_41b660_9 {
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
struct C_41b660_10 {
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
struct C_41b660_11 {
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
struct C_41b660_12 {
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
void C_41b660::f_41b660(unsigned p1) {
    C_41b660_1* x8_1 = m0;
    if (x8_1->mb0) {
        x8_1->m50->v21(p1 & 1);
    }
    C_41b660_2* x8_4 = m8;
    if (x8_4->mb0) {
        x8_4->m50->v21(p1 & 1);
    }
    C_41b660_3* x8_7 = m10;
    if (x8_7->mb0) {
        x8_7->m50->v21(p1 & 1);
    }
    C_41b660_4* x8_10 = m18;
    if (x8_10->mb0) {
        x8_10->m50->v21(p1 & 1);
    }
    C_41b660_5* x8_13 = m20;
    if (x8_13->mb0) {
        x8_13->m50->v21(p1 & 1);
    }
    C_41b660_6* x8_16 = m28;
    if (x8_16->mb0) {
        x8_16->m50->v21(p1 & 1);
        return;
    }
}
}

namespace at_41b750 {
struct C_41b750;
struct C_41b750_1;
struct C_41b750_2;
struct C_41b750_3;
struct C_41b750_4;
struct C_41b750 {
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
    virtual C_41b750_4* v24(unsigned);
    void f_41b750();
};
struct C_41b750_1 {
    V4 m0;
};
struct C_41b750_2 {
    void sub_10c53b0(void*);
};
struct C_41b750_3 {
    V4 m0;
};
struct C_41b750_4 {
    C_41b750_2* m0;
};
extern C_41b750_3 data_16ae050;
void C_41b750::f_41b750() {
    C_41b750_1 fr0;
    C_41b750_2* x0_2 = v24(0)->m0;
    fr0.m0 = data_16ae050.m0;
    x0_2->sub_10c53b0(&fr0);
}
}

namespace at_41b790 {
struct C_41b790;
struct C_41b790_1;
struct C_41b790_2;
struct C_41b790_3;
struct C_41b790_4;
struct C_41b790 {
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
    virtual C_41b790_4* v24(unsigned);
    void f_41b790();
};
struct C_41b790_1 {
    V4 m0;
};
struct C_41b790_2 {
    void sub_10c53b0(void*);
};
struct C_41b790_3 {
    V4 m0;
};
struct C_41b790_4 {
    C_41b790_2* m0;
};
extern C_41b790_3 data_16aeb20;
void C_41b790::f_41b790() {
    C_41b790_1 fr0;
    C_41b790_2* x0_2 = v24(0)->m0;
    fr0.m0 = data_16aeb20.m0;
    x0_2->sub_10c53b0(&fr0);
}
}

}
// family 0x0410420 _ZN3per9at_4104208C_4104208f_410420EPNS0_10C_410420_3EPvS4_
// family 0x0410770 _ZN3per9at_4107708C_4107708f_410770EPvS2_
// family 0x0411060 _ZN3per9at_4110608C_4110608f_411060EPNS0_10C_411060_2E
// family 0x0411100 _ZN3per9at_4111008C_4111008f_411100Ev
// family 0x0413600 _ZN3per9at_4136008C_4136008f_413600EPNS0_10C_413600_3EPv
// family 0x0413840 _ZN3per9at_4138408f_413840EPNS0_10C_413840_2EjPvS3_
// family 0x0413a40 _ZN3per9at_413a408f_413a40EPNS0_10C_413a40_1E
// family 0x0413b80 _ZN3per9at_413b808C_413b808f_413b80EPNS0_10C_413b80_3E
// family 0x0416440 _ZN3per9at_4164408C_4164408f_416440Ev
// family 0x0416460 _ZN3per9at_4164608C_4164608f_416460Ev
// family 0x0416850 _ZN3per9at_4168508C_4168508f_416850Ev
// family 0x0416880 _ZN3per9at_4168808C_4168808f_416880Ev
// family 0x0416920 _ZN3per9at_4169208C_4169208f_416920Ev
// family 0x0416960 _ZN3per9at_4169608C_4169608f_416960Ev
// family 0x0416a00 _ZN3per9at_416a008C_416a008f_416a00Ev
// family 0x0416b10 _ZN3per9at_416b108C_416b108f_416b10Ev
// family 0x0416bf0 _ZN3per9at_416bf08C_416bf08f_416bf0Ev
// family 0x0416c10 _ZN3per9at_416c108C_416c108f_416c10Ev
// family 0x0416c50 _ZN3per9at_416c508C_416c508f_416c50Ev
// family 0x0416e50 _ZN3per9at_416e508C_416e508f_416e50Ev
// family 0x0416e60 _ZN3per9at_416e608C_416e608f_416e60Ev
// family 0x04170d0 _ZN3per9at_4170d08C_4170d08f_4170d0Ev
// family 0x0417170 _ZN3per9at_4171708C_4171708f_417170Ev
// family 0x04171b0 _ZN3per9at_4171b08C_4171b08f_4171b0Ev
// family 0x0417230 _ZN3per9at_4172308C_4172308f_417230Ev
// family 0x0417340 _ZN3per9at_4173408C_4173408f_417340Ev
// family 0x0417420 _ZN3per9at_4174208C_4174208f_417420Ev
// family 0x0417440 _ZN3per9at_4174408C_4174408f_417440Ev
// family 0x0417480 _ZN3per9at_4174808C_4174808f_417480Ev
// family 0x0418c90 _ZN3per9at_418c908C_418c908f_418c90Ev
// family 0x0419050 _ZN3per9at_4190508C_4190508f_419050Ev
// family 0x0419420 _ZN3per9at_4194208C_4194208f_419420Ev
// family 0x04194a0 _ZN3per9at_4194a08C_4194a08f_4194a0Ev
// family 0x041af10 _ZN3per9at_41af108f_41af10Emm
// family 0x041af90 _ZN3per9at_41af908f_41af90Emm
// family 0x041b0b0 _ZN3per9at_41b0b08C_41b0b08f_41b0b0Ev
// family 0x041b480 _ZN3per9at_41b4808C_41b4808f_41b480Ej
// family 0x041b530 _ZN3per9at_41b5308C_41b5308f_41b530Ev
// family 0x041b660 _ZN3per9at_41b6608C_41b6608f_41b660Ej
// family 0x041b750 _ZN3per9at_41b7508C_41b7508f_41b750Ev
// family 0x041b790 _ZN3per9at_41b7908C_41b7908f_41b790Ev
