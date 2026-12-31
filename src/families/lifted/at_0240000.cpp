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

namespace per {
namespace at_243ce0 {
struct C_243ce0_0;
struct C_243ce0_1;
struct C_243ce0_2;
struct C_243ce0_4;
struct C_243ce0_5;
struct C_243ce0_3;
struct C_243ce0_0 {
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
struct C_243ce0_1 {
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
struct C_243ce0_2 {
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
};
struct C_243ce0_4 {
};
struct C_243ce0_5 {
};
struct C_243ce0_3 {
    char _0[0x80];
    void* m80;
    Owner* m88;
    char _90[0x1d0];
    C_243ce0_4 m260;
    char _261[0xe0f];
    C_243ce0_0* m1070;
    char _1078[0x8];
    C_243ce0_1* m1080;
    char _1088[0x8];
    C_243ce0_5 m1090;
    char _1091[0x3df];
    unsigned char m1470;
    char _1471[0x3];
    float m1474;
    unsigned m1478;
    float m147c;
    unsigned m1480;
    float m1484;
    unsigned short m1488;
    char _148a[0x2];
    float m148c;
    unsigned short m1490;
    char _1492[0x2];
    float m1494;
    unsigned m1498;
    char _149c[0x14];
    C_243ce0_2* m14b0;
    char _14b8[0x48];
    unsigned char m1500;
};
void sub_0244350(void*, unsigned);
void sub_0fb68e0(void*, void*);
void f_243ce0(C_243ce0_3* x0) {
    C_243ce0_0* x0_1 = x0->m1070;
    x0_1->v21(1);
    C_243ce0_1* x0_2 = x0->m1080;
    x0_2->v21(1);
    C_243ce0_2* x0_3 = x0->m14b0;
    x0_3->v24();
    void* x21_1 = x0->m80;
    Owner* x20_1 = x0->m88;
    if (x20_1) {
        x20_1->__add_shared();
        x20_1->__release_shared();
    }
    if (x21_1) {
        void* x0_4 = x0->m80;
        if (x0_4) {
            sub_0fb68e0(x0_4, &x0->m260);
        }
    }
    x0->m147c = -1.0f;
    x0->m1480 = 0xffff0000;
    x0->m1484 = -1.0f;
    x0->m1488 = 65280;
    x0->m148c = 0.33333334f;
    x0->m1490 = 768;
    x0->m1494 = 0.016666668f;
    x0->m1498 = 3932160;
    x0->m1500 = 0;
    x0->m1470 = 16;
    x0->m1474 = -1.0f;
    x0->m1478 = 0xffff0000;
    sub_0244350(&x0->m1090, 0);
}
}

namespace at_244120 {
struct C_244120_0;
struct C_244120_1;
struct C_244120_2;
struct C_244120_3;
struct C_244120_0 {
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
    virtual unsigned v23();
    char _8[0xbc];
    short mc4;
    short mc6;
};
struct C_244120_1 {
    char _0[0x14b0];
    C_244120_0* m14b0;
};
struct C_244120_2 {
    char _0[0x20];
    C_244120_3* m20;
};
struct C_244120_3 {
    char _0[0xd];
    unsigned char md;
};
unsigned sub_023f260(unsigned, void*, void*, unsigned);
void sub_02441a0(void*);
unsigned long f_244120(C_244120_1* x0, void* x1, C_244120_2* x2, unsigned p3) {
    unsigned x20_1;
    C_244120_0* x8_1 = x0->m14b0;
    if ((int)x8_1->mc4 < (int)x8_1->mc6) {
        x20_1 = 0;
    } else {
        x20_1 = sub_023f260((unsigned)(unsigned long)x0, x1, x2, p3 & 1);
        if (x0->m14b0->v23() >> 0 & 1 && x2->m20->md == 9) {
            sub_02441a0(x0);
        }
    }
    return (unsigned long)(x20_1 & 1);
}
}

namespace at_244be0 {
struct C_244be0;
struct C_244be0_1;
struct C_244be0_2;
struct C_244be0_3;
struct C_244be0 {
    void f_244be0() noexcept;
    char _0[0x1010];
    C_244be0_1* m1010;
    char _1018[0x28];
    void* m1040;
    C_244be0_2* m1048;
    char _1050[0x424];
    float m1474;
    unsigned m1478;
};
struct C_244be0_1 {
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
    virtual void v17(void*, float, float);
    virtual void v18();
    virtual unsigned v19(void*);
};
struct C_244be0_2 {
    void sub_0173170() noexcept;
};
struct C_244be0_3 {
    void* m0;
    C_244be0_2* m8;
};
void C_244be0::f_244be0() noexcept {
    C_244be0_1* x0_1;
    C_244be0_1* x0_3;
    void* x1_1;
    C_244be0_2* x20_1;
    void* x8_4;
    C_244be0_2* x8_5;
    C_244be0_3 fr0;
    x1_1 = m1040;
    auto cw_ = [&]() INLINE {
        fr0.m8->sub_0173170();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1_1) {
        x0_1 = m1010;
        if (!(x0_1->v19(x1_1) >> 0 & 1)) {
            x8_4 = m1040;
            if (x8_4) {
                x0_3 = m1010;
                fr0.m0 = x8_4;
                x8_5 = m1048;
                fr0.m8 = x8_5;
                if (x8_5) {
                    ((Owner*)x8_5)->__add_shared();
                }
                cw.on = true;
                x0_3->v17(&fr0, 0.20000000298023224f, 0.0f);
                cw.on = false;
                x20_1 = fr0.m8;
                if (x20_1) {
                    ((Owner*)x20_1)->__release_shared();
                }
            }
        }
    }
    m1474 = 0.016666668f;
    m1478 = 3932160;
}
}

namespace at_245490 {
struct C_245490 {
    void f_245490();
    char _0[0x14e0];
    void* m14e0;
    char _14e8[0x18];
    unsigned char m1500;
};
void C_245490::f_245490() {
    m1500 = 0;
    m14e0 = nullptr;
}
}

namespace at_2454a0 {
struct C_2454a0;
struct C_2454a0_1;
struct C_2454a0_2;
struct C_2454a0 {
    void f_2454a0();
    char _0[0x1538];
    C_2454a0_1* m1538;
    char _1540[0x8];
    void* m1548;
    Owner* m1550;
};
struct C_2454a0_1 {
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
    virtual void v17(void*, float, float);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(float);
};
struct C_2454a0_2 {
    void* m0;
    Owner* m8;
};
void C_2454a0::f_2454a0() {
    C_2454a0_1* x0_1;
    C_2454a0_1* x0_2;
    Owner* x20_1;
    Owner* x8_2;
    C_2454a0_2 fr0;
    x0_1 = m1538;
    fr0.m0 = m1548;
    x8_2 = m1550;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_1->v17(&fr0, 0.20000000298023224f, 0.0f);
    c4.on = false;
    }
    x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    x0_2 = m1538;
    x0_2->v24(0.0f);
}
}

namespace at_246080 {
struct C_246080;
struct C_246080_1;
struct C_246080 {
    void f_246080();
    char _0[0x1080];
    C_246080_1* m1080;
    char _1088[0x458];
    void* m14e0;
};
struct C_246080_1 {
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
void C_246080::f_246080() {
    m14e0 = nullptr;
    m1080->v21(1);
}
}

namespace at_2464e0 {
struct C_2464e0;
struct C_2464e0_1;
struct C_2464e0 {
    void f_2464e0();
    C_2464e0_1* m0;
    Owner* m8;
};
struct C_2464e0_1 {
    char _0[0x14e4];
    float m14e4;
    float m14e8;
};
void C_2464e0::f_2464e0() {
    Owner* x0_2;
    C_2464e0_1* x21_1;
    Owner* x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m0;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
        x21_1->m14e4 = 0.055f;
        x21_1->m14e8 = 0.1f;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_246710 {
struct C_246710;
struct C_246710_1;
struct C_246710_2;
struct C_246710 {
    void f_246710();
    char _0[0x8];
    C_246710_1* m8;
    Owner* m10;
};
struct C_246710_1 {
    char _0[0x1080];
    C_246710_2* m1080;
};
struct C_246710_2 {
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
void C_246710::f_246710() {
    Owner* x0_2;
    C_246710_1* x21_1;
    Owner* x0_1 = m10;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m8;
    }
    if (isAlive(RareCopy((const void*)x21_1, (Owner*)x0_2))) {
        C_246710_2* x0_3 = x21_1->m1080;
        x0_3->v21(1);
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_246950 {
struct Own;
struct C_246950 {
    void f_246950();
    void* m0;
};
void sub_0246a30(unsigned long) noexcept;
void C_246950::f_246950() {
    std::shared_ptr<Item<Own, 0>> x20_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x20_2 = (unsigned long)x20_2_s.get();
    if (isAlive<Own, 0>(x20_2_s)) {
        sub_0246a30(x20_2);
    }
}
}

namespace at_2473c0 {
struct Own;
struct C_2473c0;
struct C_2473c0_1;
struct C_2473c0_2;
struct C_2473c0 {
    void f_2473c0(void* x1, C_2473c0_2* x2);
    char _0[0x8];
    void* m8;
};
struct C_2473c0_1 {
    char _0[0x1470];
    unsigned char m1470;
};
struct C_2473c0_2 {
    unsigned char m0;
};
void C_2473c0::f_2473c0(void* x1, C_2473c0_2* x2) {
    unsigned x21_1 = x2->m0;
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m8)->lock();
    C_2473c0_1* x22_1 = (C_2473c0_1*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s)) {
        x22_1->m1470 = x21_1;
    }
}
}

namespace at_2480c0 {
struct Own;
struct C_2480c0 {
    void f_2480c0(void* x1, void* x2);
    void* m0;
};
void sub_0244120(unsigned long, void*, void*, unsigned);
void C_2480c0::f_2480c0(void* x1, void* x2) {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    unsigned long x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        sub_0244120(x22_2, x1, x2, 0);
    }
}
}

namespace at_2485f0 {
struct Own;
struct C_2485f0 {
    Two f_2485f0(void* x1, void* x2);
    void* m0;
};
Two sub_0243e10(unsigned long, void*, void*);
Two C_2485f0::f_2485f0(void* x1, void* x2) {
    Two x20_2;
    unsigned long x22_2;
    {
    std::shared_ptr<Item<Own, 0>> x22_2_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    x22_2 = (unsigned long)x22_2_s.get();
    if (isAlive<Own, 0>(x22_2_s)) {
        new ((void*)&x20_2) Two(sub_0243e10(x22_2, x1, x2));
    } else {
        new ((void*)&x20_2) Made(3, 0);
    }
    }
    return x20_2;
}
}

}
// family 0x0243ce0 _ZN3per9at_243ce08f_243ce0EPNS0_10C_243ce0_3E
// family 0x0244120 _ZN3per9at_2441208f_244120EPNS0_10C_244120_1EPvPNS0_10C_244120_2Ej
// family 0x0244be0 _ZN3per9at_244be08C_244be08f_244be0Ev
// family 0x0245490 _ZN3per9at_2454908C_2454908f_245490Ev
// family 0x02454a0 _ZN3per9at_2454a08C_2454a08f_2454a0Ev
// family 0x0246080 _ZN3per9at_2460808C_2460808f_246080Ev
// family 0x02464e0 _ZN3per9at_2464e08C_2464e08f_2464e0Ev
// family 0x0246710 _ZN3per9at_2467108C_2467108f_246710Ev
// family 0x0246950 _ZN3per9at_2469508C_2469508f_246950Ev
// family 0x02473c0 _ZN3per9at_2473c08C_2473c08f_2473c0EPvPNS0_10C_2473c0_2E
// family 0x02480c0 _ZN3per9at_2480c08C_2480c08f_2480c0EPvS2_
// family 0x02485f0 _ZN3per9at_2485f08C_2485f08f_2485f0EPvS2_
