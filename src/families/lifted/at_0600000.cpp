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
#include "actor/length.h"
#include "actor/random.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_603740 {
struct C_603740_0;
struct C_603740_1;
struct C_603740_2;
struct C_603740_0 {
    void* m0;
    Owner* m8;
};
struct C_603740_1 {
    bool sub_06037c0(void*);
};
struct C_603740_2 {
    void* m0;
    Owner* m8;
};
bool f_603740(C_603740_1* p0, C_603740_2* x1) {
    C_603740_0 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    bool x20_1 = p0->sub_06037c0(&fr0);
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_6037c0 {
struct C_6037c0_0;
struct C_6037c0_1;
struct C_6037c0_2;
struct C_6037c0_3;
struct C_6037c0_4;
struct C_6037c0_0 {
    char _0[0x115c];
    unsigned char m115c;
    unsigned char m115d;
};
struct C_6037c0_1 {
    C_6037c0_0* m0;
    Owner* m8;
};
struct C_6037c0_2 {
    char _0[0x8];
    Owner* m8;
};
struct C_6037c0_3 {
    C_6037c0_4* m0;
};
struct C_6037c0_4 {
    char _0[0xa9];
    unsigned char ma9;
};
void sub_05df0b0(void*);
extern __attribute__((aligned(8))) C_6037c0_3 data_1cc1368;
unsigned f_6037c0(C_6037c0_1* x0, C_6037c0_2* x1) {
    Owner* x19_1;
    C_6037c0_0* x21_2;
    unsigned x21_3;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        x21_3 = 0;
    } else {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2->m115d != 6 || x21_2->m115c != 2) {
            x21_3 = 0;
        } else {
            x21_3 = data_1cc1368.m0->ma9 >> 2 & 1;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
    return x21_3;
}
}

namespace at_603a60 {
struct C_603a60;
struct C_603a60_1;
struct C_603a60_2;
struct C_603a60 {
    void sub_0603ad0(void*);
    void f_603a60(C_603a60_2* x1);
};
struct C_603a60_1 {
    void* m0;
    Owner* m8;
};
struct C_603a60_2 {
    void* m0;
    Owner* m8;
};
void C_603a60::f_603a60(C_603a60_2* x1) {
    C_603a60_1 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    sub_0603ad0(&fr0);
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_603ad0 {
struct C_603ad0_0;
struct C_603ad0_1;
struct C_603ad0_0 {
    void* m0;
    Owner* m8;
};
struct C_603ad0_1 {
    char _0[0x8];
    Owner* m8;
};
void sub_05df0b0(void*);
LOCAL void f_603ad0(C_603ad0_0* x0, C_603ad0_1* x1) {
    Owner* x19_1;
    void* x9_1;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m0;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
}
}

namespace at_603d90 {
struct C_603d90_0;
struct C_603d90_1;
struct C_603d90_2;
struct C_603d90_0 {
    char _0[0x115d];
    unsigned char m115d;
    char _115e[0x402];
    unsigned char m1560;
};
struct C_603d90_1 {
    C_603d90_0* m0;
    Owner* m8;
};
struct C_603d90_2 {
    char _0[0x8];
    Owner* m8;
};
void sub_05df0b0(void*);
LOCAL void f_603d90(C_603d90_1* x0, C_603d90_2* x1) {
    Owner* x19_1;
    C_603d90_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2->m115d == 9 && x21_2->m1560 == 17) {
            x21_2->m1560 = 10;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
}
}

namespace at_604080 {
struct C_604080_0;
struct C_604080_1;
struct C_604080_2;
struct C_604080_3;
struct C_604080_0 {
    char _0[0x115c];
    unsigned char m115c;
    unsigned char m115d;
    char _115e[0x482];
    C_604080_1* m15e0;
    char _15e8[0x58];
    unsigned char m1640;
};
struct C_604080_1 {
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
struct C_604080_2 {
    C_604080_0* m0;
    Owner* m8;
};
struct C_604080_3 {
    char _0[0x8];
    Owner* m8;
};
void sub_05df0b0(void*);
LOCAL void f_604080(C_604080_2* x0, C_604080_3* x1) {
    Owner* x19_1;
    C_604080_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2->m115d == 6 && x21_2->m115c == 2) {
            x21_2->m1640 = 0;
            C_604080_1* x0_3 = x21_2->m15e0;
            x0_3->v21(1);
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
}
}

namespace at_604380 {
struct C_604380_0;
struct C_604380_1;
struct C_604380_2;
struct C_604380_0 {
    char _0[0x115c];
    unsigned char m115c;
    unsigned char m115d;
    char _115e[0x402];
    unsigned char m1560;
};
struct C_604380_1 {
    C_604380_0* m0;
    Owner* m8;
};
struct C_604380_2 {
    char _0[0x8];
    Owner* m8;
};
void sub_05df0b0(void*);
LOCAL void f_604380(C_604380_1* x0, C_604380_2* x1) {
    Owner* x19_1;
    C_604380_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2->m115d == 6 && x21_2->m115c == 2) {
            x21_2->m1560 = 9;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
}
}

namespace at_604670 {
struct C_604670_0;
struct C_604670_1;
struct C_604670_2;
struct C_604670_3;
struct C_604670_0 {
    char _0[0x115c];
    unsigned char m115c;
    unsigned char m115d;
    char _115e[0x482];
    C_604670_1* m15e0;
    char _15e8[0x58];
    unsigned char m1640;
};
struct C_604670_1 {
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
struct C_604670_2 {
    C_604670_0* m0;
    Owner* m8;
};
struct C_604670_3 {
    char _0[0x8];
    Owner* m8;
};
void sub_05df0b0(void*);
LOCAL void f_604670(C_604670_2* x0, C_604670_3* x1) {
    Owner* x19_1;
    C_604670_0* x21_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x19_1))) {
        Owner* x20_2 = x1->m8;
        if (x20_2) {
            x20_2->__add_shared();
        }
        if (x21_2->m115d == 6 && x21_2->m115c == 2) {
            x21_2->m1640 = 1;
            C_604670_1* x0_3 = x21_2->m15e0;
            x0_3->v21(0);
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_05df0b0(x19_1);
}
}

namespace at_604970 {
struct C_604970;
struct C_604970_1;
struct C_604970_2;
struct C_604970_3;
struct C_604970 {
    void sub_06049e0(void*, void*, unsigned);
    void f_604970(C_604970_2* x1, void* x2, C_604970_3* x3);
};
struct C_604970_1 {
    void* m0;
    Owner* m8;
};
struct C_604970_2 {
    void* m0;
    Owner* m8;
};
struct C_604970_3 {
    unsigned char m0;
};
void C_604970::f_604970(C_604970_2* x1, void* x2, C_604970_3* x3) {
    C_604970_1 fr0;
    Owner* x19_1 = x1->m8;
    fr0.m0 = x1->m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_weak();
        sub_06049e0(&fr0, x2, x3->m0);
        x19_1->__release_weak();
    } else {
        sub_06049e0(&fr0, x2, x3->m0);
    }
}
}

namespace at_604d30 {
struct C_604d30;
struct C_604d30_1;
struct C_604d30_2;
struct C_604d30 {
    void f_604d30(C_604d30_2* x1);
    char _0[0x70];
    void* m70;
    C_604d30_1* m78;
};
struct C_604d30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_604d30_2 {
    void* m0;
    C_604d30_1* m8;
};
void C_604d30::f_604d30(C_604d30_2* x1) {
    void* x9_1 = x1->m0;
    C_604d30_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_604d30_1* x19_1 = m78;
    m70 = x9_1;
    m78 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_604f80 {
struct C_604f80 {
    void sub_06072f0(unsigned, float);
    void f_604f80();
};
void C_604f80::f_604f80() {
    sub_06072f0(0, 0.0f);
}
}

namespace at_604fa0 {
struct C_604fa0;
struct C_604fa0_1;
struct C_604fa0_2;
struct C_604fa0_3;
struct C_604fa0_4;
struct C_604fa0 {
    void sub_06072f0(unsigned, float);
    void f_604fa0();
    char _0[0x1578];
    C_604fa0_3* m1578;
};
struct C_604fa0_1 {
    void* m0;
    unsigned long m8;
};
struct C_604fa0_2 {
    void* m0;
    unsigned long m8;
};
struct C_604fa0_3 {
    char _0[0x58];
    C_604fa0_4* m58;
};
struct C_604fa0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16b6652;
extern char data_16dc7b9;
void C_604fa0::f_604fa0() {
    C_604fa0_1 fr10;
    C_604fa0_2 fr0;
    sub_06072f0(2, 0.20000000298023224f);
    C_604fa0_3* x20_1 = m1578;
    fr0.m0 = &data_16b6652;
    fr0.m8 = 12;
    C_604fa0_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_604fa0_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_604fa0_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_605060 {
struct C_605060 {
    void sub_06072f0(unsigned, float);
    void f_605060();
};
void C_605060::f_605060() {
    sub_06072f0(1, 0.20000000298023224f);
}
}

namespace at_605080 {
struct C_605080 {
    void sub_06072f0(unsigned, float);
    void f_605080();
};
void C_605080::f_605080() {
    sub_06072f0(6, 0.20000000298023224f);
}
}

namespace at_605090 {
struct C_605090_0;
struct C_605090_1;
struct C_605090_2;
struct C_605090_0 {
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
struct C_605090_1 {
    char _0[0x140];
    void* m140;
};
struct C_605090_2 {
    char _0[0x80];
    C_605090_1* m80;
    Owner* m88;
    char _90[0xf80];
    C_605090_0* m1010;
    char _1018[0x548];
    unsigned char m1560;
};
void f_605090(C_605090_2* x0) {
    C_605090_0* x0_1 = x0->m1010;
    if (x0_1->v23(0) >> 0 & 1) {
        C_605090_1* x8_3 = x0->m80;
        Owner* x20_1 = x0->m88;
        if (x20_1) {
            x20_1->__add_shared();
        }
        bool x21_1 = x8_3 && x8_3->m140;
        if (x20_1) {
            x20_1->__release_shared();
        }
        if (!x21_1) {
            x0->m1560 = 4;
        }
    }
}
}

namespace at_605150 {
struct C_605150;
struct C_605150_1;
struct C_605150 {
    void f_605150();
    char _0[0x1578];
    C_605150_1* m1578;
};
struct C_605150_1 {
    void sub_0607200(void*);
};
extern char data_16b6652;
void C_605150::f_605150() {
    m1578->sub_0607200(&data_16b6652);
}
}

namespace at_605160 {
struct C_605160;
struct C_605160_1;
struct C_605160_5;
struct C_605160_2;
struct C_605160_3;
struct C_605160_4;
struct C_605160 {
    void sub_06072f0(unsigned, float);
    void f_605160(unsigned char p1);
    char _0[0x80];
    C_605160_2* m80;
    char _88[0xf88];
    C_605160_3* m1010;
    char _1018[0xc8];
    void* m10e0;
    char _10e8[0x40];
    C_605160_4* m1128;
    char _1130[0x434];
    float m1564;
    unsigned m1568;
    char _156c[0x1c];
    C_605160_1* m1588;
    char _1590[0x34];
    float m15c4;
    float m15c8;
    unsigned m15cc;
    unsigned m15d0;
    unsigned m15d4;
    float m15d8;
};
struct C_605160_1 {
    unsigned sub_00ef010(void*, unsigned);
    char _0[0xca];
    unsigned short mca;
};
struct C_605160_5 {
};
struct C_605160_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_605160_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_605160_3 {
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
    virtual unsigned v19(void*);
};
struct C_605160_4 {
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
extern char data_1cc6e10;
void C_605160::f_605160(unsigned char p1) {
    void* x1_3;
    void* x1_1 = m10e0;
    if (!x1_1 || !(m1010->v19(x1_1) >> 0 & 1)) {
        sub_06072f0(12, 0.20000000298023224f);
    }
    if (p1 == 3) {
        m1564 = 0.0016666667f;
        m1568 = 39321600;
    }
    C_605160_1* x20_2 = m1588;
    C_605160_2* x21_1 = m80;
    if (x21_1) {
        if (x21_1->me0 != 0) {
            [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
        }
        x1_3 = &x21_1->mb0;
    } else {
        x1_3 = &data_1cc6e10;
    }
    m15d0 = x20_2->sub_00ef010(x1_3, m15cc);
    m15d4 = 35791392;
    m15d8 = 0.8f;
    m15c4 = 0.045f;
    m15c8 = 0.3f;
    m1128->v21(1);
    C_605160_1* x8_11 = m1588;
    x8_11->mca = x8_11->mca & 0xfffffff7;
}
}

namespace at_6054f0 {
struct C_6054f0;
struct C_6054f0_1;
struct C_6054f0_2;
struct C_6054f0 {
    void f_6054f0(unsigned char p1);
    char _0[0x1128];
    C_6054f0_2* m1128;
    char _1130[0x458];
    C_6054f0_1* m1588;
    char _1590[0x30];
    void* m15c0;
};
struct C_6054f0_1 {
    void sub_0131030(unsigned);
    char _0[0xca];
    unsigned short mca;
};
struct C_6054f0_2 {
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
void C_6054f0::f_6054f0(unsigned char p1) {
    m15c0 = nullptr;
    m1128->v21(0);
    if (p1 != 16) {
        m1588->sub_0131030(3);
        C_6054f0_1* x8_3 = m1588;
        x8_3->mca = x8_3->mca | 8;
    }
}
}

namespace at_605ce0 {
struct C_605ce0;
struct C_605ce0_1;
struct C_605ce0_2;
struct C_605ce0 {
    void f_605ce0();
    char _0[0x1010];
    C_605ce0_1* m1010;
};
struct C_605ce0_1 {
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
    virtual C_605ce0_2* v33();
};
struct C_605ce0_2 {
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
    virtual void v23(unsigned);
};
void C_605ce0::f_605ce0() {
    m1010->v33()->v23(0);
}
}

namespace at_605d10 {
struct C_605d10;
struct C_605d10_1;
struct C_605d10_2;
struct C_605d10 {
    void sub_06072f0(unsigned, float) noexcept;
    void f_605d10(unsigned p1) noexcept;
    char _0[0xff0];
    C_605d10_2* mff0;
    char _ff8[0x164];
    unsigned char m115c;
    char _115d[0x40f];
    float m156c;
    unsigned m1570;
    char _1574[0x7c];
    C_605d10_1* m15f0;
    char _15f8[0x48];
    unsigned char m1640;
};
struct C_605d10_1 {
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
struct C_605d10_2 {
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
void C_605d10::f_605d10(unsigned p1) noexcept {
    C_605d10_1* x0_2;
    C_605d10_2* x0_4;
    bool x8_4;
    if ((p1 & 255) == 5) {
        m115c = 0;
        sub_06072f0(10, 0.0f);
        m156c = 0.0033333334f;
        m1570 = 19660800;
    } else {
        m115c = 2;
        x0_2 = m15f0;
        x8_4 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_4 != isActive((const void*)x0_2)) {
            x0_2->v10(p1);
        }
        sub_06072f0(10, 0.0f);
    }
    x0_4 = mff0;
    x0_4->v21(0);
    m1640 = 0;
}
}

namespace at_605eb0 {
struct C_605eb0;
struct C_605eb0_1;
struct C_605eb0_2;
struct C_605eb0_3;
struct C_605eb0 {
    void f_605eb0(unsigned p1);
    char _0[0xff0];
    C_605eb0_2* mff0;
    char _ff8[0x5e8];
    C_605eb0_3* m15e0;
    char _15e8[0x8];
    C_605eb0_1* m15f0;
    char _15f8[0x48];
    unsigned char m1640;
};
struct C_605eb0_1 {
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
struct C_605eb0_2 {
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
struct C_605eb0_3 {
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
void C_605eb0::f_605eb0(unsigned p1) {
    if ((p1 & 255) == 7) {
        mff0->v21(1);
        m15e0->v21(0);
    }
    C_605eb0_1* x0_3 = m15f0;
    bool x8_6 = isActive((const void*)x0_3);
    x0_3->m40 = x0_3->m40 & 0xfffffffe;
    if (x8_6 != isActive((const void*)x0_3)) {
        [&]() INLINE noexcept { x0_3->v10(); }();
    }
    m1640 = 0;
}
}

namespace at_605f40 {
struct C_605f40;
struct C_605f40_1;
struct C_605f40_2;
struct C_605f40_3;
struct C_605f40 {
    void sub_06072f0(unsigned, float);
    void f_605f40();
    char _0[0x1010];
    C_605f40_1* m1010;
    char _1018[0x560];
    C_605f40_2* m1578;
};
struct C_605f40_1 {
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
    virtual C_605f40_3* v33();
};
struct C_605f40_2 {
    void sub_0607200(void*);
};
struct C_605f40_3 {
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
    virtual void v23(unsigned);
};
extern char data_16bf09e;
void C_605f40::f_605f40() {
    sub_06072f0(5, 0.0f);
    m1010->v33()->v23(1);
    m1578->sub_0607200(&data_16bf09e);
}
}

namespace at_6061d0 {
struct C_6061d0;
struct C_6061d0_1;
struct C_6061d0_2;
struct C_6061d0_3;
struct C_6061d0 {
    void sub_0607570();
    void f_6061d0();
    char _0[0xff0];
    C_6061d0_1* mff0;
    char _ff8[0x130];
    C_6061d0_2* m1128;
    char _1130[0x448];
    C_6061d0_3* m1578;
};
struct C_6061d0_1 {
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
struct C_6061d0_2 {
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
struct C_6061d0_3 {
    void sub_0607200(void*);
};
extern char data_16bf09e;
void C_6061d0::f_6061d0() {
    m1578->sub_0607200(&data_16bf09e);
    mff0->v21(1);
    sub_0607570();
    m1128->v21(1);
}
}

namespace at_6065d0 {
struct C_6065d0;
struct C_6065d0_1;
struct C_6065d0_2;
struct C_6065d0 {
    void sub_05feec0();
    void f_6065d0();
    char _0[0x1000];
    C_6065d0_1* m1000;
    char _1008[0x120];
    C_6065d0_2* m1128;
};
struct C_6065d0_1 {
    void sub_0fb6b70();
    char _0[0x90];
    Wide m90;
};
struct C_6065d0_2 {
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
void C_6065d0::f_6065d0() {
    C_6065d0_1* x0_1 = m1000;
    put16(x0_1->m90, *(Wide*)&nn::util::Quaternion::ConstantIdentity);
    x0_1->sub_0fb6b70();
    sub_05feec0();
    m1128->v21(0);
}
}

namespace at_606620 {
struct C_606620 {
    void sub_06072f0(unsigned, float);
    void f_606620();
    char _0[0x1640];
    unsigned char m1640;
};
void C_606620::f_606620() {
    sub_06072f0(8, 0.20000000298023224f);
    m1640 = 0;
}
}

namespace at_6068b0 {
struct C_6068b0;
struct C_6068b0_1;
struct C_6068b0 {
    void f_6068b0();
    char _0[0x1000];
    C_6068b0_1* m1000;
};
struct C_6068b0_1 {
    void sub_0fb6b70();
    char _0[0x80];
    Wide m80;
};
void C_6068b0::f_6068b0() {
    C_6068b0_1* x0_1 = m1000;
    put16(x0_1->m80, *(Wide*)&nn::util::Vector3f::ConstantZero);
    x0_1->sub_0fb6b70();
}
}

namespace at_606c60 {
struct C_606c60;
struct C_606c60_1;
struct C_606c60_2;
struct C_606c60_3;
struct C_606c60 {
    void f_606c60();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x618];
    V4 m1610;
};
struct C_606c60_1 {
    V4 m0;
};
struct C_606c60_2 {
    char _0[0x8];
};
struct C_606c60_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_606c60_3 data_1cc6e88;
void C_606c60::f_606c60() {
    C_606c60_1 fr10;
    C_606c60_2 fr8;
    V4 q1_1 = vOne(data_1cc6e88.m0);
    fr10.m0 = vMul(m1610, vDup(q1_1, 0));
    put<26, unsigned long, float, float>(&fr8, mff0, (unsigned long)&fr10, 0.0f, vGet(q1_1, 0));
}
}

namespace at_606cb0 {
struct C_606cb0;
struct C_606cb0_1;
struct C_606cb0_2;
struct C_606cb0_3;
struct C_606cb0_4;
struct C_606cb0_5;
struct C_606cb0 {
    void sub_05feec0();
    void sub_06072f0(unsigned, float);
    void f_606cb0();
    char _0[0xff0];
    C_606cb0_3* mff0;
    char _ff8[0x18];
    C_606cb0_2* m1010;
    char _1018[0x5c8];
    C_606cb0_4* m15e0;
    char _15e8[0x28];
    Wide m1610;
    char _1620[0x21];
    unsigned char m1641;
};
struct C_606cb0_1 {
    V4 m0;
};
struct C_606cb0_2 {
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
    virtual C_606cb0_5* v33();
};
struct C_606cb0_3 {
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
struct C_606cb0_4 {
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
    void sub_0fb6b70();
    void sub_10b3dc0(void*);
    char _8[0x78];
    V4 m80;
};
struct C_606cb0_5 {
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
    virtual void v23(unsigned);
};
void C_606cb0::f_606cb0() {
    C_606cb0_1 fr0;
    sub_06072f0(3, 0.0f);
    C_606cb0_2* x0_1 = m1010;
    x0_1->v33()->v23(1);
    C_606cb0_3* x0_3 = mff0;
    x0_3->v21(1);
    C_606cb0_4* x0_4 = m15e0;
    x0_4->v21(1);
    fr0.m0 = vMake(0.6000000238418579f, 0.6000000238418579f, 0.6000000238418579f, 0.0f);
    m15e0->sub_10b3dc0(&fr0);
    C_606cb0_4* x0_6 = m15e0;
    x0_6->m80 = vMake(0.0f, 0.6000000238418579f, 0.0f, 0.0f);
    x0_6->sub_0fb6b70();
    put16(m1610, *(Wide*)&nn::util::Vector3f::ConstantZero);
    m1641 = 0;
    sub_05feec0();
}
}

namespace at_606d80 {
struct C_606d80;
struct C_606d80_1;
struct C_606d80_2;
struct C_606d80_3;
struct C_606d80_4;
struct C_606d80_5;
struct C_606d80_6;
struct C_606d80_7;
struct C_606d80_8;
struct C_606d80_9;
struct C_606d80 {
    void sub_0607420(float, float);
    void f_606d80();
    char _0[0x80];
    C_606d80_5* m80;
    char _88[0xf68];
    void* mff0;
    char _ff8[0x18];
    C_606d80_3* m1010;
    char _1018[0x548];
    unsigned char m1560;
    char _1561[0xe0];
    unsigned char m1641;
};
struct C_606d80_1 {
    char _0[0x10];
    V4 m10;
};
struct C_606d80_2 {
    Wide m0;
};
struct C_606d80_3 {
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
    virtual C_606d80_8* v34();
};
struct C_606d80_4 {
    V4 m0;
};
struct C_606d80_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_606d80_1 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_606d80_6 {
    char _0[0x8];
};
struct C_606d80_7 {
    float m0;
};
struct C_606d80_8 {
    C_606d80_9* m0;
};
struct C_606d80_9 {
    char _0[0xc0];
    void* mc0;
    char _c8[0x8];
    void* md0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_606d80_1 data_1cc6e10;
extern C_606d80_7 data_1cc6e88;
void C_606d80::f_606d80() {
    C_606d80_1* x8_21;
    C_606d80_2 fr0;
    C_606d80_6 frh;
    put16(fr0.m0, *(Wide*)&nn::util::Vector3f::ConstantZero);
    if (m1641 == 0) {
        C_606d80_3* x0_5 = m1010;
        if (((unsigned (*)())x0_5->v34()->m0->mc0)() >> 0 & 1) {
            C_606d80_3* x0_8 = m1010;
            C_606d80_4* x0_10 = (C_606d80_4*)((unsigned long (*)())x0_8->v34()->m0->md0)();
            C_606d80_5* x21_1 = m80;
            if (x21_1) {
                if (x21_1->me0 != 0) {
                    [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
                }
                x8_21 = &x21_1->mb0;
            } else {
                x8_21 = &data_1cc6e10;
            }
            V4 q1_3 = x8_21->m10;
            *(V4*)&fr0.m0 = vRotate(x0_10->m0, q1_3);
        }
    }
    void* x0_1 = mff0;
    float s1_1 = data_1cc6e88.m0;
    put<26, unsigned long, float, float>(&frh, x0_1, (unsigned long)&fr0, 0.0f, s1_1);
    sub_0607420(4.0f, 16.0f);
    C_606d80_3* x0_3 = m1010;
    if (x0_3->v23(0) >> 0 & 1) {
        m1560 = 6;
    }
}
}

namespace at_606fe0 {
struct C_606fe0;
struct C_606fe0_1;
struct C_606fe0_2;
struct C_606fe0_3;
struct C_606fe0_4;
struct C_606fe0 {
    float sub_05feec0();
    void sub_06073e0();
    void f_606fe0();
    char _0[0x10f0];
    C_606fe0_1* m10f0;
    char _10f8[0x28];
    unsigned char m1120;
    char _1121[0x457];
    C_606fe0_3* m1578;
};
struct C_606fe0_1 {
    char _0[0xa0];
    C_606fe0_4* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_606fe0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float);
};
struct C_606fe0_3 {
    void sub_0607200(void*);
};
struct C_606fe0_4 {
    char _0[0x8];
    C_606fe0_2* m8;
};
extern char data_16bf09e;
void C_606fe0::f_606fe0() {
    sub_05feec0();
    C_606fe0_1* x8_1 = m10f0;
    if ((int)x8_1->mb8 >= 2) {
        C_606fe0_2* x0_1 = x8_1->ma0->m8;
        if (x0_1) {
            x0_1->v9((float)m1120);
        }
    }
    m1578->sub_0607200(&data_16bf09e);
    sub_06073e0();
}
}

namespace at_607050 {
struct C_607050;
struct C_607050_1;
struct C_607050_2;
struct C_607050_3;
struct C_607050 {
    void f_607050();
    char _0[0xff0];
    void* mff0;
    char _ff8[0x628];
    V4 m1620;
};
struct C_607050_1 {
    V4 m0;
};
struct C_607050_2 {
    char _0[0x8];
};
struct C_607050_3 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_607050_3 data_1cc6e88;
void C_607050::f_607050() {
    C_607050_1 fr10;
    C_607050_2 fr8;
    V4 q1_1 = vOne(data_1cc6e88.m0);
    fr10.m0 = vMul(m1620, vDup(q1_1, 0));
    put<26, unsigned long, float, float>(&fr8, mff0, (unsigned long)&fr10, 0.0f, vGet(q1_1, 0));
}
}

namespace at_6070a0 {
struct C_6070a0;
struct C_6070a0_1;
struct C_6070a0_2;
struct C_6070a0_3;
struct C_6070a0_4;
struct C_6070a0 {
    void sub_06072f0(unsigned, float);
    void f_6070a0();
    char _0[0x1578];
    C_6070a0_3* m1578;
};
struct C_6070a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_6070a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_6070a0_3 {
    char _0[0x58];
    C_6070a0_4* m58;
};
struct C_6070a0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
extern char data_16b6652;
extern char data_16dc7b9;
void C_6070a0::f_6070a0() {
    C_6070a0_1 fr10;
    C_6070a0_2 fr0;
    sub_06072f0(7, 0.20000000298023224f);
    C_6070a0_3* x20_1 = m1578;
    fr0.m0 = &data_16b6652;
    fr0.m8 = 12;
    C_6070a0_4* x0_1 = x20_1->m58;
    if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
        C_6070a0_4* x0_3 = x20_1->m58;
        if (x0_3) {
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_3->sub_10d4ee0(&fr10, &fr0);
            C_6070a0_4* x0_4 = x20_1->m58;
            fr10.m0 = &data_16dc7b9;
            fr10.m8 = 5;
            x0_4->sub_10d4410(&fr10, &fr0);
        }
    }
}
}

namespace at_607160 {
struct C_607160;
struct C_607160_1;
struct C_607160_2;
struct C_607160_3;
struct C_607160 {
    void f_607160();
    char _0[0xff0];
    C_607160_1* mff0;
    char _ff8[0x580];
    C_607160_2* m1578;
    char _1580[0x8];
    C_607160_3* m1588;
};
struct C_607160_1 {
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
struct C_607160_2 {
    void sub_0607200(void*);
    void sub_0607270(void*);
};
struct C_607160_3 {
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
};
extern char data_16bf09e;
extern char data_16ea4f7;
void C_607160::f_607160() {
    m1588->v25();
    m1578->sub_0607200(&data_16bf09e);
    m1578->sub_0607270(&data_16ea4f7);
    C_607160_1* x0_4 = mff0;
    bool x8_3 = isActive((const void*)x0_4);
    x0_4->m40 = x0_4->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_4)) {
        [&]() INLINE noexcept { x0_4->v10(); }();
    }
}
}

namespace at_607270 {
struct C_607270;
struct C_607270_1;
struct C_607270_2;
struct C_607270_3;
struct C_607270 {
    void f_607270(void* x1);
    char _0[0x58];
    C_607270_3* m58;
};
struct C_607270_1 {
    void* m0;
    unsigned long m8;
};
struct C_607270_2 {
    void* m0;
    void* m8;
};
struct C_607270_3 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
extern char data_16dc7b9;
void C_607270::f_607270(void* x1) {
    void* x0_1;
    C_607270_1 fr10;
    C_607270_2 fr0;
    fr0.m0 = x1;
    if (!x1) {
        x0_1 = nullptr;
    } else {
        x0_1 = (void*)(__builtin_strlen((char*)x1));
    }
    fr0.m8 = x0_1;
    C_607270_3* x0_2 = m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
        C_607270_3* x0_3 = m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_6073e0 {
struct C_6073e0;
struct C_6073e0_1;
struct C_6073e0 {
    void f_6073e0();
    char _0[0x1120];
    unsigned char m1120;
    char _1121[0x457];
    C_6073e0_1* m1578;
};
struct C_6073e0_1 {
    void sub_0607270(void*);
};
extern char data_16bd307;
extern char data_16d1f8a;
void C_6073e0::f_6073e0() {
    unsigned long x8_2 = m1120;
    if ((unsigned)x8_2 != 2) {
        if ((unsigned)x8_2 == 1) {
            m1578->sub_0607270(&data_16d1f8a);
            return;
        }
        return;
    }
    m1578->sub_0607270(&data_16bd307);
}
}

namespace at_609a90 {
V4 f_609a90(V4 q0) {
    V4 q0_1 = vMix(q0, vOne(0.0f), 0, 4, 2, 3);
    V4 q0_71 = vLong(q0_1, 6.0f);
    if (vGet(vDot(q0_1, q0_1), 0) != 0.0f) {
        return vMix(q0_71, vOne(-1.0f), 0, 4, 2, 3);
    }
    return *(V4*)&nn::util::Vector3f::ConstantZero;
}
}

namespace at_60c0f0 {
struct C_60c0f0_1;
struct C_60c0f0;
struct C_60c0f0_1 {
};
struct C_60c0f0 {
    void sub_060c3f0(unsigned);
    void f_60c0f0(unsigned long x1);
    void* m0;
    char _8[0x9a];
    unsigned short ma2;
    unsigned short ma4;
    char _a6[0xf4a];
    unsigned char mff0;
    char _ff1[0x7];
    void* mff8;
    void* m1000;
    void* m1008;
    void* m1010;
    void* m1018;
    void* m1020;
    void* m1028;
    void* m1030;
    void* m1038;
    void* m1040;
    void* m1048;
    void* m1050;
    void* m1058;
    void* m1060;
    void* m1068;
    void* m1070;
    void* m1078;
    void* m1080;
    void* m1088;
    void* m1090;
    void* m1098;
    void* m10a0;
    void* m10a8;
    void* m10b0;
    void* m10b8;
    void* m10c0;
    void* m10c8;
    void* m10d0;
    void* m10d8;
    void* m10e0;
    void* m10e8;
    void* m10f0;
    char _10f8[0x8];
    void* m1100;
    unsigned m1108;
    unsigned char m110c;
    char _110d[0x23];
    void* m1130;
    char _1138[0x8];
    void* m1140;
    char _1148[0x390];
    void* m14d8;
    unsigned short m14e0;
    unsigned char m14e2;
    char _14e3[0x5];
    void* m14e8;
    void* m14f0;
    void* m14f8;
    void* m1500;
    void* m1508;
    void* m1510;
    void* m1518;
    void* m1520;
    void* m1528;
    void* m1530;
    void* m1538;
    void* m1540;
    void* m1548;
    void* m1550;
    void* m1558;
    void* m1560;
    void* m1568;
    void* m1570;
    void* m1578;
    unsigned char m1580;
    char _1581[0x3];
    float m1584;
    unsigned m1588;
    char _158c[0x4];
    void* m1590;
    void* m1598;
    void* m15a0;
    void* m15a8;
    void* m15b0;
    char _15b8[0x8];
    void* m15c0;
    void* m15c8;
    void* m15d0;
    unsigned long m15d8;
    unsigned long m15e0;
    float m15e8;
    unsigned char m15ec;
    char _15ed[0x3];
    C_60c0f0_1 m15f0;
    char _15f1[0xf];
    void* m1600;
    char _1608[0x28];
    void* m1630;
    char _1638[0x8];
    void* m1640;
    char _1648[0xf0];
    void* m1738;
    unsigned char m1740;
    char _1741[0x7];
    void* m1748;
    void* m1750;
    void* m1758;
    void* m1760;
    void* m1768;
    void* m1770;
    void* m1778;
    void* m1780;
    void* m1788;
    void* m1790;
    void* m1798;
    void* m17a0;
    void* m17a8;
    void* m17b0;
    void* m17b8;
    void* m17c0;
    void* m17c8;
    unsigned char m17d0;
    char _17d1[0x3];
    unsigned m17d4;
    unsigned m17d8;
    unsigned m17dc;
    unsigned m17e0;
    float m17e4;
    unsigned m17e8;
    float m17ec;
    float m17f0;
    float m17f4;
    float m17f8;
    float m17fc;
    float m1800;
    unsigned short m1804;
    char _1806[0x2];
    void* m1808;
    unsigned char m1810;
    char _1811[0x3];
    unsigned char m1814;
    char _1815[0x3];
    void* m1818;
    void* m1820;
    char _1828[0x8];
    unsigned long m1830;
    unsigned short m1838;
    char _183a[0x2];
    unsigned m183c;
    unsigned long m1840;
    unsigned short m1848;
    char _184a[0x2];
    unsigned short m184c;
};
extern char data_1b55ee0;
extern char data_1b642e8;
extern char data_1b7a7e8;
extern char data_1ba2648;
extern char data_1ba27a8;
extern char data_1bbb548;
void C_60c0f0::f_60c0f0(unsigned long x1) {
    sub_060c3f0((unsigned)x1);
    unsigned x8_1 = ma2;
    mff0 = 2;
    unsigned x9_2 = ma4;
    m0 = &data_1ba2648;
    ma2 = x8_1 | 16;
    m1108 = 0;
    ma4 = x9_2 | 259;
    m110c = 0;
    m10f0 = nullptr;
    m10e8 = nullptr;
    m10e0 = nullptr;
    m10d8 = nullptr;
    m10d0 = nullptr;
    m10c8 = nullptr;
    m10c0 = nullptr;
    m10b8 = nullptr;
    m10b0 = nullptr;
    m10a8 = nullptr;
    m10a0 = nullptr;
    m1098 = nullptr;
    m1090 = nullptr;
    m1088 = nullptr;
    m1080 = nullptr;
    m1078 = nullptr;
    m1070 = nullptr;
    m1068 = nullptr;
    m1060 = nullptr;
    m1058 = nullptr;
    m1050 = nullptr;
    m1048 = nullptr;
    m1040 = nullptr;
    m1038 = nullptr;
    m1030 = nullptr;
    m1028 = nullptr;
    m1020 = nullptr;
    m1018 = nullptr;
    m1010 = nullptr;
    m1008 = nullptr;
    m1000 = nullptr;
    mff8 = nullptr;
    *(unsigned short*)((char*)this + 4365) = 65535;
    m1100 = &data_1ba27a8;
    m14d8 = &data_1b642e8;
    m1130 = nullptr;
    m1140 = nullptr;
    m14e0 = 0;
    m14e2 = 0;
    m1578 = nullptr;
    m1570 = nullptr;
    m1568 = nullptr;
    m1560 = nullptr;
    m1558 = nullptr;
    m1550 = nullptr;
    m1548 = nullptr;
    m1540 = nullptr;
    m1538 = nullptr;
    m1530 = nullptr;
    m1528 = nullptr;
    m1520 = nullptr;
    m1518 = nullptr;
    m1510 = nullptr;
    m1508 = nullptr;
    m1500 = nullptr;
    m14f8 = nullptr;
    m14f0 = nullptr;
    m14e8 = nullptr;
    m1580 = 19;
    m1584 = -1.0f;
    m1588 = 0xffff0000;
    m15a8 = nullptr;
    m15a0 = nullptr;
    m1598 = nullptr;
    m1590 = nullptr;
    m15b0 = &data_1bbb548;
    m15c8 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
    m15c0 = *(void**)&nn::util::Vector3f::ConstantZero;
    m15d8 = 1056964608;
    m15e0 = 0x38e38e300000000ul;
    m15d0 = nullptr;
    m15e8 = 1.0f;
    m15ec = 0;
    (unsigned long)__builtin_memset(&m15f0, 0, 576);
    *(unsigned short*)((char*)this + 5645) = 65535;
    m1600 = &data_1b7a7e8;
    m1738 = &data_1b55ee0;
    m1630 = nullptr;
    m1640 = nullptr;
    m1740 = 0;
    m17c8 = nullptr;
    m17c0 = nullptr;
    m17b8 = nullptr;
    m17b0 = nullptr;
    m17a8 = nullptr;
    m17a0 = nullptr;
    m1798 = nullptr;
    m1790 = nullptr;
    m1788 = nullptr;
    m1780 = nullptr;
    m1778 = nullptr;
    m1770 = nullptr;
    m1768 = nullptr;
    m1760 = nullptr;
    m1758 = nullptr;
    m1750 = nullptr;
    m1748 = nullptr;
    m17d0 = 5;
    m17dc = 0;
    m17e0 = 0;
    m17d4 = 0;
    m17d8 = 0;
    m17e4 = 1.0f;
    m17e8 = 0;
    m17ec = 0.1f;
    m17f0 = 0.1f;
    m17f4 = 0.1f;
    m17f8 = 0.1f;
    m17fc = 0.1f;
    m1800 = 0.1f;
    m1804 = 0;
    m1814 = 0;
    m1810 = 0;
    m1808 = nullptr;
    *(void**)((char*)this + 6181) = nullptr;
    m1820 = nullptr;
    m1840 = 0xbf80000000000000ul;
    m1818 = nullptr;
    m1830 = 0xffff0000bf800000ul;
    m1838 = 0;
    m183c = 0;
    m1848 = 65280;
    m184c = 0;
}
}

namespace at_60ec40 {
struct C_60ec40_0;
struct C_60ec40_1;
struct C_60ec40_2;
struct C_60ec40_0 {
    char _0[0x1580];
    unsigned char m1580;
};
struct C_60ec40_1 {
    char _0[0x20];
    C_60ec40_2* m20;
};
struct C_60ec40_2 {
    char _0[0xd];
    unsigned char md;
};
void sub_060d9c0(unsigned, void*, void*, unsigned);
unsigned long f_60ec40(C_60ec40_0* x0, void* x1, C_60ec40_1* x2, unsigned p3) {
    sub_060d9c0((unsigned)(unsigned long)x0, x1, x2, p3 & 1);
    if (x2->m20->md == 18) {
        x0->m1580 = 7;
    }
    return 1;
}
}

namespace at_60ee80 {
struct C_60ee80_0;
struct C_60ee80_1;
struct C_60ee80_2;
struct C_60ee80_0 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_60ee80_1 {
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
struct C_60ee80_2 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0xf4c];
    C_60ee80_1* mff8;
    Owner* m1000;
};
void sub_060cc10(void*);
void f_60ee80(C_60ee80_2* x0) {
    C_60ee80_0 fr0;
    C_60ee80_1* x0_1 = x0->mff8;
    Owner* x19_1 = x0->m1000;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (x0_1) {
        unsigned long x8_2 = x0->ma8;
        fr0.m0 = 0x91f737c8;
        fr0.m4 = (unsigned)x8_2;
        fr0.m8 = nullptr;
        x0_1->v18(&fr0);
    }
    sub_060cc10(x19_1);
}
}

namespace at_60efc0 {
struct C_60efc0;
struct C_60efc0_2;
struct C_60efc0_1;
struct C_60efc0 {
    float sub_060ef00(unsigned) noexcept;
    unsigned long f_60efc0(unsigned p1, unsigned long x2) noexcept;
    char _0[0x80];
    C_60efc0_1* m80;
};
struct C_60efc0_2 {
    float m0;
};
struct C_60efc0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_60efc0_2 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
extern C_60efc0_2 data_1cc6e10;
unsigned long C_60efc0::f_60efc0(unsigned p1, unsigned long x2) noexcept {
    float s0_1;
    float s0_2;
    unsigned long x0_2;
    C_60efc0_1* x22_1;
    C_60efc0_2* x22_2;
    x22_1 = m80;
    if (x22_1) {
        if (x22_1->me0 != 0) {
            x22_1->sub_0fb63e0();
        }
        x22_2 = &x22_1->mb0;
    } else {
        x22_2 = &data_1cc6e10;
    }
    s0_1 = sub_060ef00(p1);
    s0_2 = s0_1 - x22_2->m0;
    if (!(s0_2 <= 1.1920928955078125e-07f) || !(s0_2 >= -1.1920928955078125e-07f)) {
        if (s0_2 < 0.0f) {
            x0_2 = 0xc0000000;
        } else {
            if (!(s0_2 > 0.0f) == 0) {
                x0_2 = 1073741824;
            } else {
                x0_2 = 0;
            }
        }
    } else {
        x0_2 = x2 & 0x80000000 | 1073741824;
    }
    return x0_2;
}
}

namespace at_60f080 {
void f_60f080(void* x0) {
    timerStart(((char*)x0 + 6192), randomNext() % 121 + 60);
}
}

namespace at_60f670 {
struct C_60f670_2;
struct C_60f670_3;
struct C_60f670;
struct C_60f670_1;
struct C_60f670_4;
struct C_60f670_5;
struct C_60f670_2 {
    void sub_060ee40(unsigned);
    void sub_060f7e0();
};
struct C_60f670_3 {
    unsigned char m0;
};
struct C_60f670 {
    void f_60f670();
    char _0[0xff8];
    void* mff8;
    char _1000[0x100];
    C_60f670_2 m1100;
    char _1101[0xc];
    C_60f670_3 m110d;
    char _110e[0x472];
    unsigned char m1580;
    char _1581[0x1f];
    C_60f670_1* m15a0;
};
struct C_60f670_1 {
    unsigned sub_01310e0(unsigned);
    char _0[0xcc];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
struct C_60f670_4 {
    char _0[0x8];
};
struct C_60f670_5 {
    float m0;
};
void lib_placedv_26(void*, void*, void*, float, float) __asm__("placedv:26");
extern C_60f670_5 data_1cc6e88;
void C_60f670::f_60f670() {
    float s1_1;
    void* x0_3;
    C_60f670_1* x0_4;
    unsigned x0_5;
    unsigned x1_1;
    C_60f670_2* x20_1;
    C_60f670_3* x22_1;
    unsigned x8_3;
    unsigned char x9_4;
    C_60f670_4 fr8;
    x20_1 = &m1100;
    x22_1 = &m110d;
    x8_3 = x22_1->m0;
    x1_1 = m1580;
    if (x8_3 != 11) {
        if (x1_1 != 7) {
            if (x8_3 != 7) {
                x0_4 = m15a0;
                x9_4 = topStep(x0_4->mcc);
                if (x0_4->mdb < x9_4) {
                    x0_5 = x0_4->sub_01310e0(x8_3);
                    x1_1 = x0_5;
                    m1580 = x0_5;
                }
            }
            goto L60f6b0;
        }
        goto L60f6c0;
    }
L60f6b0:;
    if ((x1_1 & 255) <= 18) {
        x8_3 = x22_1->m0;
L60f6c0:;
        if (x8_3 != (unsigned char)x1_1) {
            x20_1->sub_060ee40(x1_1);
        }
        m1580 = 19;
    }
    x20_1->sub_060f7e0();
    if (m15a0->mdb != 0) {
        x0_3 = mff8;
        s1_1 = data_1cc6e88.m0;
        put<26, unsigned long, float, float>(&fr8, x0_3, (unsigned long)&nn::util::Vector3f::ConstantZero, 0.0f, s1_1);
    }
}
}

}
// family 0x0603740 _ZN3per9at_6037408f_603740EPNS0_10C_603740_1EPNS0_10C_603740_2E
// family 0x06037c0 _ZN3per9at_6037c08f_6037c0EPNS0_10C_6037c0_1EPNS0_10C_6037c0_2E
// family 0x0603a60 _ZN3per9at_603a608C_603a608f_603a60EPNS0_10C_603a60_2E
// family 0x0603ad0 _ZN3per9at_603ad08f_603ad0EPNS0_10C_603ad0_0EPNS0_10C_603ad0_1E
// family 0x0603d90 _ZN3per9at_603d908f_603d90EPNS0_10C_603d90_1EPNS0_10C_603d90_2E
// family 0x0604080 _ZN3per9at_6040808f_604080EPNS0_10C_604080_2EPNS0_10C_604080_3E
// family 0x0604380 _ZN3per9at_6043808f_604380EPNS0_10C_604380_1EPNS0_10C_604380_2E
// family 0x0604670 _ZN3per9at_6046708f_604670EPNS0_10C_604670_2EPNS0_10C_604670_3E
// family 0x0604970 _ZN3per9at_6049708C_6049708f_604970EPNS0_10C_604970_2EPvPNS0_10C_604970_3E
// family 0x0604d30 _ZN3per9at_604d308C_604d308f_604d30EPNS0_10C_604d30_2E
// family 0x0604f80 _ZN3per9at_604f808C_604f808f_604f80Ev
// family 0x0604fa0 _ZN3per9at_604fa08C_604fa08f_604fa0Ev
// family 0x0605060 _ZN3per9at_6050608C_6050608f_605060Ev
// family 0x0605080 _ZN3per9at_6050808C_6050808f_605080Ev
// family 0x0605090 _ZN3per9at_6050908f_605090EPNS0_10C_605090_2E
// family 0x0605150 _ZN3per9at_6051508C_6051508f_605150Ev
// family 0x0605160 _ZN3per9at_6051608C_6051608f_605160Eh
// family 0x06054f0 _ZN3per9at_6054f08C_6054f08f_6054f0Eh
// family 0x0605ce0 _ZN3per9at_605ce08C_605ce08f_605ce0Ev
// family 0x0605d10 _ZN3per9at_605d108C_605d108f_605d10Ej
// family 0x0605eb0 _ZN3per9at_605eb08C_605eb08f_605eb0Ej
// family 0x0605f40 _ZN3per9at_605f408C_605f408f_605f40Ev
// family 0x06061d0 _ZN3per9at_6061d08C_6061d08f_6061d0Ev
// family 0x06065d0 _ZN3per9at_6065d08C_6065d08f_6065d0Ev
// family 0x0606620 _ZN3per9at_6066208C_6066208f_606620Ev
// family 0x06068b0 _ZN3per9at_6068b08C_6068b08f_6068b0Ev
// family 0x0606c60 _ZN3per9at_606c608C_606c608f_606c60Ev
// family 0x0606cb0 _ZN3per9at_606cb08C_606cb08f_606cb0Ev
// family 0x0606d80 _ZN3per9at_606d808C_606d808f_606d80Ev
// family 0x0606fe0 _ZN3per9at_606fe08C_606fe08f_606fe0Ev
// family 0x0607050 _ZN3per9at_6070508C_6070508f_607050Ev
// family 0x06070a0 _ZN3per9at_6070a08C_6070a08f_6070a0Ev
// family 0x0607160 _ZN3per9at_6071608C_6071608f_607160Ev
// family 0x0607270 _ZN3per9at_6072708C_6072708f_607270EPv
// family 0x06073e0 _ZN3per9at_6073e08C_6073e08f_6073e0Ev
// family 0x0609a90 _ZN3per9at_609a908f_609a90EDv4_f
// family 0x060c0f0 _ZN3per9at_60c0f08C_60c0f08f_60c0f0Em
// family 0x060ec40 _ZN3per9at_60ec408f_60ec40EPNS0_10C_60ec40_0EPvPNS0_10C_60ec40_1Ej
// family 0x060ee80 _ZN3per9at_60ee808f_60ee80EPNS0_10C_60ee80_2E
// family 0x060efc0 _ZN3per9at_60efc08C_60efc08f_60efc0Ejm
// family 0x060f080 _ZN3per9at_60f0808f_60f080EPv
// family 0x060f670 _ZN3per9at_60f6708C_60f6708f_60f670Ev
