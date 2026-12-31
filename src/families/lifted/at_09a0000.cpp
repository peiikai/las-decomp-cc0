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
#include "actor/vec_set.h"

namespace per {
namespace at_9a0590 {
struct C_9a0590_0;
struct C_9a0590_1;
struct C_9a0590_2;
struct C_9a0590_3;
struct C_9a0590_0 {
    void sub_09a0990(void*);
    C_9a0590_1* m0;
    C_9a0590_2* m8;
};
struct C_9a0590_1 {
    char _0[0x5b0];
    void* m5b0;
    void* m5b8;
    void* m5c0;
    void* m5c8;
    void* m5d0;
    void* m5d8;
};
struct C_9a0590_2 {
    void sub_0923d10();
};
struct C_9a0590_3 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void f_9a0590(void* x0, C_9a0590_3* x1) {
    C_9a0590_0 fr0;
    fr0.sub_09a0990(x0);
    C_9a0590_1* x8_1 = fr0.m0;
    C_9a0590_2* x0_2 = fr0.m8;
    void* x10_1 = x1->m8;
    x8_1->m5b0 = x1->m0;
    void* x9_2 = x1->m20;
    void* x11_1 = x1->m28;
    void* x13_1 = x1->m18;
    x8_1->m5c0 = x1->m10;
    x8_1->m5c8 = x13_1;
    x8_1->m5b8 = x10_1;
    x8_1->m5d8 = x11_1;
    x8_1->m5d0 = x9_2;
    x0_2->sub_0923d10();
}
}

namespace at_9a0670 {
struct C_9a0670_10;
struct C_9a0670;
struct C_9a0670_1;
struct C_9a0670_2;
struct C_9a0670_3;
struct C_9a0670_11;
struct C_9a0670_4;
struct C_9a0670_5;
struct C_9a0670_6;
struct C_9a0670_7;
struct C_9a0670_8;
struct C_9a0670_9;
struct C_9a0670_10 {
};
struct C_9a0670 {
    C_9a0670_6 f_9a0670();
    char _0[0x2e0];
    C_9a0670_10 m2e0;
    char _2e1[0xf];
    C_9a0670_4* m2f0;
    C_9a0670_5* m2f8;
};
struct C_9a0670_1 {
    void sub_0923d10() noexcept;
};
struct C_9a0670_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9a0670_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9a0670_11 {
};
struct C_9a0670_4 {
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
    char _44[0x28];
    unsigned m6c;
    C_9a0670_11 m70;
};
struct C_9a0670_5 {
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
    virtual void v43();
    virtual void v44();
    virtual void v45();
    char _8[0x5e5];
    unsigned char m5ed;
};
struct C_9a0670_6 {
    C_9a0670_6() {}
    C_9a0670_6(const C_9a0670_6&);
    void* m0;
    void* m8;
};
struct C_9a0670_7 {
    void sub_07caad0(void*);
    void sub_093c600(void*, void*, void*);
    C_9a0670_4* m0;
    C_9a0670_5* m8;
    C_9a0670_1* m10;
    char _18[0x8];
    C_9a0670_2* m20;
    char _28[0x8];
};
struct C_9a0670_8 {
    void sub_09a0990(void*);
    C_9a0670_5* m0;
    C_9a0670_1* m8;
};
struct C_9a0670_9 {
    C_9a0670_4* m0;
    C_9a0670_5* m8;
    C_9a0670_1* m10;
    char _18[0x8];
    C_9a0670_3* m20;
    char _28[0x8];
};
void sub_0923d10(void*) noexcept;
extern C_9a0670_4 data_16e4fbe;
extern C_9a0670_4 data_1be1c60;
C_9a0670_6 C_9a0670::f_9a0670() {
    C_9a0670_1* x0_10;
    C_9a0670_2* x0_4p;
    C_9a0670_3* x0_5p;
    C_9a0670_4* x0_7;
    C_9a0670_5* x1_2;
    C_9a0670_5* x21_1;
    C_9a0670_5* x21_2;
    C_9a0670_5* x21_3;
    C_9a0670_4* x8_4;
    C_9a0670_4* x8_5;
    C_9a0670_4* x8_6;
    bool x8_8;
    C_9a0670_5* x9_1;
    C_9a0670_1* x9_4;
    C_9a0670_6 result;
    C_9a0670_7 fr40;
    C_9a0670_8 fr30;
    C_9a0670_9 fr0;
    fr30.sub_09a0990(this);
    x1_2 = fr30.m0;
    fr0.m0 = &data_16e4fbe;
    fr0.m8 = (C_9a0670_5*)6;
    {
    auto c10_ = [&]() INLINE {
        fr30.m8->sub_0923d10();
    };
    Guard<decltype(c10_)> c10{c10_, true};
    fr40.sub_093c600(x1_2, &fr0, &m2e0);
    c10.on = false;
    }
    x8_4 = fr40.m0;
    x9_1 = fr40.m8;
    fr40.m0 = nullptr;
    fr40.m8 = nullptr;
    m2f0 = x8_4;
    x21_1 = m2f8;
    m2f8 = x9_1;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    x21_2 = fr40.m8;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
    x8_5 = m2f0;
    x8_5->m6c = 1063675494;
    x8_6 = m2f0;
    x21_3 = fr30.m0;
    x9_4 = fr30.m8;
    if (x9_4) {
        ((Owner*)x9_4)->__add_shared();
    }
    fr0.m0 = &data_1be1c60;
    fr0.m8 = x21_3;
    fr0.m10 = x9_4;
    fr0.m20 = (C_9a0670_3*)&fr0;
    fr40.m0 = &data_1be1c60;
    fr40.m8 = x21_3;
    fr40.m20 = (C_9a0670_2*)&fr40;
    fr40.m10 = x9_4;
    if (x9_4) {
        ((Owner*)x9_4)->__add_shared();
    }
    fr40.sub_07caad0(&x8_6->m70);
    x0_4p = fr40.m20;
    if ((void*)&fr40 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    x0_5p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    sub_0923d10(nullptr);
    x0_7 = m2f0;
    x8_8 = isActive((const void*)x0_7);
    x0_7->m40 = x0_7->m40 & 0xfffffffe;
    if (x8_8 != isActive((const void*)x0_7)) {
        [&]() INLINE noexcept { x0_7->v10(); }();
    }
    if (x21_3->m5ed != 0) {
        {
        auto c11_ = [&]() INLINE {
            fr30.m8->sub_0923d10();
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x21_3->v42();
        x21_3->v45();
        c11.on = false;
        }
    }
    x0_10 = fr30.m8;
    result.m0 = nullptr;
    result.m8 = nullptr;
    x0_10->sub_0923d10();
    return result;
}
}

namespace at_9a08d0 {
struct C_9a08d0;
struct C_9a08d0_1;
struct C_9a08d0_2;
struct C_9a08d0_3;
struct C_9a08d0 {
    bool sub_0956f60();
    bool f_9a08d0();
};
struct C_9a08d0_1 {
    void sub_09a0990(void*);
    C_9a08d0_2* m0;
    C_9a08d0_3* m8;
};
struct C_9a08d0_2 {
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
    virtual void v43();
    virtual bool v44();
};
struct C_9a08d0_3 {
    void sub_0923d10() noexcept;
};
bool C_9a08d0::f_9a08d0() {
    bool x0_3;
    bool x0_6;
    C_9a08d0_1 fr0;
    fr0.sub_09a0990(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_0923d10();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3 = fr0.m0->v44();
    c3.on = false;
    }
    fr0.m8->sub_0923d10();
    if (x0_3) {
        x0_6 = 0;
    } else {
        x0_6 = sub_0956f60();
    }
    return x0_6;
}
}

namespace at_9a0950 {
struct C_9a0950_0;
struct C_9a0950_3;
struct C_9a0950_1;
struct C_9a0950_2;
struct C_9a0950_0 {
    void sub_09a0990(void*);
    C_9a0950_1* m0;
    C_9a0950_2* m8;
};
struct C_9a0950_3 {
};
struct C_9a0950_1 {
    char _0[0x2e0];
    C_9a0950_3 m2e0;
};
struct C_9a0950_2 {
    void sub_0923d10();
};
void* f_9a0950(void* x0) {
    C_9a0950_0 fr0;
    fr0.sub_09a0990(x0);
    void* x19_1 = &fr0.m0->m2e0;
    fr0.m8->sub_0923d10();
    return x19_1;
}
}

namespace at_9a0bf0 {
struct C_9a0bf0;
struct C_9a0bf0_1;
struct C_9a0bf0_2;
struct C_9a0bf0 {
    void f_9a0bf0(void* x1);
    C_9a0bf0_1* m0;
    void* m8;
};
struct C_9a0bf0_1 {
    char _0[0x2b0];
    C_9a0bf0_2* m2b0;
};
struct C_9a0bf0_2 {
    void sub_09a0cb0(void*);
};
void C_9a0bf0::f_9a0bf0(void* x1) {
    C_9a0bf0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    m0->m2b0->sub_09a0cb0(x1);
}
}

namespace at_9a0cb0 {
struct C_9a0cb0;
struct C_9a0cb0_1;
struct C_9a0cb0_2;
struct C_9a0cb0 {
    void f_9a0cb0(C_9a0cb0_2* x1);
    char _0[0x2e0];
    C_9a0cb0_1* m2e0;
    Owner* m2e8;
};
struct C_9a0cb0_1 {
    char _0[0x180];
    V4 m180;
};
struct C_9a0cb0_2 {
    V4 m0;
};
void C_9a0cb0::f_9a0cb0(C_9a0cb0_2* x1) {
    C_9a0cb0_1* x8_1 = m2e0;
    Owner* x19_1 = m2e8;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m180 = vAdd(x8_1->m180, x1->m0);
        x19_1->__release_shared();
    } else {
        x8_1->m180 = vAdd(x8_1->m180, x1->m0);
    }
}
}

namespace at_9a0d40 {
struct C_9a0d40;
struct C_9a0d40_1;
struct C_9a0d40_2;
struct C_9a0d40 {
    void f_9a0d40(C_9a0d40_2* x1);
    C_9a0d40_1* m0;
    Owner* m8;
};
struct C_9a0d40_1 {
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
struct C_9a0d40_2 {
    char _0[0x48];
    C_9a0d40_1* m48;
    Owner* m50;
};
void sub_0923cc0();
extern char data_1cb81a0;
void C_9a0d40::f_9a0d40(C_9a0d40_2* x1) {
    Owner* x0_1;
    Owner* x0_2;
    unsigned x0_4;
    Owner* x19_1;
    C_9a0d40_1* x21_2;
    auto cw_ = [&]() INLINE {
        x19_1->__release_shared();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x1->m50;
    if (!x0_1) {
        goto L9a0db0;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L9a0db4;
    }
n2:;
    x21_2 = x1->m48;
    sub_0923cc0();
    if (!x21_2) {
        goto L9a0db8;
    }
n3:;
    cw.on = true;
    x0_4 = x21_2->v13(&data_1cb81a0);
    cw.on = false;
    if (!(x0_4 >> 0 & 1)) {
        goto L9a0db8;
    }
n4:;
    m0 = x21_2;
    m8 = x19_1;
    x19_1->__add_shared();
    goto L9a0dc4;
L9a0db0:;
    x19_1 = nullptr;
L9a0db4:;
    sub_0923cc0();
L9a0db8:;
    m0 = nullptr;
    m8 = nullptr;
    if (!x19_1) {
        goto L9a0dd8;
    }
L9a0dc4:;
    x19_1->__release_shared();
L9a0dd8:;
}
}

namespace at_9a0e90 {
struct C_9a0e90;
struct C_9a0e90_3;
struct C_9a0e90_1;
struct C_9a0e90_4;
struct C_9a0e90_2;
struct C_9a0e90 {
    void f_9a0e90(C_9a0e90_2* x1);
    char _0[0x20];
    C_9a0e90_1* m20;
};
struct C_9a0e90_3 {
    void sub_09a1310(void*);
};
struct C_9a0e90_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_9a0e90_3 m20;
};
struct C_9a0e90_4 {
};
struct C_9a0e90_2 {
    void* m0;
    char _8[0x8];
    C_9a0e90_4 m10;
};
extern char data_1be1d80;
void C_9a0e90::f_9a0e90(C_9a0e90_2* x1) {
    m20 = nullptr;
    C_9a0e90_1* x0_2 = (C_9a0e90_1*)::operator new(80);
    x0_2->m0 = &data_1be1d80;
    x0_2->m10 = x1->m0;
    x0_2->m20.sub_09a1310(&x1->m10);
    m20 = x0_2;
}
}

namespace at_9a11d0 {
struct C_9a11d0_0;
struct C_9a11d0_1;
struct C_9a11d0_5;
struct C_9a11d0_2;
struct C_9a11d0_3;
struct C_9a11d0_4;
struct C_9a11d0_6;
struct C_9a11d0_7;
struct C_9a11d0_0 {
    void sub_0fb6e00(void*);
    void sub_0fb73c0(void*);
};
struct C_9a11d0_1 {
    void sub_0923d10() noexcept;
};
struct C_9a11d0_5 {
    void sub_0996b40(unsigned);
};
struct C_9a11d0_2 {
    char _0[0x80];
    C_9a11d0_0* m80;
    char _88[0x258];
    C_9a11d0_5 m2e0;
    char _2e1[0xc];
    unsigned char m2ed;
};
struct C_9a11d0_3 {
    void sub_09a0990(void*);
    C_9a11d0_2* m0;
    C_9a11d0_1* m8;
};
struct C_9a11d0_4 {
    void sub_09a0990(void*);
    C_9a11d0_6* m0;
    C_9a11d0_7* m8;
};
struct C_9a11d0_6 {
    char _0[0x2ed];
    unsigned char m2ed;
};
struct C_9a11d0_7 {
    void sub_0923d10() noexcept;
};
void f_9a11d0(void* x0, void* x1, void* x2) {
    C_9a11d0_0* x0_2;
    C_9a11d0_0* x0_3;
    unsigned x19_2;
    C_9a11d0_1* x22_1;
    C_9a11d0_2* x22_2;
    C_9a11d0_2* x8_1;
    C_9a11d0_3 fr10;
    C_9a11d0_4 fr0;
    fr10.sub_09a0990(x0);
    x8_1 = fr10.m0;
    x22_1 = fr10.m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x22_1))) {
        x22_2 = fr10.m0;
        x0_2 = x22_2->m80;
        if (x0_2) {
            auto cw_ = [&]() INLINE {
                fr10.m8->sub_0923d10();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->sub_0fb6e00(x1);
            cw.on = false;
            x0_3 = x22_2->m80;
            if (x0_3) {
                cw.on = true;
                x0_3->sub_0fb73c0(x2);
                cw.on = false;
            }
        }
        if (x22_2->m2ed != 5) {
            {
            auto c10_ = [&]() INLINE {
                fr10.m8->sub_0923d10();
            };
            Guard<decltype(c10_)> c10{c10_, true};
            fr0.sub_09a0990(x0);
            c10.on = false;
            }
            x19_2 = fr0.m0->m2ed;
            fr0.m8->sub_0923d10();
            if (x19_2 != 10) {
                x22_2->m2e0.sub_0996b40(10);
            }
        }
    }
    fr10.m8->sub_0923d10();
}
}

namespace at_9a1410 {
struct C_9a1410_3;
struct C_9a1410;
struct C_9a1410_4;
struct C_9a1410_1;
struct C_9a1410_2;
struct C_9a1410_3 {
};
struct C_9a1410 {
    void* f_9a1410();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_9a1410_3 m20;
    char _21[0x1f];
    C_9a1410_2* m40;
};
struct C_9a1410_4 {
};
struct C_9a1410_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_9a1410_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_9a1410_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
extern char data_1be1d80;
void* C_9a1410::f_9a1410() {
    C_9a1410_1* x0_2;
    C_9a1410_2* x0_3;
    void* x0_5;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_9a1410_1*)::operator new(80);
    x0_2->m0 = &data_1be1d80;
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

namespace at_9a14b0 {
struct C_9a14b0_3;
struct C_9a14b0;
struct C_9a14b0_1;
struct C_9a14b0_4;
struct C_9a14b0_2;
struct C_9a14b0_3 {
};
struct C_9a14b0 {
    void f_9a14b0(C_9a14b0_2* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_9a14b0_3 m20;
    char _21[0x1f];
    C_9a14b0_1* m40;
};
struct C_9a14b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_9a14b0_4 {
};
struct C_9a14b0_2 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_9a14b0_4 m20;
    char _21[0x1f];
    void* m40;
};
extern char data_1be1d80;
void C_9a14b0::f_9a14b0(C_9a14b0_2* x1) {
    x1->m0 = &data_1be1d80;
    x1->m10 = m10;
    C_9a14b0_1* x8_4 = m40;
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

namespace at_9a15b0 {
struct C_9a15b0_0;
struct C_9a15b0_1;
struct C_9a15b0_0 {
    void sub_09a15d0(void*, void*, float);
    C_9a15b0_0() {}
    C_9a15b0_0(const C_9a15b0_0&);
};
struct C_9a15b0_1 {
    float m0;
};
C_9a15b0_0 f_9a15b0(void* x0, void* x1, C_9a15b0_1* x2) {
    C_9a15b0_0 result;
    result.sub_09a15d0(((char*)x0 + 16), x1, x2->m0);
    return result;
}
}

namespace at_9a17f0 {
struct C_9a17f0;
struct C_9a17f0_1;
struct C_9a17f0_2;
struct C_9a17f0_3;
struct C_9a17f0_4;
struct C_9a17f0_5;
struct C_9a17f0 {
    unsigned f_9a17f0(C_9a17f0_4* x1, C_9a17f0_5* x2);
    void* m0;
};
struct C_9a17f0_1 {
    void* m0;
};
struct C_9a17f0_2 {
    unsigned char m0;
};
struct C_9a17f0_3 {
    unsigned char m0;
};
struct C_9a17f0_4 {
    void sub_09a1880(void*);
};
struct C_9a17f0_5 {
    C_9a17f0_2* m0;
    void* m8;
};
extern C_9a17f0_3 data_16de27c;
extern char data_16de285;
unsigned C_9a17f0::f_9a17f0(C_9a17f0_4* x1, C_9a17f0_5* x2) {
    C_9a17f0_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 9) {
        return 0;
    }
    void* x10_2 = m0;
    C_9a17f0_3* x11_2 = &data_16de27c;
    C_9a17f0_1 fr8;
    do {
        if (x11_2 < (__typeof__(x11_2))&data_16de285) {
            unsigned x13_1 = x9_1->m0;
            x9_1 = x9_1 + 1;
            unsigned x14_1 = x11_2->m0;
            x11_2 = x11_2 + 1;
            if (x13_1 != x14_1) {
                break;
            }
            continue;
        }
        fr8.m0 = x10_2;
        x1->sub_09a1880(&fr8);
        return 1;
    } while (1);
    return 0;
}
}

namespace at_9a1880 {
struct C_9a1880_0;
struct C_9a1880_1;
struct C_9a1880_2;
struct C_9a1880_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    char _10[0x10];
    C_9a1880_1* m20;
    char _28[0x8];
};
struct C_9a1880_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_9a1880_2 {
    void* m0;
};
extern char data_1be1dc8;
void* f_9a1880(void* x0, C_9a1880_2* x1) {
    C_9a1880_0 fr0;
    void* x8_1 = x1->m0;
    fr0.m0 = &data_1be1dc8;
    fr0.m20 = (C_9a1880_1*)&fr0;
    fr0.m8 = x8_1;
    fr0.sub_011b350(x0);
    C_9a1880_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0;
}
}

namespace at_9a19a0 {
struct C_9a19a0_0;
struct C_9a19a0_1;
struct C_9a19a0_2;
struct C_9a19a0_0 {
    void sub_09a0990(void*);
    C_9a19a0_1* m0;
    C_9a19a0_2* m8;
};
struct C_9a19a0_1 {
    char _0[0x2ed];
    unsigned char m2ed;
};
struct C_9a19a0_2 {
    void sub_0923d10();
};
unsigned f_9a19a0(void* x0) {
    C_9a19a0_0 fr0;
    fr0.sub_09a0990(x0);
    unsigned x19_1 = fr0.m0->m2ed == 5;
    fr0.m8->sub_0923d10();
    return x19_1;
}
}

namespace at_9a1a70 {
struct C_9a1a70;
struct C_9a1a70_1;
struct C_9a1a70_2;
struct C_9a1a70_3;
struct C_9a1a70_4;
struct C_9a1a70_5;
struct C_9a1a70_6;
struct C_9a1a70 {
    unsigned f_9a1a70(C_9a1a70_5* x1, C_9a1a70_6* x2);
    void* m0;
};
struct C_9a1a70_1 {
    unsigned char m0;
};
struct C_9a1a70_2 {
    unsigned char m0;
};
struct C_9a1a70_3 {
    unsigned char m0;
};
struct C_9a1a70_4 {
    void* m0;
};
struct C_9a1a70_5 {
    void sub_09a1b90(void*);
    void sub_09a1c10(void*);
    void sub_09a1c90(void*);
};
struct C_9a1a70_6 {
    C_9a1a70_1* m0;
    void* m8;
};
extern C_9a1a70_2 data_16d0db3;
extern char data_16d0dbc;
extern C_9a1a70_3 data_16d2944;
extern char data_16d2951;
unsigned C_9a1a70::f_9a1a70(C_9a1a70_5* x1, C_9a1a70_6* x2) {
    unsigned x0_3;
    C_9a1a70_1* x10_1;
    void* x11_1;
    C_9a1a70_2* x11_6;
    C_9a1a70_3* x11_8;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    unsigned x14_2;
    void* x9_1;
    C_9a1a70_4 fr8;
    x10_1 = x2->m0;
    if (x10_1) {
        x11_1 = x2->m8;
        x9_1 = m0;
        if ((unsigned long)x11_1 == 4) {
            if (x10_1->m0 != 74 || x10_1[1].m0 != 111 || x10_1[2].m0 != 105 || x10_1[3].m0 != 110) {
L9a1b64:;
                x0_3 = 0;
            } else {
                fr8.m0 = x9_1;
                x1->sub_09a1c90(&fr8);
L9a1ad8:;
                x0_3 = 1;
            }
        } else {
            if ((unsigned long)x11_1 == 9) {
                x11_6 = &data_16d0db3;
                do {
                    if (x11_6 < (__typeof__(x11_6))&data_16d0dbc) {
                        x13_1 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x0_3 = 0;
                        x14_1 = x11_6->m0;
                        x11_6 = x11_6 + 1;
                        if (x13_1 == x14_1) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x0_3;
                } while (1);
                fr8.m0 = x9_1;
                x1->sub_09a1b90(&fr8);
                goto L9a1ad8;
            }
            if ((unsigned long)x11_1 == 13) {
                x11_8 = &data_16d2944;
                do {
                    if (x11_8 < (__typeof__(x11_8))&data_16d2951) {
                        x13_2 = x10_1->m0;
                        x10_1 = x10_1 + 1;
                        x0_3 = 0;
                        x14_2 = x11_8->m0;
                        x11_8 = x11_8 + 1;
                        if (x13_2 == x14_2) {
                            continue;
                        }
                    } else {
                        break;
                    }
                    return x0_3;
                } while (1);
                fr8.m0 = x9_1;
                x1->sub_09a1c10(&fr8);
                goto L9a1ad8;
            }
            goto L9a1b64;
        }
    } else {
        goto L9a1b64;
    }
    return x0_3;
}
}

namespace at_9a20c0 {
struct C_9a20c0_0;
struct C_9a20c0_1;
struct C_9a20c0_2;
struct C_9a20c0_0 {
    void sub_09a0990(void*);
    C_9a20c0_1* m0;
    C_9a20c0_2* m8;
};
struct C_9a20c0_1 {
    void sub_09a2110();
};
struct C_9a20c0_2 {
    void sub_0923d10() noexcept;
};
void f_9a20c0(void* x0) {
    C_9a20c0_0 fr0;
    fr0.sub_09a0990(x0);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_0923d10();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.m0->sub_09a2110();
    c3.on = false;
    }
    fr0.m8->sub_0923d10();
}
}

namespace at_9a2a30 {
struct C_9a2a30;
struct C_9a2a30_1;
struct C_9a2a30_2;
struct C_9a2a30 {
    unsigned long f_9a2a30(C_9a2a30_1* x1);
    C_9a2a30_2* m0;
};
struct C_9a2a30_1 {
    void* m0;
    Owner* m8;
};
struct C_9a2a30_2 {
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
    virtual void v43();
    virtual unsigned v44(void*);
};
unsigned long C_9a2a30::f_9a2a30(C_9a2a30_1* x1) {
    unsigned x0_2;
    Owner* x19_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    cw.on = true;
    x0_2 = m0->v44(x1);
    cw.on = false;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)(x0_2 & 1);
}
}

namespace at_9a2b80 {
struct C_9a2b80;
struct C_9a2b80_3;
struct C_9a2b80_1;
struct C_9a2b80_2;
struct C_9a2b80 {
    void f_9a2b80(C_9a2b80_2* x1);
    C_9a2b80_1* m0;
};
struct C_9a2b80_3 {
    void sub_0996b40(unsigned);
};
struct C_9a2b80_1 {
    char _0[0x2e0];
    C_9a2b80_3 m2e0;
};
struct C_9a2b80_2 {
    void* m0;
    Owner* m8;
};
void C_9a2b80::f_9a2b80(C_9a2b80_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_9a2b80_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m2e0.sub_0996b40(3);
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x8_1->m2e0.sub_0996b40(3);
}
}

namespace at_9a2ce0 {
struct C_9a2ce0;
struct C_9a2ce0_3;
struct C_9a2ce0_1;
struct C_9a2ce0_2;
struct C_9a2ce0 {
    void f_9a2ce0(C_9a2ce0_2* x1);
    C_9a2ce0_1* m0;
};
struct C_9a2ce0_3 {
    void sub_0996b40(unsigned);
};
struct C_9a2ce0_1 {
    char _0[0x2e0];
    C_9a2ce0_3 m2e0;
};
struct C_9a2ce0_2 {
    void* m0;
    Owner* m8;
};
void C_9a2ce0::f_9a2ce0(C_9a2ce0_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_9a2ce0_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m2e0.sub_0996b40(6);
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x8_1->m2e0.sub_0996b40(6);
}
}

namespace at_9a2e40 {
struct C_9a2e40;
struct C_9a2e40_3;
struct C_9a2e40_1;
struct C_9a2e40_2;
struct C_9a2e40 {
    void f_9a2e40(C_9a2e40_2* x1);
    C_9a2e40_1* m0;
};
struct C_9a2e40_3 {
    void sub_0996b40(unsigned);
};
struct C_9a2e40_1 {
    char _0[0x2e0];
    C_9a2e40_3 m2e0;
};
struct C_9a2e40_2 {
    void* m0;
    Owner* m8;
};
void C_9a2e40::f_9a2e40(C_9a2e40_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_9a2e40_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m2e0.sub_0996b40(0);
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x8_1->m2e0.sub_0996b40(0);
}
}

namespace at_9a2fa0 {
struct C_9a2fa0;
struct C_9a2fa0_3;
struct C_9a2fa0_1;
struct C_9a2fa0_2;
struct C_9a2fa0 {
    void f_9a2fa0(C_9a2fa0_2* x1);
    C_9a2fa0_1* m0;
};
struct C_9a2fa0_3 {
    void sub_0996b40(unsigned);
};
struct C_9a2fa0_1 {
    char _0[0x2e0];
    C_9a2fa0_3 m2e0;
};
struct C_9a2fa0_2 {
    void* m0;
    Owner* m8;
};
void C_9a2fa0::f_9a2fa0(C_9a2fa0_2* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    C_9a2fa0_1* x8_1 = m0;
    if (x19_1) {
        x19_1->__add_shared();
        x8_1->m2e0.sub_0996b40(5);
        x19_1->__release_shared();
        x19_1->__release_shared();
        return;
    }
    x8_1->m2e0.sub_0996b40(5);
}
}

namespace at_9ac830 {
struct C_9ac830 {
    void sub_001de40();
    void f_9ac830();
    char _0[0xff0];
    void* mff0;
    Owner* mff8;
    void* m1000;
    Owner* m1008;
    void* m1010;
    Owner* m1018;
    void* m1020;
    Owner* m1028;
    void* m1030;
    Owner* m1038;
    void* m1040;
    Owner* m1048;
    void* m1050;
    Owner* m1058;
    void* m1060;
    Owner* m1068;
    void* m1070;
    Owner* m1078;
    void* m1080;
    Owner* m1088;
    void* m1090;
    Owner* m1098;
    void* m10a0;
    Owner* m10a8;
    void* m10b0;
    Owner* m10b8;
    void* m10c0;
    Owner* m10c8;
    void* m10d0;
    Owner* m10d8;
    void* m10e0;
    Owner* m10e8;
    void* m10f0;
    Owner* m10f8;
    char _1100[0x30];
    void* m1130;
    Owner* m1138;
};
void C_9ac830::f_9ac830() {
    Owner* x20_1 = mff8;
    mff0 = nullptr;
    mff8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m1008;
    m1000 = nullptr;
    m1008 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m1018;
    m1010 = nullptr;
    m1018 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m1028;
    m1020 = nullptr;
    m1028 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m1038;
    m1030 = nullptr;
    m1038 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m1048;
    m1040 = nullptr;
    m1048 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m1058;
    m1050 = nullptr;
    m1058 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m1068;
    m1060 = nullptr;
    m1068 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m1078;
    m1070 = nullptr;
    m1078 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m1088;
    m1080 = nullptr;
    m1088 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    Owner* x20_11 = m1098;
    m1090 = nullptr;
    m1098 = nullptr;
    if (x20_11) {
        x20_11->__release_shared();
    }
    Owner* x20_12 = m10a8;
    m10a0 = nullptr;
    m10a8 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    Owner* x20_13 = m10b8;
    m10b0 = nullptr;
    m10b8 = nullptr;
    if (x20_13) {
        x20_13->__release_shared();
    }
    Owner* x20_14 = m10c8;
    m10c0 = nullptr;
    m10c8 = nullptr;
    if (x20_14) {
        x20_14->__release_shared();
    }
    Owner* x20_15 = m10d8;
    m10d0 = nullptr;
    m10d8 = nullptr;
    if (x20_15) {
        x20_15->__release_shared();
    }
    Owner* x20_16 = m10e8;
    m10e0 = nullptr;
    m10e8 = nullptr;
    if (x20_16) {
        x20_16->__release_shared();
    }
    Owner* x20_17 = m10f8;
    m10f0 = nullptr;
    m10f8 = nullptr;
    if (x20_17) {
        x20_17->__release_shared();
    }
    Owner* x0_1 = m1138;
    m1130 = nullptr;
    m1138 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_001de40();
}
}

namespace at_9ad0e0 {
struct C_9ad0e0_0 {
    char _0[0x1554];
    unsigned char m1554;
};
bool sub_09a5050(unsigned, void*, void*, unsigned);
unsigned f_9ad0e0(C_9ad0e0_0* x0, void* x1, void* x2, bool p3) {
    unsigned x0_2;
    if (sub_09a5050((unsigned)(unsigned long)x0, x1, x2, p3)) {
        x0_2 = 1;
        x0->m1554 = x0_2;
    } else {
        x0_2 = 0;
    }
    return x0_2;
}
}

namespace at_9adc00 {
struct C_9adc00;
struct C_9adc00_1;
struct C_9adc00_2;
struct C_9adc00 {
    void f_9adc00() noexcept;
    char _0[0x10b0];
    C_9adc00_2* m10b0;
    char _10b8[0x8];
    C_9adc00_1* m10c0;
};
struct C_9adc00_1 {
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
struct C_9adc00_2 {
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
void C_9adc00::f_9adc00() noexcept {
    C_9adc00_1* x0_1 = m10c0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_9adc00_2* x0_2 = m10b0;
    bool x8_5 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 | 1;
    if (x8_5 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_9adcb0 {
struct C_9adcb0_1;
struct C_9adcb0;
struct C_9adcb0_1 {
    void sub_09ad820(unsigned);
};
struct C_9adcb0 {
    unsigned sub_09b1910();
    unsigned sub_09b1d00(float);
    void f_9adcb0();
    char _0[0x1140];
    C_9adcb0_1 m1140;
    char _1141[0x414];
    unsigned char m1555;
};
void C_9adcb0::f_9adcb0() {
    if (m1555 != 0 || sub_09b1910() >> 0 & 1) {
        m1140.sub_09ad820(5);
        return;
    }
    if (!(sub_09b1d00(0.0f) >> 0 & 1)) {
        return;
    }
    m1140.sub_09ad820(1);
}
}

namespace at_9add20 {
struct C_9add20;
struct C_9add20_1;
struct C_9add20_2;
struct C_9add20 {
    void f_9add20() noexcept;
    char _0[0x10b0];
    C_9add20_2* m10b0;
    char _10b8[0x8];
    C_9add20_1* m10c0;
};
struct C_9add20_1 {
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
struct C_9add20_2 {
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
void C_9add20::f_9add20() noexcept {
    C_9add20_1* x0_1 = m10c0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    C_9add20_2* x0_2 = m10b0;
    bool x8_3 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_3 != isActive((const void*)x0_2)) {
        x0_2->v10();
    }
}
}

namespace at_9addb0 {
struct C_9addb0;
struct C_9addb0_1;
struct C_9addb0 {
    void sub_09b1be0(unsigned) noexcept;
    void f_9addb0() noexcept;
    char _0[0x10b0];
    C_9addb0_1* m10b0;
};
struct C_9addb0_1 {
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
void C_9addb0::f_9addb0() noexcept {
    C_9addb0_1* x0_1 = m10b0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
    sub_09b1be0(4);
}
}

namespace at_9ae3e0 {
struct C_9ae3e0;
struct C_9ae3e0_1;
struct C_9ae3e0 {
    void f_9ae3e0() noexcept;
    char _0[0x10b0];
    C_9ae3e0_1* m10b0;
};
struct C_9ae3e0_1 {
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
void C_9ae3e0::f_9ae3e0() noexcept {
    C_9ae3e0_1* x0_1 = m10b0;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_9af080 {
struct C_9af080;
struct C_9af080_1;
struct C_9af080_5;
struct C_9af080_2;
struct C_9af080_3;
struct C_9af080_4;
struct C_9af080 {
    void f_9af080();
    char _0[0x1020];
    C_9af080_4* m1020;
    char _1028[0x18];
    C_9af080_1* m1040;
    char _1048[0x98];
    C_9af080_2* m10e0;
};
struct C_9af080_1 {
    char _0[0xca];
    unsigned short mca;
};
struct C_9af080_5 {
    C_9af080_3* sub_0121590(void*, unsigned);
};
struct C_9af080_2 {
    void sub_0120a30(unsigned);
    char _0[0xf8];
    C_9af080_5 mf8;
};
struct C_9af080_3 {
    char _0[0x20];
    unsigned m20;
};
struct C_9af080_4 {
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
extern char data_16cea0b;
LOCAL void C_9af080::f_9af080() {
    unsigned x1_4;
    C_9af080_1* x8_1 = m1040;
    x8_1->mca = x8_1->mca & 0xffffffbf;
    m1020->v21(0);
    C_9af080_2* x19_2 = m10e0;
    C_9af080_3* x0_3 = x19_2->mf8.sub_0121590(&data_16cea0b, 6);
    if (x0_3) {
        x1_4 = x0_3->m20;
    } else {
        x1_4 = 0xffffffff;
    }
    x19_2->sub_0120a30(x1_4);
}
}

namespace at_9af0f0 {
struct C_9af0f0;
struct C_9af0f0_3;
struct C_9af0f0_1;
struct C_9af0f0_2;
struct C_9af0f0 {
    void f_9af0f0();
    char _0[0x10e0];
    C_9af0f0_1* m10e0;
};
struct C_9af0f0_3 {
    C_9af0f0_2* sub_0121590(void*, unsigned);
};
struct C_9af0f0_1 {
    void sub_0120a30(unsigned);
    char _0[0xf8];
    C_9af0f0_3 mf8;
};
struct C_9af0f0_2 {
    char _0[0x20];
    unsigned m20;
};
extern char data_16cea0b;
LOCAL void C_9af0f0::f_9af0f0() {
    unsigned x1_3;
    C_9af0f0_1* x19_1 = m10e0;
    C_9af0f0_2* x0_2 = x19_1->mf8.sub_0121590(&data_16cea0b, 6);
    if (x0_2) {
        x1_3 = x0_2->m20;
    } else {
        x1_3 = 0xffffffff;
    }
    x19_1->sub_0120a30(x1_3);
}
}

namespace at_9af570 {
struct C_9af570_3;
struct C_9af570;
struct C_9af570_1;
struct C_9af570_2;
struct C_9af570_3 {
    void sub_09ad820(unsigned);
};
struct C_9af570 {
    bool sub_09b1910();
    void f_9af570();
    char _0[0x1010];
    C_9af570_1* m1010;
    char _1018[0xf8];
    V4 m1110;
    char _1120[0x20];
    C_9af570_3 m1140;
    char _1141[0x414];
    unsigned char m1555;
};
struct C_9af570_1 {
    char _0[0x180];
    V4 m180;
    char _190[0x24];
    float m1b4;
    char _1b8[0xd0];
    unsigned char m288;
};
struct C_9af570_2 {
    float m0;
};
extern C_9af570_2 data_1cc6e88;
void C_9af570::f_9af570() {
    C_9af570_1* x8_1 = m1010;
    V4 q0_1 = vOne(data_1cc6e88.m0);
    V4 q0_2 = vMul(m1110, vFour(q0_1, 0));
    x8_1->m180 = vAdd(x8_1->m180, q0_2);
    C_9af570_1* x8_2 = m1010;
    if (x8_2->m288 != 0) {
        m1140.sub_09ad820(0);
        return;
    }
    if (!(x8_2->m1b4 < 0.0f) || m1555 == 0 && !sub_09b1910()) {
        return;
    }
    m1140.sub_09ad820(5);
}
}

namespace at_9af610 {
struct C_9af610;
struct C_9af610_1;
struct C_9af610_2;
struct C_9af610_3;
struct C_9af610 {
    void f_9af610();
    char _0[0x1010];
    C_9af610_2* m1010;
};
struct C_9af610_1 {
    V4 m0;
};
struct C_9af610_2 {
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
    virtual void v29(void*);
};
struct C_9af610_3 {
    V4 m0;
};
extern C_9af610_3 data_16ae160;
void C_9af610::f_9af610() {
    C_9af610_1 fr0;
    C_9af610_2* x0_1 = m1010;
    fr0.m0 = data_16ae160.m0;
    x0_1->v29(&fr0);
}
}

namespace at_9af6e0 {
struct C_9af6e0;
struct C_9af6e0_1;
struct C_9af6e0_2;
struct C_9af6e0 {
    void f_9af6e0(void* x1, C_9af6e0_1* x2);
    char _0[0x8];
    C_9af6e0_2* m8;
};
struct C_9af6e0_1 {
    unsigned m0;
};
struct C_9af6e0_2 {
    char _0[0x1555];
    unsigned char m1555;
};
void C_9af6e0::f_9af6e0(void* x1, C_9af6e0_1* x2) {
    if ((x2->m0 & 960) == 448) {
        m8->m1555 = 1;
    }
}
}

namespace at_9afe00 {
struct C_9afe00;
struct C_9afe00_1;
struct C_9afe00 {
    void f_9afe00(void* x1);
    C_9afe00_1* m0;
    Owner* m8;
};
struct C_9afe00_1 {
    void sub_09aff00(void*);
};
void C_9afe00::f_9afe00(void* x1) {
    Owner* x0_2;
    C_9afe00_1* x21_2;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_2 = nullptr;
    } else {
        x21_2 = m0;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x0_2))) {
        x21_2->sub_09aff00(x1);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_9aff00 {
struct C_9aff00;
struct C_9aff00_1;
struct C_9aff00_2;
struct C_9aff00_3;
struct C_9aff00 {
    void f_9aff00(void* x1) noexcept;
    char _0[0x80];
    C_9aff00_3* m80;
    char _88[0xf88];
    C_9aff00_2* m1010;
};
struct C_9aff00_1 {
    V4 sub_002ef50(void*) noexcept;
};
struct C_9aff00_2 {
    char _0[0x180];
    V4 m180;
};
struct C_9aff00_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_9aff00_1 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern C_9aff00_1 data_1cc6e10;
void C_9aff00::f_9aff00(void* x1) noexcept {
    C_9aff00_1* x0_1;
    C_9aff00_2* x21_1 = m1010;
    C_9aff00_3* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_1 = &x20_1->mb0;
    } else {
        x0_1 = &data_1cc6e10;
    }
    V4 q0_1 = x0_1->sub_002ef50(x1);
    x21_1->m180 = vAdd(q0_1, x21_1->m180);
}
}

}
// family 0x09a0590 _ZN3per9at_9a05908f_9a0590EPvPNS0_10C_9a0590_3E
// family 0x09a0670 _ZN3per9at_9a06708C_9a06708f_9a0670Ev
// family 0x09a08d0 _ZN3per9at_9a08d08C_9a08d08f_9a08d0Ev
// family 0x09a0950 _ZN3per9at_9a09508f_9a0950EPv
// family 0x09a0bf0 _ZN3per9at_9a0bf08C_9a0bf08f_9a0bf0EPv
// family 0x09a0cb0 _ZN3per9at_9a0cb08C_9a0cb08f_9a0cb0EPNS0_10C_9a0cb0_2E
// family 0x09a0d40 _ZN3per9at_9a0d408C_9a0d408f_9a0d40EPNS0_10C_9a0d40_2E
// family 0x09a0e90 _ZN3per9at_9a0e908C_9a0e908f_9a0e90EPNS0_10C_9a0e90_2E
// family 0x09a11d0 _ZN3per9at_9a11d08f_9a11d0EPvS1_S1_
// family 0x09a1410 _ZN3per9at_9a14108C_9a14108f_9a1410Ev
// family 0x09a14b0 _ZN3per9at_9a14b08C_9a14b08f_9a14b0EPNS0_10C_9a14b0_2E
// family 0x09a15b0 _ZN3per9at_9a15b08f_9a15b0EPvS1_PNS0_10C_9a15b0_1E
// family 0x09a17f0 _ZN3per9at_9a17f08C_9a17f08f_9a17f0EPNS0_10C_9a17f0_4EPNS0_10C_9a17f0_5E
// family 0x09a1880 _ZN3per9at_9a18808f_9a1880EPvPNS0_10C_9a1880_2E
// family 0x09a19a0 _ZN3per9at_9a19a08f_9a19a0EPv
// family 0x09a1a70 _ZN3per9at_9a1a708C_9a1a708f_9a1a70EPNS0_10C_9a1a70_5EPNS0_10C_9a1a70_6E
// family 0x09a20c0 _ZN3per9at_9a20c08f_9a20c0EPv
// family 0x09a2a30 _ZN3per9at_9a2a308C_9a2a308f_9a2a30EPNS0_10C_9a2a30_1E
// family 0x09a2b80 _ZN3per9at_9a2b808C_9a2b808f_9a2b80EPNS0_10C_9a2b80_2E
// family 0x09a2ce0 _ZN3per9at_9a2ce08C_9a2ce08f_9a2ce0EPNS0_10C_9a2ce0_2E
// family 0x09a2e40 _ZN3per9at_9a2e408C_9a2e408f_9a2e40EPNS0_10C_9a2e40_2E
// family 0x09a2fa0 _ZN3per9at_9a2fa08C_9a2fa08f_9a2fa0EPNS0_10C_9a2fa0_2E
// family 0x09ac830 _ZN3per9at_9ac8308C_9ac8308f_9ac830Ev
// family 0x09ad0e0 _ZN3per9at_9ad0e08f_9ad0e0EPNS0_10C_9ad0e0_0EPvS3_b
// family 0x09adc00 _ZN3per9at_9adc008C_9adc008f_9adc00Ev
// family 0x09adcb0 _ZN3per9at_9adcb08C_9adcb08f_9adcb0Ev
// family 0x09add20 _ZN3per9at_9add208C_9add208f_9add20Ev
// family 0x09addb0 _ZN3per9at_9addb08C_9addb08f_9addb0Ev
// family 0x09ae3e0 _ZN3per9at_9ae3e08C_9ae3e08f_9ae3e0Ev
// family 0x09af080 _ZN3per9at_9af0808C_9af0808f_9af080Ev
// family 0x09af0f0 _ZN3per9at_9af0f08C_9af0f08f_9af0f0Ev
// family 0x09af570 _ZN3per9at_9af5708C_9af5708f_9af570Ev
// family 0x09af610 _ZN3per9at_9af6108C_9af6108f_9af610Ev
// family 0x09af6e0 _ZN3per9at_9af6e08C_9af6e08f_9af6e0EPvPNS0_10C_9af6e0_1E
// family 0x09afe00 _ZN3per9at_9afe008C_9afe008f_9afe00EPv
// family 0x09aff00 _ZN3per9at_9aff008C_9aff008f_9aff00EPv
