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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitZ; };
}}

namespace per {
namespace at_c40c50 {
struct C_c40c50;
struct C_c40c50_1;
struct C_c40c50_2;
struct C_c40c50_3;
struct C_c40c50 {
    void f_c40c50() noexcept;
    char _0[0x250];
    C_c40c50_1* m250;
};
struct C_c40c50_1 {
    void sub_00231b0(void*, unsigned) noexcept;
};
struct C_c40c50_2 {
    char _0[0x18];
    unsigned char m18;
};
struct C_c40c50_3 {
    C_c40c50_2* m0;
};
void sub_0dee060(void*) noexcept;
void sub_0dee290(unsigned);
extern C_c40c50_3 data_1cbb110;
void C_c40c50::f_c40c50() noexcept {
    C_c40c50_1* x0_1;
    C_c40c50_2* x0_3;
    C_c40c50_2* x20_1;
    C_c40c50_2* x21_1;
    x20_1 = data_1cbb110.m0;
    auto cw_ = [&]() INLINE {
        ::operator delete(x20_1);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x20_1) {
        x0_3 = (C_c40c50_2*)::operator new(464);
        x20_1 = x0_3;
        cw.on = true;
        sub_0dee290((unsigned)(unsigned long)x0_3);
        cw.on = false;
        x21_1 = data_1cbb110.m0;
        data_1cbb110.m0 = x20_1;
        if (x21_1) {
            sub_0dee060(x21_1);
            ::operator delete(x21_1);
            x20_1 = data_1cbb110.m0;
        }
    }
    x0_1 = m250;
    if (x20_1->m18 != 1) {
        x0_1->sub_00231b0(nullptr, 1);
        return;
    }
    x0_1->sub_00231b0(nullptr, 0);
}
}

namespace at_c41050 {
struct C_c41050_2;
struct C_c41050;
struct C_c41050_1;
struct C_c41050_2 {
    void sub_0c407e0(unsigned);
};
struct C_c41050 {
    void f_c41050();
    char _0[0x250];
    C_c41050_1* m250;
    char _258[0x58];
    C_c41050_2 m2b0;
};
struct C_c41050_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_c41050::f_c41050() {
    C_c41050_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || !(x0_1->sub_0023490(nullptr) >> 0 & 1)) {
        return;
    }
    m2b0.sub_0c407e0(1);
}
}

namespace at_c41530 {
struct C_c41530_2;
struct C_c41530;
struct C_c41530_1;
struct C_c41530_2 {
    void sub_0c407e0(unsigned);
};
struct C_c41530 {
    void f_c41530();
    char _0[0x250];
    C_c41530_1* m250;
    char _258[0x58];
    C_c41530_2 m2b0;
};
struct C_c41530_1 {
    unsigned sub_0023490(void*);
    char _0[0x78];
    unsigned char m78;
};
void C_c41530::f_c41530() {
    C_c41530_1* x0_1 = m250;
    if (!x0_1 || x0_1->m78 == 4 || x0_1->sub_0023490(nullptr) >> 0 & 1) {
        return;
    }
    m2b0.sub_0c407e0(0);
}
}

namespace at_c41bc0 {
struct C_c41bc0;
struct C_c41bc0_1;
struct C_c41bc0_2;
struct C_c41bc0 {
    void sub_0943e90(void*, void*, void*);
    void f_c41bc0(void* x1);
    void* m0;
};
struct C_c41bc0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c41bc0_2 {
    void* m0;
    void* m8;
};
extern char data_16d90ae;
extern char data_1c0be78;
void C_c41bc0::f_c41bc0(void* x1) {
    C_c41bc0_1 fr10;
    C_c41bc0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16d90ae;
    fr10.m8 = 12;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0be78;
}
}

namespace at_c420c0 {
struct C_c420c0_0;
struct C_c420c0_1;
struct C_c420c0_2;
struct C_c420c0_3;
struct C_c420c0_4;
struct C_c420c0_5;
struct C_c420c0_0 {
    char _0[0x3d0];
    unsigned m3d0;
};
struct C_c420c0_1 {
    C_c420c0_1() {}
    C_c420c0_1(const C_c420c0_1&);
    C_c420c0_0* m0;
    Owner* m8;
};
struct C_c420c0_2 {
    void sub_0c42640(void*);
    void sub_0c43b20(void*, void*, void*);
    C_c420c0_0* m0;
    Owner* m8;
};
struct C_c420c0_3 {
    void sub_0c42640(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_c420c0_4 {
    void* m0;
    Owner* m8;
};
struct C_c420c0_5 {
    void sub_0c42640(void*);
    void* m0;
    Owner* m8;
};
C_c420c0_1 f_c420c0(void* x0) {
    Owner* x19_2;
    Owner* x19_3;
    Owner* x19_4;
    Owner* x21_1;
    C_c420c0_0* x8_1;
    C_c420c0_0* x8_4;
    Owner* x9_4;
    C_c420c0_1 result;
    C_c420c0_2 fr30;
    C_c420c0_3 fr20;
    C_c420c0_4 fr10;
    C_c420c0_5 fr0;
    fr30.sub_0c42640(x0);
    x8_1 = fr30.m0;
    x21_1 = fr30.m8;
    x8_1->m3d0 = (unsigned)(x8_1->m3d0 & 0xffffffffffffffc0ul | 9);
    if (x21_1) {
        x21_1->__release_shared();
    }
    fr20.sub_0c42640(x0);
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_3e = fr10.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
        Owner* x20_4e = fr20.m8;
        if (x20_4e) {
            x20_4e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    fr0.sub_0c42640(x0);
    {
    auto c12_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c12_)> c12{c12_, true};
    fr30.sub_0c43b20(&fr20, &fr10, ((char*)fr0.m0 + 976));
    c12.on = false;
    }
    c01.on = false;
    }
    x8_4 = fr30.m0;
    x9_4 = fr30.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    result.m0 = x8_4;
    result.m8 = x9_4;
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
    x19_3 = fr10.m8;
    if (x19_3) {
        x19_3->__release_shared();
    }
    x19_4 = fr20.m8;
    if (x19_4) {
        x19_4->__release_shared();
    }
    return result;
}
}

namespace at_c42580 {
struct C_c42580;
struct C_c42580_1;
struct C_c42580_2;
struct C_c42580 {
    void sub_0957d80();
    void f_c42580();
};
struct C_c42580_1 {
    void sub_0c42640(void*);
    C_c42580_2* m0;
    Owner* m8;
};
struct C_c42580_2 {
    void sub_0c427a0();
};
void C_c42580::f_c42580() {
    Owner* x19_2;
    C_c42580_1 fr0;
    sub_0957d80();
    fr0.sub_0c42640(this);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.m0->sub_0c427a0();
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c43960 {
struct C_c43960;
struct C_c43960_1;
struct C_c43960_2;
struct C_c43960 {
    void f_c43960();
    char _0[0x8];
    C_c43960_2* m8;
};
struct C_c43960_1 {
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
};
struct C_c43960_2 {
    char _0[0x3b0];
    C_c43960_1* m3b0;
};
void C_c43960::f_c43960() {
    C_c43960_1* x19_1 = m8->m3b0;
    x19_1->v26();
    x19_1->v24();
}
}

namespace at_c43a30 {
struct C_c43a30;
struct C_c43a30_1;
struct C_c43a30_2;
struct C_c43a30 {
    bool f_c43a30();
    char _0[0x8];
    C_c43a30_2* m8;
};
struct C_c43a30_1 {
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
    virtual bool v23(unsigned);
};
struct C_c43a30_2 {
    char _0[0x2bd];
    unsigned char m2bd;
    char _2be[0xea];
    Owner* m3a8;
    C_c43a30_1* m3b0;
};
bool C_c43a30::f_c43a30() {
    C_c43a30_1* x0_1;
    bool x0_2;
    Owner* x19_1;
    bool x20_1;
    C_c43a30_2* x8_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = m8;
    x19_1 = x8_1->m3a8;
    if (x19_1) {
        x19_1->__add_shared();
    }
    if (x8_1->m2bd == 1) {
        x0_1 = x8_1->m3b0;
        cw.on = true;
        x0_2 = x0_1->v23(0);
        cw.on = false;
        x20_1 = x0_2;
        if (x19_1) {
Lc43a90:;
            x19_1->__release_shared();
        }
    } else {
        x20_1 = 0;
        if (x19_1) {
            goto Lc43a90;
        }
    }
    return x20_1;
}
}

namespace at_c474e0 {
struct C_c474e0_1;
struct C_c474e0;
struct C_c474e0_1 {
    void sub_002c060(unsigned);
};
struct C_c474e0 {
    void sub_001de40() noexcept;
    void f_c474e0() noexcept;
    char _0[0x260];
    C_c474e0_1 m260;
    char _261[0x47];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    void* m2d8;
    Owner* m2e0;
    void* m2e8;
    Owner* m2f0;
    void* m2f8;
    Owner* m300;
    void* m308;
    Owner* m310;
    char _318[0x190];
    void* m4a8;
    Owner* m4b0;
    void* m4b8;
    Owner* m4c0;
    void* m4c8;
    void* m4d0;
    Owner* m4d8;
    char _4e0[0x8];
    unsigned char m4e8;
};
void C_c474e0::f_c474e0() noexcept {
    m260.sub_002c060(m4e8);
    Owner* x20_1 = m4d8;
    m4d0 = nullptr;
    m4d8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m4c0;
    m4b8 = nullptr;
    m4c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m4b0;
    m4c8 = nullptr;
    m4a8 = nullptr;
    m4b0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m310;
    m308 = nullptr;
    m310 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m300;
    m2f8 = nullptr;
    m300 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    Owner* x20_8 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    Owner* x20_9 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_9) {
        x20_9->__release_shared();
    }
    Owner* x20_10 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c47c30 {
struct C_c47c30 {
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
    void f_c47c30();
    char _8[0x335];
    unsigned char m33d;
};
void C_c47c30::f_c47c30() {
    if (m33d == 0) {
        v24();
        return;
    }
}
}

namespace at_c47c50 {
struct C_c47c50 {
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
    void f_c47c50();
    char _8[0x335];
    unsigned char m33d;
};
void C_c47c50::f_c47c50() {
    if (m33d == 0) {
        v25();
        return;
    }
}
}

namespace at_c47c70 {
struct C_c47c70_1;
struct C_c47c70;
struct C_c47c70_1 {
    unsigned sub_002bf00();
    void sub_002c060(unsigned);
};
struct C_c47c70 {
    void f_c47c70();
    char _0[0x260];
    C_c47c70_1 m260;
    char _261[0x287];
    unsigned char m4e8;
};
void C_c47c70::f_c47c70() {
    m4e8 = m260.sub_002bf00();
    m260.sub_002c060(2);
}
}

namespace at_c487c0 {
struct C_c487c0_4;
struct C_c487c0;
struct C_c487c0_1;
struct C_c487c0_2;
struct C_c487c0_3;
struct C_c487c0_4 {
};
struct C_c487c0 {
    void f_c487c0();
    char _0[0x4a8];
    C_c487c0_1* m4a8;
    Owner* m4b0;
    C_c487c0_4 m4b8;
    char _4b9[0x17];
    C_c487c0_1* m4d0;
    Owner* m4d8;
};
struct C_c487c0_1 {
    void sub_080db00();
};
struct C_c487c0_2 {
    void sub_080d580(void*, void*);
    void sub_081f2e0(void*, void*);
    C_c487c0_1* m0;
    Owner* m8;
};
struct C_c487c0_3 {
    void* m0;
    unsigned long m8;
};
void sub_081c100();
void sub_081c430();
extern char data_16b8768;
extern std::unique_ptr<Single<480>, void (*)(Single<480>*)> data_1cb24d8;
void C_c487c0::f_c487c0() {
    Owner* x19_2;
    void* x1_1;
    void* x20_1;
    Owner* x20_2;
    Owner* x21_2;
    Owner* x22_1;
    C_c487c0_1* x8_4;
    C_c487c0_1* x8_5;
    Owner* x9_1;
    Owner* x9_2;
    C_c487c0_2 fr10;
    C_c487c0_3 fr0;
    x20_1 = (void*)single<480>(&data_1cb24d8, (void*)sub_081c100, (void*)sub_081c430);
    x1_1 = &m4b8;
    fr0.m0 = &data_16b8768;
    fr0.m8 = 11;
    fr10.sub_080d580(x1_1, &fr0);
    x8_4 = fr10.m0;
    x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x21_2 = m4d8;
    m4d0 = x8_4;
    m4d8 = x9_1;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x22_1 = fr10.m8;
    if (x22_1) {
        x22_1->__release_shared();
    }
    {
    auto c16_ = [&]() INLINE {
    };
    Guard<decltype(c16_)> c16{c16_, true};
    m4d0->sub_080db00();
    c16.on = false;
    }
    {
    auto c17_ = [&]() INLINE {
    };
    Guard<decltype(c17_)> c17{c17_, true};
    fr10.sub_081f2e0(x20_1, &m4d0);
    c17.on = false;
    }
    x8_5 = fr10.m0;
    x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    x20_2 = m4b0;
    m4a8 = x8_5;
    m4b0 = x9_2;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c48dc0 {
struct C_c48dc0_0;
struct C_c48dc0_1;
struct C_c48dc0_2;
struct C_c48dc0_0 {
    void* m0;
    Owner* m8;
};
struct C_c48dc0_1 {
    C_c48dc0_2* m0;
};
struct C_c48dc0_2 {
    char _0[0xa8];
    unsigned ma8;
};
extern C_c48dc0_1 data_1cc1368;
unsigned f_c48dc0(unsigned p0, C_c48dc0_0* x1) {
    Owner* x19_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    unsigned x20_1 = data_1cc1368.m0->ma8;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1 >> 10 & 1;
}
}

namespace at_c497e0 {
struct C_c497e0_3;
struct C_c497e0;
struct C_c497e0_1;
struct C_c497e0_2;
struct C_c497e0_3 {
    void sub_0c48350(unsigned);
};
struct C_c497e0 {
    void f_c497e0();
    char _0[0x2b8];
    void* m2b8;
    Owner* m2c0;
    char _2c8[0x30];
    C_c497e0_2* m2f8;
    char _300[0x30];
    C_c497e0_3 m330;
    char _331[0xc];
    unsigned char m33d;
};
struct C_c497e0_1 {
    void sub_0a8bae0(unsigned);
    void* m0;
    Owner* m8;
};
struct C_c497e0_2 {
    char _0[0x294];
    unsigned m294;
};
void C_c497e0::f_c497e0() {
    if (m2f8->m294 == 0 && m33d == 0) {
        m330.sub_0c48350(4);
        return;
    }
    void* x8_3 = m2b8;
    Owner* x19_1 = m2c0;
    C_c497e0_1 fr0;
    fr0.m0 = x8_3;
    fr0.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
        fr0.sub_0a8bae0(64);
        x19_1->__release_shared();
    } else {
        fr0.sub_0a8bae0(64);
    }
}
}

namespace at_c4a4f0 {
struct C_c4a4f0;
struct C_c4a4f0_1;
struct C_c4a4f0_2;
struct C_c4a4f0_3;
struct C_c4a4f0 {
    void f_c4a4f0(C_c4a4f0_3* x1, void* x2);
    char _0[0x8];
    C_c4a4f0_2* m8;
    Owner* m10;
};
struct C_c4a4f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_c4a4f0_2 {
    void sub_0c4a5b0(void*);
};
struct C_c4a4f0_3 {
    char _0[0x8];
    Owner* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_c4a4f0::f_c4a4f0(C_c4a4f0_3* x1, void* x2) {
    Owner* x0_1;
    C_c4a4f0_1* x0_2;
    C_c4a4f0_2* x0_3;
    Owner* x19_1;
    x19_1 = x1->m8;
    if (!x19_1) {
        goto Lc4a524;
    }
n1:;
    x19_1->__add_weak();
Lc4a524:;
    x0_1 = m10;
    if (!x0_1) {
        goto Lc4a560;
    }
n2:;
    x0_2 = (C_c4a4f0_1*)x0_1->lock();
    if (!x0_2) {
        goto Lc4a560;
    }
n3:;
    x0_3 = m8;
    if (!x0_3) {
        goto Lc4a548;
    }
n4:;
    x0_3->sub_0c4a5b0(x2);
Lc4a548:;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lc4a574;
    }
Lc4a560:;
    if (x19_1) {
        goto Lc4a590;
    }
Lc4a564:;
    return;
Lc4a574:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (!x19_1) {
        goto Lc4a564;
    }
Lc4a590:;
    x19_1->__release_weak();
}
}

namespace at_c4d660 {
struct C_c4d660;
struct C_c4d660_1;
struct C_c4d660_2;
struct C_c4d660 {
    void sub_001de40();
    void f_c4d660();
    char _0[0x4c8];
    C_c4d660_1* m4c8;
    unsigned m4d0;
};
struct C_c4d660_1 {
    char _0[0x8];
    C_c4d660_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c4d660_2 {
    void sub_10e98c0(unsigned);
};
void C_c4d660::f_c4d660() {
    C_c4d660_1* x8_1 = m4c8;
    if (x8_1 && m4d0 == x8_1->m130) {
        C_c4d660_2* x0_1 = x8_1->m8;
        if (x0_1) {
            x0_1->sub_10e98c0(x8_1->m58);
        }
    }
    sub_001de40();
}
}

namespace at_c4d8d0 {
struct C_c4d8d0 {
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
    void f_c4d8d0();
    char _8[0x4a8];
    unsigned char m4b0;
};
void C_c4d8d0::f_c4d8d0() {
    if (m4b0 != 0) {
        return;
    }
    v24();
}
}

namespace at_c4e170 {
struct C_c4e170;
struct C_c4e170_1;
struct C_c4e170_2;
struct C_c4e170 {
    void f_c4e170();
    char _0[0x4c8];
    C_c4e170_1* m4c8;
    unsigned m4d0;
};
struct C_c4e170_1 {
    char _0[0x8];
    C_c4e170_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c4e170_2 {
    void sub_10e98c0(unsigned);
};
void C_c4e170::f_c4e170() {
    C_c4e170_1* x8_1 = m4c8;
    if (!x8_1 || m4d0 != x8_1->m130) {
        return;
    }
    C_c4e170_2* x0_1 = x8_1->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_1->m58);
        return;
    }
}
}

namespace at_c4e1a0 {
struct C_c4e1a0_1;
struct C_c4e1a0;
struct C_c4e1a0_1 {
    void sub_0c4d9c0(unsigned);
};
struct C_c4e1a0 {
    void sub_0c4ffb0();
    void f_c4e1a0();
    char _0[0x2b0];
    C_c4e1a0_1 m2b0;
    char _2b1[0x227];
    float m4d8;
};
void C_c4e1a0::f_c4e1a0() {
    if (!(m4d8 <= 0.0f)) {
        return;
    }
    sub_0c4ffb0();
    m2b0.sub_0c4d9c0(2);
}
}

namespace at_c4e1e0 {
struct C_c4e1e0;
struct C_c4e1e0_1;
struct C_c4e1e0 {
    void sub_0fac040();
    void f_c4e1e0();
    char _0[0x3d0];
    C_c4e1e0_1* m3d0;
    char _3d8[0x68];
    unsigned char m440;
};
struct C_c4e1e0_1 {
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
void C_c4e1e0::f_c4e1e0() {
    if (m440 == 1 || m3d0->v23(0) >> 0 & 1) {
        sub_0fac040();
        return;
    }
}
}

namespace at_c4ea70 {
struct C_c4ea70;
struct C_c4ea70_1;
struct C_c4ea70_2;
struct C_c4ea70 {
    void f_c4ea70();
    char _0[0x420];
    void* m420;
    Owner* m428;
};
struct C_c4ea70_1 {
    void sub_0a668b0(void*, void*);
    void* m0;
    Owner* m8;
};
struct C_c4ea70_2 {
    void* m0;
    unsigned long m8;
};
extern char data_16e3607;
void C_c4ea70::f_c4ea70() {
    C_c4ea70_1 fr10;
    C_c4ea70_2 fr0;
    fr0.m0 = &data_16e3607;
    fr0.m8 = 24;
    fr10.sub_0a668b0(this, &fr0);
    void* x8_4 = fr10.m0;
    Owner* x9_1 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    Owner* x19_1 = m428;
    m420 = x8_4;
    m428 = x9_1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    Owner* x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c4ec60 {
struct C_c4ec60_0;
struct C_c4ec60_1;
struct C_c4ec60_0 {
    char _0[0x4a0];
    V4 m4a0;
};
struct C_c4ec60_1 {
    C_c4ec60_0* m0;
    Owner* m8;
};
void sub_06213a0(void*);
void sub_0c4ed20(void*, V4);
LOCAL void f_c4ec60(C_c4ec60_1* x0, void* x1) {
    Owner* x19_1;
    C_c4ec60_0* x21_2;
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
        sub_0c4ed20(x1, x21_2->m4a0);
    }
    sub_06213a0(x19_1);
}
}

namespace at_c4f5f0 {
struct C_c4f5f0_1;
struct C_c4f5f0_0;
struct C_c4f5f0_2;
struct C_c4f5f0_1 {
    V4 m0;
};
struct C_c4f5f0_0 {
    char _0[0x450];
    C_c4f5f0_1 m450;
};
struct C_c4f5f0_2 {
    C_c4f5f0_0* m0;
    Owner* m8;
};
void sub_06213a0(void*, V4);
LOCAL V4 f_c4f5f0(C_c4f5f0_2* x0) {
    Owner* x19_1;
    C_c4f5f0_0* x20_2;
    C_c4f5f0_1* x8_6;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x8_6 = (C_c4f5f0_1*)(&nn::util::Vector3f::ConstantUnitZ);
    } else {
        x8_6 = &x20_2->m450;
    }
    V4 q0_1 = x8_6->m0;
    sub_06213a0(x19_1, q0_1);
    return q0_1;
}
}

namespace at_c4f830 {
struct C_c4f830;
struct C_c4f830_1;
struct C_c4f830_2;
struct C_c4f830 {
    void f_c4f830(void* x1, unsigned p2);
    C_c4f830_1* m0;
    Owner* m8;
};
struct C_c4f830_1 {
    void sub_0c4f8b0(void*, unsigned);
};
struct C_c4f830_2 {
    void sub_06213a0() noexcept;
};
LOCAL void C_c4f830::f_c4f830(void* x1, unsigned p2) {
    Owner* x0_1;
    C_c4f830_1* x0_3;
    C_c4f830_2* x19_1;
    x0_1 = m8;
    if (x0_1) {
        x19_1 = (C_c4f830_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m0;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_06213a0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0c4f8b0(x1, p2 & 1);
        cw.on = false;
    }
    x19_1->sub_06213a0();
}
}

}
// family 0x0c40c50 _ZN3per9at_c40c508C_c40c508f_c40c50Ev
// family 0x0c41050 _ZN3per9at_c410508C_c410508f_c41050Ev
// family 0x0c41530 _ZN3per9at_c415308C_c415308f_c41530Ev
// family 0x0c41bc0 _ZN3per9at_c41bc08C_c41bc08f_c41bc0EPv
// family 0x0c420c0 _ZN3per9at_c420c08f_c420c0EPv
// family 0x0c42580 _ZN3per9at_c425808C_c425808f_c42580Ev
// family 0x0c43960 _ZN3per9at_c439608C_c439608f_c43960Ev
// family 0x0c43a30 _ZN3per9at_c43a308C_c43a308f_c43a30Ev
// family 0x0c474e0 _ZN3per9at_c474e08C_c474e08f_c474e0Ev
// family 0x0c47c30 _ZN3per9at_c47c308C_c47c308f_c47c30Ev
// family 0x0c47c50 _ZN3per9at_c47c508C_c47c508f_c47c50Ev
// family 0x0c47c70 _ZN3per9at_c47c708C_c47c708f_c47c70Ev
// family 0x0c487c0 _ZN3per9at_c487c08C_c487c08f_c487c0Ev
// family 0x0c48dc0 _ZN3per9at_c48dc08f_c48dc0EjPNS0_10C_c48dc0_0E
// family 0x0c497e0 _ZN3per9at_c497e08C_c497e08f_c497e0Ev
// family 0x0c4a4f0 _ZN3per9at_c4a4f08C_c4a4f08f_c4a4f0EPNS0_10C_c4a4f0_3EPv
// family 0x0c4d660 _ZN3per9at_c4d6608C_c4d6608f_c4d660Ev
// family 0x0c4d8d0 _ZN3per9at_c4d8d08C_c4d8d08f_c4d8d0Ev
// family 0x0c4e170 _ZN3per9at_c4e1708C_c4e1708f_c4e170Ev
// family 0x0c4e1a0 _ZN3per9at_c4e1a08C_c4e1a08f_c4e1a0Ev
// family 0x0c4e1e0 _ZN3per9at_c4e1e08C_c4e1e08f_c4e1e0Ev
// family 0x0c4ea70 _ZN3per9at_c4ea708C_c4ea708f_c4ea70Ev
// family 0x0c4ec60 _ZN3per9at_c4ec608f_c4ec60EPNS0_10C_c4ec60_1EPv
// family 0x0c4f5f0 _ZN3per9at_c4f5f08f_c4f5f0EPNS0_10C_c4f5f0_2E
// family 0x0c4f830 _ZN3per9at_c4f8308C_c4f8308f_c4f830EPvj
