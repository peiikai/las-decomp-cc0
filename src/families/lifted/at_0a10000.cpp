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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; static char ConstantZero; };
}}

namespace per {
namespace at_a103b0 {
struct C_a103b0;
struct C_a103b0_1;
struct C_a103b0_2;
struct C_a103b0 {
    C_a103b0_1 f_a103b0();
    char _0[0x8];
    C_a103b0_2* m8;
};
struct C_a103b0_1 {
    C_a103b0_1() {}
    C_a103b0_1(const C_a103b0_1&);
    void* m0;
};
struct C_a103b0_2 {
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
    char _8[0x38];
    unsigned m40;
};
C_a103b0_1 C_a103b0::f_a103b0() {
    C_a103b0_1 result;
    C_a103b0_2* x0_1 = m8;
    if ((x0_1->m40 & 1073742103) == 279) {
        x0_1->v37();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_a105c0 {
struct C_a105c0;
struct C_a105c0_1;
struct C_a105c0_2;
struct C_a105c0 {
    void f_a105c0(C_a105c0_1* x1, C_a105c0_2* x2);
    char _0[0x2b8];
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
};
struct C_a105c0_1 {
    void* m0;
    Owner* m8;
};
struct C_a105c0_2 {
    void* m0;
    Owner* m8;
};
void C_a105c0::f_a105c0(C_a105c0_1* x1, C_a105c0_2* x2) {
    void* x9_2;
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_weak();
    }
    Owner* x0_1 = m2c0;
    m2b8 = x9_1;
    m2c0 = x8_1;
    if (!x0_1) {
        x9_2 = x2->m0;
    } else {
        x0_1->__release_weak();
        x9_2 = x2->m0;
    }
    Owner* x8_2 = x2->m8;
    if (x8_2) {
        x8_2->__add_weak();
    }
    Owner* x0_2 = m2d0;
    m2c8 = x9_2;
    m2d0 = x8_2;
    if (!x0_2) {
        return;
    }
    x0_2->__release_weak();
}
}

namespace at_a10fd0 {
struct C_a10fd0_1;
struct C_a10fd0;
struct C_a10fd0_1 {
    void sub_0a0f9f0(unsigned);
};
struct C_a10fd0 {
    void f_a10fd0();
    char _0[0x2d8];
    unsigned char m2d8;
    char _2d9[0x7];
    C_a10fd0_1 m2e0;
};
void C_a10fd0::f_a10fd0() {
    if (m2d8 == 0) {
        m2e0.sub_0a0f9f0(1);
        return;
    }
}
}

namespace at_a10ff0 {
struct C_a10ff0;
struct C_a10ff0_1;
struct C_a10ff0_2;
struct C_a10ff0_3;
struct C_a10ff0 {
    void f_a10ff0();
    char _0[0x2a8];
    C_a10ff0_3* m2a8;
    char _2b0[0x8];
    C_a10ff0_1* m2b8;
    Owner* m2c0;
    char _2c8[0x14];
    float m2dc;
};
struct C_a10ff0_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a10ff0_2 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
struct C_a10ff0_3 {
    char _0[0x1a8];
    C_a10ff0_2* m1a8;
    Owner* m1b0;
};
void C_a10ff0::f_a10ff0() {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x21_2;
    Owner* x21_3;
    C_a10ff0_1* x22_1;
    Owner* x22_2;
    C_a10ff0_2* x24_1;
    C_a10ff0_2* x8_15;
    C_a10ff0_3* x8_7;
    void* x8_9;
    C_a10ff0_3* x9_10;
    x0_1 = m2c0;
    if (!x0_1) {
        x0_2 = nullptr;
    } else {
        x0_2 = x0_1->lock();
    }
    if (!x0_2) {
        x22_1 = nullptr;
    } else {
        x22_1 = m2b8;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_2))) {
        x8_7 = m2a8;
        x24_1 = x8_7->m1a8;
        x21_2 = x8_7->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        x8_9 = x22_1->m80;
        x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        x0_3 = x24_1->mb0;
        x24_1->ma8 = x8_9;
        x24_1->mb0 = x22_2;
        if (x0_3) {
            x0_3->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
La1110c:;
            x21_2->__release_shared();
        }
        x9_10 = m2a8;
        x8_15 = x9_10->m1a8;
        x21_3 = x9_10->m1b0;
        if (x21_3) {
            x21_3->__add_shared();
            x8_15->mf6 = 1;
            x21_3->__release_shared();
        } else {
            x8_15->mf6 = 1;
        }
    }
    m2dc = 0.6f;
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_a11c00 {
struct Own;
struct C_a11c00;
struct C_a11c00_1;
struct C_a11c00_2;
struct C_a11c00_3;
struct C_a11c00_4;
struct C_a11c00_5;
struct C_a11c00 {
    void f_a11c00();
    char _0[0x2a8];
    C_a11c00_3* m2a8;
    char _2b0[0x18];
    void* m2c8;
};
struct C_a11c00_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_a11c00_2 {
    void* m0;
    unsigned long m8;
};
struct C_a11c00_3 {
    char _0[0x1a8];
    C_a11c00_5* m1a8;
    Owner* m1b0;
};
struct C_a11c00_4 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a11c00_5 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16ccfe9;
void C_a11c00::f_a11c00() {
    C_a11c00_1 fr10;
    C_a11c00_2 fr0;
    C_a11c00_3* x0_1 = m2a8;
    fr0.m0 = &data_16ccfe9;
    fr0.m8 = 7;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m2c8)->lock();
    C_a11c00_4* x22_1 = (C_a11c00_4*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s)) {
        C_a11c00_3* x8_10 = m2a8;
        C_a11c00_5* x24_1 = x8_10->m1a8;
        Owner* x21_2 = x8_10->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        void* x8_12 = x22_1->m80;
        Owner* x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        Owner* x0_4 = x24_1->mb0;
        x24_1->ma8 = x8_12;
        x24_1->mb0 = x22_2;
        if (x0_4) {
            x0_4->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
            x21_2->__release_shared();
        }
        C_a11c00_3* x9_11 = m2a8;
        C_a11c00_5* x8_18 = x9_11->m1a8;
        Owner* x20_2 = x9_11->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_18->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_18->mf6 = 1;
        }
    }
}
}

namespace at_a121d0 {
struct Own;
struct C_a121d0;
struct C_a121d0_1;
struct C_a121d0_2;
struct C_a121d0_3;
struct C_a121d0_4;
struct C_a121d0_5;
struct C_a121d0 {
    void f_a121d0();
    char _0[0x2a8];
    C_a121d0_3* m2a8;
    char _2b0[0x18];
    void* m2c8;
};
struct C_a121d0_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_a121d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a121d0_3 {
    char _0[0x1a8];
    C_a121d0_5* m1a8;
    Owner* m1b0;
};
struct C_a121d0_4 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a121d0_5 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16e3462;
void C_a121d0::f_a121d0() {
    C_a121d0_1 fr10;
    C_a121d0_2 fr0;
    C_a121d0_3* x0_1 = m2a8;
    fr0.m0 = &data_16e3462;
    fr0.m8 = 5;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    Owner* x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m2c8)->lock();
    C_a121d0_4* x22_1 = (C_a121d0_4*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s)) {
        C_a121d0_3* x8_10 = m2a8;
        C_a121d0_5* x24_1 = x8_10->m1a8;
        Owner* x21_2 = x8_10->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        void* x8_12 = x22_1->m80;
        Owner* x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        Owner* x0_4 = x24_1->mb0;
        x24_1->ma8 = x8_12;
        x24_1->mb0 = x22_2;
        if (x0_4) {
            x0_4->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
            x21_2->__release_shared();
        }
        C_a121d0_3* x9_11 = m2a8;
        C_a121d0_5* x8_18 = x9_11->m1a8;
        Owner* x20_2 = x9_11->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_18->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_18->mf6 = 1;
        }
    }
}
}

namespace at_a12940 {
struct C_a12940;
struct C_a12940_1;
struct C_a12940_2;
struct C_a12940_3;
struct C_a12940_4;
struct C_a12940_5;
struct C_a12940 {
    void f_a12940();
    char _0[0x2a8];
    C_a12940_1* m2a8;
    char _2b0[0x8];
    C_a12940_2* m2b8;
    Owner* m2c0;
};
struct C_a12940_1 {
    char _0[0x1a8];
    C_a12940_3* m1a8;
    Owner* m1b0;
};
struct C_a12940_2 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a12940_3 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
struct C_a12940_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_a12940_5 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16d5b46;
void C_a12940::f_a12940() {
    C_a12940_1* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x21_2;
    C_a12940_2* x22_1;
    Owner* x22_2;
    C_a12940_3* x24_1;
    C_a12940_1* x8_10;
    void* x8_12;
    C_a12940_3* x8_18;
    C_a12940_1* x9_11;
    C_a12940_4 fr10;
    C_a12940_5 fr0;
    x0_1 = m2a8;
    fr0.m0 = &data_16d5b46;
    fr0.m8 = 4;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    x0_2 = m2c0;
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = x0_2->lock();
    }
    if (!x0_3) {
        x22_1 = nullptr;
    } else {
        x22_1 = m2b8;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_3))) {
        x8_10 = m2a8;
        x24_1 = x8_10->m1a8;
        x21_2 = x8_10->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        x8_12 = x22_1->m80;
        x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        x0_4 = x24_1->mb0;
        x24_1->ma8 = x8_12;
        x24_1->mb0 = x22_2;
        if (x0_4) {
            x0_4->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
La12a7c:;
            x21_2->__release_shared();
        }
        x9_11 = m2a8;
        x8_18 = x9_11->m1a8;
        x20_2 = x9_11->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_18->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_18->mf6 = 1;
        }
    }
    if (x0_3) {
        x0_3->__release_shared();
    }
}
}

namespace at_a12ee0 {
struct C_a12ee0;
struct C_a12ee0_1;
struct C_a12ee0_2;
struct C_a12ee0_3;
struct C_a12ee0 {
    void f_a12ee0();
    char _0[0x2a8];
    C_a12ee0_3* m2a8;
    char _2b0[0x8];
    C_a12ee0_1* m2b8;
    Owner* m2c0;
};
struct C_a12ee0_1 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a12ee0_2 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
struct C_a12ee0_3 {
    char _0[0x1a8];
    C_a12ee0_2* m1a8;
    Owner* m1b0;
};
void C_a12ee0::f_a12ee0() {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x20_2;
    Owner* x21_2;
    C_a12ee0_1* x22_1;
    Owner* x22_2;
    C_a12ee0_2* x24_1;
    C_a12ee0_2* x8_13;
    C_a12ee0_3* x8_5;
    void* x8_7;
    C_a12ee0_3* x9_10;
    x0_1 = m2c0;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x22_1 = nullptr;
    } else {
        x22_1 = m2b8;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_2))) {
        x8_5 = m2a8;
        x24_1 = x8_5->m1a8;
        x21_2 = x8_5->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        x8_7 = x22_1->m80;
        x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        x0_3 = x24_1->mb0;
        x24_1->ma8 = x8_7;
        x24_1->mb0 = x22_2;
        if (x0_3) {
            x0_3->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
La12fdc:;
            x21_2->__release_shared();
        }
        x9_10 = m2a8;
        x8_13 = x9_10->m1a8;
        x20_2 = x9_10->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_13->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_13->mf6 = 1;
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_a13110 {
struct C_a13110_2;
struct C_a13110;
struct C_a13110_1;
struct C_a13110_2 {
    void sub_0a0f9f0(unsigned);
};
struct C_a13110 {
    void f_a13110();
    char _0[0x2b8];
    C_a13110_1* m2b8;
    Owner* m2c0;
    char _2c8[0x10];
    unsigned char m2d8;
    char _2d9[0x7];
    C_a13110_2 m2e0;
};
struct C_a13110_1 {
    char _0[0x2ed];
    unsigned char m2ed;
};
void C_a13110::f_a13110() {
    Owner* x0_3;
    C_a13110_1* x22_1;
    if (m2d8 == 0) {
        Owner* x0_1 = m2c0;
        if (!x0_1) {
            x0_3 = nullptr;
        } else {
            x0_3 = x0_1->lock();
        }
        if (!x0_3) {
            x22_1 = nullptr;
        } else {
            x22_1 = m2b8;
        }
        if (!isAlive(Copy((const void*)x22_1, (Owner*)x0_3))) {
            m2e0.sub_0a0f9f0(0);
        } else {
            if (x22_1->m2ed == 2) {
                m2e0.sub_0a0f9f0(6);
            }
        }
        if (x0_3) {
            x0_3->__release_shared();
        }
        return;
    }
    m2e0.sub_0a0f9f0(0);
}
}

namespace at_a13240 {
struct C_a13240;
struct C_a13240_1;
struct C_a13240_2;
struct C_a13240_3;
struct C_a13240_4;
struct C_a13240_5;
struct C_a13240 {
    void f_a13240(unsigned char p1);
    char _0[0x2a8];
    C_a13240_1* m2a8;
    char _2b0[0x8];
    C_a13240_2* m2b8;
    Owner* m2c0;
};
struct C_a13240_1 {
    char _0[0x1a8];
    C_a13240_3* m1a8;
    Owner* m1b0;
};
struct C_a13240_2 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a13240_3 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
struct C_a13240_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_a13240_5 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16ba4da;
void C_a13240::f_a13240(unsigned char p1) {
    C_a13240_1* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x21_2;
    C_a13240_2* x22_1;
    Owner* x22_2;
    C_a13240_3* x24_1;
    void* x8_10;
    C_a13240_3* x8_16;
    C_a13240_1* x8_8;
    C_a13240_1* x9_14;
    C_a13240_4 fr10;
    C_a13240_5 fr0;
    x0_1 = m2a8;
    fr0.m0 = &data_16ba4da;
    fr0.m8 = 5;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, (p1 == 5 ? -1.0f : 0.0f));
    x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    x0_2 = m2c0;
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = x0_2->lock();
    }
    if (!x0_3) {
        x22_1 = nullptr;
    } else {
        x22_1 = m2b8;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_3))) {
        x8_8 = m2a8;
        x24_1 = x8_8->m1a8;
        x21_2 = x8_8->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        x8_10 = x22_1->m80;
        x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        x0_4 = x24_1->mb0;
        x24_1->ma8 = x8_10;
        x24_1->mb0 = x22_2;
        if (x0_4) {
            x0_4->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
La1338c:;
            x21_2->__release_shared();
        }
        x9_14 = m2a8;
        x8_16 = x9_14->m1a8;
        x20_2 = x9_14->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_16->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_16->mf6 = 1;
        }
    }
    if (x0_3) {
        x0_3->__release_shared();
    }
}
}

namespace at_a14020 {
struct C_a14020;
struct C_a14020_1;
struct C_a14020_2;
struct C_a14020_3;
struct C_a14020_4;
struct C_a14020_5;
struct C_a14020 {
    void f_a14020();
    char _0[0x2a8];
    C_a14020_1* m2a8;
    char _2b0[0x8];
    C_a14020_2* m2b8;
    Owner* m2c0;
};
struct C_a14020_1 {
    char _0[0x1a8];
    C_a14020_3* m1a8;
    Owner* m1b0;
};
struct C_a14020_2 {
    char _0[0x80];
    void* m80;
    Owner* m88;
};
struct C_a14020_3 {
    char _0[0xa8];
    void* ma8;
    Owner* mb0;
    char _b8[0x8];
    Wide mc0;
    char _d0[0x26];
    unsigned char mf6;
};
struct C_a14020_4 {
    char _0[0x8];
    Owner* m8;
};
struct C_a14020_5 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_25(void*, void*, void*, unsigned, float) __asm__("placedv:25");
extern char data_16dc49e;
void C_a14020::f_a14020() {
    C_a14020_1* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x21_2;
    C_a14020_2* x22_1;
    Owner* x22_2;
    C_a14020_3* x24_1;
    C_a14020_1* x8_10;
    void* x8_12;
    C_a14020_3* x8_18;
    C_a14020_1* x9_11;
    C_a14020_4 fr10;
    C_a14020_5 fr0;
    x0_1 = m2a8;
    fr0.m0 = &data_16dc49e;
    fr0.m8 = 6;
    put<25, unsigned long, unsigned, float>(&fr10, x0_1, (unsigned long)&fr0, 1, -1.0f);
    x19_1 = fr10.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    x0_2 = m2c0;
    if (!x0_2) {
        x0_3 = nullptr;
    } else {
        x0_3 = x0_2->lock();
    }
    if (!x0_3) {
        x22_1 = nullptr;
    } else {
        x22_1 = m2b8;
    }
    if (isAlive(Copy((const void*)x22_1, (Owner*)x0_3))) {
        x8_10 = m2a8;
        x24_1 = x8_10->m1a8;
        x21_2 = x8_10->m1b0;
        if (x21_2) {
            x21_2->__add_shared();
        }
        x8_12 = x22_1->m80;
        x22_2 = x22_1->m88;
        if (x22_2) {
            x22_2->__add_shared();
            x22_2->__add_weak();
        }
        x0_4 = x24_1->mb0;
        x24_1->ma8 = x8_12;
        x24_1->mb0 = x22_2;
        if (x0_4) {
            x0_4->__release_weak();
        }
        put16(x24_1->mc0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        if (x22_2) {
            x22_2->__release_shared();
        }
        if (x21_2) {
La1415c:;
            x21_2->__release_shared();
        }
        x9_11 = m2a8;
        x8_18 = x9_11->m1a8;
        x20_2 = x9_11->m1b0;
        if (x20_2) {
            x20_2->__add_shared();
            x8_18->mf6 = 1;
            x20_2->__release_shared();
        } else {
            x8_18->mf6 = 1;
        }
    }
    if (x0_3) {
        x0_3->__release_shared();
    }
}
}

namespace at_a14cc0 {
struct Own;
struct C_a14cc0;
struct C_a14cc0_1;
struct C_a14cc0_2;
struct C_a14cc0_3;
struct C_a14cc0 {
    C_a14cc0_1 f_a14cc0(void* x1, void* x2, void* x3);
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
};
struct C_a14cc0_1 {
    C_a14cc0_1() {}
    C_a14cc0_1(const C_a14cc0_1&);
    void* m0;
    Owner* m8;
};
struct C_a14cc0_2 {
    void* m0;
    Owner* m8;
};
struct C_a14cc0_3 {
    void sub_105c140(void*, void*, void*, void*, void*);
    void* m0;
    Owner* m8;
};
void sub_094b0c0();
void lib_placed_sub_094b0c0(void*, void*, void*, void*, void*) __asm__("placed:sub_094b0c0");
extern char data_16dac12;
C_a14cc0_1 C_a14cc0::f_a14cc0(void* x1, void* x2, void* x3) {
    Owner* x20_2;
    Owner* x20_3;
    Owner* x21_1;
    Owner* x21_2;
    void* x8_2;
    void* x8_5;
    void* x8_6;
    Owner* x9_3;
    Owner* x9_4;
    C_a14cc0_1 result;
    C_a14cc0_2 fr10;
    C_a14cc0_3 fr0;
    new (&fr10) Ret(((Ret (*)(unsigned long, unsigned long, unsigned long, unsigned long))sub_094b0c0)((unsigned long)this, (unsigned long)x1, (unsigned long)x2, (unsigned long)x3));
    x8_2 = fr10.m0;
    x21_1 = fr10.m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_2, (Owner*)x21_1))) {
        {
        auto c4_ = [&]() INLINE {
            Owner* x20_4e = fr10.m8;
            if (x20_4e) {
                x20_4e->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        fr0.sub_105c140(fr10.m0, &data_16dac12, (void*)(&nn::util::Vector3f::ConstantZero), (void*)(&nn::util::Quaternion::ConstantIdentity), (void*)(&nn::util::Vector3f::ConstantOne));
        c4.on = false;
        }
        x8_5 = fr0.m0;
        x9_3 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        x21_2 = m2e8;
        m2e0 = x8_5;
        m2e8 = x9_3;
        if (x21_2) {
            x21_2->__release_shared();
        }
        x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        x8_6 = fr10.m0;
        x9_4 = fr10.m8;
        fr10.m0 = nullptr;
        fr10.m8 = nullptr;
        result.m0 = x8_6;
        result.m8 = x9_4;
    } else {
        x20_3 = fr10.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    return result;
}
}

namespace at_a16430 {
struct C_a16430;
struct C_a16430_1;
struct C_a16430 {
    void f_a16430();
    char _0[0x8];
    C_a16430_1* m8;
};
struct C_a16430_1 {
    char _0[0x2f0];
    unsigned char m2f0;
};
void C_a16430::f_a16430() {
    m8->m2f0 = 1;
}
}

namespace at_a16690 {
struct C_a16690;
struct C_a16690_1;
struct C_a16690_2;
struct C_a16690_3;
struct C_a16690_4;
struct C_a16690 {
    unsigned f_a16690();
    C_a16690_2* m0;
    C_a16690_1* m8;
};
struct C_a16690_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a16690_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x2ac];
    unsigned char m2f0;
};
struct C_a16690_3 {
    unsigned sub_0a169b0();
};
struct C_a16690_4 {
    void sub_0a16850(void*);
    C_a16690_3* m0;
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_a16690::f_a16690() {
    C_a16690_1* x19_1;
    Owner* x19_2;
    unsigned x19_3;
    bool x20_2;
    Owner* x20_3;
    unsigned x21_1;
    C_a16690_2* x8_1;
    C_a16690_3* x8_5;
    C_a16690_4 fr0;
    x8_1 = m0;
    x19_1 = m8;
    if (!x19_1) {
        goto La166c4;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
La166c4:;
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        goto La16754;
    }
n3:;
    x21_1 = m0->m2f0;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto La167cc;
    }
La166f4:;
    if (x21_1 != 0) {
        goto La16770;
    }
La166f8:;
    fr0.sub_0a16850(m0);
    x8_5 = fr0.m0;
    x19_2 = fr0.m8;
    if (x19_2) {
        goto La1678c;
    }
La1670c:;
    x20_2 = isAlive((const void*)x8_5);
    if (x19_2) {
        goto La167ec;
    }
La16738:;
    if (!x20_2) {
        goto La16808;
    }
La1673c:;
    x19_3 = fr0.m0->sub_0a169b0();
    goto tail1;
La16754:;
    if (x19_1) {
        goto La167b0;
    }
La16770:;
    x19_3 = 1;
La16774:;
    return (unsigned long)(x19_3 & 1);
La1678c:;
    x19_2->__add_shared();
    goto La1670c;
La167b0:;
    ((Owner*)x19_1)->__release_shared();
    goto La16770;
La167cc:;
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
    if (x21_1 != 0) {
        goto La16770;
    }
    goto La166f8;
La167ec:;
    x19_2->__release_shared();
    goto La16738;
La16808:;
    x19_3 = 1;
tail1:;
    x20_3 = fr0.m8;
    if (!x20_3) {
        goto La16774;
    }
n17:;
    x20_3->__release_shared();
    goto La16774;
}
}

namespace at_a19240 {
struct C_a19240_0;
struct C_a19240_1;
struct C_a19240_2;
struct C_a19240_3;
struct C_a19240_4;
struct C_a19240_5;
struct C_a19240_6;
struct C_a19240_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a19240_1 {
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
struct C_a19240_2 {
    C_a19240_2() {}
    C_a19240_2(const C_a19240_2&);
    void* m0;
    void* m8;
};
struct C_a19240_3 {
    void* m0;
    unsigned long m8;
};
struct C_a19240_4 {
    char _0[0x48];
    C_a19240_1* m48;
    Owner* m50;
};
struct C_a19240_5 {
    unsigned char m0;
};
struct C_a19240_6 {
    void* m0;
};
void sub_0952cc0();
unsigned sub_0f9dd40(void*, void*, void*);
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0952cc0(void*, void*, void*) __asm__("placed:sub_0952cc0");
extern char data_16d0aa2;
extern char data_16dc4b0;
extern char data_1b518a8;
extern C_a19240_5 data_1cb85e8;
extern __attribute__((aligned(8))) C_a19240_6 data_1cb85f0;
extern Single<16>* data_1cc3b88;
C_a19240_2 f_a19240(C_a19240_4* x0) {
    Owner* x0_1;
    unsigned x0_13;
    C_a19240_0* x0_2;
    unsigned x0_4;
    void* x21_1;
    C_a19240_0* x22_2;
    C_a19240_1* x23_1;
    C_a19240_0* x24_1;
    C_a19240_2 result;
    C_a19240_3 fr0;
    x21_1 = (void*)fresh<16,16>(data_1cc3b88);
    fr0.m0 = &data_16d0aa2;
    fr0.m8 = 9;
    x0_1 = x0->m50;
    if (!x0_1) {
        goto La19308;
    }
n2:;
    x0_2 = (C_a19240_0*)x0_1->lock();
    x22_2 = x0_2;
    if (!x0_2) {
        goto La19418;
    }
n3:;
    x23_1 = x0->m48;
La19298:;
    if (!((unsigned long)__atomic_load_n(&data_1cb85e8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb85e8) != 0) {
        goto n8;
    }
La192a8:;
    if (!x23_1) {
        goto La19344;
    }
La192ac:;
    {
    auto c11_ = [&]() INLINE {
        if (x22_2) {
            ((Owner*)x22_2)->__release_shared();
        }
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_4 = x23_1->v13(&data_1cb85f0);
    c11.on = false;
    }
    if (!(x0_4 >> 0 & 1)) {
        goto La19344;
    }
n6:;
    if (!x22_2) {
        goto La192e8;
    }
n7:;
    ((Owner*)x22_2)->__add_shared();
    x24_1 = x22_2;
    goto La19354;
La192e8:;
    x24_1 = nullptr;
    goto La19368;
La19308:;
    x22_2 = nullptr;
    x23_1 = nullptr;
    goto La19298;
n8:;
    data_1cb85f0.m0 = &data_1b518a8;
    __cxa_guard_release(&data_1cb85e8);
    if (x23_1) {
        goto La192ac;
    }
La19344:;
    x24_1 = nullptr;
    x23_1 = nullptr;
    if (!x22_2) {
        goto La19368;
    }
La19354:;
    ((Owner*)x22_2)->__release_shared();
La19368:;
    {
    auto c12_ = [&]() INLINE {
        if (x24_1) {
            ((Owner*)x24_1)->__release_shared();
        }
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_13 = sub_0f9dd40(x21_1, &fr0, x23_1);
    c12.on = false;
    }
    if (x24_1 && !__atomic_fetch_sub((unsigned long*)((char*)x24_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto La193f4;
    }
La19398:;
    if (x0_13 >> 0 & 1) {
        goto La19410;
    }
La1939c:;
    fr0.m0 = &data_16dc4b0;
    fr0.m8 = 10;
    new (&result) Ret(((Ret (*)(unsigned long, unsigned long))sub_0952cc0)((unsigned long)x0, (unsigned long)&fr0));
La193c0:;
    return result;
La193f4:;
    x24_1->v2();
    ((Owner*)x24_1)->__release_weak();
    if (!(x0_13 >> 0 & 1)) {
        goto La1939c;
    }
La19410:;
    result.m0 = nullptr;
    result.m8 = nullptr;
    goto La193c0;
La19418:;
    x23_1 = nullptr;
    goto La19298;
}
}

namespace at_a194a0 {
struct C_a194a0;
struct C_a194a0_1;
struct C_a194a0_2;
struct C_a194a0_3;
struct C_a194a0 {
    void sub_0954f80(void*);
    void f_a194a0(void* x1);
    char _0[0xe8];
    C_a194a0_1* me8;
    Owner* mf0;
};
struct C_a194a0_1 {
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
    virtual C_a194a0_2* v34();
};
struct C_a194a0_2 {
    C_a194a0_3* m0;
};
struct C_a194a0_3 {
    char _0[0xc0];
    void* mc0;
};
void C_a194a0::f_a194a0(void* x1) {
    C_a194a0_1* x0_1;
    C_a194a0_2* x0_2;
    unsigned x0_3;
    Owner* x19_1;
    x0_1 = me8;
    x19_1 = mf0;
    if (x19_1) {
        x19_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = x0_1->v34();
    cw.on = false;
    cw.on = true;
    x0_3 = ((unsigned (*)())x0_2->m0->mc0)();
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (!(x0_3 >> 0 & 1)) {
        return;
    }
    sub_0954f80(x1);
}
}

namespace at_a1a840 {
struct C_a1a840;
struct C_a1a840_1;
struct C_a1a840_2;
struct C_a1a840 {
    void sub_001de40();
    void f_a1a840();
    char _0[0x2a8];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    C_a1a840_1* m2c8;
    C_a1a840_1* m2d0;
    char _2d8[0x8];
    C_a1a840_2* m2e0;
    C_a1a840_2* m2e8;
};
struct C_a1a840_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_a1a840_2 {
    char _0[0x8];
    Owner* m8;
};
void C_a1a840::f_a1a840() {
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_a1a840_1* x20_3 = m2c8;
    C_a1a840_1* x21_1 = m2d0;
    if (x21_1 != x20_3) {
        Owner* x0_1 = x21_1[-1].m8;
        C_a1a840_1* x22_1 = x21_1 - 1;
        if (x0_1) {
            x0_1->__release_weak();
        }
        if (x22_1 != x20_3) {
            Owner* x0_2 = x21_1[-2].m8;
            C_a1a840_1* x22_2 = x21_1 - 2;
            if (x0_2) {
                x0_2->__release_weak();
            }
            if (x22_2 != x20_3) {
                do {
                    Owner* x0_6 = x21_1[-3].m8;
                    if (x0_6) {
                        x0_6->__release_weak();
                    }
                    x21_1 = x21_1 - 1;
                } while ((void*)(x20_3 + 2) != (void*)x21_1);
            }
        }
    }
    m2d0 = x20_3;
    C_a1a840_2* x20_4 = m2e0;
    C_a1a840_2* x21_2 = m2e8;
    if (x21_2 != x20_4) {
        Owner* x0_3 = x21_2[-1].m8;
        C_a1a840_2* x22_3 = x21_2 - 1;
        if (x0_3) {
            x0_3->__release_weak();
        }
        if (x22_3 != x20_4) {
            Owner* x0_4 = x21_2[-2].m8;
            C_a1a840_2* x22_4 = x21_2 - 2;
            if (x0_4) {
                x0_4->__release_weak();
            }
            if (x22_4 != x20_4) {
                do {
                    Owner* x0_7 = x21_2[-3].m8;
                    if (x0_7) {
                        x0_7->__release_weak();
                    }
                    x21_2 = x21_2 - 1;
                } while ((void*)(x20_4 + 2) != (void*)x21_2);
            }
        }
    }
    m2e8 = x20_4;
    sub_001de40();
}
}

namespace at_a1c9d0 {
struct C_a1c9d0;
struct C_a1c9d0_1;
struct C_a1c9d0_2;
struct C_a1c9d0 {
    void sub_0943e90(void*, void*, void*);
    void f_a1c9d0(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
    void* m300;
    void* m308;
};
struct C_a1c9d0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a1c9d0_2 {
    void* m0;
    void* m8;
};
extern char data_16d25e0;
extern char data_1bea2a0;
void C_a1c9d0::f_a1c9d0(void* x1) {
    C_a1c9d0_1 fr10;
    C_a1c9d0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d25e0;
    fr10.m8 = 10;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bea2a0;
    m2e0 = nullptr;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
}
}

namespace at_a1cdd0 {
struct C_a1cdd0;
struct C_a1cdd0_1;
struct C_a1cdd0 {
    void sub_0946ae0() noexcept;
    void f_a1cdd0() noexcept;
    char _0[0x2e0];
    void* m2e0;
    Owner* m2e8;
    void* m2f0;
    Owner* m2f8;
    C_a1cdd0_1* m300;
    Owner* m308;
};
struct C_a1cdd0_1 {
    void sub_0a21720();
};
void C_a1cdd0::f_a1cdd0() noexcept {
    m2e0 = nullptr;
    Owner* x20_1 = m2e8;
    m2e8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m2f0 = nullptr;
    Owner* x20_2 = m2f8;
    m2f8 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_a1cdd0_1* x0_1 = m300;
    if (x0_1) {
        x0_1->sub_0a21720();
        m300 = nullptr;
        Owner* x20_3 = m308;
        m308 = nullptr;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    sub_0946ae0();
}
}

namespace at_a1f6e0 {
struct C_a1f6e0;
struct C_a1f6e0_1;
struct C_a1f6e0 {
    void f_a1f6e0();
    char _0[0x8];
    C_a1f6e0_1* m8;
};
struct C_a1f6e0_1 {
    char _0[0x2f8];
    unsigned m2f8;
    char _2fc[0x19];
    unsigned char m315;
};
void C_a1f6e0::f_a1f6e0() {
    m8->m2f8 = 0;
    m8->m315 = 0;
}
}

namespace at_a1f940 {
struct C_a1f940;
struct C_a1f940_1;
struct C_a1f940 {
    unsigned long f_a1f940();
    char _0[0x8];
    C_a1f940_1* m8;
};
struct C_a1f940_1 {
    char _0[0x314];
    unsigned char m314;
};
unsigned long C_a1f940::f_a1f940() {
    return (unsigned long)(m8->m314 == 0);
}
}

}
// family 0x0a103b0 _ZN3per9at_a103b08C_a103b08f_a103b0Ev
// family 0x0a105c0 _ZN3per9at_a105c08C_a105c08f_a105c0EPNS0_10C_a105c0_1EPNS0_10C_a105c0_2E
// family 0x0a10fd0 _ZN3per9at_a10fd08C_a10fd08f_a10fd0Ev
// family 0x0a10ff0 _ZN3per9at_a10ff08C_a10ff08f_a10ff0Ev
// family 0x0a11c00 _ZN3per9at_a11c008C_a11c008f_a11c00Ev
// family 0x0a121d0 _ZN3per9at_a121d08C_a121d08f_a121d0Ev
// family 0x0a12940 _ZN3per9at_a129408C_a129408f_a12940Ev
// family 0x0a12ee0 _ZN3per9at_a12ee08C_a12ee08f_a12ee0Ev
// family 0x0a13110 _ZN3per9at_a131108C_a131108f_a13110Ev
// family 0x0a13240 _ZN3per9at_a132408C_a132408f_a13240Eh
// family 0x0a14020 _ZN3per9at_a140208C_a140208f_a14020Ev
// family 0x0a14cc0 _ZN3per9at_a14cc08C_a14cc08f_a14cc0EPvS2_S2_
// family 0x0a16430 _ZN3per9at_a164308C_a164308f_a16430Ev
// family 0x0a16690 _ZN3per9at_a166908C_a166908f_a16690Ev
// family 0x0a19240 _ZN3per9at_a192408f_a19240EPNS0_10C_a19240_4E
// family 0x0a194a0 _ZN3per9at_a194a08C_a194a08f_a194a0EPv
// family 0x0a1a840 _ZN3per9at_a1a8408C_a1a8408f_a1a840Ev
// family 0x0a1c9d0 _ZN3per9at_a1c9d08C_a1c9d08f_a1c9d0EPv
// family 0x0a1cdd0 _ZN3per9at_a1cdd08C_a1cdd08f_a1cdd0Ev
// family 0x0a1f6e0 _ZN3per9at_a1f6e08C_a1f6e08f_a1f6e0Ev
// family 0x0a1f940 _ZN3per9at_a1f9408C_a1f9408f_a1f940Ev
