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
namespace at_1161710 {
struct C_1161710;
struct C_1161710_1;
struct C_1161710_2;
struct C_1161710_4;
struct C_1161710_3;
struct C_1161710 {
    void sub_1161750(void*, void*);
    void f_1161710(void* x1, void* x2);
    void* m0;
};
struct C_1161710_1 {
    void* m0;
    void* m8;
    char _10[0x8];
    void* m18;
};
struct C_1161710_2 {
    C_1161710_3* m0;
};
struct C_1161710_4 {
};
struct C_1161710_3 {
    char _0[0x10];
    C_1161710_4 m10;
};
extern C_1161710_2 data_1c95a50;
void C_1161710::f_1161710(void* x1, void* x2) {
    C_1161710_1 fr0;
    m0 = &data_1c95a50.m0->m10;
    fr0.m0 = x2;
    fr0.m8 = nullptr;
    fr0.m18 = nullptr;
    sub_1161750(x1, &fr0);
}
}

namespace at_11619d0 {
struct C_11619d0;
struct C_11619d0_1;
struct C_11619d0_3;
struct C_11619d0_2;
struct C_11619d0 {
    void sub_1161750(void*, void*);
    void f_11619d0(void* x1, void* x2);
    void* m0;
};
struct C_11619d0_1 {
    C_11619d0_2* m0;
};
struct C_11619d0_3 {
};
struct C_11619d0_2 {
    char _0[0x10];
    C_11619d0_3 m10;
};
extern C_11619d0_1 data_1c95a50;
void C_11619d0::f_11619d0(void* x1, void* x2) {
    m0 = &data_1c95a50.m0->m10;
    sub_1161750(x1, x2);
}
}

namespace at_1161f30 {
struct C_1161f30;
struct C_1161f30_1;
struct C_1161f30_3;
struct C_1161f30_2;
struct C_1161f30 {
    void f_1161f30();
    void* m0;
};
struct C_1161f30_1 {
    C_1161f30_2* m0;
};
struct C_1161f30_3 {
};
struct C_1161f30_2 {
    char _0[0x10];
    C_1161f30_3 m10;
};
extern C_1161f30_1 data_1c95a50;
void C_1161f30::f_1161f30() {
    m0 = &data_1c95a50.m0->m10;
}
}

namespace at_1162780 {
struct C_1162780_0 {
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
    virtual void v12(void*);
};
void f_1162780(void* x0, C_1162780_0* x1) {
    x1->v12(x0);
}
}

namespace at_11627a0 {
struct C_11627a0_0 {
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
    virtual void v16(void*);
};
void f_11627a0(void* x0, C_11627a0_0* x1) {
    x1->v16(x0);
}
}

namespace at_1162c40 {
struct C_1162c40;
struct C_1162c40_1;
struct C_1162c40_2;
struct C_1162c40 {
    unsigned long f_1162c40(C_1162c40_1* x1);
    char _0[0x30];
    unsigned m30;
};
struct C_1162c40_1 {
    char _0[0xc8];
    C_1162c40_2* mc8;
};
struct C_1162c40_2 {
    char _0[0x38];
    unsigned long m38;
};
unsigned long C_1162c40::f_1162c40(C_1162c40_1* x1) {
    unsigned long x8_2 = x1->mc8->m38;
    if (x8_2 != 0) {
        return x8_2 + (unsigned long)m30;
    }
    return 0;
}
}

namespace at_1163f60 {
struct C_1163f60;
struct C_1163f60_1;
struct C_1163f60_2;
struct C_1163f60 {
    unsigned long f_1163f60(C_1163f60_1* x1);
    char _0[0x34];
    unsigned m34;
};
struct C_1163f60_1 {
    char _0[0xc8];
    C_1163f60_2* mc8;
};
struct C_1163f60_2 {
    char _0[0x38];
    unsigned long m38;
};
unsigned long C_1163f60::f_1163f60(C_1163f60_1* x1) {
    unsigned long x8_2 = x1->mc8->m38;
    if (x8_2 != 0) {
        return x8_2 + (unsigned long)m34;
    }
    return 0;
}
}

namespace at_1165660 {
struct C_1165660;
struct C_1165660_1;
struct C_1165660 {
    void f_1165660(void* x1);
    char _0[0x20];
    C_1165660_1* m20;
    char _28[0x22];
    unsigned short m4a;
};
struct C_1165660_1 {
    void sub_1154af0(void*, unsigned);
};
void C_1165660::f_1165660(void* x1) {
    m20->sub_1154af0(x1, m4a);
}
}

namespace at_1168a70 {
struct C_1168a70_0;
struct C_1168a70_1;
struct C_1168a70_2;
struct C_1168a70_0 {
    void sub_113ec40(void*);
};
struct C_1168a70_1 {
    char _0[0xb8];
    C_1168a70_2* mb8;
};
struct C_1168a70_2 {
    void* sub_11532c0(unsigned);
};
void f_1168a70(void* x0, C_1168a70_0* x1, C_1168a70_1* x2) {
    x1->sub_113ec40(x2->mb8->sub_11532c0(1));
}
}

namespace at_116a170 {
struct C_116a170;
struct C_116a170_1;
struct C_116a170_2;
struct C_116a170_3;
struct C_116a170_4;
struct C_116a170_5;
struct C_116a170_6;
struct C_116a170 {
    void f_116a170(void* x1);
    char _0[0x18];
    C_116a170_3* m18;
    char _20[0x8];
    C_116a170_1* m28;
    char _30[0x38];
    C_116a170_5* m68;
    char _70[0x138];
    unsigned char m1a8;
};
struct C_116a170_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_116a170_2* v9();
};
struct C_116a170_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void sub_1156cf0();
};
struct C_116a170_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_116a170_4* v9();
};
struct C_116a170_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void sub_1156cf0();
};
struct C_116a170_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual C_116a170_6* v9();
};
struct C_116a170_6 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void sub_1156cf0();
};
void C_116a170::f_116a170(void* x1) {
    C_116a170_1* x0_1 = m28;
    if (x0_1) {
        C_116a170_2* x0_2 = x0_1->v9();
        if (x0_2) {
            x0_2->v3(x1);
            x0_2->v1();
            x0_2->sub_1156cf0();
        }
    }
    if (m1a8 != 0) {
        C_116a170_3* x0_5 = m18;
        if (x0_5) {
            C_116a170_4* x0_6 = x0_5->v9();
            if (x0_6) {
                x0_6->v3(x1);
                x0_6->v1();
                x0_6->sub_1156cf0();
            }
        }
    }
    C_116a170_5* x0_9 = m68;
    if (x0_9) {
        C_116a170_6* x0_10 = x0_9->v9();
        if (x0_10) {
            x0_10->v3(x1);
            x0_10->v1();
            x0_10->sub_1156cf0();
            return;
        }
        return;
    }
}
}

namespace at_116a280 {
struct C_116a280;
struct C_116a280_1;
struct C_116a280_2;
struct C_116a280_3;
struct C_116a280_4;
struct C_116a280_5;
struct C_116a280 {
    void sub_116a170(void*);
    void f_116a280(void* x1);
    char _0[0x48];
    C_116a280_1* m48;
    char _50[0x28];
    C_116a280_5* m78;
    C_116a280_2* m80;
    C_116a280_3* m88;
    C_116a280_4* m90;
};
struct C_116a280_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void sub_1156cf0();
};
struct C_116a280_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void sub_1156cf0();
};
struct C_116a280_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void sub_1156cf0();
};
struct C_116a280_4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void sub_1156cf0();
};
struct C_116a280_5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    virtual void v4();
    virtual void v5();
    virtual unsigned v6();
    void sub_1156cf0();
};
void C_116a280::f_116a280(void* x1) {
    sub_116a170(x1);
    C_116a280_1* x0_1 = m48;
    if (x0_1) {
        if (x0_1->v6() >> 0 & 1) {
            m48->v3(x1);
        }
        m48->sub_1156cf0();
        m48 = nullptr;
    }
    C_116a280_2* x0_5 = m80;
    if (x0_5) {
        if (x0_5->v6() >> 0 & 1) {
            m80->v3(x1);
        }
        m80->sub_1156cf0();
        m80 = nullptr;
    }
    C_116a280_3* x0_9 = m88;
    if (x0_9) {
        if (x0_9->v6() >> 0 & 1) {
            m88->v3(x1);
        }
        m88->sub_1156cf0();
        m88 = nullptr;
    }
    C_116a280_4* x0_13 = m90;
    if (x0_13) {
        if (x0_13->v6() >> 0 & 1) {
            m90->v3(x1);
        }
        m90->sub_1156cf0();
        m90 = nullptr;
    }
    C_116a280_5* x0_17 = m78;
    if (x0_17) {
        if (x0_17->v6() >> 0 & 1) {
            m78->v3(x1);
        }
        m78->sub_1156cf0();
        m78 = nullptr;
    }
}
}

namespace at_116ca60 {
struct C_116ca60 {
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
    virtual void v24(void*);
    void f_116ca60(void* x1);
};
void C_116ca60::f_116ca60(void* x1) {
    v24(x1);
}
}

namespace at_116cb10 {
struct C_116cb10 {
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
    virtual void v26(void*);
    void f_116cb10(void* x1);
};
void C_116cb10::f_116cb10(void* x1) {
    v26(x1);
}
}

namespace at_116d000 {
struct C_116d000;
struct C_116d000_1;
struct C_116d000_2;
struct C_116d000_3;
struct C_116d000_4;
struct C_116d000_5;
struct C_116d000_6;
struct C_116d000_7;
struct C_116d000 {
    C_116d000_1* sub_11662a0(unsigned);
    C_116d000_2* sub_11668d0(unsigned);
    C_116d000_6* sub_11682f0();
    void f_116d000(C_116d000_4* x1, C_116d000_5* x2);
};
struct C_116d000_1 {
    char _0[0x4];
    unsigned char m4;
};
struct C_116d000_2 {
    char _0[0x4];
    unsigned m4;
};
struct C_116d000_3 {
    C_116d000_7* sub_1154670(unsigned);
};
struct C_116d000_4 {
    unsigned long m0;
};
struct C_116d000_5 {
    unsigned long sub_1174910(unsigned, unsigned);
};
struct C_116d000_6 {
    char _0[0x20];
    C_116d000_3* m20;
    char _28[0x22];
    unsigned short m4a;
};
struct C_116d000_7 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
extern char data_16e03c0;
void C_116d000::f_116d000(C_116d000_4* x1, C_116d000_5* x2) {
    C_116d000_1* x21_1 = sub_11662a0(6);
    C_116d000_2* x0_3 = sub_11668d0(18);
    if (x0_3) {
        C_116d000_3* x0_8 = sub_11682f0()->m20;
        x0_3->m4 = x0_8->sub_1154670(sub_11682f0()->m4a)->sub_1145cc0(4, 3, &data_16e03c0);
        if (x1) {
            unsigned long x0_12 = x2->sub_1174910(16, 288);
            x1->m0 = x1->m0 + x0_12;
            if (x21_1->m4 >> 4 & 1) {
                unsigned long x0_14 = x2->sub_1174910(16, 560);
                x1->m0 = x1->m0 + x0_14;
                unsigned long x0_16 = x2->sub_1174910(16, 288);
                x1->m0 = x1->m0 + x0_16;
            }
        }
    }
}
}

namespace at_116d3b0 {
struct C_116d3b0;
struct C_116d3b0_1;
struct C_116d3b0_3;
struct C_116d3b0_2;
struct C_116d3b0 {
    void f_116d3b0();
    void* m0;
};
struct C_116d3b0_1 {
    C_116d3b0_2* m0;
};
struct C_116d3b0_3 {
};
struct C_116d3b0_2 {
    char _0[0x10];
    C_116d3b0_3 m10;
};
void sub_1165690();
extern C_116d3b0_1 data_1c958d8;
void C_116d3b0::f_116d3b0() {
    m0 = &data_1c958d8.m0->m10;
    sub_1165690();
}
}

namespace at_116d3d0 {
struct C_116d3d0;
struct C_116d3d0_1;
struct C_116d3d0_3;
struct C_116d3d0_2;
struct C_116d3d0 {
    void f_116d3d0();
    void* m0;
};
struct C_116d3d0_1 {
    C_116d3d0_2* m0;
};
struct C_116d3d0_3 {
};
struct C_116d3d0_2 {
    char _0[0x10];
    C_116d3d0_3 m10;
};
void sub_1165690();
extern C_116d3d0_1 data_1c958d8;
void C_116d3d0::f_116d3d0() {
    m0 = &data_1c958d8.m0->m10;
    sub_1165690();
    ::operator delete(this);
}
}

namespace at_116d4f0 {
struct C_116d4f0 {
    unsigned long f_116d4f0();
    char _0[0xd8];
    void* md8;
};
unsigned long C_116d4f0::f_116d4f0() {
    return (unsigned long)(md8 != nullptr);
}
}

namespace at_116d690 {
unsigned long f_116d690(unsigned long x0, unsigned p1) {
    return (unsigned long)*(unsigned*)((char*)(x0 + ((long)(int)p1 << 2)) + 224);
}
}

namespace at_116d6b0 {
unsigned long f_116d6b0(unsigned long x0, unsigned p1) {
    unsigned long x1 = p1;
    unsigned x8_2 = ((int)x1 < 0 ? (unsigned)x1 + 3 : (unsigned)x1);
    return (unsigned long)*(unsigned char*)((char*)(x0 + ((long)((int)x8_2 >> 2) << 2) + (long)(int)((unsigned)x1 - (x8_2 & 0xfffffffc))) + 224);
}
}

namespace at_116d6e0 {
void f_116d6e0(unsigned long x0, unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    unsigned x8_2 = ((int)x1 < 0 ? (unsigned)x1 + 3 : (unsigned)x1);
    *(unsigned char*)((char*)(x0 + ((long)((int)x8_2 >> 2) << 2) + (long)(int)((unsigned)x1 - (x8_2 & 0xfffffffc))) + 224) = p2;
}
}

namespace at_116f310 {
struct C_116f310;
struct C_116f310_1;
struct C_116f310_3;
struct C_116f310_2;
struct C_116f310 {
    void f_116f310();
    void* m0;
};
struct C_116f310_1 {
    C_116f310_2* m0;
};
struct C_116f310_3 {
};
struct C_116f310_2 {
    char _0[0x10];
    C_116f310_3 m10;
};
extern C_116f310_1 data_1c95a90;
void C_116f310::f_116f310() {
    m0 = &data_1c95a90.m0->m10;
}
}

namespace at_116f330 {
struct C_116f330;
struct C_116f330_1;
struct C_116f330_2;
struct C_116f330 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8(void*, unsigned, void*);
    void* f_116f330(void* x1, void* x2);
};
struct C_116f330_1 {
    void* m0;
};
struct C_116f330_2 {
    virtual void v0();
    virtual void v1();
    void sub_111cbd0();
    unsigned sub_111cc90(void*, void*, void*, void*, void*);
    void sub_1156cf0();
};
C_116f330_2* sub_1156cd0(unsigned);
void* C_116f330::f_116f330(void* x1, void* x2) {
    C_116f330_1 frh;
    frh.m0 = nullptr;
    void* x0_1 = v8(&frh, 1718578804, x2);
    C_116f330_2* x19_1 = nullptr;
    if (x0_1 && frh.m0) {
        C_116f330_2* x0_3 = sub_1156cd0(264);
        x19_1 = x0_3;
        if (x0_3) {
            x19_1->sub_111cbd0();
            if (!(x19_1->sub_111cc90(x1, x0_1, nullptr, nullptr, nullptr) >> 0 & 1)) {
                x19_1->v1();
                x19_1->sub_1156cf0();
                x19_1 = nullptr;
            }
        }
    }
    return x19_1;
}
}

namespace at_116f990 {
struct C_116f990 {
    void f_116f990();
    unsigned short m0;
    char _2[0x6];
    void* m8;
};
void C_116f990::f_116f990() {
    unsigned x8_3 = m0 & 57344 | 144;
    m8 = nullptr;
    m0 = x8_3;
}
}

}
// family 0x1161710 _ZN3per10at_11617109C_11617109f_1161710EPvS2_
// family 0x11619d0 _ZN3per10at_11619d09C_11619d09f_11619d0EPvS2_
// family 0x1161f30 _ZN3per10at_1161f309C_1161f309f_1161f30Ev
// family 0x1162780 _ZN3per10at_11627809f_1162780EPvPNS0_11C_1162780_0E
// family 0x11627a0 _ZN3per10at_11627a09f_11627a0EPvPNS0_11C_11627a0_0E
// family 0x1162c40 _ZN3per10at_1162c409C_1162c409f_1162c40EPNS0_11C_1162c40_1E
// family 0x1163f60 _ZN3per10at_1163f609C_1163f609f_1163f60EPNS0_11C_1163f60_1E
// family 0x1165660 _ZN3per10at_11656609C_11656609f_1165660EPv
// family 0x1168a70 _ZN3per10at_1168a709f_1168a70EPvPNS0_11C_1168a70_0EPNS0_11C_1168a70_1E
// family 0x116a170 _ZN3per10at_116a1709C_116a1709f_116a170EPv
// family 0x116a280 _ZN3per10at_116a2809C_116a2809f_116a280EPv
// family 0x116ca60 _ZN3per10at_116ca609C_116ca609f_116ca60EPv
// family 0x116cb10 _ZN3per10at_116cb109C_116cb109f_116cb10EPv
// family 0x116d000 _ZN3per10at_116d0009C_116d0009f_116d000EPNS0_11C_116d000_4EPNS0_11C_116d000_5E
// family 0x116d3b0 _ZN3per10at_116d3b09C_116d3b09f_116d3b0Ev
// family 0x116d3d0 _ZN3per10at_116d3d09C_116d3d09f_116d3d0Ev
// family 0x116d4f0 _ZN3per10at_116d4f09C_116d4f09f_116d4f0Ev
// family 0x116d690 _ZN3per10at_116d6909f_116d690Emj
// family 0x116d6b0 _ZN3per10at_116d6b09f_116d6b0Emj
// family 0x116d6e0 _ZN3per10at_116d6e09f_116d6e0Emjj
// family 0x116f310 _ZN3per10at_116f3109C_116f3109f_116f310Ev
// family 0x116f330 _ZN3per10at_116f3309C_116f3309f_116f330EPvS2_
// family 0x116f990 _ZN3per10at_116f9909C_116f9909f_116f990Ev
