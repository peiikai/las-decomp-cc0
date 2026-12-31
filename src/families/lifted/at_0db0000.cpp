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
#include "actor/copies.h"
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace util {
struct IMPORT Vector3f { static char ConstantZero; };
}}

namespace per {
namespace at_db0920 {
struct C_db0920_3;
struct C_db0920;
struct C_db0920_1;
struct C_db0920_2;
struct C_db0920_4;
struct C_db0920_3 {
    void sub_0d95980(void*);
};
struct C_db0920 {
    void f_db0920(C_db0920_2* x1, unsigned p2);
    char _0[0x210];
    C_db0920_3 m210;
    char _211[0x20];
    unsigned char m231;
    unsigned char m232;
    unsigned char m233;
    char _234[0x1];
    unsigned char m235;
    char _236[0x3];
    unsigned char m239;
    char _23a[0x2];
    unsigned char m23c;
    char _23d[0x2];
    unsigned char m23f;
};
struct C_db0920_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_db0920_2 {
    char _0[0x1ba8];
    C_db0920_4* m1ba8;
};
struct C_db0920_4 {
    unsigned char m0;
};
void C_db0920::f_db0920(C_db0920_2* x1, unsigned p2) {
    unsigned short frc_; C_db0920_1& frc = *(C_db0920_1*)&frc_;
    frc.m0 = p2;
    if (m232 == 0 && m231 == 0 && m233 == 0 && m235 == 0 && m239 == 0 && m23c == 0 && m23f == 0 && x1->m1ba8->m0 != 0) {
        m210.sub_0d95980(&frc);
    }
}
}

namespace at_db0990 {
struct C_db0990 {
    void f_db0990(void* x1, unsigned p2);
    char _0[0x2b4];
    unsigned m2b4;
};
void C_db0990::f_db0990(void* x1, unsigned p2) {
    m2b4 = p2 & 255;
}
}

namespace at_db0a70 {
struct C_db0a70;
struct C_db0a70_2;
struct C_db0a70_1;
struct C_db0a70 {
    void f_db0a70();
    C_db0a70_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x38];
    Owner* m58;
};
struct C_db0a70_2 {
};
struct C_db0a70_1 {
    char _0[0xa8];
    C_db0a70_2 ma8;
};
extern C_db0a70_1 data_1c1b420;
extern C_db0a70_1 data_1c1c920;
void C_db0a70::f_db0a70() {
    m0 = &data_1c1c920;
    m8 = &data_1c1c920.ma8;
    Owner* x0_1 = m58;
    if (x0_1) {
        x0_1->__release_weak();
    }
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_db1760 {
struct C_db1760;
struct C_db1760_1;
struct C_db1760_2;
struct C_db1760_3;
struct C_db1760_4;
struct C_db1760 {
    void f_db1760(C_db1760_4* x1, unsigned p2) noexcept;
    char _0[0x60];
    unsigned m60;
    char _64[0xc];
    unsigned m70;
    char _74[0x1];
    unsigned char m75;
    unsigned char m76;
};
struct C_db1760_1 {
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
struct C_db1760_2 {
    void sub_0db18a0(void*) noexcept;
    char _0[0x1c0];
    unsigned m1c0;
};
struct C_db1760_3 {
    unsigned m0;
    char _4[0x4];
};
struct C_db1760_4 {
    void sub_0d38e70();
    void sub_0d42bd0() noexcept;
    char _0[0x2d8];
    C_db1760_2* m2d8;
    char _2e0[0x8];
    C_db1760_1* m2e8;
    char _2f0[0x17e4];
    unsigned m1ad4;
    char _1ad8[0x8];
    unsigned m1ae0;
    char _1ae4[0xa8];
    unsigned m1b8c;
};
void C_db1760::f_db1760(C_db1760_4* x1, unsigned p2) noexcept {
    C_db1760_1* x0_3;
    C_db1760_2* x21_1;
    unsigned x8_1;
    unsigned x8_4;
    unsigned x9_2;
    C_db1760_3 frh;
    x8_1 = m75;
    if ((p2 & 255) == 22 && x8_1 == 0) {
        goto Ldb1818;
    }
Ldb178c:;
    x21_1 = x1->m2d8;
    if (x8_1 == 0) {
        goto Ldb17f8;
    }
n3:;
    if (m76 == 0) {
        goto Ldb17a4;
    }
Ldb179c:;
    x21_1->m1c0 = m60;
Ldb17a4:;
    x9_2 = x1->m1b8c;
    x8_4 = x9_2 | 128;
    x1->m1b8c = x8_4;
    if (x9_2 >> 7 & 1) {
        goto Ldb17c0;
    }
n5:;
    x1->sub_0d42bd0();
    x8_4 = x1->m1b8c;
Ldb17c0:;
    x1->m1b8c = x8_4 | 2;
    x1->sub_0d38e70();
    x0_3 = x1->m2e8;
    if (!x0_3) {
        goto Ldb17e8;
    }
n6:;
    x0_3->v21(1);
Ldb17e8:;
    return;
Ldb17f8:;
    frh.m0 = m70;
    x21_1->sub_0db18a0(&frh);
    if (m76 != 0) {
        goto Ldb179c;
    }
    goto Ldb17a4;
Ldb1818:;
    x1->m1ae0 = 1;
    x1->m1ad4 = 1;
    goto Ldb17e8;
}
}

namespace at_db1850 {
struct C_db1850_0 {
    char _0[0x1730];
    void* m1730;
    char _1738[0x7b8];
    unsigned char m1ef0;
};
unsigned long f_db1850(void* x0, C_db1850_0* x1, unsigned p2) {
    if ((p2 & 255) == 22) {
        if (x1->m1730) {
            return 1;
        }
        return (unsigned long)(x1->m1ef0 == 4);
    }
    return 1;
}
}

namespace at_db18a0 {
struct C_db18a0_0;
struct C_db18a0_1;
struct C_db18a0_2;
struct C_db18a0_3;
struct C_db18a0_4;
struct C_db18a0_5;
struct C_db18a0_0 {
    unsigned long m0;
    void* m8;
};
struct C_db18a0_1 {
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
    virtual Pair v23();
};
struct C_db18a0_2 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_db18a0_4* v24(unsigned);
};
struct C_db18a0_3 {
    unsigned m0;
};
struct C_db18a0_4 {
    C_db18a0_5* m0;
};
struct C_db18a0_5 {
    char _0[0x18];
    C_db18a0_1* m18;
};
void f_db18a0(C_db18a0_2* x0, C_db18a0_3* x1) {
    C_db18a0_0 fr0;
    if (x0 && x0->v23((unsigned)(unsigned long)x1) != 0) {
        C_db18a0_1* x0_4 = x0->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_4->v23(); }();
        unsigned long x0_5 = pairA(pr1);
        fr0.m0 = x0_5;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_5 | x1->m0 << 5;
        x0->v19(0, &fr0);
        if ((*(unsigned (***)(void*))x0)[23]((void*)x0) >= 2) {
            unsigned x21_1 = 1;
            do {
                C_db18a0_1* x0_11 = x0->v24(x21_1)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_11->v23(); }();
                unsigned long x0_12 = pairA(pr3);
                fr0.m0 = x0_12;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_12 | x1->m0 << 5;
                x0->v19(x21_1, &fr0);
                x21_1 = x21_1 + 1;
            } while (x21_1 < (*(unsigned (***)(void*))x0)[23]((void*)x0));
        }
    }
}
}

namespace at_db1ba0 {
struct C_db1ba0_0;
struct C_db1ba0_1;
struct C_db1ba0_2;
struct C_db1ba0_3;
struct C_db1ba0_4;
struct C_db1ba0_0 {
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
    virtual unsigned long v23();
};
struct C_db1ba0_1 {
    unsigned m0;
};
struct C_db1ba0_2 {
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
    virtual C_db1ba0_3* v24(unsigned);
};
struct C_db1ba0_3 {
    C_db1ba0_4* m0;
};
struct C_db1ba0_4 {
    char _0[0x18];
    C_db1ba0_0* m18;
};
void f_db1ba0(C_db1ba0_1* __restrict x0, C_db1ba0_2* x1) {
    unsigned long x8_8;
    if (!x1 || x1->v23((unsigned)(unsigned long)x1) == 0) {
        x8_8 = 0;
    } else {
        C_db1ba0_0* x0_5 = x1->v24(0)->m0->m18;
        [&]() INLINE noexcept { x8_8 = x0_5->v23() >> 5 & 134217727; }();
    }
    x0->m0 = (unsigned)x8_8;
}
}

namespace at_db1dd0 {
struct C_db1dd0_0;
struct C_db1dd0_1;
struct C_db1dd0_2;
struct C_db1dd0_3;
struct C_db1dd0_4;
struct C_db1dd0_5;
struct C_db1dd0_0 {
    unsigned long m0;
    void* m8;
};
struct C_db1dd0_1 {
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
    virtual Pair v23();
};
struct C_db1dd0_2 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned v23(unsigned);
    virtual C_db1dd0_4* v24(unsigned);
};
struct C_db1dd0_3 {
    unsigned m0;
};
struct C_db1dd0_4 {
    C_db1dd0_5* m0;
};
struct C_db1dd0_5 {
    char _0[0x18];
    C_db1dd0_1* m18;
};
void f_db1dd0(C_db1dd0_2* x0, C_db1dd0_3* x1) {
    C_db1dd0_0 fr0;
    if (x0 && x0->v23((unsigned)(unsigned long)x1) != 0) {
        C_db1dd0_1* x0_4 = x0->v24(0)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_4->v23(); }();
        unsigned long x0_5 = pairA(pr1);
        fr0.m0 = x0_5;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_5 & ~(x1->m0 << 5);
        x0->v19(0, &fr0);
        if ((*(unsigned (***)(void*))x0)[23]((void*)x0) >= 2) {
            unsigned x21_1 = 1;
            do {
                C_db1dd0_1* x0_11 = x0->v24(x21_1)->m0->m18;
                Pair pr3;
                [&]() INLINE noexcept { pr3 = x0_11->v23(); }();
                unsigned long x0_12 = pairA(pr3);
                fr0.m0 = x0_12;
                fr0.m8 = (void*)pairB(pr3);
                *(unsigned*)&fr0 = (unsigned)x0_12 & ~(x1->m0 << 5);
                x0->v19(x21_1, &fr0);
                x21_1 = x21_1 + 1;
            } while (x21_1 < (*(unsigned (***)(void*))x0)[23]((void*)x0));
        }
    }
}
}

namespace at_db2640 {
struct C_db2640_0;
struct C_db2640_1;
struct C_db2640_2;
struct C_db2640_3;
struct C_db2640_0 {
    char _0[0x760];
    unsigned m760;
};
struct C_db2640_1 {
    char _0[0x790];
    unsigned m790;
};
struct C_db2640_2 {
    char _0[0x30];
    C_db2640_1* m30;
    Owner* m38;
    C_db2640_0* m40;
    Owner* m48;
    char _50[0x478];
    C_db2640_3* m4c8;
    char _4d0[0x8];
    unsigned short m4d8;
    char _4da[0x2];
    unsigned m4dc;
};
struct C_db2640_3 {
    char _0[0x1568];
    void* m1568;
};
void sub_0b5b390(void*);
void sub_0b77b70(void*);
void sub_0ded130(void*, unsigned, unsigned, float);
LOCAL void f_db2640(C_db2640_2* x0) {
    Owner* x20_1;
    C_db2640_0* x21_1;
    Owner* x21_2;
    C_db2640_1* x22_2;
    sub_0ded130(x0->m4c8->m1568, 284, 0, 0.06666667014360428f);
    Owner* x0_2 = x0->m48;
    if (x0_2) {
        x20_1 = x0_2->lock();
    } else {
        x20_1 = nullptr;
    }
    if (!x20_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m40;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x20_1))) {
        x21_1->m760 = 1;
    }
    Owner* x0_4 = x0->m38;
    if (!x0_4) {
        x21_2 = nullptr;
    } else {
        x21_2 = x0_4->lock();
    }
    if (!x21_2) {
        x22_2 = nullptr;
    } else {
        x22_2 = x0->m30;
    }
    if (isAlive(Copy((const void*)x22_2, (Owner*)x21_2))) {
        x22_2->m790 = 0;
    }
    x0->m4dc = 0;
    x0->m4d8 = 65535;
    sub_0b77b70(x21_2);
    sub_0b5b390(x20_1);
}
}

namespace at_db2880 {
struct C_db2880_0;
struct C_db2880_1;
struct C_db2880_2;
struct C_db2880_0 {
    char _0[0x790];
    unsigned m790;
};
struct C_db2880_1 {
    char _0[0x30];
    C_db2880_0* m30;
    Owner* m38;
    char _40[0x488];
    C_db2880_2* m4c8;
};
struct C_db2880_2 {
    char _0[0x1568];
    void* m1568;
};
void sub_0b77b70(void*);
void sub_0ded130(void*, unsigned, unsigned, float);
LOCAL void f_db2880(C_db2880_1* x0) {
    Owner* x19_1;
    C_db2880_0* x20_2;
    sub_0ded130(x0->m4c8->m1568, 304, 0, 0.06666667014360428f);
    Owner* x0_2 = x0->m38;
    if (x0_2) {
        x19_1 = x0_2->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m30;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m790 = 1;
    }
    sub_0b77b70(x19_1);
}
}

namespace at_db3c80 {
struct C_db3c80;
struct C_db3c80_1;
struct C_db3c80_2;
struct C_db3c80 {
    void f_db3c80();
    char _0[0x60];
    C_db3c80_1* m60;
    unsigned m68;
};
struct C_db3c80_1 {
    char _0[0x8];
    C_db3c80_2* m8;
    char _10[0x48];
    unsigned m58;
    char _5c[0xd4];
    unsigned m130;
};
struct C_db3c80_2 {
    void sub_10e98c0(unsigned);
};
void C_db3c80::f_db3c80() {
    C_db3c80_1* x8_1 = m60;
    if (!x8_1 || m68 != x8_1->m130) {
        return;
    }
    C_db3c80_2* x0_1 = x8_1->m8;
    if (x0_1) {
        x0_1->sub_10e98c0(x8_1->m58);
        return;
    }
}
}

namespace at_db3f20 {
struct C_db3f20;
struct C_db3f20_1;
struct C_db3f20 {
    unsigned sub_0db5a00();
    unsigned sub_0db5c60();
    void sub_0db5d30();
    void f_db3f20();
    char _0[0x78];
    unsigned m78;
    char _7c[0x444];
    unsigned m4c0;
    char _4c4[0x4];
    C_db3f20_1* m4c8;
};
struct C_db3f20_1 {
    char _0[0x15f4];
    unsigned char m15f4;
    unsigned char m15f5;
    unsigned char m15f6;
    unsigned char m15f7;
};
void C_db3f20::f_db3f20() {
    unsigned x8_1;
    C_db3f20_1* x8_2;
    if (!(sub_0db5c60() >> 0 & 1)) {
        goto Ldb3f48;
    }
n1:;
    sub_0db5d30();
    return;
Ldb3f48:;
    if (!(sub_0db5a00() >> 0 & 1)) {
        goto Ldb3f68;
    }
n2:;
    x8_1 = 16;
Ldb3f58:;
    m4c0 = x8_1;
Ldb3f5c:;
    return;
Ldb3f68:;
    x8_2 = m4c8;
    if (x8_2->m15f6 == 0) {
        goto Ldb3f80;
    }
n3:;
    x8_1 = 4;
    goto Ldb3f58;
Ldb3f80:;
    if (x8_2->m15f7 == 0) {
        goto Ldb3f94;
    }
n4:;
    x8_1 = 5;
    goto Ldb3f58;
Ldb3f94:;
    if (m78 > 14) {
        goto Ldb3fb4;
    }
n5:;
    if (x8_2->m15f4 == 0) {
        goto Ldb3f5c;
    }
n6:;
    x8_1 = 6;
    goto Ldb3f58;
Ldb3fb4:;
    if (x8_2->m15f5 != 0) {
        goto Ldb3f5c;
    }
n7:;
    x8_1 = 3;
    goto Ldb3f58;
}
}

namespace at_db4330 {
struct C_db4330_0;
struct C_db4330_5;
struct C_db4330_1;
struct C_db4330_2;
struct C_db4330_6;
struct C_db4330_3;
struct C_db4330_4;
struct C_db4330_7;
struct C_db4330_0 {
    char _0[0x790];
    unsigned m790;
};
struct C_db4330_5 {
};
struct C_db4330_1 {
    char _0[0xb0];
    C_db4330_5 mb0;
    char _b1[0x2f];
    unsigned char me0;
};
struct C_db4330_2 {
    void* m0;
    unsigned long m8;
};
struct C_db4330_6 {
};
struct C_db4330_3 {
    char _0[0x30];
    C_db4330_0* m30;
    Owner* m38;
    char _40[0x20];
    C_db4330_6 m60;
    char _61[0x467];
    C_db4330_7* m4c8;
};
struct C_db4330_4 {
    unsigned char m0;
};
struct C_db4330_7 {
    char _0[0x80];
    C_db4330_1* m80;
    char _88[0x14e0];
    void* m1568;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_009d3b0(void*);
void sub_00a5c70(void*, void*, void*, float, float);
void sub_0b77b70(void*) noexcept;
void sub_0ded130(void*, unsigned, unsigned, float);
float sub_0fb63e0(void*);
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
float lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_16ca02b;
extern char data_1b50000;
extern char data_1ca1d70;
extern C_db4330_4 data_1cab240;
extern char data_1cc6e10;
void f_db4330(C_db4330_3* x0) {
    Owner* x0_2;
    Owner* x19_1;
    void* x1_2;
    C_db4330_0* x21_1;
    C_db4330_1* x21_2;
    C_db4330_2 fr0;
    sub_0ded130(x0->m4c8->m1568, 293, 0, 0.06666667014360428f);
    x0_2 = x0->m38;
    if (x0_2) {
        x19_1 = x0_2->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x21_1 = nullptr;
    } else {
        x21_1 = x0->m30;
    }
    if (isAlive(Copy((const void*)x21_1, (Owner*)x19_1))) {
        x21_1->m790 = 8;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c11_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
            sub_0b77b70(x19_1);
        };
        Guard<decltype(c11_)> c11{c11_, true};
        sub_009d3b0(&data_1ca1d70);
        c11.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr0.m0 = &data_16ca02b;
    fr0.m8 = 25;
    x21_2 = x0->m4c8->m80;
    if (x21_2) {
        if (x21_2->me0 != 0) {
            [&]() INLINE noexcept { sub_0fb63e0(x21_2); }();
        }
        x1_2 = &x21_2->mb0;
    } else {
        x1_2 = &data_1cc6e10;
    }
    {
    auto c10_ = [&]() INLINE {
        sub_0b77b70(x19_1);
    };
    Guard<decltype(c10_)> c10{c10_, true};
    sub_00a5c70(&fr0, x1_2, &x0->m60, 1.0f, 1.0f);
    c10.on = false;
    }
    sub_0b77b70(x19_1);
}
}

namespace at_db4600 {
struct C_db4600_0;
struct C_db4600_1;
struct C_db4600_2;
struct C_db4600_0 {
    char _0[0x790];
    unsigned m790;
};
struct C_db4600_1 {
    char _0[0x30];
    C_db4600_0* m30;
    Owner* m38;
    char _40[0x488];
    C_db4600_2* m4c8;
};
struct C_db4600_2 {
    char _0[0x1568];
    void* m1568;
};
void sub_0b77b70(void*);
void sub_0ded130(void*, unsigned, unsigned, float);
LOCAL void f_db4600(C_db4600_1* x0) {
    Owner* x19_1;
    C_db4600_0* x20_2;
    sub_0ded130(x0->m4c8->m1568, 294, 0, 0.06666667014360428f);
    Owner* x0_2 = x0->m38;
    if (x0_2) {
        x19_1 = x0_2->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m30;
    }
    if (isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_2->m790 = 9;
    }
    sub_0b77b70(x19_1);
}
}

namespace at_db46e0 {
struct C_db46e0;
struct C_db46e0_1;
struct C_db46e0_2;
struct C_db46e0_3;
struct C_db46e0_4;
struct C_db46e0_5;
struct C_db46e0_6;
struct C_db46e0_7;
struct C_db46e0 {
    unsigned sub_0db5a00() noexcept;
    unsigned sub_0db5c60() noexcept;
    void f_db46e0() noexcept;
    char _0[0x4c0];
    unsigned m4c0;
    char _4c4[0x4];
    C_db46e0_5* m4c8;
};
struct C_db46e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned v8(unsigned);
};
struct C_db46e0_2 {
    char _0[0x8];
    C_db46e0_3* m8;
    char _10[0x68];
    C_db46e0_6* m78;
};
struct C_db46e0_3 {
    char _0[0x1c8];
    unsigned m1c8;
    char _1cc[0x4];
    C_db46e0_7* m1d0;
};
struct C_db46e0_4 {
    char _0[0x20];
    unsigned m20;
};
struct C_db46e0_5 {
    char _0[0x1568];
    C_db46e0_2* m1568;
    char _1570[0x85];
    unsigned char m15f5;
};
struct C_db46e0_6 {
    char _0[0x10];
    C_db46e0_4* m10;
};
struct C_db46e0_7 {
    C_db46e0_1* m0;
};
void C_db46e0::f_db46e0() noexcept {
    C_db46e0_1* x0_4;
    C_db46e0_1* x0_6;
    C_db46e0_2* x20_1;
    unsigned x8_1;
    C_db46e0_3* x8_10;
    C_db46e0_3* x8_3;
    C_db46e0_4* x8_8;
    if (!(sub_0db5a00() >> 0 & 1)) {
        goto Ldb470c;
    }
n1:;
    x8_1 = 14;
Ldb46fc:;
    m4c0 = x8_1;
Ldb4700:;
    return;
Ldb470c:;
    if (!(sub_0db5c60() >> 0 & 1)) {
        goto Ldb47ac;
    }
n2:;
    x20_1 = m4c8->m1568;
    x8_3 = x20_1->m8;
    if ((int)x8_3->m1c8 < 1) {
        goto Ldb474c;
    }
n3:;
    x0_4 = x8_3->m1d0->m0;
    if (x0_4 && x0_4->v5() >> 0 & 1) {
        goto Ldb4700;
    }
Ldb474c:;
    x8_8 = x20_1->m78->m10;
    if (x8_8 && x8_8->m20 != 0xffffffff) {
        goto Ldb4700;
    }
Ldb4764:;
    x8_10 = x20_1->m8;
    if ((int)x8_10->m1c8 < 1) {
        goto Ldb4700;
    }
n8:;
    x0_6 = x8_10->m1d0->m0;
    if (!x0_6 || !(x0_6->v8(1) >> 0 & 1)) {
        goto Ldb4700;
    }
n10:;
    if (m4c8->m15f5 == 0) {
        goto Ldb47b4;
    }
n11:;
    x8_1 = 13;
    goto Ldb46fc;
Ldb47ac:;
    x8_1 = 15;
    goto Ldb46fc;
Ldb47b4:;
    x8_1 = 11;
    goto Ldb46fc;
}
}

namespace at_db4950 {
struct C_db4950;
struct C_db4950_1;
struct C_db4950 {
    unsigned sub_0db5a00();
    unsigned sub_0db5c60();
    void f_db4950();
    char _0[0x4c0];
    unsigned m4c0;
    char _4c4[0x4];
    C_db4950_1* m4c8;
};
struct C_db4950_1 {
    char _0[0x15f5];
    unsigned char m15f5;
};
void C_db4950::f_db4950() {
    unsigned x8_1;
    if (!(sub_0db5a00() >> 0 & 1)) {
        goto Ldb497c;
    }
n1:;
    x8_1 = 14;
Ldb496c:;
    m4c0 = x8_1;
Ldb4970:;
    return;
Ldb497c:;
    if (!(sub_0db5c60() >> 0 & 1)) {
        goto Ldb49a0;
    }
n2:;
    if (m4c8->m15f5 == 0) {
        goto Ldb4970;
    }
n3:;
    x8_1 = 13;
    goto Ldb496c;
Ldb49a0:;
    x8_1 = 15;
    goto Ldb496c;
}
}

namespace at_db4c20 {
struct C_db4c20;
struct C_db4c20_1;
struct C_db4c20 {
    unsigned sub_0db5a00();
    unsigned sub_0db5c60();
    void f_db4c20();
    char _0[0x78];
    unsigned m78;
    char _7c[0x444];
    unsigned m4c0;
    char _4c4[0x4];
    C_db4c20_1* m4c8;
};
struct C_db4c20_1 {
    char _0[0x15f4];
    unsigned char m15f4;
    unsigned char m15f5;
};
void C_db4c20::f_db4c20() {
    C_db4c20_1* x20_1;
    unsigned x8_3;
    x20_1 = m4c8;
    if (x20_1->m15f4 != 0) {
        m78 = 0;
    }
    if (sub_0db5a00() >> 0 & 1) {
        x8_3 = 14;
Ldb4c54:;
        m4c0 = x8_3;
    } else {
        if (sub_0db5c60() >> 0 & 1) {
            if (m78 >= 15) {
                if (x20_1->m15f5 != 0) {
                    x8_3 = 13;
                } else {
                    x8_3 = 11;
                }
                goto Ldb4c54;
            }
        } else {
            x8_3 = 15;
            goto Ldb4c54;
        }
    }
}
}

namespace at_db4f40 {
struct C_db4f40;
struct C_db4f40_1;
struct C_db4f40 {
    unsigned sub_0db5a00();
    unsigned sub_0db5c60();
    void f_db4f40();
    char _0[0x78];
    unsigned m78;
    char _7c[0x444];
    unsigned m4c0;
    char _4c4[0x4];
    C_db4f40_1* m4c8;
};
struct C_db4f40_1 {
    char _0[0x15f4];
    unsigned char m15f4;
    unsigned char m15f5;
};
void C_db4f40::f_db4f40() {
    unsigned x8_1;
    C_db4f40_1* x8_2;
    if (!(sub_0db5a00() >> 0 & 1)) {
        goto Ldb4f6c;
    }
n1:;
    x8_1 = 14;
Ldb4f5c:;
    m4c0 = x8_1;
Ldb4f60:;
    return;
Ldb4f6c:;
    if (!(sub_0db5c60() >> 0 & 1)) {
        goto Ldb4f9c;
    }
n2:;
    x8_2 = m4c8;
    if (m78 > 14) {
        goto Ldb4fa4;
    }
n3:;
    if (x8_2->m15f4 == 0) {
        goto Ldb4f60;
    }
n4:;
    x8_1 = 12;
    goto Ldb4f5c;
Ldb4f9c:;
    x8_1 = 15;
    goto Ldb4f5c;
Ldb4fa4:;
    if (x8_2->m15f5 != 0) {
        goto Ldb4f60;
    }
n5:;
    x8_1 = 11;
    goto Ldb4f5c;
}
}

namespace at_db5c60 {
struct C_db5c60_0 {
    char _0[0x40];
    void* m40;
    Owner* m48;
};
void sub_0b5b390(void*);
bool sub_0b78040(void*);
bool f_db5c60(C_db5c60_0* x0) {
    Owner* x19_1;
    void* x20_2;
    bool x20_3;
    Owner* x0_1 = x0->m48;
    if (x0_1) {
        x19_1 = x0_1->lock();
    } else {
        x19_1 = nullptr;
    }
    if (!x19_1) {
        x20_2 = nullptr;
    } else {
        x20_2 = x0->m40;
    }
    if (!isAlive(Copy((const void*)x20_2, (Owner*)x19_1))) {
        x20_3 = 0;
    } else {
        x20_3 = sub_0b78040(x20_2);
    }
    sub_0b5b390(x19_1);
    return x20_3;
}
}

namespace at_db5fb0 {
struct C_db5fb0_2;
struct C_db5fb0;
struct C_db5fb0_1;
struct C_db5fb0_2 {
};
struct C_db5fb0 {
    void f_db5fb0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x18];
    Owner* m38;
    char _40[0x8];
    Owner* m48;
    char _50[0x8];
    Owner* m58;
    char _60[0x10];
    void* m70;
    char _78[0x8];
    C_db5fb0_2 m80;
    char _81[0x1f];
    C_db5fb0_1* ma0;
};
struct C_db5fb0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b420;
extern char data_1c1c9e0;
void C_db5fb0::f_db5fb0() {
    m0 = &data_1c1c9e0;
    m8 = ((char*)&data_1c1c9e0 + 168);
    m70 = &data_1b52ef0;
    void* x8_5 = &m80;
    C_db5fb0_1* x0_1p = ma0;
    if ((void*)x8_5 != (void*)x0_1p) {
        if (x0_1p) {
            x0_1p->v5();
        }
    } else {
        x0_1p->v4();
    }
    Owner* x0_2 = m58;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m48;
    if (x0_3) {
        x0_3->__release_weak();
    }
    Owner* x0_4 = m38;
    if (x0_4) {
        x0_4->__release_weak();
    }
    void* x0_5 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_5) {
        m18 = x0_5;
        ::operator delete(x0_5);
        return;
    }
}
}

namespace at_db60a0 {
struct C_db60a0_2;
struct C_db60a0;
struct C_db60a0_1;
struct C_db60a0_2 {
    void sub_0db6680(unsigned);
    void sub_0db6d30();
};
struct C_db60a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*);
    void f_db60a0(C_db60a0_1* x1);
    char _8[0x68];
    C_db60a0_2 m70;
    char _71[0xc];
    unsigned char m7d;
    char _7e[0x442];
    unsigned m4c0;
};
struct C_db60a0_1 {
    void sub_0d343e0();
    char _0[0x1600];
    void* m1600;
    void* m1608;
    char _1610[0x8];
    void* m1618;
    void* m1620;
};
void C_db60a0::f_db60a0(C_db60a0_1* x1) {
    auto v_1_ = x1->m1608;
    auto v_2_ = x1->m1600;
    auto v_3_ = x1->m1618;
    auto v_4_ = x1->m1620;
    if (v_1_ != v_2_ || (unsigned long)v_4_ != (unsigned long)v_3_) {
        v7(&x1->m1600, &x1->m1618);
        x1->sub_0d343e0();
    }
    unsigned x1_2 = m4c0;
    if ((int)x1_2 <= 17) {
        if (m7d != (unsigned char)x1_2) {
            m70.sub_0db6680(x1_2);
        }
        m4c0 = 18;
    }
    m70.sub_0db6d30();
}
}

namespace at_db65c0 {
struct C_db65c0;
struct C_db65c0_1;
struct C_db65c0_2;
struct C_db65c0 {
    void f_db65c0(C_db65c0_1* x1, unsigned char p2) noexcept;
    char _0[0x30];
    void* m30;
    Owner* m38;
    void* m40;
    Owner* m48;
    void* m50;
    Owner* m58;
    char _60[0x468];
    C_db65c0_2* m4c8;
};
struct C_db65c0_1 {
    void sub_0d38e70();
    char _0[0x1b8c];
    unsigned m1b8c;
};
struct C_db65c0_2 {
    char _0[0x1ad4];
    unsigned m1ad4;
    char _1ad8[0xbc];
    unsigned char m1b94;
};
void C_db65c0::f_db65c0(C_db65c0_1* x1, unsigned char p2) noexcept {
    m40 = nullptr;
    Owner* x0_1 = m48;
    m48 = nullptr;
    if (x0_1) {
        x0_1->__release_weak();
    }
    Owner* x0_2 = m38;
    m30 = nullptr;
    m38 = nullptr;
    if (x0_2) {
        x0_2->__release_weak();
    }
    Owner* x0_3 = m58;
    m50 = nullptr;
    m58 = nullptr;
    if (x0_3) {
        x0_3->__release_weak();
    }
    if (p2 == 22) {
        m4c8->m1b94 = 34;
        m4c8->m1ad4 = 1;
    } else {
        x1->m1b8c = x1->m1b8c | 2;
        x1->sub_0d38e70();
    }
}
}

namespace at_db7390 {
struct C_db7390_2;
struct C_db7390;
struct C_db7390_3;
struct C_db7390_1;
struct C_db7390_2 {
    void sub_0d285d0();
};
struct C_db7390 {
    void f_db7390();
    C_db7390_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    C_db7390_2 m30;
};
struct C_db7390_3 {
};
struct C_db7390_1 {
    char _0[0xa8];
    C_db7390_3 ma8;
};
extern C_db7390_1 data_1c1b420;
extern C_db7390_1 data_1c1cb18;
void C_db7390::f_db7390() {
    m0 = &data_1c1cb18;
    m8 = &data_1c1cb18.ma8;
    m30.sub_0d285d0();
    void* x0_2 = m10;
    m0 = &data_1c1b420;
    m8 = &data_1c1b420.ma8;
    if (x0_2) {
        m18 = x0_2;
        ::operator delete(x0_2);
        return;
    }
}
}

namespace at_db9520 {
struct C_db9520;
struct C_db9520_1;
struct C_db9520_2;
struct C_db9520_3;
struct C_db9520_4;
struct C_db9520_5;
struct C_db9520_6;
struct C_db9520_7;
struct C_db9520_8;
struct C_db9520_9;
struct C_db9520 {
    void f_db9520();
    char _0[0x130];
    C_db9520_2* m130;
    char _138[0x138];
    C_db9520_3* m270;
};
struct C_db9520_1 {
    unsigned long m0;
    void* m8;
};
struct C_db9520_2 {
    char _0[0xa8];
    unsigned ma8;
    char _ac[0x22c];
    C_db9520_5* m2d8;
    char _2e0[0x1288];
    C_db9520_6* m1568;
    char _1570[0x61c];
    unsigned m1b8c;
    char _1b90[0x18];
    C_db9520_7* m1ba8;
};
struct C_db9520_3 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual C_db9520_8* v24(unsigned);
};
struct C_db9520_4 {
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
    virtual Pair v23();
};
struct C_db9520_5 {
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
    virtual void v19();
    virtual unsigned v20(unsigned);
};
struct C_db9520_6 {
    void sub_0deca80(unsigned, unsigned, float);
};
struct C_db9520_7 {
    unsigned char m0;
};
struct C_db9520_8 {
    C_db9520_9* m0;
};
struct C_db9520_9 {
    char _0[0x18];
    C_db9520_4* m18;
};
void C_db9520::f_db9520() {
    C_db9520_1 fr0;
    C_db9520_2* x8_1 = m130;
    if (x8_1->m1ba8->m0 == 0) {
        x8_1->m1568->sub_0deca80(69, 0, 0.03333333507180214f);
    }
    C_db9520_3* x20_1 = m270;
    if (x20_1) {
        C_db9520_4* x0_4 = x20_1->v24(2)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_4->v23(); }();
        unsigned long x0_5 = pairA(pr1);
        fr0.m0 = x0_5;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_5 & 685244447;
        x20_1->v19(2, &fr0);
    }
    C_db9520_2* x19_2 = m130;
    C_db9520_5* x0_7 = x19_2->m2d8;
    unsigned x0_8 = x0_7->v20(0);
    unsigned x8_15 = x0_8 | 8388608;
    if (x8_15 != x0_8) {
        C_db9520_5* x0_9 = x19_2->m2d8;
        if (x0_9) {
            unsigned x9_3 = x19_2->ma8;
            *(unsigned*)&fr0 = x8_15;
            *(unsigned*)((char*)&fr0 + 4) = x9_3;
            fr0.m8 = nullptr;
            x0_9->v18(&fr0);
        }
    }
    x19_2->m1b8c = x19_2->m1b8c & 0xfffbffff;
}
}

namespace at_db9970 {
struct C_db9970_0;
struct C_db9970_2;
struct C_db9970_1;
struct C_db9970_3;
struct C_db9970_0 {
    unsigned sub_01274b0(V4);
    char _0[0x5a];
    unsigned short m5a;
};
struct C_db9970_2 {
    char _0[0x10];
    V4 m10;
};
struct C_db9970_1 {
    void sub_0fb63e0();
    char _0[0xb0];
    C_db9970_2 mb0;
    char _d0[0x10];
    unsigned char me0;
};
struct C_db9970_3 {
    char _0[0x80];
    C_db9970_1* m80;
    char _88[0x310];
    C_db9970_0* m398;
    Owner* m3a0;
    char _3a8[0x1791];
    unsigned char m1b39;
};
extern C_db9970_2 data_1cc6e10;
unsigned f_db9970(unsigned p0, C_db9970_3* x1) {
    Owner* x19_1;
    C_db9970_0* x20_1;
    unsigned x20_2;
    C_db9970_1* x21_1;
    C_db9970_2* x8_7;
    x20_1 = x1->m398;
    x19_1 = x1->m3a0;
    if (!x19_1) {
        goto Ldb99a0;
    }
n1:;
    x19_1->__add_shared();
Ldb99a0:;
    if (x20_1->m5a != 0 && x1->m1b39 == 0) {
        goto n5;
    }
Ldb99a8:;
    x20_2 = 0;
    if (!x19_1) {
        goto Ldb99c8;
    }
Ldb99b0:;
    x19_1->__release_shared();
Ldb99c8:;
    return x20_2;
n5:;
    x21_1 = x1->m80;
    if (!x21_1) {
        goto Ldb9a4c;
    }
n6:;
    if (x21_1->me0 != 0) {
        goto Ldb9a40;
    }
Ldb99f8:;
    x8_7 = &x21_1->mb0;
Ldb99fc:;
    if (!(x20_1->sub_01274b0(x8_7->m10) >> 0 & 1) || x20_1->m5a == 3) {
        goto Ldb99a8;
    }
n9:;
    x20_2 = 1;
    if (x19_1) {
        goto Ldb99b0;
    }
    goto Ldb99c8;
Ldb9a40:;
    [&]() INLINE noexcept { x21_1->sub_0fb63e0(); }();
    goto Ldb99f8;
Ldb9a4c:;
    x8_7 = &data_1cc6e10;
    goto Ldb99fc;
}
}

namespace at_db9d00 {
struct C_db9d00;
struct C_db9d00_1;
struct C_db9d00 {
    unsigned long f_db9d00();
    char _0[0x8];
    C_db9d00_1* m8;
};
struct C_db9d00_1 {
    char _0[0x3d];
    unsigned char m3d;
};
unsigned long C_db9d00::f_db9d00() {
    return (unsigned long)(m8->m3d != 1);
}
}

namespace at_db9db0 {
struct C_db9db0;
struct C_db9db0_1;
struct C_db9db0_2;
struct C_db9db0 {
    unsigned f_db9db0(C_db9db0_2* x1);
    char _0[0x8];
    C_db9db0_1* m8;
};
struct C_db9db0_1 {
    char _0[0x28c];
    unsigned m28c;
    unsigned char m290;
};
struct C_db9db0_2 {
    char _0[0x1948];
    void* m1948;
    char _1950[0x184];
    unsigned m1ad4;
    char _1ad8[0xb4];
    unsigned char m1b8c;
};
unsigned C_db9db0::f_db9db0(C_db9db0_2* x1) {
    C_db9db0_1* x8_1 = m8;
    if (x8_1->m290 == 0) {
        return 0;
    }
    if (!((unsigned long)x1->m1b8c >> 2 & 1)) {
        if (x1->m1948) {
            return 0;
        }
        x1->m1ad4 = x8_1->m28c;
        return 1;
    }
    return 0;
}
}

namespace at_db9fa0 {
struct C_db9fa0;
struct C_db9fa0_1;
struct C_db9fa0_2;
struct C_db9fa0 {
    unsigned f_db9fa0(C_db9fa0_2* x1);
    char _0[0x8];
    C_db9fa0_1* m8;
};
struct C_db9fa0_1 {
    char _0[0x3d];
    unsigned char m3d;
};
struct C_db9fa0_2 {
    char _0[0x15b4];
    unsigned char m15b4;
    char _15b5[0x51f];
    unsigned m1ad4;
};
unsigned C_db9fa0::f_db9fa0(C_db9fa0_2* x1) {
    C_db9fa0_1* x8_1 = m8;
    if (x8_1->m3d != 1) {
        if (x1->m15b4 == 0) {
            return 0;
        }
        x1->m1ad4 = 0;
        x1->m1ad4 = x8_1->m3d == 0;
        return 1;
    }
    return 0;
}
}

namespace at_dba830 {
struct C_dba830_10;
struct C_dba830_9;
struct C_dba830_8;
struct C_dba830_7;
struct C_dba830_6;
struct C_dba830_5;
struct C_dba830_4;
struct C_dba830_3;
struct C_dba830;
struct C_dba830_1;
struct C_dba830_2;
struct C_dba830_10 {
};
struct C_dba830_9 {
    void sub_0d28640();
};
struct C_dba830_8 {
    void sub_0d28640();
};
struct C_dba830_7 {
    void sub_0d28640();
};
struct C_dba830_6 {
    void sub_0d28640();
};
struct C_dba830_5 {
    void sub_0d28640();
};
struct C_dba830_4 {
    void sub_0d28640();
};
struct C_dba830_3 {
};
struct C_dba830 {
    void f_dba830();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dba830_3 m40;
    char _41[0x1f];
    C_dba830_2* m60;
    char _68[0xd0];
    void* m138;
    char _140[0x8];
    C_dba830_4 m148;
    char _149[0x17];
    void* m160;
    char _168[0x8];
    C_dba830_5 m170;
    char _171[0x17];
    void* m188;
    char _190[0x8];
    C_dba830_6 m198;
    char _199[0x17];
    void* m1b0;
    char _1b8[0x8];
    C_dba830_7 m1c0;
    char _1c1[0x17];
    void* m1d8;
    char _1e0[0x8];
    C_dba830_8 m1e8;
    char _1e9[0x17];
    void* m200;
    char _208[0x8];
    C_dba830_9 m210;
    char _211[0x1f];
    C_dba830_10 m230;
    char _231[0x1f];
    C_dba830_1* m250;
};
struct C_dba830_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_dba830_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1b52ef0;
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1cc68;
void C_dba830::f_dba830() {
    m0 = &data_1c1cc68;
    m8 = ((char*)&data_1c1cc68 + 168);
    void* x8_3 = &m230;
    C_dba830_1* x0_1p = m250;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    m200 = &data_1c1b3d0;
    m210.sub_0d28640();
    m1d8 = &data_1c1b3d0;
    m1e8.sub_0d28640();
    m1b0 = &data_1c1b3d0;
    m1c0.sub_0d28640();
    m188 = &data_1c1b3d0;
    m198.sub_0d28640();
    m160 = &data_1c1b3d0;
    m170.sub_0d28640();
    m138 = &data_1c1b3d0;
    m148.sub_0d28640();
    C_dba830_2* x0_8p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_8p) {
        if (x0_8p) {
            x0_8p->v5();
        }
    } else {
        x0_8p->v4();
    }
    void* x0_9 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_9) {
        m18 = x0_9;
        ::operator delete(x0_9);
        return;
    }
}
}

namespace at_dbae30 {
struct C_dbae30;
struct C_dbae30_1;
struct C_dbae30_2;
struct C_dbae30_3;
struct C_dbae30_4;
struct C_dbae30_5;
struct C_dbae30_6;
struct C_dbae30_7;
struct C_dbae30_8;
struct C_dbae30_9;
struct C_dbae30_10;
struct C_dbae30_11;
struct C_dbae30_12;
struct C_dbae30_13;
struct C_dbae30_14;
struct C_dbae30_15;
struct C_dbae30_16;
struct C_dbae30_17;
struct C_dbae30 {
    void f_dbae30(C_dbae30_11* x1);
    char _0[0x270];
    C_dbae30_8* m270;
};
struct C_dbae30_1 {
    void sub_0da8be0(void*);
    unsigned long m0;
    void* m8;
    char _10[0x10];
    C_dbae30_10* m20;
    char _28[0x8];
};
struct C_dbae30_2 {
    char _0[0x30];
    C_dbae30_3* m30;
    char _38[0x8];
    C_dbae30_4* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_dbae30_3 {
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
struct C_dbae30_4 {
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
struct C_dbae30_5 {
    char _0[0x30];
    C_dbae30_6* m30;
    char _38[0x8];
    C_dbae30_7* m40;
    void* m48;
    char _50[0x41];
    unsigned char m91;
};
struct C_dbae30_6 {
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
struct C_dbae30_7 {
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
struct C_dbae30_8 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual C_dbae30_13* v24(unsigned);
};
struct C_dbae30_9 {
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
    virtual Pair v23();
};
struct C_dbae30_10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_dbae30_11 {
    void sub_0d38e70();
    unsigned sub_0d3e1d0();
    char _0[0x2c8];
    C_dbae30_14* m2c8;
    char _2d0[0xd8];
    C_dbae30_15* m3a8;
    char _3b0[0x11d0];
    void* m1580;
    char _1588[0x604];
    unsigned m1b8c;
};
struct C_dbae30_12 {
    C_dbae30_16* m0;
};
struct C_dbae30_13 {
    C_dbae30_17* m0;
};
struct C_dbae30_14 {
    void sub_0d591b0();
};
struct C_dbae30_15 {
    char _0[0x1d8];
    C_dbae30_5* m1d8;
    char _1e0[0x18];
    C_dbae30_2* m1f8;
};
struct C_dbae30_16 {
    char _0[0x9c];
    unsigned char m9c;
};
struct C_dbae30_17 {
    char _0[0x18];
    C_dbae30_9* m18;
};
extern __attribute__((aligned(8))) C_dbae30_12 data_1cc1368;
void C_dbae30::f_dbae30(C_dbae30_11* x1) {
    C_dbae30_1 fr0;
    if ((x1->sub_0d3e1d0() & 255) == 2 || (x1->sub_0d3e1d0() & 255) == 4) {
        x1->m1b8c = x1->m1b8c | 2;
        [&]() INLINE noexcept { x1->sub_0d38e70(); }();
    }
    C_dbae30_2* x22_1 = x1->m3a8->m1f8;
    if (x22_1->m91 != 0) {
        C_dbae30_3* x0_14 = x22_1->m30;
        x22_1->m91 = 0;
        x0_14->v21(0);
        C_dbae30_4* x8_26 = x22_1->m40;
        void* x21_1 = x22_1->m48;
        if (isAlive(Copy((const void*)x8_26, (Owner*)x21_1))) {
            C_dbae30_4* x0_15 = x22_1->m40;
            x0_15->v21(0);
        }
    }
    C_dbae30_5* x22_2 = x1->m3a8->m1d8;
    if (x22_2->m91 != 0) {
        C_dbae30_6* x0_16 = x22_2->m30;
        x22_2->m91 = 0;
        x0_16->v21(0);
        C_dbae30_7* x8_33 = x22_2->m40;
        void* x21_2 = x22_2->m48;
        if (isAlive(Copy((const void*)x8_33, (Owner*)x21_2))) {
            C_dbae30_7* x0_17 = x22_2->m40;
            x0_17->v21(0);
        }
    }
    C_dbae30_8* x20_2 = m270;
    if (x20_2) {
        C_dbae30_9* x0_8 = x20_2->v24(2)->m0->m18;
        Pair pr3;
        [&]() INLINE noexcept { pr3 = x0_8->v23(); }();
        unsigned long x0_9 = pairA(pr3);
        fr0.m0 = x0_9;
        fr0.m8 = (void*)pairB(pr3);
        *(unsigned*)&fr0 = (unsigned)x0_9 & 685244447;
        x20_2->v19(2, &fr0);
    }
    void* x1_4 = x1->m1580;
    fr0.m20 = nullptr;
    fr0.sub_0da8be0(x1_4);
    C_dbae30_10* x0_12p = fr0.m20;
    if ((void*)&fr0 == (void*)x0_12p) {
        x0_12p->v4();
    } else {
        if (x0_12p) {
            x0_12p->v5();
        }
    }
    if ((unsigned long)data_1cc1368.m0->m9c >> 1 & 1) {
        x1->m2c8->sub_0d591b0();
    }
}
}

namespace at_dbb0e0 {
struct C_dbb0e0;
struct C_dbb0e0_1;
struct C_dbb0e0_2;
struct C_dbb0e0 {
    void f_dbb0e0(void* x1, C_dbb0e0_1* x2) noexcept;
    char _0[0x130];
    C_dbb0e0_2* m130;
    char _138[0x152];
    unsigned char m28a;
};
struct C_dbb0e0_1 {
    void* m0;
    void* m8;
};
struct C_dbb0e0_2 {
    unsigned sub_0d90ca0(void*, void*);
};
void C_dbb0e0::f_dbb0e0(void* x1, C_dbb0e0_1* x2) noexcept {
    m28a = m130->sub_0d90ca0(x2->m0, x2->m8) & 1;
}
}

namespace at_dbb130 {
struct C_dbb130;
struct C_dbb130_1;
struct C_dbb130_2;
struct C_dbb130 {
    void f_dbb130(C_dbb130_1* x1, unsigned p2);
    char _0[0x28c];
    unsigned m28c;
    unsigned char m290;
};
struct C_dbb130_1 {
    char _0[0x1ba8];
    C_dbb130_2* m1ba8;
};
struct C_dbb130_2 {
    unsigned char m0;
};
void C_dbb130::f_dbb130(C_dbb130_1* x1, unsigned p2) {
    if (x1->m1ba8->m0 != 0) {
        m290 = 1;
        m28c = (p2 & 255) == 0;
    }
}
}

namespace at_dbb160 {
struct C_dbb160;
struct C_dbb160_1;
struct C_dbb160 {
    unsigned long f_dbb160();
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0xf2];
    C_dbb160_1* m130;
};
struct C_dbb160_1 {
    char _0[0x15b5];
    unsigned char m15b5;
};
unsigned long C_dbb160::f_dbb160() {
    return (unsigned long)(m130->m15b5 != 0 & m3d != 2);
}
}

namespace at_dbb190 {
struct C_dbb190;
struct C_dbb190_1;
struct C_dbb190_2;
struct C_dbb190 {
    void f_dbb190(void* x1, C_dbb190_1* x2) noexcept;
    char _0[0x128];
    C_dbb190_2* m128;
    char _130[0x152];
    unsigned char m282;
};
struct C_dbb190_1 {
    void* m0;
    void* m8;
};
struct C_dbb190_2 {
    unsigned sub_0d90ca0(void*, void*);
};
void C_dbb190::f_dbb190(void* x1, C_dbb190_1* x2) noexcept {
    m282 = m128->sub_0d90ca0(x2->m0, x2->m8) & 1;
}
}

namespace at_dbb1d0 {
struct C_dbb1d0_0;
struct C_dbb1d0_1;
struct C_dbb1d0_2;
struct C_dbb1d0_3;
struct C_dbb1d0_4;
struct C_dbb1d0_5;
struct C_dbb1d0_0 {
    unsigned long m0;
    void* m8;
};
struct C_dbb1d0_1 {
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
    virtual Pair v23();
};
struct C_dbb1d0_2 {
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
    virtual void v19(unsigned, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual C_dbb1d0_4* v24(unsigned);
};
struct C_dbb1d0_3 {
    unsigned m0;
};
struct C_dbb1d0_4 {
    C_dbb1d0_5* m0;
};
struct C_dbb1d0_5 {
    char _0[0x18];
    C_dbb1d0_1* m18;
};
void f_dbb1d0(C_dbb1d0_2* x0, C_dbb1d0_3* x1) {
    C_dbb1d0_0 fr0;
    if (x0) {
        C_dbb1d0_1* x0_2 = x0->v24(2)->m0->m18;
        Pair pr1;
        [&]() INLINE noexcept { pr1 = x0_2->v23(); }();
        unsigned long x0_3 = pairA(pr1);
        fr0.m0 = x0_3;
        fr0.m8 = (void*)pairB(pr1);
        *(unsigned*)&fr0 = (unsigned)x0_3 | x1->m0 << 5;
        x0->v19(2, &fr0);
    }
}
}

namespace at_dbbe60 {
struct C_dbbe60 {
    void f_dbbe60();
    char _0[0x2c0];
    float m2c0;
};
void C_dbbe60::f_dbbe60() {
    m2c0 = 0.1f;
}
}

namespace at_dbbe70 {
struct C_dbbe70_5;
struct C_dbbe70;
struct C_dbbe70_1;
struct C_dbbe70_2;
struct C_dbbe70_3;
struct C_dbbe70_4;
struct C_dbbe70_6;
struct C_dbbe70_7;
struct C_dbbe70_8;
struct C_dbbe70_5 {
    void sub_0dbd8d0(unsigned) noexcept;
};
struct C_dbbe70 {
    void f_dbbe70() noexcept;
    char _0[0x30];
    C_dbbe70_5 m30;
    char _31[0x1df];
    C_dbbe70_2* m210;
    char _218[0xa8];
    float m2c0;
};
struct C_dbbe70_1 {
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
    virtual C_dbbe70_6* v33();
};
struct C_dbbe70_2 {
    char _0[0x1568];
    C_dbbe70_7* m1568;
};
struct C_dbbe70_3 {
    void sub_0d57260(void*, void*, void*, float, float) noexcept;
    char _0[0x8];
};
struct C_dbbe70_4 {
    float m0;
};
struct C_dbbe70_6 {
    C_dbbe70_8* m0;
};
struct C_dbbe70_7 {
    char _0[0x8];
    C_dbbe70_1* m8;
};
struct C_dbbe70_8 {
    char _0[0xd0];
    void* md0;
};
extern C_dbbe70_4 data_1cc6e88;
void C_dbbe70::f_dbbe70() noexcept {
    float q1_1;
    float s0_3;
    float s0_4;
    C_dbbe70_1* x0_1;
    C_dbbe70_2* x20_1;
    C_dbbe70_3 frh;
    x20_1 = m210;
    x0_1 = x20_1->m1568->m8;
    q1_1 = data_1cc6e88.m0;
    frh.sub_0d57260(x20_1, (void*)(&nn::util::Vector3f::ConstantZero), ((char*)((unsigned long (*)())x0_1->v33()->m0->md0)() + 16), 0.0f, q1_1);
    s0_3 = m2c0 - data_1cc6e88.m0;
    s0_4 = (s0_3 < 0.0f ? 0.0f : s0_3);
    m2c0 = s0_4;
    if (s0_4 <= 1.1920928955078125e-07f && s0_4 >= -1.1920928955078125e-07f) {
        m30.sub_0dbd8d0(3);
    }
}
}

namespace at_dbcf00 {
struct C_dbcf00;
struct C_dbcf00_1;
struct C_dbcf00_2;
struct C_dbcf00_3;
struct C_dbcf00 {
    void f_dbcf00();
    char _0[0x210];
    C_dbcf00_3* m210;
};
struct C_dbcf00_1 {
    unsigned m0;
    char _4[0x4];
};
struct C_dbcf00_2 {
    void sub_0db18a0(void*);
    char _0[0x1b0];
    Wide m1b0;
    char _1c0[0x4];
    unsigned char m1c4;
};
struct C_dbcf00_3 {
    char _0[0x2d8];
    C_dbcf00_2* m2d8;
};
void C_dbcf00::f_dbcf00() {
    C_dbcf00_1 fr8;
    C_dbcf00_2* x0_1 = m210->m2d8;
    if (x0_1) {
        put16(x0_1->m1b0, *(Wide*)&nn::util::Vector3f::ConstantZero);
        x0_1->m1c4 = 1;
        fr8.m0 = 40;
        x0_1->sub_0db18a0(&fr8);
    }
}
}

namespace at_dbd200 {
struct C_dbd200;
struct C_dbd200_1;
struct C_dbd200_2;
struct C_dbd200 {
    void f_dbd200();
    char _0[0x210];
    C_dbd200_1* m210;
};
struct C_dbd200_1 {
    char _0[0x1568];
    C_dbd200_2* m1568;
};
struct C_dbd200_2 {
    void sub_0deca80(unsigned, unsigned, float);
};
void C_dbd200::f_dbd200() {
    m210->m1568->sub_0deca80(180, 0, 0.0f);
}
}

namespace at_dbd220 {
struct C_dbd220_6;
struct C_dbd220;
struct C_dbd220_1;
struct C_dbd220_2;
struct C_dbd220_3;
struct C_dbd220_4;
struct C_dbd220_5;
struct C_dbd220_7;
struct C_dbd220_8;
struct C_dbd220_9;
struct C_dbd220_10;
struct C_dbd220_6 {
    void sub_0dbd8d0(unsigned) noexcept;
};
struct C_dbd220 {
    void f_dbd220() noexcept;
    char _0[0x30];
    C_dbd220_6 m30;
    char _31[0x1df];
    C_dbd220_3* m210;
};
struct C_dbd220_1 {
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
    virtual C_dbd220_7* v33();
};
struct C_dbd220_2 {
    char _0[0x40];
    unsigned m40;
    char _44[0x274];
    C_dbd220_8* m2b8;
};
struct C_dbd220_3 {
    C_dbd220_2* sub_0d54f90() noexcept;
    char _0[0x1568];
    C_dbd220_9* m1568;
};
struct C_dbd220_4 {
    void sub_0d57260(void*, void*, void*, float, float) noexcept;
    char _0[0x8];
};
struct C_dbd220_5 {
    float m0;
};
struct C_dbd220_7 {
    C_dbd220_10* m0;
};
struct C_dbd220_8 {
    char _0[0x40];
    unsigned m40;
};
struct C_dbd220_9 {
    void sub_0deca80(unsigned, unsigned, float) noexcept;
    char _0[0x8];
    C_dbd220_1* m8;
};
struct C_dbd220_10 {
    char _0[0xd0];
    void* md0;
};
extern C_dbd220_5 data_1cc6e88;
void C_dbd220::f_dbd220() noexcept {
    float q8_1;
    C_dbd220_1* x0_1;
    C_dbd220_2* x0_6;
    C_dbd220_3* x20_1;
    C_dbd220_4 fr8;
    x20_1 = m210;
    q8_1 = data_1cc6e88.m0;
    x0_1 = x20_1->m1568->m8;
    fr8.sub_0d57260(x20_1, (void*)(&nn::util::Vector3f::ConstantZero), ((char*)((unsigned long (*)())x0_1->v33()->m0->md0)() + 16), 0.0f, q8_1);
    x0_6 = m210->sub_0d54f90();
    if ((x0_6->m40 & 1073741847) != 23 || (x0_6->m2b8->m40 & 1073741847) != 23) {
        m30.sub_0dbd8d0(4);
        m210->m1568->sub_0deca80(182, 0, 0.0f);
    }
}
}

namespace at_dbd630 {
struct C_dbd630;
struct C_dbd630_1;
struct C_dbd630_2;
struct C_dbd630_3;
struct C_dbd630_4;
struct C_dbd630_5;
struct C_dbd630_6;
struct C_dbd630_7;
struct C_dbd630 {
    void f_dbd630() noexcept;
    char _0[0x210];
    C_dbd630_2* m210;
};
struct C_dbd630_1 {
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
    virtual C_dbd630_5* v33();
};
struct C_dbd630_2 {
    char _0[0x1568];
    C_dbd630_6* m1568;
};
struct C_dbd630_3 {
    void sub_0d57260(void*, void*, void*, float, float) noexcept;
    char _0[0x8];
};
struct C_dbd630_4 {
    float m0;
};
struct C_dbd630_5 {
    C_dbd630_7* m0;
};
struct C_dbd630_6 {
    char _0[0x8];
    C_dbd630_1* m8;
};
struct C_dbd630_7 {
    char _0[0xd0];
    void* md0;
};
extern C_dbd630_4 data_1cc6e88;
void C_dbd630::f_dbd630() noexcept {
    float q8_1;
    C_dbd630_1* x0_1;
    C_dbd630_2* x19_1;
    C_dbd630_3 fr8;
    x19_1 = m210;
    q8_1 = data_1cc6e88.m0;
    x0_1 = x19_1->m1568->m8;
    fr8.sub_0d57260(x19_1, (void*)(&nn::util::Vector3f::ConstantZero), ((char*)((unsigned long (*)())x0_1->v33()->m0->md0)() + 16), 0.0f, q8_1);
}
}

namespace at_dbd760 {
struct C_dbd760;
struct C_dbd760_1;
struct C_dbd760 {
    unsigned long f_dbd760();
    char _0[0x8];
    C_dbd760_1* m8;
};
struct C_dbd760_1 {
    char _0[0x2a8];
    unsigned char m2a8;
};
unsigned long C_dbd760::f_dbd760() {
    return (unsigned long)(m8->m2a8 != 0);
}
}

namespace at_dbd7f0 {
struct C_dbd7f0;
struct C_dbd7f0_1;
struct C_dbd7f0 {
    unsigned f_dbd7f0();
    char _0[0x8];
    C_dbd7f0_1* m8;
};
struct C_dbd7f0_1 {
    char _0[0x2aa];
    unsigned char m2aa;
};
unsigned C_dbd7f0::f_dbd7f0() {
    return (m8->m2aa == 0 ? 0 : 14);
}
}

namespace at_dbd8a0 {
struct C_dbd8a0;
struct C_dbd8a0_1;
struct C_dbd8a0_2;
struct C_dbd8a0 {
    unsigned f_dbd8a0(C_dbd8a0_1* x1);
    char _0[0x8];
    C_dbd8a0_2* m8;
};
struct C_dbd8a0_1 {
    char _0[0x1ad4];
    unsigned m1ad4;
};
struct C_dbd8a0_2 {
    char _0[0x2ac];
    unsigned char m2ac;
};
unsigned C_dbd8a0::f_dbd8a0(C_dbd8a0_1* x1) {
    if (m8->m2ac != 0) {
        x1->m1ad4 = 2;
        return 1;
    }
    return 0;
}
}

namespace at_dbebb0 {
struct C_dbebb0;
struct C_dbebb0_1;
struct C_dbebb0 {
    unsigned f_dbebb0();
    char _0[0x210];
    C_dbebb0_1* m210;
    char _218[0x93];
    unsigned char m2ab;
    char _2ac[0x2];
    unsigned char m2ae;
};
struct C_dbebb0_1 {
    char _0[0x1b39];
    unsigned char m1b39;
    char _1b3a[0x53];
    unsigned char m1b8d;
};
unsigned C_dbebb0::f_dbebb0() {
    if (m2ab != 0) {
        return 185;
    }
    C_dbebb0_1* x8_2 = m210;
    if (x8_2->m1b39 != 0) {
        unsigned x8_3 = m2ae;
        return (x8_3 == 1 ? 190 : (x8_3 == 2 ? 196 : 261));
    }
    return ((x8_2->m1b8d & 1) == 0 ? 178 : 322);
}
}

namespace at_dbec10 {
struct C_dbec10;
struct C_dbec10_1;
struct C_dbec10 {
    unsigned f_dbec10();
    char _0[0x210];
    C_dbec10_1* m210;
    char _218[0x93];
    unsigned char m2ab;
    char _2ac[0x2];
    unsigned char m2ae;
};
struct C_dbec10_1 {
    char _0[0x1b39];
    unsigned char m1b39;
    char _1b3a[0x53];
    unsigned char m1b8d;
};
unsigned C_dbec10::f_dbec10() {
    if (m2ab != 0) {
        return 185;
    }
    C_dbec10_1* x8_2 = m210;
    if (x8_2->m1b39 != 0) {
        unsigned x8_3 = m2ae;
        return (x8_3 == 1 ? 191 : (x8_3 == 2 ? 197 : 262));
    }
    return ((x8_2->m1b8d & 1) == 0 ? 179 : 322);
}
}

namespace at_dbf7e0 {
struct Own;
struct C_dbf7e0;
struct C_dbf7e0_1;
struct C_dbf7e0 {
    void f_dbf7e0();
    C_dbf7e0_1* m0;
    void* m8;
};
struct C_dbf7e0_1 {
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
    char _8[0x1bc];
    unsigned char m1c4;
};
void C_dbf7e0::f_dbf7e0() {
    C_dbf7e0_1* x8_1 = m0;
    void* x20_1 = m8;
    if (isAlive<Own, 0>(ItemCopy<Own, 0>((const void*)x8_1, (Owner*)x20_1))) {
        C_dbf7e0_1* x0_1 = m0;
        x0_1->v21(1);
        m0->m1c4 = 1;
    }
}
}

namespace at_dbf8a0 {
struct C_dbf8a0;
struct C_dbf8a0_1;
struct C_dbf8a0_2;
struct C_dbf8a0 {
    void sub_0dbf940(void*, void*);
    void f_dbf8a0(void* x1);
};
struct C_dbf8a0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_dbf8a0_2 {
    void* m0;
    char _8[0x18];
    C_dbf8a0_1* m20;
    char _28[0x8];
};
extern char data_1c1d160;
void C_dbf8a0::f_dbf8a0(void* x1) {
    C_dbf8a0_1* x0_1p;
    C_dbf8a0_2 fr0;
    fr0.m0 = &data_1c1d160;
    fr0.m20 = (C_dbf8a0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_dbf8a0_1* x0_3pe = fr0.m20;
        if ((void*)&fr0 == (void*)x0_3pe) {
            x0_3pe->v4();
        } else {
            if (x0_3pe) {
                x0_3pe->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    sub_0dbf940(x1, &fr0);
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

namespace at_dbfd40 {
struct C_dbfd40_2;
struct C_dbfd40_0;
struct C_dbfd40_3;
struct C_dbfd40_1;
struct C_dbfd40_2 {
    void sub_0dbfb10(void*);
};
struct C_dbfd40_0 {
    void* m0;
    char _8[0x8];
    C_dbfd40_2 m10;
};
struct C_dbfd40_3 {
};
struct C_dbfd40_1 {
    char _0[0x10];
    C_dbfd40_3 m10;
};
extern char data_1c1d1a8;
void* f_dbfd40(C_dbfd40_1* x0) {
    C_dbfd40_0* x0_2;
    auto cw_ = [&]() INLINE {
        ::operator delete(x0_2);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x0_2 = (C_dbfd40_0*)::operator new(64);
    x0_2->m0 = &data_1c1d1a8;
    cw.on = true;
    x0_2->m10.sub_0dbfb10(&x0->m10);
    cw.on = false;
    return x0_2;
}
}

namespace at_dbfda0 {
struct C_dbfda0_2;
struct C_dbfda0_0;
struct C_dbfda0_3;
struct C_dbfda0_1;
struct C_dbfda0_2 {
};
struct C_dbfda0_0 {
    char _0[0x10];
    C_dbfda0_2 m10;
};
struct C_dbfda0_3 {
    void sub_0dbfb10(void*);
};
struct C_dbfda0_1 {
    void* m0;
    char _8[0x8];
    C_dbfda0_3 m10;
};
extern char data_1c1d1a8;
void f_dbfda0(C_dbfda0_0* x0, C_dbfda0_1* x1) {
    x1->m0 = &data_1c1d1a8;
    x1->m10.sub_0dbfb10(&x0->m10);
}
}

}
// family 0x0db0920 _ZN3per9at_db09208C_db09208f_db0920EPNS0_10C_db0920_2Ej
// family 0x0db0990 _ZN3per9at_db09908C_db09908f_db0990EPvj
// family 0x0db0a70 _ZN3per9at_db0a708C_db0a708f_db0a70Ev
// family 0x0db1760 _ZN3per9at_db17608C_db17608f_db1760EPNS0_10C_db1760_4Ej
// family 0x0db1850 _ZN3per9at_db18508f_db1850EPvPNS0_10C_db1850_0Ej
// family 0x0db18a0 _ZN3per9at_db18a08f_db18a0EPNS0_10C_db18a0_2EPNS0_10C_db18a0_3E
// family 0x0db1ba0 _ZN3per9at_db1ba08f_db1ba0EPNS0_10C_db1ba0_1EPNS0_10C_db1ba0_2E
// family 0x0db1dd0 _ZN3per9at_db1dd08f_db1dd0EPNS0_10C_db1dd0_2EPNS0_10C_db1dd0_3E
// family 0x0db2640 _ZN3per9at_db26408f_db2640EPNS0_10C_db2640_2E
// family 0x0db2880 _ZN3per9at_db28808f_db2880EPNS0_10C_db2880_1E
// family 0x0db3c80 _ZN3per9at_db3c808C_db3c808f_db3c80Ev
// family 0x0db3f20 _ZN3per9at_db3f208C_db3f208f_db3f20Ev
// family 0x0db4330 _ZN3per9at_db43308f_db4330EPNS0_10C_db4330_3E
// family 0x0db4600 _ZN3per9at_db46008f_db4600EPNS0_10C_db4600_1E
// family 0x0db46e0 _ZN3per9at_db46e08C_db46e08f_db46e0Ev
// family 0x0db4950 _ZN3per9at_db49508C_db49508f_db4950Ev
// family 0x0db4c20 _ZN3per9at_db4c208C_db4c208f_db4c20Ev
// family 0x0db4f40 _ZN3per9at_db4f408C_db4f408f_db4f40Ev
// family 0x0db5c60 _ZN3per9at_db5c608f_db5c60EPNS0_10C_db5c60_0E
// family 0x0db5fb0 _ZN3per9at_db5fb08C_db5fb08f_db5fb0Ev
// family 0x0db60a0 _ZN3per9at_db60a08C_db60a08f_db60a0EPNS0_10C_db60a0_1E
// family 0x0db65c0 _ZN3per9at_db65c08C_db65c08f_db65c0EPNS0_10C_db65c0_1Eh
// family 0x0db7390 _ZN3per9at_db73908C_db73908f_db7390Ev
// family 0x0db9520 _ZN3per9at_db95208C_db95208f_db9520Ev
// family 0x0db9970 _ZN3per9at_db99708f_db9970EjPNS0_10C_db9970_3E
// family 0x0db9d00 _ZN3per9at_db9d008C_db9d008f_db9d00Ev
// family 0x0db9db0 _ZN3per9at_db9db08C_db9db08f_db9db0EPNS0_10C_db9db0_2E
// family 0x0db9fa0 _ZN3per9at_db9fa08C_db9fa08f_db9fa0EPNS0_10C_db9fa0_2E
// family 0x0dba830 _ZN3per9at_dba8308C_dba8308f_dba830Ev
// family 0x0dbae30 _ZN3per9at_dbae308C_dbae308f_dbae30EPNS0_11C_dbae30_11E
// family 0x0dbb0e0 _ZN3per9at_dbb0e08C_dbb0e08f_dbb0e0EPvPNS0_10C_dbb0e0_1E
// family 0x0dbb130 _ZN3per9at_dbb1308C_dbb1308f_dbb130EPNS0_10C_dbb130_1Ej
// family 0x0dbb160 _ZN3per9at_dbb1608C_dbb1608f_dbb160Ev
// family 0x0dbb190 _ZN3per9at_dbb1908C_dbb1908f_dbb190EPvPNS0_10C_dbb190_1E
// family 0x0dbb1d0 _ZN3per9at_dbb1d08f_dbb1d0EPNS0_10C_dbb1d0_2EPNS0_10C_dbb1d0_3E
// family 0x0dbbe60 _ZN3per9at_dbbe608C_dbbe608f_dbbe60Ev
// family 0x0dbbe70 _ZN3per9at_dbbe708C_dbbe708f_dbbe70Ev
// family 0x0dbcf00 _ZN3per9at_dbcf008C_dbcf008f_dbcf00Ev
// family 0x0dbd200 _ZN3per9at_dbd2008C_dbd2008f_dbd200Ev
// family 0x0dbd220 _ZN3per9at_dbd2208C_dbd2208f_dbd220Ev
// family 0x0dbd630 _ZN3per9at_dbd6308C_dbd6308f_dbd630Ev
// family 0x0dbd760 _ZN3per9at_dbd7608C_dbd7608f_dbd760Ev
// family 0x0dbd7f0 _ZN3per9at_dbd7f08C_dbd7f08f_dbd7f0Ev
// family 0x0dbd8a0 _ZN3per9at_dbd8a08C_dbd8a08f_dbd8a0EPNS0_10C_dbd8a0_1E
// family 0x0dbebb0 _ZN3per9at_dbebb08C_dbebb08f_dbebb0Ev
// family 0x0dbec10 _ZN3per9at_dbec108C_dbec108f_dbec10Ev
// family 0x0dbf7e0 _ZN3per9at_dbf7e08C_dbf7e08f_dbf7e0Ev
// family 0x0dbf8a0 _ZN3per9at_dbf8a08C_dbf8a08f_dbf8a0EPv
// family 0x0dbfd40 _ZN3per9at_dbfd408f_dbfd40EPNS0_10C_dbfd40_1E
// family 0x0dbfda0 _ZN3per9at_dbfda08f_dbfda0EPNS0_10C_dbfda0_0EPNS0_10C_dbfda0_1E
