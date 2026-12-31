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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_aa19f0 {
struct C_aa19f0;
struct C_aa19f0_1;
struct C_aa19f0_2;
struct C_aa19f0_3;
struct C_aa19f0_4;
struct C_aa19f0 {
    void f_aa19f0();
    char _0[0x318];
    C_aa19f0_3* m318;
};
struct C_aa19f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_aa19f0_2 {
    void* m0;
    unsigned long m8;
};
struct C_aa19f0_3 {
    char _0[0x58];
    C_aa19f0_4* m58;
};
struct C_aa19f0_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16c0f14;
extern char data_16dc7b9;
void C_aa19f0::f_aa19f0() {
    C_aa19f0_1 fr10;
    C_aa19f0_2 fr0;
    C_aa19f0_3* x8_1 = m318;
    fr0.m0 = &data_16c0f14;
    fr0.m8 = 3;
    C_aa19f0_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_aa2040 {
struct C_aa2040;
struct C_aa2040_1;
struct C_aa2040_2;
struct C_aa2040 {
    bool f_aa2040(void* x1);
    C_aa2040_1* m0;
    Owner* m8;
};
struct C_aa2040_1 {
    bool sub_0cc4340(void*);
};
struct C_aa2040_2 {
    void sub_021cfc0();
};
bool C_aa2040::f_aa2040(void* x1) {
    C_aa2040_1* x0_3;
    C_aa2040_2* x19_1;
    bool x20_2;
    Owner* x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_aa2040_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    if (x0_3) {
        x20_2 = x0_3->sub_0cc4340(x1);
    } else {
        x20_2 = 0;
    }
    x19_1->sub_021cfc0();
    return x20_2;
}
}

namespace at_aa3160 {
struct C_aa3160;
struct C_aa3160_1;
struct C_aa3160 {
    void sub_001de40();
    void f_aa3160();
    char _0[0x410];
    void* m410;
    C_aa3160_1* m418;
    void* m420;
    Owner* m428;
};
struct C_aa3160_1 {
    void sub_0aa3e70();
};
void sub_0aa3e70(void*);
LOCAL void C_aa3160::f_aa3160() {
    Owner* x20_1 = m428;
    m420 = nullptr;
    m428 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_aa3160_1* x0_1 = m418;
    m410 = nullptr;
    m418 = nullptr;
    x0_1->sub_0aa3e70();
    sub_0aa3e70(nullptr);
    sub_001de40();
}
}

namespace at_aa3b40 {
struct C_aa3b40;
struct C_aa3b40_1;
struct C_aa3b40_3;
struct C_aa3b40_2;
struct C_aa3b40 {
    C_aa3b40_1 f_aa3b40();
    char _0[0x8];
    C_aa3b40_2* m8;
};
struct C_aa3b40_1 {
    C_aa3b40_1() {}
    C_aa3b40_1(const C_aa3b40_1&);
    void* m0;
};
struct C_aa3b40_3 {
    void sub_0aa3b90();
};
struct C_aa3b40_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_aa3b40_3 m2b0;
};
C_aa3b40_1 C_aa3b40::f_aa3b40() {
    C_aa3b40_1 result;
    C_aa3b40_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m2b0.sub_0aa3b90();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_aa3ee0 {
struct C_aa3ee0_2;
struct C_aa3ee0;
struct C_aa3ee0_1;
struct C_aa3ee0_2 {
    void sub_0aa3be0(unsigned);
};
struct C_aa3ee0 {
    void f_aa3ee0();
    char _0[0x250];
    C_aa3ee0_1* m250;
    char _258[0x58];
    C_aa3ee0_2 m2b0;
};
struct C_aa3ee0_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_aa3ee0::f_aa3ee0() {
    C_aa3ee0_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || x0_1->sub_0023490(nullptr) >> 0 & 1) {
        m2b0.sub_0aa3be0(1);
        return;
    }
}
}

namespace at_aa3f30 {
struct C_aa3f30 {
    void sub_0aa8220(unsigned);
    void f_aa3f30();
};
void C_aa3f30::f_aa3f30() {
    sub_0aa8220(0);
}
}

namespace at_aa3f40 {
struct C_aa3f40_1;
struct C_aa3f40;
struct C_aa3f40_2;
struct C_aa3f40_1 {
    void sub_0aa3be0(unsigned);
};
struct C_aa3f40 {
    void f_aa3f40();
    char _0[0x2b0];
    C_aa3f40_1 m2b0;
    char _2b1[0x16f];
    C_aa3f40_2* m420;
    char _428[0x8];
    unsigned char m430;
};
struct C_aa3f40_2 {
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
void C_aa3f40::f_aa3f40() {
    if (m430 == 2 || m420->v23(0) >> 0 & 1) {
        m2b0.sub_0aa3be0(2);
        return;
    }
}
}

namespace at_aa3fb0 {
struct C_aa3fb0;
struct C_aa3fb0_1;
struct C_aa3fb0 {
    void sub_0aa5ff0();
    void f_aa3fb0();
    char _0[0x420];
    C_aa3fb0_1* m420;
    char _428[0x8];
    unsigned char m430;
};
struct C_aa3fb0_1 {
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
void C_aa3fb0::f_aa3fb0() {
    if (m430 == 2 || m420->v23(0) >> 0 & 1) {
        sub_0aa5ff0();
        return;
    }
}
}

namespace at_aa4a90 {
struct C_aa4a90 {
    void sub_0aa4b70(unsigned long);
    void f_aa4a90(void* x1);
};
void sub_0aa4af0(unsigned, void*, void*);
extern char data_16d5b8d;
void C_aa4a90::f_aa4a90(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0aa4af0((unsigned)x0_2, x1, &data_16d5b8d);
    cw.on = false;
    sub_0aa4b70(x0_2);
}
}

namespace at_aa5ff0 {
struct C_aa5ff0_1;
struct C_aa5ff0;
struct C_aa5ff0_2;
struct C_aa5ff0_1 {
    void sub_0aa3be0(unsigned);
};
struct C_aa5ff0 {
    void f_aa5ff0();
    char _0[0x2b0];
    C_aa5ff0_1 m2b0;
    char _2b1[0x15f];
    C_aa5ff0_2* m410;
};
struct C_aa5ff0_2 {
    void sub_0aa6020();
};
void C_aa5ff0::f_aa5ff0() {
    m2b0.sub_0aa3be0(3);
    m410->sub_0aa6020();
}
}

namespace at_aa6020 {
struct C_aa6020;
struct C_aa6020_3;
struct C_aa6020_1;
struct C_aa6020_2;
struct C_aa6020 {
    void f_aa6020();
    char _0[0x2e0];
    C_aa6020_1* m2e0;
    C_aa6020_2* m2e8;
};
struct C_aa6020_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_aa6020_1 {
    char _0[0x8];
    C_aa6020_3 m8;
};
struct C_aa6020_2 {
    void sub_0aa6070();
};
void sub_0aa6070(void*);
LOCAL void C_aa6020::f_aa6020() {
    C_aa6020_1* x0_1 = m2e0;
    if (x0_1) {
        itself(x0_1->m8).v6();
    }
    m2e0 = nullptr;
    C_aa6020_2* x0_3 = m2e8;
    m2e8 = nullptr;
    x0_3->sub_0aa6070();
    sub_0aa6070(nullptr);
}
}

namespace at_aa6da0 {
struct C_aa6da0_2;
struct C_aa6da0;
struct C_aa6da0_1;
struct C_aa6da0_2 {
};
struct C_aa6da0 {
    void f_aa6da0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    C_aa6da0_1* m28;
    void* m30;
    unsigned long m38;
    C_aa6da0_2 m40;
    char _41[0x1f];
    unsigned char m60;
    char _61[0x7];
    void* m68;
};
struct C_aa6da0_1 {
    void sub_00b0b60() noexcept;
};
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b596b0;
extern char data_1bf5c28;
void C_aa6da0::f_aa6da0() {
    m0 = &data_1bf5c28;
    m10 = &data_1b59698;
    m68 = ((char*)&data_1bf5c28 + 88);
    m8 = &data_1b59608;
    m18 = &m8;
    m28 = nullptr;
    m30 = nullptr;
    m20 = &m28;
    m38 = 0x100000001ul;
    auto cw_ = [&]() INLINE {
        m28->sub_00b0b60();
        m8 = &data_1b59650;
        m10 = &data_1b59698;
        m18 = nullptr;
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt3__115recursive_mutexC1Ev(&m40);
    cw.on = false;
    m8 = &data_1b596b0;
    m60 = 0;
}
}

namespace at_aa6fa0 {
struct C_aa6fa0;
struct C_aa6fa0_3;
struct C_aa6fa0_1;
struct C_aa6fa0_2;
struct C_aa6fa0 {
    void f_aa6fa0();
    C_aa6fa0_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_aa6fa0_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    void* m68;
};
struct C_aa6fa0_3 {
};
struct C_aa6fa0_1 {
    char _0[0x58];
    C_aa6fa0_3 m58;
};
struct C_aa6fa0_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_aa6fa0_1 data_1bf5c28;
void C_aa6fa0::f_aa6fa0() {
    m68 = &data_1bf5c28.m58;
    m0 = &data_1bf5c28;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_aa7bf0 {
struct C_aa7bf0;
struct C_aa7bf0_3;
struct C_aa7bf0_1;
struct C_aa7bf0_2;
struct C_aa7bf0 {
    void sub_0aa7d10(void*);
    void f_aa7bf0(void* x1, unsigned p2, float s0, float s1, float s2, float s3);
};
struct C_aa7bf0_3 {
};
struct C_aa7bf0_1 {
    void* m0;
    char _8[0x140];
    void* m148;
    void* m150;
    void* m158;
    void* m160;
    C_aa7bf0_2* m168;
    void* m170;
    unsigned long m178;
    C_aa7bf0_3 m180;
    char _181[0x1f];
    unsigned char m1a0;
    char _1a1[0x3];
    float m1a4;
    float m1a8;
    float m1ac;
    float m1b0;
    unsigned m1b4;
    unsigned m1b8;
    unsigned m1bc;
    unsigned m1c0;
    unsigned char m1c4;
};
struct C_aa7bf0_2 {
    void sub_00e8ff0() noexcept;
};
void sub_00a9270(void*) noexcept;
void sub_0fb5670(unsigned, void*);
void lib__ZNSt3__115recursive_mutexC1Ev(void*) __asm__("_ZNSt3__115recursive_mutexC1Ev");
extern char data_1b5bc70;
extern char data_1b5bd10;
extern char data_1b5bd28;
extern char data_1b5bd70;
extern char data_1c07c98;
void C_aa7bf0::f_aa7bf0(void* x1, unsigned p2, float s0, float s1, float s2, float s3) {
    C_aa7bf0_1* x0_2;
    x0_2 = (C_aa7bf0_1*)::operator new(464);
    {
    auto c5_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0fb5670((unsigned)(unsigned long)x0_2, x1);
    c5.on = false;
    }
    x0_2->m0 = &data_1b5bc70;
    x0_2->m150 = &data_1b5bd10;
    x0_2->m148 = &data_1b5bd28;
    x0_2->m158 = &x0_2->m148;
    x0_2->m160 = &x0_2->m168;
    x0_2->m168 = nullptr;
    x0_2->m170 = nullptr;
    x0_2->m178 = 1;
    {
    auto c6_ = [&]() INLINE {
        x0_2->m168->sub_00e8ff0();
        x0_2->m148 = &data_1b5bd70;
        x0_2->m150 = &data_1b5bd10;
        x0_2->m158 = nullptr;
        sub_00a9270(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(c6_)> c6{c6_, true};
    lib__ZNSt3__115recursive_mutexC1Ev(&x0_2->m180);
    c6.on = false;
    }
    x0_2->m1a0 = p2;
    x0_2->m1a4 = s1;
    x0_2->m1a8 = s3;
    x0_2->m1ac = s0;
    x0_2->m1b0 = s2;
    x0_2->m1b4 = 2139095040;
    x0_2->m1b8 = 2139095040;
    x0_2->m1bc = 2139095040;
    x0_2->m1c0 = 0;
    x0_2->m1c4 = 0;
    x0_2->m0 = &data_1c07c98;
    sub_0aa7d10(x0_2);
}
}

namespace at_aa81c0 {
struct C_aa81c0 {
    void sub_0aa4b70(unsigned long);
    void f_aa81c0(void* x1);
};
void sub_0aa4af0(unsigned, void*, void*);
extern char data_16c29c3;
void C_aa81c0::f_aa81c0(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(752);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0aa4af0((unsigned)x0_2, x1, &data_16c29c3);
    cw.on = false;
    sub_0aa4b70(x0_2);
}
}

namespace at_aa9600 {
struct C_aa9600 {
    void sub_001de40() noexcept;
    void sub_0aaa120(unsigned);
    void f_aa9600() noexcept;
};
void C_aa9600::f_aa9600() noexcept {
    sub_0aaa120(2);
    sub_001de40();
}
}

namespace at_aa9ac0 {
struct C_aa9ac0_4;
struct C_aa9ac0_3;
struct C_aa9ac0;
struct C_aa9ac0_1;
struct C_aa9ac0_2;
struct C_aa9ac0_4 {
    void sub_0aa9b20(unsigned);
};
struct C_aa9ac0_3 {
};
struct C_aa9ac0 {
    void f_aa9ac0();
    char _0[0x80];
    C_aa9ac0_1* m80;
    char _88[0x1c8];
    C_aa9ac0_2* m250;
    char _258[0x8];
    C_aa9ac0_3 m260;
    char _261[0x7f];
    C_aa9ac0_4 m2e0;
};
struct C_aa9ac0_1 {
    void sub_0fb68e0(void*);
};
struct C_aa9ac0_2 {
    unsigned sub_0023490(void*);
};
void C_aa9ac0::f_aa9ac0() {
    C_aa9ac0_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m2e0.sub_0aa9b20(m250->sub_0023490(nullptr) & 1);
}
}

namespace at_aaa120 {
struct C_aaa120_0;
struct C_aaa120_1;
struct C_aaa120_2;
struct C_aaa120_3;
struct C_aaa120_4;
struct C_aaa120_5;
struct C_aaa120_6;
struct C_aaa120_0 {
    char _0[0x208];
    C_aaa120_1* m208;
};
struct C_aaa120_1 {
    char _0[0x228];
    void* m228;
};
struct C_aaa120_2 {
    unsigned short m0;
    char _2[0x2];
};
struct C_aaa120_3 {
    unsigned short m0;
    char _2[0x2];
};
struct C_aaa120_4 {
    C_aaa120_0* m0;
    Owner* m8;
};
struct C_aaa120_5 {
    unsigned short m0;
    char _2[0x2];
};
struct C_aaa120_6 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001b730(void*, void*);
void sub_001bcf0();
bool sub_08e8520(void*, void*, void*, void*, void*);
void sub_08e9a70(void*, unsigned, unsigned, unsigned, unsigned);
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_aaa120(void* x0, unsigned p1) {
    bool x0_3;
    Owner* x19_2;
    unsigned x20_2;
    void* x21_2;
    unsigned x22_2;
    unsigned x23_1;
    C_aaa120_0* x8_1;
    C_aaa120_1* x8_2;
    unsigned short fre4_; C_aaa120_2& fre4 = *(C_aaa120_2*)&fre4_;
    unsigned short fre0_; C_aaa120_3& fre0 = *(C_aaa120_3*)&fre0_;
    C_aaa120_4 fr10;
    unsigned short frc_; C_aaa120_5& frc = *(C_aaa120_5*)&frc_;
    sub_001b730(&fr10, ((C_aaa120_6*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_1 = fr10.m0;
    if (x8_1) {
        x8_2 = x8_1->m208;
        if (x8_2) {
            x21_2 = x8_2->m228;
            if (x21_2) {
                fre4.m0 = 0;
                fre0.m0 = 0;
                frc.m0 = 0;
                auto cw_ = [&]() INLINE {
                    Owner* x20_3e = fr10.m8;
                    if (x20_3e) {
                        x20_3e->__release_shared();
                    }
                };
                Guard<decltype(cw_)> cw{cw_, false};
                cw.on = true;
                x0_3 = sub_08e8520(x21_2, &fre4, &fre0, &frc, ((char*)x0 + 608));
                cw.on = false;
                if (x0_3) {
                    x20_2 = fre4.m0;
                    x23_1 = fre0.m0;
                    x22_2 = frc.m0;
                    cw.on = true;
                    sub_08e9a70(x21_2, x20_2, x23_1, x22_2, p1);
                    cw.on = false;
                    cw.on = true;
                    sub_08e9a70(x21_2, x20_2, x23_1 - 1, x22_2, p1);
                    cw.on = false;
                    cw.on = true;
                    sub_08e9a70(x21_2, x20_2, x23_1 + 1, x22_2, p1);
                    cw.on = false;
                }
            }
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_aaa2f0 {
struct C_aaa2f0;
struct C_aaa2f0_1;
struct C_aaa2f0_2;
struct C_aaa2f0 {
    void sub_0aaa120(unsigned) noexcept;
    void f_aaa2f0() noexcept;
    char _0[0x2a8];
    C_aaa2f0_1* m2a8;
    char _2b0[0x8];
    C_aaa2f0_2* m2b8;
};
struct C_aaa2f0_1 {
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
struct C_aaa2f0_2 {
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
void C_aaa2f0::f_aaa2f0() noexcept {
    C_aaa2f0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m2b8->v21(0);
    sub_0aaa120(2);
}
}

namespace at_aaa360 {
struct C_aaa360_2;
struct C_aaa360;
struct C_aaa360_1;
struct C_aaa360_2 {
    void sub_0aa9b20(unsigned);
};
struct C_aaa360 {
    void f_aaa360();
    char _0[0x250];
    C_aaa360_1* m250;
    char _258[0x88];
    C_aaa360_2 m2e0;
};
struct C_aaa360_1 {
    unsigned sub_0023490(void*);
};
void C_aaa360::f_aaa360() {
    if (!(m250->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    m2e0.sub_0aa9b20(1);
}
}

namespace at_aaa3a0 {
struct C_aaa3a0;
struct C_aaa3a0_1;
struct C_aaa3a0_2;
struct C_aaa3a0 {
    void sub_0aaa120(unsigned) noexcept;
    void f_aaa3a0() noexcept;
    char _0[0x2a8];
    C_aaa3a0_1* m2a8;
    char _2b0[0x8];
    C_aaa3a0_2* m2b8;
};
struct C_aaa3a0_1 {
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
struct C_aaa3a0_2 {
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
void C_aaa3a0::f_aaa3a0() noexcept {
    C_aaa3a0_1* x0_1 = m2a8;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    m2b8->v21(1);
    sub_0aaa120(0);
}
}

namespace at_aaa430 {
struct C_aaa430_2;
struct C_aaa430;
struct C_aaa430_1;
struct C_aaa430_2 {
    void sub_0aa9b20(unsigned);
};
struct C_aaa430 {
    void f_aaa430();
    char _0[0x250];
    C_aaa430_1* m250;
    char _258[0x88];
    C_aaa430_2 m2e0;
};
struct C_aaa430_1 {
    unsigned sub_0023490(void*);
};
void C_aaa430::f_aaa430() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        return;
    }
    m2e0.sub_0aa9b20(0);
}
}

namespace at_aaac40 {
struct C_aaac40 {
    void sub_001bdb0(void*);
    void f_aaac40(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x90];
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    unsigned m3f0;
};
extern char data_1b537d0;
extern char data_1bf5f50;
extern char data_1bf6088;
void C_aaac40::f_aaac40(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bf5f50;
    m2b0 = &data_1bf6088;
    m388 = &data_1b537d0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m390 = 0;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = nullptr;
    m3b8 = nullptr;
    m3c0 = nullptr;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3e8 = nullptr;
    m3f0 = 0;
    ma4 = x8_7 | 4097;
}
}

namespace at_aabb40 {
struct C_aabb40_5;
struct C_aabb40_4;
struct C_aabb40;
struct C_aabb40_1;
struct C_aabb40_2;
struct C_aabb40_3;
struct C_aabb40_5 {
    void sub_0aabc20(unsigned);
};
struct C_aabb40_4 {
};
struct C_aabb40 {
    void f_aabb40();
    char _0[0x80];
    C_aabb40_1* m80;
    char _88[0x1c8];
    C_aabb40_2* m250;
    char _258[0x8];
    C_aabb40_4 m260;
    char _261[0x4f];
    C_aabb40_5 m2b0;
};
struct C_aabb40_1 {
    void sub_0fb68e0(void*);
};
struct C_aabb40_2 {
    unsigned sub_0023490(unsigned);
    char _0[0x79];
    unsigned char m79;
};
struct C_aabb40_3 {
    char _0[0x15e0];
    unsigned char m15e0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_aabb40::f_aabb40() {
    C_aabb40_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_aabb40_2* x0_2 = m250;
    if (x0_2 && x0_2->m79 != 4 && x0_2->sub_0023490(1) >> 0 & 1 || ((C_aabb40_3*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        m2b0.sub_0aabc20(2);
        return;
    }
    m2b0.sub_0aabc20(0);
}
}

namespace at_aac2b0 {
struct C_aac2b0;
struct C_aac2b0_1;
struct C_aac2b0_2;
struct C_aac2b0 {
    void f_aac2b0();
    char _0[0x3b0];
    C_aac2b0_1* m3b0;
    char _3b8[0x18];
    C_aac2b0_2* m3d0;
};
struct C_aac2b0_1 {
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
struct C_aac2b0_2 {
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
void C_aac2b0::f_aac2b0() {
    C_aac2b0_1* x0_1 = m3b0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    m3d0->v21(0);
}
}

namespace at_aac330 {
struct C_aac330_2;
struct C_aac330;
struct C_aac330_1;
struct C_aac330_2 {
    void sub_0aabc20(unsigned);
};
struct C_aac330 {
    void f_aac330();
    char _0[0x250];
    C_aac330_1* m250;
    char _258[0x58];
    C_aac330_2 m2b0;
};
struct C_aac330_1 {
    unsigned sub_0023490(unsigned);
    char _0[0x7a];
    unsigned char m7a;
};
void C_aac330::f_aac330() {
    C_aac330_1* x0_1 = m250;
    if (!x0_1 || x0_1->m7a == 4 || !(x0_1->sub_0023490(2) >> 0 & 1)) {
        return;
    }
    m2b0.sub_0aabc20(1);
}
}

namespace at_aac380 {
struct C_aac380;
struct C_aac380_1;
struct C_aac380_2;
struct C_aac380 {
    void f_aac380();
    char _0[0x3b0];
    C_aac380_1* m3b0;
    char _3b8[0x18];
    C_aac380_2* m3d0;
};
struct C_aac380_1 {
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
struct C_aac380_2 {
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
void C_aac380::f_aac380() {
    C_aac380_1* x0_1 = m3b0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    m3d0->v21(1);
}
}

namespace at_aacc50 {
struct C_aacc50 {
    void sub_001bdb0(void*);
    void f_aacc50(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x90];
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    unsigned m3f0;
};
extern char data_1b537d0;
extern char data_1bf6138;
extern char data_1bf6270;
void C_aacc50::f_aacc50(void* x1) {
    sub_001bdb0(x1);
    m0 = &data_1bf6138;
    m2b0 = &data_1bf6270;
    m388 = &data_1b537d0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m390 = 0;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = nullptr;
    m3b8 = nullptr;
    m3c0 = nullptr;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3e8 = nullptr;
    m3f0 = 0;
    ma4 = x8_7 | 4097;
}
}

namespace at_aad860 {
struct C_aad860_5;
struct C_aad860_4;
struct C_aad860;
struct C_aad860_1;
struct C_aad860_2;
struct C_aad860_3;
struct C_aad860_5 {
    void sub_0aad9c0(unsigned);
};
struct C_aad860_4 {
};
struct C_aad860 {
    void sub_0aad940();
    void f_aad860();
    char _0[0x80];
    C_aad860_1* m80;
    char _88[0x1c8];
    C_aad860_2* m250;
    char _258[0x8];
    C_aad860_4 m260;
    char _261[0x4f];
    C_aad860_5 m2b0;
};
struct C_aad860_1 {
    void sub_0fb68e0(void*);
};
struct C_aad860_2 {
    unsigned sub_0023490(unsigned);
    char _0[0x79];
    unsigned char m79;
};
struct C_aad860_3 {
    char _0[0x15e0];
    unsigned char m15e0;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_aad860::f_aad860() {
    sub_0aad940();
    C_aad860_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    C_aad860_2* x0_2 = m250;
    if (x0_2 && x0_2->m79 != 4 && x0_2->sub_0023490(1) >> 0 & 1 || ((C_aad860_3*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m15e0 != 0) {
        m2b0.sub_0aad9c0(2);
        return;
    }
    m2b0.sub_0aad9c0(0);
}
}

namespace at_aad940 {
struct C_aad940;
struct C_aad940_1;
struct C_aad940 {
    void f_aad940();
    char _0[0x3b0];
    C_aad940_1* m3b0;
    char _3b8[0x28];
    unsigned m3e0;
    unsigned m3e4;
    unsigned m3e8;
    unsigned m3ec;
};
struct C_aad940_1 {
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
    virtual void v20(unsigned, unsigned);
};
void C_aad940::f_aad940() {
    unsigned x1_1 = m3e0;
    C_aad940_1* x0_1 = m3b0;
    x0_1->v20(x1_1, 0);
    unsigned x1_2 = m3e4;
    C_aad940_1* x0_2 = m3b0;
    x0_2->v20(x1_2, 0);
    unsigned x1_3 = m3e8;
    C_aad940_1* x0_3 = m3b0;
    x0_3->v20(x1_3, 0);
    unsigned x1_4 = m3ec;
    C_aad940_1* x0_4 = m3b0;
    x0_4->v20(x1_4, 0);
}
}

namespace at_aae050 {
struct C_aae050_4;
struct C_aae050;
struct C_aae050_1;
struct C_aae050_2;
struct C_aae050_3;
struct C_aae050_4 {
    C_aae050_2* sub_0aae180(unsigned long);
};
struct C_aae050 {
    void f_aae050();
    char _0[0x3b0];
    C_aae050_1* m3b0;
    char _3b8[0x28];
    C_aae050_4 m3e0;
    char _3e1[0xf];
    int m3f0;
};
struct C_aae050_1 {
    C_aae050_3* m0;
};
struct C_aae050_2 {
    unsigned m0;
};
struct C_aae050_3 {
    char _0[0xa0];
    void* ma0;
};
void C_aae050::f_aae050() {
    unsigned long x1_1 = (long)m3f0;
    C_aae050_1* x19_1 = m3b0;
    C_aae050_2* x0_2 = m3e0.sub_0aae180(x1_1);
    C_aae050_3* x8_1 = x19_1->m0;
    unsigned x1_2 = x0_2->m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_1->ma0)((unsigned long)x19_1, x1_2, 1);
}
}

namespace at_aae0e0 {
struct C_aae0e0_4;
struct C_aae0e0;
struct C_aae0e0_1;
struct C_aae0e0_2;
struct C_aae0e0_3;
struct C_aae0e0_4 {
    C_aae0e0_2* sub_0aae180(unsigned long);
};
struct C_aae0e0 {
    void f_aae0e0();
    char _0[0x3b0];
    C_aae0e0_1* m3b0;
    char _3b8[0x28];
    C_aae0e0_4 m3e0;
    char _3e1[0xf];
    int m3f0;
};
struct C_aae0e0_1 {
    C_aae0e0_3* m0;
};
struct C_aae0e0_2 {
    unsigned m0;
};
struct C_aae0e0_3 {
    char _0[0xa0];
    void* ma0;
};
void C_aae0e0::f_aae0e0() {
    unsigned long x1_1 = (long)m3f0;
    C_aae0e0_1* x19_1 = m3b0;
    C_aae0e0_2* x0_2 = m3e0.sub_0aae180(x1_1);
    C_aae0e0_3* x8_1 = x19_1->m0;
    unsigned x1_2 = x0_2->m0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_1->ma0)((unsigned long)x19_1, x1_2, 0);
}
}

namespace at_aaf610 {
struct C_aaf610 {
    void sub_001de40();
    void f_aaf610();
    char _0[0x448];
    void* m448;
    Owner* m450;
    void* m458;
    Owner* m460;
    void* m468;
    Owner* m470;
};
void C_aaf610::f_aaf610() {
    Owner* x20_1 = m460;
    m458 = nullptr;
    m460 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m470;
    m468 = nullptr;
    m470 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m450;
    m448 = nullptr;
    m450 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    sub_001de40();
}
}

}
// family 0x0aa19f0 _ZN3per9at_aa19f08C_aa19f08f_aa19f0Ev
// family 0x0aa2040 _ZN3per9at_aa20408C_aa20408f_aa2040EPv
// family 0x0aa3160 _ZN3per9at_aa31608C_aa31608f_aa3160Ev
// family 0x0aa3b40 _ZN3per9at_aa3b408C_aa3b408f_aa3b40Ev
// family 0x0aa3ee0 _ZN3per9at_aa3ee08C_aa3ee08f_aa3ee0Ev
// family 0x0aa3f30 _ZN3per9at_aa3f308C_aa3f308f_aa3f30Ev
// family 0x0aa3f40 _ZN3per9at_aa3f408C_aa3f408f_aa3f40Ev
// family 0x0aa3fb0 _ZN3per9at_aa3fb08C_aa3fb08f_aa3fb0Ev
// family 0x0aa4a90 _ZN3per9at_aa4a908C_aa4a908f_aa4a90EPv
// family 0x0aa5ff0 _ZN3per9at_aa5ff08C_aa5ff08f_aa5ff0Ev
// family 0x0aa6020 _ZN3per9at_aa60208C_aa60208f_aa6020Ev
// family 0x0aa6da0 _ZN3per9at_aa6da08C_aa6da08f_aa6da0Ev
// family 0x0aa6fa0 _ZN3per9at_aa6fa08C_aa6fa08f_aa6fa0Ev
// family 0x0aa7bf0 _ZN3per9at_aa7bf08C_aa7bf08f_aa7bf0EPvjffff
// family 0x0aa81c0 _ZN3per9at_aa81c08C_aa81c08f_aa81c0EPv
// family 0x0aa9600 _ZN3per9at_aa96008C_aa96008f_aa9600Ev
// family 0x0aa9ac0 _ZN3per9at_aa9ac08C_aa9ac08f_aa9ac0Ev
// family 0x0aaa120 _ZN3per9at_aaa1208f_aaa120EPvj
// family 0x0aaa2f0 _ZN3per9at_aaa2f08C_aaa2f08f_aaa2f0Ev
// family 0x0aaa360 _ZN3per9at_aaa3608C_aaa3608f_aaa360Ev
// family 0x0aaa3a0 _ZN3per9at_aaa3a08C_aaa3a08f_aaa3a0Ev
// family 0x0aaa430 _ZN3per9at_aaa4308C_aaa4308f_aaa430Ev
// family 0x0aaac40 _ZN3per9at_aaac408C_aaac408f_aaac40EPv
// family 0x0aabb40 _ZN3per9at_aabb408C_aabb408f_aabb40Ev
// family 0x0aac2b0 _ZN3per9at_aac2b08C_aac2b08f_aac2b0Ev
// family 0x0aac330 _ZN3per9at_aac3308C_aac3308f_aac330Ev
// family 0x0aac380 _ZN3per9at_aac3808C_aac3808f_aac380Ev
// family 0x0aacc50 _ZN3per9at_aacc508C_aacc508f_aacc50EPv
// family 0x0aad860 _ZN3per9at_aad8608C_aad8608f_aad860Ev
// family 0x0aad940 _ZN3per9at_aad9408C_aad9408f_aad940Ev
// family 0x0aae050 _ZN3per9at_aae0508C_aae0508f_aae050Ev
// family 0x0aae0e0 _ZN3per9at_aae0e08C_aae0e08f_aae0e0Ev
// family 0x0aaf610 _ZN3per9at_aaf6108C_aaf6108f_aaf610Ev
