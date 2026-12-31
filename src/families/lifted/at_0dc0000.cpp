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
namespace at_dc0550 {
struct C_dc0550_4;
struct C_dc0550_3;
struct C_dc0550_2;
struct C_dc0550;
struct C_dc0550_1;
struct C_dc0550_4 {
    void sub_0d28640();
};
struct C_dc0550_3 {
    void sub_0d285d0();
};
struct C_dc0550_2 {
};
struct C_dc0550 {
    void f_dc0550();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dc0550_2 m40;
    char _41[0x1f];
    C_dc0550_1* m60;
    char _68[0x1b8];
    C_dc0550_3 m220;
    char _221[0x5f];
    void* m280;
    char _288[0x8];
    C_dc0550_4 m290;
    char _291[0x27];
    Owner* m2b8;
    char _2c0[0x18];
    Owner* m2d8;
    char _2e0[0x8];
    Owner* m2e8;
};
struct C_dc0550_1 {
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
extern char data_1c1cf50;
void C_dc0550::f_dc0550() {
    Owner* x20_1 = m2e8;
    m0 = &data_1c1cf50;
    m8 = ((char*)&data_1c1cf50 + 168);
    if (x20_1) {
        x20_1->__release_shared();
    }
    Owner* x20_2 = m2d8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    Owner* x0_1 = m2b8;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m280 = &data_1c1b3d0;
    m290.sub_0d28640();
    m220.sub_0d285d0();
    C_dc0550_1* x0_4p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_4p) {
        if (x0_4p) {
            x0_4p->v5();
        }
    } else {
        x0_4p->v4();
    }
    void* x0_5 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (!x0_5) {
        return;
    }
    m18 = x0_5;
    ::operator delete(x0_5);
}
}

namespace at_dc06c0 {
struct C_dc06c0_2;
struct C_dc06c0;
struct C_dc06c0_1;
struct C_dc06c0_2 {
    void sub_0dc1b60();
};
struct C_dc06c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(void*, void*);
    void f_dc06c0(C_dc06c0_1* x1);
    char _8[0x28];
    C_dc06c0_2 m30;
};
struct C_dc06c0_1 {
    void sub_0d343e0();
    char _0[0x1600];
    void* m1600;
    void* m1608;
    char _1610[0x8];
    void* m1618;
    void* m1620;
};
void C_dc06c0::f_dc06c0(C_dc06c0_1* x1) {
    auto v_1_ = x1->m1608;
    auto v_2_ = x1->m1600;
    auto v_3_ = x1->m1618;
    auto v_4_ = x1->m1620;
    if (v_1_ != v_2_ || (unsigned long)v_4_ != (unsigned long)v_3_) {
        v7(&x1->m1600, &x1->m1618);
        x1->sub_0d343e0();
    }
    m30.sub_0dc1b60();
}
}

namespace at_dc1b40 {
struct C_dc1b40 {
    void f_dc1b40(void* x1, unsigned p2);
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0x2c2];
    unsigned m300;
};
void C_dc1b40::f_dc1b40(void* x1, unsigned p2) {
    if (m3d == 5) {
        m300 = p2 & 255;
    }
}
}

namespace at_dc26e0 {
struct C_dc26e0;
struct C_dc26e0_1;
struct C_dc26e0_2;
struct C_dc26e0 {
    unsigned f_dc26e0(C_dc26e0_2* x1);
    char _0[0x8];
    C_dc26e0_1* m8;
};
struct C_dc26e0_1 {
    char _0[0x221];
    unsigned char m221;
    char _222[0x12];
    unsigned m234;
};
struct C_dc26e0_2 {
    char _0[0x1ad8];
    unsigned m1ad8;
};
unsigned C_dc26e0::f_dc26e0(C_dc26e0_2* x1) {
    C_dc26e0_1* x8_1 = m8;
    if (x8_1->m221 == 0) {
        return 0;
    }
    x1->m1ad8 = x8_1->m234;
    return x8_1->m221 != 0;
}
}

namespace at_dc28b0 {
struct C_dc28b0;
struct C_dc28b0_1;
struct C_dc28b0_2;
struct C_dc28b0 {
    unsigned f_dc28b0(C_dc28b0_1* x1);
    char _0[0x8];
    C_dc28b0_2* m8;
};
struct C_dc28b0_1 {
    char _0[0x1ad4];
    unsigned m1ad4;
};
struct C_dc28b0_2 {
    char _0[0x22b];
    unsigned char m22b;
};
unsigned C_dc28b0::f_dc28b0(C_dc28b0_1* x1) {
    if (m8->m22b == 0) {
        return 0;
    }
    x1->m1ad4 = 2;
    return 1;
}
}

namespace at_dc2c10 {
struct C_dc2c10_8;
struct C_dc2c10_7;
struct C_dc2c10_6;
struct C_dc2c10_5;
struct C_dc2c10_4;
struct C_dc2c10_3;
struct C_dc2c10_2;
struct C_dc2c10;
struct C_dc2c10_1;
struct C_dc2c10_8 {
};
struct C_dc2c10_7 {
    void sub_0d28640();
};
struct C_dc2c10_6 {
    void sub_0d28640();
};
struct C_dc2c10_5 {
    void sub_0d28640();
};
struct C_dc2c10_4 {
    void sub_0d28640();
};
struct C_dc2c10_3 {
    void sub_0d28640();
};
struct C_dc2c10_2 {
    void sub_0d28640();
};
struct C_dc2c10 {
    void f_dc2c10();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dc2c10_2 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_dc2c10_3 m68;
    char _69[0x17];
    void* m80;
    char _88[0x8];
    C_dc2c10_4 m90;
    char _91[0x17];
    void* ma8;
    char _b0[0x8];
    C_dc2c10_5 mb8;
    char _b9[0x17];
    void* md0;
    char _d8[0x8];
    C_dc2c10_6 me0;
    char _e1[0x17];
    void* mf8;
    char _100[0x8];
    C_dc2c10_7 m108;
    char _109[0x17];
    C_dc2c10_8 m120;
    char _121[0x1f];
    C_dc2c10_1* m140;
};
struct C_dc2c10_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1d1f0;
void C_dc2c10::f_dc2c10() {
    m0 = &data_1c1d1f0;
    m8 = ((char*)&data_1c1d1f0 + 168);
    void* x8_3 = &m120;
    C_dc2c10_1* x0_1p = m140;
    if ((void*)x8_3 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    mf8 = &data_1c1b3d0;
    m108.sub_0d28640();
    md0 = &data_1c1b3d0;
    me0.sub_0d28640();
    ma8 = &data_1c1b3d0;
    mb8.sub_0d28640();
    m80 = &data_1c1b3d0;
    m90.sub_0d28640();
    m58 = &data_1c1b3d0;
    m68.sub_0d28640();
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_8 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_8) {
        m18 = x0_8;
        ::operator delete(x0_8);
        return;
    }
}
}

namespace at_dc6430 {
struct C_dc6430_3;
struct C_dc6430;
struct C_dc6430_1;
struct C_dc6430_2;
struct C_dc6430_4;
struct C_dc6430_3 {
    void sub_0d95980(void*);
};
struct C_dc6430 {
    void f_dc6430(C_dc6430_2* x1, unsigned p2);
    char _0[0x150];
    C_dc6430_3 m150;
    char _151[0x20];
    unsigned char m171;
    unsigned char m172;
    unsigned char m173;
    char _174[0x1];
    unsigned char m175;
    char _176[0x3];
    unsigned char m179;
    char _17a[0x2];
    unsigned char m17c;
    char _17d[0x2];
    unsigned char m17f;
};
struct C_dc6430_1 {
    unsigned short m0;
    char _2[0x2];
};
struct C_dc6430_2 {
    char _0[0x1ba8];
    C_dc6430_4* m1ba8;
};
struct C_dc6430_4 {
    unsigned char m0;
};
void C_dc6430::f_dc6430(C_dc6430_2* x1, unsigned p2) {
    unsigned short frc_; C_dc6430_1& frc = *(C_dc6430_1*)&frc_;
    frc.m0 = p2;
    if (m172 == 0 && m171 == 0 && m173 == 0 && m175 == 0 && m179 == 0 && m17c == 0 && m17f == 0 && x1->m1ba8->m0 != 0) {
        m150.sub_0d95980(&frc);
    }
}
}

namespace at_dc64a0 {
struct C_dc64a0_0;
struct C_dc64a0_1;
struct C_dc64a0_0 {
    char _0[0x214];
    unsigned m214;
};
struct C_dc64a0_1 {
    char _0[0x15f0];
    unsigned char m15f0;
};
void sub_0dc65e0(unsigned, void*);
unsigned long f_dc64a0(C_dc64a0_0* x0, C_dc64a0_1* x1) {
    x0->m214 = 1056964608;
    *(float*)&x0->m214 = (x1->m15f0 == 0 ? 0.5f : 1.0f);
    sub_0dc65e0((unsigned)(unsigned long)x0, x1);
    return 1;
}
}

namespace at_dc65a0 {
struct C_dc65a0 {
    void f_dc65a0(void* x1, unsigned p2);
    char _0[0x1d4];
    float m1d4;
    char _1d8[0x54];
    unsigned char m22c;
    char _22d[0xf];
    unsigned m23c;
};
void C_dc65a0::f_dc65a0(void* x1, unsigned p2) {
    if (m22c == 1 || m1d4 <= 0.0f) {
        m23c = p2 & 255;
    }
}
}

namespace at_dc6c00 {
struct C_dc6c00;
struct C_dc6c00_2;
struct C_dc6c00_1;
struct C_dc6c00 {
    float f_dc6c00(float s0);
    char _0[0x200];
    float m200;
    char _204[0x1f];
    unsigned char m223;
    char _224[0x2];
    unsigned char m226;
    char _227[0x9];
    int m230;
};
struct C_dc6c00_2 {
};
struct C_dc6c00_1 {
    char _0[0x4];
    C_dc6c00_2 m4;
};
extern C_dc6c00_1 data_1701234;
extern char data_170123c;
extern char data_170126c;
extern char data_1c1d450;
extern char data_1c1d480;
float C_dc6c00::f_dc6c00(float s0) {
    C_dc6c00_1* x10_3;
    void* x9_3;
    float s0_1 = m200 + s0;
    unsigned long x8_1 = (long)m230;
    m200 = s0_1;
    if ((unsigned)x8_1 <= 5) {
        unsigned long x10_1 = x8_1 << 3;
        x9_3 = *(void**)((char*)&data_1c1d450 + x10_1);
        x10_3 = *(C_dc6c00_1**)((char*)&data_1c1d480 + x10_1);
    } else {
        x10_3 = &data_1701234;
        x9_3 = &x10_3->m4;
    }
    float s0_2 = s0_1 * (s0_1 * (*(float*)(m223 == 0 ? x10_3 : x9_3) * -0.5f));
    float s0_3;
    if (m226 == 0) s0_3 = s0_2; else s0_3 = s0_2 * 0.8999999761581421f;
    float t4 = s0_3;
    if (t4 < 0.0f) {
        float s0_4 = (t4 > 0.0f ? s0_3 : -s0_3);
        float s1_8 = *(float*)(((unsigned)x8_1 | 4) == 5 ? (char*)&data_170126c : (char*)&data_170123c);
        s0_3 = -(s0_4 < s1_8 ? s0_4 : s1_8);
    }
    return s0_3;
}
}

namespace at_dc6da0 {
struct C_dc6da0_1;
struct C_dc6da0;
struct C_dc6da0_1 {
    void sub_0d94040(void*);
};
struct C_dc6da0 {
    void sub_0dc6f30();
    void f_dc6da0(void* x1);
    char _0[0x150];
    C_dc6da0_1 m150;
    char _151[0xda];
    unsigned char m22b;
    char _22c[0x4];
    unsigned m230;
};
void C_dc6da0::f_dc6da0(void* x1) {
    m150.sub_0d94040(x1);
    if ((m230 & 0xfffffffe) == 2 || m22b != 0) {
        return;
    }
    sub_0dc6f30();
}
}

namespace at_dc6df0 {
struct C_dc6df0_1;
struct C_dc6df0;
struct C_dc6df0_1 {
    unsigned sub_0d954d0();
};
struct C_dc6df0 {
    void sub_0dc6f30();
    void f_dc6df0();
    char _0[0x150];
    C_dc6df0_1 m150;
    char _151[0xda];
    unsigned char m22b;
    char _22c[0x4];
    unsigned m230;
};
void C_dc6df0::f_dc6df0() {
    if (!(m150.sub_0d954d0() >> 0 & 1) || (m230 & 0xfffffffe) == 2 || m22b != 0) {
        return;
    }
    sub_0dc6f30();
}
}

namespace at_dc6e40 {
struct C_dc6e40_1;
struct C_dc6e40;
struct C_dc6e40_1 {
    void sub_0d956d0();
};
struct C_dc6e40 {
    void sub_0dc6f30();
    void f_dc6e40();
    char _0[0x150];
    C_dc6e40_1 m150;
    char _151[0xda];
    unsigned char m22b;
    char _22c[0x4];
    unsigned m230;
};
void C_dc6e40::f_dc6e40() {
    m150.sub_0d956d0();
    if ((m230 & 0xfffffffe) == 2 || m22b != 0) {
        return;
    }
    sub_0dc6f30();
}
}

namespace at_dc7eb0 {
struct C_dc7eb0;
struct C_dc7eb0_1;
struct C_dc7eb0_2;
struct C_dc7eb0_3;
struct C_dc7eb0 {
    void f_dc7eb0();
    char _0[0x280];
    C_dc7eb0_2* m280;
};
struct C_dc7eb0_1 {
    float m0;
};
struct C_dc7eb0_2 {
    char _0[0x1568];
    C_dc7eb0_3* m1568;
};
struct C_dc7eb0_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
extern C_dc7eb0_1 data_16afc44;
void C_dc7eb0::f_dc7eb0() {
    m280->m1568->sub_0deca80(51, 0, data_16afc44.m0);
}
}

namespace at_dc8090 {
struct C_dc8090;
struct C_dc8090_1;
struct C_dc8090_2;
struct C_dc8090_3;
struct C_dc8090 {
    void f_dc8090();
    char _0[0x280];
    C_dc8090_2* m280;
};
struct C_dc8090_1 {
    float m0;
};
struct C_dc8090_2 {
    char _0[0x1568];
    C_dc8090_3* m1568;
};
struct C_dc8090_3 {
    void sub_0deca80(unsigned, unsigned, float);
};
extern C_dc8090_1 data_16afc44;
void C_dc8090::f_dc8090() {
    m280->m1568->sub_0deca80(46, 0, data_16afc44.m0);
}
}

namespace at_dc8590 {
struct C_dc8590;
struct C_dc8590_1;
struct C_dc8590_2;
struct C_dc8590_3;
struct C_dc8590 {
    void f_dc8590();
    char _0[0x280];
    C_dc8590_2* m280;
};
struct C_dc8590_1 {
    float m0;
};
struct C_dc8590_2 {
    char _0[0x1568];
    C_dc8590_3* m1568;
};
struct C_dc8590_3 {
    void sub_0ded130(unsigned, unsigned, float);
};
extern C_dc8590_1 data_16afc44;
void C_dc8590::f_dc8590() {
    m280->m1568->sub_0ded130(50, 0, data_16afc44.m0);
}
}

namespace at_dc9a20 {
struct C_dc9a20;
struct C_dc9a20_1;
struct C_dc9a20 {
    unsigned long f_dc9a20();
    char _0[0x8];
    C_dc9a20_1* m8;
};
struct C_dc9a20_1 {
    char _0[0x31c];
    unsigned char m31c;
};
unsigned long C_dc9a20::f_dc9a20() {
    return (unsigned long)(m8->m31c != 0);
}
}

namespace at_dcac90 {
struct C_dcac90_4;
struct C_dcac90_3;
struct C_dcac90_2;
struct C_dcac90;
struct C_dcac90_1;
struct C_dcac90_4 {
    void sub_0d28640();
};
struct C_dcac90_3 {
    void sub_0d28640();
};
struct C_dcac90_2 {
};
struct C_dcac90 {
    void f_dcac90();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dcac90_2 m40;
    char _41[0x1f];
    C_dcac90_1* m60;
    char _68[0x228];
    void* m290;
    char _298[0x8];
    C_dcac90_3 m2a0;
    char _2a1[0x17];
    void* m2b8;
    char _2c0[0x8];
    C_dcac90_4 m2c8;
};
struct C_dcac90_1 {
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
extern char data_1c1d4c0;
void C_dcac90::f_dcac90() {
    m0 = &data_1c1d4c0;
    m8 = ((char*)&data_1c1d4c0 + 168);
    m2b8 = &data_1c1b3d0;
    m2c8.sub_0d28640();
    m290 = &data_1c1b3d0;
    m2a0.sub_0d28640();
    C_dcac90_1* x0_3p = m60;
    m30 = &data_1b52ef0;
    if ((void*)&m40 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    void* x0_4 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_4) {
        m18 = x0_4;
        ::operator delete(x0_4);
        return;
    }
}
}

namespace at_dcb2d0 {
struct C_dcb2d0 {
    unsigned long f_dcb2d0();
    char _0[0x3d];
    unsigned char m3d;
    char _3e[0x2df];
    unsigned char m31d;
};
unsigned long C_dcb2d0::f_dcb2d0() {
    if (m3d == 4) {
        return 1;
    }
    return (unsigned long)(m31d != 0);
}
}

namespace at_dcb470 {
struct C_dcb470;
struct C_dcb470_1;
struct C_dcb470 {
    void sub_0d3e390(unsigned, unsigned);
    void f_dcb470();
    char _0[0x2d8];
    C_dcb470_1* m2d8;
    char _2e0[0x18ac];
    unsigned m1b8c;
};
struct C_dcb470_1 {
    char _0[0x1c4];
    unsigned char m1c4;
};
void C_dcb470::f_dcb470() {
    m2d8->m1c4 = 0;
    m1b8c = m1b8c & 0xfffffffd;
    sub_0d3e390(1, 0);
    if ((unsigned long)*(unsigned char*)((char*)this + 7052) >> 1 & 1) {
        return;
    }
    sub_0d3e390(0, 0);
}
}

namespace at_dcca80 {
struct C_dcca80_0;
struct C_dcca80_1;
struct C_dcca80_0 {
    C_dcca80_1* m0;
};
struct C_dcca80_1 {
    char _0[0x84];
    short m84;
};
extern C_dcca80_0 data_1cc1368;
unsigned long f_dcca80() {
    return (unsigned long)((int)data_1cc1368.m0->m84 < 1);
}
}

namespace at_dccf50 {
struct C_dccf50_1;
struct C_dccf50_0;
struct C_dccf50_1 {
    unsigned sub_0d26590(void*);
};
struct C_dccf50_0 {
    unsigned sub_0d3e1d0();
    char _0[0x15c1];
    unsigned char m15c1;
    char _15c2[0x39e];
    C_dccf50_1 m1960;
    char _1961[0x22b];
    unsigned char m1b8c;
};
unsigned f_dccf50(unsigned p0, C_dccf50_0* x1) {
    unsigned x0_1;
    if (x1->m15c1 == 0 || !((unsigned long)x1->m1b8c >> 2 & 1) || (x1->sub_0d3e1d0() & 255) == 1 && !(x1->m1960.sub_0d26590(x1) >> 0 & 1)) {
        x0_1 = 0;
    } else {
        x0_1 = 1;
    }
    return x0_1;
}
}

namespace at_dcd950 {
struct C_dcd950;
struct C_dcd950_1;
struct C_dcd950_2;
struct C_dcd950 {
    unsigned f_dcd950(C_dcd950_1* x1);
    char _0[0x8];
    C_dcd950_2* m8;
};
struct C_dcd950_1 {
    unsigned sub_0d8e250();
    char _0[0x1784];
    unsigned char m1784;
    char _1785[0x2];
    unsigned char m1787;
};
struct C_dcd950_2 {
    char _0[0x34d];
    unsigned char m34d;
};
unsigned C_dcd950::f_dcd950(C_dcd950_1* x1) {
    if (m8->m34d == 0) {
        if (x1->m1784 != 0 || x1->m1787 != 0) {
            return x1->sub_0d8e250();
        }
        return 1;
    }
    return 0;
}
}

namespace at_dcd990 {
struct C_dcd990_15;
struct C_dcd990_14;
struct C_dcd990_13;
struct C_dcd990_12;
struct C_dcd990_11;
struct C_dcd990_10;
struct C_dcd990_9;
struct C_dcd990_8;
struct C_dcd990_7;
struct C_dcd990_6;
struct C_dcd990_5;
struct C_dcd990_4;
struct C_dcd990_3;
struct C_dcd990_2;
struct C_dcd990_1;
struct C_dcd990;
struct C_dcd990_15 {
    void sub_0dcc6e0();
};
struct C_dcd990_14 {
    void sub_0d28640();
};
struct C_dcd990_13 {
    void sub_0d28640();
};
struct C_dcd990_12 {
    void sub_0d285d0();
};
struct C_dcd990_11 {
    void sub_0d285d0();
};
struct C_dcd990_10 {
    void sub_0d28640();
};
struct C_dcd990_9 {
    void sub_0d28640();
};
struct C_dcd990_8 {
    void sub_0d28640();
};
struct C_dcd990_7 {
    void sub_0d28640();
};
struct C_dcd990_6 {
    void sub_0d28640();
};
struct C_dcd990_5 {
    void sub_0d28640();
};
struct C_dcd990_4 {
    void sub_0d28640();
};
struct C_dcd990_3 {
    void sub_0d28640();
};
struct C_dcd990_2 {
    void sub_0d28640();
};
struct C_dcd990_1 {
    void sub_0d28640();
};
struct C_dcd990 {
    void f_dcd990();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x10];
    void* m30;
    char _38[0x8];
    C_dcd990_1 m40;
    char _41[0x17];
    void* m58;
    char _60[0x8];
    C_dcd990_2 m68;
    char _69[0x17];
    void* m80;
    char _88[0x8];
    C_dcd990_3 m90;
    char _91[0x17];
    void* ma8;
    char _b0[0x8];
    C_dcd990_4 mb8;
    char _b9[0x17];
    void* md0;
    char _d8[0x8];
    C_dcd990_5 me0;
    char _e1[0x17];
    void* mf8;
    char _100[0x8];
    C_dcd990_6 m108;
    char _109[0x17];
    void* m120;
    char _128[0x8];
    C_dcd990_7 m130;
    char _131[0x17];
    void* m148;
    char _150[0x8];
    C_dcd990_8 m158;
    char _159[0x17];
    void* m170;
    char _178[0x8];
    C_dcd990_9 m180;
    char _181[0x17];
    void* m198;
    char _1a0[0x8];
    C_dcd990_10 m1a8;
    char _1a9[0x17];
    C_dcd990_11 m1c0;
    char _1c1[0x5f];
    C_dcd990_12 m220;
    char _221[0x5f];
    void* m280;
    char _288[0x8];
    C_dcd990_13 m290;
    char _291[0x17];
    void* m2a8;
    char _2b0[0x8];
    C_dcd990_14 m2b8;
    char _2b9[0x47];
    C_dcd990_15 m300;
    char _301[0x27];
    void* m328;
    char _330[0x8];
    Owner* m338;
};
extern char data_1c1b3d0;
extern char data_1c1b420;
extern char data_1c1d640;
extern char data_1c1db80;
void C_dcd990::f_dcd990() {
    m0 = &data_1c1d640;
    m8 = ((char*)&data_1c1d640 + 168);
    m328 = &data_1c1db80;
    Owner* x0_1 = m338;
    if (x0_1) {
        x0_1->__release_weak();
    }
    m300.sub_0dcc6e0();
    m2a8 = &data_1c1b3d0;
    m2b8.sub_0d28640();
    m280 = &data_1c1b3d0;
    m290.sub_0d28640();
    m220.sub_0d285d0();
    m1c0.sub_0d285d0();
    m198 = &data_1c1b3d0;
    m1a8.sub_0d28640();
    m170 = &data_1c1b3d0;
    m180.sub_0d28640();
    m148 = &data_1c1b3d0;
    m158.sub_0d28640();
    m120 = &data_1c1b3d0;
    m130.sub_0d28640();
    mf8 = &data_1c1b3d0;
    m108.sub_0d28640();
    md0 = &data_1c1b3d0;
    me0.sub_0d28640();
    ma8 = &data_1c1b3d0;
    mb8.sub_0d28640();
    m80 = &data_1c1b3d0;
    m90.sub_0d28640();
    m58 = &data_1c1b3d0;
    m68.sub_0d28640();
    m30 = &data_1c1b3d0;
    m40.sub_0d28640();
    void* x0_17 = m10;
    m0 = &data_1c1b420;
    m8 = ((char*)&data_1c1b420 + 168);
    if (x0_17) {
        m18 = x0_17;
        ::operator delete(x0_17);
        return;
    }
}
}

}
// family 0x0dc0550 _ZN3per9at_dc05508C_dc05508f_dc0550Ev
// family 0x0dc06c0 _ZN3per9at_dc06c08C_dc06c08f_dc06c0EPNS0_10C_dc06c0_1E
// family 0x0dc1b40 _ZN3per9at_dc1b408C_dc1b408f_dc1b40EPvj
// family 0x0dc26e0 _ZN3per9at_dc26e08C_dc26e08f_dc26e0EPNS0_10C_dc26e0_2E
// family 0x0dc28b0 _ZN3per9at_dc28b08C_dc28b08f_dc28b0EPNS0_10C_dc28b0_1E
// family 0x0dc2c10 _ZN3per9at_dc2c108C_dc2c108f_dc2c10Ev
// family 0x0dc6430 _ZN3per9at_dc64308C_dc64308f_dc6430EPNS0_10C_dc6430_2Ej
// family 0x0dc64a0 _ZN3per9at_dc64a08f_dc64a0EPNS0_10C_dc64a0_0EPNS0_10C_dc64a0_1E
// family 0x0dc65a0 _ZN3per9at_dc65a08C_dc65a08f_dc65a0EPvj
// family 0x0dc6c00 _ZN3per9at_dc6c008C_dc6c008f_dc6c00Ef
// family 0x0dc6da0 _ZN3per9at_dc6da08C_dc6da08f_dc6da0EPv
// family 0x0dc6df0 _ZN3per9at_dc6df08C_dc6df08f_dc6df0Ev
// family 0x0dc6e40 _ZN3per9at_dc6e408C_dc6e408f_dc6e40Ev
// family 0x0dc7eb0 _ZN3per9at_dc7eb08C_dc7eb08f_dc7eb0Ev
// family 0x0dc8090 _ZN3per9at_dc80908C_dc80908f_dc8090Ev
// family 0x0dc8590 _ZN3per9at_dc85908C_dc85908f_dc8590Ev
// family 0x0dc9a20 _ZN3per9at_dc9a208C_dc9a208f_dc9a20Ev
// family 0x0dcac90 _ZN3per9at_dcac908C_dcac908f_dcac90Ev
// family 0x0dcb2d0 _ZN3per9at_dcb2d08C_dcb2d08f_dcb2d0Ev
// family 0x0dcb470 _ZN3per9at_dcb4708C_dcb4708f_dcb470Ev
// family 0x0dcca80 _ZN3per9at_dcca808f_dcca80Ev
// family 0x0dccf50 _ZN3per9at_dccf508f_dccf50EjPNS0_10C_dccf50_0E
// family 0x0dcd950 _ZN3per9at_dcd9508C_dcd9508f_dcd950EPNS0_10C_dcd950_1E
// family 0x0dcd990 _ZN3per9at_dcd9908C_dcd9908f_dcd990Ev
