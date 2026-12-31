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
namespace nn { namespace detail {
IMPORT void UnexpectedDefaultImpl(char const*, char const*, int) noexcept;
}}
namespace std { inline namespace __1 {
struct IMPORT mutex { void lock(); void unlock() noexcept; };
}}

namespace per {
namespace at_ff1c00 {
void sub_0fdf0d0();
void sub_0ff25d0();
extern char data_1cc6f60;
extern char data_1cc8b68;
unsigned long f_ff1c00(void* x0, void* x1) {
    unsigned long x0_1;
    sub_0ff25d0();
    if ((void*)x1 != (void*)&data_1cc8b68) {
        sub_0fdf0d0();
        x0_1 = (void*)x1 == (void*)&data_1cc6f60;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_ff1c70 {
struct C_ff1c70 {
    void sub_0fde0c0() noexcept;
    void f_ff1c70() noexcept;
    void* m0;
    char _8[0x48];
    void* m50;
    void* m58;
};
extern char data_1c45700;
void C_ff1c70::f_ff1c70() noexcept {
    m0 = &data_1c45700;
    void* x0_1 = m50;
    m50 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m58)((unsigned long)x0_1);
    }
    sub_0fde0c0();
}
}

namespace at_ff2020 {
struct C_ff2020;
struct C_ff2020_1;
struct C_ff2020 {
    void f_ff2020(void* x1);
    char _0[0x50];
    C_ff2020_1* m50;
};
struct C_ff2020_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(void*);
};
void C_ff2020::f_ff2020(void* x1) {
    m50->v5(x1);
}
}

namespace at_ff2a00 {
struct C_ff2a00 {
    void sub_0ff3790() noexcept;
    void f_ff2a00() noexcept;
    void* m0;
    char _8[0x78];
    void* m80;
    void* m88;
};
extern char data_1c457c0;
void C_ff2a00::f_ff2a00() noexcept {
    m0 = &data_1c457c0;
    void* x0_1 = m80;
    m80 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m88)((unsigned long)x0_1);
    }
    sub_0ff3790();
}
}

namespace at_ff3080 {
struct C_ff3080;
struct C_ff3080_1;
struct TC_ff3080 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(unsigned);
};
struct C_ff3080 {
    void f_ff3080(void* x1, unsigned p2);
    C_ff3080_1* m0;
    char _8[0x68];
    void* m70;
    unsigned m78;
};
struct C_ff3080_1 {
    char _0[0x38];
    void* m38;
};
void C_ff3080::f_ff3080(void* x1, unsigned p2) {
    C_ff3080_1* x8_1 = m0;
    m70 = x1;
    m78 = p2;
    ((void (*)(unsigned long))x8_1->m38)((unsigned long)this);
    ((TC_ff3080*)this)->v5(0);
}
}

namespace at_ff30c0 {
struct C_ff30c0;
struct C_ff30c0_1;
struct C_ff30c0_2;
struct C_ff30c0 {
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
    virtual void* v12(unsigned);
    virtual void v13(unsigned);
    void sub_0ff3ea0(unsigned, unsigned);
    void* f_ff30c0();
    char _8[0x68];
    C_ff30c0_1* m70;
    unsigned m78;
};
struct C_ff30c0_1 {
    char _0[0x40];
    unsigned long m40;
};
struct C_ff30c0_2 {
    char _0[0x5a];
    unsigned char m5a;
};
extern char data_1703a6c;
void* C_ff30c0::f_ff30c0() {
    unsigned x2_1;
    C_ff30c0_1* x8_1;
    unsigned x9_3;
    x8_1 = m70;
    if (x8_1) {
        goto Lff31b8;
    }
n1:;
    x2_1 = 0;
Lff30dc:;
    sub_0ff3ea0(0, x2_1);
    sub_0ff3ea0(1, 0);
    sub_0ff3ea0(2, 1);
    sub_0ff3ea0(3, 0);
    sub_0ff3ea0(4, 0);
    sub_0ff3ea0(5, 0);
    sub_0ff3ea0(6, 0);
    sub_0ff3ea0(7, 2);
    sub_0ff3ea0(9, 0);
    sub_0ff3ea0(10, 0);
    sub_0ff3ea0(11, 0);
    v13(0);
    return v12(m78);
Lff31b8:;
    x9_3 = (*(C_ff30c0_2**)((char*)x8_1->m40 + (long)(int)m78 * 112))->m5a;
    switch (x9_3) {
    case 0: case 1: goto n2;
    case 2: case 3: case 4: goto n3;
    default: goto Lff31f8;
    }
n2:;
    x2_1 = x9_3 == 1;
    goto Lff30dc;
n3:;
    x2_1 = (x9_3 - 2 & 255) + 2;
    goto Lff30dc;
Lff31f8:;
    nn::detail::UnexpectedDefaultImpl((char const*)&data_1703a6c, (char const*)&data_1703a6c, 0);
}
}

namespace at_ff3560 {
struct C_ff3560 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff3560(unsigned p1);
};
void C_ff3560::f_ff3560(unsigned p1) {
    sub_0ff3ea0(3, p1 & 1);
}
}

namespace at_ff3570 {
struct C_ff3570 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff3570(unsigned p1);
};
void C_ff3570::f_ff3570(unsigned p1) {
    sub_0ff3ea0(2, p1);
}
}

namespace at_ff3580 {
struct C_ff3580 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff3580(bool p1);
};
void C_ff3580::f_ff3580(bool p1) {
    sub_0ff3ea0(7, (p1 != 0 ? 4 : 2));
}
}

namespace at_ff35a0 {
struct C_ff35a0;
struct C_ff35a0_1;
struct C_ff35a0 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff35a0(unsigned p1);
    char _0[0x70];
    C_ff35a0_1* m70;
};
struct C_ff35a0_1 {
    char _0[0xb8];
    unsigned long mb8;
};
void C_ff35a0::f_ff35a0(unsigned p1) {
    unsigned long x1 = p1;
    if (!(x1 >> 31 & 1)) {
        C_ff35a0_1* x8_1 = m70;
        if (x8_1) {
            sub_0ff3ea0(6, *(unsigned*)((char*)(x8_1->mb8 + (long)(int)x1 * 56) + 4) == 1);
            return;
        }
        return;
    }
}
}

namespace at_ff35d0 {
struct C_ff35d0 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff35d0(unsigned p1);
};
void C_ff35d0::f_ff35d0(unsigned p1) {
    sub_0ff3ea0(8, p1);
}
}

namespace at_ff35e0 {
struct C_ff35e0 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff35e0(unsigned p1);
};
void C_ff35e0::f_ff35e0(unsigned p1) {
    sub_0ff3ea0(1, p1 & 1);
}
}

namespace at_ff4580 {
struct C_ff4580 {
    void sub_0ff3790() noexcept;
    void f_ff4580() noexcept;
    void* m0;
    char _8[0x68];
    void* m70;
    void* m78;
};
extern char data_1c459a0;
void C_ff4580::f_ff4580() noexcept {
    m0 = &data_1c459a0;
    void* x0_1 = m70;
    m70 = nullptr;
    if (x0_1) {
        ((void (*)(unsigned long))m78)((unsigned long)x0_1);
    }
    sub_0ff3790();
}
}

namespace at_ff4600 {
struct C_ff4600;
struct C_ff4600_1;
struct C_ff4600_2;
struct C_ff4600_3;
struct C_ff4600_4;
struct C_ff4600_5;
struct C_ff4600 {
    void sub_0ff3880(void*);
    void f_ff4600(void* x1);
    char _0[0x40];
    C_ff4600_3* m40;
    void* m48;
    C_ff4600_3* m50;
    void* m58;
    void* m60;
    unsigned m68;
    char _6c[0x4];
    C_ff4600_3* m70;
    void* m78;
};
struct C_ff4600_1 {
    C_ff4600_2* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
};
struct C_ff4600_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual C_ff4600_3* v4(unsigned, unsigned);
    virtual void v5();
    virtual void v6();
    virtual void v7(unsigned);
};
struct C_ff4600_3 {
    void sub_0ff5000();
    void* m0;
    unsigned char m8;
    char _9[0x17];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_ff4600_4 {
    C_ff4600_1* m0;
};
struct C_ff4600_5 {
    void* m0;
};
void sub_0fedaf0();
void sub_0ff3e80();
void sub_0ff3e90();
void sub_0ff4de0();
void lib__ZN2nn3mem17StandardAllocatorC1Ev(void*) noexcept __asm__("_ZN2nn3mem17StandardAllocatorC1Ev");
extern char data_1c45690;
extern char data_1c45a18;
extern char data_1c45a30;
extern __attribute__((aligned(8))) C_ff4600_4 data_1cc8b30;
extern __attribute__((aligned(8))) C_ff4600_5 data_1cc8b38;
void C_ff4600::f_ff4600(void* x1) {
    m60 = &data_1c45a18;
    m68 = 1;
    C_ff4600_1* x21_1 = data_1cc8b30.m0;
    if (!x21_1) {
        C_ff4600_1* x0_15 = (C_ff4600_1*)::operator new(200);
        x21_1 = x0_15;
        x0_15->m0 = nullptr;
        x0_15->mc0 = nullptr;
        x0_15->m8 = nullptr;
        x0_15->mb0 = nullptr;
        x0_15->m10 = nullptr;
        x0_15->ma0 = nullptr;
        x0_15->m20 = nullptr;
        x0_15->m90 = nullptr;
        x0_15->m30 = nullptr;
        x0_15->m80 = nullptr;
        x0_15->m40 = nullptr;
        x0_15->m70 = nullptr;
        x0_15->m50 = nullptr;
        x0_15->m58 = nullptr;
        x0_15->m68 = nullptr;
        x0_15->m48 = nullptr;
        x0_15->m78 = nullptr;
        x0_15->m38 = nullptr;
        x0_15->m88 = nullptr;
        x0_15->m28 = nullptr;
        x0_15->m98 = nullptr;
        x0_15->m18 = nullptr;
        x0_15->ma8 = nullptr;
        x0_15->mb8 = nullptr;
        x0_15->m60 = nullptr;
        x21_1->m58 = &data_1c45690;
        lib__ZN2nn3mem17StandardAllocatorC1Ev(&x0_15->m60);
        C_ff4600_1* x0_17 = data_1cc8b30.m0;
        x21_1->mb8 = nullptr;
        x21_1->mc0 = nullptr;
        data_1cc8b30.m0 = x21_1;
        if (x0_17) {
            [&]() INLINE noexcept { ((void (*)(unsigned long))data_1cc8b38.m0)((unsigned long)x0_17); }();
            x21_1 = data_1cc8b30.m0;
        }
        data_1cc8b38.m0 = (void*)sub_0fedaf0;
    }
    C_ff4600_2* x0_1 = x21_1->m0;
    x0_1->v7(0);
    C_ff4600_2* x0_2 = x21_1->m0;
    C_ff4600_3* x8_6 = x0_2->v4(4, 8);
    C_ff4600_3* x0_4 = m40;
    m40 = x8_6;
    if (x0_4) {
        [&]() INLINE noexcept { ((void (*)(unsigned long))m48)((unsigned long)x0_4); }();
    }
    m48 = (void*)sub_0ff3e80;
    C_ff4600_1* x21_2 = data_1cc8b30.m0;
    if (!x21_2) {
        C_ff4600_1* x0_19 = (C_ff4600_1*)::operator new(200);
        x21_2 = x0_19;
        x0_19->m0 = nullptr;
        x0_19->mc0 = nullptr;
        x0_19->m8 = nullptr;
        x0_19->mb0 = nullptr;
        x0_19->m10 = nullptr;
        x0_19->ma0 = nullptr;
        x0_19->m20 = nullptr;
        x0_19->m90 = nullptr;
        x0_19->m30 = nullptr;
        x0_19->m80 = nullptr;
        x0_19->m40 = nullptr;
        x0_19->m70 = nullptr;
        x0_19->m50 = nullptr;
        x0_19->m58 = nullptr;
        x0_19->m68 = nullptr;
        x0_19->m48 = nullptr;
        x0_19->m78 = nullptr;
        x0_19->m38 = nullptr;
        x0_19->m88 = nullptr;
        x0_19->m28 = nullptr;
        x0_19->m98 = nullptr;
        x0_19->m18 = nullptr;
        x0_19->ma8 = nullptr;
        x0_19->mb8 = nullptr;
        x0_19->m60 = nullptr;
        x21_2->m58 = &data_1c45690;
        lib__ZN2nn3mem17StandardAllocatorC1Ev(&x0_19->m60);
        C_ff4600_1* x0_21 = data_1cc8b30.m0;
        x21_2->mb8 = nullptr;
        x21_2->mc0 = nullptr;
        data_1cc8b30.m0 = x21_2;
        if (x0_21) {
            [&]() INLINE noexcept { ((void (*)(unsigned long))data_1cc8b38.m0)((unsigned long)x0_21); }();
            x21_2 = data_1cc8b30.m0;
        }
        data_1cc8b38.m0 = (void*)sub_0fedaf0;
    }
    C_ff4600_2* x0_5 = x21_2->m0;
    x0_5->v7(0);
    C_ff4600_2* x0_6 = x21_2->m0;
    C_ff4600_3* x8_13 = x0_6->v4(4, 8);
    C_ff4600_3* x0_8 = m50;
    m50 = x8_13;
    if (x0_8) {
        [&]() INLINE noexcept { ((void (*)(unsigned long))m58)((unsigned long)x0_8); }();
    }
    m58 = (void*)sub_0ff3e90;
    sub_0ff3880(x1);
    C_ff4600_1* x20_2 = data_1cc8b30.m0;
    if (!x20_2) {
        C_ff4600_1* x0_23 = (C_ff4600_1*)::operator new(200);
        x20_2 = x0_23;
        x0_23->m0 = nullptr;
        x0_23->mc0 = nullptr;
        x0_23->m8 = nullptr;
        x0_23->mb0 = nullptr;
        x0_23->m10 = nullptr;
        x0_23->ma0 = nullptr;
        x0_23->m20 = nullptr;
        x0_23->m90 = nullptr;
        x0_23->m30 = nullptr;
        x0_23->m80 = nullptr;
        x0_23->m40 = nullptr;
        x0_23->m70 = nullptr;
        x0_23->m50 = nullptr;
        x0_23->m58 = nullptr;
        x0_23->m68 = nullptr;
        x0_23->m48 = nullptr;
        x0_23->m78 = nullptr;
        x0_23->m38 = nullptr;
        x0_23->m88 = nullptr;
        x0_23->m28 = nullptr;
        x0_23->m98 = nullptr;
        x0_23->m18 = nullptr;
        x0_23->ma8 = nullptr;
        x0_23->mb8 = nullptr;
        x0_23->m60 = nullptr;
        x20_2->m58 = &data_1c45690;
        lib__ZN2nn3mem17StandardAllocatorC1Ev(&x0_23->m60);
        C_ff4600_1* x0_25 = data_1cc8b30.m0;
        x20_2->mb8 = nullptr;
        x20_2->mc0 = nullptr;
        data_1cc8b30.m0 = x20_2;
        if (x0_25) {
            [&]() INLINE noexcept { ((void (*)(unsigned long))data_1cc8b38.m0)((unsigned long)x0_25); }();
            x20_2 = data_1cc8b30.m0;
        }
        data_1cc8b38.m0 = (void*)sub_0fedaf0;
    }
    C_ff4600_2* x0_10 = x20_2->m0;
    x0_10->v7(0);
    C_ff4600_2* x0_11 = x20_2->m0;
    C_ff4600_3* x0_12 = x0_11->v4(64, 8);
    x0_12->m0 = &data_1c45a30;
    x0_12->m8 = 0;
    x0_12->m20 = nullptr;
    x0_12->m38 = nullptr;
    x0_12->m30 = nullptr;
    x0_12->m28 = nullptr;
    C_ff4600_3* x8_22 = m70;
    m70 = x0_12;
    if (x8_22) {
        [&]() INLINE noexcept { ((void (*)(unsigned long))m78)((unsigned long)x8_22); }();
        x0_12 = m70;
    }
    m78 = (void*)sub_0ff4de0;
    x0_12->sub_0ff5000();
}
}

namespace at_ff4a40 {
struct C_ff4a40 {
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
    virtual void v13(unsigned);
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff4a40();
};
void C_ff4a40::f_ff4a40() {
    sub_0ff3ea0(0, 0);
    v13(0);
}
}

namespace at_ff4dd0 {
struct C_ff4dd0 {
    void sub_0ff3ea0(unsigned, unsigned);
    void f_ff4dd0(unsigned p1);
};
void C_ff4dd0::f_ff4dd0(unsigned p1) {
    sub_0ff3ea0(0, p1);
}
}

namespace at_ff7d40 {
struct C_ff7d40 {
    virtual void v0();
    void sub_0fee220();
    void f_ff7d40();
};
extern std::__1::mutex data_1c45a78;
void C_ff7d40::f_ff7d40() {
    data_1c45a78.lock();
    v0();
    auto cw_ = [&]() INLINE {
        data_1c45a78.unlock();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fee220();
    cw.on = false;
    data_1c45a78.unlock();
}
}

namespace at_ff8b10 {
struct C_ff8b10;
struct C_ff8b10_1;
struct C_ff8b10_2;
struct C_ff8b10 {
    void f_ff8b10() noexcept;
    char _0[0xf8];
    C_ff8b10_1* mf8;
    C_ff8b10_1* m100;
    char _108[0x8];
    C_ff8b10_2* m110;
    C_ff8b10_2* m118;
};
struct C_ff8b10_1 {
    void* m0;
};
struct C_ff8b10_2 {
    void* m0;
};
void C_ff8b10::f_ff8b10() noexcept {
    C_ff8b10_1* x20_1 = mf8;
    C_ff8b10_1* x8_1 = m100;
    if (x8_1 != x20_1) {
        C_ff8b10_1* x21_1 = x8_1;
        do {
            x21_1 = (C_ff8b10_1*)((char*)x21_1 - 16);
            void* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_1);
            }
            x8_1 = x21_1;
        } while (x20_1 != x21_1);
    }
    m100 = x20_1;
    C_ff8b10_2* x20_2 = m110;
    C_ff8b10_2* x8_2 = m118;
    if (x8_2 != x20_2) {
        C_ff8b10_2* x21_2 = x8_2;
        do {
            x21_2 = (C_ff8b10_2*)((char*)x21_2 - 16);
            void* x0_2 = x21_2->m0;
            x21_2->m0 = nullptr;
            if (x0_2) {
                ((void (*)(unsigned long))*(void**)((char*)x8_2 - 8))((unsigned long)x0_2);
            }
            x8_2 = x21_2;
        } while (x20_2 != x21_2);
    }
    m118 = x20_2;
}
}

namespace at_ff9160 {
struct C_ff9160 {
    void f_ff9160();
    char _0[0x88];
    unsigned m88;
    char _8c[0xec];
    unsigned m178;
};
void C_ff9160::f_ff9160() {
    m88 = 3;
    m178 = 3;
}
}

namespace at_ff9370 {
struct C_ff9370_3;
struct C_ff9370_2;
struct C_ff9370_1;
struct C_ff9370;
struct C_ff9370_3 {
    void sub_0fe25f0();
};
struct C_ff9370_2 {
    void sub_0ff93c0();
};
struct C_ff9370_1 {
    void sub_0913780();
};
struct C_ff9370 {
    void sub_0fd9740();
    void sub_0ff8b10();
    void f_ff9370();
    void* m0;
    char _8[0xf0];
    C_ff9370_1 mf8;
    char _f9[0x17];
    C_ff9370_2 m110;
    char _111[0x17];
    C_ff9370_3 m128;
};
extern char data_1c45af0;
void C_ff9370::f_ff9370() {
    m0 = &data_1c45af0;
    sub_0ff8b10();
    m128.sub_0fe25f0();
    m110.sub_0ff93c0();
    mf8.sub_0913780();
    sub_0fd9740();
}
}

namespace at_ff93c0 {
struct C_ff93c0;
struct C_ff93c0_1;
struct C_ff93c0 {
    void f_ff93c0() noexcept;
    C_ff93c0_1* m0;
    C_ff93c0_1* m8;
};
struct C_ff93c0_1 {
    void* m0;
};
void C_ff93c0::f_ff93c0() noexcept {
    C_ff93c0_1* x20_1 = m0;
    if (x20_1) {
        C_ff93c0_1* x8_1 = m8;
        C_ff93c0_1* x21_1 = x8_1;
        while (x21_1 != x20_1) {
            x21_1 = (C_ff93c0_1*)((char*)x21_1 - 16);
            void* x0_1 = x21_1->m0;
            x21_1->m0 = nullptr;
            if (x0_1) {
                ((void (*)(unsigned long))*(void**)((char*)x8_1 - 8))((unsigned long)x0_1);
            }
            x8_1 = x21_1;
        }
        C_ff93c0_1* x0_2 = m0;
        m8 = x20_1;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_ff9480 {
struct C_ff9480;
struct C_ff9480_1;
struct C_ff9480 {
    void f_ff9480(void* x1);
    char _0[0x8];
    C_ff9480_1* m8;
    char _10[0x80];
    void* m90;
};
struct C_ff9480_1 {
    void sub_113ec40(void*);
};
void C_ff9480::f_ff9480(void* x1) {
    if ((void*)m90 != (void*)x1) {
        m8->sub_113ec40(x1);
        m90 = x1;
    }
}
}

namespace at_ff94c0 {
struct C_ff94c0;
struct C_ff94c0_1;
struct C_ff94c0 {
    void f_ff94c0(void* x1);
    char _0[0x8];
    C_ff94c0_1* m8;
    char _10[0x88];
    void* m98;
};
struct C_ff94c0_1 {
    void sub_113ecf0(void*);
};
void C_ff94c0::f_ff94c0(void* x1) {
    if ((void*)m98 != (void*)x1) {
        m8->sub_113ecf0(x1);
        m98 = x1;
    }
}
}

namespace at_ff9500 {
struct C_ff9500;
struct C_ff9500_1;
struct C_ff9500 {
    void f_ff9500(void* x1);
    char _0[0x8];
    C_ff9500_1* m8;
    char _10[0x90];
    void* ma0;
};
struct C_ff9500_1 {
    void sub_113eb40(void*);
};
void C_ff9500::f_ff9500(void* x1) {
    if ((void*)ma0 != (void*)x1) {
        m8->sub_113eb40(x1);
        ma0 = x1;
    }
}
}

namespace at_ff95a0 {
struct C_ff95a0_1;
struct C_ff95a0_2;
struct C_ff95a0;
struct C_ff95a0_1 {
    void sub_1144fa0();
};
struct C_ff95a0_2 {
    void sub_1144fa0();
};
struct C_ff95a0 {
    void f_ff95a0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    C_ff95a0_1 m30;
    char _31[0x77];
    unsigned long ma8;
    unsigned char mb0;
    char _b1[0x7];
    void* mb8;
    C_ff95a0_2 mc0;
    char _c1[0x77];
    unsigned long m138;
    unsigned char m140;
    char _141[0x7];
    void* m148;
    void* m150;
    void* m158;
    void* m160;
    void* m168;
    void* m170;
    void* m178;
    void* m180;
    void* m188;
    void* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
    void* m1b0;
    void* m1b8;
    void* m1c0;
    void* m1c8;
    void* m1d0;
    float m1d8;
    char _1dc[0x4];
    void* m1e0;
    void* m1e8;
    void* m1f0;
    void* m1f8;
    void* m200;
    void* m208;
    void* m210;
    void* m218;
    void* m220;
    void* m228;
    void* m230;
    void* m238;
    void* m240;
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    void* m270;
    unsigned long m278;
    unsigned long m280;
    float m288;
};
void C_ff95a0::f_ff95a0() {
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m20 = 0xffffffff;
    m28 = nullptr;
    m30.sub_1144fa0();
    ma8 = 0xfffffffffffffffful;
    mb0 = 0;
    mb8 = nullptr;
    mc0.sub_1144fa0();
    m138 = 0xfffffffffffffffful;
    m140 = 0;
    m148 = nullptr;
    m150 = nullptr;
    m158 = nullptr;
    m160 = nullptr;
    m168 = nullptr;
    m170 = nullptr;
    m178 = nullptr;
    m180 = nullptr;
    m188 = nullptr;
    m190 = nullptr;
    m198 = nullptr;
    m1a0 = nullptr;
    m1a8 = nullptr;
    m1b0 = nullptr;
    m1b8 = nullptr;
    m1c0 = nullptr;
    m1c8 = nullptr;
    m1d0 = nullptr;
    m1d8 = 1.0f;
    m1e0 = nullptr;
    m1e8 = nullptr;
    m1f0 = nullptr;
    m1f8 = nullptr;
    m200 = nullptr;
    m208 = nullptr;
    m210 = nullptr;
    m218 = nullptr;
    m220 = nullptr;
    m228 = nullptr;
    m230 = nullptr;
    m238 = nullptr;
    m240 = nullptr;
    m248 = nullptr;
    m250 = nullptr;
    m258 = nullptr;
    m260 = nullptr;
    m268 = nullptr;
    m270 = nullptr;
    m278 = 0xfffffffc00000001ul;
    m280 = 0x3f80000041580000ul;
    m288 = 0.1f;
}
}

namespace at_ff9790 {
struct C_ff9790_7;
struct C_ff9790_6;
struct C_ff9790;
struct C_ff9790_1;
struct C_ff9790_2;
struct C_ff9790_3;
struct C_ff9790_4;
struct C_ff9790_5;
struct C_ff9790_7 {
    void sub_0fe0fd0() noexcept;
    void sub_0fe1000() noexcept;
    void sub_1144fd0() noexcept;
};
struct C_ff9790_6 {
    void sub_0fe0fd0() noexcept;
    void sub_0fe1000() noexcept;
    void sub_1144fd0() noexcept;
};
struct C_ff9790 {
    void f_ff9790() noexcept;
    char _0[0x8];
    C_ff9790_4* m8;
    char _10[0x8];
    C_ff9790_5* m18;
    char _20[0x8];
    C_ff9790_1* m28;
    C_ff9790_6 m30;
    char _31[0x87];
    C_ff9790_2* mb8;
    C_ff9790_7 mc0;
    char _c1[0x11f];
    C_ff9790_3* m1e0;
};
struct C_ff9790_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0ff9750() noexcept;
};
struct C_ff9790_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0ff9750() noexcept;
};
struct C_ff9790_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    void sub_0ff9750() noexcept;
};
struct C_ff9790_4 {
    void sub_0ff96f0() noexcept;
};
struct C_ff9790_5 {
    void sub_0ff9690() noexcept;
};
void C_ff9790::f_ff9790() noexcept {
    C_ff9790_1* x0_1;
    C_ff9790_2* x0_2;
    C_ff9790_3* x0_3;
    C_ff9790_2* x0_6;
    C_ff9790_1* x0_9;
    x0_1 = m28;
    if (x0_1) {
        if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_1 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
            auto cw_ = [&]() INLINE {
                m1e0->sub_0ff9750();
                mc0.sub_0fe0fd0();
                mb8->sub_0ff9750();
                m30.sub_0fe0fd0();
                m28->sub_0ff9750();
                m18->sub_0ff9690();
                m8->sub_0ff96f0();
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v3();
            cw.on = false;
        }
        m28 = nullptr;
    }
    x0_2 = mb8;
    if (x0_2) {
        if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_2 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
            {
            auto c13_ = [&]() INLINE {
                m1e0->sub_0ff9750();
                mc0.sub_0fe0fd0();
                mb8->sub_0ff9750();
                m30.sub_0fe0fd0();
                m28->sub_0ff9750();
                m18->sub_0ff9690();
                m8->sub_0ff96f0();
            };
            Guard<decltype(c13_)> c13{c13_, true};
            x0_2->v3();
            c13.on = false;
            }
        }
        mb8 = nullptr;
    }
    x0_3 = m1e0;
    if (x0_3) {
        if ((int)__atomic_fetch_sub((unsigned*)((char*)x0_3 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
            {
            auto c14_ = [&]() INLINE {
                m1e0->sub_0ff9750();
                mc0.sub_0fe0fd0();
                mb8->sub_0ff9750();
                m30.sub_0fe0fd0();
                m28->sub_0ff9750();
                m18->sub_0ff9690();
                m8->sub_0ff96f0();
            };
            Guard<decltype(c14_)> c14{c14_, true};
            x0_3->v3();
            c14.on = false;
            }
        }
        m1e0 = nullptr;
    }
    mc0.sub_0fe1000();
    mc0.sub_1144fd0();
    x0_6 = mb8;
    if (x0_6 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_6 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_6->v3();
    }
    m30.sub_0fe1000();
    m30.sub_1144fd0();
    auto v_73_ = m28;
    x0_9 = v_73_;
    if (x0_9 && (int)__atomic_fetch_sub((unsigned*)((char*)x0_9 + 8), 1, __ATOMIC_ACQ_REL) <= 1) {
        x0_9->v3();
    }
    m18->sub_0ff9690();
    m8->sub_0ff96f0();
}
}

}
// family 0x0ff1c00 _ZN3per9at_ff1c008f_ff1c00EPvS1_
// family 0x0ff1c70 _ZN3per9at_ff1c708C_ff1c708f_ff1c70Ev
// family 0x0ff2020 _ZN3per9at_ff20208C_ff20208f_ff2020EPv
// family 0x0ff2a00 _ZN3per9at_ff2a008C_ff2a008f_ff2a00Ev
// family 0x0ff3080 _ZN3per9at_ff30808C_ff30808f_ff3080EPvj
// family 0x0ff30c0 _ZN3per9at_ff30c08C_ff30c08f_ff30c0Ev
// family 0x0ff3560 _ZN3per9at_ff35608C_ff35608f_ff3560Ej
// family 0x0ff3570 _ZN3per9at_ff35708C_ff35708f_ff3570Ej
// family 0x0ff3580 _ZN3per9at_ff35808C_ff35808f_ff3580Eb
// family 0x0ff35a0 _ZN3per9at_ff35a08C_ff35a08f_ff35a0Ej
// family 0x0ff35d0 _ZN3per9at_ff35d08C_ff35d08f_ff35d0Ej
// family 0x0ff35e0 _ZN3per9at_ff35e08C_ff35e08f_ff35e0Ej
// family 0x0ff4580 _ZN3per9at_ff45808C_ff45808f_ff4580Ev
// family 0x0ff4600 _ZN3per9at_ff46008C_ff46008f_ff4600EPv
// family 0x0ff4a40 _ZN3per9at_ff4a408C_ff4a408f_ff4a40Ev
// family 0x0ff4dd0 _ZN3per9at_ff4dd08C_ff4dd08f_ff4dd0Ej
// family 0x0ff7d40 _ZN3per9at_ff7d408C_ff7d408f_ff7d40Ev
// family 0x0ff8b10 _ZN3per9at_ff8b108C_ff8b108f_ff8b10Ev
// family 0x0ff9160 _ZN3per9at_ff91608C_ff91608f_ff9160Ev
// family 0x0ff9370 _ZN3per9at_ff93708C_ff93708f_ff9370Ev
// family 0x0ff93c0 _ZN3per9at_ff93c08C_ff93c08f_ff93c0Ev
// family 0x0ff9480 _ZN3per9at_ff94808C_ff94808f_ff9480EPv
// family 0x0ff94c0 _ZN3per9at_ff94c08C_ff94c08f_ff94c0EPv
// family 0x0ff9500 _ZN3per9at_ff95008C_ff95008f_ff9500EPv
// family 0x0ff95a0 _ZN3per9at_ff95a08C_ff95a08f_ff95a0Ev
// family 0x0ff9790 _ZN3per9at_ff97908C_ff97908f_ff9790Ev
