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
#include "actor/holds.h"

namespace per {
namespace at_a50bd0 {
struct C_a50bd0;
struct C_a50bd0_1;
struct C_a50bd0_2;
struct C_a50bd0 {
    void sub_0943e90(void*, void*, void*);
    void f_a50bd0(void* x1);
    void* m0;
};
struct C_a50bd0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a50bd0_2 {
    void* m0;
    void* m8;
};
extern char data_16ea350;
extern char data_1bef698;
void C_a50bd0::f_a50bd0(void* x1) {
    C_a50bd0_1 fr10;
    C_a50bd0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ea350;
    fr10.m8 = 9;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bef698;
}
}

namespace at_a50ff0 {
struct C_a50ff0;
struct C_a50ff0_1;
struct C_a50ff0 {
    unsigned long f_a50ff0();
    char _0[0x88];
    C_a50ff0_1* m88;
    unsigned m90;
};
struct C_a50ff0_1 {
    char _0[0xc8];
    unsigned char mc8;
};
unsigned long C_a50ff0::f_a50ff0() {
    if (m90 == 2) {
        return 1;
    }
    return (unsigned long)(m88->mc8 != 0);
}
}

namespace at_a51ab0 {
struct C_a51ab0_0;
struct C_a51ab0_1;
struct C_a51ab0_0 {
    void sub_0a51ad0(void*, void*, unsigned);
    C_a51ab0_0() {}
    C_a51ab0_0(const C_a51ab0_0&);
};
struct C_a51ab0_1 {
    unsigned char m0;
};
C_a51ab0_0 f_a51ab0(void* x0, void* x1, C_a51ab0_1* x2) {
    C_a51ab0_0 result;
    result.sub_0a51ad0(((char*)x0 + 8), x1, x2->m0);
    return result;
}
}

namespace at_a521f0 {
struct C_a521f0_4;
struct C_a521f0;
struct C_a521f0_1;
struct C_a521f0_2;
struct C_a521f0_3;
struct C_a521f0_4 {
};
struct C_a521f0 {
    void f_a521f0();
    C_a521f0_2* m0;
    void* m8;
    C_a521f0_4 m10;
};
struct C_a521f0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a521f0_2 {
    char _0[0x58];
    C_a521f0_3* m58;
};
struct C_a521f0_3 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_a521f0::f_a521f0() {
    C_a521f0_1 fr0;
    C_a521f0_2* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_a521f0_3* x0_1 = m0->m58;
        if (x0_1) {
            void* x2_1 = &m10;
            fr0.m0 = &data_16dc7b9;
            fr0.m8 = 5;
            x0_1->sub_10d4ee0(&fr0, x2_1);
        }
    }
}
}

namespace at_a52800 {
struct C_a52800;
struct C_a52800_1;
struct C_a52800_2;
struct C_a52800_3;
struct C_a52800_4;
struct C_a52800_5;
struct C_a52800_6;
struct C_a52800 {
    unsigned f_a52800(C_a52800_5* x1, C_a52800_6* x2);
    void* m0;
    C_a52800_4* m8;
};
struct C_a52800_1 {
    void* m0;
    C_a52800_4* m8;
};
struct C_a52800_2 {
    unsigned char m0;
};
struct C_a52800_3 {
    unsigned char m0;
};
struct C_a52800_4 {
    void sub_0a50360();
};
struct C_a52800_5 {
    void sub_0a528b0(void*);
};
struct C_a52800_6 {
    C_a52800_2* m0;
    void* m8;
};
extern C_a52800_3 data_16dac1b;
extern char data_16dac2f;
unsigned C_a52800::f_a52800(C_a52800_5* x1, C_a52800_6* x2) {
    C_a52800_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 20) {
        return 0;
    }
    C_a52800_3* x10_3 = &data_16dac1b;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16dac2f) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_3->m0;
            x10_3 = x10_3 + 1;
            if (x12_1 != x13_1) {
                return 0;
            }
            continue;
        }
        break;
    } while (1);
    C_a52800_1 fr0;
    fr0.m0 = m0;
    C_a52800_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0a528b0(&fr0);
    fr0.m8->sub_0a50360();
    return 1;
}
}

namespace at_a528b0 {
struct C_a528b0_0;
struct C_a528b0_1;
struct C_a528b0_2;
struct C_a528b0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_a528b0_1* m20;
    char _28[0x8];
};
struct C_a528b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_a528b0_2 {
    void* m0;
    void* m8;
};
void sub_0a50360(void*);
extern char data_1befbe8;
void* f_a528b0(void* x0, C_a528b0_2* x1) {
    C_a528b0_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1befbe8;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_a528b0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_a528b0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0a50360(nullptr);
    return x0;
}
}

namespace at_a52a90 {
struct C_a52a90;
struct C_a52a90_1;
struct C_a52a90_2;
struct C_a52a90_3;
struct C_a52a90_4;
struct C_a52a90_5;
struct C_a52a90_6;
struct C_a52a90_7;
struct C_a52a90_8;
struct C_a52a90 {
    unsigned f_a52a90();
    void* m0;
};
struct C_a52a90_1 {
    float m0;
};
struct C_a52a90_2 {
    void sub_0a52c20(void*);
    C_a52a90_7* m0;
    C_a52a90_8* m8;
};
struct C_a52a90_3 {
    char _0[0x4b8];
    C_a52a90_4* m4b8;
    Owner* m4c0;
};
struct C_a52a90_4 {
    char _0[0x80];
    C_a52a90_5* m80;
};
struct C_a52a90_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    float mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_a52a90_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a52a90_1 mb0;
    char _b4[0x2c];
    unsigned char me0;
};
struct C_a52a90_7 {
    char _0[0x80];
    C_a52a90_6* m80;
};
struct C_a52a90_8 {
    void sub_0a4f860();
};
void sub_0007370();
void sub_001bcf0();
extern C_a52a90_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
unsigned C_a52a90::f_a52a90() {
    float s8_1;
    C_a52a90_1* x8_7;
    C_a52a90_2 fr0;
    C_a52a90_3* x20_1 = (C_a52a90_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_a52a90_4* x8_1 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
    }
    C_a52a90_5* x21_2 = x8_1->m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { x21_2->sub_0fb63e0(); }();
        }
        s8_1 = x21_2->mb0;
    } else {
        s8_1 = data_1cc6e10.m0;
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.sub_0a52c20(m0);
    C_a52a90_6* x19_2 = fr0.m0->m80;
    if (x19_2) {
        if (x19_2->me0 != 0) {
            [&]() INLINE noexcept { x19_2->sub_0fb63e0(); }();
        }
        x8_7 = &x19_2->mb0;
    } else {
        x8_7 = &data_1cc6e10;
    }
    float s9_1 = x8_7->m0;
    fr0.m8->sub_0a4f860();
    return (unsigned long)!(s8_1 < s9_1);
}
}

namespace at_a52e40 {
struct C_a52e40;
struct C_a52e40_1;
struct C_a52e40_2;
struct C_a52e40_3;
struct C_a52e40_4;
struct C_a52e40_5;
struct C_a52e40_6;
struct C_a52e40_7;
struct C_a52e40 {
    unsigned f_a52e40(C_a52e40_6* x1, C_a52e40_7* x2);
    void* m0;
    C_a52e40_4* m8;
};
struct C_a52e40_1 {
    unsigned char m0;
};
struct C_a52e40_2 {
    unsigned char m0;
};
struct C_a52e40_3 {
    unsigned char m0;
};
struct C_a52e40_4 {
    void sub_0a50360();
};
struct C_a52e40_5 {
    void* m0;
    C_a52e40_4* m8;
};
struct C_a52e40_6 {
    void sub_0a52f60(void*);
    void sub_0a52ff0(void*);
};
struct C_a52e40_7 {
    C_a52e40_1* m0;
    void* m8;
};
extern C_a52e40_2 data_16d40be;
extern char data_16d40c8;
extern C_a52e40_3 data_16e3574;
extern char data_16e3586;
unsigned C_a52e40::f_a52e40(C_a52e40_6* x1, C_a52e40_7* x2) {
    C_a52e40_1* x10_1;
    C_a52e40_2* x11_5;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    void* x9_1;
    C_a52e40_3* x9_3;
    C_a52e40_4* x9_5;
    unsigned x9_7;
    C_a52e40_4* x9_9;
    C_a52e40_5 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto La52e8c;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 18) {
        goto La52ee4;
    }
n2:;
    x9_3 = &data_16e3574;
La52e74:;
    if (x9_3 >= (__typeof__(x9_3))&data_16e3586) {
        goto La52e94;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto La52e74;
    }
La52e8c:;
    x9_7 = 0;
    goto La52ed4;
La52e94:;
    fr0.m0 = m0;
    x9_5 = m8;
    fr0.m8 = x9_5;
    if (!x9_5) {
        goto La52ebc;
    }
n5:;
    ((Owner*)x9_5)->__add_shared();
La52ebc:;
    x1->sub_0a52f60(&fr0);
La52ec8:;
    fr0.m8->sub_0a50360();
    x9_7 = 1;
La52ed4:;
    return x9_7;
La52ee4:;
    if ((unsigned long)x9_1 != 10) {
        goto La52e8c;
    }
n6:;
    x11_5 = &data_16d40be;
La52efc:;
    if (x11_5 >= (__typeof__(x11_5))&data_16d40c8) {
        goto La52f1c;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_7 = 0;
    x14_1 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_1) {
        goto La52efc;
    }
    goto La52ed4;
La52f1c:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto La52f44;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
La52f44:;
    x1->sub_0a52ff0(&fr0);
    goto La52ec8;
}
}

namespace at_a543d0 {
struct C_a543d0_4;
struct C_a543d0;
struct C_a543d0_1;
struct C_a543d0_2;
struct C_a543d0_3;
struct C_a543d0_4 {
    void sub_07e57e0(void*);
};
struct C_a543d0 {
    void f_a543d0(void* x1, C_a543d0_3* x2);
    char _0[0x18];
    C_a543d0_4 m18;
};
struct C_a543d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_a543d0_2 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_a543d0_1* m20;
    char _28[0x8];
};
struct C_a543d0_3 {
    void* m0;
    void* m8;
};
void sub_0a4f860(void*) noexcept;
extern char data_1befd08;
void C_a543d0::f_a543d0(void* x1, C_a543d0_3* x2) {
    C_a543d0_1* x0_3p;
    void* x8_1;
    void* x9_1;
    C_a543d0_2 fr0;
    m18.sub_07e57e0(x1);
    x8_1 = x2->m0;
    x9_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    fr0.m0 = &data_1befd08;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_a543d0_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_a543d0_1* x0_6pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6pe) {
            x0_6pe->v4();
        } else {
            if (x0_6pe) {
                x0_6pe->v5();
            }
        }
        sub_0a4f860(nullptr);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    m18.sub_07e57e0(&fr0);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    sub_0a4f860(nullptr);
}
}

namespace at_a545f0 {
struct C_a545f0;
struct C_a545f0_1;
struct C_a545f0_2;
struct C_a545f0_3;
struct C_a545f0 {
    void f_a545f0(C_a545f0_3* x1);
    void* m0;
    void* m8;
};
struct C_a545f0_1 {
    char _0[0x2b8];
    C_a545f0_2* m2b8;
    Owner* m2c0;
};
struct C_a545f0_2 {
    void sub_0fac040();
};
struct C_a545f0_3 {
    C_a545f0_1* m0;
};
void C_a545f0::f_a545f0(C_a545f0_3* x1) {
    C_a545f0_1* x9_1 = x1->m0;
    C_a545f0_2* x8_1 = x9_1->m2b8;
    Owner* x21_1 = x9_1->m2c0;
    if (isAlive(RareCopy((const void*)x8_1, (Owner*)x21_1))) {
        x1->m0->m2b8->sub_0fac040();
    }
    C_a545f0_1* x8_5 = x1->m0;
    Owner* x20_2 = x8_5->m2c0;
    x8_5->m2b8 = nullptr;
    x8_5->m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_a54760 {
struct C_a54760;
struct C_a54760_1;
struct C_a54760 {
    void f_a54760();
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_a54760_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1befcc0;
void C_a54760::f_a54760() {
    C_a54760_1* x0_2 = (C_a54760_1*)::operator new(64);
    x0_2->m0 = &data_1befcc0;
    x0_2->m10 = m10;
    Owner* x8_4 = m18;
    x0_2->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    void* x8_6 = m28;
    x0_2->m38 = m38;
    x0_2->m28 = x8_6;
    void* x8_7 = m20;
    x0_2->m30 = m30;
    x0_2->m20 = x8_7;
}
}

namespace at_a547e0 {
struct C_a547e0;
struct C_a547e0_1;
struct C_a547e0 {
    void f_a547e0(C_a547e0_1* x1);
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_a547e0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    Owner* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1befcc0;
void C_a547e0::f_a547e0(C_a547e0_1* x1) {
    x1->m0 = &data_1befcc0;
    x1->m10 = m10;
    Owner* x8_4 = m18;
    x1->m18 = x8_4;
    if (x8_4) {
        x8_4->__add_shared();
    }
    void* x8_6 = m28;
    x1->m38 = m38;
    x1->m28 = x8_6;
    void* x8_7 = m20;
    x1->m30 = m30;
    x1->m20 = x8_7;
}
}

namespace at_a54880 {
struct C_a54880_0 {
    void sub_0a54890(void*);
    C_a54880_0() {}
    C_a54880_0(const C_a54880_0&);
};
C_a54880_0 f_a54880(void* x0) {
    C_a54880_0 result;
    result.sub_0a54890(((char*)x0 + 16));
    return result;
}
}

namespace at_a54fb0 {
struct C_a54fb0;
struct C_a54fb0_1;
struct C_a54fb0 {
    void sub_0a55040(unsigned long);
    void f_a54fb0(void* x1, unsigned p2);
};
struct C_a54fb0_1 {
    void* m0;
    unsigned long m8;
};
void sub_0cc12b0(unsigned, void*, unsigned, void*);
extern char data_16ebe7d;
void C_a54fb0::f_a54fb0(void* x1, unsigned p2) {
    unsigned long x0_2;
    C_a54fb0_1 fr0;
    x0_2 = (unsigned long)::operator new(448);
    fr0.m0 = &data_16ebe7d;
    fr0.m8 = 30;
    {
    auto c5_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_0cc12b0((unsigned)x0_2, x1, p2, &fr0);
    c5.on = false;
    }
    {
    auto c6_ = [&]() INLINE {
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0a55040(x0_2);
    c6.on = false;
    }
}
}

namespace at_a55340 {
struct C_a55340;
struct C_a55340_1;
struct C_a55340_2;
struct C_a55340_3;
struct C_a55340_4;
struct C_a55340_5;
struct C_a55340 {
    void f_a55340(C_a55340_5* x1);
    C_a55340_2* m0;
};
struct C_a55340_1 {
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
    virtual void v16(unsigned);
};
struct C_a55340_2 {
    char _0[0xd8];
    C_a55340_1* md8;
    Owner* me0;
};
struct C_a55340_3 {
    bool sub_109f7b0(void*);
    void* m0;
};
struct C_a55340_4 {
    void* m0;
    unsigned long m8;
};
struct C_a55340_5 {
    void* m0;
};
extern char data_16dad2d;
void C_a55340::f_a55340(C_a55340_5* x1) {
    bool x0_2;
    Owner* x19_2;
    C_a55340_1* x8_3;
    C_a55340_2* x9_3;
    C_a55340_3 fr18;
    C_a55340_4 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16dad2d;
    fr8.m8 = 7;
    {
    auto c9_ = [&]() INLINE {
    };
    Guard<decltype(c9_)> c9{c9_, true};
    x0_2 = fr18.sub_109f7b0(&fr8);
    c9.on = false;
    }
    x9_3 = m0;
    x19_2 = x9_3->me0;
    x8_3 = x9_3->md8;
    if (x19_2) {
        x19_2->__add_shared();
    }
    HOLDS((unsigned long)x19_2);
    x8_3->v16(x0_2);
}
}

namespace at_a568a0 {
struct C_a568a0;
struct C_a568a0_1;
struct C_a568a0_2;
struct C_a568a0_3;
struct C_a568a0 {
    C_a568a0_1 f_a568a0();
    char _0[0x8];
    C_a568a0_2* m8;
};
struct C_a568a0_1 {
    C_a568a0_1() {}
    C_a568a0_1(const C_a568a0_1&);
    void* m0;
};
struct C_a568a0_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_a568a0_3* m2a8;
};
struct C_a568a0_3 {
    void sub_0a568f0();
};
C_a568a0_1 C_a568a0::f_a568a0() {
    C_a568a0_1 result;
    C_a568a0_2* x8_1 = m8;
    if ((x8_1->m40 & 1073742103) == 279) {
        x8_1->m2a8->sub_0a568f0();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_a568f0 {
struct C_a568f0_0;
struct C_a568f0_1;
struct C_a568f0_2;
struct C_a568f0_0 {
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
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
};
struct C_a568f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_a568f0_2 {
    char _0[0xd8];
    C_a568f0_0* md8;
    C_a568f0_1* me0;
};
void f_a568f0(C_a568f0_2* x0) {
    C_a568f0_0* x0_1;
    C_a568f0_1* x19_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0) {
        x0_1 = x0->md8;
        x19_1 = x0->me0;
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        if (x0_1) {
            cw.on = true;
            x0_1->v42();
            cw.on = false;
        }
        if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
        return;
    }
}
}

namespace at_a57280 {
struct C_a57280;
struct C_a57280_1;
struct C_a57280_2;
struct C_a57280 {
    void sub_0943e90(void*, void*, void*);
    void f_a57280(void* x1);
    void* m0;
};
struct C_a57280_1 {
    void* m0;
    unsigned long m8;
};
struct C_a57280_2 {
    void* m0;
    void* m8;
};
extern char data_16c66b4;
extern char data_1bf0008;
void C_a57280::f_a57280(void* x1) {
    C_a57280_1 fr10;
    C_a57280_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c66b4;
    fr10.m8 = 11;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf0008;
}
}

namespace at_a5c170 {
struct C_a5c170_3;
struct C_a5c170_4;
struct C_a5c170;
struct C_a5c170_1;
struct C_a5c170_2;
struct C_a5c170_3 {
};
struct C_a5c170_4 {
};
struct C_a5c170 {
    void f_a5c170() noexcept;
    char _0[0x1b0];
    C_a5c170_3 m1b0;
    char _1b1[0xf];
    C_a5c170_4 m1c0;
    char _1c1[0x147];
    void* m308;
    Owner* m310;
    void* m318;
    Owner* m320;
};
struct C_a5c170_1 {
    void sub_0e24ae0(void*, void*, void*);
    void* m0;
    Owner* m8;
};
struct C_a5c170_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16c0c94;
extern char data_16cea5a;
void C_a5c170::f_a5c170() noexcept {
    C_a5c170_1 fr10;
    C_a5c170_2 fr0;
    fr0.m0 = &data_16c0c94;
    void* x3_1 = &m1b0;
    fr0.m8 = 30;
    fr10.sub_0e24ae0(this, &fr0, x3_1);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_1 = m310;
    m308 = x8_4;
    m310 = x9_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr0.m0 = &data_16cea5a;
    void* x3_2 = &m1c0;
    fr0.m8 = 29;
    fr10.sub_0e24ae0(this, &fr0, x3_2);
    void* x8_10 = fr10.m0;
    Owner* x9_4 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x20_3 = m320;
    m318 = x8_10;
    m320 = x9_4;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a5d3d0 {
struct C_a5d3d0;
struct C_a5d3d0_1;
struct C_a5d3d0_2;
struct C_a5d3d0_3;
struct C_a5d3d0_4;
struct C_a5d3d0_5;
struct C_a5d3d0 {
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
    void sub_0a5dc60();
    void sub_0cc5190(unsigned);
    void f_a5d3d0();
    char _8[0x2a0];
    C_a5d3d0_3* m2a8;
    char _2b0[0x40];
    unsigned m2f0;
    unsigned m2f4;
    unsigned m2f8;
    char _2fc[0xc];
    C_a5d3d0_4* m308;
};
struct C_a5d3d0_1 {
    void* m0;
    Owner* m8;
};
struct C_a5d3d0_2 {
    void* m0;
    unsigned long m8;
};
struct C_a5d3d0_3 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
struct C_a5d3d0_4 {
    char _0[0x58];
    C_a5d3d0_5* m58;
};
struct C_a5d3d0_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
extern char data_16d45e3;
extern char data_16dc7b9;
void C_a5d3d0::f_a5d3d0() {
    C_a5d3d0_1 fr10;
    C_a5d3d0_2 fr0;
    sub_0cc5190(1);
    C_a5d3d0_3* x8_1 = m2a8;
    m2f0 = 0;
    m2f4 = x8_1->m24;
    m2f8 = x8_1->m28;
    sub_0a5dc60();
    put<21>(&fr10, this);
    Owner* x20_1 = fr10.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
    C_a5d3d0_4* x19_2 = m308;
    fr0.m0 = &data_16d45e3;
    fr0.m8 = 4;
    C_a5d3d0_5* x0_4 = x19_2->m58;
    if (x0_4) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = (Owner*)5;
        x0_4->sub_10d4ee0(&fr10, &fr0);
        C_a5d3d0_5* x0_5 = x19_2->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = (Owner*)5;
        x0_5->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_a5f1b0 {
struct C_a5f1b0;
struct C_a5f1b0_1;
struct C_a5f1b0 {
    void f_a5f1b0(C_a5f1b0_1* x1);
    char _0[0x304];
    unsigned char m304;
    char _305[0x24];
    unsigned char m329;
};
struct C_a5f1b0_1 {
    char _0[0x8];
    Owner* m8;
};
void C_a5f1b0::f_a5f1b0(C_a5f1b0_1* x1) {
    Owner* x0_1 = x1->m8;
    if (x0_1) {
        x0_1->__add_weak();
        m304 = 1;
        x0_1->__release_weak();
    } else {
        m304 = 1;
    }
    m329 = 1;
}
}

namespace at_a5f6f0 {
struct C_a5f6f0;
struct C_a5f6f0_1;
struct C_a5f6f0_3;
struct C_a5f6f0_2;
struct C_a5f6f0 {
    void sub_0cc6af0() noexcept;
    void f_a5f6f0() noexcept;
    char _0[0x80];
    C_a5f6f0_2* m80;
    char _88[0x230];
    C_a5f6f0_1* m2b8;
    Owner* m2c0;
    char _2c8[0x62];
    unsigned char m32a;
    char _32b[0x1];
    float m32c;
};
struct C_a5f6f0_1 {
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
struct C_a5f6f0_3 {
    char _0[0x4];
    float m4;
};
struct C_a5f6f0_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_a5f6f0_3 mb0;
    char _b8[0x28];
    unsigned char me0;
};
extern C_a5f6f0_3 data_1cc6e10;
void C_a5f6f0::f_a5f6f0() noexcept {
    Owner* x20_1;
    C_a5f6f0_1* x21_1;
    bool x22_1;
    C_a5f6f0_2* x22_2;
    C_a5f6f0_3* x8_9;
    if (m32a == 0) {
        goto La5f79c;
    }
n1:;
    x21_1 = m2b8;
    x20_1 = m2c0;
    if (!x20_1) {
        goto La5f73c;
    }
n2:;
    x20_1->__add_shared();
    x20_1->__add_shared();
La5f73c:;
    x22_1 = isAlive((const void*)x21_1);
    if (x20_1) {
        goto La5f828;
    }
La5f768:;
    if (x22_1 && !(x21_1->v22() >> 0 & 1)) {
        goto La5f7b0;
    }
La5f780:;
    if (!x20_1) {
        goto La5f79c;
    }
La5f784:;
    x20_1->__release_shared();
La5f79c:;
    sub_0cc6af0();
    return;
La5f7b0:;
    x22_2 = m80;
    if (!x22_2) {
        goto La5f848;
    }
n9:;
    if (x22_2->me0 != 0) {
        goto La5f800;
    }
La5f7c0:;
    x8_9 = &x22_2->mb0;
La5f7c4:;
    if (!(x8_9->m4 < m32c)) {
        goto La5f780;
    }
n11:;
    x21_1->v21(1);
    m32a = 0;
    if (x20_1) {
        goto La5f784;
    }
    goto La5f79c;
La5f800:;
    x22_2->sub_0fb63e0();
    goto La5f7c0;
La5f828:;
    x20_1->__release_shared();
    goto La5f768;
La5f848:;
    x8_9 = &data_1cc6e10;
    goto La5f7c4;
}
}

}
// family 0x0a50bd0 _ZN3per9at_a50bd08C_a50bd08f_a50bd0EPv
// family 0x0a50ff0 _ZN3per9at_a50ff08C_a50ff08f_a50ff0Ev
// family 0x0a51ab0 _ZN3per9at_a51ab08f_a51ab0EPvS1_PNS0_10C_a51ab0_1E
// family 0x0a521f0 _ZN3per9at_a521f08C_a521f08f_a521f0Ev
// family 0x0a52800 _ZN3per9at_a528008C_a528008f_a52800EPNS0_10C_a52800_5EPNS0_10C_a52800_6E
// family 0x0a528b0 _ZN3per9at_a528b08f_a528b0EPvPNS0_10C_a528b0_2E
// family 0x0a52a90 _ZN3per9at_a52a908C_a52a908f_a52a90Ev
// family 0x0a52e40 _ZN3per9at_a52e408C_a52e408f_a52e40EPNS0_10C_a52e40_6EPNS0_10C_a52e40_7E
// family 0x0a543d0 _ZN3per9at_a543d08C_a543d08f_a543d0EPvPNS0_10C_a543d0_3E
// family 0x0a545f0 _ZN3per9at_a545f08C_a545f08f_a545f0EPNS0_10C_a545f0_3E
// family 0x0a54760 _ZN3per9at_a547608C_a547608f_a54760Ev
// family 0x0a547e0 _ZN3per9at_a547e08C_a547e08f_a547e0EPNS0_10C_a547e0_1E
// family 0x0a54880 _ZN3per9at_a548808f_a54880EPv
// family 0x0a54fb0 _ZN3per9at_a54fb08C_a54fb08f_a54fb0EPvj
// family 0x0a55340 _ZN3per9at_a553408C_a553408f_a55340EPNS0_10C_a55340_5E
// family 0x0a568a0 _ZN3per9at_a568a08C_a568a08f_a568a0Ev
// family 0x0a568f0 _ZN3per9at_a568f08f_a568f0EPNS0_10C_a568f0_2E
// family 0x0a57280 _ZN3per9at_a572808C_a572808f_a57280EPv
// family 0x0a5c170 _ZN3per9at_a5c1708C_a5c1708f_a5c170Ev
// family 0x0a5d3d0 _ZN3per9at_a5d3d08C_a5d3d08f_a5d3d0Ev
// family 0x0a5f1b0 _ZN3per9at_a5f1b08C_a5f1b08f_a5f1b0EPNS0_10C_a5f1b0_1E
// family 0x0a5f6f0 _ZN3per9at_a5f6f08C_a5f6f08f_a5f6f0Ev
