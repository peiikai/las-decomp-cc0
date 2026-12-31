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
namespace at_1091540 {
struct C_1091540;
struct C_1091540_1;
struct C_1091540 {
    unsigned f_1091540();
    char _0[0x8];
    C_1091540_1* m8;
};
struct C_1091540_1 {
    char _0[0xa4];
    unsigned ma4;
    unsigned ma8;
    unsigned mac;
};
unsigned sub_1091570(unsigned);
unsigned C_1091540::f_1091540() {
    C_1091540_1* x0_1 = m8;
    if (x0_1->ma8 == 0xffffffff || x0_1->mac == 0xffffffff || x0_1->ma4 == 0) {
        return sub_1091570((unsigned)(unsigned long)x0_1);
    }
    return 0;
}
}

namespace at_1091c20 {
struct C_1091c20_0;
struct C_1091c20_2;
struct C_1091c20_1;
struct C_1091c20_0 {
    C_1091c20_1* m0;
};
struct C_1091c20_2 {
};
struct C_1091c20_1 {
    char _0[0x10];
    C_1091c20_2 m10;
};
void* f_1091c20(void* x0, C_1091c20_0* x1) {
    return &x1->m0->m10;
}
}

namespace at_109a3a0 {
struct C_109a3a0 {
    void f_109a3a0(void* x1, void* x2);
    char _0[0x8];
    void* m8;
    char _10[0x8];
    void* m18;
};
void C_109a3a0::f_109a3a0(void* x1, void* x2) {
    ((void (*)(unsigned long, unsigned long, unsigned long))m8)((unsigned long)x1, (unsigned long)x2, (unsigned long)m18);
}
}

namespace at_109a3c0 {
struct C_109a3c0 {
    void f_109a3c0(void* x1);
    char _0[0x10];
    void* m10;
    char _18[0x8];
    void* m20;
};
void C_109a3c0::f_109a3c0(void* x1) {
    ((void (*)(unsigned long, unsigned long))m10)((unsigned long)x1, (unsigned long)m20);
}
}

namespace at_109a650 {
struct C_109a650;
struct C_109a650_1;
struct C_109a650_2;
struct C_109a650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void f_109a650(C_109a650_2* x1);
};
struct C_109a650_1 {
    void sub_109d7b0();
};
struct C_109a650_2 {
    C_109a650_1* m0;
};
void C_109a650::f_109a650(C_109a650_2* x1) {
    C_109a650_1* x0_1 = x1->m0;
    if (x0_1) {
        x0_1->sub_109d7b0();
        v3(x1->m0);
        x1->m0 = nullptr;
    }
}
}

namespace at_109cb20 {
struct C_109cb20;
struct C_109cb20_1;
struct C_109cb20_2;
struct C_109cb20 {
    C_109cb20_1* sub_109cb80(void*, unsigned);
    unsigned f_109cb20(void* x1, unsigned p2);
    C_109cb20_2* m0;
};
struct C_109cb20_1 {
    char _0[0x8];
    unsigned m8;
};
struct C_109cb20_2 {
    bool sub_109c900(void*, unsigned);
};
unsigned C_109cb20::f_109cb20(void* x1, unsigned p2) {
    unsigned long x0_5;
    if (m0->sub_109c900(x1, p2)) {
        x0_5 = sub_109cb80(x1, p2)->m8;
    } else {
        x0_5 = 13;
    }
    return (unsigned)x0_5;
}
}

namespace at_109cda0 {
struct C_109cda0_0;
struct C_109cda0_1;
struct C_109cda0_0 {
    unsigned m0;
};
struct C_109cda0_1 {
    unsigned m0;
};
unsigned sub_109cb20(unsigned, void*, unsigned);
C_109cda0_1* sub_109cb80(unsigned long, void*, unsigned);
unsigned f_109cda0(unsigned long x0, C_109cda0_0* x1, void* x2, unsigned p3) {
    unsigned x0_4;
    unsigned long x3 = p3;
    if (sub_109cb20((unsigned)x0, x2, (unsigned)x3) == 2) {
        x0_4 = 1;
        x1->m0 = sub_109cb80(x0, x2, (unsigned)x3)->m0;
    } else {
        x0_4 = 0;
    }
    return x0_4;
}
}

namespace at_109ce10 {
struct C_109ce10_0;
struct C_109ce10_1;
struct C_109ce10_2;
struct C_109ce10_3;
struct C_109ce10_4;
struct C_109ce10_5;
struct C_109ce10_6;
struct C_109ce10_0 {
    unsigned sub_109ced0(void*, unsigned long, unsigned);
};
struct C_109ce10_1 {
    unsigned sub_109d130(void*, unsigned long, unsigned);
};
struct C_109ce10_2 {
    bool sub_109c2f0(unsigned, void*, unsigned long, unsigned);
};
struct C_109ce10_3 {
    char _0[0x10];
    C_109ce10_2* m10;
    unsigned m18;
};
struct C_109ce10_4 {
    C_109ce10_0* m0;
};
struct C_109ce10_5 {
    C_109ce10_3* m0;
};
struct C_109ce10_6 {
    C_109ce10_1* m0;
};
Pair sub_109c550(unsigned, void*, void*, void*, void*, void*);
bool f_109ce10(unsigned long x0, void* x1, void* x2) {
    Pair pr1;
    C_109ce10_0* x0_2;
    bool x0_4;
    C_109ce10_1* x0_6;
    C_109ce10_2* x0_8;
    unsigned x1_5;
    unsigned long x20_1;
    unsigned long x21_1;
    C_109ce10_3* x8_1;
    C_109ce10_4 frh;
    C_109ce10_5 fr8;
    C_109ce10_6 fr0;
    pr1 = sub_109c550((unsigned)x0, &frh, &fr8, &fr0, nullptr, x2);
    x20_1 = pairA(pr1);
    x0_2 = frh.m0;
    x21_1 = pairB(pr1);
    if (!x0_2 || !(x0_2->sub_109ced0(x1, x20_1, (unsigned)x21_1) >> 0 & 1)) {
        x0_6 = fr0.m0;
        if (!x0_6 || !(x0_6->sub_109d130(x1, x20_1, (unsigned)x21_1) >> 0 & 1)) {
            x8_1 = fr8.m0;
            if (x8_1) {
                x0_8 = x8_1->m10;
                x1_5 = x8_1->m18;
                x0_4 = x0_8->sub_109c2f0(x1_5, x1, x20_1, (unsigned)x21_1);
            } else {
                x0_4 = 0;
            }
        } else {
L109ce64:;
            x0_4 = 1;
        }
    } else {
        goto L109ce64;
    }
    return x0_4;
}
}

namespace at_109d130 {
struct C_109d130_0;
struct C_109d130_1;
struct C_109d130_0 {
    unsigned char m0;
};
struct C_109d130_1 {
    unsigned m0;
};
unsigned sub_109cb20(unsigned, void*, unsigned);
C_109d130_1* sub_109cb80(unsigned long, void*, unsigned);
unsigned f_109d130(unsigned long x0, C_109d130_0* x1, void* x2, unsigned p3) {
    unsigned x0_4;
    unsigned long x3 = p3;
    if (sub_109cb20((unsigned)x0, x2, (unsigned)x3) == 3) {
        x0_4 = 1;
        x1->m0 = sub_109cb80(x0, x2, (unsigned)x3)->m0 != 0;
    } else {
        x0_4 = 0;
    }
    return x0_4;
}
}

namespace at_109d480 {
struct C_109d480_0;
struct C_109d480_1;
struct C_109d480_0 {
    unsigned m0;
};
struct C_109d480_1 {
    unsigned m0;
};
unsigned sub_109cb20(unsigned, void*, unsigned);
C_109d480_1* sub_109cb80(unsigned long, void*, unsigned);
unsigned f_109d480(unsigned long x0, C_109d480_0* x1, void* x2, unsigned p3) {
    unsigned x0_4;
    unsigned long x3 = p3;
    if (sub_109cb20((unsigned)x0, x2, (unsigned)x3) == 4) {
        x0_4 = 1;
        x1->m0 = sub_109cb80(x0, x2, (unsigned)x3)->m0;
    } else {
        x0_4 = 0;
    }
    return x0_4;
}
}

namespace at_109d750 {
struct C_109d750_0;
struct C_109d750_1;
struct C_109d750_2;
struct C_109d750_3;
struct C_109d750_0 {
    C_109d750_1* m0;
};
struct C_109d750_1 {
    bool sub_109b810(void*, void*, unsigned long, unsigned long);
};
struct C_109d750_2 {
    char _0[0x8];
};
struct C_109d750_3 {
    char _0[0x8];
};
Pair sub_109c550(unsigned, void*, void*, void*, void*, void*);
bool f_109d750(unsigned long x0, void* x1, void* x2, void* x3) {
    bool x0_2b;
    C_109d750_0 fr18;
    C_109d750_2 fr10;
    C_109d750_3 fr8;
    Pair pr1 = sub_109c550((unsigned)x0, &fr18, &fr10, &fr8, nullptr, x3);
    C_109d750_1* x0_2 = fr18.m0;
    if (x0_2) {
        x0_2b = x0_2->sub_109b810(x1, x2, pairA(pr1), pairB(pr1));
    } else {
        x0_2b = 0;
    }
    return x0_2b;
}
}

namespace at_109d910 {
struct C_109d910;
struct C_109d910_1;
struct C_109d910 {
    void f_109d910() noexcept;
    void* m0;
    void* m8;
    C_109d910_1* m10;
};
struct C_109d910_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_109d910::f_109d910() noexcept {
    C_109d910_1* x0_1;
    void* x1_1;
    x1_1 = m0;
    m0 = nullptr;
    m8 = nullptr;
    if (x1_1) {
        x0_1 = m10;
        auto cw_ = [&]() INLINE {
            *(unsigned*)((char*)this + 8) = 0;
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        x0_1->v3(x1_1);
        cw.on = false;
    }
    m10 = nullptr;
    *(unsigned*)((char*)this + 8) = 0;
}
}

namespace at_109db10 {
struct C_109db10;
struct C_109db10_1;
struct C_109db10 {
    void sub_109de90(unsigned);
    void f_109db10(C_109db10_1* x1);
    void* m0;
    void* m8;
    C_109db10_1* m10;
};
struct C_109db10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_109db10::f_109db10(C_109db10_1* x1) {
    void* x1_1 = m0;
    m0 = nullptr;
    m8 = nullptr;
    if (x1_1) {
        m10->v3(x1_1);
    }
    m10 = x1;
    sub_109de90(2);
}
}

namespace at_109e960 {
struct C_109e960_1;
struct C_109e960_0;
struct C_109e960_2;
struct C_109e960_3;
struct C_109e960_1 {
    unsigned char m0;
};
struct C_109e960_0 {
    unsigned short m0;
    C_109e960_1 m2;
};
struct C_109e960_2 {
    unsigned char m0;
};
struct C_109e960_3 {
    char _0[0x20];
    C_109e960_0* m20;
};
unsigned f_109e960(C_109e960_2* x0, unsigned p1, C_109e960_3* x2) {
    unsigned x10_1;
    unsigned x11_1;
    C_109e960_0* x8_1;
    C_109e960_1* x8_2;
    unsigned x8_3;
    unsigned x9_2;
    x8_1 = x2->m20;
    if (x8_1->m0 != p1) {
        goto L109e9c4;
    }
n1:;
    if ((int)p1 < 1) {
        goto L109e9b4;
    }
n2:;
    x8_2 = &x8_1->m2;
    x9_2 = p1 + 1;
L109e980:;
    x10_1 = x0->m0;
    x11_1 = x8_2->m0;
    if (x10_1 == 0 || x10_1 != x11_1) {
        goto L109e9ac;
    }
n3:;
    x9_2 = x9_2 - 1;
    x0 = x0 + 1;
    x8_2 = x8_2 + 1;
    if ((int)x9_2 > 1) {
        goto L109e980;
    }
    goto L109e9b4;
L109e9ac:;
    x8_3 = x10_1 - x11_1;
    if (x10_1 != x11_1) {
        goto L109e9b8;
    }
L109e9b4:;
    x8_3 = 0;
L109e9b8:;
    return x8_3 == 0;
L109e9c4:;
    return 0;
}
}

namespace at_109f7b0 {
struct C_109f7b0;
struct C_109f7b0_1;
struct C_109f7b0_2;
struct C_109f7b0_3;
struct C_109f7b0_4;
struct C_109f7b0 {
    unsigned f_109f7b0(C_109f7b0_4* x1);
    C_109f7b0_1* m0;
};
struct C_109f7b0_1 {
    unsigned sub_109ce10(void*, void*);
};
struct C_109f7b0_2 {
    void* m0;
    unsigned long m8;
};
struct C_109f7b0_3 {
    unsigned char m0;
    char _1[0x3];
};
struct C_109f7b0_4 {
    void* m0;
    unsigned m8;
};
void sub_109f690(unsigned, void*, void*);
unsigned long lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(unsigned long) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(unsigned long, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt16invalid_argumentD1Ev __asm__("_ZNSt16invalid_argumentD1Ev");
extern char data_16c6cbc;
extern char data_1b50ec0;
unsigned C_109f7b0::f_109f7b0(C_109f7b0_4* x1) {
    C_109f7b0_1* x0_1;
    unsigned long x0_5;
    void* x8_1;
    unsigned long x9_1;
    C_109f7b0_2 fr10;
    unsigned char frc_; C_109f7b0_3& frc = *(C_109f7b0_3*)&frc_;
    x0_1 = m0;
    x8_1 = x1->m0;
    x9_1 = x1->m8;
    fr10.m0 = x8_1;
    fr10.m8 = x9_1;
    if (x0_1->sub_109ce10(&frc, &fr10) >> 0 & 1) {
        return frc.m0;
    }
    x0_5 = lib___cxa_allocate_exception(16);
    fr10.m0 = &data_16c6cbc;
    fr10.m8 = 67;
    {
    auto c8_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(c8_)> c8{c8_, true};
    sub_109f690((unsigned)x0_5, &fr10, x1);
    c8.on = false;
    }
    {
    auto c9_ = [&]() INLINE {
    };
    Guard<decltype(c9_)> c9{c9_, true};
    lib___cxa_throw(x0_5, &data_1b50ec0, &lib__ZNSt16invalid_argumentD1Ev);
    c9.on = false;
    }
}
}

namespace at_109fe70 {
struct C_109fe70 {
    void sub_109ffc0(unsigned long);
    void f_109fe70(unsigned p1);
};
void sub_109fed0(unsigned, unsigned);
void C_109fe70::f_109fe70(unsigned p1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(104);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_109fed0((unsigned)x0_2, p1);
    cw.on = false;
    sub_109ffc0(x0_2);
}
}

}
// family 0x1091540 _ZN3per10at_10915409C_10915409f_1091540Ev
// family 0x1091c20 _ZN3per10at_1091c209f_1091c20EPvPNS0_11C_1091c20_0E
// family 0x109a3a0 _ZN3per10at_109a3a09C_109a3a09f_109a3a0EPvS2_
// family 0x109a3c0 _ZN3per10at_109a3c09C_109a3c09f_109a3c0EPv
// family 0x109a650 _ZN3per10at_109a6509C_109a6509f_109a650EPNS0_11C_109a650_2E
// family 0x109cb20 _ZN3per10at_109cb209C_109cb209f_109cb20EPvj
// family 0x109cda0 _ZN3per10at_109cda09f_109cda0EmPNS0_11C_109cda0_0EPvj
// family 0x109ce10 _ZN3per10at_109ce109f_109ce10EmPvS1_
// family 0x109d130 _ZN3per10at_109d1309f_109d130EmPNS0_11C_109d130_0EPvj
// family 0x109d480 _ZN3per10at_109d4809f_109d480EmPNS0_11C_109d480_0EPvj
// family 0x109d750 _ZN3per10at_109d7509f_109d750EmPvS1_S1_
// family 0x109d910 _ZN3per10at_109d9109C_109d9109f_109d910Ev
// family 0x109db10 _ZN3per10at_109db109C_109db109f_109db10EPNS0_11C_109db10_1E
// family 0x109e960 _ZN3per10at_109e9609f_109e960EPNS0_11C_109e960_2EjPNS0_11C_109e960_3E
// family 0x109f7b0 _ZN3per10at_109f7b09C_109f7b09f_109f7b0EPNS0_11C_109f7b0_4E
// family 0x109fe70 _ZN3per10at_109fe709C_109fe709f_109fe70Ej
