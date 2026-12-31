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
namespace at_f13ec0 {
struct C_f13ec0;
struct C_f13ec0_1;
struct C_f13ec0_2;
struct C_f13ec0 {
    void sub_0f5ada0(void*);
    void sub_0f5b260(unsigned);
    void sub_0f5b2e0();
    void f_f13ec0(C_f13ec0_2* x1, unsigned p2);
};
struct C_f13ec0_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f13ec0_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
void C_f13ec0::f_f13ec0(C_f13ec0_2* x1, unsigned p2) {
    C_f13ec0* x0_2;
    Owner* x19_1;
    C_f13ec0_1 fr8;
    x19_1 = x1->m8;
    fr8.m0 = x1->m0;
    fr8.m8 = x19_1;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr8.m10 = x1->m10;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_0f5ada0(&fr8);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x0_2 = this;
    if (p2 != 0) {
        x0_2->sub_0f5b260(p2);
    } else {
        x0_2->sub_0f5b2e0();
    }
}
}

namespace at_f13fc0 {
struct C_f13fc0_4;
struct C_f13fc0;
struct C_f13fc0_1;
struct C_f13fc0_2;
struct C_f13fc0_3;
struct C_f13fc0_4 {
    void sub_0f5ad20(unsigned);
    void sub_0f5b350(unsigned);
};
struct C_f13fc0 {
    void f_f13fc0(unsigned p1);
    char _0[0x51b0];
    C_f13fc0_4 m51b0;
    char _51b1[0x26ef];
    C_f13fc0_3* m78a0;
    char _78a8[0x10];
    C_f13fc0_1* m78b8;
    char _78c0[0x10];
    C_f13fc0_2* m78d0;
};
struct C_f13fc0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
    char _8[0x1c];
    unsigned char m24;
};
struct C_f13fc0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
    char _8[0x1c];
    unsigned char m24;
};
struct C_f13fc0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
void C_f13fc0::f_f13fc0(unsigned p1) {
    if ((unsigned long)p1 >> 0 & 1) {
        if (m78d0->m24 != 0 || m78a0->m24 != 0) {
            C_f13fc0_1* x0_1 = m78b8;
            x0_1->v4(1);
            C_f13fc0_2* x0_2 = m78d0;
            x0_2->v4(0);
            C_f13fc0_3* x0_3 = m78a0;
            x0_3->v4(0);
            C_f13fc0_1* x0_4 = m78b8;
            x0_4->v24(1.0f);
            m51b0.sub_0f5ad20(1);
            return;
        }
        return;
    }
    C_f13fc0_1* x0_6 = m78b8;
    if (x0_6->m24 != 0 || m78a0->m24 != 0) {
        x0_6->v4(0);
        C_f13fc0_2* x0_7 = m78d0;
        x0_7->v4(1);
        C_f13fc0_3* x0_8 = m78a0;
        x0_8->v4(0);
        C_f13fc0_2* x0_9 = m78d0;
        x0_9->v24(1.0f);
        m51b0.sub_0f5b350(1);
        return;
    }
}
}

namespace at_f15ce0 {
struct C_f15ce0_1;
struct C_f15ce0;
struct C_f15ce0_2;
struct C_f15ce0_1 {
    void sub_0f60690(void*, void*, void*, unsigned, void*);
};
struct C_f15ce0 {
    unsigned f_f15ce0(void* x1, void* x2, void* x3, C_f15ce0_2* x4, void* x5);
    char _0[0x230];
    C_f15ce0_1 m230;
};
struct C_f15ce0_2 {
    unsigned m0;
    unsigned m4;
};
unsigned C_f15ce0::f_f15ce0(void* x1, void* x2, void* x3, C_f15ce0_2* x4, void* x5) {
    C_f15ce0_1* x0_1;
    unsigned x0_2;
    unsigned long x4_1;
    unsigned x8_1;
    unsigned x8_2;
    unsigned x8_3;
    unsigned x9_1;
    x4_1 = x4->m0;
    if ((unsigned)x4_1 == 0) {
        goto Lf15d3c;
    }
n1:;
    x8_1 = x4->m4;
    x0_1 = &m230;
    if (x8_1 == 0) {
        goto Lf15d40;
    }
n2:;
    x0_1->sub_0f60690(x1, x2, x3, x8_1, x5);
    x8_2 = x4->m0;
    if (x8_2 == 0) {
        goto Lf15d44;
    }
n3:;
    x9_1 = x4->m4;
    if (x8_2 == x9_1) {
        goto Lf15d44;
    }
n4:;
    x8_3 = x9_1 - 5;
    if (x8_3 > 5) {
        goto Lf15d44;
    }
n5:;
    x0_2 = 35 >> x8_3 & 1;
    goto Lf15d48;
Lf15d3c:;
    x0_1 = &m230;
Lf15d40:;
    x0_1->sub_0f60690(x1, x2, x3, (unsigned)x4_1, x5);
Lf15d44:;
    x0_2 = 0;
Lf15d48:;
    return x0_2;
}
}

namespace at_f177b0 {
struct C_f177b0_1;
struct C_f177b0;
struct C_f177b0_1 {
    void sub_0f0afa0(unsigned);
};
struct C_f177b0 {
    void f_f177b0(unsigned p1);
    char _0[0x80];
    C_f177b0_1 m80;
};
void C_f177b0::f_f177b0(unsigned p1) {
    if (p1 != 0) {
        m80.sub_0f0afa0(1);
        return;
    }
    m80.sub_0f0afa0(5);
}
}

namespace at_f17b20 {
struct C_f17b20;
struct C_f17b20_2;
struct C_f17b20_1;
struct C_f17b20 {
    void f_f17b20();
    char _0[0x8];
    C_f17b20_1* m8;
};
struct C_f17b20_2 {
    void sub_0f0afa0(unsigned);
};
struct C_f17b20_1 {
    char _0[0x80];
    C_f17b20_2 m80;
};
void C_f17b20::f_f17b20() {
    m8->m80.sub_0f0afa0(1);
}
}

namespace at_f18a30 {
struct C_f18a30;
struct C_f18a30_1;
struct C_f18a30_2;
struct C_f18a30_3;
struct C_f18a30_4;
struct C_f18a30_5;
struct C_f18a30_6;
struct C_f18a30 {
    void f_f18a30();
    char _0[0x7a60];
    C_f18a30_2* m7a60;
    C_f18a30_2* m7a68;
    char _7a70[0x8];
    C_f18a30_1* m7a78;
    C_f18a30_1* m7a80;
};
struct C_f18a30_1 {
    C_f18a30_3* m0;
    C_f18a30_4* m8;
};
struct C_f18a30_2 {
    C_f18a30_5* m0;
    C_f18a30_6* m8;
};
struct C_f18a30_3 {
    void sub_0e59b90();
};
struct C_f18a30_4 {
    void sub_0f19000();
};
struct C_f18a30_5 {
    void sub_0e59b90();
};
struct C_f18a30_6 {
    void sub_0f18fa0();
};
void sub_0f18fa0(void*);
void sub_0f19000(void*);
void C_f18a30::f_f18a30() {
    C_f18a30_1* x21_2;
    C_f18a30_2* x21_4;
    C_f18a30_1* x20_1 = m7a78;
    C_f18a30_1* x21_1 = m7a80;
    if (x20_1 != x21_1) {
        do {
            C_f18a30_3* x0_1 = x20_1->m0;
            if (x0_1) {
                x0_1->sub_0e59b90();
                C_f18a30_4* x0_2 = x20_1->m8;
                x20_1->m0 = nullptr;
                x20_1->m8 = nullptr;
                x0_2->sub_0f19000();
                sub_0f19000(nullptr);
            }
            x20_1 = x20_1 + 1;
        } while (x21_1 != x20_1);
        x20_1 = m7a78;
        C_f18a30_1* x8_1 = m7a80;
        if (x8_1 != x20_1) {
            do {
                x21_2 = x8_1 - 1;
                x8_1[-1].m8->sub_0f19000();
                x8_1 = x21_2;
            } while (x20_1 != x21_2);
        }
    }
    m7a80 = x20_1;
    C_f18a30_2* x20_2 = m7a60;
    C_f18a30_2* x21_3 = m7a68;
    if (x20_2 != x21_3) {
        do {
            C_f18a30_5* x0_5 = x20_2->m0;
            if (x0_5) {
                x0_5->sub_0e59b90();
                C_f18a30_6* x0_6 = x20_2->m8;
                x20_2->m0 = nullptr;
                x20_2->m8 = nullptr;
                x0_6->sub_0f18fa0();
                sub_0f18fa0(nullptr);
            }
            x20_2 = x20_2 + 1;
        } while (x21_3 != x20_2);
        x20_2 = m7a60;
        C_f18a30_2* x8_2 = m7a68;
        if (x8_2 != x20_2) {
            do {
                x21_4 = x8_2 - 1;
                x8_2[-1].m8->sub_0f18fa0();
                x8_2 = x21_4;
            } while (x20_2 != x21_4);
        }
    }
    m7a68 = x20_2;
}
}

namespace at_f1a3e0 {
struct C_f1a3e0;
struct C_f1a3e0_1;
struct C_f1a3e0_2;
struct C_f1a3e0_3;
struct C_f1a3e0_4;
struct C_f1a3e0_5;
struct C_f1a3e0_6;
struct C_f1a3e0 {
    void f_f1a3e0();
    char _0[0x8];
    C_f1a3e0_1* m8;
    C_f1a3e0_1* m10;
    char _18[0x8];
    void* m20;
    C_f1a3e0_3* m28;
    void* m30;
    C_f1a3e0_4* m38;
    void* m40;
    C_f1a3e0_5* m48;
    void* m50;
    C_f1a3e0_6* m58;
};
struct C_f1a3e0_1 {
    void* m0;
    C_f1a3e0_2* m8;
};
struct C_f1a3e0_2 {
    void sub_0f064e0();
};
struct C_f1a3e0_3 {
    void sub_0f064e0();
};
struct C_f1a3e0_4 {
    void sub_0f064e0();
};
struct C_f1a3e0_5 {
    void sub_0f064e0();
};
struct C_f1a3e0_6 {
    void sub_0f064e0();
};
void sub_0f064e0(void*);
LOCAL void C_f1a3e0::f_f1a3e0() {
    C_f1a3e0_1* x21_2;
    C_f1a3e0_1* x20_1 = m8;
    C_f1a3e0_1* x21_1 = m10;
    if (x20_1 != x21_1) {
        do {
            x20_1->m0 = nullptr;
            C_f1a3e0_2* x0_1 = x20_1->m8;
            x20_1->m8 = nullptr;
            x20_1 = x20_1 + 1;
            x0_1->sub_0f064e0();
            sub_0f064e0(nullptr);
        } while (x20_1 != x21_1);
        x20_1 = m8;
        C_f1a3e0_1* x8_1 = m10;
        if (x8_1 != x20_1) {
            do {
                x21_2 = x8_1 - 1;
                x8_1[-1].m8->sub_0f064e0();
                x8_1 = x21_2;
            } while (x20_1 != x21_2);
        }
    }
    m10 = x20_1;
    m20 = nullptr;
    C_f1a3e0_3* x0_4 = m28;
    m28 = nullptr;
    x0_4->sub_0f064e0();
    sub_0f064e0(nullptr);
    m30 = nullptr;
    C_f1a3e0_4* x0_6 = m38;
    m38 = nullptr;
    x0_6->sub_0f064e0();
    sub_0f064e0(nullptr);
    m40 = nullptr;
    C_f1a3e0_5* x0_8 = m48;
    m48 = nullptr;
    x0_8->sub_0f064e0();
    sub_0f064e0(nullptr);
    m50 = nullptr;
    C_f1a3e0_6* x0_10 = m58;
    m58 = nullptr;
    x0_10->sub_0f064e0();
    sub_0f064e0(nullptr);
}
}

}
// family 0x0f13ec0 _ZN3per9at_f13ec08C_f13ec08f_f13ec0EPNS0_10C_f13ec0_2Ej
// family 0x0f13fc0 _ZN3per9at_f13fc08C_f13fc08f_f13fc0Ej
// family 0x0f15ce0 _ZN3per9at_f15ce08C_f15ce08f_f15ce0EPvS2_S2_PNS0_10C_f15ce0_2ES2_
// family 0x0f177b0 _ZN3per9at_f177b08C_f177b08f_f177b0Ej
// family 0x0f17b20 _ZN3per9at_f17b208C_f17b208f_f17b20Ev
// family 0x0f18a30 _ZN3per9at_f18a308C_f18a308f_f18a30Ev
// family 0x0f1a3e0 _ZN3per9at_f1a3e08C_f1a3e08f_f1a3e0Ev
