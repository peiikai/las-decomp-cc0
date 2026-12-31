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
#define IMPORT __attribute__((visibility("default")))
namespace nn { namespace os { struct MutexType; }}
namespace nn { namespace os {
IMPORT void InitializeMutex(nn::os::MutexType*, bool, int) noexcept;
IMPORT void UnlockMutex(nn::os::MutexType*) noexcept;
}}
namespace nn { namespace util {
extern IMPORT char FloatPi;
}}

namespace per {
namespace at_1190390 {
struct C_1190390 {
    void f_1190390();
    char _0[0x830];
    void* m830;
    unsigned m838;
};
void C_1190390::f_1190390() {
    (unsigned long)__builtin_memset(this, 0, 1728);
    m830 = nullptr;
    m838 = 0;
}
}

namespace at_11903c0 {
struct C_11903c0_0;
struct C_11903c0_1;
struct C_11903c0_2;
struct C_11903c0_0 {
    char _0[0x708];
    void* m708;
    char _710[0x8];
    C_11903c0_1* m718;
    void* m720;
};
struct C_11903c0_1 {
    void* sub_1190f40(void*, void*, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
    char _0[0x1c8];
    void* m1c8;
};
struct C_11903c0_2 {
    char _0[0x700];
    C_11903c0_1* m700;
};
unsigned long f_11903c0(C_11903c0_2* x0, unsigned p1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    C_11903c0_0* x19_1 = (C_11903c0_0*)((unsigned long)x0 + ((long)(int)p1 << 5));
    C_11903c0_1* x0_1 = x0->m700;
    x19_1->m720 = x2;
    x19_1->m718 = x0_1;
    x19_1->m708 = x0_1->sub_1190f40(x2, x0_1->m1c8, x3, x4, x5, x6, x7, s0, s1, s2, s3, s4, s5, s6, s7);
    return 1;
}
}

namespace at_1190410 {
struct C_1190410_1;
struct C_1190410;
struct C_1190410_1 {
    void sub_11afca0(void*, unsigned, void*, void*, void*, void*, void*, float, float, float, float, float, float, float, float);
};
struct C_1190410 {
    void f_1190410(unsigned p1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7);
    char _0[0x700];
    void* m700;
    char _708[0xa0];
    C_1190410_1 m7a8;
};
void C_1190410::f_1190410(unsigned p1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, float s0, float s1, float s2, float s3, float s4, float s5, float s6, float s7) {
    m7a8.sub_11afca0(m700, p1, x2, x4, x5, x6, x7, s0, s1, s2, s3, s4, s5, s6, s7);
}
}

namespace at_1190990 {
struct C_1190990_9;
struct C_1190990;
struct C_1190990_1;
struct C_1190990_2;
struct C_1190990_3;
struct C_1190990_4;
struct C_1190990_5;
struct C_1190990_6;
struct C_1190990_7;
struct C_1190990_8;
struct C_1190990_9 {
    void sub_11afe00();
};
struct C_1190990 {
    void sub_1187810();
    void f_1190990(void* x1, unsigned p2);
    char _0[0x98];
    void* m98;
    char _a0[0x188];
    C_1190990_2* m228;
    char _230[0x4b0];
    void* m6e0;
    char _6e8[0x8];
    C_1190990_3* m6f0;
    char _6f8[0x10];
    void* m708;
    char _710[0x8];
    C_1190990_4* m718;
    char _720[0x8];
    void* m728;
    char _730[0x8];
    C_1190990_5* m738;
    char _740[0x8];
    void* m748;
    char _750[0x8];
    C_1190990_6* m758;
    char _760[0x8];
    void* m768;
    char _770[0x8];
    C_1190990_7* m778;
    char _780[0x8];
    void* m788;
    char _790[0x8];
    C_1190990_8* m798;
    char _7a0[0x8];
    C_1190990_9 m7a8;
    char _7a9[0x8f];
    unsigned m838;
};
struct C_1190990_1 {
    void sub_11879b0();
    C_1190990* m0;
};
struct C_1190990_2 {
    void sub_1193e00(unsigned);
};
struct C_1190990_3 {
    void sub_1191140(void*, unsigned);
};
struct C_1190990_4 {
    void sub_1191140(void*, unsigned);
};
struct C_1190990_5 {
    void sub_1191140(void*, unsigned);
};
struct C_1190990_6 {
    void sub_1191140(void*, unsigned);
};
struct C_1190990_7 {
    void sub_1191140(void*, unsigned);
};
struct C_1190990_8 {
    void sub_1191140(void*, unsigned);
};
void C_1190990::f_1190990(void* x1, unsigned p2) {
    C_1190990_1 frh;
    m98 = nullptr;
    if ((unsigned long)p2 >> 0 & 1) {
        sub_1187810();
        frh.m0 = this;
        frh.sub_11879b0();
    }
    C_1190990_2* x0_3 = m228;
    if (x0_3) {
        m838 = m838 - 1;
        x0_3->sub_1193e00(1);
        m228 = nullptr;
    }
    void* x1_2 = m6e0;
    if (x1_2) {
        m6f0->sub_1191140(x1_2, 0);
        m6e0 = nullptr;
    }
    void* x1_3 = m708;
    if (x1_3) {
        m718->sub_1191140(x1_3, 0);
        m708 = nullptr;
    }
    void* x1_4 = m728;
    if (x1_4) {
        m738->sub_1191140(x1_4, 0);
        m728 = nullptr;
    }
    void* x1_5 = m748;
    if (x1_5) {
        m758->sub_1191140(x1_5, 0);
        m748 = nullptr;
    }
    void* x1_6 = m768;
    if (x1_6) {
        m778->sub_1191140(x1_6, 0);
        m768 = nullptr;
    }
    void* x1_7 = m788;
    if (x1_7) {
        m798->sub_1191140(x1_7, 0);
        m788 = nullptr;
    }
    m7a8.sub_11afe00();
}
}

namespace at_1190b00 {
struct C_1190b00_0;
struct C_1190b00_1;
struct C_1190b00_2;
struct C_1190b00_0 {
    char _0[0x20];
    C_1190b00_2* m20;
};
struct C_1190b00_1 {
    char _0[0x9];
    unsigned char m9;
    unsigned char ma;
    char _b[0x25];
    unsigned m30;
    char _34[0x44];
    C_1190b00_0* m78;
    char _80[0x40];
    void* mc0;
};
struct C_1190b00_2 {
    char _0[0x36];
    unsigned char m36;
};
unsigned f_1190b00(C_1190b00_1* x0, unsigned p1) {
    unsigned long x1;
    C_1190b00_0* x8_3;
    unsigned x8_7;
    unsigned long x8_8;
    unsigned x9_2;
    x1 = p1;
    if ((unsigned)x1 == 2) {
        goto L1190b18;
    }
n1:;
    if ((unsigned)x1 == 1) {
        goto L1190b28;
    }
n2:;
    return 0;
L1190b18:;
    if (x0->m9 == 0 && x0->ma == 0) {
        goto L1190b70;
    }
L1190b28:;
    x8_3 = x0->m78;
    *(unsigned short*)((char*)x0 + 9) = 0;
    x9_2 = x0->m30 + 1;
    x8_7 = (x8_3->m20->m36 != 0 ? 3 : 2);
    x8_8 = x9_2 - (unsigned)((int)x9_2 / (int)x8_7) * x8_7;
    x0->m30 = (unsigned)x8_8;
    x0->mc0 = (void*)((unsigned long)((char*)x0 + (unsigned long)(unsigned)x8_8 * 88) + 200);
    return 1;
L1190b70:;
    return 0;
}
}

namespace at_11912e0 {
struct C_11912e0_3;
struct C_11912e0_2;
struct C_11912e0;
struct C_11912e0_1;
struct C_11912e0_5;
struct C_11912e0_4;
struct C_11912e0_3 {
    void sub_11405b0();
};
struct C_11912e0_2 {
    void sub_113e400();
};
struct C_11912e0 {
    void f_11912e0();
    void* m0;
    C_11912e0_2 m8;
    char _9[0x47];
    C_11912e0_3 m50;
};
struct C_11912e0_1 {
    C_11912e0_4* m0;
};
struct C_11912e0_5 {
};
struct C_11912e0_4 {
    char _0[0x10];
    C_11912e0_5 m10;
};
extern C_11912e0_1 data_1c95b98;
void C_11912e0::f_11912e0() {
    m0 = &data_1c95b98.m0->m10;
    m50.sub_11405b0();
    m8.sub_113e400();
}
}

namespace at_1191320 {
struct C_1191320_3;
struct C_1191320_2;
struct C_1191320;
struct C_1191320_1;
struct C_1191320_5;
struct C_1191320_4;
struct C_1191320_3 {
    void sub_11405b0();
};
struct C_1191320_2 {
    void sub_113e400();
};
struct C_1191320 {
    void f_1191320();
    void* m0;
    C_1191320_2 m8;
    char _9[0x47];
    C_1191320_3 m50;
};
struct C_1191320_1 {
    C_1191320_4* m0;
};
struct C_1191320_5 {
};
struct C_1191320_4 {
    char _0[0x10];
    C_1191320_5 m10;
};
extern C_1191320_1 data_1c95b98;
void C_1191320::f_1191320() {
    m0 = &data_1c95b98.m0->m10;
    m50.sub_11405b0();
    m8.sub_113e400();
    ::operator delete(this);
}
}

namespace at_1193c90 {
struct C_1193c90_0;
struct C_1193c90_1;
struct C_1193c90_0 {
    C_1193c90_1* m0;
};
struct C_1193c90_1 {
    void* m0;
};
extern C_1193c90_0 data_1c95bb0;
void f_1193c90(void* x0) {
    data_1c95bb0.m0->m0 = x0;
}
}

namespace at_1193cd0 {
struct C_1193cd0_0;
struct C_1193cd0_1;
struct C_1193cd0_0 {
    C_1193cd0_1* m0;
};
struct C_1193cd0_1 {
    void* m0;
};
extern C_1193cd0_0 data_1c95bb0;
void* f_1193cd0() {
    return data_1c95bb0.m0->m0;
}
}

namespace at_1193ce0 {
struct C_1193ce0_0;
struct C_1193ce0_1;
struct C_1193ce0_2;
struct C_1193ce0_0 {
    C_1193ce0_2* m0;
};
struct C_1193ce0_1 {
    unsigned long m0;
};
struct C_1193ce0_2 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(unsigned long, void*);
};
extern __attribute__((visibility("default"))) C_1193ce0_0 slot_1c95bb0;
extern __attribute__((visibility("default"))) C_1193ce0_1 slot_1c95bb8;
void* f_1193ce0(void* x0, void* x1) {
    unsigned long x19_1 = (unsigned long)((unsigned long)((char*)x0 + 31) & 0xffffffffffffffe0ul);
    void* x0_2 = slot_1c95bb0.m0->v2(x19_1, x1);
    slot_1c95bb8.m0 = slot_1c95bb8.m0 + x19_1;
    return x0_2;
}
}

namespace at_1193d40 {
struct C_1193d40_0;
struct C_1193d40_1;
struct C_1193d40_2;
struct C_1193d40_0 {
    C_1193d40_1* m0;
};
struct C_1193d40_1 {
    C_1193d40_2* m0;
};
struct C_1193d40_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
extern C_1193d40_0 data_1c95bb0;
void f_1193d40(void* x0) {
    data_1c95bb0.m0->m0->v3(x0);
}
}

namespace at_1193d60 {
struct C_1193d60_0;
struct C_1193d60_1;
struct C_1193d60_0 {
    C_1193d60_1* m0;
};
struct C_1193d60_1 {
    void* m0;
};
extern C_1193d60_0 data_1c95bb8;
void* f_1193d60() {
    return data_1c95bb8.m0->m0;
}
}

namespace at_1193d70 {
struct C_1193d70_0;
struct C_1193d70_1;
struct C_1193d70_0 {
    C_1193d70_1* m0;
};
struct C_1193d70_1 {
    void* m0;
};
extern C_1193d70_0 data_1c95bc0;
void f_1193d70(void* x0) {
    data_1c95bc0.m0->m0 = x0;
}
}

namespace at_1193d80 {
struct C_1193d80_0;
struct C_1193d80_1;
struct C_1193d80_0 {
    C_1193d80_1* m0;
};
struct C_1193d80_1 {
    void* m0;
};
extern C_1193d80_0 data_1c95bc0;
void* f_1193d80() {
    return data_1c95bc0.m0->m0;
}
}

namespace at_1193e00 {
struct C_1193e00_0;
struct C_1193e00_1;
struct C_1193e00_2;
struct C_1193e00_3;
struct C_1193e00_0 {
    C_1193e00_3* m0;
};
struct C_1193e00_1 {
    int m0;
};
struct C_1193e00_2 {
    unsigned long m0;
};
struct C_1193e00_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(void*, unsigned long) noexcept __asm__("_ZN2nn2os9LockMutexEPNS0_9MutexTypeE");
extern __attribute__((visibility("default"))) C_1193e00_0 slot_1c95bc0;
extern __attribute__((visibility("default"))) char slot_1c95bc8;
extern __attribute__((visibility("default"))) C_1193e00_1 slot_1c95bd0;
extern __attribute__((visibility("default"))) C_1193e00_2 slot_1c95bd8;
void f_1193e00(void* x0, unsigned long p1) {
    if (p1 >> 0 & 1) {
        slot_1c95bc0.m0->v3(x0);
        return;
    }
    lib__ZN2nn2os9LockMutexEPNS0_9MutexTypeE(&slot_1c95bc8, p1);
    unsigned long x9_1 = (long)slot_1c95bd0.m0;
    *(void**)((char*)slot_1c95bd8.m0 + (x9_1 << 3)) = x0;
    slot_1c95bd0.m0 = (unsigned)x9_1 + 1;
    nn::os::UnlockMutex((nn::os::MutexType*)&slot_1c95bc8);
}
}

namespace at_1193f10 {
struct C_1193f10_0;
struct C_1193f10_1;
struct C_1193f10_2;
struct C_1193f10_3;
struct C_1193f10_4;
struct C_1193f10_5;
struct C_1193f10_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_1193f10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(unsigned long);
};
struct C_1193f10_2 {
    C_1193f10_1* m0;
};
struct C_1193f10_3 {
    C_1193f10_0* m0;
};
struct C_1193f10_4 {
    unsigned m0;
};
struct C_1193f10_5 {
    unsigned long m0;
};
extern __attribute__((visibility("default"))) C_1193f10_2 slot_1c95bb0;
extern __attribute__((visibility("default"))) C_1193f10_3 slot_1c95bc0;
extern __attribute__((visibility("default"))) C_1193f10_4 slot_1c95bd0;
extern __attribute__((visibility("default"))) C_1193f10_5 slot_1c95bd8;
void f_1193f10() {
    if ((int)slot_1c95bd0.m0 >= 1) {
        unsigned long x20_1 = 0;
        do {
            C_1193f10_0* x0_1 = slot_1c95bc0.m0;
            unsigned long x23_1 = x20_1 << 3;
            void* x1_1 = *(void**)((char*)slot_1c95bd8.m0 + x23_1);
            x0_1->v3(x1_1);
            *(void**)((char*)slot_1c95bd8.m0 + x23_1) = nullptr;
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)slot_1c95bd0.m0);
    }
    C_1193f10_1* x0_2 = slot_1c95bb0.m0;
    unsigned long x1_2 = slot_1c95bd8.m0;
    x0_2->v3(x1_2);
    slot_1c95bd8.m0 = 0;
    slot_1c95bd0.m0 = 0;
}
}

namespace at_1193fc0 {
struct C_1193fc0_0;
struct C_1193fc0_1;
struct C_1193fc0_2;
struct C_1193fc0_3;
struct C_1193fc0_0 {
    C_1193fc0_3* m0;
};
struct C_1193fc0_1 {
    unsigned m0;
};
struct C_1193fc0_2 {
    unsigned long m0;
};
struct C_1193fc0_3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
extern __attribute__((visibility("default"))) C_1193fc0_0 slot_1c95bc0;
extern __attribute__((visibility("default"))) C_1193fc0_1 slot_1c95bd0;
extern __attribute__((visibility("default"))) C_1193fc0_2 slot_1c95bd8;
void f_1193fc0() {
    if ((int)slot_1c95bd0.m0 >= 1) {
        unsigned long x20_1 = 0;
        do {
            unsigned long x23_1 = x20_1 << 3;
            slot_1c95bc0.m0->v3(*(void**)((char*)slot_1c95bd8.m0 + x23_1));
            *(void**)((char*)slot_1c95bd8.m0 + x23_1) = nullptr;
            x20_1 = x20_1 + 1;
        } while ((long)x20_1 < (long)(int)slot_1c95bd0.m0);
    }
    slot_1c95bd0.m0 = 0;
}
}

namespace at_1194050 {
struct C_1194050_0;
struct C_1194050_1;
struct C_1194050_0 {
    C_1194050_1* m0;
};
struct C_1194050_1 {
    unsigned char m0;
};
extern C_1194050_0 data_1c95be8;
void f_1194050(unsigned p0) {
    data_1c95be8.m0->m0 = p0 & 1;
}
}

namespace at_11943a0 {
struct C_11943a0_0 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) char slot_1c95bc8;
extern __attribute__((visibility("default"))) C_11943a0_0 slot_1c95bf0;
void f_11943a0() {
    nn::os::InitializeMutex((nn::os::MutexType*)&slot_1c95bc8, 0, 0);
    slot_1c95bf0.sub_00001c0(&slot_1c95bc8, &data_1b50000);
}
}

namespace at_1198b70 {
struct C_1198b70_0 {
    float m0;
};
extern C_1198b70_0 data_1cd8708;
void f_1198b70() {
    float s0_1 = *(float*)&nn::util::FloatPi;
    data_1cd8708.m0 = s0_1 + s0_1;
}
}

namespace at_11993c0 {
struct C_11993c0_0;
struct C_11993c0_1;
struct C_11993c0_0 {
    unsigned m0;
    char _4[0x4];
    void* m8;
};
struct C_11993c0_1 {
    void sub_11993f0(void*, void*);
};
extern char data_170cca4;
extern __attribute__((visibility("default"))) C_11993c0_0 slot_1c95bf8;
extern __attribute__((visibility("default"))) C_11993c0_1 slot_1c95c00;
void f_11993c0(void* x0, void* x1) {
    slot_1c95bf8.m0 = 32;
    slot_1c95bf8.m8 = &data_170cca4;
    slot_1c95c00.sub_11993f0(x0, x1);
}
}

namespace at_1199670 {
struct C_1199670_0;
struct C_1199670_3;
struct C_1199670_2;
struct C_1199670_1;
struct C_1199670_0 {
    void sub_1193d40();
};
struct C_1199670_3 {
    void sub_1147900(void*);
};
struct C_1199670_2 {
    void sub_1147ab0(void*);
};
struct C_1199670_1 {
    void sub_1140650(void*);
    char _0[0x120];
    C_1199670_2 m120;
    char _121[0x47];
    C_1199670_3 m168;
    char _169[0xe7];
    C_1199670_0* m250;
};
extern __attribute__((visibility("default"))) C_1199670_1 slot_1c95c00;
void f_1199670(void* x0) {
    if (slot_1c95c00.m250) {
        slot_1c95c00.m168.sub_1147900(x0);
        slot_1c95c00.m120.sub_1147ab0(x0);
        slot_1c95c00.sub_1140650(x0);
        slot_1c95c00.m250->sub_1193d40();
        slot_1c95c00.m250 = nullptr;
    }
}
}

namespace at_11996d0 {
struct C_11996d0_0;
struct C_11996d0_1;
struct C_11996d0_0 {
    C_11996d0_1* m0;
};
struct C_11996d0_1 {
    char _0[0x258];
    void* m258;
};
extern C_11996d0_0 data_1c95c00;
void* f_11996d0() {
    return data_1c95c00.m0->m258;
}
}

namespace at_11996e0 {
extern __attribute__((visibility("default"))) char slot_1c95c00;
void* f_11996e0() {
    return &slot_1c95c00;
}
}

namespace at_11996f0 {
struct C_11996f0_0 {
    void* m0;
};
extern C_11996f0_0 data_1c95c00;
void f_11996f0(void* x0, void* x1) {
    void* x8_2 = data_1c95c00.m0;
    ((void (*)(unsigned long, unsigned long, unsigned long))x0)((unsigned long)((char*)x8_2 + 608), (unsigned long)((char*)x8_2 + 288), (unsigned long)x1);
}
}

namespace at_1199710 {
struct C_1199710_1;
struct C_1199710_0;
struct C_1199710_1 {
};
struct C_1199710_0 {
    char _0[0x120];
    C_1199710_1 m120;
    char _121[0x13f];
    unsigned long m260;
};
extern __attribute__((visibility("default"))) C_1199710_0 slot_1c95c00;
void f_1199710(void* x0, void* x1) {
    ((void (*)(unsigned long, unsigned long, unsigned long))x0)((unsigned long)&slot_1c95c00.m260, (unsigned long)&slot_1c95c00.m120, (unsigned long)x1);
    slot_1c95c00.m260 = 0xfffffffffffffffful;
}
}

namespace at_1199750 {
struct C_1199750_2;
struct C_1199750_3;
struct C_1199750_0;
struct C_1199750_1;
struct C_1199750_2 {
    void sub_1147940();
};
struct C_1199750_3 {
    void sub_11476f0();
};
struct C_1199750_0 {
    void sub_1140590();
    char _0[0x120];
    C_1199750_2 m120;
    char _121[0x47];
    C_1199750_3 m168;
    char _169[0xe7];
    void* m250;
    char _258[0x8];
    unsigned long m260;
};
struct C_1199750_1 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_1199750_0 slot_1c95c00;
extern __attribute__((visibility("default"))) C_1199750_1 slot_1c95c08;
void f_1199750() {
    slot_1c95c00.sub_1140590();
    slot_1c95c00.m120.sub_1147940();
    slot_1c95c00.m168.sub_11476f0();
    slot_1c95c00.m260 = 0xfffffffffffffffful;
    slot_1c95c00.m250 = nullptr;
    slot_1c95c08.sub_00001c0(&slot_1c95c00, &data_1b50000);
}
}

namespace at_11997b0 {
extern __attribute__((visibility("default"))) char slot_1c95c10;
void* f_11997b0() {
    return &slot_1c95c10;
}
}

namespace at_11997c0 {
struct C_11997c0;
struct C_11997c0_1;
struct C_11997c0_2;
struct C_11997c0 {
    void f_11997c0();
    unsigned short m0;
    unsigned short m2;
    unsigned m4;
};
struct C_11997c0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
    unsigned mc;
};
struct C_11997c0_2 {
    C_11997c0_1* m0;
};
extern C_11997c0_2 data_1c95c10;
void C_11997c0::f_11997c0() {
    C_11997c0_1* x8_2 = data_1c95c10.m0;
    unsigned x9_1 = x8_2->m0;
    unsigned x9_2 = x9_1 ^ x9_1 << 11;
    x8_2->m0 = x8_2->m4;
    unsigned x11_1 = x8_2->mc;
    unsigned x9_5 = x9_2 ^ x9_2 >> 8 ^ x11_1 ^ x11_1 >> 19;
    x8_2->m4 = x8_2->m8;
    x8_2->m8 = x11_1;
    x8_2->mc = x9_5;
    m0 = x9_5;
    unsigned x9_6 = x8_2->m0;
    unsigned x9_7 = x9_6 ^ x9_6 << 11;
    x8_2->m0 = x8_2->m4;
    unsigned x11_2 = x8_2->mc;
    unsigned x9_10 = x9_7 ^ x9_7 >> 8 ^ x11_2 ^ x11_2 >> 19;
    x8_2->m4 = x8_2->m8;
    x8_2->m8 = x11_2;
    x8_2->mc = x9_10;
    m2 = x9_10;
    unsigned x9_11 = x8_2->m0;
    x8_2->m0 = x8_2->m4;
    unsigned x11_3 = x8_2->mc;
    unsigned x9_12 = x9_11 ^ x9_11 << 11;
    unsigned x9_15 = x9_12 ^ x9_12 >> 8 ^ x11_3 ^ x11_3 >> 19;
    x8_2->m4 = x8_2->m8;
    x8_2->m8 = x11_3;
    x8_2->mc = x9_15;
    m4 = x9_15;
}
}

namespace at_1199a50 {
struct C_1199a50_0;
struct C_1199a50_1;
struct C_1199a50_2;
struct C_1199a50_3;
struct C_1199a50_0 {
    void sub_1193d40();
};
struct C_1199a50_1 {
    void sub_1193d40();
};
struct C_1199a50_2 {
    C_1199a50_1* m0;
};
struct C_1199a50_3 {
    C_1199a50_0* m0;
};
extern __attribute__((visibility("default"))) C_1199a50_2 slot_1c95b88;
extern __attribute__((visibility("default"))) C_1199a50_3 slot_1c95b90;
void f_1199a50() {
    slot_1c95b90.m0->sub_1193d40();
    slot_1c95b88.m0->sub_1193d40();
    slot_1c95b90.m0 = nullptr;
    slot_1c95b88.m0 = nullptr;
}
}

namespace at_1199a90 {
struct C_1199a90;
struct C_1199a90_1;
struct C_1199a90_2;
struct C_1199a90_3;
struct C_1199a90_4;
struct C_1199a90 {
    void f_1199a90(unsigned p1);
    unsigned short m0;
    unsigned short m2;
    unsigned m4;
};
struct C_1199a90_1 {
    unsigned m0;
};
struct C_1199a90_2 {
    C_1199a90_4* m0;
};
struct C_1199a90_3 {
    C_1199a90_1* m0;
};
struct C_1199a90_4 {
    unsigned char m0;
};
extern C_1199a90_2 data_1c95c18;
extern C_1199a90_3 data_1c95c20;
void C_1199a90::f_1199a90(unsigned p1) {
    unsigned long x1 = p1;
    if (data_1c95c18.m0->m0 != 0) {
        C_1199a90_1* x8_5 = data_1c95c20.m0;
        m0 = x8_5->m0;
        m2 = *(unsigned short*)((char*)x8_5 + 2);
        m4 = x8_5->m0;
        return;
    }
    m0 = (unsigned)x1;
    m4 = (unsigned)x1;
    m2 = (unsigned)x1 >> 16;
}
}

namespace at_1199cd0 {
struct C_1199cd0_1;
struct C_1199cd0_2;
struct C_1199cd0_3;
struct C_1199cd0;
struct C_1199cd0_1 {
    void sub_11466a0();
};
struct C_1199cd0_2 {
    void sub_1146880(void*);
};
struct C_1199cd0_3 {
    void sub_1146430(void*);
};
struct C_1199cd0 {
    void f_1199cd0(void* x1);
    char _0[0x8];
    C_1199cd0_1 m8;
    char _9[0x27];
    C_1199cd0_2 m30;
    char _31[0x1b];
    C_1199cd0_3 m4c;
};
void C_1199cd0::f_1199cd0(void* x1) {
    m8.sub_11466a0();
    m30.sub_1146880(x1);
    m4c.sub_1146430(x1);
}
}

namespace at_119b180 {
struct C_119b180;
struct C_119b180_1;
struct C_119b180_2;
struct C_119b180 {
    void f_119b180(unsigned long x1);
    char _0[0x8];
    C_119b180_1* m8;
    unsigned long m10;
    unsigned m18;
};
struct C_119b180_1 {
    C_119b180_2* m0;
};
struct C_119b180_2 {
    char _0[0x10];
    void* m10;
};
void C_119b180::f_119b180(unsigned long x1) {
    C_119b180_1* x0_1 = m8;
    void* x8_2 = x0_1->m0->m10;
    ((void (*)(unsigned long, unsigned long))x8_2)((unsigned long)x0_1, x1);
    unsigned long x8_3 = m10;
    unsigned x9_1 = m18;
    m10 = x8_3 + x1;
    m18 = x9_1 + 1;
}
}

namespace at_119b300 {
struct C_119b300;
struct C_119b300_1;
struct C_119b300 {
    void f_119b300(void* x1);
    char _0[0x8];
    C_119b300_1* m8;
    char _10[0x8];
    unsigned m18;
};
struct C_119b300_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
void C_119b300::f_119b300(void* x1) {
    m18 = m18 - 1;
    m8->v3(x1);
}
}

namespace at_119b650 {
struct C_119b650;
struct C_119b650_1;
struct C_119b650_2;
struct C_119b650_3;
struct C_119b650 {
    void f_119b650(void* x1, void* x2);
    char _0[0xa0];
    unsigned ma0;
    char _a4[0x4];
    C_119b650_3* ma8;
};
struct C_119b650_1 {
    unsigned long m0;
};
struct C_119b650_2 {
    char _0[0x88];
    void* m88;
    unsigned long m90;
};
struct C_119b650_3 {
    char _0[0x28];
    unsigned long m28;
};
void C_119b650::f_119b650(void* x1, void* x2) {
    C_119b650_1 fr8;
    if (x1 && (int)ma0 >= 1) {
        unsigned long x22_1 = 0;
        do {
            C_119b650_2* x24_1 = *(C_119b650_2**)((char*)ma8->m28 + (x22_1 << 3));
            void* x1_1 = x24_1->m88;
            fr8.m0 = x24_1->m90;
            ((void (*)(unsigned long, unsigned long, unsigned long))x1)((unsigned long)&fr8, (unsigned long)x1_1, (unsigned long)x2);
            x24_1->m90 = 0xfffffffffffffffful;
            x22_1 = x22_1 + 1;
        } while ((long)x22_1 < (long)(int)ma0);
    }
}
}

namespace at_119bb20 {
struct C_119bb20;
struct C_119bb20_1;
struct C_119bb20_2;
struct C_119bb20 {
    void* f_119bb20(void* x1);
    char _0[0x68];
    int m68;
    char _6c[0xc];
    C_119bb20_1* m78;
    char _80[0x428];
    C_119bb20_1* m4a8;
};
struct C_119bb20_1 {
    C_119bb20_1* sub_119bb20(void*);
    char _0[0x18];
    void* m18;
    char _20[0x78];
};
struct C_119bb20_2 {
    void sub_1194070(void*, void*, void*, void*, void*, void*, void*, V4, V4, V4, V4, V4, V4, V4, V4);
};
extern C_119bb20_2 data_16db36a;
void* C_119bb20::f_119bb20(void* x1) {
    V4 q0_1;
    V4 q1;
    V4 q2;
    V4 q3;
    V4 q4;
    V4 q5;
    V4 q6;
    V4 q7;
    C_119bb20_1* x0_1;
    unsigned long x10_1;
    void* x1_1;
    void* x2;
    void* x3;
    void* x4;
    void* x5;
    void* x6;
    void* x7;
    unsigned long x9_1;
    if ((unsigned long)x1 == 0xfffffffffffffffful) {
        goto L119bb88;
    }
n1:;
    x9_1 = (long)m68;
    if ((int)x9_1 < 1) {
        goto L119bb64;
    }
n2:;
    x0_1 = m78;
    x10_1 = 0;
L119bb48:;
    if (x0_1->m18 == x1) {
        goto L119bb74;
    }
n3:;
    x10_1 = x10_1 + 1;
    x0_1 = x0_1 + 1;
    if ((long)x10_1 < (long)x9_1) {
        goto L119bb48;
    }
L119bb64:;
    x0_1 = m4a8;
    if (!x0_1) {
        goto L119bb74;
    }
n5:;
    x0_1 = x0_1->sub_119bb20(x1);
    if (!x0_1) {
        goto L119bb7c;
    }
L119bb74:;
    return x0_1;
L119bb7c:;
    data_16db36a.sub_1194070(x1_1, x2, x3, x4, x5, x6, x7, q0_1, q1, q2, q3, q4, q5, q6, q7);
L119bb88:;
    return nullptr;
}
}

namespace at_119bd00 {
struct C_119bd00_0;
struct C_119bd00_1;
struct C_119bd00_2;
struct C_119bd00_0 {
    char _0[0x90];
};
struct C_119bd00_1 {
    void* m0;
    unsigned m8;
};
struct C_119bd00_2 {
    char _0[0x90];
    C_119bd00_0* m90;
    char _98[0x20];
    C_119bd00_1* mb8;
    char _c0[0x3e8];
    C_119bd00_2* m4a8;
};
void* f_119bd00(C_119bd00_2* x0, void* x1) {
    unsigned long x10_2;
    C_119bd00_0* x8_1;
    C_119bd00_1* x9_1;
L119bd00:;
    x8_1 = x0->m90;
    if (!x8_1) {
        goto L119bd34;
    }
n1:;
    x9_1 = x0->mb8;
    if (!x9_1) {
        goto L119bd34;
    }
L119bd10:;
    if (x9_1->m0 == x1) {
        goto L119bd40;
    }
n3:;
    x10_2 = x9_1->m8;
    x9_1 = (C_119bd00_1*)((unsigned)x10_2 == 0 ? 0 : (unsigned long)((char*)x9_1 + x10_2));
    x8_1 = x8_1 + 1;
    if (x9_1) {
        goto L119bd10;
    }
L119bd34:;
    x0 = x0->m4a8;
    if (x0) {
        goto L119bd00;
    }
n5:;
    x8_1 = nullptr;
L119bd40:;
    return x8_1;
}
}

namespace at_119bd50 {
struct C_119bd50;
struct C_119bd50_1;
struct C_119bd50_2;
struct C_119bd50 {
    unsigned f_119bd50(void* x1);
    char _0[0x4c];
    int m4c;
    char _50[0x8];
    C_119bd50_2* m58;
};
struct C_119bd50_1 {
    void* m0;
    char _8[0x30];
};
struct C_119bd50_2 {
    char _0[0x10];
    C_119bd50_1 m10;
};
int lib___builtin_strcmp(void*, void*) __asm__("__builtin_strcmp");
unsigned C_119bd50::f_119bd50(void* x1) {
    unsigned x20_1;
    unsigned long x21_1 = (long)m4c;
    if ((int)x21_1 >= 1) {
        unsigned long x22_1 = 0;
        x20_1 = 0xffffffff;
        C_119bd50_1* x23_1 = &m58->m10;
        do {
            if ((unsigned long)__builtin_strcmp((char*)x1, (char*)((char*)x23_1->m0 + 16)) != 0) {
                x22_1 = x22_1 + 1;
                x23_1 = x23_1 + 1;
                if ((long)x22_1 < (long)x21_1) {
                    continue;
                }
            } else {
                break;
            }
            return x20_1;
        } while (1);
        x20_1 = (unsigned)x22_1;
    } else {
        x20_1 = 0xffffffff;
    }
    return x20_1;
}
}

namespace at_119be30 {
struct C_119be30;
struct C_119be30_1;
struct C_119be30 {
    void f_119be30(C_119be30_1* x1);
    char _0[0x38];
    void* m38;
    void* m40;
};
struct C_119be30_1 {
    void* m0;
    void* m8;
};
void C_119be30::f_119be30(C_119be30_1* x1) {
    void* x9_1 = m40;
    x1->m0 = m38;
    x1->m8 = x9_1;
}
}

namespace at_119be90 {
void* f_119be90(unsigned long x0, unsigned p1) {
    return *(void**)((char*)(x0 + ((unsigned long)p1 << 3)) + 112);
}
}

namespace at_119bea0 {
struct C_119bea0 {
    virtual void v0();
    virtual unsigned v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned v9(unsigned, unsigned);
    void f_119bea0(unsigned long x1, unsigned p2);
};
void sub_113eaa0(unsigned long, unsigned, unsigned, void*, unsigned, unsigned, unsigned, unsigned);
void C_119bea0::f_119bea0(unsigned long x1, unsigned p2) {
    unsigned long x2 = p2;
    unsigned x2_1 = v9((unsigned)x1, (unsigned)x2);
    void* x3_1 = v5();
    sub_113eaa0(x1, 3, x2_1, x3_1, v1(), 0, (unsigned)x2, 0);
}
}

namespace at_119bf30 {
struct C_119bf30;
struct C_119bf30_1;
struct C_119bf30 {
    virtual void v0();
    virtual unsigned v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned v9();
    void f_119bf30(C_119bf30_1* x1, unsigned p2, unsigned p3);
};
struct C_119bf30_1 {
    void sub_113eaa0(unsigned, unsigned, void*, unsigned, unsigned, unsigned, unsigned);
};
void C_119bf30::f_119bf30(C_119bf30_1* x1, unsigned p2, unsigned p3) {
    unsigned x2_1 = v9();
    void* x3_1 = v5();
    x1->sub_113eaa0(3, x2_1, x3_1, v1(), 0, p2, p3);
}
}

namespace at_119bfc0 {
struct C_119bfc0;
struct C_119bfc0_1;
struct C_119bfc0 {
    unsigned long f_119bfc0();
    char _0[0x18];
    C_119bfc0_1* m18;
};
struct C_119bfc0_1 {
    char _0[0x50];
    unsigned m50;
};
unsigned long C_119bfc0::f_119bfc0() {
    return (unsigned long)m18->m50;
}
}

namespace at_119bfd0 {
struct C_119bfd0;
struct C_119bfd0_1;
struct C_119bfd0 {
    unsigned long f_119bfd0();
    char _0[0x28];
    C_119bfd0_1* m28;
};
struct C_119bfd0_1 {
    char _0[0x2c];
    unsigned m2c;
};
unsigned long C_119bfd0::f_119bfd0() {
    return (unsigned long)m28->m2c;
}
}

namespace at_119bfe0 {
struct C_119bfe0;
struct C_119bfe0_1;
struct C_119bfe0 {
    unsigned long f_119bfe0(unsigned long x1);
    char _0[0x18];
    C_119bfe0_1* m18;
};
struct C_119bfe0_1 {
    char _0[0x38];
    unsigned long m38;
};
unsigned long C_119bfe0::f_119bfe0(unsigned long x1) {
    return (long)*(int*)((char*)m18->m38 + ((long)(x1 << 32) >> 28));
}
}

namespace at_119c000 {
struct C_119c000;
struct C_119c000_1;
struct C_119c000 {
    unsigned long f_119c000(unsigned long x1);
    char _0[0x18];
    C_119c000_1* m18;
};
struct C_119c000_1 {
    char _0[0x30];
    unsigned long m30;
};
unsigned long C_119c000::f_119c000(unsigned long x1) {
    return (unsigned long)*(unsigned*)((char*)m18->m30 + ((long)(x1 << 32) >> 28));
}
}

namespace at_119c020 {
struct C_119c020;
struct C_119c020_1;
struct C_119c020_2;
struct C_119c020 {
    void f_119c020(void* x1, unsigned p2);
    char _0[0x18];
    C_119c020_2* m18;
};
struct C_119c020_1 {
    void sub_113e5b0(void*);
};
struct C_119c020_2 {
    char _0[0x28];
    unsigned long m28;
};
void C_119c020::f_119c020(void* x1, unsigned p2) {
    (*(C_119c020_1**)((char*)m18->m28 + ((long)(int)p2 << 3)))->sub_113e5b0(x1);
}
}

namespace at_119c040 {
struct C_119c040;
struct C_119c040_1;
struct C_119c040 {
    unsigned long f_119c040();
    char _0[0x18];
    C_119c040_1* m18;
};
struct C_119c040_1 {
    char _0[0x4d];
    unsigned char m4d;
};
unsigned long C_119c040::f_119c040() {
    return (unsigned long)m18->m4d;
}
}

namespace at_119c050 {
unsigned long f_119c050(unsigned long x0, unsigned p1) {
    return (unsigned long)*(unsigned*)((char*)(x0 + ((unsigned long)p1 << 2)) + 84);
}
}

namespace at_119c060 {
unsigned long f_119c060(unsigned long x0, unsigned p1) {
    return (unsigned long)*(unsigned*)((char*)(x0 + ((unsigned long)p1 << 2)) + 64);
}
}

namespace at_119c070 {
struct C_119c070;
struct C_119c070_1;
struct C_119c070 {
    unsigned long f_119c070();
    char _0[0x28];
    C_119c070_1* m28;
};
struct C_119c070_1 {
    char _0[0x28];
    unsigned m28;
};
unsigned long C_119c070::f_119c070() {
    return (unsigned long)m28->m28;
}
}

namespace at_119c080 {
void* f_119c080(unsigned long x0, unsigned p1) {
    return *(void**)((char*)(x0 + ((unsigned long)p1 << 3)) + 104);
}
}

namespace at_119c970 {
struct C_119c970;
struct C_119c970_1;
struct C_119c970 {
    unsigned long f_119c970(C_119c970_1* x1);
    C_119c970_1* m0;
    char _8[0x4];
    unsigned mc;
    unsigned m10;
    unsigned m14;
    unsigned m18;
    unsigned m1c;
    unsigned m20;
    unsigned m24;
    unsigned m28;
    unsigned m2c;
    unsigned m30;
    unsigned m34;
    unsigned m38;
};
struct C_119c970_1 {
    unsigned sub_1145cc0(unsigned, unsigned, void*);
};
extern char data_16ba99f;
extern char data_16bc3b6;
extern char data_16cda20;
extern char data_16d137d;
extern char data_16d9781;
extern char data_16d979d;
extern char data_16deba3;
extern char data_16e0410;
extern char data_16e3db2;
extern char data_16e8d0f;
extern char data_16eab03;
extern char data_16eab0e;
unsigned long C_119c970::f_119c970(C_119c970_1* x1) {
    m0 = x1;
    mc = x1->sub_1145cc0(5, 3, &data_16cda20);
    m10 = m0->sub_1145cc0(5, 3, &data_16deba3);
    m14 = m0->sub_1145cc0(5, 3, &data_16d9781);
    m18 = m0->sub_1145cc0(5, 2, &data_16d979d);
    m1c = m0->sub_1145cc0(5, 4, &data_16e8d0f);
    m20 = m0->sub_1145cc0(5, 4, &data_16eab03);
    m24 = m0->sub_1145cc0(5, 4, &data_16ba99f);
    m28 = m0->sub_1145cc0(5, 4, &data_16d137d);
    m2c = m0->sub_1145cc0(5, 4, &data_16e3db2);
    m30 = m0->sub_1145cc0(5, 4, &data_16bc3b6);
    m34 = m0->sub_1145cc0(5, 4, &data_16e0410);
    m38 = m0->sub_1145cc0(5, 4, &data_16eab0e);
    return 1;
}
}

namespace at_119caf0 {
struct C_119caf0 {
    void f_119caf0();
    char _0[0x124];
    unsigned m124;
    unsigned m128;
    unsigned m12c;
    unsigned m130;
    unsigned m134;
    unsigned m138;
    unsigned m13c;
    unsigned m140;
    unsigned m144;
    unsigned m148;
    unsigned m14c;
    unsigned m150;
    unsigned m154;
    unsigned m158;
    unsigned m15c;
    unsigned m160;
    unsigned m164;
    unsigned m168;
    unsigned m16c;
    unsigned m170;
    unsigned m174;
    unsigned m178;
};
void C_119caf0::f_119caf0() {
    m15c = 0xffffffff;
    m160 = 0xffffffff;
    m154 = 0xffffffff;
    m158 = 0xffffffff;
    m174 = 0xffffffff;
    m178 = 0xffffffff;
    m14c = 0xffffffff;
    m150 = 0xffffffff;
    m144 = 0xffffffff;
    m148 = 0xffffffff;
    m16c = 0xffffffff;
    m170 = 0xffffffff;
    m13c = 0xffffffff;
    m140 = 0xffffffff;
    m164 = 0xffffffff;
    m168 = 0xffffffff;
    m134 = 0xffffffff;
    m138 = 0xffffffff;
    m12c = 0xffffffff;
    m130 = 0xffffffff;
    m124 = 0xffffffff;
    m128 = 0xffffffff;
}
}

namespace at_119cb60 {
struct C_119cb60;
struct C_119cb60_1;
struct C_119cb60_2;
struct C_119cb60 {
    unsigned long f_119cb60(unsigned long x1, unsigned p2);
    unsigned char m0;
    char _1[0x7];
    void* m8;
};
struct C_119cb60_1 {
    char _0[0x68];
    void* m68;
};
struct C_119cb60_2 {
    unsigned long m0;
};
extern C_119cb60_2 data_1c944d8;
unsigned long C_119cb60::f_119cb60(unsigned long x1, unsigned p2) {
    m8 = (*(C_119cb60_1**)((char*)x1 + *(unsigned long*)((char*)data_1c944d8.m0 + ((unsigned long)p2 << 3))))->m68;
    m0 = 1;
    return 1;
}
}

namespace at_119cb90 {
struct C_119cb90_29;
struct C_119cb90_30;
struct C_119cb90_31;
struct C_119cb90_32;
struct C_119cb90_33;
struct C_119cb90_34;
struct C_119cb90_1;
struct C_119cb90_2;
struct C_119cb90_3;
struct C_119cb90_4;
struct C_119cb90_5;
struct C_119cb90_6;
struct C_119cb90_7;
struct C_119cb90_8;
struct C_119cb90_9;
struct C_119cb90_10;
struct C_119cb90_11;
struct C_119cb90_12;
struct C_119cb90_13;
struct C_119cb90_14;
struct C_119cb90_15;
struct C_119cb90_16;
struct C_119cb90_17;
struct C_119cb90_18;
struct C_119cb90_19;
struct C_119cb90_20;
struct C_119cb90_21;
struct C_119cb90_22;
struct C_119cb90_23;
struct C_119cb90_24;
struct C_119cb90_25;
struct C_119cb90_26;
struct C_119cb90_27;
struct C_119cb90_28;
struct C_119cb90;
struct C_119cb90_29 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_30 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_31 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_32 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_33 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_34 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_1 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_2 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_3 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_4 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_5 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_6 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_7 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_8 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_9 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_10 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_11 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_12 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_13 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_14 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_15 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_16 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_17 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_18 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_19 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_20 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_21 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_22 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_23 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_24 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_25 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_26 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_27 {
    void sub_11af450(void*, void*);
};
struct C_119cb90_28 {
    void sub_11af450(void*, void*);
};
struct C_119cb90 {
    void f_119cb90();
    char _0[0x8];
    void* m8;
    char _10[0x4];
    C_119cb90_1 m14;
    char _15[0x7];
    C_119cb90_2 m1c;
    char _1d[0x7];
    C_119cb90_3 m24;
    char _25[0x7];
    C_119cb90_4 m2c;
    char _2d[0x7];
    C_119cb90_5 m34;
    char _35[0x7];
    C_119cb90_6 m3c;
    char _3d[0x7];
    C_119cb90_7 m44;
    char _45[0x7];
    C_119cb90_8 m4c;
    char _4d[0x7];
    C_119cb90_9 m54;
    char _55[0x7];
    C_119cb90_10 m5c;
    char _5d[0x7];
    C_119cb90_11 m64;
    char _65[0x7];
    C_119cb90_12 m6c;
    char _6d[0x7];
    C_119cb90_13 m74;
    char _75[0x7];
    C_119cb90_14 m7c;
    char _7d[0x7];
    C_119cb90_15 m84;
    char _85[0x7];
    C_119cb90_16 m8c;
    char _8d[0x7];
    C_119cb90_17 m94;
    char _95[0x7];
    C_119cb90_18 m9c;
    char _9d[0x7];
    C_119cb90_19 ma4;
    char _a5[0x7];
    C_119cb90_20 mac;
    char _ad[0x7];
    C_119cb90_21 mb4;
    char _b5[0x7];
    C_119cb90_22 mbc;
    char _bd[0x7];
    C_119cb90_23 mc4;
    char _c5[0x7];
    C_119cb90_24 mcc;
    char _cd[0x7];
    C_119cb90_25 md4;
    char _d5[0x7];
    C_119cb90_26 mdc;
    char _dd[0x7];
    C_119cb90_27 me4;
    char _e5[0x7];
    C_119cb90_28 mec;
    char _ed[0x7];
    C_119cb90_29 mf4;
    char _f5[0x7];
    C_119cb90_30 mfc;
    char _fd[0x7];
    C_119cb90_31 m104;
    char _105[0x7];
    C_119cb90_32 m10c;
    char _10d[0x7];
    C_119cb90_33 m114;
    char _115[0x7];
    C_119cb90_34 m11c;
};
extern char data_16b7323;
extern char data_16b8d57;
extern char data_16b8d73;
extern char data_16ba9af;
extern char data_16ba9d3;
extern char data_16ba9f7;
extern char data_16be0e3;
extern char data_16bfd03;
extern char data_16c320e;
extern char data_16c546b;
extern char data_16c5487;
extern char data_16c6f78;
extern char data_16c6f8e;
extern char data_16c6fad;
extern char data_16c899c;
extern char data_16ca6cd;
extern char data_16ca6e0;
extern char data_16cbfef;
extern char data_16cda3e;
extern char data_16cf48c;
extern char data_16d138a;
extern char data_16d48f1;
extern char data_16d979d;
extern char data_16db3a4;
extern char data_16db3b7;
extern char data_16db3d6;
extern char data_16debc0;
extern char data_16e041f;
extern char data_16e207e;
extern char data_16e58f1;
extern char data_16e8d1a;
extern char data_16eab1d;
extern char data_16ec7d0;
extern char data_16ec7e3;
void C_119cb90::f_119cb90() {
    mf4.sub_11af450(m8, &data_16ec7d0);
    mfc.sub_11af450(m8, &data_16db3a4);
    m104.sub_11af450(m8, &data_16ca6cd);
    m10c.sub_11af450(m8, &data_16c6f78);
    m114.sub_11af450(m8, &data_16c899c);
    m11c.sub_11af450(m8, &data_16d979d);
    m14.sub_11af450(m8, &data_16d48f1);
    m1c.sub_11af450(m8, &data_16b7323);
    m24.sub_11af450(m8, &data_16c6f8e);
    m2c.sub_11af450(m8, &data_16db3b7);
    m34.sub_11af450(m8, &data_16ba9af);
    m3c.sub_11af450(m8, &data_16e041f);
    m44.sub_11af450(m8, &data_16cbfef);
    m4c.sub_11af450(m8, &data_16ba9d3);
    m54.sub_11af450(m8, &data_16cf48c);
    m5c.sub_11af450(m8, &data_16ec7e3);
    m64.sub_11af450(m8, &data_16debc0);
    m6c.sub_11af450(m8, &data_16c320e);
    m74.sub_11af450(m8, &data_16db3d6);
    m7c.sub_11af450(m8, &data_16eab1d);
    m84.sub_11af450(m8, &data_16b8d57);
    m8c.sub_11af450(m8, &data_16c546b);
    m94.sub_11af450(m8, &data_16e8d1a);
    m9c.sub_11af450(m8, &data_16b8d73);
    ma4.sub_11af450(m8, &data_16ca6e0);
    mac.sub_11af450(m8, &data_16d138a);
    mb4.sub_11af450(m8, &data_16e207e);
    mbc.sub_11af450(m8, &data_16e58f1);
    mc4.sub_11af450(m8, &data_16bfd03);
    mcc.sub_11af450(m8, &data_16ba9f7);
    md4.sub_11af450(m8, &data_16c6fad);
    mdc.sub_11af450(m8, &data_16c5487);
    me4.sub_11af450(m8, &data_16be0e3);
    mec.sub_11af450(m8, &data_16cda3e);
}
}

namespace at_119ce50 {
struct C_119ce50;
struct C_119ce50_1;
struct C_119ce50_2;
struct C_119ce50_3;
struct C_119ce50_4;
struct C_119ce50_5;
struct C_119ce50_6;
struct C_119ce50_7;
struct C_119ce50_8;
struct C_119ce50_9;
struct C_119ce50_10;
struct C_119ce50_11;
struct C_119ce50 {
    void f_119ce50();
    char _0[0x8];
    void* m8;
    unsigned m10;
    char _14[0x110];
    unsigned m124;
    unsigned m128;
    char _12c[0x4];
    unsigned m130;
    char _134[0x4];
    unsigned m138;
    char _13c[0x4];
    unsigned m140;
    char _144[0x4];
    unsigned m148;
    char _14c[0x4];
    unsigned m150;
};
struct C_119ce50_1 {
    unsigned long m0;
};
struct C_119ce50_2 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_3 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_4 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_5 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_6 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_7 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_8 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_9 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_10 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
struct C_119ce50_11 {
    void sub_11afa80(void*, void*);
    unsigned long m0;
};
extern char data_16b7342;
extern char data_16c1575;
extern char data_16cc013;
extern char data_16cda20;
extern char data_16cda61;
extern char data_16d9781;
extern char data_16deba3;
extern char data_16debe1;
extern char data_16eab39;
extern char data_16ec804;
void C_119ce50::f_119ce50() {
    C_119ce50_1* x9_1 = &(*(C_119ce50_1*)((char*)this + 372));
    C_119ce50_2* x25_1 = &(*(C_119ce50_2*)((char*)this + 364));
    C_119ce50_3* x26_1 = &(*(C_119ce50_3*)((char*)this + 356));
    x9_1->m0 = 0xfffffffffffffffful;
    C_119ce50_4* x0_1 = &(*(C_119ce50_4*)((char*)this + 292));
    C_119ce50_5* x27_1 = &(*(C_119ce50_5*)((char*)this + 348));
    x25_1->m0 = 0xfffffffffffffffful;
    C_119ce50_6* x28_1 = &(*(C_119ce50_6*)((char*)this + 340));
    C_119ce50_7* x20_1 = &(*(C_119ce50_7*)((char*)this + 332));
    x26_1->m0 = 0xfffffffffffffffful;
    C_119ce50_8* x21_1 = &(*(C_119ce50_8*)((char*)this + 324));
    C_119ce50_9* x22_1 = &(*(C_119ce50_9*)((char*)this + 316));
    x27_1->m0 = 0xfffffffffffffffful;
    C_119ce50_10* x23_1 = &(*(C_119ce50_10*)((char*)this + 308));
    C_119ce50_11* x24_1 = &(*(C_119ce50_11*)((char*)this + 300));
    x28_1->m0 = 0xfffffffffffffffful;
    x20_1->m0 = 0xfffffffffffffffful;
    x21_1->m0 = 0xfffffffffffffffful;
    x22_1->m0 = 0xfffffffffffffffful;
    x23_1->m0 = 0xfffffffffffffffful;
    x24_1->m0 = 0xfffffffffffffffful;
    x0_1->m0 = 0xfffffffffffffffful;
    x0_1->sub_11afa80(m8, &data_16eab39);
    x24_1->sub_11afa80(m8, &data_16deba3);
    x23_1->sub_11afa80(m8, &data_16cda20);
    x22_1->sub_11afa80(m8, &data_16d9781);
    x21_1->sub_11afa80(m8, &data_16cc013);
    x20_1->sub_11afa80(m8, &data_16b7342);
    x28_1->sub_11afa80(m8, &data_16c1575);
    x27_1->sub_11afa80(m8, &data_16ec804);
    x26_1->sub_11afa80(m8, &data_16cda61);
    x25_1->sub_11afa80(m8, &data_16debe1);
    unsigned x8_2 = m124;
    if (x8_2 != 0xffffffff) {
        m10 = m10 | 1;
    }
    unsigned x9_4 = m128;
    if (x9_4 != 0xffffffff) {
        m10 = m10 | 32768;
    }
    unsigned x10_3 = *(unsigned*)x24_1;
    if (x10_3 != 0xffffffff) {
        m10 = m10 | 2;
    }
    unsigned x11_3 = m130;
    if (x11_3 != 0xffffffff) {
        m10 = m10 | 65536;
    }
    unsigned x12_3 = *(unsigned*)x23_1;
    if (x12_3 != 0xffffffff) {
        m10 = m10 | 4;
    }
    unsigned x13_3 = m138;
    if (x13_3 != 0xffffffff) {
        m10 = m10 | 131072;
    }
    unsigned x14_3 = *(unsigned*)x22_1;
    if (x14_3 != 0xffffffff) {
        m10 = m10 | 8;
    }
    unsigned x15_3 = m140;
    if (x15_3 != 0xffffffff) {
        m10 = m10 | 262144;
    }
    if (*(unsigned*)x21_1 != 0xffffffff) {
        m10 = m10 | 16;
    }
    if (m148 != 0xffffffff) {
        m10 = m10 | 524288;
    }
    if (*(unsigned*)x20_1 != 0xffffffff) {
        m10 = m10 | 32;
    }
    if (m150 != 0xffffffff) {
        m10 = m10 | 1048576;
    }
    if (x8_2 != 0xffffffff) {
        m10 = m10 | 64;
    }
    if (x9_4 != 0xffffffff) {
        m10 = m10 | 2097152;
    }
    if (x10_3 != 0xffffffff) {
        m10 = m10 | 128;
    }
    if (x11_3 != 0xffffffff) {
        m10 = m10 | 4194304;
    }
    if (x12_3 != 0xffffffff) {
        m10 = m10 | 256;
    }
    if (x13_3 != 0xffffffff) {
        m10 = m10 | 8388608;
    }
    if (x14_3 != 0xffffffff) {
        m10 = m10 | 512;
    }
    if (x15_3 != 0xffffffff) {
        m10 = m10 | 16777216;
    }
}
}

namespace at_119d200 {
struct C_119d200 {
    void f_119d200();
    unsigned char m0;
    char _1[0x7];
    void* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
    void* m28;
    unsigned m30;
};
void C_119d200::f_119d200() {
    m0 = 0;
    m8 = nullptr;
    m10 = 0;
    m18 = nullptr;
    m20 = nullptr;
    m30 = 0;
    m28 = nullptr;
}
}

namespace at_119d670 {
struct C_119d670 {
    void f_119d670();
    unsigned char m0;
    char _1[0x17];
    void* m18;
    void* m20;
    unsigned m28;
};
void C_119d670::f_119d670() {
    m0 = 0;
    m18 = nullptr;
    m28 = 0;
    m20 = nullptr;
}
}

namespace at_119d870 {
struct C_119d870;
struct C_119d870_1;
struct C_119d870_2;
struct C_119d870_3;
struct C_119d870_4;
struct C_119d870 {
    void f_119d870(void* x1, C_119d870_2* x2);
    char _0[0x8];
    C_119d870_3* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
    unsigned m28;
};
struct C_119d870_1 {
    char _0[0x68];
    C_119d870_4* m68;
};
struct C_119d870_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_119d870_3 {
    char _0[0x20];
    unsigned long m20;
};
struct C_119d870_4 {
    void sub_1145c20(void*);
};
extern __attribute__((visibility("default"))) char slot_1c944d8;
void C_119d870::f_119d870(void* x1, C_119d870_2* x2) {
    if (m18) {
        if ((int)m28 >= 1) {
            unsigned long x24_1 = 0;
            do {
                (*(C_119d870_1**)((char*)((char*)m8->m20 + *(unsigned long*)((char*)&slot_1c944d8 + ((unsigned long)m10 << 3))) + x24_1 * 64))->m68->sub_1145c20(x1);
                x24_1 = x24_1 + 1;
            } while ((long)x24_1 < (long)(int)m28);
        }
        void* x1_2 = m20;
        x2->v3(x1_2);
        m18 = nullptr;
        m20 = nullptr;
    }
}
}

namespace at_119dde0 {
struct C_119dde0;
struct C_119dde0_1;
struct C_119dde0_2;
struct C_119dde0_3;
struct C_119dde0_4;
struct C_119dde0_5;
struct C_119dde0 {
    void f_119dde0();
    C_119dde0_1* m0;
    unsigned char m8;
};
struct C_119dde0_1 {
    char _0[0x78];
    C_119dde0_3* m78;
    char _80[0x20];
    C_119dde0_4* ma0;
    char _a8[0x370];
    C_119dde0_2* m418;
};
struct C_119dde0_2 {
    char _0[0x38];
    unsigned m38;
};
struct C_119dde0_3 {
    char _0[0x20];
    C_119dde0_5* m20;
};
struct C_119dde0_4 {
    char _0[0x752];
    unsigned char m752;
};
struct C_119dde0_5 {
    char _0[0x36];
    unsigned char m36;
};
void C_119dde0::f_119dde0() {
    if (m8 != 0) {
        C_119dde0_1* x8_2 = m0;
        if (x8_2->ma0->m752 != 0) {
            return;
        }
        C_119dde0_2* x9_3 = x8_2->m418;
        unsigned x10_2 = x9_3->m38 + 1;
        unsigned x8_7 = (x8_2->m78->m20->m36 != 0 ? 3 : 2);
        x9_3->m38 = x10_2 - (unsigned)((int)x10_2 / (int)x8_7) * x8_7;
        return;
    }
}
}

namespace at_119de30 {
struct C_119de30;
struct C_119de30_1;
struct C_119de30_2;
struct C_119de30_3;
struct C_119de30_4;
struct C_119de30_5;
struct C_119de30 {
    void f_119de30();
    C_119de30_1* m0;
};
struct C_119de30_1 {
    char _0[0xa0];
    C_119de30_3* ma0;
};
struct C_119de30_2 {
    C_119de30_4* m0;
};
struct C_119de30_3 {
    char _0[0x752];
    unsigned char m752;
};
struct C_119de30_4 {
    C_119de30_5* m0;
};
struct C_119de30_5 {
    void sub_119f3b0(void*);
};
extern C_119de30_2 data_1c95c48;
void C_119de30::f_119de30() {
    C_119de30_1* x1_1 = m0;
    if (x1_1->ma0->m752 != 0) {
        return;
    }
    data_1c95c48.m0->m0->sub_119f3b0(x1_1);
}
}

namespace at_119de60 {
struct C_119de60;
struct C_119de60_1;
struct C_119de60_2;
struct C_119de60_3;
struct C_119de60_4;
struct C_119de60_5;
struct C_119de60 {
    unsigned f_119de60();
    C_119de60_3* m0;
    C_119de60_1* m8;
    unsigned m10;
    char _14[0x4];
    void* m18;
    void* m20;
};
struct C_119de60_1 {
    char _0[0xa0];
    C_119de60_4* ma0;
};
struct C_119de60_2 {
    C_119de60_5* m0;
};
struct C_119de60_3 {
    void sub_119f700(void*, void*, unsigned, void*, void*);
};
struct C_119de60_4 {
    char _0[0x752];
    unsigned char m752;
};
struct C_119de60_5 {
    char _0[0x8];
    void* m8;
};
extern __attribute__((visibility("default"))) C_119de60_2 slot_1c95c48;
unsigned C_119de60::f_119de60() {
    C_119de60_1* x2_1 = m8;
    if (x2_1->ma0->m752 != 0) {
        return 0;
    }
    m0->sub_119f700(slot_1c95c48.m0->m8, x2_1, m10, m18, m20);
    return 1;
}
}

namespace at_119deb0 {
struct C_119deb0;
struct C_119deb0_9;
struct C_119deb0_1;
struct C_119deb0_2;
struct C_119deb0_3;
struct C_119deb0_4;
struct C_119deb0_5;
struct C_119deb0_6;
struct C_119deb0_7;
struct C_119deb0_8;
struct C_119deb0_10;
struct C_119deb0_11;
struct C_119deb0 {
    void f_119deb0();
    C_119deb0_1* m0;
};
struct C_119deb0_9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_119deb0_1 {
    char _0[0xa0];
    C_119deb0_7* ma0;
    char _a8[0x190];
    C_119deb0_8* m238;
    char _240[0x1d8];
    C_119deb0_2* m418;
    char _420[0x408];
    C_119deb0_9 m828;
    unsigned long m830;
    unsigned m838;
};
struct C_119deb0_2 {
    char _0[0x10];
    unsigned char m10;
    char _11[0x7];
    C_119deb0_3* m18;
};
struct C_119deb0_3 {
    char _0[0x50];
    C_119deb0_5* m50;
    char _58[0x10];
    C_119deb0_3* m68;
    char _70[0x14];
    unsigned char m84;
};
struct C_119deb0_4 {
    char _0[0x2c];
    unsigned m2c;
};
struct C_119deb0_5 {
    void sub_1193e00(unsigned);
};
struct C_119deb0_6 {
    C_119deb0_10* m0;
};
struct C_119deb0_7 {
    char _0[0x752];
    unsigned char m752;
};
struct C_119deb0_8 {
    char _0[0x338];
    C_119deb0_11* m338;
};
struct C_119deb0_10 {
    C_119deb0_4* m0;
};
struct C_119deb0_11 {
    char _0[0x14];
    float m14;
};
extern C_119deb0_6 data_1c95c48;
void C_119deb0::f_119deb0() {
    C_119deb0_1* x8_1 = m0;
    if (x8_1->ma0->m752 == 0) {
        C_119deb0_2* x20_1 = x8_1->m418;
        if (x20_1) {
            x20_1->m10 = 0;
            C_119deb0_1* x21_1 = m0;
            C_119deb0_3* x22_1 = x20_1->m18;
            if (x22_1) {
                C_119deb0_4* x23_1 = data_1c95c48.m0->m0;
                do {
                    unsigned long x8_6 = (unsigned)x21_1->m238->m338->m14;
                    C_119deb0_5* x0_1 = x22_1->m50;
                    x21_1->m838 = x21_1->m838 - 1;
                    x21_1->m830 = x21_1->m830 - ((x8_6 << 6) + 255 & 0x7fffffff00ul);
                    x0_1->sub_1193e00(1);
                    x22_1->m50 = nullptr;
                    x22_1->m84 = 0;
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

namespace at_119dfa0 {
struct C_119dfa0;
struct C_119dfa0_1;
struct C_119dfa0_2;
struct C_119dfa0_4;
struct C_119dfa0_3;
struct C_119dfa0 {
    void f_119dfa0();
    void* m0;
    char _8[0x8];
    C_119dfa0_2* m10;
    char _18[0x18];
    void* m30;
};
struct C_119dfa0_1 {
    C_119dfa0_3* m0;
};
struct C_119dfa0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_119dfa0_4 {
};
struct C_119dfa0_3 {
    char _0[0x10];
    C_119dfa0_4 m10;
};
extern C_119dfa0_1 data_1c95c50;
void C_119dfa0::f_119dfa0() {
    m0 = &data_1c95c50.m0->m10;
    m10->v3(m30);
    m30 = nullptr;
}
}

namespace at_119dff0 {
struct C_119dff0;
struct C_119dff0_1;
struct C_119dff0_2;
struct C_119dff0_4;
struct C_119dff0_3;
struct C_119dff0 {
    void f_119dff0();
    void* m0;
    char _8[0x8];
    C_119dff0_2* m10;
    char _18[0x18];
    void* m30;
};
struct C_119dff0_1 {
    C_119dff0_3* m0;
};
struct C_119dff0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
};
struct C_119dff0_4 {
};
struct C_119dff0_3 {
    char _0[0x10];
    C_119dff0_4 m10;
};
extern C_119dff0_1 data_1c95c50;
void C_119dff0::f_119dff0() {
    m0 = &data_1c95c50.m0->m10;
    m10->v3(m30);
    ::operator delete(this);
}
}

namespace at_119e1b0 {
struct C_119e1b0;
struct C_119e1b0_1;
struct C_119e1b0_2;
struct C_119e1b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void*);
    void f_119e1b0();
};
struct C_119e1b0_1 {
    virtual void v0();
};
struct C_119e1b0_2 {
    C_119e1b0_1* m0;
};
extern __attribute__((visibility("default"))) C_119e1b0_2 slot_1c95c48;
void C_119e1b0::f_119e1b0() {
    slot_1c95c48.m0->v0();
    v3(slot_1c95c48.m0);
    slot_1c95c48.m0 = nullptr;
}
}

namespace at_119e940 {
struct C_119e940;
struct C_119e940_1;
struct C_119e940_2;
struct C_119e940 {
    unsigned long f_119e940();
    char _0[0x4c];
    float m4c;
    char _50[0x1e8];
    C_119e940_1* m238;
};
struct C_119e940_1 {
    char _0[0x338];
    C_119e940_2* m338;
};
struct C_119e940_2 {
    char _0[0x14];
    float m14;
};
unsigned long C_119e940::f_119e940() {
    float s0_1 = m238->m338->m14;
    float s1_1 = m4c;
    return (unsigned long)(unsigned)(int)(s1_1 > 1.0f ? s0_1 * s1_1 : s0_1);
}
}

namespace at_119e970 {
struct C_119e970;
struct C_119e970_1;
struct C_119e970_2;
struct C_119e970 {
    unsigned f_119e970();
    char _0[0x2c];
    unsigned m2c;
    char _30[0x3e8];
    C_119e970_1* m418;
};
struct C_119e970_1 {
    char _0[0x10];
    unsigned char m10;
    char _11[0x7];
    C_119e970_2* m18;
};
struct C_119e970_2 {
    char _0[0x68];
    C_119e970_2* m68;
};
unsigned C_119e970::f_119e970() {
    C_119e970_1* x8_1 = m418;
    if (x8_1->m10 != 0) {
        unsigned long x0_1 = m2c;
        C_119e970_2* x8_2 = x8_1->m18;
        if (x8_2) {
            do {
                x8_2 = x8_2->m68;
                x0_1 = (unsigned)x0_1 + 1;
            } while (x8_2);
        }
        return (unsigned)x0_1;
    }
    return 0;
}
}

namespace at_119fc50 {
struct C_119fc50;
struct C_119fc50_1;
struct C_119fc50_2;
struct C_119fc50_3;
struct C_119fc50_4;
struct C_119fc50_7;
struct C_119fc50_8;
struct C_119fc50_9;
struct C_119fc50_10;
struct C_119fc50_5;
struct C_119fc50_6;
struct C_119fc50 {
    void sub_113eb40(void*);
    void sub_113ec40(void*);
    void sub_113ecf0(void*);
    void sub_113edd0(void*);
    void sub_113ee30(void*, unsigned);
    void f_119fc50(C_119fc50_2* x1, unsigned p2, C_119fc50_3* x3, void* x4, void* x5);
};
struct C_119fc50_1 {
    void sub_119fd40(void*, void*, void*, void*);
    void sub_119ff50(void*, void*, void*, void*);
};
struct C_119fc50_2 {
    char _0[0x78];
    C_119fc50_4* m78;
    char _80[0x18];
    C_119fc50_1* m98;
    char _a0[0x198];
    C_119fc50_5* m238;
};
struct C_119fc50_3 {
    char _0[0x8];
    void* m8;
};
struct C_119fc50_4 {
    char _0[0x20];
    C_119fc50_6* m20;
};
struct C_119fc50_7 {
};
struct C_119fc50_8 {
};
struct C_119fc50_9 {
};
struct C_119fc50_10 {
};
struct C_119fc50_5 {
    char _0[0x120];
    C_119fc50_7 m120;
    char _121[0x27];
    C_119fc50_8 m148;
    char _149[0x1b];
    C_119fc50_9 m164;
    char _165[0x20b];
    C_119fc50_10 m370;
};
struct C_119fc50_6 {
    void sub_11a6c50(void*, void*, unsigned, void*, void*);
};
void C_119fc50::f_119fc50(C_119fc50_2* x1, unsigned p2, C_119fc50_3* x3, void* x4, void* x5) {
    sub_113ee30(x3->m8, 63);
    C_119fc50_1* x25_1 = x1->m98;
    sub_113ec40(&x1->m238->m120);
    sub_113ecf0(&x1->m238->m148);
    sub_113eb40(&x1->m238->m164);
    sub_113edd0(&x1->m238->m370);
    x25_1->sub_119fd40(this, x1, x3, x5);
    x25_1->sub_119ff50(this, x1, x3, x5);
    x1->m78->m20->sub_11a6c50(this, x1, p2, x4, x5);
}
}

namespace at_119fd40 {
struct C_119fd40;
struct C_119fd40_1;
struct C_119fd40_2;
struct C_119fd40_3;
struct C_119fd40_4;
struct C_119fd40_5;
struct C_119fd40_6;
struct C_119fd40 {
    unsigned long f_119fd40(C_119fd40_3* x1, C_119fd40_4* x2, C_119fd40_5* x3, C_119fd40_6* x4);
    char _0[0x10];
    void* m10;
};
struct C_119fd40_1 {
    void* m0;
};
struct C_119fd40_2 {
    char _0[0x48];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};
struct C_119fd40_3 {
    void sub_113fdc0(unsigned, unsigned, void*, void*);
};
struct C_119fd40_4 {
    char _0[0x238];
    C_119fd40_2* m238;
};
struct C_119fd40_5 {
    char _0[0xf4];
    unsigned mf4;
    unsigned mf8;
    unsigned mfc;
    unsigned m100;
    unsigned m104;
    unsigned m108;
    unsigned m10c;
    unsigned m110;
    unsigned m114;
    unsigned m118;
};
struct C_119fd40_6 {
    char _0[0x18];
    void* m18;
    void* m20;
};
unsigned long C_119fd40::f_119fd40(C_119fd40_3* x1, C_119fd40_4* x2, C_119fd40_5* x3, C_119fd40_6* x4) {
    C_119fd40_1 frh;
    C_119fd40_2* x8_1 = x2->m238;
    void* x9_1 = x8_1->m48;
    frh.m0 = x9_1;
    if ((unsigned long)x9_1 != 0xfffffffffffffffful) {
        unsigned x24_1 = x3->mf4;
        unsigned x1_1 = x3->mf8;
        void* x25_1 = x8_1->m60;
        if (x1_1 != 0xffffffff) {
            x1->sub_113fdc0(x1_1, 0, &frh, ((char*)x25_1 + 40));
        }
        if (x24_1 != 0xffffffff) {
            x1->sub_113fdc0(x24_1, 4, &frh, ((char*)x25_1 + 40));
        }
    }
    C_119fd40_2* x8_2 = x2->m238;
    void* x9_2 = x8_2->m50;
    frh.m0 = x9_2;
    if ((unsigned long)x9_2 != 0xfffffffffffffffful) {
        unsigned x24_2 = x3->mfc;
        unsigned x1_3 = x3->m100;
        void* x25_2 = x8_2->m68;
        if (x1_3 != 0xffffffff) {
            x1->sub_113fdc0(x1_3, 0, &frh, ((char*)x25_2 + 40));
        }
        if (x24_2 != 0xffffffff) {
            x1->sub_113fdc0(x24_2, 4, &frh, ((char*)x25_2 + 40));
        }
    }
    C_119fd40_2* x8_3 = x2->m238;
    void* x9_3 = x8_3->m58;
    frh.m0 = x9_3;
    if ((unsigned long)x9_3 != 0xfffffffffffffffful) {
        unsigned x1_5 = x3->m108;
        unsigned x23_2 = x3->m104;
        void* x24_3 = x8_3->m70;
        if (x1_5 != 0xffffffff) {
            x1->sub_113fdc0(x1_5, 0, &frh, ((char*)x24_3 + 40));
        }
        if (x23_2 != 0xffffffff) {
            x1->sub_113fdc0(x23_2, 4, &frh, ((char*)x24_3 + 40));
        }
    }
    if ((unsigned long)x4->m18 != 0xfffffffffffffffful) {
        unsigned x1_7 = x3->m110;
        unsigned x24_4 = x3->m10c;
        if (x1_7 != 0xffffffff) {
            x1->sub_113fdc0(x1_7, 0, &x4->m18, ((char*)m10 + 40));
        }
        if (x24_4 != 0xffffffff) {
            x1->sub_113fdc0(x24_4, 4, &x4->m18, ((char*)m10 + 40));
        }
    }
    if ((unsigned long)x4->m20 != 0xfffffffffffffffful) {
        unsigned x1_9 = x3->m118;
        unsigned long x22_2 = x3->m114;
        if (x1_9 != 0xffffffff) {
            x1->sub_113fdc0(x1_9, 0, &x4->m20, ((char*)m10 + 40));
        }
        if ((unsigned)x22_2 != 0xffffffff) {
            x1->sub_113fdc0((unsigned)x22_2, 4, &x4->m20, ((char*)m10 + 40));
        }
    }
    return 1;
}
}

}
// family 0x1190390 _ZN3per10at_11903909C_11903909f_1190390Ev
// family 0x11903c0 _ZN3per10at_11903c09f_11903c0EPNS0_11C_11903c0_2EjPvS3_S3_S3_S3_S3_ffffffff
// family 0x1190410 _ZN3per10at_11904109C_11904109f_1190410EjPvS2_S2_S2_S2_S2_ffffffff
// family 0x1190990 _ZN3per10at_11909909C_11909909f_1190990EPvj
// family 0x1190b00 _ZN3per10at_1190b009f_1190b00EPNS0_11C_1190b00_1Ej
// family 0x11912e0 _ZN3per10at_11912e09C_11912e09f_11912e0Ev
// family 0x1191320 _ZN3per10at_11913209C_11913209f_1191320Ev
// family 0x1193c90 _ZN3per10at_1193c909f_1193c90EPv
// family 0x1193cd0 _ZN3per10at_1193cd09f_1193cd0Ev
// family 0x1193ce0 _ZN3per10at_1193ce09f_1193ce0EPvS1_
// family 0x1193d40 _ZN3per10at_1193d409f_1193d40EPv
// family 0x1193d60 _ZN3per10at_1193d609f_1193d60Ev
// family 0x1193d70 _ZN3per10at_1193d709f_1193d70EPv
// family 0x1193d80 _ZN3per10at_1193d809f_1193d80Ev
// family 0x1193e00 _ZN3per10at_1193e009f_1193e00EPvm
// family 0x1193f10 _ZN3per10at_1193f109f_1193f10Ev
// family 0x1193fc0 _ZN3per10at_1193fc09f_1193fc0Ev
// family 0x1194050 _ZN3per10at_11940509f_1194050Ej
// family 0x11943a0 _ZN3per10at_11943a09f_11943a0Ev
// family 0x1198b70 _ZN3per10at_1198b709f_1198b70Ev
// family 0x11993c0 _ZN3per10at_11993c09f_11993c0EPvS1_
// family 0x1199670 _ZN3per10at_11996709f_1199670EPv
// family 0x11996d0 _ZN3per10at_11996d09f_11996d0Ev
// family 0x11996e0 _ZN3per10at_11996e09f_11996e0Ev
// family 0x11996f0 _ZN3per10at_11996f09f_11996f0EPvS1_
// family 0x1199710 _ZN3per10at_11997109f_1199710EPvS1_
// family 0x1199750 _ZN3per10at_11997509f_1199750Ev
// family 0x11997b0 _ZN3per10at_11997b09f_11997b0Ev
// family 0x11997c0 _ZN3per10at_11997c09C_11997c09f_11997c0Ev
// family 0x1199a50 _ZN3per10at_1199a509f_1199a50Ev
// family 0x1199a90 _ZN3per10at_1199a909C_1199a909f_1199a90Ej
// family 0x1199cd0 _ZN3per10at_1199cd09C_1199cd09f_1199cd0EPv
// family 0x119b180 _ZN3per10at_119b1809C_119b1809f_119b180Em
// family 0x119b300 _ZN3per10at_119b3009C_119b3009f_119b300EPv
// family 0x119b650 _ZN3per10at_119b6509C_119b6509f_119b650EPvS2_
// family 0x119bb20 _ZN3per10at_119bb209C_119bb209f_119bb20EPv
// family 0x119bd00 _ZN3per10at_119bd009f_119bd00EPNS0_11C_119bd00_2EPv
// family 0x119bd50 _ZN3per10at_119bd509C_119bd509f_119bd50EPv
// family 0x119be30 _ZN3per10at_119be309C_119be309f_119be30EPNS0_11C_119be30_1E
// family 0x119be90 _ZN3per10at_119be909f_119be90Emj
// family 0x119bea0 _ZN3per10at_119bea09C_119bea09f_119bea0Emj
// family 0x119bf30 _ZN3per10at_119bf309C_119bf309f_119bf30EPNS0_11C_119bf30_1Ejj
// family 0x119bfc0 _ZN3per10at_119bfc09C_119bfc09f_119bfc0Ev
// family 0x119bfd0 _ZN3per10at_119bfd09C_119bfd09f_119bfd0Ev
// family 0x119bfe0 _ZN3per10at_119bfe09C_119bfe09f_119bfe0Em
// family 0x119c000 _ZN3per10at_119c0009C_119c0009f_119c000Em
// family 0x119c020 _ZN3per10at_119c0209C_119c0209f_119c020EPvj
// family 0x119c040 _ZN3per10at_119c0409C_119c0409f_119c040Ev
// family 0x119c050 _ZN3per10at_119c0509f_119c050Emj
// family 0x119c060 _ZN3per10at_119c0609f_119c060Emj
// family 0x119c070 _ZN3per10at_119c0709C_119c0709f_119c070Ev
// family 0x119c080 _ZN3per10at_119c0809f_119c080Emj
// family 0x119c970 _ZN3per10at_119c9709C_119c9709f_119c970EPNS0_11C_119c970_1E
// family 0x119caf0 _ZN3per10at_119caf09C_119caf09f_119caf0Ev
// family 0x119cb60 _ZN3per10at_119cb609C_119cb609f_119cb60Emj
// family 0x119cb90 _ZN3per10at_119cb909C_119cb909f_119cb90Ev
// family 0x119ce50 _ZN3per10at_119ce509C_119ce509f_119ce50Ev
// family 0x119d200 _ZN3per10at_119d2009C_119d2009f_119d200Ev
// family 0x119d670 _ZN3per10at_119d6709C_119d6709f_119d670Ev
// family 0x119d870 _ZN3per10at_119d8709C_119d8709f_119d870EPvPNS0_11C_119d870_2E
// family 0x119dde0 _ZN3per10at_119dde09C_119dde09f_119dde0Ev
// family 0x119de30 _ZN3per10at_119de309C_119de309f_119de30Ev
// family 0x119de60 _ZN3per10at_119de609C_119de609f_119de60Ev
// family 0x119deb0 _ZN3per10at_119deb09C_119deb09f_119deb0Ev
// family 0x119dfa0 _ZN3per10at_119dfa09C_119dfa09f_119dfa0Ev
// family 0x119dff0 _ZN3per10at_119dff09C_119dff09f_119dff0Ev
// family 0x119e1b0 _ZN3per10at_119e1b09C_119e1b09f_119e1b0Ev
// family 0x119e940 _ZN3per10at_119e9409C_119e9409f_119e940Ev
// family 0x119e970 _ZN3per10at_119e9709C_119e9709f_119e970Ev
// family 0x119fc50 _ZN3per10at_119fc509C_119fc509f_119fc50EPNS0_11C_119fc50_2EjPNS0_11C_119fc50_3EPvS6_
// family 0x119fd40 _ZN3per10at_119fd409C_119fd409f_119fd40EPNS0_11C_119fd40_3EPNS0_11C_119fd40_4EPNS0_11C_119fd40_5EPNS0_11C_119fd40_6E
