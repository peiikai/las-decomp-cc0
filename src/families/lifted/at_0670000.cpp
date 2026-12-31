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

namespace per {
namespace at_670840 {
struct C_670840;
struct C_670840_1;
struct C_670840_2;
struct C_670840_3;
struct C_670840_4;
struct C_670840 {
    unsigned f_670840();
    char _0[0x1250];
    C_670840_3* m1250;
    char _1258[0xb8];
    unsigned m1310;
    unsigned m1314;
    char _1318[0x68];
    unsigned m1380;
    unsigned m1384;
};
struct C_670840_1 {
    void* m0;
    unsigned long m8;
};
struct C_670840_2 {
    void* m0;
    unsigned long m8;
};
struct C_670840_3 {
    char _0[0x58];
    C_670840_4* m58;
};
struct C_670840_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16c7b70;
extern char data_16dc7b9;
unsigned C_670840::f_670840() {
    unsigned x8_1 = m1384;
    unsigned t1 = m1314;
    unsigned x8_2 = t1 - x8_1;
    if (((int)(t1 - x8_1) < 0 ? -x8_2 : x8_2) > 119304648) {
        return 0;
    }
    m1310 = -m1310;
    m1380 = -m1380;
    C_670840_3* x19_1 = m1250;
    C_670840_1 fr10;
    C_670840_2 fr0;
    fr0.m0 = &data_16c7b70;
    fr0.m8 = 8;
    C_670840_4* x0_2 = x19_1->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
        C_670840_4* x0_3 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4410(&fr10, &fr0);
    }
    return 1;
}
}

namespace at_670900 {
struct C_670900;
struct C_670900_1;
struct C_670900_2;
struct C_670900_3;
struct C_670900_4;
struct C_670900_5;
struct C_670900 {
    V4 f_670900();
    char _0[0x260];
    V4 m260;
};
struct C_670900_1 {
    V4 m0;
};
struct C_670900_2 {
    char _0[0x4b8];
    C_670900_3* m4b8;
    C_670900_4* m4c0;
};
struct C_670900_3 {
    char _0[0x80];
    C_670900_5* m80;
};
struct C_670900_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_670900_5 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_670900_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
void sub_0007370();
void sub_001bcf0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
extern C_670900_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
V4 C_670900::f_670900() {
    V4 q0_3;
    C_670900_1* x8_5;
    C_670900_2* x19_1 = (C_670900_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_670900_3* x21_2 = x19_1->m4b8;
    C_670900_4* x19_2 = x19_1->m4c0;
    if (x19_2) {
        ((Owner*)x19_2)->__add_shared();
        ((Owner*)x19_2)->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_2);
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
    if (!x22_1) {
        q0_3 = m260;
    } else {
        C_670900_5* x20_1 = x21_2->m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
            }
            x8_5 = &x20_1->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q0_1 = x8_5->m0;
        q0_3 = vMix(vMix(q0_1, vOne(vGet(q0_1, 2) + -3.5f), 0, 1, 4, 3), vOne(0.0f), 0, 1, 2, 4);
    }
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        x19_2->v2();
        ((Owner*)x19_2)->__release_weak();
        q0_3 = q0_3;
    }
    return q0_3;
}
}

namespace at_679c10 {
struct Asked { static INLINE bool alive(const void* p, Owner* c) { return isAlive(Copy(p, c)); } };      // outside the function: it has no counts of its own
struct C_679c10_0;
struct C_679c10_1;
struct C_679c10_0 {
    char _0[0x1300];
    void* m1300;
};
struct C_679c10_1 {
    char _0[0x8];
    C_679c10_0* m8;
    Owner* m10;
};
void sub_00f0c40(void*, void*);
void sub_0663010(void*) noexcept;
unsigned long f_679c10(C_679c10_1* x0, void* x1, void* x2) {
    Owner* x0_1;
    Owner* x19_1;
    C_679c10_0* x21_2;
    x0_1 = x0->m10;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0->m8;
    }
    auto cw_ = [&]() INLINE {
        sub_0663010(x19_1);
    };
    Guard<decltype(cw_)> cw{cw_, true};
    if (!Asked::alive((const void*)x21_2, (Owner*)x19_1)) {
    } else {
        sub_00f0c40(x21_2->m1300, x2);
    }
    return 3;
}
}

namespace at_67be20 {
struct C_67be20;
struct C_67be20_1;
struct C_67be20_2;
struct C_67be20_3;
struct C_67be20_4;
struct C_67be20 {
    void sub_067bf40(void*);
    void f_67be20(void* x1, C_67be20_3* x2, C_67be20_4* x3);
};
struct C_67be20_1 {
    void sub_10592d0(void*, void*, unsigned);
};
struct C_67be20_2 {
    void* m0;
    Owner* m8;
};
struct C_67be20_3 {
    void* m0;
    Owner* m8;
};
struct C_67be20_4 {
    unsigned m0;
};
void C_67be20::f_67be20(void* x1, C_67be20_3* x2, C_67be20_4* x3) {
    C_67be20_1* x0_2;
    Owner* x19_2;
    HIDDEN bool x23_2;
    C_67be20_2 fr0;
    x0_2 = (C_67be20_1*)::operator new(544);
    x19_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_2 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x23_2 != 0) {
            ::operator delete(x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_10592d0(x1, &fr0, x3->m0);
    x23_2 = 0;
    sub_067bf40(x0_2);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_67c270 {
struct C_67c270_0 {
    void* m0;
    Owner* m8;
};
void sub_0663010(void*);
void sub_067c340(void*, void*, unsigned);
LOCAL void f_67c270(C_67c270_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_2;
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
        sub_067c340(x21_2, x1, 1);
    }
    sub_0663010(x19_1);
}
}

namespace at_67c6d0 {
struct C_67c6d0_0 {
    void* m0;
    Owner* m8;
};
void sub_0663010(void*);
void sub_067c340(void*, void*, unsigned);
LOCAL void f_67c6d0(C_67c6d0_0* x0, void* x1) {
    Owner* x19_1;
    void* x21_2;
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
        sub_067c340(x21_2, x1, 0);
    }
    sub_0663010(x19_1);
}
}

namespace at_67e910 {
struct C_67e910_4;
struct C_67e910;
struct C_67e910_1;
struct C_67e910_2;
struct C_67e910_3;
struct C_67e910_4 {
    float sub_06680e0(unsigned);
};
struct C_67e910 {
    void f_67e910();
    char _0[0xff0];
    C_67e910_4 mff0;
};
struct C_67e910_1 {
    void* m0;
    unsigned long m8;
};
struct C_67e910_2 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_67e910_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_16d0608;
extern char data_1b50000;
extern C_67e910_2 data_1ca1d70;
extern C_67e910_3 data_1cab240;
void C_67e910::f_67e910() {
    C_67e910_1 fr0;
    mff0.sub_06680e0(0);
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
    fr0.m0 = &data_16d0608;
    fr0.m8 = 19;
    data_1ca1d70.sub_009fd60(&fr0, 0, 0, 0, 1.0f);
}
}

}
// family 0x0670840 _ZN3per9at_6708408C_6708408f_670840Ev
// family 0x0670900 _ZN3per9at_6709008C_6709008f_670900Ev
// family 0x0679c10 _ZN3per9at_679c108f_679c10EPNS0_10C_679c10_1EPvS3_
// family 0x067be20 _ZN3per9at_67be208C_67be208f_67be20EPvPNS0_10C_67be20_3EPNS0_10C_67be20_4E
// family 0x067c270 _ZN3per9at_67c2708f_67c270EPNS0_10C_67c270_0EPv
// family 0x067c6d0 _ZN3per9at_67c6d08f_67c6d0EPNS0_10C_67c6d0_0EPv
// family 0x067e910 _ZN3per9at_67e9108C_67e9108f_67e910Ev
