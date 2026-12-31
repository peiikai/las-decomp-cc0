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
#include "actor/holds.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { ~recursive_mutex(); };
}}

namespace per {
namespace at_f70090 {
struct C_f70090_2;
struct C_f70090;
struct C_f70090_1;
struct C_f70090_3;
struct C_f70090_2 {
    unsigned m0;
    char _4[0x17c];
};
struct C_f70090 {
    unsigned sub_0f6fd90(unsigned);
    void sub_0f6fe60(unsigned, unsigned);
    void sub_0f701a0();
    void sub_0f70210();
    void f_f70090(unsigned long x1, unsigned p2);
    char _0[0x148];
    C_f70090_1* m148;
    char _150[0xba0];
    C_f70090_2 mcf0;
    char _e70[0x688];
    unsigned m14f8;
    unsigned m14fc;
    char _1500[0x8];
    int m1508;
    unsigned m150c;
    unsigned m1510;
};
struct C_f70090_1 {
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
    virtual void v26(float);
};
struct C_f70090_3 {
    void sub_0f72080();
    char _0[0x180];
};
extern char data_17026f0;
void C_f70090::f_f70090(unsigned long x1, unsigned p2) {
    unsigned t7;
    unsigned t8;
    unsigned x0_3;
    C_f70090_1* x0_4;
    unsigned long x10_1;
    C_f70090_2* x11_1;
    C_f70090_3* x21_1;
    unsigned long x22_1;
    unsigned x2_1;
    unsigned x8_3;
    unsigned long x9_1;
    unsigned x9_3;
    x2_1 = *(unsigned*)((char*)&data_17026f0 + ((long)(int)p2 << 2));
    x9_1 = (long)m1508;
    if ((int)x9_1 >= 1) {
        x10_1 = 0;
        x11_1 = &mcf0;
        x8_3 = 0xffffffff;
        do {
            if (x11_1->m0 != p2) {
                x10_1 = x10_1 + 1;
                x11_1 = x11_1 + 1;
                if ((long)x10_1 >= (long)x9_1) {
                    break;
                }
                continue;
            }
            x8_3 = (unsigned)x10_1;
            break;
        } while (1);
    } else {
        x8_3 = 0xffffffff;
    }
    t7 = m14f8;
    m1510 = x8_3;
    if (x2_1 == t7) {
        x9_3 = m150c;
        t8 = x8_3;
        if (t8 == x9_3) {
Lf7010c:;
            sub_0f6fe60((unsigned)x1, x2_1);
            x0_3 = sub_0f6fd90(p2);
            m150c = x0_3;
            x0_4 = m148;
            x0_4->v26((float)(int)x0_3);
        } else {
            if ((int)t8 > (int)x9_3) {
                sub_0f701a0();
            } else {
                sub_0f70210();
            }
            if ((int)(unsigned)m1508 >= 1) {
                x22_1 = 0;
                x21_1 = &(*(C_f70090_3*)((char*)this + 2952));
                do {
                    x21_1->sub_0f72080();
                    x22_1 = x22_1 + 1;
                    x21_1 = x21_1 + 1;
                } while ((long)x22_1 < (long)m1508);
            }
        }
    } else {
        goto Lf7010c;
    }
    m14fc = p2;
}
}

namespace at_f701a0 {
struct C_f701a0_3;
struct C_f701a0_4;
struct C_f701a0;
struct C_f701a0_1;
struct C_f701a0_2;
struct C_f701a0_5;
struct C_f701a0_6;
struct C_f701a0_3 {
};
struct C_f701a0_4 {
    void sub_0f63830(void*, void*);
};
struct C_f701a0 {
    void f_f701a0();
    char _0[0x150];
    C_f701a0_3 m150;
    char _151[0xf];
    C_f701a0_1* m160;
    char _168[0x10];
    C_f701a0_2* m178;
    C_f701a0_4 m180;
};
struct C_f701a0_1 {
    C_f701a0_5* m0;
};
struct C_f701a0_2 {
    C_f701a0_6* m0;
};
struct C_f701a0_5 {
    char _0[0x20];
    void* m20;
    char _28[0x98];
    void* mc0;
};
struct C_f701a0_6 {
    char _0[0x20];
    void* m20;
};
void C_f701a0::f_f701a0() {
    void* x20_1 = &m150;
    C_f701a0_1* x0_1 = m160;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 1);
    C_f701a0_2* x0_2 = m178;
    void* x8_4 = x0_2->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 0);
    C_f701a0_1* x0_3 = m160;
    void* x8_6 = x0_3->m0->mc0;
    ((void (*)(unsigned long, float))x8_6)((unsigned long)x0_3, 1.0f);
    m180.sub_0f63830(x20_1, m160);
}
}

namespace at_f70210 {
struct C_f70210_3;
struct C_f70210_4;
struct C_f70210;
struct C_f70210_1;
struct C_f70210_2;
struct C_f70210_5;
struct C_f70210_6;
struct C_f70210_3 {
};
struct C_f70210_4 {
    void sub_0f63830(void*, void*);
};
struct C_f70210 {
    void f_f70210();
    char _0[0x160];
    C_f70210_1* m160;
    C_f70210_3 m168;
    char _169[0xf];
    C_f70210_2* m178;
    C_f70210_4 m180;
};
struct C_f70210_1 {
    C_f70210_5* m0;
};
struct C_f70210_2 {
    C_f70210_6* m0;
};
struct C_f70210_5 {
    char _0[0x20];
    void* m20;
};
struct C_f70210_6 {
    char _0[0x20];
    void* m20;
    char _28[0x98];
    void* mc0;
};
void C_f70210::f_f70210() {
    C_f70210_1* x0_1 = m160;
    void* x8_2 = x0_1->m0->m20;
    ((void (*)(unsigned long, unsigned))x8_2)((unsigned long)x0_1, 0);
    C_f70210_2* x0_2 = m178;
    void* x8_4 = x0_2->m0->m20;
    void* x20_1 = &m168;
    ((float (*)(unsigned long, unsigned))x8_4)((unsigned long)x0_2, 1);
    C_f70210_2* x0_3 = m178;
    void* x8_6 = x0_3->m0->mc0;
    ((void (*)(unsigned long, float))x8_6)((unsigned long)x0_3, 1.0f);
    m180.sub_0f63830(x20_1, m178);
}
}

namespace at_f70630 {
struct C_f70630_1;
struct C_f70630_2;
struct C_f70630_3;
struct C_f70630_4;
struct C_f70630_5;
struct C_f70630_6;
struct C_f70630_7;
struct C_f70630_8;
struct C_f70630_9;
struct C_f70630_10;
struct C_f70630_11;
struct C_f70630_12;
struct C_f70630_13;
struct C_f70630;
struct C_f70630_1 {
    void sub_0f70f70();
};
struct C_f70630_2 {
    void sub_0f70f70();
};
struct C_f70630_3 {
    void sub_0f70f70();
};
struct C_f70630_4 {
    void sub_0f70f70();
};
struct C_f70630_5 {
    void sub_0f70f70();
};
struct C_f70630_6 {
    void sub_0f70f70();
};
struct C_f70630_7 {
    void sub_0f70f70();
};
struct C_f70630_8 {
    void sub_0f720f0();
};
struct C_f70630_9 {
    void sub_0f720f0();
};
struct C_f70630_10 {
    void sub_0f720f0();
};
struct C_f70630_11 {
    void sub_0f720f0();
};
struct C_f70630_12 {
    void sub_0f720f0();
};
struct C_f70630_13 {
    void sub_0f720f0();
};
struct C_f70630 {
    void f_f70630();
    char _0[0x1b0];
    C_f70630_1 m1b0;
    char _1b1[0x167];
    C_f70630_2 m318;
    char _319[0x167];
    C_f70630_3 m480;
    char _481[0x167];
    C_f70630_4 m5e8;
    char _5e9[0x167];
    C_f70630_5 m750;
    char _751[0x167];
    C_f70630_6 m8b8;
    char _8b9[0x167];
    C_f70630_7 ma20;
    char _a21[0x167];
    C_f70630_8 mb88;
    char _b89[0x17f];
    C_f70630_9 md08;
    char _d09[0x17f];
    C_f70630_10 me88;
    char _e89[0x17f];
    C_f70630_11 m1008;
    char _1009[0x17f];
    C_f70630_12 m1188;
    char _1189[0x17f];
    C_f70630_13 m1308;
    char _1309[0x1f7];
    unsigned long m1500;
};
void C_f70630::f_f70630() {
    m1b0.sub_0f70f70();
    m318.sub_0f70f70();
    m480.sub_0f70f70();
    m5e8.sub_0f70f70();
    m750.sub_0f70f70();
    m8b8.sub_0f70f70();
    ma20.sub_0f70f70();
    mb88.sub_0f720f0();
    md08.sub_0f720f0();
    me88.sub_0f720f0();
    m1008.sub_0f720f0();
    m1188.sub_0f720f0();
    m1308.sub_0f720f0();
    m1500 = 0x1200000007ul;
}
}

namespace at_f70e10 {
struct C_f70e10;
struct C_f70e10_1;
struct C_f70e10_2;
struct C_f70e10_3;
struct C_f70e10_4;
struct C_f70e10 {
    void f_f70e10();
    char _0[0xa0];
    C_f70e10_1* ma0;
    char _a8[0x10];
    C_f70e10_3* mb8;
    char _c0[0x28];
    C_f70e10_2* me8;
    char _f0[0x10];
    C_f70e10_4* m100;
};
struct C_f70e10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f70e10_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
    unsigned char m24;
};
struct C_f70e10_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f70e10_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f70e10::f_f70e10() {
    C_f70e10_1* x0_1 = ma0;
    if (x0_1->m24 != 0) {
        float s8_1 = x0_1->m20;
        float s0_1 = (float)(x0_1->sub_114c910() & 65535);
        if (s8_1 == s0_1) {
            ma0->v4(0, s0_1);
            mb8->v4(1);
            mb8->v24(1.0f);
        }
    }
    C_f70e10_2* x0_6 = me8;
    if (x0_6->m24 != 0) {
        float s8_2 = x0_6->m20;
        float s0_3 = (float)(x0_6->sub_114c910() & 65535);
        if (s8_2 == s0_3) {
            me8->v4(0, s0_3);
            m100->v4(1);
            m100->v24(1.0f);
            return;
        }
        return;
    }
}
}

namespace at_f710d0 {
struct C_f710d0;
struct C_f710d0_1;
struct C_f710d0_2;
struct C_f710d0_3;
struct C_f710d0 {
    void f_f710d0();
    char _0[0xe8];
    C_f710d0_1* me8;
    char _f0[0x10];
    C_f710d0_2* m100;
    char _108[0x10];
    C_f710d0_3* m118;
};
struct C_f710d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f710d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f710d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
    char _8[0x1c];
    unsigned char m24;
};
void C_f710d0::f_f710d0() {
    if (m118->m24 != 0) {
        me8->v4(1);
        m100->v4(0);
        m118->v4(0);
        me8->v24(1.0f);
        return;
    }
}
}

namespace at_f722d0 {
struct C_f722d0;
struct C_f722d0_1;
struct C_f722d0_2;
struct C_f722d0_3;
struct C_f722d0 {
    void f_f722d0(float s0);
    char _0[0xa0];
    C_f722d0_1* ma0;
    char _a8[0x10];
    C_f722d0_2* mb8;
    char _c0[0x10];
    C_f722d0_3* md0;
};
struct C_f722d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
};
struct C_f722d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
    char _8[0x18];
    float m20;
};
struct C_f722d0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f722d0::f_f722d0(float s0) {
    ma0->v4(0, s0);
    mb8->v4(1);
    md0->v4(0);
    mb8->v24(1.0f);
    mb8->m20 = s0;
}
}

namespace at_f73100 {
struct C_f73100_3;
struct C_f73100_6;
struct C_f73100;
struct C_f73100_1;
struct C_f73100_2;
struct C_f73100_4;
struct C_f73100_5;
struct C_f73100_3 {
    void sub_0f8c980(void*);
};
struct C_f73100_6 {
};
struct C_f73100 {
    void f_f73100(C_f73100_4* x1, unsigned p2);
    char _0[0x90];
    C_f73100_3 m90;
    char _91[0xf];
    C_f73100_5* ma0;
    char _a8[0x4d8];
    C_f73100_6 m580;
};
struct C_f73100_1 {
    bool sub_0f34160(void*, void*, unsigned);
    unsigned long m0;
    unsigned long m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
};
struct C_f73100_2 {
    char _0[0x8];
    unsigned long m8;
    unsigned m10;
};
struct C_f73100_4 {
    char _0[0x1590];
    Owner* m1590;
    C_f73100_2* m1598;
};
struct C_f73100_5 {
    void sub_10de6f0(void*);
};
unsigned long lib___builtin_strlen(unsigned long) __asm__("__builtin_strlen");
extern char data_16d45a4;
void C_f73100::f_f73100(C_f73100_4* x1, unsigned p2) {
    C_f73100_1 fr8;
    Owner* x19_1 = x1->m1590;
    if (x19_1) {
        x19_1->__add_shared();
    }
    C_f73100_2* x9_2 = x1->m1598;
    HOLDS((unsigned long)x19_1);
    if (x9_2->m10 != 0) {
        unsigned long x0_1 = x9_2->m8;
        C_f73100_3* x20_2 = &m90;
        fr8.m0 = x0_1;
        if (x0_1 != 0) {
            x0_1 = __builtin_strlen((char*)(void*)x0_1);
        }
        fr8.m8 = x0_1;
        x20_2->sub_0f8c980(&fr8);
    } else {
        if ((unsigned long)p2 >> 0 & 1) {
            C_f73100_3* x0_3 = &m90;
            fr8.m0 = (unsigned long)(&data_16d45a4);
            fr8.m8 = 17;
            x0_3->sub_0f8c980(&fr8);
        } else {
            void* x1_3 = &m580;
            fr8.m38 = nullptr;
            fr8.m40 = nullptr;
            fr8.m28 = nullptr;
            fr8.m30 = nullptr;
            fr8.m0 = 0;
            fr8.m18 = nullptr;
            fr8.m20 = nullptr;
            fr8.m8 = 0;
            fr8.m10 = nullptr;
            bool x0_5 = fr8.sub_0f34160(x1_3, x1, 1);
            if (x0_5) {
                ma0->sub_10de6f0(&fr8);
            }
        }
    }
}
}

namespace at_f73270 {
struct C_f73270_4;
struct C_f73270_5;
struct C_f73270_6;
struct C_f73270_2;
struct C_f73270_3;
struct C_f73270;
struct C_f73270_1;
struct C_f73270_4 {
    void sub_0f764e0(unsigned);
};
struct C_f73270_5 {
    void sub_0f76460(unsigned);
    void sub_0f764e0(unsigned);
};
struct C_f73270_6 {
    void sub_0f764e0(unsigned);
};
struct C_f73270_2 {
    void sub_0f78b00();
    void sub_0f78b60();
};
struct C_f73270_3 {
    void sub_0f78b00();
    void sub_0f78b60();
};
struct C_f73270 {
    void f_f73270(C_f73270_1* x1);
    char _0[0x138];
    C_f73270_2 m138;
    char _139[0xc7];
    C_f73270_3 m200;
    char _201[0xc7];
    C_f73270_4 m2c8;
    char _2c9[0xdf];
    C_f73270_5 m3a8;
    char _3a9[0xdf];
    C_f73270_6 m488;
};
struct C_f73270_1 {
    unsigned sub_0cd8240();
    unsigned sub_0cdbb70();
    unsigned sub_0cdbe70();
    unsigned sub_0cdc020();
    unsigned sub_0cdd470();
};
void C_f73270::f_f73270(C_f73270_1* x1) {
    m2c8.sub_0f764e0(x1->sub_0cdc020());
    m3a8.sub_0f764e0(x1->sub_0cdd470());
    m488.sub_0f764e0(x1->sub_0cd8240());
    unsigned t1 = x1->sub_0cdd470();
    m3a8.sub_0f76460(t1 >= x1->sub_0cdc020());
    if (x1->sub_0cdbe70() != 0) {
        m138.sub_0f78b00();
    } else {
        m138.sub_0f78b60();
    }
    if (x1->sub_0cdbb70() != 0) {
        m200.sub_0f78b00();
        return;
    }
    m200.sub_0f78b60();
}
}

namespace at_f74260 {
struct C_f74260_3;
struct C_f74260_4;
struct C_f74260_5;
struct C_f74260;
struct C_f74260_1;
struct C_f74260_2;
struct C_f74260_3 {
    void sub_0f39d80();
};
struct C_f74260_4 {
    void sub_0f39d80();
};
struct C_f74260_5 {
    void sub_0f39d80();
};
struct C_f74260 {
    void sub_0f74950(unsigned);
    void f_f74260();
    char _0[0x210];
    C_f74260_1* m210;
    char _218[0x10];
    C_f74260_2* m228;
    char _230[0x60];
    C_f74260_3 m290;
    char _291[0xef];
    C_f74260_4 m380;
    char _381[0xef];
    C_f74260_5 m470;
};
struct C_f74260_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f74260_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f74260::f_f74260() {
    m210->v4(1);
    m228->v4(0);
    m210->v24(1.0f);
    m290.sub_0f39d80();
    m380.sub_0f39d80();
    m470.sub_0f39d80();
    sub_0f74950(0);
}
}

namespace at_f747b0 {
struct C_f747b0_0;
struct C_f747b0_2;
struct C_f747b0_1;
struct C_f747b0_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f747b0_2 {
};
struct C_f747b0_1 {
    char _0[0x90];
    C_f747b0_2 m90;
    char _91[0x72f];
    int m7c0;
};
void sub_0f74000(void*, unsigned);
void f_f747b0(C_f747b0_1* x0) {
    C_f747b0_0* x0_1 = *(C_f747b0_0**)((char*)((long)x0->m7c0 * 240 + (unsigned long)x0) + 864);
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0f74000(&x0->m90, 4);
        return;
    }
}
}

namespace at_f74820 {
struct C_f74820;
struct C_f74820_1;
struct C_f74820_2;
struct C_f74820 {
    void f_f74820();
    char _0[0x210];
    C_f74820_1* m210;
    char _218[0x10];
    C_f74820_2* m228;
};
struct C_f74820_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f74820_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f74820::f_f74820() {
    m210->v4(0);
    m228->v4(1);
    m228->v24(1.0f);
}
}

namespace at_f74880 {
struct C_f74880_3;
struct C_f74880;
struct C_f74880_1;
struct C_f74880_2;
struct C_f74880_3 {
    void sub_0f74000(unsigned);
};
struct C_f74880 {
    void f_f74880();
    char _0[0x90];
    C_f74880_3 m90;
    char _91[0x197];
    C_f74880_1* m228;
    char _230[0x580];
    C_f74880_2* m7b0;
    char _7b8[0x8];
    unsigned m7c0;
};
struct C_f74880_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f74880_2 {
    void sub_0f748f0(unsigned);
};
void C_f74880::f_f74880() {
    C_f74880_1* x0_1 = m228;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        C_f74880_2* x0_3 = m7b0;
        if (x0_3) {
            x0_3->sub_0f748f0(m7c0);
        }
        m90.sub_0f74000(0);
        return;
    }
}
}

namespace at_f74950 {
struct C_f74950_1;
struct C_f74950_2;
struct C_f74950_3;
struct C_f74950;
struct C_f74950_1 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f74950_2 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f74950_3 {
    void sub_0f39d10();
    void sub_0f39d80();
};
struct C_f74950 {
    void f_f74950(unsigned p1);
    char _0[0x290];
    C_f74950_1 m290;
    char _291[0xef];
    C_f74950_2 m380;
    char _381[0xef];
    C_f74950_3 m470;
    char _471[0x34f];
    unsigned m7c0;
};
void C_f74950::f_f74950(unsigned p1) {
    unsigned long x1 = p1;
    if ((unsigned)x1 <= 2) {
        m7c0 = (unsigned)x1;
        if ((unsigned)x1 != 0) {
            m290.sub_0f39d80();
            if ((unsigned)x1 == 1) {
                m380.sub_0f39d10();
                m470.sub_0f39d80();
                return;
            }
            m380.sub_0f39d80();
            m470.sub_0f39d10();
            return;
        }
        m290.sub_0f39d10();
        m380.sub_0f39d80();
        m470.sub_0f39d80();
        return;
    }
}
}

namespace at_f74c90 {
struct C_f74c90_0;
struct C_f74c90_1;
struct C_f74c90_2;
struct C_f74c90_0 {
    void sub_0903250(unsigned long, void*);
    void* m0;
    Owner* m8;
    char _10[0x8];
};
struct C_f74c90_1 {
    void sub_0f39e60(void*);
};
struct C_f74c90_2 {
    unsigned long m0;
};
void sub_0900a10(unsigned long);
void sub_0901310(unsigned);
extern C_f74c90_2 data_1cb2db8;
void f_f74c90(unsigned long x0, unsigned p1, void* x2) {
    unsigned long x0_6;
    Owner* x19_2;
    unsigned long x22_1;
    unsigned long x23_1;
    C_f74c90_0 fr8;
    x22_1 = data_1cb2db8.m0;
    if (x22_1 == 0) {
        x0_6 = (unsigned long)::operator new(88);
        x22_1 = x0_6;
        {
        auto c12_ = [&]() INLINE {
            ::operator delete((void*)x22_1);
        };
        Guard<decltype(c12_)> c12{c12_, true};
        sub_0901310((unsigned)x0_6);
        c12.on = false;
        }
        x23_1 = data_1cb2db8.m0;
        data_1cb2db8.m0 = x22_1;
        if (x23_1 != 0) {
            sub_0900a10(x23_1);
            ::operator delete((void*)x23_1);
            x22_1 = data_1cb2db8.m0;
        }
    }
    fr8.sub_0903250(x22_1, x2);
    if (fr8.m0) {
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_2e = fr8.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        (*(C_f74c90_1**)((char*)((char*)x0 + (long)(int)p1 * 240) + 888))->sub_0f39e60(&fr8);
        c11.on = false;
        }
    }
    x19_2 = fr8.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f74f20 {
struct C_f74f20_6;
struct C_f74f20_3;
struct C_f74f20;
struct C_f74f20_1;
struct C_f74f20_2;
struct C_f74f20_4;
struct C_f74f20_5;
struct C_f74f20_6 {
    void sub_0f75090(void*);
};
struct C_f74f20_3 {
    float sub_0f74000(unsigned);
};
struct C_f74f20 {
    void sub_0f74c90(unsigned, void*);
    float f_f74f20(void* x1, void* x2, void* x3);
    char _0[0x90];
    C_f74f20_3 m90;
    char _91[0x1af];
    C_f74f20_4* m240;
    char _248[0x40];
    C_f74f20_5* m288;
    char _290[0x500];
    C_f74f20_6 m790;
    char _791[0x33];
    unsigned m7c4;
};
struct C_f74f20_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f74f20_2 {
    void sub_0f75020(void*);
    char _0[0x20];
    C_f74f20_1* m20;
    char _28[0x8];
};
struct C_f74f20_4 {
    char _0[0x20];
    float m20;
};
struct C_f74f20_5 {
    void sub_117a160();
};
float C_f74f20::f_f74f20(void* x1, void* x2, void* x3) {
    C_f74f20_1* x0_5p;
    C_f74f20_2 fr0;
    m7c4 = 2;
    sub_0f74c90(0, x1);
    sub_0f74c90(1, x2);
    m240->m20 = (float)bits<int>(*(float*)&m7c4) + -1.0f;
    m288->sub_117a160();
    fr0.sub_0f75020(x3);
    {
    auto c4_ = [&]() INLINE {
        C_f74f20_1* x0_8e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_8e) {
            x0_8e->v4();
        } else {
            if (x0_8e) {
                x0_8e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    m790.sub_0f75090(&fr0);
    c4.on = false;
    }
    x0_5p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_5p) {
        if (x0_5p) {
            x0_5p->v5();
        }
    } else {
        x0_5p->v4();
    }
    return m90.sub_0f74000(1);
}
}

namespace at_f75250 {
struct C_f75250_6;
struct C_f75250_3;
struct C_f75250;
struct C_f75250_1;
struct C_f75250_2;
struct C_f75250_4;
struct C_f75250_5;
struct C_f75250_6 {
    void sub_0f75090(void*);
};
struct C_f75250_3 {
    float sub_0f74000(unsigned);
};
struct C_f75250 {
    void sub_0f74c90(unsigned, void*);
    float f_f75250(void* x1, void* x2, void* x3, void* x4);
    char _0[0x90];
    C_f75250_3 m90;
    char _91[0x1af];
    C_f75250_4* m240;
    char _248[0x40];
    C_f75250_5* m288;
    char _290[0x500];
    C_f75250_6 m790;
    char _791[0x33];
    unsigned m7c4;
};
struct C_f75250_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_f75250_2 {
    void sub_0f75020(void*);
    char _0[0x20];
    C_f75250_1* m20;
    char _28[0x8];
};
struct C_f75250_4 {
    char _0[0x20];
    float m20;
};
struct C_f75250_5 {
    void sub_117a160();
};
float C_f75250::f_f75250(void* x1, void* x2, void* x3, void* x4) {
    C_f75250_1* x0_6p;
    C_f75250_2 fr0;
    m7c4 = 3;
    sub_0f74c90(0, x1);
    sub_0f74c90(1, x2);
    sub_0f74c90(2, x3);
    m240->m20 = (float)bits<int>(*(float*)&m7c4) + -1.0f;
    m288->sub_117a160();
    fr0.sub_0f75020(x4);
    {
    auto c4_ = [&]() INLINE {
        C_f75250_1* x0_9e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_9e) {
            x0_9e->v4();
        } else {
            if (x0_9e) {
                x0_9e->v5();
            }
        }
    };
    Guard<decltype(c4_)> c4{c4_, true};
    m790.sub_0f75090(&fr0);
    c4.on = false;
    }
    x0_6p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_6p) {
        if (x0_6p) {
            x0_6p->v5();
        }
    } else {
        x0_6p->v4();
    }
    return m90.sub_0f74000(1);
}
}

namespace at_f768d0 {
struct C_f768d0_1;
struct C_f768d0;
struct C_f768d0_1 {
    void sub_0eca9e0();
};
struct C_f768d0 {
    void sub_0e5ada0();
    void f_f768d0();
    void* m0;
    char _8[0x88];
    C_f768d0_1 m90;
};
extern char data_1c2f728;
void C_f768d0::f_f768d0() {
    m0 = &data_1c2f728;
    m90.sub_0eca9e0();
    sub_0e5ada0();
}
}

namespace at_f76900 {
struct C_f76900_1;
struct C_f76900;
struct C_f76900_1 {
    void sub_0eca9e0();
};
struct C_f76900 {
    void sub_0e5ada0();
    void f_f76900();
    void* m0;
    char _8[0x88];
    C_f76900_1 m90;
};
extern char data_1c2f728;
void C_f76900::f_f76900() {
    m0 = &data_1c2f728;
    m90.sub_0eca9e0();
    sub_0e5ada0();
    ::operator delete(this);
}
}

namespace at_f76ec0 {
struct C_f76ec0 {
    void f_f76ec0();
    void* m0;
    void* m8;
    void* m10;
};
void C_f76ec0::f_f76ec0() {
    void* x21_1 = m8;
    do {
        void* x22_1 = m10;
        if (x22_1 == x21_1) {
            break;
        }
        m10 = ((char*)x22_1 - 56);
        Owner* x20_1 = *(Owner**)((char*)x22_1 - 16);
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = *(Owner**)((char*)x22_1 - 40);
        if (!x20_2) {
            continue;
        }
        x20_2->__release_shared();
    } while (1);
    void* x0_1 = m0;
    if (x0_1) {
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_f76fa0 {
struct C_f76fa0_0;
struct C_f76fa0_1;
struct C_f76fa0_2;
struct C_f76fa0_3;
struct TC_f76fa0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f76fa0_0 {
    C_f76fa0_3* m0;
};
struct C_f76fa0_1 {
    unsigned m0;
    char _4[0x14];
    C_f76fa0_2* m18;
    char _20[0x10];
    C_f76fa0_0* m30;
};
struct C_f76fa0_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f76fa0_3 {
    char _0[0x20];
    void* m20;
};
void f_f76fa0(C_f76fa0_1* x0, C_f76fa0_1* x1, unsigned p2) {
    C_f76fa0_0* x0_2;
    unsigned long x2;
    C_f76fa0_1* x20_1;
    C_f76fa0_1* x21_1;
    C_f76fa0_1* x8_2;
    C_f76fa0_2* x8_3;
    C_f76fa0_2* x8_6;
    void* x8_8;
    unsigned x9_1;
    unsigned x9_2;
    unsigned x9_4;
    x2 = p2;
    x20_1 = x0;
    x21_1 = x0;
    if (x0 == x1) {
        goto Lf76ff0;
    }
n1:;
    x21_1 = x20_1;
    if (x20_1->m0 == (unsigned)x2) {
        goto Lf76ff0;
    }
n2:;
    x8_2 = x20_1 + 1;
Lf76fd8:;
    if (x1 == x8_2) {
        goto Lf77074;
    }
n3:;
    x9_1 = x8_2->m0;
    x8_2 = x8_2 + 1;
    if (x9_1 != (unsigned)x2) {
        goto Lf76fd8;
    }
n4:;
    x21_1 = x8_2 - 1;
Lf76ff0:;
    if (x21_1 == x1) {
        goto Lf77074;
    }
n5:;
    if (x20_1 == x1) {
        goto Lf77030;
    }
Lf77000:;
    x8_3 = x20_1->m18;
    x9_2 = x8_3->m58;
    x8_3->m58 = x9_2 & 254;
    ((TC_f76fa0_0*)x20_1->m30)->v4(0);
    x20_1 = x20_1 + 1;
    if (x1 != x20_1) {
        goto Lf77000;
    }
Lf77030:;
    x8_6 = x21_1->m18;
    x9_4 = x8_6->m58;
    x8_6->m58 = x9_4 | 1;
    x0_2 = x21_1->m30;
    x8_8 = x0_2->m0->m20;
    ((float (*)(unsigned long, unsigned))x8_8)((unsigned long)x0_2, 1);
    ((TC_f76fa0_0*)x21_1->m30)->v24(1.0f);
    return;
Lf77074:;
}
}

namespace at_f77610 {
struct C_f77610_4;
struct C_f77610;
struct C_f77610_1;
struct C_f77610_2;
struct C_f77610_3;
struct C_f77610_5;
struct C_f77610_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f77610_5* v9();
};
struct C_f77610 {
    unsigned sub_0f776b0();
    void sub_0f77780(unsigned);
    void f_f77610();
    char _0[0x3a8];
    C_f77610_4 m3a8;
};
struct C_f77610_1 {
    char _0[0x9b];
    unsigned char m9b;
    char _9c[0x5];
    unsigned char ma1;
};
struct C_f77610_2 {
    char _0[0x58];
    unsigned char m58;
};
struct C_f77610_3 {
    C_f77610_1* m0;
};
struct C_f77610_5 {
    char _0[0x18];
    C_f77610_2* m18;
};
extern C_f77610_3 data_1cc1368;
void C_f77610::f_f77610() {
    if (sub_0f776b0() >> 0 & 1) {
        C_f77610_1* x9_1 = data_1cc1368.m0;
        unsigned x8_2 = x9_1->ma1;
        if (x8_2 == 0) {
            unsigned x8_6 = x9_1->m9b;
            x8_2 = ((x8_6 & 1) != 0 ? 1 : ((x8_6 & 2) != 0 ? 2 : (unsigned)(signed char)(x8_6 << 5) >> 7 & 3));
        }
        sub_0f77780(x8_2 - 1);
        return;
    }
    C_f77610_2* x8_5 = itself(m3a8).v9()->m18;
    x8_5->m58 = x8_5->m58 & 254;
}
}

namespace at_f77e10 {
struct C_f77e10;
struct C_f77e10_1;
struct C_f77e10_2;
struct C_f77e10 {
    void f_f77e10(unsigned p1, unsigned p2, unsigned p3);
    char _0[0xa0];
    C_f77e10_2* ma0;
    char _a8[0x10];
    C_f77e10_1* mb8;
    unsigned mc0;
    unsigned mc4;
};
struct C_f77e10_1 {
    char _0[0x34];
    float m34;
    char _38[0x1c];
    float m54;
};
struct C_f77e10_2 {
    char _0[0x34];
    float m34;
    unsigned m38;
    char _3c[0x18];
    float m54;
    unsigned char m58;
};
void C_f77e10::f_f77e10(unsigned p1, unsigned p2, unsigned p3) {
    C_f77e10_1* x8_1 = mb8;
    float s0_2 = (float)p2 / (float)p1;
    mc0 = p1;
    mc4 = p2;
    C_f77e10_2* x8_2 = ma0;
    float s0_4 = (s0_2 > 1.0f ? 1.0f : s0_2) * x8_1->m54;
    x8_2->m58 = x8_2->m58 | 16;
    x8_2->m54 = s0_4;
    C_f77e10_2* x8_3 = ma0;
    float s0_6 = (float)bits<unsigned>(*(float*)&mc4);
    float s0_8 = x8_3->m54 / s0_6 * (float)p3;
    float s1_6 = mb8->m34;
    x8_3->m38 = 0;
    x8_3->m34 = s1_6 - s0_8;
    x8_3->m58 = (x8_3->m58 | 16);
}
}

namespace at_f78560 {
struct C_f78560;
struct C_f78560_1;
struct C_f78560_2;
struct C_f78560_3;
struct C_f78560_4;
struct TC_f78560 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_f78560_1* v9();
};
struct C_f78560 {
    void sub_0e591d0(unsigned, unsigned, unsigned, unsigned);
    void sub_0e5ada0() noexcept;
    void sub_0f786d0();
    void f_f78560(unsigned long x1, unsigned p2, float s0, float s1);
    void* m0;
    char _8[0x70];
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    Owner* m98;
    C_f78560_2* ma0;
    void* ma8;
    Owner* mb0;
    C_f78560_4* mb8;
    unsigned mc0;
};
struct C_f78560_1 {
    char _0[0x18];
    C_f78560_3* m18;
};
struct C_f78560_2 {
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
    virtual void v25(unsigned, float);
};
struct C_f78560_3 {
    char _0[0x30];
    float m30;
    float m34;
    unsigned m38;
    char _3c[0x1c];
    unsigned char m58;
};
struct C_f78560_4 {
    char _0[0x20];
    float m20;
};
extern char data_1c2b7d8;
LOCAL void C_f78560::f_f78560(unsigned long x1, unsigned p2, float s0, float s1) {
    C_f78560_1* x0_3;
    C_f78560_2* x0_4;
    C_f78560_3* x8_5;
    unsigned x8_7;
    unsigned x9_2;
    C_f78560_4* x9_3;
    sub_0e591d0((unsigned)x1, 0xffffffff, 0, 1);
    m78 = nullptr;
    m88 = nullptr;
    m80 = nullptr;
    m0 = &data_1c2b7d8;
    m90 = nullptr;
    ma0 = nullptr;
    mb8 = nullptr;
    mb0 = nullptr;
    ma8 = nullptr;
    mc0 = 0;
    m98 = nullptr;
    auto cw_ = [&]() INLINE {
        Owner* x21_1e = mb0;
        if (x21_1e) {
            x21_1e->__release_shared();
        }
        Owner* x21_2e = m98;
        if (x21_2e) {
            x21_2e->__release_shared();
        }
        sub_0e5ada0();
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0f786d0();
    cw.on = false;
    cw.on = true;
    x0_3 = ((TC_f78560*)this)->v9();
    cw.on = false;
    x8_5 = x0_3->m18;
    x9_2 = x8_5->m58 | 16;
    x8_5->m30 = s0;
    x8_5->m34 = s1;
    x8_5->m38 = 0;
    x8_5->m58 = x9_2;
    x8_7 = (p2 < 8 ? p2 : 8);
    x9_3 = mb8;
    mc0 = x8_7;
    x9_3->m20 = (float)x8_7;
    x0_4 = ma0;
    cw.on = true;
    x0_4->v25(0, -1.0f);
    cw.on = false;
}
}

namespace at_f786d0 {
struct C_f786d0;
struct C_f786d0_1;
struct C_f786d0_2;
struct C_f786d0_3;
struct C_f786d0_4;
struct C_f786d0_5;
struct C_f786d0_6;
struct C_f786d0 {
    void f_f786d0();
    char _0[0x90];
    void* m90;
    Owner* m98;
    void* ma0;
    void* ma8;
    Owner* mb0;
    void* mb8;
};
struct C_f786d0_1 {
    void sub_10db040(void*, void*);
};
struct C_f786d0_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_f786d0_3 {
    void* m0;
    unsigned long m8;
};
struct C_f786d0_4 {
    void sub_0ecc6e0();
};
struct C_f786d0_5 {
    C_f786d0_1* m0;
};
struct C_f786d0_6 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16d2c60;
extern char data_16ea8b1;
extern char data_1b50000;
extern C_f786d0_4 data_1c971c0;
extern __attribute__((aligned(8))) C_f786d0_5 data_1c972c8;
extern C_f786d0_6 data_1cab1d8;
void C_f786d0::f_f786d0() {
    Owner* x19_2;
    void* x1_1;
    C_f786d0_1* x20_1;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x2_1;
    void* x8_11;
    void* x8_19;
    Owner* x9_2;
    Owner* x9_5;
    C_f786d0_2 fr18;
    C_f786d0_3 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1c971c0.sub_0ecc6e0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x1_1 = fr18.m0;
    x2_1 = fr18.m8;
    x20_1->sub_10db040(x1_1, x2_1);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16d2c60;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_11 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = m98;
    m90 = x8_11;
    m98 = x9_2;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16ea8b1;
    fr8.m8 = 5;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_19 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = mb0;
    ma8 = x8_19;
    mb0 = x9_5;
    if (x20_5) {
        x20_5->__release_shared();
    }
    mb8 = fr18.m10;
    x19_2 = fr18.m8;
    fr18.m10 = nullptr;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_f78b00 {
struct C_f78b00;
struct C_f78b00_1;
struct C_f78b00_2;
struct C_f78b00 {
    void f_f78b00();
    char _0[0xa0];
    C_f78b00_1* ma0;
    char _a8[0x10];
    C_f78b00_2* mb8;
    unsigned char mc0;
};
struct C_f78b00_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f78b00_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f78b00::f_f78b00() {
    mc0 = 1;
    ma0->v4(1);
    mb8->v4(0);
    ma0->v24(1.0f);
}
}

namespace at_f78b60 {
struct C_f78b60;
struct C_f78b60_1;
struct C_f78b60_2;
struct C_f78b60 {
    void f_f78b60();
    char _0[0xa0];
    C_f78b60_1* ma0;
    char _a8[0x10];
    C_f78b60_2* mb8;
    unsigned char mc0;
};
struct C_f78b60_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
struct C_f78b60_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
void C_f78b60::f_f78b60() {
    mc0 = 0;
    mb8->v4(1);
    ma0->v4(0);
    mb8->v24(1.0f);
}
}

namespace at_f78f00 {
struct C_f78f00_1;
struct C_f78f00;
struct C_f78f00_1 {
    void sub_0ec44b0();
};
struct C_f78f00 {
    void sub_0e5ada0();
    void f_f78f00();
    void* m0;
    char _8[0x88];
    C_f78f00_1 m90;
};
extern char data_1c2f980;
void C_f78f00::f_f78f00() {
    m0 = &data_1c2f980;
    m90.sub_0ec44b0();
    sub_0e5ada0();
}
}

namespace at_f78f30 {
struct C_f78f30_1;
struct C_f78f30;
struct C_f78f30_1 {
    void sub_0ec44b0();
};
struct C_f78f30 {
    void sub_0e5ada0();
    void f_f78f30();
    void* m0;
    char _8[0x88];
    C_f78f30_1 m90;
};
extern char data_1c2f980;
void C_f78f30::f_f78f30() {
    m0 = &data_1c2f980;
    m90.sub_0ec44b0();
    sub_0e5ada0();
    ::operator delete(this);
}
}

namespace at_f79c40 {
struct C_f79c40;
struct C_f79c40_1;
struct C_f79c40_2;
struct C_f79c40 {
    void f_f79c40();
    char _0[0xa0];
    C_f79c40_1* ma0;
    char _a8[0x10];
    C_f79c40_2* mb8;
    char _c0[0x49];
    unsigned char m109;
};
struct C_f79c40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned, float);
    unsigned sub_114c910();
    char _8[0x18];
    float m20;
};
struct C_f79c40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
    char _8[0x1c];
    unsigned char m24;
};
void C_f79c40::f_f79c40() {
    if (m109 == 0 || mb8->m24 != 0) {
        return;
    }
    C_f79c40_1* x0_1 = ma0;
    float s8_1 = x0_1->m20;
    float s0_1 = (float)(x0_1->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        ma0->v4(0, s0_1);
        mb8->v4(1);
        mb8->v24(1.0f);
        return;
    }
}
}

namespace at_f79ce0 {
struct C_f79ce0;
struct C_f79ce0_1;
struct C_f79ce0_2;
struct C_f79ce0_3;
struct C_f79ce0_4;
struct C_f79ce0_5;
struct C_f79ce0_6;
struct C_f79ce0_7;
struct C_f79ce0 {
    void f_f79ce0();
    char _0[0x90];
    void* m90;
    Owner* m98;
    C_f79ce0_1* ma0;
    void* ma8;
    Owner* mb0;
    C_f79ce0_1* mb8;
    void* mc0;
    Owner* mc8;
    C_f79ce0_1* md0;
    void* md8;
    Owner* me0;
    C_f79ce0_1* me8;
    void* mf0;
    Owner* mf8;
    C_f79ce0_1* m100;
};
struct C_f79ce0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_f79ce0_2 {
    void sub_10db040(void*, void*);
};
struct C_f79ce0_3 {
    void* m0;
    Owner* m8;
    C_f79ce0_1* m10;
};
struct C_f79ce0_4 {
    void* m0;
    unsigned long m8;
};
struct C_f79ce0_5 {
    void sub_0ecc6e0();
};
struct C_f79ce0_6 {
    C_f79ce0_2* m0;
};
struct C_f79ce0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0e59900();
void sub_0ec04b0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
void lib_placed_sub_0e59900(void*, void*, void*) __asm__("placed:sub_0e59900");
void lib_placedv_8(void*, void*) __asm__("placedv:8");
extern char data_16c2ee2;
extern char data_16d611d;
extern char data_16d9501;
extern char data_16ec48a;
extern char data_16ec491;
extern char data_1b50000;
extern C_f79ce0_5 data_1c971c0;
extern __attribute__((aligned(8))) C_f79ce0_6 data_1c972c8;
extern C_f79ce0_7 data_1cab1d8;
void C_f79ce0::f_f79ce0() {
    C_f79ce0_1* x0_10;
    C_f79ce0_1* x0_11;
    C_f79ce0_1* x0_8;
    C_f79ce0_1* x0_9;
    C_f79ce0_2* x20_1;
    Owner* x20_10;
    Owner* x20_11;
    Owner* x20_12;
    Owner* x20_2;
    Owner* x20_3;
    Owner* x20_4;
    Owner* x20_5;
    Owner* x20_6;
    Owner* x20_7;
    Owner* x20_8;
    Owner* x20_9;
    void* x8_11;
    void* x8_19;
    void* x8_27;
    void* x8_35;
    void* x8_43;
    Owner* x9_11;
    Owner* x9_14;
    Owner* x9_2;
    Owner* x9_5;
    Owner* x9_8;
    C_f79ce0_3 fr18;
    C_f79ce0_4 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        {
        auto c4_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab1d8);
        };
        Guard<decltype(c4_)> c4{c4_, true};
        data_1c971c0.sub_0ecc6e0();
        c4.on = false;
        }
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    x20_1 = data_1c972c8.m0;
    put<8>(&fr18, this);
    x20_1->sub_10db040(fr18.m0, fr18.m8);
    x20_2 = fr18.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    fr8.m0 = &data_16c2ee2;
    fr8.m8 = 2;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_11 = fr18.m0;
    x9_2 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_3 = m98;
    m90 = x8_11;
    m98 = x9_2;
    if (x20_3) {
        x20_3->__release_shared();
    }
    x20_4 = fr18.m8;
    ma0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_4) {
        x20_4->__release_shared();
    }
    fr8.m0 = &data_16d9501;
    fr8.m8 = 4;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_19 = fr18.m0;
    x9_5 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_5 = mb0;
    ma8 = x8_19;
    mb0 = x9_5;
    if (x20_5) {
        x20_5->__release_shared();
    }
    x20_6 = fr18.m8;
    mb8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_6) {
        x20_6->__release_shared();
    }
    fr8.m0 = &data_16d611d;
    fr8.m8 = 3;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_27 = fr18.m0;
    x9_8 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_7 = mc8;
    mc0 = x8_27;
    mc8 = x9_8;
    if (x20_7) {
        x20_7->__release_shared();
    }
    x20_8 = fr18.m8;
    md0 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_8) {
        x20_8->__release_shared();
    }
    fr8.m0 = &data_16ec48a;
    fr8.m8 = 6;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_35 = fr18.m0;
    x9_11 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_9 = me0;
    md8 = x8_35;
    me0 = x9_11;
    if (x20_9) {
        x20_9->__release_shared();
    }
    x20_10 = fr18.m8;
    me8 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_10) {
        x20_10->__release_shared();
    }
    fr8.m0 = &data_16ec491;
    fr8.m8 = 7;
    new (&fr18) Ret(((Ret (*)(unsigned long, unsigned long))sub_0e59900)((unsigned long)this, (unsigned long)&fr8));
    x8_43 = fr18.m0;
    x9_14 = fr18.m8;
    fr18.m0 = nullptr;
    fr18.m8 = nullptr;
    x20_11 = mf8;
    mf0 = x8_43;
    mf8 = x9_14;
    if (x20_11) {
        x20_11->__release_shared();
    }
    x20_12 = fr18.m8;
    m100 = fr18.m10;
    fr18.m10 = nullptr;
    if (x20_12) {
        x20_12->__release_shared();
    }
    x0_8 = ma0;
    x0_8->v4(0);
    x0_9 = mb8;
    x0_9->v4(0);
    x0_10 = md0;
    x0_10->v4(1);
    x0_11 = md0;
    x0_11->v29();
}
}

namespace at_f7a1a0 {
struct C_f7a1a0;
struct C_f7a1a0_1;
struct C_f7a1a0_2;
struct C_f7a1a0_3;
struct C_f7a1a0 {
    void f_f7a1a0();
    char _0[0xa0];
    C_f7a1a0_1* ma0;
    char _a8[0x10];
    C_f7a1a0_2* mb8;
    char _c0[0x10];
    C_f7a1a0_3* md0;
    char _d8[0x31];
    unsigned char m109;
};
struct C_f7a1a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f7a1a0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f7a1a0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f7a1a0::f_f7a1a0() {
    if (m109 != 0) {
        return;
    }
    ma0->v4(1);
    mb8->v4(0);
    md0->v4(0);
    ma0->v24(1.0f);
    m109 = 1;
}
}

namespace at_f7a220 {
struct C_f7a220;
struct C_f7a220_1;
struct C_f7a220_2;
struct C_f7a220_3;
struct C_f7a220 {
    void f_f7a220();
    char _0[0xa0];
    C_f7a220_1* ma0;
    char _a8[0x10];
    C_f7a220_2* mb8;
    char _c0[0x10];
    C_f7a220_3* md0;
    char _d8[0x31];
    unsigned char m109;
};
struct C_f7a220_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f7a220_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f7a220_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f7a220::f_f7a220() {
    if (m109 != 0) {
        ma0->v4(0);
        mb8->v4(0);
        md0->v4(1);
        md0->v24(1.0f);
        m109 = 0;
    }
}
}

namespace at_f7b110 {
struct C_f7b110_1;
struct C_f7b110;
struct C_f7b110_1 {
    void sub_0f7b130(unsigned);
};
struct C_f7b110 {
    void f_f7b110();
    char _0[0x680];
    C_f7b110_1 m680;
};
void C_f7b110::f_f7b110() {
    m680.sub_0f7b130(1);
}
}

namespace at_f7b3d0 {
struct C_f7b3d0_2;
struct C_f7b3d0;
struct C_f7b3d0_1;
struct C_f7b3d0_2 {
    void sub_0f7b130(unsigned);
};
struct C_f7b3d0 {
    void f_f7b3d0();
    char _0[0x680];
    C_f7b3d0_2 m680;
    char _681[0x14f];
    C_f7b3d0_1* m7d0;
};
struct C_f7b3d0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7b3d0::f_f7b3d0() {
    C_f7b3d0_1* x0_1 = m7d0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m680.sub_0f7b130(2);
        return;
    }
}
}

namespace at_f7b6c0 {
struct C_f7b6c0;
struct C_f7b6c0_1;
struct C_f7b6c0 {
    void sub_0f7baa0();
    void f_f7b6c0();
    char _0[0x818];
    C_f7b6c0_1* m818;
};
struct C_f7b6c0_1 {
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
};
void C_f7b6c0::f_f7b6c0() {
    sub_0f7baa0();
    m818->v28();
}
}

namespace at_f7b6f0 {
struct C_f7b6f0;
struct C_f7b6f0_1;
struct C_f7b6f0_3;
struct C_f7b6f0_2;
struct C_f7b6f0 {
    void f_f7b6f0();
    char _0[0x800];
    C_f7b6f0_1* m800;
    char _808[0x38];
    C_f7b6f0_2* m840;
};
struct C_f7b6f0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f7b6f0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(float);
};
struct C_f7b6f0_2 {
    char _0[0x8];
    C_f7b6f0_3 m8;
};
void C_f7b6f0::f_f7b6f0() {
    C_f7b6f0_1* x0_1 = m800;
    float s8_1 = x0_1->m20;
    float s0_1 = (float)(x0_1->sub_114c910() & 65535);
    if (s8_1 == s0_1) {
        itself(m840->m8).v6(s0_1);
        return;
    }
}
}

namespace at_f7b950 {
struct C_f7b950;
struct C_f7b950_1;
struct C_f7b950 {
    void f_f7b950();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_f7b950_1* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
};
struct C_f7b950_1 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1c2fbc8;
void C_f7b950::f_f7b950() {
    m0 = &data_1c2fbc8;
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_f7cad0 {
struct C_f7cad0_1;
struct C_f7cad0;
struct C_f7cad0_1 {
    void sub_0f7cb20();
};
struct C_f7cad0 {
    void sub_0f7cb70();
    void f_f7cad0();
    char _0[0x80];
    C_f7cad0_1 m80;
    char _81[0x367];
    unsigned char m3e8;
};
void C_f7cad0::f_f7cad0() {
    m80.sub_0f7cb20();
    if (m3e8 != 0) {
        sub_0f7cb70();
        return;
    }
}
}

namespace at_f7cb70 {
struct C_f7cb70;
struct C_f7cb70_1;
struct C_f7cb70_2;
struct C_f7cb70_3;
struct C_f7cb70_4;
struct C_f7cb70_5;
struct C_f7cb70 {
    void f_f7cb70();
    char _0[0x3e0];
    signed char m3e0;
    char _3e1[0x3];
    float m3e4;
    unsigned char m3e8;
};
struct C_f7cb70_1 {
    float m0;
};
struct C_f7cb70_2 {
    void sub_00a57e0(void*, float, float);
    void* m0;
    unsigned long m8;
};
struct C_f7cb70_3 {
    void sub_009d3b0();
};
struct C_f7cb70_4 {
    unsigned char m0;
};
struct C_f7cb70_5 {
    float m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16bc012;
extern char data_16e54bc;
extern char data_1b50000;
extern C_f7cb70_3 data_1ca1d70;
extern C_f7cb70_4 data_1cab240;
extern C_f7cb70_5 data_1cc6e88;
void C_f7cb70::f_f7cb70() {
    float s0_7;
    float s1_7;
    C_f7cb70_1* x20_1;
    unsigned x8_8;
    unsigned long x9_1;
    C_f7cb70_2 fr0;
    x9_1 = (unsigned)m3e0;
    x8_8 = (unsigned)x9_1 & 255;
    switch (x9_1) {
    case 0: goto Lf7cba8;
    case 1: goto Lf7cca0;
    case 2: goto Lf7cc00;
    case 3: goto Lf7cc50;
    default: goto Lf7cd1c;
    }
Lf7cba8:;
    x20_1 = &(*(C_f7cb70_1*)((char*)this + 996));
    if (!(m3e4 >= 3.4166669845581055f)) {
        goto Lf7ccf8;
    }
n2:;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        goto n12;
    }
Lf7cbd0:;
    fr0.m0 = &data_16bc012;
    fr0.m8 = 16;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
    m3e8 = 0;
    goto Lf7ccf8;
Lf7cc00:;
    x20_1 = &(*(C_f7cb70_1*)((char*)this + 996));
    if (!(m3e4 >= 1.4166669845581055f)) {
        goto Lf7ccf8;
    }
n4:;
    m3e0 = x8_8 - 1;
    if ((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab240) == 0) {
        goto Lf7ccd0;
    }
n6:;
    {
    auto c25_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(c25_)> c25{c25_, true};
    data_1ca1d70.sub_009d3b0();
    c25.on = false;
    }
    goto Lf7cd88;
Lf7cc50:;
    x20_1 = &(*(C_f7cb70_1*)((char*)this + 996));
    if (!(m3e4 >= 0.41666701436042786f)) {
        goto Lf7ccf8;
    }
n7:;
    m3e0 = x8_8 - 1;
    if ((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1 || __cxa_guard_acquire(&data_1cab240) == 0) {
        goto Lf7ccd0;
    }
n9:;
    {
    auto c26_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(c26_)> c26{c26_, true};
    data_1ca1d70.sub_009d3b0();
    c26.on = false;
    }
    goto Lf7cd88;
Lf7cca0:;
    x20_1 = &(*(C_f7cb70_1*)((char*)this + 996));
    if (!(m3e4 >= 2.4166669845581055f)) {
        goto Lf7ccf8;
    }
n10:;
    m3e0 = x8_8 - 1;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        goto n13;
    }
Lf7ccd0:;
    fr0.m0 = &data_16e54bc;
    fr0.m8 = 20;
    fr0.sub_00a57e0(nullptr, 1.0f, 1.0f);
Lf7ccf8:;
    s0_7 = data_1cc6e88.m0;
    s1_7 = x20_1->m0;
    x20_1->m0 = s0_7 + s1_7;
    return;
Lf7cd1c:;
    x20_1 = &(*(C_f7cb70_1*)((char*)this + 996));
    goto Lf7ccf8;
n12:;
    {
    auto c27_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(c27_)> c27{c27_, true};
    data_1ca1d70.sub_009d3b0();
    c27.on = false;
    }
    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
    __cxa_guard_release(&data_1cab240);
    goto Lf7cbd0;
n13:;
    {
    auto c28_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(c28_)> c28{c28_, true};
    data_1ca1d70.sub_009d3b0();
    c28.on = false;
    }
Lf7cd88:;
    sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
    __cxa_guard_release(&data_1cab240);
    goto Lf7ccd0;
}
}

namespace at_f7d020 {
struct C_f7d020;
struct C_f7d020_1;
struct C_f7d020_2;
struct C_f7d020_3;
struct C_f7d020_4;
struct C_f7d020_5;
struct C_f7d020_6;
struct C_f7d020 {
    void f_f7d020();
    char _0[0x270];
    C_f7d020_1* m270;
    char _278[0x10];
    C_f7d020_2* m288;
    char _290[0x28];
    C_f7d020_3* m2b8;
    char _2c0[0x10];
    C_f7d020_4* m2d0;
    char _2d8[0x10];
    C_f7d020_5* m2e8;
    char _2f0[0x10];
    C_f7d020_6* m300;
};
struct C_f7d020_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f7d020_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
struct C_f7d020_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f7d020_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_f7d020_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
struct C_f7d020_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
};
void C_f7d020::f_f7d020() {
    m2b8->v4(0);
    m2d0->v4(0);
    m2d0->v28();
    m2e8->v4(1);
    m2e8->v28();
    m300->v4(1);
    m300->v28();
    m270->v4(1);
    m288->v4(0);
    m270->v24(1.0f);
}
}

namespace at_f7d100 {
struct C_f7d100_2;
struct C_f7d100;
struct C_f7d100_1;
struct C_f7d100_2 {
    void sub_0f7cde0(unsigned);
};
struct C_f7d100 {
    void f_f7d100();
    char _0[0x80];
    C_f7d100_2 m80;
    char _81[0x1ef];
    C_f7d100_1* m270;
};
struct C_f7d100_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7d100::f_f7d100() {
    C_f7d100_1* x0_1 = m270;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7cde0(1);
        return;
    }
}
}

namespace at_f7d170 {
struct C_f7d170;
struct C_f7d170_1;
struct C_f7d170 {
    void f_f7d170();
    char _0[0x2e8];
    C_f7d170_1* m2e8;
    char _2f0[0xf0];
    unsigned char m3e0;
    char _3e1[0x3];
    unsigned m3e4;
    unsigned char m3e8;
};
struct C_f7d170_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f7d170::f_f7d170() {
    m2e8->v4(1);
    m2e8->v24(1.0f);
    m3e0 = 3;
    m3e4 = 0;
    m3e8 = 1;
}
}

namespace at_f7d1d0 {
struct C_f7d1d0_2;
struct C_f7d1d0;
struct C_f7d1d0_1;
struct C_f7d1d0_2 {
    void sub_0f7cde0(unsigned);
};
struct C_f7d1d0 {
    void f_f7d1d0();
    char _0[0x80];
    C_f7d1d0_2 m80;
    char _81[0x267];
    C_f7d1d0_1* m2e8;
};
struct C_f7d1d0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7d1d0::f_f7d1d0() {
    C_f7d1d0_1* x0_1 = m2e8;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7cde0(3);
        return;
    }
}
}

namespace at_f7d230 {
struct C_f7d230;
struct C_f7d230_1;
struct C_f7d230 {
    void f_f7d230();
    char _0[0x300];
    C_f7d230_1* m300;
};
struct C_f7d230_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f7d230::f_f7d230() {
    m300->v4(1);
    m300->v24(1.0f);
}
}

namespace at_f7d270 {
struct C_f7d270_2;
struct C_f7d270;
struct C_f7d270_1;
struct C_f7d270_2 {
    void sub_0f7cde0(unsigned);
};
struct C_f7d270 {
    void f_f7d270();
    char _0[0x80];
    C_f7d270_2 m80;
    char _81[0x27f];
    C_f7d270_1* m300;
};
struct C_f7d270_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7d270::f_f7d270() {
    C_f7d270_1* x0_1 = m300;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7cde0(1);
        return;
    }
}
}

namespace at_f7d2d0 {
struct C_f7d2d0;
struct C_f7d2d0_1;
struct C_f7d2d0_2;
struct C_f7d2d0 {
    void f_f7d2d0();
    char _0[0x2b8];
    C_f7d2d0_1* m2b8;
    char _2c0[0x10];
    C_f7d2d0_2* m2d0;
};
struct C_f7d2d0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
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
    virtual void v24(float);
};
struct C_f7d2d0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
};
void C_f7d2d0::f_f7d2d0() {
    m2b8->v4(1);
    m2d0->v4(0);
    m2b8->v24(1.0f);
}
}

namespace at_f7d390 {
struct C_f7d390;
struct C_f7d390_1;
struct C_f7d390_2;
struct C_f7d390 {
    void f_f7d390();
    char _0[0x2b8];
    C_f7d390_1* m2b8;
    char _2c0[0x10];
    C_f7d390_2* m2d0;
};
struct C_f7d390_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
struct C_f7d390_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
void C_f7d390::f_f7d390() {
    m2b8->v4(0);
    m2d0->v4(1);
    m2d0->v24(1.0f);
}
}

namespace at_f7d3f0 {
struct C_f7d3f0_2;
struct C_f7d3f0;
struct C_f7d3f0_1;
struct C_f7d3f0_2 {
    void sub_0f7cde0(unsigned);
};
struct C_f7d3f0 {
    void f_f7d3f0();
    char _0[0x80];
    C_f7d3f0_2 m80;
    char _81[0x24f];
    C_f7d3f0_1* m2d0;
};
struct C_f7d3f0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7d3f0::f_f7d3f0() {
    C_f7d3f0_1* x0_1 = m2d0;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7cde0(6);
        return;
    }
}
}

namespace at_f7d4b0 {
struct C_f7d4b0;
struct C_f7d4b0_1;
struct C_f7d4b0_2;
struct C_f7d4b0_3;
struct C_f7d4b0 {
    void f_f7d4b0();
    char _0[0x288];
    C_f7d4b0_1* m288;
};
struct C_f7d4b0_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
    char _24[0x20];
    unsigned char m44;
};
struct C_f7d4b0_2 {
    void sub_0ecc6e0();
    void sub_0eda1b0(unsigned);
};
struct C_f7d4b0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
extern char data_1b50000;
extern C_f7d4b0_2 data_1c971c0;
extern C_f7d4b0_3 data_1cab1d8;
void C_f7d4b0::f_f7d4b0() {
    C_f7d4b0_1* x0_1;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_1 = m288;
    if (!(x0_1->m44 >> 0 & 1) || x0_1->m20 != (float)(x0_1->sub_114c910() & 65535)) {
        return;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        cw.on = true;
        data_1c971c0.sub_0ecc6e0();
        cw.on = false;
        sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
        __cxa_guard_release(&data_1cab1d8);
    }
    data_1c971c0.sub_0eda1b0(21);
}
}

namespace at_f7f660 {
struct C_f7f660_1;
struct C_f7f660_2;
struct C_f7f660;
struct C_f7f660_1 {
    void sub_0f7f8f0();
};
struct C_f7f660_2 {
    void sub_0f569c0();
};
struct C_f7f660 {
    void f_f7f660();
    char _0[0x80];
    C_f7f660_1 m80;
    char _81[0x149c7];
    C_f7f660_2 m14a48;
};
void C_f7f660::f_f7f660() {
    m80.sub_0f7f8f0();
    m14a48.sub_0f569c0();
}
}

namespace at_f7f710 {
struct C_f7f710;
struct C_f7f710_1;
struct C_f7f710_2;
struct C_f7f710 {
    void f_f7f710();
    char _0[0x400];
    C_f7f710_1* m400;
    char _408[0x10];
    C_f7f710_2* m418;
};
struct C_f7f710_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual float v4(unsigned);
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
    virtual void v24(float);
};
struct C_f7f710_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
};
void C_f7f710::f_f7f710() {
    m418->v4(0);
    m400->v4(1);
    m400->v24(1.0f);
}
}

namespace at_f7f9c0 {
struct C_f7f9c0_0;
struct C_f7f9c0_2;
struct C_f7f9c0_1;
struct C_f7f9c0_0 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_f7f9c0_2 {
};
struct C_f7f9c0_1 {
    char _0[0x80];
    C_f7f9c0_2 m80;
    char _81[0x37f];
    C_f7f9c0_0* m400;
    char _408[0x145f8];
    unsigned char m14a00;
};
void sub_0f3df60(unsigned long);
void sub_0f7f6d0(void*, unsigned);
void f_f7f9c0(C_f7f9c0_1* x0) {
    C_f7f9c0_0* x0_1 = x0->m400;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        sub_0f3df60((unsigned long)x0->m14a00 * 16512 + (unsigned long)x0 + 1200);
        sub_0f7f6d0(&x0->m80, 2);
        return;
    }
}
}

namespace at_f7ff30 {
struct C_f7ff30_2;
struct C_f7ff30;
struct C_f7ff30_1;
struct C_f7ff30_2 {
    void sub_0f7f6d0(unsigned);
};
struct C_f7ff30 {
    void f_f7ff30();
    char _0[0x80];
    C_f7ff30_2 m80;
    char _81[0x3c7];
    C_f7ff30_1* m448;
};
struct C_f7ff30_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
void C_f7ff30::f_f7ff30() {
    C_f7ff30_1* x0_1 = m448;
    if (x0_1->m20 == (float)(x0_1->sub_114c910() & 65535)) {
        m80.sub_0f7f6d0(5);
        return;
    }
}
}

}
// family 0x0f70090 _ZN3per9at_f700908C_f700908f_f70090Emj
// family 0x0f701a0 _ZN3per9at_f701a08C_f701a08f_f701a0Ev
// family 0x0f70210 _ZN3per9at_f702108C_f702108f_f70210Ev
// family 0x0f70630 _ZN3per9at_f706308C_f706308f_f70630Ev
// family 0x0f70e10 _ZN3per9at_f70e108C_f70e108f_f70e10Ev
// family 0x0f710d0 _ZN3per9at_f710d08C_f710d08f_f710d0Ev
// family 0x0f722d0 _ZN3per9at_f722d08C_f722d08f_f722d0Ef
// family 0x0f73100 _ZN3per9at_f731008C_f731008f_f73100EPNS0_10C_f73100_4Ej
// family 0x0f73270 _ZN3per9at_f732708C_f732708f_f73270EPNS0_10C_f73270_1E
// family 0x0f74260 _ZN3per9at_f742608C_f742608f_f74260Ev
// family 0x0f747b0 _ZN3per9at_f747b08f_f747b0EPNS0_10C_f747b0_1E
// family 0x0f74820 _ZN3per9at_f748208C_f748208f_f74820Ev
// family 0x0f74880 _ZN3per9at_f748808C_f748808f_f74880Ev
// family 0x0f74950 _ZN3per9at_f749508C_f749508f_f74950Ej
// family 0x0f74c90 _ZN3per9at_f74c908f_f74c90EmjPv
// family 0x0f74f20 _ZN3per9at_f74f208C_f74f208f_f74f20EPvS2_S2_
// family 0x0f75250 _ZN3per9at_f752508C_f752508f_f75250EPvS2_S2_S2_
// family 0x0f768d0 _ZN3per9at_f768d08C_f768d08f_f768d0Ev
// family 0x0f76900 _ZN3per9at_f769008C_f769008f_f76900Ev
// family 0x0f76ec0 _ZN3per9at_f76ec08C_f76ec08f_f76ec0Ev
// family 0x0f76fa0 _ZN3per9at_f76fa08f_f76fa0EPNS0_10C_f76fa0_1ES2_j
// family 0x0f77610 _ZN3per9at_f776108C_f776108f_f77610Ev
// family 0x0f77e10 _ZN3per9at_f77e108C_f77e108f_f77e10Ejjj
// family 0x0f78560 _ZN3per9at_f785608C_f785608f_f78560Emjff
// family 0x0f786d0 _ZN3per9at_f786d08C_f786d08f_f786d0Ev
// family 0x0f78b00 _ZN3per9at_f78b008C_f78b008f_f78b00Ev
// family 0x0f78b60 _ZN3per9at_f78b608C_f78b608f_f78b60Ev
// family 0x0f78f00 _ZN3per9at_f78f008C_f78f008f_f78f00Ev
// family 0x0f78f30 _ZN3per9at_f78f308C_f78f308f_f78f30Ev
// family 0x0f79c40 _ZN3per9at_f79c408C_f79c408f_f79c40Ev
// family 0x0f79ce0 _ZN3per9at_f79ce08C_f79ce08f_f79ce0Ev
// family 0x0f7a1a0 _ZN3per9at_f7a1a08C_f7a1a08f_f7a1a0Ev
// family 0x0f7a220 _ZN3per9at_f7a2208C_f7a2208f_f7a220Ev
// family 0x0f7b110 _ZN3per9at_f7b1108C_f7b1108f_f7b110Ev
// family 0x0f7b3d0 _ZN3per9at_f7b3d08C_f7b3d08f_f7b3d0Ev
// family 0x0f7b6c0 _ZN3per9at_f7b6c08C_f7b6c08f_f7b6c0Ev
// family 0x0f7b6f0 _ZN3per9at_f7b6f08C_f7b6f08f_f7b6f0Ev
// family 0x0f7b950 _ZN3per9at_f7b9508C_f7b9508f_f7b950Ev
// family 0x0f7cad0 _ZN3per9at_f7cad08C_f7cad08f_f7cad0Ev
// family 0x0f7cb70 _ZN3per9at_f7cb708C_f7cb708f_f7cb70Ev
// family 0x0f7d020 _ZN3per9at_f7d0208C_f7d0208f_f7d020Ev
// family 0x0f7d100 _ZN3per9at_f7d1008C_f7d1008f_f7d100Ev
// family 0x0f7d170 _ZN3per9at_f7d1708C_f7d1708f_f7d170Ev
// family 0x0f7d1d0 _ZN3per9at_f7d1d08C_f7d1d08f_f7d1d0Ev
// family 0x0f7d230 _ZN3per9at_f7d2308C_f7d2308f_f7d230Ev
// family 0x0f7d270 _ZN3per9at_f7d2708C_f7d2708f_f7d270Ev
// family 0x0f7d2d0 _ZN3per9at_f7d2d08C_f7d2d08f_f7d2d0Ev
// family 0x0f7d390 _ZN3per9at_f7d3908C_f7d3908f_f7d390Ev
// family 0x0f7d3f0 _ZN3per9at_f7d3f08C_f7d3f08f_f7d3f0Ev
// family 0x0f7d4b0 _ZN3per9at_f7d4b08C_f7d4b08f_f7d4b0Ev
// family 0x0f7f660 _ZN3per9at_f7f6608C_f7f6608f_f7f660Ev
// family 0x0f7f710 _ZN3per9at_f7f7108C_f7f7108f_f7f710Ev
// family 0x0f7f9c0 _ZN3per9at_f7f9c08f_f7f9c0EPNS0_10C_f7f9c0_1E
// family 0x0f7ff30 _ZN3per9at_f7ff308C_f7ff308f_f7ff30Ev
