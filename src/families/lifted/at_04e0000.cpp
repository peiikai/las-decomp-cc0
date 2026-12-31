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
#include "actor/random.h"

namespace per {
namespace at_4e01f0 {
struct C_4e01f0;
struct C_4e01f0_1;
struct C_4e01f0_2;
struct C_4e01f0_3;
struct C_4e01f0_4;
struct C_4e01f0_5;
struct C_4e01f0_6;
struct C_4e01f0_7;
struct C_4e01f0_8;
struct C_4e01f0_9;
struct C_4e01f0 {
    bool f_4e01f0(C_4e01f0_8* x1);
    char _0[0x8];
    C_4e01f0_2* m8;
};
struct C_4e01f0_1 {
    V4 m0;
};
struct C_4e01f0_2 {
    char _0[0x80];
    C_4e01f0_6* m80;
    char _88[0x16b8];
    C_4e01f0_9* m1740;
};
struct C_4e01f0_3 {
    void* m0;
    unsigned m8;
};
struct C_4e01f0_4 {
    char _0[0x4b8];
    C_4e01f0_5* m4b8;
    Owner* m4c0;
};
struct C_4e01f0_5 {
    char _0[0x80];
    C_4e01f0_7* m80;
};
struct C_4e01f0_6 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4e01f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_4e01f0_7 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_4e01f0_1 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_4e01f0_8 {
    C_4e01f0_3* m0;
};
struct C_4e01f0_9 {
    bool sub_007da00(void*);
    Pair sub_04dfda0(V4, V4);
};
void sub_0007370();
void sub_001bcf0();
extern C_4e01f0_1 data_1cc6e10;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
bool C_4e01f0::f_4e01f0(C_4e01f0_8* x1) {
    bool x19_2;
    C_4e01f0_1* x8_5;
    C_4e01f0_1* x8_7;
    C_4e01f0_2* x22_1 = m8;
    C_4e01f0_3* x19_1 = x1->m0;
    C_4e01f0_4* x20_1 = (C_4e01f0_4*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    C_4e01f0_5* x23_1 = x20_1->m4b8;
    Owner* x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    bool x21_2 = isAlive((const void*)x23_1);
    if (x20_2) {
        x20_2->__release_shared();
    }
    if (!x21_2) {
        x19_2 = 0;
    } else {
        C_4e01f0_6* x21_3 = x22_1->m80;
        if (x21_3) {
            if (x21_3->me0 != 0) {
                [&]() INLINE noexcept { x21_3->sub_0fb63e0(); }();
            }
            x8_5 = &x21_3->mb0;
        } else {
            x8_5 = &data_1cc6e10;
        }
        V4 q0_1 = x8_5->m0;
        C_4e01f0_7* x21_4 = x23_1->m80;
        if (x21_4) {
            if (x21_4->me0 != 0) {
                [&]() INLINE noexcept { x21_4->sub_0fb63e0(); }();
                q0_1 = q0_1;
            }
            x8_7 = &x21_4->mb0;
        } else {
            x8_7 = &data_1cc6e10;
        }
        V4 q1_1 = x8_7->m0;
        Pair pr2 = x22_1->m1740->sub_04dfda0(q0_1, q1_1);
        x19_1->m0 = (void*)pairA(pr2);
        x19_1->m8 = (unsigned)pairB(pr2);
        x19_2 = x22_1->m1740->sub_007da00(x19_1);
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_4e0d40 {
struct C_4e0d40_1;
struct C_4e0d40;
struct C_4e0d40_1 {
};
struct C_4e0d40 {
    void sub_04de1c0();
    void f_4e0d40();
    char _0[0x13f0];
    C_4e0d40_1 m13f0;
    char _13f1[0xb];
    unsigned m13fc;
};
void C_4e0d40::f_4e0d40() {
    timerStart(&m13f0, m13fc);
    m13fc = 0xffffffff;
    sub_04de1c0();
}
}

namespace at_4e0d80 {
struct C_4e0d80_1;
struct C_4e0d80;
struct C_4e0d80_1 {
    void sub_04d4f60(unsigned);
};
struct C_4e0d80 {
    void f_4e0d80();
    char _0[0xff0];
    C_4e0d80_1 mff0;
    char _ff1[0x403];
    short m13f4;
    short m13f6;
    char _13f8[0x1];
    unsigned char m13f9;
};
void C_4e0d80::f_4e0d80() {
    unsigned x8_1 = (unsigned)m13f6;
    if (!(x8_1 >> 31 & 1) && (int)m13f4 >= (int)x8_1) {
        mff0.sub_04d4f60(m13f9);
        m13f9 = 11;
    }
}
}

namespace at_4e0e70 {
struct C_4e0e70_2;
struct C_4e0e70;
struct C_4e0e70_1;
struct C_4e0e70_3;
struct C_4e0e70_2 {
    void sub_04d4f60(unsigned);
};
struct C_4e0e70 {
    V4 sub_04deba0();
    void f_4e0e70();
    char _0[0xff0];
    C_4e0e70_2 mff0;
    char _ff1[0x403];
    short m13f4;
    short m13f6;
    unsigned char m13f8;
    char _13f9[0x307];
    C_4e0e70_3* m1700;
};
struct C_4e0e70_1 {
    V4 m0;
};
struct C_4e0e70_3 {
    void sub_0fb6e00(void*);
};
void C_4e0e70::f_4e0e70() {
    C_4e0e70_1 fr0;
    unsigned x8_1 = (unsigned)m13f6;
    if (!(x8_1 >> 31 & 1) && (int)m13f4 >= (int)x8_1) {
        if (m13f8 >= 2) {
            fr0.m0 = sub_04deba0();
            m1700->sub_0fb6e00(&fr0);
            if (m13f8 == 2) {
                m13f8 = 3;
            }
        }
        mff0.sub_04d4f60(2);
    }
}
}

namespace at_4e0f00 {
struct C_4e0f00;
struct C_4e0f00_1;
struct C_4e0f00 {
    void f_4e0f00();
    char _0[0x15e0];
    C_4e0f00_1* m15e0;
};
struct C_4e0f00_1 {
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
    virtual void v16(unsigned);
};
void C_4e0f00::f_4e0f00() {
    m15e0->v16(1);
}
}

namespace at_4e0f20 {
struct C_4e0f20;
struct C_4e0f20_1;
struct C_4e0f20 {
    void sub_04de220(unsigned);
    void f_4e0f20();
    char _0[0x13f0];
    unsigned long m13f0;
    char _13f8[0x1f8];
    C_4e0f20_1* m15f0;
};
struct C_4e0f20_1 {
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
void C_4e0f20::f_4e0f20() {
    m13f0 = 0x1e00003d088889ul;
    sub_04de220(3);
    m15f0->v21(0);
}
}

namespace at_4e10a0 {
struct C_4e10a0 {
    void sub_04de220(unsigned);
    void f_4e10a0();
};
void C_4e10a0::f_4e10a0() {
    sub_04de220(5);
}
}

namespace at_4e10b0 {
struct C_4e10b0_1;
struct C_4e10b0;
struct C_4e10b0_2;
struct C_4e10b0_1 {
    void sub_04d4f60(unsigned);
};
struct C_4e10b0 {
    void sub_04de0c0(unsigned);
    void f_4e10b0();
    char _0[0xff0];
    C_4e10b0_1 mff0;
    char _ff1[0x408];
    unsigned char m13f9;
    char _13fa[0x1f6];
    C_4e10b0_2* m15f0;
};
struct C_4e10b0_2 {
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
void C_4e10b0::f_4e10b0() {
    if (m15f0->v23(0) >> 0 & 1) {
        sub_04de0c0(1);
        mff0.sub_04d4f60(m13f9);
        m13f9 = 11;
    }
}
}

namespace at_4e1110 {
struct C_4e1110 {
    void sub_04de220(unsigned);
    void f_4e1110();
};
void C_4e1110::f_4e1110() {
    sub_04de220(6);
}
}

namespace at_4e1120 {
struct C_4e1120_1;
struct C_4e1120;
struct C_4e1120_2;
struct C_4e1120_1 {
    void sub_04d4f60(unsigned);
};
struct C_4e1120 {
    void f_4e1120();
    char _0[0xff0];
    C_4e1120_1 mff0;
    char _ff1[0x407];
    unsigned char m13f8;
    unsigned char m13f9;
    char _13fa[0x2];
    unsigned m13fc;
    char _1400[0x1f0];
    C_4e1120_2* m15f0;
};
struct C_4e1120_2 {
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
void C_4e1120::f_4e1120() {
    if (m15f0->v23(0) >> 0 & 1) {
        unsigned long x8_4 = m13f8;
        m13f9 = (x8_4 < 4 ? 101058049 >> (unsigned)(x8_4 << 3) : 0);
        m13fc = 60;
        mff0.sub_04d4f60(1);
        return;
    }
}
}

namespace at_4e11a0 {
struct C_4e11a0;
struct C_4e11a0_1;
struct C_4e11a0_2;
struct C_4e11a0_3;
struct C_4e11a0 {
    void sub_04de0c0(unsigned);
    void sub_04de220(unsigned);
    void f_4e11a0();
    char _0[0x1740];
    C_4e11a0_1* m1740;
};
struct C_4e11a0_1 {
    char _0[0x2c0];
    C_4e11a0_2* m2c0;
    C_4e11a0_2* m2c8;
    char _2d0[0x40];
    C_4e11a0_3* m310;
    void* m318;
};
struct C_4e11a0_2 {
    char _0[0x28];
    unsigned char m28;
    char _29[0x7];
};
struct C_4e11a0_3 {
    void sub_007d4d0(void*);
};
void C_4e11a0::f_4e11a0() {
    sub_04de220(7);
    C_4e11a0_1* x8_1 = m1740;
    x8_1->m310->sub_007d4d0(x8_1->m318);
    C_4e11a0_1* x9_1 = m1740;
    C_4e11a0_2* x8_2 = x9_1->m2c0;
    C_4e11a0_2* x9_2 = x9_1->m2c8;
    if ((void*)x8_2 != (void*)x9_2) {
        do {
            x8_2->m28 = 0;
            x8_2 = x8_2 + 1;
        } while ((void*)x9_2 != (void*)x8_2);
    }
    sub_04de0c0(0);
}
}

namespace at_4e1960 {
struct C_4e1960;
struct C_4e1960_1;
struct C_4e1960 {
    void f_4e1960();
    char _0[0x13f0];
    unsigned long m13f0;
    unsigned char m13f8;
    char _13f9[0x1f7];
    C_4e1960_1* m15f0;
};
struct C_4e1960_1 {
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
void C_4e1960::f_4e1960() {
    m13f0 = 0x1000003d800000ul;
    m15f0->v21(1);
    m13f8 = 2;
}
}

namespace at_4e19b0 {
struct C_4e19b0_5;
struct C_4e19b0;
struct C_4e19b0_1;
struct C_4e19b0_2;
struct C_4e19b0_3;
struct C_4e19b0_4;
struct C_4e19b0_6;
struct C_4e19b0_5 {
    void sub_04d4f60(unsigned);
};
struct C_4e19b0 {
    void sub_04de220(unsigned);
    void f_4e19b0();
    char _0[0xff0];
    C_4e19b0_5 mff0;
    char _ff1[0x403];
    short m13f4;
    short m13f6;
    char _13f8[0x1f8];
    C_4e19b0_1* m15f0;
    char _15f8[0x148];
    C_4e19b0_4* m1740;
};
struct C_4e19b0_1 {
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
    virtual unsigned v20();
    virtual void v21(unsigned);
    virtual void v22();
    virtual unsigned v23(unsigned);
};
struct C_4e19b0_2 {
    char _0[0x4b8];
    C_4e19b0_3* m4b8;
    Owner* m4c0;
};
struct C_4e19b0_3 {
    bool sub_0d580e0(unsigned);
};
struct C_4e19b0_4 {
    char _0[0x310];
    C_4e19b0_6* m310;
    void* m318;
};
struct C_4e19b0_6 {
    unsigned sub_007d5b0(void*);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_4e19b0::f_4e19b0() {
    C_4e19b0_1* x0_1;
    bool x0_11;
    C_4e19b0_1* x0_4;
    C_4e19b0_1* x0_5;
    C_4e19b0_2* x20_1;
    Owner* x20_2;
    C_4e19b0_3* x21_2;
    bool x22_1;
    C_4e19b0_4* x8_8;
    x0_1 = m15f0;
    if (x0_1->v20() >> 0 & 1) {
        if ((int)m13f4 >= (int)m13f6) {
            sub_04de220(11);
            x0_4 = m15f0;
            x0_4->v21(0);
        }
    } else {
        x0_5 = m15f0;
        if (x0_5->v23(0) >> 0 & 1) {
            x8_8 = m1740;
            if (x8_8->m310->sub_007d5b0(x8_8->m318) >> 0 & 1) {
                mff0.sub_04d4f60(5);
            }
        }
    }
    x20_1 = (C_4e19b0_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
    x21_2 = x20_1->m4b8;
    x20_2 = x20_1->m4c0;
    if (x20_2) {
        x20_2->__add_shared();
        x20_2->__add_shared();
    }
    x22_1 = isAlive((const void*)x21_2);
    if (x20_2) {
        x20_2->__release_shared();
    }
    auto cw_ = [&]() INLINE {
        if (x20_2) {
            x20_2->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x22_1) {
        cw.on = true;
        x0_11 = x21_2->sub_0d580e0(1);
        cw.on = false;
        if (!x0_11) {
            mff0.sub_04d4f60(5);
        }
    }
    if (x20_2) {
        x20_2->__release_shared();
    }
}
}

namespace at_4e1c10 {
struct C_4e1c10_2;
struct C_4e1c10;
struct C_4e1c10_1;
struct C_4e1c10_3;
struct C_4e1c10_2 {
    void sub_04d4f60(unsigned);
};
struct C_4e1c10 {
    void f_4e1c10();
    char _0[0xff0];
    C_4e1c10_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x742];
    C_4e1c10_1* m1740;
};
struct C_4e1c10_1 {
    char _0[0x2e0];
    C_4e1c10_3* m2e0;
    void* m2e8;
};
struct C_4e1c10_3 {
    void sub_007cc50(void*);
};
void C_4e1c10::f_4e1c10() {
    if (mffd == 6) {
        mff0.sub_04d4f60(6);
    }
    C_4e1c10_1* x8_2 = m1740;
    x8_2->m2e0->sub_007cc50(x8_2->m2e8);
}
}

namespace at_4e1c50 {
struct C_4e1c50_2;
struct C_4e1c50;
struct C_4e1c50_1;
struct C_4e1c50_3;
struct C_4e1c50_2 {
    void sub_04ddb80(unsigned);
};
struct C_4e1c50 {
    void f_4e1c50();
    char _0[0x12b0];
    C_4e1c50_2 m12b0;
    char _12b1[0x48f];
    C_4e1c50_1* m1740;
};
struct C_4e1c50_1 {
    char _0[0x2e0];
    C_4e1c50_3* m2e0;
    void* m2e8;
};
struct C_4e1c50_3 {
    unsigned sub_007d000(void*);
};
void C_4e1c50::f_4e1c50() {
    C_4e1c50_1* x8_1 = m1740;
    if (x8_1->m2e0->sub_007d000(x8_1->m2e8) >> 0 & 1) {
        m12b0.sub_04ddb80(2);
        return;
    }
}
}

namespace at_4e1ca0 {
struct C_4e1ca0_2;
struct C_4e1ca0;
struct C_4e1ca0_1;
struct C_4e1ca0_3;
struct C_4e1ca0_2 {
    void sub_04d4f60(unsigned);
};
struct C_4e1ca0 {
    void f_4e1ca0();
    char _0[0xff0];
    C_4e1ca0_2 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x742];
    C_4e1ca0_1* m1740;
};
struct C_4e1ca0_1 {
    char _0[0x2f8];
    C_4e1ca0_3* m2f8;
    void* m300;
};
struct C_4e1ca0_3 {
    void sub_007cd40(void*);
};
void C_4e1ca0::f_4e1ca0() {
    if (mffd == 6) {
        mff0.sub_04d4f60(6);
    }
    C_4e1ca0_1* x8_2 = m1740;
    x8_2->m2f8->sub_007cd40(x8_2->m300);
}
}

namespace at_4e1ce0 {
struct C_4e1ce0_2;
struct C_4e1ce0;
struct C_4e1ce0_1;
struct C_4e1ce0_3;
struct C_4e1ce0_2 {
    void sub_04ddb80(unsigned);
};
struct C_4e1ce0 {
    void f_4e1ce0();
    char _0[0x12b0];
    C_4e1ce0_2 m12b0;
    char _12b1[0x48f];
    C_4e1ce0_1* m1740;
};
struct C_4e1ce0_1 {
    char _0[0x2f8];
    C_4e1ce0_3* m2f8;
    void* m300;
};
struct C_4e1ce0_3 {
    unsigned sub_007d130(void*);
};
void C_4e1ce0::f_4e1ce0() {
    C_4e1ce0_1* x8_1 = m1740;
    if (x8_1->m2f8->sub_007d130(x8_1->m300) >> 0 & 1) {
        m12b0.sub_04ddb80(3);
        return;
    }
}
}

namespace at_4e1d30 {
struct C_4e1d30_1;
struct C_4e1d30;
struct C_4e1d30_1 {
    void sub_04d4f60(unsigned);
};
struct C_4e1d30 {
    void f_4e1d30();
    char _0[0xff0];
    C_4e1d30_1 mff0;
    char _ff1[0xc];
    unsigned char mffd;
    char _ffe[0x3fa];
    unsigned char m13f8;
};
void C_4e1d30::f_4e1d30() {
    if (m13f8 <= 1) {
        m13f8 = 2;
    }
    if (mffd == 6) {
        mff0.sub_04d4f60(6);
        return;
    }
}
}

namespace at_4e2220 {
struct C_4e2220_0;
struct C_4e2220_1;
struct C_4e2220_2;
struct C_4e2220_4;
struct C_4e2220_3;
struct C_4e2220_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_4e2220_1 {
    void* m0;
    Owner* m8;
};
struct C_4e2220_2 {
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_4e2220_0* m20;
    char _28[0x8];
};
struct C_4e2220_4 {
};
struct C_4e2220_3 {
    char _0[0x8];
    void* m8;
    void* m10;
    char _18[0xfd8];
    C_4e2220_4 mff0;
    char _ff1[0x73f];
    void* m1730;
};
void sub_0079d20(void*);
void sub_04cda50(void*, void*, void*, unsigned);
void sub_04d3440(void*, void*, void*);
void sub_04d4f60(void*, unsigned);
extern char data_16e9da7;
extern char data_1b91198;
void f_4e2220(C_4e2220_3* x0) {
    void* x0_4;
    C_4e2220_0* x0_5p;
    Owner* x19_1;
    void* x1_2;
    void* x21_1;
    void* x2_1;
    C_4e2220_1 fr30;
    C_4e2220_2 fr0;
    sub_04d4f60(&x0->mff0, 10);
    x1_2 = x0->m8;
    x2_1 = x0->m10;
    sub_04d3440(&fr30, x1_2, x2_1);
    x21_1 = fr30.m0;
    x19_1 = fr30.m8;
    if (x19_1) {
        x19_1->__add_weak();
    }
    sub_0079d20(x19_1);
    x0_4 = x0->m1730;
    fr30.m0 = &data_16e9da7;
    fr30.m8 = (Owner*)12;
    if (x19_1) {
        x19_1->__add_weak();
    }
    fr0.m0 = &data_1b91198;
    fr0.m8 = x21_1;
    fr0.m10 = x19_1;
    fr0.m20 = (C_4e2220_0*)&fr0;
    {
    auto c4_ = [&]() INLINE {
        C_4e2220_0* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
        if (!x19_1) {
            return;
        }
        x19_1->__release_weak();
    };
    Guard<decltype(c4_)> c4{c4_, true};
    sub_04cda50(x0_4, &fr30, &fr0, 0);
    c4.on = false;
    }
    x0_5p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_5p) {
        x0_5p->v4();
    } else {
        if (x0_5p) {
            x0_5p->v5();
        }
    }
    if (x19_1) {
        x19_1->__release_weak();
    }
}
}

namespace at_4e2570 {
struct C_4e2570_3;
struct C_4e2570_2;
struct C_4e2570;
struct C_4e2570_1;
struct C_4e2570_3 {
    void sub_04ddb80(unsigned);
};
struct C_4e2570_2 {
    void sub_04d4f60(unsigned);
};
struct C_4e2570 {
    void f_4e2570();
    char _0[0xff0];
    C_4e2570_2 mff0;
    char _ff1[0x2bf];
    C_4e2570_3 m12b0;
    char _12b1[0x147];
    unsigned char m13f8;
    char _13f9[0x347];
    C_4e2570_1* m1740;
};
struct C_4e2570_1 {
    char _0[0x40];
    unsigned m40;
};
void C_4e2570::f_4e2570() {
    C_4e2570_1* x8_1 = m1740;
    x8_1->m40 = x8_1->m40 | 256;
    m12b0.sub_04ddb80(1);
    m13f8 = 1;
    mff0.sub_04d4f60(6);
}
}

namespace at_4e25c0 {
struct C_4e25c0;
struct C_4e25c0_1;
struct C_4e25c0_2;
struct C_4e25c0_3;
struct C_4e25c0_4;
struct C_4e25c0_5;
struct C_4e25c0 {
    void sub_04de0c0(unsigned);
    void f_4e25c0();
    char _0[0x13f8];
    unsigned char m13f8;
    char _13f9[0x2f];
    C_4e25c0_2* m1428;
    char _1430[0x310];
    C_4e25c0_1* m1740;
    char _1748[0x20];
    unsigned char m1768;
    char _1769[0x2f];
    unsigned char m1798;
};
struct C_4e25c0_1 {
    char _0[0x2e0];
    C_4e25c0_3* m2e0;
    void* m2e8;
    char _2f0[0x8];
    C_4e25c0_4* m2f8;
    void* m300;
    char _308[0x8];
    C_4e25c0_5* m310;
    void* m318;
};
struct C_4e25c0_2 {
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
    virtual void v18();
    virtual unsigned v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23();
};
struct C_4e25c0_3 {
    void sub_007ce70(void*);
};
struct C_4e25c0_4 {
    void sub_007cf30(void*);
};
struct C_4e25c0_5 {
    void sub_007d4d0(void*);
};
void C_4e25c0::f_4e25c0() {
    sub_04de0c0(0);
    if (m13f8 <= 1) {
        float t3 = (float)(int)m1428->v17();
        if ((float)(int)m1428->v19() * 0.5f >= t3) {
            m13f8 = 2;
        }
    }
    C_4e25c0_1* x8_8 = m1740;
    x8_8->m310->sub_007d4d0(x8_8->m318);
    if (m1428->v23() >> 0 & 1) {
        C_4e25c0_1* x8_11 = m1740;
        x8_11->m2e0->sub_007ce70(x8_11->m2e8);
        C_4e25c0_1* x8_12 = m1740;
        x8_12->m2f8->sub_007cf30(x8_12->m300);
        m1768 = 0;
        m1798 = 0;
    }
}
}

namespace at_4e3f20 {
struct C_4e3f20;
struct C_4e3f20_2;
struct C_4e3f20_1;
struct C_4e3f20 {
    void f_4e3f20();
    C_4e3f20_1* m0;
    void* m8;
    char _10[0x30];
    void* m40;
    Owner* m48;
};
struct C_4e3f20_2 {
};
struct C_4e3f20_1 {
    char _0[0x48];
    C_4e3f20_2 m48;
};
extern C_4e3f20_1 data_1b91598;
void C_4e3f20::f_4e3f20() {
    m40 = nullptr;
    m0 = &data_1b91598;
    m8 = &data_1b91598.m48;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
        Owner* x0_2 = m48;
        if (x0_2) {
            x0_2->__release_weak();
            return;
        }
        return;
    }
}
}

namespace at_4eb600 {
struct C_4eb600;
struct C_4eb600_1;
struct C_4eb600_2;
struct C_4eb600 {
    void sub_001de40();
    void f_4eb600();
    char _0[0x1470];
    C_4eb600_1* m1470;
    C_4eb600_2* m1478;
};
struct C_4eb600_1 {
    void sub_04ee880();
};
struct C_4eb600_2 {
    void sub_04e3f80();
};
void sub_04e3f80(void*);
LOCAL void C_4eb600::f_4eb600() {
    C_4eb600_1* x0_1 = m1470;
    if (x0_1) {
        [&]() INLINE noexcept { x0_1->sub_04ee880(); }();
        m1470 = nullptr;
        C_4eb600_2* x0_2 = m1478;
        m1478 = nullptr;
        x0_2->sub_04e3f80();
        sub_04e3f80(nullptr);
    }
    sub_001de40();
}
}

namespace at_4ef280 {
struct C_4ef280;
struct C_4ef280_1;
struct C_4ef280_2;
struct C_4ef280_3;
struct C_4ef280 {
    void f_4ef280();
    char _0[0x1000];
    C_4ef280_1* m1000;
    char _1008[0x78];
    void* m1080;
    char _1088[0x18];
    void* m10a0;
    Owner* m10a8;
};
struct C_4ef280_1 {
    void sub_04f6d40(void*);
    C_4ef280_3* m0;
};
struct C_4ef280_2 {
    void* m0;
    Owner* m8;
};
struct C_4ef280_3 {
    char _0[0x88];
    void* m88;
};
void C_4ef280::f_4ef280() {
    C_4ef280_1* x19_1;
    Owner* x19_2;
    void* x1_1;
    void* x8_1;
    C_4ef280_1* x8_3;
    void* x8_5;
    Owner* x9_1;
    C_4ef280_2 fr0;
    x19_1 = m1000;
    x8_1 = m10a0;
    x9_1 = m10a8;
    fr0.m0 = x8_1;
    fr0.m8 = x9_1;
    if (x9_1) {
        x9_1->__add_shared();
    }
    x8_3 = m1000;
    x1_1 = m1080;
    x8_3->sub_04f6d40(x1_1);
    x8_5 = x19_1->m0->m88;
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_1e = fr0.m8;
        if (x20_1e) {
            x20_1e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    ((void (*)(unsigned long, unsigned long, float, float))x8_5)((unsigned long)x19_1, (unsigned long)&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_4ef510 {
struct C_4ef510_1;
struct C_4ef510;
struct C_4ef510_1 {
    void sub_04ec6c0(unsigned);
};
struct C_4ef510 {
    unsigned sub_04ec9e0();
    unsigned sub_04f7300();
    unsigned sub_04f7390();
    void f_4ef510();
    char _0[0x11a0];
    C_4ef510_1 m11a0;
};
void C_4ef510::f_4ef510() {
    if (sub_04f7300() >> 0 & 1) {
        if (sub_04ec9e0() >> 0 & 1) {
            m11a0.sub_04ec6c0(2);
            return;
        }
        if (sub_04f7390() >> 0 & 1) {
            return;
        }
        m11a0.sub_04ec6c0(1);
        return;
    }
}
}

namespace at_4ef6e0 {
struct C_4ef6e0_1;
struct C_4ef6e0;
struct C_4ef6e0_1 {
    void sub_04ec6c0(unsigned);
};
struct C_4ef6e0 {
    unsigned sub_04ec9e0();
    unsigned sub_04f7300();
    unsigned sub_04f7390();
    void f_4ef6e0();
    char _0[0x11a0];
    C_4ef6e0_1 m11a0;
    char _11a1[0x36f];
    unsigned m1510;
    unsigned m1514;
};
void C_4ef6e0::f_4ef6e0() {
    if (sub_04f7300() >> 0 & 1) {
        m1510 = m1514;
        if (sub_04ec9e0() >> 0 & 1) {
            m11a0.sub_04ec6c0(2);
            return;
        }
        if (sub_04f7390() >> 0 & 1) {
            return;
        }
        m11a0.sub_04ec6c0(1);
        return;
    }
}
}

namespace at_4ef750 {
struct C_4ef750;
struct C_4ef750_1;
struct C_4ef750 {
    void f_4ef750();
    char _0[0x1000];
    C_4ef750_1* m1000;
    char _1008[0x508];
    unsigned m1510;
    unsigned m1514;
};
struct C_4ef750_1 {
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
    virtual void v24();
    virtual float v25();
};
void C_4ef750::f_4ef750() {
    if (!(m1000->v23(0) >> 0 & 1) && m1000->v25() >= 9.0f) {
        m1510 = m1514;
    }
}
}

namespace at_4ef7b0 {
struct C_4ef7b0;
struct C_4ef7b0_1;
struct C_4ef7b0_2;
struct C_4ef7b0_3;
struct C_4ef7b0_4;
struct C_4ef7b0 {
    void f_4ef7b0(unsigned char p1);
    char _0[0x1000];
    C_4ef7b0_1* m1000;
    char _1008[0x58];
    void* m1060;
    Owner* m1068;
    char _1070[0x10];
    void* m1080;
    char _1088[0xc8];
    C_4ef7b0_2* m1150;
    char _1158[0x39c];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x2c];
    unsigned short m1528;
    unsigned short m152a;
    char _152c[0x14];
    unsigned char m1540;
};
struct C_4ef7b0_1 {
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
    virtual void v17(void*, float, float);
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
    virtual C_4ef7b0_4* v33();
    void sub_04f6d40(void*);
};
struct C_4ef7b0_2 {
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
struct C_4ef7b0_3 {
    void* m0;
    Owner* m8;
};
struct C_4ef7b0_4 {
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
void C_4ef7b0::f_4ef7b0(unsigned char p1) {
    C_4ef7b0_1* x0_1;
    C_4ef7b0_1* x0_3;
    C_4ef7b0_2* x0_5;
    C_4ef7b0_1* x21_1;
    Owner* x21_2;
    unsigned x8_17;
    Owner* x8_2;
    C_4ef7b0_3 fr0;
    x21_1 = m1000;
    fr0.m0 = m1060;
    x8_2 = m1068;
    x0_1 = x21_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_2e = fr0.m8;
        if (x20_2e) {
            x20_2e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x21_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x21_2 = fr0.m8;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(0);
    m14f4 = 0;
    m14f8 = 0.15f;
    if (p1 == 3) {
        x8_17 = m152a + 1;
    } else {
        m1528 = (randomNext() & 3) + 2;
        x8_17 = 1;
    }
    m152a = x8_17;
    m1540 = 1;
    x0_5 = m1150;
    x0_5->v21(1);
}
}

namespace at_4ef960 {
struct C_4ef960_3;
struct C_4ef960_2;
struct C_4ef960;
struct C_4ef960_1;
struct C_4ef960_3 {
    void sub_04ec6c0(unsigned);
};
struct C_4ef960_2 {
};
struct C_4ef960 {
    void sub_04ecc70();
    void sub_04f6d80();
    unsigned sub_04f6dc0(unsigned, unsigned, void*);
    void f_4ef960();
    char _0[0x1000];
    C_4ef960_1* m1000;
    char _1008[0x108];
    C_4ef960_2 m1110;
    char _1111[0x8f];
    C_4ef960_3 m11a0;
    char _11a1[0x387];
    short m1528;
    short m152a;
    char _152c[0x14];
    unsigned char m1540;
};
struct C_4ef960_1 {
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
    virtual float v25();
};
void C_4ef960::f_4ef960() {
    if (sub_04f6dc0(1, 4, &m1110) >> 0 & 1) {
        if ((int)m152a < (int)m1528) {
            m11a0.sub_04ec6c0(3);
        } else {
            sub_04ecc70();
            sub_04f6d80();
        }
    }
    m1540 = (unsigned)(int)m1000->v25() - 2 > 5;
}
}

namespace at_4ef9f0 {
struct C_4ef9f0;
struct C_4ef9f0_1;
struct C_4ef9f0_2;
struct C_4ef9f0 {
    void f_4ef9f0();
    char _0[0x1110];
    C_4ef9f0_1* m1110;
    char _1118[0x38];
    C_4ef9f0_2* m1150;
    char _1158[0x3e8];
    unsigned char m1540;
};
struct C_4ef9f0_1 {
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
struct C_4ef9f0_2 {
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
void C_4ef9f0::f_4ef9f0() {
    m1110->v21(0);
    m1540 = 1;
    m1150->v21(0);
}
}

namespace at_4efa40 {
struct C_4efa40;
struct C_4efa40_1;
struct C_4efa40_2;
struct C_4efa40_3;
struct C_4efa40 {
    void f_4efa40();
    char _0[0x1000];
    C_4efa40_1* m1000;
    char _1008[0x68];
    void* m1070;
    Owner* m1078;
    void* m1080;
    char _1088[0x46c];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x44];
    unsigned char m1540;
};
struct C_4efa40_1 {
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
    virtual void v17(void*, float, float);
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
    virtual C_4efa40_3* v33();
    void sub_04f6d40(void*);
};
struct C_4efa40_2 {
    void* m0;
    Owner* m8;
};
struct C_4efa40_3 {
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
void C_4efa40::f_4efa40() {
    C_4efa40_1* x0_1;
    C_4efa40_1* x0_3;
    C_4efa40_1* x20_1;
    Owner* x20_2;
    Owner* x8_2;
    C_4efa40_2 fr0;
    x20_1 = m1000;
    fr0.m0 = m1070;
    x8_2 = m1078;
    x0_1 = x20_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(1);
    m14f4 = 0;
    m14f8 = 0.15f;
    m1540 = 0;
}
}

namespace at_4efb70 {
struct C_4efb70_2;
struct C_4efb70_1;
struct C_4efb70;
struct C_4efb70_2 {
    void sub_04ec6c0(unsigned);
};
struct C_4efb70_1 {
};
struct C_4efb70 {
    void sub_04ecc70();
    void sub_04f6d80();
    unsigned sub_04f6dc0(unsigned, unsigned, void*);
    unsigned sub_04f6e80();
    void f_4efb70();
    char _0[0x1120];
    C_4efb70_1 m1120;
    char _1121[0x7f];
    C_4efb70_2 m11a0;
};
void C_4efb70::f_4efb70() {
    if (sub_04f6dc0(50, 68, &m1120) >> 0 & 1) {
        if (sub_04f6e80() >> 0 & 1) {
            m11a0.sub_04ec6c0(7);
            return;
        }
        sub_04ecc70();
        sub_04f6d80();
        return;
    }
}
}

namespace at_4efbe0 {
struct C_4efbe0;
struct C_4efbe0_1;
struct C_4efbe0 {
    void f_4efbe0();
    char _0[0x1120];
    C_4efbe0_1* m1120;
    char _1128[0x418];
    unsigned char m1540;
};
struct C_4efbe0_1 {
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
void C_4efbe0::f_4efbe0() {
    m1120->v21(0);
    m1540 = 1;
}
}

namespace at_4efc20 {
struct C_4efc20;
struct C_4efc20_1;
struct C_4efc20_2;
struct C_4efc20_3;
struct C_4efc20 {
    void f_4efc20();
    char _0[0x1000];
    C_4efc20_1* m1000;
    char _1008[0x78];
    void* m1080;
    char _1088[0x8];
    void* m1090;
    Owner* m1098;
    char _10a0[0x454];
    unsigned m14f4;
    float m14f8;
    char _14fc[0x44];
    unsigned char m1540;
};
struct C_4efc20_1 {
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
    virtual void v17(void*, float, float);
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
    virtual C_4efc20_3* v33();
    void sub_04f6d40(void*);
};
struct C_4efc20_2 {
    void* m0;
    Owner* m8;
};
struct C_4efc20_3 {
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
void C_4efc20::f_4efc20() {
    C_4efc20_1* x0_1;
    C_4efc20_1* x0_3;
    C_4efc20_1* x20_1;
    Owner* x20_2;
    Owner* x8_2;
    C_4efc20_2 fr0;
    x20_1 = m1000;
    fr0.m0 = m1090;
    x8_2 = m1098;
    x0_1 = x20_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(1);
    m14f4 = 0;
    m14f8 = 0.15f;
    m1540 = 0;
}
}

namespace at_4efd50 {
struct C_4efd50_1;
struct C_4efd50;
struct C_4efd50_1 {
};
struct C_4efd50 {
    void sub_04ecc70();
    void sub_04f6d80();
    unsigned sub_04f6dc0(unsigned, unsigned, void*);
    void f_4efd50();
    char _0[0x1130];
    C_4efd50_1 m1130;
};
void C_4efd50::f_4efd50() {
    if (sub_04f6dc0(74, 87, &m1130) >> 0 & 1) {
        sub_04ecc70();
        sub_04f6d80();
        return;
    }
}
}

namespace at_4efda0 {
struct C_4efda0;
struct C_4efda0_1;
struct C_4efda0 {
    void f_4efda0();
    char _0[0x1130];
    C_4efda0_1* m1130;
    char _1138[0x408];
    unsigned short m1540;
};
struct C_4efda0_1 {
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
void C_4efda0::f_4efda0() {
    m1130->v21(0);
    m1540 = 1;
}
}

namespace at_4efde0 {
struct C_4efde0;
struct C_4efde0_1;
struct C_4efde0_2;
struct C_4efde0_3;
struct C_4efde0 {
    void f_4efde0();
    char _0[0x1000];
    C_4efde0_1* m1000;
    char _1008[0x48];
    void* m1050;
    Owner* m1058;
    char _1060[0x20];
    void* m1080;
    char _1088[0x46c];
    unsigned m14f4;
    float m14f8;
};
struct C_4efde0_1 {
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
    virtual void v17(void*, float, float);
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
    virtual C_4efde0_3* v33();
    void sub_04f6d40(void*);
};
struct C_4efde0_2 {
    void* m0;
    Owner* m8;
};
struct C_4efde0_3 {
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
void C_4efde0::f_4efde0() {
    C_4efde0_1* x0_1;
    C_4efde0_1* x0_3;
    C_4efde0_1* x20_1;
    Owner* x20_2;
    Owner* x8_2;
    C_4efde0_2 fr0;
    x20_1 = m1000;
    fr0.m0 = m1050;
    x8_2 = m1058;
    x0_1 = x20_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(0);
    m14f4 = 0;
    m14f8 = 0.15f;
}
}

namespace at_4eff10 {
struct C_4eff10;
struct C_4eff10_1;
struct C_4eff10 {
    void sub_04f6d80();
    void f_4eff10();
    char _0[0x1000];
    C_4eff10_1* m1000;
};
struct C_4eff10_1 {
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
void C_4eff10::f_4eff10() {
    if (m1000->v23(0) >> 0 & 1) {
        sub_04f6d80();
        return;
    }
}
}

namespace at_4eff70 {
struct C_4eff70;
struct C_4eff70_1;
struct C_4eff70_2;
struct C_4eff70_3;
struct C_4eff70 {
    void f_4eff70();
    char _0[0x1000];
    C_4eff70_1* m1000;
    char _1008[0x8];
    void* m1010;
    Owner* m1018;
    char _1020[0x60];
    void* m1080;
    char _1088[0x46c];
    float m14f4;
    float m14f8;
    unsigned m14fc;
    unsigned m1500;
    char _1504[0xc];
    unsigned m1510;
};
struct C_4eff70_1 {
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
    virtual void v17(void*, float, float);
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
    virtual C_4eff70_3* v33();
    void sub_04f6d40(void*);
};
struct C_4eff70_2 {
    void* m0;
    Owner* m8;
};
struct C_4eff70_3 {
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
void C_4eff70::f_4eff70() {
    C_4eff70_1* x0_1;
    C_4eff70_1* x0_3;
    C_4eff70_1* x20_1;
    Owner* x20_2;
    unsigned x8_13;
    Owner* x8_2;
    C_4eff70_2 fr0;
    x20_1 = m1000;
    fr0.m0 = m1010;
    x8_2 = m1018;
    x0_1 = x20_1;
    fr0.m8 = x8_2;
    if (x8_2) {
        x8_2->__add_shared();
        x0_1 = m1000;
    }
    x0_1->sub_04f6d40(m1080);
    {
    auto c4_ = [&]() INLINE {
        Owner* x20_3e = fr0.m8;
        if (x20_3e) {
            x20_3e->__release_shared();
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    x20_1->v17(&fr0, fundef, 0.0f);
    c4.on = false;
    }
    x20_2 = fr0.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    x0_3 = m1000;
    x0_3->v33()->v23(0);
    m14f4 = 0.15f;
    m14f8 = 0.15f;
    x8_13 = (m1510 == 0 ? 0xbfffffff : 1073741823);
    m14fc = x8_13;
    m1500 = x8_13;
}
}

}
// family 0x04e01f0 _ZN3per9at_4e01f08C_4e01f08f_4e01f0EPNS0_10C_4e01f0_8E
// family 0x04e0d40 _ZN3per9at_4e0d408C_4e0d408f_4e0d40Ev
// family 0x04e0d80 _ZN3per9at_4e0d808C_4e0d808f_4e0d80Ev
// family 0x04e0e70 _ZN3per9at_4e0e708C_4e0e708f_4e0e70Ev
// family 0x04e0f00 _ZN3per9at_4e0f008C_4e0f008f_4e0f00Ev
// family 0x04e0f20 _ZN3per9at_4e0f208C_4e0f208f_4e0f20Ev
// family 0x04e10a0 _ZN3per9at_4e10a08C_4e10a08f_4e10a0Ev
// family 0x04e10b0 _ZN3per9at_4e10b08C_4e10b08f_4e10b0Ev
// family 0x04e1110 _ZN3per9at_4e11108C_4e11108f_4e1110Ev
// family 0x04e1120 _ZN3per9at_4e11208C_4e11208f_4e1120Ev
// family 0x04e11a0 _ZN3per9at_4e11a08C_4e11a08f_4e11a0Ev
// family 0x04e1960 _ZN3per9at_4e19608C_4e19608f_4e1960Ev
// family 0x04e19b0 _ZN3per9at_4e19b08C_4e19b08f_4e19b0Ev
// family 0x04e1c10 _ZN3per9at_4e1c108C_4e1c108f_4e1c10Ev
// family 0x04e1c50 _ZN3per9at_4e1c508C_4e1c508f_4e1c50Ev
// family 0x04e1ca0 _ZN3per9at_4e1ca08C_4e1ca08f_4e1ca0Ev
// family 0x04e1ce0 _ZN3per9at_4e1ce08C_4e1ce08f_4e1ce0Ev
// family 0x04e1d30 _ZN3per9at_4e1d308C_4e1d308f_4e1d30Ev
// family 0x04e2220 _ZN3per9at_4e22208f_4e2220EPNS0_10C_4e2220_3E
// family 0x04e2570 _ZN3per9at_4e25708C_4e25708f_4e2570Ev
// family 0x04e25c0 _ZN3per9at_4e25c08C_4e25c08f_4e25c0Ev
// family 0x04e3f20 _ZN3per9at_4e3f208C_4e3f208f_4e3f20Ev
// family 0x04eb600 _ZN3per9at_4eb6008C_4eb6008f_4eb600Ev
// family 0x04ef280 _ZN3per9at_4ef2808C_4ef2808f_4ef280Ev
// family 0x04ef510 _ZN3per9at_4ef5108C_4ef5108f_4ef510Ev
// family 0x04ef6e0 _ZN3per9at_4ef6e08C_4ef6e08f_4ef6e0Ev
// family 0x04ef750 _ZN3per9at_4ef7508C_4ef7508f_4ef750Ev
// family 0x04ef7b0 _ZN3per9at_4ef7b08C_4ef7b08f_4ef7b0Eh
// family 0x04ef960 _ZN3per9at_4ef9608C_4ef9608f_4ef960Ev
// family 0x04ef9f0 _ZN3per9at_4ef9f08C_4ef9f08f_4ef9f0Ev
// family 0x04efa40 _ZN3per9at_4efa408C_4efa408f_4efa40Ev
// family 0x04efb70 _ZN3per9at_4efb708C_4efb708f_4efb70Ev
// family 0x04efbe0 _ZN3per9at_4efbe08C_4efbe08f_4efbe0Ev
// family 0x04efc20 _ZN3per9at_4efc208C_4efc208f_4efc20Ev
// family 0x04efd50 _ZN3per9at_4efd508C_4efd508f_4efd50Ev
// family 0x04efda0 _ZN3per9at_4efda08C_4efda08f_4efda0Ev
// family 0x04efde0 _ZN3per9at_4efde08C_4efde08f_4efde0Ev
// family 0x04eff10 _ZN3per9at_4eff108C_4eff108f_4eff10Ev
// family 0x04eff70 _ZN3per9at_4eff708C_4eff708f_4eff70Ev
