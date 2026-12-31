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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT ios_base { void init(void*); };
}}

namespace per {
namespace at_dd1170 {
struct C_dd1170;
struct C_dd1170_1;
struct C_dd1170_2;
struct C_dd1170 {
    void f_dd1170(void* x1, C_dd1170_2* x2) noexcept;
    char _0[0x2d0];
    C_dd1170_1* m2d0;
    char _2d8[0x72];
    unsigned char m34a;
    unsigned char m34b;
};
struct C_dd1170_1 {
    bool sub_0d90ca0(void*, void*);
    bool sub_0d913c0(void*, void*);
};
struct C_dd1170_2 {
    void* m0;
    void* m8;
};
void C_dd1170::f_dd1170(void* x1, C_dd1170_2* x2) noexcept {
    C_dd1170_1* x0_3;
    unsigned x8_1;
    x8_1 = m2d0->sub_0d90ca0(x2->m0, x2->m8);
    m34a = x8_1;
    x0_3 = m2d0;
    m34b = x0_3->sub_0d913c0(x2->m0, x2->m8);
}
}

namespace at_dd11d0 {
struct C_dd11d0;
struct C_dd11d0_1;
struct C_dd11d0_2;
struct C_dd11d0 {
    void f_dd11d0(C_dd11d0_1* x1, unsigned p2);
    char _0[0x2f8];
    unsigned m2f8;
    char _2fc[0x4d];
    unsigned char m349;
};
struct C_dd11d0_1 {
    char _0[0x1ba8];
    C_dd11d0_2* m1ba8;
};
struct C_dd11d0_2 {
    unsigned char m0;
};
void C_dd11d0::f_dd11d0(C_dd11d0_1* x1, unsigned p2) {
    if (x1->m1ba8->m0 != 0) {
        m349 = 1;
        m2f8 = (p2 & 255) == 0;
    }
}
}

namespace at_dd1200 {
struct C_dd1200;
struct C_dd1200_1;
struct C_dd1200 {
    unsigned long f_dd1200(C_dd1200_1* x1, unsigned p2);
    char _0[0x351];
    unsigned char m351;
};
struct C_dd1200_1 {
    char _0[0x1784];
    unsigned char m1784;
};
unsigned long C_dd1200::f_dd1200(C_dd1200_1* x1, unsigned p2) {
    unsigned x8_1 = p2 & 255;
    if (x8_1 != 26) {
        if (x8_1 != 3) {
            return 1;
        }
        return (unsigned long)(m351 == 0);
    }
    return (unsigned long)(x1->m1784 != 0);
}
}

namespace at_dd1240 {
struct C_dd1240_3;
struct C_dd1240;
struct C_dd1240_1;
struct C_dd1240_2;
struct C_dd1240_4;
struct C_dd1240_5;
struct C_dd1240_6;
struct C_dd1240_3 {
    void sub_0de8ee0(void*, unsigned) noexcept;
};
struct C_dd1240 {
    void f_dd1240(C_dd1240_2* x1, unsigned p2) noexcept;
    char _0[0x300];
    C_dd1240_3 m300;
    char _301[0x40];
    unsigned char m341;
};
struct C_dd1240_1 {
    char _0[0x8];
    C_dd1240_4* m8;
    void* m10;
};
struct C_dd1240_2 {
    char _0[0x1568];
    C_dd1240_5* m1568;
    char _1570[0x640];
    C_dd1240_6* m1bb0;
};
struct C_dd1240_4 {
    void sub_0d66590(void*);
};
struct C_dd1240_5 {
    void sub_0ded260() noexcept;
};
struct C_dd1240_6 {
    char _0[0x8];
    C_dd1240_1* m8;
};
void C_dd1240::f_dd1240(C_dd1240_2* x1, unsigned p2) noexcept {
    unsigned x8_1 = m341;
    if (!(x8_1 >> 0 & 1)) {
        if (!(x8_1 >> 2 & 1)) {
            x1->m1568->sub_0ded260();
        }
        C_dd1240_1* x8_3 = x1->m1bb0->m8;
        x8_3->m8->sub_0d66590(x8_3->m10);
        m341 = m341 | 1;
    }
    m300.sub_0de8ee0(x1, p2);
}
}

namespace at_dd12d0 {
struct C_dd12d0;
struct C_dd12d0_1;
struct C_dd12d0_2;
struct C_dd12d0 {
    void f_dd12d0(void* x1, C_dd12d0_2* x2) noexcept;
    char _0[0x2c8];
    C_dd12d0_1* m2c8;
    char _2d0[0x72];
    unsigned char m342;
    unsigned char m343;
};
struct C_dd12d0_1 {
    bool sub_0d90ca0(void*, void*);
    bool sub_0d913c0(void*, void*);
};
struct C_dd12d0_2 {
    void* m0;
    void* m8;
};
void C_dd12d0::f_dd12d0(void* x1, C_dd12d0_2* x2) noexcept {
    C_dd12d0_1* x0_3;
    unsigned x8_1;
    x8_1 = m2c8->sub_0d90ca0(x2->m0, x2->m8);
    m342 = x8_1;
    x0_3 = m2c8;
    m343 = x0_3->sub_0d913c0(x2->m0, x2->m8);
}
}

namespace at_dd22b0 {
struct C_dd22b0;
struct C_dd22b0_1;
struct C_dd22b0 {
    unsigned long f_dd22b0();
    void* m0;
    Owner* m8;
};
struct C_dd22b0_1 {
    unsigned sub_0dd2380();
    void* m0;
    Owner* m8;
};
unsigned long C_dd22b0::f_dd22b0() {
    unsigned x0_2;
    Owner* x19_1;
    C_dd22b0_1 fr0;
    x19_1 = m8;
    fr0.m0 = m0;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    x0_2 = fr0.sub_0dd2380();
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)(x0_2 & 1);
}
}

namespace at_dd26f0 {
struct C_dd26f0_1;
struct C_dd26f0;
struct C_dd26f0_1 {
    void sub_0d28640();
};
struct C_dd26f0 {
    void f_dd26f0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dd26f0_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1dc50;
void C_dd26f0::f_dd26f0() {
    m0 = &data_1c1dc50;
    m8 = ((char*)&data_1c1dc50 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd2ba0 {
struct C_dd2ba0_0;
struct C_dd2ba0_1;
struct C_dd2ba0_2;
struct C_dd2ba0_3;
struct C_dd2ba0_4;
struct C_dd2ba0_0 {
    char _0[0x30];
    C_dd2ba0_1* m30;
    char _38[0x8];
    C_dd2ba0_2* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_dd2ba0_1 {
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
struct C_dd2ba0_2 {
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
struct C_dd2ba0_3 {
    void sub_0d38e70();
    char _0[0x3a8];
    C_dd2ba0_4* m3a8;
    char _3b0[0x17dc];
    unsigned m1b8c;
};
struct C_dd2ba0_4 {
    char _0[0x1d0];
    C_dd2ba0_0* m1d0;
};
void f_dd2ba0(void* x0, C_dd2ba0_3* x1) {
    x1->m1b8c = x1->m1b8c | 2;
    [&]() INLINE noexcept { x1->sub_0d38e70(); }();
    C_dd2ba0_0* x20_1 = x1->m3a8->m1d0;
    if (x20_1->m91 == 0) {
        return;
    }
    C_dd2ba0_1* x0_2 = x20_1->m30;
    x20_1->m91 = 0;
    x0_2->v21(0);
    C_dd2ba0_2* x8_7 = x20_1->m40;
    void* x19_2 = x20_1->m48;
    if (!isAlive(Copy((const void*)x8_7, (Owner*)x19_2))) {
        return;
    }
    x20_1->m40->v21(0);
}
}

namespace at_dd3400 {
struct C_dd3400_3;
struct C_dd3400_2;
struct C_dd3400;
struct C_dd3400_1;
struct C_dd3400_3 {
};
struct C_dd3400_2 {
    void sub_0d28640();
};
struct C_dd3400 {
    void f_dd3400();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dd3400_2 m40;
    char _41[0x1f];
    C_dd3400_3 m60;
    char _61[0x1f];
    C_dd3400_1* m80;
};
struct C_dd3400_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1dd58;
void C_dd3400::f_dd3400() {
    m0 = &data_1c1dd58;
    m8 = ((char*)&data_1c1dd58 + 168);
    void* x8_3 = &m60;
    C_dd3400_1* x0_1p = m80;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_dd3710 {
struct C_dd3710_0;
struct C_dd3710_1;
struct C_dd3710_2;
struct C_dd3710_0 {
    void sub_0da8be0(void*);
    char _0[0x20];
    C_dd3710_1* m20;
    char _28[0x8];
};
struct C_dd3710_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_dd3710_2 {
    void sub_0d38e70();
    char _0[0x1580];
    void* m1580;
    char _1588[0x604];
    unsigned m1b8c;
};
void f_dd3710(void* x0, C_dd3710_2* x1) {
    C_dd3710_0 fr0;
    void* x1_1 = x1->m1580;
    fr0.m20 = nullptr;
    fr0.sub_0da8be0(x1_1);
    C_dd3710_1* x0_2p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
    x1->m1b8c = x1->m1b8c | 2;
    [&]() INLINE noexcept { x1->sub_0d38e70(); }();
}
}

namespace at_dd4670 {
struct C_dd4670;
struct C_dd4670_1;
struct C_dd4670 {
    unsigned long f_dd4670();
    char _0[0x8];
    C_dd4670_1* m8;
};
struct C_dd4670_1 {
    char _0[0xb8];
    float mb8;
    char _bc[0x4];
    unsigned char mc0;
    unsigned char mc1;
};
unsigned long C_dd4670::f_dd4670() {
    C_dd4670_1* x8_1 = m8;
    if (x8_1->mc0 == 0 || x8_1->mc1 == 0) {
        return (unsigned long)(x8_1->mb8 < 0.0f);
    }
    return 1;
}
}

namespace at_dd48c0 {
struct C_dd48c0_2;
struct C_dd48c0;
struct C_dd48c0_3;
struct C_dd48c0_1;
struct C_dd48c0_2 {
    void sub_0d285d0();
};
struct C_dd48c0 {
    void f_dd48c0();
    C_dd48c0_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_dd48c0_2 m30;
};
struct C_dd48c0_3 {
};
struct C_dd48c0_1 {
    char _0[0xa8];
    C_dd48c0_3 ma8;
};
extern C_dd48c0_1 data_1c1b420;
extern C_dd48c0_1 data_1c1dea8;
void C_dd48c0::f_dd48c0() {
    m0 = &data_1c1dea8;
    m8 = &data_1c1dea8.ma8;
    m30.sub_0d285d0();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd6210 {
struct C_dd6210_0;
struct C_dd6210_1;
struct C_dd6210_0 {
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
    virtual void v21(unsigned, unsigned);
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_dd6210_1 {
    void sub_0dcb310(void*);
    char _0[0x2d8];
    C_dd6210_0* m2d8;
    char _2e0[0x1541];
    unsigned char m1821;
    char _1822[0x2b2];
    unsigned m1ad4;
    unsigned m1ad8;
    unsigned m1adc;
};
LOCAL void f_dd6210(void* x0, C_dd6210_1* x1, unsigned p2) {
    if (x1->m1821 != 2) {
        C_dd6210_0* x21_1 = x1->m2d8;
        x21_1->v21(1, p2);
        x21_1->m1c4 = 1;
        unsigned x8_5 = x1->m1821;
        if (x8_5 != 3) {
            if ((p2 & 255) == 22 && x8_5 == 4) {
                x1->m1ad4 = 1;
            }
        } else {
            unsigned x8_7 = p2 & 255;
            if (x8_7 != 30) {
                if (x8_7 == 22) {
                    x1->m1ad8 = 1;
                }
            } else {
                x1->m1adc = 1;
            }
        }
    } else {
        [&]() INLINE noexcept { x1->sub_0dcb310(((char*)x0 + 176)); }();
    }
}
}

namespace at_dd62f0 {
struct C_dd62f0 {
    unsigned long f_dd62f0(void* x1, unsigned p2);
    char _0[0xb8];
    float mb8;
    char _bc[0x4];
    unsigned char mc0;
    unsigned char mc1;
};
unsigned long C_dd62f0::f_dd62f0(void* x1, unsigned p2) {
    if ((p2 & 255) == 22) {
        if (mc0 == 0 || mc1 == 0) {
            return (unsigned long)(mb8 < 0.0f);
        }
        return 1;
    }
    return 1;
}
}

namespace at_dd6640 {
struct C_dd6640;
struct C_dd6640_1;
struct C_dd6640 {
    unsigned long f_dd6640();
    char _0[0x8];
    C_dd6640_1* m8;
};
struct C_dd6640_1 {
    char _0[0x30];
    void* m30;
};
unsigned long C_dd6640::f_dd6640() {
    return (unsigned long)(m8->m30 == nullptr);
}
}

namespace at_dd6880 {
struct C_dd6880_2;
struct C_dd6880;
struct C_dd6880_3;
struct C_dd6880_1;
struct C_dd6880_2 {
    void sub_0d285d0();
};
struct C_dd6880 {
    void f_dd6880();
    C_dd6880_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x18];
    Owner* m38;
    C_dd6880_2 m40;
};
struct C_dd6880_3 {
};
struct C_dd6880_1 {
    char _0[0xa8];
    C_dd6880_3 ma8;
};
extern C_dd6880_1 data_1c1b420;
extern C_dd6880_1 data_1c1dff8;
void C_dd6880::f_dd6880() {
    m0 = &data_1c1dff8;
    m8 = &data_1c1dff8.ma8;
    m40.sub_0d285d0();
    Owner* x20_1 = m38;
    if (x20_1) {
        x20_1->__release_shared();
    }
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd7760 {
struct C_dd7760;
struct C_dd7760_1;
struct C_dd7760 {
    void f_dd7760();
    char _0[0x8];
    C_dd7760_1* m8;
    unsigned char m10;
};
struct C_dd7760_1 {
    void sub_0dd7770(unsigned);
};
void C_dd7760::f_dd7760() {
    m8->sub_0dd7770(m10);
}
}

namespace at_dd7770 {
struct Own;
struct C_dd7770;
struct C_dd7770_1;
struct C_dd7770_3;
struct C_dd7770_2;
struct C_dd7770 {
    void f_dd7770(unsigned p1);
    char _0[0x30];
    void* m30;
    Owner* m38;
};
struct C_dd7770_1 {
    char _0[0x4b8];
    C_dd7770_2* m4b8;
    Owner* m4c0;
};
struct C_dd7770_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_dd7770_2 {
    char _0[0x1c18];
    C_dd7770_3 m1c18;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_dd7770::f_dd7770(unsigned p1) {
    C_dd7770_1* x19_1;
    Owner* x19_2;
    Owner* x21_2;
    C_dd7770_2* x22_2;
    bool x23_1;
    x19_1 = (C_dd7770_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x22_2 = x19_1->m4b8;
    x19_2 = x19_1->m4c0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_1 = isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x22_2, (Owner*)x19_2));
    if (x23_1) {
        {
        auto c10_ = [&]() INLINE {
            if (x19_2) {
                x19_2->__release_shared();
            }
        };
        Guard<decltype(c10_)> c10{c10_, true};
        itself(x22_2->m1c18).v6(p1);
        c10.on = false;
        }
    }
    x21_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x21_2) {
        x21_2->__release_shared();
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_dd7980 {
struct C_dd7980;
struct C_dd7980_2;
struct C_dd7980_1;
struct C_dd7980 {
    void f_dd7980(void* x1, void* x2);
    unsigned char m0;
    char _1[0x1f];
    void* m20;
};
struct C_dd7980_2 {
};
struct C_dd7980_1 {
    void sub_0822c20(void*, void*);
    void sub_0dd7a10(void*);
    void sub_0dd7af0() noexcept;
    char _0[0x58];
    C_dd7980_2 m58;
    char _59[0x97];
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_dd7980::f_dd7980(void* x1, void* x2) {
    C_dd7980_1 fr0;
    m0 = 0;
    m20 = nullptr;
    fr0.sub_0dd7a10(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.sub_0dd7af0();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr0.m58);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.sub_0822c20(x1, x2);
    c3.on = false;
    }
    fr0.sub_0dd7af0();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr0.m58);
}
}

namespace at_dd7a10 {
struct C_dd7a10_1;
struct C_dd7a10_0;
struct C_dd7a10_1 {
};
struct C_dd7a10_0 {
    void* m0;
    C_dd7a10_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void sub_0dd7c40(void*, void*);
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
extern char data_1c1e1a8;
extern char data_1c1e1d8;
extern char data_1c1e228;
void f_dd7a10(C_dd7a10_0* x0, void* x1) {
    x0->m58 = ((char*)&data_1c1e228 + 40);
    x0->m0 = &data_1c1e228;
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)x0 + 88)).init(nullptr);
    cw.on = false;
    x0->me0 = nullptr;
    x0->me8 = 0xffffffff;
    x0->m0 = &data_1c1e1d8;
    x0->m58 = ((char*)&data_1c1e1d8 + 40);
    {
    auto c6_ = [&]() INLINE {
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c1e1a8);
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&(*(std::__1::ios_base*)((char*)x0 + 88)));
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0dd7c40(&x0->m8, x1);
    c6.on = false;
    }
    {
    auto c7_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&x0->m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(x0, &data_1c1e1a8);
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

namespace at_dd7af0 {
struct C_dd7af0_1;
struct C_dd7af0;
struct C_dd7af0_1 {
};
struct C_dd7af0 {
    void f_dd7af0() noexcept;
    void* m0;
    C_dd7af0_1 m8;
    char _9[0x4f];
    void* m58;
    char _60[0x80];
    void* me0;
    unsigned me8;
};
void lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(void*, void*) noexcept __asm__("_ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev");
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev");
extern char data_1c1e1a8;
extern char data_1c1e1d8;
void C_dd7af0::f_dd7af0() noexcept {
    m0 = &data_1c1e1d8;
    m58 = ((char*)&data_1c1e1d8 + 40);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
        lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c1e1a8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    (*(std::__1::ios_base*)((char*)this + 88)).init(nullptr);
    cw.on = false;
    me0 = nullptr;
    me8 = 0xffffffff;
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEED2Ev(&m8);
    lib__ZNSt3__113basic_ostreamIcNS_11char_traitsIcEEED2Ev(this, &data_1c1e1a8);
}
}

namespace at_dd7c40 {
struct C_dd7c40;
struct C_dd7c40_1;
struct C_dd7c40 {
    void f_dd7c40(C_dd7c40_1* x1);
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
    C_dd7c40_1* m48;
};
struct C_dd7c40_1 {
    char _0[0x1f];
    unsigned char m1f;
    unsigned long m20;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(void*) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev");
extern char data_1c1e270;
void C_dd7c40::f_dd7c40(C_dd7c40_1* x1) {
    unsigned long x21_1 = (unsigned long)((unsigned long)((char*)x1 + x1->m20));
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEEC2Ev(this);
    m40 = 1;
    x1->m1f = 0;
    m20 = &x1->m1f;
    m28 = x21_1;
    m48 = x1;
    m30 = x21_1;
    m38 = &x1->m1f;
    m0 = &data_1c1e270;
    m10 = x21_1;
    m18 = x21_1;
}
}

namespace at_dd7cd0 {
struct C_dd7cd0;
struct C_dd7cd0_1;
struct C_dd7cd0_2;
struct C_dd7cd0 {
    unsigned f_dd7cd0();
    char _0[0x30];
    C_dd7cd0_1* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
    C_dd7cd0_2* m48;
};
struct C_dd7cd0_1 {
    unsigned char m0;
};
struct C_dd7cd0_2 {
    char _0[0x20];
    void* m20;
};
unsigned C_dd7cd0::f_dd7cd0() {
    if (m40 != 0) {
        m30->m0 = 0;
    }
    C_dd7cd0_1* x8_3 = m30;
    C_dd7cd0_2* x9_1 = m48;
    x9_1->m20 = (void*)((unsigned long)x8_3 - (unsigned long)x9_1);
    return 0;
}
}

namespace at_dd7d00 {
struct C_dd7d00_0;
struct C_dd7d00_1;
struct C_dd7d00_2;
struct C_dd7d00_0 {
    char _0[0x20];
    void* m20;
};
struct C_dd7d00_1 {
    C_dd7d00_2* m0;
    char _8[0x28];
    unsigned long m30;
    char _38[0x10];
    C_dd7d00_0* m48;
};
struct C_dd7d00_2 {
    char _0[0x30];
    void* m30;
};
void lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi(unsigned) __asm__("_ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi");
unsigned long f_dd7d00(C_dd7d00_1* x0) {
    lib__ZNSt3__115basic_streambufIcNS_11char_traitsIcEEE8overflowEi((unsigned)(unsigned long)x0);
    void* x8_2 = x0->m0->m30;
    ((void (*)(unsigned long))x8_2)((unsigned long)x0);
    unsigned long x8_3 = x0->m30;
    C_dd7d00_0* x9_1 = x0->m48;
    x9_1->m20 = (void*)(x8_3 - (unsigned long)x9_1);
    return 0xffffffff;
}
}

namespace at_dd7f30 {
struct C_dd7f30;
struct C_dd7f30_1;
struct C_dd7f30 {
    unsigned long f_dd7f30();
    char _0[0x8];
    C_dd7f30_1* m8;
};
struct C_dd7f30_1 {
    char _0[0x58];
    unsigned char m58;
};
unsigned long C_dd7f30::f_dd7f30() {
    return (unsigned long)(m8->m58 != 0);
}
}

namespace at_dd7f50 {
struct C_dd7f50_1;
struct C_dd7f50;
struct C_dd7f50_1 {
    void sub_0d28640();
};
struct C_dd7f50 {
    void f_dd7f50();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dd7f50_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1e2f0;
void C_dd7f50::f_dd7f50() {
    m0 = &data_1c1e2f0;
    m8 = ((char*)&data_1c1e2f0 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd8060 {
struct C_dd8060;
struct C_dd8060_1;
struct C_dd8060_2;
struct C_dd8060 {
    void f_dd8060() noexcept;
    char _0[0x58];
    unsigned char m58;
};
struct C_dd8060_1 {
    void sub_00e8d90();
    C_dd8060_2* m0;
    Owner* m8;
};
struct C_dd8060_2 {
    bool sub_00eae90();
};
void C_dd8060::f_dd8060() noexcept {
    bool x0_3;
    Owner* x19_2;
    C_dd8060_1 fr0;
    fr0.sub_00e8d90();
    m58 = 0;
    {
    auto c3_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3 = fr0.m0->sub_00eae90();
    c3.on = false;
    }
    if (!x0_3) {
        m58 = 1;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_dd8350 {
struct C_dd8350;
struct C_dd8350_1;
struct C_dd8350 {
    unsigned long f_dd8350();
    char _0[0x8];
    C_dd8350_1* m8;
};
struct C_dd8350_1 {
    char _0[0x80];
    unsigned char m80;
};
unsigned long C_dd8350::f_dd8350() {
    return (unsigned long)(m8->m80 == 2);
}
}

namespace at_dd8370 {
struct C_dd8370_2;
struct C_dd8370;
struct C_dd8370_3;
struct C_dd8370_1;
struct C_dd8370_2 {
    void sub_0d28640();
};
struct C_dd8370 {
    void f_dd8370();
    C_dd8370_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dd8370_2 m40;
    char _41[0x1f];
    Owner* m60;
};
struct C_dd8370_3 {
};
struct C_dd8370_1 {
    char _0[0xa8];
    C_dd8370_3 ma8;
};
extern char data_1c1b3d0;
extern C_dd8370_1 data_1c1b420;
extern C_dd8370_1 data_1c1e3f8;
void C_dd8370::f_dd8370() {
    m0 = &data_1c1e3f8;
    m8 = &data_1c1e3f8.ma8;
    Owner* x0_1 = m60;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_dd8f10 {
struct C_dd8f10_0;
struct C_dd8f10_1;
struct C_dd8f10_0 {
    char _0[0x58];
    void* m58;
    Owner* m60;
    char _68[0x18];
    unsigned char m80;
};
struct C_dd8f10_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
void sub_0bf7320(void*);
void sub_0bf8540(void*, unsigned);
void sub_0d38e70(void*);
LOCAL void f_dd8f10(C_dd8f10_0* x0, C_dd8f10_1* x1) {
    Owner* x20_1;
    void* x21_1;
    x1->m1b8c = x1->m1b8c | 2;
    [&]() INLINE noexcept { sub_0d38e70(x1); }();
    if (x0->m80 != 2) {
        Owner* x0_2 = x0->m60;
        if (x0_2) {
            x20_1 = x0_2->lock();
        } else {
            x20_1 = nullptr;
        }
        if (!x20_1) {
            x21_1 = nullptr;
        } else {
            x21_1 = x0->m58;
        }
        if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
            sub_0bf8540(((char*)x21_1 + 688), 0);
        }
        sub_0bf7320(x20_1);
    }
    Owner* x0_6 = x0->m60;
    x0->m58 = nullptr;
    x0->m60 = nullptr;
    if (x0_6) {
        x0_6->__release_weak();
    }
}
}

namespace at_dd9270 {
struct C_dd9270_1;
struct C_dd9270;
struct C_dd9270_1 {
    void sub_0d28640();
};
struct C_dd9270 {
    void f_dd9270();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dd9270_1 m40;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1e500;
void C_dd9270::f_dd9270() {
    m0 = &data_1c1e500;
    m8 = ((char*)&data_1c1e500 + 168);
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd9380 {
struct C_dd9380_0;
struct C_dd9380_1;
struct C_dd9380_2;
struct C_dd9380_0 {
    char _0[0x1568];
    C_dd9380_2* m1568;
};
struct C_dd9380_1 {
    float m0;
};
struct C_dd9380_2 {
    void sub_0ded130(unsigned, unsigned, float);
};
extern C_dd9380_1 data_16afc44;
void f_dd9380(void* x0, C_dd9380_0* x1) {
    x1->m1568->sub_0ded130(59, 0, data_16afc44.m0);
}
}

namespace at_dd9910 {
struct C_dd9910_2;
struct C_dd9910;
struct C_dd9910_3;
struct C_dd9910_1;
struct C_dd9910_2 {
    void sub_0d285d0();
};
struct C_dd9910 {
    void f_dd9910();
    C_dd9910_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_dd9910_2 m30;
};
struct C_dd9910_3 {
};
struct C_dd9910_1 {
    char _0[0xa8];
    C_dd9910_3 ma8;
};
extern C_dd9910_1 data_1c1b420;
extern C_dd9910_1 data_1c1e608;
void C_dd9910::f_dd9910() {
    m0 = &data_1c1e608;
    m8 = &data_1c1e608.ma8;
    m30.sub_0d285d0();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_dd9f30 {
struct C_dd9f30_0 {
    void sub_0d38e70();
    char _0[0x1b8c];
    unsigned m1b8c;
};
void f_dd9f30(void* x0, C_dd9f30_0* x1) noexcept {
    x1->m1b8c = x1->m1b8c | 2;
    x1->sub_0d38e70();
}
}

namespace at_dda290 {
struct C_dda290_2;
struct C_dda290;
struct C_dda290_3;
struct C_dda290_1;
struct C_dda290_2 {
    void sub_0d28640();
};
struct C_dda290 {
    void f_dda290();
    C_dda290_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dda290_2 m40;
    char _41[0x7f];
    Owner* mc0;
};
struct C_dda290_3 {
};
struct C_dda290_1 {
    char _0[0xa8];
    C_dda290_3 ma8;
};
extern char data_1c1b3d0;
extern C_dda290_1 data_1c1b420;
extern C_dda290_1 data_1c1e758;
void C_dda290::f_dda290() {
    m0 = &data_1c1e758;
    m8 = &data_1c1e758.ma8;
    Owner* x0_1 = mc0;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_3 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_3) {
        m18 = x0_3;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_ddaf40 {
struct C_ddaf40;
struct C_ddaf40_1;
struct C_ddaf40_2;
struct C_ddaf40 {
    void f_ddaf40(C_ddaf40_2* x1);
    char _0[0x58];
    unsigned char m58;
    char _59[0x5f];
    void* mb8;
    Owner* mc0;
};
struct C_ddaf40_1 {
    char _0[0x30];
    void* m30;
};
struct C_ddaf40_2 {
    void sub_0d38e70();
    char _0[0x1b8c];
    unsigned m1b8c;
    char _1b90[0x138];
    C_ddaf40_1* m1cc8;
};
void C_ddaf40::f_ddaf40(C_ddaf40_2* x1) {
    C_ddaf40_1* x8_2 = x1->m1cc8;
    unsigned x1_1 = m58;
    void* x8_3 = x8_2->m30;
    ((void (*)(unsigned long, unsigned))x8_3)((unsigned long)&x1->m1cc8, x1_1);
    unsigned x8_4 = x1->m1b8c;
    x1->m1b8c = x8_4 | 2;
    [&]() INLINE noexcept { x1->sub_0d38e70(); }();
    Owner* x0_3 = mc0;
    mb8 = nullptr;
    mc0 = nullptr;
    if (!x0_3) {
        return;
    }
    x0_3->__release_weak();
}
}

namespace at_ddbd60 {
struct C_ddbd60_0 {
    char _0[0x4];
    float m4;
};
void* sub_002ed40();
bool sub_08e8840(void*, void*);
float sub_08e9880(void*, void*);
unsigned f_ddbd60(C_ddbd60_0* x0) noexcept {
    void* x0_1 = sub_002ed40();
    unsigned x0_5;
    if (!x0_1 || !sub_08e8840(x0_1, x0)) {
        x0_5 = 0;
    } else {
        float s0_1 = sub_08e9880(x0_1, x0);
        x0_5 = x0->m4 - s0_1 < 0.699999988079071f;
    }
    return x0_5;
}
}

namespace at_ddc3b0 {
struct C_ddc3b0;
struct C_ddc3b0_4;
struct C_ddc3b0_1;
struct C_ddc3b0_2;
struct C_ddc3b0_3;
struct C_ddc3b0_5;
struct C_ddc3b0_6;
struct C_ddc3b0_7;
struct C_ddc3b0 {
    unsigned f_ddc3b0(C_ddc3b0_5* x1) noexcept;
    C_ddc3b0_2* m0;
};
struct C_ddc3b0_4 {
    V4 m0;
};
struct C_ddc3b0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_ddc3b0_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_ddc3b0_2 {
    V4 m0;
};
struct C_ddc3b0_3 {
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
    char _8[0x78];
    C_ddc3b0_1* m80;
    char _88[0x18];
    unsigned short ma0;
};
struct C_ddc3b0_5 {
    C_ddc3b0_3* m0;
    Owner* m8;
};
struct C_ddc3b0_6 {
    unsigned char m0;
};
struct C_ddc3b0_7 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b513c8;
extern C_ddc3b0_6 data_1cab3e0;
extern __attribute__((aligned(8))) C_ddc3b0_7 data_1cab3e8;
extern C_ddc3b0_4 data_1cc6e10;
unsigned C_ddc3b0::f_ddc3b0(C_ddc3b0_5* x1) noexcept {
    V4 q0_3;
    Owner* x19_1;
    C_ddc3b0_1* x20_2;
    unsigned x20_3;
    C_ddc3b0_2* x21_2;
    C_ddc3b0_3* x22_1;
    C_ddc3b0_4* x8_10;
    x22_1 = x1->m0;
    if ((unsigned long)__atomic_load_n(&data_1cab3e0.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab3e0) == 0) {
        if (x22_1) {
Lddc3e0:;
            if (x22_1->v13(&data_1cab3e8) >> 0 & 1) {
                x19_1 = x1->m8;
                if (x19_1) {
                    x19_1->__add_shared();
                }
                if (x22_1->ma0 == 562) {
                    x21_2 = m0;
                    x20_2 = x1->m0->m80;
                    if (x20_2) {
                        if (x20_2->me0 != 0) {
                            x20_2->sub_0fb63e0();
                        }
                        x8_10 = &x20_2->mb0;
                    } else {
                        x8_10 = &data_1cc6e10;
                    }
                    q0_3 = vMix(vSub(x21_2->m0, x8_10->m0), vOne(0.0f), 0, 4, 2, 3);
                    if (vGet(vSqrt(vDots(q0_3, q0_3)), 0) < 0.75f) {
                        x20_3 = 1;
                    } else {
Lddc4d0:;
                        x20_3 = 0;
                    }
                    if (x19_1) {
                        x19_1->__release_shared();
                    }
                } else {
                    goto Lddc4d0;
                }
            } else {
Lddc4cc:;
                x19_1 = nullptr;
                goto Lddc4d0;
            }
        } else {
            goto Lddc4cc;
        }
    } else {
        data_1cab3e8.m0 = &data_1b513c8;
        __cxa_guard_release(&data_1cab3e0);
        if (!x22_1) {
            goto Lddc4cc;
        }
        goto Lddc3e0;
    }
    return x20_3;
}
}

namespace at_ddd640 {
struct C_ddd640;
struct C_ddd640_1;
struct C_ddd640_2;
struct C_ddd640 {
    unsigned f_ddd640(C_ddd640_2* x1);
    char _0[0x8];
    C_ddd640_1* m8;
};
struct C_ddd640_1 {
    char _0[0x1c9];
    unsigned char m1c9;
};
struct C_ddd640_2 {
    char _0[0x1ad4];
    unsigned m1ad4;
};
unsigned C_ddd640::f_ddd640(C_ddd640_2* x1) {
    C_ddd640_1* x8_1 = m8;
    if (x8_1->m1c9 == 0) {
        return 0;
    }
    x1->m1ad4 = 2;
    return x8_1->m1c9 != 0;
}
}

namespace at_dddb00 {
struct C_dddb00 {
    void f_dddb00(void* x1);
    char _0[0x8];
    void* m8;
};
void C_dddb00::f_dddb00(void* x1) {
    ((void (*)(unsigned long, unsigned long))m8)((unsigned long)x1, (unsigned long)x1);
}
}

namespace at_dddb80 {
struct C_dddb80_0 {
    char _0[0x1b39];
    unsigned char m1b39;
};
unsigned long f_dddb80(void* x0, C_dddb80_0* x1) {
    return (unsigned long)x1->m1b39;
}
}

namespace at_dddc20 {
struct C_dddc20_8;
struct C_dddc20_7;
struct C_dddc20_6;
struct C_dddc20_5;
struct C_dddc20_4;
struct C_dddc20_3;
struct C_dddc20_2;
struct C_dddc20;
struct C_dddc20_1;
struct C_dddc20_8 {
};
struct C_dddc20_7 {
    void sub_0d28640();
};
struct C_dddc20_6 {
    void sub_0d28640();
};
struct C_dddc20_5 {
    void sub_0d285d0();
};
struct C_dddc20_4 {
    void sub_0d28640();
};
struct C_dddc20_3 {
    void sub_0d28640();
};
struct C_dddc20_2 {
    void sub_0d28640();
};
struct C_dddc20 {
    void f_dddc20();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dddc20_2 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_dddc20_3 m68;
    char _69[0x17];
    void* m80;
    char _88[0x8];
    C_dddc20_4 m90;
    char _91[0x1f];
    C_dddc20_5 mb0;
    char _b1[0x5f];
    void* m110;
    char _118[0x8];
    C_dddc20_6 m120;
    char _121[0x17];
    void* m138;
    char _140[0x8];
    C_dddc20_7 m148;
    char _149[0x17];
    C_dddc20_8 m160;
    char _161[0x1f];
    C_dddc20_1* m180;
};
struct C_dddc20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1e8a8;
void C_dddc20::f_dddc20() {
    m0 = &data_1c1e8a8;
    m8 = ((char*)&data_1c1e8a8 + 168);
    void* x8_3 = &m160;
    C_dddc20_1* x0_1p = m180;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m138 = &data_1c1b3d0;
    m148.sub_0d28640();
    m110 = &data_1c1b3d0;
    m120.sub_0d28640();
    mb0.sub_0d285d0();
    m80 = &data_1c1b3d0;
    m90.sub_0d28640();
    m58 = &data_1c1b3d0;
    m68.sub_0d28640();
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_8 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_8) {
        m18 = x0_8;
        ::operator delete(x0_8);
        return;
    }
}
}

}
// family 0x0dd1170 _ZN3per9at_dd11708C_dd11708f_dd1170EPvPNS0_10C_dd1170_2E
// family 0x0dd11d0 _ZN3per9at_dd11d08C_dd11d08f_dd11d0EPNS0_10C_dd11d0_1Ej
// family 0x0dd1200 _ZN3per9at_dd12008C_dd12008f_dd1200EPNS0_10C_dd1200_1Ej
// family 0x0dd1240 _ZN3per9at_dd12408C_dd12408f_dd1240EPNS0_10C_dd1240_2Ej
// family 0x0dd12d0 _ZN3per9at_dd12d08C_dd12d08f_dd12d0EPvPNS0_10C_dd12d0_2E
// family 0x0dd22b0 _ZN3per9at_dd22b08C_dd22b08f_dd22b0Ev
// family 0x0dd26f0 _ZN3per9at_dd26f08C_dd26f08f_dd26f0Ev
// family 0x0dd2ba0 _ZN3per9at_dd2ba08f_dd2ba0EPvPNS0_10C_dd2ba0_3E
// family 0x0dd3400 _ZN3per9at_dd34008C_dd34008f_dd3400Ev
// family 0x0dd3710 _ZN3per9at_dd37108f_dd3710EPvPNS0_10C_dd3710_2E
// family 0x0dd4670 _ZN3per9at_dd46708C_dd46708f_dd4670Ev
// family 0x0dd48c0 _ZN3per9at_dd48c08C_dd48c08f_dd48c0Ev
// family 0x0dd6210 _ZN3per9at_dd62108f_dd6210EPvPNS0_10C_dd6210_1Ej
// family 0x0dd62f0 _ZN3per9at_dd62f08C_dd62f08f_dd62f0EPvj
// family 0x0dd6640 _ZN3per9at_dd66408C_dd66408f_dd6640Ev
// family 0x0dd6880 _ZN3per9at_dd68808C_dd68808f_dd6880Ev
// family 0x0dd7760 _ZN3per9at_dd77608C_dd77608f_dd7760Ev
// family 0x0dd7770 _ZN3per9at_dd77708C_dd77708f_dd7770Ej
// family 0x0dd7980 _ZN3per9at_dd79808C_dd79808f_dd7980EPvS2_
// family 0x0dd7a10 _ZN3per9at_dd7a108f_dd7a10EPNS0_10C_dd7a10_0EPv
// family 0x0dd7af0 _ZN3per9at_dd7af08C_dd7af08f_dd7af0Ev
// family 0x0dd7c40 _ZN3per9at_dd7c408C_dd7c408f_dd7c40EPNS0_10C_dd7c40_1E
// family 0x0dd7cd0 _ZN3per9at_dd7cd08C_dd7cd08f_dd7cd0Ev
// family 0x0dd7d00 _ZN3per9at_dd7d008f_dd7d00EPNS0_10C_dd7d00_1E
// family 0x0dd7f30 _ZN3per9at_dd7f308C_dd7f308f_dd7f30Ev
// family 0x0dd7f50 _ZN3per9at_dd7f508C_dd7f508f_dd7f50Ev
// family 0x0dd8060 _ZN3per9at_dd80608C_dd80608f_dd8060Ev
// family 0x0dd8350 _ZN3per9at_dd83508C_dd83508f_dd8350Ev
// family 0x0dd8370 _ZN3per9at_dd83708C_dd83708f_dd8370Ev
// family 0x0dd8f10 _ZN3per9at_dd8f108f_dd8f10EPNS0_10C_dd8f10_0EPNS0_10C_dd8f10_1E
// family 0x0dd9270 _ZN3per9at_dd92708C_dd92708f_dd9270Ev
// family 0x0dd9380 _ZN3per9at_dd93808f_dd9380EPvPNS0_10C_dd9380_0E
// family 0x0dd9910 _ZN3per9at_dd99108C_dd99108f_dd9910Ev
// family 0x0dd9f30 _ZN3per9at_dd9f308f_dd9f30EPvPNS0_10C_dd9f30_0E
// family 0x0dda290 _ZN3per9at_dda2908C_dda2908f_dda290Ev
// family 0x0ddaf40 _ZN3per9at_ddaf408C_ddaf408f_ddaf40EPNS0_10C_ddaf40_2E
// family 0x0ddbd60 _ZN3per9at_ddbd608f_ddbd60EPNS0_10C_ddbd60_0E
// family 0x0ddc3b0 _ZN3per9at_ddc3b08C_ddc3b08f_ddc3b0EPNS0_10C_ddc3b0_5E
// family 0x0ddd640 _ZN3per9at_ddd6408C_ddd6408f_ddd640EPNS0_10C_ddd640_2E
// family 0x0dddb00 _ZN3per9at_dddb008C_dddb008f_dddb00EPv
// family 0x0dddb80 _ZN3per9at_dddb808f_dddb80EPvPNS0_10C_dddb80_0E
// family 0x0dddc20 _ZN3per9at_dddc208C_dddc208f_dddc20Ev
