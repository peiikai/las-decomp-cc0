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
#include "actor/single.h"
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantUnitY; };
}}

namespace per {
namespace at_954310 {
struct C_954310;
struct C_954310_1;
struct C_954310_2;
struct C_954310_3;
struct C_954310_4;
struct C_954310 {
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
    C_954310_3 f_954310(void* x1, void* x2);
    char _8[0x50];
    void* m58;
    char _60[0x28];
    C_954310_2* m88;
};
struct C_954310_1 {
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
struct C_954310_2 {
    char _0[0x210];
    unsigned m210;
};
struct C_954310_3 {
    C_954310_3() {}
    C_954310_3(const C_954310_3&);
    C_954310_1* m0;
    Owner* m8;
};
struct C_954310_4 {
    void sub_0087140(void*, void*, void*);
    C_954310_1* m0;
    Owner* m8;
};
C_954310_3 C_954310::f_954310(void* x1, void* x2) {
    bool x0_3;
    Owner* x20_2;
    Owner* x21_1;
    C_954310_1* x21_2;
    C_954310_2* x8_1;
    Owner* x8_12;
    C_954310_1* x8_3;
    bool x8_7;
    C_954310_3 result;
    C_954310_4 fr0;
    x8_1 = m88;
    if (!x8_1 || x8_1->m210 == 0) {
        result.m0 = nullptr;
        result.m8 = nullptr;
    } else {
        fr0.sub_0087140(m58, x1, x2);
        x8_3 = fr0.m0;
        x21_1 = fr0.m8;
        if (isAlive(RareCopy((const void*)x8_3, (Owner*)x21_1))) {
            x21_2 = fr0.m0;
            {
            auto c4_ = [&]() INLINE {
                Owner* x20_3e = fr0.m8;
                if (x20_3e) {
                    x20_3e->__release_shared();
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_3 = v21();
            c4.on = false;
            }
            x8_7 = isActive((const void*)x21_2);
            x21_2->m40 = (x0_3 == 0 ? x21_2->m40 & 0xfffffffe : x21_2->m40 | 1);
            if (x8_7 != isActive((const void*)x21_2)) {
                [&]() INLINE noexcept { x21_2->v10(); }();
            }
            x8_12 = fr0.m8;
            fr0.m0 = nullptr;
            fr0.m8 = nullptr;
            result.m0 = x21_2;
            result.m8 = x8_12;
        } else {
            x20_2 = fr0.m8;
            result.m0 = nullptr;
            result.m8 = nullptr;
            if (x20_2) {
                x20_2->__release_shared();
            }
        }
    }
    return result;
}
}

namespace at_9544e0 {
struct C_9544e0;
struct C_9544e0_1;
struct C_9544e0 {
    void sub_095dec0();
    void sub_095df60();
    void sub_095e350();
    void f_9544e0();
    char _0[0x88];
    C_9544e0_1* m88;
};
struct C_9544e0_1 {
    char _0[0x178];
    unsigned m178;
};
void C_9544e0::f_9544e0() {
    C_9544e0_1* x8_1 = m88;
    if (x8_1) {
        unsigned long x8_2 = x8_1->m178;
        if ((unsigned)x8_2 != 3) {
            if ((unsigned)x8_2 != 2) {
                if ((unsigned)x8_2 != 1) {
                    return;
                }
                sub_095dec0();
                return;
            }
            sub_095df60();
            return;
        }
        sub_095e350();
        return;
    }
}
}

namespace at_955f70 {
struct C_955f70;
struct C_955f70_1;
struct C_955f70_2;
struct C_955f70 {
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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual unsigned v90();
    void f_955f70(C_955f70_2* x1);
    char _8[0xd0];
    C_955f70_1* md8;
    Owner* me0;
};
struct C_955f70_1 {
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
    virtual void v38(unsigned);
    char _8[0x3b];
    unsigned char m43;
};
struct C_955f70_2 {
    char _0[0x18];
    unsigned m18;
};
void C_955f70::f_955f70(C_955f70_2* x1) {
    unsigned x1_1;
    C_955f70_1* x8_1 = md8;
    Owner* x21_1 = me0;
    if (x21_1) {
        x21_1->__add_shared();
    }
    bool x22_1 = x8_1 && (x8_1->m43 & 64) == 0;
    if (x21_1) {
        x21_1->__release_shared();
    }
    if (!x22_1) {
        return;
    }
    unsigned x8_4 = x1->m18;
    if (x8_4 == 2) {
        x1_1 = v90() == 1;
    } else {
        if (x8_4 != 0) {
            x1_1 = 1;
        } else {
            x1_1 = 0;
        }
    }
    md8->v38(x1_1);
}
}

namespace at_956060 {
struct C_956060;
struct C_956060_1;
struct C_956060 {
    unsigned long f_956060();
    char _0[0x88];
    C_956060_1* m88;
};
struct C_956060_1 {
    char _0[0xd8];
    unsigned md8;
};
unsigned long C_956060::f_956060() {
    return (unsigned long)m88->md8;
}
}

namespace at_956070 {
struct C_956070;
struct C_956070_1;
struct C_956070_2;
struct C_956070_3;
struct C_956070_4;
struct C_956070_5;
struct C_956070 {
    C_956070_2 f_956070();
    char _0[0x88];
    C_956070_1* m88;
};
struct C_956070_1 {
    char _0[0x10];
    void* m10;
    unsigned m18;
};
struct C_956070_2 {
    void sub_0fbbe50(void*, void*);
    C_956070_2() {}
    C_956070_2(const C_956070_2&);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_956070_3 {
    void sub_08d4d40(void*, void*);
    char _0[0x108];
    unsigned long m108;
};
struct C_956070_4 {
    void sub_095af30(void*, void*);
    char _0[0x10];
};
struct C_956070_5 {
    void* m0;
    unsigned long m8;
};
void sub_0fb9660();
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_16d406d;
extern Single<1208>* data_1cc6db8;
C_956070_2 C_956070::f_956070() {
    void* x20_2;
    C_956070_1* x21_1;
    unsigned long x8_1;
    unsigned long x8_7;
    void* x9_1;
    C_956070_2 result;
    C_956070_3 fr20;
    C_956070_4 fr10;
    C_956070_5 fr0;
    x21_1 = m88;
    if (!x21_1) {
        goto L956130;
    }
n1:;
    fr20.m108 = 0;
    (unsigned long)__builtin_memset(&fr20, 0, 260);
    x8_1 = x21_1->m18;
    if ((unsigned)x8_1 == 0) {
        goto L956130;
    }
n2:;
    x9_1 = x21_1->m10;
    fr0.m0 = x9_1;
    fr0.m8 = (unsigned long)(!x9_1 ? 0 : x8_1);
    fr10.sub_095af30(this, &fr0);
    fr0.m0 = &data_16d406d;
    fr0.m8 = 9;
    fr20.sub_08d4d40(&fr0, &fr10);
    x20_2 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    x8_7 = fr20.m108;
    fr0.m0 = &fr20;
    fr0.m8 = x8_7;
    result.sub_0fbbe50(x20_2, &fr0);
L95611c:;
    return result;
L956130:;
    result.m0 = nullptr;
    result.m18 = nullptr;
    result.m8 = nullptr;
    result.m10 = nullptr;
    goto L95611c;
}
}

namespace at_956170 {
struct C_956170;
struct C_956170_1;
struct C_956170_2;
struct C_956170_3;
struct C_956170_4;
struct C_956170_5;
struct C_956170 {
    C_956170_2 f_956170();
    char _0[0x88];
    C_956170_1* m88;
};
struct C_956170_1 {
    char _0[0xe0];
    void* me0;
    unsigned me8;
};
struct C_956170_2 {
    void sub_0fbbe50(void*, void*);
    C_956170_2() {}
    C_956170_2(const C_956170_2&);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_956170_3 {
    void sub_01448a0(void*, void*);
    char _0[0x108];
    unsigned long m108;
};
struct C_956170_4 {
    void* m0;
    unsigned long m8;
};
struct C_956170_5 {
    void* m0;
    void* m8;
};
void sub_0fb9660();
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_16d0a6a;
extern Single<1208>* data_1cc6db8;
C_956170_2 C_956170::f_956170() {
    C_956170_1* x20_1;
    unsigned long x8_1;
    void* x8_4;
    void* x9_4;
    unsigned long x9_5;
    C_956170_2 result;
    C_956170_3 fr20;
    C_956170_4 fr10;
    C_956170_5 fr0;
    x20_1 = m88;
    if (!x20_1) {
        goto L95621c;
    }
n1:;
    fr20.m108 = 0;
    (unsigned long)__builtin_memset(&fr20, 0, 260);
    x8_1 = x20_1->me8;
    if ((unsigned)x8_1 == 0) {
        goto L95621c;
    }
n2:;
    fr10.m0 = &data_16d0a6a;
    fr10.m8 = 9;
    x9_4 = x20_1->me0;
    fr0.m0 = x9_4;
    fr0.m8 = (void*)(unsigned long)(!x9_4 ? 0 : x8_1);
    fr20.sub_01448a0(&fr10, &fr0);
    x8_4 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    x9_5 = fr20.m108;
    fr10.m0 = &fr20;
    fr10.m8 = x9_5;
    result.sub_0fbbe50(x8_4, &fr10);
L956208:;
    return result;
L95621c:;
    result.m0 = nullptr;
    result.m18 = nullptr;
    result.m8 = nullptr;
    result.m10 = nullptr;
    goto L956208;
}
}

namespace at_956260 {
struct C_956260;
struct C_956260_1;
struct C_956260_2;
struct C_956260_3;
struct C_956260_4;
struct C_956260_5;
struct C_956260 {
    C_956260_2 f_956260();
    char _0[0x88];
    C_956260_1* m88;
};
struct C_956260_1 {
    char _0[0x88];
    void* m88;
    unsigned m90;
};
struct C_956260_2 {
    void sub_0fbbe50(void*, void*);
    C_956260_2() {}
    C_956260_2(const C_956260_2&);
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_956260_3 {
    void sub_01448a0(void*, void*);
    char _0[0x108];
    unsigned long m108;
};
struct C_956260_4 {
    void* m0;
    unsigned long m8;
};
struct C_956260_5 {
    void* m0;
    void* m8;
};
void sub_0fb9660();
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_16dc493;
extern Single<1208>* data_1cc6db8;
C_956260_2 C_956260::f_956260() {
    C_956260_1* x20_1;
    unsigned long x8_1;
    void* x8_4;
    void* x9_4;
    unsigned long x9_5;
    C_956260_2 result;
    C_956260_3 fr20;
    C_956260_4 fr10;
    C_956260_5 fr0;
    x20_1 = m88;
    if (!x20_1) {
        goto L95629c;
    }
n1:;
    fr20.m108 = 0;
    (unsigned long)__builtin_memset(&fr20, 0, 260);
    x8_1 = x20_1->m90;
    if ((unsigned)x8_1 != 0) {
        goto L9562b8;
    }
L95629c:;
    result.m0 = nullptr;
    result.m18 = nullptr;
    result.m8 = nullptr;
    result.m10 = nullptr;
L9562a4:;
    return result;
L9562b8:;
    fr10.m0 = &data_16dc493;
    fr10.m8 = 10;
    x9_4 = x20_1->m88;
    fr0.m0 = x9_4;
    fr0.m8 = (void*)(unsigned long)(!x9_4 ? 0 : x8_1);
    fr20.sub_01448a0(&fr10, &fr0);
    x8_4 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    x9_5 = fr20.m108;
    fr10.m0 = &fr20;
    fr10.m8 = x9_5;
    result.sub_0fbbe50(x8_4, &fr10);
    goto L9562a4;
}
}

namespace at_956360 {
struct C_956360;
struct C_956360_1;
struct C_956360_2;
struct C_956360 {
    C_956360_1 f_956360();
    char _0[0x88];
    C_956360_2* m88;
};
struct C_956360_1 {
    C_956360_1() {}
    C_956360_1(const C_956360_1&);
    void* m0;
    unsigned long m8;
};
struct C_956360_2 {
    char _0[0xf0];
    void* mf0;
    unsigned mf8;
};
C_956360_1 C_956360::f_956360() {
    C_956360_1 result;
    C_956360_2* x9_1 = m88;
    void* x10_1 = x9_1->mf0;
    unsigned long x9_2 = x9_1->mf8;
    result.m0 = x10_1;
    if (!x10_1) {
        x9_2 = 0;
    }
    result.m8 = x9_2;
    return result;
}
}

namespace at_956380 {
struct C_956380;
struct C_956380_1;
struct C_956380_2;
struct C_956380_3;
struct C_956380 {
    C_956380_1 f_956380(unsigned long x1);
    char _0[0x58];
    C_956380_2* m58;
};
struct C_956380_1 {
    void sub_002ebe0(void*);
    C_956380_1() {}
    C_956380_1(const C_956380_1&);
    void* m0;
    void* m8;
};
struct C_956380_2 {
    C_956380_3* sub_0022780(unsigned long);
    char _0[0x100];
    unsigned long m100;
    unsigned long m108;
};
struct C_956380_3 {
    void* m0;
};
C_956380_1 C_956380::f_956380(unsigned long x1) {
    C_956380_1 result;
    C_956380_2* x0_1 = m58;
    if ((long)(x0_1->m108 - x0_1->m100) >> 3 > x1) {
        result.sub_002ebe0(x0_1->sub_0022780(x1)->m0);
        return result;
    }
    result.m0 = nullptr;
    result.m8 = nullptr;
    return result;
}
}

namespace at_957750 {
struct C_957750_8;
struct C_957750;
struct C_957750_2;
struct C_957750_1;
struct C_957750_3;
struct C_957750_4;
struct C_957750_5;
struct C_957750_6;
struct C_957750_7;
struct C_957750_8 {
};
struct C_957750 {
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
    virtual unsigned v37();
    C_957750_3 f_957750();
    char _8[0x50];
    C_957750_7* m58;
    char _60[0x118];
    C_957750_1* m178;
    Owner* m180;
    char _188[0x128];
    C_957750_8 m2b0;
};
struct C_957750_2 {
    Wide m0;
};
struct C_957750_1 {
    void sub_0fb63e0();
    char _0[0x43];
    unsigned char m43;
    char _44[0x6c];
    C_957750_2 mb0;
    char _c0[0x20];
    unsigned char me0;
};
struct C_957750_3 {
    void sub_00307a0(void*, void*, void*, void*, float);
    C_957750_3() {}
    C_957750_3(const C_957750_3&);
};
struct C_957750_4 {
    Wide m0;
};
struct C_957750_5 {
    V4 m0;
};
struct C_957750_6 {
    unsigned m0;
    unsigned m4;
    void* m8;
};
struct C_957750_7 {
    char _0[0x80];
    C_957750_1* m80;
    char _88[0x20];
    unsigned ma8;
};
extern C_957750_2 data_1cc6e10;
C_957750_3 C_957750::f_957750() {
    unsigned x0_2;
    Owner* x21_1;
    C_957750_1* x22_1;
    C_957750_1* x8_1;
    unsigned long x8_13;
    C_957750_2* x8_5;
    C_957750_3 result;
    C_957750_4 fr20;
    C_957750_5 fr10;
    C_957750_6 fr0;
    x8_1 = m178;
    x21_1 = m180;
    if (!x21_1) {
        goto L957788;
    }
n1:;
    x21_1->__add_shared();
L957788:;
    if (x8_1 && !((unsigned long)x8_1->m43 >> 6 & 1)) {
        goto L957870;
    }
L957794:;
    x22_1 = m58->m80;
    if (!x22_1) {
        goto L957864;
    }
n4:;
    if (x22_1->me0 != 0) {
        goto L95783c;
    }
L9577a8:;
    x8_5 = &x22_1->mb0;
L9577ac:;
    put16(fr20.m0, x8_5->m0);
    if (x21_1) {
        goto L957848;
    }
L9577d0:;
    fr10.m0 = vSub(vMake(0.0f, 0.0f, 0.0f, 0.0f), *(V4*)&nn::util::Vector3f::ConstantUnitY);
    x0_2 = v37();
    x8_13 = m58->ma8;
    fr0.m0 = x0_2;
    fr0.m4 = (unsigned)x8_13;
    fr0.m8 = nullptr;
    result.sub_00307a0(&m2b0, &fr20, &fr10, &fr0, 35.0f);
    return result;
L95783c:;
    [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
    goto L9577a8;
L957848:;
    x21_1->__release_shared();
    goto L9577d0;
L957864:;
    x8_5 = &data_1cc6e10;
    goto L9577ac;
L957870:;
    x22_1 = m178;
    if (x22_1->me0 == 0) {
        goto L9577a8;
    }
n8:;
    [&]() INLINE noexcept { x22_1->sub_0fb63e0(); }();
    goto L9577a8;
}
}

namespace at_957d60 {
struct C_957d60;
struct C_957d60_1;
struct C_957d60 {
    unsigned long f_957d60();
    char _0[0x88];
    C_957d60_1* m88;
};
struct C_957d60_1 {
    char _0[0x158];
    unsigned char m158;
};
unsigned long C_957d60::f_957d60() {
    return (unsigned long)m88->m158;
}
}

namespace at_95a5b0 {
struct C_95a5b0;
struct C_95a5b0_1;
struct C_95a5b0_2;
struct C_95a5b0 {
    void f_95a5b0();
    C_95a5b0_2* m0;
    char _8[0x8];
    void* m10;
    void* m18;
};
struct C_95a5b0_1 {
    void sub_0075ac0(void*);
    char _0[0x8];
    Owner* m8;
};
struct C_95a5b0_2 {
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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual unsigned v102(void*, void*);
    char _8[0x38];
    unsigned m40;
};
void C_95a5b0::f_95a5b0() {
    void* x1;
    C_95a5b0_1 fr0;
    C_95a5b0_2* x0_1 = m0;
    if ((x0_1->m40 & 1073741847) == 23 && !(x0_1->v102(x1, m10) >> 0 & 1)) {
        fr0.sub_0075ac0(m18);
        Owner* x19_2 = fr0.m8;
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
}
}

namespace at_95a890 {
struct C_95a890;
struct C_95a890_1;
struct C_95a890 {
    void f_95a890(void* x1);
    char _0[0x8];
    C_95a890_1* m8;
    char _10[0x8];
    void* m18;
};
struct C_95a890_1 {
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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102(void*, void*);
    char _8[0x38];
    unsigned m40;
};
void C_95a890::f_95a890(void* x1) {
    C_95a890_1* x0_1 = m8;
    if ((x0_1->m40 & 1073741847) == 23) {
        x0_1->v102(x1, m18);
        return;
    }
}
}

namespace at_95ad10 {
struct C_95ad10;
struct C_95ad10_1;
struct C_95ad10_3;
struct C_95ad10_2;
struct C_95ad10_5;
struct C_95ad10_4;
struct C_95ad10_6;
struct C_95ad10_7;
struct C_95ad10_8;
struct C_95ad10_9;
struct C_95ad10 {
    unsigned f_95ad10(C_95ad10_8* x1);
    C_95ad10_6* m0;
    void* m8;
    C_95ad10_7* m10;
    void* m18;
};
struct C_95ad10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_95ad10_3 {
    unsigned char m0;
};
struct C_95ad10_2 {
    unsigned short m0;
    C_95ad10_3 m2;
};
struct C_95ad10_5 {
    unsigned char m0;
};
struct C_95ad10_4 {
    unsigned short m0;
    C_95ad10_5 m2;
};
struct C_95ad10_6 {
    unsigned char m0;
};
struct C_95ad10_7 {
    unsigned char m0;
};
struct C_95ad10_8 {
    char _0[0x8];
    C_95ad10_1* m8;
    C_95ad10_9* m10;
};
struct C_95ad10_9 {
    C_95ad10_2* m0;
    C_95ad10_4* m8;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
unsigned C_95ad10::f_95ad10(C_95ad10_8* x1) {
    unsigned x10_4;
    unsigned x10_9;
    unsigned x11_2;
    unsigned x11_5;
    C_95ad10_1* x19_1;
    unsigned x20_2;
    C_95ad10_2* x21_1;
    C_95ad10_3* x21_2;
    C_95ad10_1* x21_3;
    C_95ad10_4* x22_2;
    C_95ad10_5* x22_3;
    unsigned long x23_1;
    unsigned long x23_2;
    C_95ad10_6* x8_4;
    C_95ad10_7* x8_9;
    unsigned long x9_15;
    unsigned long x9_7;
    x19_1 = x1->m8;
    if (!x19_1) {
        goto L95ad48;
    }
n1:;
    ((Owner*)x19_1)->__add_shared();
L95ad48:;
    x21_1 = x1->m10->m0;
    x23_1 = x21_1->m0;
    x21_2 = &x21_1->m2;
    if (!x19_1) {
        goto tail1;
    }
n2:;
    ((Owner*)x19_1)->__add_shared();
    ((Owner*)x19_1)->__release_shared();
    goto tail1;
n5:;
    x9_7 = (unsigned long)((unsigned long)((char*)x8_4 + x23_1));
L95ad98:;
    if (x8_4 >= (__typeof__(x8_4))x9_7) {
        goto L95ade8;
    }
n6:;
    x10_4 = x21_2->m0;
    x21_2 = x21_2 + 1;
    x11_2 = x8_4->m0;
    x8_4 = x8_4 + 1;
    if (x10_4 == x11_2) {
        goto L95ad98;
    }
n7:;
    x20_2 = 0;
L95adb4:;
    if (!x19_1) {
        goto L95add0;
    }
L95adb8:;
    ((Owner*)x19_1)->__release_shared();
L95add0:;
    return x20_2;
L95ade8:;
    x21_3 = x1->m8;
    if (!x21_3) {
        goto L95ae04;
    }
n10:;
    ((Owner*)x21_3)->__add_shared();
L95ae04:;
    x22_2 = x1->m10->m8;
    x23_2 = x22_2->m0;
    x22_3 = &x22_2->m2;
    if (!x21_3) {
        goto tail2;
    }
n11:;
    ((Owner*)x21_3)->__add_shared();
    ((Owner*)x21_3)->__release_shared();
    goto tail2;
n14:;
    x9_15 = (unsigned long)((unsigned long)((char*)x8_9 + x23_2));
L95ae54:;
    if (x8_9 >= (__typeof__(x8_9))x9_15) {
        goto L95aeac;
    }
n15:;
    x10_9 = x22_3->m0;
    x22_3 = x22_3 + 1;
    x11_5 = x8_9->m0;
    x8_9 = x8_9 + 1;
    if (x10_9 == x11_5) {
        goto L95ae54;
    }
L95ae6c:;
    x20_2 = 0;
    if (!x21_3) {
        goto L95adb4;
    }
L95ae74:;
    if (__atomic_fetch_sub((unsigned long*)((char*)x21_3 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L95adb4;
    }
n18:;
    x21_3->v2();
    ((Owner*)x21_3)->__release_weak();
    if (x19_1) {
        goto L95adb8;
    }
    goto L95add0;
L95aeac:;
    x20_2 = 1;
    if (x21_3) {
        goto L95ae74;
    }
    goto L95adb4;
tail1:;
    x8_4 = m0;
    if (x8_4 && (unsigned long)m8 == x23_1) {
        goto n5;
    }
L95aed8:;
    x20_2 = 0;
    if (x19_1) {
        goto L95adb8;
    }
    goto L95add0;
tail2:;
    x8_9 = m10;
    if (x8_9 && (unsigned long)m18 == x23_2) {
        goto n14;
    }
    goto L95ae6c;
}
}

namespace at_95c670 {
struct C_95c670_2;
struct C_95c670;
struct C_95c670_1;
struct C_95c670_2 {
    void sub_095c690(unsigned);
};
struct C_95c670 {
    void f_95c670(C_95c670_1* x1);
    char _0[0x8];
    C_95c670_2 m8;
};
struct C_95c670_1 {
    unsigned char m0;
};
void C_95c670::f_95c670(C_95c670_1* x1) {
    m8.sub_095c690(x1->m0 != 0);
}
}

namespace at_95ceb0 {
struct C_95ceb0;
struct C_95ceb0_1;
struct C_95ceb0_2;
struct C_95ceb0_3;
struct C_95ceb0_4;
struct C_95ceb0 {
    void sub_095cfd0(void*);
    void f_95ceb0(C_95ceb0_2* x1, void* x2, unsigned p3, C_95ceb0_3* x4, C_95ceb0_4* x5);
};
struct C_95ceb0_1 {
    void* m0;
    char _8[0x40];
    void* m48;
    Owner* m50;
    void* m58;
    unsigned char m60;
    char _61[0x3];
    unsigned m64;
    unsigned m68;
    char _6c[0x4];
    void* m70;
    void* m78;
    unsigned m80;
};
struct C_95ceb0_2 {
    char _0[0x18];
    void* m18;
    Owner* m20;
};
struct C_95ceb0_3 {
    unsigned m0;
};
struct C_95ceb0_4 {
    unsigned m0;
};
void sub_0fab9d0(unsigned, void*);
extern char data_1bdcb40;
extern char data_1c31358;
void C_95ceb0::f_95ceb0(C_95ceb0_2* x1, void* x2, unsigned p3, C_95ceb0_3* x4, C_95ceb0_4* x5) {
    C_95ceb0_1* x0_2;
    Owner* x23_2;
    unsigned long x24_2;
    unsigned long x25_2;
    void* x9_1;
    x0_2 = (C_95ceb0_1*)::operator new(136);
    x25_2 = x4->m0;
    x24_2 = x5->m0;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    sub_0fab9d0((unsigned)(unsigned long)x0_2, x1);
    cw.on = false;
    x0_2->m0 = &data_1c31358;
    x9_1 = x1->m18;
    x23_2 = x1->m20;
    if (x23_2) {
        x23_2->__add_shared();
        x0_2->m48 = x9_1;
        x0_2->m50 = x23_2;
        x23_2->__add_weak();
        x23_2->__release_shared();
    } else {
        x0_2->m48 = x9_1;
        x0_2->m50 = nullptr;
    }
    x0_2->m58 = x2;
    x0_2->m60 = p3;
    x0_2->m0 = &data_1bdcb40;
    x0_2->m64 = (unsigned)x25_2;
    x0_2->m68 = (unsigned)x24_2;
    x0_2->m70 = nullptr;
    x0_2->m80 = 0;
    x0_2->m78 = nullptr;
    sub_095cfd0(x0_2);
}
}

namespace at_95d5c0 {
struct C_95d5c0;
struct C_95d5c0_1;
struct C_95d5c0 {
    void f_95d5c0();
    char _0[0x70];
    void* m70;
    C_95d5c0_1* m78;
};
struct C_95d5c0_1 {
    void sub_095dd00();
};
void sub_095dd00(void*);
LOCAL void C_95d5c0::f_95d5c0() {
    C_95d5c0_1* x8_1 = m78;
    m70 = nullptr;
    m78 = nullptr;
    x8_1->sub_095dd00();
    sub_095dd00(nullptr);
}
}

namespace at_95dbb0 {
struct C_95dbb0;
struct C_95dbb0_1;
struct C_95dbb0_2;
struct C_95dbb0 {
    void sub_0fac040() noexcept;
    void f_95dbb0();
    char _0[0x70];
    C_95dbb0_2* m70;
};
struct C_95dbb0_1 {
    char _0[0x1d0];
    void* m1d0;
};
struct C_95dbb0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned v3();
    virtual void v4();
};
void sub_081c100();
void sub_081c430();
extern std::unique_ptr<Single<480>, void (*)(Single<480>*)> data_1cb24d8;
void C_95dbb0::f_95dbb0() {
    if (((C_95dbb0_1*)single<480>(&data_1cb24d8, (void*)sub_081c100, (void*)sub_081c430))->m1d0) {
        return;
    }
    C_95dbb0_2* x0_4 = m70;
    if (x0_4) {
        if (!(x0_4->v3() >> 0 & 1)) {
            C_95dbb0_2* x0_6 = m70;
            x0_6->v4();
        }
        C_95dbb0_2* x0_7 = m70;
        if (!x0_7 || x0_7->v3() >> 0 & 1) {
            sub_0fac040();
            return;
        }
        return;
    }
    sub_0fac040();
}
}

namespace at_95e6a0 {
struct C_95e6a0;
struct C_95e6a0_1;
struct C_95e6a0 {
    unsigned f_95e6a0();
    char _0[0x8];
    C_95e6a0_1* m8;
    void* m10;
};
struct C_95e6a0_1 {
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
    virtual unsigned v44();
};
unsigned C_95e6a0::f_95e6a0() {
    C_95e6a0_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        return 0;
    }
    return m8->v44();
}
}

namespace at_95e860 {
struct C_95e860;
struct C_95e860_1;
struct C_95e860_2;
struct C_95e860_3;
struct C_95e860_4;
struct C_95e860_5;
struct C_95e860 {
    void f_95e860(C_95e860_4* x1, C_95e860_5* x2);
    char _0[0x8];
    C_95e860_3* m8;
};
struct C_95e860_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float);
};
struct C_95e860_2 {
    char _0[0xa0];
    unsigned long ma0;
    char _a8[0x10];
    unsigned mb8;
};
struct C_95e860_3 {
    char _0[0x1b8];
    C_95e860_2* m1b8;
    Owner* m1c0;
};
struct C_95e860_4 {
    int m0;
};
struct C_95e860_5 {
    unsigned m0;
};
void C_95e860::f_95e860(C_95e860_4* x1, C_95e860_5* x2) {
    C_95e860_1* x0_1;
    Owner* x19_1;
    unsigned x20_1;
    unsigned long x21_1;
    C_95e860_2* x22_1;
    bool x23_1;
    C_95e860_3* x8_1;
    x8_1 = m8;
    x21_1 = (long)x1->m0;
    x20_1 = x2->m0;
    x22_1 = x8_1->m1b8;
    x19_1 = x8_1->m1c0;
    if (x19_1) {
        x19_1->__add_shared();
        x19_1->__add_shared();
    }
    x23_1 = isAlive((const void*)x22_1);
    if (x19_1) {
        x19_1->__release_shared();
    }
    if (x23_1 && (int)x22_1->mb8 > (int)x21_1 && !(x21_1 >> 31 & 1)) {
        x0_1 = *(C_95e860_1**)((char*)x22_1->ma0 + (x21_1 << 3));
        if (x0_1) {
            auto cw_ = [&]() INLINE {
                if (x19_1) {
                    x19_1->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_1->v9((float)(int)x20_1);
            cw.on = false;
        }
    }
    if (x19_1) {
        x19_1->__release_shared();
    }
}
}

namespace at_95f900 {
struct C_95f900;
struct C_95f900_1;
struct C_95f900_2;
struct C_95f900 {
    unsigned f_95f900();
    char _0[0x8];
    C_95f900_1* m8;
    void* m10;
};
struct C_95f900_1 {
    char _0[0x178];
    C_95f900_2* m178;
    Owner* m180;
};
struct C_95f900_2 {
    char _0[0x180];
    unsigned short m180;
};
unsigned C_95f900::f_95f900() {
    unsigned x20_3;
    C_95f900_1* x8_1 = m8;
    void* x20_1 = m10;
    if (!isAlive(Copy((const void*)x8_1, (Owner*)x20_1))) {
        x20_3 = 0;
    } else {
        C_95f900_1* x8_4 = m8;
        C_95f900_2* x20_2 = x8_4->m178;
        Owner* x19_2 = x8_4->m180;
        if (x19_2) {
            x19_2->__add_shared();
            x19_2->__add_shared();
        }
        bool x21_2 = isAlive((const void*)x20_2);
        if (x19_2) {
            x19_2->__release_shared();
        }
        if (!x21_2) {
            x20_3 = 0;
        } else {
            x20_3 = x20_2->m180 & 63;
        }
        if (x19_2) {
            x19_2->__release_shared();
        }
    }
    return x20_3;
}
}

}
// family 0x0954310 _ZN3per9at_9543108C_9543108f_954310EPvS2_
// family 0x09544e0 _ZN3per9at_9544e08C_9544e08f_9544e0Ev
// family 0x0955f70 _ZN3per9at_955f708C_955f708f_955f70EPNS0_10C_955f70_2E
// family 0x0956060 _ZN3per9at_9560608C_9560608f_956060Ev
// family 0x0956070 _ZN3per9at_9560708C_9560708f_956070Ev
// family 0x0956170 _ZN3per9at_9561708C_9561708f_956170Ev
// family 0x0956260 _ZN3per9at_9562608C_9562608f_956260Ev
// family 0x0956360 _ZN3per9at_9563608C_9563608f_956360Ev
// family 0x0956380 _ZN3per9at_9563808C_9563808f_956380Em
// family 0x0957750 _ZN3per9at_9577508C_9577508f_957750Ev
// family 0x0957d60 _ZN3per9at_957d608C_957d608f_957d60Ev
// family 0x095a5b0 _ZN3per9at_95a5b08C_95a5b08f_95a5b0Ev
// family 0x095a890 _ZN3per9at_95a8908C_95a8908f_95a890EPv
// family 0x095ad10 _ZN3per9at_95ad108C_95ad108f_95ad10EPNS0_10C_95ad10_8E
// family 0x095c670 _ZN3per9at_95c6708C_95c6708f_95c670EPNS0_10C_95c670_1E
// family 0x095ceb0 _ZN3per9at_95ceb08C_95ceb08f_95ceb0EPNS0_10C_95ceb0_2EPvjPNS0_10C_95ceb0_3EPNS0_10C_95ceb0_4E
// family 0x095d5c0 _ZN3per9at_95d5c08C_95d5c08f_95d5c0Ev
// family 0x095dbb0 _ZN3per9at_95dbb08C_95dbb08f_95dbb0Ev
// family 0x095e6a0 _ZN3per9at_95e6a08C_95e6a08f_95e6a0Ev
// family 0x095e860 _ZN3per9at_95e8608C_95e8608f_95e860EPNS0_10C_95e860_4EPNS0_10C_95e860_5E
// family 0x095f900 _ZN3per9at_95f9008C_95f9008f_95f900Ev
