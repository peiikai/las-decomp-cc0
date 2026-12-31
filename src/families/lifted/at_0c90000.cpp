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
namespace at_c92180 {
struct C_c92180;
struct C_c92180_1;
struct C_c92180_2;
struct C_c92180 {
    void sub_0c92220(void*);
    void f_c92180(void* x1, void* x2);
};
struct C_c92180_1 {
    void* m0;
    char _8[0x2d8];
    void* m2e0;
    void* m2e8;
    void* m2f0;
    void* m2f8;
};
struct C_c92180_2 {
    void* m0;
    unsigned long m8;
};
void sub_0943e90(unsigned, void*, void*, void*);
extern char data_16b6dbf;
extern char data_1c11128;
void C_c92180::f_c92180(void* x1, void* x2) {
    C_c92180_1* x0_2;
    C_c92180_2 fr0;
    x0_2 = (C_c92180_1*)::operator new(768);
    fr0.m0 = &data_16b6dbf;
    fr0.m8 = 12;
    {
    auto c3_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(c3_)> c3{c3_, true};
    sub_0943e90((unsigned)(unsigned long)x0_2, x1, &fr0, x2);
    c3.on = false;
    }
    x0_2->m0 = &data_1c11128;
    x0_2->m2e0 = nullptr;
    x0_2->m2e8 = nullptr;
    x0_2->m2f0 = nullptr;
    x0_2->m2f8 = nullptr;
    sub_0c92220(x0_2);
}
}

namespace at_c92e60 {
struct C_c92e60;
struct C_c92e60_1;
struct C_c92e60_2;
struct C_c92e60_3;
struct C_c92e60_4;
struct C_c92e60_5;
struct C_c92e60_6;
struct C_c92e60 {
    unsigned f_c92e60(C_c92e60_5* x1, C_c92e60_6* x2);
    void* m0;
    C_c92e60_3* m8;
};
struct C_c92e60_1 {
    unsigned char m0;
};
struct C_c92e60_2 {
    unsigned char m0;
};
struct C_c92e60_3 {
    void sub_0c91b30();
};
struct C_c92e60_4 {
    void* m0;
    C_c92e60_3* m8;
};
struct C_c92e60_5 {
    void sub_0c93010(void*);
    void sub_0c930a0(void*);
    void sub_0c93130(void*);
};
struct C_c92e60_6 {
    C_c92e60_1* m0;
    void* m8;
};
extern C_c92e60_2 data_16cec9c;
extern char data_16cecb6;
unsigned C_c92e60::f_c92e60(C_c92e60_5* x1, C_c92e60_6* x2) {
    C_c92e60_1* x10_1;
    C_c92e60_2* x11_4;
    unsigned x13_1;
    unsigned x14_1;
    void* x9_1;
    C_c92e60_3* x9_17;
    unsigned x9_19;
    unsigned x9_2;
    C_c92e60_3* x9_21;
    C_c92e60_3* x9_9;
    C_c92e60_4 fr0;
    x10_1 = x2->m0;
    if (!x10_1) {
        goto Lc92fc4;
    }
n1:;
    x9_1 = x2->m8;
    if ((unsigned long)x9_1 != 6) {
        goto Lc92f8c;
    }
n2:;
    x9_2 = x10_1->m0;
    if (x9_2 != 65) {
        goto Lc92f10;
    }
n3:;
    if (x10_1[1].m0 != 116 || x10_1[2].m0 != 116 || x10_1[3].m0 != 97 || x10_1[4].m0 != 99 || x10_1[5].m0 != 104) {
        goto Lc92fc4;
    }
n8:;
    fr0.m0 = m0;
    x9_9 = m8;
    fr0.m8 = x9_9;
    if (!x9_9) {
        goto Lc92ef4;
    }
n9:;
    ((Owner*)x9_9)->__add_shared();
Lc92ef4:;
    x1->sub_0c93010(&fr0);
Lc92f00:;
    fr0.m8->sub_0c91b30();
    x9_19 = 1;
    goto Lc92fc8;
Lc92f10:;
    if (x9_2 != 68 || x10_1[1].m0 != 101 || x10_1[2].m0 != 116 || x10_1[3].m0 != 97 || x10_1[4].m0 != 99 || x10_1[5].m0 != 104) {
        goto Lc92fc4;
    }
n15:;
    fr0.m0 = m0;
    x9_17 = m8;
    fr0.m8 = x9_17;
    if (!x9_17) {
        goto Lc92f7c;
    }
n16:;
    ((Owner*)x9_17)->__add_shared();
Lc92f7c:;
    x1->sub_0c930a0(&fr0);
    goto Lc92f00;
Lc92f8c:;
    if ((unsigned long)x9_1 != 26) {
        goto Lc92fc4;
    }
n17:;
    x11_4 = &data_16cec9c;
Lc92fa4:;
    if (x11_4 >= (__typeof__(x11_4))&data_16cecb6) {
        goto Lc92fd8;
    }
n18:;
    x13_1 = x10_1->m0;
    x10_1 = x10_1 + 1;
    x9_19 = 0;
    x14_1 = x11_4->m0;
    x11_4 = x11_4 + 1;
    if (x13_1 == x14_1) {
        goto Lc92fa4;
    }
    goto Lc92fc8;
Lc92fc4:;
    x9_19 = 0;
Lc92fc8:;
    return x9_19;
Lc92fd8:;
    fr0.m0 = m0;
    x9_21 = m8;
    fr0.m8 = x9_21;
    if (!x9_21) {
        goto Lc93000;
    }
n20:;
    ((Owner*)x9_21)->__add_shared();
Lc93000:;
    x1->sub_0c93130(&fr0);
    goto Lc92f00;
}
}

namespace at_c935d0 {
struct C_c935d0;
struct C_c935d0_1;
struct C_c935d0_2;
struct C_c935d0 {
    void f_c935d0(C_c935d0_1* x1, unsigned p2);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_c935d0_1 {
    char _0[0x60];
    void* m60;
    Owner* m68;
    C_c935d0_2* m70;
};
struct C_c935d0_2 {
    char _0[0x20];
    unsigned long m20;
};
void C_c935d0::f_c935d0(C_c935d0_1* x1, unsigned p2) {
    unsigned long t1 = x1->m70->m20;
    unsigned long t2 = (unsigned long)p2 << 5;
    unsigned long x8_3 = t1 + t2;
    if (t1 + t2 != 0) {
        void* x10_1 = x1->m60;
        Owner* x19_1 = x1->m68;
        if (x19_1) {
            x19_1->__add_shared();
            m0 = x10_1;
            m8 = x19_1;
            x19_1->__add_shared();
            m10 = x8_3;
            x19_1->__release_shared();
        } else {
            m0 = x10_1;
            m8 = nullptr;
            m10 = x8_3;
        }
    } else {
        m0 = nullptr;
        m10 = 0;
        m8 = nullptr;
    }
}
}

namespace at_c93e10 {
struct C_c93e10;
struct C_c93e10_1;
struct C_c93e10_2;
struct C_c93e10 {
    void f_c93e10();
    char _0[0xd8];
    C_c93e10_1* md8;
    Owner* me0;
};
struct C_c93e10_1 {
    void sub_0fb6b70();
    char _0[0x140];
    C_c93e10_2* m140;
};
struct C_c93e10_2 {
    void sub_0fb8e20();
};
void C_c93e10::f_c93e10() {
    Owner* x19_1;
    C_c93e10_1* x20_1;
    bool x21_1;
    C_c93e10_2* x21_2;
    x20_1 = md8;
    x19_1 = me0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x21_1 = isAlive((const void*)x20_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x19_1) {
            x19_1->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x21_1) {
        x21_2 = x20_1->m140;
        if (x21_2) {
            x20_1->m140 = nullptr;
            x21_2->sub_0fb8e20();
            ::operator delete(x21_2);
            cw.on = true;
            x20_1->sub_0fb6b70();
            cw.on = false;
        }
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_c94d90 {
struct C_c94d90;
struct C_c94d90_1;
struct C_c94d90 {
    void sub_001bdb0(void*);
    void f_c94d90(C_c94d90_1* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    void* m2b0;
    void* m2b8;
    void* m2c0;
    void* m2c8;
    void* m2d0;
    void* m2d8;
    void* m2e0;
    void* m2e8;
    void* m2f0;
    unsigned m2f8;
    float m2fc;
    unsigned m300;
    unsigned short m304;
};
struct C_c94d90_1 {
    char _0[0x40];
    unsigned m40;
};
extern char data_1c11658;
void C_c94d90::f_c94d90(C_c94d90_1* x1) {
    sub_001bdb0(x1);
    m0 = &data_1c11658;
    m2f0 = nullptr;
    m2e8 = nullptr;
    m2e0 = nullptr;
    m2d8 = nullptr;
    m2d0 = nullptr;
    m2c8 = nullptr;
    m2c0 = nullptr;
    m2b8 = nullptr;
    m2b0 = nullptr;
    m2a8 = nullptr;
    m2f8 = x1->m40;
    m2fc = -1.0f;
    m300 = 0xffff0000;
    unsigned x8_6 = ma4 | 4097;
    m304 = 0;
    ma4 = x8_6;
}
}

namespace at_c96ad0 {
struct C_c96ad0 {
    void sub_0c96b30();
    void sub_0c96f20(unsigned);
    void f_c96ad0();
    char _0[0x300];
    short m300;
    short m302;
    char _304[0x1];
    unsigned char m305;
};
void C_c96ad0::f_c96ad0() {
    sub_0c96b30();
    if (m305 != 0) {
        unsigned x8_2 = (unsigned)m300;
        if ((int)x8_2 >= (int)m302) {
            sub_0c96f20(0);
            return;
        }
        m300 = x8_2 + 1;
        return;
    }
}
}

namespace at_c97640 {
struct C_c97640;
struct C_c97640_1;
struct C_c97640_2;
struct C_c97640 {
    void f_c97640();
    char _0[0x8];
    C_c97640_1* m8;
    Owner* m10;
};
struct C_c97640_1 {
    void sub_0c976a0();
};
struct C_c97640_2 {
    void sub_0726680() noexcept;
};
LOCAL void C_c97640::f_c97640() {
    Owner* x0_1;
    C_c97640_1* x0_3;
    C_c97640_2* x19_1;
    x0_1 = m10;
    if (x0_1) {
        x19_1 = (C_c97640_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0726680();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0c976a0();
        cw.on = false;
    }
    x19_1->sub_0726680();
}
}

namespace at_c976a0 {
struct C_c976a0;
struct C_c976a0_1;
struct C_c976a0_2;
struct C_c976a0_3;
struct C_c976a0_4;
struct C_c976a0_5;
struct C_c976a0 {
    void sub_089b7e0(void*);
    void sub_0c96f20(unsigned);
    void f_c976a0();
};
struct C_c976a0_1 {
    void* m0;
    unsigned m8;
};
struct C_c976a0_2 {
    void sub_089d6e0(unsigned);
    char _0[0x8];
    Owner* m8;
    C_c976a0_1* m10;
};
struct C_c976a0_3 {
    void* m0;
    void* m8;
};
struct C_c976a0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_c976a0_5 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_089a300();
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern __attribute__((aligned(8))) C_c976a0_4 data_1cab410;
extern C_c976a0_5 data_1cab430;
void C_c976a0::f_c976a0() {
    Owner* x19_2;
    C_c976a0_1* x8_4;
    unsigned long x8_5;
    void* x9_1;
    C_c976a0_2 fr18;
    C_c976a0_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab430.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab430) != 0) {
        data_1cab410.m0 = nullptr;
        data_1cab410.m18 = nullptr;
        data_1cab410.m8 = nullptr;
        data_1cab410.m10 = nullptr;
        sub_00001c0((void*)sub_089a300, &data_1cab410, &data_1b50000);
        __cxa_guard_release(&data_1cab430);
    }
    fr18.sub_089d6e0(1);
    x8_4 = fr18.m10;
    {
    auto c01_ = [&]() INLINE {
        Owner* x20_1e = fr18.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c01_)> c01{c01_, true};
    if (x8_4) {
        x9_1 = x8_4->m0;
        x8_5 = x8_4->m8;
        fr8.m0 = x9_1;
        fr8.m8 = (void*)(unsigned long)(!x9_1 ? 0 : x8_5);
        sub_089b7e0(&fr8);
    }
    {
    auto c12_ = [&]() INLINE {
    };
    Guard<decltype(c12_)> c12{c12_, true};
    sub_0c96f20(1);
    c12.on = false;
    }
    c01.on = false;
    }
    x19_2 = fr18.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_c97920 {
struct C_c97920;
struct C_c97920_1;
struct C_c97920_2;
struct C_c97920_3;
struct C_c97920 {
    void f_c97920(C_c97920_3* x1, void* x2);
    char _0[0x8];
    C_c97920_1* m8;
    Owner* m10;
};
struct C_c97920_1 {
    void sub_0c979a0(unsigned, void*);
};
struct C_c97920_2 {
    void sub_0726680() noexcept;
};
struct C_c97920_3 {
    unsigned short m0;
};
LOCAL void C_c97920::f_c97920(C_c97920_3* x1, void* x2) {
    Owner* x0_1;
    C_c97920_1* x0_3;
    C_c97920_2* x19_1;
    unsigned x21_1;
    x0_1 = m10;
    if (x0_1) {
        x21_1 = x1->m0;
        x19_1 = (C_c97920_2*)x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x0_3 = nullptr;
    } else {
        x0_3 = m8;
    }
    auto cw_ = [&]() INLINE {
        x19_1->sub_0726680();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_3) {
        cw.on = true;
        x0_3->sub_0c979a0(x21_1, x2);
        cw.on = false;
    }
    x19_1->sub_0726680();
}
}

namespace at_c998c0 {
struct C_c998c0_2;
struct C_c998c0;
struct C_c998c0_1;
struct C_c998c0_2 {
    void sub_0c99a50(unsigned);
    void sub_0c99cf0() noexcept;
    void* m0;
};
struct C_c998c0 {
    void sub_001bdb0(unsigned);
    void sub_001da50() noexcept;
    void f_c998c0(unsigned long x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x202];
    void* m2a8;
    C_c998c0_1* m2b0;
    void* m2b8;
    Owner* m2c0;
    void* m2c8;
    Owner* m2d0;
    unsigned m2d8;
    char _2dc[0x4];
    void* m2e0;
    void* m2e8;
    Owner* m2f0;
    C_c998c0_2 m2f8;
    void* m300;
    void* m308;
    void* m310;
    float m318;
    char _31c[0x4];
    unsigned short m320;
};
struct C_c998c0_1 {
    void sub_0c99d30() noexcept;
};
extern char data_1c118e8;
extern char data_1c11a20;
extern char data_1c11a40;
void C_c998c0::f_c998c0(unsigned long x1) {
    unsigned x8_9;
    sub_001bdb0((unsigned)x1);
    m0 = &data_1c118e8;
    m2a8 = nullptr;
    m2b0 = nullptr;
    m2b8 = nullptr;
    m2c0 = nullptr;
    m2c8 = nullptr;
    m2d0 = nullptr;
    m2d8 = 0;
    m2e0 = &data_1c11a20;
    m2e8 = nullptr;
    m2f0 = nullptr;
    m2f8.m0 = nullptr;
    m300 = nullptr;
    m308 = nullptr;
    m310 = nullptr;
    m318 = 1.0f;
    auto cw_ = [&]() INLINE {
        m2f8.sub_0c99cf0();
        Owner* x21_2e = m2f0;
        if (x21_2e) {
            x21_2e->__release_shared();
        }
        Owner* x21_3e = m2d0;
        if (x21_3e) {
            x21_3e->__release_shared();
        }
        Owner* x21_4e = m2c0;
        if (x21_4e) {
            x21_4e->__release_shared();
        }
        m2b0->sub_0c99d30();
        sub_001da50();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    m2f8.sub_0c99a50(2);
    cw.on = false;
    m2e0 = &data_1c11a40;
    x8_9 = ma4 | 4096;
    m320 = 0;
    ma4 = x8_9;
}
}

namespace at_c99d90 {
struct C_c99d90 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_c99d90();
    void* m0;
};
extern char data_1c11a40;
void C_c99d90::f_c99d90() {
    m0 = &data_1c11a40;
    sub_0d8c980();
    sub_0c99e00();
}
}

namespace at_c99dc0 {
struct C_c99dc0 {
    void sub_0c99e00();
    void sub_0d8c980();
    void f_c99dc0();
    void* m0;
};
extern char data_1c11a40;
void C_c99dc0::f_c99dc0() {
    m0 = &data_1c11a40;
    sub_0d8c980();
    sub_0c99e00();
    ::operator delete(this);
}
}

namespace at_c99e00 {
struct C_c99e00_2;
struct C_c99e00;
struct C_c99e00_1;
struct C_c99e00_2 {
    void sub_0c99cf0();
};
struct C_c99e00 {
    void f_c99e00();
    void* m0;
    char _8[0x8];
    C_c99e00_1* m10;
    C_c99e00_2 m18;
};
struct C_c99e00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern char data_1c11a20;
void C_c99e00::f_c99e00() {
    m0 = &data_1c11a20;
    m18.sub_0c99cf0();
    C_c99e00_1* x19_2 = m10;
    if (!x19_2 || __atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
}
}

namespace at_c99e70 {
struct C_c99e70_0;
struct C_c99e70_1;
struct C_c99e70_0 {
    C_c99e70_0* m0;
    char _8[0x10];
    void* m18;
    void* m20;
};
struct C_c99e70_1 {
    C_c99e70_0* m0;
    char _8[0x10];
    void* m18;
    void* m20;
};
void f_c99e70(C_c99e70_1* x0) {
    C_c99e70_0* x20_2;
    if (x0) {
        C_c99e70_0* x19_1 = x0->m0;
        void* x0_1 = x0->m18;
        if (x0_1) {
            x0->m20 = x0_1;
            ::operator delete(x0_1);
        }
        ::operator delete(x0);
        if (x19_1) {
            do {
                x20_2 = x19_1->m0;
                void* x0_3 = x19_1->m18;
                if (x0_3) {
                    x19_1->m20 = x0_3;
                    ::operator delete(x0_3);
                }
                ::operator delete(x19_1);
                x19_1 = x20_2;
            } while (x20_2);
        }
    }
}
}

namespace at_c99f10 {
struct C_c99f10_2;
struct C_c99f10;
struct C_c99f10_1;
struct C_c99f10_2 {
    void sub_0c99e00();
    void sub_0d8c980();
    void* m0;
};
struct C_c99f10 {
    void sub_001da50();
    void f_c99f10();
    void* m0;
    char _8[0x2a8];
    C_c99f10_1* m2b0;
    char _2b8[0x8];
    Owner* m2c0;
    char _2c8[0x8];
    Owner* m2d0;
    char _2d8[0x8];
    C_c99f10_2 m2e0;
};
struct C_c99f10_1 {
    void sub_0c99d30();
};
extern char data_1c118e8;
extern char data_1c11a40;
void C_c99f10::f_c99f10() {
    m0 = &data_1c118e8;
    m2e0.m0 = &data_1c11a40;
    m2e0.sub_0d8c980();
    m2e0.sub_0c99e00();
    Owner* x20_2 = m2d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2c0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m2b0->sub_0c99d30();
    sub_001da50();
}
}

namespace at_c99ff0 {
struct C_c99ff0_2;
struct C_c99ff0;
struct C_c99ff0_1;
struct C_c99ff0_2 {
    void sub_0c99e00();
    void sub_0d8c980();
    void* m0;
};
struct C_c99ff0 {
    void sub_001da50();
    void f_c99ff0();
    void* m0;
    char _8[0x2a8];
    C_c99ff0_1* m2b0;
    char _2b8[0x8];
    Owner* m2c0;
    char _2c8[0x8];
    Owner* m2d0;
    char _2d8[0x8];
    C_c99ff0_2 m2e0;
};
struct C_c99ff0_1 {
    void sub_0c99d30();
};
extern char data_1c118e8;
extern char data_1c11a40;
void C_c99ff0::f_c99ff0() {
    m0 = &data_1c118e8;
    m2e0.m0 = &data_1c11a40;
    m2e0.sub_0d8c980();
    m2e0.sub_0c99e00();
    Owner* x20_2 = m2d0;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x20_3 = m2c0;
    if (x20_3) {
        x20_3->__release_shared();
    }
    m2b0->sub_0c99d30();
    sub_001da50();
    ::operator delete(this);
}
}

namespace at_c9aa40 {
struct C_c9aa40;
struct C_c9aa40_1;
struct C_c9aa40 {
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
    void f_c9aa40();
    char _8[0x2c0];
    C_c9aa40_1* m2c8;
    void* m2d0;
    char _2d8[0x48];
    unsigned char m320;
};
struct C_c9aa40_1 {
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
void C_c9aa40::f_c9aa40() {
    if (m320 == 0) {
        C_c9aa40_1* x8_3 = m2c8;
        void* x20_1 = m2d0;
        if (isAlive(Copy((const void*)x8_3, (Owner*)x20_1))) {
            C_c9aa40_1* x0_2 = m2c8;
            x0_2->v21(1);
        }
    }
    v32();
}
}

namespace at_c9ab10 {
struct C_c9ab10;
struct C_c9ab10_1;
struct C_c9ab10 {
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
    void f_c9ab10();
    char _8[0x2c0];
    C_c9ab10_1* m2c8;
    void* m2d0;
};
struct C_c9ab10_1 {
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
void C_c9ab10::f_c9ab10() {
    C_c9ab10_1* x8_1 = m2c8;
    void* x20_1 = m2d0;
    if (isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        C_c9ab10_1* x0_1 = m2c8;
        x0_1->v21(0);
    }
    v31();
}
}

namespace at_c9ca80 {
struct C_c9ca80;
struct C_c9ca80_1;
struct C_c9ca80_2;
struct C_c9ca80 {
    void sub_0943e90(void*, void*, void*);
    void f_c9ca80(void* x1);
    void* m0;
};
struct C_c9ca80_1 {
    void* m0;
    unsigned long m8;
};
struct C_c9ca80_2 {
    void* m0;
    void* m8;
};
extern char data_16c2b4b;
extern char data_1c11b28;
void C_c9ca80::f_c9ca80(void* x1) {
    C_c9ca80_1 fr10;
    C_c9ca80_2 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr10.m0 = &data_16c2b4b;
    fr10.m8 = 14;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_0943e90(x1, &fr10, &fr0);
    cw.on = false;
    m0 = &data_1c11b28;
}
}

namespace at_c9cea0 {
struct C_c9cea0_0;
struct C_c9cea0_1;
struct C_c9cea0_2;
struct C_c9cea0_3;
struct C_c9cea0_4;
struct C_c9cea0_5;
struct C_c9cea0_6;
struct C_c9cea0_7;
struct C_c9cea0_8;
struct C_c9cea0_10;
struct C_c9cea0_9;
struct C_c9cea0_0 {
    void sub_0c99690() noexcept;
};
struct C_c9cea0_1 {
    void sub_0c99690() noexcept;
};
struct C_c9cea0_2 {
    char _0[0x2d8];
    unsigned m2d8;
};
struct C_c9cea0_3 {
    C_c9cea0_3() {}
    C_c9cea0_3(const C_c9cea0_3&);
    C_c9cea0_2* m0;
    C_c9cea0_0* m8;
};
struct C_c9cea0_4 {
    void sub_0c9d0c0(void*);
    void sub_0c9e1d0(void*, void*, void*);
    C_c9cea0_2* m0;
    C_c9cea0_0* m8;
};
struct C_c9cea0_5 {
    void sub_0c9d0c0(void*);
    char _0[0x8];
    C_c9cea0_8* m8;
};
struct C_c9cea0_6 {
    void* m0;
    void* m8;
};
struct C_c9cea0_7 {
    void sub_0c9d0c0(void*);
    C_c9cea0_9* m0;
    C_c9cea0_1* m8;
};
struct C_c9cea0_8 {
    void sub_0c99690() noexcept;
};
struct C_c9cea0_10 {
};
struct C_c9cea0_9 {
    char _0[0x2d8];
    C_c9cea0_10 m2d8;
};
C_c9cea0_3 f_c9cea0(void* x0) {
    C_c9cea0_0* x0_2;
    C_c9cea0_1* x0_6;
    C_c9cea0_2* x8_1;
    C_c9cea0_2* x8_3;
    C_c9cea0_0* x9_3;
    C_c9cea0_3 result;
    C_c9cea0_4 fr30;
    C_c9cea0_5 fr20;
    C_c9cea0_6 fr10;
    C_c9cea0_7 fr0;
    fr30.sub_0c9d0c0(x0);
    x8_1 = fr30.m0;
    x0_2 = fr30.m8;
    x8_1->m2d8 = (unsigned)(x8_1->m2d8 & 0xffffffffffffffc0ul | 11);
    x0_2->sub_0c99690();
    fr20.sub_0c9d0c0(x0);
    fr10.m0 = nullptr;
    fr10.m8 = nullptr;
    {
    auto c8_ = [&]() INLINE {
        fr20.m8->sub_0c99690();
    };
    Guard<decltype(c8_)> c8{c8_, true};
    fr0.sub_0c9d0c0(x0);
    c8.on = false;
    }
    {
    auto c9_ = [&]() INLINE {
        fr0.m8->sub_0c99690();
        fr20.m8->sub_0c99690();
    };
    Guard<decltype(c9_)> c9{c9_, true};
    fr30.sub_0c9e1d0(&fr20, &fr10, &fr0.m0->m2d8);
    c9.on = false;
    }
    x8_3 = fr30.m0;
    x9_3 = fr30.m8;
    x0_6 = fr0.m8;
    fr30.m0 = nullptr;
    fr30.m8 = nullptr;
    result.m0 = x8_3;
    result.m8 = x9_3;
    x0_6->sub_0c99690();
    fr20.m8->sub_0c99690();
    return result;
}
}

namespace at_c9cf60 {
struct C_c9cf60_0;
struct C_c9cf60_1;
struct C_c9cf60_0 {
    C_c9cf60_0() {}
    C_c9cf60_0(const C_c9cf60_0&);
    void* m0;
    Owner* m8;
};
struct C_c9cf60_1 {
    void* m0;
    Owner* m8;
};
void sub_094f220();
void lib_placed_sub_094f220(void*, void*, void*) __asm__("placed:sub_094f220");
C_c9cf60_0 f_c9cf60(void* x0, void* x1) {
    C_c9cf60_0 result;
    C_c9cf60_1 fr0;
    new (&fr0) Ret(((Ret (*)(unsigned long, unsigned long))sub_094f220)((unsigned long)x0, (unsigned long)x1));
    void* x8_2 = fr0.m0;
    Owner* x20_1 = fr0.m8;
    if (isAlive(Copy((const void*)x8_2, (Owner*)x20_1))) {
        void* x8_5 = fr0.m0;
        Owner* x9_3 = fr0.m8;
        fr0.m0 = nullptr;
        fr0.m8 = nullptr;
        result.m0 = x8_5;
        result.m8 = x9_3;
    } else {
        Owner* x20_2 = fr0.m8;
        result.m0 = nullptr;
        result.m8 = nullptr;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    return result;
}
}

namespace at_c9dc30 {
struct C_c9dc30;
struct C_c9dc30_1;
struct C_c9dc30_2;
struct C_c9dc30_3;
struct C_c9dc30 {
    void f_c9dc30();
    char _0[0x250];
    C_c9dc30_2* m250;
    char _258[0x60];
    C_c9dc30_3* m2b8;
    char _2c0[0x8];
    C_c9dc30_1* m2c8;
    char _2d0[0x51];
    unsigned char m321;
};
struct C_c9dc30_1 {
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
struct C_c9dc30_2 {
    unsigned sub_0023490(void*);
};
struct C_c9dc30_3 {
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
void C_c9dc30::f_c9dc30() {
    if (m250->sub_0023490(nullptr) >> 0 & 1) {
        return;
    }
    C_c9dc30_1* x0_3 = m2c8;
    m321 = 1;
    x0_3->v21(0);
    m2b8->v21(0);
}
}

namespace at_c9dde0 {
struct C_c9dde0;
struct C_c9dde0_2;
struct C_c9dde0_1;
struct C_c9dde0 {
    void f_c9dde0();
    char _0[0x10];
    Owner* m10;
};
struct C_c9dde0_2 {
};
struct C_c9dde0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void sub_0c99690();
    C_c9dde0_2 m8;
};
void* lib___atomic_fetch_add(void*) __asm__("__atomic_fetch_add");
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
LOCAL void C_c9dde0::f_c9dde0() {
    C_c9dde0_1* x19_1;
    Owner* x0_1 = m10;
    if (x0_1) {
        C_c9dde0_1* x0_2 = (C_c9dde0_1*)x0_1->lock();
        x19_1 = x0_2;
        if (x0_2) {
            void* x8_1 = &x19_1->m8;
            __atomic_fetch_add((unsigned long*)x8_1, 1, __ATOMIC_RELAXED);
            if (!__atomic_fetch_sub((unsigned long*)x8_1, 1, __ATOMIC_ACQ_REL)) {
                x19_1->v2();
                ((Owner*)x19_1)->__release_weak();
            }
        }
    } else {
        x19_1 = nullptr;
    }
    x19_1->sub_0c99690();
}
}

namespace at_c9e080 {
struct C_c9e080_0 {
    unsigned long sub_0c9e0a0(void*);
};
unsigned long f_c9e080(void* x0, C_c9e080_0* x1, void* x2) {
    return x1->sub_0c9e0a0(x2) & 65535;
}
}

namespace at_c9e600 {
struct C_c9e600_3;
struct C_c9e600_1;
struct C_c9e600;
struct C_c9e600_2;
struct C_c9e600_3 {
    void sub_0c99e00();
    void sub_0d8c980();
    void* m0;
};
struct C_c9e600_1 {
    void sub_001da50();
    void* m0;
};
struct C_c9e600 {
    void f_c9e600();
    void* m0;
    char _8[0x18];
    C_c9e600_1 m20;
    char _28[0x2a8];
    C_c9e600_2* m2d0;
    char _2d8[0x8];
    Owner* m2e0;
    char _2e8[0x8];
    Owner* m2f0;
    char _2f8[0x8];
    C_c9e600_3 m300;
};
struct C_c9e600_2 {
    void sub_0c99d30();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1c118b0;
extern char data_1c118e8;
extern char data_1c11a40;
void C_c9e600::f_c9e600() {
    m0 = &data_1c118b0;
    m20.m0 = &data_1c118e8;
    m300.m0 = &data_1c11a40;
    m300.sub_0d8c980();
    m300.sub_0c99e00();
    Owner* x21_2 = m2f0;
    if (x21_2) {
        x21_2->__release_shared();
    }
    Owner* x21_3 = m2e0;
    if (x21_3) {
        x21_3->__release_shared();
    }
    m2d0->sub_0c99d30();
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_c9e700 {
struct C_c9e700_3;
struct C_c9e700_1;
struct C_c9e700;
struct C_c9e700_2;
struct C_c9e700_3 {
    void sub_0c99e00();
    void sub_0d8c980();
    void* m0;
};
struct C_c9e700_1 {
    void sub_001da50();
    void* m0;
};
struct C_c9e700 {
    void f_c9e700();
    void* m0;
    char _8[0x18];
    C_c9e700_1 m20;
    char _28[0x2a8];
    C_c9e700_2* m2d0;
    char _2d8[0x8];
    Owner* m2e0;
    char _2e8[0x8];
    Owner* m2f0;
    char _2f8[0x8];
    C_c9e700_3 m300;
};
struct C_c9e700_2 {
    void sub_0c99d30();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
void lib_operator_delete(void*) __asm__("operator delete");
extern char data_1c118b0;
extern char data_1c118e8;
extern char data_1c11a40;
void C_c9e700::f_c9e700() {
    m0 = &data_1c118b0;
    m20.m0 = &data_1c118e8;
    m300.m0 = &data_1c11a40;
    m300.sub_0d8c980();
    m300.sub_0c99e00();
    Owner* x21_2 = m2f0;
    if (x21_2) {
        x21_2->__release_shared();
    }
    Owner* x21_3 = m2e0;
    if (x21_3) {
        x21_3->__release_shared();
    }
    m2d0->sub_0c99d30();
    m20.sub_001da50();
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_c9fc20 {
struct C_c9fc20_1;
struct C_c9fc20;
struct C_c9fc20_1 {
    void sub_002c060(unsigned);
};
struct C_c9fc20 {
    void sub_001de40() noexcept;
    void f_c9fc20() noexcept;
    char _0[0x260];
    C_c9fc20_1 m260;
    char _261[0x47];
    void* m2a8;
    Owner* m2b0;
    void* m2b8;
    Owner* m2c0;
    char _2c8[0x34];
    unsigned char m2fc;
};
void C_c9fc20::f_c9fc20() noexcept {
    m260.sub_002c060(m2fc);
    Owner* x20_1 = m2b0;
    m2a8 = nullptr;
    m2b0 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2c0;
    m2b8 = nullptr;
    m2c0 = nullptr;
    if (x20_2) {
        x20_2->__release_shared();
    }
    sub_001de40();
}
}

namespace at_c9ffe0 {
struct C_c9ffe0 {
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
    void sub_0ca0020(unsigned);
    void f_c9ffe0();
    char _8[0x9a];
    unsigned char ma2;
};
void C_c9ffe0::f_c9ffe0() {
    if (ma2 >> 4 & 1) {
        v19();
    }
    sub_0ca0020(1);
}
}

}
// family 0x0c92180 _ZN3per9at_c921808C_c921808f_c92180EPvS2_
// family 0x0c92e60 _ZN3per9at_c92e608C_c92e608f_c92e60EPNS0_10C_c92e60_5EPNS0_10C_c92e60_6E
// family 0x0c935d0 _ZN3per9at_c935d08C_c935d08f_c935d0EPNS0_10C_c935d0_1Ej
// family 0x0c93e10 _ZN3per9at_c93e108C_c93e108f_c93e10Ev
// family 0x0c94d90 _ZN3per9at_c94d908C_c94d908f_c94d90EPNS0_10C_c94d90_1E
// family 0x0c96ad0 _ZN3per9at_c96ad08C_c96ad08f_c96ad0Ev
// family 0x0c97640 _ZN3per9at_c976408C_c976408f_c97640Ev
// family 0x0c976a0 _ZN3per9at_c976a08C_c976a08f_c976a0Ev
// family 0x0c97920 _ZN3per9at_c979208C_c979208f_c97920EPNS0_10C_c97920_3EPv
// family 0x0c998c0 _ZN3per9at_c998c08C_c998c08f_c998c0Em
// family 0x0c99d90 _ZN3per9at_c99d908C_c99d908f_c99d90Ev
// family 0x0c99dc0 _ZN3per9at_c99dc08C_c99dc08f_c99dc0Ev
// family 0x0c99e00 _ZN3per9at_c99e008C_c99e008f_c99e00Ev
// family 0x0c99e70 _ZN3per9at_c99e708f_c99e70EPNS0_10C_c99e70_1E
// family 0x0c99f10 _ZN3per9at_c99f108C_c99f108f_c99f10Ev
// family 0x0c99ff0 _ZN3per9at_c99ff08C_c99ff08f_c99ff0Ev
// family 0x0c9aa40 _ZN3per9at_c9aa408C_c9aa408f_c9aa40Ev
// family 0x0c9ab10 _ZN3per9at_c9ab108C_c9ab108f_c9ab10Ev
// family 0x0c9ca80 _ZN3per9at_c9ca808C_c9ca808f_c9ca80EPv
// family 0x0c9cea0 _ZN3per9at_c9cea08f_c9cea0EPv
// family 0x0c9cf60 _ZN3per9at_c9cf608f_c9cf60EPvS1_
// family 0x0c9dc30 _ZN3per9at_c9dc308C_c9dc308f_c9dc30Ev
// family 0x0c9dde0 _ZN3per9at_c9dde08C_c9dde08f_c9dde0Ev
// family 0x0c9e080 _ZN3per9at_c9e0808f_c9e080EPvPNS0_10C_c9e080_0ES1_
// family 0x0c9e600 _ZN3per9at_c9e6008C_c9e6008f_c9e600Ev
// family 0x0c9e700 _ZN3per9at_c9e7008C_c9e7008f_c9e700Ev
// family 0x0c9fc20 _ZN3per9at_c9fc208C_c9fc208f_c9fc20Ev
// family 0x0c9ffe0 _ZN3per9at_c9ffe08C_c9ffe08f_c9ffe0Ev
