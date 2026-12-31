// level: O3 no-exceptions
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
namespace at_1163e20 {
struct C_1163e20;
struct C_1163e20_1;
struct C_1163e20_2;
struct C_1163e20_3;
struct C_1163e20_4;
struct C_1163e20_5;
struct C_1163e20_6;
struct C_1163e20_7;
struct C_1163e20_8;
struct C_1163e20 {
    void f_1163e20(C_1163e20_5* x1, C_1163e20_6* x2);
    char _0[0x14];
    unsigned m14;
    unsigned long m18;
    C_1163e20_2* m20;
    char _28[0x20];
    unsigned char m48;
    char _49[0x1];
    unsigned short m4a;
};
struct C_1163e20_1 {
    void* m0;
};
struct C_1163e20_2 {
    C_1163e20_7* sub_1154670(unsigned);
    unsigned sub_1154b70();
    char _0[0x30];
    unsigned long m30;
};
struct C_1163e20_3 {
    C_1163e20_8* sub_1154120(unsigned, unsigned, unsigned, unsigned);
};
struct C_1163e20_4 {
    unsigned short m0;
    char _2[0x6];
    void* m8;
};
struct C_1163e20_5 {
    void* sub_1152220();
    void* sub_1152230();
    char _0[0xb8];
    C_1163e20_3* mb8;
};
struct C_1163e20_6 {
    void sub_113fdc0(unsigned, unsigned, void*, void*);
};
struct C_1163e20_7 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
struct C_1163e20_8 {
    void* m0;
};
extern char data_16ca670;
void C_1163e20::f_1163e20(C_1163e20_5* x1, C_1163e20_6* x2) {
    C_1163e20_1 frh;
    unsigned x8_1 = m14;
    unsigned t1 = x8_1;
    unsigned x9_1 = t1 & 3;
    if ((t1 & 3) != 0) {
        unsigned x10_2 = (unsigned)((int)(m48 << 28) >> 28);
        unsigned x9_2 = ((int)x9_1 > (int)x10_2 ? x10_2 : x9_1);
        if ((int)x9_2 >= 1) {
            unsigned long x24_1 = 0;
            do {
                unsigned long x26_1 = m18;
                C_1163e20_2* x0_1 = m20;
                unsigned x22_1 = m4a;
                unsigned long x27_1 = x0_1->m30;
                unsigned long x8_2 = x0_1->sub_1154b70() * x22_1;
                C_1163e20_3* x0_3 = x1->mb8;
                C_1163e20_4* x26_2 = (C_1163e20_4*)((char*)x26_1 + x24_1 * 16);
                unsigned x22_2 = *(unsigned*)((char*)((char*)x27_1 + ((long)(int)x8_2 << 2)) + (x24_1 << 2));
                unsigned x8_4 = x26_2->m0;
                void* x8_5 = x0_3->sub_1154120(x8_4 & 3, x8_4 >> 2 & 3, x8_4 >> 4 & 7, x8_4 >> 7 & 1)->m0;
                frh.m0 = x8_5;
                x2->sub_113fdc0(x22_2, 4, ((char*)x26_2->m8 + 8), &frh);
                x24_1 = x24_1 + 1;
            } while ((long)x24_1 < (long)(int)x9_2);
            x8_1 = m14;
        }
    }
    if (x8_1 >> 17 & 1) {
        unsigned x0_8 = m20->sub_1154670(m4a)->sub_1145cc0(4, 2, &data_16ca670);
        if (!(x0_8 >> 31 & 1)) {
            void* x3_5 = x1->sub_1152220();
            x2->sub_113fdc0(x0_8, 4, x3_5, x1->sub_1152230());
        }
    }
}
}

namespace at_1164570 {
struct C_1164570;
struct C_1164570_1;
struct C_1164570_2;
struct C_1164570_3;
struct C_1164570_4;
struct C_1164570_5;
struct C_1164570_6;
struct C_1164570_7;
struct C_1164570 {
    void sub_1164690(void*);
    void f_1164570(C_1164570_5* x1, void* x2, unsigned p3, C_1164570_6* x4);
    char _0[0x14];
    unsigned m14;
    unsigned long m18;
    char _20[0x14];
    unsigned m34;
};
struct C_1164570_1 {
    void sub_1164840(void*, void*);
    void sub_11649f0(void*, void*, unsigned);
};
struct C_1164570_2 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
struct C_1164570_3 {
    unsigned short m0;
    unsigned short m2;
    char _4[0x4];
};
struct C_1164570_4 {
    char _0[0x1f0];
    float m1f0;
    float m1f4;
};
struct C_1164570_5 {
    char _0[0xc8];
    C_1164570_7* mc8;
};
struct C_1164570_6 {
    unsigned m0;
    unsigned m4;
};
struct C_1164570_7 {
    char _0[0x38];
    unsigned long m38;
};
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void lib_placedv_4(void*, void*) __asm__("placedv:4");
void C_1164570::f_1164570(C_1164570_5* x1, void* x2, unsigned p3, C_1164570_6* x4) {
    C_1164570_1* undef;
    C_1164570_2* x20_1;
    C_1164570_3 fr8;
    unsigned long x8_2 = x1->mc8->m38;
    if (x8_2 != 0) {
        x20_1 = (C_1164570_2*)(unsigned long)((char*)x8_2 + (unsigned long)m34);
    } else {
        x20_1 = nullptr;
    }
    (unsigned long)__builtin_memset(x20_1, 0, 544);
    x20_1->m0 = 0;
    x20_1->m4 = x4->m0;
    x20_1->m8 = x4->m4;
    sub_1164690(x20_1);
    undef->sub_1164840(x20_1, x1);
    undef->sub_11649f0(x20_1, x2, p3);
    unsigned x8_5 = m14;
    unsigned long x22_2 = 0;
    while (x22_2 < (unsigned long)(x8_5 & 3)) {
        void* x0_3 = *(void**)((char*)((char*)m18 + x22_2 * 16) + 8);
        if (x0_3) {
            put<4>(&fr8, x0_3);
            C_1164570_4* x8_8 = (C_1164570_4*)((unsigned long)x20_1 + x22_2 * 16);
            x8_8->m1f0 = (float)fr8.m0;
            x8_8->m1f4 = (float)fr8.m2;
            x8_5 = m14;
        }
        x22_2 = x22_2 + 1;
    }
}
}

namespace at_116d500 {
struct C_116d500 {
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
    virtual void v10(unsigned);
    void* f_116d500(unsigned p1);
    char _8[0xd0];
    void* md8;
};
void* C_116d500::f_116d500(unsigned p1) {
    v10(p1);
    if (p1 != 0) {
        return nullptr;
    }
    return md8;
}
}

}
// family 0x1163e20 _ZN3per10at_1163e209C_1163e209f_1163e20EPNS0_11C_1163e20_5EPNS0_11C_1163e20_6E
// family 0x1164570 _ZN3per10at_11645709C_11645709f_1164570EPNS0_11C_1164570_5EPvjPNS0_11C_1164570_6E
// family 0x116d500 _ZN3per10at_116d5009C_116d5009f_116d500Ej
