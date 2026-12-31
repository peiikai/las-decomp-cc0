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
extern IMPORT char FloatPi;
}}

namespace per {
namespace at_1180020 {
struct C_1180020 {
    unsigned f_1180020();
    char _0[0x38];
    float m38;
};
unsigned C_1180020::f_1180020() {
    return (!(m38 > 0.0f) ? 4 : 1);
}
}

namespace at_1180040 {
struct C_1180040 {
    unsigned long f_1180040();
    char _0[0x38];
    float m38;
};
unsigned long C_1180040::f_1180040() {
    float s0_1 = m38;
    if (s0_1 > 0.0f) {
        float s0_4 = acosf(-2.0f / s0_1 + 1.0f);
        if (s0_4 > 0.0f) {
            return (unsigned long)(((unsigned)(int)(*(float*)&nn::util::FloatPi / s0_4) << 2) + 8);
        }
        return 8;
    }
    return 1;
}
}

namespace at_11800b0 {
struct C_11800b0_0;
struct C_11800b0_1;
struct TC_11800b0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual unsigned v6(unsigned);
};
struct C_11800b0_0 {
    C_11800b0_1* m0;
};
struct C_11800b0_1 {
    char _0[0x28];
    void* m28;
};
unsigned f_11800b0(C_11800b0_0* x0) {
    unsigned x20_1;
    if (((unsigned (*)(unsigned))x0->m0->m28)((unsigned)(unsigned long)x0) != 0) {
        unsigned x21_1 = 0;
        x20_1 = 1;
        do {
            x20_1 = ((TC_11800b0_0*)x0)->v6(x21_1) + x20_1;
            x21_1 = x21_1 + 1;
        } while (x21_1 < ((TC_11800b0_0*)x0)->v5());
    } else {
        x20_1 = 1;
    }
    return x20_1;
}
}

namespace at_1180840 {
struct C_1180840;
struct C_1180840_1;
struct C_1180840 {
    unsigned f_1180840();
    char _0[0x20];
    C_1180840_1* m20;
};
struct C_1180840_1 {
    char _0[0x1];
    unsigned char m1;
};
unsigned C_1180840::f_1180840() {
    return 1 & ~(m20->m1 >> 1);
}
}

namespace at_1180ec0 {
struct C_1180ec0_0;
struct C_1180ec0_1;
struct C_1180ec0_2;
struct C_1180ec0_3;
struct C_1180ec0_4;
struct C_1180ec0_0 {
    unsigned sub_117edf0(float);
    double m0;
    double m8;
    double m10;
    double m18;
};
struct C_1180ec0_1 {
    char _0[0x8];
    float m8;
    float mc;
    float m10;
    float m14;
};
struct C_1180ec0_2 {
    float m0;
    float m4;
    char _8[0x8];
    float m10;
    float m14;
};
struct C_1180ec0_3 {
    C_1180ec0_4* m0;
    char _8[0x20];
    unsigned long m28;
    char _30[0x4];
    float m34;
};
struct C_1180ec0_4 {
    char _0[0x28];
    void* m28;
};
unsigned f_1180ec0(C_1180ec0_3* x0, unsigned p1) {
    C_1180ec0_0 fr0;
    unsigned long x1 = p1;
    unsigned long x21_1 = x0->m28;
    unsigned x19_1 = (unsigned)x1;
    unsigned x0_1 = ((unsigned (*)(unsigned, unsigned))x0->m0->m28)((unsigned)(unsigned long)x0, (unsigned)x1);
    C_1180ec0_1* x9_1 = (C_1180ec0_1*)((char*)x21_1 + (long)(int)x19_1 * 24);
    unsigned x10_1 = x19_1 + 1;
    V4 q0_1 = vOne(x9_1->m10);
    V4 q1_1 = vOne(x9_1->m14);
    fr0.m0 = vGetD(vMix(q0_1, q1_1, 0, 4, 2, 3));
    fr0.m8 = vGetD(vMix(vOne(vGet(q0_1, 0) + x9_1->m8), vOne(vGet(q1_1, 0) + x9_1->mc), 0, 4, 2, 3));
    C_1180ec0_2* x8_4 = (C_1180ec0_2*)((char*)x21_1 + (long)(int)(x10_1 - (unsigned)((int)x10_1 / (int)x0_1) * x0_1) * 24);
    V4 q0_4 = vOne(x8_4->m10);
    V4 q1_3 = vOne(x8_4->m14);
    fr0.m18 = vGetD(vMix(q0_4, q1_3, 0, 4, 2, 3));
    fr0.m10 = vGetD(vMix(vOne(vGet(q0_4, 0) + x8_4->m0), vOne(vGet(q1_3, 0) + x8_4->m4), 0, 4, 2, 3));
    return (unsigned long)(fr0.sub_117edf0(x0->m34) + 1);
}
}

namespace at_1180f70 {
struct C_1180f70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(unsigned);
    unsigned f_1180f70();
    char _8[0x28];
    unsigned m30;
};
unsigned C_1180f70::f_1180f70() {
    unsigned x20_1;
    if ((int)m30 >= 1) {
        unsigned x21_1 = 0;
        x20_1 = 1;
        do {
            x20_1 = x20_1 + v6(x21_1) + 1;
            x21_1 = x21_1 + 1;
        } while ((int)x21_1 < (int)m30);
    } else {
        x20_1 = 1;
    }
    return x20_1;
}
}

namespace at_1182270 {
struct C_1182270;
struct C_1182270_1;
struct C_1182270_3;
struct C_1182270_2;
struct C_1182270 {
    void f_1182270();
    void* m0;
};
struct C_1182270_1 {
    C_1182270_2* m0;
};
struct C_1182270_3 {
};
struct C_1182270_2 {
    char _0[0x10];
    C_1182270_3 m10;
};
extern C_1182270_1 data_1c95b50;
void C_1182270::f_1182270() {
    m0 = &data_1c95b50.m0->m10;
}
}

namespace at_11822a0 {
struct C_11822a0;
struct C_11822a0_1;
struct C_11822a0 {
    unsigned long f_11822a0(C_11822a0_1* x1);
    char _0[0x50];
    unsigned m50;
};
struct C_11822a0_1 {
    unsigned long sub_1174910(unsigned, unsigned);
};
unsigned long C_11822a0::f_11822a0(C_11822a0_1* x1) {
    unsigned long x21_1;
    if ((int)m50 >= 1) {
        unsigned x22_1 = 0;
        x21_1 = 0;
        do {
            unsigned long x21_2 = x1->sub_1174910(16, 64) + x21_1;
            x21_1 = x21_2 + x1->sub_1174910(16, 16);
            x22_1 = x22_1 + 1;
        } while ((int)x22_1 < (int)m50);
    } else {
        x21_1 = 0;
    }
    return x21_1;
}
}

namespace at_1182320 {
struct C_1182320_5;
struct C_1182320;
struct C_1182320_1;
struct C_1182320_6;
struct C_1182320_2;
struct C_1182320_3;
struct C_1182320_4;
struct C_1182320_5 {
    void sub_1181620(void*, void*, void*, void*, unsigned long);
};
struct C_1182320 {
    void f_1182320(void* x1, void* x2, void* x3, void* x4);
    char _0[0x20];
    C_1182320_2* m20;
    C_1182320_4* m28;
    C_1182320_3* m30;
    char _38[0x8];
    C_1182320_5 m40;
    char _41[0x47];
    C_1182320_1* m88;
};
struct C_1182320_1 {
    char _0[0x10];
    void* m10;
};
struct C_1182320_6 {
};
struct C_1182320_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_1182320_6 m30;
};
struct C_1182320_3 {
    char _0[0xa0];
    unsigned long ma0;
};
struct C_1182320_4 {
    char _0[0x91];
    unsigned char m91;
    unsigned short m92;
};
void C_1182320::f_1182320(void* x1, void* x2, void* x3, void* x4) {
    C_1182320_1* x8_1 = m88;
    C_1182320_2* x9_3 = (C_1182320_2*)((unsigned long)((char*)x8_1->m10 + 15) & 0xfffffffffffffff0ul);
    x8_1->m10 = &x9_3->m30;
    x9_3->m20 = nullptr;
    x9_3->m28 = nullptr;
    x9_3->m10 = nullptr;
    x9_3->m18 = nullptr;
    x9_3->m0 = nullptr;
    x9_3->m8 = nullptr;
    m20 = x9_3;
    *(V4*)x9_3 = vMake(1.0f, 0.0f, 0.0f, 0.0f);
    *(V4*)((char*)x9_3 + 16) = vMake(0.0f, 1.0f, 0.0f, 0.0f);
    *(V4*)((char*)x9_3 + 32) = vMake(0.0f, 0.0f, 1.0f, 0.0f);
    C_1182320_3* x8_5 = m30;
    if (x8_5) {
        C_1182320_4* x9_4 = m28;
        if (!(x9_4->m91 >> 1 & 1)) {
            return;
        }
        m40.sub_1181620(x1, x2, x3, x4, (unsigned long)((unsigned long)((char*)x8_5->ma0 + ((unsigned long)x9_4->m92 << 4))));
        return;
    }
}
}

namespace at_1182e50 {
struct C_1182e50_5;
struct C_1182e50;
struct C_1182e50_1;
struct C_1182e50_6;
struct C_1182e50_2;
struct C_1182e50_3;
struct C_1182e50_4;
struct C_1182e50_5 {
    void sub_1181620(void*, void*, void*, void*, unsigned long);
};
struct C_1182e50 {
    void sub_1182ee0();
    void f_1182e50(void* x1, void* x2, void* x3, void* x4);
    char _0[0x20];
    C_1182e50_2* m20;
    C_1182e50_4* m28;
    C_1182e50_3* m30;
    char _38[0x8];
    C_1182e50_5 m40;
    char _41[0x47];
    C_1182e50_1* m88;
};
struct C_1182e50_1 {
    char _0[0x10];
    void* m10;
};
struct C_1182e50_6 {
};
struct C_1182e50_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    C_1182e50_6 m30;
};
struct C_1182e50_3 {
    char _0[0xa0];
    unsigned long ma0;
};
struct C_1182e50_4 {
    char _0[0x91];
    unsigned char m91;
    unsigned short m92;
};
void C_1182e50::f_1182e50(void* x1, void* x2, void* x3, void* x4) {
    C_1182e50_1* x8_1 = m88;
    C_1182e50_2* x9_3 = (C_1182e50_2*)((unsigned long)((char*)x8_1->m10 + 15) & 0xfffffffffffffff0ul);
    x8_1->m10 = &x9_3->m30;
    x9_3->m20 = nullptr;
    x9_3->m28 = nullptr;
    x9_3->m10 = nullptr;
    x9_3->m18 = nullptr;
    x9_3->m0 = nullptr;
    x9_3->m8 = nullptr;
    m20 = x9_3;
    *(V4*)x9_3 = vMake(1.0f, 0.0f, 0.0f, 0.0f);
    *(V4*)((char*)x9_3 + 16) = vMake(0.0f, 1.0f, 0.0f, 0.0f);
    *(V4*)((char*)x9_3 + 32) = vMake(0.0f, 0.0f, 1.0f, 0.0f);
    C_1182e50_3* x8_5 = m30;
    if (x8_5) {
        C_1182e50_4* x9_4 = m28;
        if (x9_4->m91 >> 1 & 1) {
            m40.sub_1181620(x1, x2, x3, x4, (unsigned long)((unsigned long)((char*)x8_5->ma0 + ((unsigned long)x9_4->m92 << 4))));
        }
    }
    sub_1182ee0();
}
}

namespace at_1186820 {
struct C_1186820_0 {
    char _0[0x4];
    unsigned m4;
};
void lib__ZN2nn4util8SNPrintfEPcmPKcz(void*, unsigned long, void*, void*, unsigned) noexcept __asm__("_ZN2nn4util8SNPrintfEPcmPKcz");
extern char data_16d9751;
void f_1186820(void* x0, unsigned long x1, void* x2, C_1186820_0* x3) {
    lib__ZN2nn4util8SNPrintfEPcmPKcz(x0, (long)(int)x1, &data_16d9751, x2, x3->m4);
}
}

namespace at_1186d10 {
struct C_1186d10_2;
struct C_1186d10;
struct C_1186d10_1;
struct C_1186d10_4;
struct C_1186d10_3;
struct C_1186d10_2 {
    void sub_1147c00();
};
struct C_1186d10 {
    void sub_1151840();
    void f_1186d10();
    void* m0;
    char _8[0x170];
    C_1186d10_2 m178;
};
struct C_1186d10_1 {
    C_1186d10_3* m0;
};
struct C_1186d10_4 {
};
struct C_1186d10_3 {
    char _0[0x10];
    C_1186d10_4 m10;
};
extern C_1186d10_1 data_1c95b78;
void C_1186d10::f_1186d10() {
    m0 = &data_1c95b78.m0->m10;
    m178.sub_1147c00();
    sub_1151840();
    ::operator delete(this);
}
}

namespace at_11872e0 {
struct C_11872e0 {
    void f_11872e0(float s0);
    char _0[0x150];
    float m150;
    char _154[0x4];
    unsigned char m158;
};
void C_11872e0::f_11872e0(float s0) {
    if (m150 != s0) {
        unsigned x8_2 = m158 | 1;
        m150 = s0;
        m158 = x8_2;
    }
}
}

namespace at_1187300 {
struct C_1187300 {
    unsigned long f_1187300();
    char _0[0x8];
    float m8;
    float mc;
};
unsigned long C_1187300::f_1187300() {
    if (m8 > 0.0f) {
        return 1;
    }
    return (unsigned long)(mc < 1.0f);
}
}

namespace at_1187330 {
struct C_1187330;
struct C_1187330_1;
struct C_1187330 {
    unsigned f_1187330();
    char _0[0x20];
    C_1187330_1* m20;
};
struct C_1187330_1 {
    char _0[0x1c];
    unsigned char m1c;
};
unsigned C_1187330::f_1187330() {
    return m20->m1c & 1;
}
}

namespace at_1187350 {
struct C_1187350_0;
struct C_1187350_1;
struct C_1187350_0 {
    C_1187350_1* m0;
};
struct C_1187350_1 {
    char _0[0x30];
    void* m30;
};
unsigned long f_1187350(C_1187350_0* x0) {
    return (unsigned long)(((unsigned (*)(unsigned, unsigned))x0->m0->m30)((unsigned)(unsigned long)x0, 0) + 1);
}
}

namespace at_1187470 {
struct C_1187470;
struct C_1187470_1;
struct C_1187470_2;
struct C_1187470 {
    void f_1187470(C_1187470_2* x1);
    char _0[0x38];
    C_1187470_1* m38;
};
struct C_1187470_1 {
    char _0[0x8];
    void* m8;
};
struct C_1187470_2 {
    char _0[0x48];
    C_1187470_1* m48;
};
void C_1187470::f_1187470(C_1187470_2* x1) {
    C_1187470_1* x8_1 = x1->m48;
    x1->m48 = m38;
    x8_1->m8 = &m38;
    m38->m8 = &x1->m48;
    m38 = x8_1;
}
}

namespace at_11874c0 {
struct C_11874c0;
struct C_11874c0_1;
struct C_11874c0_2;
struct C_11874c0 {
    void* f_11874c0();
    char _0[0x8];
    C_11874c0_1* m8;
};
struct C_11874c0_1 {
    char _0[0x78];
    C_11874c0_2* m78;
};
struct C_11874c0_2 {
    char _0[0x20];
    void* m20;
};
void* C_11874c0::f_11874c0() {
    return m8->m78->m20;
}
}

namespace at_11879b0 {
struct C_11879b0;
struct C_11879b0_1;
struct C_11879b0_2;
struct C_11879b0_3;
struct C_11879b0_4;
struct C_11879b0 {
    void f_11879b0();
    C_11879b0_1* m0;
};
struct C_11879b0_1 {
    char _0[0x3e0];
    C_11879b0_3* m3e0;
    C_11879b0_4* m3e8;
    C_11879b0_2* m3f0;
};
struct C_11879b0_2 {
    char _0[0x30];
    void* m30;
};
struct C_11879b0_3 {
    char _0[0x30];
    void* m30;
};
struct C_11879b0_4 {
    char _0[0x30];
    void* m30;
};
void C_11879b0::f_11879b0() {
    C_11879b0_1* x9_1 = m0;
    C_11879b0_2* x8_1 = x9_1->m3f0;
    C_11879b0_3* x21_1 = x9_1->m3e0;
    C_11879b0_4* x20_1 = x9_1->m3e8;
    if (x8_1) {
        void* x8_2 = x8_1->m30;
        if (x8_2) {
            ((void (*)(unsigned long))x8_2)((unsigned long)this);
        }
    }
    if (x21_1) {
        void* x8_3 = x21_1->m30;
        if (x8_3) {
            ((void (*)(unsigned long))x8_3)((unsigned long)this);
        }
    }
    if (x20_1) {
        void* x1_1 = x20_1->m30;
        if (x1_1) {
            ((void (*)(unsigned long))x1_1)((unsigned long)this);
            return;
        }
        return;
    }
}
}

namespace at_1188200 {
struct C_1188200;
struct C_1188200_1;
struct C_1188200 {
    void sub_1188120(void*);
    unsigned long f_1188200();
    char _0[0xc];
    unsigned char mc;
    char _d[0x13];
    void* m20;
    char _28[0x4];
    unsigned m2c;
    char _30[0x120];
    void* m150;
    char _158[0x8];
    void* m160;
    unsigned m168;
    char _16c[0xdc];
    void* m248;
};
struct C_1188200_1 {
    void* m0;
    C_1188200* m8;
};
unsigned long C_1188200::f_1188200() {
    C_1188200_1 fr0;
    void* x1_1 = m160;
    if (x1_1) {
        sub_1188120(x1_1);
        m160 = nullptr;
        m168 = 0;
    }
    sub_1188120(m150);
    void* x8_1 = m248;
    if (x8_1) {
        fr0.m0 = m20;
        fr0.m8 = this;
        ((void (*)(unsigned long))x8_1)((unsigned long)&fr0);
        m248 = nullptr;
    }
    mc = 0;
    m2c = 0xffffffff;
    return 1;
}
}

namespace at_1188280 {
struct C_1188280 {
    float sub_11882f0(unsigned, unsigned, void*, float);
    void f_1188280(unsigned p1);
};
void C_1188280::f_1188280(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 != 0) {
        unsigned x20_1 = (unsigned)x1;
        sub_11882f0(0, 1, nullptr, 1.0f);
        if ((int)x20_1 >= 2) {
            unsigned x20_29 = x20_1 - 1;
            unsigned x20_2 = 0;
            do {
                sub_11882f0(0, 1, nullptr, 1.0f);
                x20_2 = x20_2 + 1;
            } while (x20_2 != x20_29);
        }
    }
}
}

namespace at_1188d30 {
struct C_1188d30;
struct C_1188d30_1;
struct C_1188d30 {
    void f_1188d30(C_1188d30_1* x1);
    char _0[0x18];
    unsigned m18;
    char _1c[0x74];
    V4 m90;
    char _a0[0x30];
    V4 md0;
};
struct C_1188d30_1 {
    V4 m0;
};
void C_1188d30::f_1188d30(C_1188d30_1* x1) {
    m90 = x1->m0;
    V4 q0_2 = x1->m0;
    m18 = 1;
    md0 = q0_2;
}
}

namespace at_1188d50 {
struct C_1188d50;
struct C_1188d50_1;
struct C_1188d50 {
    void f_1188d50(unsigned p1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7);
    char _0[0x20];
    C_1188d50_1* m20;
};
struct C_1188d50_1 {
    void sub_11a5a00(void*, unsigned, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
};
void C_1188d50::f_1188d50(unsigned p1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    m20->sub_11a5a00(this, p1 & 1, x3, x4, x5, x6, x7, s0, s1, s2, s3, s4, s5, s6, s7);
}
}

namespace at_1188d70 {
struct C_1188d70;
struct C_1188d70_1;
struct C_1188d70 {
    unsigned long f_1188d70();
    char _0[0x238];
    C_1188d70_1* m238;
};
struct C_1188d70_1 {
    char _0[0x2a];
    unsigned char m2a;
};
unsigned long C_1188d70::f_1188d70() {
    return (unsigned long)m238->m2a;
}
}

namespace at_1188d80 {
struct C_1188d80;
struct C_1188d80_1;
struct C_1188d80 {
    unsigned long f_1188d80();
    C_1188d80_1* m0;
    unsigned m8;
};
struct C_1188d80_1 {
    char _0[0x2c];
    unsigned m2c;
};
unsigned long C_1188d80::f_1188d80() {
    C_1188d80_1* x8_1 = m0;
    if (x8_1) {
        return (unsigned long)((m8 == x8_1->m2c ? (char*)x8_1 : (char*)0));
    }
    return 0;
}
}

namespace at_11890f0 {
struct C_11890f0_2;
struct C_11890f0;
struct C_11890f0_3;
struct C_11890f0_1;
struct C_11890f0_2 {
    void sub_1199ae0(void*, void*);
};
struct C_11890f0 {
    void f_11890f0(void* x1);
    char _0[0x10];
    C_11890f0_1* m10;
    char _18[0x100];
    C_11890f0_2 m118;
};
struct C_11890f0_3 {
};
struct C_11890f0_1 {
    char _0[0x898];
    C_11890f0_3 m898;
};
void C_11890f0::f_11890f0(void* x1) {
    m118.sub_1199ae0(x1, &m10->m898);
}
}

namespace at_1189cf0 {
struct C_1189cf0_1;
struct C_1189cf0;
struct C_1189cf0_1 {
    void sub_1146c80();
};
struct C_1189cf0 {
    void f_1189cf0();
    unsigned char m0;
    char _1[0x35f];
    void* m360;
    char _368[0x8];
    C_1189cf0_1 m370;
};
void C_1189cf0::f_1189cf0() {
    if (m0 != 0) {
        m370.sub_1146c80();
        m360 = nullptr;
    }
}
}

namespace at_1189d20 {
struct C_1189d20;
struct C_1189d20_1;
struct C_1189d20_4;
struct C_1189d20_2;
struct C_1189d20_3;
struct C_1189d20 {
    unsigned sub_1189220(void*);
    unsigned f_1189d20(C_1189d20_2* x1);
    unsigned char m0;
    char _1[0xf];
    C_1189d20_1* m10;
    char _18[0x60];
    void* m78;
    char _80[0x2b0];
    unsigned m330;
    char _334[0xc];
    void* m340;
    void* m348;
    void* m350;
    void* m358;
};
struct C_1189d20_1 {
    char _0[0x8c8];
    void* m8c8;
    char _8d0[0x44];
    unsigned m914;
    int m918;
    unsigned m91c;
    unsigned m920;
};
struct C_1189d20_4 {
    void* sub_119d530(unsigned);
    unsigned char m0;
};
struct C_1189d20_2 {
    void* sub_119bd00(void*);
    char _0[0x10];
    void* m10;
    char _18[0x4a8];
    C_1189d20_4 m4c0;
    char _4c1[0x47];
    unsigned char m508;
    char _509[0x17];
    unsigned long m520;
};
struct C_1189d20_3 {
    void sub_1193dd0(void*, void*, void*, void*, void*, void*, void*, V4, V4, V4, V4, V4, V4, V4, V4);
};
extern C_1189d20_3 data_16d9767;
unsigned C_1189d20::f_1189d20(C_1189d20_2* x1) {
    V4 q0_1;
    V4 q1;
    V4 q2;
    V4 q3;
    V4 q4;
    V4 q5;
    V4 q6;
    V4 q7;
    unsigned x0_11;
    void* x0_2;
    void* x0_4;
    void* x0_6;
    void* x0_8;
    void* x1_1;
    unsigned x1_3;
    unsigned x1_4;
    void* x1_6;
    void* x2;
    void* x21_1;
    void* x3;
    void* x4;
    void* x5;
    void* x6;
    void* x7;
    C_1189d20_1* x8_4;
    C_1189d20_1* x8_5;
    unsigned long x8_6;
    unsigned x9_1;
    if (m0 == 0) {
        goto L1189d44;
    }
n1:;
    x0_11 = 1;
    goto L1189e38;
L1189d44:;
    if (x1->m4c0.m0 == 0 || x1->m508 == 0) {
        goto L1189e34;
    }
n3:;
    x8_4 = m10;
    x1_1 = x8_4->m8c8;
    x21_1 = x1->m10;
    if ((unsigned long)x1_1 == 0xfffffffffffffffful) {
        goto L1189d94;
    }
n4:;
    x9_1 = m330;
    if (x9_1 != 0 && (int)x9_1 < 4) {
        goto L1189d94;
    }
L1189d84:;
    x0_2 = x1->sub_119bd00(x1_1);
    x8_4 = m10;
    m78 = x0_2;
L1189d94:;
    m348 = nullptr;
    m350 = nullptr;
    x0_4 = x1->m4c0.sub_119d530(x8_4->m914);
    x8_5 = m10;
    m340 = x0_4;
    x1_3 = x8_5->m91c;
    if (x1_3 == 0xffffffff) {
        goto L1189dd4;
    }
n7:;
    x0_6 = x1->m4c0.sub_119d530(x1_3);
    m348 = x0_6;
    if (!x0_6) {
        goto L1189e28;
    }
n8:;
    x8_5 = m10;
L1189dd4:;
    x1_4 = x8_5->m920;
    if (x1_4 == 0xffffffff) {
        goto L1189df4;
    }
n9:;
    x0_8 = x1->m4c0.sub_119d530(x1_4);
    m350 = x0_8;
    if (!x0_8) {
        goto L1189e28;
    }
n10:;
    x8_5 = m10;
L1189df4:;
    x8_6 = (long)x8_5->m918;
    if ((unsigned)x8_6 == 0xffffffff) {
        goto L1189e0c;
    }
n11:;
    m358 = (void*)((char*)x1->m520 + (x8_6 << 6));
L1189e0c:;
    if (!(sub_1189220(x21_1) >> 0 & 1)) {
        goto L1189e34;
    }
n12:;
    x0_11 = 1;
    m0 = x0_11;
    goto L1189e38;
L1189e28:;
    data_16d9767.sub_1193dd0(x1_6, x2, x3, x4, x5, x6, x7, q0_1, q1, q2, q3, q4, q5, q6, q7);
L1189e34:;
    x0_11 = 0;
L1189e38:;
    return x0_11;
}
}

namespace at_118f5c0 {
struct C_118f5c0 {
    void sub_118e170(void*, void*, void*, unsigned, void*);
    void f_118f5c0(void* x1, void* x2, void* x3, unsigned p4, void* x5);
};
void C_118f5c0::f_118f5c0(void* x1, void* x2, void* x3, unsigned p4, void* x5) {
    sub_118e170(x1, x2, x3, p4 & 1, x5);
}
}

}
// family 0x1180020 _ZN3per10at_11800209C_11800209f_1180020Ev
// family 0x1180040 _ZN3per10at_11800409C_11800409f_1180040Ev
// family 0x11800b0 _ZN3per10at_11800b09f_11800b0EPNS0_11C_11800b0_0E
// family 0x1180840 _ZN3per10at_11808409C_11808409f_1180840Ev
// family 0x1180ec0 _ZN3per10at_1180ec09f_1180ec0EPNS0_11C_1180ec0_3Ej
// family 0x1180f70 _ZN3per10at_1180f709C_1180f709f_1180f70Ev
// family 0x1182270 _ZN3per10at_11822709C_11822709f_1182270Ev
// family 0x11822a0 _ZN3per10at_11822a09C_11822a09f_11822a0EPNS0_11C_11822a0_1E
// family 0x1182320 _ZN3per10at_11823209C_11823209f_1182320EPvS2_S2_S2_
// family 0x1182e50 _ZN3per10at_1182e509C_1182e509f_1182e50EPvS2_S2_S2_
// family 0x1186820 _ZN3per10at_11868209f_1186820EPvmS1_PNS0_11C_1186820_0E
// family 0x1186d10 _ZN3per10at_1186d109C_1186d109f_1186d10Ev
// family 0x11872e0 _ZN3per10at_11872e09C_11872e09f_11872e0Ef
// family 0x1187300 _ZN3per10at_11873009C_11873009f_1187300Ev
// family 0x1187330 _ZN3per10at_11873309C_11873309f_1187330Ev
// family 0x1187350 _ZN3per10at_11873509f_1187350EPNS0_11C_1187350_0E
// family 0x1187470 _ZN3per10at_11874709C_11874709f_1187470EPNS0_11C_1187470_2E
// family 0x11874c0 _ZN3per10at_11874c09C_11874c09f_11874c0Ev
// family 0x11879b0 _ZN3per10at_11879b09C_11879b09f_11879b0Ev
// family 0x1188200 _ZN3per10at_11882009C_11882009f_1188200Ev
// family 0x1188280 _ZN3per10at_11882809C_11882809f_1188280Ej
// family 0x1188d30 _ZN3per10at_1188d309C_1188d309f_1188d30EPNS0_11C_1188d30_1E
// family 0x1188d50 _ZN3per10at_1188d509C_1188d509f_1188d50EjPvS2_S2_S2_S2_S2_ffffffff
// family 0x1188d70 _ZN3per10at_1188d709C_1188d709f_1188d70Ev
// family 0x1188d80 _ZN3per10at_1188d809C_1188d809f_1188d80Ev
// family 0x11890f0 _ZN3per10at_11890f09C_11890f09f_11890f0EPv
// family 0x1189cf0 _ZN3per10at_1189cf09C_1189cf09f_1189cf0Ev
// family 0x1189d20 _ZN3per10at_1189d209C_1189d209f_1189d20EPNS0_11C_1189d20_2E
// family 0x118f5c0 _ZN3per10at_118f5c09C_118f5c09f_118f5c0EPvS2_S2_jS2_
