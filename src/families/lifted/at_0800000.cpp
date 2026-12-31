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
#include "actor/single.h"
#define IMPORT __attribute__((visibility("default")))
namespace std { inline namespace __1 {
struct IMPORT recursive_mutex { void unlock() noexcept; ~recursive_mutex(); };
}}

namespace per {
namespace at_800420 {
struct C_800420;
struct C_800420_1;
struct C_800420_2;
struct C_800420_4;
struct C_800420_3;
struct C_800420 {
    void f_800420();
    unsigned m0;
};
struct C_800420_1 {
    void sub_001b730(void*) noexcept;
    C_800420_3* m0;
    Owner* m8;
};
struct C_800420_2 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_800420_4 {
    void sub_0866bc0(unsigned) noexcept;
};
struct C_800420_3 {
    char _0[0x3d0];
    C_800420_4 m3d0;
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_800420::f_800420() {
    C_800420_1 fr0;
    fr0.sub_001b730(((C_800420_2*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    C_800420_3* x8_3 = fr0.m0;
    if (x8_3) {
        x8_3->m3d0.sub_0866bc0(m0);
    }
    Owner* x19_2 = fr0.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8005c0 {
struct C_8005c0;
struct C_8005c0_1;
struct C_8005c0_2;
struct C_8005c0_3;
struct C_8005c0_4;
struct C_8005c0 {
    void f_8005c0();
    unsigned m0;
};
struct C_8005c0_1 {
    char _0[0x210];
    C_8005c0_4* m210;
    void* m218;
};
struct C_8005c0_2 {
    void sub_001b730(void*);
    C_8005c0_1* m0;
    Owner* m8;
};
struct C_8005c0_3 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_8005c0_4 {
    void sub_0866d90(void*, unsigned, unsigned);
};
void sub_0007370();
void sub_001bcf0();
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_8005c0::f_8005c0() {
    Owner* x19_2;
    C_8005c0_1* x8_2;
    C_8005c0_2 fr10;
    fr10.sub_001b730(((C_8005c0_3*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_2 = fr10.m0;
    if (x8_2) {
        {
        auto c11_ = [&]() INLINE {
            Owner* x20_2e = fr10.m8;
            if (x20_2e) {
                x20_2e->__release_shared();
            }
        };
        Guard<decltype(c11_)> c11{c11_, true};
        x8_2->m210->sub_0866d90(x8_2->m218, m0, 1);
        c11.on = false;
        }
    }
    x19_2 = fr10.m8;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_800710 {
struct C_800710;
struct C_800710_1;
struct C_800710_2;
struct C_800710_3;
struct C_800710_4;
struct C_800710_5;
struct C_800710_6;
struct C_800710_7;
struct C_800710 {
    void f_800710(C_800710_7* x1);
    void* m0;
    void* m8;
};
struct C_800710_1 {
    virtual bool v0(void*);
    void sub_08f1750(void*);
};
struct C_800710_2 {
    char _0[0x208];
    C_800710_1* m208;
};
struct C_800710_3 {
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_800710_4 {
    void* m0;
};
struct C_800710_5 {
    void sub_001b730(void*);
    C_800710_2* m0;
    Owner* m8;
};
struct C_800710_6 {
    char _0[0x4a8];
    void* m4a8;
};
struct C_800710_7 {
    void* m0;
};
void sub_0007370();
void sub_001bcf0();
void sub_08008b0();
extern C_800710_2 data_16d3d0e;
extern char data_1cb22a8;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void C_800710::f_800710(C_800710_7* x1) {
    bool x0_4;
    C_800710_1* x20_2;
    Owner* x20_3;
    C_800710_2* x8_4;
    C_800710_3 fr20;
    C_800710_4 fr18;
    C_800710_5 fr8;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16d3d0e;
    fr8.m8 = (Owner*)13;
    {
    auto c15_ = [&]() INLINE {
    };
    Guard<decltype(c15_)> c15{c15_, true};
    fr20.sub_109fc50(&fr18, &fr8);
    c15.on = false;
    }
    fr8.sub_001b730(((C_800710_6*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0))->m4a8);
    x8_4 = fr8.m0;
    if (x8_4) {
        x20_2 = x8_4->m208;
        sub_08008b0();
        if (x20_2) {
            auto cw_ = [&]() INLINE {
                Owner* x20_4e = fr8.m8;
                if (x20_4e) {
                    x20_4e->__release_shared();
                }
            };
            Guard<decltype(cw_)> cw{cw_, false};
            cw.on = true;
            x0_4 = x20_2->v0(&data_1cb22a8);
            cw.on = false;
            if (x0_4) {
                cw.on = true;
                x20_2->sub_08f1750(&fr20);
                cw.on = false;
            }
        }
    }
    x20_3 = fr8.m8;
    m0 = nullptr;
    m8 = nullptr;
    if (x20_3) {
        x20_3->__release_shared();
    }
}
}

namespace at_8009a0 {
struct C_8009a0_0;
struct C_8009a0_1;
struct C_8009a0_2;
struct C_8009a0_0 {
    char _0[0x518];
    C_8009a0_1* m518;
    Owner* m520;
};
struct C_8009a0_1 {
    char _0[0x548];
    unsigned m548;
};
struct C_8009a0_2 {
    unsigned m0;
};
void sub_0007370();
void sub_001bcf0();
extern C_8009a0_2 data_1cb22c0;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_8009a0() {
    unsigned x8_1 = data_1cb22c0.m0;
    if ((int)x8_1 <= 0) {
        C_8009a0_0* x19_1 = (C_8009a0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_8009a0_1* x8_4 = x19_1->m518;
        Owner* x19_2 = x19_1->m520;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x8_4) {
            x8_4->m548 = x8_4->m548 & 0xfffffffe;
        }
        data_1cb22c0.m0 = 1;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        data_1cb22c0.m0 = x8_1 + 1;
    }
}
}

namespace at_800ac0 {
struct C_800ac0_0;
struct C_800ac0_1;
struct C_800ac0_2;
struct C_800ac0_0 {
    char _0[0x518];
    C_800ac0_1* m518;
    Owner* m520;
};
struct C_800ac0_1 {
    char _0[0x548];
    unsigned m548;
};
struct C_800ac0_2 {
    unsigned m0;
};
void sub_0007370();
void sub_001bcf0();
extern C_800ac0_2 data_1cb22c0;
extern std::unique_ptr<Single<1728>, void (*)(Single<1728>*)> data_1c97188;
void f_800ac0() {
    if ((int)data_1cb22c0.m0 >= 1) {
        C_800ac0_0* x19_1 = (C_800ac0_0*)single<1728>(&data_1c97188, (void*)sub_0007370, (void*)sub_001bcf0);
        C_800ac0_1* x8_3 = x19_1->m518;
        Owner* x19_2 = x19_1->m520;
        if (x19_2) {
            x19_2->__add_shared();
        }
        if (x8_3) {
            x8_3->m548 = x8_3->m548 | 1;
        }
        data_1cb22c0.m0 = 0;
        if (x19_2) {
            x19_2->__release_shared();
        }
    } else {
        data_1cb22c0.m0 = 0;
    }
}
}

namespace at_800cc0 {
struct C_800cc0;
struct C_800cc0_1;
struct C_800cc0_2;
struct C_800cc0_3;
struct C_800cc0_4;
struct C_800cc0_5;
struct C_800cc0_6;
struct C_800cc0 {
    void f_800cc0(C_800cc0_6* x1);
    void* m0;
    void* m8;
};
struct C_800cc0_1 {
    char _0[0xa0];
    unsigned ma0;
};
struct C_800cc0_2 {
    unsigned sub_109f860(void*);
    C_800cc0_4* m0;
};
struct C_800cc0_3 {
    void sub_108c140(void*);
    C_800cc0_5* m0;
    Owner* m8;
};
struct C_800cc0_4 {
    char _0[0x28];
    void* m28;
};
struct C_800cc0_5 {
    char _0[0x1c0];
    C_800cc0_1* m1c0;
};
struct C_800cc0_6 {
    C_800cc0_4* m0;
};
extern C_800cc0_5 data_16b8520;
void C_800cc0::f_800cc0(C_800cc0_6* x1) {
    unsigned x0_2;
    Owner* x21_2;
    C_800cc0_1* x22_1;
    C_800cc0_2 fr18;
    C_800cc0_3 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16b8520;
    fr8.m8 = (Owner*)5;
    cw.on = true;
    x0_2 = fr18.sub_109f860(&fr8);
    cw.on = false;
    fr8.sub_108c140(x1->m0->m28);
    x21_2 = fr8.m8;
    x22_1 = fr8.m0->m1c0;
    if (x21_2) {
        x21_2->__release_shared();
    }
    x22_1->ma0 = x0_2;
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_801060 {
struct C_801060;
struct C_801060_1;
struct C_801060_2;
struct C_801060 {
    void sub_0fbbe50(void*, void*);
    void f_801060(void* x1);
};
struct C_801060_1 {
    void sub_014a710(void*, void*);
    char _0[0x108];
    unsigned long m108;
};
struct C_801060_2 {
    void* m0;
    unsigned long m8;
};
void sub_0fb9660();
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern char data_16d704f;
extern Single<1208>* data_1cc6db8;
void C_801060::f_801060(void* x1) {
    C_801060_1 fr20;
    C_801060_2 fr10;
    fr20.m108 = 0;
    (unsigned long)__builtin_memset(&fr20, 0, 260);
    fr10.m0 = &data_16d704f;
    fr10.m8 = 19;
    fr20.sub_014a710(&fr10, x1);
    void* x8_4 = (void*)lone<1208>(data_1cc6db8, (void*)sub_0fb9660);
    unsigned long x9_1 = fr20.m108;
    fr10.m0 = &fr20;
    fr10.m8 = x9_1;
    sub_0fbbe50(x8_4, &fr10);
}
}

namespace at_8012b0 {
struct C_8012b0_4;
struct C_8012b0;
struct C_8012b0_1;
struct C_8012b0_2;
struct C_8012b0_3;
struct C_8012b0_4 {
};
struct C_8012b0 {
    void f_8012b0(C_8012b0_2* x1, C_8012b0_3* x2);
    void* m0;
    void* m8;
    Owner* m10;
    char _18[0x8];
    C_8012b0_4 m20;
    char _21[0x1f];
    void* m40;
    char _48[0x8];
    unsigned char m50;
    char _51[0x7];
    void* m58;
    void* m60;
};
struct C_8012b0_1 {
    virtual void v0();
    virtual void v1();
    virtual void* v2(void*, void*);
    virtual void v3(void*, void*);
};
struct C_8012b0_2 {
    void* m0;
    Owner* m8;
};
struct C_8012b0_3 {
    char _0[0x20];
    C_8012b0_1* m20;
};
extern char data_1bbd770;
void C_8012b0::f_8012b0(C_8012b0_2* x1, C_8012b0_3* x2) {
    C_8012b0_1* x0_1;
    C_8012b0_1* x0_2;
    void* x0_3;
    Owner* x8_5;
    m0 = &data_1bbd770;
    m58 = ((char*)&data_1bbd770 + 112);
    m60 = ((char*)&data_1bbd770 + 184);
    m8 = x1->m0;
    x8_5 = x1->m8;
    m10 = x8_5;
    if (x8_5) {
        x8_5->__add_shared();
    }
    x0_1 = x2->m20;
    auto cw_ = [&]() INLINE {
        Owner* x19_2e = m10;
        if (x19_2e) {
            x19_2e->__release_shared();
        }
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x0_1) {
        if ((void*)x2 == (void*)x0_1) {
            m40 = &m20;
            x0_2 = x2->m20;
            cw.on = true;
            x0_2->v3(&m20, x2);
            cw.on = false;
        } else {
            cw.on = true;
            x0_3 = x0_1->v2(x1, x2);
            cw.on = false;
            m40 = x0_3;
        }
    } else {
        m40 = nullptr;
    }
    m50 = 0;
}
}

namespace at_801430 {
struct C_801430;
struct C_801430_1;
struct C_801430 {
    Ret f_801430();
    char _0[0x8];
    C_801430_1* m8;
};
struct C_801430_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Ret v4();
};
Ret C_801430::f_801430() {
    return m8->v4();
}
}

namespace at_801550 {
struct C_801550_2;
struct C_801550;
struct C_801550_1;
struct C_801550_2 {
};
struct C_801550 {
    void f_801550();
    void* m0;
    char _8[0x8];
    Owner* m10;
    char _18[0x8];
    C_801550_2 m20;
    char _21[0x1f];
    C_801550_1* m40;
    char _48[0x10];
    void* m58;
    void* m60;
};
struct C_801550_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern char data_1bbd770;
void C_801550::f_801550() {
    m0 = &data_1bbd770;
    m58 = ((char*)&data_1bbd770 + 112);
    m60 = ((char*)&data_1bbd770 + 184);
    void* x8_4 = &m20;
    C_801550_1* x0_1p = m40;
    if ((void*)x8_4 == (void*)x0_1p) {
        x0_1p->v4();
    } else {
        if (x0_1p) {
            x0_1p->v5();
        }
    }
    Owner* x19_2 = m10;
    if (x19_2) {
        x19_2->__release_shared();
    }
}
}

namespace at_8023e0 {
struct C_8023e0_3;
struct C_8023e0;
struct C_8023e0_1;
struct C_8023e0_2;
struct C_8023e0_3 {
};
struct C_8023e0 {
    C_8023e0_1 f_8023e0();
    char _0[0x8];
    C_8023e0_3 m8;
    char _9[0x1f];
    float m28;
};
struct C_8023e0_1 {
    void sub_0802420(void*, void*, float, float);
    C_8023e0_1() {}
    C_8023e0_1(const C_8023e0_1&);
};
struct C_8023e0_2 {
    void* m0;
    void* m8;
};
C_8023e0_1 C_8023e0::f_8023e0() {
    C_8023e0_1 result;
    C_8023e0_2 fr0;
    float s0_1 = m28;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    result.sub_0802420(&m8, &fr0, s0_1, 1.0f);
    return result;
}
}

namespace at_803340 {
struct C_803340;
struct C_803340_1;
struct C_803340 {
    void sub_0803cb0(void*, void*);
    void f_803340(C_803340_1* x1) noexcept;
};
struct C_803340_1 {
    void* m0;
    char _8[0x28];
    void* m30;
};
void C_803340::f_803340(C_803340_1* x1) noexcept {
    void* x2_1 = x1->m0;
    sub_0803cb0(x1->m30, x2_1);
}
}

namespace at_8036d0 {
struct C_8036d0;
struct C_8036d0_1;
struct C_8036d0_2;
struct C_8036d0 {
    void f_8036d0(void* x1);
    C_8036d0_2* m0;
    void* m8;
};
struct C_8036d0_1 {
    void sub_0803720(void*);
    C_8036d0_2* m0;
    void* m8;
};
struct C_8036d0_2 {
    void* m0;
};
void C_8036d0::f_8036d0(void* x1) {
    C_8036d0_1 fr0;
    fr0.sub_0803720(x1);
    C_8036d0_2* x8_1 = fr0.m0;
    if (x8_1) {
        x8_1 = (C_8036d0_2*)((char*)x8_1 + *(unsigned long*)((char*)x8_1->m0 - 72));
    }
    void* x9_3 = fr0.m8;
    m0 = x8_1;
    m8 = x9_3;
}
}

namespace at_803720 {
struct C_803720;
struct C_803720_1;
struct C_803720_2;
struct C_803720 {
    void sub_10a5340(void*, void*, void*);
    void f_803720(C_803720_2* x1);
};
struct C_803720_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_803720_2 {
    void* m0;
    char _8[0x8];
    void* m10;
};
void C_803720::f_803720(C_803720_2* x1) {
    void* x2_1;
    C_803720_1 fr0;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    x2_1 = x1->m10;
    fr0.m10 = nullptr;
    fr0.m18 = nullptr;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    cw.on = true;
    sub_10a5340(x1->m0, x2_1, &fr0);
    cw.on = false;
}
}

namespace at_803cb0 {
struct C_803cb0_0;
struct C_803cb0_1;
struct C_803cb0_0 {
    void* m0;
};
struct C_803cb0_1 {
    void* m0;
};
C_803cb0_1* lib___cxa_allocate_exception(unsigned) __asm__("__cxa_allocate_exception");
[[noreturn]] void lib___cxa_throw(unsigned, void*, void*) __asm__("__cxa_throw");
void lib_placedv_6(void*, void*, void*, void*) __asm__("placedv:6");
extern __attribute__((visibility("default"))) char lib__ZNSt9exceptionD2Ev __asm__("_ZNSt9exceptionD2Ev");
extern char data_1b50240;
extern char data_1b50260;
void f_803cb0(void* x0, void* x1, void* x2) {
    C_803cb0_0 fr8;
    fr8.m0 = x2;
    if (x1) {
        put<6, unsigned long, unsigned long>(x0, x1, (unsigned long)&fr8, (unsigned long)x2);
        return;
    }
    C_803cb0_1* x0_3 = lib___cxa_allocate_exception(8);
    x0_3->m0 = &data_1b50240;
    lib___cxa_throw((unsigned)(unsigned long)x0_3, &data_1b50260, &lib__ZNSt9exceptionD2Ev);
}
}

namespace at_804430 {
struct C_804430;
struct C_804430_1;
struct C_804430_2;
struct C_804430 {
    void f_804430(C_804430_2* x1);
    char _0[0x20];
    C_804430_1* m20;
};
struct C_804430_1 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    unsigned m38;
};
struct C_804430_2 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    unsigned m30;
};
extern char data_1bbda98;
void C_804430::f_804430(C_804430_2* x1) {
    m20 = nullptr;
    C_804430_1* x0_2 = (C_804430_1*)::operator new(64);
    x0_2->m0 = &data_1bbda98;
    x0_2->m8 = x1->m0;
    x0_2->m10 = x1->m8;
    x1->m0 = nullptr;
    x1->m8 = nullptr;
    x0_2->m18 = x1->m10;
    x0_2->m20 = x1->m18;
    x1->m10 = nullptr;
    x1->m18 = nullptr;
    x0_2->m28 = x1->m20;
    x0_2->m30 = x1->m28;
    x0_2->m38 = x1->m30;
    m20 = x0_2;
}
}

namespace at_804870 {
struct C_804870_2;
struct C_804870_3;
struct C_804870;
struct C_804870_1;
struct C_804870_2 {
};
struct C_804870_3 {
};
struct C_804870 {
    C_804870_1 f_804870();
    char _0[0x8];
    C_804870_2 m8;
    char _9[0x1f];
    C_804870_3 m28;
    char _29[0xf];
    float m38;
};
struct C_804870_1 {
    void sub_0802420(void*, void*, float, float);
    C_804870_1() {}
    C_804870_1(const C_804870_1&);
};
C_804870_1 C_804870::f_804870() {
    C_804870_1 result;
    result.sub_0802420(&m8, &m28, 1.0f, m38);
    return result;
}
}

namespace at_8067c0 {
struct C_8067c0;
struct C_8067c0_1;
struct C_8067c0_2;
struct C_8067c0 {
    void f_8067c0();
    char _0[0x8];
    C_8067c0_2* m8;
};
struct C_8067c0_1 {
    void sub_10e99e0(unsigned, unsigned);
};
struct C_8067c0_2 {
    char _0[0x8];
    C_8067c0_1* m8;
};
void C_8067c0::f_8067c0() {
    C_8067c0_1* x0_1 = m8->m8;
    if (x0_1) {
        x0_1->sub_10e99e0(1, 0);
        return;
    }
}
}

namespace at_806da0 {
struct C_806da0_0;
struct C_806da0_1;
struct C_806da0_2;
struct C_806da0_0 {
    void* m0;
    void* m8;
};
struct C_806da0_1 {
    void sub_009d3b0();
};
struct C_806da0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00a7040();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_806da0_1 data_1ca1d70;
extern C_806da0_2 data_1cab240;
void f_806da0(C_806da0_0* __restrict x0) {
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_00a7040();
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_806e40 {
struct C_806e40;
struct C_806e40_1;
struct C_806e40_4;
struct C_806e40_2;
struct C_806e40_3;
struct C_806e40 {
    void f_806e40();
    void* m0;
    void* m8;
};
struct C_806e40_1 {
    void* m0;
    void* m8;
};
struct C_806e40_4 {
};
struct C_806e40_2 {
    void sub_009d3b0();
    void sub_009f980(void*, unsigned, float);
    char _0[0x9298];
    C_806e40_4 m9298;
    char _9299[0x3f];
    void* m92d8;
};
struct C_806e40_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_1b50000;
extern C_806e40_2 data_1ca1d70;
extern C_806e40_3 data_1cab240;
void C_806e40::f_806e40() {
    void* x8_5;
    C_806e40_1 fr0;
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c5_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c5_)> c5{c5_, true};
        data_1ca1d70.sub_009d3b0();
        c5.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    x8_5 = data_1ca1d70.m92d8;
    fr0.m0 = &data_1ca1d70.m9298;
    fr0.m8 = x8_5;
    data_1ca1d70.sub_009f980(&fr0, 0, 1.0f);
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_807050 {
struct C_807050_0;
struct C_807050_1;
struct C_807050_2;
struct C_807050_0 {
    void* m0;
    void* m8;
};
struct C_807050_1 {
    void sub_009d3b0();
};
struct C_807050_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void sub_00a6510();
void sub_00a6610();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_807050_1 data_1ca1d70;
extern C_807050_2 data_1cab240;
void f_807050(C_807050_0* __restrict x0) {
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    sub_00a6510();
    sub_00a6610();
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_8078e0 {
struct C_8078e0;
struct C_8078e0_1;
struct C_8078e0_2;
struct C_8078e0_3;
struct C_8078e0 {
    unsigned long sub_009c3c0();
    unsigned long f_8078e0();
    char _0[0x10];
    int m10;
    char _14[0x4];
    C_8078e0_3* m18;
};
struct C_8078e0_1 {
    void sub_009d3b0();
};
struct C_8078e0_2 {
    unsigned char m0;
};
struct C_8078e0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_1b50000;
extern C_8078e0_1 data_1ca1d70;
extern C_8078e0_2 data_1cab240;
unsigned long C_8078e0::f_8078e0() {
    unsigned long t1;
    unsigned long x0_1;
    auto cw_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab240);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (m18->m0 != 0) {
        x0_1 = 1;
    } else {
        if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
            cw.on = true;
            data_1ca1d70.sub_009d3b0();
            cw.on = false;
            sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
            __cxa_guard_release(&data_1cab240);
        }
        t1 = sub_009c3c0();
        x0_1 = (long)t1 > (long)m10;
    }
    return x0_1;
}
}

namespace at_808830 {
struct C_808830_4;
struct C_808830;
struct C_808830_1;
struct C_808830_2;
struct C_808830_3;
struct C_808830_4 {
};
struct C_808830 {
    void f_808830(C_808830_3* x1) noexcept;
    char _0[0x8];
    C_808830_4 m8;
    char _9[0x1f];
    unsigned long m28;
};
struct C_808830_1 {
    void* m0;
};
struct C_808830_2 {
    void* m0;
};
struct C_808830_3 {
    void* m0;
    C_808830_1 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_808830_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1bbdd68;
void C_808830::f_808830(C_808830_3* x1) noexcept {
    C_808830_1* x0_2;
    C_808830_2* x0_4;
    unsigned long x2_1;
    x1->m0 = &data_1bbdd68;
    x0_2 = &x1->m8;
    x0_2->m0 = nullptr;
    x1->m10 = nullptr;
    x1->m28 = 0;
    x1->m20 = nullptr;
    x1->m18 = nullptr;
    x2_1 = m28;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x1->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_2, &m8, x2_1);
        x0_2 = (C_808830_1*)((unsigned long)((char*)x1 + x1->m28) + 8);
    }
    *(unsigned char*)x0_2 = 0;
}
}

namespace at_808ac0 {
struct C_808ac0_4;
struct C_808ac0;
struct C_808ac0_1;
struct C_808ac0_2;
struct C_808ac0_3;
struct C_808ac0_4 {
};
struct C_808ac0 {
    void f_808ac0(C_808ac0_3* x1) noexcept;
    char _0[0x8];
    C_808ac0_4 m8;
    char _9[0x1f];
    unsigned long m28;
};
struct C_808ac0_1 {
    void* m0;
};
struct C_808ac0_2 {
    void* m0;
};
struct C_808ac0_3 {
    void* m0;
    C_808ac0_1 m8;
    void* m10;
    void* m18;
    void* m20;
    unsigned long m28;
};
void lib__ZNSt11logic_errorC2EPKc(unsigned, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memcpy(void*, void*, unsigned long) __asm__("__builtin_memcpy");
C_808ac0_2* lib___cxa_allocate_exception(unsigned) noexcept __asm__("__cxa_allocate_exception");
void lib___cxa_free_exception(void*) noexcept __asm__("__cxa_free_exception");
[[noreturn]] void* lib___cxa_throw(void*, void*, void*) __asm__("__cxa_throw");
extern __attribute__((visibility("default"))) char lib__ZNSt12length_errorD1Ev __asm__("_ZNSt12length_errorD1Ev");
extern __attribute__((visibility("default"))) char lib__ZTVSt12length_error __asm__("_ZTVSt12length_error");
extern char data_16e564e;
extern char data_1b50070;
extern char data_1bbddb0;
void C_808ac0::f_808ac0(C_808ac0_3* x1) noexcept {
    C_808ac0_1* x0_2;
    C_808ac0_2* x0_4;
    unsigned long x2_1;
    x1->m0 = &data_1bbddb0;
    x0_2 = &x1->m8;
    x0_2->m0 = nullptr;
    x1->m10 = nullptr;
    x1->m28 = 0;
    x1->m20 = nullptr;
    x1->m18 = nullptr;
    x2_1 = m28;
    auto cw_ = [&]() INLINE {
        lib___cxa_free_exception(x0_4);
    };
    Guard<decltype(cw_)> cw{cw_, false};
    if (x2_1 >= 32) {
        x0_4 = lib___cxa_allocate_exception(16);
        cw.on = true;
        lib__ZNSt11logic_errorC2EPKc((unsigned)(unsigned long)x0_4, &data_16e564e);
        cw.on = false;
        x0_4->m0 = ((char*)&lib__ZTVSt12length_error + 16);
        lib___cxa_throw(x0_4, &data_1b50070, &lib__ZNSt12length_errorD1Ev);
    }
    x1->m28 = x2_1;
    if (x2_1 != 0) {
        (unsigned long)__builtin_memcpy(x0_2, &m8, x2_1);
        x0_2 = (C_808ac0_1*)((unsigned long)((char*)x1 + x1->m28) + 8);
    }
    *(unsigned char*)x0_2 = 0;
}
}

namespace at_808ed0 {
struct C_808ed0;
struct C_808ed0_1;
struct C_808ed0_2;
struct C_808ed0_3;
struct C_808ed0_4;
struct C_808ed0_5;
struct C_808ed0_6;
struct C_808ed0_7;
struct C_808ed0 {
    void f_808ed0(C_808ed0_5* x1);
    void* m0;
    void* m8;
};
struct C_808ed0_1 {
    void sub_00a6180(void*);
    void sub_109fc50(void*, void*);
    char _0[0x10];
};
struct C_808ed0_2 {
    void sub_109fc50(void*, void*);
    void* m0;
    unsigned long m8;
};
struct C_808ed0_3 {
    void* m0;
};
struct C_808ed0_4 {
    void* m0;
    unsigned long m8;
};
struct C_808ed0_5 {
    void* m0;
};
struct C_808ed0_6 {
    void sub_009d3b0();
};
struct C_808ed0_7 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
extern char data_16c7c69;
extern char data_16c7c6f;
extern char data_1b50000;
extern C_808ed0_6 data_1ca1d70;
extern C_808ed0_7 data_1cab240;
void C_808ed0::f_808ed0(C_808ed0_5* x1) {
    C_808ed0_1 fr30;
    C_808ed0_2 fr20;
    C_808ed0_3 fr18;
    C_808ed0_4 fr8;
    auto cw_ = [&]() INLINE {
    };
    Guard<decltype(cw_)> cw{cw_, false};
    fr8.m0 = x1->m0;
    fr20.m0 = &data_16c7c69;
    fr20.m8 = 5;
    cw.on = true;
    fr30.sub_109fc50(&fr8, &fr20);
    cw.on = false;
    fr18.m0 = x1->m0;
    fr8.m0 = &data_16c7c6f;
    fr8.m8 = 10;
    {
    auto c23_ = [&]() INLINE {
    };
    Guard<decltype(c23_)> c23{c23_, true};
    fr20.sub_109fc50(&fr18, &fr8);
    c23.on = false;
    }
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        {
        auto c24_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(c24_)> c24{c24_, true};
        data_1ca1d70.sub_009d3b0();
        c24.on = false;
        }
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    fr30.sub_00a6180(&fr20);
    m0 = nullptr;
    m8 = nullptr;
}
}

namespace at_809110 {
struct C_809110_0;
struct C_809110_1;
struct C_809110_2;
struct C_809110_3;
struct C_809110_0 {
    void* m0;
    void* m8;
};
struct C_809110_1 {
    void sub_009d3b0();
};
struct C_809110_2 {
    void sub_009c9e0(unsigned);
};
struct C_809110_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_809110_1 data_1ca1d70;
extern C_809110_2 data_1ca1db0;
extern C_809110_3 data_1cab240;
void f_809110(C_809110_0* __restrict x0) {
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    data_1ca1db0.sub_009c9e0(6);
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_8091b0 {
struct C_8091b0_0;
struct C_8091b0_1;
struct C_8091b0_2;
struct C_8091b0_3;
struct C_8091b0_0 {
    void* m0;
    void* m8;
};
struct C_8091b0_1 {
    void sub_009d3b0();
};
struct C_8091b0_2 {
    void sub_009ca60(unsigned);
};
struct C_8091b0_3 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_009d220();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_8091b0_1 data_1ca1d70;
extern C_8091b0_2 data_1ca1db0;
extern C_8091b0_3 data_1cab240;
void f_8091b0(C_8091b0_0* __restrict x0) {
    if (!((unsigned long)__atomic_load_n(&data_1cab240.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab240) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cab240);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1ca1d70.sub_009d3b0();
        cw.on = false;
        sub_00001c0((void*)sub_009d220, &data_1ca1d70, &data_1b50000);
        __cxa_guard_release(&data_1cab240);
    }
    data_1ca1db0.sub_009ca60(0);
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_809760 {
struct C_809760_0;
struct C_809760_1;
struct C_809760_2;
struct C_809760_3;
struct C_809760_4;
struct C_809760_0 {
    void* m0;
    void* m8;
};
struct C_809760_1 {
    void sub_0882780();
};
struct C_809760_2 {
    C_809760_4* m0;
    void* m8;
};
struct C_809760_3 {
    unsigned char m0;
};
struct C_809760_4 {
    void sub_0882da0(void*);
};
void sub_00001c0(void*, void*, void*);
void sub_0882ac0();
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern C_809760_1 data_1cb1a60;
extern __attribute__((aligned(8))) C_809760_2 data_1cb2068;
extern C_809760_3 data_1cb2410;
void f_809760(C_809760_0* __restrict x0) {
    if (!((unsigned long)__atomic_load_n(&data_1cb2410.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cb2410) != 0) {
        auto cw_ = [&]() INLINE {
            __cxa_guard_abort(&data_1cb2410);
        };
        Guard<decltype(cw_)> cw{cw_, false};
        cw.on = true;
        data_1cb1a60.sub_0882780();
        cw.on = false;
        sub_00001c0((void*)sub_0882ac0, &data_1cb1a60, &data_1b50000);
        __cxa_guard_release(&data_1cb2410);
    }
    data_1cb2068.m0->sub_0882da0(data_1cb2068.m8);
    x0->m0 = nullptr;
    x0->m8 = nullptr;
}
}

namespace at_80a380 {
struct C_80a380;
struct C_80a380_3;
struct C_80a380_4;
struct C_80a380_1;
struct C_80a380_2;
struct C_80a380 {
    void f_80a380();
    C_80a380_1* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_80a380_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    void* m78;
    void* m80;
};
struct C_80a380_3 {
};
struct C_80a380_4 {
};
struct C_80a380_1 {
    char _0[0x70];
    C_80a380_3 m70;
    char _71[0x47];
    C_80a380_4 mb8;
};
struct C_80a380_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_80a380_1 data_1bbde90;
void C_80a380::f_80a380() {
    Owner* x20_1 = m68;
    m0 = &data_1bbde90;
    m78 = &data_1bbde90.m70;
    m80 = &data_1bbde90.mb8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    m8 = &data_1b59650;
    m10 = &data_1b59698;
    m18 = nullptr;
}
}

namespace at_80a430 {
struct C_80a430;
struct C_80a430_3;
struct C_80a430_4;
struct C_80a430_1;
struct C_80a430_2;
struct C_80a430 {
    void f_80a430();
    C_80a430_1* m0;
    void* m8;
    char _10[0x18];
    C_80a430_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    void* m78;
    void* m80;
};
struct C_80a430_3 {
};
struct C_80a430_4 {
};
struct C_80a430_1 {
    char _0[0x70];
    C_80a430_3 m70;
    char _71[0x47];
    C_80a430_4 mb8;
};
struct C_80a430_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern C_80a430_1 data_1bbde90;
void C_80a430::f_80a430() {
    Owner* x20_1 = m68;
    m0 = &data_1bbde90;
    m78 = &data_1bbde90.m70;
    m80 = &data_1bbde90.mb8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m8 = &data_1b59608;
    m40.~recursive_mutex();
    m28->sub_00b0b60();
    ::operator delete(this);
}
}

namespace at_80a4f0 {
struct C_80a4f0_1;
struct C_80a4f0;
struct C_80a4f0_2;
struct C_80a4f0_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct C_80a4f0 {
    void f_80a4f0();
    char _0[0x8];
    C_80a4f0_1 m8;
    char _10[0x28];
    unsigned m38;
    char _3c[0x24];
    C_80a4f0_2* m60;
    char _68[0x8];
    unsigned char m70;
};
struct C_80a4f0_2 {
    char _0[0xa0];
    unsigned char ma0;
};
void C_80a4f0::f_80a4f0() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || m60->ma0 == 0 && m70 == 0) {
        return;
    }
    itself(m8).v6();
}
}

namespace at_80a520 {
struct C_80a520 {
    void f_80a520();
    char _0[0x38];
    unsigned m38;
    char _3c[0x34];
    unsigned char m70;
};
void C_80a520::f_80a520() {
    if (__atomic_load_n(&m38, __ATOMIC_ACQUIRE) == 0 || m70 != 0) {
        return;
    }
    m70 = 1;
}
}

namespace at_80a560 {
struct C_80a560_0;
struct C_80a560_1;
struct C_80a560_2;
struct C_80a560_0 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    char _20[0x8];
    C_80a560_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    void* m78;
    void* m80;
};
struct C_80a560_1 {
    void* m0;
};
struct C_80a560_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbde90;
void f_80a560(C_80a560_1* x0) {
    C_80a560_0* x20_1 = (C_80a560_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x19_1 = x20_1->m68;
    x20_1->m0 = &data_1bbde90;
    x20_1->m78 = ((char*)&data_1bbde90 + 112);
    x20_1->m80 = ((char*)&data_1bbde90 + 184);
    if (x19_1) {
        x19_1->__release_shared();
    }
    x20_1->m8 = &data_1b59608;
    x20_1->m40.~recursive_mutex();
    x20_1->m28->sub_00b0b60();
    x20_1->m8 = &data_1b59650;
    x20_1->m10 = &data_1b59698;
    x20_1->m18 = nullptr;
}
}

namespace at_80a610 {
struct C_80a610_0;
struct C_80a610_1;
struct C_80a610_2;
struct C_80a610_0 {
    void* m0;
    void* m8;
    char _10[0x18];
    C_80a610_2* m28;
    char _30[0x10];
    std::__1::recursive_mutex m40;
    char _41[0x27];
    Owner* m68;
    char _70[0x8];
    void* m78;
    void* m80;
};
struct C_80a610_1 {
    void* m0;
};
struct C_80a610_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1bbde90;
void f_80a610(C_80a610_1* x0) {
    C_80a610_0* x19_1 = (C_80a610_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 24));
    Owner* x20_1 = x19_1->m68;
    x19_1->m0 = &data_1bbde90;
    x19_1->m78 = ((char*)&data_1bbde90 + 112);
    x19_1->m80 = ((char*)&data_1bbde90 + 184);
    if (x20_1) {
        x20_1->__release_shared();
    }
    x19_1->m8 = &data_1b59608;
    x19_1->m40.~recursive_mutex();
    x19_1->m28->sub_00b0b60();
    ::operator delete(x19_1);
}
}

namespace at_80a6b0 {
struct C_80a6b0_0;
struct C_80a6b0_1;
struct C_80a6b0_0 {
    char _0[0x38];
    unsigned m38;
    char _3c[0x34];
    unsigned char m70;
};
struct C_80a6b0_1 {
    void* m0;
};
void f_80a6b0(C_80a6b0_1* x0) {
    C_80a6b0_0* x8_3 = (C_80a6b0_0*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 32));
    if (__atomic_load_n(&x8_3->m38, __ATOMIC_ACQUIRE) == 0 || x8_3->m70 != 0) {
        return;
    }
    x8_3->m70 = 1;
}
}

namespace at_80a6e0 {
struct C_80a6e0_0 {
    void* m0;
};
unsigned long f_80a6e0(C_80a6e0_0* x0) {
    return (unsigned long)*(unsigned char*)((char*)((char*)x0 + *(unsigned long*)((char*)x0->m0 - 40)) + 112);
}
}

namespace at_80a700 {
struct C_80a700;
struct C_80a700_1;
struct C_80a700 {
    void f_80a700();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_80a700_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    void* m90;
    void* m98;
};
struct C_80a700_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbde18;
extern char data_1bbde90;
void C_80a700::f_80a700() {
    Owner* x20_1 = m80;
    m0 = &data_1bbde18;
    m18 = &data_1bbde90;
    m90 = ((char*)&data_1bbde90 + 112);
    m98 = ((char*)&data_1bbde90 + 184);
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
}
}

namespace at_80a7c0 {
struct C_80a7c0;
struct C_80a7c0_1;
struct C_80a7c0 {
    void f_80a7c0();
    void* m0;
    char _8[0x10];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_80a7c0_1* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    void* m90;
    void* m98;
};
struct C_80a7c0_1 {
    void sub_00b0b60();
};
void lib__ZNSt3__119__shared_weak_countD2Ev(void*) __asm__("_ZNSt3__119__shared_weak_countD2Ev");
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern char data_1bbde18;
extern char data_1bbde90;
void C_80a7c0::f_80a7c0() {
    Owner* x20_1 = m80;
    m0 = &data_1bbde18;
    m18 = &data_1bbde90;
    m90 = ((char*)&data_1bbde90 + 112);
    m98 = ((char*)&data_1bbde90 + 184);
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
    lib__ZNSt3__119__shared_weak_countD2Ev(this);
    ::operator delete(this);
}
}

namespace at_80a880 {
struct C_80a880;
struct C_80a880_3;
struct C_80a880_4;
struct C_80a880_1;
struct C_80a880_2;
struct C_80a880 {
    void f_80a880();
    char _0[0x18];
    C_80a880_1* m18;
    void* m20;
    void* m28;
    void* m30;
    char _38[0x8];
    C_80a880_2* m40;
    char _48[0x10];
    std::__1::recursive_mutex m58;
    char _59[0x27];
    Owner* m80;
    char _88[0x8];
    void* m90;
    void* m98;
};
struct C_80a880_3 {
};
struct C_80a880_4 {
};
struct C_80a880_1 {
    char _0[0x70];
    C_80a880_3 m70;
    char _71[0x47];
    C_80a880_4 mb8;
};
struct C_80a880_2 {
    void sub_00b0b60();
};
extern char data_1b59608;
extern char data_1b59650;
extern char data_1b59698;
extern C_80a880_1 data_1bbde90;
void C_80a880::f_80a880() {
    Owner* x20_1 = m80;
    m18 = &data_1bbde90;
    m90 = &data_1bbde90.m70;
    m98 = &data_1bbde90.mb8;
    if (x20_1) {
        x20_1->__release_shared();
    }
    m20 = &data_1b59608;
    m58.~recursive_mutex();
    m40->sub_00b0b60();
    m20 = &data_1b59650;
    m28 = &data_1b59698;
    m30 = nullptr;
}
}

namespace at_80bbb0 {
struct C_80bbb0_0;
struct C_80bbb0_1;
struct C_80bbb0_2;
struct C_80bbb0_0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_80bbb0_1 {
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0x7];
    void* m18;
    C_80bbb0_0* m20;
};
struct C_80bbb0_2 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_07e2310(void*, void*, unsigned);
void sub_0eae020();
void sub_0ec04b0();
void sub_0ecc6e0(void*);
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbbf40;
extern char data_1c971c0;
extern C_80bbb0_2 data_1cab1d8;
void f_80bbb0() {
    C_80bbb0_0* x19_1;
    C_80bbb0_0* x19_2;
    C_80bbb0_1 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n10;
    }
L80bbd0:;
    sub_07e2310(&fr8, &data_1c971c0, 0);
    if (!fr8.m18) {
        goto L80bc28;
    }
n2:;
    x19_1 = fr8.m20;
    if (!x19_1) {
        goto L80bc08;
    }
n3:;
    ((Owner*)x19_1)->__add_shared();
L80bc08:;
    {
    auto c11_ = [&]() INLINE {
        if (x19_1) {
            ((Owner*)x19_1)->__release_shared();
        }
        C_80bbb0_0* x20_1e = fr8.m20;
        fr8.m0 = &data_1bbbf40;
        if (x20_1e) {
            ((Owner*)x20_1e)->__release_shared();
        }
        if (fr8.m10 == 0) {
            return;
        }
        fr8.m8->unlock();
    };
    Guard<decltype(c11_)> c11{c11_, true};
    sub_0eae020();
    c11.on = false;
    }
    if (x19_1) {
        goto L80bc98;
    }
L80bc28:;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L80bc74;
    }
L80bc54:;
    if (fr8.m10 == 0) {
        goto L80bc64;
    }
L80bc5c:;
    fr8.m8->unlock();
L80bc64:;
    return;
L80bc74:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L80bc5c;
    }
    goto L80bc64;
L80bc98:;
    ((Owner*)x19_1)->__release_shared();
    goto L80bc28;
n10:;
    {
    auto c12_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c12_)> c12{c12_, true};
    sub_0ecc6e0(&data_1c971c0);
    c12.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L80bbd0;
}
}

namespace at_80c180 {
struct C_80c180;
struct C_80c180_1;
struct C_80c180_2;
struct C_80c180_3;
struct C_80c180_4;
struct C_80c180 {
    void f_80c180();
    void* m0;
    void* m8;
};
struct C_80c180_1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
struct C_80c180_2 {
    void sub_07e2310(void*, unsigned);
    void* m0;
    std::__1::recursive_mutex* m8;
    unsigned char m10;
    char _11[0xf];
    C_80c180_1* m20;
};
struct C_80c180_3 {
    void sub_0ecc6e0();
};
struct C_80c180_4 {
    unsigned char m0;
};
void sub_00001c0(void*, void*, void*);
void sub_0ec04b0();
void* lib___atomic_fetch_sub(void*) __asm__("__atomic_fetch_sub");
void lib___cxa_guard_abort(void*) noexcept __asm__("__cxa_guard_abort");
unsigned lib___cxa_guard_acquire(void*) __asm__("__cxa_guard_acquire");
void lib___cxa_guard_release(void*) __asm__("__cxa_guard_release");
extern char data_1b50000;
extern char data_1bbbf40;
extern C_80c180_3 data_1c971c0;
extern C_80c180_4 data_1cab1d8;
void C_80c180::f_80c180() {
    C_80c180_1* x19_2;
    C_80c180_2 fr8;
    if (!((unsigned long)__atomic_load_n(&data_1cab1d8.m0, __ATOMIC_ACQUIRE) >> 0 & 1) && __cxa_guard_acquire(&data_1cab1d8) != 0) {
        goto n6;
    }
L80c1a4:;
    fr8.sub_07e2310(&data_1c971c0, 0);
    m0 = nullptr;
    m8 = nullptr;
    x19_2 = fr8.m20;
    fr8.m0 = &data_1bbbf40;
    if (x19_2 && !__atomic_fetch_sub((unsigned long*)((char*)x19_2 + 8), 1, __ATOMIC_ACQ_REL)) {
        goto L80c208;
    }
L80c1e8:;
    if (fr8.m10 == 0) {
        goto L80c1f8;
    }
L80c1f0:;
    fr8.m8->unlock();
L80c1f8:;
    return;
L80c208:;
    x19_2->v2();
    ((Owner*)x19_2)->__release_weak();
    if (fr8.m10 != 0) {
        goto L80c1f0;
    }
    goto L80c1f8;
n6:;
    {
    auto c4_ = [&]() INLINE {
        __cxa_guard_abort(&data_1cab1d8);
    };
    Guard<decltype(c4_)> c4{c4_, true};
    data_1c971c0.sub_0ecc6e0();
    c4.on = false;
    }
    sub_00001c0((void*)sub_0ec04b0, &data_1c971c0, &data_1b50000);
    __cxa_guard_release(&data_1cab1d8);
    goto L80c1a4;
}
}

namespace at_80cf40 {
struct C_80cf40;
struct C_80cf40_1;
struct C_80cf40 {
    void f_80cf40();
    char _0[0x18];
    C_80cf40_1* m18;
};
struct C_80cf40_1 {
    void sub_080cbd0();
};
void C_80cf40::f_80cf40() {
    C_80cf40_1* x19_1 = m18;
    if (x19_1) {
        x19_1->sub_080cbd0();
        ::operator delete(x19_1);
        return;
    }
}
}

namespace at_80cf90 {
struct C_80cf90;
struct C_80cf90_1;
struct C_80cf90 {
    void f_80cf90(void* x1);
    void* m0;
};
struct C_80cf90_1 {
    void sub_080d210(void*);
    char _0[0x208];
};
void lib__ZNSt11logic_errorC2EPKc(void*, void*) __asm__("_ZNSt11logic_errorC2EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
extern __attribute__((visibility("default"))) char lib__ZTVSt16invalid_argument __asm__("_ZTVSt16invalid_argument");
void C_80cf90::f_80cf90(void* x1) {
    C_80cf90_1 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_080d210(x1);
    lib__ZNSt11logic_errorC2EPKc(this, &fr8);
    m0 = ((char*)&lib__ZTVSt16invalid_argument + 16);
}
}

namespace at_80d1b0 {
struct C_80d1b0_0 {
    void sub_080d210(void*);
    char _0[0x208];
};
void lib__ZNSt13runtime_errorC1EPKc(void*, void*) __asm__("_ZNSt13runtime_errorC1EPKc");
void lib___builtin_memset(void*, void*, unsigned long) __asm__("__builtin_memset");
void f_80d1b0(void* x0, void* x1) {
    C_80d1b0_0 fr8;
    (unsigned long)__builtin_memset(&fr8, 0, 520);
    fr8.sub_080d210(x1);
    lib__ZNSt13runtime_errorC1EPKc(x0, &fr8);
}
}

namespace at_80d210 {
struct C_80d210;
struct C_80d210_4;
struct C_80d210_5;
struct C_80d210_1;
struct C_80d210_2;
struct C_80d210_3;
struct C_80d210 {
    void f_80d210(C_80d210_3* x1);
    char _0[0x200];
    void* m200;
};
struct C_80d210_4 {
};
struct C_80d210_5 {
};
struct C_80d210_1 {
    void sub_0023f80(void*, unsigned);
    void sub_0024090() noexcept;
    char _0[0x10];
    C_80d210_4 m10;
    char _11[0x2f];
    unsigned long m40;
    unsigned long m48;
    char _50[0x10];
    C_80d210_5 m60;
    char _61[0x97];
};
struct C_80d210_2 {
    void sub_080d2b0(void*, void*);
    void* m0;
};
struct C_80d210_3 {
    void* m0;
    void* m8;
};
void lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(void*) noexcept __asm__("_ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev");
void C_80d210::f_80d210(C_80d210_3* x1) {
    void* at1;
    C_80d210_1 fr8;
    C_80d210_2 fr0;
    fr8.sub_0023f80(this, 512);
    fr0.m0 = &fr8.m10;
    {
    auto c2_ = [&]() INLINE {
        fr8.sub_0024090();
        lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(&fr8.m60);
    };
    Guard<decltype(c2_)> c2{c2_, true};
    fr0.sub_080d2b0(x1->m0, x1->m8);
    c2.on = false;
    }
    m200 = (void*)(fr8.m48 - fr8.m40);
    at1 = &fr8.m60;
    fr8.sub_0024090();
    lib__ZNSt3__19basic_iosIcNS_11char_traitsIcEEED2Ev(at1);
}
}

namespace at_80e910 {
struct C_80e910;
struct C_80e910_6;
struct C_80e910_7;
struct C_80e910_1;
struct C_80e910_2;
struct C_80e910_3;
struct C_80e910_4;
struct C_80e910_5;
struct C_80e910 {
    void* sub_0810490(void*, void*);
    C_80e910_1* sub_0810670(void*);
    void f_80e910(C_80e910_5* x1);
};
struct C_80e910_6 {
};
struct C_80e910_7 {
};
struct C_80e910_1 {
    char _0[0x30];
    C_80e910_6 m30;
    char _31[0x2f];
    C_80e910_7 m60;
};
struct C_80e910_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_80e910_3 {
    void sub_0810ae0(void*);
    void sub_0810c20(void*);
    void* m0;
    char _8[0x18];
    C_80e910_2* m20;
    char _28[0x8];
};
struct C_80e910_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_80e910_5 {
    void* m0;
    void* m8;
};
extern char data_1bc16d0;
extern char data_1bc1718;
void C_80e910::f_80e910(C_80e910_5* x1) {
    C_80e910_1* x0_3;
    C_80e910_2* x0_5p;
    C_80e910_2* x0_7p;
    void* x1_3;
    void* x1_4;
    void* x2_1;
    void* x8_1;
    C_80e910_3 fr20;
    C_80e910_4 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x8_1 = x1->m0;
    x2_1 = x1->m8;
    fr0.m10 = x8_1;
    fr0.m18 = x2_1;
    if (sub_0810490(x8_1, x2_1)) {
        {
        auto c4_ = [&]() INLINE {
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = sub_0810670(&fr0);
        c4.on = false;
        }
        x1_3 = &x0_3->m30;
        fr20.m0 = &data_1bc16d0;
        fr20.m20 = (C_80e910_2*)&fr20;
        fr20.sub_0810ae0(x1_3);
        x0_5p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
        x1_4 = &x0_3->m60;
        fr20.m0 = &data_1bc1718;
        fr20.m20 = (C_80e910_2*)&fr20;
        fr20.sub_0810c20(x1_4);
        x0_7p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_7p) {
            x0_7p->v4();
        } else {
            if (x0_7p) {
                x0_7p->v5();
            }
        }
    }
}
}

namespace at_80e9f0 {
struct C_80e9f0;
struct C_80e9f0_6;
struct C_80e9f0_7;
struct C_80e9f0_1;
struct C_80e9f0_2;
struct C_80e9f0_3;
struct C_80e9f0_4;
struct C_80e9f0_5;
struct C_80e9f0 {
    void* sub_0810490(void*, void*);
    C_80e9f0_1* sub_0810670(void*);
    void f_80e9f0(C_80e9f0_5* x1);
};
struct C_80e9f0_6 {
};
struct C_80e9f0_7 {
};
struct C_80e9f0_1 {
    char _0[0x30];
    C_80e9f0_6 m30;
    char _31[0x2f];
    C_80e9f0_7 m60;
};
struct C_80e9f0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_80e9f0_3 {
    void sub_0810ae0(void*);
    void sub_0810c20(void*);
    void* m0;
    char _8[0x18];
    C_80e9f0_2* m20;
    char _28[0x8];
};
struct C_80e9f0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_80e9f0_5 {
    void* m0;
    void* m8;
};
extern char data_1bc0ea8;
extern char data_1bc0ef0;
void C_80e9f0::f_80e9f0(C_80e9f0_5* x1) {
    C_80e9f0_1* x0_3;
    C_80e9f0_2* x0_5p;
    C_80e9f0_2* x0_7p;
    void* x1_3;
    void* x1_4;
    void* x2_1;
    void* x8_1;
    C_80e9f0_3 fr20;
    C_80e9f0_4 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x8_1 = x1->m0;
    x2_1 = x1->m8;
    fr0.m10 = x8_1;
    fr0.m18 = x2_1;
    if (sub_0810490(x8_1, x2_1)) {
        {
        auto c4_ = [&]() INLINE {
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = sub_0810670(&fr0);
        c4.on = false;
        }
        x1_3 = &x0_3->m30;
        fr20.m0 = &data_1bc0ea8;
        fr20.m20 = (C_80e9f0_2*)&fr20;
        fr20.sub_0810ae0(x1_3);
        x0_5p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
        x1_4 = &x0_3->m60;
        fr20.m0 = &data_1bc0ef0;
        fr20.m20 = (C_80e9f0_2*)&fr20;
        fr20.sub_0810c20(x1_4);
        x0_7p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_7p) {
            x0_7p->v4();
        } else {
            if (x0_7p) {
                x0_7p->v5();
            }
        }
    }
}
}

namespace at_80ead0 {
struct C_80ead0;
struct C_80ead0_6;
struct C_80ead0_7;
struct C_80ead0_1;
struct C_80ead0_2;
struct C_80ead0_3;
struct C_80ead0_4;
struct C_80ead0_5;
struct C_80ead0 {
    void* sub_0810490(void*, void*);
    C_80ead0_1* sub_0810670(void*);
    void f_80ead0(C_80ead0_5* x1);
};
struct C_80ead0_6 {
};
struct C_80ead0_7 {
};
struct C_80ead0_1 {
    char _0[0x30];
    C_80ead0_6 m30;
    char _31[0x2f];
    C_80ead0_7 m60;
};
struct C_80ead0_2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
struct C_80ead0_3 {
    void sub_0810ae0(void*);
    void sub_0810c20(void*);
    void* m0;
    char _8[0x18];
    C_80ead0_2* m20;
    char _28[0x8];
};
struct C_80ead0_4 {
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};
struct C_80ead0_5 {
    void* m0;
    void* m8;
};
extern char data_1bbe1a8;
extern char data_1bbe1f0;
void C_80ead0::f_80ead0(C_80ead0_5* x1) {
    C_80ead0_1* x0_3;
    C_80ead0_2* x0_5p;
    C_80ead0_2* x0_7p;
    void* x1_3;
    void* x1_4;
    void* x2_1;
    void* x8_1;
    C_80ead0_3 fr20;
    C_80ead0_4 fr0;
    fr0.m0 = nullptr;
    fr0.m8 = nullptr;
    x8_1 = x1->m0;
    x2_1 = x1->m8;
    fr0.m10 = x8_1;
    fr0.m18 = x2_1;
    if (sub_0810490(x8_1, x2_1)) {
        {
        auto c4_ = [&]() INLINE {
        };
        Guard<decltype(c4_)> c4{c4_, true};
        x0_3 = sub_0810670(&fr0);
        c4.on = false;
        }
        x1_3 = &x0_3->m30;
        fr20.m0 = &data_1bbe1a8;
        fr20.m20 = (C_80ead0_2*)&fr20;
        fr20.sub_0810ae0(x1_3);
        x0_5p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_5p) {
            x0_5p->v4();
        } else {
            if (x0_5p) {
                x0_5p->v5();
            }
        }
        x1_4 = &x0_3->m60;
        fr20.m0 = &data_1bbe1f0;
        fr20.m20 = (C_80ead0_2*)&fr20;
        fr20.sub_0810c20(x1_4);
        x0_7p = fr20.m20;
        if ((void*)&fr20 == (void*)x0_7p) {
            x0_7p->v4();
        } else {
            if (x0_7p) {
                x0_7p->v5();
            }
        }
    }
}
}

}
// family 0x0800420 _ZN3per9at_8004208C_8004208f_800420Ev
// family 0x08005c0 _ZN3per9at_8005c08C_8005c08f_8005c0Ev
// family 0x0800710 _ZN3per9at_8007108C_8007108f_800710EPNS0_10C_800710_7E
// family 0x08009a0 _ZN3per9at_8009a08f_8009a0Ev
// family 0x0800ac0 _ZN3per9at_800ac08f_800ac0Ev
// family 0x0800cc0 _ZN3per9at_800cc08C_800cc08f_800cc0EPNS0_10C_800cc0_6E
// family 0x0801060 _ZN3per9at_8010608C_8010608f_801060EPv
// family 0x08012b0 _ZN3per9at_8012b08C_8012b08f_8012b0EPNS0_10C_8012b0_2EPNS0_10C_8012b0_3E
// family 0x0801430 _ZN3per9at_8014308C_8014308f_801430Ev
// family 0x0801550 _ZN3per9at_8015508C_8015508f_801550Ev
// family 0x08023e0 _ZN3per9at_8023e08C_8023e08f_8023e0Ev
// family 0x0803340 _ZN3per9at_8033408C_8033408f_803340EPNS0_10C_803340_1E
// family 0x08036d0 _ZN3per9at_8036d08C_8036d08f_8036d0EPv
// family 0x0803720 _ZN3per9at_8037208C_8037208f_803720EPNS0_10C_803720_2E
// family 0x0803cb0 _ZN3per9at_803cb08f_803cb0EPvS1_S1_
// family 0x0804430 _ZN3per9at_8044308C_8044308f_804430EPNS0_10C_804430_2E
// family 0x0804870 _ZN3per9at_8048708C_8048708f_804870Ev
// family 0x08067c0 _ZN3per9at_8067c08C_8067c08f_8067c0Ev
// family 0x0806da0 _ZN3per9at_806da08f_806da0EPNS0_10C_806da0_0E
// family 0x0806e40 _ZN3per9at_806e408C_806e408f_806e40Ev
// family 0x0807050 _ZN3per9at_8070508f_807050EPNS0_10C_807050_0E
// family 0x08078e0 _ZN3per9at_8078e08C_8078e08f_8078e0Ev
// family 0x0808830 _ZN3per9at_8088308C_8088308f_808830EPNS0_10C_808830_3E
// family 0x0808ac0 _ZN3per9at_808ac08C_808ac08f_808ac0EPNS0_10C_808ac0_3E
// family 0x0808ed0 _ZN3per9at_808ed08C_808ed08f_808ed0EPNS0_10C_808ed0_5E
// family 0x0809110 _ZN3per9at_8091108f_809110EPNS0_10C_809110_0E
// family 0x08091b0 _ZN3per9at_8091b08f_8091b0EPNS0_10C_8091b0_0E
// family 0x0809760 _ZN3per9at_8097608f_809760EPNS0_10C_809760_0E
// family 0x080a380 _ZN3per9at_80a3808C_80a3808f_80a380Ev
// family 0x080a430 _ZN3per9at_80a4308C_80a4308f_80a430Ev
// family 0x080a4f0 _ZN3per9at_80a4f08C_80a4f08f_80a4f0Ev
// family 0x080a520 _ZN3per9at_80a5208C_80a5208f_80a520Ev
// family 0x080a560 _ZN3per9at_80a5608f_80a560EPNS0_10C_80a560_1E
// family 0x080a610 _ZN3per9at_80a6108f_80a610EPNS0_10C_80a610_1E
// family 0x080a6b0 _ZN3per9at_80a6b08f_80a6b0EPNS0_10C_80a6b0_1E
// family 0x080a6e0 _ZN3per9at_80a6e08f_80a6e0EPNS0_10C_80a6e0_0E
// family 0x080a700 _ZN3per9at_80a7008C_80a7008f_80a700Ev
// family 0x080a7c0 _ZN3per9at_80a7c08C_80a7c08f_80a7c0Ev
// family 0x080a880 _ZN3per9at_80a8808C_80a8808f_80a880Ev
// family 0x080bbb0 _ZN3per9at_80bbb08f_80bbb0Ev
// family 0x080c180 _ZN3per9at_80c1808C_80c1808f_80c180Ev
// family 0x080cf40 _ZN3per9at_80cf408C_80cf408f_80cf40Ev
// family 0x080cf90 _ZN3per9at_80cf908C_80cf908f_80cf90EPv
// family 0x080d1b0 _ZN3per9at_80d1b08f_80d1b0EPvS1_
// family 0x080d210 _ZN3per9at_80d2108C_80d2108f_80d210EPNS0_10C_80d210_3E
// family 0x080e910 _ZN3per9at_80e9108C_80e9108f_80e910EPNS0_10C_80e910_5E
// family 0x080e9f0 _ZN3per9at_80e9f08C_80e9f08f_80e9f0EPNS0_10C_80e9f0_5E
// family 0x080ead0 _ZN3per9at_80ead08C_80ead08f_80ead0EPNS0_10C_80ead0_5E
