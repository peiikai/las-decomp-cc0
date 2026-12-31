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
namespace at_941970 {
struct C_941970_0;
struct C_941970_1;
struct C_941970_0 {
    void sub_0941a00(void*, void*);
    C_941970_1* m0;
    char _8[0x8];
    unsigned char m10;
    char _11[0x7];
};
struct C_941970_1 {
    char _0[0x18];
    Owner* m18;
};
void f_941970(void* x0, void* x1) {
    C_941970_0 fr8;
    fr8.sub_0941a00(x0, x1);
    C_941970_1* x19_1 = fr8.m0;
    fr8.m0 = nullptr;
    if (x19_1) {
        if (fr8.m10 != 0) {
            Owner* x20_1 = x19_1->m18;
            if (x20_1) {
                x20_1->__release_shared();
            }
        }
        ::operator delete(x19_1);
    }
}
}

namespace at_941b30 {
struct C_941b30;
struct C_941b30_1;
struct C_941b30 {
    void f_941b30(C_941b30_1* x1);
    char _0[0xa08];
    void* ma08;
    Owner* ma10;
};
struct C_941b30_1 {
    void* m0;
};
void C_941b30::f_941b30(C_941b30_1* x1) {
    Owner* x0_1;
    Owner* x0_2;
    Owner* x0_3;
    Owner* x19_1;
    void* x8_1;
    x0_1 = ma10;
    if (!x0_1) {
        goto L941b64;
    }
n1:;
    x0_2 = x0_1->lock();
    x19_1 = x0_2;
    if (!x0_2) {
        goto L941b68;
    }
n2:;
    x8_1 = ma08;
    goto L941b6c;
L941b64:;
    x19_1 = nullptr;
L941b68:;
    x8_1 = nullptr;
L941b6c:;
    if (x8_1 != x1->m0) {
        goto L941b88;
    }
n3:;
    x0_3 = ma10;
    ma08 = nullptr;
    ma10 = nullptr;
    if (x0_3) {
        goto L941b9c;
    }
L941b88:;
    if (x19_1) {
        goto L941ba4;
    }
L941b8c:;
    return;
L941b9c:;
    x0_3->__release_weak();
    if (!x19_1) {
        goto L941b8c;
    }
L941ba4:;
    x19_1->__release_shared();
    goto L941b8c;
}
}

namespace at_942e60 {
struct C_942e60;
struct C_942e60_1;
struct C_942e60_2;
struct C_942e60 {
    void f_942e60() noexcept;
    char _0[0x2a8];
    C_942e60_1* m2a8;
};
struct C_942e60_1 {
    char _0[0x1a8];
    C_942e60_2* m1a8;
    Owner* m1b0;
};
struct C_942e60_2 {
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
void C_942e60::f_942e60() noexcept {
    C_942e60_1* x8_1 = m2a8;
    C_942e60_2* x20_1 = x8_1->m1a8;
    Owner* x19_1 = x8_1->m1b0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    bool x21_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x21_1) {
        bool x8_5 = isActive((const void*)x20_1);
        x20_1->m40 = x20_1->m40 & 0xfffffffe;
        if (x8_5 != isActive((const void*)x20_1)) {
            x20_1->v10();
        }
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_943660 {
struct C_943660;
struct C_943660_1;
struct C_943660_2;
struct C_943660_3;
struct C_943660_4;
struct C_943660 {
    void f_943660() noexcept;
    C_943660_3* m0;
    char _8[0x8];
    C_943660_4* m10;
};
struct C_943660_1 {
    char _0[0x1a8];
    C_943660_2* m1a8;
    Owner* m1b0;
};
struct C_943660_2 {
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
struct C_943660_3 {
    char _0[0x2a8];
    C_943660_1* m2a8;
};
struct C_943660_4 {
    char _0[0x58];
    unsigned char m58;
};
void C_943660::f_943660() noexcept {
    C_943660_1* x8_2 = m0->m2a8;
    C_943660_2* x21_1 = x8_2->m1a8;
    Owner* x19_1 = x8_2->m1b0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    bool x22_1 = isAlive((const void*)x21_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x22_1) {
        bool x8_6 = isActive((const void*)x21_1);
        x21_1->m40 = x21_1->m40 & 0xfffffffe;
        if (x8_6 != isActive((const void*)x21_1)) {
            x21_1->v10();
        }
    }
    m10->m58 = 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_946a30 {
struct C_946a30 {
    void sub_0959370();
    void f_946a30();
    char _0[0x2a8];
    unsigned char m2a8;
};
void C_946a30::f_946a30() {
    if (m2a8 == 0) {
        return;
    }
    sub_0959370();
    m2a8 = 0;
}
}

namespace at_946a60 {
struct C_946a60;
struct C_946a60_2;
struct C_946a60_1;
struct C_946a60 {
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
    virtual unsigned v17();
    void f_946a60();
    char _8[0x3b];
    unsigned char m43;
    char _44[0x194];
    C_946a60_1* m1d8;
    char _1e0[0xc9];
    unsigned char m2a9;
};
struct C_946a60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_946a60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    C_946a60_2 m8;
};
void C_946a60::f_946a60() {
    C_946a60_1* x0_1 = m1d8;
    if (x0_1 && !(x0_1->v3() >> 0 & 1)) {
        if (!(m43 >> 6 & 1) && !(v17() >> 0 & 1)) {
            m2a9 = 1;
        }
        C_946a60_1* x0_5 = m1d8;
        if (x0_5) {
            [&]() INLINE noexcept { itself(x0_5->m8).v6(); }();
        }
    }
}
}

namespace at_947970 {
struct C_947970;
struct C_947970_1;
struct C_947970_2;
struct C_947970 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    void f_947970();
    char _8[0x288];
    C_947970_2* m290;
    void* m298;
};
struct C_947970_1 {
    char _0[0x1d0];
    void* m1d0;
};
struct C_947970_2 {
    void sub_0959db0(void*, unsigned);
};
C_947970_1* sub_081c070();
void C_947970::f_947970() {
    void* x20_1 = sub_081c070()->m1d0;
    m290->sub_0959db0(m298, 0);
    if (!x20_1) {
        m290->sub_0959db0(m298, 1);
    }
    v39();
}
}

namespace at_9479d0 {
struct C_9479d0;
struct C_9479d0_1;
struct C_9479d0 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    void f_9479d0();
    char _8[0x288];
    C_9479d0_1* m290;
    void* m298;
};
struct C_9479d0_1 {
    void sub_0959db0(void*, unsigned);
};
void C_9479d0::f_9479d0() {
    v39();
    m290->sub_0959db0(m298, 0);
}
}

namespace at_947c90 {
struct C_947c90;
struct C_947c90_1;
struct C_947c90_2;
struct C_947c90_3;
struct C_947c90_4;
struct C_947c90_5;
struct C_947c90 {
    bool f_947c90();
    char _0[0x58];
    void* m58;
    char _60[0x28];
    C_947c90_2* m88;
    unsigned m90;
};
struct C_947c90_1 {
    unsigned sub_0f9dee0(unsigned, void*, void*);
    void* m0;
    void* m8;
};
struct C_947c90_2 {
    char _0[0x160];
    unsigned long m160;
    unsigned m168;
};
struct C_947c90_3 {
    unsigned m0;
    char _4[0x4];
    void* m8;
    unsigned m10;
    char _14[0x4];
    unsigned m18;
};
struct C_947c90_4 {
    void* m0;
    void* m8;
};
struct C_947c90_5 {
    C_947c90_1* m0;
};
extern __attribute__((aligned(8))) C_947c90_5 data_1cc3b88;
bool C_947c90::f_947c90() {
    bool x0_1;
    C_947c90_1* x0_2;
    unsigned x1_1;
    C_947c90_2* x20_1;
    unsigned long x21_1;
    unsigned long x22_1;
    C_947c90_3* x24_1;
    unsigned long x8_2;
    void* x8_3;
    unsigned long x91;
    unsigned long x9_1;
    C_947c90_4 fr10;
    x20_1 = m88;
    if (!x20_1 || x20_1->m168 == 0) {
        x0_1 = 1;
    } else {
        x21_1 = 0;
        x22_1 = 0;
        do {
            x8_2 = x20_1->m160;
            x24_1 = (C_947c90_3*)((char*)x8_2 + x21_1);
            x8_3 = x24_1->m8;
            x9_1 = x24_1->m10;
            x1_1 = x24_1->m0;
            x0_2 = data_1cc3b88.m0;
            fr10.m0 = x8_3;
            fr10.m8 = (void*)(unsigned long)(!x8_3 ? 0 : x9_1);
            if (!x0_2) {
                x0_2 = (C_947c90_1*)::operator new(16);
                x1_1 = x1_1;
                x0_2->m0 = nullptr;
                x0_2->m8 = nullptr;
                data_1cc3b88.m0 = x0_2;
            }
            if (!(x0_2->sub_0f9dee0(x1_1, &fr10, m58) >> 0 & 1)) {
                x22_1 = x22_1 + 1;
                x21_1 = x21_1 + 32;
                if (x22_1 >= (unsigned long)x20_1->m168) {
                    break;
                }
                continue;
            }
            x91 = (unsigned long)(m90 == x24_1->m18);
L947d4c:;
            x0_1 = x91 != 0;
            return (bool)(x0_1 & 1);
        } while (1);
        x91 = (unsigned long)(m90 == 0);
        goto L947d4c;
    }
    return (bool)(x0_1 & 1);
}
}

namespace at_948190 {
struct C_948190;
struct C_948190_1;
struct C_948190 {
    void f_948190() noexcept;
    char _0[0x58];
    C_948190_1* m58;
};
struct C_948190_1 {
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
void C_948190::f_948190() noexcept {
    C_948190_1* x0_1 = m58;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 | 1;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_9481f0 {
struct C_9481f0;
struct C_9481f0_1;
struct C_9481f0 {
    void f_9481f0() noexcept;
    char _0[0x58];
    C_9481f0_1* m58;
};
struct C_9481f0_1 {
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
void C_9481f0::f_9481f0() noexcept {
    C_9481f0_1* x0_1 = m58;
    bool x8_1 = isActive((const void*)x0_1);
    x0_1->m40 = x0_1->m40 & 0xfffffffe;
    if (x8_1 != isActive((const void*)x0_1)) {
        x0_1->v10();
    }
}
}

namespace at_948470 {
struct C_948470;
struct C_948470_1;
struct C_948470_2;
struct C_948470_3;
struct C_948470 {
    C_948470_1 f_948470();
    char _0[0xf8];
    void* mf8;
    Owner* m100;
};
struct C_948470_1 {
    C_948470_1() {}
    C_948470_1(const C_948470_1&);
    void* m0;
    void* m8;
};
struct C_948470_2 {
    void sub_0963a90(void*);
    void* m0;
    void* m8;
};
struct C_948470_3 {
    void* m0;
    Owner* m8;
};
C_948470_1 C_948470::f_948470() {
    Owner* x19_1;
    void* x8_1;
    void* x8_2;
    void* x9_2;
    C_948470_1 result;
    C_948470_2 fr10;
    C_948470_3 fr0;
    x8_1 = mf8;
    x19_1 = m100;
    if (x19_1) {
        x19_1->__add_shared();
    }
    fr0.m0 = x8_1;
    fr0.m8 = x19_1;
    {
    auto c5_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(c5_)> c5{c5_, true};
    fr10.sub_0963a90(&fr0);
    c5.on = false;
    }
    x8_2 = fr10.m0;
    x9_2 = fr10.m8;
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    result.m0 = x8_2;
    result.m8 = x9_2;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return result;
}
}

namespace at_949700 {
struct C_949700;
struct C_949700_1;
struct C_949700 {
    unsigned long f_949700();
    char _0[0x88];
    C_949700_1* m88;
};
struct C_949700_1 {
    char _0[0x70];
    unsigned char m70;
};
unsigned long C_949700::f_949700() {
    return (unsigned long)m88->m70;
}
}

namespace at_949bb0 {
struct C_949bb0 {
    float f_949bb0(unsigned p1);
    char _0[0x88];
    unsigned long m88;
};
float C_949bb0::f_949bb0(unsigned p1) {
    return *(float*)((char*)m88 + (unsigned long)((p1 & 255) == 0 ? 400 : 408));
}
}

namespace at_949bd0 {
struct C_949bd0;
struct C_949bd0_1;
struct C_949bd0 {
    float f_949bd0(unsigned p1);
    char _0[0x88];
    unsigned long m88;
};
struct C_949bd0_1 {
    float m0;
};
extern C_949bd0_1 data_16afa0c;
float C_949bd0::f_949bd0(unsigned p1) {
    return *(float*)((char*)m88 + (unsigned long)((p1 & 255) == 0 ? 404 : 412)) * data_16afa0c.m0;
}
}

namespace at_949e00 {
struct C_949e00;
struct C_949e00_1;
struct C_949e00 {
    unsigned long f_949e00();
    char _0[0x88];
    C_949e00_1* m88;
};
struct C_949e00_1 {
    char _0[0x1c0];
    unsigned m1c0;
};
extern char data_1702080;
unsigned long C_949e00::f_949e00() {
    unsigned x8_3 = m88->m1c0 - 1;
    if (x8_3 <= 6) {
        return (unsigned long)*(unsigned*)((char*)&data_1702080 + ((long)(int)x8_3 << 2));
    }
    return 0xd727ffe0;
}
}

namespace at_949e30 {
struct C_949e30;
struct C_949e30_1;
struct C_949e30_2;
struct C_949e30 {
    void f_949e30(C_949e30_2* x1);
    char _0[0x88];
    C_949e30_1* m88;
};
struct C_949e30_1 {
    char _0[0x1c4];
    unsigned short m1c4;
    char _1c6[0x52];
    unsigned m218;
};
struct C_949e30_2 {
    unsigned m0;
};
void C_949e30::f_949e30(C_949e30_2* x1) {
    C_949e30_1* x10_1 = m88;
    unsigned x8_2 = x10_1->m1c4 | x1->m0 & 0xffffffc0;
    x1->m0 = x8_2;
    unsigned x9_3 = x10_1->m218;
    if (x9_3 >> 2 & 1) {
        x8_2 = x8_2 & 0xfffc3fff | 16384;
        x1->m0 = x8_2;
        x9_3 = x10_1->m218;
    }
    x1->m0 = (unsigned)((x9_3 >> 1 & 1) << 19 | x8_2 & 0xfffffffffff7fffful) ^ 524288;
}
}

namespace at_949e80 {
struct C_949e80;
struct C_949e80_1;
struct C_949e80 {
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
    virtual bool v21();
    void f_949e80();
    char _8[0x1c0];
    C_949e80_1* m1c8;
    void* m1d0;
};
struct C_949e80_1 {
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
void C_949e80::f_949e80() {
    C_949e80_1* x8_1 = m1c8;
    void* x20_1 = m1d0;
    if (isAlive(RareCopy((const void*)x8_1, (Owner*)x20_1))) {
        C_949e80_1* x20_2 = m1c8;
        bool x0_4 = v21();
        bool x8_8 = isActive((const void*)x20_2);
        x20_2->m40 = (x0_4 == 0 ? x20_2->m40 & 0xfffffffe : x20_2->m40 | 1);
        if (x8_8 != isActive((const void*)x20_2)) {
            [&]() INLINE noexcept { x20_2->v10(); }();
        }
    }
}
}

namespace at_949f90 {
struct C_949f90;
struct C_949f90_1;
struct C_949f90 {
    unsigned long f_949f90();
    char _0[0x88];
    C_949f90_1* m88;
};
struct C_949f90_1 {
    char _0[0xc8];
    unsigned char mc8;
};
unsigned long C_949f90::f_949f90() {
    return (unsigned long)m88->mc8;
}
}

namespace at_94a020 {
struct C_94a020;
struct C_94a020_1;
struct C_94a020 {
    unsigned long f_94a020();
    char _0[0x88];
    C_94a020_1* m88;
};
struct C_94a020_1 {
    char _0[0xc9];
    unsigned char mc9;
};
unsigned long C_94a020::f_94a020() {
    return (unsigned long)m88->mc9;
}
}

namespace at_94a370 {
struct C_94a370;
struct C_94a370_1;
struct C_94a370_2;
struct C_94a370 {
    unsigned f_94a370();
    char _0[0x128];
    C_94a370_2* m128;
    C_94a370_1* m130;
};
struct C_94a370_1 {
    void sub_0966de0();
};
struct C_94a370_2 {
    char _0[0x50b];
    unsigned char m50b;
};
unsigned C_94a370::f_94a370() {
    C_94a370_1* x20_1;
    unsigned x20_2;
    bool x8_2;
    C_94a370_2* x21_1 = m128;
    C_94a370_1* x19_1 = m130;
    if (x19_1) {
        ((Owner*)x19_1)->__add_shared();
        ((Owner*)x19_1)->__add_shared();
        x8_2 = 0;
        x20_1 = x19_1;
    } else {
        x20_1 = nullptr;
        x8_2 = 1;
    }
    bool x22_1 = isAlive((const void*)x21_1);
    if (!(x8_2 >> 0 & 1)) {
        ((Owner*)x20_1)->__release_shared();
    }
    if (!x22_1) {
        x20_2 = 0;
    } else {
        x20_2 = x21_1->m50b != 0;
    }
    x19_1->sub_0966de0();
    return (unsigned long)x20_2;
}
}

namespace at_94abf0 {
struct C_94abf0 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94abf0();
};
Ret C_94abf0::f_94abf0() {
    return v48(0);
}
}

namespace at_94ac00 {
struct C_94ac00 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94ac00();
};
Ret C_94ac00::f_94ac00() {
    return v48(1);
}
}

namespace at_94ac10 {
struct C_94ac10 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94ac10();
};
Ret C_94ac10::f_94ac10() {
    return v48(2);
}
}

namespace at_94ac20 {
struct C_94ac20 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94ac20();
};
Ret C_94ac20::f_94ac20() {
    return v48(3);
}
}

namespace at_94ac30 {
struct C_94ac30 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94ac30();
};
Ret C_94ac30::f_94ac30() {
    return v48(4);
}
}

namespace at_94ac40 {
struct C_94ac40 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94ac40();
};
Ret C_94ac40::f_94ac40() {
    return v48(5);
}
}

namespace at_94acc0 {
struct C_94acc0 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94acc0(unsigned p1);
};
Ret C_94acc0::f_94acc0(unsigned p1) {
    return v48(p1 + 10);
}
}

namespace at_94acd0 {
struct C_94acd0 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual Ret v48(unsigned);
    Ret f_94acd0(unsigned p1);
};
Ret C_94acd0::f_94acd0(unsigned p1) {
    return v48(p1 + 14);
}
}

namespace at_94aea0 {
struct C_94aea0;
struct C_94aea0_1;
struct C_94aea0_2;
struct C_94aea0 {
    void f_94aea0();
    char _0[0x1a8];
    C_94aea0_1* m1a8;
    void* m1b0;
    char _1b8[0xd8];
    C_94aea0_2* m290;
    void* m298;
};
struct C_94aea0_1 {
    char _0[0x100];
    unsigned char m100;
};
struct C_94aea0_2 {
    void sub_0959db0(void*, unsigned);
};
void C_94aea0::f_94aea0() {
    m290->sub_0959db0(m298, 0);
    C_94aea0_1* x8_1 = m1a8;
    void* x20_1 = m1b0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        m1a8->m100 = 0;
    }
}
}

namespace at_94af60 {
struct C_94af60;
struct C_94af60_1;
struct C_94af60 {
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
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    void f_94af60();
    char _8[0x38];
    unsigned m40;
    char _44[0x164];
    void* m1a8;
    void* m1b0;
    char _1b8[0xd8];
    C_94af60_1* m290;
    void* m298;
};
struct C_94af60_1 {
    void sub_0959db0(void*, unsigned);
};
void C_94af60::f_94af60() {
    void* x8_1 = m1a8;
    void* x20_1 = m1b0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        v41();
    }
    v39();
    unsigned x20_2 = m40 & 1073741847;
    m290->sub_0959db0(m298, 0);
    if (x20_2 != 23) {
        return;
    }
    m290->sub_0959db0(m298, 1);
}
}

namespace at_94b060 {
struct C_94b060;
struct C_94b060_1;
struct C_94b060_2;
struct C_94b060 {
    C_94b060_1 f_94b060(void* x1);
    char _0[0x58];
    void* m58;
};
struct C_94b060_1 {
    void sub_0020d10(void*, void*, void*);
    C_94b060_1() {}
    C_94b060_1(const C_94b060_1&);
};
struct C_94b060_2 {
    void* m0;
    void* m8;
};
C_94b060_1 C_94b060::f_94b060(void* x1) {
    void* x1_1;
    C_94b060_1 result;
    C_94b060_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x1_1 = m58;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    result.sub_0020d10(x1_1, x1, &fr0);
    cw.on = false;
    return result;
}
}

namespace at_94b0a0 {
struct C_94b0a0;
struct C_94b0a0_3;
struct C_94b0a0_1;
struct C_94b0a0_2;
struct C_94b0a0 {
    void f_94b0a0();
    char _0[0x58];
    C_94b0a0_1* m58;
};
struct C_94b0a0_3 {
};
struct C_94b0a0_1 {
    char _0[0x80];
    C_94b0a0_2* m80;
    char _88[0x1d8];
    C_94b0a0_3 m260;
};
struct C_94b0a0_2 {
    void sub_0fb68e0(void*);
};
void C_94b0a0::f_94b0a0() {
    C_94b0a0_1* x8_1 = m58;
    C_94b0a0_2* x0_1 = x8_1->m80;
    if (x0_1) {
        x0_1->sub_0fb68e0(&x8_1->m260);
        return;
    }
}
}

namespace at_94b310 {
struct C_94b310;
struct C_94b310_1;
struct C_94b310_2;
struct C_94b310 {
    C_94b310_1 f_94b310(void* x1, C_94b310_2* x2);
    char _0[0x58];
    void* m58;
    char _60[0x28];
    void* m88;
};
struct C_94b310_1 {
    void sub_09662e0(void*, void*, void*);
    C_94b310_1() {}
    C_94b310_1(const C_94b310_1&);
    void* m0;
    void* m8;
};
struct C_94b310_2 {
    void* m0;
};
LOCAL C_94b310_1 C_94b310::f_94b310(void* x1, C_94b310_2* x2) {
    C_94b310_1 result;
    if (!m88 || !x2->m0) {
        result.m0 = nullptr;
        result.m8 = nullptr;
        return result;
    }
    result.sub_09662e0(m58, x1, x2);
    return result;
}
}

}
// family 0x0941970 _ZN3per9at_9419708f_941970EPvS1_
// family 0x0941b30 _ZN3per9at_941b308C_941b308f_941b30EPNS0_10C_941b30_1E
// family 0x0942e60 _ZN3per9at_942e608C_942e608f_942e60Ev
// family 0x0943660 _ZN3per9at_9436608C_9436608f_943660Ev
// family 0x0946a30 _ZN3per9at_946a308C_946a308f_946a30Ev
// family 0x0946a60 _ZN3per9at_946a608C_946a608f_946a60Ev
// family 0x0947970 _ZN3per9at_9479708C_9479708f_947970Ev
// family 0x09479d0 _ZN3per9at_9479d08C_9479d08f_9479d0Ev
// family 0x0947c90 _ZN3per9at_947c908C_947c908f_947c90Ev
// family 0x0948190 _ZN3per9at_9481908C_9481908f_948190Ev
// family 0x09481f0 _ZN3per9at_9481f08C_9481f08f_9481f0Ev
// family 0x0948470 _ZN3per9at_9484708C_9484708f_948470Ev
// family 0x0949700 _ZN3per9at_9497008C_9497008f_949700Ev
// family 0x0949bb0 _ZN3per9at_949bb08C_949bb08f_949bb0Ej
// family 0x0949bd0 _ZN3per9at_949bd08C_949bd08f_949bd0Ej
// family 0x0949e00 _ZN3per9at_949e008C_949e008f_949e00Ev
// family 0x0949e30 _ZN3per9at_949e308C_949e308f_949e30EPNS0_10C_949e30_2E
// family 0x0949e80 _ZN3per9at_949e808C_949e808f_949e80Ev
// family 0x0949f90 _ZN3per9at_949f908C_949f908f_949f90Ev
// family 0x094a020 _ZN3per9at_94a0208C_94a0208f_94a020Ev
// family 0x094a370 _ZN3per9at_94a3708C_94a3708f_94a370Ev
// family 0x094abf0 _ZN3per9at_94abf08C_94abf08f_94abf0Ev
// family 0x094ac00 _ZN3per9at_94ac008C_94ac008f_94ac00Ev
// family 0x094ac10 _ZN3per9at_94ac108C_94ac108f_94ac10Ev
// family 0x094ac20 _ZN3per9at_94ac208C_94ac208f_94ac20Ev
// family 0x094ac30 _ZN3per9at_94ac308C_94ac308f_94ac30Ev
// family 0x094ac40 _ZN3per9at_94ac408C_94ac408f_94ac40Ev
// family 0x094acc0 _ZN3per9at_94acc08C_94acc08f_94acc0Ej
// family 0x094acd0 _ZN3per9at_94acd08C_94acd08f_94acd0Ej
// family 0x094aea0 _ZN3per9at_94aea08C_94aea08f_94aea0Ev
// family 0x094af60 _ZN3per9at_94af608C_94af608f_94af60Ev
// family 0x094b060 _ZN3per9at_94b0608C_94b0608f_94b060EPv
// family 0x094b0a0 _ZN3per9at_94b0a08C_94b0a08f_94b0a0Ev
// family 0x094b310 _ZN3per9at_94b3108C_94b3108f_94b310EPvPNS0_10C_94b310_2E
