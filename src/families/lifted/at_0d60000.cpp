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
#include "actor/length.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_d617b0 {
struct C_d617b0;
struct C_d617b0_3;
struct C_d617b0_1;
struct C_d617b0_2;
struct C_d617b0 {
    void f_d617b0() noexcept;
    char _0[0x80];
    C_d617b0_2* m80;
    char _88[0x230];
    C_d617b0_1* m2b8;
};
struct C_d617b0_3 {
};
struct C_d617b0_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_d617b0_3 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_d617b0_2 {
    void sub_0fb6e00(void*) noexcept;
};
void C_d617b0::f_d617b0() noexcept {
    C_d617b0_1* x19_1 = m2b8;
    if (x19_1->me0 != 0) {
        x19_1->sub_0fb63e0();
    }
    C_d617b0_2* x0_1 = m80;
    if (x0_1) {
        x0_1->sub_0fb6e00(&x19_1->mb0);
        return;
    }
}
}

namespace at_d61800 {
struct C_d61800_9;
struct C_d61800;
struct C_d61800_1;
struct C_d61800_2;
struct C_d61800_10;
struct C_d61800_3;
struct C_d61800_4;
struct C_d61800_5;
struct C_d61800_6;
struct C_d61800_7;
struct C_d61800_8;
struct C_d61800_9 {
};
struct C_d61800 {
    void sub_0d625a0(void*);
    void f_d61800();
    char _0[0x80];
    C_d61800_3* m80;
    char _88[0x230];
    C_d61800_1* m2b8;
    char _2c0[0x8];
    C_d61800_2* m2c8;
    char _2d0[0x190];
    float m460;
    char _464[0x24];
    C_d61800_4* m488;
    char _490[0x8];
    unsigned m498;
    unsigned m49c;
    unsigned m4a0;
    char _4a4[0x24];
    unsigned long m4c8;
    char _4d0[0x10];
    C_d61800_9 m4e0;
};
struct C_d61800_1 {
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
    virtual void v20(unsigned, unsigned, float);
};
struct C_d61800_2 {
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
    virtual float v21(unsigned);
};
struct C_d61800_10 {
};
struct C_d61800_3 {
    float sub_0fb63e0();
    char _0[0xb0];
    C_d61800_10 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_d61800_4 {
    char _0[0xc];
    unsigned mc;
    char _10[0x4];
    unsigned m14;
};
struct C_d61800_5 {
    char _0[0x4];
    float m4;
    char _8[0x8];
};
struct C_d61800_6 {
    void sub_00a5a20(void*, void*, void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_d61800_7 {
    void sub_009d3b0();
};
struct C_d61800_8 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16e1a3a;
extern char data_1b50000;
extern C_d61800_7 data_1ca1d70;
extern C_d61800_8 data_1cab240;
extern char data_1cc6e10;
void C_d61800::f_d61800() {
    float s0_1;
    C_d61800_1* x0_1;
    C_d61800_2* x0_2;
    void* x1_4;
    C_d61800_3* x20_1;
    C_d61800_4* x8_5;
    C_d61800_5 fr10;
    C_d61800_6 fr0;
    sub_0d625a0(&fr10);
    s0_1 = fr10.m4;
    x0_1 = m2b8;
    m460 = s0_1;
    x0_1->v20(0, 1, s0_1);
    x0_2 = m2c8;
    if (x0_2) {
        x0_2->v21(1);
    }
    x8_5 = m488;
    m4a0 = 0;
    m498 = x8_5->mc;
    m49c = x8_5->m14;
    m4c8 = 0x3e80000041480000ul;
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
    fr0.m0 = &data_16e1a3a;
    fr0.m8 = 19;
    x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            [&]() INLINE noexcept { x20_1->sub_0fb63e0(); }();
        }
        x1_4 = &x20_1->mb0;
    } else {
        x1_4 = &data_1cc6e10;
    }
    fr0.sub_00a5a20(x1_4, nullptr, &m4e0, 1.0f, 1.0f);
}
}

namespace at_d62080 {
struct C_d62080 {
    void f_d62080();
    char _0[0x4d0];
    float m4d0;
};
void C_d62080::f_d62080() {
    m4d0 = 0.05f;
}
}

namespace at_d62090 {
struct C_d62090_5;
struct C_d62090_6;
struct C_d62090;
struct C_d62090_2;
struct C_d62090_1;
struct C_d62090_3;
struct C_d62090_4;
struct C_d62090_5 {
    void sub_0d62190(unsigned) noexcept;
};
struct C_d62090_6 {
    void sub_0d69180() noexcept;
    void sub_0d69920() noexcept;
};
struct C_d62090 {
    void sub_0d621d0() noexcept;
    unsigned sub_0d62380() noexcept;
    void sub_0d62420() noexcept;
    void f_d62090() noexcept;
    char _0[0x80];
    C_d62090_1* m80;
    char _88[0x268];
    C_d62090_5 m2f0;
    char _2f1[0x15f];
    V4 m450;
    char _460[0x48];
    C_d62090_6 m4a8;
    char _4a9[0x27];
    float m4d0;
};
struct C_d62090_2 {
    V4 m0;
};
struct C_d62090_1 {
    void sub_0fb63e0();
    void sub_0fb6e00(void*) noexcept;
    char _0[0xb0];
    C_d62090_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_d62090_3 {
    V4 m0;
};
struct C_d62090_4 {
    float m0;
};
extern C_d62090_2 data_1cc6e10;
extern C_d62090_4 data_1cc6e88;
void C_d62090::f_d62090() noexcept {
    C_d62090_1* x0_2;
    C_d62090_2* x8_5;
    C_d62090_3 fr0;
    float s0_2 = m4d0 - data_1cc6e88.m0;
    float s0_3 = (s0_2 < 0.0f ? 0.0f : s0_2);
    m4d0 = s0_3;
    if (s0_3 <= 1.1920928955078125e-07f && s0_3 >= -1.1920928955078125e-07f) {
        m2f0.sub_0d62190(2);
    }
    C_d62090_1* x20_1 = m80;
    if (x20_1) {
        if (x20_1->me0 != 0) {
            x20_1->sub_0fb63e0();
        }
        x0_2 = m80;
        x8_5 = &x20_1->mb0;
    } else {
        x0_2 = nullptr;
        x8_5 = &data_1cc6e10;
    }
    fr0.m0 = vAdd(x8_5->m0, m450);
    if (x0_2) {
        x0_2->sub_0fb6e00(&fr0);
    }
    m4a8.sub_0d69180();
    sub_0d621d0();
    if (sub_0d62380() >> 0 & 1) {
        m4a8.sub_0d69920();
        sub_0d62420();
    }
}
}

namespace at_d62380 {
struct C_d62380;
struct C_d62380_1;
struct C_d62380_2;
struct C_d62380_3;
struct C_d62380 {
    void sub_0d625a0(void*) noexcept;
    unsigned f_d62380() noexcept;
    char _0[0x80];
    C_d62380_3* m80;
    char _88[0x450];
    unsigned char m4d8;
};
struct C_d62380_1 {
    V4 m0;
};
struct C_d62380_2 {
    V4 m0;
};
struct C_d62380_3 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_d62380_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
extern C_d62380_1 data_1cc6e10;
unsigned C_d62380::f_d62380() noexcept {
    unsigned x0_1;
    C_d62380_1* x8_3;
    C_d62380_2 fr0;
    if (m4d8 != 0) {
        sub_0d625a0(&fr0);
        C_d62380_3* x19_2 = m80;
        if (x19_2) {
            if (x19_2->me0 != 0) {
                x19_2->sub_0fb63e0();
            }
            x8_3 = &x19_2->mb0;
        } else {
            x8_3 = &data_1cc6e10;
        }
        V4 q0_2 = vSub(fr0.m0, x8_3->m0);
        x0_1 = vGet(vDot(q0_2, q0_2), 0) < 0.4899999797344208f;
    } else {
        x0_1 = 0;
    }
    return x0_1;
}
}

namespace at_d62420 {
struct C_d62420_8;
struct C_d62420;
struct C_d62420_1;
struct C_d62420_2;
struct C_d62420_3;
struct C_d62420_4;
struct C_d62420_5;
struct C_d62420_6;
struct C_d62420_7;
struct C_d62420_9;
struct C_d62420_8 {
    void sub_0d69380(void*);
};
struct C_d62420 {
    void f_d62420();
    char _0[0x40];
    unsigned m40;
    char _44[0x264];
    C_d62420_1* m2a8;
    char _2b0[0x8];
    C_d62420_2* m2b8;
    char _2c0[0x8];
    C_d62420_4* m2c8;
    char _2d0[0x198];
    void* m468;
    Owner* m470;
    char _478[0x30];
    C_d62420_8 m4a8;
    char _4a9[0x7];
    C_d62420_5* m4b0;
    C_d62420_5* m4b8;
    char _4c0[0x20];
    C_d62420_6* m4e0;
    unsigned m4e8;
};
struct C_d62420_1 {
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
struct TC_d62420_2 {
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
};
struct C_d62420_2 {
    void sub_0fb6b70();
    C_d62420_9* m0;
    char _8[0x38];
    unsigned m40;
    char _44[0xfc];
    C_d62420_3* m140;
};
struct C_d62420_3 {
    void sub_0fb8e20();
};
struct C_d62420_4 {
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
};
struct C_d62420_5 {
    char _0[0x18];
};
struct C_d62420_6 {
    char _0[0x8];
    C_d62420_7* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_d62420_7 {
    void sub_10e98c0(unsigned);
};
struct C_d62420_9 {
    char _0[0xa0];
    void* ma0;
};
void C_d62420::f_d62420() {
    if ((m40 & 1073741847) != 23 || (m2b8->m40 & 1073741847) != 23) {
        return;
    }
    C_d62420_1* x0_1 = m2a8;
    bool x8_6 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_6 != isActive((const void*)x0_1)) {
        [&]() INLINE noexcept { x0_1->v10(); }();
    }
    C_d62420_2* x0_2 = m2b8;
    bool x8_8 = isActive((const void*)x0_2);
    x0_2->m40 = x0_2->m40 & 0xfffffffe;
    if (x8_8 != isActive((const void*)x0_2)) {
        [&]() INLINE noexcept { ((TC_d62420_2*)x0_2)->v10(); }();
    }
    C_d62420_2* x0_3 = m2b8;
    void* x8_11 = x0_3->m0->ma0;
    ((void (*)(unsigned long, unsigned, unsigned))x8_11)((unsigned long)x0_3, 0, 0);
    C_d62420_2* x20_3 = m2b8;
    C_d62420_3* x21_1 = x20_3->m140;
    if (x21_1) {
        x20_3->m140 = nullptr;
        x21_1->sub_0fb8e20();
        ::operator delete(x21_1);
        x20_3->sub_0fb6b70();
    }
    Owner* x0_4 = m470;
    m468 = nullptr;
    m470 = nullptr;
    if (x0_4) {
        x0_4->__release_weak();
    }
    C_d62420_4* x0_5 = m2c8;
    if (x0_5) {
        x0_5->v21(0);
    }
    C_d62420_5* x20_4 = m4b0;
    C_d62420_5* x22_1 = m4b8;
    while (x20_4 != (__typeof__(x20_4))x22_1) {
        m4a8.sub_0d69380(x20_4);
        x20_4 = x20_4 + 1;
    }
    C_d62420_6* x8_14 = m4e0;
    if (x8_14) {
        unsigned x9_3 = m4e8;
        if (x9_3 == x8_14->m130) {
            C_d62420_7* x0_7 = x8_14->m8;
            if (x0_7) {
                x0_7->sub_10e98c0(x8_14->m58);
                return;
            }
            return;
        }
        return;
    }
}
}

namespace at_d64ea0 {
struct C_d64ea0_8;
struct C_d64ea0;
struct C_d64ea0_1;
struct C_d64ea0_2;
struct C_d64ea0_3;
struct C_d64ea0_4;
struct C_d64ea0_5;
struct C_d64ea0_6;
struct C_d64ea0_7;
struct C_d64ea0_8 {
    void sub_0d62190(unsigned);
};
struct C_d64ea0 {
    void f_d64ea0(C_d64ea0_7* x1);
    char _0[0x40];
    unsigned m40;
    char _44[0x3c];
    C_d64ea0_3* m80;
    char _88[0x220];
    C_d64ea0_1* m2a8;
    char _2b0[0x8];
    C_d64ea0_2* m2b8;
    char _2c0[0x30];
    C_d64ea0_8 m2f0;
    char _2f1[0x15f];
    void* m450;
    void* m458;
    char _460[0x8];
    C_d64ea0_4* m468;
    Owner* m470;
};
struct C_d64ea0_1 {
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
struct C_d64ea0_2 {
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
    void sub_0fb6b70();
    void sub_0fb83f0(void*, unsigned, void*);
    char _8[0x38];
    unsigned m40;
    char _44[0x3c];
    void* m80;
    void* m88;
};
struct C_d64ea0_3 {
    void sub_0fb6e00(void*);
};
struct C_d64ea0_4 {
    void* sub_0fd3c10();
};
struct C_d64ea0_5 {
    unsigned char m0;
    char _1[0x7];
};
struct C_d64ea0_6 {
    C_d64ea0_4* m0;
    Owner* m8;
};
struct C_d64ea0_7 {
    C_d64ea0_4* m0;
    Owner* m8;
};
void C_d64ea0::f_d64ea0(C_d64ea0_7* x1) {
    C_d64ea0_1* x0_1;
    C_d64ea0_2* x0_2;
    C_d64ea0_2* x0_3;
    C_d64ea0_2* x0_4;
    Owner* x0_6;
    C_d64ea0_3* x0_9;
    void* x1_3;
    Owner* x21_3;
    bool x8_10;
    Owner* x8_20;
    bool x8_6;
    C_d64ea0_4* x9_8;
    C_d64ea0_5 frh;
    C_d64ea0_6 fr0;
    if ((m40 & 1073741847) != 23 || (m2b8->m40 & 1073741847) != 23) {
        x0_1 = m2a8;
        x8_6 = isActive((const void*)x0_1);
        x0_1->m40 = x0_1->m40 | 1;
        if (x8_6 != isActive((const void*)x0_1)) {
            [&]() INLINE noexcept { x0_1->v10(); }();
        }
        x0_2 = m2b8;
        x8_10 = isActive((const void*)x0_2);
        x0_2->m40 = x0_2->m40 | 1;
        if (x8_10 != isActive((const void*)x0_2)) {
            [&]() INLINE noexcept { x0_2->v10(); }();
        }
        x0_3 = m2b8;
        x21_3 = x1->m8;
        fr0.m0 = x1->m0;
        fr0.m8 = x21_3;
        if (x21_3) {
            x21_3->__add_shared();
        }
        frh.m0 = 1;
        {
        auto c3_ = [&]() INLINE {
            if (x21_3) {
                x21_3->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        x0_3->sub_0fb83f0(&fr0, 1, &frh);
        c3.on = false;
        }
        if (x21_3) {
            x21_3->__release_shared();
        }
        x0_4 = m2b8;
        x0_4->m88 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        x0_4->m80 = *(void**)&nn::util::Vector3f::ConstantZero;
        x0_4->sub_0fb6b70();
        m2f0.sub_0d62190(0);
        x9_8 = x1->m0;
        x8_20 = x1->m8;
        if (x8_20) {
            x8_20->__add_weak();
        }
        x0_6 = m470;
        m468 = x9_8;
        m470 = x8_20;
        if (x0_6) {
            x0_6->__release_weak();
        }
        x1_3 = x1->m0->sub_0fd3c10();
        x0_9 = m80;
        if (x0_9) {
            x0_9->sub_0fb6e00(x1_3);
        }
        m458 = *(void**)((char*)&nn::util::Vector3f::ConstantZero + 8);
        m450 = *(void**)&nn::util::Vector3f::ConstantZero;
    }
}
}

namespace at_d66360 {
struct C_d66360 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_d66360();
    void* m0;
};
extern char data_1c19938;
void C_d66360::f_d66360() {
    m0 = &data_1c19938;
    sub_0d8c980();
    sub_0c99e00();
}
}

namespace at_d66390 {
struct C_d66390 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_d66390();
    void* m0;
};
extern char data_1c19938;
void C_d66390::f_d66390() {
    m0 = &data_1c19938;
    sub_0d8c980();
    sub_0c99e00();
    ::operator delete(this);
}
}

namespace at_d663d0 {
struct C_d663d0;
struct C_d663d0_1;
struct C_d663d0_2;
struct C_d663d0_3;
struct C_d663d0 {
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
    void sub_0fb83f0(void*, unsigned, void*);
    void f_d663d0(Owner* x1, C_d663d0_3* x2);
    char _8[0x38];
    unsigned m40;
};
struct C_d663d0_1 {
    unsigned char m0;
    char _1[0x7];
};
struct C_d663d0_2 {
    void* m0;
    Owner* m8;
};
struct C_d663d0_3 {
    void* m0;
    Owner* m8;
};
void C_d663d0::f_d663d0(Owner* x1, C_d663d0_3* x2) {
    Owner* x20_2;
    unsigned x9_3;
    unsigned x9_4;
    C_d663d0_1 frh;
    C_d663d0_2 fr0;
    if (x1) {
        x1->__add_shared();
    }
    x9_3 = m40;
    if ((x9_3 & 1073741847) != 23) {
        x9_4 = x9_3 | 1;
        m40 = x9_4;
        if ((x9_4 & 1073741847) == 23) {
            [&]() INLINE noexcept { v10(); }();
        }
        x20_2 = x2->m8;
        fr0.m0 = x2->m0;
        fr0.m8 = x20_2;
        if (x20_2) {
            x20_2->__add_shared();
        }
        frh.m0 = 7;
        {
        auto c3_ = [&]() INLINE {
            if (x20_2) {
                x20_2->__release_shared();
            }
            if (x1) {
                x1->__release_shared();
            }
        };
        Guard<decltype(c3_)> c3{c3_, true};
        sub_0fb83f0(&fr0, 0, &frh);
        c3.on = false;
        }
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    if (x1) {
        x1->__release_shared();
    }
}
}

namespace at_d677d0 {
struct C_d677d0_1;
struct C_d677d0;
struct C_d677d0_1 {
    void sub_0d63740() noexcept;
    void sub_0d67820(unsigned long);
    void* m0;
};
struct C_d677d0 {
    void f_d677d0(void* x1, unsigned long x2);
    void* m0;
    C_d677d0_1 m8;
    void* m10;
    void* m18;
};
void C_d677d0::f_d677d0(void* x1, unsigned long x2) {
    auto cw_ = [&]() INLINE {
        m8.sub_0d63740();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    m0 = x1;
    m10 = nullptr;
    m18 = nullptr;
    m8.m0 = nullptr;
    cw.on = true;
    m8.sub_0d67820(x2 & 255);
    cw.on = false;
}
}

namespace at_d67af0 {
struct C_d67af0;
struct C_d67af0_1;
struct C_d67af0_2;
struct C_d67af0 {
    void f_d67af0(C_d67af0_2* x1);
    C_d67af0_1* m0;
    C_d67af0_1* m8;
    void* m10;
};
struct C_d67af0_1 {
    void* m0;
    void* m8;
    unsigned char m10;
};
struct C_d67af0_2 {
    C_d67af0_1* m0;
    C_d67af0_1* m8;
    C_d67af0_1* m10;
    void* m18;
};
void C_d67af0::f_d67af0(C_d67af0_2* x1) {
    C_d67af0_1* x9_1;
    C_d67af0_1* x8_1 = m0;
    C_d67af0_1* x10_1 = m8;
    if (x10_1 == x8_1) {
        auto v_5_ = x1->m8;
        x9_1 = v_5_;
    } else {
        x9_1 = x1->m8;
        do {
            x10_1 = (C_d67af0_1*)((char*)x10_1 - 24);
            *(void**)((char*)x9_1 - 24) = x10_1->m0;
            *(void**)((char*)x9_1 - 16) = x10_1->m8;
            unsigned x11_3 = x10_1->m10;
            x10_1->m0 = nullptr;
            x10_1->m8 = nullptr;
            *(unsigned char*)((char*)x9_1 - 8) = x11_3;
            x9_1 = (C_d67af0_1*)((char*)x1->m8 - 24);
            x1->m8 = x9_1;
        } while (x8_1 != x10_1);
        x8_1 = m0;
    }
    m0 = x9_1;
    x1->m8 = x8_1;
    C_d67af0_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_d68780 {
struct C_d68780;
struct C_d68780_1;
struct C_d68780_2;
struct C_d68780 {
    void sub_0d68ac0(void*, void*);
    void f_d68780(void* x1);
};
struct C_d68780_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_d68780_2 {
    void* m0;
    char _8[0x18];
    C_d68780_1* m20;
    char _28[0x8];
};
extern char data_1c19978;
void C_d68780::f_d68780(void* x1) {
    C_d68780_1* x0_1p;
    C_d68780_2 fr0;
    fr0.m0 = &data_1c19978;
    fr0.m20 = (C_d68780_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_d68780_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0d68ac0(x1, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
}
}

namespace at_d688d0 {
struct C_d688d0;
struct C_d688d0_1;
struct C_d688d0_2;
struct C_d688d0_3;
struct C_d688d0_4;
struct C_d688d0 {
    unsigned f_d688d0(C_d688d0_4* x1);
    char _0[0x2a0];
    C_d688d0_1* m2a0;
};
struct C_d688d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
};
struct C_d688d0_2 {
    void* m0;
};
struct C_d688d0_3 {
    void* m0;
    Owner* m8;
};
struct C_d688d0_4 {
    void* m0;
    Owner* m8;
};
C_d688d0_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
[[noreturn]] void* lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned C_d688d0::f_d688d0(C_d688d0_4* x1) {
    C_d688d0_1* x0_1;
    unsigned x0_2;
    C_d688d0_2* x0_7;
    unsigned x19_1;
    Owner* x20_1;
    Owner* x9_2;
    C_d688d0_3 fr0;
    auto cw_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m2a0;
    if (!x0_1) {
        goto Ld6896c;
    }
n1:;
    fr0.m0 = x1->m0;
    x9_2 = x1->m8;
    fr0.m8 = x9_2;
    if (!x9_2) {
        goto Ld6891c;
    }
n2:;
    x9_2->__add_shared();
    x0_1 = m2a0;
    if (!x0_1) {
        goto Ld68984;
    }
Ld6891c:;
    cw.on = true;
    x0_2 = x0_1->v6(&fr0);
    cw.on = false;
    x20_1 = fr0.m8;
    x19_1 = x0_2;
    if (!x20_1) {
        goto Ld68970;
    }
n5:;
    x20_1->__release_shared();
    goto Ld68970;
Ld6896c:;
    x19_1 = 1;
Ld68970:;
    return x19_1 & 1;
Ld68984:;
    x0_7 = lib___cxa_allocate_exception(8);
    x0_7->m0 = &data_1b50240;
    cw.on = true;
    lib___cxa_throw((unsigned)(unsigned long)x0_7, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
    cw.on = false;
}
}

namespace at_d689f0 {
struct C_d689f0;
struct C_d689f0_1;
struct C_d689f0_2;
struct C_d689f0 {
    void sub_0123220(unsigned, void*, unsigned);
    void f_d689f0(C_d689f0_2* x1);
};
struct C_d689f0_1 {
    void* m0;
    Owner* m8;
};
struct C_d689f0_2 {
    void* m0;
    Owner* m8;
};
void C_d689f0::f_d689f0(C_d689f0_2* x1) {
    Owner* x19_1;
    C_d689f0_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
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
    sub_0123220(3, &fr0, 1);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_d68ec0 {
struct C_d68ec0_2;
struct C_d68ec0_0;
struct C_d68ec0_3;
struct C_d68ec0_1;
struct C_d68ec0_2 {
    void sub_0d68c90(void*);
};
struct C_d68ec0_0 {
    void* m0;
    char _8[0x8];
    C_d68ec0_2 m10;
};
struct C_d68ec0_3 {
};
struct C_d68ec0_1 {
    char _0[0x10];
    C_d68ec0_3 m10;
};
extern char data_1c199c0;
void* f_d68ec0(C_d68ec0_1* x0) {
    C_d68ec0_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_d68ec0_0*)::operator new(64);
    x0_2->m0 = &data_1c199c0;
    cw.on = true;
    x0_2->m10.sub_0d68c90(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_d68f20 {
struct C_d68f20_2;
struct C_d68f20_0;
struct C_d68f20_3;
struct C_d68f20_1;
struct C_d68f20_2 {
};
struct C_d68f20_0 {
    char _0[0x10];
    C_d68f20_2 m10;
};
struct C_d68f20_3 {
    void sub_0d68c90(void*);
};
struct C_d68f20_1 {
    void* m0;
    char _8[0x8];
    C_d68f20_3 m10;
};
extern char data_1c199c0;
void f_d68f20(C_d68f20_0* x0, C_d68f20_1* x1) {
    x1->m0 = &data_1c199c0;
    x1->m10.sub_0d68c90(&x0->m10);
}
}

namespace at_d69e40 {
struct C_d69e40;
struct C_d69e40_1;
struct C_d69e40_2;
struct C_d69e40 {
    void sub_0123220(unsigned, void*, unsigned);
    void f_d69e40(C_d69e40_2* x1);
};
struct C_d69e40_1 {
    void* m0;
    Owner* m8;
};
struct C_d69e40_2 {
    void* m0;
    Owner* m8;
};
void C_d69e40::f_d69e40(C_d69e40_2* x1) {
    Owner* x19_1;
    C_d69e40_1 fr0;
    x19_1 = x1->m8;
    fr0.m0 = x1->m0;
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
    sub_0123220(4, &fr0, 1);
    c5.on = false;
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_d6a130 {
struct C_d6a130;
struct C_d6a130_1;
struct C_d6a130_2;
struct C_d6a130_3;
struct C_d6a130 {
    unsigned f_d6a130(C_d6a130_3* x1);
    C_d6a130_1* m0;
    Owner* m8;
};
struct C_d6a130_1 {
    char _0[0x43];
    unsigned char m43;
    char _44[0x6c];
    unsigned mb0;
};
struct C_d6a130_2 {
    char _0[0xb0];
    unsigned mb0;
};
struct C_d6a130_3 {
    C_d6a130_2* m0;
    Owner* m8;
};
unsigned C_d6a130::f_d6a130(C_d6a130_3* x1) {
    unsigned x0_5;
    bool x23_1;
    C_d6a130_1* x8_1 = m0;
    Owner* x21_1 = m8;
    if (x21_1) {
        x21_1->__add_shared();
    }
    if (!x8_1 || (unsigned long)x8_1->m43 >> 6 & 1) {
        x23_1 = 0;
    } else {
        C_d6a130_2* x8_3 = x1->m0;
        Owner* x22_1 = x1->m8;
        if (x22_1) {
            x22_1->__add_shared();
        }
        x23_1 = isAlive((const void*)x8_3);
        if (x22_1) {
            x22_1->__release_shared();
        }
    }
    if (x21_1) {
        x21_1->__release_shared();
    }
    if (!x23_1) {
        x0_5 = 0;
    } else {
        x0_5 = m0->mb0 == x1->m0->mb0;
    }
    return x0_5;
}
}

namespace at_d6a2e0 {
struct C_d6a2e0_0;
struct C_d6a2e0_1;
struct C_d6a2e0_0 {
    char _0[0x8];
    Owner* m8;
};
struct C_d6a2e0_1 {
    C_d6a2e0_0* m0;
};
extern C_d6a2e0_1 data_1cbaf70;
void f_d6a2e0() {
    C_d6a2e0_0* x19_1 = data_1cbaf70.m0;
    data_1cbaf70.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    Owner* x20_1 = x19_1->m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    ::operator delete(x19_1);
}
}

namespace at_d6c4e0 {
struct C_d6c4e0;
struct C_d6c4e0_1;
struct C_d6c4e0_2;
struct C_d6c4e0_3;
struct C_d6c4e0_4;
struct C_d6c4e0 {
    void f_d6c4e0(C_d6c4e0_4* x1);
    C_d6c4e0_1* m0;
};
struct C_d6c4e0_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_d6c4e0_2 {
    bool sub_109f7b0(void*);
    void* m0;
};
struct C_d6c4e0_3 {
    void* m0;
    unsigned long m8;
};
struct C_d6c4e0_4 {
    void* m0;
};
extern char data_16b8848;
void C_d6c4e0::f_d6c4e0(C_d6c4e0_4* x1) {
    bool x0_2;
    C_d6c4e0_1* x8_3;
    unsigned x9_3;
    C_d6c4e0_2 frh;
    C_d6c4e0_3 fr0;
    frh.m0 = x1->m0;
    fr0.m0 = &data_16b8848;
    fr0.m8 = 7;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    x8_3 = m0;
    x9_3 = x8_3->m1b8c;
    x8_3->m1b8c = (x0_2 == 0 ? x9_3 & 0xffdfffff : x9_3 | 2097152);
}
}

namespace at_d6cb90 {
struct C_d6cb90;
struct C_d6cb90_1;
struct C_d6cb90_2;
struct C_d6cb90_3;
struct C_d6cb90_4;
struct C_d6cb90_5;
struct C_d6cb90_6;
struct C_d6cb90 {
    void f_d6cb90(C_d6cb90_4* x1);
    C_d6cb90_5* m0;
};
struct C_d6cb90_1 {
    C_d6cb90_6* m0;
};
struct C_d6cb90_2 {
    bool sub_109f7b0(void*);
    void* m0;
};
struct C_d6cb90_3 {
    void* m0;
    unsigned long m8;
};
struct C_d6cb90_4 {
    void* m0;
};
struct C_d6cb90_5 {
    char _0[0x2a8];
    C_d6cb90_1* m2a8;
};
struct C_d6cb90_6 {
    char _0[0x118];
    void* m118;
};
extern char data_16e1a62;
void C_d6cb90::f_d6cb90(C_d6cb90_4* x1) {
    bool x0_2;
    C_d6cb90_1* x0_3;
    void* x9_5;
    C_d6cb90_2 frh;
    C_d6cb90_3 fr0;
    frh.m0 = x1->m0;
    fr0.m0 = &data_16e1a62;
    fr0.m8 = 6;
    {
    auto c3_ = [&]() INLINE {
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_2 = frh.sub_109f7b0(&fr0);
    c3.on = false;
    }
    x0_3 = m0->m2a8;
    x9_5 = x0_3->m0->m118;
    if (x0_2) {
        ((void (*)(unsigned long, unsigned))x9_5)((unsigned long)x0_3, 1);
    } else {
        ((void (*)(unsigned long, unsigned))x9_5)((unsigned long)x0_3, 0);
    }
}
}

namespace at_d6ccb0 {
struct C_d6ccb0_0;
struct C_d6ccb0_1;
struct C_d6ccb0_2;
struct C_d6ccb0_0 {
    void sub_0011b70(void*) noexcept;
    C_d6ccb0_2* m0;
    Owner* m8;
};
struct C_d6ccb0_1 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_d6ccb0_2 {
    char _0[0x640];
    unsigned char m640;
    char _641[0x3];
    unsigned m644;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_d6ccb0() {
    C_d6ccb0_0 fr0;
    fr0.sub_0011b70(((C_d6ccb0_1*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    C_d6ccb0_2* x8_2 = fr0.m0;
    if (x8_2) {
        x8_2->m640 = 0;
        x8_2->m644 = 0;
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_d6d010 {
struct C_d6d010;
struct C_d6d010_1;
struct C_d6d010_2;
struct C_d6d010_3;
struct C_d6d010_4;
struct C_d6d010 {
    unsigned long f_d6d010(C_d6d010_4* x1);
    C_d6d010_1* m0;
};
struct C_d6d010_1 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_d6d010_2 {
    bool sub_109f7b0(void*);
    void* m0;
};
struct C_d6d010_3 {
    void* m0;
    unsigned long m8;
};
struct C_d6d010_4 {
    void* m0;
};
unsigned long sub_00af560(unsigned);
unsigned long sub_00afa60();
unsigned sub_08d1a30(unsigned, unsigned, unsigned);
extern char data_16d28da;
extern char data_16d765d;
extern char data_16e36be;
unsigned long C_d6d010::f_d6d010(C_d6d010_4* x1) {
    bool x0_2;
    bool x0_4;
    bool x0_6;
    unsigned long x0_7;
    unsigned x21_2;
    C_d6d010_1* x8_10;
    C_d6d010_1* x8_7;
    C_d6d010_1* x8_8;
    C_d6d010_1* x8_9;
    unsigned x9_12;
    unsigned x9_7;
    C_d6d010_2 fr18;
    C_d6d010_3 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16e36be;
    fr8.m8 = 6;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = fr18.sub_109f7b0(&fr8);
    cw.on = false;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16d28da;
    fr8.m8 = 5;
    {
    auto c11_ = [&]() INLINE {
    };
    Guard<decltype(c11_)> c11{c11_, true};
    x0_4 = fr18.sub_109f7b0(&fr8);
    c11.on = false;
    }
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16d765d;
    fr8.m8 = 12;
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    x0_6 = fr18.sub_109f7b0(&fr8);
    c12.on = false;
    }
    x8_7 = m0;
    x9_7 = x8_7->m1b8c;
    x8_7->m1b8c = (x0_2 == 0 ? x9_7 & 0xffff7fff : x9_7 | 32768);
    if (x0_4) {
        x0_7 = sub_00afa60();
        x8_8 = m0;
        x8_8->m1b8c = x8_8->m1b8c | 65536;
    } else {
        x8_10 = m0;
        x8_10->m1b8c = x8_10->m1b8c & 0xfffeffff;
        x21_2 = m0->m1b8c;
        if (!(sub_08d1a30(112, 1, 0xffffffff) >> 0 & 1)) {
            [&]() INLINE noexcept { x0_7 = ((unsigned long (*)(unsigned, unsigned, unsigned))sub_08d1a30)(111, 1, 0xffffffff); }();
        } else {
            x0_7 = 1;
        }
        if (!(x21_2 >> 16 & 1) && x0_7 >> 0 & 1) {
            x0_7 = sub_00af560(0);
        }
    }
    x8_9 = m0;
    x9_12 = x8_9->m1b8c;
    x8_9->m1b8c = (x0_6 == 0 ? x9_12 & 0xfffdffff : x9_12 | 131072);
    return x0_7;
}
}

namespace at_d6d3c0 {
struct C_d6d3c0;
struct C_d6d3c0_1;
struct C_d6d3c0_2;
struct C_d6d3c0 {
    C_d6d3c0_1 f_d6d3c0();
    char _0[0x8];
    C_d6d3c0_2* m8;
};
struct C_d6d3c0_1 {
    C_d6d3c0_1() {}
    C_d6d3c0_1(const C_d6d3c0_1&);
    void* m0;
    void* m8;
};
struct C_d6d3c0_2 {
    char _0[0x1b8c];
    unsigned m1b8c;
};
C_d6d3c0_1 C_d6d3c0::f_d6d3c0() {
    C_d6d3c0_1 result;
    C_d6d3c0_2* x9_1 = m8;
    x9_1->m1b8c = x9_1->m1b8c | 16384;
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_d6d630 {
struct C_d6d630_0;
struct C_d6d630_1;
struct C_d6d630_2;
struct C_d6d630_3;
struct C_d6d630_0 {
    void sub_0d6d690();
    unsigned sub_0d8e020(unsigned);
    char _0[0x1568];
    C_d6d630_3* m1568;
};
struct C_d6d630_1 {
    void* m0;
    void* m8;
};
struct C_d6d630_2 {
    C_d6d630_0* m0;
};
struct C_d6d630_3 {
    void sub_0ded130(unsigned, unsigned, float);
};
void f_d6d630(C_d6d630_1* __restrict x0, C_d6d630_2* x1) {
    x1->m0->sub_0d6d690();
    C_d6d630_0* x0_2 = x1->m0;
    x0_2->m1568->sub_0ded130(x0_2->sub_0d8e020(0), 0, 0.06666667014360428f);
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_d6db70 {
struct C_d6db70;
struct C_d6db70_1;
struct C_d6db70_2;
struct C_d6db70_3;
struct C_d6db70_4;
struct C_d6db70 {
    void f_d6db70(C_d6db70_4* x1);
    void* m0;
    void* m8;
};
struct C_d6db70_1 {
    void* m0;
};
struct C_d6db70_2 {
    void sub_0df8670();
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_d6db70_3 {
    void* m0;
    unsigned long m8;
};
struct C_d6db70_4 {
    void* m0;
};
extern char data_16c0ef7;
void C_d6db70::f_d6db70(C_d6db70_4* x1) {
    C_d6db70_1 frh;
    C_d6db70_2 fr10;
    C_d6db70_3 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    frh.m0 = x1->m0;
    fr0.m0 = &data_16c0ef7;
    fr0.m8 = 3;
    cw.on = true;
    fr10.sub_109fc50(&frh, &fr0);
    cw.on = false;
    fr10.sub_0df8670();
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_d6de20 {
struct C_d6de20_0;
struct C_d6de20_1;
struct C_d6de20_2;
struct C_d6de20_3;
struct C_d6de20_4;
struct C_d6de20_0 {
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
    virtual void v18(void*);
    char _8[0x20];
    unsigned char m28;
};
struct C_d6de20_1 {
    void* m0;
};
struct C_d6de20_2 {
    char _0[0x4ed];
    unsigned char m4ed;
};
struct C_d6de20_3 {
    void* m0;
    void* m8;
};
struct C_d6de20_4 {
    C_d6de20_2* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_d6de20_1* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
void f_d6de20(C_d6de20_3* __restrict x0, C_d6de20_4* x1) {
    C_d6de20_0* x0_1;
    C_d6de20_1* x0_3;
    C_d6de20_2* x8_1;
    unsigned long x9_1;
    x8_1 = x1->m0;
    x9_1 = x8_1->m4ed;
    if (x9_1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        auto cw_ = [&]() INLINE {
            lib___cxa_free_exception(x0_3);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, (void*)(&lib__ZNSt12out_of_rangeD1Ev));
    } else {
        x0_1 = *(C_d6de20_0**)((char*)((char*)x8_1 + (x9_1 << 3)) + 4928);
        if (x0_1->m28 == 16) {
            x0_1->v18(x1);
        }
        x0->m0 = nullptr;
        x0->m8 = nullptr;
    }
}
}

namespace at_d6e120 {
struct C_d6e120;
struct C_d6e120_1;
struct C_d6e120_2;
struct C_d6e120_3;
struct C_d6e120_4;
struct C_d6e120_5;
struct C_d6e120_6;
struct C_d6e120_7;
struct C_d6e120 {
    void f_d6e120(C_d6e120_4* x1, C_d6e120_5* x2);
    void* m0;
    void* m8;
};
struct C_d6e120_1 {
    C_d6e120_6* m0;
    char _8[0x1bc];
    unsigned char m1c4;
};
struct C_d6e120_2 {
    bool sub_109f7b0(void*);
    void* m0;
};
struct C_d6e120_3 {
    void* m0;
    unsigned long m8;
};
struct C_d6e120_4 {
    C_d6e120_7* m0;
};
struct C_d6e120_5 {
    void* m0;
};
struct C_d6e120_6 {
    char _0[0xa8];
    void* ma8;
};
struct C_d6e120_7 {
    char _0[0x2d8];
    C_d6e120_1* m2d8;
};
extern char data_16d433a;
void C_d6e120::f_d6e120(C_d6e120_4* x1, C_d6e120_5* x2) {
    bool x0_2;
    unsigned x21_1;
    void* x8_1;
    C_d6e120_1* x8_4;
    void* x9_4;
    C_d6e120_2 frh;
    C_d6e120_3 fr0;
    x8_1 = x2->m0;
    frh.m0 = x8_1;
    fr0.m0 = &data_16d433a;
    fr0.m8 = 7;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    x0_2 = frh.sub_109f7b0(&fr0);
    cw.on = false;
    x8_4 = x1->m0->m2d8;
    x9_4 = x8_4->m0->ma8;
    x21_1 = x0_2;
    ((void (*)(unsigned long, unsigned))x9_4)((unsigned long)x8_4, x21_1);
    x1->m0->m2d8->m1c4 = x21_1;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_d6e3f0 {
struct C_d6e3f0;
struct C_d6e3f0_1;
struct C_d6e3f0_2;
struct C_d6e3f0 {
    C_d6e3f0_1 f_d6e3f0();
    char _0[0x8];
    C_d6e3f0_2* m8;
};
struct C_d6e3f0_1 {
    C_d6e3f0_1() {}
    C_d6e3f0_1(const C_d6e3f0_1&);
    void* m0;
    void* m8;
};
struct C_d6e3f0_2 {
    char _0[0x1b94];
    unsigned char m1b94;
};
C_d6e3f0_1 C_d6e3f0::f_d6e3f0() {
    C_d6e3f0_1 result;
    m8->m1b94 = 15;
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_d6e650 {
struct C_d6e650_0;
struct C_d6e650_1;
struct C_d6e650_2;
struct C_d6e650_0 {
    C_d6e650_0() {}
    C_d6e650_0(const C_d6e650_0&);
    void* m0;
    void* m8;
};
struct C_d6e650_1 {
    char _0[0x4];
    unsigned short m4;
};
struct C_d6e650_2 {
    C_d6e650_1* m0;
};
extern C_d6e650_2 data_1cc1360;
C_d6e650_0 f_d6e650() {
    C_d6e650_0 result;
    C_d6e650_1* x9_2 = data_1cc1360.m0;
    unsigned x10_1 = x9_2->m4;
    if (x10_1 != 65535) {
        x9_2->m4 = x10_1 + 1;
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_d6fc70 {
struct C_d6fc70;
struct C_d6fc70_1;
struct C_d6fc70_2;
struct C_d6fc70_3;
struct C_d6fc70_4;
struct C_d6fc70_5;
struct C_d6fc70 {
    void sub_0d6fd10(void*, unsigned, void*);
    void f_d6fc70(C_d6fc70_4* x1, C_d6fc70_5* x2);
    void* m0;
    void* m8;
};
struct C_d6fc70_1 {
    void* m0;
};
struct C_d6fc70_2 {
    unsigned sub_0148820();
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_d6fc70_3 {
    void sub_0148690(unsigned);
    void* m0;
    unsigned long m8;
};
struct C_d6fc70_4 {
    void* m0;
};
struct C_d6fc70_5 {
    void* m0;
};
extern char data_16d9217;
void C_d6fc70::f_d6fc70(C_d6fc70_4* x1, C_d6fc70_5* x2) {
    unsigned x0_3;
    void* x20_2;
    C_d6fc70_1 frh;
    C_d6fc70_2 fr10;
    C_d6fc70_3 fr0;
    frh.m0 = x2->m0;
    fr0.m0 = &data_16d9217;
    fr0.m8 = 8;
    {
    auto c6_ = [&]() INLINE {
    };
    Guard<decltype(c6_)> c6{c6_, true};
    fr10.sub_109fc50(&frh, &fr0);
    c6.on = false;
    }
    x0_3 = fr10.sub_0148820();
    if ((~x0_3 & 255) != 0) {
        x20_2 = x1->m0;
        fr0.sub_0148690(x0_3);
        sub_0d6fd10(x20_2, x0_3, &fr0);
    } else {
        m0 = nullptr;
        m8 = nullptr;
    }
}
}

}
// family 0x0d617b0 _ZN3per9at_d617b08C_d617b08f_d617b0Ev
// family 0x0d61800 _ZN3per9at_d618008C_d618008f_d61800Ev
// family 0x0d62080 _ZN3per9at_d620808C_d620808f_d62080Ev
// family 0x0d62090 _ZN3per9at_d620908C_d620908f_d62090Ev
// family 0x0d62380 _ZN3per9at_d623808C_d623808f_d62380Ev
// family 0x0d62420 _ZN3per9at_d624208C_d624208f_d62420Ev
// family 0x0d64ea0 _ZN3per9at_d64ea08C_d64ea08f_d64ea0EPNS0_10C_d64ea0_7E
// family 0x0d66360 _ZN3per9at_d663608C_d663608f_d66360Ev
// family 0x0d66390 _ZN3per9at_d663908C_d663908f_d66390Ev
// family 0x0d663d0 _ZN3per9at_d663d08C_d663d08f_d663d0EPNSt3__119__shared_weak_countEPNS0_10C_d663d0_3E
// family 0x0d677d0 _ZN3per9at_d677d08C_d677d08f_d677d0EPvm
// family 0x0d67af0 _ZN3per9at_d67af08C_d67af08f_d67af0EPNS0_10C_d67af0_2E
// family 0x0d68780 _ZN3per9at_d687808C_d687808f_d68780EPv
// family 0x0d688d0 _ZN3per9at_d688d08C_d688d08f_d688d0EPNS0_10C_d688d0_4E
// family 0x0d689f0 _ZN3per9at_d689f08C_d689f08f_d689f0EPNS0_10C_d689f0_2E
// family 0x0d68ec0 _ZN3per9at_d68ec08f_d68ec0EPNS0_10C_d68ec0_1E
// family 0x0d68f20 _ZN3per9at_d68f208f_d68f20EPNS0_10C_d68f20_0EPNS0_10C_d68f20_1E
// family 0x0d69e40 _ZN3per9at_d69e408C_d69e408f_d69e40EPNS0_10C_d69e40_2E
// family 0x0d6a130 _ZN3per9at_d6a1308C_d6a1308f_d6a130EPNS0_10C_d6a130_3E
// family 0x0d6a2e0 _ZN3per9at_d6a2e08f_d6a2e0Ev
// family 0x0d6c4e0 _ZN3per9at_d6c4e08C_d6c4e08f_d6c4e0EPNS0_10C_d6c4e0_4E
// family 0x0d6cb90 _ZN3per9at_d6cb908C_d6cb908f_d6cb90EPNS0_10C_d6cb90_4E
// family 0x0d6ccb0 _ZN3per9at_d6ccb08f_d6ccb0Ev
// family 0x0d6d010 _ZN3per9at_d6d0108C_d6d0108f_d6d010EPNS0_10C_d6d010_4E
// family 0x0d6d3c0 _ZN3per9at_d6d3c08C_d6d3c08f_d6d3c0Ev
// family 0x0d6d630 _ZN3per9at_d6d6308f_d6d630EPNS0_10C_d6d630_1EPNS0_10C_d6d630_2E
// family 0x0d6db70 _ZN3per9at_d6db708C_d6db708f_d6db70EPNS0_10C_d6db70_4E
// family 0x0d6de20 _ZN3per9at_d6de208f_d6de20EPNS0_10C_d6de20_3EPNS0_10C_d6de20_4E
// family 0x0d6e120 _ZN3per9at_d6e1208C_d6e1208f_d6e120EPNS0_10C_d6e120_4EPNS0_10C_d6e120_5E
// family 0x0d6e3f0 _ZN3per9at_d6e3f08C_d6e3f08f_d6e3f0Ev
// family 0x0d6e650 _ZN3per9at_d6e6508f_d6e650Ev
// family 0x0d6fc70 _ZN3per9at_d6fc708C_d6fc708f_d6fc70EPNS0_10C_d6fc70_4EPNS0_10C_d6fc70_5E
