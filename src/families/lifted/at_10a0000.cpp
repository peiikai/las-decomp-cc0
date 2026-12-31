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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_10a02c0 {
struct C_10a02c0;
struct C_10a02c0_2;
struct C_10a02c0_1;
struct C_10a02c0 {
    void f_10a02c0();
    char _0[0x18];
    C_10a02c0_1* m18;
};
struct C_10a02c0_2 {
    void sub_10a0110();
};
struct C_10a02c0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x18];
    unsigned m28;
    char _2c[0xc];
    void* m38;
    char _40[0x10];
    C_10a02c0_2 m50;
};
void C_10a02c0::f_10a02c0() {
    C_10a02c0_1* x19_1 = m18;
    if (x19_1) {
        x19_1->m50.sub_10a0110();
        void* x0_2 = x19_1->m38;
        x19_1->m38 = nullptr;
        if (x0_2) {
            delete[] (char*)x0_2;
        }
        Owner* x0_3 = x19_1->m8;
        x19_1->m28 = 0;
        if (x0_3) {
            x0_3->__release_weak();
        }
        ::operator delete(x19_1);
        return;
    }
}
}

namespace at_10a0ba0 {
struct C_10a0ba0;
struct C_10a0ba0_1;
struct C_10a0ba0_2;
struct C_10a0ba0 {
    void sub_10a0c00();
    void f_10a0ba0(C_10a0ba0_2* x1, C_10a0ba0_1* x2);
    void* m0;
    Owner* m8;
    C_10a0ba0_1* m10;
};
struct C_10a0ba0_1 {
    unsigned m0;
};
struct C_10a0ba0_2 {
    void* m0;
    Owner* m8;
};
void C_10a0ba0::f_10a0ba0(C_10a0ba0_2* x1, C_10a0ba0_1* x2) {
    m0 = x1->m0;
    Owner* x8_2 = x1->m8;
    m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    m10 = x2;
    if (!x2 || !x1->m0 || x2->m0 != 1313426516) {
        sub_10a0c00();
        return;
    }
}
}

namespace at_10a0c60 {
struct C_10a0c60;
struct C_10a0c60_1;
struct C_10a0c60 {
    void* f_10a0c60(C_10a0c60_1* x1);
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_10a0c60_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
void* C_10a0c60::f_10a0c60(C_10a0c60_1* x1) {
    void* x9_1 = x1->m0;
    Owner* x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    Owner* x21_1 = m8;
    m0 = x9_1;
    m8 = x8_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    m10 = x1->m10;
    return this;
}
}

namespace at_10a1040 {
struct C_10a1040;
struct C_10a1040_1;
struct C_10a1040_2;
struct C_10a1040 {
    void sub_108be80();
    void f_10a1040(C_10a1040_1* x1, unsigned p2);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_10a1040_1 {
    void* m0;
    Owner* m8;
    C_10a1040_2* m10;
};
struct C_10a1040_2 {
    char _0[0x28];
    unsigned long m28;
};
void C_10a1040::f_10a1040(C_10a1040_1* x1, unsigned p2) {
    unsigned long x9_2 = (unsigned long)((unsigned long)((char*)x1->m10->m28 + (long)(int)p2 * 56));
    void* x8_3 = x1->m0;
    Owner* x10_1 = x1->m8;
    m0 = x8_3;
    m8 = x10_1;
    if (x10_1) {
        x10_1->__add_shared();
    }
    m10 = x9_2;
    if (x8_3) {
        return;
    }
    sub_108be80();
}
}

namespace at_10a1080 {
struct C_10a1080;
struct C_10a1080_1;
struct C_10a1080_2;
struct C_10a1080 {
    void f_10a1080() noexcept;
    void* m0;
    C_10a1080_1* m8;
};
struct C_10a1080_1 {
    void sub_010dcd0() noexcept;
};
struct C_10a1080_2 {
    void sub_10a10e0();
    void* m0;
    C_10a1080_1* m8;
};
void sub_010dcd0(void*) noexcept;
void C_10a1080::f_10a1080() noexcept {
    C_10a1080_1* x0_2;
    void* x8_1;
    C_10a1080_1* x9_1;
    C_10a1080_2 fr0;
    m0 = nullptr;
    m8 = nullptr;
    auto cw_ = [&]() INLINE {
        m8->sub_010dcd0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    fr0.sub_10a10e0();
    cw.on = false;
    x8_1 = fr0.m0;
    x9_1 = fr0.m8;
    x0_2 = m8;
    m0 = x8_1;
    m8 = x9_1;
    x0_2->sub_010dcd0();
    sub_010dcd0(nullptr);
}
}

namespace at_10a10e0 {
struct C_10a10e0;
struct C_10a10e0_2;
struct C_10a10e0_1;
struct C_10a10e0 {
    void f_10a10e0();
    void* m0;
    C_10a10e0_1* m8;
};
struct C_10a10e0_2 {
    void sub_10a11b0();
    void* m0;
};
struct C_10a10e0_1 {
    void sub_010dcd0();
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_10a10e0_2 m20;
    C_10a10e0_1* m28;
};
C_10a10e0_1* lib_operator_new(unsigned long) __asm__("operator new");
extern char data_1c4c948;
LOCAL void C_10a10e0::f_10a10e0() {
    C_10a10e0_1* x0_2;
    C_10a10e0_1* x0_4;
    x0_2 = (C_10a10e0_1*)::operator new(464);
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m0 = &data_1c4c948;
    x0_2->m20.sub_10a11b0();
    x0_4 = x0_2->m28;
    m0 = &x0_2->m20;
    m8 = x0_2;
    if (!x0_4) {
        goto L10a1170;
    }
n1:;
    if ((unsigned long)x0_4->m8 != 0xfffffffffffffffful) {
        goto L10a119c;
    }
n2:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20.m0 = &x0_2->m20;
    x0_2->m28 = x0_2;
    ((Owner*)x0_4)->__release_weak();
    goto L10a1194;
L10a1170:;
    ((Owner*)x0_2)->__add_shared();
    ((Owner*)x0_2)->__add_weak();
    x0_2->m20.m0 = &x0_2->m20;
    x0_2->m28 = x0_2;
L10a1194:;
    x0_2->sub_010dcd0();
L10a119c:;
}
}

namespace at_10a1510 {
struct C_10a1510;
struct C_10a1510_6;
struct C_10a1510_1;
struct C_10a1510_2;
struct C_10a1510_3;
struct C_10a1510_4;
struct C_10a1510_5;
struct C_10a1510 {
    void f_10a1510();
    C_10a1510_2* m0;
    C_10a1510_1* m8;
    void* m10;
};
struct C_10a1510_6 {
};
struct C_10a1510_1 {
    C_10a1510_4* m0;
    C_10a1510_1* m8;
    char _10[0x10];
    C_10a1510_6 m20;
    char _21[0x1f];
    C_10a1510_5* m40;
};
struct C_10a1510_2 {
    char _0[0x8];
    C_10a1510_3* m8;
};
struct C_10a1510_3 {
    C_10a1510_4* m0;
};
struct C_10a1510_4 {
    char _0[0x8];
    C_10a1510_3* m8;
};
struct C_10a1510_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void C_10a1510::f_10a1510() {
    C_10a1510_1* x21_1;
    if (m10) {
        C_10a1510_2* x8_2 = m0;
        C_10a1510_1* x20_1 = m8;
        x20_1->m0->m8 = x8_2->m8;
        x8_2->m8->m0 = x20_1->m0;
        m10 = nullptr;
        if ((void*)x20_1 != (void*)this) {
            do {
                C_10a1510_5* x0_1p = x20_1->m40;
                x21_1 = x20_1->m8;
                if ((void*)&x20_1->m20 == (void*)x0_1p) {
                    x0_1p->v4();
                } else {
                    if (x0_1p) {
                        x0_1p->v5();
                    }
                }
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while ((void*)x21_1 != (void*)this);
        }
    }
}
}

namespace at_10a1a10 {
struct C_10a1a10_0;
struct C_10a1a10_1;
struct C_10a1a10_0 {
    C_10a1a10_0* m0;
    char _8[0x10];
    C_10a1a10_1* m18;
};
struct C_10a1a10_1 {
    void sub_010dcd0();
};
void f_10a1a10(C_10a1a10_0* x0) {
    C_10a1a10_0* x20_1;
    if (x0) {
        C_10a1a10_0* x19_1 = x0;
        do {
            x20_1 = x19_1->m0;
            x19_1->m18->sub_010dcd0();
            ::operator delete(x19_1);
            x19_1 = x20_1;
        } while (x20_1);
    }
}
}

namespace at_10a1a50 {
struct C_10a1a50_1;
struct C_10a1a50_0;
struct C_10a1a50_1 {
    void sub_10a1ae0();
};
struct C_10a1a50_0 {
    C_10a1a50_0* m0;
    char _8[0x10];
    Owner* m18;
    char _20[0x10];
    C_10a1a50_1 m30;
};
void f_10a1a50(C_10a1a50_0* x0) {
    if (x0) {
        C_10a1a50_0* x19_1 = x0;
        do {
            C_10a1a50_0* x20_1 = x19_1;
            x19_1 = x19_1->m0;
            x20_1->m30.sub_10a1ae0();
            Owner* x21_1 = x20_1->m18;
            if (x21_1) {
                x21_1->__release_shared();
            }
            ::operator delete(x20_1);
        } while (x19_1);
    }
}
}

namespace at_10a1be0 {
struct C_10a1be0;
struct C_10a1be0_1;
struct C_10a1be0_2;
struct C_10a1be0 {
    void sub_10a1cc0(void*);
    void f_10a1be0(C_10a1be0_2* x1);
};
struct C_10a1be0_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_10a1be0_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
void C_10a1be0::f_10a1be0(C_10a1be0_2* x1) {
    Owner* x19_1;
    Owner* x8_2;
    C_10a1be0_1 fr8;
    fr8.m0 = x1->m0;
    x8_2 = x1->m8;
    fr8.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    fr8.m10 = x1->m10;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr8.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_10a1cc0(&fr8);
    c4.on = false;
    }
    x19_1 = fr8.m8;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_10a1ee0 {
struct C_10a1ee0_4;
struct C_10a1ee0_5;
struct C_10a1ee0;
struct C_10a1ee0_1;
struct C_10a1ee0_2;
struct C_10a1ee0_3;
struct C_10a1ee0_4 {
    void sub_10a7850();
};
struct C_10a1ee0_5 {
    void sub_10a1510();
};
struct C_10a1ee0 {
    void f_10a1ee0();
    char _0[0x28];
    C_10a1ee0_4 m28;
    char _29[0x37];
    void* m60;
    char _68[0x10];
    C_10a1ee0_1* m78;
    unsigned m80;
    char _84[0x74];
    C_10a1ee0_5 mf8;
};
struct C_10a1ee0_1 {
    C_10a1ee0_2* m0;
    unsigned m8;
    char _c[0xc];
    C_10a1ee0_3* m18;
    unsigned m20;
    char _24[0xc];
    void* m30;
    char _38[0x8];
    unsigned char m40;
    char _41[0x7];
};
struct C_10a1ee0_2 {
    void* m0;
    void* m8;
    char _10[0x8];
};
struct C_10a1ee0_3 {
    void* m0;
    void* m8;
    char _10[0x8];
};
void C_10a1ee0::f_10a1ee0() {
    if (m60) {
        m28.sub_10a7850();
        if (m80 != 0) {
            C_10a1ee0_1* x8_3 = m78;
            do {
                unsigned x11_3 = x8_3->m8;
                x8_3->m30 = nullptr;
                x8_3->m40 = 0;
                if (x11_3 != 0) {
                    C_10a1ee0_2* x11_1 = x8_3->m0;
                    do {
                        x11_1->m0 = nullptr;
                        x11_1->m8 = nullptr;
                        x11_1 = x11_1 + 1;
                    } while ((unsigned long)x11_1 != (unsigned long)((char*)x8_3->m0 + (long)(int)x8_3->m8 * 24));
                }
                if (x8_3->m20 != 0) {
                    C_10a1ee0_3* x11_2 = x8_3->m18;
                    do {
                        x11_2->m0 = nullptr;
                        x11_2->m8 = nullptr;
                        x11_2 = x11_2 + 1;
                    } while ((unsigned long)x11_2 != (unsigned long)((char*)x8_3->m18 + (long)(int)x8_3->m20 * 24));
                }
                x8_3 = x8_3 + 1;
            } while ((unsigned long)x8_3 != (unsigned long)((char*)m78 + (long)(int)m80 * 72));
        }
        mf8.sub_10a1510();
        return;
    }
}
}

namespace at_10a2980 {
struct C_10a2980_6;
struct C_10a2980;
struct C_10a2980_1;
struct C_10a2980_2;
struct C_10a2980_3;
struct C_10a2980_7;
struct C_10a2980_4;
struct C_10a2980_8;
struct C_10a2980_5;
struct C_10a2980_6 {
    void sub_10a50d0(void*);
};
struct C_10a2980 {
    void f_10a2980(C_10a2980_5* x1);
    char _0[0x40];
    C_10a2980_6 m40;
};
struct C_10a2980_1 {
    virtual void v0();
    virtual void v1();
    virtual C_10a2980_2* v2(void*);
    virtual void v3(void*);
};
struct C_10a2980_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_10a2980_3 {
    void sub_010dcd0() noexcept;
};
struct C_10a2980_7 {
};
struct C_10a2980_4 {
    void* m0;
    C_10a2980_3* m8;
    C_10a2980_7 m10;
    char _11[0x1f];
    C_10a2980_2* m30;
    char _38[0x8];
};
struct C_10a2980_8 {
};
struct C_10a2980_5 {
    void* m0;
    C_10a2980_3* m8;
    C_10a2980_8 m10;
    char _11[0x1f];
    C_10a2980_1* m30;
};
void C_10a2980::f_10a2980(C_10a2980_5* x1) {
    C_10a2980_1* x0_1;
    C_10a2980_2* x0_3p;
    C_10a2980_2* x0_5;
    C_10a2980_3* x8_2;
    C_10a2980_4 fr0;
    fr0.m0 = x1->m0;
    x8_2 = x1->m8;
    fr0.m8 = x8_2;
    if (x8_2) {
        ((Owner*)x8_2)->__add_shared();
    }
    x0_1 = x1->m30;
    {
    auto c01_ = [&]() INLINE {
        fr0.m8->sub_010dcd0();
    };
    Guard<decltype(c01_)> c01{c01_, true};
    if (x0_1) {
        if ((void*)&x1->m10 == (void*)x0_1) {
            fr0.m30 = (C_10a2980_2*)&fr0.m10;
            x0_1->v3(&fr0.m10);
        } else {
            x0_5 = x0_1->v2(x1);
            fr0.m30 = x0_5;
        }
    } else {
        fr0.m30 = nullptr;
    }
    {
    auto c14_ = [&]() INLINE {
        C_10a2980_2* x0_9pe = fr0.m30;
        if ((void*)&fr0.m10 == (void*)x0_9pe) {
            x0_9pe->v4();
        } else {
            if (x0_9pe) {
                x0_9pe->v5();
            }
        }
    };
    Guard<decltype(c14_)> c14{c14_, true};
    m40.sub_10a50d0(&fr0);
    c14.on = false;
    }
    c01.on = false;
    }
    x0_3p = fr0.m30;
    if ((void*)&fr0.m10 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
    fr0.m8->sub_010dcd0();
}
}

namespace at_10a3130 {
struct C_10a3130_3;
struct C_10a3130;
struct C_10a3130_1;
struct C_10a3130_4;
struct C_10a3130_2;
struct C_10a3130_3 {
};
struct C_10a3130 {
    void f_10a3130(C_10a3130_2* x1);
    C_10a3130* m0;
    C_10a3130* m8;
    unsigned long m10;
    char _18[0x8];
    C_10a3130_3 m20;
    char _21[0x1f];
    void* m40;
};
struct C_10a3130_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_10a3130_4 {
};
struct C_10a3130_2 {
    unsigned long m0;
    char _8[0x8];
    C_10a3130_4 m10;
    char _11[0x1f];
    C_10a3130_1* m30;
};
void C_10a3130::f_10a3130(C_10a3130_2* x1) {
    C_10a3130* x0_2;
    C_10a3130_1* x0_3;
    void* x0_4;
    C_10a3130* x8_5;
    unsigned long x8_7;
    x0_2 = (C_10a3130*)::operator new(80);
    x0_2->m0 = nullptr;
    x0_2->m10 = x1->m0;
    x0_3 = x1->m30;
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            {
            auto c10_ = [&]() INLINE {
                ::operator delete(x0_2);
            };
            Guard<decltype(c10_)> c10{c10_, true};
            x0_3->v3(&x0_2->m20);
            c10.on = false;
            }
        } else {
            {
            auto c11_ = [&]() INLINE {
                ::operator delete(x0_2);
            };
            Guard<decltype(c11_)> c11{c11_, true};
            x0_4 = x0_3->v2();
            c11.on = false;
            }
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    x8_5 = m0;
    x0_2->m0 = x8_5;
    x0_2->m8 = this;
    x8_5->m8 = x0_2;
    x8_7 = m10 + 1;
    m0 = x0_2;
    m10 = x8_7;
}
}

namespace at_10a42c0 {
struct C_10a42c0_2;
struct C_10a42c0;
struct C_10a42c0_1;
struct C_10a42c0_2 {
};
struct C_10a42c0 {
    void sub_10a4c70();
    void* f_10a42c0();
    char _0[0x20];
    C_10a42c0_2 m20;
    char _21[0x1f];
    C_10a42c0_1* m40;
};
struct C_10a42c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
void* C_10a42c0::f_10a42c0() {
    sub_10a4c70();
    C_10a42c0_1* x0_1p = m40;
    m40 = nullptr;
    if ((void*)&m20 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    return this;
}
}

namespace at_10a4360 {
struct C_10a4360;
struct C_10a4360_1;
struct C_10a4360_2;
struct C_10a4360 {
    void f_10a4360(C_10a4360_2* x1);
    char _0[0x20];
    C_10a4360_1* m20;
};
struct C_10a4360_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};
struct C_10a4360_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};
extern char data_1c4c980;
void C_10a4360::f_10a4360(C_10a4360_2* x1) {
    m20 = nullptr;
    C_10a4360_1* x0_2 = (C_10a4360_1*)::operator new(56);
    x0_2->m0 = &data_1c4c980;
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
    m20 = x0_2;
}
}

namespace at_10a4730 {
struct C_10a4730;
struct C_10a4730_1;
struct C_10a4730 {
    void f_10a4730();
    char _0[0x10];
    C_10a4730_1* m10;
    char _18[0x8];
    Owner* m20;
    char _28[0x8];
    Owner* m30;
};
struct C_10a4730_1 {
    void sub_010dcd0();
};
void C_10a4730::f_10a4730() {
    Owner* x20_1 = m30;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m20;
    if (x20_2) {
        x20_2->__release_shared();
    }
    m10->sub_010dcd0();
    ::operator delete(this);
}
}

namespace at_10a4ab0 {
struct C_10a4ab0_0;
struct C_10a4ab0_2;
struct C_10a4ab0_1;
struct C_10a4ab0_0 {
    void sub_10a4b40(void*, void*);
    C_10a4ab0_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_10a4ab0_2 {
    void sub_10a1ae0();
};
struct C_10a4ab0_1 {
    char _0[0x18];
    Owner* m18;
    char _20[0x10];
    C_10a4ab0_2 m30;
};
void f_10a4ab0(void* x0, void* x1) {
    C_10a4ab0_0 fr8;
    fr8.sub_10a4b40(x0, x1);
    C_10a4ab0_1* x19_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x19_1) {
        if (fr8.m10 != 0) {
            x19_1->m30.sub_10a1ae0();
            Owner* x20_1 = x19_1->m18;
            if (x20_1) {
                x20_1->__release_shared();
            }
        }
        ::operator delete(x19_1);
    }
}
}

namespace at_10a4c70 {
struct C_10a4c70 {
    void f_10a4c70();
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
void C_10a4c70::f_10a4c70() {
    Owner* x20_1 = m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m10 = nullptr;
    m18 = nullptr;
}
}

namespace at_10a5180 {
struct C_10a5180;
struct C_10a5180_1;
struct C_10a5180_2;
struct C_10a5180_3;
struct C_10a5180_7;
struct C_10a5180_4;
struct C_10a5180_5;
struct C_10a5180_6;
struct C_10a5180 {
    void f_10a5180(C_10a5180_6* x1, void* x2);
    C_10a5180_4* m0;
    char _8[0x28];
    C_10a5180_2* m30;
};
struct C_10a5180_1 {
    void* m0;
};
struct C_10a5180_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6(void*);
};
struct C_10a5180_3 {
    void* m0;
};
struct C_10a5180_7 {
    C_10a5180_3* sub_108d5d0(void*);
};
struct C_10a5180_4 {
    char _0[0x10];
    void* m10;
    Owner* m18;
    void* m20;
    char _28[0xa8];
    C_10a5180_7 md0;
};
struct C_10a5180_5 {
    void sub_108be80();
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_10a5180_6 {
    char _0[0x30];
    void* m30;
    char _38[0x8];
    unsigned char m40;
};
C_10a5180_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_10a5180::f_10a5180(C_10a5180_6* x1, void* x2) {
    C_10a5180_1* x0_11;
    C_10a5180_2* x0_3;
    void* x0_5;
    C_10a5180_3* x0_7;
    Owner* x19_2;
    Owner* x21_1;
    void* x8_1;
    C_10a5180_4* x9_1;
    C_10a5180_5 fr8;
    x9_1 = m0;
    x8_1 = x9_1->m10;
    if (!x8_1 || !x9_1->m20) {
        fr8.m0 = nullptr;
        fr8.m8 = nullptr;
        fr8.m10 = x2;
        fr8.sub_108be80();
    } else {
        x21_1 = x9_1->m18;
        if (x21_1) {
            x21_1->__add_shared();
            fr8.m0 = x8_1;
            fr8.m8 = x21_1;
            x21_1->__add_shared();
            fr8.m10 = x2;
            x21_1->__release_shared();
        } else {
            fr8.m0 = x8_1;
            fr8.m8 = nullptr;
            fr8.m10 = x2;
        }
    }
    x0_3 = m30;
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = fr8.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x0_3) {
        x0_11 = lib___cxa_allocate_exception(8);
        x0_11->m0 = &data_1b50240;
        cw.on = true;
        lib___cxa_throw((unsigned)(unsigned long)x0_11, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        cw.on = false;
        return;
    }
    cw.on = true;
    x0_5 = x0_3->v6(&fr8);
    cw.on = false;
    x1->m30 = x0_5;
    x1->m40 = 1;
    cw.on = true;
    x0_7 = m0->md0.sub_108d5d0(&fr8);
    cw.on = false;
    x0_7->m0 = x0_5;
    x19_2 = fr8.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_10a5340 {
struct C_10a5340;
struct C_10a5340_1;
struct C_10a5340_2;
struct C_10a5340_3;
struct C_10a5340 {
    void sub_10a5480(void*);
    void f_10a5340(void* x1, C_10a5340_3* x2, void* x3);
    C_10a5340_1* m0;
    Owner* m8;
};
struct C_10a5340_1 {
    void* m0;
};
struct C_10a5340_2 {
    C_10a5340_1* m0;
    Owner* m8;
};
struct C_10a5340_3 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void C_10a5340::f_10a5340(void* x1, C_10a5340_3* x2, void* x3) {
    Owner* x20_1;
    C_10a5340_1* x8_1;
    C_10a5340_2 fr0;
    sub_10a5480(x1);
    x8_1 = m0;
    if (x8_1) {
        x8_1 = (C_10a5340_1*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 64));
    }
    x20_1 = m8;
    fr0.m0 = x8_1;
    fr0.m8 = x20_1;
    if (x20_1) {
        x20_1->__add_shared();
    }
    {
    auto c4_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x2->sub_0fcffd0(&fr0, 0, x3);
    c4.on = false;
    }
    if (x20_1) {
        x20_1->__release_shared();
    }
}
}

namespace at_10a56a0 {
struct C_10a56a0;
struct C_10a56a0_2;
struct C_10a56a0_1;
struct C_10a56a0 {
    void f_10a56a0(void* x1, void* x2);
    void* m0;
    C_10a56a0_1* m8;
};
struct C_10a56a0_2 {
    void sub_00b0550(void*, void*, void*);
    void* m0;
};
struct C_10a56a0_1 {
    void* m0;
    void* m8;
    void* m10;
    char _18[0x8];
    C_10a56a0_2 m20;
    char _28[0xe8];
    void* m110;
    void* m118;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c4ca58;
extern char data_1c4cab8;
extern char data_1c4cb78;
extern char data_1c4cc60;
void C_10a56a0::f_10a56a0(void* x1, void* x2) {
    C_10a56a0_1* x0_2;
    x0_2 = (C_10a56a0_1*)::operator new(288);
    x0_2->m0 = &data_1c4ca58;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m110 = &data_1c4cab8;
    x0_2->m20.m0 = ((char*)&data_1c4cab8 + 72);
    x0_2->m118 = ((char*)&data_1c4cab8 + 144);
    auto cw_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2->m20.sub_00b0550(&data_1c4cb78, x1, x2);
    cw.on = false;
    x0_2->m20.m0 = &data_1c4cc60;
    x0_2->m110 = ((char*)&data_1c4cc60 + 112);
    x0_2->m118 = ((char*)&data_1c4cc60 + 184);
    m0 = &x0_2->m20;
    m8 = x0_2;
}
}

namespace at_10a57c0 {
struct C_10a57c0 {
    void sub_00b0a60(void*);
    void f_10a57c0();
};
extern char data_1c4cb78;
void C_10a57c0::f_10a57c0() {
    sub_00b0a60(&data_1c4cb78);
}
}

namespace at_10a57d0 {
struct C_10a57d0 {
    void sub_00b0a60(void*);
    void f_10a57d0();
};
extern char data_1c4cb78;
void C_10a57d0::f_10a57d0() {
    sub_00b0a60(&data_1c4cb78);
    ::operator delete(this);
}
}

namespace at_10a5800 {
struct C_10a5800_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1c4cb78;
void f_10a5800(C_10a5800_0* x0) {
    sub_00b0a60((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c4cb78);
}
}

namespace at_10a5820 {
struct C_10a5820_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1c4cb78;
void f_10a5820(C_10a5820_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_00b0a60(x19_1, &data_1c4cb78);
    ::operator delete((void*)x19_1);
}
}

namespace at_10a5860 {
struct C_10a5860_1;
struct C_10a5860;
struct C_10a5860_1 {
    void sub_00b0a60(void*);
};
struct C_10a5860 {
    void f_10a5860();
    void* m0;
    char _8[0x18];
    C_10a5860_1 m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c4ca58;
extern char data_1c4cb78;
void C_10a5860::f_10a5860() {
    m0 = &data_1c4ca58;
    m20.sub_00b0a60(&data_1c4cb78);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_10a58a0 {
struct C_10a58a0_1;
struct C_10a58a0;
struct C_10a58a0_1 {
    void sub_00b0a60(void*);
};
struct C_10a58a0 {
    void f_10a58a0();
    void* m0;
    char _8[0x18];
    C_10a58a0_1 m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c4ca58;
extern char data_1c4cb78;
void C_10a58a0::f_10a58a0() {
    m0 = &data_1c4ca58;
    m20.sub_00b0a60(&data_1c4cb78);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_10a5c60 {
struct C_10a5c60;
struct C_10a5c60_1;
struct C_10a5c60_2;
struct C_10a5c60 {
    void f_10a5c60(C_10a5c60_2* x1);
    unsigned long m0;
    unsigned long m8;
    C_10a5c60_1* m10;
    void* m18;
    unsigned m20;
};
struct C_10a5c60_1 {
    char _0[0x8];
    unsigned long m8;
};
struct C_10a5c60_2 {
    unsigned long m0;
    unsigned long m8;
    C_10a5c60_1* m10;
    void* m18;
    unsigned m20;
};
void C_10a5c60::f_10a5c60(C_10a5c60_2* x1) {
    unsigned long x8_1 = x1->m0;
    x1->m0 = 0;
    m0 = x8_1;
    m8 = x1->m8;
    x1->m8 = 0;
    C_10a5c60_1* x9_1 = x1->m10;
    m10 = x9_1;
    void* x8_3 = x1->m18;
    m18 = x8_3;
    m20 = x1->m20;
    if (x8_3) {
        unsigned long x10_2 = m8;
        unsigned long x9_2 = x9_1->m8;
        unsigned long x11_1 = x10_2 - 1;
        if ((x11_1 & x10_2) != 0) {
            if (x9_2 >= x10_2) {
                x9_2 = x9_2 - x9_2 / x10_2 * x10_2;
            }
        } else {
            x9_2 = x11_1 & x9_2;
        }
        *(void**)((char*)m0 + (x9_2 << 3)) = &m10;
        x1->m10 = nullptr;
        x1->m18 = nullptr;
    }
}
}

namespace at_10a70a0 {
struct C_10a70a0_4;
struct C_10a70a0;
struct C_10a70a0_1;
struct C_10a70a0_2;
struct C_10a70a0_3;
struct C_10a70a0_4 {
};
struct C_10a70a0 {
    void f_10a70a0(C_10a70a0_2* x1, C_10a70a0_3* x2);
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
    C_10a70a0_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_10a70a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*, void*);
    virtual void v3(void*, void*);
};
struct C_10a70a0_2 {
    void* m0;
    Owner* m8;
    void* m10;
    void* m18;
};
struct C_10a70a0_3 {
    char _0[0x20];
    C_10a70a0_1* m20;
};
void C_10a70a0::f_10a70a0(C_10a70a0_2* x1, C_10a70a0_3* x2) {
    C_10a70a0_1* x0_1;
    void* x0_2;
    Owner* x8_2;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m8;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = x1->m0;
    x8_2 = x1->m8;
    m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    m10 = x1->m10;
    m18 = x1->m18;
    x0_1 = x2->m20;
    if (!x0_1) {
        m40 = nullptr;
    } else {
        if ((void*)x2 != (void*)x0_1) {
            cw.on = true;
            x0_2 = x0_1->v2(x1, x2);
            cw.on = false;
            m40 = x0_2;
        } else {
            m40 = &m20;
            cw.on = true;
            x2->m20->v3(&m20, x2);
            cw.on = false;
        }
    }
}
}

namespace at_10a7ed0 {
struct C_10a7ed0;
struct C_10a7ed0_1;
struct C_10a7ed0_3;
struct C_10a7ed0_4;
struct C_10a7ed0_2;
struct C_10a7ed0 {
    void sub_0fb9120(void*);
    void f_10a7ed0();
    C_10a7ed0_2* m0;
    char _8[0x58];
    C_10a7ed0_1* m60;
    void* m68;
    void* m70;
};
struct C_10a7ed0_1 {
    char _0[0x10];
    Owner* m10;
};
struct C_10a7ed0_3 {
};
struct C_10a7ed0_4 {
};
struct C_10a7ed0_2 {
    char _0[0x88];
    C_10a7ed0_3 m88;
    char _89[0x47];
    C_10a7ed0_4 md0;
};
extern char data_1c4d138;
extern C_10a7ed0_2 data_1c4d220;
void C_10a7ed0::f_10a7ed0() {
    C_10a7ed0_1* x20_1 = m60;
    m0 = &data_1c4d220;
    m68 = &data_1c4d220.m88;
    m70 = &data_1c4d220.md0;
    m60 = nullptr;
    if (!x20_1) {
        m60 = nullptr;
    } else {
        Owner* x21_1 = x20_1->m10;
        if (x21_1) {
            x21_1->__release_shared();
        }
        ::operator delete(x20_1);
        C_10a7ed0_1* x20_2 = m60;
        m60 = nullptr;
        if (x20_2) {
            Owner* x21_2 = x20_2->m10;
            if (x21_2) {
                x21_2->__release_shared();
            }
            ::operator delete(x20_2);
        }
    }
    sub_0fb9120(&data_1c4d138);
}
}

namespace at_10a8470 {
struct C_10a8470;
struct C_10a8470_1;
struct C_10a8470_2;
struct C_10a8470 {
    C_10a8470_1 f_10a8470(C_10a8470_2* x1);
    char _0[0x8];
    void* m8;
};
struct C_10a8470_1 {
    void sub_10a8480(void*, unsigned);
    C_10a8470_1() {}
    C_10a8470_1(const C_10a8470_1&);
};
struct C_10a8470_2 {
    unsigned m0;
};
C_10a8470_1 C_10a8470::f_10a8470(C_10a8470_2* x1) {
    C_10a8470_1 result;
    unsigned x2_1 = x1->m0;
    result.sub_10a8480(m8, x2_1);
    return result;
}
}

namespace at_10a9410 {
struct C_10a9410_0 {
    C_10a9410_0() {}
    C_10a9410_0(const C_10a9410_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16ca457;
C_10a9410_0 f_10a9410() {
    C_10a9410_0 result;
    result.m0 = &data_16ca457;
    result.m8 = 7;
    return result;
}
}

namespace at_10a9430 {
struct C_10a9430_0;
struct C_10a9430_1;
struct C_10a9430_0 {
    unsigned long m0;
};
struct C_10a9430_1 {
    void* m0;
};
void sub_0fb9660(unsigned);
void sub_0fba110(unsigned long, void*);
extern char data_1c4d6f8;
extern char data_1c4d700;
extern char data_1c4d708;
extern C_10a9430_0 data_1cc6db8;
extern C_10a9430_1 data_1ccf5c0;
void f_10a9430(void* x0) {
    unsigned long x0_11;
    unsigned long x19_1;
    std::__1::mutex* x20_2;
    x19_1 = data_1cc6db8.m0;
    data_1ccf5c0.m0 = x0;
    if (x19_1 == 0) {
        x0_11 = (unsigned long)::operator new(1208);
        x19_1 = x0_11;
        {
        auto c39_ = [&]() INLINE {
            ::operator delete((void*)x19_1);
        };
        Guard<decltype(c39_)> c39{c39_, true};
        sub_0fb9660((unsigned)x0_11);
        c39.on = false;
        }
        data_1cc6db8.m0 = x19_1;
    }
    x20_2 = (std::__1::mutex*)(x19_1 + 1136);
    x20_2->lock();
    {
    auto c36_ = [&]() INLINE {
        x20_2->unlock();
    };
    Guard<decltype(c36_)> c36{c36_, true};
    sub_0fba110(x19_1, &data_1c4d6f8);
    c36.on = false;
    }
    x20_2->unlock();
    x20_2->lock();
    {
    auto c37_ = [&]() INLINE {
        x20_2->unlock();
    };
    Guard<decltype(c37_)> c37{c37_, true};
    sub_0fba110(x19_1, &data_1c4d700);
    c37.on = false;
    }
    x20_2->unlock();
    x20_2->lock();
    {
    auto c38_ = [&]() INLINE {
        x20_2->unlock();
    };
    Guard<decltype(c38_)> c38{c38_, true};
    sub_0fba110(x19_1, &data_1c4d708);
    c38.on = false;
    }
    x20_2->unlock();
}
}

namespace at_10a9510 {
struct C_10a9510_0;
struct C_10a9510_1;
struct C_10a9510_0 {
    void sub_0fc6520(void*);
};
struct C_10a9510_1 {
    void* m0;
};
void sub_0fb9660();
extern char data_1703ab0;
extern char data_1703ad0;
extern char data_1703ae0;
extern __attribute__((aligned(8))) C_10a9510_1 data_1ccf5c0;
extern Single<1208>* data_1cc6db8;
void f_10a9510() {
    if (data_1ccf5c0.m0) {
        C_10a9510_0* x19_1 = (C_10a9510_0*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
        x19_1->sub_0fc6520(&data_1703ae0);
        x19_1->sub_0fc6520(&data_1703ab0);
        x19_1->sub_0fc6520(&data_1703ad0);
        data_1ccf5c0.m0 = nullptr;
    }
}
}

namespace at_10a9be0 {
struct C_10a9be0;
struct C_10a9be0_1;
struct C_10a9be0_2;
struct C_10a9be0 {
    void f_10a9be0();
    char _0[0x18];
    void* m18;
};
struct C_10a9be0_1 {
    C_10a9be0_2* m0;
};
struct C_10a9be0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
extern C_10a9be0_1 data_1ccf5c0;
void C_10a9be0::f_10a9be0() {
    void* x1_1 = m18;
    if (x1_1) {
        data_1ccf5c0.m0->v3(x1_1);
    }
    data_1ccf5c0.m0->v3(this);
}
}

namespace at_10aaa70 {
struct C_10aaa70_0;
struct C_10aaa70_2;
struct C_10aaa70_1;
struct C_10aaa70_0 {
    void* m0;
    char _8[0x60];
    Owner* m68;
};
struct C_10aaa70_2 {
};
struct C_10aaa70_1 {
    void* m0;
    C_10aaa70_2 m8;
    char _9[0x4f];
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};
void sub_0fb9120(void*, void*);
void f_10aaa70(C_10aaa70_0* x0, C_10aaa70_1* x1) {
    void* x8_1 = x1->m0;
    x0->m0 = x8_1;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_1 - 64)) = x1->m58;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 48)) = x1->m60;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 72)) = x1->m68;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 80)) = x1->m70;
    Owner* x0_1 = x0->m68;
    if (x0_1) {
        x0_1->__release_weak();
    }
    sub_0fb9120(x0, &x1->m8);
}
}

namespace at_10aad20 {
struct C_10aad20;
struct C_10aad20_1;
struct C_10aad20_2;
struct C_10aad20 {
    void sub_10aaa70(void*) noexcept;
    void f_10aad20() noexcept;
    void* m0;
    char _8[0x68];
    void* m70;
    C_10aad20_2* m78;
    void* m80;
    void* m88;
    C_10aad20_1* m90;
    void* m98;
    void* ma0;
};
struct C_10aad20_1 {
    void sub_10aaa20();
};
struct C_10aad20_2 {
    void sub_0fc97b0() noexcept;
};
extern char data_1c4d808;
extern char data_1c4d918;
void C_10aad20::f_10aad20() noexcept {
    C_10aad20_1* x0_1;
    C_10aad20_2* x20_1;
    C_10aad20_2* x20_2;
    m0 = &data_1c4d918;
    m98 = ((char*)&data_1c4d918 + 136);
    ma0 = ((char*)&data_1c4d918 + 208);
    x0_1 = m90;
    auto cw_ = [&]() INLINE {
        m78->sub_0fc97b0();
        sub_10aaa70(&data_1c4d808);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->sub_10aaa20();
        cw.on = false;
        m90 = nullptr;
    }
    x20_1 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
        x20_2 = m78;
        m80 = nullptr;
        m88 = nullptr;
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    } else {
        m80 = nullptr;
        m88 = nullptr;
    }
    sub_10aaa70(&data_1c4d808);
}
}

namespace at_10aae20 {
struct C_10aae20 {
    void sub_10aaa70(void*);
    void f_10aae20();
};
extern char data_1c4de10;
void C_10aae20::f_10aae20() {
    sub_10aaa70(&data_1c4de10);
}
}

namespace at_10aae30 {
struct C_10aae30 {
    void sub_10aaa70(void*);
    void f_10aae30();
};
extern char data_1c4de10;
void C_10aae30::f_10aae30() {
    sub_10aaa70(&data_1c4de10);
    ::operator delete(this);
}
}

namespace at_10aafb0 {
struct C_10aafb0_0 {
    void* m0;
};
void sub_10aaa70(unsigned long, void*);
extern char data_1c4de10;
void f_10aafb0(C_10aafb0_0* x0) {
    sub_10aaa70((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c4de10);
}
}

namespace at_10aafd0 {
struct C_10aafd0_0 {
    void* m0;
};
void sub_10aaa70(unsigned long, void*);
extern char data_1c4de10;
void f_10aafd0(C_10aafd0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_10aaa70(x19_1, &data_1c4de10);
    ::operator delete((void*)x19_1);
}
}

namespace at_10ab7b0 {
struct C_10ab7b0_0 {
    C_10ab7b0_0() {}
    C_10ab7b0_0(const C_10ab7b0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16d623a;
C_10ab7b0_0 f_10ab7b0() {
    C_10ab7b0_0 result;
    result.m0 = &data_16d623a;
    result.m8 = 5;
    return result;
}
}

namespace at_10ab7d0 {
struct C_10ab7d0;
struct C_10ab7d0_1;
struct C_10ab7d0_2;
struct C_10ab7d0 {
    void sub_0fb8f10(void*, void*);
    void sub_10aaa70(void*) noexcept;
    void f_10ab7d0(C_10ab7d0_2* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    void* m68;
    void* m70;
    Owner* m78;
    C_10ab7d0_1* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
};
struct C_10ab7d0_1 {
    void* sub_10abbc0();
};
struct C_10ab7d0_2 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    C_10ab7d0_1* m50;
    void* m58;
};
extern char data_1c4e468;
extern char data_1c4e528;
extern char data_1c4e530;
extern char data_1c4e638;
void C_10ab7d0::f_10ab7d0(C_10ab7d0_2* x1) {
    C_10ab7d0_1* x0_1;
    void* x0_2;
    Owner* x8_7;
    m0 = ((char*)&data_1c4e468 + 72);
    m98 = &data_1c4e468;
    ma0 = ((char*)&data_1c4e468 + 144);
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fb8f10(&data_1c4e530, x1);
    cw.on = false;
    m0 = &data_1c4e638;
    m60 = nullptr;
    m68 = nullptr;
    m98 = ((char*)&data_1c4e638 + 136);
    ma0 = ((char*)&data_1c4e638 + 208);
    m70 = x1->m40;
    x8_7 = x1->m48;
    m78 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    x0_1 = x1->m50;
    m80 = x0_1;
    m88 = x1->m58;
    m90 = nullptr;
    {
    auto c7_ = [&]() INLINE {
        Owner* x21_1e = m78;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        sub_10aaa70(&data_1c4e528);
    };
    Guard<decltype(c7_)> c7{c7_, true};
    x0_2 = x0_1->sub_10abbc0();
    c7.on = false;
    }
    m90 = x0_2;
}
}

namespace at_10aba70 {
struct C_10aba70;
struct C_10aba70_1;
struct C_10aba70_2;
struct C_10aba70 {
    void sub_10aaa70(void*) noexcept;
    void f_10aba70() noexcept;
    void* m0;
    char _8[0x68];
    void* m70;
    C_10aba70_2* m78;
    void* m80;
    void* m88;
    C_10aba70_1* m90;
    void* m98;
    void* ma0;
};
struct C_10aba70_1 {
    void sub_10abd50();
};
struct C_10aba70_2 {
    void sub_0fc97b0() noexcept;
};
extern char data_1c4e528;
extern char data_1c4e638;
void C_10aba70::f_10aba70() noexcept {
    C_10aba70_1* x0_1;
    C_10aba70_2* x20_1;
    C_10aba70_2* x20_2;
    m0 = &data_1c4e638;
    m98 = ((char*)&data_1c4e638 + 136);
    ma0 = ((char*)&data_1c4e638 + 208);
    x0_1 = m90;
    auto cw_ = [&]() INLINE {
        m78->sub_0fc97b0();
        sub_10aaa70(&data_1c4e528);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_1->sub_10abd50();
        cw.on = false;
        m90 = nullptr;
    }
    x20_1 = m78;
    m70 = nullptr;
    m78 = nullptr;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
        x20_2 = m78;
        m80 = nullptr;
        m88 = nullptr;
        if (x20_2) {
            ((Owner*)x20_2)->__release_shared();
        }
    } else {
        m80 = nullptr;
        m88 = nullptr;
    }
    sub_10aaa70(&data_1c4e528);
}
}

namespace at_10ac020 {
struct C_10ac020_0 {
    C_10ac020_0() {}
    C_10ac020_0(const C_10ac020_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e02da;
C_10ac020_0 f_10ac020() {
    C_10ac020_0 result;
    result.m0 = &data_16e02da;
    result.m8 = 5;
    return result;
}
}

namespace at_10ac6d0 {
struct C_10ac6d0;
struct C_10ac6d0_1;
struct C_10ac6d0_2;
struct C_10ac6d0 {
    void f_10ac6d0();
    C_10ac6d0_1* m0;
    C_10ac6d0_1* m8;
};
struct C_10ac6d0_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
    Owner* m18;
};
struct C_10ac6d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void C_10ac6d0::f_10ac6d0() {
    C_10ac6d0_1* x0_7;
    Owner* x20_1;
    C_10ac6d0_2* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    C_10ac6d0_1* x21_1;
    C_10ac6d0_1* x22_1;
    C_10ac6d0_1* x23_1;
    C_10ac6d0_1* x23_2;
    x21_1 = m0;
    if (!x21_1) {
        goto L10ac788;
    }
n1:;
    x23_1 = m8;
    x0_7 = x21_1;
    if (x23_1 == x21_1) {
        goto L10ac80c;
    }
n2:;
    x20_1 = x23_1[-1].m18;
    if (x20_1) {
        goto n10;
    }
L10ac708:;
    x20_2 = (C_10ac6d0_2*)x23_1[-1].m8;
    x22_1 = x23_1 - 1;
    if (x20_2 && !__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto n11;
    }
L10ac714:;
    if (x22_1 == x21_1) {
        goto L10ac808;
    }
L10ac71c:;
    x20_3 = x22_1[-1].m18;
    if (x20_3) {
        goto n9;
    }
L10ac724:;
    x20_4 = x22_1[-1].m8;
    x23_2 = x22_1 - 1;
    if (x20_4) {
        goto n13;
    }
L10ac730:;
    x22_1 = x23_2;
    if (x23_2 == x21_1) {
        goto L10ac808;
    }
    goto L10ac71c;
n9:;
    x20_3->__release_shared();
    goto L10ac724;
L10ac788:;
    return;
n10:;
    x20_1->__release_shared();
    goto L10ac708;
n11:;
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
    if (x22_1 != x21_1) {
        goto L10ac71c;
    }
L10ac808:;
    x0_7 = m0;
L10ac80c:;
    m8 = x21_1;
    ::operator delete(x0_7);
    return;
n13:;
    x20_4->__release_shared();
    goto L10ac730;
}
}

namespace at_10addb0 {
struct C_10addb0;
struct C_10addb0_1;
struct C_10addb0_2;
struct C_10addb0_3;
struct C_10addb0_4;
struct C_10addb0_5;
struct C_10addb0_6;
struct C_10addb0 {
    void f_10addb0(C_10addb0_6* x1);
    void* m0;
    void* m8;
};
struct C_10addb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_10addb0_2 {
    char _0[0x18];
    unsigned long m18;
    char _20[0x2c];
    int m4c;
};
struct C_10addb0_3 {
    void sub_10ade90(unsigned, void*);
    void* m0;
    void* m8;
};
struct C_10addb0_4 {
    void* m0;
    C_10addb0_6* m8;
    char _10[0x10];
    C_10addb0_1* m20;
    char _28[0x8];
};
struct C_10addb0_5 {
    unsigned m0;
};
struct C_10addb0_6 {
    char _0[0x80];
    C_10addb0_2* m80;
};
extern char data_1c4f1b8;
void C_10addb0::f_10addb0(C_10addb0_6* x1) {
    C_10addb0_1* x0_2p;
    unsigned long x8_1;
    void* x8_4;
    C_10addb0_2* x9_1;
    void* x9_5;
    C_10addb0_3 fr30;
    C_10addb0_4 fr0;
    x9_1 = x1->m80;
    x8_1 = (long)x9_1->m4c;
    if ((unsigned)x8_1 != 0xffffffff) {
        x8_1 = (*(C_10addb0_5**)((char*)x9_1->m18 + x8_1 * 24))->m0;
    }
    fr0.m0 = &data_1c4f1b8;
    fr0.m8 = x1;
    fr0.m20 = (C_10addb0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_10addb0_1* x0_4e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_4e) {
            x0_4e->v4();
        } else {
            if (x0_4e) {
                x0_4e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr30.sub_10ade90((unsigned)x8_1, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    x8_4 = fr30.m0;
    x9_5 = fr30.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    m0 = x8_4;
    m8 = x9_5;
    if ((void*)&fr0 == (void*)x0_2p) {
        x0_2p->v4();
    } else {
        if (x0_2p) {
            x0_2p->v5();
        }
    }
}
}

namespace at_10ae2f0 {
struct C_10ae2f0;
struct C_10ae2f0_1;
struct C_10ae2f0 {
    void f_10ae2f0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_10ae2f0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
};
struct C_10ae2f0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1b5b5d0;
extern char data_1c4f200;
void C_10ae2f0::f_10ae2f0() {
    m0 = &data_1c4f200;
    m18 = &data_1b5b5d0;
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_10af8a0 {
struct C_10af8a0_0 {
    C_10af8a0_0() {}
    C_10af8a0_0(const C_10af8a0_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16e5648;
C_10af8a0_0 f_10af8a0() {
    C_10af8a0_0 result;
    result.m0 = &data_16e5648;
    result.m8 = 5;
    return result;
}
}

namespace at_10af9e0 {
struct C_10af9e0;
struct C_10af9e0_3;
struct C_10af9e0_1;
struct C_10af9e0_2;
struct C_10af9e0 {
    void sub_0fb8f10(void*, void*);
    void sub_0fb9120(void*) noexcept;
    void f_10af9e0(C_10af9e0_2* x1);
    void* m0;
    char _8[0x58];
    void* m60;
    Owner* m68;
    void* m70;
    void* m78;
    void* m80;
    C_10af9e0_1* m88;
    void* m90;
    void* m98;
};
struct C_10af9e0_3 {
    void sub_10af8c0(void*);
};
struct C_10af9e0_1 {
    void* m0;
    void* m8;
    void* m10;
    C_10af9e0_3 m18;
};
struct C_10af9e0_2 {
    char _0[0x40];
    void* m40;
    Owner* m48;
    void* m50;
    void* m58;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) noexcept __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b531e0;
extern char data_1c4f328;
extern char data_1c4f3e8;
extern char data_1c4f4d0;
void C_10af9e0::f_10af9e0(C_10af9e0_2* x1) {
    C_10af9e0_1* x0_2;
    C_10af9e0_1* x21_2;
    void* x8_10;
    Owner* x8_7;
    m0 = ((char*)&data_1c4f328 + 72);
    m90 = &data_1c4f328;
    m98 = ((char*)&data_1c4f328 + 144);
    {
    auto c16_ = [&]() INLINE {
    };
    Guard<decltype(c16_)> c16{c16_, true};
    sub_0fb8f10(&data_1c4f3e8, x1);
    c16.on = false;
    }
    m0 = &data_1c4f4d0;
    m90 = ((char*)&data_1c4f4d0 + 136);
    m98 = ((char*)&data_1c4f4d0 + 208);
    m60 = x1->m40;
    x8_7 = x1->m48;
    m68 = x8_7;
    if (x8_7) {
        x8_7->__add_shared();
    }
    m70 = x1->m50;
    x8_10 = x1->m58;
    m80 = nullptr;
    m88 = nullptr;
    m78 = x8_10;
    {
    auto c01_ = [&]() INLINE {
        Owner* x21_5e = m68;
        if (x21_5e) {
            x21_5e->__release_shared();
        }
        sub_0fb9120(&data_1c4f3e8);
    };
    Guard<decltype(c01_)> c01{c01_, true};
    x0_2 = (C_10af9e0_1*)::operator new(80);
    x0_2->m0 = &data_1b531e0;
    x0_2->m8 = nullptr;
    x0_2->m10 = nullptr;
    {
    auto c18_ = [&]() INLINE {
        lib__ZNSt3__119__shared_weak_countD2Ev(x0_2);
        ::operator delete(x0_2);
        C_10af9e0_1* x21_4e = m88;
        if (x21_4e) {
            ((Owner*)x21_4e)->__release_shared();
        }
    };
    Guard<decltype(c18_)> c18{c18_, true};
    x0_2->m18.sub_10af8c0(&m60);
    c18.on = false;
    }
    c01.on = false;
    }
    m80 = &x0_2->m18;
    x21_2 = m88;
    m88 = x0_2;
    if (x21_2) {
        ((Owner*)x21_2)->__release_shared();
    }
}
}

namespace at_10afcf0 {
struct C_10afcf0 {
    void sub_0fb9120(void*);
    void f_10afcf0();
    void* m0;
    char _8[0x60];
    Owner* m68;
    char _70[0x10];
    void* m80;
    Owner* m88;
    void* m90;
    void* m98;
};
extern char data_1c4f3e8;
extern char data_1c4f4d0;
void C_10afcf0::f_10afcf0() {
    Owner* x20_1 = m88;
    m0 = &data_1c4f4d0;
    m90 = ((char*)&data_1c4f4d0 + 136);
    m98 = ((char*)&data_1c4f4d0 + 208);
    m80 = nullptr;
    m88 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
        Owner* x20_3 = m88;
        if (x20_3) {
            x20_3->__release_shared();
        }
    }
    Owner* x20_2 = m68;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_0fb9120(&data_1c4f3e8);
}
}

}
// family 0x10a02c0 _ZN3per10at_10a02c09C_10a02c09f_10a02c0Ev
// family 0x10a0ba0 _ZN3per10at_10a0ba09C_10a0ba09f_10a0ba0EPNS0_11C_10a0ba0_2EPNS0_11C_10a0ba0_1E
// family 0x10a0c60 _ZN3per10at_10a0c609C_10a0c609f_10a0c60EPNS0_11C_10a0c60_1E
// family 0x10a1040 _ZN3per10at_10a10409C_10a10409f_10a1040EPNS0_11C_10a1040_1Ej
// family 0x10a1080 _ZN3per10at_10a10809C_10a10809f_10a1080Ev
// family 0x10a10e0 _ZN3per10at_10a10e09C_10a10e09f_10a10e0Ev
// family 0x10a1510 _ZN3per10at_10a15109C_10a15109f_10a1510Ev
// family 0x10a1a10 _ZN3per10at_10a1a109f_10a1a10EPNS0_11C_10a1a10_0E
// family 0x10a1a50 _ZN3per10at_10a1a509f_10a1a50EPNS0_11C_10a1a50_0E
// family 0x10a1be0 _ZN3per10at_10a1be09C_10a1be09f_10a1be0EPNS0_11C_10a1be0_2E
// family 0x10a1ee0 _ZN3per10at_10a1ee09C_10a1ee09f_10a1ee0Ev
// family 0x10a2980 _ZN3per10at_10a29809C_10a29809f_10a2980EPNS0_11C_10a2980_5E
// family 0x10a3130 _ZN3per10at_10a31309C_10a31309f_10a3130EPNS0_11C_10a3130_2E
// family 0x10a42c0 _ZN3per10at_10a42c09C_10a42c09f_10a42c0Ev
// family 0x10a4360 _ZN3per10at_10a43609C_10a43609f_10a4360EPNS0_11C_10a4360_2E
// family 0x10a4730 _ZN3per10at_10a47309C_10a47309f_10a4730Ev
// family 0x10a4ab0 _ZN3per10at_10a4ab09f_10a4ab0EPvS1_
// family 0x10a4c70 _ZN3per10at_10a4c709C_10a4c709f_10a4c70Ev
// family 0x10a5180 _ZN3per10at_10a51809C_10a51809f_10a5180EPNS0_11C_10a5180_6EPv
// family 0x10a5340 _ZN3per10at_10a53409C_10a53409f_10a5340EPvPNS0_11C_10a5340_3ES2_
// family 0x10a56a0 _ZN3per10at_10a56a09C_10a56a09f_10a56a0EPvS2_
// family 0x10a57c0 _ZN3per10at_10a57c09C_10a57c09f_10a57c0Ev
// family 0x10a57d0 _ZN3per10at_10a57d09C_10a57d09f_10a57d0Ev
// family 0x10a5800 _ZN3per10at_10a58009f_10a5800EPNS0_11C_10a5800_0E
// family 0x10a5820 _ZN3per10at_10a58209f_10a5820EPNS0_11C_10a5820_0E
// family 0x10a5860 _ZN3per10at_10a58609C_10a58609f_10a5860Ev
// family 0x10a58a0 _ZN3per10at_10a58a09C_10a58a09f_10a58a0Ev
// family 0x10a5c60 _ZN3per10at_10a5c609C_10a5c609f_10a5c60EPNS0_11C_10a5c60_2E
// family 0x10a70a0 _ZN3per10at_10a70a09C_10a70a09f_10a70a0EPNS0_11C_10a70a0_2EPNS0_11C_10a70a0_3E
// family 0x10a7ed0 _ZN3per10at_10a7ed09C_10a7ed09f_10a7ed0Ev
// family 0x10a8470 _ZN3per10at_10a84709C_10a84709f_10a8470EPNS0_11C_10a8470_2E
// family 0x10a9410 _ZN3per10at_10a94109f_10a9410Ev
// family 0x10a9430 _ZN3per10at_10a94309f_10a9430EPv
// family 0x10a9510 _ZN3per10at_10a95109f_10a9510Ev
// family 0x10a9be0 _ZN3per10at_10a9be09C_10a9be09f_10a9be0Ev
// family 0x10aaa70 _ZN3per10at_10aaa709f_10aaa70EPNS0_11C_10aaa70_0EPNS0_11C_10aaa70_1E
// family 0x10aad20 _ZN3per10at_10aad209C_10aad209f_10aad20Ev
// family 0x10aae20 _ZN3per10at_10aae209C_10aae209f_10aae20Ev
// family 0x10aae30 _ZN3per10at_10aae309C_10aae309f_10aae30Ev
// family 0x10aafb0 _ZN3per10at_10aafb09f_10aafb0EPNS0_11C_10aafb0_0E
// family 0x10aafd0 _ZN3per10at_10aafd09f_10aafd0EPNS0_11C_10aafd0_0E
// family 0x10ab7b0 _ZN3per10at_10ab7b09f_10ab7b0Ev
// family 0x10ab7d0 _ZN3per10at_10ab7d09C_10ab7d09f_10ab7d0EPNS0_11C_10ab7d0_2E
// family 0x10aba70 _ZN3per10at_10aba709C_10aba709f_10aba70Ev
// family 0x10ac020 _ZN3per10at_10ac0209f_10ac020Ev
// family 0x10ac6d0 _ZN3per10at_10ac6d09C_10ac6d09f_10ac6d0Ev
// family 0x10addb0 _ZN3per10at_10addb09C_10addb09f_10addb0EPNS0_11C_10addb0_6E
// family 0x10ae2f0 _ZN3per10at_10ae2f09C_10ae2f09f_10ae2f0Ev
// family 0x10af8a0 _ZN3per10at_10af8a09f_10af8a0Ev
// family 0x10af9e0 _ZN3per10at_10af9e09C_10af9e09f_10af9e0EPNS0_11C_10af9e0_2E
// family 0x10afcf0 _ZN3per10at_10afcf09C_10afcf09f_10afcf0Ev
