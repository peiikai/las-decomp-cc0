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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Quaternion { static char ConstantIdentity; };
struct IMPORT Vector3f { static char ConstantOne; };
}}

namespace per {
namespace at_c214a0 {
struct C_c214a0;
struct C_c214a0_1;
struct C_c214a0 {
    void sub_001de40();
    void f_c214a0();
    char _0[0x2a8];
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
    void* m318;
    C_c214a0_1* m320;
};
struct C_c214a0_1 {
    void sub_0c20610();
};
void sub_0c20610(void*);
LOCAL void C_c214a0::f_c214a0() {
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
    Owner* x20_3 = m2d0;
    m2c8 = nullptr;
    m2d0 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m2e0;
    m2d8 = nullptr;
    m2e0 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x20_5 = m2f0;
    m2e8 = nullptr;
    m2f0 = nullptr;
    if (x20_5) {
        x20_5->__release_shared();
    }
    Owner* x20_6 = m300;
    m2f8 = nullptr;
    m300 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    Owner* x20_7 = m310;
    m308 = nullptr;
    m310 = nullptr;
    if (x20_7) {
        x20_7->__release_shared();
    }
    C_c214a0_1* x0_1 = m320;
    m318 = nullptr;
    m320 = nullptr;
    x0_1->sub_0c20610();
    sub_0c20610(nullptr);
    sub_001de40();
}
}

namespace at_c21cc0 {
struct C_c21cc0;
struct C_c21cc0_1;
struct C_c21cc0_2;
struct C_c21cc0 {
    void f_c21cc0(C_c21cc0_2* x1);
    char _0[0x20];
    C_c21cc0_1* m20;
};
struct C_c21cc0_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_c21cc0_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
extern char data_1c0a1f0;
void C_c21cc0::f_c21cc0(C_c21cc0_2* x1) {
    m20 = nullptr;
    C_c21cc0_1* x0_2 = (C_c21cc0_1*)::operator new(72);
    x0_2->m0 = &data_1c0a1f0;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x1->m20 = nullptr;
    x1->m28 = nullptr;
    x0_2->m38 = x1->m30;
    x0_2->m40 = x1->m38;
    x1->m30 = nullptr;
    x1->m38 = nullptr;
    m20 = x0_2;
}
}

namespace at_c225c0 {
struct C_c225c0;
struct C_c225c0_1;
struct C_c225c0_2;
struct C_c225c0_4;
struct C_c225c0_3;
struct C_c225c0 {
    void sub_0e3ea00(void*, void*, void*, void*, void*);
    void f_c225c0(C_c225c0_3* x1);
};
struct C_c225c0_1 {
    void* m0;
    Owner* m8;
};
struct C_c225c0_2 {
    void* m0;
    unsigned long m8;
};
struct C_c225c0_4 {
};
struct C_c225c0_3 {
    char _0[0x1b0];
    C_c225c0_4 m1b0;
    char _1b1[0x107];
    void* m2b8;
    Owner* m2c0;
};
extern char data_16cedd5;
void C_c225c0::f_c225c0(C_c225c0_3* x1) {
    Owner* x19_1;
    void* x2_1;
    void* x8_1;
    C_c225c0_1 fr10;
    C_c225c0_2 fr0;
    x8_1 = x1->m2b8;
    x19_1 = x1->m2c0;
    x2_1 = &x1->m1b0;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr0.m0 = &data_16cedd5;
    fr0.m8 = 17;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0e3ea00(x1, x2_1, &fr10, nullptr, &fr0);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_c24870 {
struct C_c24870;
struct C_c24870_1;
struct C_c24870_2;
struct C_c24870_3;
struct C_c24870_4;
struct C_c24870 {
    void f_c24870();
    char _0[0x8];
    C_c24870_1* m8;
    C_c24870_2* m10;
};
struct C_c24870_1 {
    char _0[0x2c8];
    C_c24870_3* m2c8;
};
struct C_c24870_2 {
    char _0[0x2c8];
    C_c24870_4* m2c8;
};
struct C_c24870_3 {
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
struct C_c24870_4 {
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
void C_c24870::f_c24870() {
    m8->m2c8->v21(1);
    m10->m2c8->v21(1);
}
}

namespace at_c25230 {
struct C_c25230_3;
struct C_c25230;
struct C_c25230_1;
struct C_c25230_2;
struct C_c25230_4;
struct C_c25230_3 {
};
struct C_c25230 {
    void f_c25230();
    C_c25230_2* m0;
    char _8[0x8];
    C_c25230_3 m10;
    char _11[0x1f];
    C_c25230_4* m30;
};
struct C_c25230_1 {
    void sub_003d9f0(void*);
    void* m0;
    Owner* m8;
};
struct C_c25230_2 {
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
    void sub_0fac040();
    char _8[0x2f0];
    void* m2f8;
    Owner* m300;
};
struct C_c25230_4 {
    char _0[0x58];
    unsigned char m58;
};
void C_c25230::f_c25230() {
    C_c25230_1 fr0;
    fr0.sub_003d9f0(&m10);
    C_c25230_2* x8_1 = m0;
    void* x9_1 = fr0.m0;
    Owner* x10_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x20_1 = x8_1->m300;
    x8_1->m2f8 = x9_1;
    x8_1->m300 = x10_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    C_c25230_2* x0_2 = m0;
    if (x0_2->m2f8) {
        x0_2->v18();
        m30->m58 = 1;
    } else {
        x0_2->sub_0fac040();
    }
}
}

namespace at_c270a0 {
struct C_c270a0_8;
struct C_c270a0_7;
struct C_c270a0;
struct C_c270a0_4;
struct C_c270a0_1;
struct C_c270a0_2;
struct C_c270a0_3;
struct C_c270a0_5;
struct C_c270a0_6;
struct C_c270a0_8 {
    void sub_0c27220(unsigned);
};
struct C_c270a0_7 {
};
struct C_c270a0 {
    void f_c270a0();
    char _0[0x80];
    C_c270a0_1* m80;
    char _88[0x1d8];
    C_c270a0_7 m260;
    char _261[0x4f];
    C_c270a0_8 m2b0;
    char _2b1[0x16f];
    C_c270a0_2* m420;
    char _428[0x8];
    void* m430;
    Owner* m438;
    float m440;
    unsigned char m444;
    char _445[0x7];
    unsigned char m44c;
    char _44d[0x13];
    C_c270a0_5* m460;
    unsigned m468;
};
struct C_c270a0_4 {
    V4 m0;
};
struct C_c270a0_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*);
    char _0[0xb0];
    C_c270a0_4 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_c270a0_2 {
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
    virtual void v18(void*, float);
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
};
struct C_c270a0_3 {
    void sub_10e98c0(unsigned);
};
struct C_c270a0_5 {
    char _0[0x8];
    C_c270a0_3* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_c270a0_6 {
    void* m0;
    Owner* m8;
};
extern C_c270a0_4 data_1cc6e10;
void C_c270a0::f_c270a0() {
    C_c270a0_1* x0_1;
    C_c270a0_2* x0_2;
    C_c270a0_2* x0_3;
    C_c270a0_3* x0_4;
    C_c270a0_1* x20_1;
    Owner* x20_2;
    C_c270a0_4* x8_2;
    void* x8_3;
    Owner* x8_4;
    C_c270a0_5* x8_9;
    C_c270a0_6 fr0;
    x0_1 = m80;
    if (!x0_1) {
        goto Lc271c8;
    }
n1:;
    x0_1->sub_0fb68e0(&m260);
    x20_1 = m80;
    if (!x20_1) {
        goto Lc271c8;
    }
n2:;
    if (x20_1->me0 != 0) {
        goto Lc27188;
    }
Lc270d4:;
    x8_2 = &x20_1->mb0;
Lc270d8:;
    m440 = vGet(x8_2->m0, 1);
    x8_3 = m430;
    x0_2 = m420;
    fr0.m0 = x8_3;
    x8_4 = m438;
    fr0.m8 = x8_4;
    if (x8_4) {
        goto Lc27170;
    }
Lc270f8:;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->v18(&fr0, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        goto n9;
    }
Lc27114:;
    x0_3 = m420;
    x0_3->v28();
    x8_9 = m460;
    m44c = 0;
    m444 = 0;
    if (!x8_9 || m468 != x8_9->m130) {
        goto Lc27154;
    }
n7:;
    x0_4 = x8_9->m8;
    if (!x0_4) {
        goto Lc27154;
    }
n8:;
    x0_4->sub_10e98c0(x8_9->m58);
Lc27154:;
    m2b0.sub_0c27220(0);
    return;
Lc27170:;
    x8_4->__add_shared();
    goto Lc270f8;
Lc27188:;
    [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
    goto Lc270d4;
n9:;
    x20_2->__release_shared();
    goto Lc27114;
Lc271c8:;
    x8_2 = &data_1cc6e10;
    goto Lc270d8;
}
}

namespace at_c27960 {
struct C_c27960;
struct C_c27960_1;
struct C_c27960_2;
struct C_c27960_3;
struct C_c27960_4;
struct C_c27960 {
    void f_c27960(bool p1);
    char _0[0x420];
    C_c27960_1* m420;
    char _428[0x8];
    void* m430;
    Owner* m438;
    char _440[0xc];
    bool m44c;
    char _44d[0x3];
    C_c27960_2* m450;
};
struct C_c27960_1 {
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
    virtual void v18(void*, float, float);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual float v28();
};
struct C_c27960_2 {
    void sub_00aa9e0(void*, void*, float, float);
};
struct C_c27960_3 {
    void* m0;
    Owner* m8;
};
struct C_c27960_4 {
    void* m0;
    unsigned long m8;
};
extern char data_16ec082;
void C_c27960::f_c27960(bool p1) {
    C_c27960_1* x0_1;
    C_c27960_1* x0_2;
    C_c27960_2* x0_3;
    Owner* x20_1;
    bool x21_1;
    Owner* x8_3;
    C_c27960_3 fr10;
    C_c27960_4 fr0;
    x21_1 = p1;
    if (m44c != x21_1) {
        x0_1 = m420;
        fr10.m0 = m430;
        x8_3 = m438;
        fr10.m8 = x8_3;
        if (x8_3) {
            x8_3->__add_shared();
        }
        {
        auto c6_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c6_)> c6{c6_, true};
        x0_1->v18(&fr10, (p1 != 0 ? 1.0f : 0.0f), 1.0f);
        c6.on = false;
        }
        x20_1 = fr10.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x0_2 = m420;
        x0_2->v28();
        x0_3 = m450;
        fr0.m0 = &data_16ec082;
        fr0.m8 = 24;
        x0_3->sub_00aa9e0(&fr0, nullptr, 1.0f, 1.0f);
        m44c = x21_1;
    }
}
}

namespace at_c27fd0 {
struct C_c27fd0;
struct C_c27fd0_1;
struct C_c27fd0_2;
struct C_c27fd0_3;
struct C_c27fd0_4;
struct C_c27fd0 {
    void f_c27fd0();
    char _0[0x410];
    C_c27fd0_3* m410;
};
struct C_c27fd0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c27fd0_2 {
    void* m0;
    unsigned long m8;
};
struct C_c27fd0_3 {
    char _0[0x58];
    C_c27fd0_4* m58;
};
struct C_c27fd0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc60d;
extern char data_16dc7b9;
void C_c27fd0::f_c27fd0() {
    C_c27fd0_1 fr10;
    C_c27fd0_2 fr0;
    C_c27fd0_3* x19_1 = m410;
    fr0.m0 = &data_16dc60d;
    fr0.m8 = 9;
    C_c27fd0_4* x0_1 = x19_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
        C_c27fd0_4* x0_2 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4410(&fr10, &fr0);
    }
}
}

namespace at_c29f10 {
struct C_c29f10;
struct C_c29f10_1;
struct C_c29f10_5;
struct C_c29f10_2;
struct C_c29f10_3;
struct C_c29f10_4;
struct C_c29f10 {
    void f_c29f10(C_c29f10_4* x1) noexcept;
    void* m0;
    void* m8;
};
struct C_c29f10_1 {
    C_c29f10_2* sub_0035c30();
};
struct C_c29f10_5 {
};
struct C_c29f10_2 {
    unsigned char m0;
    C_c29f10_5 m1;
    char _2[0x6];
    void* m8;
    void* m10;
};
struct C_c29f10_3 {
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
    virtual void* v10(unsigned);
};
struct C_c29f10_4 {
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0x17f];
    C_c29f10_3* m240;
};
void C_c29f10::f_c29f10(C_c29f10_4* x1) noexcept {
    C_c29f10_1* ad0;
    unsigned t2;
    void* x0_3;
    C_c29f10_2* x0_4;
    unsigned x1_1;
    C_c29f10_3* x8_1;
    unsigned long x8_3;
    void* x9_3;
    ad0 = (C_c29f10_1*)&x1->mbc;
    x8_1 = x1->m240;
    if (x8_1) {
        x1_1 = x1->mbc;
        x0_3 = x8_1->v10(x1_1);
        m0 = x0_3;
        if (x0_3) {
            x0_3 = (void*)(__builtin_strlen((char*)x0_3));
        }
        m8 = x0_3;
    } else {
        if (x1->mc0 == 5) {
            x0_4 = ad0->sub_0035c30();
            x8_3 = x0_4->m0;
            x9_3 = x0_4->m10;
            t2 = (unsigned)x8_3;
            m0 = (void*)((t2 & 1) != 0 ? (char*)x9_3 : (char*)&x0_4->m1);
            auto v_26_ = x0_4->m8;
            m8 = (void*)((t2 & 1) == 0 ? (char*)(x8_3 >> 1) : (char*)v_26_);
        } else {
            m0 = nullptr;
            m8 = nullptr;
        }
    }
}
}

namespace at_c2a250 {
struct C_c2a250;
struct C_c2a250_1;
struct C_c2a250_2;
struct C_c2a250 {
    void f_c2a250(C_c2a250_2* x1);
    char _0[0x20];
    C_c2a250_1* m20;
};
struct C_c2a250_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};
struct C_c2a250_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
extern char data_1c0a5d8;
void C_c2a250::f_c2a250(C_c2a250_2* x1) {
    m20 = nullptr;
    C_c2a250_1* x0_2 = (C_c2a250_1*)::operator new(80);
    x0_2->m0 = &data_1c0a5d8;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x0_2->m18 = x1->m10;
    x1->m8 = nullptr;
    x1->m10 = nullptr;
    x0_2->m20 = x1->m18;
    x0_2->m28 = x1->m20;
    x1->m18 = nullptr;
    x1->m20 = nullptr;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    x1->m28 = nullptr;
    x1->m30 = nullptr;
    x0_2->m40 = x1->m38;
    x0_2->m48 = x1->m40;
    x1->m38 = nullptr;
    x1->m40 = nullptr;
    m20 = x0_2;
}
}

namespace at_c2b4c0 {
struct C_c2b4c0;
struct C_c2b4c0_1;
struct C_c2b4c0_2;
struct C_c2b4c0 {
    void sub_0c2b560(void*, void*);
    void f_c2b4c0(void* x1);
};
struct C_c2b4c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_c2b4c0_2 {
    void* m0;
    char _8[0x18];
    C_c2b4c0_1* m20;
    char _28[0x8];
};
extern char data_1c0a620;
void C_c2b4c0::f_c2b4c0(void* x1) {
    C_c2b4c0_1* x0_1p;
    C_c2b4c0_2 fr0;
    fr0.m0 = &data_1c0a620;
    fr0.m20 = (C_c2b4c0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_c2b4c0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0c2b560(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_c2b960 {
struct C_c2b960_2;
struct C_c2b960_0;
struct C_c2b960_3;
struct C_c2b960_1;
struct C_c2b960_2 {
    void sub_0c2b730(void*);
};
struct C_c2b960_0 {
    void* m0;
    char _8[0x8];
    C_c2b960_2 m10;
};
struct C_c2b960_3 {
};
struct C_c2b960_1 {
    char _0[0x10];
    C_c2b960_3 m10;
};
extern char data_1c0a668;
void* f_c2b960(C_c2b960_1* x0) {
    C_c2b960_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_c2b960_0*)::operator new(64);
    x0_2->m0 = &data_1c0a668;
    cw.on = true;
    x0_2->m10.sub_0c2b730(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_c2b9c0 {
struct C_c2b9c0_2;
struct C_c2b9c0_0;
struct C_c2b9c0_3;
struct C_c2b9c0_1;
struct C_c2b9c0_2 {
};
struct C_c2b9c0_0 {
    char _0[0x10];
    C_c2b9c0_2 m10;
};
struct C_c2b9c0_3 {
    void sub_0c2b730(void*);
};
struct C_c2b9c0_1 {
    void* m0;
    char _8[0x8];
    C_c2b9c0_3 m10;
};
extern char data_1c0a668;
void f_c2b9c0(C_c2b9c0_0* x0, C_c2b9c0_1* x1) {
    x1->m0 = &data_1c0a668;
    x1->m10.sub_0c2b730(&x0->m10);
}
}

namespace at_c2c4b0 {
struct C_c2c4b0;
struct C_c2c4b0_1;
struct C_c2c4b0_2;
struct C_c2c4b0 {
    void sub_0943e90(void*, void*, void*);
    void f_c2c4b0(void* x1);
    void* m0;
};
struct C_c2c4b0_1 {
    void* m0;
    unsigned long m8;
};
struct C_c2c4b0_2 {
    void* m0;
    void* m8;
};
extern char data_16ea4b2;
extern char data_1c0a6e8;
void C_c2c4b0::f_c2c4b0(void* x1) {
    C_c2c4b0_1 fr10;
    C_c2c4b0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ea4b2;
    fr10.m8 = 11;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c0a6e8;
}
}

namespace at_c2ce80 {
struct C_c2ce80;
struct C_c2ce80_1;
struct C_c2ce80_2;
struct C_c2ce80_3;
struct C_c2ce80_4;
struct C_c2ce80_5;
struct C_c2ce80_6;
struct C_c2ce80_7;
struct C_c2ce80 {
    unsigned f_c2ce80(C_c2ce80_6* x1, C_c2ce80_7* x2);
    void* m0;
    C_c2ce80_4* m8;
};
struct C_c2ce80_1 {
    unsigned char m0;
};
struct C_c2ce80_2 {
    unsigned char m0;
};
struct C_c2ce80_3 {
    unsigned char m0;
};
struct C_c2ce80_4 {
    void sub_0c2a1f0();
};
struct C_c2ce80_5 {
    void* m0;
    C_c2ce80_4* m8;
};
struct C_c2ce80_6 {
    void sub_0c2cfa0(void*);
    void sub_0c2d030(void*);
};
struct C_c2ce80_7 {
    C_c2ce80_1* m0;
    void* m8;
};
extern C_c2ce80_2 data_16bbb47;
extern char data_16bbb52;
extern C_c2ce80_3 data_16e85d7;
extern char data_16e85e0;
unsigned C_c2ce80::f_c2ce80(C_c2ce80_6* x1, C_c2ce80_7* x2) {
    C_c2ce80_1* x10_1;
    C_c2ce80_2* x11_5;
    unsigned x12_1;
    unsigned x13_1;
    unsigned x13_2;
    unsigned x14_1;
    void* x9_1;
    C_c2ce80_3* x9_3;
    C_c2ce80_4* x9_5;
    unsigned x9_7;
    C_c2ce80_4* x9_9;
    C_c2ce80_5 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto Lc2cecc;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 9) {
        goto Lc2cf24;
    }
n2:;
    x9_3 = &data_16e85d7;
Lc2ceb4:;
    if (x9_3 >= (__typeof__(x9_3))&data_16e85e0) {
        goto Lc2ced4;
    }
n3:;
    x12_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x13_1 = x9_3->m0;
    x9_3 = x9_3 + 1;
    if (x12_1 == x13_1) {
        goto Lc2ceb4;
    }
Lc2cecc:;
    x9_7 = 0;
    goto Lc2cf14;
Lc2ced4:;
    fr0.m0 = m0;
    x9_5 = m8;
    fr0.m8 = x9_5;
    if (!x9_5) {
        goto Lc2cefc;
    }
n5:;
    ((Owner*)x9_5)->__add_shared();
Lc2cefc:;
    x1->sub_0c2cfa0(&fr0);
Lc2cf08:;
    fr0.m8->sub_0c2a1f0();
    x9_7 = 1;
Lc2cf14:;
    return x9_7;
Lc2cf24:;
    if ((unsigned long)x9_1 != 11) {
        goto Lc2cecc;
    }
n6:;
    x11_5 = &data_16bbb47;
Lc2cf3c:;
    if (x11_5 >= (__typeof__(x11_5))&data_16bbb52) {
        goto Lc2cf5c;
    }
n7:;
    x13_2 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_7 = 0;
    x14_1 = x11_5->m0;
    x11_5 = x11_5 + 1;
    if (x13_2 == x14_1) {
        goto Lc2cf3c;
    }
    goto Lc2cf14;
Lc2cf5c:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto Lc2cf84;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
Lc2cf84:;
    x1->sub_0c2d030(&fr0);
    goto Lc2cf08;
}
}

namespace at_c2cfa0 {
struct C_c2cfa0_0;
struct C_c2cfa0_1;
struct C_c2cfa0_2;
struct C_c2cfa0_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_c2cfa0_1* m20;
    char _28[0x8];
};
struct C_c2cfa0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_c2cfa0_2 {
    void* m0;
    void* m8;
};
void sub_0c2a1f0(void*);
extern char data_1c0ab60;
void* f_c2cfa0(void* x0, C_c2cfa0_2* x1) {
    C_c2cfa0_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c0ab60;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_c2cfa0_1*)&fr0;
    fr0.sub_011b350(x0);
    C_c2cfa0_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0c2a1f0(nullptr);
    return x0;
}
}

namespace at_c2d030 {
struct C_c2d030_0;
struct C_c2d030_1;
struct C_c2d030_2;
struct C_c2d030_0 {
    void sub_011b350(void*);
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_c2d030_1* m20;
    char _28[0x8];
};
struct C_c2d030_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_c2d030_2 {
    void* m0;
    void* m8;
};
void sub_0c2a1f0(void*);
extern char data_1c0ab18;
void* f_c2d030(void* x0, C_c2d030_2* x1) {
    C_c2d030_0 fr0;
    void* x8_1 = x1->m0;
    void* x9_1 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    fr0.m0 = &data_1c0ab18;
    fr0.m8 = x8_1;
    fr0.m10 = x9_1;
    fr0.m20 = (C_c2d030_1*)&fr0;
    fr0.sub_011b350(x0);
    C_c2d030_1* x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    sub_0c2a1f0(nullptr);
    return x0;
}
}

namespace at_c2d210 {
struct C_c2d210_0;
struct C_c2d210_1;
struct C_c2d210_2;
struct C_c2d210_3;
struct C_c2d210_0 {
    void sub_0c2d260(void*);
    C_c2d210_1* m0;
    C_c2d210_2* m8;
};
struct C_c2d210_1 {
    char _0[0x250];
    C_c2d210_3* m250;
};
struct C_c2d210_2 {
    void sub_0c28e10();
};
struct C_c2d210_3 {
    unsigned sub_0023490(void*);
};
unsigned f_c2d210(void* x0) {
    C_c2d210_0 fr0;
    fr0.sub_0c2d260(x0);
    unsigned x19_1 = fr0.m0->m250->sub_0023490(nullptr) & 1;
    fr0.m8->sub_0c28e10();
    return x19_1;
}
}

namespace at_c2d4c0 {
struct C_c2d4c0_0;
struct C_c2d4c0_1;
struct C_c2d4c0_2;
struct C_c2d4c0_0 {
    void sub_0c2d260(void*);
    C_c2d4c0_1* m0;
    C_c2d4c0_2* m8;
};
struct C_c2d4c0_1 {
    char _0[0x2e8];
    unsigned char m2e8;
};
struct C_c2d4c0_2 {
    void sub_0c28e10();
};
unsigned sub_0148b10(unsigned, unsigned, unsigned);
unsigned long f_c2d4c0(void* x0) {
    C_c2d4c0_0 fr0;
    fr0.sub_0c2d260(x0);
    unsigned x19_1 = fr0.m0->m2e8;
    fr0.m8->sub_0c28e10();
    return (unsigned long)(sub_0148b10(x19_1, 1, 0xffffffff) & 1);
}
}

namespace at_c2d620 {
struct C_c2d620;
struct C_c2d620_1;
struct C_c2d620_2;
struct C_c2d620_3;
struct C_c2d620_4;
struct C_c2d620_5;
struct C_c2d620_6;
struct C_c2d620 {
    unsigned f_c2d620(C_c2d620_5* x1, C_c2d620_6* x2);
    void* m0;
    C_c2d620_4* m8;
};
struct C_c2d620_1 {
    void* m0;
    C_c2d620_4* m8;
};
struct C_c2d620_2 {
    unsigned char m0;
};
struct C_c2d620_3 {
    unsigned char m0;
};
struct C_c2d620_4 {
    void sub_0c2a1f0();
};
struct C_c2d620_5 {
    void sub_0c2d6d0(void*);
};
struct C_c2d620_6 {
    C_c2d620_2* m0;
    void* m8;
};
extern C_c2d620_3 data_16c2b07;
extern char data_16c2b10;
unsigned C_c2d620::f_c2d620(C_c2d620_5* x1, C_c2d620_6* x2) {
    C_c2d620_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 9) {
        return 0;
    }
    C_c2d620_3* x10_3 = &data_16c2b07;
    do {
        if (x10_3 < (__typeof__(x10_3))&data_16c2b10) {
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
    C_c2d620_1 fr0;
    fr0.m0 = m0;
    C_c2d620_4* x9_3 = m8;
    fr0.m8 = x9_3;
    if (x9_3) {
        ((Owner*)x9_3)->__add_shared();
    }
    x1->sub_0c2d6d0(&fr0);
    fr0.m8->sub_0c2a1f0();
    return 1;
}
}

namespace at_c2e1a0 {
struct C_c2e1a0 {
    void* sub_001bdb0(void*);
    void* f_c2e1a0(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x90];
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    void* m3c0;
    void* m3c8;
    void* m3d0;
    void* m3d8;
    void* m3e0;
    void* m3e8;
    void* m3f0;
    void* m3f8;
    void* m400;
    void* m408;
    void* m410;
};
extern char data_1b537d0;
extern char data_1c0ac28;
extern char data_1c0ad60;
void* C_c2e1a0::f_c2e1a0(void* x1) {
    void* x0_1 = sub_001bdb0(x1);
    m0 = &data_1c0ac28;
    m2b0 = &data_1c0ad60;
    m388 = &data_1b537d0;
    unsigned x8_7 = ma4;
    m2b8 = 0;
    m2bc = 65280;
    m2be = 255;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m390 = 0;
    m398 = nullptr;
    m3a0 = nullptr;
    m3a8 = nullptr;
    m3b0 = nullptr;
    m3b8 = nullptr;
    m3c0 = nullptr;
    m3c8 = nullptr;
    m3d0 = nullptr;
    m3d8 = nullptr;
    m3e0 = nullptr;
    m3e8 = nullptr;
    m3f0 = nullptr;
    m3f8 = nullptr;
    m400 = nullptr;
    m408 = nullptr;
    m410 = nullptr;
    ma4 = x8_7 | 4097;
    return x0_1;
}
}

namespace at_c2f1e0 {
struct C_c2f1e0_5;
struct C_c2f1e0_4;
struct C_c2f1e0;
struct C_c2f1e0_3;
struct C_c2f1e0_1;
struct C_c2f1e0_2;
struct C_c2f1e0_5 {
    void sub_0c2f290(unsigned) noexcept;
};
struct C_c2f1e0_4 {
};
struct C_c2f1e0 {
    void f_c2f1e0() noexcept;
    char _0[0x80];
    C_c2f1e0_1* m80;
    char _88[0x1d8];
    C_c2f1e0_4 m260;
    char _261[0x4f];
    C_c2f1e0_5 m2b0;
    char _2b1[0xc];
    unsigned char m2bd;
    char _2be[0xf2];
    C_c2f1e0_2* m3b0;
    char _3b8[0x40];
    unsigned m3f8;
    char _3fc[0x4];
    float m400;
    char _404[0x4];
    unsigned m408;
    unsigned char m40c;
};
struct C_c2f1e0_3 {
    char _0[0x4];
    float m4;
};
struct C_c2f1e0_1 {
    void sub_0fb63e0();
    void sub_0fb68e0(void*) noexcept;
    char _0[0xb0];
    C_c2f1e0_3 mb0;
    char _b8[0x28];
    unsigned char me0;
};
struct C_c2f1e0_2 {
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
    virtual void v35(unsigned, float);
};
extern C_c2f1e0_3 data_1cc6e10;
void C_c2f1e0::f_c2f1e0() noexcept {
    float s0_1;
    C_c2f1e0_1* x0_1;
    C_c2f1e0_2* x0_2;
    C_c2f1e0_1* x20_1;
    C_c2f1e0_3* x8_2;
    x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
        x20_1 = m80;
        if (x20_1) {
            if (x20_1->me0 != 0) {
                x20_1->sub_0fb63e0();
            }
            x8_2 = &x20_1->mb0;
        } else {
Lc2f274:;
            x8_2 = &data_1cc6e10;
        }
    } else {
        goto Lc2f274;
    }
    s0_1 = x8_2->m4;
    m408 = m3f8;
    x0_2 = m3b0;
    m400 = s0_1;
    m40c = 1;
    x0_2->v35(0, s0_1);
    if (m2bd != 0) {
        m2b0.sub_0c2f290(0);
        return;
    }
}
}

namespace at_c2f970 {
struct C_c2f970;
struct C_c2f970_4;
struct C_c2f970_5;
struct C_c2f970_1;
struct C_c2f970_2;
struct C_c2f970_3;
struct C_c2f970 {
    void f_c2f970(C_c2f970_3* x1);
    char _0[0x28];
    void* m28;
};
struct C_c2f970_4 {
};
struct C_c2f970_5 {
};
struct C_c2f970_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_c2f970_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_c2f970_5 m60;
    char _61[0x97];
};
struct C_c2f970_2 {
    void sub_0c302b0(void*, void*);
    void* m0;
};
struct C_c2f970_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_c2f970::f_c2f970(C_c2f970_3* x1) {
    void* at1;
    C_c2f970_1 fr8;
    C_c2f970_2 fr0;
    fr8.sub_0023f80(this, 33);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_0c302b0(x1->m0, x1->m8);
    c2.on = false;
    }
    m28 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_c2fa40 {
struct C_c2fa40_2;
struct C_c2fa40;
struct C_c2fa40_1;
struct C_c2fa40_2 {
    void sub_0c2f290(unsigned);
};
struct C_c2fa40 {
    void f_c2fa40();
    char _0[0x2b0];
    C_c2fa40_2 m2b0;
    char _2b1[0x157];
    float m408;
    unsigned char m40c;
};
struct C_c2fa40_1 {
    float m0;
};
extern C_c2fa40_1 data_1cc6e88;
void C_c2fa40::f_c2fa40() {
    float s0_1 = m408;
    if (m40c == 0) {
        if (!(s0_1 <= 0.0f)) {
            return;
        }
        m2b0.sub_0c2f290(1);
        return;
    }
    float s0_2 = s0_1 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m408 = s0_3;
    if (s0_3 <= 0.0f) {
        m2b0.sub_0c2f290(1);
        return;
    }
}
}

namespace at_c2fa90 {
struct C_c2fa90 {
    void f_c2fa90();
    char _0[0x3f0];
    unsigned m3f0;
    char _3f4[0x10];
    unsigned m404;
    char _408[0xc];
    unsigned m414;
};
void C_c2fa90::f_c2fa90() {
    m404 = m3f0;
    m414 = 0;
}
}

namespace at_c2fd00 {
struct C_c2fd00_1;
struct C_c2fd00;
struct C_c2fd00_1 {
    void sub_0c2f290(unsigned);
};
struct C_c2fd00 {
    void f_c2fd00();
    char _0[0x2b0];
    C_c2fd00_1 m2b0;
    char _2b1[0x14b];
    unsigned m3fc;
    char _400[0x8];
    unsigned m408;
    unsigned char m40c;
};
void C_c2fd00::f_c2fd00() {
    unsigned x8_1 = m3fc;
    m40c = 1;
    m408 = x8_1;
    m2b0.sub_0c2f290(0);
}
}

namespace at_c2fd20 {
struct C_c2fd20;
struct C_c2fd20_1;
struct C_c2fd20_2;
struct C_c2fd20_3;
struct C_c2fd20_4;
struct C_c2fd20_5;
struct C_c2fd20 {
    void f_c2fd20(void* x1, V4 q0);
    char _0[0x3c0];
    C_c2fd20_3* m3c0;
    char _3c8[0x48];
    float m410;
};
struct C_c2fd20_1 {
    void* m0;
    unsigned long m8;
};
struct C_c2fd20_2 {
    void* m0;
    void* m8;
};
struct C_c2fd20_3 {
    char _0[0x58];
    C_c2fd20_5* m58;
    char _60[0x8];
    C_c2fd20_4* m68;
};
struct C_c2fd20_4 {
    char _0[0x30];
    V4 m30;
    V4 m40;
    V4 m50;
};
struct C_c2fd20_5 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
};
extern char data_16dc7b9;
void C_c2fd20::f_c2fd20(void* x1, V4 q0) {
    void* x0_1;
    C_c2fd20_1 fr10;
    C_c2fd20_2 fr0;
    C_c2fd20_3* x19_1 = m3c0;
    if (x19_1->m58) {
        V4 q1_1 = *(V4*)&nn::util::Vector3f::ConstantOne;
        V4 q2_1 = *(V4*)&nn::util::Quaternion::ConstantIdentity;
        V4 q0_1 = vPut(q0, 1, m410);
        C_c2fd20_4* x8_5 = x19_1->m68;
        x8_5->m30 = q0_1;
        x8_5->m40 = q2_1;
        x8_5->m50 = q1_1;
        x19_1 = m3c0;
    }
    fr0.m0 = x1;
    if (!x1) {
        x0_1 = nullptr;
    } else {
        x0_1 = (void*)(__builtin_strlen((char*)x1));
    }
    fr0.m8 = x0_1;
    C_c2fd20_5* x0_2 = x19_1->m58;
    if (x0_2) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_2->sub_10d4ee0(&fr10, &fr0);
        C_c2fd20_5* x0_3 = x19_1->m58;
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_3->sub_10d4410(&fr10, &fr0);
    }
}
}

}
// family 0x0c214a0 _ZN3per9at_c214a08C_c214a08f_c214a0Ev
// family 0x0c21cc0 _ZN3per9at_c21cc08C_c21cc08f_c21cc0EPNS0_10C_c21cc0_2E
// family 0x0c225c0 _ZN3per9at_c225c08C_c225c08f_c225c0EPNS0_10C_c225c0_3E
// family 0x0c24870 _ZN3per9at_c248708C_c248708f_c24870Ev
// family 0x0c25230 _ZN3per9at_c252308C_c252308f_c25230Ev
// family 0x0c270a0 _ZN3per9at_c270a08C_c270a08f_c270a0Ev
// family 0x0c27960 _ZN3per9at_c279608C_c279608f_c27960Eb
// family 0x0c27fd0 _ZN3per9at_c27fd08C_c27fd08f_c27fd0Ev
// family 0x0c29f10 _ZN3per9at_c29f108C_c29f108f_c29f10EPNS0_10C_c29f10_4E
// family 0x0c2a250 _ZN3per9at_c2a2508C_c2a2508f_c2a250EPNS0_10C_c2a250_2E
// family 0x0c2b4c0 _ZN3per9at_c2b4c08C_c2b4c08f_c2b4c0EPv
// family 0x0c2b960 _ZN3per9at_c2b9608f_c2b960EPNS0_10C_c2b960_1E
// family 0x0c2b9c0 _ZN3per9at_c2b9c08f_c2b9c0EPNS0_10C_c2b9c0_0EPNS0_10C_c2b9c0_1E
// family 0x0c2c4b0 _ZN3per9at_c2c4b08C_c2c4b08f_c2c4b0EPv
// family 0x0c2ce80 _ZN3per9at_c2ce808C_c2ce808f_c2ce80EPNS0_10C_c2ce80_6EPNS0_10C_c2ce80_7E
// family 0x0c2cfa0 _ZN3per9at_c2cfa08f_c2cfa0EPvPNS0_10C_c2cfa0_2E
// family 0x0c2d030 _ZN3per9at_c2d0308f_c2d030EPvPNS0_10C_c2d030_2E
// family 0x0c2d210 _ZN3per9at_c2d2108f_c2d210EPv
// family 0x0c2d4c0 _ZN3per9at_c2d4c08f_c2d4c0EPv
// family 0x0c2d620 _ZN3per9at_c2d6208C_c2d6208f_c2d620EPNS0_10C_c2d620_5EPNS0_10C_c2d620_6E
// family 0x0c2e1a0 _ZN3per9at_c2e1a08C_c2e1a08f_c2e1a0EPv
// family 0x0c2f1e0 _ZN3per9at_c2f1e08C_c2f1e08f_c2f1e0Ev
// family 0x0c2f970 _ZN3per9at_c2f9708C_c2f9708f_c2f970EPNS0_10C_c2f970_3E
// family 0x0c2fa40 _ZN3per9at_c2fa408C_c2fa408f_c2fa40Ev
// family 0x0c2fa90 _ZN3per9at_c2fa908C_c2fa908f_c2fa90Ev
// family 0x0c2fd00 _ZN3per9at_c2fd008C_c2fd008f_c2fd00Ev
// family 0x0c2fd20 _ZN3per9at_c2fd208C_c2fd208f_c2fd20EPvDv4_f
