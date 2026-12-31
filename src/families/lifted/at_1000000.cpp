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
namespace at_1007380 {
struct C_1007380;
struct C_1007380_1;
struct C_1007380_2;
struct C_1007380 {
    void f_1007380() noexcept;
    C_1007380_1* m0;
    C_1007380_1* m8;
};
struct C_1007380_1 {
    C_1007380_2* m0;
};
struct C_1007380_2 {
    void sub_0fee220();
    void sub_1007410() noexcept;
};
void C_1007380::f_1007380() noexcept {
    C_1007380_1* x21_1 = m0;
    if (x21_1) {
        C_1007380_1* x22_1 = m8;
        while (x22_1 != x21_1) {
            x22_1 = (C_1007380_1*)((char*)x22_1 - 8);
            C_1007380_2* x20_1 = x22_1->m0;
            x22_1->m0 = nullptr;
            if (x20_1) {
                x20_1->sub_1007410();
                x20_1->sub_0fee220();
            }
        }
        C_1007380_1* x0_3 = m0;
        m8 = x21_1;
        ::operator delete(x0_3);
        return;
    }
}
}

namespace at_1008a10 {
struct C_1008a10;
struct C_1008a10_1;
struct C_1008a10 {
    void f_1008a10() noexcept;
    void* m0;
    void* m8;
    void* m10;
};
struct C_1008a10_1 {
    void sub_0fee220();
    void sub_1007410() noexcept;
};
void C_1008a10::f_1008a10() noexcept {
    void* x21_1 = m8;
    do {
        void* x8_1 = m10;
        if (x8_1 == x21_1) {
            break;
        }
        m10 = ((char*)x8_1 - 8);
        C_1008a10_1* x20_1 = *(C_1008a10_1**)((char*)x8_1 - 8);
        *(C_1008a10_1**)((char*)x8_1 - 8) = nullptr;
        if (x20_1) {
            x20_1->sub_1007410();
            x20_1->sub_0fee220();
            continue;
        }
    } while (1);
    void* x0_1 = m0;
    if (!x0_1) {
        return;
    }
    ::operator delete(x0_1);
}
}

namespace at_100f660 {
struct C_100f660;
struct C_100f660_1;
struct C_100f660 {
    void f_100f660();
    C_100f660_1* m0;
    C_100f660_1* m8;
};
struct C_100f660_1 {
    char _0[0x8];
    Owner* m8;
};
void C_100f660::f_100f660() {
    C_100f660_1* x21_1 = m0;
    C_100f660_1* x8_1 = m8;
    if (x8_1 != x21_1) {
        Owner* x20_1 = x8_1[-1].m8;
        C_100f660_1* x22_1 = x8_1 - 1;
        do {
            if (x20_1) {
                x20_1->__release_shared();
            }
            if (x22_1 == x21_1) {
                break;
            }
            x20_1 = x22_1[-1].m8;
            x22_1 = x22_1 - 1;
        } while (1);
    }
    m8 = x21_1;
}
}

namespace at_100f710 {
struct C_100f710 {
    unsigned long f_100f710();
    char _0[0x8];
    unsigned long m8;
    unsigned long m10;
};
unsigned long C_100f710::f_100f710() {
    return m10 - m8 >> 4;
}
}

namespace at_100f720 {
struct C_100f720;
struct C_100f720_1;
struct C_100f720_2;
struct C_100f720 {
    C_100f720_1 f_100f720(unsigned p1);
    char _0[0x8];
    unsigned long m8;
};
struct C_100f720_1 {
    C_100f720_1() {}
    C_100f720_1(const C_100f720_1&);
    void* m0;
    Owner* m8;
};
struct C_100f720_2 {
    void* m0;
    Owner* m8;
};
C_100f720_1 C_100f720::f_100f720(unsigned p1) {
    C_100f720_1 result;
    C_100f720_2* x9_2 = (C_100f720_2*)(m8 + ((long)(int)p1 << 4));
    Owner* x9_3 = x9_2->m8;
    result.m0 = x9_2->m0;
    result.m8 = x9_3;
    if (x9_3) {
        x9_3->__add_shared();
    }
    return result;
}
}

namespace at_100f780 {
struct C_100f780;
struct C_100f780_1;
struct C_100f780_2;
struct C_100f780 {
    void f_100f780(void* x1);
    char _0[0x8];
    C_100f780_2* m8;
    C_100f780_2* m10;
};
struct C_100f780_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*);
};
struct C_100f780_2 {
    C_100f780_1* m0;
    Owner* m8;
};
void C_100f780::f_100f780(void* x1) {
    C_100f780_1* x0_3;
    Owner* x19_1;
    C_100f780_2* x21_1;
    C_100f780_2* x22_1;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x21_1 = m8;
    x22_1 = m10;
    while (x21_1 != x22_1) {
        x0_3 = x21_1->m0;
        x19_1 = x21_1->m8;
        if (x19_1) {
            x19_1->__add_shared();
        }
        cw.on = true;
        x0_3->v4(x1);
        cw.on = false;
        if (x19_1) {
            x19_1->__release_shared();
        }
        x21_1 = x21_1 + 1;
    }
}
}

namespace at_100fbf0 {
struct C_100fbf0;
struct C_100fbf0_1;
struct C_100fbf0_2;
struct C_100fbf0 {
    void f_100fbf0(C_100fbf0_2* x1);
    char _0[0x20];
    C_100fbf0_1* m20;
    C_100fbf0_1* m28;
};
struct C_100fbf0_1 {
    void* m0;
    Owner* m8;
};
struct C_100fbf0_2 {
    void* m0;
};
void C_100fbf0::f_100fbf0(C_100fbf0_2* x1) {
    void* x10_1;
    Owner* x20_1;
    Owner* x20_2;
    C_100fbf0_1* x21_1;
    C_100fbf0_1* x22_1;
    C_100fbf0_1* x23_1;
    void* x8_1;
    void* x8_2;
    C_100fbf0_1* x9_2;
    Owner* x9_3;
    x22_1 = m20;
    x21_1 = m28;
    if (x21_1 != x22_1) {
        goto L100fc24;
    }
L100fc10:;
    return;
L100fc24:;
    x8_1 = x1->m0;
    if (x22_1->m0 == x8_1) {
        goto L100fc54;
    }
n2:;
    x9_2 = x22_1 + 1;
L100fc3c:;
    if (x21_1 == x9_2) {
        goto L100fc10;
    }
n3:;
    x10_1 = x9_2->m0;
    x9_2 = x9_2 + 1;
    if (x10_1 != x8_1) {
        goto L100fc3c;
    }
n4:;
    x22_1 = x9_2 - 1;
L100fc54:;
    if (x22_1 == x21_1) {
        goto L100fc10;
    }
n5:;
    x23_1 = x22_1 + 1;
    if (x23_1 == x21_1) {
        goto L100fcd0;
    }
L100fc68:;
    x8_2 = x23_1->m0;
    x9_3 = x23_1->m8;
    x23_1->m0 = nullptr;
    x23_1->m8 = nullptr;
    x20_1 = x22_1->m8;
    x22_1->m0 = x8_2;
    x22_1->m8 = x9_3;
    if (x20_1) {
        goto L100fcac;
    }
L100fc94:;
    x23_1 = x23_1 + 1;
    x22_1 = x22_1 + 1;
    if (x23_1 != x21_1) {
        goto L100fc68;
    }
n9:;
    x21_1 = m28;
    goto L100fcc8;
L100fcac:;
    x20_1->__release_shared();
    goto L100fc94;
L100fcc8:;
    if (x21_1 == x22_1) {
        goto L100fd10;
    }
L100fcd0:;
    x20_2 = x21_1[-1].m8;
    x21_1 = x21_1 - 1;
    if (!x20_2) {
        goto L100fcc8;
    }
n12:;
    x20_2->__release_shared();
    goto L100fcc8;
L100fd10:;
    m28 = x22_1;
    goto L100fc10;
}
}

namespace at_100fd20 {
struct C_100fd20;
struct C_100fd20_1;
struct C_100fd20_2;
struct C_100fd20 {
    void f_100fd20();
    char _0[0x20];
    C_100fd20_2* m20;
    C_100fd20_2* m28;
};
struct C_100fd20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_100fd20_2 {
    char _0[0x8];
    C_100fd20_1* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_100fd20::f_100fd20() {
    C_100fd20_1* x20_1;
    C_100fd20_2* x21_1;
    C_100fd20_2* x22_1;
    x21_1 = m20;
    x22_1 = m28;
L100fd38:;
    if (x22_1 == x21_1) {
        goto L100fd84;
    }
L100fd40:;
    x20_1 = x22_1[-1].m8;
    x22_1 = x22_1 - 1;
    if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L100fd38;
    }
n3:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    if (x22_1 != x21_1) {
        goto L100fd40;
    }
L100fd84:;
    m28 = x21_1;
}
}

namespace at_100fda0 {
struct C_100fda0;
struct C_100fda0_1;
struct C_100fda0_2;
struct C_100fda0_3;
struct C_100fda0_4;
struct C_100fda0 {
    C_100fda0_4 f_100fda0(unsigned p1);
    char _0[0x20];
    C_100fda0_3* m20;
    C_100fda0_3* m28;
};
struct C_100fda0_1 {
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
    virtual unsigned v15();
};
struct C_100fda0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_100fda0_3 {
    C_100fda0_1* m0;
    C_100fda0_2* m8;
};
struct C_100fda0_4 {
    C_100fda0_4() {}
    C_100fda0_4(const C_100fda0_4&);
    C_100fda0_1* m0;
    C_100fda0_2* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
C_100fda0_4 C_100fda0::f_100fda0(unsigned p1) {
    C_100fda0_1* x0_1;
    unsigned x0_2;
    C_100fda0_2* x22_1;
    C_100fda0_3* x24_1;
    C_100fda0_3* x25_1;
    C_100fda0_2* x8_7;
    C_100fda0_4 result;
    auto cw_ = [&]() INLINE {
        if (x22_1) {
            ((Owner*)x22_1)->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x24_1 = m20;
    x25_1 = m28;
    if (x24_1 == x25_1) {
        goto L100fe68;
    }
L100fdd0:;
    x0_1 = x24_1->m0;
    x22_1 = x24_1->m8;
    if (!x22_1) {
        goto L100fdec;
    }
n2:;
    ((Owner*)x22_1)->__add_shared();
L100fdec:;
    cw.on = true;
    x0_2 = x0_1->v15();
    cw.on = false;
    if (x22_1 && !__atomic_fetch_sub((unsigned long*)((char*)x22_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L100fe84;
    }
L100fe18:;
    if (x0_2 == p1) {
        goto L100fe30;
    }
L100fe20:;
    x24_1 = x24_1 + 1;
    if (x24_1 != x25_1) {
        goto L100fdd0;
    }
n6:;
    x24_1 = x25_1;
L100fe30:;
    if (m28 == x24_1) {
        goto L100fe68;
    }
n7:;
    result.m0 = x24_1->m0;
    x8_7 = x24_1->m8;
    result.m8 = x8_7;
    if (!x8_7) {
        goto L100fe6c;
    }
n8:;
    ((Owner*)x8_7)->__add_weak();
    goto L100fe6c;
L100fe68:;
    result.m0 = nullptr;
    result.m8 = nullptr;
L100fe6c:;
    return result;
L100fe84:;
    x22_1->v2();
    ((Owner*)x22_1)->__release_weak();
    if (x0_2 != p1) {
        goto L100fe20;
    }
    goto L100fe30;
}
}

namespace at_100fef0 {
struct C_100fef0;
struct C_100fef0_1;
struct C_100fef0_2;
struct C_100fef0 {
    C_100fef0_1 f_100fef0(unsigned p1);
    char _0[0x20];
    unsigned long m20;
};
struct C_100fef0_1 {
    C_100fef0_1() {}
    C_100fef0_1(const C_100fef0_1&);
    void* m0;
    Owner* m8;
};
struct C_100fef0_2 {
    void* m0;
    Owner* m8;
};
C_100fef0_1 C_100fef0::f_100fef0(unsigned p1) {
    C_100fef0_1 result;
    C_100fef0_2* x9_2 = (C_100fef0_2*)(m20 + ((unsigned long)p1 << 4));
    Owner* x9_3 = x9_2->m8;
    result.m0 = x9_2->m0;
    result.m8 = x9_3;
    if (x9_3) {
        x9_3->__add_weak();
    }
    return result;
}
}

namespace at_100ff20 {
struct C_100ff20 {
    unsigned long f_100ff20();
    char _0[0x20];
    unsigned long m20;
    unsigned long m28;
};
unsigned long C_100ff20::f_100ff20() {
    return m28 - m20 >> 4;
}
}

namespace at_100ff30 {
struct C_100ff30;
struct C_100ff30_1;
struct C_100ff30_2;
struct C_100ff30_3;
struct C_100ff30 {
    void f_100ff30(C_100ff30_2* x1);
    char _0[0x40];
    void* m40;
    C_100ff30_1* m48;
};
struct TC_100ff30_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_100ff30_1 {
    C_100ff30_3* m0;
};
struct C_100ff30_2 {
    void* m0;
    C_100ff30_1* m8;
};
struct C_100ff30_3 {
    char _0[0x10];
    void* m10;
};
void C_100ff30::f_100ff30(C_100ff30_2* x1) {
    void* x9_2;
    C_100ff30_1* x21_1 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x21_1 && !__atomic_fetch_sub((unsigned long*)((char*)x21_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        void* x8_5 = x21_1->m0->m10;
        ((void (*)(unsigned long))x8_5)((unsigned long)x21_1);
        ((Owner*)x21_1)->__release_weak();
        x9_2 = x1->m0;
    } else {
        x9_2 = x1->m0;
    }
    C_100ff30_1* x8_2 = x1->m8;
    if (x8_2) {
        ((Owner*)x8_2)->__add_shared();
    }
    C_100ff30_1* x20_2 = m48;
    m40 = x9_2;
    m48 = x8_2;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    ((TC_100ff30_1*)x20_2)->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

}
// family 0x1007380 _ZN3per10at_10073809C_10073809f_1007380Ev
// family 0x1008a10 _ZN3per10at_1008a109C_1008a109f_1008a10Ev
// family 0x100f660 _ZN3per10at_100f6609C_100f6609f_100f660Ev
// family 0x100f710 _ZN3per10at_100f7109C_100f7109f_100f710Ev
// family 0x100f720 _ZN3per10at_100f7209C_100f7209f_100f720Ej
// family 0x100f780 _ZN3per10at_100f7809C_100f7809f_100f780EPv
// family 0x100fbf0 _ZN3per10at_100fbf09C_100fbf09f_100fbf0EPNS0_11C_100fbf0_2E
// family 0x100fd20 _ZN3per10at_100fd209C_100fd209f_100fd20Ev
// family 0x100fda0 _ZN3per10at_100fda09C_100fda09f_100fda0Ej
// family 0x100fef0 _ZN3per10at_100fef09C_100fef09f_100fef0Ej
// family 0x100ff20 _ZN3per10at_100ff209C_100ff209f_100ff20Ev
// family 0x100ff30 _ZN3per10at_100ff309C_100ff309f_100ff30EPNS0_11C_100ff30_2E
