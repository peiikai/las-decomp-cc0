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
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void lock(); void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_fb1160 {
struct C_fb1160;
struct C_fb1160_1;
struct C_fb1160 {
    void f_fb1160();
    char _0[0x8];
    C_fb1160_1* m8;
};
struct C_fb1160_1 {
    void sub_0fb1190();
    char _0[0x138];
    unsigned m138;
    unsigned m13c;
};
void C_fb1160::f_fb1160() {
    C_fb1160_1* x0_1 = m8;
    x0_1->m13c = x0_1->m13c - 1;
    unsigned t1 = x0_1->m138;
    x0_1->m138 = t1 - 1;
    if (t1 == 1) {
        x0_1->sub_0fb1190();
        return;
    }
}
}

namespace at_fb3c70 {
struct C_fb3c70;
struct C_fb3c70_2;
struct C_fb3c70_1;
struct C_fb3c70_3;
struct C_fb3c70 {
    void* f_fb3c70(C_fb3c70_3* x1);
    char _0[0x20];
    C_fb3c70_1* m20;
};
struct C_fb3c70_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_fb3c70_2* v3(void*);
};
struct C_fb3c70_1 {
    void* m0;
    char _8[0x8];
    C_fb3c70_2 m10;
    char _18[0x18];
    C_fb3c70_2* m30;
    char _38[0x8];
    void* m40;
};
struct C_fb3c70_3 {
    char _0[0x20];
    C_fb3c70_2* m20;
    char _28[0x8];
    void* m30;
};
extern char data_1c31900;
void* C_fb3c70::f_fb3c70(C_fb3c70_3* x1) {
    m20 = nullptr;
    C_fb3c70_1* x0_2 = (C_fb3c70_1*)::operator new(80);
    x0_2->m0 = &data_1c31900;
    C_fb3c70_2* x1_2 = &x0_2->m10;
    C_fb3c70_2* x0_3 = x1->m20;
    if (x0_3) {
        if ((void*)x1 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            [&]() INLINE noexcept { x0_3 = x0_3->v3(x1_2); }();
        } else {
            x0_2->m30 = x0_3;
            x1->m20 = nullptr;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    x0_2->m40 = x1->m30;
    m20 = x0_2;
    return x0_3;
}
}

namespace at_fb3e40 {
struct C_fb3e40;
struct C_fb3e40_2;
struct C_fb3e40_1;
struct C_fb3e40_3;
struct C_fb3e40 {
    void* f_fb3e40(C_fb3e40_3* x1);
    char _0[0x20];
    C_fb3e40_1* m20;
};
struct C_fb3e40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_fb3e40_2* v3(void*);
};
struct C_fb3e40_1 {
    void* m0;
    char _8[0x8];
    C_fb3e40_2 m10;
    char _18[0x18];
    C_fb3e40_2* m30;
};
struct C_fb3e40_3 {
    char _0[0x20];
    C_fb3e40_2* m20;
};
extern char data_1c318b8;
void* C_fb3e40::f_fb3e40(C_fb3e40_3* x1) {
    m20 = nullptr;
    C_fb3e40_1* x0_2 = (C_fb3e40_1*)::operator new(64);
    x0_2->m0 = &data_1c318b8;
    C_fb3e40_2* x1_2 = &x0_2->m10;
    C_fb3e40_2* x0_3 = x1->m20;
    if (x0_3) {
        if ((void*)x1 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            [&]() INLINE noexcept { x0_3 = x0_3->v3(x1_2); }();
        } else {
            x0_2->m30 = x0_3;
            x1->m20 = nullptr;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    m20 = x0_2;
    return x0_3;
}
}

namespace at_fb4110 {
struct C_fb4110;
struct C_fb4110_1;
struct C_fb4110_2;
struct C_fb4110_3;
struct C_fb4110_4;
struct C_fb4110 {
    bool f_fb4110(C_fb4110_4* x1);
    char _0[0x20];
    C_fb4110_1* m20;
};
struct C_fb4110_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_fb4110_2 {
    void* m0;
};
struct C_fb4110_3 {
    void* m0;
    Owner* m8;
};
struct C_fb4110_4 {
    void* m0;
    Owner* m8;
};
C_fb4110_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
bool C_fb4110::f_fb4110(C_fb4110_4* x1) {
    C_fb4110_1* x0_1;
    bool x0_2;
    C_fb4110_2* x0_7;
    Owner* x20_1;
    Owner* x8_2;
    C_fb4110_3 fr0;
    fr0.m0 = x1->m0;
    x8_2 = x1->m8;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
    }
    x0_1 = m20;
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        cw.on = true;
        x0_2 = x0_1->v6(&fr0);
        cw.on = false;
        x20_1 = fr0.m8;
        if (x20_1) {
            x20_1->__release_shared();
        }
        return x0_2;
    }
    x0_7 = lib___cxa_allocate_exception(8);
    x0_7->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

namespace at_fb4470 {
struct C_fb4470;
struct C_fb4470_1;
struct C_fb4470_2;
struct C_fb4470_3;
struct C_fb4470 {
    unsigned f_fb4470();
    char _0[0x20];
    C_fb4470_1* m20;
    char _28[0x8];
    C_fb4470_3* m30;
};
struct C_fb4470_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
};
struct C_fb4470_2 {
    void* m0;
};
struct C_fb4470_3 {
    unsigned char m0;
};
C_fb4470_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned C_fb4470::f_fb4470() {
    C_fb4470_1* x0_1 = m20;
    if (x0_1) {
        unsigned x0_3 = 1;
        if (x0_1->v6() >> 0 & 1) {
            m30->m0 = x0_3;
            x0_3 = 0;
        }
        return x0_3;
    }
    C_fb4470_2* x0_5 = lib___cxa_allocate_exception(8);
    x0_5->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_5, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_fb4820 {
struct C_fb4820_3;
struct C_fb4820;
struct C_fb4820_1;
struct C_fb4820_4;
struct C_fb4820_2;
struct C_fb4820_3 {
};
struct C_fb4820 {
    void f_fb4820(C_fb4820_2* x1);
    char _0[0x10];
    C_fb4820_3 m10;
    char _11[0x1f];
    C_fb4820_1* m30;
    char _38[0x8];
    void* m40;
};
struct C_fb4820_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
struct C_fb4820_4 {
};
struct C_fb4820_2 {
    void* m0;
    char _8[0x8];
    C_fb4820_4 m10;
    char _11[0x1f];
    void* m30;
    char _38[0x8];
    void* m40;
};
extern char data_1c31948;
void C_fb4820::f_fb4820(C_fb4820_2* x1) {
    x1->m0 = &data_1c31948;
    void* x1_1 = &x1->m10;
    C_fb4820_1* x0_1 = m30;
    if (x0_1) {
        if ((void*)&m10 == (void*)x0_1) {
            x1->m30 = x1_1;
            m30->v3(x1_1);
        } else {
            x1->m30 = x0_1->v2(x1_1);
        }
    } else {
        x1->m30 = nullptr;
    }
    x1->m40 = m40;
}
}

namespace at_fb4b90 {
struct C_fb4b90;
struct C_fb4b90_2;
struct C_fb4b90_1;
struct C_fb4b90_3;
struct C_fb4b90 {
    void* f_fb4b90(C_fb4b90_3* x1);
    char _0[0x20];
    C_fb4b90_1* m20;
};
struct C_fb4b90_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_fb4b90_2* v3(void*);
};
struct C_fb4b90_1 {
    void* m0;
    char _8[0x8];
    C_fb4b90_2 m10;
    char _18[0x18];
    C_fb4b90_2* m30;
    char _38[0x8];
    void* m40;
};
struct C_fb4b90_3 {
    char _0[0x20];
    C_fb4b90_2* m20;
    char _28[0x8];
    void* m30;
};
extern char data_1c31990;
void* C_fb4b90::f_fb4b90(C_fb4b90_3* x1) {
    m20 = nullptr;
    C_fb4b90_1* x0_2 = (C_fb4b90_1*)::operator new(80);
    x0_2->m0 = &data_1c31990;
    C_fb4b90_2* x1_2 = &x0_2->m10;
    C_fb4b90_2* x0_3 = x1->m20;
    if (x0_3) {
        if ((void*)x1 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            [&]() INLINE noexcept { x0_3 = x0_3->v3(x1_2); }();
        } else {
            x0_2->m30 = x0_3;
            x1->m20 = nullptr;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    x0_2->m40 = x1->m30;
    m20 = x0_2;
    return x0_3;
}
}

namespace at_fb4e70 {
struct C_fb4e70;
struct C_fb4e70_1;
struct C_fb4e70_2;
struct C_fb4e70_3;
struct C_fb4e70_4;
struct C_fb4e70 {
    unsigned f_fb4e70(C_fb4e70_4* x1);
    char _0[0x20];
    C_fb4e70_1* m20;
    char _28[0x8];
    C_fb4e70_2* m30;
};
struct C_fb4e70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(void*);
};
struct C_fb4e70_2 {
    void* m0;
    Owner* m8;
};
struct C_fb4e70_3 {
    void* m0;
};
struct C_fb4e70_4 {
    void* m0;
    Owner* m8;
};
C_fb4e70_3* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned C_fb4e70::f_fb4e70(C_fb4e70_4* x1) {
    unsigned x0_3;
    C_fb4e70_1* x0_1 = m20;
    if (x0_1) {
        if (x0_1->v6(x1)) {
            C_fb4e70_2* x8_3 = m30;
            void* x10_1 = x1->m0;
            Owner* x9_1 = x1->m8;
            if (x9_1) {
                x9_1->__add_shared();
            }
            x8_3->m0 = x10_1;
            Owner* x19_2 = x8_3->m8;
            x8_3->m8 = x9_1;
            if (x19_2) {
                x19_2->__release_shared();
            }
            x0_3 = 0;
        } else {
            x0_3 = 1;
        }
        return x0_3;
    }
    C_fb4e70_3* x0_7 = lib___cxa_allocate_exception(8);
    x0_7->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, (void*)(&lib__ZNSt9exceptionD2Ev));
}
}

namespace at_fb5170 {
struct C_fb5170;
struct C_fb5170_1;
struct C_fb5170 {
    void f_fb5170();
    char _0[0x8];
    C_fb5170_1* m8;
};
struct C_fb5170_1 {
    void sub_0fb1190();
    char _0[0x138];
    unsigned m138;
};
void C_fb5170::f_fb5170() {
    C_fb5170_1* x0_1 = m8;
    unsigned t1 = x0_1->m138;
    x0_1->m138 = t1 - 1;
    if (t1 == 1) {
        x0_1->sub_0fb1190();
        return;
    }
}
}

namespace at_fb6b70 {
struct C_fb6b70_3;
struct C_fb6b70;
struct C_fb6b70_1;
struct C_fb6b70_2;
struct C_fb6b70_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float v6(unsigned);
};
struct C_fb6b70 {
    float f_fb6b70();
    char _0[0x68];
    unsigned long m68;
    unsigned long m70;
    char _78[0x68];
    unsigned char me0;
    char _e1[0x7];
    C_fb6b70_3 me8;
};
struct C_fb6b70_1 {
    void sub_0fb6b70();
    char _0[0x140];
    void* m140;
};
struct C_fb6b70_2 {
    C_fb6b70_1* m0;
    Owner* m8;
};
float C_fb6b70::f_fb6b70() {
    float s0;
    C_fb6b70_1* x0_2;
    Owner* x20_1;
    unsigned long x21_1;
    unsigned long x8_3;
    C_fb6b70_2* x8_5;
    unsigned long x9_2;
    if (me0 == 0) {
        me0 = 1;
        x8_3 = m68;
        x9_2 = m70 - x8_3;
        if ((int)(x9_2 >> 4) >= 1) {
            x21_1 = 0;
            do {
                x8_5 = (C_fb6b70_2*)((char*)x8_3 + (x21_1 << 4));
                x0_2 = x8_5->m0;
                x20_1 = x8_5->m8;
                if (x20_1) {
                    x20_1->__add_shared();
                }
                if (!x0_2->m140) {
                    {
                    auto c4_ = [&]() INLINE {
                        if (x20_1) {
                            x20_1->__release_shared();
                        }
                    };
                    Guard<decltype(c4_)> c4{c4_, true};
                    x0_2->sub_0fb6b70();
                    c4.on = false;
                    }
                }
                if (x20_1) {
                    x20_1->__release_shared();
                }
                x21_1 = x21_1 + 1;
                if ((long)x21_1 < (long)(x9_2 << 28) >> 32) {
                    x8_3 = m68;
                    continue;
                }
                break;
            } while (1);
        }
        return itself(me8).v6(0);
    }
    return s0;
}
}

namespace at_fb6d30 {
struct C_fb6d30;
struct C_fb6d30_1;
struct C_fb6d30_2;
struct C_fb6d30 {
    void f_fb6d30();
    char _0[0x8];
    C_fb6d30_2* m8;
};
struct C_fb6d30_1 {
    char _0[0x90];
    unsigned m90;
};
struct C_fb6d30_2 {
    C_fb6d30_1* m0;
};
void C_fb6d30::f_fb6d30() {
    C_fb6d30_1* x8_2 = m8->m0;
    x8_2->m90 = x8_2->m90 - 1;
}
}

namespace at_fb7c40 {
struct C_fb7c40;
struct C_fb7c40_1;
struct C_fb7c40_2;
struct C_fb7c40_3;
struct C_fb7c40_4;
struct C_fb7c40_5;
struct C_fb7c40 {
    void f_fb7c40(C_fb7c40_5* x1);
    C_fb7c40_1* m0;
    C_fb7c40_2* m8;
};
struct C_fb7c40_1 {
    void sub_0fb7db0(void*);
};
struct C_fb7c40_2 {
    void sub_0fb7ec0() noexcept;
};
struct C_fb7c40_3 {
    void sub_0fb7d40();
    C_fb7c40_1* m0;
    C_fb7c40_2* m8;
};
struct C_fb7c40_4 {
    void sub_0fab300(void*, void*);
    char _0[0x8];
    Owner* m8;
};
struct C_fb7c40_5 {
    char _0[0x8];
    void* m8;
    void* m10;
};
void sub_0fb7ec0(void*) noexcept;
void C_fb7c40::f_fb7c40(C_fb7c40_5* x1) {
    void* x1_1;
    C_fb7c40_1* x20_1;
    Owner* x20_2;
    void* x2_1;
    C_fb7c40_1* x8_2;
    C_fb7c40_2* x9_2;
    C_fb7c40_3 fr10;
    C_fb7c40_4 fr0;
    fr10.sub_0fb7d40();
    x20_1 = fr10.m0;
    x1_1 = x1->m8;
    x2_1 = x1->m10;
    {
    auto c11_ = [&]() INLINE {
        fr10.m8->sub_0fb7ec0();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    fr0.sub_0fab300(x1_1, x2_1);
    c11.on = false;
    }
    {
    auto c12_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
        fr10.m8->sub_0fb7ec0();
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x20_1->sub_0fb7db0(&fr0);
    c12.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x8_2 = fr10.m0;
    x9_2 = fr10.m8;
    m0 = x8_2;
    m8 = x9_2;
    sub_0fb7ec0(nullptr);
}
}

namespace at_fb7db0 {
struct C_fb7db0;
struct C_fb7db0_1;
struct C_fb7db0_2;
struct C_fb7db0_3;
struct C_fb7db0_4;
struct C_fb7db0_5;
struct C_fb7db0 {
    void f_fb7db0(C_fb7db0_5* x1);
    char _0[0x8];
    C_fb7db0_3* m8;
    Owner* m10;
    char _18[0x58];
    unsigned m70;
};
struct C_fb7db0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned v4(void*);
};
struct C_fb7db0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_fb7db0_3 {
    char _0[0xf8];
    C_fb7db0_1* mf8;
};
struct C_fb7db0_4 {
    void* m0;
    C_fb7db0* m8;
    char _10[0x10];
    C_fb7db0_2* m20;
    char _28[0x8];
};
struct C_fb7db0_5 {
    C_fb7db0_3* m0;
    Owner* m8;
};
extern char data_1c31b88;
void C_fb7db0::f_fb7db0(C_fb7db0_5* x1) {
    C_fb7db0_1* x0_1;
    unsigned x0_2;
    C_fb7db0_2* x0_3p;
    Owner* x20_1;
    Owner* x8_1;
    C_fb7db0_3* x9_1;
    C_fb7db0_4 fr0;
    x9_1 = x1->m0;
    x8_1 = x1->m8;
    if (x8_1) {
        x8_1->__add_shared();
    }
    x20_1 = m10;
    m8 = x9_1;
    m10 = x8_1;
    if (x20_1) {
        x20_1->__release_shared();
    }
    fr0.m0 = &data_1c31b88;
    fr0.m8 = this;
    fr0.m20 = (C_fb7db0_2*)&fr0;
    x0_1 = m8->mf8;
    {
    auto c4_ = [&]() INLINE {
        C_fb7db0_2* x0_7e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_7e) {
            x0_7e->v4();
        } else {
            if (x0_7e) {
                x0_7e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2 = x0_1->v4(&fr0);
    c4.on = false;
    }
    m70 = x0_2;
    x0_3p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_3p) {
        x0_3p->v4();
    } else {
        if (x0_3p) {
            x0_3p->v5();
        }
    }
}
}

namespace at_fb7fb0 {
struct C_fb7fb0;
struct C_fb7fb0_3;
struct C_fb7fb0_1;
struct C_fb7fb0_2;
struct C_fb7fb0 {
    void f_fb7fb0(C_fb7fb0_2* x1);
    char _0[0x8];
    C_fb7fb0_1* m8;
};
struct C_fb7fb0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_fb7fb0_1 {
    void sub_0fb8000();
    char _0[0x18];
    C_fb7fb0_3 m18;
};
struct C_fb7fb0_2 {
    unsigned char m0;
};
void C_fb7fb0::f_fb7fb0(C_fb7fb0_2* x1) {
    C_fb7fb0_1* x19_1 = m8;
    unsigned x20_1 = x1->m0;
    itself(x19_1->m18).v6(x20_1);
    if (x20_1 != 0) {
        x19_1->sub_0fb8000();
        return;
    }
}
}

namespace at_fb8000 {
struct C_fb8000;
struct C_fb8000_1;
struct C_fb8000_2;
struct C_fb8000_3;
struct C_fb8000 {
    void f_fb8000();
    char _0[0x8];
    C_fb8000_1* m8;
    Owner* m10;
    char _18[0x18];
    void* m30;
    C_fb8000_3* m38;
    void* m40;
    unsigned m48;
    char _4c[0x4];
    std::__1::recursive_mutex m50;
    char _51[0x1f];
    unsigned m70;
};
struct C_fb8000_1 {
    char _0[0xf8];
    C_fb8000_2* mf8;
};
struct C_fb8000_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_fb8000_3 {
    void sub_00a94a0();
};
void C_fb8000::f_fb8000() {
    C_fb8000_1* x8_1 = m8;
    if (x8_1) {
        unsigned x1_1 = m70;
        if (x1_1 != 0) {
            C_fb8000_2* x0_1 = x8_1->mf8;
            x0_1->v5(x1_1);
            m70 = 0;
        }
    }
    m8 = nullptr;
    Owner* x20_1 = m10;
    m10 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m50.lock();
    __atomic_store_n(&m48, 0, __ATOMIC_RELEASE);
    m38->sub_00a94a0();
    m38 = nullptr;
    m40 = nullptr;
    m30 = &m38;
    m50.unlock();
}
}

namespace at_fb8190 {
struct C_fb8190_2;
struct C_fb8190;
struct C_fb8190_1;
struct C_fb8190_3;
struct C_fb8190_2 {
    void sub_00a9550() noexcept;
    void* m0;
};
struct C_fb8190 {
    void sub_0fb8000();
    void f_fb8190() noexcept;
    void* m0;
    char _8[0x8];
    C_fb8190_1* m10;
    C_fb8190_2 m18;
    void* m20;
    void* m28;
    char _30[0x8];
    C_fb8190_3* m38;
    char _40[0x10];
    std::__1::recursive_mutex m50;
};
struct C_fb8190_1 {
    void sub_00b9c40() noexcept;
};
struct C_fb8190_3 {
    void sub_00a94a0() noexcept;
};
extern char data_1b59008;
extern char data_1b59050;
extern char data_1b59098;
extern char data_1c31c08;
void C_fb8190::f_fb8190() noexcept {
    C_fb8190_1* x19_2;
    m0 = &data_1c31c08;
    auto cw_ = [&]() INLINE {
        m18.sub_00a9550();
        m10->sub_00b9c40();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fb8000();
    cw.on = false;
    m18.m0 = &data_1b59008;
    m50.~recursive_mutex();
    m38->sub_00a94a0();
    m18.m0 = &data_1b59050;
    m20 = &data_1b59098;
    m28 = nullptr;
    x19_2 = m10;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_fb8280 {
struct Own;
struct C_fb8280;
struct C_fb8280_2;
struct C_fb8280_1;
struct C_fb8280 {
    void* f_fb8280() noexcept;
    char _0[0x8];
    C_fb8280_1* m8;
    void* m10;
};
struct C_fb8280_2 {
};
struct C_fb8280_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_fb8280_2 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
extern char data_1cc6e10;
void* C_fb8280::f_fb8280() noexcept {
    void* x0_5;
    C_fb8280_1* x19_2;
    void* x20_1;
    C_fb8280_1* x8_1;
    x8_1 = m8;
    x20_1 = m10;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        x19_2 = m8;
        if (x19_2->me0 != 0) {
            x19_2->sub_0fb63e0();
        }
        x0_5 = &x19_2->mb0;
    } else {
        x0_5 = &data_1cc6e10;
    }
    return x0_5;
}
}

namespace at_fb8e20 {
struct C_fb8e20;
struct C_fb8e20_1;
struct C_fb8e20_2;
struct C_fb8e20_3;
struct C_fb8e20_4;
struct C_fb8e20_5;
struct C_fb8e20 {
    void f_fb8e20() noexcept;
    char _0[0x8];
    C_fb8e20_4* m8;
    C_fb8e20_1* m10;
    C_fb8e20_5* m18;
    char _20[0x4];
    unsigned m24;
};
struct C_fb8e20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual C_fb8e20_2* v3();
};
struct C_fb8e20_2 {
    char _0[0x8];
    C_fb8e20_3* m8;
};
struct C_fb8e20_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_fb8e20_4 {
    void sub_00b9c40() noexcept;
};
struct C_fb8e20_5 {
    void sub_0fb8dc0() noexcept;
};
void C_fb8e20::f_fb8e20() noexcept {
    C_fb8e20_1* x0_1;
    C_fb8e20_2* x0_2;
    C_fb8e20_3* x0_3;
    C_fb8e20_4* x19_2;
    unsigned x20_1;
    C_fb8e20_5* x20_2;
    x0_1 = m10;
    auto cw_ = [&]() INLINE {
        m18->sub_0fb8dc0();
        m8->sub_00b9c40();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        x20_1 = m24;
        if (x20_1 != 0) {
            cw.on = true;
            x0_2 = x0_1->v3();
            cw.on = false;
            x0_3 = x0_2->m8;
            cw.on = true;
            x0_3->v5(x20_1);
            cw.on = false;
        }
    }
    x20_2 = m18;
    if (x20_2) {
        ((Owner*)x20_2)->__release_shared();
    }
    x19_2 = m8;
    if (x19_2) {
        ((Owner*)x19_2)->__release_shared();
    }
}
}

namespace at_fb95c0 {
struct C_fb95c0 {
    void sub_0fb9120(void*);
    void f_fb95c0();
};
extern char data_1c31c70;
void C_fb95c0::f_fb95c0() {
    sub_0fb9120(&data_1c31c70);
}
}

namespace at_fb95d0 {
struct C_fb95d0 {
    void sub_0fb9120(void*);
    void f_fb95d0();
};
extern char data_1c31c70;
void C_fb95d0::f_fb95d0() {
    sub_0fb9120(&data_1c31c70);
    ::operator delete(this);
}
}

namespace at_fb9600 {
struct C_fb9600_0 {
    void* m0;
};
void sub_0fb9120(unsigned long, void*);
extern char data_1c31c70;
void f_fb9600(C_fb9600_0* x0) {
    sub_0fb9120((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1c31c70);
}
}

namespace at_fb9620 {
struct C_fb9620_0 {
    void* m0;
};
void sub_0fb9120(unsigned long, void*);
extern char data_1c31c70;
void f_fb9620(C_fb9620_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_0fb9120(x19_1, &data_1c31c70);
    ::operator delete((void*)x19_1);
}
}

namespace at_fb9a60 {
struct C_fb9a60_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_fb9a60_0() {}
    C_fb9a60_0(const C_fb9a60_0&);
};
C_fb9a60_0 f_fb9a60(void* x0, void* x1) {
    C_fb9a60_0 result;
    result.sub_00081b0(5122, 65536, x1);
    return result;
}
}

namespace at_fb9a80 {
struct C_fb9a80_0 {
    void sub_00081b0(unsigned, unsigned, void*);
    C_fb9a80_0() {}
    C_fb9a80_0(const C_fb9a80_0&);
};
C_fb9a80_0 f_fb9a80(void* x0, void* x1) {
    C_fb9a80_0 result;
    result.sub_00081b0(4866, 65536, x1);
    return result;
}
}

}
// family 0x0fb1160 _ZN3per9at_fb11608C_fb11608f_fb1160Ev
// family 0x0fb3c70 _ZN3per9at_fb3c708C_fb3c708f_fb3c70EPNS0_10C_fb3c70_3E
// family 0x0fb3e40 _ZN3per9at_fb3e408C_fb3e408f_fb3e40EPNS0_10C_fb3e40_3E
// family 0x0fb4110 _ZN3per9at_fb41108C_fb41108f_fb4110EPNS0_10C_fb4110_4E
// family 0x0fb4470 _ZN3per9at_fb44708C_fb44708f_fb4470Ev
// family 0x0fb4820 _ZN3per9at_fb48208C_fb48208f_fb4820EPNS0_10C_fb4820_2E
// family 0x0fb4b90 _ZN3per9at_fb4b908C_fb4b908f_fb4b90EPNS0_10C_fb4b90_3E
// family 0x0fb4e70 _ZN3per9at_fb4e708C_fb4e708f_fb4e70EPNS0_10C_fb4e70_4E
// family 0x0fb5170 _ZN3per9at_fb51708C_fb51708f_fb5170Ev
// family 0x0fb6b70 _ZN3per9at_fb6b708C_fb6b708f_fb6b70Ev
// family 0x0fb6d30 _ZN3per9at_fb6d308C_fb6d308f_fb6d30Ev
// family 0x0fb7c40 _ZN3per9at_fb7c408C_fb7c408f_fb7c40EPNS0_10C_fb7c40_5E
// family 0x0fb7db0 _ZN3per9at_fb7db08C_fb7db08f_fb7db0EPNS0_10C_fb7db0_5E
// family 0x0fb7fb0 _ZN3per9at_fb7fb08C_fb7fb08f_fb7fb0EPNS0_10C_fb7fb0_2E
// family 0x0fb8000 _ZN3per9at_fb80008C_fb80008f_fb8000Ev
// family 0x0fb8190 _ZN3per9at_fb81908C_fb81908f_fb8190Ev
// family 0x0fb8280 _ZN3per9at_fb82808C_fb82808f_fb8280Ev
// family 0x0fb8e20 _ZN3per9at_fb8e208C_fb8e208f_fb8e20Ev
// family 0x0fb95c0 _ZN3per9at_fb95c08C_fb95c08f_fb95c0Ev
// family 0x0fb95d0 _ZN3per9at_fb95d08C_fb95d08f_fb95d0Ev
// family 0x0fb9600 _ZN3per9at_fb96008f_fb9600EPNS0_10C_fb9600_0E
// family 0x0fb9620 _ZN3per9at_fb96208f_fb9620EPNS0_10C_fb9620_0E
// family 0x0fb9a60 _ZN3per9at_fb9a608f_fb9a60EPvS1_
// family 0x0fb9a80 _ZN3per9at_fb9a808f_fb9a80EPvS1_
