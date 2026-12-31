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
#include "lib/vec.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_a90050 {
struct C_a90050;
struct C_a90050_1;
struct C_a90050 {
    void sub_0fac040();
    void f_a90050();
    char _0[0x648];
    float m648;
};
struct C_a90050_1 {
    float m0;
};
extern C_a90050_1 data_1cc6e88;
void C_a90050::f_a90050() {
    float s0_2 = data_1cc6e88.m0 + m648;
    m648 = s0_2;
    if (s0_2 > 2.0f) {
        sub_0fac040();
        return;
    }
}
}

namespace at_a902d0 {
struct C_a902d0;
struct C_a902d0_1;
struct C_a902d0_2;
struct C_a902d0 {
    void sub_0fac040();
    void f_a902d0();
    char _0[0x648];
    float m648;
};
struct C_a902d0_1 {
    float m0;
};
struct C_a902d0_2 {
    float m0;
};
extern C_a902d0_1 data_16af9b4;
extern C_a902d0_2 data_1cc6e88;
void C_a902d0::f_a902d0() {
    float s0_2 = data_1cc6e88.m0 + m648;
    float t2 = data_16af9b4.m0;
    m648 = s0_2;
    if (s0_2 > t2) {
        sub_0fac040();
        return;
    }
}
}

namespace at_a90300 {
struct C_a90300;
struct C_a90300_1;
struct C_a90300_2;
struct C_a90300_3;
struct C_a90300_4;
struct C_a90300 {
    void f_a90300();
    char _0[0x4f0];
    C_a90300_3* m4f0;
};
struct C_a90300_1 {
    void* m0;
    unsigned long m8;
};
struct C_a90300_2 {
    void* m0;
    unsigned long m8;
};
struct C_a90300_3 {
    char _0[0x58];
    C_a90300_4* m58;
};
struct C_a90300_4 {
    void sub_10d4ee0(void*, void*);
};
extern char data_16bba05;
extern char data_16dc7b9;
void C_a90300::f_a90300() {
    C_a90300_1 fr10;
    C_a90300_2 fr0;
    C_a90300_3* x8_1 = m4f0;
    fr0.m0 = &data_16bba05;
    fr0.m8 = 8;
    C_a90300_4* x0_1 = x8_1->m58;
    if (x0_1) {
        fr10.m0 = &data_16dc7b9;
        fr10.m8 = 5;
        x0_1->sub_10d4ee0(&fr10, &fr0);
    }
}
}

namespace at_a90370 {
struct C_a90370;
struct C_a90370_1;
struct C_a90370_2;
struct C_a90370_3;
struct C_a90370_4;
struct C_a90370_5;
struct C_a90370 {
    void f_a90370() noexcept;
    char _0[0x4b0];
    C_a90370_1* m4b0;
    char _4b8[0xe8];
    void* m5a0;
    C_a90370_3* m5a8;
};
struct C_a90370_1 {
    void sub_1055830(unsigned, void*, float);
    char _0[0xa0];
    C_a90370_5* ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_a90370_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned);
};
struct C_a90370_3 {
    void sub_0a8e870() noexcept;
};
struct C_a90370_4 {
    void* m0;
    C_a90370_3* m8;
};
struct C_a90370_5 {
    char _0[0x8];
    C_a90370_2* m8;
};
void C_a90370::f_a90370() noexcept {
    C_a90370_1* x0_1;
    C_a90370_2* x0_2;
    C_a90370_3* x20_1;
    void* x8_1;
    C_a90370_1* x8_2;
    C_a90370_4 fr0;
    x0_1 = m4b0;
    x8_1 = m5a0;
    x20_1 = m5a8;
    fr0.m0 = x8_1;
    fr0.m8 = x20_1;
    if (x20_1) {
        ((Owner*)x20_1)->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        x20_1->sub_0a8e870();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_1->sub_1055830(1, &fr0, 0.0f);
    cw.on = false;
    if (x20_1) {
        ((Owner*)x20_1)->__release_shared();
    }
    x8_2 = m4b0;
    if ((int)x8_2->mb8 >= 2) {
        x0_2 = x8_2->ma0->m8;
        if (x0_2) {
            x0_2->v6(1);
        }
    }
}
}

namespace at_a90870 {
struct C_a90870;
struct C_a90870_1;
struct C_a90870 {
    void sub_0fac040();
    void f_a90870() noexcept;
    char _0[0x4f0];
    C_a90870_1* m4f0;
};
struct C_a90870_1 {
    void sub_0e3e5d0();
};
void C_a90870::f_a90870() noexcept {
    m4f0->sub_0e3e5d0();
    sub_0fac040();
}
}

namespace at_a908a0 {
struct C_a908a0;
struct C_a908a0_1;
struct C_a908a0_2;
struct C_a908a0_3;
struct C_a908a0_4;
struct C_a908a0_5;
struct C_a908a0_6;
struct C_a908a0_7;
struct C_a908a0_8;
struct C_a908a0_9;
struct C_a908a0 {
    void f_a908a0(C_a908a0_6* x1) noexcept;
    char _0[0x4d0];
    C_a908a0_3* m4d0;
    char _4d8[0x28];
    C_a908a0_9* m500;
    char _508[0xe8];
    V4 m5f0;
    char _600[0x20];
    V4 m620;
    char _630[0x14];
    unsigned short m644;
};
struct C_a908a0_1 {
    double m0;
    float m8;
    char _c[0x4];
};
struct C_a908a0_2 {
    char _0[0x8];
    void* m8;
};
struct C_a908a0_3 {
    char _0[0x170];
    C_a908a0_4* m170;
    Owner* m178;
};
struct C_a908a0_4 {
    virtual unsigned v0(void*);
    char _8[0x668];
    C_a908a0_5* m670;
};
struct C_a908a0_5 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(void*);
};
struct C_a908a0_6 {
    V4 m0;
};
struct C_a908a0_7 {
    unsigned char m0;
};
struct C_a908a0_8 {
    void* m0;
};
struct C_a908a0_9 {
    char _0[0x60];
    C_a908a0_2* m60;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b53138;
extern C_a908a0_7 data_1cab5b8;
extern __attribute__((aligned(8))) C_a908a0_8 data_1cab5c0;
void C_a908a0::f_a908a0(C_a908a0_6* x1) noexcept {
    C_a908a0_1 fr0;
    C_a908a0_2* x8_2 = m500->m60;
    if (!x8_2 || (unsigned long)x8_2->m8 == 0xfffffffffffffffful) {
        C_a908a0_3* x22_1 = m4d0;
        C_a908a0_4* x21_1 = x22_1->m170;
        if (!((unsigned long)__atomic_load_n(&data_1cab5b8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab5b8) != 0) {
            data_1cab5c0.m0 = &data_1b53138;
            __cxa_guard_release(&data_1cab5b8);
        }
        if (x21_1 && x21_1->v0(&data_1cab5c0) >> 0 & 1) {
            Owner* x22_2 = x22_1->m178;
            if (x22_2) {
                x22_2->__add_shared();
                x22_2->__release_shared();
            }
            m5f0 = vAdd(m5f0, x1->m0);
            V4 q0_3 = m620;
            C_a908a0_5* x0_3 = x21_1->m670;
            fr0.m0 = vGetD(q0_3);
            fr0.m8 = vGet(q0_3, 2);
            x0_3->v35(&fr0);
            m644 = 0;
        }
    }
}
}

namespace at_a909f0 {
struct C_a909f0;
struct C_a909f0_1;
struct C_a909f0_2;
struct C_a909f0_3;
struct C_a909f0_4;
struct C_a909f0_5;
struct C_a909f0 {
    void f_a909f0() noexcept;
    char _0[0x170];
    C_a909f0_2* m170;
    Owner* m178;
};
struct C_a909f0_1 {
    double m0;
    float m8;
    char _c[0x4];
};
struct C_a909f0_2 {
    virtual unsigned v0(void*);
    char _8[0x668];
    C_a909f0_3* m670;
};
struct C_a909f0_3 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(void*);
};
struct C_a909f0_4 {
    unsigned char m0;
};
struct C_a909f0_5 {
    void* m0;
};
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b53138;
extern C_a909f0_4 data_1cab5b8;
extern __attribute__((aligned(8))) C_a909f0_5 data_1cab5c0;
void C_a909f0::f_a909f0() noexcept {
    C_a909f0_1 fr0;
    C_a909f0_2* x19_1 = m170;
    if (!((unsigned long)__atomic_load_n(&data_1cab5b8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab5b8) != 0) {
        data_1cab5c0.m0 = &data_1b53138;
        __cxa_guard_release(&data_1cab5b8);
    }
    if (x19_1 && x19_1->v0(&data_1cab5c0) >> 0 & 1) {
        Owner* x20_2 = m178;
        if (x20_2) {
            x20_2->__add_shared();
            x20_2->__release_shared();
        }
        C_a909f0_3* x0_3 = x19_1->m670;
        V4 q0_1 = *(V4*)&nn::util::Vector3f::ConstantZero;
        fr0.m0 = vGetD(q0_1);
        fr0.m8 = vGet(q0_1, 2);
        x0_3->v35(&fr0);
    }
}
}

namespace at_a925f0 {
struct C_a925f0;
struct C_a925f0_1;
struct C_a925f0_2;
struct C_a925f0_3;
struct C_a925f0_4;
struct C_a925f0_5;
struct C_a925f0_6;
struct C_a925f0_7;
struct C_a925f0 {
    C_a925f0_1 f_a925f0();
    char _0[0x8];
    C_a925f0_2* m8;
};
struct C_a925f0_1 {
    C_a925f0_1() {}
    C_a925f0_1(const C_a925f0_1&);
    void* m0;
};
struct C_a925f0_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x284];
    unsigned char m2c8;
    char _2c9[0x3];
    unsigned m2cc;
};
struct C_a925f0_3 {
    void* m0;
    void* m8;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned long m20;
};
struct C_a925f0_4 {
    void* m0;
    void* m8;
};
struct C_a925f0_5 {
    void* m0;
    void* m8;
};
struct C_a925f0_6 {
    void sub_009d3b0();
    void sub_009fd60(void*, unsigned, unsigned, unsigned, float);
};
struct C_a925f0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void* lib___builtin_strlen(void*) __asm__("__builtin_strlen");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern __attribute__((aligned(8))) C_a925f0_5 data_16c4ac9;
extern char data_1b50000;
extern C_a925f0_6 data_1ca1d70;
extern C_a925f0_7 data_1cab240;
C_a925f0_1 C_a925f0::f_a925f0() {
    unsigned t2;
    C_a925f0_1* x19_1;
    C_a925f0_1* x8;
    void* x8_6;
    C_a925f0_2* x9_1;
    void* x9_2;
    C_a925f0_1 result;
    C_a925f0_3 fr18;
    C_a925f0_4 fr8;
    x8 = &result;
    x9_1 = m8;
    if ((x9_1->m40 & 1073742103) == 279 && x9_1->m2c8 != 0) {
        t2 = x9_1->m2cc;
        x9_1->m2cc = t2 - 1;
        if ((int)t2 <= 1) {
            x19_1 = x8;
            x9_1->m2c8 = 0;
            fr18.m20 = 19;
            fr18.m10 = 4800843;
            x9_2 = data_16c4ac9.m0;
            x8_6 = data_16c4ac9.m8;
            fr18.m1c = 0;
            fr18.m14 = 0;
            fr18.m18 = 0;
            fr18.m0 = x9_2;
            fr18.m8 = x8_6;
            if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
                {
                auto c4_ = [&]() INLINE {
                    __cxa_guard_abort(&data_1cab240);
                };
                Guard<decltype(c4_)> c4{c4_, true};
                data_1ca1d70.sub_009d3b0();
                c4.on = false;
                }
                sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
                __cxa_guard_release(&data_1cab240);
            }
            fr8.m0 = &fr18;
            fr8.m8 = (void*)(__builtin_strlen((char*)&fr18));
            data_1ca1d70.sub_009fd60(&fr8, 1, 0, 0, 1.0f);
            x8 = x19_1;
        }
    }
    x8->m0 = nullptr;
    return result;
}
}

namespace at_a95ab0 {
struct C_a95ab0;
struct C_a95ab0_1;
struct C_a95ab0_2;
struct C_a95ab0 {
    void sub_0943e90(void*, void*, void*);
    void f_a95ab0(void* x1);
    void* m0;
};
struct C_a95ab0_1 {
    void* m0;
    unsigned long m8;
};
struct C_a95ab0_2 {
    void* m0;
    void* m8;
};
extern char data_16b860c;
extern char data_1bf3f98;
void C_a95ab0::f_a95ab0(void* x1) {
    C_a95ab0_1 fr10;
    C_a95ab0_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16b860c;
    fr10.m8 = 7;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf3f98;
}
}

namespace at_a96350 {
struct C_a96350;
struct C_a96350_1;
struct C_a96350_2;
struct C_a96350_3;
struct C_a96350_4;
struct C_a96350_5;
struct C_a96350 {
    unsigned f_a96350(C_a96350_4* x1, C_a96350_5* x2);
    void* m0;
    C_a96350_3* m8;
};
struct C_a96350_1 {
    void* m0;
    C_a96350_3* m8;
};
struct C_a96350_2 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char m4;
    unsigned char m5;
    unsigned char m6;
};
struct C_a96350_3 {
    void sub_0a951c0();
};
struct C_a96350_4 {
    void sub_0a96460(void*);
};
struct C_a96350_5 {
    C_a96350_2* m0;
    void* m8;
};
unsigned C_a96350::f_a96350(C_a96350_4* x1, C_a96350_5* x2) {
    C_a96350_2* x9_1 = x2->m0;
    if (!x9_1) {
        return 0;
    }
    if ((unsigned long)x2->m8 != 7) {
        return 0;
    }
    if (x9_1->m0 != 83) {
        return 0;
    }
    if (x9_1->m1 != 104) {
        return 0;
    }
    if (x9_1->m2 != 111) {
        return 0;
    }
    if (x9_1->m3 != 119) {
        return 0;
    }
    if (x9_1->m4 != 77) {
        return 0;
    }
    if (x9_1->m5 != 97) {
        return 0;
    }
    if (x9_1->m6 != 112) {
        return 0;
    }
    C_a96350_1 fr0;
    fr0.m0 = m0;
    C_a96350_3* x9_4 = m8;
    fr0.m8 = x9_4;
    if (x9_4) {
        ((Owner*)x9_4)->__add_shared();
    }
    x1->sub_0a96460(&fr0);
    fr0.m8->sub_0a951c0();
    return 1;
}
}

namespace at_a96db0 {
struct C_a96db0_0;
struct C_a96db0_1;
struct C_a96db0_0 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_a96db0_1 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_a96db0_0 data_1c971c0;
extern C_a96db0_1 data_1cab1d8;
void f_a96db0() {
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(25);
}
}

namespace at_a97290 {
struct C_a97290_3;
struct C_a97290;
struct C_a97290_1;
struct C_a97290_2;
struct C_a97290_3 {
    void sub_07e57e0(void*);
};
struct C_a97290 {
    void f_a97290(void* x1);
    char _0[0x18];
    C_a97290_3 m18;
};
struct C_a97290_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_a97290_2 {
    void* m0;
    char _8[0x18];
    C_a97290_1* m20;
    char _28[0x8];
};
extern char data_1bf44a0;
void C_a97290::f_a97290(void* x1) {
    C_a97290_1* x0_3p;
    C_a97290_2 fr0;
    m18.sub_07e57e0(x1);
    fr0.m0 = &data_1bf44a0;
    fr0.m20 = (C_a97290_1*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_a97290_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    m18.sub_07e57e0(&fr0);
    c3.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
}
}

namespace at_a97710 {
struct C_a97710_0;
struct C_a97710_5;
struct C_a97710_1;
struct C_a97710_2;
struct C_a97710_3;
struct C_a97710_4;
struct C_a97710_0 {
    void sub_0990250();
};
struct C_a97710_5 {
    void sub_0f7b130(unsigned);
};
struct C_a97710_1 {
    char _0[0x680];
    C_a97710_5 m680;
};
struct C_a97710_2 {
    void sub_098ff90(unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    C_a97710_1* m18;
    C_a97710_0* m20;
};
struct C_a97710_3 {
    void sub_0ecc6e0();
};
struct C_a97710_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern char data_1be0b68;
extern C_a97710_3 data_1c971c0;
extern C_a97710_4 data_1cab1d8;
void f_a97710() {
    C_a97710_0* x19_1;
    C_a97710_1* x8_4;
    C_a97710_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c3_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c3_)> c3{c3_, true};
        data_1c971c0.sub_0ecc6e0();
        c3.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    fr8.sub_098ff90(25);
    x8_4 = fr8.m18;
    x19_1 = fr8.m20;
    if (x8_4) {
        if (x19_1) {
            ((Owner*)x19_1)->__add_shared();
        }
        x8_4->m680.sub_0f7b130(3);
        x19_1->sub_0990250();
    }
    fr8.m0 = &data_1be0b68;
    x19_1->sub_0990250();
    if (fr8.m10 != 0) {
        fr8.m8->unlock();
    }
}
}

namespace at_a988a0 {
struct C_a988a0;
struct C_a988a0_1;
struct C_a988a0 {
    void sub_001de40();
    void f_a988a0();
    char _0[0x390];
    void* m390;
    C_a988a0_1* m398;
    char _3a0[0x8];
    void* m3a8;
    Owner* m3b0;
};
struct C_a988a0_1 {
    void sub_0a99720();
};
void sub_0a99720(void*);
LOCAL void C_a988a0::f_a988a0() {
    m390 = nullptr;
    C_a988a0_1* x0_1 = m398;
    m398 = nullptr;
    x0_1->sub_0a99720();
    sub_0a99720(nullptr);
    Owner* x0_3 = m3b0;
    m3a8 = nullptr;
    m3b0 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    sub_001de40();
}
}

namespace at_a98e90 {
struct C_a98e90_2;
struct C_a98e90;
struct C_a98e90_1;
struct C_a98e90_2 {
};
struct C_a98e90 {
    void sub_0a98ee0(unsigned);
    void f_a98e90();
    char _0[0x80];
    C_a98e90_1* m80;
    char _88[0x1d8];
    C_a98e90_2 m260;
    char _261[0x13f];
    unsigned char m3a0;
    char _3a1[0x17];
    unsigned char m3b8;
    char _3b9[0x3];
    unsigned m3bc;
};
struct C_a98e90_1 {
    void sub_0fb68e0(void*);
};
void C_a98e90::f_a98e90() {
    C_a98e90_1* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&m260);
    }
    m3b8 = 0;
    m3bc = 0;
    m3a0 = 1;
    sub_0a98ee0(0);
}
}

namespace at_a98ee0 {
struct C_a98ee0;
struct C_a98ee0_1;
struct C_a98ee0 {
    void f_a98ee0(bool p1) noexcept;
    char _0[0x3a8];
    C_a98ee0_1* m3a8;
    Owner* m3b0;
};
struct C_a98ee0_1 {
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
    char _8[0x38];
    unsigned m40;
};
void C_a98ee0::f_a98ee0(bool p1) noexcept {
    Owner* x0_2;
    C_a98ee0_1* x21_2;
    Owner* x0_1 = m3b0;
    if (x0_1) {
        x0_2 = x0_1->lock();
    } else {
        x0_2 = nullptr;
    }
    if (!x0_2) {
        x21_2 = nullptr;
    } else {
        x21_2 = m3a8;
    }
    if (isAlive(Copy((const void*)x21_2, (Owner*)x0_2))) {
        bool x8_5 = isActive((const void*)x21_2);
        x21_2->m40 = (p1 == 0 ? x21_2->m40 & 0xfffffffe : x21_2->m40 | 1);
        if (x8_5 != isActive((const void*)x21_2)) {
            x21_2->v10();
        }
    }
    if (x0_2) {
        x0_2->__release_shared();
    }
}
}

namespace at_a993e0 {
struct C_a993e0_0;
struct C_a993e0_3;
struct C_a993e0_1;
struct C_a993e0_2;
struct C_a993e0_0 {
    void* m0;
};
struct C_a993e0_3 {
    void sub_0a99440();
};
struct C_a993e0_1 {
    char _0[0x40];
    unsigned m40;
    char _44[0x26c];
    C_a993e0_3 m2b0;
    char _2b1[0x10b];
    float m3bc;
};
struct C_a993e0_2 {
    float m0;
};
extern C_a993e0_2 data_1cc6e88;
void f_a993e0(C_a993e0_0* __restrict x0, C_a993e0_1* x1) {
    if ((x1->m40 & 1073742103) == 279) {
        x1->m2b0.sub_0a99440();
        float s0_2 = x1->m3bc - data_1cc6e88.m0;
        x1->m3bc = (s0_2 < 0.0f ? 0.0f : s0_2);
    }
    x0->m0 = nullptr;
}
}

namespace at_a99780 {
struct C_a99780;
struct C_a99780_1;
struct C_a99780_2;
struct C_a99780_3;
struct C_a99780_4;
struct C_a99780 {
    void f_a99780();
    char _0[0x390];
    C_a99780_3* m390;
};
struct C_a99780_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual C_a99780_2* v33();
};
struct C_a99780_2 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23(unsigned);
};
struct C_a99780_3 {
    char _0[0xe8];
    C_a99780_1* me8;
    Owner* mf0;
    char _f8[0x1e8];
    C_a99780_4* m2e0;
};
struct C_a99780_4 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21(unsigned);
    char _8[0x1bc];
    unsigned char m1c4;
};
void C_a99780::f_a99780() {
    C_a99780_1* x0_2;
    C_a99780_2* x0_3;
    Owner* x19_2;
    C_a99780_3* x8_6;
    m390->m2e0->m1c4 = 1;
    m390->m2e0->v21(1);
    x8_6 = m390;
    x0_2 = x8_6->me8;
    x19_2 = x8_6->mf0;
    if (x19_2) {
        x19_2->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_2) {
            x19_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_3 = x0_2->v33();
    cw.on = false;
    cw.on = true;
    x0_3->v23(0);
    cw.on = false;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_a99890 {
struct C_a99890;
struct C_a99890_1;
struct C_a99890_2;
struct C_a99890_3;
struct C_a99890_4;
struct C_a99890 {
    void sub_0a98ee0(unsigned);
    void sub_0a9b750();
    void f_a99890();
    char _0[0x390];
    C_a99890_3* m390;
};
struct C_a99890_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual C_a99890_2* v33();
};
struct C_a99890_2 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23(unsigned);
};
struct C_a99890_3 {
    char _0[0xe8];
    C_a99890_1* me8;
    Owner* mf0;
    char _f8[0x1e8];
    C_a99890_4* m2e0;
};
struct C_a99890_4 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21(unsigned);
    char _8[0x1bc];
    unsigned char m1c4;
};
void C_a99890::f_a99890() {
    C_a99890_1* x0_3;
    C_a99890_2* x0_4;
    Owner* x20_1;
    C_a99890_3* x8_6;
    m390->m2e0->m1c4 = 0;
    m390->m2e0->v21(0);
    sub_0a9b750();
    x8_6 = m390;
    x0_3 = x8_6->me8;
    x20_1 = x8_6->mf0;
    if (x20_1) {
        x20_1->__add_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_1) {
            x20_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_4 = x0_3->v33();
    cw.on = false;
    cw.on = true;
    x0_4->v23(1);
    cw.on = false;
    if (x20_1) {
        x20_1->__release_shared();
    }
    sub_0a98ee0(1);
}
}

namespace at_a9a430 {
struct C_a9a430;
struct C_a9a430_1;
struct C_a9a430_2;
struct C_a9a430 {
    void sub_0943e90(void*, void*, void*);
    void f_a9a430(void* x1);
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
};
struct C_a9a430_1 {
    void* m0;
    unsigned long m8;
};
struct C_a9a430_2 {
    void* m0;
    void* m8;
};
extern char data_16ba21f;
extern char data_1bf4798;
void C_a9a430::f_a9a430(void* x1) {
    C_a9a430_1 fr10;
    C_a9a430_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16ba21f;
    fr10.m8 = 12;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1bf4798;
    m2e0 = nullptr;
    m2e8 = nullptr;
}
}

namespace at_a9b670 {
struct C_a9b670;
struct C_a9b670_1;
struct C_a9b670_2;
struct C_a9b670 {
    unsigned long f_a9b670();
    char _0[0x390];
    C_a9b670_2* m390;
    char _398[0x8];
    unsigned char m3a0;
};
struct C_a9b670_1 {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_a9b670_2 {
    char _0[0xe8];
    C_a9b670_1* me8;
    Owner* mf0;
};
unsigned long C_a9b670::f_a9b670() {
    C_a9b670_1* x0_2;
    unsigned x0_3;
    Owner* x19_1;
    unsigned x20_1;
    C_a9b670_2* x8_2;
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m3a0 == 1) {
        x20_1 = 1;
    } else {
        x8_2 = m390;
        x0_2 = x8_2->me8;
        x19_1 = x8_2->mf0;
        if (x19_1) {
            x19_1->__add_shared();
        }
        cw.on = true;
        x0_3 = x0_2->v23(0);
        cw.on = false;
        x20_1 = x0_3;
        if (x19_1) {
            x19_1->__release_shared();
        }
    }
    return (unsigned long)(x20_1 & 1);
}
}

namespace at_a9d9f0 {
struct C_a9d9f0 {
    void sub_0a9dac0(unsigned long);
    void f_a9d9f0(void* x1);
};
void sub_0a9da50(unsigned, void*, void*);
extern char data_16e8477;
void C_a9d9f0::f_a9d9f0(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(736);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0a9da50((unsigned)x0_2, x1, &data_16e8477);
    cw.on = false;
    sub_0a9dac0(x0_2);
}
}

namespace at_a9e240 {
struct C_a9e240_0;
struct C_a9e240_1;
struct C_a9e240_0 {
    void sub_0a9e2f0();
    void* m0;
    Owner* m8;
};
struct C_a9e240_1 {
    void* m0;
    Owner* m8;
};
void f_a9e240(void* x0, void* x1, C_a9e240_1* x2) {
    Owner* x19_1;
    C_a9e240_0 fr0;
    x19_1 = x2->m8;
    fr0.m0 = x2->m0;
    fr0.m8 = x19_1;
    x2->m0 = nullptr;
    x2->m8 = nullptr;
    {
    auto c3_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    fr0.sub_0a9e2f0();
    c3.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_a9e2f0 {
struct C_a9e2f0;
struct C_a9e2f0_1;
struct C_a9e2f0_2;
struct C_a9e2f0 {
    void f_a9e2f0();
    C_a9e2f0_1* m0;
    C_a9e2f0_2* m8;
};
struct C_a9e2f0_1 {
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
    virtual unsigned v13(void*);
    void sub_0a9e380();
};
struct C_a9e2f0_2 {
    void sub_0a9bf60() noexcept;
};
void sub_0a9ced0();
extern char data_1cb8a60;
LOCAL void C_a9e2f0::f_a9e2f0() {
    C_a9e2f0_1* x19_1;
    C_a9e2f0_2* x20_2;
    x19_1 = m0;
    sub_0a9ced0();
    auto cw_ = [&]() INLINE {
        x20_2->sub_0a9bf60();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (!x19_1 || !(x19_1->v13(&data_1cb8a60) >> 0 & 1)) {
        x20_2 = nullptr;
    } else {
        x20_2 = m8;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
        }
        cw.on = true;
        x19_1->sub_0a9e380();
        cw.on = false;
    }
    x20_2->sub_0a9bf60();
}
}

namespace at_a9e380 {
struct C_a9e380;
struct C_a9e380_5;
struct C_a9e380_1;
struct C_a9e380_2;
struct C_a9e380_3;
struct C_a9e380_4;
struct C_a9e380 {
    C_a9e380_4* sub_0022780(unsigned long);
    void f_a9e380();
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_a9e380_5 {
    void sub_0a99490(unsigned);
};
struct C_a9e380_1 {
    char _0[0x2b0];
    C_a9e380_5 m2b0;
    char _2b1[0x107];
    unsigned char m3b8;
};
struct C_a9e380_2 {
    void sub_0a9e420(void*);
    C_a9e380_1* m0;
    C_a9e380_3* m8;
};
struct C_a9e380_3 {
    void sub_0a97f20();
};
struct C_a9e380_4 {
    void* m0;
};
void C_a9e380::f_a9e380() {
    C_a9e380_1* x8_2;
    C_a9e380_2 fr0;
    unsigned long x8_1 = m100;
    if (m108 != x8_1) {
        unsigned long x20_1 = 0;
        do {
            void* x1_2 = sub_0022780(x20_1)->m0;
            fr0.sub_0a9e420(x1_2);
            x8_2 = fr0.m0;
            if (!x8_2) {
                C_a9e380_3* x0_4 = fr0.m8;
                x0_4->sub_0a97f20();
                unsigned long x8_3 = m100;
                x20_1 = x20_1 + 1;
                if (x20_1 < (unsigned long)((long)(m108 - x8_3) >> 3)) {
                    continue;
                }
            } else {
                break;
            }
            return;
        } while (1);
        if (x8_2->m3b8 == 0) {
            x8_2->m3b8 = 1;
            x8_2->m2b0.sub_0a99490(1);
        }
        fr0.m8->sub_0a97f20();
    }
}
}

namespace at_a9e9d0 {
struct C_a9e9d0 {
    void sub_0a9dac0(unsigned long);
    void f_a9e9d0(void* x1);
};
void sub_0a9da50(unsigned, void*, void*);
extern char data_16e6d86;
void C_a9e9d0::f_a9e9d0(void* x1) {
    unsigned long x0_2;
    x0_2 = (unsigned long)::operator new(736);
    auto cw_ = [&]() INLINE {
        ::operator delete((void*)x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0a9da50((unsigned)x0_2, x1, &data_16e6d86);
    cw.on = false;
    sub_0a9dac0(x0_2);
}
}

namespace at_a9fdc0 {
struct C_a9fdc0_0;
struct C_a9fdc0_1;
struct C_a9fdc0_0 {
    unsigned char m0;
};
struct C_a9fdc0_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16b6bde;
extern C_a9fdc0_0 data_1cb8aa8;
extern C_a9fdc0_1 data_1cb8ab0;
void* f_a9fdc0() {
    if (!((unsigned long)__atomic_load_n(&data_1cb8aa8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb8aa8) != 0) {
        data_1cb8ab0.m0 = &data_16b6bde;
        data_1cb8ab0.m8 = 28;
        __cxa_guard_release(&data_1cb8aa8);
    }
    return &data_1cb8ab0;
}
}

namespace at_a9fe20 {
struct C_a9fe20_0;
struct C_a9fe20_1;
struct C_a9fe20_0 {
    unsigned char m0;
};
struct C_a9fe20_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16c8108;
extern C_a9fe20_0 data_1cb8a90;
extern C_a9fe20_1 data_1cb8a98;
void* f_a9fe20() {
    if (!((unsigned long)__atomic_load_n(&data_1cb8a90.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb8a90) != 0) {
        data_1cb8a98.m0 = &data_16c8108;
        data_1cb8a98.m8 = 28;
        __cxa_guard_release(&data_1cb8a90);
    }
    return &data_1cb8a98;
}
}

namespace at_a9fe80 {
struct C_a9fe80_0;
struct C_a9fe80_1;
struct C_a9fe80_0 {
    unsigned char m0;
};
struct C_a9fe80_1 {
    void* m0;
    unsigned long m8;
};
extern char data_16e8490;
extern C_a9fe80_0 data_1cb8a78;
extern C_a9fe80_1 data_1cb8a80;
void* f_a9fe80() {
    if (!((unsigned long)__atomic_load_n(&data_1cb8a78.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb8a78) != 0) {
        data_1cb8a80.m0 = &data_16e8490;
        data_1cb8a80.m8 = 29;
        __cxa_guard_release(&data_1cb8a78);
    }
    return &data_1cb8a80;
}
}

}
// family 0x0a90050 _ZN3per9at_a900508C_a900508f_a90050Ev
// family 0x0a902d0 _ZN3per9at_a902d08C_a902d08f_a902d0Ev
// family 0x0a90300 _ZN3per9at_a903008C_a903008f_a90300Ev
// family 0x0a90370 _ZN3per9at_a903708C_a903708f_a90370Ev
// family 0x0a90870 _ZN3per9at_a908708C_a908708f_a90870Ev
// family 0x0a908a0 _ZN3per9at_a908a08C_a908a08f_a908a0EPNS0_10C_a908a0_6E
// family 0x0a909f0 _ZN3per9at_a909f08C_a909f08f_a909f0Ev
// family 0x0a925f0 _ZN3per9at_a925f08C_a925f08f_a925f0Ev
// family 0x0a95ab0 _ZN3per9at_a95ab08C_a95ab08f_a95ab0EPv
// family 0x0a96350 _ZN3per9at_a963508C_a963508f_a96350EPNS0_10C_a96350_4EPNS0_10C_a96350_5E
// family 0x0a96db0 _ZN3per9at_a96db08f_a96db0Ev
// family 0x0a97290 _ZN3per9at_a972908C_a972908f_a97290EPv
// family 0x0a97710 _ZN3per9at_a977108f_a97710Ev
// family 0x0a988a0 _ZN3per9at_a988a08C_a988a08f_a988a0Ev
// family 0x0a98e90 _ZN3per9at_a98e908C_a98e908f_a98e90Ev
// family 0x0a98ee0 _ZN3per9at_a98ee08C_a98ee08f_a98ee0Eb
// family 0x0a993e0 _ZN3per9at_a993e08f_a993e0EPNS0_10C_a993e0_0EPNS0_10C_a993e0_1E
// family 0x0a99780 _ZN3per9at_a997808C_a997808f_a99780Ev
// family 0x0a99890 _ZN3per9at_a998908C_a998908f_a99890Ev
// family 0x0a9a430 _ZN3per9at_a9a4308C_a9a4308f_a9a430EPv
// family 0x0a9b670 _ZN3per9at_a9b6708C_a9b6708f_a9b670Ev
// family 0x0a9d9f0 _ZN3per9at_a9d9f08C_a9d9f08f_a9d9f0EPv
// family 0x0a9e240 _ZN3per9at_a9e2408f_a9e240EPvS1_PNS0_10C_a9e240_1E
// family 0x0a9e2f0 _ZN3per9at_a9e2f08C_a9e2f08f_a9e2f0Ev
// family 0x0a9e380 _ZN3per9at_a9e3808C_a9e3808f_a9e380Ev
// family 0x0a9e9d0 _ZN3per9at_a9e9d08C_a9e9d08f_a9e9d0EPv
// family 0x0a9fdc0 _ZN3per9at_a9fdc08f_a9fdc0Ev
// family 0x0a9fe20 _ZN3per9at_a9fe208f_a9fe20Ev
// family 0x0a9fe80 _ZN3per9at_a9fe808f_a9fe80Ev
