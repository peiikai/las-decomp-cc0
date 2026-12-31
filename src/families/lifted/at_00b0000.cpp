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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; ~mutex(); };
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_b01e0 {
struct C_b01e0;
struct C_b01e0_2;
struct C_b01e0_1;
struct C_b01e0_3;
struct C_b01e0_4;
struct C_b01e0 {
    void f_b01e0(C_b01e0_4* x1);
    char _0[0x20];
    C_b01e0_1* m20;
};
struct C_b01e0_2 {
    void* m0;
};
struct C_b01e0_1 {
    void* m0;
    C_b01e0_2 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
struct C_b01e0_3 {
    void* m0;
};
struct C_b01e0_4 {
    char _0[0x20];
    unsigned long m20;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_b01e0_3* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1b59ed0;
void C_b01e0::f_b01e0(C_b01e0_4* x1) {
    C_b01e0_1* x0_2;
    C_b01e0_2* x0_3;
    C_b01e0_3* x0_5;
    unsigned long x2_1;
    m20 = nullptr;
    x0_2 = (C_b01e0_1*)::operator new(48);
    [&]() INLINE noexcept {
    x0_2->m0 = &data_1b59ed0;
    x0_3 = &x0_2->m8;
    x0_3->m0 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m28 = 0;
    x0_2->m20 = nullptr;
    x0_2->m18 = nullptr;
    x2_1 = x1->m20;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_5 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        cw.on = false;
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0_2->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_3, x1, x2_1);
        x0_3 = (C_b01e0_2*)((unsigned long)((char*)x0_2 + x0_2->m28) + 8);
    }
    *(unsigned char*)x0_3 = 0;
    m20 = x0_2;
    }();
}
}

namespace at_b02c0 {
struct C_b02c0;
struct C_b02c0_2;
struct C_b02c0_1;
struct C_b02c0_3;
struct C_b02c0_4;
struct C_b02c0 {
    void f_b02c0(C_b02c0_4* x1);
    char _0[0x20];
    C_b02c0_1* m20;
};
struct C_b02c0_2 {
    void* m0;
};
struct C_b02c0_1 {
    void* m0;
    C_b02c0_2 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
struct C_b02c0_3 {
    void* m0;
};
struct C_b02c0_4 {
    char _0[0x20];
    unsigned long m20;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_b02c0_3* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1b59e88;
void C_b02c0::f_b02c0(C_b02c0_4* x1) {
    C_b02c0_1* x0_2;
    C_b02c0_2* x0_3;
    C_b02c0_3* x0_5;
    unsigned long x2_1;
    m20 = nullptr;
    x0_2 = (C_b02c0_1*)::operator new(48);
    [&]() INLINE noexcept {
    x0_2->m0 = &data_1b59e88;
    x0_3 = &x0_2->m8;
    x0_3->m0 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m28 = 0;
    x0_2->m20 = nullptr;
    x0_2->m18 = nullptr;
    x2_1 = x1->m20;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_5 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        cw.on = false;
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0_2->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_3, x1, x2_1);
        x0_3 = (C_b02c0_2*)((unsigned long)((char*)x0_2 + x0_2->m28) + 8);
    }
    *(unsigned char*)x0_3 = 0;
    m20 = x0_2;
    }();
}
}

namespace at_b0780 {
struct C_b0780 {
    void sub_00b0a60(void*);
    void f_b0780();
};
extern char data_1b59438;
void C_b0780::f_b0780() {
    sub_00b0a60(&data_1b59438);
}
}

namespace at_b0790 {
struct C_b0790 {
    void sub_00b0a60(void*);
    void f_b0790();
};
extern char data_1b59438;
void C_b0790::f_b0790() {
    sub_00b0a60(&data_1b59438);
    ::operator delete(this);
}
}

namespace at_b07d0 {
struct C_b07d0 {
    unsigned long f_b07d0();
    char _0[0xa0];
    unsigned ma0;
};
unsigned long C_b07d0::f_b07d0() {
    return (unsigned long)(__atomic_load_n(&ma0, __ATOMIC_ACQUIRE) == 0);
}
}

namespace at_b07f0 {
struct C_b07f0_6;
struct C_b07f0_4;
struct C_b07f0_5;
struct C_b07f0;
struct C_b07f0_1;
struct C_b07f0_2;
struct C_b07f0_3;
struct C_b07f0_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b07f0_4 {
};
struct C_b07f0_5 {
};
struct C_b07f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    void f_b07f0();
    char _8[0x8];
    C_b07f0_4 m10;
    char _11[0x1f];
    C_b07f0_2* m30;
    char _38[0x8];
    C_b07f0_5 m40;
    char _41[0x1f];
    C_b07f0_3* m60;
    char _68[0x8];
    C_b07f0_6 m70;
    char _78[0x58];
    std::__1::mutex md0;
};
struct C_b07f0_1 {
    void* m0;
};
struct C_b07f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6();
};
struct C_b07f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
C_b07f0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_b07f0::f_b07f0() {
    C_b07f0_1* x0_11;
    bool x0_3;
    C_b07f0_2* x0_4;
    bool x0_5;
    C_b07f0_2* x0_7p;
    C_b07f0_3* x0_8p;
    md0.lock();
    auto cw_ = [&]() INLINE {
        md0.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_3 = v3();
    cw.on = false;
    if (!x0_3) {
        x0_4 = m30;
        if (x0_4) {
            cw.on = true;
            x0_5 = x0_4->v6();
            cw.on = false;
            if (x0_5) {
                x0_7p = m30;
                m30 = nullptr;
                if ((void*)&m10 != (void*)x0_7p) {
                    if (x0_7p) {
                        x0_7p->v5();
                    }
                } else {
                    x0_7p->v4();
                }
                x0_8p = m60;
                m60 = nullptr;
                if ((void*)&m40 != (void*)x0_8p) {
                    if (x0_8p) {
                        x0_8p->v5();
                    }
                } else {
                    x0_8p->v4();
                }
                cw.on = true;
                itself(m70).v6();
                cw.on = false;
            }
            md0.unlock();
            return;
        }
        x0_11 = lib___cxa_allocate_exception(8);
        x0_11->m0 = &data_1b50240;
        cw.on = true;
        lib___cxa_throw((unsigned)(unsigned long)x0_11, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        cw.on = false;
        return;
    }
    md0.unlock();
}
}

namespace at_b0900 {
struct C_b0900;
struct C_b0900_1;
struct C_b0900_2;
struct C_b0900 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6();
    void f_b0900();
    char _8[0x58];
    C_b0900_1* m60;
    char _68[0x60];
    unsigned char mc8;
    char _c9[0x7];
    std::__1::mutex md0;
};
struct C_b0900_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_b0900_2 {
    void* m0;
};
C_b0900_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void C_b0900::f_b0900() {
    bool x0_3;
    bool x0_6;
    C_b0900_1* x0_7;
    C_b0900_2* x0_9;
    md0.lock();
    auto cw_ = [&]() INLINE {
        md0.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_3 = v3();
    cw.on = false;
    if (x0_3) {
        md0.unlock();
        return;
    }
    cw.on = true;
    x0_6 = v6();
    cw.on = false;
    if (!x0_6) {
        __atomic_store_n(&mc8, 1, __ATOMIC_RELEASE);
        x0_7 = m60;
        if (x0_7) {
            cw.on = true;
            x0_7->v6();
            cw.on = false;
            md0.unlock();
            return;
        }
        x0_9 = lib___cxa_allocate_exception(8);
        x0_9->m0 = &data_1b50240;
        cw.on = true;
        lib___cxa_throw((unsigned)(unsigned long)x0_9, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
        cw.on = false;
        return;
    }
    md0.unlock();
}
}

namespace at_b09c0 {
struct C_b09c0 {
    unsigned f_b09c0();
    char _0[0xc8];
    unsigned char mc8;
};
unsigned C_b09c0::f_b09c0() {
    return __atomic_load_n(&mc8, __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_b09d0 {
struct C_b09d0_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1b59438;
void f_b09d0(C_b09d0_0* x0) {
    sub_00b0a60((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1b59438);
}
}

namespace at_b09f0 {
struct C_b09f0_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1b59438;
void f_b09f0(C_b09f0_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_00b0a60(x19_1, &data_1b59438);
    ::operator delete((void*)x19_1);
}
}

namespace at_b0a30 {
struct C_b0a30_0 {
    void* m0;
};
void sub_00b0900(unsigned long);
void f_b0a30(C_b0a30_0* x0) {
    sub_00b0900((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32))));
}
}

namespace at_b0a40 {
struct C_b0a40_0 {
    void* m0;
};
unsigned f_b0a40(C_b0a40_0* x0) {
    return __atomic_load_n((unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 200), __ATOMIC_ACQUIRE) & 1;
}
}

namespace at_b0a60 {
struct C_b0a60_0;
struct C_b0a60_1;
struct C_b0a60_5;
struct C_b0a60_4;
struct C_b0a60_2;
struct C_b0a60_3;
struct C_b0a60_6;
struct C_b0a60_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_b0a60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_b0a60_5 {
};
struct C_b0a60_4 {
};
struct C_b0a60_2 {
    void* m0;
    char _8[0x8];
    C_b0a60_4 m10;
    char _11[0x1f];
    C_b0a60_1* m30;
    char _38[0x8];
    C_b0a60_5 m40;
    char _41[0x1f];
    C_b0a60_0* m60;
    char _68[0x8];
    void* m70;
    void* m78;
    void* m80;
    char _88[0x8];
    C_b0a60_6* m90;
    char _98[0x10];
    std::__1::recursive_mutex ma8;
    char _a9[0x27];
    std::__1::mutex md0;
};
struct C_b0a60_3 {
    void* m0;
    char _8[0x28];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};
struct C_b0a60_6 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void f_b0a60(C_b0a60_2* x0, C_b0a60_3* x1) {
    void* x8_1 = x1->m0;
    x0->m0 = x8_1;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_1 - 64)) = x1->m30;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 48)) = x1->m38;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 72)) = x1->m40;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 80)) = x1->m48;
    x0->md0.~mutex();
    x0->m70 = &data_1b59608;
    x0->ma8.~recursive_mutex();
    x0->m90->sub_00b0b60();
    C_b0a60_0* x0_4p = x0->m60;
    x0->m70 = &data_1b59650;
    x0->m78 = &data_1b59698;
    x0->m80 = nullptr;
    if ((void*)&x0->m40 == (void*)x0_4p) {
        x0_4p->v4();
    } else {
        if (x0_4p) {
            x0_4p->v5();
        }
    }
    C_b0a60_1* x0_5p = x0->m30;
    if ((void*)&x0->m10 != (void*)x0_5p) {
        if (!x0_5p) {
            return;
        }
        x0_5p->v5();
        return;
    }
    x0_5p->v4();
}
}

namespace at_b0c60 {
struct C_b0c60;
struct C_b0c60_1;
struct C_b0c60 {
    void f_b0c60();
    void* m0;
    char _8[0x18];
    C_b0c60_1* m20;
    char _28[0x10];
    std::__1::recursive_mutex m38;
};
struct C_b0c60_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
void C_b0c60::f_b0c60() {
    m0 = &data_1b59608;
    m38.~recursive_mutex();
    m20->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_b1a80 {
struct C_b1a80_3;
struct C_b1a80;
struct C_b1a80_4;
struct C_b1a80_1;
struct C_b1a80_2;
struct C_b1a80_3 {
};
struct C_b1a80 {
    void* f_b1a80();
    char _0[0x10];
    C_b1a80_3 m10;
    char _11[0x1f];
    C_b1a80_2* m30;
    char _38[0x8];
    void* m40;
};
struct C_b1a80_4 {
};
struct C_b1a80_1 {
    void* m0;
    char _8[0x8];
    C_b1a80_4 m10;
    char _11[0x1f];
    void* m30;
    char _38[0x8];
    void* m40;
};
struct C_b1a80_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
extern char data_1b596f8;
void* C_b1a80::f_b1a80() {
    C_b1a80_1* x0_2;
    C_b1a80_2* x0_3;
    void* x0_5;
    void* x1_2;
    x0_2 = (C_b1a80_1*)::operator new(80);
    x0_2->m0 = &data_1b596f8;
    x1_2 = &x0_2->m10;
    x0_3 = m30;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        if ((void*)&m10 == (void*)x0_3) {
            x0_2->m30 = x1_2;
            cw.on = true;
            x0_3->v3(x1_2);
            cw.on = false;
        } else {
            cw.on = true;
            x0_5 = x0_3->v2(x1_2);
            cw.on = false;
            x0_2->m30 = x0_5;
        }
    } else {
        x0_2->m30 = nullptr;
    }
    x0_2->m40 = m40;
    return x0_2;
}
}

namespace at_b1b20 {
struct C_b1b20_3;
struct C_b1b20;
struct C_b1b20_1;
struct C_b1b20_4;
struct C_b1b20_2;
struct C_b1b20_3 {
};
struct C_b1b20 {
    void f_b1b20(C_b1b20_2* x1);
    char _0[0x10];
    C_b1b20_3 m10;
    char _11[0x1f];
    C_b1b20_1* m30;
    char _38[0x8];
    void* m40;
};
struct C_b1b20_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
struct C_b1b20_4 {
};
struct C_b1b20_2 {
    void* m0;
    char _8[0x8];
    C_b1b20_4 m10;
    char _11[0x1f];
    void* m30;
    char _38[0x8];
    void* m40;
};
extern char data_1b596f8;
void C_b1b20::f_b1b20(C_b1b20_2* x1) {
    x1->m0 = &data_1b596f8;
    void* x1_1 = &x1->m10;
    C_b1b20_1* x0_1 = m30;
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

namespace at_b2330 {
struct C_b2330_3;
struct C_b2330;
struct C_b2330_1;
struct C_b2330_4;
struct C_b2330_2;
struct C_b2330_3 {
};
struct C_b2330 {
    void f_b2330(C_b2330_2* x1) noexcept;
    char _0[0x10];
    C_b2330_3 m10;
    char _11[0x1f];
    C_b2330_1* m30;
};
struct C_b2330_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*);
    virtual void v3(void*);
};
struct C_b2330_4 {
};
struct C_b2330_2 {
    void* m0;
    char _8[0x8];
    C_b2330_4 m10;
    char _11[0x1f];
    void* m30;
};
extern char data_1b59788;
void C_b2330::f_b2330(C_b2330_2* x1) noexcept {
    x1->m0 = &data_1b59788;
    void* x1_1 = &x1->m10;
    C_b2330_1* x0_1 = m30;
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
}
}

namespace at_b24e0 {
struct C_b24e0 {
    void sub_00b0a60(void*);
    void f_b24e0();
};
extern char data_1b59a70;
void C_b24e0::f_b24e0() {
    sub_00b0a60(&data_1b59a70);
}
}

namespace at_b24f0 {
struct C_b24f0 {
    void sub_00b0a60(void*);
    void f_b24f0();
};
extern char data_1b59a70;
void C_b24f0::f_b24f0() {
    sub_00b0a60(&data_1b59a70);
    ::operator delete(this);
}
}

namespace at_b2520 {
struct C_b2520_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1b59a70;
void f_b2520(C_b2520_0* x0) {
    sub_00b0a60((unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24))), &data_1b59a70);
}
}

namespace at_b2540 {
struct C_b2540_0 {
    void* m0;
};
void sub_00b0a60(unsigned long, void*);
extern char data_1b59a70;
void f_b2540(C_b2540_0* x0) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24)));
    sub_00b0a60(x19_1, &data_1b59a70);
    ::operator delete((void*)x19_1);
}
}

namespace at_b2580 {
struct C_b2580_1;
struct C_b2580;
struct C_b2580_1 {
    void sub_00b0a60(void*);
};
struct C_b2580 {
    void f_b2580();
    void* m0;
    char _8[0x18];
    C_b2580_1 m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59310;
extern char data_1b59438;
void C_b2580::f_b2580() {
    m0 = &data_1b59310;
    m20.sub_00b0a60(&data_1b59438);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_b25c0 {
struct C_b25c0_1;
struct C_b25c0;
struct C_b25c0_1 {
    void sub_00b0a60(void*);
};
struct C_b25c0 {
    void f_b25c0();
    void* m0;
    char _8[0x18];
    C_b25c0_1 m20;
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1b59310;
extern char data_1b59438;
void C_b25c0::f_b25c0() {
    m0 = &data_1b59310;
    m20.sub_00b0a60(&data_1b59438);
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_b2700 {
struct C_b2700_4;
struct C_b2700;
struct C_b2700_1;
struct C_b2700_2;
struct C_b2700_3;
struct C_b2700_4 {
};
struct C_b2700 {
    void f_b2700(C_b2700_3* x1) noexcept;
    char _0[0x8];
    C_b2700_4 m8;
    char _9[0x1f];
    unsigned long m28;
};
struct C_b2700_1 {
    void* m0;
};
struct C_b2700_2 {
    void* m0;
};
struct C_b2700_3 {
    void* m0;
    C_b2700_1 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_b2700_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1b59e88;
void C_b2700::f_b2700(C_b2700_3* x1) noexcept {
    C_b2700_1* x0_2;
    C_b2700_2* x0_4;
    unsigned long x2_1;
    x1->m0 = &data_1b59e88;
    x0_2 = &x1->m8;
    x0_2->m0 = nullptr;
    x1->m10 = nullptr;
    x1->m28 = 0;
    x1->m20 = nullptr;
    x1->m18 = nullptr;
    x2_1 = m28;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x1->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_2, &m8, x2_1);
        x0_2 = (C_b2700_1*)((unsigned long)((char*)x1 + x1->m28) + 8);
    }
    *(unsigned char*)x0_2 = 0;
}
}

namespace at_b28d0 {
struct C_b28d0_4;
struct C_b28d0;
struct C_b28d0_2;
struct C_b28d0_1;
struct C_b28d0_3;
struct C_b28d0_4 {
};
struct C_b28d0 {
    void* f_b28d0();
    char _0[0x8];
    C_b28d0_4 m8;
    char _9[0x1f];
    unsigned long m28;
};
struct C_b28d0_2 {
    void* m0;
};
struct C_b28d0_1 {
    void* m0;
    C_b28d0_2 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
struct C_b28d0_3 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_b28d0_3* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1b59ed0;
void* C_b28d0::f_b28d0() {
    C_b28d0_1* x0_2;
    C_b28d0_2* x0_3;
    C_b28d0_3* x0_5;
    unsigned long x2_1;
    x0_2 = (C_b28d0_1*)::operator new(48);
    x0_2->m0 = &data_1b59ed0;
    [&]() INLINE noexcept {
    x0_3 = &x0_2->m8;
    x0_3->m0 = nullptr;
    x0_2->m10 = nullptr;
    x0_2->m28 = 0;
    x0_2->m20 = nullptr;
    x0_2->m18 = nullptr;
    x2_1 = m28;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_5);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_5 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        cw.on = false;
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x0_2->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_3, &m8, x2_1);
        x0_3 = (C_b28d0_2*)((unsigned long)((char*)x0_2 + x0_2->m28) + 8);
    }
    *(unsigned char*)x0_3 = 0;
    }();
    return x0_2;
}
}

namespace at_b29a0 {
struct C_b29a0_4;
struct C_b29a0;
struct C_b29a0_1;
struct C_b29a0_2;
struct C_b29a0_3;
struct C_b29a0_4 {
};
struct C_b29a0 {
    void f_b29a0(C_b29a0_3* x1) noexcept;
    char _0[0x8];
    C_b29a0_4 m8;
    char _9[0x1f];
    unsigned long m28;
};
struct C_b29a0_1 {
    void* m0;
};
struct C_b29a0_2 {
    void* m0;
};
struct C_b29a0_3 {
    void* m0;
    C_b29a0_1 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_b29a0_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1b59ed0;
void C_b29a0::f_b29a0(C_b29a0_3* x1) noexcept {
    C_b29a0_1* x0_2;
    C_b29a0_2* x0_4;
    unsigned long x2_1;
    x1->m0 = &data_1b59ed0;
    x0_2 = &x1->m8;
    x0_2->m0 = nullptr;
    x1->m10 = nullptr;
    x1->m28 = 0;
    x1->m20 = nullptr;
    x1->m18 = nullptr;
    x2_1 = m28;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x1->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_2, &m8, x2_1);
        x0_2 = (C_b29a0_1*)((unsigned long)((char*)x1 + x1->m28) + 8);
    }
    *(unsigned char*)x0_2 = 0;
}
}

namespace at_b2cd0 {
struct C_b2cd0;
struct C_b2cd0_1;
struct C_b2cd0 {
    void f_b2cd0();
    C_b2cd0_1* m0;
    unsigned char m8;
};
struct C_b2cd0_1 {
    void sub_0099e70(unsigned, unsigned, float);
};
void C_b2cd0::f_b2cd0() {
    float s0_1 = ((m8 & 1) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(0, 0, s0_1);
    float s0_2 = ((m8 & 2) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(1, 0, s0_2);
    float s0_3 = ((m8 & 4) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(2, 0, s0_3);
    float s0_4 = ((m8 & 8) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(3, 0, s0_4);
    float s0_5 = ((m8 & 16) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(4, 0, s0_5);
    float s0_6 = ((m8 & 32) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(5, 0, s0_6);
    float s0_7 = ((m8 & 64) == 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(6, 0, s0_7);
    float s0_8 = ((int)(signed char)m8 >= 0 ? 0.0f : 1.0f);
    m0->sub_0099e70(7, 0, s0_8);
}
}

namespace at_b2de0 {
struct C_b2de0_7;
struct C_b2de0_0;
struct C_b2de0_1;
struct C_b2de0_2;
struct C_b2de0_3;
struct C_b2de0_4;
struct C_b2de0_5;
struct C_b2de0_6;
struct C_b2de0_7 {
};
struct C_b2de0_0 {
    char _0[0x90];
    C_b2de0_7 m90;
    char _91[0x97];
    unsigned m128;
};
struct C_b2de0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_b2de0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_b2de0_3 {
    void sub_00999c0(void*);
    void* m0;
    C_b2de0_0* m8;
    char _10[0x10];
    C_b2de0_1* m20;
    char _28[0x8];
};
struct C_b2de0_4 {
    void* m0;
    C_b2de0_0* m8;
    char _10[0x10];
    C_b2de0_2* m20;
    char _28[0x8];
};
struct C_b2de0_5 {
    void sub_009d3b0();
    C_b2de0_0* sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_b2de0_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_16bed50;
extern char data_1b50000;
extern char data_1b59f18;
extern C_b2de0_5 data_1ca1d70;
extern C_b2de0_6 data_1cab240;
void f_b2de0() {
    C_b2de0_0* x0_3;
    C_b2de0_1* x0_5p;
    C_b2de0_2* x0_6p;
    C_b2de0_3 fr30;
    C_b2de0_4 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c30_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c30_)> c30{c30_, true};
        data_1ca1d70.sub_009d3b0();
        c30.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr30.m0 = &data_16bed50;
    fr30.m8 = (C_b2de0_0*)26;
    x0_3 = data_1ca1d70.sub_009fd60(&fr30, 0, 0, 1, 0.0f);
    if (x0_3) {
        x0_3->m128 = 431975;
        fr0.m0 = &data_1b59f18;
        fr0.m8 = x0_3;
        fr30.m0 = &data_1b59f18;
        fr30.m8 = x0_3;
        fr0.m20 = (C_b2de0_2*)&fr0;
        fr30.m20 = (C_b2de0_1*)&fr30;
        fr30.sub_00999c0(&x0_3->m90);
        x0_5p = fr30.m20;
        if ((void*)&fr30 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
        x0_6p = fr0.m20;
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

namespace at_b2fe0 {
struct C_b2fe0;
struct C_b2fe0_1;
struct C_b2fe0_2;
struct C_b2fe0 {
    void f_b2fe0();
    C_b2fe0_1* m0;
};
struct C_b2fe0_1 {
    char _0[0x8];
    C_b2fe0_2* m8;
    char _10[0xec];
    float mfc;
};
struct C_b2fe0_2 {
    void sub_10ea990(unsigned, float);
    char _0[0x10c];
    unsigned m10c;
};
void C_b2fe0::f_b2fe0() {
    C_b2fe0_1* x8_1 = m0;
    C_b2fe0_2* x0_1 = x8_1->m8;
    if (!x0_1 || x0_1->m10c != 1) {
        return;
    }
    x8_1->mfc = 1.0f;
    x0_1->sub_10ea990(4, 1.0f);
}
}

namespace at_b4990 {
struct Own;
struct C_b4990;
struct C_b4990_4;
struct C_b4990_5;
struct C_b4990_3;
struct C_b4990_1;
struct C_b4990_2;
struct C_b4990 {
    unsigned f_b4990(C_b4990_2* x1, void* x2);
    char _0[0x10];
    void* m10;
};
struct C_b4990_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
struct C_b4990_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
struct C_b4990_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void*, void*);
};
struct C_b4990_1 {
    char _0[0x360];
    C_b4990_3 m360;
    char _368[0x50];
    C_b4990_4 m3b8;
    char _3c0[0x50];
    C_b4990_5 m410;
};
struct C_b4990_2 {
    unsigned short m0;
};
unsigned sub_00e5490(void*, void*, void*) noexcept;
unsigned C_b4990::f_b4990(C_b4990_2* x1, void* x2) {
    unsigned x0_4;
    unsigned x20_2;
    C_b4990_1* x22_1;
    unsigned x8_8;
    {
    std::shared_ptr<Item<Own, 0>> x22_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m10)->lock();
    x22_1 = (C_b4990_1*)x22_1_s.get();
    if (isAlive<Own, 0>(x22_1_s) != 0) {
        x0_4 = sub_00e5490(x22_1, x2, this);
        x8_8 = x0_4 & 255;
        x1->m0 = x0_4;
        if ((x0_4 & 255) == 0) {
            itself(x22_1->m3b8).v6(x2, this);
        } else {
            if (x8_8 != 1) {
                if (x8_8 == 2) {
                    itself(x22_1->m410).v6(x2, this);
                }
            } else {
                itself(x22_1->m360).v6(x2, this);
            }
        }
        x20_2 = 1;
    } else {
        x20_2 = 0;
    }
    }
    return x20_2;
}
}

namespace at_b4b50 {
struct C_b4b50;
struct C_b4b50_1;
struct C_b4b50 {
    void f_b4b50() noexcept;
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
    unsigned m20;
    char _24[0x4];
    Owner* m28;
    void* m30;
    Owner* m38;
    char _40[0x370];
};
struct C_b4b50_1 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_b4b50_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void C_b4b50::f_b4b50() noexcept {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    C_b4b50_1* x0_6;
    unsigned long x20_1;
    C_b4b50* x21_1;
    this->m0 = nullptr;
    x0_1 = this->m8;
    this->m8 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    x0_2 = this->m18;
    this->m10 = nullptr;
    this->m18 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    if (this[8].m20 != 0) {
        x20_1 = 0;
        x21_1 = this;
        do {
            if (x20_1 >= 8) {
                x0_6 = lib___cxa_allocate_exception(16);
                auto cw_ = [&]() INLINE {
                    lib___cxa_free_exception(x0_6);
                };
                Guard<decltype(cw_)> cw{cw_, false};
                cw.on = true;
                lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_6, &data_16e02e0);
                cw.on = false;
                x0_6->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
                lib___cxa_throw(x0_6, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
                return;
            } else {
                x0_3 = x21_1->m28;
                *(void**)((char*)x21_1 + 32) = nullptr;
                x21_1->m28 = nullptr;
                if (x0_3) {
                    x0_3->__release_weak();
                }
                x0_4 = x21_1->m38;
                x21_1->m30 = nullptr;
                x21_1->m38 = nullptr;
                if (x0_4) {
                    x0_4->__release_weak();
                }
                *(unsigned*)((char*)x21_1 + 960) = 0;
                x20_1 = x20_1 + 1;
                x21_1 = x21_1 + 1;
                if (x20_1 >= (unsigned long)this[8].m20) {
                    break;
                }
                continue;
            }
        } while (1);
        this[8].m20 = 0;
        return;
    }
}
}

namespace at_b5990 {
struct C_b5990;
struct C_b5990_1;
struct C_b5990_2;
struct C_b5990 {
    unsigned f_b5990(C_b5990_1* x1, C_b5990_2* x2);
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
};
struct C_b5990_1 {
    void* m0;
};
struct C_b5990_2 {
    void* m0;
};
unsigned C_b5990::f_b5990(C_b5990_1* x1, C_b5990_2* x2) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    Owner* x19_1;
    unsigned x20_2;
    void* x8_1;
    x0_1 = m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            x8_1 = m0;
        } else {
            x8_1 = nullptr;
        }
    } else {
        x19_1 = nullptr;
        x8_1 = nullptr;
    }
    if (x8_1 == x1->m0) {
        x0_3 = m18;
        if (x0_3) {
            x0_4 = x0_3->lock();
            if (x0_4) {
                x20_2 = m10 == x2->m0;
                x0_4->__release_shared();
                if (x19_1) {
Lb5a10:;
                    x19_1->__release_shared();
                }
            } else {
Lb5a54:;
                x20_2 = (x2->m0 == nullptr);
                if (x19_1) {
                    goto Lb5a10;
                }
            }
        } else {
            goto Lb5a54;
        }
    } else {
        x20_2 = 0;
        if (x19_1) {
            goto Lb5a10;
        }
    }
    return x20_2;
}
}

namespace at_b5ab0 {
struct C_b5ab0_2;
struct C_b5ab0;
struct C_b5ab0_1;
struct C_b5ab0_3;
struct C_b5ab0_2 {
    unsigned sub_00b4270(void*, void*) noexcept;
    char _0[0x3b0];
};
struct C_b5ab0 {
    unsigned f_b5ab0(C_b5ab0_3* x1) noexcept;
    char _0[0x20];
    C_b5ab0_2 m20;
    char _3d0[0x19d0];
    unsigned m1da0;
};
struct C_b5ab0_1 {
    void* m0;
};
struct C_b5ab0_3 {
    void* m0;
    Owner* m8;
    void* m10;
    Owner* m18;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_b5ab0_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned C_b5ab0::f_b5ab0(C_b5ab0_3* x1) noexcept {
    Owner* x0_1;
    C_b5ab0_1* x0_13;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x0_4;
    void* x20_1;
    void* x21_2;
    unsigned x22_1;
    C_b5ab0_2* x23_1;
    unsigned long x24_1;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_13);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = x1->m8;
    if (x0_1) {
        x0_2 = x0_1->lock();
        if (x0_2) {
            x20_1 = x1->m0;
            x0_2->__release_shared();
        } else {
Lb5b9c:;
            x20_1 = nullptr;
        }
    } else {
        goto Lb5b9c;
    }
    x0_3 = x1->m18;
    if (!x0_3) {
Lb5bf0:;
        x22_1 = 0xffffffff;
        return x22_1;
    }
    x0_4 = x0_3->lock();
    if (x0_4) {
        x21_2 = x1->m10;
        x0_4->__release_shared();
        x22_1 = 0xffffffff;
        if (x20_1) {
Lb5b34:;
            if (x21_2) {
                if (m1da0 != 0) {
                    x24_1 = 0;
                    x23_1 = &m20;
                    x22_1 = 0xffffffff;
                    do {
                        if (x24_1 >= 8) {
                            x0_13 = lib___cxa_allocate_exception(16);
                            cw.on = true;
                            lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_13, &data_16e02e0);
                            cw.on = false;
                            x0_13->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
                            lib___cxa_throw(x0_13, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
                            __builtin_unreachable();
                        } else {
                            if (x23_1->sub_00b4270(x20_1, x21_2) >> 0 & 1) {
                                break;
                            }
                            x24_1 = x24_1 + 1;
                            x23_1 = x23_1 + 1;
                            if (x24_1 >= (unsigned long)m1da0) {
                                return x22_1;
                            }
                            continue;
                        }
                    } while (1);
                    x22_1 = (unsigned)x24_1;
                    return x22_1;
                }
                goto Lb5bf0;
            }
            return x22_1;
        }
        return x22_1;
    }
    goto Lb5bf0;
}
}

namespace at_b6d70 {
struct C_b6d70;
struct C_b6d70_1;
struct C_b6d70_2;
struct C_b6d70_3;
struct C_b6d70 {
    void f_b6d70(C_b6d70_3* x1);
    char _0[0x8];
    C_b6d70_1* m8;
};
struct C_b6d70_1 {
    void sub_00b6930(void*);
    char _0[0x1f0];
    unsigned m1f0;
};
struct C_b6d70_2 {
    void* m0;
    void* m8;
};
struct C_b6d70_3 {
    unsigned char m0;
};
void C_b6d70::f_b6d70(C_b6d70_3* x1) {
    C_b6d70_1* x0_1;
    unsigned x8_1;
    C_b6d70_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x8_1 = x1->m0;
    x0_1 = m8;
    if (x8_1 == 0) {
        x0_1->m1f0 = x0_1->m1f0 | 13;
    } else {
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        cw.on = true;
        x0_1->sub_00b6930(&fr0);
        cw.on = false;
    }
}
}

namespace at_b6dc0 {
struct C_b6dc0;
struct C_b6dc0_1;
struct C_b6dc0_2;
struct C_b6dc0 {
    void sub_0020d10(void*, void*, void*);
    void f_b6dc0(C_b6dc0_2* x1, void* x2);
    void* m0;
    void* m8;
};
struct C_b6dc0_1 {
    void* m0;
    Owner* m8;
};
struct C_b6dc0_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    Owner* m88;
};
void C_b6dc0::f_b6dc0(C_b6dc0_2* x1, void* x2) {
    Owner* x19_1;
    C_b6dc0_1 fr0;
    if (!(x1->m40 >> 31 & 1)) {
        x19_1 = x1->m88;
        fr0.m0 = x1->m80;
        fr0.m8 = x19_1;
        if (x19_1) {
            x19_1->__add_shared();
        }
        {
        auto c5_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c5_)> c5{c5_, true};
        sub_0020d10(x1, x2, &fr0);
        c5.on = false;
        }
        if (x19_1) {
            x19_1->__release_shared();
        }
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_b8f50 {
struct C_b8f50;
struct C_b8f50_1;
struct C_b8f50_2;
struct C_b8f50_3;
struct C_b8f50 {
    void sub_00b9060(void*);
    void f_b8f50(void* x1, C_b8f50_3* x2);
};
struct C_b8f50_1 {
    void sub_105c540(void*, void*);
};
struct C_b8f50_2 {
    void* m0;
    Owner* m8;
};
struct C_b8f50_3 {
    void* m0;
    Owner* m8;
};
void C_b8f50::f_b8f50(void* x1, C_b8f50_3* x2) {
    C_b8f50_1* x0_2;
    Owner* x19_2;
    HIDDEN bool x23_1;
    C_b8f50_2 fr0;
    x0_2 = (C_b8f50_1*)::operator new(192);
    x19_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_1 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x23_1 != 0) {
            ::operator delete(x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_105c540(x1, &fr0);
    x23_1 = 0;
    sub_00b9060(x0_2);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b9850 {
struct C_b9850;
struct C_b9850_1;
struct C_b9850_2;
struct C_b9850_3;
struct C_b9850 {
    void sub_00b9960(void*);
    void f_b9850(void* x1, C_b9850_3* x2);
};
struct C_b9850_1 {
    void sub_1055e70(void*, void*);
};
struct C_b9850_2 {
    void* m0;
    Owner* m8;
};
struct C_b9850_3 {
    void* m0;
    Owner* m8;
};
void C_b9850::f_b9850(void* x1, C_b9850_3* x2) {
    C_b9850_1* x0_2;
    Owner* x19_2;
    HIDDEN bool x23_1;
    C_b9850_2 fr0;
    x0_2 = (C_b9850_1*)::operator new(120);
    x19_2 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_2;
    if (x19_2) {
        x19_2->__add_shared();
    }
    x23_1 = 1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (x23_1 != 0) {
            ::operator delete(x0_2);
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x0_2->sub_1055e70(x1, &fr0);
    x23_1 = 0;
    sub_00b9960(x0_2);
    c4.on = false;
    }
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_b9ba0 {
struct C_b9ba0;
struct C_b9ba0_2;
struct C_b9ba0_1;
struct C_b9ba0 {
    void* f_b9ba0();
    char _0[0x8];
    C_b9ba0_1* m8;
};
struct C_b9ba0_2 {
};
struct C_b9ba0_1 {
    char _0[0x510];
    C_b9ba0_2 m510;
};
void* C_b9ba0::f_b9ba0() {
    return &m8->m510;
}
}

namespace at_b9ff0 {
struct C_b9ff0_2;
struct C_b9ff0_4;
struct C_b9ff0_3;
struct C_b9ff0;
struct C_b9ff0_1;
struct C_b9ff0_5;
struct C_b9ff0_2 {
    C_b9ff0_5* sub_00bb570(unsigned);
};
struct C_b9ff0_4 {
    void sub_00c8b10(void*);
};
struct C_b9ff0_3 {
};
struct C_b9ff0 {
    void sub_00bcde0();
    void f_b9ff0();
    char _0[0x48];
    void* m48;
    Owner* m50;
    char _58[0x2f8];
    C_b9ff0_2 m350;
    char _351[0x4f];
    C_b9ff0_3 m3a0;
    char _3a1[0xf];
    C_b9ff0_4 m3b0;
};
struct C_b9ff0_1 {
    void* m0;
    Owner* m8;
};
struct C_b9ff0_5 {
    void* m0;
};
void C_b9ff0::f_b9ff0() {
    Owner* x0_5;
    Owner* x0_6;
    C_b9ff0_1 fr0;
    sub_00bcde0();
    m350.sub_00bb570(0)->m0 = &m3a0;
    m350.sub_00bb570(1)->m0 = &m3b0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x0_5 = m50;
    if (!x0_5) {
        goto Lba0b0;
    }
n1:;
    x0_6 = x0_5->lock();
    fr0.m8 = x0_6;
    if (!x0_6) {
        goto Lba0b4;
    }
n2:;
    fr0.m0 = m48;
    m3b0.sub_00c8b10(&fr0);
    x0_6->__release_shared();
Lba080:;
    return;
Lba0b0:;
    fr0.m8 = nullptr;
Lba0b4:;
    m3b0.sub_00c8b10(&fr0);
    goto Lba080;
}
}

namespace at_ba410 {
struct C_ba410;
struct C_ba410_1;
struct C_ba410_2;
struct C_ba410_3;
struct C_ba410_4;
struct C_ba410 {
    void sub_00bcf30() noexcept;
    void f_ba410() noexcept;
    char _0[0x510];
    unsigned m510;
};
struct C_ba410_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_ba410_2 {
    char _0[0x760];
    C_ba410_1* m760;
};
struct C_ba410_3 {
    void sub_0011b70(void*);
    C_ba410_2* m0;
    Owner* m8;
};
struct C_ba410_4 {
    char _0[0x4a8];
    void* m4a8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_ba410::f_ba410() noexcept {
    C_ba410_1* x0_2;
    unsigned x1_2;
    Owner* x20_2;
    C_ba410_2* x8_3;
    C_ba410_3 fr10;
    if (m510 != 0) {
        fr10.sub_0011b70(((C_ba410_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
        x8_3 = fr10.m0;
        if (x8_3) {
            x0_2 = x8_3->m760;
            x1_2 = m510;
            auto cw_ = [&]() INLINE {
                Owner* x20_3e = fr10.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_2->v5(x1_2);
            cw.on = false;
        }
        m510 = 0;
        x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    sub_00bcf30();
}
}

namespace at_bcc10 {
struct C_bcc10;
struct C_bcc10_1;
struct C_bcc10_2;
struct C_bcc10_3;
struct C_bcc10 {
    void f_bcc10() noexcept;
    char _0[0x48];
    C_bcc10_1* m48;
    Owner* m50;
    char _58[0x328];
    void* m380;
    void* m388;
    Wide m390;
};
struct C_bcc10_1 {
    char _0[0x80];
    C_bcc10_3* m80;
};
struct C_bcc10_2 {
    void* m0;
    void* m8;
};
struct C_bcc10_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_bcc10_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_bcc10_2 data_1cc6e10;
void C_bcc10::f_bcc10() noexcept {
    Owner* x0_2;
    C_bcc10_1* x21_1;
    C_bcc10_2* x8_9;
    put16(m390, *(Wide*)&nn::util::Vector3f::ConstantZero);
    Owner* x0_1 = m50;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_1 = nullptr;
    } else {
        x21_1 = m48;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x0_2))) {
        C_bcc10_3* x21_2 = x21_1->m80;
        if (x21_2) {
            if (x21_2->me0 != 0) {
                x21_2->sub_0fb63e0();
            }
            x8_9 = &x21_2->mb0;
        } else {
            x8_9 = &data_1cc6e10;
        }
        m388 = x8_9->m8;
        m380 = x8_9->m0;
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_bcde0 {
struct C_bcde0_1;
struct C_bcde0;
struct C_bcde0_2;
struct C_bcde0_3;
struct C_bcde0_1 {
    void sub_00b6930(void*);
};
struct C_bcde0 {
    void f_bcde0();
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0x138];
    C_bcde0_1 m150;
};
struct C_bcde0_2 {
    void* m0;
    Owner* m8;
};
struct C_bcde0_3 {
    void sub_00bd220(void*, void*);
    void* m0;
    Owner* m8;
};
void C_bcde0::f_bcde0() {
    Owner* x19_1;
    Owner* x19_2;
    void* x1_1;
    C_bcde0_1* x20_1;
    void* x2_1;
    void* x8_1;
    C_bcde0_2 fr10;
    C_bcde0_3 fr0;
    x1_1 = m8;
    x2_1 = m10;
    x20_1 = &m150;
    fr0.sub_00bd220(x1_1, x2_1);
    x8_1 = fr0.m0;
    x19_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    fr10.m0 = x8_1;
    fr10.m8 = x19_1;
    {
    auto c4_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
        Owner* x19_3e = fr0.m8;
        if (x19_3e) {
            x19_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->sub_00b6930(&fr10);
    c4.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_bcf30 {
struct C_bcf30_1;
struct C_bcf30;
struct C_bcf30_1 {
    void sub_00bd380();
};
struct C_bcf30 {
    void f_bcf30() noexcept;
    char _0[0x150];
    C_bcf30_1 m150;
};
void C_bcf30::f_bcf30() noexcept {
    m150.sub_00bd380();
}
}

namespace at_bd860 {
struct C_bd860_0;
struct C_bd860_1;
struct C_bd860_2;
struct C_bd860_0 {
    C_bd860_1* m0;
};
struct C_bd860_1 {
    C_bd860_1* m0;
    unsigned long m8;
    unsigned m10;
};
struct C_bd860_2 {
    unsigned long m0;
    unsigned long m8;
};
void sub_00bd930(void*, void*);
void f_bd860(C_bd860_2* x0, unsigned p1) {
    unsigned long x10_1;
    unsigned long x11_1;
    unsigned long x11_2;
    unsigned long x12_1;
    unsigned long x12_2;
    C_bd860_0* x8_3;
    C_bd860_1* x8_4;
    unsigned long x9_1;
    x11_1 = x0->m8;
    if (x11_1 == 0) {
        goto Lbd894;
    }
n1:;
    x12_1 = x11_1 - 1;
    x9_1 = (long)(int)p1;
    if ((x12_1 & x11_1) == 0) {
        goto Lbd8e4;
    }
n2:;
    if (x11_1 > x9_1) {
        goto Lbd8ec;
    }
n3:;
    x10_1 = x9_1 - x9_1 / x11_1 * x11_1;
Lbd888:;
    x8_3 = *(C_bd860_0**)((char*)x0->m0 + (x10_1 << 3));
    if (x8_3) {
        goto Lbd898;
    }
Lbd894:;
    return;
Lbd898:;
    x8_4 = x8_3->m0;
    if (!x8_4) {
        goto Lbd894;
    }
n5:;
    if ((x12_1 & x11_1) == 0) {
        goto Lbd8f4;
    }
Lbd8a4:;
    x12_2 = x8_4->m8;
    if (x12_2 == x9_1) {
        goto Lbd8cc;
    }
n7:;
    if (x12_2 < x11_1) {
        goto Lbd8c0;
    }
n8:;
    x12_2 = x12_2 - x12_2 / x11_1 * x11_1;
Lbd8c0:;
    if (x12_2 != x10_1) {
        goto Lbd894;
    }
    goto Lbd8d8;
Lbd8cc:;
    if (x8_4->m10 == p1) {
        goto Lbd928;
    }
Lbd8d8:;
    x8_4 = x8_4->m0;
    if (x8_4) {
        goto Lbd8a4;
    }
    goto Lbd894;
Lbd8e4:;
    x10_1 = x12_1 & x9_1;
    goto Lbd888;
Lbd8ec:;
    x10_1 = x9_1;
    goto Lbd888;
Lbd8f4:;
    x11_2 = x8_4->m8;
    if (x11_2 != x9_1 && (x11_2 & x12_1) != x10_1) {
        goto Lbd894;
    }
n12:;
    if (x11_2 == x9_1 && x8_4->m10 == p1) {
        goto Lbd928;
    }
Lbd910:;
    x8_4 = x8_4->m0;
    if (x8_4) {
        goto Lbd8f4;
    }
    goto Lbd894;
Lbd928:;
    sub_00bd930(x0, x8_4);
}
}

namespace at_bd930 {
struct C_bd930_0 {
    void sub_00bd970(void*, void*);
    void* m0;
    char _8[0x10];
};
void f_bd930(void* x0, void* x1) {
    C_bd930_0 fr8;
    fr8.sub_00bd970(x0, x1);
    void* x0_2 = fr8.m0;
    fr8.m0 = nullptr;
    if (x0_2) {
        ::operator delete(x0_2);
    }
}
}

namespace at_bf260 {
struct C_bf260;
struct C_bf260_4;
struct C_bf260_1;
struct C_bf260_2;
struct C_bf260_3;
struct C_bf260 {
    void sub_00bf310(void*, void*, unsigned);
    void f_bf260(void* x1, C_bf260_2* x2, void* x3, C_bf260_3* x4);
};
struct C_bf260_4 {
    void sub_0031100(void*);
};
struct C_bf260_1 {
    void sub_00319f0() noexcept;
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
    char _28[0x8];
    C_bf260_4 m30;
    char _31[0x1bf];
};
struct C_bf260_2 {
    void* m0;
    void* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    Owner* m20;
};
struct C_bf260_3 {
    unsigned m0;
};
void C_bf260::f_bf260(void* x1, C_bf260_2* x2, void* x3, C_bf260_3* x4) {
    Owner* x8_5;
    C_bf260_1 fr0;
    fr0.m0 = x2->m0;
    fr0.m8 = x2->m8;
    fr0.m10 = x2->m10;
    fr0.m18 = x2->m18;
    x8_5 = x2->m20;
    fr0.m20 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    fr0.m30.sub_0031100(x1);
    {
    auto c5_ = [&]() INLINE {
        fr0.sub_00319f0();
    };
    Guard<decltype(c5_)> c5{c5_, true};
    sub_00bf310(&fr0, x3, x4->m0);
    c5.on = false;
    }
    fr0.sub_00319f0();
}
}

namespace at_bfd60 {
struct C_bfd60_0;
struct C_bfd60_1;
struct C_bfd60_0 {
    void sub_00bd430();
};
struct C_bfd60_1 {
    C_bfd60_0* m0;
};
extern C_bfd60_1 data_1cacb30;
void f_bfd60() {
    C_bfd60_0* x19_1 = data_1cacb30.m0;
    data_1cacb30.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_00bd430();
    ::operator delete(x19_1);
}
}

}
// family 0x00b01e0 _ZN3per8at_b01e07C_b01e07f_b01e0EPNS0_9C_b01e0_4E
// family 0x00b02c0 _ZN3per8at_b02c07C_b02c07f_b02c0EPNS0_9C_b02c0_4E
// family 0x00b0780 _ZN3per8at_b07807C_b07807f_b0780Ev
// family 0x00b0790 _ZN3per8at_b07907C_b07907f_b0790Ev
// family 0x00b07d0 _ZN3per8at_b07d07C_b07d07f_b07d0Ev
// family 0x00b07f0 _ZN3per8at_b07f07C_b07f07f_b07f0Ev
// family 0x00b0900 _ZN3per8at_b09007C_b09007f_b0900Ev
// family 0x00b09c0 _ZN3per8at_b09c07C_b09c07f_b09c0Ev
// family 0x00b09d0 _ZN3per8at_b09d07f_b09d0EPNS0_9C_b09d0_0E
// family 0x00b09f0 _ZN3per8at_b09f07f_b09f0EPNS0_9C_b09f0_0E
// family 0x00b0a30 _ZN3per8at_b0a307f_b0a30EPNS0_9C_b0a30_0E
// family 0x00b0a40 _ZN3per8at_b0a407f_b0a40EPNS0_9C_b0a40_0E
// family 0x00b0a60 _ZN3per8at_b0a607f_b0a60EPNS0_9C_b0a60_2EPNS0_9C_b0a60_3E
// family 0x00b0c60 _ZN3per8at_b0c607C_b0c607f_b0c60Ev
// family 0x00b1a80 _ZN3per8at_b1a807C_b1a807f_b1a80Ev
// family 0x00b1b20 _ZN3per8at_b1b207C_b1b207f_b1b20EPNS0_9C_b1b20_2E
// family 0x00b2330 _ZN3per8at_b23307C_b23307f_b2330EPNS0_9C_b2330_2E
// family 0x00b24e0 _ZN3per8at_b24e07C_b24e07f_b24e0Ev
// family 0x00b24f0 _ZN3per8at_b24f07C_b24f07f_b24f0Ev
// family 0x00b2520 _ZN3per8at_b25207f_b2520EPNS0_9C_b2520_0E
// family 0x00b2540 _ZN3per8at_b25407f_b2540EPNS0_9C_b2540_0E
// family 0x00b2580 _ZN3per8at_b25807C_b25807f_b2580Ev
// family 0x00b25c0 _ZN3per8at_b25c07C_b25c07f_b25c0Ev
// family 0x00b2700 _ZN3per8at_b27007C_b27007f_b2700EPNS0_9C_b2700_3E
// family 0x00b28d0 _ZN3per8at_b28d07C_b28d07f_b28d0Ev
// family 0x00b29a0 _ZN3per8at_b29a07C_b29a07f_b29a0EPNS0_9C_b29a0_3E
// family 0x00b2cd0 _ZN3per8at_b2cd07C_b2cd07f_b2cd0Ev
// family 0x00b2de0 _ZN3per8at_b2de07f_b2de0Ev
// family 0x00b2fe0 _ZN3per8at_b2fe07C_b2fe07f_b2fe0Ev
// family 0x00b4990 _ZN3per8at_b49907C_b49907f_b4990EPNS0_9C_b4990_2EPv
// family 0x00b4b50 _ZN3per8at_b4b507C_b4b507f_b4b50Ev
// family 0x00b5990 _ZN3per8at_b59907C_b59907f_b5990EPNS0_9C_b5990_1EPNS0_9C_b5990_2E
// family 0x00b5ab0 _ZN3per8at_b5ab07C_b5ab07f_b5ab0EPNS0_9C_b5ab0_3E
// family 0x00b6d70 _ZN3per8at_b6d707C_b6d707f_b6d70EPNS0_9C_b6d70_3E
// family 0x00b6dc0 _ZN3per8at_b6dc07C_b6dc07f_b6dc0EPNS0_9C_b6dc0_2EPv
// family 0x00b8f50 _ZN3per8at_b8f507C_b8f507f_b8f50EPvPNS0_9C_b8f50_3E
// family 0x00b9850 _ZN3per8at_b98507C_b98507f_b9850EPvPNS0_9C_b9850_3E
// family 0x00b9ba0 _ZN3per8at_b9ba07C_b9ba07f_b9ba0Ev
// family 0x00b9ff0 _ZN3per8at_b9ff07C_b9ff07f_b9ff0Ev
// family 0x00ba410 _ZN3per8at_ba4107C_ba4107f_ba410Ev
// family 0x00bcc10 _ZN3per8at_bcc107C_bcc107f_bcc10Ev
// family 0x00bcde0 _ZN3per8at_bcde07C_bcde07f_bcde0Ev
// family 0x00bcf30 _ZN3per8at_bcf307C_bcf307f_bcf30Ev
// family 0x00bd860 _ZN3per8at_bd8607f_bd860EPNS0_9C_bd860_2Ej
// family 0x00bd930 _ZN3per8at_bd9307f_bd930EPvS1_
// family 0x00bf260 _ZN3per8at_bf2607C_bf2607f_bf260EPvPNS0_9C_bf260_2ES2_PNS0_9C_bf260_3E
// family 0x00bfd60 _ZN3per8at_bfd607f_bfd60Ev
