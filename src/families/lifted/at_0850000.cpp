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
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_851bf0 {
struct C_851bf0;
struct C_851bf0_1;
struct C_851bf0 {
    void f_851bf0();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x38];
    C_851bf0_1* m60;
    char _68[0x8];
    Owner* m70;
};
struct C_851bf0_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b57608;
extern char data_1bc35c0;
void C_851bf0::f_851bf0() {
    m0 = &data_1bc35c0;
    m20 = &data_1b57608;
    Owner* x20_1 = m70;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_851bf0_1* x0_1 = m60;
    m60 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_851c80 {
struct C_851c80;
struct C_851c80_1;
struct C_851c80 {
    void f_851c80();
    void* m0;
    char _8[0x18];
    void* m20;
    char _28[0x38];
    C_851c80_1* m60;
    char _68[0x8];
    Owner* m70;
};
struct C_851c80_1 {
    void sub_0095d90();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b57608;
extern char data_1bc35c0;
void C_851c80::f_851c80() {
    m0 = &data_1bc35c0;
    m20 = &data_1b57608;
    Owner* x20_1 = m70;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_851c80_1* x0_1 = m60;
    m60 = nullptr;
    if (x0_1) {
        x0_1->sub_0095d90();
    }
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_851d10 {
struct C_851d10;
struct C_851d10_1;
struct C_851d10 {
    void f_851d10();
    char _0[0x20];
    void* m20;
    char _28[0x38];
    C_851d10_1* m60;
    char _68[0x8];
    Owner* m70;
};
struct C_851d10_1 {
    void sub_0095d90();
};
extern char data_1b57608;
void C_851d10::f_851d10() {
    Owner* x20_1 = m70;
    m20 = &data_1b57608;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_851d10_1* x0_1 = m60;
    m60 = nullptr;
    if (!x0_1) {
        return;
    }
    x0_1->sub_0095d90();
}
}

namespace at_851e20 {
struct C_851e20_0;
struct C_851e20_1;
struct C_851e20_2;
struct C_851e20_0 {
    void* m0;
    unsigned long m8;
};
struct C_851e20_1 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_851e20_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_16e1439;
extern char data_1b50000;
extern C_851e20_1 data_1ca1d70;
extern C_851e20_2 data_1cab240;
void f_851e20() {
    C_851e20_0 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1ca1d70.sub_009d3b0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16e1439;
    fr0.m8 = 19;
    data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
}
}

namespace at_851f40 {
struct C_851f40_1;
struct C_851f40;
struct C_851f40_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_851f40 {
    void sub_08311b0(void*);
    void f_851f40();
    void* m0;
    char _8[0x410];
    C_851f40_1 m418;
    char _438[0x1e8];
    Owner* m620;
};
extern char data_1bc33b8;
extern char data_1bc3420;
void C_851f40::f_851f40() {
    Owner* x20_1 = m620;
    m0 = &data_1bc3420;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_851f40_1* x21_1 = &m418;
    C_851f40_1* x22_1 = &(*(C_851f40_1*)((char*)this + 1560));
    do {
        x22_1 = x22_1 - 1;
        Owner* x20_2 = x22_1->m18;
        if (x20_2) {
            x20_2->__release_shared();
        }
        Owner* x20_3 = x22_1->m8;
        if (x20_3) {
            x20_3->__release_shared();
        }
    } while (x22_1 != x21_1);
    sub_08311b0(&data_1bc33b8);
}
}

namespace at_8524c0 {
struct C_8524c0_2;
struct C_8524c0;
struct C_8524c0_1;
struct C_8524c0_2 {
};
struct C_8524c0 {
    void f_8524c0();
    void* m0;
    void* m8;
    C_8524c0* m10;
    void* m18;
    C_8524c0_1* m20;
    void* m28;
    unsigned long m30;
    C_8524c0_2 m38;
};
struct C_8524c0_1 {
    void sub_08318d0() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1bc2a30;
extern char data_1bc2a78;
extern char data_1bc2ac0;
LOCAL void C_8524c0::f_8524c0() {
    m8 = &data_1bc2ac0;
    m0 = &data_1bc2a30;
    m10 = this;
    m20 = nullptr;
    m28 = nullptr;
    m18 = &m20;
    m30 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m20->sub_08318d0();
        m0 = &data_1bc2a78;
        m8 = &data_1bc2ac0;
        m10 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m38);
    cw.on = false;
}
}

namespace at_8545a0 {
struct C_8545a0_0 {
    C_8545a0_0() {}
    C_8545a0_0(const C_8545a0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16bf91b;
C_8545a0_0 f_8545a0() {
    C_8545a0_0 result;
    result.m0 = &data_16bf91b;
    result.m8 = 4;
    return result;
}
}

namespace at_854bf0 {
struct C_854bf0_2;
struct C_854bf0;
struct C_854bf0_1;
struct C_854bf0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_854bf0 {
    void sub_0861620();
    void f_854bf0() noexcept;
    char _0[0x28];
    C_854bf0_2 m28;
    char _30[0x50];
    unsigned char m80;
    char _81[0x377];
    unsigned char m3f8;
};
struct C_854bf0_1 {
    char _0[0x4e2];
    unsigned char m4e2;
    char _4e3[0x166];
    unsigned char m649;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_854bf0::f_854bf0() noexcept {
    sub_0861620();
    C_854bf0_1* x8_2 = (C_854bf0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x8_2->m4e2 = 0;
    x8_2->m649 = 1;
    m3f8 = 6;
    if (m80 == 0) {
        m80 = 1;
        itself(m28).v6();
    }
}
}

namespace at_854fd0 {
struct C_854fd0;
struct C_854fd0_1;
struct C_854fd0 {
    C_854fd0_1 f_854fd0(void* x1, unsigned p2);
    char _0[0x208];
    void* m208;
};
struct C_854fd0_1 {
    C_854fd0_1() {}
    C_854fd0_1(const C_854fd0_1&);
    unsigned long m0;
};
void sub_08def30(unsigned, void*, void*, unsigned);
C_854fd0_1 C_854fd0::f_854fd0(void* x1, unsigned p2) {
    unsigned long x0_2;
    void* x23_1;
    C_854fd0_1 result;
    x23_1 = m208;
    x0_2 = (unsigned long)::operator new(592);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_08def30((unsigned)x0_2, x23_1, x1, p2 & 1);
    cw.on = false;
    result.m0 = x0_2;
    return result;
}
}

namespace at_8580b0 {
struct Own;
struct C_8580b0_0;
struct C_8580b0_1;
struct C_8580b0_2;
struct C_8580b0_3;
struct C_8580b0_0 {
    C_8580b0_0() {}
    C_8580b0_0(const C_8580b0_0&);
    C_8580b0_2* m0;
    void* m8;
};
struct C_8580b0_1 {
    void sub_0e270b0(void*);
    C_8580b0_2* m0;
    void* m8;
};
struct C_8580b0_2 {
    void* m0;
};
struct C_8580b0_3 {
    void* m0;
    void* m8;
};
C_8580b0_0 f_8580b0(void* x0, C_8580b0_3* x1) {
    C_8580b0_0 result;
    C_8580b0_1 fr0;
    void* x8_1 = x1->m0;
    void* x21_1 = x1->m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x21_1))) {
        fr0.sub_0e270b0(x1->m0);
        C_8580b0_2* x8_4 = fr0.m0;
        if (x8_4) {
            x8_4 = (C_8580b0_2*)((char*)x8_4 + *(unsigned long*)((char*)x8_4->m0 - 48));
        }
        void* x9_5 = fr0.m8;
        result.m0 = x8_4;
        result.m8 = x9_5;
    } else {
        result.m0 = nullptr;
        result.m8 = nullptr;
    }
    return result;
}
}

namespace at_859af0 {
struct C_859af0;
struct C_859af0_1;
struct C_859af0 {
    void f_859af0();
    char _0[0x318];
    C_859af0_1* m318;
    Owner* m320;
};
struct C_859af0_1 {
    void sub_0fac040();
};
void C_859af0::f_859af0() {
    C_859af0_1* x8_1 = m318;
    Owner* x20_1 = m320;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m318->sub_0fac040();
    }
    m318 = nullptr;
    Owner* x20_2 = m320;
    m320 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_859bf0 {
struct C_859bf0;
struct C_859bf0_1;
struct C_859bf0_2;
struct C_859bf0_3;
struct C_859bf0_4;
struct C_859bf0_5;
struct C_859bf0_6;
struct C_859bf0 {
    void f_859bf0();
    char _0[0x338];
    C_859bf0_1* m338;
    Owner* m340;
    C_859bf0_2* m348;
    Owner* m350;
    C_859bf0_3* m358;
    Owner* m360;
    C_859bf0_4* m368;
    Owner* m370;
    C_859bf0_5* m378;
    Owner* m380;
    C_859bf0_6* m388;
    Owner* m390;
};
struct C_859bf0_1 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_859bf0_2 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_859bf0_3 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_859bf0_4 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_859bf0_5 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_859bf0_6 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
void C_859bf0::f_859bf0() {
    C_859bf0_1* x8_1 = m338;
    Owner* x20_1 = m340;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (x21_1) {
        m338->sub_0fac040();
    }
    m338 = nullptr;
    Owner* x20_2 = m340;
    m340 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_859bf0_2* x8_5 = m348;
    Owner* x20_3 = m350;
    if (x20_3) {
        x20_3->__add_shared();
    }
    bool x21_2 = x8_5 && (x8_5->m43 & 64) == 0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    if (x21_2) {
        m348->sub_0fac040();
    }
    m348 = nullptr;
    Owner* x20_4 = m350;
    m350 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    C_859bf0_3* x8_9 = m358;
    Owner* x20_5 = m360;
    if (x20_5) {
        x20_5->__add_shared();
    }
    bool x21_3 = x8_9 && (x8_9->m43 & 64) == 0;
    if (x20_5) {
        x20_5->__release_shared();
    }
    if (x21_3) {
        m358->sub_0fac040();
    }
    m358 = nullptr;
    Owner* x20_6 = m360;
    m360 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    C_859bf0_4* x8_13 = m368;
    Owner* x20_7 = m370;
    if (x20_7) {
        x20_7->__add_shared();
    }
    bool x21_4 = x8_13 && (x8_13->m43 & 64) == 0;
    if (x20_7) {
        x20_7->__release_shared();
    }
    if (x21_4) {
        m368->sub_0fac040();
    }
    m368 = nullptr;
    Owner* x20_8 = m370;
    m370 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    C_859bf0_5* x8_17 = m378;
    Owner* x20_9 = m380;
    if (x20_9) {
        x20_9->__add_shared();
    }
    bool x21_5 = x8_17 && (x8_17->m43 & 64) == 0;
    if (x20_9) {
        x20_9->__release_shared();
    }
    if (x21_5) {
        m378->sub_0fac040();
    }
    m378 = nullptr;
    Owner* x20_10 = m380;
    m380 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    C_859bf0_6* x8_21 = m388;
    Owner* x20_11 = m390;
    if (x20_11) {
        x20_11->__add_shared();
    }
    bool x21_6 = x8_21 && (x8_21->m43 & 64) == 0;
    if (x20_11) {
        x20_11->__release_shared();
    }
    if (x21_6) {
        m388->sub_0fac040();
    }
    m388 = nullptr;
    Owner* x20_12 = m390;
    m390 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
}
}

namespace at_85a0d0 {
struct C_85a0d0;
struct C_85a0d0_1;
struct C_85a0d0 {
    void f_85a0d0();
    char _0[0x3a8];
    C_85a0d0_1* m3a8;
    Owner* m3b0;
};
struct C_85a0d0_1 {
    void sub_0fac040();
};
void C_85a0d0::f_85a0d0() {
    C_85a0d0_1* x8_1 = m3a8;
    Owner* x20_1 = m3b0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m3a8->sub_0fac040();
    }
    m3a8 = nullptr;
    Owner* x20_2 = m3b0;
    m3b0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_85a1d0 {
struct C_85a1d0;
struct C_85a1d0_1;
struct C_85a1d0 {
    void f_85a1d0();
    char _0[0x3b8];
    C_85a1d0_1* m3b8;
    Owner* m3c0;
};
struct C_85a1d0_1 {
    void sub_0fac040();
};
void C_85a1d0::f_85a1d0() {
    C_85a1d0_1* x8_1 = m3b8;
    Owner* x20_1 = m3c0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m3b8->sub_0fac040();
    }
    m3b8 = nullptr;
    Owner* x20_2 = m3c0;
    m3c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_85a2d0 {
struct C_85a2d0;
struct C_85a2d0_1;
struct C_85a2d0_2;
struct C_85a2d0_3;
struct C_85a2d0_4;
struct C_85a2d0 {
    void f_85a2d0();
    char _0[0x178];
    void* m178;
    char _180[0x218];
    C_85a2d0_1* m398;
    C_85a2d0_2* m3a0;
};
struct C_85a2d0_1 {
    void sub_0fac040();
    char _0[0x43];
    unsigned char m43;
};
struct C_85a2d0_2 {
    void sub_08316a0();
};
struct C_85a2d0_3 {
    char _0[0x100];
    C_85a2d0_4* m100;
};
struct C_85a2d0_4 {
    char _0[0x20];
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned char m2c;
};
extern __attribute__((aligned(8))) C_85a2d0_3 data_1cc1080;
LOCAL void C_85a2d0::f_85a2d0() {
    C_85a2d0_1* x8_1 = m398;
    C_85a2d0_2* x20_1 = m3a0;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    if (x21_1) {
        if (m178) {
            data_1cc1080.m100->m28 = 0;
            data_1cc1080.m100->m24 = 0;
            data_1cc1080.m100->m20 = 0;
            data_1cc1080.m100->m2c = 0;
        }
        m398->sub_0fac040();
    }
    m398 = nullptr;
    C_85a2d0_2* x0_1 = m3a0;
    m3a0 = nullptr;
    x0_1->sub_08316a0();
}
}

namespace at_85a3c0 {
struct C_85a3c0;
struct C_85a3c0_1;
struct C_85a3c0 {
    void f_85a3c0();
    char _0[0x328];
    C_85a3c0_1* m328;
    Owner* m330;
};
struct C_85a3c0_1 {
    void sub_0fac040();
};
void C_85a3c0::f_85a3c0() {
    C_85a3c0_1* x8_1 = m328;
    Owner* x20_1 = m330;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m328->sub_0fac040();
    }
    m328 = nullptr;
    Owner* x20_2 = m330;
    m330 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_85a520 {
struct C_85a520;
struct C_85a520_1;
struct C_85a520 {
    void f_85a520(C_85a520_1* x1);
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
    C_85a520_1* m50;
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
struct C_85a520_1 {
    char _0[0x103];
    unsigned char m103;
    char _104[0x4];
    unsigned long m108;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1bc3b18;
extern char data_1bc3b58;
extern char data_1bc3b88;
extern char data_1bc3bd0;
void C_85a520::f_85a520(C_85a520_1* x1) {
    unsigned long x24_1;
    unsigned long x8_7;
    m58 = ((char*)&data_1bc3b88 + 40);
    m0 = &data_1bc3b88;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    m0 = &data_1bc3b18;
    m58 = ((char*)&data_1bc3b18 + 40);
    x24_1 = x1->m108;
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bc3b58);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(&m8);
    c6.on = false;
    }
    m48 = 1;
    x8_7 = (unsigned long)((unsigned long)((char*)x1 + x24_1));
    x1->m103 = 0;
    m50 = x1;
    m28 = &x1->m103;
    m30 = x8_7;
    m38 = x8_7;
    m40 = &x1->m103;
    m8 = &data_1bc3bd0;
    m18 = x8_7;
    m20 = x8_7;
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bc3b58);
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

namespace at_85a920 {
struct C_85a920_1;
struct C_85a920;
struct C_85a920_1 {
};
struct C_85a920 {
    void f_85a920() noexcept;
    void* m0;
    C_85a920_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1bc3b18;
extern char data_1bc3b58;
void C_85a920::f_85a920() noexcept {
    m0 = &data_1bc3b18;
    m58 = ((char*)&data_1bc3b18 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bc3b58);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1bc3b58);
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)this + 88)));
}
}

namespace at_85b410 {
struct C_85b410_2;
struct C_85b410_0;
struct C_85b410_3;
struct C_85b410_1;
struct C_85b410_2 {
    void sub_085af90(void*);
};
struct C_85b410_0 {
    void* m0;
    C_85b410_2 m8;
};
struct C_85b410_3 {
};
struct C_85b410_1 {
    char _0[0x8];
    C_85b410_3 m8;
};
extern char data_1bc3a60;
void* f_85b410(C_85b410_1* x0) {
    C_85b410_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_85b410_0*)::operator new(32);
    x0_2->m0 = &data_1bc3a60;
    cw.on = true;
    x0_2->m8.sub_085af90(&x0->m8);
    cw.on = false;
    return x0_2;
}
}

namespace at_85b470 {
struct C_85b470_2;
struct C_85b470_0;
struct C_85b470_3;
struct C_85b470_1;
struct C_85b470_2 {
};
struct C_85b470_0 {
    char _0[0x8];
    C_85b470_2 m8;
};
struct C_85b470_3 {
    void sub_085af90(void*);
};
struct C_85b470_1 {
    void* m0;
    C_85b470_3 m8;
};
extern char data_1bc3a60;
void f_85b470(C_85b470_0* x0, C_85b470_1* x1) {
    x1->m0 = &data_1bc3a60;
    x1->m8.sub_085af90(&x0->m8);
}
}

namespace at_85b490 {
struct C_85b490;
struct C_85b490_1;
struct C_85b490_2;
struct C_85b490 {
    void f_85b490();
    char _0[0x8];
    C_85b490_1* m8;
    C_85b490_1* m10;
};
struct C_85b490_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_85b490_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_85b490::f_85b490() {
    C_85b490_1* x0_7;
    Owner* x20_1;
    C_85b490_2* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    C_85b490_1* x21_1;
    C_85b490_1* x22_1;
    C_85b490_1* x23_1;
    C_85b490_1* x23_2;
    x21_1 = m8;
    if (!x21_1) {
        goto L85b548;
    }
n1:;
    x23_1 = m10;
    x0_7 = x21_1;
    if (x23_1 == x21_1) {
        goto L85b5cc;
    }
n2:;
    x20_1 = x23_1[-1].m18;
    if (x20_1) {
        goto n10;
    }
L85b4c8:;
    x20_2 = (C_85b490_2*)x23_1[-1].m8;
    x22_1 = x23_1 - 1;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n11;
    }
L85b4d4:;
    if (x22_1 == x21_1) {
        goto L85b5c8;
    }
L85b4dc:;
    x20_3 = x22_1[-1].m18;
    if (x20_3) {
        goto n9;
    }
L85b4e4:;
    x20_4 = x22_1[-1].m8;
    x23_2 = x22_1 - 1;
    if (x20_4) {
        goto n13;
    }
L85b4f0:;
    x22_1 = x23_2;
    if (x23_2 == x21_1) {
        goto L85b5c8;
    }
    goto L85b4dc;
n9:;
    x20_3->__release_shared();
    goto L85b4e4;
L85b548:;
    return;
n10:;
    x20_1->__release_shared();
    goto L85b4c8;
n11:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x22_1 != x21_1) {
        goto L85b4dc;
    }
L85b5c8:;
    x0_7 = m8;
L85b5cc:;
    m10 = x21_1;
    ::operator delete(x0_7);
    return;
n13:;
    x20_4->__release_shared();
    goto L85b4f0;
}
}

namespace at_85b610 {
struct C_85b610;
struct C_85b610_1;
struct C_85b610_2;
struct C_85b610 {
    void f_85b610();
    char _0[0x8];
    C_85b610_1* m8;
    C_85b610_1* m10;
};
struct C_85b610_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_85b610_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_85b610::f_85b610() {
    C_85b610_1* x0_7;
    Owner* x20_1;
    C_85b610_2* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    C_85b610_1* x21_1;
    C_85b610_1* x22_1;
    C_85b610_1* x23_1;
    C_85b610_1* x23_2;
    x21_1 = m8;
    if (!x21_1) {
        goto L85b740;
    }
n1:;
    x23_1 = m10;
    x0_7 = x21_1;
    if (x23_1 == x21_1) {
        goto L85b738;
    }
n2:;
    x20_1 = x23_1[-1].m18;
    if (x20_1) {
        goto n10;
    }
L85b648:;
    x20_2 = (C_85b610_2*)x23_1[-1].m8;
    x22_1 = x23_1 - 1;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n11;
    }
L85b654:;
    if (x22_1 == x21_1) {
        goto L85b734;
    }
L85b65c:;
    x20_3 = x22_1[-1].m18;
    if (x20_3) {
        goto n9;
    }
L85b664:;
    x20_4 = x22_1[-1].m8;
    x23_2 = x22_1 - 1;
    if (x20_4) {
        goto n13;
    }
L85b670:;
    x22_1 = x23_2;
    if (x23_2 == x21_1) {
        goto L85b734;
    }
    goto L85b65c;
n9:;
    x20_3->__release_shared();
    goto L85b664;
n10:;
    x20_1->__release_shared();
    goto L85b648;
n11:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x22_1 != x21_1) {
        goto L85b65c;
    }
L85b734:;
    x0_7 = m8;
L85b738:;
    m10 = x21_1;
    ::operator delete(x0_7);
L85b740:;
    ::operator delete(this);
    return;
n13:;
    x20_4->__release_shared();
    goto L85b670;
}
}

namespace at_85b780 {
struct C_85b780;
struct C_85b780_1;
struct C_85b780 {
    void f_85b780();
    char _0[0x8];
    C_85b780_1* m8;
    void* m10;
};
struct C_85b780_1 {
    void sub_085b790(void*);
};
void C_85b780::f_85b780() {
    m8->sub_085b790(m10);
}
}

namespace at_85bb70 {
struct C_85bb70;
struct C_85bb70_1;
struct C_85bb70 {
    void f_85bb70();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_85bb70_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_85bb70_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1bc3aa8;
void C_85bb70::f_85bb70() {
    m0 = &data_1bc3aa8;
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

namespace at_85bd00 {
struct C_85bd00;
struct C_85bd00_1;
struct C_85bd00_2;
struct C_85bd00_3;
struct C_85bd00_4;
struct C_85bd00 {
    void f_85bd00(C_85bd00_2* x1);
    C_85bd00_1* m0;
    Owner* m8;
};
struct C_85bd00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
};
struct C_85bd00_2 {
    C_85bd00_1* m0;
    Owner* m8;
};
struct C_85bd00_3 {
    unsigned char m0;
};
struct C_85bd00_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b523a8;
extern C_85bd00_3 data_1cb27d0;
extern C_85bd00_4 data_1cb27d8;
void C_85bd00::f_85bd00(C_85bd00_2* x1) {
    C_85bd00_1* x21_1;
    Owner* x8_6;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cb27d0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb27d0) != 0) {
        goto n5;
    }
L85bd2c:;
    if (!x21_1) {
        goto L85bda0;
    }
L85bd30:;
    if (!(x21_1->v5(&data_1cb27d8) >> 0 & 1)) {
        goto L85bda0;
    }
n3:;
    x8_6 = x1->m8;
    m0 = x21_1;
    m8 = x8_6;
    if (!x8_6) {
        goto L85bda4;
    }
n4:;
    x8_6->__add_shared();
    goto L85bda4;
n5:;
    data_1cb27d8.m0 = &data_1b523a8;
    __cxa_guard_release(&data_1cb27d0);
    if (x21_1) {
        goto L85bd30;
    }
L85bda0:;
    m0 = nullptr;
    m8 = nullptr;
L85bda4:;
}
}

namespace at_85c200 {
struct C_85c200;
struct C_85c200_1;
struct C_85c200_2;
struct C_85c200 {
    unsigned f_85c200();
    char _0[0x30];
    C_85c200_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_85c200_2* m48;
};
struct C_85c200_1 {
    unsigned char m0;
};
struct C_85c200_2 {
    char _0[0x108];
    void* m108;
};
unsigned C_85c200::f_85c200() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_85c200_1* x8_3 = m30;
    C_85c200_2* x9_1 = m48;
    x9_1->m108 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_85c230 {
struct C_85c230_0;
struct C_85c230_1;
struct C_85c230_2;
struct C_85c230_0 {
    char _0[0x108];
    void* m108;
};
struct C_85c230_1 {
    C_85c230_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_85c230_0* m48;
};
struct C_85c230_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_85c230(C_85c230_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_85c230_0* x9_1 = x0->m48;
    x9_1->m108 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_85d980 {
struct C_85d980_3;
struct C_85d980;
struct C_85d980_1;
struct C_85d980_2;
struct C_85d980_4;
struct C_85d980_5;
struct C_85d980_6;
struct C_85d980_7;
struct C_85d980_8;
struct C_85d980_9;
struct C_85d980_10;
struct C_85d980_11;
struct C_85d980_12;
struct C_85d980_3 {
    unsigned char m0;
};
struct C_85d980 {
    void f_85d980();
    char _0[0x88];
    C_85d980_3 m88;
    char _89[0x3f];
    void* mc8;
    char _d0[0x138];
    C_85d980_1* m208;
};
struct C_85d980_1 {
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
    virtual unsigned v11();
};
struct C_85d980_2 {
    unsigned sub_0f9dd40(void*, void*);
    void* m0;
    void* m8;
};
struct C_85d980_4 {
    char _0[0x4b8];
    void* m4b8;
    Owner* m4c0;
};
struct C_85d980_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_85d980_6 {
    unsigned char m0;
};
struct C_85d980_7 {
    unsigned char m0;
};
struct C_85d980_8 {
    void* m0;
    unsigned long m8;
};
struct C_85d980_9 {
    void sub_0d53c20(void*);
    char _0[0x8];
    C_85d980_5* m8;
};
struct C_85d980_10 {
    C_85d980_12* m0;
};
struct C_85d980_11 {
    C_85d980_2* m0;
};
struct C_85d980_12 {
    char _0[0x9d];
    unsigned char m9d;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_85d980_6 data_16c629d;
extern char data_16c62a7;
extern C_85d980_7 data_16d3dc1;
extern char data_16d3dca;
extern char data_16e4b72;
extern __attribute__((aligned(8))) C_85d980_10 data_1cc1368;
extern __attribute__((aligned(8))) C_85d980_11 data_1cc3b88;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_85d980::f_85d980() {
    C_85d980_1* x0_1;
    C_85d980_2* x0_3;
    C_85d980_3* x10_1;
    unsigned x11_3;
    unsigned x12_1;
    unsigned x12_2;
    unsigned x13_1;
    C_85d980_4* x19_3;
    Owner* x19_4;
    void* x1_2;
    C_85d980_5* x20_3;
    C_85d980_6* x8_11;
    unsigned long x8_4;
    void* x9_1;
    C_85d980_7* x9_3;
    C_85d980_3* x9_4;
    C_85d980_8 fr10;
    C_85d980_9 fr0;
    x0_1 = m208;
    if (!(x0_1->v11() >> 0 & 1)) {
        goto L85d9fc;
    }
n1:;
    x8_4 = data_1cc1368.m0->m9d;
    x9_1 = mc8;
    if ((unsigned)x8_4 == 1 && (unsigned long)x9_1 == 10) {
        goto L85da54;
    }
n2:;
    if ((unsigned long)x9_1 != 9) {
        goto L85d9f8;
    }
n3:;
    x9_3 = &data_16d3dc1;
    x10_1 = &m88;
L85d9e0:;
    if (x9_3 >= (__typeof__(x9_3))&data_16d3dca) {
        goto L85da0c;
    }
n4:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto L85d9e0;
    }
L85d9f8:;
    if ((unsigned)x8_4 != 0) {
        goto L85da80;
    }
L85d9fc:;
    return;
L85da0c:;
    if ((unsigned)x8_4 != 2) {
        goto L85d9fc;
    }
n7:;
    x0_3 = data_1cc3b88.m0;
    if (!x0_3) {
        goto L85db30;
    }
L85da20:;
    fr10.m0 = &data_16e4b72;
    fr10.m8 = 18;
    if (!(x0_3->sub_0f9dd40(&fr10, nullptr) >> 0 & 1) && data_1cc1368.m0->m9d != 0) {
        goto L85da80;
    }
    goto L85d9fc;
L85da54:;
    x8_11 = &data_16c629d;
    x9_4 = &m88;
L85da68:;
    if (x8_11 >= (__typeof__(x8_11))&data_16c62a7) {
        goto L85d9fc;
    }
n11:;
    x11_3 = x9_4->m0;
    x9_4 = x9_4 + 1;
    x12_2 = x8_11->m0;
    x8_11 = x8_11 + 1;
    if (x11_3 == x12_2) {
        goto L85da68;
    }
L85da80:;
    x19_3 = (C_85d980_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x1_2 = x19_3->m4b8;
    x19_4 = x19_3->m4c0;
    if (!x19_4) {
        goto L85daac;
    }
n14:;
    x19_4->__add_shared();
L85daac:;
    if (!x1_2) {
        goto L85dac0;
    }
n15:;
    {
    auto c11_ = [&]() INLINE {
        if (x19_4) {
            x19_4->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr0.sub_0d53c20(x1_2);
    c11.on = false;
    }
    x20_3 = fr0.m8;
    if (x20_3 && !__atomic_fetch_sub((unsigned long*)((char*)x20_3 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n19;
    }
L85dac0:;
    if (!x19_4) {
        goto L85d9fc;
    }
L85dac4:;
    x19_4->__release_shared();
    goto L85d9fc;
n19:;
    x20_3->v2();
    ((Owner*)x20_3)->__release_weak();
    if (x19_4) {
        goto L85dac4;
    }
    goto L85d9fc;
L85db30:;
    x0_3 = (C_85d980_2*)::operator new(16);
    x0_3->m0 = nullptr;
    x0_3->m8 = nullptr;
    data_1cc3b88.m0 = x0_3;
    goto L85da20;
}
}

namespace at_85f2b0 {
struct C_85f2b0_2;
struct C_85f2b0;
struct C_85f2b0_1;
struct C_85f2b0_2 {
};
struct C_85f2b0 {
    void f_85f2b0(void* x1);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_85f2b0_1* m30;
    void* m38;
    unsigned long m40;
    C_85f2b0_2 m48;
    char _49[0x1f];
    unsigned char m68;
};
struct C_85f2b0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bc3ca8;
void C_85f2b0::f_85f2b0(void* x1) {
    void* x0_1;
    m0 = &data_1bc3ca8;
    m8 = x1;
    m18 = &data_1b59698;
    m10 = &data_1b59608;
    m20 = &m10;
    m30 = nullptr;
    m38 = nullptr;
    m28 = &m30;
    m40 = 0x100000001ul;
    x0_1 = &m48;
    auto cw_ = [&]() INLINE {
        m30->sub_00b0b60();
        m10 = &data_1b59650;
        m18 = &data_1b59698;
        m20 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(x0_1);
    cw.on = false;
    m10 = &data_1b596b0;
    m68 = 0;
}
}

namespace at_85f360 {
struct C_85f360;
struct C_85f360_1;
struct C_85f360 {
    void f_85f360();
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    C_85f360_1* m30;
    char _38[0x10];
    std::__1::recursive_mutex m48;
};
struct C_85f360_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3ca8;
void C_85f360::f_85f360() {
    m0 = &data_1bc3ca8;
    m10 = &data_1b59608;
    m48.~recursive_mutex();
    m30->sub_00b0b60();
    m10 = &data_1b59650;
    m18 = &data_1b59698;
    m20 = nullptr;
}
}

namespace at_85f4a0 {
struct C_85f4a0;
struct C_85f4a0_1;
struct C_85f4a0 {
    void f_85f4a0();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_85f4a0_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_85f4a0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3c50;
extern char data_1bc3ca8;
void C_85f4a0::f_85f4a0() {
    m0 = &data_1bc3c50;
    m18 = &data_1bc3ca8;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_85f510 {
struct C_85f510;
struct C_85f510_1;
struct C_85f510 {
    void f_85f510();
    void* m0;
    char _8[0x10];
    void* m18;
    char _20[0x8];
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_85f510_1* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
};
struct C_85f510_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bc3c50;
extern char data_1bc3ca8;
void C_85f510::f_85f510() {
    m0 = &data_1bc3c50;
    m18 = &data_1bc3ca8;
    m28 = &data_1b59608;
    m60.~recursive_mutex();
    m48->sub_00b0b60();
    m28 = &data_1b59650;
    m30 = &data_1b59698;
    m38 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_85f5b0 {
struct C_85f5b0_0 {
    virtual void v0();
    virtual void v1();
};
void f_85f5b0(C_85f5b0_0* x0) {
    if (x0) {
        x0->v1();
        return;
    }
}
}

}
// family 0x0851bf0 _ZN3per9at_851bf08C_851bf08f_851bf0Ev
// family 0x0851c80 _ZN3per9at_851c808C_851c808f_851c80Ev
// family 0x0851d10 _ZN3per9at_851d108C_851d108f_851d10Ev
// family 0x0851e20 _ZN3per9at_851e208f_851e20Ev
// family 0x0851f40 _ZN3per9at_851f408C_851f408f_851f40Ev
// family 0x08524c0 _ZN3per9at_8524c08C_8524c08f_8524c0Ev
// family 0x08545a0 _ZN3per9at_8545a08f_8545a0Ev
// family 0x0854bf0 _ZN3per9at_854bf08C_854bf08f_854bf0Ev
// family 0x0854fd0 _ZN3per9at_854fd08C_854fd08f_854fd0EPvj
// family 0x08580b0 _ZN3per9at_8580b08f_8580b0EPvPNS0_10C_8580b0_3E
// family 0x0859af0 _ZN3per9at_859af08C_859af08f_859af0Ev
// family 0x0859bf0 _ZN3per9at_859bf08C_859bf08f_859bf0Ev
// family 0x085a0d0 _ZN3per9at_85a0d08C_85a0d08f_85a0d0Ev
// family 0x085a1d0 _ZN3per9at_85a1d08C_85a1d08f_85a1d0Ev
// family 0x085a2d0 _ZN3per9at_85a2d08C_85a2d08f_85a2d0Ev
// family 0x085a3c0 _ZN3per9at_85a3c08C_85a3c08f_85a3c0Ev
// family 0x085a520 _ZN3per9at_85a5208C_85a5208f_85a520EPNS0_10C_85a520_1E
// family 0x085a920 _ZN3per9at_85a9208C_85a9208f_85a920Ev
// family 0x085b410 _ZN3per9at_85b4108f_85b410EPNS0_10C_85b410_1E
// family 0x085b470 _ZN3per9at_85b4708f_85b470EPNS0_10C_85b470_0EPNS0_10C_85b470_1E
// family 0x085b490 _ZN3per9at_85b4908C_85b4908f_85b490Ev
// family 0x085b610 _ZN3per9at_85b6108C_85b6108f_85b610Ev
// family 0x085b780 _ZN3per9at_85b7808C_85b7808f_85b780Ev
// family 0x085bb70 _ZN3per9at_85bb708C_85bb708f_85bb70Ev
// family 0x085bd00 _ZN3per9at_85bd008C_85bd008f_85bd00EPNS0_10C_85bd00_2E
// family 0x085c200 _ZN3per9at_85c2008C_85c2008f_85c200Ev
// family 0x085c230 _ZN3per9at_85c2308f_85c230EPNS0_10C_85c230_1E
// family 0x085d980 _ZN3per9at_85d9808C_85d9808f_85d980Ev
// family 0x085f2b0 _ZN3per9at_85f2b08C_85f2b08f_85f2b0EPv
// family 0x085f360 _ZN3per9at_85f3608C_85f3608f_85f360Ev
// family 0x085f4a0 _ZN3per9at_85f4a08C_85f4a08f_85f4a0Ev
// family 0x085f510 _ZN3per9at_85f5108C_85f5108f_85f510Ev
// family 0x085f5b0 _ZN3per9at_85f5b08f_85f5b0EPNS0_10C_85f5b0_0E
