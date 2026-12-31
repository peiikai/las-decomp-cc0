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
#include "actor/steps.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitX; };
}}
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; };
}}

namespace per {
namespace at_1606f0 {
struct C_1606f0;
struct C_1606f0_1;
struct C_1606f0_2;
struct C_1606f0_3;
struct C_1606f0 {
    void f_1606f0(unsigned p1);
    char _0[0x1160];
    C_1606f0_1* m1160;
    char _1168[0x8];
    C_1606f0_2* m1170;
    char _1178[0x8];
    C_1606f0_3* m1180;
};
struct C_1606f0_1 {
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
struct C_1606f0_2 {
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
struct C_1606f0_3 {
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
void C_1606f0::f_1606f0(unsigned p1) {
    unsigned x20_1 = p1 & 1;
    m1160->v21(x20_1);
    m1170->v21(x20_1);
    m1180->v21(x20_1);
}
}

namespace at_160dc0 {
struct C_160dc0_3;
struct C_160dc0;
struct C_160dc0_1;
struct C_160dc0_2;
struct C_160dc0_3 {
};
struct C_160dc0 {
    void sub_0160f50();
    void f_160dc0();
    char _0[0x11a0];
    C_160dc0_3 m11a0;
    char _11a1[0xc];
    unsigned char m11ad;
    char _11ae[0x2f2];
    unsigned char m14a0;
    char _14a1[0x27];
    C_160dc0_2* m14c8;
};
struct C_160dc0_1 {
    void sub_0160840(unsigned);
    void sub_0160f00();
};
struct C_160dc0_2 {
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
    virtual unsigned v30();
    unsigned sub_01310e0(unsigned);
    char _8[0xc4];
    unsigned short mcc;
    char _ce[0xd];
    unsigned char mdb;
};
void C_160dc0::f_160dc0() {
    C_160dc0_1* ad0 = (C_160dc0_1*)&m11a0;
    if (m11ad <= 10) {
        C_160dc0_2* x0_1 = m14c8;
        if (x0_1->v30() >> 0 & 1) {
            m14a0 = 11;
        } else {
            C_160dc0_2* x0_6 = m14c8;
            unsigned char x8_11 = topStep(x0_6->mcc);
            if (x0_6->mdb < x8_11) {
                m14a0 = x0_6->sub_01310e0(m11ad);
            }
        }
    }
    unsigned x1_1 = m14a0;
    if (x1_1 <= 11) {
        if (m11ad != x1_1) {
            ad0->sub_0160840(x1_1);
        }
        m14a0 = 12;
    }
    ad0->sub_0160f00();
    sub_0160f50();
}
}

namespace at_161fb0 {
struct C_161fb0_0;
struct C_161fb0_1;
struct C_161fb0_2;
struct C_161fb0_0 {
    void* m0;
};
struct C_161fb0_1 {
    C_161fb0_2* m0;
};
struct C_161fb0_2 {
    char _0[0x30];
    void* m30;
};
C_161fb0_0* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
LOCAL void* f_161fb0(C_161fb0_1* x0) {
    if (x0) {
        return (void*)((unsigned long (*)(unsigned))x0->m0->m30)((unsigned)(unsigned long)x0);
    }
    C_161fb0_0* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_1620a0 {
struct C_1620a0 {
    void f_1620a0();
    char _0[0x8];
    void* m8;
};
LOCAL void C_1620a0::f_1620a0() {
    ((void (*)(unsigned long))m8)((unsigned long)this);
}
}

namespace at_164830 {
struct C_164830;
struct C_164830_1;
struct C_164830_2;
struct C_164830 {
    void sub_016f650(unsigned, void*);
    void f_164830();
};
struct C_164830_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_164830_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_164830_1* m20;
    char _28[0x8];
};
extern char data_1b61b70;
void C_164830::f_164830() {
    C_164830_1* x0_1p;
    C_164830_2 fr0;
    fr0.m0 = &data_1b61b70;
    fr0.m8 = nullptr;
    fr0.m20 = (C_164830_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_164830_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_016f650(40, &fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_168b30 {
struct C_168b30_0;
struct C_168b30_1;
struct C_168b30_0 {
    char _0[0x1584];
    unsigned m1584;
    float m1588;
};
struct C_168b30_1 {
    C_168b30_0* m0;
    Owner* m8;
};
void sub_0159170(void*);
LOCAL void f_168b30(C_168b30_1* x0) {
    Owner* x19_1;
    C_168b30_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m1584 = 0;
        x20_2->m1588 = 0.2f;
    }
    sub_0159170(x19_1);
}
}

namespace at_168d00 {
struct C_168d00_0;
struct C_168d00_1;
struct C_168d00_0 {
    char _0[0x1584];
    float m1584;
    float m1588;
};
struct C_168d00_1 {
    C_168d00_0* m0;
    Owner* m8;
};
void sub_0159170(void*);
LOCAL void f_168d00(C_168d00_1* x0) {
    Owner* x19_1;
    C_168d00_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m1584 = 0.18f;
        x20_2->m1588 = 0.4f;
    }
    sub_0159170(x19_1);
}
}

namespace at_168ee0 {
struct C_168ee0_0;
struct C_168ee0_1;
struct C_168ee0_0 {
    char _0[0x1584];
    float m1584;
    float m1588;
    unsigned m158c;
    char _1590[0x10];
    V4 m15a0;
};
struct C_168ee0_1 {
    C_168ee0_0* m0;
    Owner* m8;
};
void sub_0159170(void*);
LOCAL void f_168ee0(C_168ee0_1* x0) {
    Owner* x19_1;
    C_168ee0_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m15a0 = vMul(*(V4*)&nn::util::Vector3f::ConstantUnitX, vToFloat(vAllU((!((int)x20_2->m158c < 0) ? 1 : -1))));
        x20_2->m1584 = 0.18f;
        x20_2->m1588 = 0.4f;
    }
    sub_0159170(x19_1);
}
}

namespace at_169aa0 {
struct C_169aa0_2;
struct C_169aa0;
struct C_169aa0_1;
struct C_169aa0_2 {
    void sub_0169ab0(unsigned);
};
struct C_169aa0 {
    void f_169aa0(void* x1, C_169aa0_1* x2);
    char _0[0x8];
    C_169aa0_2 m8;
};
struct C_169aa0_1 {
    unsigned char m0;
};
void C_169aa0::f_169aa0(void* x1, C_169aa0_1* x2) {
    m8.sub_0169ab0(x2->m0);
}
}

namespace at_16ae40 {
struct C_16ae40;
struct C_16ae40_1;
struct C_16ae40_2;
struct C_16ae40 {
    void sub_016aee0(void*);
    void f_16ae40();
};
struct C_16ae40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_16ae40_2 {
    void* m0;
    void* m8;
    char _10[0x10];
    C_16ae40_1* m20;
    char _28[0x8];
};
extern char data_1b61010;
void C_16ae40::f_16ae40() {
    C_16ae40_1* x0_1p;
    C_16ae40_2 fr0;
    fr0.m0 = &data_1b61010;
    fr0.m8 = nullptr;
    fr0.m20 = (C_16ae40_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_16ae40_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_016aee0(&fr0);
    c6.on = false;
    }
    x0_1p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
}
}

namespace at_16aee0 {
struct C_16aee0_6;
struct C_16aee0;
struct C_16aee0_1;
struct C_16aee0_2;
struct C_16aee0_3;
struct C_16aee0_4;
struct C_16aee0_5;
struct C_16aee0_6 {
};
struct C_16aee0 {
    unsigned sub_015e2a0();
    unsigned sub_015e3a0();
    void f_16aee0(C_16aee0_5* x1);
    char _0[0x120];
    unsigned m120;
    char _124[0xc];
    C_16aee0_6 m130;
};
struct C_16aee0_1 {
    void sub_0085af0(void*);
    char _0[0x20];
    C_16aee0_4* m20;
    char _28[0x8];
};
struct C_16aee0_2 {
    char _0[0x20];
    C_16aee0_3* m20;
};
struct C_16aee0_3 {
    virtual void v0();
    virtual void v1();
    virtual C_16aee0_4* v2();
    virtual void v3(void*);
};
struct C_16aee0_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_16aee0_5 {
    char _0[0x20];
    void* m20;
};
extern char data_1cad2f0;
void C_16aee0::f_16aee0(C_16aee0_5* x1) {
    C_16aee0_1 fr0;
    if (sub_015e2a0() >> 0 & 1 && sub_015e3a0() >> 0 & 1) {
        m120 = 40;
        void* x19_2 = &m130;
        C_16aee0_2* x8_3 = (C_16aee0_2*)(!x1->m20 ? (char*)&data_1cad2f0 : (char*)x1);
        C_16aee0_3* x0_4 = x8_3->m20;
        if (x0_4) {
            if ((void*)x8_3 == (void*)x0_4) {
                fr0.m20 = (C_16aee0_4*)&fr0;
                x0_4->v3(&fr0);
            } else {
                fr0.m20 = x0_4->v2();
            }
        } else {
            fr0.m20 = nullptr;
        }
        fr0.sub_0085af0(x19_2);
        C_16aee0_4* x0_6p = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6p) {
            x0_6p->v4();
        } else {
            if (x0_6p) {
                x0_6p->v5();
            }
        }
    }
}
}

namespace at_16b050 {
struct C_16b050;
struct C_16b050_1;
struct C_16b050 {
    void f_16b050(C_16b050_1* x1);
    char _0[0x8];
    void* m8;
};
struct C_16b050_1 {
    void sub_016b060(void*);
};
void C_16b050::f_16b050(C_16b050_1* x1) {
    x1->sub_016b060(m8);
}
}

namespace at_16b760 {
struct C_16b760_3;
struct C_16b760;
struct C_16b760_1;
struct C_16b760_2;
struct C_16b760_3 {
    void sub_016b780(unsigned, unsigned);
};
struct C_16b760 {
    void f_16b760(C_16b760_1* x1, C_16b760_2* x2);
    char _0[0x8];
    C_16b760_3 m8;
};
struct C_16b760_1 {
    unsigned m0;
};
struct C_16b760_2 {
    unsigned char m0;
};
void C_16b760::f_16b760(C_16b760_1* x1, C_16b760_2* x2) {
    m8.sub_016b780(x1->m0, x2->m0 != 0);
}
}

namespace at_16b780 {
struct C_16b780_0 {
    void* m0;
    Owner* m8;
};
void sub_0159170(void*);
void sub_016b850(void*, unsigned, unsigned);
LOCAL void f_16b780(C_16b780_0* x0, unsigned p1, unsigned p2) {
    Owner* x19_1;
    void* x22_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x19_1))) {
        sub_016b850(x22_2, p1, p2 & 1);
    }
    sub_0159170(x19_1);
}
}

namespace at_16b850 {
struct C_16b850;
struct C_16b850_1;
struct C_16b850 {
    void sub_016b890(unsigned) noexcept;
    void f_16b850(unsigned p1, unsigned p2) noexcept;
    char _0[0x1000];
    C_16b850_1* m1000;
};
struct C_16b850_1 {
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
    virtual void v16(unsigned, unsigned);
};
void C_16b850::f_16b850(unsigned p1, unsigned p2) noexcept {
    unsigned long x1 = p1;
    unsigned long x2 = p2;
    if ((unsigned)x1 == 1) {
        sub_016b890((unsigned)x2 & 1);
        return;
    }
    if ((unsigned)x1 == 0) {
        m1000->v16((unsigned)x2 & 1, (unsigned)x2);
    }
}
}

namespace at_16b890 {
struct C_16b890;
struct C_16b890_1;
struct C_16b890 {
    void f_16b890(bool p1) noexcept;
    char _0[0x1000];
    C_16b890_1* m1000;
    char _1008[0x8];
    unsigned m1010;
    unsigned m1014;
    unsigned m1018;
};
struct C_16b890_1 {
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
    virtual void v20(unsigned, bool);
};
void C_16b890::f_16b890(bool p1) noexcept {
    C_16b890_1* x0_1;
    C_16b890_1* x0_2;
    C_16b890_1* x0_3;
    unsigned x1_1;
    unsigned x1_2;
    unsigned x1_3;
    bool x21_1;
    x1_1 = m1010;
    x0_1 = m1000;
    x21_1 = p1;
    x0_1->v20(x1_1, x21_1);
    x0_2 = m1000;
    x1_2 = m1014;
    x0_2->v20(x1_2, x21_1);
    x0_3 = m1000;
    x1_3 = m1018;
    x0_3->v20(x1_3, p1);
}
}

namespace at_16ba60 {
struct C_16ba60_0;
struct C_16ba60_1;
struct C_16ba60_0 {
    char _0[0x14a0];
    unsigned char m14a0;
    char _14a1[0x37];
    void* m14d8;
};
struct C_16ba60_1 {
    C_16ba60_0* m0;
    Owner* m8;
};
void sub_0159170(void*);
void sub_0160750(void*);
LOCAL void f_16ba60(C_16ba60_1* x0) {
    Owner* x19_1;
    C_16ba60_0* x20_2;
    Owner* x0_1 = x0->m8;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m0;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        sub_0160750(x20_2->m14d8);
        x20_2->m14a0 = 1;
    }
    sub_0159170(x19_1);
}
}

namespace at_16c260 {
struct C_16c260_2;
struct C_16c260;
struct C_16c260_1;
struct C_16c260_2 {
    void sub_016c270(void*, void*);
};
struct C_16c260 {
    void f_16c260(C_16c260_1* x1, void* x2);
    char _0[0x8];
    C_16c260_2 m8;
};
struct C_16c260_1 {
    void* m0;
};
void C_16c260::f_16c260(C_16c260_1* x1, void* x2) {
    m8.sub_016c270(x1->m0, x2);
}
}

namespace at_16d000 {
struct C_16d000;
struct C_16d000_1;
struct C_16d000_2;
struct C_16d000 {
    void f_16d000(C_16d000_1* x1, void* x2);
    char _0[0x8];
    C_16d000_2* m8;
};
struct C_16d000_1 {
    void* m0;
};
struct C_16d000_2 {
    void sub_016d010(void*, void*);
};
void C_16d000::f_16d000(C_16d000_1* x1, void* x2) {
    void* x1_1 = x1->m0;
    m8->sub_016d010(x1_1, x2);
}
}

namespace at_16e470 {
struct C_16e470_0;
struct C_16e470_1;
struct C_16e470_2;
struct C_16e470_3;
struct C_16e470_4;
struct C_16e470_0 {
    unsigned m0;
};
struct C_16e470_1 {
    unsigned char m0;
    char _1[0x3];
};
struct C_16e470_2 {
    void* m0;
};
struct C_16e470_3 {
    C_16e470_4* m0;
};
struct C_16e470_4 {
    char _0[0x30];
    void* m30;
};
C_16e470_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_16e470(C_16e470_3* x0, unsigned p1, unsigned p2) {
    unsigned frc_; C_16e470_0& frc = *(C_16e470_0*)&frc_;
    unsigned char fr8_; C_16e470_1& fr8 = *(C_16e470_1*)&fr8_;
    frc.m0 = p1;
    fr8.m0 = p2 & 1;
    if (x0) {
        ((void (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc, (unsigned long)&fr8);
        return;
    }
    C_16e470_2* x0_2 = lib___cxa_allocate_exception(8);
    x0_2->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_2, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_16ef70 {
struct C_16ef70;
struct C_16ef70_1;
struct C_16ef70 {
    void f_16ef70();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_16ef70_1* m20;
};
struct C_16ef70_1 {
    void sub_016ef10();
};
extern char data_1b612e0;
void C_16ef70::f_16ef70() {
    m0 = &data_1b612e0;
    m20->sub_016ef10();
    if (m10 != 0) {
        m8->unlock();
        return;
    }
}
}

namespace at_16efc0 {
struct C_16efc0;
struct C_16efc0_1;
struct C_16efc0 {
    void f_16efc0();
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_16efc0_1* m20;
};
struct C_16efc0_1 {
    void sub_016ef10();
};
extern char data_1b612e0;
void C_16efc0::f_16efc0() {
    m0 = &data_1b612e0;
    m20->sub_016ef10();
    if (m10 != 0) {
        m8->unlock();
    }
    ::operator delete(this);
}
}

}
// family 0x01606f0 _ZN3per9at_1606f08C_1606f08f_1606f0Ej
// family 0x0160dc0 _ZN3per9at_160dc08C_160dc08f_160dc0Ev
// family 0x0161fb0 _ZN3per9at_161fb08f_161fb0EPNS0_10C_161fb0_1E
// family 0x01620a0 _ZN3per9at_1620a08C_1620a08f_1620a0Ev
// family 0x0164830 _ZN3per9at_1648308C_1648308f_164830Ev
// family 0x0168b30 _ZN3per9at_168b308f_168b30EPNS0_10C_168b30_1E
// family 0x0168d00 _ZN3per9at_168d008f_168d00EPNS0_10C_168d00_1E
// family 0x0168ee0 _ZN3per9at_168ee08f_168ee0EPNS0_10C_168ee0_1E
// family 0x0169aa0 _ZN3per9at_169aa08C_169aa08f_169aa0EPvPNS0_10C_169aa0_1E
// family 0x016ae40 _ZN3per9at_16ae408C_16ae408f_16ae40Ev
// family 0x016aee0 _ZN3per9at_16aee08C_16aee08f_16aee0EPNS0_10C_16aee0_5E
// family 0x016b050 _ZN3per9at_16b0508C_16b0508f_16b050EPNS0_10C_16b050_1E
// family 0x016b760 _ZN3per9at_16b7608C_16b7608f_16b760EPNS0_10C_16b760_1EPNS0_10C_16b760_2E
// family 0x016b780 _ZN3per9at_16b7808f_16b780EPNS0_10C_16b780_0Ejj
// family 0x016b850 _ZN3per9at_16b8508C_16b8508f_16b850Ejj
// family 0x016b890 _ZN3per9at_16b8908C_16b8908f_16b890Eb
// family 0x016ba60 _ZN3per9at_16ba608f_16ba60EPNS0_10C_16ba60_1E
// family 0x016c260 _ZN3per9at_16c2608C_16c2608f_16c260EPNS0_10C_16c260_1EPv
// family 0x016d000 _ZN3per9at_16d0008C_16d0008f_16d000EPNS0_10C_16d000_1EPv
// family 0x016e470 _ZN3per9at_16e4708f_16e470EPNS0_10C_16e470_3Ejj
// family 0x016ef70 _ZN3per9at_16ef708C_16ef708f_16ef70Ev
// family 0x016efc0 _ZN3per9at_16efc08C_16efc08f_16efc0Ev
