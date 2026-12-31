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
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_87adb0 {
struct C_87adb0;
struct C_87adb0_1;
struct C_87adb0 {
    void f_87adb0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_87adb0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_87adb0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1bc47c8;
void C_87adb0::f_87adb0() {
    m0 = &data_1bc47c8;
    m18 = &data_1b5b5d0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_87bc80 {
struct C_87bc80;
struct C_87bc80_1;
struct C_87bc80 {
    void f_87bc80();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_87bc80_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_87bc80_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc4a70;
void C_87bc80::f_87bc80() {
    m0 = &data_1bc4a70;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_87bd30 {
struct C_87bd30;
struct C_87bd30_1;
struct C_87bd30 {
    void f_87bd30();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_87bd30_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_87bd30_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc4a70;
void C_87bd30::f_87bd30() {
    m0 = &data_1bc4a70;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    Owner* x20_1 = m20;
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x0_3 = m10;
    if (x0_3) {
        x0_3->__release_weak();
    }
    ::operator delete(this);
}
}

namespace at_87dc60 {
struct C_87dc60_0 {
    C_87dc60_0() {}
    C_87dc60_0(const C_87dc60_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16c62f4;
C_87dc60_0 f_87dc60() {
    C_87dc60_0 result;
    result.m0 = &data_16c62f4;
    result.m8 = 5;
    return result;
}
}

namespace at_87e570 {
struct C_87e570;
struct C_87e570_1;
struct C_87e570 {
    unsigned f_87e570();
    char _0[0x82];
    unsigned char m82;
};
struct C_87e570_1 {
    unsigned char m0;
};
unsigned sub_0e07380(unsigned);
extern C_87e570_1 data_1cc1896;
unsigned C_87e570::f_87e570() {
    unsigned x0_3;
    if (data_1cc1896.m0 != 0) {
        m82 = 1;
        if (sub_0e07380(0) >> 0 & 1 || sub_0e07380(1) >> 0 & 1 || sub_0e07380(2) >> 0 & 1) {
            m82 = 0;
        }
        x0_3 = 1;
    } else {
        x0_3 = 0;
    }
    return x0_3;
}
}

namespace at_87e5e0 {
struct C_87e5e0_0;
struct C_87e5e0_1;
struct C_87e5e0_2;
struct C_87e5e0_3;
struct C_87e5e0_0 {
    void sub_0914070();
    void* m0;
    unsigned long m8;
};
struct C_87e5e0_1 {
    void sub_0913510();
};
struct C_87e5e0_2 {
    unsigned char m0;
};
struct C_87e5e0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0913890();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16b67f0;
extern char data_1b50000;
extern C_87e5e0_1 data_1cb26d8;
extern C_87e5e0_2 data_1cb2770;
extern C_87e5e0_3 data_1cb2778;
unsigned f_87e5e0() {
    unsigned x0_2;
    C_87e5e0_0 fr0;
    if (!(__atomic_load_n(&data_1cb2778.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2778) != 0) {
        {
        auto c11_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2778);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        data_1cb26d8.sub_0913510();
        c11.on = false;
        }
        sub_00001c0((void*)sub_0913890, &data_1cb26d8, &data_1b50000);
        __cxa_guard_release(&data_1cb2778);
    }
    if (data_1cb2770.m0 != 2) {
        if (!(__atomic_load_n(&data_1cb2778.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2778) != 0) {
            {
            auto c12_ = [&]() INLINE {
                __cxa_guard_abort(&data_1cb2778);
            };
            Guard<decltype(c12_)> c12{c12_, true};
            data_1cb26d8.sub_0913510();
            c12.on = false;
            }
            sub_00001c0((void*)sub_0913890, &data_1cb26d8, &data_1b50000);
            __cxa_guard_release(&data_1cb2778);
        }
        fr0.m0 = &data_16b67f0;
        fr0.m8 = 37;
        fr0.sub_0914070();
        x0_2 = 1;
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_87f330 {
struct C_87f330;
struct C_87f330_1;
struct C_87f330_2;
struct C_87f330_3;
struct C_87f330_4;
struct C_87f330_5;
struct C_87f330_6;
struct C_87f330 {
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
    void f_87f330();
};
struct C_87f330_1 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_87f330_2 {
    unsigned char m0;
};
struct C_87f330_3 {
    void sub_0913510();
};
struct C_87f330_4 {
    unsigned char m0;
};
struct C_87f330_5 {
    unsigned char m0;
};
struct C_87f330_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0913890();
void sub_0ec04b0();
extern char data_1b50000;
extern C_87f330_1 data_1c971c0;
extern C_87f330_2 data_1cab1d8;
extern C_87f330_3 data_1cb26d8;
extern C_87f330_4 data_1cb2770;
extern C_87f330_5 data_1cb2772;
extern C_87f330_6 data_1cb2778;
void C_87f330::f_87f330() {
    if (!((unsigned long)__atomic_load_n(&data_1cb2778.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2778) != 0) {
        {
        auto c15_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2778);
        };
        Guard<decltype(c15_)> c15{c15_, true};
        data_1cb26d8.sub_0913510();
        c15.on = false;
        }
        sub_00001c0((void*)sub_0913890, &data_1cb26d8, &data_1b50000);
        __cxa_guard_release(&data_1cb2778);
    }
    if (data_1cb2770.m0 != 3) {
        data_1cb2772.m0 = 0;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c16_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c16_)> c16{c16_, true};
        data_1c971c0.sub_0ecc6e0();
        c16.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(29);
    v10();
}
}

namespace at_87f470 {
struct C_87f470 {
    void f_87f470(unsigned p1);
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
    unsigned short m20;
    char _22[0x6];
    void* m28;
    unsigned short m30;
    char _32[0x6];
    void* m38;
    unsigned short m40;
    char _42[0x6];
    void* m48;
    unsigned short m50;
    char _52[0x6];
    void* m58;
    unsigned short m60;
    char _62[0x6];
    void* m68;
    unsigned short m70;
    char _72[0x6];
    void* m78;
    unsigned short m80;
    char _82[0x6];
    void* m88;
    unsigned short m90;
    char _92[0x6];
    void* m98;
    unsigned short ma0;
    char _a2[0x6];
    void* ma8;
    unsigned short mb0;
    char _b2[0x6];
    void* mb8;
    unsigned short mc0;
    char _c2[0x6];
    void* mc8;
    unsigned short md0;
    char _d2[0x6];
    void* md8;
    unsigned short me0;
    char _e2[0x6];
    void* me8;
    unsigned short mf0;
    char _f2[0x6];
    void* mf8;
    unsigned short m100;
    char _102[0x6];
    void* m108;
    unsigned short m110;
    char _112[0x6];
    void* m118;
    unsigned short m120;
    char _122[0x6];
    void* m128;
    unsigned short m130;
    char _132[0x6];
    void* m138;
    unsigned short m140;
    char _142[0x6];
    void* m148;
    unsigned short m150;
    char _152[0x6];
    void* m158;
    unsigned short m160;
    char _162[0x6];
    void* m168;
    unsigned short m170;
    char _172[0x6];
    void* m178;
    unsigned short m180;
    char _182[0x6];
    void* m188;
    unsigned short m190;
    char _192[0x6];
    void* m198;
    unsigned short m1a0;
    char _1a2[0x6];
    void* m1a8;
    unsigned short m1b0;
    char _1b2[0x6];
    void* m1b8;
    unsigned short m1c0;
    char _1c2[0x6];
    void* m1c8;
    unsigned short m1d0;
    char _1d2[0x6];
    void* m1d8;
    unsigned short m1e0;
    char _1e2[0x6];
    void* m1e8;
    unsigned short m1f0;
    char _1f2[0x6];
    void* m1f8;
    unsigned short m200;
    char _202[0x6];
    void* m208;
    unsigned short m210;
    char _212[0x6];
    unsigned long m218;
    void* m220;
    void* m228;
    unsigned m230;
    unsigned char m234;
};
extern char data_1bc4b38;
void C_87f470::f_87f470(unsigned p1) {
    m8 = 0;
    m10 = nullptr;
    m18 = nullptr;
    m218 = 0x64000001f4ul;
    m20 = 0;
    m0 = &data_1bc4b38;
    m28 = nullptr;
    m30 = 0;
    m38 = nullptr;
    m40 = 0;
    m48 = nullptr;
    m50 = 0;
    m58 = nullptr;
    m60 = 0;
    m68 = nullptr;
    m70 = 0;
    m78 = nullptr;
    m80 = 0;
    m88 = nullptr;
    m90 = 0;
    m98 = nullptr;
    ma0 = 0;
    ma8 = nullptr;
    mb0 = 0;
    mb8 = nullptr;
    mc0 = 0;
    mc8 = nullptr;
    md0 = 0;
    md8 = nullptr;
    me0 = 0;
    me8 = nullptr;
    mf0 = 0;
    mf8 = nullptr;
    m100 = 0;
    m108 = nullptr;
    m110 = 0;
    m118 = nullptr;
    m120 = 0;
    m128 = nullptr;
    m130 = 0;
    m138 = nullptr;
    m140 = 0;
    m148 = nullptr;
    m150 = 0;
    m158 = nullptr;
    m160 = 0;
    m168 = nullptr;
    m170 = 0;
    m178 = nullptr;
    m180 = 0;
    m188 = nullptr;
    m190 = 0;
    m198 = nullptr;
    m1a0 = 0;
    m1a8 = nullptr;
    m1b0 = 0;
    m1b8 = nullptr;
    m1c0 = 0;
    m1c8 = nullptr;
    m1d0 = 0;
    m1d8 = nullptr;
    m1e0 = 0;
    m1e8 = nullptr;
    m1f0 = 0;
    m1f8 = nullptr;
    m200 = 0;
    m208 = nullptr;
    m210 = 0;
    m220 = nullptr;
    m228 = nullptr;
    m230 = p1;
    m234 = 0;
}
}

namespace at_87f5a0 {
struct C_87f5a0 {
    void f_87f5a0();
    void* m0;
};
extern char data_1bc4b38;
void C_87f5a0::f_87f5a0() {
    m0 = &data_1bc4b38;
}
}

namespace at_87fca0 {
struct C_87fca0_4;
struct C_87fca0;
struct C_87fca0_1;
struct C_87fca0_2;
struct C_87fca0_3;
struct C_87fca0_4 {
    void sub_0881cd0() noexcept;
};
struct C_87fca0 {
    void sub_087fa20() noexcept;
    void sub_087fff0();
    void f_87fca0() noexcept;
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    void* m20;
    Owner* m28;
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    Owner* m58;
    void* m60;
    Owner* m68;
    void* m70;
    Owner* m78;
    void* m80;
    Owner* m88;
    char _90[0x290];
    C_87fca0_4 m320;
    char _321[0x237];
    C_87fca0_1* m558;
};
struct C_87fca0_1 {
    void sub_08800a0() noexcept;
};
struct C_87fca0_2 {
    void sub_0882780();
    void sub_0882c40() noexcept;
};
struct C_87fca0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*) noexcept;
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_87fca0_2 data_1cb1a60;
extern C_87fca0_3 data_1cb2410;
void C_87fca0::f_87fca0() noexcept {
    Owner* x20_1;
    C_87fca0_1* x20_10;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    auto cw_ = [&]() INLINE {
        m558->sub_08800a0();
        m320.sub_0881cd0();
        sub_087fa20();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_087fff0();
    cw.on = false;
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        {
        auto c8_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2410);
            m558->sub_08800a0();
            m320.sub_0881cd0();
            sub_087fa20();
        };
        Guard<decltype(c8_)> c8{c8_, true};
        data_1cb1a60.sub_0882780();
        c8.on = false;
        }
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    data_1cb1a60.sub_0882c40();
    x20_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x20_2 = m18;
    m10 = nullptr;
    m18 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x20_3 = m28;
    m20 = nullptr;
    m28 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    x20_5 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = m58;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    x20_7 = m68;
    m60 = nullptr;
    m68 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    x20_9 = m88;
    m80 = nullptr;
    m88 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = m558;
    if (x20_10) {
        ((Owner*)x20_10)->__release_shared();
    }
    m320.sub_0881cd0();
    sub_087fa20();
}
}

namespace at_87fff0 {
struct C_87fff0;
struct C_87fff0_1;
struct C_87fff0_2;
struct C_87fff0_3;
struct C_87fff0_4;
struct C_87fff0 {
    void f_87fff0();
    char _0[0x550];
    C_87fff0_1* m550;
    Owner* m558;
    unsigned m560;
    unsigned m564;
    unsigned m568;
};
struct C_87fff0_1 {
    char _0[0x18];
    C_87fff0_2* m18;
    char _20[0x50];
    C_87fff0_3* m70;
    char _78[0x50];
    C_87fff0_4* mc8;
};
struct C_87fff0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_87fff0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_87fff0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
void C_87fff0::f_87fff0() {
    C_87fff0_1* x8_1 = m550;
    if (x8_1) {
        unsigned x1_1 = m560;
        C_87fff0_2* x0_1 = x8_1->m18;
        x0_1->v5(x1_1);
        C_87fff0_3* x0_2 = m550->m70;
        unsigned x1_2 = m564;
        x0_2->v5(x1_2);
        C_87fff0_4* x0_3 = m550->mc8;
        unsigned x1_3 = m568;
        x0_3->v5(x1_3);
        m550 = nullptr;
        Owner* x20_1 = m558;
        m558 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
    }
}
}

}
// family 0x087adb0 _ZN3per9at_87adb08C_87adb08f_87adb0Ev
// family 0x087bc80 _ZN3per9at_87bc808C_87bc808f_87bc80Ev
// family 0x087bd30 _ZN3per9at_87bd308C_87bd308f_87bd30Ev
// family 0x087dc60 _ZN3per9at_87dc608f_87dc60Ev
// family 0x087e570 _ZN3per9at_87e5708C_87e5708f_87e570Ev
// family 0x087e5e0 _ZN3per9at_87e5e08f_87e5e0Ev
// family 0x087f330 _ZN3per9at_87f3308C_87f3308f_87f330Ev
// family 0x087f470 _ZN3per9at_87f4708C_87f4708f_87f470Ej
// family 0x087f5a0 _ZN3per9at_87f5a08C_87f5a08f_87f5a0Ev
// family 0x087fca0 _ZN3per9at_87fca08C_87fca08f_87fca0Ev
// family 0x087fff0 _ZN3per9at_87fff08C_87fff08f_87fff0Ev
