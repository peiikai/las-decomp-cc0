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
#include "actor/angle_calls.h"
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitY; };
}}

namespace per {
namespace at_931010 {
struct C_931010;
struct C_931010_1;
struct C_931010_2;
struct C_931010_3;
struct C_931010_4;
struct C_931010_5;
struct C_931010_6;
struct C_931010_7;
struct C_931010 {
    void f_931010(C_931010_6* x1, unsigned p2) noexcept;
    char _0[0x80];
    C_931010_1* m80;
};
struct C_931010_1 {
    void sub_0fb73c0(void*);
};
struct C_931010_2 {
    void sub_0931280() noexcept;
};
struct C_931010_3 {
    char _0[0x180];
    V4 m180;
};
struct C_931010_4 {
    void sub_0929ae0(void*) noexcept;
    C_931010_3* m0;
    C_931010_2* m8;
};
struct C_931010_5 {
    V4 m0;
};
struct C_931010_6 {
    V4 m0;
};
struct C_931010_7 {
    float m0;
};
float lib_atan2f(float, float) noexcept __asm__("atan2f");
extern C_931010_7 data_1cc6e88;
void C_931010::f_931010(C_931010_6* x1, unsigned p2) noexcept {
    V4 q0_1;
    V4 q0_2;
    float s0_7;
    C_931010_1* x0_2;
    C_931010_2* x19_2;
    C_931010_3* x8_2;
    C_931010_4 fr10;
    fr10.sub_0929ae0(this);
    q0_1 = vOne(data_1cc6e88.m0);
    x8_2 = fr10.m0;
    q0_2 = vMul(x1->m0, vDup(q0_1, 0));
    x8_2->m180 = vAdd(x8_2->m180, q0_2);
    if (p2 >> 0 & 1) {
        s0_7 = (float)(unsigned)(long)(atan2f(vGet(q0_2, 0), vGet(q0_2, 2)) * 2147483648.0f / 3.1415927410125732f) * 1.462918119976564e-09f;
        C_931010_5 fr0;
        fr0.m0 = vAroundAxis(*(V4*)&nn::util::Vector3f::ConstantUnitY, s0_7);
        x0_2 = m80;
        if (x0_2) {
            auto cw_ = [&]() INLINE {
                fr10.m8->sub_0931280();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->sub_0fb73c0(&fr0);
            cw.on = false;
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_931b80 {
struct C_931b80;
struct C_931b80_3;
struct C_931b80_1;
struct C_931b80_2;
struct C_931b80_4;
struct C_931b80 {
    V4 sub_0928ff0() noexcept;
    unsigned f_931b80() noexcept;
    char _0[0x80];
    C_931b80_1* m80;
};
struct C_931b80_3 {
    V4 m0;
};
struct C_931b80_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_931b80_3 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_931b80_2 {
    char _0[0x190];
    V4 m190;
};
struct C_931b80_4 {
    void sub_0929ae0(void*) noexcept;
    C_931b80_2* m0;
    Owner* m8;
};
extern C_931b80_3 data_1cc6e10;
unsigned C_931b80::f_931b80() noexcept {
    V4 q0_1;
    V4 q0_4;
    V4 q0_71;
    V4 q0_72;
    V4 q1_2;
    C_931b80_1* x19_2;
    unsigned x19_3;
    Owner* x20_1;
    Owner* x20_2;
    C_931b80_2* x8_1;
    C_931b80_3* x8_5;
    C_931b80_4 fr10;
    fr10.sub_0929ae0(this);
    x8_1 = fr10.m0;
    x20_1 = fr10.m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
L931d1c:;
        x19_3 = 0;
    } else {
        q0_1 = sub_0928ff0();
        x19_2 = m80;
        if (x19_2) {
            if (x19_2->me0 != 0) {
                x19_2->sub_0fb63e0();
                q0_1 = q0_1;
            }
            x8_5 = &x19_2->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        q1_2 = vSub(q0_1, x8_5->m0);
        q0_72 = vUnit(q1_2);
        if (vGet(vDot(q1_2, q1_2), 0) != 0.0f) {
            q0_4 = fr10.m0->m190;
            q0_71 = vUnit(q0_4);
            if (vGet(vDot(q0_4, q0_4), 0) != 0.0f) {
                x19_3 = vGet(vDot(q0_72, q0_71), 0) > 0.0f;
            } else {
                goto L931d1c;
            }
        } else {
            x19_3 = 1;
        }
    }
    x20_2 = fr10.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_3;
}
}

namespace at_933490 {
void f_933490(Owner* x0) {
    if (x0) {
        x0->__release_shared();
    }
}
}

namespace at_935ba0 {
struct C_935ba0;
struct C_935ba0_1;
struct C_935ba0 {
    void f_935ba0();
    char _0[0x8];
    C_935ba0_1* m8;
};
struct C_935ba0_1 {
    char _0[0xa72];
    unsigned char ma72;
};
void C_935ba0::f_935ba0() {
    m8->ma72 = 0;
}
}

namespace at_935c40 {
struct C_935c40;
struct C_935c40_1;
struct C_935c40 {
    void f_935c40();
    char _0[0x8];
    C_935c40_1* m8;
};
struct C_935c40_1 {
    char _0[0xa72];
    unsigned char ma72;
};
void C_935c40::f_935c40() {
    m8->ma72 = 1;
}
}

namespace at_935ff0 {
struct C_935ff0 {
    void sub_0936150(unsigned long);
    void f_935ff0(void* x1, void* x2);
};
void sub_0936050(unsigned, void*, void*);
void C_935ff0::f_935ff0(void* x1, void* x2) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(176);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0936050((unsigned)x0_2, x1, x2);
    cw.on = false;
    sub_0936150(x0_2);
}
}

namespace at_9362e0 {
struct C_9362e0_1;
struct C_9362e0;
struct C_9362e0_1 {
    void sub_0937e20();
};
struct C_9362e0 {
    void sub_003dfc0();
    void f_9362e0();
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    C_9362e0_1 m80;
};
extern char data_1bdba00;
void C_9362e0::f_9362e0() {
    m0 = &data_1bdba00;
    m80.sub_0937e20();
    Owner* x0_2 = m68;
    if (x0_2) {
        x0_2->__release_weak();
    }
    sub_003dfc0();
}
}

namespace at_936430 {
struct C_936430_1;
struct C_936430;
struct C_936430_1 {
    void sub_0937d30();
};
struct C_936430 {
    void f_936430();
    char _0[0x60];
    void* m60;
    Owner* m68;
    char _70[0x10];
    C_936430_1 m80;
};
void C_936430::f_936430() {
    m60 = nullptr;
    Owner* x0_1 = m68;
    m68 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m80.sub_0937d30();
}
}

namespace at_936ec0 {
struct C_936ec0;
struct C_936ec0_3;
struct C_936ec0_1;
struct C_936ec0_2;
struct C_936ec0 {
    void f_936ec0();
    char _0[0x8];
    C_936ec0_1* m8;
    char _10[0x10];
    C_936ec0_2* m20;
    void* m28;
};
struct C_936ec0_3 {
};
struct C_936ec0_1 {
    void* m0;
    C_936ec0_3 m8;
};
struct C_936ec0_2 {
};
void lib_operator_delete(void*) __asm__("operator delete");
void C_936ec0::f_936ec0() {
    C_936ec0_1* x8_1 = m8;
    C_936ec0_2* x9_2 = &(*(C_936ec0_2*)((char*)m20 + 1));
    void* x10_2 = ((char*)m28 - 1);
    m20 = x9_2;
    m28 = x10_2;
    if ((unsigned long)x9_2 >= 256) {
        ::operator delete(x8_1->m0);
        m8 = (C_936ec0_1*)&m8->m8;
        m20 = (C_936ec0_2*)((char*)m20 - 128);
    }
}
}

namespace at_939230 {
struct C_939230;
struct C_939230_1;
struct C_939230_2;
struct C_939230_3;
struct C_939230 {
    V4 f_939230() noexcept;
    C_939230_3* m0;
};
struct C_939230_1 {
    V4 m0;
};
struct C_939230_2 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_939230_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_939230_3 {
    char _0[0x80];
    C_939230_2* m80;
};
extern C_939230_1 data_1cc6e10;
V4 C_939230::f_939230() noexcept {
    C_939230_1* x8_3;
    C_939230_2* x19_1 = m0->m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
        }
        x8_3 = &x19_1->mb0;
    } else {
        x8_3 = &data_1cc6e10;
    }
    return x8_3->m0;
}
}

namespace at_93b430 {
struct C_93b430_0;
struct C_93b430_1;
struct C_93b430_2;
struct C_93b430_0 {
    void sub_093be80(void*);
    C_93b430_1* m0;
    Owner* m8;
};
struct C_93b430_1 {
    char _0[0xa20];
    void* ma20;
    void* ma28;
    void* ma30;
    void* ma38;
    void* ma40;
    void* ma48;
};
struct C_93b430_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
void f_93b430(void* x0, C_93b430_2* x1) {
    C_93b430_0 fr0;
    fr0.sub_093be80(x0);
    C_93b430_1* x8_1 = fr0.m0;
    void* x9_1 = x1->m18;
    x8_1->ma48 = x1->m28;
    void* x10_2 = x1->m10;
    x8_1->ma40 = x1->m20;
    x8_1->ma28 = x1->m8;
    x8_1->ma20 = x1->m0;
    x8_1->ma38 = x9_1;
    x8_1->ma30 = x10_2;
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_93b4d0 {
struct C_93b4d0;
struct C_93b4d0_1;
struct C_93b4d0_2;
struct C_93b4d0_3;
struct C_93b4d0_4;
struct C_93b4d0 {
    unsigned f_93b4d0();
    char _0[0x88];
    C_93b4d0_2* m88;
};
struct C_93b4d0_1 {
    void sub_093e540(void*);
    C_93b4d0_3* m0;
    C_93b4d0_4* m8;
};
struct C_93b4d0_2 {
    char _0[0xd8];
    unsigned md8;
};
struct C_93b4d0_3 {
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
struct C_93b4d0_4 {
    void sub_09281e0() noexcept;
};
unsigned C_93b4d0::f_93b4d0() {
    bool x0_3;
    unsigned x0_5;
    C_93b4d0_1 fr0;
    fr0.sub_093e540(this);
    {
    auto c3_ = [&]() INLINE {
        fr0.m8->sub_09281e0();
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3 = fr0.m0->v44();
    c3.on = false;
    }
    fr0.m8->sub_09281e0();
    if (x0_3) {
        x0_5 = 0;
    } else {
        x0_5 = m88->md8;
    }
    return x0_5;
}
}

namespace at_93bd50 {
struct C_93bd50;
struct C_93bd50_1;
struct C_93bd50_2;
struct C_93bd50_3;
struct C_93bd50 {
    bool sub_0956f60();
    bool f_93bd50();
};
struct C_93bd50_1 {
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
struct C_93bd50_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_93bd50_3 {
    void sub_093be80(void*);
    C_93bd50_1* m0;
    C_93bd50_2* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
bool C_93bd50::f_93bd50() {
    C_93bd50_1* x0_2;
    bool x0_3;
    bool x0_7;
    C_93bd50_2* x21_1;
    C_93bd50_3 fr0;
    fr0.sub_093be80(this);
    x0_2 = fr0.m0;
    {
    auto c3_ = [&]() INLINE {
        C_93bd50_2* x20_2e = fr0.m8;
        if (x20_2e) {
            ((Owner*)x20_2e)->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_3 = x0_2->v44();
    c3.on = false;
    }
    x21_1 = fr0.m8;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        x21_1->v2();
        ((Owner*)x21_1)->__release_weak();
        if (!x0_3) {
            goto L93bdd0;
        }
        goto L93bdac;
    } else {
        if (x0_3) {
L93bdac:;
            x0_7 = 0;
        } else {
L93bdd0:;
            x0_7 = sub_0956f60();
        }
    }
    return x0_7;
}
}

namespace at_93bfe0 {
struct C_93bfe0;
struct C_93bfe0_1;
struct C_93bfe0_2;
struct C_93bfe0_3;
struct C_93bfe0 {
    void sub_093ddc0(void*, void*, void*);
    void f_93bfe0(C_93bfe0_2* x1, void* x2, C_93bfe0_3* x3);
    void* m0;
    void* m8;
};
struct C_93bfe0_1 {
    void sub_093be80(void*);
    void* m0;
    Owner* m8;
};
struct C_93bfe0_2 {
    char _0[0x88];
    void* m88;
};
struct C_93bfe0_3 {
    void* m0;
};
void C_93bfe0::f_93bfe0(C_93bfe0_2* x1, void* x2, C_93bfe0_3* x3) {
    Owner* x19_2;
    C_93bfe0_1 fr0;
    if (!x1->m88) {
        m0 = nullptr;
        m8 = nullptr;
    } else if (!x3->m0) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        fr0.sub_093be80(x1);
        {
        auto c3_ = [&]() INLINE {
            Owner* x20_2e = fr0.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_093ddc0(fr0.m0, x2, x3);
        c3.on = false;
        }
        x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_93d7d0 {
struct C_93d7d0;
struct C_93d7d0_1;
struct C_93d7d0 {
    void f_93d7d0(void* x1);
    C_93d7d0_1* m0;
    void* m8;
};
struct C_93d7d0_1 {
    void sub_093d890(void*);
};
void C_93d7d0::f_93d7d0(void* x1) {
    C_93d7d0_1* x8_1 = m0;
    void* x21_1 = m8;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        return;
    }
    m0->sub_093d890(x1);
}
}

namespace at_93db90 {
struct C_93db90;
struct C_93db90_1;
struct C_93db90_2;
struct C_93db90 {
    void f_93db90(C_93db90_1* x1, void* x2);
    char _0[0x8];
    C_93db90_2* m8;
};
struct C_93db90_1 {
    unsigned short m0;
};
struct C_93db90_2 {
    void sub_093dba0(unsigned, void*);
};
void C_93db90::f_93db90(C_93db90_1* x1, void* x2) {
    unsigned long x1_1 = x1->m0;
    m8->sub_093dba0((unsigned)x1_1, x2);
}
}

namespace at_93e730 {
struct C_93e730_2;
struct C_93e730;
struct C_93e730_1;
struct C_93e730_2 {
    void sub_093e740(unsigned);
};
struct C_93e730 {
    void f_93e730(void* x1, C_93e730_1* x2);
    char _0[0x8];
    C_93e730_2 m8;
};
struct C_93e730_1 {
    unsigned m0;
};
void C_93e730::f_93e730(void* x1, C_93e730_1* x2) {
    m8.sub_093e740(x2->m0);
}
}

namespace at_93e740 {
struct C_93e740;
struct C_93e740_1;
struct C_93e740_2;
struct C_93e740 {
    void f_93e740(unsigned p1);
    void* m0;
};
struct C_93e740_1 {
    void sub_093be80(void*);
    C_93e740_2* m0;
    Owner* m8;
};
struct C_93e740_2 {
    char _0[0xa74];
    unsigned char ma74;
};
void C_93e740::f_93e740(unsigned p1) {
    if ((p1 & 960) == 448) {
        C_93e740_1 fr0;
        fr0.sub_093be80(m0);
        Owner* x19_1 = fr0.m8;
        fr0.m0->ma74 = 1;
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
}
}

namespace at_93e850 {
struct C_93e850_3;
struct C_93e850;
struct C_93e850_1;
struct C_93e850_2;
struct C_93e850_3 {
    void sub_093e860(void*, void*);
};
struct C_93e850 {
    void f_93e850(C_93e850_1* x1, C_93e850_2* x2);
    char _0[0x8];
    C_93e850_3 m8;
};
struct C_93e850_1 {
    void* m0;
};
struct C_93e850_2 {
    void* m0;
};
void C_93e850::f_93e850(C_93e850_1* x1, C_93e850_2* x2) {
    m8.sub_093e860(x1->m0, x2->m0);
}
}

namespace at_93f120 {
struct C_93f120;
struct C_93f120_1;
struct C_93f120_3;
struct C_93f120_2;
struct C_93f120 {
    void f_93f120(C_93f120_2* x1);
    C_93f120_1* m0;
};
struct C_93f120_1 {
    void sub_0927b80(unsigned);
    char _0[0x61d];
    unsigned char m61d;
    char _61e[0x450];
    unsigned char ma6e;
    unsigned char ma6f;
    char _a70[0x8];
    unsigned ma78;
    signed char ma7c;
    signed char ma7d;
};
struct C_93f120_3 {
    void sub_0155bc0();
};
struct C_93f120_2 {
    char _0[0x20];
    C_93f120_3 m20;
};
void C_93f120::f_93f120(C_93f120_2* x1) {
    C_93f120_1* x8_1 = m0;
    if ((int)x8_1->ma7c >= (int)x8_1->ma7d) {
        x8_1->ma78 = 1036831949;
        *(unsigned short*)((char*)x8_1 + 2684) = 2560;
        x1->m20.sub_0155bc0();
        m0->ma6e = 0;
        m0->ma6f = 0;
        C_93f120_1* x0_2 = m0;
        if (x0_2->m61d == 1) {
            x0_2->sub_0927b80(0);
            return;
        }
        return;
    }
}
}

namespace at_93f3c0 {
struct C_93f3c0;
struct C_93f3c0_1;
struct C_93f3c0_2;
struct C_93f3c0_3;
struct C_93f3c0_4;
struct C_93f3c0_5;
struct C_93f3c0 {
    unsigned long f_93f3c0(C_93f3c0_3* x1, C_93f3c0_4* x2);
    C_93f3c0_2* m0;
};
struct C_93f3c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_93f3c0_2 {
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
    virtual unsigned v44();
};
struct C_93f3c0_3 {
    C_93f3c0_2* m0;
    Owner* m8;
};
struct C_93f3c0_4 {
    char _0[0x20];
    C_93f3c0_5* m20;
    void* m28;
};
struct C_93f3c0_5 {
    char _0[0xd];
    unsigned char md;
};
unsigned sub_00b3d40(unsigned, void*);
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned long C_93f3c0::f_93f3c0(C_93f3c0_3* x1, C_93f3c0_4* x2) {
    Owner* x0_1;
    C_93f3c0_1* x0_2;
    unsigned long x0_5;
    C_93f3c0_2* x0_6;
    C_93f3c0_2* x22_2;
    C_93f3c0_2* x23_1;
    x0_1 = x1->m8;
    if (!x0_1) {
        goto L93f46c;
    }
n1:;
    x0_2 = (C_93f3c0_1*)x0_1->lock();
    if (!x0_2) {
        goto L93f46c;
    }
n2:;
    x22_2 = x1->m0;
    x23_1 = m0;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L93f478;
    }
n3:;
    if (x22_2 == x23_1) {
        goto L93f434;
    }
L93f41c:;
    if ((sub_00b3d40(x2->m20->md, x2->m28) & 255) != 3) {
        goto L93f44c;
    }
L93f434:;
    x0_5 = 3;
L93f438:;
    return x0_5;
L93f44c:;
    x0_6 = m0;
    x0_5 = ((x0_6->v44() & 1) != 0 ? 3 : 1);
    goto L93f438;
L93f46c:;
    if (m0) {
        goto L93f41c;
    }
    goto L93f434;
L93f478:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    if (x22_2 != x23_1) {
        goto L93f41c;
    }
    goto L93f434;
}
}

namespace at_93fd40 {
struct C_93fd40;
struct C_93fd40_1;
struct C_93fd40_2;
struct C_93fd40 {
    void f_93fd40(void* x1, C_93fd40_1* x2);
    char _0[0x8];
    C_93fd40_2* m8;
};
struct C_93fd40_1 {
    unsigned char m0;
};
struct C_93fd40_2 {
    void sub_093fd50(void*, unsigned);
};
void C_93fd40::f_93fd40(void* x1, C_93fd40_1* x2) {
    unsigned long x2_1 = x2->m0;
    m8->sub_093fd50(x1, (unsigned)x2_1);
}
}

namespace at_93fd50 {
struct C_93fd50_0;
struct C_93fd50_1;
struct C_93fd50_0 {
    void sub_093be80(void*);
    C_93fd50_1* m0;
    Owner* m8;
};
struct C_93fd50_1 {
    void sub_093fe20(void*, unsigned);
};
void f_93fd50(void* x0, void* x1, unsigned p2) {
    Owner* x19_2;
    C_93fd50_0 fr0;
    fr0.sub_093be80(x0);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    fr0.m0->sub_093fe20(x1, p2 & 1);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

}
// family 0x0931010 _ZN3per9at_9310108C_9310108f_931010EPNS0_10C_931010_6Ej
// family 0x0931b80 _ZN3per9at_931b808C_931b808f_931b80Ev
// family 0x0933490 _ZN3per9at_9334908f_933490EPNSt3__119__shared_weak_countE
// family 0x0935ba0 _ZN3per9at_935ba08C_935ba08f_935ba0Ev
// family 0x0935c40 _ZN3per9at_935c408C_935c408f_935c40Ev
// family 0x0935ff0 _ZN3per9at_935ff08C_935ff08f_935ff0EPvS2_
// family 0x09362e0 _ZN3per9at_9362e08C_9362e08f_9362e0Ev
// family 0x0936430 _ZN3per9at_9364308C_9364308f_936430Ev
// family 0x0936ec0 _ZN3per9at_936ec08C_936ec08f_936ec0Ev
// family 0x0939230 _ZN3per9at_9392308C_9392308f_939230Ev
// family 0x093b430 _ZN3per9at_93b4308f_93b430EPvPNS0_10C_93b430_2E
// family 0x093b4d0 _ZN3per9at_93b4d08C_93b4d08f_93b4d0Ev
// family 0x093bd50 _ZN3per9at_93bd508C_93bd508f_93bd50Ev
// family 0x093bfe0 _ZN3per9at_93bfe08C_93bfe08f_93bfe0EPNS0_10C_93bfe0_2EPvPNS0_10C_93bfe0_3E
// family 0x093d7d0 _ZN3per9at_93d7d08C_93d7d08f_93d7d0EPv
// family 0x093db90 _ZN3per9at_93db908C_93db908f_93db90EPNS0_10C_93db90_1EPv
// family 0x093e730 _ZN3per9at_93e7308C_93e7308f_93e730EPvPNS0_10C_93e730_1E
// family 0x093e740 _ZN3per9at_93e7408C_93e7408f_93e740Ej
// family 0x093e850 _ZN3per9at_93e8508C_93e8508f_93e850EPNS0_10C_93e850_1EPNS0_10C_93e850_2E
// family 0x093f120 _ZN3per9at_93f1208C_93f1208f_93f120EPNS0_10C_93f120_2E
// family 0x093f3c0 _ZN3per9at_93f3c08C_93f3c08f_93f3c0EPNS0_10C_93f3c0_3EPNS0_10C_93f3c0_4E
// family 0x093fd40 _ZN3per9at_93fd408C_93fd408f_93fd40EPvPNS0_10C_93fd40_1E
// family 0x093fd50 _ZN3per9at_93fd508f_93fd50EPvS1_j
