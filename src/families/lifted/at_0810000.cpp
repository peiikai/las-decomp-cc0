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

namespace per {
namespace at_8103b0 {
struct C_8103b0;
struct C_8103b0_6;
struct C_8103b0_7;
struct C_8103b0_1;
struct C_8103b0_2;
struct C_8103b0_3;
struct C_8103b0_4;
struct C_8103b0_5;
struct C_8103b0 {
    void* sub_0810490(void*, void*);
    C_8103b0_1* sub_0810670(void*);
    void f_8103b0(C_8103b0_5* x1);
};
struct C_8103b0_6 {
};
struct C_8103b0_7 {
};
struct C_8103b0_1 {
    char _0[0x30];
    C_8103b0_6 m30;
    char _31[0x2f];
    C_8103b0_7 m60;
};
struct C_8103b0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_8103b0_3 {
    void sub_0810ae0(void*);
    void sub_0810c20(void*);
    void* m0;
    char _8[0x18];
    C_8103b0_2* m20;
    char _28[0x8];
};
struct C_8103b0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_8103b0_5 {
    void* m0;
    void* m8;
};
extern char data_1bbe118;
extern char data_1bbe160;
void C_8103b0::f_8103b0(C_8103b0_5* x1) {
    C_8103b0_1* x0_3;
    C_8103b0_2* x0_5p;
    C_8103b0_2* x0_7p;
    void* x1_3;
    void* x1_4;
    void* x2_1;
    void* x8_1;
    C_8103b0_3 fr20;
    C_8103b0_4 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x8_1 = x1->m0;
    x2_1 = x1->m8;
    fr0.m10 = x8_1;
    fr0.m18 = x2_1;
    if (sub_0810490(x8_1, x2_1)) {
        {
        auto c4_ = [&]() INLINE {
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = sub_0810670(&fr0);
        c4.on = false;
        }
        x1_3 = &x0_3->m30;
        fr20.m0 = &data_1bbe118;
        fr20.m20 = (C_8103b0_2*)&fr20;
        fr20.sub_0810ae0(x1_3);
        x0_5p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
        x1_4 = &x0_3->m60;
        fr20.m0 = &data_1bbe160;
        fr20.m20 = (C_8103b0_2*)&fr20;
        fr20.sub_0810c20(x1_4);
        x0_7p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_7p) {
            x0_7p->v4();
        } else {
            if (x0_7p) {
                x0_7p->v5();
            }
        }
    }
}
}

namespace at_810de0 {
struct C_810de0_0;
struct C_810de0_1;
struct C_810de0_0 {
    void sub_011aca0(void*, void*);
    C_810de0_0() {}
    C_810de0_0(const C_810de0_0&);
};
struct C_810de0_1 {
    char _0[0x20];
    void* m20;
};
C_810de0_0 f_810de0(void* x0, C_810de0_1* x1) {
    C_810de0_0 result;
    result.sub_011aca0(x1, x1->m20);
    return result;
}
}

namespace at_811270 {
struct C_811270_0;
struct C_811270_1;
struct C_811270_0 {
    void sub_0811280(void*);
    C_811270_0() {}
    C_811270_0(const C_811270_0&);
};
struct C_811270_1 {
    void* m0;
};
C_811270_0 f_811270(void* x0, C_811270_1* x1) {
    C_811270_0 result;
    result.sub_0811280(x1->m0);
    return result;
}
}

namespace at_811600 {
struct C_811600_0 {
    char _0[0x18fc];
    unsigned char m18fc;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
unsigned f_811600() {
    return ((C_811600_0*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->m18fc;
}
}

namespace at_811700 {
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
void sub_0ce8680();
extern Single<6432>* data_1cb9fb8;
void f_811700() {
    (void*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    sub_0ce8680();
}
}

namespace at_812390 {
struct C_812390_0;
struct C_812390_1;
struct C_812390_0 {
    C_812390_0() {}
    C_812390_0(const C_812390_0&);
    void* m0;
    void* m8;
};
struct C_812390_1 {
    void sub_0ce33a0();
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
C_812390_0 f_812390() {
    C_812390_0 result;
    ((C_812390_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010))->sub_0ce33a0();
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_812ea0 {
struct C_812ea0_0;
struct C_812ea0_1;
struct C_812ea0_0 {
    C_812ea0_0() {}
    C_812ea0_0(const C_812ea0_0&);
    void* m0;
    void* m8;
};
struct C_812ea0_1 {
    unsigned long m0;
};
void sub_0dee060(unsigned long);
void sub_0dee290(unsigned);
void sub_0df2360(unsigned long);
extern C_812ea0_1 data_1cbb110;
C_812ea0_0 f_812ea0() {
    unsigned long x0_3;
    unsigned long x20_1;
    unsigned long x21_1;
    C_812ea0_0 result;
    x20_1 = data_1cbb110.m0;
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x20_1 == 0) {
        x0_3 = (unsigned long)::operator new(464);
        x20_1 = x0_3;
        cw.on = true;
        sub_0dee290((unsigned)x0_3);
        cw.on = false;
        x21_1 = data_1cbb110.m0;
        data_1cbb110.m0 = x20_1;
        if (x21_1 != 0) {
            sub_0dee060(x21_1);
            ::operator delete((void*)x21_1);
            x20_1 = data_1cbb110.m0;
        }
    }
    sub_0df2360(x20_1);
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_813320 {
struct C_813320_0 {
    C_813320_0() {}
    C_813320_0(const C_813320_0&);
    char _0[0x20];
    void* m20;
};
C_813320_0 f_813320() {
    C_813320_0 result;
    result.m20 = nullptr;
    return result;
}
}

namespace at_8146e0 {
struct C_8146e0_0;
struct C_8146e0_1;
struct C_8146e0_0 {
    C_8146e0_0() {}
    C_8146e0_0(const C_8146e0_0&);
    void* m0;
    void* m8;
};
struct C_8146e0_1 {
    unsigned m0;
};
void sub_0800ac0();
extern C_8146e0_1 data_1cb22c0;
C_8146e0_0 f_8146e0() {
    C_8146e0_0 result;
    unsigned t1 = data_1cb22c0.m0;
    if ((int)t1 >= 1) {
        if (t1 == 1) {
            sub_0800ac0();
        } else {
            data_1cb22c0.m0 = t1 - 1;
        }
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_815e00 {
struct C_815e00_0 {
    C_815e00_0() {}
    C_815e00_0(const C_815e00_0&);
    void* m0;
    void* m8;
};
void sub_00b2de0();
C_815e00_0 f_815e00() {
    C_815e00_0 result;
    sub_00b2de0();
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_817d80 {
struct C_817d80_0;
struct C_817d80_1;
struct C_817d80_2;
struct C_817d80_3;
struct C_817d80_0 {
    C_817d80_0() {}
    C_817d80_0(const C_817d80_0&);
    void* m0;
    char _8[0x18];
    void* m20;
};
struct C_817d80_1 {
    C_817d80_2* m0;
    void* m8;
};
struct C_817d80_2 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};
struct C_817d80_3 {
    C_817d80_1* m0;
};
extern char data_1bc0758;
C_817d80_0 f_817d80(void* x0, C_817d80_3* x1) {
    C_817d80_0 result;
    C_817d80_1* x10_1 = x1->m0;
    C_817d80_2* x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 4 || x9_1->m0 != 87 || x9_1->m1 != 97 || x9_1->m2 != 105 || x9_1->m3 != 116) {
        result.m20 = nullptr;
        return result;
    }
    result.m0 = &data_1bc0758;
    result.m20 = &result;
    return result;
}
}

namespace at_818650 {
struct C_818650_0;
struct C_818650_1;
struct C_818650_2;
struct C_818650_3;
struct C_818650_4;
struct C_818650_0 {
    C_818650_0() {}
    C_818650_0(const C_818650_0&);
    void* m0;
    char _8[0x18];
    void* m20;
};
struct C_818650_1 {
    C_818650_2* m0;
    void* m8;
};
struct C_818650_2 {
    unsigned char m0;
};
struct C_818650_3 {
    unsigned char m0;
};
struct C_818650_4 {
    C_818650_1* m0;
};
extern C_818650_3 data_16ebdd8;
extern char data_16ebde6;
extern char data_1bc0b00;
C_818650_0 f_818650(void* x0, C_818650_4* x1) {
    C_818650_0 result;
    C_818650_1* x10_1 = x1->m0;
    C_818650_2* x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 14) {
        result.m20 = nullptr;
        return result;
    }
    C_818650_3* x10_4 = &data_16ebdd8;
    do {
        if ((unsigned long)x10_4 < (unsigned long)&data_16ebde6) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        result.m0 = &data_1bc0b00;
        result.m20 = &result;
        return result;
    } while (1);
    result.m20 = nullptr;
    return result;
}
}

namespace at_818720 {
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
unsigned sub_0ce5ed0();
extern Single<6432>* data_1cb9fb8;
unsigned f_818720() {
    (void*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    return (unsigned long)(sub_0ce5ed0() & 1);
}
}

namespace at_818810 {
struct C_818810_0;
struct C_818810_1;
struct C_818810_2;
struct C_818810_3;
struct C_818810_0 {
    C_818810_0() {}
    C_818810_0(const C_818810_0&);
    void* m0;
    char _8[0x18];
    void* m20;
};
struct C_818810_1 {
    C_818810_2* m0;
    void* m8;
};
struct C_818810_2 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};
struct C_818810_3 {
    C_818810_1* m0;
};
extern char data_1bc0b48;
C_818810_0 f_818810(void* x0, C_818810_3* x1) {
    C_818810_0 result;
    C_818810_1* x10_1 = x1->m0;
    C_818810_2* x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 4 || x9_1->m0 != 83 || x9_1->m1 != 104 || x9_1->m2 != 111 || x9_1->m3 != 119) {
        result.m20 = nullptr;
        return result;
    }
    result.m0 = &data_1bc0b48;
    result.m20 = &result;
    return result;
}
}

namespace at_818970 {
struct C_818970_0;
struct C_818970_1;
struct C_818970_2;
struct C_818970_3;
struct C_818970_4;
struct C_818970_0 {
    C_818970_0() {}
    C_818970_0(const C_818970_0&);
    void* m0;
    char _8[0x18];
    void* m20;
};
struct C_818970_1 {
    C_818970_2* m0;
    void* m8;
};
struct C_818970_2 {
    unsigned char m0;
};
struct C_818970_3 {
    unsigned char m0;
};
struct C_818970_4 {
    C_818970_1* m0;
};
extern C_818970_3 data_16bb568;
extern char data_16bb571;
extern char data_1bc0c20;
C_818970_0 f_818970(void* x0, C_818970_4* x1) {
    C_818970_0 result;
    C_818970_1* x10_1 = x1->m0;
    C_818970_2* x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 9) {
        result.m20 = nullptr;
        return result;
    }
    C_818970_3* x10_4 = &data_16bb568;
    do {
        if ((unsigned long)x10_4 < (unsigned long)&data_16bb571) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        result.m0 = &data_1bc0c20;
        result.m20 = &result;
        return result;
    } while (1);
    result.m20 = nullptr;
    return result;
}
}

namespace at_818c20 {
struct C_818c20_0 {
    void sub_07eb110(unsigned);
    C_818c20_0() {}
    C_818c20_0(const C_818c20_0&);
};
C_818c20_0 f_818c20() {
    C_818c20_0 result;
    result.sub_07eb110(17);
    return result;
}
}

namespace at_818ca0 {
struct C_818ca0_0 {
    void sub_07eb110(unsigned);
    C_818ca0_0() {}
    C_818ca0_0(const C_818ca0_0&);
};
C_818ca0_0 f_818ca0() {
    C_818ca0_0 result;
    result.sub_07eb110(19);
    return result;
}
}

namespace at_818d20 {
struct C_818d20_0 {
    void sub_07eb110(unsigned);
    C_818d20_0() {}
    C_818d20_0(const C_818d20_0&);
};
C_818d20_0 f_818d20() {
    C_818d20_0 result;
    result.sub_07eb110(18);
    return result;
}
}

namespace at_818da0 {
struct C_818da0_0;
struct C_818da0_1;
struct C_818da0_2;
struct C_818da0_3;
struct C_818da0_4;
struct C_818da0_0 {
    C_818da0_0() {}
    C_818da0_0(const C_818da0_0&);
    void* m0;
    char _8[0x18];
    void* m20;
};
struct C_818da0_1 {
    C_818da0_2* m0;
    void* m8;
};
struct C_818da0_2 {
    unsigned char m0;
};
struct C_818da0_3 {
    unsigned char m0;
};
struct C_818da0_4 {
    C_818da0_1* m0;
};
extern C_818da0_3 data_16bb568;
extern char data_16bb571;
extern char data_1bc0dd0;
C_818da0_0 f_818da0(void* x0, C_818da0_4* x1) {
    C_818da0_0 result;
    C_818da0_1* x10_1 = x1->m0;
    C_818da0_2* x9_1 = x10_1->m0;
    if (!x9_1 || (unsigned long)x10_1->m8 != 9) {
        result.m20 = nullptr;
        return result;
    }
    C_818da0_3* x10_4 = &data_16bb568;
    do {
        if ((unsigned long)x10_4 < (unsigned long)&data_16bb571) {
            unsigned x12_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x13_1 = x10_4->m0;
            x10_4 = x10_4 + 1;
            if (x12_1 != x13_1) {
                break;
            }
            continue;
        }
        result.m0 = &data_1bc0dd0;
        result.m20 = &result;
        return result;
    } while (1);
    result.m20 = nullptr;
    return result;
}
}

namespace at_819670 {
struct C_819670_0;
struct C_819670_1;
struct C_819670_0 {
    void sub_08d0180(unsigned);
    C_819670_0() {}
    C_819670_0(const C_819670_0&);
};
struct C_819670_1 {
    unsigned char m0;
};
extern C_819670_1 data_1cc13c8;
C_819670_0 f_819670() {
    C_819670_0 result;
    result.sub_08d0180(data_1cc13c8.m0);
    return result;
}
}

namespace at_81ac60 {
struct C_81ac60_3;
struct C_81ac60_4;
struct C_81ac60;
struct C_81ac60_1;
struct C_81ac60_2;
struct C_81ac60_3 {
    void sub_081ad10();
};
struct C_81ac60_4 {
};
struct C_81ac60 {
    void f_81ac60();
    char _0[0x10];
    C_81ac60_2* m10;
    char _18[0x28];
    void* m40;
    Owner* m48;
    char _50[0x28];
    C_81ac60_3 m78;
    char _79[0xd7];
    C_81ac60_4 m150;
    char _151[0x1f];
    C_81ac60_1* m170;
    char _178[0x9];
    unsigned char m181;
};
struct C_81ac60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_81ac60_2 {
    void sub_1090760();
};
void C_81ac60::f_81ac60() {
    m10->sub_1090760();
    m78.sub_081ad10();
    C_81ac60_1* x0_3p = m170;
    m170 = nullptr;
    if ((void*)&m150 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    Owner* x20_1 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m181 = 1;
}
}

namespace at_81b8e0 {
struct C_81b8e0_5;
struct C_81b8e0;
struct C_81b8e0_1;
struct C_81b8e0_2;
struct C_81b8e0_3;
struct C_81b8e0_4;
struct C_81b8e0_5 {
};
struct C_81b8e0 {
    C_81b8e0_1 f_81b8e0();
    char _0[0x8];
    C_81b8e0_3* m8;
    char _10[0x8];
    void* m18;
    C_81b8e0_5 m20;
};
struct C_81b8e0_1 {
    C_81b8e0_1() {}
    C_81b8e0_1(const C_81b8e0_1&);
    C_81b8e0_4* m0;
    void* m8;
};
struct C_81b8e0_2 {
    void sub_1090b10(void*, void*, void*);
    C_81b8e0_4* m0;
    void* m8;
};
struct C_81b8e0_3 {
    char _0[0x10];
    void* m10;
    char _18[0x169];
    unsigned char m181;
};
struct C_81b8e0_4 {
    void* m0;
};
C_81b8e0_1 C_81b8e0::f_81b8e0() {
    C_81b8e0_1 result;
    C_81b8e0_2 fr0;
    C_81b8e0_3* x8_1 = m8;
    if (x8_1->m181 == 0) {
        void* x2_1 = m18;
        void* x1_1 = x8_1->m10;
        fr0.sub_1090b10(x1_1, x2_1, &m20);
        C_81b8e0_4* x8_2 = fr0.m0;
        if (x8_2) {
            x8_2 = (C_81b8e0_4*)((char*)x8_2 + *(unsigned long*)((char*)x8_2->m0 - 72));
        }
        void* x9_4 = fr0.m8;
        result.m0 = x8_2;
        result.m8 = x9_4;
    } else {
        result.m0 = nullptr;
        result.m8 = nullptr;
    }
    return result;
}
}

namespace at_81b950 {
struct C_81b950_0;
struct C_81b950_1;
struct C_81b950_2;
struct C_81b950_3;
struct C_81b950_4;
struct C_81b950_0 {
    void* m0;
};
struct C_81b950_1 {
    char _0[0xa8];
    unsigned char ma8;
    char _a9[0x3f];
    unsigned long me8;
    unsigned char mf0;
    char _f1[0x3f];
    unsigned long m130;
    char _138[0x8];
    void* m140;
    void* m148;
};
struct C_81b950_2 {
    void* m0;
    unsigned long m8;
};
struct C_81b950_3 {
    void* m0;
    unsigned long m8;
};
struct C_81b950_4 {
    void* m0;
    void* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_81b950_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_81b950(C_81b950_1* x0, C_81b950_2* x1, C_81b950_3* x2, C_81b950_4* x3) {
    C_81b950_0* x0_4;
    C_81b950_0* x0_6;
    C_81b950_0* x19_2;
    unsigned long x2_1;
    unsigned long x2_2;
    unsigned long x8_2;
    unsigned long x8_4;
    if (x0->m130 != 0) {
        x0->ma8 = 0;
        x0->me8 = 0;
        x0->mf0 = 0;
        x0->m130 = 0;
    }
    x2_1 = x1->m8;
    if (x2_1 >= 64) {
        x0_4 = lib___cxa_allocate_exception(16);
        x19_2 = x0_4;
        {
        auto c10_ = [&]() INLINE {
            lib___cxa_free_exception(x19_2);
        };
        Guard<decltype(c10_)> c10{c10_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        c10.on = false;
        }
        x19_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x19_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
    } else {
        x0->me8 = x2_1;
        if (x2_1 != 0) {
            (unsigned long)__builtin_memcpy(&x0->ma8, x1->m0, x2_1);
            x8_2 = x0->me8;
        } else {
            x8_2 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_2) + 168) = 0;
        x2_2 = x2->m8;
        if (x2_2 >= 64) {
            x0_6 = lib___cxa_allocate_exception(16);
            x19_2 = x0_6;
            {
            auto c11_ = [&]() INLINE {
                lib___cxa_free_exception(x19_2);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16e564e);
            c11.on = false;
            }
            x19_2->m0 = ((char*)&lib__ZTVSt12length_error + 16);
            lib___cxa_throw(x19_2, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
        }
        x0->m130 = x2_2;
        if (x2_2 != 0) {
            (unsigned long)__builtin_memcpy(&x0->mf0, x2->m0, x2_2);
            x8_4 = x0->m130;
        } else {
            x8_4 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_4) + 240) = 0;
        x0->m148 = x3->m8;
        x0->m140 = x3->m0;
    }
}
}

namespace at_81c6c0 {
struct C_81c6c0;
struct C_81c6c0_1;
struct C_81c6c0_2;
struct C_81c6c0_3;
struct C_81c6c0 {
    void f_81c6c0();
    char _0[0x188];
    C_81c6c0_2* m188;
    C_81c6c0_1* m190;
    C_81c6c0_3* m198;
    Owner* m1a0;
};
struct C_81c6c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_81c6c0_2 {
    void sub_0fac040();
};
struct C_81c6c0_3 {
    void sub_0fac040();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_81c6c0::f_81c6c0() {
    C_81c6c0_1* x20_1;
    Owner* x20_2;
    C_81c6c0_1* x20_3;
    Owner* x20_4;
    C_81c6c0_2* x8_1;
    C_81c6c0_3* x8_4;
    x8_1 = m188;
    x20_1 = m190;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m188->sub_0fac040();
        m188 = nullptr;
        x20_3 = m190;
        m190 = nullptr;
        if (!x20_3 || __atomic_fetch_sub((unsigned long*)((char*)x20_3 + 8), 1, __ATOMIC_ACQ_REL)) {
            goto L81c720;
        }
        x20_3->v2();
        ((Owner*)x20_3)->__release_weak();
        x8_4 = m198;
    } else {
L81c720:;
        x8_4 = m198;
    }
    x20_2 = m1a0;
    if (isAlive(Copy((const void*)x8_4, (Owner*)x20_2))) {
        m198->sub_0fac040();
        m198 = nullptr;
        x20_4 = m1a0;
        m1a0 = nullptr;
        if (x20_4) {
            x20_4->__release_shared();
        }
    }
}
}

namespace at_81cae0 {
struct C_81cae0;
struct C_81cae0_1;
struct C_81cae0_2;
struct C_81cae0 {
    void f_81cae0();
    char _0[0x18];
    void* m18;
    C_81cae0_2* m20;
};
struct C_81cae0_1 {
    float sub_081cba0();
    void* m0;
    C_81cae0_2* m8;
};
struct C_81cae0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_81cae0::f_81cae0() {
    C_81cae0_1 fr0;
    float s0_1 = fr0.sub_081cba0();
    void* x8_1 = fr0.m0;
    C_81cae0_2* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    C_81cae0_2* x19_1 = m20;
    m18 = x8_1;
    m20 = x9_1;
    if (x19_1 && !__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_1->v2();
        ((Owner*)x19_1)->__release_weak();
    }
    C_81cae0_2* x19_2 = fr0.m8;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_2->v2();
        ((Owner*)x19_2)->__release_weak();
    }
}
}

namespace at_81ed30 {
struct C_81ed30_0 {
    C_81ed30_0() {}
    C_81ed30_0(const C_81ed30_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e30e5;
C_81ed30_0 f_81ed30() {
    C_81ed30_0 result;
    result.m0 = &data_16e30e5;
    result.m8 = 5;
    return result;
}
}

namespace at_81ef50 {
struct C_81ef50;
struct C_81ef50_1;
struct C_81ef50 {
    void sub_0fb9120(void*);
    void f_81ef50();
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x20];
    void* m90;
    char _98[0x8];
    C_81ef50_1* ma0;
    char _a8[0x10];
    void* mb8;
    void* mc0;
};
struct C_81ef50_1 {
    C_81ef50_1* m0;
};
extern char data_1bc1a18;
extern char data_1bc1b00;
void C_81ef50::f_81ef50() {
    C_81ef50_1* x20_2;
    m0 = &data_1bc1b00;
    mb8 = ((char*)&data_1bc1b00 + 136);
    mc0 = ((char*)&data_1bc1b00 + 208);
    C_81ef50_1* x0_1 = ma0;
    if (x0_1) {
        do {
            x20_2 = x0_1->m0;
            ::operator delete(x0_1);
            x0_1 = x20_2;
        } while (x20_2);
    }
    void* x0_2 = m90;
    m90 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0fb9120(&data_1bc1a18);
}
}

namespace at_81f200 {
void* lib_operator_new__(void*) __asm__("_Znam");
LOCAL void f_81f200(void* x0, void* x1) {
    lib_operator_new__(x1);
}
}

namespace at_81f220 {
void f_81f220(void* x0, void* x1) {
    if (x1) {
        delete[] (char*)x1;
        return;
    }
}
}

namespace at_81f230 {
struct C_81f230_0;
struct C_81f230_1;
struct C_81f230_0 {
    void* m0;
};
struct C_81f230_1 {
    void* m0;
};
extern C_81f230_0 data_1cb24d8;
extern C_81f230_1 data_1cb24e0;
void f_81f230() noexcept {
    void* x0_1 = data_1cb24d8.m0;
    data_1cb24d8.m0 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))data_1cb24e0.m0)((unsigned long)x0_1);
    }
}
}

namespace at_81f2b0 {
struct C_81f2b0;
struct C_81f2b0_1;
struct C_81f2b0 {
    void f_81f2b0();
    char _0[0x38];
    unsigned m38;
    char _3c[0x24];
    C_81f2b0_1* m60;
    char _68[0x18];
    unsigned char m80;
};
struct C_81f2b0_1 {
    void sub_081aec0();
};
void C_81f2b0::f_81f2b0() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || m80 != 0) {
        return;
    }
    m80 = 1;
    C_81f2b0_1* x0_1 = m60;
    if (x0_1) {
        x0_1->sub_081aec0();
        return;
    }
}
}

namespace at_81f2e0 {
struct C_81f2e0;
struct C_81f2e0_1;
struct C_81f2e0 {
    void sub_081f310(void*, void*, void*);
    void f_81f2e0(void* x1, void* x2);
};
struct C_81f2e0_1 {
    void* m0;
    void* m8;
};
void C_81f2e0::f_81f2e0(void* x1, void* x2) {
    C_81f2e0_1 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_081f310(x1, x2, &fr0);
    cw.on = false;
}
}

}
// family 0x08103b0 _ZN3per9at_8103b08C_8103b08f_8103b0EPNS0_10C_8103b0_5E
// family 0x0810de0 _ZN3per9at_810de08f_810de0EPvPNS0_10C_810de0_1E
// family 0x0811270 _ZN3per9at_8112708f_811270EPvPNS0_10C_811270_1E
// family 0x0811600 _ZN3per9at_8116008f_811600Ev
// family 0x0811700 _ZN3per9at_8117008f_811700Ev
// family 0x0812390 _ZN3per9at_8123908f_812390Ev
// family 0x0812ea0 _ZN3per9at_812ea08f_812ea0Ev
// family 0x0813320 _ZN3per9at_8133208f_813320Ev
// family 0x08146e0 _ZN3per9at_8146e08f_8146e0Ev
// family 0x0815e00 _ZN3per9at_815e008f_815e00Ev
// family 0x0817d80 _ZN3per9at_817d808f_817d80EPvPNS0_10C_817d80_3E
// family 0x0818650 _ZN3per9at_8186508f_818650EPvPNS0_10C_818650_4E
// family 0x0818720 _ZN3per9at_8187208f_818720Ev
// family 0x0818810 _ZN3per9at_8188108f_818810EPvPNS0_10C_818810_3E
// family 0x0818970 _ZN3per9at_8189708f_818970EPvPNS0_10C_818970_4E
// family 0x0818c20 _ZN3per9at_818c208f_818c20Ev
// family 0x0818ca0 _ZN3per9at_818ca08f_818ca0Ev
// family 0x0818d20 _ZN3per9at_818d208f_818d20Ev
// family 0x0818da0 _ZN3per9at_818da08f_818da0EPvPNS0_10C_818da0_4E
// family 0x0819670 _ZN3per9at_8196708f_819670Ev
// family 0x081ac60 _ZN3per9at_81ac608C_81ac608f_81ac60Ev
// family 0x081b8e0 _ZN3per9at_81b8e08C_81b8e08f_81b8e0Ev
// family 0x081b950 _ZN3per9at_81b9508f_81b950EPNS0_10C_81b950_1EPNS0_10C_81b950_2EPNS0_10C_81b950_3EPNS0_10C_81b950_4E
// family 0x081c6c0 _ZN3per9at_81c6c08C_81c6c08f_81c6c0Ev
// family 0x081cae0 _ZN3per9at_81cae08C_81cae08f_81cae0Ev
// family 0x081ed30 _ZN3per9at_81ed308f_81ed30Ev
// family 0x081ef50 _ZN3per9at_81ef508C_81ef508f_81ef50Ev
// family 0x081f200 _ZN3per9at_81f2008f_81f200EPvS1_
// family 0x081f220 _ZN3per9at_81f2208f_81f220EPvS1_
// family 0x081f230 _ZN3per9at_81f2308f_81f230Ev
// family 0x081f2b0 _ZN3per9at_81f2b08C_81f2b08f_81f2b0Ev
// family 0x081f2e0 _ZN3per9at_81f2e08C_81f2e08f_81f2e0EPvS2_
