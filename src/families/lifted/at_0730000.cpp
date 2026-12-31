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
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitX; static char ConstantZero; };
}}

namespace per {
namespace at_730700 {
struct C_730700 {
    void sub_072a410();
    void sub_0734a40();
    void sub_0734fb0();
    void f_730700();
    char _0[0x40];
    unsigned m40;
};
void C_730700::f_730700() {
    sub_072a410();
    if (m40 >> 30 != 0) {
        return;
    }
    sub_0734a40();
    sub_0734fb0();
}
}

namespace at_732df0 {
float f_732df0(float s0) {
    return s0 * s0;
}
}

namespace at_732e00 {
float f_732e00(float s0) {
    return -((s0 + -2.0f) * s0);
}
}

namespace at_732e50 {
struct C_732e50;
struct C_732e50_4;
struct C_732e50_1;
struct C_732e50_2;
struct C_732e50_5;
struct C_732e50_3;
struct C_732e50 {
    void f_732e50(C_732e50_3* x1);
    char _0[0x20];
    C_732e50_1* m20;
};
struct C_732e50_4 {
};
struct C_732e50_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_732e50_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_732e50_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_732e50_5 {
};
struct C_732e50_3 {
    void* m0;
    char _8[0x8];
    C_732e50_5 m10;
    char _11[0x1f];
    C_732e50_2* m30;
};
extern char data_1bb37a0;
void C_732e50::f_732e50(C_732e50_3* x1) {
    C_732e50_1* x0_2;
    C_732e50_2* x0_3;
    void* x0_4;
    m20 = nullptr;
    x0_2 = (C_732e50_1*)::operator new(80);
    x0_2->m0 = &data_1bb37a0;
    x0_2->m10 = x1->m0;
    x0_3 = x1->m30;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_4 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_732f00 {
struct C_732f00;
struct C_732f00_4;
struct C_732f00_1;
struct C_732f00_2;
struct C_732f00_5;
struct C_732f00_3;
struct C_732f00 {
    void f_732f00(C_732f00_3* x1);
    char _0[0x20];
    C_732f00_1* m20;
};
struct C_732f00_4 {
};
struct C_732f00_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_732f00_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_732f00_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_732f00_5 {
};
struct C_732f00_3 {
    void* m0;
    char _8[0x8];
    C_732f00_5 m10;
    char _11[0x1f];
    C_732f00_2* m30;
};
extern char data_1bb3758;
void C_732f00::f_732f00(C_732f00_3* x1) {
    C_732f00_1* x0_2;
    C_732f00_2* x0_3;
    void* x0_4;
    m20 = nullptr;
    x0_2 = (C_732f00_1*)::operator new(80);
    x0_2->m0 = &data_1bb3758;
    x0_2->m10 = x1->m0;
    x0_3 = x1->m30;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_4 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_732fb0 {
struct C_732fb0;
struct C_732fb0_4;
struct C_732fb0_1;
struct C_732fb0_2;
struct C_732fb0_5;
struct C_732fb0_3;
struct C_732fb0 {
    void f_732fb0(C_732fb0_3* x1);
    char _0[0x20];
    C_732fb0_1* m20;
};
struct C_732fb0_4 {
};
struct C_732fb0_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    char _18[0x8];
    C_732fb0_4 m20;
    char _21[0x1f];
    void* m40;
};
struct C_732fb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_732fb0_5 {
};
struct C_732fb0_3 {
    void* m0;
    char _8[0x8];
    C_732fb0_5 m10;
    char _11[0x1f];
    C_732fb0_2* m30;
};
extern char data_1bb3710;
void C_732fb0::f_732fb0(C_732fb0_3* x1) {
    C_732fb0_1* x0_2;
    C_732fb0_2* x0_3;
    void* x0_4;
    m20 = nullptr;
    x0_2 = (C_732fb0_1*)::operator new(80);
    x0_2->m0 = &data_1bb3710;
    x0_2->m10 = x1->m0;
    x0_3 = x1->m30;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        if ((void*)&x1->m10 == (void*)x0_3) {
            x0_2->m40 = &x0_2->m20;
            cw.on = true;
            x0_3->v3(&x0_2->m20);
            cw.on = false;
        } else {
            cw.on = true;
            x0_4 = x0_3->v2();
            cw.on = false;
            x0_2->m40 = x0_4;
        }
    } else {
        x0_2->m40 = nullptr;
    }
    m20 = x0_2;
}
}

namespace at_7332a0 {
struct C_7332a0;
struct C_7332a0_1;
struct C_7332a0_2;
struct C_7332a0 {
    void f_7332a0(C_7332a0_2* x1);
    char _0[0x10];
    C_7332a0_1* m10;
    char _18[0x28];
    void* m40;
};
struct C_7332a0_1 {
    void sub_07332c0(void*, float);
};
struct C_7332a0_2 {
    float m0;
};
void C_7332a0::f_7332a0(C_7332a0_2* x1) {
    float s0_1 = x1->m0;
    C_7332a0_1* x8_1 = m10;
    x8_1->sub_07332c0(m40, s0_1);
}
}

namespace at_7343f0 {
struct C_7343f0 {
    void f_7343f0();
    char _0[0x8];
    void* m8;
    Owner* m10;
    char _18[0x18];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    Owner* m58;
    void* m60;
    Owner* m68;
};
void C_7343f0::f_7343f0() {
    m8 = nullptr;
    Owner* x0_1 = m10;
    m10 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x20_1 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m48;
    m40 = nullptr;
    m48 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m58;
    m50 = nullptr;
    m58 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m68;
    m60 = nullptr;
    m68 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
}
}

namespace at_734530 {
struct C_734530 {
    void sub_07343f0();
    void f_734530();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x20];
    Owner* m38;
    char _40[0x8];
    Owner* m48;
    char _50[0x8];
    Owner* m58;
    char _60[0x8];
    Owner* m68;
};
extern char data_1bb3860;
void C_734530::f_734530() {
    m0 = &data_1bb3860;
    sub_07343f0();
    Owner* x20_1 = m68;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m58;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m48;
    if (x20_3) {
        x20_3->__release_shared();
    }
    Owner* x20_4 = m38;
    if (x20_4) {
        x20_4->__release_shared();
    }
    Owner* x0_1 = m10;
    if (!x0_1) {
        return;
    }
    x0_1->__release_weak();
}
}

namespace at_738640 {
struct C_738640_1;
struct C_738640;
struct C_738640_1 {
    void sub_016b400(void*);
};
struct C_738640 {
    void f_738640(void* x1);
    void* m0;
    void* m8;
    char _10[0x28];
    void* m38;
    void* m40;
    char _48[0x128];
    C_738640_1 m170;
};
LOCAL void C_738640::f_738640(void* x1) {
    void* x8_1 = m0;
    void* x21_1 = m8;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x21_1))) {
        void* x8_4 = m38;
        void* x21_2 = m40;
        if (isAlive(Copy((const void*)x8_4, (Owner*)x21_2))) {
            m170.sub_016b400(x1);
        }
    }
}
}

namespace at_738770 {
struct C_738770;
struct C_738770_4;
struct C_738770_1;
struct C_738770_2;
struct C_738770_5;
struct C_738770_3;
struct C_738770 {
    void f_738770(C_738770_3* x1);
    char _0[0x20];
    C_738770_1* m20;
};
struct C_738770_4 {
};
struct C_738770_1 {
    void* m0;
    char _8[0x8];
    void* m10;
    void* m18;
    C_738770_4 m20;
    char _21[0x1f];
    C_738770_2* m40;
};
struct C_738770_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_738770_5 {
};
struct C_738770_3 {
    void* m0;
    void* m8;
    C_738770_5 m10;
    char _11[0x1f];
    C_738770_2* m30;
};
extern char data_1bb3e70;
void C_738770::f_738770(C_738770_3* x1) {
    m20 = nullptr;
    C_738770_1* x0_2 = (C_738770_1*)::operator new(80);
    x0_2->m0 = &data_1bb3e70;
    x0_2->m10 = x1->m0;
    x0_2->m18 = x1->m8;
    C_738770_2* x0_3 = x1->m30;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    if (!x0_3) {
        x0_2->m40 = nullptr;
    } else {
        if ((void*)&x1->m10 != (void*)x0_3) {
            x0_2->m40 = x0_3;
            x1->m30 = nullptr;
        } else {
            x0_2->m40 = (C_738770_2*)&x0_2->m20;
            [&]() INLINE noexcept { x0_3->v3(&x0_2->m20); }();
        }
    }
    m20 = x0_2;
}
}

namespace at_73ab70 {
struct C_73ab70;
struct C_73ab70_1;
struct C_73ab70 {
    void f_73ab70();
    void* m0;
    C_73ab70_1* m8;
    C_73ab70_1* m10;
};
struct C_73ab70_1 {
    void sub_0734530();
};
void C_73ab70::f_73ab70() {
    C_73ab70_1* x20_1 = m8;
    do {
        C_73ab70_1* x8_1 = m10;
        if (x8_1 == x20_1) {
            break;
        }
        C_73ab70_1* x0_1 = (C_73ab70_1*)((char*)x8_1 - 112);
        m10 = x0_1;
        x0_1->sub_0734530();
    } while (1);
    void* x0_2 = m0;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_73ae70 {
struct C_73ae70;
struct C_73ae70_1;
struct C_73ae70_2;
struct C_73ae70_3;
struct C_73ae70 {
    V4 f_73ae70();
    C_73ae70_2* m0;
    Owner* m8;
    int m10;
};
struct C_73ae70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_73ae70_2 {
    char _0[0x1a88];
    unsigned long m1a88;
};
struct C_73ae70_3 {
    V4 m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
V4 C_73ae70::f_73ae70() {
    V4 q0_1;
    Owner* x0_1;
    C_73ae70_1* x0_2;
    C_73ae70_2* x8_1;
    C_73ae70_3* x8_4;
    unsigned long x9_1;
    x0_1 = m8;
    if (!x0_1) {
        goto L73aef4;
    }
n1:;
    x0_2 = (C_73ae70_1*)x0_1->lock();
    if (!x0_2) {
        goto L73aef4;
    }
n2:;
    x8_1 = m0;
    if (!x8_1) {
        goto L73af10;
    }
n3:;
    x9_1 = (long)m10;
    x8_4 = (C_73ae70_3*)((unsigned long)((char*)x8_1->m1a88 + x9_1 * 112) + 32);
L73aeb4:;
    q0_1 = x8_4->m0;
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L73af00;
    }
n4:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    q0_1 = q0_1;
    goto L73af00;
L73aef4:;
    q0_1 = *(V4*)&nn::util::Vector3f::ConstantUnitX;
L73af00:;
    return q0_1;
L73af10:;
    x8_4 = (C_73ae70_3*)(&nn::util::Vector3f::ConstantUnitX);
    goto L73aeb4;
}
}

namespace at_73b420 {
struct C_73b420;
struct C_73b420_1;
struct C_73b420 {
    V4 f_73b420();
    void* m0;
    Owner* m8;
};
struct C_73b420_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
V4 C_73b420::f_73b420() {
    V4 q0_1;
    Owner* x0_1;
    C_73b420_1* x0_2;
    void* x8_1;
    x0_1 = m8;
    if (!x0_1) {
        goto L73b4a4;
    }
n1:;
    x0_2 = (C_73b420_1*)x0_1->lock();
    if (!x0_2) {
        goto L73b4a4;
    }
n2:;
    x8_1 = m0;
    q0_1 = *(V4*)(!x8_1 ? (char*)&nn::util::Vector3f::ConstantZero : (char*)((char*)x8_1 + 5664));
    if (__atomic_fetch_sub((unsigned long*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L73b4b0;
    }
n3:;
    x0_2->v2();
    ((Owner*)x0_2)->__release_weak();
    q0_1 = q0_1;
    goto L73b4b0;
L73b4a4:;
    q0_1 = *(V4*)&nn::util::Vector3f::ConstantZero;
L73b4b0:;
    return q0_1;
}
}

namespace at_73ba80 {
struct C_73ba80_0;
struct C_73ba80_4;
struct C_73ba80_1;
struct C_73ba80_2;
struct C_73ba80_3;
struct C_73ba80_0 {
    void* m0;
};
struct C_73ba80_4 {
};
struct C_73ba80_1 {
    char _0[0x10];
    C_73ba80_4 m10;
    char _11[0x1f];
    unsigned long m30;
    unsigned char m38;
    char _39[0x7];
    void* m40;
    Owner* m48;
};
struct C_73ba80_2 {
    char _0[0x20];
    unsigned long m20;
    unsigned char m28;
};
struct C_73ba80_3 {
    void* m0;
    Owner* m8;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_73ba80_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
void f_73ba80(C_73ba80_1* x0, C_73ba80_2* x1, C_73ba80_3* x2) {
    Owner* x0_1;
    C_73ba80_0* x0_5;
    Owner* x19_1;
    unsigned long x2_1;
    void* x8_1;
    unsigned long x8_2;
    x8_1 = x2->m0;
    x19_1 = x2->m8;
    if (x19_1) {
        x19_1->__add_weak();
        x19_1->__add_weak();
    }
    x0_1 = x0->m48;
    x0->m40 = x8_1;
    x0->m48 = x19_1;
    if (x0_1) {
        x0_1->__release_weak();
    }
    x2_1 = x1->m20;
    if (x2_1 >= 32) {
        x0_5 = lib___cxa_allocate_exception(16);
        {
        auto c01_ = [&]() INLINE {
            if (x19_1) {
                x19_1->__release_weak();
            }
        };
        Guard<decltype(c01_)> c01{c01_, true};
        {
        auto c8_ = [&]() INLINE {
            lib___cxa_free_exception(x0_5);
        };
        Guard<decltype(c8_)> c8{c8_, true};
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_5, &data_16e564e);
        c8.on = false;
        }
        x0_5->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_5, &data_1b50070, (void*)(&lib__ZNSt12length_errorD1Ev));
        c01.on = false;
        }
    } else {
        x0->m30 = x2_1;
        if (x2_1 != 0) {
            (unsigned long)__builtin_memcpy(&x0->m10, x1, x2_1);
            x8_2 = x0->m30;
        } else {
            x8_2 = 0;
        }
        *(unsigned char*)((char*)((char*)x0 + x8_2) + 16) = 0;
        x0->m38 = x1->m28;
        if (!x19_1) {
            return;
        }
        x19_1->__release_weak();
    }
}
}

namespace at_73c710 {
struct Own;
struct C_73c710;
struct C_73c710_2;
struct C_73c710_1;
struct C_73c710 {
    void f_73c710();
    void* m0;
};
struct C_73c710_2 {
};
struct C_73c710_1 {
    char _0[0xff0];
    C_73c710_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x3ea];
    unsigned char m13e8;
};
void sub_07320e0(void*, unsigned) noexcept;
void C_73c710::f_73c710() {
    std::shared_ptr<Item<Own, 0>> x21_1_s = reinterpret_cast<std::weak_ptr<Item<Own, 0>>*>(&m0)->lock();
    C_73c710_1* x21_1 = (C_73c710_1*)x21_1_s.get();
    if (isAlive<Own, 0>(x21_1_s)) {
        if (x21_1->mffd != 4) {
            sub_07320e0(&x21_1->mff0, 4);
        }
        x21_1->m13e8 = 1;
    }
}
}

namespace at_73f640 {
struct C_73f640_0;
struct C_73f640_1;
struct C_73f640_2;
struct C_73f640_0 {
    V4 m0;
};
struct C_73f640_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_73f640_0 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_73f640_2 {
    char _0[0x80];
    C_73f640_1* m80;
};
extern C_73f640_0 data_1cc6e10;
V4 f_73f640(void* x0, C_73f640_2* x1) noexcept {
    C_73f640_0* x8_2;
    C_73f640_1* x19_1 = x1->m80;
    if (x19_1) {
        if (x19_1->me0 != 0) {
            x19_1->sub_0fb63e0();
        }
        x8_2 = &x19_1->mb0;
    } else {
        x8_2 = &data_1cc6e10;
    }
    return x8_2->m0;
}
}

}
// family 0x0730700 _ZN3per9at_7307008C_7307008f_730700Ev
// family 0x0732df0 _ZN3per9at_732df08f_732df0Ef
// family 0x0732e00 _ZN3per9at_732e008f_732e00Ef
// family 0x0732e50 _ZN3per9at_732e508C_732e508f_732e50EPNS0_10C_732e50_3E
// family 0x0732f00 _ZN3per9at_732f008C_732f008f_732f00EPNS0_10C_732f00_3E
// family 0x0732fb0 _ZN3per9at_732fb08C_732fb08f_732fb0EPNS0_10C_732fb0_3E
// family 0x07332a0 _ZN3per9at_7332a08C_7332a08f_7332a0EPNS0_10C_7332a0_2E
// family 0x07343f0 _ZN3per9at_7343f08C_7343f08f_7343f0Ev
// family 0x0734530 _ZN3per9at_7345308C_7345308f_734530Ev
// family 0x0738640 _ZN3per9at_7386408C_7386408f_738640EPv
// family 0x0738770 _ZN3per9at_7387708C_7387708f_738770EPNS0_10C_738770_3E
// family 0x073ab70 _ZN3per9at_73ab708C_73ab708f_73ab70Ev
// family 0x073ae70 _ZN3per9at_73ae708C_73ae708f_73ae70Ev
// family 0x073b420 _ZN3per9at_73b4208C_73b4208f_73b420Ev
// family 0x073ba80 _ZN3per9at_73ba808f_73ba80EPNS0_10C_73ba80_1EPNS0_10C_73ba80_2EPNS0_10C_73ba80_3E
// family 0x073c710 _ZN3per9at_73c7108C_73c7108f_73c710Ev
// family 0x073f640 _ZN3per9at_73f6408f_73f640EPvPNS0_10C_73f640_2E
