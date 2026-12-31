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

namespace per {
namespace at_cd03c0 {
struct C_cd03c0_0;
struct C_cd03c0_1;
struct C_cd03c0_0 {
    void sub_0cd0100();
};
struct C_cd03c0_1 {
    C_cd03c0_0* m0;
};
extern C_cd03c0_1 data_1cb9e50;
void f_cd03c0() {
    C_cd03c0_0* x19_1 = data_1cb9e50.m0;
    data_1cb9e50.m0 = nullptr;
    if (!x19_1) {
        return;
    }
    x19_1->sub_0cd0100();
    ::operator delete(x19_1);
}
}

namespace at_cd08b0 {
struct C_cd08b0;
struct C_cd08b0_1;
struct C_cd08b0_2;
struct C_cd08b0 {
    void f_cd08b0(C_cd08b0_2* x1, void* x2);
    void* m0;
    C_cd08b0_1* m8;
    void* m10;
};
struct C_cd08b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_cd08b0_2 {
    void* sub_0fa6440(void*, unsigned);
    char _0[0x60];
    void* m60;
    C_cd08b0_1* m68;
};
void C_cd08b0::f_cd08b0(C_cd08b0_2* x1, void* x2) {
    void* x0_2 = x1->sub_0fa6440(x2, 152);
    if (x0_2) {
        void* x9_1 = x1->m60;
        C_cd08b0_1* x20_2 = x1->m68;
        if (x20_2) {
            ((Owner*)x20_2)->__add_shared();
            m0 = x9_1;
            m8 = x20_2;
            ((Owner*)x20_2)->__add_shared();
            m10 = x0_2;
            if (__atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
                return;
            }
            x20_2->v2();
            ((Owner*)x20_2)->__release_weak();
            return;
        }
        m0 = x9_1;
        m8 = nullptr;
        m10 = x0_2;
        return;
    }
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
}
}

namespace at_cd0970 {
struct C_cd0970;
struct C_cd0970_1;
struct C_cd0970_2;
struct C_cd0970_3;
struct C_cd0970_4;
struct C_cd0970_5;
struct C_cd0970 {
    float f_cd0970(C_cd0970_5* x1, unsigned p2);
    void* m0;
    C_cd0970_1* m8;
    C_cd0970_4* m10;
};
struct C_cd0970_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_cd0970_2 {
    char _0[0x60];
    void* m60;
    C_cd0970_1* m68;
    C_cd0970_3* m70;
};
struct C_cd0970_3 {
    char _0[0x20];
    unsigned long m20;
    unsigned m28;
};
struct C_cd0970_4 {
    unsigned m0;
};
struct C_cd0970_5 {
    C_cd0970_2* m0;
};
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
float C_cd0970::f_cd0970(C_cd0970_5* x1, unsigned p2) {
    float s0;
    void* x10_1;
    C_cd0970_1* x22_1;
    C_cd0970_1* x22_2;
    unsigned long x23_1;
    unsigned long x24_1;
    C_cd0970_2* x8_1;
    C_cd0970_3* x9_1;
    C_cd0970_4* x9_3;
    x8_1 = x1->m0;
    x9_1 = x8_1->m70;
    x23_1 = x9_1->m28;
    if ((unsigned)x23_1 == 0) {
        goto Lcd0a48;
    }
n1:;
    x24_1 = 0;
    goto Lcd09b8;
Lcd09b0:;
    x8_1 = x1->m0;
    x9_1 = x8_1->m70;
Lcd09b8:;
    x9_3 = (C_cd0970_4*)((char*)x9_1->m20 + x24_1 * 152);
    if (!x9_3) {
        goto Lcd0aac;
    }
n2:;
    x10_1 = x8_1->m60;
    x22_1 = x8_1->m68;
    if (!x22_1) {
        goto Lcd0a68;
    }
n3:;
    ((Owner*)x22_1)->__add_shared();
    m0 = x10_1;
    m8 = x22_1;
    ((Owner*)x22_1)->__add_shared();
    m10 = x9_3;
    if (!__atomic_fetch_sub((unsigned long*)((char*)x22_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lcd0a74;
    }
Lcd0a0c:;
    if (m10->m0 == p2) {
        goto Lcd0a50;
    }
n5:;
    x22_2 = m8;
    if (x22_2 && !__atomic_fetch_sub((unsigned long*)((char*)x22_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lcd0a90;
    }
Lcd0a3c:;
    x24_1 = x24_1 + 1;
    if (x24_1 < x23_1) {
        goto Lcd09b0;
    }
Lcd0a48:;
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
Lcd0a50:;
    return s0;
Lcd0a68:;
    m0 = x10_1;
    m8 = nullptr;
    m10 = x9_3;
    goto Lcd0a0c;
Lcd0a74:;
    x22_1->v2();
    ((Owner*)x22_1)->__release_weak();
    goto Lcd0a0c;
Lcd0a90:;
    x22_2->v2();
    ((Owner*)x22_2)->__release_weak();
    goto Lcd0a3c;
Lcd0aac:;
    m0 = nullptr;
    m10 = nullptr;
    m8 = nullptr;
    goto Lcd0a0c;
}
}

namespace at_cd0ac0 {
struct C_cd0ac0;
struct C_cd0ac0_1;
struct C_cd0ac0_2;
struct C_cd0ac0_3;
struct C_cd0ac0 {
    void f_cd0ac0(C_cd0ac0_2* x1, unsigned p2);
    void* m0;
    void* m8;
    void* m10;
};
struct C_cd0ac0_1 {
    void sub_0cd0b20(void*, unsigned);
    void* m0;
    void* m8;
    void* m10;
};
struct C_cd0ac0_2 {
    char _0[0x70];
    C_cd0ac0_3* m70;
};
struct C_cd0ac0_3 {
    char _0[0x28];
    unsigned m28;
};
void C_cd0ac0::f_cd0ac0(C_cd0ac0_2* x1, unsigned p2) {
    C_cd0ac0_1 fr8;
    unsigned long x2 = p2;
    if (x1->m70->m28 > (unsigned)x2) {
        fr8.sub_0cd0b20(x1, (unsigned)x2);
        void* x8_3 = fr8.m0;
        void* x9_1 = fr8.m8;
        fr8.m0 = nullptr;
        fr8.m8 = nullptr;
        m0 = x8_3;
        m8 = x9_1;
        m10 = fr8.m10;
    } else {
        m8 = nullptr;
        m10 = nullptr;
        m0 = nullptr;
    }
}
}

namespace at_cd0df0 {
struct C_cd0df0;
struct C_cd0df0_1;
struct C_cd0df0_2;
struct C_cd0df0 {
    void f_cd0df0(C_cd0df0_1* x1, unsigned p2);
    void* m0;
    Owner* m8;
    unsigned long m10;
};
struct C_cd0df0_1 {
    char _0[0x60];
    void* m60;
    Owner* m68;
    C_cd0df0_2* m70;
};
struct C_cd0df0_2 {
    char _0[0x20];
    unsigned long m20;
};
void C_cd0df0::f_cd0df0(C_cd0df0_1* x1, unsigned p2) {
    unsigned long t1 = x1->m70->m20;
    unsigned long t2 = (unsigned long)p2 << 6;
    unsigned long x8_3 = t1 + t2;
    if (t1 + t2 != 0) {
        void* x10_1 = x1->m60;
        Owner* x19_1 = x1->m68;
        if (x19_1) {
            x19_1->__add_shared();
            m0 = x10_1;
            m8 = x19_1;
            x19_1->__add_shared();
            m10 = x8_3;
            x19_1->__release_shared();
        } else {
            m0 = x10_1;
            m8 = nullptr;
            m10 = x8_3;
        }
    } else {
        m0 = nullptr;
        m10 = 0;
        m8 = nullptr;
    }
}
}

namespace at_cd1a30 {
struct C_cd1a30_1;
struct C_cd1a30;
struct C_cd1a30_1 {
    void sub_0cd1ad0();
};
struct C_cd1a30 {
    void sub_001bdb0(void*);
    void f_cd1a30(void* x1);
    void* m0;
    char _8[0x9c];
    unsigned short ma4;
    char _a6[0x20a];
    void* m2b0;
    unsigned m2b8;
    unsigned short m2bc;
    unsigned char m2be;
    char _2bf[0x21];
    void* m2e0;
    char _2e8[0x8];
    void* m2f0;
    char _2f8[0x90];
    void* m388;
    unsigned char m390;
    char _391[0x7];
    void* m398;
    void* m3a0;
    void* m3a8;
    void* m3b0;
    void* m3b8;
    C_cd1a30_1 m3c0;
    char _3c1[0x48f];
    unsigned m850;
    unsigned char m854;
};
extern char data_1b537d0;
extern char data_1c14720;
extern char data_1c14858;
void C_cd1a30::f_cd1a30(void* x1) {
    sub_001bdb0(x1);
    m2bc = 65280;
    m0 = &data_1c14720;
    m2b8 = 0;
    m2be = 255;
    m2b0 = &data_1c14858;
    m2e0 = nullptr;
    m2f0 = nullptr;
    m388 = &data_1b537d0;
    m390 = 0;
    m3b8 = nullptr;
    m3b0 = nullptr;
    m3a8 = nullptr;
    m3a0 = nullptr;
    m398 = nullptr;
    m3c0.sub_0cd1ad0();
    unsigned x8_10 = ma4 | 16393;
    m850 = 0;
    m854 = 0;
    ma4 = x8_10;
}
}

namespace at_cd1ad0 {
struct C_cd1ad0_1;
struct C_cd1ad0_2;
struct C_cd1ad0;
struct C_cd1ad0_1 {
    void sub_0cd1b40();
};
struct C_cd1ad0_2 {
    void sub_0cd1b40();
};
struct C_cd1ad0 {
    void f_cd1ad0();
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    C_cd1ad0_1 m40;
    char _41[0x1ff];
    C_cd1ad0_2 m240;
    char _241[0x1ff];
    void* m440;
    void* m448;
};
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void C_cd1ad0::f_cd1ad0() {
    C_cd1ad0_1* x20_1 = &m40;
    (unsigned long)__builtin_memset(this, 0, 576);
    x20_1->sub_0cd1b40();
    (unsigned long)__builtin_memset(&m240, 0, 512);
    m240.sub_0cd1b40();
    m30 = nullptr;
    m38 = nullptr;
    m448 = nullptr;
    m440 = nullptr;
    m20 = nullptr;
    m28 = nullptr;
    m10 = nullptr;
    m18 = nullptr;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_cd1e30 {
struct C_cd1e30;
struct C_cd1e30_1;
struct C_cd1e30 {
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
    void sub_0cd2a70();
    void sub_0cd2b30();
    void f_cd1e30();
    char _8[0x808];
    void* m810;
    void* m818;
    void* m820;
    void* m828;
    void* m830;
    void* m838;
    void* m840;
    void* m848;
};
struct C_cd1e30_1 {
    char _0[0x8];
    Owner* m8;
};
void lib_placedv_21(void*, void*) __asm__("placedv:21");
void C_cd1e30::f_cd1e30() {
    C_cd1e30_1 fr0;
    sub_0cd2a70();
    sub_0cd2b30();
    m810 = nullptr;
    m818 = nullptr;
    m820 = nullptr;
    m828 = nullptr;
    m830 = nullptr;
    m838 = nullptr;
    m840 = nullptr;
    m848 = nullptr;
    put<21>(&fr0, this);
    Owner* x20_1 = fr0.m8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    v18();
}
}

namespace at_cd2390 {
struct C_cd2390 {
    void sub_001f090(void*, void*);
    void f_cd2390(void* x1, void* x2);
    char _0[0x2b8];
    unsigned m2b8;
    char _2bc[0x1];
    unsigned char m2bd;
    char _2be[0x596];
    unsigned char m854;
};
void C_cd2390::f_cd2390(void* x1, void* x2) {
    if (x1) {
        if (m2bd == 1 && m2b8 >= 1200) {
            m854 = 1;
        }
        sub_001f090(x1, x2);
        return;
    }
}
}

namespace at_cd2b30 {
struct C_cd2b30;
struct C_cd2b30_1;
struct C_cd2b30_2;
struct C_cd2b30_3;
struct C_cd2b30_4;
struct C_cd2b30 {
    void f_cd2b30();
    char _0[0x43];
    unsigned char m43;
    char _44[0x36c];
    C_cd2b30_3* m3b0;
    Owner* m3b8;
};
struct C_cd2b30_1 {
    void sub_0cd2c40(void*, void*);
    C_cd2b30_3* m0;
    Owner* m8;
};
struct C_cd2b30_2 {
    void* m0;
    unsigned long m8;
};
struct C_cd2b30_3 {
    char _0[0x310];
    void* m310;
    void* m318;
    unsigned char m320;
    char _321[0x2f];
    unsigned long m350;
};
struct C_cd2b30_4 {
    void* m0;
    void* m8;
};
extern char data_16d757e;
extern C_cd2b30_4 data_16e51f9;
void C_cd2b30::f_cd2b30() {
    C_cd2b30_1 fr10;
    C_cd2b30_2 fr0;
    if (!(m43 >> 6 & 1)) {
        fr0.m0 = &data_16d757e;
        fr0.m8 = 17;
        fr10.sub_0cd2c40(this, &fr0);
        C_cd2b30_3* x8_5 = fr10.m0;
        Owner* x9_1 = fr10.m8;
        fr10.m0 = nullptr;
        fr10.m8 = nullptr;
        Owner* x20_1 = m3b8;
        m3b0 = x8_5;
        m3b8 = x9_1;
        if (x20_1) {
            x20_1->__release_shared();
        }
        Owner* x20_2 = fr10.m8;
        if (x20_2) {
            x20_2->__release_shared();
        }
        C_cd2b30_3* x8_8 = m3b0;
        x8_8->m350 = 16;
        void* x9_5 = data_16e51f9.m0;
        x8_8->m318 = data_16e51f9.m8;
        x8_8->m310 = x9_5;
        x8_8->m320 = 0;
    }
}
}

namespace at_cd33f0 {
struct C_cd33f0_2;
struct C_cd33f0;
struct C_cd33f0_3;
struct C_cd33f0_1;
struct C_cd33f0_2 {
};
struct C_cd33f0 {
    void sub_0fac040();
    void f_cd33f0();
    char _0[0x3c0];
    C_cd33f0_2 m3c0;
};
struct C_cd33f0_3 {
    void sub_0cdbb70();
    unsigned sub_0cddf80(unsigned, void*);
};
struct C_cd33f0_1 {
    char _0[0x8];
    C_cd33f0_3 m8;
    char _9[0x157b];
    unsigned m1584;
};
void sub_0cdf010() noexcept;
void sub_0cdf1c0();
extern Single<6432>* data_1cb9fb8;
void C_cd33f0::f_cd33f0() {
    C_cd33f0_1* x20_1 = (C_cd33f0_1*)sole<6432>(data_1cb9fb8, (void*)sub_0cdf1c0, (void*)sub_0cdf010);
    x20_1->m8.sub_0cdbb70();
    if (x20_1->m8.sub_0cddf80(x20_1->m1584, &m3c0) >> 0 & 1) {
        sub_0fac040();
        return;
    }
}
}

namespace at_cd3c10 {
struct C_cd3c10;
struct C_cd3c10_1;
struct C_cd3c10 {
    float f_cd3c10(C_cd3c10_1* x1);
    V4 m0;
    V4 m10;
};
struct C_cd3c10_1 {
    float m0;
    float m4;
    float m8;
};
float C_cd3c10::f_cd3c10(C_cd3c10_1* x1) {
    V4 q1_1 = m0;
    V4 q2_1 = m10;
    V4 q3_2 = vMix(q1_1, vOne(vGet(q1_1, 0) + x1->m0), 4, 1, 2, 3);
    m0 = q3_2;
    V4 q3_3 = vMix(q3_2, vOne(vGet(q1_1, 1) + x1->m4), 0, 4, 2, 3);
    m0 = q3_3;
    V4 q0_7 = vOne(0.0f);
    m0 = vMix(vMix(q3_3, vOne(vGet(q1_1, 2) + x1->m8), 0, 1, 4, 3), q0_7, 0, 1, 2, 4);
    V4 q3_7 = vMix(q2_1, vOne(vGet(q2_1, 0) - x1->m0), 4, 1, 2, 3);
    m10 = q3_7;
    V4 q3_8 = vMix(q3_7, vOne(vGet(q2_1, 1) - x1->m4), 0, 4, 2, 3);
    m10 = q3_8;
    m10 = vMix(vMix(q3_8, vOne(vGet(q2_1, 2) - x1->m8), 0, 1, 4, 3), q0_7, 0, 1, 2, 4);
    return vGet(q0_7, 0);
}
}

namespace at_cd3ca0 {
struct C_cd3ca0_6;
struct C_cd3ca0;
struct C_cd3ca0_1;
struct C_cd3ca0_2;
struct C_cd3ca0_3;
struct C_cd3ca0_4;
struct C_cd3ca0_5;
struct C_cd3ca0_7;
struct C_cd3ca0_6 {
    C_cd3ca0_1* sub_0cd4360(unsigned);
};
struct C_cd3ca0 {
    void f_cd3ca0();
    char _0[0x810];
    C_cd3ca0_6 m810;
    char _811[0x3f];
    unsigned m850;
};
struct C_cd3ca0_1 {
    unsigned char m0;
};
struct C_cd3ca0_2 {
    char _0[0x228];
    C_cd3ca0_3* m228;
};
struct C_cd3ca0_3 {
    char _0[0x1a8];
    C_cd3ca0_7* m1a8;
    char _1b0[0xa0];
    unsigned m250;
};
struct C_cd3ca0_4 {
    void sub_001b730(void*);
    C_cd3ca0_2* m0;
    Owner* m8;
};
struct C_cd3ca0_5 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_cd3ca0_7 {
    char _0[0x60];
    unsigned m60;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_cd3ca0::f_cd3ca0() {
    C_cd3ca0_1* x0_3;
    Owner* x19_2;
    unsigned x1_2;
    C_cd3ca0_2* x8_2;
    C_cd3ca0_3* x8_4;
    C_cd3ca0_3* x9_1;
    unsigned long x9_3;
    C_cd3ca0_4 fr10;
    fr10.sub_001b730(((C_cd3ca0_5*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (x8_2) {
        x9_1 = x8_2->m228;
        if (x9_1) {
            x9_3 = x9_1->m1a8->m60;
            if ((unsigned)x9_3 != m850) {
                m850 = (unsigned)x9_3;
                x8_4 = x8_2->m228;
                if (x8_4) {
                    x1_2 = x8_4->m250;
                    if (x1_2 <= 63) {
                        {
                        auto c11_ = [&]() INLINE {
                            Owner* x20_2e = fr10.m8;
                            if (x20_2e) {
                                x20_2e->__release_shared();
                            }
                        };
                        Guard<decltype(c11_)> c11{c11_, true};
                        x0_3 = m810.sub_0cd4360(x1_2);
                        c11.on = false;
                        }
                        x0_3->m0 = 1;
                    }
                }
            }
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_cd4360 {
struct C_cd4360_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_cd4360_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_cd4360(unsigned long x0, unsigned long x1) {
    C_cd4360_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 64) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1));
}
}

namespace at_cd5770 {
struct C_cd5770;
struct C_cd5770_1;
struct C_cd5770 {
    void sub_005f060();
    void f_cd5770();
    char _0[0x408];
    void* m408;
    C_cd5770_1* m410;
    void* m418;
    Owner* m420;
};
struct C_cd5770_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
void C_cd5770::f_cd5770() {
    sub_005f060();
    Owner* x20_1 = m420;
    m418 = nullptr;
    m420 = nullptr;
    if (x20_1) {
        x20_1->__release_shared();
    }
    C_cd5770_1* x20_2 = m410;
    m408 = nullptr;
    m410 = nullptr;
    if (!x20_2 || __atomic_fetch_sub((unsigned long*)((char*)x20_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    x20_2->v2();
    ((Owner*)x20_2)->__release_weak();
}
}

namespace at_cd5920 {
struct C_cd5920 {
    unsigned long f_cd5920();
    char _0[0xa0];
    unsigned short ma0;
};
unsigned long C_cd5920::f_cd5920() {
    return (unsigned long)((ma0 | 2) == 575);
}
}

namespace at_cd5940 {
struct C_cd5940;
struct C_cd5940_1;
struct C_cd5940_2;
struct C_cd5940 {
    void f_cd5940();
    char _0[0x400];
    unsigned char m400;
    char _401[0x7];
    C_cd5940_1* m408;
    char _410[0x8];
    C_cd5940_2* m418;
};
struct C_cd5940_1 {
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
    virtual void v16(unsigned);
};
struct C_cd5940_2 {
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
void C_cd5940::f_cd5940() {
    unsigned x19_1 = m400;
    C_cd5940_1* x0_1 = m408;
    if (x0_1) {
        x0_1->v16(x19_1);
    }
    C_cd5940_2* x0_2 = m418;
    if (x0_2) {
        x0_2->v21(x19_1 != 0);
        return;
    }
}
}

namespace at_cd59a0 {
struct C_cd59a0;
struct C_cd59a0_1;
struct C_cd59a0_2;
struct C_cd59a0_3;
struct C_cd59a0_4;
struct C_cd59a0_5;
struct C_cd59a0_6;
struct C_cd59a0 {
    void f_cd59a0(unsigned p1);
    char _0[0x400];
    unsigned char m400;
    char _401[0x7];
    C_cd59a0_5* m408;
    char _410[0x8];
    C_cd59a0_6* m418;
    char _420[0x8];
    C_cd59a0_3* m428;
};
struct C_cd59a0_1 {
    void* m0;
    unsigned long m8;
};
struct C_cd59a0_2 {
    void* m0;
    unsigned long m8;
};
struct C_cd59a0_3 {
    char _0[0x58];
    C_cd59a0_4* m58;
};
struct C_cd59a0_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_cd59a0_5 {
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
    virtual void v16(unsigned);
};
struct C_cd59a0_6 {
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
extern char data_16cece4;
extern char data_16dc7b9;
void C_cd59a0::f_cd59a0(unsigned p1) {
    C_cd59a0_1 fr10;
    C_cd59a0_2 fr0;
    if ((p1 & 255) != 2 && m400 == 0) {
        C_cd59a0_3* x21_1 = m428;
        fr0.m0 = &data_16cece4;
        fr0.m8 = 6;
        C_cd59a0_4* x0_1 = x21_1->m58;
        if (x0_1 && !(x0_1->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
            C_cd59a0_4* x0_3 = x21_1->m58;
            if (x0_3) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_3->sub_10d4ee0(&fr10, &fr0);
                C_cd59a0_4* x0_4 = x21_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_4->sub_10d4410(&fr10, &fr0);
            }
        }
    }
    C_cd59a0_5* x0_5 = m408;
    if (x0_5) {
        x0_5->v16(1);
    }
    C_cd59a0_6* x0_6 = m418;
    if (x0_6) {
        x0_6->v21(1);
    }
}
}

namespace at_cd5a80 {
struct C_cd5a80;
struct C_cd5a80_1;
struct C_cd5a80_2;
struct C_cd5a80_3;
struct C_cd5a80_4;
struct C_cd5a80_5;
struct C_cd5a80_6;
struct C_cd5a80 {
    void f_cd5a80();
    char _0[0x400];
    unsigned char m400;
    char _401[0x7];
    C_cd5a80_5* m408;
    char _410[0x8];
    C_cd5a80_6* m418;
    char _420[0x8];
    C_cd5a80_3* m428;
};
struct C_cd5a80_1 {
    void* m0;
    unsigned long m8;
};
struct C_cd5a80_2 {
    void* m0;
    unsigned long m8;
};
struct C_cd5a80_3 {
    char _0[0x58];
    C_cd5a80_4* m58;
};
struct C_cd5a80_4 {
    void sub_10d4410(void*, void*);
    void sub_10d4ee0(void*, void*);
    unsigned sub_10d5400(void*, void*);
};
struct C_cd5a80_5 {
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
    virtual void v16(unsigned);
};
struct C_cd5a80_6 {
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
extern char data_16cece4;
extern char data_16dc7b9;
void C_cd5a80::f_cd5a80() {
    C_cd5a80_1 fr10;
    C_cd5a80_2 fr0;
    if (m400 == 0) {
        C_cd5a80_3* x21_1 = m428;
        fr0.m0 = &data_16cece4;
        fr0.m8 = 6;
        C_cd5a80_4* x0_3 = x21_1->m58;
        if (x0_3 && !(x0_3->sub_10d5400(&data_16dc7b9, &fr0) >> 0 & 1)) {
            C_cd5a80_4* x0_5 = x21_1->m58;
            if (x0_5) {
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_5->sub_10d4ee0(&fr10, &fr0);
                C_cd5a80_4* x0_6 = x21_1->m58;
                fr10.m0 = &data_16dc7b9;
                fr10.m8 = 5;
                x0_6->sub_10d4410(&fr10, &fr0);
            }
        }
    }
    C_cd5a80_5* x0_1 = m408;
    if (x0_1) {
        x0_1->v16(1);
    }
    C_cd5a80_6* x0_2 = m418;
    if (x0_2) {
        x0_2->v21(1);
    }
}
}

namespace at_cd5ee0 {
struct C_cd5ee0;
struct C_cd5ee0_1;
struct C_cd5ee0_3;
struct C_cd5ee0_2;
struct C_cd5ee0 {
    C_cd5ee0_1 f_cd5ee0();
    char _0[0x8];
    C_cd5ee0_2* m8;
};
struct C_cd5ee0_1 {
    C_cd5ee0_1() {}
    C_cd5ee0_1(const C_cd5ee0_1&);
    void* m0;
};
struct C_cd5ee0_3 {
    void sub_00600f0();
};
struct C_cd5ee0_2 {
    void sub_0060140();
    char _0[0x40];
    unsigned m40;
    char _44[0x29c];
    C_cd5ee0_3 m2e0;
};
C_cd5ee0_1 C_cd5ee0::f_cd5ee0() {
    C_cd5ee0_1 result;
    C_cd5ee0_2* x20_1 = m8;
    if ((x20_1->m40 & 1073742103) == 279) {
        x20_1->m2e0.sub_00600f0();
        x20_1->sub_0060140();
    }
    result.m0 = nullptr;
    return result;
}
}

namespace at_cd65c0 {
struct C_cd65c0_0;
struct C_cd65c0_2;
struct C_cd65c0_4;
struct C_cd65c0_3;
struct C_cd65c0_1;
struct C_cd65c0_0 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_cd65c0_2 {
};
struct C_cd65c0_4 {
};
struct C_cd65c0_3 {
};
struct C_cd65c0_1 {
    char _0[0x100];
    C_cd65c0_2 m100;
    char _101[0x5ff];
    C_cd65c0_0 m700;
    char _718[0x20];
    void* m738;
    unsigned short m740;
    unsigned char m742;
    char _743[0x5];
    void* m748;
    unsigned short m750;
    char _752[0x6];
    void* m758;
    unsigned short m760;
    char _762[0x6];
    void* m768;
    void* m770;
    char _778[0x8];
    C_cd65c0_3 m780;
    char _781[0x17];
    C_cd65c0_4 m798;
    char _799[0xddb];
    unsigned m1574;
    unsigned m1578;
    unsigned m157c;
    unsigned m1580;
    char _1584[0x4];
    void* m1588;
    Owner* m1590;
    void* m1598;
    void* m15a0;
    unsigned m15a8;
    char _15ac[0x24];
    unsigned m15d0;
    unsigned char m15d4;
};
float sub_0cd6730(void*);
void sub_0cd6a00(void*) noexcept;
void sub_0cd6ad0(void*) noexcept;
extern char data_1b62dc8;
extern char data_1b76c20;
LOCAL float f_cd65c0(C_cd65c0_1* x0) {
    float s0_1;
    (unsigned long)__builtin_memset(&x0->m100, 0, 1536);
    x0->m738 = &data_1b76c20;
    x0->m742 = 0;
    x0->m740 = 0;
    x0->m748 = &data_1b62dc8;
    x0->m750 = 0;
    x0->m758 = &data_1b62dc8;
    x0->m760 = 0;
    (unsigned long)__builtin_memset(&x0->m768, 0, 3532);
    x0->m1574 = 0xffffffff;
    x0->m1578 = 0xffffffff;
    x0->m157c = 0xffffffff;
    x0->m1580 = 0;
    x0->m1588 = nullptr;
    x0->m1590 = nullptr;
    x0->m1598 = nullptr;
    x0->m15a0 = nullptr;
    x0->m15a8 = 0;
    x0->m15d0 = 0;
    x0->m15d4 = 0;
    auto cw_ = [&]() INLINE {
        C_cd65c0_0* x22_2e;
        Owner* x22_1e = x0->m1590;
        if (x22_1e) {
            x22_1e->__release_shared();
        }
        sub_0cd6a00(&x0->m798);
        sub_0cd6ad0(&x0->m780);
        void* x0_7e = x0->m768;
        if (x0_7e) {
            x0->m770 = x0_7e;
            ::operator delete(x0_7e);
        }
        x22_2e = &x0->m700;
        do {
            Owner* x20_2e = x22_2e[-1].m8;
            x22_2e = x22_2e - 1;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        } while ((void*)x22_2e != (void*)&x0->m100);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    cw.on = true;
    s0_1 = sub_0cd6730(x0);
    cw.on = false;
    return s0_1;
}
}

namespace at_cd6a00 {
struct C_cd6a00;
struct C_cd6a00_1;
struct C_cd6a00 {
    void f_cd6a00();
    C_cd6a00_1* m0;
    C_cd6a00_1* m8;
};
struct C_cd6a00_1 {
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
void C_cd6a00::f_cd6a00() {
    C_cd6a00_1* x21_1 = m0;
    if (x21_1) {
        C_cd6a00_1* x8_1 = m8;
        if (x8_1 != x21_1) {
            Owner* x20_1 = x8_1[-1].m8;
            C_cd6a00_1* x22_1 = x8_1 - 1;
            do {
                if (x20_1) {
                    x20_1->__release_shared();
                }
                if (x22_1 == x21_1) {
                    break;
                }
                x20_1 = x22_1[-1].m8;
                x22_1 = x22_1 - 1;
            } while (1);
        }
        C_cd6a00_1* x0_1 = m0;
        m8 = x21_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_cd6ad0 {
struct C_cd6ad0;
struct C_cd6ad0_1;
struct C_cd6ad0 {
    void f_cd6ad0();
    C_cd6ad0_1* m0;
    C_cd6ad0_1* m8;
};
struct C_cd6ad0_1 {
    char _0[0x10];
    Owner* m10;
    char _18[0x8];
};
void C_cd6ad0::f_cd6ad0() {
    C_cd6ad0_1* x21_1 = m0;
    if (x21_1) {
        C_cd6ad0_1* x8_1 = m8;
        if (x8_1 != x21_1) {
            Owner* x20_1 = x8_1[-1].m10;
            C_cd6ad0_1* x22_1 = x8_1 - 1;
            do {
                if (x20_1) {
                    x20_1->__release_shared();
                }
                if (x22_1 == x21_1) {
                    break;
                }
                x20_1 = x22_1[-1].m10;
                x22_1 = x22_1 - 1;
            } while (1);
        }
        C_cd6ad0_1* x0_1 = m0;
        m8 = x21_1;
        ::operator delete(x0_1);
        return;
    }
}
}

namespace at_cd6e70 {
struct C_cd6e70;
struct C_cd6e70_1;
struct C_cd6e70_2;
struct C_cd6e70 {
    void f_cd6e70(C_cd6e70_2* x1);
    C_cd6e70_1* m0;
    C_cd6e70_1* m8;
    void* m10;
};
struct C_cd6e70_1 {
    void* m0;
    void* m8;
    void* m10;
};
struct C_cd6e70_2 {
    C_cd6e70_1* m0;
    C_cd6e70_1* m8;
    C_cd6e70_1* m10;
    void* m18;
};
void C_cd6e70::f_cd6e70(C_cd6e70_2* x1) {
    C_cd6e70_1* x10_1;
    C_cd6e70_1* x8_1 = m0;
    C_cd6e70_1* x9_1 = m8;
    if (x9_1 == x8_1) {
        x10_1 = x1->m8;
    } else {
        C_cd6e70_1* x10_2 = x1->m8;
        C_cd6e70_1* x9_4 = (C_cd6e70_1*)((char*)x9_1 - 24);
        *(void**)((char*)x10_2 - 24) = x9_4->m0;
        *(void**)((char*)x10_2 - 16) = x9_4->m8;
        void* x11_3 = x9_4->m10;
        x9_4->m0 = nullptr;
        x9_4->m8 = nullptr;
        *(void**)((char*)x10_2 - 8) = x11_3;
        x9_4->m10 = nullptr;
        x10_1 = (C_cd6e70_1*)((char*)x1->m8 - 24);
        x1->m8 = x10_1;
        if (x9_4 != x8_1) {
            do {
                x9_4 = (C_cd6e70_1*)((char*)x9_4 - 24);
                *(void**)((char*)x10_1 - 24) = x9_4->m0;
                *(void**)((char*)x10_1 - 16) = x9_4->m8;
                void* x11_6 = x9_4->m10;
                x9_4->m0 = nullptr;
                x9_4->m8 = nullptr;
                *(void**)((char*)x10_1 - 8) = x11_6;
                x9_4->m10 = nullptr;
                x10_1 = (C_cd6e70_1*)((char*)x1->m8 - 24);
                x1->m8 = x10_1;
            } while (x8_1 != x9_4);
        }
        x8_1 = m0;
    }
    m0 = x10_1;
    x1->m8 = x8_1;
    C_cd6e70_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_cd6f30 {
struct C_cd6f30 {
    void f_cd6f30();
    void* m0;
    void* m8;
    void* m10;
};
void C_cd6f30::f_cd6f30() {
    void* x21_1 = m8;
    void* x8_1 = m10;
    if (x8_1 != x21_1) {
        m10 = ((char*)x8_1 - 24);
        Owner* x20_1 = *(Owner**)((char*)x8_1 - 16);
        do {
            if (x20_1) {
                x20_1->__release_shared();
            }
            void* x8_3 = m10;
            if (x8_3 == x21_1) {
                break;
            }
            m10 = ((char*)x8_3 - 24);
            x20_1 = *(Owner**)((char*)x8_3 - 16);
        } while (1);
    }
    void* x0_3 = m0;
    if (!x0_3) {
        return;
    }
    ::operator delete(x0_3);
}
}

namespace at_cd70a0 {
struct C_cd70a0;
struct C_cd70a0_1;
struct C_cd70a0_2;
struct C_cd70a0 {
    void f_cd70a0(C_cd70a0_2* x1);
    C_cd70a0_1* m0;
    C_cd70a0_1* m8;
    void* m10;
};
struct C_cd70a0_1 {
    unsigned m0;
    char _4[0x4];
    void* m8;
    void* m10;
    void* m18;
};
struct C_cd70a0_2 {
    C_cd70a0_1* m0;
    C_cd70a0_1* m8;
    C_cd70a0_1* m10;
    void* m18;
};
void C_cd70a0::f_cd70a0(C_cd70a0_2* x1) {
    C_cd70a0_1* x10_1;
    C_cd70a0_1* x8_1 = m0;
    C_cd70a0_1* x9_1 = m8;
    if (x9_1 == x8_1) {
        x10_1 = x1->m8;
    } else {
        C_cd70a0_1* x10_2 = x1->m8;
        C_cd70a0_1* x9_4 = (C_cd70a0_1*)((char*)x9_1 - 32);
        *(unsigned*)((char*)x10_2 - 32) = x9_4->m0;
        *(void**)((char*)x10_2 - 24) = x9_4->m8;
        *(void**)((char*)x10_2 - 16) = x9_4->m10;
        void* x11_4 = x9_4->m18;
        x9_4->m8 = nullptr;
        x9_4->m10 = nullptr;
        *(void**)((char*)x10_2 - 8) = x11_4;
        x9_4->m18 = nullptr;
        x10_1 = (C_cd70a0_1*)((char*)x1->m8 - 32);
        x1->m8 = x10_1;
        if (x9_4 != x8_1) {
            do {
                x9_4 = (C_cd70a0_1*)((char*)x9_4 - 32);
                *(unsigned*)((char*)x10_1 - 32) = x9_4->m0;
                *(void**)((char*)x10_1 - 24) = x9_4->m8;
                *(void**)((char*)x10_1 - 16) = x9_4->m10;
                void* x11_8 = x9_4->m18;
                x9_4->m8 = nullptr;
                x9_4->m10 = nullptr;
                *(void**)((char*)x10_1 - 8) = x11_8;
                x9_4->m18 = nullptr;
                x10_1 = (C_cd70a0_1*)((char*)x1->m8 - 32);
                x1->m8 = x10_1;
            } while (x8_1 != x9_4);
        }
        x8_1 = m0;
    }
    m0 = x10_1;
    x1->m8 = x8_1;
    C_cd70a0_1* x8_2 = m8;
    m8 = x1->m10;
    x1->m10 = x8_2;
    void* x8_3 = m10;
    m10 = x1->m18;
    x1->m18 = x8_3;
    x1->m0 = x1->m8;
}
}

namespace at_cd7170 {
struct C_cd7170 {
    void f_cd7170();
    void* m0;
    void* m8;
    void* m10;
};
void C_cd7170::f_cd7170() {
    void* x21_1 = m8;
    void* x8_1 = m10;
    if (x8_1 != x21_1) {
        m10 = ((char*)x8_1 - 32);
        Owner* x20_1 = *(Owner**)((char*)x8_1 - 16);
        do {
            if (x20_1) {
                x20_1->__release_shared();
            }
            void* x8_3 = m10;
            if (x8_3 == x21_1) {
                break;
            }
            m10 = ((char*)x8_3 - 32);
            x20_1 = *(Owner**)((char*)x8_3 - 16);
        } while (1);
    }
    void* x0_3 = m0;
    if (!x0_3) {
        return;
    }
    ::operator delete(x0_3);
}
}

namespace at_cd72e0 {
struct C_cd72e0 {
    void sub_0cd6730();
    void sub_0cd7350(unsigned);
    void sub_0cd7550();
    void f_cd72e0(unsigned p1);
    char _0[0x700];
    void* m700;
    void* m708;
    void* m710;
    void* m718;
    void* m720;
    void* m728;
    void* m730;
    char _738[0x8];
    unsigned short m740;
    unsigned char m742;
    char _743[0xe91];
    unsigned char m15d4;
};
void C_cd72e0::f_cd72e0(unsigned p1) {
    sub_0cd6730();
    sub_0cd7350(p1);
    sub_0cd7550();
    m742 = 0;
    m740 = 0;
    m730 = nullptr;
    m728 = nullptr;
    m720 = nullptr;
    m718 = nullptr;
    m710 = nullptr;
    m708 = nullptr;
    m700 = nullptr;
    m15d4 = 1;
}
}

namespace at_cd7550 {
struct C_cd7550_0;
struct C_cd7550_1;
struct C_cd7550_0 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_cd7550_1 {
    char _0[0x100];
    C_cd7550_0 m100;
};
void sub_0cd78d0(void*, unsigned);
float f_cd7550(C_cd7550_1* x0) {
    C_cd7550_0* x21_1 = &x0->m100;
    unsigned long x22_1 = 64;
    do {
        Owner* x20_1 = x21_1->m8;
        x21_1->m0 = nullptr;
        x21_1->m8 = nullptr;
        if (x20_1) {
            x20_1->__release_shared();
        }
        x21_1->m10 = nullptr;
        x21_1 = x21_1 + 1;
        x22_1 = x22_1 - 1;
    } while (x22_1 != 0);
    sub_0cd78d0(x0, 0);
    sub_0cd78d0(x0, 1);
    sub_0cd78d0(x0, 2);
    sub_0cd78d0(x0, 3);
    sub_0cd78d0(x0, 4);
    sub_0cd78d0(x0, 5);
    sub_0cd78d0(x0, 6);
    sub_0cd78d0(x0, 7);
    sub_0cd78d0(x0, 8);
    sub_0cd78d0(x0, 9);
    sub_0cd78d0(x0, 10);
    sub_0cd78d0(x0, 11);
    sub_0cd78d0(x0, 12);
    sub_0cd78d0(x0, 13);
    sub_0cd78d0(x0, 14);
    sub_0cd78d0(x0, 15);
    sub_0cd78d0(x0, 16);
    sub_0cd78d0(x0, 17);
    sub_0cd78d0(x0, 18);
    sub_0cd78d0(x0, 19);
    sub_0cd78d0(x0, 20);
    sub_0cd78d0(x0, 21);
    sub_0cd78d0(x0, 22);
    sub_0cd78d0(x0, 23);
    sub_0cd78d0(x0, 24);
    sub_0cd78d0(x0, 25);
    sub_0cd78d0(x0, 26);
    sub_0cd78d0(x0, 27);
    sub_0cd78d0(x0, 28);
    sub_0cd78d0(x0, 29);
    sub_0cd78d0(x0, 30);
    sub_0cd78d0(x0, 31);
    sub_0cd78d0(x0, 32);
    sub_0cd78d0(x0, 33);
    sub_0cd78d0(x0, 34);
    sub_0cd78d0(x0, 35);
    sub_0cd78d0(x0, 36);
    sub_0cd78d0(x0, 37);
    sub_0cd78d0(x0, 38);
    sub_0cd78d0(x0, 39);
    sub_0cd78d0(x0, 40);
    sub_0cd78d0(x0, 41);
    sub_0cd78d0(x0, 42);
    sub_0cd78d0(x0, 43);
    sub_0cd78d0(x0, 44);
    sub_0cd78d0(x0, 45);
    sub_0cd78d0(x0, 46);
    sub_0cd78d0(x0, 47);
    sub_0cd78d0(x0, 48);
    sub_0cd78d0(x0, 49);
    sub_0cd78d0(x0, 50);
    sub_0cd78d0(x0, 51);
    sub_0cd78d0(x0, 52);
    sub_0cd78d0(x0, 53);
    sub_0cd78d0(x0, 54);
    sub_0cd78d0(x0, 55);
    sub_0cd78d0(x0, 56);
    sub_0cd78d0(x0, 57);
    sub_0cd78d0(x0, 58);
    sub_0cd78d0(x0, 59);
    sub_0cd78d0(x0, 60);
    sub_0cd78d0(x0, 61);
    sub_0cd78d0(x0, 62);
    return ((float (*)(unsigned long, unsigned))sub_0cd78d0)((unsigned long)x0, 63);
}
}

namespace at_cd8240 {
struct C_cd8240_0;
struct C_cd8240_1;
struct C_cd8240_2;
struct C_cd8240_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cd8240_1 {
    void* m0;
    char _8[0x18];
    C_cd8240_0* m20;
    char _28[0x8];
};
struct C_cd8240_2 {
    unsigned sub_0cda410(unsigned, void*);
};
extern char data_1c14b20;
unsigned f_cd8240(C_cd8240_2* p0) {
    unsigned x0_1;
    C_cd8240_0* x0_2p;
    C_cd8240_1 fr0;
    fr0.m0 = &data_1c14b20;
    fr0.m20 = (C_cd8240_0*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_cd8240_0* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1 = p0->sub_0cda410(5, &fr0);
    c3.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0_1;
}
}

namespace at_cd9a70 {
struct C_cd9a70_0;
struct C_cd9a70_1;
struct C_cd9a70_2;
struct C_cd9a70_4;
struct C_cd9a70_3;
struct C_cd9a70_0 {
    char _0[0x8];
    Owner* m8;
    C_cd9a70_1* m10;
};
struct C_cd9a70_1 {
    unsigned m0;
};
struct C_cd9a70_2 {
    char _0[0x750];
    unsigned char m750;
};
struct C_cd9a70_4 {
};
struct C_cd9a70_3 {
    char _0[0x100];
    C_cd9a70_0 m100;
    char _118[0x5e8];
    C_cd9a70_4 m700;
    char _701[0x41];
    unsigned char m742;
    char _743[0xd];
    unsigned short m750;
};
void f_cd9a70(C_cd9a70_3* x0) {
    if (!(x0->m742 >> 2 & 1)) {
        C_cd9a70_0* x21_1 = &x0->m100;
        x0->m750 = 0;
        do {
            Owner* x20_1 = x21_1->m8;
            if (x20_1) {
                x20_1->__add_shared();
            }
            C_cd9a70_1* x8_5 = x21_1->m10;
            if (x8_5) {
                unsigned long x8_6 = x8_5->m0;
                C_cd9a70_2* x9_4 = (C_cd9a70_2*)((char*)x0 + (x8_6 >> 11 & 1));
                x9_4->m750 = 1 << ((unsigned)x8_6 >> 8 & 7) | x9_4->m750;
            }
            if (x20_1) {
                x20_1->__release_shared();
            }
            x21_1 = x21_1 + 1;
        } while ((void*)x21_1 != (void*)&x0->m700);
        x0->m742 = x0->m742 | 4;
    }
}
}

namespace at_cd9d70 {
struct C_cd9d70_1;
struct C_cd9d70_4;
struct C_cd9d70;
struct C_cd9d70_2;
struct C_cd9d70_3;
struct C_cd9d70_5;
struct C_cd9d70_1 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_cd9d70_4 {
};
struct C_cd9d70 {
    unsigned f_cd9d70(C_cd9d70_3* x1);
    char _0[0x100];
    C_cd9d70_1 m100;
    char _118[0x5e8];
    C_cd9d70_4 m700;
};
struct C_cd9d70_2 {
    void* m0;
    Owner* m8;
    void* m10;
};
struct C_cd9d70_3 {
    char _0[0x20];
    C_cd9d70_5* m20;
};
struct C_cd9d70_5 {
    unsigned sub_0cda000(void*);
};
unsigned C_cd9d70::f_cd9d70(C_cd9d70_3* x1) {
    unsigned x0_6;
    Owner* x19_1;
    unsigned x21_1;
    Owner* x23_1;
    C_cd9d70_1* x24_1;
    void* x8_1;
    void* x9_3;
    C_cd9d70_2 fr8;
    x21_1 = 0;
    x24_1 = &m100;
    do {
        x8_1 = x24_1->m0;
        x19_1 = x24_1->m8;
        if (x19_1) {
            x19_1->__add_shared();
            x9_3 = x24_1->m10;
            fr8.m0 = x8_1;
            fr8.m8 = x19_1;
            x19_1->__add_shared();
        } else {
            x9_3 = x24_1->m10;
            fr8.m0 = x8_1;
            fr8.m8 = nullptr;
        }
        fr8.m10 = x9_3;
        {
        auto c4_ = [&]() INLINE {
            Owner* x21_2e = fr8.m8;
            if (x21_2e) {
                x21_2e->__release_shared();
            }
            if (x19_1) {
                x19_1->__release_shared();
            }
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_6 = x1->m20->sub_0cda000(&fr8);
        c4.on = false;
        }
        x23_1 = fr8.m8;
        if (x23_1) {
            x23_1->__release_shared();
        }
        x21_1 = x0_6 + x21_1;
        if (x19_1) {
            x19_1->__release_shared();
        }
        x24_1 = x24_1 + 1;
    } while (x24_1 != (__typeof__(x24_1))&m700);
    return x21_1;
}
}

namespace at_cda6a0 {
struct C_cda6a0;
struct C_cda6a0_1;
struct C_cda6a0 {
    unsigned f_cda6a0();
    void* m0;
    Owner* m8;
    C_cda6a0_1* m10;
};
struct C_cda6a0_1 {
    char _0[0x70];
    unsigned m70;
};
unsigned C_cda6a0::f_cda6a0() {
    Owner* x19_1 = m8;
    C_cda6a0_1* x8_1 = m10;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    bool x20_1 = x8_1 && x8_1->m70 != 0;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_cda720 {
struct C_cda720_0;
struct C_cda720_1;
struct C_cda720_0 {
    char _0[0x1530];
    unsigned m1530;
    char _1534[0x64];
    void* m1598;
    unsigned m15a0;
};
struct C_cda720_1 {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char _3[0x1];
    unsigned m4;
};
void sub_0cd7c30(void*);
unsigned sub_0cd81e0(void*, unsigned);
void f_cda720(C_cda720_0* x0, C_cda720_1* x1, unsigned p2) {
    unsigned long x20_2;
    unsigned x8_8;
    sub_0cd7c30(x0);
    x1->m0 = 3;
    x1->m1 = x0->m15a0;
    x1->m4 = x0->m1530;
    if (!(p2 >> 0 & 1)) {
        goto Lcda768;
    }
n1:;
    x1->m2 = x1->m2 | 1;
Lcda768:;
    x20_2 = 0;
    goto Lcda794;
n3:;
    x8_8 = 65535;
    goto Lcda7b4;
Lcda788:;
    x8_8 = *(unsigned*)((char*)x0 + (x20_2 << 2)) & 0xfffff000;
    goto Lcda7b4;
Lcda794:;
    switch (sub_0cd81e0(x0->m1598, (unsigned)x20_2) & 255) {
    case 0: case 3: case 4: case 5: goto Lcda7b0;
    case 1: goto Lcda788;
    default: goto n3;
    }
Lcda7b0:;
    x8_8 = *(unsigned*)((char*)x0 + (x20_2 << 2));
Lcda7b4:;
    *(unsigned short*)((char*)((char*)x1 + 8) + (x20_2 << 1)) = x8_8;
    x20_2 = x20_2 + 1;
    if (x20_2 != 64) {
        goto Lcda794;
    }
n5:;
}
}

namespace at_cda950 {
struct C_cda950_0;
struct C_cda950_1;
struct C_cda950_0 {
    char _0[0x740];
    unsigned short m740;
    unsigned char m742;
    char _743[0xe3d];
    unsigned m1580;
    char _1584[0x14];
    C_cda950_1* m1598;
    char _15a0[0x34];
    unsigned char m15d4;
};
struct C_cda950_1 {
    unsigned sub_0cda7e0(unsigned, unsigned, unsigned);
};
void sub_0cd78d0(void*, unsigned);
void f_cda950(C_cda950_0* x0, unsigned p1, unsigned p2, unsigned p3) {
    unsigned long x1 = p1;
    unsigned long x2 = p2;
    unsigned long x3 = p3;
    unsigned x19_1 = (unsigned)x3;
    if ((x0->m1598->sub_0cda7e0((unsigned)x1, (unsigned)x2, (unsigned)x3) & 255) != 0) {
        return;
    }
    unsigned long x1_1 = (unsigned)x1 + ((unsigned)x2 << 3);
    if ((*(unsigned*)((char*)x0 + ((unsigned long)(unsigned)x1_1 << 2)) & 4095) != x19_1) {
        x0->m742 = 0;
        x0->m740 = 0;
        x0->m15d4 = 1;
        x0->m1580 = 0;
    }
    *(unsigned*)((char*)x0 + (x1_1 << 2)) = x19_1;
    sub_0cd78d0(x0, (unsigned)x1_1);
}
}

namespace at_cdaac0 {
struct C_cdaac0_0;
struct C_cdaac0_1;
struct C_cdaac0_0 {
    void sub_0cd85f0(unsigned long, unsigned);
    char _0[0x8];
    Owner* m8;
    char _10[0x8];
};
struct C_cdaac0_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
unsigned f_cdaac0(unsigned long x0, C_cdaac0_1* x1) {
    unsigned x19_2;
    C_cdaac0_0 fr8;
    if (x1->m4 == 0xffffffff || x1->m8 == 0xffffffff) {
        x19_2 = 0;
    } else {
        unsigned x2_1 = x1->m0;
        fr8.sub_0cd85f0(x0, x2_1);
        unsigned long x8_3 = x1->m4;
        unsigned long x9_1 = x1->m8;
        Owner* x20_2 = fr8.m8;
        x19_2 = *(unsigned*)((char*)x0 + ((unsigned long)((char*)x8_3 + (x9_1 << 3)) << 2)) >> 12 & 15;
        if (x20_2) {
            x20_2->__release_shared();
        }
    }
    return x19_2;
}
}

namespace at_cdac40 {
struct C_cdac40;
struct C_cdac40_1;
struct C_cdac40_2;
struct C_cdac40 {
    unsigned sub_0cdacf0(unsigned, void*);
    unsigned long f_cdac40();
};
struct C_cdac40_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdac40_2 {
    void* m0;
    C_cdac40* m8;
    char _10[0x10];
    C_cdac40_1* m20;
    char _28[0x8];
};
extern char data_1c14b68;
unsigned long C_cdac40::f_cdac40() {
    unsigned x0_1;
    C_cdac40_1* x0_2p;
    C_cdac40_2 fr0;
    fr0.m0 = &data_1c14b68;
    fr0.m8 = this;
    fr0.m20 = (C_cdac40_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cdac40_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1 = sub_0cdacf0(10, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return (unsigned long)x0_1;
}
}

namespace at_cdaf60 {
struct C_cdaf60_0;
struct C_cdaf60_1;
struct C_cdaf60_2;
struct C_cdaf60_3;
struct C_cdaf60_4;
struct C_cdaf60_0 {
    unsigned m0;
};
struct C_cdaf60_1 {
    unsigned m0;
};
struct C_cdaf60_2 {
    void* m0;
};
struct C_cdaf60_3 {
    C_cdaf60_4* m0;
};
struct C_cdaf60_4 {
    char _0[0x30];
    void* m30;
};
C_cdaf60_2* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_cdaf60(C_cdaf60_3* x0, unsigned p1, unsigned p2) {
    unsigned frc_; C_cdaf60_0& frc = *(C_cdaf60_0*)&frc_;
    unsigned fr8_; C_cdaf60_1& fr8 = *(C_cdaf60_1*)&fr8_;
    frc.m0 = p1;
    fr8.m0 = p2;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc, (unsigned long)&fr8);
    }
    C_cdaf60_2* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_cdb060 {
struct C_cdb060;
struct C_cdb060_1;
struct C_cdb060_2;
struct C_cdb060 {
    unsigned f_cdb060(C_cdb060_1* x1, C_cdb060_2* x2);
    char _0[0x8];
    unsigned long m8;
};
struct C_cdb060_1 {
    unsigned m0;
};
struct C_cdb060_2 {
    unsigned m0;
};
unsigned C_cdb060::f_cdb060(C_cdb060_1* x1, C_cdb060_2* x2) {
    return (unsigned long)((*(unsigned*)((char*)m8 + ((unsigned long)x1->m0 + ((unsigned long)x2->m0 << 3) << 2)) & 61440) == 24576);
}
}

namespace at_cdb160 {
struct C_cdb160;
struct C_cdb160_1;
struct C_cdb160_2;
struct C_cdb160 {
    unsigned sub_0cdacf0(unsigned, void*);
    unsigned long f_cdb160();
};
struct C_cdb160_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdb160_2 {
    void* m0;
    C_cdb160* m8;
    char _10[0x10];
    C_cdb160_1* m20;
    char _28[0x8];
};
extern char data_1c14bb0;
unsigned long C_cdb160::f_cdb160() {
    unsigned x0_1;
    C_cdb160_1* x0_2p;
    C_cdb160_2 fr0;
    fr0.m0 = &data_1c14bb0;
    fr0.m8 = this;
    fr0.m20 = (C_cdb160_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cdb160_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1 = sub_0cdacf0(9, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return (unsigned long)x0_1;
}
}

namespace at_cdb2a0 {
struct C_cdb2a0;
struct C_cdb2a0_1;
struct C_cdb2a0_2;
struct C_cdb2a0 {
    unsigned f_cdb2a0(C_cdb2a0_1* x1, C_cdb2a0_2* x2);
    char _0[0x8];
    unsigned long m8;
};
struct C_cdb2a0_1 {
    unsigned m0;
};
struct C_cdb2a0_2 {
    unsigned m0;
};
unsigned C_cdb2a0::f_cdb2a0(C_cdb2a0_1* x1, C_cdb2a0_2* x2) {
    return (unsigned long)((*(unsigned*)((char*)m8 + ((unsigned long)x1->m0 + ((unsigned long)x2->m0 << 3) << 2)) & 61440) == 16384);
}
}

namespace at_cdb530 {
struct C_cdb530;
struct C_cdb530_1;
struct C_cdb530_2;
struct C_cdb530 {
    unsigned sub_0cdacf0(unsigned, void*);
    unsigned long f_cdb530();
};
struct C_cdb530_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdb530_2 {
    void* m0;
    C_cdb530* m8;
    char _10[0x10];
    C_cdb530_1* m20;
    char _28[0x8];
};
extern char data_1c14c40;
unsigned long C_cdb530::f_cdb530() {
    unsigned x0_1;
    C_cdb530_1* x0_2p;
    C_cdb530_2 fr0;
    fr0.m0 = &data_1c14c40;
    fr0.m8 = this;
    fr0.m20 = (C_cdb530_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cdb530_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1 = sub_0cdacf0(11, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return (unsigned long)x0_1;
}
}

namespace at_cdb5e0 {
struct C_cdb5e0;
struct C_cdb5e0_1;
struct C_cdb5e0_2;
struct C_cdb5e0 {
    unsigned sub_0cdacf0(unsigned, void*);
    unsigned long f_cdb5e0();
};
struct C_cdb5e0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdb5e0_2 {
    void* m0;
    C_cdb5e0* m8;
    char _10[0x10];
    C_cdb5e0_1* m20;
    char _28[0x8];
};
extern char data_1c14bf8;
unsigned long C_cdb5e0::f_cdb5e0() {
    unsigned x0_1;
    C_cdb5e0_1* x0_2p;
    C_cdb5e0_2 fr0;
    fr0.m0 = &data_1c14bf8;
    fr0.m8 = this;
    fr0.m20 = (C_cdb5e0_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cdb5e0_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1 = sub_0cdacf0(12, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return (unsigned long)x0_1;
}
}

namespace at_cdb720 {
struct C_cdb720;
struct C_cdb720_1;
struct C_cdb720_2;
struct C_cdb720 {
    unsigned f_cdb720(C_cdb720_1* x1, C_cdb720_2* x2);
    char _0[0x8];
    unsigned long m8;
};
struct C_cdb720_1 {
    unsigned m0;
};
struct C_cdb720_2 {
    unsigned m0;
};
unsigned C_cdb720::f_cdb720(C_cdb720_1* x1, C_cdb720_2* x2) {
    return (unsigned long)((*(unsigned*)((char*)m8 + ((unsigned long)x1->m0 + ((unsigned long)x2->m0 << 3) << 2)) & 61440) == 12288);
}
}

namespace at_cdb7e0 {
struct C_cdb7e0;
struct C_cdb7e0_1;
struct C_cdb7e0_2;
struct C_cdb7e0 {
    unsigned f_cdb7e0(C_cdb7e0_1* x1, C_cdb7e0_2* x2);
    char _0[0x8];
    unsigned long m8;
};
struct C_cdb7e0_1 {
    unsigned m0;
};
struct C_cdb7e0_2 {
    unsigned m0;
};
unsigned C_cdb7e0::f_cdb7e0(C_cdb7e0_1* x1, C_cdb7e0_2* x2) {
    return (unsigned long)((*(unsigned*)((char*)m8 + ((unsigned long)x1->m0 + ((unsigned long)x2->m0 << 3) << 2)) & 61440) == 8192);
}
}

namespace at_cdb810 {
struct C_cdb810_0 {
    char _0[0x740];
    unsigned short m740;
    unsigned char m742;
    char _743[0xe3d];
    unsigned m1580;
    char _1584[0x50];
    unsigned char m15d4;
};
unsigned sub_0cdb2d0(void*, unsigned, unsigned);
void f_cdb810(C_cdb810_0* x0, unsigned p1, unsigned p2, unsigned p3) {
    unsigned long x3 = p3;
    unsigned x21_1 = p1 + (p2 << 3);
    if ((sub_0cdb2d0(x0, x21_1, (unsigned)x3) & 255) == 0) {
        unsigned long x8_2 = (unsigned long)x21_1 << 2;
        *(unsigned*)((char*)x0 + x8_2) = (unsigned)(*(unsigned*)((char*)x0 + x8_2) & 0xffffffff00000ffful | ((unsigned)x3 & 1048575) << 12);
        x0->m742 = 0;
        x0->m740 = 0;
        x0->m15d4 = 1;
        x0->m1580 = 0;
    }
}
}

namespace at_cdb880 {
struct C_cdb880_0;
struct C_cdb880_1;
struct C_cdb880_2;
struct C_cdb880_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdb880_1 {
    void* m0;
    char _8[0x18];
    C_cdb880_0* m20;
    char _28[0x8];
};
struct C_cdb880_2 {
    unsigned sub_0cdb920(void*);
};
extern char data_1c14c88;
unsigned f_cdb880(C_cdb880_2* p0) {
    unsigned x0_1;
    C_cdb880_0* x0_2p;
    C_cdb880_1 fr0;
    fr0.m0 = &data_1c14c88;
    fr0.m20 = (C_cdb880_0*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_cdb880_0* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1 = p0->sub_0cdb920(&fr0);
    c3.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0_1;
}
}

namespace at_cdb920 {
struct C_cdb920_0;
struct C_cdb920_1;
struct C_cdb920_2;
struct C_cdb920_3;
struct C_cdb920_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
    unsigned sub_0cdba80(unsigned);
};
struct C_cdb920_1 {
    unsigned m0;
};
struct C_cdb920_2 {
    void sub_0cdba10(unsigned);
    char _0[0x20];
    C_cdb920_0* m20;
    char _28[0x8];
};
struct C_cdb920_3 {
    char _0[0x700];
    unsigned m700;
    char _704[0x3c];
    unsigned char m740;
};
unsigned f_cdb920(C_cdb920_3* x0, unsigned long x1) {
    unsigned x0_3;
    C_cdb920_0* x0_4p;
    unsigned x1_1;
    C_cdb920_1* x20_2;
    unsigned x21_1;
    unsigned long x20_1;
    C_cdb920_2 fr0;
    if (!(x0->m740 >> 0 & 1)) {
        fr0.sub_0cdba10((unsigned)x1);
        x20_1 = 0;
        x21_1 = 0;
        do {
            x1_1 = *(unsigned*)((char*)x0 + x20_1);
            {
            auto c4_ = [&]() INLINE {
                C_cdb920_0* x0_7pe = fr0.m20;
                if ((void*)&fr0 == (void*)x0_7pe) {
                    x0_7pe->v4();
                } else {
                    if (x0_7pe) {
                        x0_7pe->v5();
                    }
                }
            };
            Guard<decltype(c4_)> c4{c4_, true};
            x0_3 = fr0.m20->sub_0cdba80(x1_1);
            c4.on = false;
            }
            x20_1 = x20_1 + 4;
            x21_1 = x0_3 + x21_1;
        } while (x20_1 != 256);
        x0->m700 = x21_1;
        x0_4p = fr0.m20;
        x20_2 = (C_cdb920_1*)&x0->m700;
        if ((void*)&fr0 != (void*)x0_4p) {
            if (x0_4p) {
                x0_4p->v5();
            }
        } else {
            x0_4p->v4();
        }
        x0->m740 = x0->m740 | 1;
    } else {
        x20_2 = (C_cdb920_1*)&x0->m700;
    }
    return x20_2->m0;
}
}

namespace at_cdba80 {
struct C_cdba80_0;
struct C_cdba80_1;
struct C_cdba80_2;
struct C_cdba80_3;
struct C_cdba80_0 {
    unsigned m0;
};
struct C_cdba80_1 {
    void* m0;
};
struct C_cdba80_2 {
    C_cdba80_3* m0;
};
struct C_cdba80_3 {
    char _0[0x30];
    void* m30;
};
C_cdba80_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
unsigned f_cdba80(C_cdba80_2* x0, unsigned p1) {
    unsigned frc_; C_cdba80_0& frc = *(C_cdba80_0*)&frc_;
    frc.m0 = p1;
    if (x0) {
        return ((unsigned (*)(unsigned, unsigned long))x0->m0->m30)((unsigned)(unsigned long)x0, (unsigned long)&frc);
    }
    C_cdba80_1* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_cdbb60 {
struct C_cdbb60_0 {
    unsigned m0;
};
unsigned long f_cdbb60(void* x0, C_cdbb60_0* x1) {
    return (unsigned long)(x1->m0 != 0xffffffff);
}
}

namespace at_cdbb70 {
struct C_cdbb70;
struct C_cdbb70_1;
struct C_cdbb70_2;
struct C_cdbb70 {
    unsigned sub_0cdacf0(unsigned, void*);
    unsigned long f_cdbb70();
    char _0[0x740];
    unsigned char m740;
    char _741[0xe37];
    unsigned long m1578;
};
struct C_cdbb70_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdbb70_2 {
    void* m0;
    C_cdbb70* m8;
    char _10[0x10];
    C_cdbb70_1* m20;
    char _28[0x8];
};
extern char data_1c14cd0;
unsigned long C_cdbb70::f_cdbb70() {
    unsigned x0_1;
    C_cdbb70_1* x0_2p;
    C_cdbb70_2 fr0;
    if (!(m740 >> 1 & 1)) {
        m1578 = 0xfffffffffffffffful;
    }
    fr0.m0 = &data_1c14cd0;
    fr0.m8 = this;
    fr0.m20 = (C_cdbb70_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cdbb70_1* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_1 = sub_0cdacf0(1, &fr0);
    c6.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return (unsigned long)x0_1;
}
}

namespace at_cdbcc0 {
struct C_cdbcc0;
struct C_cdbcc0_1;
struct C_cdbcc0_2;
struct C_cdbcc0_3;
struct C_cdbcc0_4;
struct C_cdbcc0_5;
struct C_cdbcc0 {
    unsigned f_cdbcc0(C_cdbcc0_4* x1, C_cdbcc0_5* x2);
    char _0[0x8];
    C_cdbcc0_2* m8;
};
struct C_cdbcc0_1 {
    void sub_0cd83c0(void*, unsigned, unsigned);
    char _0[0x8];
    Owner* m8;
    C_cdbcc0_3* m10;
};
struct C_cdbcc0_2 {
    char _0[0x1578];
    unsigned m1578;
    unsigned m157c;
};
struct C_cdbcc0_3 {
    unsigned m0;
    char _4[0x78];
    unsigned m7c;
};
struct C_cdbcc0_4 {
    unsigned m0;
};
struct C_cdbcc0_5 {
    unsigned m0;
};
unsigned C_cdbcc0::f_cdbcc0(C_cdbcc0_4* x1, C_cdbcc0_5* x2) {
    unsigned x19_2;
    C_cdbcc0_1 fr8;
    C_cdbcc0_2* x19_1 = m8;
    unsigned x20_1 = x1->m0;
    unsigned x21_1 = x2->m0;
    fr8.sub_0cd83c0(x19_1, x20_1, x21_1);
    C_cdbcc0_3* x8_1 = fr8.m10;
    if (!x8_1 || x8_1->m7c != 16) {
        x19_2 = 0;
    } else {
        x19_1->m1578 = x8_1->m0;
        x19_1->m157c = x20_1 + (x21_1 << 3);
        x19_2 = 1;
    }
    Owner* x20_2 = fr8.m8;
    if (x20_2) {
        x20_2->__release_shared();
    }
    return x19_2;
}
}

namespace at_cdbe70 {
struct C_cdbe70_0;
struct C_cdbe70_1;
struct C_cdbe70_2;
struct C_cdbe70_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdbe70_1 {
    void* m0;
    char _8[0x18];
    C_cdbe70_0* m20;
    char _28[0x8];
};
struct C_cdbe70_2 {
    unsigned sub_0cda410(unsigned, void*);
};
extern char data_1c14d18;
unsigned f_cdbe70(C_cdbe70_2* p0) {
    unsigned x0_1;
    C_cdbe70_0* x0_2p;
    C_cdbe70_1 fr0;
    fr0.m0 = &data_1c14d18;
    fr0.m20 = (C_cdbe70_0*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_cdbe70_0* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1 = p0->sub_0cda410(2, &fr0);
    c3.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0_1;
}
}

namespace at_cdbfa0 {
struct C_cdbfa0;
struct C_cdbfa0_1;
struct C_cdbfa0 {
    unsigned f_cdbfa0();
    void* m0;
    Owner* m8;
    C_cdbfa0_1* m10;
};
struct C_cdbfa0_1 {
    char _0[0x7c];
    unsigned m7c;
};
unsigned C_cdbfa0::f_cdbfa0() {
    Owner* x19_1 = m8;
    C_cdbfa0_1* x8_1 = m10;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    bool x20_1 = x8_1 && x8_1->m7c == 17;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_cdc7e0 {
struct C_cdc7e0;
struct C_cdc7e0_1;
struct C_cdc7e0 {
    unsigned f_cdc7e0();
    void* m0;
    Owner* m8;
    C_cdc7e0_1* m10;
};
struct C_cdc7e0_1 {
    char _0[0x78];
    unsigned m78;
};
unsigned C_cdc7e0::f_cdc7e0() {
    Owner* x19_1 = m8;
    C_cdc7e0_1* x8_1 = m10;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    bool x20_1 = x8_1 && x8_1->m78 == 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_cdcc10 {
struct C_cdcc10_0 {
    void* m0;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
C_cdcc10_0* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12out_of_rangeD1Ev __asm__("_ZNSt12out_of_rangeD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12out_of_range __asm__("_ZTVSt12out_of_range");
extern char data_16e02e0;
extern char data_1b50ee0;
unsigned long f_cdcc10(unsigned long x0, unsigned long x1) {
    C_cdcc10_0* x0_3;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_3);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x1 >= 4) {
        x0_3 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_3, &data_16e02e0);
        cw.on = false;
        x0_3->m0 = ((char*)&lib__ZTVSt12out_of_range + 16);
        lib___cxa_throw(x0_3, &data_1b50ee0, &lib__ZNSt12out_of_rangeD1Ev);
    }
    return (unsigned long)((unsigned long)((char*)x0 + x1 * 24));
}
}

namespace at_cdcfc0 {
struct C_cdcfc0_0;
struct C_cdcfc0_1;
struct C_cdcfc0_2;
struct C_cdcfc0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_cdcfc0_1 {
    void sub_0cd83c0(void*, unsigned, unsigned);
    char _0[0x8];
    C_cdcfc0_0* m8;
    void* m10;
};
struct C_cdcfc0_2 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
unsigned f_cdcfc0(void* x0, C_cdcfc0_2* x1) {
    unsigned x19_1;
    C_cdcfc0_0* x20_1;
    unsigned x9_2;
    C_cdcfc0_1 fr8;
    if (x1->m0 > 63) {
        goto Lcdd040;
    }
n1:;
    x9_2 = x1->m4;
    if (x9_2 == 0) {
        goto Lcdd040;
    }
n2:;
    fr8.sub_0cd83c0(x0, x9_2 - 1, x1->m8);
    x20_1 = fr8.m8;
    x19_1 = (fr8.m10 != nullptr);
    if (!x20_1 || __atomic_fetch_sub((unsigned long*)((char*)x20_1 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto Lcdd044;
    }
n4:;
    x20_1->v2();
    ((Owner*)x20_1)->__release_weak();
    goto Lcdd044;
Lcdd040:;
    x19_1 = 0;
Lcdd044:;
    return x19_1;
}
}

namespace at_cdd060 {
struct C_cdd060_0;
struct C_cdd060_1;
struct C_cdd060_0 {
    void sub_0cd83c0(void*, unsigned, unsigned);
    char _0[0x8];
    Owner* m8;
    void* m10;
};
struct C_cdd060_1 {
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
unsigned f_cdd060(void* x0, C_cdd060_1* x1) {
    unsigned x19_1;
    Owner* x20_1;
    unsigned x9_2;
    C_cdd060_0 fr8;
    if (x1->m0 > 63) {
        goto Lcdd0e4;
    }
n1:;
    x9_2 = x1->m4;
    if (x9_2 > 6) {
        goto Lcdd0e4;
    }
n2:;
    fr8.sub_0cd83c0(x0, x9_2 + 1, x1->m8);
    x20_1 = fr8.m8;
    x19_1 = (fr8.m10 != nullptr);
    if (!x20_1) {
        goto Lcdd0e8;
    }
n4:;
    x20_1->__release_shared();
    goto Lcdd0e8;
Lcdd0e4:;
    x19_1 = 0;
Lcdd0e8:;
    return x19_1;
}
}

namespace at_cdd470 {
struct C_cdd470_0;
struct C_cdd470_1;
struct C_cdd470_2;
struct C_cdd470_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cdd470_1 {
    void* m0;
    char _8[0x18];
    C_cdd470_0* m20;
    char _28[0x8];
};
struct C_cdd470_2 {
    unsigned sub_0cda410(unsigned, void*);
};
extern char data_1c14da8;
unsigned f_cdd470(C_cdd470_2* p0) {
    unsigned x0_1;
    C_cdd470_0* x0_2p;
    C_cdd470_1 fr0;
    fr0.m0 = &data_1c14da8;
    fr0.m20 = (C_cdd470_0*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_cdd470_0* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1 = p0->sub_0cda410(6, &fr0);
    c3.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0_1;
}
}

namespace at_cdd5a0 {
struct C_cdd5a0;
struct C_cdd5a0_1;
struct C_cdd5a0 {
    unsigned f_cdd5a0();
    void* m0;
    Owner* m8;
    C_cdd5a0_1* m10;
};
struct C_cdd5a0_1 {
    char _0[0x74];
    unsigned m74;
};
unsigned C_cdd5a0::f_cdd5a0() {
    Owner* x19_1 = m8;
    C_cdd5a0_1* x8_1 = m10;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    bool x20_1 = x8_1 && x8_1->m74 == 1;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return x20_1;
}
}

namespace at_cdd620 {
struct C_cdd620;
struct C_cdd620_1;
struct C_cdd620_2;
struct C_cdd620 {
    unsigned sub_0cdd720(void*, void*, unsigned);
    unsigned f_cdd620(V4 q0);
};
struct C_cdd620_1 {
    void sub_0cdd690(float, float);
    void* m0;
    unsigned m8;
    char _c[0x4];
};
struct C_cdd620_2 {
    void* m0;
    void* m8;
};
extern char data_1c14df0;
unsigned C_cdd620::f_cdd620(V4 q0) {
    unsigned x0_3;
    void* x2_1;
    unsigned x3_1;
    C_cdd620_1 fr10;
    C_cdd620_2 fr0;
    fr10.sub_0cdd690(vGet(q0, 0), vGet(q0, 2));
    if (*(unsigned*)((char*)&fr10 + 4) == 0xffffffff) {
        goto Lcdd678;
    }
n1:;
    x3_1 = fr10.m8;
    if (x3_1 == 0xffffffff) {
        goto Lcdd678;
    }
n2:;
    x2_1 = fr10.m0;
    fr0.m0 = &data_1c14df0;
    fr0.m8 = nullptr;
    {
    auto c5_ = [&]() INLINE {
    };
    Guard<decltype(c5_)> c5{c5_, true};
    x0_3 = sub_0cdd720(&fr0, x2_1, x3_1);
    c5.on = false;
    }
    goto Lcdd67c;
Lcdd678:;
    x0_3 = 0;
Lcdd67c:;
    return x0_3;
}
}

namespace at_cdd690 {
struct C_cdd690 {
    void f_cdd690(float s0, float s1);
    unsigned m0;
    unsigned m4;
    unsigned m8;
};
void C_cdd690::f_cdd690(float s0, float s1) {
    unsigned x10_1;
    unsigned x8_2;
    unsigned x9_5;
    if (s0 < 135.0f) {
        x8_2 = (unsigned)(s0 / 15.0f);
        x10_1 = (unsigned)(s1 / 12.0f);
        x9_5 = (x10_1 << 3) + x8_2;
    } else {
        unsigned x8_4 = (unsigned)(-135.0f + s0);
        unsigned long x9_4 = (unsigned long)x8_4 * 0x88888889 >> 37;
        x8_2 = 0xffffffff;
        x10_1 = x8_2;
        x9_5 = (unsigned)((float)(((unsigned)x9_4 << 1) + 64) + (float)(x8_4 + (unsigned)x9_4 * 0xffffffc4) / 15.0f);
    }
    m0 = x9_5;
    m4 = x8_2;
    m8 = x10_1;
}
}

namespace at_cdddd0 {
struct C_cdddd0;
struct C_cdddd0_1;
struct C_cdddd0_4;
struct C_cdddd0_5;
struct C_cdddd0_2;
struct C_cdddd0_3;
struct C_cdddd0 {
    void sub_0cdddd0(unsigned, void*, void*);
    unsigned sub_0cddf80(unsigned, void*);
    void f_cdddd0(unsigned p1, void* x2, C_cdddd0_3* x3);
};
struct C_cdddd0_1 {
    unsigned m0;
};
struct C_cdddd0_4 {
    C_cdddd0_1* sub_0cd3e20(unsigned long);
};
struct C_cdddd0_5 {
    C_cdddd0_1* sub_0cd3e20(unsigned);
};
struct C_cdddd0_2 {
    char _0[0x40];
    C_cdddd0_4 m40;
    char _41[0x1ff];
    C_cdddd0_5 m240;
    char _241[0x203];
    unsigned m444;
    unsigned m448;
    unsigned m44c;
};
struct C_cdddd0_3 {
    unsigned m0;
    unsigned m4;
};
void sub_0cd3e20();
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
void C_cdddd0::f_cdddd0(unsigned p1, void* x2, C_cdddd0_3* x3) {
    C_cdddd0_1* x0_13;
    C_cdddd0_1* x0_18;
    C_cdddd0_1* x0_9;
    unsigned long x21_2;
    unsigned x24_1;
    C_cdddd0_1* x24_2;
    C_cdddd0_1* x25_1;
    C_cdddd0_1* x25_2;
    unsigned long x26_1;
    void* x8_12;
    void* x8_14;
    unsigned x8_4;
    C_cdddd0_2 fr0;
    (unsigned long)__builtin_memcpy(&fr0, x2, 1104);
    if (!(sub_0cddf80(p1, &fr0) >> 0 & 1)) {
        goto Lcdde50;
    }
n1:;
    x3->m0 = x3->m0 + 1;
Lcdde30:;
    return;
Lcdde50:;
    x8_4 = fr0.m444;
    if (x8_4 == 0) {
        goto Lcddf68;
    }
n2:;
    x26_1 = fr0.m448;
    if ((unsigned)x26_1 == 0) {
        goto Lcddf68;
    }
n3:;
    fr0.m444 = x8_4 - 1;
    fr0.m44c = fr0.m44c + 1;
    x21_2 = 0;
    fr0.m448 = (unsigned)x26_1 - 1;
Lcdde8c:;
    x24_1 = fr0.m40.sub_0cd3e20(x21_2)->m0;
    x25_1 = fr0.m40.sub_0cd3e20(x21_2);
    x0_9 = fr0.m240.sub_0cd3e20(fr0.m44c - 1);
    *(void**)x0_9 = *(void**)x25_1;
    if (x21_2 == (unsigned long)fr0.m448) {
        goto Lcddefc;
    }
n4:;
    x25_2 = fr0.m40.sub_0cd3e20(x21_2);
    x0_13 = (C_cdddd0_1*)(((unsigned long (*)(unsigned long, unsigned))sub_0cd3e20)((unsigned long)&fr0.m40, fr0.m448));
    x8_12 = *(void**)x25_2;
    *(void**)x25_2 = *(void**)x0_13;
    *(void**)x0_13 = x8_12;
Lcddefc:;
    sub_0cdddd0(x24_1, &fr0, x3);
    if (x21_2 == (unsigned long)fr0.m448) {
        goto Lcddf48;
    }
n5:;
    x24_2 = fr0.m40.sub_0cd3e20(x21_2);
    x0_18 = (C_cdddd0_1*)(((unsigned long (*)(unsigned long, unsigned))sub_0cd3e20)((unsigned long)&fr0.m40, fr0.m448));
    x8_14 = *(void**)x24_2;
    *(void**)x24_2 = *(void**)x0_18;
    *(void**)x0_18 = x8_14;
Lcddf48:;
    if (x3->m0 != 0 && x3->m4 != 0) {
        goto Lcdde30;
    }
Lcddf58:;
    x21_2 = x21_2 + 1;
    if (x21_2 < x26_1) {
        goto Lcdde8c;
    }
    goto Lcdde30;
Lcddf68:;
    x3->m4 = x3->m4 + 1;
    goto Lcdde30;
}
}

namespace at_cde690 {
struct C_cde690_0;
struct C_cde690_1;
struct C_cde690_2;
struct C_cde690_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cde690_1 {
    void* m0;
    char _8[0x18];
    C_cde690_0* m20;
    char _28[0x8];
};
struct C_cde690_2 {
    unsigned sub_0cda410(unsigned, void*);
};
extern char data_1c14e10;
unsigned f_cde690(C_cde690_2* p0) {
    unsigned x0_1;
    C_cde690_0* x0_2p;
    C_cde690_1 fr0;
    fr0.m0 = &data_1c14e10;
    fr0.m20 = (C_cde690_0*)&fr0;
    {
    auto c3_ = [&]() INLINE {
        C_cde690_0* x0_5e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_5e) {
            x0_5e->v4();
        } else {
            if (x0_5e) {
                x0_5e->v5();
            }
        }
    };
    Guard<decltype(c3_)> c3{c3_, true};
    x0_1 = p0->sub_0cda410(7, &fr0);
    c3.on = false;
    }
    x0_2p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_2p) {
        if (x0_2p) {
            x0_2p->v5();
        }
    } else {
        x0_2p->v4();
    }
    return x0_1;
}
}

namespace at_cde7c0 {
struct C_cde7c0 {
    unsigned long f_cde7c0();
    void* m0;
    Owner* m8;
    void* m10;
};
unsigned long C_cde7c0::f_cde7c0() {
    Owner* x19_1 = m8;
    void* x20_1 = m10;
    m0 = nullptr;
    m8 = nullptr;
    m10 = nullptr;
    if (x19_1) {
        x19_1->__release_shared();
    }
    return (unsigned long)(x20_1 != nullptr);
}
}

namespace at_cde830 {
struct C_cde830;
struct C_cde830_1;
struct C_cde830_2;
struct C_cde830 {
    unsigned sub_0cdacf0(unsigned, void*);
    void sub_0cdc320();
    unsigned long f_cde830();
};
struct C_cde830_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4() noexcept;
    virtual void v5() noexcept;
};
struct C_cde830_2 {
    void* m0;
    C_cde830* m8;
    char _10[0x10];
    C_cde830_1* m20;
    char _28[0x8];
};
extern char data_1c14e58;
unsigned long C_cde830::f_cde830() {
    unsigned x0_2;
    C_cde830_1* x0_3p;
    C_cde830_2 fr0;
    sub_0cdc320();
    fr0.m0 = &data_1c14e58;
    fr0.m8 = this;
    fr0.m20 = (C_cde830_1*)&fr0;
    {
    auto c6_ = [&]() INLINE {
        C_cde830_1* x0_6e = fr0.m20;
        if ((void*)&fr0 == (void*)x0_6e) {
            x0_6e->v4();
        } else {
            if (x0_6e) {
                x0_6e->v5();
            }
        }
    };
    Guard<decltype(c6_)> c6{c6_, true};
    x0_2 = sub_0cdacf0(8, &fr0);
    c6.on = false;
    }
    x0_3p = fr0.m20;
    if ((void*)&fr0 != (void*)x0_3p) {
        if (x0_3p) {
            x0_3p->v5();
        }
    } else {
        x0_3p->v4();
    }
    return (unsigned long)x0_2;
}
}

namespace at_cdf1c0 {
struct C_cdf1c0_1;
struct C_cdf1c0_2;
struct C_cdf1c0;
struct C_cdf1c0_1 {
    void sub_0cd65c0();
};
struct C_cdf1c0_2 {
};
struct C_cdf1c0 {
    void f_cdf1c0();
    char _0[0x8];
    C_cdf1c0_1 m8;
    char _9[0x15d7];
    unsigned long m15e0;
    void* m15e8;
    void* m15f0;
    void* m15f8;
    void* m1600;
    void* m1608;
    void* m1610;
    void* m1618;
    void* m1620;
    void* m1628;
    void* m1630;
    void* m1638;
    void* m1640;
    void* m1648;
    void* m1650;
    void* m1658;
    void* m1660;
    void* m1668;
    void* m1670;
    void* m1678;
    void* m1680;
    void* m1688;
    void* m1690;
    void* m1698;
    void* m16a0;
    void* m16a8;
    void* m16b0;
    void* m16b8;
    void* m16c0;
    void* m16c8;
    void* m16d0;
    void* m16d8;
    void* m16e0;
    void* m16e8;
    void* m16f0;
    void* m16f8;
    void* m1700;
    void* m1708;
    void* m1710;
    void* m1718;
    void* m1720;
    char _1728[0x18];
    C_cdf1c0_2 m1740;
    char _1741[0x15f];
    void* m18a0;
    void* m18a8;
    unsigned char m18b0;
    char _18b1[0x7];
    void* m18b8;
    void* m18c0;
    void* m18c8;
    void* m18d0;
    void* m18d8;
    void* m18e0;
    void* m18e8;
    void* m18f0;
    unsigned m18f8;
    unsigned char m18fc;
    char _18fd[0x3];
    void* m1900;
};
extern char data_1c14ea0;
void C_cdf1c0::f_cdf1c0() {
    m8.sub_0cd65c0();
    m15e0 = 0xffffffff00000000ul;
    m1698 = &data_1c14ea0;
    m1720 = &m1740;
    m15e8 = nullptr;
    m15f0 = nullptr;
    m15f8 = nullptr;
    m1600 = nullptr;
    m1608 = nullptr;
    m1610 = nullptr;
    m1618 = nullptr;
    m1620 = nullptr;
    m1628 = nullptr;
    m1630 = nullptr;
    m1638 = nullptr;
    m1640 = nullptr;
    m1648 = nullptr;
    m1650 = nullptr;
    m1658 = nullptr;
    m1660 = nullptr;
    m1668 = nullptr;
    m1670 = nullptr;
    m1678 = nullptr;
    m1680 = nullptr;
    m1688 = nullptr;
    m1690 = nullptr;
    m16a0 = nullptr;
    m16a8 = nullptr;
    m16b0 = nullptr;
    m16b8 = nullptr;
    m16c0 = nullptr;
    m16c8 = nullptr;
    m16d0 = nullptr;
    m16d8 = nullptr;
    m16e0 = nullptr;
    m16e8 = nullptr;
    m16f0 = nullptr;
    m16f8 = nullptr;
    m1700 = nullptr;
    m1708 = nullptr;
    m1710 = nullptr;
    m1718 = nullptr;
    m18a0 = nullptr;
    m18a8 = nullptr;
    m18b0 = 0;
    m18b8 = nullptr;
    m18c0 = nullptr;
    m18c8 = nullptr;
    m18d0 = nullptr;
    m18d8 = nullptr;
    m18e0 = nullptr;
    m18e8 = nullptr;
    m18f0 = nullptr;
    m18f8 = 0xffffffff;
    m18fc = 3;
    m1900 = nullptr;
}
}

}
// family 0x0cd03c0 _ZN3per9at_cd03c08f_cd03c0Ev
// family 0x0cd08b0 _ZN3per9at_cd08b08C_cd08b08f_cd08b0EPNS0_10C_cd08b0_2EPv
// family 0x0cd0970 _ZN3per9at_cd09708C_cd09708f_cd0970EPNS0_10C_cd0970_5Ej
// family 0x0cd0ac0 _ZN3per9at_cd0ac08C_cd0ac08f_cd0ac0EPNS0_10C_cd0ac0_2Ej
// family 0x0cd0df0 _ZN3per9at_cd0df08C_cd0df08f_cd0df0EPNS0_10C_cd0df0_1Ej
// family 0x0cd1a30 _ZN3per9at_cd1a308C_cd1a308f_cd1a30EPv
// family 0x0cd1ad0 _ZN3per9at_cd1ad08C_cd1ad08f_cd1ad0Ev
// family 0x0cd1e30 _ZN3per9at_cd1e308C_cd1e308f_cd1e30Ev
// family 0x0cd2390 _ZN3per9at_cd23908C_cd23908f_cd2390EPvS2_
// family 0x0cd2b30 _ZN3per9at_cd2b308C_cd2b308f_cd2b30Ev
// family 0x0cd33f0 _ZN3per9at_cd33f08C_cd33f08f_cd33f0Ev
// family 0x0cd3c10 _ZN3per9at_cd3c108C_cd3c108f_cd3c10EPNS0_10C_cd3c10_1E
// family 0x0cd3ca0 _ZN3per9at_cd3ca08C_cd3ca08f_cd3ca0Ev
// family 0x0cd4360 _ZN3per9at_cd43608f_cd4360Emm
// family 0x0cd5770 _ZN3per9at_cd57708C_cd57708f_cd5770Ev
// family 0x0cd5920 _ZN3per9at_cd59208C_cd59208f_cd5920Ev
// family 0x0cd5940 _ZN3per9at_cd59408C_cd59408f_cd5940Ev
// family 0x0cd59a0 _ZN3per9at_cd59a08C_cd59a08f_cd59a0Ej
// family 0x0cd5a80 _ZN3per9at_cd5a808C_cd5a808f_cd5a80Ev
// family 0x0cd5ee0 _ZN3per9at_cd5ee08C_cd5ee08f_cd5ee0Ev
// family 0x0cd65c0 _ZN3per9at_cd65c08f_cd65c0EPNS0_10C_cd65c0_1E
// family 0x0cd6a00 _ZN3per9at_cd6a008C_cd6a008f_cd6a00Ev
// family 0x0cd6ad0 _ZN3per9at_cd6ad08C_cd6ad08f_cd6ad0Ev
// family 0x0cd6e70 _ZN3per9at_cd6e708C_cd6e708f_cd6e70EPNS0_10C_cd6e70_2E
// family 0x0cd6f30 _ZN3per9at_cd6f308C_cd6f308f_cd6f30Ev
// family 0x0cd70a0 _ZN3per9at_cd70a08C_cd70a08f_cd70a0EPNS0_10C_cd70a0_2E
// family 0x0cd7170 _ZN3per9at_cd71708C_cd71708f_cd7170Ev
// family 0x0cd72e0 _ZN3per9at_cd72e08C_cd72e08f_cd72e0Ej
// family 0x0cd7550 _ZN3per9at_cd75508f_cd7550EPNS0_10C_cd7550_1E
// family 0x0cd8240 _ZN3per9at_cd82408f_cd8240EPNS0_10C_cd8240_2E
// family 0x0cd9a70 _ZN3per9at_cd9a708f_cd9a70EPNS0_10C_cd9a70_3E
// family 0x0cd9d70 _ZN3per9at_cd9d708C_cd9d708f_cd9d70EPNS0_10C_cd9d70_3E
// family 0x0cda6a0 _ZN3per9at_cda6a08C_cda6a08f_cda6a0Ev
// family 0x0cda720 _ZN3per9at_cda7208f_cda720EPNS0_10C_cda720_0EPNS0_10C_cda720_1Ej
// family 0x0cda950 _ZN3per9at_cda9508f_cda950EPNS0_10C_cda950_0Ejjj
// family 0x0cdaac0 _ZN3per9at_cdaac08f_cdaac0EmPNS0_10C_cdaac0_1E
// family 0x0cdac40 _ZN3per9at_cdac408C_cdac408f_cdac40Ev
// family 0x0cdaf60 _ZN3per9at_cdaf608f_cdaf60EPNS0_10C_cdaf60_3Ejj
// family 0x0cdb060 _ZN3per9at_cdb0608C_cdb0608f_cdb060EPNS0_10C_cdb060_1EPNS0_10C_cdb060_2E
// family 0x0cdb160 _ZN3per9at_cdb1608C_cdb1608f_cdb160Ev
// family 0x0cdb2a0 _ZN3per9at_cdb2a08C_cdb2a08f_cdb2a0EPNS0_10C_cdb2a0_1EPNS0_10C_cdb2a0_2E
// family 0x0cdb530 _ZN3per9at_cdb5308C_cdb5308f_cdb530Ev
// family 0x0cdb5e0 _ZN3per9at_cdb5e08C_cdb5e08f_cdb5e0Ev
// family 0x0cdb720 _ZN3per9at_cdb7208C_cdb7208f_cdb720EPNS0_10C_cdb720_1EPNS0_10C_cdb720_2E
// family 0x0cdb7e0 _ZN3per9at_cdb7e08C_cdb7e08f_cdb7e0EPNS0_10C_cdb7e0_1EPNS0_10C_cdb7e0_2E
// family 0x0cdb810 _ZN3per9at_cdb8108f_cdb810EPNS0_10C_cdb810_0Ejjj
// family 0x0cdb880 _ZN3per9at_cdb8808f_cdb880EPNS0_10C_cdb880_2E
// family 0x0cdb920 _ZN3per9at_cdb9208f_cdb920EPNS0_10C_cdb920_3Em
// family 0x0cdba80 _ZN3per9at_cdba808f_cdba80EPNS0_10C_cdba80_2Ej
// family 0x0cdbb60 _ZN3per9at_cdbb608f_cdbb60EPvPNS0_10C_cdbb60_0E
// family 0x0cdbb70 _ZN3per9at_cdbb708C_cdbb708f_cdbb70Ev
// family 0x0cdbcc0 _ZN3per9at_cdbcc08C_cdbcc08f_cdbcc0EPNS0_10C_cdbcc0_4EPNS0_10C_cdbcc0_5E
// family 0x0cdbe70 _ZN3per9at_cdbe708f_cdbe70EPNS0_10C_cdbe70_2E
// family 0x0cdbfa0 _ZN3per9at_cdbfa08C_cdbfa08f_cdbfa0Ev
// family 0x0cdc7e0 _ZN3per9at_cdc7e08C_cdc7e08f_cdc7e0Ev
// family 0x0cdcc10 _ZN3per9at_cdcc108f_cdcc10Emm
// family 0x0cdcfc0 _ZN3per9at_cdcfc08f_cdcfc0EPvPNS0_10C_cdcfc0_2E
// family 0x0cdd060 _ZN3per9at_cdd0608f_cdd060EPvPNS0_10C_cdd060_1E
// family 0x0cdd470 _ZN3per9at_cdd4708f_cdd470EPNS0_10C_cdd470_2E
// family 0x0cdd5a0 _ZN3per9at_cdd5a08C_cdd5a08f_cdd5a0Ev
// family 0x0cdd620 _ZN3per9at_cdd6208C_cdd6208f_cdd620EDv4_f
// family 0x0cdd690 _ZN3per9at_cdd6908C_cdd6908f_cdd690Eff
// family 0x0cdddd0 _ZN3per9at_cdddd08C_cdddd08f_cdddd0EjPvPNS0_10C_cdddd0_3E
// family 0x0cde690 _ZN3per9at_cde6908f_cde690EPNS0_10C_cde690_2E
// family 0x0cde7c0 _ZN3per9at_cde7c08C_cde7c08f_cde7c0Ev
// family 0x0cde830 _ZN3per9at_cde8308C_cde8308f_cde830Ev
// family 0x0cdf1c0 _ZN3per9at_cdf1c08C_cdf1c08f_cdf1c0Ev
