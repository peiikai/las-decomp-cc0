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

namespace per {
namespace at_11a04a0 {
struct C_11a04a0;
struct C_11a04a0_1;
struct C_11a04a0_2;
struct C_11a04a0_3;
struct C_11a04a0_4;
struct C_11a04a0_5;
struct C_11a04a0_6;
struct C_11a04a0_7;
struct C_11a04a0_8;
struct C_11a04a0_9;
struct C_11a04a0 {
    unsigned sub_11a05d0(void*, void*, void*, void*, void*);
    unsigned f_11a04a0(C_11a04a0_6* x1, C_11a04a0_7* x2, void* x3, C_11a04a0_8* x4);
};
struct C_11a04a0_1 {
    char _0[0x28];
    void* m28;
};
struct C_11a04a0_2 {
    char _0[0x8];
    void* m8;
};
struct C_11a04a0_3 {
    char _0[0x28];
    void* m28;
};
struct C_11a04a0_4 {
    char _0[0x28];
    void* m28;
};
struct C_11a04a0_5 {
    C_11a04a0_6* m0;
    C_11a04a0_7* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    C_11a04a0_8* m20;
};
struct C_11a04a0_6 {
    void sub_113ee30(void*, unsigned);
};
struct C_11a04a0_7 {
    void sub_1193dc0(unsigned);
    char _0[0x9];
    unsigned char m9;
    char _a[0x6];
    unsigned m10;
    char _14[0x224];
    C_11a04a0_9* m238;
    char _240[0x1a0];
    C_11a04a0_3* m3e0;
    C_11a04a0_1* m3e8;
    C_11a04a0_4* m3f0;
};
struct C_11a04a0_8 {
    char _0[0x14];
    unsigned m14;
};
struct C_11a04a0_9 {
    char _0[0x240];
    unsigned char m240;
};
unsigned C_11a04a0::f_11a04a0(C_11a04a0_6* x1, C_11a04a0_7* x2, void* x3, C_11a04a0_8* x4) {
    unsigned x0_10;
    C_11a04a0_1* x24_1;
    C_11a04a0_2* x24_2;
    C_11a04a0_3* x25_1;
    C_11a04a0_4* x8_5;
    void* x8_6;
    void* x8_7;
    void* x8_8;
    unsigned long x8_9;
    C_11a04a0_5 fr8;
    if (x2->m238->m240 == 0 && x2->m10 == 63) {
        goto L11a05b0;
    }
L11a04e8:;
    fr8.m0 = x1;
    fr8.m8 = x2;
    fr8.m10 = x4->m14;
    fr8.m18 = x3;
    fr8.m20 = x4;
    x8_5 = x2->m3f0;
    x25_1 = x2->m3e0;
    x24_1 = x2->m3e8;
    if (!x8_5) {
        goto L11a051c;
    }
n3:;
    x8_6 = x8_5->m28;
    if (x8_6 && ((unsigned (*)(unsigned long))x8_6)((unsigned long)&fr8) >> 0 & 1) {
        goto L11a0598;
    }
L11a051c:;
    if (!x25_1) {
        goto L11a0534;
    }
n6:;
    x8_7 = x25_1->m28;
    if (x8_7 && ((unsigned (*)(unsigned long))x8_7)((unsigned long)&fr8) >> 0 & 1) {
        goto L11a0598;
    }
L11a0534:;
    if (!x24_1) {
        goto L11a054c;
    }
n9:;
    x8_8 = x24_1->m28;
    if (x8_8 && ((unsigned (*)(unsigned long))x8_8)((unsigned long)&fr8) >> 0 & 1) {
        goto L11a0598;
    }
L11a054c:;
    x8_9 = x4->m14;
    if ((unsigned)x8_9 == 3) {
        goto L11a05a4;
    }
n12:;
    x24_2 = *(C_11a04a0_2**)((char*)((unsigned long)x2->m238 + (x8_9 << 3)) + 832);
    if (!x24_2) {
        goto L11a05a4;
    }
n13:;
    x1->sub_113ee30(x24_2->m8, 63);
    if (!(sub_11a05d0(x1, x2, x24_2, x3, x4) >> 0 & 1)) {
        goto L11a05b0;
    }
L11a0598:;
    x0_10 = 1;
    x2->m9 = x0_10;
    goto L11a05b4;
L11a05a4:;
    x2->sub_1193dc0(128);
L11a05b0:;
    x0_10 = 0;
L11a05b4:;
    return x0_10;
}
}

namespace at_11a1120 {
struct C_11a1120;
struct C_11a1120_1;
struct C_11a1120_2;
struct C_11a1120_3;
struct C_11a1120_4;
struct C_11a1120_5;
struct C_11a1120 {
    void f_11a1120();
    C_11a1120_1* m0;
};
struct C_11a1120_1 {
    char _0[0xa0];
    C_11a1120_3* ma0;
};
struct C_11a1120_2 {
    C_11a1120_4* m0;
};
struct C_11a1120_3 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11a1120_4 {
    C_11a1120_5* m0;
};
struct C_11a1120_5 {
    void sub_11a3c60(void*);
};
extern C_11a1120_2 data_1c95ca0;
void C_11a1120::f_11a1120() {
    C_11a1120_1* x1_1 = m0;
    if (x1_1->ma0->m752 != 0) {
        return;
    }
    data_1c95ca0.m0->m0->sub_11a3c60(x1_1);
}
}

namespace at_11a1150 {
struct C_11a1150;
struct C_11a1150_1;
struct C_11a1150_2;
struct C_11a1150_3;
struct C_11a1150_4;
struct C_11a1150_5;
struct C_11a1150 {
    unsigned f_11a1150();
    C_11a1150_3* m0;
    C_11a1150_1* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
};
struct C_11a1150_1 {
    char _0[0xa0];
    C_11a1150_4* ma0;
};
struct C_11a1150_2 {
    C_11a1150_5* m0;
};
struct C_11a1150_3 {
    void sub_11a4190(void*, void*, unsigned, void*, void*);
};
struct C_11a1150_4 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11a1150_5 {
    char _0[0x8];
    void* m8;
};
extern __attribute__((visibility("default"))) C_11a1150_2 slot_1c95ca0;
unsigned C_11a1150::f_11a1150() {
    C_11a1150_1* x2_1 = m8;
    if (x2_1->ma0->m752 != 0) {
        return 0;
    }
    m0->sub_11a4190(slot_1c95ca0.m0->m8, x2_1, m10, m18, m20);
    return 1;
}
}

namespace at_11a11a0 {
struct C_11a11a0;
struct C_11a11a0_9;
struct C_11a11a0_1;
struct C_11a11a0_2;
struct C_11a11a0_3;
struct C_11a11a0_4;
struct C_11a11a0_5;
struct C_11a11a0_6;
struct C_11a11a0_7;
struct C_11a11a0_8;
struct C_11a11a0_10;
struct C_11a11a0 {
    void f_11a11a0();
    C_11a11a0_1* m0;
};
struct C_11a11a0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_11a11a0_1 {
    char _0[0xa0];
    C_11a11a0_7* ma0;
    char _a8[0x190];
    C_11a11a0_8* m238;
    char _240[0x1d8];
    C_11a11a0_2* m418;
    char _420[0x408];
    C_11a11a0_9 m828;
    unsigned long m830;
    unsigned m838;
};
struct C_11a11a0_2 {
    char _0[0x10];
    unsigned char m10;
    char _11[0x7];
    C_11a11a0_3* m18;
};
struct C_11a11a0_3 {
    char _0[0x50];
    C_11a11a0_5* m50;
    char _58[0x10];
    C_11a11a0_3* m68;
    char _70[0x20];
    unsigned char m90;
};
struct C_11a11a0_4 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_11a11a0_5 {
    void sub_1193e00(unsigned);
};
struct C_11a11a0_6 {
    C_11a11a0_4* m0;
};
struct C_11a11a0_7 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11a11a0_8 {
    char _0[0x338];
    C_11a11a0_10* m338;
};
struct C_11a11a0_10 {
    char _0[0x18];
    float m18;
};
extern __attribute__((visibility("default"))) C_11a11a0_6 slot_1c95ca0;
void C_11a11a0::f_11a11a0() {
    C_11a11a0_1* x8_1 = m0;
    if (x8_1->ma0->m752 == 0) {
        C_11a11a0_2* x20_1 = x8_1->m418;
        if (x20_1) {
            x20_1->m10 = 0;
            C_11a11a0_1* x21_1 = m0;
            C_11a11a0_3* x22_1 = x20_1->m18;
            if (x22_1) {
                C_11a11a0_4* x23_1 = slot_1c95ca0.m0;
                do {
                    unsigned long x8_7 = (unsigned long)(unsigned)x21_1->m238->m338->m18 * 112;
                    C_11a11a0_5* x0_1 = x22_1->m50;
                    x21_1->m838 = x21_1->m838 - 1;
                    x21_1->m830 = x21_1->m830 - (x8_7 + 255 & 0xffffffff00ul);
                    x0_1->sub_1193e00(1);
                    x22_1->m50 = nullptr;
                    x22_1->m90 = 0;
                    x23_1->m2c = x23_1->m2c - 1;
                    x22_1 = x22_1->m68;
                } while (x22_1);
                x20_1->m18 = nullptr;
                x21_1 = m0;
            }
            itself(x21_1->m828).v3(x20_1);
            m0->m418 = nullptr;
        }
    }
}
}

namespace at_11a1290 {
struct C_11a1290;
struct C_11a1290_1;
struct C_11a1290_2;
struct C_11a1290_4;
struct C_11a1290_3;
struct C_11a1290 {
    void f_11a1290();
    void* m0;
    char _8[0x8];
    C_11a1290_2* m10;
    char _18[0x18];
    void* m30;
};
struct C_11a1290_1 {
    C_11a1290_3* m0;
};
struct C_11a1290_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_11a1290_4 {
};
struct C_11a1290_3 {
    char _0[0x10];
    C_11a1290_4 m10;
};
extern C_11a1290_1 data_1c95ca8;
void C_11a1290::f_11a1290() {
    m0 = &data_1c95ca8.m0->m10;
    m10->v3(m30);
    m30 = nullptr;
}
}

namespace at_11a12e0 {
struct C_11a12e0;
struct C_11a12e0_1;
struct C_11a12e0_2;
struct C_11a12e0_4;
struct C_11a12e0_3;
struct C_11a12e0 {
    void f_11a12e0();
    void* m0;
    char _8[0x8];
    C_11a12e0_2* m10;
    char _18[0x18];
    void* m30;
};
struct C_11a12e0_1 {
    C_11a12e0_3* m0;
};
struct C_11a12e0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_11a12e0_4 {
};
struct C_11a12e0_3 {
    char _0[0x10];
    C_11a12e0_4 m10;
};
extern C_11a12e0_1 data_1c95ca8;
void C_11a12e0::f_11a12e0() {
    m0 = &data_1c95ca8.m0->m10;
    m10->v3(m30);
    ::operator delete(this);
}
}

namespace at_11a14a0 {
struct C_11a14a0;
struct C_11a14a0_1;
struct C_11a14a0_2;
struct C_11a14a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void f_11a14a0();
};
struct C_11a14a0_1 {
    virtual void v0();
};
struct C_11a14a0_2 {
    C_11a14a0_1* m0;
};
extern __attribute__((visibility("default"))) C_11a14a0_2 slot_1c95ca0;
void C_11a14a0::f_11a14a0() {
    slot_1c95ca0.m0->v0();
    v3(slot_1c95ca0.m0);
    slot_1c95ca0.m0 = nullptr;
}
}

namespace at_11a4130 {
struct C_11a4130;
struct C_11a4130_1;
struct C_11a4130_2;
struct C_11a4130 {
    unsigned long f_11a4130();
    char _0[0x4c];
    float m4c;
    char _50[0x1e8];
    C_11a4130_1* m238;
};
struct C_11a4130_1 {
    char _0[0x338];
    C_11a4130_2* m338;
};
struct C_11a4130_2 {
    char _0[0x18];
    float m18;
};
unsigned long C_11a4130::f_11a4130() {
    float s0_1 = m238->m338->m18;
    float s1_1 = m4c;
    return (unsigned long)(unsigned)(int)(s1_1 > 1.0f ? s0_1 * s1_1 : s0_1);
}
}

namespace at_11a5550 {
struct C_11a5550;
struct C_11a5550_1;
struct C_11a5550_2;
struct C_11a5550_3;
struct C_11a5550 {
    void f_11a5550(C_11a5550_2* x1, unsigned p2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7);
    char _0[0x98];
    unsigned long m98;
};
struct C_11a5550_1 {
    void sub_119a550(unsigned, unsigned, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
};
struct C_11a5550_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_11a5550_3 {
    void sub_1193dd0(unsigned, unsigned, void*, void*, void*, void*, void*, V4, V4, V4, V4, V4, V4, V4, V4);
};
extern C_11a5550_3 data_16b738d;
void C_11a5550::f_11a5550(C_11a5550_2* x1, unsigned p2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    unsigned long x2 = p2;
    V4 q0 = vOne(s0);
    V4 q1 = vOne(s1);
    V4 q2 = vOne(s2);
    V4 q3 = vOne(s3);
    V4 q4 = vOne(s4);
    V4 q5 = vOne(s5);
    V4 q6 = vOne(s6);
    V4 q7 = vOne(s7);
    C_11a5550_1* x0_1 = *(C_11a5550_1**)((char*)m98 + ((long)(int)x2 << 3));
    if (!x0_1) {
        data_16b738d.sub_1193dd0((unsigned)x2, (unsigned)x2, x3, x4, x5, x6, x7, q0, q1, q2, q3, q4, q5, q6, q7);
        return;
    }
    x0_1->sub_119a550((unsigned)(unsigned long)x1, (unsigned)x2, x3, x4, x5, x6, x7, vGet(q0, 0), vGet(q1, 0), vGet(q2, 0), vGet(q3, 0), vGet(q4, 0), vGet(q5, 0), vGet(q6, 0), vGet(q7, 0));
    unsigned long x21_2 = (long)(int)x2 << 3;
    x1->v3(*(void**)((char*)m98 + x21_2));
    *(void**)((char*)m98 + x21_2) = nullptr;
}
}

namespace at_11a5760 {
struct C_11a5760;
struct C_11a5760_1;
struct C_11a5760 {
    void f_11a5760(C_11a5760_1* x1);
    char _0[0x8c0];
    void* m8c0;
};
struct C_11a5760_1 {
    char _0[0x98];
    void* m98;
};
void C_11a5760::f_11a5760(C_11a5760_1* x1) {
    x1->m98 = m8c0;
}
}

namespace at_11a5770 {
struct C_11a5770;
struct C_11a5770_1;
struct C_11a5770 {
    void f_11a5770(C_11a5770_1* x1);
    char _0[0x80];
    unsigned m80;
};
struct C_11a5770_1 {
    void sub_1190390();
};
void C_11a5770::f_11a5770(C_11a5770_1* x1) {
    x1->sub_1190390();
    m80 = m80 + 1;
}
}

namespace at_11a59e0 {
struct C_11a59e0 {
    void sub_11a57a0(void*, void*, void*, void*, unsigned, void*, unsigned, float, float, float, float, float, float, float, float);
    void f_11a59e0(void* x1, void* x2, void* x3, void* x4, void* x5, unsigned p6, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7);
};
void C_11a59e0::f_11a59e0(void* x1, void* x2, void* x3, void* x4, void* x5, unsigned p6, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    sub_11a57a0(x1, x2, x3, x4, 0, x5, p6 & 1, s0, s1, s2, s3, s4, s5, s6, s7);
}
}

namespace at_11a61e0 {
struct C_11a61e0_0;
struct C_11a61e0_1;
struct C_11a61e0_0 {
    char _0[0x1d0];
    C_11a61e0_0* m1d0;
};
struct C_11a61e0_1 {
    char _0[0x32];
    unsigned char m32;
};
float sub_11a5f90(void*, void*, unsigned, float);
void f_11a61e0(C_11a61e0_1* x0, unsigned p1, unsigned p2, float s0) {
    C_11a61e0_0* x21_1;
    if (x0->m32 != 0) {
        C_11a61e0_0* x1_1 = *(C_11a61e0_0**)((char*)((char*)x0 + ((long)(int)p1 << 3)) + 176);
        if (x1_1) {
            do {
                x21_1 = x1_1->m1d0;
                sub_11a5f90(x0, x1_1, p2, vGet(vOne(s0), 0));
                x1_1 = x21_1;
            } while (x21_1);
        }
    }
}
}

namespace at_11a65e0 {
struct C_11a65e0;
struct C_11a65e0_1;
struct C_11a65e0_2;
struct C_11a65e0_3;
struct C_11a65e0_4;
struct C_11a65e0_5;
struct C_11a65e0 {
    void f_11a65e0(void* x1, C_11a65e0_1* x2, unsigned p3, void* x4, void* x5);
    char _0[0x33];
    unsigned char m33;
    unsigned char m34;
    unsigned char m35;
};
struct C_11a65e0_1 {
    char _0[0x78];
    C_11a65e0_2* m78;
    char _80[0x18];
    C_11a65e0_3* m98;
    C_11a65e0_4* ma0;
    char _a8[0x190];
    C_11a65e0_5* m238;
};
struct C_11a65e0_2 {
    char _0[0x174];
    unsigned m174;
};
struct C_11a65e0_3 {
    void sub_11a00b0(void*, void*, void*, unsigned, unsigned, void*, unsigned);
    void sub_11a04a0(void*, void*, void*, void*);
};
struct C_11a65e0_4 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11a65e0_5 {
    char _0[0x358];
    void* m358;
};
void C_11a65e0::f_11a65e0(void* x1, C_11a65e0_1* x2, unsigned p3, void* x4, void* x5) {
    if (x2->ma0->m752 == 2 && m35 == 0 && m34 != 0) {
        unsigned x4_1 = x2->m78->m174;
        void* x8_7 = x2->m238->m358;
        x2->m98->sub_11a00b0(x1, x2, x8_7, x4_1, p3 & 1, x4, 1);
    }
    if (m33 != 0) {
        x2->m98->sub_11a04a0(x1, x2, x4, x5);
        return;
    }
}
}

namespace at_11a6700 {
struct C_11a6700;
struct C_11a6700_1;
struct C_11a6700 {
    unsigned long f_11a6700(void* x1, unsigned p2);
    char _0[0x98];
    unsigned long m98;
};
struct C_11a6700_1 {
    unsigned long sub_119bd50(void*);
    char _0[0x9];
    unsigned char m9;
};
unsigned long C_11a6700::f_11a6700(void* x1, unsigned p2) {
    C_11a6700_1* x0_1 = *(C_11a6700_1**)((char*)m98 + ((long)(int)p2 << 3));
    if (!x0_1 || x0_1->m9 == 0) {
        return 0xffffffff;
    }
    return x0_1->sub_119bd50(x1);
}
}

namespace at_11a6d70 {
struct C_11a6d70;
struct C_11a6d70_1;
struct C_11a6d70_3;
struct C_11a6d70_2;
struct C_11a6d70 {
    void f_11a6d70();
    void* m0;
};
struct C_11a6d70_1 {
    C_11a6d70_2* m0;
};
struct C_11a6d70_3 {
};
struct C_11a6d70_2 {
    char _0[0x10];
    C_11a6d70_3 m10;
};
extern C_11a6d70_1 data_1c95cf8;
void C_11a6d70::f_11a6d70() {
    m0 = &data_1c95cf8.m0->m10;
}
}

namespace at_11a6da0 {
struct C_11a6da0;
struct C_11a6da0_2;
struct C_11a6da0_1;
struct C_11a6da0 {
    void f_11a6da0(C_11a6da0_1* x1, void* x2);
    char _0[0x8];
    unsigned long m8;
    unsigned m10;
};
struct C_11a6da0_2 {
};
struct C_11a6da0_1 {
    void* sub_1193d90(void*, unsigned);
    char _0[0xff];
    C_11a6da0_2 mff;
};
void C_11a6da0::f_11a6da0(C_11a6da0_1* x1, void* x2) {
    if (x1->sub_1193d90(x2, 256)) {
        m8 = ((unsigned long)&x1->mff & 0xffffffffffffff00ul) + m8;
        m10 = m10 + 1;
    }
}
}

namespace at_11a6e00 {
struct C_11a6e00;
struct C_11a6e00_1;
struct C_11a6e00 {
    void f_11a6e00(C_11a6e00_1* x1);
    char _0[0x10];
    unsigned m10;
};
struct C_11a6e00_1 {
    void sub_1193e00(unsigned);
};
void C_11a6e00::f_11a6e00(C_11a6e00_1* x1) {
    m10 = m10 - 1;
    x1->sub_1193e00(1);
}
}

namespace at_11ac290 {
struct C_11ac290 {
    unsigned long f_11ac290();
    char _0[0xfc0];
    void* mfc0;
    void* mfc8;
    void* mfd0;
    void* mfd8;
    void* mfe0;
    void* mfe8;
    void* mff0;
    void* mff8;
    void* m1000;
    void* m1008;
    void* m1010;
};
extern __attribute__((visibility("default"))) char slot_1c95d10;
extern __attribute__((visibility("default"))) char slot_1c95d18;
extern __attribute__((visibility("default"))) char slot_1c95d20;
unsigned long C_11ac290::f_11ac290() {
    mfc0 = nullptr;
    mfc8 = &slot_1c95d10;
    mfe0 = nullptr;
    mfd8 = nullptr;
    mfd0 = nullptr;
    mfe8 = &slot_1c95d18;
    m1008 = nullptr;
    m1000 = nullptr;
    mff8 = nullptr;
    m1010 = &slot_1c95d20;
    mff0 = nullptr;
    return 1;
}
}

namespace at_11ac2f0 {
struct C_11ac2f0;
struct C_11ac2f0_1;
struct C_11ac2f0 {
    unsigned long f_11ac2f0();
    C_11ac2f0_1* m0;
    void* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
};
struct C_11ac2f0_1 {
    void sub_11ac330(void*, unsigned, void*, void*);
};
unsigned long C_11ac2f0::f_11ac2f0() {
    m0->sub_11ac330(m8, m10, m18, m20);
    return 1;
}
}

namespace at_11acc20 {
struct C_11acc20;
struct C_11acc20_1;
struct C_11acc20_2;
struct C_11acc20_3;
struct C_11acc20_4;
struct C_11acc20 {
    unsigned f_11acc20();
    void* m0;
    C_11acc20_1* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
};
struct C_11acc20_1 {
    char _0[0xa0];
    C_11acc20_3* ma0;
};
struct C_11acc20_2 {
    C_11acc20_4* m0;
};
struct C_11acc20_3 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11acc20_4 {
    void sub_11aedc0(void*, void*, unsigned, void*, void*);
};
extern __attribute__((visibility("default"))) C_11acc20_2 slot_1c95d28;
unsigned C_11acc20::f_11acc20() {
    C_11acc20_1* x2_1 = m8;
    if (x2_1->ma0->m752 != 0) {
        return 0;
    }
    slot_1c95d28.m0->sub_11aedc0(m0, x2_1, m10, m18, m20);
    return 1;
}
}

namespace at_11acc70 {
struct C_11acc70;
struct C_11acc70_1;
struct C_11acc70_2;
struct C_11acc70_3;
struct C_11acc70_4;
struct C_11acc70 {
    void f_11acc70();
    C_11acc70_1* m0;
};
struct C_11acc70_1 {
    char _0[0xa0];
    C_11acc70_3* ma0;
    char _a8[0x370];
    C_11acc70_2* m418;
    char _420[0x408];
    C_11acc70_4* m828;
};
struct C_11acc70_2 {
    char _0[0x20];
    unsigned char m20;
};
struct C_11acc70_3 {
    char _0[0x752];
    unsigned char m752;
};
struct C_11acc70_4 {
    char _0[0x18];
    void* m18;
};
void C_11acc70::f_11acc70() {
    C_11acc70_1* x8_1 = m0;
    if (x8_1->ma0->m752 == 0) {
        C_11acc70_2* x1_1 = x8_1->m418;
        if (x1_1) {
            x1_1->m20 = 0;
            C_11acc70_1* x8_2 = m0;
            void* x8_4 = x8_2->m828->m18;
            ((void (*)(unsigned long, unsigned long))x8_4)((unsigned long)&x8_2->m828, (unsigned long)x1_1);
            m0->m418 = nullptr;
        }
    }
}
}

namespace at_11acdf0 {
struct C_11acdf0;
struct C_11acdf0_1;
struct C_11acdf0_2;
struct C_11acdf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void f_11acdf0();
};
struct C_11acdf0_1 {
    virtual void v0();
};
struct C_11acdf0_2 {
    C_11acdf0_1* m0;
};
extern __attribute__((visibility("default"))) C_11acdf0_2 slot_1c95d28;
void C_11acdf0::f_11acdf0() {
    slot_1c95d28.m0->v0();
    v3(slot_1c95d28.m0);
    slot_1c95d28.m0 = nullptr;
}
}

namespace at_11af1e0 {
struct C_11af1e0 {
    void f_11af1e0();
    unsigned m0;
    char _4[0x4];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    char _28[0x8];
    unsigned char m30;
};
void C_11af1e0::f_11af1e0() {
    m0 = 0;
    m30 = 0;
    m18 = nullptr;
    m20 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
}
}

namespace at_11af270 {
struct C_11af270_0;
struct C_11af270_1;
struct C_11af270_3;
struct C_11af270_2;
struct C_11af270_0 {
    char _0[0x48];
    void* m48;
};
struct C_11af270_1 {
    char _0[0x1a0];
    void* m1a0;
    void* m1a8;
};
struct C_11af270_3 {
};
struct C_11af270_2 {
    int m0;
    unsigned m4;
    unsigned long m8;
    char _10[0x20];
    unsigned char m30;
    char _31[0x7];
    C_11af270_3 m38;
};
void* sub_113e540(void*);
void sub_113e560(void*);
void sub_113e570(void*, void*, void*);
void f_11af270(C_11af270_2* x0) {
    if (x0->m30 != 0) {
        unsigned long x8_2 = (long)x0->m0;
        unsigned long x10_1 = x0->m8;
        unsigned long x9_2 = *(unsigned long*)((char*)((unsigned long)x0 + (x8_2 << 3)) + 16);
        if (x10_1 < x9_2) {
            x0->m8 = x9_2;
        }
        C_11af270_0* x20_1 = (C_11af270_0*)(x8_2 * 432 + (unsigned long)&x0->m38);
        void* x2_1 = x20_1->m48;
        sub_113e570(x20_1, nullptr, x2_1);
        sub_113e560(x20_1);
        unsigned x8_3 = (unsigned)x0->m0;
        unsigned x9_3 = x0->m4;
        unsigned x9_5 = (x9_3 == 3 ? 3 : 2);
        unsigned x8_5 = x8_3 + 1 - (unsigned)((int)(x8_3 + 1) / (int)x9_5) * x9_5;
        C_11af270_1* x20_2 = (C_11af270_1*)((unsigned long)&x0->m38 + (long)(int)x8_5 * 432);
        x0->m0 = x8_5;
        x20_2->m1a0 = nullptr;
        x20_2->m1a8 = sub_113e540(x20_2);
        *(void**)((char*)((unsigned long)x0 + ((long)x0->m0 << 3)) + 16) = nullptr;
    }
}
}

namespace at_11af450 {
struct C_11af450;
struct C_11af450_1;
struct C_11af450 {
    unsigned long f_11af450(C_11af450_1* x1, void* x2);
    unsigned m0;
    unsigned m4;
};
struct C_11af450_1 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
unsigned long C_11af450::f_11af450(C_11af450_1* x1, void* x2) {
    m4 = x1->sub_1145cc0(0, 2, x2);
    m0 = x1->sub_1145cc0(4, 2, x2);
    return 1;
}
}

namespace at_11af940 {
struct C_11af940;
struct C_11af940_1;
struct C_11af940 {
    unsigned long f_11af940();
    char _0[0x8];
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
};
struct C_11af940_1 {
    unsigned long m0;
};
extern __attribute__((visibility("default"))) __attribute__((aligned(8))) C_11af940_1 slot_1c95d58;
unsigned long C_11af940::f_11af940() {
    unsigned long x8_1 = m8;
    unsigned long x8_3 = (unsigned long)m9 + (x8_1 << 2) + ((unsigned long)ma << 4);
    return (unsigned long)((unsigned long)((char*)slot_1c95d58.m0 + x8_3 * 168));
}
}

namespace at_11afa80 {
struct C_11afa80;
struct C_11afa80_1;
struct C_11afa80 {
    void f_11afa80(C_11afa80_1* x1, void* x2);
    unsigned m0;
    unsigned m4;
};
struct C_11afa80_1 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
void C_11afa80::f_11afa80(C_11afa80_1* x1, void* x2) {
    m0 = x1->sub_1145cc0(0, 3, x2);
    m4 = x1->sub_1145cc0(4, 3, x2);
}
}

namespace at_11afc10 {
struct C_11afc10_2;
struct C_11afc10;
struct C_11afc10_1;
struct C_11afc10_2 {
    void sub_1140650(void*);
};
struct C_11afc10 {
    void sub_113e500();
    void f_11afc10(void* x1, C_11afc10_1* x2);
    char _0[0x50];
    unsigned char m50;
    char _51[0x7];
    C_11afc10_2 m58;
    char _59[0x11f];
    void* m178;
};
struct C_11afc10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_11afc10::f_11afc10(void* x1, C_11afc10_1* x2) {
    if (m50 != 0) {
        sub_113e500();
        m58.sub_1140650(x1);
        void* x1_2 = m178;
        if (x1_2) {
            x2->v3(x1_2);
            m178 = nullptr;
        }
        m50 = 0;
    }
}
}

namespace at_11afc80 {
struct C_11afc80 {
    void f_11afc80();
    char _0[0x20];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
};
void C_11afc80::f_11afc80() {
    m20 = nullptr;
    m58 = nullptr;
    m30 = nullptr;
    m48 = nullptr;
    m40 = nullptr;
    m38 = nullptr;
    m50 = nullptr;
    m28 = nullptr;
}
}

namespace at_11afe00 {
struct C_11afe00;
struct C_11afe00_1;
struct C_11afe00 {
    void f_11afe00();
    void* m0;
    char _8[0x8];
    C_11afe00_1* m10;
};
struct C_11afe00_1 {
    void sub_1191140(void*, unsigned);
};
void C_11afe00::f_11afe00() {
    void* x1_1 = m0;
    if (x1_1) {
        m10->sub_1191140(x1_1, 0);
        m0 = nullptr;
    }
}
}

namespace at_11afe40 {
void* f_11afe40(unsigned long x0, unsigned p1) {
    return *(void**)((char*)(x0 + ((unsigned long)p1 << 3)) + 80);
}
}

namespace at_11afe60 {
unsigned long f_11afe60(unsigned long x0, unsigned p1) {
    return x0 + ((unsigned long)p1 << 4) + 32;
}
}

}
// family 0x11a04a0 _ZN3per10at_11a04a09C_11a04a09f_11a04a0EPNS0_11C_11a04a0_6EPNS0_11C_11a04a0_7EPvPNS0_11C_11a04a0_8E
// family 0x11a1120 _ZN3per10at_11a11209C_11a11209f_11a1120Ev
// family 0x11a1150 _ZN3per10at_11a11509C_11a11509f_11a1150Ev
// family 0x11a11a0 _ZN3per10at_11a11a09C_11a11a09f_11a11a0Ev
// family 0x11a1290 _ZN3per10at_11a12909C_11a12909f_11a1290Ev
// family 0x11a12e0 _ZN3per10at_11a12e09C_11a12e09f_11a12e0Ev
// family 0x11a14a0 _ZN3per10at_11a14a09C_11a14a09f_11a14a0Ev
// family 0x11a4130 _ZN3per10at_11a41309C_11a41309f_11a4130Ev
// family 0x11a5550 _ZN3per10at_11a55509C_11a55509f_11a5550EPNS0_11C_11a5550_2EjPvS4_S4_S4_S4_ffffffff
// family 0x11a5760 _ZN3per10at_11a57609C_11a57609f_11a5760EPNS0_11C_11a5760_1E
// family 0x11a5770 _ZN3per10at_11a57709C_11a57709f_11a5770EPNS0_11C_11a5770_1E
// family 0x11a59e0 _ZN3per10at_11a59e09C_11a59e09f_11a59e0EPvS2_S2_S2_S2_jffffffff
// family 0x11a61e0 _ZN3per10at_11a61e09f_11a61e0EPNS0_11C_11a61e0_1Ejjf
// family 0x11a65e0 _ZN3per10at_11a65e09C_11a65e09f_11a65e0EPvPNS0_11C_11a65e0_1EjS2_S2_
// family 0x11a6700 _ZN3per10at_11a67009C_11a67009f_11a6700EPvj
// family 0x11a6d70 _ZN3per10at_11a6d709C_11a6d709f_11a6d70Ev
// family 0x11a6da0 _ZN3per10at_11a6da09C_11a6da09f_11a6da0EPNS0_11C_11a6da0_1EPv
// family 0x11a6e00 _ZN3per10at_11a6e009C_11a6e009f_11a6e00EPNS0_11C_11a6e00_1E
// family 0x11ac290 _ZN3per10at_11ac2909C_11ac2909f_11ac290Ev
// family 0x11ac2f0 _ZN3per10at_11ac2f09C_11ac2f09f_11ac2f0Ev
// family 0x11acc20 _ZN3per10at_11acc209C_11acc209f_11acc20Ev
// family 0x11acc70 _ZN3per10at_11acc709C_11acc709f_11acc70Ev
// family 0x11acdf0 _ZN3per10at_11acdf09C_11acdf09f_11acdf0Ev
// family 0x11af1e0 _ZN3per10at_11af1e09C_11af1e09f_11af1e0Ev
// family 0x11af270 _ZN3per10at_11af2709f_11af270EPNS0_11C_11af270_2E
// family 0x11af450 _ZN3per10at_11af4509C_11af4509f_11af450EPNS0_11C_11af450_1EPv
// family 0x11af940 _ZN3per10at_11af9409C_11af9409f_11af940Ev
// family 0x11afa80 _ZN3per10at_11afa809C_11afa809f_11afa80EPNS0_11C_11afa80_1EPv
// family 0x11afc10 _ZN3per10at_11afc109C_11afc109f_11afc10EPvPNS0_11C_11afc10_1E
// family 0x11afc80 _ZN3per10at_11afc809C_11afc809f_11afc80Ev
// family 0x11afe00 _ZN3per10at_11afe009C_11afe009f_11afe00Ev
// family 0x11afe40 _ZN3per10at_11afe409f_11afe40Emj
// family 0x11afe60 _ZN3per10at_11afe609f_11afe60Emj
