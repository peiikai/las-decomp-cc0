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
#include "actor/back.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_7e0ee0 {
struct C_7e0ee0;
struct C_7e0ee0_1;
struct C_7e0ee0 {
    unsigned long f_7e0ee0();
    char _0[0x8];
    C_7e0ee0_1* m8;
    void* m10;
};
struct C_7e0ee0_1 {
    char _0[0x2f0];
    void* m2f0;
    char _2f8[0x224];
    unsigned char m51c;
};
unsigned long C_7e0ee0::f_7e0ee0() {
    unsigned long x0_1;
    void* x20_1;
    C_7e0ee0_1* x8_1;
    C_7e0ee0_1* x8_4;
    x8_1 = m8;
    x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
L7e0f90:;
        x0_1 = 1;
    } else {
        x8_4 = m8;
        if (x8_4->m2f0) {
            x0_1 = x8_4->m51c != 0;
        } else {
            goto L7e0f90;
        }
    }
    return x0_1;
}
}

namespace at_7e16a0 {
unsigned f_7e16a0(unsigned p0) {
    switch ((unsigned long)p0 & 255) {
    case 0: case 1: case 2: case 3: case 4: case 5: goto L7e16c4;
    case 6: goto L7e16c8;
    case 7: goto L7e16d0;
    case 8: goto L7e16d8;
    case 9: goto L7e16e0;
    case 10: goto L7e16e8;
    case 11: goto L7e16f0;
    case 12: goto L7e16f8;
    case 13: goto L7e1700;
    case 14: goto L7e1708;
    case 15: goto L7e1710;
    case 16: goto L7e1718;
    case 17: goto L7e1720;
    case 18: goto L7e1728;
    case 19: goto L7e1730;
    case 20: goto L7e1738;
    case 21: goto L7e1740;
    case 22: goto L7e1748;
    case 23: goto L7e1750;
    case 24: goto L7e1758;
    case 25: goto L7e1760;
    case 26: goto L7e1768;
    case 27: goto L7e1770;
    case 28: goto L7e1778;
    case 29: goto L7e1780;
    case 30: goto L7e1788;
    case 31: goto L7e1790;
    case 32: goto L7e1798;
    case 33: goto L7e17a0;
    case 34: goto L7e17a8;
    case 35: goto L7e17b0;
    case 36: goto L7e17b8;
    case 37: goto L7e17c0;
    case 38: goto L7e17c8;
    case 39: goto L7e17d0;
    case 40: goto L7e17d8;
    case 41: goto L7e17e0;
    case 43: goto L7e17f0;
    case 44: goto L7e17f8;
    case 45: goto L7e1800;
    case 46: goto L7e1808;
    case 47: goto L7e1810;
    case 48: goto L7e1818;
    case 49: goto L7e1820;
    case 50: goto L7e1828;
    case 51: goto L7e1830;
    case 52: goto L7e1838;
    case 53: goto L7e1840;
    case 54: goto L7e1848;
    case 55: goto L7e1850;
    case 56: goto L7e1858;
    case 57: goto L7e1860;
    case 58: goto L7e1868;
    case 59: goto L7e1870;
    case 60: goto L7e1878;
    case 61: goto L7e1880;
    case 62: goto L7e1888;
    case 63: goto L7e1890;
    case 64: goto L7e1898;
    case 65: goto L7e18a0;
    case 66: goto L7e18a8;
    default: goto L7e17e8;
    }
L7e16c4:;
    return p0;
L7e16c8:;
    return 60;
L7e16d0:;
    return 6;
L7e16d8:;
    return 7;
L7e16e0:;
    return 8;
L7e16e8:;
    return 9;
L7e16f0:;
    return 10;
L7e16f8:;
    return 11;
L7e1700:;
    return 12;
L7e1708:;
    return 13;
L7e1710:;
    return 14;
L7e1718:;
    return 15;
L7e1720:;
    return 16;
L7e1728:;
    return 17;
L7e1730:;
    return 18;
L7e1738:;
    return 19;
L7e1740:;
    return 20;
L7e1748:;
    return 21;
L7e1750:;
    return 22;
L7e1758:;
    return 23;
L7e1760:;
    return 24;
L7e1768:;
    return 25;
L7e1770:;
    return 26;
L7e1778:;
    return 27;
L7e1780:;
    return 28;
L7e1788:;
    return 29;
L7e1790:;
    return 30;
L7e1798:;
    return 31;
L7e17a0:;
    return 32;
L7e17a8:;
    return 33;
L7e17b0:;
    return 34;
L7e17b8:;
    return 35;
L7e17c0:;
    return 36;
L7e17c8:;
    return 37;
L7e17d0:;
    return 38;
L7e17d8:;
    return 39;
L7e17e0:;
    return 40;
L7e17e8:;
    return 127;
L7e17f0:;
    return 42;
L7e17f8:;
    return 43;
L7e1800:;
    return 50;
L7e1808:;
    return 51;
L7e1810:;
    return 52;
L7e1818:;
    return 53;
L7e1820:;
    return 54;
L7e1828:;
    return 55;
L7e1830:;
    return 56;
L7e1838:;
    return 57;
L7e1840:;
    return 120;
L7e1848:;
    return 121;
L7e1850:;
    return 122;
L7e1858:;
    return 123;
L7e1860:;
    return 124;
L7e1868:;
    return 125;
L7e1870:;
    return 48;
L7e1878:;
    return 49;
L7e1880:;
    return 45;
L7e1888:;
    return 44;
L7e1890:;
    return 47;
L7e1898:;
    return 113;
L7e18a0:;
    return 110;
L7e18a8:;
    return 116;
}
}

namespace at_7e2a10 {
struct C_7e2a10;
struct C_7e2a10_1;
struct C_7e2a10_2;
struct C_7e2a10_3;
struct C_7e2a10_4;
struct C_7e2a10_5;
struct C_7e2a10 {
    void f_7e2a10(C_7e2a10_3* x1);
    void* m0;
    void* m8;
};
struct C_7e2a10_1 {
    unsigned sub_109f860(void*);
    void* m0;
};
struct C_7e2a10_2 {
    void* m0;
    unsigned long m8;
};
struct C_7e2a10_3 {
    void* m0;
};
struct C_7e2a10_4 {
    C_7e2a10_5* m0;
};
struct C_7e2a10_5 {
    char _0[0x9a];
    unsigned char m9a;
};
void sub_08d08e0(unsigned, unsigned, unsigned);
extern char data_16c4cfd;
extern __attribute__((aligned(8))) C_7e2a10_4 data_1cc1368;
void C_7e2a10::f_7e2a10(C_7e2a10_3* x1) {
    unsigned x0_2;
    unsigned x0_3;
    C_7e2a10_1 frh;
    C_7e2a10_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16c4cfd;
    fr0.m8 = 8;
    cw.on = true;
    x0_2 = frh.sub_109f860(&fr0);
    cw.on = false;
    x0_3 = 29;
    switch ((unsigned long)x0_2 & 255) {
    case 0: goto L7e2a74;
    case 1: goto L7e2ae8;
    case 2: goto L7e2a84;
    case 3: goto L7e2a8c;
    case 4: goto L7e2a94;
    case 5: goto L7e2a9c;
    case 6: goto L7e2aa4;
    case 7: goto L7e2aac;
    case 8: goto L7e2ab4;
    case 9: goto L7e2abc;
    case 10: goto L7e2ac4;
    case 11: goto L7e2acc;
    case 12: goto L7e2ad4;
    case 14: goto L7e2adc;
    case 15: goto L7e2ae4;
    default: goto L7e2af4;
    }
L7e2a74:;
    data_1cc1368.m0->m9a = 0;
    goto L7e2af4;
L7e2a84:;
    x0_3 = 30;
    goto L7e2ae8;
L7e2a8c:;
    x0_3 = 31;
    goto L7e2ae8;
L7e2a94:;
    x0_3 = 32;
    goto L7e2ae8;
L7e2a9c:;
    x0_3 = 33;
    goto L7e2ae8;
L7e2aa4:;
    x0_3 = 34;
    goto L7e2ae8;
L7e2aac:;
    x0_3 = 35;
    goto L7e2ae8;
L7e2ab4:;
    x0_3 = 36;
    goto L7e2ae8;
L7e2abc:;
    x0_3 = 37;
    goto L7e2ae8;
L7e2ac4:;
    x0_3 = 38;
    goto L7e2ae8;
L7e2acc:;
    x0_3 = 39;
    goto L7e2ae8;
L7e2ad4:;
    x0_3 = 40;
    goto L7e2ae8;
L7e2adc:;
    x0_3 = 42;
    goto L7e2ae8;
L7e2ae4:;
    x0_3 = 43;
L7e2ae8:;
    sub_08d08e0(x0_3, 1, 0xffffffff);
L7e2af4:;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_7e6460 {
struct C_7e6460_0;
struct C_7e6460_1;
struct C_7e6460_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_7e6460_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_7e6460_0 data_1c971c0;
extern C_7e6460_1 data_1cab1d8;
void f_7e6460() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(4);
}
}

namespace at_7e76e0 {
struct C_7e76e0 {
    unsigned long f_7e76e0();
    char _0[0x88];
    unsigned m88;
};
unsigned long C_7e76e0::f_7e76e0() {
    return (unsigned long)(__atomic_load_n(&m88, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_7e7750 {
struct C_7e7750 {
    unsigned f_7e7750();
    char _0[0xb0];
    unsigned char mb0;
};
unsigned C_7e7750::f_7e7750() {
    return __atomic_load_n(&mb0, __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_7e77b0 {
struct C_7e77b0_0 {
    void* m0;
};
unsigned f_7e77b0(C_7e77b0_0* x0) {
    return __atomic_load_n((unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 176), __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_7e77d0 {
struct C_7e77d0_2;
struct C_7e77d0;
struct C_7e77d0_1;
struct C_7e77d0_3;
struct C_7e77d0_2 {
    void sub_07e5f00();
    void* m0;
};
struct C_7e77d0 {
    void f_7e77d0();
    void* m0;
    char _8[0x8];
    Owner* m10;
    C_7e77d0_2 m18;
    C_7e77d0_1* m20;
    C_7e77d0_1* m28;
    char _30[0x20];
    Owner* m50;
    void* m58;
    void* m60;
    void* m68;
    char _70[0x8];
    C_7e77d0_3* m78;
    char _80[0x10];
    std::__1::recursive_mutex m90;
    char _91[0x27];
    void* mb8;
};
struct C_7e77d0_1 {
    void* m0;
};
struct C_7e77d0_3 {
    void sub_00b0b60();
};
void lib_backBy8(void*, void*) __asm__("backBy8");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbc170;
void C_7e77d0::f_7e77d0() {
    m0 = &data_1bbc170;
    mb8 = ((char*)&data_1bbc170 + 88);
    m58 = &data_1b59608;
    m90.~recursive_mutex();
    m78->sub_00b0b60();
    Owner* x20_1 = m50;
    m58 = &data_1b59650;
    m60 = &data_1b59698;
    m68 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m18.sub_07e5f00();
    C_7e77d0_1* x21_1 = m20;
    C_7e77d0_1* x22_1 = m28;
    if (x21_1 != x22_1) {
        do {
            void* x0_4 = x21_1->m0;
            x21_1 = x21_1 + 1;
            ::operator delete(x0_4);
        } while (x22_1 != x21_1);
        backBy8(&m28, m20);
    }
    void* x0_5 = m18.m0;
    if (x0_5) {
        ::operator delete(x0_5);
    }
    Owner* x0_6 = m10;
    if (!x0_6) {
        return;
    }
    x0_6->__release_weak();
}
}

namespace at_7e8170 {
struct C_7e8170;
struct C_7e8170_1;
struct C_7e8170 {
    void f_7e8170();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7e8170_1* m20;
};
struct C_7e8170_1 {
    void sub_07e8110();
};
extern char data_1bbc3a8;
void C_7e8170::f_7e8170() {
    m0 = &data_1bbc3a8;
    m20->sub_07e8110();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_7e81c0 {
struct C_7e81c0;
struct C_7e81c0_1;
struct C_7e81c0 {
    void f_7e81c0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7e81c0_1* m20;
};
struct C_7e81c0_1 {
    void sub_07e8110();
};
extern char data_1bbc3a8;
void C_7e81c0::f_7e81c0() {
    m0 = &data_1bbc3a8;
    m20->sub_07e8110();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_7e8290 {
struct C_7e8290_0;
struct C_7e8290_1;
struct C_7e8290_2;
struct C_7e8290_3;
struct C_7e8290_4;
struct C_7e8290_0 {
    void sub_0f01330();
};
struct C_7e8290_1 {
    void sub_07e8110() noexcept;
};
struct C_7e8290_2 {
    void sub_07e7eb0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7e8290_0* m18;
    C_7e8290_1* m20;
};
struct C_7e8290_3 {
    void sub_0ecc6e0();
};
struct C_7e8290_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbc3a8;
extern C_7e8290_3 data_1c971c0;
extern C_7e8290_4 data_1cab1d8;
void f_7e8290() {
    C_7e8290_0* x0_2;
    C_7e8290_1* x19_1;
    C_7e8290_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c12_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        data_1c971c0.sub_0ecc6e0();
        c12.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_07e7eb0();
    x0_2 = fr8.m18;
    x19_1 = fr8.m20;
    if (x0_2) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        {
        auto c11_ = [&]() INLINE {
            x19_1->sub_07e8110();
            fr8.m0 = &data_1bbc3a8;
            x19_1->sub_07e8110();
            if (fr8.m10 == 0) {
                return;
            }
            fr8.m8->unlock();
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x0_2->sub_0f01330();
        c11.on = false;
        }
        x19_1->sub_07e8110();
    }
    fr8.m0 = &data_1bbc3a8;
    x19_1->sub_07e8110();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_7e86b0 {
struct C_7e86b0_4;
struct C_7e86b0;
struct C_7e86b0_1;
struct C_7e86b0_2;
struct C_7e86b0_3;
struct C_7e86b0_4 {
};
struct C_7e86b0 {
    void f_7e86b0(C_7e86b0_2* x1, C_7e86b0_3* x2);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_7e86b0_4 m20;
    char _21[0x1f];
    void* m40;
    char _48[0x8];
    unsigned char m50;
    char _51[0x7];
    void* m58;
};
struct C_7e86b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*, void*);
    virtual void v3(void*, void*);
};
struct C_7e86b0_2 {
    void* m0;
    Owner* m8;
};
struct C_7e86b0_3 {
    char _0[0x20];
    C_7e86b0_1* m20;
};
extern char data_1bbc428;
void C_7e86b0::f_7e86b0(C_7e86b0_2* x1, C_7e86b0_3* x2) {
    C_7e86b0_1* x0_1;
    C_7e86b0_1* x0_2;
    void* x0_3;
    Owner* x8_5;
    m0 = &data_1bbc428;
    m58 = ((char*)&data_1bbc428 + 88);
    m8 = x1->m0;
    x8_5 = x1->m8;
    m10 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    x0_1 = x2->m20;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m10;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        if ((void*)x2 == (void*)x0_1) {
            m40 = &m20;
            x0_2 = x2->m20;
            cw.on = true;
            x0_2->v3(&m20, x2);
            cw.on = false;
        } else {
            cw.on = true;
            x0_3 = x0_1->v2(x1, x2);
            cw.on = false;
            m40 = x0_3;
        }
    } else {
        m40 = nullptr;
    }
    m50 = 0;
}
}

namespace at_7e87e0 {
struct C_7e87e0;
struct C_7e87e0_1;
struct C_7e87e0 {
    void f_7e87e0();
    char _0[0x8];
    C_7e87e0_1* m8;
};
struct C_7e87e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
LOCAL void C_7e87e0::f_7e87e0() {
    m8->v2();
}
}

namespace at_7e8810 {
struct C_7e8810_0;
struct C_7e8810_1;
struct C_7e8810_2;
struct C_7e8810_3;
struct TC_7e8810_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
};
struct C_7e8810_0 {
    C_7e8810_3* m0;
    char _8[0x38];
    C_7e8810_1* m40;
    char _48[0x8];
    unsigned char m50;
};
struct C_7e8810_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_7e8810_2 {
    void* m0;
};
struct C_7e8810_3 {
    char _0[0x18];
    void* m18;
};
C_7e8810_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_7e8810(C_7e8810_0* x0) {
    if (((unsigned (*)(unsigned))x0->m0->m18)((unsigned)(unsigned long)x0) >> 0 & 1 || ((TC_7e8810_0*)x0)->v5() >> 0 & 1) {
        return;
    }
    __atomic_store_n(&x0->m50, 1, __ATOMIC_RELEASE);
    C_7e8810_1* x0_4 = x0->m40;
    if (x0_4) {
        x0_4->v6();
        return;
    }
    C_7e8810_2* x0_6 = lib___cxa_allocate_exception(8);
    x0_6->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_6, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_7e8920 {
struct C_7e8920_2;
struct C_7e8920;
struct C_7e8920_1;
struct C_7e8920_2 {
};
struct C_7e8920 {
    void f_7e8920();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    C_7e8920_2 m20;
    char _21[0x1f];
    C_7e8920_1* m40;
    char _48[0x10];
    void* m58;
};
struct C_7e8920_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bbc428;
void C_7e8920::f_7e8920() {
    m0 = &data_1bbc428;
    m58 = ((char*)&data_1bbc428 + 88);
    void* x8_4 = &m20;
    C_7e8920_1* x0_1p = m40;
    if ((void*)x8_4 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_7e8ad0 {
struct C_7e8ad0;
struct C_7e8ad0_1;
struct C_7e8ad0_2;
struct C_7e8ad0_3;
struct C_7e8ad0_4;
struct C_7e8ad0 {
    void sub_08cf800(void*);
    void f_7e8ad0(C_7e8ad0_4* x1);
};
struct C_7e8ad0_1 {
    void* m0;
};
struct C_7e8ad0_2 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_7e8ad0_3 {
    void* m0;
    unsigned long m8;
};
struct C_7e8ad0_4 {
    void* m0;
};
extern char data_16e9f53;
void C_7e8ad0::f_7e8ad0(C_7e8ad0_4* x1) {
    C_7e8ad0_1 frh;
    C_7e8ad0_2 fr10;
    C_7e8ad0_3 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16e9f53;
    fr0.m8 = 10;
    cw.on = true;
    fr10.sub_109fc50(&frh, &fr0);
    cw.on = false;
    sub_08cf800(&fr10);
}
}

namespace at_7ea1d0 {
struct C_7ea1d0;
struct C_7ea1d0_1;
struct C_7ea1d0 {
    void f_7ea1d0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7ea1d0_1* m20;
};
struct C_7ea1d0_1 {
    void sub_07ea170();
};
extern char data_1bbc618;
void C_7ea1d0::f_7ea1d0() {
    m0 = &data_1bbc618;
    m20->sub_07ea170();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_7ea220 {
struct C_7ea220;
struct C_7ea220_1;
struct C_7ea220 {
    void f_7ea220();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7ea220_1* m20;
};
struct C_7ea220_1 {
    void sub_07ea170();
};
extern char data_1bbc618;
void C_7ea220::f_7ea220() {
    m0 = &data_1bbc618;
    m20->sub_07ea170();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_7eaf30 {
struct C_7eaf30_0;
struct C_7eaf30_1;
struct C_7eaf30_2;
struct C_7eaf30_3;
struct C_7eaf30_4;
struct C_7eaf30_5;
struct C_7eaf30_6;
struct C_7eaf30_7;
struct C_7eaf30_0 {
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    char _19[0x3];
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    unsigned m50;
    unsigned m54;
    unsigned m58;
    unsigned m5c;
    unsigned m60;
    unsigned m64;
    unsigned m68;
    unsigned m6c;
    unsigned m70;
    unsigned m74;
    unsigned m78;
    unsigned m7c;
    unsigned m80;
    unsigned m84;
    unsigned m88;
    unsigned m8c;
    unsigned m90;
    unsigned m94;
    unsigned m98;
    unsigned m9c;
    unsigned ma0;
    unsigned ma4;
    unsigned ma8;
    unsigned mac;
    unsigned mb0;
    unsigned mb4;
    unsigned mb8;
    unsigned mbc;
    unsigned mc0;
    unsigned mc4;
    unsigned mc8;
    unsigned mcc;
    char _d0[0x20];
    void* mf0;
    char _f8[0x28];
    void* m120;
    char _128[0x28];
    void* m150;
    char _158[0x28];
    void* m180;
    char _188[0x28];
    void* m1b0;
    char _1b8[0x28];
    void* m1e0;
};
struct C_7eaf30_1 {
    void sub_07ea170();
};
struct C_7eaf30_2 {
    char _0[0x62e8];
    C_7eaf30_7* m62e8;
    char _62f0[0xa];
    unsigned char m62fa;
};
struct C_7eaf30_3 {
    void sub_07e9eb0(unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7eaf30_2* m18;
    C_7eaf30_1* m20;
};
struct C_7eaf30_4 {
    void sub_0ecc6e0();
};
struct C_7eaf30_5 {
    unsigned char m0;
};
struct C_7eaf30_6 {
    C_7eaf30_0* m0;
};
struct C_7eaf30_7 {
    char _0[0x60];
    unsigned m60;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
unsigned sub_0ede240();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbc618;
extern C_7eaf30_4 data_1c971c0;
extern C_7eaf30_5 data_1cab1d8;
extern __attribute__((aligned(8))) C_7eaf30_6 data_1cc3228;
unsigned f_7eaf30() {
    C_7eaf30_0* x0_9;
    unsigned x19_2;
    C_7eaf30_1* x19_3;
    C_7eaf30_2* x20_1;
    unsigned x21_1;
    C_7eaf30_3 fr8;
    if (!data_1cc3228.m0) {
        x0_9 = (C_7eaf30_0*)::operator new(496);
        x0_9->m0 = nullptr;
        x0_9->m10 = nullptr;
        x0_9->m8 = nullptr;
        x0_9->m18 = 255;
        x0_9->m1c = 0;
        x0_9->m20 = 0;
        x0_9->m24 = 0;
        x0_9->m28 = 0;
        x0_9->m2c = 0;
        x0_9->m30 = 0;
        x0_9->m34 = 0;
        x0_9->m38 = 0;
        x0_9->m3c = 0;
        x0_9->m40 = 0;
        x0_9->m44 = 0;
        x0_9->m48 = 0;
        x0_9->m4c = 0;
        x0_9->m50 = 0;
        x0_9->m54 = 0;
        x0_9->m58 = 0;
        x0_9->m5c = 0;
        x0_9->m60 = 0;
        x0_9->m64 = 0;
        x0_9->m68 = 0;
        x0_9->m6c = 0;
        x0_9->m70 = 0;
        x0_9->m74 = 0;
        x0_9->m78 = 0;
        x0_9->m7c = 0;
        x0_9->m80 = 0;
        x0_9->m84 = 0;
        x0_9->m88 = 0;
        x0_9->m8c = 0;
        x0_9->m90 = 0;
        x0_9->m94 = 0;
        x0_9->m98 = 0;
        x0_9->m9c = 0;
        x0_9->ma0 = 0;
        x0_9->ma4 = 0;
        x0_9->ma8 = 0;
        x0_9->mac = 0;
        x0_9->mb0 = 0;
        x0_9->mb4 = 0;
        x0_9->mb8 = 0;
        x0_9->mbc = 0;
        x0_9->mc0 = 0;
        x0_9->mc4 = 0;
        x0_9->mc8 = 0;
        x0_9->mcc = 0;
        x0_9->mf0 = nullptr;
        x0_9->m120 = nullptr;
        x0_9->m150 = nullptr;
        x0_9->m180 = nullptr;
        x0_9->m1b0 = nullptr;
        x0_9->m1e0 = nullptr;
        data_1cc3228.m0 = x0_9;
    }
    x19_2 = sub_0ede240();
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
    fr8.sub_07e9eb0(x19_2);
    x20_1 = fr8.m18;
    x19_3 = fr8.m20;
    if (x20_1) {
        if (x19_3) {
            ((Owner*)x19_3)->__add_shared();
        }
        x21_1 = x20_1->m62fa;
        x19_3->sub_07ea170();
        if (x21_1 != 0) {
            if (x19_3) {
                ((Owner*)x19_3)->__add_shared();
            }
            x20_1 = (C_7eaf30_2*)(x20_1->m62e8->m60 >> 31 ^ 1);
            x19_3->sub_07ea170();
        } else {
            x20_1 = nullptr;
        }
    }
    fr8.m0 = &data_1bbc618;
    x19_3->sub_07ea170();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
    return (unsigned)(unsigned long)x20_1;
}
}

namespace at_7ebc50 {
struct C_7ebc50_0;
struct C_7ebc50_1;
struct C_7ebc50_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_7ebc50_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_7ebc50_0 data_1c971c0;
extern C_7ebc50_1 data_1cab1d8;
void f_7ebc50() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(17);
}
}

namespace at_7ec340 {
struct C_7ec340;
struct C_7ec340_1;
struct C_7ec340 {
    void f_7ec340();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7ec340_1* m20;
};
struct C_7ec340_1 {
    void sub_07ec2e0();
};
extern char data_1bbc800;
void C_7ec340::f_7ec340() {
    m0 = &data_1bbc800;
    m20->sub_07ec2e0();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_7ec390 {
struct C_7ec390;
struct C_7ec390_1;
struct C_7ec390 {
    void f_7ec390();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7ec390_1* m20;
};
struct C_7ec390_1 {
    void sub_07ec2e0();
};
extern char data_1bbc800;
void C_7ec390::f_7ec390() {
    m0 = &data_1bbc800;
    m20->sub_07ec2e0();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

namespace at_7ec830 {
struct C_7ec830_0;
struct C_7ec830_1;
struct C_7ec830_2;
struct C_7ec830_3;
struct C_7ec830_4;
struct C_7ec830_0 {
    void sub_07ec2e0();
};
struct C_7ec830_1 {
    char _0[0x230];
    unsigned m230;
};
struct C_7ec830_2 {
    void sub_07ec080();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_7ec830_1* m18;
    C_7ec830_0* m20;
};
struct C_7ec830_3 {
    void sub_0ecc6e0();
};
struct C_7ec830_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbc800;
extern C_7ec830_3 data_1c971c0;
extern C_7ec830_4 data_1cab1d8;
unsigned f_7ec830() {
    C_7ec830_0* x19_1;
    C_7ec830_1* x20_1;
    unsigned x21_1;
    C_7ec830_2 fr8;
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
    fr8.sub_07ec080();
    x20_1 = fr8.m18;
    x19_1 = fr8.m20;
    if (x20_1) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        x21_1 = x20_1->m230;
        x19_1->sub_07ec2e0();
        if (x21_1 != 0xffffffff) {
            if (x19_1) {
                ((Owner*)x19_1)->__add_shared();
            }
            x20_1 = (C_7ec830_1*)(x20_1->m230 != 0);
            x19_1->sub_07ec2e0();
        } else {
            x20_1 = nullptr;
        }
    }
    fr8.m0 = &data_1bbc800;
    x19_1->sub_07ec2e0();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
    return (unsigned)(unsigned long)x20_1;
}
}

namespace at_7ed4a0 {
struct C_7ed4a0_0;
struct C_7ed4a0_1;
struct C_7ed4a0_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_7ed4a0_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_7ed4a0_0 data_1c971c0;
extern C_7ed4a0_1 data_1cab1d8;
void f_7ed4a0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(3);
}
}

namespace at_7edb90 {
struct C_7edb90;
struct C_7edb90_1;
struct C_7edb90 {
    void f_7edb90();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7edb90_1* m20;
};
struct C_7edb90_1 {
    void sub_07edb30();
};
extern char data_1bbc9d0;
void C_7edb90::f_7edb90() {
    m0 = &data_1bbc9d0;
    m20->sub_07edb30();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_7edbe0 {
struct C_7edbe0;
struct C_7edbe0_1;
struct C_7edbe0 {
    void f_7edbe0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_7edbe0_1* m20;
};
struct C_7edbe0_1 {
    void sub_07edb30();
};
extern char data_1bbc9d0;
void C_7edbe0::f_7edbe0() {
    m0 = &data_1bbc9d0;
    m20->sub_07edb30();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

}
// family 0x07e0ee0 _ZN3per9at_7e0ee08C_7e0ee08f_7e0ee0Ev
// family 0x07e16a0 _ZN3per9at_7e16a08f_7e16a0Ej
// family 0x07e2a10 _ZN3per9at_7e2a108C_7e2a108f_7e2a10EPNS0_10C_7e2a10_3E
// family 0x07e6460 _ZN3per9at_7e64608f_7e6460Ev
// family 0x07e76e0 _ZN3per9at_7e76e08C_7e76e08f_7e76e0Ev
// family 0x07e7750 _ZN3per9at_7e77508C_7e77508f_7e7750Ev
// family 0x07e77b0 _ZN3per9at_7e77b08f_7e77b0EPNS0_10C_7e77b0_0E
// family 0x07e77d0 _ZN3per9at_7e77d08C_7e77d08f_7e77d0Ev
// family 0x07e8170 _ZN3per9at_7e81708C_7e81708f_7e8170Ev
// family 0x07e81c0 _ZN3per9at_7e81c08C_7e81c08f_7e81c0Ev
// family 0x07e8290 _ZN3per9at_7e82908f_7e8290Ev
// family 0x07e86b0 _ZN3per9at_7e86b08C_7e86b08f_7e86b0EPNS0_10C_7e86b0_2EPNS0_10C_7e86b0_3E
// family 0x07e87e0 _ZN3per9at_7e87e08C_7e87e08f_7e87e0Ev
// family 0x07e8810 _ZN3per9at_7e88108f_7e8810EPNS0_10C_7e8810_0E
// family 0x07e8920 _ZN3per9at_7e89208C_7e89208f_7e8920Ev
// family 0x07e8ad0 _ZN3per9at_7e8ad08C_7e8ad08f_7e8ad0EPNS0_10C_7e8ad0_4E
// family 0x07ea1d0 _ZN3per9at_7ea1d08C_7ea1d08f_7ea1d0Ev
// family 0x07ea220 _ZN3per9at_7ea2208C_7ea2208f_7ea220Ev
// family 0x07eaf30 _ZN3per9at_7eaf308f_7eaf30Ev
// family 0x07ebc50 _ZN3per9at_7ebc508f_7ebc50Ev
// family 0x07ec340 _ZN3per9at_7ec3408C_7ec3408f_7ec340Ev
// family 0x07ec390 _ZN3per9at_7ec3908C_7ec3908f_7ec390Ev
// family 0x07ec830 _ZN3per9at_7ec8308f_7ec830Ev
// family 0x07ed4a0 _ZN3per9at_7ed4a08f_7ed4a0Ev
// family 0x07edb90 _ZN3per9at_7edb908C_7edb908f_7edb90Ev
// family 0x07edbe0 _ZN3per9at_7edbe08C_7edbe08f_7edbe0Ev
