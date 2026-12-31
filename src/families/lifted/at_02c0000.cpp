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
namespace at_2c0770 {
struct C_2c0770;
struct C_2c0770_1;
struct C_2c0770_2;
struct C_2c0770 {
    void sub_02c14c0(void*);
    void f_2c0770();
};
struct C_2c0770_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_2c0770_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_2c0770_1* m20;
    char _28[0x8];
};
extern char data_1b73b70;
void C_2c0770::f_2c0770() {
    C_2c0770_1* x0_1p;
    C_2c0770_2 fr0;
    fr0.m0 = &data_1b73b70;
    fr0.m8 = nullptr;
    fr0.m20 = (C_2c0770_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_2c0770_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_02c14c0(&fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_2c0be0 {
struct C_2c0be0_3;
struct C_2c0be0;
struct C_2c0be0_1;
struct C_2c0be0_2;
struct C_2c0be0_3 {
    void sub_02c0c50();
};
struct C_2c0be0 {
    void f_2c0be0(void* x1, C_2c0be0_2* x2);
    char _0[0x8];
    C_2c0be0_3 m8;
};
struct C_2c0be0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_2c0be0_2 {
    void* m0;
    C_2c0be0_1* m8;
};
void C_2c0be0::f_2c0be0(void* x1, C_2c0be0_2* x2) {
    C_2c0be0_1* x19_1 = x2->m8;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    m8.sub_02c0c50();
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2();
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_2c1400 {
struct C_2c1400_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02b75a0(void*);
void sub_02bc960(void*, unsigned);
LOCAL void f_2c1400(C_2c1400_0* x0) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02bc960(((char*)x21_1 + 4080), 1);
    }
    sub_02b75a0(x19_1);
}
}

namespace at_2c14c0 {
struct C_2c14c0_6;
struct C_2c14c0;
struct C_2c14c0_1;
struct C_2c14c0_2;
struct C_2c14c0_3;
struct C_2c14c0_4;
struct C_2c14c0_5;
struct C_2c14c0_6 {
};
struct C_2c14c0 {
    unsigned sub_02c0d20();
    unsigned sub_02c15a0();
    void f_2c14c0(C_2c14c0_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_2c14c0_6 m130;
};
struct C_2c14c0_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_2c14c0_4* m20;
    char _28[0x8];
};
struct C_2c14c0_2 {
    char _0[0x20];
    C_2c14c0_3* m20;
};
struct C_2c14c0_3 {
    virtual void v0();
    virtual void v1();
    virtual C_2c14c0_4* v2();
    virtual void v3(void*);
};
struct C_2c14c0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_2c14c0_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1caecd0;
void C_2c14c0::f_2c14c0(C_2c14c0_5* x1) {
    C_2c14c0_1 fr0;
    if (sub_02c0d20() >> 0 & 1 && sub_02c15a0() >> 0 & 1) {
        m120 = 36;
        void* x19_2 = &m130;
        C_2c14c0_2* x8_3 = (C_2c14c0_2*)(!x1->m20 ? (char*)&data_1caecd0 : (char*)x1);
        C_2c14c0_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_2c14c0_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_2c14c0_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_2c75f0 {
struct C_2c75f0;
struct C_2c75f0_1;
struct C_2c75f0 {
    void f_2c75f0();
    char _0[0x1310];
    C_2c75f0_1* m1310;
    C_2c75f0_1* m1318;
};
struct C_2c75f0_1 {
    char _0[0x8];
    Owner* m8;
};
void C_2c75f0::f_2c75f0() {
    C_2c75f0_1* x21_1;
    C_2c75f0_1* x20_1 = m1310;
    C_2c75f0_1* x8_1 = m1318;
    if (x8_1 != x20_1) {
        do {
            Owner* x0_1 = x8_1[-1].m8;
            x21_1 = x8_1 - 1;
            if (x0_1) {
                x0_1->__release_weak();
            }
            x8_1 = x21_1;
        } while (x20_1 != x21_1);
    }
    m1318 = x20_1;
}
}

namespace at_2c7e00 {
struct C_2c7e00_0 {
    void* m0;
    void* m8;
    Owner* m10;
};
void sub_02b75a0(void*);
void sub_02bc960(void*, unsigned);
LOCAL void f_2c7e00(C_2c7e00_0* x0) {
    Owner* x19_1;
    void* x21_1;
    void* x9_1;
    Owner* x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x9_1 = nullptr;
    } else {
        x9_1 = x0->m8;
    }
    if (isAlive(Copy((const void*)x9_1, (Owner*)x19_1))) {
        sub_02bc960(((char*)x21_1 + 4080), 2);
    }
    sub_02b75a0(x19_1);
}
}

}
// family 0x02c0770 _ZN3per9at_2c07708C_2c07708f_2c0770Ev
// family 0x02c0be0 _ZN3per9at_2c0be08C_2c0be08f_2c0be0EPvPNS0_10C_2c0be0_2E
// family 0x02c1400 _ZN3per9at_2c14008f_2c1400EPNS0_10C_2c1400_0E
// family 0x02c14c0 _ZN3per9at_2c14c08C_2c14c08f_2c14c0EPNS0_10C_2c14c0_5E
// family 0x02c75f0 _ZN3per9at_2c75f08C_2c75f08f_2c75f0Ev
// family 0x02c7e00 _ZN3per9at_2c7e008f_2c7e00EPNS0_10C_2c7e00_0E
