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
struct IMPORT BinaryFileHeader { void GetRelocationTable() noexcept; };
}}

namespace per {
namespace at_1150500 {
struct C_1150500_2;
struct C_1150500;
struct C_1150500_5;
struct C_1150500_1;
struct C_1150500_3;
struct C_1150500_4;
struct C_1150500_7;
struct C_1150500_6;
struct C_1150500_2 {
    void sub_11511e0();
};
struct C_1150500 {
    void sub_116f310();
    void f_1150500();
    void* m0;
    void* m8;
    C_1150500_2 m10;
    char _11[0x77];
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    unsigned char m128;
};
struct C_1150500_5 {
};
struct C_1150500_1 {
    char _0[0x10];
    C_1150500_5 m10;
};
struct C_1150500_3 {
    C_1150500_6* m0;
};
struct C_1150500_4 {
    C_1150500_1* m0;
};
struct C_1150500_7 {
};
struct C_1150500_6 {
    char _0[0x10];
    C_1150500_7 m10;
};
extern C_1150500_3 data_1c957e0;
extern C_1150500_4 data_1c957e8;
void C_1150500::f_1150500() {
    sub_116f310();
    C_1150500_1* x8_2 = data_1c957e8.m0;
    void* x8_3 = &x8_2->m10;
    void* x9_3 = &data_1c957e0.m0->m10;
    C_1150500_2* x0_1 = &m10;
    m0 = x8_3;
    m8 = x9_3;
    x0_1->sub_11511e0();
    m88 = &m88;
    m90 = &m88;
    m98 = &m98;
    ma0 = &m98;
    void* x8_6 = &ma8;
    mb8 = nullptr;
    ma8 = x8_6;
    mb0 = x8_6;
    mf8 = &mf8;
    m100 = &mf8;
    m108 = &m108;
    m110 = &m108;
    void* x8_9 = &m118;
    mc8 = nullptr;
    mf0 = nullptr;
    md8 = nullptr;
    me0 = nullptr;
    me8 = nullptr;
    md0 = nullptr;
    m128 = 0;
    mc0 = nullptr;
    m118 = x8_9;
    m120 = x8_9;
}
}

namespace at_1150590 {
struct C_1150590_9;
struct C_1150590_8;
struct C_1150590_7;
struct C_1150590_6;
struct C_1150590_5;
struct C_1150590_4;
struct C_1150590_3;
struct C_1150590;
struct C_1150590_1;
struct C_1150590_2;
struct C_1150590_12;
struct C_1150590_10;
struct C_1150590_13;
struct C_1150590_11;
struct C_1150590_9 {
    void sub_116f6a0();
};
struct C_1150590_8 {
    void sub_1173430();
};
struct C_1150590_7 {
    void sub_11522a0();
};
struct C_1150590_6 {
    void sub_116f6a0();
};
struct C_1150590_5 {
    void sub_1173430();
};
struct C_1150590_4 {
    void sub_11522a0();
};
struct C_1150590_3 {
    void sub_1151200();
};
struct C_1150590 {
    void sub_116f2f0();
    void f_1150590();
    void* m0;
    void* m8;
    C_1150590_3 m10;
    char _11[0x77];
    C_1150590_4 m88;
    char _89[0xf];
    C_1150590_5 m98;
    char _99[0xf];
    C_1150590_6 ma8;
    char _a9[0x4f];
    C_1150590_7 mf8;
    char _f9[0xf];
    C_1150590_8 m108;
    char _109[0xf];
    C_1150590_9 m118;
};
struct C_1150590_1 {
    C_1150590_10* m0;
};
struct C_1150590_2 {
    C_1150590_11* m0;
};
struct C_1150590_12 {
};
struct C_1150590_10 {
    char _0[0x10];
    C_1150590_12 m10;
};
struct C_1150590_13 {
};
struct C_1150590_11 {
    char _0[0x10];
    C_1150590_13 m10;
};
extern C_1150590_1 data_1c957e0;
extern C_1150590_2 data_1c957e8;
void C_1150590::f_1150590() {
    m0 = &data_1c957e8.m0->m10;
    m118.sub_116f6a0();
    m108.sub_1173430();
    mf8.sub_11522a0();
    m8 = &data_1c957e0.m0->m10;
    ma8.sub_116f6a0();
    m98.sub_1173430();
    m88.sub_11522a0();
    m10.sub_1151200();
    sub_116f2f0();
}
}

namespace at_1150610 {
struct C_1150610_9;
struct C_1150610_8;
struct C_1150610_7;
struct C_1150610_6;
struct C_1150610_5;
struct C_1150610_4;
struct C_1150610_3;
struct C_1150610;
struct C_1150610_1;
struct C_1150610_2;
struct C_1150610_12;
struct C_1150610_10;
struct C_1150610_13;
struct C_1150610_11;
struct C_1150610_9 {
    void sub_116f6a0();
};
struct C_1150610_8 {
    void sub_1173430();
};
struct C_1150610_7 {
    void sub_11522a0();
};
struct C_1150610_6 {
    void sub_116f6a0();
};
struct C_1150610_5 {
    void sub_1173430();
};
struct C_1150610_4 {
    void sub_11522a0();
};
struct C_1150610_3 {
    void sub_1151200();
};
struct C_1150610 {
    void sub_116f2f0();
    void f_1150610();
    void* m0;
    void* m8;
    C_1150610_3 m10;
    char _11[0x77];
    C_1150610_4 m88;
    char _89[0xf];
    C_1150610_5 m98;
    char _99[0xf];
    C_1150610_6 ma8;
    char _a9[0x4f];
    C_1150610_7 mf8;
    char _f9[0xf];
    C_1150610_8 m108;
    char _109[0xf];
    C_1150610_9 m118;
};
struct C_1150610_1 {
    C_1150610_10* m0;
};
struct C_1150610_2 {
    C_1150610_11* m0;
};
struct C_1150610_12 {
};
struct C_1150610_10 {
    char _0[0x10];
    C_1150610_12 m10;
};
struct C_1150610_13 {
};
struct C_1150610_11 {
    char _0[0x10];
    C_1150610_13 m10;
};
extern C_1150610_1 data_1c957e0;
extern C_1150610_2 data_1c957e8;
void C_1150610::f_1150610() {
    m0 = &data_1c957e8.m0->m10;
    m118.sub_116f6a0();
    m108.sub_1173430();
    mf8.sub_11522a0();
    m8 = &data_1c957e0.m0->m10;
    ma8.sub_116f6a0();
    m98.sub_1173430();
    m88.sub_11522a0();
    m10.sub_1151200();
    sub_116f2f0();
    ::operator delete(this);
}
}

namespace at_1150690 {
struct C_1150690_3;
struct C_1150690_4;
struct C_1150690_5;
struct C_1150690_6;
struct C_1150690_7;
struct C_1150690_8;
struct C_1150690;
struct C_1150690_1;
struct C_1150690_2;
struct C_1150690_3 {
    void sub_11522b0(void*);
};
struct C_1150690_4 {
    void sub_1173440(void*);
};
struct C_1150690_5 {
    void sub_116f6b0(void*);
};
struct C_1150690_6 {
    void sub_11522b0(void*);
};
struct C_1150690_7 {
    void sub_1173440(void*);
};
struct C_1150690_8 {
    void sub_116f6b0(void*);
};
struct C_1150690 {
    void sub_116f3f0(void*);
    void f_1150690(void* x1);
    char _0[0x88];
    C_1150690_3 m88;
    char _89[0xf];
    C_1150690_4 m98;
    char _99[0xf];
    C_1150690_5 ma8;
    char _a9[0xf];
    C_1150690_1* mb8;
    void* mc0;
    void* mc8;
    char _d0[0x28];
    C_1150690_6 mf8;
    char _f9[0xf];
    C_1150690_7 m108;
    char _109[0xf];
    C_1150690_8 m118;
};
struct C_1150690_1 {
    char _0[0x40];
    void* m40;
    C_1150690_2* m48;
};
struct C_1150690_2 {
    void sub_1140650(void*);
};
void C_1150690::f_1150690(void* x1) {
    mc0 = nullptr;
    mc8 = nullptr;
    m88.sub_11522b0(x1);
    m98.sub_1173440(x1);
    ma8.sub_116f6b0(x1);
    C_1150690_1* x21_1 = mb8;
    if (x21_1) {
        C_1150690_2* x0_4 = x21_1->m48;
        if ((void*)x0_4 == (void*)x21_1->m40) {
            x0_4->sub_1140650(x1);
        }
        x21_1->m48 = nullptr;
        mb8 = nullptr;
    }
    mf8.sub_11522b0(x1);
    m108.sub_1173440(x1);
    m118.sub_116f6b0(x1);
    sub_116f3f0(x1);
}
}

namespace at_11508a0 {
struct C_11508a0 {
    void* f_11508a0();
    char _0[0xf0];
    void* mf0;
};
void* C_11508a0::f_11508a0() {
    void* x8_1 = mf0;
    mf0 = nullptr;
    return x8_1;
}
}

namespace at_11508b0 {
struct C_11508b0_1;
struct C_11508b0_2;
struct C_11508b0;
struct C_11508b0_1 {
    void sub_114fd90(void*, void*, void*, void*);
};
struct C_11508b0_2 {
};
struct C_11508b0 {
    void f_11508b0(void* x1, void* x2, void* x3);
    char _0[0x8];
    C_11508b0_1 m8;
    char _9[0x11f];
    C_11508b0_2 m128;
};
void C_11508b0::f_11508b0(void* x1, void* x2, void* x3) {
    m8.sub_114fd90(&m128, x2, x3, x1);
}
}

namespace at_11508d0 {
struct C_11508d0_1;
struct C_11508d0_2;
struct C_11508d0;
struct C_11508d0_1 {
    void sub_11508f0(void*, unsigned, void*, void*);
};
struct C_11508d0_2 {
};
struct C_11508d0 {
    void f_11508d0(unsigned p1, void* x2, void* x3);
    char _0[0x8];
    C_11508d0_1 m8;
    char _9[0x11f];
    C_11508d0_2 m128;
};
void C_11508d0::f_11508d0(unsigned p1, void* x2, void* x3) {
    m8.sub_11508f0(&m128, p1, x2, x3);
}
}

namespace at_1150a60 {
struct C_1150a60_2;
struct C_1150a60_1;
struct C_1150a60;
struct C_1150a60_2 {
    void* sub_1152360(void*);
};
struct C_1150a60_1 {
    void* sub_1152360(void*);
    void sub_11523b0(void*, void*, unsigned);
};
struct C_1150a60 {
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
    virtual void* v20(void*, void*);
    void* f_1150a60(void* x1, void* x2);
    char _8[0x80];
    C_1150a60_1 m88;
    char _89[0x6f];
    C_1150a60_2 mf8;
};
void* C_1150a60::f_1150a60(void* x1, void* x2) {
    void* x0_2 = mf8.sub_1152360(x2);
    void* x23_1 = x0_2;
    if (!x0_2) {
        void* x0_4 = m88.sub_1152360(x2);
        x23_1 = x0_4;
        if (!x0_4) {
            void* x0_6 = v20(x1, x2);
            x23_1 = x0_6;
            if (x0_6) {
                m88.sub_11523b0(x2, x23_1, 1);
            }
        }
    }
    return x23_1;
}
}

namespace at_1150b00 {
struct C_1150b00_1;
struct C_1150b00;
struct C_1150b00_1 {
    void sub_11523b0(void*, void*, unsigned);
};
struct C_1150b00 {
    void f_1150b00(void* x1, void* x2);
    char _0[0xf8];
    C_1150b00_1 mf8;
};
void C_1150b00::f_1150b00(void* x1, void* x2) {
    mf8.sub_11523b0(x1, x2, 0);
}
}

namespace at_1150b10 {
struct C_1150b10_3;
struct C_1150b10_2;
struct C_1150b10;
struct C_1150b10_1;
struct C_1150b10_3 {
    C_1150b10_1* sub_11738c0(void*);
};
struct C_1150b10_2 {
    C_1150b10_1* sub_11734f0(void*);
    C_1150b10_1* sub_11738c0(void*);
};
struct C_1150b10 {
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
    virtual void v19(void*, void*, void*);
    void* f_1150b10(void* x1, void* x2);
    char _8[0x90];
    C_1150b10_2 m98;
    char _99[0x6f];
    C_1150b10_3 m108;
};
struct C_1150b10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
void* C_1150b10::f_1150b10(void* x1, void* x2) {
    C_1150b10_1* x0_2 = m108.sub_11738c0(x2);
    C_1150b10_1* x22_1 = x0_2;
    if (!x0_2) {
        C_1150b10_1* x0_4 = m98.sub_11738c0(x2);
        x22_1 = x0_4;
        if (!x0_4) {
            C_1150b10_1* x0_6 = m98.sub_11734f0(x2);
            x22_1 = x0_6;
            if (x0_6) {
                v19(x22_1, x1, x2);
                x22_1->v6();
            }
        }
    }
    return x22_1;
}
}

namespace at_1150bc0 {
struct C_1150bc0_2;
struct C_1150bc0_1;
struct C_1150bc0;
struct C_1150bc0_2 {
    void* sub_116f8c0(void*);
};
struct C_1150bc0_1 {
    void* sub_116f740(void*, unsigned);
    void* sub_116f8c0(void*);
};
struct C_1150bc0 {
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
    virtual void v21(void*, void*, void*);
    void* f_1150bc0(void* x1, void* x2);
    char _8[0xa0];
    C_1150bc0_1 ma8;
    char _a9[0x6f];
    C_1150bc0_2 m118;
};
void* C_1150bc0::f_1150bc0(void* x1, void* x2) {
    void* x0_2 = m118.sub_116f8c0(x2);
    void* x22_1 = x0_2;
    if (!x0_2) {
        void* x0_4 = ma8.sub_116f8c0(x2);
        x22_1 = x0_4;
        if (!x0_4) {
            void* x0_6 = ma8.sub_116f740(x2, 1);
            x22_1 = x0_6;
            if (x0_6) {
                v21(x22_1, x1, x2);
            }
        }
    }
    return x22_1;
}
}

namespace at_1150c60 {
struct C_1150c60_2;
struct C_1150c60_1;
struct C_1150c60;
struct C_1150c60_2 {
    void* sub_116f8c0(void*);
};
struct C_1150c60_1 {
    void* sub_116f740(void*, unsigned);
    void* sub_116f8c0(void*);
};
struct C_1150c60 {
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
    virtual void v22(void*, void*, unsigned, void*, void*);
    void* f_1150c60(void* x1, unsigned p2, void* x3, void* x4);
    char _8[0xa0];
    C_1150c60_1 ma8;
    char _a9[0x6f];
    C_1150c60_2 m118;
};
extern char data_16e757c;
void* C_1150c60::f_1150c60(void* x1, unsigned p2, void* x3, void* x4) {
    void* x0_2 = m118.sub_116f8c0(&data_16e757c);
    void* x24_1 = x0_2;
    if (!x0_2) {
        void* x0_4 = ma8.sub_116f8c0(&data_16e757c);
        x24_1 = x0_4;
        if (!x0_4) {
            void* x0_6 = ma8.sub_116f740(&data_16e757c, 1);
            x24_1 = x0_6;
            if (x0_6) {
                v22(x24_1, x1, p2, x3, x4);
            }
        }
    }
    return x24_1;
}
}

namespace at_1150d20 {
struct C_1150d20_3;
struct C_1150d20_4;
struct C_1150d20_1;
struct C_1150d20_2;
struct C_1150d20;
struct C_1150d20_3 {
    void sub_11524a0(void*, void*);
};
struct C_1150d20_4 {
    void sub_1173790(void*, void*);
};
struct C_1150d20_1 {
    void sub_11524a0(void*, void*);
};
struct C_1150d20_2 {
    void sub_1173790(void*, void*);
};
struct C_1150d20 {
    void f_1150d20(void* x1, void* x2);
    char _0[0x88];
    C_1150d20_1 m88;
    char _89[0xf];
    C_1150d20_2 m98;
    char _99[0x5f];
    C_1150d20_3 mf8;
    char _f9[0xf];
    C_1150d20_4 m108;
};
void C_1150d20::f_1150d20(void* x1, void* x2) {
    mf8.sub_11524a0(x1, x2);
    m108.sub_1173790(x1, x2);
    m88.sub_11524a0(x1, x2);
    m98.sub_1173790(x1, x2);
}
}

namespace at_1150de0 {
struct C_1150de0_1;
struct C_1150de0;
struct C_1150de0_1 {
    void sub_1173600(void*, unsigned);
};
struct C_1150de0 {
    void f_1150de0(void* x1);
    char _0[0x108];
    C_1150de0_1 m108;
};
void C_1150de0::f_1150de0(void* x1) {
    m108.sub_1173600(x1, 0);
}
}

namespace at_1150eb0 {
struct C_1150eb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void*, void*, void*);
    void f_1150eb0(void* x1, void* x2, void* x3);
};
void C_1150eb0::f_1150eb0(void* x1, void* x2, void* x3) {
    v8(x1, x2, x3);
}
}

namespace at_1150ec0 {
struct C_1150ec0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void*, unsigned, void*);
    void f_1150ec0(unsigned p1, void* x2);
};
void C_1150ec0::f_1150ec0(unsigned p1, void* x2) {
    v8(nullptr, p1, x2);
}
}

namespace at_1150ee0 {
struct C_1150ee0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void*, unsigned, void*);
    void f_1150ee0(unsigned p1, void* x2);
};
void C_1150ee0::f_1150ee0(unsigned p1, void* x2) {
    v9(nullptr, p1, x2);
}
}

namespace at_11511e0 {
struct C_11511e0 {
    void f_11511e0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned m20;
    char _24[0x4];
    void* m28;
    unsigned m30;
};
void C_11511e0::f_11511e0() {
    m28 = nullptr;
    m20 = 0;
    m10 = nullptr;
    m18 = nullptr;
    m30 = 1;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_1151770 {
struct C_1151770 {
    void f_1151770();
    unsigned m0;
    unsigned short m4;
    char _6[0x2];
    void* m8;
    unsigned m10;
};
void C_1151770::f_1151770() {
    m4 = 0;
    m0 = 0;
    m8 = nullptr;
    m10 = 0;
}
}

namespace at_11518e0 {
struct C_11518e0 {
    void f_11518e0();
    unsigned short m0;
    char _2[0x6];
    void* m8;
};
void C_11518e0::f_11518e0() {
    m0 = 0;
    m8 = nullptr;
}
}

namespace at_1151b10 {
struct C_1151b10 {
    unsigned long f_1151b10(unsigned short p1);
    char _0[0x10];
    unsigned long m10;
};
unsigned long C_1151b10::f_1151b10(unsigned short p1) {
    unsigned long x8_1 = m10;
    return (unsigned long)(x8_1 + (unsigned long)*(unsigned*)((char*)((char*)x8_1 + ((unsigned long)p1 << 2)) + 12));
}
}

namespace at_1151b30 {
struct C_1151b30 {
    unsigned long f_1151b30(unsigned p1);
    char _0[0x18];
    unsigned long m18;
};
unsigned long C_1151b30::f_1151b30(unsigned p1) {
    unsigned long x8_1 = m18;
    return x8_1 + (unsigned long)*(unsigned*)((char*)(x8_1 + ((unsigned long)p1 << 2)) + 12);
}
}

namespace at_1151b50 {
struct C_1151b50;
struct C_1151b50_4;
struct C_1151b50_1;
struct C_1151b50_2;
struct C_1151b50_3;
struct C_1151b50 {
    void sub_11521f0(void*);
    void f_1151b50(C_1151b50_1* x1, C_1151b50_2* x2, C_1151b50_3* x3);
};
struct C_1151b50_4 {
};
struct C_1151b50_1 {
    char _0[0x40];
    C_1151b50_4 m40;
    char _41[0x1cf];
    unsigned m210;
    unsigned m214;
    unsigned m218;
    unsigned m21c;
};
struct C_1151b50_2 {
    unsigned m0;
    unsigned m4;
};
struct C_1151b50_3 {
    unsigned m0;
    unsigned m4;
};
void C_1151b50::f_1151b50(C_1151b50_1* x1, C_1151b50_2* x2, C_1151b50_3* x3) {
    x1->m210 = x3->m0;
    x1->m214 = x3->m4;
    x1->m218 = x2->m0;
    x1->m21c = x2->m4;
    sub_11521f0(&x1->m40);
}
}

namespace at_1151b80 {
struct C_1151b80 {
    unsigned sub_1151b90(void*, void*, void*, void*, void*, float, float);
    unsigned f_1151b80(void* x1, void* x2, void* x3, void* x4, void* x5);
};
unsigned C_1151b80::f_1151b80(void* x1, void* x2, void* x3, void* x4, void* x5) {
    V4 q0_1 = vOne(0.0f);
    return sub_1151b90(x1, x2, x3, x4, x5, vGet(q0_1, 0), vGet(q0_1, 0));
}
}

namespace at_1151b90 {
struct C_1151b90;
struct C_1151b90_1;
struct C_1151b90_2;
struct C_1151b90_3;
struct C_1151b90_7;
struct C_1151b90_4;
struct C_1151b90_5;
struct C_1151b90_6;
struct C_1151b90 {
    void sub_11521f0(void*);
    void f_1151b90(C_1151b90_4* x1, C_1151b90_5* x2, C_1151b90_6* x3, unsigned p4, unsigned long x5, float s0, float s1);
    char _0[0x188];
    signed char m188;
    signed char m189;
    signed char m18a;
};
struct C_1151b90_1 {
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
};
struct C_1151b90_2 {
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
};
struct C_1151b90_3 {
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
};
struct C_1151b90_7 {
};
struct C_1151b90_4 {
    char _0[0x40];
    C_1151b90_7 m40;
    char _41[0x9f];
    float me0;
    float me4;
    unsigned long me8;
    float mf0;
    float mf4;
    unsigned long mf8;
    float m100;
    float m104;
    unsigned long m108;
    float m110;
    float m114;
    unsigned long m118;
    float m120;
    float m124;
    unsigned long m128;
    float m130;
    float m134;
    unsigned long m138;
    float m140;
    float m144;
    unsigned long m148;
    float m150;
    float m154;
    unsigned long m158;
    float m160;
    float m164;
    unsigned long m168;
    float m170;
    float m174;
    unsigned long m178;
    float m180;
    float m184;
    unsigned long m188;
    float m190;
    float m194;
    unsigned long m198;
    char _1a0[0x70];
    unsigned m210;
    unsigned m214;
    unsigned m218;
    unsigned m21c;
};
struct C_1151b90_5 {
    unsigned m0;
    unsigned m4;
};
struct C_1151b90_6 {
    unsigned m0;
    unsigned m4;
};
void C_1151b90::f_1151b90(C_1151b90_4* x1, C_1151b90_5* x2, C_1151b90_6* x3, unsigned p4, unsigned long x5, float s0, float s1) {
    unsigned long x4 = p4;
    if ((int)x4 >= 1 && x5 != 0) {
        unsigned long x8_1 = (unsigned)m188;
        if (!(x8_1 >> 31 & 1)) {
            if ((int)x8_1 < (int)x4) {
                C_1151b90_1* x8_3 = (C_1151b90_1*)(x5 + ((long)(int)x8_1 << 5));
                x1->me0 = x8_3->m0 + s0;
                float s2_4 = x8_3->m4 + s1;
                x1->me8 = 0x3f80000000000000ul;
                x1->me4 = s2_4;
                x1->mf0 = x8_3->m8 + s0;
                float s2_7 = x8_3->mc;
                x1->mf8 = 0x3f80000000000000ul;
                x1->mf4 = s2_7 + s1;
                x1->m100 = x8_3->m10 + s0;
                float s2_11 = x8_3->m14;
                x1->m108 = 0x3f80000000000000ul;
                x1->m104 = s2_11 + s1;
                x1->m110 = x8_3->m18 + s0;
                float s2_15 = x8_3->m1c;
                x1->m118 = 0x3f80000000000000ul;
                x1->m114 = s2_15 + s1;
            }
            unsigned long x8_4 = (unsigned)m189;
            if (!(x8_4 >> 31 & 1)) {
                if ((int)x8_4 < (int)x4) {
                    C_1151b90_2* x8_6 = (C_1151b90_2*)(x5 + ((long)(int)x8_4 << 5));
                    x1->m120 = x8_6->m0 + s0;
                    float s2_20 = x8_6->m4 + s1;
                    x1->m128 = 0x3f80000000000000ul;
                    x1->m124 = s2_20;
                    x1->m130 = x8_6->m8 + s0;
                    float s2_23 = x8_6->mc;
                    x1->m138 = 0x3f80000000000000ul;
                    x1->m134 = s2_23 + s1;
                    x1->m140 = x8_6->m10 + s0;
                    float s2_27 = x8_6->m14;
                    x1->m148 = 0x3f80000000000000ul;
                    x1->m144 = s2_27 + s1;
                    x1->m150 = x8_6->m18 + s0;
                    float s2_31 = x8_6->m1c;
                    x1->m158 = 0x3f80000000000000ul;
                    x1->m154 = s2_31 + s1;
                }
                unsigned long x8_7 = (unsigned)m18a;
                if (!(x8_7 >> 31 & 1) && (int)x8_7 < (int)x4) {
                    C_1151b90_3* x8_9 = (C_1151b90_3*)(x5 + ((long)(int)x8_7 << 5));
                    x1->m160 = x8_9->m0 + s0;
                    float s2_36 = x8_9->m4 + s1;
                    x1->m168 = 0x3f80000000000000ul;
                    x1->m164 = s2_36;
                    x1->m170 = x8_9->m8 + s0;
                    float s2_39 = x8_9->mc;
                    x1->m178 = 0x3f80000000000000ul;
                    x1->m174 = s2_39 + s1;
                    x1->m180 = x8_9->m10 + s0;
                    float s2_43 = x8_9->m14;
                    x1->m188 = 0x3f80000000000000ul;
                    x1->m184 = s2_43 + s1;
                    x1->m190 = x8_9->m18 + s0;
                    float s0_2 = x8_9->m1c;
                    x1->m198 = 0x3f80000000000000ul;
                    x1->m194 = s0_2 + s1;
                }
            }
        }
    }
    x1->m210 = x3->m0;
    x1->m214 = x3->m4;
    x1->m218 = x2->m0;
    x1->m21c = x2->m4;
    sub_11521f0(&x1->m40);
}
}

namespace at_1151d70 {
struct C_1151d70_0;
struct C_1151d70_1;
struct C_1151d70_0 {
    void sub_11520e0(void*);
    unsigned sub_1152100(void*, unsigned);
};
struct C_1151d70_1 {
    void sub_11651f0(void*, void*);
    void sub_1165660(void*);
    char _0[0x20];
    void* m20;
    char _28[0x22];
    unsigned short m4a;
};
void f_1151d70(void* x0, C_1151d70_0* x1, C_1151d70_1* x2) {
    if (x1->sub_1152100(x2->m20, x2->m4a) >> 0 & 1) {
        x2->sub_1165660(x0);
    }
    x1->sub_11520e0(x0);
    x2->sub_11651f0(x0, x1);
}
}

namespace at_1151de0 {
struct C_1151de0;
struct C_1151de0_1;
struct C_1151de0_3;
struct C_1151de0_2;
struct C_1151de0 {
    void sub_113ea20(unsigned, unsigned, void*, unsigned, unsigned);
    void f_1151de0(C_1151de0_1* x1);
};
struct C_1151de0_1 {
    char _0[0xb8];
    C_1151de0_2* mb8;
};
struct C_1151de0_3 {
};
struct C_1151de0_2 {
    char _0[0x248];
    C_1151de0_3 m248;
};
void C_1151de0::f_1151de0(C_1151de0_1* x1) {
    sub_113ea20(3, 1, &x1->mb8->m248, 6, 0);
}
}

namespace at_1151f90 {
struct C_1151f90 {
    void f_1151f90(void* x1);
    char _0[0xc0];
    void* mc0;
    char _c8[0xc4];
    unsigned char m18c;
    char _18d[0x3];
    void* m190;
    unsigned short m198;
};
void C_1151f90::f_1151f90(void* x1) {
    m18c = 1;
    m190 = nullptr;
    m198 = 0;
    mc0 = x1;
}
}

namespace at_1151fc0 {
struct C_1151fc0 {
    void f_1151fc0();
    char _0[0x190];
    void* m190;
    unsigned short m198;
};
void C_1151fc0::f_1151fc0() {
    m190 = nullptr;
    m198 = 0;
}
}

namespace at_1151fd0 {
struct C_1151fd0;
struct C_1151fd0_1;
struct C_1151fd0_2;
struct C_1151fd0 {
    void f_1151fd0(unsigned p1);
    char _0[0xc8];
    C_1151fd0_1* mc8;
    C_1151fd0_2* md0;
};
struct C_1151fd0_1 {
    void sub_111b690(unsigned);
};
struct C_1151fd0_2 {
    void sub_111b690(unsigned);
};
void C_1151fd0::f_1151fd0(unsigned p1) {
    C_1151fd0_1* x0_1 = mc8;
    if (x0_1) {
        x0_1->sub_111b690(p1);
    }
    C_1151fd0_2* x0_2 = md0;
    if (x0_2) {
        x0_2->sub_111b690(p1);
        return;
    }
}
}

namespace at_1152020 {
struct C_1152020;
struct C_1152020_1;
struct C_1152020_2;
struct C_1152020 {
    void f_1152020();
    char _0[0xc8];
    C_1152020_1* mc8;
    C_1152020_2* md0;
};
struct C_1152020_1 {
    void sub_111b710();
};
struct C_1152020_2 {
    void sub_111b710();
};
void C_1152020::f_1152020() {
    C_1152020_1* x0_1 = mc8;
    if (x0_1) {
        x0_1->sub_111b710();
    }
    C_1152020_2* x0_2 = md0;
    if (x0_2) {
        x0_2->sub_111b710();
        return;
    }
}
}

namespace at_1152060 {
struct C_1152060;
struct C_1152060_1;
struct C_1152060_2;
struct C_1152060 {
    void f_1152060(unsigned p1);
    char _0[0xc8];
    C_1152060_1* mc8;
    C_1152060_2* md0;
};
struct C_1152060_1 {
    char _0[0x30];
    unsigned m30;
};
struct C_1152060_2 {
    char _0[0x30];
    unsigned m30;
};
void C_1152060::f_1152060(unsigned p1) {
    unsigned long x1 = p1;
    C_1152060_1* x8_1 = mc8;
    if (x8_1) {
        x8_1->m30 = (unsigned)x1;
    }
    C_1152060_2* x8_2 = md0;
    if (x8_2) {
        x8_2->m30 = (unsigned)x1;
    }
}
}

namespace at_1152080 {
struct C_1152080 {
    void f_1152080(void* x1, unsigned p2, unsigned p3);
    char _0[0xd8];
    void* md8;
    unsigned me0;
    unsigned me4;
};
void C_1152080::f_1152080(void* x1, unsigned p2, unsigned p3) {
    md8 = x1;
    me0 = p2;
    me4 = p3;
}
}

namespace at_1152090 {
struct C_1152090;
struct C_1152090_1;
struct C_1152090 {
    void f_1152090(C_1152090_1* x1);
    char _0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
};
struct C_1152090_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
void C_1152090::f_1152090(C_1152090_1* x1) {
    void* x8_1 = x1->m8;
    m28 = x1->m18;
    m18 = x8_1;
    void* x8_2 = x1->m28;
    m48 = x1->m38;
    m38 = x8_2;
    void* x8_3 = x1->m0;
    m20 = x1->m10;
    m10 = x8_3;
    void* x8_4 = x1->m20;
    m40 = x1->m30;
    m30 = x8_4;
}
}

namespace at_11520e0 {
struct C_11520e0;
struct C_11520e0_1;
struct C_11520e0 {
    void f_11520e0(void* x1);
    char _0[0xb8];
    C_11520e0_1* mb8;
    char _c0[0xcc];
    unsigned char m18c;
};
struct C_11520e0_1 {
    void sub_1153670(void*);
};
void C_11520e0::f_11520e0(void* x1) {
    if (m18c != 0) {
        m18c = 0;
        mb8->sub_1153670(x1);
        return;
    }
}
}

namespace at_1152100 {
struct C_1152100 {
    unsigned f_1152100(void* x1, unsigned p2);
    char _0[0x190];
    void* m190;
    unsigned short m198;
};
unsigned C_1152100::f_1152100(void* x1, unsigned p2) {
    unsigned long x2 = p2;
    if (m190 != x1 || m198 != (unsigned short)x2) {
        m190 = x1;
        m198 = (unsigned)x2;
        return 1;
    }
    return 0;
}
}

namespace at_1152140 {
struct C_1152140_2;
struct C_1152140_4;
struct C_1152140_3;
struct C_1152140;
struct C_1152140_1;
struct C_1152140_2 {
};
struct C_1152140_4 {
};
struct C_1152140_3 {
};
struct C_1152140 {
    void f_1152140(C_1152140_1* x1);
    char _0[0xf8];
    C_1152140_2 mf8;
    char _f9[0x7];
    C_1152140_3 m100;
    char _101[0x2f];
    C_1152140_4 m130;
    char _131[0x1f];
    void* m150;
    void* m158;
    void* m160;
};
struct C_1152140_1 {
    void sub_113eb40(void*);
    void sub_113ecf0(void*);
    void sub_113ee90(unsigned, void*, void*);
    void sub_113fc70(unsigned, unsigned, void*);
    void sub_113fd40(unsigned, unsigned, void*);
};
void C_1152140::f_1152140(C_1152140_1* x1) {
    x1->sub_113ee90(1, &mf8, m150);
    x1->sub_113fd40(0, 1, &m130);
    x1->sub_113fc70(0, 1, &m100);
    void* x1_4 = m158;
    if (x1_4) {
        x1->sub_113ecf0(x1_4);
    }
    void* x1_5 = m160;
    if (x1_5) {
        x1->sub_113eb40(x1_5);
        return;
    }
}
}

namespace at_11521d0 {
struct C_11521d0;
struct C_11521d0_1;
struct C_11521d0 {
    void f_11521d0(C_11521d0_1* x1);
    char _0[0x10];
    V4 m10;
    V4 m20;
    V4 m30;
    V4 m40;
};
struct C_11521d0_1 {
    V4 m0;
    V4 m10;
    V4 m20;
    V4 m30;
};
void C_11521d0::f_11521d0(C_11521d0_1* x1) {
    V4 q1_1 = m20;
    V4 q2_1 = m30;
    V4 q3_1 = m40;
    x1->m0 = m10;
    x1->m10 = q1_1;
    x1->m20 = q2_1;
    x1->m30 = q3_1;
}
}

namespace at_11524a0 {
struct C_11524a0_0;
struct C_11524a0_1;
struct C_11524a0_2;
struct C_11524a0_0 {
    char _0[0x8];
    C_11524a0_0* m8;
    char _10[0x80];
    C_11524a0_2* m90;
    unsigned char m98;
};
struct C_11524a0_1 {
    char _0[0x8];
    C_11524a0_0* m8;
};
struct C_11524a0_2 {
    void sub_111d210(void*, void*);
};
void f_11524a0(C_11524a0_1* x0, void* x1, void* x2) {
    C_11524a0_0* x22_1 = x0->m8;
    if ((void*)x0 != (void*)x22_1) {
        do {
            if (x22_1->m98 != 0) {
                x22_1->m90->sub_111d210(x1, x2);
            }
            x22_1 = x22_1->m8;
        } while ((void*)x0 != (void*)x22_1);
    }
}
}

namespace at_11532c0 {
unsigned long f_11532c0(unsigned long x0, unsigned p1) {
    return x0 + (unsigned long)p1 * 40 + 624;
}
}

namespace at_1153670 {
struct C_1153670_2;
struct C_1153670_0;
struct C_1153670_1;
struct C_1153670_2 {
};
struct C_1153670_0 {
    char _0[0x1f0];
    C_1153670_2 m1f0;
};
struct C_1153670_1 {
    void sub_113ef40(unsigned, void*, unsigned, unsigned);
};
void f_1153670(C_1153670_0* x0, C_1153670_1* x1) {
    x1->sub_113ef40(0, &x0->m1f0, 8, 32);
}
}

namespace at_1153690 {
struct C_1153690_1;
struct C_1153690_2;
struct C_1153690_3;
struct C_1153690_4;
struct C_1153690_5;
struct C_1153690_6;
struct C_1153690_7;
struct C_1153690_8;
struct C_1153690_9;
struct C_1153690_10;
struct C_1153690_11;
struct C_1153690_12;
struct C_1153690;
struct C_1153690_1 {
    void sub_1140590();
};
struct C_1153690_2 {
    void sub_113e3e0();
};
struct C_1153690_3 {
    void sub_113e3e0();
};
struct C_1153690_4 {
    void sub_1146450();
};
struct C_1153690_5 {
    void sub_1146450();
};
struct C_1153690_6 {
    void sub_1146450();
};
struct C_1153690_7 {
    void sub_1146450();
};
struct C_1153690_8 {
    void sub_1146450();
};
struct C_1153690_9 {
    void sub_1146450();
};
struct C_1153690_10 {
    void sub_11466b0();
};
struct C_1153690_11 {
    void sub_11466b0();
};
struct C_1153690_12 {
    void sub_11466b0();
};
struct C_1153690 {
    void sub_11545e0(unsigned);
    void sub_1154600(unsigned);
    void f_1153690();
    void* m0;
    unsigned m8;
    char _c[0x4];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned m60;
    char _64[0x4];
    unsigned long m68;
    unsigned long m70;
    unsigned long m78;
    void* m80;
    C_1153690_1 m88;
    char _89[0x11f];
    C_1153690_2 m1a8;
    char _1a9[0x47];
    void* m1f0;
    void* m1f8;
    C_1153690_3 m200;
    char _201[0x47];
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    unsigned m268;
    char _26c[0x4];
    C_1153690_4 m270;
    char _271[0x27];
    C_1153690_5 m298;
    char _299[0x27];
    C_1153690_6 m2c0;
    char _2c1[0x27];
    C_1153690_7 m2e8;
    char _2e9[0x27];
    C_1153690_8 m310;
    char _311[0x27];
    C_1153690_9 m338;
    char _339[0x27];
    C_1153690_10 m360;
    char _361[0x1b];
    C_1153690_11 m37c;
    char _37d[0x1b];
    C_1153690_12 m398;
    char _399[0x1b];
    unsigned short m3b4;
};
void C_1153690::f_1153690() {
    m0 = nullptr;
    m8 = 0;
    m30 = nullptr;
    m38 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    sub_1154600(2);
    sub_11545e0(0);
    m60 = 0;
    m50 = nullptr;
    m58 = nullptr;
    m40 = nullptr;
    m48 = nullptr;
    m68 = 4;
    m70 = 4;
    m78 = 4;
    m80 = nullptr;
    m88.sub_1140590();
    m1a8.sub_113e3e0();
    m1f0 = nullptr;
    m1f8 = nullptr;
    m200.sub_113e3e0();
    m268 = 0;
    m260 = nullptr;
    m258 = nullptr;
    m250 = nullptr;
    m248 = nullptr;
    m270.sub_1146450();
    m298.sub_1146450();
    m2c0.sub_1146450();
    m2e8.sub_1146450();
    m310.sub_1146450();
    m338.sub_1146450();
    m360.sub_11466b0();
    m37c.sub_11466b0();
    m398.sub_11466b0();
    m3b4 = 0;
}
}

namespace at_11540a0 {
struct C_11540a0;
struct C_11540a0_1;
struct C_11540a0_2;
struct C_11540a0 {
    void f_11540a0(void* x1, void* x2);
    char _0[0x80];
    C_11540a0_2* m80;
    char _88[0x1d0];
    unsigned long m258;
    unsigned long m260;
};
struct C_11540a0_1 {
    unsigned long m0;
};
struct C_11540a0_2 {
    void sub_111bf80(void*);
};
void C_11540a0::f_11540a0(void* x1, void* x2) {
    m80->sub_111bf80(x1);
    unsigned long x24_1 = 0;
    do {
        unsigned long x8_1 = m258;
        unsigned long x1_1 = (unsigned long)((unsigned long)((char*)x8_1 + x24_1 * 15));
        C_11540a0_1* x22_1 = (C_11540a0_1*)((char*)m260 + x24_1);
        ((void (*)(unsigned long, unsigned long, unsigned long))x1)((unsigned long)x22_1, x1_1, (unsigned long)x2);
        x22_1->m0 = 0xfffffffffffffffful;
        x24_1 = x24_1 + 8;
    } while (x24_1 != 296);
}
}

namespace at_1154120 {
struct C_1154120 {
    unsigned long f_1154120(unsigned p1, unsigned p2, unsigned p3, unsigned p4);
    char _0[0x260];
    unsigned long m260;
};
unsigned long C_1154120::f_1154120(unsigned p1, unsigned p2, unsigned p3, unsigned p4) {
    return ((long)(int)((p4 << 1) + (p3 + ((p2 << 2) + p1 * 12))) << 3) + m260;
}
}

namespace at_1154140 {
struct C_1154140 {
    unsigned long f_1154140(unsigned p1);
    char _0[0x260];
    unsigned long m260;
};
unsigned long C_1154140::f_1154140(unsigned p1) {
    return m260 + ((long)(int)p1 << 3);
}
}

namespace at_11545e0 {
struct C_11545e0 {
    void f_11545e0(unsigned p1);
    char _0[0x8];
    unsigned m8;
};
void C_11545e0::f_11545e0(unsigned p1) {
    m8 = m8 & 0xffffff0f | p1 << 4;
}
}

namespace at_1154600 {
struct C_1154600 {
    void f_1154600(unsigned p1);
    char _0[0x8];
    unsigned m8;
};
void C_1154600::f_1154600(unsigned p1) {
    m8 = m8 & 0xfffffff8 | p1;
}
}

namespace at_1154b70 {
struct C_1154b70 {
    unsigned f_1154b70();
    char _0[0x8];
    unsigned m8;
};
unsigned C_1154b70::f_1154b70() {
    return m8 >> 4 & 15;
}
}

namespace at_115a450 {
struct C_115a450_0;
struct C_115a450_1;
struct C_115a450_2;
struct C_115a450_3;
struct C_115a450_4;
struct C_115a450_7;
struct C_115a450_5;
struct C_115a450_6;
struct C_115a450_0 {
    unsigned m0;
};
struct C_115a450_1 {
    char _0[0x10];
    void* m10;
};
struct C_115a450_2 {
    C_115a450_3* m0;
};
struct C_115a450_3 {
    char _0[0x8];
    C_115a450_2 m8;
};
struct C_115a450_4 {
    char _0[0x48];
};
struct C_115a450_7 {
};
struct C_115a450_5 {
    char _0[0x20];
    unsigned long m20;
    char _28[0x28];
    C_115a450_7 m50;
    char _51[0x7];
    C_115a450_2 m58;
    unsigned m60;
};
struct C_115a450_6 {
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
    virtual nn::util::BinaryFileHeader* v10(unsigned, void*);
};
C_115a450_0* sub_1174c50(unsigned long, void*);
void* sub_1186d50(void*, void*, void*, void*, void*, void*, unsigned long, void*);
void lib__ZN2nn4util15RelocationTable8RelocateEv() noexcept __asm__("_ZN2nn4util15RelocationTable8RelocateEv");
void lib__ZN2nn4util8SNPrintfEPcmPKcz(void*, unsigned, void*, unsigned long) noexcept __asm__("_ZN2nn4util8SNPrintfEPcmPKcz");
unsigned lib__ZNK2nn4util16BinaryFileHeader11IsRelocatedEv() noexcept __asm__("_ZNK2nn4util16BinaryFileHeader11IsRelocatedEv");
int lib___builtin_strcmp(void*, void*) __asm__("__builtin_strcmp");
extern char data_16d48c5;
void* f_115a450(C_115a450_5* x0, void* x1, void* x2, void* x3, C_115a450_6* x4, void* x5) {
    C_115a450_0* x0_4;
    C_115a450_1* x23_1;
    unsigned long x24_2;
    nn::util::BinaryFileHeader* x26_2;
    C_115a450_2* x27_1;
    C_115a450_3* x8_2p;
    C_115a450_4 fr8;
    if (x0->m60 == 0) {
        goto L115a4c0;
    }
n1:;
    x27_1 = &x0->m58;
L115a498:;
    x8_2p = x27_1->m0;
    if ((void*)x8_2p == (void*)&x0->m50) {
        goto L115a4c0;
    }
n2:;
    x23_1 = *(C_115a450_1**)((char*)x8_2p - 8);
    x27_1 = &x8_2p->m8;
    if ((unsigned long)__builtin_strcmp((char*)x5, (char*)x23_1->m10) != 0) {
        goto L115a498;
    }
    goto L115a4c4;
L115a4c0:;
    x23_1 = nullptr;
L115a4c4:;
    x0_4 = sub_1174c50(x0->m20, x5);
    x24_2 = x0->m20 + (unsigned long)x0_4->m0 + 12;
    lib__ZN2nn4util8SNPrintfEPcmPKcz(&fr8, 72, &data_16d48c5, x24_2);
    x26_2 = x4->v10(1651406439, &fr8);
    if (lib__ZNK2nn4util16BinaryFileHeader11IsRelocatedEv() >> 0 & 1) {
        goto L115a530;
    }
n4:;
    x26_2->GetRelocationTable();
    lib__ZN2nn4util15RelocationTable8RelocateEv();
L115a530:;
    return sub_1186d50(x23_1, x1, x2, x4, x3, x0_4, x24_2, x26_2);
}
}

namespace at_115d3f0 {
struct C_115d3f0;
struct C_115d3f0_1;
struct C_115d3f0_3;
struct C_115d3f0_2;
struct C_115d3f0 {
    void f_115d3f0();
    void* m0;
};
struct C_115d3f0_1 {
    C_115d3f0_2* m0;
};
struct C_115d3f0_3 {
};
struct C_115d3f0_2 {
    char _0[0x10];
    C_115d3f0_3 m10;
};
extern C_115d3f0_1 data_1c95998;
void C_115d3f0::f_115d3f0() {
    m0 = &data_1c95998.m0->m10;
}
}

namespace at_115d430 {
struct C_115d430;
struct C_115d430_1;
struct C_115d430_3;
struct C_115d430_2;
struct C_115d430 {
    void f_115d430();
    void* m0;
};
struct C_115d430_1 {
    C_115d430_2* m0;
};
struct C_115d430_3 {
};
struct C_115d430_2 {
    char _0[0x10];
    C_115d430_3 m10;
};
extern C_115d430_1 data_1c959a0;
void C_115d430::f_115d430() {
    m0 = &data_1c959a0.m0->m10;
}
}

namespace at_115d4a0 {
struct C_115d4a0;
struct C_115d4a0_1;
struct C_115d4a0_3;
struct C_115d4a0_2;
struct C_115d4a0 {
    void f_115d4a0();
    void* m0;
};
struct C_115d4a0_1 {
    C_115d4a0_2* m0;
};
struct C_115d4a0_3 {
};
struct C_115d4a0_2 {
    char _0[0x10];
    C_115d4a0_3 m10;
};
extern C_115d4a0_1 data_1c959a8;
void C_115d4a0::f_115d4a0() {
    m0 = &data_1c959a8.m0->m10;
}
}

namespace at_115d510 {
struct C_115d510;
struct C_115d510_1;
struct C_115d510_3;
struct C_115d510_2;
struct C_115d510 {
    void f_115d510();
    void* m0;
};
struct C_115d510_1 {
    C_115d510_2* m0;
};
struct C_115d510_3 {
};
struct C_115d510_2 {
    char _0[0x10];
    C_115d510_3 m10;
};
extern C_115d510_1 data_1c959b0;
void C_115d510::f_115d510() {
    m0 = &data_1c959b0.m0->m10;
}
}

namespace at_115d540 {
struct C_115d540_0 {
    char _0[0x10];
    unsigned m10;
};
unsigned long f_115d540(void* x0, C_115d540_0* x1) {
    return (unsigned long)(x1->m10 == 4);
}
}

namespace at_115d550 {
struct C_115d550;
struct C_115d550_1;
struct C_115d550_3;
struct C_115d550_2;
struct C_115d550 {
    void f_115d550();
    void* m0;
};
struct C_115d550_1 {
    C_115d550_2* m0;
};
struct C_115d550_3 {
};
struct C_115d550_2 {
    char _0[0x10];
    C_115d550_3 m10;
};
extern C_115d550_1 data_1c959b8;
void C_115d550::f_115d550() {
    m0 = &data_1c959b8.m0->m10;
}
}

namespace at_115d630 {
struct C_115d630;
struct C_115d630_1;
struct C_115d630_3;
struct C_115d630_2;
struct C_115d630 {
    void f_115d630();
    void* m0;
};
struct C_115d630_1 {
    C_115d630_2* m0;
};
struct C_115d630_3 {
};
struct C_115d630_2 {
    char _0[0x10];
    C_115d630_3 m10;
};
extern C_115d630_1 data_1c959c0;
void C_115d630::f_115d630() {
    m0 = &data_1c959c0.m0->m10;
}
}

namespace at_115d790 {
struct C_115d790;
struct C_115d790_1;
struct C_115d790_3;
struct C_115d790_2;
struct C_115d790 {
    void f_115d790();
    void* m0;
};
struct C_115d790_1 {
    C_115d790_2* m0;
};
struct C_115d790_3 {
};
struct C_115d790_2 {
    char _0[0x10];
    C_115d790_3 m10;
};
extern C_115d790_1 data_1c959c8;
void C_115d790::f_115d790() {
    m0 = &data_1c959c8.m0->m10;
}
}

namespace at_115d830 {
struct C_115d830;
struct C_115d830_1;
struct C_115d830_3;
struct C_115d830_2;
struct C_115d830 {
    void f_115d830();
    void* m0;
};
struct C_115d830_1 {
    C_115d830_2* m0;
};
struct C_115d830_3 {
};
struct C_115d830_2 {
    char _0[0x10];
    C_115d830_3 m10;
};
extern C_115d830_1 data_1c959d0;
void C_115d830::f_115d830() {
    m0 = &data_1c959d0.m0->m10;
}
}

namespace at_115d860 {
struct C_115d860_0 {
    char _0[0x10];
    unsigned m10;
};
unsigned long f_115d860(void* x0, C_115d860_0* x1) {
    return (unsigned long)(x1->m10 == 11);
}
}

namespace at_115d870 {
struct C_115d870;
struct C_115d870_2;
struct C_115d870_1;
struct C_115d870 {
    void f_115d870(C_115d870_1* x1, void* x2);
    void* m0;
    void* m8;
    unsigned short m10;
    unsigned short m12;
    char _14[0x4];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
};
struct C_115d870_2 {
};
struct C_115d870_1 {
    char _0[0x8];
    unsigned m8;
    unsigned mc;
    unsigned short m10;
    unsigned short m12;
    unsigned m14;
    unsigned m18;
    C_115d870_2 m1c;
};
void C_115d870::f_115d870(C_115d870_1* x1, void* x2) {
    m0 = &x1->m1c;
    unsigned long x8_2 = x1->m8;
    m8 = (void*)((char*)x1 + x8_2);
    unsigned x8_4 = x1->m10;
    m10 = x8_4;
    unsigned x9_1 = x1->m12;
    m12 = x9_1;
    unsigned long x9_2 = x1->mc;
    m18 = (void*)((char*)x1 + x9_2);
    unsigned x9_4 = x1->mc;
    m20 = (void*)((char*)x1 + (unsigned long)(x8_4 * 24 + x9_4));
    unsigned long x8_7 = x1->m14;
    m28 = (void*)((char*)x1 + x8_7);
    m30 = (void*)((char*)x1 + (unsigned long)x1->m18);
    m38 = x2;
}
}

namespace at_115da20 {
struct C_115da20_0 {
    char _0[0x3c];
    float m3c;
    unsigned m40;
    unsigned m44;
};
unsigned sub_114c910(void*);
unsigned sub_114c960(void*);
void f_115da20(C_115da20_0* x0, unsigned p1, float s0) {
    unsigned x0_5;
    unsigned x8_4;
    if (-(float)(sub_114c910(x0) & 65535) <= s0 && (float)(sub_114c910(x0) & 65535) >= s0) {
        goto L115da7c;
    }
L115da6c:;
    x0_5 = sub_114c960(x0);
    if (p1 != 0 || !(x0_5 >> 0 & 1)) {
        goto L115da9c;
    }
L115da7c:;
    x8_4 = x0->m44 & 0xfffffff0;
    x0->m3c = s0;
    x0->m40 = p1;
    x0->m44 = x8_4;
    return;
L115da9c:;
    ((void (*)(unsigned long))sub_114c960)((unsigned long)x0);
}
}

namespace at_115dab0 {
struct C_115dab0 {
    void f_115dab0(float s0);
    char _0[0x20];
    float m20;
    char _24[0x18];
    unsigned m3c;
    char _40[0x4];
    unsigned m44;
};
void C_115dab0::f_115dab0(float s0) {
    unsigned x8_2 = m44 & 0xfffffff0;
    m3c = 0;
    m20 = s0;
    m44 = x8_2;
}
}

namespace at_115dad0 {
struct C_115dad0 {
    void f_115dad0();
    char _0[0x3c];
    unsigned m3c;
    char _40[0x4];
    unsigned m44;
};
void C_115dad0::f_115dad0() {
    unsigned x8_2 = m44 & 0xfffffff0;
    m3c = 0;
    m44 = x8_2;
}
}

namespace at_115daf0 {
struct C_115daf0 {
    void f_115daf0();
    char _0[0x20];
    unsigned m20;
    char _24[0x18];
    unsigned m3c;
    char _40[0x4];
    unsigned m44;
};
void C_115daf0::f_115daf0() {
    unsigned x8_2 = m44 & 0xfffffff0;
    m3c = 0;
    m20 = 0;
    m44 = x8_2;
}
}

namespace at_115db10 {
struct C_115db10 {
    unsigned sub_114c910();
    void f_115db10();
    char _0[0x20];
    float m20;
    char _24[0x18];
    unsigned m3c;
    char _40[0x4];
    unsigned m44;
};
void C_115db10::f_115db10() {
    m3c = 0;
    float s0_1 = (float)(sub_114c910() & 65535);
    m44 = m44 & 0xfffffff0;
    m20 = s0_1;
}
}

namespace at_115dcc0 {
struct C_115dcc0 {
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
    virtual void v15(void*);
    void f_115dcc0();
    char _8[0x40];
    void* m48;
};
void C_115dcc0::f_115dcc0() {
    v15(m48);
}
}

namespace at_115dda0 {
struct C_115dda0 {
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
    virtual void v15(void*);
    void f_115dda0();
    char _8[0x40];
    unsigned long m48;
    unsigned m50;
};
void C_115dda0::f_115dda0() {
    if ((int)m50 >= 1) {
        unsigned long x20_1 = 0;
        do {
            v15(*(void**)((char*)m48 + (x20_1 << 3)));
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)m50);
    }
}
}

namespace at_115e4c0 {
struct C_115e4c0;
struct C_115e4c0_1;
struct C_115e4c0_2;
struct C_115e4c0_4;
struct C_115e4c0_3;
struct TC_115e4c0 {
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
};
struct C_115e4c0 {
    void sub_1156d50();
    void sub_1158940(void*, void*, void*, void*, void*);
    void f_115e4c0(void* x1, void* x2, C_115e4c0_1* x3, void* x4, void* x5);
    void* m0;
    char _8[0x58];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    unsigned m80;
};
struct C_115e4c0_1 {
    char _0[0x60];
    void* m60;
};
struct C_115e4c0_2 {
    C_115e4c0_3* m0;
};
struct C_115e4c0_4 {
};
struct C_115e4c0_3 {
    char _0[0x10];
    C_115e4c0_4 m10;
};
extern C_115e4c0_2 data_1c95a18;
void C_115e4c0::f_115e4c0(void* x1, void* x2, C_115e4c0_1* x3, void* x4, void* x5) {
    void* x25_1 = x3->m60;
    sub_1156d50();
    void* x8_3 = &data_1c95a18.m0->m10;
    m70 = nullptr;
    m78 = nullptr;
    m0 = x8_3;
    m60 = x25_1;
    m68 = nullptr;
    m80 = 2;
    sub_1158940(x1, x2, x3, x4, x5);
    ((TC_115e4c0*)this)->v24(x1);
}
}

namespace at_115e560 {
struct C_115e560_0 {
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
};
unsigned sub_1157e40(unsigned, void*, void*, void*, void*, void*, void*);
bool f_115e560(C_115e560_0* x0, void* x1, void* x2, void* x3, void* x4, void* x5, void* x6) {
    unsigned x0_1 = sub_1157e40((unsigned)(unsigned long)x0, x1, x2, x3, x4, x5, x6);
    if (x0_1 >> 0 & 1) {
        x0->v24(x2);
    }
    return (bool)(x0_1 & 1 & 1);
}
}

namespace at_115e5b0 {
struct C_115e5b0;
struct C_115e5b0_1;
struct C_115e5b0_2;
struct C_115e5b0_4;
struct C_115e5b0_3;
struct C_115e5b0 {
    void* f_115e5b0();
    char _0[0x60];
    void* m60;
};
struct C_115e5b0_1 {
    void sub_1156d50();
    void* m0;
    char _8[0x58];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    unsigned m80;
};
struct C_115e5b0_2 {
    C_115e5b0_3* m0;
};
struct C_115e5b0_4 {
};
struct C_115e5b0_3 {
    char _0[0x10];
    C_115e5b0_4 m10;
};
C_115e5b0_1* sub_1156cd0(unsigned);
extern C_115e5b0_2 data_1c95a18;
void* C_115e5b0::f_115e5b0() {
    void* x20_1 = m60;
    C_115e5b0_1* x0_2 = sub_1156cd0(136);
    if (x0_2) {
        x0_2->sub_1156d50();
        void* x8_3 = &data_1c95a18.m0->m10;
        x0_2->m70 = nullptr;
        x0_2->m78 = nullptr;
        x0_2->m0 = x8_3;
        x0_2->m60 = x20_1;
        x0_2->m68 = nullptr;
        x0_2->m80 = 2;
    }
    return x0_2;
}
}

namespace at_115e610 {
struct C_115e610 {
    void* sub_1158e10(void*);
    void* sub_115e800(void*, void*, unsigned);
    void f_115e610(void* x1);
    char _0[0x68];
    void* m68;
    void* m70;
    void* m78;
    unsigned m80;
};
extern char data_16bc054;
extern char data_16d6136;
extern char data_16d9501;
void C_115e610::f_115e610(void* x1) {
    if (sub_1158e10(&data_16bc054)) {
        m68 = sub_115e800(x1, &data_16bc054, 0);
        m80 = 0;
    }
    if (sub_1158e10(&data_16d6136)) {
        m70 = sub_115e800(x1, &data_16d6136, 0);
    }
    if (sub_1158e10(&data_16d9501)) {
        m78 = sub_115e800(x1, &data_16d9501, 0);
    }
}
}

namespace at_115e6c0 {
struct C_115e6c0;
struct C_115e6c0_1;
struct C_115e6c0_2;
struct C_115e6c0_3;
struct C_115e6c0 {
    void f_115e6c0(unsigned p1);
    char _0[0x50];
    C_115e6c0_1* m50;
    char _58[0x20];
    C_115e6c0_2* m78;
};
struct C_115e6c0_1 {
    char _0[0x8];
    C_115e6c0_1* m8;
    C_115e6c0_3* m10;
};
struct C_115e6c0_2 {
    void sub_114c930(unsigned);
    char _0[0x3c];
    unsigned m3c;
};
struct C_115e6c0_3 {
    void sub_115e6c0(unsigned);
};
void C_115e6c0::f_115e6c0(unsigned p1) {
    C_115e6c0_1* x19_2pa;
    C_115e6c0_2* x21_1 = m78;
    if (x21_1) {
        x21_1->sub_114c930(0);
        x21_1->m3c = 0;
    }
    if (p1 >> 0 & 1) {
        C_115e6c0_1* x20_2 = &(*(C_115e6c0_1*)((char*)this + 72));
        C_115e6c0_1* x19_2p = m50;
        C_115e6c0_1* x19_2 = x19_2p;
        if (x19_2p != x20_2) {
            do {
                x19_2->m10->sub_115e6c0(1);
                x19_2pa = x19_2->m8;
                x19_2 = x19_2pa;
            } while (x19_2pa != x20_2);
        }
    }
}
}

namespace at_115e730 {
struct C_115e730;
struct C_115e730_1;
struct C_115e730_2;
struct C_115e730 {
    void sub_115e6c0(unsigned);
    void f_115e730(C_115e730_1* x1);
    char _0[0x18];
    C_115e730_2* m18;
    char _20[0x48];
    C_115e730_1* m68;
    C_115e730_1* m70;
    char _78[0x8];
    unsigned m80;
};
struct C_115e730_1 {
    unsigned sub_114c910();
    char _0[0x20];
    float m20;
};
struct C_115e730_2 {
    char _0[0x18];
    void* m18;
};
void C_115e730::f_115e730(C_115e730_1* x1) {
    float s8_1;
    unsigned x8_7;
    if (m70 == x1 && x1->m20 == (float)(x1->sub_114c910() & 65535)) {
        goto L115e7b8;
    }
L115e754:;
    if (m68 != x1) {
        goto L115e7f0;
    }
n2:;
    s8_1 = x1->m20;
    if (s8_1 == 0.0f) {
        goto L115e7b8;
    }
n3:;
    if (s8_1 != (float)(x1->sub_114c910() & 65535) || m80 != 1) {
        goto L115e7f0;
    }
n5:;
    m80 = 2;
    goto L115e7f0;
L115e7b8:;
    x8_7 = m80;
    if (x8_7 == 0) {
        goto L115e7cc;
    }
n7:;
    if (x8_7 != 3) {
        goto L115e7f0;
    }
n8:;
    m80 = 0;
L115e7cc:;
    sub_115e6c0((m18->m18 != nullptr));
    return;
L115e7f0:;
}
}

namespace at_115e800 {
struct C_115e800;
struct C_115e800_3;
struct C_115e800_1;
struct C_115e800_2;
struct C_115e800_4;
struct C_115e800 {
    void* sub_1158e10(void*);
    void* f_115e800(void* x1, void* x2, unsigned p3);
    char _0[0x8];
    C_115e800_4* m8;
    char _10[0x10];
    void* m20;
    char _28[0x18];
    void* m40;
};
struct C_115e800_3 {
    C_115e800_4* m0;
};
struct C_115e800_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void*, void*, void*);
    void sub_115ebd0();
    void sub_115ecc0(void*, void*, void*, unsigned);
    C_115e800_3 m8;
};
struct C_115e800_2 {
    void sub_114eeb0(void*);
    char _0[0x8];
    void* m8;
    char _10[0x10];
};
struct C_115e800_4 {
    char _0[0x8];
    C_115e800_3* m8;
};
C_115e800_1* sub_1156cd0(unsigned);
void* C_115e800::f_115e800(void* x1, void* x2, unsigned p3) {
    C_115e800_1* x21_1;
    C_115e800_2 fr0;
    void* x0_1 = sub_1158e10(x2);
    if (x0_1) {
        fr0.sub_114eeb0(x0_1);
        void* x23_1 = fr0.m8;
        if (x23_1) {
            C_115e800_1* x0_4 = sub_1156cd0(112);
            x21_1 = x0_4;
            if (x0_4) {
                x21_1->sub_115ebd0();
                C_115e800_3* x8_2 = &x21_1->m8;
                C_115e800_4* x9_1 = x8_2->m0;
                x8_2->m0 = m8;
                x9_1->m8 = (C_115e800_3*)&m8;
                m8->m8 = x8_2;
                m8 = x9_1;
                x21_1->v8(x1, m40, x23_1);
            }
        } else {
            x21_1 = nullptr;
        }
        x21_1->sub_115ecc0(&fr0, this, m20, p3 & 1);
    } else {
        x21_1 = nullptr;
    }
    return x21_1;
}
}

namespace at_115ebd0 {
struct C_115ebd0;
struct C_115ebd0_1;
struct C_115ebd0 {
    void sub_115d8d0();
    void f_115ebd0();
    void* m0;
    char _8[0x40];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    unsigned m68;
};
struct C_115ebd0_1 {
    void* m0;
};
extern C_115ebd0_1 data_1c95a20;
void C_115ebd0::f_115ebd0() {
    sub_115d8d0();
    void* x8_2 = data_1c95a20.m0;
    m48 = &m48;
    m50 = &m48;
    m58 = nullptr;
    m60 = nullptr;
    m0 = ((char*)x8_2 + 16);
    m68 = 0;
}
}

namespace at_115ed70 {
struct C_115ed70_0;
struct C_115ed70_1;
struct C_115ed70_2;
struct C_115ed70_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    char _8[0x18];
    float m20;
    char _24[0x18];
    float m3c;
    unsigned m40;
    unsigned m44;
    char _48[0x10];
    C_115ed70_1* m58;
    char _60[0x8];
    unsigned m68;
};
struct C_115ed70_1 {
    char _0[0x60];
    C_115ed70_2* m60;
};
struct C_115ed70_2 {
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
    virtual void v17(unsigned, void*);
};
unsigned sub_114c910(void*);
unsigned sub_114c960(void*);
void f_115ed70(C_115ed70_0* x0, unsigned p1, float s0) {
    float s8_1;
    unsigned x0_5;
    unsigned x8_4;
    unsigned x8_5;
    s8_1 = s0;
    if (-(float)(sub_114c910(x0) & 65535) <= s8_1 && (float)(sub_114c910(x0) & 65535) >= s8_1) {
        goto L115edcc;
    }
L115edbc:;
    x0_5 = sub_114c960(x0);
    if (p1 != 0 || !(x0_5 >> 0 & 1)) {
        goto L115ee14;
    }
L115edcc:;
    x8_4 = x0->m44 & 0xfffffff0;
    x0->m40 = p1;
    x0->m44 = x8_4;
    x8_5 = x0->m68;
    x0->m3c = s8_1;
    if (s8_1 >= 0.0f) {
        goto L115ee28;
    }
n5:;
    if (!(x8_5 >> 3 & 1) || (sub_114c910(x0) & 65535) == 0) {
        goto L115ee44;
    }
n7:;
    s8_1 = (float)(sub_114c910(x0) & 65535) + s8_1;
    goto L115ee54;
L115ee14:;
    ((void (*)(unsigned long))sub_114c960)((unsigned long)x0);
    return;
L115ee28:;
    if (x8_5 >> 3 & 1 && (sub_114c910(x0) & 65535) != 0) {
        goto L115ee54;
    }
L115ee3c:;
    s8_1 = 0.0f;
    goto L115ee54;
L115ee44:;
    s8_1 = (float)(sub_114c910(x0) & 65535);
L115ee54:;
    x0->m20 = s8_1;
    x0->v4(1);
    x0->m58->m60->v17(0, x0);
}
}

namespace at_115eea0 {
struct C_115eea0_0;
struct C_115eea0_1;
struct C_115eea0_2;
struct C_115eea0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    char _8[0x18];
    float m20;
    char _24[0x18];
    float m3c;
    unsigned m40;
    unsigned m44;
    char _48[0x10];
    C_115eea0_1* m58;
    char _60[0x8];
    unsigned char m68;
};
struct C_115eea0_1 {
    char _0[0x60];
    C_115eea0_2* m60;
};
struct C_115eea0_2 {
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
    virtual void v17(unsigned, void*);
};
unsigned sub_114c910(void*);
unsigned sub_114c960(void*);
void f_115eea0(C_115eea0_0* x0, unsigned p1, float s0) {
    float s0_5;
    unsigned x0_5;
    unsigned x8_4;
    unsigned x8_5;
    if (-(float)(sub_114c910(x0) & 65535) <= s0 && (float)(sub_114c910(x0) & 65535) >= s0) {
        goto L115eefc;
    }
L115eeec:;
    x0_5 = sub_114c960(x0);
    if (p1 != 0 || !(x0_5 >> 0 & 1)) {
        goto L115ef54;
    }
L115eefc:;
    x8_4 = x0->m44 & 0xfffffff0;
    x0->m40 = p1;
    x0->m44 = x8_4;
    x8_5 = x0->m68;
    x0->m3c = s0;
    if (!(x8_5 >> 3 & 1) || (sub_114c910(x0) & 65535) == 0) {
        goto L115ef78;
    }
n6:;
    if (s0 >= 0.0f) {
        goto L115ef68;
    }
n7:;
    s0_5 = (float)(sub_114c910(x0) & 65535) + s0;
    if (!(x0->m20 > s0_5)) {
        goto L115ef78;
    }
n8:;
    x0->m20 = s0_5;
    goto L115ef78;
L115ef54:;
    ((void (*)(unsigned long))sub_114c960)((unsigned long)x0);
    return;
L115ef68:;
    if (!(x0->m20 < s0)) {
        goto L115ef78;
    }
n9:;
    x0->m20 = s0;
L115ef78:;
    x0->v4(1);
    x0->m58->m60->v17(1, x0);
}
}

namespace at_115efc0 {
struct C_115efc0 {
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
    virtual void v25(void*, float, V4);
    void f_115efc0(void* x1, float s0, V4 q1);
    char _8[0x18];
    float m20;
};
void C_115efc0::f_115efc0(void* x1, float s0, V4 q1) {
    m20 = s0;
    v25(x1, vGet(q1, 0), q1);
}
}

namespace at_115f070 {
struct C_115f070;
struct C_115f070_1;
struct C_115f070_2;
struct C_115f070 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    void sub_115dab0(float);
    void f_115f070(float s0);
    char _8[0x50];
    C_115f070_1* m58;
};
struct C_115f070_1 {
    char _0[0x60];
    C_115f070_2* m60;
};
struct C_115f070_2 {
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
    virtual void v17(unsigned, void*);
};
void C_115f070::f_115f070(float s0) {
    sub_115dab0(s0);
    v4(1);
    m58->m60->v17(2, this);
}
}

namespace at_115f0c0 {
struct C_115f0c0;
struct C_115f0c0_1;
struct C_115f0c0_2;
struct C_115f0c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    void sub_115dad0();
    void f_115f0c0();
    char _8[0x50];
    C_115f0c0_1* m58;
};
struct C_115f0c0_1 {
    char _0[0x60];
    C_115f0c0_2* m60;
};
struct C_115f0c0_2 {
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
    virtual void v17(unsigned, void*);
};
void C_115f0c0::f_115f0c0() {
    sub_115dad0();
    v4(1);
    m58->m60->v17(3, this);
}
}

namespace at_115f110 {
struct C_115f110;
struct C_115f110_1;
struct C_115f110_2;
struct C_115f110 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    void sub_115daf0();
    void f_115f110();
    char _8[0x50];
    C_115f110_1* m58;
};
struct C_115f110_1 {
    char _0[0x60];
    C_115f110_2* m60;
};
struct C_115f110_2 {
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
    virtual void v17(unsigned, void*);
};
void C_115f110::f_115f110() {
    sub_115daf0();
    v4(1);
    m58->m60->v17(4, this);
}
}

namespace at_115f160 {
struct C_115f160;
struct C_115f160_1;
struct C_115f160_2;
struct C_115f160 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(unsigned);
    void sub_115db10();
    void f_115f160();
    char _8[0x50];
    C_115f160_1* m58;
};
struct C_115f160_1 {
    char _0[0x60];
    C_115f160_2* m60;
};
struct C_115f160_2 {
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
    virtual void v17(unsigned, void*);
};
void C_115f160::f_115f160() {
    sub_115db10();
    v4(1);
    m58->m60->v17(5, this);
}
}

namespace at_115f4e0 {
struct C_115f4e0;
struct C_115f4e0_1;
struct C_115f4e0 {
    unsigned long f_115f4e0();
    char _0[0x60];
    C_115f4e0_1* m60;
};
struct C_115f4e0_1 {
    char _0[0xc];
    unsigned mc;
};
unsigned long C_115f4e0::f_115f4e0() {
    C_115f4e0_1* x8_1 = m60;
    if (x8_1) {
        return (unsigned long)((unsigned long)((char*)x8_1 + (unsigned long)x8_1->mc));
    }
    return 0;
}
}

namespace at_115f510 {
struct C_115f510;
struct C_115f510_1;
struct C_115f510 {
    void f_115f510(C_115f510_1* x1);
    char _0[0x60];
    void* m60;
};
struct C_115f510_1 {
    char _0[0x10];
    void* m10;
};
void C_115f510::f_115f510(C_115f510_1* x1) {
    m60 = x1->m10;
}
}

}
// family 0x1150500 _ZN3per10at_11505009C_11505009f_1150500Ev
// family 0x1150590 _ZN3per10at_11505909C_11505909f_1150590Ev
// family 0x1150610 _ZN3per10at_11506109C_11506109f_1150610Ev
// family 0x1150690 _ZN3per10at_11506909C_11506909f_1150690EPv
// family 0x11508a0 _ZN3per10at_11508a09C_11508a09f_11508a0Ev
// family 0x11508b0 _ZN3per10at_11508b09C_11508b09f_11508b0EPvS2_S2_
// family 0x11508d0 _ZN3per10at_11508d09C_11508d09f_11508d0EjPvS2_
// family 0x1150a60 _ZN3per10at_1150a609C_1150a609f_1150a60EPvS2_
// family 0x1150b00 _ZN3per10at_1150b009C_1150b009f_1150b00EPvS2_
// family 0x1150b10 _ZN3per10at_1150b109C_1150b109f_1150b10EPvS2_
// family 0x1150bc0 _ZN3per10at_1150bc09C_1150bc09f_1150bc0EPvS2_
// family 0x1150c60 _ZN3per10at_1150c609C_1150c609f_1150c60EPvjS2_S2_
// family 0x1150d20 _ZN3per10at_1150d209C_1150d209f_1150d20EPvS2_
// family 0x1150de0 _ZN3per10at_1150de09C_1150de09f_1150de0EPv
// family 0x1150eb0 _ZN3per10at_1150eb09C_1150eb09f_1150eb0EPvS2_S2_
// family 0x1150ec0 _ZN3per10at_1150ec09C_1150ec09f_1150ec0EjPv
// family 0x1150ee0 _ZN3per10at_1150ee09C_1150ee09f_1150ee0EjPv
// family 0x11511e0 _ZN3per10at_11511e09C_11511e09f_11511e0Ev
// family 0x1151770 _ZN3per10at_11517709C_11517709f_1151770Ev
// family 0x11518e0 _ZN3per10at_11518e09C_11518e09f_11518e0Ev
// family 0x1151b10 _ZN3per10at_1151b109C_1151b109f_1151b10Et
// family 0x1151b30 _ZN3per10at_1151b309C_1151b309f_1151b30Ej
// family 0x1151b50 _ZN3per10at_1151b509C_1151b509f_1151b50EPNS0_11C_1151b50_1EPNS0_11C_1151b50_2EPNS0_11C_1151b50_3E
// family 0x1151b80 _ZN3per10at_1151b809C_1151b809f_1151b80EPvS2_S2_S2_S2_
// family 0x1151b90 _ZN3per10at_1151b909C_1151b909f_1151b90EPNS0_11C_1151b90_4EPNS0_11C_1151b90_5EPNS0_11C_1151b90_6Ejmff
// family 0x1151d70 _ZN3per10at_1151d709f_1151d70EPvPNS0_11C_1151d70_0EPNS0_11C_1151d70_1E
// family 0x1151de0 _ZN3per10at_1151de09C_1151de09f_1151de0EPNS0_11C_1151de0_1E
// family 0x1151f90 _ZN3per10at_1151f909C_1151f909f_1151f90EPv
// family 0x1151fc0 _ZN3per10at_1151fc09C_1151fc09f_1151fc0Ev
// family 0x1151fd0 _ZN3per10at_1151fd09C_1151fd09f_1151fd0Ej
// family 0x1152020 _ZN3per10at_11520209C_11520209f_1152020Ev
// family 0x1152060 _ZN3per10at_11520609C_11520609f_1152060Ej
// family 0x1152080 _ZN3per10at_11520809C_11520809f_1152080EPvjj
// family 0x1152090 _ZN3per10at_11520909C_11520909f_1152090EPNS0_11C_1152090_1E
// family 0x11520e0 _ZN3per10at_11520e09C_11520e09f_11520e0EPv
// family 0x1152100 _ZN3per10at_11521009C_11521009f_1152100EPvj
// family 0x1152140 _ZN3per10at_11521409C_11521409f_1152140EPNS0_11C_1152140_1E
// family 0x11521d0 _ZN3per10at_11521d09C_11521d09f_11521d0EPNS0_11C_11521d0_1E
// family 0x11524a0 _ZN3per10at_11524a09f_11524a0EPNS0_11C_11524a0_1EPvS3_
// family 0x11532c0 _ZN3per10at_11532c09f_11532c0Emj
// family 0x1153670 _ZN3per10at_11536709f_1153670EPNS0_11C_1153670_0EPNS0_11C_1153670_1E
// family 0x1153690 _ZN3per10at_11536909C_11536909f_1153690Ev
// family 0x11540a0 _ZN3per10at_11540a09C_11540a09f_11540a0EPvS2_
// family 0x1154120 _ZN3per10at_11541209C_11541209f_1154120Ejjjj
// family 0x1154140 _ZN3per10at_11541409C_11541409f_1154140Ej
// family 0x11545e0 _ZN3per10at_11545e09C_11545e09f_11545e0Ej
// family 0x1154600 _ZN3per10at_11546009C_11546009f_1154600Ej
// family 0x1154b70 _ZN3per10at_1154b709C_1154b709f_1154b70Ev
// family 0x115a450 _ZN3per10at_115a4509f_115a450EPNS0_11C_115a450_5EPvS3_S3_PNS0_11C_115a450_6ES3_
// family 0x115d3f0 _ZN3per10at_115d3f09C_115d3f09f_115d3f0Ev
// family 0x115d430 _ZN3per10at_115d4309C_115d4309f_115d430Ev
// family 0x115d4a0 _ZN3per10at_115d4a09C_115d4a09f_115d4a0Ev
// family 0x115d510 _ZN3per10at_115d5109C_115d5109f_115d510Ev
// family 0x115d540 _ZN3per10at_115d5409f_115d540EPvPNS0_11C_115d540_0E
// family 0x115d550 _ZN3per10at_115d5509C_115d5509f_115d550Ev
// family 0x115d630 _ZN3per10at_115d6309C_115d6309f_115d630Ev
// family 0x115d790 _ZN3per10at_115d7909C_115d7909f_115d790Ev
// family 0x115d830 _ZN3per10at_115d8309C_115d8309f_115d830Ev
// family 0x115d860 _ZN3per10at_115d8609f_115d860EPvPNS0_11C_115d860_0E
// family 0x115d870 _ZN3per10at_115d8709C_115d8709f_115d870EPNS0_11C_115d870_1EPv
// family 0x115da20 _ZN3per10at_115da209f_115da20EPNS0_11C_115da20_0Ejf
// family 0x115dab0 _ZN3per10at_115dab09C_115dab09f_115dab0Ef
// family 0x115dad0 _ZN3per10at_115dad09C_115dad09f_115dad0Ev
// family 0x115daf0 _ZN3per10at_115daf09C_115daf09f_115daf0Ev
// family 0x115db10 _ZN3per10at_115db109C_115db109f_115db10Ev
// family 0x115dcc0 _ZN3per10at_115dcc09C_115dcc09f_115dcc0Ev
// family 0x115dda0 _ZN3per10at_115dda09C_115dda09f_115dda0Ev
// family 0x115e4c0 _ZN3per10at_115e4c09C_115e4c09f_115e4c0EPvS2_PNS0_11C_115e4c0_1ES2_S2_
// family 0x115e560 _ZN3per10at_115e5609f_115e560EPNS0_11C_115e560_0EPvS3_S3_S3_S3_S3_
// family 0x115e5b0 _ZN3per10at_115e5b09C_115e5b09f_115e5b0Ev
// family 0x115e610 _ZN3per10at_115e6109C_115e6109f_115e610EPv
// family 0x115e6c0 _ZN3per10at_115e6c09C_115e6c09f_115e6c0Ej
// family 0x115e730 _ZN3per10at_115e7309C_115e7309f_115e730EPNS0_11C_115e730_1E
// family 0x115e800 _ZN3per10at_115e8009C_115e8009f_115e800EPvS2_j
// family 0x115ebd0 _ZN3per10at_115ebd09C_115ebd09f_115ebd0Ev
// family 0x115ed70 _ZN3per10at_115ed709f_115ed70EPNS0_11C_115ed70_0Ejf
// family 0x115eea0 _ZN3per10at_115eea09f_115eea0EPNS0_11C_115eea0_0Ejf
// family 0x115efc0 _ZN3per10at_115efc09C_115efc09f_115efc0EPvfDv4_f
// family 0x115f070 _ZN3per10at_115f0709C_115f0709f_115f070Ef
// family 0x115f0c0 _ZN3per10at_115f0c09C_115f0c09f_115f0c0Ev
// family 0x115f110 _ZN3per10at_115f1109C_115f1109f_115f110Ev
// family 0x115f160 _ZN3per10at_115f1609C_115f1609f_115f160Ev
// family 0x115f4e0 _ZN3per10at_115f4e09C_115f4e09f_115f4e0Ev
// family 0x115f510 _ZN3per10at_115f5109C_115f5109f_115f510EPNS0_11C_115f510_1E
