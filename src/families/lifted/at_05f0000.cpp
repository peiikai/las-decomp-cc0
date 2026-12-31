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
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector2f { static char ConstantZero; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantUnitZ; static char ConstantZero; };
}}

namespace per {
namespace at_5f2620 {
struct C_5f2620_0;
struct C_5f2620_1;
struct C_5f2620_0 {
    char _0[0x17a0];
    void* m17a0;
};
struct C_5f2620_1 {
    C_5f2620_0* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05f26f0(void*, void*, unsigned);
LOCAL void f_5f2620(C_5f2620_1* x0, void* x1, unsigned p2) {
    Owner* x19_1;
    C_5f2620_0* x22_2;
    Owner* x0_1 = x0->m8;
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
        sub_05f26f0(x22_2->m17a0, x1, p2);
    }
    sub_05d86a0(x19_1);
}
}

namespace at_5f28f0 {
struct C_5f28f0_0;
struct C_5f28f0_1;
struct C_5f28f0_0 {
    void* m0;
    void* m8;
};
struct C_5f28f0_1 {
    void* m0;
    Owner* m8;
};
void sub_05d86a0(void*);
void sub_05f29e0(void*, void*, void*, unsigned, unsigned);
LOCAL void f_5f28f0(C_5f28f0_0* x0, C_5f28f0_1* x1, void* x2, unsigned p3, unsigned p4) {
    Owner* x20_1;
    void* x24_2;
    Owner* x0_1 = x1->m8;
    if (x0_1) {
        x20_1 = x0_1->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x24_2 = nullptr;
    } else {
        x24_2 = x1->m0;
    }
    if (isAlive(Copy((const void*)x24_2, (Owner*)x20_1))) {
        sub_05f29e0(x0, x24_2, x2, p3 & 1, p4);
    } else {
        x0->m0 = nullptr;
        x0->m8 = nullptr;
    }
    sub_05d86a0(x20_1);
}
}

namespace at_5f3150 {
struct C_5f3150 {
    void sub_05eced0(unsigned, unsigned, float);
    void f_5f3150();
    char _0[0x134c];
    unsigned char m134c;
};
void C_5f3150::f_5f3150() {
    m134c = 0;
    sub_05eced0(0, 0, 0.0f);
}
}

namespace at_5f3170 {
struct C_5f3170;
struct C_5f3170_1;
struct C_5f3170 {
    void f_5f3170();
    char _0[0x134c];
    unsigned char m134c;
    char _134d[0x443];
    unsigned char m1790;
    char _1791[0x447];
    C_5f3170_1* m1bd8;
    void* m1be0;
    char _1be8[0x78];
    unsigned char m1c60;
};
struct C_5f3170_1 {
    char _0[0x1561];
    unsigned char m1561;
};
void C_5f3170::f_5f3170() {
    if (m134c == 1) {
        m1790 = 1;
        m1c60 = 1;
        C_5f3170_1* x8_5 = m1bd8;
        void* x20_1 = m1be0;
        if (isAlive(Copy((const void*)x8_5, (Owner*)x20_1))) {
            m1bd8->m1561 = 1;
        }
    }
}
}

namespace at_5f3250 {
struct C_5f3250;
struct C_5f3250_1;
struct C_5f3250_2;
struct C_5f3250_3;
struct C_5f3250_4;
struct C_5f3250 {
    void sub_05eced0(unsigned, unsigned, float);
    void f_5f3250();
    char _0[0x17a0];
    C_5f3250_1* m17a0;
    char _17a8[0x278];
    void* m1a20;
    char _1a28[0xa8];
    C_5f3250_2* m1ad0;
    char _1ad8[0x8];
    void* m1ae0;
    Owner* m1ae8;
    char _1af0[0x170];
    unsigned char m1c60;
};
struct C_5f3250_1 {
    void sub_05f5850(void*, unsigned);
};
struct TC_5f3250_2 {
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
    virtual void v24(float);
};
struct C_5f3250_2 {
    C_5f3250_4* m0;
};
struct C_5f3250_3 {
    void* m0;
    Owner* m8;
};
struct C_5f3250_4 {
    char _0[0x88];
    void* m88;
};
extern char data_16b6652;
void C_5f3250::f_5f3250() {
    C_5f3250_1* x0_2;
    C_5f3250_2* x0_3;
    Owner* x20_1;
    void* x8_10;
    void* x8_5;
    void* x8_6;
    Owner* x8_7;
    C_5f3250_3 fr0;
    if (m1c60 != 0) {
        sub_05eced0(2, 0, 0.0f);
    } else {
        x8_6 = m1ae0;
        x0_3 = m1ad0;
        fr0.m0 = x8_6;
        x8_7 = m1ae8;
        fr0.m8 = x8_7;
        if (x8_7) {
            x8_7->__add_shared();
        }
        x8_10 = x0_3->m0->m88;
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        ((void (*)(unsigned long, unsigned long, float, float))x8_10)((unsigned long)x0_3, (unsigned long)&fr0, 0.0f, 0.0f);
        c4.on = false;
        }
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        ((TC_5f3250_2*)m1ad0)->v24(0.0f);
    }
    x8_5 = *(void**)&nn::util::Vector2f::ConstantZero;
    x0_2 = m17a0;
    m1a20 = x8_5;
    x0_2->sub_05f5850(&data_16b6652, 0);
}
}

namespace at_5f3570 {
struct C_5f3570;
struct C_5f3570_1;
struct C_5f3570 {
    void sub_05e0a60();
    void f_5f3570(unsigned char p1);
    char _0[0x17a0];
    C_5f3570_1* m17a0;
    char _17a8[0x4b8];
    unsigned char m1c60;
};
struct C_5f3570_1 {
    void sub_05f5a90(unsigned);
};
void C_5f3570::f_5f3570(unsigned char p1) {
    m1c60 = 0;
    if (p1 == 2) {
        return;
    }
    sub_05e0a60();
    m17a0->sub_05f5a90(0);
}
}

namespace at_5f35c0 {
struct C_5f35c0;
struct C_5f35c0_1;
struct C_5f35c0_2;
struct C_5f35c0 {
    void f_5f35c0();
    char _0[0x1b18];
    C_5f35c0_1* m1b18;
    char _1b20[0x8];
    void* m1b28;
    Owner* m1b30;
    char _1b38[0x8];
    unsigned m1b40;
};
struct C_5f35c0_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_5f35c0_2 {
    void* m0;
    Owner* m8;
};
void C_5f35c0::f_5f35c0() {
    C_5f35c0_1* x0_1;
    C_5f35c0_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_5f35c0_2 fr0;
    x0_1 = m1b18;
    fr0.m0 = m1b28;
    x8_2 = m1b30;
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
    x0_1->v17(&fr0, 0.20000000298023224f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1b18;
    x0_2->v24(0.0f);
    m1b40 = 0;
}
}

namespace at_5f3870 {
struct C_5f3870;
struct C_5f3870_1;
struct C_5f3870 {
    void sub_05e0a60();
    void f_5f3870();
    char _0[0x17a0];
    C_5f3870_1* m17a0;
};
struct C_5f3870_1 {
    void sub_05f5a90(unsigned);
};
void C_5f3870::f_5f3870() {
    sub_05e0a60();
    m17a0->sub_05f5a90(0);
}
}

namespace at_5f38a0 {
struct C_5f38a0 {
    void sub_05eced0(unsigned, unsigned, float);
    void sub_05f6290();
    void f_5f38a0();
};
void C_5f38a0::f_5f38a0() {
    sub_05eced0(16, 0, 0.20000000298023224f);
    sub_05f6290();
}
}

namespace at_5f38e0 {
struct C_5f38e0;
struct C_5f38e0_1;
struct C_5f38e0 {
    void f_5f38e0() noexcept;
    char _0[0x1020];
    C_5f38e0_1* m1020;
    char _1028[0x768];
    unsigned char m1790;
};
struct C_5f38e0_1 {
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
void C_5f38e0::f_5f38e0() noexcept {
    if (m1020->v23(0) >> 0 & 1) {
        m1790 = 4;
    }
}
}

namespace at_5f3930 {
struct C_5f3930;
struct C_5f3930_1;
struct C_5f3930 {
    void f_5f3930(unsigned p1) noexcept;
    char _0[0xff0];
    C_5f3930_1* mff0;
};
struct C_5f3930_1 {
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
    virtual void v10(unsigned);
    char _8[0x38];
    unsigned m40;
};
void C_5f3930::f_5f3930(unsigned p1) noexcept {
    unsigned long x1 = p1;
    if (((unsigned)x1 & 255) == 4) {
        C_5f3930_1* x0_1 = mff0;
        bool x8_2 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 & 0xfffffffe;
        if (x8_2 != isActive((const void*)x0_1)) {
            x0_1->v10((unsigned)x1);
        }
    }
}
}

namespace at_5f3990 {
struct C_5f3990 {
    void f_5f3990();
    char _0[0x134c];
    unsigned char m134c;
};
void C_5f3990::f_5f3990() {
    m134c = 0;
}
}

namespace at_5f39a0 {
struct C_5f39a0;
struct C_5f39a0_1;
struct C_5f39a0_2;
struct C_5f39a0_3;
struct C_5f39a0 {
    void sub_05ed4a0();
    void f_5f39a0();
    char _0[0x134c];
    unsigned char m134c;
    char _134d[0x88b];
    C_5f39a0_2* m1bd8;
    Owner* m1be0;
    C_5f39a0_3* m1be8;
    char _1bf0[0x71];
    unsigned char m1c61;
};
struct C_5f39a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_5f39a0_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x1119];
    unsigned char m115d;
};
struct C_5f39a0_3 {
    void sub_05db5f0(void*, unsigned);
};
extern char data_16e2efd;
void C_5f39a0::f_5f39a0() {
    if (m134c != 0) {
        return;
    }
    C_5f39a0_2* x8_3 = m1bd8;
    Owner* x20_1 = m1be0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    bool x22_1 = x8_3 && (x8_3->m43 & 64) == 0;
    if (x20_1) {
        x20_1->__release_shared();
    }
    if (!x22_1 || m1bd8->m115d != 6) {
        return;
    }
    m134c = 1;
    if (m1c61 != 0) {
        sub_05ed4a0();
        return;
    }
    C_5f39a0_3* x0_2 = m1be8;
    C_5f39a0_1 fr0;
    fr0.m0 = &data_16e2efd;
    fr0.m8 = 14;
    x0_2->sub_05db5f0(&fr0, 0);
}
}

namespace at_5f3cd0 {
struct C_5f3cd0_8;
struct C_5f3cd0_7;
struct C_5f3cd0;
struct C_5f3cd0_1;
struct C_5f3cd0_2;
struct C_5f3cd0_3;
struct C_5f3cd0_4;
struct C_5f3cd0_5;
struct C_5f3cd0_6;
struct C_5f3cd0_8 {
};
struct C_5f3cd0_7 {
};
struct C_5f3cd0 {
    void sub_05eced0(unsigned, unsigned, float) noexcept;
    void sub_05ed1c0() noexcept;
    void f_5f3cd0() noexcept;
    char _0[0x80];
    C_5f3cd0_4* m80;
    char _88[0xf98];
    C_5f3cd0_5* m1020;
    char _1028[0x324];
    unsigned char m134c;
    char _134d[0x463];
    C_5f3cd0_7 m17b0;
    char _17b1[0x1df];
    C_5f3cd0_8 m1990;
    char _1991[0x2b];
    unsigned m19bc;
    char _19c0[0x228];
    C_5f3cd0_6* m1be8;
    char _1bf0[0x72];
    unsigned char m1c62;
};
struct C_5f3cd0_1 {
    char _0[0x10];
    V4 m10;
};
struct C_5f3cd0_2 {
    V4 m0;
};
struct C_5f3cd0_3 {
    void sub_07c5b80(void*) noexcept;
};
struct C_5f3cd0_4 {
    void sub_0fb63e0();
    void sub_0fb73c0(void*) noexcept;
    char _0[0xb0];
    C_5f3cd0_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_5f3cd0_5 {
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
struct C_5f3cd0_6 {
    void sub_05db5f0(void*, unsigned) noexcept;
};
V4 sub_07c58a0(unsigned) noexcept;
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern char data_16d6f26;
extern C_5f3cd0_1 data_1cc6e10;
void C_5f3cd0::f_5f3cd0() noexcept {
    C_5f3cd0_1* x8_4;
    C_5f3cd0_2 fr0;
    C_5f3cd0_3* ad0 = (C_5f3cd0_3*)&m1990;
    if (m134c == 0) {
        C_5f3cd0_4* x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_4 = &x20_1->mb0;
        } else {
            x8_4 = &data_1cc6e10;
        }
        V4 q0_12 = vRotate(*(V4*)&nn::util::Vector3f::ConstantUnitZ, x8_4->m10);
        m19bc = (unsigned)(long)(atan2f(vGet(q0_12, 0), vGet(q0_12, 2)) * 2147483648.0f / 3.1415927410125732f);
        ad0->sub_07c5b80(&m17b0);
        fr0.m0 = sub_07c58a0(m19bc);
        C_5f3cd0_4* x0_3 = m80;
        if (x0_3) {
            x0_3->sub_0fb73c0(&fr0);
        }
        C_5f3cd0_5* x0_4 = m1020;
        if (x0_4->v23(0) >> 0 & 1) {
            m134c = 1;
            sub_05eced0(18, 0, 0.20000000298023224f);
            if (m1c62 != 0) {
                sub_05ed1c0();
            } else {
                C_5f3cd0_6* x0_9 = m1be8;
                *(void**)&fr0 = &data_16d6f26;
                *(unsigned long*)((char*)&fr0 + 8) = 16;
                x0_9->sub_05db5f0(&fr0, 0);
            }
        }
    }
}
}

namespace at_5f44f0 {
struct C_5f44f0 {
    void f_5f44f0();
    char _0[0x1790];
    unsigned char m1790;
    char _1791[0x7];
    short m1798;
    short m179a;
};
void C_5f44f0::f_5f44f0() {
    unsigned x8_1 = (unsigned)m1798;
    if ((int)x8_1 >= (int)m179a) {
        m1790 = 9;
        return;
    }
    m1798 = x8_1 + 1;
}
}

namespace at_5f4520 {
struct C_5f4520_4;
struct C_5f4520_0;
struct C_5f4520_1;
struct C_5f4520_5;
struct C_5f4520_6;
struct C_5f4520_2;
struct C_5f4520_3;
struct C_5f4520_4 {
};
struct C_5f4520_0 {
    char _0[0xb0];
    C_5f4520_4 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_5f4520_1 {
    void* m0;
    unsigned long m8;
};
struct C_5f4520_5 {
};
struct C_5f4520_6 {
};
struct C_5f4520_2 {
    char _0[0x80];
    C_5f4520_0* m80;
    char _88[0xf78];
    void* m1000;
    char _1008[0x78c];
    C_5f4520_5 m1794;
    char _1795[0x2b3];
    C_5f4520_6 m1a48;
    char _1a49[0xf];
    unsigned char m1a58;
};
struct C_5f4520_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d3b0(void*);
void sub_00a5a20(void*, void*, void*, void*, float, float);
void sub_05daaf0(void*, float);
void sub_05eced0(void*, unsigned, unsigned, float);
void sub_05f5b20(void*);
float sub_05f5e30(void*, unsigned);
float sub_0fb63e0(void*);
void sub_0fb73c0(void*, void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16cca61;
extern char data_1b50000;
extern char data_1ca1d70;
extern C_5f4520_3 data_1cab240;
extern char data_1cc6e10;
void f_5f4520(C_5f4520_2* x0) {
    C_5f4520_0* x0_1;
    void* x1_7;
    C_5f4520_0* x20_2;
    unsigned x8_10;
    C_5f4520_1 fr0;
    x0_1 = x0->m80;
    if (x0_1) {
        sub_0fb73c0(x0_1, (void*)(&nn::util::Quaternion::ConstantIdentity));
    }
    sub_05f5e30(x0, 0);
    sub_05daaf0(x0->m1000, 1.0f);
    sub_05eced0(x0, 10, 0, 0.0f);
    sub_05f5b20(x0);
    ((void (*)(unsigned long, unsigned))sub_05f5e30)((unsigned long)x0, 1);
    sub_05eced0(x0, 10, 1, 0.0f);
    x8_10 = randomNext() % 31;
    x0->m1a58 = x8_10 < 30;
    timerStart(&x0->m1794, x8_10 + (x8_10 << 1) << 1 | 256);
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        sub_009d3b0(&data_1ca1d70);
        c4.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16cca61;
    fr0.m8 = 23;
    x20_2 = x0->m80;
    if (x20_2) {
        if (x20_2->me0 != 0) {
            [&]() INLINE noexcept { sub_0fb63e0(x20_2); }();
        }
        x1_7 = &x20_2->mb0;
    } else {
        x1_7 = &data_1cc6e10;
    }
    sub_00a5a20(&fr0, x1_7, nullptr, &x0->m1a48, 1.0f, 1.0f);
}
}

namespace at_5f4880 {
struct C_5f4880;
struct C_5f4880_1;
struct C_5f4880_2;
struct C_5f4880_3;
struct C_5f4880_4;
struct C_5f4880_5;
struct C_5f4880_6;
struct C_5f4880_7;
struct C_5f4880 {
    void sub_05f5b20();
    void sub_05f5c20(unsigned);
    void f_5f4880();
    char _0[0xa8];
    unsigned ma8;
    char _ac[0xf44];
    C_5f4880_2* mff0;
    C_5f4880_3* mff8;
    C_5f4880_6* m1000;
    char _1008[0x798];
    C_5f4880_7* m17a0;
    char _17a8[0x2a0];
    C_5f4880_4* m1a48;
    unsigned m1a50;
};
struct C_5f4880_1 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_5f4880_2 {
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
struct C_5f4880_3 {
    void sub_05d94f0();
};
struct C_5f4880_4 {
    char _0[0x8];
    C_5f4880_5* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_5f4880_5 {
    void sub_10e98c0(unsigned);
};
struct C_5f4880_6 {
    void sub_05daaf0(float);
};
struct C_5f4880_7 {
    void sub_05f5a90(unsigned);
};
unsigned sub_05df050();
void C_5f4880::f_5f4880() {
    C_5f4880_1 fr0;
    m17a0->sub_05f5a90(0);
    m1000->sub_05daaf0(0.0f);
    sub_05f5b20();
    sub_05f5c20(1);
    C_5f4880_2* x21_1 = mff0;
    C_5f4880_3* x20_1 = mff8;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    unsigned x0_5 = sub_05df050();
    if (x21_1) {
        unsigned x8_2 = ma8;
        fr0.m0 = x0_5;
        fr0.m4 = x8_2;
        fr0.m8 = nullptr;
        x21_1->v18(&fr0);
    }
    x20_1->sub_05d94f0();
    C_5f4880_4* x8_5 = m1a48;
    if (x8_5 && m1a50 == x8_5->m130) {
        C_5f4880_5* x0_8 = x8_5->m8;
        if (x0_8) {
            x0_8->sub_10e98c0(x8_5->m58);
        }
    }
}
}

namespace at_5f4950 {
struct C_5f4950;
struct C_5f4950_1;
struct C_5f4950_2;
struct C_5f4950_3;
struct C_5f4950 {
    void sub_05eced0(unsigned, unsigned, float);
    void sub_05f5950();
    void f_5f4950();
    char _0[0x12f0];
    C_5f4950_1* m12f0;
    char _12f8[0x28];
    C_5f4950_2* m1320;
    char _1328[0x478];
    C_5f4950_3* m17a0;
};
struct C_5f4950_1 {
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
struct C_5f4950_2 {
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
struct C_5f4950_3 {
    void sub_05f5850(void*, unsigned);
};
extern char data_16c44d0;
void C_5f4950::f_5f4950() {
    sub_05eced0(6, 0, 0.20000000298023224f);
    m17a0->sub_05f5850(&data_16c44d0, 0);
    sub_05f5950();
    C_5f4950_1* x0_3 = m12f0;
    x0_3->v21(1);
    m1320->v21(1);
}
}

namespace at_5f49c0 {
struct C_5f49c0;
struct C_5f49c0_1;
struct C_5f49c0 {
    void sub_05f5350(float) noexcept;
    void f_5f49c0() noexcept;
    char _0[0x1020];
    C_5f49c0_1* m1020;
    char _1028[0x768];
    unsigned char m1790;
};
struct C_5f49c0_1 {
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
void C_5f49c0::f_5f49c0() noexcept {
    sub_05f5350(0.5f);
    if (m1020->v23(0) >> 0 & 1) {
        m1790 = 11;
    }
}
}

namespace at_5f4a10 {
struct C_5f4a10;
struct C_5f4a10_1;
struct C_5f4a10 {
    void sub_05e0a60();
    void f_5f4a10(unsigned p1);
    char _0[0x12f0];
    C_5f4a10_1* m12f0;
};
struct C_5f4a10_1 {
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
void C_5f4a10::f_5f4a10(unsigned p1) {
    if ((p1 & 255) != 11) {
        sub_05e0a60();
    }
    m12f0->v21(0);
}
}

namespace at_5f4a50 {
struct C_5f4a50 {
    void sub_05eced0(unsigned, unsigned, float);
    void f_5f4a50();
    char _0[0x1794];
    float m1794;
    unsigned m1798;
};
void C_5f4a50::f_5f4a50() {
    sub_05eced0(8, 0, 0.20000000298023224f);
    m1794 = 0.083333336f;
    m1798 = 786432;
}
}

namespace at_5f4aa0 {
struct C_5f4aa0 {
    void sub_05f5350(float);
    void f_5f4aa0();
    char _0[0x1790];
    unsigned char m1790;
    char _1791[0x7];
    short m1798;
    short m179a;
};
void C_5f4aa0::f_5f4aa0() {
    sub_05f5350(0.5f);
    unsigned x8_1 = (unsigned)m1798;
    if ((int)x8_1 >= (int)m179a) {
        m1790 = 12;
    } else {
        m1798 = x8_1 + 1;
    }
}
}

namespace at_5f4af0 {
struct C_5f4af0 {
    void sub_05e0a60();
    void f_5f4af0(unsigned p1);
};
void C_5f4af0::f_5f4af0(unsigned p1) {
    if ((p1 & 255) == 12) {
        return;
    }
    sub_05e0a60();
}
}

namespace at_5f4b10 {
struct C_5f4b10;
struct C_5f4b10_1;
struct C_5f4b10_2;
struct C_5f4b10 {
    void f_5f4b10();
    char _0[0x1bb0];
    C_5f4b10_1* m1bb0;
    char _1bb8[0x8];
    void* m1bc0;
    Owner* m1bc8;
};
struct C_5f4b10_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_5f4b10_2 {
    void* m0;
    Owner* m8;
};
void C_5f4b10::f_5f4b10() {
    C_5f4b10_1* x0_1;
    Owner* x20_1;
    Owner* x8_2;
    C_5f4b10_2 fr0;
    x0_1 = m1bb0;
    fr0.m0 = m1bc0;
    x8_2 = m1bc8;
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
    x0_1->v17(&fr0, 0.0f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m1bb0->v24(0.0f);
}
}

namespace at_5f4d30 {
struct C_5f4d30 {
    void sub_05eced0(unsigned, unsigned, float);
    void f_5f4d30();
    char _0[0x1794];
    float m1794;
    unsigned m1798;
};
void C_5f4d30::f_5f4d30() {
    sub_05eced0(9, 0, 0.20000000298023224f);
    m1794 = 0.16666667f;
    m1798 = 393216;
}
}

namespace at_5f4d80 {
struct C_5f4d80 {
    void f_5f4d80();
    char _0[0x1790];
    unsigned char m1790;
    char _1791[0x7];
    short m1798;
    short m179a;
};
void C_5f4d80::f_5f4d80() {
    unsigned x8_1 = (unsigned)m1798;
    if ((int)x8_1 >= (int)m179a) {
        m1790 = 14;
        return;
    }
    m1798 = x8_1 + 1;
}
}

namespace at_5f5300 {
struct C_5f5300;
struct C_5f5300_1;
struct C_5f5300_2;
struct C_5f5300 {
    void f_5f5300();
    char _0[0x1300];
    C_5f5300_1* m1300;
    char _1308[0x8];
    C_5f5300_2* m1310;
    char _1318[0x698];
    void* m19b0;
    char _19b8[0xc];
    unsigned m19c4;
    unsigned m19c8;
};
struct C_5f5300_1 {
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
struct C_5f5300_2 {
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
void C_5f5300::f_5f5300() {
    m19c4 = 0;
    m19c8 = 0;
    m19b0 = nullptr;
    m1300->v21(0);
    m1310->v21(0);
}
}

namespace at_5f5c90 {
struct C_5f5c90_6;
struct C_5f5c90;
struct C_5f5c90_1;
struct C_5f5c90_2;
struct C_5f5c90_3;
struct C_5f5c90_4;
struct C_5f5c90_5;
struct C_5f5c90_6 {
    V4 sub_05f5d30(V4) noexcept;
};
struct C_5f5c90 {
    void sub_05f5b20() noexcept;
    void f_5f5c90() noexcept;
    char _0[0x80];
    C_5f5c90_3* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0xa38];
    C_5f5c90_6 m1a30;
};
struct C_5f5c90_1 {
    V4 m0;
};
struct C_5f5c90_2 {
    V4 m0;
};
struct C_5f5c90_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_5f5c90_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_5f5c90_4 {
    char _0[0x8];
};
struct C_5f5c90_5 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5f5c90_1 data_1cc6e10;
extern C_5f5c90_5 data_1cc6e88;
void C_5f5c90::f_5f5c90() noexcept {
    C_5f5c90_1* x8_2;
    C_5f5c90_2 fr10;
    C_5f5c90_4 fr8;
    C_5f5c90_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x8_2 = &x20_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    V4 q0_1 = x8_2->m0;
    fr10.m0 = m1a30.sub_05f5d30(q0_1);
    void* x0_2 = mff0;
    put<26, unsigned long, float, float>(&fr8, x0_2, (unsigned long)&fr10, 0.0f, data_1cc6e88.m0);
    sub_05f5b20();
}
}

namespace at_5f5f90 {
struct C_5f5f90_0;
struct C_5f5f90_1;
struct C_5f5f90_0 {
    unsigned char m0;
};
struct C_5f5f90_1 {
    unsigned m0;
};
extern C_5f5f90_0 data_1cb0848;
extern C_5f5f90_1 data_1cb0850;
unsigned long f_5f5f90() {
    if (!((unsigned long)__atomic_load_n(&data_1cb0848.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb0848) != 0) {
        data_1cb0850.m0 = 72;
        __cxa_guard_release(&data_1cb0848);
    }
    return (unsigned long)data_1cb0850.m0;
}
}

namespace at_5f5ff0 {
struct C_5f5ff0 {
    void* sub_05f6030(void*);
    void sub_05f6100(void*);
    void f_5f5ff0(void* x1);
};
void C_5f5ff0::f_5f5ff0(void* x1) {
    void* x0_1 = sub_05f6030(x1);
    if (x0_1) {
        sub_05f6100(x0_1);
        return;
    }
}
}

namespace at_5f6100 {
struct C_5f6100_0;
struct C_5f6100_1;
struct C_5f6100_0 {
    void sub_05f6160(void*, void*);
    C_5f6100_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_5f6100_1 {
    char _0[0x20];
    Owner* m20;
};
void f_5f6100(void* x0, void* x1) {
    C_5f6100_0 fr8;
    fr8.sub_05f6160(x0, x1);
    C_5f6100_1* x19_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x19_1) {
        if (fr8.m10 != 0) {
            Owner* x0_2 = x19_1->m20;
            if (x0_2) {
                x0_2->__release_weak();
            }
        }
        ::operator delete(x19_1);
    }
}
}

namespace at_5fd8a0 {
struct C_5fd8a0;
struct C_5fd8a0_1;
struct C_5fd8a0_2;
struct C_5fd8a0_3;
struct C_5fd8a0 {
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
    void sub_05ff950(void*);
    void sub_05ffc40();
    void sub_05ffef0();
    void sub_0600160();
    void sub_0600510(void*);
    void sub_0600a60(void*);
    void sub_0601070();
    void sub_0601420();
    void sub_0601660(void*);
    void sub_0601960(void*);
    V4 sub_06025f0();
    void f_5fd8a0();
    void* m8;
    void* m10;
    char _18[0x268];
    V4 m280;
};
struct C_5fd8a0_1 {
    void sub_05df0b0();
};
struct C_5fd8a0_2 {
    void sub_05ff1b0(void*, void*);
    void* m0;
    C_5fd8a0_1* m8;
};
struct C_5fd8a0_3 {
    void* m0;
    C_5fd8a0_1* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_5fd8a0::f_5fd8a0() {
    C_5fd8a0_1* x19_1;
    void* x1_1;
    C_5fd8a0_1* x21_1;
    void* x2_1;
    C_5fd8a0_2 fr10;
    C_5fd8a0_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    fr10.sub_05ff1b0(x1_1, x2_1);
    x19_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_weak();
    }
    x19_1->sub_05df0b0();
    sub_05ff950(&fr0);
    sub_05ffc40();
    sub_05ffef0();
    sub_0600160();
    sub_0600510(&fr0);
    sub_0600a60(&fr0);
    sub_0601070();
    sub_0601420();
    sub_0601660(&fr0);
    sub_0601960(&fr0);
    sub_06025f0();
    m280 = vMul(*(V4*)&nn::util::Vector3f::ConstantOne, vAllU(1061997773));
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x19_1) {
        ((Owner*)x19_1)->__release_weak();
    }
}
}

namespace at_5fddf0 {
struct C_5fddf0_8;
struct C_5fddf0;
struct C_5fddf0_1;
struct C_5fddf0_2;
struct C_5fddf0_3;
struct C_5fddf0_4;
struct C_5fddf0_5;
struct C_5fddf0_6;
struct C_5fddf0_7;
struct C_5fddf0_9;
struct C_5fddf0_8 {
    void sub_05fef30(unsigned);
};
struct C_5fddf0 {
    void sub_05feec0();
    void f_5fddf0();
    char _0[0x10f0];
    C_5fddf0_1* m10f0;
    char _10f8[0x18];
    void* m1110;
    Owner* m1118;
    unsigned char m1120;
    char _1121[0x7];
    C_5fddf0_3* m1128;
    char _1130[0x20];
    C_5fddf0_8 m1150;
    char _1151[0x40f];
    unsigned short m1560;
    char _1562[0x2];
    float m1564;
    unsigned m1568;
    float m156c;
    unsigned m1570;
    char _1574[0x14];
    C_5fddf0_6* m1588;
    char _1590[0x30];
    void* m15c0;
    char _15c8[0xc];
    unsigned m15d4;
    unsigned m15d8;
    char _15dc[0x4];
    C_5fddf0_4* m15e0;
    char _15e8[0x8];
    C_5fddf0_5* m15f0;
    char _15f8[0x18];
    void* m1610;
    void* m1618;
    Wide m1620;
    char _1630[0x10];
    unsigned short m1640;
};
struct C_5fddf0_1 {
    void sub_1055830(unsigned, void*, float);
    char _0[0xa0];
    C_5fddf0_9* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_5fddf0_2 {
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
};
struct C_5fddf0_3 {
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
struct C_5fddf0_4 {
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
struct C_5fddf0_5 {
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
struct C_5fddf0_6 {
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
struct C_5fddf0_7 {
    void* m0;
    Owner* m8;
};
struct C_5fddf0_9 {
    char _0[0x8];
    C_5fddf0_2* m8;
};
void C_5fddf0::f_5fddf0() {
    C_5fddf0_1* x0_1;
    C_5fddf0_2* x0_2;
    C_5fddf0_3* x0_3;
    C_5fddf0_4* x0_4;
    C_5fddf0_5* x0_5;
    C_5fddf0_6* x0_6;
    Owner* x20_1;
    bool x8_11;
    C_5fddf0_1* x8_3;
    void* x8_801;
    C_5fddf0_7 fr0;
    sub_05feec0();
    m1120 = 0;
    x0_1 = m10f0;
    x8_801 = m1110;
    x20_1 = m1118;
    fr0.m0 = x8_801;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->sub_1055830(1, &fr0, 0.0f);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
    x8_3 = m10f0;
    if ((int)x8_3->mb8 >= 2) {
        x0_2 = x8_3->ma0->m8;
        if (x0_2) {
            x0_2->v15();
        }
    }
    x0_3 = m1128;
    x0_3->v21(0);
    x0_4 = m15e0;
    x0_4->v21(0);
    x0_5 = m15f0;
    x8_11 = isActive((const void*)x0_5);
    x0_5->m40 = x0_5->m40 & 0xfffffffe;
    if (x8_11 != isActive((const void*)x0_5)) {
        [&]() INLINE noexcept { x0_5->v10(); }();
    }
    x0_6 = m1588;
    x0_6->v24();
    m15d4 = 0;
    m15d8 = 0;
    m15c0 = nullptr;
    m1618 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m1610 = *(void**)&nn::util::Vector3f::ConstantZero;
    put16(m1620, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1560 = 4369;
    m1640 = 0;
    m1564 = -1.0f;
    m1568 = 0xffff0000;
    m156c = -1.0f;
    m1570 = 0xffff0000;
    m1150.sub_05fef30(0);
}
}

namespace at_5fdfd0 {
struct C_5fdfd0_0 {
    char _0[0x1560];
    unsigned char m1560;
};
unsigned sub_05fc5f0(unsigned);
unsigned f_5fdfd0(C_5fdfd0_0* x0) {
    if (x0->m1560 - 13 < 2u) {
        return 0;
    }
    return sub_05fc5f0((unsigned)(unsigned long)x0);
}
}

namespace at_5fe7f0 {
struct C_5fe7f0_0;
struct C_5fe7f0_1;
struct C_5fe7f0_0 {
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
    void sub_0131030(unsigned);
    char _8[0xc2];
    unsigned short mca;
};
struct C_5fe7f0_1 {
    char _0[0x1560];
    unsigned char m1560;
    char _1561[0x27];
    C_5fe7f0_0* m1588;
};
void sub_05fccc0(unsigned, unsigned, void*, unsigned);
unsigned long f_5fe7f0(C_5fe7f0_1* x0, unsigned long x1, void* x2, unsigned p3) {
    sub_05fccc0((unsigned)(unsigned long)x0, (unsigned)x1, x2, p3 & 1);
    x0->m1588->v24();
    x0->m1560 = 5;
    x0->m1588->sub_0131030(3);
    C_5fe7f0_0* x8_4 = x0->m1588;
    x8_4->mca = x8_4->mca | 8;
    return 1;
}
}

namespace at_5fe850 {
struct C_5fe850;
struct C_5fe850_1;
struct C_5fe850_2;
struct C_5fe850_3;
struct C_5fe850_4;
struct C_5fe850 {
    void sub_05fe8f0(void*, void*);
    void sub_05fede0(void*, void*);
    void f_5fe850(void* x1, C_5fe850_3* x2);
    char _0[0x1588];
    C_5fe850_2* m1588;
};
struct C_5fe850_1 {
    void* m0;
    void* m8;
    Wide m10;
    void* m20;
    void* m28;
};
struct C_5fe850_2 {
    char _0[0xc0];
    unsigned long mc0;
};
struct C_5fe850_3 {
    char _0[0x20];
    C_5fe850_4* m20;
    char _28[0x8];
    void* m30;
    void* m38;
};
struct C_5fe850_4 {
    char _0[0xd];
    unsigned char md;
};
extern char data_16cca79;
void C_5fe850::f_5fe850(void* x1, C_5fe850_3* x2) {
    C_5fe850_2* x8_1 = m1588;
    if ((int)*(short*)((char*)x8_1 + 196) < (int)*(short*)((char*)x8_1 + 198)) {
        return;
    }
    x8_1->mc0 = 0xa00003dcccccdul;
    if ((x2->m20->md | 8) == 13) {
        sub_05fe8f0(x1, x2);
        return;
    }
    C_5fe850_1 fr0;
    fr0.m8 = x2->m38;
    void* x10_3 = x2->m30;
    put16(fr0.m10, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
    void* x8_8 = *(void**)&nn::util::Vector3f::ConstantOne;
    void* x9_7 = *(void**)((char*)&nn::util::Vector3f::ConstantOne + 8);
    fr0.m0 = x10_3;
    fr0.m20 = x8_8;
    fr0.m28 = x9_7;
    sub_05fede0(&data_16cca79, &fr0);
}
}

namespace at_5fede0 {
struct C_5fede0;
struct C_5fede0_1;
struct C_5fede0_2;
struct C_5fede0_3;
struct C_5fede0_4;
struct C_5fede0_5;
struct C_5fede0_6;
struct C_5fede0 {
    void f_5fede0(void* x1, C_5fede0_6* x2);
    char _0[0x1578];
    C_5fede0_3* m1578;
};
struct C_5fede0_1 {
    void* m0;
    unsigned long m8;
};
struct C_5fede0_2 {
    void* m0;
    void* m8;
};
struct C_5fede0_3 {
    char _0[0x58];
    C_5fede0_5* m58;
    char _60[0x8];
    C_5fede0_4* m68;
};
struct C_5fede0_4 {
    char _0[0x30];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
struct C_5fede0_5 {
    void sub_10d3850(void*, void*);
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
struct C_5fede0_6 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern char data_16dc7b9;
void C_5fede0::f_5fede0(void* x1, C_5fede0_6* x2) {
    void* x0_1;
    C_5fede0_1 fr10;
    C_5fede0_2 fr0;
    C_5fede0_3* x19_1 = m1578;
    if (x19_1->m58) {
        C_5fede0_4* x8_2 = x19_1->m68;
        void* x9_1 = x2->m18;
        x8_2->m58 = x2->m28;
        void* x10_2 = x2->m10;
        x8_2->m50 = x2->m20;
        x8_2->m38 = x2->m8;
        x8_2->m48 = x9_1;
        x8_2->m40 = x10_2;
        x8_2->m30 = x2->m0;
        x19_1 = m1578;
    }
    fr0.m0 = x1;
    if (!x1) {
        x0_1 = nullptr;
    } else {
        x0_1 = (void*)(__builtin_strlen((char*)x1));
    }
    fr0.m8 = x0_1;
    C_5fede0_5* x0_2 = x19_1->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
        C_5fede0_5* x0_3 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4410(&fr10, &fr0);
        C_5fede0_5* x0_4 = x19_1->m58;
        if (x0_4) {
            x0_4->sub_10d3850(&data_16dc7b9, &fr0);
        }
    }
}
}

namespace at_5feec0 {
struct C_5feec0;
struct C_5feec0_1;
struct C_5feec0_2;
struct C_5feec0_3;
struct C_5feec0 {
    void f_5feec0();
    char _0[0xff0];
    void* mff0;
    C_5feec0_3* mff8;
};
struct C_5feec0_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_5feec0_2 {
    void sub_05ff0f0(void*);
    void* m0;
    C_5feec0_3* m8;
};
struct C_5feec0_3 {
    void sub_05fbf10();
};
void C_5feec0::f_5feec0() {
    C_5feec0_1 frh;
    C_5feec0_2 fr0;
    void* x8_1 = mff0;
    C_5feec0_3* x19_1 = mff8;
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    frh.m0 = 33554496;
    fr0.sub_05ff0f0(&frh);
    x19_1->sub_05fbf10();
}
}

namespace at_5ff570 {
struct C_5ff570_4;
struct C_5ff570;
struct C_5ff570_1;
struct C_5ff570_2;
struct C_5ff570_3;
struct C_5ff570_4 {
    void sub_05fef30(unsigned);
    void* sub_05ff6f0();
};
struct C_5ff570 {
    void f_5ff570();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x158];
    C_5ff570_4 m1150;
    char _1151[0xc];
    unsigned char m115d;
    char _115e[0x402];
    unsigned char m1560;
    unsigned char m1561;
    char _1562[0x26];
    C_5ff570_1* m1588;
};
struct C_5ff570_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_5ff570_2 {
    char _0[0x8];
};
struct C_5ff570_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_5ff570_3 data_1cc6e88;
void C_5ff570::f_5ff570() {
    C_5ff570_2 fr8;
    unsigned x1_1 = m1560;
    C_5ff570_1* x0_1 = m1588;
    if (x1_1 - 13 <= 1) {
        x0_1->mcc = 0;
        x1_1 = m1560;
    } else {
        unsigned char x8_17 = topStep(x0_1->mcc);
        if (x0_1->mdb < x8_17) {
            unsigned x0_6 = x0_1->sub_01310e0(m115d);
            x1_1 = x0_6;
            m1560 = x0_6;
        }
    }
    if ((x1_1 & 255) <= 16) {
        if (m115d != (unsigned char)x1_1) {
            m1150.sub_05fef30(x1_1);
        }
        m1560 = 17;
    }
    void* x0_5 = m1150.sub_05ff6f0();
    if (m1588->mdb != 0) {
        void* x0_4 = mff0;
        float s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr8, x0_4, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, s1_1);
    }
    unsigned x9_2 = m1561;
    if (x9_2 <= 16) {
        m1560 = x9_2;
        m1561 = 17;
    }
}
}

}
// family 0x05f2620 _ZN3per9at_5f26208f_5f2620EPNS0_10C_5f2620_1EPvj
// family 0x05f28f0 _ZN3per9at_5f28f08f_5f28f0EPNS0_10C_5f28f0_0EPNS0_10C_5f28f0_1EPvjj
// family 0x05f3150 _ZN3per9at_5f31508C_5f31508f_5f3150Ev
// family 0x05f3170 _ZN3per9at_5f31708C_5f31708f_5f3170Ev
// family 0x05f3250 _ZN3per9at_5f32508C_5f32508f_5f3250Ev
// family 0x05f3570 _ZN3per9at_5f35708C_5f35708f_5f3570Eh
// family 0x05f35c0 _ZN3per9at_5f35c08C_5f35c08f_5f35c0Ev
// family 0x05f3870 _ZN3per9at_5f38708C_5f38708f_5f3870Ev
// family 0x05f38a0 _ZN3per9at_5f38a08C_5f38a08f_5f38a0Ev
// family 0x05f38e0 _ZN3per9at_5f38e08C_5f38e08f_5f38e0Ev
// family 0x05f3930 _ZN3per9at_5f39308C_5f39308f_5f3930Ej
// family 0x05f3990 _ZN3per9at_5f39908C_5f39908f_5f3990Ev
// family 0x05f39a0 _ZN3per9at_5f39a08C_5f39a08f_5f39a0Ev
// family 0x05f3cd0 _ZN3per9at_5f3cd08C_5f3cd08f_5f3cd0Ev
// family 0x05f44f0 _ZN3per9at_5f44f08C_5f44f08f_5f44f0Ev
// family 0x05f4520 _ZN3per9at_5f45208f_5f4520EPNS0_10C_5f4520_2E
// family 0x05f4880 _ZN3per9at_5f48808C_5f48808f_5f4880Ev
// family 0x05f4950 _ZN3per9at_5f49508C_5f49508f_5f4950Ev
// family 0x05f49c0 _ZN3per9at_5f49c08C_5f49c08f_5f49c0Ev
// family 0x05f4a10 _ZN3per9at_5f4a108C_5f4a108f_5f4a10Ej
// family 0x05f4a50 _ZN3per9at_5f4a508C_5f4a508f_5f4a50Ev
// family 0x05f4aa0 _ZN3per9at_5f4aa08C_5f4aa08f_5f4aa0Ev
// family 0x05f4af0 _ZN3per9at_5f4af08C_5f4af08f_5f4af0Ej
// family 0x05f4b10 _ZN3per9at_5f4b108C_5f4b108f_5f4b10Ev
// family 0x05f4d30 _ZN3per9at_5f4d308C_5f4d308f_5f4d30Ev
// family 0x05f4d80 _ZN3per9at_5f4d808C_5f4d808f_5f4d80Ev
// family 0x05f5300 _ZN3per9at_5f53008C_5f53008f_5f5300Ev
// family 0x05f5c90 _ZN3per9at_5f5c908C_5f5c908f_5f5c90Ev
// family 0x05f5f90 _ZN3per9at_5f5f908f_5f5f90Ev
// family 0x05f5ff0 _ZN3per9at_5f5ff08C_5f5ff08f_5f5ff0EPv
// family 0x05f6100 _ZN3per9at_5f61008f_5f6100EPvS1_
// family 0x05fd8a0 _ZN3per9at_5fd8a08C_5fd8a08f_5fd8a0Ev
// family 0x05fddf0 _ZN3per9at_5fddf08C_5fddf08f_5fddf0Ev
// family 0x05fdfd0 _ZN3per9at_5fdfd08f_5fdfd0EPNS0_10C_5fdfd0_0E
// family 0x05fe7f0 _ZN3per9at_5fe7f08f_5fe7f0EPNS0_10C_5fe7f0_1EmPvj
// family 0x05fe850 _ZN3per9at_5fe8508C_5fe8508f_5fe850EPvPNS0_10C_5fe850_3E
// family 0x05fede0 _ZN3per9at_5fede08C_5fede08f_5fede0EPvPNS0_10C_5fede0_6E
// family 0x05feec0 _ZN3per9at_5feec08C_5feec08f_5feec0Ev
// family 0x05ff570 _ZN3per9at_5ff5708C_5ff5708f_5ff570Ev
