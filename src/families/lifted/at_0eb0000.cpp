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
struct IMPORT ios_base { void init(void*); };
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_eb0020 {
struct C_eb0020_1;
struct C_eb0020_0;
struct C_eb0020_1 {
};
struct C_eb0020_0 {
    void* m0;
    C_eb0020_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void sub_0eb0250(void*, void*);
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c28798;
extern char data_1c287c8;
extern char data_1c28818;
void f_eb0020(C_eb0020_0* x0, void* x1) {
    x0->m58 = ((char*)&data_1c28818 + 40);
    x0->m0 = &data_1c28818;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(nullptr);
    cw.on = false;
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
    x0->m0 = &data_1c287c8;
    x0->m58 = ((char*)&data_1c287c8 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c28798);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0eb0250(&x0->m8, x1);
    c6.on = false;
    }
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x0->m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c28798);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(&x0->m8);
    c7.on = false;
    }
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
}
}

namespace at_eb0100 {
struct C_eb0100_1;
struct C_eb0100;
struct C_eb0100_1 {
};
struct C_eb0100 {
    void f_eb0100() noexcept;
    void* m0;
    C_eb0100_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern char data_1c28798;
extern char data_1c287c8;
void C_eb0100::f_eb0100() noexcept {
    m0 = &data_1c287c8;
    m58 = ((char*)&data_1c287c8 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c28798);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c28798);
}
}

namespace at_eb0250 {
struct C_eb0250;
struct C_eb0250_1;
struct C_eb0250 {
    void f_eb0250(C_eb0250_1* x1);
    void* m0;
    char _8[0x8];
    unsigned long m10;
    unsigned long m18;
    void* m20;
    unsigned long m28;
    unsigned long m30;
    void* m38;
    unsigned char m40;
    char _41[0x7];
    C_eb0250_1* m48;
};
struct C_eb0250_1 {
    char _0[0x1a];
    unsigned char m1a;
    char _1b[0x5];
    unsigned long m20;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
extern char data_1c28860;
void C_eb0250::f_eb0250(C_eb0250_1* x1) {
    unsigned long x21_1 = (unsigned long)((unsigned long)((char*)x1 + x1->m20));
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    m40 = 1;
    x1->m1a = 0;
    m20 = &x1->m1a;
    m28 = x21_1;
    m48 = x1;
    m30 = x21_1;
    m38 = &x1->m1a;
    m0 = &data_1c28860;
    m10 = x21_1;
    m18 = x21_1;
}
}

namespace at_eb05a0 {
struct C_eb05a0_5;
struct C_eb05a0_3;
struct C_eb05a0;
struct C_eb05a0_1;
struct C_eb05a0_2;
struct C_eb05a0_4;
struct C_eb05a0_5 {
    void sub_0eb0360(void*);
};
struct C_eb05a0_3 {
    void sub_0eaf610(unsigned);
};
struct C_eb05a0 {
    void sub_0eb06a0();
    void f_eb05a0();
    char _0[0x80];
    C_eb05a0_3 m80;
    char _81[0x39f];
    C_eb05a0_4* m420;
    char _428[0x170];
    C_eb05a0_5 m598;
    char _599[0x1f];
    void* m5b8;
};
struct C_eb05a0_1 {
    void sub_0f89c20(void*);
    char _0[0x8];
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_eb05a0_2 {
    void* m0;
    void* m8;
};
struct C_eb05a0_4 {
    void sub_10de6f0(void*);
};
void C_eb05a0::f_eb05a0() {
    Owner* x19_2;
    void* x8_1;
    void* x8_2;
    C_eb05a0_1 fr10;
    C_eb05a0_2 fr0;
    x8_1 = m5b8;
    fr0.m0 = &m598;
    fr0.m8 = x8_1;
    fr10.sub_0f89c20(&fr0);
    x8_2 = fr10.m10;
    if (x8_2) {
        fr0.m0 = x8_2;
        fr0.m8 = fr10.m18;
        {
        auto c01_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        m598.sub_0eb0360(&fr0);
        {
        auto c12_ = [&]() INLINE {
        };
        Guard<decltype(c12_)> c12{c12_, true};
        m420->sub_10de6f0(&m598);
        sub_0eb06a0();
        c12.on = false;
        }
        c01.on = false;
        }
    }
    m80.sub_0eaf610(2);
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_eb60c0 {
struct C_eb60c0_1;
struct C_eb60c0;
struct C_eb60c0_1 {
    void sub_0eb6180(unsigned);
};
struct C_eb60c0 {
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
    void sub_0eb6300(unsigned);
    void sub_0eb6660(unsigned);
    void sub_0eb6c00();
    void f_eb60c0();
    char _8[0xe8];
    C_eb60c0_1 mf0;
    char _f1[0xc];
    unsigned char mfd;
    char _fe[0x3f22];
    unsigned m4020;
};
void C_eb60c0::f_eb60c0() {
    sub_0eb6300(m4020);
    sub_0eb6660(m4020);
    sub_0eb6c00();
    if (mfd == 0) {
        v13();
        mf0.sub_0eb6180(1);
        return;
    }
}
}

namespace at_eb6140 {
struct C_eb6140_1;
struct C_eb6140;
struct C_eb6140_1 {
    void sub_0eb6180(unsigned);
};
struct C_eb6140 {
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
    void f_eb6140();
    char _8[0xe8];
    C_eb6140_1 mf0;
    char _f1[0xc];
    unsigned char mfd;
};
void C_eb6140::f_eb6140() {
    if (mfd != 0) {
        v14();
        mf0.sub_0eb6180(3);
        return;
    }
}
}

namespace at_eb7d60 {
struct C_eb7d60_1;
struct C_eb7d60;
struct C_eb7d60_1 {
    void sub_0eb6180(unsigned);
};
struct C_eb7d60 {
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
    virtual unsigned v19();
    void f_eb7d60();
    char _8[0xe8];
    C_eb7d60_1 mf0;
};
void C_eb7d60::f_eb7d60() {
    if (!(v19() >> 0 & 1)) {
        return;
    }
    mf0.sub_0eb6180(2);
}
}

namespace at_eb8920 {
struct C_eb8920_1;
struct C_eb8920;
struct C_eb8920_1 {
    void sub_0eb6180(unsigned);
};
struct C_eb8920 {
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
    virtual unsigned v20();
    void f_eb8920();
    char _8[0xe8];
    C_eb8920_1 mf0;
};
void C_eb8920::f_eb8920() {
    if (v20() >> 0 & 1) {
        mf0.sub_0eb6180(0);
        return;
    }
}
}

namespace at_eb8960 {
struct C_eb8960_4;
struct C_eb8960;
struct C_eb8960_1;
struct C_eb8960_2;
struct C_eb8960_3;
struct C_eb8960_4 {
    void sub_0f77a00();
};
struct C_eb8960 {
    void f_eb8960();
    char _0[0xe0];
    unsigned char me0;
    char _e1[0x38df];
    C_eb8960_4 m39c0;
};
struct C_eb8960_1 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_eb8960_2 {
    void sub_009d3b0();
};
struct C_eb8960_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e70cb;
extern char data_1b50000;
extern C_eb8960_2 data_1ca1d70;
extern C_eb8960_3 data_1cab240;
void C_eb8960::f_eb8960() {
    C_eb8960_1 fr0;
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
    fr0.m0 = &data_16e70cb;
    fr0.m8 = 22;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
    m39c0.sub_0f77a00();
    me0 = 0;
}
}

namespace at_eb8a30 {
struct C_eb8a30_2;
struct C_eb8a30_3;
struct C_eb8a30;
struct C_eb8a30_1;
struct C_eb8a30_2 {
    void sub_0f77a70();
};
struct C_eb8a30_3 {
    void sub_0eb6180(unsigned);
};
struct C_eb8a30 {
    void sub_0ebbb50();
    void f_eb8a30();
    char _0[0xf0];
    C_eb8a30_3 mf0;
    char _f1[0x38cf];
    C_eb8a30_2 m39c0;
    char _39c1[0x9f];
    C_eb8a30_1* m3a60;
    char _3a68[0x400];
    unsigned char m3e68;
    char _3e69[0x1bf];
    unsigned char m4028;
};
struct C_eb8a30_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_eb8a30::f_eb8a30() {
    C_eb8a30_1* x0_1 = m3a60;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_eb8a30_2* x0_3 = &m39c0;
        m4028 = m3e68 + 1;
        x0_3->sub_0f77a70();
        sub_0ebbb50();
        mf0.sub_0eb6180(5);
        return;
    }
}
}

namespace at_eb8f70 {
struct C_eb8f70_0;
struct C_eb8f70_3;
struct C_eb8f70_2;
struct C_eb8f70_1;
struct C_eb8f70_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_eb8f70_3 {
};
struct C_eb8f70_2 {
};
struct C_eb8f70_1 {
    char _0[0xf0];
    C_eb8f70_2 mf0;
    char _f1[0x38cf];
    C_eb8f70_3 m39c0;
    char _39c1[0x4a7];
    signed char m3e68;
};
void sub_0eb6180(void*, unsigned);
void sub_0f77ae0(void*);
void f_eb8f70(C_eb8f70_1* x0) {
    C_eb8f70_0* x0_1 = *(C_eb8f70_0**)((char*)((long)x0->m3e68 * 240 + (unsigned long)x0) + 15232);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0f77ae0(&x0->m39c0);
        sub_0eb6180(&x0->mf0, 7);
        return;
    }
}
}

namespace at_eb8ff0 {
struct C_eb8ff0_6;
struct C_eb8ff0;
struct C_eb8ff0_1;
struct C_eb8ff0_2;
struct C_eb8ff0_3;
struct C_eb8ff0_4;
struct C_eb8ff0_5;
struct C_eb8ff0_6 {
    void sub_0eb6180(unsigned);
};
struct C_eb8ff0 {
    void sub_0eb6660(unsigned);
    void f_eb8ff0();
    char _0[0xe0];
    unsigned char me0;
    char _e1[0xf];
    C_eb8ff0_6 mf0;
    char _f1[0x399f];
    C_eb8ff0_1* m3a90;
};
struct C_eb8ff0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_eb8ff0_2 {
    char _0[0x1342];
    unsigned char m1342;
};
struct C_eb8ff0_3 {
    void sub_0e855f0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_eb8ff0_2* m18;
    Owner* m20;
};
struct C_eb8ff0_4 {
    void sub_0ecc6e0();
};
struct C_eb8ff0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1c27eb8;
extern C_eb8ff0_4 data_1c971c0;
extern C_eb8ff0_5 data_1cab1d8;
void C_eb8ff0::f_eb8ff0() {
    C_eb8ff0_1* x0_1;
    Owner* x19_2;
    Owner* x19_3;
    C_eb8ff0_2* x8_6;
    C_eb8ff0_3 fr8;
    x0_1 = m3a90;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        me0 = 1;
        sub_0eb6660(4);
        mf0.sub_0eb6180(2);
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
        fr8.sub_0e855f0();
        x8_6 = fr8.m18;
        if (x8_6) {
            x19_2 = fr8.m20;
            if (x19_2) {
                x19_2->__add_shared();
                x8_6->m1342 = 1;
                x19_2->__release_shared();
Leb90a0:;
                x19_3 = fr8.m20;
                fr8.m0 = &data_1c27eb8;
                if (x19_3) {
                    x19_3->__release_shared();
                }
            } else {
                x8_6->m1342 = 1;
                fr8.m0 = &data_1c27eb8;
            }
        } else {
            goto Leb90a0;
        }
        if (fr8.m10 != 0) {
            fr8.m8->unlock();
        }
    }
}
}

namespace at_eba680 {
struct C_eba680_4;
struct C_eba680;
struct C_eba680_1;
struct C_eba680_2;
struct C_eba680_3;
struct C_eba680_5;
struct C_eba680_4 {
    void sub_0f34470(void*, void*);
    void sub_0f46150();
};
struct C_eba680 {
    void f_eba680();
    char _0[0x3478];
    C_eba680_4 m3478;
    char _3479[0xef];
    void* m3568;
    Owner* m3570;
    C_eba680_5* m3578;
    void* m3580;
    Owner* m3588;
    C_eba680_5* m3590;
};
struct C_eba680_1 {
    unsigned m0;
};
struct C_eba680_2 {
    void sub_0e68ef0(void*, void*, unsigned);
    void sub_0e7ff40(void*, void*, unsigned);
    void sub_0eba5d0(void*, void*);
    void* m0;
    Owner* m8;
    C_eba680_5* m10;
};
struct C_eba680_3 {
    void* m0;
    unsigned long m8;
};
struct C_eba680_5 {
    void sub_10de6f0(void*);
    char _0[0x58];
    unsigned char m58;
};
unsigned sub_0eb7b50();
extern char data_16c102d;
extern char data_16c2d72;
extern char data_16cd629;
extern char data_16e37e3;
void C_eba680::f_eba680() {
    unsigned fre4_; C_eba680_1& fre4 = *(C_eba680_1*)&fre4_;
    C_eba680_2 fr18;
    C_eba680_3 fr8;
    C_eba680_4* x20_1 = &m3478;
    fr18.m0 = &data_16e37e3;
    fr18.m8 = (Owner*)8;
    x20_1->sub_0f34470(this, &fr18);
    fr18.sub_0e7ff40(this, &data_16c2d72, 9);
    void* x8_5 = fr18.m0;
    Owner* x9_1 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m3568 = x8_5;
    Owner* x21_1 = m3570;
    m3570 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr18.m8;
    m3578 = fr18.m10;
    fr18.m10 = nullptr;
    if (x21_2) {
        x21_2->__release_shared();
    }
    fr18.sub_0e68ef0(this, &data_16c102d, 12);
    void* x8_9 = fr18.m0;
    Owner* x9_4 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    m3580 = x8_9;
    Owner* x21_3 = m3588;
    m3588 = x9_4;
    if (x21_3) {
        x21_3->__release_shared();
    }
    Owner* x21_4 = fr18.m8;
    m3590 = fr18.m10;
    fr18.m10 = nullptr;
    if (x21_4) {
        x21_4->__release_shared();
    }
    unsigned x0_4 = sub_0eb7b50();
    fre4.m0 = x0_4;
    if (x0_4 != 0) {
        fr8.m0 = &data_16cd629;
        fr18.m8 = nullptr;
        *(unsigned char*)((char*)&fr18 + 2) = 0;
        *(unsigned short*)&fr18 = 0;
        fr8.m8 = 6;
        fr18.sub_0eba5d0(&fr8, &fre4);
        m3590->sub_10de6f0(&fr18);
    } else {
        x20_1->sub_0f46150();
        C_eba680_5* x8_16 = m3578;
        x8_16->m58 = x8_16->m58 & 254;
    }
}
}

namespace at_eba9e0 {
struct C_eba9e0_1;
struct C_eba9e0;
struct C_eba9e0_2;
struct C_eba9e0_3;
struct C_eba9e0_4;
struct C_eba9e0_5;
struct C_eba9e0_6;
struct C_eba9e0_1 {
    float sub_0f34470(void*, void*);
};
struct C_eba9e0 {
    void f_eba9e0();
    char _0[0x3870];
    C_eba9e0_1 m3870;
    char _3871[0x9f];
    C_eba9e0_5* m3910;
};
struct C_eba9e0_2 {
    void* m0;
    unsigned long m8;
};
struct C_eba9e0_3 {
    unsigned sub_0dfa920(void*);
};
struct C_eba9e0_4 {
    C_eba9e0_6* m0;
};
struct C_eba9e0_5 {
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
    virtual void v26(float);
};
struct C_eba9e0_6 {
    char _0[0x9a];
    unsigned char m9a;
};
extern char data_16c4e45;
extern char data_16c4e58;
extern C_eba9e0_3 data_1cc1120;
extern C_eba9e0_4 data_1cc1368;
void C_eba9e0::f_eba9e0() {
    C_eba9e0_1* x0_1;
    unsigned long x8_6;
    C_eba9e0_2 fr0;
    x0_1 = &m3870;
    fr0.m0 = &data_16c4e58;
    fr0.m8 = 12;
    x0_1->sub_0f34470(this, &fr0);
    x8_6 = data_1cc1368.m0->m9a;
    if ((unsigned)x8_6 == 0) {
        goto Lebaa84;
    }
n1:;
    if ((unsigned)x8_6 == 13) {
        goto Lebaa5c;
    }
Lebaa34:;
    m3910->v26((float)(int)((unsigned)x8_6 - 1));
Lebaa48n:;
    return;
Lebaa5c:;
    fr0.m0 = &data_16c4e45;
    fr0.m8 = 18;
    if (!(data_1cc1120.sub_0dfa920(&fr0) >> 0 & 1)) {
        goto Lebaa98;
    }
Lebaa84:;
    m3910->v26(20.0f);
    goto Lebaa48n;
Lebaa98:;
    x8_6 = data_1cc1368.m0->m9a;
    goto Lebaa34;
}
}

namespace at_ebaab0 {
struct C_ebaab0_2;
struct C_ebaab0;
struct C_ebaab0_1;
struct C_ebaab0_3;
struct C_ebaab0_4;
struct C_ebaab0_5;
struct C_ebaab0_6;
struct C_ebaab0_2 {
    void sub_0f34470(void*, void*);
    void sub_0f46150();
    void sub_0f461b0(unsigned);
};
struct C_ebaab0 {
    void f_ebaab0();
    char _0[0x3780];
    C_ebaab0_2 m3780;
};
struct C_ebaab0_1 {
    void* m0;
    unsigned long m8;
};
struct C_ebaab0_3 {
    C_ebaab0_5* m0;
};
struct C_ebaab0_4 {
    C_ebaab0_6* m0;
};
struct C_ebaab0_5 {
    char _0[0xae];
    unsigned char mae;
};
struct C_ebaab0_6 {
    char _0[0x763];
    unsigned char m763;
};
extern char data_16bf8a3;
extern C_ebaab0_3 data_1cc1368;
extern C_ebaab0_4 data_1cc1370;
void C_ebaab0::f_ebaab0() {
    C_ebaab0_1 fr0;
    C_ebaab0_2* x19_1 = &m3780;
    fr0.m0 = &data_16bf8a3;
    fr0.m8 = 11;
    x19_1->sub_0f34470(this, &fr0);
    if ((unsigned long)data_1cc1368.m0->mae >> 0 & 1) {
        x19_1->sub_0f461b0(data_1cc1370.m0->m763);
    } else {
        x19_1->sub_0f46150();
    }
}
}

namespace at_ebab30 {
struct C_ebab30_2;
struct C_ebab30;
struct C_ebab30_1;
struct C_ebab30_3;
struct C_ebab30_2 {
    void sub_0f34470(void*, void*);
};
struct C_ebab30 {
    void f_ebab30();
    char _0[0x3918];
    C_ebab30_2 m3918;
    char _3919[0x9f];
    C_ebab30_3* m39b8;
};
struct C_ebab30_1 {
    void* m0;
    unsigned long m8;
};
struct C_ebab30_3 {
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
    virtual void v26(float);
};
unsigned sub_0eb7890();
extern char data_16c2d64;
void C_ebab30::f_ebab30() {
    C_ebab30_1 fr0;
    C_ebab30_2* x0_1 = &m3918;
    fr0.m0 = &data_16c2d64;
    fr0.m8 = 13;
    x0_1->sub_0f34470(this, &fr0);
    unsigned x8_5 = sub_0eb7890() & 255;
    C_ebab30_3* x0_3 = m39b8;
    if (x8_5 <= 9) {
        x0_3->v26((float)x8_5);
    } else {
        x0_3->v26(20.0f);
    }
}
}

namespace at_ebc7a0 {
struct C_ebc7a0_6;
struct C_ebc7a0_1;
struct C_ebc7a0_2;
struct C_ebc7a0_3;
struct C_ebc7a0_5;
struct C_ebc7a0;
struct C_ebc7a0_4;
struct C_ebc7a0_6 {
    void sub_0e5e140();
};
struct C_ebc7a0_1 {
    void sub_0e5deb0();
    char _0[0x168];
};
struct C_ebc7a0_2 {
    void sub_0f3c770();
};
struct C_ebc7a0_3 {
    Owner* m0;
    char _8[0x10];
};
struct C_ebc7a0_5 {
};
struct C_ebc7a0 {
    void sub_0e59540();
    void f_ebc7a0();
    void* m0;
    char _8[0x78];
    void* m80;
    char _88[0x8];
    C_ebc7a0_5 m90;
    char _91[0x1f];
    C_ebc7a0_4* mb0;
    char _b8[0x290];
    C_ebc7a0_3 m348;
    char _360[0x90];
    C_ebc7a0_2 m3f0;
    char _3f1[0x101ff];
    C_ebc7a0_1 m105f0;
    char _10758[0x178];
    C_ebc7a0_6 m108d0;
};
struct C_ebc7a0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c289d8;
void C_ebc7a0::f_ebc7a0() {
    m0 = &data_1c289d8;
    m108d0.sub_0e5e140();
    C_ebc7a0_1* ar0 = &m105f0;
    C_ebc7a0_1* el0 = ar0 + 2;
    do {
        el0 = el0 - 1;
        el0->sub_0e5deb0();
    } while (el0 != ar0);
    C_ebc7a0_2* ar1 = &m3f0;
    C_ebc7a0_2* el1 = &(*(C_ebc7a0_2*)((char*)ar1 + 66048));
    do {
        el1 = (C_ebc7a0_2*)((char*)el1 - 16512);
        el1->sub_0f3c770();
    } while (el1 != ar1);
    C_ebc7a0_3* ar2 = &m348;
    C_ebc7a0_3* el2 = ar2 + 7;
    do {
        el2 = el2 - 1;
        Owner* x20_3 = el2->m0;
        if (x20_3) {
            x20_3->__release_shared();
        }
    } while (el2 != ar2);
    C_ebc7a0_4* x0_8p = mb0;
    m80 = &data_1b52ef0;
    if ((void*)&m90 != (void*)x0_8p) {
        if (x0_8p) {
            x0_8p->v5();
        }
    } else {
        x0_8p->v4();
    }
    sub_0e59540();
}
}

namespace at_ebde70 {
struct C_ebde70_1;
struct C_ebde70_2;
struct C_ebde70;
struct C_ebde70_1 {
    void sub_0ebe100();
};
struct C_ebde70_2 {
    void sub_0f569c0();
};
struct C_ebde70 {
    void f_ebde70();
    char _0[0x80];
    C_ebde70_1 m80;
    char _81[0x1084f];
    C_ebde70_2 m108d0;
};
void C_ebde70::f_ebde70() {
    m80.sub_0ebe100();
    m108d0.sub_0f569c0();
}
}

namespace at_ebdf20 {
struct C_ebdf20;
struct C_ebdf20_1;
struct C_ebdf20_2;
struct C_ebdf20 {
    void f_ebdf20();
    char _0[0x350];
    C_ebdf20_1* m350;
    char _358[0x10];
    C_ebdf20_2* m368;
};
struct C_ebdf20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_ebdf20_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_ebdf20::f_ebdf20() {
    m368->v4(0);
    m350->v4(1);
    m350->v24(1.0f);
}
}

namespace at_ebe1d0 {
struct C_ebe1d0_2;
struct C_ebe1d0;
struct C_ebe1d0_1;
struct C_ebe1d0_2 {
    void sub_0ebdee0(unsigned);
};
struct C_ebe1d0 {
    void f_ebe1d0();
    char _0[0x80];
    C_ebe1d0_2 m80;
    char _81[0x2cf];
    C_ebe1d0_1* m350;
};
struct C_ebe1d0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_ebe1d0::f_ebe1d0() {
    C_ebe1d0_1* x0_1 = m350;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0ebdee0(2);
        return;
    }
}
}

namespace at_ebe230 {
struct C_ebe230_0 {
    char _0[0x108c0];
    unsigned char m108c0;
};
void sub_0f3df60(unsigned long);
void f_ebe230(C_ebe230_0* x0) {
    sub_0f3df60((unsigned long)x0->m108c0 * 16512 + (unsigned long)x0 + 1008);
}
}

namespace at_ebe6a0 {
struct C_ebe6a0_2;
struct C_ebe6a0;
struct C_ebe6a0_1;
struct C_ebe6a0_2 {
    void sub_0ebdee0(unsigned);
};
struct C_ebe6a0 {
    void f_ebe6a0();
    char _0[0x80];
    C_ebe6a0_2 m80;
    char _81[0x317];
    C_ebe6a0_1* m398;
};
struct C_ebe6a0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_ebe6a0::f_ebe6a0() {
    C_ebe6a0_1* x0_1 = m398;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0ebdee0(5);
        return;
    }
}
}

namespace at_ebe710 {
struct C_ebe710;
struct C_ebe710_1;
struct C_ebe710_2;
struct C_ebe710_3;
struct C_ebe710 {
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
    virtual unsigned v12();
    void f_ebe710();
    char _8[0x360];
    C_ebe710_1* m368;
};
struct C_ebe710_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_ebe710_2 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_ebe710_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_ebe710_2 data_1c971c0;
extern C_ebe710_3 data_1cab1d8;
void C_ebe710::f_ebe710() {
    C_ebe710_1* x0_1;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m368;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
            cw.on = true;
            data_1c971c0.sub_0ecc6e0();
            cw.on = false;
            sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
            __cxa_guard_release(&data_1cab1d8);
        }
        data_1c971c0.sub_0eda1b0(v12());
        return;
    }
}
}

namespace at_ebec90 {
struct C_ebec90_0;
struct C_ebec90_1;
struct C_ebec90_2;
struct C_ebec90_3;
struct C_ebec90_4;
struct C_ebec90_0 {
    char _0[0x107f8];
    C_ebec90_1* m107f8;
    char _10800[0x10];
    C_ebec90_2* m10810;
    char _10818[0x10];
    C_ebec90_3* m10828;
    char _10830[0x10];
    C_ebec90_4* m10840;
    char _10848[0x7a];
    unsigned char m108c2;
    unsigned char m108c3;
};
struct C_ebec90_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ebec90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_ebec90_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_ebec90_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void sub_0f35ce0(unsigned long);
void f_ebec90(C_ebec90_0* x0) {
    unsigned long x8_3 = x0->m108c2;
    if ((unsigned)x8_3 == 1) {
        x0->m108c3 = 1;
        x0->m108c2 = 0;
        x0->m10828->v4(0);
        x0->m10840->v4(0);
        x0->m107f8->v4(0);
        x0->m10810->v4(1);
        x0->m10810->v29();
        x8_3 = x0->m108c2;
    }
    sub_0f35ce0((unsigned long)x0 + (unsigned long)(unsigned)x8_3 * 360 + 67056);
}
}

namespace at_ebed80 {
struct C_ebed80_0;
struct C_ebed80_2;
struct C_ebed80_1;
struct C_ebed80_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_ebed80_2 {
};
struct C_ebed80_1 {
    char _0[0x80];
    C_ebed80_2 m80;
    char _81[0x10841];
    unsigned char m108c2;
};
void sub_0ebdee0(void*, unsigned);
void f_ebed80(C_ebed80_1* x0) {
    C_ebed80_0* x0_1 = *(C_ebed80_0**)((char*)((char*)x0 + (unsigned long)x0->m108c2 * 360) + 67288);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0ebdee0(&x0->m80, 7);
        return;
    }
}
}

namespace at_ebee00 {
struct C_ebee00_2;
struct C_ebee00_8;
struct C_ebee00_9;
struct C_ebee00_10;
struct C_ebee00_11;
struct C_ebee00;
struct C_ebee00_1;
struct C_ebee00_3;
struct C_ebee00_4;
struct C_ebee00_5;
struct C_ebee00_6;
struct C_ebee00_7;
struct C_ebee00_12;
struct C_ebee00_13;
struct C_ebee00_14;
struct C_ebee00_15;
struct C_ebee00_2 {
    void sub_0f8c980(void*);
};
struct C_ebee00_8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_ebee00_12* v9();
};
struct C_ebee00_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_ebee00_13* v9();
};
struct C_ebee00_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_ebee00_14* v9();
};
struct C_ebee00_11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_ebee00_15* v9();
};
struct C_ebee00 {
    void f_ebee00();
    char _0[0x398];
    C_ebee00_1* m398;
    char _3a0[0x30];
    C_ebee00_2 m3d0;
    char _3d1[0x1f];
    C_ebee00_8 m3f0;
    char _3f8[0x4078];
    C_ebee00_9 m4470;
    char _4478[0x4078];
    C_ebee00_10 m84f0;
    char _84f8[0x4078];
    C_ebee00_11 mc570;
    char _c578[0x4348];
    unsigned char m108c0;
};
struct C_ebee00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_ebee00_3 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ebee00_4 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ebee00_5 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ebee00_6 {
    char _0[0x58];
    unsigned char m58;
};
struct C_ebee00_7 {
    void* m0;
    unsigned long m8;
};
struct C_ebee00_12 {
    char _0[0x18];
    C_ebee00_3* m18;
};
struct C_ebee00_13 {
    char _0[0x18];
    C_ebee00_4* m18;
};
struct C_ebee00_14 {
    char _0[0x18];
    C_ebee00_5* m18;
};
struct C_ebee00_15 {
    char _0[0x18];
    C_ebee00_6* m18;
};
extern char data_16bbe88;
void C_ebee00::f_ebee00() {
    C_ebee00_1* x0_1;
    C_ebee00_1* x0_2;
    C_ebee00_2* x0_3;
    C_ebee00_3* x8_13;
    C_ebee00_4* x8_18;
    C_ebee00_5* x8_23;
    C_ebee00_6* x8_28;
    C_ebee00_7 fr0;
    x0_1 = m398;
    x0_1->v4(1);
    x0_2 = m398;
    x0_2->v24(-1.0f);
    x0_3 = &m3d0;
    fr0.m0 = &data_16bbe88;
    fr0.m8 = 18;
    x0_3->sub_0f8c980(&fr0);
    if (m108c0 == 0) {
        goto Lebee9c;
    }
n1:;
    x8_13 = itself(m3f0).v9()->m18;
    x8_13->m58 = x8_13->m58 | 1;
    if (m108c0 == 1) {
        goto Lebeecc;
    }
Lebee9c:;
    x8_18 = itself(m4470).v9()->m18;
    x8_18->m58 = x8_18->m58 | 1;
    if (m108c0 == 2) {
        goto Lebeefc;
    }
Lebeecc:;
    x8_23 = itself(m84f0).v9()->m18;
    x8_23->m58 = x8_23->m58 | 1;
    if (m108c0 == 3) {
        goto Lebef20;
    }
Lebeefc:;
    x8_28 = itself(mc570).v9()->m18;
    x8_28->m58 = x8_28->m58 | 1;
Lebef20:;
}
}

namespace at_ebef30 {
struct C_ebef30_1;
struct C_ebef30;
struct C_ebef30_2;
struct C_ebef30_1 {
    void sub_0ebdee0(unsigned);
};
struct C_ebef30 {
    void f_ebef30();
    char _0[0x80];
    C_ebef30_1 m80;
    char _81[0x317];
    C_ebef30_2* m398;
};
struct C_ebef30_2 {
    char _0[0x20];
    float m20;
};
void C_ebef30::f_ebef30() {
    if (m398->m20 == 0.0f) {
        m80.sub_0ebdee0(2);
        return;
    }
}
}

namespace at_ebef50 {
struct C_ebef50_0 {
    char _0[0x108c2];
    unsigned char m108c2;
};
void sub_0f35ce0(unsigned long);
void f_ebef50(C_ebef50_0* x0) {
    sub_0f35ce0((unsigned long)x0->m108c2 * 360 + (unsigned long)x0 + 67056);
}
}

namespace at_ebef80 {
struct C_ebef80_0;
struct C_ebef80_2;
struct C_ebef80_1;
struct C_ebef80_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_ebef80_2 {
};
struct C_ebef80_1 {
    char _0[0x80];
    C_ebef80_2 m80;
    char _81[0x10841];
    unsigned char m108c2;
};
void sub_0ebdee0(void*, unsigned);
void f_ebef80(C_ebef80_1* x0) {
    C_ebef80_0* x0_1 = *(C_ebef80_0**)((char*)((char*)x0 + (unsigned long)x0->m108c2 * 360) + 67288);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0ebdee0(&x0->m80, 9);
        return;
    }
}
}

namespace at_ebf590 {
struct C_ebf590_2;
struct C_ebf590;
struct C_ebf590_1;
struct C_ebf590_2 {
    void sub_0ebdee0(unsigned);
};
struct C_ebf590 {
    void f_ebf590();
    char _0[0x80];
    C_ebf590_2 m80;
    char _81[0x10843];
    unsigned char m108c4;
    char _108c5[0x3];
    float m108c8;
};
struct C_ebf590_1 {
    float m0;
};
void sub_0f894a0();
extern C_ebf590_1 data_1cc6e88;
void C_ebf590::f_ebf590() {
    if (m108c4 != 0 && m108c8 <= 0.0f) {
        sub_0f894a0();
        m80.sub_0ebdee0(10);
    }
    float s0_2 = data_1cc6e88.m0;
    float s0_3 = m108c8 - s0_2;
    m108c8 = (s0_3 < 0.0f ? 0.0f : s0_3);
}
}

namespace at_ebfcf0 {
struct C_ebfcf0;
struct C_ebfcf0_1;
struct C_ebfcf0_2;
struct C_ebfcf0_3;
struct C_ebfcf0 {
    void f_ebfcf0();
    char _0[0x8];
    C_ebfcf0_1* m8;
    char _10[0x8];
    C_ebfcf0_2* m18;
};
struct C_ebfcf0_1 {
    C_ebfcf0_3* m0;
};
struct C_ebfcf0_2 {
    char _0[0x108c4];
    unsigned char m108c4;
};
struct C_ebfcf0_3 {
    char _0[0x20];
    void* m20;
};
void C_ebfcf0::f_ebfcf0() {
    C_ebfcf0_1* x8_1 = m8;
    void* x9_2 = x8_1->m0->m20;
    C_ebfcf0_2* x19_1 = m18;
    x19_1->m108c4 = ((unsigned (*)(unsigned long))x9_2)((unsigned long)x8_1);
}
}

}
// family 0x0eb0020 _ZN3per9at_eb00208f_eb0020EPNS0_10C_eb0020_0EPv
// family 0x0eb0100 _ZN3per9at_eb01008C_eb01008f_eb0100Ev
// family 0x0eb0250 _ZN3per9at_eb02508C_eb02508f_eb0250EPNS0_10C_eb0250_1E
// family 0x0eb05a0 _ZN3per9at_eb05a08C_eb05a08f_eb05a0Ev
// family 0x0eb60c0 _ZN3per9at_eb60c08C_eb60c08f_eb60c0Ev
// family 0x0eb6140 _ZN3per9at_eb61408C_eb61408f_eb6140Ev
// family 0x0eb7d60 _ZN3per9at_eb7d608C_eb7d608f_eb7d60Ev
// family 0x0eb8920 _ZN3per9at_eb89208C_eb89208f_eb8920Ev
// family 0x0eb8960 _ZN3per9at_eb89608C_eb89608f_eb8960Ev
// family 0x0eb8a30 _ZN3per9at_eb8a308C_eb8a308f_eb8a30Ev
// family 0x0eb8f70 _ZN3per9at_eb8f708f_eb8f70EPNS0_10C_eb8f70_1E
// family 0x0eb8ff0 _ZN3per9at_eb8ff08C_eb8ff08f_eb8ff0Ev
// family 0x0eba680 _ZN3per9at_eba6808C_eba6808f_eba680Ev
// family 0x0eba9e0 _ZN3per9at_eba9e08C_eba9e08f_eba9e0Ev
// family 0x0ebaab0 _ZN3per9at_ebaab08C_ebaab08f_ebaab0Ev
// family 0x0ebab30 _ZN3per9at_ebab308C_ebab308f_ebab30Ev
// family 0x0ebc7a0 _ZN3per9at_ebc7a08C_ebc7a08f_ebc7a0Ev
// family 0x0ebde70 _ZN3per9at_ebde708C_ebde708f_ebde70Ev
// family 0x0ebdf20 _ZN3per9at_ebdf208C_ebdf208f_ebdf20Ev
// family 0x0ebe1d0 _ZN3per9at_ebe1d08C_ebe1d08f_ebe1d0Ev
// family 0x0ebe230 _ZN3per9at_ebe2308f_ebe230EPNS0_10C_ebe230_0E
// family 0x0ebe6a0 _ZN3per9at_ebe6a08C_ebe6a08f_ebe6a0Ev
// family 0x0ebe710 _ZN3per9at_ebe7108C_ebe7108f_ebe710Ev
// family 0x0ebec90 _ZN3per9at_ebec908f_ebec90EPNS0_10C_ebec90_0E
// family 0x0ebed80 _ZN3per9at_ebed808f_ebed80EPNS0_10C_ebed80_1E
// family 0x0ebee00 _ZN3per9at_ebee008C_ebee008f_ebee00Ev
// family 0x0ebef30 _ZN3per9at_ebef308C_ebef308f_ebef30Ev
// family 0x0ebef50 _ZN3per9at_ebef508f_ebef50EPNS0_10C_ebef50_0E
// family 0x0ebef80 _ZN3per9at_ebef808f_ebef80EPNS0_10C_ebef80_1E
// family 0x0ebf590 _ZN3per9at_ebf5908C_ebf5908f_ebf590Ev
// family 0x0ebfcf0 _ZN3per9at_ebfcf08C_ebfcf08f_ebfcf0Ev
