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
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_830160 {
struct C_830160 {
    void sub_0854bf0();
    void f_830160();
    char _0[0x410];
    void* m410;
    Owner* m418;
};
void C_830160::f_830160() {
    Owner* x20_1 = m418;
    m410 = nullptr;
    m418 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0854bf0();
}
}

namespace at_8309d0 {
struct C_8309d0;
struct C_8309d0_1;
struct C_8309d0_2;
struct C_8309d0 {
    void f_8309d0(C_8309d0_2* x1);
    void* m0;
    C_8309d0_1* m8;
};
struct C_8309d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_8309d0_2 {
    char _0[0x68];
    C_8309d0_1* m68;
    void* m70;
};
void C_8309d0::f_8309d0(C_8309d0_2* x1) {
    C_8309d0_1* x19_1 = x1->m68;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        m0 = x1->m70;
        m8 = x19_1;
        ((Owner*)x19_1)->__add_shared();
        if (__atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
            return;
        }
        x19_1->v2(x1);
        ((Owner*)x19_1)->__release_weak();
        return;
    }
    m0 = x1->m70;
    m8 = nullptr;
}
}

namespace at_830a60 {
struct C_830a60;
struct C_830a60_1;
struct C_830a60_2;
struct C_830a60_3;
struct C_830a60_4;
struct C_830a60 {
    void f_830a60(C_830a60_2* x1);
    C_830a60_1* m0;
    Owner* m8;
};
struct C_830a60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
};
struct C_830a60_2 {
    C_830a60_1* m0;
    Owner* m8;
};
struct C_830a60_3 {
    unsigned char m0;
};
struct C_830a60_4 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b523a8;
extern C_830a60_3 data_1cab900;
extern C_830a60_4 data_1cab908;
void C_830a60::f_830a60(C_830a60_2* x1) {
    C_830a60_1* x21_1;
    Owner* x8_6;
    x21_1 = x1->m0;
    if (!((unsigned long)__atomic_load_n(&data_1cab900.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab900) != 0) {
        goto n5;
    }
L830a8c:;
    if (!x21_1) {
        goto L830b00;
    }
L830a90:;
    if (!(x21_1->v5(&data_1cab908) >> 0 & 1)) {
        goto L830b00;
    }
n3:;
    x8_6 = x1->m8;
    m0 = x21_1;
    m8 = x8_6;
    if (!x8_6) {
        goto L830b04;
    }
n4:;
    x8_6->__add_shared();
    goto L830b04;
n5:;
    data_1cab908.m0 = &data_1b523a8;
    __cxa_guard_release(&data_1cab900);
    if (x21_1) {
        goto L830a90;
    }
L830b00:;
    m0 = nullptr;
    m8 = nullptr;
L830b04:;
}
}

namespace at_830ff0 {
struct C_830ff0_0;
struct C_830ff0_1;
struct C_830ff0_3;
struct C_830ff0_2;
struct C_830ff0_0 {
    char _0[0x410];
    void* m410;
    Owner* m418;
};
struct C_830ff0_1 {
    void* m0;
    Owner* m8;
};
struct C_830ff0_3 {
};
struct C_830ff0_2 {
    C_830ff0_0* m0;
    void* m8;
    Owner* m10;
    C_830ff0_3 m18;
};
void sub_003d9f0(void*, void*);
void sub_07eae40(void*) noexcept;
void f_830ff0(C_830ff0_2* x0) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x19_1;
    Owner* x20_2;
    Owner* x20_3;
    C_830ff0_0* x21_1;
    void* x8_2;
    Owner* x9_1;
    C_830ff0_1 fr0;
    x0_1 = x0->m10;
    if (x0_1) {
        x21_1 = x0->m0;
        x0_2 = x0_1->lock();
        x19_1 = x0_2;
        if (x0_2 && x0->m8) {
            {
            auto c4_ = [&]() INLINE {
                sub_07eae40(x19_1);
            };
            Guard<decltype(c4_)> c4{c4_, true};
            sub_003d9f0(&fr0, &x0->m18);
            c4.on = false;
            }
            x8_2 = fr0.m0;
            x9_1 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            x20_2 = x21_1->m418;
            x21_1->m410 = x8_2;
            x21_1->m418 = x9_1;
            if (x20_2) {
                x20_2->__release_shared();
            }
            x20_3 = fr0.m8;
            if (x20_3) {
                x20_3->__release_shared();
            }
        }
    } else {
        x19_1 = nullptr;
    }
    sub_07eae40(x19_1);
}
}

namespace at_831100 {
struct C_831100 {
    void sub_08311b0(void*);
    void f_831100();
    void* m0;
    char _8[0x410];
    Owner* m418;
    char _420[0x8];
    Owner* m428;
};
extern char data_1bc28d8;
extern char data_1bc2940;
void C_831100::f_831100() {
    Owner* x20_1 = m428;
    m0 = &data_1bc2940;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m418;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_08311b0(&data_1bc28d8);
}
}

namespace at_8311b0 {
struct C_8311b0_0;
struct C_8311b0_9;
struct C_8311b0_6;
struct C_8311b0_5;
struct C_8311b0_4;
struct C_8311b0_1;
struct C_8311b0_2;
struct C_8311b0_3;
struct C_8311b0_7;
struct C_8311b0_8;
struct C_8311b0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
struct C_8311b0_9 {
};
struct C_8311b0_6 {
};
struct C_8311b0_5 {
};
struct C_8311b0_4 {
};
struct C_8311b0_1 {
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    Owner* m20;
    void* m28;
    void* m30;
    void* m38;
    char _40[0x8];
    C_8311b0_3* m48;
    char _50[0x10];
    std::__1::recursive_mutex m60;
    char _61[0x18f];
    Owner* m1f0;
    char _1f8[0x8];
    Owner* m200;
    C_8311b0_0* m208;
    C_8311b0_4 m210;
    char _211[0x37];
    C_8311b0_5 m248;
    char _249[0x1f];
    C_8311b0_6 m268;
    char _269[0x57];
    void* m2c0;
    void* m2c8;
    void* m2d0;
    char _2d8[0x8];
    C_8311b0_7* m2e0;
    char _2e8[0x10];
    std::__1::recursive_mutex m2f8;
    char _2f9[0x27];
    Owner* m320;
    char _328[0x8];
    Owner* m330;
    char _338[0x8];
    Owner* m340;
    char _348[0x8];
    Owner* m350;
    char _358[0x8];
    Owner* m360;
    char _368[0x8];
    Owner* m370;
    char _378[0x8];
    Owner* m380;
    char _388[0x8];
    Owner* m390;
    char _398[0x8];
    C_8311b0_8* m3a0;
    char _3a8[0x8];
    Owner* m3b0;
    char _3b8[0x8];
    Owner* m3c0;
    char _3c8[0x8];
    C_8311b0_9 m3d0;
    char _3d1[0x2f];
    void* m400;
    void* m408;
};
struct C_8311b0_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    void* m20;
    void* m28;
};
struct C_8311b0_3 {
    void sub_00b0b60();
};
struct C_8311b0_7 {
    void sub_00b0b60();
};
struct C_8311b0_8 {
    void sub_08316a0();
};
void sub_0831630(void*);
void sub_0831700(void*);
void sub_0831750(void*);
void sub_0831820(void*);
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void f_8311b0(C_8311b0_1* x0, C_8311b0_2* x1) {
    void* x8_1 = x1->m0;
    x0->m0 = x8_1;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_1 - 48)) = x1->m28;
    void* x0_1 = x0->m400;
    x0->m400 = nullptr;
    if (x0_1) {
        [&]() INLINE noexcept { ((void (*)(unsigned long))x0->m408)((unsigned long)x0_1); }();
    }
    sub_0831630(&x0->m3d0);
    Owner* x21_1 = x0->m3c0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = x0->m3b0;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x0->m3a0->sub_08316a0();
    Owner* x21_3 = x0->m390;
    if (x21_3) {
        x21_3->__release_shared();
    }
    Owner* x21_4 = x0->m380;
    if (x21_4) {
        x21_4->__release_shared();
    }
    Owner* x21_5 = x0->m370;
    if (x21_5) {
        x21_5->__release_shared();
    }
    Owner* x21_6 = x0->m360;
    if (x21_6) {
        x21_6->__release_shared();
    }
    Owner* x21_7 = x0->m350;
    if (x21_7) {
        x21_7->__release_shared();
    }
    Owner* x21_8 = x0->m340;
    if (x21_8) {
        x21_8->__release_shared();
    }
    Owner* x21_9 = x0->m330;
    if (x21_9) {
        x21_9->__release_shared();
    }
    Owner* x21_10 = x0->m320;
    if (x21_10) {
        x21_10->__release_shared();
    }
    x0->m2c0 = &data_1b59608;
    x0->m2f8.~recursive_mutex();
    x0->m2e0->sub_00b0b60();
    x0->m2c0 = &data_1b59650;
    x0->m2c8 = &data_1b59698;
    x0->m2d0 = nullptr;
    sub_0831700(&x0->m268);
    sub_0831750(&x0->m248);
    sub_0831820(&x0->m210);
    C_8311b0_0* x0_9 = x0->m208;
    x0->m208 = nullptr;
    if (x0_9) {
        x0_9->v3();
    }
    Owner* x21_11 = x0->m200;
    if (x21_11) {
        x21_11->__release_shared();
    }
    Owner* x21_12 = x0->m1f0;
    if (x21_12) {
        x21_12->__release_shared();
    }
    void* x8_9 = x1->m8;
    x0->m0 = x8_9;
    *(void**)((char*)x0 + *(unsigned long*)((char*)x8_9 - 48)) = x1->m20;
    x0->m28 = &data_1b59608;
    x0->m60.~recursive_mutex();
    x0->m48->sub_00b0b60();
    Owner* x20_2 = x0->m20;
    x0->m28 = &data_1b59650;
    x0->m30 = &data_1b59698;
    x0->m38 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x0_12 = x0->m10;
    if (!x0_12) {
        return;
    }
    x0_12->__release_weak();
}
}

namespace at_831630 {
struct C_831630;
struct C_831630_1;
struct C_831630_2;
struct C_831630 {
    void f_831630();
    void* m0;
    char _8[0x8];
    C_831630_2* m10;
};
struct C_831630_1 {
    C_831630_1* m0;
};
struct C_831630_2 {
    C_831630_1* m0;
};
void C_831630::f_831630() {
    C_831630_1* x21_1;
    C_831630_2* x0_1 = m10;
    if (x0_1) {
        C_831630_1* x20_1 = x0_1->m0;
        ::operator delete(x0_1);
        if (x20_1) {
            do {
                x21_1 = x20_1->m0;
                ::operator delete(x20_1);
                x20_1 = x21_1;
            } while (x21_1);
        }
    }
    void* x0_2 = m0;
    m0 = nullptr;
    if (!x0_2) {
        return;
    }
    ::operator delete(x0_2);
}
}

namespace at_831750 {
struct C_831750;
struct C_831750_1;
struct C_831750 {
    void f_831750();
    C_831750_1* m0;
    C_831750_1* m8;
};
struct C_831750_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
void C_831750::f_831750() {
    C_831750_1* x21_1 = m0;
    if (!x21_1) {
        return;
    }
    C_831750_1* x8_1 = m8;
    if (x8_1 != x21_1) {
        Owner* x20_1 = x8_1[-1].m8;
        C_831750_1* x22_1 = x8_1 - 1;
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
    C_831750_1* x0_1 = m0;
    m8 = x21_1;
    ::operator delete(x0_1);
}
}

namespace at_832560 {
struct C_832560 {
    void sub_08311b0(void*);
    void f_832560();
};
extern char data_1bc37f0;
void C_832560::f_832560() {
    sub_08311b0(&data_1bc37f0);
}
}

namespace at_832570 {
struct C_832570 {
    void sub_08311b0(void*);
    void f_832570();
};
extern char data_1bc37f0;
void C_832570::f_832570() {
    sub_08311b0(&data_1bc37f0);
    ::operator delete(this);
}
}

namespace at_833400 {
struct C_833400;
struct C_833400_5;
struct C_833400_1;
struct C_833400_2;
struct C_833400_6;
struct C_833400_3;
struct C_833400_4;
struct C_833400 {
    void f_833400(C_833400_3* x1, unsigned p2, C_833400_4* x3);
    C_833400_1* m0;
    void* m8;
    unsigned char m10;
};
struct C_833400_5 {
};
struct C_833400_1 {
    char _0[0x20];
    unsigned m20;
    char _24[0xc];
    C_833400_5 m30;
    char _31[0x1f];
    void* m50;
};
struct C_833400_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2();
    virtual void v3(void*);
};
struct C_833400_6 {
};
struct C_833400_3 {
    char _0[0x8];
    C_833400_6 m8;
};
struct C_833400_4 {
    char _0[0x20];
    C_833400_2* m20;
};
void C_833400::f_833400(C_833400_3* x1, unsigned p2, C_833400_4* x3) {
    C_833400_1* x0_2;
    C_833400_2* x0_3;
    void* x0_4;
    void* x23_1;
    x23_1 = &x1->m8;
    x0_2 = (C_833400_1*)::operator new(96);
    m0 = x0_2;
    m8 = x23_1;
    m10 = 0;
    x0_2->m20 = p2;
    x0_3 = x3->m20;
    if (x0_3) {
        if ((void*)x3 == (void*)x0_3) {
            x0_2->m50 = &x0_2->m30;
            {
            auto c8_ = [&]() INLINE {
                m0 = nullptr;
                ::operator delete(x0_2);
            };
            Guard<decltype(c8_)> c8{c8_, true};
            x0_3->v3(&x0_2->m30);
            c8.on = false;
            }
        } else {
            {
            auto c9_ = [&]() INLINE {
                m0 = nullptr;
                ::operator delete(x0_2);
            };
            Guard<decltype(c9_)> c9{c9_, true};
            x0_4 = x0_3->v2();
            c9.on = false;
            }
            x0_2->m50 = x0_4;
        }
    } else {
        x0_2->m50 = nullptr;
    }
    m10 = 1;
}
}

namespace at_835d80 {
struct C_835d80_4;
struct C_835d80_3;
struct C_835d80_2;
struct C_835d80;
struct C_835d80_1;
struct C_835d80_5;
struct C_835d80_4 {
    void sub_0835e60();
};
struct C_835d80_3 {
    void sub_0835f10();
};
struct C_835d80_2 {
};
struct C_835d80 {
    void f_835d80();
    char _0[0x10];
    void* m10;
    char _18[0x8];
    C_835d80_2 m20;
    char _21[0x1f];
    C_835d80_1* m40;
    char _48[0x110];
    Owner* m158;
    char _160[0x8];
    C_835d80_3 m168;
    char _169[0x1f];
    C_835d80_4 m188;
    char _189[0x17];
    void* m1a0;
    void* m1a8;
    void* m1b0;
    char _1b8[0x8];
    C_835d80_5* m1c0;
    char _1c8[0x10];
    std::__1::recursive_mutex m1d8;
};
struct C_835d80_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_835d80_5 {
    void sub_00b0b60();
};
extern char data_1b52ef0;
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
void C_835d80::f_835d80() {
    m1a0 = &data_1b59608;
    m1d8.~recursive_mutex();
    m1c0->sub_00b0b60();
    m1a0 = &data_1b59650;
    m1a8 = &data_1b59698;
    m1b0 = nullptr;
    m188.sub_0835e60();
    m168.sub_0835f10();
    Owner* x20_1 = m158;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_835d80_1* x0_5p = m40;
    m10 = &data_1b52ef0;
    if ((void*)&m20 != (void*)x0_5p) {
        if (!x0_5p) {
            return;
        }
        x0_5p->v5();
        return;
    }
    x0_5p->v4();
}
}

namespace at_835f10 {
struct C_835f10;
struct C_835f10_1;
struct C_835f10_2;
struct C_835f10 {
    void f_835f10();
    C_835f10_1* m0;
    C_835f10_1* m8;
};
struct C_835f10_1 {
    C_835f10_2* m0;
};
struct C_835f10_2 {
    virtual void v0();
    virtual void v1();
};
void C_835f10::f_835f10() {
    C_835f10_1* x20_1 = m0;
    if (x20_1) {
        C_835f10_1* x21_1 = m8;
        while ((unsigned long)x21_1 != (unsigned long)x20_1) {
            x21_1 = (C_835f10_1*)((char*)x21_1 - 8);
            C_835f10_2* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                x0_1->v1();
            }
        }
        C_835f10_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_837960 {
struct C_837960_0 {
    C_837960_0() {}
    C_837960_0(const C_837960_0&);
    void* m0;
    unsigned long m8;
};
extern char data_16d3dbc;
C_837960_0 f_837960() {
    C_837960_0 result;
    result.m0 = &data_16d3dbc;
    result.m8 = 4;
    return result;
}
}

namespace at_8387c0 {
struct C_8387c0;
struct C_8387c0_1;
struct C_8387c0_2;
struct C_8387c0 {
    void f_8387c0(C_8387c0_2* x1);
    char _0[0x4b8];
    void* m4b8;
    C_8387c0_1* m4c0;
};
struct C_8387c0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
struct C_8387c0_2 {
    void* m0;
    C_8387c0_1* m8;
};
void C_8387c0::f_8387c0(C_8387c0_2* x1) {
    void* x9_1 = x1->m0;
    C_8387c0_1* x8_1 = x1->m8;
    if (x8_1) {
        ((Owner*)x8_1)->__add_shared();
    }
    C_8387c0_1* x19_1 = m4c0;
    m4b8 = x9_1;
    m4c0 = x8_1;
    if (!x19_1 || __atomic_fetch_sub((unsigned long*)((char*)x19_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_1->v2(x1);
    ((Owner*)x19_1)->__release_weak();
}
}

namespace at_8389b0 {
struct C_8389b0;
struct C_8389b0_1;
struct C_8389b0_2;
struct C_8389b0 {
    void f_8389b0(C_8389b0_2* x1);
    void* m0;
    Owner* m8;
};
struct C_8389b0_1 {
    void sub_083e0a0();
    void* m0;
    Owner* m8;
};
struct C_8389b0_2 {
    char _0[0x628];
    void* m628;
    Owner* m630;
};
void C_8389b0::f_8389b0(C_8389b0_2* x1) {
    C_8389b0_1 fr0;
    fr0.sub_083e0a0();
    void* x8_1 = fr0.m0;
    Owner* x9_1 = fr0.m8;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    Owner* x21_1 = x1->m630;
    x1->m628 = x8_1;
    x1->m630 = x9_1;
    if (x21_1) {
        x21_1->__release_shared();
    }
    Owner* x21_2 = fr0.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    m0 = x1->m628;
    Owner* x8_3 = x1->m630;
    m8 = x8_3;
    if (x8_3) {
        x8_3->__add_shared();
    }
}
}

namespace at_83a1e0 {
struct C_83a1e0;
struct C_83a1e0_3;
struct C_83a1e0_1;
struct C_83a1e0_2;
struct C_83a1e0 {
    void sub_083de70(void*);
    void f_83a1e0(C_83a1e0_1* x1, C_83a1e0_2* x2);
    void* m0;
    void* m8;
};
struct C_83a1e0_3 {
    void* sub_0153a50(void*, void*);
};
struct C_83a1e0_1 {
    char _0[0x8];
    C_83a1e0_3 m8;
};
struct C_83a1e0_2 {
    void* m0;
    void* m8;
};
LOCAL void C_83a1e0::f_83a1e0(C_83a1e0_1* x1, C_83a1e0_2* x2) {
    auto v_1_ = x2->m8;
    void* x0_2 = x1->m8.sub_0153a50(x2->m0, v_1_);
    if (x0_2) {
        sub_083de70(((char*)x0_2 + 48));
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

namespace at_83b8d0 {
struct C_83b8d0;
struct C_83b8d0_1;
struct C_83b8d0 {
    void f_83b8d0();
    char _0[0x800];
    unsigned long m800;
    unsigned long m808;
    unsigned char m810;
};
struct C_83b8d0_1 {
    char _0[0x4e7];
    unsigned char m4e7;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_83b8d0::f_83b8d0() {
    m810 = 255;
    m808 = 0xfffffffffffffffful;
    m800 = 0xfffffffffffffffful;
    ((C_83b8d0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4e7 = 0;
}
}

namespace at_83b980 {
struct C_83b980_0;
struct C_83b980_1;
struct C_83b980_0 {
    void* m0;
};
struct C_83b980_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_83b980_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt16invalid_argumentD1Ev __asm__("_ZNSt16invalid_argumentD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
extern char data_16ba7ab;
extern char data_1b50ec0;
unsigned f_83b980(C_83b980_1* x0, unsigned long x1) {
    unsigned x0_1;
    C_83b980_0* x0_3;
    if (x0) {
        if (x1 < 5 || x0->m0 != 80 || x0->m1 != 97 || x0->m2 != 110 || x0->m3 != 101) {
            x0_1 = 0;
        } else {
            x0_1 = x0->m4 == 108;
        }
        return x0_1;
    }
    x0_3 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16ba7ab);
    cw.on = false;
    x0_3->m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
    lib___cxa_throw(x0_3, &data_1b50ec0, &lib__ZNSt16invalid_argumentD1Ev);
}
}

namespace at_83ba40 {
struct C_83ba40;
struct C_83ba40_1;
struct C_83ba40_2;
struct C_83ba40_3;
struct C_83ba40_4;
struct C_83ba40_5;
struct C_83ba40_6;
struct C_83ba40_7;
struct C_83ba40 {
    void f_83ba40(C_83ba40_6* x1, C_83ba40_7* x2, void* x3, void* x4, void* x5, void* x6, void* x7);
    C_83ba40_2* m0;
    C_83ba40_1* m8;
};
struct C_83ba40_1 {
    void sub_083bc20() noexcept;
};
struct C_83ba40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
    virtual void v8();
    virtual void v9();
};
struct C_83ba40_3 {
    void sub_083d870(unsigned long, void*);
    C_83ba40_2* m0;
    C_83ba40_1* m8;
};
struct C_83ba40_4 {
    C_83ba40_2* m0;
    C_83ba40_1* m8;
};
struct C_83ba40_5 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
};
struct C_83ba40_6 {
    unsigned m0;
};
struct C_83ba40_7 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void sub_08455c0(unsigned, void*, void*, void*, void*, void*);
extern char data_16d0780;
void C_83ba40::f_83ba40(C_83ba40_6* x1, C_83ba40_7* x2, void* x3, void* x4, void* x5, void* x6, void* x7) {
    unsigned long x0_2;
    unsigned x0_6;
    C_83ba40_1* x0_8;
    C_83ba40_2* x22_2;
    C_83ba40_1* x22_3;
    C_83ba40_2* x8_12;
    C_83ba40_1* x9_4;
    C_83ba40_3 fr30;
    C_83ba40_4 fr20;
    C_83ba40_5 fr0;
    x0_2 = (unsigned long)::operator new(1584);
    {
    auto c16_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(c16_)> c16{c16_, true};
    sub_08455c0((unsigned)x0_2, x3, x4, x5, x6, x7);
    c16.on = false;
    }
    fr30.sub_083d870(x0_2, x1);
    x22_2 = fr30.m0;
    if (x22_2) {
        {
        auto c17_ = [&]() INLINE {
            fr30.m8->sub_083bc20();
        };
        Guard<decltype(c17_)> c17{c17_, true};
        x22_2->v9();
        c17.on = false;
        }
        x0_6 = x22_2->v7();
        fr20.m0 = x22_2;
        x22_3 = fr30.m8;
        fr20.m8 = x22_3;
        if (x22_3) {
            ((Owner*)x22_3)->__add_shared();
        }
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.m10 = &data_16d0780;
        fr0.m18 = 26;
        {
        auto c18_ = [&]() INLINE {
            if (x22_3) {
                ((Owner*)x22_3)->__release_shared();
            }
            fr30.m8->sub_083bc20();
        };
        Guard<decltype(c18_)> c18{c18_, true};
        x2->sub_0fcffd0(&fr20, x0_6, &fr0);
        c18.on = false;
        }
        if (x22_3) {
            ((Owner*)x22_3)->__release_shared();
        }
        x1->m0 = x1->m0 + 1;
        x8_12 = fr30.m0;
        x9_4 = fr30.m8;
        x0_8 = nullptr;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        m0 = x8_12;
        m8 = x9_4;
    } else {
        x0_8 = fr30.m8;
        m0 = nullptr;
        m8 = nullptr;
    }
    x0_8->sub_083bc20();
}
}

namespace at_83bc80 {
struct C_83bc80_0;
struct C_83bc80_1;
struct C_83bc80_0 {
    void* m0;
};
struct C_83bc80_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_83bc80_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt16invalid_argumentD1Ev __asm__("_ZNSt16invalid_argumentD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
extern char data_16ba7ab;
extern char data_1b50ec0;
unsigned f_83bc80(C_83bc80_1* x0, unsigned long x1) {
    unsigned x0_1;
    C_83bc80_0* x0_3;
    if (x0) {
        if (x1 < 4 || x0->m0 != 76 || x0->m1 != 118 || x0->m2 != 48) {
            x0_1 = 0;
        } else {
            x0_1 = x0->m3 == 57;
        }
        return x0_1;
    }
    x0_3 = lib___cxa_allocate_exception(16);
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16ba7ab);
    cw.on = false;
    x0_3->m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
    lib___cxa_throw(x0_3, &data_1b50ec0, &lib__ZNSt16invalid_argumentD1Ev);
}
}

namespace at_83bd30 {
struct C_83bd30;
struct C_83bd30_1;
struct C_83bd30_2;
struct C_83bd30_3;
struct C_83bd30_4;
struct C_83bd30_5;
struct C_83bd30_6;
struct C_83bd30_7;
struct C_83bd30_8;
struct C_83bd30 {
    void f_83bd30(C_83bd30_7* x1, C_83bd30_8* x2, void* x3, void* x4, void* x5, void* x6, void* x7);
    C_83bd30_3* m0;
    C_83bd30_2* m8;
};
struct C_83bd30_1 {
    void* m0;
    char _8[0x408];
    void* m410;
    void* m418;
    void* m420;
    void* m428;
};
struct C_83bd30_2 {
    void sub_07eae40() noexcept;
};
struct C_83bd30_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned v7();
    virtual void v8();
    virtual void v9();
};
struct C_83bd30_4 {
    void sub_083d690(void*, void*);
    C_83bd30_3* m0;
    C_83bd30_2* m8;
};
struct C_83bd30_5 {
    C_83bd30_3* m0;
    C_83bd30_2* m8;
};
struct C_83bd30_6 {
    void* m0;
    void* m8;
    void* m10;
    unsigned long m18;
};
struct C_83bd30_7 {
    unsigned m0;
};
struct C_83bd30_8 {
    void sub_0fcffd0(void*, unsigned, void*);
};
void sub_0852060(unsigned, void*, void*, void*, void*, void*, void*);
extern char data_16d0780;
extern char data_1b74968;
extern char data_1bc28d8;
extern char data_1bc2940;
void C_83bd30::f_83bd30(C_83bd30_7* x1, C_83bd30_8* x2, void* x3, void* x4, void* x5, void* x6, void* x7) {
    C_83bd30_1* x0_2;
    unsigned x0_6;
    C_83bd30_2* x0_8;
    C_83bd30_3* x22_2;
    C_83bd30_2* x22_3;
    C_83bd30_3* x8_16;
    C_83bd30_2* x9_4;
    C_83bd30_4 fr30;
    C_83bd30_5 fr20;
    C_83bd30_6 fr0;
    x0_2 = (C_83bd30_1*)::operator new(1072);
    x0_2->m0 = &data_1b74968;
    {
    auto c16_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c16_)> c16{c16_, true};
    sub_0852060((unsigned)(unsigned long)x0_2, &data_1bc28d8, x3, x4, x5, x6, x7);
    c16.on = false;
    }
    x0_2->m0 = &data_1bc2940;
    x0_2->m410 = nullptr;
    x0_2->m418 = nullptr;
    x0_2->m420 = nullptr;
    x0_2->m428 = nullptr;
    fr30.sub_083d690(x0_2, x1);
    x22_2 = fr30.m0;
    if (x22_2) {
        {
        auto c17_ = [&]() INLINE {
            fr30.m8->sub_07eae40();
        };
        Guard<decltype(c17_)> c17{c17_, true};
        x22_2->v9();
        c17.on = false;
        }
        x0_6 = x22_2->v7();
        fr20.m0 = x22_2;
        x22_3 = fr30.m8;
        fr20.m8 = x22_3;
        if (x22_3) {
            ((Owner*)x22_3)->__add_shared();
        }
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        fr0.m10 = &data_16d0780;
        fr0.m18 = 26;
        {
        auto c18_ = [&]() INLINE {
            if (x22_3) {
                ((Owner*)x22_3)->__release_shared();
            }
            fr30.m8->sub_07eae40();
        };
        Guard<decltype(c18_)> c18{c18_, true};
        x2->sub_0fcffd0(&fr20, x0_6, &fr0);
        c18.on = false;
        }
        if (x22_3) {
            ((Owner*)x22_3)->__release_shared();
        }
        x1->m0 = x1->m0 + 1;
        x8_16 = fr30.m0;
        x9_4 = fr30.m8;
        x0_8 = nullptr;
        fr30.m0 = nullptr;
        fr30.m8 = nullptr;
        m0 = x8_16;
        m8 = x9_4;
    } else {
        x0_8 = fr30.m8;
        m0 = nullptr;
        m8 = nullptr;
    }
    x0_8->sub_07eae40();
}
}

namespace at_83d400 {
struct C_83d400;
struct C_83d400_1;
struct C_83d400 {
    bool f_83d400();
    char _0[0x8];
    unsigned m8;
};
struct C_83d400_1 {
    char _0[0x4d8];
    unsigned m4d8;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
bool C_83d400::f_83d400() {
    unsigned x19_1 = m8;
    return ((C_83d400_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4d8 >= x19_1;
}
}

namespace at_83ddf0 {
struct C_83ddf0;
struct C_83ddf0_1;
struct C_83ddf0_2;
struct C_83ddf0 {
    void f_83ddf0(C_83ddf0_2* x1);
    C_83ddf0_1* m0;
    Owner* m8;
};
struct C_83ddf0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5(void*);
};
struct C_83ddf0_2 {
    C_83ddf0_1* m0;
    Owner* m8;
};
void sub_00953c0();
extern char data_1cab8d8;
void C_83ddf0::f_83ddf0(C_83ddf0_2* x1) {
    C_83ddf0_1* x21_1 = x1->m0;
    sub_00953c0();
    if (!x21_1 || !(x21_1->v5(&data_1cab8d8) >> 0 & 1)) {
        m0 = nullptr;
        m8 = nullptr;
    } else {
        Owner* x8_3 = x1->m8;
        m0 = x21_1;
        m8 = x8_3;
        if (x8_3) {
            x8_3->__add_shared();
        }
    }
}
}

}
// family 0x0830160 _ZN3per9at_8301608C_8301608f_830160Ev
// family 0x08309d0 _ZN3per9at_8309d08C_8309d08f_8309d0EPNS0_10C_8309d0_2E
// family 0x0830a60 _ZN3per9at_830a608C_830a608f_830a60EPNS0_10C_830a60_2E
// family 0x0830ff0 _ZN3per9at_830ff08f_830ff0EPNS0_10C_830ff0_2E
// family 0x0831100 _ZN3per9at_8311008C_8311008f_831100Ev
// family 0x08311b0 _ZN3per9at_8311b08f_8311b0EPNS0_10C_8311b0_1EPNS0_10C_8311b0_2E
// family 0x0831630 _ZN3per9at_8316308C_8316308f_831630Ev
// family 0x0831750 _ZN3per9at_8317508C_8317508f_831750Ev
// family 0x0832560 _ZN3per9at_8325608C_8325608f_832560Ev
// family 0x0832570 _ZN3per9at_8325708C_8325708f_832570Ev
// family 0x0833400 _ZN3per9at_8334008C_8334008f_833400EPNS0_10C_833400_3EjPNS0_10C_833400_4E
// family 0x0835d80 _ZN3per9at_835d808C_835d808f_835d80Ev
// family 0x0835f10 _ZN3per9at_835f108C_835f108f_835f10Ev
// family 0x0837960 _ZN3per9at_8379608f_837960Ev
// family 0x08387c0 _ZN3per9at_8387c08C_8387c08f_8387c0EPNS0_10C_8387c0_2E
// family 0x08389b0 _ZN3per9at_8389b08C_8389b08f_8389b0EPNS0_10C_8389b0_2E
// family 0x083a1e0 _ZN3per9at_83a1e08C_83a1e08f_83a1e0EPNS0_10C_83a1e0_1EPNS0_10C_83a1e0_2E
// family 0x083b8d0 _ZN3per9at_83b8d08C_83b8d08f_83b8d0Ev
// family 0x083b980 _ZN3per9at_83b9808f_83b980EPNS0_10C_83b980_1Em
// family 0x083ba40 _ZN3per9at_83ba408C_83ba408f_83ba40EPNS0_10C_83ba40_6EPNS0_10C_83ba40_7EPvS6_S6_S6_S6_
// family 0x083bc80 _ZN3per9at_83bc808f_83bc80EPNS0_10C_83bc80_1Em
// family 0x083bd30 _ZN3per9at_83bd308C_83bd308f_83bd30EPNS0_10C_83bd30_7EPNS0_10C_83bd30_8EPvS6_S6_S6_S6_
// family 0x083d400 _ZN3per9at_83d4008C_83d4008f_83d400Ev
// family 0x083ddf0 _ZN3per9at_83ddf08C_83ddf08f_83ddf0EPNS0_10C_83ddf0_2E
