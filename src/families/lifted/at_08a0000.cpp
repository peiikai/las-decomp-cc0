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
#include "actor/random.h"

namespace per {
namespace at_8a21f0 {
struct C_8a21f0_0;
struct C_8a21f0_1;
struct C_8a21f0_0 {
    C_8a21f0_0() {}
    C_8a21f0_0(const C_8a21f0_0&);
    void* m0;
    void* m8;
};
struct C_8a21f0_1 {
    void sub_08a2240(void*, void*);
    void* m0;
    void* m8;
};
void sub_08a2480(void*);
C_8a21f0_0 f_8a21f0(void* x0, void* x1) {
    C_8a21f0_0 result;
    C_8a21f0_1 fr0;
    fr0.sub_08a2240(x0, x1);
    void* x8_1 = fr0.m0;
    void* x9_1 = fr0.m8;
    result.m0 = x8_1;
    result.m8 = x9_1;
    sub_08a2480(nullptr);
    return result;
}
}

namespace at_8a2b40 {
struct C_8a2b40 {
    void f_8a2b40();
    char _0[0x3a8];
    unsigned char m3a8;
    char _3a9[0x3];
    unsigned m3ac;
};
extern char data_1701ed0;
void C_8a2b40::f_8a2b40() {
    m3a8 = *(unsigned char*)((char*)&data_1701ed0 + (unsigned long)(randomNext() % 3));
    m3ac = 0;
}
}

namespace at_8a2ec0 {
struct C_8a2ec0_0;
struct C_8a2ec0_1;
struct C_8a2ec0_2;
struct C_8a2ec0_0 {
    unsigned long sub_088b270();
};
struct C_8a2ec0_1 {
    unsigned char m0;
};
struct C_8a2ec0_2 {
    void* m0;
};
void sub_08a54a0();
extern char data_1bc5278;
extern C_8a2ec0_1 data_1cb2880;
extern C_8a2ec0_2 data_1cb2888;
extern char data_1cb29c0;
unsigned long f_8a2ec0(void* x0, C_8a2ec0_0* x1) {
    sub_08a54a0();
    if ((void*)x1 != (void*)&data_1cb29c0) {
        if (!((unsigned long)__atomic_load_n(&data_1cb2880.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2880) != 0) {
            data_1cb2888.m0 = &data_1bc5278;
            __cxa_guard_release(&data_1cb2880);
        }
        if ((void*)x1 != (void*)&data_1cb2888) {
            return x1->sub_088b270();
        }
        return 1;
    }
    return 1;
}
}

namespace at_8a33c0 {
struct C_8a33c0;
struct C_8a33c0_1;
struct C_8a33c0_2;
struct C_8a33c0 {
    unsigned f_8a33c0(C_8a33c0_2* x1);
    char _0[0x39c];
    unsigned char m39c;
    char _39d[0x3];
    unsigned long m3a0;
};
struct C_8a33c0_1 {
    void sub_0146d70(void*);
    void* m0;
    Owner* m8;
};
struct C_8a33c0_2 {
    void* m0;
};
unsigned C_8a33c0::f_8a33c0(C_8a33c0_2* x1) {
    C_8a33c0_1 fr0;
    if (m39c == 0) {
        fr0.sub_0146d70(x1->m0);
        void* x8_2 = fr0.m0;
        Owner* x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__add_shared();
        }
        bool x21_1 = isAlive((const void*)x8_2);
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        if (x21_1) {
            m3a0 = 0x500003e4ccccdul;
            m39c = 1;
        }
    }
    return 0;
}
}

namespace at_8a4050 {
struct C_8a4050;
struct C_8a4050_1;
struct C_8a4050_2;
struct C_8a4050 {
    void sub_08a4110() noexcept;
    void f_8a4050() noexcept;
    char _0[0x398];
    unsigned char m398;
};
struct C_8a4050_1 {
    char _0[0x8];
    Owner* m8;
};
struct C_8a4050_2 {
    void* m0;
    unsigned long m8;
};
void lib_placedv_24(void*, void*, void*, unsigned, float) __asm__("placedv:24");
extern char data_16b6816;
void C_8a4050::f_8a4050() noexcept {
    C_8a4050_1 fr10;
    C_8a4050_2 fr0;
    if (m398 == 0) {
        fr0.m0 = &data_16b6816;
        fr0.m8 = 12;
        put<24, unsigned long, unsigned, float>(&fr10, this, (unsigned long)&fr0, 0, 0.10000000149011612f);
        Owner* x20_1 = fr10.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        m398 = 1;
    }
    sub_08a4110();
}
}

namespace at_8a67c0 {
struct C_8a67c0 {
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
    void sub_0fac040();
    void f_8a67c0();
    char _8[0x9a];
    unsigned char ma2;
    char _a3[0x19];
    unsigned mbc;
    unsigned char mc0;
};
void C_8a67c0::f_8a67c0() {
    if (ma2 >> 4 & 1) {
        v19();
    }
    if (mc0 != 3 || mbc != 4) {
        return;
    }
    sub_0fac040();
}
}

namespace at_8a7400 {
struct C_8a7400_0;
struct C_8a7400_1;
struct C_8a7400_2;
struct C_8a7400_0 {
    void sub_08c7cf0(void*) noexcept;
    C_8a7400_1* m0;
    Owner* m8;
};
struct C_8a7400_1 {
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
    char _44[0x20c];
    C_8a7400_2* m250;
};
struct C_8a7400_2 {
    unsigned sub_0023490(void*) noexcept;
    char _0[0x78];
    unsigned char m78;
};
void f_8a7400(void* x0) noexcept {
    C_8a7400_0 fr0;
    fr0.sub_08c7cf0(x0);
    C_8a7400_1* x19_1 = fr0.m0;
    C_8a7400_2* x0_2 = x19_1->m250;
    if (!x0_2 || x0_2->m78 == 4) {
        bool x8_2 = isActive((const void*)x19_1);
        x19_1->m40 = x19_1->m40 | 1;
        if (x8_2 != isActive((const void*)x19_1)) {
            x19_1->v10();
        }
    } else {
        if (x0_2->sub_0023490(nullptr) >> 0 & 1) {
            bool x8_8 = isActive((const void*)x19_1);
            x19_1->m40 = x19_1->m40 | 1;
            if (x8_8 != isActive((const void*)x19_1)) {
                x19_1->v10();
            }
        }
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8a7a90 {
struct C_8a7a90;
struct C_8a7a90_4;
struct C_8a7a90_1;
struct C_8a7a90_2;
struct C_8a7a90_5;
struct C_8a7a90_3;
struct C_8a7a90 {
    void f_8a7a90(C_8a7a90_3* x1);
    char _0[0x20];
    C_8a7a90_1* m20;
};
struct C_8a7a90_4 {
};
struct C_8a7a90_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8a7a90_4 m20;
    char _21[0x1f];
    C_8a7a90_2* m40;
};
struct C_8a7a90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_8a7a90_5 {
};
struct C_8a7a90_3 {
    void* m0;
    char _8[0x8];
    C_8a7a90_5 m10;
    char _11[0x1f];
    C_8a7a90_2* m30;
};
extern char data_1bc7da8;
void C_8a7a90::f_8a7a90(C_8a7a90_3* x1) {
    m20 = nullptr;
    C_8a7a90_1* x0_2 = (C_8a7a90_1*)::operator new(80);
    x0_2->m0 = &data_1bc7da8;
    x0_2->m10 = x1->m0;
    C_8a7a90_2* x0_3 = x1->m30;
    if (!x0_3) {
        x0_2->m40 = nullptr;
    } else {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_8a7a90_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_8a7bc0 {
struct C_8a7bc0_3;
struct C_8a7bc0;
struct C_8a7bc0_4;
struct C_8a7bc0_1;
struct C_8a7bc0_2;
struct C_8a7bc0_3 {
};
struct C_8a7bc0 {
    void* f_8a7bc0();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8a7bc0_3 m20;
    char _21[0x1f];
    C_8a7bc0_2* m40;
};
struct C_8a7bc0_4 {
};
struct C_8a7bc0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8a7bc0_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_8a7bc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
extern char data_1bc7da8;
void* C_8a7bc0::f_8a7bc0() {
    C_8a7bc0_1* x0_2;
    C_8a7bc0_2* x0_3;
    void* x0_5;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_8a7bc0_1*)::operator new(80);
    x0_2->m0 = &data_1bc7da8;
    x0_2->m10 = m10;
    x0_3 = m40;
    if (x0_3) {
        if ((void*)&m20 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_5;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    return x0_2;
}
}

namespace at_8a7c60 {
struct C_8a7c60_3;
struct C_8a7c60;
struct C_8a7c60_1;
struct C_8a7c60_4;
struct C_8a7c60_2;
struct C_8a7c60_3 {
};
struct C_8a7c60 {
    void f_8a7c60(C_8a7c60_2* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8a7c60_3 m20;
    char _21[0x1f];
    C_8a7c60_1* m40;
};
struct C_8a7c60_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_8a7c60_4 {
};
struct C_8a7c60_2 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8a7c60_4 m20;
    char _21[0x1f];
    void* m40;
};
extern char data_1bc7da8;
void C_8a7c60::f_8a7c60(C_8a7c60_2* x1) {
    x1->m0 = &data_1bc7da8;
    x1->m10 = m10;
    C_8a7c60_1* x8_4 = m40;
    if (x8_4) {
        if ((void*)&m20 == (void*)x8_4) {
            x1->m40 = &x1->m20;
            m40->v3(&x1->m20);
            return;
        }
        x1->m40 = x8_4->v2();
        return;
    }
    x1->m40 = nullptr;
}
}

namespace at_8a7d10 {
struct C_8a7d10_2;
struct C_8a7d10;
struct C_8a7d10_1;
struct C_8a7d10_2 {
};
struct C_8a7d10 {
    void f_8a7d10();
    char _0[0x20];
    C_8a7d10_2 m20;
    char _21[0x1f];
    C_8a7d10_1* m40;
};
struct C_8a7d10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_8a7d10::f_8a7d10() {
    void* x8_1 = &m20;
    C_8a7d10_1* x0_1p = m40;
    if ((void*)x8_1 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    ::operator delete(this);
}
}

namespace at_8aa980 {
struct C_8aa980_3;
struct C_8aa980;
struct C_8aa980_4;
struct C_8aa980_1;
struct C_8aa980_2;
struct C_8aa980_3 {
};
struct C_8aa980 {
    void* f_8aa980();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8aa980_3 m20;
    char _21[0x1f];
    C_8aa980_2* m40;
};
struct C_8aa980_4 {
};
struct C_8aa980_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8aa980_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_8aa980_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
extern char data_1bc84f0;
void* C_8aa980::f_8aa980() {
    C_8aa980_1* x0_2;
    C_8aa980_2* x0_3;
    void* x0_5;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_8aa980_1*)::operator new(80);
    x0_2->m0 = &data_1bc84f0;
    x0_2->m10 = m10;
    x0_3 = m40;
    if (x0_3) {
        if ((void*)&m20 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_5;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    return x0_2;
}
}

namespace at_8aaa20 {
struct C_8aaa20_3;
struct C_8aaa20;
struct C_8aaa20_1;
struct C_8aaa20_4;
struct C_8aaa20_2;
struct C_8aaa20_3 {
};
struct C_8aaa20 {
    void f_8aaa20(C_8aaa20_2* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_8aaa20_3 m20;
    char _21[0x1f];
    C_8aaa20_1* m40;
};
struct C_8aaa20_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_8aaa20_4 {
};
struct C_8aaa20_2 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_8aaa20_4 m20;
    char _21[0x1f];
    void* m40;
};
extern char data_1bc84f0;
void C_8aaa20::f_8aaa20(C_8aaa20_2* x1) {
    x1->m0 = &data_1bc84f0;
    x1->m10 = m10;
    C_8aaa20_1* x8_4 = m40;
    if (x8_4) {
        if ((void*)&m20 == (void*)x8_4) {
            x1->m40 = &x1->m20;
            m40->v3(&x1->m20);
            return;
        }
        x1->m40 = x8_4->v2();
        return;
    }
    x1->m40 = nullptr;
}
}

namespace at_8aacf0 {
struct C_8aacf0;
struct C_8aacf0_1;
struct C_8aacf0_2;
struct C_8aacf0_3;
struct C_8aacf0_4;
struct C_8aacf0 {
    C_8aacf0_2 f_8aacf0();
    char _0[0x8];
    void* m8;
};
struct C_8aacf0_1 {
    char _0[0x2f0];
    C_8aacf0_4* m2f0;
    void* m2f8;
};
struct C_8aacf0_2 {
    C_8aacf0_2() {}
    C_8aacf0_2(const C_8aacf0_2&);
    void* m0;
    void* m8;
};
struct C_8aacf0_3 {
    void sub_08aadc0(void*);
    C_8aacf0_1* m0;
    Owner* m8;
};
struct C_8aacf0_4 {
    void sub_08aaf00(void*);
};
C_8aacf0_2 C_8aacf0::f_8aacf0() {
    Owner* x20_1;
    C_8aacf0_1* x8_1;
    C_8aacf0_2 result;
    C_8aacf0_3 fr0;
    fr0.sub_08aadc0(m8);
    x8_1 = fr0.m0;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x8_1->m2f0->sub_08aaf00(x8_1->m2f8);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_8aaf00 {
struct C_8aaf00;
struct C_8aaf00_1;
struct C_8aaf00_2;
struct C_8aaf00_3;
struct C_8aaf00 {
    void f_8aaf00(Owner* x1);
    char _0[0xf8];
    C_8aaf00_1* mf8;
    Owner* m100;
};
struct C_8aaf00_1 {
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
    virtual bool v13(void*);
    void sub_10bd500(unsigned);
    void sub_10bd660(unsigned);
};
struct C_8aaf00_2 {
    unsigned char m0;
};
struct C_8aaf00_3 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b51300;
extern C_8aaf00_2 data_1cab3a0;
extern __attribute__((aligned(8))) C_8aaf00_3 data_1cab3a8;
void C_8aaf00::f_8aaf00(Owner* x1) {
    bool x0_2;
    C_8aaf00_1* x20_1;
    Owner* x21_1;
    Owner* x22_1;
    auto cw_ = [&]() INLINE {
        if (x22_1) {
            x22_1->__release_shared();
        }
        if (x1) {
            x1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1) {
        x1->__add_shared();
    }
    x20_1 = mf8;
    x22_1 = m100;
    if (x22_1) {
        x22_1->__add_shared();
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab3a0.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab3a0) != 0) {
        data_1cab3a8.m0 = &data_1b51300;
        __cxa_guard_release(&data_1cab3a0);
    }
    if (x20_1) {
        cw.on = true;
        x0_2 = x20_1->v13(&data_1cab3a8);
        cw.on = false;
        if (x0_2) {
            if (x22_1) {
                x22_1->__add_shared();
                x21_1 = x22_1;
L8aaf94:;
                x22_1->__release_shared();
            } else {
                x21_1 = nullptr;
            }
        } else {
L8ab004:;
            x21_1 = nullptr;
            x20_1 = nullptr;
            if (x22_1) {
                goto L8aaf94;
            }
        }
    } else {
        goto L8ab004;
    }
    if (x1) {
        x1->__release_shared();
    }
    if (isAlive(Copy((const void*)x20_1, (Owner*)x21_1))) {
        x20_1->sub_10bd500(0);
        x20_1->sub_10bd660(1);
    }
    if (x21_1) {
        x21_1->__release_shared();
    }
}
}

namespace at_8aca00 {
struct C_8aca00;
struct C_8aca00_1;
struct C_8aca00 {
    void sub_08aca70(void*);
    void f_8aca00(void* x1, void* x2);
};
struct C_8aca00_1 {
    void* m0;
};
void sub_08c3f10(unsigned, void*, void*);
extern char data_1bc87c8;
void C_8aca00::f_8aca00(void* x1, void* x2) {
    C_8aca00_1* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_8aca00_1*)::operator new(864);
    cw.on = true;
    sub_08c3f10((unsigned)(unsigned long)x0_2, x1, x2);
    cw.on = false;
    x0_2->m0 = &data_1bc87c8;
    sub_08aca70(x0_2);
}
}

namespace at_8acc70 {
struct C_8acc70_0 {
    unsigned long sub_088b270();
};
void sub_08ad630();
extern char data_1cb2a30;
unsigned long f_8acc70(void* x0, C_8acc70_0* x1) {
    sub_08ad630();
    if ((void*)x1 != (void*)&data_1cb2a30) {
        return x1->sub_088b270();
    }
    return 1;
}
}

namespace at_8acdb0 {
struct C_8acdb0;
struct C_8acdb0_1;
struct C_8acdb0_2;
struct C_8acdb0_3;
struct C_8acdb0 {
    bool sub_08c4510();
    bool f_8acdb0();
};
struct C_8acdb0_1 {
    void sub_08c7cf0(void*);
    C_8acdb0_2* m0;
    Owner* m8;
};
struct C_8acdb0_2 {
    char _0[0x250];
    C_8acdb0_3* m250;
};
struct C_8acdb0_3 {
    void sub_00231b0(void*, unsigned);
};
bool C_8acdb0::f_8acdb0() {
    C_8acdb0_1 fr0;
    bool x0_1 = sub_08c4510();
    if (!x0_1) {
        fr0.sub_08c7cf0(this);
        fr0.m0->m250->sub_00231b0(nullptr, 1);
        Owner* x20_2 = fr0.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    return (bool)(x0_1 & 1);
}
}

}
// family 0x08a21f0 _ZN3per9at_8a21f08f_8a21f0EPvS1_
// family 0x08a2b40 _ZN3per9at_8a2b408C_8a2b408f_8a2b40Ev
// family 0x08a2ec0 _ZN3per9at_8a2ec08f_8a2ec0EPvPNS0_10C_8a2ec0_0E
// family 0x08a33c0 _ZN3per9at_8a33c08C_8a33c08f_8a33c0EPNS0_10C_8a33c0_2E
// family 0x08a4050 _ZN3per9at_8a40508C_8a40508f_8a4050Ev
// family 0x08a67c0 _ZN3per9at_8a67c08C_8a67c08f_8a67c0Ev
// family 0x08a7400 _ZN3per9at_8a74008f_8a7400EPv
// family 0x08a7a90 _ZN3per9at_8a7a908C_8a7a908f_8a7a90EPNS0_10C_8a7a90_3E
// family 0x08a7bc0 _ZN3per9at_8a7bc08C_8a7bc08f_8a7bc0Ev
// family 0x08a7c60 _ZN3per9at_8a7c608C_8a7c608f_8a7c60EPNS0_10C_8a7c60_2E
// family 0x08a7d10 _ZN3per9at_8a7d108C_8a7d108f_8a7d10Ev
// family 0x08aa980 _ZN3per9at_8aa9808C_8aa9808f_8aa980Ev
// family 0x08aaa20 _ZN3per9at_8aaa208C_8aaa208f_8aaa20EPNS0_10C_8aaa20_2E
// family 0x08aacf0 _ZN3per9at_8aacf08C_8aacf08f_8aacf0Ev
// family 0x08aaf00 _ZN3per9at_8aaf008C_8aaf008f_8aaf00EPNSt3__119__shared_weak_countE
// family 0x08aca00 _ZN3per9at_8aca008C_8aca008f_8aca00EPvS2_
// family 0x08acc70 _ZN3per9at_8acc708f_8acc70EPvPNS0_10C_8acc70_0E
// family 0x08acdb0 _ZN3per9at_8acdb08C_8acdb08f_8acdb0Ev
