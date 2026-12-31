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
}}

namespace per {
namespace at_71b00 {
struct C_71b00;
struct C_71b00_1;
struct C_71b00 {
    void sub_0070dc0(void*);
    void f_71b00(void* x1);
};
struct C_71b00_1 {
    void sub_003ed00(void*);
    void* m0;
    Owner* m8;
};
void C_71b00::f_71b00(void* x1) {
    Owner* x19_2;
    Owner* x20_1;
    void* x8_1;
    C_71b00_1 fr0;
    fr0.sub_003ed00(x1);
    x8_1 = fr0.m0;
    x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_0070dc0(&fr0);
        c4.on = false;
        }
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_72670 {
struct C_72670_4;
struct C_72670;
struct C_72670_1;
struct C_72670_2;
struct C_72670_3;
struct C_72670_5;
struct C_72670_4 {
};
struct C_72670 {
    void f_72670();
    char _0[0x8];
    C_72670_1* m8;
    C_72670_4 m10;
    char _11[0x1f];
    C_72670_5* m30;
};
struct C_72670_1 {
    void sub_0fac040();
    char _0[0x2a8];
    void* m2a8;
    C_72670_2* m2b0;
};
struct C_72670_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_72670_3 {
    void sub_003d9f0(void*);
    void* m0;
    C_72670_2* m8;
};
struct C_72670_5 {
    char _0[0x58];
    unsigned char m58;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_72670::f_72670() {
    C_72670_1* x19_1;
    C_72670_2* x21_1;
    C_72670_2* x21_2;
    void* x8_1;
    C_72670_2* x9_1;
    C_72670_3 fr0;
    x19_1 = m8;
    fr0.sub_003d9f0(&m10);
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x21_1 = x19_1->m2b0;
    x19_1->m2a8 = x8_1;
    x19_1->m2b0 = x9_1;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    x21_2 = fr0.m8;
    if (x21_2 && !__atomic_fetch_sub((unsigned long*)((char*)x21_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x21_2->v2();
        ((Owner*)x21_2)->__release_weak();
        if (!x19_1->m2a8) {
            goto L72750;
        }
        goto L726c0;
    } else {
        if (x19_1->m2a8) {
L726c0:;
            m30->m58 = 1;
        } else {
L72750:;
            x19_1->sub_0fac040();
        }
    }
}
}

namespace at_76050 {
struct C_76050;
struct C_76050_1;
struct C_76050 {
    void f_76050(void* x1, void* x2);
    unsigned char m0;
    char _1[0x3f];
    void* m40;
};
struct C_76050_1 {
    void sub_00761e0(void*);
    void sub_00762f0() noexcept;
    void sub_0822c20(void*, void*);
    char _0[0xf0];
};
void C_76050::f_76050(void* x1, void* x2) {
    C_76050_1 fr0;
    m0 = 0;
    m40 = nullptr;
    fr0.sub_00761e0(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.sub_00762f0();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.sub_0822c20(x1, x2);
    c3.on = false;
    }
    fr0.sub_00762f0();
}
}

namespace at_761e0 {
struct C_761e0;
struct C_761e0_1;
struct C_761e0 {
    void f_761e0(C_761e0_1* x1);
    void* m0;
    void* m8;
    char _10[0x8];
    unsigned long m18;
    unsigned long m20;
    void* m28;
    unsigned long m30;
    unsigned long m38;
    void* m40;
    unsigned char m48;
    char _49[0x7];
    C_761e0_1* m50;
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
struct C_761e0_1 {
    char _0[0x3f];
    unsigned char m3f;
    unsigned long m40;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1b54d00;
extern char data_1b54d48;
extern char data_1b54d78;
extern char data_1b54dc0;
void C_761e0::f_761e0(C_761e0_1* x1) {
    unsigned long x24_1;
    unsigned long x9_2;
    m58 = ((char*)&data_1b54d78 + 40);
    m0 = &data_1b54d78;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    m0 = &data_1b54d00;
    m58 = ((char*)&data_1b54d00 + 40);
    x24_1 = x1->m40;
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b54d48);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(&m8);
    c6.on = false;
    }
    m48 = 1;
    x1->m3f = 0;
    x9_2 = (unsigned long)((unsigned long)((char*)x1 + x24_1));
    m28 = &x1->m3f;
    m30 = x9_2;
    m38 = x9_2;
    m40 = &x1->m3f;
    m8 = &data_1b54dc0;
    m50 = x1;
    m18 = x9_2;
    m20 = x9_2;
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b54d48);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c7_)> c7{c7_, true};
    (*(std::__1::ios_base*)((char*)this + 88)).init(&m8);
    c7.on = false;
    }
    me0 = nullptr;
    me8 = 0xffffffff;
}
}

namespace at_762f0 {
struct C_762f0_1;
struct C_762f0;
struct C_762f0_1 {
};
struct C_762f0 {
    void f_762f0() noexcept;
    void* m0;
    C_762f0_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1b54d00;
extern char data_1b54d48;
void C_762f0::f_762f0() noexcept {
    m0 = &data_1b54d00;
    m58 = ((char*)&data_1b54d00 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b54d48);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1b54d48);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
}
}

namespace at_763b0 {
struct C_763b0_0 {
    void* m0;
};
void sub_00762f0(unsigned long);
void f_763b0(C_763b0_0* x0) {
    sub_00762f0((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))));
}
}

namespace at_763c0 {
struct C_763c0_0 {
    void* m0;
};
void sub_00762f0(unsigned long);
void f_763c0(C_763c0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_00762f0(x19_1);
    ::operator delete((void*)x19_1);
}
}

namespace at_76420 {
struct C_76420;
struct C_76420_1;
struct C_76420_2;
struct C_76420 {
    unsigned f_76420();
    char _0[0x30];
    C_76420_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_76420_2* m48;
};
struct C_76420_1 {
    unsigned char m0;
};
struct C_76420_2 {
    char _0[0x40];
    void* m40;
};
unsigned C_76420::f_76420() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_76420_1* x8_3 = m30;
    C_76420_2* x9_1 = m48;
    x9_1->m40 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_76450 {
struct C_76450_0;
struct C_76450_1;
struct C_76450_2;
struct C_76450_0 {
    char _0[0x40];
    void* m40;
};
struct C_76450_1 {
    C_76450_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_76450_0* m48;
};
struct C_76450_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_76450(C_76450_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_76450_0* x9_1 = x0->m48;
    x9_1->m40 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_764a0 {
struct C_764a0_4;
struct C_764a0;
struct C_764a0_1;
struct C_764a0_2;
struct C_764a0_3;
struct C_764a0_4 {
    void sub_0075940(unsigned) noexcept;
};
struct C_764a0 {
    void f_764a0() noexcept;
    char _0[0x250];
    C_764a0_3* m250;
    char _258[0x50];
    void* m2a8;
    char _2b0[0x8];
    C_764a0_2* m2b8;
    char _2c0[0x8];
    C_764a0_1* m2c8;
    void* m2d0;
    char _2d8[0x48];
    C_764a0_4 m320;
};
struct C_764a0_1 {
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
struct C_764a0_2 {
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
struct C_764a0_3 {
    unsigned sub_0023490(void*) noexcept;
};
void C_764a0::f_764a0() noexcept {
    if (!m2a8 || !(m250->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    C_764a0_1* x8_2 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1)) != 0) {
        C_764a0_1* x0_3 = m2c8;
        bool x8_4 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 | 1;
        if (x8_4 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
        C_764a0_2* x0_4 = m2b8;
        bool x8_8 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 | 1;
        if (x8_8 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
    } else {
        C_764a0_2* x0_6 = m2b8;
        bool x8_12 = isActive((const void*)x0_6);
        x0_6->m40 = x0_6->m40 | 1;
        if (x8_12 != isActive((const void*)x0_6)) {
            x0_6->v10();
        }
    }
    m320.sub_0075940(1);
}
}

namespace at_76640 {
struct Own;
struct C_76640_4;
struct C_76640;
struct C_76640_1;
struct C_76640_2;
struct C_76640_3;
struct C_76640_4 {
    void sub_0075940(unsigned) noexcept;
};
struct C_76640 {
    void f_76640() noexcept;
    char _0[0x250];
    C_76640_3* m250;
    char _258[0x50];
    void* m2a8;
    char _2b0[0x8];
    C_76640_2* m2b8;
    char _2c0[0x8];
    C_76640_1* m2c8;
    void* m2d0;
    char _2d8[0x48];
    C_76640_4 m320;
};
struct C_76640_1 {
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
struct C_76640_2 {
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
struct C_76640_3 {
    bool sub_0023660(void*) noexcept;
};
void C_76640::f_76640() noexcept {
    if (!m2a8 || !m250->sub_0023660(nullptr)) {
        return;
    }
    C_76640_1* x8_2 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x20_1))) {
        C_76640_1* x0_3 = m2c8;
        bool x8_5 = isActive((const void*)x0_3);
        x0_3->m40 = x0_3->m40 & 0xfffffffe;
        if (x8_5 != isActive((const void*)x0_3)) {
            x0_3->v10();
        }
        C_76640_2* x0_4 = m2b8;
        bool x8_7 = isActive((const void*)x0_4);
        x0_4->m40 = x0_4->m40 & 0xfffffffe;
        if (x8_7 != isActive((const void*)x0_4)) {
            x0_4->v10();
        }
    } else {
        C_76640_2* x0_8 = m2b8;
        bool x8_15 = isActive((const void*)x0_8);
        x0_8->m40 = x0_8->m40 & 0xfffffffe;
        if (x8_15 != isActive((const void*)x0_8)) {
            x0_8->v10();
        }
    }
    m320.sub_0075940(0);
}
}

namespace at_76840 {
struct C_76840;
struct C_76840_1;
struct C_76840_2;
struct C_76840 {
    void f_76840();
    char _0[0x8];
    C_76840_1* m8;
};
struct C_76840_1 {
    char _0[0x2b8];
    C_76840_2* m2b8;
    char _2c0[0x138];
    unsigned char m3f8;
};
struct C_76840_2 {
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
void C_76840::f_76840() {
    C_76840_1* x19_1 = m8;
    if (x19_1->m3f8 != 0) {
        x19_1->m2b8->v21(1);
        x19_1->m3f8 = 0;
    }
}
}

namespace at_76910 {
struct C_76910;
struct C_76910_1;
struct C_76910_2;
struct C_76910 {
    void f_76910();
    char _0[0x8];
    C_76910_1* m8;
};
struct C_76910_1 {
    char _0[0x2b8];
    C_76910_2* m2b8;
    char _2c0[0x138];
    unsigned char m3f8;
};
struct C_76910_2 {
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
    virtual unsigned v22();
};
void C_76910::f_76910() {
    C_76910_1* x19_1 = m8;
    if (x19_1->m2b8->v22() >> 0 & 1) {
        x19_1->m2b8->v21(0);
        x19_1->m3f8 = 1;
    }
}
}

namespace at_76aa0 {
struct C_76aa0;
struct C_76aa0_1;
struct C_76aa0_2;
struct C_76aa0 {
    void f_76aa0();
    char _0[0x8];
    C_76aa0_2* m8;
    Owner* m10;
};
struct C_76aa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_76aa0_2 {
    void sub_0076b20();
};
void C_76aa0::f_76aa0() {
    Owner* x0_1 = m10;
    if (x0_1) {
        C_76aa0_1* x0_2 = (C_76aa0_1*)x0_1->lock();
        if (x0_2) {
            C_76aa0_2* x0_3 = m8;
            if (x0_3) {
                x0_3->sub_0076b20();
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_76dc0 {
struct C_76dc0;
struct C_76dc0_1;
struct C_76dc0_2;
struct C_76dc0 {
    void f_76dc0(void* x1);
    C_76dc0_2* m0;
    Owner* m8;
};
struct C_76dc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_76dc0_2 {
    void sub_0076e90(void*);
};
void C_76dc0::f_76dc0(void* x1) {
    Owner* x0_1;
    C_76dc0_1* x0_2;
    C_76dc0_2* x0_3;
    auto cw_ = [&]() INLINE {
        ((Owner*)x0_2)->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m8;
    if (x0_1) {
        x0_2 = (C_76dc0_1*)x0_1->lock();
        if (x0_2) {
            x0_3 = m0;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0076e90(x1);
                cw.on = false;
            }
            if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x0_2->v2();
            ((Owner*)x0_2)->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_77a00 {
struct C_77a00_0;
struct C_77a00_1;
struct C_77a00_2;
struct C_77a00_3;
struct C_77a00_0 {
    void sub_0077ab0(void*);
    char _0[0x20];
    C_77a00_2* m20;
    char _28[0x8];
};
struct C_77a00_1 {
    virtual void v0();
    virtual void v1();
    virtual C_77a00_2* v2();
    virtual void v3(void*);
};
struct C_77a00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_77a00_3 {
    char _0[0x20];
    C_77a00_1* m20;
};
void* f_77a00(void* x0, C_77a00_3* x1) {
    C_77a00_0 fr0;
    C_77a00_1* x0_1 = x1->m20;
    if (x0_1) {
        if ((void*)x1 == (void*)x0_1) {
            fr0.m20 = (C_77a00_2*)&fr0;
            x0_1->v3(&fr0);
        } else {
            fr0.m20 = x0_1->v2();
        }
    } else {
        fr0.m20 = nullptr;
    }
    fr0.sub_0077ab0(x0);
    C_77a00_2* x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    return x0;
}
}

namespace at_789d0 {
struct C_789d0;
struct C_789d0_1;
struct C_789d0_2;
struct C_789d0_3;
struct C_789d0_4;
struct C_789d0_5;
struct C_789d0_6;
struct C_789d0 {
    C_789d0_4* sub_0022780(unsigned long);
    void sub_0079dc0();
    void f_789d0();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x28];
    unsigned m40;
    char _44[0xbc];
    unsigned long m100;
    unsigned long m108;
};
struct C_789d0_1 {
    void sub_0079d80(void*);
};
struct C_789d0_2 {
    void sub_0079c10(void*);
    C_789d0_1* m0;
    C_789d0_5* m8;
};
struct C_789d0_3 {
    void sub_0078ea0(void*, void*);
    char _0[0x8];
    C_789d0_6* m8;
};
struct C_789d0_4 {
    void* m0;
};
struct C_789d0_5 {
    void sub_0079d20() noexcept;
};
struct C_789d0_6 {
    void sub_0078170();
};
void C_789d0::f_789d0() {
    unsigned long x20_1;
    C_789d0_1* x21_1;
    C_789d0_2 fr10;
    C_789d0_3 fr0;
    if (m108 != m100) {
        x20_1 = 0;
        do {
            fr10.sub_0079c10(sub_0022780(x20_1)->m0);
            x21_1 = fr10.m0;
            if (!x21_1) {
                fr10.m8->sub_0079d20();
                x20_1 = x20_1 + 1;
                if (x20_1 < (unsigned long)((long)(m108 - m100) >> 3)) {
                    continue;
                }
            } else {
                break;
            }
            m40 = m40 & 0xfffffeff;
            return;
        } while (1);
        {
        auto c3_ = [&]() INLINE {
            fr10.m8->sub_0079d20();
        };
        Guard<decltype(c3_)> c3{c3_, true};
        fr0.sub_0078ea0(m8, m10);
        c3.on = false;
        }
        x21_1->sub_0079d80(&fr0);
        fr0.m8->sub_0078170();
        fr10.m8->sub_0079d20();
        sub_0079dc0();
    }
    m40 = m40 & 0xfffffeff;
}
}

namespace at_78aa0 {
struct C_78aa0;
struct C_78aa0_1;
struct C_78aa0_2;
struct C_78aa0_3;
struct C_78aa0_4;
struct C_78aa0 {
    void sub_001de40() noexcept;
    void f_78aa0() noexcept;
    char _0[0x2c0];
    C_78aa0_1* m2c0;
    C_78aa0_1* m2c8;
    char _2d0[0x10];
    C_78aa0_2* m2e0;
    void* m2e8;
    char _2f0[0x8];
    C_78aa0_3* m2f8;
    void* m300;
    char _308[0x8];
    C_78aa0_4* m310;
    void* m318;
};
struct C_78aa0_1 {
    void sub_0079ac0() noexcept;
    char _0[0x30];
};
struct C_78aa0_2 {
    void sub_0079870(void*);
};
struct C_78aa0_3 {
    void sub_0079930(void*);
};
struct C_78aa0_4 {
    void sub_0079a00(void*);
};
void C_78aa0::f_78aa0() noexcept {
    m2e0->sub_0079870(m2e8);
    m2f8->sub_0079930(m300);
    m310->sub_0079a00(m318);
    C_78aa0_1* x21_1 = m2c0;
    C_78aa0_1* x20_1 = m2c8;
    if (x20_1 != x21_1) {
        do {
            x20_1 = x20_1 - 1;
            x20_1->sub_0079ac0();
        } while (x21_1 != x20_1);
    }
    m2c8 = x21_1;
    sub_001de40();
}
}

namespace at_78d40 {
struct C_78d40;
struct C_78d40_1;
struct C_78d40_5;
struct C_78d40_2;
struct C_78d40_3;
struct C_78d40_4;
struct C_78d40 {
    void f_78d40();
    char _0[0x2c0];
    C_78d40_3* m2c0;
    C_78d40_3* m2c8;
    char _2d0[0x40];
    C_78d40_1* m310;
    C_78d40_1* m318;
};
struct C_78d40_1 {
    C_78d40_2* m0;
    void* m8;
};
struct C_78d40_5 {
    void sub_0c0e2b0(unsigned);
};
struct C_78d40_2 {
    char _0[0x2b0];
    C_78d40_5 m2b0;
};
struct C_78d40_3 {
    char _0[0x18];
    C_78d40_4* m18;
    char _20[0x10];
};
struct C_78d40_4 {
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
    char _8[0x38];
    unsigned m40;
};
void C_78d40::f_78d40() {
    C_78d40_1* x21_1 = m310;
    C_78d40_1* x22_1 = m318;
    while (x21_1 != x22_1) {
        C_78d40_2* x8_9 = x21_1->m0;
        void* x20_2 = x21_1->m8;
        if (isAlive(Copy((const void*)x8_9, (Owner*)x20_2))) {
            x21_1->m0->m2b0.sub_0c0e2b0(0);
        }
        x21_1 = x21_1 + 1;
    }
    C_78d40_3* x20_1 = m2c0;
    C_78d40_3* x19_2 = m2c8;
    while (x20_1 != (__typeof__(x20_1))x19_2) {
        C_78d40_4* x0_1 = x20_1->m18;
        x0_1->v21(1);
        C_78d40_4* x0_2 = x20_1->m18;
        bool x8_3 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_3 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_795f0 {
struct C_795f0;
struct C_795f0_1;
struct C_795f0_2;
struct C_795f0 {
    void f_795f0();
    C_795f0_1* m0;
    C_795f0_1* m8;
};
struct C_795f0_1 {
    char _0[0x8];
    C_795f0_2* m8;
};
struct C_795f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_795f0::f_795f0() {
    C_795f0_1* x21_1 = m0;
    if (x21_1) {
        C_795f0_1* x22_1 = m8;
        if (x22_1 != x21_1) {
            do {
                C_795f0_2* x20_1 = x22_1[-1].m8;
                x22_1 = x22_1 - 1;
                if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                    if (x22_1 == x21_1) {
                        break;
                    }
                    continue;
                }
                x20_1->v2();
                ((Owner*)x20_1)->__release_weak();
                if (x22_1 == x21_1) {
                    break;
                }
            } while (1);
        }
        C_795f0_1* x0_1 = m0;
        m8 = x21_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_79870 {
struct C_79870;
struct C_79870_1;
struct C_79870 {
    void f_79870(C_79870* x1);
    C_79870_1* m0;
    void* m8;
};
struct C_79870_1 {
    void sub_0fac040();
};
void C_79870::f_79870(C_79870* x1) {
    C_79870* x20_1 = this;
    while (x20_1 != x1) {
        C_79870_1* x8_3 = x20_1->m0;
        void* x21_1 = x20_1->m8;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x21_1))) {
            x20_1->m0->sub_0fac040();
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_79930 {
struct C_79930;
struct C_79930_1;
struct C_79930 {
    void f_79930(C_79930* x1);
    C_79930_1* m0;
    void* m8;
};
struct C_79930_1 {
    void sub_0fac040();
};
void C_79930::f_79930(C_79930* x1) {
    C_79930* x20_1 = this;
    while (x20_1 != x1) {
        C_79930_1* x8_3 = x20_1->m0;
        void* x21_1 = x20_1->m8;
        if (isAlive(RareCopy((const void*)x8_3, (Owner*)x21_1))) {
            x20_1->m0->sub_0fac040();
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_79b40 {
void sub_0079bc0();
extern char data_1cab730;
unsigned long f_79b40(void* x0, void* x1) {
    sub_0079bc0();
    return (unsigned long)((void*)x1 == (void*)&data_1cab730);
}
}

namespace at_79d80 {
struct C_79d80;
struct C_79d80_1;
struct C_79d80_2;
struct C_79d80 {
    void f_79d80(C_79d80_2* x1);
    char _0[0x1740];
    void* m1740;
    C_79d80_1* m1748;
};
struct C_79d80_1 {
    void sub_0078170();
};
struct C_79d80_2 {
    void* m0;
    C_79d80_1* m8;
};
LOCAL void C_79d80::f_79d80(C_79d80_2* x1) {
    void* x8_1 = x1->m0;
    C_79d80_1* x9_1 = x1->m8;
    if (x9_1) {
        ((Owner*)x9_1)->__add_shared();
    }
    m1740 = x8_1;
    C_79d80_1* x8_2 = m1748;
    m1748 = x9_1;
    x8_2->sub_0078170();
}
}

namespace at_7a290 {
struct C_7a290_2;
struct C_7a290;
struct C_7a290_1;
struct C_7a290_3;
struct C_7a290_2 {
};
struct C_7a290 {
    void* f_7a290();
    char _0[0x118];
    C_7a290_1* m118;
    C_7a290_1* m120;
    char _128[0x1b8];
    C_7a290_2 m2e0;
};
struct C_7a290_1 {
    C_7a290_3* m0;
};
struct C_7a290_3 {
    void* sub_007afc0(void*, void*);
};
void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
void* C_7a290::f_7a290() {
    C_7a290_1* x8_1 = m118;
    if (m120 != x8_1) {
        return x8_1->m0->sub_007afc0(&m2e0, this);
    }
    lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m118);
}
}

namespace at_7a2c0 {
struct C_7a2c0_2;
struct C_7a2c0;
struct C_7a2c0_1;
struct C_7a2c0_3;
struct C_7a2c0_2 {
};
struct C_7a2c0 {
    void f_7a2c0();
    char _0[0x118];
    C_7a2c0_1* m118;
    unsigned long m120;
    char _128[0x1d0];
    C_7a2c0_2 m2f8;
};
struct C_7a2c0_1 {
    char _0[0x8];
    C_7a2c0_3* m8;
};
struct C_7a2c0_3 {
    void sub_007a6e0(void*, void*);
};
[[noreturn]] void lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(void*) __asm__("_ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv");
void C_7a2c0::f_7a2c0() {
    C_7a2c0_1* x8_1 = m118;
    if ((unsigned long)((long)(m120 - (unsigned long)x8_1) >> 3) <= 1UL) {
        lib__ZNKSt3__120__vector_base_commonILb1EE20__throw_out_of_rangeEv(&m118);
    } else {
        x8_1->m8->sub_007a6e0(&m2f8, this);
    }
}
}

namespace at_7be00 {
struct C_7be00;
struct C_7be00_1;
struct C_7be00_2;
struct C_7be00_3;
struct C_7be00 {
    void f_7be00(C_7be00_3* x1);
    char _0[0x18];
    C_7be00_1* m18;
    Owner* m20;
};
struct C_7be00_1 {
    void sub_10bd500(unsigned);
    void sub_10bd660(unsigned);
};
struct C_7be00_2 {
    void sub_007c240(void*, unsigned);
    C_7be00_1* m0;
    Owner* m8;
};
struct C_7be00_3 {
    C_7be00_1* m0;
    Owner* m8;
};
extern char data_16f3558;
void C_7be00::f_7be00(C_7be00_3* x1) {
    Owner* x20_1;
    Owner* x21_1;
    C_7be00_1* x8_1;
    C_7be00_2 fr0;
    x8_1 = x1->m0;
    x20_1 = x1->m8;
    if (!x20_1) {
        goto L7be34;
    }
n1:;
    x20_1->__add_shared();
L7be34:;
    x21_1 = m20;
    m18 = x8_1;
    m20 = x20_1;
    if (x21_1) {
        goto L7bea0;
    }
n2:;
    fr0.m0 = x8_1;
    fr0.m8 = x20_1;
    if (!x20_1) {
        goto L7be5c;
    }
L7be48:;
    x20_1->__add_shared();
L7be5c:;
    {
    auto c3_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.sub_007c240(&data_16f3558, 0);
    c3.on = false;
    }
    if (x20_1) {
        goto n7;
    }
L7be74:;
    m18->sub_10bd500(1);
    m18->sub_10bd660(0);
    return;
L7bea0:;
    x21_1->__release_shared();
    x20_1 = m20;
    fr0.m0 = m18;
    fr0.m8 = x20_1;
    if (x20_1) {
        goto L7be48;
    }
    goto L7be5c;
n7:;
    x20_1->__release_shared();
    goto L7be74;
}
}

namespace at_7c1e0 {
struct C_7c1e0;
struct C_7c1e0_1;
struct C_7c1e0 {
    void f_7c1e0();
    void* m0;
    C_7c1e0_1* m8;
    C_7c1e0_1* m10;
};
struct C_7c1e0_1 {
    void sub_0079ac0();
};
void C_7c1e0::f_7c1e0() {
    C_7c1e0_1* x20_1 = m8;
    do {
        C_7c1e0_1* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        C_7c1e0_1* x0_1 = (C_7c1e0_1*)((char*)x8_1 - 48);
        m10 = x0_1;
        x0_1->sub_0079ac0();
    } while (1);
    void* x0_2 = m0;
    if (x0_2) {
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_7c240 {
struct C_7c240;
struct C_7c240_1;
struct C_7c240_2;
struct C_7c240_3;
struct C_7c240_4;
struct C_7c240 {
    void f_7c240(void* x1, unsigned p2);
    C_7c240_1* m0;
    Owner* m8;
};
struct C_7c240_1 {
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
struct C_7c240_2 {
    void sub_0829e50(void*, unsigned);
    C_7c240_1* m0;
    Owner* m8;
};
struct C_7c240_3 {
    unsigned char m0;
};
struct C_7c240_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b511c8;
extern C_7c240_3 data_1cab3b0;
extern C_7c240_4 data_1cab3b8;
void C_7c240::f_7c240(void* x1, unsigned p2) {
    Owner* x19_2;
    C_7c240_1* x22_1;
    C_7c240_2 fr0;
    x22_1 = m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab3b0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3b0) != 0) {
        goto n5;
    }
L7c274:;
    if (!x22_1) {
        goto L7c2e8;
    }
L7c278:;
    if (!(x22_1->v13(&data_1cab3b8) >> 0 & 1)) {
        goto L7c2e8;
    }
n3:;
    x19_2 = m8;
    fr0.m0 = x22_1;
    fr0.m8 = x19_2;
    if (!x19_2) {
        goto L7c2f0;
    }
n4:;
    x19_2->__add_shared();
    goto L7c2f0;
n5:;
    data_1cab3b8.m0 = &data_1b511c8;
    __cxa_guard_release(&data_1cab3b0);
    if (x22_1) {
        goto L7c278;
    }
L7c2e8:;
    x19_2 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
L7c2f0:;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.sub_0829e50(x1, p2);
    c4.on = false;
    }
    if (x19_2) {
        goto L7c330;
    }
L7c31c:;
    return;
L7c330:;
    x19_2->__release_shared();
    goto L7c31c;
}
}

namespace at_7ca30 {
struct C_7ca30;
struct C_7ca30_1;
struct C_7ca30_2;
struct C_7ca30 {
    void f_7ca30();
    C_7ca30_1* m0;
    C_7ca30_1* m8;
};
struct C_7ca30_1 {
    char _0[0x8];
    C_7ca30_2* m8;
};
struct C_7ca30_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_7ca30::f_7ca30() {
    C_7ca30_1* x21_1 = m0;
    if (x21_1) {
        C_7ca30_1* x22_1 = m8;
        if (x22_1 != x21_1) {
            do {
                C_7ca30_2* x20_1 = x22_1[-1].m8;
                x22_1 = x22_1 - 1;
                if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
                    if (x22_1 == x21_1) {
                        break;
                    }
                    continue;
                }
                x20_1->v2();
                ((Owner*)x20_1)->__release_weak();
                if (x22_1 == x21_1) {
                    break;
                }
            } while (1);
        }
        C_7ca30_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_7cb50 {
struct C_7cb50;
struct C_7cb50_1;
struct C_7cb50 {
    void f_7cb50();
    C_7cb50_1* m0;
    C_7cb50_1* m8;
};
struct C_7cb50_1 {
    void sub_0079ac0();
    char _0[0x30];
};
void C_7cb50::f_7cb50() {
    C_7cb50_1* x21_1 = m0;
    if (x21_1) {
        C_7cb50_1* x20_1 = m8;
        while (x20_1 != x21_1) {
            x20_1 = x20_1 - 1;
            x20_1->sub_0079ac0();
        }
        C_7cb50_1* x0_2 = m0;
        m8 = x21_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_7cc50 {
struct C_7cc50;
struct C_7cc50_2;
struct C_7cc50_1;
struct C_7cc50 {
    void f_7cc50(C_7cc50* x1);
    C_7cc50_1* m0;
    void* m8;
};
struct C_7cc50_2 {
    void sub_0b8d390(unsigned);
};
struct C_7cc50_1 {
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x1ef];
    C_7cc50_2 m2b0;
};
void C_7cc50::f_7cc50(C_7cc50* x1) {
    C_7cc50* x20_1 = this;
    unsigned x22_1 = 60;
    while (x20_1 != x1) {
        C_7cc50_1* x8_3 = x20_1->m0;
        void* x21_1 = x20_1->m8;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x21_1))) {
            C_7cc50_1* x8_6 = x20_1->m0;
            x8_6->mc0 = 3;
            x8_6->mbc = x22_1;
            x8_6->m2b0.sub_0b8d390(0);
            x22_1 = x22_1 + 60;
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_7cd40 {
struct C_7cd40;
struct C_7cd40_1;
struct C_7cd40 {
    void f_7cd40(C_7cd40* x1);
    C_7cd40_1* m0;
    void* m8;
};
struct C_7cd40_1 {
    char _0[0xa0];
    unsigned short ma0;
    char _a2[0x2a];
    unsigned mcc;
    unsigned char md0;
    char _d1[0x28c];
    unsigned char m35d;
    char _35e[0x256];
    float m5b4;
    unsigned short m5b8;
    unsigned short m5ba;
};
void C_7cd40::f_7cd40(C_7cd40* x1) {
    C_7cd40* x20_1 = this;
    unsigned x22_1 = 60;
    while (x20_1 != x1) {
        C_7cd40_1* x8_3 = x20_1->m0;
        void* x21_1 = x20_1->m8;
        if (isAlive(RareCopy((const void*)x8_3, (Owner*)x21_1))) {
            C_7cd40_1* x8_6 = x20_1->m0;
            if (x8_6->ma0 == 491 && x8_6->m35d == 0) {
                float s0_2 = 0.0f;
                x8_6->md0 = 3;
                x8_6->mcc = x22_1;
                x8_6->m5ba = x22_1;
                if ((x22_1 & 65535) != 0) {
                    s0_2 = 1.0f / (float)(int)(short)x22_1;
                }
                x8_6->m5b4 = s0_2;
                x8_6->m5b8 = 0;
            }
            x22_1 = x22_1 + 60;
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_7d000 {
struct C_7d000_0;
struct C_7d000_1;
struct C_7d000_2;
struct C_7d000_0 {
    bool sub_007d0a0();
    void* m0;
    C_7d000_2* m8;
};
struct C_7d000_1 {
    void* m0;
    C_7d000_2* m8;
};
struct C_7d000_2 {
    void sub_007b5e0();
};
unsigned f_7d000(C_7d000_1* x0, C_7d000_1* x1) {
    C_7d000_0 fr0;
    if (x0 != x1) {
        C_7d000_1* x20_1 = x0;
        unsigned long x23_1 = 0;
        do {
            C_7d000_2* x21_1 = x20_1->m8;
            fr0.m0 = x20_1->m0;
            fr0.m8 = x21_1;
            if (x21_1) {
                ((Owner*)x21_1)->__add_shared();
            }
            bool x22_1 = fr0.sub_007d0a0();
            x21_1->sub_007b5e0();
            x23_1 = x23_1 + x22_1;
            x20_1 = x20_1 + 1;
        } while (x20_1 != x1);
        return x23_1 == 0;
    }
    return 1;
}
}

namespace at_7d130 {
struct C_7d130_0;
struct C_7d130_1;
struct C_7d130_0 {
    bool sub_007d210();
    void* m0;
    Owner* m8;
};
struct C_7d130_1 {
    void* m0;
    Owner* m8;
};
unsigned f_7d130(C_7d130_1* x0, C_7d130_1* x1) {
    bool x22_1;
    C_7d130_0 fr0;
    if (x0 != x1) {
        C_7d130_1* x20_1 = x0;
        unsigned long x23_1 = 0;
        do {
            Owner* x21_1 = x20_1->m8;
            fr0.m0 = x20_1->m0;
            fr0.m8 = x21_1;
            if (x21_1) {
                x21_1->__add_shared();
                x22_1 = fr0.sub_007d210();
                x21_1->__release_shared();
            } else {
                x22_1 = fr0.sub_007d210();
            }
            x23_1 = x23_1 + x22_1;
            x20_1 = x20_1 + 1;
        } while (x20_1 != x1);
        return x23_1 == 0;
    }
    return 1;
}
}

namespace at_7d2e0 {
struct C_7d2e0_0;
struct C_7d2e0_1;
struct C_7d2e0_2;
struct C_7d2e0_3;
struct C_7d2e0_0 {
    void sub_007d3c0(void*, void*);
    C_7d2e0_1* m0;
    C_7d2e0_2* m8;
};
struct C_7d2e0_1 {
    void sub_0c0f570();
    char _0[0x260];
    V4 m260;
};
struct C_7d2e0_2 {
    void sub_007a4a0();
};
struct C_7d2e0_3 {
    V4 sub_091d300();
};
unsigned f_7d2e0(void* x0, void* x1, C_7d2e0_3* x2) {
    unsigned x19_2;
    C_7d2e0_0 fr0;
    fr0.sub_007d3c0(x0, x1);
    C_7d2e0_1* x8_1 = fr0.m0;
    C_7d2e0_2* x20_1 = fr0.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x19_2 = 0;
    } else {
        V4 q0_1 = x2->sub_091d300();
        C_7d2e0_1* x0_3 = fr0.m0;
        x0_3->m260 = q0_1;
        x0_3->sub_0c0f570();
        x19_2 = 1;
    }
    fr0.m8->sub_007a4a0();
    return x19_2;
}
}

namespace at_7d3c0 {
struct C_7d3c0;
struct C_7d3c0_1;
struct C_7d3c0_2;
struct C_7d3c0 {
    void f_7d3c0(C_7d3c0_1* x1, C_7d3c0_1* x2);
    C_7d3c0_2* m0;
    Owner* m8;
};
struct C_7d3c0_1 {
    C_7d3c0_2* m0;
    Owner* m8;
};
struct C_7d3c0_2 {
    char _0[0x40];
    unsigned m40;
};
void C_7d3c0::f_7d3c0(C_7d3c0_1* x1, C_7d3c0_1* x2) {
    C_7d3c0_1* x20_1;
    Owner* x22_1;
    bool x24_1;
    C_7d3c0_2* x8_3;
    C_7d3c0_2* x8_6;
    Owner* x8_7;
    if (x1 == x2) {
        goto L7d48c;
    }
n1:;
    x20_1 = x1;
    goto L7d420;
L7d400:;
    x22_1->__release_shared();
    goto L7d468;
L7d420:;
    x8_3 = x20_1->m0;
    x22_1 = x20_1->m8;
    if (!x22_1) {
        goto L7d43c;
    }
n3:;
    x22_1->__add_shared();
L7d43c:;
    x24_1 = isAlive((const void*)x8_3);
    if (x22_1) {
        goto L7d400;
    }
L7d468:;
    if (!x24_1) {
        goto L7d480;
    }
L7d46c:;
    x8_6 = x20_1->m0;
    if ((x8_6->m40 & 1073741847) != 23) {
        goto L7d4a4;
    }
L7d480:;
    x20_1 = x20_1 + 1;
    if (x20_1 != x2) {
        goto L7d420;
    }
L7d48c:;
    m0 = nullptr;
    m8 = nullptr;
L7d490:;
    return;
L7d4a4:;
    m0 = x8_6;
    x8_7 = x20_1->m8;
    m8 = x8_7;
    if (!x8_7) {
        goto L7d490;
    }
n9:;
    x8_7->__add_shared();
    goto L7d490;
}
}

namespace at_7d4d0 {
struct C_7d4d0;
struct C_7d4d0_2;
struct C_7d4d0_1;
struct C_7d4d0 {
    void f_7d4d0(C_7d4d0* x1);
    C_7d4d0_1* m0;
    void* m8;
};
struct C_7d4d0_2 {
    void sub_0c0e2b0(unsigned);
};
struct C_7d4d0_1 {
    char _0[0x2b0];
    C_7d4d0_2 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
};
void C_7d4d0::f_7d4d0(C_7d4d0* x1) {
    C_7d4d0* x20_1 = this;
    while (x20_1 != x1) {
        C_7d4d0_1* x8_3 = x20_1->m0;
        void* x21_1 = x20_1->m8;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x21_1))) {
            C_7d4d0_1* x8_6 = x20_1->m0;
            if ((x8_6->m2bd | 4) != 4) {
                x8_6->m2b0.sub_0c0e2b0(4);
            }
        }
        x20_1 = x20_1 + 1;
    }
}
}

namespace at_7d5b0 {
struct C_7d5b0_0;
struct C_7d5b0_1;
struct C_7d5b0_0 {
    C_7d5b0_1* m0;
    Owner* m8;
};
struct C_7d5b0_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x279];
    unsigned char m2bd;
};
unsigned f_7d5b0(C_7d5b0_0* x0, C_7d5b0_0* x1) {
    unsigned x0_3;
    C_7d5b0_0* x20_1;
    Owner* x21_1;
    bool x23_1;
    C_7d5b0_1* x8_3;
    C_7d5b0_1* x8_6;
    if (x0 == x1) {
        goto L7d684;
    }
n1:;
    x20_1 = x0;
    goto L7d60c;
L7d5ec:;
    x21_1->__release_shared();
    goto L7d654;
L7d60c:;
    x8_3 = x20_1->m0;
    x21_1 = x20_1->m8;
    if (!x21_1) {
        goto L7d628;
    }
n3:;
    x21_1->__add_shared();
L7d628:;
    x23_1 = isAlive((const void*)x8_3);
    if (x21_1) {
        goto L7d5ec;
    }
L7d654:;
    if (!x23_1) {
        goto L7d678;
    }
L7d658:;
    x8_6 = x20_1->m0;
    if ((x8_6->m40 & 1073741847) == 23 && x8_6->m2bd != 3) {
        goto L7d69c;
    }
L7d678:;
    x20_1 = x20_1 + 1;
    if (x20_1 != x1) {
        goto L7d60c;
    }
L7d684:;
    x0_3 = 1;
L7d688:;
    return x0_3;
L7d69c:;
    x0_3 = 0;
    goto L7d688;
}
}

namespace at_7d7b0 {
struct C_7d7b0_0;
struct C_7d7b0_1;
struct C_7d7b0_0 {
    char _0[0x18];
    C_7d7b0_1* m18;
    char _20[0x8];
    unsigned char m28;
};
struct C_7d7b0_1 {
    char _0[0x40];
    unsigned m40;
};
C_7d7b0_0* sub_00797b0(unsigned, void*);
unsigned f_7d7b0(unsigned long x0, void* x1) {
    C_7d7b0_0* x0_1 = sub_00797b0((unsigned)x0, x1);
    if (x0_1) {
        if (x0_1->m28 != 0) {
            return 0;
        }
        x0_1 = (C_7d7b0_0*)((x0_1->m18->m40 & 1073741847) == 23);
        return (unsigned)(unsigned long)x0_1;
    }
    return (unsigned)(unsigned long)x0_1;
}
}

namespace at_7ea00 {
struct C_7ea00;
struct C_7ea00_1;
struct C_7ea00_2;
struct C_7ea00_3;
struct C_7ea00 {
    void sub_001de40() noexcept;
    void f_7ea00() noexcept;
    char _0[0x2b8];
    unsigned m2b8;
};
struct C_7ea00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_7ea00_2 {
    char _0[0x4b8];
    C_7ea00_3* m4b8;
    Owner* m4c0;
};
struct C_7ea00_3 {
    char _0[0x1bd0];
    C_7ea00_1* m1bd0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_7ea00::f_7ea00() noexcept {
    C_7ea00_1* x0_2;
    unsigned x1_1;
    C_7ea00_2* x20_1;
    Owner* x20_2;
    C_7ea00_3* x8_2;
    x20_1 = (C_7ea00_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_2 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x8_2) {
        x1_1 = m2b8;
        if (x1_1 != 0) {
            x0_2 = x8_2->m1bd0;
            cw.on = true;
            x0_2->v5(x1_1);
            cw.on = false;
            m2b8 = 0;
        }
    }
    sub_001de40();
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_7f360 {
struct C_7f360;
struct C_7f360_1;
struct C_7f360_2;
struct C_7f360_3;
struct C_7f360 {
    C_7f360_1 f_7f360();
    char _0[0x8];
    C_7f360_2* m8;
};
struct C_7f360_1 {
    C_7f360_1() {}
    C_7f360_1(const C_7f360_1&);
    void* m0;
};
struct C_7f360_2 {
    void sub_0fac040();
    char _0[0x40];
    unsigned m40;
    char _44[0x20c];
    C_7f360_3* m250;
};
struct C_7f360_3 {
    unsigned sub_0023490(void*);
};
C_7f360_1 C_7f360::f_7f360() {
    C_7f360_1 result;
    C_7f360_2* x20_1 = m8;
    if ((x20_1->m40 & 0xc0000117) == 279 && x20_1->m250->sub_0023490(nullptr) >> 0 & 1) {
        x20_1->sub_0fac040();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_7fd60 {
struct C_7fd60_2;
struct C_7fd60;
struct C_7fd60_1;
struct C_7fd60_2 {
    void sub_007fd70(unsigned);
};
struct C_7fd60 {
    void f_7fd60(C_7fd60_1* x1);
    char _0[0x8];
    C_7fd60_2 m8;
};
struct C_7fd60_1 {
    unsigned char m0;
};
void C_7fd60::f_7fd60(C_7fd60_1* x1) {
    m8.sub_007fd70(x1->m0);
}
}

}
// family 0x0071b00 _ZN3per8at_71b007C_71b007f_71b00EPv
// family 0x0072670 _ZN3per8at_726707C_726707f_72670Ev
// family 0x0076050 _ZN3per8at_760507C_760507f_76050EPvS2_
// family 0x00761e0 _ZN3per8at_761e07C_761e07f_761e0EPNS0_9C_761e0_1E
// family 0x00762f0 _ZN3per8at_762f07C_762f07f_762f0Ev
// family 0x00763b0 _ZN3per8at_763b07f_763b0EPNS0_9C_763b0_0E
// family 0x00763c0 _ZN3per8at_763c07f_763c0EPNS0_9C_763c0_0E
// family 0x0076420 _ZN3per8at_764207C_764207f_76420Ev
// family 0x0076450 _ZN3per8at_764507f_76450EPNS0_9C_76450_1E
// family 0x00764a0 _ZN3per8at_764a07C_764a07f_764a0Ev
// family 0x0076640 _ZN3per8at_766407C_766407f_76640Ev
// family 0x0076840 _ZN3per8at_768407C_768407f_76840Ev
// family 0x0076910 _ZN3per8at_769107C_769107f_76910Ev
// family 0x0076aa0 _ZN3per8at_76aa07C_76aa07f_76aa0Ev
// family 0x0076dc0 _ZN3per8at_76dc07C_76dc07f_76dc0EPv
// family 0x0077a00 _ZN3per8at_77a007f_77a00EPvPNS0_9C_77a00_3E
// family 0x00789d0 _ZN3per8at_789d07C_789d07f_789d0Ev
// family 0x0078aa0 _ZN3per8at_78aa07C_78aa07f_78aa0Ev
// family 0x0078d40 _ZN3per8at_78d407C_78d407f_78d40Ev
// family 0x00795f0 _ZN3per8at_795f07C_795f07f_795f0Ev
// family 0x0079870 _ZN3per8at_798707C_798707f_79870EPS1_
// family 0x0079930 _ZN3per8at_799307C_799307f_79930EPS1_
// family 0x0079b40 _ZN3per8at_79b407f_79b40EPvS1_
// family 0x0079d80 _ZN3per8at_79d807C_79d807f_79d80EPNS0_9C_79d80_2E
// family 0x007a290 _ZN3per8at_7a2907C_7a2907f_7a290Ev
// family 0x007a2c0 _ZN3per8at_7a2c07C_7a2c07f_7a2c0Ev
// family 0x007be00 _ZN3per8at_7be007C_7be007f_7be00EPNS0_9C_7be00_3E
// family 0x007c1e0 _ZN3per8at_7c1e07C_7c1e07f_7c1e0Ev
// family 0x007c240 _ZN3per8at_7c2407C_7c2407f_7c240EPvj
// family 0x007ca30 _ZN3per8at_7ca307C_7ca307f_7ca30Ev
// family 0x007cb50 _ZN3per8at_7cb507C_7cb507f_7cb50Ev
// family 0x007cc50 _ZN3per8at_7cc507C_7cc507f_7cc50EPS1_
// family 0x007cd40 _ZN3per8at_7cd407C_7cd407f_7cd40EPS1_
// family 0x007d000 _ZN3per8at_7d0007f_7d000EPNS0_9C_7d000_1ES2_
// family 0x007d130 _ZN3per8at_7d1307f_7d130EPNS0_9C_7d130_1ES2_
// family 0x007d2e0 _ZN3per8at_7d2e07f_7d2e0EPvS1_PNS0_9C_7d2e0_3E
// family 0x007d3c0 _ZN3per8at_7d3c07C_7d3c07f_7d3c0EPNS0_9C_7d3c0_1ES3_
// family 0x007d4d0 _ZN3per8at_7d4d07C_7d4d07f_7d4d0EPS1_
// family 0x007d5b0 _ZN3per8at_7d5b07f_7d5b0EPNS0_9C_7d5b0_0ES2_
// family 0x007d7b0 _ZN3per8at_7d7b07f_7d7b0EmPv
// family 0x007ea00 _ZN3per8at_7ea007C_7ea007f_7ea00Ev
// family 0x007f360 _ZN3per8at_7f3607C_7f3607f_7f360Ev
// family 0x007fd60 _ZN3per8at_7fd607C_7fd607f_7fd60EPNS0_9C_7fd60_1E
