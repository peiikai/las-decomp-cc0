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
namespace at_3136a0 {
struct C_3136a0_0;
struct C_3136a0_1;
struct C_3136a0_2;
struct C_3136a0_4;
struct C_3136a0_3;
struct C_3136a0_0 {
    char _0[0x58];
    void* m58;
};
struct C_3136a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_3136a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_3136a0_4 {
};
struct C_3136a0_3 {
    char _0[0xbc];
    unsigned mbc;
    unsigned char mc0;
    char _c1[0xf2f];
    C_3136a0_4 mff0;
    char _ff1[0x5ff];
    C_3136a0_0* m15f0;
    char _15f8[0xa8];
    void* m16a0;
    char _16a8[0x7];
    unsigned char m16af;
};
void sub_0300e40(void*, unsigned);
void sub_10d4410(void*, void*, void*);
void sub_10d4ee0(void*, void*, void*);
extern char data_16bd11f;
extern char data_16dc7b9;
extern char data_16df782;
void f_3136a0(C_3136a0_3* x0) {
    void* x0_1;
    void* x0_2;
    C_3136a0_0* x20_1;
    unsigned x8_5;
    void* x8_8;
    C_3136a0_1 fr10;
    C_3136a0_2 fr0;
    x0->m16a0 = nullptr;
    x0->m16af = 0;
    *(unsigned short*)((char*)x0 + 5805) = 0;
    *(unsigned*)((char*)x0 + 5801) = 0;
    if (x0->mc0 == 3) {
        x8_5 = x0->mbc;
        if (x8_5 != 1) {
            if (x8_5 == 0) {
                x20_1 = x0->m15f0;
                x8_8 = &data_16bd11f;
                fr0.m0 = x8_8;
                fr0.m8 = 10;
                x0_1 = x20_1->m58;
                if (x0_1) {
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    sub_10d4ee0(x0_1, &fr10, &fr0);
                    x0_2 = x20_1->m58;
                    fr10.m0 = &data_16dc7b9;
                    fr10.m8 = 5;
                    sub_10d4410(x0_2, &fr10, &fr0);
                }
            }
        } else {
            x20_1 = x0->m15f0;
            x8_8 = &data_16df782;
            fr0.m0 = x8_8;
            fr0.m8 = 10;
            x0_1 = x20_1->m58;
            if (x0_1) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                sub_10d4ee0(x0_1, &fr10, &fr0);
                x0_2 = x20_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                sub_10d4410(x0_2, &fr10, &fr0);
            }
        }
    }
    sub_0300e40(&x0->mff0, 1);
}
}

namespace at_314c70 {
struct C_314c70;
struct C_314c70_2;
struct C_314c70_1;
struct C_314c70 {
    void f_314c70();
    C_314c70_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_314c70_2 {
};
struct C_314c70_1 {
    char _0[0x48];
    C_314c70_2 m48;
};
extern C_314c70_1 data_1b77f58;
void C_314c70::f_314c70() {
    m40 = nullptr;
    m0 = &data_1b77f58;
    m8 = &data_1b77f58.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_3173a0 {
struct C_3173a0;
struct C_3173a0_1;
struct C_3173a0_2;
struct C_3173a0_3;
struct C_3173a0_4;
struct C_3173a0 {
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
    void sub_031afa0();
    void sub_031b220();
    void sub_031b6e0(void*);
    void sub_031ba90();
    void sub_031c140(void*);
    void sub_031c840();
    void sub_031cab0();
    void sub_031cc60(void*);
    void sub_031d1f0(void*);
    void sub_031d820();
    void sub_031daf0();
    void sub_031dd30(void*);
    void sub_031e2a0(void*);
    void sub_031e510(void*);
    void sub_031e8c0(void*);
    void sub_0fac040();
    void f_3173a0();
    void* m8;
    void* m10;
    char _18[0x238];
    C_3173a0_4* m250;
};
struct C_3173a0_1 {
    void sub_0313e80();
};
struct C_3173a0_2 {
    void sub_031a260(void*, void*);
    void* m0;
    C_3173a0_1* m8;
};
struct C_3173a0_3 {
    void* m0;
    C_3173a0_1* m8;
};
struct C_3173a0_4 {
    unsigned sub_0023490(void*);
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_3173a0::f_3173a0() {
    void* x1_2;
    C_3173a0_1* x20_1;
    C_3173a0_1* x21_1;
    void* x2_1;
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        sub_0fac040();
        return;
    }
    x1_2 = m8;
    x2_1 = m10;
    C_3173a0_2 fr10;
    C_3173a0_3 fr0;
    fr10.sub_031a260(x1_2, x2_1);
    x20_1 = fr10.m8;
    fr0.m0 = fr10.m0;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_weak();
    }
    x20_1->sub_0313e80();
    sub_031afa0();
    sub_031b220();
    sub_031b6e0(&fr0);
    sub_031ba90();
    sub_031c140(&fr0);
    sub_031c840();
    sub_031cab0();
    sub_031cc60(&fr0);
    sub_031d1f0(&fr0);
    sub_031d820();
    sub_031daf0();
    sub_031dd30(&fr0);
    sub_031e2a0(&fr0);
    sub_031e510(&fr0);
    sub_031e8c0(&fr0);
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            ((Owner*)x20_1)->__release_weak();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    put<21>(&fr10, this);
    cw.on = false;
    x21_1 = fr10.m8;
    if (x21_1) {
        ((Owner*)x21_1)->__release_shared();
    }
    cw.on = true;
    v18();
    cw.on = false;
    if (x20_1) {
        ((Owner*)x20_1)->__release_weak();
    }
}
}

namespace at_317550 {
struct C_317550;
struct C_317550_1;
struct C_317550_2;
struct C_317550 {
    C_317550_2* sub_0022780(unsigned long);
    void sub_031af70();
    void f_317550();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
    char _110[0x1680];
    unsigned char m1790;
};
struct C_317550_1 {
    void sub_006f390(void*);
    void* m0;
    Owner* m8;
};
struct C_317550_2 {
    void* m0;
};
void C_317550::f_317550() {
    sub_031af70();
    m1790 = 0;
    unsigned long t2 = m100;
    if (m108 != t2) {
        unsigned long x20_1 = 0;
        do {
            C_317550_1 fr0;
            fr0.sub_006f390(sub_0022780(x20_1)->m0);
            void* x8_3 = fr0.m0;
            Owner* x21_1 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            bool x23_1 = isAlive((const void*)x8_3);
            if (x21_1) {
                x21_1->__release_shared();
            }
            Owner* x21_2 = fr0.m8;
            if (x21_2) {
                x21_2->__release_shared();
            }
            if (!x23_1) {
                unsigned long x8_7 = m100;
                x20_1 = x20_1 + 1;
                if ((long)(m108 - x8_7) >> 3 > x20_1) {
                    continue;
                }
            } else {
                break;
            }
            return;
        } while (1);
        m1790 = 1;
    }
}
}

namespace at_319930 {
struct C_319930;
struct C_319930_1;
struct C_319930_2;
struct C_319930_3;
struct C_319930_4;
struct C_319930_5;
struct C_319930_6;
struct C_319930_7;
struct C_319930 {
    void f_319930(unsigned long x1);
    char _0[0x8];
    C_319930_3* m8;
};
struct C_319930_1 {
    void sub_0319a80(unsigned);
    C_319930_4* m0;
    C_319930_5* m8;
};
struct C_319930_2 {
    void* m0;
    Owner* m8;
};
struct C_319930_3 {
    char _0[0x1730];
    C_319930_7* m1730;
};
struct C_319930_4 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x64];
    unsigned ma8;
    char _ac[0x1684];
    C_319930_6* m1730;
};
struct C_319930_5 {
    void sub_0313e80();
};
struct C_319930_6 {
    char _0[0x38];
    void* m38;
    Owner* m40;
};
struct C_319930_7 {
    void sub_0319b90(unsigned, void*);
};
void C_319930::f_319930(unsigned long x1) {
    C_319930_1 fr10;
    C_319930_2 fr0;
    C_319930_3* x20_1 = m8;
    fr10.sub_0319a80((unsigned)x1);
    C_319930_4* x8_1 = fr10.m0;
    C_319930_5* x19_1 = fr10.m8;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x19_1) {
        ((Owner*)x19_1)->__release_shared();
    }
    if (x21_1) {
        C_319930_4* x8_4 = fr10.m0;
        C_319930_6* x9_3 = x8_4->m1730;
        C_319930_7* x0_2 = x20_1->m1730;
        unsigned x1_1 = x8_4->ma8;
        void* x8_5 = x9_3->m38;
        Owner* x19_2 = x9_3->m40;
        if (x19_2) {
            x19_2->__add_shared();
            fr0.m0 = x8_5;
            fr0.m8 = x19_2;
            x19_2->__add_weak();
        } else {
            fr0.m8 = nullptr;
            fr0.m0 = x8_5;
        }
        x0_2->sub_0319b90(x1_1, &fr0);
        Owner* x0_3 = fr0.m8;
        if (x0_3) {
            x0_3->__release_weak();
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
    fr10.m8->sub_0313e80();
}
}

namespace at_31a010 {
struct C_31a010;
struct C_31a010_1;
struct C_31a010_2;
struct C_31a010_3;
struct C_31a010_4;
struct C_31a010_5;
struct C_31a010 {
    void f_31a010(void* x1);
    C_31a010_4* m0;
};
struct C_31a010_1 {
    void sub_0319a80(void*);
    C_31a010_2* m0;
    C_31a010_3* m8;
};
struct C_31a010_2 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x16ec];
    C_31a010_5* m1730;
};
struct C_31a010_3 {
    void sub_0313e80();
};
struct C_31a010_4 {
    unsigned char m0;
};
struct C_31a010_5 {
    char _0[0xd8];
    unsigned md8;
};
void C_31a010::f_31a010(void* x1) {
    C_31a010_1 fr0;
    fr0.sub_0319a80(x1);
    C_31a010_2* x8_1 = fr0.m0;
    C_31a010_3* x20_1 = fr0.m8;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    bool x21_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    if (x21_1 && fr0.m0->m1730->md8 != 0) {
        m0->m0 = 1;
    }
    fr0.m8->sub_0313e80();
}
}

namespace at_31edc0 {
struct C_31edc0_0;
struct C_31edc0_1;
struct C_31edc0_0 {
    char _0[0x1138];
    void* m1138;
};
struct C_31edc0_1 {
    C_31edc0_0* m0;
    Owner* m8;
};
void sub_00e84b0(void*, unsigned, unsigned);
void sub_0313e80(void*);
LOCAL void f_31edc0(C_31edc0_1* x0) {
    Owner* x19_1;
    C_31edc0_0* x20_2;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_00e84b0(x20_2->m1138, 0, 0);
    }
    sub_0313e80(x19_1);
}
}

namespace at_31efd0 {
struct C_31efd0_0;
struct C_31efd0_1;
struct C_31efd0_0 {
    char _0[0x14b8];
    unsigned m14b8;
};
struct C_31efd0_1 {
    C_31efd0_0* m0;
    Owner* m8;
};
void sub_0313e80(void*);
LOCAL void f_31efd0(C_31efd0_1* x0) {
    Owner* x19_1;
    C_31efd0_0* x20_2;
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
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m14b8 = 0;
    }
    sub_0313e80(x19_1);
}
}

}
// family 0x03136a0 _ZN3per9at_3136a08f_3136a0EPNS0_10C_3136a0_3E
// family 0x0314c70 _ZN3per9at_314c708C_314c708f_314c70Ev
// family 0x03173a0 _ZN3per9at_3173a08C_3173a08f_3173a0Ev
// family 0x0317550 _ZN3per9at_3175508C_3175508f_317550Ev
// family 0x0319930 _ZN3per9at_3199308C_3199308f_319930Em
// family 0x031a010 _ZN3per9at_31a0108C_31a0108f_31a010EPv
// family 0x031edc0 _ZN3per9at_31edc08f_31edc0EPNS0_10C_31edc0_1E
// family 0x031efd0 _ZN3per9at_31efd08f_31efd0EPNS0_10C_31efd0_1E
