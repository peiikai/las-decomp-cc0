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
namespace nn { namespace util {
IMPORT void ConvertCharacterUtf8ToUtf32(unsigned int*, char const*) noexcept;
}}

namespace per {
namespace at_1120f70 {
void f_1120f70(void* x0, void* x1, void* x2) {
    ((void (*)(unsigned long, unsigned long, unsigned long))x1)((unsigned long)((char*)x0 + 7872), (unsigned long)((char*)x0 + 7464), (unsigned long)x2);
}
}

namespace at_1121ee0 {
struct C_1121ee0;
struct C_1121ee0_1;
struct C_1121ee0 {
    void f_1121ee0(unsigned p1);
    char _0[0x30];
    C_1121ee0_1* m30;
};
struct C_1121ee0_1 {
    void sub_1123a10(unsigned);
};
void C_1121ee0::f_1121ee0(unsigned p1) {
    C_1121ee0_1* x0_1 = m30;
    if (x0_1) {
        x0_1->sub_1123a10(1 << p1);
        return;
    }
}
}

namespace at_1123a60 {
struct C_1123a60;
struct C_1123a60_1;
struct C_1123a60 {
    void sub_111a0d0();
    void f_1123a60();
    char _0[0x3c];
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    unsigned m50;
    char _54[0x4];
    void* m58;
    unsigned m60;
};
struct C_1123a60_1 {
    void* m0;
};
extern C_1123a60_1 data_1c94590;
void C_1123a60::f_1123a60() {
    sub_111a0d0();
    m3c = 2139095039;
    m40 = 0;
    m44 = 0;
    m48 = 0;
    m4c = 4;
    m50 = 0;
    m58 = data_1c94590.m0;
    m60 = 16777216;
}
}

namespace at_1123ac0 {
struct C_1123ac0;
struct C_1123ac0_1;
struct C_1123ac0 {
    float f_1123ac0();
    char _0[0x10];
    float m10;
    char _14[0x14];
    C_1123ac0_1* m28;
    char _30[0x14];
    float m44;
};
struct C_1123ac0_1 {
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
    virtual unsigned v11();
};
float C_1123ac0::f_1123ac0() {
    float s0_1;
    C_1123ac0_1* x0_1 = m28;
    if (x0_1) {
        s0_1 = (float)(int)x0_1->v11();
    } else {
        s0_1 = 0.0f;
    }
    return s0_1 * m10 + m44;
}
}

namespace at_1123b10 {
struct C_1123b10;
struct C_1123b10_1;
struct C_1123b10 {
    void sub_1123b50(void*, void*, unsigned);
    float f_1123b10(void* x1, unsigned p2);
};
struct C_1123b10_1 {
    void* m0;
    void* m8;
};
float C_1123b10::f_1123b10(void* x1, unsigned p2) {
    C_1123b10_1 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    sub_1123b50(&fr0, x1, p2);
    return *(float*)((char*)&fr0 + 8) - *(float*)&fr0;
}
}

namespace at_11251a0 {
struct C_11251a0_0;
struct C_11251a0_1;
struct C_11251a0_2;
struct C_11251a0_0 {
    void sub_111eee0();
};
struct C_11251a0_1 {
    unsigned char m0;
};
struct C_11251a0_2 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_11251a0_0 slot_1c94590;
extern __attribute__((visibility("default"))) C_11251a0_1 slot_1c94598;
extern __attribute__((visibility("default"))) C_11251a0_2 slot_1c945a0;
void f_11251a0() {
    if (!(slot_1c94598.m0 >> 0 & 1)) {
        slot_1c94590.sub_111eee0();
        slot_1c945a0.sub_00001c0(&slot_1c94590, &data_1b50000);
        *(void**)&slot_1c94598 = (void*)1;
    }
}
}

namespace at_1125200 {
struct C_1125200_0;
struct C_1125200_1;
struct C_1125200_2;
struct C_1125200_0 {
    unsigned char m0;
};
struct C_1125200_1 {
    void sub_111eee0();
    void* m0;
};
struct C_1125200_2 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_1125200_0 slot_1c945a8;
extern __attribute__((visibility("default"))) C_1125200_1 slot_1c945b0;
extern __attribute__((visibility("default"))) char slot_1c945b8;
extern __attribute__((visibility("default"))) C_1125200_2 slot_1c945c0;
void f_1125200() {
    if (!(slot_1c945a8.m0 >> 0 & 1)) {
        slot_1c945b0.sub_111eee0();
        slot_1c945b0.m0 = ((char*)&slot_1c945b8 + 16);
        slot_1c945c0.sub_00001c0(&slot_1c945b0, &data_1b50000);
        *(void**)&slot_1c945a8 = (void*)1;
    }
}
}

namespace at_1125270 {
struct C_1125270;
struct C_1125270_1;
struct C_1125270 {
    void sub_111a0d0();
    void f_1125270();
    char _0[0x3c];
    unsigned m3c;
    unsigned m40;
    unsigned m44;
    unsigned m48;
    unsigned m4c;
    unsigned m50;
    char _54[0x4];
    void* m58;
    unsigned m60;
};
struct C_1125270_1 {
    void* m0;
};
extern C_1125270_1 data_1c945c8;
void C_1125270::f_1125270() {
    sub_111a0d0();
    m3c = 2139095039;
    m40 = 0;
    m44 = 0;
    m48 = 0;
    m4c = 4;
    m50 = 0;
    m58 = data_1c945c8.m0;
    m60 = 16777216;
}
}

namespace at_1126990 {
struct C_1126990_0;
struct C_1126990_1;
struct C_1126990_2;
struct C_1126990_0 {
    void sub_111f290();
};
struct C_1126990_1 {
    unsigned char m0;
};
struct C_1126990_2 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_1126990_0 slot_1c945c8;
extern __attribute__((visibility("default"))) C_1126990_1 slot_1c945d0;
extern __attribute__((visibility("default"))) C_1126990_2 slot_1c945d8;
void f_1126990() {
    if (!(slot_1c945d0.m0 >> 0 & 1)) {
        slot_1c945c8.sub_111f290();
        slot_1c945d8.sub_00001c0(&slot_1c945c8, &data_1b50000);
        *(void**)&slot_1c945d0 = (void*)1;
    }
}
}

namespace at_11269f0 {
struct C_11269f0_0;
struct C_11269f0_1;
struct C_11269f0_2;
struct C_11269f0_0 {
    unsigned char m0;
};
struct C_11269f0_1 {
    void sub_111f290();
    void* m0;
};
struct C_11269f0_2 {
    void sub_00001c0(void*, void*);
};
extern char data_1b50000;
extern __attribute__((visibility("default"))) C_11269f0_0 slot_1c945e0;
extern __attribute__((visibility("default"))) C_11269f0_1 slot_1c945e8;
extern __attribute__((visibility("default"))) char slot_1c945f0;
extern __attribute__((visibility("default"))) C_11269f0_2 slot_1c945f8;
void f_11269f0() {
    if (!(slot_1c945e0.m0 >> 0 & 1)) {
        slot_1c945e8.sub_111f290();
        slot_1c945e8.m0 = ((char*)&slot_1c945f0 + 16);
        slot_1c945f8.sub_00001c0(&slot_1c945e8, &data_1b50000);
        *(void**)&slot_1c945e0 = (void*)1;
    }
}
}

namespace at_1126b40 {
struct C_1126b40 {
    void sub_1126c60(void*, void*, void*);
    void f_1126b40(void* x1, void* x2);
};
void C_1126b40::f_1126b40(void* x1, void* x2) {
    sub_1126c60(x1, x2, nullptr);
}
}

namespace at_1126b50 {
struct C_1126b50 {
    void sub_1126c60(unsigned, void*, void*);
    void f_1126b50(void* x1, void* x2, unsigned p3);
};
void C_1126b50::f_1126b50(void* x1, void* x2, unsigned p3) {
    sub_1126c60(p3, x2, x1);
}
}

namespace at_1126d00 {
struct C_1126d00_0;
struct C_1126d00_1;
struct C_1126d00_2;
struct C_1126d00_5;
struct C_1126d00_3;
struct C_1126d00_4;
struct C_1126d00_0 {
    unsigned m0;
};
struct C_1126d00_1 {
    unsigned m0;
};
struct C_1126d00_2 {
    C_1126d00_3* m0;
};
struct C_1126d00_5 {
};
struct C_1126d00_3 {
    unsigned char m0;
    char _1[0x3];
    unsigned short m4;
    char _6[0x6];
    C_1126d00_5 mc;
};
struct C_1126d00_4 {
    unsigned char m0;
};
void lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(void*, void*, void*) noexcept __asm__("_ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc");
void* f_1126d00(void* x0, C_1126d00_4* x1, C_1126d00_3* x2) {
    unsigned x8_6;
    unsigned frc_; C_1126d00_0& frc = *(C_1126d00_0*)&frc_;
    unsigned fr8_; C_1126d00_1& fr8 = *(C_1126d00_1*)&fr8_;
    C_1126d00_2 fr0;
    fr0.m0 = x2;
    frc.m0 = 0;
    lib__ZN2nn4util30PickOutCharacterFromUtf8StringEPcPPKc(&frc, &fr0, x2);
    fr8.m0 = 0;
    nn::util::ConvertCharacterUtf8ToUtf32((unsigned int*)&fr8, (char const*)&frc);
    if ((fr8.m0 | 1) == 15) {
        if ((x2->m0 & 0xfffffffe & 255) == 14 && x2) {
            x8_6 = x2->m4;
            if (x8_6 != 0) {
                x8_6 = 0;
            } else {
                fr0.m0 = (C_1126d00_3*)&x2->mc;
            }
L1126d78:;
            x1->m0 = x8_6;
        }
    } else {
        x8_6 = 1;
        goto L1126d78;
    }
    return fr0.m0;
}
}

namespace at_11270c0 {
struct C_11270c0_0;
struct C_11270c0_2;
struct C_11270c0_3;
struct C_11270c0_1;
struct C_11270c0_0 {
    unsigned char m0;
};
struct C_11270c0_2 {
};
struct C_11270c0_3 {
};
struct C_11270c0_1 {
    unsigned short m0;
    C_11270c0_2 m2;
    char _3[0x1];
    unsigned short m4;
    char _6[0x6];
    C_11270c0_3 mc;
};
unsigned long f_11270c0(void* x0, C_11270c0_0* x1, C_11270c0_1* x2) {
    unsigned long x0_2;
    unsigned x8_1;
    unsigned x8_3;
    x8_1 = x2->m0;
    x0_2 = (unsigned long)&x2->m2;
    if ((x8_1 | 1) != 15) {
        goto L11270f8;
    }
n1:;
    if ((x8_1 & 65534) != 14) {
        goto L1127100;
    }
n2:;
    x8_3 = 0;
    x0_2 = (unsigned long)((x2->m4 == 0 ? (char*)&x2->mc : (char*)x0_2));
    goto L11270fc;
L11270f8:;
    x8_3 = 1;
L11270fc:;
    x1->m0 = x8_3;
L1127100:;
    return x0_2;
}
}

namespace at_112a940 {
struct C_112a940 {
    void f_112a940(unsigned p1);
    char _0[0x32];
    unsigned short m32;
    char _34[0x14];
    unsigned long m48;
};
void sub_1129310(unsigned long, unsigned);
void C_112a940::f_112a940(unsigned p1) {
    unsigned long x22_1 = 0;
    while (x22_1 < (unsigned long)m32) {
        sub_1129310((unsigned long)((unsigned long)((char*)m48 + x22_1 * 128)), p1);
        x22_1 = x22_1 + 1;
    }
}
}

}
// family 0x1120f70 _ZN3per10at_1120f709f_1120f70EPvS1_S1_
// family 0x1121ee0 _ZN3per10at_1121ee09C_1121ee09f_1121ee0Ej
// family 0x1123a60 _ZN3per10at_1123a609C_1123a609f_1123a60Ev
// family 0x1123ac0 _ZN3per10at_1123ac09C_1123ac09f_1123ac0Ev
// family 0x1123b10 _ZN3per10at_1123b109C_1123b109f_1123b10EPvj
// family 0x11251a0 _ZN3per10at_11251a09f_11251a0Ev
// family 0x1125200 _ZN3per10at_11252009f_1125200Ev
// family 0x1125270 _ZN3per10at_11252709C_11252709f_1125270Ev
// family 0x1126990 _ZN3per10at_11269909f_1126990Ev
// family 0x11269f0 _ZN3per10at_11269f09f_11269f0Ev
// family 0x1126b40 _ZN3per10at_1126b409C_1126b409f_1126b40EPvS2_
// family 0x1126b50 _ZN3per10at_1126b509C_1126b509f_1126b50EPvS2_j
// family 0x1126d00 _ZN3per10at_1126d009f_1126d00EPvPNS0_11C_1126d00_4EPNS0_11C_1126d00_3E
// family 0x11270c0 _ZN3per10at_11270c09f_11270c0EPvPNS0_11C_11270c0_0EPNS0_11C_11270c0_1E
// family 0x112a940 _ZN3per10at_112a9409C_112a9409f_112a940Ej
