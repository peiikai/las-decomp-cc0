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
namespace nn { namespace detail {
IMPORT void UnexpectedDefaultImpl(char const*, char const*, int) noexcept;
}}
namespace nn { namespace util {
extern IMPORT char FloatPi;
}}

namespace per {
namespace at_1170e70 {
struct C_1170e70;
struct C_1170e70_1;
struct C_1170e70_2;
struct C_1170e70_3;
struct C_1170e70 {
    void sub_1170b10(void*);
    void f_1170e70(C_1170e70_3* x1);
    char _0[0xd8];
    void* md8;
    void* me0;
    unsigned me8;
    unsigned mec;
    void* mf0;
    void* mf8;
    unsigned m100;
    unsigned m104;
    void* m108;
    unsigned m110;
    unsigned short m114;
    unsigned char m116;
    unsigned char m117;
    unsigned m118;
    char _11c[0x10];
    unsigned m12c;
    unsigned m130;
    unsigned m134;
    void* m138;
    void* m140;
    void* m148;
    C_1170e70_1* m150;
};
struct C_1170e70_1 {
    char _0[0x8];
    void* m8;
};
struct C_1170e70_2 {
    char _0[0x12];
    unsigned char m12;
};
struct C_1170e70_3 {
    char _0[0xe0];
    void* me0;
    unsigned me8;
    unsigned mec;
    void* mf0;
    void* mf8;
    unsigned m100;
    unsigned m104;
    void* m108;
    char _110[0x4];
    unsigned short m114;
    unsigned char m116;
    unsigned char m117;
    unsigned m118;
    char _11c[0x10];
    unsigned m12c;
    unsigned m130;
    unsigned m134;
    char _138[0x18];
    C_1170e70_2* m150;
};
C_1170e70_1* sub_1156cd0(unsigned long);
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
void C_1170e70::f_1170e70(C_1170e70_3* x1) {
    me0 = x1->me0;
    mf0 = x1->mf0;
    mf8 = x1->mf8;
    m100 = x1->m100;
    m104 = x1->m104;
    m108 = x1->m108;
    m110 = 0;
    m114 = x1->m114;
    m116 = x1->m116;
    m117 = x1->m117;
    m118 = x1->m118;
    *(void**)((char*)this + 284) = *(void**)((char*)x1 + 284);
    *(void**)((char*)this + 292) = *(void**)((char*)x1 + 292);
    m12c = x1->m12c;
    m130 = x1->m130;
    m134 = x1->m134;
    md8 = nullptr;
    m148 = nullptr;
    m150 = nullptr;
    m138 = nullptr;
    m140 = nullptr;
    me8 = x1->me8;
    mec = x1->mec;
    sub_1170b10(x1);
    C_1170e70_2* x8_20 = x1->m150;
    if (x8_20) {
        unsigned long x8_21 = x8_20->m12;
        unsigned long x21_1 = ((unsigned)x8_21 > 1 ? (x8_21 << 4) + 32 : 48);
        C_1170e70_1* x0_2 = sub_1156cd0(x21_1);
        m150 = x0_2;
        (unsigned long)__builtin_memcpy(x0_2, x1->m150, x21_1);
        m150->m8 = nullptr;
    }
}
}

namespace at_1171060 {
struct C_1171060 {
    unsigned f_1171060();
    char _0[0x110];
    unsigned short m110;
};
unsigned C_1171060::f_1171060() {
    unsigned x8_1 = m110;
    return (x8_1 == 0 ? 0 : x8_1 - 1);
}
}

namespace at_1171080 {
struct C_1171080;
struct C_1171080_1;
struct C_1171080_3;
struct C_1171080_2;
struct C_1171080 {
    void f_1171080();
    void* m0;
};
struct C_1171080_1 {
    C_1171080_2* m0;
};
struct C_1171080_3 {
};
struct C_1171080_2 {
    char _0[0x10];
    C_1171080_3 m10;
};
void sub_1165690();
extern C_1171080_1 data_1c958e0;
void C_1171080::f_1171080() {
    m0 = &data_1c958e0.m0->m10;
    sub_1165690();
}
}

namespace at_11710a0 {
struct C_11710a0;
struct C_11710a0_1;
struct C_11710a0_3;
struct C_11710a0_2;
struct C_11710a0 {
    void f_11710a0();
    void* m0;
};
struct C_11710a0_1 {
    C_11710a0_2* m0;
};
struct C_11710a0_3 {
};
struct C_11710a0_2 {
    char _0[0x10];
    C_11710a0_3 m10;
};
void sub_1165690();
extern C_11710a0_1 data_1c958e0;
void C_11710a0::f_11710a0() {
    m0 = &data_1c958e0.m0->m10;
    sub_1165690();
    ::operator delete(this);
}
}

namespace at_11711a0 {
struct C_11711a0 {
    unsigned long f_11711a0();
    char _0[0x140];
    void* m140;
};
unsigned long C_11711a0::f_11711a0() {
    return (unsigned long)(m140 != nullptr);
}
}

namespace at_11723f0 {
struct C_11723f0;
struct C_11723f0_1;
struct C_11723f0_2;
struct C_11723f0_3;
struct C_11723f0_4;
struct C_11723f0_5;
struct C_11723f0 {
    void f_11723f0(C_11723f0_3* x1, C_11723f0_4* x2);
    char _0[0x62];
    unsigned char m62;
    char _63[0x8d];
    void* mf0;
    char _f8[0x1a];
    unsigned short m112;
    char _114[0x2c];
    C_11723f0_1* m140;
    void* m148;
};
struct C_11723f0_1 {
    void sub_1165590(void*);
};
struct C_11723f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*);
};
struct C_11723f0_3 {
    void sub_1151fc0();
    char _0[0xb8];
    C_11723f0_5* mb8;
    char _c0[0xcc];
    unsigned char m18c;
};
struct C_11723f0_4 {
    void sub_113ec40(void*);
};
struct C_11723f0_5 {
    void* sub_11532c0(unsigned);
    char _0[0x80];
    C_11723f0_2* m80;
};
void C_11723f0::f_11723f0(C_11723f0_3* x1, C_11723f0_4* x2) {
    if (m112 != 0 && mf0) {
        C_11723f0_1* x0_1 = m140;
        if (x0_1) {
            x0_1->sub_1165590(x2);
            if (m62 >> 1 & 1) {
                x2->sub_113ec40(x1->mb8->sub_11532c0(1));
            }
            C_11723f0_2* x22_1 = x1->mb8->m80;
            x1->sub_1151fc0();
            x22_1->v4(x2, m148);
            x1->m18c = 1;
        }
    }
}
}

namespace at_1172490 {
struct C_1172490 {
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
    virtual void v30(void*, unsigned, unsigned);
    void f_1172490(void* x1, unsigned p2);
};
void C_1172490::f_1172490(void* x1, unsigned p2) {
    unsigned long x2 = p2;
    v30(x1, (unsigned)x2, (unsigned)x2);
}
}

namespace at_11739d0 {
struct C_11739d0;
struct C_11739d0_1;
struct C_11739d0_2;
struct C_11739d0_3;
struct C_11739d0 {
    void f_11739d0(void* x1);
    char _0[0x10];
    C_11739d0_1* m10;
};
struct C_11739d0_1 {
    char _0[0x80];
    C_11739d0_2* m80;
    C_11739d0_3* m88;
};
struct C_11739d0_2 {
    void sub_1147900();
    unsigned char m0;
};
struct C_11739d0_3 {
    void sub_1147ab0(void*);
};
void C_11739d0::f_11739d0(void* x1) {
    C_11739d0_1* x21_1 = m10;
    if (x21_1) {
        C_11739d0_2* x0_1 = x21_1->m80;
        if (x0_1 && x0_1->m0 != 0) {
            x0_1->sub_1147900();
            x21_1->m88->sub_1147ab0(x1);
            m10 = nullptr;
        }
    }
}
}

namespace at_1173a30 {
struct C_1173a30;
struct C_1173a30_1;
struct C_1173a30_2;
struct C_1173a30 {
    C_1173a30_1 f_1173a30();
    char _0[0x10];
    C_1173a30_2* m10;
};
struct C_1173a30_1 {
    C_1173a30_1() {}
    C_1173a30_1(const C_1173a30_1&);
    unsigned short m0;
    unsigned short m2;
};
struct C_1173a30_2 {
    char _0[0x24];
    unsigned m24;
    unsigned m28;
};
C_1173a30_1 C_1173a30::f_1173a30() {
    C_1173a30_1 result;
    C_1173a30_2* x9_1 = m10;
    unsigned long x9_2 = x9_1->m28;
    result.m0 = x9_1->m24;
    result.m2 = (unsigned)x9_2;
    return result;
}
}

namespace at_1173a50 {
struct C_1173a50;
struct C_1173a50_1;
struct C_1173a50 {
    unsigned long f_1173a50();
    char _0[0x10];
    C_1173a50_1* m10;
};
struct C_1173a50_1 {
    char _0[0x1c];
    unsigned m1c;
};
unsigned long C_1173a50::f_1173a50() {
    return (unsigned long)m10->m1c;
}
}

namespace at_1173ac0 {
struct C_1173ac0;
struct C_1173ac0_1;
struct C_1173ac0 {
    void* f_1173ac0();
    char _0[0x10];
    C_1173ac0_1* m10;
};
struct C_1173ac0_1 {
    char _0[0x88];
    void* m88;
};
void* C_1173ac0::f_1173ac0() {
    return m10->m88;
}
}

namespace at_1173c60 {
struct C_1173c60_4;
struct C_1173c60_3;
struct C_1173c60;
struct C_1173c60_1;
struct C_1173c60_2;
struct C_1173c60_4 {
    void sub_1146e50(void*);
};
struct C_1173c60_3 {
    void sub_1147bd0(void*);
};
struct C_1173c60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(void*);
    void f_1173c60(void* x1);
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_1173c60_3 m40;
    char _41[0x47];
    C_1173c60_4 m88;
    char _89[0x47];
    unsigned md0;
    unsigned md4;
};
struct C_1173c60_1 {
    void* m0;
};
struct C_1173c60_2 {
    void* m0;
};
extern __attribute__((visibility("default"))) C_1173c60_1 slot_1c95ab8;
extern __attribute__((visibility("default"))) C_1173c60_2 slot_1c95ac0;
void C_1173c60::f_1173c60(void* x1) {
    if (v6(x1) >> 0 & 1) {
        m88.sub_1146e50(x1);
        m40.sub_1147bd0(x1);
        ((void (*)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned))slot_1c95ac0.m0)((unsigned long)m18, (unsigned long)m20, (unsigned long)m28, (unsigned long)m30, (unsigned long)slot_1c95ab8.m0, md4);
        md0 = 0;
        m20 = nullptr;
        m28 = nullptr;
        m18 = nullptr;
    }
}
}

namespace at_1173e40 {
struct C_1173e40_3;
struct C_1173e40_2;
struct C_1173e40;
struct C_1173e40_1;
struct C_1173e40_5;
struct C_1173e40_4;
struct C_1173e40_3 {
    void sub_1146cb0();
};
struct C_1173e40_2 {
    void sub_1147ae0();
};
struct C_1173e40 {
    void f_1173e40();
    void* m0;
    char _8[0x38];
    C_1173e40_2 m40;
    char _41[0x47];
    C_1173e40_3 m88;
};
struct C_1173e40_1 {
    C_1173e40_4* m0;
};
struct C_1173e40_5 {
};
struct C_1173e40_4 {
    char _0[0x10];
    C_1173e40_5 m10;
};
extern C_1173e40_1 data_1c95818;
void C_1173e40::f_1173e40() {
    m0 = &data_1c95818.m0->m10;
    m88.sub_1146cb0();
    m40.sub_1147ae0();
}
}

namespace at_1173e80 {
struct C_1173e80_3;
struct C_1173e80_2;
struct C_1173e80;
struct C_1173e80_1;
struct C_1173e80_5;
struct C_1173e80_4;
struct C_1173e80_3 {
    void sub_1146cb0();
};
struct C_1173e80_2 {
    void sub_1147ae0();
};
struct C_1173e80 {
    void f_1173e80();
    void* m0;
    char _8[0x38];
    C_1173e80_2 m40;
    char _41[0x47];
    C_1173e80_3 m88;
};
struct C_1173e80_1 {
    C_1173e80_4* m0;
};
struct C_1173e80_5 {
};
struct C_1173e80_4 {
    char _0[0x10];
    C_1173e80_5 m10;
};
extern C_1173e80_1 data_1c95818;
void C_1173e80::f_1173e80() {
    m0 = &data_1c95818.m0->m10;
    m88.sub_1146cb0();
    m40.sub_1147ae0();
    ::operator delete(this);
}
}

namespace at_1173ee0 {
struct C_1173ee0 {
    unsigned long f_1173ee0();
    char _0[0xd0];
    unsigned md0;
};
unsigned long C_1173ee0::f_1173ee0() {
    return (unsigned long)(md0 != 0);
}
}

namespace at_1173fd0 {
struct C_1173fd0;
struct C_1173fd0_1;
struct C_1173fd0_3;
struct C_1173fd0_2;
struct C_1173fd0 {
    void f_1173fd0();
    void* m0;
};
struct C_1173fd0_1 {
    C_1173fd0_2* m0;
};
struct C_1173fd0_3 {
};
struct C_1173fd0_2 {
    char _0[0x10];
    C_1173fd0_3 m10;
};
extern C_1173fd0_1 data_1c95ac8;
void C_1173fd0::f_1173fd0() {
    m0 = &data_1c95ac8.m0->m10;
}
}

namespace at_1174000 {
struct C_1174000_0 {
    C_1174000_0() {}
    C_1174000_0(const C_1174000_0&);
    unsigned m0;
};
C_1174000_0 f_1174000() {
    C_1174000_0 result;
    result.m0 = 0;
    return result;
}
}

namespace at_11741d0 {
struct C_11741d0 {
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
    void f_11741d0(void* x1, unsigned p2);
};
void C_11741d0::f_11741d0(void* x1, unsigned p2) {
    v11();
    v4(p2 & 1);
}
}

namespace at_1174970 {
struct C_1174970;
struct C_1174970_1;
struct C_1174970_2;
struct C_1174970 {
    unsigned f_1174970();
    char _0[0x28];
    C_1174970_1* m28;
};
struct C_1174970_1 {
    char _0[0x20];
    C_1174970_2* m20;
};
struct C_1174970_2 {
    char _0[0x110];
    unsigned char m110;
};
unsigned C_1174970::f_1174970() {
    C_1174970_1* x8_1 = m28;
    if (x8_1) {
        C_1174970_2* x8_2 = x8_1->m20;
        if (x8_2) {
            return x8_2->m110 == 1;
        }
        return 0;
    }
    return 0;
}
}

namespace at_11749a0 {
struct C_11749a0_0;
struct C_11749a0_1;
struct C_11749a0_0 {
    char _0[0x68];
    C_11749a0_1* m68;
};
struct C_11749a0_1 {
    unsigned char m0;
};
void* f_11749a0(C_11749a0_0* x0) {
    if (x0) {
        x0 = (C_11749a0_0*)(x0->m68->m0 != 0);
    }
    return x0;
}
}

namespace at_1174b90 {
struct C_1174b90;
struct C_1174b90_1;
struct C_1174b90_2;
struct C_1174b90_3;
struct C_1174b90_4;
struct C_1174b90_5;
struct C_1174b90 {
    void f_1174b90(C_1174b90_1* x1);
    V4 m0;
    V4 m10;
    V4 m20;
};
struct C_1174b90_1 {
    char _0[0x18e];
    unsigned char m18e;
};
struct C_1174b90_2 {
    V4 m0;
};
struct C_1174b90_3 {
    V4 m0;
};
struct C_1174b90_4 {
    V4 m0;
};
struct C_1174b90_5 {
    V4 m0;
};
extern C_1174b90_2 data_16adcc0;
extern C_1174b90_3 data_16aec90;
extern C_1174b90_4 data_16af190;
extern C_1174b90_5 data_16af260;
void C_1174b90::f_1174b90(C_1174b90_1* x1) {
    V4 q0_1 = data_16aec90.m0;
    V4 q1_1 = data_16af260.m0;
    m0 = q0_1;
    m10 = q1_1;
    V4 q1_2 = data_16adcc0.m0;
    m20 = q1_2;
    if (x1->m18e >> 3 & 1) {
        V4 q2_1 = data_16af190.m0;
        m0 = q0_1;
        m10 = q2_1;
        m20 = q1_2;
    }
}
}

namespace at_1174bd0 {
struct C_1174bd0_0;
struct C_1174bd0_1;
struct C_1174bd0_0 {
    unsigned m0;
    char _4[0x2c];
};
struct C_1174bd0_1 {
    char _0[0x8];
    unsigned short m8;
    char _a[0x2];
    C_1174bd0_0 mc;
};
int lib___builtin_strcmp(unsigned long, void*) __asm__("__builtin_strcmp");
void* f_1174bd0(C_1174bd0_1* x0, void* x1) {
    C_1174bd0_0* x19_1;
    unsigned x22_1;
    unsigned x23_1;
    x22_1 = x0->m8;
    if (x22_1 == 0) {
        goto L1174c20;
    }
n1:;
    x23_1 = 0;
    x19_1 = &x0->mc;
L1174bfc:;
    if ((unsigned long)__builtin_strcmp((char*)(void*)((char*)x0 + (unsigned long)x19_1->m0), (char*)x1) == 0) {
        goto L1174c24;
    }
n2:;
    x23_1 = x23_1 + 1;
    x19_1 = x19_1 + 1;
    if (x23_1 < x22_1) {
        goto L1174bfc;
    }
L1174c20:;
    x19_1 = nullptr;
L1174c24:;
    return x19_1;
}
}

namespace at_1174c50 {
struct C_1174c50_1;
struct C_1174c50;
struct C_1174c50_2;
struct C_1174c50_1 {
    unsigned m0;
    char _4[0xc];
};
struct C_1174c50 {
    void* f_1174c50(void* x1);
    char _0[0x8];
    unsigned short m8;
    char _a[0x2];
    C_1174c50_1 mc;
};
struct C_1174c50_2 {
    void sub_1186820(unsigned, unsigned long, void*);
    char _0[0x48];
};
int lib___builtin_strcmp(void*, void*) __asm__("__builtin_strcmp");
void* C_1174c50::f_1174c50(void* x1) {
    C_1174c50_1* x21_1;
    unsigned long x23_1;
    C_1174c50_1* x24_1;
    C_1174c50_2 fr8;
    if (m8 == 0) {
        goto L1174cc4;
    }
n1:;
    x24_1 = &mc;
    x23_1 = 0;
    x21_1 = x24_1;
L1174c88:;
    fr8.sub_1186820(71, (unsigned long)((unsigned long)((char*)x24_1 + (unsigned long)x21_1->m0)), x21_1);
    if ((unsigned long)__builtin_strcmp((char*)&fr8, (char*)x1) == 0) {
        goto L1174cc8;
    }
n2:;
    x23_1 = x23_1 + 1;
    x21_1 = x21_1 + 1;
    if (x23_1 < (unsigned long)m8) {
        goto L1174c88;
    }
L1174cc4:;
    x21_1 = nullptr;
L1174cc8:;
    return x21_1;
}
}

namespace at_1174e10 {
struct C_1174e10 {
    void f_1174e10(float s0, float s1);
    float m0;
};
void C_1174e10::f_1174e10(float s0, float s1) {
    float s2_1 = m0;
    float s0_1 = (s2_1 < s0 ? s0 : s2_1);
    if (s2_1 < s0 || s0_1 > s1) {
        m0 = (s0_1 > s1 ? s1 : s0_1);
    }
}
}

namespace at_1174f60 {
struct C_1174f60;
struct C_1174f60_1;
struct C_1174f60 {
    void sub_11520e0(void*);
    unsigned sub_1152100(void*, unsigned);
    void f_1174f60(void* x1, C_1174f60_1* x2, unsigned p3);
};
struct C_1174f60_1 {
    void sub_1154af0(void*, unsigned);
};
void C_1174f60::f_1174f60(void* x1, C_1174f60_1* x2, unsigned p3) {
    unsigned long x3 = p3;
    if (sub_1152100(x2, (unsigned)x3 & 255) >> 0 & 1) {
        x2->sub_1154af0(x1, (unsigned)x3);
    }
    sub_11520e0(x1);
}
}

namespace at_1174fc0 {
struct C_1174fc0;
struct C_1174fc0_1;
struct C_1174fc0 {
    void f_1174fc0(C_1174fc0_1* x1, float s0, float s1);
    void* m0;
    float m8;
    float mc;
};
struct C_1174fc0_1 {
    void* m0;
    unsigned m8;
    unsigned mc;
};
void C_1174fc0::f_1174fc0(C_1174fc0_1* x1, float s0, float s1) {
    x1->m0 = nullptr;
    x1->m8 = (unsigned)(int)s0;
    x1->mc = (unsigned)(int)s1;
    m0 = nullptr;
    m8 = s0;
    mc = s1;
}
}

namespace at_1174fe0 {
struct C_1174fe0_0;
struct C_1174fe0_1;
struct C_1174fe0_2;
struct C_1174fe0_0 {
    C_1174fe0_1* m0;
};
struct C_1174fe0_1 {
    C_1174fe0_2* m0;
};
struct C_1174fe0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void*, void*, void*, void*, void*);
};
extern C_1174fe0_0 data_1c95848;
void f_1174fe0(void* x0, void* x1, void* x2, void* x3, void* x4) {
    data_1c95848.m0->m0->v4(x0, x1, x2, x3, x4);
}
}

namespace at_1175180 {
struct C_1175180;
struct C_1175180_1;
struct C_1175180 {
    void sub_1148bd0(void*);
    void sub_1148be0(void*);
    void sub_1148bf0(void*);
    void sub_1148c00(void*);
    void sub_1148c10(unsigned);
    void sub_1148c20(unsigned);
    void f_1175180(C_1175180_1* x1);
    char _0[0x40];
    unsigned m40;
    unsigned m44;
    unsigned m48;
};
struct C_1175180_1 {
    void* sub_1148b00();
    void* sub_1148b10();
    void* sub_1148b50();
    void* sub_1148b60();
    unsigned sub_1148b80();
    unsigned sub_1148bb0();
    char _0[0x40];
    unsigned m40;
    unsigned m44;
    unsigned m48;
};
void sub_1148b50();
void sub_1148b60();
void* sub_1156cd0();
void lib___builtin_memcpy(void*, void*, void*) __asm__("__builtin_memcpy");
void C_1175180::f_1175180(C_1175180_1* x1) {
    m40 = x1->m40;
    m44 = x1->m44;
    m48 = x1->m48;
    sub_1148bf0(x1->sub_1148b50());
    sub_1148c00(x1->sub_1148b60());
    sub_1148c10(x1->sub_1148b80());
    sub_1148c20(x1->sub_1148bb0());
    ((void (*)(unsigned long))sub_1148b50)((unsigned long)x1);
    void* x21_1 = sub_1156cd0();
    void* x1_5 = x1->sub_1148b10();
    (unsigned long)__builtin_memcpy(x21_1, x1_5, (unsigned long)x1->sub_1148b50());
    sub_1148bd0(x21_1);
    ((void (*)(unsigned long))sub_1148b60)((unsigned long)x1);
    void* x21_2 = sub_1156cd0();
    void* x1_7 = x1->sub_1148b00();
    (unsigned long)__builtin_memcpy(x21_2, x1_7, (unsigned long)x1->sub_1148b60());
    sub_1148be0(x21_2);
}
}

namespace at_1175d20 {
struct C_1175d20 {
    unsigned sub_1148b90();
    void sub_1148bd0(void*);
    void sub_1148be0(void*);
    void sub_1175290();
    void* sub_1175da0();
    void* sub_1175f50();
    void* f_1175d20(void* x1, void* x2, void* x3);
};
extern char data_16e565c;
void* C_1175d20::f_1175d20(void* x1, void* x2, void* x3) {
    sub_1148bd0(x1);
    sub_1175290();
    sub_1148be0(x3);
    unsigned x0_4 = sub_1148b90();
    if (x0_4 != 2) {
        if (x0_4 == 1) {
            return sub_1175da0();
        }
        nn::detail::UnexpectedDefaultImpl((char const*)&data_16e565c, (char const*)&data_16e565c, 0);
        __builtin_unreachable();
    }
    return sub_1175f50();
}
}

namespace at_11760f0 {
struct C_11760f0;
struct C_11760f0_1;
struct C_11760f0 {
    void sub_1148bd0(void*);
    void sub_1148be0(void*);
    void sub_1148bf0(void*);
    void sub_1148c00(void*);
    void sub_1148c10(unsigned);
    void sub_1148c20(unsigned);
    void f_11760f0(C_11760f0_1* x1);
};
struct C_11760f0_1 {
    void* sub_1148b00();
    void* sub_1148b10();
    void* sub_1148b50();
    void* sub_1148b60();
    unsigned sub_1148b80();
    unsigned sub_1148bb0();
};
void sub_1148b50();
void sub_1148b60();
void* sub_1156cd0();
void lib___builtin_memcpy(void*, void*, void*) __asm__("__builtin_memcpy");
void C_11760f0::f_11760f0(C_11760f0_1* x1) {
    sub_1148bf0(x1->sub_1148b50());
    sub_1148c00(x1->sub_1148b60());
    sub_1148c10(x1->sub_1148b80());
    sub_1148c20(x1->sub_1148bb0());
    ((void (*)(unsigned long))sub_1148b50)((unsigned long)x1);
    void* x21_1 = sub_1156cd0();
    void* x1_5 = x1->sub_1148b10();
    (unsigned long)__builtin_memcpy(x21_1, x1_5, (unsigned long)x1->sub_1148b50());
    sub_1148bd0(x21_1);
    ((void (*)(unsigned long))sub_1148b60)((unsigned long)x1);
    void* x21_2 = sub_1156cd0();
    void* x1_7 = x1->sub_1148b00();
    (unsigned long)__builtin_memcpy(x21_2, x1_7, (unsigned long)x1->sub_1148b60());
    sub_1148be0(x21_2);
}
}

namespace at_1176af0 {
struct C_1176af0;
struct C_1176af0_1;
struct C_1176af0_3;
struct C_1176af0_2;
struct C_1176af0 {
    void f_1176af0();
    void* m0;
};
struct C_1176af0_1 {
    C_1176af0_2* m0;
};
struct C_1176af0_3 {
};
struct C_1176af0_2 {
    char _0[0x10];
    C_1176af0_3 m10;
};
void sub_1165690();
extern C_1176af0_1 data_1c958e8;
void C_1176af0::f_1176af0() {
    m0 = &data_1c958e8.m0->m10;
    sub_1165690();
}
}

namespace at_1176b10 {
struct C_1176b10;
struct C_1176b10_1;
struct C_1176b10_3;
struct C_1176b10_2;
struct C_1176b10 {
    void f_1176b10();
    void* m0;
};
struct C_1176b10_1 {
    C_1176b10_2* m0;
};
struct C_1176b10_3 {
};
struct C_1176b10_2 {
    char _0[0x10];
    C_1176b10_3 m10;
};
void sub_1165690();
extern C_1176b10_1 data_1c958e8;
void C_1176b10::f_1176b10() {
    m0 = &data_1c958e8.m0->m10;
    sub_1165690();
    ::operator delete(this);
}
}

namespace at_1176c70 {
unsigned long f_1176c70(unsigned long x0, unsigned p1) {
    return (unsigned long)*(unsigned*)((char*)(x0 + ((long)(int)p1 << 2)) + 232);
}
}

namespace at_1176c90 {
unsigned long f_1176c90(unsigned long x0, unsigned p1) {
    unsigned long x1 = p1;
    unsigned x8_2 = ((int)x1 < 0 ? (unsigned)x1 + 3 : (unsigned)x1);
    return (unsigned long)*(unsigned char*)((char*)(x0 + ((long)((int)x8_2 >> 2) << 2) + (long)(int)((unsigned)x1 - (x8_2 & 0xfffffffc))) + 232);
}
}

namespace at_1176cc0 {
void f_1176cc0(unsigned long x0, unsigned p1, unsigned p2) {
    unsigned long x1 = p1;
    unsigned x8_2 = ((int)x1 < 0 ? (unsigned)x1 + 3 : (unsigned)x1);
    *(unsigned char*)((char*)(x0 + ((long)((int)x8_2 >> 2) << 2) + (long)(int)((unsigned)x1 - (x8_2 & 0xfffffffc))) + 232) = p2;
}
}

namespace at_1176cf0 {
struct C_1176cf0 {
    unsigned f_1176cf0();
    char _0[0x109];
    unsigned char m109;
};
unsigned C_1176cf0::f_1176cf0() {
    return m109 + 1;
}
}

namespace at_1177d50 {
struct C_1177d50;
struct C_1177d50_1;
struct C_1177d50_2;
struct C_1177d50 {
    void sub_1177960(void*, void*);
    void sub_1177c00(void*, void*);
    void f_1177d50(C_1177d50_1* x1, void* x2);
    char _0[0x10a];
    unsigned char m10a;
    char _10b[0x1d];
    unsigned m128;
};
struct C_1177d50_1 {
    char _0[0xc8];
    C_1177d50_2* mc8;
};
struct C_1177d50_2 {
    unsigned char m0;
};
void C_1177d50::f_1177d50(C_1177d50_1* x1, void* x2) {
    if (!((unsigned long)x1->mc8->m0 >> 1 & 1)) {
        if (m10a >> 1 & 1 || m128 != 0) {
            sub_1177960(x1, x2);
            return;
        }
        sub_1177c00(x1, x2);
        return;
    }
}
}

namespace at_117a0a0 {
struct C_117a0a0;
struct C_117a0a0_1;
struct C_117a0a0_3;
struct C_117a0a0_2;
struct C_117a0a0 {
    void f_117a0a0();
    void* m0;
};
struct C_117a0a0_1 {
    C_117a0a0_2* m0;
};
struct C_117a0a0_3 {
};
struct C_117a0a0_2 {
    char _0[0x10];
    C_117a0a0_3 m10;
};
void sub_1165690();
extern C_117a0a0_1 data_1c95b38;
void C_117a0a0::f_117a0a0() {
    m0 = &data_1c95b38.m0->m10;
    sub_1165690();
}
}

namespace at_117a0c0 {
struct C_117a0c0;
struct C_117a0c0_1;
struct C_117a0c0_3;
struct C_117a0c0_2;
struct C_117a0c0 {
    void f_117a0c0();
    void* m0;
};
struct C_117a0c0_1 {
    C_117a0c0_2* m0;
};
struct C_117a0c0_3 {
};
struct C_117a0c0_2 {
    char _0[0x10];
    C_117a0c0_3 m10;
};
void sub_1165690();
extern C_117a0c0_1 data_1c95b38;
void C_117a0c0::f_117a0c0() {
    m0 = &data_1c95b38.m0->m10;
    sub_1165690();
    ::operator delete(this);
}
}

namespace at_117a160 {
struct C_117a160 {
    void f_117a160();
    char _0[0xdd];
    unsigned char mdd;
};
void C_117a160::f_117a160() {
    mdd = mdd | 1;
}
}

namespace at_117f530 {
struct C_117f530;
struct C_117f530_1;
struct C_117f530_3;
struct C_117f530_2;
struct C_117f530 {
    void f_117f530();
    void* m0;
};
struct C_117f530_1 {
    C_117f530_2* m0;
};
struct C_117f530_3 {
};
struct C_117f530_2 {
    char _0[0x10];
    C_117f530_3 m10;
};
extern C_117f530_1 data_1c95b48;
void C_117f530::f_117f530() {
    m0 = &data_1c95b48.m0->m10;
}
}

namespace at_117f5c0 {
struct C_117f5c0 {
    void f_117f5c0();
    char _0[0x28];
    void* m28;
};
void C_117f5c0::f_117f5c0() {
    if (m28) {
        m28 = nullptr;
    }
}
}

namespace at_117f6e0 {
struct C_117f6e0;
struct C_117f6e0_1;
struct C_117f6e0 {
    unsigned long f_117f6e0();
    char _0[0x20];
    C_117f6e0_1* m20;
};
struct C_117f6e0_1 {
    char _0[0x18];
    unsigned m18;
};
unsigned long C_117f6e0::f_117f6e0() {
    return (unsigned long)m20->m18;
}
}

namespace at_117f7a0 {
struct C_117f7a0;
struct C_117f7a0_1;
struct C_117f7a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned v6(unsigned);
    unsigned f_117f7a0();
    char _8[0x18];
    C_117f7a0_1* m20;
};
struct C_117f7a0_1 {
    char _0[0x18];
    unsigned m18;
};
unsigned C_117f7a0::f_117f7a0() {
    unsigned x19_1;
    if (m20->m18 != 0) {
        unsigned x21_1 = 0;
        x19_1 = 1;
        do {
            unsigned x0_2 = v6(x21_1);
            x21_1 = x21_1 + 1;
            x19_1 = x0_2 + x19_1;
        } while (x21_1 < m20->m18);
    } else {
        x19_1 = 1;
    }
    return x19_1;
}
}

namespace at_117fb40 {
struct C_117fb40;
struct C_117fb40_1;
struct C_117fb40 {
    unsigned f_117fb40();
    char _0[0x20];
    C_117fb40_1* m20;
};
struct C_117fb40_1 {
    char _0[0x1];
    unsigned char m1;
};
unsigned C_117fb40::f_117fb40() {
    return m20->m1 >> 1 & 1;
}
}

namespace at_117fc10 {
struct C_117fc10 {
    unsigned long f_117fc10();
    char _0[0x30];
    float m30;
    float m34;
};
unsigned long C_117fc10::f_117fc10() {
    float s0_1 = m30;
    float s1_1 = m34;
    float s0_6 = acosf(-2.0f / ((s1_1 > s0_1 ? s1_1 : s0_1) * 0.5f) + 1.0f);
    if (s0_6 > 0.0f) {
        return (unsigned long)(((unsigned)(int)(*(float*)&nn::util::FloatPi / s0_6) << 2) + 4);
    }
    return 4;
}
}

}
// family 0x1170e70 _ZN3per10at_1170e709C_1170e709f_1170e70EPNS0_11C_1170e70_3E
// family 0x1171060 _ZN3per10at_11710609C_11710609f_1171060Ev
// family 0x1171080 _ZN3per10at_11710809C_11710809f_1171080Ev
// family 0x11710a0 _ZN3per10at_11710a09C_11710a09f_11710a0Ev
// family 0x11711a0 _ZN3per10at_11711a09C_11711a09f_11711a0Ev
// family 0x11723f0 _ZN3per10at_11723f09C_11723f09f_11723f0EPNS0_11C_11723f0_3EPNS0_11C_11723f0_4E
// family 0x1172490 _ZN3per10at_11724909C_11724909f_1172490EPvj
// family 0x11739d0 _ZN3per10at_11739d09C_11739d09f_11739d0EPv
// family 0x1173a30 _ZN3per10at_1173a309C_1173a309f_1173a30Ev
// family 0x1173a50 _ZN3per10at_1173a509C_1173a509f_1173a50Ev
// family 0x1173ac0 _ZN3per10at_1173ac09C_1173ac09f_1173ac0Ev
// family 0x1173c60 _ZN3per10at_1173c609C_1173c609f_1173c60EPv
// family 0x1173e40 _ZN3per10at_1173e409C_1173e409f_1173e40Ev
// family 0x1173e80 _ZN3per10at_1173e809C_1173e809f_1173e80Ev
// family 0x1173ee0 _ZN3per10at_1173ee09C_1173ee09f_1173ee0Ev
// family 0x1173fd0 _ZN3per10at_1173fd09C_1173fd09f_1173fd0Ev
// family 0x1174000 _ZN3per10at_11740009f_1174000Ev
// family 0x11741d0 _ZN3per10at_11741d09C_11741d09f_11741d0EPvj
// family 0x1174970 _ZN3per10at_11749709C_11749709f_1174970Ev
// family 0x11749a0 _ZN3per10at_11749a09f_11749a0EPNS0_11C_11749a0_0E
// family 0x1174b90 _ZN3per10at_1174b909C_1174b909f_1174b90EPNS0_11C_1174b90_1E
// family 0x1174bd0 _ZN3per10at_1174bd09f_1174bd0EPNS0_11C_1174bd0_1EPv
// family 0x1174c50 _ZN3per10at_1174c509C_1174c509f_1174c50EPv
// family 0x1174e10 _ZN3per10at_1174e109C_1174e109f_1174e10Eff
// family 0x1174f60 _ZN3per10at_1174f609C_1174f609f_1174f60EPvPNS0_11C_1174f60_1Ej
// family 0x1174fc0 _ZN3per10at_1174fc09C_1174fc09f_1174fc0EPNS0_11C_1174fc0_1Eff
// family 0x1174fe0 _ZN3per10at_1174fe09f_1174fe0EPvS1_S1_S1_S1_
// family 0x1175180 _ZN3per10at_11751809C_11751809f_1175180EPNS0_11C_1175180_1E
// family 0x1175d20 _ZN3per10at_1175d209C_1175d209f_1175d20EPvS2_S2_
// family 0x11760f0 _ZN3per10at_11760f09C_11760f09f_11760f0EPNS0_11C_11760f0_1E
// family 0x1176af0 _ZN3per10at_1176af09C_1176af09f_1176af0Ev
// family 0x1176b10 _ZN3per10at_1176b109C_1176b109f_1176b10Ev
// family 0x1176c70 _ZN3per10at_1176c709f_1176c70Emj
// family 0x1176c90 _ZN3per10at_1176c909f_1176c90Emj
// family 0x1176cc0 _ZN3per10at_1176cc09f_1176cc0Emjj
// family 0x1176cf0 _ZN3per10at_1176cf09C_1176cf09f_1176cf0Ev
// family 0x1177d50 _ZN3per10at_1177d509C_1177d509f_1177d50EPNS0_11C_1177d50_1EPv
// family 0x117a0a0 _ZN3per10at_117a0a09C_117a0a09f_117a0a0Ev
// family 0x117a0c0 _ZN3per10at_117a0c09C_117a0c09f_117a0c0Ev
// family 0x117a160 _ZN3per10at_117a1609C_117a1609f_117a160Ev
// family 0x117f530 _ZN3per10at_117f5309C_117f5309f_117f530Ev
// family 0x117f5c0 _ZN3per10at_117f5c09C_117f5c09f_117f5c0Ev
// family 0x117f6e0 _ZN3per10at_117f6e09C_117f6e09f_117f6e0Ev
// family 0x117f7a0 _ZN3per10at_117f7a09C_117f7a09f_117f7a0Ev
// family 0x117fb40 _ZN3per10at_117fb409C_117fb409f_117fb40Ev
// family 0x117fc10 _ZN3per10at_117fc109C_117fc109f_117fc10Ev
